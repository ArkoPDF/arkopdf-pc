#pragma once










#include <atomic>
#include <functional>
#include <string>
#include <vector>

namespace amdplugin
{

struct TaskPluginRequest
{
	std::wstring pluginId;					
	std::vector<std::wstring> inputs;		
	std::wstring outputDir;					
	std::string settingsJson;				
	int timeoutMs = 60 * 1000;

	
	bool overwriteOutputs = false;

	
	
	bool exposeProbe = false;

	
	
	bool keepWorkOnSuccess = false;

	
	std::atomic<bool>* cancel = nullptr;

	
	std::function<void(int , const std::wstring& )> progress;
};

struct TaskPluginResult
{
	bool ok = false;
	bool cancelled = false;
	bool outputConflict = false;	
	int exitCode = -1;
	std::wstring workDir;					
	std::wstring outDir;					
	std::vector<std::string> outputs;		
	std::vector<std::wstring> copiedFiles;	
	std::string message;					
};


TaskPluginResult RunTaskPlugin(const TaskPluginRequest& req);


bool RunTaskPluginFromRequestFile(const std::wstring& requestPath, std::string& error);



void CleanupTaskPluginData(const std::wstring& pluginId);


void ResetTaskFailures(const std::wstring& pluginId);

} 
