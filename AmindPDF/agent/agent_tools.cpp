#include "pch.h"
#include "agent_tool.h"
#include "agent_text.h"
#include "agent_doc_store.h"
#include "agent_pdf_util.h"
#include "agent_rename.h"
#include "agent_service.h"
#include "agent_export.h"
#include "agent_export_util.h"
#include "agent_export_doc.h"
#include "agent_export_image.h"
#include "agent_export_pdf.h"
#include "agent_export_archive.h"
#include "agent_doc_command.h"

#include "providersdk/include/arkopdf/Text.h"

#include <gdiplus.h>
#pragma comment(lib, "gdiplus.lib")

#include <algorithm>
#include <cmath>
#include <map>
#include <mutex>
#include <string>
#include <vector>

namespace
{





CString _JsonStr(const Json::Value& js, LPCSTR pszKey, LPCWSTR pszDef = L"")
{
    if (!js.isObject() || !js.isMember(pszKey) || !js[pszKey].isString())
        return CString(pszDef != NULL ? pszDef : L"");
    return _Utf8ToUnicode(CStringA(js[pszKey].asCString()));
}

int _JsonInt(const Json::Value& js, LPCSTR pszKey, int nDef)
{
    if (!js.isObject() || !js.isMember(pszKey) || !js[pszKey].isNumeric())
        return nDef;
    return js[pszKey].asInt();
}

float _JsonFloat(const Json::Value& js, LPCSTR pszKey, float fDef)
{
    if (!js.isObject() || !js.isMember(pszKey) || !js[pszKey].isNumeric())
        return fDef;
    return (float)js[pszKey].asDouble();
}

bool _JsonBool(const Json::Value& js, LPCSTR pszKey, bool bDef)
{
    if (!js.isObject() || !js.isMember(pszKey))
        return bDef;
    const Json::Value& v = js[pszKey];
    if (v.isBool())  return v.asBool();
    if (v.isNumeric()) return v.asInt() != 0;
    return bDef;
}

void _Fail(AgentToolResult& out, LPCSTR pszCode, LPCTSTR pszMsg)
{
    out.ok = false;
    out.errorCode = CString(pszCode);
    out.errorMessage = CString(pszMsg != NULL ? pszMsg : L"");
}

void _Warn(AgentToolResult& out, LPCTSTR pszMsg)
{
    out.warnings.push_back(CString(pszMsg != NULL ? pszMsg : L""));
}

bool _FileExists(const CString& csPath)
{
    return GetFileAttributes(csPath) != INVALID_FILE_ATTRIBUTES;
}

CString _NowTextForReport()
{
    SYSTEMTIME st;
    GetLocalTime(&st);
    CString cs;
    cs.Format(L"%04d-%02d-%02d %02d:%02d",
              st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute);
    return cs;
}

CString _DefaultFace()
{
    return CString(L"Arial");
}

bool _HasNonAscii(const CString& cs)
{
    for (int i = 0; i < cs.GetLength(); ++i)
    {
        if (cs[i] > 0x7F)
            return true;
    }
    return false;
}

bool _JsonHasNonAscii(const Json::Value& v)
{
    if (v.isString())
        return _HasNonAscii(_Utf8ToUnicode(CStringA(v.asCString())));
    if (v.isArray())
    {
        for (Json::ArrayIndex i = 0; i < v.size(); ++i)
        {
            if (_JsonHasNonAscii(v[i]))
                return true;
        }
    }
    else if (v.isObject())
    {
        for (auto it = v.begin(); it != v.end(); ++it)
        {
            if (_JsonHasNonAscii(*it))
                return true;
        }
    }
    return false;
}





bool _ResolveDoc(const Json::Value& args, IPDF_Document*& pDoc, CString& csDocId,
                 bool& bTemp, AgentToolResult& out)
{
    pDoc = NULL;
    csDocId.Empty();
    bTemp = false;

    const CString csId = _JsonStr(args, "docId");
    if (!csId.IsEmpty())
    {
        pDoc = CAgentDocStore::Instance().Get(csId);
        if (pDoc == NULL)
        {
            _Fail(out, "not_found", AGENT_TXT(L"文档句柄不存在或已关闭。", L"Document handle is missing or closed."));
            return false;
        }
        csDocId = csId;
        return true;
    }

    const CString csPath = _JsonStr(args, "path");
    if (csPath.IsEmpty())
    {
        _Fail(out, "invalid_args", AGENT_TXT(L"需要 docId 或 path。", L"docId or path is required."));
        return false;
    }

    int nPages = 0;
    CString csCode, csMsg;
    csDocId = CAgentDocStore::Instance().Open(csPath, nPages, csCode, csMsg);
    if (csDocId.IsEmpty())
    {
        out.ok = false;
        out.errorCode = csCode;
        out.errorMessage = csMsg;
        return false;
    }

    pDoc = CAgentDocStore::Instance().Get(csDocId);
    bTemp = true;
    if (pDoc == NULL)
    {
        CAgentDocStore::Instance().Close(csDocId);
        csDocId.Empty();
        _Fail(out, "internal", AGENT_TXT(L"打开文档后无法取得句柄。", L"Failed to obtain a document handle."));
        return false;
    }
    return true;
}

void _CloseTemp(const CString& csDocId, bool bTemp)
{
    if (bTemp && !csDocId.IsEmpty())
        CAgentDocStore::Instance().Close(csDocId);
}





bool _AddPage(std::vector<int>& arr, int nPage, int nPageCount)
{
    if (nPage < 1 || nPage > nPageCount)
        return false;
    const int nIndex = nPage - 1;
    if (std::find(arr.begin(), arr.end(), nIndex) == arr.end())
        arr.push_back(nIndex);
    return true;
}

bool _ParsePages(const CString& csSpec, int nPageCount, std::vector<int>& arrOut,
                 CString& csError)
{
    arrOut.clear();
    csError.Empty();

    CString cs = csSpec;
    cs.Trim();
    if (cs.IsEmpty() || cs.CompareNoCase(L"all") == 0)
    {
        for (int i = 0; i < nPageCount; ++i)
            arrOut.push_back(i);
        return true;
    }

    if (cs.Left(6).CompareNoCase(L"first:") == 0)
    {
        const int n = _wtoi((LPCTSTR)cs.Mid(6));
        for (int i = 0; i < n && i < nPageCount; ++i)
            arrOut.push_back(i);
        return !arrOut.empty();
    }
    if (cs.Left(5).CompareNoCase(L"last:") == 0)
    {
        const int n = _wtoi((LPCTSTR)cs.Mid(5));
        const int nStart = (std::max)(0, nPageCount - n);
        for (int i = nStart; i < nPageCount; ++i)
            arrOut.push_back(i);
        return !arrOut.empty();
    }

    int nStart = 0;
    while (nStart < cs.GetLength())
    {
        int nComma = cs.Find(L',', nStart);
        CString csPart = (nComma < 0) ? cs.Mid(nStart) : cs.Mid(nStart, nComma - nStart);
        csPart.Trim();
        nStart = (nComma < 0) ? cs.GetLength() : nComma + 1;
        if (csPart.IsEmpty())
            continue;

        const int nDash = csPart.Find(L'-');
        if (nDash > 0)
        {
            const int nFirst = _wtoi((LPCTSTR)csPart.Left(nDash));
            const int nLast  = _wtoi((LPCTSTR)csPart.Mid(nDash + 1));
            for (int p = nFirst; p <= nLast; ++p)
                _AddPage(arrOut, p, nPageCount);
        }
        else
        {
            _AddPage(arrOut, _wtoi((LPCTSTR)csPart), nPageCount);
        }
    }

    if (arrOut.empty())
    {
        csError = AGENT_TXT(L"页码范围无效或全部超出文档页数。", L"Invalid page range or all pages are out of bounds.");
        return false;
    }
    return true;
}





CString _ExtractPageText(IPDF_Document* pDoc, int nPageIndex, bool& bHasText)
{
    
    return AgentExportUtil::ExtractPageText(pDoc, nPageIndex, bHasText);
}





CString _FileTimeText(const FILETIME& ft)
{
    FILETIME ftLocal;
    SYSTEMTIME st;
    if (!FileTimeToLocalFileTime(&ft, &ftLocal) || !FileTimeToSystemTime(&ftLocal, &st))
        return CString();

    CString cs;
    cs.Format(L"%04d-%02d-%02d %02d:%02d:%02d",
              st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond);
    return cs;
}

bool _IsHiddenOrSystem(DWORD dwAttr)
{
    return (dwAttr & (FILE_ATTRIBUTE_HIDDEN | FILE_ATTRIBUTE_SYSTEM)) != 0;
}

void _ListFilesInDir(const CString& csDir, const CString& csPattern, bool bRecursive,
                     int nMax, Json::Value& arrFiles, int& nFound, bool& bTruncated)
{
    if (nFound >= nMax)
    {
        bTruncated = true;
        return;
    }

    CString csQuery = csDir;
    if (!csQuery.IsEmpty() && csQuery[csQuery.GetLength() - 1] != L'\\')
        csQuery += L'\\';
    csQuery += csPattern;

    WIN32_FIND_DATAW fd;
    HANDLE hFind = FindFirstFileW(csQuery, &fd);
    if (hFind != INVALID_HANDLE_VALUE)
    {
        do
        {
            if (nFound >= nMax)
            {
                bTruncated = true;
                break;
            }
            if ((fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0)
                continue;
            if (_IsHiddenOrSystem(fd.dwFileAttributes))
                continue;

            Json::Value file(Json::objectValue);
            CString csFull = csDir;
            if (!csFull.IsEmpty() && csFull[csFull.GetLength() - 1] != L'\\')
                csFull += L'\\';
            csFull += fd.cFileName;

            file["path"] = (LPCSTR)_UnicodeToUtf8(csFull);
            file["name"] = (LPCSTR)_UnicodeToUtf8(CString(fd.cFileName));
            file["size"] = (double)(((ULONGLONG)fd.nFileSizeHigh << 32) | fd.nFileSizeLow);
            file["mtime"] = (LPCSTR)_UnicodeToUtf8(_FileTimeText(fd.ftLastWriteTime));
            arrFiles.append(file);
            ++nFound;
        } while (FindNextFileW(hFind, &fd));
        FindClose(hFind);
    }

    if (!bRecursive || nFound >= nMax)
        return;

    CString csDirQuery = csDir;
    if (!csDirQuery.IsEmpty() && csDirQuery[csDirQuery.GetLength() - 1] != L'\\')
        csDirQuery += L'\\';
    csDirQuery += L"*";

    hFind = FindFirstFileW(csDirQuery, &fd);
    if (hFind == INVALID_HANDLE_VALUE)
        return;

    do
    {
        if ((fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) == 0)
            continue;
        if (wcscmp(fd.cFileName, L".") == 0 || wcscmp(fd.cFileName, L"..") == 0)
            continue;
        if (_IsHiddenOrSystem(fd.dwFileAttributes))
            continue;

        CString csSub = csDir;
        if (!csSub.IsEmpty() && csSub[csSub.GetLength() - 1] != L'\\')
            csSub += L'\\';
        csSub += fd.cFileName;

        _ListFilesInDir(csSub, csPattern, bRecursive, nMax, arrFiles, nFound, bTruncated);
        if (nFound >= nMax)
        {
            bTruncated = true;
            break;
        }
    } while (FindNextFileW(hFind, &fd));
    FindClose(hFind);
}





bool _EnsureGdiplus()
{
    static std::once_flag s_once;
    static bool s_ok = false;
    std::call_once(s_once, []() {
        Gdiplus::GdiplusStartupInput input;
        ULONG_PTR token = 0;
        s_ok = (Gdiplus::GdiplusStartup(&token, &input, NULL) == Gdiplus::Ok);
    });
    return s_ok;
}

bool _ReadImageSize(const CString& csPath, float& fWidth, float& fHeight)
{
    fWidth = fHeight = 0.f;
    if (!_EnsureGdiplus())
        return false;

    Gdiplus::Image image(csPath);
    if (image.GetLastStatus() != Gdiplus::Ok)
        return false;

    fWidth  = (float)image.GetWidth();
    fHeight = (float)image.GetHeight();
    return fWidth > 0.f && fHeight > 0.f;
}





unsigned int _ParseColor(const Json::Value& js, LPCSTR pszKey, unsigned int nDef)
{
    if (!js.isObject() || !js.isMember(pszKey))
        return nDef;

    const Json::Value& v = js[pszKey];
    if (v.isNumeric())
        return (unsigned int)v.asUInt();

    if (!v.isString())
        return nDef;

    CString cs = CString(v.asCString());
    cs.Trim();

    if (cs.Left(2).CompareNoCase(L"0x") == 0)
        return (unsigned int)_wcstoui64((LPCTSTR)cs.Mid(2), NULL, 16);
    if (cs.Left(1) == L"#")
        return (unsigned int)_wcstoui64((LPCTSTR)cs.Mid(1), NULL, 16);

    struct Named { LPCWSTR name; unsigned int color; };
    static const Named s_named[] = {
        { L"black", 0x000000 }, { L"white", 0xFFFFFF }, { L"red", 0xFF0000 },
        { L"green", 0x008000 }, { L"blue", 0x0000FF }, { L"yellow", 0xFFFF00 },
        { L"gray", 0x808080 },  { L"grey", 0x808080 },  { L"orange", 0xFFA500 },
        { L"purple", 0x800080 },
    };
    for (size_t i = 0; i < sizeof(s_named) / sizeof(s_named[0]); ++i)
    {
        if (cs.CompareNoCase(s_named[i].name) == 0)
            return s_named[i].color;
    }
    return nDef;
}





struct RenderState
{
    IPDF_Document*       pDoc = NULL;
    IPDF_PageOrganizer*  pOrg = NULL;
    float                fPageW = 595.f;
    float                fPageH = 842.f;
    float                fMargin = 48.f;
    float                fY = 0.f;
    int                  nPageIndex = 0;

    





    IPDF_Page*           pCurPage = NULL;
    int                  nCurPageIndex = -1;

    RenderState() { fY = fPageH - fMargin; }
    ~RenderState() { Flush(); }

    void ResetTop() { fY = fPageH - fMargin; }

    void Flush()
    {
        if (pCurPage != NULL)
        {
            pCurPage->GenerateContent();
            pCurPage->Release();
            pCurPage = NULL;
        }
        nCurPageIndex = -1;
    }

    bool EnsurePage(int nIndex)
    {
        if (pDoc == NULL || pOrg == NULL)
            return false;
        while (pDoc->GetPageCount() <= nIndex)
            pOrg->InsertBlankAt(pDoc->GetPageCount(), fPageW, fPageH);
        return true;
    }

    bool SetPage(int nIndex)
    {
        if (pCurPage != NULL && nCurPageIndex == nIndex)
            return true;

        Flush();
        if (!EnsurePage(nIndex))
            return false;

        pCurPage = pDoc->GetPage(nIndex);
        if (pCurPage == NULL)
            return false;
        nCurPageIndex = nIndex;
        if (!pCurPage->IsParsed())
            pCurPage->ParseContent();
        return true;
    }

    bool DrawLine(IPDF_Font* pFont, float fSize, unsigned int color,
                  const CString& csLine, float fX)
    {
        const float fLineHeight = fSize * 1.45f;
        if (fY - fSize < fMargin)
        {
            ++nPageIndex;
            ResetTop();
        }
        if (!SetPage(nPageIndex))
            return false;

        if (!csLine.IsEmpty())
        {
            pCurPage->AddText((LPCWSTR)csLine, fX, fY - fSize, pFont, fSize, color);
        }

        fY -= fLineHeight;
        return true;
    }

    bool NewPage()
    {
        ++nPageIndex;
        ResetTop();
        return SetPage(nPageIndex);
    }

    float ContentWidth() const { return fPageW - fMargin * 2.f; }
};

bool _DrawTextBlock(RenderState& st, const Json::Value& block, bool bHeading,
                    AgentToolResult& out)
{
    const CString csText = _JsonStr(block, "text");
    if (csText.IsEmpty())
        return true;

    CString csFace = _JsonStr(block, "font");
    if (csFace.IsEmpty())
        csFace = _HasNonAscii(csText) ? CString(L"微软雅黑") : _DefaultFace();

    const float fSize = bHeading ? _JsonFloat(block, "size", 18.f)
                                 : _JsonFloat(block, "size", 12.f);
    const bool bBold = bHeading ? _JsonBool(block, "bold", true)
                                : _JsonBool(block, "bold", false);
    const bool bItalic = _JsonBool(block, "italic", false);
    const unsigned int color = _ParseColor(block, "color", 0x000000);

    IPDF_Font* pFont = AgentPdfUtil::AddWinFont(st.pDoc, csFace, bBold, bItalic);
    if (pFont == NULL)
    {
        _Warn(out, AGENT_TXT(L"无法创建字体，已跳过一段文字。", L"Could not create a font; text block skipped."));
        return true;
    }

    const std::vector<CString> arrLines =
        AgentPdfUtil::WrapText(pFont, csText, fSize, st.ContentWidth());

    for (size_t i = 0; i < arrLines.size(); ++i)
        st.DrawLine(pFont, fSize, color, arrLines[i], st.fMargin);

    st.fY -= (bHeading ? 8.f : 6.f);
    return true;
}

CString _CellText(const Json::Value& v)
{
    if (v.isString())
        return _Utf8ToUnicode(CStringA(v.asCString()));
    if (v.isBool())
        return v.asBool() ? CString(L"true") : CString(L"false");
    if (v.isNumeric())
    {
        CString cs;
        if (v.isInt())
            cs.Format(L"%d", v.asInt());
        else
            cs.Format(L"%g", v.asDouble());
        return cs;
    }
    return CString();
}

bool _DrawTable(RenderState& st, const Json::Value& block, AgentToolResult& out)
{
    const Json::Value& rows = block.isMember("rows") ? block["rows"] : Json::Value();
    if (!rows.isArray() || rows.size() == 0)
        return true;

    CString csFace = _JsonStr(block, "font");
    if (csFace.IsEmpty())
        csFace = _JsonHasNonAscii(block) ? CString(L"微软雅黑") : _DefaultFace();
    float fSize = _JsonFloat(block, "size", 10.f);
    const unsigned int color = _ParseColor(block, "color", 0x000000);
    const float fPad = 4.f;
    float fLineHeight = fSize * 1.35f;

    int nCols = 0;
    for (Json::ArrayIndex r = 0; r < rows.size(); ++r)
    {
        if (rows[r].isArray())
            nCols = (std::max)(nCols, (int)rows[r].size());
    }
    if (nCols <= 0)
        return true;

    
    if (nCols >= 9)
        fSize = 7.f;
    else if (nCols >= 6)
        fSize = 8.f;
    fLineHeight = fSize * 1.35f;

    IPDF_Font* pFont      = AgentPdfUtil::AddWinFont(st.pDoc, csFace, false, false);
    IPDF_Font* pHeaderFont = AgentPdfUtil::AddWinFont(st.pDoc, csFace, true, false);
    if (pFont == NULL)
    {
        _Warn(out, AGENT_TXT(L"无法创建表格字体，已跳过表格。", L"Could not create a table font; table skipped."));
        return true;
    }
    if (pHeaderFont == NULL)
        pHeaderFont = pFont;

    bool bHasHeader = false;
    if (block.isMember("headers") && block["headers"].isArray() &&
        block["headers"].size() > 0)
    {
        bHasHeader = true;
    }

    const Json::Value& headers = block["headers"];

    
    std::vector<float> arrColW((size_t)nCols, 45.f);
    float fSumW = 0.f;
    for (int c = 0; c < nCols; ++c)
    {
        float fWant = 45.f;
        if (bHasHeader && c < (int)headers.size())
            fWant = (std::max)(fWant, AgentPdfUtil::MeasureText(
                pHeaderFont, _CellText(headers[c]), fSize) + fPad * 2.f);
        const int nRowsToMeasure = (std::min)((int)rows.size(), 30);
        for (int r = 0; r < nRowsToMeasure; ++r)
        {
            if (!rows[r].isArray() || c >= (int)rows[r].size())
                continue;
            fWant = (std::max)(fWant, AgentPdfUtil::MeasureText(
                pFont, _CellText(rows[r][c]), fSize) + fPad * 2.f);
        }
        if (fWant > 180.f) fWant = 180.f;
        arrColW[(size_t)c] = fWant;
        fSumW += fWant;
    }

    const float fAvailW = st.ContentWidth();
    if (fSumW > fAvailW && fSumW > 0.f)
    {
        const float fScale = fAvailW / fSumW;
        for (int c = 0; c < nCols; ++c)
            arrColW[(size_t)c] = (std::max)(28.f, arrColW[(size_t)c] * fScale);
    }
    else if (fSumW < fAvailW && nCols > 0)
    {
        const float fExtra = (fAvailW - fSumW) / (float)nCols;
        for (int c = 0; c < nCols; ++c)
            arrColW[(size_t)c] += fExtra;
    }

    std::vector<float> arrColX((size_t)nCols, st.fMargin);
    float fXCursor = st.fMargin;
    for (int c = 0; c < nCols; ++c)
    {
        arrColX[(size_t)c] = fXCursor;
        fXCursor += arrColW[(size_t)c];
    }

    auto drawHeader = [&]()
    {
        if (!bHasHeader)
            return;

        std::vector<std::vector<CString> > arrHeaderCells;
        int nHeaderLines = 1;
        for (int c = 0; c < nCols; ++c)
        {
            CString csHeader;
            if (c < (int)headers.size())
                csHeader = _CellText(headers[c]);
            std::vector<CString> arrH =
                AgentPdfUtil::WrapText(pHeaderFont, csHeader, fSize, arrColW[(size_t)c] - fPad * 2.f);
            nHeaderLines = (std::max)(nHeaderLines, (int)arrH.size());
            arrHeaderCells.push_back(arrH);
        }

        const float fHeaderH = nHeaderLines * fLineHeight + fPad * 2.f;
        if (st.fY - fHeaderH < st.fMargin)
            st.NewPage();

        if (!st.SetPage(st.nPageIndex))
            return;

        
        for (int c = 0; c < nCols; ++c)
        {
            const float fX = arrColX[(size_t)c] + fPad;
            float fY = st.fY - fPad - fSize;
            for (size_t l = 0; l < arrHeaderCells[c].size(); ++l)
            {
                if (!arrHeaderCells[c][l].IsEmpty())
                    st.pCurPage->AddText((LPCWSTR)arrHeaderCells[c][l], fX, fY,
                                         pHeaderFont, fSize, color);
                fY -= fLineHeight;
            }
        }
        st.fY -= fHeaderH;
    };

    drawHeader();

    for (Json::ArrayIndex r = 0; r < rows.size(); ++r)
    {
        if (!rows[r].isArray())
            continue;

        std::vector<std::vector<CString> > arrCells;
        int nMaxLines = 1;
        for (int c = 0; c < nCols; ++c)
        {
            CString csCell;
            if ((int)rows[r].size() > c)
                csCell = _CellText(rows[r][c]);
            std::vector<CString> arrLines =
                AgentPdfUtil::WrapText(pFont, csCell, fSize, arrColW[(size_t)c] - fPad * 2.f);
            nMaxLines = (std::max)(nMaxLines, (int)arrLines.size());
            arrCells.push_back(arrLines);
        }

        const float fRowH = nMaxLines * fLineHeight + fPad * 2.f;
        if (st.fY - fRowH < st.fMargin)
        {
            st.NewPage();
            drawHeader();
        }

        for (int c = 0; c < nCols; ++c)
        {
            const float fX = arrColX[(size_t)c] + fPad;
            float fY = st.fY - fPad - fSize;
            for (size_t l = 0; l < arrCells[c].size(); ++l)
            {
                if (arrCells[c][l].IsEmpty())
                    continue;
                if (!st.SetPage(st.nPageIndex))
                    break;
                st.pCurPage->AddText((LPCWSTR)arrCells[c][l], fX, fY, pFont, fSize, color);
                fY -= fLineHeight;
            }
        }
        st.fY -= fRowH;
    }

    st.fY -= 8.f;
    return true;
}

bool _DrawImageBlock(RenderState& st, const Json::Value& block, AgentToolResult& out)
{
    CString csPath = _JsonStr(block, "path");
    if (csPath.IsEmpty())
        return true;

    CString csExt = AgentPdfUtil::FileExt(csPath);
    if (csExt.CompareNoCase(L".jpg") != 0 && csExt.CompareNoCase(L".jpeg") != 0)
    {
        _Warn(out, AGENT_TXT(L"create_pdf 的 image 块目前只支持 JPEG；其它格式请用 images_to_pdf。", L"create_pdf image blocks support JPEG only; use images_to_pdf for other formats."));
        return true;
    }

    float fImgW = 0.f, fImgH = 0.f;
    if (!_ReadImageSize(csPath, fImgW, fImgH))
    {
        _Warn(out, AGENT_TXT(L"无法读取图片尺寸，已跳过一张图片。", L"Could not read the image size; image skipped."));
        return true;
    }

    float fW = _JsonFloat(block, "width", 0.f);
    float fH = _JsonFloat(block, "height", 0.f);
    if (fW <= 0.f && fH <= 0.f)
    {
        fW = st.ContentWidth();
        fH = fW * fImgH / fImgW;
    }
    else if (fW <= 0.f)
    {
        fW = fH * fImgW / fImgH;
    }
    else if (fH <= 0.f)
    {
        fH = fW * fImgH / fImgW;
    }

    if (st.fY - fH < st.fMargin)
        st.NewPage();

    if (!st.SetPage(st.nPageIndex))
        return false;

    st.pCurPage->AddImage((LPCWSTR)csPath, st.fMargin, st.fY - fH, fW, fH, 1.f, NULL);

    st.fY -= fH + 12.f;
    return true;
}

bool _BuildPdf(const Json::Value& args, const CString& csOutput, CString& csErrCode,
               CString& csErrMsg, int& nPages, AgentToolResult& out)
{
    nPages = 0;

    float fW = 595.f, fH = 842.f;
    if (!AgentPdfUtil::ParsePageSize(args, fW, fH, csErrMsg))
    {
        csErrCode = "invalid_args";
        return false;
    }

    IPDF_Document* pDoc = PDSDK_NewDocument();
    if (pDoc == NULL)
    {
        csErrCode = "internal";
        csErrMsg = AGENT_TXT(L"无法创建 PDF 文档对象。", L"Could not create a PDF document object.");
        return false;
    }

    if (pDoc->NewBlankDoc(fW, fH, 0) == 0)
    {
        PDSDK_ReleaseDocument(pDoc);
        csErrCode = "internal";
        csErrMsg = AGENT_TXT(L"无法创建空白文档。", L"Could not create a blank document.");
        return false;
    }

    IPDF_PageOrganizer* pOrg = pDoc->GetPageOrganizer();
    if (pOrg == NULL)
    {
        PDSDK_ReleaseDocument(pDoc);
        csErrCode = "internal";
        csErrMsg = AGENT_TXT(L"无法取得页面组织器。", L"Could not get the page organizer.");
        return false;
    }

    RenderState st;
    st.pDoc = pDoc;
    st.pOrg = pOrg;
    st.fPageW = fW;
    st.fPageH = fH;
    st.ResetTop();
    st.EnsurePage(0);

    const Json::Value& blocks = args.isMember("blocks") ? args["blocks"] : Json::Value();

    if (blocks.isArray())
    {
        for (Json::ArrayIndex i = 0; i < blocks.size(); ++i)
        {
            const Json::Value& block = blocks[i];
            if (!block.isObject())
                continue;

            const CString csType = _JsonStr(block, "type");
            if (csType.CompareNoCase(L"text") == 0)
            {
                _DrawTextBlock(st, block, false, out);
            }
            else if (csType.CompareNoCase(L"heading") == 0 ||
                     csType.CompareNoCase(L"title") == 0)
            {
                _DrawTextBlock(st, block, true, out);
            }
            else if (csType.CompareNoCase(L"table") == 0)
            {
                _DrawTable(st, block, out);
            }
            else if (csType.CompareNoCase(L"image") == 0)
            {
                _DrawImageBlock(st, block, out);
            }
            else if (csType.CompareNoCase(L"pageBreak") == 0)
            {
                st.NewPage();
            }
            else if (csType.CompareNoCase(L"spacer") == 0)
            {
                st.fY -= _JsonFloat(block, "height", 12.f);
            }
        }
    }

    if (pDoc->GetPageCount() <= 0)
        pOrg->InsertBlankAt(0, fW, fH);

    
    st.Flush();
    nPages = pDoc->GetPageCount();

    bool bOk = AgentPdfUtil::SaveDocument(pDoc, csOutput, _JsonBool(args, "overwrite", false),
                                          csErrCode, csErrMsg);

    pDoc->Close();
    PDSDK_ReleaseDocument(pDoc);
    return bOk;
}

bool _ReadTextForFile(const CString& csPath, int nMaxChars,
                      CString& csText, bool& bHasText)
{
    csText.Empty();
    bHasText = false;

    int nPages = 0;
    CString csCode, csMsg;
    const CString csDocId = CAgentDocStore::Instance().Open(csPath, nPages, csCode, csMsg);
    if (csDocId.IsEmpty())
        return false;

    IPDF_Document* pDoc = CAgentDocStore::Instance().Get(csDocId);
    if (pDoc == NULL)
    {
        CAgentDocStore::Instance().Close(csDocId);
        return false;
    }

    const int nRead = (std::min)(nPages, 5);
    for (int i = 0; i < nRead; ++i)
    {
        bool bPageText = false;
        const CString csPage = _ExtractPageText(pDoc, i, bPageText);
        if (bPageText)
            bHasText = true;
        if (!csText.IsEmpty())
            csText += L"\r\n\r\n";
        csText += csPage;
        if (csText.GetLength() >= nMaxChars)
            break;
    }

    CAgentDocStore::Instance().Close(csDocId);

    if (csText.GetLength() > nMaxChars)
        csText = csText.Left(nMaxChars);
    return true;
}





class COpenPdfTool : public IAgentTool
{
public:
    LPCSTR Name() const override { return "open_pdf"; }
    int Ring() const override { return 0; }
    bool RunsOnUiThread() const override { return false; }
    bool NeedsConfirm() const override { return false; }
    bool Reversible() const override { return false; }

    bool Validate(const Json::Value& args, CString& err) const override
    {
        if (_JsonStr(args, "path").IsEmpty())
        {
            err = AGENT_TXT(L"open_pdf 需要 path。", L"open_pdf requires path.");
            return false;
        }
        return true;
    }

    bool Execute(const Json::Value& args, AgentToolResult& out) override
    {
        const CString csPath = _JsonStr(args, "path");
        int nPages = 0;
        CString csCode, csMsg;
        const CString csDocId = CAgentDocStore::Instance().Open(csPath, nPages, csCode, csMsg);
        if (csDocId.IsEmpty())
        {
            out.ok = false;
            out.errorCode = csCode;
            out.errorMessage = csMsg;
            return false;
        }

        out.ok = true;
        out.data["docId"] = (LPCSTR)_UnicodeToUtf8(csDocId);
        out.data["path"] = (LPCSTR)_UnicodeToUtf8(csPath);
        out.data["pages"] = nPages;

        IPDF_Document* pDoc = CAgentDocStore::Instance().Get(csDocId);
        out.data["encrypted"] = (pDoc != NULL && pDoc->IsEncrypted() != 0);
        out.summary.Format(AGENT_TXT(L"已打开 PDF，共 %d 页。", L"Opened PDF, %d pages."), nPages);
        return true;
    }
};

class CGetPdfInfoTool : public IAgentTool
{
public:
    LPCSTR Name() const override { return "get_pdf_info"; }
    int Ring() const override { return 0; }
    bool RunsOnUiThread() const override { return false; }
    bool NeedsConfirm() const override { return false; }
    bool Reversible() const override { return false; }

    bool Validate(const Json::Value& args, CString& err) const override
    {
        if (args.isObject() && args.isMember("docId"))
            return true;
        if (!_JsonStr(args, "path").IsEmpty())
            return true;
        err = AGENT_TXT(L"get_pdf_info 需要 docId 或 path。", L"get_pdf_info requires docId or path.");
        return false;
    }

    bool Execute(const Json::Value& args, AgentToolResult& out) override
    {
        IPDF_Document* pDoc = NULL;
        CString csDocId;
        bool bTemp = false;
        if (!_ResolveDoc(args, pDoc, csDocId, bTemp, out))
            return false;

        const int nPages = pDoc->GetPageCount();
        out.ok = true;
        out.data["docId"] = (LPCSTR)_UnicodeToUtf8(csDocId);
        out.data["pages"] = nPages;
        out.data["encrypted"] = (pDoc->IsEncrypted() != 0);

        IPDF_Page* pPage = (nPages > 0) ? pDoc->GetPage(0) : NULL;
        if (pPage != NULL)
        {
            out.data["pageWidth"] = pPage->GetWidth();
            out.data["pageHeight"] = pPage->GetHeight();
            pPage->Release();
        }

        out.summary.Format(AGENT_TXT(L"PDF 共 %d 页。", L"PDF has %d pages."), nPages);
        _CloseTemp(csDocId, bTemp);
        return true;
    }
};

class CReadPdfTextTool : public IAgentTool
{
public:
    LPCSTR Name() const override { return "read_pdf_text"; }
    int Ring() const override { return 0; }
    bool RunsOnUiThread() const override { return false; }
    bool NeedsConfirm() const override { return false; }
    bool Reversible() const override { return false; }

    bool Validate(const Json::Value& args, CString& err) const override
    {
        if (args.isObject() && args.isMember("docId"))
            return true;
        if (!_JsonStr(args, "path").IsEmpty())
            return true;
        err = AGENT_TXT(L"read_pdf_text 需要 docId 或 path。", L"read_pdf_text requires docId or path.");
        return false;
    }

    bool Execute(const Json::Value& args, AgentToolResult& out) override
    {
        IPDF_Document* pDoc = NULL;
        CString csDocId;
        bool bTemp = false;
        if (!_ResolveDoc(args, pDoc, csDocId, bTemp, out))
            return false;

        const int nPageCount = pDoc->GetPageCount();
        std::vector<int> arrPages;
        CString csPageErr;
        const CString csSpec = _JsonStr(args, "pages", L"all");
        if (!_ParsePages(csSpec, nPageCount, arrPages, csPageErr))
        {
            _CloseTemp(csDocId, bTemp);
            _Fail(out, "invalid_args", csPageErr);
            return false;
        }

        int nMaxChars = _JsonInt(args, "maxChars", 20000);
        if (nMaxChars < 100) nMaxChars = 100;
        if (nMaxChars > 500000) nMaxChars = 500000;

        CString csAll;
        bool bHasTextLayer = false;
        bool bTruncated = false;
        int nPagesRead = 0;

        for (size_t i = 0; i < arrPages.size(); ++i)
        {
            bool bPageHasText = false;
            const CString csPageText = _ExtractPageText(pDoc, arrPages[i], bPageHasText);
            if (bPageHasText)
                bHasTextLayer = true;

            if (!csAll.IsEmpty())
                csAll += L"\r\n\r\n";
            csAll += csPageText;
            ++nPagesRead;

            if (csAll.GetLength() >= nMaxChars)
            {
                csAll = csAll.Left(nMaxChars);
                bTruncated = true;
                break;
            }
        }

        out.ok = true;
        out.data["docId"] = (LPCSTR)_UnicodeToUtf8(csDocId);
        out.data["text"] = (LPCSTR)_UnicodeToUtf8(csAll);
        out.data["pagesRead"] = nPagesRead;
        out.data["truncated"] = bTruncated;
        out.data["hasTextLayer"] = bHasTextLayer;

        if (!bHasTextLayer)
        {
            _Warn(out, AGENT_TXT(L"没有提取到文字层；这可能是扫描件，需要 OCR。", L"No text layer found; this may be a scanned document and needs OCR."));
            out.summary = AGENT_TXT(L"未提取到文字层。", L"No text layer found.");
        }
        else
        {
            out.summary.Format(AGENT_TXT(L"读取了 %d 页，共 %d 个字符。", L"Read %d pages, %d characters."), nPagesRead, csAll.GetLength());
        }

        _CloseTemp(csDocId, bTemp);
        return true;
    }
};

class CClosePdfTool : public IAgentTool
{
public:
    LPCSTR Name() const override { return "close_pdf"; }
    int Ring() const override { return 0; }
    bool RunsOnUiThread() const override { return false; }
    bool NeedsConfirm() const override { return false; }
    bool Reversible() const override { return false; }

    bool Validate(const Json::Value& args, CString& err) const override
    {
        if (_JsonStr(args, "docId").IsEmpty())
        {
            err = AGENT_TXT(L"close_pdf 需要 docId。", L"close_pdf requires docId.");
            return false;
        }
        return true;
    }

    bool Execute(const Json::Value& args, AgentToolResult& out) override
    {
        const CString csDocId = _JsonStr(args, "docId");
        if (!CAgentDocStore::Instance().Close(csDocId))
        {
            _Fail(out, "not_found", AGENT_TXT(L"文档句柄不存在或已关闭。", L"Document handle is missing or closed."));
            return false;
        }
        out.ok = true;
        out.summary = AGENT_TXT(L"已关闭文档。", L"Document closed.");
        return true;
    }
};

class CListFilesTool : public IAgentTool
{
public:
    LPCSTR Name() const override { return "list_files"; }
    int Ring() const override { return 0; }
    bool RunsOnUiThread() const override { return false; }
    bool NeedsConfirm() const override { return false; }
    bool Reversible() const override { return false; }

    bool Validate(const Json::Value& args, CString& err) const override
    {
        if (_JsonStr(args, "root").IsEmpty())
        {
            err = AGENT_TXT(L"list_files 需要 root。", L"list_files requires root.");
            return false;
        }
        return true;
    }

    bool Execute(const Json::Value& args, AgentToolResult& out) override
    {
        CString csRoot = _JsonStr(args, "root");
        while (csRoot.GetLength() > 1 &&
               (csRoot[csRoot.GetLength() - 1] == L'\\' || csRoot[csRoot.GetLength() - 1] == L'/'))
        {
            csRoot = csRoot.Left(csRoot.GetLength() - 1);
        }

        const DWORD dwAttr = GetFileAttributes(csRoot);
        if (dwAttr == INVALID_FILE_ATTRIBUTES || (dwAttr & FILE_ATTRIBUTE_DIRECTORY) == 0)
        {
            _Fail(out, "not_found", AGENT_TXT(L"目录不存在。", L"Folder does not exist."));
            return false;
        }

        CString csPattern = _JsonStr(args, "pattern", L"*.pdf");
        if (csPattern.IsEmpty())
            csPattern = L"*.pdf";

        const bool bRecursive = _JsonBool(args, "recursive", false);
        int nMax = _JsonInt(args, "maxFiles", 200);
        if (nMax < 1) nMax = 1;
        if (nMax > 1000) nMax = 1000;

        Json::Value arrFiles(Json::arrayValue);
        int nFound = 0;
        bool bTruncated = false;
        _ListFilesInDir(csRoot, csPattern, bRecursive, nMax, arrFiles, nFound, bTruncated);

        out.ok = true;
        out.data["files"] = arrFiles;
        out.data["count"] = nFound;
        out.data["truncated"] = bTruncated;
        out.summary.Format(AGENT_TXT(L"找到 %d 个文件。", L"Found %d files."), nFound);
        return true;
    }
};

class CReadImageTool : public IAgentTool
{
public:
    LPCSTR Name() const override { return "read_image"; }
    int Ring() const override { return 0; }
    bool RunsOnUiThread() const override { return false; }
    bool NeedsConfirm() const override { return false; }
    bool Reversible() const override { return false; }

    bool Validate(const Json::Value& args, CString& err) const override
    {
        if (_JsonStr(args, "path").IsEmpty())
        {
            err = AGENT_TXT(L"read_image 需要 path。", L"read_image requires path.");
            return false;
        }
        return true;
    }

    bool Execute(const Json::Value& args, AgentToolResult& out) override
    {
        const CString csPath = _JsonStr(args, "path");
        float fW = 0.f, fH = 0.f;
        if (!_ReadImageSize(csPath, fW, fH))
        {
            _Fail(out, "invalid_image", AGENT_TXT(L"无法读取图片（文件不存在或格式不支持）。", L"Could not read the image (missing or unsupported)."));
            return false;
        }

        CString csExt = AgentPdfUtil::FileExt(csPath);
        if (!csExt.IsEmpty())
            csExt = csExt.Mid(1);

        out.ok = true;
        out.data["path"] = (LPCSTR)_UnicodeToUtf8(csPath);
        out.data["width"] = fW;
        out.data["height"] = fH;
        out.data["format"] = (LPCSTR)_UnicodeToUtf8(csExt);
        out.summary.Format(AGENT_TXT(L"图片尺寸 %.0f x %.0f。", L"Image size %.0f x %.0f."), fW, fH);
        return true;
    }
};

class CCreatePdfTool : public IAgentTool
{
public:
    LPCSTR Name() const override { return "create_pdf"; }
    int Ring() const override { return 2; }
    bool RunsOnUiThread() const override { return false; }
    bool NeedsConfirm() const override { return true; }
    bool Reversible() const override { return false; }

    bool Validate(const Json::Value& args, CString& err) const override
    {
        if (_JsonStr(args, "outputPath").IsEmpty())
        {
            err = AGENT_TXT(L"create_pdf 需要 outputPath。", L"create_pdf requires outputPath.");
            return false;
        }
        return true;
    }

    bool Execute(const Json::Value& args, AgentToolResult& out) override
    {
        const CString csOutput = _JsonStr(args, "outputPath");
        CString csCode, csMsg;
        int nPages = 0;

        if (!_BuildPdf(args, csOutput, csCode, csMsg, nPages, out))
        {
            out.ok = false;
            out.errorCode = csCode;
            out.errorMessage = csMsg;
            return false;
        }

        out.ok = true;
        out.data["path"] = (LPCSTR)_UnicodeToUtf8(csOutput);
        out.data["pages"] = nPages;
        out.summary.Format(AGENT_TXT(L"已生成 PDF，共 %d 页。", L"PDF created, %d pages."), nPages);
        return true;
    }
};

class CImagesToPdfTool : public IAgentTool
{
public:
    LPCSTR Name() const override { return "images_to_pdf"; }
    int Ring() const override { return 2; }
    bool RunsOnUiThread() const override { return false; }
    bool NeedsConfirm() const override { return true; }
    bool Reversible() const override { return false; }

    bool Validate(const Json::Value& args, CString& err) const override
    {
        if (_JsonStr(args, "outputPath").IsEmpty())
        {
            err = AGENT_TXT(L"images_to_pdf 需要 outputPath。", L"images_to_pdf requires outputPath.");
            return false;
        }
        if (!args.isObject() || !args.isMember("images") || !args["images"].isArray() ||
            args["images"].size() == 0)
        {
            err = AGENT_TXT(L"images_to_pdf 需要非空的 images 数组。", L"images_to_pdf requires a non-empty images array.");
            return false;
        }
        return true;
    }

    bool Execute(const Json::Value& args, AgentToolResult& out) override
    {
        const CString csOutput = _JsonStr(args, "outputPath");
        const bool bOverwrite = _JsonBool(args, "overwrite", false);

        if (!bOverwrite && _FileExists(csOutput))
        {
            _Fail(out, "file_exists", AGENT_TXT(L"输出文件已存在；需要覆盖时必须显式允许。", L"Output file already exists; overwrite must be explicit."));
            return false;
        }
        CString csDirErr;
        if (!AgentPdfUtil::EnsureParentDirExists(csOutput, csDirErr))
        {
            _Fail(out, "output_dir_missing", csDirErr);
            return false;
        }

        IPDF_Combinner* pCombinner = PDSDK_NewPDFCombinner();
        if (pCombinner == NULL)
        {
            _Fail(out, "internal", AGENT_TXT(L"无法创建 PDF 合并器。", L"Could not create the PDF combiner."));
            return false;
        }

        const Json::Value& images = args["images"];
        int nAdded = 0;
        for (Json::ArrayIndex i = 0; i < images.size(); ++i)
        {
            if (!images[i].isString())
                continue;
            CString csPath = CString(images[i].asCString());
            if (!_FileExists(csPath))
            {
                _Warn(out, (CString(AGENT_TXT(L"图片不存在，已跳过：", L"Image missing, skipped: ")) + csPath).GetString());
                continue;
            }
            
            
            if (pCombinner->StartCombin((LPCWSTR)csPath, L"", NULL) == 0)
                ++nAdded;
            else
                _Warn(out, (CString(AGENT_TXT(L"无法加入：", L"Could not add: ")) + csPath).GetString());
        }

        if (nAdded == 0)
        {
            pCombinner->Release();
            _Fail(out, "invalid_args", AGENT_TXT(L"没有任何图片成功加入。", L"No images could be added."));
            return false;
        }

        pCombinner->EndCombin(0);
        IPDF_Document* pDest = pCombinner->GetDestDoc();
        if (pDest == NULL)
        {
            pCombinner->Release();
            _Fail(out, "internal", AGENT_TXT(L"合并图片失败。", L"Failed to combine images."));
            return false;
        }

        const int nPages = pDest->GetPageCount();
        CString csCode, csMsg;
        const bool bOk = AgentPdfUtil::SaveDocument(pDest, csOutput, bOverwrite, csCode, csMsg);
        pCombinner->Release();

        if (!bOk)
        {
            out.ok = false;
            out.errorCode = csCode;
            out.errorMessage = csMsg;
            return false;
        }

        out.ok = true;
        out.data["path"] = (LPCSTR)_UnicodeToUtf8(csOutput);
        out.data["pages"] = nPages;
        out.data["imagesAdded"] = nAdded;
        out.summary.Format(AGENT_TXT(L"已由 %d 张图片生成 PDF，共 %d 页。", L"Created PDF from %d images, %d pages."), nAdded, nPages);
        return true;
    }
};

class CAddImageToPdfTool : public IAgentTool
{
public:
    LPCSTR Name() const override { return "add_image_to_pdf"; }
    int Ring() const override { return 2; }
    bool RunsOnUiThread() const override { return false; }
    bool NeedsConfirm() const override { return true; }
    bool Reversible() const override { return false; }

    bool Validate(const Json::Value& args, CString& err) const override
    {
        if (_JsonStr(args, "docId").IsEmpty())
        {
            err = AGENT_TXT(L"add_image_to_pdf 需要 docId。", L"add_image_to_pdf requires docId.");
            return false;
        }
        if (_JsonStr(args, "imagePath").IsEmpty())
        {
            err = AGENT_TXT(L"add_image_to_pdf 需要 imagePath。", L"add_image_to_pdf requires imagePath.");
            return false;
        }
        return true;
    }

    bool Execute(const Json::Value& args, AgentToolResult& out) override
    {
        const CString csDocId = _JsonStr(args, "docId");
        IPDF_Document* pDoc = CAgentDocStore::Instance().Get(csDocId);
        if (pDoc == NULL)
        {
            _Fail(out, "not_found", AGENT_TXT(L"文档句柄不存在或已关闭。", L"Document handle is missing or closed."));
            return false;
        }

        const CString csImage = _JsonStr(args, "imagePath");
        CString csExt = AgentPdfUtil::FileExt(csImage);
        if (csExt.CompareNoCase(L".jpg") != 0 && csExt.CompareNoCase(L".jpeg") != 0)
        {
            _Fail(out, "unsupported_format", AGENT_TXT(L"add_image_to_pdf 目前只支持 JPEG。", L"add_image_to_pdf currently supports JPEG only."));
            return false;
        }

        const int nPageCount = pDoc->GetPageCount();
        int nPage = _JsonInt(args, "page", 1);
        if (nPage < 1 || nPage > nPageCount)
        {
            _Fail(out, "invalid_args", AGENT_TXT(L"page 超出文档页数。", L"Page is outside the document."));
            return false;
        }

        float fImgW = 0.f, fImgH = 0.f;
        if (!_ReadImageSize(csImage, fImgW, fImgH))
        {
            _Fail(out, "invalid_image", AGENT_TXT(L"无法读取图片。", L"Could not read the image."));
            return false;
        }

        IPDF_Page* pPage = pDoc->GetPage(nPage - 1);
        if (pPage == NULL)
        {
            _Fail(out, "internal", AGENT_TXT(L"无法取得目标页。", L"Could not obtain the target page."));
            return false;
        }

        const float fPageW = pPage->GetWidth();
        const float fPageH = pPage->GetHeight();
        const float fMargin = 24.f;

        float fW = _JsonFloat(args, "width", 0.f);
        float fH = _JsonFloat(args, "height", 0.f);
        if (fW <= 0.f && fH <= 0.f)
        {
            const float fScale = (std::min)((fPageW - fMargin * 2.f) / fImgW,
                                            (fPageH - fMargin * 2.f) / fImgH);
            fW = fImgW * fScale;
            fH = fImgH * fScale;
        }
        else if (fW <= 0.f)
        {
            fW = fH * fImgW / fImgH;
        }
        else if (fH <= 0.f)
        {
            fH = fW * fImgH / fImgW;
        }

        float fLeft = _JsonFloat(args, "left", (fPageW - fW) / 2.f);
        float fBottom = _JsonFloat(args, "bottom", (fPageH - fH) / 2.f);
        const float fAlpha = _JsonFloat(args, "alpha", 1.f);

        if (!pPage->IsParsed())
            pPage->ParseContent();
        pPage->AddImage((LPCWSTR)csImage, fLeft, fBottom, fW, fH,
                        (std::max)(0.f, (std::min)(1.f, fAlpha)), NULL);
        pPage->GenerateContent();
        pPage->Release();

        out.ok = true;
        out.data["docId"] = (LPCSTR)_UnicodeToUtf8(csDocId);
        out.data["page"] = nPage;
        out.summary.Format(AGENT_TXT(L"已把图片放入第 %d 页。", L"Image placed on page %d."), nPage);
        return true;
    }
};

class CSavePdfTool : public IAgentTool
{
public:
    LPCSTR Name() const override { return "save_pdf"; }
    int Ring() const override { return 2; }
    bool RunsOnUiThread() const override { return false; }
    bool NeedsConfirm() const override { return true; }
    bool Reversible() const override { return false; }

    bool Validate(const Json::Value& args, CString& err) const override
    {
        if (_JsonStr(args, "docId").IsEmpty())
        {
            err = AGENT_TXT(L"save_pdf 需要 docId。", L"save_pdf requires docId.");
            return false;
        }
        if (_JsonStr(args, "outputPath").IsEmpty())
        {
            err = AGENT_TXT(L"save_pdf 需要 outputPath。", L"save_pdf requires outputPath.");
            return false;
        }
        return true;
    }

    bool Execute(const Json::Value& args, AgentToolResult& out) override
    {
        const CString csDocId = _JsonStr(args, "docId");
        IPDF_Document* pDoc = CAgentDocStore::Instance().Get(csDocId);
        if (pDoc == NULL)
        {
            _Fail(out, "not_found", AGENT_TXT(L"文档句柄不存在或已关闭。", L"Document handle is missing or closed."));
            return false;
        }

        const CString csOutput = _JsonStr(args, "outputPath");
        CString csCode, csMsg;
        if (!AgentPdfUtil::SaveDocument(pDoc, csOutput, _JsonBool(args, "overwrite", false),
                                        csCode, csMsg))
        {
            out.ok = false;
            out.errorCode = csCode;
            out.errorMessage = csMsg;
            return false;
        }

        out.ok = true;
        out.data["path"] = (LPCSTR)_UnicodeToUtf8(csOutput);
        out.summary = AGENT_TXT(L"已保存 PDF。", L"PDF saved.");
        return true;
    }
};

class CExtractFieldsTool : public IAgentTool
{
public:
    LPCSTR Name() const override { return "extract_fields"; }
    int Ring() const override { return 1; }
    bool RunsOnUiThread() const override { return false; }
    bool NeedsConfirm() const override { return true; }
    bool Reversible() const override { return false; }

    bool Validate(const Json::Value& args, CString& err) const override
    {
        if (!args.isObject() || !args.isMember("items") || !args["items"].isArray() ||
            args["items"].size() == 0)
        {
            err = AGENT_TXT(L"extract_fields 需要非空的 items。", L"extract_fields requires a non-empty items array.");
            return false;
        }
        return true;
    }

    bool Execute(const Json::Value& args, AgentToolResult& out) override
    {
        const Json::Value& items = args["items"];

        Json::Value arrFields(Json::arrayValue);
        if (args.isMember("fields") && args["fields"].isArray() && args["fields"].size() > 0)
        {
            arrFields = args["fields"];
        }
        else
        {
            arrFields.append("year");
            arrFields.append("firstAuthor");
            arrFields.append("title");
            arrFields.append("conclusion");
        }

        Json::Value jsRequest(Json::objectValue);
        jsRequest["items"] = Json::Value(Json::arrayValue);
        jsRequest["fields"] = arrFields;
        const CString csLanguage = _JsonStr(args, "language");
        if (!csLanguage.IsEmpty())
            jsRequest["language"] = (LPCSTR)_UnicodeToUtf8(csLanguage);

        struct InItem { CString id; CString path; CString name; };
        std::vector<InItem> arrInputs;
        int nSent = 0;

        for (Json::ArrayIndex i = 0; i < items.size(); ++i)
        {
            const Json::Value& item = items[i];
            if (!item.isObject())
                continue;

            InItem in;
            in.path = _JsonStr(item, "path");
            in.name = _JsonStr(item, "name");
            in.id   = _JsonStr(item, "id");
            if (in.id.IsEmpty())
                in.id = in.path;
            if (in.name.IsEmpty() && !in.path.IsEmpty())
            {
                const int nSep = (std::max)(in.path.ReverseFind(L'\\'),
                                            in.path.ReverseFind(L'/'));
                in.name = (nSep >= 0) ? in.path.Mid(nSep + 1) : in.path;
            }
            arrInputs.push_back(in);

            CString csText = _JsonStr(item, "text");
            bool bHasText = !csText.IsEmpty();
            if (!bHasText && !in.path.IsEmpty())
            {
                CString csRead;
                const bool bOpened = _ReadTextForFile(in.path, 12000, csRead, bHasText);
                if (!bOpened)
                    _Warn(out, (CString(AGENT_TXT(L"无法读取：", L"Could not read: ")) + in.path).GetString());
                else if (!bHasText)
                    _Warn(out, (CString(AGENT_TXT(L"没有文字层，已跳过抽取：", L"No text layer, extraction skipped: ")) + in.path).GetString());
                csText = csRead;
            }

            if (csText.IsEmpty())
                continue;

            Json::Value reqItem(Json::objectValue);
            reqItem["id"] = (LPCSTR)_UnicodeToUtf8(in.id);
            reqItem["title"] = (LPCSTR)_UnicodeToUtf8(_JsonStr(item, "title", (LPCWSTR)in.name));
            reqItem["text"] = (LPCSTR)_UnicodeToUtf8(csText);
            jsRequest["items"].append(reqItem);
            ++nSent;
        }

        if (nSent == 0)
        {
            _Fail(out, "no_text_layer", AGENT_TXT(L"没有可抽取的文本；可能需要 OCR。", L"No extractable text; OCR may be required."));
            return false;
        }

        Json::Value jsResponse;
        CString csCode, csMsg;
        if (!CAgentService::Instance().ExtractFields(jsRequest, jsResponse, csCode, csMsg))
        {
            out.ok = false;
            out.errorCode = csCode;
            out.errorMessage = csMsg;
            return false;
        }

        std::map<std::string, Json::Value> resultById;
        const Json::Value& results = jsResponse["items"];
        if (results.isArray())
        {
            for (Json::ArrayIndex i = 0; i < results.size(); ++i)
            {
                const CString csId = _JsonStr(results[i], "id");
                if (csId.IsEmpty())
                    continue;
                resultById[std::string(_UnicodeToUtf8(csId).GetString())] = results[i]["fields"];
            }
        }

        Json::Value arrOut(Json::arrayValue);
        for (size_t i = 0; i < arrInputs.size(); ++i)
        {
            Json::Value itemOut(Json::objectValue);
            itemOut["id"] = (LPCSTR)_UnicodeToUtf8(arrInputs[i].id);
            itemOut["path"] = (LPCSTR)_UnicodeToUtf8(arrInputs[i].path);
            itemOut["name"] = (LPCSTR)_UnicodeToUtf8(arrInputs[i].name);

            CStringA aId = _UnicodeToUtf8(arrInputs[i].id);
            auto it = resultById.find(std::string(aId.GetString(), aId.GetLength()));
            if (it != resultById.end())
            {
                for (Json::ArrayIndex f = 0; f < arrFields.size(); ++f)
                {
                    if (!arrFields[f].isString())
                        continue;
                    const CStringA aField(arrFields[f].asCString());
                    const Json::Value& fields = it->second;
                    Json::Value v = fields.isMember(aField.GetString())
                                        ? fields[aField.GetString()]
                                        : Json::Value();
                    itemOut[aField.GetString()] =
                        v.isString() ? Json::Value(v.asCString()) : Json::Value("");
                }
            }
            arrOut.append(itemOut);
        }

        out.ok = true;
        out.data["items"] = arrOut;
        out.data["count"] = (int)arrOut.size();
        out.summary.Format(AGENT_TXT(L"已抽取 %d 篇文档的字段。", L"Extracted fields from %d documents."), (int)arrOut.size());
        return true;
    }
};

class CProposeRenamesTool : public IAgentTool
{
public:
    LPCSTR Name() const override { return "propose_renames"; }
    int Ring() const override { return 0; }
    bool RunsOnUiThread() const override { return false; }
    bool NeedsConfirm() const override { return false; }
    bool Reversible() const override { return false; }

    bool Validate(const Json::Value& args, CString& err) const override
    {
        if (!args.isObject() || !args.isMember("items") || !args["items"].isArray() ||
            args["items"].size() == 0)
        {
            err = AGENT_TXT(L"propose_renames 需要非空的 items。", L"propose_renames requires a non-empty items array.");
            return false;
        }
        return true;
    }

    bool Execute(const Json::Value& args, AgentToolResult& out) override
    {
        CString csCode, csMsg;
        if (!AgentRename::Propose(args, out.data, csCode, csMsg))
        {
            out.ok = false;
            out.errorCode = csCode;
            out.errorMessage = csMsg;
            return false;
        }
        out.ok = true;
        const int nReady = _JsonInt(out.data, "readyCount", 0);
        const int nCount = _JsonInt(out.data, "count", 0);
        out.summary.Format(AGENT_TXT(L"已生成 %d 条改名建议，其中 %d 条可执行。", L"Generated %d rename suggestions, %d ready."), nCount, nReady);
        return true;
    }
};

class CRenameFilesTool : public IAgentTool
{
public:
    LPCSTR Name() const override { return "rename_files"; }
    int Ring() const override { return 2; }
    bool RunsOnUiThread() const override { return false; }
    bool NeedsConfirm() const override { return true; }
    bool Reversible() const override { return true; }

    bool Validate(const Json::Value& args, CString& err) const override
    {
        if (!args.isObject() || !args.isMember("renames") || !args["renames"].isArray())
        {
            err = AGENT_TXT(L"rename_files 需要 renames 数组。", L"rename_files requires a renames array.");
            return false;
        }
        return true;
    }

    bool Execute(const Json::Value& args, AgentToolResult& out) override
    {
        CString csCode, csMsg;
        if (!AgentRename::Apply(args, out.data, csCode, csMsg))
        {
            out.ok = false;
            out.errorCode = csCode;
            out.errorMessage = csMsg;
            return false;
        }
        out.ok = true;
        const int nRenamed = _JsonInt(out.data, "renamed", 0);
        const int nSkipped = _JsonInt(out.data, "skipped", 0);
        out.summary.Format(AGENT_TXT(L"已改名 %d 个文件，跳过 %d 个。", L"Renamed %d files, skipped %d."), nRenamed, nSkipped);
        return true;
    }
};



CString _ColumnLabel(const CString& csKey)
{
    CString csOut;
    bool bCapNext = true;
    for (int i = 0; i < csKey.GetLength(); ++i)
    {
        wchar_t ch = csKey[i];
        if (ch == L'_' || ch == L'-')
        {
            if (!csOut.IsEmpty() && csOut[csOut.GetLength() - 1] != L' ')
                csOut += L' ';
            bCapNext = true;
            continue;
        }
        if (bCapNext)
        {
            ch = (wchar_t)towupper(ch);
            bCapNext = false;
        }
        else if (i > 0 && iswupper(ch) &&
                 (iswlower(csKey[i - 1]) || iswdigit(csKey[i - 1])))
        {
            csOut += L' ';
        }
        csOut += ch;
    }
    return csOut;
}

Json::Value _DeriveColumns(const Json::Value& items)
{
    Json::Value columns(Json::arrayValue);
    std::vector<CString> keys;
    static const LPCSTR s_reserved[] = {
        "path", "from", "to", "status", "reason", "id", "newPath",
        "name", "docId", "ok", "errorCode", "errorMessage",
    };

    for (Json::ArrayIndex i = 0; i < items.size(); ++i)
    {
        const Json::Value& item = items[i];
        if (!item.isObject())
            continue;
        for (auto it = item.begin(); it != item.end(); ++it)
        {
            if (!(it->isString() || it->isInt() || it->isNumeric() || it->isBool()))
                continue;
            const CString csKey = _Utf8ToUnicode(CStringA(it.key().asCString()));
            if (csKey.IsEmpty())
                continue;

            bool bReserved = false;
            for (size_t r = 0; r < sizeof(s_reserved) / sizeof(s_reserved[0]); ++r)
            {
                if (csKey.CompareNoCase(CString(s_reserved[r])) == 0) { bReserved = true; break; }
            }
            if (bReserved)
                continue;

            bool bSeen = false;
            for (size_t k = 0; k < keys.size(); ++k)
            {
                if (keys[k] == csKey) { bSeen = true; break; }
            }
            if (!bSeen)
                keys.push_back(csKey);
        }
    }

    for (size_t k = 0; k < keys.size(); ++k)
    {
        Json::Value col(Json::objectValue);
        col["key"] = (LPCSTR)_UnicodeToUtf8(keys[k]);
        col["label"] = (LPCSTR)_UnicodeToUtf8(_ColumnLabel(keys[k]));
        columns.append(col);
    }
    return columns;
}


CString _UniqueOutputPath(const CString& csPath)
{
    if (GetFileAttributes(csPath) == INVALID_FILE_ATTRIBUTES)
        return csPath;

    const CString csExt = AgentPdfUtil::FileExt(csPath);
    const CString csStem = csExt.IsEmpty()
        ? csPath : csPath.Left(csPath.GetLength() - csExt.GetLength());

    for (int n = 1; n < 1000; ++n)
    {
        CString csCandidate;
        csCandidate.Format(L"%s_%d%s", (LPCWSTR)csStem, n, (LPCWSTR)csExt);
        if (GetFileAttributes(csCandidate) == INVALID_FILE_ATTRIBUTES)
            return csCandidate;
    }
    return csPath;
}


bool _BuildColumnsReport(const Json::Value& args, const CString& csOutput, AgentToolResult& out)
{
    const Json::Value& items = args["items"];
    const Json::Value& columns = args["columns"];
    const CString csLang = _JsonStr(args, "language");
    const bool bZh = csLang.Left(2).CompareNoCase(L"zh") == 0;

    const CString csBaseOutput = csOutput;
    const CString csFinalOutput = _UniqueOutputPath(csOutput);
    const CString csBaseExt = AgentPdfUtil::FileExt(csBaseOutput);
    const CString csBaseStem = csBaseExt.IsEmpty()
        ? csBaseOutput : csBaseOutput.Left(csBaseOutput.GetLength() - csBaseExt.GetLength());
    CString csReportPrefix = csBaseStem + L"_";

    
    auto isSelf = [&](const Json::Value& item) -> bool {
        CString csPaths[2] = { _JsonStr(item, "path"), _JsonStr(item, "newPath") };
        for (int i = 0; i < 2; ++i)
        {
            const CString& csPath = csPaths[i];
            if (csPath.IsEmpty()) continue;
            if (csPath.CompareNoCase(csBaseOutput) == 0 ||
                csPath.CompareNoCase(csFinalOutput) == 0)
                return true;

            const CString csExt = AgentPdfUtil::FileExt(csPath);
            if (!csExt.IsEmpty() && csExt.CompareNoCase(csBaseExt) != 0)
                continue;
            const CString csStem = csExt.IsEmpty()
                ? csPath : csPath.Left(csPath.GetLength() - csExt.GetLength());
            if (csStem.CompareNoCase(csBaseStem) == 0)
                return true;
            if (csStem.GetLength() > csReportPrefix.GetLength() &&
                csStem.Left(csReportPrefix.GetLength()).CompareNoCase(csReportPrefix) == 0)
            {
                const CString csSuffix = csStem.Mid(csReportPrefix.GetLength());
                bool bDigits = !csSuffix.IsEmpty();
                for (int k = 0; k < csSuffix.GetLength(); ++k)
                    if (!iswdigit(csSuffix[k])) { bDigits = false; break; }
                if (bDigits) return true;
            }
        }
        return false;
    };
    int nItems = 0;
    for (Json::ArrayIndex i = 0; i < items.size(); ++i)
        if (!isSelf(items[i])) ++nItems;

    CString csTitle = _JsonStr(args, "title");
    if (csTitle.IsEmpty())
        csTitle = bZh ? CString(L"报告") : CString(L"Report");

    Json::Value build(Json::objectValue);
    build["outputPath"] = (LPCSTR)_UnicodeToUtf8(csFinalOutput);
    build["overwrite"] = _JsonBool(args, "overwrite", true);
    build["pageSize"] = "A4";
    build["blocks"] = Json::Value(Json::arrayValue);

    Json::Value heading(Json::objectValue);
    heading["type"] = "heading";
    heading["text"] = (LPCSTR)_UnicodeToUtf8(csTitle);
    heading["size"] = 20;
    build["blocks"].append(heading);

    Json::Value meta(Json::objectValue);
    meta["type"] = "text";
    CString csMeta;
    csMeta.Format(bZh ? L"生成时间：%s    共 %d 项" : L"Generated: %s    %d items",
                  (LPCWSTR)_NowTextForReport(), nItems);
    meta["text"] = (LPCSTR)_UnicodeToUtf8(csMeta);
    meta["size"] = 10;
    build["blocks"].append(meta);

    Json::Value table(Json::objectValue);
    table["type"] = "table";
    table["size"] = 9;
    table["headers"] = Json::Value(Json::arrayValue);
    for (Json::ArrayIndex c = 0; c < columns.size(); ++c)
    {
        CString csLabel;
        if (columns[c].isString())
            csLabel = _CellText(columns[c]);
        else
        {
            csLabel = _JsonStr(columns[c], "label");
            if (csLabel.IsEmpty())
                csLabel = _JsonStr(columns[c], "key");
        }
        table["headers"].append((LPCSTR)_UnicodeToUtf8(csLabel));
    }
    table["rows"] = Json::Value(Json::arrayValue);
    for (Json::ArrayIndex i = 0; i < items.size(); ++i)
    {
        if (isSelf(items[i])) continue;
        Json::Value row(Json::arrayValue);
        for (Json::ArrayIndex c = 0; c < columns.size(); ++c)
        {
            const CString csKey = columns[c].isString()
                ? _CellText(columns[c]) : _JsonStr(columns[c], "key");
            row.append((LPCSTR)_UnicodeToUtf8(_JsonStr(items[i], (LPCSTR)_UnicodeToUtf8(csKey))));
        }
        table["rows"].append(row);
    }
    build["blocks"].append(table);

    const CString csHeadingKey = _JsonStr(args, "headingKey");
    const CString csBodyKey = _JsonStr(args, "bodyKey");
    const Json::Value& detailFields = args["detailFields"];
    const bool bHasSections = (detailFields.isArray() && detailFields.size() > 0) ||
                               !csBodyKey.IsEmpty();
    if (bHasSections)
    {
        Json::Value pageBreak(Json::objectValue);
        pageBreak["type"] = "pageBreak";
        build["blocks"].append(pageBreak);
    }
    for (Json::ArrayIndex i = 0; bHasSections && i < items.size(); ++i)
    {
        const Json::Value& item = items[i];
        if (isSelf(item)) continue;
        CString csHeading = _JsonStr(item, (LPCSTR)_UnicodeToUtf8(csHeadingKey));
        if (csHeading.IsEmpty() && columns.size() > 0)
            csHeading = _JsonStr(item, (LPCSTR)_UnicodeToUtf8(_JsonStr(columns[0], "key")));
        if (csHeading.IsEmpty())
            csHeading = _JsonStr(item, "name");

        Json::Value itemTitle(Json::objectValue);
        itemTitle["type"] = "heading";
        itemTitle["text"] = (LPCSTR)_UnicodeToUtf8(csHeading);
        itemTitle["size"] = 14;
        build["blocks"].append(itemTitle);

        CString csMetaLine;
        if (detailFields.isArray())
        {
            for (Json::ArrayIndex d = 0; d < detailFields.size(); ++d)
            {
                CString csKey, csLabel;
                if (detailFields[d].isString())
                {
                    csKey = _CellText(detailFields[d]);
                    csLabel = csKey;
                }
                else
                {
                    csKey = _JsonStr(detailFields[d], "key");
                    csLabel = _JsonStr(detailFields[d], "label");
                    if (csLabel.IsEmpty()) csLabel = csKey;
                }
                const CString csVal = _JsonStr(item, (LPCSTR)_UnicodeToUtf8(csKey));
                if (csVal.IsEmpty()) continue;
                if (!csMetaLine.IsEmpty()) csMetaLine += L"  |  ";
                csMetaLine += csLabel + L": " + csVal;
            }
        }
        if (!csMetaLine.IsEmpty())
        {
            Json::Value metaLine(Json::objectValue);
            metaLine["type"] = "text";
            metaLine["text"] = (LPCSTR)_UnicodeToUtf8(csMetaLine);
            metaLine["size"] = 9;
            metaLine["color"] = "gray";
            build["blocks"].append(metaLine);
        }

        const CString csBody = _JsonStr(item, (LPCSTR)_UnicodeToUtf8(csBodyKey));
        if (!csBody.IsEmpty())
        {
            Json::Value body(Json::objectValue);
            body["type"] = "text";
            body["text"] = (LPCSTR)_UnicodeToUtf8(csBody);
            body["size"] = 10;
            build["blocks"].append(body);
        }

        Json::Value spacer(Json::objectValue);
        spacer["type"] = "spacer";
        spacer["height"] = 16;
        build["blocks"].append(spacer);
    }

    CString csCode, csMsg;
    int nPages = 0;
    if (!_BuildPdf(build, csFinalOutput, csCode, csMsg, nPages, out))
    {
        out.ok = false;
        out.errorCode = csCode;
        out.errorMessage = csMsg;
        return false;
    }

    out.ok = true;
    out.data["path"] = (LPCSTR)_UnicodeToUtf8(csFinalOutput);
    out.data["pages"] = nPages;
    out.data["items"] = nItems;
    out.summary.Format(AGENT_TXT(L"已生成报告 PDF，共 %d 页。", L"Report PDF created, %d pages."), nPages);
    return true;
}

class CBuildReportPdfTool : public IAgentTool
{
public:
    LPCSTR Name() const override { return "build_report_pdf"; }
    int Ring() const override { return 2; }
    bool RunsOnUiThread() const override { return false; }
    bool NeedsConfirm() const override { return true; }
    bool Reversible() const override { return false; }

    bool Validate(const Json::Value& args, CString& err) const override
    {
        if (_JsonStr(args, "outputPath").IsEmpty())
        {
            err = AGENT_TXT(L"build_report_pdf 需要 outputPath。", L"build_report_pdf requires outputPath.");
            return false;
        }
        if (!args.isObject() || !args.isMember("items") || !args["items"].isArray() ||
            args["items"].size() == 0)
        {
            err = AGENT_TXT(L"build_report_pdf 需要非空的 items。", L"build_report_pdf requires a non-empty items array.");
            return false;
        }
        return true;
    }

    bool Execute(const Json::Value& args, AgentToolResult& out) override
    {
        const CString csOutput = _JsonStr(args, "outputPath");
        const Json::Value& items = args["items"];

        
        Json::Value argsUse = args;
        if (!argsUse.isMember("columns") || !argsUse["columns"].isArray() ||
            argsUse["columns"].size() == 0)
        {
            argsUse["columns"] = _DeriveColumns(items);
        }
        if (argsUse["columns"].isArray() && argsUse["columns"].size() > 0)
            return _BuildColumnsReport(argsUse, csOutput, out);

        
        out.ok = false;
        out.errorCode = "no_columns";
        out.errorMessage = AGENT_TXT(L"报告没有可渲染的字段；请让计划提供 columns。",
                                     L"The report has no renderable fields; the plan must provide columns.");
        return false;
    }
};



} 





CAgentToolRegistry& CAgentToolRegistry::Instance()
{
    static CAgentToolRegistry s_registry;
    return s_registry;
}

CAgentToolRegistry::~CAgentToolRegistry()
{
    for (auto it = m_tools.begin(); it != m_tools.end(); ++it)
        delete it->second;
    m_tools.clear();
}

void CAgentToolRegistry::Register(IAgentTool* pTool)
{
    if (pTool == NULL)
        return;

    const std::string key(pTool->Name());
    auto it = m_tools.find(key);
    if (it != m_tools.end())
    {
        delete it->second;
        it->second = pTool;
    }
    else
    {
        m_tools[key] = pTool;
    }
}

IAgentTool* CAgentToolRegistry::Find(LPCSTR pszName) const
{
    if (pszName == NULL)
        return NULL;
    auto it = m_tools.find(std::string(pszName));
    return (it == m_tools.end()) ? NULL : it->second;
}

void CAgentToolRegistry::GetAll(std::vector<IAgentTool*>& arrOut) const
{
    arrOut.clear();
    for (auto it = m_tools.begin(); it != m_tools.end(); ++it)
        arrOut.push_back(it->second);
}

void CAgentToolRegistry::RegisterBuiltins()
{
    if (!m_tools.empty())
        return;

    Register(new COpenPdfTool());
    Register(new CGetPdfInfoTool());
    Register(new CReadPdfTextTool());
    Register(new CClosePdfTool());
    Register(new CListFilesTool());
    Register(new CReadImageTool());
    Register(new CCreatePdfTool());
    Register(new CImagesToPdfTool());
    Register(new CAddImageToPdfTool());
    Register(new CSavePdfTool());
    Register(new CExtractFieldsTool());
    Register(new CProposeRenamesTool());
    Register(new CRenameFilesTool());
    Register(new CBuildReportPdfTool());
    Register(CreateExportDataTool());
    Register(CreateExportDocumentTool());
    Register(CreateExportImageTool());
    Register(CreateExportPdfTool());
    Register(CreateExportArchiveTool());
    Register(CreateDocCommandTool());
}
