#include "pch.h"
#include "sign_menu.h"

#include "../AmindPDF.h"
#include "../Amd_Language.h"
#include "../SkinMgr/SkinMgr.h"
#include "../redact/redact_draw.h"
#include "../redact/redact_icons.h"
#include "../redact/redact_theme.h"

using namespace Gdiplus;

static CString SigStr(UINT id)
{
	return CAmdEdt_LanguageMgr::LoadString("AmindPDF", id);
}

namespace {
const int kMenuW = 230;
const int kMenuH = 329;
const int kPad = 4;
const int kLabelH = 22;
const int kItemH = 34;
const int kSepH = 9;

enum MenuRow {
	ROW_LABEL = 0,
	ROW_PLACE,
	ROW_SIGNDOC,
	ROW_SEP1,
	ROW_CERTV,
	ROW_CERTI,
	ROW_SEP2,
	ROW_VALIDATE,
	ROW_IDS,
	ROW_PREFS,
	ROW_SEP3,
	ROW_TOGGLE,
	ROW_COUNT
};

int RowTop(int row)
{
	int y = kPad;
	for (int i = ROW_LABEL; i < row; i++) {
		if (i == ROW_SEP1 || i == ROW_SEP2 || i == ROW_SEP3) y += kSepH;
		else if (i == ROW_LABEL) y += kLabelH;
		else y += kItemH;
	}
	return y;
}
int RowHeight(int row)
{
	if (row == ROW_LABEL) return kLabelH;
	if (row == ROW_SEP1 || row == ROW_SEP2 || row == ROW_SEP3) return kSepH;
	return kItemH;
}
} 

BEGIN_MESSAGE_MAP(CSignatureMenuPane, CWnd)
	ON_WM_PAINT()
	ON_WM_ERASEBKGND()
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONUP()
	ON_WM_ACTIVATE()
	ON_WM_CANCELMODE()
	ON_MESSAGE(WM_MOUSELEAVE, OnMouseLeave)
END_MESSAGE_MAP()

CSignatureMenuPane::CSignatureMenuPane()
	: m_nHover(-1)
	, m_bTracking(FALSE)
{
}

CSignatureMenuPane::~CSignatureMenuPane()
{
}

BOOL CSignatureMenuPane::CreatePane(CWnd* pParent)
{
	LPCTSTR cls = AfxRegisterWndClass(CS_DBLCLKS, ::LoadCursor(NULL, IDC_ARROW), NULL, NULL);
	if (!CreateEx(0, cls, L"", WS_POPUP, CRect(0, 0, kMenuW, kMenuH), pParent, 0)) return FALSE;
	CRgn rgn;
	rgn.CreateRoundRectRgn(0, 0, kMenuW + 1, kMenuH + 1, 18, 18);
	SetWindowRgn(rgn, FALSE);
	redactui::Theme::Get().Refresh();
	return TRUE;
}

void CSignatureMenuPane::HidePane()
{
	if (GetSafeHwnd()) ShowWindow(SW_HIDE);
}

CRect CSignatureMenuPane::ItemRect(int nIndex) const
{
	return CRect(kPad, RowTop(nIndex), kMenuW - kPad, RowTop(nIndex) + RowHeight(nIndex));
}

int CSignatureMenuPane::HitTest(const CPoint& pt) const
{
	for (int i = ROW_PLACE; i < ROW_COUNT; i++) {
		if (i == ROW_SEP1 || i == ROW_SEP2 || i == ROW_SEP3) continue;
		if (ItemRect(i).PtInRect(pt)) return i;
	}
	return -1;
}

BOOL CSignatureMenuPane::OnEraseBkgnd(CDC*)
{
	return TRUE;
}

void CSignatureMenuPane::OnPaint()
{
	CPaintDC dc(this);
	CRect rc;
	GetClientRect(&rc);
	CDC mem;
	mem.CreateCompatibleDC(&dc);
	CBitmap bmp;
	bmp.CreateCompatibleBitmap(&dc, rc.Width(), rc.Height());
	CBitmap* old = mem.SelectObject(&bmp);
	mem.SetBkMode(TRANSPARENT);
	redactui::Theme& th = redactui::Theme::Get();
	th.Refresh();
	Graphics g(mem.GetSafeHdc());
	g.SetSmoothingMode(SmoothingModeAntiAlias);
	g.SetPixelOffsetMode(PixelOffsetModeHalf);
	CSkinMgr::FilleRect(g, rc, th.Card(), FALSE);
	RectF all(0, 0, (REAL)rc.Width(), (REAL)rc.Height());
	redactui::FillRoundRect(g, all, 9, th.Card());
	redactui::StrokeRoundRect(g, RectF(0.5f, 0.5f, all.Width - 1, all.Height - 1), 9,
		redactui::Blend(th.FieldBorder(), th.Card(), 0.45f));

	{
		CRect r = ItemRect(ROW_LABEL);
		RectF rf((REAL)r.left + 9, (REAL)r.top, (REAL)r.Width() - 18, (REAL)r.Height());
		redactui::DrawLabel(g, SigStr(IDS_SIG_TITLE), rf, th.TextFaint(), 10, th.FontFamily(),
			redactui::RTA_LEFT, false, false, true);
		redactui::DrawLabel(g, L"SIGNATURE", rf, th.TextFaint(), 9, th.FontFamily(),
			redactui::RTA_RIGHT, false, false, true);
	}

	struct ItemDef { int row; redactui::IconKind icon; CString text; UINT cmd; };
	const ItemDef items[] = {
		{ ROW_PLACE, redactui::ICON_SHIELD, SigStr(IDS_SIG_MENU_PLACE), ID_SIG_MENU_PLACE },
		{ ROW_SIGNDOC, redactui::ICON_TEXT, SigStr(IDS_SIG_MENU_SIGN_DOC), ID_SIG_MENU_SIGNDOC },
		{ ROW_CERTV, redactui::ICON_CHECK, SigStr(IDS_SIG_MENU_CERT_VIS), ID_SIG_MENU_CERTIFY_VIS },
		{ ROW_CERTI, redactui::ICON_PAGE, SigStr(IDS_SIG_MENU_CERT_INV), ID_SIG_MENU_CERTIFY_INV },
		{ ROW_VALIDATE, redactui::ICON_SEARCH, SigStr(IDS_SIG_MENU_VALIDATE), ID_SIG_MENU_VALIDATE },
		{ ROW_IDS, redactui::ICON_INFO, SigStr(IDS_SIG_MENU_IDS), ID_SIG_MENU_IDS },
		{ ROW_PREFS, redactui::ICON_SETTINGS, SigStr(IDS_SIG_MENU_PREFS), ID_SIG_MENU_PREFS },
		{ ROW_TOGGLE, redactui::ICON_PANEL, SigStr(IDS_SIG_MENU_PANEL), ID_SIG_MENU_PANEL },
	};
	for (int i = 0; i < _countof(items); i++) {
		const ItemDef& it = items[i];
		bool hover = m_nHover == it.row;
		CRect r = ItemRect(it.row);
		RectF rf((REAL)r.left, (REAL)r.top, (REAL)r.Width(), (REAL)r.Height());
		if (hover) {
			redactui::FillRoundRect(g, RectF(rf.X + 3, rf.Y + 2, rf.Width - 6, rf.Height - 4), 6,
				th.RowHover());
		}
		redactui::DrawIcon(g, it.icon, RectF(rf.X + 13, rf.Y + (rf.Height - 15) / 2, 15, 15),
			th.IconMuted(), 1.7f);
		redactui::DrawLabel(g, it.text, RectF(rf.X + 37, rf.Y, rf.Width - 49, rf.Height),
			th.Text(), 12, th.FontFamily(), redactui::RTA_LEFT, false, true, true);
	}
	for (int sep = ROW_SEP1; sep <= ROW_SEP3; sep += ROW_SEP2 - ROW_SEP1) {
		CRect r = ItemRect(sep);
		SolidBrush br(th.Sep());
		g.FillRectangle(&br, RectF((REAL)r.left + 6, (REAL)r.top + 4, (REAL)r.Width() - 12, 1.0f));
	}

	dc.BitBlt(0, 0, rc.Width(), rc.Height(), &mem, 0, 0, SRCCOPY);
	mem.SelectObject(old);
}

void CSignatureMenuPane::OnMouseMove(UINT nFlags, CPoint point)
{
	if (!m_bTracking) {
		TRACKMOUSEEVENT tme = { sizeof(tme), TME_LEAVE, GetSafeHwnd(), 0 };
		TrackMouseEvent(&tme);
		m_bTracking = TRUE;
	}
	int h = HitTest(point);
	if (h != m_nHover) {
		m_nHover = h;
		Invalidate(FALSE);
	}
	CWnd::OnMouseMove(nFlags, point);
}

LRESULT CSignatureMenuPane::OnMouseLeave(WPARAM, LPARAM)
{
	m_bTracking = FALSE;
	m_nHover = -1;
	Invalidate(FALSE);
	return 0;
}

void CSignatureMenuPane::OnLButtonUp(UINT nFlags, CPoint point)
{
	int hit = HitTest(point);
	if (hit >= 0) {
		UINT cmd = 0;
		switch (hit) {
		case ROW_PLACE: cmd = ID_SIG_MENU_PLACE; break;
		case ROW_SIGNDOC: cmd = ID_SIG_MENU_SIGNDOC; break;
		case ROW_CERTV: cmd = ID_SIG_MENU_CERTIFY_VIS; break;
		case ROW_CERTI: cmd = ID_SIG_MENU_CERTIFY_INV; break;
		case ROW_VALIDATE: cmd = ID_SIG_MENU_VALIDATE; break;
		case ROW_IDS: cmd = ID_SIG_MENU_IDS; break;
		case ROW_PREFS: cmd = ID_SIG_MENU_PREFS; break;
		case ROW_TOGGLE: cmd = ID_SIG_MENU_PANEL; break;
		}
		if (cmd && AfxGetMainWnd()) AfxGetMainWnd()->SendMessage(WM_COMMAND, cmd);
		HidePane();
	}
	CWnd::OnLButtonUp(nFlags, point);
}

void CSignatureMenuPane::OnActivate(UINT nState, CWnd* pWndOther, BOOL bMinimized)
{
	CWnd::OnActivate(nState, pWndOther, bMinimized);
	if (nState == WA_INACTIVE) HidePane();
}

void CSignatureMenuPane::OnCancelMode()
{
	HidePane();
	CWnd::OnCancelMode();
}
