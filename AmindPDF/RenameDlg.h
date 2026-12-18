#pragma once


#include "dlg_widgets.h"
#include "AmdEdtLoginDlg.h"


class CRenameDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CRenameDlg)

public:
	CRenameDlg(CWnd* pParent = nullptr);   
	virtual ~CRenameDlg();
	void SetNewName(const CString& csNewName) { m_csNewName = csNewName; }
	CString GetNewName() { return m_csNewName; }

#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_RENAME };
#endif
public:
	LRESULT DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	CAmdEdt_LoginButton m_btnOK;
	CAmdEdt_LoginButton m_btnCancel;
	CAmdEdt_Edit m_edtName;
	int m_nTitleHeight;
	int m_nFrameWidth;
BOOL m_bNCHovering;
BOOL m_bNCTracking;
BOOL m_bNcLBtnDown;

	CFont m_fontTitleBar;
	CRect m_rcCloseBtn;
BOOL m_bClickCloseBtn;
BOOL m_bHoverCloseBtn;
	HBRUSH m_hBgBrush;
	HBRUSH m_hBrEdit;
	virtual BOOL OnInitDialog();
	virtual void DoDataExchange(CDataExchange* pDX);    
protected:
	afx_msg void OnNcPaint();
	afx_msg void OnNcCalcSize(BOOL bCalcValidRects, NCCALCSIZE_PARAMS* lpncsp);
	afx_msg LRESULT OnNcHitTest(CPoint point);
	afx_msg BOOL OnNcActivate(BOOL bActive);
	afx_msg void OnNcLButtonDblClk(UINT nHitTest, CPoint point);
	afx_msg void OnNcLButtonDown(UINT nHitTest, CPoint point);
	afx_msg void OnNcLButtonUp(UINT nHitTest, CPoint point);
	afx_msg void OnNcRButtonUp(UINT nHitTest, CPoint point);
	afx_msg void OnNcRButtonDown(UINT nHitTest, CPoint point);
	afx_msg void OnNcMouseMove(UINT nHitTest, CPoint point);
	afx_msg void OnNcMouseHover(UINT nFlags, CPoint point);
	afx_msg void OnNcMouseLeave();
	afx_msg BOOL OnNcCreate(LPCREATESTRUCT lpCreateStruct);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	void InitTitleBar();
	
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
	afx_msg void OnDestroy();
	afx_msg void OnBnClickedOk();
	afx_msg void OnEnChangeEdit();
	DECLARE_MESSAGE_MAP()
public:
	CString m_csNewName;
	
	
};
