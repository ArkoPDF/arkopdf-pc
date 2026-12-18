


#include "pch.h"
#include "AmindPDF.h"
#include "afxdialogex.h"
#include "Amd_Language.h"
#include "resource.h"
#include "SkinMgr/SkinMgr.h"
#include "ocr_local/DoubleLayerDlg.h"
#include "ocr_local/LangCap.h"
#include "ocr_local/LocalOcr.h"
#include "ocr_local/WinOcrEngine.h"

#include <gdiplus.h>
#include <shellapi.h>
#include <afxdlgs.h>
#include <shlobj.h>

#include <vector>

using namespace Gdiplus;

namespace {

static CString GetDocsDir()
{
	wchar_t path[MAX_PATH] = {};
	if (SUCCEEDED(::SHGetFolderPathW(NULL, CSIDL_PERSONAL | CSIDL_FLAG_CREATE, NULL, 0, path)))
		return CString(path);
	return CString();
}

#define WM_DL_PROGRESS (WM_USER + 211)
#define WM_DL_LANG_PICKED (WM_USER + 213)

#define C_BORDER (CSkinMgr::Get()->m_clrDlgBlockBorder.ToCOLORREF())
#define C_ACCENT (CSkinMgr::Get()->m_clrDlgBtnOk.ToCOLORREF())
#define C_PILL_BG (CSkinMgr::Get()->m_clrDlgEditBgCold.ToCOLORREF())
#define C_CARD (CSkinMgr::Get()->m_clrDlgEditBg.ToCOLORREF())

const UINT IDC_DL_LANG_AREA2 = IDC_DL_LANG_AREA;
const UINT IDC_DL_LANG_CMB2 = IDC_DL_LANG_CMB;

CString DlStr(STRID nId)
{
	return CAmdEdt_LanguageMgr::LoadString("AmindPDF", nId);
}

Color Col(COLORREF c, BYTE a = 255)
{
	return Color(a, GetRValue(c), GetGValue(c), GetBValue(c));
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

void DText(Graphics& g, const CString& s, const CRect& rc, Color clr,
           float pt = 9.f, int style = FontStyleRegular,
           BOOL hcenter = FALSE, BOOL ellipsis = FALSE, BOOL single = TRUE)
{
	RectF rf((REAL)rc.left, (REAL)rc.top, (REAL)rc.Width(), (REAL)rc.Height());
	CSkinMgr::DrawText(g, s, rf, hcenter, ellipsis, single, clr,
	                   CSkinMgr::Get()->m_csFontMain, pt, style);
}

} 

IMPLEMENT_DYNAMIC(CDoubleLayerDlg, CDialogEx)

BEGIN_MESSAGE_MAP(CDoubleLayerDlg, CDialogEx)
	ON_WM_PAINT()
	ON_WM_ERASEBKGND()
	ON_WM_CTLCOLOR()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_WM_NCHITTEST()
	ON_WM_TIMER()
	ON_MESSAGE(WM_DL_DONE, OnDone)
	ON_MESSAGE(WM_DL_PROGRESS, OnProgress)
	ON_MESSAGE(WM_DL_LANG_PICKED, OnLangPicked)
	ON_MESSAGE(WM_DL_INSTALL_DONE, OnInstallDone)
	ON_MESSAGE(UMSG_COMBO_SEL_CHANGE, OnComboSelChange)
	ON_CONTROL(EN_SETFOCUS, IDC_DL_RANGE, OnRangeFocus)
	ON_CONTROL(EN_KILLFOCUS, IDC_DL_RANGE, OnRangeKillFocus)
END_MESSAGE_MAP()

void CDlProgress::SetCurPos(float pos)
{
	const int pct = (m_max > 0.f) ? (int)(pos * 100.f / m_max + 0.5f) : 0;
	m_dlg->SetProgress(pct);
}

CDoubleLayerDlg::CDoubleLayerDlg(CWnd* pParent)
	: CDialogEx(IDD_OCRPROGRESS, pParent)
{
}

CDoubleLayerDlg::~CDoubleLayerDlg()
{
}

void CDoubleLayerDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BOOL CDoubleLayerDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	const UINT ids[] = { IDC_PROGRESS1, IDC_STATIC_PROMPT, IDC_STATIC_PROGNUM, IDC_BUTTON_OPEN, IDCANCEL };
	for (int i = 0; i < _countof(ids); ++i)
		if (CWnd* p = GetDlgItem(ids[i])) p->ShowWindow(SW_HIDE);

	m_fTitle.CreateFont(-16, 0, 0, 0, FW_SEMIBOLD, 0, 0, 0, DEFAULT_CHARSET,
		OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH, (LPCWSTR)CSkinMgr::Get()->m_csFontMain);
	m_fBold.CreateFont(-13, 0, 0, 0, FW_SEMIBOLD, 0, 0, 0, DEFAULT_CHARSET,
		OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH, (LPCWSTR)CSkinMgr::Get()->m_csFontMain);
	m_fBody.CreateFont(-12, 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET,
		OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH, (LPCWSTR)CSkinMgr::Get()->m_csFontMain);
	m_fSmall.CreateFont(-11, 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET,
		OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH, (LPCWSTR)CSkinMgr::Get()->m_csFontMain);
	m_fTiny.CreateFont(-10, 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET,
		OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH, (LPCWSTR)CSkinMgr::Get()->m_csFontMain);

	SetWindowText(DlStr(IDS_DL_TITLE));
	theApp.EnableWindowRoundedCorners(GetSafeHwnd(), DWMWCP_ROUND_A);
	ModifyStyle(0, WS_CLIPCHILDREN);
	ModifyStyle(WS_CAPTION | WS_SYSMENU, WS_BORDER | WS_SYSMENU);
	ModifyStyleEx(WS_EX_DLGMODALFRAME, 0);
	SetWindowPos(NULL, 0, 0, 472, 382, SWP_NOMOVE | SWP_NOZORDER | SWP_FRAMECHANGED);

	CString csName = m_csFile;
	const int nSlash = csName.ReverseFind(L'\\');
	if (nSlash >= 0) csName = csName.Mid(nSlash + 1);
	m_csFileName = csName;

	CFileStatus st;
	if (CFile::GetStatus(m_csFile, st))
		m_csFileMeta.Format(L"%.1f MB · %s", (double)st.m_size / (1024.0 * 1024.0),
		                    (LPCWSTR)DlStr(IDS_OCR_FILE_META_PLAIN));
	else
		m_csFileMeta = DlStr(IDS_OCR_FILE_META_PLAIN);

	m_csDest = BuildDestPath();

	Layout();
	BuildControls();

	
	
	m_state = StSettings;
	return TRUE;
}

void CDoubleLayerDlg::BuildControls()
{
	
	CRect rcEdit = m_rcRange;
	rcEdit.DeflateRect(5, 4);
	m_edtRange.Create(WS_CHILD | WS_VISIBLE | ES_AUTOHSCROLL | ES_LEFT,
	                  rcEdit, this, IDC_DL_RANGE);
	m_edtRange.SetFont(GetFont());
	m_bRangeCue = TRUE;
	m_edtRange.SetWindowText(DlStr(IDS_DL_RANGE_ALL));
}

void CDoubleLayerDlg::FillLangCombo(const CString& csSelectTag)
{
	m_bFillingCombos = TRUE;
	CString csPrevTag;
	if (m_nLangSel > 0 && m_nLangSel < m_arrLangTags.GetSize())
		csPrevTag = m_arrLangTags[m_nLangSel];

	m_cmbLang.SetCurSel(-1);
	m_cmbLang.Clear();
	m_arrLangTags.RemoveAll();
	m_arrLangInstalled.RemoveAll();

	m_arrLangTags.Add(CString());
	m_arrLangInstalled.Add(TRUE);
	m_cmbLang.AddString(DlStr(IDS_OCR_LANG_AUTO));

	std::vector<ocr::OcrLangOption> langs;
	ocr::ListOcrLangOptions(langs);
	for (size_t i = 0; i < langs.size(); ++i) {
		CString csName = langs[i].csName;
		if (langs[i].bInstalled)
			csName += DlStr(IDS_OCR_LANG_LOCAL);
		m_cmbLang.AddString(csName);
		m_arrLangTags.Add(langs[i].csTag);
		m_arrLangInstalled.Add(langs[i].bInstalled ? TRUE : FALSE);
	}

	CString csWant = csSelectTag.IsEmpty() ? csPrevTag : csSelectTag;
	int nSel = 0;
	if (!csWant.IsEmpty()) {
		for (int i = 1; i < m_arrLangTags.GetSize(); ++i) {
			if (m_arrLangTags[i].CompareNoCase(csWant) == 0) { nSel = i; break; }
		}
	}
	m_cmbLang.SetCurSel(nSel);
	m_nLangSel = nSel;
	m_bFillingCombos = FALSE;
}

void CDoubleLayerDlg::SyncControlVisibility()
{
	const BOOL bShow = (m_state == StSettings) ? TRUE : FALSE;
	if (m_edtRange.GetSafeHwnd()) m_edtRange.ShowWindow(bShow ? SW_SHOW : SW_HIDE);
}

CString CDoubleLayerDlg::BuildDestPath() const
{
	const int nPos = m_csFile.ReverseFind(L'\\');
	const int nDot = m_csFile.ReverseFind(L'.');
	if (nPos <= 0 || nDot <= nPos)
		return CString();
	const CString csBase = m_csFile.Mid(nPos + 1, nDot - nPos - 1);
	
	CString csSuffix;
	csSuffix.Format(L"_%s.pdf", (LPCWSTR)DlStr(IDS_DL_SUFFIX));
	
	const CString csDocs = GetDocsDir();
	if (!csDocs.IsEmpty())
		return csDocs + L"\\" + csBase + csSuffix;
	return m_csFile.Left(nPos + 1) + csBase + csSuffix;
}

CString CDoubleLayerDlg::ReadPageRange() const
{
	if (m_bRangeCue)
		return CString();
	CString s;
	if (m_edtRange.GetSafeHwnd())
		m_edtRange.GetWindowText(s);
	s.Trim();
	if (s == DlStr(IDS_DL_RANGE_ALL))
		return CString();
	return s;
}

void CDoubleLayerDlg::Layout()
{
	CRect rc;
	GetClientRect(&rc);
	const int W = rc.Width();
	const int pad = 24;
	const int right = W - pad;

	m_rcClose.SetRect(rc.right - 36, 10, rc.right - 10, 36);
	m_rcFile.SetRect(pad, 62, right, 122);

	m_rcRange.SetRect(96, 194, right, 226);
	m_rcOut.SetRect(96, 260, 356, 284);
	m_rcChange.SetRect(364, 258, right, 286);

	m_rcStart.SetRect(right - 86, 330, right, 362);
	m_rcCancel.SetRect(right - 86 - 8 - 76, 330, right - 86 - 8, 362);
	m_rcBatch.SetRect(pad, 329, pad + 90, 365);

	m_rcOpenFile.SetRect(right - 86, 330, right, 362);
	m_rcOpenFolder.SetRect(pad, 330, pad + 110, 362);
	m_rcLangSet.SetRect(pad, 330, pad + 130, 362);
}

void CDoubleLayerDlg::OnPaint()
{
	CPaintDC dc(this);
	SyncControlVisibility();

	CRect rc;
	GetClientRect(&rc);
	CDC mem;
	mem.CreateCompatibleDC(&dc);
	CBitmap bmp;
	bmp.CreateCompatibleBitmap(&dc, rc.Width(), rc.Height());
	CBitmap* pOld = mem.SelectObject(&bmp);

	mem.SetBkMode(TRANSPARENT);

	Graphics g(mem.GetSafeHdc());
	g.SetSmoothingMode(SmoothingModeAntiAlias);
	g.SetTextRenderingHint(TextRenderingHintClearTypeGridFit);
	g.SetPixelOffsetMode(PixelOffsetModeHalf);
	CSkinMgr::FilleRect(g, rc, CSkinMgr::Get()->m_clrDlgBg, FALSE);

	Layout();
	PaintHeader(mem);

	if (m_state == StSettings) PaintSettings(mem);
	else if (m_state == StInstalling) PaintInstalling(mem);
	else if (m_state == StRunning) PaintRunning(mem);
	else if (m_state == StDone) PaintDone(mem);
	else PaintUnavailable(mem);

	dc.BitBlt(0, 0, rc.Width(), rc.Height(), &mem, 0, 0, SRCCOPY);
	mem.SelectObject(pOld);
	bmp.DeleteObject();
	mem.DeleteDC();

	CDC* pWinDC = GetWindowDC();
	if (pWinDC) {
		g_DrawDlgBorder(this, pWinDC);
		ReleaseDC(pWinDC);
	}
}

BOOL CDoubleLayerDlg::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;
}

HBRUSH CDoubleLayerDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	if (nCtlColor == CTLCOLOR_EDIT) {
		CSkinMgr* p = CSkinMgr::Get();
		const bool bCue = m_bRangeCue && pWnd &&
		                 m_edtRange.GetSafeHwnd() && pWnd->GetSafeHwnd() == m_edtRange.GetSafeHwnd();
		pDC->SetTextColor(bCue ? p->m_clrMultiDlgNoFileTipText.ToCOLORREF()
		                       : p->m_clrDlgEditText.ToCOLORREF());
		pDC->SetBkColor(p->m_clrDlgEditBg.ToCOLORREF());
		return p->ApplyDlgField(pDC, pWnd->IsWindowEnabled());
	}
	return CDialogEx::OnCtlColor(pDC, pWnd, nCtlColor);
}

void CDoubleLayerDlg::OnRangeFocus()
{
	if (m_bRangeCue) {
		m_bRangeCue = FALSE;
		m_edtRange.SetWindowText(L"");
		m_edtRange.Invalidate();
	}
}

void CDoubleLayerDlg::OnRangeKillFocus()
{
	CString s;
	m_edtRange.GetWindowText(s);
	s.Trim();
	if (s.IsEmpty()) {
		m_bRangeCue = TRUE;
		m_edtRange.SetWindowText(DlStr(IDS_DL_RANGE_ALL));
		m_edtRange.Invalidate();
	}
}

void CDoubleLayerDlg::PaintHeader(CDC& dc)
{
	CRect rc;
	GetClientRect(&rc);
	Graphics g(dc.GetSafeHdc());
	g.SetSmoothingMode(SmoothingModeAntiAlias);
	g.SetTextRenderingHint(TextRenderingHintClearTypeGridFit);
	CSkinMgr* pSkin = CSkinMgr::Get();

	CRect rcIcon(24, 16, 54, 46);
	Card(g, rcIcon, 8.f, Col(C_ACCENT), Col(C_ACCENT));
	DText(g, L"A", rcIcon, Color(255, 255, 255, 255), 9.75f, FontStyleBold, TRUE);

	DText(g, DlStr(IDS_DL_TITLE), CRect(64, 16, rc.right - 60, 46), pSkin->m_clrText36, 12.f, FontStyleBold);

	g_DrawDlgCloseButton(g, m_rcClose, m_nHot == HotClose);
}

void CDoubleLayerDlg::PaintSettings(CDC& dc)
{
	Graphics g(dc.GetSafeHdc());
	g.SetSmoothingMode(SmoothingModeAntiAlias);
	g.SetTextRenderingHint(TextRenderingHintClearTypeGridFit);
	CSkinMgr* pSkin = CSkinMgr::Get();

	Card(g, m_rcFile, 8.f, Col(C_CARD), Col(C_BORDER));
	CRect rcBadge(m_rcFile.left + 12, m_rcFile.top + 11, m_rcFile.left + 56, m_rcFile.top + 49);
	Card(g, rcBadge, 7.f, Col(C_PILL_BG), Col(C_PILL_BG));
	DText(g, L"PDF", rcBadge, pSkin->m_clrDlgBtnOk, 7.5f, FontStyleRegular, TRUE);

	DText(g, m_csFileName,
	      CRect(rcBadge.right + 10, m_rcFile.top + 9, m_rcFile.right - 12, m_rcFile.top + 30),
	      pSkin->m_clrText61, 9.75f, FontStyleBold, FALSE, TRUE);
	DText(g, m_csFileMeta,
	      CRect(rcBadge.right + 10, m_rcFile.top + 30, m_rcFile.right - 12, m_rcFile.top + 50),
	      pSkin->m_clrText129, 8.25f, FontStyleRegular, FALSE, TRUE);

	const Color clrLabel = pSkin->m_clrText129;
	DText(g, DlStr(IDS_OCR_LABEL_OUTPUT), CRect(24, 264, 92, 286), clrLabel, 9.f);
	DText(g, DlStr(IDS_DL_LABEL_RANGE), CRect(24, 200, 92, 222), clrLabel, 9.f);

	
	DText(g, DlStr(IDS_DL_NOTE), CRect(24, 130, 446, 188), pSkin->m_clrText129, 7.5f,
	      FontStyleRegular, FALSE, FALSE, FALSE);
	DText(g, DlStr(IDS_DL_RANGE_HINT), CRect(96, 232, 446, 248), pSkin->m_clrText129, 7.5f,
	      FontStyleRegular, FALSE, TRUE);

	
	Card(g, m_rcRange, 6.f, Col(C_CARD), Col(C_BORDER));

	DText(g, m_csDest, m_rcOut, pSkin->m_clrText61, 8.25f, FontStyleRegular, FALSE, TRUE);

	Card(g, m_rcChange, 6.f, Col(m_nHot == HotChange ? C_PILL_BG : C_CARD), Col(C_BORDER));
	DText(g, DlStr(IDS_OCR_CHANGE), m_rcChange, pSkin->m_clrText129, 8.25f, FontStyleRegular, TRUE);

	Card(g, m_rcBatch, 6.f, Col(m_nHot == HotBatch ? C_PILL_BG : C_CARD), Col(C_BORDER));
	DText(g, DlStr(IDS_DL_BATCH_LINK), m_rcBatch, pSkin->m_clrText129, 8.25f, FontStyleRegular, TRUE);

	Card(g, m_rcCancel, 7.f, Col(m_nHot == HotCancel ? C_PILL_BG : C_CARD), Col(C_BORDER));
	DText(g, DlStr(IDS_OCR_CANCEL), m_rcCancel, pSkin->m_clrText61, 9.f, FontStyleRegular, TRUE);

	const COLORREF clrStart = (m_nHot == HotStart) ? CSkinMgr::Get()->m_clrDlgBtnOkHov.ToCOLORREF() : C_ACCENT;
	Card(g, m_rcStart, 7.f, Col(clrStart), Col(clrStart));
	DText(g, DlStr(IDS_DL_START), m_rcStart, Color(255, 255, 255, 255), 9.f, FontStyleRegular, TRUE);
}

void CDoubleLayerDlg::PaintInstalling(CDC& dc)
{
	Graphics g(dc.GetSafeHdc());
	g.SetSmoothingMode(SmoothingModeAntiAlias);
	g.SetTextRenderingHint(TextRenderingHintClearTypeGridFit);
	CSkinMgr* pSkin = CSkinMgr::Get();

	DText(g, m_bInstallCanceled ? DlStr(IDS_OCR_CANCELING) : DlStr(IDS_OCR_INSTALLING),
	      CRect(24, 96, 446, 124), pSkin->m_clrText36, 12.f, FontStyleBold);

	CString csSub;
	csSub.Format(DlStr(IDS_OCR_INSTALL_SUB), (LPCWSTR)m_csInstallName);
	DText(g, csSub, CRect(24, 126, 446, 146), pSkin->m_clrText129, 8.25f, FontStyleRegular, FALSE, TRUE);
	DText(g, DlStr(IDS_OCR_INSTALL_HINT), CRect(24, 150, 446, 168), pSkin->m_clrText129, 7.5f,
	      FontStyleRegular, FALSE, TRUE);

	CRect rcBar(24, 190, 446, 198);
	Card(g, rcBar, 4.f, Col(C_PILL_BG), Col(C_PILL_BG));
	const int nSeg = rcBar.Width() / 4;
	const int nSpan = rcBar.Width() - nSeg;
	CRect rcSeg(rcBar.left + nSpan * m_nMarquee / 100, rcBar.top,
	            rcBar.left + nSpan * m_nMarquee / 100 + nSeg, rcBar.bottom);
	Card(g, rcSeg, 4.f, Col(C_ACCENT), Col(C_ACCENT));

	Card(g, m_rcCancel, 7.f, Col(m_nHot == HotCancel ? C_PILL_BG : C_CARD), Col(C_BORDER));
	DText(g, DlStr(IDS_OCR_CANCEL), m_rcCancel, pSkin->m_clrText61, 9.f, FontStyleRegular, TRUE);
}

void CDoubleLayerDlg::PaintRunning(CDC& dc)
{
	Graphics g(dc.GetSafeHdc());
	g.SetSmoothingMode(SmoothingModeAntiAlias);
	g.SetTextRenderingHint(TextRenderingHintClearTypeGridFit);
	CSkinMgr* pSkin = CSkinMgr::Get();

	DText(g, DlStr(IDS_DL_RUNNING), CRect(24, 96, 446, 124), pSkin->m_clrText36, 12.f, FontStyleBold);

	CString csSub;
	csSub.Format(L"%s · %d%%", (LPCWSTR)m_csFileName, m_nProgress);
	DText(g, csSub, CRect(24, 126, 446, 146), pSkin->m_clrText129, 8.25f, FontStyleRegular, FALSE, TRUE);

	CRect rcBar(24, 156, 446, 164);
	Card(g, rcBar, 4.f, Col(C_PILL_BG), Col(C_PILL_BG));
	if (m_nProgress > 0) {
		CRect rcFill = rcBar;
		rcFill.right = rcBar.left + rcBar.Width() * m_nProgress / 100;
		if (rcFill.right > rcFill.left)
			Card(g, rcFill, 4.f, Col(C_ACCENT), Col(C_ACCENT));
	}

	Card(g, m_rcCancel, 7.f, Col(m_nHot == HotCancel ? C_PILL_BG : C_CARD), Col(C_BORDER));
	DText(g, DlStr(IDS_OCR_CANCEL), m_rcCancel, pSkin->m_clrText61, 9.f, FontStyleRegular, TRUE);
}

void CDoubleLayerDlg::PaintDone(CDC& dc)
{
	Graphics g(dc.GetSafeHdc());
	g.SetSmoothingMode(SmoothingModeAntiAlias);
	g.SetTextRenderingHint(TextRenderingHintClearTypeGridFit);
	CSkinMgr* pSkin = CSkinMgr::Get();

	CRect rc;
	GetClientRect(&rc);
	const float cx = rc.Width() / 2.f;
	const float cy = 108.f;
	const float rad = 19.f;
	Pen penCircle(Col(C_ACCENT), 2.f);
	g.DrawEllipse(&penCircle, cx - rad, cy - rad, rad * 2.f, rad * 2.f);
	GraphicsPath check;
	check.AddLine(cx - 8.f, cy - 1.f, cx - 2.5f, cy + 5.f);
	check.AddLine(cx - 2.5f, cy + 5.f, cx + 8.5f, cy - 6.f);
	g.DrawPath(&penCircle, &check);

	DText(g, DlStr(IDS_DL_DONE_TITLE), CRect(24, 140, rc.right - 24, 168),
	      pSkin->m_clrText36, 12.f, FontStyleBold, TRUE);
	DText(g, DlStr(IDS_DL_DONE_NOTE), CRect(24, 168, rc.right - 24, 188),
	      pSkin->m_clrText129, 8.25f, FontStyleRegular, TRUE);

	CRect rcPath(24, 198, rc.right - 24, 226);
	Card(g, rcPath, 6.f, Col(C_CARD), Col(C_BORDER));
	DText(g, m_csDest, CRect(rcPath.left + 8, rcPath.top, rcPath.right - 8, rcPath.bottom),
	      pSkin->m_clrText129, 8.25f, FontStyleRegular, FALSE, TRUE);

	Card(g, m_rcOpenFolder, 7.f, Col(m_nHot == HotOpenFolder ? C_PILL_BG : C_CARD), Col(C_BORDER));
	DText(g, DlStr(IDS_OCR_OPEN_FOLDER), m_rcOpenFolder, pSkin->m_clrText61, 9.f, FontStyleRegular, TRUE);

	const COLORREF clrOpen = (m_nHot == HotOpenFile) ? CSkinMgr::Get()->m_clrDlgBtnOkHov.ToCOLORREF() : C_ACCENT;
	Card(g, m_rcOpenFile, 7.f, Col(clrOpen), Col(clrOpen));
	DText(g, DlStr(IDS_OCR_OPEN_FILE), m_rcOpenFile, Color(255, 255, 255, 255), 9.f, FontStyleRegular, TRUE);
}

void CDoubleLayerDlg::PaintUnavailable(CDC& dc)
{
	Graphics g(dc.GetSafeHdc());
	g.SetSmoothingMode(SmoothingModeAntiAlias);
	g.SetTextRenderingHint(TextRenderingHintClearTypeGridFit);
	CSkinMgr* pSkin = CSkinMgr::Get();

	DText(g, DlStr(IDS_OCR_UNAVAILABLE_TITLE), CRect(24, 120, 446, 150), pSkin->m_clrText36, 12.f, FontStyleBold);
	DText(g, DlStr(IDS_OCR_UNAVAILABLE_NOTE),
	      CRect(24, 156, 446, 220), pSkin->m_clrText129, 8.25f, FontStyleRegular, FALSE, FALSE, FALSE);

	Card(g, m_rcLangSet, 7.f, Col(m_nHot == HotLangSet ? C_PILL_BG : C_CARD), Col(C_BORDER));
	DText(g, DlStr(IDS_OCR_OPEN_LANG_SETTINGS), m_rcLangSet, pSkin->m_clrText61, 9.f, FontStyleRegular, TRUE);

	Card(g, m_rcOpenFile, 7.f, Col(C_ACCENT), Col(C_ACCENT));
	DText(g, DlStr(IDS_OCR_CLOSE), m_rcOpenFile, Color(255, 255, 255, 255), 9.f, FontStyleRegular, TRUE);
}

void CDoubleLayerDlg::OnLButtonUp(UINT nFlags, CPoint point)
{
	if (m_rcClose.PtInRect(point)) {
		m_bWorkCanceled = TRUE;
		EndDialog(IDCANCEL);
		return;
	}

	if (m_state == StSettings) {
		if (m_rcChange.PtInRect(point)) {
			CFileDialog dlg(FALSE, L"pdf", m_csDest, OFN_OVERWRITEPROMPT,
			                L"PDF (*.pdf)|*.pdf||", this);
			if (dlg.DoModal() == IDOK) {
				m_csDest = dlg.GetPathName();
				Invalidate();
			}
			return;
		}
		if (m_rcBatch.PtInRect(point)) {
			m_bWantBatch = TRUE;
			EndDialog(IDCANCEL);
			return;
		}
		if (m_rcStart.PtInRect(point)) { Start(); return; }
		if (m_rcCancel.PtInRect(point)) { m_bWorkCanceled = TRUE; EndDialog(IDCANCEL); return; }
	}
	else if (m_state == StInstalling) {
		if (m_rcCancel.PtInRect(point)) {
			m_bInstallCanceled = TRUE;
			Invalidate();
		}
	}
	else if (m_state == StRunning) {
		if (m_rcCancel.PtInRect(point)) {
			m_bWorkCanceled = TRUE;
			if (m_pWorkThread) {
				WaitForSingleObject(m_pWorkThread->m_hThread, INFINITE);
				m_pWorkThread = NULL;
			}
			EndDialog(IDCANCEL);
		}
	}
	else if (m_state == StDone) {
		if (m_rcOpenFile.PtInRect(point)) {
			if (!m_csDest.IsEmpty()) {
				
				
				CFileStatus st;
				if (!CFile::GetStatus(m_csDest, st)) {
					AfxMessageBox(CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_OCR_FILE_MISSING));
					return;
				}
				theApp.OpenDocumentFile(m_csDest);
				EndDialog(IDOK);
			}
			return;
		}
		if (m_rcOpenFolder.PtInRect(point)) {
			CString csParam = L"/select,";
			csParam += m_csDest;
			ShellExecuteW(NULL, L"open", L"explorer.exe", csParam, NULL, SW_SHOW);
			return;
		}
	}
	else if (m_state == StUnavailable) {
		if (m_rcLangSet.PtInRect(point)) {
			ShellExecuteW(NULL, L"open", L"ms-settings:regionlanguage", NULL, NULL, SW_SHOW);
			return;
		}
		if (m_rcOpenFile.PtInRect(point)) {
			EndDialog(IDCANCEL);
			return;
		}
	}
}

LRESULT CDoubleLayerDlg::OnNcHitTest(CPoint point)
{
	CPoint c = point;
	ScreenToClient(&c);
	if (c.y < 56 && !m_rcClose.PtInRect(c))
		return HTCAPTION;
	return CDialogEx::OnNcHitTest(point);
}

void CDoubleLayerDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	int hot = HotNone;
	if (m_rcClose.PtInRect(point)) hot = HotClose;
	else if (m_state == StSettings) {
		if (m_rcChange.PtInRect(point)) hot = HotChange;
		else if (m_rcBatch.PtInRect(point)) hot = HotBatch;
		else if (m_rcStart.PtInRect(point)) hot = HotStart;
		else if (m_rcCancel.PtInRect(point)) hot = HotCancel;
	}
	else if (m_state == StInstalling || m_state == StRunning) {
		if (m_rcCancel.PtInRect(point)) hot = HotCancel;
	}
	else if (m_state == StDone) {
		if (m_rcOpenFile.PtInRect(point)) hot = HotOpenFile;
		else if (m_rcOpenFolder.PtInRect(point)) hot = HotOpenFolder;
	}
	else if (m_state == StUnavailable) {
		if (m_rcLangSet.PtInRect(point)) hot = HotLangSet;
	}

	if (hot != m_nHot) {
		m_nHot = hot;
		Invalidate();
	}
	CDialogEx::OnMouseMove(nFlags, point);
}

void CDoubleLayerDlg::Start()
{
	if (m_state != StSettings)
		return;

	if (!AmdConfirmTrialSave())
		return;

	m_csDest = m_csDest.IsEmpty() ? BuildDestPath() : m_csDest;
	if (m_csDest.IsEmpty()) {
		AfxMessageBox(DlStr(IDS_OCR_ERR_NO_DEST));
		return;
	}

	m_bWorkCanceled = FALSE;
	m_nProgress = 0;
	m_state = StRunning;
	m_pWorkThread = AfxBeginThread([](LPVOID p) -> UINT {
		((CDoubleLayerDlg*)p)->Run();
		return 0;
	}, this);
	Invalidate();
}

void CDoubleLayerDlg::Run()
{
	CDlProgress prog(this);
	CString csErr;
	const bool ok = ocr::RunDoubleLayer(m_csFile, m_csDest, ReadPageRange(),
	                                    m_csPassword, &prog, csErr);
	PostMessage(WM_DL_DONE, ok ? 1 : 0, (LPARAM)new CString(csErr));
}

void CDoubleLayerDlg::SetProgress(int nPercent)
{
	if (nPercent < 0) nPercent = 0;
	if (nPercent > 100) nPercent = 100;
	m_nProgress = nPercent;
	PostMessage(WM_DL_PROGRESS, 0, 0);
}

LRESULT CDoubleLayerDlg::OnProgress(WPARAM, LPARAM)
{
	if (m_state == StRunning)
		Invalidate();
	return 0;
}

LRESULT CDoubleLayerDlg::OnDone(WPARAM wParam, LPARAM lParam)
{
	CString* pErr = (CString*)lParam;
	CString csErr = pErr ? *pErr : CString();
	delete pErr;

	m_pWorkThread = NULL;

	if (m_bWorkCanceled) {
		EndDialog(IDCANCEL);
		return 0;
	}

	if (wParam != 0) {
		m_state = StDone;
		m_csErr.Empty();
	} else {
		m_state = StSettings;
		m_csErr = csErr;
		if (!csErr.IsEmpty()) {
			if (csErr == L"scanned")
				AfxMessageBox(DlStr(IDS_DL_SCANNED_TIP), MB_ICONINFORMATION);
			else
				AfxMessageBox(csErr);
		}
	}
	Invalidate();
	return 0;
}



LRESULT CDoubleLayerDlg::OnComboSelChange(WPARAM wParam, LPARAM)
{
	if ((UINT)wParam != IDC_DL_LANG_CMB || m_bFillingCombos || m_state != StSettings)
		return 0;
	const int nSel = m_cmbLang.GetCurSelItem();
	if (nSel < 0 || nSel >= m_arrLangTags.GetSize() || nSel == m_nLangSel)
		return 0;
	if (nSel == 0 || m_arrLangInstalled[nSel]) {
		m_nLangSel = nSel;
		return 0;
	}
	PostMessage(WM_DL_LANG_PICKED, (WPARAM)nSel, 0);
	return 0;
}

LRESULT CDoubleLayerDlg::OnLangPicked(WPARAM wParam, LPARAM)
{
	if (m_state != StSettings)
		return 0;
	const int nSel = (int)wParam;
	if (nSel <= 0 || nSel >= m_arrLangTags.GetSize() || nSel == m_nLangSel)
		return 0;
	if (m_arrLangInstalled[nSel]) { m_nLangSel = nSel; Invalidate(); return 0; }

	CString csName;
	m_cmbLang.GetLBText(nSel, csName);
	CString csMsg;
	csMsg.Format(DlStr(IDS_OCR_INSTALL_PROMPT), (LPCWSTR)csName);
	if (MessageBox(csMsg, DlStr(IDS_OCR_INSTALL_TITLE), MB_ICONQUESTION | MB_YESNO) != IDYES) {
		m_cmbLang.SetCurSel(m_nLangSel);
		Invalidate();
		return 0;
	}
	StartInstall(nSel);
	return 0;
}

void CDoubleLayerDlg::StartInstall(int nItem)
{
	m_csInstallTag = m_arrLangTags[nItem];
	m_cmbLang.GetLBText(nItem, m_csInstallName);

	m_bInstallCanceled = FALSE;
	m_nMarquee = 0;
	m_state = StInstalling;
	m_cmbLang.StartMarquee();
	SetTimer(1, 40, NULL);
	m_pInstallThread = AfxBeginThread([](LPVOID p) -> UINT {
		((CDoubleLayerDlg*)p)->RunInstall();
		return 0;
	}, this);
	Invalidate();
}

void CDoubleLayerDlg::RunInstall()
{
	CDlInstallProgress prog(this);
	CString csDetail;
	const int nResult = (int)ocr::InstallLangCap(m_csInstallTag, &prog, csDetail);
	PostMessage(WM_DL_INSTALL_DONE, (WPARAM)nResult, (LPARAM)new CString(csDetail));
}

LRESULT CDoubleLayerDlg::OnInstallDone(WPARAM wParam, LPARAM lParam)
{
	CString* pDetail = (CString*)lParam;
	CString csDetail = pDetail ? *pDetail : CString();
	delete pDetail;

	KillTimer(1);
	m_pInstallThread = NULL;
	m_cmbLang.StopMarquee();

	const int nResult = (int)wParam;
	const bool bUserCanceled = (m_bInstallCanceled != FALSE);
	const CString csTag = m_csInstallTag;
	const CString csName = m_csInstallName;
	const CString csPrevTag = (m_nLangSel > 0 && m_nLangSel < m_arrLangTags.GetSize())
	                          ? m_arrLangTags[m_nLangSel] : CString();

	m_state = StSettings;

	if (nResult == ocr::LangCapOk && !bUserCanceled) {
		FillLangCombo(csTag);
		if (m_nLangSel > 0 && m_arrLangInstalled[m_nLangSel]) {
			Invalidate();
			return 0;
		}
		FillLangCombo(csPrevTag);
		Invalidate();
		MessageBox(DlStr(IDS_OCR_INSTALL_NOT_LIVE), DlStr(IDS_OCR_INSTALL_TITLE),
		           MB_ICONINFORMATION | MB_OK);
		return 0;
	}

	FillLangCombo(csPrevTag);
	Invalidate();
	if (bUserCanceled)
		return 0;

	CString csMsg;
	switch (nResult) {
	case ocr::LangCapCanceled:
		csMsg = DlStr(IDS_OCR_INSTALL_UAC_CANCEL);
		break;
	case ocr::LangCapNotFound:
		csMsg.Format(DlStr(IDS_OCR_INSTALL_NOT_FOUND), (LPCWSTR)csName);
		break;
	case ocr::LangCapUnsupported:
		csMsg = DlStr(IDS_OCR_INSTALL_UNSUPPORTED);
		break;
	default:
		csMsg = DlStr(IDS_OCR_INSTALL_FAILED);
		if (!csDetail.IsEmpty()) {
			csMsg += L"\n\n";
			csMsg += csDetail;
		}
		break;
	}
	MessageBox(csMsg, DlStr(IDS_OCR_INSTALL_TITLE), MB_ICONWARNING | MB_OK);
	return 0;
}

void CDoubleLayerDlg::OnTimer(UINT_PTR nIDEvent)
{
	if (nIDEvent == 1 && m_state == StInstalling) {
		m_nMarquee = (m_nMarquee + 3) % 101;
		Invalidate(FALSE);
		return;
	}
	CDialogEx::OnTimer(nIDEvent);
}

void CDoubleLayerDlg::OnDestroy()
{
	m_bWorkCanceled = TRUE;
	if (m_pWorkThread) {
		WaitForSingleObject(m_pWorkThread->m_hThread, 5000);
		m_pWorkThread = NULL;
	}
	if (m_pInstallThread) {
		m_bInstallCanceled = TRUE;
		WaitForSingleObject(m_pInstallThread->m_hThread, 10000);
		m_pInstallThread = NULL;
	}
	KillTimer(1);
	CDialogEx::OnDestroy();
}
