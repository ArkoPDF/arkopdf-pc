#include "pch.h"
#include "agent_runner.h"
#include "agent_text.h"
#include "agent_path.h"

#include "providersdk/include/arkopdf/Text.h"

namespace
{
void _RunnerFail(AgentToolResult& out, LPCSTR pszCode, LPCTSTR pszMsg)
{
    out.ok = false;
    out.errorCode = CString(pszCode);
    out.errorMessage = CString(pszMsg != NULL ? pszMsg : L"");
}

bool _IsUiThread()
{
    CWinThread* pApp = AfxGetApp();
    if (pApp == NULL)
        return false;
    return GetCurrentThreadId() == pApp->m_nThreadID;
}
}

CAgentToolRunner& CAgentToolRunner::Instance()
{
    static CAgentToolRunner s_runner;
    return s_runner;
}

void CAgentToolRunner::SetAllowedTools(const std::vector<CString>& arrNames)
{
    m_allowed.clear();
    for (size_t i = 0; i < arrNames.size(); ++i)
    {
        CStringA csName = _UnicodeToUtf8(arrNames[i]);
        m_allowed.insert(std::string(csName.GetString(), csName.GetLength()));
    }
    m_bLeaseSet = true;
}

void CAgentToolRunner::ClearAllowedTools()
{
    m_allowed.clear();
    m_bLeaseSet = false;
}

bool CAgentToolRunner::IsToolAllowed(LPCSTR pszName) const
{
    if (pszName == NULL)
        return false;
    if (!m_bLeaseSet)
        return true; 
    return m_allowed.find(std::string(pszName)) != m_allowed.end();
}

bool CAgentToolRunner::Execute(LPCSTR pszName, const Json::Value& args, AgentToolResult& out)
{
    out = AgentToolResult();

    IAgentTool* pTool = CAgentToolRegistry::Instance().Find(pszName);
    if (pTool == NULL)
    {
        _RunnerFail(out, "unknown_tool", AGENT_TXT(L"工具不存在。", L"Unknown tool."));
        return false;
    }

    if (!IsToolAllowed(pszName))
    {
        _RunnerFail(out, "not_allowed", AGENT_TXT(L"本任务没有获得该工具的执行权限。", L"This tool is not allowed for the current task."));
        return false;
    }

    if (pTool->Ring() > m_nMaxRing)
    {
        _RunnerFail(out, "ring_denied", AGENT_TXT(L"该工具超出当前允许的能力范围。", L"This tool exceeds the allowed capability range."));
        return false;
    }

    CString csPathErr;
    if (!CAgentPathPolicy::Instance().CheckToolArgs(args, csPathErr))
    {
        _RunnerFail(out, "path_denied", csPathErr);
        return false;
    }

    CString csErr;
    if (!pTool->Validate(args, csErr))
    {
        _RunnerFail(out, "invalid_args", csErr);
        return false;
    }

    if (pTool->RunsOnUiThread() && !_IsUiThread())
    {
        
        
        _RunnerFail(out, "ui_thread_required", AGENT_TXT(L"该工具必须在 UI 线程执行。", L"This tool must run on the UI thread."));
        return false;
    }

    return pTool->Execute(args, out);
}
