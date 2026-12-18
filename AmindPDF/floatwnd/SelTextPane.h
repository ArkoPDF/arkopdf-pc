#pragma once
#include "../resource.h"

#include "../dlg_widgets.h"
class CAmdEdt_MainToolGroup;

class CSelTextToolPane : public CWnd 
{
public:
	CSelTextToolPane(CWnd* pParent);
	~CSelTextToolPane();
	enum {
		CBS_OVER = 0x00000001,
		CBS_FOCUS = 0x00000002,
		CBS_SELECTED = 0x00000004,
		CBS_TRACKING = 0x00000008
	};
	UINT m_uStatus;
	void Init(iAmdEdt_PageView* pPageView, iAmdEdt_Tool* pTool) {
		m_pPageView = pPageView; m_pTool = pTool;
	}
	void DrawBackground(CDC* pCmpDC, CDC* pDC, const CRect& rcDest, int xSrc, int ySrc);
	void BuildBackground();
	void CalcSize(int&w, int& h);
public:
	
		
	enum { IDD = IDD_SELTEXT_PANE };
	


	CToolTipCtrl m_TipCtrl;
	
	
	

	
	virtual BOOL DestroyWindow();

	virtual	BOOL PreTranslateMessage(MSG* pMsg);

	
protected:

	









	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnPaint();
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
	afx_msg LRESULT OnMouseLeave(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnMouseHover(WPARAM wParam, LPARAM lParam);
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	afx_msg LRESULT OnUserMsgComboSelChange(WPARAM wParam, LPARAM lParam);
	afx_msg void OnCbnKillfocusComboFontSize();
	afx_msg void OnStnClickedStaticTip();
	afx_msg void OnBnClickedBtnCopy();
	afx_msg void OnBnClickedBtnHilight();
	afx_msg void OnBnClickedBtnUnderline();
	afx_msg void OnBnClickedBtnStrikeout();
	afx_msg void OnBnClickedBtnSquiggly();
	afx_msg void OnBnClickedBtnNote();
	afx_msg void OnBnClickedBtnLink();
	afx_msg void OnBnClickedBtnBookmark();
	afx_msg void OnCancelMode();
	afx_msg void OnActivate(UINT nState, CWnd* pWndOther, BOOL bMinimized);
	DECLARE_MESSAGE_MAP()
	void DoModeChange(int iMode);
	
	void LayoutBtns();
protected:
	HBRUSH m_hBgBr;
	CBitmap* m_pBackGround;


	iAmdEdt_Tool* m_pTool;
	iAmdEdt_PageView* m_pPageView;




	CPoint m_ptLbtnDown;







	int m_iMode;
	CTypedPtrArray<CPtrArray, IPDF_DIBitmap*> m_arrBtnBmps;
	CTypedPtrArray<CPtrArray, CRect*> m_arrBtnRect;
	int m_iHovBtn;
	int m_iPressedBtn;
};