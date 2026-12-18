#pragma once
#include "../resource.h"
#include "sign_place_draw.h"
#include "sign_place_img.h"
#include "../AmdEdt_Widgets.h"
#include "../AmdEdtLoginDlg.h"

class CPlaceSignDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CPlaceSignDlg)
public:
	CPlaceSignDlg(CWnd* pParent = nullptr);
	~CPlaceSignDlg();

	
	enum { IDD = IDD_NEWSIGNATURE};
	
	CDrawSignWnd m_wndDraw;
	CEdit m_edtInput;
	CImgSignWnd m_wndImg;
	CString m_csCurSign;




	CRect m_rcTypeBtn;
	CRect m_rcDrawBtn;
	CRect m_rcImageBtn;
	int m_iSelBtn;
	int m_iHovering;

	CAmdEdt_LoginButton m_btnOK;
	CAmdEdt_LoginButton m_btnCancel;
	CRgn m_Rgn;
protected:
	void GetCurDataSignFolder(CString& csPath);
	void GetCurDataSignFile(CString& csFile);
	int m_nTitleHeight;
	int m_nFrameWidth;
	BOOL m_bNCHovering;
	BOOL m_bNCTracking;
	BOOL m_bNcLBtnDown;
	CRect m_rcCloseBtn;
	BOOL m_bClickCloseBtn;
	BOOL m_bHoverCloseBtn;
	CFont m_fontType;
	void InitTitleBar();
protected:
	CPDE_PD_HpperLinkCtrl m_btnClear;
	virtual void DoDataExchange(CDataExchange* pDX);    
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	virtual void OnCancel();
	afx_msg void OnDestroy();
	afx_msg void OnClear();
	afx_msg void OnBtnType();
	afx_msg void OnBtnDraw();
	afx_msg void OnBtnImg();
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnPaint();
	DECLARE_MESSAGE_MAP()
public:
	virtual LRESULT DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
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
};