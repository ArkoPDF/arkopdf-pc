#pragma once

#include "dlg_widgets.h"
#include "AmdEdtLoginDlg.h"


class CInsertBlankPagesDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CInsertBlankPagesDlg)

public:
	CInsertBlankPagesDlg(CWnd* pParent = nullptr);   
	virtual ~CInsertBlankPagesDlg();
	int m_nCount;
	
	
	int m_nPageCount;
	int m_nPage;
	int m_nLocation;
	int m_nInsertAt;


	enum { IDD = IDD_INSERTBLANK };


protected:
	CAmdEdt_LoginButton m_btnOK;

	CAmdEdt_Edit m_edtPages;
	CAmdEdt_Edit m_edtInsertAt;
	CAmdEdt_ComboBox m_cmbLocation;
	CAmdEdt_ImgBtn m_btnUp;
	CAmdEdt_ImgBtn m_btnDown;
	HBRUSH m_hBgBrush;
	void DrawSpinBound(CDC* pDC, CAmdEdt_Edit& edt, CAmdEdt_ImgBtn& btn);
	
	int m_nTitleHeight;
	int m_nFrameWidth;
	BOOL m_bNCHovering;
	BOOL m_bNCTracking;
	BOOL m_bNcLBtnDown;
	CRgn m_Rgn;
	BOOL m_bHoverCloseBtn;
	CRect m_rcCloseBtn;
	virtual void DoDataExchange(CDataExchange* pDX);    
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	DECLARE_MESSAGE_MAP()
	afx_msg void OnDeltaposAmount(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
	afx_msg void OnPaint();
	afx_msg void OnDestroy();
	afx_msg void OnBnClickedBtnUp();
	afx_msg void OnBnClickedBtnDwon();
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
