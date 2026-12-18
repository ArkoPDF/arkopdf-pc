#pragma once

class CRoundTipWnd : public CWnd
{
	DECLARE_DYNAMIC(CRoundTipWnd)

public:
	CRoundTipWnd();
	virtual ~CRoundTipWnd();

	virtual void CalcSize(int& w, int& h){}
	virtual void Paint(CDC* pDC){}
	
	BOOL Create(CWnd* pParentWnd, const CRect& rcTarget,
		BOOL bTopTip = TRUE, BOOL bCenterAnchor = FALSE, int nRadius = 10, int nTipHeight = 10);
	
	
	void SetBkColor(COLORREF clr) { m_clrBk = clr; m_bUseSkinColor = FALSE; }
	void SetBorderColor(COLORREF clr) { m_clrBorder = clr; m_bUseSkinColor = FALSE; }

	
	void SetShadow(int nShadowSize = 8, BYTE nShadowAlpha = 180)
	{
		m_nShadowSize = nShadowSize;
		m_nShadowAlpha = nShadowAlpha;
	}

protected:
	int    m_nRadius;       
	int    m_nTipWidth;     
	int    m_nTipHeight;    
	BOOL   m_bTopTip;       
	BOOL	m_bCenterAnchor;
	CRect  m_rcTarget;      
	BOOL	m_bUseSkinColor;
	COLORREF m_clrBk;       
	COLORREF m_clrBorder;   

	
	int    m_nShadowSize;   
	BYTE   m_nShadowAlpha;  

	
protected:
	void UpdateWindowRegion();
	int GetTipCenterX();
	void DrawShadow(CDC* pDC, CRect rcWnd); 

	DECLARE_MESSAGE_MAP()
	afx_msg void OnPaint();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg LRESULT OnThemeChanged(WPARAM wParam, LPARAM lParam);
};

