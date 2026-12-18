#include "pch.h"
#include "resource.h"
#include "dlg_agent_rename.h"
#include "dlgs_prompt.h"
#include "agent_text.h"

#include "providersdk/include/arkopdf/Text.h"

BEGIN_MESSAGE_MAP(CAgentRenamePreviewDlg, CDialogEx)
END_MESSAGE_MAP()

namespace
{
CString _JsStr(const Json::Value& js, LPCSTR pszKey, LPCWSTR pszDef = L"")
{
    if (!js.isObject() || !js.isMember(pszKey) || !js[pszKey].isString())
        return CString(pszDef != NULL ? pszDef : L"");
    return _Utf8ToUnicode(CStringA(js[pszKey].asCString()));
}

CString _StatusText(const CString& csStatus)
{
    if (csStatus == L"ok")
        return L"Rename";
    if (csStatus == L"unchanged")
        return L"Unchanged";
    if (csStatus == L"conflict")
        return L"Conflict";
    if (csStatus == L"duplicate")
        return L"Duplicate";
    return L"Invalid";
}
}

CAgentRenamePreviewDlg::CAgentRenamePreviewDlg(const Json::Value& jsRenames, CWnd* pParent)
    : CDialogEx(IDD_AGENT_RENAME, pParent), m_renames(jsRenames), m_approved(Json::arrayValue)
{
}

void CAgentRenamePreviewDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialogEx::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_AGENT_RENAME_LIST, m_list);
    DDX_Control(pDX, IDC_AGENT_RENAME_HINT, m_hint);
}

BOOL CAgentRenamePreviewDlg::OnInitDialog()
{
    CDialogEx::OnInitDialog();

    m_list.SetExtendedStyle(m_list.GetExtendedStyle() |
                            LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES | LVS_EX_CHECKBOXES);

    m_list.InsertColumn(0, L"Status", LVCFMT_LEFT, 60);
    m_list.InsertColumn(1, L"Original", LVCFMT_LEFT, 150);
    m_list.InsertColumn(2, L"New name", LVCFMT_LEFT, 150);
    m_list.InsertColumn(3, L"Reason", LVCFMT_LEFT, 100);

    if (m_renames.isArray())
    {
        for (Json::ArrayIndex i = 0; i < m_renames.size(); ++i)
        {
            const Json::Value& r = m_renames[i];
            const CString csStatus = _JsStr(r, "status");
            const CString csFrom = _JsStr(r, "from");
            const CString csTo = _JsStr(r, "to");
            const CString csReason = _JsStr(r, "reason");

            const int nItem = m_list.InsertItem((int)i, _StatusText(csStatus));
            m_list.SetItemText(nItem, 1, csFrom);
            m_list.SetItemText(nItem, 2, csTo);
            m_list.SetItemText(nItem, 3, csReason);
            m_list.SetItemData(nItem, (DWORD_PTR)i);

            
            m_list.SetCheck(nItem, csStatus == L"ok");
        }
    }
    return TRUE;
}

void CAgentRenamePreviewDlg::OnOK()
{
    m_approved = Json::Value(Json::arrayValue);

    const int nCount = m_list.GetItemCount();
    for (int i = 0; i < nCount; ++i)
    {
        if (!m_list.GetCheck(i))
            continue;

        const int nIndex = (int)m_list.GetItemData(i);
        if (nIndex < 0 || !m_renames.isArray() || (Json::ArrayIndex)nIndex >= m_renames.size())
            continue;

        const Json::Value& r = m_renames[(Json::ArrayIndex)nIndex];
        if (_JsStr(r, "status") == L"ok")
            m_approved.append(r);
    }

    if (m_approved.size() == 0)
    {
        CAmdEdt_PromptDlg dlg(AGENT_TXT(L"提示", L"Notice"),
                              AGENT_TXT(L"没有勾选任何文件。", L"No files selected."), this);
        dlg.DoModal();
        return;
    }

    CDialogEx::OnOK();
}
