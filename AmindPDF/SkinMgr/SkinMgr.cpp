#include "pch.h"
#include "SkinMgr.h"
#include "../resource.h"
#include <GdiPlus.h>
#include <GdiPlusTypes.h>
#include <vector>
#include "../AmdEdtLoginDlg.h"

#include "../ui_style.h"
#include "../Amd_Register.h"

using namespace Gdiplus;





const wchar_t* ArkoMainFontFamily()
{
	static const wchar_t* s_family = nullptr;
	if (!s_family) {
		LOGFONTW lf = {};
		lf.lfCharSet = DEFAULT_CHARSET;
		wcscpy_s(lf.lfFaceName, L"Inter");
		HFONT hFont = ::CreateFontIndirectW(&lf);
		bool bHasInter = false;
		if (hFont) {
			HDC hdc = ::GetDC(nullptr);
			HGDIOBJ hOld = ::SelectObject(hdc, hFont);
			wchar_t szFace[LF_FACESIZE] = {};
			::GetTextFaceW(hdc, LF_FACESIZE, szFace);
			bHasInter = (_wcsicmp(szFace, L"Inter") == 0);
			::SelectObject(hdc, hOld);
			::ReleaseDC(nullptr, hdc);
			::DeleteObject(hFont);
		}
		s_family = bHasInter ? L"Inter" : L"Segoe UI";
	}
	return s_family;
}


CSkinMgr* CSkinMgr::m_pMgr = NULL;

const int CSkinMgr::m_nBaseWidth = 1920;
const int CSkinMgr::m_nBaseHeight = 1080;
const UINT CSkinMgr::m_nBaseDpi = 96;
float CSkinMgr::m_fScale = 1.0f;

float CSkinMgr::GetScreenDPIScale()
{
	HDC hdcScreen = GetDC(NULL);
	UINT dpiX = GetDeviceCaps(hdcScreen, LOGPIXELSX); 
	ReleaseDC(NULL, hdcScreen);

	
	return (float)dpiX / m_nBaseDpi;

}
void CSkinMgr::GetScreenPhysicalSize(int& w, int& h)
{
	w = m_nBaseWidth;
	h = m_nBaseHeight;

	
	HMONITOR hMonitor = MonitorFromWindow(HWND_DESKTOP, MONITOR_DEFAULTTOPRIMARY);
	if (!hMonitor) return;

	
	MONITORINFOEXW mi;
	mi.cbSize = sizeof(MONITORINFOEXW);
	if (!GetMonitorInfoW(hMonitor, &mi)) return;

	
	DEVMODEW dm;
	ZeroMemory(&dm, sizeof(DEVMODEW));
	dm.dmSize = sizeof(DEVMODEW);
	dm.dmDriverExtra = 0;

	
	if (EnumDisplaySettingsW(mi.szDevice, ENUM_CURRENT_SETTINGS, &dm))
	{
		
		w = dm.dmPelsWidth;
		h = dm.dmPelsHeight;
	}
}
float CSkinMgr::CalcScreenScale() {
	int nCurrentScreenWidth, nCurrentScreenHeight;
	GetScreenPhysicalSize(nCurrentScreenWidth, nCurrentScreenHeight);

	
	float dScaleX = (float)nCurrentScreenWidth / m_nBaseWidth;
	float dScaleY = (float)nCurrentScreenHeight / m_nBaseHeight;
	float dScreenScale = min(dScaleX, dScaleY);
	(void)dScreenScale;   
	

	float dpiScale = GetScreenDPIScale();

	
	
	
	
	
	
	
	
	
	
	m_fScale = dpiScale;

	return m_fScale;
}
int CSkinMgr::ScaleWidth(int w)
{
	return (w*m_fScale + 0.5f);
}
void CSkinMgr::ScaleSize(int& w, int& h)
{
	w = w * m_fScale + 0.5f;
	h = h * m_fScale + 0.5f;
}
float CSkinMgr::ScaleFontsize(float font_size)
{





	
	
	
	
	
	
	
	return font_size;
}
void CSkinMgr::ScaleRect(CRect& rect)
{
	int left = (int)(rect.left*m_fScale + 0.5f);
	int right = (int)(rect.right*m_fScale + 0.5f);
	int top = (int)(rect.top*m_fScale + 0.5f);
	int bottom = (int)(rect.bottom*m_fScale + 0.5f);
	rect = CRect(left, top, right, bottom);
}
void CSkinMgr::ScalePoint(CPoint& point)
{
	point.x = (int)(point.x*m_fScale + 0.5f);
	point.y = (int)(point.y*m_fScale + 0.5f);
}

CSkinMgr* CSkinMgr::Get() {
	if (NULL == m_pMgr) {
		m_pMgr = new CSkinMgr();
	}
	return m_pMgr;
}

CSkinMgr* CSkinMgr::Peek() {
	return m_pMgr;
}



COLORREF AmdGetDlgBgColor()
{
	CSkinMgr* p = CSkinMgr::Peek();
	if (NULL == p || !p->IsInited()) {
		return RGB(240, 240, 240);
	}
	return p->m_clrDlgBg.ToCOLORREF();
}

HBRUSH CSkinMgr::GetDlgBgBrush()
{
	const COLORREF clr = m_clrDlgBg.ToCOLORREF();
	if (NULL == m_hDlgBgBrush || m_clrDlgBgBrushCached != clr) {
		if (m_hDlgBgBrush) {
			::DeleteObject(m_hDlgBgBrush);
		}
		m_hDlgBgBrush = ::CreateSolidBrush(clr);
		m_clrDlgBgBrushCached = clr;
	}
	return m_hDlgBgBrush;
}
void CSkinMgr::Free()
{
	if (m_pMgr) {
		delete m_pMgr;
		m_pMgr = NULL;
	}
}





CString CSkinMgr::GetSkinPath()
{
	TCHAR szBuf[MAX_PATH];
	szBuf[0] = 0x0;
	::GetModuleFileName(NULL, szBuf, MAX_PATH);

	TCHAR szDrive[MAX_PATH];
	szDrive[0] = 0x0;
	TCHAR szDir[MAX_PATH];
	szDir[0] = 0x0;
	_wsplitpath_s(szBuf, szDrive, MAX_PATH, szDir, MAX_PATH, NULL, NULL, NULL, NULL);

	CString csPath(szDrive);
	csPath += szDir;
	csPath += _T("Skins\\");
	return csPath;
}
CSkinMgr::CSkinMgr()
{
	m_eSkinStyle = CSkinMgr::Defualt;
	m_hDlgFieldBrush = NULL;
	m_clrDlgFieldBrush = CLR_INVALID;
	m_hDlgFieldBrushCold = NULL;
	m_clrDlgFieldBrushCold = CLR_INVALID;
	m_hDlgBgBrush = NULL;
	m_clrDlgBgBrushCached = CLR_INVALID;
	m_bUseCustomAccent = FALSE;
	m_clrCustomAccent = GetThemeAccent(ThemeArko);
	m_bUseCustomViewBg = FALSE;
	m_clrCustomViewBg = Gdiplus::Color(255, 230, 230, 230);
	m_nAccountThemeRev = 0;
	m_bDarkIcons = FALSE;
	m_bInited = FALSE;
}
CSkinMgr::~CSkinMgr()
{
	if (m_hDlgBgBrush) {
		::DeleteObject(m_hDlgBgBrush);
		m_hDlgBgBrush = NULL;
	}
	ReleaseTitleBarIcons();
	_FreeIcons(m_lsFileBarIcons);
	if (m_pDropArrowBmp) {
		m_pDropArrowBmp->Release();
	}
	if (m_pBtnSepBmp) {
		m_pBtnSepBmp->Release();
	}
	if (m_pBtnAnnotClrPaneCheckIcon) {
		m_pBtnAnnotClrPaneCheckIcon->Release();
	}
	m_fontTitleBarNormal.DeleteObject();
	m_fontTitleBarTab.DeleteObject();
	m_fontHomeBlockTitle.DeleteObject();
	m_fontHomeBtnTitle.DeleteObject();
	m_fontHomeBtnTitle2.DeleteObject();
	m_fontHomeBtnTitle3.DeleteObject();
	m_fontHomeBtnTitle4.DeleteObject();

	
}

void CSkinMgr::Init()
{
	CalcScreenScale();
	
	
	
	m_nThemeId = ThemeArko;
	m_nThemeMode = ThemeLight;
	m_clrAccent = GetThemeAccent(ThemeArko);
	m_clrAccentHover = m_clrAccent;
	m_clrTitleBarBg = Gdiplus::Color(255, 245, 245, 245);
	m_clrToolPaneBg = m_clrTitleBarBg;
	m_clrViewBg = Gdiplus::Color(255, 230, 230, 230);
	m_clrScrollBarThumb = Gdiplus::Color(255, 207, 207, 207);
	m_clrScrollBarThumbHover = Gdiplus::Color(255, 167, 167, 167);
	m_csFontMain = FONT_MAIN_USED;
	m_nTitleLogoWidth = 24;
	m_nTabBarNewFileBtnWidth = 20;
	m_nTitleBtnWidth = 20;
	m_nIconAndTabSpace = 8;
	m_nQuickBtnWidth = 30;
	m_nListModeBtnIconWidth = 20;
	m_nListBtnIconWidth = 24;
	m_nItemFileIcon = 16;
	m_nItemMoreIconWidth = 24;
	m_nFileBarIconWidth = 24;

	m_clrMainFrmBorder = Gdiplus::Color(255, 245, 245, 245); 
	m_clrMainBarBtnHovering = Gdiplus::Color(255, 230, 230, 230);
	m_clrMainBarBtnSelected = Gdiplus::Color(255, 230, 230, 230);
	m_clrTitleBarSep = Gdiplus::Color(51, 145, 145, 162);
	m_clrTitleBarBtnHovering = Gdiplus::Color(255, 239, 239, 239);

	m_nHomeBlockTitleWeight = 600;
	m_nHomeBtnWeight = 700;
	m_nHomeBtnTitleWeight2 = 500;
	m_nHomeBtnTitleWeight3 = 400;

	
	m_clrMainBlue = Gdiplus::Color(255, 91, 115, 255);
	m_clrTextMainHilight2 = Gdiplus::Color(255 * 0.22f, 116, 121, 255);
	m_clrPromptHilightBorder = Gdiplus::Color(255, 255, 136, 136);
	m_clrBtnHilight1 = Gdiplus::Color(255, 255, 140, 44);
	m_clrBtnHilight1_Hov = Gdiplus::Color(255, 255, 117, 1);
	m_clrPromptHilightBg = Gdiplus::Color(255, 255, 242, 242);
	m_clrText36 = Gdiplus::Color(255, 36, 36, 36);
	m_clrText61 = Gdiplus::Color(255, 61, 61, 61);
	m_clrText61_2 = Gdiplus::Color(255 * 0.7f, 61, 61, 61);
	m_clrText61_3 = Gdiplus::Color(255 * 0.6f, 61, 61, 61);
	m_clrText61_4 = Gdiplus::Color(255 * 0.5f, 61, 61, 61);
	m_clrText77 = Gdiplus::Color(255, 77, 77, 77);
	m_clrText77_06 = Gdiplus::Color(255*0.6f, 77, 77, 77);
	m_clrText89 = Gdiplus::Color(255, 89, 89, 89);

	m_clrWhiter = Gdiplus::Color(255, 255, 255, 255);
	m_clrTitleBarBorder = Gdiplus::Color(255, 229, 229, 243);
	m_clrBorder116 = Gdiplus::Color(255, 116, 121, 255);
	m_clrBorder239 = Gdiplus::Color(255, 239, 239, 239);
	m_clrBorder133 = Gdiplus::Color(0.5 * 255, 133, 150, 255);
	m_clrFill133 = Gdiplus::Color(0.2 * 255, 133, 150, 255);
	m_clrFill181 = Gdiplus::Color(0.15 * 255, 181, 189, 234);
	m_clrFill167 = Gdiplus::Color(0.6 * 255, 167, 176, 227);
	m_clrListIconHover = Gdiplus::Color(0.1f * 255, 145, 145, 162);
	m_clrItemBorderHover = Gdiplus::Color(255, 255, 255, 255);
	m_clrItemBorderNormal = Gdiplus::Color(255, 245, 245, 245);
	m_clrItemFillHover = Gdiplus::Color(255, 255, 255, 255);
	m_clrItemFillNormal = Gdiplus::Color(255, 245, 245, 245);
	m_clrItemMoreNormal = Gdiplus::Color(255, 182, 186, 194);

	int left = 0; int top = 60;
	int w = 572;
	int h = 27; int bottom = top + h;
	m_rcQuikAccess = CRect(left, top, left + w, bottom);
	int nVSpaceTitle = 24;
	top = bottom + nVSpaceTitle;
	int right = left + w;
	h = 94;
	bottom = top + h;
	m_rcOpenBtn = CRect(left , top, right, bottom);
	int offsetX = 287; int offsetY = 6; int nImgW = 120; int nImgH = 106;
	m_rcOpenBtnImg = CRect(left + offsetX, top + offsetY, left + offsetX + nImgW, top + offsetY + nImgH);
	int nHSpace = 12;
	int left2 = right + nHSpace;
	int right2 = left2 + w;
	m_rcCreateBtn = CRect(left2, top, right2, bottom);
	offsetX = 350+147; offsetY = 20; nImgW = 62; nImgH = 62;
	m_rcCreateBtnImg = CRect(left2 + offsetX, top + offsetY, left2 + offsetX + nImgW, top + offsetY + nImgH);
	m_nCreateBtnPlusIconWidth = 62;


	m_nQuikToolBtnSpaceH = 12;
	m_nQuikToolBtnSpaceV = 24;
	int nVSpace = 24;
	int nBtnSpace = m_nQuikToolBtnSpaceH;
	top = bottom + nVSpace;
	w = 182; h = 68; int w2 = 182;
	int l = left; int r = l + w; bottom = top + h;
	m_rcQuikToolBtn1 = CRect(l, top, r, bottom);
	l = r + nBtnSpace;
	r = l + w;
	m_rcQuikToolBtn2 = CRect(l, top, r, bottom);
	l = r + nBtnSpace;
	r = l + w;
	m_rcQuikToolBtn3 = CRect(l, top, r, bottom);
	l = r + nBtnSpace;
	r = l + w;
	m_rcQuikToolBtn4 = CRect(l, top, r, bottom);
	l = r + nBtnSpace;
	r = l + w;
	m_rcQuikToolBtn5 = CRect(l, top, r, bottom);
	l = r + nBtnSpace;
	r = l + w2;
	m_rcQuikToolBtnMore = CRect(l, top, r, bottom);
	
	m_nQuikToolIconWidth = 32;
	m_nQuikToolTextIconSpace = 12;
	m_nQuikToolIconTextSpace = 8;


	int nBlockSpace = 82;
	top = bottom + nBlockSpace;
	w = 83; h = 28;
	l = left; r = l + w, bottom = top + h;
	m_rcAllFile = CRect(left, top, r, bottom);
	top = bottom + nVSpaceTitle;
	w = 96;
	h = 28;
	l = left; r = l + w; bottom = top + h;
	m_rcRecentFileBtn = CRect(l, top, r, bottom);
	l = r + nBtnSpace; r = l + w;
	m_rcStarBtn = CRect(l, top, r, bottom);
	w = 96;
	l = r + nBtnSpace; r = l + w;
	m_rcCloundBtn = CRect(l, top, r, bottom);
	
	
	m_nListLeft = 0;
	m_nListTop = m_rcRecentFileBtn.bottom + 8;

	m_nListIconWidth = 24;

	m_nListItemWidth = 1160;
	m_nListItemHeight = 46;
	m_nListItemSpaceV = 5;
	m_nListItemSepHeight = 17;
	m_nListItemMarginLeft = 18;
	m_nListItemTitleOffsetX = 52;
	m_nListItemMoreBtnMarginRight = 16;
	m_nListItemDateMarginInnerBtn = 206;
	m_nListItemSepBetweenDateAndSie = 183;
	m_nListItemSizeDataLeftMarginInnerBtn = 161;
	m_nListItemInnerBtnWidth = 24;
	m_nListItemInnerBtnSpace = 8;
	m_nListThumbModeMoreBtnWidth = 24;

	m_clrHomeBg = Gdiplus::Color(255, 235, 235, 235);
	m_clrHomeBlockBg = Color(255, 225, 225, 225);


	m_clrQuickBtnBorderNormal = Color(255, 230, 230, 230);
	m_clrQuickBtnFillNormal = Color(255, 234, 234, 234);
	m_clrQuickBtnBorderHov = Color(255, 255, 255, 255);
	m_clrQuickBtnFillHov = Color(255, 255, 255, 255);

	m_clrHomgFileListBg = Color(255, 245, 245, 245);

	
	m_clrListModeBorderNormal = Gdiplus::Color(255, 208, 208, 208); 
	m_clrListModeBorderHover = Gdiplus::Color(255*0.5f, 133, 150, 225);
	m_clrListModeFillNormal = Color(255, 221, 221, 221);
	m_clrListModeFillHover = Gdiplus::Color(255 * 0.2f, 133, 150, 225);
	m_clrListModeTextHover = Gdiplus::Color(255, 36, 36, 36);

	m_clrNoteHilightBg = Color(255, 255, 247, 233);
	m_clrNoteTextHilight = Color(255, 217, 95, 8);

	
	right = 1160; w = 28; nBtnSpace = 12; h = 28;
	bottom = top + h;
	l = right - w; 
	m_rcListClearBtn = CRect(l, top, right, bottom);
	r = l - nBtnSpace;
	l = r - w;
	m_rcListIconModeBtn = CRect(l, top, r, bottom);
	r = l - nBtnSpace;
	l = r - w;
	m_rcListItemModeBtn = CRect(l, top, r, bottom);
	r = l - nBtnSpace;
	l = r - w;
	m_rcListRefreshBtn = CRect(l, top, r, bottom);
	
	
	

	m_clrListBtnBorderNormal = Gdiplus::Color(255, 221, 221, 221);
	m_clrListBtnFillNormal = Gdiplus::Color(255, 221, 221, 221);
	m_clrListBtnFillHovering = Gdiplus::Color(255 * 0.2f, 133, 150, 225);
	m_clrListBtnFillSel = Gdiplus::Color(255 * 0.2f, 133, 150, 225);


	m_clrListThumbBorderNormal = Gdiplus::Color(255, 228, 228, 228);
	m_clrListThumbBorderHover = Gdiplus::Color(255 * 0.5f, 133, 150, 225);
	m_clrListThumbFillNormal = Color(255, 251, 251, 251);
	m_clrListThumbFillHover = Gdiplus::Color(255 * 0.2f, 133, 150, 225);
	m_clrListThumbTextNormal = Gdiplus::Color(255, 136, 136, 136);


	m_fontTitleBarNormal.CreateFont(22, 0, 0, 0, FW_NORMAL,
		FALSE, FALSE, FALSE, DEFAULT_CHARSET,
		OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_DONTCARE,
		_T("Inter"));

	m_fontTitleBarTab.CreateFont(14, 0, 0, 0, FW_NORMAL,
		FALSE, FALSE, FALSE, DEFAULT_CHARSET,
		OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_DONTCARE,
		_T("Inter"));

	m_fontHomeBlockTitle.CreateFont(22, 0, 0, 0, FW_SEMIBOLD,
		FALSE, FALSE, FALSE, DEFAULT_CHARSET,
		OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_DONTCARE,
		_T("Inter"));

	m_fontHomeBtnTitle.CreateFont(18, 0, 0, 0, FW_BOLD,
		FALSE, FALSE, FALSE, DEFAULT_CHARSET,
		OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_DONTCARE,
		_T("Inter"));
	m_fontHomeBtnTitle2.CreateFont(16, 0, 0, 0, m_nHomeBtnTitleWeight2,
		FALSE, FALSE, FALSE, DEFAULT_CHARSET,
		OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_DONTCARE,
		_T("Inter"));
	m_fontHomeBtnTitle3.CreateFont(16, 0, 0, 0, m_nHomeBtnTitleWeight3,
		FALSE, FALSE, FALSE, DEFAULT_CHARSET,
		OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_DONTCARE,
		_T("Inter"));
	m_fontHomeBtnTitle4.CreateFont(16, 0, 0, 0, FW_NORMAL,
		FALSE, FALSE, FALSE, DEFAULT_CHARSET,
		OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_DONTCARE,
		_T("Inter"));

	m_clrTabNormal = Gdiplus::Color(255, 249, 249, 253);
	m_clrTabHov = Gdiplus::Color(255, 243, 243, 255);
	m_clrTabSel = Gdiplus::Color(255, 225, 225, 239);
	m_clrTabTextNormal = Gdiplus::Color(255, 61, 61, 61);
	m_clrTabTextSel = Gdiplus::Color(255, 61, 61, 61);
	m_clrTabCloseBtn = Gdiplus::Color(255, 145, 145, 142);
	m_nTabWidth = 164;
	m_nTabHeight = 42;
	m_nTabNewBtnFileWidth = 24;
	m_fTabFontSize = 14.0*0.75f;
	

	m_pDropArrowBmp = NULL;
	m_pBtnSepBmp = NULL;
	m_pBtnAnnotClrPaneCheckIcon = NULL;

	m_fBottomViewBarFontsize = 14.0f*0.75f;
	m_fFileBarFontSize = 14.0f*0.75f;
	m_fThumbLabelFontSize = 10.f*0.75f;
	m_eFileBarFontStyle = Gdiplus::FontStyleRegular;
	
	m_fMainBarFontSize = 14.0f*0.75f;
	m_eMainBarFontStyle = Gdiplus::FontStyleRegular;

	
	m_nMainBarBtnSpace = 4;

	m_fHomeBlockTitleFontSize = 22 * 0.75f;
	m_fHomeBtnTitleFontSize = 18 * 0.75f;
	m_fHomeBtnTitleFontSize2 = 16 * 0.75f;
	m_fHomeBtnTitleFontSize3 = 14 * 0.75f;
	m_fHomeBtnTitleFontSize4 = 12 * 0.75f;


	m_clrMainBarTextHovering = Gdiplus::Color(255, 116, 121, 255);
	m_clrMainBarTextChecked = Gdiplus::Color(255, 116, 121, 255);

	
	m_nNavBarIconWidth = 32;
	m_nNavBarWidth = 52;
	m_nNavBarBtnWidth = 32;
	m_nNavViewNoElementsWidth = 120;
	m_nNavViewToolbarIconWidth = 30;
	m_nNavViewToolbarBtnWidth = 32;
	m_nNavViewSliderWidth = 2;
	m_nNavAnnotsViewItemIconWidth = 14;
	m_nNavAnnotsViewItemBtnWidth = 24;
	m_nNavAnnotTypeIconWidth = 24;

	m_clrNavBarBorder = Gdiplus::Color(255, 225, 225, 225);
	m_clrNavBarBg = Gdiplus::Color(255, 235, 235, 235);
	m_clrNavViewBg = Gdiplus::Color(255, 235, 235, 235);
	m_clrNavViewTitleWndBg = Gdiplus::Color(255, 235, 235, 235);
	m_clrNavSearchEditBorderNormal = Gdiplus::Color(255, 208, 208, 208); 
	m_clrNavSearchEditBorderHovering = Gdiplus::Color(255, 91, 115, 255);
	m_clrNavSearchResultTextHilight = Gdiplus::Color(255, 91, 115, 255);
	m_clrNavSearchResultItemBg = Gdiplus::Color(255, 255, 255, 255);
	m_clrNavSearchResultItemBorderNormal = Gdiplus::Color(255, 235, 235, 238);
	m_clrNavSearchResultItemBorderHovering = Gdiplus::Color(255, 91, 115, 255);

	m_clrNavSearchReplaceBtnBorderNormal = Color(255, 231,231,249);
	m_clrNavSearchReplaceBtnBorderHovering = Color(255, 225, 225, 248);
	m_clrNavSearchReplaceBtnBorderDisable = Color(255, 245, 245, 245);
	m_clrNavSearchReplaceBtnBgNormal = Color(255, 242, 242, 255);
	m_clrNavSearchReplaceBtnBgHovering = Color(255, 225, 225, 248);
	m_clrNavSearchReplaceBtnBgDisable = Color(255, 245, 245, 245);
	m_clrNavSearchReplaceBtnTextNormal = Color(255, 61, 61, 61);
	m_clrNavSearchReplaceBtnTextHovering = Color(255, 61, 61, 61);
	m_clrNavSearchReplaceBtnTextDisable = Color(255*0.3f, 61, 61, 61);

	
	m_clrNavBarBtnHovering = Gdiplus::Color(255, 225, 225, 239);
	m_clrNavBarBtnSelected = Gdiplus::Color(255, 116, 121, 255);
	m_clrNavViewTitleBtnHovering = Gdiplus::Color(255, 240, 240, 240);
	m_clrNavViewTitleBtnSelected = Gdiplus::Color(255, 230, 230, 230);
	m_clrNavAnnotItemSep = Gdiplus::Color(205, 235, 235, 238);
	m_clrNavAnnotItemBg = Gdiplus::Color(255, 245, 245, 245);
	m_clrNavAnnotItemBgHov = Gdiplus::Color(255, 243, 243, 255); 
	m_clrNavAnnotItemBgSelected = Gdiplus::Color(255, 243, 243, 255);
	m_clrNavAnnotItemBtnBg = Gdiplus::Color(255, 245, 245, 245); 
	m_clrNavAnnotItemBtnHov = Gdiplus::Color(255, 198, 200, 249);
	m_clrNavAnnotItemBtnPressed = Gdiplus::Color(255, 198, 200, 249); 
	m_clrNavAnnotItemTitle = Gdiplus::Color(255, 124, 124, 124);
	m_clrNavAnnotItemContent = Gdiplus::Color(255, 61, 61, 61);
	m_fNavAnnotItemTitleFontSize = 10.f*0.75f;
	m_fNavAnnotItemContentFontSize = 12.f*0.75f;

	m_clrRadioBtnBg = Gdiplus::Color(255, 255, 255, 255);
	m_clrRadioNormal = Gdiplus::Color(255, 231, 231, 231);
	m_clrRadioBtnHovering = Gdiplus::Color(255, 116, 121, 255);
	m_clrRadioBtnSelected = Gdiplus::Color(255, 116, 121, 255);

	m_clrNavThumbPageBorderNormal = Gdiplus::Color(255, 178, 178, 204);
	m_clrNavThumbPageBorderHilight = Gdiplus::Color(255, 208, 211, 238);
	m_clrNavThumbPageBorderSelected = Gdiplus::Color(255, 208, 211, 238);
	m_clrNavThumbPageHoverBorder = Gdiplus::Color(255, 208, 211, 238);
	m_clrNavThumbPageHoverFill = Gdiplus::Color(255, 208, 210, 238);

	m_clrNavAttachItemBg = Gdiplus::Color(255, 245, 245, 245);
	m_clrNavAttachItemBgHovering = Gdiplus::Color(255, 243, 243, 255); 
	m_clrNavAttachItemBgSelected = Gdiplus::Color(255, 243, 243, 255); 
	m_clrNavAttachItemBorderNormal = Gdiplus::Color(255, 251, 251, 251);
	m_clrNavAttachItemBorderHovering = Gdiplus::Color(255, 238, 238, 238);
	m_clrNavAttachItemBorderSelected = Gdiplus::Color(255, 238, 238, 238);
	m_fNavAttachItemTitleFontsize = 14.f*0.75f;
	m_fNavAttachItemDateFontsize = 10.f*0.75f;
	m_fNavAttachItemSizeFontsize = 10.f*0.75f;
	m_fNavAttachItemDescFontsize = 10.f*0.75f;


	m_clrNavAttachItemSize = Gdiplus::Color(255, 124, 124, 124);
	m_clrNavAttachItemDate = Gdiplus::Color(255, 124, 124, 124);
	m_clrNavAttachItemDesc = Gdiplus::Color(255,91, 115, 255);

	
	m_clrDlgBg = Color(255, 235, 235, 235);
	m_clrDlgTitleBarBg = Color(255, 235, 235, 235); 
	m_clrDlgEditBorder = Color(255, 206, 206, 206);
	m_clrCheckBtnBg = Color(255, 235, 235, 235);
	m_clrCheckBtnBorderNormal = Color(255, 206, 206, 206); 
	m_clrCheckBtnBorderHovering = Color(255, 206, 206, 206); 
	m_clrCheckBtnBorderSelected = Color(255, 226, 226, 226); 
	m_clrCheckBtnNormal = Gdiplus::Color(255, 231, 231, 231);
	m_clrCheckBtnHovering = Gdiplus::Color(255, 231, 231, 231);
	m_clrCheckBtnSelected = Gdiplus::Color(255, 116, 121, 255);
	m_clrDlgCheckBgCold = Gdiplus::Color(255, 241, 241, 241);
	m_clrDlgCheckBorderCold = Gdiplus::Color(255, 212, 212, 212);
	m_clrDlgCheckFillCold = Gdiplus::Color(255, 169, 172, 179);
	m_clrEditBorder = Gdiplus::Color(255, 242, 242, 242);
	m_clrEditBorderHovering = Gdiplus::Color(255, 91, 115, 255);
	m_clrDlgTitleSep = Gdiplus::Color(255, 228, 228, 228); 
	m_nDlgTitleFontSize = 14.f*0.75f;


	m_clrDlgBtnOk = Gdiplus::Color(255, 116, 121, 255);
	m_clrDlgBtnOkHov = Gdiplus::Color(255, 85, 91, 255);
	m_clrDlgBtnOkDisable = Gdiplus::Color(255*0.3f, 116, 121, 255);
	m_clrDlgBtnCancel = Gdiplus::Color(255, 242, 242, 242);
	m_clrDlgBtnCancelHov = Gdiplus::Color(255, 227, 227, 227);
	m_clrDlgBtnCancelDisable = Gdiplus::Color(255*0.3f, 227, 227, 227);

	m_clrDlgBtnOk_Red = Gdiplus::Color(255, 242, 105, 105);
	m_clrDlgBtnOkHov_Red = Gdiplus::Color(255, 252, 115, 115);

	m_clrDlgBtnOkText = Gdiplus::Color(255, 249, 249, 249);
	m_clrDlgBtnOkTextHov = Gdiplus::Color(255, 249, 249, 249);
	m_clrDlgBtnOkTextDisable = Gdiplus::Color(255, 249, 249, 249);
	m_clrDlgBtnCancelText = Gdiplus::Color(255, 89, 89, 89);
	m_clrDlgBtnCancelTextHov = Gdiplus::Color(255, 89, 89, 89);
	m_clrDlgBtnCancelTextDisable = Gdiplus::Color(255, 89, 89, 89);
	m_clrDlgSep = Gdiplus::Color(255, 244, 244, 229);
	m_clrDlgBlockBorder = Gdiplus::Color(255, 215, 215, 215); 
	m_clrDlgBlockBg = Gdiplus::Color(255, 235, 235, 235); 
	m_clrDlgCmbBorder = Gdiplus::Color(255, 212, 212, 212);
	m_clrDlgCmbBorderHov = Gdiplus::Color(255, 91, 115, 255);
	m_clrDlgCmbBg = Gdiplus::Color(255, 255, 255, 255);
	m_clrDlgCmbBgCold = Gdiplus::Color(255, 249, 249, 249);
	m_clrDlgCmbText = Gdiplus::Color(255, 89, 89, 89);

	m_clrDlgCmbDropWndBg = Gdiplus::Color(255, 251, 251, 251);
	m_clrDlgCmbDropWndBorder = Gdiplus::Color(255, 212, 212, 212);
	m_clrDlgCmbItemN = Color(255, 255, 255, 255);
	m_clrDlgCmbItemHov = Color(255, 239, 239, 239);
	m_clrDlgCmbItemSel = Color(255, 229, 229, 229);
	m_clrDlgCmbItemTextN = Color(255, 89, 89, 89);
	m_clrDlgCmbItemTextHov = Color(255, 89, 89, 89);
	m_clrDlgCmbItemTextSel = Color(255, 89, 89, 89);
	m_clrDlgCmbItemTextCold = Color(255, 89, 89, 89);
	m_fDlgCmbItemTextFontSize = 12.f*0.75f;

	
	
	
	
	
	
	
	
	m_clrFapiaoMenuBg = Color(255, 235, 235, 235);
	m_clrFapiaoMenuBorder = Color(255, 235, 235, 238);
	m_clrFapiaoMenuItemN = Color(255, 240, 240, 240);
	m_clrFapiaoMenuItemHov = Color(255, 224, 224, 224);
	m_clrFapiaoMenuItemSel = Color(255, 240, 240, 240);
	m_clrFapiaoMenuItemTextN = Color(255, 89, 89, 89);
	m_clrFapiaoMenuItemTextSel = Color(255, 192, 143, 255);
	m_clrFapiaoMenuItemTextCold = Color(255, 152, 152, 152);

	m_clrDlgTabBtnBgN = Color(255, 245, 245, 245);
	m_clrDlgTabBtnBgHov = Color(255, 249, 249, 249);
	m_clrDlgTabBtnBgSel = Color(255, 255, 255, 255);
	m_clrDlgTabBtnBorderN = Color(255, 232, 232, 232);
	m_clrDlgTabBtnBorderHov = Color(255, 232, 232, 232);
	m_clrDlgTabBtnBorderSel = Color(255, 232, 232, 232);
	m_clrDlgTabBtnTextN = Color(255, 91, 91, 91);
	m_clrDlgTabBtnTextHov = Color(255, 91, 91, 91);
	m_clrDlgTabBtnTextSel = Color(255, 91, 91, 91);
	m_clrDlgTabIndicator = Color(255, 116, 121, 255);
	m_fDlgTabBtnFontSize = 12.f*0.75f;

	
	m_clrDlgEditBorderN = Color(255, 212, 212, 212);
	m_clrDlgEditBorderHov = Color(255, 91, 115, 255);
	m_clrDlgEditBorderSel = Color(255, 91, 115, 255);
	m_clrDlgEditBorderCold = Color(255, 212, 212, 212);
	m_clrDlgEditBg = Color(255, 255, 255, 255);
	m_clrDlgEditBgCold = Color(255, 241, 241, 241);
	m_clrDlgEditBgReadonly = Color(255, 240, 241, 245);
	m_clrDlgEditBgSelection = Color(255, 209, 209, 209);
	m_clrDlgEditText = Color(255, 89, 89, 89);
	m_clrDlgEditTextCold = Color(255, 89, 89, 89);
	m_clrDlgEditTextMuted = Color(255, 138, 141, 150);
	m_hDlgFieldBrush = NULL;
	m_clrDlgFieldBrush = CLR_INVALID;
	m_hDlgFieldBrushCold = NULL;
	m_clrDlgFieldBrushCold = CLR_INVALID;
	m_bDarkIcons = FALSE;
	m_clrDlgPageDesignContentBlock = Color(255, 235, 235, 235);
	m_clrDlgPDPreViewBtnBg = Color(255, 245, 245, 245);
	m_clrDlgPDPreViewBtnBgHov = Color(255, 248, 248, 255);
	m_clrDlgPDPreViewBtnBgSel = Color(255, 238, 238, 255);
	m_clrDlgPDPreViewBtnBorder = Color(255, 245, 245, 245);
	m_clrDlgPDPreViewBtnBorderHov = Color(255, 236, 238, 255);
	m_clrDlgPDPreViewBtnBorderSel = Color(255, 206, 208, 255);

	m_clrDlgBtnN = Color(255, 235, 235, 235);
	m_clrDlgBtnHov = Color(255, 245, 245, 245); 
	m_clrDlgBtnSel = Color(255, 116, 121, 255);
	m_clrDlgBtnCold = Color(255, 251, 251, 251);
	m_clrDlgCloseBtn = Color(255, 140, 140, 157);
	m_clrDlgCloseBtnHov = Color(255, 90, 90, 90);
	
	m_nDlgHF_LayoutBtnIconWidth = 32;
	m_nDlgHF_PageNumberBtnIconWidth = 16;
	m_nDlgHF_MarginBtnIconWidth = 24;


	m_clrDlgHF_ContentBlockBorder = Color(255, 212, 212, 212);
	m_clrDlgHF_ContentBlockTitle = Color(255, 243, 243, 243);
	m_clrDlgHF_ContentBlockBg = Color(255, 251, 251, 251);
	
	m_clrCropBoxBorder = Color(255, 92, 98, 255);
	m_clrCropBoxDragBtnBg = Color(255, 255, 255, 255);
	m_clrCropBoxDragBtnBorder = Color(255, 92, 98, 255);
	m_clrCropedAreaBg = Color(255 * 0.3f, 0, 0, 0);
	m_clrCropPageBorder = Color(255, 92, 98, 255);
	
	m_clrMultiDlgBlockBg = Color(255, 246, 246, 246);
	m_clrMultiDlgAddBtnBg = Color(255, 255, 255, 255);
	m_clrMultiDlgAddBtnBgHov = Color(255, 255, 255, 255);
	m_clrMultiDlgAddBtnBorder = Color(255, 223, 223, 223);
	m_clrMultiDlgAddBtnBorderHov = Color(255, 116, 121, 255);
	m_clrMultiDlgAddBtnBorderSel = Color(255, 116, 121, 255);
	m_clrMultiDlgListBorder = Color(255, 223, 223, 223);
	m_clrMultiDlgListBg = Color(255, 255, 255, 255);
	m_clrMultiDlgNoFileTipText = Color(255, 157, 157, 157);

	m_clrMultiDlgItemBorder = Color(255, 255, 255, 255);
	m_clrMultiDlgItemBorderHov = Color(255, 235, 235, 235);
	m_clrMultiDlgItemBg = Color(255, 255, 255, 255);
	m_clrMultiDlgItemBgHov = Color(255, 249, 250, 255);
	m_clrMultiDlgItemProgLine = Color(255, 116, 121, 255);
	m_clrMultiDlgItemProgText = Color(255, 116, 121, 255);
	m_clrMultiDlgItemTitle = Color(255, 89, 89, 89);
	m_clrMultiDlgItemFilePath = Color(255*0.8f, 89, 89, 89);
	m_clrMultiDlgItemFileSize = Color(255 * 0.8f, 89, 89, 89);
	m_clrMultiDlgItemIconBg = Color(255 * 0.3f, 223, 227, 252);

	m_clrMultiDlgItemBtnBorder = Color(255, 249, 250, 255);
	m_clrMultiDlgItemBtnBorderHov = Color(255 * 0.3f, 223, 227, 252);
	m_clrMultiDlgItemBtnBg = Color(255, 249, 250, 255);
	m_clrMultiDlgItemBtnBgHov = Color(255 * 0.3f, 223, 227, 252);
	m_clrMultiDlgItemMovingBg = Color(255, 116, 121, 255);
	m_clrMultiDlgItemMovingText = Color(255, 89, 89, 89);

	m_fDlgEditFontSize = 12.f*0.75f;
	m_fDlgBtnOKFontSize = 14.f*0.75f;


	
	
	m_clrMainToolBarBorder = Color(255, 214, 214, 219);
	m_clrMainToolBarBg = Color(255, 234, 234, 234); 
	m_clrMainToolbarBtnHovering = Color(255, 209, 210, 237);
	m_clrMainToolbarBtnChecked = Color(255, 116, 121, 255);
	m_clrMainToolbarBtnText = Color(255, 91, 91, 91);
	m_clrMainToolbarBtnTextHovering = Color(255, 91, 91, 91);
	m_clrMainToolbarBtnTextChecked = Color(255, 255, 255, 255);
	m_clrMainToolbarBtnTextCold = Color(255, 155, 155, 155);
	m_nMainToolBarIconWidth = 32;
	m_nMainToolBarBtnWidth = 32;
	
	m_nMainToolBarMarginH = 10;
	m_nMainToolBarMarginV = 4;
	m_fMainToolBarFontSize = 12.f*0.75f;


	
	m_clrBottomViewBarBg = Color(255, 255, 255, 255);
	
	m_clrBottomViewBarBorder = Color(255, 214, 214, 219);
	m_clrBottomViewBarBtnNormal = Color(255, 255, 255, 255);
	m_clrBottomViewBarBtnHovering = Color(255, 239, 239, 239);
	m_clrBottomViewBarExpandBtnNormal = Color(255, 245, 245, 245);
	m_clrBottomViewBarExpandBtnHovering = Color(255, 239, 239, 239);
	m_clrBottomViewBarEditBorderNormal = Color(255, 240, 240, 240);
	m_clrBottomViewBarEditBorderHov = Color(255, 240, 240, 240);
	m_clrBottomViewBarEditBg = Color(255, 249, 249, 249);
	m_clrBottomViewBarEditText = Color(255, 91, 91, 91);
	m_clrBottomViewBarEditSelTextBg = Color(255, 116, 121, 255);
	m_nBottomViewBarIconWidth = 24;
	m_nBottomViewBarBtnWidth =  32;
	m_nBottomViewExpandIconWidth = 12;
	m_nBottomViewExpandBtnWidth = 16;


	
	m_nAnnotContextPaneMargin_H = 20;
	m_nAnnotContextPaneMargin_V = 12;
	m_nAnnotContextPaneBtnWidth = 40;
	m_nAnnotContextPaneIconWidth = 32;
	m_nAnnotContextPaneMargin_BtnSpace = 12;
	m_clrAnnotContextPaneBtnHovering = Color(255, 239, 239, 239);
	m_clrAnnotContextPaneBg = Color(255, 249, 249, 249);
	m_clrAnnotToolBtnQuickPaneBg = Color(255, 235, 235, 235);

	
	m_clrProtectPaneBg = Color(255, 249, 249, 249);
	m_clrProtectPaneBorder = Color(255, 185, 185, 188);
	m_clrProtectPaneSep = Color(255, 242, 242, 242);
	m_clrProtectPaneBtnBgNormal = Color(255, 249, 249, 249);
	m_clrProtectPaneBtnBgHov = Color(255, 223, 223, 223);
	m_clrProtectPaneBtnBorderNormal = Color(255, 249, 249, 249);
	m_clrProtectPaneBtnBorderHov = Color(255, 223, 223, 223);
	m_clrProtectPaneBtnTitleText = Color(255, 91, 91, 91);
	m_clrProtectPaneBtnDescText = Color(255, 91, 91, 91);
	m_clrProtectPaneTitleText = Color(255, 61, 61, 61);
	m_fProtectPaneTitleFontSize = 12*0.75f;
	m_fProtectPaneBtnTitleFontSize = 12 * 0.75f;
	m_fProtectPaneBtnDescFontSize = 10 * 0.75f;
	m_nProtectPaneBtnMargin_H = 8;
	m_nProtectPaneBtnMargin_V = 4;
	m_clrSecDlgNoteBg = Color(255, 235, 235, 235);
	m_nProtectPaneIconWidth = 24;
	m_clrProtectDlgBtnBorderNormal = Color(255, 221, 221, 221);
	m_clrProtectDlgBtnSel = Color(255, 116, 121, 255);
	m_clrProtectDlgBtnHov = Color(255, 246, 246, 246);


	
	m_clrMenuBgNormal = Color(255, 235, 235, 235); 
	m_clrMenuBgDisabled =  Color(255, 249, 249, 249);
	m_clrMenuBgHov = Color(255, 209, 209, 209);
	m_clrMenuBgSelected = Color(255, 219, 219, 219);
	m_clrMenuTextNormal = Color(255, 31, 31, 31);
	m_clrMenuTextDisabled = Color(255, 219, 219, 219);
	m_clrMenuTextHilight = Color(255, 31, 31, 31);
	m_clrMenuTextSelected = Color(255, 31, 31, 31);

	m_clrMenuAccTextNormal = Color(255, 128, 128, 128);
	m_clrMenuAccTextDisabled = Color(255, 128, 128, 128);
	m_clrMenuAccTextHilight = Color(255, 128, 128, 128);
	m_clrMenuAccTextSelected = Color(255, 128, 128, 128);

	m_clrMenuCheck = Color(255, 31, 31, 31);
	m_clrMenuPopArrow = Color(255, 91, 91, 91);
	m_clrMenuSep = Color(255 * 0.7f, 198, 198, 198);
	m_nMenuItemIconWidth = 24;
	m_fMenuItemFontSize = 12.f * 0.75f;
	m_fMenuItemAccFontSize = 11.f * 0.75f;
	m_nContextMenuMinWidth = 360;
	m_nContextSubMenuMinWidth = 280;
	m_nMenuItemHeight = 32;

	
	m_clrShowModeMenuCheck = Color(255, 116, 121, 255);
	m_clrShowModeMenuTextSel = Color(255, 116, 121, 255);

	
	m_clrFloatPaneBg = Color(255, 248, 248, 248);
	m_clrFloatPaneBorder = Color(255, 212, 212, 212);
	m_clrText91 = Color(255, 91, 91, 91);
	m_clrText129 = Color(255, 129, 129, 129);
	m_clrTextMainHilight = Color(255, 116, 121, 255);
	
	m_fFloatPaneBtnFontSize = 14.f*0.75f;
	m_nFloatPaneBtnWidth = 30;
	m_nFloatPaneBtnIconWidth = 30;
	m_clrFloatPaneHov = Color(255, 239, 239, 239);
	m_nFloatPaneBtnSpace = 8;
	m_nFloatPaneBtnIconTextSpace = 4;

	m_nEditPaneCmbFontW = 162;
	m_nEditPaneCmbFontSizeW = 82;


	m_clrEditPaneCmbBorder = Color(255, 212, 212, 212);
	m_clrEditPaneCmbBorderHov = Color(255, 182, 182, 182);
	m_clrEditPaneCmbBg = Color(255, 248, 248, 248);
	m_clrEditPaneCmbBgHov = Color(255, 202, 202, 202);

	m_clrEditPaneBtnBorder = Color(255, 248, 248, 248);
	m_clrEditPaneBtnBorderHov = Color(255, 239, 239, 239);
	m_clrEditPaneBtnBorderChecked = Color(255, 116, 121, 255);
	m_clrEditPaneBtnBg = Color(255, 248, 248, 248);
	m_clrEditPaneBtnBgHov = Color(255, 239, 239, 239);
	m_clrEditPaneBtnBgChecked = Color(255, 116, 121, 255);

	m_nEditImgPaneIconWidth = 24;
	m_clrEditImgPaneEditBg = Color(255, 248, 248, 248);
	
	m_clrEditImgPaneEditBorder = Color(255, 212, 212, 212);
	m_clrEditImgPaneEditBorderHov = Color(255, 212, 212, 212);

	m_clrEditingBound = Color(255*0.8f, 109, 113, 228);
	m_clrEditObjBound = Color(255, 208, 208, 208);

	
	m_clrProgPaneBg = Color(255, 251, 251, 251);
	m_clrProgPaneProgBg = Color(255, 248, 246, 246);
	m_clrProgPaneProg = Color(255, 91, 115, 255);

	
	m_clrTextBookmark = Color(255, 61, 61, 61);
	m_clrTextBookmarkSel = Color(255, 91, 115, 255);
	m_clrBMBg = Gdiplus::Color(255, 235, 235, 235); 
	m_clrBMItemHov = Gdiplus::Color(255, 225, 225, 239);

	m_clrBMInsertLine = Color(255, 91, 115, 255);
	m_nBkExpandBtnIconWidth = 24;
	m_nBkItemIconWidth = 24;


	
	m_clrCrossReadingDlgPageViewBg = Color(255, 237, 237, 237);
	m_clrCrossReadingDlgPageViewBgHov = Color(255, 227, 227, 227);
	m_clrCrossReadingDlgPageViewBorder = Color(255, 223, 223, 223);
	m_clrCrossReadingDlgPageViewBorderHov = Color(255, 213, 213, 213);
	m_clrCrossReadingDlgPageBg = Color(255*0.3f, 255, 255, 255);
	m_clrCrossReadingDlgPageBgHov = Color(255*0.3f, 91, 255, 255);
	m_clrCrossReadingDlgBtnHov = Color(255, 239, 239, 239);

	
	m_clrAiAgentDlgWelTip = Color(255, 132, 132, 132);
	m_clrAiAgentDlgBg = Color(255, 235, 235, 235);
	m_clrAiAgentDlgBorder = Color(255, 221, 221, 221);
	m_clrAiAgentDlgCmdTextBg = Color(255, 224, 224, 224);
	m_clrAiAgentDlgParsedCmdTextBg = Color(255, 245, 245, 245);
	m_clrAiAgentDlgInputAreaBg = Color(255, 255, 255, 255);
	m_clrAiAgentDlgInputAreaBorder = Color(255, 235, 235, 238);
	m_clrAiAgentDlgInputAreaBorderHov = Color(255, 91, 115, 255);

	m_clrAiUploadDlgProgBg = Color(255, 248, 246, 246);
	m_clrAiUploadDlgProgHilight = Color(255, 91, 115, 255);

	
	m_clrTransPaneTitleDot = Color(255, 12, 206, 81);
	m_clrTransPaneTitleBar = Color(255, 255, 255, 255);
	m_clrTransPaneSrcAreaBg = Color(255, 255, 255, 255);
	m_clrTransPaneResultAreaBg = Color(255, 250, 250, 250);
	m_clrTransPaneAreaBorder = Color(255, 242, 242, 242);
	m_clrTransPaneCmbEngineBorder = Color(255*0.48f, 212, 212, 212);
	m_clrTransPaneCmbEngineBorderHov = Color(255, 255, 255, 255);
	m_clrTransPaneCmbEngineBg = Color(255, 250, 250, 250);
	m_clrTransPaneCmbEngineBgHov = Color(255, 237, 237, 237);
	m_clrTransPaneFlag = Color(255, 116, 121, 255);
	m_clrTransPaneBtnBg = Color(255, 243, 243, 243);
	m_clrTransPaneBtnBgHov = Color(255, 237, 237, 237);
	m_clrTransPaneToolBtnN = Gdiplus::Color(255, 116, 121, 255);
	m_clrTransPaneToolBtnHov = Gdiplus::Color(255, 102, 107, 248);

	m_clrTransPaneEditText = Gdiplus::Color(255, 49, 65, 88);

	
	m_clrTransDocDlg_FileItemBg = Color(255, 248, 248, 248);
	m_clrTransDocDlg_FileItemBorder = Color(255, 242, 242, 242);
	m_clrTransDocDlg_FileItemDescText = Color(255, 136, 135, 135);
	m_clrTransDocDlg_FileItemMoreBg_Hov = Color(255, 237, 237, 237);
	m_clrTransDocDlg_CmbLanToBorder = Color(255 * 0.48f, 212, 212, 212);
	m_clrTransDocDlg_CmbLanToBorderHov = Color(255, 212, 212, 212);
	m_clrTransDocDlg_CmbLanToBg = Color(255, 255, 255, 255);
	m_clrTransDocDlg_EditBgCold = Color(255, 249, 249, 249);
	m_clrTransDocDlg_ModeBorder = Color(255, 242, 242, 242);
	m_clrTransDocDlg_ModeBorderSel = Gdiplus::Color(255, 116, 121, 255);
	m_clrTransDocDlg_ModeInnerBg = Color(255, 250, 250, 250);
	m_clrTransDocDlg_ModeInnerBgSel = Gdiplus::Color(255, 158, 162, 255);
	m_clrTransDocDlg_ModeInnerBorder = Color(255, 212, 212, 212);
	m_clrTransDocDlg_ModeInnerBorderSel = Color(255, 158, 162, 255);
	m_clrTransDocDlg_SessionTip_Upgrade = Gdiplus::Color(255, 255, 123, 13);

	
	m_clrPhotoViewBg = Gdiplus::Color(255, 255, 255, 255);
	m_clrPhotoLayoutModeBg = Gdiplus::Color(255, 255, 255, 255);
	m_clrPhotoLayoutModeBorder = Gdiplus::Color(255, 228, 228, 228);
	m_clrPhotoLayoutModeBorderHov = Gdiplus::Color(255, 116, 121, 255);
	m_clrPhotoLayoutModeSquareBorder = Gdiplus::Color(255, 135, 135, 135);
	m_clrPhotoLayoutModeBorderBg = Gdiplus::Color(255, 245, 246, 247);
	m_clrPhotoPreViewBg = Gdiplus::Color(255, 249, 250, 252);
	m_clrPhotoPreViewBorder = Gdiplus::Color(255, 229, 230, 234);
	m_clrPhotoPreViewThumbPageBorder = Gdiplus::Color(255, 215, 215, 215);
	m_clrPhotoPreViewThumbPageBorderHov = Gdiplus::Color(255, 116, 121, 255);
	m_clrPhotoPreViewThumbPageBorderSel = Gdiplus::Color(255, 116, 121, 255);
	m_clrPhotoPreViewThumbPageBg = Gdiplus::Color(255, 255, 255, 255);
	m_clrPhotoPreViewThumbPageBgHov = Gdiplus::Color(255 * 0.1f, 116, 121, 255);
	m_clrPhotoPreViewThumbPageBgSel = Gdiplus::Color(255*0.1f, 116, 121, 255);

	m_clrPhotoViewBtnAddMoreBorder = Gdiplus::Color(255, 116, 121, 255);
	m_clrPhotoViewBtnAddMoreBorderHov = Gdiplus::Color(255, 116, 121, 255);
	m_clrPhotoViewBtnAddMoreBg = Gdiplus::Color(255, 255, 255, 255);
	m_clrPhotoViewBtnAddMoreBgHov = Gdiplus::Color(255, 116, 121, 255);
	m_clrPhotoViewBtnAddMoreText = Gdiplus::Color(255, 116, 121, 255);
	m_clrPhotoViewBtnAddMoreTextHov = Gdiplus::Color(255, 255, 255, 255);

	m_clrPhotoViewBtnCreateBorder = Gdiplus::Color(255, 116, 121, 255);
	m_clrPhotoViewBtnCreateBorderHov = Gdiplus::Color(255, 116, 121, 255);
	m_clrPhotoViewBtnCreateBg = Gdiplus::Color(255, 116, 121, 255);
	m_clrPhotoViewBtnCreateBgHov = Gdiplus::Color(255, 102, 107, 248);
	m_clrPhotoViewBtnCreateText = Gdiplus::Color(255, 255, 255, 255);
	m_clrPhotoViewBtnCreateTextHov = Gdiplus::Color(255, 255, 255, 255);
	m_clrPhotoViewDescText = Gdiplus::Color(255*0.8f, 61, 61, 61);
	m_clrPhotoViewThumPageIndex = Gdiplus::Color(255 * 0.6f, 0, 0, 0);


	
	m_clrPopupBg = Color(255, 181,190,247);
	m_clrPopupEditBg = Color(255, 255, 255, 255);
	m_clrPopupBg1 = Color(255, 163, 224, 224);
	m_clrPopupBg2 = Color(255, 244, 247, 181);
	m_clrPopupBg3 = Color(255, 247, 181, 233);
	m_clrPopupBg4 = Color(255, 181, 202, 247);
	m_clrPopupBottomBar = Color(255, 47, 47, 47);
	m_clrPopupScrollBar = Color(255*0.4f, 255, 255, 255);
	m_clrPopupScrollBarHov = Color(255 * 0.68f, 255, 255, 255);
	m_clrPopupFontDropBorder = Color(255*0.13f, 255, 255, 255);
	m_clrPopupFontDropBorderHov = Color(255 * 0.13f, 255, 255, 255);
	m_clrPopupFontDropBg = Color(255*0.06f, 255, 255, 255);
	m_clrPopupFontDropBgHov = Color(255 * 0.15f, 255, 255, 255);
	m_clrPopupFontDropText = Color(255, 255, 255, 255);
	m_clrPopupFontDropTextHov = Color(255, 255, 255, 255);
	m_clrPopupSaveBtnBg = Color(255, 116, 121, 255);
	m_clrPopupSaveBtnBgHov = Color(255, 134, 138, 251);
	m_clrPopupSaveBtnBorder = Color(255, 116, 121, 255);
	m_clrPopupSaveBtnBorderHov = Color(255, 134, 138, 251);
	m_clrPopupSaveBtnText = Color(255, 231, 234, 252);
	m_clrPopupSaveBtnTextHov = Color(255, 231, 234, 252);


	m_clrPopupTipBg = Color(255, 61, 61, 61);
	m_clrPopupTipText = Color(255, 168, 168, 168);

	
	m_clrFtPanelBg = Color(255, 0x33, 0x33, 0x33);
	m_clrFtPanelBorder = Color(255, 0x45, 0x45, 0x45);
	m_clrFtPanelDivider = Color(255, 0x41, 0x41, 0x41);
	m_clrFtPanelText = Color(255, 0xF2, 0xF2, 0xF2);
	m_clrFtPanelTextMuted = Color(255, 0xA6, 0xA6, 0xA6);
	m_clrFtPanelHover = Color(255, 0x3B, 0x3B, 0x3B);
	m_clrFtPanelInnerBg = Color(255, 0x22, 0x22, 0x22);
	m_clrFtPanelInnerBorder = Color(255, 0x55, 0x55, 0x55);
	m_clrFtPanelAccent = Color(255, 0x8C, 0x8C, 0xFF);
	m_clrFtPanelSwatchBorder = Color(255, 0x5C, 0x5C, 0x5C);

	
	m_nTitleLogoWidth = ScaleWidth(m_nTitleLogoWidth);
	m_nTabBarNewFileBtnWidth = ScaleWidth(m_nTabBarNewFileBtnWidth);
	m_nTitleBtnWidth = ScaleWidth(m_nTitleBtnWidth);
	m_nIconAndTabSpace = ScaleWidth(m_nIconAndTabSpace);
	m_nQuickBtnWidth = ScaleWidth(m_nQuickBtnWidth);
	m_nItemFileIcon = ScaleWidth(m_nItemFileIcon);
	m_nItemMoreIconWidth = ScaleWidth(m_nItemMoreIconWidth);
	m_nFileBarIconWidth = ScaleWidth(m_nFileBarIconWidth);
	
	ScaleRect(m_rcQuikAccess); ScaleRect(m_rcOpenBtn); ScaleRect(m_rcOpenBtnImg);
	ScaleRect(m_rcCreateBtn); ScaleRect(m_rcCreateBtnImg);
	m_nCreateBtnPlusIconWidth = ScaleWidth(m_nCreateBtnPlusIconWidth);
	ScaleRect(m_rcQuikToolBtn1); ScaleRect(m_rcQuikToolBtn2); ScaleRect(m_rcQuikToolBtn3);
	ScaleRect(m_rcQuikToolBtn4); ScaleRect(m_rcQuikToolBtn5); ScaleRect(m_rcQuikToolBtnMore);
	m_nQuikToolIconWidth = ScaleWidth(m_nQuikToolIconWidth);
	m_nQuikToolTextIconSpace = ScaleWidth(m_nQuikToolTextIconSpace);
	m_nQuikToolIconTextSpace = ScaleWidth(m_nQuikToolIconTextSpace);
	
	ScaleRect(m_rcAllFile); ScaleRect(m_rcRecentFileBtn); ScaleRect(m_rcStarBtn);
	ScaleRect(m_rcCloundBtn);

	m_nListLeft = ScaleWidth(m_nListLeft);
	m_nListTop = ScaleWidth(m_nListTop);
	
	m_nListIconWidth = ScaleWidth(m_nListIconWidth);
	
	m_nListItemWidth = ScaleWidth(m_nListItemWidth);
	m_nListItemHeight = ScaleWidth(m_nListItemHeight);
	m_nListItemSpaceV = ScaleWidth(m_nListItemSpaceV);
	m_nListItemSepHeight = ScaleWidth(m_nListItemSepHeight);
	m_nListItemMarginLeft = ScaleWidth(m_nListItemMarginLeft);
	m_nListItemTitleOffsetX = ScaleWidth(m_nListItemTitleOffsetX);
	m_nListItemMoreBtnMarginRight = ScaleWidth(m_nListItemMoreBtnMarginRight);
	m_nListItemDateMarginInnerBtn = ScaleWidth(m_nListItemDateMarginInnerBtn);
	m_nListItemSepBetweenDateAndSie = ScaleWidth(m_nListItemSepBetweenDateAndSie);
	m_nListItemSizeDataLeftMarginInnerBtn = ScaleWidth(m_nListItemSizeDataLeftMarginInnerBtn);
	m_nListItemInnerBtnWidth = ScaleWidth(m_nListItemInnerBtnWidth);
	m_nListItemInnerBtnSpace = ScaleWidth(m_nListItemInnerBtnSpace);
	
	ScaleRect(m_rcListRefreshBtn);
	ScaleRect(m_rcListItemModeBtn);
	ScaleRect(m_rcListIconModeBtn);
	ScaleRect(m_rcListClearBtn);
	

	m_nTabWidth = ScaleWidth(m_nTabWidth);
	m_nTabHeight = ScaleWidth(m_nTabHeight);
	m_fTabFontSize = ScaleFontsize(m_fTabFontSize);
	m_nTabNewBtnFileWidth = ScaleWidth(m_nTabNewBtnFileWidth);
	m_fBottomViewBarFontsize = ScaleFontsize(m_fBottomViewBarFontsize);
	m_fFileBarFontSize = ScaleFontsize(m_fFileBarFontSize);
	m_fThumbLabelFontSize = ScaleFontsize(m_fThumbLabelFontSize);
	m_fMainBarFontSize = ScaleFontsize(m_fMainBarFontSize);
	m_nMainBarBtnSpace = ScaleWidth(m_nMainBarBtnSpace);
	m_fHomeBlockTitleFontSize = ScaleFontsize(m_fHomeBlockTitleFontSize);
	m_fHomeBtnTitleFontSize = ScaleFontsize(m_fHomeBtnTitleFontSize);
	m_fHomeBtnTitleFontSize2 = ScaleFontsize(m_fHomeBtnTitleFontSize2);
	m_fHomeBtnTitleFontSize3 = ScaleFontsize(m_fHomeBtnTitleFontSize3);
	m_fHomeBtnTitleFontSize4 = ScaleFontsize(m_fHomeBtnTitleFontSize4);
	m_nNavBarIconWidth = ScaleWidth(m_nNavBarIconWidth);
	m_nNavBarWidth = ScaleWidth(m_nNavBarWidth);
	m_nNavBarBtnWidth = ScaleWidth(m_nNavBarBtnWidth);
	m_nNavViewNoElementsWidth = ScaleWidth(m_nNavViewNoElementsWidth);
	m_nNavViewToolbarIconWidth = ScaleWidth(m_nNavViewToolbarIconWidth);
	m_nNavViewToolbarBtnWidth = ScaleWidth(m_nNavViewSliderWidth);
	m_nNavViewSliderWidth = ScaleWidth(m_nNavViewSliderWidth);
	m_nNavAnnotsViewItemIconWidth = ScaleWidth(m_nNavAnnotsViewItemIconWidth);
	m_nNavAnnotsViewItemBtnWidth = ScaleWidth(m_nNavAnnotsViewItemBtnWidth);
	m_nNavAnnotTypeIconWidth = ScaleWidth(m_nNavAnnotTypeIconWidth);

	
	m_fNavAnnotItemTitleFontSize = ScaleFontsize(m_fNavAnnotItemTitleFontSize);
	m_fNavAnnotItemContentFontSize = ScaleFontsize(m_fNavAnnotItemContentFontSize);
	m_fNavAttachItemTitleFontsize = ScaleFontsize(m_fNavAttachItemTitleFontsize);
	m_fNavAttachItemDateFontsize = ScaleFontsize(m_fNavAttachItemDateFontsize);
	m_fNavAttachItemSizeFontsize = ScaleFontsize(m_fNavAttachItemSizeFontsize);
	m_fNavAttachItemDescFontsize = ScaleFontsize(m_fNavAttachItemDescFontsize);
	m_nDlgTitleFontSize = ScaleFontsize(m_nDlgTitleFontSize);
	m_fDlgCmbItemTextFontSize = ScaleFontsize(m_fDlgCmbItemTextFontSize);
	m_fDlgTabBtnFontSize = ScaleFontsize(m_fDlgTabBtnFontSize);
	m_nDlgHF_LayoutBtnIconWidth = ScaleWidth(m_nDlgHF_LayoutBtnIconWidth);
	m_nDlgHF_PageNumberBtnIconWidth = ScaleWidth(m_nDlgHF_PageNumberBtnIconWidth);
	m_nDlgHF_MarginBtnIconWidth = ScaleWidth(m_nDlgHF_MarginBtnIconWidth);
	m_fDlgEditFontSize = ScaleFontsize(m_fDlgEditFontSize);
	m_fDlgBtnOKFontSize = ScaleFontsize(m_fDlgBtnOKFontSize);
	m_nMainToolBarIconWidth = ScaleWidth(m_nMainToolBarIconWidth);
	m_nMainToolBarBtnWidth = ScaleWidth(m_nMainToolBarBtnWidth);
	m_nMainToolBarMarginH = ScaleWidth(m_nMainToolBarMarginH);
	m_nMainToolBarMarginV = ScaleWidth(m_nMainToolBarMarginV);
	m_fMainToolBarFontSize = ScaleFontsize(m_fMainToolBarFontSize);
	m_nBottomViewBarIconWidth = ScaleWidth(m_nBottomViewBarIconWidth);
	m_nBottomViewBarBtnWidth = ScaleWidth(m_nBottomViewBarBtnWidth);
	m_nBottomViewExpandIconWidth = ScaleWidth(m_nBottomViewExpandIconWidth);
	m_nBottomViewExpandBtnWidth = ScaleWidth(m_nBottomViewExpandBtnWidth);

	m_fProtectPaneTitleFontSize = ScaleFontsize(m_fProtectPaneTitleFontSize);
	m_fProtectPaneBtnTitleFontSize = ScaleFontsize(m_fProtectPaneBtnTitleFontSize);
	m_fProtectPaneBtnDescFontSize = ScaleFontsize(m_fProtectPaneBtnDescFontSize);
	m_nProtectPaneBtnMargin_H = ScaleWidth(m_nProtectPaneBtnMargin_H);
	m_nProtectPaneBtnMargin_V = ScaleWidth(m_nProtectPaneBtnMargin_V);
	m_nProtectPaneIconWidth = ScaleWidth(m_nProtectPaneIconWidth);
	m_nMenuItemIconWidth = ScaleWidth(m_nMenuItemIconWidth);
	m_fMenuItemFontSize = ScaleFontsize(m_fMenuItemFontSize);
	m_fMenuItemAccFontSize = ScaleFontsize(m_fMenuItemAccFontSize);
	m_nContextMenuMinWidth = ScaleWidth(m_nContextMenuMinWidth);
	m_nContextSubMenuMinWidth = ScaleWidth(m_nContextSubMenuMinWidth);
	m_nMenuItemHeight = ScaleWidth(m_nMenuItemHeight);
	m_fFloatPaneBtnFontSize = ScaleFontsize(m_fFloatPaneBtnFontSize);
	m_nFloatPaneBtnWidth = ScaleWidth(m_nFloatPaneBtnWidth);
	m_nFloatPaneBtnIconWidth = ScaleWidth(m_nFloatPaneBtnIconWidth);
	m_nFloatPaneBtnSpace = ScaleWidth(m_nFloatPaneBtnSpace);
	m_nFloatPaneBtnIconTextSpace = ScaleWidth(m_nFloatPaneBtnIconTextSpace);
	m_nEditPaneCmbFontW = ScaleWidth(m_nEditPaneCmbFontW);
	m_nEditPaneCmbFontSizeW = ScaleFontsize(m_nEditPaneCmbFontSizeW);
	m_nEditImgPaneIconWidth = ScaleWidth(m_nEditImgPaneIconWidth);
	

	
	
	
	LoadThemePrefs();
	m_bInited = TRUE;
}

static void _LoadPDFIcons(CTypedPtrArray<CPtrArray, IPDF_DIBitmap*>& ls,
	UINT resID,  int w, int h, 
	int iStartPage = -1, int iEndPage=-1, 
	int variable_icon_widths[] = NULL, int len_widths = 0,
	int variable_icon_heights[] = NULL, int len_heights = 0) {

	
	HRSRC hRes = FindResource(AfxGetInstanceHandle(),
		MAKEINTRESOURCE(resID), 
		_T("PDF")); 

	if (hRes != nullptr)
	{
		HGLOBAL hGlobal = LoadResource(AfxGetInstanceHandle(), hRes);
		if (hGlobal != nullptr)
		{
			
			LPVOID pData = LockResource(hGlobal);
			DWORD dwSize = SizeofResource(AfxGetInstanceHandle(), hRes);

			
			IPDF_Document* pDoc = PDSDK_NewDocument();
			int n = pDoc->Open((void*)pData, dwSize);
			if (n != 0) {
				PDSDK_ReleaseDocument(pDoc);
				return;
			}

			int nPages = pDoc->GetPageCount();
			if (iStartPage < 0) {
				iStartPage = 0;
			}
			if (iEndPage < 0) {
				iEndPage = nPages - 1;
			}
			int nSelPage = iEndPage - iStartPage + 1;
			BOOL bUseVarW = (variable_icon_widths != NULL)
				&& (nSelPage == len_widths) && (nSelPage == len_heights);
			for (int i = iStartPage; i <= iEndPage; i++) {
				IPDF_Page* pPage = pDoc->GetPage(i);
				pPage->ParseContent();

				int w1 = w;
				int h1 = h;
				IPDF_Matrix* pCTM = PDSDK_NewMatrix();
				if (bUseVarW) {
					w1 = variable_icon_widths[i - iStartPage];
					h1 = variable_icon_heights[i - iStartPage];
				}
				pPage->GetDisplayMatrix(pCTM, 0, 0, w1, h1, 0);
				IPDF_DIBitmap* pBmp = PDSDK_NewDIBitmap(DIB_ARGB, w1, h1);
				pBmp->Clear(COLOR_ARGB_MAKE(0, 255, 255, 255));
				IPDF_RenderContext* pRender = PDSDK_NewRenderContext();
				pRender->Create(pPage, pCTM);
				RENDER_OPTION opt;
				opt.m_BackColor = COLOR_ARGB_MAKE(0, 255, 255, 255);
				opt.m_ForeColor = COLOR_ARGB_MAKE(0, 0, 0, 0);
				opt.m_ColorMode = PDSDK_RENDER_COLOR_NORMAL;
				opt.m_Flags = PDSDK_RENDER_CLEARTYPE;
				pRender->Render(pBmp, pCTM, &opt);

				ls.Add(pBmp);

				pCTM->Release();
				pRender->Release();
				pPage->Release();
			}

			pDoc->Close();
			PDSDK_ReleaseDocument(pDoc);

			
			UnlockResource(hGlobal);
		}
	}
}
void CSkinMgr::LoadStyle()
{
	

	
	
}








struct ThemeTriad { BYTE top[3]; BYTE left[3]; BYTE right[3]; };
static const ThemeTriad s_themeTriad[CSkinMgr::ThemeCount] = {
	
	{ {0xF5,0xF5,0xF5}, {0x74,0x79,0xFF}, {0xD8,0xD8,0xD8} }, 
	{ {0xD3,0xE3,0xFD}, {0x0B,0x57,0xD0}, {0xC7,0xC7,0xC7} }, 
	{ {0x91,0xF4,0xE7}, {0x00,0x6A,0x62}, {0x74,0xD7,0xCB} }, 
	{ {0xBB,0xF1,0xA9}, {0x3B,0x69,0x30}, {0xA0,0xD4,0x90} }, 
	{ {0xFF,0xDC,0xC7}, {0x8E,0x4E,0x1C}, {0xFF,0xB7,0x87} }, 
	{ {0xFF,0xD9,0xDF}, {0x92,0x47,0x59}, {0xFF,0xB1,0xC0} }, 
	{ {0xFF,0xD7,0xF5}, {0x83,0x4A,0x7D}, {0xF6,0xB0,0xEA} }, 
	{ {0xE3,0xE3,0xE3}, {0x0B,0x57,0xD0}, {0xC7,0xC7,0xC7} }, 
	{ {0xD6,0xE3,0xFF}, {0x3A,0x5E,0x98}, {0xAA,0xC7,0xFF} }, 
	{ {0xD4,0xE6,0xE9}, {0x51,0x61,0x64}, {0xB8,0xCA,0xCD} }, 
	{ {0xFB,0xDC,0xCC}, {0x70,0x5A,0x4D}, {0xDE,0xC1,0xB1} }, 
	{ {0xD6,0xE3,0xFF}, {0x52,0x5F,0x77}, {0xBA,0xC7,0xE3} }, 
	{ {0xDA,0xE6,0xD3}, {0x56,0x62,0x53}, {0xBE,0xCA,0xB8} }, 
	{ {0xFC,0xE2,0x7C}, {0x6F,0x5D,0x00}, {0xDE,0xC6,0x63} }, 
	{ {0xFA,0xDB,0xDF}, {0x70,0x58,0x5C}, {0xDD,0xBF,0xC3} }, 
};







static const int s_arrPresetThemes[] = {
	CSkinMgr::ThemeBlue, CSkinMgr::ThemeGraphite, CSkinMgr::ThemeIndigo,
	CSkinMgr::ThemeSlate, CSkinMgr::ThemeCyan, CSkinMgr::ThemeTeal,
	CSkinMgr::ThemeGreen, CSkinMgr::ThemeOlive, CSkinMgr::ThemeYellow,
	CSkinMgr::ThemeOrange, CSkinMgr::ThemeBrown, CSkinMgr::ThemeRed,
	CSkinMgr::ThemeRose, CSkinMgr::ThemePink, CSkinMgr::ThemeArko,
};

int CSkinMgr::GetPresetThemeCount()
{
	return _countof(s_arrPresetThemes);
}

int CSkinMgr::GetPresetTheme(int i)
{
	if (i < 0 || i >= GetPresetThemeCount()) {
		return ThemeArko;
	}
	return s_arrPresetThemes[i];
}

static BYTE _ClampByte(float v)
{
	if (v <= 0.0f) return 0;
	if (v >= 255.0f) return 255;
	return (BYTE)(v + 0.5f);
}

Gdiplus::Color CSkinMgr::MixColor(Gdiplus::Color base, Gdiplus::Color accent, float t)
{
	if (t < 0.0f) t = 0.0f;
	if (t > 1.0f) t = 1.0f;
	return Gdiplus::Color(255,
		_ClampByte(base.GetR() + (accent.GetR() - base.GetR()) * t),
		_ClampByte(base.GetG() + (accent.GetG() - base.GetG()) * t),
		_ClampByte(base.GetB() + (accent.GetB() - base.GetB()) * t));
}

Gdiplus::Color CSkinMgr::GetThemeAccent(int nThemeId)
{
	if (nThemeId < 0 || nThemeId >= ThemeCount) {
		nThemeId = ThemeArko;
	}
	const BYTE* p = s_themeTriad[nThemeId].left;
	return Gdiplus::Color(255, p[0], p[1], p[2]);
}

Gdiplus::Color CSkinMgr::GetThemeTop(int nThemeId)
{
	if (nThemeId < 0 || nThemeId >= ThemeCount) nThemeId = ThemeArko;
	const BYTE* p = s_themeTriad[nThemeId].top;
	return Gdiplus::Color(255, p[0], p[1], p[2]);
}

Gdiplus::Color CSkinMgr::GetThemeRight(int nThemeId)
{
	if (nThemeId < 0 || nThemeId >= ThemeCount) nThemeId = ThemeArko;
	const BYTE* p = s_themeTriad[nThemeId].right;
	return Gdiplus::Color(255, p[0], p[1], p[2]);
}

BOOL CSkinMgr::SystemUsesDarkApps()
{
	DWORD nUseLight = 1;
	DWORD cb = sizeof(nUseLight);
	LSTATUS st = ::RegGetValueW(HKEY_CURRENT_USER,
		L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
		L"AppsUseLightTheme", RRF_RT_REG_DWORD, NULL, &nUseLight, &cb);
	if (st != ERROR_SUCCESS) {
		return FALSE;   
	}
	return nUseLight == 0;
}

BOOL CSkinMgr::IsDarkMode() const
{
	if (m_nThemeMode == ThemeDark) return TRUE;
	if (m_nThemeMode == ThemeDevice) return SystemUsesDarkApps();
	return FALSE;
}



HBRUSH CSkinMgr::GetDlgFieldBrush(BOOL bEnabled)
{
	HBRUSH& hBrush = bEnabled ? m_hDlgFieldBrush : m_hDlgFieldBrushCold;
	COLORREF& clrCache = bEnabled ? m_clrDlgFieldBrush : m_clrDlgFieldBrushCold;
	COLORREF clr = (bEnabled ? m_clrDlgEditBg : m_clrDlgEditBgCold).ToCOLORREF();
	if (hBrush == NULL || clrCache != clr) {
		if (hBrush != NULL) {
			::DeleteObject(hBrush);
			hBrush = NULL;
		}
		hBrush = ::CreateSolidBrush(clr);
		clrCache = clr;
	}
	return hBrush;
}



HBRUSH CSkinMgr::ApplyDlgField(CDC* pDC, BOOL bEnabled)
{
	if (pDC)
	{
		pDC->SetBkColor((bEnabled ? m_clrDlgEditBg : m_clrDlgEditBgCold).ToCOLORREF());
		pDC->SetBkMode(TRANSPARENT);
	}
	return GetDlgFieldBrush(bEnabled);
}



void CSkinMgr::_InvertBitmap(IPDF_DIBitmap* pBmp)
{
	if (!pBmp) return;
	const int bpp = pBmp->GetBpp();
	if (bpp != 32 && bpp != 24) return;
	const int w = pBmp->GetWidth();
	const int h = pBmp->GetHeight();
	const unsigned int pitch = pBmp->GetPitch();
	unsigned char* p = pBmp->GetPixels();
	if (!p || w <= 0 || h <= 0) return;
	const int step = bpp / 8;
	for (int y = 0; y < h; ++y) {
		unsigned char* row = p + (size_t)y * pitch;
		for (int x = 0; x < w; ++x) {
			unsigned char* q = row + (size_t)x * step;
			if (bpp == 32) {
				if (q[3] == 0) continue;
				q[0] = (unsigned char)(255 - q[0]);
				q[1] = (unsigned char)(255 - q[1]);
				q[2] = (unsigned char)(255 - q[2]);
			} else {
				q[0] = (unsigned char)(255 - q[0]);
				q[1] = (unsigned char)(255 - q[1]);
				q[2] = (unsigned char)(255 - q[2]);
			}
		}
	}
}

void CSkinMgr::_InvertIconAt(CTypedPtrArray<CPtrArray, IPDF_DIBitmap*>& ls, int iPage)
{
	if (iPage < 0 || iPage >= ls.GetSize()) return;
	_InvertBitmap(ls[iPage]);
}

void CSkinMgr::_InvertIconSet(CTypedPtrArray<CPtrArray, IPDF_DIBitmap*>& ls, int nSkipPage)
{
	for (int i = 0; i < ls.GetSize(); ++i) {
		if (i == nSkipPage) continue;
		_InvertBitmap(ls[i]);
	}
}

void CSkinMgr::_InvertSetIfDark(CTypedPtrArray<CPtrArray, IPDF_DIBitmap*>& ls, int nSkipPage)
{
	if (!IsDarkMode()) return;
	_InvertIconSet(ls, nSkipPage);
}



BOOL CSkinMgr::_IsMonochromeBitmap(IPDF_DIBitmap* pBmp)
{
	if (!pBmp) return FALSE;
	const int bpp = pBmp->GetBpp();
	if (bpp != 32 && bpp != 24) return FALSE;
	const int w = pBmp->GetWidth();
	const int h = pBmp->GetHeight();
	const unsigned int pitch = pBmp->GetPitch();
	const unsigned char* p = pBmp->GetPixels();
	if (!p || w <= 0 || h <= 0) return FALSE;
	const int step = bpp / 8;
	int nOpaque = 0;
	for (int y = 0; y < h; ++y) {
		const unsigned char* row = p + (size_t)y * pitch;
		for (int x = 0; x < w; ++x) {
			const unsigned char* q = row + (size_t)x * step;
			if (bpp == 32 && q[3] <= 16) continue;   
			++nOpaque;
			int r = q[2], g = q[1], b = q[0];        
			int d1 = r > g ? r - g : g - r;
			int d2 = g > b ? g - b : b - g;
			int d3 = r > b ? r - b : b - r;
			if (d1 > 12 || d2 > 12 || d3 > 12) return FALSE;
			if (nOpaque > 4000) return TRUE;         
		}
	}
	return nOpaque > 0;
}

void CSkinMgr::_InvertMonoSet(CTypedPtrArray<CPtrArray, IPDF_DIBitmap*>& ls)
{
	for (int i = 0; i < ls.GetSize(); ++i) {
		if (_IsMonochromeBitmap(ls[i])) {
			_InvertBitmap(ls[i]);
		}
	}
}

void CSkinMgr::_InvertMonoSetIfDark(CTypedPtrArray<CPtrArray, IPDF_DIBitmap*>& ls)
{
	if (!IsDarkMode()) return;
	_InvertMonoSet(ls);
}

void CSkinMgr::ThemeMonochromeBitmap(IPDF_DIBitmap* pBmp)
{
	if (!IsDarkMode() || !pBmp) return;
	if (_IsMonochromeBitmap(pBmp)) {
		_InvertBitmap(pBmp);
	}
}

void CSkinMgr::_ToggleDarkIcons()
{
	
	_InvertIconSet(m_lsTitleBarIcons, 0);   
	_InvertIconSet(m_lsFileBarIcons);
	_InvertIconSet(m_lsNavBarIcons);
	_InvertIconSet(m_lsNavThumbToolBarIcons);
	_InvertIconSet(m_lsNavAnnotTypeIcons);
	_InvertIconSet(m_lsNavOutlineToolBarIcons);
	_InvertIconSet(m_lsNavAnnotsToolBarIcons);
	_InvertIconSet(m_lsNavAttachmentToolBarIcons);
	_InvertIconSet(m_lsNavSearchToolBarIcons);
	_InvertIconSet(m_lsMainToolBarCommonIcons);
	_InvertIconSet(m_lsReadBarIcons, ICON_MAINTOOLS_READ_AI - 1);
	_InvertIconSet(m_lsEditBarIcons, ICON_MAINTOOLS_READ_AI - 1);
	_InvertIconSet(m_lsCommentBarIcons);
	_InvertIconSet(m_lsConvertBarIcons, ICON_MAINTOOLS_READ_AI - 1);
	_InvertIconSet(m_lsOrganizeBarIcons, ICON_MAINTOOLS_READ_AI - 1);
	_InvertIconSet(m_lsProtectBarIcons, ICON_MAINTOOLS_READ_AI - 1);
	_InvertIconSet(m_lsToolsBarIcons, ICON_MAINTOOLS_READ_AI - 1);
	_InvertIconSet(m_lsBottomViewBarIcons);
	_InvertIconSet(m_lsDlgEditArrows);
	_InvertMonoSet(m_lsProtectionPaneIcons);
	_InvertMonoSet(m_lsCommentContextPaneIcons);

	
	
	for (int i = 11; i <= 14; ++i) _InvertIconAt(m_lsHomeIcons, i);
	_InvertIconAt(m_lsHomeIcons, 16);

	if (m_pDropArrowBmp) _InvertBitmap(m_pDropArrowBmp);
	if (m_pBtnSepBmp)	_InvertBitmap(m_pBtnSepBmp);
}

static BOOL CALLBACK _PostThemeChangedToProcWindow(HWND hWnd, LPARAM lParam)
{
	DWORD nPid = 0;
	::GetWindowThreadProcessId(hWnd, &nPid);
	if (nPid == (DWORD)lParam) {
		::PostMessage(hWnd, WM_AMD_THEME_CHANGED, 0, 0);
		
		
		::RedrawWindow(hWnd, NULL, NULL,
			RDW_INVALIDATE | RDW_ALLCHILDREN | RDW_UPDATENOW);
	}
	return TRUE;
}

void CSkinMgr::SendThemeChanged()
{
	
	
	
	::EnumWindows(&_PostThemeChangedToProcWindow, (LPARAM)::GetCurrentProcessId());
}

void CSkinMgr::LoadThemePrefs()
{
	CAmdEdt_RegisterMgr reg;
	int nTheme = (int)reg.GetProfileInt(L"Appearance", L"Theme", ThemeArko);
	int nMode = (int)reg.GetProfileInt(L"Appearance", L"Mode", ThemeLight);
	BOOL bCustom = (BOOL)reg.GetProfileInt(L"Appearance", L"CustomOn", 0);
	DWORD dwCustom = (DWORD)reg.GetProfileInt(L"Appearance", L"CustomColor", 0);
	if (dwCustom != 0) {
		
		m_clrCustomAccent = Gdiplus::Color(255,
			(BYTE)((dwCustom >> 16) & 0xFF),
			(BYTE)((dwCustom >> 8) & 0xFF),
			(BYTE)(dwCustom & 0xFF));
	}
	m_bUseCustomAccent = bCustom;
	m_nAccountThemeRev = (int)reg.GetProfileInt(L"Appearance", L"AccountThemeRev", 0);
	



	if (reg.GetProfileInt(L"Appearance", L"ViewBgOn", 0) != 0) {
		const DWORD dwBg = (DWORD)reg.GetProfileInt(L"Appearance", L"ViewBgColor", 0);
		if (dwBg != 0) {
			m_clrCustomViewBg = Gdiplus::Color(255,
				(BYTE)((dwBg >> 16) & 0xFF),
				(BYTE)((dwBg >> 8) & 0xFF),
				(BYTE)(dwBg & 0xFF));
			m_bUseCustomViewBg = TRUE;
		}
	}
	ApplyTheme(nTheme, nMode, FALSE, FALSE, FALSE);
}

BOOL CSkinMgr::ApplyTheme(int nThemeId, int nMode, BOOL bSave, BOOL bBroadcast,
                          BOOL bFromUser)
{
	if (nThemeId < 0 || nThemeId >= ThemeCount) {
		nThemeId = ThemeArko;
	}
	if (nMode < ThemeLight || nMode > ThemeDevice) {
		nMode = ThemeLight;
	}
	m_nThemeId = nThemeId;
	m_nThemeMode = nMode;

	










	if (bFromUser && m_bUseCustomViewBg) {
		m_bUseCustomViewBg = FALSE;
		CAmdEdt_RegisterMgr reg;
		reg.WriteProfileInt(L"Appearance", L"ViewBgOn", 0);
	}

	
	
	
	
	
	const BOOL bDark = IsDarkMode();
	if (!bDark) {
		m_clrText36     = Gdiplus::Color(255, 36, 36, 36);
		m_clrText61     = Gdiplus::Color(255, 61, 61, 61);
		m_clrText61_2   = Gdiplus::Color((BYTE)(255 * 0.7f), 61, 61, 61);
		m_clrText61_3   = Gdiplus::Color((BYTE)(255 * 0.6f), 61, 61, 61);
		m_clrText61_4   = Gdiplus::Color((BYTE)(255 * 0.5f), 61, 61, 61);
		m_clrText77     = Gdiplus::Color(255, 77, 77, 77);
		m_clrText77_06  = Gdiplus::Color((BYTE)(255 * 0.6f), 77, 77, 77);
		m_clrText89     = Gdiplus::Color(255, 89, 89, 89);
		m_clrText91     = Gdiplus::Color(255, 91, 91, 91);
		m_clrText129    = Gdiplus::Color(255, 129, 129, 129);
		m_clrItemMoreNormal = Gdiplus::Color(255, 182, 186, 194);
	}

	
	
	
	const BOOL bOriginalLook = (nThemeId == ThemeArko && !m_bUseCustomAccent && !IsDarkMode());

	const Gdiplus::Color accent = m_bUseCustomAccent ? m_clrCustomAccent : GetThemeAccent(nThemeId);
	m_clrAccent = accent;
	
	m_clrAccentHover = Gdiplus::Color(255,
		_ClampByte(accent.GetR() * 0.88f),
		_ClampByte(accent.GetG() * 0.88f),
		_ClampByte(accent.GetB() * 0.88f));

	auto mix = [&](BYTE r, BYTE g, BYTE b, float t) {
		if (bOriginalLook) return Gdiplus::Color(255, r, g, b);
		return MixColor(Gdiplus::Color(255, r, g, b), accent, t);
	};

	
	
	
	m_clrTitleBarBg  = bOriginalLook ? Gdiplus::Color(255, 245, 245, 245) : mix(255, 255, 255, 0.08f);
	m_clrToolPaneBg  = mix(245, 245, 245, 0.08f);
	m_clrMainFrmBorder = m_clrToolPaneBg;      
	m_clrWhiter      = mix(255, 255, 255, 0.03f);
	m_clrViewBg      = bOriginalLook ? Gdiplus::Color(255, 230, 230, 230) : mix(237, 237, 237, 0.05f);   
	
	
	
	
	
	m_clrTitleBarBorder     = MixColor(m_clrTitleBarBg, accent, 0.22f);
	m_clrTitleBarBtnHovering = mix(239, 239, 239, 0.16f);

	
	
	
	
	
	
	m_clrTabNormal   = MixColor(m_clrTitleBarBg, accent, 0.03f);
	m_clrTabHov      = MixColor(m_clrTitleBarBg, accent, 0.14f);
	m_clrTabSel      = MixColor(m_clrTitleBarBg, accent, 0.22f);
	m_clrTabTextNormal = Gdiplus::Color(255, 61, 61, 61);
	m_clrTabTextSel    = Gdiplus::Color(255, 61, 61, 61);
	m_clrTabCloseBtn   = Gdiplus::Color(255, 145, 145, 142);

	
	m_clrMainBarTextHovering = accent;
	m_clrMainBarTextChecked  = accent;
	
	
	m_clrMainBarBtnHovering  = Gdiplus::Color(48, accent.GetR(), accent.GetG(), accent.GetB());
	m_clrMainBarBtnSelected  = m_clrMainBarBtnHovering;

	
	m_clrNavBarBg      = bOriginalLook ? Gdiplus::Color(255, 235, 235, 235) : mix(242, 242, 242, 0.10f);
	m_clrNavBarBorder  = mix(225, 225, 225, 0.10f);
	m_clrNavViewBg     = bOriginalLook ? Gdiplus::Color(255, 235, 235, 235) : mix(240, 240, 240, 0.10f);
	m_clrNavViewTitleWndBg = m_clrNavViewBg;
	m_clrNavBarBtnHovering = mix(235, 235, 239, 0.18f);
	m_clrNavBarBtnSelected = accent;
	m_clrNavViewTitleBtnHovering = mix(240, 240, 240, 0.16f);
	m_clrNavViewTitleBtnSelected = mix(230, 230, 230, 0.16f);

	
	
	
	m_clrBMBg      = m_clrNavViewBg;
	m_clrBMItemHov = MixColor(m_clrNavViewBg, accent, 0.18f);

	m_clrNavAnnotItemBg        = mix(240, 240, 240, 0.06f);
	
	
	m_clrNavAnnotItemBgHov     = MixColor(Gdiplus::Color(255, 240, 240, 240), accent, 0.16f);
	m_clrNavAnnotItemBgSelected = MixColor(Gdiplus::Color(255, 240, 240, 240), accent, 0.26f);
	m_clrNavAnnotItemBtnBg     = m_clrNavAnnotItemBg;
	m_clrNavAnnotItemBtnHov    = mix(198, 200, 249, 0.30f);
	m_clrNavAnnotItemBtnPressed = m_clrNavAnnotItemBtnHov;

	m_clrNavAttachItemBg            = mix(240, 240, 240, 0.06f);
	m_clrNavAttachItemBgHovering    = mix(240, 240, 240, 0.14f);
	m_clrNavAttachItemBgSelected    = m_clrNavAttachItemBgHovering;
	m_clrNavAttachItemBorderNormal  = mix(251, 251, 251, 0.04f);
	m_clrNavAttachItemBorderHovering = mix(238, 238, 238, 0.14f);
	m_clrNavAttachItemBorderSelected = m_clrNavAttachItemBorderHovering;

	
	m_clrNavThumbPageBorderNormal  = mix(178, 178, 204, 0.10f);
	m_clrNavThumbPageBorderHilight = mix(208, 211, 238, 0.28f);
	m_clrNavThumbPageBorderSelected = m_clrNavThumbPageBorderHilight;
	m_clrNavThumbPageHoverBorder   = m_clrNavThumbPageBorderHilight;
	m_clrNavThumbPageHoverFill     = mix(208, 210, 238, 0.30f);

	
	m_clrNavSearchEditBorderHovering   = accent;
	m_clrNavSearchResultTextHilight    = accent;
	m_clrNavSearchResultItemBorderHovering = accent;

	
	m_clrMainToolBarBg = mix(238, 238, 238, 0.08f);
	m_clrMainToolBarBorder = mix(214, 214, 219, 0.10f);
	m_clrMainToolbarBtnHovering = mix(233, 233, 233, 0.18f);
	m_clrMainToolbarBtnChecked  = accent;
	m_clrMainToolbarBtnText        = Gdiplus::Color(255, 91, 91, 91);
	m_clrMainToolbarBtnTextHovering = Gdiplus::Color(255, 61, 61, 61);
	m_clrMainToolbarBtnTextChecked  = Gdiplus::Color(255, 255, 255, 255);
	m_clrMainToolbarBtnTextCold     = Gdiplus::Color(255, 155, 155, 155);

	
	
	m_clrBottomViewBarBg = mix(255, 255, 255, 0.12f);
	m_clrBottomViewBarBorder = mix(214, 214, 219, 0.16f);
	m_clrBottomViewBarBtnNormal = m_clrBottomViewBarBg;
	m_clrBottomViewBarBtnHovering = mix(239, 239, 239, 0.22f);
	m_clrBottomViewBarExpandBtnNormal = mix(245, 245, 245, 0.12f);
	m_clrBottomViewBarExpandBtnHovering = m_clrBottomViewBarBtnHovering;
	m_clrBottomViewBarEditBorderNormal = mix(240, 240, 240, 0.14f);
	m_clrBottomViewBarEditBorderHov = m_clrBottomViewBarEditBorderNormal;
	m_clrBottomViewBarEditBg = mix(249, 249, 249, 0.08f);
	m_clrBottomViewBarEditText = Gdiplus::Color(255, 91, 91, 91);
	m_clrBottomViewBarEditSelTextBg = accent;

	
	m_clrScrollBarThumb      = mix(207, 207, 207, 0.18f);
	m_clrScrollBarThumbHover = mix(167, 167, 167, 0.20f);

	
	
	
	
	m_clrDlgBg          = mix(235, 235, 235, 0.07f);
	m_clrDlgTitleBarBg  = m_clrDlgBg;
	m_clrDlgBlockBg     = m_clrDlgBg;
	m_clrDlgPageDesignContentBlock = m_clrDlgBg;
	m_clrSecDlgNoteBg   = m_clrDlgBg;
	m_clrAiAgentDlgBg   = m_clrDlgBg;
	m_clrDlgBlockBorder = mix(215, 215, 215, 0.12f);
	m_clrDlgTitleSep    = mix(228, 228, 228, 0.10f);
	m_clrDlgSep         = mix(244, 244, 244, 0.08f);

	m_clrDlgBtnN        = mix(235, 235, 235, 0.07f);
	m_clrDlgBtnHov      = mix(245, 245, 245, 0.10f);
	m_clrDlgBtnCold     = mix(251, 251, 251, 0.05f);
	m_clrDlgBtnCancel   = mix(242, 242, 242, 0.06f);
	m_clrDlgBtnCancelHov = mix(227, 227, 227, 0.10f);
	m_clrCheckBtnBg     = m_clrDlgBg;      

	
	
	
	
	m_clrDlgEditBg          = mix(255, 255, 255, 0.06f);
	m_clrDlgEditBgCold      = mix(233, 234, 239, 0.03f);
	m_clrDlgEditBgReadonly  = mix(240, 241, 245, 0.04f);
	
	
	m_clrDlgEditBgSelection = MixColor(m_clrDlgEditBg, accent, 0.30f);
	m_clrDlgEditBorderN     = mix(201, 203, 211, 0.20f);
	m_clrDlgEditBorderHov   = mix(201, 203, 211, 0.45f);
	m_clrDlgEditBorderSel   = accent;
	m_clrDlgEditBorderCold  = mix(214, 216, 222, 0.08f);
	m_clrDlgEditText        = Gdiplus::Color(255, 61, 61, 64);      
	m_clrDlgEditTextCold    = Gdiplus::Color(255, 167, 170, 178);   
	m_clrDlgEditTextMuted   = Gdiplus::Color(255, 138, 141, 150);   

	m_clrDlgCmbBg            = m_clrDlgEditBg;
	m_clrDlgCmbBgCold        = m_clrDlgEditBgCold;
	m_clrDlgCmbBorder        = m_clrDlgEditBorderN;
	m_clrDlgCmbBorderHov     = m_clrDlgEditBorderHov;
	m_clrDlgCmbText          = m_clrDlgEditText;
	m_clrDlgCmbDropWndBg     = m_clrDlgEditBg;
	m_clrDlgCmbDropWndBorder = m_clrDlgEditBorderN;
	m_clrDlgCmbItemN         = m_clrDlgEditBg;
	m_clrDlgCmbItemHov       = MixColor(m_clrDlgEditBg, accent, 0.12f);
	m_clrDlgCmbItemSel       = accent;
	m_clrDlgCmbItemTextN     = m_clrDlgEditText;
	m_clrDlgCmbItemTextHov   = m_clrDlgEditText;
	m_clrDlgCmbItemTextSel   = Gdiplus::Color(255, 255, 255, 255);
	m_clrDlgCmbItemTextCold  = m_clrDlgEditTextCold;

	m_clrCheckBtnNormal         = m_clrDlgEditBg;   
	m_clrCheckBtnHovering       = m_clrDlgEditBg;
	m_clrCheckBtnSelected       = accent;
	m_clrCheckBtnBorderNormal   = mix(191, 194, 204, 0.30f);
	m_clrCheckBtnBorderHovering = mix(191, 194, 204, 0.60f);
	m_clrCheckBtnBorderSelected = accent;
	m_clrDlgCheckBgCold         = m_clrDlgEditBgCold;
	m_clrDlgCheckBorderCold     = mix(207, 210, 217, 0.08f);
	m_clrDlgCheckFillCold       = mix(169, 172, 179, 0.35f);
	m_clrRadioBtnBg             = m_clrDlgEditBg;   
	m_clrRadioNormal            = m_clrCheckBtnBorderNormal;
	m_clrRadioBtnHovering       = m_clrCheckBtnBorderHovering;
	m_clrRadioBtnSelected       = accent;

	m_clrDlgTabBtnBgN        = MixColor(m_clrDlgBg, accent, 0.08f);
	m_clrDlgTabBtnBgHov      = MixColor(m_clrDlgBg, accent, 0.12f);
	m_clrDlgTabBtnBgSel      = m_clrDlgBg;
	m_clrDlgTabBtnBorderN    = mix(213, 215, 222, 0.16f);
	m_clrDlgTabBtnBorderHov  = m_clrDlgTabBtnBorderN;
	m_clrDlgTabBtnBorderSel  = mix(201, 203, 211, 0.45f);
	m_clrDlgTabBtnTextN      = Gdiplus::Color(255, 107, 110, 119);  
	m_clrDlgTabBtnTextHov    = Gdiplus::Color(255, 61, 61, 64);     
	m_clrDlgTabBtnTextSel    = accent;
	m_clrDlgTabIndicator     = accent;

	m_clrAiAgentDlgCmdTextBg = mix(224, 224, 224, 0.08f);
	m_clrAiAgentDlgParsedCmdTextBg = mix(245, 245, 245, 0.08f);
	m_clrAiAgentDlgInputAreaBg = m_clrDlgEditBg;
	m_clrDlgHF_ContentBlockBg = mix(251, 251, 251, 0.05f);
	m_clrDlgHF_ContentBlockTitle = mix(243, 243, 243, 0.06f);
	m_clrDlgPDPreViewBtnBg = mix(245, 245, 245, 0.06f);

	
	
	
	m_clrMultiDlgBlockBg = mix(246, 246, 246, 0.07f);
	m_clrMultiDlgListBg  = mix(255, 255, 255, 0.03f);
	m_clrMultiDlgItemBg  = m_clrMultiDlgListBg;
	m_clrMultiDlgAddBtnBg = m_clrMultiDlgListBg;
	m_clrMultiDlgAddBtnBgHov  = mix(255, 255, 255, 0.08f);
	m_clrMultiDlgAddBtnBorder = mix(223, 223, 223, 0.14f);
	m_clrMultiDlgItemBgHov    = mix(249, 250, 255, 0.08f);
	m_clrMultiDlgItemBorder   = m_clrMultiDlgItemBg;
	m_clrMultiDlgItemBorderHov = mix(235, 235, 235, 0.16f);
	m_clrMultiDlgItemBtnBg    = mix(249, 250, 255, 0.06f);
	m_clrMultiDlgItemBtnBgHov = mix(223, 227, 252, 0.18f);
	m_clrMultiDlgItemBtnBorder = m_clrMultiDlgItemBtnBg;
	m_clrMultiDlgItemBtnBorderHov = m_clrMultiDlgItemBtnBgHov;
	m_clrMultiDlgItemIconBg   = Gdiplus::Color(76, 223, 227, 252);
	m_clrCrossReadingDlgPageViewBg = mix(237, 237, 237, 0.07f);
	m_clrCrossReadingDlgPageViewBgHov = mix(227, 227, 227, 0.10f);

	m_clrTransPaneSrcAreaBg = mix(255, 255, 255, 0.03f);
	m_clrTransPaneResultAreaBg = mix(250, 250, 250, 0.04f);
	m_clrTransDocDlg_FileItemBg = mix(248, 248, 248, 0.06f);

	
	m_clrMenuBgNormal   = mix(235, 235, 235, 0.07f);
	m_clrMenuBgDisabled = mix(249, 249, 249, 0.05f);
	m_clrMenuBgHov      = mix(209, 209, 209, 0.12f);
	m_clrMenuBgSelected = mix(219, 219, 219, 0.12f);

	
	m_clrMainBlue        = accent;
	m_clrTextMainHilight = accent;
	m_clrTextMainHilight2 = Gdiplus::Color(56, accent.GetR(), accent.GetG(), accent.GetB());
	m_clrBorder116       = accent;
	m_clrBorder133       = Gdiplus::Color(128, accent.GetR(), accent.GetG(), accent.GetB());
	m_clrFill133         = Gdiplus::Color(51, accent.GetR(), accent.GetG(), accent.GetB());
	m_clrFill181         = Gdiplus::Color(38, accent.GetR(), accent.GetG(), accent.GetB());
	m_clrFill167         = Gdiplus::Color(153, accent.GetR(), accent.GetG(), accent.GetB());

	
	
	m_clrEditBorderHovering = m_clrDlgEditBorderHov;
	m_clrDlgBtnOk           = accent;
	m_clrDlgBtnOkHov        = m_clrAccentHover;
	m_clrDlgBtnSel          = accent;
	m_clrProtectDlgBtnSel   = accent;
	m_clrMultiDlgAddBtnBorderHov = accent;
	m_clrMultiDlgAddBtnBorderSel = accent;
	m_clrMultiDlgItemProgLine = accent;
	m_clrMultiDlgItemProgText = accent;
	m_clrMultiDlgItemMovingBg = accent;
	m_clrMainToolbarBtnChecked = accent;
	m_clrShowModeMenuCheck  = accent;
	m_clrShowModeMenuTextSel = accent;
	m_clrTextBookmarkSel    = accent;
	m_clrBMInsertLine       = accent;
	m_clrProgPaneProg       = accent;
	m_clrTransPaneFlag      = accent;
	m_clrTransPaneToolBtnN  = accent;
	m_clrTransPaneToolBtnHov = m_clrAccentHover;
	m_clrTransDocDlg_ModeBorderSel = accent;
	m_clrPopupSaveBtnBg     = accent;
	m_clrPopupSaveBtnBgHov  = m_clrAccentHover;
	m_clrPopupSaveBtnBorder = accent;
	m_clrPopupSaveBtnBorderHov = m_clrAccentHover;
	m_clrMultiDlgItemProgLine = accent;
	m_clrPhotoViewBtnCreateBg = accent;
	m_clrPhotoViewBtnCreateBgHov = m_clrAccentHover;
	m_clrPhotoViewBtnCreateBorder = accent;
	m_clrPhotoViewBtnCreateBorderHov = accent;
	m_clrPhotoViewBtnAddMoreBorder = accent;
	m_clrPhotoViewBtnAddMoreBorderHov = accent;
	m_clrPhotoViewBtnAddMoreText = accent;
	m_clrPhotoViewBtnAddMoreBgHov = accent;
	m_clrPhotoPreViewThumbPageBorderHov = accent;
	m_clrPhotoPreViewThumbPageBorderSel = accent;
	m_clrPhotoLayoutModeBorderHov = accent;

	
	m_clrPhotoViewBg = mix(255, 255, 255, 0.02f);
	m_clrPhotoLayoutModeBg = mix(255, 255, 255, 0.02f);
	m_clrPhotoLayoutModeBorder = mix(228, 228, 228, 0.10f);
	m_clrPhotoLayoutModeSquareBorder = mix(135, 135, 135, 0.20f);
	m_clrPhotoLayoutModeBorderBg = mix(245, 246, 247, 0.03f);
	m_clrPhotoPreViewBg = mix(249, 250, 252, 0.02f);
	m_clrPhotoPreViewBorder = mix(229, 230, 234, 0.08f);
	m_clrPhotoPreViewThumbPageBorder = mix(215, 215, 215, 0.10f);
	m_clrPhotoPreViewThumbPageBg = mix(255, 255, 255, 0.02f);
	m_clrPhotoPreViewThumbPageBgHov = MixColor(m_clrPhotoPreViewThumbPageBg, accent, 0.10f);
	m_clrPhotoViewBtnAddMoreBg = mix(255, 255, 255, 0.02f);
	m_clrPhotoViewDescText = Gdiplus::Color((BYTE)(255 * 0.8f), 61, 61, 61);
	m_clrPhotoViewThumPageIndex = Gdiplus::Color((BYTE)(255 * 0.6f), 0, 0, 0);

	
	m_clrDlgEditBorder = m_clrDlgEditBorderN;
	m_clrDlgCloseBtn = Gdiplus::Color(255, 129, 129, 129);
	m_clrDlgCloseBtnHov = Gdiplus::Color(255, 61, 61, 61);
	m_clrDlgBtnCancelText = m_clrDlgEditText;
	m_clrDlgBtnCancelTextHov = m_clrDlgEditText;
	m_clrDlgBtnCancelTextDisable = m_clrDlgEditTextCold;
	m_clrDlgBtnOkText = Gdiplus::Color(255, 249, 249, 249);
	m_clrDlgBtnOkTextHov = m_clrDlgBtnOkText;
	m_clrDlgBtnOkTextDisable = m_clrDlgBtnOkText;

	m_clrProtectPaneBg = mix(249, 249, 249, 0.03f);
	m_clrProtectPaneBorder = mix(185, 185, 188, 0.10f);
	m_clrProtectPaneSep = mix(242, 242, 242, 0.06f);
	m_clrProtectPaneTitleText = m_clrText61;
	m_clrProtectPaneBtnBgNormal = m_clrProtectPaneBg;
	m_clrProtectPaneBtnBgHov = mix(223, 223, 223, 0.10f);
	m_clrProtectPaneBtnBorderNormal = m_clrProtectPaneBg;
	m_clrProtectPaneBtnTitleText = m_clrText91;
	m_clrProtectPaneBtnDescText = m_clrText91;
	m_clrProtectDlgBtnHov = m_clrDlgBtnHov;
	m_clrProtectDlgBtnBorderNormal = m_clrDlgEditBorderN;

	m_clrFloatPaneBg = mix(248, 248, 248, 0.03f);
	m_clrFloatPaneBorder = mix(212, 212, 212, 0.12f);
	m_clrEditPaneBtnBg = m_clrFloatPaneBg;
	m_clrEditPaneBtnBgHov = mix(239, 239, 239, 0.14f);
	m_clrEditPaneBtnBgChecked = accent;
	
	m_clrEditPaneBtnBorder = m_clrEditPaneBtnBg;
	m_clrEditPaneBtnBorderHov = m_clrEditPaneBtnBgHov;
	m_clrEditPaneBtnBorderChecked = accent;
	m_clrEditPaneCmbBg = m_clrFloatPaneBg;
	m_clrEditPaneCmbBgHov = mix(202, 202, 202, 0.16f);
	m_clrEditPaneCmbBorder = mix(212, 212, 212, 0.20f);
	m_clrEditPaneCmbBorderHov = mix(182, 182, 182, 0.30f);
	m_clrEditingBound = Gdiplus::Color(204, accent.GetR(), accent.GetG(), accent.GetB());
	m_clrEditObjBound = mix(208, 208, 208, 0.12f);
	m_clrAnnotContextPaneBg = m_clrFloatPaneBg;

	m_clrPopupTipBg = Gdiplus::Color(255, 61, 61, 61);
	m_clrPopupTipText = Gdiplus::Color(255, 232, 232, 232);
	m_clrPopupEditBg = m_clrDlgEditBg;

	m_clrNavSearchEditBorderNormal = m_clrDlgEditBorderN;
	m_clrNavSearchResultItemBg = m_clrNavViewBg;
	m_clrNavSearchResultItemBorderNormal = m_clrNavBarBorder;
	m_clrNavSearchResultItemBorderHovering = accent;
	m_clrNavSearchReplaceBtnBgNormal = m_clrNavViewBg;
	m_clrNavSearchReplaceBtnBgHovering = m_clrNavBarBtnHovering;
	m_clrNavSearchReplaceBtnBgDisable = m_clrNavViewBg;
	m_clrNavSearchReplaceBtnBorderNormal = m_clrNavBarBorder;
	m_clrNavSearchReplaceBtnBorderHovering = accent;
	m_clrNavSearchReplaceBtnBorderDisable = m_clrNavBarBorder;
	m_clrNavSearchReplaceBtnTextNormal = m_clrText61;
	m_clrNavSearchReplaceBtnTextHovering = accent;
	m_clrNavSearchReplaceBtnTextDisable = m_clrText129;

	m_clrTransPaneAreaBorder = mix(242, 242, 242, 0.08f);
	m_clrTransPaneBtnBg = mix(243, 243, 243, 0.06f);
	m_clrTransPaneBtnBgHov = mix(237, 237, 237, 0.10f);
	m_clrTransPaneCmbEngineBg = mix(250, 250, 250, 0.03f);
	m_clrTransPaneCmbEngineBgHov = mix(237, 237, 237, 0.10f);
	m_clrTransPaneCmbEngineBorder = mix(212, 212, 212, 0.12f);
	m_clrTransPaneCmbEngineBorderHov = accent;
	m_clrTransPaneEditText = m_clrText61;
	m_clrTransPaneTitleBar = m_clrDlgTitleBarBg;
	m_clrTransDocDlg_EditBgCold = m_clrDlgEditBgCold;
	m_clrTransDocDlg_FileItemBorder = mix(242, 242, 242, 0.08f);
	m_clrTransDocDlg_FileItemMoreBg_Hov = mix(237, 237, 237, 0.10f);
	m_clrTransDocDlg_ModeBorder = m_clrDlgEditBorderN;
	m_clrTransDocDlg_ModeBorderSel = accent;
	m_clrTransDocDlg_ModeInnerBg = m_clrDlgEditBg;
	m_clrTransDocDlg_ModeInnerBgSel = MixColor(m_clrDlgEditBg, accent, 0.18f);
	m_clrTransDocDlg_ModeInnerBorder = m_clrDlgEditBorderN;
	m_clrTransDocDlg_ModeInnerBorderSel = accent;
	m_clrTransDocDlg_SessionTip_Upgrade = accent;

	m_clrProgPaneBg = mix(251, 251, 251, 0.03f);
	m_clrProgPaneProgBg = mix(246, 246, 246, 0.03f);
	m_clrAiUploadDlgProgBg = m_clrProgPaneProgBg;
	m_clrAiUploadDlgProgHilight = accent;
	m_clrMultiDlgListBorder = mix(223, 223, 223, 0.10f);
	m_clrMultiDlgNoFileTipText = m_clrText129;

	m_clrTitleBarSep = Gdiplus::Color(51, 145, 145, 162);
	m_clrBorder239 = mix(239, 239, 239, 0.06f);
	m_clrTextBookmark = m_clrText61;

	m_clrPhotoViewBtnCreateText = Gdiplus::Color(255, 255, 255, 255);
	m_clrPhotoViewBtnCreateTextHov = Gdiplus::Color(255, 255, 255, 255);
	m_clrPhotoViewBtnAddMoreText = accent;
	m_clrPhotoViewBtnAddMoreTextHov = Gdiplus::Color(255, 255, 255, 255);

	m_clrFapiaoMenuBg = m_clrMenuBgNormal;
	m_clrFapiaoMenuBorder = mix(235, 235, 238, 0.08f);
	m_clrFapiaoMenuItemN = m_clrMenuBgNormal;
	m_clrFapiaoMenuItemHov = m_clrMenuBgHov;
	m_clrFapiaoMenuItemSel = m_clrMenuBgSelected;
	m_clrFapiaoMenuItemTextN = m_clrText61;
	m_clrFapiaoMenuItemTextSel = accent;
	m_clrFapiaoMenuItemTextCold = m_clrText129;
	m_clrListModeBorderHover = m_clrBorder133;
	m_clrListModeFillHover   = m_clrFill133;
	m_clrListModeTextHover   = Gdiplus::Color(255, 36, 36, 36);
	m_clrListBtnFillHovering = m_clrFill133;
	m_clrListBtnFillSel      = m_clrFill133;
	m_clrListThumbBorderHover = m_clrBorder133;
	m_clrListThumbFillHover   = m_clrFill133;

	
	
	
	m_clrHomeBg               = mix(235, 235, 235, 0.04f);
	m_clrHomeBlockBg          = mix(225, 225, 225, 0.07f);
	m_clrQuickBtnFillNormal   = mix(234, 234, 234, 0.03f);
	m_clrQuickBtnBorderNormal = mix(230, 230, 230, 0.10f);
	m_clrQuickBtnFillHov      = mix(255, 255, 255, 0.05f);
	m_clrQuickBtnBorderHov    = mix(255, 255, 255, 0.08f);
	m_clrHomgFileListBg       = mix(245, 245, 245, 0.02f);
	m_clrListModeBorderNormal = mix(208, 208, 208, 0.08f);
	m_clrListModeFillNormal   = mix(221, 221, 221, 0.03f);
	m_clrListIconHover        = Gdiplus::Color(38, accent.GetR(), accent.GetG(), accent.GetB());
	m_clrItemBorderNormal     = m_clrHomgFileListBg;
	m_clrItemFillNormal       = m_clrHomgFileListBg;
	m_clrItemBorderHover      = MixColor(m_clrHomgFileListBg, accent, 0.08f);
	m_clrItemFillHover        = m_clrItemBorderHover;
	m_clrListThumbBorderNormal = mix(228, 228, 228, 0.06f);
	m_clrListThumbFillNormal   = mix(251, 251, 251, 0.02f);

	m_clrDlgPDPreViewBtnBorderSel = m_clrBorder133;
	m_clrCropBoxBorder       = accent;
	m_clrCropBoxDragBtnBorder = accent;
	m_clrCropPageBorder      = accent;

	
	
	
	
	if (bDark) {
		const Gdiplus::Color bgBase(255, 32, 33, 36);      
		const Gdiplus::Color surfBase(255, 41, 42, 45);    
		const Gdiplus::Color bordBase(255, 60, 64, 67);    
		auto mixD = [&](Gdiplus::Color base, float t) {
			return MixColor(base, accent, t);
		};

		
		m_clrText36     = Gdiplus::Color(255, 232, 234, 237);
		m_clrText61     = Gdiplus::Color(255, 232, 234, 237);
		m_clrText61_2   = Gdiplus::Color((BYTE)(255 * 0.7f), 232, 234, 237);
		m_clrText61_3   = Gdiplus::Color((BYTE)(255 * 0.6f), 232, 234, 237);
		m_clrText61_4   = Gdiplus::Color((BYTE)(255 * 0.5f), 232, 234, 237);
		m_clrText77     = Gdiplus::Color(255, 232, 234, 237);
		m_clrText77_06  = Gdiplus::Color((BYTE)(255 * 0.6f), 232, 234, 237);
		m_clrText89     = Gdiplus::Color(255, 154, 160, 166);
		m_clrText91     = Gdiplus::Color(255, 154, 160, 166);
		m_clrText129    = Gdiplus::Color(255, 154, 160, 166);

		
		m_clrTitleBarBg          = mixD(bgBase, 0.16f);
		m_clrToolPaneBg          = mixD(bgBase, 0.18f);
		m_clrMainFrmBorder       = m_clrToolPaneBg;
		m_clrViewBg              = mixD(bgBase, 0.08f);
		m_clrTitleBarBorder      = mixD(bordBase, 0.25f);
		m_clrTitleBarBtnHovering = mixD(bordBase, 0.16f);
		m_clrTabNormal           = MixColor(m_clrTitleBarBg, accent, 0.04f);
		m_clrTabHov              = MixColor(m_clrTitleBarBg, accent, 0.14f);
		m_clrTabSel              = MixColor(m_clrTitleBarBg, accent, 0.22f);
		m_clrTabTextNormal       = Gdiplus::Color(255, 232, 234, 237);
		m_clrTabTextSel          = Gdiplus::Color(255, 232, 234, 237);
		m_clrTabCloseBtn         = Gdiplus::Color(255, 154, 160, 166);
		m_clrMainBarBtnHovering  = Gdiplus::Color(48, accent.GetR(), accent.GetG(), accent.GetB());
		m_clrMainBarBtnSelected  = m_clrMainBarBtnHovering;

		
		m_clrNavBarBg              = mixD(surfBase, 0.20f);
		m_clrNavBarBorder          = mixD(bordBase, 0.22f);
		m_clrNavViewBg             = mixD(bgBase, 0.10f);
		m_clrNavViewTitleWndBg     = m_clrNavViewBg;
		m_clrNavBarBtnHovering     = mixD(bordBase, 0.18f);
		m_clrNavViewTitleBtnHovering = mixD(bordBase, 0.16f);
		m_clrNavViewTitleBtnSelected = mixD(bordBase, 0.16f);
		m_clrBMBg                  = m_clrNavViewBg;
		m_clrBMItemHov             = MixColor(m_clrNavViewBg, accent, 0.18f);
		m_clrNavAnnotItemBg        = mixD(surfBase, 0.06f);
		m_clrNavAnnotItemBgHov     = mixD(bordBase, 0.14f);
		m_clrNavAnnotItemBgSelected = m_clrNavAnnotItemBgHov;
		m_clrNavAnnotItemBtnBg     = m_clrNavAnnotItemBg;
		
		
		m_clrNavAnnotItemSep       = Gdiplus::Color(205, 48, 51, 55);
		m_clrNavAnnotItemTitle     = Gdiplus::Color(255, 154, 160, 166);
		m_clrNavAnnotItemContent   = Gdiplus::Color(255, 198, 202, 208);
		m_clrNavAttachItemBg       = mixD(surfBase, 0.06f);
		m_clrNavAttachItemBgHovering = mixD(bordBase, 0.14f);
		m_clrNavAttachItemBgSelected = m_clrNavAttachItemBgHovering;
		m_clrNavAttachItemBorderNormal = mixD(bordBase, 0.10f);
		m_clrNavAttachItemBorderHovering = mixD(bordBase, 0.20f);
		m_clrNavAttachItemBorderSelected = m_clrNavAttachItemBorderHovering;
		m_clrNavThumbPageBorderNormal = mixD(bordBase, 0.20f);
		m_clrNavThumbPageBorderHilight = mixD(bordBase, 0.30f);
		m_clrNavThumbPageBorderSelected = m_clrNavThumbPageBorderHilight;
		m_clrNavThumbPageHoverBorder = m_clrNavThumbPageBorderHilight;
		m_clrNavThumbPageHoverFill = MixColor(m_clrNavViewBg, accent, 0.26f);

		
		m_clrMainToolBarBg            = mixD(surfBase, 0.18f);
		m_clrMainToolBarBorder        = mixD(bordBase, 0.30f);
		m_clrMainToolbarBtnHovering   = mixD(bordBase, 0.18f);
		m_clrMainToolbarBtnText       = Gdiplus::Color(255, 232, 234, 237);
		m_clrMainToolbarBtnTextHovering = Gdiplus::Color(255, 241, 243, 244);
		m_clrMainToolbarBtnTextCold   = Gdiplus::Color(255, 122, 126, 133);
		m_clrBottomViewBarBg          = mixD(surfBase, 0.14f);
		m_clrBottomViewBarBorder      = mixD(bordBase, 0.24f);
		m_clrBottomViewBarBtnNormal   = m_clrBottomViewBarBg;
		m_clrBottomViewBarBtnHovering = mixD(bordBase, 0.22f);
		m_clrBottomViewBarExpandBtnNormal = mixD(surfBase, 0.12f);
		m_clrBottomViewBarExpandBtnHovering = m_clrBottomViewBarBtnHovering;
		m_clrBottomViewBarEditBorderNormal = mixD(bordBase, 0.16f);
		m_clrBottomViewBarEditBorderHov = m_clrBottomViewBarEditBorderNormal;
		m_clrBottomViewBarEditBg      = mixD(surfBase, 0.08f);
		m_clrBottomViewBarEditText    = Gdiplus::Color(255, 232, 234, 237);
		m_clrScrollBarThumb           = mixD(Gdiplus::Color(255, 95, 99, 104), 0.35f);
		m_clrScrollBarThumbHover      = mixD(Gdiplus::Color(255, 128, 134, 139), 0.40f);

		
		m_clrDlgBg                = mixD(surfBase, 0.14f);
		m_clrDlgTitleBarBg        = m_clrDlgBg;
		m_clrDlgBlockBg           = m_clrDlgBg;
		m_clrDlgPageDesignContentBlock = m_clrDlgBg;
		m_clrSecDlgNoteBg         = m_clrDlgBg;
		m_clrAiAgentDlgBg         = m_clrDlgBg;
		m_clrDlgBlockBorder       = mixD(bordBase, 0.30f);
		m_clrDlgHF_ContentBlockBg     = mixD(surfBase, 0.06f);
		m_clrDlgHF_ContentBlockTitle  = mixD(surfBase, 0.10f);
		m_clrDlgHF_ContentBlockBorder = m_clrDlgBlockBorder;
		m_clrDlgTitleSep          = mixD(bordBase, 0.24f);
		m_clrDlgSep               = mixD(bordBase, 0.18f);
		m_clrDlgBtnN              = mixD(surfBase, 0.12f);
		m_clrDlgBtnHov            = mixD(bordBase, 0.20f);
		m_clrDlgBtnCold           = mixD(surfBase, 0.06f);
		m_clrDlgBtnCancel         = mixD(surfBase, 0.10f);
		m_clrDlgBtnCancelHov      = mixD(bordBase, 0.18f);
		m_clrCheckBtnBg           = m_clrDlgBg;

		
		m_clrDlgEditBg          = MixColor(Gdiplus::Color(255, 61, 63, 72), accent, 0.07f);
		m_clrDlgEditBgCold      = MixColor(Gdiplus::Color(255, 46, 48, 55), accent, 0.04f);
		m_clrDlgEditBgReadonly  = MixColor(Gdiplus::Color(255, 52, 54, 61), accent, 0.05f);
		m_clrDlgEditBgSelection = MixColor(m_clrDlgEditBg, accent, 0.30f);
		m_clrDlgEditBorderN     = MixColor(Gdiplus::Color(255, 79, 82, 91), accent, 0.26f);
		m_clrDlgEditBorderHov   = MixColor(Gdiplus::Color(255, 79, 82, 91), accent, 0.52f);
		m_clrDlgEditBorderSel   = accent;
		m_clrDlgEditBorderCold  = MixColor(Gdiplus::Color(255, 65, 68, 76), accent, 0.10f);
		m_clrDlgEditText        = Gdiplus::Color(255, 232, 234, 237);
		m_clrDlgEditTextCold    = Gdiplus::Color(255, 122, 126, 133);
		m_clrDlgEditTextMuted   = Gdiplus::Color(255, 154, 160, 166);
		m_clrDlgCmbBg           = m_clrDlgEditBg;
		m_clrDlgCmbBgCold       = m_clrDlgEditBgCold;
		m_clrDlgCmbBorder       = m_clrDlgEditBorderN;
		m_clrDlgCmbBorderHov    = m_clrDlgEditBorderHov;
		m_clrDlgCmbText         = m_clrDlgEditText;
		m_clrDlgCmbDropWndBg    = m_clrDlgEditBg;
		m_clrDlgCmbDropWndBorder = m_clrDlgEditBorderN;
		m_clrDlgCmbItemN        = m_clrDlgEditBg;
		m_clrDlgCmbItemHov      = MixColor(m_clrDlgEditBg, accent, 0.16f);
		m_clrDlgCmbItemSel      = accent;
		m_clrDlgCmbItemTextN    = m_clrDlgEditText;
		m_clrDlgCmbItemTextHov  = m_clrDlgEditText;
		m_clrDlgCmbItemTextSel  = Gdiplus::Color(255, 255, 255, 255);
		m_clrDlgCmbItemTextCold = m_clrDlgEditTextCold;

		
		
		
		m_clrAiAgentDlgBorder        = m_clrDlgBlockBorder;
		m_clrAiAgentDlgCmdTextBg     = m_clrDlgBtnN;
		m_clrAiAgentDlgParsedCmdTextBg = m_clrDlgBtnCold;
		m_clrAiAgentDlgInputAreaBg   = m_clrDlgEditBg;
		m_clrAiAgentDlgInputAreaBorder = m_clrDlgEditBorderN;
		m_clrAiAgentDlgInputAreaBorderHov = accent;
		m_clrAiAgentDlgWelTip        = m_clrText129;

		m_clrCheckBtnNormal     = m_clrDlgEditBg;
		m_clrCheckBtnHovering   = m_clrDlgEditBg;
		m_clrCheckBtnSelected   = accent;
		m_clrCheckBtnBorderNormal   = MixColor(Gdiplus::Color(255, 106, 110, 120), accent, 0.30f);
		m_clrCheckBtnBorderHovering = MixColor(Gdiplus::Color(255, 106, 110, 120), accent, 0.55f);
		m_clrCheckBtnBorderSelected = accent;
		m_clrDlgCheckBgCold         = m_clrDlgEditBgCold;
		m_clrDlgCheckBorderCold     = MixColor(Gdiplus::Color(255, 74, 77, 85), accent, 0.12f);
		m_clrDlgCheckFillCold       = MixColor(Gdiplus::Color(255, 106, 110, 120), accent, 0.30f);
		m_clrRadioBtnBg             = m_clrDlgEditBg;
		m_clrRadioNormal            = m_clrCheckBtnBorderNormal;
		m_clrRadioBtnHovering       = m_clrCheckBtnBorderHovering;
		m_clrRadioBtnSelected       = accent;
		m_clrDlgTabBtnBgN       = MixColor(m_clrDlgBg, accent, 0.12f);
		m_clrDlgTabBtnBgHov     = MixColor(m_clrDlgBg, accent, 0.16f);
		m_clrDlgTabBtnBgSel     = m_clrDlgBg;
		m_clrDlgTabBtnBorderN   = MixColor(bordBase, accent, 0.22f);
		m_clrDlgTabBtnBorderHov = m_clrDlgTabBtnBorderN;
		m_clrDlgTabBtnBorderSel = MixColor(Gdiplus::Color(255, 95, 99, 104), accent, 0.45f);
		m_clrDlgTabBtnTextN     = Gdiplus::Color(255, 182, 186, 194);
		m_clrDlgTabBtnTextHov   = Gdiplus::Color(255, 232, 234, 237);
		m_clrDlgTabBtnTextSel   = MixColor(Gdiplus::Color(255, 255, 255, 255), accent, 0.70f);
		m_clrDlgTabIndicator    = MixColor(Gdiplus::Color(255, 255, 255, 255), accent, 0.80f);

		
		m_clrMenuBgNormal   = mixD(surfBase, 0.14f);
		m_clrMenuBgDisabled = mixD(surfBase, 0.06f);
		m_clrMenuBgHov      = mixD(bordBase, 0.22f);
		m_clrMenuBgSelected = mixD(bordBase, 0.22f);
		m_clrHomeBg         = mixD(bgBase, 0.08f);
		m_clrHomeBlockBg    = mixD(surfBase, 0.14f);
		m_clrQuickBtnFillNormal   = MixColor(Gdiplus::Color(255, 48, 50, 54), accent, 0.10f);
		m_clrQuickBtnBorderNormal = mixD(bordBase, 0.18f);
		m_clrQuickBtnFillHov      = MixColor(Gdiplus::Color(255, 48, 50, 54), accent, 0.16f);
		m_clrQuickBtnBorderHov    = m_clrQuickBtnBorderNormal;
		m_clrHomgFileListBg       = MixColor(Gdiplus::Color(255, 38, 39, 43), accent, 0.06f);
		m_clrListModeBorderNormal = mixD(bordBase, 0.22f);
		m_clrListModeFillNormal   = MixColor(Gdiplus::Color(255, 48, 50, 54), accent, 0.10f);
		m_clrListModeTextHover    = Gdiplus::Color(255, 232, 234, 237);
		m_clrItemBorderNormal     = m_clrHomgFileListBg;
		m_clrItemFillNormal       = m_clrHomgFileListBg;
		m_clrItemBorderHover      = MixColor(m_clrHomgFileListBg, accent, 0.14f);
		m_clrItemFillHover        = m_clrItemBorderHover;
		m_clrItemMoreNormal       = Gdiplus::Color(255, 154, 160, 166);
		m_clrListIconHover        = Gdiplus::Color(51, accent.GetR(), accent.GetG(), accent.GetB());
		m_clrListThumbBorderNormal = mixD(bordBase, 0.18f);
		m_clrListThumbFillNormal   = MixColor(Gdiplus::Color(255, 38, 39, 43), accent, 0.06f);

		
		m_clrPhotoViewBg = mixD(surfBase, 0.10f);
		m_clrPhotoLayoutModeBg = mixD(surfBase, 0.10f);
		m_clrPhotoLayoutModeBorder = mixD(bordBase, 0.22f);
		m_clrPhotoLayoutModeSquareBorder = mixD(bordBase, 0.40f);
		m_clrPhotoLayoutModeBorderBg = mixD(surfBase, 0.06f);
		m_clrPhotoPreViewBg = mixD(bgBase, 0.06f);
		m_clrPhotoPreViewBorder = mixD(bordBase, 0.20f);
		m_clrPhotoPreViewThumbPageBorder = mixD(bordBase, 0.30f);
		m_clrPhotoPreViewThumbPageBg = mixD(surfBase, 0.10f);
		m_clrPhotoPreViewThumbPageBgHov = MixColor(m_clrPhotoPreViewThumbPageBg, accent, 0.18f);
		m_clrPhotoViewBtnAddMoreBg = mixD(surfBase, 0.10f);
		m_clrPhotoViewDescText = Gdiplus::Color((BYTE)(255 * 0.8f), 232, 234, 237);
		m_clrPhotoViewThumPageIndex = Gdiplus::Color((BYTE)(255 * 0.6f), 232, 234, 237);

		
		m_clrDlgEditBorder = m_clrDlgEditBorderN;
		m_clrDlgCloseBtn = Gdiplus::Color(255, 154, 160, 166);
		m_clrDlgCloseBtnHov = Gdiplus::Color(255, 232, 234, 237);
		m_clrDlgBtnCancelText = m_clrDlgEditText;
		m_clrDlgBtnCancelTextHov = m_clrDlgEditText;
		m_clrDlgBtnCancelTextDisable = m_clrDlgEditTextCold;
		m_clrDlgBtnOkText = Gdiplus::Color(255, 255, 255, 255);
		m_clrDlgBtnOkTextHov = m_clrDlgBtnOkText;
		m_clrDlgBtnOkTextDisable = m_clrDlgBtnOkText;

		m_clrProtectPaneBg = mixD(surfBase, 0.10f);
		m_clrProtectPaneBorder = mixD(bordBase, 0.30f);
		m_clrProtectPaneSep = mixD(bordBase, 0.20f);
		m_clrProtectPaneTitleText = m_clrText61;
		m_clrProtectPaneBtnBgNormal = mixD(surfBase, 0.12f);
		m_clrProtectPaneBtnBgHov = mixD(bordBase, 0.20f);
		m_clrProtectPaneBtnBorderNormal = m_clrProtectPaneBtnBgNormal;
		m_clrProtectPaneBtnTitleText = m_clrText91;
		m_clrProtectPaneBtnDescText = m_clrText91;
		m_clrProtectDlgBtnHov = m_clrDlgBtnHov;
		m_clrProtectDlgBtnBorderNormal = m_clrDlgEditBorderN;

		m_clrFloatPaneBg = mixD(surfBase, 0.14f);
		m_clrFloatPaneBorder = mixD(bordBase, 0.24f);
		m_clrEditPaneBtnBg = mixD(surfBase, 0.12f);
		m_clrEditPaneBtnBgHov = mixD(bordBase, 0.18f);
		m_clrEditPaneBtnBgChecked = accent;
		
		m_clrEditPaneBtnBorder = m_clrEditPaneBtnBg;
		m_clrEditPaneBtnBorderHov = m_clrEditPaneBtnBgHov;
		m_clrEditPaneBtnBorderChecked = accent;
		m_clrEditPaneCmbBg = mixD(surfBase, 0.10f);
		m_clrEditPaneCmbBgHov = mixD(bordBase, 0.18f);
		m_clrEditPaneCmbBorder = mixD(bordBase, 0.24f);
		m_clrEditPaneCmbBorderHov = mixD(bordBase, 0.38f);
		m_clrEditingBound = Gdiplus::Color(204, accent.GetR(), accent.GetG(), accent.GetB());
		m_clrEditObjBound = mixD(bordBase, 0.40f);
		m_clrAnnotContextPaneBg = m_clrFloatPaneBg;

		m_clrPopupTipBg = Gdiplus::Color(255, 60, 64, 67);
		m_clrPopupTipText = Gdiplus::Color(255, 232, 234, 237);
		m_clrPopupEditBg = m_clrDlgEditBg;

		m_clrNavSearchEditBorderNormal = m_clrDlgEditBorderN;
		m_clrNavSearchResultItemBg = m_clrNavViewBg;
		m_clrNavSearchResultItemBorderNormal = m_clrNavBarBorder;
		m_clrNavSearchResultItemBorderHovering = accent;
		m_clrNavSearchReplaceBtnBgNormal = m_clrNavViewBg;
		m_clrNavSearchReplaceBtnBgHovering = m_clrNavBarBtnHovering;
		m_clrNavSearchReplaceBtnBgDisable = m_clrNavViewBg;
		m_clrNavSearchReplaceBtnBorderNormal = m_clrNavBarBorder;
		m_clrNavSearchReplaceBtnBorderHovering = accent;
		m_clrNavSearchReplaceBtnBorderDisable = m_clrNavBarBorder;
		m_clrNavSearchReplaceBtnTextNormal = m_clrText61;
		m_clrNavSearchReplaceBtnTextHovering = accent;
		m_clrNavSearchReplaceBtnTextDisable = m_clrText129;

		m_clrTransPaneAreaBorder = mixD(bordBase, 0.20f);
		m_clrTransPaneBtnBg = mixD(surfBase, 0.12f);
		m_clrTransPaneBtnBgHov = mixD(bordBase, 0.20f);
		m_clrTransPaneCmbEngineBg = mixD(surfBase, 0.10f);
		m_clrTransPaneCmbEngineBgHov = mixD(bordBase, 0.18f);
		m_clrTransPaneCmbEngineBorder = m_clrDlgEditBorderN;
		m_clrTransPaneCmbEngineBorderHov = accent;
		m_clrTransPaneEditText = m_clrDlgEditText;
		m_clrTransPaneTitleBar = m_clrDlgTitleBarBg;
		m_clrTransDocDlg_EditBgCold = m_clrDlgEditBgCold;
		m_clrTransDocDlg_FileItemBorder = mixD(bordBase, 0.20f);
		m_clrTransDocDlg_FileItemMoreBg_Hov = mixD(bordBase, 0.18f);
		m_clrTransDocDlg_ModeBorder = m_clrDlgEditBorderN;
		m_clrTransDocDlg_ModeBorderSel = accent;
		m_clrTransDocDlg_ModeInnerBg = m_clrDlgEditBg;
		m_clrTransDocDlg_ModeInnerBgSel = MixColor(m_clrDlgEditBg, accent, 0.18f);
		m_clrTransDocDlg_ModeInnerBorder = m_clrDlgEditBorderN;
		m_clrTransDocDlg_ModeInnerBorderSel = accent;
		m_clrTransDocDlg_SessionTip_Upgrade = accent;

		m_clrProgPaneBg = mixD(surfBase, 0.10f);
		m_clrProgPaneProgBg = mixD(surfBase, 0.08f);
		m_clrAiUploadDlgProgBg = m_clrProgPaneProgBg;
		m_clrAiUploadDlgProgHilight = accent;
		m_clrMultiDlgListBorder = mixD(bordBase, 0.24f);
		m_clrMultiDlgNoFileTipText = m_clrText129;
		
		m_clrMultiDlgBlockBg       = mixD(surfBase, 0.10f);
		m_clrMultiDlgListBg        = MixColor(Gdiplus::Color(255, 48, 50, 54), accent, 0.06f);
		m_clrMultiDlgItemBg        = m_clrMultiDlgListBg;
		m_clrMultiDlgAddBtnBg      = m_clrMultiDlgListBg;
		m_clrMultiDlgAddBtnBgHov   = mixD(bordBase, 0.14f);
		m_clrMultiDlgAddBtnBorder  = mixD(bordBase, 0.20f);
		m_clrMultiDlgItemBgHov     = mixD(bordBase, 0.16f);
		m_clrMultiDlgItemBorder    = m_clrMultiDlgItemBg;
		m_clrMultiDlgItemBorderHov = mixD(bordBase, 0.18f);
		
		
		
		
		
		
		
		m_clrMultiDlgItemBtnBg     = m_clrMultiDlgItemBgHov;
		m_clrMultiDlgItemBtnBgHov  = mixD(bordBase, 0.30f);
		m_clrMultiDlgItemBtnBorder = m_clrMultiDlgItemBtnBg;
		m_clrMultiDlgItemBtnBorderHov = m_clrMultiDlgItemBtnBgHov;
		m_clrMultiDlgItemIconBg    = mixD(surfBase, 0.10f);

		m_clrTitleBarSep = Gdiplus::Color(51, 232, 234, 237);
		m_clrBorder239 = mixD(bordBase, 0.20f);
		m_clrTextBookmark = m_clrText61;

		m_clrPhotoViewBtnCreateText = Gdiplus::Color(255, 255, 255, 255);
		m_clrPhotoViewBtnCreateTextHov = Gdiplus::Color(255, 255, 255, 255);
		m_clrPhotoViewBtnAddMoreText = accent;
		m_clrPhotoViewBtnAddMoreTextHov = Gdiplus::Color(255, 255, 255, 255);

		m_clrFapiaoMenuBg = m_clrMenuBgNormal;
		m_clrFapiaoMenuBorder = mixD(bordBase, 0.20f);
		m_clrFapiaoMenuItemN = m_clrMenuBgNormal;
		m_clrFapiaoMenuItemHov = m_clrMenuBgHov;
		m_clrFapiaoMenuItemSel = m_clrMenuBgSelected;
		m_clrFapiaoMenuItemTextN = m_clrText61;
		m_clrFapiaoMenuItemTextSel = accent;
		m_clrFapiaoMenuItemTextCold = m_clrText129;
	} else {
		
		m_clrText36     = Gdiplus::Color(255, 36, 36, 36);
		m_clrText61     = Gdiplus::Color(255, 61, 61, 61);
		m_clrText61_2   = Gdiplus::Color((BYTE)(255 * 0.7f), 61, 61, 61);
		m_clrText61_3   = Gdiplus::Color((BYTE)(255 * 0.6f), 61, 61, 61);
		m_clrText61_4   = Gdiplus::Color((BYTE)(255 * 0.5f), 61, 61, 61);
		m_clrText77     = Gdiplus::Color(255, 77, 77, 77);
		m_clrText77_06  = Gdiplus::Color((BYTE)(255 * 0.6f), 77, 77, 77);
		m_clrText89     = Gdiplus::Color(255, 89, 89, 89);
		m_clrText91     = Gdiplus::Color(255, 91, 91, 91);
		m_clrText129    = Gdiplus::Color(255, 129, 129, 129);
		m_clrItemMoreNormal = Gdiplus::Color(255, 182, 186, 194);
	}

	






	if (m_bUseCustomViewBg) {
		m_clrViewBg = m_clrCustomViewBg;
	}

	
	m_clrMultiDlgItemTitle      = m_clrText61;
	m_clrMultiDlgItemFilePath   = m_clrText129;
	m_clrMultiDlgItemFileSize   = m_clrText129;
	m_clrMultiDlgItemMovingText = m_clrText61;

	
	
	
	
	m_clrFtPanelBg = m_clrFloatPaneBg;
	m_clrFtPanelBorder = m_clrFloatPaneBorder;
	m_clrFtPanelDivider = m_clrDlgSep;
	m_clrFtPanelText = m_clrText61;
	m_clrFtPanelTextMuted = m_clrText129;
	m_clrFtPanelHover = m_clrEditPaneBtnBgHov;
	m_clrFtPanelInnerBg = m_clrDlgEditBg;
	m_clrFtPanelInnerBorder = m_clrDlgEditBorderN;
	m_clrFtPanelAccent = accent;
	m_clrFtPanelSwatchBorder = m_clrDlgEditBorderN;

	
	m_clrAnnotToolBtnQuickPaneBg = m_clrFloatPaneBg;
	m_clrAnnotContextPaneBtnHovering = m_clrEditPaneBtnBgHov;

	
	m_clrEditImgPaneEditBg = m_clrDlgEditBg;
	m_clrEditImgPaneEditBorder = m_clrDlgEditBorderN;
	m_clrEditImgPaneEditBorderHov = m_clrDlgEditBorderHov;

	
	
	
	
	m_clrMenuTextNormal   = m_clrText61;
	m_clrMenuTextHilight  = m_clrText61;
	m_clrMenuTextSelected = m_clrText61;
	m_clrMenuTextDisabled = m_clrText129;
	m_clrMenuAccTextNormal   = m_clrText129;
	m_clrMenuAccTextDisabled = m_clrText129;
	m_clrMenuAccTextHilight  = m_clrText129;
	m_clrMenuAccTextSelected = m_clrText129;
	m_clrMenuSep      = m_clrDlgBlockBorder;
	m_clrMenuPopArrow = m_clrText129;

	
	if (bDark != m_bDarkIcons) {
		_ToggleDarkIcons();
		m_bDarkIcons = bDark;
	}

	if (bSave) {
		CAmdEdt_RegisterMgr reg;
		reg.WriteProfileInt(L"Appearance", L"Theme", m_nThemeId);
		reg.WriteProfileInt(L"Appearance", L"Mode", m_nThemeMode);
		reg.WriteProfileInt(L"Appearance", L"CustomOn", m_bUseCustomAccent ? 1 : 0);
		DWORD dwCustom = ((DWORD)m_clrCustomAccent.GetR() << 16) |
			((DWORD)m_clrCustomAccent.GetG() << 8) | (DWORD)m_clrCustomAccent.GetB();
		reg.WriteProfileInt(L"Appearance", L"CustomColor", (int)dwCustom);
	}
	











	(void)bFromUser;
	if (bBroadcast) {
		SendThemeChanged();
	}
	return TRUE;
}

BOOL CSkinMgr::SelectTheme(int nThemeId, BOOL bSave, BOOL bBroadcast, BOOL bFromUser)
{
	m_bUseCustomAccent = FALSE;
	return ApplyTheme(nThemeId, m_nThemeMode, bSave, bBroadcast, bFromUser);
}

BOOL CSkinMgr::SetCustomAccent(Color clr, BOOL bSave, BOOL bBroadcast, BOOL bFromUser)
{
	m_clrCustomAccent = clr;
	m_bUseCustomAccent = TRUE;
	return ApplyTheme(m_nThemeId, m_nThemeMode, bSave, bBroadcast, bFromUser);
}

BOOL CSkinMgr::RestoreDefaultAppearance(BOOL bSave, BOOL bBroadcast, BOOL bFromUser)
{
	m_bUseCustomAccent = FALSE;
	m_clrCustomAccent = GetThemeAccent(ThemeArko);
	
	m_bUseCustomViewBg = FALSE;
	{
		CAmdEdt_RegisterMgr reg;
		reg.WriteProfileInt(L"Appearance", L"ViewBgOn", 0);
	}
	return ApplyTheme(ThemeArko, ThemeLight, bSave, bBroadcast, bFromUser);
}

namespace {
int ThemeIdFromConfigName(const CString& name)
{
    static const TCHAR* const kNames[] = {
        _T("arko"), _T("blue"), _T("teal"), _T("green"), _T("orange"),
        _T("red"), _T("pink"), _T("graphite"), _T("indigo"), _T("cyan"),
        _T("brown"), _T("slate"), _T("olive"), _T("yellow"), _T("rose"),
    };
    for (int i = 0; i < (int)(sizeof(kNames) / sizeof(kNames[0])); ++i) {
        if (name.CompareNoCase(kNames[i]) == 0) return i;
    }
    return -1;
}

BOOL ParseHexColor(const CString& s, Gdiplus::Color& out)
{
    if (s.GetLength() != 7 || s[0] != _T('#')) return FALSE;
    for (int i = 1; i < 7; ++i) {
        const TCHAR c = s[i];
        const BOOL bHex = (c >= _T('0') && c <= _T('9'))
                       || (c >= _T('a') && c <= _T('f'))
                       || (c >= _T('A') && c <= _T('F'));
        if (!bHex) return FALSE;
    }
    const int r = _tcstol(s.Mid(1, 2), NULL, 16);
    const int g = _tcstol(s.Mid(3, 2), NULL, 16);
    const int b = _tcstol(s.Mid(5, 2), NULL, 16);
    out = Gdiplus::Color(255, (BYTE)r, (BYTE)g, (BYTE)b);
    return TRUE;
}
} 

void CSkinMgr::ClearAccountAppearance()
{
	
	
	
	m_nAccountThemeRev = 0;
	CAmdEdt_RegisterMgr reg;
	reg.WriteProfileInt(L"Appearance", L"AccountThemeRev", 0);
	
	reg.WriteProfileString(L"Appearance", L"AccountTheme", L"");
}

BOOL CSkinMgr::AccountAppearanceIsNewer(int nRevision) const
{
    













    if (nRevision < 0) {
        return TRUE;
    }
    return (nRevision > m_nAccountThemeRev) ? TRUE : FALSE;
}

void CSkinMgr::MarkAccountAppearanceApplied(int nRevision)
{
    if (nRevision < 0) {
        return;   
    }
    m_nAccountThemeRev = nRevision;
    CAmdEdt_RegisterMgr reg;
    reg.WriteProfileInt(L"Appearance", L"AccountThemeRev", (UINT)nRevision);
}

BOOL CSkinMgr::ApplyUiConfigTheme(const CString& mode, const CString& accent, BOOL bSave)
{
    int nMode = m_nThemeMode;
    if (mode.CompareNoCase(_T("light")) == 0) nMode = ThemeLight;
    else if (mode.CompareNoCase(_T("dark")) == 0) nMode = ThemeDark;
    else if (mode.CompareNoCase(_T("device")) == 0) nMode = ThemeDevice;

    if (accent.IsEmpty()) {
        return ApplyTheme(m_nThemeId, nMode, bSave, TRUE, FALSE);
    }

    Gdiplus::Color clr;
    if (ParseHexColor(accent, clr)) {
        ApplyTheme(m_nThemeId, nMode, bSave, FALSE, FALSE);
        return SetCustomAccent(clr, bSave, TRUE, FALSE);
    }

    const int nTheme = ThemeIdFromConfigName(accent);
    if (nTheme < 0) {
        
        return ApplyTheme(m_nThemeId, nMode, bSave, TRUE, FALSE);
    }
    ApplyTheme(nTheme, nMode, bSave, FALSE, FALSE);
    return SelectTheme(nTheme, bSave, TRUE, FALSE);
}
BOOL CSkinMgr::ApplyUiConfigViewBg(const CString& hex, BOOL bSave)
{
	





	Gdiplus::Color clr;
	if (!ParseHexColor(hex, clr)) {
		return FALSE;
	}
	m_clrCustomViewBg = clr;
	m_bUseCustomViewBg = TRUE;
	{
		
		CAmdEdt_RegisterMgr reg;
		reg.WriteProfileInt(L"Appearance", L"ViewBgOn", 1);
		const DWORD dwBg = ((DWORD)clr.GetR() << 16) | ((DWORD)clr.GetG() << 8) | (DWORD)clr.GetB();
		reg.WriteProfileInt(L"Appearance", L"ViewBgColor", (int)dwBg);
	}
	
	ApplyTheme(m_nThemeId, m_nThemeMode, bSave, TRUE, FALSE);
	return TRUE;
}

void CSkinMgr::GetTitleBarIconSize(int iIcon, int& w, int& h)
{
	if (iIcon == ICON_TITLEBAR_LOGO) {
		w = h = m_nTitleLogoWidth;
		return;
	}
	else if (iIcon == ICON_TITLEBAR_NEWFILE) {
		w = h = m_nTabBarNewFileBtnWidth;
		return;
	}
	w = h = m_nTitleBtnWidth;
}
void CSkinMgr::LoadTitleBarIcons()
{
	
	if (m_lsTitleBarIcons.GetSize() > 0) {
		return;
	}
	
	HRSRC hRes = FindResource(AfxGetInstanceHandle(),
		MAKEINTRESOURCE(IDR_PDF_TITLEBAR), 
		_T("PDF")); 

	if (hRes != nullptr)
	{
		HGLOBAL hGlobal = LoadResource(AfxGetInstanceHandle(), hRes);
		if (hGlobal != nullptr)
		{
			
			LPVOID pData = LockResource(hGlobal);
			DWORD dwSize = SizeofResource(AfxGetInstanceHandle(), hRes);

			
			IPDF_Document* pDoc = PDSDK_NewDocument();
			int n = pDoc->Open((void*)pData, dwSize);
			if (n != 0) {
				PDSDK_ReleaseDocument(pDoc);
				return;
			}
			
			int nPages = pDoc->GetPageCount();
			for (int i = 0; i < nPages; i++) {
				IPDF_Page* pPage = pDoc->GetPage(i);
				pPage->ParseContent();
				int width = 20;
				int height = 20;
				CSkinMgr::Get()->GetTitleBarIconSize(i + 1, width, height);
				IPDF_Matrix* pCTM = PDSDK_NewMatrix();
				pPage->GetDisplayMatrix(pCTM, 0, 0, width, height, 0);
				IPDF_DIBitmap* pBmp = PDSDK_NewDIBitmap(DIB_ARGB, width, height);
				pBmp->Clear(COLOR_ARGB_MAKE(0, 255, 255, 255));
				IPDF_RenderContext* pRender = PDSDK_NewRenderContext();
				pRender->Create(pPage, pCTM);
				RENDER_OPTION opt;
				opt.m_BackColor = COLOR_ARGB_MAKE(0, 255, 255, 255);
				opt.m_ForeColor = COLOR_ARGB_MAKE(0, 0, 0, 0);
				opt.m_ColorMode = PDSDK_RENDER_COLOR_NORMAL;
				opt.m_Flags = PDSDK_RENDER_CLEARTYPE;
				pRender->Render(pBmp, pCTM, &opt);

				m_lsTitleBarIcons.Add(pBmp);

				pCTM->Release();
				pRender->Release();
				pPage->Release();
			}
				
			pDoc->Close();
			PDSDK_ReleaseDocument(pDoc);

			
			UnlockResource(hGlobal);
		}
	}
	_InvertSetIfDark(m_lsTitleBarIcons, 0);
}
void CSkinMgr::_FreeIcons(CTypedPtrArray<CPtrArray, IPDF_DIBitmap*>& ls)
{
	int n = ls.GetSize();
	for (int i = 0; i < n; i++) {
		IPDF_DIBitmap* p = ls[i];
		if (p) {
			p->Release();
		}
	}
	ls.RemoveAll();
}
void CSkinMgr::ReleaseTitleBarIcons()
{
	_FreeIcons(m_lsTitleBarIcons);
	_FreeIcons(m_lsHomeIcons);
	_FreeIcons(m_lsNavBarIcons);
	_FreeIcons(m_lsNavThumbToolBarIcons);
	_FreeIcons(m_lsNavOutlineToolBarIcons);
	_FreeIcons(m_lsNavAnnotsToolBarIcons);
	_FreeIcons(m_lsNavAttachmentToolBarIcons);
	_FreeIcons(m_lsNavSearchToolBarIcons);
	_FreeIcons(m_lsNavAnnotItemIcons);
	_FreeIcons(m_lsNavAnnotTypeIcons);
	_FreeIcons(m_lsBottomViewBarIcons);
	_FreeIcons(m_lsReadBarIcons);
	_FreeIcons(m_lsMainToolBarCommonIcons);
	_FreeIcons(m_lsEditBarIcons);
	_FreeIcons(m_lsCommentBarIcons);
	_FreeIcons(m_lsConvertBarIcons);
	_FreeIcons(m_lsOrganizeBarIcons);
	_FreeIcons(m_lsProtectBarIcons);
	_FreeIcons(m_lsToolsBarIcons);
	_FreeIcons(m_lsReadBarSelIcons);
	_FreeIcons(m_lsEditBarSelIcons);
	_FreeIcons(m_lsCommentBarSelIcons);
	_FreeIcons(m_lsCommentContextPaneIcons);
	_FreeIcons(m_lsProtectionPaneIcons);
	_FreeIcons(m_lsDlgEditArrows);
	_FreeIcons(m_lsBookmarkViewIcons);
}

IPDF_DIBitmap* CSkinMgr::GetTitleBarIcon(int iIcon)
{
	int i = iIcon - 1;
	int n = m_lsTitleBarIcons.GetSize();
	if (i < 0 || i >= n) {
		return NULL;
	}
	return m_lsTitleBarIcons[i];
}

void CSkinMgr::LoadFileBarIcons()
{
	







	if (m_lsFileBarIcons.GetSize() > 0) {
		return;
	}
	int w = CSkinMgr::Get()->GetFileBarIconWidth(0);
	_LoadPDFIcons(m_lsFileBarIcons, IDR_PDF_FILEBAR, w, w);
	_InvertSetIfDark(m_lsFileBarIcons);
}
IPDF_DIBitmap* CSkinMgr::GetFileBarIcon(int iIcon)
{
	int i = iIcon - 1;
	int n = m_lsFileBarIcons.GetSize();
	if (i < 0 || i >= n) {
		return NULL;
	}
	return m_lsFileBarIcons[i];
}
int CSkinMgr::GetFileBarIconWidth(int iIcon)
{
	return m_nFileBarIconWidth;
}
void CSkinMgr::LoadCmnIcons()
{
	if (NULL == m_pDropArrowBmp) {
		CTypedPtrArray<CPtrArray, IPDF_DIBitmap*> ls;
		_LoadPDFIcons(ls, IDR_PDF_DROPDOWN_TRANGLE, 20, 20);
		m_pDropArrowBmp = ls.GetAt(0);
		if (IsDarkMode()) _InvertBitmap(m_pDropArrowBmp);
	}
	if (NULL == m_pBtnSepBmp) {
		CTypedPtrArray<CPtrArray, IPDF_DIBitmap*> ls;
		_LoadPDFIcons(ls, IDR_PDF_BTN_SEP, 2, 16);
		m_pBtnSepBmp = ls.GetAt(0);
		if (IsDarkMode()) _InvertBitmap(m_pBtnSepBmp);
	}
}
IPDF_DIBitmap* CSkinMgr::GetDropArrowBmp()
{
	LoadCmnIcons();
	return m_pDropArrowBmp; 
}
IPDF_DIBitmap* CSkinMgr::GetBtnSepBmp()
{
	LoadCmnIcons();
	return m_pBtnSepBmp;
}











namespace {

const unsigned int kHomeIconCacheMagic = 0x48494131u;   

CString _AmdHomeIconCachePath(BOOL bForWrite)
{
	wchar_t szDir[MAX_PATH] = {0};
	DWORD n = ::GetEnvironmentVariableW(L"LOCALAPPDATA", szDir, MAX_PATH);
	if (n == 0 || n >= MAX_PATH) {
		return CString();
	}
	CString csDir(szDir);
	csDir += L"\\ArkoPDF";
	if (bForWrite) {
		::CreateDirectoryW(csDir, NULL);
	}
	csDir += L"\\home-icons.bin";
	return csDir;
}

unsigned int _AmdFnv1a32(const void* p, size_t n)
{
	const unsigned char* b = (const unsigned char*)p;
	unsigned int h = 2166136261u;
	for (size_t i = 0; i < n; ++i) {
		h ^= b[i];
		h *= 16777619u;
	}
	return h;
}

BOOL _AmdLoadHomeIconCache(unsigned int uResHash,
	CTypedPtrArray<CPtrArray, IPDF_DIBitmap*>& lst)
{
	CString csPath = _AmdHomeIconCachePath(FALSE);
	if (csPath.IsEmpty()) {
		return FALSE;
	}
	FILE* fp = NULL;
	if (_wfopen_s(&fp, csPath, L"rb") != 0 || fp == NULL) {
		return FALSE;
	}
	unsigned int magic = 0, hash = 0, count = 0;
	BOOL bOk = (fread(&magic, 4, 1, fp) == 1 && fread(&hash, 4, 1, fp) == 1 &&
	            fread(&count, 4, 1, fp) == 1 &&
	            magic == kHomeIconCacheMagic && hash == uResHash &&
	            count > 0 && count < 256);
	for (unsigned int i = 0; bOk && i < count; ++i) {
		unsigned int w = 0, h = 0, pitch = 0, bytes = 0;
		if (fread(&w, 4, 1, fp) != 1 || fread(&h, 4, 1, fp) != 1 ||
		    fread(&pitch, 4, 1, fp) != 1 || fread(&bytes, 4, 1, fp) != 1) {
			bOk = FALSE;
			break;
		}
		
		if (w == 0 || h == 0 || w != (unsigned int)CSkinMgr::Get()->GetHomeBtnIconWidth((int)i + 1) ||
		    bytes != pitch * h || bytes > 64u * 1024u * 1024u) {
			bOk = FALSE;
			break;
		}
		std::vector<unsigned char> buf(bytes);
		if (fread(buf.data(), 1, bytes, fp) != bytes) {
			bOk = FALSE;
			break;
		}
		IPDF_DIBitmap* pBmp = PDSDK_NewDIBitmap(DIB_ARGB, (int)w, (int)h);
		if (pBmp == NULL || (unsigned int)pBmp->GetPitch() != pitch) {
			if (pBmp) pBmp->Release();
			bOk = FALSE;
			break;
		}
		memcpy(pBmp->GetPixels(), buf.data(), bytes);
		lst.Add(pBmp);
	}
	fclose(fp);
	if (!bOk) {
		for (INT_PTR i = 0; i < lst.GetSize(); ++i) {
			lst[i]->Release();
		}
		lst.RemoveAll();
	}
	return bOk;
}

void _AmdSaveHomeIconCache(unsigned int uResHash,
	CTypedPtrArray<CPtrArray, IPDF_DIBitmap*>& lst)
{
	CString csPath = _AmdHomeIconCachePath(TRUE);
	if (csPath.IsEmpty() || lst.GetSize() == 0) {
		return;
	}
	
	CString csTmp = csPath + L".tmp";
	FILE* fp = NULL;
	if (_wfopen_s(&fp, csTmp, L"wb") != 0 || fp == NULL) {
		return;
	}
	unsigned int magic = kHomeIconCacheMagic, hash = uResHash,
	             count = (unsigned int)lst.GetSize();
	fwrite(&magic, 4, 1, fp);
	fwrite(&hash, 4, 1, fp);
	fwrite(&count, 4, 1, fp);
	for (INT_PTR i = 0; i < lst.GetSize(); ++i) {
		IPDF_DIBitmap* p = lst[i];
		unsigned int w = (unsigned int)p->GetWidth();
		unsigned int h = (unsigned int)p->GetHeight();
		unsigned int pitch = p->GetPitch();
		unsigned int bytes = pitch * h;
		fwrite(&w, 4, 1, fp);
		fwrite(&h, 4, 1, fp);
		fwrite(&pitch, 4, 1, fp);
		fwrite(&bytes, 4, 1, fp);
		fwrite(p->GetPixels(), 1, bytes, fp);
	}
	fclose(fp);
	::MoveFileExW(csTmp, csPath, MOVEFILE_REPLACE_EXISTING);
}

} 

void CSkinMgr::LoadHomeIcons()
{
	if (m_lsHomeIcons.GetSize() > 0) {
		return;
	}
	
	HRSRC hRes = FindResource(AfxGetInstanceHandle(),
		MAKEINTRESOURCE(IDR_PDF_HOMEICON), 
		_T("PDF")); 

	if (hRes != nullptr)
	{
		HGLOBAL hGlobal = LoadResource(AfxGetInstanceHandle(), hRes);
		if (hGlobal != nullptr)
		{
			
			LPVOID pData = LockResource(hGlobal);
			DWORD dwSize = SizeofResource(AfxGetInstanceHandle(), hRes);

			
			const unsigned int uResHash = _AmdFnv1a32(pData, dwSize);
			if (_AmdLoadHomeIconCache(uResHash, m_lsHomeIcons)) {
				UnlockResource(hGlobal);
				if (IsDarkMode()) {
					for (int i = 11; i <= 14; ++i) _InvertIconAt(m_lsHomeIcons, i);
					_InvertIconAt(m_lsHomeIcons, 16);
				}
				return;
			}

			
			IPDF_Document* pDoc = PDSDK_NewDocument();
			int n = pDoc->Open((void*)pData, dwSize);
			if (n != 0) {
				PDSDK_ReleaseDocument(pDoc);
				return;
			}

			int nPages = pDoc->GetPageCount();
			for (int i = 0; i < nPages; i++) {
				IPDF_Page* pPage = pDoc->GetPage(i);
				pPage->ParseContent();
				int width = 30;
				width = CSkinMgr::Get()->GetHomeBtnIconWidth(i + 1);
				IPDF_Matrix* pCTM = PDSDK_NewMatrix();
				pPage->GetDisplayMatrix(pCTM, 0, 0, width, width, 0);
				IPDF_DIBitmap* pBmp = PDSDK_NewDIBitmap(DIB_ARGB, width, width);
				pBmp->Clear(COLOR_ARGB_MAKE(0, 255, 255, 255));
				IPDF_RenderContext* pRender = PDSDK_NewRenderContext();
				pRender->Create(pPage, pCTM);
				RENDER_OPTION opt;
				opt.m_BackColor = COLOR_ARGB_MAKE(0, 255, 255, 255);
				opt.m_ForeColor = COLOR_ARGB_MAKE(0, 0, 0, 0);
				opt.m_ColorMode = PDSDK_RENDER_COLOR_NORMAL;
				opt.m_Flags = PDSDK_RENDER_CLEARTYPE;
				pRender->Render(pBmp, pCTM, &opt);

				m_lsHomeIcons.Add(pBmp);

				pCTM->Release();
				pRender->Release();
				pPage->Release();
			}

			pDoc->Close();
			PDSDK_ReleaseDocument(pDoc);

			
			_AmdSaveHomeIconCache(uResHash, m_lsHomeIcons);

			
			UnlockResource(hGlobal);
		}
	}
	if (IsDarkMode()) {
		for (int i = 11; i <= 14; ++i) _InvertIconAt(m_lsHomeIcons, i);
		_InvertIconAt(m_lsHomeIcons, 16);
	}
}
IPDF_DIBitmap* CSkinMgr::GetHomeIcon(int iIcon)
{
	int i = iIcon - 1;
	int n = m_lsHomeIcons.GetSize();
	if (i < 0 || i >= n) {
		return NULL;
	}
	return m_lsHomeIcons[i];
}
int CSkinMgr::GetHomeBtnIconWidth(int iIcon)
{
	if (ICON_HOME_FL_FILE == iIcon) {
		return m_nItemFileIcon;
	}
	else if (iIcon >= ICON_HOME_FL_STAR && iIcon<= ICON_HOME_FL_CLOUD_HOV) {
		return m_nListModeBtnIconWidth;
	}
	else if (iIcon >= ICON_HOME_FL_REFRESH && iIcon <= ICON_HOME_FL_CLEAR) {
		return m_nListBtnIconWidth;
	}
	else if (ICON_HOME_FL_MORE == iIcon) {
		return m_nItemMoreIconWidth;
	}
	return m_nQuickBtnWidth;
}
void CSkinMgr::LoadNavBarIcons()
{
	if (m_lsNavBarIcons.GetSize() > 0) {
		return;
	}
	int w = GetNavBarIconWidth();
	_LoadPDFIcons(m_lsNavBarIcons, IDR_PDF_NAVBAR, w, w);
	_InvertSetIfDark(m_lsNavBarIcons);
}
IPDF_DIBitmap* CSkinMgr::GetNavBarIcon(int iIcon)
{
	int i = iIcon - 1;
	int n = m_lsNavBarIcons.GetSize();
	if (i < 0 || i >= n) {
		return NULL;
	}
	return m_lsNavBarIcons[i];
}
int CSkinMgr::GetNavBarIconWidth()
{
	return m_nNavBarIconWidth;
}
int CSkinMgr::GetNavBarWidth()
{
	return m_nNavBarWidth;
}
int CSkinMgr::GetNavViewNoElementsWidth()
{
	return m_nNavViewNoElementsWidth;
}
int CSkinMgr::GetNavBarBtnWidth()
{
	return m_nNavBarBtnWidth;
}

void CSkinMgr::LoadNavThumbViewToolbarIcons()
{
	if (m_lsNavThumbToolBarIcons.GetSize() > 0) {
		return;
	}
	int w = GetNavViewToolbarIconWidth();
	_LoadPDFIcons(m_lsNavThumbToolBarIcons, IDR_PDF_NAV_THUMB_TOOLBAR, w, w);
	_InvertSetIfDark(m_lsNavThumbToolBarIcons);
}
IPDF_DIBitmap* CSkinMgr::GetNavThumbViewToolbarIcon(int iIcon)
{
	
	int i = iIcon - 1;
	int n = m_lsNavThumbToolBarIcons.GetSize();
	if (i < 0 || i >= n) {
		return NULL;
	}
	return m_lsNavThumbToolBarIcons[i];
}
int CSkinMgr::GetNavViewToolbarIconWidth()
{
	return m_nNavViewToolbarIconWidth;
	
}
int CSkinMgr::GetNavViewToolbarBtnWidth()
{
	return m_nNavViewToolbarBtnWidth;
}

void CSkinMgr::LoadNavOutlineViewToolbarIcons()
{
	if (m_lsNavOutlineToolBarIcons.GetSize() > 0) {
		return;
	}
	int w = GetNavViewToolbarIconWidth();
	_LoadPDFIcons(m_lsNavOutlineToolBarIcons, IDR_PDF_NAV_OUTLINE_TOOLBAR, w, w);
	_InvertSetIfDark(m_lsNavOutlineToolBarIcons);
}
IPDF_DIBitmap* CSkinMgr::GetNavOutlineViewToolbarIcon(int iIcon)
{
	int i = iIcon - 1;
	int n = m_lsNavOutlineToolBarIcons.GetSize();
	if (i < 0 || i >= n) {
		return NULL;
	}
	return m_lsNavOutlineToolBarIcons[i];
}

void CSkinMgr::LoadNavAnnotsViewToolbarIcons()
{
	if (m_lsNavAnnotsToolBarIcons.GetSize() > 0) {
		return;
	}
	int w = GetNavViewToolbarIconWidth();
	_LoadPDFIcons(m_lsNavAnnotsToolBarIcons, IDR_PDF_NAV_ANNOTS_TOOLBAR, w, w);
	_InvertSetIfDark(m_lsNavAnnotsToolBarIcons);
}
IPDF_DIBitmap* CSkinMgr::GetNavAnnotsViewToolbarIcon(int iIcon)
{
	int i = iIcon - 1;
	int n = m_lsNavAnnotsToolBarIcons.GetSize();
	if (i < 0 || i >= n) {
		return NULL;
	}
	return m_lsNavAnnotsToolBarIcons[i];
}
void CSkinMgr::LoadNavAttachementViewToolbarIcons()
{
	if (m_lsNavAttachmentToolBarIcons.GetSize() > 0) {
		return;
	}
	int w = GetNavViewToolbarIconWidth();
	_LoadPDFIcons(m_lsNavAttachmentToolBarIcons, IDR_PDF_NAV_ATTACHMENT_TOOLBAR, w, w);
	_InvertSetIfDark(m_lsNavAttachmentToolBarIcons);
}
IPDF_DIBitmap* CSkinMgr::GetNavAttachementViewToolbarIcon(int iIcon)
{
	int i = iIcon - 1;
	int n = m_lsNavAttachmentToolBarIcons.GetSize();
	if (i < 0 || i >= n) {
		return NULL;
	}
	return m_lsNavAttachmentToolBarIcons[i];
}
void CSkinMgr::LoadNavSearchViewToolbarIcons()
{
	int w = GetNavViewToolbarIconWidth();
	_LoadPDFIcons(m_lsNavSearchToolBarIcons, IDR_PDF_NAV_SEARCH_TOOLBAR, w, w);
	_InvertSetIfDark(m_lsNavSearchToolBarIcons);
}
IPDF_DIBitmap* CSkinMgr::GetNavSearchViewToolbarIcon(int iIcon)
{
	int i = iIcon - 1;
	int n = m_lsNavSearchToolBarIcons.GetSize();
	if (i < 0 || i >= n) {
		return NULL;
	}
	return m_lsNavSearchToolBarIcons[i];
}
IPDF_DIBitmap* CSkinMgr::GetFileIcon(int w, int h)
{
	CTypedPtrArray<CPtrArray, IPDF_DIBitmap*> ls;
	_LoadPDFIcons(ls, IDR_PDF_FILEICON, w, h);
	if (ls.GetSize() > 0)
		return ls.GetAt(0);
	else
		return NULL;
}

IPDF_DIBitmap* CSkinMgr::GetTreeItemIcon(BOOL bExpandIcon, int w, int h)
{
	CTypedPtrArray<CPtrArray, IPDF_DIBitmap*> ls;
	_LoadPDFIcons(ls, IDR_PDF_TREE_DROPICON, w, h);
	
	if (ls.GetSize() > 1) {
		bExpandIcon ? (ls[1]->Release()) : (ls[0]->Release());
		return ls.GetAt(bExpandIcon ? 0 : 1);
	}
	else
		return NULL;
}
int CSkinMgr::GetNavAnnotsViewItemIconWidth()
{
	return m_nNavAnnotsViewItemIconWidth;
}
int CSkinMgr::GetNavAnnotsViewItemBtnWidth()
{
	return m_nNavAnnotsViewItemBtnWidth;
}
void CSkinMgr::LoadNavAnnotsViewItemIcons()
{
	if (m_lsNavAnnotItemIcons.GetSize() > 0) {
		return;
	}
	int w = GetNavAnnotsViewItemIconWidth();
	_LoadPDFIcons(m_lsNavAnnotItemIcons, IDR_PDF_NAVPANE_ANNOTITEM_ICONS, w, w);
	IPDF_DIBitmap* p = m_lsNavAnnotItemIcons[ICON_NAVVIEW_ANNOTITEM_MOREBTN - 1];
	p->Release();

	w = GetNavAnnotsViewItemBtnWidth();
	CTypedPtrArray<CPtrArray, IPDF_DIBitmap*> ls;
	int iPage = ICON_NAVVIEW_ANNOTITEM_MOREBTN - 1;
	_LoadPDFIcons(ls, IDR_PDF_NAVPANE_ANNOTITEM_ICONS, w, w, iPage, iPage);
	m_lsNavAnnotItemIcons[ICON_NAVVIEW_ANNOTITEM_MOREBTN - 1] = ls.GetAt(0);

}
IPDF_DIBitmap* CSkinMgr::GetNavAnnotsViewItemIcon(int iIcon)
{
	int i = iIcon - 1;
	int n = m_lsNavAnnotItemIcons.GetSize();
	if (i < 0 || i >= n) {
		return NULL;
	}
	return m_lsNavAnnotItemIcons[i];
}
int CSkinMgr::GetNavAnnotTypeIconWidth()
{
	return m_nNavAnnotTypeIconWidth;
}
void CSkinMgr::LoadNavAnnotTypeIcons()
{
	if (m_lsNavAnnotTypeIcons.GetSize() > 0) {
		return;
	}
	int w = GetNavAnnotTypeIconWidth();
	_LoadPDFIcons(m_lsNavAnnotTypeIcons, IDR_PDF_ANONTBAR, w, w);
	
	
	_LoadPDFIcons(m_lsNavAnnotTypeIcons, IDR_PDF_ANONTBAR2, w, w);
	_InvertSetIfDark(m_lsNavAnnotTypeIcons);
}
IPDF_DIBitmap* CSkinMgr::GetNavAnnotTypeIcon(int iIcon)
{
	int i = iIcon - 1;
	int n = m_lsNavAnnotTypeIcons.GetSize();
	if (i < 0 || i >= n) {
		return NULL;
	}
	return m_lsNavAnnotTypeIcons[i];
}
void CSkinMgr::LoadMainToolCmmnIcons()
{
	if (m_lsMainToolBarCommonIcons.GetSize() > 0) {
		return;
	}
	
	_LoadPDFIcons(m_lsMainToolBarCommonIcons, IDR_PDF_MAINTOOL_CMMN, 14, 24, 0, 0);
	CTypedPtrArray<CPtrArray, IPDF_DIBitmap*> ls;
	_LoadPDFIcons(ls, IDR_PDF_MAINTOOL_CMMN, 10, 8, 1, 1);
	m_lsMainToolBarCommonIcons.Add(ls[0]);
	_InvertSetIfDark(m_lsMainToolBarCommonIcons);
}
IPDF_DIBitmap* CSkinMgr::GetMainToolCmmnIcon(int iIcon)
{
	int i = iIcon - 1;
	int n = m_lsMainToolBarCommonIcons.GetSize();
	if (i < 0 || i >= n) {
		return NULL;
	}
	return m_lsMainToolBarCommonIcons[i];
}
void CSkinMgr::LoadReadBarIcons()
{
	if (m_lsReadBarIcons.GetSize() > 0) {
		return;
	}
	int w = m_nMainToolBarIconWidth;
	_LoadPDFIcons(m_lsReadBarIcons, IDR_PDF_READBAR, w, w);
	_InvertSetIfDark(m_lsReadBarIcons, ICON_MAINTOOLS_READ_AI - 1);
}
IPDF_DIBitmap* CSkinMgr::GetReadBarIcon(int iIcon)
{
	int i = iIcon - 1;
	int n = m_lsReadBarIcons.GetSize();
	if (i < 0 || i >= n) {
		return NULL;
	}
	return m_lsReadBarIcons[i];
}
void CSkinMgr::LoadEditBarIcons()
{
	if (m_lsEditBarIcons.GetSize() > 0) {
		return;
	}
	int w = m_nMainToolBarIconWidth;
	_LoadPDFIcons(m_lsEditBarIcons, IDR_PDF_EDITBAR, w, w);
	_InvertSetIfDark(m_lsEditBarIcons, ICON_MAINTOOLS_READ_AI - 1);
}
IPDF_DIBitmap* CSkinMgr::GetEditBarIcon(int iIcon)
{
	int i = iIcon - 1;
	int n = m_lsEditBarIcons.GetSize();
	if (i < 0 || i >= n) {
		return NULL;
	}
	return m_lsEditBarIcons[i];
}
void CSkinMgr::LoadCommentBarIcons()
{
	if (m_lsCommentBarIcons.GetSize() > 0) {
		return;
	}
	int w = m_nMainToolBarIconWidth;
	_LoadPDFIcons(m_lsCommentBarIcons, IDR_PDF_ANONTBAR, w, w);
	
	_LoadPDFIcons(m_lsCommentBarIcons, IDR_PDF_ANONTBAR2, w, w);
	_InvertSetIfDark(m_lsCommentBarIcons);
}
IPDF_DIBitmap* CSkinMgr::GetCommentBarIcon(int iIcon)
{
	int i = iIcon - 1;
	int n = m_lsCommentBarIcons.GetSize();
	if (i < 0 || i >= n) {
		return NULL;
	}
	return m_lsCommentBarIcons[i];
}




void CSkinMgr::LoadReadBarSelIcons()
{
	if (m_lsReadBarSelIcons.GetSize() > 0) {
		return;
	}
	int w = m_nMainToolBarIconWidth;
	_LoadPDFIcons(m_lsReadBarSelIcons, IDR_PDF_READBAR_SEL, w, w);
}
IPDF_DIBitmap* CSkinMgr::GetReadBarSelIcon(int iIcon)
{
	int i = iIcon - 1;
	int n = m_lsReadBarSelIcons.GetSize();
	if (i < 0 || i >= n) {
		return NULL;
	}
	return m_lsReadBarSelIcons[i];
}
void CSkinMgr::LoadEditBarSelIcons()
{
	if (m_lsEditBarSelIcons.GetSize() > 0) {
		return;
	}
	int w = m_nMainToolBarIconWidth;
	_LoadPDFIcons(m_lsEditBarSelIcons, IDR_PDF_EDITBAR_SEL, w, w);
}
IPDF_DIBitmap* CSkinMgr::GetEditBarSelIcon(int iIcon)
{
	int i = iIcon - 1;
	int n = m_lsEditBarSelIcons.GetSize();
	if (i < 0 || i >= n) {
		return NULL;
	}
	return m_lsEditBarSelIcons[i];
}
void CSkinMgr::LoadCommentBarSelIcons()
{
	if (m_lsCommentBarSelIcons.GetSize() > 0) {
		return;
	}
	int w = m_nMainToolBarIconWidth;
	_LoadPDFIcons(m_lsCommentBarSelIcons, IDR_PDF_ANNOTBAR_SEL, w, w);
	_LoadPDFIcons(m_lsCommentBarSelIcons, IDR_PDF_ANNOTBAR_SEL2, w, w);
}
IPDF_DIBitmap* CSkinMgr::GetCommentBarSelIcon(int iIcon)
{
	int i = iIcon - 1;
	int n = m_lsCommentBarSelIcons.GetSize();
	if (i < 0 || i >= n) {
		return NULL;
	}
	return m_lsCommentBarSelIcons[i];
}

void CSkinMgr::LoadConvertBarIcons()
{
	if (m_lsConvertBarIcons.GetSize() > 0) {
		return;
	}
	int w = m_nMainToolBarIconWidth;
	_LoadPDFIcons(m_lsConvertBarIcons, IDR_PDF_CONVERTBAR, w, w);
	_InvertSetIfDark(m_lsConvertBarIcons, ICON_MAINTOOLS_READ_AI - 1);
}
IPDF_DIBitmap* CSkinMgr::GetConvertBarIcon(int iIcon)
{
	int i = iIcon - 1;
	int n = m_lsConvertBarIcons.GetSize();
	if (i < 0 || i >= n) {
		return NULL;
	}
	return m_lsConvertBarIcons[i];
}

void CSkinMgr::LoadOrganizeBarIcons()
{
	if (m_lsOrganizeBarIcons.GetSize() > 0) {
		return;
	}
	int w = m_nMainToolBarIconWidth;
	_LoadPDFIcons(m_lsOrganizeBarIcons, IDR_PDF_ORGANIZBAR, w, w);
	_InvertSetIfDark(m_lsOrganizeBarIcons, ICON_MAINTOOLS_READ_AI - 1);
}
IPDF_DIBitmap* CSkinMgr::GetOrganizeBarIcon(int iIcon)
{
	int i = iIcon - 1;
	int n = m_lsOrganizeBarIcons.GetSize();
	if (i < 0 || i >= n) {
		return NULL;
	}
	return m_lsOrganizeBarIcons[i];
}

void CSkinMgr::LoadProtectBarIcons()
{
	if (m_lsProtectBarIcons.GetSize() > 0) {
		return;
	}
	int w = m_nMainToolBarIconWidth;
	_LoadPDFIcons(m_lsProtectBarIcons, IDR_PDF_PROTECTBAR, w, w);
	_InvertSetIfDark(m_lsProtectBarIcons, ICON_MAINTOOLS_READ_AI - 1);
}
IPDF_DIBitmap* CSkinMgr::GetProtectBarIcon(int iIcon)
{
	int i = iIcon - 1;
	int n = m_lsProtectBarIcons.GetSize();
	if (i < 0 || i >= n) {
		return NULL;
	}
	return m_lsProtectBarIcons[i];
}

void CSkinMgr::LoadToolsBarIcons()
{
	if (m_lsToolsBarIcons.GetSize() > 0) {
		return;
	}
	int w = m_nMainToolBarIconWidth;
	_LoadPDFIcons(m_lsToolsBarIcons, IDR_PDF_TOOLSBAR, w, w);
	_InvertSetIfDark(m_lsToolsBarIcons, ICON_MAINTOOLS_READ_AI - 1);
}

IPDF_DIBitmap* CSkinMgr::GetToolsBarIcon(int iIcon)
{
	int i = iIcon - 1;
	int n = m_lsToolsBarIcons.GetSize();
	if (i < 0 || i >= n) {
		return NULL;
	}
	return m_lsToolsBarIcons[i];
}

int CSkinMgr::GetMainToolIconWidth()
{
	return m_nMainToolBarIconWidth;
}
int CSkinMgr::GetMainToolBtnWidth()
{
	return m_nMainToolBarBtnWidth;
}
int CSkinMgr::GetMainToolBarMarginH()
{
	return m_nMainToolBarMarginH;
}
int CSkinMgr::GetMainToolBarMarginV()
{
	return m_nMainToolBarMarginV;
}
void CSkinMgr::LoadBottomViewBarIcons()
{
	if (m_lsBottomViewBarIcons.GetSize() > 0) {
		return;
	}
	int w = m_nBottomViewExpandIconWidth;
	_LoadPDFIcons(m_lsBottomViewBarIcons, IDR_PDF_READBAR_BOTTOM, w, w, ICON_BOTTOMVIEWBAR_EXPAND-1, ICON_BOTTOMVIEWBAR_SHRINK-1);

	CTypedPtrArray<CPtrArray, IPDF_DIBitmap*> ls;
	w = m_nBottomViewBarIconWidth;
	_LoadPDFIcons(ls, IDR_PDF_READBAR_BOTTOM, w, w, ICON_BOTTOMVIEWBAR_FIRSTPAGE - 1, ICON_BOTTOMVIEWBAR_LASTPAGE_COLD - 1);
	m_lsBottomViewBarIcons.Append(ls);

	_InvertSetIfDark(m_lsBottomViewBarIcons);
}

int CSkinMgr::GetProtectionPaneIconWidth()
{
	return m_nProtectPaneIconWidth;
}
void CSkinMgr::LoadProtectionPaneIcons()
{
	if (m_lsProtectionPaneIcons.GetSize() > 0) {
		return;
	}
	int w = GetProtectionPaneIconWidth();
	_LoadPDFIcons(m_lsProtectionPaneIcons, IDR_PDF_PROTECTIONPANE, w, w);
	_InvertMonoSetIfDark(m_lsProtectionPaneIcons);

}
IPDF_DIBitmap* CSkinMgr::GetProtectionPaneIcons(int iIcon)
{
	int i = iIcon - 1;
	int n = m_lsProtectionPaneIcons.GetSize();
	if (i < 0 || i >= n) {
		return NULL;
	}
	return m_lsProtectionPaneIcons[i];
}
BOOL CSkinMgr::LoadProtectionDlgOptionBtnIcon(int w, int h, IPDF_DIBitmap*& pDown, IPDF_DIBitmap*& pUp)
{
	CTypedPtrArray<CPtrArray, IPDF_DIBitmap*> ls;
	_LoadPDFIcons(ls, IDR_PDF_PROTECTIONOPTION, w, h);
	if (ls.GetSize() >= 2) {
		pDown = ls[0];
		pUp = ls[1];
		return TRUE;
	}
	return FALSE;
}
IPDF_DIBitmap* CSkinMgr::LoadNoSignIcon(int w, int h)
{
	CTypedPtrArray<CPtrArray, IPDF_DIBitmap*> ls;
	_LoadPDFIcons(ls, IDR_PDF_SIGN_NOSIGN, w, h);
	if (ls.GetSize() > 0) {
		return ls.GetAt(0);
	}
	return NULL;
}
IPDF_DIBitmap* CSkinMgr::GetBottomViewIcon(int iIcon)
{
	int i = iIcon - 1;
	int n = m_lsBottomViewBarIcons.GetSize();
	if (i < 0 || i >= n) {
		return NULL;
	}
	return m_lsBottomViewBarIcons[i];
}
int CSkinMgr::GetBottomViewIconWidth()
{
	return m_nBottomViewBarIconWidth;
}
int CSkinMgr::GetNavBottomViewBtnWidth()
{
	return m_nBottomViewBarBtnWidth;
}
int CSkinMgr::GetNavBottomViewExpandBtnWidth()
{
	return m_nBottomViewExpandBtnWidth;
}
int CSkinMgr::GetNavBottomViewExpandIconWidth() {
	return m_nBottomViewExpandIconWidth; 
}
IPDF_DIBitmap* CSkinMgr::LoadAnnotClrPaneCheckedIcon(int w, int h)
{
	CTypedPtrArray<CPtrArray, IPDF_DIBitmap*> ls;
	_LoadPDFIcons(ls, IDR_PDF_ANNOTCOLORPANE_CHECKICON, w, h);
	return ls.GetAt(0);
}
int CSkinMgr::GetAnnotContextPaneBtnWidth()
{
	return m_nAnnotContextPaneBtnWidth;
}
int CSkinMgr::GetAnnotContextPaneIconWidth()
{
	return m_nAnnotContextPaneIconWidth;
}
void CSkinMgr::LoadAnnotContextPaneIcons()
{
	int w = GetAnnotContextPaneIconWidth();
	_LoadPDFIcons(m_lsCommentContextPaneIcons, IDR_PDF_ANNOTCONTEXTPANE, w, w);
	_InvertMonoSetIfDark(m_lsCommentContextPaneIcons);
}
IPDF_DIBitmap* CSkinMgr::GetAnnotContextPaneIcons(int iIcon)
{
	int i = iIcon - 1;
	int n = m_lsCommentContextPaneIcons.GetSize();
	if (i < 0 || i >= n) {
		return NULL;
	}
	return m_lsCommentContextPaneIcons[i];
}
IPDF_DIBitmap* CSkinMgr::LoadAiBmp(int w, int h)
{
	return LoadPDFPage(IDR_PDF_READBAR, ICON_MAINTOOLS_READ_AI - 1, w, h);
}
int CSkinMgr::GetSelTextPaneBtnWidth()
{
	return m_nFloatPaneBtnWidth;
}
int CSkinMgr::GetSelTextPaneIconWidth()
{
	return m_nFloatPaneBtnIconWidth;
}
int CSkinMgr::GetFloatPaneBtnSpace()
{
	return m_nFloatPaneBtnSpace;
}
int CSkinMgr::GetFloatPaneBtnIconTextSpace()
{
	return m_nFloatPaneBtnIconTextSpace;
}
void CSkinMgr::LoadSelTextPaneIcons(CTypedPtrArray<CPtrArray, IPDF_DIBitmap*>& ls)
{
	int w = GetSelTextPaneIconWidth();
	_LoadPDFIcons(ls, IDR_PDF_SELTEXTPANE, w, w);
	_InvertMonoSetIfDark(ls);
}
int CSkinMgr::GetEditTextPaneIconWidth()
{
	return m_nFloatPaneBtnIconWidth;
}
int CSkinMgr::GetEditTextPaneBtnWidth()
{
	return m_nFloatPaneBtnWidth;
}
void CSkinMgr::LoadEditTextPaneIcons(CTypedPtrArray<CPtrArray, IPDF_DIBitmap*>& ls)
{
	int w = GetEditTextPaneIconWidth();
	_LoadPDFIcons(ls, IDR_PDF_EDITTEXTPANE, w, w);
	_InvertMonoSetIfDark(ls);
}
int CSkinMgr::GetEditImgPaneIconWidth()
{
	return m_nEditImgPaneIconWidth;
}
void CSkinMgr::LoadEditImgPaneIcons(CTypedPtrArray<CPtrArray, IPDF_DIBitmap*>& ls)
{
	int w = GetEditImgPaneIconWidth();
	_LoadPDFIcons(ls, IDR_PDF_EDITIMGPANE, w, w);
	_InvertMonoSetIfDark(ls);
}
int CSkinMgr::GetSignPaneIconWidth()
{
	return m_nFloatPaneBtnWidth;
}
void CSkinMgr::LoadSignPaneIcons(CTypedPtrArray<CPtrArray, IPDF_DIBitmap*>& ls)
{
	int w = GetSignPaneIconWidth();
	_LoadPDFIcons(ls, IDR_PDF_SIGN_CONTEXTPANE_ICONS, w, w);
	_InvertMonoSetIfDark(ls);
}

void CSkinMgr::LoadDlgEditArrows()
{
	if (m_lsDlgEditArrows.GetSize() > 0) {
		return;
	}
	_LoadPDFIcons(m_lsDlgEditArrows, IDR_PDF_EDIT_ARROWS, 8, 5);
	_InvertSetIfDark(m_lsDlgEditArrows);
}
IPDF_DIBitmap* CSkinMgr::GetDlgEditUpArrowIcon()
{
	if (m_lsDlgEditArrows.GetSize() == 0) {
		return NULL;
	}
	return m_lsDlgEditArrows[0];
}
IPDF_DIBitmap* CSkinMgr::GetDlgEditDownArrowIcon()
{
	if (m_lsDlgEditArrows.GetSize() < 2) {
		return NULL;
	}
	return m_lsDlgEditArrows[1];
}
void CSkinMgr::LoadDlgPrinterIcons(CTypedPtrArray<CPtrArray, IPDF_DIBitmap*>& ls)
{
	_LoadPDFIcons(ls, IDR_PDF_DLG_PRINTER_ICONS, 24, 24);
	_InvertMonoSetIfDark(ls);
}
void CSkinMgr::LoadDlgSelPageBarIcons(CTypedPtrArray<CPtrArray, IPDF_DIBitmap*>& ls) {
	_LoadPDFIcons(ls, IDR_PDF_DLG_SELPAGEBAR_ICONS, 24, 24);
	_InvertMonoSetIfDark(ls);
}

void CSkinMgr::LoadPDTemplIcons(CTypedPtrArray<CPtrArray, IPDF_DIBitmap*>& ls)
{
	_LoadPDFIcons(ls, IDR_PDF_DLG_PDTEMPL_ICONS, 24, 24);
	_InvertMonoSetIfDark(ls);
}
void CSkinMgr::LoadWMDlgIcons(CTypedPtrArray<CPtrArray, IPDF_DIBitmap*>& ls)
{
	_LoadPDFIcons(ls, IDR_PDF_DLG_WM_ICONS, 24, 24);
	_InvertMonoSetIfDark(ls);
}

void CSkinMgr::LoadHFDlgLayoutIcons(CTypedPtrArray<CPtrArray, IPDF_DIBitmap*>& ls)
{
	int w = m_nDlgHF_LayoutBtnIconWidth;
	_LoadPDFIcons(ls, IDR_PDF_DLG_HF_LAYOUT_ICONS, w, w);
	_InvertMonoSetIfDark(ls);
}
void CSkinMgr::LoadHFDlgDatePageNumberIcons(CTypedPtrArray<CPtrArray, IPDF_DIBitmap*>& ls)
{
	int w = m_nDlgHF_PageNumberBtnIconWidth;
	_LoadPDFIcons(ls, IDR_PDF_DLG_HF_DATE_PAGENUMBER_ICONS, w, w);
	_InvertMonoSetIfDark(ls);
}
void CSkinMgr::LoadHFDlgMarginIcons(CTypedPtrArray<CPtrArray, IPDF_DIBitmap*>& ls)
{
	int w = m_nDlgHF_MarginBtnIconWidth;
	_LoadPDFIcons(ls, IDR_PDF_DLG_HF_MARGINS_ICONS, w, w);
	_InvertMonoSetIfDark(ls);
}
void CSkinMgr::LoadCropDlgIcons(CTypedPtrArray<CPtrArray, IPDF_DIBitmap*>& ls) {
	int w = 16;
	_LoadPDFIcons(ls, IDR_PDF_DLG_CROP_ICONS, w, w);
	_InvertMonoSetIfDark(ls);
}

void CSkinMgr::LoadMultiDlgIcons(CTypedPtrArray<CPtrArray, IPDF_DIBitmap*>& ls)
{
	int w = 16;
	int widths[] = { 20, 55,24};
	int heights[] = { 20, 63,24};
	int n = sizeof(widths) / sizeof(int);
	_LoadPDFIcons(ls, IDR_PDF_DLG_MUTIPLE_ICONS, w, w, -1, -1, widths, n, heights, n);
	_InvertMonoSetIfDark(ls);

}

void CSkinMgr::LoadMultiDlgItemIcons(CTypedPtrArray<CPtrArray, IPDF_DIBitmap*>& ls)
{
	int w = 24;
	





	_LoadPDFIcons(ls, IDR_PDF_DLG_MUTIPLE_ITEM_ICONS, w, w);
}
void CSkinMgr::LoadBookmarkIcons()
{
	if (m_lsBookmarkViewIcons.GetSize()) {
		return;
	}
	int widths[ICON_BK_ITEM_BK_SEL +1] = { 12, 12,32, 32};
	int heights[ICON_BK_ITEM_BK_SEL +1] = { 12, 12,32, 32};
	int n = sizeof(widths) / sizeof(int);
	_LoadPDFIcons(m_lsBookmarkViewIcons, IDR_PDF_BOOKMARK_ICONS, 24, 24, -1, -1, widths, n, heights, n);

}
IPDF_DIBitmap* CSkinMgr::GetBookmarkIcon(int iIcon)
{
	int i = iIcon;
	int n = m_lsBookmarkViewIcons.GetSize();
	if (i < 0 || i >= n) {
		return NULL;
	}
	return m_lsBookmarkViewIcons[i];
}

void CSkinMgr::LoadHomePageItemMenuIcons(CTypedPtrArray<CPtrArray, IPDF_DIBitmap*>& ls)
{
	_LoadPDFIcons(ls, IDR_PDF_HOMEPAGE_FILELIST_ITEM_MENU, 18, 18);
}

void CSkinMgr::DrawCircleRect_H(Gdiplus::Graphics& g, const CRect& rect, float nBorderWidth,
	Color clrBorder, BOOL bFill, Color clrFill)
{
	INT btnWidth = rect.Width();
	INT btnHeight = rect.Height();
	if (btnWidth < btnHeight) {
		btnWidth = btnHeight;
	}
	INT x = rect.left;			
	INT y = rect.top;			
	
	
	INT radius = (btnHeight / 2.0f) +0.5f; 

	
	Gdiplus::GraphicsPath path;
	path.AddArc((INT)x, (INT)y, (INT)(radius * 2), (INT)(radius * 2), 90, 180);           
	path.AddLine((INT)(x + radius), (INT)(y + btnHeight), (INT)(x + btnWidth - radius), (INT)(y + btnHeight)); 
	path.AddArc((INT)(x + btnWidth - radius * 2), (INT)y, (INT)(radius * 2), (INT)(radius * 2), 270, 180); 
	path.AddLine((INT)(x + btnWidth - radius), (INT)y, (INT)(x + radius), y);         
	path.CloseAllFigures();

	
	
	if (bFill) {
		Gdiplus::SolidBrush fillBrush(clrFill); 
		g.FillPath(&fillBrush, &path);
		
	}
	
	Gdiplus::Pen borderPen(clrBorder, 1);
	g.DrawPath(&borderPen, &path);

}

void CSkinMgr::DrawCircleRect_V(Gdiplus::Graphics& g, const CRect& rect, float nBorderWidth,
	Color clrBorder, BOOL bFill, Color clrFill) {
	int btnWidth = rect.Width();
	int btnHeight = rect.Height();
	if (btnHeight < btnWidth) {
		btnHeight = btnWidth;
	}
	INT x = rect.left;			
	INT y = rect.top;			


	
	REAL radius = btnWidth / 2.0f; 

	
	Gdiplus::GraphicsPath path;
	
	path.AddArc(x, y, btnWidth, btnWidth, 180, 180);
	
	path.AddLine((INT)(x + btnWidth), (INT)(y + radius), (INT)(x + btnWidth), (INT)(y + btnHeight - radius));
	
	path.AddArc(x, y + btnHeight - btnWidth, btnWidth, btnWidth, 0, 180);
	
	path.AddLine(x, (INT)(y + btnHeight - radius), x, (INT)(y + radius));
	path.CloseFigure();

	
	
	if (bFill) {
		Gdiplus::SolidBrush fillBrush(clrFill); 
		g.FillPath(&fillBrush, &path);
	}
	
	Gdiplus::Pen borderPen(clrBorder, 1);
	g.DrawPath(&borderPen, &path);
}
void CSkinMgr::DrawRoundRect(Gdiplus::Graphics& g, const CRect& rect, float radio, float nBorderWidth, Gdiplus::Color clrBorder, BOOL bFill, Gdiplus::Color clrFill) {
	Gdiplus::GraphicsPath path;
	float r = radio;
	Gdiplus::RectF destRect;
	destRect.X = rect.left;
	destRect.Y = rect.top;
	destRect.Width = rect.Width();
	destRect.Height = rect.Height();
	
	
	
	{
		const float rMax = min(destRect.Width, destRect.Height) / 2.0f;
		if (r > rMax) r = rMax;
		if (r < 0.0f) r = 0.0f;
	}
	
	
	
	path.AddArc(destRect.X, destRect.Y, r, r, 180, 90);
	path.AddArc(destRect.X + destRect.Width - r - 1, destRect.Y, r, r, 270, 90); 
	path.AddArc(destRect.X + destRect.Width - r - 1, destRect.Y + destRect.Height - r - 1, r, r, 0, 90); 
	path.AddArc(destRect.X, destRect.Y + destRect.Height - r - 1, r, r, 90, 90); 
	path.CloseFigure(); 

	Gdiplus::Pen pen(clrBorder, nBorderWidth);
	pen.SetStartCap(Gdiplus::LineCapRound); 
	pen.SetEndCap(Gdiplus::LineCapRound);   
	
	if (bFill) {
		Gdiplus::SolidBrush br(clrFill);
		g.FillPath(&br, &path);
	}
	g.DrawPath(&pen, &path);
}

void CSkinMgr::DrawShadow(IPDF_WindowsDevice* pWinDC, const CRect& rcOuter, const CRect& rcInner) {
	int corn_clr[48] = { 207,211,215,218,221,224,
						208,212,216,219,222,225,
						209,213,217,220,223,226,
						211,215,219,222,225,228,
						212,216,220,223,226,229,
						214,218,222,225,228,231,
						216,220,224,227,229,232,
						221,225,229,232,235,238 };
	
	
	int c[6] = { 187,193,202,207,210,221 };

	int xStart = rcInner.left;
	int yStart = rcInner.top;
	int xEnd = rcInner.right;
	
	for (int i = 0; i < 6; i++) {
		pWinDC->DrawCosmeticLine((float)xStart, (float)yStart - i, (float)xEnd, (float)yStart - i,
			COLOR_ARGB_MAKE(45, c[i], c[i], c[i]), PDSDK_FILL_WINDING, 45);
	}
	
	yStart = rcInner.bottom;
	for (int i = 0; i < 6; i++) {
		pWinDC->DrawCosmeticLine((float)xStart, (float)yStart + i, (float)xEnd, (float)yStart + i,
			COLOR_ARGB_MAKE(45, c[i], c[i], c[i]), PDSDK_FILL_WINDING, 45);
	}
	
	xStart = rcOuter.left;
	xEnd = rcInner.left;
	yStart = rcInner.top;
	int yEnd = rcInner.bottom;

	for (int i = 0; i < 6; i++) {
		pWinDC->DrawCosmeticLine((float)xEnd - i, (float)yStart, (float)xEnd - i, (float)yEnd,
			COLOR_ARGB_MAKE(45, c[i], c[i], c[i]), PDSDK_FILL_WINDING, 45);
	}

	
	xStart = rcInner.right;
	for (int i = 0; i < 6; i++) {
		pWinDC->DrawCosmeticLine((float)xStart + i, (float)yStart, (float)xStart + i, (float)yEnd,
			COLOR_ARGB_MAKE(45, c[i], c[i], c[i]), PDSDK_FILL_WINDING, 45);
	}


	
	xStart = rcOuter.left;
	yStart = rcInner.top;
	for (int i = 0; i < 6; i++) {
		for (int j = 0; j < 6; j++) {
			int clr = corn_clr[i * 6 + 2 + (5 - j)];
			pWinDC->DrawCosmeticLine((float)xStart + i, (float)yStart - j, (float)xStart + i, (float)yStart - j,
				COLOR_ARGB_MAKE(45, clr, clr, clr), PDSDK_FILL_WINDING, 45);
		}
	}
	
	xStart = rcInner.right;
	for (int i = 0; i < 6; i++) {
		for (int j = 0; j < 6; j++) {
			if (i >= 4 && j >= 4)
				continue;
			int clr = corn_clr[i * 6 + 2 + j];
			pWinDC->DrawCosmeticLine((float)xStart + i, (float)yStart - j, (float)xStart + i, (float)yStart - j,
				COLOR_ARGB_MAKE(45, clr, clr, clr), PDSDK_FILL_WINDING, 45);
		}
	}

	
	xStart = rcOuter.left;
	yStart = rcInner.bottom;
	for (int i = 0; i < 6; i++) {
		for (int j = 0; j < 6; j++) {
			if (i <= 1 && j >= 6)
				continue;
			int clr = corn_clr[i * 6 + (7 - j)];
			pWinDC->DrawCosmeticLine((float)xStart + i, (float)yStart + j, (float)xStart + i, (float)yStart + j,
				COLOR_ARGB_MAKE(45, clr, clr, clr), PDSDK_FILL_WINDING, 45);
		}
	}
	
	xStart = rcInner.right;

	for (int i = 0; i < 6; i++) {
		for (int j = 0; j < 8; j++) {
			if (i >= 4 && j >= 6)
				continue;
			int clr = corn_clr[i * 6 + j];
			pWinDC->DrawCosmeticLine((float)xStart + i, (float)yStart + j, (float)xStart + i, (float)yStart + j,
				COLOR_ARGB_MAKE(45, clr, clr, clr), PDSDK_FILL_WINDING, 45);
		}
	}
}

void CSkinMgr::DrawText(Gdiplus::Graphics& g, const CString& csText, float x, float y,
	Gdiplus::Color clrText, const CString& csFontFamily, float em_FontSize, int font_style)
{
	g.SetSmoothingMode(SmoothingModeAntiAlias);       

	g.SetTextRenderingHint(Gdiplus::TextRenderingHintClearTypeGridFit);


	g.SetCompositingQuality(Gdiplus::CompositingQualityHighSpeed);
	g.SetInterpolationMode(InterpolationModeHighQualityBicubic);
	Gdiplus::Font font(csFontFamily, em_FontSize, font_style, Gdiplus::UnitPoint); 
	Gdiplus::SolidBrush textBrush(clrText); 
	Gdiplus::PointF drawPos(x, y); 
	g.DrawString(csText, -1, &font, drawPos, &textBrush);
}
void CSkinMgr::DrawText(Gdiplus::Graphics& g, const CString& csText,
	Gdiplus::RectF rect, BOOL bHCenter, BOOL bEllipsisCharacter, BOOL bSingleLine,
	Gdiplus::Color clrText, const CString& csFontFamily, float em_FontSize, int font_style,
	BOOL bAlignRight, BOOL bAlignTop)
{
	
	g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
	g.SetTextRenderingHint(Gdiplus::TextRenderingHintClearTypeGridFit); 
	g.SetCompositingQuality(Gdiplus::CompositingQualityHighSpeed);     
	g.SetInterpolationMode(Gdiplus::InterpolationModeHighQualityBicubic);

	Gdiplus::Font font(csFontFamily, em_FontSize, font_style, Gdiplus::UnitPoint);
	Gdiplus::SolidBrush textBrush(clrText);

	
	Gdiplus::StringFormat strFormat(Gdiplus::StringFormat::GenericTypographic());

	if (bHCenter) {
		strFormat.SetAlignment(Gdiplus::StringAlignmentCenter);
	}
	if (bAlignRight) {
		strFormat.SetAlignment(Gdiplus::StringAlignmentFar);
	}
	if (!bAlignTop) {
		strFormat.SetLineAlignment(Gdiplus::StringAlignmentCenter);
	}

	INT flags = strFormat.GetFormatFlags();
	if (bEllipsisCharacter) {
		if (bSingleLine) {
			flags |= (Gdiplus::StringFormatFlagsNoWrap | Gdiplus::StringFormatFlagsNoClip);
			strFormat.SetTrimming(Gdiplus::StringTrimmingEllipsisCharacter);
		}
		else {
			strFormat.SetTrimming(Gdiplus::StringTrimmingEllipsisCharacter); 
		}
	}



	


	strFormat.SetFormatFlags(flags);

	g.DrawString(
		csText,
		csText.GetLength(),
		&font,
		rect,
		&strFormat,
		&textBrush
	);
}

void CSkinMgr::DrawTextWithHilightKey(Gdiplus::Graphics& g, const CString& csText,
	Gdiplus::RectF rect, BOOL bHCenter, Color clrText,
	const CStringArray& arrKeys, DWORD key_clrs[], CRect* arrOutRects[],
	const CString& csFontFamily, float em_FontSize, int font_style)
{

	PointF ptStart(rect.X, rect.Y); 
	float fOffsetX = 0.0f; 
	
	int nLen = csText.GetLength();
	int nPos = 0;
	int nKeys = arrKeys.GetSize();

	while (nPos < nLen)
	{
		int nMinMatchPos = nLen; 
		int nMatchKeyIndex = -1;
		int nMatchKeyLen = 0;

		
		for (int i = 0; i < nKeys; i++)
		{
			int nFindPos = csText.Find(arrKeys[i], nPos);
			if (nFindPos != -1 && nFindPos < nMinMatchPos)
			{
				nMinMatchPos = nFindPos;
				nMatchKeyIndex = i;
				nMatchKeyLen = arrKeys[i].GetLength();
				break;
			}
		}

		
		if (nMatchKeyIndex != -1)
		{
			
			if (nMinMatchPos > nPos)
			{
				CString strNormal = csText.Mid(nPos, nMinMatchPos - nPos);
				RectF rf1;
				rf1.X = ptStart.X + fOffsetX; rf1.Width = rect.Width - (rf1.X - rect.X);
				rf1.Y = ptStart.Y; rf1.Height = rect.Height;
				int w = 0; int h = 0;
				CSkinMgr::MeasureText(g, strNormal, csFontFamily, em_FontSize, font_style, w, h);
				CSkinMgr::DrawText(g, strNormal, rf1, FALSE, FALSE, TRUE, clrText, csFontFamily, em_FontSize, font_style);
				fOffsetX += w;
			}

			
			CString strHighlight = arrKeys[nMatchKeyIndex];
			RectF rf2;
			rf2.X = ptStart.X + fOffsetX; rf2.Width = rect.Width - (rf2.X - rect.X);
			rf2.Y = ptStart.Y; rf2.Height = rect.Height;
			CSkinMgr::DrawText(g, strHighlight, rf2, FALSE, FALSE, TRUE, key_clrs[nMatchKeyIndex], 
				csFontFamily, em_FontSize, font_style);
			int w = 0; int h = 0;
			CSkinMgr::MeasureText(g, strHighlight, csFontFamily, em_FontSize, font_style, w, h);
			arrOutRects[nMatchKeyIndex]->left = rf2.X;
			arrOutRects[nMatchKeyIndex]->right = rf2.X + w;
			arrOutRects[nMatchKeyIndex]->top = rect.Y + (rect.Height - h) / 2;
			arrOutRects[nMatchKeyIndex]->bottom = arrOutRects[nMatchKeyIndex]->top + h;
			fOffsetX += w;
			
			nPos = nMinMatchPos + nMatchKeyLen;
		}
		
		else
		{
			CString strNormal = csText.Mid(nPos);
			RectF rf1;
			rf1.X = ptStart.X + fOffsetX; rf1.Width = rect.Width - (rf1.X - rect.X);
			rf1.Y = ptStart.Y; rf1.Height = rect.Height;
			CSkinMgr::DrawText(g, strNormal, rf1, FALSE, FALSE, TRUE, clrText, csFontFamily, em_FontSize, font_style);

			break;
		}
	}
}
void CSkinMgr::FilleRect(Gdiplus::Graphics& g, const CRect& rect, Gdiplus::Color clr, BOOL bBorder)
{
	Gdiplus::SolidBrush br(clr);
	Gdiplus::RectF rf;
	rf.X = rect.left;
	rf.Y = rect.top;
	rf.Width = rect.Width();
	rf.Height = rect.Height();
	g.FillRectangle(&br, rf);
	if (bBorder) {
		Gdiplus::Pen pen(clr, 1);
		g.DrawRectangle(&pen, rf);
	}
	
}
void CSkinMgr::DrawLine(Gdiplus::Graphics& g, Color clr, int width, int x, int y, int x1, int y1)
{
	Gdiplus::Pen pen(clr, width);
	pen.SetStartCap(Gdiplus::LineCapRound); 
	pen.SetEndCap(Gdiplus::LineCapRound);   
	g.DrawLine(&pen, x, y, x1, y1);
}

void CSkinMgr::DrawDropChevron(Gdiplus::Graphics& g, int xCenter, int yCenter,
	int w, int h, Color clr, float lineWidth)
{
	if (w <= 0 || h <= 0) {
		return;
	}
	Gdiplus::Pen pen(clr, lineWidth);
	pen.SetStartCap(Gdiplus::LineCapRound);
	pen.SetEndCap(Gdiplus::LineCapRound);
	const REAL left = (REAL)xCenter - w / 2.0f;
	const REAL right = (REAL)xCenter + w / 2.0f;
	const REAL top = (REAL)yCenter - h / 2.0f;
	const REAL bottom = (REAL)yCenter + h / 2.0f;
	g.DrawLine(&pen, left, top, (REAL)xCenter, bottom);
	g.DrawLine(&pen, (REAL)xCenter, bottom, right, top);
}



static CPoint _SkinSelPt(double x, double y)
{
	return CPoint((int)floor(x + 0.5), (int)floor(y + 0.5));
}


static void _SkinSelNormal(const CPoint& a, const CPoint& b, double& nx, double& ny)
{
	double dx = (double)(b.x - a.x);
	double dy = (double)(b.y - a.y);
	double len = sqrt(dx * dx + dy * dy);
	if (len < 0.0001) {
		nx = 0.0; ny = 0.0;
		return;
	}
	nx = -dy / len;
	ny = dx / len;
}


static CPoint _SkinSelMiter(const CPoint& prev, const CPoint& cur, const CPoint& next,
	int nSide, double d)
{
	double n1x, n1y, n2x, n2y;
	_SkinSelNormal(prev, cur, n1x, n1y);
	_SkinSelNormal(cur, next, n2x, n2y);
	double s = (double)nSide;
	double bx = (n1x + n2x) * s;
	double by = (n1y + n2y) * s;
	double blen = sqrt(bx * bx + by * by);
	if (blen < 0.0001) {
		return _SkinSelPt(cur.x + n1x * s * d, cur.y + n1y * s * d);
	}
	bx /= blen;
	by /= blen;
	double denom = bx * (n1x * s) + by * (n1y * s);
	if (denom < 0.2) {
		denom = 0.2;	
	}
	double scale = d / denom;
	return _SkinSelPt(cur.x + bx * scale, cur.y + by * scale);
}

Color CSkinMgr::GetAnnotSelectionColor()
{
	
	return CSkinMgr::Get()->m_clrAccent;
}

void CSkinMgr::DrawAnnotSelectionPoints(Gdiplus::Graphics& g, const CPoint* pPoints, int nPoints)
{
	if (NULL == pPoints || nPoints <= 0) {
		return;
	}
	SolidBrush brush(GetAnnotSelectionColor());
	const REAL r = (REAL)ANNOT_SEL_POINT_RADIUS;
	for (int i = 0; i < nPoints; i++) {
		
		if (i > 0 && pPoints[i].x == pPoints[i - 1].x && pPoints[i].y == pPoints[i - 1].y) {
			continue;
		}
		g.FillEllipse(&brush, (REAL)pPoints[i].x - r, (REAL)pPoints[i].y - r, r * 2.0f, r * 2.0f);
	}
}

void CSkinMgr::DrawAnnotSelectionOpenPath(Gdiplus::Graphics& g, const CPoint* pPoints, int nPoints, BOOL bDrawPoints)
{
	if (NULL == pPoints || nPoints < 2) {
		return;
	}
	const REAL d = (REAL)ANNOT_SEL_MARGIN;

	
	PointF* pPath = new PointF[nPoints];
	for (int i = 0; i < nPoints; i++) {
		pPath[i] = PointF((REAL)pPoints[i].x, (REAL)pPoints[i].y);
	}
	{
		REAL dx = pPath[1].X - pPath[0].X;
		REAL dy = pPath[1].Y - pPath[0].Y;
		REAL len = (REAL)sqrt((double)(dx * dx + dy * dy));
		if (len > 0.0001f) {
			pPath[0].X -= dx / len * d;
			pPath[0].Y -= dy / len * d;
		}
	}
	{
		int i = nPoints - 1;
		REAL dx = pPath[i].X - pPath[i - 1].X;
		REAL dy = pPath[i].Y - pPath[i - 1].Y;
		REAL len = (REAL)sqrt((double)(dx * dx + dy * dy));
		if (len > 0.0001f) {
			pPath[i].X += dx / len * d;
			pPath[i].Y += dy / len * d;
		}
	}

	GraphicsPath centerPath;
	centerPath.AddLines(pPath, nPoints);
	delete[] pPath;

	
	Pen widePen(GetAnnotSelectionColor(), d * 2.0f);
	widePen.SetLineJoin(LineJoinMiter);
	widePen.SetStartCap(LineCapFlat);
	widePen.SetEndCap(LineCapFlat);
	
	
	if (centerPath.Widen(&widePen, NULL, 0.25f) != Ok) {
		
		if (bDrawPoints) {
			DrawAnnotSelectionPoints(g, pPoints, nPoints);
		}
		return;
	}
	Pen pen(GetAnnotSelectionColor(), 1.0f);
	g.DrawPath(&pen, &centerPath);

	if (bDrawPoints) {
		DrawAnnotSelectionPoints(g, pPoints, nPoints);
	}
}

void CSkinMgr::DrawAnnotSelectionClosedPath(Gdiplus::Graphics& g, const CPoint* pPoints, int nPoints, BOOL bOuterOnly)
{
	if (NULL == pPoints || nPoints < 3) {
		
		DrawAnnotSelectionOpenPath(g, pPoints, nPoints);
		return;
	}
	
	int n = nPoints;
	if (pPoints[0].x == pPoints[n - 1].x && pPoints[0].y == pPoints[n - 1].y) {
		n--;
	}
	if (n < 3) {
		DrawAnnotSelectionOpenPath(g, pPoints, nPoints);
		return;
	}

	Pen pen(GetAnnotSelectionColor(), 1.0f);
	if (!bOuterOnly) {
		
		PointF* pPath = new PointF[n];
		for (int i = 0; i < n; i++) {
			pPath[i] = PointF((REAL)pPoints[i].x, (REAL)pPoints[i].y);
		}
		GraphicsPath centerPath;
		centerPath.AddLines(pPath, n);
		centerPath.CloseFigure();
		delete[] pPath;

		const REAL d = (REAL)ANNOT_SEL_MARGIN;
		Pen widePen(GetAnnotSelectionColor(), d * 2.0f);
		widePen.SetLineJoin(LineJoinMiter);
		if (centerPath.Widen(&widePen, NULL, 0.25f) == Ok) {
			g.DrawPath(&pen, &centerPath);
		}
		DrawAnnotSelectionPoints(g, pPoints, nPoints);
		return;
	}

	
	
	double area2 = 0.0;
	for (int i = 0; i < n; i++) {
		int j = (i + 1) % n;
		area2 += (double)pPoints[i].x * pPoints[j].y
			- (double)pPoints[j].x * pPoints[i].y;
	}
	const int nSide = (area2 > 0.0) ? -1 : +1;
	const double d = (double)ANNOT_SEL_MARGIN;

	PointF* pOutline = new PointF[n + 1];
	for (int i = 0; i < n; i++) {
		int ip = (i - 1 + n) % n;
		int in = (i + 1) % n;
		CPoint pt = _SkinSelMiter(pPoints[ip], pPoints[i], pPoints[in], nSide, d);
		pOutline[i] = PointF((REAL)pt.x, (REAL)pt.y);
	}
	pOutline[n] = pOutline[0];

	g.DrawLines(&pen, pOutline, n + 1);
	delete[] pOutline;

	DrawAnnotSelectionPoints(g, pPoints, nPoints);
}

void CSkinMgr::DrawAnnotSelectionBox(Gdiplus::Graphics& g, const CRect& rcAnnot, BOOL bEightPoints)
{
	CRect rc = rcAnnot;
	rc.InflateRect(ANNOT_SEL_MARGIN, ANNOT_SEL_MARGIN);

	Pen pen(GetAnnotSelectionColor(), 1.0f);
	g.DrawRectangle(&pen, (REAL)rc.left, (REAL)rc.top,
		(REAL)rc.Width(), (REAL)rc.Height());

	CPoint arrPts[8];
	arrPts[0] = CPoint(rc.left, rc.top);
	arrPts[1] = CPoint(rc.right, rc.top);
	arrPts[2] = CPoint(rc.left, rc.bottom);
	arrPts[3] = CPoint(rc.right, rc.bottom);
	if (!bEightPoints) {
		DrawAnnotSelectionPoints(g, arrPts, 4);
		return;
	}
	
	arrPts[0] = CPoint(rc.left, rc.top);
	arrPts[1] = CPoint(rc.left, (rc.top + rc.bottom) / 2);
	arrPts[2] = CPoint(rc.left, rc.bottom);
	arrPts[3] = CPoint((rc.left + rc.right) / 2, rc.bottom);
	arrPts[4] = CPoint(rc.right, rc.bottom);
	arrPts[5] = CPoint(rc.right, (rc.top + rc.bottom) / 2);
	arrPts[6] = CPoint(rc.right, rc.top);
	arrPts[7] = CPoint((rc.left + rc.right) / 2, rc.top);
	DrawAnnotSelectionPoints(g, arrPts, 8);
}
void CSkinMgr::SetDlgOkCancelBtnsColor(CAmdEdt_LoginButton* pOkBtn, CAmdEdt_LoginButton* pCancelBtn)
{
	CSkinMgr* p = CSkinMgr::Get();
	if (pOkBtn) {
		pOkBtn->SetBgClr(p->m_clrDlgBg);
		pOkBtn->SetColors(p->m_clrDlgBtnOk, p->m_clrDlgBtnOkHov, p->m_clrDlgBtnOkDisable);
		pOkBtn->SetBorderColors(p->m_clrDlgBtnOk, p->m_clrDlgBtnOkHov, p->m_clrDlgBtnOkDisable);
		pOkBtn->SetTextColors(p->m_clrDlgBtnOkText, p->m_clrDlgBtnOkTextHov, p->m_clrDlgBtnOkTextDisable);
	}
	if (pCancelBtn) {
		pCancelBtn->SetBgClr(p->m_clrDlgBg);
		pCancelBtn->SetColors(p->m_clrDlgBtnCancel, p->m_clrDlgBtnCancelHov, p->m_clrDlgBtnCancelDisable);
		pCancelBtn->SetBorderColors(p->m_clrDlgBtnCancel, p->m_clrDlgBtnCancelHov, p->m_clrDlgBtnCancelDisable);
		pCancelBtn->SetTextColors(p->m_clrDlgBtnCancelText, p->m_clrDlgBtnCancelTextHov, p->m_clrDlgBtnCancelTextDisable);
	}
	
}
void CSkinMgr::MeasureText(Gdiplus::Graphics& g, const CString& csText, 
	const CString& csFamily, float emFontSize, int fontStyle, int& w, int& h) {
	g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
	g.SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAlias); 
	g.SetTextRenderingHint(Gdiplus::TextRenderingHintClearTypeGridFit); 
	Gdiplus::Font font(csFamily, emFontSize, fontStyle, Gdiplus::UnitPoint); 

	StringFormat strFormat;
	strFormat.SetFormatFlags(StringFormatFlagsNoWrap);
	strFormat.SetAlignment(StringAlignmentNear);
	strFormat.SetLineAlignment(StringAlignmentNear);

	Gdiplus::RectF rcF;
	Gdiplus::PointF pt(0, 0);
	g.MeasureString(
		(WCHAR*)(LPCTSTR)csText,  
		csText.GetLength(),                        
		&font,                     
		pt,    
		&strFormat,
		&rcF                    
	);
	
	
	w = (int)ceil(rcF.Width);  
	h = (int)ceil(rcF.Height);
}

void CSkinMgr::MeasureText2(Gdiplus::Graphics& g, const CString& csText,
	const CString& csFamily, float emFontSize, int fontStyle, float fMaxWidth, int& w, int& h) {
	g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
	g.SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAlias); 
	g.SetTextRenderingHint(Gdiplus::TextRenderingHintClearTypeGridFit); 
	Gdiplus::Font font(csFamily, emFontSize, fontStyle, Gdiplus::UnitPoint); 

	
	StringFormat strFormat;
	strFormat.SetFormatFlags( StringFormatFlagsNoWrap); 
	strFormat.SetLineAlignment(StringAlignmentNear);    
	strFormat.SetAlignment(StringAlignmentNear);        


	strFormat.SetFormatFlags(StringFormatFlagsLineLimit);

	
	RectF layoutRect(0, 0, fMaxWidth, 10000.0f); 
	
	Gdiplus::RectF rcF;
	
	
	g.MeasureString(
		(WCHAR*)(LPCTSTR)csText,  
		csText.GetLength(),                        
		&font,                     
		layoutRect,                 
		&strFormat,                
		&rcF                   
	);
	
	
	w = (int)ceil(rcF.Width);  
	h = (int)ceil(rcF.Height);

}

IPDF_DIBitmap* CSkinMgr::LoadPDFPage(UINT uID, int iPage, int w, int h, int nRotateAngle)
{
	HRSRC hRes = FindResource(AfxGetInstanceHandle(),
		MAKEINTRESOURCE(uID), 
		_T("PDF")); 
	IPDF_DIBitmap* pBmp = NULL;
	if (hRes != nullptr)
	{
		HGLOBAL hGlobal = LoadResource(AfxGetInstanceHandle(), hRes);
		if (hGlobal != nullptr)
		{
			
			LPVOID pData = LockResource(hGlobal);
			DWORD dwSize = SizeofResource(AfxGetInstanceHandle(), hRes);

			
			IPDF_Document* pDoc = PDSDK_NewDocument();
			int n = pDoc->Open((void*)pData, dwSize);
			if (n != 0) {
				PDSDK_ReleaseDocument(pDoc);
				return NULL;
			}

			int nPages = pDoc->GetPageCount();
		
				IPDF_Page* pPage = pDoc->GetPage(iPage);
				pPage->ParseContent();
				
				if (nRotateAngle != 0) {
					int nObjs = pPage->CountPageObjects();
					for (int i = 0; i < nObjs; i++) {
						IPDF_PageObject* pObj = pPage->GetPageObject(i);
						pObj->Rotate((float)(-nRotateAngle));
					}
				}
				
				IPDF_Matrix* pCTM = PDSDK_NewMatrix();
				pPage->GetDisplayMatrix(pCTM, 0, 0, w, h, 0);
				pBmp = PDSDK_NewDIBitmap(DIB_ARGB, w, h);
				pBmp->Clear(COLOR_ARGB_MAKE(0, 255, 255, 255));
				IPDF_RenderContext* pRender = PDSDK_NewRenderContext();
				pRender->Create(pPage, pCTM);
				RENDER_OPTION opt;
				opt.m_BackColor = COLOR_ARGB_MAKE(0, 255, 255, 255);
				opt.m_ForeColor = COLOR_ARGB_MAKE(0, 0, 0, 0);
				opt.m_ColorMode = PDSDK_RENDER_COLOR_NORMAL;
				opt.m_Flags = PDSDK_RENDER_CLEARTYPE;
				pRender->Render(pBmp, pCTM, &opt);

				pCTM->Release();
				pRender->Release();
				pPage->Release();
		

			pDoc->Close();
			PDSDK_ReleaseDocument(pDoc);

			
			UnlockResource(hGlobal);
		}
	}
	return pBmp;
}





IPDF_Document* CSkinMgr::OpenResDocument(UINT uResID)
{
	HRSRC hRes = FindResource(AfxGetInstanceHandle(), MAKEINTRESOURCE(uResID), _T("PDF"));
	if (hRes == nullptr) {
		return NULL;
	}
	HGLOBAL hGlobal = LoadResource(AfxGetInstanceHandle(), hRes);
	if (hGlobal == nullptr) {
		return NULL;
	}
	LPVOID pData = LockResource(hGlobal);
	DWORD dwSize = SizeofResource(AfxGetInstanceHandle(), hRes);
	if (pData == NULL || dwSize == 0) {
		return NULL;
	}

	IPDF_Document* pDoc = PDSDK_NewDocument();
	if (pDoc == NULL) {
		return NULL;
	}
	if (pDoc->Open((void*)pData, dwSize) != 0) {
		PDSDK_ReleaseDocument(pDoc);
		return NULL;
	}
	return pDoc;
}

void CSkinMgr::LoadPDFPages(CTypedPtrArray<CPtrArray, IPDF_DIBitmap*>& ls, UINT uID, int iStartPage,
	int iEndPage, int pWidths[], int len_widths, int pHeights[], int len_heights)
{
	_LoadPDFIcons(ls, uID, 0, 0, iStartPage, iEndPage, pWidths, len_widths, pHeights, len_heights);
}

void CSkinMgr::LoadPDFPagesWithFixedSize(CTypedPtrArray<CPtrArray, IPDF_DIBitmap*>& ls, UINT uID, int iStartPage,
	int iEndPage, int w, int h)
{
	_LoadPDFIcons(ls, uID, w, h, iStartPage, iEndPage);
}
int CSkinMgr::GetMenuItemIconWidth()
{
	return m_nMenuItemIconWidth;
}

void CSkinMgr::GetContextMenuIcons(CTypedPtrArray<CPtrArray, IPDF_DIBitmap*>& ls)
{
	int w = GetMenuItemIconWidth();
	_LoadPDFIcons(ls, IDR_PDF_READBAR, w, w, ICON_MAINTOOLS_READ_SINGLEPAGE - 1, ICON_MAINTOOLS_READ_TRANCDOC - 1);
	
	
	_InvertSetIfDark(ls);
	IPDF_DIBitmap* p = ls[ICON_MAINTOOLS_READ_HANDTOOL - 1];
	p->Release();
	ls.SetAt(ICON_MAINTOOLS_READ_HANDTOOL - 1, NULL);

	p = ls[ICON_MAINTOOLS_READ_ZOOMOUT_COLD - 1];
	p->Release();
	ls.SetAt(ICON_MAINTOOLS_READ_ZOOMOUT_COLD - 1, NULL);

	p = ls[ICON_MAINTOOLS_READ_ZOOMIN_COLD - 1];
	p->Release();
	ls.SetAt(ICON_MAINTOOLS_READ_ZOOMIN_COLD - 1, NULL);

	ls.Add(NULL);
	ls.Add(NULL);
	CTypedPtrArray<CPtrArray, IPDF_DIBitmap*> lsFile;
	_LoadPDFIcons(lsFile, IDR_PDF_FILEBAR, w, w, ICON_FILEBAR_SAVE - 1, ICON_FILEBAR_PINTER - 1);
	_InvertSetIfDark(lsFile);
	int iDel = ICON_FILEBAR_SAVE_DISABLE - 1;
	IPDF_DIBitmap* pCold = lsFile.GetAt(iDel);
	pCold->Release();
	lsFile.RemoveAt(iDel);
	ls.Append(lsFile);
}

void CSkinMgr::GetWartermarkMenuIcons(CTypedPtrArray<CPtrArray, IPDF_DIBitmap*>& ls)
{
	int w = GetMenuItemIconWidth();
	_LoadPDFIcons(ls, IDR_PDF_MENU_WM, w, w, -1, -1);
	_InvertSetIfDark(ls);
}
void CSkinMgr::GetBackgroundMenuIcons(CTypedPtrArray<CPtrArray, IPDF_DIBitmap*>& ls)
{
	int w = GetMenuItemIconWidth();
	_LoadPDFIcons(ls, IDR_PDF_MENU_BG, w, w, -1, -1);
	_InvertSetIfDark(ls);
}
void CSkinMgr::GetHFMenuIcons(CTypedPtrArray<CPtrArray, IPDF_DIBitmap*>& ls)
{
	int w = GetMenuItemIconWidth();
	_LoadPDFIcons(ls, IDR_PDF_MENU_HF, w, w, -1, -1);
	_InvertSetIfDark(ls);
}
void CSkinMgr::GetBatesNMenuIcons(CTypedPtrArray<CPtrArray, IPDF_DIBitmap*>& ls)
{
	int w = GetMenuItemIconWidth();
	_LoadPDFIcons(ls, IDR_PDF_MENU_BATESN, w, w, -1, -1);
	_InvertSetIfDark(ls);
}
IPDF_DIBitmap* CSkinMgr::GetMenuItemIconFor(int nFamily, int iIcon)
{
	if (iIcon <= 0) return NULL;
	const int w = GetMenuItemIconWidth();
	CTypedPtrArray<CPtrArray, IPDF_DIBitmap*> ls;
	switch (nFamily) {
	case 0: 
		_LoadPDFIcons(ls, IDR_PDF_READBAR, w, w, iIcon - 1, iIcon - 1);
		break;
	case 1: 
		if (iIcon <= 11) {
			_LoadPDFIcons(ls, IDR_PDF_ANONTBAR, w, w, iIcon - 1, iIcon - 1);
		}
		else {
			_LoadPDFIcons(ls, IDR_PDF_ANONTBAR2, w, w, iIcon - 12, iIcon - 12);
		}
		break;
	case 2: 
		_LoadPDFIcons(ls, IDR_PDF_CONVERTBAR, w, w, iIcon - 1, iIcon - 1);
		break;
	case 3: 
		_LoadPDFIcons(ls, IDR_PDF_FILEBAR, w, w, iIcon - 1, iIcon - 1);
		break;
	case 4: 
		_LoadPDFIcons(ls, IDR_PDF_ORGANIZBAR, w, w, iIcon - 1, iIcon - 1);
		break;
	case 5: 
		_LoadPDFIcons(ls, IDR_PDF_EDITBAR, w, w, iIcon - 1, iIcon - 1);
		break;
	case 6: 
		_LoadPDFIcons(ls, IDR_PDF_PROTECTBAR, w, w, iIcon - 1, iIcon - 1);
		break;
	case 7: 
		_LoadPDFIcons(ls, IDR_PDF_TOOLSBAR, w, w, iIcon - 1, iIcon - 1);
		break;
	default:
		return NULL;
	}
	_InvertSetIfDark(ls);
	return ls.GetSize() > 0 ? ls[0] : NULL;
}
