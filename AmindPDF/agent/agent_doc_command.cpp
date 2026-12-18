#include "pch.h"
#include "agent_doc_command.h"
#include "agent_export_util.h"
#include "agent_service.h"
#include "agent_ui.h"
#include "agent_text.h"

#include "dlg_pdfagent.h"
#include "MainFrm.h"
#include "AmindPDFView.h"
#include "pdfview.h"
#include "AmindPDFDoc.h"

namespace
{

bool _ActivePageCount(int& nPages, CString& csErrorMsg)
{
    int nFound = 0;
    const bool bOk = AgentUiDispatch::Run([&](CString& e) -> bool
    {
        CMainFrame* pMain = (CMainFrame*)AfxGetMainWnd();
        if (pMain == NULL || pMain->GetCurActiveAmdView() == NULL)
        {
            e = AGENT_TXT(L"当前没有打开的文档。", L"There is no open document.");
            return false;
        }

        CAmdEdt_PDFView* pView = pMain->GetCurActiveAmdView()->GetPDFView();
        if (pView == NULL)
        {
            e = AGENT_TXT(L"当前视图不可用。", L"The current view is not available.");
            return false;
        }

        CAmindPDFDoc* pDoc = pView->GetAmdEdtDoc();
        if (pDoc == NULL)
        {
            e = AGENT_TXT(L"当前没有打开的文档。", L"There is no open document.");
            return false;
        }

        nFound = pDoc->GetPageCount();
        return true;
    }, csErrorMsg);

    nPages = nFound;
    return bOk;
}

void _Fail(AgentToolResult& out, LPCSTR pszCode, const CString& csMsg)
{
    out.ok = false;
    out.errorCode = CString(pszCode);
    out.errorMessage = csMsg;
}

} 

namespace AgentDocCommand
{

bool Run(const Json::Value& args, AgentToolResult& out)
{
    const CString csText = AgentExportUtil::JsStr(args, "text");
    if (csText.IsEmpty())
    {
        _Fail(out, "invalid_args",
              AGENT_TXT(L"doc_command 需要 text（用户原话）。",
                        L"doc_command requires text (the user instruction)."));
        return false;
    }

    int nPages = AgentExportUtil::JsInt(args, "pageCount", 0);
    int nActivePages = 0;
    CString csUiErr;
    if (!_ActivePageCount(nActivePages, csUiErr))
    {
        _Fail(out, "no_open_document", csUiErr);
        return false;
    }
    if (nPages <= 0)
        nPages = nActivePages;

    
    CStringA aRaw;
    const CString csCached = AgentExportUtil::JsStr(args, "__docRaw");
    if (!csCached.IsEmpty())
    {
        aRaw = _UnicodeToUtf8(csCached);
    }
    else
    {
        CString csCode, csMsg;
        if (!CAgentService::Instance().Commands(csText, nPages, aRaw, csCode, csMsg))
        {
            _Fail(out, csCode.IsEmpty() ? "provider_failed" : (LPCSTR)_UnicodeToUtf8(csCode),
                  csMsg.IsEmpty() ? CString(AGENT_TXT(L"智能命令解析失败。", L"Smart-command parsing failed.")) : csMsg);
            return false;
        }
    }

    CString csSummary;
    CString csResult;
    bool bCloseAfter = false;

    CString csExecErr;
    const bool bDone = AgentUiDispatch::Run([&](CString& e) -> bool
    {
        CPDFAgentCmdParser parser;
        if (!parser.Parse(aRaw))
        {
            e = parser.m_csErroMsg;
            if (e.IsEmpty())
                e = AGENT_TXT(L"没有听懂或暂不支持该文档操作。",
                              L"The instruction was not understood or the document operation is not supported.");
            return false;
        }

        csSummary = parser.GetAllFormatCmds();
        const BOOL bOk = parser.DoJob();
        csResult = parser.m_csResultMsg;
        bCloseAfter = (parser.m_bCloseAfterJob != FALSE);

        if (!bOk)
        {
            e = csResult;
            if (e.IsEmpty())
                e = AGENT_TXT(L"文档操作执行失败。", L"The document operation failed.");
            return false;
        }
        return true;
    }, csExecErr);

    if (!bDone)
    {
        _Fail(out, "doc_command_failed", csExecErr);
        return false;
    }

    out.ok = true;
    if (!csSummary.IsEmpty())
        out.data["commands"] = (LPCSTR)_UnicodeToUtf8(csSummary);
    if (!csResult.IsEmpty())
        out.data["result"] = (LPCSTR)_UnicodeToUtf8(csResult);
    if (bCloseAfter)
        out.data["closeAfter"] = true;

    out.summary = !csResult.IsEmpty() ? csResult : csSummary;
    if (out.summary.IsEmpty())
        out.summary = AGENT_TXT(L"文档操作已执行。", L"The document operation was executed.");
    return true;
}

} 

namespace
{
class CDocCommandTool : public IAgentTool
{
public:
    LPCSTR Name() const override { return "doc_command"; }
    int Ring() const override { return 2; }
    bool RunsOnUiThread() const override { return false; }
    bool NeedsConfirm() const override { return true; }
    bool Reversible() const override { return false; }

    bool Validate(const Json::Value& args, CString& err) const override
    {
        if (AgentExportUtil::JsStr(args, "text").IsEmpty())
        {
            err = AGENT_TXT(L"doc_command 需要 text。", L"doc_command requires text.");
            return false;
        }
        return true;
    }

    bool Execute(const Json::Value& args, AgentToolResult& out) override
    {
        return AgentDocCommand::Run(args, out);
    }
};
}

IAgentTool* CreateDocCommandTool()
{
    return new CDocCommandTool();
}
