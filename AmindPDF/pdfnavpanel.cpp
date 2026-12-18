#include "pch.h"

#include "pdfnavpanel.h"
#include "showview.h"
#include "pdfview.h"
#include "rightpanel.h"
#include "navviews/pagethumbview.h"
#include "navviews/catalogview.h"
#include "navviews/bookmarkview.h"
#include "navviews/annotlistview.h"
#include "navviews/layerview.h"
#include "navviews/attachmentview.h"
#include "navviews/searchview.h"
#include "MainFrm.h"

#include "framework.h"


#ifndef SHARED_HANDLERS
#include "AmindPDF.h"
#endif

#include "AmindPDFDoc.h"
#include "titlebar/mainfrm_titlebtns.h"

#include "AuthCpp/CUiConfigState.h"

#include "Amd_Language.h"
#include "Resource.h"
#include "Amd_Register.h"
#include "ui_style.h"
#include "SkinMgr/SkinMgr.h"

#include "Plugin/plugin_registry.h"
#include "Plugin/plugin_ids.h"
#include "Plugin/plugin_loader.h"      
#include "../pluginsdk/amdplugin.h"

struct _NavBtn {
	int uCmdID;
	UINT uTitleID;
	UINT uTipID;
	UINT uBmpID;
	UINT uBmpSelID;
};
static _NavBtn g_NavBtns[] = {
	{ID_NAVBTN_PAGES, IDS_TITLE_NAV_PAGES, IDS_TIP_NAVBTN_PAGES, ICON_NAVBAR_THUMBNAIL,ICON_NAVBAR_THUMBNAIL_SELECTED},
	{ID_NAVBTN_CATALOG, IDS_TITLE_NAV_CATALOG, IDS_TIP_NAVBTN_CATALOG, ICON_NAVBAR_BOOKMARK,ICON_NAVBAR_BOOKMARK_SELECTED},
	{ID_NAVBTN_ANNOTS, IDS_TITLE_NAV_ANNOTS, IDS_TIP_NAVBTN_ANNOTS, ICON_NAVBAR_COMMENT,ICON_NAVBAR_COMMENT_SELECTED},
	{ID_NAVBTN_ATTACHMENT, IDS_TIP_NAVBTN_ATTACHMENT, IDS_TIP_NAVBTN_ATTACHMENT, ICON_NAVBAR_ATTACHMENT,ICON_NAVBAR_ATTACHMENT_SELECTED},
	{ID_NAVBTN_SEARCH, IDS_TIP_NAVBTN_SEARCH, IDS_TIP_NAVBTN_SEARCH, ICON_NAVBAR_SEARCH,ICON_NAVBAR_SEARCH_SELECTED},
	{ID_NAVBTN_LAYER, IDS_TITLE_NAVBTN_LAYER, IDS_TIP_NAVBTN_LAYER, ICON_NAVBAR_LAYER,ICON_NAVBAR_LAYER_SELECTED}
};

void CAmdEdt_NavTitleBtn::CalcSize(int& width, int& height, BOOL bShowTilte)
{
	if (m_pBmp == NULL)
	{
		width = 0;
		height = 0;
		return;
	}

	width = m_pBmp->GetWidth() + 2 * m_nMarginH;
	height = m_pBmp->GetHeight() + 2 * m_nMarginV;
}



CAmdEdt_NavTitleGroup::CAmdEdt_NavTitleGroup(CWnd* pParent, BOOL bVert) : CAmdEdt_ToolBtnGroup(pParent, bVert)
{
	m_bDrawBorder = TRUE;
	m_clrSelBK = RGB(255, 255, 255);
	m_clrHoverBK = RGB(255, 255, 255);
}
void CAmdEdt_NavTitleGroup::SetBkClr(COLORREF clrSelBk, COLORREF crlHoverBk)
{
	m_clrSelBK = clrSelBk;
	m_clrHoverBK = crlHoverBk;
}


static void _FillBtnBK(CDC* pDC, const CRect& rcBtn, int nRoundCorner, COLORREF clrFill) {
	if (0 == nRoundCorner) {
		pDC->FillSolidRect(rcBtn, clrFill);
	}
	else if (1 == nRoundCorner) {
		CRect rcLeft = rcBtn;
		rcLeft.right = rcBtn.left + rcBtn.Width() / 2;
		CRect rcRight = rcBtn;
		rcRight.left = rcLeft.right - 8;

		CRgn     rgnRound;                       
		CBrush   brFill;
		brFill.CreateSolidBrush(clrFill);
		rgnRound.CreateRoundRectRgn(rcLeft.left, rcLeft.top, rcLeft.right, rcLeft.bottom + 1, 8, 8);  
		pDC->FillRgn(&rgnRound, &brFill);
		brFill.DeleteObject();
		rgnRound.DeleteObject();

		rcRight.right += 1;
		pDC->FillSolidRect(rcRight, clrFill);

	}
	else if (2 == nRoundCorner) {
		CRect rcLeft = rcBtn;
		rcLeft.right = rcBtn.left + rcBtn.Width() / 2;
		CRect rcRight = rcBtn;
		rcRight.left = rcLeft.right;

		CRgn     rgnRound;                       
		CBrush   brFill;
		brFill.CreateSolidBrush(clrFill);
		rgnRound.CreateRoundRectRgn(rcRight.left, rcRight.top, rcRight.right + 1, rcRight.bottom + 1, 8, 8);  
		pDC->FillRgn(&rgnRound, &brFill);
		brFill.DeleteObject();
		rgnRound.DeleteObject();

		rcLeft.right += 8;
		pDC->FillSolidRect(rcLeft, clrFill);


	}
	else if (3 == nRoundCorner) {
		CRgn     rgnRound;                       
		CBrush   brFill;
		brFill.CreateSolidBrush(clrFill);
		rgnRound.CreateRoundRectRgn(rcBtn.left, rcBtn.top, rcBtn.right + 1, rcBtn.bottom, 8, 8);  
		pDC->FillRgn(&rgnRound, &brFill);
		brFill.DeleteObject();
		rgnRound.DeleteObject();

	}

}
static void _DrawRoundRect(Gdiplus::Graphics&  g, const CRect& rc, Color clrBorder)
{
	Rect rect(rc.left, rc.top, rc.Width(), rc.Height());
	int cRadius = 5;  

	
	GraphicsPath myPath;
	myPath.StartFigure();

	myPath.AddArc(Rect(Point(rect.X, rect.Y), Size(2 * cRadius, 2 * cRadius)), 180, 90);
	myPath.AddLine(Point(rect.X + cRadius, rect.Y), Point(rect.X + rect.Width - cRadius, rect.Y));
	myPath.AddArc(Rect(Point(rect.X + rect.Width - 2 * cRadius, rect.Y), Size(2 * cRadius, 2 * cRadius)), 270, 90);
	myPath.AddLine(Point(rect.X + rect.Width, rect.Y + cRadius), Point(rect.X + rect.Width, rect.Y + rect.Height - cRadius));
	myPath.AddArc(Rect(Point(rect.X + rect.Width - 2 * cRadius, rect.Y + rect.Height - 2 * cRadius), Size(2 * cRadius, 2 * cRadius)), 0, 90);
	myPath.AddLine(Point(rect.X + rect.Width - cRadius, rect.Y + rect.Height), Point(rect.X + cRadius, rect.Y + rect.Height));
	myPath.AddArc(Rect(Point(rect.X, rect.Y + rect.Height - 2 * cRadius), Size(2 * cRadius, 2 * cRadius)), 90, 90);
	myPath.AddLine(Point(rect.X, rect.Y + rect.Height - cRadius), Point(rect.X, rect.Y + cRadius));
	myPath.CloseFigure();
	Pen pen(clrBorder, 1);
	g.DrawPath(&pen, &myPath);
}
void CAmdEdt_NavTitleGroup::DrawBtns(Gdiplus::Graphics&  graphics, CDC* pDC, IPDF_WindowsDevice* pWinDC)
{
	int nBtns = m_arrBtns.GetSize();
	CSkinMgr* pMgr = CSkinMgr::Get();
		for (int i = 0; i < nBtns; i++) {
			CAmdEdt_NavTitleBtn* pBtn = (CAmdEdt_NavTitleBtn*)m_arrBtns.GetAt(i);
			if (pBtn->IsCheck()) {
				CRect rcBtn;
				pBtn->GetRect(rcBtn);
				Color clrFill = pMgr->m_clrNavBarBtnSelected;
				CSkinMgr::DrawRoundRect(graphics, rcBtn, 6, 1, clrFill, TRUE, clrFill);
				
			}
			else if (pBtn->IsHovering()) {
				CRect rcBtn;
				pBtn->GetRect(rcBtn);
				Color clrFill = pMgr->m_clrNavBarBtnHovering;
				CSkinMgr::DrawRoundRect(graphics, rcBtn, 6, 1, clrFill, TRUE, clrFill);

			}
		}

	
	CAmdEdt_ToolBtnGroup::DrawBtns(graphics, pDC, pWinDC);
}



IMPLEMENT_DYNCREATE(CAmdEdt_NavPanelView, CView)

BEGIN_MESSAGE_MAP(CAmdEdt_NavPanelView, CView)
	ON_WM_CREATE()
	ON_WM_CLOSE()
	ON_WM_DESTROY()
	ON_WM_SIZE()
	ON_WM_LBUTTONUP()
	ON_WM_LBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_WM_RBUTTONDOWN()
	ON_WM_RBUTTONUP()
	ON_WM_ERASEBKGND()
	
	
	ON_MESSAGE(WM_MOUSELEAVE, OnMouseLeave)
	ON_MESSAGE(WM_MOUSEHOVER, OnMouseHover)
	ON_MESSAGE(WM_AMD_THEME_CHANGED, &CAmdEdt_NavPanelView::OnThemeChanged)
	ON_COMMAND(ID_NAVBTN_PAGES, &CAmdEdt_NavPanelView::OnShowPagesView)
	ON_COMMAND(ID_NAVBTN_CATALOG, &CAmdEdt_NavPanelView::OnShowCatologView)
	ON_COMMAND(ID_NAVBTN_BOOKMAK, &CAmdEdt_NavPanelView::OnShowBookmarkView)
	ON_COMMAND(ID_NAVBTN_ANNOTS, &CAmdEdt_NavPanelView::OnShowAnnotListView)
	ON_COMMAND(ID_NAVBTN_LAYER, &CAmdEdt_NavPanelView::OnShowLayerView)
	ON_COMMAND(ID_NAVBTN_ATTACHMENT, &CAmdEdt_NavPanelView::OnShowAttachmentView)
	ON_COMMAND(ID_NAVBTN_SEARCH, &CAmdEdt_NavPanelView::OnShowSearchingView)
	ON_MESSAGE(WM_EXPANDTO, CAmdEdt_NavPanelView::OnExpandTo)
	ON_MESSAGE(WM_UICONFIG_CHANGED, CAmdEdt_NavPanelView::OnUiConfigChanged)
	ON_MESSAGE(WM_GOTOPAGE_BK, CAmdEdt_NavPanelView::OnGotoPageByBookmark)
	ON_MESSAGE(WM_BK_ITEM_CHANGED, CAmdEdt_NavPanelView::OnBookmarkChanged)
	ON_COMMAND(ID_PANLE_EXPAND, OnExpand)
	
	
	
	ON_COMMAND_RANGE(ID_PLUGIN_CMD_FIRST, ID_PLUGIN_CMD_LAST, OnPluginNavCmd)
END_MESSAGE_MAP()


CAmdEdt_NavPanelView::CAmdEdt_NavPanelView()
{
	m_pAmdEdtDoc = NULL;
	m_pNavBtnGroup = NULL;
	m_pCurMouseOverBtn = NULL;
	m_pCurSelBtn = NULL;
	
	m_hPluginPanel = NULL;
	m_nPluginPanelCmd = 0;
	m_pPageThumbView = NULL;
	m_pCatalogView = NULL;
	m_pAnnotListView = NULL;
	m_pSearchingView = NULL;
	m_pAttachmentView = NULL;
	m_pLayerView = NULL;
	

	m_pPDFView = NULL;
	m_pRightPanleView = NULL;
	m_bExpand = TRUE;
	m_bCapture = FALSE;

	m_pCurMouseOverBtn = NULL;
	m_pLDownBtn = NULL;
	m_uStatus = 0;


	m_pCatalogTitleWnd = NULL;
	m_pThumbTitleWnd = NULL;
	m_pCommentTitleWnd = NULL;
	m_pAttachmentTitleWnd = NULL;
	m_pSearchTitleWnd = NULL;
	m_pLayerTitleWnd = NULL;

	m_font_size = -1.f;
	m_font_clr = (unsigned int)-1;
	m_nBold = -1;
	m_nItalic = -1;
	m_bAuto = FALSE;
}
CAmdEdt_NavPanelView::~CAmdEdt_NavPanelView()
{
	
}
BOOL CAmdEdt_NavPanelView::IsProgressRendering()
{
	if (m_pPageThumbView->IsWindowVisible()) {
		return m_pPageThumbView->m_bProgressiveRendering;
	}
	return FALSE;
}
void CAmdEdt_NavPanelView::SetSiblingView(CAmdEdt_PDFView* pPDFView, CAmdEdt_RightPanelView* pRightView) {
	m_pPDFView = pPDFView;
	m_pRightPanleView = pRightView;
}

CAmdEdt_TitleBtn* CAmdEdt_NavPanelView::HitTestBtns(const CPoint& point)
{
	CAmdEdt_TitleBtn* pBtn = (CAmdEdt_TitleBtn*)m_pNavBtnGroup->GetBtn(point);
	if (pBtn) {
		return pBtn;
	}
	return NULL;
}
void CAmdEdt_NavPanelView::SetCurSelBtn(CAmdEdt_TitleBtn* pCurSelBtn)
{
	if (NULL == pCurSelBtn) {
		return;
	}
	CAmdEdt_TitleBtn* pOldSelBtn = m_pCurSelBtn;
	m_pCurSelBtn = pCurSelBtn;
	m_pCurSelBtn->SetCheck(TRUE);
	if (pOldSelBtn) {
		pOldSelBtn->SetCheck(FALSE);
	}
	this->Invalidate();
}

void CAmdEdt_NavPanelView::ShowNavView(UINT uNavBtnCmdID){
	
	
	
	if (IsPluginNavCmd(uNavBtnCmdID)) {
		HideBuiltinNavViews();
		ShowPluginNavPanel(uNavBtnCmdID);
		return;
	}
	
	HidePluginNavPanel();

	CView* arrViews[] = { m_pPageThumbView, m_pCatalogView, m_pAnnotListView, m_pAttachmentView, m_pSearchingView, m_pLayerView };
	int nBtns = sizeof(g_NavBtns) / sizeof(_NavBtn);
	for (int i = 0; i < nBtns; i++) {
		if (uNavBtnCmdID == g_NavBtns[i].uCmdID) {
			ShowNavView(arrViews[i]);
			break;
		}
	}
}
void CAmdEdt_NavPanelView::ShowNavView(CView* pView)
{
	if (NULL == pView) {
		return;
	}

	
	
	
	
	
	
	HidePluginNavPanel();
	CView* arrViews[] = { m_pPageThumbView, m_pCatalogView, m_pAnnotListView,m_pAttachmentView, m_pSearchingView, m_pLayerView };
	CWnd* arrTitleWnds[] = { m_pThumbTitleWnd, m_pCatalogTitleWnd,m_pCommentTitleWnd,
	m_pAttachmentTitleWnd, m_pSearchTitleWnd,m_pLayerTitleWnd };
	int nBtns = sizeof(arrViews) / sizeof(CView*);
	for (int i = 0; i < nBtns; i++) {
		if (arrViews[i] == pView) {
			if (arrTitleWnds[i]) {
				arrTitleWnds[i]->ShowWindow(SW_SHOW);
			}
			if (pView) {

				pView->ShowWindow(SW_SHOW);
				
				if (m_pCurSelBtn) {
				
				
				

					CAmdEdt_RegisterMgr reg;
					reg.WriteProfileInt(L"NavPanel", L"CurSelBtnID", m_pCurSelBtn->GetCmdID());
				}
				
			}
		
		
		}
		else {
			if (arrTitleWnds[i]) {
				arrTitleWnds[i]->ShowWindow(SW_HIDE);
			}
			if (arrViews[i]) {
				arrViews[i]->ShowWindow(SW_HIDE);
			}
			
		}
	}
}








bool CAmdEdt_NavPanelView::IsPluginNavCmd(UINT uCmdID) const
{
	
	return CAmdEdt_PluginRegistry::Get().GetNavPanelByCmdId(uCmdID, NULL);
}

void CAmdEdt_NavPanelView::HideBuiltinNavViews()
{
	CView* arrViews[] = { m_pPageThumbView, m_pCatalogView, m_pAnnotListView,
	                      m_pAttachmentView, m_pSearchingView, m_pLayerView };
	CWnd*  arrTitleWnds[] = { m_pThumbTitleWnd, m_pCatalogTitleWnd, m_pCommentTitleWnd,
	                          m_pAttachmentTitleWnd, m_pSearchTitleWnd, m_pLayerTitleWnd };
	for (int i = 0; i < _countof(arrViews); ++i) {
		if (arrViews[i] && arrViews[i]->GetSafeHwnd()) {
			arrViews[i]->ShowWindow(SW_HIDE);
		}
		if (arrTitleWnds[i] && arrTitleWnds[i]->GetSafeHwnd()) {
			arrTitleWnds[i]->ShowWindow(SW_HIDE);
		}
	}
}

void CAmdEdt_NavPanelView::ShowPluginNavPanel(UINT uNavBtnCmdID)
{
	CAmdEdt_PluginRegistry& reg = CAmdEdt_PluginRegistry::Get();
	AmdNavPanelItem item;
	if (!reg.GetNavPanelByCmdId(uNavBtnCmdID, &item)) {
		return;
	}

	
	if (m_hPluginPanel == NULL || m_nPluginPanelCmd != uNavBtnCmdID) {
		DestroyPluginNavPanel();

		HWND h = NULL;
		if (item.create != NULL) {
			
			h = (HWND)item.create((void*)GetSafeHwnd(), item.handle, item.pUserData);
		}
		if (h == NULL) {
			
			CString cs;
			cs.Format(L"[nav] 模块面板 create 返回空（handle=%lld name=%s），这个面板留空",
			          item.handle, (LPCWSTR)item.name);
			amdplugin::LogText(cs);
			return;
		}
		m_hPluginPanel    = h;
		m_nPluginPanelCmd = uNavBtnCmdID;
		
		
		reg.TrackPanelWindow((int)item.handle, (void*)h);
		amdplugin::LogText(CString(L"[nav] 模块面板已创建：") + item.title);
	}

	LayoutPluginNavPanel();
	if (::IsWindow(m_hPluginPanel)) {
		::ShowWindow(m_hPluginPanel, SW_SHOW);
		
		
		
		::SetWindowPos(m_hPluginPanel, HWND_TOP, 0, 0, 0, 0,
		               SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
		::InvalidateRect(m_hPluginPanel, NULL, TRUE);
	}

	
	
	if (!IsExpand()) {
		Expand(TRUE);
		
		LayoutPluginNavPanel();
	}

	
	
	
	
	
	
}

void CAmdEdt_NavPanelView::HidePluginNavPanel()
{
	if (m_hPluginPanel != NULL && ::IsWindow(m_hPluginPanel)) {
		::ShowWindow(m_hPluginPanel, SW_HIDE);
	}
}

void CAmdEdt_NavPanelView::LayoutPluginNavPanel()
{
	if (m_hPluginPanel == NULL || !::IsWindow(m_hPluginPanel)) {
		return;
	}
	
	
	
	const int slider_width = CSkinMgr::Get()->GetNavViewSliderWidth();
	CRect rcClient;
	GetClientRect(&rcClient);
	rcClient.left = m_rcBar.right + 1;
	rcClient.right -= slider_width;
	if (rcClient.right <= rcClient.left || rcClient.bottom <= rcClient.top) {
		return;
	}
	::MoveWindow(m_hPluginPanel, rcClient.left, rcClient.top,
	             rcClient.Width(), rcClient.Height(), TRUE);
}

void CAmdEdt_NavPanelView::DestroyPluginNavPanel()
{
	if (m_hPluginPanel == NULL) {
		return;
	}

	CAmdEdt_PluginRegistry& reg = CAmdEdt_PluginRegistry::Get();
	AmdNavPanelItem item;
	const bool bAlive = (m_nPluginPanelCmd != 0) &&
	    reg.GetNavPanelByCmdId(m_nPluginPanelCmd, &item);
	if (bAlive && item.destroy != NULL) {
		
		
		reg.UntrackPanelWindow((int)item.handle, (void*)m_hPluginPanel);
		item.destroy((void*)m_hPluginPanel, item.handle, item.pUserData);
	}
	else if (::IsWindow(m_hPluginPanel)) {
		
		::DestroyWindow(m_hPluginPanel);
	}
	m_hPluginPanel    = NULL;
	m_nPluginPanelCmd = 0;
}

void CAmdEdt_NavPanelView::OnPluginNavCmd(UINT nID)
{
	
	CAmdEdt_PluginRegistry::Get().Dispatch(nID, AMDP_SURFACE_NAV_PANEL);

	
	
	
	if (IsPluginNavCmd(nID)) {
		if (m_pNavBtnGroup) {
			
			SetCurSelBtn(m_pNavBtnGroup->GetBtnByCmdID(nID));
		}
		ShowNavView(nID);
	}
}

void CAmdEdt_NavPanelView::Expand(BOOL bExpand)
{
	int nBorder = ::GetSystemMetrics(SM_CXFRAME) * 2;
	CAmdEdt_RegisterMgr Reg;

	CRect rcParent;
	this->GetParent()->GetClientRect(rcParent);
	CRect rcNavPanel = rcParent;

	CRect rcBar = m_pNavBtnGroup->GetRect();
	if (rcBar.IsRectEmpty()) {
		
		m_pNavBtnGroup->SetStartPos(CPoint(6, 12), TRUE);
		m_pNavBtnGroup->Offset(0, 40);
		rcBar = m_pNavBtnGroup->GetRect();
	}

	if (!bExpand) {
		
		rcNavPanel.right = rcBar.right + nBorder / 2;
	}
	else {
		









		int width = Reg.GetProfileInt(L"NavPanel", L"Width", NAV_VIEW_WIDTH);
		const int nMinWidth = rcBar.Width() + 24;   
		if (width < nMinWidth) {
			width = NAV_VIEW_WIDTH;
		}
		
		
		
		if (rcParent.Width() > 0 && width > rcParent.Width()) {
			width = rcParent.Width();
		}
		rcNavPanel.right = width;
	}



	rcNavPanel.top = rcParent.top;
	rcNavPanel.bottom = rcParent.bottom;

	























	this->MoveWindow(rcNavPanel);
	
	if (m_pPDFView) {
		CRect rcView;
		m_pPDFView->GetWindowRect(rcView);
		this->GetParent()->ScreenToClient(rcView);
		rcView.left = rcNavPanel.right;
		m_pPDFView->MoveWindow(rcView);
	}
	m_bExpand = bExpand;
	Reg.WriteProfileInt(L"NavPanel", L"IsExpand", m_bExpand);
	
	if (!bExpand) {
		if (m_pCurSelBtn) {
			m_pCurSelBtn->SetCheck(FALSE);
			m_pCurSelBtn = NULL;
		}
	}
}
void CAmdEdt_NavPanelView::Collage()
{
	if (NULL == m_pNavBtnGroup || !m_bExpand) {
		return;
	}
	CRect rcBar = m_pNavBtnGroup->GetRect();
	this->MoveWindow(rcBar);
	m_bExpand = FALSE;
	SetExpandBtn(FALSE);
}
void CAmdEdt_NavPanelView::OnInitialUpdate()
{
	CView::OnInitialUpdate();
}
void CAmdEdt_NavPanelView::OnDraw(CDC* pDC)
{
	CRect rcClient;
	this->GetClientRect(&rcClient);

	CDC memDC;
	memDC.CreateCompatibleDC(pDC);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(pDC, rcClient.Width(), rcClient.Height());
	CBitmap* pOldBmp = memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);


	
	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	CSkinMgr::FilleRect(g, rcClient, CSkinMgr::Get()->m_clrNavBarBg);


	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	pWinDC->Attach(memDC.GetSafeHdc());

	
	CPoint ptStart(0, 0);
	CPoint ptEnd(0, 0);
	BOOL bSel = FALSE;
	

	
	if (m_pNavBtnGroup){
		m_pNavBtnGroup->DrawBtns(g, &memDC, pWinDC);
	}
	
	
	ptStart.x = m_rcBar.right;
	ptStart.y = rcClient.top;
	ptEnd.x = ptStart.x;
	ptEnd.y = rcClient.bottom;

	
	GraphicsPath path;
	path.AddLine((float)ptStart.x, (float)ptStart.y, (float)ptStart.x, (float)ptEnd.y);
	
	Pen penBorder(CSkinMgr::Get()->m_clrNavBarBorder, 1);
	g.DrawPath(&penBorder, &path);
	
	
	if (!m_rcSlider.IsRectEmpty()) {
		Pen pen(CSkinMgr::Get()->m_clrNavBarBorder, 2);
		GraphicsPath pathSlider_right;
		pathSlider_right.AddLine((float)rcClient.right-2, (float)m_rcSlider.top, (float)rcClient.right-2, (float)m_rcSlider.bottom);
		g.DrawPath(&pen, &pathSlider_right);
	}

	
	


















	
	
	pDC->BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);

	pWinDC->Release();

	if (pOldBmp) {
		memDC.SelectObject(pOldBmp);
	}
	memBmp.DeleteObject();
	memDC.DeleteDC();
}
BOOL CAmdEdt_NavPanelView::PreTranslateMessage(MSG* pMsg)
{
	if (pMsg->message == WM_LBUTTONDOWN ||
		pMsg->message == WM_LBUTTONUP ||
		pMsg->message == WM_MOUSEMOVE) {
		if (m_TipCtrl.GetSafeHwnd()) {
			m_TipCtrl.RelayEvent(pMsg);
		}
	}

	return CView::PreTranslateMessage(pMsg);
}
BOOL CAmdEdt_NavPanelView::OnEraseBkgnd(CDC* pDC){
	return TRUE;
}

void CAmdEdt_NavPanelView::SetExpandBtn(BOOL bExpand)
{
	














}

void CAmdEdt_NavPanelView::OnReOpenPDF()
{
	if (m_pPageThumbView) {
		m_pPageThumbView->OnReOpenPDF();
	}
	if (m_pCatalogView) {
		m_pCatalogView->OnReOpenPDF();
	}
	if (m_pAnnotListView) {
		m_pAnnotListView->OnReOpenPDF();
	}
	if (m_pLayerView) {
		m_pLayerView->OnReOpenPDF();
	}
}

int CAmdEdt_NavPanelView::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CView::OnCreate(lpCreateStruct) == -1)
		return -1;




	m_TipCtrl.Create(this);
	CMFCToolTipInfo info;
	info.m_bDrawDescription = TRUE;
	
	
	info.m_bDrawIcon = FALSE;
	
	info.m_bBoldLabel = TRUE;
	info.m_bRoundedCorners = TRUE;
	info.m_clrFill = CSkinMgr::Get()->m_clrTabHov.ToCOLORREF();
	
	info.m_clrBorder = CSkinMgr::Get()->m_clrDlgBlockBorder.ToCOLORREF();
	info.m_clrText = CSkinMgr::Get()->m_clrText61.ToCOLORREF();
	
	m_TipCtrl.SetParams(&info);

	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	pSkinMgr->LoadNavBarIcons();
	int w = pSkinMgr->GetNavBarBtnWidth();

	m_pNavBtnGroup = new CAmdEdt_NavTitleGroup(this, TRUE);
	
	m_pNavBtnGroup->SetBtnSpace(4);
	m_pNavBtnGroup->SetFixedBtnSize(w, w);
	
	
	int nBtns = sizeof(g_NavBtns) / sizeof(_NavBtn);
	for (int i = 0; i < nBtns; i++) {
		
		
		
		
		
		
		
		
		LPCSTR pszCfgName = AmdUiNameFromCmdID(g_NavBtns[i].uCmdID);
		if (CUiConfigState::IsNameHiddenA(pszCfgName)) {
			continue;
		}

		CAmdEdt_NavTitleBtn* pBtn = new CAmdEdt_NavTitleBtn;
		CString csTip;
		if (g_NavBtns[i].uTipID > 0) {
			csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", g_NavBtns[i].uTipID);
		}

		pBtn->SetBmpWidth(w, w);
		
		pBtn->CreateButton(NULL, csTip, CRect(0, 0, 0, 0), this, this, L"", g_NavBtns[i].uCmdID);
		
		pBtn->SetMarginH(6);
		pBtn->SetMarginV(6);
		m_pNavBtnGroup->AddBtn(pBtn, g_NavBtns[i].uCmdID);
		pBtn->SetBmps(pSkinMgr->GetNavBarIcon(g_NavBtns[i].uBmpID), NULL, pSkinMgr->GetNavBarIcon(g_NavBtns[i].uBmpSelID));
		
		pBtn->SetHoveringBg(pSkinMgr->m_clrNavBarBtnHovering);
	}
	

	
	
	
	
	
	
	
	
	
	
	
	
	
	
	{
		CAmdEdt_PluginRegistry& reg = CAmdEdt_PluginRegistry::Get();
		const int nPluginPanels = reg.CountNavPanels();
		for (int i = 0; i < nPluginPanels; ++i)
		{
			AmdNavPanelItem item;
			const UINT uCmdID = reg.GetNavPanelCmdId(i);
			if (uCmdID == 0 || !reg.GetNavPanel(i, &item)) {
				continue;
			}

			CAmdEdt_NavTitleBtn* pBtn = new CAmdEdt_NavTitleBtn;
			pBtn->SetBmpWidth(w, w);
			pBtn->CreateButton(NULL, item.title, CRect(0, 0, 0, 0), this, this, L"", uCmdID);
			m_pNavBtnGroup->AddBtn(pBtn, uCmdID);
			
			
			
			
			
			
			pBtn->SetThemeTintedBmps(item.pIcon, item.pIconSelected);
			pBtn->SetHoveringBg(pSkinMgr->m_clrNavBarBtnHovering);
		}
	}



	
	
	
	
	
	
	
	
	
	
	
	
	
	CAmdEdt_RegisterMgr reg;

	
	UINT uSelCmdID = PickConfigDefaultNavCmdID();

	
	if (uSelCmdID == 0 && reg.GetProfileInt(L"NavPanel", L"IsExpand", 0)) {
		UINT uSaved = (UINT)reg.GetProfileInt(L"NavPanel", L"CurSelBtnID", ID_NAVBTN_PAGES);
		if (m_pNavBtnGroup->GetBtnByCmdID(uSaved) != NULL) {
			uSelCmdID = uSaved;
		}
	}

	
	if (uSelCmdID == 0) {
		uSelCmdID = PickFirstVisibleNavCmdID();
	}

	m_pCurSelBtn = (uSelCmdID != 0) ? m_pNavBtnGroup->GetBtnByCmdID(uSelCmdID) : NULL;
	if (m_pCurSelBtn) {
		m_pCurSelBtn->SetCheck(TRUE);
	}

	LOGFONT lfFont;
	memset(&lfFont, 0, sizeof(lfFont));
	VERIFY(SystemParametersInfo(SPI_GETICONTITLELOGFONT, sizeof(LOGFONT), &lfFont, 0));


	m_fontTitle.CreateFont(22, 0, 0, 0, FW_BOLD, FALSE, FALSE, 0,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, FONT_MAIN_TOOLPANE);
	
	

	
	if (uSelCmdID != 0) {
		CreateView(uSelCmdID);
		ShowNavView(uSelCmdID);
	}

	
	
	
	
	

	return 0;
}











UINT CAmdEdt_NavPanelView::PickConfigDefaultNavCmdID()
{
	if (m_pNavBtnGroup == NULL) {
		return 0;
	}
	const int nBtns = sizeof(g_NavBtns) / sizeof(g_NavBtns[0]);
	const CStringArray& arrOpen = CUiConfigState::SidebarDefaultOpen();

	for (INT_PTR k = 0; k < arrOpen.GetSize(); k++) {
		
		
		CStringA strCfgName(arrOpen.GetAt(k));
		for (int i = 0; i < nBtns; i++) {
			LPCSTR pszName = AmdUiNameFromCmdID(g_NavBtns[i].uCmdID);
			if (pszName == NULL) {
				continue;
			}
			if (_stricmp((LPCSTR)strCfgName, pszName) != 0) {
				continue;
			}
			CAmdEdt_TitleBtn* pBtn = m_pNavBtnGroup->GetBtnByCmdID(g_NavBtns[i].uCmdID);
			if (pBtn != NULL && pBtn->IsVisible()) {
				return g_NavBtns[i].uCmdID;
			}
		}
	}
	return 0;
}


UINT CAmdEdt_NavPanelView::PickFirstVisibleNavCmdID()
{
	if (m_pNavBtnGroup == NULL) {
		return 0;
	}
	const int nBtns = sizeof(g_NavBtns) / sizeof(g_NavBtns[0]);
	for (int i = 0; i < nBtns; i++) {
		CAmdEdt_TitleBtn* pBtn = m_pNavBtnGroup->GetBtnByCmdID(g_NavBtns[i].uCmdID);
		if (pBtn != NULL && pBtn->IsVisible()) {
			return g_NavBtns[i].uCmdID;
		}
	}
	return 0;
}

void CAmdEdt_NavPanelView::SwitchToNav(UINT uNavBtnCmdID)
{
	
	
	switch (uNavBtnCmdID) {
	case ID_NAVBTN_PAGES:      if (!m_pPageThumbView)  CreateView(ID_NAVBTN_PAGES);      break;
	case ID_NAVBTN_CATALOG:    if (!m_pCatalogView)    CreateView(ID_NAVBTN_CATALOG);    break;
	case ID_NAVBTN_ANNOTS:     if (!m_pAnnotListView)  CreateView(ID_NAVBTN_ANNOTS);     break;
	case ID_NAVBTN_ATTACHMENT: if (!m_pAttachmentView) CreateView(ID_NAVBTN_ATTACHMENT); break;
	case ID_NAVBTN_SEARCH:     if (!m_pSearchingView)  CreateView(ID_NAVBTN_SEARCH);     break;
	case ID_NAVBTN_LAYER:      if (!m_pLayerView)      CreateView(ID_NAVBTN_LAYER);      break;
	default:
		return;   
	}
	ShowNavView(uNavBtnCmdID);
}






















void CAmdEdt_NavPanelView::ApplyHiddenConfig()
{
	if (m_pNavBtnGroup == NULL) {
		
		return;
	}

	const int nBtns = sizeof(g_NavBtns) / sizeof(g_NavBtns[0]);
	for (int i = 0; i < nBtns; i++) {
		CAmdEdt_TitleBtn* pBtn = m_pNavBtnGroup->GetBtnByCmdID(g_NavBtns[i].uCmdID);
		if (pBtn == NULL) {
			
			continue;
		}
		LPCSTR pszCfgName = AmdUiNameFromCmdID(g_NavBtns[i].uCmdID);
		pBtn->SetVisible(!CUiConfigState::IsNameHiddenA(pszCfgName));
	}

	
	m_pNavBtnGroup->LayoutBtns();

	







	BOOL bExpand = IsExpand();
	const int nCfgExpand = CUiConfigState::SidebarExpanded();
	if (nCfgExpand == CUiConfigState::SIDEBAR_EXPAND) {
		bExpand = TRUE;
	}
	else if (nCfgExpand == CUiConfigState::SIDEBAR_COLLAPSE) {
		bExpand = FALSE;
	}
	Expand(bExpand);

	





















	if (m_pCurSelBtn != NULL && !m_pCurSelBtn->IsVisible()) {
		UINT uNext = PickConfigDefaultNavCmdID();
		if (uNext == 0) {
			uNext = PickFirstVisibleNavCmdID();
		}
		CAmdEdt_TitleBtn* pNext =
		    (uNext != 0 && m_pNavBtnGroup != NULL) ? m_pNavBtnGroup->GetBtnByCmdID(uNext) : NULL;

		if (pNext != NULL) {
			
			
			SwitchToNav(uNext);
			SetCurSelBtn(pNext);
		}
		else {
			
			
			HideBuiltinNavViews();
			m_pCurSelBtn->SetCheck(FALSE);
			m_pCurSelBtn = NULL;
			Invalidate();
		}
	}
}









LRESULT CAmdEdt_NavPanelView::OnUiConfigChanged(WPARAM , LPARAM )
{
	ApplyHiddenConfig();
	return 0;
}

LRESULT CAmdEdt_NavPanelView::OnThemeChanged(WPARAM , LPARAM )
{
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	if (pSkinMgr && m_pNavBtnGroup) {
		
		int nBtns = m_pNavBtnGroup->GetBtnCount();
		for (int i = 0; i < nBtns; i++) {
			CAmdEdt_TitleBtn* pBtn = m_pNavBtnGroup->GetBtn(i);
			if (pBtn) {
				pBtn->SetHoveringBg(pSkinMgr->m_clrNavBarBtnHovering);
			}
		}
	}

	
	
	CAmdEdt_NavTitleWnd* arrTitleWnds[] = {
		m_pThumbTitleWnd, m_pCatalogTitleWnd, m_pCommentTitleWnd,
		m_pAttachmentTitleWnd, m_pSearchTitleWnd, m_pLayerTitleWnd
	};
	for (int i = 0; i < (int)(sizeof(arrTitleWnds) / sizeof(arrTitleWnds[0])); i++) {
		if (arrTitleWnds[i]) {
			arrTitleWnds[i]->RefreshTheme();
		}
	}

	
	
	if (m_pPageThumbView) {
		m_pPageThumbView->RefreshTheme();
	}

	
	
	RedrawWindow(NULL, NULL,
		RDW_INVALIDATE | RDW_ALLCHILDREN | RDW_UPDATENOW);
	return 0;
}

void CAmdEdt_NavPanelView::CreateView(UINT uNavBtnCmdID)
{
	int slider_width = CSkinMgr::Get()->GetNavViewSliderWidth();
	CRect rcClient;
	GetClientRect(&rcClient);
	rcClient.left = m_rcBar.right + 1;
	rcClient.right -= slider_width;
	if (uNavBtnCmdID == ID_NAVBTN_PAGES) {
		m_pThumbTitleWnd = new CAmdEdt_PagesTitleWnd;
		m_pThumbTitleWnd->Create(NULL, NULL,
			WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN, 
			CRect(0,0,0,0), this, 0);
		m_pThumbTitleWnd->m_pFont = &m_fontTitle;
		CString csTitle = CAmdEdt_LanguageMgr::LoadString("AmindPDF", g_NavBtns[0].uTitleID);
		m_pThumbTitleWnd->SetTitle(csTitle);
		int w = rcClient.Width(); int h = 0;
		m_pThumbTitleWnd->CalcSize(w, h);
		CRect rcTitle = rcClient;
		rcTitle.bottom = rcTitle.top + h;
		m_pThumbTitleWnd->MoveWindow(&rcTitle);

		CRect rcView = rcClient;
		rcView.top = rcTitle.bottom + 0;
		m_pPageThumbView = new CAmdEdt_NavPageThumbnView;
		m_pPageThumbView->SetAmdEdtDoc(m_pAmdEdtDoc);
		if (!m_pPageThumbView->Create(NULL, NULL, 
			WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN, 
			rcView, this, 0)) {
			delete m_pPageThumbView;
			m_pPageThumbView = NULL;
		}
		m_pPageThumbView->m_pRightPanleView = m_pRightPanleView;
		m_pPageThumbView->m_pPDFView = m_pPDFView;
		m_pPageThumbView->OnInitialUpdate();

		m_pThumbTitleWnd->SetAssocWnd(m_pPageThumbView);
		m_pPageThumbView->m_pTitleWnd = m_pThumbTitleWnd;
	}
	
	if (uNavBtnCmdID == ID_NAVBTN_CATALOG) {
		m_pCatalogTitleWnd = new CAmdEdt_CatalogTitleWnd;
		m_pCatalogTitleWnd->Create(NULL, NULL,
			WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN,
			CRect(0,0,0,0), this, 0);
		
		m_pCatalogTitleWnd->m_pFont = &m_fontTitle;
		CString csTitle = CAmdEdt_LanguageMgr::LoadString("AmindPDF", g_NavBtns[1].uTitleID);
		m_pCatalogTitleWnd->SetTitle(csTitle);
		int w = rcClient.Width(); int h = 0;
		m_pCatalogTitleWnd->CalcSize(w, h);
		CRect rcTitle = rcClient;
		rcTitle.bottom = rcTitle.top + h;
		m_pCatalogTitleWnd->MoveWindow(&rcTitle);

		CRect rcView = rcClient;
		rcView.top = rcTitle.bottom + 0;
		m_pCatalogView = new CAmdEdt_NavCatalogView;
		m_pCatalogView->SetAmdEdtDoc(m_pAmdEdtDoc);
		if (!m_pCatalogView->Create(NULL, NULL, WS_CHILD | WS_CLIPCHILDREN, rcView, this, 0)) {
			delete m_pCatalogView;
			m_pCatalogView = NULL;
		}
		m_pCatalogView->m_pRightPanleView = m_pRightPanleView;
		m_pCatalogView->m_pPDFView = m_pPDFView;
		m_pCatalogView->OnInitialUpdate();
		m_pCatalogTitleWnd->SetAssocWnd(m_pCatalogView->GetTreeCtrl());
		m_pCatalogView->m_pTitleWnd = m_pCatalogTitleWnd;
	}
	

	if (uNavBtnCmdID == ID_NAVBTN_ANNOTS) {
		m_pCommentTitleWnd = new CAmdEdt_AnnotTitleWnd;
		m_pCommentTitleWnd->Create(NULL, NULL,
			WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN,
			CRect(0,0,0,0), this, 0);
		m_pCommentTitleWnd->m_pFont = &m_fontTitle;
		CString csTitle = CAmdEdt_LanguageMgr::LoadString("AmindPDF", g_NavBtns[2].uTitleID);
		m_pCommentTitleWnd->SetTitle(csTitle);
		int w = rcClient.Width(); int h = 0;
		m_pCommentTitleWnd->CalcSize(w, h);
		CRect rcTitle = rcClient;
		rcTitle.bottom = rcTitle.top + h;
		m_pCommentTitleWnd->MoveWindow(&rcTitle);

		CRect rcView = rcClient;
		rcView.top = rcTitle.bottom + 0;
		m_pAnnotListView = new CAmdEdt_NavAnnotListView;
		m_pAnnotListView->SetAmdEdtDoc(m_pAmdEdtDoc);
		if (!m_pAnnotListView->Create(NULL, NULL, WS_CHILD | WS_CLIPCHILDREN, rcView, this, 0)) {
			delete m_pAnnotListView;
			m_pAnnotListView = NULL;
		}
		m_pAnnotListView->m_pRightPanleView = m_pRightPanleView;
		m_pAnnotListView->m_pPDFView = m_pPDFView;
		m_pAnnotListView->OnInitialUpdate();
		m_pCommentTitleWnd->SetAssocWnd(m_pAnnotListView);
		m_pAnnotListView->m_pTitleWnd = m_pCommentTitleWnd;
	}
	

	if (uNavBtnCmdID == ID_NAVBTN_ATTACHMENT) {
		m_pAttachmentTitleWnd = new CAmdEdt_AttachmentTitleWnd;
		m_pAttachmentTitleWnd->Create(NULL, NULL,
			WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN,
			CRect(0,0,0,0), this, 0);
		m_pAttachmentTitleWnd->m_pFont = &m_fontTitle;
		CString csTitle = CAmdEdt_LanguageMgr::LoadString("AmindPDF", g_NavBtns[3].uTitleID);
		m_pAttachmentTitleWnd->SetTitle(csTitle);
		int w = rcClient.Width(); int h = 0;
		m_pAttachmentTitleWnd->CalcSize(w, h);
		CRect rcTitle = rcClient;
		rcTitle.bottom = rcTitle.top + h;
		m_pAttachmentTitleWnd->MoveWindow(&rcTitle);

		CRect rcView = rcClient;
		rcView.top = rcTitle.bottom + 0;
		m_pAttachmentView = new CAmdEdt_NavAttachmentView;
		m_pAttachmentView->SetAmdEdtDoc(m_pAmdEdtDoc);
		if (!m_pAttachmentView->Create(NULL, NULL, WS_CHILD | WS_CLIPCHILDREN, rcView, this, 0)) {
			delete m_pAttachmentView;
			m_pAttachmentView = NULL;
		}
		m_pAttachmentView->m_pRightPanleView = m_pRightPanleView;
		m_pAttachmentView->m_pPDFView = m_pPDFView;
		m_pAttachmentView->OnInitialUpdate();
		m_pAttachmentTitleWnd->SetAssocWnd(m_pAttachmentView);
		m_pAttachmentView->m_pTitleWnd = m_pAttachmentTitleWnd;
	}
	
	if (uNavBtnCmdID == ID_NAVBTN_SEARCH) {
		m_pSearchTitleWnd = new CAmdEdt_SearchTitleWnd;
		m_pSearchTitleWnd->Create(NULL, NULL,
			WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN,
			CRect(0,0,0,0), this, 0);
		m_pSearchTitleWnd->m_pFont = &m_fontTitle;
		CString csTitle = CAmdEdt_LanguageMgr::LoadString("AmindPDF", g_NavBtns[4].uTitleID);
		m_pSearchTitleWnd->SetTitle(csTitle);
		int w = rcClient.Width(); int h = 0;
		m_pSearchTitleWnd->CalcSize(w, h);
		CRect rcTitle = rcClient;
		rcTitle.bottom = rcTitle.top + h;
		m_pSearchTitleWnd->MoveWindow(&rcTitle);

		CRect rcView = rcClient;
		rcView.top = rcTitle.bottom + 0;
		m_pSearchingView = new CAmdEdt_NavSearchingView;
		m_pSearchingView->SetAmdEdtDoc(m_pAmdEdtDoc);
		if (!m_pSearchingView->Create(NULL, NULL, WS_CHILD | WS_CLIPCHILDREN, rcView, this, 0)) {
			delete m_pSearchingView;
			m_pSearchingView = NULL;
		}
		m_pSearchingView->m_pRightPanleView = m_pRightPanleView;
		m_pSearchingView->m_pPDFView = m_pPDFView;
		m_pSearchingView->OnInitialUpdate();
		m_pSearchTitleWnd->SetAssocWnd(m_pSearchingView);
		m_pSearchingView->m_pTitleWnd = m_pSearchTitleWnd;
	}
	

	if (uNavBtnCmdID == ID_NAVBTN_LAYER) {
		m_pLayerTitleWnd = new CAmdEdt_LayerTitleWnd;
		m_pLayerTitleWnd->Create(NULL, NULL,
			WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN,
			CRect(0,0,0,0), this, 0);

		m_pLayerTitleWnd->m_pFont = &m_fontTitle;
		CString csTitle = CAmdEdt_LanguageMgr::LoadString("AmindPDF", g_NavBtns[5].uTitleID);
		m_pLayerTitleWnd->SetTitle(csTitle);
		int w = rcClient.Width(); int h = 0;
		m_pLayerTitleWnd->CalcSize(w, h);
		CRect rcTitle = rcClient;
		rcTitle.bottom = rcTitle.top + h;
		m_pLayerTitleWnd->MoveWindow(&rcTitle);

		CRect rcView = rcClient;
		rcView.top = rcTitle.bottom + 0;
		m_pLayerView = new CAmdEdt_LayerView;
		m_pLayerView->SetAmdEdtDoc(m_pAmdEdtDoc);
		if (!m_pLayerView->Create(NULL, NULL, WS_CHILD | WS_CLIPCHILDREN, rcView, this, 0)) {
			delete m_pLayerView;
			m_pLayerView = NULL;
		}
		m_pLayerView->m_pRightPanleView = m_pRightPanleView;
		m_pLayerView->OnInitialUpdate();
		m_pLayerTitleWnd->SetAssocWnd(m_pLayerView);
		m_pLayerView->m_pTitleWnd = m_pLayerTitleWnd;
	}
}
void CAmdEdt_NavPanelView::OnClose()
{
	CView::OnClose();
}
void CAmdEdt_NavPanelView::OnDestroy()
{
	
	
	
	
	
	DestroyPluginNavPanel();

	CAmdEdt_RegisterMgr Reg;
	Reg.WriteProfileInt(L"NavPanel", L"IsExpand", m_bExpand);
	int width = 0;
	if (m_bExpand) {
		CRect rcNav;
		GetWindowRect(rcNav);
		width = rcNav.Width();
	}
	Reg.WriteProfileInt(L"NavPanel", L"Width", width);
	UINT uCmdID = 0;
	if (m_pCurSelBtn) {
		uCmdID = m_pCurSelBtn->GetCmdID();
	}
	Reg.WriteProfileInt(L"NavPanel", L"CurSelBtnID", uCmdID);
	
	if (m_pNavBtnGroup) {
		delete m_pNavBtnGroup;
	}
	
	
	if (m_fontTitle.GetSafeHandle()) {
		m_fontTitle.DeleteObject();
	}
	if (m_pPageThumbView && m_pPageThumbView->GetSafeHwnd()) {
		m_pPageThumbView->DestroyWindow();
	}
	if (m_pCatalogView && m_pCatalogView->GetSafeHwnd()) {
		m_pCatalogView->DestroyWindow();
	}
	if (m_pAnnotListView && m_pAnnotListView->GetSafeHwnd()) {
		m_pAnnotListView->DestroyWindow();
	}
	if (m_pLayerView && m_pLayerView->GetSafeHwnd()) {
		m_pLayerView->DestroyWindow();
	}
	if (m_pAttachmentView && m_pAttachmentView->GetSafeHwnd()) {
		m_pAttachmentView->DestroyWindow();
	}
	if (m_pSearchingView && m_pSearchingView->GetSafeHwnd()) {
		m_pSearchingView->DestroyWindow();
	}
	if (m_TipCtrl.GetSafeHwnd()) {
		m_TipCtrl.DestroyWindow();
	}
	CWnd* pTitleWnds[] = { m_pCatalogTitleWnd,
	m_pThumbTitleWnd,
	m_pCommentTitleWnd,
	m_pAttachmentTitleWnd,
	m_pSearchTitleWnd,
	m_pLayerTitleWnd };
	for (int i = 0; i < sizeof(pTitleWnds) / sizeof(CWnd*); i++) {
		CWnd* p = pTitleWnds[i];
		if (p) {
			p->DestroyWindow();
			delete p;
		}
	}
	CView::OnDestroy();
}

void CAmdEdt_NavPanelView::OnSize(UINT nType, int cx, int cy)
{
	CView::OnSize(nType, cx, cy);

	if (0 == cx || 0 == cy) {
		return;
	}
	int slider_width = CSkinMgr::Get()->GetNavViewSliderWidth();
	float xScale = 0;
	float yScale = 0;
	theApp.GetCurDPIScale(xScale, yScale);
	float scale = 1.f;
	CRect rcClient;
	this->GetClientRect(&rcClient);
	CRect rcBar = rcClient;
	
	m_rcSlider = rcClient;
	m_rcSlider.left = rcClient.right - slider_width;
	
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	int nBarWidth = pSkinMgr->GetNavBarWidth();
	
	m_rcBar = rcClient;
	m_rcBar.right = m_rcBar.left + nBarWidth;
	if (m_pNavBtnGroup) {
		m_pNavBtnGroup->SetStartPos(CPoint(m_rcBar.left, m_rcBar.top + 12), TRUE);
		rcBar = m_pNavBtnGroup->GetRect();
		
		int nBtns = m_pNavBtnGroup->GetBtnCount();
		for (int j = 0; j < nBtns; j++) {
			CAmdEdt_TitleBtn* pBtn = m_pNavBtnGroup->GetBtn(j);
			if (pBtn) {
				CRect rcBtn;
				pBtn->GetRect(rcBtn);
				int dx = (m_rcBar.Width() - rcBtn.Width()) / 2;
				rcBtn.OffsetRect(dx, 0);
				pBtn->SetRect(rcBtn);
				m_TipCtrl.AddTool(this, pBtn->GetTip(), rcBtn, pBtn->GetCmdID());
			}
		}
	}

	CView* arrViews[] = { m_pPageThumbView, m_pCatalogView, m_pAnnotListView, m_pAttachmentView, m_pSearchingView, m_pLayerView };
	CAmdEdt_NavTitleWnd* arrTitleWnds[] = { m_pThumbTitleWnd, m_pCatalogTitleWnd,m_pCommentTitleWnd,
	m_pAttachmentTitleWnd, m_pSearchTitleWnd,m_pLayerTitleWnd };
	int n = sizeof(arrTitleWnds) / sizeof(CAmdEdt_NavTitleWnd*);

	CRect rcTitle = rcClient;
	rcTitle.left = m_rcBar.right + 1;
	rcTitle.right -= slider_width;
	for (int i = 0; i < n; i++) {
		CAmdEdt_NavTitleWnd* pWnd = arrTitleWnds[i];
		if (pWnd) {
			int w = rcTitle.Width(); int h = 0;
			pWnd->CalcSize(w, h);
			rcTitle.bottom = rcTitle.top + h;
			pWnd->MoveWindow(&rcTitle);
		}

		
		CView* pView = arrViews[i];
		if (pView) {
			CRect rcView = rcClient;
			rcView.left = m_rcBar.right + 1;
			rcView.right -= slider_width;
			rcView.top = rcTitle.bottom + 1;
			pView->MoveWindow(rcView);
		}
	}

	
	LayoutPluginNavPanel();
}


void CAmdEdt_NavPanelView::OnLButtonDown(UINT nFlags, CPoint point)
{
	CAmdEdt_TitleBtn* pBtn = HitTestBtns(point);
	if (pBtn) {
		if (pBtn == m_pCurSelBtn) {
			m_pLDownBtn = pBtn;
			return;
		}
		m_pLDownBtn = pBtn;
		pBtn->LButtonDown(point);
		
		return;
	}
	else {
		if (m_rcSlider.PtInRect(point)) {

			

















			m_bCapture = TRUE;
			m_ptLbtnDown = point;
			this->SetCapture();


			CRect rectSlider;
			this->GetParent()->GetWindowRect(rectSlider);
			rectSlider.left = rectSlider.right - 10;
			m_rcLastSlider = rectSlider;

			CSize size(5, 5);
			CWindowDC dc(GetDesktopWindow());
			dc.DrawDragRect(&rectSlider, size, NULL, size);
			return;
		}
	}
	CWnd::OnLButtonDown(nFlags, point);
}
void CAmdEdt_NavPanelView::OnLButtonUp(UINT nFlags, CPoint point)
{
	if (m_bCapture) {
		m_bCapture = FALSE;
		ReleaseCapture();
		CSize size(5, 5);
		CWindowDC dc(GetDesktopWindow());
		CRect rectEmpty;
		rectEmpty.SetRectEmpty();
		
		m_rcLastSlider.SetRectEmpty();
		int dx = point.x - m_ptLbtnDown.x;
		this->SendMessage(WM_EXPANDTO, 0, dx);
		return;
	}
	CAmdEdt_TitleBtn* pBtn = HitTestBtns(point);
	if ((!m_pLDownBtn || pBtn != m_pLDownBtn)) {
		return;
	}
	if (pBtn && pBtn == m_pCurSelBtn) {
		this->Expand(!m_bExpand);
		if (m_pCurSelBtn) {
			m_pCurSelBtn->SetCheck(FALSE);
		}
		
		m_pCurSelBtn = NULL;
		return;
	}
	if (pBtn && !m_pCurSelBtn){
		pBtn->SetCheck(TRUE);
		pBtn->LButtonUp(point);
		m_pCurSelBtn = pBtn;
		Expand(TRUE);
		return;
	}
	CAmdEdt_TitleBtn* pOldSel = m_pCurSelBtn;
	if (pBtn && (pBtn != m_pCurSelBtn)) {
		pBtn->SetCheck(TRUE);
		pBtn->LButtonUp(point);

		m_pCurSelBtn = pBtn;
		if (pOldSel && pOldSel != m_pCurSelBtn) {
			pOldSel->SetCheck(FALSE);
			Expand(TRUE);
		}
	}
	CWnd::OnLButtonUp(nFlags, point);
}
void CAmdEdt_NavPanelView::OnMouseMove(UINT nFlags, CPoint point)
{
	CWnd::OnMouseMove(nFlags, point);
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
	
	CAmdEdt_TitleBtn* pBtn = HitTestBtns(point);
	if (pBtn != m_pCurMouseOverBtn) {
		if (m_pCurMouseOverBtn) {
			m_pCurMouseOverBtn->MouseLeave();
			m_pCurMouseOverBtn = NULL;
		}
		if (pBtn) {
			m_pCurMouseOverBtn = pBtn;
			m_pCurMouseOverBtn->MouseHover();
		}
	
	
	}
	if (m_rcSlider.PtInRect(point)) {
		
		::SetCursor(::LoadCursor(NULL, IDC_SIZEWE));
	}
	if (m_bCapture) {
		
		

		CRect rectNew = m_rcLastSlider;

		CPoint ptNew;
		GetCursorPos(&ptNew);
		CPoint ptNew2 = ptNew;
		ScreenToClient(&ptNew2);
		CRect rcBar = m_pNavBtnGroup->GetRect();
		if (ptNew2.x <= (rcBar.right+6)) {
			return;
		}
		









		rectNew.left = ptNew.x - 5;
		rectNew.right = rectNew.left + 10;
		CSize size(5, 5);
		CWindowDC dc(GetDesktopWindow());
		CBrush br;
		br.CreateSolidBrush(RGB(54, 54, 54));
		dc.DrawDragRect(&rectNew, size, m_rcLastSlider, size, &br, &br);
		br.DeleteObject();
		m_rcLastSlider = rectNew;
	}
	
}
void CAmdEdt_NavPanelView::OnRButtonDown(UINT nFlags, CPoint point)
{

}
void CAmdEdt_NavPanelView::OnRButtonUp(UINT nFlags, CPoint point)
{

}
LRESULT CAmdEdt_NavPanelView::OnMouseLeave(WPARAM wParam, LPARAM lParam)
{
	m_uStatus &= (~CBS_OVER);
	m_uStatus &= (~CBS_TRACKING);
	if (m_pCurMouseOverBtn)
	{
		m_pCurMouseOverBtn->MouseLeave();
		m_pCurMouseOverBtn = NULL;
	}
	return 0;
}
LRESULT CAmdEdt_NavPanelView::OnMouseHover(WPARAM wParam, LPARAM lParam)
{

	CWnd::OnMouseLeave();
	return 0;
}
void CAmdEdt_NavPanelView::OnShowPagesView()
{
	if (!m_pPageThumbView) {
		CreateView(ID_NAVBTN_PAGES);
	}
	ShowNavView(m_pPageThumbView);
}
void CAmdEdt_NavPanelView::OnShowCatologView()
{
	if (!m_pCatalogView) {
		CreateView(ID_NAVBTN_CATALOG);
	}
	ShowNavView(m_pCatalogView);
}
void CAmdEdt_NavPanelView::OnShowBookmarkView()
{
	
}
void CAmdEdt_NavPanelView::OnShowAnnotListView()
{
	if (!m_pAnnotListView) {
		CreateView(ID_NAVBTN_ANNOTS);
	}
	ShowNavView(m_pAnnotListView);
}
void CAmdEdt_NavPanelView::OnShowLayerView()
{
	if (!m_pLayerView) {
		CreateView(ID_NAVBTN_LAYER);
	}
	ShowNavView(m_pLayerView);
}
void CAmdEdt_NavPanelView::OnShowAttachmentView()
{
	if (!m_pAttachmentView) {
		CreateView(ID_NAVBTN_ATTACHMENT);
	}
	ShowNavView(m_pAttachmentView);
}
void CAmdEdt_NavPanelView::OnShowSearchingView()
{
	if (!m_pSearchingView) {
		CreateView(ID_NAVBTN_SEARCH);
	}
	ShowNavView(m_pSearchingView);
}

LRESULT CAmdEdt_NavPanelView::OnExpandTo(WPARAM wParam, LPARAM lParam)
{
	if (NULL == m_pPDFView) {
		return 0;
	}
	CAmdEdt_RegisterMgr Reg;

	int dx = (int)lParam;
	CRect rcWnd;
	this->GetWindowRect(rcWnd);
	this->GetParent()->ScreenToClient(rcWnd);
	rcWnd.right += dx;
	int r = rcWnd.right;
	CRect rcGroup = m_pNavBtnGroup->GetRect();
	if (rcWnd.Width() <= (rcGroup.Width()+24)) {
		rcWnd.right = rcWnd.left + rcGroup.Width()+20;
		m_bExpand = FALSE;
	
	
	
	
		m_rcSlider.SetRectEmpty();
	
	}
	if (m_bExpand) {
		Reg.WriteProfileInt(L"NavPanel", L"Width", rcWnd.Width());
	}
	
	CRect rcParent;
	this->GetParent()->GetClientRect(rcParent);
	rcWnd.top = rcParent.top;
	rcWnd.bottom = rcParent.bottom;
	









	this->MoveWindow(rcWnd);
	if (m_pPDFView) {
		CRect rcView;
		m_pPDFView->GetWindowRect(rcView);
		this->GetParent()->ScreenToClient(rcView);
		rcView.top = rcParent.top;
		rcView.bottom = rcParent.bottom;
		rcView.left = rcWnd.right;
		




		m_pPDFView->MoveWindow(rcView);
	}
	Reg.WriteProfileInt(L"NavPanel", L"IsExpand", m_bExpand);
	
	return 0;
}
LRESULT CAmdEdt_NavPanelView::OnGotoPageByBookmark(WPARAM wParam, LPARAM lParam) {
	IPDF_Bookmark* pBm = (IPDF_Bookmark*)lParam;
	if (pBm) {
		IPDF_Document* pPDDoc = m_pAmdEdtDoc->GetPDDoc();
		if (pPDDoc) {
			PDSDK_Dest dest;
			pBm->GetDestInfo(&dest, pPDDoc);
			if (m_pPDFView) {
				m_pPDFView->GotoPage(dest);
			}
		}

	}
	return 0;
}
LRESULT CAmdEdt_NavPanelView::OnBookmarkChanged(WPARAM wParam, LPARAM lParam)
{
	if (m_pAmdEdtDoc) {
		m_pAmdEdtDoc->SetChanged(1);
	}
	return 0;
}

void CAmdEdt_NavPanelView::OnExpand()
{
	CRect rcBar = m_pNavBtnGroup->GetRect();
	CRect rcClient;
	this->GetClientRect(rcClient);
	
	if (m_bExpand) {
		int dx = rcBar.Width() - rcClient.Width();
		this->SendMessage(WM_EXPANDTO, 0, dx);
	}
	else {
		Expand(TRUE);
	}
}


CAmdEdt_NavTitleWnd::CAmdEdt_NavTitleWnd()
{
	m_pFont = NULL;
	m_pToolGroup = NULL;
	m_pAssocWnd = NULL;
	m_bAssocViewItemSelected = NULL;
	m_bOveringCloseBtn = FALSE;
}
CAmdEdt_NavTitleWnd::~CAmdEdt_NavTitleWnd()
{

}

BEGIN_MESSAGE_MAP(CAmdEdt_NavTitleWnd, CWnd)
ON_WM_LBUTTONUP()
ON_WM_KEYDOWN()
ON_WM_LBUTTONDOWN()
ON_WM_MOUSEMOVE()
ON_WM_PAINT()
ON_WM_ERASEBKGND()
ON_WM_MOUSELEAVE()
END_MESSAGE_MAP()


void CAmdEdt_NavTitleWnd::OnLButtonUp(UINT nFlags, CPoint point)
{
	

	CWnd::OnLButtonUp(nFlags, point);
}


void CAmdEdt_NavTitleWnd::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	

	CWnd::OnKeyDown(nChar, nRepCnt, nFlags);
}


void CAmdEdt_NavTitleWnd::OnLButtonDown(UINT nFlags, CPoint point)
{
	

	CWnd::OnLButtonDown(nFlags, point);
}


void CAmdEdt_NavTitleWnd::OnMouseMove(UINT nFlags, CPoint point)
{
	

	CWnd::OnMouseMove(nFlags, point);
}


void CAmdEdt_NavTitleWnd::OnPaint()
{
	CPaintDC dc(this); 
					   
					   


}

void CAmdEdt_NavTitleWnd::RefreshTheme()
{
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	if (pSkinMgr == NULL) {
		return;
	}
	
	
	if (m_pToolGroup) {
		int nBtns = m_pToolGroup->GetBtnCount();
		for (int i = 0; i < nBtns; i++) {
			CAmdEdt_TitleBtn* pBtn = m_pToolGroup->GetBtn(i);
			if (pBtn == NULL) {
				continue;
			}
			pBtn->SetBgClr(pSkinMgr->m_clrNavViewTitleWndBg);
			pBtn->SetHoveringBg(pSkinMgr->m_clrNavViewTitleBtnHovering);
			pBtn->SetSelBgClr(pSkinMgr->m_clrNavViewTitleBtnSelected);
		}
	}
	
	if (m_TipCtrl.GetSafeHwnd()) {
		CMFCToolTipInfo info;
		info.m_bDrawDescription = TRUE;
		info.m_bDrawIcon = FALSE;
		info.m_bBoldLabel = TRUE;
		info.m_bRoundedCorners = TRUE;
		info.m_clrFill = pSkinMgr->m_clrTabHov.ToCOLORREF();
		info.m_clrBorder = pSkinMgr->m_clrDlgBlockBorder.ToCOLORREF();
		info.m_clrText = pSkinMgr->m_clrText61.ToCOLORREF();
		m_TipCtrl.SetParams(&info);
	}
	InvalidateRect(NULL, FALSE);
	UpdateWindow();
}
BOOL CAmdEdt_NavTitleWnd::PreTranslateMessage(MSG* pMsg)
{
	if (m_TipCtrl.GetSafeHwnd()) {
		m_TipCtrl.RelayEvent(pMsg);
	}
	
	return CWnd::PreTranslateMessage(pMsg);
}
void CAmdEdt_NavTitleWnd::CalcSize(int& width, int& height)
{
	width = 0;
	height = 0;
	if (!m_csTitle.IsEmpty()) {
		CDC* pDC = GetDC();
		CFont* pOldFont = pDC->SelectObject(m_pFont);
		CRect rcText;
		pDC->DrawText(m_csTitle, rcText, DT_CALCRECT | DT_SINGLELINE);
		width = rcText.Width();
		height = rcText.Height();
		pDC->SelectObject(pOldFont);
		ReleaseDC(pDC);
	}
	
}
BOOL CAmdEdt_NavTitleWnd::OnEraseBkgnd(CDC* pDC)
{
	
	return TRUE;

}

void CAmdEdt_NavPanelView::OnAddAnnot(int iPage, IPDF_Annot* pAnnot)
{
	if(m_pAnnotListView)
		m_pAnnotListView->OnAddAnnot(iPage, pAnnot);
}
void CAmdEdt_NavPanelView::OnDelAnnot(int iPage, IPDF_Annot* pAnnot)
{
	if (m_pAnnotListView)
		m_pAnnotListView->OnDelAnnot(iPage, pAnnot);
}
void CAmdEdt_NavPanelView::OnUpdateAnnotContent(int iPage, IPDF_Annot* pAnnot)
{
	if (m_pAnnotListView)
		m_pAnnotListView->OnUpdateAnnotContent(iPage, pAnnot);
}
int CAmdEdt_NavPanelView::AddBookmark(int iPage, const CString& csTitle, float x, float y, float z)
{
	if (!m_pCatalogView) {
		return 0;
	}
	return m_pCatalogView->AddBookmark(iPage, csTitle, x, y, z);
}

int CAmdEdt_NavPanelView::GetSearchResultCount(int nMs)
{
	return (m_pSearchingView != NULL) ? m_pSearchingView->GetSearchResultCount(nMs) : -1;
}

int CAmdEdt_NavPanelView::GetReplaceCount()
{
	return (m_pSearchingView != NULL) ? m_pSearchingView->GetReplaceCount() : -1;
}

void CAmdEdt_NavPanelView::DoSearch(const CString& csKey)
{
	OnShowSearchingView();
	m_pSearchingView->OnSearch(csKey, FALSE, TRUE, FALSE);
}

void CAmdEdt_NavPanelView::DoReplace(const CString& csKey, const CString& csReplace)
{
	OnShowSearchingView();
	m_pSearchingView->SetFontInfo(m_csFontName, m_font_size, m_font_clr, m_nBold, m_nItalic);
	m_pSearchingView->OnSearchReplace(csKey, csReplace, FALSE, TRUE, FALSE);
}

void CAmdEdt_NavPanelView::DoAdvSearch(const CString& csFind, BOOL bCurDoc, BOOL bAllOpenDoc, const CString& csFolder) {
	OnShowSearchingView();
	if (m_pSearchTitleWnd) {
		((CAmdEdt_SearchTitleWnd*)m_pSearchTitleWnd)->SetSchInfo(csFind, bCurDoc, bAllOpenDoc, csFolder);
		((CAmdEdt_SearchTitleWnd*)m_pSearchTitleWnd)->OnNavSearchAdvance();
	}
}