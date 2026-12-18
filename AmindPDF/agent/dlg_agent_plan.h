#pragma once

#include <afxcmn.h>

#include "ExternalModule/json/include/json/json.h"


class CAgentPlanPreviewDlg : public CDialogEx
{
public:
    enum { IDD = IDD_AGENT_PLAN };

    CAgentPlanPreviewDlg(const Json::Value& jsPlan, CWnd* pParent = NULL);

protected:
    virtual void DoDataExchange(CDataExchange* pDX);
    virtual BOOL OnInitDialog();

    CListCtrl m_list;
    CStatic   m_goal;
    Json::Value m_plan;

    DECLARE_MESSAGE_MAP()
};
