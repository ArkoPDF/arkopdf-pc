#include "pch.h"
#include "../pdfnavpanel.h"
#include "../showview.h"

#include "../framework.h"


#ifndef SHARED_HANDLERS
#include "../AmindPDF.h"
#endif

#include "../AmindPDFDoc.h"

#include "../Amd_Language.h"
#include "../Resource.h"
#include "annotlistview.h"
#include "../annots/module_annots.h"
#include "../PDSDK/include/ipdf_annots.h"
#include "../internalSDK/iAmdEdt_PageView.h"
#include "../pdfview.h"
#include "../pdfnavpanel.h"
#include "../annots/module_annots.h"
#include "../toolpane/maintoolpane_btns.h"
#include "../ui_style.h"
#include "../SkinMgr/SkinMgr.h"




CAmdEdt_AnnotTitleWnd::CAmdEdt_AnnotTitleWnd() {
	m_pCurMouseOverBtn = NULL;
	m_pCurSelBtn = NULL;
	m_bSrchEdtHovering = FALSE;
	m_bHoveringCloseSearching = FALSE;
	m_rcSearchBox.SetRectEmpty();
}
CAmdEdt_AnnotTitleWnd::~CAmdEdt_AnnotTitleWnd() {
	if (m_fontEdit.GetSafeHandle()) {
		m_fontEdit.DeleteObject();
	}
}





void CAmdEdt_AnnotTitleWnd::UpdateSearchEditColors()
{
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	if (NULL == pSkinMgr) {
		return;
	}
	Color clrNav = pSkinMgr->m_clrNavViewBg;
	Color clrEdit = pSkinMgr->m_clrDlgEditBg;
	COLORREF clrBg = RGB(
		(clrNav.GetR() * 6 + clrEdit.GetR() * 4) / 10,
		(clrNav.GetG() * 6 + clrEdit.GetG() * 4) / 10,
		(clrNav.GetB() * 6 + clrEdit.GetB() * 4) / 10);
	m_edtSearch.SetClrNC(clrBg, clrBg);
	if (m_edtSearch.GetSafeHwnd()) {
		m_edtSearch.Invalidate();
	}
}

void CAmdEdt_AnnotTitleWnd::RefreshTheme()
{
	CAmdEdt_NavTitleWnd::RefreshTheme();
	UpdateSearchEditColors();
}
BEGIN_MESSAGE_MAP(CAmdEdt_AnnotTitleWnd, CAmdEdt_NavTitleWnd)
	ON_WM_LBUTTONUP()
	ON_WM_KEYDOWN()
	ON_WM_LBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_WM_PAINT()
	ON_WM_ERASEBKGND()
	ON_WM_MOUSELEAVE()
	ON_WM_CREATE()
	ON_WM_SIZE()
	ON_BN_CLICKED(ID_NAV_ANNOTLIST_SEARCH, OnBnClickedSearch)
END_MESSAGE_MAP()

static _NavPaneTitleBtn g_NavAnnotTitleBtns[] = {
	{ID_NAVPANEL_OPTION, IDS_NAVPANEL_OPTION_TIP, ICON_NAVBAR_ANNOTLIST_MENU, 0},
	{ID_NAV_ANNOTLIST_SORTITEM,  IDS_NAV_ANNOTLIST_SORTITEM_TIP, ICON_NAVBAR_ANNOTLISTE_SORT, ICON_NAVBAR_ANNOTLISTE_SORT_COLD},
	{ID_NAV_ANNOTLIST_EXPANDALL,  IDS_NAV_ANNOTLIST_EXPANDALL_TIP, ICON_NAVBAR_ANNOTLIST_EXPAND, ICON_NAVBAR_ANNOTLIST_EXPAND_COLD},
	{ID_NAV_ANNOTLIST_COllAPSEALL,  IDS_NAV_ANNOTLIST_COllAPSEALL_TIP, ICON_NAVBAR_ANNOTLIST_COLLAGE, ICON_NAVBAR_ANNOTLIST_COLLAGE_COLD},
	
};

void CAmdEdt_AnnotTitleWnd::CreatWnd(CWnd* pParent, const CString& csTitle, const CRect& rcWnd)
{

}

void CAmdEdt_AnnotTitleWnd::OnBnClickedSearch()
{
	CString csSearch;
	m_edtSearch.GetWindowText(csSearch);
	if (!csSearch.IsEmpty()) {
		((CAmdEdt_NavAnnotListView*)m_pAssocWnd)->OnSearch(csSearch);
	}
	
}
int CAmdEdt_AnnotTitleWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (-1 == CWnd::OnCreate(lpCreateStruct)) {
		return -1;
	}
	CSkinMgr* pSkinMgr = CSkinMgr::Get();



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

	
	m_fontEdit.CreateFont(16, 0, 0, 0, FW_NORMAL, FALSE, FALSE, 0,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, pSkinMgr->m_csFontMain);
	this->SetFont(&m_fontEdit);

	





	CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", ID_NAV_ANNOTLIST_SEARCHEDIT_TIP);
	m_edtSearch.SetTip(csTip);
	m_edtSearch.Create(WS_CHILD | WS_VISIBLE | ES_AUTOHSCROLL | SS_LEFT, CRect(0, 0, 0, 0), this, ID_NAV_ANNOTLIST_SEARCHEDIT);
	m_edtSearch.SetParentDrawnBorder();	
	UpdateSearchEditColors();
	m_edtSearch.SetFont(&m_fontEdit);
	
	
	
	pSkinMgr->LoadNavAnnotsViewToolbarIcons();

	m_pToolGroup = new CAmdEdt_MainToolGroup(this, FALSE);
	m_pToolGroup->ShowTitle(FALSE);
	int nBtns = sizeof(g_NavAnnotTitleBtns) / sizeof(_NavPaneTitleBtn);
	for (int i = 0; i < nBtns; i++) {
		CString csTip;
		if (g_NavAnnotTitleBtns[i].uTipID > 0) {
			csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", g_NavAnnotTitleBtns[i].uTipID);
		}
		CAmdEdt_MainToolBtn* pBtn = new CAmdEdt_MainToolBtn;
		
		
		pBtn->CreateButton(L"", csTip, CRect(0, 0, 0, 0), this, this, L"", g_NavAnnotTitleBtns[i].uCmdID);
		pBtn->SetBgClr(pSkinMgr->m_clrNavViewTitleWndBg);
		pBtn->SetHoveringBg(pSkinMgr->m_clrNavViewTitleBtnHovering);
		pBtn->SetSelBgClr(pSkinMgr->m_clrNavViewTitleBtnSelected);
		pBtn->SetBmps(pSkinMgr->GetNavAnnotsViewToolbarIcon(g_NavAnnotTitleBtns[i].uBmpID),
			pSkinMgr->GetNavAnnotsViewToolbarIcon(g_NavAnnotTitleBtns[i].uBmpColdID));
		pBtn->UseBkg(TRUE, TRUE);
		m_pToolGroup->AddBtn(pBtn, g_NavAnnotTitleBtns[i].uCmdID);
		if (ID_NAVPANEL_OPTION == g_NavAnnotTitleBtns[i].uCmdID) {
			pBtn->SetMenuID(IDR_MENU_NAVANNOT_OPT);
			pBtn->m_bShowMenuInTitleBar = FALSE;
			pBtn->m_bShowMenuInMainFrame = FALSE;
		}
	}
	OnAssocViewSelectedItem(FALSE);
	return 0;
}
void CAmdEdt_AnnotTitleWnd::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);
	if (0 == cx || 0 == cy) {
		return;
	}
	CRect rcClient;
	GetClientRect(&rcClient);
	int height = NAVE_TITLE_BAR_VMARGIN;
	height += NAV_TITLE_BAR_HEIGHT;
	height += NAV_TITLE_BAR_VSPACE;
	



	int h = 32;
	int nHSpace = NAV_TITLE_BAR_HMAGIN * 2;
	CRect rcCloseSrch = rcClient;
	rcCloseSrch.top = height;
	rcCloseSrch.bottom = rcCloseSrch.top + h;
	rcCloseSrch.right -= nHSpace;
	rcCloseSrch.left = rcCloseSrch.right - h;
	m_rcCloseSearching = rcCloseSrch;

	CRect rcEdit = rcCloseSrch;
	rcEdit.right = rcCloseSrch.left - 2;
	rcEdit.left = rcClient.left + nHSpace;
	m_rcSearchBox = rcEdit;		
	





	CRect rcEditText = rcEdit;
	int nTextH = 20;
	if (nTextH > rcEdit.Height()) nTextH = rcEdit.Height();
	rcEditText.top = rcEdit.top + (rcEdit.Height() - nTextH) / 2;
	rcEditText.bottom = rcEditText.top + nTextH;
	
	const int nPadX = 8;
	rcEditText.left += nPadX;
	rcEditText.right -= nPadX;
	m_edtSearch.MoveWindow(&rcEditText);
	 
	height += NAVE_TITLE_BAR_SEARCH;
	if (m_pToolGroup) {
		int nBtns = m_pToolGroup->GetBtnCount();
		for (int i = 0; i < nBtns; i++) {
			CAmdEdt_MainToolBtn* pBtn = (CAmdEdt_MainToolBtn*)m_pToolGroup->GetBtn(i);
			if (pBtn) {
				m_TipCtrl.DelTool(this, pBtn->GetCmdID());
			}
		}
		m_pToolGroup->SetFixedWidth(rcClient.Width());
		m_pToolGroup->SetStartPos(CPoint(NAV_TITLE_BAR_HMAGIN, height), TRUE);
		CRect rcGroup = m_pToolGroup->GetRect();
		height += rcGroup.Height();
		height += NAVE_TITLE_BAR_VMARGIN;

		
		for (int i = 0; i < nBtns; i++) {
			CAmdEdt_MainToolBtn* pBtn = (CAmdEdt_MainToolBtn*)m_pToolGroup->GetBtn(i);
			if (pBtn) {
				CRect rcBtn;
				pBtn->GetRect(&rcBtn);
				CString csTip = pBtn->GetTip();

				m_TipCtrl.AddTool(this, csTip, rcBtn, pBtn->GetCmdID());
			}
		}
	}
}
void CAmdEdt_AnnotTitleWnd::OnLButtonUp(UINT nFlags, CPoint point)
{
	












	if (m_rcCloseSearching.PtInRect(point)) {
		CString csSearch;
		m_edtSearch.GetWindowText(csSearch);
		if (!csSearch.IsEmpty()) {
			m_edtSearch.SetWindowText(L"");
			((CAmdEdt_NavAnnotListView*)m_pAssocWnd)->OnCancelSearch();
		}
		return;
	}
	CAmdEdt_MainToolBtn* pBtn = HitTestBtns(point);
	if (pBtn) {
		if (m_pCurSelBtn) {
			m_pCurSelBtn->SetCheck(FALSE);
			pBtn->SetCheck(TRUE);
			m_pCurSelBtn = pBtn;
		}
		pBtn->LButtonUp(point);
	}
	Invalidate();
	CWnd::OnLButtonUp(nFlags, point);
}


void CAmdEdt_AnnotTitleWnd::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	

	CWnd::OnKeyDown(nChar, nRepCnt, nFlags);
}


void CAmdEdt_AnnotTitleWnd::OnLButtonDown(UINT nFlags, CPoint point)
{
	m_ptLBtnDown = point;
	CAmdEdt_MainToolBtn* pBtn = HitTestBtns(point);
	if (pBtn) {
		if (pBtn == m_pCurSelBtn) {
			return;
		}
		pBtn->LButtonDown(point);
		
		return;
	}
	
	if (m_rcSearchBox.PtInRect(point)) {
		m_edtSearch.SetFocus();
		return;
	}
	CWnd::OnLButtonDown(nFlags, point);
}

CAmdEdt_MainToolBtn* CAmdEdt_AnnotTitleWnd::HitTestBtns(const CPoint& point) {
	if (!m_pToolGroup) {
		return NULL;
	}
	int nBtns = m_pToolGroup->GetBtnCount();
	CAmdEdt_MainToolBtn* pBtn = (CAmdEdt_MainToolBtn*)m_pToolGroup->GetBtn(point);
	if (pBtn && pBtn->IsVisible()) {
		return pBtn;
	}
	return NULL;
}
void CAmdEdt_AnnotTitleWnd::OnMouseMove(UINT nFlags, CPoint point)
{
	








	if (m_rcCloseSearching.PtInRect(point)) {
		if (!m_bHoveringCloseSearching) {
			m_bHoveringCloseSearching = TRUE;
			InvalidateRect(m_rcCloseSearching);
		}
		return;
	}
	else {
		if (m_bHoveringCloseSearching) {
			m_bHoveringCloseSearching = FALSE;
			InvalidateRect(m_rcCloseSearching);
			return;
		}
	}
	
	CAmdEdt_MainToolBtn* pBtn = HitTestBtns(point);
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
	CRect rcEdit = m_rcSearchBox;
	rcEdit.InflateRect(2, 2);
	rcEdit.right = m_rcCloseSearching.right + 2;
	if (rcEdit.PtInRect(point)) {
		if (!m_bSrchEdtHovering) {
			m_bSrchEdtHovering = TRUE;
			
			InvalidateRect(rcEdit);
		}
	}
	else {
		if (m_bSrchEdtHovering) {
			m_bSrchEdtHovering = FALSE;
			InvalidateRect(rcEdit);
		}
	}
	CWnd::OnMouseMove(nFlags, point);
}

void CAmdEdt_AnnotTitleWnd::OnAssocViewSelectedItem(BOOL bSel)
{
	if (m_pToolGroup) {
		int nBtns = m_pToolGroup->GetBtnCount();
		for (int i = 0; i < nBtns; i++) {
			if (m_pToolGroup->GetBtn(i)->GetCmdID() != ID_NAVPANEL_OPTION) {
				m_pToolGroup->GetBtn(i)->EnableButton(bSel);
			}
		}
	}
	
}
void CAmdEdt_AnnotTitleWnd::OnPaint()
{
	CPaintDC dc(this); 
					   
					   
	CRect rcClient;
	this->GetClientRect(rcClient);
	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(&dc, rcClient.Width(), rcClient.Height());
	CBitmap* pOldBmp = memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);


	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CSkinMgr::FilleRect(g, rcClient, pSkinMgr->m_clrNavViewTitleWndBg);
	CRect rcEdit = m_rcSearchBox;
	if (!m_csTitle.IsEmpty()) {
		CRect rcText = rcClient;
		rcText.left = rcClient.left + NAV_TITLE_BAR_HMAGIN;
		rcText.top += NAVE_TITLE_BAR_VMARGIN;
		rcText.bottom = rcEdit.top - 1;
		RectF rc;
		rc.X = rcText.left; rc.Y = rcText.top; rc.Width = rcText.Width(); rc.Height = rcText.Height();
		CSkinMgr::DrawText(g, m_csTitle, rc, FALSE, FALSE, TRUE, pSkinMgr->m_clrText61,
			pSkinMgr->m_csFontMain, pSkinMgr->m_fMainBarFontSize, FontStyleRegular);
	}
	
	
	const int nXSize = 12;
	CPoint ptXCenter = m_rcCloseSearching.CenterPoint();
	CRect rcInner(ptXCenter.x - nXSize / 2, ptXCenter.y - nXSize / 2,
		ptXCenter.x + nXSize / 2, ptXCenter.y + nXSize / 2);
	Point pt1, pt2, pt3, pt4;
	pt1.X = rcInner.left; pt1.Y = rcInner.top;
	pt2.X = rcInner.right; pt2.Y = rcInner.bottom;
	pt3.X = rcInner.left; pt3.Y = rcInner.bottom;
	pt4.X = rcInner.right; pt4.Y = rcInner.top;

	Pen p2(m_bHoveringCloseSearching ? Color(255, 120, 120, 120) : Color(255, 202, 202, 202), 2);
	g.DrawLine(&p2, pt1, pt2);
	g.DrawLine(&p2, pt3, pt4);

	
	CRect rcBorder = rcEdit;
	rcBorder.right = m_rcCloseSearching.right;
	rcBorder.InflateRect(2, 2);
	Color clrBorder = m_bSrchEdtHovering ? pSkinMgr->m_clrNavSearchEditBorderHovering : pSkinMgr->m_clrNavSearchEditBorderNormal;
	CSkinMgr::DrawRoundRect(g, rcBorder, 6, 1, clrBorder, FALSE, clrBorder);


	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	pWinDC->Attach(memDC.GetSafeHdc());
	if (m_pToolGroup) {
		m_pToolGroup->DrawBtns(g, &memDC, pWinDC);
	}
	
	pWinDC->Release();
	
	
	int nBottom = rcClient.bottom - 1;
	GraphicsPath path;
	path.AddLine((float)rcClient.left, (float)nBottom, (float)rcClient.right, (float)nBottom);
	Pen penBorder(CSkinMgr::Get()->m_clrNavBarBorder, 1);
	g.DrawPath(&penBorder, &path);

	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	if (pOldBmp) {
		memDC.SelectObject(pOldBmp);
	}
	memBmp.DeleteObject();
	memDC.DeleteDC();
}

void CAmdEdt_AnnotTitleWnd::CalcSize(int& width, int& height)
{
	height = NAVE_TITLE_BAR_VMARGIN;
	height += NAV_TITLE_BAR_HEIGHT;
	height += NAV_TITLE_BAR_VSPACE;


	height += NAVE_TITLE_BAR_SEARCH;
	if (m_pToolGroup) {
		m_pToolGroup->SetFixedWidth(width);
		m_pToolGroup->SetStartPos(CPoint(NAV_TITLE_BAR_HMAGIN, height), TRUE);
		CRect rcGroup = m_pToolGroup->GetRect();
		height += rcGroup.Height();
		height += NAVE_TITLE_BAR_VMARGIN;

	}
}



BOOL CAmdEdt_AnnotTitleWnd::OnEraseBkgnd(CDC* pDC)
{
	
	return TRUE;
	
}



CAmdEdt_AnnotItemView::CAmdEdt_AnnotItemView(IPDF_Annot* pAnnot)
{
	m_pAnnot = pAnnot;
	m_bHovering = FALSE;
	m_bCheck = FALSE;
	m_bPressed = FALSE;

	m_pFont = NULL;
	m_pTitleFont = NULL;
	m_pIcon = NULL;
	m_bShowBtn = FALSE;
	m_pBtnBmp = NULL;

	m_bBtnHovering = FALSE;
	m_bBtnPressed = FALSE;

	m_iPage = -1;
}
CAmdEdt_AnnotItemView::~CAmdEdt_AnnotItemView()
{

}


void CAmdEdt_AnnotItemView::CalcItemHeight(CDC* pDC, int w, int& height)
{
	height = 0;
	height += MARGIN_ANNOTITEM_V;
	height += TITLE_HEIGHT_ANNOTITEM;
	height += TITLE_CONTENT_SPACE;
	
	

	CString csCon = m_pAnnot->GetContents();
	if (csCon.IsEmpty()) {
		csCon = L"Abcqy";
	}
	
	
	
	{
		CSkinMgr* pSkin = CSkinMgr::Get();
		Gdiplus::Graphics g(pDC->GetSafeHdc());
		int nTextW = 0;
		int nTextH = 0;
		int nAvailW = w - 2 * MARGIN_ANNOTITEM_H - 2 * MARGIN_ICON_CONTENT;
		if (nAvailW < 1) {
			nAvailW = 1;
		}
		CSkinMgr::MeasureText2(g, csCon, pSkin->m_csFontMain,
			pSkin->m_fNavAnnotItemContentFontSize, FontStyleRegular,
			nAvailW, nTextW, nTextH);
		height += nTextH;
	}

	height += MARGIN_ANNOTITEM_V;
}

CRect CAmdEdt_AnnotItemView::GetBtnRect()
{
	CRect rcTitle = m_rect;
	rcTitle.right -= MARGIN_ANNOTITEM_H;

	if (m_pBtnBmp) {
		rcTitle.left = rcTitle.right - m_pBtnBmp->GetWidth();
	}

	rcTitle.top += MARGIN_ANNOTITEM_V;
	rcTitle.bottom = rcTitle.top + TITLE_HEIGHT_ANNOTITEM;
	return rcTitle;
}
void CAmdEdt_AnnotItemView::Copy(CAmdEdt_AnnotItemView* pOther)
{
	this->m_pAnnot = pOther->GetPDAnnot();
	m_rect = pOther->GetRect();

	pOther->GetParam(m_pFont, m_pTitleFont, m_pIcon, m_pBtnBmp);
}
void CAmdEdt_AnnotItemView::DrawItem(CDC* pDC, int nOffsetY)
{
	Gdiplus::Graphics g(pDC->GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	Color gbClr = pSkinMgr->m_clrNavAnnotItemBg;
	if (m_bHovering) {
		gbClr = pSkinMgr->m_clrNavAnnotItemBgHov;
	}
	else if (m_bCheck) {
		gbClr = pSkinMgr->m_clrNavAnnotItemBgSelected;
	}
	
	
	CRect rcItem = m_rect;
	rcItem.OffsetRect(0, nOffsetY);
	CSkinMgr::DrawRoundRect(g, rcItem, 8, 1, gbClr, TRUE, gbClr);

	if (m_bCheck) {
		CSkinMgr::DrawRoundRect(g, rcItem, 8, 1, gbClr, FALSE, gbClr);
	}
	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	pWinDC->Attach(pDC->GetSafeHdc());
	
	int left = rcItem.left + MARGIN_ANNOTITEM_H;
	int top = rcItem.top + MARGIN_ANNOTITEM_V;
	int x = 0;
	if (m_pIcon) {
		pWinDC->SetDIBits(m_pIcon, left, top);
		x = left + m_pIcon->GetWidth();
	}
	else {
		x = left + 24;
	}
	x += 8;

	

	CStringA csTime = m_pAnnot->GetDate(0);
	CString cs = Annot_PDFDateStringToNormalString(csTime);
	CRect rcTitle = rcItem;
	rcTitle.top += MARGIN_ANNOTITEM_V;
	rcTitle.left = x;
	rcTitle.bottom = rcTitle.top + TITLE_HEIGHT_ANNOTITEM;

	CString csAuthor = m_pAnnot->GetAuthor();
	csAuthor += L", ";
	csAuthor += cs;
	RectF rf;
	rf.X = rcTitle.left;
	rf.Y = rcTitle.top;
	rf.Width = rcTitle.Width();
	rf.Height = rcTitle.Height();
	
	
	const int nLum = (int)(0.299f * gbClr.GetR() + 0.587f * gbClr.GetG() + 0.114f * gbClr.GetB());
	Color clrTitleText, clrContentText;
	if (nLum > 140) {
		clrTitleText = Color(255, 105, 105, 105);
		clrContentText = Color(255, 45, 45, 45);
	}
	else {
		clrTitleText = Color(255, 158, 163, 170);
		clrContentText = Color(255, 200, 204, 210);
	}
	Color clrText = clrTitleText;
	CSkinMgr::DrawText(g, csAuthor, rf, FALSE, FALSE, TRUE, clrText, 
		pSkinMgr->m_csFontMain, 
		pSkinMgr->m_fNavAnnotItemTitleFontSize, FontStyleRegular);
	
	
	if (m_pBtnBmp && m_bShowBtn) {
		CRect rcBtn = GetBtnRect();
		rcBtn.OffsetRect(0, nOffsetY);
		
		Color clr_bg = pSkinMgr->m_clrNavAnnotItemBtnBg;
		if (m_bBtnHovering) {
			clr_bg = pSkinMgr->m_clrNavAnnotItemBtnHov;
		}
		if (m_bPressed) {
			clr_bg = clr_bg = pSkinMgr->m_clrNavAnnotItemBtnPressed;
			rcBtn.OffsetRect(2, 2);
		}
		CSkinMgr::FilleRect(g, rcBtn, clr_bg);
		int left = rcBtn.left + (rcBtn.Width() - m_pBtnBmp->GetWidth()) / 2;
		int top = rcBtn.top + (rcBtn.Height() - m_pBtnBmp->GetHeight()) / 2;
		pWinDC->SetDIBits(m_pBtnBmp, left, top);
	}
	pWinDC->Release();
	
	CRect rcCon = rcItem;
	rcCon.top = rcTitle.bottom + TITLE_CONTENT_SPACE;
	rcCon.left += MARGIN_ANNOTITEM_H;
	rcCon.left += MARGIN_ICON_CONTENT;
	rcCon.right -= MARGIN_ANNOTITEM_H;
	rcCon.right -= MARGIN_ICON_CONTENT;
	rcCon.bottom -= MARGIN_ANNOTITEM_V;
	CString csCon = m_pAnnot->GetContents();

	rf.X = rcCon.left;
	rf.Y = rcCon.top;
	rf.Width = rcCon.Width();
	rf.Height = rcCon.Height();
	clrText = clrContentText;
	
	
	CSkinMgr::DrawText(g, csCon, rf, FALSE, FALSE, TRUE, clrText,
		pSkinMgr->m_csFontMain,
		pSkinMgr->m_fNavAnnotItemContentFontSize, FontStyleRegular, FALSE, TRUE);
}

CAmdEdt_PageAnnotViews::~CAmdEdt_PageAnnotViews()
{
	int nAnnots = m_lsItems.GetSize();
	for (int i = nAnnots - 1; i >= 0; i--) {
		CAmdEdt_AnnotItemView* pItem = m_lsItems.GetAt(i);
		if (pItem) {
			delete pItem;
		}
	}
	m_lsItems.RemoveAll();
}
void CAmdEdt_PageAnnotViews::LoadAnnots(CAmindPDFDoc* pDoc, int iPage)
{
	iAmdEdt_PageView* pPageView = pDoc->GetPageView(iPage);
	if (pPageView) {
		IPDF_AnnotList* pList = pPageView->GetAnnotList();
		if (pList) {
			int nAnnots = pList->Count();
			for (int i = 0; i < nAnnots; i++) {
				IPDF_Annot* pAnnot = pList->GetAnnot(i);
				if (pAnnot && pAnnot->GetType() != ANNOT_TYPE_POPUP
					&& pAnnot->GetType() != ANNOT_TYPE_LINK) {
					CAmdEdt_AnnotItemView* pItem = new CAmdEdt_AnnotItemView(pAnnot);
					m_lsItems.Add(pItem);
					
				}
			}
		}
	}
}

void CAmdEdt_PageAnnotViews::DeleteItem(CAmdEdt_AnnotItemView* pItem)
{
	int nItems = m_lsItems.GetSize();
	for (int i = 0; i < nItems; i++) {
		CAmdEdt_AnnotItemView* p = m_lsItems.GetAt(i);
		if (p && p == pItem) {
			m_lsItems.RemoveAt(i);
			delete p;
			return;
		}
	}
}
void CAmdEdt_PageAnnotViews::AppendItem(CAmdEdt_AnnotItemView* pItem)
{
	if (pItem) {
		m_lsItems.Add(pItem);
	}
}
void CAmdEdt_PageAnnotViews::SetItemWidth(int nWidth)
{
	m_iItemWidth = nWidth;

}
iAmdEdt_PageView* CAmdEdt_PageAnnotViews::GetPageView()
{
	return m_pAmdEdtDoc->GetPageView(m_iPage);
}
void CAmdEdt_PageAnnotViews::SetStartPos(CDC* pDC, int left, int top)
{
	int nAnnots = m_lsItems.GetSize();
	int y = top;
	y += TITEL_HEIGHT_PAGEANNOTS;
	m_rect.left = left;
	m_rect.right = left + m_iItemWidth;
	m_rect.top = top;
	m_rect.bottom = y;
	for (int i = 0; i < nAnnots; i++) {
		CAmdEdt_AnnotItemView* pItem = m_lsItems.GetAt(i);
		if (pItem) {
			int h = 0;
			pItem->CalcItemHeight(pDC, m_iItemWidth, h);
			CRect rcItem(left, y, left + m_iItemWidth, y + h + 1);
			pItem->SetRect(rcItem);
			m_rect.bottom = rcItem.bottom;
			y = rcItem.bottom+1;
		}
	}
}
CRect CAmdEdt_PageAnnotViews::GetExpandBtnRect()
{
	int w = CSkinMgr::Get()->GetNavAnnotsViewItemBtnWidth();
	CRect rcBtn = m_rect;
	rcBtn.right -= MARGIN_ANNOTITEM_H;
	rcBtn.left = rcBtn.right - w;
	rcBtn.bottom = rcBtn.top + w;

	CRect rcTitle = m_rect;
	rcTitle.bottom = rcTitle.top + TITEL_HEIGHT_PAGEANNOTS;
	int dy = (rcTitle.Height() - rcBtn.Height()) / 2;
	rcBtn.OffsetRect(0, dy);
	return rcBtn;
}
void CAmdEdt_PageAnnotViews::SetExpandBtnHovering(BOOL bHovering)
{
	m_bExpandBtnHovering = bHovering;
}
void CAmdEdt_PageAnnotViews::DrawAnnots(CDC* pDC, int xOffset, int yOffset)
{
	Gdiplus::Graphics g(pDC->GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);

	CFont* pOldFont = pDC->SelectObject(m_pTitleFont);
	COLORREF clrText = pDC->SetTextColor(RGB(86, 86, 86));
	CRect rcTitle = m_rect;
	rcTitle.OffsetRect(xOffset+12, yOffset);
	rcTitle.bottom = rcTitle.top + TITEL_HEIGHT_PAGEANNOTS;
	CString csPage = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_NAV_ANNOTLIST_PAGE);
	CString csIndex;
	csIndex.Format(L" %d", m_iPage+1);
	csPage += csIndex;
	pDC->DrawText(csPage, rcTitle, DT_SINGLELINE | DT_VCENTER);
	pDC->SelectObject(pOldFont);
	pDC->SetTextColor(clrText);
	CRect rcBtn = GetExpandBtnRect();
	rcBtn.OffsetRect(0, yOffset);
	
	if (m_bExpandBtnPressed) {
		rcBtn.OffsetRect(2, 2);
	}
	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	pWinDC->Attach(pDC->GetSafeHdc());
	IPDF_DIBitmap* pExpandBmp = m_bExpand ? m_pBmpExpand : m_pBmpCollage;
	if (pExpandBmp) {
		Color clr = m_bExpandBtnHovering ? CSkinMgr::Get()->m_clrNavViewTitleBtnHovering : CSkinMgr::Get()->m_clrNavViewBg;
		CSkinMgr::FilleRect(g, rcBtn, clr);
		int left = rcBtn.left + (rcBtn.Width() - pExpandBmp->GetWidth()) / 2;
		int top = rcBtn.top + (rcBtn.Height() - pExpandBmp->GetHeight()) / 2;
		pWinDC->SetDIBits(pExpandBmp, left, top);
	}


	if (m_bExpand) {
		int nAnnots = m_lsItems.GetSize();
		for (int i = 0; i < nAnnots; i++) {
			CAmdEdt_AnnotItemView* pItem = m_lsItems.GetAt(i);
			if (pItem) {
				pItem->DrawItem(pDC, yOffset);
				
				
				if (nAnnots > 1 && i < nAnnots - 1) {
					CRect rcItem = pItem->GetRect();
					rcItem.OffsetRect(0, yOffset); 
					pWinDC->DrawCosmeticLine((float)rcItem.left, (float)rcItem.bottom,
						(float)rcItem.right, (float)rcItem.bottom,
						CSkinMgr::MixColor(CSkinMgr::Get()->m_clrNavAnnotItemBg, CSkinMgr::Get()->m_clrNavViewBg, 0.5f).GetValue(), PDSDK_FILL_WINDING, 205);
				}
			}
		}
	}
	pWinDC->Release();
}
void CAmdEdt_PageAnnotViews::Collage()
{
	m_bExpand = FALSE;
}
void CAmdEdt_PageAnnotViews::Expand()
{
	m_bExpand = TRUE;
}
void CAmdEdt_PageAnnotViews::Offset(int dx, int dy)
{
	int nAnnots = m_lsItems.GetSize();
	for (int i = nAnnots - 1; i >= 0; i--) {
		CAmdEdt_AnnotItemView* pItem = m_lsItems.GetAt(i);
		if (pItem) {
			CRect rcItem = pItem->GetRect();
			rcItem.OffsetRect(dx, dy);
			pItem->SetRect(rcItem);
		}
	}
	m_rect.OffsetRect(dx, dy);
}
int CAmdEdt_PageAnnotViews::GetItemsHeight()
{
	int nAnnots = m_lsItems.GetSize();
	if (nAnnots > 0) {
		CAmdEdt_AnnotItemView* pItemHeader = m_lsItems.GetAt(0);
		CAmdEdt_AnnotItemView* pItemTail = m_lsItems.GetAt(nAnnots - 1);
		if (pItemTail && pItemHeader) {
			CRect rc1 = pItemHeader->GetRect();
			CRect rc2 = pItemTail->GetRect();
			return rc2.bottom - rc1.top;
		}
	}
	return 0;
}
void CAmdEdt_PageAnnotViews::SetFont(CFont* pFont, CFont* pTitleFont)
{
	int nAnnots = m_lsItems.GetSize();
	for (int i = nAnnots - 1; i >= 0; i--) {
		CAmdEdt_AnnotItemView* pItem = m_lsItems.GetAt(i);
		if (pItem) {
			pItem->SetFont(pFont, pTitleFont);
		}
	}
}


IMPLEMENT_DYNCREATE(CAmdEdt_NavAnnotListView, CView)

BEGIN_MESSAGE_MAP(CAmdEdt_NavAnnotListView, CView)
	ON_WM_CREATE()
	ON_WM_CLOSE()
	ON_WM_DESTROY()
	ON_WM_SIZE()
	ON_WM_LBUTTONUP()
	ON_WM_LBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_WM_RBUTTONDOWN()
	ON_WM_RBUTTONUP()
	ON_WM_MOUSEWHEEL()
	ON_WM_ERASEBKGND()
	ON_WM_KEYDOWN()
	
	
	ON_MESSAGE(WM_MOUSELEAVE, OnMouseLeave)
	ON_MESSAGE(WM_MOUSEHOVER, OnMouseHover)

	ON_COMMAND(ID_FILE_PRINT, OnFilePrint)
	ON_WM_SHOWWINDOW()
	ON_WM_TIMER()
END_MESSAGE_MAP()


CAmdEdt_NavAnnotListView::CAmdEdt_NavAnnotListView()
{
	m_pRightPanleView = NULL;
	m_nOffsetY = 0;
	m_pHoveringItem = NULL;
	m_pSelItem = NULL;
	m_pBmpExpand = NULL;
	m_pBmpCollage = NULL;
	m_pBmpItemBtn = NULL;
	m_pPDFView = NULL;
	m_pNoCommentsBmp = NULL;
	m_nOffsetY2 = 0;
	m_pHoveringItem2 = NULL;
	m_pSelItem2 = NULL;
	m_pTitleWnd = NULL;


	m_bAnnotListLoaded = FALSE;
	m_iCurLoadPage = -1;
	m_bReloadingAnnotViews = FALSE;
}
CAmdEdt_NavAnnotListView::~CAmdEdt_NavAnnotListView()
{
	ClearSearchedItems();
}


void CAmdEdt_NavAnnotListView::OnReOpenPDF()
{
	int nItems = m_lsPageItems.GetSize();
	for (int i = 0; i < nItems; i++) {
		CAmdEdt_PageAnnotViews* pItems = m_lsPageItems[i];
		if (pItems) {
			delete pItems;
		}
	}
	m_lsPageItems.RemoveAll();

	BuildList();
	LayoutItems();
	this->Invalidate();

}
void CAmdEdt_NavAnnotListView::BuildList()
{
	
	if (m_pAmdEdtDoc) {
		int nPages = m_pAmdEdtDoc->GetPageCount();
		for (int i = 0; i < nPages; i++) {
			iAmdEdt_PageView* pPageView = m_pAmdEdtDoc->GetPageView(i);
			if (pPageView) {
				IPDF_AnnotList* pList = pPageView->GetAnnotList();
				if (pList && pList->Count() > 0) {
					CAmdEdt_PageAnnotViews* pItems = new CAmdEdt_PageAnnotViews(i);
					pItems->LoadAnnots(m_pAmdEdtDoc, i);
					int nItems = pItems->CountAnnotItem();
					if (0 == nItems) {
						delete pItems;
						continue;
					}
					pItems->SetExpandBtnBmps(m_pBmpExpand, m_pBmpCollage);

					m_lsPageItems.Add(pItems);
					int nAnnots = pItems->CountAnnotItem();
					for (int j = 0; j < nAnnots; j++) {
						CAmdEdt_AnnotItemView* pItem = pItems->GetAnnotItem(j);
						if (pItem) {
							pItem->SetIcon(GetAnnotIcon(pItem->GetPDAnnot()));
							pItem->SetBtnBmp(m_pBmpItemBtn);
						}
					}
					
					pItems->SetFont(&m_fontItemContent, &m_fontItemTitle);
					pItems->SetTitleFont(&m_fontPageTitle);
				}
			}
		}
	}
}










void CAmdEdt_NavAnnotListView::OnInitialUpdate()
{
	if (NULL == m_pBmpExpand) {
		LoadExpandIcons();
	}
	if (m_lsPageItems.GetCount() > 0 || m_bAnnotListLoaded) {
		return;
	}
	CView::OnInitialUpdate();
	int nItems = m_lsPageItems.GetSize();
	if (0 == nItems && !m_bAnnotListLoaded) {
		m_bAnnotListLoaded = TRUE;
		m_iCurLoadPage = 0;
		SetTimer(1, 0, NULL);
	
	}
}
void CAmdEdt_NavAnnotListView::OnTimer(UINT_PTR nIDEvent)
{
	if (1 == nIDEvent) {
		if (NULL == m_pAmdEdtDoc) {
			return;
		}
		int nPages = m_pAmdEdtDoc->GetPageCount();
		
		if (m_iCurLoadPage >= nPages) {
			KillTimer(1);
			return;
		}
		else {
			LoadPageItems(m_iCurLoadPage);
			LayoutItems();
			this->Invalidate();
			++m_iCurLoadPage;
		}
	}
}
void CAmdEdt_NavAnnotListView::LoadPageItems(int iPage)
{
	if (NULL == m_pAmdEdtDoc) {
		return;
	}
	int nPages = m_pAmdEdtDoc->GetPageCount();
	if (iPage >= nPages) {
		return;
	}
	CAmdEdt_PageAnnotViews* p = new CAmdEdt_PageAnnotViews(iPage);
	p->SetTitleFont(&m_fontPageTitle);
	p->LoadAnnots(m_pAmdEdtDoc, iPage);
	int n = p->CountAnnotItem();
	if (0 == n) {
		
		delete p;
	}
	else {
		for (int j = 0; j < n; j++) {

			CAmdEdt_AnnotItemView* pItem = p->GetAnnotItem(j);
			if (pItem) {
				pItem->SetIcon(GetAnnotIcon(pItem->GetPDAnnot()));
				pItem->SetBtnBmp(m_pBmpItemBtn);
			}

		}
		p->SetFont(&m_fontItemContent, &m_fontItemTitle);
		p->SetExpandBtnBmps(m_pBmpExpand, m_pBmpCollage);

		
		m_lsPageItems.Add(p);
	}
}
void CAmdEdt_NavAnnotListView::LoadAnnotItems()
{
	if (NULL == m_pAmdEdtDoc) {
		return;
	}
	int nPages = m_pAmdEdtDoc->GetPageCount();
	for (int i = 0; i < nPages; i++) {
	
		CAmdEdt_PageAnnotViews* p = new CAmdEdt_PageAnnotViews(i);
		p->SetTitleFont(&m_fontPageTitle);
		p->LoadAnnots(m_pAmdEdtDoc, i);
		int n = p->CountAnnotItem();
		if (0 == n) {
		
			delete p;
		}
		else {
			for (int j = 0; j < n; j++) {
				
				CAmdEdt_AnnotItemView* pItem = p->GetAnnotItem(j);
				if (pItem) {
					pItem->SetIcon(GetAnnotIcon(pItem->GetPDAnnot()));
					pItem->SetBtnBmp(m_pBmpItemBtn);
				}

			}
			p->SetFont(&m_fontItemContent, &m_fontItemTitle);
			p->SetExpandBtnBmps(m_pBmpExpand, m_pBmpCollage);

			
			m_lsPageItems.Add(p);
		}
		
	}
	
}
void CAmdEdt_NavAnnotListView::OnDraw(CDC* pDC)
{
	
	CRect rcClient;
	this->GetClientRect(&rcClient);

	CDC memDC;
	memDC.CreateCompatibleDC(pDC);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(pDC, rcClient.Width(), rcClient.Height());
	memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);


	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	CSkinMgr::FilleRect(g, rcClient, CSkinMgr::Get()->m_clrNavViewBg);
	int nItems = m_lsPageItems.GetSize();
	if (0 == nItems && m_pNoCommentsBmp) {
		IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
		pWinDC->Attach(memDC.GetSafeHdc());
		int left = rcClient.left + (rcClient.Width() - m_pNoCommentsBmp->GetWidth())/2;
		if (left < 0) {
			left = 0;
		}
		pWinDC->SetDIBits(m_pNoCommentsBmp, left, 24);
		pWinDC->Release();
		
		CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_TIP_NOCOMMENTS);
		int top = 24 + m_pNoCommentsBmp->GetHeight() -18;
		CRect rcText(0, top, rcClient.right, top + 18);
		RectF rf;
		rf.X = rcText.left; rf.Y = top; rf.Width = rcText.Width(); rf.Height = rcText.Height();
		CSkinMgr::DrawText(g, csTip, rf, TRUE, FALSE, TRUE,
			CSkinMgr::Get()->m_clrText89, CSkinMgr::Get()->m_csFontMain,
			CSkinMgr::Get()->m_fMainBarFontSize, FontStyleRegular);
	}
	else {
		int nFind = m_lsSearchedItems.GetSize();
		if (nFind > 0) {
			for (int i = 0; i < nFind; i++) {
				CAmdEdt_AnnotItemView* p = m_lsSearchedItems.GetAt(i);
				if (p) {
					p->DrawItem(&memDC, m_nOffsetY2);

					
					if (nFind > 1 && i < nFind - 1) {
						IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
						pWinDC->Attach(memDC.GetSafeHdc());
						CRect rcItem = p->GetRect();
						rcItem.OffsetRect(0, m_nOffsetY2);
						pWinDC->DrawCosmeticLine((float)rcItem.left, (float)rcItem.bottom,
							(float)rcItem.right, (float)rcItem.bottom,
							CSkinMgr::MixColor(CSkinMgr::Get()->m_clrNavAnnotItemBg, CSkinMgr::Get()->m_clrNavViewBg, 0.5f).GetValue(), PDSDK_FILL_WINDING, 205);
						pWinDC->Release();
					}
				}
			}
		}
		else {
			for (int i = 0; i < nItems; i++) {
				CAmdEdt_PageAnnotViews* pItems = m_lsPageItems[i];
				if (pItems) {
					pItems->DrawAnnots(&memDC, 0, m_nOffsetY);
				}
			}
		}
		
	}
	

	pDC->BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	memDC.DeleteDC();
	memBmp.DeleteObject();

}
BOOL CAmdEdt_NavAnnotListView::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;
}

static void _GetCaptionLogFont(NONCLIENTMETRICS& ncm)
{
	float xScale = 1.f;
	float yScale = 1.f;
	theApp.GetCurDPIScale(xScale, yScale);
	float scale = min(xScale, yScale);
	memset(&ncm, 0, sizeof(NONCLIENTMETRICS));
#if(WINVER >= 0x0600)
	ncm.cbSize = sizeof(NONCLIENTMETRICS) - sizeof(ncm.iPaddedBorderWidth);
#else
	ncm.cbSize = sizeof(NONCLIENTMETRICS);
#endif 
	VERIFY(SystemParametersInfo(SPI_GETNONCLIENTMETRICS, sizeof(NONCLIENTMETRICS), &ncm, 0));





	CString csFamily = FONT_MAIN_USED;
	int acp = GetACP();
	switch (acp) {
	case 874:
		csFamily = L"Leelawadee UI";
		break;
	case 932:
		csFamily = L"Meiryo";
		break;
	case 936:
		csFamily = L"Microsoft Yahei UI";
		break;
	case 949:
		csFamily = L"Malgun Gothic";
		break;
	case 950:
		csFamily = L"Microsoft JhenHei UI";
		break;
	default:
		break;
	}
	memset(ncm.lfCaptionFont.lfFaceName, 0, sizeof(ncm.lfCaptionFont.lfFaceName));
	memcpy(ncm.lfCaptionFont.lfFaceName, (void*)(LPCWSTR)csFamily, csFamily.GetLength() * sizeof(wchar_t));

}
int CAmdEdt_NavAnnotListView::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CView::OnCreate(lpCreateStruct) == -1)
		return -1;

	NONCLIENTMETRICS ncm;
	memset(&ncm, 0, sizeof(NONCLIENTMETRICS));
	_GetCaptionLogFont(ncm);

	ncm.lfCaptionFont.lfWeight = FW_BOLD;
	ncm.lfCaptionFont.lfHeight = -16;
	m_fontPageTitle.CreateFontIndirect(&ncm.lfCaptionFont);

	ncm.lfCaptionFont.lfWeight = FW_NORMAL;
	ncm.lfCaptionFont.lfHeight = -16;
	m_fontItemContent.CreateFontIndirect(&ncm.lfCaptionFont);
	ncm.lfCaptionFont.lfHeight = -12;
	m_fontItemTitle.CreateFontIndirect(&ncm.lfCaptionFont);

	m_lsIcons.SetSize(40);
	theApp.RegisterPPOEvent(this);
	return 0;
}
void CAmdEdt_NavAnnotListView::OnClose()
{
	CView::OnClose();
}
void CAmdEdt_NavAnnotListView::OnDestroy()
{
	







	theApp.RemovePPOEvent(this);
	int nItems = m_lsPageItems.GetSize();
	for (int i = 0; i < nItems; i++) {
		CAmdEdt_PageAnnotViews* pItems = m_lsPageItems[i];
		if (pItems) {
			delete pItems;
		}
	}
	m_lsPageItems.RemoveAll();

	if (m_fontPageTitle.GetSafeHandle()) {
		m_fontPageTitle.DeleteObject();
	}
	if (m_fontItemContent.GetSafeHandle()) {
		m_fontItemContent.DeleteObject();
	}
	if (m_fontItemTitle.GetSafeHandle()) {
		m_fontItemTitle.DeleteObject();
	}
	




















	if (m_pNoCommentsBmp) {
		m_pNoCommentsBmp->Release();
	}

	CView::OnDestroy();
}

BOOL CAmdEdt_NavAnnotListView::HasStaleAnnotItems()
{
	




	if (NULL == m_pAmdEdtDoc) {
		return FALSE;
	}
	int nItems = m_lsPageItems.GetSize();
	for (int i = 0; i < nItems; i++) {
		CAmdEdt_PageAnnotViews* pItems = m_lsPageItems[i];
		if (NULL == pItems) {
			continue;
		}
		iAmdEdt_PageView* pPageView = m_pAmdEdtDoc->GetPageView(pItems->GetPageIndex());
		IPDF_AnnotList* pList = pPageView ? pPageView->GetAnnotList() : NULL;
		if (NULL == pList) {
			continue;	
		}
		int nAnnots = pItems->CountAnnotItem();
		for (int j = 0; j < nAnnots; j++) {
			CAmdEdt_AnnotItemView* pItem = pItems->GetAnnotItem(j);
			if (NULL == pItem) {
				continue;
			}
			IPDF_Annot* pAnnot = pItem->GetPDAnnot();
			BOOL bFound = FALSE;
			int nList = pList->Count();
			for (int k = 0; k < nList; k++) {
				if (pList->GetAnnot(k) == pAnnot) {
					bFound = TRUE;
					break;
				}
			}
			if (!bFound) {
				return TRUE;
			}
		}
	}
	return FALSE;
}

void CAmdEdt_NavAnnotListView::ReloadAnnotViews()
{
	if (m_bReloadingAnnotViews) {
		return;
	}
	m_bReloadingAnnotViews = TRUE;
	if (NULL == m_pBmpExpand) {
		LoadExpandIcons();
	}
	int nItems = m_lsPageItems.GetSize();
	for (int i = 0; i < nItems; i++) {
		if (m_lsPageItems[i]) {
			delete m_lsPageItems[i];
		}
	}
	m_lsPageItems.RemoveAll();
	BuildList();
	if (m_pTitleWnd) {
		m_pTitleWnd->OnAssocViewSelectedItem(m_lsPageItems.GetSize() > 0);
	}
	m_bReloadingAnnotViews = FALSE;
}

void CAmdEdt_NavAnnotListView::LayoutItems()
{
	
	if (!m_bReloadingAnnotViews && HasStaleAnnotItems()) {
		ReloadAnnotViews();
	}
	CDC* pDC = GetDC();
	CRect rcClient;
	this->GetClientRect(&rcClient);
	int top = rcClient.top + MARGIN_ANNOTITEM_V;
	int nItems = m_lsPageItems.GetSize();
	for (int i = 0; i < nItems; i++) {
		
		CAmdEdt_PageAnnotViews* pItems = m_lsPageItems[i];
		if (pItems) {
			int slider_width = 12;
			pItems->SetItemWidth(rcClient.Width() - slider_width);
			pItems->SetStartPos(pDC, 6, top);
			CRect rcItems = pItems->GetRect();
			top = rcItems.bottom + 1;
		}
	}
	ReleaseDC(pDC);
}
void CAmdEdt_NavAnnotListView::OnSize(UINT nType, int cx, int cy)
{
	CView::OnSize(nType, cx, cy);

	if (0 == cx || 0 == cy) {
		return;
	}

	LayoutItems();
	
}


void CAmdEdt_NavAnnotListView::OnLButtonDown(UINT nFlags, CPoint point)
{
	int nFind = m_lsSearchedItems.GetSize();
	if (nFind > 0) {
		for (int i = 0; i < nFind; i++) {
			CAmdEdt_AnnotItemView* p = m_lsSearchedItems.GetAt(i);
			if (p) {
				CRect rcItem = p->GetRect();
				rcItem.OffsetRect(0, m_nOffsetY2);
				if (!rcItem.PtInRect(point)) {
					continue;
				}
				p->SetPressed(TRUE);
				CRect rcItemBtn = p->GetBtnRect();
				rcItemBtn.OffsetRect(0, m_nOffsetY2);
				if (rcItemBtn.PtInRect(point)) {
					p->SetBtnPressed(TRUE);
					rcItemBtn.InflateRect(4, 4);
					InvalidateRect(rcItemBtn);
					return;
				}
			}
		}
		return;
	}
	
	int nItems = m_lsPageItems.GetSize();
	for (int i = 0; i < nItems; i++) {
		CAmdEdt_PageAnnotViews* pItems = m_lsPageItems[i];
		if (pItems) {
			CRect rcBtn = pItems->GetExpandBtnRect();
			rcBtn.OffsetRect(0, m_nOffsetY);
			if (rcBtn.PtInRect(point)) {

				if (!pItems->IsExpandBtnPressed()) {
					pItems->SetExpandBtnPressed(TRUE);
					rcBtn.InflateRect(4, 4);
					InvalidateRect(rcBtn);
					return;
				}
			}
		}
	}
	
	int iPage = -1;
	CAmdEdt_AnnotItemView* pAnnotItem = HitTestAnnotItem(point, iPage);
	if (pAnnotItem) {
		pAnnotItem->SetPressed(TRUE);
		CRect rcItemBtn = pAnnotItem->GetBtnRect();
		rcItemBtn.OffsetRect(0, m_nOffsetY);
		if (rcItemBtn.PtInRect(point)) {
			pAnnotItem->SetBtnPressed(TRUE);
			rcItemBtn.InflateRect(4, 4);
			InvalidateRect(rcItemBtn);
			return;
		}
	}

	CWnd::OnLButtonDown(nFlags, point);
}
void CAmdEdt_NavAnnotListView::ExpandItems(int iItems, BOOL bExpand)
{
	int nItemsHight = 0;
	CAmdEdt_PageAnnotViews* pClickedItem = m_lsPageItems[iItems];
	if (pClickedItem) {
		BOOL bExpand = pClickedItem->IsExpand();
		bExpand ? pClickedItem->Collage() : pClickedItem->Expand();
		nItemsHight = pClickedItem->GetItemsHeight();
	}
	if (nItemsHight != 0) {
		int nItems = m_lsPageItems.GetSize();
		if (iItems < nItems - 1) {
			for (int i = iItems + 1; i < nItems; i++) {
				CAmdEdt_PageAnnotViews* pItems = m_lsPageItems[i];
				if (pItems) {
					pItems->Offset(0, bExpand  ? nItemsHight : -nItemsHight);
				}
			}
		}
		this->Invalidate();
	}
	
}

void CAmdEdt_NavAnnotListView::OnLButtonUp(UINT nFlags, CPoint point)
{
	int nFind = m_lsSearchedItems.GetSize();
	if (nFind > 0) {
		for (int i = 0; i < nFind; i++) {
			CAmdEdt_AnnotItemView* p = m_lsSearchedItems.GetAt(i);
			if (p) {
				CRect rcItem = p->GetRect();
				rcItem.OffsetRect(0, m_nOffsetY2);
				if (!rcItem.PtInRect(point)) {
					continue;
				}
				CRect rcItemBtn = p->GetBtnRect();
				rcItemBtn.OffsetRect(0, m_nOffsetY2);
				if (rcItemBtn.PtInRect(point)) {
					



















					m_pPDFView->DeleteAnnot(p->m_iPage, p->GetPDAnnot());
					DeleteAnnotItem(p);
					this->Invalidate();
					return;
				}
				p->SetBtnPressed(FALSE);
				p->SetHovering(FALSE);
				rcItemBtn.InflateRect(4, 4);
				InvalidateRect(rcItemBtn);


				
				CRect rcInv;
				if (p && p->IsPressed()) {
					if (p != m_pSelItem2) {
						if (m_pSelItem2) {
							m_pSelItem2->SetCheck(FALSE);
							rcInv = m_pSelItem2->GetRect();
						}
						if (p) {
							p->SetCheck(TRUE);
							m_pSelItem2 = p;
							CRect rc = p->GetRect();
							rcInv.UnionRect(rc, rcInv);



							iAmdEdt_PageView* pView = m_pAmdEdtDoc->GetPageView(p->m_iPage);
							if (pView) {
								CStringA csType = GetAnnotHanlderParamTypes(p->GetPDAnnot()->GetType());
								m_pAmdEdtDoc->ClearSelection();
								CAmdEdt_AnnotHandlerParam param(p->GetPDAnnot(), pView);
								param.SetSelType(csType);
								m_pAmdEdtDoc->AddSelection(&param);
								pView->GetContainView()->InvalidateView();
							}
						}
						if (!rcInv.IsRectEmpty()) {
							rcInv.InflateRect(2, 2);
							rcInv.OffsetRect(0, m_nOffsetY);
							InvalidateRect(rcInv);
						}
					}
					p->SetPressed(FALSE);
				}
			}
		}
		return;
	}
	
	int nItems = m_lsPageItems.GetSize();
	for (int i = 0; i < nItems; i++) {
		CAmdEdt_PageAnnotViews* pItems = m_lsPageItems[i];
		if (pItems) {
			CRect rcBtn = pItems->GetExpandBtnRect();
			rcBtn.OffsetRect(0, m_nOffsetY);
			if (rcBtn.PtInRect(point)) {

				if (pItems->IsExpandBtnPressed()) {
					pItems->SetExpandBtnPressed(FALSE);
					
					
					
				}
			}
		}
	}

	for (int i = 0; i < nItems; i++) {
		CAmdEdt_PageAnnotViews* pItems = m_lsPageItems[i];
		if (pItems) {
			CRect rcBtn = pItems->GetExpandBtnRect();
			rcBtn.OffsetRect(0, m_nOffsetY);
			if (rcBtn.PtInRect(point)) {
				ExpandItems(i, !pItems->IsExpand());
				return;
			}
		}
	}
	
	int iPage = -1;
	CAmdEdt_AnnotItemView* pAnnotItem = HitTestAnnotItem(point, iPage);
	if (pAnnotItem) {
		CRect rcItemBtn = pAnnotItem->GetBtnRect();
		rcItemBtn.OffsetRect(0, m_nOffsetY);
		if (rcItemBtn.PtInRect(point)) {
			






















			m_pPDFView->DeleteAnnot(iPage, pAnnotItem->GetPDAnnot());
			DeleteAnnotItem(pAnnotItem);
			pAnnotItem->SetHovering(FALSE);
			this->Invalidate();
			return;
		}
		pAnnotItem->SetBtnPressed(FALSE);
		pAnnotItem->SetHovering(FALSE);
		rcItemBtn.InflateRect(4, 4);
		InvalidateRect(rcItemBtn);
		
	}
	
	CRect rcInv;
	if (pAnnotItem && pAnnotItem->IsPressed()) {
		if (pAnnotItem != m_pSelItem) {
			if (m_pSelItem) {
				m_pSelItem->SetCheck(FALSE);
				rcInv = m_pSelItem->GetRect();
			}
			if (pAnnotItem) {
				pAnnotItem->SetCheck(TRUE);
				m_pSelItem = pAnnotItem;
				CRect rc = pAnnotItem->GetRect();
				rcInv.UnionRect(rc, rcInv);
				
				

				iAmdEdt_PageView* pView = m_pAmdEdtDoc->GetPageView(iPage);
				if (pView) {
					CStringA csType = GetAnnotHanlderParamTypes(pAnnotItem->GetPDAnnot()->GetType());
					m_pAmdEdtDoc->ClearSelection();
					CAmdEdt_AnnotHandlerParam param(pAnnotItem->GetPDAnnot(), pView);
					param.SetSelType(csType);
					m_pAmdEdtDoc->AddSelection(&param);
					pView->GetContainView()->InvalidateView();
					
					PDSDK_FloatRect rcAnnot = pAnnotItem->GetPDAnnot()->GetRect();
					PDSDK_Dest d;
					d.page_index = iPage;
					d.zoom_mode = PDF_ZOOM_XYZ;
					d.dest[0] = rcAnnot.left;
					d.dest[1] = rcAnnot.top;
					d.dest[2] = pView->GetContainView()->GetZoomFactor();
					pView->GetContainView()->GotoPage(&d);
				}
			}
			if (!rcInv.IsRectEmpty()) {
				rcInv.InflateRect(2, 2);
				rcInv.OffsetRect(0, m_nOffsetY);
				InvalidateRect(rcInv);
			}
		}
		pAnnotItem->SetPressed(FALSE);
	}
	if (m_pTitleWnd) {
		m_pTitleWnd->OnAssocViewSelectedItem(m_pSelItem != NULL);
	}
	CWnd::OnLButtonUp(nFlags, point);
}

BOOL CAmdEdt_NavAnnotListView::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{
	int nFind = m_lsSearchedItems.GetSize();
	if (nFind > 0) {
		CRect rcClient;
		this->GetClientRect(rcClient);
		int nOffset = m_nOffsetY2;
		nOffset += zDelta;

		if (zDelta < 0) {
			CRect rcTail = m_lsSearchedItems[nFind - 1]->GetRect();
			if (rcTail.bottom > rcClient.bottom) {
				int nOffset = rcClient.bottom - rcTail.bottom - MARGIN_ANNOTITEM_V;
				m_nOffsetY2 -= rcClient.Height();
				if (m_nOffsetY2 < nOffset) {
					m_nOffsetY2 = nOffset;
				}
				this->Invalidate();
			}
		}
		else {
			if (m_nOffsetY2 < 0) {
				CRect rcHeader = m_lsSearchedItems[0]->GetRect();
				m_nOffsetY2 += zDelta;
				if (m_nOffsetY2 > 0) {
					m_nOffsetY2 = 0;
				}
				this->Invalidate();
			}

		}
		return CWnd::OnMouseWheel(nFlags, zDelta, pt);
	}


	int nItems = m_lsPageItems.GetSize();
	if (nItems > 0) {
		CRect rcClient;
		this->GetClientRect(rcClient);
		int nOffset = m_nOffsetY;
		nOffset += zDelta;
		
		if (zDelta < 0) {
			CRect rcTail = m_lsPageItems[nItems - 1]->GetRect();
			if (!m_lsPageItems[nItems - 1]->IsExpand()) {
				rcTail.bottom -= m_lsPageItems[nItems - 1]->GetItemsHeight();
			}
			if (rcTail.bottom > rcClient.bottom) {
				int nOffset = rcClient.bottom - rcTail.bottom - MARGIN_ANNOTITEM_V;
				m_nOffsetY -= rcClient.Height();
				if (m_nOffsetY < nOffset) {
					m_nOffsetY = nOffset;
				}
				this->Invalidate();
			}
		}
		else {
			if (m_nOffsetY < 0) {
				CRect rcHeader = m_lsPageItems[0]->GetRect();
				m_nOffsetY += zDelta;
				if (m_nOffsetY > 0) {
					m_nOffsetY = 0;
				}
				this->Invalidate();
			}
			
		}
		

	}
	
	return CWnd::OnMouseWheel(nFlags, zDelta, pt);
}

void CAmdEdt_NavAnnotListView::OnMouseMove(UINT nFlags, CPoint point)
{
	int nFind = m_lsSearchedItems.GetSize();
	if (nFind > 0) {
		CRect rcInv;
		for (int i = 0; i < nFind; i++) {
			CAmdEdt_AnnotItemView* p = m_lsSearchedItems.GetAt(i);
			if (p) {
				CRect rcItem = p->GetRect();
				rcItem.OffsetRect(0, m_nOffsetY2);
				if (rcItem.PtInRect(point)) {
					p->SetShowBtnFlag(TRUE);
					CRect rcBtn = p->GetBtnRect();
					rcBtn.OffsetRect(0, m_nOffsetY2);
					if (rcBtn.PtInRect(point)) {
						if (!p->IsBtnHovering()) {
							rcInv.UnionRect(rcInv, rcBtn);
						}
						p->SetBtnHovering(TRUE);
					}
					else {
						if (p->IsBtnHovering()) {
							rcInv.UnionRect(rcInv, rcBtn);
						}
						p->SetBtnHovering(FALSE);
					}
					if (p != m_pHoveringItem2) {
						if (m_pHoveringItem2) {
							m_pHoveringItem2->SetShowBtnFlag(FALSE);
							m_pHoveringItem2->SetBtnHovering(FALSE);
							m_pHoveringItem2->SetHovering(FALSE);
							CRect rc = m_pHoveringItem2->GetRect();
							rcInv.UnionRect(rc, rcInv);
							m_pHoveringItem2 = NULL;
						}
						if (p != m_pSelItem2) {
							if (m_pSelItem2) {
								m_pSelItem2->SetShowBtnFlag(FALSE);
								m_pSelItem2->SetBtnHovering(FALSE);
								CRect rc = m_pSelItem2->GetRect();
								rcInv.UnionRect(rc, rcInv);
							}
							if (p) {
								p->SetHovering(TRUE);
								m_pHoveringItem2 = p;
								CRect rc = p->GetRect();
								rcInv.UnionRect(rc, rcInv);
							}
						}
						else {
							if (m_pSelItem2) {
								CRect rc = m_pSelItem2->GetRect();
								rcInv.UnionRect(rc, rcInv);
							}
						}


					}
					if (!rcInv.IsRectEmpty()) {
						rcInv.OffsetRect(0, m_nOffsetY2);
						rcInv.InflateRect(2, 2);
						InvalidateRect(rcInv);
					}
					break;
				}
				
			}
			
		}
		return;
	}
	CRect rcInv;
	
	int nItems = m_lsPageItems.GetSize();
	for (int i = 0; i < nItems; i++) {
		CAmdEdt_PageAnnotViews* pItems = m_lsPageItems[i];
		if (pItems) {
			CRect rcBtn = pItems->GetExpandBtnRect();
			rcBtn.OffsetRect(0, m_nOffsetY);
			if (rcBtn.PtInRect(point)) {
				
				if (!pItems->IsExpandBtnHovering()) {
					pItems->SetExpandBtnHovering(TRUE);
					InvalidateRect(rcBtn);
					return;
				}
			}
			else {
				if (pItems->IsExpandBtnHovering()) {
					pItems->SetExpandBtnHovering(FALSE);
					InvalidateRect(rcBtn);
					return;
				}
				
			}
		}
	}

	
	int iPage = -1;
	CAmdEdt_AnnotItemView* pAnnotItem = HitTestAnnotItem(point, iPage);
	if (pAnnotItem) {
		pAnnotItem->SetShowBtnFlag(TRUE);
		CRect rcBtn = pAnnotItem->GetBtnRect();
		rcBtn.OffsetRect(0, m_nOffsetY);
		if (rcBtn.PtInRect(point)) {
			if (!pAnnotItem->IsBtnHovering()) {
				rcInv.UnionRect(rcInv, rcBtn);
			}
			pAnnotItem->SetBtnHovering(TRUE);
		}
		else {
			if (pAnnotItem->IsBtnHovering()) {
				rcInv.UnionRect(rcInv, rcBtn);
			}
			pAnnotItem->SetBtnHovering(FALSE);
		}
	}
	if (pAnnotItem != m_pHoveringItem) {
		if (m_pHoveringItem) {
			m_pHoveringItem->SetShowBtnFlag(FALSE);
			m_pHoveringItem->SetBtnHovering(FALSE);
			m_pHoveringItem->SetHovering(FALSE);
			CRect rc = m_pHoveringItem->GetRect();
			rcInv.UnionRect(rc, rcInv);
			m_pHoveringItem = NULL;
		}
		if (pAnnotItem != m_pSelItem) {
			if (m_pSelItem) {
				m_pSelItem->SetShowBtnFlag(FALSE);
				m_pSelItem->SetBtnHovering(FALSE);
				CRect rc = m_pSelItem->GetRect();
				rcInv.UnionRect(rc, rcInv);
			}
			if (pAnnotItem) {
				pAnnotItem->SetHovering(TRUE);
				m_pHoveringItem = pAnnotItem;
				CRect rc = pAnnotItem->GetRect();
				rcInv.UnionRect(rc, rcInv);
			}
		}
		else {
			if (m_pSelItem) {
				CRect rc = m_pSelItem->GetRect();
				rcInv.UnionRect(rc, rcInv);
			}
		}	
	}
	if (!rcInv.IsRectEmpty()) {
		rcInv.OffsetRect(0, m_nOffsetY);
		rcInv.InflateRect(2, 2);
		InvalidateRect(rcInv);
	}
	CWnd::OnMouseMove(nFlags, point);
	
}
void CAmdEdt_NavAnnotListView::OnRButtonDown(UINT nFlags, CPoint point)
{

}
void CAmdEdt_NavAnnotListView::OnRButtonUp(UINT nFlags, CPoint point)
{

}
LRESULT CAmdEdt_NavAnnotListView::OnMouseLeave(WPARAM wParam, LPARAM lParam)
{
	m_uStatus &= (~CBS_OVER);
	m_uStatus &= (~CBS_TRACKING);
	if (m_pHoveringItem) {
		m_pHoveringItem->SetHovering(FALSE);
		CRect rcInv = m_pHoveringItem->GetRect();
		rcInv.OffsetRect(0, m_nOffsetY);
		InvalidateRect(rcInv);
	}
	m_pHoveringItem = NULL;

	if (m_pHoveringItem2) {
		m_pHoveringItem2->SetHovering(FALSE);
		CRect rcInv = m_pHoveringItem2->GetRect();
		rcInv.OffsetRect(0, m_nOffsetY);
		InvalidateRect(rcInv);
	}
	m_pHoveringItem2 = NULL;
	return 0;
}
LRESULT CAmdEdt_NavAnnotListView::OnMouseHover(WPARAM wParam, LPARAM lParam)
{

	CWnd::OnMouseLeave();
	return 0;
}

IPDF_DIBitmap* CAmdEdt_NavAnnotListView::GetAnnotIcon(IPDF_Annot* pAnnot)
{
	if (NULL == pAnnot) {
		return NULL;
	}
	int nType = pAnnot->GetType();
	int iIcon = -1;
	switch (nType)
	{
	case ANNOT_TYPE_TEXT:
		iIcon = ICON_MAINTOOLS_ANNOT_STICKENOTE;
		break;
	case ANNOT_TYPE_FREETEXT:
		
		switch (pAnnot->GetFreeTextType()) {
		case 1:
			iIcon = ICON_MAINTOOLS_ANNOT_TYPEWRITER;
			break;
		case 2:
			iIcon = ICON_MAINTOOLS_ANNOT_CALLOUT;
			break;
		default:
			iIcon = ICON_MAINTOOLS_ANNOT_TEXTBOX;
			break;
		}
		break;
	case ANNOT_TYPE_LINE:
		iIcon = (pAnnot->GetMeasureType() == 1) ? ICON_MAINTOOLS_ANNOT_DISTANCE
			: ICON_MAINTOOLS_ANNOT_LINE;
		break;
	case ANNOT_TYPE_SQUARE:
		iIcon = ICON_MAINTOOLS_ANNOT_RECT;
		break;
	case ANNOT_TYPE_CIRCLE:
		iIcon = ICON_MAINTOOLS_ANNOT_OVAL;
		break;
	case ANNOT_TYPE_POLYGON:
		iIcon = (pAnnot->GetMeasureType() == 3) ? ICON_MAINTOOLS_ANNOT_AREA
			: ICON_MAINTOOLS_ANNOT_POLYGON;
		break;
	case ANNOT_TYPE_POLYLINE:
		iIcon = (pAnnot->GetMeasureType() == 2) ? ICON_MAINTOOLS_ANNOT_PERIMETER
			: ICON_MAINTOOLS_ANNOT_POLYLINE;
		break;
	case ANNOT_TYPE_INK:
		iIcon = ICON_MAINTOOLS_ANNOT_PENCIL;
		break;
	case ANNOT_TYPE_HIGHLIGHT:
		iIcon = ICON_MAINTOOLS_ANNOT_HILIGHT;
		break;
	case ANNOT_TYPE_UNDERLINE:
		iIcon = ICON_MAINTOOLS_ANNOT_UNDERLINE;
		break;
	case ANNOT_TYPE_STRIKEOUT:
		iIcon = ICON_MAINTOOLS_ANNOT_STRIKEOUT;
		break;
	default:
		break;
	}
	if (iIcon <= 0) {
		return NULL;
	}
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	
	pSkinMgr->LoadNavAnnotTypeIcons();
	return pSkinMgr->GetNavAnnotTypeIcon(iIcon);
}
void CAmdEdt_NavAnnotListView::LoadExpandIcons()
{
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	pSkinMgr->LoadNavAnnotsViewItemIcons();
	m_pBmpExpand = pSkinMgr->GetNavAnnotsViewItemIcon(ICON_NAVVIEW_ANNOTITEM_EXPAND);
	m_pBmpCollage = pSkinMgr->GetNavAnnotsViewItemIcon(ICON_NAVVIEW_ANNOTITEM_COLLOAGE);
	m_pBmpItemBtn = pSkinMgr->GetNavAnnotsViewItemIcon(ICON_NAVVIEW_ANNOTITEM_MOREBTN);
	int w = pSkinMgr->GetNavViewNoElementsWidth();
	m_pNoCommentsBmp = pSkinMgr->LoadPDFPage(IDR_PDF_NAVPANE_NOCMMT, 0, w, w);
	
}
CAmdEdt_PageAnnotViews* CAmdEdt_NavAnnotListView::HitTestPageItems(const CPoint& point)
{
	CAmdEdt_PageAnnotViews* pClickedItem = NULL;
	int nFind = m_lsSearchedItems.GetSize();
	if (nFind > 0) {
		return NULL;
	}
	int nItems = m_lsPageItems.GetSize();
	for (int i = 0; i < nItems; i++) {
		CAmdEdt_PageAnnotViews* pItems = m_lsPageItems[i];
		if (pItems && pItems->IsExpand()) {
			CRect rcItem = pItems->GetRect();
			rcItem.OffsetRect(0, m_nOffsetY);
			if (rcItem.PtInRect(point)) {
				pClickedItem = pItems;
				break;
			}
		}
	}
	return pClickedItem;
}
CAmdEdt_AnnotItemView* CAmdEdt_NavAnnotListView::HitTestAnnotItem(const CPoint& point, int& iPage)
{
	CAmdEdt_PageAnnotViews* pClickedItem = HitTestPageItems(point);
	if (pClickedItem && pClickedItem->IsExpand()) {
		iPage = pClickedItem->GetPageIndex();
		int nAnnots = pClickedItem->CountAnnotItem();
		for (int i = 0; i < nAnnots; i++) {
			CAmdEdt_AnnotItemView* pAnnotItem = pClickedItem->GetAnnotItem(i);
			if (pAnnotItem) {
				CRect rcAnnot = pAnnotItem->GetRect();
				rcAnnot.OffsetRect(0, m_nOffsetY);
				if (rcAnnot.PtInRect(point)) {
					return pAnnotItem;
				}
			}
		}
	}
	return NULL;
}
void CAmdEdt_NavAnnotListView::DeleteAnnotItem(CAmdEdt_AnnotItemView* pAnnotItem)
{
	IPDF_Annot* pPDAnnot = pAnnotItem->GetPDAnnot();
	
	int nFind = m_lsSearchedItems.GetSize();
	for (int i = 0; i < nFind; i++) {
		CAmdEdt_AnnotItemView* p = m_lsSearchedItems[i];
		if (p && p->GetPDAnnot() == pPDAnnot) {
			delete p;
			m_lsSearchedItems.RemoveAt(i);
			LayoutSearchedItems();
			break;
		}
	}
	int nBlock = m_lsPageItems.GetSize();
	for (int i = 0; i < nBlock; i++) {
		CAmdEdt_PageAnnotViews* pViews = m_lsPageItems.GetAt(i);
		if (pViews) {
			int nItems = pViews->CountAnnotItem();
			for (int j = 0; j < nItems; j++) {
				CAmdEdt_AnnotItemView* pItem = pViews->GetAnnotItem(j);
				if (pItem && pItem->GetPDAnnot() == pPDAnnot) {
					DeleteAnnotItem(pViews, pItem);
					return;
				}
			}
		}
	}
	
}
void CAmdEdt_NavAnnotListView::DeleteAnnotItem(CAmdEdt_PageAnnotViews* pVs, CAmdEdt_AnnotItemView* pAnnotItem)
{
	if (pVs && pAnnotItem) {
		pVs->DeleteItem(pAnnotItem);
		int nItems = pVs->CountAnnotItem();
		if (0 == nItems) {
			int nPageItems = m_lsPageItems.GetSize();
			for (int i = 0; i < nPageItems; i++) {
				CAmdEdt_PageAnnotViews* p = m_lsPageItems[i];
				if (p && p == pVs) {
					delete pVs;
					m_lsPageItems.RemoveAt(i);
					break;
				}
			}
		}
		LayoutItems();
	}
	
}

void CAmdEdt_NavAnnotListView::OnAddAnnot(int iPage, IPDF_Annot* pAnnot)
{
	CAmdEdt_PageAnnotViews* pFindPageItem = NULL;
	int iInsertAt = -1;
	int nPageItems = m_lsPageItems.GetSize();
	for (int i = 0; i < nPageItems; i++) {
		CAmdEdt_PageAnnotViews* p = m_lsPageItems[i];
		if (p && p->GetPageIndex() == iPage) {
			pFindPageItem = p;
			iInsertAt = i;
			break;
		}
		if (iInsertAt == -1 && p->GetPageIndex() > iPage) {
			iInsertAt = i;
		}
	}
	if (NULL == pFindPageItem) {
		CAmdEdt_PageAnnotViews* p = new CAmdEdt_PageAnnotViews(iPage);
		p->SetTitleFont(&m_fontPageTitle);
		p->LoadAnnots(m_pAmdEdtDoc, iPage);
		int n = p->CountAnnotItem();
		for (int i = 0; i < n; i++) {
			CAmdEdt_AnnotItemView* pItem = p->GetAnnotItem(i);
			if (pItem) {
				pItem->SetIcon(GetAnnotIcon(pItem->GetPDAnnot()));
				pItem->SetBtnBmp(m_pBmpItemBtn);
			}
			
		}
		p->SetFont(&m_fontItemContent, &m_fontItemTitle);
		p->SetExpandBtnBmps(m_pBmpExpand, m_pBmpCollage);

		if (iInsertAt == -1) {
			m_lsPageItems.Add(p);
		}
		else {
			m_lsPageItems.InsertAt(iInsertAt, p);
		}
	}
	else {
		CAmdEdt_AnnotItemView* pItem = new CAmdEdt_AnnotItemView(pAnnot);
		pFindPageItem->AppendItem(pItem);
		pItem->SetIcon(GetAnnotIcon(pItem->GetPDAnnot()));
		pItem->SetBtnBmp(m_pBmpItemBtn);
		pItem->SetFont(&m_fontItemContent, &m_fontItemTitle);
	}

	LayoutItems();
	this->Invalidate();
}
void CAmdEdt_NavAnnotListView::OnDelAnnot(int iPage, IPDF_Annot* pAnnot)
{

	int nPageItems = m_lsPageItems.GetSize();
	for (int i = 0; i < nPageItems; i++) {
		CAmdEdt_PageAnnotViews* p = m_lsPageItems[i];
		if (p && p->GetPageIndex() == iPage) {
			int nItems = p->CountAnnotItem();
			for (int j = 0; j < nItems; j++) {
				CAmdEdt_AnnotItemView* pItem = p->GetAnnotItem(j);
				if (pItem && pItem->GetPDAnnot() == pAnnot) {
					DeleteAnnotItem(pItem);
					break;
				}
			}
			
		}
	}
	if (m_pTitleWnd) {
		m_pTitleWnd->OnAssocViewSelectedItem(m_lsPageItems.GetSize() > 0);
	}
	this->Invalidate();
}
void CAmdEdt_NavAnnotListView::OnUpdateAnnotContent(int iPage, IPDF_Annot* pAnnot)
{
	LayoutItems();
	this->Invalidate();
}

void CAmdEdt_NavAnnotListView::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	
	if (nChar == VK_F11) {
		m_pPDFView->OnKeyDown(nChar, nRepCnt, nFlags);
	}
	else if (nChar == VK_ESCAPE) {
		m_pPDFView->OnKeyDown(nChar, nRepCnt, nFlags);
	}
	else if (nChar == VK_HOME) {
		m_nOffsetY = 0;
		this->Invalidate();
	}
	else if (nChar == VK_END) {
		CRect rcClient;
		this->GetClientRect(rcClient);
		int nItems = m_lsPageItems.GetSize();
		CRect rcTail = m_lsPageItems[nItems - 1]->GetRect();
		if (!m_lsPageItems[nItems - 1]->IsExpand()) {
			rcTail.bottom -= m_lsPageItems[nItems - 1]->GetItemsHeight();
		}
		if (rcTail.bottom > rcClient.bottom) {
			m_nOffsetY = rcClient.bottom - rcTail.bottom - MARGIN_ANNOTITEM_V;
			this->Invalidate();
		}
		
	}
	else if (nChar == VK_PRIOR) {
		
		CRect rcClient;
		this->GetClientRect(rcClient);
		m_nOffsetY += rcClient.Height();
		if(m_nOffsetY > 0)
		{
			m_nOffsetY = 0;
		}
		
		this->Invalidate();
	}
	else if (nChar == VK_NEXT) {
		CRect rcClient;
		this->GetClientRect(rcClient);
		int nItems = m_lsPageItems.GetSize();
		CRect rcTail = m_lsPageItems[nItems - 1]->GetRect();
		if (!m_lsPageItems[nItems - 1]->IsExpand()) {
			rcTail.bottom -= m_lsPageItems[nItems - 1]->GetItemsHeight();
		}
		if (rcTail.bottom > rcClient.bottom) {
			int nOffset = rcClient.bottom - rcTail.bottom - MARGIN_ANNOTITEM_V;
			m_nOffsetY -= rcClient.Height();
			if (m_nOffsetY < nOffset) {
				m_nOffsetY = nOffset;
			}
			this->Invalidate();
		}
		

	}
	else if (nChar == VK_DOWN) {
		CRect rcClient;
		this->GetClientRect(rcClient);
		int nOffset = m_nOffsetY;
		nOffset -= 10;
		int nItems = m_lsPageItems.GetSize();
		CRect rcTail = m_lsPageItems[nItems - 1]->GetRect();
		if (!m_lsPageItems[nItems - 1]->IsExpand()) {
			rcTail.bottom -= m_lsPageItems[nItems - 1]->GetItemsHeight();
		}
		rcTail.OffsetRect(0, nOffset);
		int dy = rcTail.bottom - rcClient.bottom + MARGIN_ANNOTITEM_V;
		if (dy >= 0) {
			m_nOffsetY -= 10;
			this->Invalidate();
		}
	}
	else if (nChar == VK_UP) {
		if (m_nOffsetY < 0) {
			m_nOffsetY += 10;
			if (m_nOffsetY > 0) {
				m_nOffsetY = 0;
			}
			this->Invalidate();
		}
		
	}
	else {
		if (nChar == L'P') {
			BOOL bC = (HIBYTE(::GetKeyState(VK_CONTROL)) != 0);
			if (bC) {
				m_pPDFView->OnFilePrint();
			}
		}
	}
	CView::OnKeyDown(nChar, nRepCnt, nFlags);
}

void CAmdEdt_NavAnnotListView::OnShowWindow(BOOL bShow, UINT nStatus)
{
	CView::OnShowWindow(bShow, nStatus);

	if (bShow) {
		OnInitialUpdate();
	}
}

void CAmdEdt_NavAnnotListView::OnSearch(CString& csSearch)
{
	m_pHoveringItem = NULL;
	m_pSelItem = NULL;
	m_pHoveringItem2 = NULL;
	m_pSelItem2 = NULL;
	ClearSearchedItems();
	int nViews = m_lsPageItems.GetSize();
	for (int i = 0; i < nViews; i++) {
		CAmdEdt_PageAnnotViews* p = m_lsPageItems.GetAt(i);
		if (p) {
			int nItems = p->CountAnnotItem();
			for (int j = 0; j < nItems; j++) {
				CAmdEdt_AnnotItemView* pItem = p->GetAnnotItem(j);
				if (pItem) {
					CString csCon = pItem->GetPDAnnot()->GetContents();
					if (csCon.FindOneOf(csSearch) >= 0) {
						CAmdEdt_AnnotItemView* pCopy = new CAmdEdt_AnnotItemView(pItem->GetPDAnnot());
						pCopy->Copy(pItem);
						pCopy->m_iPage = p->GetPageIndex();
						m_lsSearchedItems.Add(pCopy);
					}
				}
				
			}
		}
	}
	LayoutSearchedItems();
	this->Invalidate();
}
void CAmdEdt_NavAnnotListView::OnCancelSearch()
{
	m_pHoveringItem = NULL;
	m_pSelItem = NULL;
	m_pHoveringItem2 = NULL;
	m_pSelItem2 = NULL;
	ClearSearchedItems();
	this->Invalidate();
}
void CAmdEdt_NavAnnotListView::ClearSearchedItems() {
	int nItems = m_lsSearchedItems.GetSize();
	for (int i = 0; i < nItems; i++) {
		CAmdEdt_AnnotItemView* pItem = m_lsSearchedItems.GetAt(i);
		if (pItem) {
			delete pItem;
		}
	}
	m_lsSearchedItems.RemoveAll();
}
void CAmdEdt_NavAnnotListView::LayoutSearchedItems()
{
	CRect rcClient;
	this->GetClientRect(&rcClient);
	int top = rcClient.top + MARGIN_ANNOTITEM_V;

	int nItems = m_lsSearchedItems.GetSize();
	for (int i = 0; i < nItems; i++) {
		CAmdEdt_AnnotItemView* pItem = m_lsSearchedItems.GetAt(i);
		if (pItem) {
			CRect rcItem = pItem->GetRect();
			rcItem.OffsetRect(0, top - rcItem.top);
			top = rcItem.bottom;
			pItem->SetRect(rcItem);
		}
	}
}

void CAmdEdt_NavAnnotListView::FreeAnnotViews()
{
	int nItems = m_lsPageItems.GetSize();
	for (int i = 0; i < nItems; i++) {
		CAmdEdt_PageAnnotViews* pItems = m_lsPageItems[i];
		if (pItems) {
			delete pItems;
		}
	}
	m_lsPageItems.RemoveAll();
	m_bAnnotListLoaded = FALSE;
}
void CAmdEdt_NavAnnotListView::OnBeforeInsertPages(iAmdEdt_Document *pDoc, int nInsertAt, int nCount){}
void CAmdEdt_NavAnnotListView::OnAfterInsertPages(iAmdEdt_Document *pDoc, int nInsertAt, int nCount){
	FreeAnnotViews();
}
void CAmdEdt_NavAnnotListView::OnBeforeDeletePages(iAmdEdt_Document *pDoc, int nStart, int nCount){}
void CAmdEdt_NavAnnotListView::OnAfterDeletePages(iAmdEdt_Document *pDoc, int nStart, int nCount) { FreeAnnotViews(); }
void CAmdEdt_NavAnnotListView::OnBeforeReplacePages(iAmdEdt_Document *pDoc, int nStart, const IPDF_Document* pSrcDoc, const CUIntArray &arrSrcPages){}
void CAmdEdt_NavAnnotListView::OnAfterReplacePages(iAmdEdt_Document *pDoc, int nStart, const IPDF_Document* pSrcDoc, const CUIntArray &arrSrcPages) { FreeAnnotViews(); }
void CAmdEdt_NavAnnotListView::OnBeforeSwapTwoPage(iAmdEdt_Document *pDoc, int iPage1, int iPage2){}
void CAmdEdt_NavAnnotListView::OnAfterSwapTwoPage(iAmdEdt_Document *pDoc, int iPage1, int iPage2) { FreeAnnotViews(); }
void CAmdEdt_NavAnnotListView::OnBeforeRotatePage(iAmdEdt_Document *pDoc, int iPage, int nRotate){}
void CAmdEdt_NavAnnotListView::OnAfterRotatePage(iAmdEdt_Document *pDoc, int iPage, int nRotate) { ReloadAnnotViews(); this->Invalidate(); }
void CAmdEdt_NavAnnotListView::OnBeforeResizePage(iAmdEdt_Document *pDoc, int iPage, const PDSDK_FloatRect *pMediaBox, const PDSDK_FloatRect *pCropBox){}
void CAmdEdt_NavAnnotListView::OnAfterResizePage(iAmdEdt_Document *pDoc, int iPage, const PDSDK_FloatRect *pMediaBox, const PDSDK_FloatRect *pCropBox) { ReloadAnnotViews(); this->Invalidate(); }
void CAmdEdt_NavAnnotListView::OnBeforeExtractPage(iAmdEdt_Document *pDoc, const CUIntArray &arrSrcPages, IPDF_Document* pDstDoc){}
void CAmdEdt_NavAnnotListView::OnAfterExtractPage(iAmdEdt_Document *pDoc, const CUIntArray &arrSrcPages, IPDF_Document* pDstDoc){}
void CAmdEdt_NavAnnotListView::OnBeforeModifyPageAttr(iAmdEdt_Document *pDoc, int nStart, int nCount){}
void CAmdEdt_NavAnnotListView::OnAfterModifyPageAttr(iAmdEdt_Document *pDoc, int nStart, int nCount){}
void CAmdEdt_NavAnnotListView::OnBeforeMovePages(iAmdEdt_Document *pDoc, int nMoveTo, const CUIntArray& pArrToMove){}
void CAmdEdt_NavAnnotListView::OnAfterMovePages(iAmdEdt_Document *pDoc, int nMoveTo, const CUIntArray& pArrToMove) { FreeAnnotViews(); }
void CAmdEdt_NavAnnotListView::OnAfterPageDictInserted(IPDF_Document *pDestDoc, int nInsertAt, IPDF_Document *pSrcDoc, const CUIntArray &arrSrcPages, BOOL bEntireDoc) { FreeAnnotViews(); }

