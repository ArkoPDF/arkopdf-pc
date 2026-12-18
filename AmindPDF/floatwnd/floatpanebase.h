#pragma once


#define SHADOW_HEIGHT 6

class CAmdEdt_FloatPaneBase : public CWnd
{
public:
	CAmdEdt_FloatPaneBase();
	virtual ~CAmdEdt_FloatPaneBase();

	enum {
		CBS_OVER = 0x00000001,
		CBS_FOCUS = 0x00000002,
		CBS_SELECTED = 0x00000004,
		CBS_TRACKING = 0x00000008
	};
	virtual void CalcSize(int& w, int& h);
	void BuildBackground();
	void CopyBackground(CDC* pParentDC);
	void CopyBackground(IPDF_DIBitmap* pBackground);
	void DrawBackground(CDC* pCmpDC, CDC* pDC, const CRect& rcDest, int xSrc, int ySrc);
protected:
	void GetRealClient(const CRect& rcClient, CRect& rect);
protected:
	UINT m_uStatus;
	BOOL m_nBlendAplah;
	CBitmap* m_pBackGround;
	
protected:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnDestroy();
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
	afx_msg LRESULT OnMouseLeave(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnMouseHover(WPARAM wParam, LPARAM lParam);

	afx_msg LRESULT OnIdleUpdateCmdUI(WPARAM wParam, LPARAM);

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
};


void _DrawShadow(IPDF_WindowsDevice* pWinDC, const CRect& rcClient, const CRect& rcRealClient);
void _DrawRoundRectange(Gdiplus::Graphics& g, float x, float y, float Width, float Height, float arcSize, Gdiplus::Color lineColor, float lineWidth, BOOL fillPath, Gdiplus::Color fillColor);
