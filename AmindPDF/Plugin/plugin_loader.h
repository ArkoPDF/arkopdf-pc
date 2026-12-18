#pragma once

#include <string>


















namespace amdplugin
{
	struct ParsedManifest;

	
	
	
	bool VerifyPluginPackage(const std::wstring& pluginDir,
	                         ParsedManifest& out,
	                         std::string& reason);

	
	
	bool InspectLocalPluginPackage(const std::wstring& pluginDir,
	                               ParsedManifest& out,
	                               std::string& reason);

	
	
	CString UserPluginsRoot();

	
	CString PluginDirForName(const CString& name);

	
	void LoadAll();

	
	
	void UnloadAll();

	int LoadedCount();

	
	
	
	
	
	bool IsLoaded(const CString& strName);

	
	CString PluginsRoot();

	
	
	void LogText(const CString& s);
}
