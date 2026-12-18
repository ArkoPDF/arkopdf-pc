#pragma once

#include "dlg_widgets.h"
#include "AmdEdtLoginDlg.h"

class iAmdEdt_Document;
class CDocSecurityDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CDocSecurityDlg)

public:
	CDocSecurityDlg(CWnd* pParent = nullptr);   
	virtual ~CDocSecurityDlg();
	void SetPermission(DWORD dwPer);


	enum { IDD = IDD_DOCSECURITY };

	iAmdEdt_Document* m_pAmdDoc;
protected:
	CAmdEdt_LoginButton m_btnChange;
	HBRUSH m_hBg;
	HBRUSH m_hBg2;
	CFont m_fontItemTitle;
	virtual void DoDataExchange(CDataExchange* pDX);    

	DECLARE_MESSAGE_MAP()
public:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnDestroy();
	afx_msg void OnButtonChange();
	afx_msg void OnSelchangeComboSecurityMethod();
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
	afx_msg void OnPaint();
	
	virtual BOOL OnInitDialog();
	CComboBox m_cmbSecMethod;

	void DrawBlockTitle(Gdiplus::Graphics& g);
	void DrawItemTitles(Gdiplus::Graphics& g);
	void DrawEditBorders(Gdiplus::Graphics& g);
};
