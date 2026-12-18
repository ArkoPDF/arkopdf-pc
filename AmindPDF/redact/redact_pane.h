#pragma once

#include "../Resource.h"
#include "../internalSDK/iAmdEdt_App.h"

class CRedactPane : public CDialogEx
{
public:
	CRedactPane(iAmdEdt_App* pApp, CWnd* pParent = NULL);
	virtual ~CRedactPane();

	enum { IDD = IDD_REDACT_PANE };

	void SetBtnCmdID(UINT uID) { m_uToolBtnID = uID; }
	void RefreshCount();

protected:
	virtual BOOL OnInitDialog();
	virtual void DoDataExchange(CDataExchange* pDX);

	afx_msg void OnApply();
	afx_msg void OnClear();
	DECLARE_MESSAGE_MAP()

private:
	iAmdEdt_App* m_pApp;
	UINT m_uToolBtnID;
};
