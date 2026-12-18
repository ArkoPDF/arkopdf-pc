









#include "pch.h"

#include "plugin_installer.h"
#include "plugin_local_state.h"	
#include "plugin_loader.h"				
#include "plugin_manifest.h"			
#include "plugin_trust.h"				
#include "plugin_revocation.h"			
#include "../../pluginsdk/amdplugin.h"	
#include "../AuthCpp/CTokenStore.h"		
#include "../AmindPDF.h"				
#include "../Updater/AmdEdt_Updater.h"	

#include <json/json.h>

#include <map>
#include <time.h>		
#include <vector>

namespace amdplugin
{

namespace
{





const wchar_t* kStateFileName = L"plugins.state.json";
const wchar_t* kPackDirName   = L"plugin-packs";



const unsigned __int64 kMinRecheckMs = 5ull * 60ull * 1000ull;


const __int64 kRetryBackoffSec[] = { 3600, 6 * 3600, 24 * 3600 };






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









CString LocalStateDir()
{
	const CString strToken = CTokenStore::FilePath();
	if (strToken.IsEmpty())
		return CString();
	const int nSlash = strToken.ReverseFind(_T('\\'));
	if (nSlash < 0)
		return CString();
	return strToken.Left(nSlash + 1);
}

CString StateFilePath()
{
	return LocalStateDir() + kStateFileName;
}

CString PackDir()
{
	return LocalStateDir() + kPackDirName + _T("\\");
}


CString StagingRootLegacy()
{
	return LocalStateDir() + _T("plugin-staging\\");
}



void EnsureDir(const CString& strDir)
{
	if (strDir.IsEmpty())
		return;
	const DWORD dwAttr = ::GetFileAttributesW(strDir);
	if (dwAttr != INVALID_FILE_ATTRIBUTES && (dwAttr & FILE_ATTRIBUTE_DIRECTORY) != 0)
		return;
	for (int i = 3; i < strDir.GetLength(); ++i)	
	{
		if (strDir[i] == _T('\\'))
			::CreateDirectoryW(strDir.Left(i), NULL);
	}
	::CreateDirectoryW(strDir, NULL);
}

CString InstalledDllPath(const CString& strName)
{
	return PluginsRoot() + strName + _T("\\") + strName + _T(".dll");
}







BOOL Sha256File(const CString& strPath, CString& strHexOut)
{
	strHexOut.Empty();
	CFile file;
	if (!file.Open(strPath, CFile::modeRead | CFile::shareDenyNone))
		return FALSE;
	const ULONGLONG ullLen = file.GetLength();
	if (ullLen == 0 || ullLen > (64ull * 1024ull * 1024ull))
	{
		file.Close();
		return FALSE;					
	}
	std::vector<unsigned char> buf((size_t)ullLen);
	file.Read(buf.data(), (UINT)ullLen);
	file.Close();

	unsigned char digest[32] = { 0 };
	PDSDK_SHA256(buf.data(), (unsigned int)buf.size(), digest);
	for (int i = 0; i < 32; ++i)
	{
		CString strByte;
		strByte.Format(_T("%02x"), digest[i]);
		strHexOut += strByte;
	}
	return TRUE;
}

CString Sha256FileOrEmpty(const CString& strPath)
{
	CString strHex;
	if (Sha256File(strPath, strHex))
		return strHex;
	return CString();
}





CString JsonStr(const Json::Value& v, const char* pszKey)
{
	if (!v.isObject())
		return CString();
	const Json::Value& f = v[pszKey];
	if (!f.isString())
		return CString();
	return CString(CA2W(f.asCString(), CP_UTF8));
}

int JsonInt(const Json::Value& v, const char* pszKey, int nDefault)
{
	if (!v.isObject())
		return nDefault;
	const Json::Value& f = v[pszKey];
	return f.isInt() ? f.asInt() : nDefault;
}

__int64 JsonInt64(const Json::Value& v, const char* pszKey, __int64 llDefault)
{
	if (!v.isObject())
		return llDefault;
	const Json::Value& f = v[pszKey];
	if (f.isInt64() || f.isUInt64() || f.isInt())
		return (__int64)f.asInt64();
	return llDefault;
}

bool JsonBool(const Json::Value& v, const char* pszKey, bool bDefault)
{
	if (!v.isObject())
		return bDefault;
	const Json::Value& f = v[pszKey];
	return f.isBool() ? f.asBool() : bDefault;
}

CStringA ToUtf8(const CString& str)
{
	return CStringA(CT2A(str, CP_UTF8));
}




bool ParseJson(const CString& strText, Json::Value& rootOut)
{
	Json::Reader reader;
	const std::string utf8((LPCSTR)ToUtf8(strText));
	return reader.parse(utf8, rootOut, false) && rootOut.isObject();
}












bool VerifyPackSignature(const PluginCandidate& c, const CString& strPackPath, CString& strError)
{
	strError.Empty();
#ifdef _DEBUG
	const bool bRequireSignature = false;
#else
	const bool bRequireSignature = true;
#endif

	if (c.strPackSigAlg.IsEmpty() || c.strPackSigAlg.CompareNoCase(_T("none")) == 0)
	{
		if (bRequireSignature)
		{
			strError = L"安装包没有发布者签名（正式构建拒绝执行）";
			return false;
		}
		LogText(L"[plugin] 安装包未签名（Debug 允许执行；正式构建会拒绝）");
		return true;
	}
	if (c.strPackSigAlg.CompareNoCase(_T("ed25519")) != 0 ||
		c.strPackSig.IsEmpty() || c.strPackDescriptor.IsEmpty())
	{
		strError = L"安装包签名字段不完整";
		return false;
	}

	
	const CString strActual = Sha256FileOrEmpty(strPackPath);
	if (strActual.IsEmpty())
	{
		strError = L"读不了安装包";
		return false;
	}

	Json::Value desc;
	if (!ParseJson(c.strPackDescriptor, desc))
	{
		strError = L"安装包描述符不是合法 JSON";
		return false;
	}
	const CString strDescName = JsonStr(desc, "name");
	const CString strDescVer  = JsonStr(desc, "version");
	const CString strDescSha  = JsonStr(desc, "pack_sha256");
	if (strDescName.CompareNoCase(c.strName) != 0 ||
		strDescVer != c.strVersion ||
		strDescSha.CompareNoCase(strActual) != 0 ||
		strDescSha.CompareNoCase(c.strPackSha) != 0)
	{
		strError = L"安装包描述符与目录/实际字节不一致";
		return false;
	}

	
	const Json::Value& pub = desc["publisher"];
	const Json::Value& cert = pub["certificate"];
	if (!cert.isObject())
	{
		strError = L"安装包描述符没有发布证书";
		return false;
	}
	const CString strCertKeyId = JsonStr(cert, "key_id");
	if (strCertKeyId.IsEmpty() || strCertKeyId != JsonStr(pub, "key_id"))
	{
		strError = L"安装包描述符的 key_id 与证书不一致";
		return false;
	}

	unsigned char releaseKey[32] = { 0 };
	std::string strCertReason;
	if (!VerifyPlatformCertificate(cert, releaseKey, strCertReason))
	{
		strError = CString(L"安装包发布证书验不过：") +
		           CString(CA2W(strCertReason.c_str(), CP_UTF8));
		return false;
	}

	
	std::string canonical;
	if (!CanonicalManifestJson(desc, canonical))
	{
		strError = L"安装包描述符里有不支持的字段类型";
		return false;
	}
	const CStringA aSig(CT2A(c.strPackSig, CP_UTF8));
	std::vector<unsigned char> signature;
	if (!Base64UrlDecode(std::string(aSig.GetString(), (size_t)aSig.GetLength()), signature) ||
		signature.size() != 64)
	{
		strError = L"安装包签名不是 64 字节 base64url";
		return false;
	}
	if (!Ed25519Verify(releaseKey, (const unsigned char*)canonical.data(),
	                   canonical.size(), signature.data()))
	{
		strError = L"安装包签名不匹配";
		return false;
	}

	LogText(CString(L"[plugin] 安装包签名校验通过：") + c.strName);
	return true;
}













struct PendingInstall
{
	bool    bLaunched;		
	CString strDllSha;		
	CString strPackPath;	
	CString strPackSha;
	CString strVersion;
	
	
	CString strTitle;
};

struct PluginState
{
	
	
	CString strDeclinedSha;
	int     nFailCount;
	
	__int64 llRetryAfter;
	
	
	
	
	CString strInstalledVersion;
	CString strInstalledTitle;
	PendingInstall pending;
};

typedef std::map<CString, PluginState> StateMap;

StateMap g_state;
bool     g_bStateLoaded = false;








struct StateCs
{
	CRITICAL_SECTION cs;
	StateCs() { ::InitializeCriticalSection(&cs); }
};

StateCs& Cs()
{
	
	static StateCs s;
	return s;
}

class StateLock
{
public:
	StateLock()  { ::EnterCriticalSection(&Cs().cs); }
	~StateLock() { ::LeaveCriticalSection(&Cs().cs); }
};
















void LoadStateIfNeeded(bool bForce = false)
{
	if (bForce)
	{
		g_state.clear();
		g_bStateLoaded = false;
	}
	if (g_bStateLoaded)
		return;
	g_bStateLoaded = true;			

	const CString strPath = StateFilePath();
	if (strPath.IsEmpty())
		return;

	CFile file;
	if (!file.Open(strPath, CFile::modeRead | CFile::shareDenyNone))
		return;						
	const ULONGLONG ullLen = file.GetLength();
	if (ullLen == 0 || ullLen > (4ull * 1024ull * 1024ull))
	{
		file.Close();
		return;
	}
	std::vector<char> buf((size_t)ullLen + 1, 0);
	file.Read(buf.data(), (UINT)ullLen);
	file.Close();

	Json::Value root;
	{
		Json::Reader reader;
		if (!reader.parse(std::string(buf.data(), (size_t)ullLen), root, false) || !root.isObject())
		{
			
			
			
			LogText(L"[plugin] 安装状态文件解析失败，按空状态处理（可能会重新提示一次）");
			return;
		}
	}

	const Json::Value& arr = root["plugins"];
	if (!arr.isObject())
		return;
	const Json::Value::Members names = arr.getMemberNames();
	for (size_t i = 0; i < names.size(); ++i)
	{
		const Json::Value& v = arr[names[i]];
		PluginState s;
		s.strDeclinedSha = JsonStr(v, "declined_sha");
		s.nFailCount     = JsonInt(v, "fail_count", 0);
		s.llRetryAfter   = JsonInt64(v, "retry_after", 0);
		
		s.strInstalledVersion = JsonStr(v, "installed_version");
		s.strInstalledTitle   = JsonStr(v, "installed_title");

		const Json::Value& p = v["pending"];
		if (p.isObject())
		{
			s.pending.bLaunched   = JsonBool(p, "launched", false);
			s.pending.strDllSha   = JsonStr(p, "dll_sha");
			s.pending.strPackPath = JsonStr(p, "pack_path");
			s.pending.strPackSha  = JsonStr(p, "pack_sha");
			s.pending.strVersion  = JsonStr(p, "version");
			s.pending.strTitle    = JsonStr(p, "title");
		}
		g_state[CString(CA2W(names[i].c_str(), CP_UTF8))] = s;
	}
}

void SaveState()
{
	const CString strPath = StateFilePath();
	if (strPath.IsEmpty())
		return;

	Json::Value root(Json::objectValue);
	root["version"] = 1;
	Json::Value arr(Json::objectValue);
	for (StateMap::const_iterator it = g_state.begin(); it != g_state.end(); ++it)
	{
		Json::Value v(Json::objectValue);
		if (!it->second.strDeclinedSha.IsEmpty())
			v["declined_sha"] = (LPCSTR)ToUtf8(it->second.strDeclinedSha);
		if (it->second.nFailCount != 0)
			v["fail_count"] = it->second.nFailCount;
		if (it->second.llRetryAfter != 0)
			v["retry_after"] = (Json::Int64)it->second.llRetryAfter;
		if (!it->second.strInstalledVersion.IsEmpty())
			v["installed_version"] = (LPCSTR)ToUtf8(it->second.strInstalledVersion);
		if (!it->second.strInstalledTitle.IsEmpty())
			v["installed_title"] = (LPCSTR)ToUtf8(it->second.strInstalledTitle);

		const PendingInstall& p = it->second.pending;
		if (!p.strDllSha.IsEmpty() || !p.strPackPath.IsEmpty())
		{
			Json::Value pv(Json::objectValue);
			pv["launched"]  = p.bLaunched;
			pv["dll_sha"]   = (LPCSTR)ToUtf8(p.strDllSha);
			pv["pack_path"] = (LPCSTR)ToUtf8(p.strPackPath);
			pv["pack_sha"]  = (LPCSTR)ToUtf8(p.strPackSha);
			pv["version"]   = (LPCSTR)ToUtf8(p.strVersion);
			
			
			pv["title"]     = (LPCSTR)ToUtf8(p.strTitle);
			v["pending"] = pv;
		}
		arr[(LPCSTR)ToUtf8(it->first)] = v;
	}
	root["plugins"] = arr;

	
	Json::FastWriter writer;
	const std::string out = writer.write(root);

	EnsureDir(LocalStateDir());
	const CString strTmp = strPath + _T(".tmp");
	{
		CFile f;
		if (!f.Open(strTmp, CFile::modeCreate | CFile::modeWrite | CFile::shareExclusive))
		{
			LogText(L"[plugin] 安装状态写不进去（打不开临时文件）");
			return;
		}
		if (!out.empty())
			f.Write(out.data(), (UINT)out.size());
		f.Close();
	}
	
	if (!::MoveFileExW(strTmp, strPath, MOVEFILE_REPLACE_EXISTING))
	{
		CString strErr;
		strErr.Format(L"[plugin] 安装状态落盘失败 err=%lu", ::GetLastError());
		LogText(strErr);
		::DeleteFileW(strTmp);
	}
}

PluginState& StateFor(const CString& strName)
{
	LoadStateIfNeeded();
	return g_state[strName];
}












bool IsSafePluginId(const CString& str)
{
	if (str.IsEmpty() || str.GetLength() > 64)
		return false;
	if (!((str[0] >= _T('A') && str[0] <= _T('Z')) || (str[0] >= _T('a') && str[0] <= _T('z'))))
		return false;
	for (int i = 0; i < str.GetLength(); ++i)
	{
		const TCHAR c = str[i];
		const bool bOk = (c >= _T('A') && c <= _T('Z')) || (c >= _T('a') && c <= _T('z')) ||
		                 (c >= _T('0') && c <= _T('9')) || c == _T('_') || c == _T('-');
		if (!bOk)
			return false;
	}
	return true;
}















std::vector<PluginCandidate> PickCandidates(const CString& strBody)
{
	StateLock lock;			
	std::vector<PluginCandidate> out;

	Json::Value root;
	if (!ParseJson(strBody, root))
	{
		LogText(L"[plugin] 我的插件：清单不是合法 JSON，跳过");
		return out;
	}
	const Json::Value& arr = root["plugins"];
	if (!arr.isArray())
	{
		LogText(L"[plugin] 我的插件：清单里没有 plugins 数组，跳过");
		return out;
	}

	const CString strHostSig = AmdPlugin_MakeBuildSignature();
	const __int64 llNow = (__int64)::_time64(NULL);

	int nTotal = 0, nSkipInstalled = 0, nSkipUnfit = 0, nSkipDecided = 0;

	for (Json::ArrayIndex i = 0; i < arr.size(); ++i)
	{
		const Json::Value& v = arr[i];
		++nTotal;

		PluginCandidate c;
		c.strName     = JsonStr(v, "name");
		c.strTitle    = JsonStr(v, "title");
		c.strExplain  = JsonStr(v, "explain");
		c.strVersion  = JsonStr(v, "version");
		c.strPackFile = JsonStr(v, "pack_file");
		c.strPackSha  = JsonStr(v, "pack_sha256");
		c.strPackSigAlg = JsonStr(v, "pack_signature_alg");
		c.strPackSig    = JsonStr(v, "pack_signature");
		c.strDllSha   = JsonStr(v, "sha256");
		c.llPackSize  = JsonInt64(v, "pack_size", 0);

		
		
		const Json::Value& desc = v["pack_descriptor"];
		if (desc.isObject())
		{
			Json::StreamWriterBuilder wb;
			wb["indentation"] = "";
			const std::string strDesc = Json::writeString(wb, desc);
			c.strPackDescriptor = CString(CA2W(strDesc.c_str(), CP_UTF8));
		}

		
		if (c.strName.IsEmpty() || c.strDllSha.IsEmpty() ||
		    c.strPackFile.IsEmpty() || c.strPackSha.IsEmpty())
		{
			LogText(L"[plugin] 我的插件：有条目缺字段（或还没打包），跳过它");
			continue;
		}
		if (!IsSafePluginId(c.strName))
		{
			LogText(CString(L"[plugin] 我的插件：id 不合法，跳过：") + c.strName);
			continue;
		}
		const CString strPluginSig = JsonStr(v, "build_signature");
		
		if (JsonInt(v, "abi", 0) != AMD_PLUGIN_ABI_VERSION ||
		    !AmdPlugin_BuildSignaturesCompatible(strPluginSig, strHostSig))
		{
			
			
			CString strDbg;
			strDbg.Format(L"[plugin] 我的插件：%s 与本宿主不匹配（abi=%d 签名=%s / 宿主 %d %s），跳过",
			              (LPCWSTR)c.strName, JsonInt(v, "abi", 0), (LPCWSTR)JsonStr(v, "build_signature"),
			              (int)AMD_PLUGIN_ABI_VERSION, (LPCWSTR)strHostSig);
			++nSkipUnfit;
			LogText(strDbg);
			continue;
		}

		
		if (Sha256FileOrEmpty(InstalledDllPath(c.strName)).CompareNoCase(c.strDllSha) == 0)
		{
			++nSkipInstalled;
			continue;
		}

		const PluginState& st = StateFor(c.strName);
		if (st.strDeclinedSha.CompareNoCase(c.strDllSha) == 0)
		{
			++nSkipDecided;
			continue;
		}
		if (st.llRetryAfter > llNow)
		{
			++nSkipDecided;
			continue;
		}

		if (c.strTitle.IsEmpty())
			c.strTitle = c.strName;		

		out.push_back(c);
	}

	CString strSum;
	strSum.Format(L"[plugin] 我的插件：共 %d 条，待装 %d（已装 %d / 不匹配 %d / 问过了 %d）",
	              nTotal, (int)out.size(), nSkipInstalled, nSkipUnfit, nSkipDecided);
	LogText(strSum);
	return out;
}




















BOOL DownloadToFile(const CString& strUrl, const CString& strDest)
{
	CHttpDownloader dl;			
	dl.m_pNotify = NULL;
	dl.StartDownload(strUrl, strDest);
	const DWORD dwAttr = ::GetFileAttributesW(strDest);
	return (dwAttr != INVALID_FILE_ATTRIBUTES && (dwAttr & FILE_ATTRIBUTE_DIRECTORY) == 0);
}





unsigned __int64 g_ullLastCheckMs = 0;
bool             g_bChecking      = false;

struct CheckDone
{
	std::vector<PluginCandidate> items;
};

UINT AFX_CDECL CheckThreadProc(LPVOID pParam)
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());	
	const HWND hwndNotify = (HWND)pParam;

	
	
	
	CAmdEdt_LicenseMgr* pMgr = theApp.GetLicenseMgr();
	if (pMgr == NULL)
	{
		LogText(L"[plugin] 我的插件：拿不到 LicenseMgr，跳过");
		g_bChecking = false;
		return 0;
	}

	
	
	CStringA aRevocations;
	if (pMgr->FetchRevocationsBody(aRevocations) && aRevocations.GetLength() > 0)
	{
		if (SaveRevocationListCache(aRevocations.GetString(), (size_t)aRevocations.GetLength()))
			LogText(L"[plugin] 吊销列表已更新（下次启动生效）");
	}

	CStringA aBody;
	if (!pMgr->FetchMyPluginsBody(aBody) || aBody.GetLength() <= 0)
	{
		
		
		LogText(L"[plugin] 我的插件：拉不到（未登录或离线），跳过");
		g_bChecking = false;
		return 0;
	}

	
	
	
	
	
	
	
	
	
	const CString strBody(CA2W(aBody.GetString(), CP_UTF8));
	std::vector<PluginCandidate> items = PickCandidates(strBody);

	g_bChecking = false;

	if (items.empty())
		return 0;		

	
	CheckDone* pDone = new CheckDone();
	pDone->items.swap(items);
	if (!::PostMessage(hwndNotify, WM_PLUGIN_CHECK_READY, 0, (LPARAM)pDone))
	{
		delete pDone;
		LogText(L"[plugin] 我的插件：结果投递失败（窗口没了？）");
	}
	return 0;
}

}	





bool VerifyPackFileForTool(const CString& strRequestPath, CString& strError)
{
	strError.Empty();

	CFile file;
	if (!file.Open(strRequestPath, CFile::modeRead | CFile::shareDenyNone))
	{
		strError = L"读不了请求文件";
		return false;
	}
	const ULONGLONG ullLen = file.GetLength();
	if (ullLen == 0 || ullLen > (1024ull * 1024ull))
	{
		file.Close();
		strError = L"请求文件为空或过大";
		return false;
	}
	std::string text;
	text.resize((size_t)ullLen);
	file.Read(&text[0], (UINT)ullLen);
	file.Close();

	Json::Value root;
	if (!ParseJson(CString(CA2W(text.c_str(), CP_UTF8)), root))
	{
		strError = L"请求不是合法 JSON";
		return false;
	}

	PluginCandidate c;
	c.strName       = JsonStr(root, "name");
	c.strVersion    = JsonStr(root, "version");
	c.strPackSigAlg = JsonStr(root, "alg");
	c.strPackSig    = JsonStr(root, "signature");
	c.strPackSha    = JsonStr(root, "pack_sha256");

	const Json::Value& desc = root["descriptor"];
	if (!desc.isObject())
	{
		strError = L"请求缺少 descriptor";
		return false;
	}
	Json::StreamWriterBuilder wb;
	wb["indentation"] = "";
	c.strPackDescriptor = CString(CA2W(Json::writeString(wb, desc).c_str(), CP_UTF8));
	if (c.strPackSha.IsEmpty())
		c.strPackSha = JsonStr(desc, "pack_sha256");

	const CString strPack = JsonStr(root, "pack");
	if (strPack.IsEmpty())
	{
		strError = L"请求缺少 pack";
		return false;
	}

	return VerifyPackSignature(c, strPack, strError);
}

void CheckMyPluginsAsync(HWND hwndNotify, bool bForce)
{
	if (hwndNotify == NULL)
		return;

	const unsigned __int64 ullNow = ::GetTickCount64();
	if (!bForce && g_ullLastCheckMs != 0 && (ullNow - g_ullLastCheckMs) < kMinRecheckMs)
		return;								
	if (g_bChecking)
		return;								
	g_bChecking = true;
	g_ullLastCheckMs = ullNow;

	if (::AfxBeginThread(&CheckThreadProc, (LPVOID)hwndNotify) == NULL)
	{
		g_bChecking = false;
		LogText(L"[plugin] 我的插件：起线程失败");
	}
}

void MarkDeclined(const std::vector<PluginCandidate>& items)
{
	StateLock lock;
	for (size_t i = 0; i < items.size(); ++i)
	{
		PluginState& st = StateFor(items[i].strName);
		st.strDeclinedSha = items[i].strDllSha;
	}
	SaveState();
	LogText(L"[plugin] 用户选择了「以后再说」，同一版本不再自动提示");
}

BOOL StageInstall(const PluginCandidate& c, CString& strErrOut)
{
	StateLock lock;
	strErrOut.Empty();

	if (!IsSafePluginId(c.strName))
	{
		strErrOut = L"插件名不合法，拒绝安装。";
		return FALSE;
	}
	if (PackDir().IsEmpty())
	{
		strErrOut = L"拿不到本机状态目录，装不了。";
		return FALSE;
	}

	EnsureDir(PackDir());
	const CString strDest = PackDir() + c.strName + _T(".exe");
	::DeleteFileW(strDest);

	CString strUrl;
	{
		CAmdEdt_LicenseMgr* pMgr = theApp.GetLicenseMgr();
		if (pMgr == NULL)
		{
			strErrOut = L"拿不到站点地址，装不了。";
			return FALSE;
		}
		
		
		strUrl = pMgr->GetSiteBaseUrl() + c.strPackFile;
	}

	LogText(CString(L"[plugin] 开始下载安装包：") + c.strName);
	if (!DownloadToFile(strUrl, strDest))
	{
		strErrOut = L"安装包没下下来（网络问题？稍后再试）。";
		return FALSE;
	}

	
	
	
	const CString strGot = Sha256FileOrEmpty(strDest);
	if (strGot.IsEmpty() || strGot.CompareNoCase(c.strPackSha) != 0)
	{
		LogText(CString(L"[plugin] 安装包 sha256 不符，**丢弃**（不执行）：") + c.strName);
		::DeleteFileW(strDest);
		strErrOut = L"安装包校验没通过，已丢弃（为了安全，不会执行它）。";
		return FALSE;
	}

	
	
	CString strSigError;
	if (!VerifyPackSignature(c, strDest, strSigError))
	{
		LogText(CString(L"[plugin] 安装包签名校验失败，丢弃（不执行）：") +
		        c.strName + L" / " + strSigError);
		::DeleteFileW(strDest);
		strErrOut = CString(L"安装包签名校验没通过，已丢弃：") + strSigError;
		return FALSE;
	}

	
	PluginState& st = StateFor(c.strName);
	st.pending.bLaunched   = false;		
	st.pending.strDllSha   = c.strDllSha;
	st.pending.strPackPath = strDest;
	st.pending.strPackSha  = c.strPackSha;
	st.pending.strVersion  = c.strVersion;
	st.pending.strTitle    = c.strTitle;	
	SaveState();

	LogText(CString(L"[plugin] 安装包已就绪（校验通过），等客户端关闭后由重启器安装：") + c.strName);
	return TRUE;
}

void CleanupLegacyStaging()
{
	
	
	
	
	
	
	
	if (LocalStateDir().IsEmpty())
		return;
	const CString strDir = StagingRootLegacy();
	
	
	const DWORD dwAttr = ::GetFileAttributesW(strDir);
	if (dwAttr == INVALID_FILE_ATTRIBUTES || (dwAttr & FILE_ATTRIBUTE_DIRECTORY) == 0)
		return;

	if (RemoveDirTree(strDir))
		LogText(L"[plugin] 已清理旧版遗留的插件暂存目录（plugin-staging）");
	else
		LogText(L"[plugin] 旧版插件暂存目录清理失败（不影响使用）");
}

std::vector<InstalledPluginInfo> ListInstalledPlugins()
{
	StateLock lock;
	LoadStateIfNeeded();

	std::vector<InstalledPluginInfo> out;
	const std::vector<CString> names = ListInstalledPluginIds();
	for (size_t i = 0; i < names.size(); ++i)
	{
		InstalledPluginInfo info;
		info.name    = names[i];
		info.enabled = !IsPluginDisabled(names[i]);
		info.dir     = PluginDirForName(names[i]);
		info.className = _T("A");

		const CString strUserRoot = UserPluginsRoot();
		info.userLocal = !strUserRoot.IsEmpty() &&
			info.dir.Left(strUserRoot.GetLength()).CompareNoCase(strUserRoot) == 0;

		
		StateMap::const_iterator it = g_state.find(names[i]);
		if (it != g_state.end())
		{
			info.title   = it->second.strInstalledTitle;
			info.version = it->second.strInstalledVersion;
		}

		
		const CString strManPath = info.dir + _T("plugin.json");
		CFile file;
		if (file.Open(strManPath, CFile::modeRead | CFile::shareDenyNone))
		{
			const ULONGLONG ullLen = file.GetLength();
			if (ullLen > 0 && ullLen <= (1024ull * 1024ull))
			{
				CStringA aMan;
				file.Read(aMan.GetBuffer((int)ullLen), (UINT)ullLen);
				aMan.ReleaseBuffer((int)ullLen);

				Json::Value root;
				if (ParseJson(CString(CA2W(aMan.GetString(), CP_UTF8)), root))
				{
					const CString strClass = JsonStr(root, "class");
					if (!strClass.IsEmpty())
						info.className = strClass;
					const CString strTitle = JsonStr(root, "name");
					const CString strVer   = JsonStr(root, "version");
					if (!strTitle.IsEmpty())
						info.title = strTitle;
					if (!strVer.IsEmpty())
						info.version = strVer;
				}
			}
			file.Close();
		}

		if (info.title.IsEmpty())
			info.title = info.name;		

		out.push_back(info);
	}
	return out;
}

void MarkPluginRemoved(const CString& strName)
{
	StateLock lock;

	










	const CString strSha = Sha256FileOrEmpty(InstalledDllPath(strName));
	if (!strSha.IsEmpty())
		StateFor(strName).strDeclinedSha = strSha;

	
	PluginState& st = StateFor(strName);
	st.strInstalledVersion.Empty();
	st.strInstalledTitle.Empty();

	SaveState();
	LogText(CString(L"[plugin] ") + strName +
	        (strSha.IsEmpty() ? L" 已记下（没算到 sha，下次可能还会提示一次）"
	                          : L" 已记下：这个版本不再提示安装"));
}

void AbortPendingInstall(const std::vector<PluginCandidate>& items)
{
	StateLock lock;
	for (size_t i = 0; i < items.size(); ++i)
	{
		PluginState& st = StateFor(items[i].strName);
		
		
		if (!st.pending.strPackPath.IsEmpty())
			::DeleteFileW(st.pending.strPackPath);
		st.pending = PendingInstall();
	}
	SaveState();
	LogText(L"[plugin] 用户选了「稍后」：本次不装（pending 已清、安装包已删），下次登录会重新问");
}











void RetireSameTitlePlugins(const CString& strKeepName, const CString& strTitle)
{
	if (strTitle.IsEmpty())
		return;
	const std::vector<InstalledPluginInfo> items = ListInstalledPlugins();
	for (size_t i = 0; i < items.size(); ++i)
	{
		const InstalledPluginInfo& it = items[i];
		if (it.name.CompareNoCase(strKeepName) == 0)
			continue;
		if (it.userLocal)
			continue;
		if (it.title.CompareNoCase(strTitle) != 0)
			continue;
		
		
		MarkPluginRemoved(it.name);
		SetPluginDisabled(it.name, true);
		AddPendingRemoval(it.name);
		LogText(CString(L"[plugin] 新版本已装：旧的同名插件自动停用并标记删除：") + it.name);
	}
}












void RetireDuplicateTitles()
{
	const std::vector<InstalledPluginInfo> items = ListInstalledPlugins();
	std::vector<ULONGLONG> mtimes(items.size(), 0);
	for (size_t i = 0; i < items.size(); ++i)
	{
		WIN32_FILE_ATTRIBUTE_DATA fad;
		if (::GetFileAttributesExW(items[i].dir, GetFileExInfoStandard, &fad))
			mtimes[i] = ((ULONGLONG)fad.ftLastWriteTime.dwHighDateTime << 32)
			          | (ULONGLONG)fad.ftLastWriteTime.dwLowDateTime;
	}

	for (size_t i = 0; i < items.size(); ++i)
	{
		if (items[i].userLocal || items[i].title.IsEmpty())
			continue;

		
		size_t nKeep = i;
		for (size_t j = 0; j < items.size(); ++j)
		{
			if (j == i || items[j].userLocal || items[j].title.IsEmpty())
				continue;
			if (items[j].title.CompareNoCase(items[i].title) != 0)
				continue;
			if (mtimes[j] > mtimes[nKeep] ||
			    (mtimes[j] == mtimes[nKeep] && items[j].name.Compare(items[nKeep].name) > 0))
				nKeep = j;
		}

		if (nKeep != i)
		{
			MarkPluginRemoved(items[i].name);
			SetPluginDisabled(items[i].name, true);
			AddPendingRemoval(items[i].name);
			LogText(CString(L"[plugin] 同名插件只保留最新：停用并待删 ") + items[i].name
			        + L"（保留 " + items[nKeep].name + L"）");
		}
	}
}

void SettlePendingInstall()
{
	StateLock lock;
	LoadStateIfNeeded();

	bool bChanged = false;
	for (StateMap::iterator it = g_state.begin(); it != g_state.end(); ++it)
	{
		PendingInstall& p = it->second.pending;
		if (p.strDllSha.IsEmpty() && p.strPackPath.IsEmpty())
			continue;

		const CString strName = it->first;

		
		const CString strNow = Sha256FileOrEmpty(InstalledDllPath(strName));
		bool bOk = (!strNow.IsEmpty() && !p.strDllSha.IsEmpty() &&
		            strNow.CompareNoCase(p.strDllSha) == 0);
		bool bTaskPlugin = false;

		
		if (!bOk)
		{
			ParsedManifest man;
			std::string reason;
			const CString strDir = PluginDirForName(strName);
			if (!strDir.IsEmpty() &&
			    ParseManifestUnverified(std::wstring((LPCWSTR)strDir), man, reason) &&
			    man.className == "B" && !man.entryExe.empty())
			{
				CString strEntry = CString(CA2W(man.entryExe.c_str(), CP_UTF8));
				strEntry.Replace(_T('/'), _T('\\'));
				const CString strFull = strDir + strEntry;
				const DWORD dwAttr = ::GetFileAttributesW(strFull);
				const bool bFileOk = dwAttr != INVALID_FILE_ATTRIBUTES &&
				                     (dwAttr & FILE_ATTRIBUTE_DIRECTORY) == 0;
				const CString strInstalledVer =
					CString(CA2W(man.version.c_str(), CP_UTF8));
				bOk = bFileOk && !p.strVersion.IsEmpty() &&
				      strInstalledVer == p.strVersion;
				bTaskPlugin = bOk;
			}
		}

		if (bOk)
		{
			CString strMsg;
			if (bTaskPlugin)
				strMsg.Format(L"[plugin] ✓ 安装成功：%s v%s（B 类入口已就位，版本一致）",
				              (LPCWSTR)strName, (LPCWSTR)p.strVersion);
			else
				strMsg.Format(L"[plugin] ✓ 安装成功：%s v%s（DLL sha256 已与清单一致）",
				              (LPCWSTR)strName, (LPCWSTR)p.strVersion);
			LogText(strMsg);
			it->second.nFailCount = 0;
			it->second.llRetryAfter = 0;
			
			
			it->second.strInstalledVersion = p.strVersion;
			it->second.strInstalledTitle   = p.strTitle;

			
			RetireSameTitlePlugins(strName, p.strTitle);
		}
		else if (!p.bLaunched)
		{
			
			
			
			LogText(CString(L"[plugin] 上次准备的安装没有执行（客户端在关闭时被取消）：") + strName);
		}
		else
		{
			++it->second.nFailCount;
			const int nIdx = (it->second.nFailCount <= 3) ? (it->second.nFailCount - 1) : 2;
			it->second.llRetryAfter = (__int64)::_time64(NULL) + kRetryBackoffSec[nIdx];

			CString strMsg;
			strMsg.Format(L"[plugin] ✗ 安装没成功：%s（第 %d 次）。"
			              L"常见原因：UAC 被拒绝、或安装包没能装进程序目录。稍后不再频繁提示。",
			              (LPCWSTR)strName, it->second.nFailCount);
			LogText(strMsg);
		}

		
		
		if (!p.strPackPath.IsEmpty())
			::DeleteFileW(p.strPackPath);

		p = PendingInstall();
		bChanged = true;
	}

	if (bChanged)
		SaveState();

	
	RetireDuplicateTitles();
}

BOOL SpawnRelauncherIfPending()
{
	StateLock lock;
	LoadStateIfNeeded(true);	

	
	std::vector<CString> packs;
	for (StateMap::iterator it = g_state.begin(); it != g_state.end(); ++it)
	{
		const PendingInstall& p = it->second.pending;
		if (p.strPackPath.IsEmpty())
			continue;
		if (::GetFileAttributesW(p.strPackPath) == INVALID_FILE_ATTRIBUTES)
			continue;					
		packs.push_back(p.strPackPath);
	}
	if (packs.empty())
		return FALSE;

	
	wchar_t tzSelf[MAX_PATH] = { 0 };
	::GetModuleFileNameW(NULL, tzSelf, MAX_PATH);

	











	CString strInner = L"ping -n 3 127.0.0.1 >nul";
	for (size_t i = 0; i < packs.size(); ++i)
	{
		strInner += L" & start \"\" /wait \"";
		strInner += packs[i];
		
			
			strInner += L"\" /SILENT /SUPPRESSMSGBOXES /NORESTART";
	}
	strInner += L" & start \"\" \"";
	strInner += tzSelf;
	strInner += L"\"";

	
	
	CString strCmdLine;
	strCmdLine.Format(L"cmd.exe /d /s /c \"%s\"", (LPCWSTR)strInner);

	STARTUPINFOW si = { 0 };
	si.cb = sizeof(si);
	PROCESS_INFORMATION pi = { 0 };
	std::vector<wchar_t> cmdBuf(strCmdLine.GetLength() + 1);
	wcscpy_s(cmdBuf.data(), cmdBuf.size(), (LPCWSTR)strCmdLine);

	if (!::CreateProcessW(NULL, cmdBuf.data(), NULL, NULL, FALSE,
	                      CREATE_NO_WINDOW, NULL, NULL, &si, &pi))
	{
		CString strErr;
		strErr.Format(L"[plugin] 起重启器失败 err=%lu（安装不会发生）", ::GetLastError());
		LogText(strErr);
		return FALSE;
	}
	::CloseHandle(pi.hThread);
	::CloseHandle(pi.hProcess);

	
	
	for (StateMap::iterator it = g_state.begin(); it != g_state.end(); ++it)
	{
		if (it->second.pending.strPackPath.IsEmpty())
			continue;

		
		
		
		LogText(IsLoaded(it->first)
			? CString(L"[plugin] 待装的是本会话**已加载**的插件（更新，必须重启）：") + it->first
			: CString(L"[plugin] 待装的是个**新**插件（重启后由加载器扫到）：") + it->first);

		it->second.pending.bLaunched = true;
	}
	SaveState();

	LogText(L"[plugin] 重启器已启动：等安装器跑完会把客户端拉回来");
	return TRUE;
}

}	
