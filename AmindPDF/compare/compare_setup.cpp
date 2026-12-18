#include "pch.h"
#include "compare_ui.h"
#include "compare_engine.h"
#include "../dlg_widgets.h"

#include "../AmindPDF.h"
#include "../Amd_Language.h"
#include <dwmapi.h>
#include "../SkinMgr/SkinMgr.h"

#include <gdiplus.h>

using namespace Gdiplus;

namespace {


#define C_DLG_BG        (CSkinMgr::Get()->m_clrDlgBg.ToCOLORREF())
#define C_CARD_BG       (CSkinMgr::Get()->m_clrDlgEditBg.ToCOLORREF())
#define C_TXT           (CSkinMgr::Get()->m_clrText36.ToCOLORREF())
#define C_MUTED         (CSkinMgr::Get()->m_clrText129.ToCOLORREF())
#define C_FAINT         (CSkinMgr::Get()->m_clrText129.ToCOLORREF())
#define C_BORDER        (CSkinMgr::Get()->m_clrDlgBlockBorder.ToCOLORREF())
#define C_ACCENT        (CSkinMgr::Get()->m_clrAccent.ToCOLORREF())
#define C_ACCENT_W      (CSkinMgr::Get()->m_clrDlgTabBtnBgN.ToCOLORREF())
#define C_ACCENT_M      (CSkinMgr::Get()->m_clrDlgEditBorderN.ToCOLORREF())
#define C_SOFT          (CSkinMgr::Get()->m_clrDlgBtnN.ToCOLORREF())
#define C_BADGE         (CSkinMgr::Get()->m_clrDlgBtnN.ToCOLORREF())
#define C_PILL_BG       (CSkinMgr::Get()->m_clrDlgBtnHov.ToCOLORREF())
#define C_PILL_T        (CSkinMgr::Get()->m_clrText129.ToCOLORREF())
#define C_SEP           (CSkinMgr::Get()->m_clrDlgSep.ToCOLORREF())

CString S(UINT id)
{
	return CAmdEdt_LanguageMgr::LoadString("AmindPDF", id);
}

Color Col(COLORREF c, BYTE a = 255)
{
	return Color(a, GetRValue(c), GetGValue(c), GetBValue(c));
}




void DTextDC(CDC& dc, Graphics& g, const CString& cs, const CRect& rc, UINT flags)
{
	LOGFONT lf = {};
	CFont* pFont = dc.GetCurrentFont();
	if (pFont) pFont->GetLogFont(&lf);
	const float pt = (lf.lfHeight < 0) ? (-lf.lfHeight) * 0.75f : 9.f;
	const int style = (lf.lfWeight >= FW_SEMIBOLD) ? FontStyleBold : FontStyleRegular;
	const BOOL hc = (flags & DT_CENTER) ? TRUE : FALSE;
	const BOOL right = (flags & DT_RIGHT) ? TRUE : FALSE;
	const BOOL ell = (flags & DT_END_ELLIPSIS) ? TRUE : FALSE;
	const BOOL single = (flags & DT_WORDBREAK) ? FALSE : TRUE;
	const BOOL top = (flags & DT_WORDBREAK) ? TRUE : FALSE;
	RectF rf((REAL)rc.left, (REAL)rc.top, (REAL)rc.Width(), (REAL)rc.Height());
	CSkinMgr::DrawText(g, cs, rf, hc, ell, single, Col(dc.GetTextColor()),
	                   CSkinMgr::Get()->m_csFontMain, pt, style, right, top);
}

void RoundRectPath(GraphicsPath* p, const CRect& r, float rad)
{
	const float x = (float)r.left + 0.5f, y = (float)r.top + 0.5f;
	const float w = (float)r.Width() - 1.f, h = (float)r.Height() - 1.f;
	if (w <= 0.f || h <= 0.f) return;
	float d = rad * 2.f;
	if (d > w) d = w;
	if (d > h) d = h;
	p->AddArc(x, y, d, d, 180.f, 90.f);
	p->AddArc(x + w - d, y, d, d, 270.f, 90.f);
	p->AddArc(x + w - d, y + h - d, d, d, 0.f, 90.f);
	p->AddArc(x, y + h - d, d, d, 90.f, 90.f);
	p->CloseFigure();
}

void Card(Graphics& g, const CRect& r, float rad, Color fill, Color border)
{
	GraphicsPath p;
	RoundRectPath(&p, r, rad);
	SolidBrush b(fill);
	g.FillPath(&b, &p);
	Pen pen(border, 1.f);
	g.DrawPath(&pen, &p);
}

} 

BEGIN_MESSAGE_MAP(CCompareSetupDlg, CDialogEx)
	ON_WM_PAINT()
	ON_WM_ERASEBKGND()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_WM_NCHITTEST()
	ON_MESSAGE(WM_COMPARE_AI_DONE, OnAiDone)
	ON_MESSAGE(WM_COMPARE_AI_PROGRESS, OnAiProgress)
END_MESSAGE_MAP()

CCompareSetupDlg::CCompareSetupDlg(const CString& currentDocPath, CWnd* parent)
	: CDialogEx(IDD_COMPARE_SETUP, parent)
{
	m_csOldPath = currentDocPath;
	m_bCheck[0] = FALSE;
	m_bCheck[1] = FALSE;
	m_bCheck[2] = FALSE;
	m_bCheck[3] = TRUE;   
}

BOOL CCompareSetupDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	theApp.EnableWindowRoundedCorners(GetSafeHwnd(), DWMWCP_ROUND_A);

	
	ModifyStyle(WS_CAPTION | WS_SYSMENU, WS_BORDER | WS_SYSMENU);
	ModifyStyleEx(WS_EX_DLGMODALFRAME, 0);

	m_fTitle.CreateFont(-16, 0, 0, 0, FW_SEMIBOLD, 0, 0, 0, DEFAULT_CHARSET,
		OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH, L"Segoe UI");
	m_fBold.CreateFont(-13, 0, 0, 0, FW_SEMIBOLD, 0, 0, 0, DEFAULT_CHARSET,
		OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH, L"Segoe UI");
	m_fBody.CreateFont(-12, 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET,
		OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH, L"Segoe UI");
	m_fSmall.CreateFont(-11, 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET,
		OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH, L"Segoe UI");
	m_fTiny.CreateFont(-10, 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET,
		OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH, L"Segoe UI");

	SetWindowText(S(IDS_CMP_TITLE));
#ifdef _DEBUG
	
	CString csEnv;
	if (csEnv.GetEnvironmentVariable(L"ARKOPDF_COMPARE_OLD")) m_csOldPath = csEnv;
	if (csEnv.GetEnvironmentVariable(L"ARKOPDF_COMPARE_NEW")) m_csNewPath = csEnv;
	if (csEnv.GetEnvironmentVariable(L"ARKOPDF_COMPARE_AI")) m_nMode = 1;
#endif
	RefreshDocMeta();
	ResizeToContent();
	return TRUE;
}

void CCompareSetupDlg::RefreshDocMeta()
{
	auto meta = [](const CString& path, UINT which) -> CString {
		if (path.IsEmpty()) return S(which);
		CString cs;
		int pages = 0;
		IPDF_Document* doc = PDSDK_NewDocument();
		if (doc) {
			if (doc->Open(path) == PDF_OPEN_ERROR_SUCCESS) pages = doc->GetPageCount();
			PDSDK_ReleaseDocument(doc);
		}
		CString csPages;
		csPages.Format(S(IDS_CMP_PAGES_FMT), pages);
		CFileStatus st;
		CString csSize;
		if (CFile::GetStatus(path, st)) {
			if (st.m_size > 1024 * 1024) csSize.Format(L"%.1f MB", st.m_size / 1048576.0);
			else if (st.m_size >= 1024) csSize.Format(L"%d KB", (int)(st.m_size / 1024));
			else csSize.Format(L"%d B", (int)st.m_size);
		}
		cs.Format(L"%s · %s", (LPCTSTR)csPages, (LPCTSTR)csSize);
		CString head = S(which);
		return head + L" · " + cs;
	};
	m_csOldMeta = meta(m_csOldPath, IDS_CMP_OLD_DOC);
	m_csNewMeta = meta(m_csNewPath, IDS_CMP_NEW_DOC);
}

void CCompareSetupDlg::ResizeToContent()
{
	CRect rcClient, rcWnd;
	GetClientRect(&rcClient);
	GetWindowRect(&rcWnd);
	const int frameH = rcWnd.Height() - rcClient.Height();
	const int frameW = rcWnd.Width() - rcClient.Width();

	int h = 62;                        
	h += 26 + 58 + 10 + 58;            
	h += 22 + 96;                      
	h += 22 + 34 * 2 + 22;             
	if (m_nMode == 1) h += 22 + 66 + 44;   
	h += 68;                           
	m_nContentH = h;
	SetWindowPos(NULL, 0, 0, rcClient.Width() + frameW, h + frameH,
		SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
}

void CCompareSetupDlg::Layout(CDC& dc)
{
	CRect rc;
	GetClientRect(&rc);
	const int W = rc.Width();
	const int pad = 24;
	const int right = W - pad;

	m_rcClose.SetRect(rc.right - 36, 10, rc.right - 10, 36);

	int y = 62;
	
	y += 26;
	m_rcOldRow.SetRect(pad, y, right, y + 58);
	y += 58 + 10;
	m_rcNewRow.SetRect(pad, y, right, y + 58);
	m_rcPickOld.SetRect(m_rcOldRow.right - 76, m_rcOldRow.top + 15, m_rcOldRow.right - 12, m_rcOldRow.top + 43);
	m_rcPickNew.SetRect(m_rcNewRow.right - 76, m_rcNewRow.top + 15, m_rcNewRow.right - 12, m_rcNewRow.top + 43);
	m_rcSwap.SetRect(right - 30, m_rcOldRow.bottom + 2, right - 8, m_rcOldRow.bottom + 24);
	y += 58;

	
	y += 22;
	const int cardW = (right - pad - 10) / 2;
	m_rcModeBasic.SetRect(pad, y, pad + cardW, y + 96);
	m_rcModeAI.SetRect(pad + cardW + 10, y, right, y + 96);
	y += 96;

	
	y += 22;
	const int colW = (right - pad - 16) / 2;
	m_rcFilter[0].SetRect(pad, y, pad + colW, y + 34);
	m_rcFilter[1].SetRect(pad + colW + 16, y, right, y + 34);
	m_rcFilter[2].SetRect(pad, y + 34, pad + colW, y + 68);
	m_rcFilter[3].SetRect(pad + colW + 16, y + 34, right, y + 68);
	y += 68 + 22;

	
	if (m_nMode == 1) {
		y += 22;
		m_rcAiBuiltin.SetRect(pad, y, pad + cardW, y + 66);
		m_rcAiCustom.SetRect(pad + cardW + 10, y, right, y + 66);
		y += 66 + 44;
	}
	else {
		m_rcAiBuiltin.SetRectEmpty();
		m_rcAiCustom.SetRectEmpty();
	}

	
	const int footY = rc.Height() - 56;
	m_rcStart.SetRect(right - 100, footY, right, footY + 34);
	m_rcCancel.SetRect(right - 100 - 8 - 76, footY, right - 100 - 8, footY + 34);
}

void CCompareSetupDlg::DrawDocRow(Graphics& g, CDC& dc, const CRect& rc, BOOL bOld)
{
	Card(g, rc, 8.f, Col(C_CARD_BG), Col(C_BORDER));

	CRect rcBadge(rc.left + 12, rc.top + 12, rc.left + 46, rc.top + 46);
	Card(g, rcBadge, 7.f, Col(C_BADGE), Col(C_BADGE));
	dc.SelectObject(&m_fTiny);
	dc.SetTextColor(C_ACCENT);
	DTextDC(dc, g, L"PDF", rcBadge, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);

	const CString csPath = bOld ? m_csOldPath : m_csNewPath;
	CString csName = csPath;
	int pos = csName.ReverseFind(L'\\');
	if (pos < 0) pos = csName.ReverseFind(L'/');
	if (pos >= 0) csName = csName.Mid(pos + 1);
	if (csName.IsEmpty()) csName = S(bOld ? IDS_CMP_OLD_DOC : IDS_CMP_NEW_DOC);

	dc.SelectObject(&m_fBold);
	dc.SetTextColor(C_TXT);
	CRect rcName(rcBadge.right + 10, rc.top + 9, rc.right - 90, rc.top + 30);
	DTextDC(dc, g, csName, rcName, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);

	dc.SelectObject(&m_fSmall);
	dc.SetTextColor(C_MUTED);
	CRect rcMeta(rcBadge.right + 10, rc.top + 30, rc.right - 90, rc.top + 50);
	DTextDC(dc, g, bOld ? m_csOldMeta : m_csNewMeta, rcMeta,
		DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);

	
	CRect rcBtn = bOld ? m_rcPickOld : m_rcPickNew;
	const int nHov = bOld ? 200 : 300;
	Card(g, rcBtn, 6.f, Col(m_nHover == nHov ? C_PILL_BG : C_CARD_BG), Col(C_BORDER));
	dc.SetTextColor(C_TXT);
	DTextDC(dc, g, S(IDS_CMP_CHANGE), rcBtn, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
}

void CCompareSetupDlg::DrawModeCards(Graphics& g, CDC& dc)
{
	auto draw = [&](const CRect& rc, BOOL bAi, BOOL bSel) {
		const bool bHover = (m_nHover == (bAi ? 501 : 500)) && !bSel;
		Card(g, rc, 10.f, Col(bSel ? C_ACCENT_W : (bHover ? C_PILL_BG : C_CARD_BG)),
			Col(bSel ? C_ACCENT_M : (bHover ? C_ACCENT_M : C_BORDER), 255));

		dc.SelectObject(&m_fBold);
		dc.SetTextColor(C_TXT);
		CRect rcTitle(rc.left + 14, rc.top + 10, rc.right - 14, rc.top + 32);
		DTextDC(dc, g, S(bAi ? IDS_CMP_MODE_AI_T : IDS_CMP_MODE_BASIC_T), rcTitle,
			DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
		CSize sz = dc.GetTextExtent(S(bAi ? IDS_CMP_MODE_AI_T : IDS_CMP_MODE_BASIC_T));

		
		CString csPill = S(bAi ? IDS_CMP_ONLINE : IDS_CMP_LOCAL);
		dc.SelectObject(&m_fTiny);
		CSize psz = dc.GetTextExtent(csPill);
		CRect rcPill(rcTitle.left + sz.cx + 8, rc.top + 12,
			rcTitle.left + sz.cx + 8 + psz.cx + 14, rc.top + 28);
		Card(g, rcPill, 8.f, Col(bAi ? C_ACCENT_W : C_PILL_BG),
			Col(bAi ? C_ACCENT_M : C_PILL_BG));
		dc.SetTextColor(bAi ? C_ACCENT : C_PILL_T);
		DTextDC(dc, g, csPill, rcPill, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);

		dc.SelectObject(&m_fSmall);
		dc.SetTextColor(C_MUTED);
		CRect rcDesc(rc.left + 14, rc.top + 36, rc.right - 14, rc.top + 36 + 34);
		DTextDC(dc, g, S(bAi ? IDS_CMP_MODE_AI_D : IDS_CMP_MODE_BASIC_D), rcDesc,
			DT_LEFT | DT_WORDBREAK | DT_NOPREFIX);

		dc.SelectObject(&m_fTiny);
		dc.SetTextColor(C_FAINT);
		CRect rcMeta(rc.left + 14, rc.bottom - 26, rc.right - 14, rc.bottom - 8);
		DTextDC(dc, g, S(bAi ? IDS_CMP_MODE_AI_M : IDS_CMP_MODE_BASIC_M), rcMeta,
			DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
	};
	draw(m_rcModeBasic, FALSE, m_nMode == 0);
	draw(m_rcModeAI, TRUE, m_nMode == 1);
}

void CCompareSetupDlg::OnPaint()
{
	CPaintDC paintDC(this);
	CRect rc;
	GetClientRect(&rc);

	
	CDC dc;
	dc.CreateCompatibleDC(&paintDC);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(&paintDC, rc.Width(), rc.Height());
	CBitmap* pOldBmp = dc.SelectObject(&memBmp);
	dc.FillSolidRect(rc, C_DLG_BG);
	dc.SetBkMode(TRANSPARENT);

	Layout(dc);

	Graphics g(dc.GetSafeHdc());
	g.SetSmoothingMode(SmoothingModeAntiAlias);
	g.SetTextRenderingHint(TextRenderingHintClearTypeGridFit);
	
	CRect rcIcon(24, 16, 54, 46);
	Card(g, rcIcon, 8.f, Col(C_ACCENT), Col(C_ACCENT));
	dc.SelectObject(&m_fBold);
	dc.SetTextColor(RGB(255, 255, 255));
	DTextDC(dc, g, L"A", rcIcon, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
	dc.SelectObject(&m_fTitle);
	dc.SetTextColor(C_TXT);
	DTextDC(dc, g, S(IDS_CMP_TITLE), CRect(64, 16, rc.right - 60, 46),
		DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
	g_DrawDlgCloseButton(g, m_rcClose, m_nHover == 100);

	
	dc.SelectObject(&m_fSmall);
	dc.SetTextColor(C_MUTED);
	CRect rcLabel(24, 62, rc.right - 24, 84);
	DTextDC(dc, g, S(IDS_CMP_SEC_DOCS), rcLabel, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
	DrawDocRow(g, dc, m_rcOldRow, TRUE);
	DrawDocRow(g, dc, m_rcNewRow, FALSE);

	
	Card(g, m_rcSwap, 11.f, Col(m_nHover == 400 ? C_PILL_BG : C_CARD_BG), Col(C_BORDER));
	dc.SelectObject(&m_fSmall);
	dc.SetTextColor(C_MUTED);
	DTextDC(dc, g, L"⇅", m_rcSwap, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);

	
	CRect rcModeLabel(24, m_rcModeBasic.top - 22, rc.right - 24, m_rcModeBasic.top - 2);
	dc.SelectObject(&m_fSmall);
	dc.SetTextColor(C_MUTED);
	DTextDC(dc, g, S(IDS_CMP_SEC_MODE), rcModeLabel, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
	dc.SelectObject(&m_fTiny);
	dc.SetTextColor(C_FAINT);
	CRect rcModeHint = rcModeLabel;
	DTextDC(dc, g, S(IDS_CMP_MODE_HINT), rcModeHint, DT_RIGHT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
	DrawModeCards(g, dc);

	
	CRect rcFilterLabel(24, m_rcFilter[0].top - 22, rc.right - 24, m_rcFilter[0].top - 2);
	dc.SelectObject(&m_fSmall);
	dc.SetTextColor(C_MUTED);
	DTextDC(dc, g, S(IDS_CMP_SEC_FILTER), rcFilterLabel, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);

	const UINT checks[4] = { IDS_CMP_IGN_CASE_T, IDS_CMP_IGN_SPACE_T, IDS_CMP_IGN_PUNCT_T, IDS_CMP_IGN_HF_T };
	for (int i = 0; i < 4; ++i) {
		CRect r = m_rcFilter[i];
		if (m_nHover == 600 + i)
			Card(g, r, 6.f, Col(C_PILL_BG), Col(C_PILL_BG));
		CRect rcBox(r.left, r.top + 9, r.left + 15, r.top + 24);
		if (m_bCheck[i]) {
			Card(g, rcBox, 4.f, Col(C_ACCENT), Col(C_ACCENT));
			dc.SelectObject(&m_fTiny);
			dc.SetTextColor(RGB(255, 255, 255));
			DTextDC(dc, g, L"✓", rcBox, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
		}
		else {
			Card(g, rcBox, 4.f, Col(C_CARD_BG), Col(C_BORDER));
		}
		dc.SelectObject(&m_fBody);
		dc.SetTextColor(C_TXT);
		CRect rcText(r.left + 24, r.top, r.right, r.bottom);
		DTextDC(dc, g, S(checks[i]), rcText, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
	}
	
	dc.SelectObject(&m_fTiny);
	dc.SetTextColor(C_FAINT);
	CRect rcNote(24, m_rcFilter[2].bottom + 2, rc.right - 24, m_rcFilter[2].bottom + 20);
	DTextDC(dc, g, S(IDS_CMP_HF_NOTE), rcNote, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);

	
	if (m_nMode == 1) {
		CRect rcAiLabel(24, m_rcAiBuiltin.top - 22, rc.right - 24, m_rcAiBuiltin.top - 2);
		dc.SelectObject(&m_fSmall);
		dc.SetTextColor(C_MUTED);
		DTextDC(dc, g, S(IDS_CMP_SEC_MODEL), rcAiLabel, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);

		auto drawAi = [&](const CRect& r, BOOL bCustom) {
			const bool bHover = bCustom && (m_nHover == 701);
			Card(g, r, 10.f, Col(!bCustom ? C_ACCENT_W : (bHover ? C_PILL_BG : C_CARD_BG)),
				Col(!bCustom ? C_ACCENT_M : (bHover ? C_ACCENT_M : C_BORDER)));
			dc.SelectObject(&m_fBold);
			dc.SetTextColor(C_TXT);
			CRect rcT(r.left + 14, r.top + 8, r.right - 14, r.top + 30);
			DTextDC(dc, g, S(bCustom ? IDS_CMP_AI_CUSTOM_T : IDS_CMP_AI_BUILTIN_T), rcT,
				DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
			dc.SelectObject(&m_fTiny);
			dc.SetTextColor(C_MUTED);
			CRect rcD(r.left + 14, r.top + 30, r.right - 14, r.bottom - 6);
			DTextDC(dc, g, S(bCustom ? IDS_CMP_AI_CUSTOM_D : IDS_CMP_AI_BUILTIN_D), rcD,
				DT_LEFT | DT_WORDBREAK | DT_NOPREFIX);
		};
		drawAi(m_rcAiBuiltin, FALSE);
		drawAi(m_rcAiCustom, TRUE);

		dc.SelectObject(&m_fTiny);
		dc.SetTextColor(C_MUTED);
		CRect rcPriv(24, m_rcAiBuiltin.bottom + 8, rc.right - 24, m_rcAiBuiltin.bottom + 42);
		DTextDC(dc, g, S(IDS_CMP_PRIVACY), rcPriv, DT_LEFT | DT_WORDBREAK | DT_NOPREFIX);
	}

	
	const int footY = rc.Height() - 56;
	dc.FillSolidRect(0, footY - 12, rc.Width(), 1, C_SEP);
	dc.SelectObject(&m_fSmall);
	dc.SetTextColor(C_FAINT);
	CRect rcHint(24, footY, m_rcCancel.left - 16, footY + 34);
	DTextDC(dc, g, m_nMode == 1 ? CString(L"") : S(IDS_CMP_FOOT_HINT), rcHint,
		DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);

	Card(g, m_rcCancel, 8.f, Col(m_nHover == 800 ? C_PILL_BG : C_CARD_BG), Col(C_BORDER));
	dc.SelectObject(&m_fBody);
	dc.SetTextColor(C_TXT);
	DTextDC(dc, g, S(IDS_CMP_CANCEL_T), m_rcCancel, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);

	const COLORREF clrStart = m_bAiPending ? C_ACCENT_M
		: (m_nHover == 900 ? C_ACCENT : C_ACCENT);
	Card(g, m_rcStart, 8.f, Col(clrStart), Col(clrStart));
	dc.SetTextColor(RGB(255, 255, 255));
	CString csStart = m_bAiPending ? S(IDS_CMP_AI_RUNNING) : S(IDS_CMP_START_T);
	if (m_bAiPending && m_nAiTotal > 0) {
		CString csP;
		csP.Format(L" %d/%d", m_nAiDone, m_nAiTotal);
		csStart += csP;
	}
	DTextDC(dc, g, csStart, m_rcStart, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);

	paintDC.BitBlt(0, 0, rc.Width(), rc.Height(), &dc, 0, 0, SRCCOPY);
	dc.SelectObject(pOldBmp);
	memBmp.DeleteObject();

	{
		CDC* pWinDC = GetWindowDC();
		if (pWinDC) {
			g_DrawDlgBorder(this, pWinDC);
			ReleaseDC(pWinDC);
		}
	}
}

BOOL CCompareSetupDlg::OnEraseBkgnd(CDC*)
{
	return TRUE;
}

void CCompareSetupDlg::HitTest(CPoint pt, int* action, int* arg) const
{
	*action = 0;
	*arg = 0;
	if (m_rcClose.PtInRect(pt)) { *action = 1; return; }
	if (m_rcPickOld.PtInRect(pt)) { *action = 2; return; }
	if (m_rcPickNew.PtInRect(pt)) { *action = 3; return; }
	if (m_rcSwap.PtInRect(pt)) { *action = 4; return; }
	if (m_rcModeBasic.PtInRect(pt)) { *action = 5; *arg = 0; return; }
	if (m_rcModeAI.PtInRect(pt)) { *action = 5; *arg = 1; return; }
	for (int i = 0; i < 4; ++i) {
		if (m_rcFilter[i].PtInRect(pt)) { *action = 6; *arg = i; return; }
	}
	if (m_nMode == 1) {
		if (m_rcAiBuiltin.PtInRect(pt)) { *action = 7; *arg = 0; return; }
		if (m_rcAiCustom.PtInRect(pt)) { *action = 7; *arg = 1; return; }
	}
	if (m_rcCancel.PtInRect(pt)) { *action = 8; return; }
	if (m_rcStart.PtInRect(pt)) { *action = 9; return; }
}

void CCompareSetupDlg::OnLButtonUp(UINT nFlags, CPoint point)
{
	if (m_bAiPending) {
		
		
		if (m_rcCancel.PtInRect(point) || m_rcClose.PtInRect(point)) {
			OnCancel();
		}
		CDialogEx::OnLButtonUp(nFlags, point);
		return;
	}

	int action = 0, arg = 0;
	HitTest(point, &action, &arg);
	switch (action) {
	case 1:
		OnCancel();
		break;
	case 2:
		PickDoc(TRUE);
		break;
	case 3:
		PickDoc(FALSE);
		break;
	case 4: {
		CString cs = m_csOldPath;
		m_csOldPath = m_csNewPath;
		m_csNewPath = cs;
		RefreshDocMeta();
		Invalidate();
		break;
	}
	case 5:
		if (m_nMode != arg) {
			m_nMode = arg;
			ResizeToContent();
			Invalidate();
		}
		break;
	case 6:
		m_bCheck[arg] = !m_bCheck[arg];
		Invalidate();
		break;
	case 7:
		m_bCustomModel = (arg == 1);
		Invalidate();
		break;
	case 8:
		OnCancel();
		break;
	case 9:
		StartCompare();
		break;
	default:
		break;
	}
	CDialogEx::OnLButtonUp(nFlags, point);
}

void CCompareSetupDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	int action = 0, arg = 0;
	HitTest(point, &action, &arg);
	const int h = action * 100 + arg;
	if (h != m_nHover) {
		m_nHover = h;
		Invalidate();
	}
	CDialogEx::OnMouseMove(nFlags, point);
}

LRESULT CCompareSetupDlg::OnNcHitTest(CPoint point)
{
	CPoint c = point;
	ScreenToClient(&c);
	if (c.y < 56 && !m_rcClose.PtInRect(c))
		return HTCAPTION;
	return CDialogEx::OnNcHitTest(point);
}

void CCompareSetupDlg::PickDoc(BOOL bOld)
{
	CString csFilter = L"PDF (*.pdf)|*.pdf||";
	CFileDialog dlg(TRUE, L"pdf", NULL, OFN_FILEMUSTEXIST | OFN_HIDEREADONLY,
		csFilter, this);
	if (dlg.DoModal() != IDOK) return;
	if (bOld) m_csOldPath = dlg.GetPathName();
	else m_csNewPath = dlg.GetPathName();
	RefreshDocMeta();
	Invalidate();
}

void CCompareSetupDlg::StartCompare()
{
	if (m_csOldPath.IsEmpty() || m_csNewPath.IsEmpty()) {
		AfxMessageBox(S(IDS_CMP_ERR_INPUT), MB_OK | MB_ICONWARNING);
		return;
	}
	if (m_csOldPath.CompareNoCase(m_csNewPath) == 0) {
		AfxMessageBox(S(IDS_CMP_SAME_DOC), MB_OK | MB_ICONWARNING);
		return;
	}

	m_opt.ignoreCase = m_bCheck[0] ? true : false;
	m_opt.ignoreWhitespace = m_bCheck[1] ? true : false;
	m_opt.ignorePunctuation = m_bCheck[2] ? true : false;
	m_opt.ignoreHeaderFooter = m_bCheck[3] ? true : false;

	if (m_nMode != 1) {
		CDialogEx::OnOK();
		return;
	}

	
	m_ai = compare::AiCompareResult();   
	m_nAiDone = 0;
	m_nAiTotal = 0;
	if (!compare::StartAiCompare(GetSafeHwnd(), m_csOldPath, m_csNewPath)) {
		AfxMessageBox(S(IDS_CMP_AI_FAILED), MB_OK | MB_ICONWARNING);
		return;
	}
	m_bAiPending = TRUE;
	Invalidate();
}

void CCompareSetupDlg::OnOK()
{
	StartCompare();
}

void CCompareSetupDlg::OnCancel()
{
	
	if (m_bAiPending) {
		compare::CancelAiCompare(GetSafeHwnd());
		m_bAiPending = FALSE;
	}
	CDialogEx::OnCancel();
}

LRESULT CCompareSetupDlg::OnAiProgress(WPARAM wParam, LPARAM lParam)
{
	m_nAiDone = (int)wParam;
	m_nAiTotal = (int)lParam;
	if (m_bAiPending) {
		InvalidateRect(m_rcStart, FALSE);
		UpdateWindow();
	}
	return 0;
}

LRESULT CCompareSetupDlg::OnAiDone(WPARAM , LPARAM lParam)
{
	compare::TakeAiCompareResult(lParam, &m_ai);
	m_bAiPending = FALSE;
	m_nAiDone = m_nAiTotal = 0;
	if (m_ai.cancelled) {
		Invalidate();
		return 0;
	}
	if (!m_ai.ok) {
		Invalidate();
		if (!m_ai.error.IsEmpty()) AfxMessageBox(m_ai.error, MB_OK | MB_ICONWARNING);
		return 0;
	}
	CDialogEx::OnOK();
	return 0;
}
