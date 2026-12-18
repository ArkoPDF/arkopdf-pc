#include "pch.h"
#include "agent_text.h"
#include "agent_rename.h"
#include "agent_pdf_util.h"

#include "providersdk/include/arkopdf/Text.h"

#include <map>
#include <set>
#include <string>
#include <vector>

#include <shlobj.h>

namespace AgentRename
{
namespace
{
const int kMaxStemChars = 120;
const int kMaxSuffixTries = 999;

CString _JsStr(const Json::Value& js, LPCSTR pszKey, LPCWSTR pszDef = L"")
{
    if (!js.isObject() || !js.isMember(pszKey) || !js[pszKey].isString())
        return CString(pszDef != NULL ? pszDef : L"");
    return _Utf8ToUnicode(CStringA(js[pszKey].asCString()));
}

CString _JsValueText(const Json::Value& js, LPCSTR pszKey)
{
    if (!js.isObject() || !js.isMember(pszKey))
        return CString();
    const Json::Value& v = js[pszKey];
    if (v.isString())
        return CString(v.asCString());
    if (v.isInt())
    {
        CString cs;
        cs.Format(L"%d", v.asInt());
        return cs;
    }
    if (v.isNumeric())
    {
        CString cs;
        cs.Format(L"%g", v.asDouble());
        return cs;
    }
    return CString();
}

CString _AppDataDir()
{
    wchar_t szPath[MAX_PATH] = { 0 };
    if (!SHGetSpecialFolderPathW(NULL, szPath, CSIDL_APPDATA, TRUE))
        return CString();
    return CString(szPath) + L"\\ArkoPDF\\agent";
}

bool _EnsureDir(const CString& csDir)
{
    if (csDir.IsEmpty())
        return false;
    const int rc = SHCreateDirectoryExW(NULL, csDir, NULL);
    return rc == ERROR_SUCCESS || rc == ERROR_ALREADY_EXISTS ||
           rc == ERROR_FILE_EXISTS;
}

CString _JournalDir()
{
    return _AppDataDir() + L"\\runs";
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

CString _RunId()
{
    SYSTEMTIME st;
    GetLocalTime(&st);
    CString cs;
    cs.Format(L"run-%04d%02d%02d-%02d%02d%02d-%lu",
              st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond,
              (unsigned long)GetCurrentProcessId());
    return cs;
}

CString _JournalPath(const CString& csRunId)
{
    return _JournalDir() + L"\\" + csRunId + L"\\rename-journal.json";
}

bool _WriteJsonAtomic(const CString& csPath, const Json::Value& js, CString& csErr)
{
    csErr.Empty();

    int nSep = csPath.ReverseFind(L'\\');
    const int nSep2 = csPath.ReverseFind(L'/');
    if (nSep2 > nSep) nSep = nSep2;
    if (nSep <= 0)
    {
        csErr = AGENT_TXT(L"journal 路径无效。", L"Invalid journal path.");
        return false;
    }
    if (!_EnsureDir(csPath.Left(nSep)))
    {
        csErr = AGENT_TXT(L"无法创建 journal 目录。", L"Could not create journal folder.");
        return false;
    }

    Json::FastWriter writer;
    const std::string utf8 = writer.write(js);
    const CString csTmp = csPath + L".tmp";

    CFile file;
    if (!file.Open(csTmp, CFile::modeCreate | CFile::modeWrite | CFile::shareExclusive))
    {
        csErr = AGENT_TXT(L"无法写入 journal。", L"Could not write journal.");
        return false;
    }
    file.Write(utf8.c_str(), (UINT)utf8.size());
    file.Close();

    if (!::MoveFileExW(csTmp, csPath, MOVEFILE_REPLACE_EXISTING))
    {
        ::DeleteFileW(csTmp);
        csErr = AGENT_TXT(L"无法保存 journal。", L"Could not save journal.");
        return false;
    }
    return true;
}

bool _ReadJson(const CString& csPath, Json::Value& js, CString& csErr)
{
    csErr.Empty();
    CFile file;
    if (!file.Open(csPath, CFile::modeRead | CFile::shareDenyNone))
    {
        csErr = AGENT_TXT(L"找不到该次的改名记录。", L"Rename record not found.");
        return false;
    }
    const ULONGLONG ullLen = file.GetLength();
    if (ullLen == 0 || ullLen > 8ull * 1024ull * 1024ull)
    {
        file.Close();
        csErr = AGENT_TXT(L"改名记录为空或过大。", L"Rename record is empty or too large.");
        return false;
    }
    std::vector<char> buf((size_t)ullLen + 1, 0);
    file.Read(buf.data(), (UINT)ullLen);
    file.Close();

    Json::Reader reader;
    if (!reader.parse(std::string(buf.data(), (size_t)ullLen), js))
    {
        csErr = AGENT_TXT(L"改名记录格式损坏。", L"Rename record is corrupted.");
        return false;
    }
    return true;
}

bool _IsAbsolutePath(const CString& csPath)
{
    if (csPath.GetLength() >= 3 && csPath[1] == L':' &&
        (csPath[2] == L'\\' || csPath[2] == L'/'))
        return true;
    return csPath.Left(2) == L"\\\\";
}

bool _ContainsDotDot(const CString& csPath)
{
    int nStart = 0;
    while (nStart <= csPath.GetLength())
    {
        int nEnd = -1;
        for (int i = nStart; i < csPath.GetLength(); ++i)
        {
            if (csPath[i] == L'\\' || csPath[i] == L'/')
            {
                nEnd = i;
                break;
            }
        }
        CString csPart = (nEnd < 0) ? csPath.Mid(nStart)
                                    : csPath.Mid(nStart, nEnd - nStart);
        if (csPart == L"..")
            return true;
        if (nEnd < 0)
            break;
        nStart = nEnd + 1;
    }
    return false;
}

bool _IsSafePath(const CString& csPath)
{
    return !csPath.IsEmpty() && _IsAbsolutePath(csPath) && !_ContainsDotDot(csPath);
}

CString _DirOf(const CString& csPath)
{
    int nSep = csPath.ReverseFind(L'\\');
    const int nSep2 = csPath.ReverseFind(L'/');
    if (nSep2 > nSep) nSep = nSep2;
    return (nSep <= 0) ? CString() : csPath.Left(nSep);
}

void _SplitExt(const CString& csPath, CString& csStem, CString& csExt)
{
    CString csName = csPath;
    const int nSep = (std::max)(csPath.ReverseFind(L'\\'), csPath.ReverseFind(L'/'));
    if (nSep >= 0)
        csName = csPath.Mid(nSep + 1);

    const int nDot = csName.ReverseFind(L'.');
    if (nDot <= 0)
    {
        csStem = csName;
        csExt = L".pdf";
        return;
    }
    csStem = csName.Left(nDot);
    csExt = csName.Mid(nDot);
}

bool _IsReservedName(const CString& csStem)
{
    CString cs = csStem;
    cs.Trim();
    cs.MakeUpper();

    static const LPCWSTR s_names[] = {
        L"CON", L"PRN", L"AUX", L"NUL",
        L"COM1", L"COM2", L"COM3", L"COM4", L"COM5",
        L"COM6", L"COM7", L"COM8", L"COM9",
        L"LPT1", L"LPT2", L"LPT3", L"LPT4", L"LPT5",
        L"LPT6", L"LPT7", L"LPT8", L"LPT9",
    };
    for (size_t i = 0; i < sizeof(s_names) / sizeof(s_names[0]); ++i)
    {
        if (cs == s_names[i])
            return true;
    }
    return false;
}

CString _SanitizeStem(const CString& csInput)
{
    CString csOut;
    const int nLen = csInput.GetLength();
    for (int i = 0; i < nLen; ++i)
    {
        const wchar_t ch = csInput[i];
        if (ch < 32)
            continue;
        if (wcschr(L"<>:\"/\\|?*{}", ch) != NULL)
        {
            if (csOut.IsEmpty() || csOut[csOut.GetLength() - 1] != L'_')
                csOut += L'_';
            continue;
        }
        csOut += ch;
    }

    csOut.Trim();
    while (!csOut.IsEmpty() &&
           (csOut[csOut.GetLength() - 1] == L'.' || csOut[csOut.GetLength() - 1] == L' '))
    {
        csOut = csOut.Left(csOut.GetLength() - 1);
    }
    if (csOut.GetLength() > kMaxStemChars)
        csOut = csOut.Left(kMaxStemChars);
    csOut.Trim();

    if (csOut.IsEmpty())
        csOut = L"untitled";
    if (_IsReservedName(csOut))
        csOut = L"_" + csOut;
    return csOut;
}

CString _Lower(const CString& cs)
{
    CString csOut = cs;
    csOut.MakeLower();
    return csOut;
}

CString _RenderTemplate(const CString& csTemplate, const Json::Value& item,
                        const CString& csFromStem)
{
    CString cs = csTemplate;
    cs.Replace(L"{name}", csFromStem);

    
    
    if (item.isObject())
    {
        for (auto it = item.begin(); it != item.end(); ++it)
        {
            const CString csKey = _Utf8ToUnicode(CStringA(it.key().asCString()));
            CString csVal;
            if (it->isString())
                csVal = _Utf8ToUnicode(CStringA(it->asCString()));
            else if (it->isInt())
                csVal.Format(L"%d", it->asInt());
            else if (it->isNumeric())
                csVal.Format(L"%g", it->asDouble());
            else
                continue;

            CString csPlaceholder = L"{" + csKey + L"}";
            cs.Replace(csPlaceholder, csVal);
        }
    }
    return cs;
}

CString _UniqueTarget(const CString& csDir, const CString& csStem, const CString& csExt,
                      const std::set<CString>& used)
{
    for (int n = 2; n <= kMaxSuffixTries; ++n)
    {
        CString csName;
        csName.Format(L"%s (%d)", (LPCWSTR)csStem, n);
        CString csTarget = csDir + L"\\" + csName + csExt;
        if (GetFileAttributes(csTarget) == INVALID_FILE_ATTRIBUTES &&
            used.find(_Lower(csTarget)) == used.end())
            return csTarget;
    }
    return CString();
}

void _SetError(CString& csCode, CString& csMsg, LPCSTR pszCode, LPCTSTR pszMsg)
{
    csCode = CString(pszCode);
    csMsg = CString(pszMsg != NULL ? pszMsg : L"");
}

Json::Value _MakeJournalEntry(const CString& csFrom, const CString& csTo)
{
    Json::Value entry(Json::objectValue);
    entry["from"] = (LPCSTR)_UnicodeToUtf8(csFrom);
    entry["to"] = (LPCSTR)_UnicodeToUtf8(csTo);
    entry["ok"] = false;
    entry["undone"] = false;
    return entry;
}
}

CString JournalDir()
{
    return _JournalDir();
}

bool Propose(const Json::Value& args, Json::Value& out,
             CString& csErrorCode, CString& csErrorMsg)
{
    csErrorCode.Empty();
    csErrorMsg.Empty();
    out = Json::Value(Json::objectValue);
    out["renames"] = Json::Value(Json::arrayValue);

    if (!args.isObject() || !args.isMember("items") || !args["items"].isArray() ||
        args["items"].size() == 0)
    {
        _SetError(csErrorCode, csErrorMsg, "invalid_args", AGENT_TXT(L"propose_renames 需要非空的 items。", L"propose_renames requires a non-empty items array."));
        return false;
    }

    CString csTemplate = _JsStr(args, "template", L"{year}-{title}");
    if (csTemplate.IsEmpty())
        csTemplate = L"{year}-{title}";
    CString csPolicy = _JsStr(args, "conflictPolicy", L"skip");
    csPolicy.MakeLower();

    const Json::Value& items = args["items"];
    std::set<CString> used;
    int nOk = 0;

    for (Json::ArrayIndex i = 0; i < items.size(); ++i)
    {
        const Json::Value& item = items[i];
        const CString csId = _JsStr(item, "id");
        const CString csFrom = _JsStr(item, "path");

        Json::Value entry(Json::objectValue);
        entry["id"] = (LPCSTR)_UnicodeToUtf8(csId);
        entry["from"] = (LPCSTR)_UnicodeToUtf8(csFrom);
        entry["to"] = "";
        entry["status"] = "invalid";
        entry["reason"] = "";

        if (!_IsSafePath(csFrom) || GetFileAttributes(csFrom) == INVALID_FILE_ATTRIBUTES)
        {
            entry["reason"] = (LPCSTR)_UnicodeToUtf8(AGENT_TXT(L"源文件不存在或路径不安全", L"Source file missing or unsafe path"));
            out["renames"].append(entry);
            continue;
        }

        CString csFromStem, csExt;
        _SplitExt(csFrom, csFromStem, csExt);

        CString csRendered = _RenderTemplate(csTemplate, item, csFromStem);
        if (csRendered.IsEmpty())
        {
            entry["reason"] = (LPCSTR)_UnicodeToUtf8(AGENT_TXT(L"模板渲染结果为空", L"Template produced an empty name"));
            out["renames"].append(entry);
            continue;
        }

        if (csRendered.GetLength() > csExt.GetLength() &&
            csRendered.Right(csExt.GetLength()).CompareNoCase(csExt) == 0)
        {
            csRendered = csRendered.Left(csRendered.GetLength() - csExt.GetLength());
        }

        CString csStem = csRendered;
        csStem.Trim();
        
        while (!csStem.IsEmpty() &&
               (csStem[0] == L'-' || csStem[0] == L'_' || csStem[0] == L' '))
            csStem = csStem.Mid(1);
        while (!csStem.IsEmpty() &&
               (csStem[csStem.GetLength() - 1] == L'-' ||
                csStem[csStem.GetLength() - 1] == L'_' ||
                csStem[csStem.GetLength() - 1] == L' '))
            csStem = csStem.Left(csStem.GetLength() - 1);
        if (csStem.IsEmpty())
            csStem = csFromStem;
        csStem = _SanitizeStem(csStem);
        const CString csDir = _DirOf(csFrom);
        CString csTarget = csDir + L"\\" + csStem + csExt;

        CString csStatus = L"ok";
        CString csReason;

        
        
        
        if (csStem.CompareNoCase(csFromStem) == 0)
        {
            csStatus = L"unchanged";
            csReason = AGENT_TXT(L"文件名已经符合模板", L"File name already matches the template");
            csTarget = csFrom;
        }
        else if (csStem.GetLength() > csFromStem.GetLength() &&
                 csStem.Right(csFromStem.GetLength()).CompareNoCase(csFromStem) == 0)
        {
            const CString csPrefix =
                csStem.Left(csStem.GetLength() - csFromStem.GetLength());
            if (!csPrefix.IsEmpty() &&
                csFromStem.Left(csPrefix.GetLength()).CompareNoCase(csPrefix) == 0)
            {
                csStatus = L"unchanged";
                csReason = AGENT_TXT(L"模板前缀已经存在，避免重复叠加", L"Template prefix already present; skipping duplicate");
                csTarget = csFrom;
            }
        }

        if (csStatus == L"ok" && GetFileAttributes(csTarget) != INVALID_FILE_ATTRIBUTES &&
            csTarget.CompareNoCase(csFrom) != 0)
        {
            csStatus = L"conflict";
            csReason = AGENT_TXT(L"目标文件已存在", L"Target file already exists");
        }
        else if (used.find(_Lower(csTarget)) != used.end())
        {
            csStatus = L"duplicate";
            csReason = AGENT_TXT(L"本批次内有重复目标", L"Duplicate target in this batch");
        }
        else if (csTarget.CompareNoCase(csFrom) == 0)
        {
            csStatus = L"unchanged";
        }

        if ((csStatus == L"conflict" || csStatus == L"duplicate") && csPolicy == L"suffix")
        {
            const CString csUnique = _UniqueTarget(csDir, csStem, csExt, used);
            if (!csUnique.IsEmpty())
            {
                csTarget = csUnique;
                csStatus = L"ok";
                csReason.Empty();
            }
        }

        entry["to"] = (LPCSTR)_UnicodeToUtf8(csTarget);
        entry["newPath"] = entry["to"];
        entry["path"] = (LPCSTR)_UnicodeToUtf8(csFrom);
        entry["status"] = (LPCSTR)_UnicodeToUtf8(csStatus);
        entry["reason"] = (LPCSTR)_UnicodeToUtf8(csReason);

        
        
        if (item.isObject())
        {
            static const LPCSTR s_reserved[] = {
                "path", "from", "to", "status", "reason", "id", "newPath",
            };
            for (auto it = item.begin(); it != item.end(); ++it)
            {
                const CStringA aKey(it.key().asCString());
                bool bReserved = false;
                for (size_t r = 0; r < sizeof(s_reserved) / sizeof(s_reserved[0]); ++r)
                {
                    if (aKey.CompareNoCase(s_reserved[r]) == 0) { bReserved = true; break; }
                }
                if (bReserved)
                    continue;
                if (it->isString() || it->isInt() || it->isNumeric() || it->isBool())
                    entry[aKey.GetString()] = *it;
            }
        }

        used.insert(_Lower(csTarget));
        if (csStatus == L"ok")
            ++nOk;

        out["renames"].append(entry);
    }

    out["count"] = (int)out["renames"].size();
    out["readyCount"] = nOk;
    return true;
}

bool Apply(const Json::Value& args, Json::Value& out,
           CString& csErrorCode, CString& csErrorMsg)
{
    csErrorCode.Empty();
    csErrorMsg.Empty();
    out = Json::Value(Json::objectValue);

    if (!args.isObject() || !args.isMember("renames") || !args["renames"].isArray())
    {
        _SetError(csErrorCode, csErrorMsg, "invalid_args", AGENT_TXT(L"rename_files 需要 renames 数组。", L"rename_files requires a renames array."));
        return false;
    }

    CString csConflict = _JsStr(args, "onConflict", L"skip");
    csConflict.MakeLower();

    struct Item { CString from; CString to; };
    std::vector<Item> arrItems;
    std::set<CString> usedTargets;

    const Json::Value& arr = args["renames"];
    for (Json::ArrayIndex i = 0; i < arr.size(); ++i)
    {
        const Json::Value& r = arr[i];
        const CString csStatus = _JsStr(r, "status");
        if (csStatus.CompareNoCase(L"ok") != 0)
            continue;

        Item item;
        item.from = _JsStr(r, "from");
        item.to   = _JsStr(r, "to");

        if (!_IsSafePath(item.from) || !_IsSafePath(item.to))
        {
            _SetError(csErrorCode, csErrorMsg, "invalid_args", AGENT_TXT(L"改名路径不安全。", L"Unsafe rename path."));
            return false;
        }
        if (GetFileAttributes(item.from) == INVALID_FILE_ATTRIBUTES)
        {
            _SetError(csErrorCode, csErrorMsg, "file_not_found", AGENT_TXT(L"源文件不存在。", L"Source file does not exist."));
            return false;
        }
        if (item.to.CompareNoCase(item.from) == 0)
            continue;

        if (GetFileAttributes(item.to) != INVALID_FILE_ATTRIBUTES)
        {
            if (csConflict == L"abort")
            {
                _SetError(csErrorCode, csErrorMsg, "conflict", AGENT_TXT(L"目标文件已存在。", L"Target file already exists."));
                return false;
            }
            if (csConflict == L"skip")
                continue;
            if (csConflict == L"suffix")
            {
                CString csStem, csExt;
                _SplitExt(item.to, csStem, csExt);
                const CString csUnique = _UniqueTarget(_DirOf(item.to), csStem, csExt, usedTargets);
                if (csUnique.IsEmpty())
                {
                    _SetError(csErrorCode, csErrorMsg, "conflict", AGENT_TXT(L"无法生成不冲突的目标名。", L"Could not generate a non-conflicting target name."));
                    return false;
                }
                item.to = csUnique;
            }
        }

        const CString csLower = _Lower(item.to);
        if (usedTargets.find(csLower) != usedTargets.end())
        {
            _SetError(csErrorCode, csErrorMsg, "conflict", AGENT_TXT(L"本批次内有重复目标名。", L"Duplicate target name in this batch."));
            return false;
        }
        usedTargets.insert(csLower);
        arrItems.push_back(item);
    }

    if (arrItems.empty())
    {
        out["journalId"] = "";
        out["renamed"] = 0;
        out["skipped"] = (int)arr.size();
        return true;
    }

    const CString csRunId = _RunId();
    Json::Value journal(Json::objectValue);
    journal["version"] = 1;
    journal["runId"] = (LPCSTR)_UnicodeToUtf8(csRunId);
    journal["createdAt"] = (LPCSTR)_UnicodeToUtf8(_NowText());
    journal["renames"] = Json::Value(Json::arrayValue);
    for (size_t i = 0; i < arrItems.size(); ++i)
        journal["renames"].append(_MakeJournalEntry(arrItems[i].from, arrItems[i].to));

    const CString csJournalPath = _JournalPath(csRunId);
    CString csErr;
    if (!_WriteJsonAtomic(csJournalPath, journal, csErr))
    {
        _SetError(csErrorCode, csErrorMsg, "journal_failed", csErr);
        return false;
    }

    int nRenamed = 0;
    for (size_t i = 0; i < arrItems.size(); ++i)
    {
        if (!::MoveFileExW(arrItems[i].from, arrItems[i].to, 0))
        {
            
            for (int r = (int)i - 1; r >= 0; --r)
                ::MoveFileExW(arrItems[r].to, arrItems[r].from, 0);

            _WriteJsonAtomic(csJournalPath, journal, csErr);
            _SetError(csErrorCode, csErrorMsg, "rename_failed", AGENT_TXT(L"改名失败，已回滚。", L"Rename failed; rolled back."));
            return false;
        }

        journal["renames"][(Json::ArrayIndex)i]["ok"] = true;
        _WriteJsonAtomic(csJournalPath, journal, csErr);
        ++nRenamed;
    }

    out["journalId"] = (LPCSTR)_UnicodeToUtf8(csRunId);
    out["renamed"] = nRenamed;
    out["skipped"] = (int)arr.size() - nRenamed;
    return true;
}

bool Undo(const CString& csJournalId, Json::Value& out,
          CString& csErrorCode, CString& csErrorMsg)
{
    csErrorCode.Empty();
    csErrorMsg.Empty();
    out = Json::Value(Json::objectValue);

    for (int i = 0; i < csJournalId.GetLength(); ++i)
    {
        const wchar_t ch = csJournalId[i];
        const bool bOk = (ch >= L'0' && ch <= L'9') ||
                         (ch >= L'a' && ch <= L'z') ||
                         (ch >= L'A' && ch <= L'Z') ||
                         ch == L'-' || ch == L'_';
        if (!bOk)
        {
            _SetError(csErrorCode, csErrorMsg, "invalid_args", AGENT_TXT(L"journalId 无效。", L"Invalid journalId."));
            return false;
        }
    }

    const CString csPath = _JournalPath(csJournalId);
    Json::Value journal;
    CString csErr;
    if (!_ReadJson(csPath, journal, csErr))
    {
        _SetError(csErrorCode, csErrorMsg, "not_found", csErr);
        return false;
    }

    Json::Value& renames = journal["renames"];
    if (!renames.isArray())
    {
        _SetError(csErrorCode, csErrorMsg, "invalid_journal", AGENT_TXT(L"改名记录格式不正确。", L"Invalid rename journal."));
        return false;
    }

    int nUndone = 0;
    int nFailed = 0;
    for (int i = (int)renames.size() - 1; i >= 0; --i)
    {
        Json::Value& r = renames[(Json::ArrayIndex)i];
        if (!r["ok"].asBool() || r["undone"].asBool())
            continue;

        const CString csFrom = _Utf8ToUnicode(CStringA(r["from"].asCString()));
        const CString csTo   = _Utf8ToUnicode(CStringA(r["to"].asCString()));

        if (GetFileAttributes(csTo) == INVALID_FILE_ATTRIBUTES)
        {
            r["undoError"] = (LPCSTR)_UnicodeToUtf8(AGENT_TXT(L"目标文件已不存在", L"Target file no longer exists"));
            ++nFailed;
            continue;
        }
        if (GetFileAttributes(csFrom) != INVALID_FILE_ATTRIBUTES)
        {
            r["undoError"] = (LPCSTR)_UnicodeToUtf8(AGENT_TXT(L"原文件名已被占用", L"Original name is already in use"));
            ++nFailed;
            continue;
        }
        if (::MoveFileExW(csTo, csFrom, 0))
        {
            r["undone"] = true;
            ++nUndone;
        }
        else
        {
            r["undoError"] = (LPCSTR)_UnicodeToUtf8(AGENT_TXT(L"移动失败", L"Move failed"));
            ++nFailed;
        }
    }

    _WriteJsonAtomic(csPath, journal, csErr);

    out["journalId"] = (LPCSTR)_UnicodeToUtf8(csJournalId);
    out["undone"] = nUndone;
    out["failed"] = nFailed;
    return true;
}
}
