#include "pch.h"
#include "plugin_loader.h"
#include "plugin_local_state.h"	
#include "plugin_manifest.h"	
#include "plugin_revocation.h"	
#include "plugin_trust.h"		
#include "plugin_registry.h"
#include "../../pluginsdk/amdplugin.h"
#include "../AuthCpp/CTokenStore.h"
#include "../AmindPDF.h"			

#include <shlobj.h>
#include <knownfolders.h>

#include <stdarg.h>
#include <string>
#include <vector>












namespace amdplugin
{

namespace
{

struct LoadedPlugin
{
	HMODULE          hMod;
	IAmdPlugin*      pPlugin;
	CString          name;
	std::vector<int> handles;	
	
	
	std::vector<iAmdEdt_DocumentEvent*> docEvents;
	std::vector<iAmdEdt_PageEvent*>     pageEvents;
	std::vector<iAmdEdt_PPOEvent*>      ppoEvents;
	std::vector<iAmdEdt_AnnotHandler*>  annotHandlers;
	std::vector<iAmdEdt_FormatEvent*>   formatEvents;
	std::vector<iAmdEdt_AppEvent*>      appEvents;
};

std::vector<LoadedPlugin> g_loaded;



int g_nInitIndex = -1;


CString ExeDir()
{
	wchar_t tzPath[MAX_PATH] = { 0 };
	::GetModuleFileNameW(NULL, tzPath, MAX_PATH);
	wchar_t* pSlash = wcsrchr(tzPath, L'\\');
	if (pSlash == NULL)
		return CString();
	*(pSlash + 1) = 0;
	return CString(tzPath);
}




CString LogFilePath()
{
	
	
	wchar_t szTestLog[MAX_PATH] = { 0 };
	if (::GetEnvironmentVariableW(L"ARKOPDF_PLUGIN_TEST_LOG", szTestLog, MAX_PATH) > 0)
		return CString(szTestLog);

	const CString strToken = CTokenStore::FilePath();
	if (strToken.IsEmpty())
		return CString();
	const int nSlash = strToken.ReverseFind(_T('\\'));
	if (nSlash < 0)
		return CString();
	return strToken.Left(nSlash + 1) + _T("plugin.log");
}



void LogLine(const CString& s)
{
	const CString strPath = LogFilePath();
	if (strPath.IsEmpty())
		return;

	const int cbNeed = ::WideCharToMultiByte(CP_UTF8, 0, s, s.GetLength(), NULL, 0, NULL, NULL);
	if (cbNeed <= 0)
		return;
	CStringA utf8;
	char* pBuf = utf8.GetBuffer(cbNeed);
	::WideCharToMultiByte(CP_UTF8, 0, s, s.GetLength(), pBuf, cbNeed, NULL, NULL);
	utf8.ReleaseBuffer(cbNeed);

	const HANDLE h = ::CreateFileW(strPath, FILE_APPEND_DATA,
		FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
	if (h == INVALID_HANDLE_VALUE)
		return;

	DWORD dwWritten = 0;
	LARGE_INTEGER liSize;
	liSize.QuadPart = 0;
	if (::GetFileSizeEx(h, &liSize) && liSize.QuadPart == 0)
	{
		const unsigned char abBom[3] = { 0xEF, 0xBB, 0xBF };
		::WriteFile(h, abBom, 3, &dwWritten, NULL);
	}
	::WriteFile(h, (LPCSTR)utf8, (DWORD)utf8.GetLength(), &dwWritten, NULL);
	::WriteFile(h, "\r\n", 2, &dwWritten, NULL);
	::CloseHandle(h);
}

void LogFmt(const wchar_t* pszFmt, ...)
{
	wchar_t szBuf[1024] = { 0 };
	va_list args;
	va_start(args, pszFmt);
	_vsnwprintf_s(szBuf, _countof(szBuf), _TRUNCATE, pszFmt, args);
	va_end(args);
	LogLine(szBuf);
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


CString ToWinRelPath(const std::string& utf8)
{
	CString s = Utf8ToWide(utf8);
	s.Replace(_T('/'), _T('\\'));
	return s;
}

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



bool IsRegularFile(const CString& strPath)
{
	const DWORD dwAttr = ::GetFileAttributesW(strPath);
	if (dwAttr == INVALID_FILE_ATTRIBUTES)
		return false;
	if ((dwAttr & FILE_ATTRIBUTE_DIRECTORY) != 0)
		return false;
	if ((dwAttr & FILE_ATTRIBUTE_REPARSE_POINT) != 0)
		return false;
	return true;
}

bool Sha256File(const CString& strPath, unsigned char digest[32])
{
	CFile file;
	if (!file.Open(strPath, CFile::modeRead | CFile::shareDenyNone))
		return false;
	const ULONGLONG ullLen = file.GetLength();
	if (ullLen == 0 || ullLen > (64ull * 1024ull * 1024ull))
	{
		file.Close();
		return false;
	}
	std::vector<unsigned char> buf((size_t)ullLen);
	const UINT cbRead = file.Read(buf.data(), (UINT)ullLen);
	file.Close();
	if (cbRead != (UINT)ullLen)
		return false;
	PDSDK_SHA256(buf.data(), cbRead, digest);
	return true;
}

CString DigestHex(const unsigned char digest[32])
{
	CString out;
	for (int i = 0; i < 32; ++i)
		out.AppendFormat(_T("%02x"), (unsigned)digest[i]);
	return out;
}


bool VerifyManifestFiles(const CString& strDir, const ParsedManifest& man,
                         std::string& reason)
{
	for (size_t i = 0; i < man.files.size(); ++i)
	{
		const ManifestFile& f = man.files[i];
		const CString strPath = strDir + ToWinRelPath(f.path);
		if (!IsRegularFile(strPath))
		{
			reason = u8"包内文件缺失/不是普通文件：" + f.path;
			return false;
		}

		unsigned char digest[32] = { 0 };
		if (!Sha256File(strPath, digest))
		{
			reason = u8"读不了文件：" + f.path;
			return false;
		}
		const CString strGot  = DigestHex(digest);
		const CString strWant = Utf8ToWide(f.sha256);
		if (strGot.CompareNoCase(strWant) != 0)
		{
			reason = u8"sha256 不符：" + f.path;
			return false;
		}
	}
	return true;
}




bool VerifyNoUnlistedFiles(const CString& strDir, const ParsedManifest& man,
                           std::string& reason)
{
	std::vector<CString> listed;
	listed.reserve(man.files.size());
	for (size_t i = 0; i < man.files.size(); ++i)
		listed.push_back(ToWinRelPath(man.files[i].path));

	std::vector<CString> pending;
	pending.push_back(strDir);
	while (!pending.empty())
	{
		const CString dir = pending.back();
		pending.pop_back();

		WIN32_FIND_DATAW fd;
		HANDLE hFind = ::FindFirstFileW(dir + _T("*"), &fd);
		if (hFind == INVALID_HANDLE_VALUE)
			continue;

		do
		{
			if (wcscmp(fd.cFileName, L".") == 0 || wcscmp(fd.cFileName, L"..") == 0)
				continue;

			const CString full = dir + fd.cFileName;
			if ((fd.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) != 0)
			{
				reason = u8"包内不允许符号链接/联接：" +
				         WideToUtf8(full.Mid(strDir.GetLength()));
				::FindClose(hFind);
				return false;
			}
			if ((fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0)
			{
				pending.push_back(full + _T("\\"));
				continue;
			}

			const CString rel = full.Mid(strDir.GetLength());
			if (rel.CompareNoCase(_T("plugin.json")) == 0)
				continue;	

			bool found = false;
			for (size_t i = 0; i < listed.size(); ++i)
			{
				if (rel.CompareNoCase(listed[i]) == 0)
				{
					found = true;
					break;
				}
			}
			if (!found)
			{
				reason = u8"包内有清单未列出的文件：" + WideToUtf8(rel);
				::FindClose(hFind);
				return false;
			}
		} while (::FindNextFileW(hFind, &fd));

		::FindClose(hFind);
	}
	return true;
}




bool TryRestoreBackup(const CString& strPluginId, const CString& strPluginDir)
{
	const CString strBackupDir = ExeDir() + _T("plugin-backup\\") + strPluginId + _T("\\");
	const CString strSrcDll = strBackupDir + strPluginId + _T(".dll");
	const CString strSrcMan = strBackupDir + _T("plugin.json");
	if (!IsRegularFile(strSrcDll) || !IsRegularFile(strSrcMan))
		return false;

	if (!::CopyFileW(strSrcDll, strPluginDir + strPluginId + _T(".dll"), FALSE))
		return false;
	if (!::CopyFileW(strSrcMan, strPluginDir + _T("plugin.json"), FALSE))
		return false;
	return true;
}




bool ParseVersionDots(const CString& str, int n[4])
{
	for (int i = 0; i < 4; ++i)
		n[i] = 0;
	int i = 0;
	int nIndex = 0;
	const int len = str.GetLength();
	if (len == 0)
		return false;

	while (i < len && nIndex < 4)
	{
		while (i < len && (str[i] == _T(' ') || str[i] == _T('v') || str[i] == _T('V')))
			++i;

		int v = 0;
		bool bDigit = false;
		while (i < len && str[i] >= _T('0') && str[i] <= _T('9'))
		{
			v = v * 10 + (str[i] - _T('0'));
			bDigit = true;
			++i;
		}
		if (!bDigit)
			return false;

		n[nIndex++] = v;
		if (i < len && str[i] == _T('.'))
		{
			++i;
			continue;
		}
		break;
	}
	return nIndex > 0;
}

bool VersionAtLeast(const CString& strHave, const CString& strNeed)
{
	int have[4], need[4];
	if (!ParseVersionDots(strHave, have) || !ParseVersionDots(strNeed, need))
		return false;
	for (int i = 0; i < 4; ++i)
	{
		if (have[i] > need[i]) return true;
		if (have[i] < need[i]) return false;
	}
	return true;
}


struct AmdOsVersionInfo
{
	ULONG dwOSVersionInfoSize;
	ULONG dwMajorVersion;
	ULONG dwMinorVersion;
	ULONG dwBuildNumber;
	ULONG dwPlatformId;
	WCHAR szCSDVersion[128];
};

bool OsAtLeast(int nMajor, int nMinor)
{
	typedef LONG (WINAPI *PFN_RTLGETVERSION)(AmdOsVersionInfo*);
	AmdOsVersionInfo osv = { 0 };
	osv.dwOSVersionInfoSize = sizeof(osv);

	HMODULE hNtdll = ::GetModuleHandleW(L"ntdll.dll");
	if (hNtdll != NULL)
	{
		PFN_RTLGETVERSION fn = (PFN_RTLGETVERSION)::GetProcAddress(hNtdll, "RtlGetVersion");
		if (fn != NULL)
			fn(&osv);
	}
	if (osv.dwMajorVersion == 0)
		return false;	

	return osv.dwMajorVersion > (ULONG)nMajor ||
	       (osv.dwMajorVersion == (ULONG)nMajor && osv.dwMinorVersion >= (ULONG)nMinor);
}

bool CheckManifestRequirements(const ParsedManifest& man, std::string& reason)
{
	reason.clear();

	if (!man.minHostVersion.empty())
	{
		const CString strNeed = Utf8ToWide(man.minHostVersion);
		const CString strHave = theApp.GetAppVersion(TRUE);
		if (!VersionAtLeast(strHave, strNeed))
		{
			reason = u8"需要宿主版本 >= " + man.minHostVersion;
			return false;
		}
	}

	if (!man.minOs.empty())
	{
		int nMajor = 0, nMinor = 0;
		const CString strNeed = Utf8ToWide(man.minOs);
		if (swscanf_s((LPCWSTR)strNeed, L"%d.%d", &nMajor, &nMinor) == 2 &&
			!OsAtLeast(nMajor, nMinor))
		{
			reason = u8"需要 Windows " + man.minOs + u8" 或更高";
			return false;
		}
	}

	return true;
}


struct SelfKey
{
	std::string keyId;
	std::vector<unsigned char> publicKey;
};

bool SelfKeyResolver(const std::string& keyId, unsigned char outPublicKey[32], void* pUser)
{
	SelfKey* p = static_cast<SelfKey*>(pUser);
	if (p == NULL || keyId != p->keyId || p->publicKey.size() != 32)
		return false;
	memcpy(outPublicKey, p->publicKey.data(), 32);
	return true;
}














class CHostImpl : public IAmdPluginHost
{
public:
	virtual int GetApiVersion()
	{
		AFX_MANAGE_STATE(AfxGetAppModuleState());
		return AMD_PLUGIN_ABI_VERSION;
	}

	virtual void GetHostVersion(wchar_t* buf, int cch)
	{
		AFX_MANAGE_STATE(AfxGetAppModuleState());
		if (buf == NULL || cch <= 0)
			return;
		buf[0] = 0;
		const CString s = theApp.GetAppVersion(TRUE);	
		lstrcpynW(buf, s, cch);
	}

	virtual const wchar_t* GetBuildTag()
	{
		
		
		
		return L"intl";
	}

	virtual void* GetMainWindow()
	{
		AFX_MANAGE_STATE(AfxGetAppModuleState());	
		
		
		CWnd* pMain = ::AfxGetMainWnd();
		return (pMain != NULL) ? (void*)pMain->GetSafeHwnd() : NULL;
	}


	virtual void* GetAppInterface()
	{
		AFX_MANAGE_STATE(AfxGetAppModuleState());
		
		
		
		
		
		return (void*)(iAmdEdt_App*)&theApp;
	}

	virtual int RegisterEntry(const AmdPluginEntry* pEntry)
	{
		AFX_MANAGE_STATE(AfxGetAppModuleState());
		const int h = CAmdEdt_PluginRegistry::Get().Register(pEntry);
		if (h > 0)
		{
			if (g_nInitIndex >= 0 && g_nInitIndex < (int)g_loaded.size())
				g_loaded[g_nInitIndex].handles.push_back(h);
		}
		else
		{
			LogFmt(L"[plugin] RegisterEntry 被拒绝（surface=%d title=%s）",
				pEntry ? pEntry->surface : -1,
				(pEntry && pEntry->title) ? pEntry->title : L"<null>");
		}
		return h;
	}

	virtual void UnregisterEntry(int handle)
	{
		AFX_MANAGE_STATE(AfxGetAppModuleState());
		CAmdEdt_PluginRegistry::Get().Unregister(handle);
	}

	virtual void Log(const wchar_t* msg)
	{
		AFX_MANAGE_STATE(AfxGetAppModuleState());
		LogFmt(L"[plugin] %s", msg ? msg : L"");
	}
};

CHostImpl g_host;


bool LoadOne(const CString& strDllPath, const CString& strPluginName)
{
	LogFmt(L"[plugin] 尝试加载 %s", (LPCWSTR)strDllPath);

	
	
	
	HMODULE hMod = ::LoadLibraryExW(strDllPath, NULL,
		LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR | LOAD_LIBRARY_SEARCH_DEFAULT_DIRS);
	if (hMod == NULL)
	{
		LogFmt(L"[plugin]   LoadLibraryEx 失败 err=%lu，跳过", ::GetLastError());
		return false;
	}

	typedef int            (*FnGetApiVersion)();
	typedef const wchar_t* (*FnGetBuildSignature)();
	typedef IAmdPlugin*    (*FnCreate)(IAmdPluginHost*);

	
	FnGetApiVersion     fnApi = (FnGetApiVersion)::GetProcAddress(hMod, AMD_PLUGIN_EXPORT_GETAPIVERSION);
	FnGetBuildSignature fnSig = (FnGetBuildSignature)::GetProcAddress(hMod, AMD_PLUGIN_EXPORT_BUILDSIGNATURE);
	FnCreate            fnNew = (FnCreate)::GetProcAddress(hMod, AMD_PLUGIN_EXPORT_CREATE);
	if (fnApi == NULL || fnSig == NULL || fnNew == NULL)
	{
		LogFmt(L"[plugin]   缺导出（GetApiVersion=%d GetBuildSignature=%d Create=%d），跳过",
			(fnApi != NULL) ? 1 : 0, (fnSig != NULL) ? 1 : 0, (fnNew != NULL) ? 1 : 0);
		::FreeLibrary(hMod);
		return false;
	}

	
	const int nAbi = fnApi();
	if (nAbi != AMD_PLUGIN_ABI_VERSION)
	{
		LogFmt(L"[plugin]   ABI 不符（插件 %d / 宿主 %d），跳过", nAbi, AMD_PLUGIN_ABI_VERSION);
		::FreeLibrary(hMod);
		return false;
	}

	
	
	const wchar_t* pszPluginSig = fnSig();
	const CString  strHostSig   = AmdPlugin_MakeBuildSignature();
	
	
	if (!AmdPlugin_BuildSignaturesCompatible(pszPluginSig, strHostSig))
	{
		LogFmt(L"[plugin]   构建签名不符（插件 %s / 宿主 %s），拒绝加载",
			pszPluginSig ? pszPluginSig : L"<null>", (LPCWSTR)strHostSig);
		::FreeLibrary(hMod);
		return false;
	}

	
	IAmdPlugin* pPlugin = fnNew(&g_host);
	if (pPlugin == NULL)
	{
		LogFmt(L"[plugin]   Create 返回空，跳过");
		::FreeLibrary(hMod);
		return false;
	}

	LoadedPlugin lp;
	lp.hMod    = hMod;
	lp.pPlugin = pPlugin;
	lp.name    = strPluginName;
	g_loaded.push_back(lp);

	
	
	const int nDocEv    = theApp.GetDocumentEventCount();
	const int nPageEv   = theApp.GetPageEventCount();
	const int nPpoEv    = theApp.GetPPOEventCount();
	const int nAnnotH   = theApp.GetAnnotHandlerCount();
	const int nFormatEv = theApp.GetTextFormatEventCount();
	const int nAppEv    = theApp.GetAppEventCount();

	g_nInitIndex = (int)g_loaded.size() - 1;
	pPlugin->Init(&g_host);
	g_nInitIndex = -1;

	{
		LoadedPlugin& lpNew = g_loaded.back();
		for (int i = nDocEv; i < theApp.GetDocumentEventCount(); ++i)
			lpNew.docEvents.push_back(theApp.GetDocumentEvent(i));
		for (int i = nPageEv; i < theApp.GetPageEventCount(); ++i)
			lpNew.pageEvents.push_back(theApp.GetPageEvent(i));
		for (int i = nPpoEv; i < theApp.GetPPOEventCount(); ++i)
			lpNew.ppoEvents.push_back(theApp.GetPPOEvent(i));
		for (int i = nAnnotH; i < theApp.GetAnnotHandlerCount(); ++i)
			lpNew.annotHandlers.push_back(theApp.GetAnnotHandler(i));
		for (int i = nFormatEv; i < theApp.GetTextFormatEventCount(); ++i)
			lpNew.formatEvents.push_back(theApp.GetTextFormatEvent(i));
		for (int i = nAppEv; i < theApp.GetAppEventCount(); ++i)
			lpNew.appEvents.push_back(theApp.GetAppEvent(i));
	}

	LogFmt(L"[plugin]   加载成功：%s（注册入口 %d 个）",
		(LPCWSTR)strPluginName, (int)g_loaded.back().handles.size());
	return true;
}

} 

bool VerifyPluginPackage(const std::wstring& pluginDir,
                         ParsedManifest& out,
                         std::string& reason)
{
	out = ParsedManifest();
	reason.clear();

	std::string strSelfTest;
	if (!SelfTest(strSelfTest))
	{
		reason = u8"验签自检失败：" + strSelfTest;
		return false;
	}

	if (!LoadAndVerifyManifest(pluginDir, &ResolveTrustedKey,
	                           &VerifyPlatformCertificate, NULL, out, reason))
		return false;

	CString strDir(pluginDir.c_str());
	if (!strDir.IsEmpty() && strDir.Right(1) != _T("\\"))
		strDir += _T("\\");

	if (!VerifyManifestFiles(strDir, out, reason))
		return false;
	if (!VerifyNoUnlistedFiles(strDir, out, reason))
		return false;
	return true;
}

bool InspectLocalPluginPackage(const std::wstring& pluginDir,
                               ParsedManifest& out,
                               std::string& reason)
{
	out = ParsedManifest();
	reason.clear();

	const CString strDir(pluginDir.c_str());
	CString strDirSlash = strDir;
	if (!strDirSlash.IsEmpty() && strDirSlash.Right(1) != _T("\\"))
		strDirSlash += _T("\\");
	const CString strPath = strDirSlash + _T("plugin.json");

	CFile file;
	if (!file.Open(strPath, CFile::modeRead | CFile::shareDenyNone))
	{
		reason = u8"读不了 plugin.json";
		return false;
	}
	const ULONGLONG ullLen = file.GetLength();
	if (ullLen == 0 || ullLen > (1024ull * 1024ull))
	{
		file.Close();
		reason = u8"plugin.json 为空或过大";
		return false;
	}
	std::string text;
	text.resize((size_t)ullLen);
	file.Read(&text[0], (UINT)ullLen);
	file.Close();

	Json::Reader reader;
	Json::Value root;
	if (!reader.parse(text, root, false) || !root.isObject())
	{
		reason = u8"plugin.json 不是合法 JSON";
		return false;
	}

	const Json::Value& pub = root["publisher"];
	if (!pub.isObject())
	{
		reason = u8"publisher 缺失";
		return false;
	}
	if (pub.isMember("certificate"))
	{
		reason = u8"这是平台签名的包 —— 请通过平台安装，不走本地导入";
		return false;
	}

	bool bVerified = false;
	if (pub["key_id"].isString() && pub["public_key"].isString())
	{
		SelfKey self;
		self.keyId = pub["key_id"].asString();
		if (!Base64UrlDecode(pub["public_key"].asString(), self.publicKey) ||
			self.publicKey.size() != 32)
		{
			reason = u8"publisher.public_key 不是 32 字节 base64url";
		}
		else
		{
			reason.clear();
			bVerified = LoadAndVerifyManifest(pluginDir, &SelfKeyResolver, NULL,
			                                   &self, out, reason);
		}
	}
	else
	{
		reason = u8"publisher.key_id / public_key 缺失";
	}

#ifdef _DEBUG
	
	if (!bVerified)
	{
		LogText(CString(L"[plugin] 本地包自签校验失败（") +
		        CString(CA2W(reason.c_str(), CP_UTF8)) +
		        L"）；**Debug 跳过验签**");
		reason.clear();
		if (!ParseManifestUnverified(pluginDir, out, reason))
			return false;
	}
#else
	if (!bVerified)
		return false;
#endif

	if (bVerified)
	{
		if (!VerifyManifestFiles(strDirSlash, out, reason))
			return false;
		if (!VerifyNoUnlistedFiles(strDirSlash, out, reason))
			return false;
	}

	return true;
}

CString PluginsRoot()
{
	return ExeDir() + _T("plugins\\");
}

CString UserPluginsRoot()
{
	
	wchar_t szTestHost[8] = { 0 };
	if (::GetEnvironmentVariableW(L"ARKOPDF_PLUGIN_TEST", szTestHost, 8) > 0)
		return CString();

	PWSTR psz = NULL;
	CString base;
	if (SUCCEEDED(::SHGetKnownFolderPath(FOLDERID_LocalAppData, 0, NULL, &psz)) && psz != NULL)
	{
		base = psz;
		::CoTaskMemFree(psz);
	}
	if (base.IsEmpty())
	{
		wchar_t szBuf[MAX_PATH] = { 0 };
		::GetEnvironmentVariableW(L"LOCALAPPDATA", szBuf, MAX_PATH);
		base = szBuf;
	}
	if (base.IsEmpty())
		return CString();
	return base + _T("\\ArkoPDF\\plugins\\");
}

CString PluginDirForName(const CString& name)
{
	const CString strExe = PluginsRoot() + name + _T("\\");
	const CString strUserRoot = UserPluginsRoot();
	const CString strUser = strUserRoot.IsEmpty() ? CString() : (strUserRoot + name + _T("\\"));

	
	
	
	const bool bExeManifest =
		(::GetFileAttributesW(strExe + _T("plugin.json")) != INVALID_FILE_ATTRIBUTES);
	const bool bUserManifest = !strUser.IsEmpty() &&
		(::GetFileAttributesW(strUser + _T("plugin.json")) != INVALID_FILE_ATTRIBUTES);

	if (bExeManifest)
		return strExe;
	if (bUserManifest)
		return strUser;
	if (::GetFileAttributesW(strExe) != INVALID_FILE_ATTRIBUTES)
		return strExe;
	if (!strUser.IsEmpty() && ::GetFileAttributesW(strUser) != INVALID_FILE_ATTRIBUTES)
		return strUser;
	return strExe;
}

void LogText(const CString& s)
{
	
	LogLine(s);
}

void LoadAll()
{
	const CString strRoot = PluginsRoot();
	LogFmt(L"=== 插件加载开始 root=%s 宿主签名=%s ===",
		(LPCWSTR)strRoot, AmdPlugin_MakeBuildSignature());

	
	
	
	std::string strSelfTestReason;
	const bool bSelfTestOk = SelfTest(strSelfTestReason);
	if (bSelfTestOk)
	{
		LogFmt(L"[plugin] 验签自检通过（Ed25519 / canonical / RFC 8032）");
	}
	else
	{
		const CString strReason = Utf8ToWide(strSelfTestReason);
		LogFmt(L"[plugin] 🔴 验签自检失败：%s（所有带清单的插件都会被拒绝）", (LPCWSTR)strReason);
	}
#ifdef _DEBUG
	LogFmt(L"[plugin] ⚠️ Debug 构建：插件验签已放宽（未签名/未信任也会加载；Release 会拒绝）");
#endif

	
	
	
	
	
	
	
	
	
	bool bRequireManifest;
#ifdef _DEBUG
	bRequireManifest = false;
#else
	wchar_t szTestHost[8] = { 0 };
	bRequireManifest =
		::GetEnvironmentVariableW(L"ARKOPDF_PLUGIN_TEST", szTestHost, 8) == 0;
#endif

	
	
	std::vector<RevocationEntry> revocations;
	std::string strRevocationError;
	const int nRevocationCount = LoadRevocations(revocations, strRevocationError);
	if (nRevocationCount < 0)
	{
		const CString strError = Utf8ToWide(strRevocationError);
		LogFmt(L"[plugin] 吊销列表无效：%s（忽略，fail-open）", (LPCWSTR)strError);
	}
	else if (nRevocationCount > 0)
	{
		LogFmt(L"[plugin] 吊销列表已加载：%d 条", (int)revocations.size());
	}

	
	
	const DWORD dwAttr = ::GetFileAttributesW(strRoot);
	if (dwAttr == INVALID_FILE_ATTRIBUTES || (dwAttr & FILE_ATTRIBUTE_DIRECTORY) == 0)
	{
		LogFmt(L"[plugin] plugins\\ 目录不存在，跳过（正常：没有插件就只是没有入口）");
		return;
	}

	const CString strPattern = strRoot + _T("*");
	WIN32_FIND_DATAW fd;
	HANDLE hFind = ::FindFirstFileW(strPattern, &fd);
	if (hFind == INVALID_HANDLE_VALUE)
	{
		LogFmt(L"[plugin] 枚举 plugins\\ 失败 err=%lu", ::GetLastError());
		return;
	}

	do
	{
		if ((fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) == 0)
			continue;
		if (wcscmp(fd.cFileName, L".") == 0 || wcscmp(fd.cFileName, L"..") == 0)
			continue;

		
		
		
		
		
		if (IsPluginDisabled(fd.cFileName))
		{
			LogFmt(L"[plugin] %s 被用户停用，跳过加载", fd.cFileName);
			continue;
		}

		const CString strSub      = strRoot + fd.cFileName + _T("\\");
		const CString strManifest = strSub + _T("plugin.json");
		const bool bHasManifest =
			(::GetFileAttributesW(strManifest) != INVALID_FILE_ATTRIBUTES);

		
		if (bHasManifest)
		{
			if (!bSelfTestOk)
			{
				LogFmt(L"[plugin] %s 有清单，但验签自检失败 —— 拒绝加载", fd.cFileName);
				continue;
			}

			ParsedManifest man;
			std::string reason;

			bool bOk = LoadAndVerifyManifest(std::wstring((LPCWSTR)strSub),
			                                 &ResolveTrustedKey,
			                                 &VerifyPlatformCertificate,
			                                 NULL, man, reason);

			
			if (bOk && man.className == "B")
			{
				LogFmt(L"[plugin] %s 是 B 类任务插件，按需由任务宿主启动，跳过加载",
					fd.cFileName);
				continue;
			}
			if (bOk && man.className != "A")
			{
				LogFmt(L"[plugin] %s 未知插件形态（class=%S），跳过",
					fd.cFileName, man.className.c_str());
				continue;
			}

			if (bOk)
				bOk = VerifyManifestFiles(strSub, man, reason);
			if (bOk)
				bOk = VerifyNoUnlistedFiles(strSub, man, reason);

			if (!bOk)
			{
				
				const CString strFailReason = Utf8ToWide(reason);
				if (TryRestoreBackup(fd.cFileName, strSub))
				{
					LogFmt(L"[plugin] %s 新版本校验失败：%s；已回滚到备份版本，重试",
						fd.cFileName, (LPCWSTR)strFailReason);
					reason.clear();
					bOk = LoadAndVerifyManifest(std::wstring((LPCWSTR)strSub),
					                            &ResolveTrustedKey,
					                            &VerifyPlatformCertificate,
					                            NULL, man, reason);
					if (bOk)
						bOk = VerifyManifestFiles(strSub, man, reason);
					if (bOk)
						bOk = VerifyNoUnlistedFiles(strSub, man, reason);
				}
			}

#ifdef _DEBUG
			
			
			if (!bOk)
			{
				ParsedManifest manU;
				std::string reasonU;
				if (ParseManifestUnverified(std::wstring((LPCWSTR)strSub), manU, reasonU))
				{
					if (manU.className == "B")
					{
						LogFmt(L"[plugin] %s 是 B 类（Debug 跳过验签；B 类不进程内加载）",
							fd.cFileName);
						continue;
					}
					LogFmt(L"[plugin] %s 验签/哈希失败（%s）；**Debug 构建跳过验签**，按清单加载",
						fd.cFileName, (LPCWSTR)Utf8ToWide(reason));
					const CString strEntry = strSub + ToWinRelPath(manU.entryDll);
					if (IsRegularFile(strEntry))
						LoadOne(strEntry, fd.cFileName);
					else
						LogFmt(L"[plugin] %s Debug 入口 DLL 不存在：%s",
							fd.cFileName, (LPCWSTR)strEntry);
					continue;
				}
				LogFmt(L"[plugin] %s 清单也无法解析（%s），跳过",
					fd.cFileName, (LPCWSTR)Utf8ToWide(reasonU));
			}
#endif

			if (!bOk)
			{
				const CString strReason = Utf8ToWide(reason);
				LogFmt(L"[plugin] %s 清单/包校验失败：%s，跳过",
					fd.cFileName, (LPCWSTR)strReason);
				continue;
			}

			LogFmt(L"[plugin] %s 清单验签通过（来源=%S，files=%d）",
				fd.cFileName, TrustSourceName(LastTrustSource()), (int)man.files.size());

			std::string strReqReason;
			if (!CheckManifestRequirements(man, strReqReason))
			{
				const CString strReason = Utf8ToWide(strReqReason);
				LogFmt(L"[plugin] %s 不满足运行要求：%s，跳过",
					fd.cFileName, (LPCWSTR)strReason);
				continue;
			}

			std::string strRevokeReason;
			if (IsRevoked(revocations, man, strRevokeReason))
			{
				const CString strReason = Utf8ToWide(strRevokeReason);
				LogFmt(L"[plugin] %s 已被平台吊销：%s，跳过",
					fd.cFileName, (LPCWSTR)strReason);
				continue;
			}

			
			
			const CString strEntry = strSub + ToWinRelPath(man.entryDll);
			if (!IsRegularFile(strEntry))
			{
				LogFmt(L"[plugin] %s 入口 DLL 不存在：%s，跳过",
					fd.cFileName, (LPCWSTR)strEntry);
				continue;
			}
			LoadOne(strEntry, fd.cFileName);
			continue;
		}

		
		if (bRequireManifest)
		{
			LogFmt(L"[plugin] %s 没有 plugin.json —— 正式构建拒绝加载（先重签/重装）",
				fd.cFileName);
			continue;
		}

		LogFmt(L"[plugin] %s 没有 plugin.json —— Debug 下按旧路径加载（正式构建会拒绝）",
			fd.cFileName);

		
		
		const CString strSubPat = strSub + _T("*.dll");
		WIN32_FIND_DATAW fdDll;
		HANDLE hDll = ::FindFirstFileW(strSubPat, &fdDll);
		if (hDll == INVALID_HANDLE_VALUE)
		{
			LogFmt(L"[plugin] %s 目录下没有 .dll", fd.cFileName);
			continue;
		}
		do
		{
			LoadOne(strSub + fdDll.cFileName, fd.cFileName);
		} while (::FindNextFileW(hDll, &fdDll));
		::FindClose(hDll);

	} while (::FindNextFileW(hFind, &fd));

	::FindClose(hFind);
	LogFmt(L"=== 插件加载结束，成功 %d 个 ===", (int)g_loaded.size());
}

void UnloadAll()
{
	
	
	
	
	
	
	
	
	
	CAmdEdt_PluginRegistry::Get().UnregisterAllNavPanels();

	CAmdEdt_PluginRegistry& reg = CAmdEdt_PluginRegistry::Get();
	for (size_t i = 0; i < g_loaded.size(); ++i)
		for (size_t j = 0; j < g_loaded[i].handles.size(); ++j)
			reg.Unregister(g_loaded[i].handles[j]);

	
	
	for (size_t i = 0; i < g_loaded.size(); ++i)
	{
		LoadedPlugin& lp = g_loaded[i];
		for (size_t k = 0; k < lp.docEvents.size(); ++k)
			theApp.RemoveDocumentEvent(lp.docEvents[k]);
		for (size_t k = 0; k < lp.pageEvents.size(); ++k)
			theApp.RemovePageEvent(lp.pageEvents[k]);
		for (size_t k = 0; k < lp.ppoEvents.size(); ++k)
			theApp.RemovePPOEvent(lp.ppoEvents[k]);
		for (size_t k = 0; k < lp.annotHandlers.size(); ++k)
			theApp.RemoveAnnotHandler(lp.annotHandlers[k]);
		for (size_t k = 0; k < lp.formatEvents.size(); ++k)
			theApp.RemoveTextFormatEvent(lp.formatEvents[k]);
		for (size_t k = 0; k < lp.appEvents.size(); ++k)
			theApp.RemoveAppEvent(lp.appEvents[k]);

		const int nRemoved = (int)(lp.docEvents.size() + lp.pageEvents.size() +
			lp.ppoEvents.size() + lp.annotHandlers.size() +
			lp.formatEvents.size() + lp.appEvents.size());
		if (nRemoved > 0)
			LogFmt(L"[plugin]   卸载前摘除事件对象 %d 个（%s）", nRemoved, (LPCWSTR)lp.name);
	}

	for (size_t i = 0; i < g_loaded.size(); ++i)
	{
		if (g_loaded[i].pPlugin != NULL)
		{
			g_loaded[i].pPlugin->Exit();
			g_loaded[i].pPlugin = NULL;	
		}
	}

	
	for (size_t i = g_loaded.size(); i > 0; --i)
	{
		if (g_loaded[i - 1].hMod != NULL)
			::FreeLibrary(g_loaded[i - 1].hMod);
	}
	g_loaded.clear();
}

int LoadedCount()
{
	return (int)g_loaded.size();
}

bool IsLoaded(const CString& strName)
{
	
	
	for (size_t i = 0; i < g_loaded.size(); ++i)
	{
		if (g_loaded[i].name.CompareNoCase(strName) == 0)
			return true;
	}
	return false;
}

} 
