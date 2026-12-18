#pragma once
class CAmindPDFDoc;


class CAmdEdt_LayerView : public CView
{
	DECLARE_DYNCREATE(CAmdEdt_LayerView)
public:

	CAmdEdt_LayerView();
	virtual ~CAmdEdt_LayerView();
	void SetAmdEdtDoc(CAmindPDFDoc* pDoc) { m_pAmdEdtDoc = pDoc; }
	CAmindPDFDoc* GetAmdEdtDoc() { return m_pAmdEdtDoc; }

	enum {
		CBS_OVER = 0x00000001,
		CBS_FOCUS = 0x00000002,
		CBS_SELECTED = 0x00000004,
		CBS_TRACKING = 0x00000008
	};
	UINT m_uStatus;
	CView* m_pRightPanleView;
	CAmdEdt_NavTitleWnd* m_pTitleWnd;
	void OnReOpenPDF() {}
public:
	virtual void OnInitialUpdate();
	virtual void OnDraw(CDC* pDC);  

protected:
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnClose();
	afx_msg void OnDestroy();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
	afx_msg LRESULT OnMouseLeave(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnMouseHover(WPARAM wParam, LPARAM lParam);
	
	

	DECLARE_MESSAGE_MAP()
protected:
	CAmindPDFDoc* m_pAmdEdtDoc;
	IPDF_DIBitmap* m_pNoLayerBmp;
};