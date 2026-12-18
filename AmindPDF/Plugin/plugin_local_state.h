#pragma once

#include <vector>




















namespace amdplugin
{




bool IsPluginDisabled(const CString& strName);








void SetPluginDisabled(const CString& strName, bool bDisabled);










void AddPendingRemoval(const CString& strName);


void ApplyPendingRemovals();









std::vector<CString> ListInstalledPluginIds();


bool RemoveDirTree(const CString& strDir);

}	
