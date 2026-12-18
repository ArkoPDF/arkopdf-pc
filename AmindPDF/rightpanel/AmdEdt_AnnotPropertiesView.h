#pragma once
#include "../floatwnd/CMyComboBox.h"
class CAmindPDFDoc;
class iAmdEdt_Document;

class CAmdEdt_TextFormatGroup;
class CAmdEdt_ToolBtnGroup;
class CAmdEdt_TitleBtn;

class CAmdEdt_AnnotPropertyView : public CView
{
	DECLARE_DYNCREATE(CAmdEdt_AnnotPropertyView)
public:
	CAmdEdt_AnnotPropertyView();
	virtual ~CAmdEdt_AnnotPropertyView();
	void SetAmdEdtDoc(CAmindPDFDoc* pDoc) { m_pAmdEdtDoc = pDoc; }
	CAmindPDFDoc* GetAmdEdtDoc() { return m_pAmdEdtDoc; }
	void CalcLayoutSize(int& width, int& height);
	void InitUI();
	void EnableCtrls();
	void SetDemoAnnot(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, BOOL bReDraw);
	
	void DrawDemoAnnot(CDC* pDC, Gdiplus::Graphics& g);
	CAmdEdt_TitleBtn* HitTestBtns(const CPoint& point, CAmdEdt_ToolBtnGroup*& pFindGroup);
public:
	virtual void OnInitialUpdate();
	virtual void OnDraw(CDC* pDC);  
	virtual BOOL PreTranslateMessage(MSG* pMsg);

	enum {
		CBS_OVER = 0x00000001,
		CBS_FOCUS = 0x00000002,
		CBS_SELECTED = 0x00000004,
		CBS_TRACKING = 0x00000008
	};
	UINT m_uStatus;
	CView* m_pLeftNavView;
	CToolTipCtrl m_TipCtrl;

	void OnThumbLineWidthChanged(int iSel);
	void OnThumbColor(COLORREF clr);
	void OnThumbFillColor(COLORREF clr);

	
protected:
	void InitLineWidth();
	void OnColorX(UINT uBtnID);
	void OnFillColorX(UINT uBtnID);
protected:
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnClose();
	afx_msg void OnDestroy();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
	afx_msg LRESULT OnMouseLeave(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnMouseHover(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnUserMsgComboSelChange(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnUserMsgComboItemOvering(WPARAM wParam, LPARAM lParam);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	
	
	afx_msg void OnColor();
	afx_msg void OnColor1();
	afx_msg void OnColor2();
	afx_msg void OnColor3();
	afx_msg void OnColor4();
	afx_msg void OnColor5();

	afx_msg void OnFillColor();
	afx_msg void OnFillColor1();
	afx_msg void OnFillColor2();
	afx_msg void OnFillColor3();
	afx_msg void OnFillColor4();
	afx_msg void OnFillColor5();

	afx_msg void OnThumbLineWidth();
	afx_msg void OnThumbColor();
	afx_msg void OnThumbFillColor();

	afx_msg void OnEditUndo();
	afx_msg void OnEditRedo();
	DECLARE_MESSAGE_MAP()
protected:

	CAmindPDFDoc* m_pAmdEdtDoc;
	CMyComboBox m_cmbLineWidth;
	CAmdEdt_ToolBtnGroup* m_pThmbnGroup;
	CAmdEdt_ToolBtnGroup* m_pStrokeClrGroup;
	CAmdEdt_ToolBtnGroup* m_pFillClrGroup;
	CRect m_rcDemoArea;
	CAmdEdt_TitleBtn* m_pCurHoveringBtn;
	CAmdEdt_ToolBtnGroup* m_pCurHoveringGroup;
	int m_iCurOveringLineItem;
	CAmdEdt_TitleBtn* m_pCurSelBtn;
	CFont m_fontLabel;
	CRect m_rcLineWidthLable;

	CRect m_rcStrokeClrLable;
	CRect m_rcFillColorLable;

	int m_nCurAnnotType;
	IPDF_Annot* m_pAnnot;
	iAmdEdt_PageView* m_pPageView;

	COLORREF m_clrStroke;
	COLORREF m_clrFill;
};