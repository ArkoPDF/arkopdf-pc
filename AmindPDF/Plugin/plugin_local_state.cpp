





#include "pch.h"

#include "plugin_local_state.h"
#include "plugin_loader.h"				
										
#include "../AuthCpp/CTokenStore.h"		

#include <vector>
#include <shellapi.h>

namespace amdplugin
{

namespace
{


const wchar_t* kDisabledFile = L"plugins.disabled.txt";

const wchar_t* kRemoveFile = L"plugins.pendingremove.txt";

CString LocalStateDir()
{
	
	
	
	const CString strToken = CTokenStore::FilePath();
	if (strToken.IsEmpty())
		return CString();
	const int nSlash = strToken.ReverseFind(_T('\\'));
	return (nSlash < 0) ? CString() : strToken.Left(nSlash + 1);
}








void ReadList(const wchar_t* pszFile, std::vector<CString>& out)
{
	out.clear();
	const CString strPath = LocalStateDir() + pszFile;
	if (strPath.IsEmpty())
		return;

	CFile file;
	if (!file.Open(strPath, CFile::modeRead | CFile::shareDenyNone))
		return;
	const ULONGLONG ullLen = file.GetLength();
	if (ullLen == 0 || ullLen > (256ull * 1024ull))
	{
		file.Close();
		return;
	}
	std::vector<char> buf((size_t)ullLen + 1, 0);
	file.Read(buf.data(), (UINT)ullLen);
	file.Close();

	const CStringW strAll(CA2W(buf.data(), CP_UTF8));
	int nStart = 0;
	while (nStart < strAll.GetLength())
	{
		int nEnd = strAll.Find(_T('\n'), nStart);
		if (nEnd < 0)
			nEnd = strAll.GetLength();
		CString strLine = strAll.Mid(nStart, nEnd - nStart);
		strLine.Trim();
		if (!strLine.IsEmpty())
			out.push_back(strLine);
		nStart = nEnd + 1;
	}
}


void WriteList(const wchar_t* pszFile, const std::vector<CString>& items)
{
	const CString strDir = LocalStateDir();
	if (strDir.IsEmpty())
		return;

	CStringA aOut;						
	for (size_t i = 0; i < items.size(); ++i)
	{
		aOut += (LPCSTR)CT2A(items[i], CP_UTF8);
		aOut += "\r\n";
	}

	const CString strPath = strDir + pszFile;
	const CString strTmp = strPath + _T(".tmp");
	{
		CFile f;
		if (!f.Open(strTmp, CFile::modeCreate | CFile::modeWrite | CFile::shareExclusive))
		{
			LogText(CString(L"[plugin] 状态清单写不进去：") + pszFile);
			return;
		}
		if (aOut.GetLength() > 0)
			f.Write(aOut.GetString(), (UINT)aOut.GetLength());
		f.Close();
	}
	if (!::MoveFileExW(strTmp, strPath, MOVEFILE_REPLACE_EXISTING))
	{
		LogText(CString(L"[plugin] 状态清单落盘失败：") + pszFile);
		::DeleteFileW(strTmp);
	}
}

bool ContainsName(const std::vector<CString>& v, const CString& strName)
{
	for (size_t i = 0; i < v.size(); ++i)
	{
		if (v[i].CompareNoCase(strName) == 0)
			return true;
	}
	return false;
}


bool SafeName(const CString& strName)
{
	if (strName.IsEmpty() || strName.GetLength() > 64)
		return false;
	for (int i = 0; i < strName.GetLength(); ++i)
	{
		const TCHAR c = strName[i];
		const bool bOk = (c >= _T('A') && c <= _T('Z')) || (c >= _T('a') && c <= _T('z')) ||
		                 (c >= _T('0') && c <= _T('9')) || c == _T('_') || c == _T('-');
		if (!bOk)
			return false;
	}
	return true;
}

}	

bool IsPluginDisabled(const CString& strName)
{
	std::vector<CString> v;
	ReadList(kDisabledFile, v);
	return ContainsName(v, strName);
}

void SetPluginDisabled(const CString& strName, bool bDisabled)
{
	if (!SafeName(strName))
		return;

	std::vector<CString> v;
	ReadList(kDisabledFile, v);

	std::vector<CString> out;
	for (size_t i = 0; i < v.size(); ++i)
	{
		if (v[i].CompareNoCase(strName) != 0)
			out.push_back(v[i]);
	}
	if (bDisabled)
		out.push_back(strName);
	WriteList(kDisabledFile, out);

	CString strMsg;
	strMsg.Format(L"[plugin] %s 已%s（**下次启动生效**）",
	              (LPCWSTR)strName, bDisabled ? L"停用" : L"启用");
	LogText(strMsg);
}

void AddPendingRemoval(const CString& strName)
{
	if (!SafeName(strName))
		return;

	std::vector<CString> v;
	ReadList(kRemoveFile, v);
	if (!ContainsName(v, strName))
	{
		v.push_back(strName);
		WriteList(kRemoveFile, v);
	}

	
	{
		std::vector<CString> dis;
		ReadList(kDisabledFile, dis);
		std::vector<CString> keep;
		for (size_t i = 0; i < dis.size(); ++i)
		{
			if (dis[i].CompareNoCase(strName) != 0)
				keep.push_back(dis[i]);
		}
		if (keep.size() != dis.size())
			WriteList(kDisabledFile, keep);
	}

	LogText(CString(L"[plugin] ") + strName + L" 已记下待卸载（**下次启动时删除**）");
}

bool RemoveDirTree(const CString& strIn)
{
	CString strDir = strIn;
	while (!strDir.IsEmpty() && strDir[strDir.GetLength() - 1] == _T('\\'))
		strDir.Delete(strDir.GetLength() - 1);
	if (strDir.IsEmpty())
		return false;

	const CString strPattern = strDir + _T("\\*");
	WIN32_FIND_DATAW fd;
	HANDLE hFind = ::FindFirstFileW(strPattern, &fd);
	if (hFind != INVALID_HANDLE_VALUE)
	{
		do
		{
			if (wcscmp(fd.cFileName, L".") == 0 || wcscmp(fd.cFileName, L"..") == 0)
				continue;
			const CString strChild = strDir + _T("\\") + fd.cFileName;
			if ((fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0)
			{
				RemoveDirTree(strChild);
			}
			else
			{
				
				::SetFileAttributesW(strChild, FILE_ATTRIBUTE_NORMAL);
				::DeleteFileW(strChild);
			}
		} while (::FindNextFileW(hFind, &fd));
		::FindClose(hFind);
	}
	return ::RemoveDirectoryW(strDir) != FALSE;
}






bool RemoveDirsElevated(const std::vector<CString>& dirs)
{
	if (dirs.empty())
		return false;

	CString csCmd = L"/c ";
	for (size_t i = 0; i < dirs.size(); ++i)
	{
		csCmd += L"rmdir /s /q \"";
		csCmd += dirs[i];
		csCmd += L"\" & ";
	}
	csCmd += L"exit /b 0";

	SHELLEXECUTEINFOW sei;
	memset(&sei, 0, sizeof(sei));
	sei.cbSize = sizeof(sei);
	sei.fMask = SEE_MASK_NOCLOSEPROCESS | SEE_MASK_FLAG_NO_UI;
	sei.lpVerb = L"runas";
	sei.lpFile = L"cmd.exe";
	sei.lpParameters = csCmd;
	sei.nShow = SW_HIDE;

	if (!::ShellExecuteExW(&sei))
	{
		CString csErr;
		csErr.Format(L"[plugin] 请求管理员权限删除失败（err=%lu）—— 下次启动会再试一遍",
		             ::GetLastError());
		LogText(csErr);
		return false;
	}
	if (sei.hProcess != NULL)
	{
		::WaitForSingleObject(sei.hProcess, 30000);
		::CloseHandle(sei.hProcess);
	}
	return true;
}

void ApplyPendingRemovals()
{
	const CString strRoot = PluginsRoot();
	if (strRoot.IsEmpty())
		return;

	std::vector<CString> pending;
	ReadList(kRemoveFile, pending);
	if (pending.empty())
		return;

	std::vector<CString> failedDirs;

	for (size_t i = 0; i < pending.size(); ++i)
	{
		const CString& strName = pending[i];
		if (!SafeName(strName))
			continue;

		
		
		const CString strDir = strRoot + strName;
		const DWORD dwAttr = ::GetFileAttributesW(strDir);
		if (dwAttr == INVALID_FILE_ATTRIBUTES || (dwAttr & FILE_ATTRIBUTE_DIRECTORY) == 0)
		{
			LogText(CString(L"[plugin] 待卸载的 ") + strName + L" 目录已经不在了（跳过）");
			continue;
		}

		if (RemoveDirTree(strDir))
			LogText(CString(L"[plugin] 已卸载：") + strName);
		else
		{
			CString strErr;
			strErr.Format(L"[plugin] 卸载 %s 失败（err=%lu）—— 下次启动会再试一遍",
			              (LPCWSTR)strName, ::GetLastError());
			LogText(strErr);
			failedDirs.push_back(strDir);
		}
	}

	





	if (!failedDirs.empty())
	{
		CString csMsg;
		csMsg.Format(L"[plugin] 有 %d 个待卸载目录删不掉，请求管理员权限…",
		             (int)failedDirs.size());
		LogText(csMsg);
		RemoveDirsElevated(failedDirs);
	}

	
	
	std::vector<CString> left;
	for (size_t i = 0; i < pending.size(); ++i)
	{
		if (::GetFileAttributesW(strRoot + pending[i]) != INVALID_FILE_ATTRIBUTES)
			left.push_back(pending[i]);
	}
	if (left.size() != pending.size())
		WriteList(kRemoveFile, left);
}

std::vector<CString> ListInstalledPluginIds()
{
	std::vector<CString> out;

	
	const CString roots[2] = { PluginsRoot(), UserPluginsRoot() };
	for (int r = 0; r < 2; ++r)
	{
		const CString& strRoot = roots[r];
		if (strRoot.IsEmpty())
			continue;

		const CString strPattern = strRoot + _T("*");
		WIN32_FIND_DATAW fd;
		HANDLE hFind = ::FindFirstFileW(strPattern, &fd);
		if (hFind == INVALID_HANDLE_VALUE)
			continue;

		do
		{
			if ((fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) == 0)
				continue;
			if (wcscmp(fd.cFileName, L".") == 0 || wcscmp(fd.cFileName, L"..") == 0)
				continue;

			
			
			const CString strSub = strRoot + fd.cFileName + _T("\\");
			const bool bHasManifest =
				(::GetFileAttributesW(strSub + _T("plugin.json")) != INVALID_FILE_ATTRIBUTES);

			bool bHasDll = false;
			WIN32_FIND_DATAW fdDll;
			HANDLE hDll = ::FindFirstFileW(strSub + _T("*.dll"), &fdDll);
			if (hDll != INVALID_HANDLE_VALUE)
			{
				bHasDll = true;
				::FindClose(hDll);
			}
			if (!bHasManifest && !bHasDll)
				continue;

			bool bSeen = false;
			for (size_t i = 0; i < out.size(); ++i)
			{
				if (out[i].CompareNoCase(fd.cFileName) == 0)
				{
					bSeen = true;
					break;
				}
			}
			if (!bSeen)
				out.push_back(fd.cFileName);
		} while (::FindNextFileW(hFind, &fd));

		::FindClose(hFind);
	}

	
	
	{
		CString strMsg;
		strMsg.Format(L"[plugin] 插件管理：本机已装 %d 个（%s）",
		              (int)out.size(), (LPCWSTR)([&] {
		                  CString s;
		                  for (size_t i = 0; i < out.size(); ++i)
		                  {
		                      if (i) s += L", ";
		                      s += out[i];
		                  }
		                  return s;
		              }()));
		LogText(strMsg);
	}
	return out;
}

}	
