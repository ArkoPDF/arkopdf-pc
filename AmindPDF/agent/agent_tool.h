#pragma once

#include <map>
#include <string>
#include <vector>

#include "ExternalModule/json/include/json/json.h"










struct AgentToolResult
{
    bool        ok = false;
    Json::Value data;
    CString     summary;
    CString     errorCode;
    CString     errorMessage;
    std::vector<CString> warnings;
    Json::Value metrics;

    AgentToolResult()
        : data(Json::objectValue), metrics(Json::objectValue)
    {
    }
};







class IAgentTool
{
public:
    virtual ~IAgentTool() {}

    virtual LPCSTR Name() const = 0;

    
    virtual int Ring() const = 0;

    
    virtual bool RunsOnUiThread() const = 0;

    
    virtual bool NeedsConfirm() const = 0;

    
    virtual bool Reversible() const = 0;

    virtual bool Validate(const Json::Value& args, CString& err) const = 0;

    virtual bool Execute(const Json::Value& args, AgentToolResult& out) = 0;
};


class CAgentToolRegistry
{
public:
    static CAgentToolRegistry& Instance();

    void Register(IAgentTool* pTool);
    IAgentTool* Find(LPCSTR pszName) const;
    void GetAll(std::vector<IAgentTool*>& arrOut) const;

    
    void RegisterBuiltins();

private:
    CAgentToolRegistry() {}
    ~CAgentToolRegistry();
    CAgentToolRegistry(const CAgentToolRegistry&) = delete;
    CAgentToolRegistry& operator=(const CAgentToolRegistry&) = delete;

    std::map<std::string, IAgentTool*> m_tools;
};
