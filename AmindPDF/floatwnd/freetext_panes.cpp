#include "pch.h"
#include "freetext_panes.h"
#include "../AmindPDF.h"
#include "../Amd_Language.h"
#include "../ui_style.h"
#include "../SkinMgr/SkinMgr.h"
#include "../annots/handler_comments.h"
#include "../annots/tool_freetext.h"
#include "../annots/annot_undo.h"
#include "../annots/module_annots.h"
#include "../annots/module_annots.h"
#include "../internalSDK/iAmdEdt_App.h"
#include "../internalSDK/iAmdEdt_Document.h"
#include "../internalSDK/iAmdEdt_PageView.h"
#include "../internalSDK/iAmdEdt_FontMapper.h"

#include "../PDSDK/include/ipdf_annots.h"
#include "../PDSDK/include/ipdf_paragraph.h"
#include "../PDSDK/include/ipdf_document.h"
#include "../PDSDK/include/ipdf_page.h"
#include "../PDSDK/include/ipdf_base.h"
#include "../PDSDK/include/ipdf_xml.h"
#include <afxdlgs.h>

using namespace Gdiplus;




void CFloatPaneTip::Create(CWnd* pOwner)
{
	if (pOwner == NULL || m_tip.GetSafeHwnd()) {
		return;
	}
	if (m_tip.Create(pOwner, TTS_ALWAYSTIP | TTS_NOPREFIX)) {
		m_tip.Activate(TRUE);
		m_tip.SetMaxTipWidth(400);
	}
}

void CFloatPaneTip::Clear(CWnd* pOwner)
{
	for (size_t i = 0; i < m_ids.size(); i++) {
		m_tip.DelTool(pOwner, m_ids[i]);
	}
	m_ids.clear();
}

void CFloatPaneTip::Add(CWnd* pOwner, UINT uStringID, const CRect& rc)
{
	if (pOwner == NULL || !m_tip.GetSafeHwnd() || uStringID == 0) {
		return;
	}
	CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", uStringID);
	if (csTip.IsEmpty()) {
		return;
	}
	const UINT_PTR nID = 1000 + m_ids.size();
	m_tip.AddTool(pOwner, csTip, rc, nID);
	m_ids.push_back(nID);
}

void CFloatPaneTip::Relay(MSG* pMsg)
{
	if (m_tip.GetSafeHwnd()) {
		m_tip.RelayEvent(pMsg);
	}
}




static AmdFreeTextStyle g_arrFtStyle[3];
static BOOL g_bFtStyleInit = FALSE;


#define AMD_FT_DEFAULT_FONT L"Arial"

AmdFreeTextStyle* AmdFreeTextStyle_Get(int nFreeTextType)
{
	if (!g_bFtStyleInit) {
		g_bFtStyleInit = TRUE;
		
		g_arrFtStyle[0].clrBorder = RGB(0x00, 0x00, 0x00);
		g_arrFtStyle[0].clrFill = CLR_INVALID;
		g_arrFtStyle[0].clrText = RGB(0x00, 0x00, 0x00);
		g_arrFtStyle[0].csFont = AMD_FT_DEFAULT_FONT;
		g_arrFtStyle[0].fSize = 16.f;
		g_arrFtStyle[0].nAlign = PARA_ALIGN_LEFT;
		g_arrFtStyle[0].nOpacity = 100;
		
		g_arrFtStyle[1].clrBorder = RGB(0x00, 0x00, 0x00);
		g_arrFtStyle[1].clrFill = CLR_INVALID;
		g_arrFtStyle[1].clrText = RGB(0xFF, 0x65, 0x42);
		g_arrFtStyle[1].csFont = AMD_FT_DEFAULT_FONT;
		g_arrFtStyle[1].fSize = 13.f;
		g_arrFtStyle[1].nAlign = PARA_ALIGN_LEFT;
		g_arrFtStyle[1].nOpacity = 100;
		
		g_arrFtStyle[2].clrBorder = RGB(0x56, 0x6F, 0xFF);
		g_arrFtStyle[2].clrFill = RGB(0xDD, 0xF6, 0xFF);
		g_arrFtStyle[2].clrText = RGB(0x3D, 0x3D, 0x3D);
		g_arrFtStyle[2].csFont = AMD_FT_DEFAULT_FONT;
		g_arrFtStyle[2].fSize = 15.f;
		g_arrFtStyle[2].nAlign = PARA_ALIGN_LEFT;
		g_arrFtStyle[2].nOpacity = 100;
	}
	int n = nFreeTextType;
	if (n < 0 || n > 2) n = 0;
	return &g_arrFtStyle[n];
}




namespace {

inline int S(int v) { return (int)CSkinMgr::ScaleWidth(v); }
inline float SPt(float px) { return CSkinMgr::ScaleFontsize(px * 0.75f); }
inline Color CL(COLORREF c) { return Color(255, GetRValue(c), GetGValue(c), GetBValue(c)); }

void _RoundPath(GraphicsPath& path, const CRect& rc, int r)
{
	int d = r * 2;
	if (d > rc.Width()) d = rc.Width();
	if (d > rc.Height()) d = rc.Height();
	path.AddArc(rc.left, rc.top, d, d, 180, 90);
	path.AddArc(rc.right - d, rc.top, d, d, 270, 90);
	path.AddArc(rc.right - d, rc.bottom - d, d, d, 0, 90);
	path.AddArc(rc.left, rc.bottom - d, d, d, 90, 90);
	path.CloseFigure();
}

void _FillRound(Graphics& g, const CRect& rc, int r, Color c)
{
	GraphicsPath p;
	_RoundPath(p, rc, r);
	SolidBrush b(c);
	g.FillPath(&b, &p);
}

void _StrokeRound(Graphics& g, const CRect& rc, int r, Color c, float w = 1.f)
{
	GraphicsPath p;
	_RoundPath(p, rc, r);
	Pen pen(c, w);
	g.DrawPath(&pen, &p);
}


Color _ContrastOn(COLORREF c)
{
	int l = (int)(0.299 * GetRValue(c) + 0.587 * GetGValue(c) + 0.114 * GetBValue(c));
	return l > 150 ? Color(255, 0x1A, 0x1A, 0x1A) : Color(255, 255, 255, 255);
}


enum FtIcon
{
	FI_BORDER = 1, FI_FILL, FI_TEXT, FI_FONT, FI_PIN, FI_CLOSE, FI_CHEV,
	FI_OPACITY, FI_DUP, FI_TRASH, FI_ALIGN, FI_CHECK
};

void _DrawPin(Graphics& g, const CRect& rc, Color clr)
{
	GraphicsState st = g.Save();
	g.TranslateTransform((REAL)rc.CenterPoint().x, (REAL)rc.CenterPoint().y);
	g.RotateTransform(-45.f);
	float u = rc.Width() / 24.f;
	Pen pen(clr, 1.5f * u);
	pen.SetLineCap(LineCapRound, LineCapRound, DashCapRound);

	
	g.DrawLine(&pen, PointF(0, 0.2f * u), PointF(0, 8.6f * u));
	
	PointF body[4] = {
		PointF(-3.1f * u, -3.6f * u), PointF(3.1f * u, -3.6f * u),
		PointF(1.4f * u, 0.2f * u), PointF(-1.4f * u, 0.2f * u)
	};
	g.DrawPolygon(&pen, body, 4);
	
	g.DrawLine(&pen, PointF(-5.6f * u, -3.6f * u), PointF(5.6f * u, -3.6f * u));
	g.DrawLine(&pen, PointF(-4.6f * u, -7.6f * u), PointF(4.6f * u, -7.6f * u));
	g.DrawLine(&pen, PointF(-4.6f * u, -7.6f * u), PointF(-3.0f * u, -3.6f * u));
	g.DrawLine(&pen, PointF(4.6f * u, -7.6f * u), PointF(3.0f * u, -3.6f * u));
	g.Restore(st);
}

void _DrawIcon(Graphics& g, int nIcon, const CRect& rc, Color clr)
{
	float u = rc.Width() / 24.f;
	Pen pen(clr, 1.6f * u);
	pen.SetLineCap(LineCapRound, LineCapRound, DashCapRound);
	SolidBrush br(clr);
	auto P = [&](float x, float y) { return PointF(rc.left + x * u, rc.top + y * u); };

	switch (nIcon) {
	case FI_BORDER:
	{
		GraphicsPath sq;
		_RoundPath(sq, CRect((int)P(4, 4).X, (int)P(4, 4).Y, (int)P(20, 20).X, (int)P(20, 20).Y), (int)(4 * u));
		g.DrawPath(&pen, &sq);
		GraphicsPath drop;
		drop.AddBezier(P(12, 8.2f), P(13.6f, 10.2f), P(14.1f, 11.0f), P(14.1f, 11.9f));
		drop.AddBezier(P(14.1f, 11.9f), P(14.1f, 13.0f), P(13.2f, 13.9f), P(12, 13.9f));
		drop.AddBezier(P(12, 13.9f), P(10.8f, 13.9f), P(9.9f, 13.0f), P(9.9f, 11.9f));
		drop.AddBezier(P(9.9f, 11.9f), P(9.9f, 11.0f), P(10.4f, 10.2f), P(12, 8.2f));
		drop.CloseFigure();
		g.DrawPath(&pen, &drop);
	}
	break;
	case FI_FILL:
	{
		GraphicsPath sq;
		_RoundPath(sq, CRect((int)P(4, 4).X, (int)P(4, 4).Y, (int)P(20, 20).X, (int)P(20, 20).Y), (int)(4 * u));
		g.FillPath(&br, &sq);
		
		Color bg = CSkinMgr::Get()->m_clrFtPanelBg;
		SolidBrush bgBr(bg);
		GraphicsPath drop;
		drop.AddBezier(P(12, 8.2f), P(13.6f, 10.2f), P(14.1f, 11.0f), P(14.1f, 11.9f));
		drop.AddBezier(P(14.1f, 11.9f), P(14.1f, 13.0f), P(13.2f, 13.9f), P(12, 13.9f));
		drop.AddBezier(P(12, 13.9f), P(10.8f, 13.9f), P(9.9f, 13.0f), P(9.9f, 11.9f));
		drop.AddBezier(P(9.9f, 11.9f), P(9.9f, 11.0f), P(10.4f, 10.2f), P(12, 8.2f));
		drop.CloseFigure();
		g.FillPath(&bgBr, &drop);
	}
	break;
	case FI_TEXT:
	{
		CSkinMgr::DrawText(g, L"T", RectF((REAL)P(3, 3).X, (REAL)P(3, 3).Y, 18 * u, 18 * u),
			FALSE, FALSE, TRUE, clr, FONT_MAIN_USED, SPt(15), FontStyleRegular);
		GraphicsPath drop;
		drop.AddEllipse((REAL)P(16.2f, 13.2f).X, (REAL)P(16.2f, 13.2f).Y, 4.6f * u, 5.4f * u);
		g.FillPath(&br, &drop);
	}
	break;
	case FI_FONT:
		CSkinMgr::DrawText(g, L"Aa", RectF((REAL)rc.left, (REAL)rc.top, (REAL)rc.Width(), (REAL)rc.Height()),
			FALSE, FALSE, TRUE, clr, L"Georgia", SPt(15), FontStyleRegular);
		break;
	case FI_PIN:
		_DrawPin(g, rc, clr);
		break;
	case FI_CLOSE:
		g.DrawLine(&pen, P(6.8f, 6.8f), P(17.2f, 17.2f));
		g.DrawLine(&pen, P(17.2f, 6.8f), P(6.8f, 17.2f));
		break;
	case FI_CHEV:
	{
		PointF pts[3] = { P(7.5f, 10.f), P(12.f, 14.5f), P(16.5f, 10.f) };
		g.DrawLines(&pen, pts, 3);
	}
	break;
	case FI_OPACITY:
	{
		GraphicsPath sq;
		_RoundPath(sq, CRect((int)P(4, 4).X, (int)P(4, 4).Y, (int)P(20, 20).X, (int)P(20, 20).Y), (int)(3 * u));
		g.DrawPath(&pen, &sq);
		GraphicsState st = g.Save();
		g.SetClip(&sq);
		for (int i = 0; i < 4; i++) {
			for (int j = 0; j < 4; j++) {
				if (((i + j) & 1) == 0) {
					g.FillRectangle(&br, (REAL)P(4 + i * 4.f, 4 + j * 4.f).X, (REAL)P(4 + i * 4.f, 4 + j * 4.f).Y, 4 * u, 4 * u);
				}
			}
		}
		g.Restore(st);
	}
	break;
	case FI_DUP:
	{
		GraphicsPath a, b;
		_RoundPath(a, CRect((int)P(4, 9).X, (int)P(4, 9).Y, (int)P(16, 21).X, (int)P(16, 21).Y), (int)(3 * u));
		g.DrawPath(&pen, &a);
		PointF pts[4] = { P(8.5f, 8.5f), P(8.5f, 6.5f), P(17.5f, 6.5f), P(17.5f, 15.5f) };
		g.DrawLines(&pen, pts, 4);
		g.DrawLine(&pen, P(17.5f, 15.5f), P(15.2f, 15.5f));
		g.DrawLine(&pen, P(8.5f, 6.5f), P(10.8f, 6.5f));
	}
	break;
	case FI_TRASH:
		g.DrawLine(&pen, P(4.8f, 6.8f), P(19.2f, 6.8f));
		g.DrawLine(&pen, P(9.f, 4.2f), P(15.f, 4.2f));
	{
		PointF body[5] = { P(6.8f, 6.8f), P(7.5f, 19.2f), P(16.5f, 19.2f), P(17.2f, 6.8f), P(6.8f, 6.8f) };
		g.DrawLines(&pen, body, 5);
		g.DrawLine(&pen, P(10.3f, 10.5f), P(10.3f, 16.5f));
		g.DrawLine(&pen, P(13.7f, 10.5f), P(13.7f, 16.5f));
	}
	break;
	case FI_ALIGN:
		g.DrawLine(&pen, P(4.f, 7.f), P(20.f, 7.f));
		g.DrawLine(&pen, P(4.f, 12.f), P(14.5f, 12.f));
		g.DrawLine(&pen, P(4.f, 17.f), P(20.f, 17.f));
		break;
	case FI_CHECK:
	{
		PointF pts[3] = { P(5.f, 12.6f), P(9.4f, 17.f), P(19.f, 7.4f) };
		g.DrawLines(&pen, pts, 3);
	}
	break;
	default:
		break;
	}
}


void _DrawSwatch(Graphics& g, const CRect& rc, COLORREF clr, BOOL bNone, BOOL bRing,
	BOOL bSelected, Color clrBg)
{
	CSkinMgr* pSkin = CSkinMgr::Get();
	CRect rcIn = rc;
	if (bSelected) rcIn.DeflateRect(2, 2);
	Color border = pSkin->m_clrFtPanelSwatchBorder;

	if (bNone) {
		if (bSelected) {
			Pen ring(pSkin->m_clrFtPanelAccent, 1.6f);
			g.DrawEllipse(&ring, (REAL)rc.left, (REAL)rc.top, (REAL)rc.Width() - 1, (REAL)rc.Height() - 1);
		}
		SolidBrush white(Color(255, 255, 255, 255));
		g.FillEllipse(&white, (REAL)rcIn.left, (REAL)rcIn.top, (REAL)rcIn.Width(), (REAL)rcIn.Height());
		Pen b(border, 1.f);
		g.DrawEllipse(&b, (REAL)rcIn.left, (REAL)rcIn.top, (REAL)rcIn.Width() - 1, (REAL)rcIn.Height() - 1);
		
		GraphicsPath clip;
		clip.AddEllipse((REAL)rcIn.left, (REAL)rcIn.top, (REAL)rcIn.Width(), (REAL)rcIn.Height());
		GraphicsState st = g.Save();
		g.SetClip(&clip);
		Pen red(Color(255, 0xF2, 0x5C, 0x5C), 1.3f);
		g.DrawLine(&red, (REAL)rcIn.left - 4, (REAL)rcIn.bottom + 2,
			(REAL)rcIn.right + 4, (REAL)rcIn.top - 2);
		g.Restore(st);
		return;
	}

	if (bRing) {
		Pen p(CL(clr), 2.f);
		g.DrawEllipse(&p, (REAL)rcIn.left + 1, (REAL)rcIn.top + 1,
			(REAL)rcIn.Width() - 3, (REAL)rcIn.Height() - 3);
	}
	else {
		SolidBrush b(CL(clr));
		g.FillEllipse(&b, (REAL)rcIn.left, (REAL)rcIn.top, (REAL)rcIn.Width(), (REAL)rcIn.Height());
		Pen p(border, 1.f);
		g.DrawEllipse(&p, (REAL)rcIn.left, (REAL)rcIn.top,
			(REAL)rcIn.Width() - 1, (REAL)rcIn.Height() - 1);
	}
	if (bSelected) {
		Pen ring(pSkin->m_clrFtPanelAccent, 1.6f);
		g.DrawEllipse(&ring, (REAL)rc.left, (REAL)rc.top, (REAL)rc.Width() - 1, (REAL)rc.Height() - 1);
	}
	(void)clrBg;
}


void _DrawWheel(Graphics& g, const CRect& rc)
{
	const COLORREF cols[8] = {
		RGB(0xFF, 0x5B, 0x4D), RGB(0xFF, 0xB4, 0x3B), RGB(0xFF, 0xE4, 0x4D), RGB(0x5B, 0xD1, 0x6A),
		RGB(0x3C, 0xC8, 0xD6), RGB(0x4D, 0x7B, 0xFF), RGB(0xB4, 0x5B, 0xFF), RGB(0xFF, 0x5B, 0xC8)
	};
	REAL cx = (REAL)rc.left + rc.Width() / 2.f;
	REAL cy = (REAL)rc.top + rc.Height() / 2.f;
	REAL r = rc.Width() / 2.f - 1;
	for (int i = 0; i < 8; i++) {
		SolidBrush b(CL(cols[i]));
		g.FillPie(&b, cx - r, cy - r, r * 2, r * 2, (REAL)(i * 45), 46.f);
	}
	Pen p(CSkinMgr::Get()->m_clrFtPanelSwatchBorder, 1.f);
	g.DrawEllipse(&p, cx - r, cy - r, r * 2, r * 2);
}


const COLORREF kStdColors[12] = {
	RGB(0x00, 0x00, 0x00), RGB(0x8A, 0x8A, 0x8A), RGB(0xCD, 0xCD, 0xCD),
	RGB(0xFF, 0x65, 0x42), RGB(0x56, 0x6F, 0xFF), RGB(0xD0, 0x97, 0xFF),
	RGB(0x5A, 0x5A, 0x5A), RGB(0xFF, 0x9F, 0x42), RGB(0xFF, 0xD2, 0x3F),
	RGB(0x2F, 0xA8, 0x4F), RGB(0x1F, 0xA0, 0xA0), RGB(0xFC, 0x99, 0xC3)
};
const COLORREF kFillColors[8] = {
	RGB(0xFF, 0xED, 0xE9), RGB(0xF3, 0xF5, 0xFF), RGB(0xDD, 0xF6, 0xFF), RGB(0xE5, 0xFF, 0xEB),
	RGB(0xFF, 0xF9, 0xEA), RGB(0xFD, 0xEC, 0xF4), RGB(0xF2, 0xF2, 0xF4), RGB(0xFF, 0xE4, 0xD8)
};
const int kSizes[16] = { 8, 9, 10, 11, 12, 13, 14, 16, 18, 20, 24, 28, 32, 36, 48, 72 };


const wchar_t* kFonts[12] = {
	L"Arial", L"Times New Roman", L"Georgia", L"Verdana", L"Calibri", L"Consolas",
	L"Segoe UI", L"微软雅黑", L"宋体", L"黑体", L"楷体", L"仿宋"
};


const int PANE_W = 336;
const int HEAD_H = 46;
const int ROW_H = 48;
const int ROWS_TOP = HEAD_H + 7;
const int FONT_ROW_H = 40;
const int TIP_H = 26;

BOOL _SameFont(const CString& a, const wchar_t* b)
{
	CString csB(b);
	if (a.CompareNoCase(csB) == 0) return TRUE;
	BOOL bA = (a == L"Microsoft YaHei" || a == L"微软雅黑");
	BOOL bB = (csB == L"Microsoft YaHei" || csB == L"微软雅黑");
	return (bA && bB);
}

CPoint _CursorPos()
{
	CPoint pt;
	::GetCursorPos(&pt);
	return pt;
}

} 




#define FT_HIT_NONE		0
#define FT_HIT_PIN		1
#define FT_HIT_FONT		2
#define FT_HIT_SIZE		3
#define FT_HIT_SWATCH	100		
#define FT_HIT_ITEM		1000	
#define FT_HIT_POP		100000	

BEGIN_MESSAGE_MAP(CFreeTextPropPane, CDialogEx)
	ON_WM_PAINT()
	ON_WM_ERASEBKGND()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_MESSAGE(WM_MOUSELEAVE, &CFreeTextPropPane::OnMouseLeave)
	ON_MESSAGE(WM_MOUSEHOVER, &CFreeTextPropPane::OnMouseHover)
	ON_WM_MOUSEACTIVATE()
	ON_WM_TIMER()
	ON_WM_SHOWWINDOW()
END_MESSAGE_MAP()

CFreeTextPropPane::CFreeTextPropPane(CWnd* pOwner)
	: CDialogEx(IDD_ANNOT_CONTEXT_PANE, pOwner)
{
	m_pOwner = pOwner;
	m_pTool = NULL;
	m_nTool = 0;
	m_bPinned = FALSE;
	m_nHover = FT_HIT_NONE;
	m_nOpenRow = -1;
	m_nStripOffset[0] = m_nStripOffset[1] = m_nStripOffset[2] = 0;
	m_nPopKind = 0;
	m_nPopHover = -1;
	m_nPopScroll = 0;
	m_bTracking = FALSE;
	m_nTimer = 0;
}

CFreeTextPropPane::~CFreeTextPropPane()
{
}

BOOL CFreeTextPropPane::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	theApp.EnableWindowRoundedCorners(GetSafeHwnd(), DWMWCP_ROUND_A);
	ModifyStyleEx(0, WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE);
	SetWindowPos(NULL, 0, 0, 0, 0,
		SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);

	UINT uIDs[] = { IDC_BTN_COPY, IDC_BTN_DELETE, IDC_BTN_COMMENT, IDC_BTN_PROPERTY };
	for (int i = 0; i < 4; i++) {
		CWnd* p = GetDlgItem(uIDs[i]);
		if (p) p->ShowWindow(SW_HIDE);
	}
	return TRUE;
}

void CFreeTextPropPane::SetTool(int nFreeTextType)
{
	m_nTool = nFreeTextType;
	if (m_nTool < 0 || m_nTool > 2) m_nTool = 0;
	m_nOpenRow = -1;
	m_nPopKind = 0;
	m_nPopHover = -1;
	Relayout();
	if (m_hWnd) Invalidate(FALSE);
}

int CFreeTextPropPane::RowCount() const
{
	return (m_nTool == 1) ? 1 : 3;
}

int CFreeTextPropPane::RowProp(int iRow) const
{
	if (m_nTool == 1) return FT_STYLE_TEXT_COLOR;
	static const int props[3] = { FT_STYLE_BORDER_COLOR, FT_STYLE_FILL_COLOR, FT_STYLE_TEXT_COLOR };
	return props[iRow];
}

CRect CFreeTextPropPane::RowRect(int iRow) const
{
	int w = S(PANE_W);
	return CRect(S(8), S(ROWS_TOP) + iRow * S(ROW_H), w - S(8), S(ROWS_TOP) + iRow * S(ROW_H) + S(ROW_H));
}

CRect CFreeTextPropPane::RowIconRect(int iRow) const
{
	CRect rc = RowRect(iRow);
	int s = S(18);
	return CRect(rc.left + S(12), rc.CenterPoint().y - s / 2, rc.left + S(12) + s, rc.CenterPoint().y - s / 2 + s);
}

CRect CFreeTextPropPane::RowSwatchRect(int iRow) const
{
	CRect rc = RowRect(iRow);
	int s = S(24);
	return CRect(rc.right - S(12) - s, rc.CenterPoint().y - s / 2, rc.right - S(12), rc.CenterPoint().y - s / 2 + s);
}

CRect CFreeTextPropPane::RowStripRect(int iRow) const
{
	CRect rc = RowRect(iRow);
	CRect sw = RowSwatchRect(iRow);
	return CRect(rc.left + S(38), rc.top, sw.left - S(30), rc.bottom);
}

CRect CFreeTextPropPane::FontBoxRect() const
{
	int y = S(ROWS_TOP) + RowCount() * S(ROW_H) + S(4);
	int w = S(PANE_W);
	int sizeW = S(84);
	return CRect(S(42), y, w - S(14) - sizeW - S(10), y + S(32));
}

CRect CFreeTextPropPane::SizeBoxRect() const
{
	int y = S(ROWS_TOP) + RowCount() * S(ROW_H) + S(4);
	int w = S(PANE_W);
	return CRect(w - S(14) - S(84), y, w - S(14), y + S(32));
}

CRect CFreeTextPropPane::PinRect() const
{
	int w = S(PANE_W);
	return CRect(w - S(38), S(8), w - S(8), S(38));
}

CRect CFreeTextPropPane::TipRect() const
{
	int w = S(PANE_W);
	int h = S(ROWS_TOP) + RowCount() * S(ROW_H) + S(4 + 32) + S(TIP_H);
	return CRect(S(14), h - S(TIP_H) + S(2), w - S(14), h);
}

CRect CFreeTextPropPane::WindowRectForContent() const
{
	int w = S(PANE_W);
	int h = S(ROWS_TOP) + RowCount() * S(ROW_H) + S(4 + 32) + S(TIP_H);
	if (m_nPopKind) {
		int popH = (m_nPopKind == 1) ? S(22 + 8 * 30 + 10) : S(22 + 4 * 32 + 10);
		h += S(8) + popH;
		int popW = S(236);
		if (popW > w) w = popW;
	}
	return CRect(0, 0, w, h);
}

void CFreeTextPropPane::Relayout()
{
	if (!m_hWnd) return;
	CRect rc = WindowRectForContent();
	SetWindowPos(NULL, 0, 0, rc.Width(), rc.Height(), SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
}

int CFreeTextPropPane::StripCount(int nProp) const
{
	if (nProp == FT_STYLE_FILL_COLOR) return 1 + 8 + 1;	
	return 12 + 1;
}

COLORREF CFreeTextPropPane::StripColor(int nProp, int iIndex) const
{
	if (nProp == FT_STYLE_FILL_COLOR) {
		if (iIndex == 0) return CLR_INVALID;			
		if (iIndex <= 8) return kFillColors[iIndex - 1];
		return CLR_INVALID;								
	}
	if (iIndex < 12) return kStdColors[iIndex];
	return CLR_INVALID;									
}

CRect CFreeTextPropPane::StripItemRect(int iRow, int iIndex) const
{
	CRect strip = RowStripRect(iRow);
	int s = S(24);
	int x = strip.left + S(4) + iIndex * S(32) - m_nStripOffset[iRow];
	return CRect(x, strip.CenterPoint().y - s / 2, x + s, strip.CenterPoint().y - s / 2 + s);
}

void CFreeTextPropPane::OnPaint()
{
	CPaintDC dc(this);
	CRect rc;
	GetClientRect(rc);
	if (rc.IsRectEmpty()) return;

	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap bmp;
	bmp.CreateCompatibleBitmap(&dc, rc.Width(), rc.Height());
	memDC.SelectObject(&bmp);

	{
		Graphics g(memDC.GetSafeHdc());
		g.SetSmoothingMode(SmoothingModeAntiAlias);
		g.SetTextRenderingHint(TextRenderingHintClearTypeGridFit);
		PaintContent(g);
		if (m_nPopKind) PaintPopover(g);
	}

	dc.BitBlt(0, 0, rc.Width(), rc.Height(), &memDC, 0, 0, SRCCOPY);
	bmp.DeleteObject();
	memDC.DeleteDC();
}

BOOL CFreeTextPropPane::OnEraseBkgnd(CDC* pDC)
{
	CRect rc;
	GetClientRect(&rc);
	pDC->FillSolidRect(&rc, CSkinMgr::Get()->m_clrFtPanelBg.ToCOLORREF());
	return TRUE;
}

void CFreeTextPropPane::PaintContent(Graphics& g)
{
	CSkinMgr* pSkin = CSkinMgr::Get();
	CRect rc;
	GetClientRect(rc);

	
	SolidBrush bg(pSkin->m_clrFtPanelBg);
	g.FillRectangle(&bg, rc.left, rc.top, rc.Width(), rc.Height());
	{
		CRect rcB = rc;
		rcB.DeflateRect(0, 0, 1, 1);
		_StrokeRound(g, rcB, S(10), pSkin->m_clrFtPanelBorder);
	}

	
	CString csTitle;
	if (m_nTool == 1) csTitle = L"文本注释";
	else if (m_nTool == 2) csTitle = L"文本标注";
	else csTitle = L"文本框";
	CSkinMgr::DrawText(g, csTitle, RectF((REAL)S(14), 0, (REAL)(rc.Width() - S(56)), (REAL)S(HEAD_H)),
		FALSE, FALSE, TRUE, pSkin->m_clrFtPanelText, FONT_MAIN_USED, SPt(15), FontStyleBold);

	
	CRect rcPin = PinRect();
	if (m_nHover == FT_HIT_PIN || m_bPinned) {
		_FillRound(g, rcPin, S(7), pSkin->m_clrFtPanelHover);
	}
	_DrawIcon(g, m_bPinned ? FI_CLOSE : FI_PIN, rcPin, pSkin->m_clrFtPanelAccent);

	
	Pen penDiv(pSkin->m_clrFtPanelDivider, 1.f);
	g.DrawLine(&penDiv, (REAL)S(12), (REAL)S(HEAD_H), (REAL)(rc.Width() - S(12)), (REAL)S(HEAD_H));

	AmdFreeTextStyle* pStyle = AmdFreeTextStyle_Get(m_nTool);

	
	int nRows = RowCount();
	for (int i = 0; i < nRows; i++) {
		CRect rcRow = RowRect(i);
		BOOL bOpen = (m_nOpenRow == i);
		int nProp = RowProp(i);

		if (bOpen) {
			_FillRound(g, rcRow, S(7), pSkin->m_clrFtPanelHover);
		}

		
		int nIcon = (nProp == FT_STYLE_BORDER_COLOR) ? FI_BORDER
			: (nProp == FT_STYLE_FILL_COLOR) ? FI_FILL : FI_TEXT;
		_DrawIcon(g, nIcon, RowIconRect(i), pSkin->m_clrFtPanelText);

		if (!bOpen) {
			CString csLabel = (nProp == FT_STYLE_BORDER_COLOR) ? L"外框颜色"
				: (nProp == FT_STYLE_FILL_COLOR) ? L"背景颜色" : L"文本颜色";
			CSkinMgr::DrawText(g, csLabel, RectF((REAL)(rcRow.left + S(38)), (REAL)rcRow.top,
				(REAL)(rcRow.Width() - S(60)), (REAL)rcRow.Height()),
				FALSE, FALSE, TRUE, pSkin->m_clrFtPanelText, FONT_MAIN_USED, SPt(13), FontStyleRegular);

			CRect rcSw = RowSwatchRect(i);
			if (nProp == FT_STYLE_FILL_COLOR) {
				BOOL bNone = (pStyle->clrFill == CLR_INVALID);
				_DrawSwatch(g, rcSw, pStyle->clrFill, bNone, FALSE, FALSE, pSkin->m_clrFtPanelBg);
			}
			else if (nProp == FT_STYLE_BORDER_COLOR) {
				_DrawSwatch(g, rcSw, pStyle->clrBorder, FALSE, TRUE, FALSE, pSkin->m_clrFtPanelBg);
			}
			else {
				_DrawSwatch(g, rcSw, pStyle->clrText, FALSE, FALSE, FALSE, pSkin->m_clrFtPanelBg);
			}
		}
		else {
			
			CRect rcStrip = RowStripRect(i);
			GraphicsState st = g.Save();
			g.SetClip(RectF((REAL)rcStrip.left, (REAL)rcStrip.top, (REAL)rcStrip.Width(), (REAL)rcStrip.Height()));

			int nCount = StripCount(nProp);
			for (int k = 0; k < nCount - 1; k++) {
				CRect rcItem = StripItemRect(i, k);
				
				if (rcItem.left < rcStrip.left || rcItem.right > rcStrip.right) continue;
				COLORREF clr = StripColor(nProp, k);
				BOOL bSel = FALSE;
				if (nProp == FT_STYLE_FILL_COLOR) {
					bSel = (k == 0) ? (pStyle->clrFill == CLR_INVALID) : (pStyle->clrFill == clr);
				}
				else if (nProp == FT_STYLE_BORDER_COLOR) bSel = (pStyle->clrBorder == clr);
				else bSel = (pStyle->clrText == clr);
				_DrawSwatch(g, rcItem, clr, k == 0 && nProp == FT_STYLE_FILL_COLOR,
					FALSE, bSel, pSkin->m_clrFtPanelBg);
			}
			g.Restore(st);

			
			CRect rcWheel = RowSwatchRect(i);
			_DrawWheel(g, rcWheel);
		}
	}

	
	CRect rcAa(S(12), FontBoxRect().top, S(12) + S(18), FontBoxRect().top + S(32));
	_DrawIcon(g, FI_FONT, rcAa, pSkin->m_clrFtPanelText);

	CRect rcFont = FontBoxRect();
	_FillRound(g, rcFont, S(7), pSkin->m_clrFtPanelInnerBg);
	_StrokeRound(g, rcFont, S(7), pSkin->m_clrFtPanelInnerBorder);
	CSkinMgr::DrawText(g, pStyle->csFont,
		RectF((REAL)(rcFont.left + S(9)), (REAL)rcFont.top, (REAL)(rcFont.Width() - S(28)), (REAL)rcFont.Height()),
		FALSE, TRUE, TRUE, pSkin->m_clrFtPanelText, FONT_MAIN_USED, SPt(12.5f), FontStyleRegular);
	{
		CRect rcChev(rcFont.right - S(22), rcFont.CenterPoint().y - S(7), rcFont.right - S(8), rcFont.CenterPoint().y + S(7));
		_DrawIcon(g, FI_CHEV, rcChev, pSkin->m_clrFtPanelTextMuted);
	}

	CRect rcSize = SizeBoxRect();
	_FillRound(g, rcSize, S(7), pSkin->m_clrFtPanelInnerBg);
	_StrokeRound(g, rcSize, S(7), pSkin->m_clrFtPanelInnerBorder);
	{
		CString csSize;
		csSize.Format(L"%.0f", pStyle->fSize);
		CSkinMgr::DrawText(g, csSize,
			RectF((REAL)(rcSize.left + S(9)), (REAL)rcSize.top, (REAL)(rcSize.Width() - S(28)), (REAL)rcSize.Height()),
			FALSE, FALSE, TRUE, pSkin->m_clrFtPanelText, FONT_MAIN_USED, SPt(12.5f), FontStyleRegular);
		CRect rcChev(rcSize.right - S(22), rcSize.CenterPoint().y - S(7), rcSize.right - S(8), rcSize.CenterPoint().y + S(7));
		_DrawIcon(g, FI_CHEV, rcChev, pSkin->m_clrFtPanelTextMuted);
	}

	
	CRect rcTip = TipRect();
	CSkinMgr::DrawText(g, L"改动立即生效，并作为新建文字标注的默认样式。",
		RectF((REAL)rcTip.left, (REAL)rcTip.top, (REAL)rcTip.Width(), (REAL)rcTip.Height()),
		FALSE, TRUE, TRUE, pSkin->m_clrFtPanelTextMuted, FONT_MAIN_USED, SPt(10.5f), FontStyleRegular);
}

void CFreeTextPropPane::PaintPopover(Graphics& g)
{
	CSkinMgr* pSkin = CSkinMgr::Get();
	CRect rcWin;
	GetClientRect(rcWin);
	CRect rcPop;
	rcPop.left = 0;
	rcPop.top = S(ROWS_TOP) + RowCount() * S(ROW_H) + S(4 + 32) + S(TIP_H) + S(8) - S(0);
	rcPop.right = rcWin.right;
	rcPop.bottom = rcWin.bottom;

	
	CRect rcCard = rcPop;
	rcCard.DeflateRect(0, 0);
	_FillRound(g, CRect(rcPop.left, rcPop.top, rcPop.right, rcPop.bottom), S(8), pSkin->m_clrFtPanelBg);
	_StrokeRound(g, rcCard, S(8), pSkin->m_clrFtPanelBorder);

	AmdFreeTextStyle* pStyle = AmdFreeTextStyle_Get(m_nTool);
	if (m_nPopKind == 1) {
		CSkinMgr::DrawText(g, L"字体", RectF((REAL)S(14), (REAL)rcPop.top + S(4), (REAL)(rcPop.Width() - S(28)), (REAL)S(20)),
			FALSE, FALSE, TRUE, pSkin->m_clrFtPanelTextMuted, FONT_MAIN_USED, SPt(10.5f), FontStyleRegular);
		int nVis = 8;
		for (int i = 0; i < nVis; i++) {
			int idx = i + m_nPopScroll;
			if (idx >= 12) break;
			CRect rcItem(rcPop.left + S(8), rcPop.top + S(24) + i * S(30), rcPop.right - S(8), rcPop.top + S(24) + i * S(30) + S(30));
			if (idx == m_nPopHover) _FillRound(g, rcItem, S(6), pSkin->m_clrFtPanelHover);
			CSkinMgr::DrawText(g, kFonts[idx],
				RectF((REAL)(rcItem.left + S(10)), (REAL)rcItem.top, (REAL)(rcItem.Width() - S(40)), (REAL)rcItem.Height()),
				FALSE, TRUE, TRUE, pSkin->m_clrFtPanelText, kFonts[idx], SPt(12.5f), FontStyleRegular);
			if (_SameFont(pStyle->csFont, kFonts[idx])) {
				CRect rcChk(rcItem.right - S(24), rcItem.CenterPoint().y - S(7), rcItem.right - S(10), rcItem.CenterPoint().y + S(7));
				_DrawIcon(g, FI_CHECK, rcChk, pSkin->m_clrFtPanelAccent);
			}
		}
	}
	else if (m_nPopKind == 2) {
		CSkinMgr::DrawText(g, L"字号", RectF((REAL)S(14), (REAL)rcPop.top + S(4), (REAL)(rcPop.Width() - S(28)), (REAL)S(20)),
			FALSE, FALSE, TRUE, pSkin->m_clrFtPanelTextMuted, FONT_MAIN_USED, SPt(10.5f), FontStyleRegular);
		for (int i = 0; i < 16; i++) {
			int col = i % 4, row = i / 4;
			CRect rcItem(rcPop.left + S(8) + col * S(52), rcPop.top + S(24) + row * S(32),
				rcPop.left + S(8) + col * S(52) + S(46), rcPop.top + S(24) + row * S(32) + S(28));
			BOOL bSel = (kSizes[i] == (int)(pStyle->fSize + 0.5f));
			if (i == m_nPopHover || bSel) _FillRound(g, rcItem, S(6), bSel ? pSkin->m_clrFtPanelAccent : pSkin->m_clrFtPanelHover);
			CString cs;
			cs.Format(L"%d", kSizes[i]);
			CSkinMgr::DrawText(g, cs, RectF((REAL)rcItem.left, (REAL)rcItem.top, (REAL)rcItem.Width(), (REAL)rcItem.Height()),
				TRUE, FALSE, TRUE, bSel ? Color(255, 255, 255, 255) : pSkin->m_clrFtPanelText,
				FONT_MAIN_USED, SPt(12.5f), FontStyleRegular);
		}
	}
}

void CFreeTextPropPane::OnLButtonDown(UINT nFlags, CPoint point)
{
	int nHit = HitTest(point);
	if (nHit == FT_HIT_PIN) {
		m_bPinned = !m_bPinned;
		Invalidate(FALSE);
		return;
	}
	if (nHit >= FT_HIT_POP) {
		int idx = nHit - FT_HIT_POP;
		if (m_nPopKind == 1) {
			int fi = idx + m_nPopScroll;
			if (fi >= 0 && fi < 12) {
				AmdFreeTextStyle* pStyle = AmdFreeTextStyle_Get(m_nTool);
				pStyle->csFont = kFonts[fi];
				ClosePopover();
				NotifyTool(FT_STYLE_FONT);
			}
		}
		else if (m_nPopKind == 2) {
			if (idx >= 0 && idx < 16) {
				AmdFreeTextStyle* pStyle = AmdFreeTextStyle_Get(m_nTool);
				pStyle->fSize = (float)kSizes[idx];
				ClosePopover();
				NotifyTool(FT_STYLE_SIZE);
			}
		}
		return;
	}
	if (nHit == FT_HIT_FONT) {
		OpenPopover(m_nPopKind == 1 ? 0 : 1);
		return;
	}
	if (nHit == FT_HIT_SIZE) {
		OpenPopover(m_nPopKind == 2 ? 0 : 2);
		return;
	}
	if (nHit >= FT_HIT_ITEM) {
		int v = nHit - FT_HIT_ITEM;
		int iRow = v / 100, iIdx = v % 100;
		int nProp = RowProp(iRow);
		int nCount = StripCount(nProp);
		if (iIdx == nCount - 1) {
			
			CColorDialog dlg(CSkinMgr::Get()->m_clrFtPanelBg.ToCOLORREF(), CC_FULLOPEN, AfxGetMainWnd());
			if (dlg.DoModal() == IDOK) {
				ApplyStripColor(nProp, dlg.GetColor());
			}
			return;
		}
		COLORREF clr = StripColor(nProp, iIdx);
		ApplyStripColor(nProp, clr);
		return;
	}
	if (nHit >= FT_HIT_SWATCH) {
		int iRow = nHit - FT_HIT_SWATCH;
		if (m_nOpenRow != iRow) {
			m_nOpenRow = iRow;
			m_nStripOffset[iRow] = 0;
			Invalidate(FALSE);
		}
		return;
	}

	CDialogEx::OnLButtonDown(nFlags, point);
}

void CFreeTextPropPane::ApplyStripColor(int nProp, COLORREF clr)
{
	AmdFreeTextStyle* pStyle = AmdFreeTextStyle_Get(m_nTool);
	if (nProp == FT_STYLE_BORDER_COLOR) pStyle->clrBorder = clr;
	else if (nProp == FT_STYLE_FILL_COLOR) pStyle->clrFill = clr;	
	else pStyle->clrText = clr;
	Invalidate(FALSE);
	NotifyTool(nProp);
}

void CFreeTextPropPane::NotifyTool(int nProp)
{
	if (NULL == m_pTool) {
		return;
	}
	AmdFreeTextStyle* pStyle = AmdFreeTextStyle_Get(m_nTool);
	AmdFreeTextChange ch;
	ch.nProp = nProp;
	switch (nProp) {
	case FT_STYLE_BORDER_COLOR: ch.clr = pStyle->clrBorder; break;
	case FT_STYLE_FILL_COLOR:   ch.clr = pStyle->clrFill; break;
	case FT_STYLE_TEXT_COLOR:   ch.clr = pStyle->clrText; break;
	case FT_STYLE_FONT:         ch.csFont = pStyle->csFont; break;
	case FT_STYLE_SIZE:         ch.fSize = pStyle->fSize; break;
	case FT_STYLE_ALIGN:        ch.nAlign = pStyle->nAlign; break;
	case FT_STYLE_OPACITY:      ch.fOpacity = pStyle->nOpacity / 100.f; break;
	}
	m_pTool->OnPropPaneChanged(ch);
}

void CFreeTextPropPane::OnLButtonUp(UINT nFlags, CPoint point)
{
	CDialogEx::OnLButtonUp(nFlags, point);
}

int CFreeTextPropPane::HitTest(const CPoint& pt) const
{
	if (PinRect().PtInRect(pt)) return FT_HIT_PIN;

	if (m_nPopKind) {
		int n = (m_nPopKind == 1) ? 8 : 16;
		for (int i = 0; i < n; i++) {
			CRect rcWin;
			GetClientRect(rcWin);
			int top = S(ROWS_TOP) + RowCount() * S(ROW_H) + S(4 + 32) + S(TIP_H) + S(8);
			CRect rcItem;
			if (m_nPopKind == 1) {
				int idx = i + m_nPopScroll;
				if (idx >= 12) continue;
				rcItem = CRect(S(8), top + S(24) + i * S(30), rcWin.right - S(8), top + S(24) + i * S(30) + S(30));
			}
			else {
				int col = i % 4, row = i / 4;
				rcItem = CRect(S(8) + col * S(52), top + S(24) + row * S(32),
					S(8) + col * S(52) + S(46), top + S(24) + row * S(32) + S(28));
			}
			if (rcItem.PtInRect(pt)) return FT_HIT_POP + i;
		}
		return FT_HIT_NONE;
	}

	if (FontBoxRect().PtInRect(pt)) return FT_HIT_FONT;
	if (SizeBoxRect().PtInRect(pt)) return FT_HIT_SIZE;

	int nRows = RowCount();
	for (int i = 0; i < nRows; i++) {
		if (m_nOpenRow == i) {
			




			int nCount = StripCount(RowProp(i));
			for (int k = 0; k < nCount; k++) {
				CRect rcItem = (k == nCount - 1) ? RowSwatchRect(i) : StripItemRect(i, k);
				if (rcItem.PtInRect(pt)) return FT_HIT_ITEM + i * 100 + k;
			}
		}
		else if (RowSwatchRect(i).PtInRect(pt)) {
			return FT_HIT_SWATCH + i;
		}
	}
	return FT_HIT_NONE;
}

void CFreeTextPropPane::OnMouseMove(UINT nFlags, CPoint point)
{
	if (!m_bTracking) {
		TRACKMOUSEEVENT tme;
		tme.cbSize = sizeof(tme);
		tme.dwFlags = TME_LEAVE | TME_HOVER;
		tme.hwndTrack = m_hWnd;
		tme.dwHoverTime = 200;
		TrackMouseEvent(&tme);
		m_bTracking = TRUE;
	}

	int nHit = HitTest(point);
	int nHoverRow = (nHit >= FT_HIT_SWATCH && nHit < FT_HIT_ITEM) ? (nHit - FT_HIT_SWATCH) : -1;
	
	if (nHoverRow >= 0 && m_nOpenRow != nHoverRow && !m_nPopKind) {
		m_nOpenRow = nHoverRow;
		Invalidate(FALSE);
	}
	if (m_nOpenRow >= 0 && nHit < FT_HIT_ITEM && nHit != FT_HIT_PIN && nHit != FT_HIT_FONT && nHit != FT_HIT_SIZE) {
		
		if (!RowRect(m_nOpenRow).PtInRect(point)) {
			m_nOpenRow = -1;
			Invalidate(FALSE);
		}
	}

	int nNewHover = nHit;
	if (m_nPopKind && nHit >= FT_HIT_POP) {
		if (m_nPopHover != nHit - FT_HIT_POP) { m_nPopHover = nHit - FT_HIT_POP; Invalidate(FALSE); }
	}
	else if (m_nPopKind && m_nPopHover != -1) { m_nPopHover = -1; Invalidate(FALSE); }

	if (nNewHover != m_nHover) {
		m_nHover = nNewHover;
		Invalidate(FALSE);
	}
	(void)nHoverRow;

	CDialogEx::OnMouseMove(nFlags, point);
}

LRESULT CFreeTextPropPane::OnMouseLeave(WPARAM wParam, LPARAM lParam)
{
	m_bTracking = FALSE;
	m_nHover = FT_HIT_NONE;
	m_nPopHover = -1;
	Invalidate(FALSE);
	return 0;
}

LRESULT CFreeTextPropPane::OnMouseHover(WPARAM wParam, LPARAM lParam)
{
	return 0;
}


int CFreeTextPropPane::OnMouseActivate(CWnd* pDesktopWnd, UINT nHitTest, UINT message)
{
	return MA_NOACTIVATE;
}

void CFreeTextPropPane::OnTimer(UINT_PTR nIDEvent)
{
	if (nIDEvent != 1) {
		CDialogEx::OnTimer(nIDEvent);
		return;
	}
	if (!IsWindowVisible() || m_bPinned) return;

	CPoint pt = _CursorPos();
	CRect rcWin;
	GetWindowRect(rcWin);
	if (rcWin.PtInRect(pt)) return;

	
	CRect rcBtn(rcWin.CenterPoint().x - S(30), rcWin.top - S(48),
		rcWin.CenterPoint().x + S(30), rcWin.top);
	if (rcBtn.PtInRect(pt)) return;

	HideNow();
}

void CFreeTextPropPane::OnShowWindow(BOOL bShow, UINT nStatus)
{
	CDialogEx::OnShowWindow(bShow, nStatus);
	if (bShow) {
		if (m_nTimer == 0) m_nTimer = SetTimer(1, 120, NULL);
	}
	else {
		if (m_nTimer) { KillTimer(1); m_nTimer = 0; }
		m_nOpenRow = -1;
		m_nPopKind = 0;
	}
}

void CFreeTextPropPane::HideNow()
{
	ShowWindow(SW_HIDE);
}



BOOL CFreeTextPropPane::PreTranslateMessage(MSG* pMsg)
{
	if (pMsg->message == WM_MOUSEWHEEL) {
		CPoint pt((short)LOWORD(pMsg->lParam), (short)HIWORD(pMsg->lParam));
		CPoint ptClient = pt;
		ScreenToClient(&ptClient);
		if (m_nPopKind == 1) {
			int delta = GET_WHEEL_DELTA_WPARAM(pMsg->wParam) > 0 ? -1 : 1;
			int nMax = 12 - 8;
			int n = m_nPopScroll + delta;
			if (n < 0) n = 0;
			if (n > nMax) n = nMax;
			if (n != m_nPopScroll) { m_nPopScroll = n; Invalidate(FALSE); }
			return TRUE;
		}
		if (!m_nPopKind && m_nOpenRow >= 0) {
			CRect rcStrip = RowStripRect(m_nOpenRow);
			if (rcStrip.PtInRect(ptClient)) {
				int delta = GET_WHEEL_DELTA_WPARAM(pMsg->wParam) > 0 ? -1 : 1;
				int nCount = StripCount(RowProp(m_nOpenRow)) - 1;
				int nMaxItem = nCount - 6;
				if (nMaxItem < 0) nMaxItem = 0;
				int off = m_nStripOffset[m_nOpenRow] + delta * S(32) * 2;
				int maxOff = nMaxItem * S(32);
				if (off < 0) off = 0;
				if (off > maxOff) off = maxOff;
				if (off != m_nStripOffset[m_nOpenRow]) { m_nStripOffset[m_nOpenRow] = off; Invalidate(FALSE); }
				return TRUE;
			}
		}
	}
	return CDialogEx::PreTranslateMessage(pMsg);
}

void CFreeTextPropPane::OpenPopover(int nKind)
{
	if (nKind == 0) { ClosePopover(); return; }
	m_nPopKind = nKind;
	m_nPopHover = -1;
	m_nPopScroll = 0;
	Relayout();
	Invalidate(FALSE);
}

void CFreeTextPropPane::ClosePopover()
{
	m_nPopKind = 0;
	m_nPopHover = -1;
	m_nPopScroll = 0;
	Relayout();
	Invalidate(FALSE);
}



namespace {
enum
{
	BAR_TEXT = 1, BAR_FONT, BAR_SIZE, BAR_BORDER, BAR_FILL, BAR_THICKNESS,
	BAR_OPACITY, BAR_DUP, BAR_DEL
};
enum
{
	POP_NONE = 0, POP_TEXT_COLOR, POP_BORDER_COLOR, POP_FILL_COLOR, POP_FONT, POP_SIZE,
	POP_OPACITY, POP_THICKNESS, POP_THICK_LIST
};


const int kWidths[8] = { 0, 1, 2, 3, 4, 5, 6, 8 };

const int BAR_H = 44;


CAmdEdt_FreeTextTool* _EditingFtTool(iAmdEdt_App* pApp, IPDF_Annot* pAnnot)
{
	if (NULL == pApp || NULL == pAnnot) {
		return NULL;
	}
	iAmdEdt_Tool* pTool = pApp->GetCurTool();
	CAmdEdt_FreeTextTool* pFt = AmdEdt_AsFreeTextTool(pTool);
	if (pFt && pFt->GetEditingAnnot() == pAnnot) {
		return pFt;
	}
	return NULL;
}

void _PopSize(int nPop, int& w, int& h)
{
	switch (nPop) {
	case POP_FONT: w = 236; h = 22 + 8 * 30 + 10; break;
	case POP_SIZE: w = 222; h = 22 + 4 * 32 + 10; break;
	case POP_OPACITY: w = 230; h = 22 + 40 + 12 + 28 + 12; break;
	case POP_THICKNESS: w = 238; h = 22 + 18 + 36 + 10; break;
	case POP_THICK_LIST: w = 150; h = 22 + 8 * 26 + 8; break;
	default: w = 230; h = 22 + 3 * 36 + 10; break;	
	}
}

void _DrawColorDot(Graphics& g, const CRect& rc, COLORREF clr)
{
	CSkinMgr* pSkin = CSkinMgr::Get();
	SolidBrush b(CL(clr));
	g.FillEllipse(&b, (REAL)rc.left, (REAL)rc.top, (REAL)rc.Width(), (REAL)rc.Height());
	Pen p(pSkin->m_clrFtPanelSwatchBorder, 1.f);
	g.DrawEllipse(&p, (REAL)rc.left, (REAL)rc.top, (REAL)rc.Width() - 1, (REAL)rc.Height() - 1);
	CSkinMgr::DrawText(g, L"A", RectF((REAL)rc.left, (REAL)rc.top, (REAL)rc.Width(), (REAL)rc.Height()),
		TRUE, FALSE, TRUE, _ContrastOn(clr), FONT_MAIN_USED, SPt(12), FontStyleBold);
}
}

BEGIN_MESSAGE_MAP(CFreeTextFormatBar, CDialogEx)
	ON_WM_PAINT()
	ON_WM_ERASEBKGND()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_MESSAGE(WM_MOUSELEAVE, &CFreeTextFormatBar::OnMouseLeave)
	ON_WM_MOUSEACTIVATE()
	ON_WM_TIMER()
	ON_WM_ACTIVATE()
	ON_WM_CAPTURECHANGED()
	ON_WM_SHOWWINDOW()
END_MESSAGE_MAP()

CFreeTextFormatBar::CFreeTextFormatBar(CWnd* pOwner)
	: CDialogEx(IDD_ANNOT_CONTEXT_PANE, pOwner)
{
	m_pApp = NULL;
	m_pHandler = NULL;
	m_pAnnot = NULL;
	m_pPageView = NULL;
	m_nVariant = 0;
	m_nHover = -1;
	m_nPop = 0;
	m_nPopHover = -1;
	m_nPopScroll = 0;
	m_bDragOp = FALSE;
	m_bTracking = FALSE;
	m_nTimer = 0;
	m_style = *AmdFreeTextStyle_Get(0);
}

CFreeTextFormatBar::~CFreeTextFormatBar()
{
}

BOOL CFreeTextFormatBar::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	m_tips.Create(this);
	
	
	
	::SetPropW(m_hWnd, L"AmdPersistentFloatBar", (HANDLE)1);
	theApp.EnableWindowRoundedCorners(GetSafeHwnd(), DWMWCP_ROUND_A);
	ModifyStyleEx(0, WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE);
	
	SetWindowPos(NULL, 0, 0, 0, 0,
		SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);

	UINT uIDs[] = { IDC_BTN_COPY, IDC_BTN_DELETE, IDC_BTN_COMMENT, IDC_BTN_PROPERTY };
	for (int i = 0; i < 4; i++) {
		CWnd* p = GetDlgItem(uIDs[i]);
		if (p) p->ShowWindow(SW_HIDE);
	}
	return TRUE;
}

int CFreeTextFormatBar::BuildButtons(std::vector<BarBtn>& vBtns, std::vector<int>& vSeps) const
{
	vBtns.clear();
	vSeps.clear();

	int x = S(8);
	int y = S(6);
	int s = S(32);
	int gap = S(2);

	auto add = [&](int nId, int w, int h) {
		vBtns.push_back(BarBtn{ nId, CRect(x, y + (s - h) / 2, x + w, y + (s - h) / 2 + h) });
		x += w + gap;
	};

	add(BAR_TEXT, s, s);
	add(BAR_FONT, s, s);
	add(BAR_SIZE, S(66), S(30));
	x += S(5);
	vSeps.push_back(x);
	x += S(4);
	if (m_nVariant != 1) {
		add(BAR_BORDER, s, s);
		add(BAR_FILL, s, s);
		add(BAR_THICKNESS, s, s);
		add(BAR_OPACITY, s, s);
		x += S(4);
		vSeps.push_back(x);
		x += S(4);
	}
	else {
		add(BAR_OPACITY, s, s);
		x += S(4);
		vSeps.push_back(x);
		x += S(4);
	}
	add(BAR_DUP, s, s);
	add(BAR_DEL, s, s);
	x += S(6);
	return x;
}

CRect CFreeTextFormatBar::BarRect() const
{
	std::vector<BarBtn> vB;
	std::vector<int> vS;
	CFreeTextFormatBar* pThis = const_cast<CFreeTextFormatBar*>(this);
	int w = pThis->BuildButtons(vB, vS);
	return CRect(0, 0, w, S(BAR_H));
}

int CFreeTextFormatBar::PopWidth() const
{
	int barW = BarRect().Width();
	if (m_nPop == POP_TEXT_COLOR || m_nPop == POP_BORDER_COLOR || m_nPop == POP_FILL_COLOR) {
		return (barW > S(210)) ? barW : S(210);
	}
	int pw, ph;
	_PopSize(m_nPop, pw, ph);
	int w = S(pw);
	
	
	return (w > barW) ? w : barW;
}

int CFreeTextFormatBar::PopColumns() const
{
	int w = PopWidth();
	int c = (w - S(20) + S(6)) / S(36);
	if (c < 3) {
		c = 3;
	}
	return c;
}

int CFreeTextFormatBar::PopHeight() const
{
	if (m_nPop == POP_TEXT_COLOR || m_nPop == POP_BORDER_COLOR || m_nPop == POP_FILL_COLOR) {
		
		int cols = PopColumns();
		int n = PopItemCount();
		int rows = (n + cols - 1) / cols;
		return S(32) + rows * S(36);
	}
	int pw, ph;
	_PopSize(m_nPop, pw, ph);
	return S(ph);
}

CRect CFreeTextFormatBar::PopRect() const
{
	return CRect(0, S(BAR_H) + S(8), PopWidth(), S(BAR_H) + S(8) + PopHeight());
}

CRect CFreeTextFormatBar::PopItemRect(int i) const
{
	CRect rcPop = PopRect();
	int top = rcPop.top;
	if (m_nPop == POP_FONT) {
		int row = i - m_nPopScroll;
		return CRect(rcPop.left + S(8), top + S(24) + row * S(30), rcPop.right - S(8), top + S(24) + row * S(30) + S(30));
	}
	if (m_nPop == POP_SIZE) {
		
		const int itemW = S(46), itemH = S(28), gapX = S(6), gapY = S(4);
		const int cols = 4;
		const int rows = (PopItemCount() + cols - 1) / cols;
		const int contentW = cols * itemW + (cols - 1) * gapX;
		const int contentH = rows * itemH + (rows - 1) * gapY;
		int startX = rcPop.left + (rcPop.Width() - contentW) / 2;
		int startY = rcPop.top + S(26) + ((PopHeight() - S(26)) - contentH) / 2;
		if (startX < rcPop.left) startX = rcPop.left;
		if (startY < rcPop.top + S(26)) startY = rcPop.top + S(26);
		int col = i % cols, row = i / cols;
		return CRect(startX + col * (itemW + gapX), startY + row * (itemH + gapY),
			startX + col * (itemW + gapX) + itemW, startY + row * (itemH + gapY) + itemH);
	}
	if (m_nPop == POP_OPACITY) {
		const int itemW = S(46), gapX = S(6);
		const int contentW = 4 * itemW + 3 * gapX;
		int startX = rcPop.left + (rcPop.Width() - contentW) / 2;
		if (startX < rcPop.left) startX = rcPop.left;
		return CRect(startX + i * (itemW + gapX), top + S(64),
			startX + i * (itemW + gapX) + itemW, top + S(64) + S(26));
	}
	if (m_nPop == POP_THICK_LIST) {
		return CRect(rcPop.left + S(8), top + S(24) + i * S(26), rcPop.right - S(8), top + S(24) + i * S(26) + S(26));
	}
	if (m_nPop == POP_THICKNESS) {
		return CRect(0, 0, 0, 0);
	}
	
	int cols = PopColumns();
	const int itemW = S(30), gap = S(6), pitch = itemW + gap;
	const int rows = (PopItemCount() + cols - 1) / cols;
	const int contentW = cols * itemW + (cols - 1) * gap;
	const int contentH = rows * itemW + (rows - 1) * gap;
	int startX = rcPop.left + (rcPop.Width() - contentW) / 2;
	int startY = rcPop.top + S(32) + ((PopHeight() - S(32)) - contentH) / 2;
	if (startX < rcPop.left) startX = rcPop.left;
	if (startY < rcPop.top + S(32)) startY = rcPop.top + S(32);
	int col = i % cols, row = i / cols;
	return CRect(startX + col * pitch, startY + row * pitch,
		startX + col * pitch + itemW, startY + row * pitch + itemW);
}

int CFreeTextFormatBar::PopItemCount() const
{
	switch (m_nPop) {
	case POP_TEXT_COLOR:
	case POP_BORDER_COLOR: return 13;	
	case POP_FILL_COLOR: return 10;		
	case POP_FONT: return 12;
	case POP_SIZE: return 16;
	case POP_OPACITY: return 4;
	case POP_THICKNESS: return 0;
	case POP_THICK_LIST: return 8;
	}
	return 0;
}

CSize CFreeTextFormatBar::ContentSize() const
{
	std::vector<BarBtn> vB;
	std::vector<int> vS;
	CFreeTextFormatBar* pThis = const_cast<CFreeTextFormatBar*>(this);
	int barW = pThis->BuildButtons(vB, vS);
	CSize sz(barW, S(BAR_H));
	if (m_nPop) {
		int pw = PopWidth();
		if (pw > sz.cx) sz.cx = pw;
		sz.cy += S(8) + PopHeight();
	}
	return sz;
}

void CFreeTextFormatBar::RelayoutWindow()
{
	if (!m_hWnd) return;
	CSize sz = ContentSize();
	SetWindowPos(NULL, 0, 0, sz.cx, sz.cy,
		SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOREDRAW);
	UpdateTips();
	Invalidate(FALSE);
}

void CFreeTextFormatBar::UpdateTips()
{
	if (!m_hWnd) {
		return;
	}
	m_tips.Clear(this);
	std::vector<BarBtn> vBtns;
	std::vector<int> vSeps;
	BuildButtons(vBtns, vSeps);
	for (size_t i = 0; i < vBtns.size(); i++) {
		UINT uTip = 0;
		switch (vBtns[i].nId) {
		case BAR_TEXT:      uTip = IDS_TIP_PANEL_THUBN_TEXTCOLOR; break;
		case BAR_FONT:      uTip = IDS_TIP_PANEL_THUBN_TEXTFONT; break;
		case BAR_SIZE:      uTip = IDS_TIP_PANEL_THUBN_TEXTFONTSIZE; break;
		case BAR_BORDER:    uTip = IDS_TIP_PANEL_THUBN_ANNOT_STROKECOLOR; break;
		case BAR_FILL:      uTip = IDS_TIP_PANEL_THUBN_ANNOT_FILLCOLOR; break;
		case BAR_THICKNESS: uTip = IDS_TIP_THUBN_ANNOT_LINEWIDTH; break;
		case BAR_OPACITY:   uTip = IDS_TIP_PANEL_THUBN_ANNOT_OPACITY; break;
		case BAR_DUP:       uTip = IDS_TIP_ANNOT_PANE_DUPLICATE; break;
		case BAR_DEL:       uTip = IDS_ANNOT_CONTEXT_PANE_DELETE; break;
		default: break;
		}
		if (uTip) {
			m_tips.Add(this, uTip, vBtns[i].rc);
		}
	}
}

void CFreeTextFormatBar::ReadStyle()
{
	m_style = *AmdFreeTextStyle_Get(m_nVariant);
	if (!m_pAnnot) return;

	unsigned int c = 0;
	if (m_pAnnot->GetColor(c)) m_style.clrBorder = c;
	unsigned int f = 0;
	if (m_pAnnot->GetFillColor(f)) m_style.clrFill = f;
	else m_style.clrFill = CLR_INVALID;
	m_style.nOpacity = (int)(m_pAnnot->GetOpacity() * 100.f + 0.5f);
	m_style.nBorderWidth = m_pAnnot->GetBorderWidth();

	CAmdEdt_FreeTextTool* pTool = _EditingFtTool(m_pApp, m_pAnnot);

	IPDF_Paragraph* pPara = m_pAnnot->StartEditText();
	if (pPara) {
		int n = pPara->CountCarets();
		if (n > 0) {
			
			int iRead = 0;
			if (pTool) {
				int iCaret = pTool->GetCaretIndex();
				
				
				if (iCaret >= 0) {
					int i = iCaret;
					if (i >= n) i = n - 1;
					if (i < 0) i = 0;
					iRead = i;
				}
			}
			m_style.clrText = AmdFtColorrefFromRgb(pPara->GetFontColor(iRead));
			float f2 = pPara->GetFontSize(iRead);
			if (f2 > 0.5f) m_style.fSize = f2;
			m_style.nAlign = pPara->GetAlign(iRead);
			IPDF_Font* pFont = pPara->GetFont(iRead);
			if (pFont) {
				const wchar_t* pName = pFont->GetFamilyName();
				if (pName && pName[0]) m_style.csFont = pName;
			}
		}
	}

	
	
	if (pTool && pTool->IsNewAnnot()) {
		const wchar_t* pText = pPara ? pPara->GetText(-1, -1) : NULL;
		if (NULL == pText || 0 == pText[0]) {
			AmdFreeTextStyle* pDef = AmdFreeTextStyle_Get(m_nVariant);
			m_style.clrText = pDef->clrText;
			m_style.fSize = pDef->fSize;
			m_style.csFont = pDef->csFont;
		}
	}

	
	if (pTool && pTool->HasTypingStyle()) {
		m_style.clrText = pTool->GetTypingTextColor();
		if (pTool->GetTypingFontSize() > 0.5f) m_style.fSize = pTool->GetTypingFontSize();
		if (!pTool->GetTypingFont().IsEmpty()) m_style.csFont = pTool->GetTypingFont();
	}
}

void CFreeTextFormatBar::ApplyChange(const AmdFreeTextChange& ch)
{
	if (!m_pAnnot) return;

	
	CAmdEdt_FreeTextTool* pTool = _EditingFtTool(m_pApp, m_pAnnot);
	if (pTool) {
		pTool->OnPropPaneChanged(ch);
		ReadStyle();
		Invalidate(FALSE);
		return;
	}

	if (!m_pHandler || !m_pPageView) return;
	m_pHandler->ApplyFreeTextChange(m_pAnnot, m_pPageView, ch);
	ReadStyle();
	Invalidate(FALSE);
}

void CFreeTextFormatBar::ShowFor(IPDF_Annot* pAnnot, iAmdEdt_PageView* pPageView)
{
	if (!pAnnot || !pPageView) return;
	m_pAnnot = pAnnot;
	m_pPageView = pPageView;
	m_nVariant = pAnnot->GetFreeTextType();
	m_nPop = 0;
	m_nPopHover = -1;
	m_nHover = -1;
	m_bDragOp = FALSE;

	if (!m_hWnd) {
		CWnd* pOwner = pPageView->GetContainView()->GetWnd();
		if (!Create(IDD_ANNOT_CONTEXT_PANE, pOwner)) return;
	}

	ReadStyle();
	RelayoutWindow();

	CSize sz = ContentSize();
	CRect rcAnnot;
	pPageView->PDFToView(pAnnot->GetRect(), rcAnnot);
	CRect rcClient;
	pPageView->GetContainView()->GetWnd()->GetClientRect(rcClient);

	int left = rcAnnot.CenterPoint().x - sz.cx / 2;
	int top = rcAnnot.top - sz.cy - S(10);
	if (top < S(4)) top = rcAnnot.bottom + S(10);
	if (left < S(4)) left = S(4);
	if (left + sz.cx > rcClient.right - S(4)) left = rcClient.right - S(4) - sz.cx;
	if (top + sz.cy > rcClient.bottom - S(4)) top = rcClient.bottom - S(4) - sz.cy;

	CPoint pt(left, top);
	pPageView->GetContainView()->View_ClientToScreen(pt);
	SetWindowPos(NULL, pt.x, pt.y, sz.cx, sz.cy, SWP_NOZORDER | SWP_NOACTIVATE | SWP_SHOWWINDOW);
	ShowWindow(SW_SHOWNA);
	UpdateWindow();
	RestoreViewFocus();		
	
	SetTimer(2, 60, NULL);

	if (!m_nTimer) m_nTimer = SetTimer(1, 150, NULL);
}



void CFreeTextFormatBar::HideBar()
{
	if (!IsWindow(m_hWnd)) { m_pAnnot = NULL; m_pPageView = NULL; return; }
	ShowWindow(SW_HIDE);
	if (m_nTimer) { KillTimer(1); m_nTimer = 0; }
	m_pAnnot = NULL;
	m_pPageView = NULL;
	m_nPop = 0;
}

void CFreeTextFormatBar::Repaint()
{
	ReadStyle();
	Invalidate(FALSE);
}

void CFreeTextFormatBar::OnPaint()
{
	CPaintDC dc(this);
	CRect rc;
	GetClientRect(rc);
	if (rc.IsRectEmpty()) return;

	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap bmp;
	bmp.CreateCompatibleBitmap(&dc, rc.Width(), rc.Height());
	memDC.SelectObject(&bmp);

	CSkinMgr* pSkin = CSkinMgr::Get();
	{
		Graphics g(memDC.GetSafeHdc());
		g.SetSmoothingMode(SmoothingModeAntiAlias);
		g.SetTextRenderingHint(TextRenderingHintClearTypeGridFit);

		SolidBrush bg(pSkin->m_clrFtPanelBg);
		g.FillRectangle(&bg, 0, 0, rc.Width(), rc.Height());

		std::vector<BarBtn> vBtns;
		std::vector<int> vSeps;
		int barW = BuildButtons(vBtns, vSeps);

		
		
		CRect rcBar(0, 0, rc.Width(), S(BAR_H));
		_FillRound(g, rcBar, S(12), pSkin->m_clrFtPanelBg);
		CRect rcB = rcBar;
		rcB.DeflateRect(0, 0, 1, 1);
		_StrokeRound(g, rcB, S(12), pSkin->m_clrFtPanelBorder);
		(void)barW;

		for (size_t i = 0; i < vSeps.size(); i++) {
			Pen pen(pSkin->m_clrFtPanelDivider, 1.f);
			g.DrawLine(&pen, (REAL)vSeps[i], (REAL)S(13), (REAL)vSeps[i], (REAL)(S(BAR_H) - S(13)));
		}

		for (size_t i = 0; i < vBtns.size(); i++) {
			CRect rcBtn = vBtns[i].rc;
			if ((int)i == m_nHover) {
				_FillRound(g, rcBtn, S(8), pSkin->m_clrFtPanelHover);
			}
			switch (vBtns[i].nId) {
			case BAR_TEXT:
			{
				int s = S(24);
				CRect rcDot(rcBtn.CenterPoint().x - s / 2, rcBtn.CenterPoint().y - s / 2,
					rcBtn.CenterPoint().x - s / 2 + s, rcBtn.CenterPoint().y - s / 2 + s);
				_DrawColorDot(g, rcDot, m_style.clrText);
			}
			break;
			case BAR_FONT:
				CSkinMgr::DrawText(g, L"Aa", RectF((REAL)rcBtn.left, (REAL)rcBtn.top, (REAL)rcBtn.Width(), (REAL)rcBtn.Height()),
					TRUE, FALSE, TRUE, pSkin->m_clrFtPanelText, L"Georgia", SPt(15), FontStyleRegular);
				break;
			case BAR_SIZE:
			{
				_FillRound(g, rcBtn, S(8), pSkin->m_clrFtPanelInnerBg);
				_StrokeRound(g, rcBtn, S(8), pSkin->m_clrFtPanelInnerBorder);
				CString cs;
				cs.Format(L"%.0f", m_style.fSize);
				CSkinMgr::DrawText(g, cs, RectF((REAL)rcBtn.left, (REAL)rcBtn.top,
					(REAL)rcBtn.Width(), (REAL)rcBtn.Height()),
					TRUE, FALSE, TRUE, pSkin->m_clrFtPanelText, FONT_MAIN_USED, SPt(12.5f), FontStyleRegular);
				CRect rcChev(rcBtn.right - S(22), rcBtn.CenterPoint().y - S(7), rcBtn.right - S(8), rcBtn.CenterPoint().y + S(7));
				_DrawIcon(g, FI_CHEV, rcChev, pSkin->m_clrFtPanelTextMuted);
			}
			break;
			case BAR_BORDER:
			{
				int s = S(22);
				CRect rcSw(rcBtn.CenterPoint().x - s / 2, rcBtn.CenterPoint().y - s / 2,
					rcBtn.CenterPoint().x - s / 2 + s, rcBtn.CenterPoint().y - s / 2 + s);
				_DrawSwatch(g, rcSw, m_style.clrBorder, FALSE, TRUE, FALSE, pSkin->m_clrFtPanelBg);
			}
			break;
			case BAR_FILL:
			{
				int s = S(24);
				CRect rcSw(rcBtn.CenterPoint().x - s / 2, rcBtn.CenterPoint().y - s / 2,
					rcBtn.CenterPoint().x - s / 2 + s, rcBtn.CenterPoint().y - s / 2 + s);
				_DrawSwatch(g, rcSw, m_style.clrFill, m_style.clrFill == CLR_INVALID, FALSE, FALSE, pSkin->m_clrFtPanelBg);
			}
			break;
			case BAR_THICKNESS:
				_DrawIcon(g, FI_ALIGN, CRect(rcBtn.CenterPoint().x - S(10), rcBtn.CenterPoint().y - S(10),
					rcBtn.CenterPoint().x + S(10), rcBtn.CenterPoint().y + S(10)), pSkin->m_clrFtPanelText);
				break;
			case BAR_OPACITY:
				_DrawIcon(g, FI_OPACITY, CRect(rcBtn.CenterPoint().x - S(10), rcBtn.CenterPoint().y - S(10),
					rcBtn.CenterPoint().x + S(10), rcBtn.CenterPoint().y + S(10)), pSkin->m_clrFtPanelText);
				break;
			case BAR_DUP:
				_DrawIcon(g, FI_DUP, CRect(rcBtn.CenterPoint().x - S(10), rcBtn.CenterPoint().y - S(10),
					rcBtn.CenterPoint().x + S(10), rcBtn.CenterPoint().y + S(10)), pSkin->m_clrFtPanelText);
				break;
			case BAR_DEL:
			{
				Color c = ((int)i == m_nHover) ? Color(255, 0xF2, 0x69, 0x69) : pSkin->m_clrFtPanelText;
				_DrawIcon(g, FI_TRASH, CRect(rcBtn.CenterPoint().x - S(10), rcBtn.CenterPoint().y - S(10),
					rcBtn.CenterPoint().x + S(10), rcBtn.CenterPoint().y + S(10)), c);
			}
			break;
			}
		}

		if (m_nPop) {
			CRect rcPop = PopRect();
			
			
			g.SetClip(RectF((REAL)rcPop.left, (REAL)rcPop.top,
				(REAL)rcPop.Width(), (REAL)rcPop.Height()));
			_FillRound(g, rcPop, S(10), pSkin->m_clrFtPanelBg);
			CRect rcB = rcPop;
			rcB.DeflateRect(0, 0, 1, 1);
			_StrokeRound(g, rcB, S(10), pSkin->m_clrFtPanelBorder);

			CString csTitle;
			switch (m_nPop) {
			case POP_TEXT_COLOR: csTitle = L"文本颜色"; break;
			case POP_BORDER_COLOR: csTitle = L"外框颜色"; break;
			case POP_FILL_COLOR: csTitle = L"背景颜色"; break;
			case POP_FONT: csTitle = L"字体"; break;
			case POP_SIZE: csTitle = L"字号"; break;
			case POP_OPACITY: csTitle = L"透明度"; break;
			case POP_THICKNESS: csTitle = L"厚度"; break;
			case POP_THICK_LIST: csTitle = L"厚度"; break;
			}
			CSkinMgr::DrawText(g, csTitle, RectF((REAL)(rcPop.left + S(12)), (REAL)(rcPop.top + S(4)),
				(REAL)(rcPop.Width() - S(24)), (REAL)S(20)),
				FALSE, FALSE, TRUE, pSkin->m_clrFtPanelTextMuted, FONT_MAIN_USED, SPt(10.5f), FontStyleRegular);

			int nCount = PopItemCount();
			for (int i = 0; i < nCount; i++) {
				if (m_nPop == POP_THICKNESS || m_nPop == POP_THICK_LIST) {
					break;
				}
				CRect rcItem = PopItemRect(i);
				if (m_nPop == POP_FONT) {
					int idx = i + m_nPopScroll;
					if (idx >= 12) continue;
					if (i == m_nPopHover) _FillRound(g, rcItem, S(6), pSkin->m_clrFtPanelHover);
					CSkinMgr::DrawText(g, kFonts[idx],
						RectF((REAL)rcItem.left, (REAL)rcItem.top, (REAL)(rcItem.Width() - S(28)), (REAL)rcItem.Height()),
						TRUE, TRUE, TRUE, pSkin->m_clrFtPanelText, kFonts[idx], SPt(12.5f), FontStyleRegular);
					if (_SameFont(m_style.csFont, kFonts[idx])) {
						CRect rcChk(rcItem.right - S(24), rcItem.CenterPoint().y - S(7), rcItem.right - S(10), rcItem.CenterPoint().y + S(7));
						_DrawIcon(g, FI_CHECK, rcChk, pSkin->m_clrFtPanelAccent);
					}
				}
				else if (m_nPop == POP_SIZE) {
					BOOL bSel = (kSizes[i] == (int)(m_style.fSize + 0.5f));
					if (i == m_nPopHover || bSel)
						_FillRound(g, rcItem, S(6), bSel ? pSkin->m_clrFtPanelAccent : pSkin->m_clrFtPanelHover);
					CString cs;
					cs.Format(L"%d", kSizes[i]);
					CSkinMgr::DrawText(g, cs, RectF((REAL)rcItem.left, (REAL)rcItem.top, (REAL)rcItem.Width(), (REAL)rcItem.Height()),
						TRUE, FALSE, TRUE, bSel ? Color(255, 255, 255, 255) : pSkin->m_clrFtPanelText,
						FONT_MAIN_USED, SPt(12.5f), FontStyleRegular);
				}
				else if (m_nPop == POP_OPACITY) {
					static const int ops[4] = { 100, 75, 50, 25 };
					BOOL bSel = ((int)(m_style.nOpacity + 0.5f) == ops[i]);
					if (i == m_nPopHover || bSel)
						_FillRound(g, rcItem, S(6), bSel ? pSkin->m_clrFtPanelAccent : pSkin->m_clrFtPanelHover);
					CString cs;
					cs.Format(L"%d%%", ops[i]);
					CSkinMgr::DrawText(g, cs, RectF((REAL)rcItem.left, (REAL)rcItem.top, (REAL)rcItem.Width(), (REAL)rcItem.Height()),
						TRUE, FALSE, TRUE, bSel ? Color(255, 255, 255, 255) : pSkin->m_clrFtPanelText,
						FONT_MAIN_USED, SPt(11.5f), FontStyleRegular);
				}
				else {
					int nLast = (m_nPop == POP_FILL_COLOR) ? 9 : 12;
					if (i == nLast) {
						_DrawWheel(g, rcItem);
						continue;
					}
					BOOL bNone = FALSE, bSel = FALSE;
					COLORREF clr = CLR_INVALID;
					if (m_nPop == POP_FILL_COLOR) {
						if (i == 0) { bNone = TRUE; clr = CLR_INVALID; }
						else clr = kFillColors[i - 1];
						bSel = (m_style.clrFill == clr);
					}
					else if (m_nPop == POP_BORDER_COLOR) {
						clr = kStdColors[i];
						bSel = (m_style.clrBorder == clr);
					}
					else {
						clr = kStdColors[i];
						bSel = (m_style.clrText == clr);
					}
					if (i == m_nPopHover && !bSel) {
						_FillRound(g, CRect(rcItem.left - S(2), rcItem.top - S(2), rcItem.right + S(2), rcItem.bottom + S(2)),
							S(6), pSkin->m_clrFtPanelHover);
					}
					_DrawSwatch(g, rcItem, clr, bNone, FALSE, bSel, pSkin->m_clrFtPanelBg);
				}
			}

			if (m_nPop == POP_OPACITY) {
				int y = rcPop.top + S(46);
				int x0 = rcPop.left + S(12);
				int x1 = rcPop.right - S(52);
				Pen penTrack(pSkin->m_clrFtPanelInnerBorder, (REAL)S(2));
				penTrack.SetLineCap(LineCapRound, LineCapRound, DashCapRound);
				g.DrawLine(&penTrack, (REAL)x0, (REAL)y, (REAL)x1, (REAL)y);
				float frac = m_style.nOpacity / 100.f;
				if (frac < 0) frac = 0;
				if (frac > 1) frac = 1;
				int xk = x0 + (int)((x1 - x0) * frac);
				SolidBrush brAcc(pSkin->m_clrFtPanelAccent);
				g.FillEllipse(&brAcc, (REAL)(xk - S(7)), (REAL)(y - S(7)), (REAL)S(14), (REAL)S(14));
				CString cs;
				cs.Format(L"%d%%", m_style.nOpacity);
				CSkinMgr::DrawText(g, cs, RectF((REAL)(rcPop.right - S(48)), (REAL)(y - S(10)), (REAL)S(40), (REAL)S(20)),
					TRUE, FALSE, TRUE, pSkin->m_clrFtPanelText, FONT_MAIN_USED, SPt(11.5f), FontStyleRegular);
			}

			
			if (m_nPop == POP_THICKNESS) {
				int y = rcPop.top + S(42);
				int x0 = rcPop.left + S(12);
				int x1 = rcPop.right - S(96);
				Pen penTrack(pSkin->m_clrFtPanelInnerBorder, (REAL)S(3));
				penTrack.SetLineCap(LineCapRound, LineCapRound, DashCapRound);
				g.DrawLine(&penTrack, (REAL)x0, (REAL)y, (REAL)x1, (REAL)y);
				float frac = m_style.nBorderWidth / 8.f;
				if (frac < 0) frac = 0;
				if (frac > 1) frac = 1;
				int xk = x0 + (int)((x1 - x0) * frac);
				SolidBrush brAcc(pSkin->m_clrFtPanelAccent);
				g.FillEllipse(&brAcc, (REAL)(xk - S(7)), (REAL)(y - S(7)), (REAL)S(14), (REAL)S(14));

				CRect rcBox(rcPop.right - S(90), rcPop.top + S(24), rcPop.right - S(10), rcPop.top + S(54));
				_FillRound(g, rcBox, S(7), pSkin->m_clrFtPanelInnerBg);
				_StrokeRound(g, rcBox, S(7), pSkin->m_clrFtPanelInnerBorder);
				CString cs;
				cs.Format(L"%d pt", m_style.nBorderWidth);
				CSkinMgr::DrawText(g, cs, RectF((REAL)rcBox.left, (REAL)rcBox.top,
					(REAL)(rcBox.Width() - S(24)), (REAL)rcBox.Height()),
					TRUE, FALSE, TRUE, pSkin->m_clrFtPanelText, FONT_MAIN_USED, SPt(12.5f), FontStyleRegular);
				CRect rcChev(rcBox.right - S(20), rcBox.CenterPoint().y - S(6),
					rcBox.right - S(8), rcBox.CenterPoint().y + S(6));
				_DrawIcon(g, FI_CHEV, rcChev, pSkin->m_clrFtPanelTextMuted);
			}

			
			if (m_nPop == POP_THICK_LIST) {
				for (int i = 0; i < 8; i++) {
					CRect rcItem = PopItemRect(i);
					BOOL bSel = (kWidths[i] == m_style.nBorderWidth);
					if (i == m_nPopHover || bSel) {
						_FillRound(g, rcItem, S(6), bSel ? pSkin->m_clrFtPanelAccent : pSkin->m_clrFtPanelHover);
					}
					CString cs;
					cs.Format(L"%d pt", kWidths[i]);
					CSkinMgr::DrawText(g, cs, RectF((REAL)(rcItem.left + S(10)), (REAL)rcItem.top,
						(REAL)(rcItem.Width() - S(20)), (REAL)rcItem.Height()),
						TRUE, FALSE, TRUE, bSel ? Color(255, 255, 255, 255) : pSkin->m_clrFtPanelText,
						FONT_MAIN_USED, SPt(12.5f), FontStyleRegular);
				}
			}
			g.ResetClip();
		}
	}

	dc.BitBlt(0, 0, rc.Width(), rc.Height(), &memDC, 0, 0, SRCCOPY);
	bmp.DeleteObject();
	memDC.DeleteDC();
}

BOOL CFreeTextFormatBar::OnEraseBkgnd(CDC* pDC)
{
	CRect rc;
	GetClientRect(&rc);
	pDC->FillSolidRect(&rc, CSkinMgr::Get()->m_clrFtPanelBg.ToCOLORREF());
	return TRUE;
}


void CFreeTextFormatBar::RefreshStyle()
{
	ReadStyle();
	Invalidate(FALSE);
}

void CFreeTextFormatBar::RestoreViewFocus()
{
	if (NULL == m_pPageView || NULL == m_pPageView->GetContainView()) {
		return;
	}
	CWnd* pView = m_pPageView->GetContainView()->GetWnd();
	if (pView && pView->GetSafeHwnd() && CWnd::GetFocus() != pView) {
		pView->SetFocus();
	}
}

int CFreeTextFormatBar::HitBarButton(const CPoint& pt) const
{
	std::vector<BarBtn> vBtns;
	std::vector<int> vSeps;
	const_cast<CFreeTextFormatBar*>(this)->BuildButtons(vBtns, vSeps);
	for (size_t i = 0; i < vBtns.size(); i++) {
		if (vBtns[i].rc.PtInRect(pt)) return (int)i;
	}
	return -1;
}

int CFreeTextFormatBar::HitPopItem(const CPoint& pt) const
{
	if (!m_nPop) return -1;
	int n = PopItemCount();
	for (int i = 0; i < n; i++) {
		if (m_nPop == POP_FONT && (i + m_nPopScroll) >= 12) continue;
		if (PopItemRect(i).PtInRect(pt)) return i;
	}
	return -1;
}

BOOL CFreeTextFormatBar::HitSlider(const CPoint& pt) const
{
	CRect rcPop = PopRect();
	if (m_nPop == POP_OPACITY) {
		int y = rcPop.top + S(46);
		return abs(pt.y - y) <= S(10) && pt.x >= rcPop.left + S(8) && pt.x <= rcPop.right - S(48);
	}
	if (m_nPop == POP_THICKNESS) {
		int y = rcPop.top + S(42);
		return abs(pt.y - y) <= S(10) && pt.x >= rcPop.left + S(8) && pt.x <= rcPop.right - S(92);
	}
	return FALSE;
}

BOOL CFreeTextFormatBar::HitWidthBox(const CPoint& pt) const
{
	if (m_nPop != POP_THICKNESS) return FALSE;
	CRect rcPop = PopRect();
	CRect rcBox(rcPop.right - S(92), rcPop.top + S(22), rcPop.right - S(8), rcPop.top + S(56));
	return rcBox.PtInRect(pt);
}

void CFreeTextFormatBar::SetWidthByX(int x)
{
	CRect rcPop = PopRect();
	int x0 = rcPop.left + S(12);
	int x1 = rcPop.right - S(96);
	if (x1 <= x0) return;
	float f = (float)(x - x0) / (float)(x1 - x0);
	if (f < 0.f) f = 0.f;
	if (f > 1.f) f = 1.f;
	m_style.nBorderWidth = (int)(f * 8.f + 0.5f);
	Invalidate(FALSE);
}

void CFreeTextFormatBar::ApplyWidthDrag()
{
	AmdFreeTextChange ch;
	ch.nProp = FT_STYLE_BORDER_WIDTH;
	ch.fSize = (float)m_style.nBorderWidth;
	ApplyChange(ch);
}

void CFreeTextFormatBar::SetOpacityByX(int x)
{
	CRect rcPop = PopRect();
	int x0 = rcPop.left + S(12);
	int x1 = rcPop.right - S(52);
	if (x1 <= x0) return;
	float f = (float)(x - x0) / (float)(x1 - x0);
	if (f < 0.f) f = 0.f;
	if (f > 1.f) f = 1.f;
	m_style.nOpacity = (int)(f * 100.f + 0.5f);
	Invalidate(FALSE);
}

void CFreeTextFormatBar::OnLButtonDown(UINT nFlags, CPoint point)
{
	RestoreViewFocus();
	int nBtn = HitBarButton(point);
	if (nBtn >= 0) {
		std::vector<BarBtn> vBtns;
		std::vector<int> vSeps;
		BuildButtons(vBtns, vSeps);
		int nId = vBtns[nBtn].nId;
		switch (nId) {
		case BAR_TEXT: OpenPop(m_nPop == POP_TEXT_COLOR ? 0 : POP_TEXT_COLOR); break;
		case BAR_BORDER: OpenPop(m_nPop == POP_BORDER_COLOR ? 0 : POP_BORDER_COLOR); break;
		case BAR_FILL: OpenPop(m_nPop == POP_FILL_COLOR ? 0 : POP_FILL_COLOR); break;
		case BAR_FONT: OpenPop(m_nPop == POP_FONT ? 0 : POP_FONT); break;
		case BAR_SIZE: OpenPop(m_nPop == POP_SIZE ? 0 : POP_SIZE); break;
		case BAR_OPACITY: OpenPop(m_nPop == POP_OPACITY ? 0 : POP_OPACITY); break;
		case BAR_THICKNESS:
			OpenPop(m_nPop == POP_THICKNESS ? 0 : POP_THICKNESS);
			break;
		case BAR_DUP:
			
			if (m_pHandler) m_pHandler->DuplicateFreeText(m_pAnnot, m_pPageView);
			break;
		case BAR_DEL:
		{
			
			
			IPDF_Annot* pDelAnnot = m_pAnnot;
			iAmdEdt_PageView* pDelView = m_pPageView;
			CAmdEdt_FreeTextTool* pTool = _EditingFtTool(m_pApp, pDelAnnot);
			BOOL bAlive = TRUE;
			if (pTool) {
				bAlive = pTool->StopEditingForBar();	
			}
			if (bAlive && m_pHandler && pDelAnnot && pDelView) {
				m_pHandler->DeleteFreeText(pDelAnnot, pDelView);
			}
			HideBar();
		}
		break;
		}
		return;
	}

	if (HitWidthBox(point)) {
		OpenPop(POP_THICK_LIST);
		return;
	}
	if (HitSlider(point)) {
		if (m_nPop == POP_THICKNESS) {
			if (m_bDragWidth) ApplyWidthDrag();
			m_bDragWidth = TRUE;
			SetCapture();
			SetWidthByX(point.x);
			return;
		}
		if (m_bDragOp) {
			
			ApplyOpacityDrag();
		}
		m_bDragOp = TRUE;
		SetCapture();		
		SetOpacityByX(point.x);
		return;
	}

	int nItem = HitPopItem(point);
	if (nItem >= 0) {
		AmdFreeTextChange ch;
		if (m_nPop == POP_THICK_LIST) {
			if (nItem >= 0 && nItem < 8) {
				m_style.nBorderWidth = kWidths[nItem];
				AmdFreeTextChange chw;
				chw.nProp = FT_STYLE_BORDER_WIDTH;
				chw.fSize = (float)m_style.nBorderWidth;
				ApplyChange(chw);
				OpenPop(POP_THICKNESS);
			}
			return;
		}
		switch (m_nPop) {
		case POP_TEXT_COLOR:
		case POP_BORDER_COLOR:
		case POP_FILL_COLOR:
		{
			int nLast = (m_nPop == POP_FILL_COLOR) ? 9 : 12;
			if (nItem == nLast) {
				COLORREF clrInit = (m_nPop == POP_BORDER_COLOR) ? m_style.clrBorder
					: (m_nPop == POP_FILL_COLOR) ? (m_style.clrFill == CLR_INVALID ? RGB(255, 255, 255) : m_style.clrFill)
					: m_style.clrText;
				CColorDialog dlg(clrInit, CC_FULLOPEN, this);
				if (dlg.DoModal() == IDOK) {
					ch.nProp = (m_nPop == POP_BORDER_COLOR) ? FT_STYLE_BORDER_COLOR
						: (m_nPop == POP_FILL_COLOR) ? FT_STYLE_FILL_COLOR : FT_STYLE_TEXT_COLOR;
					ch.clr = dlg.GetColor();
					ApplyChange(ch);
				}
				return;
			}
			if (m_nPop == POP_FILL_COLOR) {
				ch.nProp = FT_STYLE_FILL_COLOR;
				ch.clr = (nItem == 0) ? CLR_INVALID : kFillColors[nItem - 1];
			}
			else if (m_nPop == POP_BORDER_COLOR) {
				ch.nProp = FT_STYLE_BORDER_COLOR;
				ch.clr = kStdColors[nItem];
			}
			else {
				ch.nProp = FT_STYLE_TEXT_COLOR;
				ch.clr = kStdColors[nItem];
			}
			ApplyChange(ch);
			ClosePop();
		}
		break;
		case POP_FONT:
		{
			int idx = nItem + m_nPopScroll;
			if (idx < 12) {
				ch.nProp = FT_STYLE_FONT;
				ch.csFont = kFonts[idx];
				ApplyChange(ch);
				ClosePop();
			}
		}
		break;
		case POP_SIZE:
			ch.nProp = FT_STYLE_SIZE;
			ch.fSize = (float)kSizes[nItem];
			ApplyChange(ch);
			ClosePop();
			break;
		case POP_OPACITY:
		{
			static const int ops[4] = { 100, 75, 50, 25 };
			ch.nProp = FT_STYLE_OPACITY;
			ch.fOpacity = ops[nItem] / 100.f;
			ApplyChange(ch);
		}
		break;
		}
		return;
	}

	if (m_nPop) ClosePop();
	CDialogEx::OnLButtonDown(nFlags, point);
}

void CFreeTextFormatBar::OnLButtonUp(UINT nFlags, CPoint point)
{
	RestoreViewFocus();
	if (m_bDragOp) {
		m_bDragOp = FALSE;
		if (CWnd::GetCapture() == this) {
			ReleaseCapture();
		}
		ApplyOpacityDrag();
	}
	if (m_bDragWidth) {
		m_bDragWidth = FALSE;
		if (CWnd::GetCapture() == this) {
			ReleaseCapture();
		}
		ApplyWidthDrag();
	}
	CDialogEx::OnLButtonUp(nFlags, point);
}


void CFreeTextFormatBar::ApplyOpacityDrag()
{
	if (!m_pHandler || !m_pAnnot) {
		return;
	}
	AmdFreeTextChange ch;
	ch.nProp = FT_STYLE_OPACITY;
	ch.fOpacity = m_style.nOpacity / 100.f;
	ApplyChange(ch);
}


void CFreeTextFormatBar::OnCaptureChanged(CWnd* pWnd)
{
	if (m_bDragOp) {
		m_bDragOp = FALSE;
		ApplyOpacityDrag();
	}
	if (m_bDragWidth) {
		m_bDragWidth = FALSE;
		ApplyWidthDrag();
	}
	CDialogEx::OnCaptureChanged(pWnd);
}

void CFreeTextFormatBar::OnMouseMove(UINT nFlags, CPoint point)
{
	if (!m_bTracking) {
		TRACKMOUSEEVENT tme;
		tme.cbSize = sizeof(tme);
		tme.dwFlags = TME_LEAVE;
		tme.hwndTrack = m_hWnd;
		TrackMouseEvent(&tme);
		m_bTracking = TRUE;
	}

	if (m_bDragOp) {
		SetOpacityByX(point.x);
		return;
	}
	if (m_bDragWidth) {
		SetWidthByX(point.x);
		return;
	}

	int nHover = HitBarButton(point);
	int nPopHover = HitPopItem(point);
	if (nHover != m_nHover || nPopHover != m_nPopHover) {
		m_nHover = nHover;
		m_nPopHover = nPopHover;
		Invalidate(FALSE);
	}
	CDialogEx::OnMouseMove(nFlags, point);
}

LRESULT CFreeTextFormatBar::OnMouseLeave(WPARAM wParam, LPARAM lParam)
{
	m_bTracking = FALSE;
	m_nHover = -1;
	m_nPopHover = -1;
	Invalidate(FALSE);
	return 0;
}


int CFreeTextFormatBar::OnMouseActivate(CWnd* pDesktopWnd, UINT nHitTest, UINT message)
{
	return MA_NOACTIVATE;
}

void CFreeTextFormatBar::OnTimer(UINT_PTR nIDEvent)
{
	if (nIDEvent == 2) {
		KillTimer(2);
		RestoreViewFocus();
		return;
	}
	if (nIDEvent != 1) {
		CDialogEx::OnTimer(nIDEvent);
		return;
	}
	if (!m_pApp || !m_pAnnot || !m_pPageView) {
		HideBar();
		return;
	}
	iAmdEdt_Document* pDoc = m_pPageView->GetDocument();
	BOOL bEditing = (_EditingFtTool(m_pApp, m_pAnnot) != NULL);
	if (!pDoc || pDoc != m_pApp->GetCurDoc()
		|| (!bEditing && !pDoc->IsAnnotSelected(m_pAnnot))) {
		HideBar();
		return;
	}
	CSize sz = ContentSize();
	
	
	int barW = BarRect().Width();
	int barH = S(BAR_H);
	CRect rcAnnot;
	m_pPageView->PDFToView(m_pAnnot->GetRect(), rcAnnot);
	CRect rcClient;
	m_pPageView->GetContainView()->GetWnd()->GetClientRect(rcClient);
	int left = rcAnnot.CenterPoint().x - barW / 2;
	int top = rcAnnot.top - barH - S(10);
	if (top < S(4)) top = rcAnnot.bottom + S(10);
	if (left < S(4)) left = S(4);
	if (left + barW > rcClient.right - S(4)) left = rcClient.right - S(4) - barW;
	if (top + barH > rcClient.bottom - S(4)) top = rcClient.bottom - S(4) - barH;
	CPoint pt(left, top);
	m_pPageView->GetContainView()->View_ClientToScreen(pt);
	CRect rcWin;
	GetWindowRect(rcWin);
	if (rcWin.left != pt.x || rcWin.top != pt.y ||
		rcWin.Width() != sz.cx || rcWin.Height() != sz.cy) {
		SetWindowPos(NULL, pt.x, pt.y, sz.cx, sz.cy,
			SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOREDRAW);
		Invalidate(FALSE);
	}
}

void CFreeTextFormatBar::OnActivate(UINT nState, CWnd* pWndOther, BOOL bMinimized)
{
	CDialogEx::OnActivate(nState, pWndOther, bMinimized);
	
	if (nState != WA_INACTIVE) {
		RestoreViewFocus();
	}
}

void CFreeTextFormatBar::OnShowWindow(BOOL bShow, UINT nStatus)
{
	CDialogEx::OnShowWindow(bShow, nStatus);
	if (!bShow && m_nTimer) { KillTimer(1); m_nTimer = 0; }
}

void CFreeTextFormatBar::OpenPop(int nPop)
{
	m_nPop = nPop;
	m_nPopHover = -1;
	m_nPopScroll = 0;
	RelayoutWindow();
	Invalidate(FALSE);
}

void CFreeTextFormatBar::ClosePop()
{
	m_nPop = 0;
	m_nPopHover = -1;
	m_nPopScroll = 0;
	RelayoutWindow();
	Invalidate(FALSE);
}

BOOL CFreeTextFormatBar::PreTranslateMessage(MSG* pMsg)
{
	m_tips.Relay(pMsg);
	if (pMsg->message == WM_MOUSEWHEEL && m_nPop == POP_FONT) {
		int delta = GET_WHEEL_DELTA_WPARAM(pMsg->wParam) > 0 ? -1 : 1;
		int n = m_nPopScroll + delta;
		if (n < 0) n = 0;
		if (n > 4) n = 4;
		if (n != m_nPopScroll) { m_nPopScroll = n; Invalidate(FALSE); }
		return TRUE;
	}
	return CDialogEx::PreTranslateMessage(pMsg);
}



namespace {

const int kMsPaneW = 336;
const int kMsHeadH = 46;
const int kMsRowH = 48;
const int kMsRowsTop = kMsHeadH + 7;
const int kMsBarH = 44;

const int kMsOpacityPreset[4] = { 100, 75, 50, 25 };


enum { MRK_BORDER = 1, MRK_FILL, MRK_WIDTH, MRK_OPACITY };


enum { MH_NONE = 0, MH_PIN = 1 };
const int MH_SWATCH = 100;		
const int MH_ITEM = 1000;		
const int MH_SLIDER = 5000;		
const int MH_BOX = 6000;		
const int MH_LISTITEM = 7000;	

CString MsTitle(int nType)
{
	if (nType == 1) return L"距离工具";
	if (nType == 2) return L"周长工具";
	return L"面积工具";
}

int MsSettingType(int nType)
{
	if (nType == 1) return ANNOT_TYPE_LINE;
	if (nType == 2) return ANNOT_TYPE_POLYLINE;
	return ANNOT_TYPE_POLYGON;
}

const char* MsSelSubType(int nType)
{
	if (nType == 1) return "Annot_Line";
	if (nType == 2) return "Annot_PolyLine";
	return "Annot_Polygon";
}

void _DrawCheckerTrack(Graphics& g, const CRect& rc, Color base, Color sq)
{
	SolidBrush b(base);
	g.FillRectangle(&b, (REAL)rc.left, (REAL)rc.top, (REAL)rc.Width(), (REAL)rc.Height());
	SolidBrush bs(sq);
	int c = S(6);
	for (int y = rc.top, row = 0; y < rc.bottom; y += c, row++) {
		for (int x = rc.left, col = 0; x < rc.right; x += c, col++) {
			if (((row + col) & 1) == 0) {
				continue;
			}
			int w = min(c, rc.right - x);
			int h = min(c, rc.bottom - y);
			g.FillRectangle(&bs, (REAL)x, (REAL)y, (REAL)w, (REAL)h);
		}
	}
}

} 

BEGIN_MESSAGE_MAP(CMeasurePropPane, CDialogEx)
	ON_WM_PAINT()
	ON_WM_ERASEBKGND()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_MESSAGE(WM_MOUSELEAVE, &CMeasurePropPane::OnMouseLeave)
	ON_WM_MOUSEACTIVATE()
	ON_WM_TIMER()
	ON_WM_SHOWWINDOW()
END_MESSAGE_MAP()

CMeasurePropPane::CMeasurePropPane(CWnd* pOwner)
	: CDialogEx(IDD_ANNOT_CONTEXT_PANE, pOwner)
{
	m_nType = 1;
	m_bPinned = FALSE;
	m_nHover = MH_NONE;
	m_nOpenRow = -1;
	m_nPopKind = 0;
	m_nPopHover = -1;
	m_bDragWidth = FALSE;
	m_bDragOpacity = FALSE;
	m_bTracking = FALSE;
	m_nTimer = 0;
	m_clrBorder = RGB(0, 0, 0);
	m_clrFill = CLR_INVALID;
	m_nWidth = 1;
	m_nOpacity = 100;
}

CMeasurePropPane::~CMeasurePropPane()
{
}

BOOL CMeasurePropPane::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	theApp.EnableWindowRoundedCorners(GetSafeHwnd(), DWMWCP_ROUND_A);
	ModifyStyleEx(0, WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE);
	SetWindowPos(NULL, 0, 0, 0, 0,
		SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);

	UINT uIDs[] = { IDC_BTN_COPY, IDC_BTN_DELETE, IDC_BTN_COMMENT, IDC_BTN_PROPERTY };
	for (int i = 0; i < 4; i++) {
		CWnd* p = GetDlgItem(uIDs[i]);
		if (p) p->ShowWindow(SW_HIDE);
	}
	return TRUE;
}

void CMeasurePropPane::SetMeasureType(int nType)
{
	m_nType = (nType >= 1 && nType <= 3) ? nType : 1;
	m_nOpenRow = -1;
	m_nPopKind = 0;
	LoadValues();
	Relayout();
	if (m_hWnd) Invalidate();
}

int CMeasurePropPane::nSettingType() const
{
	return MsSettingType(m_nType);
}

CAmdEdt_AnnotSetting* CMeasurePropPane::Setting() const
{
	return CAmdEdt_AnnotsModule::GetSettingMgr()->GetSetting(nSettingType());
}

void CMeasurePropPane::LoadValues()
{
	int nT = nSettingType();
	unsigned int cur = theApp.GetAnnotCurrentColor(nT);
	CAmdEdt_AnnotSetting* pSet = Setting();

	m_clrBorder = ((unsigned int)-1 == cur)
		? (pSet ? pSet->m_clrBorder : RGB(0, 0, 0))
		: (COLORREF)cur;
	if (pSet && (DWORD)-1 != pSet->m_clrFill) {
		m_clrFill = pSet->m_clrFill;
	}
	else {
		m_clrFill = CLR_INVALID;
	}
	m_nWidth = (pSet && pSet->m_nBorderWidth > 0) ? pSet->m_nBorderWidth : 1;
	m_nOpacity = pSet ? (int)(pSet->m_fOpacity * 100.f + 0.5f) : 100;
	if (m_nOpacity <= 0) {
		m_nOpacity = 100;
	}
}

int CMeasurePropPane::RowCount() const
{
	return (m_nType == 3) ? 4 : 3;
}

int CMeasurePropPane::RowKind(int iRow) const
{
	if (m_nType == 3) {
		static const int kinds[4] = { MRK_BORDER, MRK_FILL, MRK_WIDTH, MRK_OPACITY };
		return kinds[iRow];
	}
	static const int kinds[3] = { MRK_BORDER, MRK_WIDTH, MRK_OPACITY };
	return kinds[iRow];
}

CRect CMeasurePropPane::RowRect(int iRow) const
{
	int w = S(kMsPaneW);
	int y = S(kMsRowsTop) + iRow * S(kMsRowH);
	return CRect(S(8), y, w - S(8), y + S(kMsRowH));
}

CRect CMeasurePropPane::RowIconRect(int iRow) const
{
	CRect rc = RowRect(iRow);
	int s = S(18);
	return CRect(rc.left + S(12), rc.CenterPoint().y - s / 2, rc.left + S(12) + s, rc.CenterPoint().y - s / 2 + s);
}

CRect CMeasurePropPane::RowSwatchRect(int iRow) const
{
	CRect rc = RowRect(iRow);
	int s = S(24);
	return CRect(rc.right - S(12) - s, rc.CenterPoint().y - s / 2, rc.right - S(12), rc.CenterPoint().y - s / 2 + s);
}

CRect CMeasurePropPane::SliderRect(int iRow) const
{
	CRect rc = RowRect(iRow);
	int w = S(kMsPaneW);
	return CRect(S(44), rc.CenterPoint().y - S(10), w - S(14) - S(66) - S(10), rc.CenterPoint().y + S(10));
}

CRect CMeasurePropPane::ValueBoxRect(int iRow) const
{
	CRect rc = RowRect(iRow);
	int w = S(kMsPaneW);
	return CRect(w - S(14) - S(66), rc.CenterPoint().y - S(15), w - S(14), rc.CenterPoint().y + S(15));
}

CRect CMeasurePropPane::PinRect() const
{
	int w = S(kMsPaneW);
	return CRect(w - S(38), S(8), w - S(8), S(38));
}

CRect CMeasurePropPane::WindowRectForContent() const
{
	int w = S(kMsPaneW);
	int h = S(kMsRowsTop) + RowCount() * S(kMsRowH) + S(8);
	if (m_nPopKind) {
		int rows = (m_nPopKind == 1) ? 8 : 4;
		h += S(8) + S(22) + rows * S(26) + S(8);
	}
	return CRect(0, 0, w, h);
}

void CMeasurePropPane::Relayout()
{
	if (!m_hWnd) return;
	CRect rc = WindowRectForContent();
	SetWindowPos(NULL, 0, 0, rc.Width(), rc.Height(), SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
}

void CMeasurePropPane::HideNow()
{
	ShowWindow(SW_HIDE);
}


void CMeasurePropPane::OnShowWindow(BOOL bShow, UINT nStatus)
{
	CDialogEx::OnShowWindow(bShow, nStatus);
	if (bShow) {
		if (m_nTimer == 0) m_nTimer = SetTimer(1, 120, NULL);
	}
	else {
		if (m_nTimer) { KillTimer(1); m_nTimer = 0; }
		m_nOpenRow = -1;
		m_nPopKind = 0;
	}
}

void CMeasurePropPane::OnTimer(UINT_PTR nIDEvent)
{
	if (nIDEvent != 1) {
		CDialogEx::OnTimer(nIDEvent);
		return;
	}
	if (!IsWindowVisible() || m_bPinned) return;

	CPoint pt;
	::GetCursorPos(&pt);
	CRect rcWin;
	GetWindowRect(rcWin);
	if (rcWin.PtInRect(pt)) return;
	CRect rcBtn(rcWin.CenterPoint().x - S(30), rcWin.top - S(48),
		rcWin.CenterPoint().x + S(30), rcWin.top);
	if (rcBtn.PtInRect(pt)) return;
	HideNow();
}

int CMeasurePropPane::OnMouseActivate(CWnd* pDesktopWnd, UINT nHitTest, UINT message)
{
	return MA_NOACTIVATE;
}

void CMeasurePropPane::OnPaint()
{
	CPaintDC dc(this);
	CRect rc;
	GetClientRect(rc);
	if (rc.IsRectEmpty()) return;

	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap bmp;
	bmp.CreateCompatibleBitmap(&dc, rc.Width(), rc.Height());
	memDC.SelectObject(&bmp);

	CSkinMgr* pSkin = CSkinMgr::Get();
	{
		Graphics g(memDC.GetSafeHdc());
		g.SetSmoothingMode(SmoothingModeAntiAlias);
		g.SetTextRenderingHint(TextRenderingHintClearTypeGridFit);

		SolidBrush bg(pSkin->m_clrFtPanelBg);
		g.FillRectangle(&bg, 0, 0, rc.Width(), rc.Height());
		CRect rcB = rc;
		rcB.DeflateRect(0, 0, 1, 1);
		_StrokeRound(g, rcB, S(10), pSkin->m_clrFtPanelBorder);

		
		CSkinMgr::DrawText(g, MsTitle(m_nType),
			RectF((REAL)S(14), 0, (REAL)(rc.Width() - S(56)), (REAL)S(kMsHeadH)),
			FALSE, FALSE, TRUE, pSkin->m_clrFtPanelText, FONT_MAIN_USED, SPt(15), FontStyleBold);
		CRect rcPin = PinRect();
		if (m_nHover == MH_PIN || m_bPinned) {
			_FillRound(g, rcPin, S(7), pSkin->m_clrFtPanelHover);
		}
		_DrawIcon(g, m_bPinned ? FI_CLOSE : FI_PIN, rcPin, pSkin->m_clrFtPanelAccent);

		Pen penDiv(pSkin->m_clrFtPanelDivider, 1.f);
		g.DrawLine(&penDiv, (REAL)S(12), (REAL)S(kMsHeadH), (REAL)(rc.Width() - S(12)), (REAL)S(kMsHeadH));

		
		int nRows = RowCount();
		for (int i = 0; i < nRows; i++) {
			CRect rcRow = RowRect(i);
			int nKind = RowKind(i);
			BOOL bOpen = (m_nOpenRow == i);

			if (bOpen) _FillRound(g, rcRow, S(7), pSkin->m_clrFtPanelHover);

			int nIcon = (nKind == MRK_BORDER) ? FI_BORDER
				: (nKind == MRK_FILL) ? FI_FILL
				: (nKind == MRK_WIDTH) ? FI_ALIGN : FI_OPACITY;
			_DrawIcon(g, nIcon, RowIconRect(i), pSkin->m_clrFtPanelText);

			if (nKind == MRK_BORDER || nKind == MRK_FILL) {
				if (!bOpen) {
					CString csLabel = (nKind == MRK_BORDER) ? L"外框颜色" : L"填充颜色";
					CSkinMgr::DrawText(g, csLabel, RectF((REAL)(rcRow.left + S(38)), (REAL)rcRow.top,
						(REAL)(rcRow.Width() - S(60)), (REAL)rcRow.Height()),
						FALSE, FALSE, TRUE, pSkin->m_clrFtPanelText, FONT_MAIN_USED, SPt(13), FontStyleRegular);

					CRect rcSw = RowSwatchRect(i);
					if (nKind == MRK_FILL) {
						_DrawSwatch(g, rcSw, m_clrFill, m_clrFill == CLR_INVALID, FALSE, FALSE, pSkin->m_clrFtPanelBg);
					}
					else {
						_DrawSwatch(g, rcSw, m_clrBorder, FALSE, TRUE, FALSE, pSkin->m_clrFtPanelBg);
					}
				}
				else {
					CRect rcStrip = RowSwatchRect(i);
					rcStrip.left = rcRow.left + S(38);
					rcStrip.right = rcRow.right - S(12) - S(30);
					GraphicsState st = g.Save();
					g.SetClip(RectF((REAL)rcStrip.left, (REAL)rcStrip.top, (REAL)rcStrip.Width(), (REAL)rcStrip.Height()));
					int nColors = (nKind == MRK_FILL) ? 9 : 12;	
					int s = S(24);
					for (int k = 0; k < nColors; k++) {
						int x = rcStrip.left + S(4) + k * S(32);
						CRect rcItem(x, rcStrip.CenterPoint().y - s / 2, x + s, rcStrip.CenterPoint().y - s / 2 + s);
						if (rcItem.left < rcStrip.left || rcItem.right > rcStrip.right) continue;
						COLORREF clr = (nKind == MRK_FILL)
							? (k == 0 ? CLR_INVALID : kFillColors[k - 1])
							: kStdColors[k];
						BOOL bSel = (nKind == MRK_FILL) ? (m_clrFill == clr) : (m_clrBorder == clr);
						_DrawSwatch(g, rcItem, clr, k == 0 && nKind == MRK_FILL, FALSE, bSel, pSkin->m_clrFtPanelBg);
					}
					g.Restore(st);
					CRect rcWheel = RowSwatchRect(i);
					_DrawWheel(g, rcWheel);
				}
			}
			else {
				
				CRect rcSlider = SliderRect(i);
				int y = rcSlider.CenterPoint().y;
				if (nKind == MRK_OPACITY) {
					CRect rcTrack = rcSlider;
					rcTrack.top = y - S(4);
					rcTrack.bottom = y + S(4);
					_DrawCheckerTrack(g, rcTrack, Color(255, 0x2A, 0x2A, 0x2A), Color(255, 0x4A, 0x4A, 0x4A));
				}
				else {
					Pen penTrack(pSkin->m_clrFtPanelInnerBorder, (REAL)S(3));
					penTrack.SetLineCap(LineCapRound, LineCapRound, DashCapRound);
					g.DrawLine(&penTrack, (REAL)rcSlider.left, (REAL)y, (REAL)rcSlider.right, (REAL)y);
				}
				float frac = (nKind == MRK_OPACITY) ? (m_nOpacity / 100.f) : (m_nWidth / 8.f);
				if (frac < 0) frac = 0;
				if (frac > 1) frac = 1;
				int xk = rcSlider.left + (int)((rcSlider.Width()) * frac);
				SolidBrush brAcc(pSkin->m_clrFtPanelAccent);
				g.FillEllipse(&brAcc, (REAL)(xk - S(7)), (REAL)(y - S(7)), (REAL)S(14), (REAL)S(14));

				CRect rcBox = ValueBoxRect(i);
				_FillRound(g, rcBox, S(7), pSkin->m_clrFtPanelInnerBg);
				_StrokeRound(g, rcBox, S(7), pSkin->m_clrFtPanelInnerBorder);
				CString cs;
				if (nKind == MRK_WIDTH) cs.Format(L"%d pt", m_nWidth);
				else cs.Format(L"%d%%", m_nOpacity);
				CSkinMgr::DrawText(g, cs, RectF((REAL)rcBox.left, (REAL)rcBox.top,
					(REAL)(rcBox.Width() - S(24)), (REAL)rcBox.Height()),
					TRUE, FALSE, TRUE, pSkin->m_clrFtPanelText, FONT_MAIN_USED, SPt(12.5f), FontStyleRegular);
				CRect rcChev(rcBox.right - S(20), rcBox.CenterPoint().y - S(6), rcBox.right - S(8), rcBox.CenterPoint().y + S(6));
				_DrawIcon(g, FI_CHEV, rcChev, pSkin->m_clrFtPanelTextMuted);
			}
		}

		
		if (m_nPopKind) {
			int top = S(kMsRowsTop) + RowCount() * S(kMsRowH) + S(8);
			CRect rcCard(0, top, rc.Width(), rc.Height());
			_FillRound(g, rcCard, S(10), pSkin->m_clrFtPanelBg);
			CRect rcB2 = rcCard;
			rcB2.DeflateRect(0, 0, 1, 1);
			_StrokeRound(g, rcB2, S(10), pSkin->m_clrFtPanelBorder);

			int nItems = (m_nPopKind == 1) ? 8 : 4;
			for (int i = 0; i < nItems; i++) {
				CRect rcItem(S(8), top + S(6) + i * S(26), rc.Width() - S(8), top + S(6) + i * S(26) + S(26));
				BOOL bSel = (m_nPopKind == 1) ? (kWidths[i] == m_nWidth) : (kMsOpacityPreset[i] == m_nOpacity);
				if (i == m_nPopHover || bSel) {
					_FillRound(g, rcItem, S(6), bSel ? pSkin->m_clrFtPanelAccent : pSkin->m_clrFtPanelHover);
				}
				CString cs;
				if (m_nPopKind == 1) cs.Format(L"%d pt", kWidths[i]);
				else cs.Format(L"%d%%", kMsOpacityPreset[i]);
				CSkinMgr::DrawText(g, cs, RectF((REAL)(rcItem.left + S(10)), (REAL)rcItem.top,
					(REAL)(rcItem.Width() - S(20)), (REAL)rcItem.Height()),
					FALSE, FALSE, TRUE, bSel ? Color(255, 255, 255, 255) : pSkin->m_clrFtPanelText,
					FONT_MAIN_USED, SPt(12.5f), FontStyleRegular);
			}
		}
	}

	dc.BitBlt(0, 0, rc.Width(), rc.Height(), &memDC, 0, 0, SRCCOPY);
	bmp.DeleteObject();
	memDC.DeleteDC();
}

BOOL CMeasurePropPane::OnEraseBkgnd(CDC* pDC)
{
	CRect rc;
	GetClientRect(&rc);
	pDC->FillSolidRect(&rc, CSkinMgr::Get()->m_clrFtPanelBg.ToCOLORREF());
	return TRUE;
}

void CMeasurePropPane::SaveColor(int nKind, COLORREF clr)
{
	int nT = nSettingType();
	CAmdEdt_AnnotSetting* pSet = Setting();
	if (nKind == MRK_BORDER) {
		m_clrBorder = clr;
		theApp.SetAnnotCurrentColor(nT, clr);
		if (pSet) { pSet->m_clrBorder = clr; pSet->Save(nT); }
	}
	else {
		m_clrFill = clr;
		if (pSet) { pSet->m_clrFill = clr; pSet->Save(nT); }
	}
	Invalidate();
}

void CMeasurePropPane::SaveWidth(int w)
{
	if (w < 0) w = 0;
	if (w > 8) w = 8;
	m_nWidth = w;
	CAmdEdt_AnnotSetting* pSet = Setting();
	if (pSet) { pSet->m_nBorderWidth = w; pSet->Save(nSettingType()); }
	Invalidate();
}

void CMeasurePropPane::SaveOpacity(int op)
{
	if (op < 0) op = 0;
	if (op > 100) op = 100;
	m_nOpacity = op;
	CAmdEdt_AnnotSetting* pSet = Setting();
	if (pSet) { pSet->m_fOpacity = op / 100.f; pSet->Save(nSettingType()); }
	Invalidate();
}

void CMeasurePropPane::SetSliderByX(int iRow, int x)
{
	CRect rcSlider = SliderRect(iRow);
	if (rcSlider.Width() <= 0) return;
	float f = (float)(x - rcSlider.left) / (float)rcSlider.Width();
	if (f < 0.f) f = 0.f;
	if (f > 1.f) f = 1.f;
	if (RowKind(iRow) == MRK_WIDTH) {
		m_nWidth = (int)(f * 8.f + 0.5f);
	}
	else {
		m_nOpacity = (int)(f * 100.f + 0.5f);
	}
	Invalidate();
}

void CMeasurePropPane::OpenList(int nKind)
{
	m_nPopKind = (m_nPopKind == nKind) ? 0 : nKind;
	m_nPopHover = -1;
	Relayout();
	Invalidate();
}

void CMeasurePropPane::CloseList()
{
	m_nPopKind = 0;
	m_nPopHover = -1;
	Relayout();
	Invalidate();
}

int CMeasurePropPane::HitTest(const CPoint& pt) const
{
	if (PinRect().PtInRect(pt)) return MH_PIN;

	if (m_nPopKind) {
		CRect rc;
		GetClientRect(rc);
		int top = S(kMsRowsTop) + RowCount() * S(kMsRowH) + S(8);
		int nItems = (m_nPopKind == 1) ? 8 : 4;
		for (int i = 0; i < nItems; i++) {
			CRect rcItem(S(8), top + S(6) + i * S(26), rc.right - S(8), top + S(6) + i * S(26) + S(26));
			if (rcItem.PtInRect(pt)) return MH_LISTITEM + i;
		}
		return MH_NONE;
	}

	int nRows = RowCount();
	for (int i = 0; i < nRows; i++) {
		int nKind = RowKind(i);
		if (nKind == MRK_BORDER || nKind == MRK_FILL) {
			if (m_nOpenRow == i) {
				CRect rcRow = RowRect(i);
				CRect rcStrip = RowSwatchRect(i);
				rcStrip.left = rcRow.left + S(38);
				rcStrip.right = rcRow.right - S(12) - S(30);
				int nColors = (nKind == MRK_FILL) ? 9 : 12;
				for (int k = 0; k < nColors; k++) {
					int x = rcStrip.left + S(4) + k * S(32);
					int s = S(24);
					CRect rcItem(x, rcStrip.CenterPoint().y - s / 2, x + s, rcStrip.CenterPoint().y - s / 2 + s);
					if (rcItem.left < rcStrip.left || rcItem.right > rcStrip.right) continue;
					if (rcItem.PtInRect(pt)) return MH_ITEM + i * 100 + k;
				}
				CRect rcWheel = RowSwatchRect(i);
				if (rcWheel.PtInRect(pt)) return MH_ITEM + i * 100 + nColors;	
			}
			else if (RowSwatchRect(i).PtInRect(pt)) {
				return MH_SWATCH + i;
			}
		}
		else {
			if (SliderRect(i).PtInRect(pt)) {
				CRect rcS = SliderRect(i);
				CRect rcHit(rcS.left - S(4), rcS.top - S(6), rcS.right + S(4), rcS.bottom + S(6));
				if (rcHit.PtInRect(pt)) return MH_SLIDER + i;
			}
			if (ValueBoxRect(i).PtInRect(pt)) return MH_BOX + i;
		}
	}
	return MH_NONE;
}

void CMeasurePropPane::OnLButtonDown(UINT nFlags, CPoint point)
{
	int nHit = HitTest(point);
	if (nHit == MH_PIN) {
		m_bPinned = !m_bPinned;
		Invalidate();
		return;
	}
	if (nHit >= MH_LISTITEM) {
		int idx = nHit - MH_LISTITEM;
		if (m_nPopKind == 1) SaveWidth(kWidths[idx]);
		else if (m_nPopKind == 2) SaveOpacity(kMsOpacityPreset[idx]);
		CloseList();
		return;
	}
	if (nHit >= MH_BOX) {
		int iRow = nHit - MH_BOX;
		OpenList(RowKind(iRow) == MRK_WIDTH ? 1 : 2);
		return;
	}
	if (nHit >= MH_SLIDER) {
		int iRow = nHit - MH_SLIDER;
		if (RowKind(iRow) == MRK_WIDTH) m_bDragWidth = TRUE;
		else m_bDragOpacity = TRUE;
		SetCapture();
		SetSliderByX(iRow, point.x);
		return;
	}
	if (nHit >= MH_ITEM) {
		int v = nHit - MH_ITEM;
		int iRow = v / 100, k = v % 100;
		int nKind = RowKind(iRow);
		int nColors = (nKind == MRK_FILL) ? 9 : 12;
		if (k == nColors) {
			CColorDialog dlg(m_clrFill == CLR_INVALID ? RGB(255, 255, 255) : m_clrFill, CC_FULLOPEN, AfxGetMainWnd());
			if (dlg.DoModal() == IDOK) {
				SaveColor(nKind, dlg.GetColor());
			}
			return;
		}
		COLORREF clr = (nKind == MRK_FILL) ? (k == 0 ? CLR_INVALID : kFillColors[k - 1]) : kStdColors[k];
		SaveColor(nKind, clr);
		return;
	}
	if (nHit >= MH_SWATCH) {
		int iRow = nHit - MH_SWATCH;
		if (m_nOpenRow != iRow) {
			m_nOpenRow = iRow;
			Invalidate();
		}
		return;
	}
	CDialogEx::OnLButtonDown(nFlags, point);
}

void CMeasurePropPane::OnMouseMove(UINT nFlags, CPoint point)
{
	if (!m_bTracking) {
		TRACKMOUSEEVENT tme;
		tme.cbSize = sizeof(tme);
		tme.dwFlags = TME_LEAVE;
		tme.hwndTrack = m_hWnd;
		TrackMouseEvent(&tme);
		m_bTracking = TRUE;
	}

	if (m_bDragWidth || m_bDragOpacity) {
		int nRows = RowCount();
		for (int i = 0; i < nRows; i++) {
			int nKind = RowKind(i);
			if ((m_bDragWidth && nKind == MRK_WIDTH) || (m_bDragOpacity && nKind == MRK_OPACITY)) {
				SetSliderByX(i, point.x);
				break;
			}
		}
		return;
	}

	int nHit = HitTest(point);
	
	int nSwatchRow = (nHit >= MH_SWATCH && nHit < MH_ITEM) ? (nHit - MH_SWATCH) : -1;
	if (nSwatchRow >= 0 && m_nOpenRow != nSwatchRow && !m_nPopKind) {
		m_nOpenRow = nSwatchRow;
		Invalidate();
	}
	if (m_nOpenRow >= 0 && nHit < MH_ITEM && nHit != MH_PIN) {
		CRect rcRow = RowRect(m_nOpenRow);
		if (!rcRow.PtInRect(point)) {
			m_nOpenRow = -1;
			Invalidate();
		}
	}

	if (m_nPopKind && nHit >= MH_LISTITEM) {
		int idx = nHit - MH_LISTITEM;
		if (m_nPopHover != idx) { m_nPopHover = idx; Invalidate(); }
	}
	else if (m_nPopKind && m_nPopHover != -1) { m_nPopHover = -1; Invalidate(); }

	if (nHit != m_nHover) {
		m_nHover = nHit;
		Invalidate();
	}
	CDialogEx::OnMouseMove(nFlags, point);
}

LRESULT CMeasurePropPane::OnMouseLeave(WPARAM wParam, LPARAM lParam)
{
	m_bTracking = FALSE;
	m_nHover = MH_NONE;
	m_nPopHover = -1;
	Invalidate();
	return 0;
}

BOOL CMeasurePropPane::PreTranslateMessage(MSG* pMsg)
{
	return CDialogEx::PreTranslateMessage(pMsg);
}

void CMeasurePropPane::OnLButtonUp(UINT nFlags, CPoint point)
{
	if (m_bDragWidth) {
		m_bDragWidth = FALSE;
		if (CWnd::GetCapture() == this) ReleaseCapture();
		SaveWidth(m_nWidth);
	}
	if (m_bDragOpacity) {
		m_bDragOpacity = FALSE;
		if (CWnd::GetCapture() == this) ReleaseCapture();
		SaveOpacity(m_nOpacity);
	}
	CDialogEx::OnLButtonUp(nFlags, point);
}




namespace {
enum {
	MB_BORDER = 1, MB_FILL, MB_WIDTH, MB_OPACITY, MB_DUP, MB_COMMENT, MB_DEL
};
enum { MP_NONE = 0, MP_BORDER, MP_FILL, MP_WIDTH, MP_OPACITY, MP_THICK_LIST };
}

BEGIN_MESSAGE_MAP(CMeasureFormatBar, CDialogEx)
	ON_WM_PAINT()
	ON_WM_ERASEBKGND()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_MESSAGE(WM_MOUSELEAVE, &CMeasureFormatBar::OnMouseLeave)
	ON_WM_MOUSEACTIVATE()
	ON_WM_TIMER()
	ON_WM_CAPTURECHANGED()
END_MESSAGE_MAP()

CMeasureFormatBar::CMeasureFormatBar(CWnd* pOwner)
	: CDialogEx(IDD_ANNOT_CONTEXT_PANE, pOwner)
{
	m_pApp = NULL;
	m_pAnnot = NULL;
	m_pPageView = NULL;
	m_nType = 1;
	m_clrBorder = RGB(0, 0, 0);
	m_clrFill = CLR_INVALID;
	m_nWidth = 1;
	m_nOpacity = 100;
	m_nHover = -1;
	m_nPop = MP_NONE;
	m_nPopHover = -1;
	m_nPopScroll = 0;
	m_bDragSlider = FALSE;
	m_bTracking = FALSE;
	m_nTimer = 0;
}

CMeasureFormatBar::~CMeasureFormatBar()
{
}

BOOL CMeasureFormatBar::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	m_tips.Create(this);
	
	
	::SetPropW(m_hWnd, L"AmdPersistentFloatBar", (HANDLE)1);
	theApp.EnableWindowRoundedCorners(GetSafeHwnd(), DWMWCP_ROUND_A);
	ModifyStyleEx(0, WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE);
	SetWindowPos(NULL, 0, 0, 0, 0,
		SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);

	UINT uIDs[] = { IDC_BTN_COPY, IDC_BTN_DELETE, IDC_BTN_COMMENT, IDC_BTN_PROPERTY };
	for (int i = 0; i < 4; i++) {
		CWnd* p = GetDlgItem(uIDs[i]);
		if (p) p->ShowWindow(SW_HIDE);
	}
	return TRUE;
}

int CMeasureFormatBar::BuildButtons(std::vector<BarBtn>& vBtns, std::vector<int>& vSeps) const
{
	vBtns.clear();
	vSeps.clear();

	int x = S(8);
	int y = S(6);
	int s = S(32);

	auto add = [&](int nId) {
		vBtns.push_back(BarBtn{ nId, CRect(x, y, x + s, y + s) });
		x += s + S(2);
	};

	add(MB_BORDER);
	if (m_nType == 3) {
		add(MB_FILL);			
	}
	add(MB_WIDTH);
	add(MB_OPACITY);
	x += S(5);
	vSeps.push_back(x);
	x += S(4);
	add(MB_DUP);
	add(MB_COMMENT);
	add(MB_DEL);
	x += S(6);
	return x;
}

CRect CMeasureFormatBar::BarRect() const
{
	std::vector<BarBtn> vB;
	std::vector<int> vS;
	CMeasureFormatBar* pThis = const_cast<CMeasureFormatBar*>(this);
	int w = pThis->BuildButtons(vB, vS);
	return CRect(0, 0, w, S(kMsBarH));
}

int CMeasureFormatBar::PopWidth() const
{
	int barW = BarRect().Width();
	if (m_nPop == MP_BORDER || m_nPop == MP_FILL) {
		return (barW > S(210)) ? barW : S(210);
	}
	
	
	BOOL bWidthLike = (m_nPop == MP_WIDTH || m_nPop == MP_THICK_LIST);
	int w = S(bWidthLike ? 238 : 230);
	return (w > barW) ? w : barW;
}






void CMeasureFormatBar::SliderRange(int& x0, int& x1) const
{
	CRect rcPop = PopRect();
	x0 = rcPop.left + S(12);
	
	int nValueW = (m_nPop == MP_OPACITY) ? S(52) : S(96);
	x1 = rcPop.right - S(12) - nValueW;
	if (x1 <= x0 + S(10)) {
		x1 = rcPop.right - S(12);
	}
}

int CMeasureFormatBar::PopColumns() const
{
	int w = PopWidth();
	int c = (w - S(20) + S(6)) / S(36);
	return (c < 3) ? 3 : c;
}

int CMeasureFormatBar::PopHeight() const
{
	if (m_nPop == MP_BORDER || m_nPop == MP_FILL) {
		int cols = PopColumns();
		int rows = (PopItemCount() + cols - 1) / cols;
		return S(32) + rows * S(36);
	}
	if (m_nPop == MP_THICK_LIST) {
		return S(22) + 8 * S(26) + S(10);
	}
	return S(22 + 40 + 26);
}

CRect CMeasureFormatBar::PopRect() const
{
	return CRect(0, S(kMsBarH) + S(8), PopWidth(), S(kMsBarH) + S(8) + PopHeight());
}

CRect CMeasureFormatBar::PopItemRect(int i) const
{
	CRect rcPop = PopRect();
	int top = rcPop.top;
	if (m_nPop == MP_THICK_LIST) {
		return CRect(rcPop.left + S(8), top + S(24) + i * S(26),
			rcPop.right - S(8), top + S(24) + i * S(26) + S(26));
	}
	int cols = PopColumns();
	int col = i % cols, row = i / cols;
	return CRect(rcPop.left + S(10) + col * S(36), top + S(28) + row * S(36),
		rcPop.left + S(10) + col * S(36) + S(30), top + S(28) + row * S(36) + S(30));
}

int CMeasureFormatBar::PopItemCount() const
{
	if (m_nPop == MP_BORDER) return 13;	
	if (m_nPop == MP_FILL) return 10;	
	if (m_nPop == MP_THICK_LIST) return 8;	
	return 0;
}


static CRect _MsWidthValueBox(const CRect& rcPop)
{
	return CRect(rcPop.right - S(90), rcPop.top + S(24),
		rcPop.right - S(10), rcPop.top + S(54));
}

void CMeasureFormatBar::RelayoutWindow()
{
	if (!m_hWnd) return;
	std::vector<BarBtn> vB;
	std::vector<int> vS;
	int barW = BuildButtons(vB, vS);
	CSize sz(barW, S(kMsBarH));
	if (m_nPop) {
		int pw = PopWidth();
		if (pw > sz.cx) sz.cx = pw;
		sz.cy += S(8) + PopHeight();
	}
	SetWindowPos(NULL, 0, 0, sz.cx, sz.cy, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
	UpdateTips();
}

void CMeasureFormatBar::UpdateTips()
{
	if (!m_hWnd) {
		return;
	}
	m_tips.Clear(this);
	std::vector<BarBtn> vBtns;
	std::vector<int> vSeps;
	BuildButtons(vBtns, vSeps);
	for (size_t i = 0; i < vBtns.size(); i++) {
		UINT uTip = 0;
		switch (vBtns[i].nId) {
		case MB_BORDER:  uTip = IDS_TIP_PANEL_THUBN_ANNOT_STROKECOLOR; break;
		case MB_FILL:    uTip = IDS_TIP_PANEL_THUBN_ANNOT_FILLCOLOR; break;
		case MB_WIDTH:   uTip = IDS_TIP_THUBN_ANNOT_LINEWIDTH; break;
		case MB_OPACITY: uTip = IDS_TIP_PANEL_THUBN_ANNOT_OPACITY; break;
		case MB_DUP:     uTip = IDS_TIP_ANNOT_PANE_DUPLICATE; break;
		case MB_COMMENT: uTip = IDS_ANNOT_CONTEXT_PANE_COMMENT; break;
		case MB_DEL:     uTip = IDS_ANNOT_CONTEXT_PANE_DELETE; break;
		default: break;
		}
		if (uTip) {
			m_tips.Add(this, uTip, vBtns[i].rc);
		}
	}
}

BOOL CMeasureFormatBar::PreTranslateMessage(MSG* pMsg)
{
	m_tips.Relay(pMsg);
	return CDialogEx::PreTranslateMessage(pMsg);
}

void CMeasureFormatBar::ReadStyle()
{
	if (!m_pAnnot) return;
	unsigned int c = 0;
	if (m_pAnnot->GetColor(c)) m_clrBorder = c;
	unsigned int f = 0;
	if (m_pAnnot->GetFillColor(f)) m_clrFill = f;
	else m_clrFill = CLR_INVALID;
	m_nWidth = m_pAnnot->GetBorderWidth();
	if (m_nWidth < 0) m_nWidth = 0;
	m_nOpacity = (int)(m_pAnnot->GetOpacity() * 100.f + 0.5f);
	




	m_nType = m_pAnnot->GetMeasureType();
	if (m_nType < 1 || m_nType > 3) {
		int nAnnotType = m_pAnnot->GetType();
		m_nType = (nAnnotType == ANNOT_TYPE_SQUARE
			|| nAnnotType == ANNOT_TYPE_CIRCLE
			|| nAnnotType == ANNOT_TYPE_POLYGON) ? 3 : 1;
	}
}

void CMeasureFormatBar::ShowFor(IPDF_Annot* pAnnot, iAmdEdt_PageView* pPageView)
{
	if (!pAnnot || !pPageView) return;
	m_pAnnot = pAnnot;
	m_pPageView = pPageView;
	m_nPop = MP_NONE;
	m_nPopHover = -1;
	m_nHover = -1;
	m_bDragSlider = FALSE;

	if (!m_hWnd) {
		CWnd* pOwner = pPageView->GetContainView()->GetWnd();
		if (!Create(IDD_ANNOT_CONTEXT_PANE, pOwner)) return;
	}

	ReadStyle();
	RelayoutWindow();

	std::vector<BarBtn> vB;
	std::vector<int> vS;
	int barW = BuildButtons(vB, vS);
	CSize sz(barW, S(kMsBarH));
	if (m_nPop) {
		int pw = PopWidth();
		if (pw > sz.cx) sz.cx = pw;
		sz.cy += S(8) + PopHeight();
	}

	CRect rcAnnot;
	pPageView->PDFToView(pAnnot->GetRect(), rcAnnot);
	CRect rcClient;
	pPageView->GetContainView()->GetWnd()->GetClientRect(rcClient);
	int left = rcAnnot.CenterPoint().x - sz.cx / 2;
	int top = rcAnnot.top - sz.cy - S(10);
	if (top < S(4)) top = rcAnnot.bottom + S(10);
	if (left < S(4)) left = S(4);
	if (left + sz.cx > rcClient.right - S(4)) left = rcClient.right - S(4) - sz.cx;
	if (top + sz.cy > rcClient.bottom - S(4)) top = rcClient.bottom - S(4) - sz.cy;

	CPoint pt(left, top);
	pPageView->GetContainView()->View_ClientToScreen(pt);
	SetWindowPos(NULL, pt.x, pt.y, sz.cx, sz.cy, SWP_NOZORDER | SWP_NOACTIVATE | SWP_SHOWWINDOW);
	ShowWindow(SW_SHOWNA);
	UpdateWindow();
	RestoreViewFocus();
	if (!m_nTimer) m_nTimer = SetTimer(1, 150, NULL);
}


void CMeasureFormatBar::HideBar()
{
	if (!IsWindow(m_hWnd)) { m_pAnnot = NULL; m_pPageView = NULL; return; }
	ShowWindow(SW_HIDE);
	if (m_nTimer) { KillTimer(1); m_nTimer = 0; }
	m_pAnnot = NULL;
	m_pPageView = NULL;
	m_nPop = MP_NONE;
}

void CMeasureFormatBar::RefreshStyle()
{
	ReadStyle();
	Invalidate();
}

void CMeasureFormatBar::Repaint()
{
	ReadStyle();
	Invalidate();
}

void CMeasureFormatBar::RestoreViewFocus()
{
	if (NULL == m_pPageView || NULL == m_pPageView->GetContainView()) return;
	CWnd* pView = m_pPageView->GetContainView()->GetWnd();
	if (pView && pView->GetSafeHwnd() && CWnd::GetFocus() != pView) {
		pView->SetFocus();
	}
}

void CMeasureFormatBar::OnPaint()
{
	CPaintDC dc(this);
	CRect rc;
	GetClientRect(rc);
	if (rc.IsRectEmpty()) return;

	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap bmp;
	bmp.CreateCompatibleBitmap(&dc, rc.Width(), rc.Height());
	memDC.SelectObject(&bmp);

	CSkinMgr* pSkin = CSkinMgr::Get();
	{
		Graphics g(memDC.GetSafeHdc());
		g.SetSmoothingMode(SmoothingModeAntiAlias);
		g.SetTextRenderingHint(TextRenderingHintClearTypeGridFit);

		SolidBrush bg(pSkin->m_clrFtPanelBg);
		g.FillRectangle(&bg, 0, 0, rc.Width(), rc.Height());

		std::vector<BarBtn> vBtns;
		std::vector<int> vSeps;
		int barW = BuildButtons(vBtns, vSeps);
		
		
		CRect rcBar(0, 0, rc.Width(), S(kMsBarH));
		_FillRound(g, rcBar, S(12), pSkin->m_clrFtPanelBg);
		CRect rcB = rcBar;
		rcB.DeflateRect(0, 0, 1, 1);
		_StrokeRound(g, rcB, S(12), pSkin->m_clrFtPanelBorder);
		(void)barW;

		for (size_t i = 0; i < vSeps.size(); i++) {
			Pen pen(pSkin->m_clrFtPanelDivider, 1.f);
			g.DrawLine(&pen, (REAL)vSeps[i], (REAL)S(13), (REAL)vSeps[i], (REAL)(S(kMsBarH) - S(13)));
		}

		for (size_t i = 0; i < vBtns.size(); i++) {
			CRect rcBtn = vBtns[i].rc;
			if ((int)i == m_nHover) _FillRound(g, rcBtn, S(8), pSkin->m_clrFtPanelHover);
			switch (vBtns[i].nId) {
			case MB_BORDER:
			{
				int s = S(22);
				CRect rcSw(rcBtn.CenterPoint().x - s / 2, rcBtn.CenterPoint().y - s / 2,
					rcBtn.CenterPoint().x - s / 2 + s, rcBtn.CenterPoint().y - s / 2 + s);
				_DrawSwatch(g, rcSw, m_clrBorder, FALSE, TRUE, FALSE, pSkin->m_clrFtPanelBg);
			}
			break;
			case MB_FILL:
			{
				int s = S(24);
				CRect rcSw(rcBtn.CenterPoint().x - s / 2, rcBtn.CenterPoint().y - s / 2,
					rcBtn.CenterPoint().x - s / 2 + s, rcBtn.CenterPoint().y - s / 2 + s);
				_DrawSwatch(g, rcSw, m_clrFill, m_clrFill == CLR_INVALID, FALSE, FALSE, pSkin->m_clrFtPanelBg);
			}
			break;
			case MB_WIDTH:
				_DrawIcon(g, FI_ALIGN, CRect(rcBtn.CenterPoint().x - S(10), rcBtn.CenterPoint().y - S(10),
					rcBtn.CenterPoint().x + S(10), rcBtn.CenterPoint().y + S(10)), pSkin->m_clrFtPanelText);
				break;
			case MB_OPACITY:
				_DrawIcon(g, FI_OPACITY, CRect(rcBtn.CenterPoint().x - S(10), rcBtn.CenterPoint().y - S(10),
					rcBtn.CenterPoint().x + S(10), rcBtn.CenterPoint().y + S(10)), pSkin->m_clrFtPanelText);
				break;
			case MB_DUP:
				_DrawIcon(g, FI_DUP, CRect(rcBtn.CenterPoint().x - S(10), rcBtn.CenterPoint().y - S(10),
					rcBtn.CenterPoint().x + S(10), rcBtn.CenterPoint().y + S(10)), pSkin->m_clrFtPanelText);
				break;
			case MB_COMMENT:
			{
				Pen pen(pSkin->m_clrFtPanelText, 1.6f);
				CRect rcBub(rcBtn.CenterPoint().x - S(10), rcBtn.CenterPoint().y - S(9),
					rcBtn.CenterPoint().x + S(10), rcBtn.CenterPoint().y + S(7));
				g.DrawEllipse(&pen, (REAL)rcBub.left, (REAL)rcBub.top, (REAL)rcBub.Width(), (REAL)rcBub.Height());
				g.DrawLine(&pen, (REAL)(rcBub.left + S(6)), (REAL)(rcBub.top + S(6)),
					(REAL)(rcBub.right - S(6)), (REAL)(rcBub.top + S(6)));
				g.DrawLine(&pen, (REAL)(rcBub.left + S(6)), (REAL)(rcBub.top + S(10)),
					(REAL)(rcBub.right - S(9)), (REAL)(rcBub.top + S(10)));
			}
			break;
			case MB_DEL:
			{
				Color c = ((int)i == m_nHover) ? Color(255, 0xF2, 0x69, 0x69) : pSkin->m_clrFtPanelText;
				_DrawIcon(g, FI_TRASH, CRect(rcBtn.CenterPoint().x - S(10), rcBtn.CenterPoint().y - S(10),
					rcBtn.CenterPoint().x + S(10), rcBtn.CenterPoint().y + S(10)), c);
			}
			break;
			}
		}

		if (m_nPop) {
			CRect rcPop = PopRect();
			_FillRound(g, rcPop, S(10), pSkin->m_clrFtPanelBg);
			CRect rcB2 = rcPop;
			rcB2.DeflateRect(0, 0, 1, 1);
			_StrokeRound(g, rcB2, S(10), pSkin->m_clrFtPanelBorder);

			if (m_nPop == MP_BORDER || m_nPop == MP_FILL) {
				CString csTitle = (m_nPop == MP_FILL) ? L"填充颜色" : L"外框颜色";
				CSkinMgr::DrawText(g, csTitle, RectF((REAL)(rcPop.left + S(12)), (REAL)(rcPop.top + S(4)),
					(REAL)(rcPop.Width() - S(24)), (REAL)S(20)),
					FALSE, FALSE, TRUE, pSkin->m_clrFtPanelTextMuted, FONT_MAIN_USED, SPt(10.5f), FontStyleRegular);

				int nCount = PopItemCount();
				for (int i = 0; i < nCount; i++) {
					CRect rcItem = PopItemRect(i);
					int nLast = (m_nPop == MP_FILL) ? 9 : 12;
					if (i == nLast) { _DrawWheel(g, rcItem); continue; }
					BOOL bNone = FALSE, bSel = FALSE;
					COLORREF clr;
					if (m_nPop == MP_FILL) {
						if (i == 0) { bNone = TRUE; clr = CLR_INVALID; }
						else clr = kFillColors[i - 1];
						bSel = (m_clrFill == clr);
					}
					else {
						clr = kStdColors[i];
						bSel = (m_clrBorder == clr);
					}
					if (i == m_nPopHover && !bSel) {
						_FillRound(g, CRect(rcItem.left - S(2), rcItem.top - S(2), rcItem.right + S(2), rcItem.bottom + S(2)),
							S(6), pSkin->m_clrFtPanelHover);
					}
					_DrawSwatch(g, rcItem, clr, bNone, FALSE, bSel, pSkin->m_clrFtPanelBg);
				}
			}
			else if (m_nPop == MP_THICK_LIST) {
				
				for (int i = 0; i < 8; i++) {
					CRect rcItem = PopItemRect(i);
					BOOL bSel = (kWidths[i] == m_nWidth);
					if (i == m_nPopHover || bSel) {
						_FillRound(g, rcItem, S(6), bSel ? pSkin->m_clrFtPanelAccent : pSkin->m_clrFtPanelHover);
					}
					CString cs;
					cs.Format(L"%d pt", kWidths[i]);
					CSkinMgr::DrawText(g, cs, RectF((REAL)(rcItem.left + S(10)), (REAL)rcItem.top,
						(REAL)(rcItem.Width() - S(20)), (REAL)rcItem.Height()),
						TRUE, FALSE, TRUE, bSel ? Color(255, 255, 255, 255) : pSkin->m_clrFtPanelText,
						FONT_MAIN_USED, SPt(12.5f), FontStyleRegular);
				}
			}
			else {
				
				int y = rcPop.top + ((m_nPop == MP_WIDTH) ? S(42) : S(40));
				int x0 = 0, x1 = 0;
				SliderRange(x0, x1);
				if (m_nPop == MP_OPACITY) {
					CRect rcTrack(x0, y - S(4), x1, y + S(4));
					_DrawCheckerTrack(g, rcTrack, Color(255, 0x2A, 0x2A, 0x2A), Color(255, 0x4A, 0x4A, 0x4A));
				}
				else {
					Pen penTrack(pSkin->m_clrFtPanelInnerBorder, (REAL)S(3));
					penTrack.SetLineCap(LineCapRound, LineCapRound, DashCapRound);
					g.DrawLine(&penTrack, (REAL)x0, (REAL)y, (REAL)x1, (REAL)y);
				}
				float frac = (m_nPop == MP_OPACITY) ? (m_nOpacity / 100.f) : (m_nWidth / 8.f);
				if (frac < 0) frac = 0;
				if (frac > 1) frac = 1;
				int xk = x0 + (int)((x1 - x0) * frac);
				SolidBrush brAcc(pSkin->m_clrFtPanelAccent);
				g.FillEllipse(&brAcc, (REAL)(xk - S(7)), (REAL)(y - S(7)), (REAL)S(14), (REAL)S(14));
				if (m_nPop == MP_WIDTH) {
					
					CRect rcBox = _MsWidthValueBox(rcPop);
					_FillRound(g, rcBox, S(7), pSkin->m_clrFtPanelInnerBg);
					_StrokeRound(g, rcBox, S(7), pSkin->m_clrFtPanelInnerBorder);
					CString cs;
					cs.Format(L"%d pt", m_nWidth);
					CSkinMgr::DrawText(g, cs, RectF((REAL)rcBox.left, (REAL)rcBox.top,
						(REAL)(rcBox.Width() - S(24)), (REAL)rcBox.Height()),
						TRUE, FALSE, TRUE, pSkin->m_clrFtPanelText, FONT_MAIN_USED, SPt(12.5f), FontStyleRegular);
					CRect rcChev(rcBox.right - S(20), rcBox.CenterPoint().y - S(6),
						rcBox.right - S(8), rcBox.CenterPoint().y + S(6));
					_DrawIcon(g, FI_CHEV, rcChev, pSkin->m_clrFtPanelTextMuted);
				}
				else {
					CString cs;
					cs.Format(L"%d%%", m_nOpacity);
					int nValueW = S(44);
					CRect rcVal(rcPop.right - S(12) - nValueW, y - S(11),
						rcPop.right - S(12), y + S(11));
					CSkinMgr::DrawText(g, cs, RectF((REAL)rcVal.left, (REAL)rcVal.top,
						(REAL)rcVal.Width(), (REAL)rcVal.Height()),
						TRUE, FALSE, TRUE, pSkin->m_clrFtPanelText, FONT_MAIN_USED, SPt(11), FontStyleRegular);
				}
			}
		}
	}

	dc.BitBlt(0, 0, rc.Width(), rc.Height(), &memDC, 0, 0, SRCCOPY);
	bmp.DeleteObject();
	memDC.DeleteDC();
}

BOOL CMeasureFormatBar::OnEraseBkgnd(CDC* pDC)
{
	CRect rc;
	GetClientRect(&rc);
	pDC->FillSolidRect(&rc, CSkinMgr::Get()->m_clrFtPanelBg.ToCOLORREF());
	return TRUE;
}

int CMeasureFormatBar::HitBarButton(const CPoint& pt) const
{
	std::vector<BarBtn> vBtns;
	std::vector<int> vSeps;
	const_cast<CMeasureFormatBar*>(this)->BuildButtons(vBtns, vSeps);
	for (size_t i = 0; i < vBtns.size(); i++) {
		if (vBtns[i].rc.PtInRect(pt)) return (int)i;
	}
	return -1;
}

int CMeasureFormatBar::HitPopItem(const CPoint& pt) const
{
	if (m_nPop != MP_BORDER && m_nPop != MP_FILL && m_nPop != MP_THICK_LIST) return -1;
	int n = PopItemCount();
	for (int i = 0; i < n; i++) {
		if (PopItemRect(i).PtInRect(pt)) return i;
	}
	return -1;
}

BOOL CMeasureFormatBar::HitSlider(const CPoint& pt) const
{
	if (m_nPop != MP_WIDTH && m_nPop != MP_OPACITY) return FALSE;
	CRect rcPop = PopRect();
	int y = rcPop.top + S(40);
	int x0 = 0, x1 = 0;
	SliderRange(x0, x1);
	return abs(pt.y - y) <= S(12) && pt.x >= x0 - S(4) && pt.x <= x1 + S(4);
}

void CMeasureFormatBar::SetSliderByX(int x)
{
	int x0 = 0, x1 = 0;
	SliderRange(x0, x1);
	if (x1 <= x0) return;
	float f = (float)(x - x0) / (float)(x1 - x0);
	if (f < 0.f) f = 0.f;
	if (f > 1.f) f = 1.f;
	if (m_nPop == MP_OPACITY) m_nOpacity = (int)(f * 100.f + 0.5f);
	else m_nWidth = (int)(f * 8.f + 0.5f);
	Invalidate();
}

void CMeasureFormatBar::ApplySlider()
{
	if (!m_pAnnot || !m_pPageView) return;
	iAmdEdt_AnnotHandler* pH = theApp.GetAnnotHandlerByAnnotType(m_pAnnot->GetType());
	if (!pH) return;
	if (m_nPop == MP_OPACITY) {
		pH->SetAnnotOpacity(m_pPageView, m_pAnnot, m_nOpacity / 100.f);
	}
	else {
		pH->SetAnnotBorderWidth(m_pPageView, m_pAnnot, (float)m_nWidth);
	}
	RefreshStyle();
}

void CMeasureFormatBar::ApplyColor(int nPop, COLORREF clr)
{
	if (!m_pAnnot || !m_pPageView) return;
	iAmdEdt_AnnotHandler* pH = theApp.GetAnnotHandlerByAnnotType(m_pAnnot->GetType());
	if (!pH) return;
	if (nPop == MP_FILL) {
		pH->SetAnnotFillColor(m_pPageView, m_pAnnot, (clr == CLR_INVALID) ? (unsigned int)-1 : (unsigned int)clr);
	}
	else {
		pH->SetAnnotBorderColor(m_pPageView, m_pAnnot, (unsigned int)clr);
	}
	RefreshStyle();
}

void CMeasureFormatBar::Duplicate()
{
	iAmdEdt_Document* pDoc = m_pPageView ? m_pPageView->GetDocument() : NULL;
	if (!pDoc || !m_pAnnot || !m_pPageView->GetPDPage()) return;

	iAmd_XmlElement* pXML = m_pAnnot->ToXML();
	if (!pXML) return;
	pXML->SetAttrValueFloat("PageWidth", m_pPageView->GetPDPage()->GetWidth());
	pXML->SetAttrValueFloat("PageHeight", m_pPageView->GetPDPage()->GetHeight());
	IPDF_Annot* pNew = PDSDK_NewAnnotFromXML(pXML, pDoc->GetPDDoc());
	pXML->Release();
	if (!pNew) return;

	IPDF_AnnotList* pAnnots = m_pPageView->GetAnnotList();
	if (!pAnnots) return;
	iAmdEdt_Undo* pUndo = pDoc->GetUndo();
	if (pUndo) pUndo->BeginGroup(L"Duplicate Annot");

	pAnnots->AddAnnot(pNew);
	m_pPageView->GetContainView()->OnAddAnnot(m_pPageView, pNew);
	pNew->Move(14.f, -14.f);

	pDoc->ClearSelection();
	CAmdEdt_AnnotHandlerParam param(pNew, m_pPageView);
	
	param.SetSelType(GetAnnotHanlderParamTypes(pNew->GetType()));
	pDoc->AddSelection(&param);

	if (pUndo) {
		CAmdEdt_AnnotUndo_Create* pItem = new CAmdEdt_AnnotUndo_Create(pDoc,
			m_pPageView->GetPageViewIndex(), m_pPageView->GetPDPage()->GetHandler(),
			pNew->GetAnnotHandler(), NULL);
		pUndo->AddItem(pItem);
		pUndo->EndGroup();
	}
	pDoc->SetChanged(TRUE);
	m_pPageView->GetContainView()->InvalidateView();
	HideBar();
}

void CMeasureFormatBar::DeleteAnnot()
{
	iAmdEdt_Document* pDoc = m_pPageView ? m_pPageView->GetDocument() : NULL;
	if (!pDoc || !m_pAnnot) return;
	IPDF_Annot* pAnnot = m_pAnnot;
	iAmdEdt_PageView* pPageView = m_pPageView;
	IPDF_AnnotList* pAnnots = pPageView->GetAnnotList();
	if (!pAnnots) return;

	iAmdEdt_Undo* pUndo = pDoc->GetUndo();
	IPDF_Annot* pPopup = pAnnot->GetPopup();
	if (pUndo) {
		CAmdEdt_AnnotUndo_Delete* pUndoItem = new CAmdEdt_AnnotUndo_Delete(pDoc,
			pPageView->GetPageViewIndex(), pPageView->GetPDPage()->GetHandler(),
			pAnnot->GetAnnotHandler(), pPopup ? pPopup->GetAnnotHandler() : NULL);
		pUndo->AddItem(pUndoItem);
	}
	pPageView->ClosePopup();
	iAmdEdt_AnnotHandler* pH = theApp.GetAnnotHandlerByAnnotType(pAnnot->GetType());
	if (pH) pH->OnAnnotRemoved(pPageView, pAnnot);
	else pPageView->ClosePopupTip(pAnnot);
	





	if (pPageView->GetContainView()) {
		pPageView->GetContainView()->OnDelAnnot(pPageView, pAnnot);
	}
	pAnnots->RemoveAnnot(pAnnot);
	if (pPopup) pAnnots->RemoveAnnot(pPopup);
	pDoc->ClearSelection();
	pDoc->SetChanged(TRUE);
	DWORD dwFlag = pPageView->GetModifyFlags();
	pPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_ANNOTS);
	pPageView->GetContainView()->InvalidateView();
	HideBar();
}

void CMeasureFormatBar::OpenComment()
{
	if (!m_pAnnot || !m_pPageView) return;
	PDSDK_FloatRect rc = m_pAnnot->GetRect();
	CRect rcV;
	m_pPageView->PDFToView(rc, rcV);
	m_pPageView->ShowPopupWnd(m_pAnnot, rcV.CenterPoint(), TRUE);
}

void CMeasureFormatBar::OpenPop(int nPop)
{
	m_nPop = nPop;
	m_nPopHover = -1;
	m_nPopScroll = 0;
	RelayoutWindow();
	Invalidate();
}

void CMeasureFormatBar::ClosePop()
{
	m_nPop = MP_NONE;
	m_nPopHover = -1;
	RelayoutWindow();
	Invalidate();
}

void CMeasureFormatBar::OnLButtonDown(UINT nFlags, CPoint point)
{
	RestoreViewFocus();
	int nBtn = HitBarButton(point);
	if (nBtn >= 0) {
		std::vector<BarBtn> vBtns;
		std::vector<int> vSeps;
		BuildButtons(vBtns, vSeps);
		switch (vBtns[nBtn].nId) {
		case MB_BORDER: OpenPop(m_nPop == MP_BORDER ? MP_NONE : MP_BORDER); break;
		case MB_FILL: OpenPop(m_nPop == MP_FILL ? MP_NONE : MP_FILL); break;
		case MB_WIDTH: OpenPop(m_nPop == MP_WIDTH ? MP_NONE : MP_WIDTH); break;
		case MB_OPACITY: OpenPop(m_nPop == MP_OPACITY ? MP_NONE : MP_OPACITY); break;
		case MB_DUP: Duplicate(); break;
		case MB_COMMENT: OpenComment(); break;
		case MB_DEL: DeleteAnnot(); break;
		}
		return;
	}

	
	if (m_nPop == MP_WIDTH && _MsWidthValueBox(PopRect()).PtInRect(point)) {
		OpenPop(MP_THICK_LIST);
		return;
	}

	if (HitSlider(point)) {
		m_bDragSlider = TRUE;
		SetCapture();
		SetSliderByX(point.x);
		return;
	}

	int nItem = HitPopItem(point);
	if (nItem >= 0) {
		if (m_nPop == MP_THICK_LIST) {
			if (nItem >= 0 && nItem < 8) {
				m_nWidth = kWidths[nItem];
				ApplySlider();
				OpenPop(MP_WIDTH);
			}
			return;
		}
		int nLast = (m_nPop == MP_FILL) ? 9 : 12;
		if (nItem == nLast) {
			CColorDialog dlg(m_clrBorder, CC_FULLOPEN, AfxGetMainWnd());
			if (dlg.DoModal() == IDOK) {
				ApplyColor(m_nPop, dlg.GetColor());
			}
			return;
		}
		if (m_nPop == MP_FILL) {
			ApplyColor(MP_FILL, (nItem == 0) ? CLR_INVALID : kFillColors[nItem - 1]);
		}
		else {
			ApplyColor(MP_BORDER, kStdColors[nItem]);
		}
		ClosePop();
		return;
	}

	if (m_nPop == MP_THICK_LIST) {
		OpenPop(MP_WIDTH);	
		return;
	}
	if (m_nPop) ClosePop();
	CDialogEx::OnLButtonDown(nFlags, point);
}

void CMeasureFormatBar::OnLButtonUp(UINT nFlags, CPoint point)
{
	if (m_bDragSlider) {
		m_bDragSlider = FALSE;
		if (CWnd::GetCapture() == this) ReleaseCapture();
		ApplySlider();
	}
	CDialogEx::OnLButtonUp(nFlags, point);
}

void CMeasureFormatBar::OnMouseMove(UINT nFlags, CPoint point)
{
	if (!m_bTracking) {
		TRACKMOUSEEVENT tme;
		tme.cbSize = sizeof(tme);
		tme.dwFlags = TME_LEAVE;
		tme.hwndTrack = m_hWnd;
		TrackMouseEvent(&tme);
		m_bTracking = TRUE;
	}

	if (m_bDragSlider) {
		SetSliderByX(point.x);
		return;
	}

	int nHover = HitBarButton(point);
	int nPopHover = HitPopItem(point);
	if (nHover != m_nHover || nPopHover != m_nPopHover) {
		m_nHover = nHover;
		m_nPopHover = nPopHover;
		Invalidate();
	}
	CDialogEx::OnMouseMove(nFlags, point);
}

LRESULT CMeasureFormatBar::OnMouseLeave(WPARAM wParam, LPARAM lParam)
{
	m_bTracking = FALSE;
	m_nHover = -1;
	m_nPopHover = -1;
	Invalidate();
	return 0;
}

int CMeasureFormatBar::OnMouseActivate(CWnd* pDesktopWnd, UINT nHitTest, UINT message)
{
	return MA_NOACTIVATE;
}

void CMeasureFormatBar::OnTimer(UINT_PTR nIDEvent)
{
	if (nIDEvent != 1) {
		CDialogEx::OnTimer(nIDEvent);
		return;
	}
	if (!m_pApp || !m_pAnnot || !m_pPageView) {
		HideBar();
		return;
	}
	iAmdEdt_Document* pDoc = m_pPageView->GetDocument();
	if (!pDoc || pDoc != m_pApp->GetCurDoc() || !pDoc->IsAnnotSelected(m_pAnnot)) {
		HideBar();
		return;
	}

	
	std::vector<BarBtn> vB;
	std::vector<int> vS;
	int barW = BuildButtons(vB, vS);
	
	
	
	int barH = S(kMsBarH);
	CSize sz(barW, barH);
	if (m_nPop) {
		int pw = PopWidth();
		if (pw > sz.cx) sz.cx = pw;
		sz.cy += S(8) + PopHeight();
	}
	CRect rcAnnot;
	m_pPageView->PDFToView(m_pAnnot->GetRect(), rcAnnot);
	CRect rcClient;
	m_pPageView->GetContainView()->GetWnd()->GetClientRect(rcClient);
	int left = rcAnnot.CenterPoint().x - barW / 2;
	int top = rcAnnot.top - barH - S(10);
	if (top < S(4)) top = rcAnnot.bottom + S(10);
	if (left < S(4)) left = S(4);
	if (left + barW > rcClient.right - S(4)) left = rcClient.right - S(4) - barW;
	if (top + barH > rcClient.bottom - S(4)) top = rcClient.bottom - S(4) - barH;
	CPoint pt(left, top);
	m_pPageView->GetContainView()->View_ClientToScreen(pt);
	CRect rcWin;
	GetWindowRect(rcWin);
	if (rcWin.left != pt.x || rcWin.top != pt.y || rcWin.Width() != sz.cx || rcWin.Height() != sz.cy) {
		SetWindowPos(NULL, pt.x, pt.y, sz.cx, sz.cy, SWP_NOZORDER | SWP_NOACTIVATE);
	}
}

void CMeasureFormatBar::OnCaptureChanged(CWnd* pWnd)
{
	if (m_bDragSlider) {
		m_bDragSlider = FALSE;
		ApplySlider();
	}
	CDialogEx::OnCaptureChanged(pWnd);
}




static CMeasureFormatBar* s_pMeasureBar = NULL;

void AmdMeasureBar_Show(IPDF_Annot* pAnnot, iAmdEdt_PageView* pPageView, iAmdEdt_App* pApp)
{
	if (NULL == pAnnot || NULL == pPageView || NULL == pApp) return;
	if (NULL == pPageView->GetContainView()) return;
	if (NULL == s_pMeasureBar) {
		CWnd* pOwner = pPageView->GetContainView()->GetWnd();
		s_pMeasureBar = new CMeasureFormatBar(pOwner);
		s_pMeasureBar->SetApp(pApp);
		if (!s_pMeasureBar->Create(IDD_ANNOT_CONTEXT_PANE, pOwner)) {
			delete s_pMeasureBar;
			s_pMeasureBar = NULL;
			return;
		}
	}
	s_pMeasureBar->ShowFor(pAnnot, pPageView);
}

void AmdMeasureBar_Hide()
{
	if (s_pMeasureBar) s_pMeasureBar->HideBar();
}

void AmdMeasureBar_Refresh(IPDF_Annot* pAnnot, iAmdEdt_PageView* pPageView)
{
	if (s_pMeasureBar && s_pMeasureBar->IsFor(pPageView, pAnnot)) {
		s_pMeasureBar->RefreshStyle();
	}
}









void AmdMeasureBar_DocumentClosed(iAmdEdt_Document* pDoc)
{
	if (NULL == s_pMeasureBar) {
		return;
	}
	iAmdEdt_PageView* pView = s_pMeasureBar->GetPageView();
	
	if (NULL != pDoc && NULL != pView && pView->GetDocument() != pDoc) {
		return;
	}
	s_pMeasureBar->HideBar();
	if (::IsWindow(s_pMeasureBar->GetSafeHwnd())) {
		s_pMeasureBar->DestroyWindow();
	}
	delete s_pMeasureBar;
	s_pMeasureBar = NULL;
}
