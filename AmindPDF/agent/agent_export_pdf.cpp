#include "pch.h"
#include "agent_export_pdf.h"
#include "agent_export_util.h"
#include "agent_doc_store.h"
#include "agent_pdf_util.h"
#include "agent_text.h"

#include "PDSDK/include/ipdf_optimizer.h"
#include "providersdk/include/arkopdf/Text.h"

#include <algorithm>
#include <string>
#include <vector>

using namespace AgentExportUtil;

namespace
{

void _Fail(AgentToolResult& out, LPCSTR pszCode, LPCTSTR pszMsg)
{
    out.ok = false;
    out.errorCode = CString(pszCode);
    out.errorMessage = CString(pszMsg != NULL ? pszMsg : L"");
}

bool _CheckSigned(IPDF_Document* pDoc, bool bAllow, AgentToolResult& out)
{
    if (pDoc == NULL)
        return true;
    if (!bAllow && pDoc->GetSignatureCount() > 0)
    {
        _Fail(out, "signed_document",
              AGENT_TXT(L"文档带数字签名，重写会使签名失效；如确认继续请设置 allowBreakSignatures=true。",
                        L"The document has digital signatures; rewriting invalidates them. Set allowBreakSignatures=true to proceed."));
        return false;
    }
    return true;
}

bool _ResolveSource(const Json::Value& spec, IPDF_Document*& pDoc, CString& csDocId,
                    bool& bTemp, AgentToolResult& out)
{
    Json::Value a(Json::objectValue);
    if (spec.isString())
    {
        a["path"] = spec;
    }
    else if (spec.isObject())
    {
        const CString csId = JsStr(spec, "docId");
        if (!csId.IsEmpty())
        {
            a["docId"] = (LPCSTR)_UnicodeToUtf8(csId);
        }
        else
        {
            CString csPath = JsStr(spec, "path");
            if (csPath.IsEmpty())
                csPath = JsStr(spec, "source");
            if (csPath.IsEmpty())
            {
                _Fail(out, "invalid_args", AGENT_TXT(L"source 需要 path 或 docId。", L"source needs path or docId."));
                return false;
            }
            a["path"] = (LPCSTR)_UnicodeToUtf8(csPath);
        }
    }
    else
    {
        _Fail(out, "invalid_args", AGENT_TXT(L"source 必须是路径字符串或对象。",
                                             L"source must be a path string or an object."));
        return false;
    }
    return ResolveDoc(a, pDoc, csDocId, bTemp, out);
}

CString _SourceStem(const Json::Value& args, IPDF_Document* pDoc, const CString& csDocId)
{
    CString csPath = JsStr(args, "source");
    if (csPath.IsEmpty())
        csPath = JsStr(args, "path");
    if (csPath.IsEmpty() && !csDocId.IsEmpty())
        CAgentDocStore::Instance().GetPath(csDocId, csPath);
    if (csPath.IsEmpty())
        return CString(L"document");
    const CString csName = csPath.Mid(csPath.ReverseFind(L'\\') + 1);
    const CString csExt = FileExt(csName);
    return csExt.IsEmpty() ? csName : csName.Left(csName.GetLength() - csExt.GetLength());
}

bool _PreparePdfOutput(const Json::Value& args, CString& csFinal, AgentToolResult& out)
{
    CString csOutput = JsStr(args, "outputPath");
    if (csOutput.IsEmpty())
    {
        _Fail(out, "invalid_args", AGENT_TXT(L"需要 outputPath。", L"outputPath is required."));
        return false;
    }

    bool bOutIsDir = false;
    CString csOutWarn;
    csOutput = NormalizeUserOutput(csOutput, bOutIsDir, csOutWarn);
    if (!csOutWarn.IsEmpty())
        out.warnings.push_back(csOutWarn);
    if (bOutIsDir)
        csOutput += L"\\export.pdf";

    CString csBase;
    NormalizeOutput(csOutput, L"pdf", false, csBase, out);

    CString csErr;
    if (!EnsureParent(csBase, csErr))
    {
        _Fail(out, "output_dir_missing", csErr);
        return false;
    }
    csFinal = UniqueOutputPath(csBase);
    return true;
}

void _CloseDest(IPDF_Document* pDoc)
{
    if (pDoc != NULL)
    {
        pDoc->Close();
        PDSDK_ReleaseDocument(pDoc);
    }
}





bool _Merge(const Json::Value& args, AgentToolResult& out)
{
    CString csFinal;
    if (!_PreparePdfOutput(args, csFinal, out))
        return false;

    std::vector<Json::Value> sources;
    const Json::Value& jsSources = args["sources"];
    if (jsSources.isArray())
    {
        for (Json::ArrayIndex i = 0; i < jsSources.size(); ++i)
            sources.push_back(jsSources[i]);
    }
    else
    {
        const CString csSource = JsStr(args, "source");
        if (!csSource.IsEmpty())
            sources.push_back(Json::Value((LPCSTR)_UnicodeToUtf8(csSource)));
    }

    if (sources.empty())
    {
        _Fail(out, "invalid_args", AGENT_TXT(L"merge 需要 sources 数组。", L"merge requires a sources array."));
        return false;
    }

    const bool bAllow = JsBool(args, "allowBreakSignatures", false);

    IPDF_Document* pDest = PDSDK_NewDocument();
    if (pDest == NULL || pDest->NewBlankDoc(1.f, 1.f, 0) == 0)
    {
        _CloseDest(pDest);
        _Fail(out, "internal", AGENT_TXT(L"无法创建合并后的文档。", L"Could not create the merged document."));
        return false;
    }

    IPDF_PageOrganizer* pDestOrg = pDest->GetPageOrganizer();
    if (pDestOrg == NULL)
    {
        _CloseDest(pDest);
        _Fail(out, "internal", AGENT_TXT(L"无法取得页面组织器。", L"Could not get the page organizer."));
        return false;
    }

    bool bOk = true;
    int nInsertAt = 0;
    int nUsedSources = 0;

    for (size_t i = 0; i < sources.size() && bOk; ++i)
    {
        IPDF_Document* pSrc = NULL;
        CString csDocId;
        bool bTemp = false;
        if (!_ResolveSource(sources[i], pSrc, csDocId, bTemp, out))
        {
            bOk = false;
            break;
        }

        if (!_CheckSigned(pSrc, bAllow, out))
        {
            CloseTempDoc(csDocId, bTemp);
            bOk = false;
            break;
        }

        const int nPages = pSrc->GetPageCount();
        if (nPages > 0)
        {
            std::vector<int> pages((size_t)nPages);
            for (int p = 0; p < nPages; ++p)
                pages[(size_t)p] = p;
            pDestOrg->InsertPagesFrom(nInsertAt, pSrc, pages.data(), nPages);
            nInsertAt += nPages;
            ++nUsedSources;
        }

        CloseTempDoc(csDocId, bTemp);
    }

    pDestOrg->Release();

    if (!bOk || nInsertAt <= 0)
    {
        _CloseDest(pDest);
        if (bOk)
            _Fail(out, "empty_sources", AGENT_TXT(L"没有可合并的页面。", L"There are no pages to merge."));
        return false;
    }

    CString csCode, csMsg;
    if (!AgentPdfUtil::SaveDocument(pDest, csFinal, true, csCode, csMsg))
    {
        _CloseDest(pDest);
        _Fail(out, csCode.IsEmpty() ? "save_failed" : (LPCSTR)_UnicodeToUtf8(csCode), csMsg);
        return false;
    }

    _CloseDest(pDest);

    CString csVerifyErr;
    if (!VerifyFileWritten(csFinal, csVerifyErr))
    {
        _Fail(out, "write_failed", csVerifyErr);
        return false;
    }

    out.ok = true;
    out.data["path"] = (LPCSTR)_UnicodeToUtf8(csFinal);
    out.data["format"] = "pdf";
    out.data["operation"] = "merge";
    out.data["pages"] = nInsertAt;
    out.data["sources"] = nUsedSources;
    out.summary.Format(AGENT_TXT(L"已合并 %d 个文件，共 %d 页。",
                                 L"Merged %d files, %d pages."),
                       nUsedSources, nInsertAt);
    return true;
}

bool _Split(const Json::Value& args, AgentToolResult& out)
{
    CString csFinal;
    if (!_PreparePdfOutput(args, csFinal, out))
        return false;

    IPDF_Document* pSrc = NULL;
    CString csDocId;
    bool bTemp = false;
    if (!_ResolveSource(args, pSrc, csDocId, bTemp, out))
        return false;

    if (!_CheckSigned(pSrc, JsBool(args, "allowBreakSignatures", false), out))
    {
        CloseTempDoc(csDocId, bTemp);
        return false;
    }

    std::vector<int> arrPages;
    CString csPageErr;
    if (!ParsePages(JsStr(args, "pages", L"all"), pSrc->GetPageCount(), arrPages, csPageErr))
    {
        CloseTempDoc(csDocId, bTemp);
        _Fail(out, "invalid_pages", csPageErr);
        return false;
    }

    IPDF_Document* pDest = PDSDK_NewDocument();
    if (pDest == NULL || pDest->NewBlankDoc(1.f, 1.f, 0) == 0)
    {
        _CloseDest(pDest);
        CloseTempDoc(csDocId, bTemp);
        _Fail(out, "internal", AGENT_TXT(L"无法创建拆分后的文档。", L"Could not create the split document."));
        return false;
    }

    IPDF_PageOrganizer* pOrg = pSrc->GetPageOrganizer();
    if (pOrg == NULL)
    {
        _CloseDest(pDest);
        CloseTempDoc(csDocId, bTemp);
        _Fail(out, "internal", AGENT_TXT(L"无法取得页面组织器。", L"Could not get the page organizer."));
        return false;
    }

    pOrg->ExtractPages(arrPages.data(), (int)arrPages.size(), pDest);
    pOrg->Release();

    CString csCode, csMsg;
    const bool bSaved = AgentPdfUtil::SaveDocument(pDest, csFinal, true, csCode, csMsg);
    _CloseDest(pDest);
    CloseTempDoc(csDocId, bTemp);

    if (!bSaved)
    {
        _Fail(out, csCode.IsEmpty() ? "save_failed" : (LPCSTR)_UnicodeToUtf8(csCode), csMsg);
        return false;
    }

    CString csVerifyErr;
    if (!VerifyFileWritten(csFinal, csVerifyErr))
    {
        _Fail(out, "write_failed", csVerifyErr);
        return false;
    }

    out.ok = true;
    out.data["path"] = (LPCSTR)_UnicodeToUtf8(csFinal);
    out.data["format"] = "pdf";
    out.data["operation"] = "split";
    out.data["pages"] = (int)arrPages.size();
    out.summary.Format(AGENT_TXT(L"已拆分出 %d 页。", L"Split out %d pages."), (int)arrPages.size());
    return true;
}





void _FillOptimizeOptions(const Json::Value& args, PDSDK_OptimizeOptions& o, bool bPdfA)
{
    ::memset(&o, 0, sizeof(o));

    if (bPdfA)
    {
        o.bPDFA = 1;
        return;
    }

    const Json::Value& js = args["options"];
    o.image.compressionType = JsBool(js, "jpegImages", true)
        ? PDSDK_IMG_COMPRESS_JPEG : PDSDK_IMG_COMPRESS_RETAIN;
    o.image.monoCompressionType = JsBool(js, "ccittMono", true)
        ? PDSDK_IMG_COMPRESS_CCITT4 : PDSDK_IMG_COMPRESS_RETAIN;
    o.image.quality = JsInt(js, "quality", 75);
    o.image.downsampleDPI = JsInt(js, "downsampleDPI", 150);
    o.image.downsampleAbove = JsInt(js, "downsampleAbove", 200);
    o.image.bMustReduceSize = JsBool(js, "onlyIfSmaller", true) ? 1 : 0;

    o.bFlateStreams = JsBool(js, "flate", true) ? 1 : 0;
    o.bLZWToFlate = JsBool(js, "lzwToFlate", true) ? 1 : 0;
    o.bRemoveInvalidObjs = JsBool(js, "removeInvalid", true) ? 1 : 0;
    o.bDiscardJavaScript = JsBool(js, "discardJavaScript", true) ? 1 : 0;
    o.bDiscardPageThumbnails = JsBool(js, "discardThumbnails", true) ? 1 : 0;
    o.bDiscardMetadata = JsBool(js, "discardMetadata", false) ? 1 : 0;
    o.bDiscardBookmarks = JsBool(js, "discardBookmarks", false) ? 1 : 0;
    o.bDiscardFileAttachments = JsBool(js, "discardAttachments", false) ? 1 : 0;
    o.bFlattenFormFields = JsBool(js, "flattenForms", false) ? 1 : 0;
    o.bFlattenAnnotations = JsBool(js, "flattenAnnotations", false) ? 1 : 0;
}

bool _Optimize(const Json::Value& args, AgentToolResult& out, bool bPdfA)
{
    CString csFinal;
    if (!_PreparePdfOutput(args, csFinal, out))
        return false;

    
    Json::Value srcSpec = args;
    const CString csDocIdArg = JsStr(args, "docId");
    if (!csDocIdArg.IsEmpty())
    {
        CString csPath;
        if (!CAgentDocStore::Instance().GetPath(csDocIdArg, csPath) || csPath.IsEmpty())
        {
            _Fail(out, "not_found", AGENT_TXT(L"文档路径不可用。", L"The document path is unavailable."));
            return false;
        }
        srcSpec = Json::Value(Json::objectValue);
        srcSpec["path"] = (LPCSTR)_UnicodeToUtf8(csPath);
    }

    IPDF_Document* pDoc = NULL;
    CString csDocId;
    bool bTemp = false;
    if (!_ResolveSource(srcSpec, pDoc, csDocId, bTemp, out))
        return false;

    if (!_CheckSigned(pDoc, JsBool(args, "allowBreakSignatures", false), out))
    {
        CloseTempDoc(csDocId, bTemp);
        return false;
    }

    CString csPath;
    if (csDocId.IsEmpty() || !CAgentDocStore::Instance().GetPath(csDocId, csPath))
        csPath = JsStr(srcSpec, "path");
    const long long nBefore = csPath.IsEmpty() ? -1 : FileSize(csPath);

    PDSDK_OptimizeOptions o;
    _FillOptimizeOptions(args, o, bPdfA);

    IPDF_Optimizer* pOpt = PDSDK_NewOptimizer();
    if (pOpt == NULL)
    {
        CloseTempDoc(csDocId, bTemp);
        _Fail(out, "internal", AGENT_TXT(L"无法创建 PDF 优化器。", L"Could not create the PDF optimizer."));
        return false;
    }

    PDSDK_OptimizeAudit audit;
    ::memset(&audit, 0, sizeof(audit));
    const int rc = pOpt->Optimize(pDoc, &o, &audit, NULL);
    pOpt->Release();

    if (rc != 0)
    {
        CloseTempDoc(csDocId, bTemp);
        if (bPdfA)
            _Fail(out, "unsupported_capability",
                  AGENT_TXT(L"当前 SDK 尚未实现 PDF/A 转换（优化器返回不支持）。",
                            L"PDF/A conversion is not implemented by the current SDK (optimizer returned unsupported)."));
        else
            _Fail(out, "optimize_failed", AGENT_TXT(L"PDF 压缩失败。", L"PDF optimization failed."));
        return false;
    }

    CString csCode, csMsg;
    const bool bSaved = AgentPdfUtil::SaveDocument(pDoc, csFinal, true, csCode, csMsg);
    CloseTempDoc(csDocId, bTemp);

    if (!bSaved)
    {
        _Fail(out, csCode.IsEmpty() ? "save_failed" : (LPCSTR)_UnicodeToUtf8(csCode), csMsg);
        return false;
    }

    CString csVerifyErr;
    if (!VerifyFileWritten(csFinal, csVerifyErr))
    {
        _Fail(out, "write_failed", csVerifyErr);
        return false;
    }

    const long long nAfter = FileSize(csFinal);

    out.ok = true;
    out.data["path"] = (LPCSTR)_UnicodeToUtf8(csFinal);
    out.data["format"] = "pdf";
    out.data["operation"] = bPdfA ? "pdfa" : "compress";
    if (nBefore >= 0) out.data["originalBytes"] = (double)nBefore;
    if (nAfter >= 0)  out.data["outputBytes"] = (double)nAfter;
    if (nBefore >= 0 && nAfter >= 0) out.data["savedBytes"] = (double)(nBefore - nAfter);
    out.data["auditImage"] = (double)audit.imageSaving;
    out.data["auditStream"] = (double)audit.streamSaving;
    out.data["auditInvalidObj"] = (double)audit.invalidObjSaving;
    out.data["auditFont"] = (double)audit.fontSaving;
    out.data["auditDiscard"] = (double)audit.discardSaving;
    out.data["auditTotal"] = (double)audit.totalSaving;

    if (bPdfA)
        out.summary = AGENT_TXT(L"已导出 PDF/A。", L"PDF/A exported.");
    else
    {
        out.summary.Format(AGENT_TXT(L"已压缩 PDF：%I64d → %I64d 字节。",
                                     L"PDF compressed: %I64d -> %I64d bytes."),
                           nBefore, nAfter);
        if (nBefore >= 0 && nAfter >= nBefore)
            out.warnings.push_back(AGENT_TXT(L"优化后体积未减小；已输出优化副本。",
                                             L"The optimized file is not smaller; an optimized copy was still written."));
    }
    return true;
}





bool _ExportTextLike(const Json::Value& args, AgentToolResult& out, const CString& csFormat)
{
    IPDF_Document* pDoc = NULL;
    CString csDocId;
    bool bTemp = false;
    if (!_ResolveSource(args, pDoc, csDocId, bTemp, out))
        return false;

    std::vector<int> arrPages;
    CString csPageErr;
    if (!ParsePages(JsStr(args, "pages", L"all"), pDoc->GetPageCount(), arrPages, csPageErr))
    {
        CloseTempDoc(csDocId, bTemp);
        _Fail(out, "invalid_pages", csPageErr);
        return false;
    }

    Json::Value blocks(Json::arrayValue);
    int nTextPages = 0;
    for (size_t i = 0; i < arrPages.size(); ++i)
    {
        bool bHas = false;
        CString csText = ExtractPageText(pDoc, arrPages[i], bHas);
        if (!bHas || csText.Trim().IsEmpty())
            continue;

        Json::Value tb(Json::objectValue);
        tb["type"] = "text";
        tb["text"] = (LPCSTR)_UnicodeToUtf8(csText);
        blocks.append(tb);
        ++nTextPages;

        if (i + 1 < arrPages.size())
        {
            Json::Value pb(Json::objectValue);
            pb["type"] = "pageBreak";
            blocks.append(pb);
        }
    }

    CString csSourceStem = _SourceStem(args, pDoc, csDocId);
    CloseTempDoc(csDocId, bTemp);

    if (nTextPages <= 0)
    {
        _Fail(out, "no_text",
              AGENT_TXT(L"没有提取到文字层；这可能是扫描件，需要先 OCR。",
                        L"No text layer was found; this may be a scanned document and needs OCR first."));
        return false;
    }

    IAgentTool* pDocTool = CAgentToolRegistry::Instance().Find("export_document");
    if (pDocTool == NULL)
    {
        _Fail(out, "internal", AGENT_TXT(L"export_document 工具未注册。",
                                          L"export_document is not registered."));
        return false;
    }

    Json::Value docArgs(Json::objectValue);
    docArgs["outputPath"] = args["outputPath"];
    docArgs["format"] = (LPCSTR)_UnicodeToUtf8(csFormat);
    CString csTitle = JsStr(args, "title");
    if (csTitle.IsEmpty())
        csTitle = csSourceStem;
    docArgs["title"] = (LPCSTR)_UnicodeToUtf8(csTitle);
    docArgs["blocks"] = blocks;
    if (args.isMember("encoding"))
        docArgs["encoding"] = args["encoding"];

    AgentToolResult sub;
    if (!pDocTool->Execute(docArgs, sub) || !sub.ok)
    {
        out.ok = false;
        out.errorCode = sub.errorCode.IsEmpty() ? CString(L"export_failed") : sub.errorCode;
        out.errorMessage = sub.errorMessage;
        return false;
    }

    out.ok = true;
    out.data = sub.data;
    out.data["operation"] = "text";
    out.data["textPages"] = nTextPages;
    out.summary.Format(AGENT_TXT(L"已导出 %d 页文本（%s）。",
                                 L"Exported text from %d pages (%s)."),
                       nTextPages, (LPCWSTR)csFormat);
    for (size_t i = 0; i < sub.warnings.size(); ++i)
        out.warnings.push_back(sub.warnings[i]);
    return true;
}

bool _ExportImages(const Json::Value& args, AgentToolResult& out)
{
    IAgentTool* pImgTool = CAgentToolRegistry::Instance().Find("export_image");
    if (pImgTool == NULL)
    {
        _Fail(out, "internal", AGENT_TXT(L"export_image 工具未注册。",
                                          L"export_image is not registered."));
        return false;
    }

    Json::Value imgArgs(Json::objectValue);
    const char* keys[] = {
        "outputPath", "format", "pages", "dpi", "width", "height",
        "quality", "background", "maxPixels", "docId", "source", "path",
    };
    for (size_t i = 0; i < sizeof(keys) / sizeof(keys[0]); ++i)
    {
        if (args.isMember(keys[i]))
            imgArgs[keys[i]] = args[keys[i]];
    }

    AgentToolResult sub;
    if (!pImgTool->Execute(imgArgs, sub) || !sub.ok)
    {
        out.ok = false;
        out.errorCode = sub.errorCode.IsEmpty() ? CString(L"export_failed") : sub.errorCode;
        out.errorMessage = sub.errorMessage;
        return false;
    }

    out.ok = true;
    out.data = sub.data;
    out.data["operation"] = "images";
    out.summary = sub.summary;
    for (size_t i = 0; i < sub.warnings.size(); ++i)
        out.warnings.push_back(sub.warnings[i]);
    return true;
}

} 

namespace AgentExportPdf
{

bool Export(const Json::Value& args, AgentToolResult& out)
{
    CString csOp = JsStr(args, "operation");
    csOp.Trim();
    csOp.MakeLower();
    if (csOp.IsEmpty())
    {
        _Fail(out, "invalid_args",
              AGENT_TXT(L"export_pdf 需要 operation（merge/split/compress/pdfa/text/markdown/html/images）。",
                        L"export_pdf requires operation (merge/split/compress/pdfa/text/markdown/html/images)."));
        return false;
    }

    if (csOp == L"merge")
        return _Merge(args, out);
    if (csOp == L"split")
        return _Split(args, out);
    if (csOp == L"compress")
        return _Optimize(args, out, false);
    if (csOp == L"pdfa" || csOp == L"pdf/a")
        return _Optimize(args, out, true);
    if (csOp == L"text")
        return _ExportTextLike(args, out, L"txt");
    if (csOp == L"markdown" || csOp == L"md")
        return _ExportTextLike(args, out, L"md");
    if (csOp == L"html")
        return _ExportTextLike(args, out, L"html");
    if (csOp == L"images" || csOp == L"image")
        return _ExportImages(args, out);

    if (csOp == L"office" || csOp == L"docx" || csOp == L"xlsx" || csOp == L"pptx")
    {
        _Fail(out, "unsupported_capability",
              AGENT_TXT(L"PDF → Office 转换当前 SDK 尚未提供（保留占位）。",
                        L"PDF-to-Office conversion is not provided by the current SDK (placeholder)."));
        return false;
    }
    if (csOp == L"formdata" || csOp == L"forms")
    {
        _Fail(out, "unsupported_capability",
              AGENT_TXT(L"当前 SDK 没有表单字段枚举接口，暂不能导出表单数据。",
                        L"The current SDK has no form-field enumeration API; form data export is not available."));
        return false;
    }

    _Fail(out, "invalid_args",
          AGENT_TXT(L"不支持的导出操作；可用 merge/split/compress/pdfa/text/markdown/html/images。",
                    L"Unsupported export operation; use merge/split/compress/pdfa/text/markdown/html/images."));
    return false;
}

} 

namespace
{
class CExportPdfTool : public IAgentTool
{
public:
    LPCSTR Name() const override { return "export_pdf"; }
    int Ring() const override { return 2; }
    bool RunsOnUiThread() const override { return false; }
    bool NeedsConfirm() const override { return true; }
    bool Reversible() const override { return false; }

    bool Validate(const Json::Value& args, CString& err) const override
    {
        if (AgentExportUtil::JsStr(args, "operation").IsEmpty())
        {
            err = AGENT_TXT(L"export_pdf 需要 operation。", L"export_pdf requires operation.");
            return false;
        }
        if (AgentExportUtil::JsStr(args, "outputPath").IsEmpty())
        {
            err = AGENT_TXT(L"export_pdf 需要 outputPath。", L"export_pdf requires outputPath.");
            return false;
        }
        return true;
    }

    bool Execute(const Json::Value& args, AgentToolResult& out) override
    {
        return AgentExportPdf::Export(args, out);
    }
};
}

IAgentTool* CreateExportPdfTool()
{
    return new CExportPdfTool();
}
