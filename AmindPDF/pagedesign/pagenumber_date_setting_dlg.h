#pragma once

#include "../AmdEdt_Widgets.h"
#include "../resource.h"

extern LPCWSTR g_arrDateFormatText[];
extern LPCWSTR g_arrPageNumberFormatTexts[];

class CPageNumberDateSettingDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CPageNumberDateSettingDlg)

public:
	CPageNumberDateSettingDlg(IPDF_PageDesigner* pDesigner, CWnd* pParent = nullptr);   
	virtual ~CPageNumberDateSettingDlg();

	enum { IDD = IDD_PAGENUMBER_DATE_SETTINGS};
	int m_nDateFormat;
	int m_nPageNumberFormat;
	int m_nStartPage;

	CPDE_PDNumberEdit m_edtStartPage;
protected:
	IPDF_PageDesigner* m_pDesigner;
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	virtual void OnCancel();
	afx_msg void OnDestroy();
	afx_msg void OnSelChangeDate();
	afx_msg void OnSelChangePageNumber();

	afx_msg void OnEditChange_StartPage();
	afx_msg void OnDeltaposStartPage(NMHDR* pNMHDR, LRESULT* pResult);
	DECLARE_MESSAGE_MAP()
};