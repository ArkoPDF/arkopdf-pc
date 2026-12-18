#include "pch.h"
#include "../pdfnavpanel.h"
#include "../showview.h"
#include "../pdfview.h"


#include "../framework.h"


#ifndef SHARED_HANDLERS
#include "../AmindPDF.h"
#endif

#include "../AmindPDFDoc.h"

#include "../Amd_Language.h"
#include "../Resource.h"
#include "catalogview.h"
#include "../Utilities.h"
#include "../pdfnavpanel.h"
#include "../toolpane/maintoolpane_btns.h"
#include "../ui_style.h"
#include "../SkinMgr/SkinMgr.h"
#include "../widgets/menu.h"




CAmdEdt_CatalogTitleWnd::CAmdEdt_CatalogTitleWnd() {
	m_pCurMouseOverBtn = NULL;
	m_pCurSelBtn = NULL;
	m_nFontSize = 22;
}
CAmdEdt_CatalogTitleWnd::~CAmdEdt_CatalogTitleWnd() {

}
BEGIN_MESSAGE_MAP(CAmdEdt_CatalogTitleWnd, CAmdEdt_NavTitleWnd)
	ON_WM_LBUTTONUP()
	ON_WM_KEYDOWN()
	ON_WM_LBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_WM_PAINT()
	ON_WM_ERASEBKGND()
	ON_WM_MOUSELEAVE()
	ON_WM_CREATE()
	ON_WM_SIZE()
	ON_COMMAND(ID_EDITCATALOGITEM_DELETE, OnEditcatalogitemDelete)
	ON_COMMAND(ID_EDITCATALOGITEM_RENAME, OnEditcatalogitemRename)
	ON_COMMAND(ID_EDITCATALOGITEM_ADDITEM, OnEditcatalogitemAdditem)
	ON_COMMAND(ID_EDITCATALOGITEM_ADDCHILD, OnEditcatalogitemAddchild)
	ON_COMMAND(ID_EDITCATALOGITEM_SETDESTINATION, OnEditcatalogitemSetdestination)

	ON_COMMAND(ID_NAV_DEL_BOOKMARK, OnEditcatalogitemDelete)
	ON_COMMAND(ID_NAV_RENAME_BOOKMARK, OnEditcatalogitemRename)
	ON_COMMAND(ID_NAV_ADD_BOOKMARK, OnEditcatalogitemAdditem)
	ON_COMMAND(ID_NAV_ZOOMIN_BOOKMARK, OnZoominBookmark)
	ON_COMMAND(ID_NAV_ZOOMOUT_BOOKMARK, OnZoomoutBookmark)
END_MESSAGE_MAP()

void CAmdEdt_CatalogTitleWnd::OnZoominBookmark()
{
	if (m_nFontSize == 32) {
		return;
	}
	CAmdEdt_MainToolBtn* pBtn = (CAmdEdt_MainToolBtn*)m_pToolGroup->GetBtnByCmdID(ID_NAV_ZOOMIN_BOOKMARK);
	m_nFontSize += 2;
	if (m_nFontSize > 32) {
		m_nFontSize = 32;
		
		if (pBtn) {
			pBtn->EnableButton(FALSE);
		}
	}
	else {
		pBtn->EnableButton(TRUE);
	}

}
void CAmdEdt_CatalogTitleWnd::OnZoomoutBookmark()
{
	if (m_nFontSize == 22) {
		return;
	}
	CAmdEdt_MainToolBtn* pBtn = (CAmdEdt_MainToolBtn*)m_pToolGroup->GetBtnByCmdID(ID_NAV_ZOOMOUT_BOOKMARK);
	m_nFontSize -= 2;
	if (m_nFontSize < 22) {
		m_nFontSize = 22;

		if (pBtn) {
			pBtn->EnableButton(FALSE);
		}
	}
	else {
		pBtn->EnableButton(TRUE);
	}

}
void CAmdEdt_CatalogTitleWnd::OnEditcatalogitemDelete()
{
	((CAmdEdt_TreeCtrl2*)m_pAssocWnd)->OnEditcatalogitemDelete();
}
void CAmdEdt_CatalogTitleWnd::OnEditcatalogitemRename()
{
	((CAmdEdt_TreeCtrl2*)m_pAssocWnd)->OnEditcatalogitemRename();
}
void CAmdEdt_CatalogTitleWnd::OnEditcatalogitemAdditem()
{
	((CAmdEdt_TreeCtrl2*)m_pAssocWnd)->OnEditcatalogitemAdditem();
}
void CAmdEdt_CatalogTitleWnd::OnEditcatalogitemAddchild()
{
	((CAmdEdt_TreeCtrl2*)m_pAssocWnd)->OnEditcatalogitemAddchild();
}
void CAmdEdt_CatalogTitleWnd::OnEditcatalogitemSetdestination()
{
	((CAmdEdt_TreeCtrl2*)m_pAssocWnd)->OnEditcatalogitemSetdestination();
}
void CAmdEdt_CatalogTitleWnd::CreatWnd(CWnd* pParent, const CString& csTitle, const CRect& rcWnd)
{

}

void CAmdEdt_CatalogTitleWnd::OnLButtonUp(UINT nFlags, CPoint point)
{
	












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


void CAmdEdt_CatalogTitleWnd::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	

	CWnd::OnKeyDown(nChar, nRepCnt, nFlags);
}


void CAmdEdt_CatalogTitleWnd::OnLButtonDown(UINT nFlags, CPoint point)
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
	CWnd::OnLButtonDown(nFlags, point);
}

CAmdEdt_MainToolBtn* CAmdEdt_CatalogTitleWnd::HitTestBtns(const CPoint& point) {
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

void CAmdEdt_CatalogTitleWnd::OnAssocViewSelectedItem(BOOL bSel)
{
	m_bAssocViewItemSelected = bSel;
	int nBtns = m_pToolGroup->GetBtnCount();
	for (int i = 0; i < nBtns; i++) {
		CAmdEdt_MainToolBtn* pBtn = (CAmdEdt_MainToolBtn*)m_pToolGroup->GetBtn(i);
		if (pBtn && (pBtn->GetCmdID() == ID_NAV_RENAME_BOOKMARK)
			|| pBtn->GetCmdID() == ID_NAV_DEL_BOOKMARK) {
			pBtn->EnableButton(bSel);
		}
	}
}
void CAmdEdt_CatalogTitleWnd::OnMouseMove(UINT nFlags, CPoint point)
{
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
	








	CWnd::OnMouseMove(nFlags, point);
}


void CAmdEdt_CatalogTitleWnd::OnPaint()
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

	if (!m_csTitle.IsEmpty()) {
		CRect rcText = rcClient;
		rcText.left = rcClient.left + NAV_TITLE_BAR_HMAGIN;
		rcText.top += NAVE_TITLE_BAR_VMARGIN;
		rcText.bottom = rcClient.top + NAV_TITLE_BAR_HEIGHT;
		if (m_pToolGroup) {
			CRect rcGroup = m_pToolGroup->GetRect();
			rcText.bottom = rcGroup.top - 1;
		}
		RectF rc;
		rc.X = rcText.left; rc.Y = rcText.top; rc.Width = rcText.Width(); rc.Height = rcText.Height();
		CSkinMgr::DrawText(g, m_csTitle, rc, FALSE, FALSE, TRUE, pSkinMgr->m_clrText61,
			pSkinMgr->m_csFontMain, pSkinMgr->m_fMainBarFontSize, FontStyleRegular);
	}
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

void CAmdEdt_CatalogTitleWnd::CalcSize(int& width, int& height)
{
	height = NAVE_TITLE_BAR_VMARGIN;
	height += NAV_TITLE_BAR_HEIGHT;
	height += NAV_TITLE_BAR_VSPACE;
	if (m_pToolGroup) {
		m_pToolGroup->SetFixedWidth(width);
		m_pToolGroup->SetStartPos(CPoint(NAV_TITLE_BAR_HMAGIN, height), TRUE);
		CRect rcGroup = m_pToolGroup->GetRect();
		height += rcGroup.Height();
		height += NAVE_TITLE_BAR_VMARGIN;
		
	}

}
BOOL CAmdEdt_CatalogTitleWnd::OnEraseBkgnd(CDC* pDC)
{
	
	return TRUE;
	
}


static _NavPaneTitleBtn g_NavBookmarkTitleBtns[] = {
	{ID_NAVPANEL_OPTION, IDS_NAVPANEL_OPTION_TIP, ICON_NAVBAR_OUTLINE_MENU, 0},
	{ID_NAV_ADD_BOOKMARK,  IDS_NAV_ADD_BOOKMARK_TIP, ICON_NAVBAR_OUTLINE_ADD, ICON_NAVBAR_OUTLINE_ADD_COLD},
	{ID_NAV_RENAME_BOOKMARK,  IDS_NAV_RENAME_BOOKMARK_TIP, ICON_NAVBAR_OUTLINE_RENAME, ICON_NAVBAR_OUTLINE_RENAME_COLD},
	{ID_NAV_DEL_BOOKMARK,  IDS_NAV_DEL_BOOKMARK_TIP, ICON_NAVBAR_OUTLINE_DELETE, ICON_NAVBAR_OUTLINE_DELETE_COLD},


};
int CAmdEdt_CatalogTitleWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (-1 == CWnd::OnCreate(lpCreateStruct)) {
		return -1;
	}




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
	pSkinMgr->LoadNavOutlineViewToolbarIcons();

	m_pToolGroup = new CAmdEdt_MainToolGroup(this, FALSE);
	m_pToolGroup->ShowTitle(FALSE);
	int nBtns = sizeof(g_NavBookmarkTitleBtns) / sizeof(_NavPaneTitleBtn);
	for (int i = 0; i < nBtns; i++) {
		CString csTip;
		if (g_NavBookmarkTitleBtns[i].uTipID > 0) {
			csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", g_NavBookmarkTitleBtns[i].uTipID);
		}
		CAmdEdt_MainToolBtn* pBtn = new CAmdEdt_MainToolBtn;
	
	
		pBtn->CreateButton(L"", csTip, CRect(0, 0, 0, 0), this, this, L"", g_NavBookmarkTitleBtns[i].uCmdID);
		pBtn->SetBgClr(pSkinMgr->m_clrNavViewTitleWndBg);
		pBtn->SetHoveringBg(pSkinMgr->m_clrNavViewTitleBtnHovering);
		pBtn->SetSelBgClr(pSkinMgr->m_clrNavViewTitleBtnSelected);
		pBtn->SetBmps(pSkinMgr->GetNavOutlineViewToolbarIcon(g_NavBookmarkTitleBtns[i].uBmpID),
			pSkinMgr->GetNavOutlineViewToolbarIcon(g_NavBookmarkTitleBtns[i].uBmpColdID));
		pBtn->UseBkg(TRUE, TRUE);
		m_pToolGroup->AddBtn(pBtn, g_NavBookmarkTitleBtns[i].uCmdID);
		if (ID_NAVPANEL_OPTION == g_NavBookmarkTitleBtns[i].uCmdID) {
			pBtn->SetMenuID(IDR_MENU_EDITCATALOGITEM);
			pBtn->m_bShowMenuInTitleBar = FALSE;
			pBtn->m_bShowMenuInMainFrame = FALSE;
		}
	}
	OnAssocViewSelectedItem(FALSE);
	return 0;
}
void CAmdEdt_CatalogTitleWnd::OnSize(UINT nType, int cx, int cy)
{
	if (0 == cx || 0 == cy) {
		return;
	}
	CRect rcClient;
	GetClientRect(&rcClient);
	int height = NAVE_TITLE_BAR_VMARGIN; 
	height += NAV_TITLE_BAR_HEIGHT;
	height += NAV_TITLE_BAR_VSPACE;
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



BEGIN_MESSAGE_MAP(CAmdEdit_TreeCtrlEdit, CEdit)

ON_WM_SETFOCUS()
ON_WM_KILLFOCUS()
ON_WM_TIMER()

END_MESSAGE_MAP()

BOOL CAmdEdit_TreeCtrlEdit::PreTranslateMessage(MSG* pMsg)
{
	if (pMsg->message == WM_KEYDOWN) {
		if (pMsg->wParam == VK_RETURN) {
			this->GetParent()->SendMessage(WM_BK_EDIT_ITEM_END, 0, 0);
			return TRUE;
		}
		
	}
	return CEdit::PreTranslateMessage(pMsg);
}
void CAmdEdit_TreeCtrlEdit::OnWindowPosChanging(WINDOWPOS* lpwndpos)
{
	CRect rect;
	this->GetParent()->GetClientRect(&rect);
	lpwndpos->cx = rect.Width() - lpwndpos->x - 2;
	CEdit::OnWindowPosChanging(lpwndpos);
}
void CAmdEdit_TreeCtrlEdit::OnSetFocus(CWnd* pOldWnd)
{
	KillTimer(1);
	CEdit::OnSetFocus(pOldWnd);
	
}
void CAmdEdit_TreeCtrlEdit::OnKillFocus(CWnd* pNewWnd)
{
	if (NULL == pNewWnd || pNewWnd->GetSafeHwnd() != this->GetSafeHwnd()) {
		





		SetTimer(1, 10, nullptr);
	}
	
	CEdit::OnKillFocus(pNewWnd);
}
void CAmdEdit_TreeCtrlEdit::OnTimer(UINT_PTR nIDEvent)
{
	if (nIDEvent == 1)
	{
		KillTimer(1);

		
		CWnd* pParent = GetParent();
		if (pParent) {
			pParent->PostMessage(WM_BK_EDIT_ITEM_END, 0, 1);
		}
	}
	CEdit::OnTimer(nIDEvent);
}


CAmdEdt_SetDestDlg::CAmdEdt_SetDestDlg(CWnd* pParent) : CDialogEx(CAmdEdt_SetDestDlg::IDD, pParent)
{
	m_pCmdTargetWnd = NULL;
	m_pDestCtrl = NULL;

	m_iDestPage = -1;
	m_fZoom = 0;
	m_xStart = 0;
	m_yStart = 0;
	m_pAnnot = NULL;
	m_pPageView = NULL;
	m_pAnnotUndoItem = NULL;
	m_bModifyAnnot = FALSE;

	m_hBg = NULL;
	m_pBmpIcon = NULL;
	m_bClickCloseBtn = FALSE;
	m_bHoverCloseBtn = FALSE;
	m_nTitleHeight = 42;
	m_nFrameWidth = 4;
	m_bNCHovering = FALSE;
	m_bNCTracking = FALSE;
	m_bNcLBtnDown = FALSE;
}

BEGIN_MESSAGE_MAP(CAmdEdt_SetDestDlg, CDialogEx)
	
	ON_WM_DESTROY()
	ON_WM_MOUSEWHEEL()
	ON_WM_CTLCOLOR()
	ON_WM_DESTROY()
	ON_WM_PAINT()
	ON_WM_SIZE()
	ON_WM_NCLBUTTONDOWN()
	ON_WM_NCLBUTTONUP()
	ON_WM_NCRBUTTONUP()
	ON_WM_NCRBUTTONDOWN()
	ON_WM_NCMOUSEMOVE()
	ON_WM_NCMOUSEHOVER()
	ON_WM_NCMOUSELEAVE()
	ON_WM_NCLBUTTONDBLCLK()
	ON_WM_NCCREATE()
	ON_WM_NCPAINT()
	ON_WM_NCCALCSIZE()
	ON_WM_NCACTIVATE()
	ON_WM_NCHITTEST()
		
END_MESSAGE_MAP()
void CAmdEdt_SetDestDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	
		

	
	DDX_Control(pDX, IDOK, m_btnOK);
	DDX_Control(pDX, IDCANCEL, m_btnCancel);
}

HBRUSH CAmdEdt_SetDestDlg::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
{
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CRect rcClient;
	pWnd->GetClientRect(rcClient);
	if (nCtlColor == CTLCOLOR_STATIC) {
		pDC->FillSolidRect(rcClient, pSkinMgr->m_clrDlgBg.ToCOLORREF());
	}
	else if (nCtlColor == CTLCOLOR_EDIT) {
		pDC->SetTextColor(pSkinMgr->m_clrText91.ToCOLORREF());
		return CSkinMgr::Get()->ApplyDlgField(pDC, pWnd->IsWindowEnabled());

	}
	if (NULL == m_hBg) {
		m_hBg = ::CreateSolidBrush(pSkinMgr->m_clrDlgBg.ToCOLORREF());
	}
	return m_hBg;
}

void CAmdEdt_SetDestDlg::OnPaint()
{
	CPaintDC dc(this); 
	CRect rcClient;
	GetClientRect(&rcClient);
	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(&dc, rcClient.Width(), rcClient.Height());
	memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);
	
	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality); 


	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CSkinMgr::FilleRect(g, rcClient, pSkinMgr->m_clrDlgBg);
	

	

	
	{
		int y = rcClient.top;
		CSkinMgr::DrawLine(g, pSkinMgr->m_clrDlgTitleSep, 2, rcClient.left, y, rcClient.right, y);
	}
	
	if (m_pBmpIcon) {
		IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
		if (pWinDC) {
			pWinDC->Attach(memDC.GetSafeHdc());
			CRect rcPic;
			GetDlgItem(IDC_STATIC_ICON)->GetWindowRect(&rcPic);
			ScreenToClient(&rcPic);
			int left = rcPic.left + (rcPic.Width() - m_pBmpIcon->GetWidth()) / 2;
			int top = rcPic.top + (rcPic.Height() - m_pBmpIcon->GetHeight()) / 2;
			pWinDC->SetDIBits(m_pBmpIcon, left, top);
			pWinDC->Release();
		}
	}

	
	UINT uStcs[] = { IDC_STATIC_SETDESTPROMPT };
	for (int i = 0; i < sizeof(uStcs) / sizeof(UINT); i++) {
		CRect rc;
		GetDlgItem(uStcs[i])->GetWindowRect(&rc);
		ScreenToClient(&rc);
		CString cs;
		GetDlgItemText(uStcs[i], cs);
		CSkinMgr::FilleRect(g, rc, pSkinMgr->m_clrDlgBg);
		RectF rf; rf.X = rc.left; rf.Width = rc.Width(); rf.Y = rc.top; rf.Height = rc.Height();
		CSkinMgr::DrawText(g, cs, rf, FALSE, FALSE, FALSE,
			pSkinMgr->m_clrText91, pSkinMgr->m_csFontMain, 12 * 0.75f, FontStyleRegular, FALSE, TRUE);

	}
	
	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	memBmp.DeleteObject();
	memDC.DeleteDC();
}


LRESULT CAmdEdt_SetDestDlg::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if (message == 0x125) {
		OnNcPaint();
	}

	if (message == 0x00AE ||
		message == 0x00AF)
	{
		OnNcPaint();
		return 0;
	}

	return CDialogEx::WindowProc(message, wParam, lParam);
}
void CAmdEdt_SetDestDlg::OnNcPaint()
{
	
	CWindowDC dc(this);

	CDC MemDC;
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	
	CRect rcWindow;
	GetWindowRect(&rcWindow);
	rcWindow.OffsetRect(-rcWindow.left, -rcWindow.top);


	CRect rcClient;
	GetClientRect(&rcClient);

	
	rcClient.OffsetRect(m_nFrameWidth, m_nTitleHeight);
	dc.ExcludeClipRect(rcClient.left, rcClient.top,
		rcClient.right, rcClient.bottom);


	MemDC.CreateCompatibleDC(&dc);

	CBitmap bmp;
	bmp.CreateCompatibleBitmap(&dc, rcWindow.Width(), rcWindow.Height());
	CBitmap* pOldBmp = MemDC.SelectObject(&bmp);
	MemDC.SetBkMode(TRANSPARENT);


	Gdiplus::Graphics graphics(MemDC.GetSafeHdc());
	graphics.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	pWinDC->Attach(MemDC.GetSafeHdc());


	RectF destRect;
	SolidBrush br_bg(CSkinMgr::Get()->m_clrDlgTitleBarBg);

	destRect.X = 0;
	destRect.Y = 0;
	destRect.Width = rcWindow.Width();
	destRect.Height = rcWindow.Height();
	graphics.FillRectangle(&br_bg, destRect);
	
	
	
		
	{
		CString csTitle;
		GetWindowText(csTitle);
		CRect rcText(rcWindow.left + 32, rcWindow.top + m_nFrameWidth, rcWindow.right, rcWindow.top + m_nFrameWidth + m_nTitleHeight);

		RectF rf; rf.X = rcText.left; rf.Width = rcText.Width();
		rf.Y = rcText.top; rf.Height = rcText.Height();
		CSkinMgr::DrawText(graphics, csTitle, rf, FALSE, TRUE, TRUE, pSkinMgr->m_clrText36,
			pSkinMgr->m_csFontMain, 14 * 0.75f, FontStyleBold);
	}
	
	{
		CSkinMgr::DrawRoundRect(graphics, rcWindow, 6, 1, CSkinMgr::Get()->m_clrDlgBlockBorder.ToCOLORREF(), FALSE, 0);
	}
	
	{
		int nMargin = 20;
		int nBtnSize = 24;
		m_rcCloseBtn = CRect(rcWindow.right - nMargin - nBtnSize, rcWindow.top - 5, rcWindow.right - nMargin, rcWindow.top + nBtnSize - 5);
		int nTitleHeight = m_nFrameWidth * 2 + m_nTitleHeight;
		int dy = (nTitleHeight - m_rcCloseBtn.Height()) / 2;
		if (dy > 0) {
			m_rcCloseBtn.OffsetRect(0, dy);
		}
		COLORREF clrbg = m_bHoverCloseBtn ? CSkinMgr::Get()->m_clrDlgBtnHov.ToCOLORREF() : CSkinMgr::Get()->m_clrDlgBg.ToCOLORREF();
		CPen pen;
		pen.CreatePen(PS_SOLID, 1, clrbg);
		CPen* pOldPen = MemDC.SelectObject(&pen);
		CBrush br;
		br.CreateSolidBrush(clrbg);
		CBrush* pOldBr = (CBrush*)MemDC.SelectObject(&br);
		MemDC.RoundRect(&m_rcCloseBtn, CPoint(6, 6));

		
		CRect rcInner = m_rcCloseBtn;
		rcInner.DeflateRect(6, 6);
		Point pt1, pt2, pt3, pt4;
		pt1.X = rcInner.left; pt1.Y = rcInner.top;
		pt2.X = rcInner.right; pt2.Y = rcInner.bottom;
		pt3.X = rcInner.left; pt3.Y = rcInner.bottom;
		pt4.X = rcInner.right; pt4.Y = rcInner.top;

		Pen p2(m_bHoverCloseBtn ? CSkinMgr::Get()->m_clrDlgCloseBtnHov : CSkinMgr::Get()->m_clrDlgCloseBtn, 2);
		graphics.DrawLine(&p2, pt1, pt2);
		graphics.DrawLine(&p2, pt3, pt4);

		MemDC.SelectObject(pOldPen);
		MemDC.SelectObject(pOldBr);
		pen.DeleteObject();
		br.DeleteObject();
	}
	










	dc.BitBlt(0, 0, rcWindow.Width(), rcWindow.Height(), &MemDC, 0, 0, SRCCOPY);

	pWinDC->Release();
	dc.SelectClipRgn(NULL);
	if (pOldBmp) {
		MemDC.SelectObject(pOldBmp);
	}
	bmp.DeleteObject();
	MemDC.DeleteDC();

}

void CAmdEdt_SetDestDlg::OnNcCalcSize(BOOL bCalcValidRects, NCCALCSIZE_PARAMS* lpncsp)
{
	

	if (bCalcValidRects) {

		CRect& rc = (CRect&)lpncsp->rgrc[0];
		rc.top += m_nTitleHeight;
		
		
		
		rc.left += m_nFrameWidth;
		rc.bottom -= m_nFrameWidth;
		rc.right -= m_nFrameWidth;
	}

}
LRESULT CAmdEdt_SetDestDlg::OnNcHitTest(CPoint point)
{
	CRect rtButton;
	CRect rcWindow;
	GetWindowRect(&rcWindow);
	CPoint pt = point;
	pt.x -= rcWindow.left;
	pt.y -= rcWindow.top;

	if (m_rcCloseBtn.PtInRect(pt)) {
		return HTCLOSE;
	}

	return CDialogEx::OnNcHitTest(point);
}



BOOL CAmdEdt_SetDestDlg::OnNcActivate(BOOL bActive)
{
	OnNcPaint();
	return TRUE;
}

void CAmdEdt_SetDestDlg::OnNcLButtonDblClk(UINT nHitTest, CPoint point)
{

}

void CAmdEdt_SetDestDlg::OnNcLButtonDown(UINT nHitTest, CPoint point)
{
	CRect rtButton;
	CRect rcWindow;
	GetWindowRect(&rcWindow);
	CPoint pt = point;
	pt.x -= rcWindow.left;
	pt.y -= rcWindow.top;



	if (nHitTest >= HTLEFT && nHitTest <= HTBOTTOMRIGHT || nHitTest == HTCAPTION) {
		m_bNcLBtnDown = TRUE;
		CDialogEx::OnNcLButtonDown(nHitTest, point);
		return;
	}
	
}

void CAmdEdt_SetDestDlg::OnNcLButtonUp(UINT nHitTest, CPoint point)
{
	CRect rtButton;
	CRect rcWindow;
	GetWindowRect(&rcWindow);
	CPoint pt = point;
	pt.x -= rcWindow.left;
	pt.y -= rcWindow.top;

	if (m_rcCloseBtn.PtInRect(pt)) {
		m_bNcLBtnDown = FALSE;
		SendMessage(WM_SYSCOMMAND, SC_CLOSE, 0);
	}
	m_bNcLBtnDown = FALSE;
	CDialogEx::OnNcLButtonUp(nHitTest, point);


}
void CAmdEdt_SetDestDlg::OnNcRButtonDown(UINT nHitTest, CPoint point)
{
	CRect rtButton;
	CRect rcWindow;
	GetWindowRect(&rcWindow);
	CPoint pt = point;
	pt.x -= rcWindow.left;
	pt.y -= rcWindow.top;

	CDialogEx::OnNcRButtonDown(nHitTest, point);
}
void CAmdEdt_SetDestDlg::OnNcRButtonUp(UINT nHitTest, CPoint point)
{
	CDialogEx::OnNcRButtonUp(nHitTest, point);
}
void CAmdEdt_SetDestDlg::OnNcMouseMove(UINT nHitTest, CPoint point)
{
	if (!m_bNCTracking) {
		TRACKMOUSEEVENT tme;
		tme.cbSize = sizeof(tme);
		tme.hwndTrack = m_hWnd;
		tme.dwFlags = TME_NONCLIENT | TME_HOVER | TME_LEAVE;
		tme.dwHoverTime = 1;
		m_bNCTracking = _TrackMouseEvent(&tme);
	}

	if (nHitTest >= HTLEFT && nHitTest <= HTBOTTOMRIGHT ||
		nHitTest == HTCAPTION) {
		CDialogEx::OnNcMouseMove(nHitTest, point);

	}

	CRect rtButton;
	CRect rcWindow;
	GetWindowRect(&rcWindow);
	point.x -= rcWindow.left;
	point.y -= rcWindow.top;
	if (!m_bHoverCloseBtn) {
		if (m_rcCloseBtn.PtInRect(point)) {
			m_bHoverCloseBtn = TRUE;
			OnNcPaint();
		}
	}
	else {
		if (!m_rcCloseBtn.PtInRect(point)) {
			m_bHoverCloseBtn = FALSE;
			OnNcPaint();
		}
	}


	if (m_bNcLBtnDown)
		OnNcPaint();
}

void CAmdEdt_SetDestDlg::OnNcMouseHover(UINT nFlags, CPoint point)
{
	m_bNCHovering = TRUE;
}

void CAmdEdt_SetDestDlg::OnNcMouseLeave()
{
	m_bNCTracking = FALSE;
	m_bNCHovering = FALSE;
	m_bNcLBtnDown = FALSE;

	m_bHoverCloseBtn = FALSE;
	OnNcPaint();
}


BOOL CAmdEdt_SetDestDlg::OnNcCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (!CDialogEx::OnNcCreate(lpCreateStruct))
		return FALSE;
	InitTitleBar();

	return TRUE;
}
void CAmdEdt_SetDestDlg::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);
	if (nType != SIZE_MINIMIZED && nType != SIZE_MAXHIDE) {
		










	}

	if (nType == SIZE_MAXIMIZED ||
		nType == SIZE_RESTORED) {
		OnNcPaint();
	}
}
void CAmdEdt_SetDestDlg::InitTitleBar()
{
	m_nTitleHeight = 42;
	m_nFrameWidth = ::GetSystemMetrics(SM_CXFRAME);
	m_bNCHovering = FALSE;
	m_bNCTracking = FALSE;
	m_bNcLBtnDown = FALSE;
	
}
BOOL CAmdEdt_SetDestDlg::OnInitDialog()
{
	theApp.EnableWindowRoundedCorners(GetSafeHwnd(), DWMWCP_ROUND_A);

	CDialogEx::OnInitDialog();
	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", this->m_hWnd, MAKEINTRESOURCE(IDD));

	CSkinMgr::SetDlgOkCancelBtnsColor(&m_btnOK, &m_btnCancel);

	CRect rcPic;
	GetDlgItem(IDC_STATIC_ICON)->GetWindowRect(&rcPic);
	m_pBmpIcon = CSkinMgr::LoadPDFPage(IDR_PDF_PROMPT_ICON, 0, rcPic.Width(), rcPic.Height());
	GetDlgItem(IDC_STATIC_ICON)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_STATIC_SETDESTPROMPT)->ShowWindow(SW_HIDE);
	return TRUE;
}

void CAmdEdt_SetDestDlg::OnDestroy()
{
	CDialogEx::OnDestroy();
	if (m_pBmpIcon) {
		m_pBmpIcon->Release();
		m_pBmpIcon = NULL;
	}
	if (m_hBg) {
		::DeleteObject(m_hBg);
	}
}
BOOL CAmdEdt_SetDestDlg::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{
	this->ClientToScreen(&pt);
	::ScreenToClient(m_pCmdTargetWnd->GetSafeHwnd(), &pt);
	::SendMessage(m_pCmdTargetWnd->GetSafeHwnd(), WM_MOUSEWHEEL,
			MAKEWPARAM(nFlags, zDelta), MAKELPARAM(pt.x, pt.y));

	return TRUE;
}
void CAmdEdt_SetDestDlg::OnOK()
{
	ShowWindow(SW_HIDE);
	if (m_pCmdTargetWnd) {
		BOOL bCover = FALSE;
		((CAmdEdt_PDFView*)m_pCmdTargetWnd)->GetCurPageStates(m_iDestPage, m_fZoom, m_xStart, m_yStart, bCover);
	}
	
	if (m_pDestCtrl) {
		m_pDestCtrl->SetDest(m_iDestPage, m_fZoom, m_xStart, m_yStart);
	}
	if (m_pAnnot) {
		PDSDK_Dest dest;
		dest.page_index = m_iDestPage;
		dest.zoom_mode = PDF_ZOOM_XYZ;
		dest.dest[0] = m_xStart;
		dest.dest[1] = m_yStart;
		dest.dest[2] = m_fZoom;
		dest.dest[3] = 0;
		m_pAnnot->SetDestination(dest);
	}

}
void CAmdEdt_SetDestDlg::OnCancel()
{
	ShowWindow(SW_HIDE);
	if (m_pAnnot && m_pPageView && !m_bModifyAnnot) {
		m_pPageView->GetAnnotList()->RemoveAnnot(m_pAnnot);
		if (m_pAnnotUndoItem) {
			m_pPageView->GetDocument()->GetUndo()->RemoveLast();	
		}
		m_pPageView->GetContainView()->InvalidateView();
	}

}




IMPLEMENT_DYNCREATE(CAmdEdt_NavCatalogView, CView)

BEGIN_MESSAGE_MAP(CAmdEdt_NavCatalogView, CView)
	ON_WM_CREATE()
	ON_WM_CLOSE()
	ON_WM_DESTROY()
	ON_WM_SIZE()
	ON_WM_LBUTTONUP()
	ON_WM_LBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_WM_RBUTTONDOWN()
	ON_WM_RBUTTONUP()
	
	
	ON_MESSAGE(WM_MOUSELEAVE, OnMouseLeave)
	ON_MESSAGE(WM_MOUSEHOVER, OnMouseHover)
	ON_WM_SHOWWINDOW()
	ON_COMMAND(ID_FILE_PRINT, OnFilePrint)
	ON_MESSAGE(WM_GOTOPAGE_BK, OnSelBookmarkItem)



END_MESSAGE_MAP()


void CAmdEdt_NavCatalogView::OnKillFocus(CWnd* pNewWnd)
{
	CWnd::OnKillFocus(pNewWnd);

}
LRESULT CAmdEdt_NavCatalogView::OnSelBookmarkItem(WPARAM wParam, LPARAM lParam)
{
	BOOL bSel = (BOOL)lParam;
	if (m_pTitleWnd) {
		m_pTitleWnd->OnAssocViewSelectedItem(bSel);
	}
	return 1L;
}
CAmdEdt_NavCatalogView::CAmdEdt_NavCatalogView()
{
	m_pPDFView = NULL;
	m_pRightPanleView = NULL;
	m_bLoadCatalog = FALSE;
	m_pBookmarkTree = NULL;
	m_pTitleWnd = NULL;
}

CAmdEdt_NavCatalogView::~CAmdEdt_NavCatalogView()
{
	if (m_pBookmarkTree) {
		m_pBookmarkTree->Release();
	}
	
}


void CAmdEdt_NavCatalogView::OnReOpenPDF()
{
	
	m_TreeCtrl.DeleteAllItems();
	if (m_pBookmarkTree) {
		m_pBookmarkTree->Release();
	}
	m_bLoadCatalog = FALSE;
	LoadCatalog();
}
void CAmdEdt_NavCatalogView::OnInitialUpdate()
{
	CView::OnInitialUpdate();

	if (!m_bLoadCatalog) {
		LoadCatalog();

	}
}
void CAmdEdt_NavCatalogView::OnDraw(CDC* pDC)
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

	






	pDC->BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	memBmp.DeleteObject();
	memDC.DeleteDC();
	

}
BOOL CAmdEdt_NavCatalogView::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;
}

int CAmdEdt_NavCatalogView::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CView::OnCreate(lpCreateStruct) == -1)
		return -1;
	CRect ClientRect;
	this->GetClientRect(&ClientRect);
	


	m_TreeCtrl.Create(NULL, NULL, WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN, ClientRect, this, 0);
	m_TreeCtrl.m_msgSelItem = WM_GOTOPAGE_BK;
	m_TreeCtrl.m_msgChanged = WM_BK_ITEM_CHANGED;

	return 0;
}
void CAmdEdt_NavCatalogView::OnClose()
{
	CView::OnClose();
}
void CAmdEdt_NavCatalogView::OnDestroy()
{
	









	if (m_TreeCtrl.GetSafeHwnd()) {
	
	
	
	
	
		m_TreeCtrl.DestroyWindow();
	}
	CView::OnDestroy();
}

void CAmdEdt_NavCatalogView::OnSize(UINT nType, int cx, int cy)
{
	CView::OnSize(nType, cx, cy);

	if (0 == cx || 0 == cy) {
		return;
	}
	CRect rcClient;
	this->GetClientRect(&rcClient);

	CRect rcCtrl = rcClient;
	
	if (m_TreeCtrl.GetSafeHwnd()) {
	
		m_TreeCtrl.MoveWindow(rcCtrl);
		m_TreeCtrl.EnableScrollBar(SB_BOTH, ESB_DISABLE_BOTH);
	}
}


void CAmdEdt_NavCatalogView::OnLButtonDown(UINT nFlags, CPoint point)
{
	

}
void CAmdEdt_NavCatalogView::OnLButtonUp(UINT nFlags, CPoint point)
{
	

}
void CAmdEdt_NavCatalogView::OnMouseMove(UINT nFlags, CPoint point)
{

	
}
void CAmdEdt_NavCatalogView::OnRButtonDown(UINT nFlags, CPoint point)
{

}
void CAmdEdt_NavCatalogView::OnRButtonUp(UINT nFlags, CPoint point)
{

}
LRESULT CAmdEdt_NavCatalogView::OnMouseLeave(WPARAM wParam, LPARAM lParam)
{
	m_uStatus &= (~CBS_OVER);
	m_uStatus &= (~CBS_TRACKING);

	return 0;
}
LRESULT CAmdEdt_NavCatalogView::OnMouseHover(WPARAM wParam, LPARAM lParam)
{

	CWnd::OnMouseLeave();
	return 0;
}


void CAmdEdt_NavCatalogView::OnShowWindow(BOOL bShow, UINT nStatus)
{
	CView::OnShowWindow(bShow, nStatus);
	if (bShow) {
		if (!m_bLoadCatalog) {
			LoadCatalog();
		}
		m_TreeCtrl.ShowWindow(SW_SHOW);
		m_TreeCtrl.Invalidate();
	}
}


static void _BuildChild(IPDF_BookmarkTree* pTree, IPDF_Bookmark* pParent, CTreeItem* pParentItem, CAmdEdt_TreeCtrl2& treeCtrl) {
	IPDF_Bookmark* pChild = pTree->GetFirstChild(pParent);
	








	while (pChild) {
		CString csTitle = pChild->GetTitle();
		CTreeItem* pChildItem = treeCtrl.AddItem(pParentItem, csTitle);
		pChildItem->SetItemData((void*)pChild);
		_BuildChild(pTree, pChild, pChildItem, treeCtrl);
		pChild = pTree->GetNextSibling(pChild);
	}
}
void CAmdEdt_NavCatalogView::LoadCatalog() {

	if (!m_pAmdEdtDoc) {
		return;
	}
	IPDF_Document* pPDDoc = m_pAmdEdtDoc->GetPDDoc();
	if (!pPDDoc) {
		return;
	}

	m_pBookmarkTree = pPDDoc->GetBookmarks();

	if (!m_pBookmarkTree) {
		return;
	}
	IPDF_Bookmark* pRoot = m_pBookmarkTree->GetFirstChild(NULL);
	if (NULL == pRoot) {
		return;
	}
	IPDF_Bookmark* pNext = pRoot;
	while (pNext) {
		CString csTitle = pNext->GetTitle();
	
	
		CTreeItem* pItem = m_TreeCtrl.AddItem(NULL, csTitle);
		pItem->SetItemData((void*)pNext);
	
		_BuildChild(m_pBookmarkTree, pNext, pItem, m_TreeCtrl);
		pNext = m_pBookmarkTree->GetNextSibling(pNext);
	}
	
	m_bLoadCatalog = TRUE;
	m_TreeCtrl.SetPDFTree(m_pBookmarkTree);
	m_TreeCtrl.LayoutTree();
}

void CAmdEdt_NavCatalogView::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	
	if (nChar == VK_F11) {
		m_pPDFView->OnKeyDown(nChar, nRepCnt, nFlags);
	}
	else if (nChar == VK_ESCAPE) {
		m_pPDFView->OnKeyDown(nChar, nRepCnt, nFlags);
	}
	CView::OnKeyDown(nChar, nRepCnt, nFlags);
}
void CAmdEdt_NavCatalogView::OnFilePrint()
{
	if (m_pPDFView) {
		m_pPDFView->OnFilePrint();
	}
}

int CAmdEdt_NavCatalogView::AddBookmark(int iPage, const CString& csTitle, float x, float y, float z)
{
	IPDF_Bookmark* pNewBm = m_pBookmarkTree->InsertBookmark(csTitle, NULL, NULL);
	if (pNewBm) {
		PDSDK_Dest dst;
		dst.page_index = iPage;
		dst.zoom_mode = PDF_ZOOM_XYZ;
		dst.dest[0] = x;
		dst.dest[1] = y;
		dst.dest[2] = z;
		pNewBm->SetDestInfo(&dst, m_pAmdEdtDoc->GetPDDoc());

		
	
	
		CTreeItem* pItem = m_TreeCtrl.AddItem(NULL, csTitle);
		pItem->SetItemData((void*)pNewBm);
		m_TreeCtrl.Invalidate();
		return TRUE;
	}
	return FALSE;
}


