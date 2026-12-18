#pragma once

class CAmindPDFDoc;
class iAmdEdt_Document;
class CAmdEdt_TextFormatGroup;
class CAmdEdt_ToolBtnGroup;
class CAmdEdt_TitleBtn;
class IPDF_ImageObject;

class CAmdEdt_ImagePropertyView : public CView
{
	DECLARE_DYNCREATE(CAmdEdt_ImagePropertyView)
public:
	CAmdEdt_ImagePropertyView();
	virtual ~CAmdEdt_ImagePropertyView();
	void SetAmdEdtDoc(CAmindPDFDoc* pDoc) { m_pAmdEdtDoc = pDoc; }
	CAmindPDFDoc* GetAmdEdtDoc() { return m_pAmdEdtDoc; }
	void CalcLayoutSize(int& width, int& height);
	CAmdEdt_TitleBtn* HitTestBtns(const CPoint& point);
	void SetDemoImgObj(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj, BOOL bReDraw);
	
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
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	
	
	afx_msg void OnRotateLeft();
	afx_msg void OnRotateRight();
	afx_msg void OnCrop();
	afx_msg void OnExport();
	afx_msg void OnReplace();
	afx_msg void OnDelete();
	afx_msg void OnEditUndo();
	afx_msg void OnEditRedo();

	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	DECLARE_MESSAGE_MAP()
protected:
	void DrawCurImageObj(HDC hDC, const CRect& dest_rect);
protected:
	CAmdEdt_ToolBtnGroup* m_pThmbnGroup;
	IPDF_PageObject* m_pImgObj;
	iAmdEdt_PageView* m_pPageView;
	CAmindPDFDoc* m_pAmdEdtDoc;
	CAmdEdt_TextFormatGroup* m_pGroup;
	CRect m_rcDemoArea;

	CAmdEdt_TitleBtn* m_pCurHoveringBtn;
	CFont m_fontTitle;
};