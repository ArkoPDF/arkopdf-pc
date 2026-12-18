#include "pch.h"
#include "plugin_task_host.h"
#include "plugin_loader.h"
#include "plugin_local_state.h"
#include "plugin_manifest.h"
#include "plugin_revocation.h"
#include "plugin_trust.h"

#include <json/json.h>

#include <aclapi.h>
#include <knownfolders.h>
#include <shlobj.h>
#include <userenv.h>

#include <memory>
#include <string>
#include <vector>

namespace amdplugin
{

namespace
{



std::string WideToUtf8(const CString& s)
{
	if (s.IsEmpty())
		return std::string();
	const int n = ::WideCharToMultiByte(CP_UTF8, 0, s, s.GetLength(), NULL, 0, NULL, NULL);
	if (n <= 0)
		return std::string();
	std::string out;
	out.resize((size_t)n);
	::WideCharToMultiByte(CP_UTF8, 0, s, s.GetLength(), &out[0], n, NULL, NULL);
	return out;
}

CString Utf8ToWide(const std::string& s)
{
	CString out;
	if (s.empty())
		return out;
	const int n = ::MultiByteToWideChar(CP_UTF8, 0, s.c_str(), (int)s.size(), NULL, 0);
	if (n <= 0)
		return out;
	::MultiByteToWideChar(CP_UTF8, 0, s.c_str(), (int)s.size(), out.GetBuffer(n), n);
	out.ReleaseBuffer(n);
	return out;
}

CString ToWinPath(const std::string& utf8)
{
	CString s = Utf8ToWide(utf8);
	s.Replace(_T('/'), _T('\\'));
	return s;
}

CString JoinPath(const CString& a, const CString& b)
{
	CString out = a;
	if (!out.IsEmpty() && out.Right(1) != _T("\\"))
		out += _T("\\");
	out += b;
	return out;
}

bool EnsureDir(const CString& dir)
{
	if (dir.IsEmpty())
		return false;
	const int rc = ::SHCreateDirectoryExW(NULL, dir, NULL);
	return rc == ERROR_SUCCESS || rc == ERROR_ALREADY_EXISTS || rc == ERROR_FILE_EXISTS;
}

bool IsRegularFile(const CString& path)
{
	const DWORD attr = ::GetFileAttributesW(path);
	if (attr == INVALID_FILE_ATTRIBUTES)
		return false;
	if ((attr & FILE_ATTRIBUTE_DIRECTORY) != 0)
		return false;
	if ((attr & FILE_ATTRIBUTE_REPARSE_POINT) != 0)
		return false;
	return true;
}

bool WriteUtf8File(const CString& path, const std::string& text)
{
	CFile f;
	if (!f.Open(path, CFile::modeCreate | CFile::modeWrite | CFile::shareExclusive))
		return false;
	if (!text.empty())
		f.Write(text.data(), (UINT)text.size());
	f.Close();
	return true;
}

bool ReadUtf8File(const CString& path, std::string& out)
{
	out.clear();
	CFile f;
	if (!f.Open(path, CFile::modeRead | CFile::shareDenyNone))
		return false;
	const ULONGLONG len = f.GetLength();
	if (len == 0 || len > (1024ull * 1024ull))
	{
		f.Close();
		return false;
	}
	out.resize((size_t)len);
	f.Read(&out[0], (UINT)len);
	f.Close();
	return true;
}

CString LocalAppDataDir()
{
	PWSTR psz = NULL;
	if (SUCCEEDED(::SHGetKnownFolderPath(FOLDERID_LocalAppData, 0, NULL, &psz)) && psz != NULL)
	{
		CString out(psz);
		::CoTaskMemFree(psz);
		return out;
	}
	wchar_t szBuf[MAX_PATH] = { 0 };
	::GetEnvironmentVariableW(L"LOCALAPPDATA", szBuf, MAX_PATH);
	return CString(szBuf);
}




const ULONGLONG kMaxStdoutBytes      = 4ull * 1024 * 1024;		
const ULONGLONG kMaxOutputFileBytes  = 1024ull * 1024 * 1024;	
const ULONGLONG kMaxOutputTotalBytes = 2ull * 1024 * 1024 * 1024;	
const ULONGLONG kMaxWorkTotalBytes   = 8ull * 1024 * 1024 * 1024;	
const ULONGLONG kMaxSettingFileBytes = 1024ull * 1024 * 1024;		
const int       kMaxOutputFiles      = 1000;
const int       kWorkRetentionDays   = 7;
const int       kMaxWorkDirsPerPlugin = 10;
const int       kMaxConsecutiveFailures = 3;


bool SafePluginId(const std::wstring& id)
{
	if (id.empty() || id.size() > 64)
		return false;
	for (size_t i = 0; i < id.size(); ++i)
	{
		const wchar_t c = id[i];
		const bool bOk = (c >= L'A' && c <= L'Z') || (c >= L'a' && c <= L'z') ||
		                 (c >= L'0' && c <= L'9') || c == L'.' || c == L'_' || c == L'-';
		if (!bOk)
			return false;
	}
	return true;
}

CString PluginWorkRoot(const std::wstring& pluginId)
{
	CString root = JoinPath(LocalAppDataDir(), _T("ArkoPDF"));
	root = JoinPath(root, _T("plugin-work"));
	return JoinPath(root, CString(pluginId.c_str()));
}

bool GetFileSize(const CString& path, ULONGLONG& size)
{
	size = 0;
	WIN32_FILE_ATTRIBUTE_DATA fad = {};
	if (!::GetFileAttributesExW(path, GetFileExInfoStandard, &fad))
		return false;
	size = ((ULONGLONG)fad.nFileSizeHigh << 32) | fad.nFileSizeLow;
	return true;
}


ULONGLONG DirTreeSize(const CString& dir, ULONGLONG cap, int depth)
{
	if (depth > 8)
		return cap + 1;
	CString pattern = dir;
	if (!pattern.IsEmpty() && pattern.Right(1) != _T("\\"))
		pattern += _T("\\");
	pattern += _T("*");

	WIN32_FIND_DATAW fd;
	HANDLE hFind = ::FindFirstFileW(pattern, &fd);
	if (hFind == INVALID_HANDLE_VALUE)
		return 0;

	ULONGLONG total = 0;
	do
	{
		if (wcscmp(fd.cFileName, L".") == 0 || wcscmp(fd.cFileName, L"..") == 0)
			continue;
		const CString child = dir + _T("\\") + fd.cFileName;
		if ((fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0)
		{
			if ((fd.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) == 0)
				total += DirTreeSize(child, cap, depth + 1);
		}
		else
		{
			total += ((ULONGLONG)fd.nFileSizeHigh << 32) | fd.nFileSizeLow;
		}
		if (total > cap)
		{
			::FindClose(hFind);
			return cap + 1;
		}
	} while (::FindNextFileW(hFind, &fd));
	::FindClose(hFind);
	return total;
}


bool IsBlockedOutputName(const CString& name)
{
	static const wchar_t* kExts[] = {
		L".exe", L".dll", L".scr", L".com", L".pif", L".cpl", L".msi", L".msp",
		L".bat", L".cmd", L".ps1", L".vbs", L".vbe", L".js", L".jse", L".wsf",
		L".wsh", L".hta", L".lnk", L".reg", L".url",
	};
	const int dot = name.ReverseFind(_T('.'));
	if (dot < 0)
		return false;
	const CString ext = name.Mid(dot);
	for (size_t i = 0; i < sizeof(kExts) / sizeof(kExts[0]); ++i)
	{
		if (ext.CompareNoCase(kExts[i]) == 0)
			return true;
	}
	return false;
}


bool HasMzHeader(const CString& path)
{
	CFile f;
	if (!f.Open(path, CFile::modeRead | CFile::shareDenyNone))
		return false;
	unsigned char hdr[2] = { 0, 0 };
	const UINT n = (f.GetLength() >= 2) ? f.Read(hdr, 2) : 0;
	f.Close();
	return n == 2 && hdr[0] == 'M' && hdr[1] == 'Z';
}






bool NormalizeOutputRel(const CString& rel, CString& norm)
{
	norm.Empty();
	if (rel.IsEmpty() || rel.GetLength() > 1024)
		return false;
	if (rel[0] == _T('\\') || rel[0] == _T('/'))
		return false;
	if (rel.Find(_T(':')) >= 0)
		return false;

	const CString win = ToWinPath(WideToUtf8(rel));
	int start = 0;
	while (start <= win.GetLength())
	{
		int end = win.Find(_T('\\'), start);
		if (end < 0)
			end = win.GetLength();
		CString part = win.Mid(start, end - start);
		if (part.IsEmpty() || part == _T(".") || part == _T(".."))
			return false;
		if (part.Right(1) == _T(".") || part.Right(1) == _T(" "))
			return false;
		const CString base = part.Left(part.Find(_T('.')) < 0 ? part.GetLength() : part.Find(_T('.')));
		static const wchar_t* kDevices[] = {
			L"CON", L"PRN", L"AUX", L"NUL", L"COM1", L"COM2", L"COM3", L"COM4", L"COM5",
			L"COM6", L"COM7", L"COM8", L"COM9", L"LPT1", L"LPT2", L"LPT3", L"LPT4",
			L"LPT5", L"LPT6", L"LPT7", L"LPT8", L"LPT9",
		};
		for (size_t i = 0; i < sizeof(kDevices) / sizeof(kDevices[0]); ++i)
		{
			if (base.CompareNoCase(kDevices[i]) == 0)
				return false;
		}
		if (!norm.IsEmpty())
			norm += _T('\\');
		norm += part;
		if (end >= win.GetLength())
			break;
		start = end + 1;
	}
	return !norm.IsEmpty();
}


bool CheckOutputFile(const CString& src, const CString& rel, ULONGLONG& total,
                     std::string& error)
{
	ULONGLONG size = 0;
	if (!GetFileSize(src, size))
	{
		error = u8"读不了插件输出：" + WideToUtf8(rel);
		return false;
	}
	if (size > kMaxOutputFileBytes)
	{
		error = u8"插件输出超过单文件上限（1 GiB）：" + WideToUtf8(rel);
		return false;
	}
	total += size;
	if (total > kMaxOutputTotalBytes)
	{
		error = u8"插件输出超过总量上限（2 GiB）";
		return false;
	}
	if (IsBlockedOutputName(rel) || HasMzHeader(src))
	{
		error = u8"插件输出是可执行/可持久化文件，已拒绝：" + WideToUtf8(rel);
		return false;
	}
	return true;
}


void PruneWorkRoot(const CString& root, const CString& keepFull)
{
	if (root.IsEmpty())
		return;
	CString pattern = root;
	if (pattern.Right(1) != _T("\\"))
		pattern += _T("\\");
	pattern += _T("*");

	struct Entry { CString path; ULONGLONG ticks; };
	std::vector<Entry> entries;

	WIN32_FIND_DATAW fd;
	HANDLE hFind = ::FindFirstFileW(pattern, &fd);
	if (hFind != INVALID_HANDLE_VALUE)
	{
		do
		{
			if ((fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) == 0)
				continue;
			if (wcscmp(fd.cFileName, L".") == 0 || wcscmp(fd.cFileName, L"..") == 0)
				continue;
			Entry e;
			e.path = root + _T("\\") + fd.cFileName;
			e.ticks = ((ULONGLONG)fd.ftLastWriteTime.dwHighDateTime << 32) |
			          fd.ftLastWriteTime.dwLowDateTime;
			entries.push_back(e);
		} while (::FindNextFileW(hFind, &fd));
		::FindClose(hFind);
	}

	
	for (size_t i = 0; i < entries.size(); ++i)
	{
		for (size_t j = i + 1; j < entries.size(); ++j)
		{
			if (entries[j].ticks > entries[i].ticks)
			{
				Entry tmp = entries[i];
				entries[i] = entries[j];
				entries[j] = tmp;
			}
		}
	}

	FILETIME nowFt;
	::GetSystemTimeAsFileTime(&nowFt);
	const ULONGLONG now = ((ULONGLONG)nowFt.dwHighDateTime << 32) | nowFt.dwLowDateTime;
	const ULONGLONG maxAge = (ULONGLONG)kWorkRetentionDays * 24ull * 60 * 60 * 10000000ull;

	int kept = 0;
	for (size_t i = 0; i < entries.size(); ++i)
	{
		if (!keepFull.IsEmpty() && entries[i].path.CompareNoCase(keepFull) == 0)
			continue;
		const bool bTooOld = (now > entries[i].ticks) && (now - entries[i].ticks > maxAge);
		if (kept >= kMaxWorkDirsPerPlugin || bTooOld)
			RemoveDirTree(entries[i].path);
		else
			++kept;
	}
}


CString FailureFilePath()
{
	return JoinPath(JoinPath(LocalAppDataDir(), _T("ArkoPDF")), _T("plugin-task-failures.txt"));
}

int ReadFailureCount(const CString& pluginId)
{
	CFile f;
	if (!f.Open(FailureFilePath(), CFile::modeRead | CFile::shareDenyNone))
		return 0;
	const ULONGLONG len = f.GetLength();
	if (len == 0 || len > 256ull * 1024ull)
	{
		f.Close();
		return 0;
	}
	std::vector<char> buf((size_t)len + 1, 0);
	f.Read(buf.data(), (UINT)len);
	f.Close();
	const CStringW all(CA2W(buf.data(), CP_UTF8));
	int start = 0;
	while (start < all.GetLength())
	{
		int end = all.Find(_T('\n'), start);
		if (end < 0)
			end = all.GetLength();
		CString line = all.Mid(start, end - start);
		line.Trim();
		const int eq = line.Find(_T('='));
		if (eq > 0 && line.Left(eq).CompareNoCase(pluginId) == 0)
			return _wtoi((LPCTSTR)line.Mid(eq + 1));
		start = end + 1;
	}
	return 0;
}

void WriteFailureCount(const CString& pluginId, int count)
{
	const CString path = FailureFilePath();
	std::vector<CString> lines;
	CFile f;
	if (f.Open(path, CFile::modeRead | CFile::shareDenyNone))
	{
		const ULONGLONG len = f.GetLength();
		if (len > 0 && len <= 256ull * 1024ull)
		{
			std::vector<char> buf((size_t)len + 1, 0);
			f.Read(buf.data(), (UINT)len);
			const CStringW all(CA2W(buf.data(), CP_UTF8));
			int start = 0;
			while (start < all.GetLength())
			{
				int end = all.Find(_T('\n'), start);
				if (end < 0)
					end = all.GetLength();
				CString line = all.Mid(start, end - start);
				line.Trim();
				const int eq = line.Find(_T('='));
				if (!line.IsEmpty() && (eq <= 0 || line.Left(eq).CompareNoCase(pluginId) != 0))
					lines.push_back(line);
				start = end + 1;
			}
		}
		f.Close();
	}
	if (count > 0)
	{
		CString line;
		line.Format(_T("%s=%d"), (LPCTSTR)pluginId, count);
		lines.push_back(line);
	}

	CStringA out;
	for (size_t i = 0; i < lines.size(); ++i)
	{
		out += (LPCSTR)CT2A(lines[i], CP_UTF8);
		out += "\r\n";
	}
	const CString tmp = path + _T(".tmp");
	{
		CFile w;
		if (!w.Open(tmp, CFile::modeCreate | CFile::modeWrite | CFile::shareExclusive))
			return;
		if (out.GetLength() > 0)
			w.Write(out.GetString(), (UINT)out.GetLength());
		w.Close();
	}
	::MoveFileExW(tmp, path, MOVEFILE_REPLACE_EXISTING);
}

void RecordTaskFailure(const CString& pluginId, std::string& message)
{
	const int n = ReadFailureCount(pluginId) + 1;
	WriteFailureCount(pluginId, n);
	if (n >= kMaxConsecutiveFailures && !IsPluginDisabled(pluginId))
	{
		SetPluginDisabled(pluginId, true);
		message += u8"（该插件连续失败 ";
		message += std::to_string(n);
		message += u8" 次，已自动停用；可在插件管理里重新启用）";
	}
}


bool ReadProgress(const CString& workDir, int& percent, std::wstring& msg)
{
	percent = 0;
	msg.clear();
	std::string text;
	if (!ReadUtf8File(workDir + _T("progress.json"), text))
		return false;
	Json::Reader reader;
	Json::Value root;
	if (!reader.parse(text, root, false) || !root.isObject())
		return false;
	if (root["percent"].isInt())
		percent = root["percent"].asInt();
	else if (root["percent"].isDouble())
		percent = (int)root["percent"].asDouble();
	else
		return false;
	if (percent < 0) percent = 0;
	if (percent > 100) percent = 100;
	if (root["message"].isString())
		msg = Utf8ToWide(root["message"].asString()).GetString();
	return true;
}

CString NewWorkDir(const std::wstring& pluginId)
{
	SYSTEMTIME st;
	::GetLocalTime(&st);
	CString stamp;
	stamp.Format(_T("%04d%02d%02d-%02d%02d%02d-%03d"),
		st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond, st.wMilliseconds);

	CString root = JoinPath(LocalAppDataDir(), _T("ArkoPDF"));
	root = JoinPath(root, _T("plugin-work"));
	root = JoinPath(root, CString(pluginId.c_str()));

	CString work = JoinPath(root, stamp);
	
	for (int i = 1; i < 100 && ::GetFileAttributesW(work) != INVALID_FILE_ATTRIBUTES; ++i)
	{
		work.Format(_T("%s-%d"), (LPCWSTR)JoinPath(root, stamp), i);
	}
	return work;
}

CString BaseName(const CString& path)
{
	CString trimmed = path;
	while (!trimmed.IsEmpty() && (trimmed[trimmed.GetLength() - 1] == _T('\\') || trimmed[trimmed.GetLength() - 1] == _T('/')))
		trimmed.Delete(trimmed.GetLength() - 1);
	
	int pos = trimmed.ReverseFind(_T('\\'));
	const int pos2 = trimmed.ReverseFind(_T('/'));
	if (pos2 > pos)
		pos = pos2;
	return (pos < 0) ? trimmed : trimmed.Mid(pos + 1);
}



bool CopyManifestPackage(const CString& pluginDir, const ParsedManifest& man,
                         const CString& pkgDir, std::string& error)
{
	for (size_t i = 0; i < man.files.size(); ++i)
	{
		const CString rel = ToWinPath(man.files[i].path);
		const CString src = pluginDir + rel;
		const CString dst = pkgDir + rel;
		const int slash = dst.ReverseFind(_T('\\'));
		if (slash > 0 && !EnsureDir(dst.Left(slash)))
		{
			error = u8"建不了包目录：" + man.files[i].path;
			return false;
		}
		if (!::CopyFileW(src, dst, FALSE))
		{
			error = u8"复制包文件失败：" + man.files[i].path;
			return false;
		}
	}
	return true;
}


bool CopyWholeDir(const CString& srcDir, const CString& dstDir, std::string& error)
{
	if (!EnsureDir(dstDir))
	{
		error = u8"建不了沙箱包目录";
		return false;
	}

	CString strSrc = srcDir;
	if (!strSrc.IsEmpty() && strSrc.Right(1) != _T("\\"))
		strSrc += _T("\\");
	CString strDst = dstDir;
	if (!strDst.IsEmpty() && strDst.Right(1) != _T("\\"))
		strDst += _T("\\");

	WIN32_FIND_DATAW fd;
	HANDLE hFind = ::FindFirstFileW(strSrc + _T("*"), &fd);
	if (hFind == INVALID_HANDLE_VALUE)
	{
		error = u8"读不了插件包目录";
		return false;
	}

	bool bOk = true;
	do
	{
		if (wcscmp(fd.cFileName, L".") == 0 || wcscmp(fd.cFileName, L"..") == 0)
			continue;
		if ((fd.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) != 0)
		{
			error = u8"包内不允许符号链接/联接";
			bOk = false;
			break;
		}
		const CString strFrom = strSrc + fd.cFileName;
		const CString strTo   = strDst + fd.cFileName;
		if ((fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0)
		{
			if (!CopyWholeDir(strFrom, strTo, error))
			{
				bOk = false;
				break;
			}
		}
		else if (!::CopyFileW(strFrom, strTo, FALSE))
		{
			error = u8"复制包文件失败：" + WideToUtf8(fd.cFileName);
			bOk = false;
			break;
		}
	} while (::FindNextFileW(hFind, &fd));

	::FindClose(hFind);
	return bOk;
}






bool CopyDirLimited(const CString& srcDir, const CString& dstDir,
                    ULONGLONG& total, int& fileCount, std::string& error)
{
	const ULONGLONG kMaxDirBytes = 256ull * 1024 * 1024;	
	const int kMaxDirFiles = 2000;

	if (total > kMaxDirBytes || fileCount >= kMaxDirFiles)
	{
		error = u8"settings 目录超过上限（256 MiB / 2000 个文件）";
		return false;
	}
	if (!EnsureDir(dstDir))
	{
		error = u8"建不了 settings 子目录";
		return false;
	}

	CString pattern = srcDir;
	if (!pattern.IsEmpty() && pattern.Right(1) != _T("\\"))
		pattern += _T("\\");
	pattern += _T("*");

	WIN32_FIND_DATAW fd;
	HANDLE hFind = ::FindFirstFileW(pattern, &fd);
	if (hFind == INVALID_HANDLE_VALUE)
	{
		error = u8"读不了 settings 目录";
		return false;
	}

	bool bOk = true;
	do
	{
		if (wcscmp(fd.cFileName, L".") == 0 || wcscmp(fd.cFileName, L"..") == 0)
			continue;
		if ((fd.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) != 0)
		{
			error = u8"settings 目录里不允许符号链接/联接";
			bOk = false;
			break;
		}
		const CString from = srcDir + _T("\\") + fd.cFileName;
		const CString to = dstDir + _T("\\") + fd.cFileName;
		if ((fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0)
		{
			if (!CopyDirLimited(from, to, total, fileCount, error))
			{
				bOk = false;
				break;
			}
		}
		else
		{
			const ULONGLONG size = ((ULONGLONG)fd.nFileSizeHigh << 32) | fd.nFileSizeLow;
			total += size;
			++fileCount;
			if (total > kMaxDirBytes || fileCount > kMaxDirFiles)
			{
				error = u8"settings 目录超过上限（256 MiB / 2000 个文件）";
				bOk = false;
				break;
			}
			if (!::CopyFileW(from, to, FALSE))
			{
				error = u8"复制 settings 文件失败";
				bOk = false;
				break;
			}
		}
	} while (::FindNextFileW(hFind, &fd));
	::FindClose(hFind);
	return bOk;
}

bool ResolveSettings(const CString& workDir, const ParsedManifest& man,
                     const std::string& rawSettings, std::string& outSettings,
                     std::string& error)
{
	if (rawSettings.size() > 1024 * 1024)
	{
		error = u8"settings 超过 1 MiB";
		return false;
	}
	Json::Value settings(Json::objectValue);
	if (!rawSettings.empty())
	{
		Json::Reader reader;
		Json::Value parsed;
		if (!reader.parse(rawSettings, parsed, false) || !parsed.isObject())
		{
			error = u8"settings 不是合法 JSON 对象";
			return false;
		}
		settings = parsed;
	}

	Json::StreamWriterBuilder wb;
	wb["indentation"] = "";

	if (man.settingsSchemaJson.empty())
	{
		outSettings = Json::writeString(wb, settings);
		return true;
	}

	Json::Reader schemaReader;
	Json::Value schema;
	if (!schemaReader.parse(man.settingsSchemaJson, schema, false) || !schema.isObject())
	{
		error = u8"settings_schema 无法解析";
		return false;
	}
	const Json::Value& props = schema["properties"];
	if (!props.isObject())
	{
		outSettings = Json::writeString(wb, settings);
		return true;
	}
	if (props.size() > 64)
	{
		error = u8"settings_schema 项数超过上限（64）";
		return false;
	}

	for (Json::Value::const_iterator it = props.begin(); it != props.end(); ++it)
	{
		const std::string key = it.name();
		const Json::Value& prop = *it;
		if (!prop.isObject())
			continue;
		const std::string type = prop["type"].isString() ? prop["type"].asString() : "";
		if (type != "file" && type != "dir")
			continue;

		if (!settings.isMember(key))
		{
			if (prop["required"].isBool() && prop["required"].asBool())
			{
				error = u8"缺少必填设置：" + key;
				return false;
			}
			continue;
		}
		if (!settings[key].isString() || settings[key].asString().empty())
		{
			settings.removeMember(key);
			continue;
		}

		const CString srcPath = Utf8ToWide(settings[key].asString());
		const CString destDir = workDir + _T("settings\\") + Utf8ToWide(key);

		if (type == "file")
		{
			if (!IsRegularFile(srcPath))
			{
				error = u8"设置项不是普通文件：" + key;
				return false;
			}
			ULONGLONG fileSize = 0;
			if (!GetFileSize(srcPath, fileSize) || fileSize > kMaxSettingFileBytes)
			{
				error = u8"设置文件超过上限（1 GiB）：" + key;
				return false;
			}
			if (!EnsureDir(destDir))
			{
				error = u8"建不了 settings 目录：" + key;
				return false;
			}
			const CString base = BaseName(srcPath);
			const CString dst = destDir + _T("\\") + base;
			if (!::CopyFileW(srcPath, dst, FALSE))
			{
				error = u8"复制设置文件失败：" + WideToUtf8(base);
				return false;
			}
			settings[key] = WideToUtf8(CString(_T("settings\\")) + Utf8ToWide(key) +
			                           _T("\\") + base);
			
			std::string v = settings[key].asString();
			for (size_t i = 0; i < v.size(); ++i)
				if (v[i] == '\\') v[i] = '/';
			settings[key] = v;
		}
		else
		{
			const DWORD attr = ::GetFileAttributesW(srcPath);
			if (attr == INVALID_FILE_ATTRIBUTES || (attr & FILE_ATTRIBUTE_DIRECTORY) == 0 ||
			    (attr & FILE_ATTRIBUTE_REPARSE_POINT) != 0)
			{
				error = u8"设置项不是普通目录：" + key;
				return false;
			}
			ULONGLONG total = 0;
			int fileCount = 0;
			if (!CopyDirLimited(srcPath, destDir, total, fileCount, error))
				return false;
			std::string rel = WideToUtf8(CString(_T("settings\\")) + Utf8ToWide(key));
			for (size_t i = 0; i < rel.size(); ++i)
				if (rel[i] == '\\') rel[i] = '/';
			settings[key] = rel;
		}
	}

	outSettings = Json::writeString(wb, settings);
	return true;
}

bool CopyInputs(const std::vector<std::wstring>& inputs, const CString& inDir,
                std::vector<std::string>& relNames, std::string& error)
{
	relNames.clear();
	for (size_t i = 0; i < inputs.size(); ++i)
	{
		const CString src(inputs[i].c_str());
		if (!IsRegularFile(src))
		{
			error = u8"输入不是普通文件";
			return false;
		}

		CString base = BaseName(src);
		if (base.IsEmpty())
			base = _T("input");

		CString name;
		name.Format(_T("input%u"), (unsigned)i);
		const int dot = base.ReverseFind(_T('.'));
		if (dot > 0)
			name += base.Mid(dot);

		const CString dst = inDir + name;
		if (!::CopyFileW(src, dst, FALSE))
		{
			error = u8"复制输入失败：" + WideToUtf8(base);
			return false;
		}
		relNames.push_back(std::string("in/") + WideToUtf8(name));
	}
	return true;
}



CString SanitizeProfileId(const std::string& pluginId)
{
	CString out = _T("ArkoPDF.Plugin.");
	for (size_t i = 0; i < pluginId.size(); ++i)
	{
		const unsigned char c = (unsigned char)pluginId[i];
		if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
			(c >= '0' && c <= '9') || c == '.' || c == '_' || c == '-')
			out += (TCHAR)c;
		else
			out += _T('_');
	}
	if (out.GetLength() > 60)
		out = out.Left(60);
	return out;
}

bool EnsureAppContainer(const CString& profileName, PSID* ppSid, CString& error)
{
	*ppSid = NULL;
	HRESULT hr = ::CreateAppContainerProfile(
		(LPCWSTR)profileName,
		(LPCWSTR)profileName,
		L"ArkoPDF B-class plugin sandbox",
		NULL, 0, ppSid);

	if (hr == HRESULT_FROM_WIN32(ERROR_ALREADY_EXISTS))
	{
		hr = ::DeriveAppContainerSidFromAppContainerName((LPCWSTR)profileName, ppSid);
	}
	if (FAILED(hr) || *ppSid == NULL)
	{
		error.Format(_T("建不了 AppContainer（0x%08X）"), (unsigned)hr);
		return false;
	}
	return true;
}

bool GrantDirToSid(const CString& dir, PSID sid, CString& error)
{
	
	CString dirPath = dir;
	while (dirPath.GetLength() > 3 && dirPath.Right(1) == _T("\\"))
		dirPath.Delete(dirPath.GetLength() - 1);

	PACL pOldDacl = NULL;
	PSECURITY_DESCRIPTOR pSD = NULL;

	DWORD dw = ::GetNamedSecurityInfoW(
		(LPWSTR)dirPath.GetString(), SE_FILE_OBJECT, DACL_SECURITY_INFORMATION,
		NULL, NULL, &pOldDacl, NULL, &pSD);
	if (dw != ERROR_SUCCESS)
	{
		error.Format(_T("读工作目录 ACL 失败（%lu）"), dw);
		return false;
	}

	EXPLICIT_ACCESSW ea = {};
	ea.grfAccessPermissions = GENERIC_ALL;
	ea.grfAccessMode = GRANT_ACCESS;
	ea.grfInheritance = SUB_CONTAINERS_AND_OBJECTS_INHERIT;
	ea.Trustee.TrusteeForm = TRUSTEE_IS_SID;
	ea.Trustee.TrusteeType = TRUSTEE_IS_UNKNOWN;
	ea.Trustee.ptstrName = (LPWSTR)sid;

	PACL pNewDacl = NULL;
	dw = ::SetEntriesInAclW(1, &ea, pOldDacl, &pNewDacl);
	if (dw == ERROR_SUCCESS)
	{
		dw = ::SetNamedSecurityInfoW(
			(LPWSTR)dirPath.GetString(), SE_FILE_OBJECT, DACL_SECURITY_INFORMATION,
			NULL, NULL, pNewDacl, NULL);
	}

	if (pNewDacl != NULL)
		::LocalFree(pNewDacl);
	if (pSD != NULL)
		::LocalFree(pSD);

	if (dw != ERROR_SUCCESS)
	{
		error.Format(_T("给沙箱目录授权失败（%lu）"), dw);
		return false;
	}
	return true;
}



bool LaunchSandboxed(const CString& exe, const CString& cmdline, const CString& workDir,
                     PSID sid, const CString& tempDir, const CString& outsideProbe,
                     const TaskPluginRequest& req, DWORD& dwExitCode,
                     bool& bTimedOut, bool& bCancelled, bool& bLimitHit, CString& error)
{
	dwExitCode = (DWORD)-1;
	bTimedOut = false;
	bCancelled = false;
	bLimitHit = false;

	SECURITY_ATTRIBUTES sa = {};
	sa.nLength = sizeof(sa);
	sa.bInheritHandle = TRUE;

	const CString stdoutPath = workDir + _T("stdout.txt");
	const CString stderrPath = workDir + _T("stderr.txt");
	HANDLE hOut = ::CreateFileW(stdoutPath, GENERIC_WRITE,
		FILE_SHARE_READ | FILE_SHARE_WRITE, &sa, CREATE_ALWAYS,
		FILE_ATTRIBUTE_NORMAL, NULL);
	HANDLE hErr = ::CreateFileW(stderrPath, GENERIC_WRITE,
		FILE_SHARE_READ | FILE_SHARE_WRITE, &sa, CREATE_ALWAYS,
		FILE_ATTRIBUTE_NORMAL, NULL);
	HANDLE hIn = ::CreateFileW(L"NUL", GENERIC_READ,
		FILE_SHARE_READ | FILE_SHARE_WRITE, &sa, OPEN_EXISTING, 0, NULL);

	if (hOut == INVALID_HANDLE_VALUE || hErr == INVALID_HANDLE_VALUE || hIn == INVALID_HANDLE_VALUE)
	{
		if (hOut != INVALID_HANDLE_VALUE) ::CloseHandle(hOut);
		if (hErr != INVALID_HANDLE_VALUE) ::CloseHandle(hErr);
		if (hIn != INVALID_HANDLE_VALUE) ::CloseHandle(hIn);
		error = L"建不了沙箱 stdout/stderr 文件";
		return false;
	}

	SIZE_T cbAttr = 0;
	::InitializeProcThreadAttributeList(NULL, 1, 0, &cbAttr);
	std::vector<unsigned char> attrBuf(cbAttr);
	LPPROC_THREAD_ATTRIBUTE_LIST pAttr =
		reinterpret_cast<LPPROC_THREAD_ATTRIBUTE_LIST>(attrBuf.data());
	if (!::InitializeProcThreadAttributeList(pAttr, 1, 0, &cbAttr))
	{
		error.Format(_T("InitializeProcThreadAttributeList 失败（%lu）"), ::GetLastError());
		::CloseHandle(hOut); ::CloseHandle(hErr); ::CloseHandle(hIn);
		return false;
	}

	SECURITY_CAPABILITIES sc = {};
	sc.AppContainerSid = sid;
	sc.Capabilities = NULL;
	sc.CapabilityCount = 0;
	sc.Reserved = 0;

	if (!::UpdateProcThreadAttribute(pAttr, 0, PROC_THREAD_ATTRIBUTE_SECURITY_CAPABILITIES,
	                                 &sc, sizeof(sc), NULL, NULL))
	{
		error.Format(_T("设置 AppContainer 属性失败（%lu）"), ::GetLastError());
		::DeleteProcThreadAttributeList(pAttr);
		::CloseHandle(hOut); ::CloseHandle(hErr); ::CloseHandle(hIn);
		return false;
	}

	STARTUPINFOEXW si = {};
	si.StartupInfo.cb = sizeof(si);
	si.StartupInfo.dwFlags = STARTF_USESTDHANDLES;
	si.StartupInfo.hStdInput = hIn;
	si.StartupInfo.hStdOutput = hOut;
	si.StartupInfo.hStdError = hErr;
	si.lpAttributeList = pAttr;

	
	
	std::wstring env;
	auto addEnv = [&env](const wchar_t* pszName, const std::wstring& value)
	{
		env += pszName;
		env += L'=';
		env += value;
		env.push_back(L'\0');
	};
	addEnv(L"TEMP", std::wstring((LPCWSTR)tempDir));
	addEnv(L"TMP", std::wstring((LPCWSTR)tempDir));
	addEnv(L"LOCALAPPDATA", std::wstring((LPCWSTR)tempDir));
	addEnv(L"APPDATA", std::wstring((LPCWSTR)tempDir));
	addEnv(L"PATH", L"C:\\Windows\\System32;C:\\Windows");
	addEnv(L"SystemRoot", L"C:\\Windows");
	
	if (req.exposeProbe)
		addEnv(L"ARKOPDF_OUTSIDE_PROBE", std::wstring((LPCWSTR)outsideProbe));
	env.push_back(L'\0');

	PROCESS_INFORMATION pi = {};
	CString mutableCmd = cmdline;
	const DWORD dwFlags = EXTENDED_STARTUPINFO_PRESENT | CREATE_SUSPENDED | CREATE_NO_WINDOW |
	                      CREATE_UNICODE_ENVIRONMENT;

	BOOL bOk = ::CreateProcessW((LPCWSTR)exe, mutableCmd.GetBuffer(), NULL, NULL, TRUE,
		dwFlags, (LPVOID)env.c_str(), (LPCWSTR)workDir, &si.StartupInfo, &pi);
	mutableCmd.ReleaseBuffer();

	if (!bOk)
	{
		
		const DWORD dwCreateErr = ::GetLastError();
		HANDLE hTok = NULL;
		HANDLE hPrimary = NULL;
		if (::OpenProcessToken(::GetCurrentProcess(),
			TOKEN_DUPLICATE | TOKEN_QUERY | TOKEN_ASSIGN_PRIMARY, &hTok) &&
			::DuplicateTokenEx(hTok, MAXIMUM_ALLOWED, NULL, SecurityImpersonation,
				TokenPrimary, &hPrimary))
		{
			mutableCmd = cmdline;
			bOk = ::CreateProcessAsUserW(hPrimary, (LPCWSTR)exe, mutableCmd.GetBuffer(),
				NULL, NULL, TRUE, dwFlags, (LPVOID)env.c_str(), (LPCWSTR)workDir,
				&si.StartupInfo, &pi);
			mutableCmd.ReleaseBuffer();
		}
		if (hPrimary != NULL) ::CloseHandle(hPrimary);
		if (hTok != NULL) ::CloseHandle(hTok);

		if (!bOk)
		{
			error.Format(_T("启动沙箱进程失败（CreateProcess=%lu）"), dwCreateErr);
			::DeleteProcThreadAttributeList(pAttr);
			::CloseHandle(hOut); ::CloseHandle(hErr); ::CloseHandle(hIn);
			return false;
		}
	}

	::DeleteProcThreadAttributeList(pAttr);

	HANDLE hJob = ::CreateJobObjectW(NULL, NULL);
	if (hJob == NULL)
	{
		error.Format(_T("建不了沙箱 Job（%lu）—— 拒绝在无限额下运行"), ::GetLastError());
		::TerminateProcess(pi.hProcess, 1);
		::WaitForSingleObject(pi.hProcess, 5000);
		if (pi.hThread != NULL) ::CloseHandle(pi.hThread);
		if (pi.hProcess != NULL) ::CloseHandle(pi.hProcess);
		::CloseHandle(hOut); ::CloseHandle(hErr); ::CloseHandle(hIn);
		return false;
	}

	JOBOBJECT_EXTENDED_LIMIT_INFORMATION jeli = {};
	jeli.BasicLimitInformation.LimitFlags =
		JOB_OBJECT_LIMIT_ACTIVE_PROCESS |
		JOB_OBJECT_LIMIT_PROCESS_MEMORY |
		JOB_OBJECT_LIMIT_JOB_MEMORY |
		JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE;
	jeli.BasicLimitInformation.ActiveProcessLimit = 1;
	jeli.ProcessMemoryLimit = 512ull * 1024ull * 1024ull;
	jeli.JobMemoryLimit = 512ull * 1024ull * 1024ull;

	
	
	if (!::SetInformationJobObject(hJob, JobObjectExtendedLimitInformation, &jeli, sizeof(jeli)) ||
		!::AssignProcessToJobObject(hJob, pi.hProcess))
	{
		error.Format(_T("沙箱 Job 限额绑定失败（%lu）—— 拒绝在无限额下运行"), ::GetLastError());
		::TerminateProcess(pi.hProcess, 1);
		::WaitForSingleObject(pi.hProcess, 5000);
		if (pi.hThread != NULL) ::CloseHandle(pi.hThread);
		if (pi.hProcess != NULL) ::CloseHandle(pi.hProcess);
		::CloseHandle(hJob);
		::CloseHandle(hOut); ::CloseHandle(hErr); ::CloseHandle(hIn);
		return false;
	}

	::ResumeThread(pi.hThread);

	bool bWaitFailed = false;
	const ULONGLONG deadline = ::GetTickCount64() + (ULONGLONG)req.timeoutMs;
	int lastPercent = -1;
	std::wstring lastMsg;
	ULONGLONG lastOutCheck = 0;

	for (;;)
	{
		const DWORD dwWait = ::WaitForSingleObject(pi.hProcess, 250);
		if (dwWait == WAIT_OBJECT_0)
			break;
		if (dwWait == WAIT_FAILED)
		{
			bWaitFailed = true;
			error.Format(_T("等待插件进程失败（%lu）"), ::GetLastError());
			::TerminateJobObject(hJob, 3);
			::WaitForSingleObject(pi.hProcess, 5000);
			break;
		}

		if (req.cancel != NULL && req.cancel->load())
		{
			bCancelled = true;
			error = L"任务已取消";
			::TerminateJobObject(hJob, 2);
			::WaitForSingleObject(pi.hProcess, 5000);
			break;
		}
		if (::GetTickCount64() >= deadline)
		{
			bTimedOut = true;
			error = L"插件超时，已被终止";
			::TerminateJobObject(hJob, 1);
			::WaitForSingleObject(pi.hProcess, 5000);
			break;
		}

		
		if (req.progress)
		{
			int p = 0;
			std::wstring m;
			if (ReadProgress(workDir, p, m) && (p != lastPercent || m != lastMsg))
			{
				lastPercent = p;
				lastMsg = m;
				req.progress(p, m);
			}
		}

		
		ULONGLONG cbOut = 0, cbErr = 0;
		GetFileSize(stdoutPath, cbOut);
		GetFileSize(stderrPath, cbErr);
		if (cbOut > kMaxStdoutBytes || cbErr > kMaxStdoutBytes)
		{
			bLimitHit = true;
			error = L"插件日志输出超过 4 MiB，已被终止";
			::TerminateJobObject(hJob, 4);
			::WaitForSingleObject(pi.hProcess, 5000);
			break;
		}

		
		
		const ULONGLONG now = ::GetTickCount64();
		if (now - lastOutCheck >= 1000)
		{
			lastOutCheck = now;
			if (DirTreeSize(workDir + _T("out"), kMaxOutputTotalBytes, 0) > kMaxOutputTotalBytes)
			{
				bLimitHit = true;
				error = L"插件输出超过总量上限（2 GiB），已被终止";
				::TerminateJobObject(hJob, 4);
				::WaitForSingleObject(pi.hProcess, 5000);
				break;
			}
			if (DirTreeSize(workDir, kMaxWorkTotalBytes, 0) > kMaxWorkTotalBytes)
			{
				bLimitHit = true;
				error = L"插件工作目录超过总量上限（8 GiB），已被终止";
				::TerminateJobObject(hJob, 4);
				::WaitForSingleObject(pi.hProcess, 5000);
				break;
			}
		}
	}

	::GetExitCodeProcess(pi.hProcess, &dwExitCode);

	if (pi.hThread != NULL) ::CloseHandle(pi.hThread);
	if (pi.hProcess != NULL) ::CloseHandle(pi.hProcess);
	::CloseHandle(hJob);
	::CloseHandle(hOut);
	::CloseHandle(hErr);
	::CloseHandle(hIn);

	return !bWaitFailed && !bTimedOut && !bCancelled && !bLimitHit;
}



bool FinishTask(const CString& workDir, const CString& requestedOut, bool overwrite,
                DWORD dwExitCode, TaskPluginResult& result)
{
	
	
	const CString resultPath = workDir + _T("result.json");
	std::string text;
	if (!ReadUtf8File(resultPath, text))
	{
		result.message = u8"插件退出 0 但没有写 result.json（协议要求必须有）";
		return false;
	}

	Json::Reader reader;
	Json::Value root;
	if (!reader.parse(text, root, false) || !root.isObject())
	{
		result.message = u8"result.json 不是合法 JSON";
		return false;
	}

	const std::string status = root["status"].isString() ? root["status"].asString() : "";
	if (status != "ok")
	{
		result.message = u8"插件报告失败：";
		if (root["message"].isString())
			result.message += root["message"].asString();
		return false;
	}

	const CString outDir = workDir + _T("out\\");
	CString copyTo = requestedOut;
	if (!copyTo.IsEmpty() && !EnsureDir(copyTo))
	{
		result.message = u8"建不了用户输出目录";
		return false;
	}

	const Json::Value& outputs = root["outputs"];
	if (outputs.isArray() && outputs.size() > (Json::ArrayIndex)kMaxOutputFiles)
	{
		result.message = u8"插件输出文件数超过上限（1000）";
		return false;
	}

	
	struct OutFile { CString rel; CString src; CString dst; };
	std::vector<OutFile> files;
	ULONGLONG totalBytes = 0;

	if (outputs.isArray())
	{
		for (Json::ArrayIndex i = 0; i < outputs.size(); ++i)
		{
			if (!outputs[i].isString())
				continue;
			CString rel;
			if (!NormalizeOutputRel(Utf8ToWide(outputs[i].asString()), rel))
			{
				result.message = u8"插件输出的路径不合法：" + outputs[i].asString();
				return false;
			}
			const CString src = outDir + rel;
			if (!IsRegularFile(src))
			{
				result.message = u8"插件输出文件不存在（或不是普通文件）：" + WideToUtf8(rel);
				return false;
			}
			if (!CheckOutputFile(src, rel, totalBytes, result.message))
				return false;

			OutFile f;
			f.rel = rel;
			f.src = src;
			if (!copyTo.IsEmpty())
			{
				f.dst = JoinPath(copyTo, rel);
				if (!overwrite && ::GetFileAttributesW(f.dst) != INVALID_FILE_ATTRIBUTES)
				{
					result.outputConflict = true;
					result.message = u8"输出目录已有同名文件，未覆盖（可确认后重试）：" +
					                 WideToUtf8(rel);
					return false;
				}
			}
			files.push_back(f);
		}
	}

	for (size_t i = 0; i < files.size(); ++i)
	{
		if (copyTo.IsEmpty())
			continue;
		const int slash = files[i].dst.ReverseFind(_T('\\'));
		if (slash > 0 && !EnsureDir(files[i].dst.Left(slash)))
		{
			result.message = u8"建不了输出子目录：" + WideToUtf8(files[i].rel);
			return false;
		}
		if (!::CopyFileW(files[i].src, files[i].dst, overwrite ? FALSE : TRUE))
		{
			result.message = u8"复制插件输出失败：" + WideToUtf8(files[i].rel);
			return false;
		}
		result.copiedFiles.push_back(std::wstring((LPCWSTR)files[i].dst));
	}
	for (size_t i = 0; i < files.size(); ++i)
		result.outputs.push_back(WideToUtf8(files[i].rel));

	result.ok = true;
	result.outDir = (LPCWSTR)outDir;

	
	if (root["app_container"].isBool())
		result.message += std::string(" app_container=") + (root["app_container"].asBool() ? "true" : "false");
	if (root["outside_read"].isBool())
		result.message += std::string(" outside_read=") + (root["outside_read"].asBool() ? "true" : "false");
	if (root["network_ok"].isBool())
		result.message += std::string(" network_ok=") + (root["network_ok"].asBool() ? "true" : "false");
	return true;
}

} 

TaskPluginResult RunTaskPlugin(const TaskPluginRequest& req)
{
	TaskPluginResult result;
	if (req.pluginId.empty())
	{
		result.message = u8"pluginId 为空";
		return result;
	}
	if (!SafePluginId(req.pluginId))
	{
		result.message = u8"pluginId 不合法（只允许字母/数字/点/下划线/连字符）";
		return result;
	}

	const CString pluginName(req.pluginId.c_str());
	if (IsPluginDisabled(pluginName))
	{
		result.message = u8"插件已被用户停用";
		return result;
	}

	const CString pluginDir = PluginDirForName(pluginName);
	ParsedManifest man;
	std::string reason;

	bool bVerified = VerifyPluginPackage(std::wstring((LPCWSTR)pluginDir), man, reason);
#ifdef _DEBUG
	
	if (!bVerified)
	{
		LogText(CString(L"[plugin] B 类验签失败（") +
		        CString(CA2W(reason.c_str(), CP_UTF8)) +
		        L"）；**Debug 跳过验签**");
		reason.clear();
		if (!ParseManifestUnverified(std::wstring((LPCWSTR)pluginDir), man, reason))
		{
			result.message = u8"Debug 解析清单失败：" + reason;
			return result;
		}
	}
#else
	if (!bVerified)
	{
		result.message = u8"包校验失败：" + reason;
		return result;
	}
#endif

	if (man.className != "B")
	{
		result.message = u8"不是 B 类插件（class=" + man.className + "）";
		return result;
	}

	if (bVerified)
	{
		std::vector<RevocationEntry> revocations;
		std::string revError;
		LoadRevocations(revocations, revError);
		std::string revReason;
		if (IsRevoked(revocations, man, revReason))
		{
			result.message = u8"插件已被吊销：" + revReason;
			return result;
		}
	}

	
	PruneWorkRoot(PluginWorkRoot(req.pluginId), CString());

	CString workDir = NewWorkDir(req.pluginId);
	if (!workDir.IsEmpty() && workDir.Right(1) != _T("\\"))
		workDir += _T("\\");

	const CString pkgDir = workDir + _T("pkg\\");
	const CString inDir = workDir + _T("in\\");
	const CString outDir = workDir + _T("out\\");
	const CString tempDir = workDir + _T("temp\\");
	const CString settingsDir = workDir + _T("settings\\");

	if (!EnsureDir(workDir) || !EnsureDir(pkgDir) || !EnsureDir(inDir) ||
		!EnsureDir(outDir) || !EnsureDir(tempDir) || !EnsureDir(settingsDir))
	{
		result.message = u8"建不了沙箱工作目录";
		return result;
	}

	CString workNoTrail = workDir;
	while (!workNoTrail.IsEmpty() && workNoTrail.Right(1) == _T("\\"))
		workNoTrail.Delete(workNoTrail.GetLength() - 1);

	
	CString outsideProbe;
	if (req.exposeProbe)
	{
		const int nSlash = workNoTrail.ReverseFind(_T('\\'));
		outsideProbe = workNoTrail.Left(nSlash) + _T("\\outside-probe.txt");
		WriteUtf8File(outsideProbe, "arkopdf-outside-probe");
	}

	const CString profile = SanitizeProfileId(WideToUtf8(CString(req.pluginId.c_str())));
	PSID sid = NULL;
	CString err;
	if (!EnsureAppContainer(profile, &sid, err))
	{
		result.message = WideToUtf8(err);
		return result;
	}

	
	
	const CString* dirs[] = { &workDir, &pkgDir, &inDir, &outDir, &tempDir, &settingsDir };
	for (int i = 0; i < (int)(sizeof(dirs) / sizeof(dirs[0])); ++i)
	{
		if (!GrantDirToSid(*dirs[i], sid, err))
		{
			::FreeSid(sid);
			result.message = WideToUtf8(err);
			return result;
		}
	}

	const bool bCopied = bVerified
		? CopyManifestPackage(pluginDir, man, pkgDir, reason)
		: CopyWholeDir(pluginDir, pkgDir, reason);
	if (!bCopied)
	{
		::FreeSid(sid);
		result.message = reason;
		return result;
	}

	std::vector<std::string> inputRels;
	if (!CopyInputs(req.inputs, inDir, inputRels, reason))
	{
		::FreeSid(sid);
		result.message = reason;
		return result;
	}

	Json::Value requestRoot(Json::objectValue);
	requestRoot["output"] = "out";
	Json::Value inputs(Json::arrayValue);
	for (size_t i = 0; i < inputRels.size(); ++i)
		inputs.append(inputRels[i]);
	requestRoot["inputs"] = inputs;

	
	std::string resolvedSettings;
	if (!ResolveSettings(workDir, man, req.settingsJson, resolvedSettings, reason))
	{
		::FreeSid(sid);
		result.message = reason;
		return result;
	}
	Json::Value settings(Json::objectValue);
	if (!resolvedSettings.empty())
	{
		Json::Reader settingsReader;
		settingsReader.parse(resolvedSettings, settings, false);
	}
	requestRoot["settings"] = settings;

	Json::StreamWriterBuilder wb;
	wb["indentation"] = "";
	const CString requestPath = workDir + _T("request.json");
	if (!WriteUtf8File(requestPath, Json::writeString(wb, requestRoot)))
	{
		::FreeSid(sid);
		result.message = u8"写不了 request.json";
		return result;
	}

	const CString exe = pkgDir + ToWinPath(man.entryExe);
	if (!IsRegularFile(exe))
	{
		::FreeSid(sid);
		result.message = u8"入口 exe 不在沙箱包内";
		return result;
	}

	
	
	CString workArg = workDir;
	while (!workArg.IsEmpty() && workArg.Right(1) == _T("\\"))
		workArg.Delete(workArg.GetLength() - 1);

	CString cmd;
	if (req.exposeProbe)
	{
		CString outsideArg = outsideProbe;
		while (!outsideArg.IsEmpty() && outsideArg.Right(1) == _T("\\"))
			outsideArg.Delete(outsideArg.GetLength() - 1);
		cmd.Format(L"\"%s\" --request \"%s\" --work \"%s\" --outside \"%s\"",
			(LPCWSTR)exe, (LPCWSTR)requestPath, (LPCWSTR)workArg, (LPCWSTR)outsideArg);
	}
	else
	{
		cmd.Format(L"\"%s\" --request \"%s\" --work \"%s\"",
			(LPCWSTR)exe, (LPCWSTR)requestPath, (LPCWSTR)workArg);
	}

	DWORD dwExitCode = (DWORD)-1;
	bool bTimedOut = false, bCancelled = false, bLimitHit = false;
	const bool bLaunched = LaunchSandboxed(exe, cmd, workDir, sid, tempDir, outsideProbe, req,
	                                       dwExitCode, bTimedOut, bCancelled, bLimitHit, err);
	::FreeSid(sid);

	if (req.exposeProbe && !outsideProbe.IsEmpty())
		::DeleteFileW(outsideProbe);

	result.exitCode = (int)dwExitCode;
	result.workDir = (LPCWSTR)workDir;

	if (!bLaunched)
	{
		result.message = WideToUtf8(err);
		if (bCancelled)
			result.cancelled = true;
		else if (bTimedOut || bLimitHit)
			RecordTaskFailure(pluginName, result.message);
		return result;
	}
	if (dwExitCode != 0)
	{
		CString msg;
		msg.Format(L"插件退出码 %lu（stdout/stderr 见工作目录）", dwExitCode);
		result.message = WideToUtf8(msg);
		RecordTaskFailure(pluginName, result.message);
		return result;
	}

	if (!FinishTask(workDir, CString(req.outputDir.c_str()), req.overwriteOutputs,
	                dwExitCode, result))
	{
		
		if (!result.outputConflict)
			RecordTaskFailure(pluginName, result.message);
		return result;
	}

	
	
	WriteFailureCount(pluginName, 0);
	if (!req.keepWorkOnSuccess && !req.outputDir.empty())
	{
		RemoveDirTree(workNoTrail);
		result.workDir.clear();
		result.outDir.clear();
	}
	return result;
}

bool RunTaskPluginFromRequestFile(const std::wstring& requestPath, std::string& error)
{
	error.clear();
	std::string text;
	if (!ReadUtf8File(CString(requestPath.c_str()), text))
	{
		error = u8"读不了请求文件";
		return false;
	}

	Json::Reader reader;
	Json::Value root;
	if (!reader.parse(text, root, false) || !root.isObject())
	{
		error = u8"请求不是合法 JSON";
		return false;
	}

	TaskPluginRequest req;
	req.pluginId = Utf8ToWide(root["plugin"].isString() ? root["plugin"].asString() : "").GetString();
	if (root["output"].isString())
		req.outputDir = Utf8ToWide(root["output"].asString()).GetString();
	if (root["timeout_ms"].isInt())
		req.timeoutMs = root["timeout_ms"].asInt();
	if (req.timeoutMs < 5000) req.timeoutMs = 5000;
	if (req.timeoutMs > 600000) req.timeoutMs = 600000;

	
	req.keepWorkOnSuccess = !root["keep_work"].isBool() || root["keep_work"].asBool();
	req.exposeProbe = root["probe"].isBool() && root["probe"].asBool();
	req.overwriteOutputs = root["overwrite"].isBool() && root["overwrite"].asBool();

	if (root["settings"].isObject())
	{
		Json::StreamWriterBuilder wb;
		wb["indentation"] = "";
		req.settingsJson = Json::writeString(wb, root["settings"]);
	}

	const Json::Value& inputs = root["inputs"];
	if (inputs.isArray())
	{
		for (Json::ArrayIndex i = 0; i < inputs.size(); ++i)
		{
			if (inputs[i].isString())
				req.inputs.push_back(Utf8ToWide(inputs[i].asString()).GetString());
		}
	}

	const TaskPluginResult result = RunTaskPlugin(req);
	if (!result.ok)
	{
		error = result.message;
		return false;
	}

	LogText(CString(L"[plugin] 任务完成：") + CString(req.pluginId.c_str()) +
	        L" / " + CString(CA2W(result.message.c_str(), CP_UTF8)));
	return true;
}

void ResetTaskFailures(const std::wstring& pluginId)
{
	if (!SafePluginId(pluginId))
		return;
	WriteFailureCount(CString(pluginId.c_str()), 0);
}

void CleanupTaskPluginData(const std::wstring& pluginId)
{
	if (!SafePluginId(pluginId))
		return;

	const std::string idUtf8 = WideToUtf8(CString(pluginId.c_str()));
	const CString profile = SanitizeProfileId(idUtf8);
	const HRESULT hr = ::DeleteAppContainerProfile((LPCWSTR)profile);
	if (SUCCEEDED(hr))
	{
		LogText(CString(L"[plugin] 已删除 AppContainer profile：") + profile);
	}
	else if (hr != HRESULT_FROM_WIN32(ERROR_NOT_FOUND))
	{
		CString msg;
		msg.Format(L"[plugin] 删 AppContainer profile 失败（0x%08X）：%s",
		           (unsigned)hr, (LPCWSTR)profile);
		LogText(msg);
	}

	const CString root = PluginWorkRoot(pluginId);
	if (::GetFileAttributesW(root) != INVALID_FILE_ATTRIBUTES)
	{
		if (RemoveDirTree(root))
			LogText(CString(L"[plugin] 已清理沙箱工作目录：") + root);
		else
			LogText(CString(L"[plugin] 沙箱工作目录清理失败（下次启动不影响）：") + root);
	}
	WriteFailureCount(CString(pluginId.c_str()), 0);
}

} 
