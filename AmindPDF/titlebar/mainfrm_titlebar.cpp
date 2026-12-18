#include "pch.h"
#include "../AmindPDF.h"
#include "../MainFrm.h"
#include "mainfrm_titlebtns.h"
#include "mainfrm_titletabbar.h"

#include <GdiPlus.h>
#include "../AmindPDFDoc.h"
#include "../Amd_Language.h"
#include "../resource.h"
#include "../toolpane/maintoolpane_btns.h"
#include "../ui_style.h"
#include "../SkinMgr/SkinMgr.h"
#include "../widgets/menu.h"
#include "../Plugin/plugin_ui.h"            
#include "../internalSDK/iAmdEdt_UiEntry.h" 
#include "../toolpane/floatbars.h"          
#include "../redact/redact_theme.h"         
#include "../optimizer/opt_theme.h"         
#include "../rightpanel/aipanel/AiPanelTheme.h" 
#include "../scanner/scan_theme.h"          









namespace {











const int kPaneW = 400;
const int kPaneH = 640;
const int kTileX = 24;
const int kTileY = 140;
const int kTileW = 76;
const int kTileGap = 16;
const int kCircleD = 60;
const int kModeX = 24;
const int kModeY = 60;
const int kModeW = 352;
const int kModeH = 52;
const int kFollowY = 516;
const int kRestoreY = 566;





static Gdiplus::Color HueToColor(int nHue)
{
	nHue = ((nHue % 360) + 360) % 360;
	int nSector = nHue / 60;
	int nF = nHue % 60;
	int nQ = 255 * (60 - nF) / 60;
	int nT = 255 * nF / 60;
	switch (nSector) {
	case 0: return Gdiplus::Color(255, 255, nT, 0);
	case 1: return Gdiplus::Color(255, nQ, 255, 0);
	case 2: return Gdiplus::Color(255, 0, 255, nT);
	case 3: return Gdiplus::Color(255, 0, nQ, 255);
	case 4: return Gdiplus::Color(255, nT, 0, 255);
	default: return Gdiplus::Color(255, 255, 0, nQ);
	}
}

static int ColorToHue(Gdiplus::Color clr)
{
	int r = clr.GetR(), g = clr.GetG(), b = clr.GetB();
	int nMax = max(r, max(g, b));
	int nMin = min(r, min(g, b));
	int nDelta = nMax - nMin;
	if (nDelta == 0) return 0;
	float h;
	if (nMax == r) h = 60.0f * (float)(g - b) / (float)nDelta;
	else if (nMax == g) h = 60.0f * ((float)(b - r) / (float)nDelta + 2.0f);
	else h = 60.0f * ((float)(r - g) / (float)nDelta + 4.0f);
	if (h < 0) h += 360.0f;
	int n = (int)(h + 0.5f);
	return n % 360;
}

static void _DrawCheck(Gdiplus::Graphics& g, float cx, float cy, Gdiplus::Color clr, float fScale = 1.0f)
{
	Gdiplus::Pen pen(clr, 2.0f * fScale);
	pen.SetStartCap(Gdiplus::LineCapRound);
	pen.SetEndCap(Gdiplus::LineCapRound);
	g.DrawLine(&pen, cx - 5 * fScale, cy, cx - 1 * fScale, cy + 4 * fScale);
	g.DrawLine(&pen, cx - 1 * fScale, cy + 4 * fScale, cx + 6 * fScale, cy - 4 * fScale);
}

static void _DrawSun(Gdiplus::Graphics& g, float cx, float cy, Gdiplus::Color clr)
{
	Gdiplus::Pen pen(clr, 1.4f);
	g.DrawEllipse(&pen, cx - 3.2f, cy - 3.2f, 6.4f, 6.4f);
	for (int i = 0; i < 8; ++i) {
		float a = (float)i * 3.1415926f / 4.0f;
		float x1 = cx + cosf(a) * 5.5f, y1 = cy + sinf(a) * 5.5f;
		float x2 = cx + cosf(a) * 7.5f, y2 = cy + sinf(a) * 7.5f;
		g.DrawLine(&pen, x1, y1, x2, y2);
	}
}

static void _DrawMoon(Gdiplus::Graphics& g, float cx, float cy, Gdiplus::Color clr, Gdiplus::Color bg)
{
	Gdiplus::SolidBrush br(clr);
	g.FillEllipse(&br, cx - 5.5f, cy - 5.5f, 11.0f, 11.0f);
	Gdiplus::SolidBrush cut(bg);
	g.FillEllipse(&cut, cx - 2.0f, cy - 7.5f, 11.0f, 11.0f);
}

static void _DrawMonitor(Gdiplus::Graphics& g, float cx, float cy, Gdiplus::Color clr)
{
	Gdiplus::Pen pen(clr, 1.4f);
	g.DrawRectangle(&pen, cx - 7.0f, cy - 6.0f, 14.0f, 9.0f);
	g.DrawLine(&pen, cx, cy + 3.0f, cx, cy + 6.5f);
	g.DrawLine(&pen, cx - 4.0f, cy + 6.5f, cx + 4.0f, cy + 6.5f);
}

static void _DrawPencil(Gdiplus::Graphics& g, float cx, float cy)
{
	Gdiplus::Pen body(Gdiplus::Color(255, 32, 33, 36), 4.2f);
	body.SetStartCap(Gdiplus::LineCapRound);
	body.SetEndCap(Gdiplus::LineCapRound);
	g.DrawLine(&body, cx - 9.0f, cy + 9.0f, cx + 9.0f, cy - 9.0f);
	Gdiplus::PointF tip[3] = {
		Gdiplus::PointF(cx - 13.0f, cy + 13.0f),
		Gdiplus::PointF(cx - 9.0f, cy + 9.0f),
		Gdiplus::PointF(cx - 12.5f, cy + 7.5f)
	};
	Gdiplus::SolidBrush br(Gdiplus::Color(255, 32, 33, 36));
	g.FillPolygon(&br, tip, 3);
}

class CAppearancePane;
class CCustomColorPane;

class CAppearancePane : public CWnd
{
public:
	CAppearancePane() : m_nHoverSwatch(-1), m_bHoverRestore(FALSE), m_bHoverClose(FALSE), m_pColorPane(NULL), m_bOpeningColorPane(FALSE) {}
	~CAppearancePane() {}
	BOOL CreateAt(CWnd* pParent, CPoint pt);
	void CloseColorPane();
	void ClearColorPane(CCustomColorPane* p) {
		if (m_pColorPane == p) {
			m_pColorPane = NULL;
			if (::IsWindow(GetSafeHwnd())) SetForegroundWindow();
		}
	}

protected:
	afx_msg void OnPaint();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnActivate(UINT nState, CWnd* pWndOther, BOOL bMinimized);
	afx_msg void OnDestroy();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC) { return TRUE; }
	afx_msg void PostNcDestroy();
	afx_msg LRESULT OnThemeChanged(WPARAM, LPARAM);
	DECLARE_MESSAGE_MAP()

private:
	CRect TileRect(int i) const;
	CRect ModeRect() const;
	CRect FollowRect() const;
	CRect RestoreRect() const;
	CRect CloseRect() const;
	int HitTile(CPoint pt) const;
	int HitMode(CPoint pt) const;
	void OpenColorPane();

	int m_nHoverSwatch;
	BOOL m_bHoverRestore;
	BOOL m_bHoverClose;
	CCustomColorPane* m_pColorPane;
	BOOL m_bOpeningColorPane;
};

class CCustomColorPane : public CWnd
{
public:
	CCustomColorPane(CAppearancePane* pOwner)
		: m_pOwner(pOwner), m_nHue(120), m_bDragging(FALSE), m_bHoverClose(FALSE) {}
	BOOL CreateAt(CWnd* pParent, CPoint pt);

protected:
	afx_msg void OnPaint();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC) { return TRUE; }
	afx_msg void PostNcDestroy();
	afx_msg LRESULT OnThemeChanged(WPARAM, LPARAM);
	DECLARE_MESSAGE_MAP()

private:
	CRect HueRect() const { return CRect(20, 88, 317, 98); }
	CRect CloseRect() const { return CRect(306, 10, 326, 30); }
	void SetHueFromX(int x);

	CAppearancePane* m_pOwner;
	int m_nHue;
	BOOL m_bDragging;
	BOOL m_bHoverClose;
};

BEGIN_MESSAGE_MAP(CAppearancePane, CWnd)
	ON_WM_PAINT()
	ON_WM_LBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_WM_KEYDOWN()
	ON_WM_ACTIVATE()
	ON_WM_DESTROY()
	ON_WM_ERASEBKGND()
	ON_MESSAGE(WM_AMD_THEME_CHANGED, &CAppearancePane::OnThemeChanged)
END_MESSAGE_MAP()

BEGIN_MESSAGE_MAP(CCustomColorPane, CWnd)
	ON_WM_PAINT()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_WM_ERASEBKGND()
	ON_MESSAGE(WM_AMD_THEME_CHANGED, &CCustomColorPane::OnThemeChanged)
END_MESSAGE_MAP()



CRect CAppearancePane::TileRect(int i) const
{
	const int col = i % 4;
	const int row = i / 4;
	const int x = kTileX + col * (kTileW + kTileGap);
	const int y = kTileY + row * (kTileW + kTileGap);
	return CRect(x, y, x + kTileW, y + kTileW);
}
CRect CAppearancePane::ModeRect() const { return CRect(kModeX, kModeY, kModeX + kModeW, kModeY + kModeH); }
CRect CAppearancePane::FollowRect() const { return CRect(336, kFollowY, 376, kFollowY + 22); }
CRect CAppearancePane::RestoreRect() const { return CRect(110, kRestoreY, 290, kRestoreY + 34); }
CRect CAppearancePane::CloseRect() const { return CRect(352, 12, 388, 48); }

int CAppearancePane::HitTile(CPoint pt) const
{
	for (int i = 0; i < 16; ++i) {
		if (TileRect(i).PtInRect(pt)) return i;
	}
	return -1;
}
int CAppearancePane::HitMode(CPoint pt) const
{
	CRect rc = ModeRect();
	if (!rc.PtInRect(pt)) return -1;
	int nInner = kModeW - 8;
	int i = (pt.x - rc.left - 4) * 3 / nInner;
	if (i < 0) i = 0;
	if (i > 2) i = 2;
	return i;
}

BOOL CAppearancePane::CreateAt(CWnd* pParent, CPoint pt)
{
	CRect rcWork;
	::SystemParametersInfo(SPI_GETWORKAREA, 0, &rcWork, 0);
	int x = pt.x + 8;
	int y = pt.y + 8;
	if (x + kPaneW > rcWork.right - 8) x = rcWork.right - kPaneW - 8;
	if (y + kPaneH > rcWork.bottom - 8) y = rcWork.bottom - kPaneH - 8;
	if (x < rcWork.left + 8) x = rcWork.left + 8;
	if (y < rcWork.top + 8) y = rcWork.top + 8;

	LPCTSTR cls = AfxRegisterWndClass(CS_HREDRAW | CS_VREDRAW,
		::LoadCursor(NULL, IDC_ARROW), NULL, NULL);
	if (!CreateEx(WS_EX_TOOLWINDOW | WS_EX_TOPMOST, cls, _T(""),
		WS_POPUP, CRect(x, y, x + kPaneW, y + kPaneH), pParent, 0)) {
		return FALSE;
	}
	
	
	{
		CRgn rgn;
		
		rgn.CreateRoundRectRgn(0, 0, kPaneW + 1, kPaneH + 1, 16, 16);
		SetWindowRgn(rgn, TRUE);
		rgn.Detach();
	}
	ShowWindow(SW_SHOW);
	SetForegroundWindow();
	SetFocus();
	return TRUE;
}

void CAppearancePane::CloseColorPane()
{
	if (m_pColorPane != NULL) {
		if (::IsWindow(m_pColorPane->GetSafeHwnd())) {
			m_pColorPane->DestroyWindow();
		}
		m_pColorPane = NULL;
	}
}

void CAppearancePane::OpenColorPane()
{
	CloseColorPane();
	CRect rcTile = TileRect(15);
	CPoint pt(rcTile.right + 8, rcTile.top - 40);
	ClientToScreen(&pt);
	m_bOpeningColorPane = TRUE;
	CCustomColorPane* pPane = new CCustomColorPane(this);
	if (!pPane->CreateAt(this, pt)) {
		m_bOpeningColorPane = FALSE;
		delete pPane;
		return;
	}
	m_pColorPane = pPane;
	m_bOpeningColorPane = FALSE;
}

void CAppearancePane::PostNcDestroy()
{
	CWnd::PostNcDestroy();
	delete this;
}

void CAppearancePane::OnDestroy()
{
	CloseColorPane();
	CWnd::OnDestroy();
}

LRESULT CAppearancePane::OnThemeChanged(WPARAM, LPARAM)
{
	InvalidateRect(NULL, FALSE);
	return 0;
}

void CAppearancePane::OnPaint()
{
	CPaintDC dc(this);
	CRect rcClient;
	GetClientRect(rcClient);

	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(&dc, rcClient.Width(), rcClient.Height());
	CBitmap* pOld = memDC.SelectObject(&memBmp);

	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
	g.SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAlias);

	CSkinMgr* pSkin = CSkinMgr::Get();
	
	
	const CString csTitle   = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_FR_P1_LABEL);
	const CString csLight   = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_FR_LIGHT);
	const CString csDark    = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_FR_DARK);
	const CString csDevice  = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_FR_DEVICE);
	const CString csFollow  = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_FR_FOLLOW);
	const CString csRestore = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_FR_RESTORE);
	const BOOL bDark = pSkin->IsDarkMode();
	const Gdiplus::Color accent = pSkin->GetAccentColor();
	const Gdiplus::Color clrBg = bDark ? Gdiplus::Color(255, 32, 33, 36) : Gdiplus::Color(255, 254, 247, 255);
	const Gdiplus::Color clrBorder = bDark ? Gdiplus::Color(255, 60, 64, 67) : Gdiplus::Color(255, 231, 219, 239);
	const Gdiplus::Color clrTile = bDark ? Gdiplus::Color(255, 42, 43, 46) : Gdiplus::Color(255, 242, 236, 244);
	const Gdiplus::Color clrTileHov = bDark ? Gdiplus::Color(255, 51, 53, 58) : Gdiplus::Color(255, 234, 226, 238);
	const Gdiplus::Color clrTitle = bDark ? Gdiplus::Color(255, 232, 234, 237) : Gdiplus::Color(255, 60, 64, 67);
	const Gdiplus::Color clrMuted = bDark ? Gdiplus::Color(255, 182, 186, 194) : Gdiplus::Color(255, 73, 69, 76);
	const Gdiplus::Color clrLine = bDark ? Gdiplus::Color(255, 60, 64, 67) : Gdiplus::Color(255, 240, 232, 242);
	const Gdiplus::Color clrModeBorder = bDark
		? CSkinMgr::MixColor(Gdiplus::Color(255, 60, 64, 67), accent, 0.35f)
		: Gdiplus::Color(255, 212, 187, 255);
	const Gdiplus::Color clrWhite(255, 255, 255, 255);

	
	
	{
		
		
		memDC.FillSolidRect(&rcClient, clrBg.ToCOLORREF());
		Gdiplus::SolidBrush bgBr(clrBg);
		g.FillRectangle(&bgBr, 0.0f, 0.0f,
			(Gdiplus::REAL)rcClient.Width(), (Gdiplus::REAL)rcClient.Height());
		CRect rcB(rcClient);
		rcB.DeflateRect(1, 1, 1, 1);
		CSkinMgr::DrawRoundRect(g, rcB, 14, 1, clrBorder, TRUE, clrBg);
	}

	
	CSkinMgr::DrawText(g, csTitle, 24.0f, 18.0f, clrTitle,
		pSkin->m_csFontMain, 16.0f, Gdiplus::FontStyleBold);
	{
		CRect rc = CloseRect();
		if (m_bHoverClose) {
			CRect rcHov(rc);
			rcHov.DeflateRect(2, 2);
			Gdiplus::SolidBrush brHov(clrTileHov);
			g.FillEllipse(&brHov, (float)rcHov.left, (float)rcHov.top,
				(float)rcHov.Width(), (float)rcHov.Height());
		}
		Gdiplus::Pen pen(clrMuted, 1.8f);
		g.DrawLine(&pen, (float)rc.left + 10, (float)rc.top + 10, (float)rc.right - 10, (float)rc.bottom - 10);
		g.DrawLine(&pen, (float)rc.right - 10, (float)rc.top + 10, (float)rc.left + 10, (float)rc.bottom - 10);
	}

	
	CSkinMgr::DrawRoundRect(g, ModeRect(), 26, 1, clrModeBorder, TRUE, clrBg);
	const int nSelMode = pSkin->GetThemeMode();
	const int nInnerW = kModeW - 8;
	for (int i = 0; i < 3; ++i) {
		CRect rcSeg(ModeRect().left + 4 + nInnerW * i / 3, ModeRect().top + 4,
			ModeRect().left + 4 + nInnerW * (i + 1) / 3, ModeRect().bottom - 4);
		const bool bSel = (i == nSelMode);
		if (bSel) {
			CSkinMgr::DrawRoundRect(g, rcSeg, 22, 1, accent, TRUE, accent);
		}
		Gdiplus::Color clr = bSel ? clrWhite : clrMuted;
		int cx = rcSeg.CenterPoint().x;
		int cy = rcSeg.CenterPoint().y;
		if (bSel) {
			_DrawCheck(g, (float)cx - 24.0f, (float)cy, clr, 1.0f);
		} else if (i == 0) {
			_DrawSun(g, (float)cx - 24.0f, (float)cy, clr);
		} else if (i == 1) {
			_DrawMoon(g, (float)cx - 24.0f, (float)cy, clr, clrBg);
		} else {
			_DrawMonitor(g, (float)cx - 24.0f, (float)cy, clr);
		}
		CString cs = (i == 0) ? csLight : (i == 1) ? csDark : csDevice;
		Gdiplus::RectF rf((Gdiplus::REAL)(cx - 8), (Gdiplus::REAL)(rcSeg.top),
			(Gdiplus::REAL)(rcSeg.Width() / 2 + 8), (Gdiplus::REAL)rcSeg.Height());
		CSkinMgr::DrawText(g, cs, rf, FALSE, TRUE, TRUE, clr,
			pSkin->m_csFontMain, 13.0f, Gdiplus::FontStyleRegular);
	}

	
	const int nSelTheme = pSkin->GetThemeId();
	const bool bCustom = pSkin->IsUsingCustomAccent() != FALSE;
	for (int i = 0; i < 16; ++i) {
		CRect rcTile = TileRect(i);
		CSkinMgr::DrawRoundRect(g, rcTile, 12, 1, clrBg, TRUE,
			(i == m_nHoverSwatch) ? clrTileHov : clrTile);

		const int cx = rcTile.CenterPoint().x;
		const int cy = rcTile.CenterPoint().y;
		const int r = kCircleD / 2;
		CRect rcCircle(cx - r, cy - r, cx + r, cy + r);

		bool bSel = false;
		Gdiplus::Color clrCheck = accent;
		if (i < 15) {
			int nTheme = CSkinMgr::GetPresetTheme(i);
			Gdiplus::Color top = CSkinMgr::GetThemeTop(nTheme);
			Gdiplus::Color left = CSkinMgr::GetThemeAccent(nTheme);
			Gdiplus::Color right = CSkinMgr::GetThemeRight(nTheme);
			Gdiplus::SolidBrush brTop(top), brLeft(left), brRight(right);
			g.FillPie(&brTop, rcCircle.left, rcCircle.top, rcCircle.Width(), rcCircle.Height(), 180.0f, 180.0f);
			g.FillPie(&brLeft, rcCircle.left, rcCircle.top, rcCircle.Width(), rcCircle.Height(), 90.0f, 90.0f);
			g.FillPie(&brRight, rcCircle.left, rcCircle.top, rcCircle.Width(), rcCircle.Height(), 0.0f, 90.0f);
			bSel = !bCustom && (nSelTheme == nTheme);
			clrCheck = left;
		} else {
			Gdiplus::SolidBrush br(Gdiplus::Color(255, 164, 201, 255));
			g.FillEllipse(&br, rcCircle.left, rcCircle.top, rcCircle.Width(), rcCircle.Height());
			_DrawPencil(g, (float)cx, (float)cy);
			bSel = bCustom;
			clrCheck = Gdiplus::Color(255, 106, 82, 148);
		}
		if (bSel) {
			CRect rcBadge(rcTile.right - 28, rcTile.top + 2, rcTile.right - 4, rcTile.top + 26);
			Gdiplus::SolidBrush br(clrCheck);
			g.FillEllipse(&br, rcBadge.left, rcBadge.top, rcBadge.Width(), rcBadge.Height());
			_DrawCheck(g, (float)rcBadge.CenterPoint().x, (float)rcBadge.CenterPoint().y, clrWhite, 0.9f);
		}
	}

	
	{
		Gdiplus::Pen pen(clrLine, 1.0f);
		g.DrawLine(&pen, 24.0f, (float)kFollowY - 12.0f, 376.0f, (float)kFollowY - 12.0f);
		CRect rcSw = FollowRect();
		
		
		Gdiplus::RectF rf(24.0f, (float)kFollowY + 1.0f,
		                  (float)max(40, rcSw.left - 8 - 24), 52.0f);
		CSkinMgr::DrawText(g, csFollow, rf, FALSE, FALSE, FALSE, clrTitle,
			pSkin->m_csFontMain, 10.5f, Gdiplus::FontStyleRegular, FALSE, TRUE);
		Gdiplus::Color trk = (pSkin->GetThemeMode() == CSkinMgr::ThemeDevice)
			? accent : (bDark ? Gdiplus::Color(255, 60, 64, 67) : Gdiplus::Color(255, 231, 224, 235));
		CSkinMgr::DrawRoundRect(g, rcSw, 11, 1, trk, TRUE, trk);
		Gdiplus::Color knob = (pSkin->GetThemeMode() == CSkinMgr::ThemeDevice)
			? Gdiplus::Color(255, 255, 255, 255)
			: (bDark ? Gdiplus::Color(255, 182, 186, 194) : Gdiplus::Color(255, 110, 106, 115));
		int kx = (pSkin->GetThemeMode() == CSkinMgr::ThemeDevice) ? rcSw.left + 22 : rcSw.left + 4;
		Gdiplus::SolidBrush brKnob(knob);
		g.FillEllipse(&brKnob, (float)kx, (float)rcSw.top + 4.0f, 14.0f, 14.0f);
	}

	
	{
		CRect rc = RestoreRect();
		Gdiplus::Color crHovBg = m_bHoverRestore ? clrTileHov : clrBg;
		Gdiplus::Color crHovBorder = m_bHoverRestore ? accent : clrModeBorder;
		CSkinMgr::DrawRoundRect(g, rc, 17, 1, crHovBorder, TRUE, crHovBg);
		Gdiplus::RectF rf((Gdiplus::REAL)rc.left, (Gdiplus::REAL)rc.top,
			(Gdiplus::REAL)rc.Width(), (Gdiplus::REAL)rc.Height());
		CSkinMgr::DrawText(g, csRestore, rf, TRUE, TRUE, TRUE, clrTitle,
			pSkin->m_csFontMain, 13.0f, Gdiplus::FontStyleRegular);
	}

	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	memDC.SelectObject(pOld);
	memBmp.DeleteObject();
	memDC.DeleteDC();
}

void CAppearancePane::OnLButtonDown(UINT , CPoint point)
{
	CSkinMgr* pSkin = CSkinMgr::Get();
	if (CloseRect().PtInRect(point)) {
		DestroyWindow();
		return;
	}
	if (RestoreRect().PtInRect(point)) {
		CloseColorPane();
		pSkin->RestoreDefaultAppearance(TRUE, TRUE);
		InvalidateRect(NULL, FALSE);
		return;
	}
	if (FollowRect().PtInRect(point)) {
		int nMode = (pSkin->GetThemeMode() == CSkinMgr::ThemeDevice)
			? CSkinMgr::ThemeLight : CSkinMgr::ThemeDevice;
		pSkin->ApplyTheme(pSkin->GetThemeId(), nMode, TRUE, TRUE);
		InvalidateRect(NULL, FALSE);
		return;
	}
	int nMode = HitMode(point);
	if (nMode >= 0) {
		pSkin->ApplyTheme(pSkin->GetThemeId(), nMode, TRUE, TRUE);
		InvalidateRect(NULL, FALSE);
		return;
	}
	int nTile = HitTile(point);
	if (nTile >= 0) {
		CloseColorPane();
		if (nTile < 15) {
			pSkin->SelectTheme(CSkinMgr::GetPresetTheme(nTile), TRUE, TRUE);
		} else {
			OpenColorPane();
		}
		InvalidateRect(NULL, FALSE);
	}
}

void CAppearancePane::OnMouseMove(UINT , CPoint point)
{
	int i = HitTile(point);
	BOOL bHovRestore = RestoreRect().PtInRect(point);
	BOOL bHovClose = CloseRect().PtInRect(point);
	if (i != m_nHoverSwatch || bHovRestore != m_bHoverRestore || bHovClose != m_bHoverClose) {
		m_nHoverSwatch = i;
		m_bHoverRestore = bHovRestore;
		m_bHoverClose = bHovClose;
		InvalidateRect(NULL, FALSE);
	}
}

void CAppearancePane::OnKeyDown(UINT nChar, UINT , UINT )
{
	if (nChar == VK_ESCAPE) {
		DestroyWindow();
	}
}

void CAppearancePane::OnActivate(UINT nState, CWnd* , BOOL )
{
	
	
	if (nState == WA_INACTIVE && !m_bOpeningColorPane) {
		if (m_pColorPane != NULL) CloseColorPane();
		PostMessage(WM_CLOSE);
	}
}



BOOL CCustomColorPane::CreateAt(CWnd* pParent, CPoint pt)
{
	CRect rcWork;
	::SystemParametersInfo(SPI_GETWORKAREA, 0, &rcWork, 0);
	const int w = 337, h = 158;
	int x = pt.x;
	int y = pt.y;
	if (x + w > rcWork.right - 8) x = pt.x - w - 16;
	if (y + h > rcWork.bottom - 8) y = rcWork.bottom - h - 8;
	if (x < rcWork.left + 8) x = rcWork.left + 8;
	if (y < rcWork.top + 8) y = rcWork.top + 8;

	if (CSkinMgr::Get()->IsUsingCustomAccent()) {
		m_nHue = ColorToHue(CSkinMgr::Get()->GetCustomAccent());
	} else {
		m_nHue = 120;
	}
	if (m_nHue < 0) m_nHue = 120;

	LPCTSTR cls = AfxRegisterWndClass(CS_HREDRAW | CS_VREDRAW,
		::LoadCursor(NULL, IDC_ARROW), NULL, NULL);
	if (!CreateEx(WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_NOACTIVATE, cls, _T(""),
		WS_POPUP, CRect(x, y, x + w, y + h), pParent, 0)) {
		return FALSE;
	}
	{
		CRgn rgn;
		rgn.CreateRoundRectRgn(0, 0, w + 1, h + 1, 12, 12);
		SetWindowRgn(rgn, TRUE);
		rgn.Detach();
	}
	ShowWindow(SW_SHOW);
	return TRUE;
}

void CCustomColorPane::PostNcDestroy()
{
	if (m_pOwner != NULL && ::IsWindow(m_pOwner->GetSafeHwnd())) {
		m_pOwner->ClearColorPane(this);
	}
	m_pOwner = NULL;
	CWnd::PostNcDestroy();
	delete this;
}

LRESULT CCustomColorPane::OnThemeChanged(WPARAM, LPARAM)
{
	InvalidateRect(NULL, FALSE);
	return 0;
}

void CCustomColorPane::OnPaint()
{
	CPaintDC dc(this);
	CRect rcClient;
	GetClientRect(rcClient);
	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(&dc, rcClient.Width(), rcClient.Height());
	CBitmap* pOld = memDC.SelectObject(&memBmp);
	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
	g.SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAlias);

	const BOOL bDark = CSkinMgr::Get()->IsDarkMode();
	const Gdiplus::Color clrBg = bDark ? Gdiplus::Color(255, 25, 29, 23) : Gdiplus::Color(255, 250, 253, 244);
	const Gdiplus::Color clrBorder = bDark ? Gdiplus::Color(255, 44, 48, 42) : Gdiplus::Color(255, 230, 232, 224);
	const Gdiplus::Color clrText = bDark ? Gdiplus::Color(255, 224, 228, 218) : Gdiplus::Color(255, 95, 99, 104);

	{
		memDC.FillSolidRect(&rcClient, clrBg.ToCOLORREF());
		Gdiplus::SolidBrush bgBr(clrBg);
		g.FillRectangle(&bgBr, 0.0f, 0.0f,
			(Gdiplus::REAL)rcClient.Width(), (Gdiplus::REAL)rcClient.Height());
		CRect rcB(rcClient);
		rcB.DeflateRect(1, 1, 1, 1);
		CSkinMgr::DrawRoundRect(g, rcB, 10, 1, clrBorder, TRUE, clrBg);
	}
	const CString csPicker = L"Color picker";
	CSkinMgr::DrawText(g, csPicker, 20.0f, 16.0f, clrText,
		CSkinMgr::Get()->m_csFontMain, 18.0f, Gdiplus::FontStyleRegular);

	{
		CRect rc = CloseRect();
		if (m_bHoverClose) {
			Gdiplus::Color clrBtnHov = bDark ? Gdiplus::Color(255, 44, 48, 42)
				: Gdiplus::Color(255, 232, 236, 226);
			Gdiplus::SolidBrush brHov(clrBtnHov);
			g.FillEllipse(&brHov, (float)rc.left, (float)rc.top,
				(float)rc.Width(), (float)rc.Height());
		}
		Gdiplus::Pen pen(clrText, 1.8f);
		g.DrawLine(&pen, (float)rc.left + 5, (float)rc.top + 5, (float)rc.right - 5, (float)rc.bottom - 5);
		g.DrawLine(&pen, (float)rc.right - 5, (float)rc.top + 5, (float)rc.left + 5, (float)rc.bottom - 5);
	}

	CRect rcHue = HueRect();
	for (int x = rcHue.left; x < rcHue.right; ++x) {
		int h = (x - rcHue.left) * 360 / (rcHue.Width() - 1);
		Gdiplus::SolidBrush br(HueToColor(h));
		g.FillRectangle(&br, (float)x, (float)rcHue.top, 1.0f, (float)rcHue.Height());
	}
	
	{
		Gdiplus::SolidBrush brRed(HueToColor(0));
		g.FillEllipse(&brRed, (float)rcHue.left - 5, (float)rcHue.top, 10.0f, (float)rcHue.Height());
		g.FillEllipse(&brRed, (float)rcHue.right - 5, (float)rcHue.top, 10.0f, (float)rcHue.Height());
	}

	const int cx = rcHue.left + (rcHue.Width() - 1) * m_nHue / 360;
	const int cy = rcHue.CenterPoint().y;
	Gdiplus::SolidBrush brThumb(HueToColor(m_nHue));
	g.FillEllipse(&brThumb, (float)cx - 17, (float)cy - 17, 34.0f, 34.0f);
	Gdiplus::Pen penRing(Gdiplus::Color(255, 255, 255, 255), 4.0f);
	g.DrawEllipse(&penRing, (float)cx - 17, (float)cy - 17, 34.0f, 34.0f);

	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	memDC.SelectObject(pOld);
	memBmp.DeleteObject();
	memDC.DeleteDC();
}

void CCustomColorPane::SetHueFromX(int x)
{
	CRect rc = HueRect();
	if (x < rc.left) x = rc.left;
	if (x > rc.right) x = rc.right;
	m_nHue = (x - rc.left) * 360 / (rc.Width() - 1);
	if (m_nHue < 0) m_nHue = 0;
	if (m_nHue > 359) m_nHue = 359;
	CSkinMgr::Get()->SetCustomAccent(HueToColor(m_nHue), TRUE, TRUE);
	InvalidateRect(NULL, FALSE);
}

void CCustomColorPane::OnLButtonDown(UINT , CPoint point)
{
	if (CloseRect().PtInRect(point)) {
		DestroyWindow();
		return;
	}
	if (HueRect().PtInRect(point) || (point.y >= HueRect().top - 17 && point.y <= HueRect().bottom + 17)) {
		m_bDragging = TRUE;
		SetCapture();
		SetHueFromX(point.x);
	}
}

void CCustomColorPane::OnLButtonUp(UINT , CPoint )
{
	if (m_bDragging) {
		m_bDragging = FALSE;
		ReleaseCapture();
	}
}

void CCustomColorPane::OnMouseMove(UINT , CPoint point)
{
	if (m_bDragging) SetHueFromX(point.x);
	BOOL bHov = CloseRect().PtInRect(point);
	if (bHov != m_bHoverClose) {
		m_bHoverClose = bHov;
		InvalidateRect(NULL, FALSE);
	}
}

} 

static void _ShowAppearancePane(CWnd* pOwner, CPoint pt)
{
	CAppearancePane* pPane = new CAppearancePane;
	if (!pPane->CreateAt(pOwner, pt)) {
		delete pPane;
	}
}


void CMainFrame::OnMainMenuAppearance()
{
	CPoint pt;
	::GetCursorPos(&pt);
	_ShowAppearancePane(this, pt);
}

LRESULT CMainFrame::OnThemeChanged(WPARAM , LPARAM )
{
	CSkinMgr* pSkin = CSkinMgr::Get();
	if (pSkin == NULL) {
		return 0;
	}

	
	m_wndToolPane.RefreshTheme();

	
	
	
	RelayoutToolPane();

	
	if (m_pTitleAccountToolbar) {
		for (int i = 0; i < m_pTitleAccountToolbar->GetBtnCount(); i++) {
			CAmdEdt_TitleBtn* pBtn = m_pTitleAccountToolbar->GetBtn(i);
			if (pBtn) {
				pBtn->SetHoveringBg(pSkin->m_clrTitleBarBtnHovering);
				pBtn->SetSelBgClr(pSkin->m_clrTitleBarBtnHovering);
			}
		}
	}
	if (m_pTitleSysToolbar) {
		for (int i = 0; i < m_pTitleSysToolbar->GetBtnCount(); i++) {
			CAmdEdt_TitleBtn* pBtn = m_pTitleSysToolbar->GetBtn(i);
			if (pBtn) {
				pBtn->SetHoveringBg(pSkin->m_clrTitleBarBtnHovering);
			}
		}
	}

	
	redactui::Theme::Get().Refresh();
	optui::OptTheme::Get().Refresh();
	aipanel::Theme::Get().Refresh();
	scanui::ScanTheme::Get().Refresh();

	
	theApp.ApplyTooltipTheme();

	
	SendMessageToDescendants(WM_AMD_THEME_CHANGED, 0, 0, TRUE);

	
	
	
	
	RedrawWindow(NULL, NULL,
		RDW_INVALIDATE | RDW_FRAME | RDW_ALLCHILDREN | RDW_UPDATENOW);
	return 0;
}
void CMainFrame::OnSettingChange(UINT uFlags, LPCTSTR lpszSection)
{
	CFrameWnd::OnSettingChange(uFlags, lpszSection);
	
	CSkinMgr* pSkin = CSkinMgr::Get();
	if (pSkin != NULL && pSkin->GetThemeMode() == CSkinMgr::ThemeDevice) {
		pSkin->ApplyTheme(pSkin->GetThemeId(), CSkinMgr::ThemeDevice, FALSE, TRUE);
	}
}

static void _DrawRoundRectange(Gdiplus::Graphics& g, float x, float y, float Width, float Height, float arcSize, Color lineColor, float lineWidth, BOOL bBord, BOOL bDash, BOOL fillPath, Color fillColor)
{
	
	float hew = Width / arcSize / 2;
	float heh = Height / arcSize / 2;

	
	if (fabs(hew - heh) > 10) {
		hew = heh = hew > heh ? heh : hew;
	}

	
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);


	
	GraphicsPath roundRectPath;

	
	roundRectPath.AddLine(x + hew, y, x + Width - hew, y);  
	roundRectPath.AddArc(x + Width - 2 * hew, y, 2 * hew, 2 * heh, 270, 90); 

	roundRectPath.AddLine(x + Width, y + heh, x + Width, y + Height - heh);  
	roundRectPath.AddArc(x + Width - 2 * hew, y + Height - 2 * heh, 2 * hew, 2 * heh, 0, 90); 

	roundRectPath.AddLine(x + Width - hew, y + Height, x + hew, y + Height);  
	roundRectPath.AddArc(x, y + Height - 2 * heh, 2 * hew, 2 * heh, 90, 90); 

	roundRectPath.AddLine(x, y + Height - heh, x, y + heh);  
	roundRectPath.AddArc(x, y, 2 * hew, 2 * heh, 180, 90); 


	
	if (fillPath) {
		
		SolidBrush brush(fillColor);

		
		g.FillPath(&brush, &roundRectPath);

	}

	if (bBord) {
		
		Pen pen(lineColor, lineWidth);
		
		if (bDash) {
			pen.SetDashStyle(DashStyleDash);
		}


		
		g.DrawPath(&pen, &roundRectPath);
	}

}
static CString gGetModulePath()
{
	TCHAR s_buf[MAX_PATH];
	s_buf[0] = 0x0;
	DWORD n_result = ::GetModuleFileName(NULL, s_buf, sizeof(TCHAR) * MAX_PATH);
	TCHAR	s_drive[MAX_PATH];
	s_drive[0] = 0x0;
	TCHAR s_dir[MAX_PATH];
	s_dir[0] = 0x0;
	
	_wsplitpath_s(s_buf, s_drive, MAX_PATH, s_dir, MAX_PATH, NULL, NULL, NULL, NULL);
	
	_tcscpy_s(s_buf, s_drive);
	_tcscat_s(s_buf, s_dir);
	return CString(s_buf);
}
struct _TitleBarToolbarImgCmdIDNode {
	UINT m_nCmdID;
	UINT m_nTipID;
	UINT m_nTextID;
	UINT m_nBmpID;

};

const _TitleBarToolbarImgCmdIDNode g_SysBtns[] = {
	{ID_TITLEBAR_MORESETTINGS, IDS_TITLEBAR_MORE_TIP, 0,ICON_TITLEBAR_MENU},
	{ID_TITLESYSBAR_MIN, IDS_TIP_TITLESYSBAR_MIN, 0,ICON_TITLEBAR_MINI},
	{ID_TITLESYSBAR_MAX, IDS_TIP_TITLESYSBAR_MAX, 0,ICON_TITLEBAR_MAX},
	{ID_TITLESYSBAR_CLOSE, IDS_TIP_TITLESYSBAR_CLOSE,0, ICON_TITLEBAR_CLOSE}
};
const _TitleBarToolbarImgCmdIDNode g_AccoutHelpBtns[] = {

	{ID_TITLESYSBAR_ACCOUNT, IDS_TIP_TITLESYSBAR_ACCOUT, IDS_TITLEBAR_LOGIN,ICON_TITLEBAR_USER},


};

class CAmdEdt_LogoBtn : public CAmdEdt_TitleBtn
{
public:
	CAmdEdt_LogoBtn(){}
	virtual ~CAmdEdt_LogoBtn() {}
	virtual void CalcSize(int& width, int& height, BOOL bShowTitle = TRUE)
	{
		CAmdEdt_TitleBtn::CalcSize(width, height);
		width += 8;
		height += 4;
	}
	virtual void DrawButton(Gdiplus::Graphics&  graphics, CDC* pDC, IPDF_WindowsDevice* pWindDC)
	{
		if (m_bCheck) {
			CRect rcBtn = m_rect;
			int nRadius = 8;
			GraphicsPath path;
			path.AddLine(rcBtn.left, rcBtn.bottom + 1, rcBtn.left, rcBtn.top + nRadius);
			path.AddArc(Gdiplus::Rect(rcBtn.left, rcBtn.top, nRadius, nRadius), 180, 90);
			path.AddLine(rcBtn.left + nRadius, rcBtn.top, rcBtn.right - nRadius, rcBtn.top);
			path.AddArc(Gdiplus::Rect(rcBtn.right - nRadius, rcBtn.top, nRadius, nRadius), 270, 90);
			path.AddLine(rcBtn.right, rcBtn.top + nRadius, rcBtn.right, rcBtn.bottom+1);
			path.AddLine(rcBtn.right, rcBtn.bottom + 1, rcBtn.left, rcBtn.bottom + 1);
			Gdiplus::Pen pen(Color::White, 1);
			graphics.DrawPath(&pen, &path);
			
			SolidBrush brush(m_clrBg);
			graphics.FillPath(&brush, &path);
			








			
		}
		
		
		if (!m_csText.IsEmpty() && m_bShowTitle) {
			

			

			CFont* pOldFont = pDC->SelectObject(m_pFont);
			int TitleW = 0;
			int TitleH = 0;
			GetTextSize(TitleW, TitleH);
			
			int left = m_rect.left + (m_rect.Width() - TitleW) / 2;
			int top = m_rect.top + (m_rect.Height() - TitleH) / 2 - 4;
			
			Color clr = m_clrText;
			if (m_bHovering) {
				clr = m_clrHoverText;
			}
			if (m_bCheck) {
				clr = m_clrSelText;
			}

			CRect rcDraw(left, top, left + TitleW, top + TitleH);
			COLORREF clr_old = pDC->SetTextColor(clr.ToCOLORREF());
			pDC->DrawText(m_csText, rcDraw, DT_LEFT | DT_SINGLELINE | DT_NOPREFIX | DT_NOCLIP);
			pDC->SetTextColor(clr_old);
			pDC->SelectObject(pOldFont);

		}
	}

	
};

class CAmdEdt_AccountBtn : public CAmdEdt_TitleBtn
{
public:
	CAmdEdt_AccountBtn() {}
	virtual ~CAmdEdt_AccountBtn() {}
	virtual void CalcSize(int& width, int& height, BOOL bShowTitle = TRUE)
	{
		CAmdEdt_TitleBtn::CalcSize(width, height);
		width += 8;
	
	}
	virtual void DrawButton(Gdiplus::Graphics&  graphics, CDC* pDC, IPDF_WindowsDevice* pWindDC)
	{
		
		CRect rcBg = m_rect;
		
		Color clrLine = m_bHovering ? m_clrHoveringBg : m_clrBg;
		_DrawRoundRectange(graphics, rcBg.left, rcBg.top, rcBg.Width(), rcBg.Height(),
			10, clrLine, 2, TRUE, FALSE, TRUE, clrLine);
		int left = m_nMarginH;
		IPDF_DIBitmap* pBmp = m_bHovering ? m_pHilightBmp : m_pBmp;
		if (pBmp) {
			int x = m_rect.left+m_nMarginH;
			int y = m_rect.top + (m_rect.Height() - m_pBmp->GetHeight()) / 2;
			pWindDC->SetDIBits(m_pBmp, x, y);
			left = x + m_pBmp->GetWidth();
			left += m_nIconTextSpace;
		}
		if (!m_csText.IsEmpty()) {
			

			
			CFont* pOldFont = pDC->SelectObject(m_pFont);
			int TitleW = 0;
			int TitleH = 0;
			GetTextSize(TitleW, TitleH);
			
			
			int top = m_rect.top + (m_rect.Height() - TitleH) / 2;

			Color clr = m_clrText;
			if (m_bHovering) {
				clr = m_clrHoverText;
			}
			if (m_bCheck) {
				clr = m_clrSelText;
			}

			CRect rcDraw(left, top, left + TitleW, top + TitleH);
			COLORREF clr_old = pDC->SetTextColor(clr.ToCOLORREF());
			pDC->DrawText(m_csText, rcDraw, DT_LEFT | DT_SINGLELINE | DT_NOPREFIX | DT_NOCLIP);
			pDC->SetTextColor(clr_old);
			pDC->SelectObject(pOldFont);

		}
	}
};


IPDF_DIBitmap* _gLoadBmps(const CString& csImg, int width, int height)
{

	IPDF_Document* pDoc = PDSDK_NewDocument();
	int n = pDoc->Open(csImg);
	if (n != 0) {
		PDSDK_ReleaseDocument(pDoc);
		return NULL;
	}

	
	
	
	
	
	

	
	
		IPDF_Page* pPage = pDoc->GetPage(0);
		pPage->ParseContent();

		IPDF_Matrix* pCTM = PDSDK_NewMatrix();
		pPage->GetDisplayMatrix(pCTM, 0, 0, width, height, 0);
		IPDF_DIBitmap* pBmp = PDSDK_NewDIBitmap(DIB_ARGB, width, height);
		pBmp->Clear(COLOR_ARGB_MAKE(0, 255, 255, 255));
		IPDF_RenderContext* pRender = PDSDK_NewRenderContext();
		pRender->Create(pPage, pCTM);
		RENDER_OPTION opt;
		opt.m_BackColor = COLOR_ARGB_MAKE(0, 255, 255, 255);
		opt.m_ForeColor = COLOR_ARGB_MAKE(0, 0, 0, 0);
		opt.m_ColorMode = PDSDK_RENDER_COLOR_NORMAL;
		opt.m_Flags = PDSDK_RENDER_CLEARTYPE;
		pRender->Render(pBmp, pCTM, &opt);
		

		pCTM->Release();
		pRender->Release();
		pPage->Release();

	
	pDoc->Close();
	PDSDK_ReleaseDocument(pDoc);
	return pBmp;
}
static void _ShowBtnMenu_SysMenu(void* pPrivateData, int x_screen, int y_screen) {
	if (NULL == pPrivateData) {
		return;
	}
	CMainFrame* pMFrm = (CMainFrame*)pPrivateData;
	pMFrm->ShowToolBarSysMenu(x_screen, y_screen);
}

static CString _NativeLangName(LPCWSTR lpLangName)
{
	struct { LPCWSTR en; LPCWSTR native; } map[] = {
		{ L"Arabic", L"العربية" },
		{ L"Bulgarian", L"Български" },
		{ L"Hungarian", L"Magyar" },
		{ L"Catalan", L"Català" },
		{ L"Czech", L"Čeština" },
		{ L"Chinese-Simplified", L"中文（简体）" },
		{ L"Chinese-Traditional", L"中文（繁體）" },
		{ L"Danish", L"Dansk" },
		{ L"Dutch", L"Nederlands" },
		{ L"English", L"English" },
		{ L"Estonian", L"Eesti" },
		{ L"Finnish", L"Suomi" },
		{ L"French", L"Français" },
		{ L"Galician", L"Galego" },
		{ L"German", L"Deutsch" },
		{ L"Greek", L"Ελληνικά" },
		{ L"Italian", L"Italiano" },
		{ L"Korean", L"한국어" },
		{ L"Latvian", L"Latviešu" },
		{ L"Lithuanian", L"Lietuvių" },
		{ L"Norwegian", L"Norsk" },
		{ L"Polish", L"Polski" },
		{ L"Portuguese", L"Português" },
		{ L"Portuguese_Brazilian", L"Português (Brasil)" },
		{ L"Romanian", L"Română" },
		{ L"Russian", L"Русский" },
		{ L"Slovenian", L"Slovenščina" },
		{ L"Spanish", L"Español" },
		{ L"Swedish", L"Svenska" },
		{ L"Turkish", L"Türkçe" },
		{ L"Hebrew", L"עברית" },
		{ L"Japanese", L"日本語" },
		{ L"Thai", L"ไทย" },
		{ L"Valencian", L"Valencià" },
		{ L"Ireland", L"Gaeilge" },
		{ L"Hong Kong", L"中文（香港）" },
		{ L"Serbian", L"Српски" },
		{ L"Spanish_Latin American", L"Español (Latinoamérica)" },
		{ L"Englis_Indian", L"English (India)" },
		{ L"Vietnamese", L"Tiếng Việt" },
		{ L"Malay", L"Bahasa Melayu" },
		{ L"Swiss German", L"Deutsch (Schweiz)" },
	};
	for (int i = 0; i < (int)(sizeof(map) / sizeof(map[0])); i++) {
		if (_wcsicmp(lpLangName, map[i].en) == 0) {
			return map[i].native;
		}
	}
	return lpLangName;
}

void CMainFrame::ShowToolBarSysMenu(int x_screen, int y_screen) {
	CPoint pt = CPoint(x_screen, y_screen);
	CAmdEdt_Menu m(this, IDR_MENU_MAINBTN);
	m.SetMinWidth(200);
	
	m.SetItemHeight(CSkinMgr::Get()->m_nMenuItemHeight);
	

	
	
	CAmdEdt_DropItem* pLangItem = m.FindTopLevelParentOfSubID(ID_LAN_EN);
	if (!pLangItem) {
		pLangItem = m.FindTopLevelParentOfSubID(ID_LAN_RUSSIAN);
	}
	if (pLangItem) {
		
		pLangItem->SetText(CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_FR_MENU_LANGS));
		pLangItem->RemoveAllSubItems();
		LANGID curLang = CAmdEdt_LanguageMgr::GetDefaultLanguage();
		int nLanCount = CAmdEdt_LanguageMgr::CountLanType();
		for (int i = 0; i < nLanCount; i++) {
			LANITEM lanItem;
			if (!CAmdEdt_LanguageMgr::GetLanItem(i, lanItem)) {
				continue;
			}
			CString csName = _NativeLangName(lanItem.lpLangName);
			UINT uCmd = ID_LAN_DYNAMIC_BASE + (UINT)i;
			CAmdEdt_DropItem* pItem = pLangItem->AddSubItems(csName, uCmd);
			if (!pItem) {
				continue;
			}
			BOOL bCheck = (lanItem.iLanguage == curLang);
			if (!bCheck && _wcsicmp(lanItem.lpShortName, L"en") == 0) {
				
				bCheck = (curLang == ID_LANGUAGE_DEFAULT) || (curLang == LANGUAGE_NAME_ENGLISH);
			}
			if (bCheck) {
				pItem->SetChecked(TRUE);
			}
		}
	}
		












	
	
	amdui::AppendPluginMenuItems(m, AMDUI_CTX_TITLEBAR_MORE);

	











	amdfloatbars::AppendMenuItems(m);

	
	for (int i = 0; i < m.CountItems(); ++i) {
		CAmdEdt_DropItem* pIt = m.GetItem(i);
		if (pIt == NULL) continue;
		const UINT id = pIt->GetCmdID();
		if (id == ID_MAINMENU_APPEARANCE) {
			CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_FR_MENU_APPEARANCE);
			if (!cs.IsEmpty()) pIt->SetText(cs + L"...");
		} else if (id == ID_MAINMENU_AI_CUSTOM) {
			CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_FR_MENU_AI_CUSTOM);
			if (!cs.IsEmpty()) pIt->SetText(cs);
		} else if (id == ID_MAINMENU_AI_PLUGIN) {
			CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_FR_MENU_AI_PLUGIN);
			if (!cs.IsEmpty()) pIt->SetText(cs);
		} else if (id == ID_MAINMENU_RESTORE_DEFAULT) {
			
			
			CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_FR_RESTORE);
			if (!cs.IsEmpty()) pIt->SetText(cs);
		}
	}

	UINT uCmd = m.TrackPopupMenu(TPM_CENTERALIGN | TPM_TOPALIGN | TPM_RETURNCMD,
		pt.x, pt.y, this);
	OnNcPaint();
	




	if (uCmd > 0 && !amdfloatbars::HandleMenuCommand(uCmd) && !amdui::InvokeMenuById(uCmd)) {
		CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();
		pMFrm->SendMessage(WM_COMMAND, uCmd);
	}
	
}
void CMainFrame::InitTitleBar()
{
	m_nTitleHeight = CSkinMgr::ScaleWidth(TITLE_HEIGHT);
	m_nFrameWidth = ::GetSystemMetrics(SM_CXFRAME);
	m_bNCHovering = FALSE;
	m_bNCTracking = FALSE;
	m_bNcLBtnDown = FALSE;
	CSkinMgr::Get()->LoadTitleBarIcons();
	
	m_fontTitleBar.CreateFont(26, 0, 0, 0, FW_NORMAL, FALSE, FALSE, 0,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, FONT_MAIN_USED);
	m_fontTitleBar2.CreateFont(20, 0, 0, 0, FW_NORMAL, FALSE, FALSE, 0,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, FONT_MAIN_USED);

	

	m_pTabMgr = new CAmdEdt_TabMgr;
	m_pTabMgr->SetBackWindow(this);
	m_pTabMgr->SetTabSize(300, CSkinMgr::ScaleWidth(TAB_HEIGHT));
	m_pTabMgr->SetTextFont(&m_fontTitleBar);
	m_pTabMgr->Create();

	
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	m_pTitleAccountToolbar = new CAmdEdt_ToolBtnGroup(this, FALSE);
	m_pTitleAccountToolbar->SetInnerMargin(0);
	m_pTitleAccountToolbar->SetBtnSpace(8);
	CAmdEdt_TitleBtn* pAccount = NULL;
	int nBtns = sizeof(g_AccoutHelpBtns) / sizeof(_TitleBarToolbarImgCmdIDNode);
	for (int i = 0; i < nBtns; i++) {
		CString csTitle(L"");
		CString csTip(L"");
		if (g_AccoutHelpBtns[i].m_nTipID > 0) {
			csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", g_AccoutHelpBtns[i].m_nTipID);
		}
		if (g_AccoutHelpBtns[i].m_nTextID > 0) {
		
		}


		CAmdEdt_TitleBtn* pBtn = NULL;
		if (g_AccoutHelpBtns[i].m_nCmdID == ID_TITLEBAR_BUYNOW) {
			pBtn = new CAmdEdt_AccountBtn;
			pAccount = pBtn;
			
			
			
			Color clr = pSkinMgr->GetTitleBarBtnHoveringClr();
			pBtn->SetHoveringBg(clr);
			pBtn->SetSelBgClr(clr);
			
		}
		else {
			pBtn = new CAmdEdt_TitleBtn;
		
		
			Color clr = pSkinMgr->GetTitleBarBtnHoveringClr();
			pBtn->SetHoveringBg(clr);
		}
		
		pBtn->SetTitleFont(&m_fontTitleBar2);
		if (g_AccoutHelpBtns[i].m_nCmdID == ID_TITLESYSBAR_ACCOUNT) {
			
		}
		
		
		
		pBtn->CreateButton(csTitle, csTip, CRect(0, 0, 0, 0), this, this, L"", g_AccoutHelpBtns[i].m_nCmdID);
		pBtn->SetBmps(CSkinMgr::Get()->GetTitleBarIcon(g_AccoutHelpBtns[i].m_nBmpID));
		m_pTitleAccountToolbar->AddBtn(pBtn, g_AccoutHelpBtns[i].m_nCmdID);
	}




	
	m_pTitleSysToolbar = new CAmdEdt_ToolBtnGroup(this, FALSE);
	
	m_pTitleSysToolbar->SetBtnSpace(8);
	int nSysBtns = sizeof(g_SysBtns) / sizeof(_TitleBarToolbarImgCmdIDNode);
	for (int i = 0; i < nSysBtns; i++) {
		CAmdEdt_TitleBtn* pBtn = new CAmdEdt_TitleBtn;
		
		CString csTip(L"");
		if (g_SysBtns[i].m_nTipID > 0) {
			csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", g_SysBtns[i].m_nTipID);
		}
		if (g_SysBtns[i].m_nCmdID == ID_TITLEBAR_MORESETTINGS) {
		
			pBtn->m_bShowMenuInTitleBar = TRUE;
			pBtn->SetShouMenuFunc(&_ShowBtnMenu_SysMenu);
		}
	
		pBtn->CreateButton(NULL, csTip, CRect(0, 0, 0, 0), this, this, L"", g_SysBtns[i].m_nCmdID);

		pBtn->SetBmps(CSkinMgr::Get()->GetTitleBarIcon(g_SysBtns[i].m_nBmpID));
		Color clr = CSkinMgr::Get()->GetTitleBarBtnHoveringClr();
		pBtn->SetHoveringBg(clr);
		m_pTitleSysToolbar->AddBtn(pBtn, g_SysBtns[i].m_nCmdID);
		
	}
}

void CMainFrame::UpdateAccountBtn(const CString& csUser)
{
	if (m_pTitleAccountToolbar) {
		CAmdEdt_TitleBtn* pBtn = m_pTitleAccountToolbar->GetBtnByCmdID(ID_TITLESYSBAR_ACCOUNT);
		if (pBtn) {
			int w = 0, h = 0;
			pBtn->GetTextSize(w, h);
			pBtn->SetText(csUser);

			int w2 = 0, h2 = 0;
			pBtn->GetTextSize(w2, h2);
			int dx = w2 - w;
			if (dx > 10){
				CRect rcBtn;
				pBtn->GetRect(rcBtn);
				CRect rc = m_pTitleAccountToolbar->GetRect();


				CRect rcAccount = m_pTitleAccountToolbar->GetRect();
				
				if (m_pTabMgr) {
					int nTabs = m_pTabMgr->CountTabs();
					if (nTabs > 0) {
						CRect rcTab;
						m_pTabMgr->GetTab(nTabs - 1)->GetRect(rcTab);
						if (rc.left - dx < rcTab.right) {
							m_pTitleAccountToolbar->SetVisible(FALSE);
						}
						else {
							rcBtn.right += dx;
							pBtn->SetRect(rcBtn);
							rcAccount.right += dx;
							m_pTitleAccountToolbar->SetRect(rcAccount, FALSE);
							m_pTitleAccountToolbar->Offset(-dx, 0);
							
						}
					}
					else {
						rcBtn.right += dx;
						pBtn->SetRect(rcBtn);
						rcAccount.right += dx;
						m_pTitleAccountToolbar->SetRect(rcAccount, FALSE);
						m_pTitleAccountToolbar->Offset(-dx, 0);
					}
				}
			}
			OnNcPaint();
		}
	}
}

static void _gGetIconSize(HICON hIcon, int& cx, int& cy)
{
	ICONINFO ici;
	::GetIconInfo(hIcon, &ici);
	BITMAP bm;
	::GetObject(ici.hbmColor, sizeof(BITMAP), &bm);
	cx = bm.bmWidth;
	cy = bm.bmHeight;
	::DeleteObject(ici.hbmColor);
	::DeleteObject(ici.hbmMask);
}

void CMainFrame::RepaintTitleBarIfPending()
{
	if (m_bNcPaintPending && IsWindowVisible()) {
		OnNcPaint();
	}
}

void CMainFrame::RequestNcPaint()
{
	if (!IsWindowVisible()) {
		m_bNcPaintPending = TRUE;
		return;
	}
	if (!m_bNcPaintQueued) {
		m_bNcPaintQueued = TRUE;
		PostMessage(kMsgNcPaintCoalesced);
	}
}

void CMainFrame::OnNcPaint()
{
	







	if (m_hWnd != NULL && ::GetCurrentThreadId() != ::GetWindowThreadProcessId(m_hWnd, NULL)) {
		RequestNcPaint();
		return;
	}

	










	if (!IsWindowVisible()) {
		m_bNcPaintPending = TRUE;
		return;
	}
	m_bNcPaintPending = FALSE;

	CWindowDC dc(this);
	CDC MemDC;

	
	CRect rcWindow;
	GetWindowRect(&rcWindow);
	rcWindow.OffsetRect(-rcWindow.left, -rcWindow.top);


	CRect rcClient;
	GetClientRect(&rcClient);

	
	
	
	
	{
		CRect rcWin;
		GetWindowRect(&rcWin);
		CPoint ptClient(0, 0);
		ClientToScreen(&ptClient);
		rcClient.OffsetRect(ptClient.x - rcWin.left, ptClient.y - rcWin.top);
	}
	dc.ExcludeClipRect(rcClient.left, rcClient.top,
		rcClient.right, rcClient.bottom);
	

	MemDC.CreateCompatibleDC(&dc);
	CBitmap bmp;
	bmp.CreateCompatibleBitmap(&dc, rcWindow.Width(), rcWindow.Height());
	CBitmap* pOldBmp = MemDC.SelectObject(&bmp);
	MemDC.SetBkMode(TRANSPARENT);


	Gdiplus::Graphics graphics(MemDC.GetSafeHdc());
	graphics.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	pWinDC->Attach(MemDC.GetSafeHdc());

	SolidBrush solidBrush(CSkinMgr::Get()->m_clrTitleBarBg);
	SolidBrush solidBrushBorder(CSkinMgr::Get()->m_clrMainFrmBorder); 
	RectF destRect;
	destRect.X = 0;
	destRect.Y = 0;
	destRect.Width = rcWindow.Width();
	destRect.Height = rcWindow.Height();
	graphics.FillRectangle(&solidBrush, destRect);
	
	destRect.X = 0;
	destRect.Y = rcWindow.Height() - m_nFrameWidth;
	destRect.Width = rcWindow.Width();
	destRect.Height = m_nFrameWidth;
	graphics.FillRectangle(&solidBrushBorder, destRect);
	 
	destRect.X = -1;
	destRect.Y = -1;
	destRect.Width = rcWindow.Width();
	destRect.Height = m_nFrameWidth;
	graphics.FillRectangle(&solidBrushBorder, destRect);
	
	
	
	
	
	destRect.X = -1;
	destRect.Y = -1;
	destRect.Width = (float)(rcClient.left > 0 ? rcClient.left + 1 : m_nFrameWidth);
	destRect.Height = rcWindow.Height();
	graphics.FillRectangle(&solidBrushBorder, destRect);
	
	destRect.X = rcWindow.Width()- m_nFrameWidth;
	destRect.Y = 0;
	destRect.Width = m_nFrameWidth;
	destRect.Height = rcWindow.Height();
	graphics.FillRectangle(&solidBrushBorder, destRect);

	
	Gdiplus::Pen pen_bottom(CSkinMgr::Get()->m_clrTitleBarBorder);
	int left = rcWindow.left;
	int bottom = rcWindow.top + m_nTitleHeight - 1;
	graphics.DrawLine(&pen_bottom, left, bottom, rcWindow.right, bottom);
	
	destRect.X = 0;
	destRect.Y = 0;
	destRect.Width = rcWindow.Width();
	destRect.Height = rcWindow.Height();
	Gdiplus::Color clrPen = CSkinMgr::Get()->GetMainFrmBorderClr();
	Pen pen(clrPen, 1.0f);
	Gdiplus::GraphicsPath path;
	REAL r = 10;
	path.AddArc(destRect.X, destRect.Y, r, r, 180, 90);
	path.AddArc(destRect.X+destRect.Width - r-1, destRect.Y, r, r, 270, 90); 
	path.AddArc(destRect.X + destRect.Width - r-1, destRect.Y+destRect.Height - r-1, r, r, 0, 90); 
	path.AddArc(destRect.X, destRect.Y + destRect.Height - r-1, r, r, 90, 90); 
	path.CloseFigure(); 
	graphics.DrawPath(&pen, &path);
	
























	
	IPDF_DIBitmap* pLogoBmp = CSkinMgr::Get()->GetTitleBarIcon(ICON_TITLEBAR_LOGO);
	if (pLogoBmp) {
		pWinDC->SetDIBits(pLogoBmp, m_rcIcon.left, m_rcIcon.top);
	}
	







	if (m_pTitleSysToolbar) {
		m_pTitleSysToolbar->DrawBtns(graphics, &MemDC, pWinDC);
	}
	
	
	if (m_pTabMgr) {
		m_pTabMgr->DrawTabs(&MemDC);
	}
	
	
	if (m_pTitleAccountToolbar) {
		m_pTitleAccountToolbar->DrawBtns(graphics, &MemDC, pWinDC);

		CRect rcAccount = m_pTitleAccountToolbar->GetRect();
		if (m_pTitleSysToolbar) {
			CRect rcSys = m_pTitleSysToolbar->GetRect();
			
			Gdiplus::Color clrSep = CSkinMgr::Get()->GetTitleBarSepClr();
			int w, h;
			CSkinMgr::Get()->GetTitleBarIconSize(ICON_TITLEBAR_MENU, w, h);
			int x = rcAccount.right + (rcSys.left - rcAccount.right - 1) / 2;
			int y = rcAccount.top + (rcAccount.Height() - h) / 2;
			SolidBrush br(clrSep);
			graphics.FillRectangle(&br, x, y, 1, h);
		}
	}
	dc.BitBlt(0, 0, rcWindow.Width(), rcWindow.Height(), &MemDC, 0, 0, SRCCOPY);

	pWinDC->Release();
	dc.SelectClipRgn(NULL);
	if (pOldBmp) {
		MemDC.SelectObject(pOldBmp);
	}
	bmp.DeleteObject();
	MemDC.DeleteDC();


}

void CMainFrame::OnNcCalcSize(BOOL bCalcValidRects, NCCALCSIZE_PARAMS* lpncsp)
{

	
	if (bCalcValidRects){
		CRect& rc = (CRect&)lpncsp->rgrc[0];
		rc.top += m_nTitleHeight;
									

		rc.left += m_nFrameWidth;
		rc.bottom -= m_nFrameWidth;
		rc.right -= m_nFrameWidth;

		











		if (IsZoomed()) {
			rc.left += m_nFrameWidth;
		}

	
	
	}
	
}

LRESULT CMainFrame::OnNcHitTest(CPoint point)
{
	CRect rtButton;
	CRect rcWindow;
	GetWindowRect(&rcWindow);
	CPoint pt = point;
	pt.x -= rcWindow.left;
	pt.y -= rcWindow.top;

	int iButton = HitTestTitleBtn(pt, rtButton);
	if (iButton != -1)
	{
		switch (iButton)
		{
		case ID_TITLESYSBAR_CLOSE:{
			return HTCLOSE;
		}
		break;
		case ID_TITLESYSBAR_MAX:{

			return HTMAXBUTTON;
		}
		break;
		case ID_TITLESYSBAR_MIN:{
			return HTMINBUTTON;
		}
		break;
		}
	}

	return CMDIFrameWnd::OnNcHitTest(point);
}

void CMainFrame::OnGetMinMaxInfo(MINMAXINFO* lpMMI)
{
	lpMMI->ptMinTrackSize.y = m_nTitleHeight + m_nFrameWidth;
	CMDIFrameWnd::OnGetMinMaxInfo(lpMMI);

	if (!m_bFullScreen){
		lpMMI->ptMinTrackSize = CPoint(800, 800);
	}
	else {
		lpMMI->ptMaxSize.x = m_rectFullScreenWindow.Width();
		lpMMI->ptMaxSize.y = m_rectFullScreenWindow.Height();
		lpMMI->ptMaxPosition.x = m_rectFullScreenWindow.Width();
		lpMMI->ptMaxPosition.y = m_rectFullScreenWindow.Height();
		
		lpMMI->ptMaxTrackSize.x = m_rectFullScreenWindow.Width();
		lpMMI->ptMaxTrackSize.y = m_rectFullScreenWindow.Height();
	}
	
}

BOOL CMainFrame::OnNcActivate(BOOL bActive)
{
	
	
	RequestNcPaint();
	return TRUE;
}

void CMainFrame::OnNcLButtonDblClk(UINT nHitTest, CPoint point)
{
	CRect rcWindow;
	GetWindowRect(&rcWindow);
	rcWindow.bottom = rcWindow.top + m_nTitleHeight;


	CPoint pt = point;
	CRect rtButton;
	int iButton = HitTestTitleBtn(pt, rtButton);
	if (iButton != -1)
	{
		CAmdEdt_TitleBtn* pBtn = GetTitleBtnByCmdID(iButton);
		if (pBtn) {
			pBtn->LButtonDown(point);
		}
		OnNcPaint();
		return;
	}

	if (rcWindow.PtInRect(pt))
	{
		if (IsZoomed()){
			ShowWindow(SW_RESTORE);
		}
		else{
			ShowWindow(SW_MAXIMIZE);
		}

		OnNcPaint();
		return;
	}

	OnNcPaint();
}

void CMainFrame::OnNcLButtonDown(UINT nHitTest, CPoint point)
{
	CRect rtButton;
	CRect rcWindow;
	GetWindowRect(&rcWindow);
	CPoint pt = point;
	pt.x -= rcWindow.left;
	pt.y -= rcWindow.top;

	int iButton = HitTestTitleBtn(pt, rtButton);
	if (iButton != -1){
		CAmdEdt_TitleBtn* pBtn = GetTitleBtnByCmdID(iButton);
		if (pBtn) {
			pBtn->LButtonDown(point);
		}
		OnNcPaint();
		return;
	}
	else {
		if (m_rcIcon.PtInRect(pt)) {
			this->SendMessage(WM_COMMAND, ID_TITLEBAR_HOMEPAGE);
			return;
		}
	}
	if (m_pTabMgr) {
		CRect rcTabs = m_pTabMgr->GetRect();
		if (rcTabs.PtInRect(pt)) {
			m_pTabMgr->OnClick(pt, FALSE);
			OnNcPaint();
			if (m_pTabMgr->IsPtInTabCloseBtn(pt)) {
				return;
			}

		}
	}


	if (nHitTest >= HTLEFT && nHitTest <= HTBOTTOMRIGHT || nHitTest == HTCAPTION){
		m_bNcLBtnDown = TRUE;
		CMDIFrameWnd::OnNcLButtonDown(nHitTest, point);
		return;
	}

}

void CMainFrame::OnNcLButtonUp(UINT nHitTest, CPoint point)
{

	CRect rtButton;
	CRect rcWindow;
	GetWindowRect(&rcWindow);
	CPoint pt = point;
	pt.x -= rcWindow.left;
	pt.y -= rcWindow.top;

	int iButton = HitTestTitleBtn(pt, rtButton);
	if (iButton != -1){
		switch (iButton)
		{
		case ID_TITLESYSBAR_CLOSE:
		{
			m_bNcLBtnDown = FALSE;
			SendMessage(WM_SYSCOMMAND, SC_CLOSE, 0);
		}
		break;
		case ID_TITLESYSBAR_MAX:
		{
			
			if (IsZoomed()){
				SendMessage(WM_SYSCOMMAND, SC_RESTORE, 0);
			}
			else{
				SendMessage(WM_SYSCOMMAND, SC_MAXIMIZE, 0);
			}
			m_bNcLBtnDown = FALSE;
		}
		break;
		case ID_TITLESYSBAR_MIN:
		{
			
			SendMessage(WM_SYSCOMMAND, SC_MINIMIZE, 0);
			m_bNcLBtnDown = FALSE;
		}
		break;
		default:
		{

			CAmdEdt_TitleBtn* pBtn = GetTitleBtnByCmdID(iButton);
			if (pBtn) {
				pBtn->LButtonUp(point);
			}
			OnNcPaint();
			m_bNcLBtnDown = FALSE;
		}
		break;
		}
	}
	else if(m_pTabMgr)
	{
			CRect rcTabs = m_pTabMgr->GetRect();
			if (rcTabs.PtInRect(pt)) {
				m_pTabMgr->OnClick(pt, TRUE);
				int nTabs = m_pTabMgr->CountTabs();
				if (0 == nTabs) {
					m_wndToolPane.SetCmdTargetWnd(this);
					m_wndToolPane.SetCanDraw(FALSE);
					OnHomePage();
				}
				OnNcPaint();
				m_bNcLBtnDown = FALSE;
				return;
			}
	}
	else {
		m_bNcLBtnDown = FALSE;
		CMDIFrameWnd::OnNcLButtonUp(nHitTest, point);
	}
	
}
void CMainFrame::OnNcRButtonDown(UINT nHitTest, CPoint point)
{
	CRect rtButton;
	CRect rcWindow;
	GetWindowRect(&rcWindow);
	CPoint pt = point;
	pt.x -= rcWindow.left;
	pt.y -= rcWindow.top;
	if (m_pTabMgr)
	{
		
		CRect rcTabs = m_pTabMgr->GetRect();
		if (rcTabs.PtInRect(pt)) {
			m_pTabMgr->OnRClick(pt);

			return;
		}
	}
	CMDIFrameWnd::OnNcRButtonDown(nHitTest, point);
}
void CMainFrame::OnNcRButtonUp(UINT nHitTest, CPoint point)
{
	CMDIFrameWnd::OnNcRButtonUp(nHitTest, point);
}
void CMainFrame::OnNcMouseMove(UINT nHitTest, CPoint point)
{
	if (!m_bNCTracking){
		TRACKMOUSEEVENT tme;
		tme.cbSize = sizeof(tme);
		tme.hwndTrack = m_hWnd;
		tme.dwFlags = TME_NONCLIENT | TME_HOVER | TME_LEAVE;
		tme.dwHoverTime = 1;
		m_bNCTracking = _TrackMouseEvent(&tme);
	}

	if (nHitTest >= HTLEFT && nHitTest <= HTBOTTOMRIGHT ||
		nHitTest == HTCAPTION){
		CMDIFrameWnd::OnNcMouseMove(nHitTest, point);

	}

	CRect rtButton;
	CRect rcWindow;
	GetWindowRect(&rcWindow);
	point.x -= rcWindow.left;
	point.y -= rcWindow.top;


	if (m_pTabMgr) {
		CRect rcTabs = m_pTabMgr->GetRect();
		if (rcTabs.PtInRect(point)) {
			m_pTabMgr->OnMouseMove(point);
		
		}
		else {
			m_pTabMgr->OnMouseLeave();
		}
	}


	int iButton = HitTestTitleBtn(point, rtButton);
	int iOld = -1;
	if (m_pCurMouseOverBtn) {
		iOld = m_pCurMouseOverBtn->GetCmdID();
	}
	if (iButton != iOld){
		if (iOld != -1)
		{
			m_pCurMouseOverBtn->MouseLeave();
			m_pCurMouseOverBtn = NULL;
		}
		if (iButton != -1)
		{
			m_pCurMouseOverBtn = GetTitleBtnByCmdID(iButton);
			if (m_pCurMouseOverBtn) {
				if (!m_pCurMouseOverBtn->IsCheck()) {
					m_pCurMouseOverBtn->MouseHover();
				}
			}
			
		}

		OnNcPaint();
	}
	if (m_bNcLBtnDown)
		OnNcPaint();
}

void CMainFrame::OnNcMouseHover(UINT nFlags, CPoint point)
{
	m_bNCHovering = TRUE;
}

void CMainFrame::OnNcMouseLeave()
{
	m_bNCTracking = FALSE;
	m_bNCHovering = FALSE;
	if (m_pTabMgr) {
		m_pTabMgr->OnMouseLeave();
	}

	if (m_pCurMouseOverBtn){
		m_pCurMouseOverBtn->MouseLeave();
		m_pCurMouseOverBtn = NULL;
		OnNcPaint();
	}
	m_bNcLBtnDown = FALSE;
}

void CMainFrame::OnSize_TitleBar(UINT nType, int cx, int cy)
{
	if (nType != SIZE_MINIMIZED && nType != SIZE_MAXHIDE){
		if (m_Rgn.GetSafeHandle()){
			m_Rgn.DeleteObject();
		}
		
		CRect rc;
		GetWindowRect(&rc); 
		rc -= rc.TopLeft();
		m_Rgn.CreateRoundRectRgn(rc.left, rc.top, rc.right + 1, rc.bottom + 1, 6, 6); 
		SetWindowRgn(m_Rgn, FALSE); 
	}

	CRect rcWnd;
	GetWindowRect(&rcWnd);
	rcWnd.OffsetRect(-rcWnd.left, -rcWnd.top);

	
	int nMargin_top =  8;
	int nMargin_Left = 4+12;
	int nBorder = 4;
	if (cx > 0) {
	
	
	
		
		IPDF_DIBitmap* pLogoBmp = CSkinMgr::Get()->GetTitleBarIcon(ICON_TITLEBAR_LOGO);
		int w_logo = 24;
		int h_logo = 24;
		if (pLogoBmp) {
			w_logo = pLogoBmp->GetWidth();
			h_logo = pLogoBmp->GetHeight();
			nMargin_top = rcWnd.top + (m_nTitleHeight - h_logo) / 2;
			
			if (IsMaximized()) {
				nMargin_top += nBorder;
			}
			
		}
		m_rcIcon = CRect(nMargin_Left, nMargin_top, nMargin_Left + w_logo, nMargin_top + h_logo);

		
		CRect rcSysBtns;
		if (m_pTitleSysToolbar) {
			CPoint pt(0, 0);
			m_pTitleSysToolbar->SetStartPos(pt, TRUE);
			rcSysBtns = m_pTitleSysToolbar->GetRect();
			int dx = rcWnd.right - 20 - rcSysBtns.right;
			int dy = (m_nTitleHeight - rcSysBtns.Height()) / 2;
			if (IsMaximized()) {
				dy += nBorder;
			}
			m_pTitleSysToolbar->Offset(dx, dy);
			rcSysBtns = m_pTitleSysToolbar->GetRect();
		}
		
		CRect rcAccount;
		if (m_pTitleAccountToolbar) {
			CPoint pt(0, 0);
			m_pTitleAccountToolbar->SetStartPos(pt, TRUE);
			CRect rc = m_pTitleAccountToolbar->GetRect();
			int dx = rcSysBtns.left - 24 - rc.right;
			int dy = (rcSysBtns.top + rcSysBtns.Height() / 2) - (rc.top + rc.Height() / 2);
			
			m_pTitleAccountToolbar->Offset(dx, dy);
			m_pTitleAccountToolbar->DeflateBtns(0, 2);
			rcAccount = m_pTitleAccountToolbar->GetRect();
		}
		
		
		if (m_pTabMgr) {
			int nSpace = CSkinMgr::Get()->GetTitleBarIconAndTabSpace();
			int top = (m_nTitleHeight - CSkinMgr::Get()->m_nTabHeight) / 2;
			if (IsMaximized()) {
				top += nBorder;
			}
			CRect rcTabs(m_rcIcon.right+ nSpace, top, rcAccount.left - 40, top + m_nTitleHeight);
			m_pTabMgr->SetTabBound(rcTabs.left, rcTabs.top, rcTabs.Width(), rcTabs.Height());
			int nTabs = m_pTabMgr->CountTabs();
		
				m_pTabMgr->CalcTabLayout();
				
				
				
		
		}
		
	}
	
	
	if (nType == SIZE_MAXIMIZED ||
		nType == SIZE_RESTORED){
		
		RequestNcPaint();
	}

}
BOOL CMainFrame::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;
}
BOOL CMainFrame::OnEraseMDIClientBackground(CDC* pDC)
{



	return TRUE;
}
LRESULT CMainFrame::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if (message == 0x125){
		
		RequestNcPaint();
	}

	if (message == 0x00AE ||
		message == 0x00AF)
	{
		









		RequestNcPaint();
		return 0;
	}

	return CMDIFrameWnd::WindowProc(message, wParam, lParam);
}

BOOL CMainFrame::OnNcCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (!CMDIFrameWnd::OnNcCreate(lpCreateStruct))
		return FALSE;
	InitTitleBar();
	
	return TRUE;
}
int CMainFrame::HiTestMainTools(const CPoint& ptScreen, CRect& rcBtnScreen)
{
	CPoint pt = ptScreen;
	m_wndToolPane.ScreenToClient(&pt);
	CAmdEdt_TitleBtn* pBtn = (CAmdEdt_TitleBtn*)m_wndToolPane.HitTestBtns(pt);
	if (pBtn) {
		pBtn->GetRect(&rcBtnScreen);
		m_wndToolPane.ClientToScreen(rcBtnScreen);
		return pBtn->GetCmdID();
	}
	return -1;
}
BOOL CMainFrame::PtInMainToolPane(const CPoint& ptScreen)
{
	CRect rcPane;
	m_wndToolPane.GetWindowRect(&rcPane);
	return rcPane.PtInRect(ptScreen);
}
void CMainFrame::UnCheckToolBtn(int nCmdID)
{
	m_wndToolPane.UnCheckBtn(nCmdID);
}
int CMainFrame::HitTestTitleBtn(CPoint point, CRect& rtButton)
{
	CAmdEdt_ToolBtnGroup* arr[2] = { m_pTitleAccountToolbar, m_pTitleSysToolbar };
	int nGroups = sizeof(arr) / sizeof(CAmdEdt_ToolBtnGroup*);
	for (int i = 0; i < nGroups; i++) {
		CAmdEdt_ToolBtnGroup* pBar = arr[i];
		if (pBar && pBar->IsPointInGroup(point)) {
			CAmdEdt_TitleBtn* pBtn = pBar->GetBtn(point);
			if (pBtn) {
				pBtn->GetRect(rtButton);
				return pBtn->GetCmdID();
			}
		}
	}
	return -1;
}
CAmdEdt_TitleBtn* CMainFrame::GetTitleBtnByCmdID(int id)
{
	CAmdEdt_ToolBtnGroup* arr[2] = { m_pTitleAccountToolbar, m_pTitleSysToolbar };
	int nGroups = sizeof(arr) / sizeof(CAmdEdt_ToolBtnGroup*);
	for (int i = 0; i < nGroups; i++) {
		CAmdEdt_ToolBtnGroup* pBar = arr[i];
		if (pBar) {
			int nBtns = pBar->GetBtnCount();
			for (int j = 0; j < nBtns; j++) {
				CAmdEdt_TitleBtn* pBtn = pBar->GetBtn(j);
				if (pBtn->GetCmdID() == id) {
					return pBtn;
				}
			}
		}
	}
	return NULL;
}
CRect CMainFrame::GetAiBtnPos()
{
	return m_wndToolPane.GetAiBtnPos();
}
void CMainFrame::OnCancelMode()
{
	CMDIFrameWndEx::OnCancelMode();
}

void CMainFrame::AddTabToTitleTabbar(CMDIChildWnd* pChild)
{
	if (m_pTabMgr) {
		m_pTabMgr->AddNewTab(pChild);
		m_pTabMgr->CalcTabLayout();
	
		m_wndReBar.Invalidate(FALSE);
		
		RequestNcPaint();
	}
}
void CMainFrame::AddTab_Wnd(CWnd* pWnd, const CString& csTitle)
{
	if (m_pTabMgr) {
		m_pTabMgr->AddNewTab_Wnd(pWnd, csTitle);
		m_pTabMgr->CalcTabLayout();
		m_wndReBar.Invalidate(FALSE);
		RequestNcPaint();
	}
}
void CMainFrame::ActiveTab(CMDIChildWnd* pChild)
{
	if (m_pTabMgr) {
		m_pTabMgr->ActiveTab(pChild);
		OnNcPaint();
	}
}

void CMainFrame::HideAllChildFrm()
{
	POSITION pos = theApp.GetFirstDocTemplatePosition();
	while (pos != NULL)
	{
		CDocTemplate *p = theApp.GetNextDocTemplate(pos);
		POSITION posdoc = p->GetFirstDocPosition();
		while (posdoc != NULL)
		{
			CDocument* pDoc = p->GetNextDoc(posdoc);
			if (pDoc != NULL)
			{
				POSITION posview = pDoc->GetFirstViewPosition();
				if (posview != NULL)
				{
					CView* pV = pDoc->GetNextView(posview);
					if (pV) {
						
						CAmindPDFDoc* pSDKDoc = (CAmindPDFDoc*)pDoc;
						theApp.OnDocDeActive(pSDKDoc);
						CFrameWnd* pChildFrm = (CFrameWnd*)pV->GetParentFrame();
						pChildFrm->ShowWindow(SW_HIDE);
						
					}
				}
			}
		}
	}
}

int CMainFrame::GetCurSelGroup()
{
	return m_wndToolPane.GetCurSelGroup();
}

