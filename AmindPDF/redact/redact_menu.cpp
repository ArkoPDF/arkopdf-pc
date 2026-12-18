#include "pch.h"
#include "redact_menu.h"

#include "../AmindPDF.h"
#include "../Amd_Language.h"
#include "../SkinMgr/SkinMgr.h"
#include "../internalSDK/iAmdEdt_Names.h"
#include "redact_draw.h"
#include "redact_icons.h"
#include "redact_theme.h"
#include "redact_engine.h"

#include <vector>

using namespace Gdiplus;
using namespace redactui;

static CString _Str(UINT id)
{
	return CAmdEdt_LanguageMgr::LoadString("AmindPDF", id);
}

namespace {

const int kMenuW = 220;
const int kMenuH = 252;
const int kPad = 4;
const int kLabelH = 22;
const int kItemH = 34;
const int kSepH = 9;

enum MenuRow
{
	ROW_LABEL = 0,
	ROW_MARK,
	ROW_PAGE,
	ROW_SEP1,
	ROW_APPLY,
	ROW_SEARCH,
	ROW_SEP2,
	ROW_APPEARANCE,
	ROW_TOGGLE,
	ROW_COUNT
};

int RowTop(int row)
{
	int y = kPad;
	switch (row) {
	case ROW_LABEL: return y;
	case ROW_MARK: return y + kLabelH;
	case ROW_PAGE: return y + kLabelH + kItemH;
	case ROW_SEP1: return y + kLabelH + kItemH * 2;
	case ROW_APPLY: return y + kLabelH + kItemH * 2 + kSepH;
	case ROW_SEARCH: return y + kLabelH + kItemH * 3 + kSepH;
	case ROW_SEP2: return y + kLabelH + kItemH * 4 + kSepH;
	case ROW_APPEARANCE: return y + kLabelH + kItemH * 4 + kSepH * 2;
	case ROW_TOGGLE: return y + kLabelH + kItemH * 5 + kSepH * 2;
	}
	return 0;
}

int RowHeight(int row)
{
	if (row == ROW_LABEL) return kLabelH;
	if (row == ROW_SEP1 || row == ROW_SEP2) return kSepH;
	return kItemH;
}

} 

BEGIN_MESSAGE_MAP(CRedactMenuPane, CWnd)
	ON_WM_PAINT()
	ON_WM_ERASEBKGND()
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONUP()
	ON_WM_ACTIVATE()
	ON_WM_CANCELMODE()
	ON_WM_SHOWWINDOW()
	ON_MESSAGE(WM_MOUSELEAVE, OnMouseLeave)
END_MESSAGE_MAP()

CRedactMenuPane::CRedactMenuPane()
	: m_nHover(-1)
	, m_nCount(0)
	, m_bTracking(FALSE)
{
}

CRedactMenuPane::~CRedactMenuPane()
{
}

BOOL CRedactMenuPane::CreatePane(CWnd* pParent)
{
	LPCTSTR cls = AfxRegisterWndClass(CS_DBLCLKS, ::LoadCursor(NULL, IDC_ARROW), NULL, NULL);
	if (!CreateEx(0, cls, L"", WS_POPUP,
		CRect(0, 0, kMenuW, kMenuH), pParent, 0)) {
		return FALSE;
	}
	CRgn rgn;
	rgn.CreateRoundRectRgn(0, 0, kMenuW + 1, kMenuH + 1, 18, 18);
	SetWindowRgn(rgn, FALSE);
	Theme::Get().Refresh();
	return TRUE;
}

void CRedactMenuPane::SetMarkCount(int nCount)
{
	m_nCount = nCount;
	if (GetSafeHwnd()) Invalidate(FALSE);
}

void CRedactMenuPane::HidePane()
{
	if (GetSafeHwnd()) ShowWindow(SW_HIDE);
}

CRect CRedactMenuPane::ItemRect(int nIndex) const
{
	return CRect(kPad, RowTop(nIndex), kMenuW - kPad, RowTop(nIndex) + RowHeight(nIndex));
}

int CRedactMenuPane::HitTest(const CPoint& pt) const
{
	for (int i = ROW_MARK; i < ROW_COUNT; i++) {
		if (i == ROW_SEP1 || i == ROW_SEP2) continue;
		if (ItemRect(i).PtInRect(pt)) {
			if (i == ROW_APPLY && m_nCount <= 0) return -1;
			return i;
		}
	}
	return -1;
}

BOOL CRedactMenuPane::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;
}

void CRedactMenuPane::OnPaint()
{
	CPaintDC dc(this);
	CRect rcClient;
	GetClientRect(&rcClient);

	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap bmp;
	bmp.CreateCompatibleBitmap(&dc, rcClient.Width(), rcClient.Height());
	CBitmap* pOld = memDC.SelectObject(&bmp);
	memDC.SetBkMode(TRANSPARENT);
	Theme& th = Theme::Get();
	Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(SmoothingModeAntiAlias);
	g.SetPixelOffsetMode(PixelOffsetModeHalf);
	CSkinMgr::FilleRect(g, rcClient, th.Card(), FALSE);

	RectF rcAll(0, 0, (REAL)rcClient.Width(), (REAL)rcClient.Height());
	FillRoundRect(g, rcAll, 9, th.Card());
	StrokeRoundRect(g, RectF(0.5f, 0.5f, rcAll.Width - 1, rcAll.Height - 1), 9,
		Blend(th.FieldBorder(), th.Card(), 0.45f));

	
	{
		CRect rc = ItemRect(ROW_LABEL);
		RectF rcF((REAL)rc.left + 9, (REAL)rc.top, (REAL)rc.Width() - 18, (REAL)rc.Height());
		DrawLabel(g, _Str(IDS_REDACT_MENU_LABEL), rcF, th.TextFaint(), 10, th.FontFamily(),
			RTA_LEFT, false, false, true);
		DrawLabel(g, L"REDACTION", rcF, th.TextFaint(), 9, th.FontFamily(),
			RTA_RIGHT, false, false, true);
	}

	struct ItemDef
	{
		int row;
		IconKind icon;
		CString text;
		UINT cmd;
		BOOL bApplyRow;
	};
	const ItemDef items[] = {
		{ ROW_MARK, ICON_TEXT, _Str(IDS_REDACT_MENU_MARK), ID_MBTN_PROTECT_REDACTION, FALSE },
		{ ROW_PAGE, ICON_PAGE, _Str(IDS_REDACT_MENU_PAGE), ID_REDACT_MENU_PAGE, FALSE },
		{ ROW_APPLY, ICON_SHIELD, _Str(IDS_REDACT_MENU_APPLY), ID_REDACT_MENU_APPLY, TRUE },
		{ ROW_SEARCH, ICON_SEARCH, _Str(IDS_REDACT_MENU_SEARCH), ID_REDACT_MENU_SEARCH, FALSE },
		{ ROW_APPEARANCE, ICON_SETTINGS, _Str(IDS_REDACT_MENU_APPEARANCE), ID_REDACT_MENU_APPEARANCE, FALSE },
		{ ROW_TOGGLE, ICON_PANEL, _Str(IDS_REDACT_MENU_TOGGLE), ID_REDACT_MENU_TOGGLE, FALSE },
	};

	for (int i = 0; i < _countof(items); i++) {
		const ItemDef& it = items[i];
		BOOL bDisabled = it.bApplyRow && m_nCount <= 0;
		BOOL bHover = (m_nHover == it.row) && !bDisabled;
		CRect rc = ItemRect(it.row);
		RectF rcF((REAL)rc.left, (REAL)rc.top, (REAL)rc.Width(), (REAL)rc.Height());
		if (bHover) {
			FillRoundRect(g, RectF(rcF.X + 3, rcF.Y + 2, rcF.Width - 6, rcF.Height - 4), 6,
				th.RowHover());
		}
		Color clrText = bDisabled ? th.TextFaint() : th.Text();
		Color clrIcon = bDisabled ? th.TextFaint() : th.IconMuted();
		RectF rcIcon(rcF.X + 13, rcF.Y + (rcF.Height - 15) / 2, 15, 15);
		DrawIcon(g, it.icon, rcIcon, clrIcon, 1.7f);

		RectF rcText(rcF.X + 37, rcF.Y, rcF.Width - 37 - 12, rcF.Height);
		DrawLabel(g, it.text, rcText, clrText, 12.5f, th.FontFamily(),
			RTA_LEFT, false, true, true);

		if (it.bApplyRow) {
			CString cs;
			cs.Format(L"%d", m_nCount);
			RectF rcBadge(rcF.GetRight() - 12 - 20, rcF.Y + (rcF.Height - 17) / 2, 20, 17);
			FillRoundRect(g, rcBadge, 8.5f, bDisabled ? th.ChipBg() : th.AccentWeak());
			DrawLabel(g, cs, rcBadge, bDisabled ? th.TextFaint() : th.Accent(),
				10, th.FontFamily(), RTA_CENTER, false, false, true);
		}
	}

	
	for (int sep = ROW_SEP1; sep <= ROW_SEP2; sep += (ROW_SEP2 - ROW_SEP1)) {
		CRect rc = ItemRect(sep);
		SolidBrush br(th.Sep());
		g.FillRectangle(&br, RectF((REAL)rc.left + 6, (REAL)rc.top + 4,
			(REAL)rc.Width() - 12, 1.0f));
	}

	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	memDC.SelectObject(pOld);
}

void CRedactMenuPane::OnMouseMove(UINT nFlags, CPoint point)
{
	if (!m_bTracking) {
		TRACKMOUSEEVENT tme = { sizeof(TRACKMOUSEEVENT), TME_LEAVE, GetSafeHwnd(), 0 };
		::TrackMouseEvent(&tme);
		m_bTracking = TRUE;
	}
	int nHover = HitTest(point);
	if (nHover != m_nHover) {
		m_nHover = nHover;
		Invalidate(FALSE);
	}
	CWnd::OnMouseMove(nFlags, point);
}

LRESULT CRedactMenuPane::OnMouseLeave(WPARAM, LPARAM)
{
	m_bTracking = FALSE;
	if (m_nHover != -1) {
		m_nHover = -1;
		Invalidate(FALSE);
	}
	return 0;
}

void CRedactMenuPane::OnLButtonUp(UINT nFlags, CPoint point)
{
	int nHit = HitTest(point);
	if (nHit >= 0) {
		UINT uCmd = 0;
		switch (nHit) {
		case ROW_MARK: {
			iAmdEdt_Tool* pTool = theApp.GetCurTool();
			BOOL bActive = pTool && 0 == CStringA(pTool->GetName()).Compare(TNAME_REDACT);
			if (!bActive) {
				if (CWnd* pMain = AfxGetMainWnd()) {
					pMain->SendMessage(WM_COMMAND, ID_MBTN_PROTECT_REDACTION);
				}
			}
			break;
		}
		case ROW_PAGE: uCmd = ID_REDACT_MENU_PAGE; break;
		case ROW_APPLY: uCmd = ID_REDACT_MENU_APPLY; break;
		case ROW_SEARCH: uCmd = ID_REDACT_MENU_SEARCH; break;
		case ROW_APPEARANCE: uCmd = ID_REDACT_MENU_APPEARANCE; break;
		case ROW_TOGGLE: uCmd = ID_REDACT_MENU_TOGGLE; break;
		}
		if (uCmd && AfxGetMainWnd()) {
			AfxGetMainWnd()->SendMessage(WM_COMMAND, uCmd);
		}
		HidePane();
	}
	CWnd::OnLButtonUp(nFlags, point);
}

void CRedactMenuPane::OnActivate(UINT nState, CWnd* pWndOther, BOOL bMinimized)
{
	CWnd::OnActivate(nState, pWndOther, bMinimized);
	if (nState == WA_INACTIVE) {
		HidePane();
	}
}

void CRedactMenuPane::OnCancelMode()
{
	HidePane();
	CWnd::OnCancelMode();
}

void CRedactMenuPane::OnShowWindow(BOOL bShow, UINT nStatus)
{
	CWnd::OnShowWindow(bShow, nStatus);
	if (!bShow) return;
	int n = 0;
	iAmdEdt_Document* pDoc = theApp.GetCurDoc();
	if (pDoc) {
		std::vector<RedactMarkInfo> marks;
		CAmdEdt_RedactEngine::CollectMarks(pDoc, marks);
		n = (int)marks.size();
	}
	m_nCount = n;
	Invalidate(FALSE);
}
