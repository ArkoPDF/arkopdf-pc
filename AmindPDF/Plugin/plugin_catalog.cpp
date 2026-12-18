

#include "pch.h"

#include "plugin_catalog.h"
#include "plugin_loader.h"		
#include "plugin_local_state.h"	
#include "plugin_manifest.h"	
#include "plugin_trust.h"		
#include "../AmindPDF.h"		
#include "../Updater/AmdEdt_Updater.h"	

#include <bcrypt.h>
#include <shlobj.h>
#pragma comment(lib, "bcrypt.lib")

#include <json/json.h>

#include <string>
#include <vector>

namespace amdplugin
{

namespace
{

CString Utf8ToCString(const std::string& s)
{
	if (s.empty())
		return CString();
	const int n = ::MultiByteToWideChar(CP_UTF8, 0, s.c_str(), (int)s.size(), NULL, 0);
	if (n <= 0)
		return CString();
	CString out;
	::MultiByteToWideChar(CP_UTF8, 0, s.c_str(), (int)s.size(), out.GetBuffer(n), n);
	out.ReleaseBuffer(n);
	return out;
}

std::string CStringToUtf8(const CString& s)
{
	if (s.IsEmpty())
		return std::string();
	const int n = ::WideCharToMultiByte(CP_UTF8, 0, s, s.GetLength(), NULL, 0, NULL, NULL);
	if (n <= 0)
		return std::string();
	std::string out((size_t)n, '\0');
	::WideCharToMultiByte(CP_UTF8, 0, s, s.GetLength(), &out[0], n, NULL, NULL);
	return out;
}

CString JsonStr(const Json::Value& v, const char* key)
{
	if (!v.isObject() || !v[key].isString())
		return CString();
	return Utf8ToCString(v[key].asString());
}

bool SafePluginId(const CString& id)
{
	if (id.IsEmpty() || id.GetLength() > 64)
		return false;
	for (int i = 0; i < id.GetLength(); ++i)
	{
		const TCHAR c = id[i];
		const bool ok = (c >= _T('A') && c <= _T('Z')) || (c >= _T('a') && c <= _T('z')) ||
		                (c >= _T('0') && c <= _T('9')) || c == _T('.') || c == _T('_') ||
		                c == _T('-');
		if (!ok)
			return false;
	}
	return true;
}


bool ParseIsoUtc(const CString& text, FILETIME& out)
{
	int y = 0, mo = 0, d = 0, h = 0, mi = 0, se = 0, ms = 0;
	int n = swscanf_s((LPCTSTR)text, _T("%d-%d-%dT%d:%d:%d.%dZ"),
	                  &y, &mo, &d, &h, &mi, &se, &ms);
	if (n < 6)
	{
		ms = 0;
		n = swscanf_s((LPCTSTR)text, _T("%d-%d-%dT%d:%d:%dZ"),
		              &y, &mo, &d, &h, &mi, &se);
	}
	if (n < 6)
		return false;

	SYSTEMTIME st = {};
	st.wYear = (WORD)y;
	st.wMonth = (WORD)mo;
	st.wDay = (WORD)d;
	st.wHour = (WORD)h;
	st.wMinute = (WORD)mi;
	st.wSecond = (WORD)se;
	st.wMilliseconds = (WORD)ms;
	return ::SystemTimeToFileTime(&st, &out) != FALSE;
}

ULONGLONG FileTimeValue(const FILETIME& ft)
{
	return ((ULONGLONG)ft.dwHighDateTime << 32) | ft.dwLowDateTime;
}

void Log(const CString& line)
{
	LogText(CString(L"[plugin] ") + line);
}

bool ParseEntries(const std::string& catalogJson, std::vector<CatalogEntry>& out, CString& error)
{
	Json::Reader reader;
	Json::Value root;
	if (!reader.parse(catalogJson, root, false) || !root.isObject())
	{
		error = L"目录不是合法 JSON 对象";
		return false;
	}
	if (!root["kind"].isString() || root["kind"].asString() != "plugin-catalog" ||
	    !root["version"].isInt() || root["version"].asInt() != 1)
	{
		error = L"目录 kind/version 不符";
		return false;
	}
	const Json::Value& plugins = root["plugins"];
	if (!plugins.isArray() || plugins.size() > 200)
	{
		error = L"目录 plugins 字段不合法";
		return false;
	}

	for (Json::ArrayIndex i = 0; i < plugins.size(); ++i)
	{
		const Json::Value& p = plugins[i];
		if (!p.isObject())
			continue;
		CatalogEntry e;
		e.strName = JsonStr(p, "name");
		e.strVersion = JsonStr(p, "version");
		e.strTitle = JsonStr(p, "title");
		e.strExplain = JsonStr(p, "explain");
		e.strClassName = JsonStr(p, "class");
		if (!SafePluginId(e.strName) || e.strVersion.IsEmpty())
			continue;

		const Json::Value& perms = p["permissions"];
		if (perms.isArray())
		{
			for (Json::ArrayIndex k = 0; k < perms.size(); ++k)
				if (perms[k].isString())
					e.permissions.push_back(perms[k].asString());
		}

		e.strDllSha = JsonStr(p, "sha256");
		e.strPackFile = JsonStr(p, "pack_file");
		e.strPackSha = JsonStr(p, "pack_sha256");
		e.strPackSigAlg = JsonStr(p, "pack_signature_alg");
		e.strPackSig = JsonStr(p, "pack_signature");
		e.strInstallKind = JsonStr(p, "install_kind");
		if (e.strInstallKind.IsEmpty())
			e.strInstallKind = L"installer";
		const Json::Value& pkg = p["package_files"];
		if (pkg.isArray())
		{
			for (Json::ArrayIndex k = 0; k < pkg.size(); ++k)
			{
				const Json::Value& f = pkg[k];
				if (!f.isObject())
					continue;
				CatalogPackageFile pf;
				pf.strPath = JsonStr(f, "path");
				pf.strUrl = JsonStr(f, "url");
				pf.strSha256 = JsonStr(f, "sha256");
				pf.llSize = f["size"].isInt64() ? f["size"].asInt64()
				          : (f["size"].isInt() ? f["size"].asInt() : 0);
				if (!pf.strPath.IsEmpty() && !pf.strUrl.IsEmpty() && !pf.strSha256.IsEmpty())
					e.packageFiles.push_back(pf);
			}
		}
		e.llPackSize = p["pack_size"].isInt64() ? p["pack_size"].asInt64()
		            : (p["pack_size"].isInt() ? p["pack_size"].asInt() : 0);
		if (p["pack_descriptor"].isObject())
		{
			Json::StreamWriterBuilder wb;
			wb["indentation"] = "";
			e.strPackDescriptor = Utf8ToCString(Json::writeString(wb, p["pack_descriptor"]));
		}
		out.push_back(e);
	}
	return true;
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
	const int rc = ::SHCreateDirectoryExW(NULL, dir, NULL);
	return rc == ERROR_SUCCESS || rc == ERROR_ALREADY_EXISTS || rc == ERROR_FILE_EXISTS;
}


bool SafeRelPath(const CString& rel, CString& winRel)
{
	winRel.Empty();
	if (rel.IsEmpty() || rel.GetLength() > 512)
		return false;
	if (rel[0] == _T('/') || rel[0] == _T('\\') || rel.Find(_T(':')) >= 0)
		return false;
	const CString norm = [&] { CString s = rel; s.Replace(_T('/'), _T('\\')); return s; }();
	int start = 0;
	while (start <= norm.GetLength())
	{
		int end = norm.Find(_T('\\'), start);
		if (end < 0) end = norm.GetLength();
		const CString part = norm.Mid(start, end - start);
		if (part.IsEmpty() || part == _T(".") || part == _T("..") ||
		    part.Right(1) == _T(".") || part.Right(1) == _T(" "))
			return false;
		if (!winRel.IsEmpty()) winRel += _T('\\');
		winRel += part;
		if (end >= norm.GetLength()) break;
		start = end + 1;
	}
	return !winRel.IsEmpty();
}

bool Sha256FileHex(const CString& path, CString& hex)
{
	hex.Empty();
	CFile f;
	if (!f.Open(path, CFile::modeRead | CFile::shareDenyNone))
		return false;
	const ULONGLONG len = f.GetLength();
	if (len == 0 || len > (256ull * 1024ull * 1024ull))
	{
		f.Close();
		return false;
	}
	std::vector<unsigned char> data((size_t)len);
	f.Read(data.data(), (UINT)len);
	f.Close();

	BCRYPT_ALG_HANDLE hAlg = NULL;
	BCRYPT_HASH_HANDLE hHash = NULL;
	unsigned char hash[32] = { 0 };
	bool ok = false;
	if (BCryptOpenAlgorithmProvider(&hAlg, BCRYPT_SHA256_ALGORITHM, NULL, 0) >= 0 &&
	    BCryptCreateHash(hAlg, &hHash, NULL, 0, NULL, 0, 0) >= 0)
	{
		ok = BCryptHashData(hHash, data.data(), (ULONG)data.size(), 0) >= 0 &&
		     BCryptFinishHash(hHash, hash, sizeof(hash), 0) >= 0;
	}
	if (hHash != NULL) BCryptDestroyHash(hHash);
	if (hAlg != NULL) BCryptCloseAlgorithmProvider(hAlg, 0);
	if (!ok)
		return false;
	for (int i = 0; i < 32; ++i)
	{
		wchar_t b[3] = { 0 };
		swprintf_s(b, L"%02x", hash[i]);
		hex += b;
	}
	return true;
}

bool DownloadToFile(const CString& url, const CString& dest)
{
	CHttpDownloader dl;		
	dl.m_pNotify = NULL;
	dl.StartDownload(url, dest);
	const DWORD attr = ::GetFileAttributesW(dest);
	return attr != INVALID_FILE_ATTRIBUTES && (attr & FILE_ATTRIBUTE_DIRECTORY) == 0;
}

} 

CatalogResult FetchPluginCatalog()
{
	CatalogResult result;

	CAmdEdt_LicenseMgr* pMgr = theApp.GetLicenseMgr();
	if (pMgr == NULL)
	{
		result.error = L"拿不到站点客户端";
		return result;
	}

	CStringA body;
	if (!pMgr->FetchPluginCatalogBody(body) || body.GetLength() <= 0)
	{
		result.error = L"拉取插件目录失败（网络或站点未配置）";
		return result;
	}

	Json::Reader reader;
	Json::Value root;
	const std::string text((LPCSTR)body.GetString(), (size_t)body.GetLength());
	if (!reader.parse(text, root, false) || !root.isObject())
	{
		result.error = L"目录响应不是合法 JSON";
		return result;
	}

	const CString alg = JsonStr(root, "signature_alg");
	const CString sigText = JsonStr(root, "signature");
	const CString bytesText = JsonStr(root, "catalog_bytes");
	if (bytesText.IsEmpty())
	{
		result.error = L"目录缺少 catalog_bytes";
		return result;
	}

	std::vector<unsigned char> bytes;
	if (!Base64UrlDecode(CStringToUtf8(bytesText), bytes) || bytes.empty())
	{
		result.error = L"catalog_bytes 解不开";
		return result;
	}
	const std::string catalogJson(bytes.begin(), bytes.end());

	if (alg.CompareNoCase(_T("ed25519")) == 0)
	{
		if (sigText.IsEmpty())
		{
			result.error = L"目录签名缺失";
			return result;
		}
		const Json::Value& cert = root["certificate"];
		if (!cert.isObject())
		{
			result.error = L"目录发布证书缺失";
			return result;
		}

		
		std::vector<unsigned char> sig;
		if (!Base64UrlDecode(CStringToUtf8(sigText), sig) || sig.size() != 64)
		{
			result.error = L"目录签名格式不合法";
			return result;
		}

		unsigned char releaseKey[32] = { 0 };
		std::string certReason;
		if (!VerifyPlatformCertificate(cert, releaseKey, certReason))
		{
			result.error = L"目录发布证书验不过：" +
			               Utf8ToCString(certReason);
			return result;
		}
		if (!Ed25519Verify(releaseKey, bytes.data(), bytes.size(), sig.data()))
		{
			result.error = L"目录签名验不过";
			return result;
		}
	}
	else
	{
#ifdef _DEBUG
		Log(L"插件目录未签名（**Debug 允许**；正式构建会拒绝）");
#else
		result.error = L"插件目录未签名（正式构建拒绝）";
		return result;
#endif
	}

	
	Json::Reader catalogReader;
	Json::Value catalog;
	if (!catalogReader.parse(catalogJson, catalog, false) || !catalog.isObject())
	{
		result.error = L"目录正文不是合法 JSON";
		return result;
	}
	result.issuedAt = JsonStr(catalog, "issued_at");
	result.expiresAt = JsonStr(catalog, "expires_at");
	FILETIME issuedFt = {}, expiresFt = {};
	if (!ParseIsoUtc(result.issuedAt, issuedFt) ||
	    !ParseIsoUtc(result.expiresAt, expiresFt))
	{
		result.error = L"目录时间字段不合法";
		return result;
	}

	FILETIME nowFt = {};
	::GetSystemTimeAsFileTime(&nowFt);
	const ULONGLONG now = FileTimeValue(nowFt);
	const ULONGLONG issued = FileTimeValue(issuedFt);
	const ULONGLONG expires = FileTimeValue(expiresFt);
	const ULONGLONG skew = 5ull * 60ull * 10000000ull;	

	if (expires <= issued || now > expires + skew)
	{
		result.error = L"插件目录已过期，请检查网络/系统时间";
		return result;
	}
	if (issued > now + skew)
	{
		result.error = L"插件目录时间在未来（系统时间不对？）";
		return result;
	}

	if (!ParseEntries(catalogJson, result.entries, result.error))
		return result;

	{
		CString msg;
		msg.Format(L"插件目录 OK：%d 个（到期 %s）",
		           (int)result.entries.size(), (LPCTSTR)result.expiresAt);
		Log(msg);
	}
	result.ok = true;
	return result;
}

CatalogResult FetchPrivateCatalog()
{
	CatalogResult result;
	CAmdEdt_LicenseMgr* pMgr = theApp.GetLicenseMgr();
	if (pMgr == NULL)
	{
		result.error = L"拿不到站点客户端";
		return result;
	}
	CStringA body;
	if (!pMgr->FetchPrivatePluginsBody(body) || body.GetLength() <= 0)
	{
		result.error = L"拉取私有插件失败（未登录或离线）";
		return result;
	}

	Json::Reader reader;
	Json::Value root;
	const std::string text((LPCSTR)body.GetString(), (size_t)body.GetLength());
	if (!reader.parse(text, root, false) || !root.isObject())
	{
		result.error = L"私有插件响应不是合法 JSON";
		return result;
	}
	const Json::Value& plugins = root["plugins"];
	if (!plugins.isArray() || plugins.size() > 200)
	{
		result.error = L"私有插件列表不合法";
		return result;
	}
	for (Json::ArrayIndex i = 0; i < plugins.size(); ++i)
	{
		const Json::Value& p = plugins[i];
		if (!p.isObject())
			continue;
		CatalogEntry e;
		e.strName = JsonStr(p, "name");
		e.strVersion = JsonStr(p, "version");
		e.strTitle = JsonStr(p, "title");
		e.strExplain = JsonStr(p, "explain");
		e.strClassName = JsonStr(p, "class");
		if (!SafePluginId(e.strName) || e.strVersion.IsEmpty())
			continue;
		const Json::Value& perms = p["permissions"];
		if (perms.isArray())
		{
			for (Json::ArrayIndex k = 0; k < perms.size(); ++k)
				if (perms[k].isString())
					e.permissions.push_back(perms[k].asString());
		}
		e.strDllSha = JsonStr(p, "sha256");
		e.strPackFile = JsonStr(p, "pack_file");
		e.strPackSha = JsonStr(p, "pack_sha256");
		e.strPackSigAlg = JsonStr(p, "pack_signature_alg");
		e.strPackSig = JsonStr(p, "pack_signature");
		e.strInstallKind = JsonStr(p, "install_kind");
		if (e.strInstallKind.IsEmpty())
			e.strInstallKind = L"installer";
		const Json::Value& pkg = p["package_files"];
		if (pkg.isArray())
		{
			for (Json::ArrayIndex k = 0; k < pkg.size(); ++k)
			{
				const Json::Value& f = pkg[k];
				if (!f.isObject())
					continue;
				CatalogPackageFile pf;
				pf.strPath = JsonStr(f, "path");
				pf.strUrl = JsonStr(f, "url");
				pf.strSha256 = JsonStr(f, "sha256");
				pf.llSize = f["size"].isInt64() ? f["size"].asInt64()
				          : (f["size"].isInt() ? f["size"].asInt() : 0);
				if (!pf.strPath.IsEmpty() && !pf.strUrl.IsEmpty() && !pf.strSha256.IsEmpty())
					e.packageFiles.push_back(pf);
			}
		}
		e.llPackSize = p["pack_size"].isInt64() ? p["pack_size"].asInt64()
		            : (p["pack_size"].isInt() ? p["pack_size"].asInt() : 0);
		if (p["pack_descriptor"].isObject())
		{
			Json::StreamWriterBuilder wb;
			wb["indentation"] = "";
			e.strPackDescriptor = Utf8ToCString(Json::writeString(wb, p["pack_descriptor"]));
		}
		result.entries.push_back(e);
	}
	result.ok = true;
	return result;
}

CatalogResult FetchTenantCatalog()
{
	CatalogResult result;
	CAmdEdt_LicenseMgr* pMgr = theApp.GetLicenseMgr();
	if (pMgr == NULL)
	{
		result.error = L"拿不到站点客户端";
		return result;
	}
	CStringA body;
	if (!pMgr->FetchTenantPluginsBody(body) || body.GetLength() <= 0)
	{
		result.error = L"拉取团队插件失败（未登录/未加入租户/套餐未开通）";
		return result;
	}
	Json::Reader reader;
	Json::Value root;
	const std::string text((LPCSTR)body.GetString(), (size_t)body.GetLength());
	if (!reader.parse(text, root, false) || !root.isObject())
	{
		result.error = L"团队插件响应不是合法 JSON";
		return result;
	}
	const Json::Value& plugins = root["plugins"];
	if (!plugins.isArray() || plugins.size() > 200)
	{
		result.error = L"团队插件列表不合法";
		return result;
	}
	for (Json::ArrayIndex i = 0; i < plugins.size(); ++i)
	{
		const Json::Value& p = plugins[i];
		if (!p.isObject())
			continue;
		CatalogEntry e;
		e.strName = JsonStr(p, "name");
		e.strVersion = JsonStr(p, "version");
		e.strTitle = JsonStr(p, "title");
		e.strExplain = JsonStr(p, "explain");
		e.strClassName = JsonStr(p, "class");
		if (!SafePluginId(e.strName) || e.strVersion.IsEmpty())
			continue;
		const Json::Value& perms = p["permissions"];
		if (perms.isArray())
		{
			for (Json::ArrayIndex k = 0; k < perms.size(); ++k)
				if (perms[k].isString())
					e.permissions.push_back(perms[k].asString());
		}
		e.strDllSha = JsonStr(p, "sha256");
		e.strPackFile = JsonStr(p, "pack_file");
		e.strPackSha = JsonStr(p, "pack_sha256");
		e.strPackSigAlg = JsonStr(p, "pack_signature_alg");
		e.strPackSig = JsonStr(p, "pack_signature");
		e.strInstallKind = JsonStr(p, "install_kind");
		if (e.strInstallKind.IsEmpty())
			e.strInstallKind = L"installer";
		const Json::Value& pkg = p["package_files"];
		if (pkg.isArray())
		{
			for (Json::ArrayIndex k = 0; k < pkg.size(); ++k)
			{
				const Json::Value& f = pkg[k];
				if (!f.isObject())
					continue;
				CatalogPackageFile pf;
				pf.strPath = JsonStr(f, "path");
				pf.strUrl = JsonStr(f, "url");
				pf.strSha256 = JsonStr(f, "sha256");
				pf.llSize = f["size"].isInt64() ? f["size"].asInt64()
				          : (f["size"].isInt() ? f["size"].asInt() : 0);
				if (!pf.strPath.IsEmpty() && !pf.strUrl.IsEmpty() && !pf.strSha256.IsEmpty())
					e.packageFiles.push_back(pf);
			}
		}
		e.llPackSize = p["pack_size"].isInt64() ? p["pack_size"].asInt64()
		            : (p["pack_size"].isInt() ? p["pack_size"].asInt() : 0);
		if (p["pack_descriptor"].isObject())
		{
			Json::StreamWriterBuilder wb;
			wb["indentation"] = "";
			e.strPackDescriptor = Utf8ToCString(Json::writeString(wb, p["pack_descriptor"]));
		}
		result.entries.push_back(e);
	}
	result.ok = true;
	return result;
}

bool InstallPortableTaskPackage(const CatalogEntry& entry, CString& error)
{
	error.Empty();
	if (entry.strInstallKind.CompareNoCase(_T("portable")) != 0)
	{
		error = L"不是 portable 包";
		return false;
	}
	if (entry.strName.IsEmpty() || entry.strName.GetLength() > 64 ||
	    entry.strName.FindOneOf(_T("\\/:*?\"<>|")) >= 0)
	{
		error = L"插件 id 不合法";
		return false;
	}
	CAmdEdt_LicenseMgr* pMgr = theApp.GetLicenseMgr();
	if (pMgr == NULL)
	{
		error = L"拿不到站点地址";
		return false;
	}

	CString userRoot = UserPluginsRoot();
	while (!userRoot.IsEmpty() && userRoot.Right(1) == _T("\\"))
		userRoot.Delete(userRoot.GetLength() - 1);
	if (userRoot.IsEmpty())
	{
		error = L"拿不到用户插件目录";
		return false;
	}
	const int slash = userRoot.ReverseFind(_T('\\'));
	const CString arkoRoot = (slash > 0) ? userRoot.Left(slash) : userRoot;	
	const CString stage = JoinPath(JoinPath(arkoRoot, _T("portable-stage")), entry.strName);
	const CString dest = JoinPath(userRoot, entry.strName);

	RemoveDirTree(stage);
	if (!EnsureDir(stage))
	{
		error = L"建不了安装暂存目录";
		return false;
	}

	for (size_t i = 0; i < entry.packageFiles.size(); ++i)
	{
		const CatalogPackageFile& pf = entry.packageFiles[i];
		CString rel;
		if (!SafeRelPath(pf.strPath, rel))
		{
			error = L"包内路径不合法：" + pf.strPath;
			RemoveDirTree(stage);
			return false;
		}
		if (pf.strUrl.Left(1) != _T('/'))
		{
			error = L"下载地址不合法：" + pf.strUrl;
			RemoveDirTree(stage);
			return false;
		}
		const CString dst = JoinPath(stage, rel);
		const int slash2 = dst.ReverseFind(_T('\\'));
		if (slash2 > 0 && !EnsureDir(dst.Left(slash2)))
		{
			error = L"建不了目录：" + rel;
			RemoveDirTree(stage);
			return false;
		}
		if (!DownloadToFile(pMgr->GetSiteBaseUrl() + pf.strUrl, dst))
		{
			error = L"下载失败：" + rel;
			RemoveDirTree(stage);
			return false;
		}
		const ULONGLONG size = ::GetFileAttributesW(dst) == INVALID_FILE_ATTRIBUTES
			? 0 : [&] {
				WIN32_FILE_ATTRIBUTE_DATA fad = {};
				::GetFileAttributesExW(dst, GetFileExInfoStandard, &fad);
				return ((ULONGLONG)fad.nFileSizeHigh << 32) | fad.nFileSizeLow;
			}();
		if (pf.llSize > 0 && size != (ULONGLONG)pf.llSize)
		{
			error = L"文件大小不符：" + rel;
			RemoveDirTree(stage);
			return false;
		}
		CString got;
		if (!Sha256FileHex(dst, got) || got.CompareNoCase(pf.strSha256) != 0)
		{
			error = L"文件哈希不符：" + rel;
			RemoveDirTree(stage);
			return false;
		}
	}

	ParsedManifest man;
	std::string reason;
	if (!VerifyPluginPackage(std::wstring((LPCWSTR)stage), man, reason))
	{
		error = L"包校验失败：" + Utf8ToCString(reason);
		RemoveDirTree(stage);
		return false;
	}

	RemoveDirTree(dest);
	if (!::MoveFileExW((LPCWSTR)stage, (LPCWSTR)dest, 0))
	{
		error = L"安装失败：无法移动到用户插件目录";
		RemoveDirTree(stage);
		return false;
	}
	SetPluginDisabled(entry.strName, false);
	LogText(CString(L"[plugin] 已安装 B 类 portable 插件：") + entry.strName +
	        L" v" + entry.strVersion);
	return true;
}

} 
