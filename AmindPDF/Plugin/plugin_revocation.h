#pragma once















#include "plugin_manifest.h"

#include <string>
#include <vector>

namespace amdplugin
{

struct RevocationEntry
{
	std::string id;
	std::string version;	
	std::string sha256;		
	std::string reason;		
};



int LoadRevocations(std::vector<RevocationEntry>& out, std::string& error);

bool IsRevoked(const std::vector<RevocationEntry>& entries,
               const ParsedManifest& man,
               std::string& reason);


bool SaveRevocationListCache(const char* pData, size_t cbData);

} 
