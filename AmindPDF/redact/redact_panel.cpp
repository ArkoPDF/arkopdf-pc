#include "pch.h"
#include "redact_panel.h"
#include "redact_view.h"
#include "redact_dialogs.h"
#include "redact_draw.h"
#include "redact_theme.h"

#include "../AmindPDF.h"
#include "../Amd_Language.h"
#include "../Utilities.h"
#include "../dlg_widgets.h"
#include "../internalSDK/iAmdEdt_Document.h"
#include "../internalSDK/iAmdEdt_Names.h"
#include "../pdfview.h"
#include "../SkinMgr/SkinMgr.h"

using namespace Gdiplus;
using namespace redactui;

IMPLEMENT_DYNAMIC(CRedactPanelDlg, CWnd)

namespace {

const int kHeaderH = 46;
const int kPad = 14;
const int kNoteH = 54;
const int kFooterH = 55;
const int kRowH = 36;
const int kSectionHeadH = 26;
const int kStatusCardH = 62;

const COLORREF kFillColors[5] = { RGB(17, 19, 24), RGB(255, 255, 255),
	RGB(242, 105, 105), RGB(138, 144, 153), (COLORREF)-1 };
CString _Str(UINT id)
{
	return CAmdEdt_LanguageMgr::LoadString("AmindPDF", id);
}

CString _ChipText(int i)
{
	static const UINT ids[4] = { IDS_REDACT_CHIP_DELETED, IDS_REDACT_CHIP_CONFIDENTIAL,
		IDS_REDACT_CHIP_REDACTED, IDS_REDACT_CHIP_EXEMPT };
	if (i < 0 || i >= 4) return CString();
	return _Str(ids[i]);
}

void _ApplyProgress(int percent, void* user)
{
	CRedactProgressDlg* pDlg = (CRedactProgressDlg*)user;
	if (pDlg && pDlg->GetSafeHwnd()) {
		pDlg->SetPercent(percent);
	}
}

} 



class CRedactColorDialog : public CColorDialog
{
public:
	CRedactColorDialog(COLORREF clr, CWnd* pParent, const CRect& rcAnchor)
		: CColorDialog(clr, CC_FULLOPEN | CC_ANYCOLOR, pParent)
		, m_rcAnchor(rcAnchor)
	{
	}

protected:
	virtual BOOL OnInitDialog()
	{
		BOOL bRet = CColorDialog::OnInitDialog();
		CRect rcWin;
		GetWindowRect(&rcWin);
		const int w = rcWin.Width();
		const int h = rcWin.Height();

		int x = m_rcAnchor.left;
		int y = m_rcAnchor.bottom + 4;

		MONITORINFO mi;
		mi.cbSize = sizeof(mi);
		if (::GetMonitorInfo(::MonitorFromRect(&m_rcAnchor, MONITOR_DEFAULTTONEAREST), &mi)) {
			
			
			if (x + w > mi.rcWork.right) x = m_rcAnchor.right - w;
			if (x + w > mi.rcWork.right) x = mi.rcWork.right - w;
			if (x < mi.rcWork.left) x = mi.rcWork.left;
			if (y + h > mi.rcWork.bottom) y = mi.rcWork.bottom - h;
			if (y < mi.rcWork.top) y = mi.rcWork.top;
		}
		SetWindowPos(NULL, x, y, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
		return bRet;
	}

private:
	CRect m_rcAnchor;
};

BEGIN_MESSAGE_MAP(CRedactPanelDlg, CWnd)
	ON_WM_PAINT()
	ON_WM_ERASEBKGND()
	ON_WM_SIZE()
	ON_WM_TIMER()
	ON_WM_DESTROY()
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEWHEEL()
	ON_WM_CTLCOLOR()
	ON_MESSAGE(WM_AMD_THEME_CHANGED, OnThemeChanged)
	ON_MESSAGE(WM_MOUSELEAVE, OnMouseLeave)
	ON_EN_CHANGE(IDC_RP_TEXT, OnOverlayTextChanged)
END_MESSAGE_MAP()

CRedactPanelDlg::CRedactPanelDlg(CWnd* pParent)
	: m_pEdit(NULL)
	, m_nSel(-1)
	, m_nLastCount(-1)
	, m_bUpdating(FALSE)
	, m_bApplied(FALSE)
	, m_bTracking(FALSE)
	, m_nHoverKind(HIT_NONE)
	, m_nHoverData(-1)
	, m_nScroll(0)
	, m_nAppliedMarks(0)
	, m_nAppliedPages(0)
	, m_nAppliedObjects(0)
	, m_nRows(0)
	, m_nContentH(0)
{
}

CRedactPanelDlg::~CRedactPanelDlg()
{
}

BOOL CRedactPanelDlg::CreatePanel(CWnd* pParent)
{
	Theme::Get().Refresh();
	LPCTSTR cls = AfxRegisterWndClass(CS_DBLCLKS, ::LoadCursor(NULL, IDC_ARROW), NULL, NULL);
	if (!CreateEx(0, cls, L"", WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN,
		CRect(0, 0, 100, 100), pParent, 0)) {
		return FALSE;
	}

	m_pEdit = new CAmdEdt_Edit();
	CRect rcEmpty(0, 0, 10, 10);
	m_pEdit->Create(WS_CHILD | ES_AUTOHSCROLL, rcEmpty, this, IDC_RP_TEXT);
	CSkinMgr* pSkin = CSkinMgr::Get();
	if (pSkin) {
		m_pEdit->SetClrNC(pSkin->m_clrDlgEditBg.ToCOLORREF(),
			pSkin->m_clrDlgEditBgCold.ToCOLORREF());
	}
	m_pEdit->SetVCenterText(TRUE);

	SetTimer(1, 500, NULL);
	Refresh(TRUE);
	return TRUE;
}

CAmdEdt_RedactView* CRedactPanelDlg::Owner()
{
	CWnd* p = GetParent();
	return (p && p->IsKindOf(RUNTIME_CLASS(CAmdEdt_RedactView))) ? (CAmdEdt_RedactView*)p : NULL;
}

CAmindPDFDoc* CRedactPanelDlg::Doc()
{
	CAmdEdt_RedactView* pView = Owner();
	return pView ? pView->GetAmdEdtDoc() : NULL;
}

iAmdEdt_Document* CRedactPanelDlg::AmdDoc()
{
	return theApp.GetCurDoc();
}

RedactMarkInfo* CRedactPanelDlg::SelectedMark()
{
	if (m_nSel < 0 || m_nSel >= (int)m_marks.size()) return NULL;
	return &m_marks[m_nSel];
}

IPDF_Annot* CRedactPanelDlg::SelectedAnnot()
{
	RedactMarkInfo* p = SelectedMark();
	return p ? p->annot : NULL;
}

void CRedactPanelDlg::Refresh(BOOL bForce)
{
	iAmdEdt_Document* pDoc = AmdDoc();
	if (NULL == pDoc) {
		m_marks.clear();
		m_nSel = -1;
		Invalidate(FALSE);
		return;
	}

	int nOldSel = m_nSel;
	RebuildMarks();
	if (bForce || (int)m_marks.size() != m_nLastCount) {
		m_nLastCount = (int)m_marks.size();
		if (nOldSel >= 0 && nOldSel < (int)m_marks.size()) m_nSel = nOldSel;
		else m_nSel = m_marks.empty() ? -1 : 0;
		if (m_nSel >= 0) {
			m_bUpdating = TRUE;
			SetOverlayTextToEdit(m_marks[m_nSel].text);
			m_bUpdating = FALSE;
		}
	}
	Invalidate(FALSE);
}

void CRedactPanelDlg::RebuildMarks()
{
	iAmdEdt_Document* pDoc = AmdDoc();
	if (pDoc) {
		CAmdEdt_RedactEngine::CollectMarks(pDoc, m_marks);
	}
}

void CRedactPanelDlg::SetOverlayTextToEdit(const CString& text)
{
	if (m_pEdit && m_pEdit->GetSafeHwnd()) {
		m_pEdit->SetWindowText(text);
	}
}

void CRedactPanelDlg::OnTimer(UINT_PTR nIDEvent)
{
	if (nIDEvent == 1) {
		if (IsWindowVisible()) Refresh(FALSE);
		return;
	}
	CWnd::OnTimer(nIDEvent);
}

void CRedactPanelDlg::OnDestroy()
{
	KillTimer(1);
	if (m_pEdit) {
		if (m_pEdit->GetSafeHwnd()) m_pEdit->DestroyWindow();
		delete m_pEdit;
		m_pEdit = NULL;
	}
	CWnd::OnDestroy();
}

void CRedactPanelDlg::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);
	Invalidate(FALSE);
}

BOOL CRedactPanelDlg::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;
}

void CRedactPanelDlg::OnPaint()
{
	CPaintDC dc(this);
	CRect rc;
	GetClientRect(&rc);
	if (rc.Width() <= 0 || rc.Height() <= 0) return;

	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap bmp;
	bmp.CreateCompatibleBitmap(&dc, rc.Width(), rc.Height());
	CBitmap* pOld = memDC.SelectObject(&bmp);
	memDC.SetBkMode(TRANSPARENT);
	Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(SmoothingModeAntiAlias);
	g.SetPixelOffsetMode(PixelOffsetModeHalf);
	g.SetTextRenderingHint(TextRenderingHintClearTypeGridFit);
	CSkinMgr::FilleRect(g, rc, Theme::Get().PanelBg(), FALSE);

	Layout();
	Draw(g, memDC, rc);

	dc.BitBlt(0, 0, rc.Width(), rc.Height(), &memDC, 0, 0, SRCCOPY);
	memDC.SelectObject(pOld);
}

int CRedactPanelDlg::ContentHeight(int cx)
{
	BOOL bOverlay = CAmdEdt_RedactEngine::Appearance().overlay;
	if (RedactMarkInfo* p = SelectedMark()) bOverlay = !p->text.IsEmpty();
	int y = kHeaderH + 12;
	y += kStatusCardH + 10;
	y += kNoteH + 12;
	y += 11 + kSectionHeadH + 38 + 35;
	if (bOverlay) y += 30 + 6 + 24 + 8;
	y += 16 + 8 + 11;
	y += 12;
	y += 11 + kSectionHeadH;
	if (m_marks.empty()) {
		y += 158;
	}
	else {
		int n = (int)m_marks.size();
		if (n > 256) n = 256;
		y += n * kRowH;
	}
	y += 11;
	return y - kHeaderH;
}

void CRedactPanelDlg::Layout()
{
	CRect rcClient;
	GetClientRect(&rcClient);
	const int W = rcClient.Width();
	const int H = rcClient.Height();
	const bool bSuccess = (m_bApplied && m_marks.empty());

	m_rcClose = CRect(W - kPad - 22, 10, W - kPad + 4, 36);

	m_rcFooter = CRect(0, H - kFooterH, W, H);
	int bodyTop = kHeaderH;
	int bodyBottom = H - kFooterH;
	int bodyH = bodyBottom - bodyTop;
	if (bodyH < 0) bodyH = 0;

	int contentH = ContentHeight(W);
	int maxScroll = contentH - bodyH;
	if (maxScroll < 0) maxScroll = 0;
	if (m_nScroll > maxScroll) m_nScroll = maxScroll;
	if (m_nScroll < 0) m_nScroll = 0;
	m_nContentH = contentH;

	int x = kPad;
	int w = W - kPad * 2;
	if (w < 120) w = 120;
	int y = bodyTop + 12 - m_nScroll;

	m_rcStatus = CRect(x, y, x + w, y + kStatusCardH);
	y += kStatusCardH + 10;
	m_rcNote = CRect(x, y, x + w, y + kNoteH);
	y += kNoteH + 12;

	
	int secTop = y;
	int iy = secTop + 11;
	iy += kSectionHeadH;
	m_rcApplyAll = CRect(x + w - 12 - 70, secTop + 11 + 3, x + w - 12, secTop + 11 + 21);
	{
		int rowY = iy;
		int sw = 22, gap = 6;
		int total = sw * 5 + gap * 5 + sw;
		int left = x + w - 12 - total;
		for (int i = 0; i < 5; i++) {
			m_rcFill[i] = CRect(left, rowY, left + sw, rowY + sw);
			left += sw + gap;
		}
		m_rcCustom = CRect(left, rowY, left + sw, rowY + sw);
		iy += 22 + 16;

		m_rcSwitch = CRect(x + w - 12 - 34, iy, x + w - 12, iy + 19);
		iy += 19 + 16;

		BOOL bOverlay = CAmdEdt_RedactEngine::Appearance().overlay;
		if (RedactMarkInfo* p = SelectedMark()) bOverlay = !p->text.IsEmpty();
		
		if (bOverlay && !bSuccess) {
			CRect rcEdit(x + 12, iy, x + w - 12, iy + 30);
			if (m_pEdit && m_pEdit->GetSafeHwnd()) {
				m_pEdit->MoveWindow(&rcEdit);
				BOOL bInBody = rcEdit.top >= kHeaderH && rcEdit.bottom <= m_rcFooter.top;
				m_pEdit->ShowWindow(bInBody ? SW_SHOW : SW_HIDE);
			}
			iy += 30 + 6;
			int cx = x + 12;
			for (int i = 0; i < 4; i++) {
				int cw = 34;
				CDC* pDC = GetDC();
				if (pDC) {
					Graphics g(pDC->GetSafeHdc());
					SizeF sz = MeasureLabel(g, _ChipText(i), 10.5f, Theme::Get().FontFamily(), false);
					if ((int)sz.Width + 16 > 30) cw = (int)sz.Width + 16;
					ReleaseDC(pDC);
				}
				m_rcChips[i] = CRect(cx, iy, cx + cw, iy + 24);
				cx += cw + 5;
			}
			iy += 24 + 8;
		}
		else {
			if (m_pEdit && m_pEdit->GetSafeHwnd()) m_pEdit->ShowWindow(SW_HIDE);
			for (int i = 0; i < 4; i++) m_rcChips[i].SetRectEmpty();
		}
		m_rcMore = CRect(x + 12, iy, x + 12 + 120, iy + 16);
		iy += 16 + 8;

		m_rcAppearance = CRect(x, secTop, x + w, iy + 11);
		y = iy + 11 + 12;
	}

	
	secTop = y;
	iy = secTop + 11 + kSectionHeadH;
	m_nRows = 0;
	int n = (int)m_marks.size();
	int nRows = n > 256 ? 256 : n;
	for (int i = 0; i < nRows; i++) {
		m_rcRows[i] = CRect(x + 6, iy, x + w - 6, iy + kRowH);
		m_rcRowLocate[i] = CRect(m_rcRows[i].right - 50, m_rcRows[i].top + 7,
			m_rcRows[i].right - 28, m_rcRows[i].top + 29);
		m_rcRowDelete[i] = CRect(m_rcRows[i].right - 26, m_rcRows[i].top + 7,
			m_rcRows[i].right - 4, m_rcRows[i].top + 29);
		iy += kRowH;
	}
	m_nRows = nRows;
	if (m_marks.empty()) {
		
		m_rcEmptyStart = CRect(x + w / 2 - 40, secTop + 11 + 126,
			x + w / 2 + 40, secTop + 11 + 146);
		iy += 158;
	}
	else {
		m_rcEmptyStart.SetRectEmpty();
	}
	m_rcMarks = CRect(x, secTop, x + w, iy + 11);

	
	int by = m_rcFooter.top + 11;
	m_rcClear = CRect(kPad, by, kPad + 88, by + 33);
	m_rcApply = CRect(kPad + 88 + 8, by, W - kPad, by + 33);

	
	m_rcSuccessReport = CRect(W / 2 - 130, kHeaderH + 36 + 66 + 26 + 40 + 60 + 16,
		W / 2 + 130, kHeaderH + 36 + 66 + 26 + 40 + 60 + 16 + 33);
	m_rcSuccessAgain = CRect(m_rcSuccessReport.left, m_rcSuccessReport.bottom + 8,
		m_rcSuccessReport.right, m_rcSuccessReport.bottom + 41);
}

void CRedactPanelDlg::Draw(Graphics& g, CDC& dc, const CRect& rcClient)
{
	Theme& th = Theme::Get();
	const int W = rcClient.Width();
	const int H = rcClient.Height();
	const CString& font = th.FontFamily();

	SolidBrush bg(th.PanelBg());
	g.FillRectangle(&bg, RectF(0, 0, (REAL)W, (REAL)H));

	
	{
		FillRoundRect(g, RectF(14, 10, 25, 25), 7, th.AccentWeak());
		DrawIcon(g, ICON_MARK, RectF(19, 15, 15, 15), th.Accent(), 1.7f);
		DrawLabel(g, _Str(IDS_REDACT_PANEL_TITLE), RectF(47, 0, 80, kHeaderH), th.Text(), 13.5f, font, RTA_LEFT, true);
		SizeF sz = MeasureLabel(g, _Str(IDS_REDACT_PANEL_TITLE), 13.5f, font, true);
		DrawLabel(g, L"REDACTION", RectF(47 + sz.Width + 8, 0, 120, kHeaderH),
			th.TextFaint(), 9.5f, font, RTA_LEFT, false);
		BOOL bHover = (m_nHoverKind == HIT_CLOSE);
		if (bHover) {
			FillRoundRect(g, RectF((REAL)m_rcClose.left, (REAL)m_rcClose.top,
				(REAL)m_rcClose.Width(), (REAL)m_rcClose.Height()), 6, th.RowHover());
		}
		DrawIcon(g, ICON_CLOSE, RectF((REAL)m_rcClose.left + 5, (REAL)m_rcClose.top + 5, 16, 16),
			bHover ? th.Text() : th.IconMuted(), 1.7f);
	}

	if (m_bApplied && m_marks.empty()) {
		
		if (m_pEdit && m_pEdit->GetSafeHwnd()) m_pEdit->ShowWindow(SW_HIDE);
		DrawSuccess(g, rcClient);
		return;
	}

	{
		Region clip(RectF(0, (REAL)kHeaderH, (REAL)W,
			(REAL)(m_rcFooter.top - kHeaderH)));
		g.SetClip(&clip);
	}

	
	{
		FillRoundRect(g, RectF((REAL)m_rcStatus.left, (REAL)m_rcStatus.top,
			(REAL)m_rcStatus.Width(), (REAL)m_rcStatus.Height()), 10, th.Card());
		StrokeRoundRect(g, RectF((REAL)m_rcStatus.left + 0.5f, (REAL)m_rcStatus.top + 0.5f,
			m_rcStatus.Width() - 1.0f, m_rcStatus.Height() - 1.0f), 10, th.CardBorder());

		int nPages = 0; int last = -1;
		for (size_t i = 0; i < m_marks.size(); i++) {
			if (m_marks[i].page != last) { last = m_marks[i].page; nPages++; }
		}
		CString csNum; csNum.Format(L"%d", (int)m_marks.size());
		SizeF szNum = MeasureLabel(g, csNum, 22, font, true);
		DrawLabel(g, csNum, RectF((REAL)m_rcStatus.left + 12, (REAL)m_rcStatus.top + 9,
			szNum.Width + 2, 26), th.TextStrong(), 22, font, RTA_LEFT, true);
		DrawLabel(g, _Str(IDS_REDACT_PENDING_SUFFIX), RectF((REAL)m_rcStatus.left + 14 + szNum.Width,
			(REAL)m_rcStatus.top + 13, m_rcStatus.Width() - 26 - szNum.Width, 18),
			th.TextLabel(), 12.5f, font, RTA_LEFT, false);
		CString csSub;
		csSub.Format(_Str(IDS_REDACT_PANEL_PAGES), nPages);
		DrawLabel(g, csSub, RectF((REAL)m_rcStatus.left + 12, (REAL)m_rcStatus.top + 36,
			m_rcStatus.Width() - 24, 16), th.TextMuted(), 11, font, RTA_LEFT, false);
	}

	
	{
		FillRoundRect(g, RectF((REAL)m_rcNote.left, (REAL)m_rcNote.top,
			(REAL)m_rcNote.Width(), (REAL)m_rcNote.Height()), 8, th.AccentWeak());
		StrokeRoundRect(g, RectF((REAL)m_rcNote.left + 0.5f, (REAL)m_rcNote.top + 0.5f,
			m_rcNote.Width() - 1.0f, m_rcNote.Height() - 1.0f), 8, th.AccentMid());
		DrawIcon(g, ICON_INFO, RectF((REAL)m_rcNote.left + 10, (REAL)m_rcNote.top + 10, 14, 14),
			th.Accent(), 1.7f);
		DrawLabelWrap(g, _Str(IDS_REDACT_PANEL_NOTE),
			RectF((REAL)m_rcNote.left + 32, (REAL)m_rcNote.top + 9,
				m_rcNote.Width() - 42, m_rcNote.Height() - 14), th.NoteText(), 11, font);
	}

	
	{
		FillRoundRect(g, RectF((REAL)m_rcAppearance.left, (REAL)m_rcAppearance.top,
			(REAL)m_rcAppearance.Width(), (REAL)m_rcAppearance.Height()), 10, th.Card());
		StrokeRoundRect(g, RectF((REAL)m_rcAppearance.left + 0.5f, (REAL)m_rcAppearance.top + 0.5f,
			m_rcAppearance.Width() - 1.0f, m_rcAppearance.Height() - 1.0f), 10, th.CardBorder());

		int left = m_rcAppearance.left + 12;
		int headY = m_rcAppearance.top + 11;
		DrawLabel(g, _Str(IDS_REDACT_PANEL_APPEARANCE), RectF((REAL)left, (REAL)headY, 80, 18), th.Text(), 12, font,
			RTA_LEFT, true);
		if (!m_marks.empty()) {
			DrawLabel(g, _Str(IDS_REDACT_PANEL_APPLY_ALL), RectF((REAL)m_rcApplyAll.left, (REAL)m_rcApplyAll.top,
				(REAL)m_rcApplyAll.Width(), (REAL)m_rcApplyAll.Height()), th.Accent(), 11,
				font, RTA_RIGHT, false);
		}

		int rowY = headY + kSectionHeadH - 4;
		DrawLabel(g, _Str(IDS_REDACT_PANEL_FILL), RectF((REAL)left, (REAL)rowY, 80, 22), th.TextLabel(), 11.5f,
			font, RTA_LEFT, false);
		DrawFillSwatches(dc, g);

		int swY = rowY + 22 + 16;
		DrawLabel(g, _Str(IDS_REDACT_PANEL_OVERLAY), RectF((REAL)left, (REAL)swY, 100, 19), th.TextLabel(), 11.5f,
			font, RTA_LEFT, false);
		BOOL bOverlay = CAmdEdt_RedactEngine::Appearance().overlay;
		if (RedactMarkInfo* p = SelectedMark()) bOverlay = !p->text.IsEmpty();
		{
			CRect rc = m_rcSwitch;
			float trackX = (float)(rc.right - 34);
			FillRoundRect(g, RectF(trackX, (REAL)rc.top, 34, 19), 9.5f,
				bOverlay ? th.Accent() : th.SwitchOff());
			float kx = bOverlay ? trackX + 17 : trackX + 2;
			SolidBrush knob(Color(255, 255, 255, 255));
			g.FillEllipse(&knob, RectF(kx, (REAL)rc.top + 2, 15, 15));
		}

		if (bOverlay) {
			for (int i = 0; i < 4; i++) {
				CRect rc = m_rcChips[i];
				if (rc.IsRectEmpty()) continue;
				bool bOn = false;
				if (m_pEdit && m_pEdit->GetSafeHwnd()) {
					CString cs; m_pEdit->GetWindowText(cs);
					bOn = (cs == _ChipText(i));
				}
				
				Gdiplus::Color chipBg = bOn ? th.Accent() : th.ChipBg();
				Gdiplus::Color chipFg = bOn ? CSkinMgr::Get()->m_clrDlgBtnOkText : th.TextLabel();
				FillRoundRect(g, RectF((REAL)rc.left, (REAL)rc.top, (REAL)rc.Width(),
					(REAL)rc.Height()), 6, chipBg);
				StrokeRoundRect(g, RectF((REAL)rc.left + 0.5f, (REAL)rc.top + 0.5f,
					rc.Width() - 1.0f, rc.Height() - 1.0f), 6,
					bOn ? th.Accent() : th.CardBorder());
				DrawLabel(g, _ChipText(i), RectF((REAL)rc.left, (REAL)rc.top,
					(REAL)rc.Width(), (REAL)rc.Height()),
					chipFg, 10.5f, font, RTA_CENTER, false);
			}
		}
		else if (m_pEdit && m_pEdit->GetSafeHwnd()) {
			m_pEdit->ShowWindow(SW_HIDE);
		}

		DrawLabel(g, _Str(IDS_REDACT_PANEL_MORE), RectF((REAL)m_rcMore.left, (REAL)m_rcMore.top,
			(REAL)m_rcMore.Width(), (REAL)m_rcMore.Height()), th.Accent(), 11, font,
			RTA_LEFT, false);
	}

	
	{
		FillRoundRect(g, RectF((REAL)m_rcMarks.left, (REAL)m_rcMarks.top,
			(REAL)m_rcMarks.Width(), (REAL)m_rcMarks.Height()), 10, th.Card());
		StrokeRoundRect(g, RectF((REAL)m_rcMarks.left + 0.5f, (REAL)m_rcMarks.top + 0.5f,
			m_rcMarks.Width() - 1.0f, m_rcMarks.Height() - 1.0f), 10, th.CardBorder());

		int left = m_rcMarks.left + 12;
		int headY = m_rcMarks.top + 11;
		DrawLabel(g, _Str(IDS_REDACT_PANEL_MARKS), RectF((REAL)left, (REAL)headY, 100, 18), th.Text(), 12, font,
			RTA_LEFT, true);
		{
			CString cs; cs.Format(L"%d", (int)m_marks.size());
			RectF rcPill((REAL)(m_rcMarks.right - 12 - 24), (REAL)headY, 24, 18);
			FillRoundRect(g, rcPill, 9, th.ChipBg());
			DrawLabel(g, cs, rcPill, th.TextMuted(), 10.5f, font, RTA_CENTER, false);
		}

		if (m_marks.empty()) {
			RectF rcIcon((REAL)(m_rcMarks.left + m_rcMarks.Width() / 2 - 19),
				(REAL)(headY + 26), 38, 38);
			FillRoundRect(g, rcIcon, 10, th.ChipBg());
			DrawIcon(g, ICON_MARK, RectF(rcIcon.X + 11, rcIcon.Y + 11, 16, 16), th.TextFaint(),
				1.7f);
			DrawLabel(g, _Str(IDS_REDACT_PANEL_EMPTY_TITLE), RectF((REAL)m_rcMarks.left, (REAL)(headY + 70),
				(REAL)m_rcMarks.Width(), 18), th.TextLabel(), 12, font, RTA_CENTER, true);
			DrawLabel(g, _Str(IDS_REDACT_PANEL_EMPTY_HINT1), RectF((REAL)m_rcMarks.left,
				(REAL)(headY + 90), (REAL)m_rcMarks.Width(), 16), th.TextMuted(), 10.5f, font,
				RTA_CENTER, false);
			DrawLabel(g, _Str(IDS_REDACT_PANEL_EMPTY_HINT2), RectF((REAL)m_rcMarks.left,
				(REAL)(headY + 106), (REAL)m_rcMarks.Width(), 16), th.TextMuted(), 10.5f, font,
				RTA_CENTER, false);
			DrawLabel(g, _Str(IDS_REDACT_PANEL_EMPTY_START), RectF((REAL)m_rcEmptyStart.left, (REAL)m_rcEmptyStart.top,
				(REAL)m_rcEmptyStart.Width(), (REAL)m_rcEmptyStart.Height()), th.Accent(), 11,
				font, RTA_CENTER, false);
		}
		else {
			for (int i = 0; i < m_nRows; i++) {
				CRect rc = m_rcRows[i];
				if (rc.bottom < kHeaderH || rc.top > m_rcFooter.top) continue;
				bool bSel = (i == m_nSel);
				bool bHover = (m_nHoverKind == HIT_ROW && m_nHoverData == i) ||
					(m_nHoverKind >= HIT_ROW_LOCATE && m_nHoverKind <= HIT_ROW_DELETE &&
						m_nHoverData == i);
				if (bSel) {
					FillRoundRect(g, RectF((REAL)rc.left, (REAL)rc.top,
						(REAL)rc.Width(), (REAL)rc.Height() - 2), 7, th.AccentWeak());
				}
				else if (bHover) {
					FillRoundRect(g, RectF((REAL)rc.left, (REAL)rc.top,
						(REAL)rc.Width(), (REAL)rc.Height() - 2), 7, th.RowHover());
				}
				RectF rcIco((REAL)rc.left + 4, (REAL)rc.top + 6, 24, 24);
				FillRoundRect(g, rcIco, 6, bSel ? th.Card() : th.ChipBg());
				DrawIcon(g, m_marks[i].text.IsEmpty() ? ICON_MARK : ICON_TEXT,
					RectF(rcIco.X + 5, rcIco.Y + 5, 13, 13),
					bSel ? th.Accent() : th.IconMuted(), 1.7f);

				CString csTitle = m_marks[i].text.IsEmpty() ? _Str(IDS_REDACT_AREA) : m_marks[i].text;
				DrawLabel(g, csTitle, RectF((REAL)rc.left + 36, (REAL)rc.top + 5,
					(REAL)rc.Width() - 36 - 52, 16), th.Text(), 11.5f, font, RTA_LEFT, false, true);
				CString csSub;
				csSub.Format(_Str(IDS_REDACT_RESULT_PAGE), m_marks[i].page + 1,
					m_marks[i].text.IsEmpty() ? (LPCTSTR)_Str(IDS_REDACT_AREA) : (LPCTSTR)_Str(IDS_REDACT_TEXT));
				DrawLabel(g, csSub, RectF((REAL)rc.left + 36, (REAL)rc.top + 21,
					(REAL)rc.Width() - 36 - 52, 14), th.TextFaint(), 9.5f, font, RTA_LEFT, false);

				if (bSel || bHover) {
					bool hvLoc = (m_nHoverKind == HIT_ROW_LOCATE && m_nHoverData == i);
					bool hvDel = (m_nHoverKind == HIT_ROW_DELETE && m_nHoverData == i);
					if (hvLoc) {
						CRect r = m_rcRowLocate[i]; r.InflateRect(2, 2);
						FillRoundRect(g, RectF((REAL)r.left, (REAL)r.top,
							(REAL)r.Width(), (REAL)r.Height()), 6, th.RowHover());
					}
					if (hvDel) {
						CRect r = m_rcRowDelete[i]; r.InflateRect(2, 2);
						FillRoundRect(g, RectF((REAL)r.left, (REAL)r.top,
							(REAL)r.Width(), (REAL)r.Height()), 6, th.RowHover());
					}
					DrawIcon(g, ICON_LOCATE, RectF((REAL)m_rcRowLocate[i].left,
						(REAL)m_rcRowLocate[i].top, 22, 22),
						hvLoc ? th.Accent() : th.IconMuted(), 1.7f);
					DrawIcon(g, ICON_TRASH, RectF((REAL)m_rcRowDelete[i].left,
						(REAL)m_rcRowDelete[i].top, 22, 22),
						hvDel ? th.Accent() : th.IconMuted(), 1.7f);
				}
			}
		}
	}

	g.ResetClip();

	
	{
		SolidBrush fb(th.PanelBg());
		g.FillRectangle(&fb, RectF(0, (REAL)m_rcFooter.top, (REAL)W, (REAL)kFooterH));
		Pen pen(th.CardBorder(), 1.0f);
		g.DrawLine(&pen, PointF(0, (float)m_rcFooter.top), PointF((float)W, (float)m_rcFooter.top));

		BOOL bHas = !m_marks.empty();
		bool hvClear = bHas && m_nHoverKind == HIT_CLEAR;
		bool hvApply = bHas && m_nHoverKind == HIT_APPLY;
		FillRoundRect(g, RectF((REAL)m_rcClear.left, (REAL)m_rcClear.top,
			(REAL)m_rcClear.Width(), (REAL)m_rcClear.Height()), 8,
			hvClear ? th.RowHover() : th.Card());
		StrokeRoundRect(g, RectF((REAL)m_rcClear.left + 0.5f, (REAL)m_rcClear.top + 0.5f,
			m_rcClear.Width() - 1.0f, m_rcClear.Height() - 1.0f), 8,
			hvClear ? th.AccentMid() : th.FieldBorder());
		DrawLabel(g, _Str(IDS_REDACT_PANEL_CLEAR_ALL), RectF((REAL)m_rcClear.left, (REAL)m_rcClear.top,
			(REAL)m_rcClear.Width(), (REAL)m_rcClear.Height()),
			bHas ? (hvClear ? th.Text() : th.TextLabel()) : th.TextFaint(),
			12.5f, font, RTA_CENTER, false);

		FillRoundRect(g, RectF((REAL)m_rcApply.left, (REAL)m_rcApply.top,
			(REAL)m_rcApply.Width(), (REAL)m_rcApply.Height()), 8,
			!bHas ? Blend(th.Accent(), th.PanelBg(), 0.55f)
			: (hvApply ? th.AccentHover() : th.Accent()));
		CString csApply = _Str(IDS_REDACT_PANEL_APPLY);
		SizeF sz = MeasureLabel(g, csApply, 12.5f, font, false);
		CString csCount; csCount.Format(L"%d", (int)m_marks.size());
		SizeF szBadge = MeasureLabel(g, csCount, 10.5f, font, false);
		float badgeW = szBadge.Width + 10;
		if (badgeW < 18) badgeW = 18;
		float totalW = sz.Width + 7 + badgeW;
		float startX = m_rcApply.left + (m_rcApply.Width() - totalW) / 2;
		DrawLabel(g, csApply, RectF(startX, (REAL)m_rcApply.top, sz.Width + 2,
			(REAL)m_rcApply.Height()), Color(255, 255, 255, 255), 12.5f, font, RTA_LEFT, false);
		{
			RectF rcBadge(startX + sz.Width + 7, m_rcApply.top + (33 - 18) / 2.0f, badgeW, 18);
			FillRoundRect(g, rcBadge, 9, Color(61, 255, 255, 255));
			DrawLabel(g, csCount, rcBadge, Color(255, 255, 255, 255), 10.5f, font,
				RTA_CENTER, false);
		}
	}
}

void CRedactPanelDlg::DrawFillSwatches(CDC& dc, Graphics& g)
{
	Theme& th = Theme::Get();
	Gdiplus::Color card = th.Card();
	Gdiplus::Color border = th.FieldBorder();
	Gdiplus::Color accent = th.Accent();
	Gdiplus::Color danger = th.Danger();
	COLORREF clrCard = RGB(card.GetR(), card.GetG(), card.GetB());

	
	
	COLORREF curFill = CAmdEdt_RedactEngine::Appearance().fill;

	for (int i = 0; i < 5; i++) {
		CRect rc = m_rcFill[i];
		if (rc.IsRectEmpty()) continue;
		BOOL bSel = (kFillColors[i] == curFill);
		RectF rf((REAL)rc.left, (REAL)rc.top, (REAL)rc.Width(), (REAL)rc.Height());
		if (bSel) {
			
			RectF rfRing((REAL)(rc.left - 4), (REAL)(rc.top - 4),
				(REAL)(rc.Width() + 8), (REAL)(rc.Height() + 8));
			StrokeRoundRect(g, rfRing, 20, accent, 1.0f);
		}

		BOOL bNone = (kFillColors[i] == (COLORREF)-1);
		Gdiplus::Color cFill;
		if (bNone) {
			cFill = card;
		}
		else {
			
			cFill.SetFromCOLORREF(kFillColors[i]);
		}
		FillRoundRect(g, rf, 12, cFill);
		
		
		if (!bSel) StrokeRoundRect(g, rf, 12, border, 1.0f);

		if (bNone) {
			
			int nSave = g.Save();
			g.SetClip(RectF((REAL)(rc.left + 2), (REAL)(rc.top + 2),
				(REAL)(rc.Width() - 4), (REAL)(rc.Height() - 4)));
			Pen penLine(danger, 2);
			g.DrawLine(&penLine, PointF((REAL)rc.left, (REAL)rc.bottom),
				PointF((REAL)rc.right, (REAL)rc.top));
			g.Restore(nSave);
		}
	}

	
	
	{
		CRect rc = m_rcCustom;
		if (!rc.IsRectEmpty()) {
			BOOL bCustom = (curFill != (COLORREF)-1);
			for (int i = 0; i < 4; i++) {
				if (kFillColors[i] == curFill) bCustom = FALSE;
			}
			RectF rf((REAL)rc.left, (REAL)rc.top, (REAL)rc.Width(), (REAL)rc.Height());
			if (bCustom) {
				Gdiplus::Color c; c.SetFromCOLORREF(curFill);
				FillRoundRect(g, rf, 12, c);
				StrokeRoundRect(g, rf, 12, accent, 1.0f);
				int lum = GetRValue(curFill) * 299 + GetGValue(curFill) * 587 + GetBValue(curFill) * 114;
				DrawIcon(g, ICON_PLUS, RectF((REAL)rc.left + 4, (REAL)rc.top + 4, 14, 14),
					lum < 128000 ? Gdiplus::Color(255, 255, 255, 255) : Gdiplus::Color(255, 36, 40, 46),
					1.7f);
			}
			else {
				FillRoundRect(g, rf, 12, card);
				StrokeRoundRect(g, rf, 12, border, 1.0f);
				DrawIcon(g, ICON_PLUS, RectF((REAL)rc.left + 4, (REAL)rc.top + 4, 14, 14),
					th.IconMuted(), 1.7f);
			}
		}
	}

}

void CRedactPanelDlg::DrawSuccess(Graphics& g, const CRect& rcClient)
{
	Theme& th = Theme::Get();
	const CString& font = th.FontFamily();
	const int W = rcClient.Width();

	int y = kHeaderH + 36;
	FillRoundRect(g, RectF(W / 2.0f - 27, (REAL)y, 54, 54), 27, th.AccentWeak());
	DrawIcon(g, ICON_CHECK, RectF(W / 2.0f - 13, (REAL)y + 14, 26, 26), th.Accent(), 2.2f);
	y += 66;
	DrawLabel(g, _Str(IDS_REDACT_DONE_TITLE), RectF(0, (REAL)y, (REAL)W, 22), th.TextStrong(), 15, font,
		RTA_CENTER, true);
	y += 26;
	CString cs;
	cs.Format(_Str(IDS_REDACT_DONE_SUMMARY), m_nAppliedMarks);
	DrawLabel(g, cs, RectF(24, (REAL)y, (REAL)(W - 48), 20), th.TextMuted(), 11.5f, font,
		RTA_CENTER, false);
	y += 34;
	Pen pen(th.CardBorder(), 1.0f);
	g.DrawLine(&pen, PointF(24, (float)y), PointF((float)W - 24, (float)y));
	{
		int cy = y + 14;
		CString csN[3];
		csN[0].Format(L"%d", m_nAppliedMarks);
		csN[1].Format(L"%d", m_nAppliedPages);
		csN[2].Format(L"%d", m_nAppliedObjects);
		CString labels[3] = { _Str(IDS_REDACT_STAT_MARKS), _Str(IDS_REDACT_STAT_PAGES),
			_Str(IDS_REDACT_STAT_OBJECTS) };
		int centers[3] = { W / 2 - 80, W / 2, W / 2 + 80 };
		for (int i = 0; i < 3; i++) {
			DrawLabel(g, csN[i], RectF((REAL)(centers[i] - 40), (REAL)cy, 80, 22),
				th.TextStrong(), 19, font, RTA_CENTER, true);
			DrawLabel(g, labels[i], RectF((REAL)(centers[i] - 40), (REAL)cy + 22, 80, 14),
				th.TextFaint(), 10, font, RTA_CENTER, false);
		}
	}
	y += 60;
	g.DrawLine(&pen, PointF(24, (float)y), PointF((float)W - 24, (float)y));
	y += 16;

	bool bHoverReport = (m_nHoverKind == HIT_SUCCESS_REPORT);
	bool bHoverAgain = (m_nHoverKind == HIT_SUCCESS_AGAIN);
	FillRoundRect(g, RectF((REAL)m_rcSuccessReport.left, (REAL)m_rcSuccessReport.top,
		(REAL)m_rcSuccessReport.Width(), (REAL)m_rcSuccessReport.Height()), 8,
		bHoverReport ? th.RowHover() : th.Card());
	StrokeRoundRect(g, RectF((REAL)m_rcSuccessReport.left + 0.5f,
		(REAL)m_rcSuccessReport.top + 0.5f, m_rcSuccessReport.Width() - 1.0f,
		m_rcSuccessReport.Height() - 1.0f), 8,
		bHoverReport ? th.AccentMid() : th.FieldBorder());
	DrawLabel(g, _Str(IDS_REDACT_PANEL_REPORT), RectF((REAL)m_rcSuccessReport.left,
		(REAL)m_rcSuccessReport.top, (REAL)m_rcSuccessReport.Width(),
		(REAL)m_rcSuccessReport.Height()), bHoverReport ? th.Text() : th.TextLabel(),
		12.5f, font, RTA_CENTER, false);

	FillRoundRect(g, RectF((REAL)m_rcSuccessAgain.left, (REAL)m_rcSuccessAgain.top,
		(REAL)m_rcSuccessAgain.Width(), (REAL)m_rcSuccessAgain.Height()), 8,
		bHoverAgain ? th.AccentHover() : th.Accent());
	DrawLabel(g, _Str(IDS_REDACT_PANEL_AGAIN), RectF((REAL)m_rcSuccessAgain.left, (REAL)m_rcSuccessAgain.top,
		(REAL)m_rcSuccessAgain.Width(), (REAL)m_rcSuccessAgain.Height()),
		CSkinMgr::Get()->m_clrDlgBtnOkText, 12.5f, font, RTA_CENTER, false);

	y = m_rcSuccessAgain.bottom + 14;
	if (!m_csBackup.IsEmpty()) {
		DrawLabel(g, _Str(IDS_REDACT_PANEL_IRREVERSIBLE), RectF(24, (REAL)y, (REAL)(W - 48), 16),
			th.TextFaint(), 10, font, RTA_CENTER, false);
		y += 15;
		DrawLabel(g, m_csBackup, RectF(24, (REAL)y, (REAL)(W - 48), 16), th.TextFaint(), 10,
			font, RTA_CENTER, false, true);
	}
}

CRedactPanelDlg::HitInfo CRedactPanelDlg::HitTest(const CPoint& pt)
{
	if (m_rcClose.PtInRect(pt)) return HitInfo(HIT_CLOSE);

	if (m_bApplied && m_marks.empty()) {
		if (m_rcSuccessReport.PtInRect(pt)) return HitInfo(HIT_SUCCESS_REPORT);
		if (m_rcSuccessAgain.PtInRect(pt)) return HitInfo(HIT_SUCCESS_AGAIN);
		return HitInfo();
	}

	if (m_rcClear.PtInRect(pt)) return HitInfo(HIT_CLEAR);
	if (m_rcApply.PtInRect(pt)) return HitInfo(HIT_APPLY);

	for (int i = 0; i < 5; i++) {
		if (m_rcFill[i].PtInRect(pt)) return HitInfo(HIT_SWATCH, i);
	}
	if (m_rcCustom.PtInRect(pt)) return HitInfo(HIT_SWATCH_CUSTOM, 5);
	if (m_rcSwitch.PtInRect(pt)) return HitInfo(HIT_SWITCH);
	for (int i = 0; i < 4; i++) {
		if (!m_rcChips[i].IsRectEmpty() && m_rcChips[i].PtInRect(pt)) return HitInfo(HIT_CHIP, i);
	}
	if (m_rcMore.PtInRect(pt)) return HitInfo(HIT_MORE);
	if (!m_marks.empty() && m_rcApplyAll.PtInRect(pt)) return HitInfo(HIT_APPLY_ALL);

	for (int i = 0; i < m_nRows; i++) {
		if (m_rcRows[i].PtInRect(pt)) {
			if (m_rcRowLocate[i].PtInRect(pt)) return HitInfo(HIT_ROW_LOCATE, i);
			if (m_rcRowDelete[i].PtInRect(pt)) return HitInfo(HIT_ROW_DELETE, i);
			return HitInfo(HIT_ROW, i);
		}
	}
	if (m_marks.empty() && m_rcEmptyStart.PtInRect(pt)) return HitInfo(HIT_EMPTY_START);
	return HitInfo();
}

void CRedactPanelDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	if (!m_bTracking) {
		TRACKMOUSEEVENT tme = { sizeof(TRACKMOUSEEVENT), TME_LEAVE, GetSafeHwnd(), 0 };
		::TrackMouseEvent(&tme);
		m_bTracking = TRUE;
	}
	HitInfo hit = HitTest(point);
	if (hit.kind != m_nHoverKind || hit.data != m_nHoverData) {
		m_nHoverKind = hit.kind;
		m_nHoverData = hit.data;
		Invalidate(FALSE);
	}
	CWnd::OnMouseMove(nFlags, point);
}

LRESULT CRedactPanelDlg::OnMouseLeave(WPARAM, LPARAM)
{
	m_bTracking = FALSE;
	if (m_nHoverKind != HIT_NONE || m_nHoverData != -1) {
		m_nHoverKind = HIT_NONE;
		m_nHoverData = -1;
		Invalidate(FALSE);
	}
	return 0;
}

void CRedactPanelDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
	SetFocus();
	CWnd::OnLButtonDown(nFlags, point);
}

void CRedactPanelDlg::OnLButtonUp(UINT nFlags, CPoint point)
{
	HitInfo hit = HitTest(point);
	switch (hit.kind) {
	case HIT_CLOSE:
		if (Owner()) Owner()->HidePanel();
		break;
	case HIT_SWATCH: {
		COLORREF fill = kFillColors[hit.data < 0 || hit.data > 4 ? 4 : hit.data];
		SetFill(fill);
		break;
	}
	case HIT_SWATCH_CUSTOM: {
		COLORREF clrInit = RGB(17, 19, 24);
		if (CAmdEdt_RedactEngine::Appearance().fill != (COLORREF)-1) {
			clrInit = CAmdEdt_RedactEngine::Appearance().fill;
		}
		CRect rcAnchor = m_rcCustom;
		ClientToScreen(&rcAnchor);
		CRedactColorDialog dlg(clrInit, this, rcAnchor);
		if (dlg.DoModal() == IDOK) {
			SetFill(dlg.GetColor());
		}
		break;
	}
	case HIT_SWITCH: {
		BOOL bOverlay = CAmdEdt_RedactEngine::Appearance().overlay;
		if (RedactMarkInfo* p = SelectedMark()) bOverlay = !p->text.IsEmpty();
		ToggleOverlay(!bOverlay);
		break;
	}
	case HIT_CHIP: {
		CString text = _ChipText(hit.data);
		if (text == _Str(IDS_REDACT_CHIP_EXEMPT)) text = _Str(IDS_REDACT_EXEMPT_FULL);
		m_bUpdating = TRUE;
		SetOverlayTextToEdit(text);
		m_bUpdating = FALSE;
		ToggleOverlay(TRUE);
		ApplyOverlayText(text);
		break;
	}
	case HIT_MORE:
		DoAppearance();
		break;
	case HIT_APPLY_ALL: {
		CString text;
		if (m_pEdit && m_pEdit->GetSafeHwnd()) m_pEdit->GetWindowText(text);
		BOOL bOverlay = CAmdEdt_RedactEngine::Appearance().overlay;
		RedactAppearance& app = CAmdEdt_RedactEngine::Appearance();
		for (size_t i = 0; i < m_marks.size(); i++) {
			if (!m_marks[i].annot) continue;
			if (app.fill != (COLORREF)-1) {
				m_marks[i].annot->SetFillColor(COLOR_MAKERGB(GetRValue(app.fill),
					GetGValue(app.fill), GetBValue(app.fill)));
				m_marks[i].annot->SetOpacity(0.62f);
			}
			CAmdEdt_RedactEngine::SetMarkText(m_marks[i].annot, bOverlay ? text : CString());
		}
		SetMarksDirty();
		Refresh(TRUE);
		break;
	}
	case HIT_ROW:
		SelectMark(hit.data);
		break;
	case HIT_ROW_LOCATE:
		SelectMark(hit.data);
		if (Owner() && Owner()->GetPDFView() && hit.data >= 0 &&
			hit.data < (int)m_marks.size()) {
			Owner()->GetPDFView()->GotoPage(m_marks[hit.data].page);
		}
		break;
	case HIT_ROW_DELETE:
		if (hit.data >= 0 && hit.data < (int)m_marks.size()) {
			IPDF_Annot* pAnnot = m_marks[hit.data].annot;
			if (pAnnot && CAmdEdt_RedactEngine::RemoveMark(&theApp, pAnnot)) {
				Refresh(TRUE);
			}
		}
		break;
	case HIT_EMPTY_START:
		theApp.SetCurTool(TNAME_REDACT, TRUE);
		break;
	case HIT_CLEAR:
		if (!m_marks.empty() && IDYES == MessageBox(_Str(IDS_REDACT_CLEAR_CONFIRM),
			_Str(IDS_REDACT_TITLE), MB_YESNO | MB_ICONQUESTION)) {
			CAmdEdt_RedactEngine::ClearMarks(&theApp);
			Refresh(TRUE);
		}
		break;
	case HIT_APPLY:
		DoApply();
		break;
	case HIT_SUCCESS_REPORT: {
		CRedactResultDlg dlg(this);
		dlg.m_nMarks = m_nAppliedMarks;
		dlg.m_nPages = m_nAppliedPages;
		dlg.m_nObjects = m_nAppliedObjects;
		dlg.m_pDoc = AmdDoc();
		dlg.m_csSource = m_csBackup;
		dlg.DoModal();
		break;
	}
	case HIT_SUCCESS_AGAIN:
		m_bApplied = FALSE;
		m_nAppliedMarks = m_nAppliedPages = m_nAppliedObjects = 0;
		m_csBackup.Empty();
		theApp.SetCurTool(TNAME_REDACT, TRUE);
		Refresh(TRUE);
		break;
	}
	CWnd::OnLButtonUp(nFlags, point);
}

BOOL CRedactPanelDlg::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{
	CRect rc;
	GetClientRect(&rc);
	int bodyH = rc.Height() - kHeaderH - kFooterH;
	int maxScroll = m_nContentH - bodyH;
	if (maxScroll < 0) maxScroll = 0;
	m_nScroll -= zDelta / 120 * 60;
	if (m_nScroll < 0) m_nScroll = 0;
	if (m_nScroll > maxScroll) m_nScroll = maxScroll;
	Invalidate(FALSE);
	return TRUE;
}

LRESULT CRedactPanelDlg::OnThemeChanged(WPARAM, LPARAM)
{
	Theme::Get().Refresh();
	CSkinMgr* pSkin = CSkinMgr::Get();
	if (pSkin && m_pEdit && m_pEdit->GetSafeHwnd()) {
		
		m_pEdit->SetClrNC(pSkin->m_clrDlgEditBg.ToCOLORREF(),
			pSkin->m_clrDlgEditBgCold.ToCOLORREF());
		m_pEdit->Invalidate();
	}
	Invalidate(FALSE);
	return 0;
}

HBRUSH CRedactPanelDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	CSkinMgr* pSkin = CSkinMgr::Get();
	if (pSkin && nCtlColor == CTLCOLOR_EDIT) {
		pDC->SetTextColor(pSkin->m_clrDlgEditText.ToCOLORREF());
		return CSkinMgr::Get()->ApplyDlgField(pDC, pWnd->IsWindowEnabled());
	}
	return CWnd::OnCtlColor(pDC, pWnd, nCtlColor);
}

void CRedactPanelDlg::SelectMark(int index)
{
	if (index < 0 || index >= (int)m_marks.size()) return;
	m_nSel = index;
	m_bUpdating = TRUE;
	SetOverlayTextToEdit(m_marks[index].text);
	m_bUpdating = FALSE;
	Invalidate(FALSE);
}

void CRedactPanelDlg::SetFill(COLORREF fill)
{
	
	CAmdEdt_RedactEngine::Appearance().fill = fill;

	RedactMarkInfo* pMark = SelectedMark();
	if (pMark && pMark->annot) {
		if (fill == (COLORREF)-1) {
			
			pMark->annot->SetFillColor(COLOR_MAKERGB(255, 255, 255));
			pMark->annot->SetOpacity(0.0f);
		}
		else {
			pMark->annot->SetFillColor(COLOR_MAKERGB(GetRValue(fill), GetGValue(fill),
				GetBValue(fill)));
			pMark->annot->SetOpacity(0.62f);
		}
		pMark->annot->GenerateAppearance();
		SetMarksDirty();
		if (Owner() && Owner()->GetPDFView()) Owner()->GetPDFView()->Invalidate();
	}
	Invalidate(FALSE);
}

void CRedactPanelDlg::ToggleOverlay(int on)
{
	RedactAppearance& app = CAmdEdt_RedactEngine::Appearance();
	CString text;
	if (m_pEdit && m_pEdit->GetSafeHwnd()) m_pEdit->GetWindowText(text);
	if (on && text.IsEmpty()) text = app.overlayText;
	if (on && text.IsEmpty()) {
		text = _Str(IDS_REDACT_CHIP_DELETED);
		m_bUpdating = TRUE;
		SetOverlayTextToEdit(text);
		m_bUpdating = FALSE;
	}
	RedactMarkInfo* pMark = SelectedMark();
	if (pMark && pMark->annot) {
		CAmdEdt_RedactEngine::SetMarkText(pMark->annot, on ? text : CString());
		pMark->text = on ? text : CString();
		SetMarksDirty();
	}
	else {
		app.overlay = on ? TRUE : FALSE;
		if (on) app.overlayText = text;
	}
	Invalidate(FALSE);
}

void CRedactPanelDlg::ApplyOverlayText(const CString& text)
{
	RedactMarkInfo* pMark = SelectedMark();
	if (pMark && pMark->annot) {
		CAmdEdt_RedactEngine::SetMarkText(pMark->annot, text);
		pMark->text = text;
		SetMarksDirty();
	}
	else {
		CAmdEdt_RedactEngine::Appearance().overlayText = text;
		CAmdEdt_RedactEngine::Appearance().overlay = !text.IsEmpty();
	}
	Invalidate(FALSE);
}

void CRedactPanelDlg::OnOverlayTextChanged()
{
	if (m_bUpdating) return;
	CString text;
	if (m_pEdit && m_pEdit->GetSafeHwnd()) m_pEdit->GetWindowText(text);
	ApplyOverlayText(text);
}

void CRedactPanelDlg::SetMarksDirty()
{
	iAmdEdt_Document* pDoc = AmdDoc();
	if (pDoc) pDoc->SetChanged(TRUE);
}

void CRedactPanelDlg::EnsureMarkVisible(int index)
{
	(void)index;
}

void CRedactPanelDlg::ApplyAppearanceDlgResult(BOOL bOverlay, const CString& text,
	COLORREF fill, int fontSize, int align)
{
	RedactAppearance& app = CAmdEdt_RedactEngine::Appearance();
	app.overlay = bOverlay;
	app.overlayText = text;
	app.fontSize = fontSize;
	app.align = align;
	if (fill != (COLORREF)-1) app.fill = fill;

	RedactMarkInfo* pMark = SelectedMark();
	if (pMark && pMark->annot) {
		if (fill != (COLORREF)-1) {
			pMark->annot->SetFillColor(COLOR_MAKERGB(GetRValue(fill), GetGValue(fill),
				GetBValue(fill)));
			pMark->annot->SetOpacity(0.62f);
		}
		CAmdEdt_RedactEngine::SetMarkText(pMark->annot, bOverlay ? text : CString());
		pMark->text = bOverlay ? text : CString();
		SetMarksDirty();
	}
	if (m_pEdit && m_pEdit->GetSafeHwnd()) {
		m_bUpdating = TRUE;
		SetOverlayTextToEdit(text);
		m_bUpdating = FALSE;
	}
	Refresh(TRUE);
}

void CRedactPanelDlg::DoSearch()
{
	CRedactSearchDlg dlg(this, this);
	dlg.DoModal();
	Refresh(TRUE);
}

void CRedactPanelDlg::DoAppearance()
{
	CRedactAppearanceDlg dlg(this);
	dlg.DoModal();
	Refresh(TRUE);
}

void CRedactPanelDlg::MarkWholePage()
{
	iAmdEdt_Document* pDoc = AmdDoc();
	if (NULL == pDoc) return;
	int iCur = 0;
	pDoc->GetCurPageView(&iCur);
	iAmdEdt_PageView* pView = pDoc->GetPageView(iCur);
	if (NULL == pView) return;
	float w = 0, h = 0;
	pView->GetSize(w, h);
	if (w <= 0 || h <= 0) return;
	PDSDK_FloatRect rect;
	rect.left = 0;
	rect.bottom = 0;
	rect.right = w;
	rect.top = h;
	if (CAmdEdt_RedactEngine::CreateMark(pView, rect)) {
		SetMarksDirty();
		Refresh(TRUE);
	}
}

void CRedactPanelDlg::DoApply()
{
	Refresh(TRUE);
	if (m_marks.empty()) {
		MessageBox(_Str(IDS_REDACT_NO_MARKS), _Str(IDS_REDACT_TITLE),
			MB_OK | MB_ICONINFORMATION);
		return;
	}

	iAmdEdt_Document* pDoc = AmdDoc();
	if (NULL == pDoc) return;

	CRedactApplyDlg dlg(this);
	dlg.m_nMarks = (int)m_marks.size();
	dlg.m_nPages = 0;
	{
		int last = -1;
		for (size_t i = 0; i < m_marks.size(); i++) {
			if (m_marks[i].page != last) { last = m_marks[i].page; dlg.m_nPages++; }
		}
	}

	
	
	
	IPDF_Document* pPDFDoc = pDoc->GetPDDoc();
	if (pPDFDoc) {
		int nFields = pPDFDoc->GetSignatureCount();
		for (int i = 0; i < nFields; i++) {
			PDSDK_SignatureInfo info;
			if (pPDFDoc->GetSignatureInfo(i, &info) != 0) continue;
			dlg.m_nSignatures++;
		}
	}
	if (dlg.DoModal() != IDOK) return;

	m_csBackup.Empty();
	if (dlg.m_bBackup) {
		CString path = pDoc->GetPath();
		if (!path.IsEmpty()) {
			CString backup = path + L".backup.pdf";
			if (!CopyFile(path, backup, FALSE)) {
				MessageBox(_Str(IDS_REDACT_BACKUP_FAIL), _Str(IDS_REDACT_TITLE),
					MB_OK | MB_ICONWARNING);
				return;
			}
			m_csBackup = backup;
		}
	}

	int pageFrom = -1, pageTo = -1;
	if (dlg.m_nRange == 1) {
		int idx = 0;
		pDoc->GetCurPageView(&idx);
		pageFrom = pageTo = idx;
	}

	CRedactProgressDlg progress(this);
	progress.Create(IDD_REDACT_PROGRESS, this);
	progress.ShowWindow(SW_SHOW);
	progress.UpdateWindow();

	CWaitCursor wait;
	RedactApplyResult result = CAmdEdt_RedactEngine::Apply(&theApp, _ApplyProgress, &progress,
		pageFrom, pageTo);
	if (progress.GetSafeHwnd()) progress.DestroyWindow();
	if (dlg.m_bAttach) {
		CAmdEdt_RedactEngine::RemoveAttachmentsAndBookmarks(pDoc);
	}
	if (Owner() && Owner()->GetPDFView()) {
		Owner()->GetPDFView()->RefreshRenderData();
	}

	CString msg;
	if (result.error == -2) msg = _Str(IDS_REDACT_PERM_DENY);
	else if (result.error == -3) msg = _Str(IDS_REDACT_NO_MARKS);
	else if (result.error != 0) msg.Format(_Str(IDS_REDACT_APPLY_ERR), result.error);
	else {
		m_bApplied = TRUE;
		m_nAppliedMarks = result.marks;
		m_nAppliedPages = result.pages;
		m_nAppliedObjects = result.objects;
		CRedactResultDlg resultDlg(this);
		resultDlg.m_nMarks = result.marks;
		resultDlg.m_nPages = result.pages;
		resultDlg.m_nObjects = result.objects;
		resultDlg.m_pDoc = pDoc;
		resultDlg.m_csSource = pDoc->GetPath();
		if (resultDlg.DoModal() == -1) {
			MessageBox(L"result dialog failed", L"Redaction", MB_OK);
		}
	}
	if (result.error) {
		MessageBox(msg, _Str(IDS_REDACT_TITLE), MB_OK | MB_ICONWARNING);
	}
	Refresh(TRUE);
}
