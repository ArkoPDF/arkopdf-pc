#include "pch.h"
#include "agent_text.h"
#include "agent_pdf_util.h"

#include <cmath>



BOOL AmdLoadLicenseToken(unsigned char* pBuf, UINT nCap, UINT& nLen);

namespace AgentPdfUtil
{
namespace
{
bool _FileExists(const CString& csPath)
{
    return GetFileAttributes(csPath) != INVALID_FILE_ATTRIBUTES;
}
}

bool SaveDocument(IPDF_Document* pDoc, const CString& csPath, bool bOverwrite,
                  CString& csErrorCode, CString& csErrorMsg)
{
    csErrorCode.Empty();
    csErrorMsg.Empty();

    if (pDoc == NULL)
    {
        csErrorCode = "internal";
        csErrorMsg  = AGENT_TXT(L"没有可保存的 PDF 文档。", L"There is no PDF document to save.");
        return false;
    }
    if (csPath.IsEmpty())
    {
        csErrorCode = "invalid_args";
        csErrorMsg  = AGENT_TXT(L"缺少输出路径。", L"Output path is required.");
        return false;
    }
    if (!bOverwrite && _FileExists(csPath))
    {
        csErrorCode = "file_exists";
        csErrorMsg  = AGENT_TXT(L"输出文件已存在；需要覆盖时必须显式允许。", L"Output file already exists; overwrite must be explicit.");
        return false;
    }
    if (!EnsureParentDirExists(csPath, csErrorMsg))
    {
        csErrorCode = "output_dir_missing";
        return false;
    }

    IPDF_Creator* pCreator = PDSDK_NewCreator();
    if (pCreator == NULL)
    {
        csErrorCode = "internal";
        csErrorMsg  = AGENT_TXT(L"无法创建 PDF 写入器。", L"Could not create the PDF writer.");
        return false;
    }

    pCreator->Init(pDoc, PDF_CREATE_OBJECTSTREAM);

    unsigned char licBuf[512];
    UINT licLen = 0;
    if (AmdLoadLicenseToken(licBuf, sizeof(licBuf), licLen))
        pCreator->SetLicense(licBuf, licLen);

    const int rc = pCreator->Create((LPCTSTR)csPath, NULL, NULL);
    pCreator->Release();

    if (rc == 0)
    {
        csErrorCode = "save_failed";
        csErrorMsg  = AGENT_TXT(L"写入 PDF 失败。", L"Failed to write PDF.");
        return false;
    }
    return true;
}

IPDF_Font* AddWinFont(IPDF_Document* pDoc, const CString& csFace,
                      bool bBold, bool bItalic)
{
    if (pDoc == NULL)
        return NULL;

    CString csName = csFace.IsEmpty() ? CString(L"Arial") : csFace;

    
    
    BYTE bCharSet = DEFAULT_CHARSET;
    for (int i = 0; i < csName.GetLength(); ++i)
    {
        if (csName[i] > 0x7F)
        {
            bCharSet = GB2312_CHARSET;
            break;
        }
    }

    LOGFONTW lf;
    memset(&lf, 0, sizeof(lf));
    lf.lfHeight = -20;
    lf.lfWeight = bBold ? FW_BOLD : FW_NORMAL;
    lf.lfItalic = bItalic ? TRUE : FALSE;
    lf.lfCharSet = bCharSet;

    wcsncpy_s(lf.lfFaceName, LF_FACESIZE, (LPCWSTR)csName, _TRUNCATE);

    IPDF_Font* pFont = pDoc->AddWinFont(&lf, 0, TRUE);
    if (pFont == NULL && csName.CompareNoCase(L"Arial") != 0)
    {
        memset(&lf, 0, sizeof(lf));
        lf.lfHeight = -20;
        lf.lfWeight = bBold ? FW_BOLD : FW_NORMAL;
        lf.lfItalic = bItalic ? TRUE : FALSE;
        lf.lfCharSet = DEFAULT_CHARSET;
        wcsncpy_s(lf.lfFaceName, LF_FACESIZE, L"Arial", _TRUNCATE);
        pFont = pDoc->AddWinFont(&lf, 0, TRUE);
    }
    return pFont;
}

float MeasureText(IPDF_Font* pFont, const CString& csText, float fFontSize)
{
    if (csText.IsEmpty())
        return 0.f;

    float fWidth = 0.f;
    const int nLen = csText.GetLength();
    for (int i = 0; i < nLen; ++i)
    {
        const wchar_t ch = csText[i];
        if (pFont != NULL)
        {
            
            const float fEm = pFont->GetCharWidthF((unsigned long)ch);
            if (fEm > 0.f && fEm < 8.f)
            {
                fWidth += fEm * fFontSize;
                continue;
            }
        }
        fWidth += (ch < 128 ? 0.5f : 1.f) * fFontSize;
    }
    return fWidth;
}

std::vector<CString> WrapText(IPDF_Font* pFont, const CString& csText,
                              float fFontSize, float fMaxWidth)
{
    std::vector<CString> arrLines;
    if (fMaxWidth <= 0.f)
        fMaxWidth = 1.f;

    CString csPara;
    int nStart = 0;
    const int nLen = csText.GetLength();

    while (nStart <= nLen)
    {
        int nBreak = csText.Find(L'\n', nStart);
        if (nBreak < 0)
        {
            csPara = csText.Mid(nStart);
            nStart = nLen + 1;
        }
        else
        {
            csPara = csText.Mid(nStart, nBreak - nStart);
            nStart = nBreak + 1;
        }

        if (csPara.IsEmpty())
        {
            arrLines.push_back(CString());
            continue;
        }

        CString csLine;
        CString csWord;
        const int nParaLen = csPara.GetLength();
        for (int i = 0; i < nParaLen; ++i)
        {
            const wchar_t ch = csPara[i];
            CString csTry = csLine;
            csTry += ch;

            if (!csLine.IsEmpty() && MeasureText(pFont, csTry, fFontSize) > fMaxWidth)
            {
                
                int nSpace = csLine.ReverseFind(L' ');
                if (nSpace > 0 && (nParaLen - i) > 0)
                {
                    CString csHead = csLine.Left(nSpace);
                    CString csTail = csLine.Right(csLine.GetLength() - nSpace - 1);
                    if (!csHead.IsEmpty())
                        arrLines.push_back(csHead);
                    csLine = csTail;
                    csLine += ch;
                }
                else
                {
                    arrLines.push_back(csLine);
                    csLine.Empty();
                    csLine += ch;
                }
            }
            else
            {
                csLine = csTry;
            }
        }
        arrLines.push_back(csLine);
    }

    if (arrLines.empty())
        arrLines.push_back(CString());
    return arrLines;
}

bool ParsePageSize(const Json::Value& args, float& fWidth, float& fHeight,
                   CString& csErrorMsg)
{
    fWidth  = 595.f;
    fHeight = 842.f;
    csErrorMsg.Empty();

    if (!args.isObject())
        return true;

    if (args.isMember("pageSize") && args["pageSize"].isObject())
    {
        const Json::Value& size = args["pageSize"];
        if (!size["width"].isNumeric() || !size["height"].isNumeric())
        {
            csErrorMsg = AGENT_TXT(L"pageSize 需要同时提供 width 和 height。", L"pageSize requires both width and height.");
            return false;
        }
        fWidth  = (float)size["width"].asDouble();
        fHeight = (float)size["height"].asDouble();
    }
    else if (args.isMember("pageSize") && args["pageSize"].isString())
    {
        CString csSize = CString(args["pageSize"].asCString());
        csSize.Trim();
        if (csSize.CompareNoCase(L"A4") == 0)          { fWidth = 595.f; fHeight = 842.f; }
        else if (csSize.CompareNoCase(L"A3") == 0)     { fWidth = 842.f; fHeight = 1191.f; }
        else if (csSize.CompareNoCase(L"A5") == 0)     { fWidth = 420.f; fHeight = 595.f; }
        else if (csSize.CompareNoCase(L"Letter") == 0) { fWidth = 612.f; fHeight = 792.f; }
        else if (csSize.CompareNoCase(L"Legal") == 0)  { fWidth = 612.f; fHeight = 1008.f; }
        else
        {
            csErrorMsg = AGENT_TXT(L"不支持的 pageSize；可用 A4/A3/A5/Letter/Legal 或 {width,height}。", L"Unsupported pageSize; use A4/A3/A5/Letter/Legal or {width,height}.");
            return false;
        }
    }

    if (fWidth < 50.f || fHeight < 50.f || fWidth > 20000.f || fHeight > 20000.f)
    {
        csErrorMsg = AGENT_TXT(L"页面尺寸超出合理范围。", L"Page size is out of range.");
        return false;
    }
    return true;
}

bool EnsureParentDirExists(const CString& csPath, CString& csErrorMsg)
{
    csErrorMsg.Empty();

    int nSep = csPath.ReverseFind(L'\\');
    const int nSep2 = csPath.ReverseFind(L'/');
    if (nSep2 > nSep)
        nSep = nSep2;

    if (nSep <= 0)
        return true; 

    CString csDir = csPath.Left(nSep);
    const DWORD dwAttr = GetFileAttributes(csDir);
    if (dwAttr == INVALID_FILE_ATTRIBUTES || (dwAttr & FILE_ATTRIBUTE_DIRECTORY) == 0)
    {
        csErrorMsg = AGENT_TXT(L"输出目录不存在。", L"Output folder does not exist.");
        return false;
    }
    return true;
}

CString FileExt(const CString& csPath)
{
    const int nDot = csPath.ReverseFind(L'.');
    const int nSep = csPath.ReverseFind(L'\\');
    const int nSep2 = csPath.ReverseFind(L'/');
    const int nLastSep = (nSep2 > nSep) ? nSep2 : nSep;
    if (nDot <= nLastSep)
        return CString();
    return csPath.Mid(nDot);
}
}
