#include "pch.h"
#include "firstrun_wizard.h"

#include "AmindPDF.h"
#include "MainFrm.h"
#include "SkinMgr/SkinMgr.h"
#include "Amd_Language.h"
#include "Amd_Register.h"
#include "toolpane/floatbars.h"
#include "resource.h"









namespace {

const wchar_t* kRegSection = L"FirstRun";
const wchar_t* kRegDone = L"Done";
const wchar_t* kRegLayout = L"Layout";   


const int kW = 920;
const int kH = 680;
const int kRailW = 236;
const int kPad = 34;
const int kRailPadR = 14;   
const int kStepTop = 146;
const int kStepH = 72;      
const int kContentL = kRailW + kPad;
const int kContentR = kW - kPad;
const int kFootY = 598;


struct UiColors {
	Gdiplus::Color bg;         
	Gdiplus::Color rail;       
	Gdiplus::Color line;
	Gdiplus::Color text;
	Gdiplus::Color muted;
	Gdiplus::Color tile;       
	Gdiplus::Color tileHover;
	Gdiplus::Color white;
	Gdiplus::Color accent;
	Gdiplus::Color chrome;     
	Gdiplus::Color chrome2;
	Gdiplus::Color viewBg;
	Gdiplus::Color pill;
	Gdiplus::Color pillLine;
};

UiColors MakeColors(BOOL bDark, Gdiplus::Color accent)
{
	UiColors c;
	if (bDark) {
		c.bg = Gdiplus::Color(255, 26, 27, 30);
		c.rail = Gdiplus::Color(255, 32, 33, 36);
		c.line = Gdiplus::Color(255, 56, 60, 66);
		c.text = Gdiplus::Color(255, 232, 234, 237);
		c.muted = Gdiplus::Color(255, 154, 160, 170);
		c.tile = Gdiplus::Color(255, 42, 43, 46);
		c.tileHover = Gdiplus::Color(255, 51, 53, 58);
		c.white = Gdiplus::Color(255, 255, 255, 255);
		c.chrome = Gdiplus::Color(255, 32, 33, 36);
		c.chrome2 = Gdiplus::Color(255, 40, 42, 46);
		c.viewBg = Gdiplus::Color(255, 36, 38, 42);
		c.pill = Gdiplus::Color(255, 46, 50, 57);
		c.pillLine = Gdiplus::Color(255, 74, 80, 90);
	}
	else {
		c.bg = Gdiplus::Color(255, 255, 255, 255);
		c.rail = Gdiplus::Color(255, 247, 248, 251);
		c.line = Gdiplus::Color(255, 228, 230, 235);
		c.text = Gdiplus::Color(255, 32, 33, 36);
		c.muted = Gdiplus::Color(255, 95, 99, 104);
		c.tile = Gdiplus::Color(255, 242, 243, 246);
		c.tileHover = Gdiplus::Color(255, 233, 235, 240);
		c.white = Gdiplus::Color(255, 255, 255, 255);
		c.chrome = Gdiplus::Color(255, 35, 38, 43);
		c.chrome2 = Gdiplus::Color(255, 43, 47, 54);
		c.viewBg = Gdiplus::Color(255, 245, 247, 250);
		c.pill = Gdiplus::Color(255, 46, 50, 57);
		c.pillLine = Gdiplus::Color(255, 74, 80, 90);
	}
	c.accent = accent;
	return c;
}

Gdiplus::Color Mix(const Gdiplus::Color& a, const Gdiplus::Color& b, float t)
{
	return CSkinMgr::MixColor(a, b, t);
}


IPDF_DIBitmap* MakeWhiteIcon(IPDF_DIBitmap* pSrc)
{
	if (pSrc == NULL) {
		return NULL;
	}
	IPDF_DIBitmap* pDst = pSrc->Clone();
	if (pDst == NULL) {
		return NULL;
	}
	const int w = pDst->GetWidth();
	const int h = pDst->GetHeight();
	const int bpp = pDst->GetBpp();
	unsigned char* p = pDst->GetPixels();
	const unsigned int pitch = pDst->GetPitch();
	if (p == NULL) {
		return pDst;
	}
	if (bpp == 32) {
		for (int y = 0; y < h; ++y) {
			unsigned char* row = p + (size_t)y * pitch;
			for (int x = 0; x < w; ++x) {
				unsigned char* px = row + (size_t)x * 4;
				const unsigned char a = px[3];
				px[0] = px[1] = px[2] = 255;
				px[3] = a;
			}
		}
	}
	else if (bpp == 24) {
		for (int y = 0; y < h; ++y) {
			unsigned char* row = p + (size_t)y * pitch;
			for (int x = 0; x < w; ++x) {
				unsigned char* px = row + (size_t)x * 3;
				px[0] = px[1] = px[2] = 255;
			}
		}
	}
	return pDst;
}


void DrawDibScaled(CDC& dc, IPDF_DIBitmap* pBmp, const CRect& rcDst, COLORREF clrBack)
{
	if (pBmp == NULL || rcDst.IsRectEmpty()) {
		return;
	}
	const int bw = pBmp->GetWidth();
	const int bh = pBmp->GetHeight();
	if (bw <= 0 || bh <= 0) {
		return;
	}
	CDC src;
	src.CreateCompatibleDC(&dc);
	CBitmap bmp;
	bmp.CreateCompatibleBitmap(&dc, bw, bh);
	CBitmap* pOld = src.SelectObject(&bmp);
	src.FillSolidRect(0, 0, bw, bh, clrBack);
	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	if (pWinDC != NULL) {
		pWinDC->Attach(src.GetSafeHdc());
		pWinDC->SetDIBits(pBmp, 0, 0);
		pWinDC->Release();
	}
	const int nOldMode = dc.SetStretchBltMode(HALFTONE);
	::SetBrushOrgEx(dc.GetSafeHdc(), 0, 0, NULL);
	dc.StretchBlt(rcDst.left, rcDst.top, rcDst.Width(), rcDst.Height(),
		&src, 0, 0, bw, bh, SRCCOPY);
	dc.SetStretchBltMode(nOldMode);
	src.SelectObject(pOld);
}

CString _S(UINT id, LPCTSTR fallback)
{
	CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", id);
	if (cs.IsEmpty()) {
		cs = fallback;
	}
	return cs;
}


const UINT_PTR kAnimTimer = 0x51F0;
const int kAnimStepMs = 60;
const int kAnimCycleMs = 4200;
const int kAnimStaggerMs = 900;

} 




class CFirstRunWizard : public CWnd
{
public:
	CFirstRunWizard();
	~CFirstRunWizard();

	BOOL CreateAt(CWnd* pOwner);
	void CloseWizard();

protected:
	afx_msg void OnPaint();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC) { return TRUE; }
	afx_msg void PostNcDestroy();
	DECLARE_MESSAGE_MAP()

private:
	int S(int v) const { return (int)(v * m_fScale + 0.5f); }
	float F(float v) const { return v * m_fScale; }

	
	CRect RcStep(int i) const;
	CRect RcModeSeg(int i) const;
	CRect RcTile(int i) const;
	CRect RcFollowSwitch() const;
	CRect RcRestore() const;
	CRect RcLayoutTab(int i) const;
	CRect RcBtnBack() const;
	CRect RcBtnSkip() const;
	CRect RcBtnNext() const;
	CRect RcHueBar() const;
	CRect RcClose() const;
	CRect RcMock() const;

	void GoPage(int n);
	void Finish(BOOL bMarkDone);
	void ApplyLayout(int nLayout);
	void DrawPage1(Gdiplus::Graphics& g, CDC& dc);
	void DrawPage2(Gdiplus::Graphics& g, CDC& dc);
	void DrawPage3(Gdiplus::Graphics& g, CDC& dc);
	void DrawRail(Gdiplus::Graphics& g, CDC& dc);
	void DrawFooter(Gdiplus::Graphics& g);
	void DrawMock(Gdiplus::Graphics& g, CDC& dc, const CRect& rcMock);
	void DrawCard(Gdiplus::Graphics& g, CDC& dc, const CRect& rcCard, int nCard);
	void DrawBtn(Gdiplus::Graphics& g, const CRect& rc, const CString& cs,
		BOOL bPrimary, BOOL bHover, BOOL bGhost);
	void DrawChevron(Gdiplus::Graphics& g, int cx, int cy, Gdiplus::Color clr);

	void LoadIcons();
	void FreeIcons();

	
	int m_nPage;
	int m_nLayout;          
	int m_fScale;
	UiColors m_clr;
	int m_nHover;           
	int m_nHoverTile;
	int m_nHoverMode;
	int m_nHoverLayout;
	int m_bHoverFollow;
	int m_bHoverRestore;
	int m_bHoverBack, m_bHoverSkip, m_bHoverNext, m_bHoverClose;
	BOOL m_bCustomOpen;
	int m_nHue;
	BOOL m_bDraggingHue;
	int m_nAnimTick;
	int m_nWBack, m_nWSkip, m_nWNext, m_nWRestore;   

	CString m_csTitle;
	CString m_csStepT[3], m_csStepD[3];
	CString m_csRailSub, m_csRailFoot;
	CString m_csP1Title, m_csP1Sub, m_csP1Label;
	CString m_csLight, m_csDark, m_csDevice, m_csFollow, m_csRestore;
	CString m_csP2Title, m_csP2Sub, m_csClassic, m_csModern, m_csCap1, m_csCap2;
	CString m_csP3Title, m_csP3Sub;
	CString m_csCardT[3], m_csCardD[3];
	CString m_csBack, m_csSkip, m_csNext, m_csDone;
	CString m_csMenu[4];    

	IPDF_DIBitmap* m_pLogo;   
	IPDF_DIBitmap* m_pAppIcon; 
	IPDF_DIBitmap* m_pFileIcons[5];
	IPDF_DIBitmap* m_pNavIcons[6];
	IPDF_DIBitmap* m_pReadIcons[7];
	IPDF_DIBitmap* m_pTbIcons[5];   
};

BEGIN_MESSAGE_MAP(CFirstRunWizard, CWnd)
	ON_WM_PAINT()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_WM_TIMER()
	ON_WM_KEYDOWN()
	ON_WM_ERASEBKGND()
END_MESSAGE_MAP()

CFirstRunWizard::CFirstRunWizard()
	: m_nPage(1), m_nLayout(0), m_fScale(1.0f), m_nHover(-1), m_nHoverTile(-1),
	  m_nHoverMode(-1), m_nHoverLayout(-1), m_bHoverFollow(FALSE), m_bHoverRestore(FALSE),
	  m_bHoverBack(FALSE), m_bHoverSkip(FALSE), m_bHoverNext(FALSE), m_bHoverClose(FALSE),
	  m_bCustomOpen(FALSE), m_nHue(120), m_bDraggingHue(FALSE), m_nAnimTick(0),
	  m_nWBack(0), m_nWSkip(0), m_nWNext(0), m_nWRestore(0),
	  m_pLogo(NULL), m_pAppIcon(NULL)
{
	for (int i = 0; i < 5; ++i) m_pFileIcons[i] = NULL;
	for (int i = 0; i < 6; ++i) m_pNavIcons[i] = NULL;
	for (int i = 0; i < 7; ++i) m_pReadIcons[i] = NULL;
	for (int i = 0; i < 5; ++i) m_pTbIcons[i] = NULL;

	float f = CSkinMgr::GetScreenDPIScale();
	if (f < 0.75f) f = 0.75f;
	if (f > 2.5f) f = 2.5f;
	m_fScale = f;

	CSkinMgr* pSkin = CSkinMgr::Get();
	m_clr = MakeColors(pSkin->IsDarkMode(), pSkin->GetAccentColor());

	CAmdEdt_RegisterMgr reg;
	m_nLayout = reg.GetProfileInt(kRegSection, kRegLayout, 0) ? 1 : 0;

	
	m_csTitle = _S(IDS_FR_TITLE, L"Set up ArkoPDF");
	m_csStepT[0] = _S(IDS_FR_STEP1_T, L"Appearance");
	m_csStepD[0] = _S(IDS_FR_STEP1_D, L"Colors & light/dark");
	m_csStepT[1] = _S(IDS_FR_STEP2_T, L"Toolbar layout");
	m_csStepD[1] = _S(IDS_FR_STEP2_D, L"Classic / Modern");
	m_csStepT[2] = _S(IDS_FR_STEP3_T, L"Personalization");
	m_csStepD[2] = _S(IDS_FR_STEP3_D, L"Customize your own PDF tools");
	m_csRailSub = _S(IDS_FR_RAIL_SUB, L"First-run setup");
	m_csRailFoot = _S(IDS_FR_RAIL_FOOT, L"You can redo this any time from the menu in the title bar.");

	m_csP1Title = _S(IDS_FR_P1_TITLE, L"Choose your look");
	m_csP1Sub = _S(IDS_FR_P1_SUB, L"Changes apply instantly - no restart. You can switch again at any time.");
	m_csP1Label = _S(IDS_FR_P1_LABEL, L"Appearance");
	m_csLight = _S(IDS_FR_LIGHT, L"Light");
	m_csDark = _S(IDS_FR_DARK, L"Dark");
	m_csDevice = _S(IDS_FR_DEVICE, L"Device");
	m_csFollow = _S(IDS_FR_FOLLOW, L"Follow device color scheme");
	m_csRestore = _S(IDS_FR_RESTORE, L"Restore default appearance");

	m_csP2Title = _S(IDS_FR_P2_TITLE, L"Choose a toolbar layout");
	m_csP2Sub = _S(IDS_FR_P2_SUB, L"Classic is the familiar arrangement. Modern moves the File toolbar and the tool groups into floating bars on the left of the document area for a cleaner window.");
	m_csClassic = _S(IDS_FR_CLASSIC, L"Classic");
	m_csModern = _S(IDS_FR_MODERN, L"Modern");
	m_csCap1 = _S(IDS_FR_P2_CAP1, L"Classic: one top row with File + tool-group tabs; a centered main toolbar at the top of the document area.");
	m_csCap2 = _S(IDS_FR_P2_CAP2, L"Modern: the top tool row is gone entirely; File and the tool-group dropdown float on the left of the document area, aligned with the main toolbar, and Zoom floats on the right.");

	m_csP3Title = _S(IDS_FR_P3_TITLE, L"Change it anytime later");
	m_csP3Sub = _S(IDS_FR_P3_SUB, L"All three entries live in the menu at the top-left of the title bar. The demos below show where.");
	m_csCardT[0] = _S(IDS_FR_C1_T, L"Change the appearance");
	m_csCardD[0] = _S(IDS_FR_C1_D, L"Menu -> Appearance: 15 color themes, light / dark / follow system.");
	m_csCardT[1] = _S(IDS_FR_C2_T, L"AI-customize the interface");
	m_csCardD[1] = _S(IDS_FR_C2_D, L"Menu -> AI Customization: describe a change in one sentence.");
	m_csCardT[2] = _S(IDS_FR_C3_T, L"AI-customize PDF features");
	m_csCardD[2] = _S(IDS_FR_C3_D, L"Menu -> Build a Plugin: describe the business feature you want.");

	m_csBack = _S(IDS_FR_BACK, L"Back");
	m_csSkip = _S(IDS_FR_SKIP, L"Skip");
	m_csNext = _S(IDS_FR_NEXT, L"Next");
	m_csDone = _S(IDS_FR_DONE, L"Done");

	m_csMenu[0] = _S(IDS_FR_MENU_LANGS, L"Languages");
	m_csMenu[1] = _S(IDS_FR_MENU_APPEARANCE, L"Appearance");
	m_csMenu[2] = _S(IDS_FR_MENU_AI_CUSTOM, L"AI Customization");
	m_csMenu[3] = _S(IDS_FR_MENU_AI_PLUGIN, L"Build a Plugin");

	
	{
		CClientDC dc(NULL);
		Gdiplus::Graphics g(dc.GetSafeHdc());
		int w = 0, h = 0;
		CSkinMgr::MeasureText(g, m_csBack, pSkin->m_csFontMain, F(13.0f), Gdiplus::FontStyleRegular, w, h);
		m_nWBack = w;
		CSkinMgr::MeasureText(g, m_csSkip, pSkin->m_csFontMain, F(13.0f), Gdiplus::FontStyleRegular, w, h);
		m_nWSkip = w;
		CSkinMgr::MeasureText(g, m_csNext, pSkin->m_csFontMain, F(13.0f), Gdiplus::FontStyleBold, w, h);
		m_nWNext = w;
		CSkinMgr::MeasureText(g, m_csRestore, pSkin->m_csFontMain, F(12.0f), Gdiplus::FontStyleRegular, w, h);
		m_nWRestore = w;
	}
}

CFirstRunWizard::~CFirstRunWizard()
{
	FreeIcons();
}

void CFirstRunWizard::LoadIcons()
{
	





	CSkinMgr* pSkin = CSkinMgr::Get();
	pSkin->LoadTitleBarIcons();
	pSkin->LoadFileBarIcons();
	pSkin->LoadNavBarIcons();
	pSkin->LoadReadBarIcons();
	m_pLogo = pSkin->GetTitleBarIcon(ICON_TITLEBAR_LOGO);
	if (m_pLogo) {
		m_pLogo = m_pLogo->Clone();     
	}

	m_pAppIcon = pSkin->LoadPDFPage(IDR_PDF_ABOUTBOX_ICONS, 1, S(34), S(34));

	const int fileIds[5] = { ICON_FILEBAR_SAVE, ICON_FILEBAR_PINTER, ICON_FILEBAR_EMAIL,
		ICON_FILEBAR_UNDO, ICON_FILEBAR_REDO };
	for (int i = 0; i < 5; ++i) {
		m_pFileIcons[i] = MakeWhiteIcon(pSkin->GetFileBarIcon(fileIds[i]));
	}
	const int navIds[6] = { ICON_NAVBAR_THUMBNAIL_SELECTED, ICON_NAVBAR_COMMENT,
		ICON_NAVBAR_BOOKMARK, ICON_NAVBAR_ATTACHMENT, ICON_NAVBAR_SEARCH, ICON_NAVBAR_LAYER };
	for (int i = 0; i < 6; ++i) {
		m_pNavIcons[i] = MakeWhiteIcon(pSkin->GetNavBarIcon(navIds[i]));
	}
	const int readIds[7] = { ICON_MAINTOOLS_READ_HANDTOOL, ICON_MAINTOOLS_READ_SINGLEPAGE,
		ICON_MAINTOOLS_READ_ZOOMOUT_COLD, ICON_MAINTOOLS_READ_ZOOMIN_COLD,
		ICON_MAINTOOLS_READ_ROTATELEFT, ICON_MAINTOOLS_READ_ROTATERIGHT, ICON_MAINTOOLS_READ_AI };
	for (int i = 0; i < 7; ++i) {
		m_pReadIcons[i] = MakeWhiteIcon(pSkin->GetReadBarIcon(readIds[i]));
	}
	
	const int tbIds[5] = { ICON_TITLEBAR_USER, ICON_TITLEBAR_MENU, ICON_TITLEBAR_MINI,
		ICON_TITLEBAR_MAX, ICON_TITLEBAR_CLOSE };
	for (int i = 0; i < 5; ++i) {
		m_pTbIcons[i] = MakeWhiteIcon(pSkin->GetTitleBarIcon(tbIds[i]));
	}
}

void CFirstRunWizard::FreeIcons()
{
	if (m_pLogo) { m_pLogo->Release(); m_pLogo = NULL; }
	if (m_pAppIcon) { m_pAppIcon->Release(); m_pAppIcon = NULL; }
	for (int i = 0; i < 5; ++i) if (m_pFileIcons[i]) { m_pFileIcons[i]->Release(); m_pFileIcons[i] = NULL; }
	for (int i = 0; i < 6; ++i) if (m_pNavIcons[i]) { m_pNavIcons[i]->Release(); m_pNavIcons[i] = NULL; }
	for (int i = 0; i < 7; ++i) if (m_pReadIcons[i]) { m_pReadIcons[i]->Release(); m_pReadIcons[i] = NULL; }
	for (int i = 0; i < 5; ++i) if (m_pTbIcons[i]) { m_pTbIcons[i]->Release(); m_pTbIcons[i] = NULL; }
}

BOOL CFirstRunWizard::CreateAt(CWnd* pOwner)
{
	LoadIcons();

	const int w = S(kW);
	const int h = S(kH);
	CRect rcWork;
	::SystemParametersInfo(SPI_GETWORKAREA, 0, &rcWork, 0);
	int x = rcWork.left + (rcWork.Width() - w) / 2;
	int y = rcWork.top + (rcWork.Height() - h) / 2;
	if (x < rcWork.left + 8) x = rcWork.left + 8;
	if (y < rcWork.top + 8) y = rcWork.top + 8;

	LPCTSTR cls = AfxRegisterWndClass(CS_HREDRAW | CS_VREDRAW,
		::LoadCursor(NULL, IDC_ARROW), NULL, NULL);
	if (!CreateEx(WS_EX_TOOLWINDOW, cls, m_csTitle,
		WS_POPUP, CRect(x, y, x + w, y + h), pOwner, 0)) {
		return FALSE;
	}
	{
		CRgn rgn;
		rgn.CreateRoundRectRgn(0, 0, w + 1, h + 1, S(16), S(16));
		SetWindowRgn(rgn, TRUE);
		rgn.Detach();
	}
	ShowWindow(SW_SHOW);
	SetForegroundWindow();
	SetFocus();
	SetTimer(kAnimTimer, kAnimStepMs, NULL);
	return TRUE;
}

void CFirstRunWizard::CloseWizard()
{
	KillTimer(kAnimTimer);
	if (::IsWindow(GetSafeHwnd())) {
		DestroyWindow();
	}
}

void CFirstRunWizard::PostNcDestroy()
{
	CWnd::PostNcDestroy();
	delete this;
}


CRect CFirstRunWizard::RcStep(int i) const
{
	return CRect(S(kPad), S(kStepTop + i * kStepH), S(kRailW - kRailPadR), S(kStepTop + i * kStepH + kStepH - 4));
}
CRect CFirstRunWizard::RcModeSeg(int i) const
{
	const CRect rc(S(kContentL), S(156), S(kContentR), S(204));
	const int inner = rc.Width() - S(8);
	CRect r(rc.left + S(4) + inner * i / 3, rc.top + S(4),
		rc.left + S(4) + inner * (i + 1) / 3, rc.bottom - S(4));
	return r;
}
CRect CFirstRunWizard::RcTile(int i) const
{
	const int cols = 8;
	const int tile = S(56);
	const int gap = (S(kContentR) - S(kContentL) - cols * tile) / (cols - 1);
	const int x = S(kContentL) + (i % cols) * (tile + gap);
	const int y = S(222) + (i / cols) * (tile + S(12));
	return CRect(x, y, x + tile, y + tile);
}
CRect CFirstRunWizard::RcHueBar() const
{
	return CRect(S(kContentL), S(356), S(kContentL + 300), S(356 + 22));
}
CRect CFirstRunWizard::RcFollowSwitch() const
{
	return CRect(S(kContentR - 42), S(378), S(kContentR), S(400));
}
CRect CFirstRunWizard::RcRestore() const
{
	const int w = max(S(210), m_nWRestore + S(36));
	return CRect(S(kContentL), S(414), S(kContentL) + w, S(414 + 34));
}
CRect CFirstRunWizard::RcLayoutTab(int i) const
{
	const int w = S(110);
	return CRect(S(kContentL + i * w), S(130), S(kContentL + (i + 1) * w), S(130 + 38));
}
CRect CFirstRunWizard::RcMock() const
{
	return CRect(S(kContentL), S(184), S(kContentR), S(184 + 300));
}
CRect CFirstRunWizard::RcBtnBack() const
{
	const int w = max(S(96), m_nWBack + S(36));
	return CRect(S(kContentL), S(614), S(kContentL) + w, S(614 + 38));
}
CRect CFirstRunWizard::RcBtnNext() const
{
	const int w = max(S(104), m_nWNext + S(40));
	return CRect(S(kContentR) - w, S(614), S(kContentR), S(614 + 38));
}
CRect CFirstRunWizard::RcBtnSkip() const
{
	const CRect rcNext = RcBtnNext();
	const int w = max(S(64), m_nWSkip + S(28));
	return CRect(rcNext.left - S(18) - w, S(614), rcNext.left - S(18), S(614 + 38));
}
CRect CFirstRunWizard::RcClose() const
{
	return CRect(S(kW - 34), S(14), S(kW - 14), S(34));
}


void CFirstRunWizard::DrawChevron(Gdiplus::Graphics& g, int cx, int cy, Gdiplus::Color clr)
{
	CSkinMgr::DrawDropChevron(g, cx, cy, S(6), S(4), clr, 1.4f * m_fScale);
}

void CFirstRunWizard::DrawBtn(Gdiplus::Graphics& g, const CRect& rc, const CString& cs,
	BOOL bPrimary, BOOL bHover, BOOL bGhost)
{
	Gdiplus::Color fill = m_clr.bg;
	Gdiplus::Color border = m_clr.bg;
	Gdiplus::Color text = m_clr.text;
	if (bPrimary) {
		fill = m_clr.accent;
		border = m_clr.accent;
		text = m_clr.white;
		if (bHover) {
			fill = Mix(m_clr.accent, Gdiplus::Color(255, 255, 255, 255), 0.12f);
			border = fill;
		}
	}
	else if (bGhost) {
		fill = m_clr.bg;
		border = m_clr.line;
		text = m_clr.muted;
		if (bHover) {
			border = Mix(m_clr.line, m_clr.accent, 0.5f);
			text = m_clr.accent;
		}
	}
	else {
		fill = bHover ? m_clr.tile : m_clr.bg;
		border = fill;
		text = m_clr.muted;
	}
	CSkinMgr::DrawRoundRect(g, rc, S(18), 1.0f, border, TRUE, fill);
	CSkinMgr::DrawText(g, cs, Gdiplus::RectF((Gdiplus::REAL)rc.left, (Gdiplus::REAL)rc.top,
		(Gdiplus::REAL)rc.Width(), (Gdiplus::REAL)rc.Height()),
		TRUE, TRUE, TRUE, text, CSkinMgr::Get()->m_csFontMain, F(13.0f),
		bPrimary ? Gdiplus::FontStyleBold : Gdiplus::FontStyleRegular);
}

void CFirstRunWizard::DrawRail(Gdiplus::Graphics& g, CDC& dc)
{
	const CRect rcRail(0, 0, S(kRailW), S(kH));
	{
		Gdiplus::SolidBrush br(m_clr.rail);
		g.FillRectangle(&br, (Gdiplus::REAL)rcRail.left, (Gdiplus::REAL)rcRail.top,
			(Gdiplus::REAL)rcRail.Width(), (Gdiplus::REAL)rcRail.Height());
	}
	CSkinMgr::DrawLine(g, m_clr.line, 1, S(kRailW) - 1, 0, S(kRailW) - 1, S(kH));

	
	CRect rcLogo(S(kPad - 14), S(30), S(kPad - 14 + 34), S(64));
	if (m_pAppIcon != NULL) {
		DrawDibScaled(dc, m_pAppIcon, rcLogo, m_clr.rail.ToCOLORREF());
	}
	else if (m_pLogo) {
		DrawDibScaled(dc, m_pLogo, rcLogo, m_clr.rail.ToCOLORREF());
	}
	CSkinMgr* pSkin = CSkinMgr::Get();
	const int nBrandX = S(kPad + 28);
	const int nBrandR = S(kRailW - kRailPadR);
	const int nBrandTop = S(30);
	int nBrandTitleW = 0, nBrandTitleH = 0;
	CSkinMgr::MeasureText(g, L"ArkoPDF", pSkin->m_csFontMain, F(14.0f),
		Gdiplus::FontStyleBold, nBrandTitleW, nBrandTitleH);
	if (nBrandTitleH < S(18)) nBrandTitleH = S(18);
	CSkinMgr::DrawText(g, L"ArkoPDF",
		Gdiplus::RectF((Gdiplus::REAL)nBrandX, (Gdiplus::REAL)nBrandTop,
			(Gdiplus::REAL)(nBrandR - nBrandX), (Gdiplus::REAL)nBrandTitleH),
		FALSE, TRUE, TRUE, m_clr.text, pSkin->m_csFontMain, F(14.0f),
		Gdiplus::FontStyleBold, FALSE, TRUE);

	
	
	
	const int nSubTitleTop = nBrandTop + nBrandTitleH + S(6);
	CSkinMgr::DrawText(g, m_csRailSub,
		Gdiplus::RectF((Gdiplus::REAL)nBrandX, (Gdiplus::REAL)nSubTitleTop,
			(Gdiplus::REAL)(nBrandR - nBrandX), (Gdiplus::REAL)S(20)),
		FALSE, TRUE, TRUE, m_clr.muted, pSkin->m_csFontMain, F(11.0f),
		Gdiplus::FontStyleRegular, FALSE, TRUE);

	
	
	
	const int nTextX = S(kPad + 38);
	const int nTextR = S(kRailW - kRailPadR);
	const float fTextW = (float)(nTextR - nTextX);
	float fTitlePt = 13.0f;
	{
		int nMaxW = 0;
		for (int i = 0; i < 3; ++i) {
			int w = 0, h = 0;
			CSkinMgr::MeasureText(g, m_csStepT[i], CSkinMgr::Get()->m_csFontMain,
				F(13.0f), Gdiplus::FontStyleBold, w, h);
			if (w > nMaxW) nMaxW = w;
		}
		if (nMaxW > fTextW && nMaxW > 0)
			fTitlePt = 13.0f * fTextW / (float)nMaxW;
		if (fTitlePt < 9.0f) fTitlePt = 9.0f;
	}

	
	for (int i = 0; i < 3; ++i) {
		const CRect rc = RcStep(i);
		const BOOL bOn = (i + 1 == m_nPage);
		const BOOL bDone = (i + 1 < m_nPage);
		const int cx = rc.left + S(14);
		const int cy = rc.top + S(16);
		Gdiplus::Color dotFill = m_clr.rail;
		Gdiplus::Color dotBorder = m_clr.line;
		Gdiplus::Color dotText = m_clr.muted;
		if (bOn) {
			dotFill = m_clr.accent;
			dotBorder = m_clr.accent;
			dotText = m_clr.white;
		}
		else if (bDone) {
			dotFill = Mix(m_clr.rail, m_clr.accent, 0.15f);
			dotBorder = Mix(m_clr.line, m_clr.accent, 0.45f);
			dotText = m_clr.accent;
		}
		Gdiplus::SolidBrush brDot(dotFill);
		g.FillEllipse(&brDot, (Gdiplus::REAL)(cx - S(14)), (Gdiplus::REAL)(cy - S(14)),
			(Gdiplus::REAL)S(28), (Gdiplus::REAL)S(28));
		Gdiplus::Pen penDot(dotBorder, 1.6f * m_fScale);
		g.DrawEllipse(&penDot, (Gdiplus::REAL)(cx - S(14)), (Gdiplus::REAL)(cy - S(14)),
			(Gdiplus::REAL)S(28), (Gdiplus::REAL)S(28));
		CString csNo;
		csNo.Format(L"%d", i + 1);
		CSkinMgr::DrawText(g, csNo, Gdiplus::RectF((Gdiplus::REAL)(cx - S(14)), (Gdiplus::REAL)(cy - S(14)),
			(Gdiplus::REAL)S(28), (Gdiplus::REAL)S(28)), TRUE, TRUE, TRUE, dotText,
			CSkinMgr::Get()->m_csFontMain, F(12.0f), Gdiplus::FontStyleBold);

		CSkinMgr::DrawText(g, m_csStepT[i],
			Gdiplus::RectF((Gdiplus::REAL)nTextX, (Gdiplus::REAL)(rc.top + S(2)),
				fTextW, (Gdiplus::REAL)S(20)),
			FALSE, TRUE, TRUE, bOn ? m_clr.text : m_clr.muted,
			CSkinMgr::Get()->m_csFontMain, F(fTitlePt),
			bOn ? Gdiplus::FontStyleBold : Gdiplus::FontStyleRegular, FALSE, TRUE);
		CSkinMgr::DrawText(g, m_csStepD[i],
			Gdiplus::RectF((Gdiplus::REAL)nTextX, (Gdiplus::REAL)(rc.top + S(24)),
				fTextW, (Gdiplus::REAL)S(40)),
			FALSE, TRUE, FALSE, m_clr.muted, CSkinMgr::Get()->m_csFontMain, F(11.0f),
			Gdiplus::FontStyleRegular, FALSE, TRUE);
	}

	
	CRect rcFoot(S(kPad), S(kH - 92), S(kRailW - 18), S(kH - 30));
	CSkinMgr::DrawLine(g, m_clr.line, 1, S(kPad), S(kH - 104), S(kRailW - 18), S(kH - 104));
	CSkinMgr::DrawText(g, m_csRailFoot, Gdiplus::RectF((Gdiplus::REAL)rcFoot.left, (Gdiplus::REAL)rcFoot.top,
		(Gdiplus::REAL)rcFoot.Width(), (Gdiplus::REAL)rcFoot.Height()),
		FALSE, TRUE, FALSE, m_clr.muted, CSkinMgr::Get()->m_csFontMain, F(11.0f),
		Gdiplus::FontStyleRegular);
}

void CFirstRunWizard::DrawFooter(Gdiplus::Graphics& g)
{
	CSkinMgr::DrawLine(g, m_clr.line, 1, S(kContentL), S(kFootY), S(kContentR), S(kFootY));
	if (m_nPage > 1) {
		DrawBtn(g, RcBtnBack(), m_csBack, FALSE, m_bHoverBack, TRUE);
	}
	if (m_nPage < 3) {
		DrawBtn(g, RcBtnSkip(), m_csSkip, FALSE, m_bHoverSkip, FALSE);
		DrawBtn(g, RcBtnNext(), m_csNext, TRUE, m_bHoverNext, FALSE);
	}
	else {
		DrawBtn(g, RcBtnNext(), m_csDone, TRUE, m_bHoverNext, FALSE);
	}
	
	{
		const CRect rc = RcClose();
		if (m_bHoverClose) {
			Gdiplus::SolidBrush brHov(m_clr.tileHover);
			g.FillEllipse(&brHov, (Gdiplus::REAL)rc.left, (Gdiplus::REAL)rc.top,
				(Gdiplus::REAL)rc.Width(), (Gdiplus::REAL)rc.Height());
		}
		Gdiplus::Pen pen(m_clr.muted, 1.6f * m_fScale);
		g.DrawLine(&pen, (Gdiplus::REAL)(rc.left + S(7)), (Gdiplus::REAL)(rc.top + S(7)),
			(Gdiplus::REAL)(rc.right - S(7)), (Gdiplus::REAL)(rc.bottom - S(7)));
		g.DrawLine(&pen, (Gdiplus::REAL)(rc.right - S(7)), (Gdiplus::REAL)(rc.top + S(7)),
			(Gdiplus::REAL)(rc.left + S(7)), (Gdiplus::REAL)(rc.bottom - S(7)));
	}
}


void CFirstRunWizard::DrawPage1(Gdiplus::Graphics& g, CDC& dc)
{
	CSkinMgr::DrawText(g, m_csP1Title, (float)S(kContentL), (float)S(36), m_clr.text,
		CSkinMgr::Get()->m_csFontMain, F(21.0f), Gdiplus::FontStyleBold);
	CSkinMgr::DrawText(g, m_csP1Sub, Gdiplus::RectF((Gdiplus::REAL)S(kContentL), (Gdiplus::REAL)S(74),
		(Gdiplus::REAL)(S(kContentR) - S(kContentL)), (Gdiplus::REAL)S(50)),
		FALSE, TRUE, FALSE, m_clr.muted, CSkinMgr::Get()->m_csFontMain, F(13.0f),
		Gdiplus::FontStyleRegular);

	CSkinMgr::DrawText(g, m_csP1Label, (float)S(kContentL), (float)S(124), m_clr.muted,
		CSkinMgr::Get()->m_csFontMain, F(13.0f), Gdiplus::FontStyleRegular);

	
	const CRect rcModes(S(kContentL), S(156), S(kContentR), S(204));
	CSkinMgr::DrawRoundRect(g, rcModes, S(26), 1.0f, Mix(m_clr.line, m_clr.accent, 0.4f), TRUE, m_clr.bg);
	CSkinMgr* pSkin = CSkinMgr::Get();
	const int nSelMode = pSkin->GetThemeMode();
	for (int i = 0; i < 3; ++i) {
		const CRect rcSeg = RcModeSeg(i);
		const BOOL bSel = (i == nSelMode);
		if (bSel) {
			CSkinMgr::DrawRoundRect(g, rcSeg, S(22), 1.0f, m_clr.accent, TRUE, m_clr.accent);
		}
		const Gdiplus::Color clr = bSel ? m_clr.white : m_clr.muted;
		const CString cs = (i == 0) ? m_csLight : (i == 1) ? m_csDark : m_csDevice;
		CSkinMgr::DrawText(g, cs, Gdiplus::RectF((Gdiplus::REAL)rcSeg.left, (Gdiplus::REAL)rcSeg.top,
			(Gdiplus::REAL)rcSeg.Width(), (Gdiplus::REAL)rcSeg.Height()),
			TRUE, TRUE, TRUE, clr, pSkin->m_csFontMain, F(13.0f),
			bSel ? Gdiplus::FontStyleBold : Gdiplus::FontStyleRegular);
	}

	
	const int nPresets = CSkinMgr::GetPresetThemeCount();
	const BOOL bCustom = pSkin->IsUsingCustomAccent();
	for (int i = 0; i <= nPresets; ++i) {
		const CRect rc = RcTile(i);
		const BOOL bHover = (m_nHoverTile == i);
		Gdiplus::SolidBrush brTile(bHover ? m_clr.tileHover : m_clr.tile);
		g.FillRectangle(&brTile, (Gdiplus::REAL)rc.left, (Gdiplus::REAL)rc.top,
			(Gdiplus::REAL)rc.Width(), (Gdiplus::REAL)rc.Height());

		const int r = S(22);
		const float cx = (float)rc.CenterPoint().x;
		const float cy = (float)rc.CenterPoint().y;
		Gdiplus::RectF rfCircle(cx - r, cy - r, (float)(r * 2), (float)(r * 2));
		BOOL bSel = FALSE;
		Gdiplus::Color clrCheck = m_clr.accent;
		if (i < nPresets) {
			const int nTheme = CSkinMgr::GetPresetTheme(i);
			Gdiplus::Color top = CSkinMgr::GetThemeTop(nTheme);
			Gdiplus::Color left = CSkinMgr::GetThemeAccent(nTheme);
			Gdiplus::Color right = CSkinMgr::GetThemeRight(nTheme);
			Gdiplus::SolidBrush brTop(top), brLeft(left), brRight(right);
			g.FillPie(&brTop, rfCircle.X, rfCircle.Y, rfCircle.Width, rfCircle.Height, 180.0f, 180.0f);
			g.FillPie(&brLeft, rfCircle.X, rfCircle.Y, rfCircle.Width, rfCircle.Height, 90.0f, 90.0f);
			g.FillPie(&brRight, rfCircle.X, rfCircle.Y, rfCircle.Width, rfCircle.Height, 0.0f, 90.0f);
			bSel = !bCustom && (pSkin->GetThemeId() == nTheme);
			clrCheck = left;
		}
		else {
			Gdiplus::SolidBrush br(Gdiplus::Color(255, 164, 201, 255));
			g.FillEllipse(&br, rfCircle.X, rfCircle.Y, rfCircle.Width, rfCircle.Height);
			Gdiplus::Pen pen(Gdiplus::Color(255, 95, 99, 104), 1.4f * m_fScale);
			g.DrawLine(&pen, cx - S(7), cy, cx + S(7), cy);
			g.DrawLine(&pen, cx, cy - S(7), cx, cy + S(7));
			bSel = bCustom;
			
			Gdiplus::SolidBrush brDot(pSkin->GetAccentColor());
			g.FillEllipse(&brDot, cx + S(6), cy + S(6), (Gdiplus::REAL)S(12), (Gdiplus::REAL)S(12));
		}
		if (bSel) {
			const int rc2 = S(9);
			Gdiplus::SolidBrush brCheck(clrCheck);
			g.FillEllipse(&brCheck, cx + (float)(r - rc2), cy - (float)(r + rc2),
				(Gdiplus::REAL)S(20), (Gdiplus::REAL)S(20));
			Gdiplus::Pen penCheck(m_clr.white, 2.0f * m_fScale);
			penCheck.SetStartCap(Gdiplus::LineCapRound);
			penCheck.SetEndCap(Gdiplus::LineCapRound);
			g.DrawLine(&penCheck, cx + (float)(r - rc2) + 4 * m_fScale, cy - (float)(r + rc2) + 6 * m_fScale,
				cx + (float)(r - rc2) + 9 * m_fScale, cy - (float)(r + rc2) + 12 * m_fScale);
			g.DrawLine(&penCheck, cx + (float)(r - rc2) + 9 * m_fScale, cy - (float)(r + rc2) + 12 * m_fScale,
				cx + (float)(r - rc2) + 16 * m_fScale, cy - (float)(r + rc2) + 3 * m_fScale);
		}
	}

	
	if (m_bCustomOpen) {
		const CRect rcBar = RcHueBar();
		Gdiplus::Rect gr(rcBar.left, rcBar.top, rcBar.Width(), rcBar.Height());
		Gdiplus::LinearGradientBrush lg(gr, Gdiplus::Color(255, 255, 0, 0),
			Gdiplus::Color(255, 255, 0, 0), Gdiplus::LinearGradientModeHorizontal);
		Gdiplus::Color colors[7] = {
			Gdiplus::Color(255, 255, 0, 0), Gdiplus::Color(255, 255, 255, 0),
			Gdiplus::Color(255, 0, 255, 0), Gdiplus::Color(255, 0, 255, 255),
			Gdiplus::Color(255, 0, 0, 255), Gdiplus::Color(255, 255, 0, 255),
			Gdiplus::Color(255, 255, 0, 0)
		};
		Gdiplus::REAL pos[7] = { 0.0f, 1.0f / 6, 2.0f / 6, 3.0f / 6, 4.0f / 6, 5.0f / 6, 1.0f };
		lg.SetInterpolationColors(colors, pos, 7);
		CSkinMgr::DrawRoundRect(g, rcBar, S(11), 1.0f, m_clr.line, TRUE, m_clr.bg);
		g.FillRectangle(&lg, (Gdiplus::REAL)(rcBar.left + 1), (Gdiplus::REAL)(rcBar.top + 1),
			(Gdiplus::REAL)(rcBar.Width() - 2), (Gdiplus::REAL)(rcBar.Height() - 2));
		const int knx = rcBar.left + rcBar.Width() * m_nHue / 360;
		Gdiplus::SolidBrush brKnob(m_clr.white);
		Gdiplus::Pen penKnob(m_clr.text, 1.4f * m_fScale);
		g.FillEllipse(&brKnob, (Gdiplus::REAL)(knx - S(7)), (Gdiplus::REAL)(rcBar.top - S(5)),
			(Gdiplus::REAL)S(14), (Gdiplus::REAL)S(14));
		g.DrawEllipse(&penKnob, (Gdiplus::REAL)(knx - S(7)), (Gdiplus::REAL)(rcBar.top - S(5)),
			(Gdiplus::REAL)S(14), (Gdiplus::REAL)S(14));
	}

	
	const CRect rcSw = RcFollowSwitch();
	CSkinMgr::DrawText(g, m_csFollow, (float)S(kContentL), (float)S(376), m_clr.muted,
		pSkin->m_csFontMain, F(13.0f), Gdiplus::FontStyleRegular);
	CSkinMgr::DrawRoundRect(g, rcSw, S(11), 1.0f, m_clr.line, TRUE,
		(pSkin->GetThemeMode() == CSkinMgr::ThemeDevice) ? m_clr.accent : m_clr.line);
	if (pSkin->GetThemeMode() == CSkinMgr::ThemeDevice) {
		Gdiplus::SolidBrush br(m_clr.white);
		g.FillEllipse(&br, (Gdiplus::REAL)(rcSw.right - S(19)), (Gdiplus::REAL)(rcSw.top + S(3)),
			(Gdiplus::REAL)S(16), (Gdiplus::REAL)S(16));
	}
	else {
		Gdiplus::SolidBrush br(m_clr.white);
		g.FillEllipse(&br, (Gdiplus::REAL)(rcSw.left + S(3)), (Gdiplus::REAL)(rcSw.top + S(3)),
			(Gdiplus::REAL)S(16), (Gdiplus::REAL)S(16));
	}

	
	const CRect rcR = RcRestore();
	CSkinMgr::DrawRoundRect(g, rcR, S(8), 1.0f,
		m_bHoverRestore ? Mix(m_clr.line, m_clr.accent, 0.5f) : m_clr.line, TRUE, m_clr.bg);
	CSkinMgr::DrawText(g, m_csRestore, Gdiplus::RectF((Gdiplus::REAL)rcR.left, (Gdiplus::REAL)rcR.top,
		(Gdiplus::REAL)rcR.Width(), (Gdiplus::REAL)rcR.Height()), TRUE, TRUE, TRUE,
		m_bHoverRestore ? m_clr.accent : m_clr.muted, pSkin->m_csFontMain, F(12.0f),
		Gdiplus::FontStyleRegular);
}


void CFirstRunWizard::DrawMock(Gdiplus::Graphics& g, CDC& dc, const CRect& rcMock)
{
	CSkinMgr* pSkin = CSkinMgr::Get();
	
	CSkinMgr::DrawRoundRect(g, rcMock, S(10), 1.0f, m_clr.line, TRUE, m_clr.bg);
	const CRect rcIn(rcMock.left + 1, rcMock.top + 1, rcMock.right - 1, rcMock.bottom - 1);

	
	const int nTitleH = S(28);
	CRect rcTitle(rcIn.left, rcIn.top, rcIn.right, rcIn.top + nTitleH);
	{
		Gdiplus::SolidBrush br(m_clr.chrome);
		g.FillRectangle(&br, (Gdiplus::REAL)rcTitle.left, (Gdiplus::REAL)rcTitle.top,
			(Gdiplus::REAL)rcTitle.Width(), (Gdiplus::REAL)rcTitle.Height());
	}
	if (m_pLogo) {
		CRect rcLogo(rcTitle.left + S(8), rcTitle.top + S(6), rcTitle.left + S(8) + S(16), rcTitle.top + S(6) + S(16));
		DrawDibScaled(dc, m_pLogo, rcLogo, m_clr.chrome.ToCOLORREF());
	}
	{
		CRect rcTab(rcTitle.left + S(32), rcTitle.top + S(5), rcTitle.left + S(114), rcTitle.top + S(23));
		Gdiplus::SolidBrush brTab(Gdiplus::Color(255, 52, 56, 63));
		g.FillRectangle(&brTab, (Gdiplus::REAL)rcTab.left, (Gdiplus::REAL)rcTab.top,
			(Gdiplus::REAL)rcTab.Width(), (Gdiplus::REAL)rcTab.Height());
		CSkinMgr::DrawText(g, L"document.pdf", Gdiplus::RectF((Gdiplus::REAL)(rcTab.left + S(7)),
			(Gdiplus::REAL)rcTab.top, (Gdiplus::REAL)(rcTab.Width() - S(10)), (Gdiplus::REAL)rcTab.Height()),
			FALSE, TRUE, TRUE, Gdiplus::Color(255, 201, 204, 210), pSkin->m_csFontMain, F(8.0f),
			Gdiplus::FontStyleRegular);
	}
	
	{
		int x = rcTitle.right - S(8);
		for (int i = 4; i >= 0; --i) {
			CRect rcI(x - S(10), rcTitle.top + S(9), x, rcTitle.top + S(19));
			DrawDibScaled(dc, m_pTbIcons[i], rcI, m_clr.chrome.ToCOLORREF());
			x -= S(10) + S(6);
		}
	}

	const BOOL bModern = (m_nLayout == 1);
	int nBodyTop = rcTitle.bottom;

	
	if (!bModern) {
		const int nToolH = S(32);
		CRect rcTool(rcIn.left, rcTitle.bottom, rcIn.right, rcTitle.bottom + nToolH);
		{
			Gdiplus::SolidBrush br(m_clr.chrome2);
			g.FillRectangle(&br, (Gdiplus::REAL)rcTool.left, (Gdiplus::REAL)rcTool.top,
				(Gdiplus::REAL)rcTool.Width(), (Gdiplus::REAL)rcTool.Height());
		}
		const Gdiplus::Color clrChromeText(255, 154, 160, 169);
		CSkinMgr::DrawText(g, L"File", (float)(rcTool.left + S(12)),
			(float)(rcTool.top + S(9)), clrChromeText, pSkin->m_csFontMain, F(9.0f),
			Gdiplus::FontStyleRegular);
		DrawChevron(g, rcTool.left + S(34), rcTool.top + S(17), clrChromeText);

		int xi = rcTool.left + S(46);
		for (int i = 0; i < 5; ++i) {
			CRect rcI(xi, rcTool.top + S(8), xi + S(16), rcTool.top + S(24));
			DrawDibScaled(dc, m_pFileIcons[i], rcI, m_clr.chrome2.ToCOLORREF());
			xi += S(22);
		}

		
		const wchar_t* tabs[7] = { L"Read", L"Edit", L"Comment", L"Convert", L"Organize", L"Protect", L"Tool" };
		int nTextW[7];
		int nTotal = 0;
		for (int i = 0; i < 7; ++i) {
			int w = 0, h = 0;
			CSkinMgr::MeasureText(g, tabs[i], pSkin->m_csFontMain, F(9.0f), Gdiplus::FontStyleRegular, w, h);
			nTextW[i] = w;
			nTotal += w;
		}
		const int gap = S(16);
		nTotal += gap * 6;
		int xt = (rcTool.left + rcTool.right - nTotal) / 2;
		for (int i = 0; i < 7; ++i) {
			Gdiplus::Color clr = (i == 0) ? Gdiplus::Color(255, 236, 238, 242) : clrChromeText;
			CSkinMgr::DrawText(g, tabs[i], (float)xt, (float)(rcTool.top + S(9)), clr,
				pSkin->m_csFontMain, F(9.0f), Gdiplus::FontStyleRegular);
			if (i == 0) {
				CSkinMgr::DrawLine(g, m_clr.accent, S(2), xt - S(2), rcTool.bottom - S(4),
					xt + nTextW[i] + S(2), rcTool.bottom - S(4));
			}
			xt += nTextW[i] + gap;
		}
		
		CSkinMgr::DrawText(g, L"110%", (float)(rcTool.right - S(58)), (float)(rcTool.top + S(9)),
			clrChromeText, pSkin->m_csFontMain, F(9.0f), Gdiplus::FontStyleRegular);
		DrawChevron(g, rcTool.right - S(18), rcTool.top + S(17), clrChromeText);
		nBodyTop = rcTool.bottom;
	}

	
	CRect rcBody(rcIn.left, nBodyTop, rcIn.right, rcIn.bottom);
	{
		Gdiplus::SolidBrush br(m_clr.viewBg);
		g.FillRectangle(&br, (Gdiplus::REAL)rcBody.left, (Gdiplus::REAL)rcBody.top,
			(Gdiplus::REAL)rcBody.Width(), (Gdiplus::REAL)rcBody.Height());
	}
	
	const int nNavW = S(34);
	CRect rcNav(rcBody.left, rcBody.top, rcBody.left + nNavW, rcBody.bottom);
	{
		Gdiplus::SolidBrush br(m_clr.chrome2);
		g.FillRectangle(&br, (Gdiplus::REAL)rcNav.left, (Gdiplus::REAL)rcNav.top,
			(Gdiplus::REAL)rcNav.Width(), (Gdiplus::REAL)rcNav.Height());
	}
	int yNav = rcNav.top + S(10);
	for (int i = 0; i < 6; ++i) {
		CRect rcI(rcNav.left + S(9), yNav, rcNav.left + S(9) + S(16), yNav + S(16));
		if (i == 0) {
			CSkinMgr::DrawRoundRect(g, CRect(rcI.left - S(4), rcI.top - S(4), rcI.right + S(4), rcI.bottom + S(4)),
				S(5), 1.0f, Gdiplus::Color(255, 70, 76, 86), TRUE, Gdiplus::Color(255, 70, 76, 86));
		}
		DrawDibScaled(dc, m_pNavIcons[i], rcI, m_clr.chrome2.ToCOLORREF());
		yNav += S(28);
	}

	
	CRect rcView(rcNav.right, rcBody.top, rcBody.right, rcBody.bottom);
	
	const int nPageW = S(190);
	const int nPageH = rcView.Height() - S(80);
	CRect rcPage(rcView.left + (rcView.Width() - nPageW) / 2, rcView.top + S(56),
		rcView.left + (rcView.Width() + nPageW) / 2, rcView.top + S(56) + nPageH);
	{
		Gdiplus::SolidBrush brPage(Gdiplus::Color(255, 255, 255, 255));
		g.FillRectangle(&brPage, (Gdiplus::REAL)rcPage.left, (Gdiplus::REAL)rcPage.top,
			(Gdiplus::REAL)rcPage.Width(), (Gdiplus::REAL)rcPage.Height());
		Gdiplus::Pen penPage(Gdiplus::Color(255, 225, 227, 232), 1.0f);
		g.DrawRectangle(&penPage, (Gdiplus::REAL)rcPage.left, (Gdiplus::REAL)rcPage.top,
			(Gdiplus::REAL)rcPage.Width(), (Gdiplus::REAL)rcPage.Height());
		const int widths[5] = { 80, 92, 70, 86, 60 };
		int yy = rcPage.top + S(18);
		for (int i = 0; i < 5; ++i) {
			Gdiplus::SolidBrush brLine(Gdiplus::Color(255, 232, 234, 238));
			g.FillRectangle(&brLine, (Gdiplus::REAL)(rcPage.left + S(18)), (Gdiplus::REAL)yy,
				(Gdiplus::REAL)((rcPage.Width() - S(36)) * widths[i] / 100), (Gdiplus::REAL)S(5));
			yy += S(16);
		}
	}

	
	{
		const int nIconW = S(18);
		const int nGap = S(6);
		const int nBarW = 7 * nIconW + 6 * nGap + S(16);
		const int nBarH = S(26);
		CRect rcBar(rcView.left + (rcView.Width() - nBarW) / 2, rcView.top + S(12),
			rcView.left + (rcView.Width() + nBarW) / 2, rcView.top + S(12) + nBarH);
		CSkinMgr::DrawRoundRect(g, rcBar, S(7), 1.0f, m_clr.pillLine, TRUE, m_clr.pill);
		int xb = rcBar.left + S(8);
		for (int i = 0; i < 7; ++i) {
			CRect rcI(xb, rcBar.top + S(5), xb + S(16), rcBar.top + S(5) + S(16));
			if (i == 2) {
				CSkinMgr::DrawRoundRect(g, rcI, S(4), 1.0f, m_clr.accent, TRUE, m_clr.accent);
			}
			DrawDibScaled(dc, m_pReadIcons[i], rcI, (i == 2) ? m_clr.accent.ToCOLORREF() : m_clr.pill.ToCOLORREF());
			xb += S(18) + S(6);
		}
	}

	
	if (bModern) {
		const int nBarH = S(26);
		int xf = rcView.left + S(14);
		
		{
			CRect rcF(xf, rcView.top + S(12), xf + S(66), rcView.top + S(12) + nBarH);
			CSkinMgr::DrawRoundRect(g, rcF, S(7), 1.0f, m_clr.pillLine, TRUE, m_clr.pill);
			int xI = rcF.left + S(8);
			for (int i = 0; i < 3; ++i) {
				CRect rcI(xI, rcF.top + S(5), xI + S(16), rcF.top + S(5) + S(16));
				DrawDibScaled(dc, m_pFileIcons[i], rcI, m_clr.pill.ToCOLORREF());
				xI += S(18);
			}
			xf = rcF.right + S(8);
		}
		
		{
			CRect rcT(xf, rcView.top + S(12), xf + S(84), rcView.top + S(12) + nBarH);
			CSkinMgr::DrawRoundRect(g, rcT, S(7), 1.0f, m_clr.pillLine, TRUE, m_clr.pill);
			CRect rcI(rcT.left + S(8), rcT.top + S(5), rcT.left + S(8) + S(16), rcT.top + S(5) + S(16));
			DrawDibScaled(dc, m_pReadIcons[0], rcI, m_clr.pill.ToCOLORREF());
			CSkinMgr::DrawText(g, L"Read", (float)(rcT.left + S(30)), (float)(rcT.top + S(7)),
				Gdiplus::Color(255, 201, 204, 210), pSkin->m_csFontMain, F(9.0f),
				Gdiplus::FontStyleRegular);
			DrawChevron(g, rcT.right - S(14), rcT.top + S(13), Gdiplus::Color(255, 154, 160, 169));
		}
		
		{
			CRect rcZ(rcView.right - S(14) - S(72), rcView.top + S(12),
				rcView.right - S(14), rcView.top + S(12) + nBarH);
			CSkinMgr::DrawRoundRect(g, rcZ, S(7), 1.0f, m_clr.pillLine, TRUE, m_clr.pill);
			CSkinMgr::DrawText(g, L"110%", (float)(rcZ.left + S(10)), (float)(rcZ.top + S(7)),
				Gdiplus::Color(255, 201, 204, 210), pSkin->m_csFontMain, F(9.0f),
				Gdiplus::FontStyleRegular);
			DrawChevron(g, rcZ.right - S(14), rcZ.top + S(13), Gdiplus::Color(255, 154, 160, 169));
		}
	}
}

void CFirstRunWizard::DrawPage2(Gdiplus::Graphics& g, CDC& dc)
{
	CSkinMgr* pSkin = CSkinMgr::Get();
	CSkinMgr::DrawText(g, m_csP2Title, (float)S(kContentL), (float)S(36), m_clr.text,
		pSkin->m_csFontMain, F(21.0f), Gdiplus::FontStyleBold);
	CSkinMgr::DrawText(g, m_csP2Sub, Gdiplus::RectF((Gdiplus::REAL)S(kContentL), (Gdiplus::REAL)S(74),
		(Gdiplus::REAL)(S(kContentR) - S(kContentL)), (Gdiplus::REAL)S(48)),
		FALSE, TRUE, FALSE, m_clr.muted, pSkin->m_csFontMain, F(13.0f), Gdiplus::FontStyleRegular);

	
	{
		const CRect rcBg(S(kContentL - 3), S(127), S(kContentL + 220), S(171));
		CSkinMgr::DrawRoundRect(g, rcBg, S(10), 1.0f, m_clr.line, TRUE, m_clr.tile);
		for (int i = 0; i < 2; ++i) {
			const CRect rc = RcLayoutTab(i);
			const BOOL bSel = (m_nLayout == i);
			if (bSel) {
				CSkinMgr::DrawRoundRect(g, rc, S(8), 1.0f, m_clr.line, TRUE, m_clr.bg);
			}
			CSkinMgr::DrawText(g, i == 0 ? m_csClassic : m_csModern,
				Gdiplus::RectF((Gdiplus::REAL)rc.left, (Gdiplus::REAL)rc.top,
					(Gdiplus::REAL)rc.Width(), (Gdiplus::REAL)rc.Height()),
				TRUE, TRUE, TRUE, bSel ? m_clr.accent : m_clr.muted, pSkin->m_csFontMain,
				F(13.0f), bSel ? Gdiplus::FontStyleBold : Gdiplus::FontStyleRegular);
		}
	}

	DrawMock(g, dc, RcMock());

	CSkinMgr::DrawText(g, m_nLayout == 1 ? m_csCap2 : m_csCap1,
		Gdiplus::RectF((Gdiplus::REAL)S(kContentL), (Gdiplus::REAL)S(498),
			(Gdiplus::REAL)(S(kContentR) - S(kContentL)), (Gdiplus::REAL)S(50)),
		FALSE, TRUE, FALSE, m_clr.muted, pSkin->m_csFontMain, F(12.0f), Gdiplus::FontStyleRegular);
}


void CFirstRunWizard::DrawCard(Gdiplus::Graphics& g, CDC& dc, const CRect& rcCard, int nCard)
{
	CSkinMgr* pSkin = CSkinMgr::Get();
	CSkinMgr::DrawRoundRect(g, rcCard, S(12), 1.0f, m_clr.line, TRUE, m_clr.bg);

	
	CRect rcStage(rcCard.left + S(12), rcCard.top + S(12),
		rcCard.right - S(12), rcCard.top + S(12) + S(132));
	CSkinMgr::DrawRoundRect(g, rcStage, S(8), 1.0f, m_clr.line, TRUE, m_clr.chrome);
	
	const Gdiplus::GraphicsState stClip = g.Save();
	g.SetClip(Gdiplus::Rect(rcStage.left, rcStage.top, rcStage.Width(), rcStage.Height()));

	
	
	CRect rcTitle(rcStage.left, rcStage.top, rcStage.right, rcStage.top + S(30));
	if (m_pLogo) {
		CRect rcLogo(rcTitle.left + S(8), rcTitle.top + S(8), rcTitle.left + S(8) + S(14), rcTitle.top + S(8) + S(14));
		DrawDibScaled(dc, m_pLogo, rcLogo, m_clr.chrome.ToCOLORREF());
	}
	CSkinMgr::DrawText(g, L"document.pdf", (float)(rcTitle.left + S(30)), (float)(rcTitle.top + S(9)),
		Gdiplus::Color(255, 142, 148, 158), pSkin->m_csFontMain, F(8.0f), Gdiplus::FontStyleRegular);

	int xr = rcTitle.right - S(8);
	int nBurgerCenterX = rcTitle.right - S(56);
	int nBurgerTop = rcTitle.top + S(10);
	for (int i = 4; i >= 0; --i) {
		CRect rcI(xr - S(10), rcTitle.top + S(10), xr, rcTitle.top + S(20));
		DrawDibScaled(dc, m_pTbIcons[i], rcI, m_clr.chrome.ToCOLORREF());
		if (i == 1) {
			nBurgerCenterX = (rcI.left + rcI.right) / 2;
			nBurgerTop = rcI.top;
		}
		xr -= S(10) + S(6);
	}

	
	const int nT = (m_nAnimTick * kAnimStepMs + nCard * kAnimStaggerMs) % kAnimCycleMs;
	
	
	const int nTargetIdx = nCard + 1;   

	
	const int nMenuRight = rcTitle.right - S(56);
	CRect rcMenu(rcStage.right - S(8) - S(140), rcTitle.bottom + S(2), rcStage.right - S(8), rcTitle.bottom + S(2) + S(92));
	const BOOL bMenuOpen = (nT >= 500 && nT < 2600);
	if (bMenuOpen) {
		CSkinMgr::DrawRoundRect(g, rcMenu, S(8), 1.0f, Gdiplus::Color(255, 69, 75, 85), TRUE,
			Gdiplus::Color(255, 43, 47, 54));
		for (int i = 0; i < 4; ++i) {
			CRect rcItem(rcMenu.left + S(5), rcMenu.top + S(4) + i * S(20),
				rcMenu.right - S(5), rcMenu.top + S(4) + (i + 1) * S(20));
			const BOOL bHot = (nT >= 1800 && nT < 2400 && i == nTargetIdx);
			if (bHot) {
				CSkinMgr::DrawRoundRect(g, rcItem, S(5), 1.0f, m_clr.accent, TRUE, m_clr.accent);
			}
			CSkinMgr::DrawText(g, m_csMenu[i], Gdiplus::RectF((Gdiplus::REAL)(rcItem.left + S(8)),
				(Gdiplus::REAL)rcItem.top, (Gdiplus::REAL)(rcItem.Width() - S(10)), (Gdiplus::REAL)rcItem.Height()),
				FALSE, TRUE, TRUE, bHot ? m_clr.white : Gdiplus::Color(255, 195, 200, 209),
				pSkin->m_csFontMain, F(9.0f), Gdiplus::FontStyleRegular);
		}
	}

	
	int cx = nBurgerCenterX;
	int cy = nBurgerTop + S(3);
	const int tx = rcMenu.left + S(70);
	const int ty = rcMenu.top + S(4) + nTargetIdx * S(20) + S(10);
	if (nT >= 1000 && nT < 2400) {
		const int t = min(nT - 1000, 800);
		cx = cx + (tx - cx) * t / 800;
		cy = cy + (ty - cy) * t / 800;
	}
	else if (nT >= 2400 && nT < 2800) {
		const int t = nT - 2400;
		cx = tx + (nBurgerCenterX - tx) * t / 400;
		cy = ty + (nBurgerTop + S(3) - ty) * t / 400;
	}
	{
		Gdiplus::PointF pts[7] = {
			Gdiplus::PointF((Gdiplus::REAL)cx, (Gdiplus::REAL)cy),
			Gdiplus::PointF((Gdiplus::REAL)cx, (Gdiplus::REAL)(cy + S(16))),
			Gdiplus::PointF((Gdiplus::REAL)(cx + S(4)), (Gdiplus::REAL)(cy + S(12))),
			Gdiplus::PointF((Gdiplus::REAL)(cx + S(8)), (Gdiplus::REAL)(cy + S(18))),
			Gdiplus::PointF((Gdiplus::REAL)(cx + S(11)), (Gdiplus::REAL)(cy + S(16))),
			Gdiplus::PointF((Gdiplus::REAL)(cx + S(7)), (Gdiplus::REAL)(cy + S(10))),
			Gdiplus::PointF((Gdiplus::REAL)(cx + S(12)), (Gdiplus::REAL)(cy + S(10))),
		};
		Gdiplus::SolidBrush brCursor(Gdiplus::Color(255, 255, 255, 255));
		g.FillPolygon(&brCursor, pts, 7);
		Gdiplus::Pen penCursor(Gdiplus::Color(255, 60, 62, 66), 1.0f * m_fScale);
		g.DrawPolygon(&penCursor, pts, 7);
	}

	g.Restore(stClip);

	
	CSkinMgr::DrawText(g, m_csCardT[nCard], Gdiplus::RectF((Gdiplus::REAL)(rcCard.left + S(14)),
		(Gdiplus::REAL)(rcCard.top + S(150)), (Gdiplus::REAL)(rcCard.Width() - S(28)), (Gdiplus::REAL)S(34)),
		FALSE, TRUE, FALSE, m_clr.text, pSkin->m_csFontMain, F(10.5f), Gdiplus::FontStyleBold);
	CSkinMgr::DrawText(g, m_csCardD[nCard], Gdiplus::RectF((Gdiplus::REAL)(rcCard.left + S(14)),
		(Gdiplus::REAL)(rcCard.top + S(186)), (Gdiplus::REAL)(rcCard.Width() - S(28)), (Gdiplus::REAL)S(58)),
		FALSE, TRUE, FALSE, m_clr.muted, pSkin->m_csFontMain, F(10.5f), Gdiplus::FontStyleRegular);
}

void CFirstRunWizard::DrawPage3(Gdiplus::Graphics& g, CDC& dc)
{
	CSkinMgr* pSkin = CSkinMgr::Get();
	CSkinMgr::DrawText(g, m_csP3Title, (float)S(kContentL), (float)S(36), m_clr.text,
		pSkin->m_csFontMain, F(21.0f), Gdiplus::FontStyleBold);
	CSkinMgr::DrawText(g, m_csP3Sub, Gdiplus::RectF((Gdiplus::REAL)S(kContentL), (Gdiplus::REAL)S(74),
		(Gdiplus::REAL)(S(kContentR) - S(kContentL)), (Gdiplus::REAL)S(42)),
		FALSE, TRUE, FALSE, m_clr.muted, pSkin->m_csFontMain, F(13.0f), Gdiplus::FontStyleRegular);

	const int nW = (S(kContentR) - S(kContentL) - 2 * S(14)) / 3;
	for (int i = 0; i < 3; ++i) {
		CRect rc(S(kContentL) + i * (nW + S(14)), S(126), S(kContentL) + i * (nW + S(14)) + nW, S(126 + 246));
		DrawCard(g, dc, rc, i);
	}
}

void CFirstRunWizard::OnPaint()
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
	memDC.SetBkMode(TRANSPARENT);

	
	memDC.FillSolidRect(&rcClient, m_clr.bg.ToCOLORREF());
	{
		Gdiplus::SolidBrush brBg(m_clr.bg);
		g.FillRectangle(&brBg, 0.0f, 0.0f, (Gdiplus::REAL)rcClient.Width(), (Gdiplus::REAL)rcClient.Height());
		CRect rcB(rcClient);
		rcB.DeflateRect(1, 1, 1, 1);
		CSkinMgr::DrawRoundRect(g, rcB, S(15), 1.0f, m_clr.line, TRUE, m_clr.bg);
	}

	DrawRail(g, memDC);
	switch (m_nPage) {
	case 1: DrawPage1(g, memDC); break;
	case 2: DrawPage2(g, memDC); break;
	default: DrawPage3(g, memDC); break;
	}
	DrawFooter(g);

	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	memDC.SelectObject(pOld);
}


void CFirstRunWizard::GoPage(int n)
{
	if (n < 1) n = 1;
	if (n > 3) n = 3;
	if (n != m_nPage) {
		m_nPage = n;
		InvalidateRect(NULL, FALSE);
	}
}

void CFirstRunWizard::ApplyLayout(int nLayout)
{
	m_nLayout = (nLayout == 1) ? 1 : 0;
	CAmdEdt_RegisterMgr reg;
	reg.WriteProfileInt(kRegSection, kRegLayout, m_nLayout);

	
	CStringA body;
	if (m_nLayout == 1) {
		body = "{\"config\":{\"layout\":{\"file_group_float\":true,"
			"\"tab_group_float\":true,\"zoom_group_float\":true}}}";
	}
	else {
		body = "{\"config\":{\"layout\":{\"file_group_float\":false,"
			"\"tab_group_float\":false,\"zoom_group_float\":false}}}";
	}
	amdfloatbars::ApplyFromConfigBody(body);
	InvalidateRect(NULL, FALSE);
}

void CFirstRunWizard::Finish(BOOL bMarkDone)
{
	if (bMarkDone) {
		amdfirstrun::MarkDone();
	}
	CloseWizard();
}

void CFirstRunWizard::OnLButtonDown(UINT nFlags, CPoint point)
{
	SetFocus();
	if (RcClose().PtInRect(point)) {
		Finish(TRUE);
		return;
	}

	
	if (RcBtnNext().PtInRect(point)) {
		if (m_nPage < 3) {
			GoPage(m_nPage + 1);
		}
		else {
			Finish(TRUE);
		}
		return;
	}
	if (m_nPage < 3 && RcBtnSkip().PtInRect(point)) {
		Finish(TRUE);
		return;
	}
	if (m_nPage > 1 && RcBtnBack().PtInRect(point)) {
		GoPage(m_nPage - 1);
		return;
	}

	if (m_nPage == 1) {
		
		for (int i = 0; i < 3; ++i) {
			if (RcModeSeg(i).PtInRect(point)) {
				CSkinMgr::Get()->ApplyTheme(CSkinMgr::Get()->GetThemeId(), i, TRUE, TRUE);
				m_clr = MakeColors(CSkinMgr::Get()->IsDarkMode(), CSkinMgr::Get()->GetAccentColor());
				InvalidateRect(NULL, FALSE);
				return;
			}
		}
		
		const int nPresets = CSkinMgr::GetPresetThemeCount();
		for (int i = 0; i <= nPresets; ++i) {
			if (RcTile(i).PtInRect(point)) {
				if (i < nPresets) {
					CSkinMgr::Get()->SelectTheme(CSkinMgr::GetPresetTheme(i), TRUE, TRUE);
					m_bCustomOpen = FALSE;
				}
				else {
					m_bCustomOpen = !m_bCustomOpen;
				}
				m_clr = MakeColors(CSkinMgr::Get()->IsDarkMode(), CSkinMgr::Get()->GetAccentColor());
				InvalidateRect(NULL, FALSE);
				return;
			}
		}
		
		if (m_bCustomOpen && RcHueBar().PtInRect(point)) {
			m_bDraggingHue = TRUE;
			SetCapture();
			const CRect rc = RcHueBar();
			int hue = (point.x - rc.left) * 360 / max(1, rc.Width());
			if (hue < 0) hue = 0;
			if (hue > 359) hue = 359;
			m_nHue = hue;
			
			int nSector = hue / 60;
			int nF = hue % 60;
			int nQ = 255 * (60 - nF) / 60;
			int nT = 255 * nF / 60;
			BYTE r = 0, gg = 0, b = 0;
			switch (nSector) {
			case 0: r = 255; gg = (BYTE)nT; b = 0; break;
			case 1: r = (BYTE)nQ; gg = 255; b = 0; break;
			case 2: r = 0; gg = 255; b = (BYTE)nT; break;
			case 3: r = 0; gg = (BYTE)nQ; b = 255; break;
			case 4: r = (BYTE)nT; gg = 0; b = 255; break;
			default: r = 255; gg = 0; b = (BYTE)nQ; break;
			}
			CSkinMgr::Get()->SetCustomAccent(Gdiplus::Color(255, r, gg, b), TRUE, TRUE);
			m_clr = MakeColors(CSkinMgr::Get()->IsDarkMode(), CSkinMgr::Get()->GetAccentColor());
			InvalidateRect(NULL, FALSE);
			return;
		}
		
		if (RcFollowSwitch().PtInRect(point)) {
			CSkinMgr* pSkin = CSkinMgr::Get();
			const int nMode = (pSkin->GetThemeMode() == CSkinMgr::ThemeDevice)
				? CSkinMgr::ThemeLight : CSkinMgr::ThemeDevice;
			pSkin->ApplyTheme(pSkin->GetThemeId(), nMode, TRUE, TRUE);
			m_clr = MakeColors(pSkin->IsDarkMode(), pSkin->GetAccentColor());
			InvalidateRect(NULL, FALSE);
			return;
		}
		
		if (RcRestore().PtInRect(point)) {
			CSkinMgr::Get()->RestoreDefaultAppearance(TRUE, TRUE);
			m_bCustomOpen = FALSE;
			m_clr = MakeColors(CSkinMgr::Get()->IsDarkMode(), CSkinMgr::Get()->GetAccentColor());
			InvalidateRect(NULL, FALSE);
			return;
		}
	}
	else if (m_nPage == 2) {
		for (int i = 0; i < 2; ++i) {
			if (RcLayoutTab(i).PtInRect(point)) {
				if (m_nLayout != i) {
					ApplyLayout(i);
				}
				return;
			}
		}
	}

	CWnd::OnLButtonDown(nFlags, point);
}

void CFirstRunWizard::OnLButtonUp(UINT nFlags, CPoint point)
{
	if (m_bDraggingHue) {
		m_bDraggingHue = FALSE;
		ReleaseCapture();
	}
	CWnd::OnLButtonUp(nFlags, point);
}

void CFirstRunWizard::OnMouseMove(UINT nFlags, CPoint point)
{
	
	if (m_bDraggingHue && m_bCustomOpen) {
		const CRect rc = RcHueBar();
		if (rc.Width() > 0) {
			int hue = (point.x - rc.left) * 360 / rc.Width();
			if (hue < 0) hue = 0;
			if (hue > 359) hue = 359;
			if (hue != m_nHue) {
				m_nHue = hue;
				int nSector = hue / 60;
				int nF = hue % 60;
				int nQ = 255 * (60 - nF) / 60;
				int nT = 255 * nF / 60;
				BYTE r = 0, gg = 0, b = 0;
				switch (nSector) {
				case 0: r = 255; gg = (BYTE)nT; b = 0; break;
				case 1: r = (BYTE)nQ; gg = 255; b = 0; break;
				case 2: r = 0; gg = 255; b = (BYTE)nT; break;
				case 3: r = 0; gg = (BYTE)nQ; b = 255; break;
				case 4: r = (BYTE)nT; gg = 0; b = 255; break;
				default: r = 255; gg = 0; b = (BYTE)nQ; break;
				}
				CSkinMgr::Get()->SetCustomAccent(Gdiplus::Color(255, r, gg, b), TRUE, TRUE);
				m_clr = MakeColors(CSkinMgr::Get()->IsDarkMode(), CSkinMgr::Get()->GetAccentColor());
				InvalidateRect(NULL, FALSE);
			}
		}
	}

	BOOL bRedraw = FALSE;
#define HOVER_TEST(var, rect) { BOOL b = (rect).PtInRect(point); if (b != (var)) { (var) = b; bRedraw = TRUE; } }
	HOVER_TEST(m_bHoverClose, RcClose());
	HOVER_TEST(m_bHoverNext, RcBtnNext());
	HOVER_TEST(m_bHoverSkip, RcBtnSkip());
	HOVER_TEST(m_bHoverBack, RcBtnBack());
	HOVER_TEST(m_bHoverFollow, RcFollowSwitch());
	HOVER_TEST(m_bHoverRestore, RcRestore());
	if (m_nPage == 2) {
		for (int i = 0; i < 2; ++i) {
			if (RcLayoutTab(i).PtInRect(point) && m_nHoverLayout != i) {
				m_nHoverLayout = i;
				bRedraw = TRUE;
			}
		}
	}
	if (bRedraw) {
		InvalidateRect(NULL, FALSE);
	}
#undef HOVER_TEST

	CWnd::OnMouseMove(nFlags, point);
}

void CFirstRunWizard::OnTimer(UINT_PTR nIDEvent)
{
	if (nIDEvent == kAnimTimer) {
		if (m_nPage == 3) {
			++m_nAnimTick;
			InvalidateRect(NULL, FALSE);
		}
		return;
	}
	CWnd::OnTimer(nIDEvent);
}

void CFirstRunWizard::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	if (nChar == VK_ESCAPE) {
		Finish(TRUE);
		return;
	}
	CWnd::OnKeyDown(nChar, nRepCnt, nFlags);
}




namespace amdfirstrun
{

BOOL IsDone()
{
	CAmdEdt_RegisterMgr reg;
	return reg.GetProfileInt(kRegSection, kRegDone, 0) ? TRUE : FALSE;
}

void MarkDone()
{
	CAmdEdt_RegisterMgr reg;
	reg.WriteProfileInt(kRegSection, kRegDone, 1);
}

void ApplySavedLayout()
{
	CAmdEdt_RegisterMgr reg;
	const int nLayout = reg.GetProfileInt(kRegSection, kRegLayout, 0) ? 1 : 0;
	if (nLayout != 1) {
		return;
	}
	const CStringA body = "{\"config\":{\"layout\":{\"file_group_float\":true,"
		"\"tab_group_float\":true,\"zoom_group_float\":true}}}";
	amdfloatbars::ApplyFromConfigBody(body);
}

void ShowIfNeeded(CWnd* pOwner)
{
	if (IsDone()) {
		return;
	}
	CFirstRunWizard* pWnd = new CFirstRunWizard;
	if (!pWnd->CreateAt(pOwner)) {
		delete pWnd;
	}
}

} 
