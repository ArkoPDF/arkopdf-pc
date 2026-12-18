#pragma once
#include "AmdEdtLoginDlg.h"
#include "dlg_widgets.h"
class CAmdEdt_TransModeDlg : public CDialogEx
{
	

public:
	CAmdEdt_TransModeDlg(CWnd* pParent = nullptr);   
	virtual ~CAmdEdt_TransModeDlg();
	enum {
		CBS_OVER = 0x00000001,
		CBS_FOCUS = 0x00000002,
		CBS_SELECTED = 0x00000004,
		CBS_TRACKING = 0x00000008
	};
	UINT m_uStatus;
	
	enum { IDD = IDD_TRANSDOCMODE};
	void SetFile(const CString& csFile, int nCount=0);
	int GetOutputMode() { return m_iOutputMode; }
	int GetTranslateLang() { return m_iLanTo; }
	int GetTransDocSessionLeft() { return m_nLeftSessions; }
	
	int GetPageFrom() const { return m_nPageFrom; }
	int GetPageTo() const { return m_nPageTo; }
public:
	virtual LRESULT DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
protected:
	
	virtual void OnOK();
	virtual void DoDataExchange(CDataExchange* pDX);    
	virtual BOOL OnInitDialog();
	virtual BOOL DestroyWindow();
	
	
	afx_msg void OnPaint();
	
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
	afx_msg LRESULT OnMouseLeave(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnMouseHover(WPARAM wParam, LPARAM lParam);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);

	afx_msg void OnRdoOnly();
	afx_msg void OnRdoCross();
	afx_msg void OnRangeEditChanged();

	DECLARE_MESSAGE_MAP()

	void CalcFileState();
	void OnMoreBtn(CPoint point);
	void OnCmbLaTo();
	void OnCmbPageSubset();
	void OnSelFile();
	void OnSelCurDoc();
protected:
	CFont m_fontEdit;
	CAmdEdt_RadioBtn m_rdoOnly;
	CAmdEdt_RadioBtn m_rdoTwo;
	CAmdEdt_LoginButton m_btnOK;

	HBRUSH m_hBg;
	CPoint m_ptLBtnDown;
	
	CString m_csTitle;
	CRect m_rcTitleBar;
	CRect m_rcCloseBtn;
	BOOL m_bHoverCloseBtn;

	CString m_csFile;
	CString m_csFileTitle;
	CString m_csSize;
	CString m_csDate;

	CRect m_rcMoreBtn;
	BOOL m_bInMoreBtn;

	CRect m_rcCmbLanTo;
	BOOL m_bInCmbLanTo;

	CRect m_rcPageFrom;
	CRect m_rcPageTo;
	BOOL m_bInPageFrom;
	BOOL m_bInPageTo;

	CRect m_rcCmbPageSubset;
	BOOL m_bInCmbPageSubset;

	CRect m_rcModeOnlyBound;
	BOOL m_bInModeOnlyBound;
	CRect m_rcModeTwoBound;
	BOOL m_bInModeTwoBound;

	
	int m_iEngine;

	int m_iLanTo;

	CTypedPtrArray<CPtrArray, IPDF_DIBitmap*> m_lsIcons;

	int m_iOutputMode;

	CStringArray m_arrKeys;
	CRect m_rcUpgradeText;
	int m_nPages;
	int m_nLeftSessions;

	







	CString m_csSessTipTmpl;
	






	CString m_csSessTipOkTmpl;

	



	BOOL m_bHasQuota;

	int m_iRangeSubset;
	int m_nPageFrom;
	int m_nPageTo;
};
