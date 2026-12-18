#pragma once
#include "../AmdEdt_Widgets.h"
#include "../resource.h"
#include "../dlg_widgets.h"
#include "../AmdEdtLoginDlg.h"

class CAmdEdt_AttachmentItem;
class CAddDescDlg : public CDialogEx
{
public:
	CAddDescDlg(CAmdEdt_AttachmentItem* pItem, CWnd* pParent = nullptr);   
	virtual ~CAddDescDlg();

	enum { IDD = IDD_ATTACH_DESC};

	virtual void DoDataExchange(CDataExchange* pDX);
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	virtual void OnCancel();
	CString m_csDesc;
	CRect m_rcShow;
protected:
	afx_msg void OnDestroy();
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
	afx_msg void OnPaint();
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
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	DECLARE_MESSAGE_MAP()

	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	void InitTitleBar();
protected:
	CAmdEdt_AttachmentItem* m_pItem;
	
	int m_nTitleHeight;
	int m_nFrameWidth;
	BOOL m_bNCHovering;
	BOOL m_bNCTracking;
	BOOL m_bNcLBtnDown;
	CRgn m_Rgn;
	HBRUSH m_hBgBrush;
	HBRUSH m_hViewBgBrush;
	CFont m_fontItemTitle;
	CFont m_fontTitleBar;
	CFont m_fontBgTitle;
	CRect m_rcCloseBtn;
	BOOL m_bHoverCloseBtn;
	BOOL m_bHoveringEdit;

	CAmdEdt_LoginButton m_btnOK;
	CAmdEdt_LoginButton m_btnCancel;
	CAmdEdt_Edit m_edtDesc;
	
};