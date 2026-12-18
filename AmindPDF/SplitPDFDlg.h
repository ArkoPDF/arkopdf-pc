#pragma once
#include "AmdEdt_Widgets.h"
#include "dlg_widgets.h"
#include "AmdEdtLoginDlg.h"

#include "SplitOutputDlg.h"

class CSplitPDFDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CSplitPDFDlg)

public:
	CSplitPDFDlg(CWnd* pParent = nullptr);   
	virtual ~CSplitPDFDlg();

	BOOL m_bShowApplytoMultiple;
	BOOL m_bHasBookmark;
	int m_nSplitType;

	int m_nMaxPage;
	int m_nMaxMB;



	enum { IDD = IDD_SLPITPDF };

	CSplitOutputDlg m_outputDlg;
protected:
	CAmdEdt_Edit m_editMaxPages;
	CAmdEdt_Edit m_editMaxMB;
	CAmdEdt_RadioBtn m_rdoPages;
	CAmdEdt_RadioBtn m_rdoSize;
	CAmdEdt_RadioBtn m_rdoBM;
	CAmdEdt_ImgBtn m_btnOutput;

	CAmdEdt_ImgBtn m_btnPagesUp;
	CAmdEdt_ImgBtn m_btnPagesDown;
	CAmdEdt_ImgBtn m_btnSizeUp;
	CAmdEdt_ImgBtn m_btnSizeDown;

	CAmdEdt_LoginButton m_btnOK;
	CAmdEdt_LoginButton m_btnCancel;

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
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedButtonOutput();
	afx_msg void OnBnClickedButtonMultiple();
	afx_msg void OnDeltaposMaxPages(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposMaxMB(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnBnClickedRadioNumberofpages();
	afx_msg void OnBnClickedRadioFilsesize();
	afx_msg void OnBnClickedRadioBookmark();
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);

	afx_msg void OnPaint();
	afx_msg void OnDestroy();
	afx_msg void OnBtnPagesUp();
	afx_msg void OnBtnPagesDown();
	afx_msg void OnBtnSizeUp();
	afx_msg void OnBtnSizeDown();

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
