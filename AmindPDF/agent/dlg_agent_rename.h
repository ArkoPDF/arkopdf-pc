#pragma once

#include <afxcmn.h>

#include "ExternalModule/json/include/json/json.h"







class CAgentRenamePreviewDlg : public CDialogEx
{
public:
    enum { IDD = IDD_AGENT_RENAME };

    CAgentRenamePreviewDlg(const Json::Value& jsRenames, CWnd* pParent = NULL);

    const Json::Value& GetApproved() const { return m_approved; }

protected:
    virtual void DoDataExchange(CDataExchange* pDX);
    virtual BOOL OnInitDialog();
    virtual void OnOK();

    DECLARE_MESSAGE_MAP()

    CListCtrl m_list;
    CStatic   m_hint;
    Json::Value m_renames;
    Json::Value m_approved;
};
