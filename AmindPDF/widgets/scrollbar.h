#pragma once


class CAmdEdt_ScrollBar
{
public:
	CAmdEdt_ScrollBar(CWnd* pOwner, int nBar) { 
		m_pOwner = pOwner; m_nBar = nBar; m_nMin = 0; m_nMax = 0; m_nPage = 0; m_nPos = 0;
		m_bUseFixedThumbSize = FALSE; m_nThumbOffset = 0; m_nThumSize = 0; m_bHoveringThumb = FALSE;
		m_nThumbOffsetStore = 0; m_ptMouse = CPoint(-1, -1); m_ptLBtnDown = CPoint(-1, -1);
		m_bDragingThumbn = FALSE; m_bThumbPressed = FALSE;
	}
	~CAmdEdt_ScrollBar(){}

	void SetRect(CRect& rc) { m_rect = rc; }
	CRect GetRect() const { return m_rect; }
	void SetScrollInfo(int nMin, int nMax, int nPage);
	void GetScrollInfo(int& nMin, int& nMax, int& nPage) {
		nMin = m_nMin; nMax = m_nMax; nPage = m_nPage;
	}
	void SetScrollPos(long long nPos);
	unsigned long GetScrollPos() { return m_nPos; }

	BOOL OnLBtnDown(CPoint point);
	BOOL OnLBtnUp(CPoint point);
	BOOL OnMouseMove(UINT nFlags, CPoint point);
	BOOL OnMouseLeave(UINT nFlags, CPoint point);
	virtual void Draw(CDC* pDC);
protected:
	float CalcMapScale();
	CRect CalcThumbRect();
	
protected:
	CWnd* m_pOwner;
	int m_nBar;
	CRect m_rect;

	unsigned long m_nMin;
	unsigned long m_nMax;
	int m_nPage;
	unsigned long m_nPos;
	int m_nThumbOffset;
	int m_nThumbOffsetStore;
	int m_nThumSize;
	BOOL m_bHoveringThumb;
	CPoint m_ptLBtnDown;
	CPoint m_ptMouse;
	BOOL m_bUseFixedThumbSize;
	BOOL m_bDragingThumbn;
	BOOL m_bThumbPressed;
};