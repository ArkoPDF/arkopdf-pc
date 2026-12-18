#include "pch.h"
#include "showview.h"
#include "MainFrm.h"
#include "pdfnavpanel.h"
#include "AuthCpp/CUiConfigState.h"
#include "pdfview.h"
#include "Amd_PageViewImpl.h"   
#include "rightpanel.h"
#include "ChildFrm.h"
#include "Amd_Register.h"
#include "framework.h"


#ifndef SHARED_HANDLERS
#include "AmindPDF.h"
#endif

#include "AmindPDFDoc.h"


IMPLEMENT_DYNCREATE(CAmdEdt_ShowView, CView)

BEGIN_MESSAGE_MAP(CAmdEdt_ShowView, CView)
	ON_WM_CREATE()
	ON_WM_CLOSE()

	ON_WM_SIZE()
	ON_WM_ERASEBKGND()
	ON_WM_SHOWWINDOW()
	ON_WM_ACTIVATE()
	ON_MESSAGE(MSG_CLOSE_TRANS_RPANE, OnCloseRightTransPane)
END_MESSAGE_MAP()


CAmdEdt_ShowView::CAmdEdt_ShowView()
{
	m_pPDFView = NULL;
	m_pNavView = NULL;
	m_pRightView = NULL;

	m_pAmdEdtDoc = NULL;
}
CAmdEdt_ShowView::~CAmdEdt_ShowView()
{

}
BOOL CAmdEdt_ShowView::IsNavPanelRendering()
{
	if (m_pNavView && m_pNavView->IsWindowVisible()) {
		return m_pNavView->IsProgressRendering();
	}
	return FALSE;
}
BOOL CAmdEdt_ShowView::IsNavPanelExpand()
{
	return m_pNavView && m_pNavView->IsExpand();
}
void CAmdEdt_ShowView::ShowNavPanel(BOOL bShow)
{
	m_pNavView->Expand(bShow);
	
}
CAmdEdt_AiChatView* CAmdEdt_ShowView::GetAiView()
{
	
	
	return (m_pRightView != NULL) ? m_pRightView->GetAiView() : NULL;
}

BOOL CAmdEdt_ShowView::RightPanelIsVisible(int nType)
{
	if (m_pRightView) {
		if (m_pRightView->IsWindowVisible()) {
			return m_pRightView->RightPanelIsVisible(nType);
		}
	}
	return FALSE;
}








int CAmdEdt_ShowView::CalcRightPanelWidth() const
{
	CRect rc;
	GetClientRect(&rc);
	const double dRatio = CUiConfigState::AiPanelWidthRatio();
	if (dRatio > 0.0 && rc.Width() > 0) {
		int w = (int)(rc.Width() * dRatio + 0.5);
		const int nMin = 260;
		const int nReserveForPdf = 320;
		const int nMax = rc.Width() - nReserveForPdf;
		if (nMax > nMin && w > nMax) {
			w = nMax;
		}
		if (w < nMin) {
			w = nMin;
		}
		return w;
	}
	return RP_VIEW_WIDTH;
}











void CAmdEdt_ShowView::ApplyAiPanelFromConfig()
{
	const int nAi = CUiConfigState::AiPanelOpen();
	if (nAi == CUiConfigState::AI_PANEL_OPEN) {
		iAmdEdt_PageView* pPageView = (m_pPDFView != NULL) ? m_pPDFView->GetPageView(0) : NULL;
		ShowRightPanel(TRUE, TYPE_RIGHT_PANE_AI, pPageView,
		               theApp.GetTool(TNAME_SELECTTEXT));
	}
	else if (nAi == CUiConfigState::AI_PANEL_COLLAPSE) {
		ShowRightPanel(FALSE, TYPE_RIGHT_PANE_AI, NULL, NULL);
	}
}


void CAmdEdt_ShowView::ShowRightPanel(BOOL bShow, int nType, iAmdEdt_PageView* pPageView, iAmdEdt_Tool* pTool)
{

 	if (bShow) {
		if (!m_pRightView) {
			m_pRightView = new CAmdEdt_RightPanelView;
			m_pRightView->SetAmdEdtDoc(m_pAmdEdtDoc);
			m_pRightView->m_pPDFView = m_pPDFView;
			
			int w = CalcRightPanelWidth();
			m_pRightView->SetTransPageViewTool(pPageView, pTool);
			if (!m_pRightView->Create(NULL, NULL, WS_VISIBLE | WS_CHILD | WS_CLIPCHILDREN, CRect(0, 0, w, 6355), this, 0)) {
				delete m_pRightView;
				m_pRightView = NULL;
				return; 
			}
			m_pPDFView->SetRightView(m_pRightView);
			LayoutViews(); 
			m_pPDFView->ZoomTo(ZOOM_MODE_FIT_WIDTH, 1);
		}
		if (m_pRightView) {
			
			int iView = m_pRightView->GetViewIndex(nType);
			
			
			
			
			
			if (iView > -1) {
				m_pRightView->ShowView(iView);
			}

			if (!m_pRightView->IsWindowVisible()) {
				m_pRightView->Expand(TRUE);
			}
			else {
				m_pRightView->Expand(m_pRightView->IsExpand());
			}
			
			
		}
	}
	else {
		if (m_pRightView) {
			CRect rcClient;
			GetClientRect(rcClient);
			m_pRightView->ShowWindow(SW_HIDE);
			CRect rcPDFView;
			m_pPDFView->GetWindowRect(rcPDFView);
			ScreenToClient(rcPDFView);
			rcPDFView.right = rcClient.right;
			m_pPDFView->MoveWindow(rcPDFView);
		}
	}
}

void CAmdEdt_ShowView::SetDemoImgObj(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj, BOOL bReDraw) {
	if (m_pRightView) {
		m_pRightView->SetDemoImgObj(pPageView, pPageObj, bReDraw);
	}
}
void CAmdEdt_ShowView::SetDemoAnnot(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, BOOL bReDraw)
{
	




}
void CAmdEdt_ShowView::UpdateFormatUI(IPDF_Font* pFont, float font_size, int align,
	BOOL bItalic, BOOL bBold, BOOL bUnderline, BOOL bStrikeout, int nScript, COLORREF clrText,
	float char_space, float word_space, float line_space)
{
	if (m_pRightView) {
		m_pRightView->UpdateFormatUI(pFont, font_size, align, bItalic, bBold,
			bUnderline, bStrikeout, nScript, clrText, char_space, word_space, line_space);
	}
}
void CAmdEdt_ShowView::AddPlaceSign(const CString& csSign, BOOL bSetSel)
{
	if (m_pRightView) {
		m_pRightView->AddPlaceSign(csSign, bSetSel);
	}
}
void CAmdEdt_ShowView::DoTranslate(iAmdEdt_PageView* pPageView, const CString& csSrc)
{
	if (m_pRightView) {
		m_pRightView->DoTranslate(pPageView, csSrc);
	}
}
void CAmdEdt_ShowView::OnAddAnnot(int iPage, IPDF_Annot* pAnnot)
{
	if (m_pNavView) {
		m_pNavView->OnAddAnnot(iPage, pAnnot);
	}
}
void CAmdEdt_ShowView::OnDelAnnot(int iPage, IPDF_Annot* pAnnot)
{
	if (m_pNavView) {
		m_pNavView->OnDelAnnot(iPage, pAnnot);
	}
}
void CAmdEdt_ShowView::OnUpdateAnnotContent(int iPage, IPDF_Annot* pAnnot)
{
	if (m_pNavView) {
		m_pNavView->OnUpdateAnnotContent(iPage, pAnnot);
	}
}
void CAmdEdt_ShowView::ReOpenPDF()
{
	if (m_pPDFView) {
		m_pPDFView->ReOpenPDF();
	}
	if (m_pNavView) {
		m_pNavView->OnReOpenPDF();
	}
	if (m_pRightView) {

	}
}
void CAmdEdt_ShowView::OnInitialUpdate()
{
	CView::OnInitialUpdate();


	LayoutViews();
}
void CAmdEdt_ShowView::OnDraw(CDC* pDC)
{
	CRect rcClient;
	this->GetClientRect(&rcClient);

	CDC memDC;
	memDC.CreateCompatibleDC(pDC);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(pDC, rcClient.Width(), rcClient.Height());
	memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);
	memDC.FillSolidRect(rcClient, RGB(255, 255, 255));
	pDC->BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	memBmp.DeleteObject();
	memDC.DeleteDC();
}
BOOL CAmdEdt_ShowView::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;
}
int CAmdEdt_ShowView::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CView::OnCreate(lpCreateStruct) == -1)
		return -1;
	
	if (!m_pPDFView) {
		m_pPDFView = new CAmdEdt_PDFView;
		m_pPDFView->SetAmdEdtDoc(m_pAmdEdtDoc);
		if (!m_pPDFView->Create(NULL, NULL, WS_CHILD | WS_CLIPCHILDREN, CRect(0, 0, 0, 0), this, 0)) {
			delete m_pPDFView;
			m_pPDFView = NULL;
			
			return -1;
		}
	}


	









	if (!m_pNavView) {
		m_pNavView = new CAmdEdt_NavPanelView;
		m_pNavView->SetSiblingView(m_pPDFView, m_pRightView);
		m_pNavView->SetAmdEdtDoc(m_pAmdEdtDoc);
		if (!m_pNavView->Create(NULL, NULL, WS_CHILD | WS_CLIPCHILDREN, CRect(0, 0, 0, 0), this, 0)) {
			delete m_pNavView;
			m_pNavView = NULL;
			
			return -1;
		}

		CAmdEdt_RegisterMgr Reg;
		BOOL bExpand = Reg.GetProfileInt(L"NavPanel", L"IsExpand", 1);

		
		
		
		
		
		
		const int nCfgExpand = CUiConfigState::SidebarExpanded();
		if (nCfgExpand == CUiConfigState::SIDEBAR_EXPAND) {
			bExpand = TRUE;
		}
		else if (nCfgExpand == CUiConfigState::SIDEBAR_COLLAPSE) {
			bExpand = FALSE;
		}
		m_pNavView->Expand(bExpand);
	}
	
	
	return 0;
}
void CAmdEdt_ShowView::OnClose() 
{
	CView::OnClose();
}
void CAmdEdt_ShowView::OnDestroy()
{
	
	if (m_pPDFView) {
		m_pPDFView->DestroyWindow();
		m_pPDFView = NULL;
	}
	if (m_pNavView) {
		m_pNavView->DestroyWindow();
		m_pNavView = NULL;
	}
	





	CView::OnDestroy();
	
}
void CAmdEdt_ShowView::OnShowWindow(BOOL bShow, UINT nStatus)
{



}
void CAmdEdt_ShowView::OnActivate(UINT nState, CWnd* pWndOther, BOOL bMinimized)
{
	CView::OnActivate(nState, pWndOther, bMinimized);
}
void CAmdEdt_ShowView::OnActivateView(BOOL bActivate, CView* pActivateView, CView* pDeactiveView)
{
	CView::OnActivateView(bActivate, pActivateView, pDeactiveView);
}
void CAmdEdt_ShowView::LayoutViews()
{
	
	
	
	if (m_pNavView != NULL && m_pNavView->IsExpand()) {
		CAmdEdt_RegisterMgr reg;
		const int nWanted = reg.GetProfileInt(L"NavPanel", L"Width", NAV_VIEW_WIDTH);
		CRect rcNavNow;
		m_pNavView->GetWindowRect(rcNavNow);
		if (abs(rcNavNow.Width() - nWanted) > 1) {
			m_pNavView->Expand(TRUE);
		}
	}

	CRect rcClient;
	this->GetClientRect(&rcClient);

	BOOL bMoveNavView = FALSE;
	CRect rcNav;
	if (m_pNavView) {
		m_pNavView->GetWindowRect(rcNav);
		ScreenToClient(rcNav);
		CRect rcPrev = rcNav;
		rcNav.bottom = rcClient.bottom;

		







		{
			const int nNavWidth = rcNav.Width();
			rcNav.left  = rcClient.left;
			rcNav.right = rcNav.left + nNavWidth;
		}
		if (rcPrev != rcNav) {
			bMoveNavView = TRUE;
			
		}
		
	}
	
	
	
	CRect rcRight = rcClient;
	rcRight.left = rcRight.right = rcClient.right;
	rcRight.bottom = rcClient.bottom;
	if (m_pRightView && m_pRightView->GetSafeHwnd() && m_pRightView->IsExpand()) {
		
		rcRight.left = rcClient.right - CalcRightPanelWidth();
	}

	CRect rcView = rcClient;
	rcView.left = rcNav.right;
	if (m_pRightView && m_pRightView->GetSafeHwnd() && m_pRightView->IsExpand()) {
		rcView.right = rcRight.left;
	}
	









	
	HDWP hdwp = ::BeginDeferWindowPos(3);
	hdwp = ::DeferWindowPos(hdwp, m_pNavView->GetSafeHwnd(), NULL, 
		rcNav.left, rcNav.top, rcNav.Width(), rcNav.Height(),
		SWP_SHOWWINDOW | SWP_NOACTIVATE);
	hdwp = ::DeferWindowPos(hdwp, m_pPDFView->GetSafeHwnd(), NULL, 
		rcView.left, rcView.top, rcView.Width(), rcView.Height(),
		SWP_SHOWWINDOW | SWP_NOACTIVATE);
	if (m_pRightView && m_pRightView->GetSafeHwnd()) {
		hdwp = ::DeferWindowPos(hdwp, m_pRightView->GetSafeHwnd(), NULL,
			rcRight.left, rcRight.top, rcRight.Width(), rcRight.Height(),
			SWP_NOACTIVATE | (m_pRightView->IsExpand() ? SWP_SHOWWINDOW : SWP_HIDEWINDOW));
	}
	::EndDeferWindowPos(hdwp);
	
	
	
	
	if (m_pPDFView) {
		CMainFrame* pFrm = DYNAMIC_DOWNCAST(CMainFrame, AfxGetMainWnd());
		if (pFrm) {
			pFrm->CenterToolGroupTabsToView(m_pPDFView);
		}
	}
	
	RedrawWindow(NULL, NULL, RDW_INVALIDATE | RDW_ALLCHILDREN);

}
void CAmdEdt_ShowView::OnSize(UINT nType, int cx, int cy)
{
	CView::OnSize(nType, cx, cy);

	if (0 == cx || 0 == cy) {
		return;
	}
	
	LayoutViews();
}

int CAmdEdt_ShowView::AddBookmark(int iPage, const CString& csTitle, float x, float y, float z)
{
	if (m_pNavView) {
		ShowNavPanel(TRUE);
		m_pNavView->ShowNavView(ID_NAVBTN_CATALOG);
		return m_pNavView->AddBookmark(iPage, csTitle, x, y, z);
	}
	return 0;
}

LRESULT CAmdEdt_ShowView::OnCloseRightTransPane(WPARAM wParam, LPARAM lParam)
{
	if (m_pRightView) {
		m_pRightView->DestroyWindow();
	
		m_pRightView = NULL;
	}
	LayoutViews();
	return 1L;
}