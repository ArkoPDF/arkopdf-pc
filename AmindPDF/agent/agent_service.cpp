#include "pch.h"
#include "agent_text.h"
#include "agent_service.h"
#include "agent_path.h"

#include "AmindPDF.h"
#ifdef ARK_PROVIDER_OFFICIAL
#include "ai-api.h"
#endif
#include "arkopdf/Provider.h"
#include "providersdk/include/arkopdf/IAiService.h"
#include "providersdk/include/arkopdf/Types.h"
#include "providersdk/include/arkopdf/Text.h"

namespace
{
void _SetError(CString& csCode, CString& csMsg, LPCSTR pszCode, const CString& csMsgText)
{
    csCode = CString(pszCode);
    csMsg = csMsgText;
}

#ifdef ARK_PROVIDER_OFFICIAL





bool _TryEnvApi(CAmdAiApi& api)
{
    wchar_t szBase[1024] = { 0 };
    wchar_t szToken[8192] = { 0 };
    const DWORD nBase = ::GetEnvironmentVariableW(L"ARKO_AGENT_AI_BASE", szBase, 1024);
    const DWORD nToken = ::GetEnvironmentVariableW(L"ARKO_AGENT_AI_TOKEN", szToken, 8192);
    if (nBase == 0 || nToken == 0)
        return false;

    CString csBase(szBase);
    csBase.Trim();
    while (!csBase.IsEmpty() && csBase[csBase.GetLength() - 1] == L'/')
        csBase = csBase.Left(csBase.GetLength() - 1);

    api.SetApiBase(csBase);
    api.SetToken(CString(szToken));
    return api.IsConfigured();
}
#endif
}

CAgentService& CAgentService::Instance()
{
    static CAgentService s_service;
    return s_service;
}

bool CAgentService::Plan(const CString& csText, const CString& csContextJson,
                         Json::Value& jsResponse, CString& csErrorCode, CString& csErrorMsg)
{
    csErrorCode.Empty();
    csErrorMsg.Empty();
    jsResponse = Json::Value();

#ifdef ARK_PROVIDER_OFFICIAL
    CAmdAiApi envApi;
    if (_TryEnvApi(envApi))
    {
        CStringA aRaw;
        CString csErr;
        int nErr = 0;
        if (!envApi.AgentPlan((LPCTSTR)csText,
                              csContextJson.IsEmpty() ? NULL : (LPCTSTR)csContextJson,
                              aRaw, csErr, &nErr))
        {
            _SetError(csErrorCode, csErrorMsg, "provider_failed",
                      csErr.IsEmpty() ? AGENT_TXT(L"Agent 规划请求失败。", L"Agent planning request failed.") : csErr);
            return false;
        }
        Json::Reader rd;
        if (!rd.parse((LPCSTR)aRaw, jsResponse) || !jsResponse.isObject())
        {
            _SetError(csErrorCode, csErrorMsg, "invalid_response", AGENT_TXT(L"Agent 规划返回了无效 JSON。", L"Agent planning returned invalid JSON."));
            return false;
        }
        return true;
    }
#endif

    IAiService* pAi = (theApp.GetProvider() != NULL) ? theApp.GetProvider()->Ai() : NULL;
    if (pAi == NULL || !pAi->IsConfigured())
    {
        _SetError(csErrorCode, csErrorMsg, "ai_unavailable", AGENT_TXT(L"AI 服务未配置或未登录。", L"AI service is not configured or not signed in."));
        return false;
    }

    CStringA aRaw;
    CString csErr;
    int nErr = 0;
    if (!pAi->AgentPlan((LPCTSTR)csText,
                        csContextJson.IsEmpty() ? NULL : (LPCTSTR)csContextJson,
                        aRaw, csErr, &nErr))
    {
        _SetError(csErrorCode, csErrorMsg, "provider_failed",
                  csErr.IsEmpty() ? AGENT_TXT(L"Agent 规划请求失败。", L"Agent planning request failed.") : csErr);
        return false;
    }

    Json::Reader rd;
    if (!rd.parse((LPCSTR)aRaw, jsResponse) || !jsResponse.isObject())
    {
        _SetError(csErrorCode, csErrorMsg, "invalid_response", AGENT_TXT(L"Agent 规划返回了无效 JSON。", L"Agent planning returned invalid JSON."));
        return false;
    }
    return true;
}

bool CAgentService::ExtractFields(const Json::Value& jsRequest,
                                  Json::Value& jsResponse, CString& csErrorCode, CString& csErrorMsg)
{
    csErrorCode.Empty();
    csErrorMsg.Empty();
    jsResponse = Json::Value();

    Json::FastWriter writer;
    const CStringA aBody = writer.write(jsRequest).c_str();
    const CString csRequest = _Utf8ToUnicode(aBody);

#ifdef ARK_PROVIDER_OFFICIAL
    CAmdAiApi envApi;
    if (_TryEnvApi(envApi))
    {
        CStringA aRaw;
        CString csErr;
        int nErr = 0;
        if (!envApi.ExtractFields((LPCTSTR)csRequest, aRaw, csErr, &nErr))
        {
            _SetError(csErrorCode, csErrorMsg, "provider_failed",
                      csErr.IsEmpty() ? AGENT_TXT(L"字段抽取请求失败。", L"Field extraction request failed.") : csErr);
            return false;
        }
        Json::Reader rd;
        if (!rd.parse((LPCSTR)aRaw, jsResponse) || !jsResponse.isObject())
        {
            _SetError(csErrorCode, csErrorMsg, "invalid_response", AGENT_TXT(L"字段抽取返回了无效 JSON。", L"Field extraction returned invalid JSON."));
            return false;
        }
        return true;
    }
#endif

    IAiService* pAi = (theApp.GetProvider() != NULL) ? theApp.GetProvider()->Ai() : NULL;
    if (pAi == NULL || !pAi->IsConfigured())
    {
        _SetError(csErrorCode, csErrorMsg, "ai_unavailable", AGENT_TXT(L"AI 服务未配置或未登录。", L"AI service is not configured or not signed in."));
        return false;
    }

    CStringA aRaw;
    CString csErr;
    int nErr = 0;
    if (!pAi->ExtractFields((LPCTSTR)csRequest, aRaw, csErr, &nErr))
    {
        _SetError(csErrorCode, csErrorMsg, "provider_failed",
                  csErr.IsEmpty() ? AGENT_TXT(L"字段抽取请求失败。", L"Field extraction request failed.") : csErr);
        return false;
    }

    Json::Reader rd;
    if (!rd.parse((LPCSTR)aRaw, jsResponse) || !jsResponse.isObject())
    {
        _SetError(csErrorCode, csErrorMsg, "invalid_response", AGENT_TXT(L"字段抽取返回了无效 JSON。", L"Field extraction returned invalid JSON."));
        return false;
    }
    return true;
}

namespace
{

bool _IntentToJson(const AmdAiIntent& intent, CStringA& aOut,
                   CString& csErrorCode, CString& csErrorMsg)
{
    Json::Value root(Json::objectValue);
    Json::Value jsIntent(Json::objectValue);
    jsIntent["raw"] = (LPCSTR)_UnicodeToUtf8(intent.csRaw);
    jsIntent["summary"] = (LPCSTR)_UnicodeToUtf8(intent.csSummary);

    Json::Value steps(Json::arrayValue);
    for (int i = 0; i < intent.arrSteps.GetSize(); ++i)
    {
        const AmdAiStep& st = intent.arrSteps[i];
        Json::Value s(Json::objectValue);
        s["operation"] = (LPCSTR)_UnicodeToUtf8(st.csOperation);
        s["dispatch"] = (LPCSTR)_UnicodeToUtf8(st.csDispatch);
        if (st.jsParams.isObject())
            s["params"] = st.jsParams;

        Json::Value scope(Json::objectValue);
        bool bHasScope = false;
        if (st.nStartPage >= 0) { scope["start_page"] = st.nStartPage; bHasScope = true; }
        if (st.nEndPage >= 0)   { scope["end_page"] = st.nEndPage;     bHasScope = true; }
        if (!st.csOddEven.IsEmpty())
        {
            scope["odd_even"] = (LPCSTR)_UnicodeToUtf8(st.csOddEven);
            bHasScope = true;
        }
        if (bHasScope)
            s["scope"] = scope;

        steps.append(s);
    }
    jsIntent["steps"] = steps;
    root["intent"] = jsIntent;

    Json::FastWriter writer;
    aOut = writer.write(root).c_str();
    if (aOut.IsEmpty())
    {
        _SetError(csErrorCode, csErrorMsg, "invalid_response",
                  AGENT_TXT(L"智能命令返回为空。", L"The smart-command response is empty."));
        return false;
    }
    return true;
}
} 

bool CAgentService::Commands(const CString& csText, int nPageCount, CStringA& aRawJson,
                             CString& csErrorCode, CString& csErrorMsg)
{
    csErrorCode.Empty();
    csErrorMsg.Empty();
    aRawJson.Empty();

#ifdef ARK_PROVIDER_OFFICIAL
    CAmdAiApi envApi;
    if (_TryEnvApi(envApi))
    {
        AmdAiIntent intent;
        CString csErr;
        int nErr = 0;
        CStringA aRaw;
        if (!envApi.Commands((LPCTSTR)csText, nPageCount, intent, csErr, &nErr, &aRaw))
        {
            _SetError(csErrorCode, csErrorMsg, "provider_failed",
                      csErr.IsEmpty() ? AGENT_TXT(L"智能命令解析失败。", L"Smart-command parsing failed.") : csErr);
            return false;
        }
        if (!aRaw.IsEmpty())
        {
            aRawJson = aRaw;
            return true;
        }
        return _IntentToJson(intent, aRawJson, csErrorCode, csErrorMsg);
    }
#endif

    IAiService* pAi = (theApp.GetProvider() != NULL) ? theApp.GetProvider()->Ai() : NULL;
    if (pAi == NULL || !pAi->IsConfigured())
    {
        _SetError(csErrorCode, csErrorMsg, "ai_unavailable",
                  AGENT_TXT(L"AI 服务未配置或未登录。", L"AI service is not configured or not signed in."));
        return false;
    }

    AmdAiIntent intent;
    CString csErr;
    int nErr = 0;
    CStringA aRaw;
    if (!pAi->Commands((LPCTSTR)csText, nPageCount, intent, csErr, &nErr, &aRaw))
    {
        _SetError(csErrorCode, csErrorMsg, "provider_failed",
                  csErr.IsEmpty() ? AGENT_TXT(L"智能命令解析失败。", L"Smart-command parsing failed.") : csErr);
        return false;
    }

    if (!aRaw.IsEmpty())
    {
        aRawJson = aRaw;
        return true;
    }
    return _IntentToJson(intent, aRawJson, csErrorCode, csErrorMsg);
}

bool CAgentService::RunPlan(const Json::Value& jsPlan, const std::vector<CString>& arrAllowedRoots,
                            const std::vector<CString>& arrOutputRoots, bool bSkipStepConfirm,
                            CAgentPlanRunner::ConfirmFn confirm, CAgentPlanRunner::CancelFn cancel,
                            CAgentPlanRunner::ProgressFn progress, Json::Value& jsOut,
                            CString& csErrorCode, CString& csErrorMsg)
{
    CAgentPathPolicy::Instance().SetAllowedRoots(arrAllowedRoots);
    CAgentPathPolicy::Instance().SetOutputRoots(arrOutputRoots);

    CAgentPlanRunner runner;
    const bool bOk = runner.Execute(jsPlan, confirm, cancel, progress, jsOut,
                                    csErrorCode, csErrorMsg, bSkipStepConfirm);

    
    CAgentPathPolicy::Instance().ClearAllowedRoots();
    CAgentPathPolicy::Instance().ClearOutputRoots();
    return bOk;
}
