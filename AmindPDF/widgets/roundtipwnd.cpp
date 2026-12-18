#include "pch.h"
#include "roundtipwnd.h"
#include "../SkinMgr/SkinMgr.h"

#include <cmath>

IMPLEMENT_DYNAMIC(CRoundTipWnd, CWnd)

CRoundTipWnd::CRoundTipWnd()
{
	m_nRadius = 10;
	m_nTipWidth = 20;
	m_nTipHeight = 10;
	m_bTopTip = TRUE;
	m_bUseSkinColor = TRUE;
	CSkinMgr* pSkin = CSkinMgr::Get();
	m_clrBk = pSkin->m_clrMenuBgNormal.ToCOLORREF();
	m_clrBorder = pSkin->m_clrDlgBlockBorder.ToCOLORREF();

	
	m_nShadowSize = 8;
	m_nShadowAlpha = 180;
	m_bCenterAnchor = TRUE;
	
}

CRoundTipWnd::~CRoundTipWnd()
{
}

BEGIN_MESSAGE_MAP(CRoundTipWnd, CWnd)
	ON_WM_PAINT()
	ON_WM_ERASEBKGND()
	ON_MESSAGE(WM_AMD_THEME_CHANGED, &CRoundTipWnd::OnThemeChanged)
END_MESSAGE_MAP()
LRESULT CRoundTipWnd::OnThemeChanged(WPARAM, LPARAM)
{
	if (m_bUseSkinColor) {
		CSkinMgr* pSkin = CSkinMgr::Get();
		m_clrBk = pSkin->m_clrMenuBgNormal.ToCOLORREF();
		m_clrBorder = pSkin->m_clrDlgBlockBorder.ToCOLORREF();
		Invalidate();
	}
	return 0;
}

BOOL CRoundTipWnd::Create(CWnd* pParentWnd, const CRect& rcTarget,
	BOOL bTopTip, BOOL bCenterAnchor, int nRadius, int nTipHeight)
{
	m_rcTarget = rcTarget;
	m_bTopTip = bTopTip;
	m_nRadius = nRadius;
	m_nTipWidth = rcTarget.Width();
	m_nTipHeight = nTipHeight;
	m_bCenterAnchor = bCenterAnchor;

	
	DWORD dwStyle = WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS;
	DWORD dwExStyle = WS_EX_LAYERED | WS_EX_TRANSPARENT;

	int w = 0;
	int h = 0;
	CalcSize(w, h);
	CRect rc(0, 0, w, h);

	

	if (!CWnd::Create(NULL, NULL, dwStyle, rc, pParentWnd, 0))
		return FALSE;

	SetLayeredWindowAttributes(0, 255, LWA_ALPHA);
	UpdateWindowRegion();
	return TRUE;
}

int CRoundTipWnd::GetTipCenterX()
{
	CPoint ptCenter = m_rcTarget.CenterPoint();
	ScreenToClient(&ptCenter);
	return ptCenter.x;
}

void CRoundTipWnd::UpdateWindowRegion()
{
	CRect rc;
	GetClientRect(&rc);
	int w = rc.Width();
	int h = rc.Height();

	
	CRgn rgnMain;
	int yTop = m_bTopTip ? m_nTipHeight : 0;
	int yBottom = h - (m_bTopTip ? 0 : m_nTipHeight);
	rgnMain.CreateRoundRectRgn(0, yTop, w, yBottom, m_nRadius, m_nRadius);

	if (!m_rcTarget.IsRectEmpty()) {
		
		POINT pts[3];
		int cx = m_rcTarget.left;
		
		if (m_bCenterAnchor) {
			cx = w / 2 - m_nTipWidth / 2;
		}
		if (m_bTopTip)
		{
			pts[0] = { cx, m_nTipHeight };
			pts[1] = { cx + m_nTipWidth, m_nTipHeight };
			pts[2] = { cx, 0 };
		}
		else
		{
			pts[0] = { cx, h - m_nTipHeight };
			pts[1] = { cx + m_nTipWidth, h - m_nTipHeight };
			pts[2] = { cx, h };
		}

		CRgn rgnTip;
		rgnTip.CreatePolygonRgn(pts, 3, ALTERNATE);

		CRgn rgnFinal;
		rgnFinal.CreateRectRgn(0, 0, 0, 0);
		rgnFinal.CombineRgn(&rgnMain, &rgnTip, RGN_OR);

		SetWindowRgn(rgnFinal, TRUE);
	}
	else {
		SetWindowRgn(rgnMain, TRUE);
	}
	
}


void CRoundTipWnd::DrawShadow(CDC* pDC, CRect rcWnd)
{
	if (m_nShadowSize <= 0) return;

	int shadow = m_nShadowSize;
	BYTE a = m_nShadowAlpha;

	
	for (int i = shadow; i > 0; --i)
	{
		float f = (float)i / shadow;
		BYTE alpha = (BYTE)(a * f * f);

		CRgn rgn;
		rgn.CreateRoundRectRgn(
			shadow - i, shadow - i,
			rcWnd.right - shadow + i, rcWnd.bottom - shadow + i,
			m_nRadius + i, m_nRadius + i
		);

		LOGBRUSH lb = { BS_SOLID, RGB(0,0,0), 0 };
		CPen pen(PS_GEOMETRIC | PS_INSIDEFRAME, 1, &lb);
		pDC->SelectObject(&pen);

		pDC->SetBkColor(RGB(0, 0, 0));
		pDC->SetTextColor(RGB(0, 0, 0));

		pDC->SelectClipRgn(&rgn);
		pDC->SetPixelV(0, 0, RGB(0, 0, 0)); 
		pDC->SelectClipRgn(NULL);
	}
}

void CRoundTipWnd::OnPaint()
{
	CPaintDC dc(this);
	CRect rc;
	GetClientRect(&rc);

	CDC memDC;
	CBitmap memBmp;
	memDC.CreateCompatibleDC(&dc);
	memBmp.CreateCompatibleBitmap(&dc, rc.Width(), rc.Height());
	memDC.SelectObject(&memBmp);
	memDC.FillSolidRect(rc, RGB(255, 255, 255));

	
	DrawShadow(&memDC, rc);

	
	int yTop = m_bTopTip ? m_nTipHeight : 0;
	int yBottom = rc.bottom - (m_bTopTip ? 0 : m_nTipHeight);

	
	memDC.FillSolidRect(0, yTop, rc.right, yBottom - yTop, m_clrBk);

	
	CPen pen(PS_SOLID, 1, m_clrBorder);
	memDC.SelectObject(&pen);
	memDC.SelectStockObject(NULL_BRUSH);

	memDC.RoundRect(0, yTop, rc.right, yBottom, m_nRadius, m_nRadius);

	
	int cx = GetTipCenterX();
	int hw = m_nTipWidth / 2;
	memDC.MoveTo(cx - hw, yTop);
	memDC.LineTo(cx, m_bTopTip ? 0 : rc.bottom);
	memDC.LineTo(cx + hw, yTop);

	Paint(&memDC);
	
	dc.BitBlt(0, 0, rc.Width(), rc.Height(), &memDC, 0, 0, SRCCOPY);
}

BOOL CRoundTipWnd::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;
}