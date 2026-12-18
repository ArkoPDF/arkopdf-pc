


#include "plugin_manifest.h"


#include "../PDSDK/include/ipdf_base.h"


extern "C"
{
#include "third_party/tweetnacl/tweetnacl.h"
}

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <ctime>
#include <fstream>
#include <iterator>
#include <memory>

namespace amdplugin
{

namespace
{

const size_t kMaxManifestBytes = 1024 * 1024;



int HexNibble(char c)
{
	if (c >= '0' && c <= '9') return c - '0';
	if (c >= 'a' && c <= 'f') return c - 'a' + 10;
	if (c >= 'A' && c <= 'F') return c - 'A' + 10;
	return -1;
}

bool HexDecode(const char* psz, unsigned char* pOut, size_t cbOut)
{
	if (psz == NULL || strlen(psz) != cbOut * 2)
		return false;
	for (size_t i = 0; i < cbOut; ++i)
	{
		const int hi = HexNibble(psz[i * 2]);
		const int lo = HexNibble(psz[i * 2 + 1]);
		if (hi < 0 || lo < 0)
			return false;
		pOut[i] = (unsigned char)((hi << 4) | lo);
	}
	return true;
}

int B64UrlVal(unsigned char c)
{
	if (c >= 'A' && c <= 'Z') return c - 'A';
	if (c >= 'a' && c <= 'z') return c - 'a' + 26;
	if (c >= '0' && c <= '9') return c - '0' + 52;
	if (c == '-') return 62;
	if (c == '_') return 63;
	return -1;
}


std::string KeyIdFromRaw(const unsigned char raw[32])
{
	unsigned char digest[32] = { 0 };
	PDSDK_SHA256(raw, 32, digest);
	char hex[33] = { 0 };
	for (int i = 0; i < 16; ++i)
		sprintf_s(hex + i * 2, 3, "%02x", (unsigned)digest[i]);
	return std::string("ed25519:") + hex;
}



std::string CurrentUtcIso()
{
	using namespace std::chrono;
	const auto now = system_clock::now();
	const auto ms = duration_cast<milliseconds>(now.time_since_epoch()) % 1000;
	const std::time_t t = system_clock::to_time_t(now);
	std::tm tm = {};
	gmtime_s(&tm, &t);

	char buf[64] = { 0 };
	sprintf_s(buf, "%04d-%02d-%02dT%02d:%02d:%02d.%03dZ",
		tm.tm_year + 1900, tm.tm_mon + 1, tm.tm_mday,
		tm.tm_hour, tm.tm_min, tm.tm_sec, (int)ms.count());
	return buf;
}

const char* kB64Url = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-_";










void AppendJsonString(const std::string& s, std::string& out)
{
	out += '"';
	for (size_t i = 0; i < s.size(); ++i)
	{
		const unsigned char c = (unsigned char)s[i];
		switch (c)
		{
		case '"':  out += "\\\""; break;
		case '\\': out += "\\\\"; break;
		case '\b': out += "\\b"; break;
		case '\f': out += "\\f"; break;
		case '\n': out += "\\n"; break;
		case '\r': out += "\\r"; break;
		case '\t': out += "\\t"; break;
		default:
			if (c < 0x20)
			{
				char buf[8];
				sprintf_s(buf, "\\u%04x", (unsigned)c);
				out += buf;
			}
			else
			{
				out += (char)c;
			}
			break;
		}
	}
	out += '"';
}

bool AppendJsonNumber(const Json::Value& v, std::string& out)
{
	if (v.isInt64())
	{
		out += std::to_string(v.asInt64());
		return true;
	}
	if (v.isUInt64())
	{
		out += std::to_string(v.asUInt64());
		return true;
	}
	if (v.isInt())
	{
		out += std::to_string(v.asInt());
		return true;
	}
	if (v.isUInt())
	{
		out += std::to_string(v.asUInt());
		return true;
	}
	if (v.isDouble())
	{
		const double d = v.asDouble();
		if (!std::isfinite(d))
			return false;
		
		if (std::floor(d) == d && d >= -9.0e18 && d <= 9.0e18)
		{
			out += std::to_string((long long)d);
			return true;
		}
		
		return false;
	}
	return false;
}

bool WriteCanonical(const Json::Value& v, std::string& out)
{
	if (v.isNull())
	{
		out += "null";
		return true;
	}
	if (v.isBool())
	{
		out += v.asBool() ? "true" : "false";
		return true;
	}
	if (v.isNumeric())
		return AppendJsonNumber(v, out);
	if (v.isString())
	{
		AppendJsonString(v.asString(), out);
		return true;
	}
	if (v.isArray())
	{
		out += '[';
		for (Json::ArrayIndex i = 0; i < v.size(); ++i)
		{
			if (i > 0) out += ',';
			if (!WriteCanonical(v[i], out))
				return false;
		}
		out += ']';
		return true;
	}
	if (v.isObject())
	{
		std::vector<std::string> names = v.getMemberNames();
		std::sort(names.begin(), names.end());
		out += '{';
		for (size_t i = 0; i < names.size(); ++i)
		{
			if (i > 0) out += ',';
			AppendJsonString(names[i], out);
			out += ':';
			if (!WriteCanonical(v[names[i]], out))
				return false;
		}
		out += '}';
		return true;
	}
	return false;
}

bool IsSafeRelPath(const std::string& p)
{
	if (p.empty())
		return false;
	if (p.find('\\') != std::string::npos || p.find('\0') != std::string::npos)
		return false;
	if (p[0] == '/')
		return false;
	if (p.size() >= 2 && p[1] == ':' &&
		((p[0] >= 'A' && p[0] <= 'Z') || (p[0] >= 'a' && p[0] <= 'z')))
		return false;

	size_t start = 0;
	while (start <= p.size())
	{
		const size_t end = p.find('/', start);
		const std::string part = p.substr(start, end == std::string::npos ? std::string::npos : end - start);
		if (part.empty() || part == "." || part == "..")
			return false;
		if (end == std::string::npos)
			break;
		start = end + 1;
	}
	return true;
}

bool ReadWholeFile(const std::wstring& path, std::string& out)
{
	std::ifstream in(path.c_str(), std::ios::binary);
	if (!in)
		return false;
	out.assign(std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>());
	return in.good() || in.eof();
}

std::wstring BaseName(const std::wstring& path)
{
	
	
	std::wstring trimmed = path;
	while (!trimmed.empty() &&
	       (trimmed[trimmed.size() - 1] == L'\\' || trimmed[trimmed.size() - 1] == L'/'))
	{
		trimmed.erase(trimmed.size() - 1);
	}
	const size_t pos = trimmed.find_last_of(L"\\/");
	return (pos == std::wstring::npos) ? trimmed : trimmed.substr(pos + 1);
}

bool NarrowAscii(const std::wstring& wide, std::string& out)
{
	out.clear();
	for (size_t i = 0; i < wide.size(); ++i)
	{
		if (wide[i] < 0x20 || wide[i] > 0x7e)
			return false;
		out += (char)wide[i];
	}
	return true;
}

} 



bool CanonicalManifestJson(const Json::Value& root, std::string& out)
{
	out.clear();
	if (!root.isObject())
		return false;

	Json::Value copy = root;
	copy.removeMember("signature_alg");
	copy.removeMember("signature");
	return WriteCanonical(copy, out);
}

bool Base64UrlDecode(const std::string& in, std::vector<unsigned char>& out)
{
	out.clear();
	int acc = 0;
	int bits = 0;
	for (size_t i = 0; i < in.size(); ++i)
	{
		const unsigned char c = (unsigned char)in[i];
		if (c == '=' || c == ' ' || c == '\r' || c == '\n' || c == '\t')
			continue;
		const int v = B64UrlVal(c);
		if (v < 0)
			return false;
		acc = (acc << 6) | v;
		bits += 6;
		if (bits >= 8)
		{
			bits -= 8;
			out.push_back((unsigned char)((acc >> bits) & 0xFF));
		}
	}
	return !out.empty();
}

std::string Base64UrlEncode(const unsigned char* pData, size_t cb)
{
	std::string out;
	if (pData == NULL)
		return out;
	out.reserve((cb * 4 + 2) / 3);
	for (size_t i = 0; i < cb; i += 3)
	{
		unsigned v = (unsigned)pData[i] << 16;
		if (i + 1 < cb) v |= (unsigned)pData[i + 1] << 8;
		if (i + 2 < cb) v |= (unsigned)pData[i + 2];
		out += kB64Url[(v >> 18) & 63];
		out += kB64Url[(v >> 12) & 63];
		if (i + 1 < cb) out += kB64Url[(v >> 6) & 63];
		if (i + 2 < cb) out += kB64Url[v & 63];
	}
	return out;
}

bool Ed25519Verify(const unsigned char publicKey[32],
                   const unsigned char* pMsg, size_t cbMsg,
                   const unsigned char sig[64])
{
	if (publicKey == NULL || sig == NULL)
		return false;
	if (cbMsg > 0 && pMsg == NULL)
		return false;

	
	std::vector<unsigned char> sm(64 + cbMsg);
	memcpy(sm.data(), sig, 64);
	if (cbMsg > 0)
		memcpy(sm.data() + 64, pMsg, cbMsg);

	std::vector<unsigned char> msg(sm.size());
	unsigned long long mlen = 0;
	const int rc = crypto_sign_open(msg.data(), &mlen, sm.data(),
	                                (unsigned long long)sm.size(), publicKey);
	return rc == 0;
}

bool VerifyReleaseCertificate(const Json::Value& cert,
                              const unsigned char rootPublicKey[32],
                              std::string& reason,
                              unsigned char outReleaseKey[32])
{
	reason.clear();
	if (rootPublicKey == NULL || outReleaseKey == NULL)
		return false;
	if (!cert.isObject())
	{
		reason = "证书不是对象";
		return false;
	}
	if (!cert["signature_alg"].isString() || cert["signature_alg"].asString() != "ed25519")
	{
		reason = "证书 signature_alg 不是 ed25519";
		return false;
	}
	if (!cert["scope"].isString() || cert["scope"].asString() != "plugin-manifest")
	{
		reason = "证书 scope 不是 plugin-manifest";
		return false;
	}
	if (!cert["serial"].isNumeric() || cert["serial"].asDouble() <= 0)
	{
		reason = "证书 serial 不合法";
		return false;
	}
	if (!cert["not_before"].isString() || !cert["not_after"].isString())
	{
		reason = "证书时间字段缺失";
		return false;
	}

	const std::string notBefore = cert["not_before"].asString();
	const std::string notAfter  = cert["not_after"].asString();
	const std::string now       = CurrentUtcIso();
	if (now < notBefore)
	{
		reason = "证书尚未生效";
		return false;
	}
	if (now > notAfter)
	{
		reason = "证书已过期";
		return false;
	}

	if (!cert["key_id"].isString() || !cert["public_key"].isString())
	{
		reason = "证书 key_id/public_key 缺失";
		return false;
	}
	std::vector<unsigned char> releaseKey;
	if (!Base64UrlDecode(cert["public_key"].asString(), releaseKey) || releaseKey.size() != 32)
	{
		reason = "证书公钥不是 32 字节 base64url";
		return false;
	}
	if (KeyIdFromRaw(releaseKey.data()) != cert["key_id"].asString())
	{
		reason = "证书 key_id 与 public_key 不符";
		return false;
	}

	std::string canonical;
	if (!CanonicalManifestJson(cert, canonical))
	{
		reason = "证书里有不支持的字段类型";
		return false;
	}
	const Json::Value& sigVal = cert["signature"];
	std::vector<unsigned char> signature;
	if (!sigVal.isString() ||
		!Base64UrlDecode(sigVal.asString(), signature) ||
		signature.size() != 64)
	{
		reason = "证书 signature 不是 64 字节 base64url";
		return false;
	}
	if (!Ed25519Verify(rootPublicKey, (const unsigned char*)canonical.data(),
	                   canonical.size(), signature.data()))
	{
		reason = "证书签名与根公钥不匹配";
		return false;
	}

	memcpy(outReleaseKey, releaseKey.data(), 32);
	return true;
}

bool LoadAndVerifyManifest(const std::wstring& pluginDir,
                           TrustResolver resolver,
                           PlatformCertVerifier certVerifier,
                           void* pResolverUser,
                           ParsedManifest& out,
                           std::string& reason)
{
	out = ParsedManifest();
	reason.clear();

	std::string text;
	if (!ReadWholeFile(pluginDir + L"\\plugin.json", text))
	{
		reason = "plugin.json 不存在或读不出来";
		return false;
	}
	if (text.empty())
	{
		reason = "plugin.json 是空的";
		return false;
	}
	if (text.size() > kMaxManifestBytes)
	{
		reason = "plugin.json 太大";
		return false;
	}

	Json::CharReaderBuilder builder;
	std::unique_ptr<Json::CharReader> reader(builder.newCharReader());
	Json::Value root;
	std::string errs;
	if (!reader->parse(text.data(), text.data() + text.size(), &root, &errs))
	{
		reason = "plugin.json 不是合法 JSON：" + errs;
		return false;
	}
	if (!root.isObject())
	{
		reason = "plugin.json 顶层不是对象";
		return false;
	}

	const Json::Value& alg = root["signature_alg"];
	if (!alg.isString() || alg.asString() != "ed25519")
	{
		reason = "signature_alg 不是 ed25519（不认识就拒绝，不是当没签）";
		return false;
	}
	const Json::Value& sigVal = root["signature"];
	if (!sigVal.isString() || sigVal.asString().empty())
	{
		reason = "signature 为空";
		return false;
	}

	const Json::Value& pub = root["publisher"];
	if (!pub.isObject())
	{
		reason = "publisher 缺失";
		return false;
	}
	const Json::Value& keyIdVal = pub["key_id"];
	if (!keyIdVal.isString() || keyIdVal.asString().empty())
	{
		reason = "publisher.key_id 为空";
		return false;
	}
	const std::string keyId = keyIdVal.asString();

	
	
	unsigned char trustedKey[32] = { 0 };
	bool bTrusted = false;
	std::string certReason;

	const Json::Value& cert = pub["certificate"];
	if (cert.isObject())
	{
		if (certVerifier != NULL && certVerifier(cert, trustedKey, certReason))
		{
			bTrusted = true;
			if (!cert["key_id"].isString() || cert["key_id"].asString() != keyId)
			{
				reason = "publisher.key_id 与发布证书不一致";
				return false;
			}
		}
		else if (certReason.empty())
		{
			certReason = "平台证书验不过";
		}
	}

	if (!bTrusted)
	{
		if (resolver == NULL || !resolver(keyId, trustedKey, pResolverUser))
		{
			reason = "未信任的发布者（" + keyId + "）";
			if (!certReason.empty())
				reason += "；平台证书：" + certReason;
			return false;
		}
	}
	if (pub.isMember("public_key"))
	{
		const Json::Value& pkVal = pub["public_key"];
		std::vector<unsigned char> pk;
		if (!pkVal.isString() ||
			!Base64UrlDecode(pkVal.asString(), pk) ||
			pk.size() != 32 ||
			memcmp(pk.data(), trustedKey, 32) != 0)
		{
			reason = "publisher.public_key 与信任库不一致";
			return false;
		}
	}

	std::string canonical;
	if (!CanonicalManifestJson(root, canonical))
	{
		reason = "清单里有不支持的字段类型（v1 只支持整数数值）";
		return false;
	}

	std::vector<unsigned char> signature;
	if (!Base64UrlDecode(sigVal.asString(), signature) || signature.size() != 64)
	{
		reason = "signature 不是 64 字节的 base64url";
		return false;
	}
	if (!Ed25519Verify(trustedKey, (const unsigned char*)canonical.data(),
	                   canonical.size(), signature.data()))
	{
		reason = "签名不匹配";
		return false;
	}

	
	const Json::Value& idVal = root["id"];
	if (!idVal.isString() || idVal.asString().empty())
	{
		reason = "id 为空";
		return false;
	}
	out.id = idVal.asString();

	std::string dirName;
	if (!NarrowAscii(BaseName(pluginDir), dirName) || dirName != out.id)
	{
		reason = "清单 id 与目录名不一致";
		return false;
	}

	out.version = root["version"].isString() ? root["version"].asString() : "";
	out.className = root["class"].isString() ? root["class"].asString() : "";
	out.minOs = root["min_os"].isString() ? root["min_os"].asString() : "";
	out.minHostVersion = root["min_host_version"].isString() ? root["min_host_version"].asString() : "";
	out.publisherId = pub["id"].isString() ? pub["id"].asString() : "";
	out.publisherKeyId = keyId;
	if (pub["public_key"].isString())
		out.publisherPublicKey = pub["public_key"].asString();

	const Json::Value& perms = root["permissions"];
	if (perms.isArray())
	{
		for (Json::ArrayIndex i = 0; i < perms.size(); ++i)
		{
			if (perms[i].isString())
				out.permissions.push_back(perms[i].asString());
		}
	}

	const Json::Value& schema = root["settings_schema"];
	if (schema.isObject())
	{
		Json::StreamWriterBuilder swb;
		swb["indentation"] = "";
		out.settingsSchemaJson = Json::writeString(swb, schema);
	}
	else if (root.isMember("settings_schema") && !schema.isNull())
	{
		reason = "settings_schema 不是对象";
		return false;
	}

	if (out.className != "A" && out.className != "B")
	{
		reason = "未知插件形态（class=" + out.className + "）";
		return false;
	}

	const Json::Value& entry = root["entry"];
	if (!entry.isObject())
	{
		reason = "entry 缺失";
		return false;
	}
	if (out.className == "A")
	{
		if (!entry["dll"].isString())
		{
			reason = "entry.dll 缺失";
			return false;
		}
		out.entryDll = entry["dll"].asString();
		if (!IsSafeRelPath(out.entryDll))
		{
			reason = "entry.dll 路径不合法";
			return false;
		}
	}
	else
	{
		if (!entry["exe"].isString())
		{
			reason = "entry.exe 缺失";
			return false;
		}
		out.entryExe = entry["exe"].asString();
		if (!IsSafeRelPath(out.entryExe))
		{
			reason = "entry.exe 路径不合法";
			return false;
		}
	}

	const Json::Value& files = root["files"];
	if (!files.isArray() || files.size() == 0)
	{
		reason = "files 为空";
		return false;
	}

	bool entrySeen = false;
	for (Json::ArrayIndex i = 0; i < files.size(); ++i)
	{
		const Json::Value& f = files[i];
		if (!f.isObject() || !f["path"].isString() || !f["sha256"].isString())
		{
			reason = "files 条目不合法";
			return false;
		}
		ManifestFile mf;
		mf.path = f["path"].asString();
		mf.sha256 = f["sha256"].asString();
		mf.size = f["size"].isInt64() ? f["size"].asInt64()
		        : (f["size"].isInt() ? f["size"].asInt() : 0);

		if (!IsSafeRelPath(mf.path))
		{
			reason = "files 路径不合法：" + mf.path;
			return false;
		}
		if (mf.sha256.size() != 64 ||
			mf.sha256.find_first_not_of("0123456789abcdef") != std::string::npos)
		{
			reason = "sha256 不合法：" + mf.path;
			return false;
		}
		const std::string& entryPath =
			(out.className == "B") ? out.entryExe : out.entryDll;
		if (mf.path == entryPath)
			entrySeen = true;
		out.files.push_back(mf);
	}

	if (!entrySeen)
	{
		reason = (out.className == "B") ? "entry.exe 不在 files 里" : "entry.dll 不在 files 里";
		return false;
	}

	return true;
}

bool ParseManifestUnverified(const std::wstring& pluginDir,
                             ParsedManifest& out,
                             std::string& reason)
{
	out = ParsedManifest();
	reason.clear();

	std::wstring dir = pluginDir;
	if (!dir.empty() && dir.back() != L'\\' && dir.back() != L'/')
		dir += L'\\';

	std::string text;
	if (!ReadWholeFile(dir + L"plugin.json", text) || text.empty())
	{
		reason = u8"读不了 plugin.json";
		return false;
	}

	Json::CharReaderBuilder builder;
	std::unique_ptr<Json::CharReader> reader(builder.newCharReader());
	Json::Value root;
	std::string errs;
	if (!reader->parse(text.data(), text.data() + text.size(), &root, &errs))
	{
		reason = u8"plugin.json 不是合法 JSON：" + errs;
		return false;
	}
	if (!root.isObject())
	{
		reason = u8"plugin.json 顶层不是对象";
		return false;
	}

	out.id      = root["id"].isString() ? root["id"].asString() : "";
	out.version = root["version"].isString() ? root["version"].asString() : "";
	out.className = root["class"].isString() ? root["class"].asString() : "";
	out.minOs = root["min_os"].isString() ? root["min_os"].asString() : "";
	out.minHostVersion = root["min_host_version"].isString() ? root["min_host_version"].asString() : "";

	const Json::Value& pub = root["publisher"];
	if (pub.isObject())
	{
		out.publisherId = pub["id"].isString() ? pub["id"].asString() : "";
		out.publisherKeyId = pub["key_id"].isString() ? pub["key_id"].asString() : "";
		out.publisherPublicKey = pub["public_key"].isString() ? pub["public_key"].asString() : "";
	}

	const Json::Value& perms = root["permissions"];
	if (perms.isArray())
	{
		for (Json::ArrayIndex i = 0; i < perms.size(); ++i)
		{
			if (perms[i].isString())
				out.permissions.push_back(perms[i].asString());
		}
	}

	const Json::Value& schema = root["settings_schema"];
	if (schema.isObject())
	{
		Json::StreamWriterBuilder swb;
		swb["indentation"] = "";
		out.settingsSchemaJson = Json::writeString(swb, schema);
	}
	else if (root.isMember("settings_schema") && !schema.isNull())
	{
		reason = u8"settings_schema 不是对象";
		return false;
	}

	if (out.className != "A" && out.className != "B")
	{
		reason = u8"未知插件形态（class=" + out.className + "）";
		return false;
	}

	const Json::Value& entry = root["entry"];
	if (!entry.isObject())
	{
		reason = u8"entry 缺失";
		return false;
	}
	if (out.className == "A")
	{
		out.entryDll = entry["dll"].isString() ? entry["dll"].asString() : "";
		if (!IsSafeRelPath(out.entryDll))
		{
			reason = u8"entry.dll 缺失或路径不合法";
			return false;
		}
	}
	else
	{
		out.entryExe = entry["exe"].isString() ? entry["exe"].asString() : "";
		if (!IsSafeRelPath(out.entryExe))
		{
			reason = u8"entry.exe 缺失或路径不合法";
			return false;
		}
	}

	const Json::Value& files = root["files"];
	if (!files.isArray() || files.size() == 0)
	{
		reason = u8"files 为空";
		return false;
	}
	const std::string& entryPath = (out.className == "B") ? out.entryExe : out.entryDll;
	bool entrySeen = false;
	for (Json::ArrayIndex i = 0; i < files.size(); ++i)
	{
		const Json::Value& f = files[i];
		if (!f.isObject() || !f["path"].isString())
			continue;
		ManifestFile mf;
		mf.path = f["path"].asString();
		mf.sha256 = f["sha256"].isString() ? f["sha256"].asString() : "";
		mf.size = f["size"].isInt64() ? f["size"].asInt64()
		        : (f["size"].isInt() ? f["size"].asInt() : 0);
		if (!IsSafeRelPath(mf.path))
		{
			reason = u8"files 路径不合法：" + mf.path;
			return false;
		}
		if (mf.path == entryPath)
			entrySeen = true;
		out.files.push_back(mf);
	}
	if (!entrySeen)
	{
		reason = u8"entry 不在 files 里";
		return false;
	}
	return true;
}








static const char* kSelfTestManifest = R"JSON({"version":"1.0.0","publisher":{"public_key":"11qYAYKxCrfVS_7TyWQHOg7hcvPapiMlrwIaaPcHURo","key_id":"ed25519:21fe31dfa154a261626bf854046fd227","name":"自检","id":"selftest"},"files":[{"size":1,"sha256":"aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa","path":"selftest.dll"}],"entry":{"dll":"selftest.dll"},"permissions":[],"min_host_version":"1.0.0","min_os":"8.0","build_signature":"msvc1951|MT|mfc-static|cn","abi":9,"class":"A","name":"自检插件","id":"selftest","schema":1,"signature_alg":"ed25519","signature":""})JSON";

static const char* kSelfTestCanonical = R"JSON({"abi":9,"build_signature":"msvc1951|MT|mfc-static|cn","class":"A","entry":{"dll":"selftest.dll"},"files":[{"path":"selftest.dll","sha256":"aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa","size":1}],"id":"selftest","min_host_version":"1.0.0","min_os":"8.0","name":"自检插件","permissions":[],"publisher":{"id":"selftest","key_id":"ed25519:21fe31dfa154a261626bf854046fd227","name":"自检","public_key":"11qYAYKxCrfVS_7TyWQHOg7hcvPapiMlrwIaaPcHURo"},"schema":1,"version":"1.0.0"})JSON";

static const char* kSelfTestPublicKey = "11qYAYKxCrfVS_7TyWQHOg7hcvPapiMlrwIaaPcHURo";
static const char* kSelfTestSignature = "GVDShTvd2eTfm46pyl8LIWvIn-YXlh-8byyKAL263_5zW8iX-rbcu-LeD_QfbZ7GYMzovrztKm2Jdq9Xiyd9CA";

bool SelfTest(std::string& reason)
{
	reason.clear();

	
	unsigned char rfcPub[32];
	unsigned char rfcSig[64];
	if (!HexDecode("d75a980182b10ab7d54bfed3c964073a0ee172f3daa62325af021a68f707511a", rfcPub, 32) ||
		!HexDecode("e5564300c360ac729086e2cc806e828a84877f1eb8e5d974d873e065224901555fb8821590a33bacc61e39701cf9b46bd25bf5f0595bbe24655141438e7a100b", rfcSig, 64))
	{
		reason = "RFC 8032 向量解码失败";
		return false;
	}
	if (!Ed25519Verify(rfcPub, (const unsigned char*)"", 0, rfcSig))
	{
		reason = "RFC 8032 向量验签失败";
		return false;
	}
	rfcSig[0] ^= 0x01;
	if (Ed25519Verify(rfcPub, (const unsigned char*)"", 0, rfcSig))
	{
		reason = "篡改后的 RFC 8032 签名仍然验过";
		return false;
	}

	
	Json::CharReaderBuilder builder;
	std::unique_ptr<Json::CharReader> reader(builder.newCharReader());
	Json::Value root;
	std::string errs;
	if (!reader->parse(kSelfTestManifest, kSelfTestManifest + strlen(kSelfTestManifest), &root, &errs))
	{
		reason = "自检清单不是合法 JSON：" + errs;
		return false;
	}
	std::string canonical;
	if (!CanonicalManifestJson(root, canonical))
	{
		reason = "自检清单 canonical 化失败";
		return false;
	}
	if (canonical != kSelfTestCanonical)
	{
		reason = "canonical 化与 Node 端不一致";
		return false;
	}

	
	std::vector<unsigned char> pub;
	std::vector<unsigned char> sig;
	if (!Base64UrlDecode(kSelfTestPublicKey, pub) || pub.size() != 32)
	{
		reason = "自检公钥解码失败";
		return false;
	}
	if (!Base64UrlDecode(kSelfTestSignature, sig) || sig.size() != 64)
	{
		reason = "自检签名解码失败";
		return false;
	}
	if (!Ed25519Verify(pub.data(), (const unsigned char*)canonical.data(), canonical.size(), sig.data()))
	{
		reason = "自检清单签名验不过（pub=" + std::to_string(pub.size()) +
		         ",sig=" + std::to_string(sig.size()) +
		         ",canon=" + std::to_string(canonical.size()) + "）";
		return false;
	}

	std::string tampered = canonical;
	tampered[5] ^= 0x01;
	if (Ed25519Verify(pub.data(), (const unsigned char*)tampered.data(), tampered.size(), sig.data()))
	{
		reason = "自检清单被篡改后仍验过";
		return false;
	}

	return true;
}

} 
