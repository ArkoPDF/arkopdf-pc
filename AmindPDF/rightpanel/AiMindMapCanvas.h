#pragma once

#include <vector>










class CAiMindMapCanvas : public CWnd
{
public:
	
	
	struct Node
	{
		CString csId;
		CString csLabel;
		CString csParent;   
	};

	CAiMindMapCanvas();
	virtual ~CAiMindMapCanvas();

	
	
	BOOL Create(DWORD dwStyle, const RECT& rect, CWnd* pParent, UINT nID);

	
	void SetTree(const CString& csRoot, const Node* pNodes, int nCount);
	void ClearTree();
	BOOL HasTree() const { return !m_arrNodes.empty(); }

	
















	void SetPlaceholder(const CString& csText);

	









	void SetSpinPhase(int nPhase);

	



	void SetExportBaseName(const CString& csBase);

	
	void SetZoom(float fZoom);
	float GetZoom() const { return m_fZoom; }
	void ZoomIn()  { SetZoom(m_fZoom + 0.2f); }
	void ZoomOut() { SetZoom(m_fZoom - 0.2f); }
	
	void ZoomToFit();

	




	BOOL HandleWheel(UINT nFlags, short zDelta);

	
	struct LayoutNode
	{
		CString csId;
		CString csLabel;
		CString csParent;
		int     nDepth;
		int     nRow;
	};

protected:
	afx_msg int  OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnPaint();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnCaptureChanged(CWnd* pWnd);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnMouseLeave();
	afx_msg BOOL OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message);
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	DECLARE_MESSAGE_MAP()

	
	enum {
		kGX  = 200,
		kGY  = 34,
		kRW  = 168,
		kRH  = 32,
		kPad = 16,
		kRadius = 6,        
	};

	void Layout();
	void RecalcContentSize();
	void UpdateScrollbars();
	int  FindIndexById(const CString& csId) const;

	
	






	void RenderTree(Gdiplus::Graphics& g);
	
	void LayoutToolbar();
	
	void DrawToolbar(Gdiplus::Graphics& g);
	
	int  HitToolbar(CPoint pt);
	
	void DoExport();

private:
	std::vector<LayoutNode> m_arrNodes;
	CString m_csRoot;
	
	CString m_csPlaceholder;
	
	int     m_nSpinPhase;
	
	CString m_csExportBase;
	
	int     m_nHotBtn;
	
	BOOL    m_bTracking;
	
	BOOL    m_bDragging;
	
	CPoint  m_ptDragLast;
	CRect   m_rcBtnZoomIn;
	CRect   m_rcBtnZoomOut;
	CRect   m_rcBtnExport;
	int     m_nContentW;
	int     m_nContentH;
	int     m_nMaxDepth;
	int     m_nMaxRow;
	float   m_fZoom;
	int     m_nScrollX;
	int     m_nScrollY;
};
