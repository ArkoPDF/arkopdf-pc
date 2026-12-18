#include "pch.h"
#include "plugin_revocation.h"
#include "plugin_trust.h"
#include "../AuthCpp/CTokenStore.h"

#include <json/json.h>

#include <memory>
#include <string.h>
#include <vector>

namespace amdplugin
{

namespace
{

const size_t kMaxRevocationBytes = 1024 * 1024;


CString RevocationCachePath()
{
	const CString strToken = CTokenStore::FilePath();
	if (strToken.IsEmpty())
		return CString();
	const int nSlash = strToken.ReverseFind(_T('\\'));
	if (nSlash <= 0)
		return CString();
	return strToken.Left(nSlash) + _T("\\plugin-revocations.json");
}

} 

bool SaveRevocationListCache(const char* pData, size_t cbData)
{
	const CString strPath = RevocationCachePath();
	if (strPath.IsEmpty() || pData == NULL || cbData == 0 || cbData > kMaxRevocationBytes)
		return false;

	const CString strTmp = strPath + _T(".tmp");
	CFile file;
	if (!file.Open(strTmp, CFile::modeCreate | CFile::modeWrite | CFile::shareExclusive))
		return false;
	file.Write(pData, (UINT)cbData);
	file.Close();

	return ::MoveFileExW(strTmp, strPath, MOVEFILE_REPLACE_EXISTING) != FALSE;
}

int LoadRevocations(std::vector<RevocationEntry>& out, std::string& error)
{
	out.clear();
	error.clear();

	const CString strPath = RevocationCachePath();
	if (strPath.IsEmpty())
		return 0;
	if (::GetFileAttributesW(strPath) == INVALID_FILE_ATTRIBUTES)
		return 0;

	CFile file;
	if (!file.Open(strPath, CFile::modeRead | CFile::shareDenyNone))
	{
		error = u8"读不了 plugin-revocations.json";
		return -1;
	}
	const ULONGLONG ullLen = file.GetLength();
	if (ullLen == 0 || ullLen > kMaxRevocationBytes)
	{
		file.Close();
		error = u8"plugin-revocations.json 为空或过大";
		return -1;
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
	{
		error = u8"不是合法 JSON：" + errs;
		return -1;
	}
	if (!root.isObject())
	{
		error = u8"顶层不是对象";
		return -1;
	}

	if (!root["signature_alg"].isString() || root["signature_alg"].asString() != "ed25519")
	{
		error = u8"signature_alg 不是 ed25519";
		return -1;
	}
	const Json::Value& sigVal = root["signature"];
	if (!sigVal.isString())
	{
		error = u8"signature 缺失";
		return -1;
	}

	std::string canonical;
	if (!CanonicalManifestJson(root, canonical))
	{
		error = u8"吊销列表里有不支持的字段类型";
		return -1;
	}
	std::vector<unsigned char> signature;
	if (!Base64UrlDecode(sigVal.asString(), signature) || signature.size() != 64)
	{
		error = u8"signature 不是 64 字节 base64url";
		return -1;
	}

	std::string verifyReason;
	if (!VerifyWithPlatformRoots((const unsigned char*)canonical.data(),
	                             canonical.size(), signature.data(), verifyReason))
	{
		error = u8"签名验不过：" + verifyReason;
		return -1;
	}

	const Json::Value& revoked = root["revoked"];
	if (!revoked.isArray())
	{
		error = u8"revoked 不是数组";
		return -1;
	}
	for (Json::ArrayIndex i = 0; i < revoked.size(); ++i)
	{
		const Json::Value& e = revoked[i];
		if (!e.isObject() || !e["id"].isString() || e["id"].asString().empty())
		{
			error = u8"revoked 条目缺少 id";
			return -1;
		}

		RevocationEntry re;
		re.id = e["id"].asString();
		if (e["version"].isString())
			re.version = e["version"].asString();
		if (e["sha256"].isString())
		{
			re.sha256 = e["sha256"].asString();
			if (re.sha256.size() != 64 ||
				re.sha256.find_first_not_of("0123456789abcdef") != std::string::npos)
			{
				error = u8"revoked.sha256 不合法";
				return -1;
			}
		}
		if (e["reason"].isString())
			re.reason = e["reason"].asString();
		out.push_back(re);
	}
	return 1;
}

bool IsRevoked(const std::vector<RevocationEntry>& entries,
               const ParsedManifest& man,
               std::string& reason)
{
	reason.clear();
	for (size_t i = 0; i < entries.size(); ++i)
	{
		const RevocationEntry& e = entries[i];
		if (_stricmp(e.id.c_str(), man.id.c_str()) != 0)
			continue;
		if (!e.version.empty() && e.version != man.version)
			continue;
		if (!e.sha256.empty())
		{
			std::string entrySha;
			const std::string& entryPath =
				(man.className == "B") ? man.entryExe : man.entryDll;
			for (size_t j = 0; j < man.files.size(); ++j)
			{
				if (man.files[j].path == entryPath)
				{
					entrySha = man.files[j].sha256;
					break;
				}
			}
			if (entrySha != e.sha256)
				continue;
		}

		reason = e.reason.empty() ? u8"平台吊销" : e.reason;
		return true;
	}
	return false;
}

} 
