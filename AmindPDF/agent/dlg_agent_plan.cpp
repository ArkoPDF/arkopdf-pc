#include "pch.h"
#include "resource.h"
#include "dlg_agent_plan.h"

#include "providersdk/include/arkopdf/Text.h"

BEGIN_MESSAGE_MAP(CAgentPlanPreviewDlg, CDialogEx)
END_MESSAGE_MAP()

namespace
{
CString _JsStr(const Json::Value& js, LPCSTR pszKey)
{
    if (!js.isObject() || !js.isMember(pszKey) || !js[pszKey].isString())
        return CString();
    return _Utf8ToUnicode(CStringA(js[pszKey].asCString()));
}

CString _FileName(const CString& csPath)
{
    int nSep = csPath.ReverseFind(L'\\');
    const int nSep2 = csPath.ReverseFind(L'/');
    if (nSep2 > nSep) nSep = nSep2;
    return (nSep >= 0 && nSep + 1 < csPath.GetLength())
        ? csPath.Mid(nSep + 1) : csPath;
}








CString _StepTitle(const Json::Value& step)
{
    CString csTitle = _JsStr(step, "title");
    csTitle.Trim();
    if (!csTitle.IsEmpty())
        return csTitle;

    const CString csTool = _JsStr(step, "tool");
    const Json::Value& args = step["args"];
    const CString csOut = _JsStr(args, "outputPath");
    const CString csFormat = _JsStr(args, "format");
    const CString csOp = _JsStr(args, "operation");
    const CString csPages = _JsStr(args, "pages");
    CString cs;

    if (csTool == L"doc_command")
    {
        cs = _JsStr(args, "text");
    }
    else if (csTool == L"open_pdf")          cs = L"Open a document";
    else if (csTool == L"list_files")        cs = L"Scan a folder";
    else if (csTool == L"extract_fields")    cs = L"Extract document fields";
    else if (csTool == L"export_data")       cs = L"Export a data table";
    else if (csTool == L"export_document")   cs = L"Export a document";
    else if (csTool == L"export_image")      cs = L"Export page images";
    else if (csTool == L"export_archive")    cs = L"Create a ZIP archive";
    else if (csTool == L"build_report_pdf")  cs = L"Build a report PDF";
    else if (csTool == L"export_pdf")
    {
        if (csOp == L"merge")        cs = L"Merge PDFs";
        else if (csOp == L"split")   cs = L"Split a PDF";
        else if (csOp == L"compress") cs = L"Compress a PDF";
        else if (csOp == L"pdfa")    cs = L"Convert to PDF/A";
        else if (csOp == L"markdown" || csOp == L"md") cs = L"Export Markdown";
        else if (csOp == L"html")    cs = L"Export HTML";
        else if (csOp == L"text")    cs = L"Export text";
        else                         cs = L"Process a PDF";
    }
    else                                     cs = L"Run a document action";

    if (csTool != L"doc_command" && !csPages.IsEmpty() && csPages.CompareNoCase(L"all") != 0)
        cs += L": " + csPages;
    if (csTool != L"doc_command" && !csFormat.IsEmpty())
        cs += L" (" + csFormat + L")";
    if (csTool != L"doc_command" && !csOut.IsEmpty())
        cs += L" → " + _FileName(csOut);

    cs.Trim();
    if (cs.IsEmpty())
    {
        cs = L"Run a document action";
    }
    if (cs.GetLength() > 120)
        cs = cs.Left(120) + L"…";
    return cs;
}
} 

CAgentPlanPreviewDlg::CAgentPlanPreviewDlg(const Json::Value& jsPlan, CWnd* pParent)
    : CDialogEx(IDD_AGENT_PLAN, pParent), m_plan(jsPlan)
{
}

void CAgentPlanPreviewDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialogEx::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_AGENT_PLAN_LIST, m_list);
    DDX_Control(pDX, IDC_AGENT_PLAN_GOAL, m_goal);
}

BOOL CAgentPlanPreviewDlg::OnInitDialog()
{
    CDialogEx::OnInitDialog();

    CString csGoal = _JsStr(m_plan, "goal");
    csGoal.Trim();
    if (csGoal.IsEmpty())
    {
        csGoal = L"Untitled document task";
    }
    m_goal.SetWindowText(csGoal);

    m_list.SetExtendedStyle(m_list.GetExtendedStyle() |
                            LVS_EX_FULLROWSELECT);
    m_list.InsertColumn(0, L"#", LVCFMT_LEFT, 36);
    m_list.InsertColumn(1, L"Step", LVCFMT_LEFT, 360);

    const Json::Value& steps = m_plan["steps"];
    if (steps.isArray())
    {
        for (Json::ArrayIndex i = 0; i < steps.size(); ++i)
        {
            const Json::Value& step = steps[i];
            const int nItem = m_list.InsertItem((int)i, L"");
            CString csNo;
            csNo.Format(L"%d", (int)i + 1);
            m_list.SetItemText(nItem, 0, csNo);
            m_list.SetItemText(nItem, 1, _StepTitle(step));
        }
    }

    return TRUE;
}
