#pragma once
#include "PasswordProtectionDlg.h"
class iAmdEdt_Document;
class CDocInfoDlg;
class CDocSecurityDlg;

#define DOCPROPERTIES_MAXPAGE 16

#define WM_CHANGE_PROTECTION WM_USER+100



class CDocumentPropertiesDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CDocumentPropertiesDlg)

public:
	CDocumentPropertiesDlg(CWnd* pParent = nullptr);   
	virtual ~CDocumentPropertiesDlg();
	CRect GetTitleRect();


	enum { IDD = IDD_PROPERTIES };

	iAmdEdt_Document* m_pAmdDoc;
	CRect m_rcOpenPwdBtn;
	CRect m_rcPermBtn;
	int m_iBtnHov;
	int m_nCurSel;
protected:
	CDocInfoDlg* m_pDocInfoDlg;
	CDocSecurityDlg* m_pDocSecDlg;



	CFont m_fontItemTitle;

	
	CRect m_rcCloseBtn;
	BOOL m_bHoverCloseBtn;
	virtual void DoDataExchange(CDataExchange* pDX);    
	void InitSubDlgShow();
	void ShowSubDlg();
	void SetCurSelBtn(int iSel);
	void DrawProtectionModeBtns(Gdiplus::Graphics& g, IPDF_WindowsDevice* pWinDC);
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnPaint();
	afx_msg void OnDestroy();
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnStnClickedStaticOpenPwd();
	afx_msg void OnStnClickedStaticPermPwd();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg LRESULT OnMsgChangeProtection(WPARAM wParam, LPARAM lParam);
	void OnSize(UINT nType, int cx, int cy);
	virtual BOOL OnInitDialog();
};
