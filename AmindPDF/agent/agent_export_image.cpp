#include "pch.h"
#include "agent_export_image.h"
#include "agent_export_util.h"
#include "agent_image_util.h"
#include "agent_doc_store.h"
#include "agent_text.h"

#include "providersdk/include/arkopdf/Text.h"

#include <string>
#include <vector>

using namespace AgentExportUtil;

namespace
{

bool _IsSymbolicSource(const CString& csIn)
{
    CString cs = csIn;
    cs.Trim();
    cs.MakeLower();
    return cs == L"path" || cs == L"source" || cs == L"file" ||
           cs == L"current" || cs == L"document" || cs == L"this" ||
           cs == L"pdf" || cs == L"image";
}

bool _LookupSourcePath(const Json::Value& args, CString& csSource)
{
    csSource = JsStr(args, "source");

    
    
    if (_IsSymbolicSource(csSource))
        csSource.Empty();

    if (csSource.IsEmpty())
        csSource = JsStr(args, "path");

    if (_IsSymbolicSource(csSource))
        csSource.Empty();

    return !csSource.IsEmpty();
}

bool _IsPdfSource(const Json::Value& args, const CString& csSource)
{
    if (!JsStr(args, "docId").IsEmpty())
        return true;
    return FileExt(csSource).CompareNoCase(L".pdf") == 0;
}

bool _ImageShape(const CString& csPath, int& w, int& h)
{
    CString csErr;
    if (!AgentImage::GetImageSize(csPath, w, h, csErr))
    {
        w = 0;
        h = 0;
        return false;
    }
    return true;
}

} 

namespace AgentExportImage
{

bool Export(const Json::Value& args, AgentToolResult& out)
{
    CString csOutput = JsStr(args, "outputPath");
    if (csOutput.IsEmpty())
    {
        out.ok = false;
        out.errorCode = "invalid_args";
        out.errorMessage = AGENT_TXT(L"export_image 需要 outputPath。",
                                     L"export_image requires outputPath.");
        return false;
    }

    bool bOutIsDir = false;
    CString csOutWarn;
    csOutput = NormalizeUserOutput(csOutput, bOutIsDir, csOutWarn);
    if (!csOutWarn.IsEmpty())
        out.warnings.push_back(csOutWarn);

    CString csSource;
    CString csDocIdArg = JsStr(args, "docId");
    if (!csDocIdArg.IsEmpty() &&
        CAgentDocStore::Instance().Get(csDocIdArg) == NULL)
    {
        
        
        CString csFallback;
        if (_LookupSourcePath(args, csFallback))
        {
            csDocIdArg.Empty();
            csSource = csFallback;
        }
    }
    if (csDocIdArg.IsEmpty() && !_LookupSourcePath(args, csSource))
    {
        out.ok = false;
        out.errorCode = "invalid_args";
        out.errorMessage = AGENT_TXT(L"export_image 需要 source / path 或 docId。",
                                     L"export_image requires source/path or docId.");
        return false;
    }

    CString csFormat = NormFormat(JsStr(args, "format"));
    if (csFormat.IsEmpty() && !bOutIsDir)
        csFormat = FormatFromExt(FileExt(csOutput));
    if (csFormat.IsEmpty())
    {
        out.ok = false;
        out.errorCode = "unknown_format";
        out.errorMessage = AGENT_TXT(L"无法从后缀判断图片格式；请显式提供 format。",
                                     L"Could not infer the image format from the extension; provide format explicitly.");
        return false;
    }
    if (!IsImageFormat(csFormat))
    {
        out.ok = false;
        out.errorCode = "unsupported_format";
        out.errorMessage = AGENT_TXT(L"暂不支持的图片格式。", L"Image format is not supported.");
        return false;
    }
    if (!AgentImage::IsEncoderAvailable(csFormat))
    {
        out.ok = false;
        out.errorCode = "unsupported_capability";
        out.errorMessage = AGENT_TXT(L"当前系统没有该图片格式的编码器（WebP 需要系统编解码器）。",
                                     L"No encoder is available for this image format on this system (WebP needs a system codec).");
        return false;
    }

    if (bOutIsDir)
        csOutput += L"\\image." + ExtForFormat(csFormat);

    const int nQuality = JsInt(args, "quality", 90);
    const CString csBackground = JsStr(args, "background", L"white");

    if (!_IsPdfSource(args, csSource))
    {
        
        if (!IsExisting(csSource))
        {
            out.ok = false;
            out.errorCode = "file_not_found";
            out.errorMessage = AGENT_TXT(L"输入图片不存在：", L"Input image does not exist: ") + csSource;
            return false;
        }

        CString csBase;
        NormalizeOutput(csOutput, csFormat, true, csBase, out);
        CString csParentErr;
        if (!EnsureParent(csBase, csParentErr))
        {
            out.ok = false;
            out.errorCode = "output_dir_missing";
            out.errorMessage = csParentErr;
            return false;
        }
        const CString csFinal = UniqueOutputPath(csBase);

        CString csErr;
        if (!AgentImage::ConvertImage(csSource, csFinal, csFormat, nQuality, csErr))
        {
            out.ok = false;
            out.errorCode = "image_convert_failed";
            out.errorMessage = csErr;
            return false;
        }

        CString csVerifyErr;
        if (!VerifyFileWritten(csFinal, csVerifyErr))
        {
            out.ok = false;
            out.errorCode = "write_failed";
            out.errorMessage = csVerifyErr;
            return false;
        }

        int w = 0, h = 0;
        _ImageShape(csFinal, w, h);

        out.ok = true;
        out.data["path"] = (LPCSTR)_UnicodeToUtf8(csFinal);
        out.data["format"] = (LPCSTR)_UnicodeToUtf8(csFormat);
        out.data["width"] = w;
        out.data["height"] = h;
        out.data["pages"] = 1;
        out.summary.Format(AGENT_TXT(L"已转换图片（%s）。", L"Image converted (%s)."),
                           (LPCWSTR)csFormat);
        return true;
    }

    
    Json::Value resolveArgs(Json::objectValue);
    if (!csDocIdArg.IsEmpty())
        resolveArgs["docId"] = (LPCSTR)_UnicodeToUtf8(csDocIdArg);
    else
        resolveArgs["path"] = (LPCSTR)_UnicodeToUtf8(csSource);

    IPDF_Document* pDoc = NULL;
    CString csDocId;
    bool bTemp = false;
    if (!ResolveDoc(resolveArgs, pDoc, csDocId, bTemp, out))
        return false;

    const int nPageCount = pDoc->GetPageCount();
    std::vector<int> arrPages;
    CString csPageErr;
    if (!ParsePages(JsStr(args, "pages", L"all"), nPageCount, arrPages, csPageErr))
    {
        CloseTempDoc(csDocId, bTemp);
        out.ok = false;
        out.errorCode = "invalid_pages";
        out.errorMessage = csPageErr;
        return false;
    }

    CString csBase;
    NormalizeOutput(csOutput, csFormat, true, csBase, out);
    CString csParentErr;
    if (!EnsureParent(csBase, csParentErr))
    {
        CloseTempDoc(csDocId, bTemp);
        out.ok = false;
        out.errorCode = "output_dir_missing";
        out.errorMessage = csParentErr;
        return false;
    }

    const CString csExt = FileExt(csBase);
    const CString csStem = csExt.IsEmpty() ? csBase
        : csBase.Left(csBase.GetLength() - csExt.GetLength());
    const CString csUseExt = csExt.IsEmpty() ? (L"." + ExtForFormat(csFormat)) : csExt;

    const int nDpi = JsInt(args, "dpi", 150);
    const int nWidth = JsInt(args, "width", 0);
    const int nHeight = JsInt(args, "height", 0);
    const int nMaxPixels = JsInt(args, "maxPixels", 40000000);

    if (csFormat == L"jpeg" && csBackground.CompareNoCase(L"transparent") == 0)
    {
        out.warnings.push_back(AGENT_TXT(L"JPEG 不支持透明背景，已使用白色背景。",
                                         L"JPEG does not support transparency; white background used."));
    }

    Json::Value arrPaths(Json::arrayValue);
    std::vector<CString> arrCreated;
    CString csFirstPath;
    int nFirstW = 0, nFirstH = 0;
    bool bAnyDownscaled = false;

    bool bOk = true;
    for (size_t i = 0; i < arrPages.size() && bOk; ++i)
    {
        CString csTarget;
        if (arrPages.size() == 1)
        {
            csTarget = csBase;
        }
        else
        {
            csTarget.Format(L"%s_%d%s", (LPCWSTR)csStem, (int)i + 1, (LPCWSTR)csUseExt);
        }
        csTarget = UniqueOutputPath(csTarget);

        int w = 0, h = 0;
        bool bDown = false;
        CString csErr;
        if (!AgentImage::RenderPdfPage(pDoc, arrPages[i], nDpi, nWidth, nHeight,
                                       csBackground, nQuality, nMaxPixels,
                                       csTarget, csFormat, w, h, bDown, csErr))
        {
            out.errorCode = "render_failed";
            out.errorMessage = csErr;
            bOk = false;
            break;
        }

        CString csVerifyErr;
        if (!VerifyFileWritten(csTarget, csVerifyErr))
        {
            out.errorCode = "write_failed";
            out.errorMessage = csVerifyErr;
            bOk = false;
            DeleteFileW(csTarget);
            break;
        }

        bAnyDownscaled = bAnyDownscaled || bDown;
        arrCreated.push_back(csTarget);
        arrPaths.append((LPCSTR)_UnicodeToUtf8(csTarget));
        if (csFirstPath.IsEmpty())
        {
            csFirstPath = csTarget;
            nFirstW = w;
            nFirstH = h;
        }
    }

    CloseTempDoc(csDocId, bTemp);

    if (!bOk)
    {
        for (size_t i = 0; i < arrCreated.size(); ++i)
            DeleteFileW(arrCreated[i]);
        out.ok = false;
        if (out.errorMessage.IsEmpty())
            out.errorMessage = AGENT_TXT(L"导出图片失败。", L"Failed to export the image.");
        return false;
    }

    if (bAnyDownscaled)
    {
        out.warnings.push_back(AGENT_TXT(L"页面过大，已按 maxPixels 自动降低分辨率。",
                                         L"The page was too large; resolution was reduced to fit maxPixels."));
    }

    out.ok = true;
    out.data["path"] = (LPCSTR)_UnicodeToUtf8(csFirstPath);
    out.data["paths"] = arrPaths;
    out.data["format"] = (LPCSTR)_UnicodeToUtf8(csFormat);
    out.data["pages"] = (int)arrPages.size();
    out.data["width"] = nFirstW;
    out.data["height"] = nFirstH;
    out.summary.Format(AGENT_TXT(L"已导出 %d 页图片（%s）。", L"Exported %d page images (%s)."),
                       (int)arrPages.size(), (LPCWSTR)csFormat);
    return true;
}

} 

namespace
{
class CExportImageTool : public IAgentTool
{
public:
    LPCSTR Name() const override { return "export_image"; }
    int Ring() const override { return 2; }
    bool RunsOnUiThread() const override { return false; }
    bool NeedsConfirm() const override { return true; }
    bool Reversible() const override { return false; }

    bool Validate(const Json::Value& args, CString& err) const override
    {
        if (AgentExportUtil::JsStr(args, "outputPath").IsEmpty())
        {
            err = AGENT_TXT(L"export_image 需要 outputPath。", L"export_image requires outputPath.");
            return false;
        }
        if (AgentExportUtil::JsStr(args, "docId").IsEmpty() &&
            AgentExportUtil::JsStr(args, "source").IsEmpty() &&
            AgentExportUtil::JsStr(args, "path").IsEmpty())
        {
            err = AGENT_TXT(L"export_image 需要 source / path 或 docId。",
                            L"export_image requires source/path or docId.");
            return false;
        }
        return true;
    }

    bool Execute(const Json::Value& args, AgentToolResult& out) override
    {
        return AgentExportImage::Export(args, out);
    }
};
}

IAgentTool* CreateExportImageTool()
{
    return new CExportImageTool();
}
