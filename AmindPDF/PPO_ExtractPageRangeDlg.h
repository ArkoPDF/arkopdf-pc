#pragma once

#include "dlg_widgets.h"
#include "AmdEdtLoginDlg.h"


class CExtractPageRangeDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CExtractPageRangeDlg)

public:
	CExtractPageRangeDlg(CWnd* pParent = nullptr);   
	virtual ~CExtractPageRangeDlg();

	int m_iStartPage;
	int m_nPageCount;
	CString m_csRange;
	int m_OddEvenPages;
	CString m_csSelRange;


	enum { IDD = IDD_EXTRACTPAGES };


protected:
	CAmdEdt_LoginButton m_btnOK;
	CAmdEdt_LoginButton m_btnCancel;
	CAmdEdt_Edit m_edtPages;
	CAmdEdt_ComboBox m_cmbSubset;

	HBRUSH m_hBgBrush;
	
	int m_nTitleHeight;
	int m_nFrameWidth;
	BOOL m_bNCHovering;
	BOOL m_bNCTracking;
	BOOL m_bNcLBtnDown;

	BOOL m_bHoverCloseBtn;
	CRect m_rcCloseBtn;
	virtual void DoDataExchange(CDataExchange* pDX);    
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
	afx_msg void OnPaint();
	afx_msg void OnDestroy();
	afx_msg LRESULT OnSelchangeCombo(WPARAM wParam, LPARAM lParam);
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
