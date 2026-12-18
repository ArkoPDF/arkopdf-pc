#pragma once













#include <json/json.h>

#include <string>

namespace amdplugin
{

enum class TrustSource
{
	None = 0,
	Platform,
	Machine,
	User,
};



bool ResolveTrustedKey(const std::string& keyId,
                       unsigned char outPublicKey[32],
                       void* pUser);



bool AddTrustedPublisher(const std::string& keyId,
                         const std::string& publicKey,
                         const std::string& name,
                         std::string& error);



bool VerifyPlatformCertificate(const Json::Value& cert,
                               unsigned char outReleaseKey[32],
                               std::string& reason);



bool VerifyWithPlatformRoots(const unsigned char* pData, size_t cbData,
                             const unsigned char sig[64], std::string& reason);


TrustSource LastTrustSource();

const char* TrustSourceName(TrustSource source);

} 
