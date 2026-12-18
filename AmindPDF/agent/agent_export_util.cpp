#include "pch.h"
#include "agent_export_util.h"
#include "agent_text.h"
#include "agent_pdf_util.h"
#include "agent_doc_store.h"

#include "providersdk/include/arkopdf/Text.h"

#include <shlobj.h>

#include <algorithm>
#include <cerrno>
#include <cmath>
#include <cstdio>
#include <cwchar>
#include <cwctype>
#include <mutex>
#include <string>
#include <vector>

namespace AgentExportUtil
{





CString JsStr(const Json::Value& js, LPCSTR pszKey, LPCWSTR pszDef)
{
    if (!js.isObject() || !js.isMember(pszKey) || !js[pszKey].isString())
        return CString(pszDef != NULL ? pszDef : L"");
    return _Utf8ToUnicode(CStringA(js[pszKey].asCString()));
}

bool JsBool(const Json::Value& js, LPCSTR pszKey, bool bDef)
{
    if (!js.isObject() || !js.isMember(pszKey))
        return bDef;
    const Json::Value& v = js[pszKey];
    if (v.isBool())
        return v.asBool();
    if (v.isNumeric())
        return v.asInt() != 0;
    return bDef;
}

int JsInt(const Json::Value& js, LPCSTR pszKey, int nDef)
{
    if (!js.isObject() || !js.isMember(pszKey) || !js[pszKey].isNumeric())
        return nDef;
    return js[pszKey].asInt();
}

double JsDouble(const Json::Value& js, LPCSTR pszKey, double dDef)
{
    if (!js.isObject() || !js.isMember(pszKey) || !js[pszKey].isNumeric())
        return dDef;
    return js[pszKey].asDouble();
}

CString JsonText(const Json::Value& v)
{
    if (v.isString())
        return _Utf8ToUnicode(CStringA(v.asCString()));
    if (v.isBool())
        return v.asBool() ? CString(L"true") : CString(L"false");
    if (v.isInt())
    {
        CString cs;
        cs.Format(L"%d", v.asInt());
        return cs;
    }
    if (v.isUInt())
    {
        CString cs;
        cs.Format(L"%u", v.asUInt());
        return cs;
    }
    if (v.isInt64())
    {
        CString cs;
        cs.Format(L"%I64d", (long long)v.asInt64());
        return cs;
    }
    if (v.isUInt64())
    {
        CString cs;
        cs.Format(L"%I64u", (unsigned long long)v.asUInt64());
        return cs;
    }
    if (v.isDouble())
    {
        CString cs;
        cs.Format(L"%.15g", v.asDouble());
        return cs;
    }
    if (v.isObject() || v.isArray())
    {
        Json::FastWriter writer;
        CString cs = _Utf8ToUnicode(CStringA(writer.write(v).c_str()));
        while (!cs.IsEmpty() &&
               (cs[cs.GetLength() - 1] == L'\r' || cs[cs.GetLength() - 1] == L'\n'))
            cs = cs.Left(cs.GetLength() - 1);
        return cs;
    }
    return CString();
}





std::string U8(const CString& cs)
{
    CStringA a = _UnicodeToUtf8(cs);
    return std::string(a.GetString(), (size_t)a.GetLength());
}

CString Wide(const std::string& utf8)
{
    return _Utf8ToUnicode(CStringA(utf8.c_str()));
}

std::string XmlEscape(const std::string& s, bool bAttr)
{
    std::string out;
    out.reserve(s.size());
    for (size_t i = 0; i < s.size(); ++i)
    {
        const unsigned char c = (unsigned char)s[i];
        if (c < 0x20 && c != '\t' && c != '\n' && c != '\r')
            continue;
        switch (c)
        {
        case '&':  out += "&amp;"; break;
        case '<':  out += "&lt;"; break;
        case '>':  out += "&gt;"; break;
        case '"':  out += bAttr ? "&quot;" : "\""; break;
        case '\'': out += bAttr ? "&apos;" : "'"; break;
        default:   out += (char)c; break;
        }
    }
    return out;
}

std::string MdEscape(const std::string& s)
{
    std::string out;
    for (size_t i = 0; i < s.size(); ++i)
    {
        const char c = s[i];
        if (c == '\\')
            out += "\\\\";
        else if (c == '|')
            out += "\\|";
        else if (c == '\r')
        {
            if (i + 1 < s.size() && s[i + 1] == '\n')
                ++i;
            out += "<br>";
        }
        else if (c == '\n')
            out += "<br>";
        else
            out += c;
    }
    return out;
}

std::string RtfEscape(const CString& cs)
{
    std::string out;
    for (int i = 0; i < cs.GetLength(); ++i)
    {
        const wchar_t ch = cs[i];
        switch (ch)
        {
        case L'\\': out += "\\\\"; break;
        case L'{':  out += "\\{"; break;
        case L'}':  out += "\\}"; break;
        case L'\r':
            if (i + 1 < cs.GetLength() && cs[i + 1] == L'\n')
                ++i;
            out += "\\par\n";
            break;
        case L'\n': out += "\\par\n"; break;
        case L'\t': out += "\\tab "; break;
        default:
            if (ch < 0x20)
            {
                out += ' ';
            }
            else if (ch < 0x80)
            {
                out += (char)ch;
            }
            else
            {
                int v = (int)ch;
                if (v > 32767)
                    v -= 65536;
                char szBuf[16];
                sprintf_s(szBuf, sizeof(szBuf), "\\u%d?", v);
                out += szBuf;
            }
            break;
        }
    }
    return out;
}

std::string Base64Encode(const std::vector<unsigned char>& data)
{
    static const char* s_table =
        "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

    std::string out;
    out.reserve(((data.size() + 2) / 3) * 4);

    size_t i = 0;
    while (i + 2 < data.size())
    {
        const unsigned int n = ((unsigned int)data[i] << 16) |
                               ((unsigned int)data[i + 1] << 8) |
                               (unsigned int)data[i + 2];
        out += s_table[(n >> 18) & 0x3F];
        out += s_table[(n >> 12) & 0x3F];
        out += s_table[(n >> 6) & 0x3F];
        out += s_table[n & 0x3F];
        i += 3;
    }

    const size_t nRemain = data.size() - i;
    if (nRemain == 1)
    {
        const unsigned int n = (unsigned int)data[i] << 16;
        out += s_table[(n >> 18) & 0x3F];
        out += s_table[(n >> 12) & 0x3F];
        out += "==";
    }
    else if (nRemain == 2)
    {
        const unsigned int n = ((unsigned int)data[i] << 16) |
                               ((unsigned int)data[i + 1] << 8);
        out += s_table[(n >> 18) & 0x3F];
        out += s_table[(n >> 12) & 0x3F];
        out += s_table[(n >> 6) & 0x3F];
        out += "=";
    }
    return out;
}

CString EncLabel(const CString& csEncoding)
{
    CString e = csEncoding;
    e.MakeLower();
    if (e.Left(6) == L"utf-16")
        return CString(L"utf-16");
    return CString(L"utf-8");
}

std::vector<unsigned char> EncodeText(const std::string& utf8,
                                      const CString& csEncoding, bool bDefaultBom)
{
    CString enc = csEncoding;
    enc.Trim();
    enc.MakeLower();
    if (enc.IsEmpty())
        enc = bDefaultBom ? CString(L"utf-8-bom") : CString(L"utf-8");

    std::vector<unsigned char> out;

    if (enc == L"utf-16le" || enc == L"utf-16" || enc == L"utf16le")
    {
        out.push_back(0xFF);
        out.push_back(0xFE);
        const CString cs = Wide(utf8);
        for (int i = 0; i < cs.GetLength(); ++i)
        {
            const unsigned int ch = (unsigned int)cs[i];
            out.push_back((unsigned char)(ch & 0xFF));
            out.push_back((unsigned char)((ch >> 8) & 0xFF));
        }
        return out;
    }

    if (enc == L"utf-16be" || enc == L"utf16be")
    {
        out.push_back(0xFE);
        out.push_back(0xFF);
        const CString cs = Wide(utf8);
        for (int i = 0; i < cs.GetLength(); ++i)
        {
            const unsigned int ch = (unsigned int)cs[i];
            out.push_back((unsigned char)((ch >> 8) & 0xFF));
            out.push_back((unsigned char)(ch & 0xFF));
        }
        return out;
    }

    if (enc == L"utf-8-bom" || enc == L"utf8-bom")
    {
        out.push_back(0xEF);
        out.push_back(0xBB);
        out.push_back(0xBF);
    }

    out.insert(out.end(), utf8.begin(), utf8.end());
    return out;
}





namespace
{
std::mutex s_userPathMutex;
CString s_desktop;
CString s_documents;

CString _ShellFolder(int nCsidl)
{
    wchar_t buf[MAX_PATH] = { 0 };
    if (SHGetFolderPathW(NULL, nCsidl, NULL, 0, buf) == S_OK)
        return CString(buf);
    return CString();
}

bool _RemapPrefix(CString& csPath, const CString& csPrefix, const CString& csTarget)
{
    if (csPrefix.IsEmpty() || csTarget.IsEmpty())
        return false;
    if (csPath.CompareNoCase(csPrefix) == 0)
    {
        csPath = csTarget;
        return true;
    }

    CString csWithSep = csPrefix;
    if (csWithSep[csWithSep.GetLength() - 1] != L'\\')
        csWithSep += L'\\';
    if (csPath.GetLength() > csWithSep.GetLength() &&
        csPath.Left(csWithSep.GetLength()).CompareNoCase(csWithSep) == 0)
    {
        const CString csRel = csPath.Mid(csWithSep.GetLength());
        csPath = csTarget;
        if (!csRel.IsEmpty())
        {
            if (csPath[csPath.GetLength() - 1] != L'\\')
                csPath += L'\\';
            csPath += csRel;
        }
        return true;
    }
    return false;
}
} 

void SetUserPaths(const CString& csDesktop, const CString& csDocuments)
{
    std::lock_guard<std::mutex> lock(s_userPathMutex);
    s_desktop = csDesktop;
    s_documents = csDocuments;
    while (!s_desktop.IsEmpty() && s_desktop.GetLength() > 3 &&
           s_desktop[s_desktop.GetLength() - 1] == L'\\')
        s_desktop = s_desktop.Left(s_desktop.GetLength() - 1);
    while (!s_documents.IsEmpty() && s_documents.GetLength() > 3 &&
           s_documents[s_documents.GetLength() - 1] == L'\\')
        s_documents = s_documents.Left(s_documents.GetLength() - 1);
}

void ClearUserPaths()
{
    std::lock_guard<std::mutex> lock(s_userPathMutex);
    s_desktop.Empty();
    s_documents.Empty();
}

CString UserDesktopPath()
{
    std::lock_guard<std::mutex> lock(s_userPathMutex);
    if (s_desktop.IsEmpty())
        s_desktop = _ShellFolder(CSIDL_DESKTOPDIRECTORY);
    return s_desktop;
}

CString ExpandEnvPath(const CString& csPath)
{
    CString cs = csPath;
    cs.Trim();
    if (cs.Left(1) == L"~")
        cs = CString(L"%USERPROFILE%") + cs.Mid(1);

    const DWORD nNeed = ExpandEnvironmentStringsW(cs, NULL, 0);
    if (nNeed > 0)
    {
        std::vector<wchar_t> buf((size_t)nNeed + 1, 0);
        if (ExpandEnvironmentStringsW(cs, buf.data(), nNeed + 1) > 0)
            cs = CString(buf.data());
    }

    cs.Replace(L'/', L'\\');
    return cs;
}

CString NormalizeUserOutput(const CString& csPath, bool& bIsDirectory,
                            CString& csWarning)
{
    bIsDirectory = false;
    csWarning.Empty();

    CString cs = ExpandEnvPath(csPath);
    if (cs.IsEmpty())
        return cs;

    const CString csPub = _ShellFolder(CSIDL_COMMON_DESKTOPDIRECTORY);
    const CString csDesktop = UserDesktopPath();

    bool bRemapped = _RemapPrefix(cs, csPub, csDesktop);
    if (!bRemapped)
        bRemapped = _RemapPrefix(cs, CString(L"C:\\Users\\Public\\Desktop"), csDesktop);
    if (bRemapped)
    {
        csWarning = AGENT_TXT(L"已将公共桌面改写为当前用户桌面。",
                              L"Public Desktop was rewritten to the current user's Desktop.");
    }

    const DWORD dwAttr = GetFileAttributesW(cs);
    if (dwAttr != INVALID_FILE_ATTRIBUTES && (dwAttr & FILE_ATTRIBUTE_DIRECTORY) != 0)
        bIsDirectory = true;
    if (!cs.IsEmpty() && (cs[cs.GetLength() - 1] == L'\\' || cs[cs.GetLength() - 1] == L'/'))
        bIsDirectory = true;

    while (cs.GetLength() > 3 && (cs[cs.GetLength() - 1] == L'\\' || cs[cs.GetLength() - 1] == L'/'))
        cs = cs.Left(cs.GetLength() - 1);

    return cs;
}

bool VerifyFileWritten(const CString& csPath, CString& csErrorMsg)
{
    csErrorMsg.Empty();
    if (csPath.IsEmpty())
    {
        csErrorMsg = AGENT_TXT(L"输出路径为空。", L"The output path is empty.");
        return false;
    }

    const DWORD dwAttr = GetFileAttributesW(csPath);
    if (dwAttr == INVALID_FILE_ATTRIBUTES || (dwAttr & FILE_ATTRIBUTE_DIRECTORY) != 0)
    {
        csErrorMsg = AGENT_TXT(L"输出文件未生成：", L"The output file was not created: ") + csPath;
        return false;
    }
    if (FileSize(csPath) <= 0)
    {
        csErrorMsg = AGENT_TXT(L"输出文件为空：", L"The output file is empty: ") + csPath;
        return false;
    }
    return true;
}

CString FileExt(const CString& csPath)
{
    return AgentPdfUtil::FileExt(csPath);
}

CString StripExt(const CString& csPath)
{
    const CString csExt = FileExt(csPath);
    return csExt.IsEmpty() ? csPath : csPath.Left(csPath.GetLength() - csExt.GetLength());
}

CString DirOf(const CString& csPath)
{
    int nSep = csPath.ReverseFind(L'\\');
    const int nSep2 = csPath.ReverseFind(L'/');
    if (nSep2 > nSep)
        nSep = nSep2;
    if (nSep <= 0)
        return CString();
    return csPath.Left(nSep);
}

CString UniqueOutputPath(const CString& csPath)
{
    if (GetFileAttributes(csPath) == INVALID_FILE_ATTRIBUTES)
        return csPath;

    const CString csExt = FileExt(csPath);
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

bool EnsureParent(const CString& csPath, CString& csErrorMsg)
{
    return AgentPdfUtil::EnsureParentDirExists(csPath, csErrorMsg);
}

bool IsExisting(const CString& csPath)
{
    return GetFileAttributes(csPath) != INVALID_FILE_ATTRIBUTES;
}

long long FileSize(const CString& csPath)
{
    WIN32_FILE_ATTRIBUTE_DATA fad;
    if (!GetFileAttributesExW(csPath, GetFileExInfoStandard, &fad))
        return -1;
    return (long long)(((ULONGLONG)fad.nFileSizeHigh << 32) | fad.nFileSizeLow);
}

CString NormFormat(const CString& csIn)
{
    CString cs = csIn;
    cs.Trim();
    cs.MakeLower();
    if (cs == L"htm")      cs = L"html";
    if (cs == L"markdown") cs = L"md";
    if (cs == L"jpg")      cs = L"jpeg";
    if (cs == L"tif")      cs = L"tiff";
    if (cs == L"text")     cs = L"txt";
    return cs;
}

bool IsDataFormat(const CString& f)
{
    return f == L"xlsx" || f == L"csv" || f == L"tsv" || f == L"json" ||
           f == L"md" || f == L"html" || f == L"xml";
}

bool IsDocFormat(const CString& f)
{
    return f == L"txt" || f == L"md" || f == L"html" || f == L"docx" ||
           f == L"rtf" || f == L"pdf";
}

bool IsImageFormat(const CString& f)
{
    return f == L"png" || f == L"jpeg" || f == L"webp" || f == L"tiff" ||
           f == L"bmp";
}

CString FormatFromExt(const CString& csExtIn)
{
    CString cs = csExtIn;
    cs.MakeLower();
    if (cs == L".xlsx") return CString(L"xlsx");
    if (cs == L".csv")  return CString(L"csv");
    if (cs == L".tsv")  return CString(L"tsv");
    if (cs == L".json") return CString(L"json");
    if (cs == L".md" || cs == L".markdown") return CString(L"md");
    if (cs == L".html" || cs == L".htm")    return CString(L"html");
    if (cs == L".xml")  return CString(L"xml");
    if (cs == L".txt")  return CString(L"txt");
    if (cs == L".docx") return CString(L"docx");
    if (cs == L".rtf")  return CString(L"rtf");
    if (cs == L".pdf")  return CString(L"pdf");
    if (cs == L".png")  return CString(L"png");
    if (cs == L".jpg" || cs == L".jpeg") return CString(L"jpeg");
    if (cs == L".webp") return CString(L"webp");
    if (cs == L".tif" || cs == L".tiff") return CString(L"tiff");
    if (cs == L".bmp")  return CString(L"bmp");
    return CString();
}

CString ExtForFormat(const CString& csFormat)
{
    if (csFormat == L"jpeg") return CString(L"jpg");
    if (csFormat == L"tiff") return CString(L"tiff");
    return csFormat;
}

bool ExtMatchesFormat(const CString& csExtIn, const CString& csFormat)
{
    CString cs = csExtIn;
    cs.MakeLower();
    if (csFormat == L"jpeg") return cs == L".jpg" || cs == L".jpeg";
    if (csFormat == L"tiff") return cs == L".tif" || cs == L".tiff";
    if (csFormat == L"md")   return cs == L".md" || cs == L".markdown";
    if (csFormat == L"html") return cs == L".html" || cs == L".htm";
    return cs == L"." + csFormat;
}

bool NormalizeOutput(const CString& csOutputPath, const CString& csFormat,
                     bool , CString& csBaseOut, AgentToolResult& out)
{
    csBaseOut = csOutputPath;
    const CString csExt = FileExt(csBaseOut);
    if (csExt.IsEmpty())
    {
        csBaseOut += L"." + ExtForFormat(csFormat);
        return true;
    }
    if (!ExtMatchesFormat(csExt, csFormat))
    {
        csBaseOut = StripExt(csBaseOut) + L"." + ExtForFormat(csFormat);
        out.warnings.push_back(AGENT_TXT(L"输出后缀与 format 不一致，已按 format 改写。",
                                         L"Output extension did not match the format; it was replaced."));
    }
    return true;
}





bool WriteBytes(const CString& csPath, const std::vector<unsigned char>& bytes,
                CString& csErrorMsg)
{
    HANDLE h = CreateFileW(csPath, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS,
                           FILE_ATTRIBUTE_NORMAL, NULL);
    if (h == INVALID_HANDLE_VALUE)
    {
        csErrorMsg = AGENT_TXT(L"无法创建输出文件：", L"Could not create the output file: ") + csPath;
        return false;
    }

    size_t nOff = 0;
    while (nOff < bytes.size())
    {
        const size_t nRemain = bytes.size() - nOff;
        const DWORD nChunk = (DWORD)(nRemain > (1u << 20) ? (1u << 20) : nRemain);
        DWORD nWritten = 0;
        if (!WriteFile(h, bytes.data() + nOff, nChunk, &nWritten, NULL) ||
            nWritten != nChunk)
        {
            CloseHandle(h);
            DeleteFileW(csPath);
            csErrorMsg = AGENT_TXT(L"写入文件失败：", L"Failed to write the file: ") + csPath;
            return false;
        }
        nOff += nWritten;
    }

    CloseHandle(h);

    CString csVerifyErr;
    if (!VerifyFileWritten(csPath, csVerifyErr))
    {
        DeleteFileW(csPath);
        csErrorMsg = csVerifyErr;
        return false;
    }
    return true;
}

bool WriteText(const CString& csPath, const std::string& utf8,
               const CString& csEncoding, bool bDefaultBom, CString& csErrorMsg)
{
    const std::vector<unsigned char> bytes = EncodeText(utf8, csEncoding, bDefaultBom);
    return WriteBytes(csPath, bytes, csErrorMsg);
}

bool ReadFileBytes(const CString& csPath, std::vector<unsigned char>& bytes,
                   CString& csErrorMsg)
{
    bytes.clear();
    HANDLE h = CreateFileW(csPath, GENERIC_READ, FILE_SHARE_READ, NULL,
                           OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (h == INVALID_HANDLE_VALUE)
    {
        csErrorMsg = AGENT_TXT(L"无法读取文件：", L"Could not read the file: ") + csPath;
        return false;
    }

    LARGE_INTEGER liSize;
    if (!GetFileSizeEx(h, &liSize) || liSize.QuadPart < 0)
    {
        CloseHandle(h);
        csErrorMsg = AGENT_TXT(L"无法读取文件大小。", L"Could not read the file size.");
        return false;
    }

    bytes.reserve((size_t)liSize.QuadPart);
    unsigned char buf[64 * 1024];
    DWORD nRead = 0;
    while (ReadFile(h, buf, sizeof(buf), &nRead, NULL) && nRead > 0)
        bytes.insert(bytes.end(), buf, buf + nRead);
    CloseHandle(h);
    return true;
}

bool ReadFileUtf8(const CString& csPath, std::string& utf8, CString& csErrorMsg)
{
    std::vector<unsigned char> bytes;
    if (!ReadFileBytes(csPath, bytes, csErrorMsg))
        return false;
    size_t nStart = 0;
    if (bytes.size() >= 3 && bytes[0] == 0xEF && bytes[1] == 0xBB && bytes[2] == 0xBF)
        nStart = 3;
    utf8.assign((const char*)bytes.data() + nStart, bytes.size() - nStart);
    return true;
}





bool ResolveDoc(const Json::Value& args, IPDF_Document*& pDoc, CString& csDocId,
                bool& bTemp, AgentToolResult& out)
{
    pDoc = NULL;
    csDocId.Empty();
    bTemp = false;

    const CString csId = JsStr(args, "docId");
    if (!csId.IsEmpty())
    {
        pDoc = CAgentDocStore::Instance().Get(csId);
        if (pDoc == NULL)
        {
            out.ok = false;
            out.errorCode = "not_found";
            out.errorMessage = AGENT_TXT(L"文档句柄不存在或已关闭。", L"Document handle is missing or closed.");
            return false;
        }
        csDocId = csId;
        return true;
    }

    const CString csPath = JsStr(args, "path");
    if (csPath.IsEmpty())
    {
        out.ok = false;
        out.errorCode = "invalid_args";
        out.errorMessage = AGENT_TXT(L"需要 docId 或 path。", L"docId or path is required.");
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
        out.ok = false;
        out.errorCode = "internal";
        out.errorMessage = AGENT_TXT(L"打开文档后无法取得句柄。", L"Failed to obtain a document handle.");
        return false;
    }
    return true;
}

void CloseTempDoc(const CString& csDocId, bool bTemp)
{
    if (bTemp && !csDocId.IsEmpty())
        CAgentDocStore::Instance().Close(csDocId);
}

static bool _AddPage(std::vector<int>& arr, int nPage, int nPageCount)
{
    if (nPage < 1 || nPage > nPageCount)
        return false;
    const int nIndex = nPage - 1;
    if (std::find(arr.begin(), arr.end(), nIndex) == arr.end())
        arr.push_back(nIndex);
    return true;
}

bool ParsePages(const CString& csSpec, int nPageCount, std::vector<int>& arrOut,
                CString& csErrorMsg)
{
    arrOut.clear();
    csErrorMsg.Empty();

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
        const int nComma = cs.Find(L',', nStart);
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
        csErrorMsg = AGENT_TXT(L"页码范围无效或全部超出文档页数。",
                               L"Invalid page range or all pages are out of bounds.");
        return false;
    }
    return true;
}

CString ExtractPageText(IPDF_Document* pDoc, int nPageIndex, bool& bHasText)
{
    bHasText = false;
    IPDF_Page* pPage = pDoc->GetPage(nPageIndex);
    if (pPage == NULL)
        return CString();

    if (!pPage->IsParsed())
        pPage->ParseContent();

    IPDF_PageText* pText = pPage->GetPageText();
    if (pText == NULL)
    {
        pPage->Release();
        return CString();
    }

    
    
    
    
    
    
    CString csResult;
    int nProbe = 0;
    const int nNeed = pText->GetAllText_Unicode(NULL, &nProbe);
    if (nNeed > 0)
    {
        std::vector<wchar_t> buf((size_t)nNeed + 1, 0);
        int nCap = nNeed + 1;
        const int nCopied = pText->GetAllText_Unicode(buf.data(), &nCap);
        if (nCopied > 0)
        {
            buf[(size_t)nCopied] = 0;
            csResult = CString(buf.data(), nCopied);
        }
    }

    
    
    
    
    if (csResult.IsEmpty())
    {
        pText->ParseText();
        const int nChars = pText->CountChars();
        if (nChars > 0)
        {
            const wchar_t* psz = pText->GetSelectedChars(0, nChars - 1);
            if (psz != NULL)
                csResult = psz;
        }
    }

    csResult.Trim();
    bHasText = !csResult.IsEmpty();

    pText->Release();
    pPage->Release();
    return csResult;
}





bool IsSelfItem(const Json::Value& item, const CString& csBaseOutput)
{
    if (!item.isObject())
        return false;

    const CString csBaseExt = FileExt(csBaseOutput);
    const CString csBaseStem = csBaseExt.IsEmpty()
        ? csBaseOutput : csBaseOutput.Left(csBaseOutput.GetLength() - csBaseExt.GetLength());
    const CString csPrefix = csBaseStem + L"_";

    const LPCSTR s_keys[] = { "path", "newPath" };
    for (size_t i = 0; i < sizeof(s_keys) / sizeof(s_keys[0]); ++i)
    {
        if (!item.isMember(s_keys[i]) || !item[s_keys[i]].isString())
            continue;

        const CString csPath = _Utf8ToUnicode(CStringA(item[s_keys[i]].asCString()));
        if (csPath.IsEmpty())
            continue;
        if (csPath.CompareNoCase(csBaseOutput) == 0)
            return true;

        const CString csExt = FileExt(csPath);
        if (csExt.IsEmpty() || csExt.CompareNoCase(csBaseExt) != 0)
            continue;

        const CString csStem = csPath.Left(csPath.GetLength() - csExt.GetLength());
        if (csStem.CompareNoCase(csBaseStem) == 0)
            return true;

        if (csStem.GetLength() > csPrefix.GetLength() &&
            csStem.Left(csPrefix.GetLength()).CompareNoCase(csPrefix) == 0)
        {
            const CString csSuffix = csStem.Mid(csPrefix.GetLength());
            bool bDigits = !csSuffix.IsEmpty();
            for (int k = 0; k < csSuffix.GetLength(); ++k)
            {
                if (!iswdigit(csSuffix[k]))
                {
                    bDigits = false;
                    break;
                }
            }
            if (bDigits)
                return true;
        }
    }
    return false;
}

} 
