#include "pch.h"
#include "agent_text.h"
#include "agent_plan.h"
#include "agent_runner.h"

#include "providersdk/include/arkopdf/Text.h"

#include <map>
#include <string>
#include <vector>

namespace
{
const int kMaxSteps = 30;

void _SetError(CString& csCode, CString& csMsg, LPCSTR pszCode, LPCTSTR pszMsg)
{
    csCode = CString(pszCode);
    csMsg = CString(pszMsg != NULL ? pszMsg : L"");
}

CString _JsStr(const Json::Value& js, LPCSTR pszKey)
{
    if (!js.isObject() || !js.isMember(pszKey) || !js[pszKey].isString())
        return CString();
    return _Utf8ToUnicode(CStringA(js[pszKey].asCString()));
}

const Json::Value* _ResolvePath(const Json::Value& root, const CString& csPath)
{
    if (csPath.IsEmpty())
        return &root;

    const Json::Value* pCur = &root;
    int nStart = 0;
    while (nStart <= csPath.GetLength())
    {
        int nDot = csPath.Find(L'.', nStart);
        CString csPart = (nDot < 0) ? csPath.Mid(nStart)
                                    : csPath.Mid(nStart, nDot - nStart);
        nStart = (nDot < 0) ? csPath.GetLength() + 1 : nDot + 1;
        if (csPart.IsEmpty())
            continue;

        if (pCur->isObject())
        {
            CStringA csKey = _UnicodeToUtf8(csPart);
            if (!pCur->isMember(csKey.GetString()))
                return NULL;
            pCur = &(*pCur)[csKey.GetString()];
        }
        else if (pCur->isArray())
        {
            const int nIndex = _wtoi((LPCTSTR)csPart);
            if (nIndex < 0 || nIndex >= (int)pCur->size())
                return NULL;
            pCur = &(*pCur)[(Json::ArrayIndex)nIndex];
        }
        else
        {
            return NULL;
        }
    }
    return pCur;
}

CString _ArgsSummary(const Json::Value& args)
{
    Json::FastWriter writer;
    CString cs = _Utf8ToUnicode(CStringA(writer.write(args).c_str()));
    cs.Trim();
    if (cs.GetLength() > 300)
        cs = cs.Left(300) + L"…";
    return cs;
}

CString _ConfirmSummary(const CString& csTool, const Json::Value& args)
{
    if (csTool == L"extract_fields")
    {
        const int n = (args.isMember("items") && args["items"].isArray())
                          ? (int)args["items"].size() : 0;
        CString cs;
        cs.Format(AGENT_TXT(L"将读取 %d 份文档并调用 AI 抽取字段。", L"Read %d documents and extract fields with AI."), n);
        return cs;
    }

    if (csTool == L"rename_files")
    {
        CString cs;
        const Json::Value& renames = args["renames"];
        const int n = renames.isArray() ? (int)renames.size() : 0;
        cs.Format(AGENT_TXT(L"将改名 %d 个文件：", L"Rename %d files:"), n);
        if (renames.isArray())
        {
            for (int i = 0; i < n && i < 10; ++i)
            {
                const CString csFrom = _JsStr(renames[i], "from");
                const CString csTo = _JsStr(renames[i], "to");
                cs += L"\r\n";
                cs += csFrom;
                cs += L"\r\n  → ";
                cs += csTo;
            }
            if (n > 10)
                cs += L"\r\n…";
        }
        return cs;
    }

    if (csTool == L"build_report_pdf" || csTool == L"create_pdf" ||
        csTool == L"save_pdf" || csTool == L"images_to_pdf")
    {
        CString cs;
        cs.Format(AGENT_TXT(L"将写入文件：%s", L"Write file: %s"), (LPCWSTR)_JsStr(args, "outputPath"));
        return cs;
    }

    CString cs;
    cs.Format(AGENT_TXT(L"即将执行：%s\r\n%s", L"About to run: %s\r\n%s"),
              (LPCWSTR)csTool, (LPCWSTR)_ArgsSummary(args));
    return cs;
}
}

bool CAgentPlanRunner::Execute(const Json::Value& plan, ConfirmFn confirm, CancelFn cancel,
                               ProgressFn progress, Json::Value& out,
                               CString& csErrorCode, CString& csErrorMsg,
                               bool bSkipStepConfirm)
{
    csErrorCode.Empty();
    csErrorMsg.Empty();
    out = Json::Value(Json::objectValue);
    out["ok"] = false;
    out["steps"] = Json::Value(Json::arrayValue);

    if (!plan.isObject() || !plan.isMember("steps") || !plan["steps"].isArray())
    {
        _SetError(csErrorCode, csErrorMsg, "invalid_plan", AGENT_TXT(L"计划缺少 steps 数组。", L"Plan is missing the steps array."));
        return false;
    }

    const Json::Value& steps = plan["steps"];
    if (steps.size() == 0 || (int)steps.size() > kMaxSteps)
    {
        _SetError(csErrorCode, csErrorMsg, "invalid_plan", AGENT_TXT(L"计划步骤数量不合法。", L"Invalid number of plan steps."));
        return false;
    }

    std::map<std::string, Json::Value> dataById;

    for (Json::ArrayIndex i = 0; i < steps.size(); ++i)
    {
        if (cancel && cancel())
        {
            _SetError(csErrorCode, csErrorMsg, "cancelled", AGENT_TXT(L"任务已取消。", L"Task cancelled."));
            return false;
        }

        const Json::Value& step = steps[i];
        const CString csId = _JsStr(step, "id");
        const CString csTool = _JsStr(step, "tool");

        if (csId.IsEmpty() || csTool.IsEmpty())
        {
            _SetError(csErrorCode, csErrorMsg, "invalid_plan", AGENT_TXT(L"步骤缺少 id 或 tool。", L"Step is missing id or tool."));
            return false;
        }

        Json::Value args = (step.isMember("args") && step["args"].isObject())
                               ? step["args"] : Json::Value(Json::objectValue);

        if (step.isMember("input") && step["input"].isObject())
        {
            const Json::Value& input = step["input"];
            const CString csFrom = _JsStr(input, "from");
            if (!csFrom.IsEmpty())
            {
                CStringA aFrom = _UnicodeToUtf8(csFrom);
                auto it = dataById.find(std::string(aFrom.GetString(), aFrom.GetLength()));
                if (it == dataById.end())
                {
                    _SetError(csErrorCode, csErrorMsg, "invalid_plan",
                              AGENT_TXT(L"步骤引用了不存在的上游结果。", L"Step references a missing upstream result."));
                    return false;
                }
                const CString csPath = _JsStr(input, "path");
                const Json::Value* pValue = _ResolvePath(it->second, csPath);
                if (pValue == NULL)
                {
                    _SetError(csErrorCode, csErrorMsg, "invalid_plan",
                              AGENT_TXT(L"步骤引用的上游结果路径不存在。", L"Step references a missing upstream result path."));
                    return false;
                }
                CString csAs = _JsStr(input, "as");
                if (csAs.IsEmpty())
                {
                    
                    
                    if (csTool == L"rename_files")
                        csAs = L"renames";
                    else
                        csAs = L"items";
                }
                CStringA aAs = _UnicodeToUtf8(csAs);
                args[aAs.GetString()] = *pValue;
            }
        }

        IAgentTool* pTool = CAgentToolRegistry::Instance().Find(
            (LPCSTR)_UnicodeToUtf8(csTool));
        if (pTool == NULL)
        {
            _SetError(csErrorCode, csErrorMsg, "unknown_tool", AGENT_TXT(L"计划引用了不存在的工具。", L"Plan references an unknown tool."));
            return false;
        }

        
        
        if (pTool->NeedsConfirm() &&
            (!bSkipStepConfirm || csTool.CompareNoCase(L"rename_files") == 0))
        {
            if (!confirm)
            {
                _SetError(csErrorCode, csErrorMsg, "confirmation_required",
                          AGENT_TXT(L"该步骤需要用户确认，但当前没有确认入口。", L"This step requires confirmation, but no confirmation UI is available."));
                return false;
            }
            const CString csSummary = _ConfirmSummary(csTool, args);
            if (!confirm(csTool, args, csSummary))
            {
                _SetError(csErrorCode, csErrorMsg, "cancelled", AGENT_TXT(L"用户取消了该步骤。", L"User cancelled this step."));
                return false;
            }
        }

        AgentToolResult result;
        const bool bOk = CAgentToolRunner::Instance().Execute(
            (LPCSTR)_UnicodeToUtf8(csTool), args, result);

        Json::Value obs(Json::objectValue);
        obs["stepId"] = (LPCSTR)_UnicodeToUtf8(csId);
        obs["tool"] = (LPCSTR)_UnicodeToUtf8(csTool);
        obs["ok"] = bOk;
        obs["summary"] = (LPCSTR)_UnicodeToUtf8(result.summary);
        obs["data"] = result.data;
        if (!result.errorCode.IsEmpty())
            obs["errorCode"] = (LPCSTR)_UnicodeToUtf8(result.errorCode);
        if (!result.errorMessage.IsEmpty())
            obs["errorMessage"] = (LPCSTR)_UnicodeToUtf8(result.errorMessage);
        if (!result.warnings.empty())
        {
            obs["warnings"] = Json::Value(Json::arrayValue);
            for (size_t w = 0; w < result.warnings.size(); ++w)
                obs["warnings"].append((LPCSTR)_UnicodeToUtf8(result.warnings[w]));
        }
        out["steps"].append(obs);

        if (progress)
        {
            CString csProgress;
            CString csDetail = result.summary;
            if (csDetail.IsEmpty())
                csDetail = bOk ? AGENT_TXT(L"完成", L"Done")
                               : (result.errorMessage.IsEmpty() ? AGENT_TXT(L"失败", L"Failed")
                                                                : result.errorMessage);
            csProgress.Format(AGENT_TXT(L"%s：%s", L"%s: %s"), (LPCWSTR)csTool, (LPCWSTR)csDetail);
            progress(csProgress);
        }

        if (!bOk)
        {
            out["ok"] = false;
            csErrorCode = result.errorCode;
            csErrorMsg = result.errorMessage;
            return false;
        }

        dataById[std::string(_UnicodeToUtf8(csId).GetString())] = result.data;
    }

    out["ok"] = true;
    return true;
}
