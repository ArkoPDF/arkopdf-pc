#pragma once

#include <set>
#include <string>
#include <vector>

#include "agent_tool.h"












class CAgentToolRunner
{
public:
    static CAgentToolRunner& Instance();

    
    void SetMaxRing(int nRing) { m_nMaxRing = nRing; }
    int  GetMaxRing() const { return m_nMaxRing; }

    
    void SetAllowedTools(const std::vector<CString>& arrNames);
    void ClearAllowedTools();
    bool IsToolAllowed(LPCSTR pszName) const;

    bool Execute(LPCSTR pszName, const Json::Value& args, AgentToolResult& out);

private:
    CAgentToolRunner() : m_nMaxRing(2), m_bLeaseSet(false) {}

    int                      m_nMaxRing;
    bool                     m_bLeaseSet;
    std::set<std::string>    m_allowed;
};
