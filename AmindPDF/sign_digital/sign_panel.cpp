#include "pch.h"
#include "sign_panel.h"
#include "sign_view.h"
#include "sign_dialogs.h"
#include "sign_icons.h"
#include "sign_crypto.h"

#include "../AmindPDF.h"
#include "../Amd_Language.h"
#include "../dlgs_prompt.h"
#include "../SkinMgr/SkinMgr.h"
#include "../pdfview.h"
#include "../dlg_widgets.h"
#include "../redact/redact_draw.h"
#include "../redact/redact_theme.h"
#include "../PDSDK/include/ipdf_document.h"
#include "../internalSDK/iAmdEdt_Document.h"

#include <algorithm>

using namespace Gdiplus;

IMPLEMENT_DYNAMIC(CSignaturePanelDlg, CWnd)

namespace {
const int kHeaderH = 46;
const int kPad = 12;
const int kSummaryH = 64;
const int kSectionH = 24;
const int kCardH = 100;
const int kGap = 8;
const int kFooterH = 44;

Color Green() { return Color(255, 60, 154, 99); }
Color GreenWeak() { return Color(28, 60, 154, 99); }
Color Amber() { return Color(255, 183, 121, 31); }
Color AmberWeak() { return Color(30, 183, 121, 31); }

static CString SigStr(UINT id)
{
	return CAmdEdt_LanguageMgr::LoadString("AmindPDF", id);
}

CString StatusShort(DigSigStatus st)
{
	switch (st) {
	case DSIG_VALID: return SigStr(IDS_SIG_SHORT_VALID);
	case DSIG_INVALID: return SigStr(IDS_SIG_SHORT_INVALID);
	case DSIG_EXPIRED: return SigStr(IDS_SIG_SHORT_EXPIRED);
	default: return SigStr(IDS_SIG_SHORT_UNKNOWN);
	}
}

void DrawStatusGlyph(Graphics& g, const RectF& r, DigSigStatus st)
{
	sigicons::DrawStatusIcon(g, r, st);
}

void DrawCardButton(Graphics& g, redactui::Theme& th, const CRect& rc,
                     const CString& text, bool hover)
{
	RectF r((REAL)rc.left, (REAL)rc.top, (REAL)rc.Width(), (REAL)rc.Height());
	redactui::FillRoundRect(g, r, 5, hover ? th.RowHover() : th.Card());
	redactui::StrokeRoundRect(g, r, 5, th.CardBorder());
	redactui::DrawLabel(g, text, r, th.TextMuted(), 9.5f, th.FontFamily(),
		redactui::RTA_CENTER);
}
} 

BEGIN_MESSAGE_MAP(CSignaturePanelDlg, CWnd)
	ON_WM_PAINT()
	ON_WM_ERASEBKGND()
	ON_WM_SIZE()
	ON_WM_MOUSEMOVE()
	ON_MESSAGE(WM_MOUSELEAVE, OnMouseLeave)
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEWHEEL()
END_MESSAGE_MAP()

CSignaturePanelDlg::CSignaturePanelDlg(CWnd* pParent)
	: m_nScroll(0)
	, m_nPressKind(HIT_NONE)
	, m_nPressIndex(-1)
	, m_nHoverKind(HIT_NONE)
	, m_nHoverIndex(-1)
	, m_nContentH(0)
{
}

CSignaturePanelDlg::~CSignaturePanelDlg()
{
}

BOOL CSignaturePanelDlg::CreatePanel(CWnd* pParent)
{
	LPCTSTR cls = AfxRegisterWndClass(CS_HREDRAW | CS_VREDRAW, ::LoadCursor(NULL, IDC_ARROW),
		(HBRUSH)::GetStockObject(NULL_BRUSH), NULL);
	return CWnd::Create(cls, L"", WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN,
		CRect(0, 0, 0, 0), pParent, 0x5A61);
}

CAmdEdt_SignatureView* CSignaturePanelDlg::Owner()
{
	CWnd* p = GetParent();
	return (p && p->IsKindOf(RUNTIME_CLASS(CAmdEdt_SignatureView))) ? (CAmdEdt_SignatureView*)p : NULL;
}

void CSignaturePanelDlg::Refresh(BOOL)
{
	m_sigs.clear();
	iAmdEdt_Document* pAmdDoc = theApp.GetCurDoc();
	IPDF_Document* pDoc = pAmdDoc ? pAmdDoc->GetPDDoc() : NULL;
	if (pDoc) CollectDocumentSignatures(pDoc, m_sigs);
	m_nScroll = 0;
	if (GetSafeHwnd()) {
		CRect rc;
		GetClientRect(&rc);
		Invalidate(FALSE);
	}
}

void CSignaturePanelDlg::Layout(const CRect& rc)
{
	m_rcClose.SetRect(rc.right - 36, 10, rc.right - 10, 36);
	m_rcSummary.SetRect(kPad, kHeaderH + 8, rc.right - kPad, kHeaderH + 8 + kSummaryH);
	m_rcSection.SetRect(kPad, m_rcSummary.bottom + 6, rc.right - kPad, m_rcSummary.bottom + 6 + kSectionH);
	m_rcFooter.SetRect(0, rc.bottom - kFooterH, rc.right, rc.bottom);
	m_rcValidate.SetRect(kPad, m_rcFooter.top + 8, kPad + 86, m_rcFooter.top + 34);
	m_rcIds.SetRect(kPad + 94, m_rcFooter.top + 8, kPad + 190, m_rcFooter.top + 34);

	m_cardRects.clear(); m_verifyRects.clear(); m_propsRects.clear(); m_locateRects.clear();
	int y = m_rcSection.bottom + 2 - m_nScroll;
	for (size_t i = 0; i < m_sigs.size(); i++) {
		CRect card(kPad, y, rc.right - kPad, y + kCardH);
		m_cardRects.push_back(card);
		int by = card.bottom - 26;
		m_verifyRects.push_back(CRect(card.left + 32, by, card.left + 74, by + 20));
		m_propsRects.push_back(CRect(card.left + 80, by, card.left + 122, by + 20));
		m_locateRects.push_back(CRect(card.left + 128, by, card.left + 170, by + 20));
		y += kCardH + kGap;
	}
	m_nContentH = y + m_nScroll - (m_rcSection.bottom + 2);
	int viewH = m_rcFooter.top - (m_rcSection.bottom + 2);
	if (m_nContentH < viewH) m_nContentH = 0;
}

void CSignaturePanelDlg::Draw(Graphics& g, CDC*, const CRect& rc)
{
	redactui::Theme& th = redactui::Theme::Get();
	th.Refresh();
	SolidBrush bg(th.PanelBg());
	g.FillRectangle(&bg, 0, 0, rc.Width(), rc.Height());

	
	RectF iconR(14, 11, 25, 25);
	redactui::FillRoundRect(g, iconR, 7, th.AccentWeak());
	{
		Pen pen(th.Accent(), 1.5f);
		RectF sr(20, 17, 13, 13);
		g.DrawRectangle(&pen, sr);
		g.DrawLine(&pen, sr.X + 4, sr.Y + 8, sr.X + 9, sr.Y + 3);
	}
	redactui::DrawLabel(g, SigStr(IDS_SIG_TITLE), RectF(46, 10, 160, 16), th.TextStrong(), 13,
		th.FontFamily(), redactui::RTA_LEFT, true);
	redactui::DrawLabel(g, L"SIGNATURES", RectF(132, 13, 80, 12), th.TextFaint(), 8,
		th.FontFamily(), redactui::RTA_LEFT);
	g_DrawDlgCloseButton(g, m_rcClose, m_nHoverKind == HIT_CLOSE);

	
	{
		RectF r((REAL)m_rcSummary.left, (REAL)m_rcSummary.top, (REAL)m_rcSummary.Width(), (REAL)m_rcSummary.Height());
		redactui::FillRoundRect(g, r, 10, th.Card());
		redactui::StrokeRoundRect(g, r, 10, th.CardBorder());
		CString cs;
		cs.Format(L"%d", (int)m_sigs.size());
		REAL x = m_rcSummary.left + 12, y = m_rcSummary.top + 11;
		redactui::DrawLabel(g, cs, RectF(x, y, 30, 20), th.TextStrong(), 18, th.FontFamily(), redactui::RTA_LEFT, true);
		SizeF sz = redactui::MeasureLabel(g, cs, 18, th.FontFamily(), true);
		redactui::DrawLabel(g, SigStr(IDS_SIG_PANEL_SIGS_SUFFIX), RectF(x + sz.Width + 4, y + 5, 70, 14), th.TextMuted(), 10.5f, th.FontFamily());

		int valid = 0, invalid = 0, expired = 0, unknown = 0;
		for (size_t i = 0; i < m_sigs.size(); i++) {
			if (m_sigs[i].status == DSIG_VALID) valid++;
			else if (m_sigs[i].status == DSIG_INVALID) invalid++;
			else if (m_sigs[i].status == DSIG_EXPIRED) expired++;
			else unknown++;
		}
		REAL cx = m_rcSummary.left + 12, cy = m_rcSummary.top + 38;
		auto chip = [&](const CString& text, Color bg, Color fg) {
			if (text.IsEmpty()) return;
			SizeF s = redactui::MeasureLabel(g, text, 9.5f, th.FontFamily());
			RectF cr(cx, cy, s.Width + 16, 18);
			redactui::FillRoundRect(g, cr, 9, bg);
			redactui::DrawLabel(g, text, cr, fg, 9.5f, th.FontFamily(), redactui::RTA_CENTER);
			cx += cr.Width + 5;
		};
		cs.Format(SigStr(IDS_SIG_CHIP_VALID), valid); if (valid) chip(cs, GreenWeak(), Green());
		cs.Format(SigStr(IDS_SIG_CHIP_INVALID), invalid); if (invalid) chip(cs, Color(28, 242, 105, 105), Color(255, 242, 105, 105));
		cs.Format(SigStr(IDS_SIG_CHIP_EXPIRED), expired); if (expired) chip(cs, AmberWeak(), Amber());
		cs.Format(SigStr(IDS_SIG_CHIP_UNKNOWN), unknown); if (unknown) chip(cs, th.ChipBg(), th.TextMuted());
	}

	redactui::DrawLabel(g, SigStr(IDS_SIG_PANEL_SIGNATURES), RectF((REAL)m_rcSection.left + 2, (REAL)m_rcSection.top + 6, 100, 14),
		th.TextMuted(), 10, th.FontFamily(), redactui::RTA_LEFT, true);
	{
		CString cs;
		cs.Format(L"%d", (int)m_sigs.size());
		redactui::DrawLabel(g, cs, RectF((REAL)m_rcSection.right - 30, (REAL)m_rcSection.top + 5, 24, 16),
			th.TextMuted(), 9.5f, th.FontFamily(), redactui::RTA_RIGHT);
	}

	if (m_sigs.empty()) {
		DrawEmpty(g, CRect(m_rcSection.left, m_rcSection.bottom, m_rcSection.right, m_rcFooter.top));
	}
	else {
		CRect clip(m_rcSection.left, m_rcSection.bottom, m_rcSection.right, m_rcFooter.top);
		g.SetClip(Gdiplus::Rect(clip.left, clip.top, clip.Width(), clip.Height()));
		for (size_t i = 0; i < m_sigs.size(); i++) {
			if (m_cardRects[i].bottom < clip.top || m_cardRects[i].top > clip.bottom) continue;
			DrawCard(g, (int)i, m_cardRects[i]);
		}
		g.ResetClip();
	}

	DrawFooter(g, m_rcFooter);
}

void CSignaturePanelDlg::DrawCard(Graphics& g, int index, const CRect& rc)
{
	redactui::Theme& th = redactui::Theme::Get();
	const DigitalSignatureItem& item = m_sigs[index];
	RectF r((REAL)rc.left, (REAL)rc.top, (REAL)rc.Width(), (REAL)rc.Height());
	bool hover = m_nHoverKind >= HIT_VERIFY && m_nHoverKind <= HIT_LOCATE && m_nHoverIndex == index;
	redactui::FillRoundRect(g, r, 9, th.Card());
	redactui::StrokeRoundRect(g, r, 9, hover ? th.AccentMid() : th.CardBorder());

	RectF glyph(rc.left + 10, rc.top + 10, 25, 25);
	DrawStatusGlyph(g, glyph, item.status);

	CString signer = item.signer.empty() ? SigStr(IDS_SIG_UNKNOWN_SIGNER) : CString(item.signer.c_str());
	redactui::DrawLabel(g, signer, RectF(rc.left + 43, rc.top + 9, rc.Width() - 100, 17),
		th.TextStrong(), 11.5f, th.FontFamily(), redactui::RTA_LEFT, true, true);

	
	CString st = StatusShort(item.status);
	Color chipBg, chipFg;
	if (item.status == DSIG_VALID) { chipBg = GreenWeak(); chipFg = Green(); }
	else if (item.status == DSIG_INVALID) { chipBg = Color(28, 242, 105, 105); chipFg = Color(255, 242, 105, 105); }
	else if (item.status == DSIG_EXPIRED) { chipBg = AmberWeak(); chipFg = Amber(); }
	else { chipBg = th.ChipBg(); chipFg = th.TextMuted(); }
	SizeF ssz = redactui::MeasureLabel(g, st, 9, th.FontFamily(), true);
	RectF chip(rc.right - 10 - ssz.Width - 12, rc.top + 9, ssz.Width + 12, 18);
	redactui::FillRoundRect(g, chip, 9, chipBg);
	redactui::DrawLabel(g, st, chip, chipFg, 9, th.FontFamily(), redactui::RTA_CENTER, true);

	CString cs;
	cs.Format(L"%s · %s", item.time.c_str(), item.field.c_str());
	redactui::DrawLabel(g, cs, RectF(rc.left + 43, rc.top + 28, rc.Width() - 54, 14),
		th.TextMuted(), 9.2f, th.FontFamily(), redactui::RTA_LEFT, false, true);
	cs.Format(SigStr(IDS_SIG_PANEL_REASON), item.reason.c_str());
	redactui::DrawLabel(g, cs, RectF(rc.left + 43, rc.top + 43, rc.Width() - 54, 14),
		th.TextMuted(), 9.2f, th.FontFamily(), redactui::RTA_LEFT, false, true);
	cs.Format(SigStr(IDS_SIG_PANEL_PAGE), item.page + 1);
	redactui::DrawLabel(g, cs, RectF(rc.left + 43, rc.top + 58, rc.Width() - 54, 14),
		th.TextFaint(), 9.2f, th.FontFamily(), redactui::RTA_LEFT, false, true);

	bool hv = m_nHoverKind == HIT_VERIFY && m_nHoverIndex == index;
	bool hp = m_nHoverKind == HIT_PROPS && m_nHoverIndex == index;
	bool hl = m_nHoverKind == HIT_LOCATE && m_nHoverIndex == index;
	DrawCardButton(g, th, m_verifyRects[index], SigStr(IDS_SIG_BTN_VERIFY), hv);
	DrawCardButton(g, th, m_propsRects[index], SigStr(IDS_SIG_BTN_PROPS), hp);
	DrawCardButton(g, th, m_locateRects[index], SigStr(IDS_SIG_BTN_LOCATE), hl);
}

void CSignaturePanelDlg::DrawEmpty(Graphics& g, const CRect& rc)
{
	redactui::Theme& th = redactui::Theme::Get();
	RectF icon(rc.CenterPoint().x - 18, rc.top + 30, 36, 36);
	redactui::FillRoundRect(g, icon, 10, th.ChipBg());
	Pen pen(th.IconMuted(), 1.5f);
	g.DrawRectangle(&pen, RectF(icon.X + 11, icon.Y + 9, 14, 16));
	g.DrawLine(&pen, icon.X + 14, icon.Y + 19, icon.X + 22, icon.Y + 11);
	redactui::DrawLabel(g, SigStr(IDS_SIG_PANEL_EMPTY_TITLE), RectF(rc.left, rc.top + 76, rc.Width(), 16),
		th.Text(), 11.5f, th.FontFamily(), redactui::RTA_CENTER, true);
	redactui::DrawLabel(g, SigStr(IDS_SIG_PANEL_EMPTY_HINT), RectF(rc.left, rc.top + 96, rc.Width(), 14),
		th.TextFaint(), 9.5f, th.FontFamily(), redactui::RTA_CENTER);
}

void CSignaturePanelDlg::DrawFooter(Graphics& g, const CRect& rc)
{
	redactui::Theme& th = redactui::Theme::Get();
	SolidBrush bg(th.PanelBg());
	g.FillRectangle(&bg, 0, rc.top, rc.Width(), rc.Height());
	Pen sep(th.Sep(), 1.0f);
	g.DrawLine(&sep, 0, rc.top, rc.Width(), rc.top);

	bool hv = m_nHoverKind == HIT_VALIDATE;
	bool hi = m_nHoverKind == HIT_IDS;
	DrawCardButton(g, th, m_rcValidate, SigStr(IDS_SIG_BTN_VALIDATE_ALL), hv);
	DrawCardButton(g, th, m_rcIds, SigStr(IDS_SIG_IDS_TITLE), hi);
}

void CSignaturePanelDlg::OnPaint()
{
	CPaintDC dc(this);
	CRect rc;
	GetClientRect(&rc);
	if (rc.IsRectEmpty()) return;
	CDC mem;
	mem.CreateCompatibleDC(&dc);
	CBitmap bmp;
	bmp.CreateCompatibleBitmap(&dc, rc.Width(), rc.Height());
	CBitmap* old = mem.SelectObject(&bmp);
	Layout(rc);
	{
		redactui::Theme& th = redactui::Theme::Get();
		th.Refresh();
		Gdiplus::Color bg = th.PanelBg();

		Graphics g(mem.GetSafeHdc());
		g.SetSmoothingMode(SmoothingModeAntiAlias);
		g.SetTextRenderingHint(TextRenderingHintAntiAliasGridFit);
		
		g.SetPixelOffsetMode(PixelOffsetModeHalf);
		CSkinMgr::FilleRect(g, rc, bg, FALSE);
		Draw(g, &mem, rc);
	}
	dc.BitBlt(0, 0, rc.Width(), rc.Height(), &mem, 0, 0, SRCCOPY);
	mem.SelectObject(old);
	bmp.DeleteObject();
	mem.DeleteDC();
}

BOOL CSignaturePanelDlg::OnEraseBkgnd(CDC*)
{
	return TRUE;
}

void CSignaturePanelDlg::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);
	Invalidate(FALSE);
}

int CSignaturePanelDlg::HitTest(const CPoint& pt, int* pIndex)
{
	if (pIndex) *pIndex = -1;
	if (m_rcClose.PtInRect(pt)) return HIT_CLOSE;
	if (m_rcValidate.PtInRect(pt)) return HIT_VALIDATE;
	if (m_rcIds.PtInRect(pt)) return HIT_IDS;
	for (size_t i = 0; i < m_cardRects.size(); i++) {
		if (!m_cardRects[i].PtInRect(pt)) continue;
		if (pIndex) *pIndex = (int)i;
		if (m_verifyRects[i].PtInRect(pt)) return HIT_VERIFY;
		if (m_propsRects[i].PtInRect(pt)) return HIT_PROPS;
		if (m_locateRects[i].PtInRect(pt)) return HIT_LOCATE;
		return HIT_NONE;
	}
	return HIT_NONE;
}

void CSignaturePanelDlg::OnMouseMove(UINT, CPoint point)
{
	TRACKMOUSEEVENT tme = { sizeof(tme), TME_LEAVE, GetSafeHwnd(), 0 };
	TrackMouseEvent(&tme);
	int idx = -1;
	int kind = HitTest(point, &idx);
	if (kind != m_nHoverKind || idx != m_nHoverIndex) {
		m_nHoverKind = kind;
		m_nHoverIndex = idx;
		Invalidate(FALSE);
	}
}

LRESULT CSignaturePanelDlg::OnMouseLeave(WPARAM, LPARAM)
{
	m_nHoverKind = HIT_NONE;
	m_nHoverIndex = -1;
	Invalidate(FALSE);
	return 0;
}

void CSignaturePanelDlg::OnLButtonDown(UINT, CPoint point)
{
	m_nPressKind = HitTest(point, &m_nPressIndex);
}

void CSignaturePanelDlg::OnLButtonUp(UINT, CPoint point)
{
	int idx = -1;
	int kind = HitTest(point, &idx);
	if (kind == m_nPressKind && idx == m_nPressIndex) {
		Activate(kind, idx);
	}
	m_nPressKind = HIT_NONE;
	m_nPressIndex = -1;
}

void CSignaturePanelDlg::Activate(int kind, int index)
{
	if (kind == HIT_CLOSE) {
		if (Owner()) Owner()->HidePanel();
		return;
	}
	if (kind == HIT_VALIDATE) {
		Refresh(TRUE);
		int valid = 0;
		for (size_t i = 0; i < m_sigs.size(); i++) if (m_sigs[i].status == DSIG_VALID) valid++;
		CString cs;
		cs.Format(SigStr(IDS_SIG_VALIDATE_DONE), (int)m_sigs.size(), valid);
		CString title;
		CAmdEdt_PromptDlg dlg(title, cs, this);
		dlg.DoModal();
		return;
	}
	if (kind == HIT_IDS) {
		CDigitalCertStore store;
		store.LoadMyStore(FALSE);
		CSignatureIdsDlg dlg(&store, this);
		dlg.DoModal();
		return;
	}
	if (index < 0 || index >= (int)m_sigs.size()) return;

	if (kind == HIT_LOCATE) {
		if (Owner() && Owner()->GetPDFView()) {
			Owner()->GetPDFView()->GotoPage(m_sigs[index].page);
		}
		return;
	}
	CDigitalCertStore store;
	store.LoadMyStore(FALSE);
	if (kind == HIT_VERIFY) {
		CSignatureStatusDlg dlg(m_sigs[index], &store, this);
		dlg.DoModal();
	}
	else if (kind == HIT_PROPS) {
		CSignaturePropsDlg dlg(m_sigs[index], &store, this);
		dlg.DoModal();
	}
}

BOOL CSignaturePanelDlg::OnMouseWheel(UINT, short zDelta, CPoint)
{
	CRect rc;
	GetClientRect(&rc);
	int viewH = m_rcFooter.top - (m_rcSection.bottom + 2);
	int maxScroll = m_nContentH - viewH;
	if (maxScroll < 0) maxScroll = 0;
	m_nScroll -= zDelta / 120 * 44;
	if (m_nScroll < 0) m_nScroll = 0;
	if (m_nScroll > maxScroll) m_nScroll = maxScroll;
	Invalidate(FALSE);
	return TRUE;
}
