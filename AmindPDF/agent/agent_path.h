#pragma once

#include <mutex>
#include <vector>

#include "agent_tool.h"











class CAgentPathPolicy
{
public:
    static CAgentPathPolicy& Instance();

    void SetAllowedRoots(const std::vector<CString>& arrRoots);
    void ClearAllowedRoots();

    
    void SetOutputRoots(const std::vector<CString>& arrRoots);
    void ClearOutputRoots();

    bool IsEnforced() const;

    bool IsAllowed(const CString& csPath, CString& csError) const;
    
    bool IsOutputAllowed(const CString& csPath, CString& csError) const;

    
    bool CheckToolArgs(const Json::Value& args, CString& csError) const;

private:
    CAgentPathPolicy() {}
    CAgentPathPolicy(const CAgentPathPolicy&) = delete;
    CAgentPathPolicy& operator=(const CAgentPathPolicy&) = delete;

    static CString _Normalize(const CString& csPath);
    static bool _IsUnder(const CString& csPath, const CString& csRoot);

    mutable std::mutex   m_mutex;
    std::vector<CString> m_roots;
    std::vector<CString> m_outputRoots;
};
