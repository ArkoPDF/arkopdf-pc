#pragma once

#include <vector>

#include "agent_plan.h"
#include "agent_tool.h"







class CAgentService
{
public:
    static CAgentService& Instance();

    
    bool Plan(const CString& csText, const CString& csContextJson,
              Json::Value& jsResponse, CString& csErrorCode, CString& csErrorMsg);

    bool ExtractFields(const Json::Value& jsRequest,
                       Json::Value& jsResponse, CString& csErrorCode, CString& csErrorMsg);

    




    bool Commands(const CString& csText, int nPageCount, CStringA& aRawJson,
                  CString& csErrorCode, CString& csErrorMsg);

    bool RunPlan(const Json::Value& jsPlan, const std::vector<CString>& arrAllowedRoots,
                 const std::vector<CString>& arrOutputRoots, bool bSkipStepConfirm,
                 CAgentPlanRunner::ConfirmFn confirm, CAgentPlanRunner::CancelFn cancel,
                 CAgentPlanRunner::ProgressFn progress, Json::Value& jsOut,
                 CString& csErrorCode, CString& csErrorMsg);
};
