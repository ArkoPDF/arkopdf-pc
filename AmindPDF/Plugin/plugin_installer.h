#pragma once

#include <vector>













































namespace amdplugin
{




struct PluginCandidate
{
	CString strName;		
	CString strTitle;		
	CString strExplain;		
	CString strVersion;
	CString strPackFile;	
	CString strPackSha;		
	CString strPackSigAlg;	
	CString strPackSig;		
	CString strPackDescriptor;	
	CString strDllSha;		
	__int64 llPackSize;		
};











bool VerifyPackFileForTool(const CString& strRequestPath, CString& strError);












void CheckMyPluginsAsync(HWND hwndNotify, bool bForce = false);




void MarkDeclined(const std::vector<PluginCandidate>& items);










BOOL StageInstall(const PluginCandidate& c, CString& strErrOut);







void CleanupLegacyStaging();


struct InstalledPluginInfo
{
	CString name;		
	CString title;		
	CString version;	
	bool    enabled;	
	CString className;	
	CString dir;		
	bool    userLocal;	
};








std::vector<InstalledPluginInfo> ListInstalledPlugins();










void MarkPluginRemoved(const CString& strName);













void AbortPendingInstall(const std::vector<PluginCandidate>& items);











void SettlePendingInstall();















BOOL SpawnRelauncherIfPending();

}	
