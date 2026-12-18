#pragma once

#include "AmdEdtLoginDlg.h"
#include "dlg_widgets.h"


class CInsertFilesDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CInsertFilesDlg)

public:
	CInsertFilesDlg(CWnd* pParent = nullptr);   
	virtual ~CInsertFilesDlg();

	int m_nSrcPages;
	int m_nPageCount;
	CString m_csFilePath;
	int m_nLocation;
	int m_nStartInsert;

	BOOL m_bAllPage;
	CString m_csRange;
	int m_OddEvenPages;


	enum { IDD = IDD_INSERTFROMFILE };


protected:

	HBRUSH m_hBgBrush;

	CRect m_rcCloseBtn;
	BOOL m_bHoverCloseBtn;
	
	int m_nTitleHeight;
	int m_nFrameWidth;
	BOOL m_bNCHovering;
	BOOL m_bNCTracking;
	BOOL m_bNcLBtnDown;

	CAmdEdt_Edit m_edtPageRange;
	CAmdEdt_Edit m_edtPages;
	CAmdEdt_RadioBtn m_rdoAll;
	CAmdEdt_RadioBtn m_rdoPageRange;
	CAmdEdt_RadioBtn m_rdoFirstPage;
	CAmdEdt_RadioBtn m_rdoLastPage;
	CAmdEdt_RadioBtn m_rdoPages;
	CAmdEdt_ComboBox m_cmbSubset;
	CAmdEdt_ComboBox m_cmbLocation;
	CAmdEdt_LoginButton m_btnOK;
	CAmdEdt_LoginButton m_btnCancel;

	virtual void DoDataExchange(CDataExchange* pDX);    
	virtual BOOL OnInitDialog();
	virtual void OnOK();

	afx_msg LRESULT OnSelchangeCombo(WPARAM wParam, LPARAM lParam);
	afx_msg void OnAll();
	afx_msg void OnRange();
	afx_msg void OnInsertFirst();
	afx_msg void OnInsertLast();
	afx_msg void OnInsertAtPage();
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
	afx_msg void OnDestroy();
	afx_msg void OnPaint();
	DECLARE_MESSAGE_MAP()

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
	afx_msg void OnSize(UINT nType, int cx, int cy);

	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	void InitTitleBar();
};
