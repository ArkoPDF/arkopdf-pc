#pragma once











#include <string>
#include <vector>

namespace amdplugin
{

struct CatalogPackageFile
{
	CString strPath;			
	CString strUrl;				
	CString strSha256;
	__int64 llSize = 0;
};

struct CatalogEntry
{
	CString strName;			
	CString strVersion;
	CString strTitle;
	CString strExplain;
	CString strClassName;		
	std::vector<std::string> permissions;

	CString strDllSha;			
	CString strPackFile;		
	CString strPackSha;
	CString strPackSigAlg;
	CString strPackSig;
	CString strPackDescriptor;
	__int64 llPackSize = 0;

	
	CString strInstallKind;		
	std::vector<CatalogPackageFile> packageFiles;

	bool Installable() const
	{
		if (strInstallKind.CompareNoCase(_T("portable")) == 0)
			return !packageFiles.empty();
		return !strPackFile.IsEmpty() && !strPackSha.IsEmpty() &&
		       !strPackDescriptor.IsEmpty();
	}
};

struct CatalogResult
{
	bool ok = false;
	std::vector<CatalogEntry> entries;
	CString error;				
	CString issuedAt;
	CString expiresAt;
};





CatalogResult FetchPluginCatalog();


CatalogResult FetchPrivateCatalog();


CatalogResult FetchTenantCatalog();






bool InstallPortableTaskPackage(const CatalogEntry& entry, CString& error);

} 
