#include "pch.h"
#include "compare_view.h"
#include "compare_engine.h"

#include "../Amd_Language.h"
#include "../SkinMgr/SkinMgr.h"

#include <gdiplus.h>
#include <string>

using namespace Gdiplus;

IMPLEMENT_DYNCREATE(CAmdEdt_CompareView, CView)

namespace {




#define C_CANVAS_BG     (CSkinMgr::Get()->m_clrViewBg.ToCOLORREF())
#define C_TOOLBAR_BG    (CSkinMgr::Get()->m_clrTitleBarBg.ToCOLORREF())
#define C_TOOLBAR_LINE  (CSkinMgr::Get()->m_clrDlgSep.ToCOLORREF())
#define C_PANEL_BG      (CSkinMgr::Get()->m_clrNavViewBg.ToCOLORREF())
#define C_PANEL_LINE    (CSkinMgr::Get()->m_clrDlgBlockBorder.ToCOLORREF())
#define C_ACCENT        (CSkinMgr::Get()->m_clrAccent.ToCOLORREF())
#define C_ACCENT_WEAK   (CSkinMgr::Get()->m_clrDlgTabBtnBgN.ToCOLORREF())
#define C_ACCENT_MID    (CSkinMgr::Get()->m_clrDlgEditBorderN.ToCOLORREF())
#define C_TEXT          (CSkinMgr::Get()->m_clrText36.ToCOLORREF())
#define C_MUTED         (CSkinMgr::Get()->m_clrText129.ToCOLORREF())
#define C_BORDER        (CSkinMgr::Get()->m_clrDlgBlockBorder.ToCOLORREF())
#define C_HOVER         (CSkinMgr::Get()->m_clrDlgBtnHov.ToCOLORREF())
#define C_CARD_BG       (CSkinMgr::Get()->m_clrDlgEditBg.ToCOLORREF())
const COLORREF C_DEL = RGB(0xE5, 0x39, 0x35);
const COLORREF C_ADD = RGB(0x43, 0xA0, 0x47);
const COLORREF C_MOD = RGB(0xFB, 0x8C, 0x00);

const int kToolbarH = 54;
const int kPanelW = 348;
const int kPanelHeadH = 46;
const int kFilterRowH = 36;
const int kSegH = 30;
const int kBtnH = 34;

CString VStr(UINT id)
{
	return CAmdEdt_LanguageMgr::LoadString("AmindPDF", id);
}

Color Col(COLORREF c, BYTE a = 255)
{
	return Color(a, GetRValue(c), GetGValue(c), GetBValue(c));
}

void FillRound(Graphics& g, const CRect& r, float rad, Color fill, Color border, float bw = 1.f)
{
	GraphicsPath p;
	const float x = (float)r.left + 0.5f, y = (float)r.top + 0.5f;
	const float w = (float)r.Width() - 1.f, h = (float)r.Height() - 1.f;
	if (w <= 0.f || h <= 0.f) return;
	float d = rad * 2.f;
	if (d > w) d = w;
	if (d > h) d = h;
	p.AddArc(x, y, d, d, 180.f, 90.f);
	p.AddArc(x + w - d, y, d, d, 270.f, 90.f);
	p.AddArc(x + w - d, y + h - d, d, d, 0.f, 90.f);
	p.AddArc(x, y + h - d, d, d, 90.f, 90.f);
	p.CloseFigure();
	SolidBrush fb(fill);
	g.FillPath(&fb, &p);
	if (border.GetA() > 0) {
		Pen pen(border, bw);
		g.DrawPath(&pen, &p);
	}
}

} 

BEGIN_MESSAGE_MAP(CAmdEdt_CompareView, CView)
	ON_WM_CREATE()
	ON_WM_SIZE()
	ON_WM_CLOSE()
	ON_WM_PAINT()
	ON_WM_ERASEBKGND()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_WM_MOUSEWHEEL()
	ON_WM_SHOWWINDOW()
	ON_MESSAGE(WM_APP + 0x52, OnListSel)
END_MESSAGE_MAP()

CAmdEdt_CompareView::CAmdEdt_CompareView()
{
}

CAmdEdt_CompareView::~CAmdEdt_CompareView()
{
	
	if (m_pCanvas) {
		delete m_pCanvas;
		m_pCanvas = NULL;
	}
	if (m_pList) {
		delete m_pList;
		m_pList = NULL;
	}
}

int CAmdEdt_CompareView::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CView::OnCreate(lpCreateStruct) == -1) return -1;

	
	m_fontUi.CreateFont(-12, 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET,
		OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH, L"Segoe UI");
	m_fontBold.CreateFont(-12, 0, 0, 0, FW_SEMIBOLD, 0, 0, 0, DEFAULT_CHARSET,
		OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH, L"Segoe UI");
	m_fontSmall.CreateFont(-11, 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET,
		OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH, L"Segoe UI");

	m_pCanvas = new CCompareCanvas();
	if (!m_pCanvas->Create(NULL, WS_CHILD | WS_VISIBLE | SS_NOTIFY,
		CRect(0, 0, 0, 0), this, IDC_CMP_CANVAS)) {
		delete m_pCanvas;
		m_pCanvas = NULL;
		return -1;
	}
	m_pList = new CCompareChangeList();
	if (!m_pList->Create(NULL, WS_CHILD | WS_VISIBLE | SS_NOTIFY,
		CRect(0, 0, 0, 0), this, IDC_CMP_LIST)) {
		delete m_pList;
		m_pList = NULL;
		return -1;
	}
	m_pList->m_pNotify = this;
	m_pList->m_uNotifyMsg = WM_APP + 0x52;
	return 0;
}

void CAmdEdt_CompareView::OnSize(UINT nType, int cx, int cy)
{
	CView::OnSize(nType, cx, cy);
	if (cx > 0 && cy > 0) LayoutChildren();
	Invalidate();
}

void CAmdEdt_CompareView::OnClose()
{
	
	
	
	CWnd* pFrame = AfxGetMainWnd();
	if (pFrame && pFrame->GetSafeHwnd()) {
		pFrame->PostMessage(WM_COMPARE_CLOSE);
	}
}

void CAmdEdt_CompareView::OnShowWindow(BOOL bShow, UINT nStatus)
{
	CView::OnShowWindow(bShow, nStatus);

	if (bShow) {
		LayoutChildren();
		Invalidate();
		UpdateWindow();
	}
}

void CAmdEdt_CompareView::LayoutChildren()
{
	CRect rc;
	GetClientRect(&rc);
	int panelW = kPanelW;
	if (panelW > rc.Width() / 3) panelW = rc.Width() / 3;
	if (panelW < 240) panelW = 240;

	if (m_pCanvas && m_pCanvas->GetSafeHwnd()) {
		m_pCanvas->MoveWindow(0, kToolbarH, rc.Width() - panelW, rc.Height() - kToolbarH);
	}
	if (m_pList && m_pList->GetSafeHwnd()) {
		const int listTop = kToolbarH + kPanelHeadH + kFilterRowH;
		m_pList->MoveWindow(rc.Width() - panelW + 10, listTop,
			panelW - 20, rc.Height() - listTop - 12);
	}
}

void CAmdEdt_CompareView::SetResult(const CString& oldPath, const CString& newPath,
	const std::vector<compare::PageDiff>* pages,
	const std::vector<compare::PageRevision>* revisions,
	const compare::CompareOptions& opt, const compare::AiCompareResult* ai)
{
	m_csOldPath = oldPath;
	m_csNewPath = newPath;
	m_opt = opt;
	m_pages.clear();
	if (pages) m_pages = *pages;
	m_revisions.clear();
	if (revisions) m_revisions = *revisions;
	m_bHasAi = FALSE;
	if (ai && ai->ok) {
		m_ai = *ai;
		m_bHasAi = TRUE;
	}
	m_nSelPage = -1;
	m_nSelRegion = -1;

	if (m_pCanvas && m_pCanvas->GetSafeHwnd()) {
		m_pCanvas->SetData(m_csOldPath, m_csNewPath, &m_pages, m_opt);
		m_pCanvas->SetRevisions(&m_revisions);
		m_pCanvas->SetViewMode(m_nView);
	}
	if (m_pList && m_pList->GetSafeHwnd()) {
		m_pList->SetData(&m_pages, m_opt);
		if (m_bHasAi) m_pList->SetAiResult(&m_ai);
	}
	Invalidate();
}

void CAmdEdt_CompareView::RefreshLayout()
{
	LayoutChildren();
	Invalidate();
}

void CAmdEdt_CompareView::ScrollCanvas(int )
{
	if (m_pCanvas) m_pCanvas->SendMessage(WM_MOUSEWHEEL, MAKEWPARAM(0, -120 * 1), 0);
}

void CAmdEdt_CompareView::ApplyFilter(int filter)
{
	m_nFilter = filter;
	if (m_pList) m_pList->SetFilter(filter);
	if (m_pCanvas) m_pCanvas->SetFilter(filter);
	Invalidate();
}

void CAmdEdt_CompareView::UpdateSelection()
{
	if (m_pList) m_pList->SetSelected(m_nSelPage, m_nSelRegion);
	if (m_pCanvas) m_pCanvas->FocusRegion(m_nSelPage, m_nSelRegion);
}

void CAmdEdt_CompareView::StepRegion(int dir)
{
	
	if (m_bHasAi) {
		const int n = (int)m_ai.changes.size();
		if (n <= 0) return;
		int cur = -1;
		for (int i = 0; i < n; ++i) {
			if (i == m_nSelRegion && m_ai.changes[i].pageIndex == m_nSelPage) {
				cur = i;
				break;
			}
		}
		int next = (cur < 0) ? (dir > 0 ? 0 : n - 1) : cur + dir;
		if (next < 0) next = n - 1;
		if (next >= n) next = 0;

		m_nSelPage = m_ai.changes[next].pageIndex;
		m_nSelRegion = next;
		if (m_pList) m_pList->SetSelected(m_nSelPage, m_nSelRegion);
		if (m_pCanvas) m_pCanvas->FocusRegion(m_nSelPage, m_ai.changes[next].region);
		Invalidate();
		return;
	}

	struct Item {
		int page;
		int region;
	};
	std::vector<Item> items;
	for (const compare::PageDiff& pd : m_pages) {
		for (size_t i = 0; i < pd.regions.size(); ++i) {
			const compare::DiffRegion& r = pd.regions[i];
			if (m_nFilter == 1 && r.type != compare::DIFF_DELETED) continue;
			if (m_nFilter == 2 && r.type != compare::DIFF_ADDED) continue;
			if (m_nFilter == 3 && r.type != compare::DIFF_MODIFIED) continue;
			items.push_back({ pd.pageIndex, (int)i });
		}
	}
	if (items.empty()) return;

	int cur = -1;
	for (size_t i = 0; i < items.size(); ++i) {
		if (items[i].page == m_nSelPage && items[i].region == m_nSelRegion) {
			cur = (int)i;
			break;
		}
	}
	int next = (cur < 0) ? (dir > 0 ? 0 : (int)items.size() - 1) : cur + dir;
	if (next < 0) next = (int)items.size() - 1;
	if (next >= (int)items.size()) next = 0;

	m_nSelPage = items[next].page;
	m_nSelRegion = items[next].region;
	UpdateSelection();
	Invalidate();
}

LRESULT CAmdEdt_CompareView::OnListSel(WPARAM wParam, LPARAM lParam)
{
	const int page = (int)wParam;
	const int region = (int)(short)LOWORD((DWORD)lParam);
	const int focus = (int)(short)HIWORD((DWORD)lParam);
	if (page < 0) return 0;
	m_nSelPage = page;
	m_nSelRegion = region;
	
	if (m_pList) m_pList->SetSelected(page, region);
	if (m_pCanvas) m_pCanvas->FocusRegion(page, focus);   
	Invalidate();
	return 0;
}



void CAmdEdt_CompareView::DrawToolbar(CDC& dc)
{
	CRect rc;
	GetClientRect(&rc);
	dc.FillSolidRect(0, 0, rc.Width(), kToolbarH, C_TOOLBAR_BG);
	dc.FillSolidRect(0, kToolbarH - 1, rc.Width(), 1, C_TOOLBAR_LINE);

	Graphics g(dc.GetSafeHdc());
	g.SetSmoothingMode(SmoothingModeAntiAlias);
	g.SetTextRenderingHint(TextRenderingHintClearTypeGridFit);

	CFont* pOld = dc.SelectObject(&m_fontUi);
	dc.SetBkMode(TRANSPARENT);

	
	const wchar_t* names[3] = { L"双栏并排", L"单栏修订", L"区域高亮" };
	int x = 14;
	const int y = (kToolbarH - kSegH) / 2;
	int totalW = 0;
	int wds[3] = { 0, 0, 0 };
	for (int i = 0; i < 3; ++i) {
		CSize sz = dc.GetTextExtent(names[i]);
		wds[i] = sz.cx + 20;
		totalW += wds[i] + 2;
	}
	CRect rcSeg(x, y, x + totalW + 2, y + kSegH);
	FillRound(g, rcSeg, 7.f, Col(C_HOVER), Col(C_HOVER));

	x += 3;
	for (int i = 0; i < 3; ++i) {
		CRect item(x, y + 2, x + wds[i], y + kSegH - 2);
		if (i == m_nView) {
			FillRound(g, item, 5.f, Col(C_CARD_BG), Col(C_BORDER));
			dc.SelectObject(&m_fontBold);
			dc.SetTextColor(C_TEXT);
		}
		else {
			dc.SelectObject(&m_fontUi);
			dc.SetTextColor(C_MUTED);
		}
		dc.DrawText(names[i], item, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
		m_rcSeg[i] = item;
		x += wds[i] + 2;
	}

	
	x = rcSeg.right + 10;
	CRect rcNav(x, y, x + 26 + 80 + 26 + 4, y + kSegH);
	FillRound(g, rcNav, 8.f, Col(C_CARD_BG), Col(C_BORDER));
	m_rcPrev.SetRect(rcNav.left + 3, rcNav.top + 2, rcNav.left + 29, rcNav.bottom - 2);
	m_rcNext.SetRect(rcNav.right - 29, rcNav.top + 2, rcNav.right - 3, rcNav.bottom - 2);
	dc.SelectObject(&m_fontBold);
	dc.SetTextColor(C_TEXT);
	dc.DrawText(L"\x2039", m_rcPrev, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
	dc.DrawText(L"\x203A", m_rcNext, DT_CENTER | DT_VCENTER | DT_SINGLELINE);

	int nTotal = 0, nCur = 0;
	for (const compare::PageDiff& pd : m_pages) {
		for (size_t i = 0; i < pd.regions.size(); ++i) {
			const compare::DiffRegion& r = pd.regions[i];
			if (m_nFilter == 1 && r.type != compare::DIFF_DELETED) continue;
			if (m_nFilter == 2 && r.type != compare::DIFF_ADDED) continue;
			if (m_nFilter == 3 && r.type != compare::DIFF_MODIFIED) continue;
			++nTotal;
			if (pd.pageIndex == m_nSelPage && (int)i == m_nSelRegion) nCur = nTotal;
		}
	}
	CString csCount;
	if (m_bHasAi) {
		csCount.Format(L"%d", (int)m_ai.changes.size());
	}
	else if (nTotal > 0) csCount.Format(L"%d / %d", nCur, nTotal);
	else csCount = VStr(IDS_CMP_NO_DIFF);
	CRect rcCount(m_rcPrev.right, rcNav.top, m_rcNext.left, rcNav.bottom);
	dc.SelectObject(&m_fontSmall);
	dc.SetTextColor(C_MUTED);
	dc.DrawText(csCount, rcCount, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);

	
	CRect rcClose(rc.right - 14 - 88, y + 2, rc.right - 14, y + kBtnH - 2);
	CRect rcExport(rcClose.left - 8 - 88, y + 2, rcClose.left - 8, y + kBtnH - 2);
	m_rcExport = rcExport;
	m_rcClose = rcClose;
	FillRound(g, rcExport, 8.f, Col(C_CARD_BG), Col(C_BORDER));
	FillRound(g, rcClose, 8.f, Col(C_CARD_BG), Col(C_BORDER));
	dc.SelectObject(&m_fontUi);
	dc.SetTextColor(C_TEXT);
	dc.DrawText(L"导出报告", rcExport, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
	dc.DrawText(L"关闭对比", rcClose, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);

	
	if (m_bHasAi) {
		CRect rcPill(rcExport.left - 8 - 72, y + 6, rcExport.left - 8, y + kBtnH - 6);
		FillRound(g, rcPill, 11.f, Col(C_ACCENT_WEAK), Col(C_ACCENT_MID));
		dc.SelectObject(&m_fontSmall);
		dc.SetTextColor(C_ACCENT);
		dc.DrawText(L"AI 对比", rcPill, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
	}

	dc.SelectObject(pOld);
}

void CAmdEdt_CompareView::DrawPanelChrome(CDC& dc)
{
	CRect rc;
	GetClientRect(&rc);
	int panelW = kPanelW;
	if (panelW > rc.Width() / 3) panelW = rc.Width() / 3;
	if (panelW < 240) panelW = 240;
	const int left = rc.Width() - panelW;

	dc.FillSolidRect(left, kToolbarH, panelW, rc.Height() - kToolbarH, C_PANEL_BG);
	dc.FillSolidRect(left, kToolbarH, 1, rc.Height() - kToolbarH, C_PANEL_LINE);
	dc.FillSolidRect(left, kToolbarH, panelW, 1, C_PANEL_LINE);
	dc.FillSolidRect(left, kToolbarH + kPanelHeadH, panelW, 1, C_PANEL_LINE);

	Graphics g(dc.GetSafeHdc());
	g.SetSmoothingMode(SmoothingModeAntiAlias);
	g.SetTextRenderingHint(TextRenderingHintClearTypeGridFit);

	
	CSkinMgr* pSkin = CSkinMgr::Get();
	const CString csFont = pSkin ? pSkin->m_csFontMain : CString(L"Segoe UI");
	const float fsBody = pSkin ? pSkin->m_fHomeBtnTitleFontSize4 : 9.f;

	
	CRect rcTitle(left + 14, kToolbarH, left + panelW - 14, kToolbarH + kPanelHeadH);
	CSkinMgr::DrawText(g, m_bHasAi ? CString(L"AI 分析") : CString(L"变更列表"),
		RectF((float)rcTitle.left, (float)rcTitle.top, (float)rcTitle.Width(), (float)rcTitle.Height()),
		FALSE, TRUE, TRUE, Col(C_TEXT), csFont, fsBody, FontStyleBold);

	int del = 0, add = 0, mod = 0;
	for (const compare::PageDiff& pd : m_pages) {
		del += pd.deleted;
		add += pd.added;
		mod += pd.modified;
	}
	CString csCount;
	if (m_bHasAi) csCount.Format(L"%d 项变更", (int)m_ai.changes.size());
	else csCount.Format(L"删除 %d · 新增 %d · 修改 %d", del, add, mod);
	CRect rcCount(left + 90, kToolbarH, left + panelW - 14, kToolbarH + kPanelHeadH);
	CSkinMgr::DrawText(g, csCount,
		RectF((float)rcCount.left, (float)rcCount.top, (float)rcCount.Width(), (float)rcCount.Height()),
		FALSE, TRUE, TRUE, Col(C_MUTED), csFont, fsBody, FontStyleRegular);

	
	const wchar_t* chips[4] = { L"全部", L"删除", L"新增", L"修改" };
	const COLORREF dotClr[4] = { C_TEXT, C_DEL, C_ADD, C_MOD };
	const int chipY = kToolbarH + kPanelHeadH + 6;
	int cx = left + 14;
	for (int i = 0; i < 4; ++i) {
		int tw = 0, th = 0;
		CSkinMgr::MeasureText(g, chips[i], csFont, fsBody, FontStyleRegular, tw, th);
		const int w = tw + (i ? 26 : 16);
		CRect chip(cx, chipY, cx + w, chipY + 24);
		m_rcChip[i] = chip;
		const BOOL on = (m_nFilter == i);
		FillRound(g, chip, 6.f,
			Col(on ? C_ACCENT_WEAK : C_HOVER),
			Col(on ? C_ACCENT_MID : C_BORDER));
		CRect rcText = chip;
		rcText.left += (i ? 16 : 8);
		CSkinMgr::DrawText(g, chips[i],
			RectF((float)rcText.left, (float)rcText.top, (float)rcText.Width(), (float)rcText.Height()),
			FALSE, TRUE, TRUE, Col(on ? C_ACCENT : C_TEXT),
			csFont, fsBody, FontStyleRegular);
		if (i > 0) {
			CRect dot(chip.left + 8, chip.top + 9, chip.left + 14, chip.top + 15);
			dc.FillSolidRect(dot, dotClr[i]);
		}
		cx += w + 6;
	}
}

void CAmdEdt_CompareView::OnPaint()
{
	
	CPaintDC dcPaint(this);
	CRect rc;
	GetClientRect(&rc);
	if (rc.Width() <= 0 || rc.Height() <= 0) return;

	CDC mem;
	mem.CreateCompatibleDC(&dcPaint);
	CBitmap bmp;
	bmp.CreateCompatibleBitmap(&dcPaint, rc.Width(), rc.Height());
	CBitmap* pOld = mem.SelectObject(&bmp);

	mem.FillSolidRect(rc, C_CANVAS_BG);
	DrawToolbar(mem);
	DrawPanelChrome(mem);

	dcPaint.BitBlt(0, 0, rc.Width(), rc.Height(), &mem, 0, 0, SRCCOPY);
	mem.SelectObject(pOld);
	
}

BOOL CAmdEdt_CompareView::OnEraseBkgnd(CDC*)
{
	return TRUE;
}

void CAmdEdt_CompareView::HitTest(int x, int y, int* action, int* arg) const
{
	*action = 0;
	*arg = 0;
	CPoint pt(x, y);
	for (int i = 0; i < 3; ++i) {
		if (m_rcSeg[i].PtInRect(pt)) { *action = 1; *arg = i; return; }
	}
	if (m_rcPrev.PtInRect(pt)) { *action = 2; *arg = -1; return; }
	if (m_rcNext.PtInRect(pt)) { *action = 2; *arg = 1; return; }
	if (m_rcExport.PtInRect(pt)) { *action = 3; return; }
	if (m_rcClose.PtInRect(pt)) { *action = 4; return; }
	for (int i = 0; i < 4; ++i) {
		if (m_rcChip[i].PtInRect(pt)) { *action = 5; *arg = i; return; }
	}
}

void CAmdEdt_CompareView::OnLButtonUp(UINT nFlags, CPoint point)
{
	int action = 0, arg = 0;
	HitTest(point.x, point.y, &action, &arg);
	switch (action) {
	case 1:
		m_nView = arg;
		if (m_pCanvas) m_pCanvas->SetViewMode(arg);
		Invalidate();
		break;
	case 2:
		StepRegion(arg);
		break;
	case 3:
		ExportReport();
		break;
	case 4:
		
		
		
		if (m_pBack && m_pBack->GetSafeHwnd()) m_pBack->PostMessage(WM_COMPARE_CLOSE);
		return;
	case 5:
		ApplyFilter(arg);
		break;
	default:
		break;
	}
	CView::OnLButtonUp(nFlags, point);
}

BOOL CAmdEdt_CompareView::OnMouseWheel(UINT , short zDelta, CPoint pt)
{
	
	CPoint client = pt;
	ScreenToClient(&client);
	if (m_pList && m_pList->GetSafeHwnd()) {
		CRect rcList;
		m_pList->GetWindowRect(rcList);
		ScreenToClient(rcList);
		if (rcList.PtInRect(client)) {
			m_pList->ScrollBy(zDelta / 120 * 60);
			return TRUE;
		}
	}
	if (m_pCanvas) m_pCanvas->ScrollBy(zDelta / 120 * 80);
	return TRUE;
}

void CAmdEdt_CompareView::OnMouseMove(UINT nFlags, CPoint point)
{
	int action = 0, arg = 0;
	HitTest(point.x, point.y, &action, &arg);
	const int hover = (action == 0) ? -1 : (action * 10 + arg);
	if (hover != m_nHover) {
		m_nHover = hover;
	}
	CView::OnMouseMove(nFlags, point);
}

void CAmdEdt_CompareView::ExportReport()
{
	if (m_bHasAi) {
		ExportTextReport();
		return;
	}
	const int r = AfxMessageBox(VStr(IDS_CMP_EXPORT_CHOICE),
		MB_YESNOCANCEL | MB_ICONQUESTION);
	if (r == IDCANCEL) return;
	if (r == IDYES) ExportMergedPdf();
	else ExportTextReport();
}

void CAmdEdt_CompareView::ExportMergedPdf()
{
	
	if (!AmdConfirmTrialSave()) return;

	CString csDest;
#ifdef _DEBUG
	csDest.GetEnvironmentVariable(L"ARKOPDF_COMPARE_EXPORT_PDF");   
#endif
	if (csDest.IsEmpty()) {
		CString csFilter = L"PDF (*.pdf)|*.pdf||";
		CFileDialog dlg(FALSE, L"pdf", L"compare-merged.pdf",
			OFN_OVERWRITEPROMPT | OFN_HIDEREADONLY, csFilter, this);
		if (dlg.DoModal() != IDOK) return;
		csDest = dlg.GetPathName();
	}

	IPDF_Document* oldDoc = PDSDK_NewDocument();
	IPDF_Document* newDoc = PDSDK_NewDocument();
	IPDF_Document* dest = NULL;

	const UINT uFail = IDS_CMP_EXPORT_FAIL;
	auto fail = [&]() {
		if (oldDoc) PDSDK_ReleaseDocument(oldDoc);
		if (newDoc) PDSDK_ReleaseDocument(newDoc);
		if (dest) PDSDK_ReleaseDocument(dest);
		AfxMessageBox(VStr(uFail), MB_OK | MB_ICONWARNING);
	};

	if (!oldDoc || !newDoc
		|| oldDoc->Open(m_csOldPath) != PDF_OPEN_ERROR_SUCCESS
		|| newDoc->Open(m_csNewPath) != PDF_OPEN_ERROR_SUCCESS) {
		fail();
		return;
	}

	const int nOld = oldDoc->GetPageCount();
	const int nNew = newDoc->GetPageCount();
	const int nMax = (std::max)(nOld, nNew);
	if (nMax <= 0) { fail(); return; }

	auto pageSize = [](IPDF_Document* d, int i, float* w, float* h) -> BOOL {
		if (!d || i < 0 || i >= d->GetPageCount()) return FALSE;
		IPDF_Page* p = d->GetPage(i);
		if (!p) return FALSE;
		*w = p->GetWidth();
		*h = p->GetHeight();
		p->Release();
		return (*w > 0.f && *h > 0.f) ? TRUE : FALSE;
	};

	
	float defW = 595.f, defH = 842.f;
	if (!pageSize(oldDoc, 0, &defW, &defH)) pageSize(newDoc, 0, &defW, &defH);
	if (defW <= 0.f || defH <= 0.f) { defW = 595.f; defH = 842.f; }

	dest = PDSDK_NewDocument();
	if (!dest || !dest->NewBlankDoc(defW, defH, 0)) { fail(); return; }   

	
	IPDF_PageOrganizer* ppo = dest->GetPageOrganizer();
	if (!ppo) { fail(); return; }
	int at = 0;
	for (int i = 0; i < nMax; ++i) {
		if (i < nOld) {
			int src = i;
			ppo->InsertPagesFrom(at, oldDoc, &src, 1);
		}
		else {
			float w = defW, h = defH;
			pageSize(newDoc, i, &w, &h);
			ppo->InsertBlankAt(at, w, h);
		}
		++at;

		if (i < nNew) {
			int src = i;
			ppo->InsertPagesFrom(at, newDoc, &src, 1);
		}
		else {
			float w = defW, h = defH;
			pageSize(oldDoc, i, &w, &h);
			ppo->InsertBlankAt(at, w, h);
		}
		++at;
	}
	ppo->Release();

	
	
	auto addMark = [](IPDF_AnnotList* list, const compare::DiffRegion& r,
		unsigned int rgb, float opacity) {
		IPDF_Annot* a = list->AddAnnot(ANNOT_TYPE_SQUARE);
		if (!a) return;
		PDSDK_FloatRect rc;
		rc.left = r.left;
		rc.bottom = r.bottom;
		rc.right = r.right;
		rc.top = r.top;
		a->SetRect(&rc);
		a->SetColor(rgb);
		a->SetFillColor(rgb);
		a->SetOpacity(opacity);
		a->GenerateAppearance();
	};

	auto findDiff = [&](int pageIndex) -> const compare::PageDiff* {
		for (const compare::PageDiff& pd : m_pages) {
			if (pd.pageIndex == pageIndex) return &pd;
		}
		return NULL;
	};

	
	auto markPage = [&](int destIndex, int pageIndex, BOOL bOldSide) {
		const compare::PageDiff* pd = findDiff(pageIndex);
		if (!pd) return;
		IPDF_Page* page = dest->GetPage(destIndex);
		if (!page) return;
		if (!page->IsParsed()) page->ParseContent();
		IPDF_AnnotList* list = page->LoadAnnotList();
		if (list) {
			for (const compare::DiffRegion& r : pd->regions) {
				if (m_nFilter == 1 && r.type != compare::DIFF_DELETED) continue;
				if (m_nFilter == 2 && r.type != compare::DIFF_ADDED) continue;
				if (m_nFilter == 3 && r.type != compare::DIFF_MODIFIED) continue;
				if (bOldSide) {
					if (r.type == compare::DIFF_ADDED) continue;
					addMark(list, r, r.type == compare::DIFF_DELETED
						? RGB(0xE5, 0x39, 0x35) : RGB(0xFB, 0x8C, 0x00), 0.30f);
				}
				else {
					if (r.type == compare::DIFF_DELETED) continue;
					addMark(list, r, r.type == compare::DIFF_ADDED
						? RGB(0x43, 0xA0, 0x47) : RGB(0xFB, 0x8C, 0x00), 0.30f);
				}
			}
			list->Release();
		}
		page->Release();
	};

	for (int i = 0; i < nMax; ++i) {
		if (i < nOld) markPage(2 * i, i, TRUE);
		if (i < nNew) markPage(2 * i + 1, i, FALSE);
	}

	IPDF_Creator* pCreator = PDSDK_NewCreator();
	int rc = 0;
	if (pCreator) {
		pCreator->Init(dest, PDF_CREATE_PROGRESSIVE | PDF_CREATE_OBJECTSTREAM);
		rc = pCreator->Create(csDest, NULL, NULL);   
		pCreator->Release();
	}
	PDSDK_ReleaseDocument(dest);
	PDSDK_ReleaseDocument(oldDoc);
	PDSDK_ReleaseDocument(newDoc);
	if (rc != 0) AfxMessageBox(VStr(IDS_CMP_EXPORT_PDF_DONE), MB_OK | MB_ICONINFORMATION);
	else AfxMessageBox(VStr(IDS_CMP_EXPORT_FAIL), MB_OK | MB_ICONWARNING);
}

void CAmdEdt_CompareView::ExportTextReport()
{
	CString csFilter = L"Text (*.txt)|*.txt||";
	CFileDialog dlg(FALSE, L"txt", L"compare-report.txt",
		OFN_OVERWRITEPROMPT | OFN_HIDEREADONLY, csFilter, this);
	if (dlg.DoModal() != IDOK) return;

	CString cs;
	cs += VStr(IDS_CMP_TITLE) + L"\r\n";
	cs += L"OLD: " + m_csOldPath + L"\r\n";
	cs += L"NEW: " + m_csNewPath + L"\r\n\r\n";

	if (m_bHasAi) {
		if (!m_ai.summary.IsEmpty()) cs += m_ai.summary + L"\r\n\r\n";
		for (size_t i = 0; i < m_ai.changes.size(); ++i) {
			const compare::AiChange& c = m_ai.changes[i];
			cs += L"[" + (c.category.IsEmpty() ? CString(L"-") : c.category) + L"] ";
			cs += c.summary + L"\r\n";
			if (!c.oldText.IsEmpty()) cs += L"  - " + c.oldText + L"\r\n";
			if (!c.newText.IsEmpty()) cs += L"  + " + c.newText + L"\r\n";
		}
		if (!m_ai.risks.empty()) {
			cs += L"\r\n" + VStr(IDS_CMP_AI_RISKS) + L"\r\n";
			for (size_t i = 0; i < m_ai.risks.size(); ++i) cs += L"  ! " + m_ai.risks[i] + L"\r\n";
		}
	}
	else {
		for (const compare::PageDiff& pd : m_pages) {
			CString hdr;
			hdr.Format(VStr(IDS_CMP_PAGE_FMT), pd.pageIndex + 1);
			cs += hdr + L"\r\n";
			for (const compare::DiffRegion& r : pd.regions) {
				if (m_nFilter == 1 && r.type != compare::DIFF_DELETED) continue;
				if (m_nFilter == 2 && r.type != compare::DIFF_ADDED) continue;
				if (m_nFilter == 3 && r.type != compare::DIFF_MODIFIED) continue;
				CString tf = r.type == compare::DIFF_DELETED ? VStr(IDS_CMP_DELETED)
					: (r.type == compare::DIFF_ADDED ? VStr(IDS_CMP_ADDED) : VStr(IDS_CMP_MODIFIED));
				cs += L"  [" + tf + L"] " + CString(r.text.c_str()) + L"\r\n";
			}
			cs += L"\r\n";
		}
	}

	CFile f;
	if (!f.Open(dlg.GetPathName(), CFile::modeCreate | CFile::modeWrite)) return;
	const unsigned char bom[3] = { 0xEF, 0xBB, 0xBF };
	f.Write(bom, 3);
	int n = WideCharToMultiByte(CP_UTF8, 0, cs, -1, NULL, 0, NULL, NULL);
	if (n > 1) {
		std::string utf8((size_t)n - 1, '\0');
		WideCharToMultiByte(CP_UTF8, 0, cs, -1, &utf8[0], n, NULL, NULL);
		f.Write(utf8.data(), (UINT)utf8.size());
	}
	f.Close();
	AfxMessageBox(VStr(IDS_CMP_EXPORT_DONE), MB_OK | MB_ICONINFORMATION);
}
