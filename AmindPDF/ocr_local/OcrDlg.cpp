

#include "pch.h"
#include "AmindPDF.h"
#include "afxdialogex.h"
#include "Amd_Language.h"
#include "resource.h"
#include "SkinMgr/SkinMgr.h"
#include "ocr_local/OcrDlg.h"
#include "ocr_local/LangCap.h"
#include "ocr_local/LocalOcr.h"
#include "ocr_local/WinOcrEngine.h"
#include "internalSDK/iAmdEdt_Component.h"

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

#define WM_OCR_PROGRESS (WM_USER + 201)



#define WM_OCR_LANG_PICKED (WM_USER + 203)


CString OcrStr(STRID nId)
{
	return CAmdEdt_LanguageMgr::LoadString("AmindPDF", nId);
}


#define C_TXT    (CSkinMgr::Get()->m_clrText61.ToCOLORREF())
#define C_MUTED  (CSkinMgr::Get()->m_clrText129.ToCOLORREF())
#define C_FAINT  (CSkinMgr::Get()->m_clrText129.ToCOLORREF())
#define C_BORDER (CSkinMgr::Get()->m_clrDlgBlockBorder.ToCOLORREF())
#define C_ACCENT (CSkinMgr::Get()->m_clrDlgBtnOk.ToCOLORREF())
#define C_BADGE  (CSkinMgr::Get()->m_clrDlgEditBgCold.ToCOLORREF())
#define C_PILL_BG (CSkinMgr::Get()->m_clrDlgEditBgCold.ToCOLORREF())
#define C_PILL_T (CSkinMgr::Get()->m_clrText129.ToCOLORREF())
#define C_CARD   (CSkinMgr::Get()->m_clrDlgEditBg.ToCOLORREF())

const UINT IDC_OCR_LANG_AREA   = 41030;
const UINT IDC_OCR_TYPE_AREA   = 41031;
const UINT IDC_OCR_LANG_CMB    = 41032;
const UINT IDC_OCR_TYPE_CMB    = 41033;
const UINT IDC_OCR_ENGINE_AREA = 41034;
const UINT IDC_OCR_ENGINE_CMB  = 41035;


enum { kProviderAuto = 0, kProviderWindows = 1, kProviderPaddle = 2, kProviderCloud = 3 };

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


static void DText(Graphics& g, const CString& s, const CRect& rc, Color clr,
                  float pt = 9.f, int style = FontStyleRegular,
                  BOOL hcenter = FALSE, BOOL ellipsis = FALSE, BOOL single = TRUE)
{
	RectF rf((REAL)rc.left, (REAL)rc.top, (REAL)rc.Width(), (REAL)rc.Height());
	CSkinMgr::DrawText(g, s, rf, hcenter, ellipsis, single, clr,
	                   CSkinMgr::Get()->m_csFontMain, pt, style);
}

} 

IMPLEMENT_DYNAMIC(COcrDlg, CDialogEx)

BEGIN_MESSAGE_MAP(COcrDlg, CDialogEx)
	ON_WM_PAINT()
	ON_WM_ERASEBKGND()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_WM_NCHITTEST()
	ON_WM_TIMER()
	ON_MESSAGE(WM_OCR_DONE, OnOcrDone)
	ON_MESSAGE(WM_OCR_PROGRESS, OnOcrProgress)
	ON_MESSAGE(WM_OCR_LANG_PICKED, OnLangPicked)
	ON_MESSAGE(WM_OCR_INSTALL_DONE, OnInstallDone)
	ON_MESSAGE(UMSG_COMBO_SEL_CHANGE, OnComboSelChange)
END_MESSAGE_MAP()

void COcrDlgProgress::SetCurPos(float pos)
{
	const int pct = (m_max > 0.f) ? (int)(pos * 100.f / m_max + 0.5f) : 0;
	m_dlg->SetProgress(pct);
}

COcrDlg::COcrDlg(CWnd* pParent)
	: CDialogEx(IDD_OCRPROGRESS, pParent)
{
}

COcrDlg::~COcrDlg()
{
}

void COcrDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BOOL COcrDlg::OnInitDialog()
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

	SetWindowText(OcrStr(IDS_OCR_TITLE));
	theApp.EnableWindowRoundedCorners(GetSafeHwnd(), DWMWCP_ROUND_A);
	ModifyStyle(0, WS_CLIPCHILDREN);
	
	
	
	ModifyStyle(WS_CAPTION | WS_SYSMENU, WS_BORDER | WS_SYSMENU);
	ModifyStyleEx(WS_EX_DLGMODALFRAME, 0);
	
	SetWindowPos(NULL, 0, 0, 472, 436, SWP_NOMOVE | SWP_NOZORDER | SWP_FRAMECHANGED);

	CString csName = m_csOcrFile;
	const int nSlash = csName.ReverseFind(L'\\');
	if (nSlash >= 0) csName = csName.Mid(nSlash + 1);
	m_csFileName = csName;

	CFileStatus st;
	if (CFile::GetStatus(m_csOcrFile, st))
		m_csFileMeta.Format(OcrStr(IDS_OCR_FILE_META), (double)st.m_size / (1024.0 * 1024.0));
	else
		m_csFileMeta = OcrStr(IDS_OCR_FILE_META_PLAIN);

	m_csOcrDest = BuildDestPath();

	Layout();
	BuildCombos();

	ocr::OcrEngineInfo info = ocr::Probe();
	const bool windowsReady = info.supported && !info.languages.empty();
	
	
	m_state = (windowsReady || ocr::PaddleOcrAvailable() ||
	           !ocr::CloudOcrEndpoint().IsEmpty())
	              ? StSettings
	              : StUnavailable;
	return TRUE;
}

void COcrDlg::BuildCombos()
{
	m_areaLang.Create(L"", WS_CHILD, m_rcLang, this, IDC_OCR_LANG_AREA);
	m_areaType.Create(L"", WS_CHILD, m_rcType, this, IDC_OCR_TYPE_AREA);
	m_areaEngine.Create(L"", WS_CHILD, m_rcEngine, this, IDC_OCR_ENGINE_AREA);

	m_cmbLang.CreateFromArea(IDC_OCR_LANG_CMB, IDC_OCR_LANG_AREA, this, TRUE);
	m_cmbType.CreateFromArea(IDC_OCR_TYPE_CMB, IDC_OCR_TYPE_AREA, this, TRUE);
	m_cmbEngine.CreateFromArea(IDC_OCR_ENGINE_CMB, IDC_OCR_ENGINE_AREA, this, TRUE);

	FillEngineCombo();
	FillLangCombo(CString());

	m_cmbType.Clear();
	m_cmbType.AddString(OcrStr(IDS_OCR_TYPE_SEARCH));
	m_cmbType.AddString(OcrStr(IDS_OCR_TYPE_EDIT));
	m_cmbType.SetCurSel(0);
}

void COcrDlg::FillEngineCombo()
{
	m_cmbEngine.Clear();
	m_cmbEngine.AddString(L"Auto (Windows -> Paddle -> Cloud)");
	m_cmbEngine.AddString(L"Windows OCR only (local)");
	m_cmbEngine.AddString(L"PaddleOCR component only (local)");
	m_cmbEngine.AddString(L"Cloud OCR (upload page image)");
	const int pref = ocr::OcrProviderPreference();
	m_nProviderSel = (pref >= 0 && pref <= 3) ? pref : 0;
	m_cmbEngine.SetCurSel(m_nProviderSel);
}

int COcrDlg::SelectedProvider()
{
	if (m_cmbEngine.GetSafeHwnd()) {
		const int sel = m_cmbEngine.GetCurSelItem();
		if (sel >= 0 && sel <= 3)
			return sel;
	}
	return m_nProviderSel;
}






void COcrDlg::FillLangCombo(const CString& csSelectTag)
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
	m_cmbLang.AddString(OcrStr(IDS_OCR_LANG_SELECT));

	const int provider = SelectedProvider();
	
	const ocr::OcrEngineInfo probe = ocr::Probe();
	const bool bundled =
	    (provider == kProviderPaddle || provider == kProviderCloud ||
	     (provider == kProviderAuto && (!probe.supported || probe.languages.empty())));

	std::vector<ocr::OcrLangOption> langs;
	if (bundled)
		ocr::ListPaddleLangOptions(langs);
	else
		ocr::ListOcrLangOptions(langs);
	for (size_t i = 0; i < langs.size(); ++i) {
		CString csName = langs[i].csName;
		
		if (!bundled && langs[i].bInstalled)
			csName += OcrStr(IDS_OCR_LANG_LOCAL);
		m_cmbLang.AddString(csName);
		m_arrLangTags.Add(langs[i].csTag);
		m_arrLangInstalled.Add(bundled || langs[i].bInstalled ? TRUE : FALSE);
	}

	CString csWant = csSelectTag.IsEmpty() ? csPrevTag : csSelectTag;
	int nSel = 0;
	if (!csWant.IsEmpty()) {
		for (int i = 1; i < m_arrLangTags.GetSize(); ++i) {
			if (m_arrLangTags[i].CompareNoCase(csWant) == 0) {
				nSel = i;
				break;
			}
		}
	}

	m_cmbLang.SetCurSel(nSel);
	m_nLangSel = nSel;
	m_bFillingCombos = FALSE;
}

void COcrDlg::SyncComboVisibility()
{
	const BOOL bShow = (m_state == StSettings) ? TRUE : FALSE;
	if (m_cmbLang.GetSafeHwnd()) m_cmbLang.ShowWindow(bShow ? SW_SHOW : SW_HIDE);
	if (m_cmbType.GetSafeHwnd()) m_cmbType.ShowWindow(bShow ? SW_SHOW : SW_HIDE);
	if (m_cmbEngine.GetSafeHwnd()) m_cmbEngine.ShowWindow(bShow ? SW_SHOW : SW_HIDE);
}

CString COcrDlg::BuildDestPath() const
{
	const int nPos = m_csOcrFile.ReverseFind(L'\\');
	const int nDot = m_csOcrFile.ReverseFind(L'.');
	if (nPos <= 0 || nDot <= nPos)
		return CString();
	const CString csBase = m_csOcrFile.Mid(nPos + 1, nDot - nPos - 1);
	CString csSuffix;
	csSuffix.Format(L"_%s.pdf", (LPCWSTR)OcrStr(IDS_OCR_SUFFIX));
	
	if (m_bSameFolder)
		return m_csOcrFile.Left(nPos + 1) + csBase + csSuffix;
	
	const CString csDocs = GetDocsDir();
	if (!csDocs.IsEmpty())
		return csDocs + L"\\" + csBase + csSuffix;
	return m_csOcrFile.Left(nPos + 1) + csBase + csSuffix;
}

void COcrDlg::Layout()
{
	CRect rc;
	GetClientRect(&rc);
	const int W = rc.Width();
	const int pad = 24;
	const int right = W - pad;

	m_rcClose.SetRect(rc.right - 36, 10, rc.right - 10, 36);
	m_rcFile.SetRect(pad, 62, right, 122);

	m_rcLang.SetRect(96, 134, right, 166);
	m_rcType.SetRect(96, 194, right, 226);
	m_rcEngine.SetRect(96, 252, right, 284);
	m_rcOut.SetRect(96, 316, 356, 340);
	m_rcChange.SetRect(364, 314, right, 342);
	m_rcSameFolder.SetRect(pad, 348, right, 372);

	m_rcStart.SetRect(right - 86, 384, right, 416);
	m_rcCancel.SetRect(right - 86 - 8 - 76, 384, right - 86 - 8, 416);

	m_rcOpenFile.SetRect(right - 86, 384, right, 416);
	m_rcOpenFolder.SetRect(pad, 384, pad + 110, 416);
	m_rcLangSet.SetRect(pad, 384, pad + 130, 416);
}

void COcrDlg::OnPaint()
{
	CPaintDC dc(this);

	SyncComboVisibility();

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

BOOL COcrDlg::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;
}

void COcrDlg::PaintHeader(CDC& dc)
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

	DText(g, OcrStr(IDS_OCR_TITLE), CRect(64, 16, rc.right - 60, 46), pSkin->m_clrText36, 12.f, FontStyleBold);

	g_DrawDlgCloseButton(g, m_rcClose, m_nHot == HotClose);
}

void COcrDlg::PaintSettings(CDC& dc)
{
	Graphics g(dc.GetSafeHdc());
	g.SetSmoothingMode(SmoothingModeAntiAlias);
	g.SetTextRenderingHint(TextRenderingHintClearTypeGridFit);
	CSkinMgr* pSkin = CSkinMgr::Get();

	Card(g, m_rcFile, 8.f, Col(C_CARD), Col(C_BORDER));
	CRect rcBadge(m_rcFile.left + 12, m_rcFile.top + 11, m_rcFile.left + 56, m_rcFile.top + 49);
	Card(g, rcBadge, 7.f, Col(C_BADGE), Col(C_BADGE));
	DText(g, L"PDF", rcBadge, pSkin->m_clrDlgBtnOk, 7.5f, FontStyleRegular, TRUE);

	DText(g, m_csFileName,
	      CRect(rcBadge.right + 10, m_rcFile.top + 9, m_rcFile.right - 12, m_rcFile.top + 30),
	      pSkin->m_clrText61, 9.75f, FontStyleBold, FALSE, TRUE);
	DText(g, m_csFileMeta,
	      CRect(rcBadge.right + 10, m_rcFile.top + 30, m_rcFile.right - 12, m_rcFile.top + 50),
	      pSkin->m_clrText129, 8.25f, FontStyleRegular, FALSE, TRUE);

	const Color clrLabel = pSkin->m_clrText129;
	DText(g, OcrStr(IDS_OCR_LABEL_LANG), CRect(24, 140, 92, 162), clrLabel, 9.f);
	DText(g, OcrStr(IDS_OCR_LABEL_TYPE), CRect(24, 200, 92, 222), clrLabel, 9.f);
	DText(g, L"OCR engine", CRect(24, 258, 92, 280), clrLabel, 9.f);
	DText(g, OcrStr(IDS_OCR_LABEL_OUTPUT),   CRect(24, 320, 92, 342), clrLabel, 9.f);

	const int provider = SelectedProvider();
	CString csNote;
	if (provider == kProviderCloud)
		csNote = L"Cloud OCR uploads only the current page image; no PDF or file name.";
	else if (provider == kProviderPaddle)
		csNote = L"PaddleOCR runs locally; nothing is uploaded.";
	else
		csNote = OcrStr(IDS_OCR_LOCAL_NOTE);
	DText(g, csNote, CRect(96, 170, 446, 188), pSkin->m_clrText129, 8.25f);

	const bool editable = (m_cmbType.GetCurSelItem() == 1);
	DText(g, editable ? OcrStr(IDS_OCR_TYPE_EDIT_HINT)
	                  : OcrStr(IDS_OCR_TYPE_SEARCH_HINT),
	      CRect(96, 232, 446, 250), pSkin->m_clrText129, 7.5f, FontStyleRegular, FALSE, TRUE);

	DText(g, m_csOcrDest, m_rcOut, pSkin->m_clrText61, 8.25f, FontStyleRegular, FALSE, TRUE);

	Card(g, m_rcChange, 6.f, Col(m_nHot == HotChange ? C_PILL_BG : C_CARD), Col(C_BORDER));
	DText(g, OcrStr(IDS_OCR_CHANGE), m_rcChange, pSkin->m_clrText129, 8.25f, FontStyleRegular, TRUE);

	
	{
		CRect rcBox(m_rcSameFolder.left, m_rcSameFolder.top + 2,
		            m_rcSameFolder.left + 14, m_rcSameFolder.top + 16);
		Card(g, rcBox, 3.f,
		     Col(m_bSameFolder ? C_ACCENT : C_CARD),
		     Col(m_bSameFolder ? C_ACCENT : C_BORDER));
		if (m_bSameFolder) {
			Pen pen(Color(255, 255, 255, 255), 1.6f);
			GraphicsPath chk;
			chk.AddLine(rcBox.left + 3.f, rcBox.top + 7.f,
			            rcBox.left + 6.f, rcBox.top + 10.f);
			chk.AddLine(rcBox.left + 6.f, rcBox.top + 10.f,
			            rcBox.left + 11.f, rcBox.top + 4.f);
			g.DrawPath(&pen, &chk);
		}
		DText(g, OcrStr(IDS_OCR_SAME_FOLDER),
		      CRect(rcBox.right + 6, m_rcSameFolder.top,
		            m_rcSameFolder.right, m_rcSameFolder.bottom),
		      pSkin->m_clrText61, 8.25f, FontStyleRegular, FALSE, TRUE);
	}

	Card(g, m_rcCancel, 7.f, Col(m_nHot == HotCancel ? C_PILL_BG : C_CARD), Col(C_BORDER));
	DText(g, OcrStr(IDS_OCR_CANCEL), m_rcCancel, pSkin->m_clrText61, 9.f, FontStyleRegular, TRUE);

	const COLORREF clrStart = (m_nHot == HotStart) ? CSkinMgr::Get()->m_clrDlgBtnOkHov.ToCOLORREF() : C_ACCENT;
	Card(g, m_rcStart, 7.f, Col(clrStart), Col(clrStart));
	DText(g, OcrStr(IDS_OCR_START), m_rcStart, Color(255, 255, 255, 255), 9.f, FontStyleRegular, TRUE);
}

void COcrDlg::PaintInstalling(CDC& dc)
{
	Graphics g(dc.GetSafeHdc());
	g.SetSmoothingMode(SmoothingModeAntiAlias);
	g.SetTextRenderingHint(TextRenderingHintClearTypeGridFit);
	CSkinMgr* pSkin = CSkinMgr::Get();

	DText(g, m_bInstallCanceled ? OcrStr(IDS_OCR_CANCELING) : OcrStr(IDS_OCR_INSTALLING),
	      CRect(24, 96, 446, 124), pSkin->m_clrText36, 12.f, FontStyleBold);

	CString csSub;
	csSub.Format(OcrStr(IDS_OCR_INSTALL_SUB), (LPCWSTR)m_csInstallName);
	DText(g, csSub, CRect(24, 126, 446, 146), pSkin->m_clrText129, 8.25f, FontStyleRegular, FALSE, TRUE);
	DText(g, OcrStr(IDS_OCR_INSTALL_HINT),
	      CRect(24, 150, 446, 168), pSkin->m_clrText129, 7.5f, FontStyleRegular, FALSE, TRUE);

	
	CRect rcBar(24, 190, 446, 198);
	Card(g, rcBar, 4.f, Col(C_PILL_BG), Col(C_PILL_BG));
	const int nSeg = rcBar.Width() / 4;
	const int nSpan = rcBar.Width() - nSeg;
	CRect rcSeg(rcBar.left + nSpan * m_nMarquee / 100, rcBar.top,
	            rcBar.left + nSpan * m_nMarquee / 100 + nSeg, rcBar.bottom);
	Card(g, rcSeg, 4.f, Col(C_ACCENT), Col(C_ACCENT));

	Card(g, m_rcCancel, 7.f, Col(m_nHot == HotCancel ? C_PILL_BG : C_CARD), Col(C_BORDER));
	DText(g, OcrStr(IDS_OCR_CANCEL), m_rcCancel, pSkin->m_clrText61, 9.f, FontStyleRegular, TRUE);
}

void COcrDlg::PaintRunning(CDC& dc)
{
	Graphics g(dc.GetSafeHdc());
	g.SetSmoothingMode(SmoothingModeAntiAlias);
	g.SetTextRenderingHint(TextRenderingHintClearTypeGridFit);
	CSkinMgr* pSkin = CSkinMgr::Get();

	DText(g, OcrStr(IDS_OCR_RUNNING), CRect(24, 96, 446, 124), pSkin->m_clrText36, 12.f, FontStyleBold);

	CString csSub;
	csSub.Format(L"%s · %d%%", (LPCWSTR)m_csFileName, m_nProgress);
	DText(g, csSub, CRect(24, 126, 446, 144), pSkin->m_clrText129, 8.25f, FontStyleRegular, FALSE, TRUE);

	CRect rcBar(24, 156, 446, 164);
	Card(g, rcBar, 4.f, Col(C_PILL_BG), Col(C_PILL_BG));
	if (m_nProgress > 0) {
		CRect rcFill = rcBar;
		rcFill.right = rcBar.left + rcBar.Width() * m_nProgress / 100;
		if (rcFill.right > rcFill.left)
			Card(g, rcFill, 4.f, Col(C_ACCENT), Col(C_ACCENT));
	}

	Card(g, m_rcCancel, 7.f, Col(m_nHot == HotCancel ? C_PILL_BG : C_CARD), Col(C_BORDER));
	DText(g, OcrStr(IDS_OCR_CANCEL), m_rcCancel, pSkin->m_clrText61, 9.f, FontStyleRegular, TRUE);
}

void COcrDlg::PaintDone(CDC& dc)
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

	DText(g, OcrStr(IDS_OCR_DONE_TITLE), CRect(24, 140, rc.right - 24, 168),
	      pSkin->m_clrText36, 12.f, FontStyleBold, TRUE);
	DText(g, OcrStr(IDS_OCR_DONE_NOTE), CRect(24, 168, rc.right - 24, 188),
	      pSkin->m_clrText129, 8.25f, FontStyleRegular, TRUE);

	CRect rcPath(24, 198, rc.right - 24, 226);
	Card(g, rcPath, 6.f, Col(C_CARD), Col(C_BORDER));
	DText(g, m_csOcrDest, CRect(rcPath.left + 8, rcPath.top, rcPath.right - 8, rcPath.bottom),
	      pSkin->m_clrText129, 8.25f, FontStyleRegular, FALSE, TRUE);

	Card(g, m_rcOpenFolder, 7.f, Col(m_nHot == HotOpenFolder ? C_PILL_BG : C_CARD), Col(C_BORDER));
	DText(g, OcrStr(IDS_OCR_OPEN_FOLDER), m_rcOpenFolder, pSkin->m_clrText61, 9.f, FontStyleRegular, TRUE);

	const COLORREF clrOpen = (m_nHot == HotOpenFile) ? CSkinMgr::Get()->m_clrDlgBtnOkHov.ToCOLORREF() : C_ACCENT;
	Card(g, m_rcOpenFile, 7.f, Col(clrOpen), Col(clrOpen));
	DText(g, OcrStr(IDS_OCR_OPEN_FILE), m_rcOpenFile, Color(255, 255, 255, 255), 9.f, FontStyleRegular, TRUE);
}

void COcrDlg::PaintUnavailable(CDC& dc)
{
	Graphics g(dc.GetSafeHdc());
	g.SetSmoothingMode(SmoothingModeAntiAlias);
	g.SetTextRenderingHint(TextRenderingHintClearTypeGridFit);
	CSkinMgr* pSkin = CSkinMgr::Get();

	DText(g, OcrStr(IDS_OCR_UNAVAILABLE_TITLE), CRect(24, 120, 446, 150), pSkin->m_clrText36, 12.f, FontStyleBold);
	DText(g, OcrStr(IDS_OCR_UNAVAILABLE_NOTE),
	      CRect(24, 156, 446, 220), pSkin->m_clrText129, 8.25f, FontStyleRegular, FALSE, FALSE, FALSE);

	Card(g, m_rcLangSet, 7.f, Col(m_nHot == HotLangSet ? C_PILL_BG : C_CARD), Col(C_BORDER));
	DText(g, OcrStr(IDS_OCR_OPEN_LANG_SETTINGS), m_rcLangSet, pSkin->m_clrText61, 9.f, FontStyleRegular, TRUE);

	Card(g, m_rcOpenFile, 7.f, Col(C_ACCENT), Col(C_ACCENT));
	DText(g, OcrStr(IDS_OCR_CLOSE), m_rcOpenFile, Color(255, 255, 255, 255), 9.f, FontStyleRegular, TRUE);
}

void COcrDlg::OnLButtonUp(UINT nFlags, CPoint point)
{
	if (m_rcClose.PtInRect(point)) {
		m_bOcrCanceled = TRUE;
		EndDialog(IDCANCEL);
		return;
	}

	if (m_state == StSettings) {
		if (m_rcChange.PtInRect(point)) {
			CFileDialog dlg(FALSE, L"pdf", m_csOcrDest, OFN_OVERWRITEPROMPT,
			                L"PDF (*.pdf)|*.pdf||", this);
			if (dlg.DoModal() == IDOK) {
				m_csOcrDest = dlg.GetPathName();
				m_bCustomDest = TRUE;    
				m_bSameFolder = FALSE;   
				Invalidate();
			}
			return;
		}
		if (m_rcSameFolder.PtInRect(point)) {
			m_bSameFolder = !m_bSameFolder;
			m_bCustomDest = FALSE;   
			m_csOcrDest = BuildDestPath();
			Invalidate();
			return;
		}
		if (m_rcStart.PtInRect(point)) { Start(); return; }
		if (m_rcCancel.PtInRect(point)) { m_bOcrCanceled = TRUE; EndDialog(IDCANCEL); return; }
	}
	else if (m_state == StInstalling) {
		
		
		if (m_rcCancel.PtInRect(point)) {
			m_bInstallCanceled = TRUE;
			Invalidate();
		}
	}
	else if (m_state == StRunning) {
		if (m_rcCancel.PtInRect(point)) {
			m_bOcrCanceled = TRUE;
			if (m_pOcrThread) {
				WaitForSingleObject(m_pOcrThread->m_hThread, INFINITE);
				m_pOcrThread = NULL;
			}
			EndDialog(IDCANCEL);
		}
	}
	else if (m_state == StDone) {
		if (m_rcOpenFile.PtInRect(point)) {
			if (!m_csOcrDest.IsEmpty()) {
				
				
				
				CFileStatus st;
				if (!CFile::GetStatus(m_csOcrDest, st)) {
					AfxMessageBox(OcrStr(IDS_OCR_FILE_MISSING));
					return;
				}
				
				theApp.OpenDocumentFile(m_csOcrDest);
				EndDialog(IDOK);
			}
			return;
		}
		if (m_rcOpenFolder.PtInRect(point)) {
			CString csParam = L"/select,";
			csParam += m_csOcrDest;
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

LRESULT COcrDlg::OnNcHitTest(CPoint point)
{
	
	CPoint c = point;
	ScreenToClient(&c);
	if (c.y < 56 && !m_rcClose.PtInRect(c))
		return HTCAPTION;
	return CDialogEx::OnNcHitTest(point);
}

void COcrDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	int hot = HotNone;
	if (m_rcClose.PtInRect(point)) hot = HotClose;
	else if (m_state == StSettings) {
		if (m_rcChange.PtInRect(point)) hot = HotChange;
		else if (m_rcStart.PtInRect(point)) hot = HotStart;
		else if (m_rcCancel.PtInRect(point)) hot = HotCancel;
	}
	else if (m_state == StInstalling) {
		if (m_rcCancel.PtInRect(point)) hot = HotCancel;
	}
	else if (m_state == StRunning) {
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

void COcrDlg::Start()
{
	if (m_state != StSettings)
		return;

	
	if (!AmdConfirmTrialSave())
		return;

	if (!m_bCustomDest)
		m_csOcrDest = BuildDestPath();
	if (m_csOcrDest.IsEmpty()) {
		AfxMessageBox(OcrStr(IDS_OCR_ERR_NO_DEST));
		return;
	}

	
	int provider = SelectedProvider();
	if (provider == kProviderWindows && !ocr::Probe().supported) {
		AfxMessageBox(L"Windows OCR is not available on this machine.");
		return;
	}
	if (provider == kProviderPaddle && !ocr::PaddleOcrAvailable()) {
		
		iAmdEdt_Component comp;
		memset(&comp, 0, sizeof(comp));
		theApp.GetComponentInterface(&comp);
		if (comp.structSize < sizeof(comp) || comp.Ensure == NULL) {
			AfxMessageBox(L"This build does not support component downloads.");
			return;
		}
		wchar_t err[512] = { 0 };
		const int rc = comp.Ensure("ocr.paddle", "1.0.1", err, _countof(err));
		if (rc == AMDCOMP_DECLINED) {
			
			provider = kProviderAuto;
			m_nProviderSel = kProviderAuto;
			m_cmbEngine.SetCurSel(kProviderAuto);
		} else if (rc != AMDCOMP_OK || !ocr::PaddleOcrAvailable()) {
			CString msg;
			msg.Format(L"PaddleOCR component install failed:\n%s", err);
			AfxMessageBox(msg);
			return;
		}
	}

	CStringA loginToken;
	if (theApp.GetLicenseMgr() != NULL)
		loginToken = theApp.GetLicenseMgr()->GetLoginTocken();

	if (provider == kProviderCloud) {
		
		if (!ocr::CloudOcrConsent()) {
			CString text;
			CString url = ocr::CloudOcrEndpoint();
			text.Format(L"Cloud OCR uploads the rendered page image to:\n%s\n\n"
			            L"Only the image is sent; no PDF file, file name or other content. Enable?",
			            url.GetString());
			if (AfxMessageBox(text, MB_YESNO | MB_ICONQUESTION) != IDYES) {
				provider = kProviderAuto;
				m_nProviderSel = kProviderAuto;
				m_cmbEngine.SetCurSel(kProviderAuto);
			} else {
				ocr::SetCloudOcrConsent(true);
			}
		}
		if (provider == kProviderCloud && loginToken.IsEmpty()) {
			AfxMessageBox(L"Cloud OCR requires you to sign in.");
			return;
		}
	}

	
	ocr::SetOcrProviderPreference(provider);
	m_nRunProvider = provider;
	m_csRunToken = loginToken;

	
	
	
	const int selLang = m_cmbLang.GetCurSelItem();
	if (selLang <= 0) {
		AfxMessageBox(OcrStr(IDS_OCR_LANG_REQUIRED));
		return;
	}
	if (selLang >= m_arrLangTags.GetSize() || selLang >= m_arrLangInstalled.GetSize() ||
	    !m_arrLangInstalled[selLang] || m_arrLangTags[selLang].IsEmpty()) {
		
		
		AfxMessageBox(OcrStr(IDS_OCR_LANG_MISSING));
		return;
	}
	m_csRunLang = m_arrLangTags[selLang];
	m_bRunEditable = (m_cmbType.GetCurSelItem() == 1);

	m_bOcrCanceled = FALSE;
	m_nProgress = 0;
	m_state = StRunning;
	m_pOcrThread = AfxBeginThread([](LPVOID p) -> UINT {
		((COcrDlg*)p)->RunOcr();
		return 0;
	}, this);
	Invalidate();
}

void COcrDlg::RunOcr()
{
	ocr::LocalOcrOptions opt;
	opt.csLangTag = m_csRunLang;
	opt.csPassword = m_csOcrPwd;
	opt.bEditable = m_bRunEditable;
	opt.nProvider = m_nRunProvider;
	opt.csLoginToken = m_csRunToken;

	COcrDlgProgress prog(this);
	CString csErr;
	const bool ok = ocr::RunLocalOcr(m_csOcrFile, m_csOcrDest, opt, &prog, csErr);
	PostMessage(WM_OCR_DONE, ok ? 1 : 0, (LPARAM)new CString(csErr));
}

void COcrDlg::SetProgress(int nPercent)
{
	if (nPercent < 0) nPercent = 0;
	if (nPercent > 100) nPercent = 100;
	m_nProgress = nPercent;
	PostMessage(WM_OCR_PROGRESS, 0, 0);
}

LRESULT COcrDlg::OnOcrProgress(WPARAM, LPARAM)
{
	if (m_state == StRunning)
		Invalidate();
	return 0;
}

LRESULT COcrDlg::OnOcrDone(WPARAM wParam, LPARAM lParam)
{
	CString* pErr = (CString*)lParam;
	CString csErr = pErr ? *pErr : CString();
	delete pErr;

	m_pOcrThread = NULL;

	if (m_bOcrCanceled) {
		EndDialog(IDCANCEL);
		return 0;
	}

	if (wParam != 0) {
		m_state = StDone;
		m_csErr.Empty();
	} else {
		m_state = StSettings;
		m_csErr = csErr;
		if (!csErr.IsEmpty())
			AfxMessageBox(csErr);
	}
	Invalidate();
	return 0;
}

LRESULT COcrDlg::OnComboSelChange(WPARAM wParam, LPARAM)
{
	const UINT nId = (UINT)wParam;
	if (nId == IDC_OCR_TYPE_CMB) {
		Invalidate();
		return 0;
	}
	if (nId == IDC_OCR_ENGINE_CMB) {
		if (m_bFillingCombos || m_state != StSettings)
			return 0;
		const int sel = m_cmbEngine.GetCurSelItem();
		if (sel < 0 || sel > 3 || sel == m_nProviderSel)
			return 0;
		m_nProviderSel = sel;
		CString keep;
		if (m_nLangSel > 0 && m_nLangSel < m_arrLangTags.GetSize())
			keep = m_arrLangTags[m_nLangSel];
		FillLangCombo(keep);
		Invalidate();
		return 0;
	}
	if (nId != IDC_OCR_LANG_CMB || m_bFillingCombos || m_state != StSettings)
		return 0;

	const int nSel = m_cmbLang.GetCurSelItem();
	if (nSel < 0 || nSel >= m_arrLangTags.GetSize())
		return 0;
	if (nSel == m_nLangSel)
		return 0;

	if (nSel == 0 || m_arrLangInstalled[nSel]) {
		m_nLangSel = nSel;   
		return 0;
	}

	
	
	PostMessage(WM_OCR_LANG_PICKED, (WPARAM)nSel, 0);
	return 0;
}

LRESULT COcrDlg::OnLangPicked(WPARAM wParam, LPARAM)
{
	if (m_state != StSettings)
		return 0;

	const int nSel = (int)wParam;
	if (nSel <= 0 || nSel >= m_arrLangTags.GetSize() || nSel == m_nLangSel)
		return 0;
	if (m_arrLangInstalled[nSel]) {
		m_nLangSel = nSel;
		Invalidate();
		return 0;
	}

	CString csName;
	m_cmbLang.GetLBText(nSel, csName);

	CString csMsg;
	csMsg.Format(
		OcrStr(IDS_OCR_INSTALL_PROMPT),
		(LPCWSTR)csName);
	if (MessageBox(csMsg, OcrStr(IDS_OCR_INSTALL_TITLE), MB_ICONQUESTION | MB_YESNO) != IDYES) {
		m_cmbLang.SetCurSel(m_nLangSel);   
		Invalidate();
		return 0;
	}

	StartInstall(nSel);
	return 0;
}

void COcrDlg::StartInstall(int nItem)
{
	m_csInstallTag = m_arrLangTags[nItem];
	m_cmbLang.GetLBText(nItem, m_csInstallName);

	m_bInstallCanceled = FALSE;
	m_nMarquee = 0;
	m_state = StInstalling;
	m_cmbLang.StartMarquee();
	SetTimer(1, 40, NULL);
	m_pInstallThread = AfxBeginThread([](LPVOID p) -> UINT {
		((COcrDlg*)p)->RunInstall();
		return 0;
	}, this);
	Invalidate();
}

void COcrDlg::RunInstall()
{
	COcrInstallProgress prog(this);
	CString csDetail;
	const int nResult = (int)ocr::InstallLangCap(m_csInstallTag, &prog, csDetail);
	PostMessage(WM_OCR_INSTALL_DONE, (WPARAM)nResult, (LPARAM)new CString(csDetail));
}

LRESULT COcrDlg::OnInstallDone(WPARAM wParam, LPARAM lParam)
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
		MessageBox(OcrStr(IDS_OCR_INSTALL_NOT_LIVE),
		           OcrStr(IDS_OCR_INSTALL_TITLE), MB_ICONINFORMATION | MB_OK);
		return 0;
	}

	
	FillLangCombo(csPrevTag);
	Invalidate();
	if (bUserCanceled)
		return 0;   

	CString csMsg;
	switch (nResult) {
	case ocr::LangCapCanceled:
		csMsg = OcrStr(IDS_OCR_INSTALL_UAC_CANCEL);
		break;
	case ocr::LangCapNotFound:
		csMsg.Format(OcrStr(IDS_OCR_INSTALL_NOT_FOUND),
		             (LPCWSTR)csName);
		break;
	case ocr::LangCapUnsupported:
		
		if (csDetail.Find(L"dism") >= 0)
			csMsg = OcrStr(IDS_OCR_INSTALL_NO_DISM);
		else if (csDetail.Find(L"powershell") >= 0)
			csMsg = OcrStr(IDS_OCR_INSTALL_NO_PS);
		else
			csMsg = OcrStr(IDS_OCR_INSTALL_UNSUPPORTED);
		break;
	default:
		csMsg = OcrStr(IDS_OCR_INSTALL_FAILED);
		
		if (!csDetail.IsEmpty()) {
			OutputDebugStringW(L"[OCR install] ");
			OutputDebugStringW(csDetail);
			OutputDebugStringW(L"\n");
		}
		break;
	}
	MessageBox(csMsg, OcrStr(IDS_OCR_INSTALL_TITLE), MB_ICONWARNING | MB_OK);
	return 0;
}

void COcrDlg::OnTimer(UINT_PTR nIDEvent)
{
	if (nIDEvent == 1 && m_state == StInstalling) {
		m_nMarquee = (m_nMarquee + 3) % 101;
		Invalidate(FALSE);
		return;
	}
	CDialogEx::OnTimer(nIDEvent);
}

void COcrDlg::OnDestroy()
{
	m_bOcrCanceled = TRUE;
	if (m_pOcrThread) {
		WaitForSingleObject(m_pOcrThread->m_hThread, 5000);
		m_pOcrThread = NULL;
	}

	
	
	if (m_pInstallThread) {
		m_bInstallCanceled = TRUE;
		WaitForSingleObject(m_pInstallThread->m_hThread, 10000);
		m_pInstallThread = NULL;
	}
	KillTimer(1);
	CDialogEx::OnDestroy();
}
