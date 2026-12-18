#include "pch.h"
#include "homepage.h"
#include "homepage_layout.h"   
#include "resource.h"
#include "Amd_Language.h"
#include "Printer/batchprint.h"   
#include "Plugin/plugin_registry.h"   
#include "Plugin/plugin_ids.h"        
#include "Plugin/plugin_ui.h"           
#include "internalSDK/iAmdEdt_UiEntry.h" 
#include "../pluginsdk/amdplugin.h" 

#include "AmindPDF.h"
#include "MainFrm.h"

#include "AmdEdt_ProgresseCtrl.h"
#include "Output_CreatePDFOutPutDlg.h"
#include "SplitPDFDlg.h"
#include "Utilities.h"
#include "online/online.h"
#include "ExternalModule/json/include/json/json.h"
#include "AmdEdt_OCRProgressDlg.h"
#include "SelectLanDlg.h"
#include "dlgs_prompt.h"

#include "toolpane/maintoolpane_btns.h"
#include "MultipleDlg.h"
#include "dlgWelcome.h"
#include "WXLogingDlg.h"
#include "ui_style.h"

#include "SkinMgr/SkinMgr.h"
#include "widgets/soft_shadow.h"   


static void _DrawRoundRectange(Gdiplus::Graphics& g, float x, float y, float Width, float Height, float arcSize, Color lineColor, float lineWidth, BOOL bBord, BOOL bDash, BOOL fillPath, Color fillColor)
{
	
	float hew = Width / arcSize / 2;
	float heh = Height / arcSize / 2;

	
	if (fabs(hew - heh) > 10){
		hew = heh = hew > heh ? heh : hew;
	}

	
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);


	
	GraphicsPath roundRectPath;

	
	roundRectPath.AddLine(x + hew, y, x + Width - hew, y);  
	roundRectPath.AddArc(x + Width - 2 * hew, y, 2 * hew, 2 * heh, 270, 90); 

	roundRectPath.AddLine(x + Width, y + heh, x + Width, y + Height - heh);  
	roundRectPath.AddArc(x + Width - 2 * hew, y + Height - 2 * heh, 2 * hew, 2 * heh, 0, 90); 

	roundRectPath.AddLine(x + Width - hew, y + Height, x + hew, y + Height);  
	roundRectPath.AddArc(x, y + Height - 2 * heh, 2 * hew, 2 * heh, 90, 90); 

	roundRectPath.AddLine(x, y + Height - heh, x, y + heh);  
	roundRectPath.AddArc(x, y, 2 * hew, 2 * heh, 180, 90); 


	
	if (fillPath){
		
		SolidBrush brush(fillColor);

		
		g.FillPath(&brush, &roundRectPath);

	}
	
	if (bBord) {
		
		Pen pen(lineColor, lineWidth);
		
		if (bDash) {
			pen.SetDashStyle(DashStyleDash);
		}


		
		g.DrawPath(&pen, &roundRectPath);
	}

}

void CHomePageOpenBtn::CalcSize(int& width, int& height, BOOL bShowTitle)
{
	CAmdEdt_TitleBtn::CalcSize(width, height);

	
}
void CHomePageOpenBtn::DrawButton(Gdiplus::Graphics&  graphics, CDC* pDC, IPDF_WindowsDevice* pWindDC)
{
	











	CAmdEdt_TitleBtn::DrawButton(graphics, pDC, pWindDC);
}
void CHomePageOpenBtn::CreateButton(LPCTSTR lpszCaption, LPCTSTR lpszTip, LPRECT lpRect,
	CWnd* pParent, CWnd* pTargetCmdWnd, const CString& csIconFile, UINT nID)
{
	CAmdEdt_TitleBtn::CreateButton(lpszCaption, lpszTip, lpRect, pParent, pTargetCmdWnd, csIconFile, nID);
}

void CHomePageToolBtn::DrawButton(Gdiplus::Graphics&  graphics, CDC* pDC, IPDF_WindowsDevice* pWinDC)
{
	
	IPDF_DIBitmap* pBmp = NULL;
	if (m_bCheck) {
		pBmp = m_pSelBmp;
	}
	else if (m_bDisabled) {
		pBmp = m_pColdBmp;
	}
	else if (m_bHovering) {
		pBmp = m_pHilightBmp;
	}
	else {
		pBmp = m_pBmp;
	}
	if (pBmp == NULL) {
		pBmp = m_pBmp;
	}
	int nBmpWidth = 0;
	int nBmpHeight = 0;
	int xOffset = m_nMarginH;
	int nImgeAndTextSpace = 0;
	int x = m_rect.left;
	if (pBmp) {
		
		nBmpWidth = pBmp->GetWidth();
		nBmpHeight = pBmp->GetHeight();

		int y = m_rect.top;
		pWinDC->SetDIBits(pBmp, x, y);


		nImgeAndTextSpace = m_nIconTextSpace;
		xOffset = nBmpWidth + nImgeAndTextSpace;
	}

	
	if (!m_csText.IsEmpty())
	{
		

		
		
		
		
		

		int TitleW = 0;
		int TitleH = 0;
		GetTextSize(TitleW, TitleH);

		
		
		Color clr = m_clrText;
		if (m_bHovering) {
			clr = m_clrHoverText;
		}
		









		CRect rcDraw(m_rect.left, m_rect.top + nBmpHeight + 10, m_rect.left + nBmpWidth + 10, m_rect.bottom);
		RectF rc;
		rc.X = rcDraw.left; rc.Y = rcDraw.top; rc.Width = rcDraw.Width(); rc.Height = rcDraw.Height();
	
		
		
	}
}
void CHomePageToolBtn::CreateButton(LPCTSTR lpszCaption, LPCTSTR lpszTip, LPRECT lpRect,
	CWnd* pParent, CWnd* pTargetCmdWnd, const CString& csIconFile, UINT nID)
{
	CAmdEdt_TitleBtn::CreateButton(lpszCaption, lpszTip, lpRect, pParent, pTargetCmdWnd, csIconFile, nID);
}
void CHomePageToolBtn::CalcSize(int& width, int& height, BOOL bShowTitle)
{
	int bmpW = m_pBmp->GetWidth();
	int bmpH = m_pBmp->GetHeight();



	float xScale = 0; float yScale = 0;
	theApp.GetCurDPIScale(xScale, yScale);
	float scale = min(xScale, yScale);
	width = bmpW + 10 * scale;
	height = bmpH + 10 * scale;

	CRect rcText(0, 0, width, 10);
	CDC* pDC = m_pParent->GetDC();
	if (pDC) {
		CFont* pOldFont = (CFont*)pDC->SelectObject(m_pFont);
		pDC->DrawText(m_csText, rcText, DT_LEFT | DT_CALCRECT | DT_WORDBREAK | DT_NOPREFIX | DT_NOCLIP);
		pDC->SelectObject(pOldFont);
	}
	height += rcText.Height();
}

static void _AlphaBendRect(CDC* pDC, const CRect& rect, COLORREF clr)
{
	CDC   memdc;
	CBitmap bmp, *pOldBitmap;
	memdc.CreateCompatibleDC(pDC);

	bmp.CreateCompatibleBitmap(pDC, rect.Width(), rect.Height());
	pOldBitmap = memdc.SelectObject(&bmp);
	
	BLENDFUNCTION bf;
	bf.BlendOp = AC_SRC_OVER;
	bf.BlendFlags = 0;
	bf.SourceConstantAlpha = 0x4f; 
	bf.AlphaFormat = 0;
	memdc.FillSolidRect(0, 0, rect.Width(), rect.Height(), clr); 
	BOOL ret = AlphaBlend(pDC->GetSafeHdc(), rect.left, rect.top, rect.Width(), rect.Height(), memdc.GetSafeHdc(), 0, 0, rect.Width(), rect.Height(), bf);
	memdc.SelectObject(pOldBitmap);
	bmp.DeleteObject();
	memdc.DeleteDC();
	
}

static void _DrawSelectState(const CRect& rcPage, const CRect& rcBig, CDC* pDC, COLORREF clrFill, COLORREF clrStroke) {

	_AlphaBendRect(pDC, rcPage, clrFill);
	
	CPen pen;
	pen.CreatePen(PS_SOLID, 2, clrStroke);
	CPen* pOldPen = pDC->SelectObject(&pen);
	pDC->MoveTo(rcBig.left, rcBig.top);
	pDC->LineTo(rcBig.right, rcBig.top);
	pDC->LineTo(rcBig.right, rcBig.bottom);
	pDC->LineTo(rcBig.left, rcBig.bottom);
	pDC->LineTo(rcBig.left, rcBig.top);

	pDC->SelectObject(pOldPen);
	pen.DeleteObject();
}



void CHomePageQuikeToolBtn::DrawButton(Gdiplus::Graphics&  graphics, CDC* pDC, IPDF_WindowsDevice* pWindDC)
{


	int r = 4;
	CBrush* pOldBr = (CBrush*)pDC->SelectStockObject(WHITE_BRUSH);
	pDC->RoundRect(&m_rect, CPoint(r, r));
	pDC->SelectObject(pOldBr);
	
	
	if (m_bCheck || m_bHovering) {
		if (m_pBGBmp) {
			pWindDC->SetDIBits(m_pBGBmp, m_rect.left+1, m_rect.top+1);
		}
	}

	IPDF_DIBitmap* pBmp = m_pBmp;
	if (m_bCheck || m_bHovering) {
		pBmp = m_pHilightBmp;
	}
	int nMarginV = 12;
	int nMarginH = 12;
	int left = m_rect.left+nMarginH;
	if (pBmp) {
		CRgn rgn;
		rgn.CreateRoundRectRgn(m_rect.left, m_rect.top, m_rect.right, m_rect.bottom, r,r);
		pDC->SelectClipRgn(&rgn);
		int top = m_rect.top + nMarginV;
		pWindDC->SetDIBits(pBmp, left, top);
		pDC->SelectClipRgn(NULL);
		left += pBmp->GetWidth();
		left += nMarginH;
	}
	CRect rcTitle;
	rcTitle.left = left;
	rcTitle.top = m_rect.top+nMarginV;
	if (m_pFont && !m_csText.IsEmpty()) {
		COLORREF clrText = RGB(51, 51, 51);
		if (m_bCheck || m_bHovering) {
			clrText = RGB(251, 251, 251);
		}
		COLORREF clr = pDC->SetTextColor(clrText);
		CFont* pOld = pDC->SelectObject(m_pFont);
		CRect rcCalc;
		pDC->DrawText(m_csText, rcCalc, DT_CALCRECT);
		rcTitle.right = left + rcCalc.Width();
		rcTitle.bottom = rcTitle.top + rcCalc.Height();
		pDC->DrawText(m_csText, rcTitle, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
		pDC->SetTextColor(clr);
	}
	if (m_pTipFont && !m_csTip.IsEmpty()) {
		COLORREF clrText = RGB(153, 153, 153);
		if (m_bCheck || m_bHovering) {
			clrText = RGB(251, 251, 251);
		}
		COLORREF clr = pDC->SetTextColor(clrText);
		
		CFont* pOld = pDC->SelectObject(m_pTipFont);
		CRect rcTip;
		rcTip.left = left;
		rcTip.top = rcTitle.bottom + 8 + 0.5f;
		rcTip.right = m_rect.right;
		rcTip.bottom = m_rect.bottom - 1;
		pDC->DrawText(m_csTip, rcTip, DT_LEFT | DT_VCENTER | DT_WORDBREAK);
		pDC->SelectObject(pOld);
		pDC->SetTextColor(clr);
	}
	CBrush* pBr = (CBrush*)pDC->SelectStockObject(NULL_BRUSH);
	CPen pen;
	pen.CreatePen(PS_SOLID, 1, RGB(204, 204, 204));
	CPen* pOldPen = pDC->SelectObject(&pen);
	pDC->RoundRect(&m_rect, CPoint(r, r));
	pDC->SelectObject(pOldPen);
	pDC->SelectObject(pBr);
}

void CHomePageQuikeToolBtn::CalcSize(int& width, int& height, BOOL bShowTitle)
{
	float xScale, yScale;
	theApp.GetCurDPIScale(xScale, yScale);




	width = 200;
	height = 98;
}

static CString _GetMyDocumentsPath() {
	CString csMyDoc = L"";
	LPITEMIDLIST pidl;
	LPMALLOC pShellMalloc;
	wchar_t szDir[512];
	memset(szDir, sizeof(szDir), 0);

	if (SUCCEEDED(SHGetMalloc(&pShellMalloc))){

		if (SUCCEEDED(SHGetSpecialFolderLocation(NULL, CSIDL_PERSONAL, &pidl))){
			
			SHGetPathFromIDList(pidl, szDir);
			csMyDoc = szDir;
			csMyDoc += L"\\";
			csMyDoc += L"AmindPDF Convert";
			csMyDoc += L"\\";
			if (!PathFileExists(csMyDoc)) {
				CreateDirectory(csMyDoc, NULL);
			}
			pShellMalloc->Free(pidl);
		}

		pShellMalloc->Release();
	}

	return csMyDoc;
}


CAmdEdt_HomeQuikGroup::CAmdEdt_HomeQuikGroup(CWnd* pParent, BOOL bVert):CAmdEdt_ToolBtnGroup(pParent, bVert)
{
	m_btnW = 0;
	m_btnH = 0;


}
void CAmdEdt_HomeQuikGroup::LayoutBtns()
{
	
	int nBtns = GetBtnCount();
	if (nBtns == 0) {
		return;
	}
	
	float xScreen = 1.f;
	float yScreen = 1.f;
	theApp.GetScreenZoomFactor(xScreen, yScreen);
	
	
	
	

	int minW = 200 * xScreen;
	int maxW = 480 * xScreen;
	int height = 98 * xScreen;
	int nSpace = 8;
	
	minW = minW;
	maxW = maxW;
	height = height;
	nSpace = m_nBtnSpace;


	m_rect.SetRectEmpty();
	int left = m_ptStart.x;
	int top = m_ptStart.y;
	int nTotalSpace = (nBtns - 1)*nSpace;
	int w = m_nFixedWidth -nTotalSpace;
	int wCalc = (w / nBtns);
	if (wCalc > maxW) {
		wCalc = maxW;
		height = 148 * xScreen;
	}
	else if (wCalc < minW) {
		wCalc = minW;
	}
	
	
	
	int width = wCalc;
	int l = left;
	for (int i = 0; i < nBtns; i++) {
		CAmdEdt_TitleBtn* pBtn = m_arrBtns[i];
		int r = l + width;
		l = r + nSpace;
		if (r > m_nFixedWidth) {
			if (i == 0) {
				break;
			}
			nTotalSpace = (i - 1)*nSpace;
			w = m_nFixedWidth - nTotalSpace;
			wCalc = (w / i);
			width = wCalc;
			break;
		}
	}
	m_btnW = wCalc;
	m_btnH = height;

	CRect rcBtn(0, 0, 0, 0);
	for (int i = 0; i < nBtns; i++) {
		CAmdEdt_TitleBtn* pBtn = m_arrBtns[i];
		
		int right = left + width;
		int bottom = top + height;

		rcBtn = CRect(left, top, right, bottom);
		left = right + nSpace;
		if ((rcBtn.right > m_nFixedWidth)) {
			rcBtn.OffsetRect((m_ptStart.x - rcBtn.left), (rcBtn.Height() + nSpace));
			left = rcBtn.right + nSpace;
			top = rcBtn.top;
		}
		pBtn->SetRect(rcBtn);
		if (m_rect.IsRectEmpty()) {
			m_rect = rcBtn;
		}
		else {
			m_rect.UnionRect(m_rect, rcBtn);
		}
	}
}


IMPLEMENT_DYNCREATE(CAmdEdt_HomePage, CWnd)
CAmdEdt_HomePage::CAmdEdt_HomePage()
{
	m_uStatus = 0;
	
	
	
	
	for (int i = 0; i < HOME_ITEM_COUNT; i++) {
		Item(i).SetHovering(FALSE);
		Item(i).SetPressed(FALSE);
		Item(i).SetSel(FALSE);
	}
	
	Item(IDX_TAB_RECENT).SetSel(TRUE);

	m_pBmpOpenImage = NULL;
	m_pBmpCreateImage = NULL;

	m_pRecentListWnd = NULL;
	m_pStarredWnd = NULL;
	m_pCloudWnd = NULL;

	
	
	
	
	
	
	
	
	m_nListTop       = 0;
	m_nListLeft      = 0;
	m_nListItemWidth = 0;

	
	
	InitHomeItems(m_items, HOME_ITEM_COUNT);

	
}

void CAmdEdt_HomePage::InitBtnsFromSkinMgr()
{
	
	
	
	
	
	
	
	
	CRect rcClient;
	GetClientRect(rcClient);

	const float fScale = HomeLayoutBuilder::DpiScaleFor(GetSafeHwnd());

	
	
	
	
	CStringArray arrHiddenBtns;
	arrHiddenBtns.Copy(m_arrHiddenButtons);
	arrHiddenBtns.Add(_T("ID_HOMEPAGE_FAPIAO"));

	HomeMetrics metrics = DefaultHomeMetrics();
	
	
	
	{
		CClientDC dc(this);
		Gdiplus::Graphics g(dc.GetSafeHdc());
		CSkinMgr* pSkinMgr = CSkinMgr::Get();
		const UINT uTabTitles[HOME_TAB_COUNT] = {
			IDS_RECENTLIST_TITLE, IDS_HOMEPAGE_STARREDFILES, IDS_HOMEPAGE_CLOUDFILES };
		int nMaxTextW = 0;
		for (int i = 0; i < HOME_TAB_COUNT; i++) {
			CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", uTabTitles[i]);
			int w = 0, h = 0;
			CSkinMgr::MeasureText(g, cs, pSkinMgr->m_csFontMain,
				pSkinMgr->m_fHomeBtnTitleFontSize4, FontStyleRegular, w, h);
			if (w > nMaxTextW) nMaxTextW = w;
		}
		const int nNeedPx = nMaxTextW + 16 + 4 + 8 + 6; 
		const int nNeedBase = (int)(nNeedPx / (fScale > 0.f ? fScale : 1.f));
		if (metrics.nTabW < nNeedBase) metrics.nTabW = nNeedBase;
	}

	
	
	
	
	{
		CClientDC dc(this);
		Gdiplus::Graphics g(dc.GetSafeHdc());
		CSkinMgr* pSkinMgr = CSkinMgr::Get();
		int nMaxTextW = 0;
		for (int i = 0; i < HOME_QUICK_COUNT; i++)
		{
			LPCTSTR pszName = HomeLayoutBuilder::QuickItemName(i);
			if (HomeLayoutBuilder::IsHidden(arrHiddenBtns, pszName))
			{
				continue;
			}
			const CString& cs = Item(IDX_QUICK_FIRST + i).Text();
			if (cs.IsEmpty())
			{
				continue;
			}
			int w = 0, h = 0;
			CSkinMgr::MeasureText(g, cs, pSkinMgr->m_csFontMain,
				pSkinMgr->m_fHomeBtnTitleFontSize4, FontStyleBold, w, h);
			if (w > nMaxTextW) nMaxTextW = w;
		}
		IPDF_DIBitmap* pIcon = pSkinMgr->GetHomeIcon(ICON_HOME_QBTN_EDIT);
		const int nIconW  = (pIcon != NULL) ? pIcon->GetWidth() : (int)(32 * fScale);
		const int nSpace  = pSkinMgr->m_nQuikToolIconTextSpace;
		const int nPadX   = (int)(12 * fScale + 0.5f);   
		const int nNeedPx = nIconW + nSpace + nMaxTextW + nPadX * 2;
		metrics.nQuickW = (int)(nNeedPx / (fScale > 0.f ? fScale : 1.f) + 0.5f);
	}

	HomeLayout lay;
	HomeLayoutBuilder::Build(CSize(rcClient.Width(), rcClient.Height()), fScale,
	                         metrics,
	                         m_arrHiddenParts, arrHiddenBtns, lay);

	Item(IDX_OPEN).Rect()        = lay.rcOpenBtn;
	m_rcOpenBtnImg     = lay.rcOpenBtnImg;
	m_rcQuickPanel     = lay.rcQuickPanel;
	m_rcFilesPanel     = lay.rcFilesPanel;
	Item(IDX_CREATE).Rect()      = lay.rcCreateBtn;
	m_rcCreateBtnImg   = lay.rcCreateBtnImg;
	m_rcQuickAccess    = lay.rcQuickAccess;
	
	
	
	for (int i = 0; i < HOME_QUICK_COUNT; i++)
	{
		Item(IDX_QUICK_FIRST + i).Rect() = lay.rcQuickBtn[i];
	}
	
	
	Item(IDX_QUICK_FAPIAO).Rect().SetRectEmpty();
	m_rcAllFile        = lay.rcAllFile;
	Item(IDX_TAB_RECENT).Rect()  = lay.rcTab[0];
	Item(IDX_TAB_STARRED).Rect()        = lay.rcTab[1];
	Item(IDX_TAB_CLOUD).Rect()       = lay.rcTab[2];
	Item(IDX_LIST_REFRESH).Rect() = lay.rcListRefresh;
	Item(IDX_LIST_ITEM_MODE).Rect()= lay.rcListItemMode;
	Item(IDX_LIST_ICON_MODE).Rect()= lay.rcListIconMode;
	Item(IDX_LIST_CLEAR).Rect()   = lay.rcListClear;

	m_nListLeft      = lay.nListLeft;
	m_nListTop       = lay.nListTop;
	m_nListItemWidth = lay.nListItemWidth;

	m_nMinOpenBtnWidth  = lay.nMinOpenBtnWidth;
	m_nMinQuickBtnWidth = lay.nMinQuickBtnWidth;
	m_nMinListItemWidth = lay.nMinListItemWidth;
}

BOOL CAmdEdt_HomePage::IsHomePartHidden(LPCTSTR pszName) const
{
	for (INT_PTR i = 0; i < m_arrHiddenParts.GetSize(); i++) {
		if (m_arrHiddenParts.GetAt(i).CompareNoCase(pszName) == 0) {
			return TRUE;
		}
	}
	return FALSE;
}

void CAmdEdt_HomePage::ApplyHidden(const CStringArray& arrParts, const CStringArray& arrButtons)
{
	m_arrHiddenParts.RemoveAll();
	m_arrHiddenParts.Copy(arrParts);
	m_arrHiddenButtons.RemoveAll();
	m_arrHiddenButtons.Copy(arrButtons);

	
	
	
	
	
	
	
	
	
	
	
	
	
	ShringkWidgets();
	ApplyHomeHidden();
	Invalidate();
}























void CAmdEdt_HomePage::ApplyHomeHidden()
{
	
	
	
	
	
	
	
	
	const BOOL bHideList = IsHomePartHidden(_T("HOME_FILE_LIST"));

	
	
	CWnd* pWnds[3] = { m_pRecentListWnd, m_pStarredWnd, m_pCloudWnd };
	for (int i = 0; i < 3; i++) {
		if (pWnds[i] != NULL && pWnds[i]->GetSafeHwnd() != NULL) {
			pWnds[i]->ShowWindow(bHideList ? SW_HIDE : SW_SHOW);
		}
	}

	
	
	
	if ((Item(IDX_TAB_STARRED).IsSel() && IsHomePartHidden(_T("HOME_TAB_STARRED"))) ||
	    (Item(IDX_TAB_CLOUD).IsSel() && IsHomePartHidden(_T("HOME_TAB_CLOUD")))) {
		OnShowRecentFiles();
	}
}
CAmdEdt_HomePage::~CAmdEdt_HomePage() 
{
	if (m_pBmpOpenImage) {
		m_pBmpOpenImage->Release();
	}
	if (m_pBmpCreateImage) {
		m_pBmpCreateImage->Release();
	}
}

BEGIN_MESSAGE_MAP(CAmdEdt_HomePage, CWnd)
	ON_WM_PAINT()
	ON_WM_CREATE()
	ON_WM_DESTROY()
	ON_WM_PAINT()
	ON_WM_SIZE()
	ON_WM_LBUTTONUP()
	ON_WM_LBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_WM_RBUTTONDOWN()
	ON_WM_RBUTTONUP()
	ON_WM_ERASEBKGND()
	ON_WM_TIMER()
	
	
	ON_MESSAGE(WM_MOUSELEAVE, OnMouseLeave)
	ON_MESSAGE(WM_AMD_THEME_CHANGED, &CAmdEdt_HomePage::OnThemeChanged)
	ON_COMMAND_RANGE(ID_HOMEPAGE_EDITPDF, ID_HOMEPAGE_TOWORD, OnTools)
	ON_COMMAND(ID_HOMEPAGE_COMPRESS, OnCompressPDFs)

	




	

	ON_COMMAND(ID_HOMEPAGE_RECNTLIST, OnShowRecentFiles)
	ON_COMMAND(ID_HOMEPAGE_STARREDFILES, OnShowStarredFiles)
	ON_COMMAND(ID_HOMEPAGE_CLOUDFILES, OnShowCloudFiles)
	ON_COMMAND(ID_HOMEPAGE_CLASSICFILES, OnShowClassicFiles)
	
	ON_COMMAND(ID_HOMEPAGE_BATCHPRINT_TEMP, OnBatchPrintTemp)
	
	
	
	ON_COMMAND_RANGE(ID_PLUGIN_CMD_FIRST, ID_PLUGIN_CMD_LAST, OnPluginCmd)
	ON_WM_SHOWWINDOW()
	ON_WM_KEYDOWN()
END_MESSAGE_MAP()



void CAmdEdt_HomePage::OnAfterLogout()
{
	
	if (m_pCloudWnd&&m_pCloudWnd->IsWindowVisible()) {
		OnShowRecentFiles();
		
	}
}
BOOL CAmdEdt_HomePage::PreTranslateMessage(MSG* pMsg)
{
	if (pMsg->message == WM_LBUTTONDOWN ||
		pMsg->message == WM_LBUTTONUP ||
		pMsg->message == WM_MOUSEMOVE) {
		if (m_TipCtrl.GetSafeHwnd()) {
			m_TipCtrl.RelayEvent(pMsg);
		}
	}
	if (pMsg->message == WM_KEYDOWN || pMsg->message == WM_CHAR)
	{
		BOOL bCtrl = ::GetKeyState(VK_CONTROL) < 0;
		if (bCtrl && pMsg->wParam == 'Q') {
			int x = 0;
			++x;
		}
	}

	return CWnd::PreTranslateMessage(pMsg);
}


void CAmdEdt_HomePage::OnTimer(UINT_PTR nIDEvent)
{
	
	CWnd::OnTimer(nIDEvent);
}
void CAmdEdt_HomePage::OnTools(UINT nID) 
{
	if (nID == ID_FILE_OPEN) {
		OnBtnOpenFile();
		return;
	}
	if (ID_HOMEPAGE_EDITPDF != nID && ID_HOMEPAGE_SIGNPDF != nID) {
		CString csToolName = L"";
		if (nID == ID_HOMEPAGE_CREATEPDF) {
			csToolName = L"BatchCreatePDF";
		}else if (nID == ID_HOMEPAGE_COMBINPDF) {
			csToolName = L"combin";
		}else if (nID == ID_HOMEPAGE_SPLITPDF) {
			csToolName = L"split";
		}else if (nID == ID_HOMEPAGE_OCR) {
			csToolName = L"pdf-to-ocr";
		}else if (nID == ID_HOMEPAGE_TOWORD) {
			csToolName = L"BatchConvertPDF";
		}
		
		if (!theApp.HasLicense()) {
			if (!theApp.CanTryTool(csToolName)) {
				CWelcomeDlg dlg(this);
				CString csWel = CAmdEdt_LanguageMgr::LoadStringW("AmindPDF", IDS_WELCOME_TRAILVERSION);
				dlg.SetWelcomeTitle(csWel);
				CString csDesc = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_WELCOME_TRAILDESCESC);
				dlg.SetWelcomeDesc(csDesc);
				dlg.DoModal();

				this->ShowWindow(SW_SHOW);
				this->BringWindowToTop();
				this->SetFocus();
				return;
			}
			else {
				
				
				
				
				if (ID_HOMEPAGE_TOWORD == nID) {
					if (!theApp.IsLogin()) {
						CLoginPromptDlg dlg(this);
						dlg.DoModal();
						return;
					}
				}
			}
			
		}
	}
	if (ID_HOMEPAGE_EDITPDF == nID) {
		CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();
		if (pMFrm) {
			pMFrm->SetMDIActive(TRUE);
			pMFrm->SendMessage(WM_COMMAND, ID_FILE_OPEN);
			theApp.SetCurTool(TNAME_EDITPARA, TRUE);
		}
	}
	else if (ID_HOMEPAGE_CREATEPDF == nID) {
		CMultiplDlg dlg(this);
		dlg.m_nBatchType = TYPE_BATCH_CREAT;
		dlg.m_csOp = L"";
		dlg.m_csOpTitle = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_HOMEPAGE_CREATEPDF);
		dlg.m_csTitle = dlg.m_csOpTitle;
		dlg.m_csDestExt = L".pdf";
		dlg.DoModal();
		if (dlg.NeedOpenDestFile()) {
			CString cs = dlg.GetOpenDestFile();
			theApp.OpenDocumentFile(cs);
		}
		else {
			this->ShowWindow(SW_SHOW);
			this->BringWindowToTop();
			this->SetFocus();
		}

		return;
		
	}
	else if (ID_HOMEPAGE_COMBINPDF == nID) {
	
		CMultiplDlg dlg(this);
		dlg.m_nBatchType = TYPE_BATCH_COMBIN;
		dlg.m_csOp = L"combin";
		dlg.m_csOpTitle = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_HOMEPAGE_COMBINPDF);
		dlg.m_csTitle = dlg.m_csOpTitle;
		dlg.m_csDestExt = L".pdf";
		dlg.DoModal();
		if (dlg.NeedOpenDestFile()) {
			CString cs = dlg.GetOpenDestFile();
			theApp.OpenDocumentFile(cs);
		}
		else {
			this->ShowWindow(SW_SHOW);
			this->BringWindowToTop();
			this->SetFocus();
		}

		
	
	}
	else if (ID_HOMEPAGE_SPLITPDF == nID) {
		CMultiplDlg dlg(this);
		dlg.m_nBatchType = TYPE_BATCH_SPLIT;
		dlg.m_csOp = L"split";
		dlg.m_csOpTitle = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_HOMEPAGE_SPLITPDF);
		dlg.m_csTitle = dlg.m_csOpTitle;
		dlg.m_csDestExt = L".pdf";
		dlg.DoModal();

		this->ShowWindow(SW_SHOW);
		this->BringWindowToTop();
		this->SetFocus();
		return;
		
	}
	else if (ID_HOMEPAGE_SIGNPDF == nID) {
		CWnd* pMFrm = AfxGetMainWnd();
		if (pMFrm) {
			pMFrm->SendMessage(WM_COMMAND, ID_FILE_OPEN);
		
		}
	}
	else if (ID_HOMEPAGE_OCR == nID) {
		
		CMultiplDlg dlg(this);
		dlg.m_nBatchType = TYPE_BATCH_OCR;
		dlg.m_csOp = L"pdf-to-ocr";
		dlg.m_csOpTitle = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_HOMEPAGE_OCR);
		dlg.m_csTitle = dlg.m_csOpTitle;
		dlg.m_csDestExt = L".pdf";
		dlg.DoModal();
		if (dlg.ShouldOpenResults()) {
			const CStringArray& arrResults = dlg.GetOpenResults();
			for (INT_PTR i = 0; i < arrResults.GetSize(); ++i)
				theApp.OpenDocumentFile(arrResults[i]);
		}
		else {
			this->ShowWindow(SW_SHOW);
			this->BringWindowToTop();
			this->SetFocus();
		}
		return;
	}
	else if (ID_HOMEPAGE_TOWORD == nID) {
		
		CMultiplDlg dlg(this);
		dlg.m_nBatchType = TYPE_BATCH_CONV;
		dlg.m_csOp = L"pdf-to-word";
		dlg.m_csOpTitle = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_HOMEPAGE_PDF2WORD);
		dlg.m_csTitle = dlg.m_csOpTitle;
		dlg.m_csDestExt = L".docx";
		dlg.DoModal();

		this->ShowWindow(SW_SHOW);
		this->BringWindowToTop();
		this->SetFocus();
		return;
	}
	else if (nID == ID_HOMEPAGE_COMPRESS) {
		OnCompressPDFs();
		return;
	}
	else if (nID == ID_HOMEPAGE_FAPIAO) {
		OnShowFaPiao();
		return;
	}
	
	
	
}



void CAmdEdt_HomePage::OnShowPhotoBook()
{
	CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();
	if (pMFrm) {
		pMFrm->CreatePhotoView();
		pMFrm->ShowPhotoView(TRUE);
	}
}

void CAmdEdt_HomePage::OnShowFaPiao()
{
	AfxMessageBox(L"该功能在当前版本不可用。", MB_ICONINFORMATION);
}

void CAmdEdt_HomePage::OnCompressPDFs()
{
	CString csToolName = L"compress";
	if (!theApp.HasLicense()) {
		if (!theApp.CanTryTool(csToolName)) {
			CWelcomeDlg dlg(this);
			CString csWel = CAmdEdt_LanguageMgr::LoadStringW("AmindPDF", IDS_WELCOME_TRAILVERSION);
			dlg.SetWelcomeTitle(csWel);
			CString csDesc = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_WELCOME_TRAILDESCESC);
			dlg.SetWelcomeDesc(csDesc);
			dlg.DoModal();

			this->ShowWindow(SW_SHOW);
			this->BringWindowToTop();
			this->SetFocus();
			return;
		}
		else {
			
		}
	}

	CMultiplDlg dlg(this);
	dlg.m_nBatchType = TYPE_BATCH_COMPRESS;
	dlg.m_csOp = L"compress";
	dlg.m_csOpTitle = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_MBTN_TOOL_COMPRESS);
	dlg.m_csTitle = dlg.m_csOpTitle;
	dlg.m_csDestExt = L".pdf";
	dlg.DoModal();

	this->ShowWindow(SW_SHOW);
	this->BringWindowToTop();
	this->SetFocus();
	return;
		
}


BOOL CAmdEdt_HomePage::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;
}

static IPDF_DIBitmap* _LoadItemBg(const CString& csImg, int iPage, int width, int height)
{
	IPDF_Document* pDoc = PDSDK_NewDocument();
	int n = pDoc->Open(csImg);
	if (n != 0) {
		PDSDK_ReleaseDocument(pDoc);
		return NULL;
	}

	IPDF_Page* pPage = pDoc->GetPage(iPage);
	pPage->ParseContent();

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

	pCTM->Release();
	pRender->Release();
	pPage->Release();
	
	pDoc->Close();
	PDSDK_ReleaseDocument(pDoc);
	return pBmp;
}

static void _DrawQuickBtn(Gdiplus::Graphics& g, IPDF_WindowsDevice* pWinDC, const CRect& rcBtn, float border_width,
	Gdiplus::Color clrBorder,
	BOOL bFill, Gdiplus::Color clrFill,
	BOOL bHovering, Gdiplus::Color clrBorderHov, Gdiplus::Color clrFillHov,
	UINT uBmpID, BOOL bBmpHCenter, int nSpace_ImgAndText, const CString& csTitle,
	Gdiplus::Color clrText, const CString& csFont, float fontSize, int style) {

	BOOL bDrawText = rcBtn.Width() >= 114;
	CRect rcTemp = rcBtn;
	if (bHovering) {
		rcTemp.InflateRect(2, 2);

		




		softshadow::Draw(g, rcTemp, softshadow::HoverStyle(16.0f));
		CSkinMgr::DrawRoundRect(g, rcTemp, 32, 1, clrBorderHov, TRUE, clrFillHov);
	}
	else {
		CSkinMgr::DrawRoundRect(g, rcTemp, 32, 1, clrBorder, TRUE, clrFill);
	}
	if (uBmpID > 0) {
		IPDF_DIBitmap* pBmp = CSkinMgr::Get()->GetHomeIcon(uBmpID);
		if (pBmp) {
			const int nIconW = pBmp->GetWidth();
			const int nIconH = pBmp->GetHeight();
			
			const BOOL bDrawTitle = !csTitle.IsEmpty() && bDrawText && !bBmpHCenter;
			int nTextW = 0, nTextH = 0;
			if (bDrawTitle) {
				CSkinMgr::MeasureText(g, csTitle, csFont, fontSize, style, nTextW, nTextH);
			}

			
			
			
			int nGroupW = nIconW + (bDrawTitle ? (nSpace_ImgAndText + nTextW) : 0);
			if (nGroupW > rcBtn.Width()) {
				nGroupW = rcBtn.Width();   
			}
			int left = rcBtn.left + (rcBtn.Width() - nGroupW) / 2;
			const int top = rcBtn.top + (rcBtn.Height() - nIconH) / 2;
			pWinDC->SetDIBits(pBmp, left, top);

			if (bDrawTitle) {
				left += nIconW + nSpace_ImgAndText;
				RectF rcText;
				rcText.X = (Gdiplus::REAL)left;
				rcText.Y = (Gdiplus::REAL)rcBtn.top;
				rcText.Width = (Gdiplus::REAL)max(0, rcBtn.right - left);
				rcText.Height = (Gdiplus::REAL)rcBtn.Height();
				
				CSkinMgr::DrawText(g, csTitle, rcText, FALSE, TRUE, TRUE,
					clrText, csFont, fontSize, style);
			}
		}
	}

}

static void _DrawListModeBtn(Gdiplus::Graphics& g, IPDF_WindowsDevice* pWinDC, CRect& rcBtn, IPDF_DIBitmap* pIcon, float border_width,
	Gdiplus::Color clrBorder, Gdiplus::Color clrFill,const CString& csTitle,
	Gdiplus::Color clrText, 
	const CString& csFont, float fontSize, int style) {

	
	
	int wT = 0, hT = 0;
	CSkinMgr::MeasureText(g, csTitle, csFont, fontSize, style, wT, hT);
	int nBmpW = 0;
	int nSpace = 0;
	
	if (pIcon) {
		nBmpW = pIcon->GetWidth();
		nSpace = 4;
	}
	
	
	
	

	CSkinMgr::DrawRoundRect(g, rcBtn, 28, border_width, clrBorder, TRUE, clrFill);
	
	if (!pIcon) {
		if (!csTitle.IsEmpty()) {
			RectF rcText;
			rcText.X = rcBtn.left;
			rcText.Y = rcBtn.top;
			rcText.Width = rcBtn.Width();
			rcText.Height = rcBtn.Height();
			CSkinMgr::DrawText(g, csTitle, rcText, TRUE, TRUE, TRUE,
				clrText, csFont, fontSize, style);
		}
		return;
	}
	else {
		int left = rcBtn.left + (rcBtn.Width() - (nBmpW + nSpace + wT)) / 2;
		if (pIcon) {
			int top = rcBtn.top + (rcBtn.Height() - pIcon->GetHeight()) / 2;
			pWinDC->SetDIBits(pIcon, left, top);
			left += nBmpW;
			left += nSpace;
		}

		if (!csTitle.IsEmpty()) {
			RectF rcText;
			rcText.X = pIcon ? left : rcBtn.left;
			rcText.Y = rcBtn.top;
			rcText.Width = rcBtn.Width();
			rcText.Height = rcBtn.Height();
			CSkinMgr::DrawText(g, csTitle, rcText, FALSE, TRUE, TRUE,
				clrText, csFont, fontSize, style);
		}
	}

	
	
}

static void _DrawBmpBtn(Gdiplus::Graphics& g, IPDF_WindowsDevice* pWinDC, const CRect& rcBtn, float border_width,
	Gdiplus::Color clrBorder,
	BOOL bFill, Gdiplus::Color clrFill,
	UINT uBmpID) {
	
	
	
	if (bFill) {
		CSkinMgr::DrawRoundRect(g, rcBtn, 6, 0, clrFill, TRUE, clrFill);
	}
	if (uBmpID > 0) {
		IPDF_DIBitmap* pBmp = CSkinMgr::Get()->GetHomeIcon(uBmpID);
		if (pBmp) {
			int left = rcBtn.left + (rcBtn.Width() - pBmp->GetWidth()) / 2;
			int top = rcBtn.top + (rcBtn.Height() - pBmp->GetHeight()) / 2;
			pWinDC->SetDIBits(pBmp, left, top);
		}
	}
}
void CAmdEdt_HomePage::OnPaint()
{
	float xScale = 1.f; float yScale = 1.f;


	CPaintDC dc(this);
	CRect rcClient;
	this->GetClientRect(rcClient);
	
	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(&dc, rcClient.Width(), rcClient.Height());
	CBitmap* pOldBmp = memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);
	memDC.FillSolidRect(rcClient.left, rcClient.top,
		rcClient.Width(), rcClient.Height(), CSkinMgr::Get()->m_clrHomeBg.ToCOLORREF());
	
	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAlias);
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	pWinDC->Attach(memDC.GetSafeHdc());
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	
	
	
	
	
	
	
	
	
	if (!m_rcQuickPanel.IsRectEmpty()) {
		CSkinMgr::DrawRoundRect(g, m_rcQuickPanel, 36, 1, pSkinMgr->m_clrHomeBg, TRUE, pSkinMgr->m_clrHomeBlockBg);
	}
	if (!m_rcFilesPanel.IsRectEmpty()) {
		CSkinMgr::DrawRoundRect(g, m_rcFilesPanel, 36, 1, pSkinMgr->m_clrHomeBg, TRUE, pSkinMgr->m_clrHomeBlockBg);
	}

	





	
	

	
	
	
	
	
	if (!m_rcQuickAccess.IsRectEmpty()) {
		CSkinMgr::DrawText(g, m_csQuickAcc, m_rcQuickAccess.left, m_rcQuickAccess.top,
			pSkinMgr->m_clrText36, pSkinMgr->m_csFontMain, pSkinMgr->m_fHomeBlockTitleFontSize, FontStyleBold);
	}

	if (!m_rcAllFile.IsRectEmpty()) {   
		CSkinMgr::DrawText(g, m_csAllFiles, m_rcAllFile.left, m_rcAllFile.top,
			pSkinMgr->m_clrText36, pSkinMgr->m_csFontMain, pSkinMgr->m_fHomeBlockTitleFontSize, FontStyleBold);
	}

	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	int xOffset = CSkinMgr::ScaleWidth(23);
	int yOffset = CSkinMgr::ScaleWidth(20);
	CRect rcCreateBtn = Item(IDX_CREATE).Rect();

	
	if (Item(IDX_OPEN).IsVisible()) {
		CRect rcOpenBtn = Item(IDX_OPEN).Rect();
		if (Item(IDX_OPEN).IsHovering()) {
			rcOpenBtn.InflateRect(4, 4);
		}
		CSkinMgr::DrawRoundRect(g, rcOpenBtn, 32, 1, pSkinMgr->m_clrBorder116, TRUE, pSkinMgr->m_clrBorder116);
	
		CSkinMgr::DrawText(g, m_csOpenPDF, Item(IDX_OPEN).Rect().left+ xOffset, Item(IDX_OPEN).Rect().top+ yOffset,
			pSkinMgr->m_clrWhiter, pSkinMgr->m_csFontMain, pSkinMgr->m_fHomeBtnTitleFontSize, FontStyleBold);
	
		yOffset = CSkinMgr::ScaleWidth(51);
		Color clrDesc(255 * 0.7f, 255, 255, 255);
		CSkinMgr::DrawText(g, m_csOpenDesc, Item(IDX_OPEN).Rect().left + xOffset, Item(IDX_OPEN).Rect().top + yOffset,
			clrDesc, pSkinMgr->m_csFontMain, pSkinMgr->m_fHomeBtnTitleFontSize4, FontStyleRegular);
		if (m_pBmpOpenImage) {
			
			
			CRgn rgnClip;
			rgnClip.CreateRoundRectRgn(rcOpenBtn.left, rcOpenBtn.top,
				rcOpenBtn.right + 1, rcOpenBtn.bottom + 1, 64, 64);
			memDC.SelectClipRgn(&rgnClip);
			pWinDC->SetDIBits(m_pBmpOpenImage, m_rcOpenBtnImg.left, m_rcOpenBtnImg.top, DIB_BLEND_LIGHTEN);
			memDC.SelectClipRgn(NULL);
		}
	}


	
	if (Item(IDX_CREATE).IsVisible()) {
		if (Item(IDX_CREATE).IsHovering()) {
			rcCreateBtn.InflateRect(4, 4);
			
			softshadow::Draw(g, rcCreateBtn, softshadow::HoverStyle(16.0f));
			CSkinMgr::DrawRoundRect(g, rcCreateBtn, 32, 1,
				pSkinMgr->m_clrQuickBtnBorderHov, TRUE,
				pSkinMgr->m_clrQuickBtnFillHov);
		}
		else {
			CSkinMgr::DrawRoundRect(g, rcCreateBtn, 32, 1, pSkinMgr->m_clrQuickBtnBorderNormal, TRUE, pSkinMgr->m_clrQuickBtnFillNormal);
		}

		
		xOffset = CSkinMgr::ScaleWidth(23);
		yOffset = CSkinMgr::ScaleWidth(20);
		CSkinMgr::DrawText(g, m_csCreatePDF, Item(IDX_CREATE).Rect().left + xOffset, Item(IDX_CREATE).Rect().top + yOffset,
			pSkinMgr->m_clrText61, pSkinMgr->m_csFontMain, pSkinMgr->m_fHomeBtnTitleFontSize2, FontStyleBold);
		
		yOffset = CSkinMgr::ScaleWidth(51);
		CSkinMgr::DrawText(g, m_csCreateDesc, Item(IDX_CREATE).Rect().left + xOffset, Item(IDX_CREATE).Rect().top + yOffset,
			pSkinMgr->m_clrText61_2, pSkinMgr->m_csFontMain, pSkinMgr->m_fHomeBtnTitleFontSize4, FontStyleRegular);
		
		if (m_pBmpCreateImage) {
			CRect rc = m_rcCreateBtnImg;
			CSkinMgr::DrawRoundRect(g, rc, 8, 1, pSkinMgr->m_clrFill181, TRUE, pSkinMgr->m_clrFill181);
			int left = rc.left + (rc.Width() - m_pBmpCreateImage->GetWidth()) / 2;
			int top = rc.top + (rc.Height() - m_pBmpCreateImage->GetHeight()) / 2;
			pWinDC->SetDIBits(m_pBmpCreateImage, left, top, DIB_BLEND_NORMAL);
		}
	}   


	


	CRect* pRects[7] = { &Item(IDX_QUICK_EDIT).Rect(), &Item(IDX_QUICK_MERGE).Rect(), &Item(IDX_QUICK_SPLIT).Rect(), &Item(IDX_QUICK_CONVERT).Rect(),
		&Item(IDX_QUICK_COMPRESS).Rect(), &Item(IDX_QUICK_FAPIAO).Rect(), &Item(IDX_QUICK_PHOTOBOOK).Rect() };
	BOOL Hovs[7] = {Item(IDX_QUICK_EDIT).IsHovering(), Item(IDX_QUICK_MERGE).IsHovering(), Item(IDX_QUICK_SPLIT).IsHovering(),
	Item(IDX_QUICK_CONVERT).IsHovering(), Item(IDX_QUICK_COMPRESS).IsHovering(), Item(IDX_QUICK_FAPIAO).IsHovering(), Item(IDX_QUICK_PHOTOBOOK).IsHovering() };
	
	
	
	
	
	
	UINT uBmpIDs[7] = { ICON_HOME_QBTN_EDIT,ICON_HOME_QBTN_COMBIN,ICON_HOME_QBTN_SPLIT,ICON_HOME_QBTN_CONV,
		ICON_HOME_QBTN_COMPRESS, ICON_HOME_QBTN_FAPIAO, ICON_HOME_QBTN_MORE };
	CStringArray arrTitles;
	
	arrTitles.Add(Item(IDX_QUICK_EDIT).Text());
	arrTitles.Add(Item(IDX_QUICK_MERGE).Text());
	arrTitles.Add(Item(IDX_QUICK_SPLIT).Text());
	arrTitles.Add(Item(IDX_QUICK_CONVERT).Text());
	arrTitles.Add(Item(IDX_QUICK_COMPRESS).Text());
	arrTitles.Add(Item(IDX_QUICK_FAPIAO).Text());
	arrTitles.Add(Item(IDX_QUICK_PHOTOBOOK).Text());
	rcCreateBtn.InflateRect(4, 4);
	int nBtns = sizeof(pRects) / sizeof(CRect*);
	for (int i = 0; i < nBtns; i++) {
	
		
		
		
		if (pRects[i]->IsRectEmpty()) {
			continue;
		}
		CString cs = arrTitles[i];
		_DrawQuickBtn(g, pWinDC, *pRects[i], 1, pSkinMgr->m_clrQuickBtnBorderNormal,
			TRUE, pSkinMgr->m_clrQuickBtnFillNormal,
			Hovs[i], pSkinMgr->m_clrQuickBtnBorderHov, pSkinMgr->m_clrQuickBtnFillHov,
			uBmpIDs[i], FALSE, pSkinMgr->m_nQuikToolIconTextSpace, cs,
			pSkinMgr->m_clrText36, 
			pSkinMgr->m_csFontMain, pSkinMgr->m_fHomeBtnTitleFontSize4, FontStyleBold);
	}

	

	
	
	
	
	
	
	
	
	
	
	CRect rcTabs[3] = { Item(IDX_TAB_RECENT).Rect(), Item(IDX_TAB_STARRED).Rect(), Item(IDX_TAB_CLOUD).Rect() };
	CRect* pRects2[3] = { &rcTabs[0], &rcTabs[1], &rcTabs[2] };
	BOOL Hovs2[3] = { Item(IDX_TAB_RECENT).IsHovering(), Item(IDX_TAB_STARRED).IsHovering(), Item(IDX_TAB_CLOUD).IsHovering() };
	BOOL Sels2[3] = { Item(IDX_TAB_RECENT).IsSel(), Item(IDX_TAB_STARRED).IsSel(), Item(IDX_TAB_CLOUD).IsSel() };
	CStringArray arrTitles2;
	
	arrTitles2.Add(Item(IDX_TAB_RECENT).Text());
	arrTitles2.Add(Item(IDX_TAB_STARRED).Text());
	arrTitles2.Add(Item(IDX_TAB_CLOUD).Text());
	
	nBtns = sizeof(pRects2) / sizeof(CRect*);
	for (int i = 0; i < nBtns; i++) {
	
		
		
		
		
		
		
		
		
		
		
		if (pRects2[i]->IsRectEmpty()) {
			continue;
		}
		CString cs = arrTitles2[i];
		Gdiplus::Color clrBorder = (Hovs2[i] || Sels2[i])? pSkinMgr->m_clrListModeBorderHover : pSkinMgr->m_clrListModeBorderNormal;
		Gdiplus::Color clrFill = (Hovs2[i] || Sels2[i]) ? pSkinMgr->m_clrListModeFillHover : pSkinMgr->m_clrListModeFillNormal;
		Gdiplus::Color clrText = (Hovs2[i] || Sels2[i]) ? pSkinMgr->m_clrListModeTextHover : pSkinMgr->m_clrText36;
		IPDF_DIBitmap* pIcon = NULL;
		if (i == 1) {
			pIcon = pSkinMgr->GetHomeIcon(Item(IDX_TAB_STARRED).IsSel() ? ICON_HOME_FL_STAR_HOV : ICON_HOME_FL_STAR);
		}
		else if (i == 2) {
			pIcon = pSkinMgr->GetHomeIcon(Item(IDX_TAB_CLOUD).IsSel() ? ICON_HOME_FL_CLOUD_HOV : ICON_HOME_FL_CLOUD);
		}
		int nOldWidth = pRects2[i]->Width();
		_DrawListModeBtn(g, pWinDC, *pRects2[i], pIcon, 2, clrBorder,clrFill, cs,
			clrText, pSkinMgr->m_csFontMain, pSkinMgr->m_fHomeBtnTitleFontSize4, FontStyleRegular);
		
		int dx = pRects2[i]->Width() - nOldWidth;
		if (dx > 0) {
			for (int j = i + 1; j < nBtns; j++) {
				pRects2[j]->OffsetRect(dx, 0);
			}
		}
	}
	

	CRect* pRects3[4] = { &Item(IDX_LIST_REFRESH).Rect(), &Item(IDX_LIST_ITEM_MODE).Rect(), &Item(IDX_LIST_ICON_MODE).Rect(),&Item(IDX_LIST_CLEAR).Rect() };
	BOOL Hovs3[4] = { Item(IDX_LIST_REFRESH).IsHovering(), Item(IDX_LIST_ITEM_MODE).IsHovering(), Item(IDX_LIST_ICON_MODE).IsHovering(), Item(IDX_LIST_CLEAR).IsHovering() };
	BOOL Sels3[4] = { Item(IDX_LIST_REFRESH).IsSel(), Item(IDX_LIST_ITEM_MODE).IsSel(), Item(IDX_LIST_ICON_MODE).IsSel(),Item(IDX_LIST_CLEAR).IsSel() };
	UINT uBmpIDs3[4] = { ICON_HOME_FL_REFRESH,ICON_HOME_FL_LISTMODE,ICON_HOME_FL_ICONMODE,ICON_HOME_FL_CLEAR };
	nBtns = sizeof(pRects3) / sizeof(CRect*);
	for (int i = 0; i < nBtns; i++) {
	
		
		if (pRects3[i]->IsRectEmpty()) {
			continue;
		}
		
		Gdiplus::Color clrAccent = pSkinMgr->m_clrAccent;
		Gdiplus::Color clrTint(31, clrAccent.GetR(), clrAccent.GetG(), clrAccent.GetB());
		BOOL bActive3 = Hovs3[i] || Sels3[i];
		_DrawBmpBtn(g, pWinDC, *pRects3[i], 0, clrTint, bActive3, clrTint,
			uBmpIDs3[i]);
	}


	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);

	pWinDC->Release();
	if (pOldBmp) {
		memDC.SelectObject(pOldBmp);
	}
	memBmp.DeleteObject();
	memDC.DeleteDC();
}
struct _HomeGroupBtn {
	int uCmdID;
	int uTitleID;
	UINT uTipID;
	LPCWSTR pszIcon;
};

static _HomeGroupBtn g_FileGroup[] = { {ID_FILE_OPEN, IDS_HOMEPAGE_SELECTFILE, 0, L"HomeTools\\OpenArrow.pdf"} };
static _HomeGroupBtn g_ToolGroup[] = { 
	{ID_HOMEPAGE_EDITPDF, IDS_HOMEPAGE_EDITPDF, IDS_HOMEPAGE_EDITPDF_TIP, L"HomeTools\\Edit.pdf"},
	{ID_HOMEPAGE_CREATEPDF, IDS_HOMEPAGE_CREATEPDF, IDS_HOMEPAGE_CREATEPDF_TIP, L"HomeTools\\CreatePDF.pdf"},
	{ID_HOMEPAGE_TOWORD, IDS_HOMEPAGE_CONVERT, IDS_HOMEPAGE_CONVERT_TIP, L"HomeTools\\CovertWord.pdf"},
	{ID_HOMEPAGE_COMBINPDF, IDS_HOMEPAGE_COMBINPDF, IDS_HOMEPAGE_COMBINPDF_TIP, L"HomeTools\\CombinPDF.pdf"},
	{ID_HOMEPAGE_SPLITPDF, IDS_HOMEPAGE_SPLITPDF, IDS_HOMEPAGE_SPLITPDF_TIP, L"HomeTools\\SplitPDF.pdf"},
	{ID_HOMEPAGE_COMPRESS, IDS_MBTN_TOOL_COMPRESS, IDS_TIP_MBTN_TOOLS_COMPRESS, L"HomeTools\\CmprsBig.pdf"}
};

void CAmdEdt_HomePage::UpdateRecentList()
{
	if (m_pRecentListWnd) {
		m_pRecentListWnd->LoadFileList(TRUE);
	}
}

int CAmdEdt_HomePage::OnCreate(LPCREATESTRUCT lpCreateStruct)
{

	
	InitBtnsFromSkinMgr();


	if (!m_TipCtrl.GetSafeHwnd()) {
		EnableToolTips(TRUE);
		m_TipCtrl.Create(this);
		m_TipCtrl.Activate(TRUE);
	}
	float xScale = 1.f; float yScale = 1.f;
	
	theApp.GetScreenZoomFactor(xScale, yScale);
	
	{
		m_pBmpOpenImage = CSkinMgr::LoadPDFPage(IDR_PDF_HOME_OPENBTN_IMG, 0, 120, 106);
	}
	{
		m_pBmpCreateImage = CSkinMgr::LoadPDFPage(IDR_PDF_TITLEBAR, 1, 32, 32);
	}
	{
		CSkinMgr::Get()->LoadHomeIcons();
	}
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	
	
	
	
	
	
	CRect rcList(m_nListLeft, m_nListTop,
		m_nListLeft + m_nListItemWidth, m_nListTop + pSkinMgr->m_nListItemHeight);
	m_pRecentListWnd = new CAmdEdt_FileListWnd;
	m_pRecentListWnd->SetRoundConer(16);
	{
		m_pRecentListWnd->Create(NULL, NULL, WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN, rcList, this, 0);
	}
	Item(IDX_LIST_ITEM_MODE).SetSel(TRUE);

	
	m_csQuickAcc = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_HOMEPAGE_QUICKACESS);
	m_csAllFiles = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_HOMEPAGE_ALLFILES);

	m_csOpenPDF = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_HOMEPAGE_OPENPDF);
	m_csOpenDesc = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_HOMEPAGE_OPENPDF_DESC);
	m_csCreatePDF = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_HOMEPAGE_CREATEPDF);;
	m_csCreateDesc = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_HOMEPAGE_CREATPDF_DESC);

	
	
	
	
	Item(IDX_QUICK_EDIT).SetText(CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_HOMEPAGE_EDITPDF));
	Item(IDX_QUICK_MERGE).SetText(CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_HOMEPAGE_COMBINPDF));
	Item(IDX_QUICK_SPLIT).SetText(CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_HOMEPAGE_SPLITPDF));
	Item(IDX_QUICK_CONVERT).SetText(CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_HOMEPAGE_CONVERT));
	Item(IDX_QUICK_COMPRESS).SetText(CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_MBTN_TOOL_COMPRESS));
	Item(IDX_QUICK_PHOTOBOOK).SetText(CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PHOTOBOOK));
	
	
	
	
	Item(IDX_QUICK_FAPIAO).SetText(CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_HOMEPAGE_FAPIAO));
	if (!Item(IDX_QUICK_FAPIAO).HasText()) {
		Item(IDX_QUICK_FAPIAO).SetText(L"发票助手");
	}

	Item(IDX_TAB_RECENT).SetText(CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_RECENTLIST_TITLE));
	Item(IDX_TAB_STARRED).SetText(CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_HOMEPAGE_STARREDFILES));
	Item(IDX_TAB_CLOUD).SetText(CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_HOMEPAGE_CLOUDFILES));
	m_csSearch = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_TIP_NAVBTN_SEARCH);
	return 0;

}

void CAmdEdt_HomePage::OffsetWidgets(int dx, int dy)
{
	
	
	
	
	
	CRect* rects[] = { &m_rcQuickAccess, &m_rcAllFile, &m_rcOpenBtnImg, &m_rcCreateBtnImg };
	for (int i = 0; i < sizeof(rects) / sizeof(CRect*); i++) {
		rects[i]->OffsetRect(dx, dy);
	}
	for (int i = 0; i < HOME_ITEM_COUNT; i++) {
		
		if (Item(i).IsVisible()) {
			Item(i).Rect().OffsetRect(dx, dy);
		}
	}
}
void CAmdEdt_HomePage::ShringkWidgets()
{
	
	
	
	
	
	
	
	
	CRect rcClient;
	GetClientRect(rcClient);

	
	
	
	
	if (rcClient.IsRectEmpty()) {
		return;
	}

	InitBtnsFromSkinMgr();   

	if (IsHomePartHidden(_T("HOME_FILE_LIST"))) {
		return;   
	}

	CRect rcList(m_nListLeft, m_nListTop,
	             m_nListLeft + m_nListItemWidth, rcClient.bottom);
	m_pRecentListWnd->MoveWindow(rcList);
	if (m_pStarredWnd) {
		m_pStarredWnd->MoveWindow(rcList);
	}
	if (m_pCloudWnd) {
		m_pCloudWnd->MoveWindow(rcList);
	}
}

void CAmdEdt_HomePage::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);
	if (cx == 0 || cy == 0)
		return;

	
	
	
	
	
	
	
	
	
	
	
	
	
	ShringkWidgets();
}
CAmdEdt_TitleBtn* CAmdEdt_HomePage::HitTestBtns(const CPoint& point)
{
	
	return NULL;
}
void CAmdEdt_HomePage::OnLButtonDown(UINT nFlags, CPoint point)
{
	m_ptLBtnDown = point;
	CWnd::OnLButtonDown(nFlags, point);
}
void CAmdEdt_HomePage::OnBtnOpenFile()
{
	
	CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();
	if (pMFrm) {
		pMFrm->SendMessage(WM_COMMAND, ID_FILE_OPEN);
		
	}
	
}


void CAmdEdt_HomePage::OnLButtonUp(UINT nFlags, CPoint point)
{
	
	
	
	
	
	
	
	
	
	for (int i = 0; i < HOME_ITEM_COUNT; i++)
	{
		const CHomeItem& it = Item(i);
		if (!it.IsVisible())
		{
			continue;   
		}
		if (!it.Rect().PtInRect(point) || !it.Rect().PtInRect(m_ptLBtnDown))
		{
			continue;
		}

		if (it.HasCmdID())
		{
			OnTools(it.CmdID());
			break;
		}

		
		
		
		CAmdEdt_FileListWnd* pCurList = GetCurrentListWnd();
		switch (i)
		{
		case IDX_QUICK_PHOTOBOOK:
			OnShowPhotoBook();
			break;

		case IDX_TAB_RECENT:
			OnShowRecentFiles();
			break;
		case IDX_TAB_STARRED:
			OnShowStarredFiles();
			break;
		case IDX_TAB_CLOUD:
			OnShowCloudFiles();
			break;

		case IDX_LIST_REFRESH:
			if (pCurList)
				pCurList->OnBtnRefresh();
			break;

		case IDX_LIST_ITEM_MODE:
			if (!Item(IDX_LIST_ITEM_MODE).IsSel()) {
				CAmdEdt_FileListWnd* pWnds[3] = { m_pRecentListWnd,m_pStarredWnd,m_pCloudWnd };
				int n = sizeof(pWnds) / sizeof(CAmdEdt_FileListWnd*);
				for (int i = 0; i < n; i++) {
					if (pWnds[i]) {
						pWnds[i]->OnBtnListMode();
					}
				}
				Item(IDX_LIST_ITEM_MODE).SetSel(TRUE);
				Item(IDX_LIST_ICON_MODE).SetSel(FALSE);
				CRect rcInv;
				rcInv.UnionRect(Item(IDX_LIST_ITEM_MODE).Rect(), Item(IDX_LIST_ICON_MODE).Rect());
				InvalidateRect(rcInv);
			}
			break;

		case IDX_LIST_ICON_MODE:
			if (!Item(IDX_LIST_ICON_MODE).IsSel()) {
				CAmdEdt_FileListWnd* pWnds[3] = { m_pRecentListWnd,m_pStarredWnd,m_pCloudWnd };
				int n = sizeof(pWnds) / sizeof(CAmdEdt_FileListWnd*);
				for (int i = 0; i < n; i++) {
					if (pWnds[i]) {
						pWnds[i]->OnBtnIconMode();
					}
				}
				Item(IDX_LIST_ITEM_MODE).SetSel(FALSE);
				Item(IDX_LIST_ICON_MODE).SetSel(TRUE);
				CRect rcInv;
				rcInv.UnionRect(Item(IDX_LIST_ITEM_MODE).Rect(), Item(IDX_LIST_ICON_MODE).Rect());
				InvalidateRect(rcInv);
			}
			break;

		case IDX_LIST_CLEAR:
			if (pCurList)
				pCurList->OnBtnClear();
			break;

		default:
			break;
		}
		break;   
	}
	m_ptLBtnDown = CPoint(-1, -1);
	CWnd::OnLButtonUp(nFlags, point);
}
CAmdEdt_FileListWnd* CAmdEdt_HomePage::GetCurrentListWnd()
{
	CAmdEdt_FileListWnd* pWnds[3] = { m_pRecentListWnd,m_pStarredWnd,m_pCloudWnd };
	int n = sizeof(pWnds) / sizeof(CAmdEdt_FileListWnd*);
	for (int i = 0; i < n; i++) {
		if (pWnds[i]&&pWnds[i]->IsWindowVisible()) {
			return pWnds[i];
		}
	}
	return NULL;
}

void CAmdEdt_HomePage::OnMouseMove(UINT nFlags, CPoint point)
{
	CWnd::OnMouseMove(nFlags, point);

	::SetCursor(::LoadCursor(NULL, IDC_ARROW));
	if (0 == (CBS_TRACKING & m_uStatus))
	{
		TRACKMOUSEEVENT tme;
		tme.cbSize = sizeof(tme);
		tme.hwndTrack = m_hWnd;
		tme.dwFlags = TME_LEAVE | TME_HOVER;
		tme.dwHoverTime = 1;
		if (_TrackMouseEvent(&tme))
		{
			m_uStatus |= CBS_TRACKING;
		}
		else
		{
			m_uStatus &= (~CBS_TRACKING);
		}
	}
	BOOL bOldOver = Item(IDX_OPEN).IsHovering();
	Item(IDX_OPEN).SetHovering(Item(IDX_OPEN).Rect().PtInRect(point));
	if (bOldOver != Item(IDX_OPEN).IsHovering()) {
		CRect rc = Item(IDX_OPEN).Rect();
		rc.InflateRect(8, 8);
		InvalidateRect(rc);
	}

	bOldOver = Item(IDX_CREATE).IsHovering();
	Item(IDX_CREATE).SetHovering(Item(IDX_CREATE).Rect().PtInRect(point));
	if (bOldOver != Item(IDX_CREATE).IsHovering()) {
		CRect rc = Item(IDX_CREATE).Rect();
		rc.InflateRect(8, 8);
		InvalidateRect(rc);
	}

	
	
	
	
	
	
	
	
	
	
	
	
	
	{
		static const struct { int iFirst; int iLast; } kHoverRanges[] = {
			{ IDX_QUICK_FIRST,  IDX_QUICK_LAST  },
			{ IDX_TAB_RECENT,   IDX_TAB_CLOUD   },
			{ IDX_LIST_REFRESH, IDX_LIST_CLEAR  },
		};
		for (int r = 0; r < _countof(kHoverRanges); r++) {
			for (int i = kHoverRanges[r].iFirst; i <= kHoverRanges[r].iLast; i++) {
				CHomeItem& it = Item(i);
				const BOOL bOldOver = it.IsHovering();
				const BOOL bNowOver = it.Rect().PtInRect(point);
				it.SetHovering(bNowOver);
				if (bOldOver != bNowOver) {
					CRect rc = it.Rect();
					rc.InflateRect(8, 8);
					InvalidateRect(rc);
					break;
				}
			}
		}
	}

}
void CAmdEdt_HomePage::OnRButtonDown(UINT nFlags, CPoint point)
{
	CWnd::OnRButtonDown(nFlags, point);
}
void CAmdEdt_HomePage::OnRButtonUp(UINT nFlags, CPoint point)
{
	
	
	
	
	
	
	CPoint ptScreen = point;
	ClientToScreen(&ptScreen);

	CMenu menu;
	if (!menu.CreatePopupMenu())
	{
		CWnd::OnRButtonUp(nFlags, point);
		return;
	}
	
	menu.AppendMenu(MF_STRING, (UINT_PTR)ID_HOMEPAGE_BATCHPRINT_TEMP,
	                CAmdBatchPrint::Text(IDS_BATCHPRINT_MENU, L"Batch Print (multi-file)..."));

	
	
	
	
	
	
	CAmdEdt_PluginRegistry& reg = CAmdEdt_PluginRegistry::Get();
	const int nPluginItems = reg.Count(AMDP_SURFACE_HOME_MENU);
	if (nPluginItems > 0)
	{
		menu.AppendMenu(MF_SEPARATOR);
		for (int i = 0; i < nPluginItems; ++i)
		{
			AmdPluginItem item;
			if (reg.GetItem(AMDP_SURFACE_HOME_MENU, i, &item))
			{
				
				menu.AppendMenu(MF_STRING,
					(UINT_PTR)reg.GetCmdId(AMDP_SURFACE_HOME_MENU, i), item.title);
			}
		}
	}

	
	
	
	
	amdui::AppendPluginMenuItems(menu, AMDUI_CTX_HOME);

	const UINT uCmd = (UINT)menu.TrackPopupMenu(
		TPM_LEFTALIGN | TPM_RIGHTBUTTON | TPM_RETURNCMD, ptScreen.x, ptScreen.y, this);
	menu.DestroyMenu();

	if (uCmd != 0)
	{
		
		
		if (!amdui::InvokeMenuById(uCmd))
		{
			
			
			SendMessage(WM_COMMAND, (WPARAM)uCmd, 0);
		}
	}

	CWnd::OnRButtonUp(nFlags, point);
}



void CAmdEdt_HomePage::OnBatchPrintTemp()
{
	CStringArray arrProblems;
	
	
	CAmdBatchPrint::PickFilesAndRun(AfxGetMainWnd(), arrProblems);
}





void CAmdEdt_HomePage::OnPluginCmd(UINT nID)
{
	
	
	CAmdEdt_PluginRegistry::Get().Dispatch(nID, AMDP_SURFACE_HOME_MENU);
}
LRESULT CAmdEdt_HomePage::OnMouseLeave(WPARAM wParam, LPARAM lParam)
{
	m_uStatus &= (~CBS_OVER);
	m_uStatus &= (~CBS_TRACKING);




	return 0;
}
LRESULT CAmdEdt_HomePage::OnThemeChanged(WPARAM , LPARAM )
{
	
	
	
	if (m_pRecentListWnd) m_pRecentListWnd->Invalidate();
	if (m_pStarredWnd) m_pStarredWnd->Invalidate();
	if (m_pCloudWnd) m_pCloudWnd->Invalidate();
	Invalidate();
	UpdateWindow();
	return 0;
}
void CAmdEdt_HomePage::OnDestroy()
{
	CWnd::OnDestroy();
	
	if (m_TipCtrl.GetSafeHwnd()) {
		m_TipCtrl.DestroyWindow();
	}
	if (m_pRecentListWnd) {
		m_pRecentListWnd->DestroyWindow();
		delete m_pRecentListWnd;
	}
	if (m_pStarredWnd) {
		m_pStarredWnd->DestroyWindow();
		delete m_pStarredWnd;
	}
	if (m_pCloudWnd) {
		m_pCloudWnd->DestroyWindow();
		delete m_pCloudWnd;
	}
	
}

void CAmdEdt_HomePage::OnShowRecentFiles()
{
	if (m_pRecentListWnd) {
		if (m_pRecentListWnd->IsWindowVisible()) {
			return;
		}
		m_pRecentListWnd->ShowWindow(SW_SHOW);
		
	}
	if (m_pStarredWnd) {
		m_pStarredWnd->ShowWindow(SW_HIDE);
	}
	if (m_pCloudWnd) {
		m_pCloudWnd->ShowWindow(SW_HIDE);
	}
	Item(IDX_TAB_RECENT).SetSel(TRUE);
	Item(IDX_TAB_STARRED).SetSel(FALSE);
	Item(IDX_TAB_CLOUD).SetSel(FALSE);
	CRect rcInv;
	rcInv.UnionRect(Item(IDX_TAB_RECENT).Rect(), Item(IDX_TAB_CLOUD).Rect());
	rcInv.InflateRect(2, 2);
	InvalidateRect(rcInv);
}
void CAmdEdt_HomePage::OnShowStarredFiles()
{
	if (m_pStarredWnd && m_pStarredWnd->IsWindowVisible()) {
		return;
	}
	CRect rcList;
	if (m_pRecentListWnd) {
		m_pRecentListWnd->ShowWindow(SW_HIDE);
		m_pRecentListWnd->GetWindowRect(&rcList);
		ScreenToClient(&rcList);
	}
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	if (!m_pStarredWnd) {
		if (rcList.IsRectEmpty()) {
			CRect rcClient;
			GetClientRect(&rcClient);
			CRect rc(m_nListLeft, m_nListTop,
				m_nListLeft + m_nListItemWidth, rcClient.bottom);
			rcList = rc;
		}
		
		m_pStarredWnd = new CAmdEdt_StarFileWnd;
		m_pStarredWnd->Create(NULL, NULL, WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN, rcList, this, 0);
		
	}
	else {
		
	}


	if (Item(IDX_LIST_ITEM_MODE).IsSel()) {
		m_pStarredWnd->OnBtnListMode();
	}
	else {
		m_pStarredWnd->OnBtnIconMode();
	}

	m_pStarredWnd->ShowWindow(SW_SHOW);

	if (m_pCloudWnd) {
		m_pCloudWnd->ShowWindow(SW_HIDE);
	}
	Item(IDX_TAB_RECENT).SetSel(FALSE);
	Item(IDX_TAB_STARRED).SetSel(TRUE);
	Item(IDX_TAB_CLOUD).SetSel(FALSE);
	CRect rcInv;
	rcInv.UnionRect(Item(IDX_TAB_RECENT).Rect(), Item(IDX_TAB_CLOUD).Rect());
	rcInv.InflateRect(2, 2);
	InvalidateRect(rcInv);
}
void CAmdEdt_HomePage::OnShowCloudFiles()
{
	if (m_pCloudWnd && m_pCloudWnd->IsWindowVisible()) {
		return;
	}
	if (!theApp.IsLogin()) {
		theApp.DoLogin();
	}
	if (!theApp.IsLogin()) {
		return;
	}
	CRect rcList;
	if (m_pRecentListWnd) {
		m_pRecentListWnd->ShowWindow(SW_HIDE);
		m_pRecentListWnd->GetWindowRect(&rcList);
		ScreenToClient(&rcList);
	}
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	if (m_pStarredWnd) {
		m_pStarredWnd->ShowWindow(SW_HIDE);
	}
	if (!m_pCloudWnd) {
		if (rcList.IsRectEmpty()) {
			CRect rcClient;
			GetClientRect(&rcClient);
			CRect rc(m_nListLeft, m_nListTop,
				m_nListLeft + m_nListItemWidth, rcClient.bottom);
			rcList = rc;
		}
		m_pCloudWnd = new CAmdEdt_CloudFileList;
		m_pCloudWnd->Create(NULL, NULL, WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN, rcList, this, 0);
		
	}
	else {
		
	}
	if (Item(IDX_LIST_ITEM_MODE).IsSel()) {
		m_pCloudWnd->OnBtnListMode();
	}
	else {
		m_pCloudWnd->OnBtnIconMode();
	}
	m_pCloudWnd->ShowWindow(SW_SHOW);

	Item(IDX_TAB_RECENT).SetSel(FALSE);
	Item(IDX_TAB_STARRED).SetSel(FALSE);
	Item(IDX_TAB_CLOUD).SetSel(TRUE);
	CRect rcInv;
	rcInv.UnionRect(Item(IDX_TAB_RECENT).Rect(), Item(IDX_TAB_CLOUD).Rect());
	rcInv.InflateRect(2, 2);
	InvalidateRect(rcInv);

}
void CAmdEdt_HomePage::OnShowClassicFiles()
{


}


void CAmdEdt_HomePage::OnShowWindow(BOOL bShow, UINT nStatus)
{
	CWnd::OnShowWindow(bShow, nStatus);




}


void CAmdEdt_HomePage::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	

	CWnd::OnKeyDown(nChar, nRepCnt, nFlags);
}
