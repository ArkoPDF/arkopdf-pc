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
#include "../pdfnavpanel.h"
#include "layerview.h"
#include "../toolpane/maintoolpane_btns.h"
#include "../ui_style.h"
#include "../SkinMgr/SkinMgr.h"




CAmdEdt_LayerTitleWnd::CAmdEdt_LayerTitleWnd() {
	m_pAssocWnd = NULL;

}
CAmdEdt_LayerTitleWnd::~CAmdEdt_LayerTitleWnd() {

}
BEGIN_MESSAGE_MAP(CAmdEdt_LayerTitleWnd, CAmdEdt_NavTitleWnd)
	ON_WM_LBUTTONUP()
	ON_WM_KEYDOWN()
	ON_WM_LBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_WM_PAINT()
	ON_WM_ERASEBKGND()
	ON_WM_MOUSELEAVE()
	ON_WM_CREATE()
	ON_WM_SIZE()
END_MESSAGE_MAP()

void CAmdEdt_LayerTitleWnd::CreatWnd(CWnd* pParent, const CString& csTitle, const CRect& rcWnd)
{

}
static _NavPaneTitleBtn g_NavLayerTitleBtns[] = {
	{ID_NAVPANEL_OPTION, IDS_NAVPANEL_OPTION_TIP, 0, 0}
	
};
int CAmdEdt_LayerTitleWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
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
	

	
	m_pToolGroup = new CAmdEdt_MainToolGroup(this, FALSE);
	m_pToolGroup->ShowTitle(FALSE);
	int nBtns = sizeof(g_NavLayerTitleBtns) / sizeof(_NavPaneTitleBtn);
	for (int i = 0; i < nBtns; i++) {
		CString csTip;
		if (g_NavLayerTitleBtns[i].uTipID > 0) {
			csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", g_NavLayerTitleBtns[i].uTipID);
		}
		CAmdEdt_MainToolBtn* pBtn = new CAmdEdt_MainToolBtn;
	
	
		pBtn->CreateButton(L"", csTip, CRect(0, 0, 0, 0), this, this, L"", g_NavLayerTitleBtns[i].uCmdID);
		pBtn->SetBgClr(pSkinMgr->m_clrNavViewTitleWndBg);
		pBtn->SetHoveringBg(pSkinMgr->m_clrNavViewTitleBtnHovering);
		pBtn->SetSelBgClr(pSkinMgr->m_clrNavViewTitleBtnSelected);
		pBtn->UseBkg(TRUE, TRUE);
		m_pToolGroup->AddBtn(pBtn, g_NavLayerTitleBtns[i].uCmdID);
		if (ID_NAVPANEL_OPTION == g_NavLayerTitleBtns[i].uCmdID) {
		
		
		
			pBtn->EnableButton(FALSE);
		}
	}

	return 0;
}
void CAmdEdt_LayerTitleWnd::OnSize(UINT nType, int cx, int cy)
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
void CAmdEdt_LayerTitleWnd::OnLButtonUp(UINT nFlags, CPoint point)
{
	
	












	CWnd::OnLButtonUp(nFlags, point);
}


void CAmdEdt_LayerTitleWnd::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	

	CWnd::OnKeyDown(nChar, nRepCnt, nFlags);
}


void CAmdEdt_LayerTitleWnd::OnLButtonDown(UINT nFlags, CPoint point)
{
	
	m_ptLBtnDown = point;
	CWnd::OnLButtonDown(nFlags, point);
}


void CAmdEdt_LayerTitleWnd::OnMouseMove(UINT nFlags, CPoint point)
{
	
	








	CWnd::OnMouseMove(nFlags, point);
}


void CAmdEdt_LayerTitleWnd::OnPaint()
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

void CAmdEdt_LayerTitleWnd::CalcSize(int& width, int& height)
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
BOOL CAmdEdt_LayerTitleWnd::OnEraseBkgnd(CDC* pDC)
{
	
	return TRUE;
	
}


IMPLEMENT_DYNCREATE(CAmdEdt_LayerView, CView)

BEGIN_MESSAGE_MAP(CAmdEdt_LayerView, CView)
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

	ON_COMMAND(ID_FILE_PRINT, OnFilePrint)
END_MESSAGE_MAP()


CAmdEdt_LayerView::CAmdEdt_LayerView()
{
	m_pRightPanleView = NULL;
	m_pNoLayerBmp = NULL;
	m_pTitleWnd = NULL;
	m_pAmdEdtDoc = NULL;
}
CAmdEdt_LayerView::~CAmdEdt_LayerView()
{
}



void CAmdEdt_LayerView::OnInitialUpdate()
{
	CView::OnInitialUpdate();
}

void CAmdEdt_LayerView::OnDraw(CDC* pDC)
{
	CRect rcClip;
	pDC->GetClipBox(&rcClip);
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
	CSkinMgr::FilleRect(g, rcClient, CSkinMgr::Get()->m_clrNavViewBg);
	
	{
		if (NULL == m_pNoLayerBmp) {
			int w = CSkinMgr::Get()->GetNavViewNoElementsWidth();
			m_pNoLayerBmp = CSkinMgr::Get()->LoadPDFPage(IDR_PDF_NAVPANE_NOBK, 0, w, w);
		}
		if (m_pNoLayerBmp) {
			IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
			pWinDC->Attach(memDC.GetSafeHdc());
			int left = rcClient.left + (rcClient.Width() - m_pNoLayerBmp->GetWidth()) / 2;
			if (left < 0) {
				left = 0;
			}
			pWinDC->SetDIBits(m_pNoLayerBmp, left, 24);
			pWinDC->Release();

			CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_TIP_NOCATALOG);
			int top = 24 + m_pNoLayerBmp->GetHeight() - 18;
			CRect rcText(0, top, rcClient.right, top + 24);
			RectF rf;
			rf.X = rcText.left; rf.Y = top; rf.Width = rcText.Width(); rf.Height = rcText.Height();
			CSkinMgr::DrawText(g, csTip, rf, TRUE, FALSE, TRUE,
				CSkinMgr::Get()->m_clrText89, CSkinMgr::Get()->m_csFontMain,
				CSkinMgr::Get()->m_fMainBarFontSize, FontStyleRegular);


			pDC->BitBlt(rcClip.left, rcClip.top, rcClip.Width(), rcClip.Height(), &memDC,
				rcClip.left, rcClip.top, SRCCOPY);
			memDC.SelectObject(pOldBmp);
			memBmp.DeleteObject();
			memDC.DeleteDC();
		}
	}

	
	pDC->BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	memDC.DeleteDC();

	
}
BOOL CAmdEdt_LayerView::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;
}

int CAmdEdt_LayerView::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CView::OnCreate(lpCreateStruct) == -1)
		return -1;

	return 0;
}
void CAmdEdt_LayerView::OnClose()
{
	CView::OnClose();
}
void CAmdEdt_LayerView::OnDestroy()
{
	if (m_pNoLayerBmp) {
		m_pNoLayerBmp->Release();
		m_pNoLayerBmp = NULL;
	}
	CView::OnDestroy();
}

void CAmdEdt_LayerView::OnSize(UINT nType, int cx, int cy)
{
	CView::OnSize(nType, cx, cy);

	if (0 == cx || 0 == cy) {
		return;
	}
	
	CRect rcClient;
	this->GetClientRect(&rcClient);
	
}


void CAmdEdt_LayerView::OnLButtonDown(UINT nFlags, CPoint point)
{
	
	CWnd::OnLButtonDown(nFlags, point);
}
void CAmdEdt_LayerView::OnLButtonUp(UINT nFlags, CPoint point)
{
	
	CWnd::OnLButtonUp(nFlags, point);
}
void CAmdEdt_LayerView::OnMouseMove(UINT nFlags, CPoint point)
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
	
}
void CAmdEdt_LayerView::OnRButtonDown(UINT nFlags, CPoint point)
{
	CWnd::OnRButtonDown(nFlags, point);
}
void CAmdEdt_LayerView::OnRButtonUp(UINT nFlags, CPoint point)
{
	CWnd::OnRButtonUp(nFlags, point);
}
LRESULT CAmdEdt_LayerView::OnMouseLeave(WPARAM wParam, LPARAM lParam)
{
	m_uStatus &= (~CBS_OVER);
	m_uStatus &= (~CBS_TRACKING);

	return 0;
}
LRESULT CAmdEdt_LayerView::OnMouseHover(WPARAM wParam, LPARAM lParam)
{

	CWnd::OnMouseHover(wParam, lParam);
	return 0;
}