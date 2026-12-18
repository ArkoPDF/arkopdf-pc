#include "pch.h"
#include "agent_export_archive.h"
#include "agent_export_util.h"
#include "agent_zip.h"
#include "agent_text.h"

#include "providersdk/include/arkopdf/Text.h"

#include <algorithm>
#include <map>
#include <set>
#include <string>
#include <vector>

using namespace AgentExportUtil;

namespace
{

const int kMaxEntries = 50000;

CString _FileName(const CString& csPath)
{
    int nSep = csPath.ReverseFind(L'\\');
    const int nSep2 = csPath.ReverseFind(L'/');
    if (nSep2 > nSep)
        nSep = nSep2;
    return (nSep >= 0) ? csPath.Mid(nSep + 1) : csPath;
}

CString _NowText()
{
    SYSTEMTIME st;
    GetLocalTime(&st);
    CString cs;
    cs.Format(L"%04d-%02d-%02d %02d:%02d:%02d",
              st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond);
    return cs;
}

struct SrcFile
{
    CString csFullPath;
    std::string name;     
    unsigned long crc;
    unsigned long size;
    bool bDir;

    SrcFile() : crc(0), size(0), bDir(false) {}
};

CString _NormalizePath(const CString& csPath)
{
    if (csPath.IsEmpty())
        return CString();
    DWORD nLen = GetFullPathNameW(csPath, 0, NULL, NULL);
    if (nLen == 0)
        return csPath;
    std::vector<wchar_t> buf((size_t)nLen + 1, 0);
    const DWORD nWritten = GetFullPathNameW(csPath, nLen + 1, buf.data(), NULL);
    if (nWritten == 0 || nWritten > nLen)
        return csPath;
    CString csOut(buf.data());
    csOut.Replace(L'/', L'\\');
    return csOut;
}

bool _IsUnder(const CString& csPath, const CString& csBase)
{
    if (csBase.IsEmpty())
        return false;
    CString csPrefix = csBase;
    if (csPrefix[csPrefix.GetLength() - 1] != L'\\')
        csPrefix += L'\\';
    return csPath.GetLength() > csPrefix.GetLength() &&
           csPath.Left(csPrefix.GetLength()).CompareNoCase(csPrefix) == 0;
}

std::string _RelativeName(const CString& csPath, const CString& csBase, const CString& csName)
{
    CString csRel;
    if (!csName.IsEmpty())
    {
        csRel = csName;
    }
    else if (!csBase.IsEmpty() &&
             (_IsUnder(csPath, csBase) || csPath.CompareNoCase(csBase) == 0))
    {
        if (csPath.CompareNoCase(csBase) == 0)
            csRel = L"";
        else
            csRel = csPath.Mid(csBase.GetLength() +
                               ((csBase[csBase.GetLength() - 1] == L'\\') ? 0 : 1));
    }
    else
    {
        const int nSep = (std::max)(csPath.ReverseFind(L'\\'), csPath.ReverseFind(L'/'));
        csRel = (nSep >= 0) ? csPath.Mid(nSep + 1) : csPath;
    }

    
    CString csNorm = csRel;
    csNorm.Replace(L'\\', L'/');
    std::string out;
    int nStart = 0;
    while (nStart <= csNorm.GetLength())
    {
        int nEnd = csNorm.Find(L'/', nStart);
        CString csPart = (nEnd < 0) ? csNorm.Mid(nStart)
                                    : csNorm.Mid(nStart, nEnd - nStart);
        csPart.Trim();
        nStart = (nEnd < 0) ? csNorm.GetLength() + 1 : nEnd + 1;

        if (csPart.IsEmpty() || csPart == L"." || csPart == L"..")
            continue;
        if (csPart.Find(L':') >= 0)
            continue;
        if (!out.empty())
            out += "/";
        out += U8(csPart);
    }
    return out;
}

std::string _UniqueEntry(std::set<std::string>& used, const std::string& name)
{
    std::string base = name;
    if (!used.empty() && used.find(base) != used.end())
    {
        const size_t nDot = base.find_last_of('.');
        const size_t nSlash = base.find_last_of('/');
        const bool bHasExt = nDot != std::string::npos &&
                             (nSlash == std::string::npos || nDot > nSlash);
        const std::string stem = bHasExt ? base.substr(0, nDot) : base;
        const std::string ext = bHasExt ? base.substr(nDot) : std::string();

        for (int n = 1; n < 10000; ++n)
        {
            std::string candidate = stem + "_" + std::to_string(n) + ext;
            if (used.find(candidate) == used.end())
            {
                base = candidate;
                break;
            }
        }
    }
    used.insert(base);
    return base;
}

bool _IsOutputFamily(const CString& csPath, const CString& csBaseOutput)
{
    if (csPath.CompareNoCase(csBaseOutput) == 0)
        return true;

    const CString csExt = FileExt(csBaseOutput);
    const CString csStem = StripExt(csBaseOutput);
    if (FileExt(csPath).CompareNoCase(csExt) != 0)
        return false;

    const CString csPathStem = StripExt(csPath);
    if (csPathStem.CompareNoCase(csStem) == 0)
        return true;

    const CString csPrefix = csStem + L"_";
    if (csPathStem.GetLength() > csPrefix.GetLength() &&
        csPathStem.Left(csPrefix.GetLength()).CompareNoCase(csPrefix) == 0)
    {
        const CString csSuffix = csPathStem.Mid(csPrefix.GetLength());
        bool bDigits = !csSuffix.IsEmpty();
        for (int i = 0; i < csSuffix.GetLength(); ++i)
        {
            if (!iswdigit(csSuffix[i]))
            {
                bDigits = false;
                break;
            }
        }
        if (bDigits)
            return true;
    }
    return false;
}

bool _ComputeCrc(const CString& csPath, unsigned long& nCrc, unsigned long& nSize)
{
    nCrc = 0;
    nSize = 0;

    HANDLE h = CreateFileW(csPath, GENERIC_READ, FILE_SHARE_READ, NULL,
                           OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (h == INVALID_HANDLE_VALUE)
        return false;

    unsigned long crc = AgentZip::Crc32Begin();
    unsigned char buf[64 * 1024];
    DWORD nRead = 0;
    unsigned long long nTotal = 0;
    while (ReadFile(h, buf, sizeof(buf), &nRead, NULL) && nRead > 0)
    {
        crc = AgentZip::Crc32Update(crc, buf, nRead);
        nTotal += nRead;
    }
    CloseHandle(h);

    nCrc = AgentZip::Crc32End(crc);
    nSize = (unsigned long)nTotal;
    return true;
}

void _CollectDir(const CString& csDir, const CString& csRoot, bool bRecursive,
                 const CString& csOutputBase, std::vector<SrcFile>& files,
                 int& nCount)
{
    if (nCount >= kMaxEntries)
        return;

    CString csQuery = csDir;
    if (!csQuery.IsEmpty() && csQuery[csQuery.GetLength() - 1] != L'\\')
        csQuery += L'\\';
    csQuery += L"*";

    const size_t nBefore = files.size();
    bool bHadChild = false;

    WIN32_FIND_DATAW fd;
    HANDLE hFind = FindFirstFileW(csQuery, &fd);
    if (hFind != INVALID_HANDLE_VALUE)
    {
        do
        {
            if (wcscmp(fd.cFileName, L".") == 0 || wcscmp(fd.cFileName, L"..") == 0)
                continue;
            if ((fd.dwFileAttributes & (FILE_ATTRIBUTE_HIDDEN | FILE_ATTRIBUTE_SYSTEM)) != 0)
                continue;

            CString csFull = csDir;
            if (!csFull.IsEmpty() && csFull[csFull.GetLength() - 1] != L'\\')
                csFull += L'\\';
            csFull += fd.cFileName;

            if ((fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0)
            {
                if (bRecursive)
                {
                    const size_t nSubBefore = files.size();
                    _CollectDir(csFull, csRoot, bRecursive, csOutputBase, files, nCount);
                    if (files.size() > nSubBefore)
                        bHadChild = true;
                }
                continue;
            }

            if (_IsOutputFamily(_NormalizePath(csFull), csOutputBase))
                continue;

            SrcFile f;
            f.csFullPath = csFull;
            f.name = _RelativeName(_NormalizePath(csFull), csRoot, CString());
            if (f.name.empty())
            {
                f.name = U8(CString(fd.cFileName));
            }
            if (!_ComputeCrc(csFull, f.crc, f.size))
                continue;
            files.push_back(f);
            ++nCount;
            if (nCount >= kMaxEntries)
                break;
        } while (FindNextFileW(hFind, &fd));
        FindClose(hFind);
    }

    if (bRecursive && files.size() == nBefore && !bHadChild)
    {
        
        SrcFile d;
        d.bDir = true;
        d.name = _RelativeName(_NormalizePath(csDir), csRoot, CString());
        if (!d.name.empty())
        {
            d.name += "/";
            files.push_back(d);
        }
    }
}

class ZipWriter
{
public:
    ZipWriter() : m_h(INVALID_HANDLE_VALUE), m_offset(0)
    {
        AgentZip::DosTimeDate(m_time, m_date);
    }

    ~ZipWriter()
    {
        if (m_h != INVALID_HANDLE_VALUE)
            CloseHandle(m_h);
    }

    bool Open(const CString& csPath)
    {
        m_h = CreateFileW(csPath, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS,
                          FILE_ATTRIBUTE_NORMAL, NULL);
        return m_h != INVALID_HANDLE_VALUE;
    }

    bool AddMemory(const std::string& name, const std::string& data)
    {
        const unsigned long crc =
            AgentZip::Crc32((const unsigned char*)data.data(), data.size());
        return _AddHeader(name, crc, (unsigned long)data.size()) &&
               _Write(data.data(), (DWORD)data.size());
    }

    bool AddFile(const SrcFile& f)
    {
        if (f.bDir)
            return _AddHeader(f.name, 0, 0);

        if (!_AddHeader(f.name, f.crc, f.size))
            return false;

        HANDLE h = CreateFileW(f.csFullPath, GENERIC_READ, FILE_SHARE_READ, NULL,
                               OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
        if (h == INVALID_HANDLE_VALUE)
            return false;

        unsigned char buf[64 * 1024];
        DWORD nRead = 0;
        bool bOk = true;
        while (ReadFile(h, buf, sizeof(buf), &nRead, NULL) && nRead > 0)
        {
            if (!_Write(buf, nRead))
            {
                bOk = false;
                break;
            }
        }
        CloseHandle(h);
        return bOk;
    }

    bool Finish()
    {
        const unsigned long cdOffset = m_offset;
        for (size_t i = 0; i < m_recs.size(); ++i)
        {
            const Rec& r = m_recs[i];
            std::vector<unsigned char> hdr;
            AgentZip::Append32(hdr, 0x02014b50UL);
            AgentZip::Append16(hdr, 20);
            AgentZip::Append16(hdr, 20);
            AgentZip::Append16(hdr, 0x0800);
            AgentZip::Append16(hdr, 0);
            AgentZip::Append16(hdr, m_time);
            AgentZip::Append16(hdr, m_date);
            AgentZip::Append32(hdr, r.crc);
            AgentZip::Append32(hdr, r.size);
            AgentZip::Append32(hdr, r.size);
            AgentZip::Append16(hdr, (unsigned int)r.name.size());
            AgentZip::Append16(hdr, 0);
            AgentZip::Append16(hdr, 0);
            AgentZip::Append16(hdr, 0);
            AgentZip::Append16(hdr, 0);
            AgentZip::Append32(hdr, 0);
            AgentZip::Append32(hdr, r.offset);
            hdr.insert(hdr.end(), r.name.begin(), r.name.end());
            if (!_Write(hdr.data(), (DWORD)hdr.size()))
                return false;
        }

        const unsigned long cdSize = m_offset - cdOffset;
        std::vector<unsigned char> eocd;
        AgentZip::Append32(eocd, 0x06054b50UL);
        AgentZip::Append16(eocd, 0);
        AgentZip::Append16(eocd, 0);
        AgentZip::Append16(eocd, (unsigned int)m_recs.size());
        AgentZip::Append16(eocd, (unsigned int)m_recs.size());
        AgentZip::Append32(eocd, cdSize);
        AgentZip::Append32(eocd, cdOffset);
        AgentZip::Append16(eocd, 0);
        if (!_Write(eocd.data(), (DWORD)eocd.size()))
            return false;

        CloseHandle(m_h);
        m_h = INVALID_HANDLE_VALUE;
        return true;
    }

private:
    struct Rec
    {
        std::string name;
        unsigned long crc;
        unsigned long size;
        unsigned long offset;
    };

    bool _Write(const void* pData, DWORD nLen)
    {
        if (m_h == INVALID_HANDLE_VALUE)
            return false;
        const unsigned char* p = (const unsigned char*)pData;
        DWORD nDone = 0;
        while (nDone < nLen)
        {
            DWORD nWritten = 0;
            if (!WriteFile(m_h, p + nDone, nLen - nDone, &nWritten, NULL) || nWritten == 0)
                return false;
            nDone += nWritten;
        }
        m_offset += nLen;
        return true;
    }

    bool _AddHeader(const std::string& name, unsigned long crc, unsigned long size)
    {
        Rec r;
        r.name = name;
        r.crc = crc;
        r.size = size;
        r.offset = m_offset;

        std::vector<unsigned char> hdr;
        AgentZip::Append32(hdr, 0x04034b50UL);
        AgentZip::Append16(hdr, 20);
        AgentZip::Append16(hdr, 0x0800);
        AgentZip::Append16(hdr, 0);
        AgentZip::Append16(hdr, m_time);
        AgentZip::Append16(hdr, m_date);
        AgentZip::Append32(hdr, crc);
        AgentZip::Append32(hdr, size);
        AgentZip::Append32(hdr, size);
        AgentZip::Append16(hdr, (unsigned int)name.size());
        AgentZip::Append16(hdr, 0);
        hdr.insert(hdr.end(), name.begin(), name.end());

        if (!_Write(hdr.data(), (DWORD)hdr.size()))
            return false;

        m_recs.push_back(r);
        return true;
    }

    HANDLE m_h;
    unsigned long m_offset;
    unsigned int m_time;
    unsigned int m_date;
    std::vector<Rec> m_recs;
};

} 

namespace AgentExportArchive
{

bool Export(const Json::Value& args, AgentToolResult& out)
{
    CString csOutput = JsStr(args, "outputPath");
    if (csOutput.IsEmpty())
    {
        out.ok = false;
        out.errorCode = "invalid_args";
        out.errorMessage = AGENT_TXT(L"export_archive 需要 outputPath。",
                                     L"export_archive requires outputPath.");
        return false;
    }

    bool bOutIsDir = false;
    CString csOutWarn;
    csOutput = NormalizeUserOutput(csOutput, bOutIsDir, csOutWarn);
    if (!csOutWarn.IsEmpty())
        out.warnings.push_back(csOutWarn);
    if (bOutIsDir)
        csOutput += L"\\archive.zip";

    CString csBase;
    NormalizeOutput(csOutput, L"zip", false, csBase, out);
    CString csParentErr;
    if (!EnsureParent(csBase, csParentErr))
    {
        out.ok = false;
        out.errorCode = "output_dir_missing";
        out.errorMessage = csParentErr;
        return false;
    }
    const CString csFinal = UniqueOutputPath(csBase);

    const bool bRecursive = JsBool(args, "recursive", true);
    const bool bIncludeEmptyDirs = JsBool(args, "includeEmptyDirs", true);
    const bool bManifest = JsBool(args, "manifest", true);
    const CString csBaseDir = JsStr(args, "baseDir");
    const CString csNormBase = csBaseDir.IsEmpty() ? CString() : _NormalizePath(csBaseDir);
    const CString csOutputBase = csBase;

    std::vector<SrcFile> files;
    std::set<std::string> usedNames;
    int nCount = 0;

    const CString csRoot = JsStr(args, "root");
    if (!csRoot.IsEmpty())
    {
        const CString csNormRoot = _NormalizePath(csRoot);
        if (!IsExisting(csNormRoot))
        {
            out.ok = false;
            out.errorCode = "file_not_found";
            out.errorMessage = AGENT_TXT(L"root 目录不存在。", L"The root directory does not exist.");
            return false;
        }
        _CollectDir(csNormRoot, csNormBase.IsEmpty() ? csNormRoot : csNormBase,
                    bRecursive, csOutputBase, files, nCount);
    }

    const Json::Value* pItems = NULL;
    if (args["items"].isArray())
        pItems = &args["items"];
    else if (args["sources"].isArray())
        pItems = &args["sources"];

    if (pItems != NULL)
    {
        for (Json::ArrayIndex i = 0; i < pItems->size() && nCount < kMaxEntries; ++i)
        {
            CString csPath = (*pItems)[i].isString()
                ? Wide((*pItems)[i].asCString())
                : JsStr((*pItems)[i], "path");
            CString csName = (*pItems)[i].isObject()
                ? JsStr((*pItems)[i], "name") : CString();
            if (csPath.IsEmpty())
                continue;

            const CString csNorm = _NormalizePath(csPath);
            if (!IsExisting(csNorm))
            {
                out.warnings.push_back(AGENT_TXT(L"源文件不存在，已跳过：", L"Source file not found; skipped: ") + csPath);
                continue;
            }

            const DWORD dwAttr = GetFileAttributesW(csNorm);
            if ((dwAttr & FILE_ATTRIBUTE_DIRECTORY) != 0)
            {
                const CString csDirRoot = csName.IsEmpty() ? csNorm : CString();
                _CollectDir(csNorm, csDirRoot, bRecursive, csOutputBase, files, nCount);
                continue;
            }

            if (_IsOutputFamily(csNorm, csOutputBase))
                continue;

            SrcFile f;
            f.csFullPath = csNorm;
            f.name = _RelativeName(csNorm, csNormBase, csName);
            if (f.name.empty())
                f.name = U8(_FileName(csNorm));
            if (!_ComputeCrc(csNorm, f.crc, f.size))
            {
                out.warnings.push_back(AGENT_TXT(L"无法读取文件，已跳过：", L"Could not read the file; skipped: ") + csPath);
                continue;
            }
            files.push_back(f);
            ++nCount;
        }
    }

    if (files.empty())
    {
        out.ok = false;
        out.errorCode = "empty_items";
        out.errorMessage = AGENT_TXT(L"没有可打包的文件。", L"There are no files to archive.");
        return false;
    }

    
    for (size_t i = 0; i < files.size(); ++i)
    {
        if (!bIncludeEmptyDirs && files[i].bDir)
        {
            files.erase(files.begin() + i);
            --i;
            continue;
        }
        files[i].name = _UniqueEntry(usedNames, files[i].name);
    }

    const CString csCompression = JsStr(args, "compression", L"store");
    if (csCompression.CompareNoCase(L"deflate") == 0)
    {
        out.warnings.push_back(AGENT_TXT(L"当前构建未链接 zlib，deflate 已回退为 stored（文件仍可正常解压）。",
                                         L"This build has no zlib linked; deflate fell back to stored (still valid)."));
    }

    ZipWriter writer;
    if (!writer.Open(csFinal))
    {
        out.ok = false;
        out.errorCode = "write_failed";
        out.errorMessage = AGENT_TXT(L"无法创建 ZIP 文件。", L"Could not create the ZIP file.");
        return false;
    }

    bool bOk = true;

    if (bManifest)
    {
        Json::Value manifest(Json::objectValue);
        manifest["archive"] = (LPCSTR)_UnicodeToUtf8(_FileName(csFinal));
        manifest["generated"] = (LPCSTR)_UnicodeToUtf8(_NowText());
        manifest["compression"] = "store";
        manifest["entries"] = Json::Value(Json::arrayValue);

        for (size_t i = 0; i < files.size(); ++i)
        {
            Json::Value e(Json::objectValue);
            e["name"] = files[i].name;
            e["size"] = (double)files[i].size;
            char szCrc[16];
            sprintf_s(szCrc, sizeof(szCrc), "%08lx", files[i].crc);
            e["crc32"] = szCrc;
            e["directory"] = files[i].bDir;
            manifest["entries"].append(e);
        }

        Json::StyledWriter w;
        std::string js = w.write(manifest);
        if (js.empty() || js[js.size() - 1] != '\n')
            js += "\n";
        bOk = writer.AddMemory("manifest.json", js);
    }

    for (size_t i = 0; i < files.size() && bOk; ++i)
        bOk = writer.AddFile(files[i]);

    if (bOk)
        bOk = writer.Finish();

    if (!bOk)
    {
        DeleteFileW(csFinal);
        out.ok = false;
        out.errorCode = "write_failed";
        out.errorMessage = AGENT_TXT(L"写入 ZIP 失败。", L"Failed to write the ZIP archive.");
        return false;
    }

    CString csVerifyErr;
    if (!VerifyFileWritten(csFinal, csVerifyErr))
    {
        DeleteFileW(csFinal);
        out.ok = false;
        out.errorCode = "write_failed";
        out.errorMessage = csVerifyErr;
        return false;
    }

    int nFiles = 0, nDirs = 0;
    for (size_t i = 0; i < files.size(); ++i)
    {
        if (files[i].bDir)
            ++nDirs;
        else
            ++nFiles;
    }

    out.ok = true;
    out.data["path"] = (LPCSTR)_UnicodeToUtf8(csFinal);
    out.data["format"] = "zip";
    out.data["files"] = nFiles;
    out.data["directories"] = nDirs;
    out.data["bytes"] = (double)FileSize(csFinal);
    out.data["manifest"] = bManifest;
    out.summary.Format(AGENT_TXT(L"已打包 %d 个文件到 ZIP。", L"Archived %d files into a ZIP."), nFiles);
    return true;
}

} 

namespace
{
class CExportArchiveTool : public IAgentTool
{
public:
    LPCSTR Name() const override { return "export_archive"; }
    int Ring() const override { return 2; }
    bool RunsOnUiThread() const override { return false; }
    bool NeedsConfirm() const override { return true; }
    bool Reversible() const override { return false; }

    bool Validate(const Json::Value& args, CString& err) const override
    {
        if (AgentExportUtil::JsStr(args, "outputPath").IsEmpty())
        {
            err = AGENT_TXT(L"export_archive 需要 outputPath。", L"export_archive requires outputPath.");
            return false;
        }
        const bool bHasRoot = !AgentExportUtil::JsStr(args, "root").IsEmpty();
        const bool bHasItems = (args["items"].isArray() && args["items"].size() > 0) ||
                               (args["sources"].isArray() && args["sources"].size() > 0);
        if (!bHasRoot && !bHasItems)
        {
            err = AGENT_TXT(L"export_archive 需要 root 或 items/sources。",
                            L"export_archive requires root or items/sources.");
            return false;
        }
        return true;
    }

    bool Execute(const Json::Value& args, AgentToolResult& out) override
    {
        return AgentExportArchive::Export(args, out);
    }
};
}

IAgentTool* CreateExportArchiveTool()
{
    return new CExportArchiveTool();
}
