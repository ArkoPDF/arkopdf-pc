#pragma once

#include "dlg_widgets.h"
#include "AmdEdtLoginDlg.h"


class CReplacePagesDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CReplacePagesDlg)

public:
	CReplacePagesDlg(CWnd* pParent = nullptr);   
	virtual ~CReplacePagesDlg();

	int m_nOrgFrom;
	int m_nOrgTo;
	int m_nOrgCount;
	CString m_csOrgFile;

	int m_nReplaceFrom;
	int m_nReplaceTo;
	int m_nReplaceCount;
	CString m_csReplaceFile;




	enum { IDD = IDD_REPLACE };


protected:
	virtual void DoDataExchange(CDataExchange* pDX);    
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	void DrawSpinBound(CDC* pDC, CAmdEdt_Edit& edt, CAmdEdt_ImgBtn& btn);

	CAmdEdt_LoginButton m_btnOK;
	CAmdEdt_LoginButton m_btnCancel;
	CAmdEdt_Edit m_edtReplaceFrom;
	CAmdEdt_Edit m_edtReplaceTo;
	CAmdEdt_Edit m_edtSrcFrom;
	CAmdEdt_Edit m_edtSrcTo;
	CAmdEdt_Edit m_edtSrcFile;
	CAmdEdt_ImgBtn m_btnReplaceFromUp;
	CAmdEdt_ImgBtn m_btnReplaceFromDown;
	CAmdEdt_ImgBtn m_btnReplaceToUp;
	CAmdEdt_ImgBtn m_btnReplaceToDown;
	CAmdEdt_ImgBtn m_btnSrcFromUp;
	CAmdEdt_ImgBtn m_btnSrcFromDown;
	CAmdEdt_ImgBtn m_btnSrcToUp;
	CAmdEdt_ImgBtn m_btnSrcToDown;

	CAmdEdt_ImgBtn m_btnBrows;
	IPDF_DIBitmap* m_pBmpBrows;


	HBRUSH m_hBgBrush;
	
	int m_nTitleHeight;
	int m_nFrameWidth;
	BOOL m_bNCHovering;
	BOOL m_bNCTracking;
	BOOL m_bNcLBtnDown;

	BOOL m_bHoverCloseBtn;
	CRect m_rcCloseBtn;
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedButton1();
	afx_msg void OnDeltaposOrgFrom(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposOrgTo(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposReplaceFrom(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposReplaceTo(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
	afx_msg void OnPaint();
	afx_msg void OnDestroy();
	afx_msg void OnBtnReplaceFromUp();
	afx_msg void OnBtnReplaceFromDown();
	afx_msg void OnBtnReplaceToUp();
	afx_msg void OnBtnReplaceToDown();

	afx_msg void OnBtnSrcFromUp();
	afx_msg void OnBtnSrcFromDown();
	afx_msg void OnBtnSrcToUp();
	afx_msg void OnBtnSrcToDown();
	afx_msg void OnBtnBrows();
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
