#pragma once













#include <json/json.h>

#include <string>
#include <vector>

namespace amdplugin
{

struct ManifestFile
{
	std::string path;		
	std::string sha256;		
	long long   size = 0;
};

struct ParsedManifest
{
	std::string id;
	std::string version;
	std::string className;		
	std::string minOs;			
	std::string minHostVersion;	
	std::string publisherId;
	std::string publisherKeyId;
	std::string publisherPublicKey;	
	std::vector<std::string> permissions;	
	std::string settingsSchemaJson;	
	std::string entryDll;		
	std::string entryExe;		
	std::vector<ManifestFile> files;
};



typedef bool (*TrustResolver)(const std::string& keyId,
                              unsigned char outPublicKey[32],
                              void* pUser);



typedef bool (*PlatformCertVerifier)(const Json::Value& cert,
                                     unsigned char outReleaseKey[32],
                                     std::string& reason);


bool VerifyReleaseCertificate(const Json::Value& cert,
                              const unsigned char rootPublicKey[32],
                              std::string& reason,
                              unsigned char outReleaseKey[32]);



bool CanonicalManifestJson(const Json::Value& root, std::string& out);

bool Base64UrlDecode(const std::string& in, std::vector<unsigned char>& out);
std::string Base64UrlEncode(const unsigned char* pData, size_t cb);


bool Ed25519Verify(const unsigned char publicKey[32],
                   const unsigned char* pMsg, size_t cbMsg,
                   const unsigned char sig[64]);



bool LoadAndVerifyManifest(const std::wstring& pluginDir,
                           TrustResolver resolver,
                           PlatformCertVerifier certVerifier,
                           void* pResolverUser,
                           ParsedManifest& out,
                           std::string& reason);



bool ParseManifestUnverified(const std::wstring& pluginDir,
                             ParsedManifest& out,
                             std::string& reason);


bool SelfTest(std::string& reason);

} 
