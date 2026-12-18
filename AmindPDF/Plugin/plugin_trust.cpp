#include "pch.h"
#include "plugin_trust.h"
#include "plugin_manifest.h"
#include "../AuthCpp/CTokenStore.h"

#include <json/json.h>
#include <shlobj.h>

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <vector>

namespace amdplugin
{

namespace
{

TrustSource g_lastSource = TrustSource::None;

struct PlatformKey
{
	const char* keyId;
	const char* publicKey;
};





const PlatformKey kPlatformRootKeys[] = {
	
	
	{ "ed25519:657f242ce9d1e959594f6a5acbf0bc96", "OW79ddARnsAKCX1QHIOBF3Ufr8cq71Bn4-G2IQme2AM" },
	{ NULL, NULL },
};

std::string WideToUtf8(const std::wstring& w)
{
	if (w.empty())
		return std::string();
	const int n = ::WideCharToMultiByte(CP_UTF8, 0, w.c_str(), (int)w.size(), NULL, 0, NULL, NULL);
	if (n <= 0)
		return std::string();
	std::string out;
	out.resize((size_t)n);
	::WideCharToMultiByte(CP_UTF8, 0, w.c_str(), (int)w.size(), &out[0], n, NULL, NULL);
	return out;
}

std::wstring AsciiToWide(const std::string& s)
{
	std::wstring out;
	out.reserve(s.size());
	for (size_t i = 0; i < s.size(); ++i)
		out.push_back((wchar_t)(unsigned char)s[i]);
	return out;
}


std::string MakeKeyId(const unsigned char raw[32])
{
	unsigned char digest[32] = { 0 };
	PDSDK_SHA256(raw, 32, digest);

	char hex[33] = { 0 };
	for (int i = 0; i < 16; ++i)
		sprintf_s(hex + i * 2, 3, "%02x", (unsigned)digest[i]);
	return std::string("ed25519:") + hex;
}

bool DecodeAndMatch(const std::string& keyId, const std::string& b64,
                    unsigned char outPublicKey[32])
{
	std::vector<unsigned char> raw;
	if (!Base64UrlDecode(b64, raw) || raw.size() != 32)
		return false;
	if (MakeKeyId(raw.data()) != keyId)
		return false;
	memcpy(outPublicKey, raw.data(), 32);
	return true;
}

bool ReadRegString(HKEY hRoot, const wchar_t* pszSubKey, const wchar_t* pszValue,
                   std::string& out)
{
	
	const REGSAM views[2] = {
		KEY_READ | KEY_WOW64_64KEY,
		KEY_READ | KEY_WOW64_32KEY,
	};
	for (int v = 0; v < 2; ++v)
	{
		HKEY hKey = NULL;
		if (::RegOpenKeyExW(hRoot, pszSubKey, 0, views[v], &hKey) != ERROR_SUCCESS)
			continue;

		DWORD dwType = 0;
		DWORD cb = 0;
		LONG r = ::RegQueryValueExW(hKey, pszValue, NULL, &dwType, NULL, &cb);
		if (r == ERROR_SUCCESS &&
			(dwType == REG_SZ || dwType == REG_EXPAND_SZ) &&
			cb >= sizeof(wchar_t) && cb <= 4096)
		{
			std::vector<wchar_t> buf(cb / sizeof(wchar_t) + 1, 0);
			r = ::RegQueryValueExW(hKey, pszValue, NULL, &dwType, (LPBYTE)buf.data(), &cb);
			::RegCloseKey(hKey);
			if (r != ERROR_SUCCESS)
				return false;
			out = WideToUtf8(buf.data());
			return !out.empty();
		}
		::RegCloseKey(hKey);
	}
	return false;
}

CString TrustFilePath()
{
	
	
	const CString strToken = CTokenStore::FilePath();
	if (strToken.IsEmpty())
		return CString();
	const int nSlash = strToken.ReverseFind(_T('\\'));
	if (nSlash <= 0)
		return CString();
	return strToken.Left(nSlash) + _T("\\trusted-publishers.json");
}

bool ReadUserTrustFile(const std::string& keyId, unsigned char outPublicKey[32])
{
	const CString strPath = TrustFilePath();
	if (strPath.IsEmpty())
		return false;

	CFile file;
	if (!file.Open(strPath, CFile::modeRead | CFile::shareDenyNone))
		return false;
	const ULONGLONG ullLen = file.GetLength();
	if (ullLen == 0 || ullLen > (1024ull * 1024ull))
	{
		file.Close();
		return false;
	}
	std::string text;
	text.resize((size_t)ullLen);
	file.Read(&text[0], (UINT)ullLen);
	file.Close();

	Json::CharReaderBuilder builder;
	std::unique_ptr<Json::CharReader> reader(builder.newCharReader());
	Json::Value root;
	std::string errs;
	if (!reader->parse(text.data(), text.data() + text.size(), &root, &errs))
		return false;

	const Json::Value& pubs = root["publishers"];
	if (!pubs.isArray())
		return false;
	for (Json::ArrayIndex i = 0; i < pubs.size(); ++i)
	{
		const Json::Value& p = pubs[i];
		if (!p.isObject())
			continue;
		if (!p["key_id"].isString() || p["key_id"].asString() != keyId)
			continue;
		if (!p["public_key"].isString())
			continue;
		return DecodeAndMatch(keyId, p["public_key"].asString(), outPublicKey);
	}
	return false;
}

} 

bool ResolveTrustedKey(const std::string& keyId,
                       unsigned char outPublicKey[32],
                       void* pUser)
{
	(void)pUser;
	g_lastSource = TrustSource::None;
	if (keyId.empty() || outPublicKey == NULL)
		return false;

	
	const std::wstring wKeyId = AsciiToWide(keyId);
	std::string b64;
	if (ReadRegString(HKEY_LOCAL_MACHINE,
	                  L"SOFTWARE\\ArkoPDF\\TrustedPublishers",
	                  wKeyId.c_str(), b64) &&
		DecodeAndMatch(keyId, b64, outPublicKey))
	{
		g_lastSource = TrustSource::Machine;
		return true;
	}

	
	if (ReadUserTrustFile(keyId, outPublicKey))
	{
		g_lastSource = TrustSource::User;
		return true;
	}

	return false;
}

bool VerifyPlatformCertificate(const Json::Value& cert,
                               unsigned char outReleaseKey[32],
                               std::string& reason)
{
	g_lastSource = TrustSource::None;
	reason.clear();
	if (outReleaseKey == NULL)
		return false;

	
	
#ifdef _DEBUG
	const char* pszEnv = getenv("AMD_PLUGIN_ROOT_KEY");
	if (pszEnv != NULL && *pszEnv != 0)
	{
		std::vector<unsigned char> root;
		if (Base64UrlDecode(pszEnv, root) && root.size() == 32)
		{
			std::string r;
			if (VerifyReleaseCertificate(cert, root.data(), r, outReleaseKey))
			{
				g_lastSource = TrustSource::Platform;
				return true;
			}
		}
	}
#endif

	for (const PlatformKey* p = kPlatformRootKeys; p->keyId != NULL; ++p)
	{
		std::vector<unsigned char> root;
		if (!Base64UrlDecode(p->publicKey, root) || root.size() != 32)
			continue;
		std::string r;
		if (VerifyReleaseCertificate(cert, root.data(), r, outReleaseKey))
		{
			g_lastSource = TrustSource::Platform;
			return true;
		}
	}

	reason = u8"没有可用的平台根公钥，或证书与所有根公钥都不匹配";
	return false;
}

bool VerifyWithPlatformRoots(const unsigned char* pData, size_t cbData,
                             const unsigned char sig[64], std::string& reason)
{
	g_lastSource = TrustSource::None;
	reason.clear();
	if (pData == NULL || sig == NULL)
		return false;

#ifdef _DEBUG
	const char* pszEnv = getenv("AMD_PLUGIN_ROOT_KEY");
	if (pszEnv != NULL && *pszEnv != 0)
	{
		std::vector<unsigned char> root;
		if (Base64UrlDecode(pszEnv, root) && root.size() == 32 &&
			Ed25519Verify(root.data(), pData, cbData, sig))
		{
			g_lastSource = TrustSource::Platform;
			return true;
		}
	}
#endif

	for (const PlatformKey* p = kPlatformRootKeys; p->keyId != NULL; ++p)
	{
		std::vector<unsigned char> root;
		if (!Base64UrlDecode(p->publicKey, root) || root.size() != 32)
			continue;
		if (Ed25519Verify(root.data(), pData, cbData, sig))
		{
			g_lastSource = TrustSource::Platform;
			return true;
		}
	}

	reason = u8"没有可用的平台根公钥，或签名与所有根公钥都不匹配";
	return false;
}

bool AddTrustedPublisher(const std::string& keyId,
                         const std::string& publicKey,
                         const std::string& name,
                         std::string& error)
{
	error.clear();
	if (keyId.empty() || publicKey.empty())
	{
		error = u8"key_id/public_key 为空";
		return false;
	}
	std::vector<unsigned char> raw;
	if (!Base64UrlDecode(publicKey, raw) || raw.size() != 32)
	{
		error = u8"公钥不是 32 字节 base64url";
		return false;
	}
	if (MakeKeyId(raw.data()) != keyId)
	{
		error = u8"key_id 与公钥不一致";
		return false;
	}

	const CString strPath = TrustFilePath();
	if (strPath.IsEmpty())
	{
		error = u8"拿不到信任库路径";
		return false;
	}
	const int nSlash = strPath.ReverseFind(_T('\\'));
	if (nSlash > 0)
		::SHCreateDirectoryExW(NULL, strPath.Left(nSlash), NULL);

	Json::Value root(Json::objectValue);
	CFile file;
	if (file.Open(strPath, CFile::modeRead | CFile::shareDenyNone))
	{
		const ULONGLONG ullLen = file.GetLength();
		if (ullLen > 0 && ullLen <= (1024ull * 1024ull))
		{
			std::string text;
			text.resize((size_t)ullLen);
			file.Read(&text[0], (UINT)ullLen);
			Json::Reader reader;
			Json::Value parsed;
			if (reader.parse(text, parsed, false) && parsed.isObject())
				root = parsed;
		}
		file.Close();
	}

	Json::Value& pubs = root["publishers"];
	if (!pubs.isArray())
		pubs = Json::Value(Json::arrayValue);

	bool found = false;
	for (Json::ArrayIndex i = 0; i < pubs.size(); ++i)
	{
		if (!pubs[i].isObject() || !pubs[i]["key_id"].isString())
			continue;
		if (pubs[i]["key_id"].asString() != keyId)
			continue;
		pubs[i]["public_key"] = publicKey;
		if (!name.empty())
			pubs[i]["name"] = name;
		found = true;
		break;
	}
	if (!found)
	{
		Json::Value entry(Json::objectValue);
		entry["key_id"] = keyId;
		entry["public_key"] = publicKey;
		if (!name.empty())
			entry["name"] = name;
		pubs.append(entry);
	}

	Json::StreamWriterBuilder wb;
	wb["indentation"] = "  ";
	const std::string out = Json::writeString(wb, root);

	const CString strTmp = strPath + _T(".tmp");
	CFile w;
	if (!w.Open(strTmp, CFile::modeCreate | CFile::modeWrite | CFile::shareExclusive))
	{
		error = u8"写不了信任库";
		return false;
	}
	w.Write(out.data(), (UINT)out.size());
	w.Close();
	if (!::MoveFileExW(strTmp, strPath, MOVEFILE_REPLACE_EXISTING))
	{
		error = u8"替换信任库失败";
		return false;
	}
	return true;
}

TrustSource LastTrustSource()
{
	return g_lastSource;
}

const char* TrustSourceName(TrustSource source)
{
	switch (source)
	{
	case TrustSource::Platform: return "platform";
	case TrustSource::Machine:  return "machine";
	case TrustSource::User:     return "user";
	default:                    return "none";
	}
}

} 
