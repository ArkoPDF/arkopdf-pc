#pragma once

#include <functional>

#include "agent_tool.h"












class CAgentPlanRunner
{
public:
    typedef std::function<bool(const CString& csTool, Json::Value& args, const CString& csSummary)> ConfirmFn;
    typedef std::function<bool()> CancelFn;
    
    typedef std::function<void(const CString& csSummary)> ProgressFn;

    


    bool Execute(const Json::Value& plan, ConfirmFn confirm, CancelFn cancel,
                 ProgressFn progress, Json::Value& out,
                 CString& csErrorCode, CString& csErrorMsg,
                 bool bSkipStepConfirm = false);
};
