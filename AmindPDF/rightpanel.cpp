#include "pch.h"
#include "rightpanel.h"
#include "pdfnavpanel.h"
#include "pdfview.h"
#include "showview.h"
#include "framework.h"


#ifndef SHARED_HANDLERS
#include "AmindPDF.h"
#endif

#include "AmindPDFDoc.h"
#include "Amd_Register.h"

#include "rightpanel/AmdEdt_TextFormatView.h"
#include "rightpanel/AmdEdt_ImagePropertiesView.h"
#include "rightpanel/AmdEdt_GraphicPropertiesView.h"
#include "rightpanel/AmdEdt_AnnotPropertiesView.h"
#include "rightpanel/AmdEdt_AiChatView.h"
#include "rightpanel/AmdEdt_FindResultView.h"
#include "rightpanel/AmdEdt_PlaceSignPanel.h"
#include "rightpanel/AmdEdt_TranslateView.h"
#include "redact/redact_view.h"
#include "sign_digital/sign_view.h"
#include "floatwnd/TranslatePane.h"
#include "Resource.h"
#include "Amd_Language.h"


CExpandBtn::CExpandBtn()
{
	m_bExpand = FALSE;
	m_pExpandBmp = NULL;
	m_pCollageBmp = NULL;
	m_bLeftView = FALSE;
}
CExpandBtn::~CExpandBtn()
{
	if (m_pExpandBmp) {
		m_pExpandBmp->Release();
	}
	if (m_pCollageBmp) {
		m_pCollageBmp->Release();
	}

}

void CExpandBtn::DrawButton(Gdiplus::Graphics&  graphics, CDC* pDC, IPDF_WindowsDevice* pWinDC)
{
	if (m_bHovering) {
		pDC->FillSolidRect(m_rect, RGB(231, 235, 239));
	}
	else {
		pDC->FillSolidRect(m_rect, RGB(255, 255, 255));
	}
	
	

	IPDF_DIBitmap* pBmp = NULL;
	if (m_bExpand) {
		
		if (!m_pCollageBmp) {
			
		}
		pBmp = m_pCollageBmp;
	}
	else {
		if (!m_pExpandBmp) {
			
		}
		pBmp = m_pExpandBmp;

	}

	if (pBmp && pWinDC) {
		pWinDC->SetDIBits(pBmp, m_rect.left, m_rect.top);
	}
	
}
void CExpandBtn::CalcSize(int& width, int& height, BOOL bShowTitle)
{
	float xScale, yScale;
	theApp.GetCurDPIScale(xScale, yScale);
	float scale = min(xScale, yScale);
	width = 12 * scale;
	height = width;
}


IMPLEMENT_DYNCREATE(CAmdEdt_RightPanelView, CView)

BEGIN_MESSAGE_MAP(CAmdEdt_RightPanelView, CView)
	ON_WM_CREATE()

	ON_WM_DESTROY()
	ON_WM_SIZE()
	ON_WM_LBUTTONUP()
	ON_WM_LBUTTONDOWN()
	ON_WM_MOUSEMOVE()


	ON_WM_MOUSEWHEEL()

	ON_WM_VSCROLL()
	ON_WM_KEYDOWN()

	ON_WM_SHOWWINDOW()
END_MESSAGE_MAP()


CAmdEdt_RightPanelView::CAmdEdt_RightPanelView()
{
	m_pAmdEdtDoc = NULL;
	m_pPDFView = NULL;
	m_pNavView = NULL;
	m_bExpand = FALSE;

	m_pTextFormatView = NULL;
	m_pImagePropertyView = NULL;
	m_pGraphicPropertyView = NULL;
	m_pAnnotPropertyView = NULL;
	m_pFindResultView = NULL;
	m_pPlaceSignView = NULL;
	m_pTranslateView = NULL;
	m_pRedactView = NULL;
	m_pSignatureView = NULL;
	m_iCurView = -1;
	m_pTitleToolGroup = NULL;
	m_uStatus = 0;
	m_pCurMouseOverBtn = NULL;

	m_pPageView = NULL;
	m_pTool = NULL;
}
CAmdEdt_RightPanelView::~CAmdEdt_RightPanelView()
{
	if (m_pTitleToolGroup) {
		delete m_pTitleToolGroup;
	}
}
void CAmdEdt_RightPanelView::SetSiblingView(CAmdEdt_NavPanelView* pNavView, CAmdEdt_PDFView* pPDFView)
{
	m_pNavView = pNavView;
	m_pPDFView = pPDFView;
}
void CAmdEdt_RightPanelView::SetDemoImgObj(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj, BOOL bReDraw) 
{



}
void CAmdEdt_RightPanelView::SetDemoAnnot(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, BOOL bReDraw)
{



}
void CAmdEdt_RightPanelView::UpdateFormatUI(IPDF_Font* pFont, float font_size, int align,
	BOOL bItalic, BOOL bBold, BOOL bUnderline, BOOL bStrikeout, int nScript, COLORREF clrText,
	float char_space, float word_space, float line_space)
{





}

static int _GetViewType(int iView) {
	switch (iView)
	{
	case VIEW_INDEX_TEXT:
		return TYPE_RIGHT_PANE_FORMAT;
		break;
	case VIEW_INDEX_IMAGE:
		return TYPE_RIGHT_PANE_IMG;
		break;
	case VIEW_INDEX_ANNOT:
		return TYPE_RIGHT_PANE_ANNOT;
		break;
	case VIEW_INDEX_FIND:
		return TYPE_RIGHT_PANE_SEARCHING;
		break;
	case VIEW_INDEX_PLACESIGN:
		return TYPE_RIGHT_PANE_PLACESIGN;
		break;
	case VIEW_INDEX_TRANSLATE:
		return TYPE_RIGHT_PANE_TRANSLATE;
		break;
	case VIEW_INDEX_REDACT:
		return TYPE_RIGHT_PANE_REDACT;
		break;
	case VIEW_INDEX_SIGNATURE:
		return TYPE_RIGHT_PANE_SIGNATURE;
		break;
	default:
		return -1;
		break;
	}
}
void CAmdEdt_RightPanelView::Expand(BOOL bMustExpand)
{
	
	
	
	
	
	
	
	
	if (bMustExpand) {
		m_bExpand = TRUE;
	}

	CWnd* pParent = GetParent();
	if (pParent != NULL && pParent->IsKindOf(RUNTIME_CLASS(CAmdEdt_ShowView))) {
		((CAmdEdt_ShowView*)pParent)->LayoutViews();
	}
	SetExpandBtn(m_bExpand);
}

void CAmdEdt_RightPanelView::SetExpandBtn(BOOL bExpand)
{
	return;

	if (m_pTitleToolGroup) {
		CExpandBtn* pBtn = (CExpandBtn*)m_pTitleToolGroup->GetBtnByCmdID(ID_PANLE_EXPAND);
		if (pBtn) {
			BOOL bBtnExpand = pBtn->GetExpand();
			if (bExpand != bBtnExpand) {
				pBtn->SetExpand(bExpand);
				CRect rc;
				pBtn->GetRect(rc);
				this->InvalidateRect(rc);
			}
			
		}
	}
}
void CAmdEdt_RightPanelView::Collage()
{
	return;

	if (!this->IsWindowVisible()) {
		return;
	}
	CRect rect;
	this->GetParent()->GetClientRect(rect);

	float xScale, yScale;
	theApp.GetCurDPIScale(xScale, yScale);
	float scale = min(xScale, yScale);
	rect.left = rect.right;
	rect.left -= 32 * scale;
	m_bExpand = FALSE;
	this->MoveWindow(rect);
	CRect rcPDFView;
	m_pPDFView->GetWindowRect(rcPDFView);
	CRect rcThis;
	GetWindowRect(rcThis);
	this->GetParent()->ScreenToClient(rcPDFView);
	this->GetParent()->ScreenToClient(rcThis);
	rcPDFView.right = rcThis.left - 1;
	m_pPDFView->MoveWindow(rcPDFView);
	
	SetExpandBtn(m_bExpand);
}
void CAmdEdt_RightPanelView::OnExpand()
{
	
















}
int CAmdEdt_RightPanelView::GetViewIndex(int nType)
{
	int iView = -1;
	if (nType == TYPE_RIGHT_PANE_FORMAT) {
		iView = VIEW_INDEX_TEXT;
	}
	else if (nType == TYPE_RIGHT_PANE_IMG) {
		iView = VIEW_INDEX_IMAGE;
	}
	else if (nType == TYPE_RIGHT_PANE_ANNOT) {
		iView = VIEW_INDEX_ANNOT;
	}
	else if (nType == TYPE_RIGHT_PANE_SEARCHING) {
		iView = VIEW_INDEX_FIND;
	}
	else if (nType == TYPE_RIGHT_PANE_PLACESIGN) {
		iView = VIEW_INDEX_PLACESIGN;
	}
	else if (nType == TYPE_RIGHT_PANE_TRANSLATE) {
		iView = VIEW_INDEX_TRANSLATE;
	}
	else if (nType == TYPE_RIGHT_PANE_AI) {
		iView = VIEW_INDEX_AI;
	}
	else if (nType == TYPE_RIGHT_PANE_REDACT) {
		iView = VIEW_INDEX_REDACT;
	}
	else if (nType == TYPE_RIGHT_PANE_SIGNATURE) {
		iView = VIEW_INDEX_SIGNATURE;
	}
	return iView;
}
BOOL CAmdEdt_RightPanelView::RightPanelIsVisible(int nType) {
	return m_iCurView == GetViewIndex(nType);
}
CAmdEdt_AiChatView* CAmdEdt_RightPanelView::GetAiView()
{
	return m_pAiView;
}
CAmdEdt_RedactView* CAmdEdt_RightPanelView::GetRedactView()
{
	return m_pRedactView;
}
CAmdEdt_SignatureView* CAmdEdt_RightPanelView::GetSignatureView()
{
	return m_pSignatureView;
}

void CAmdEdt_RightPanelView::ShowView(int iView)
{
	if (m_iCurView == iView) {
		return;
	}
	int iOldView = m_iCurView;
	
	int nViews = m_ViewList.GetSize();
	if (iView < 0 || iView >= nViews) {
		return;
	}
	m_iCurView = iView;
	for (int i = 0; i < nViews; i++) {
		CView* pView = m_ViewList.GetAt(i);
		if (pView) {
			pView->ShowWindow(i == m_iCurView ? SW_SHOW : SW_HIDE);
		}
	}
	this->InvalidateRect(m_rcTitle);

	if (iView == VIEW_INDEX_TRANSLATE) {
		CAmdEdt_TranslateView* pView = (CAmdEdt_TranslateView*)m_ViewList.GetAt(VIEW_INDEX_TRANSLATE);
		int width = 0;
		int height = 0;
		pView->CalcLayoutSize(width, height);
	}
	
}
CString CAmdEdt_RightPanelView::GetCurTitle()
{
	UINT arrTitles[] = { IDS_RPTITLE_TEXTFORMAT, IDS_RPTITLE_IMAGE, IDS_RPTITLE_ANNOT, IDS_RPTITLE_FINDRESULT, IDS_RPTITLE_PLACESIGN, IDS_RPTITLE_TRANSLATION, 0, IDS_RPTITLE_REDACT, IDS_SIG_TITLE };
	int nTitles = sizeof(arrTitles) / sizeof(UINT);
	if (m_iCurView < 0 || m_iCurView >= nTitles) {
		return L"";
	}
	CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", arrTitles[m_iCurView]);
	return cs;

}
void CAmdEdt_RightPanelView::StartSearch(const CString& csFind)
{
	








}

void CAmdEdt_RightPanelView::StopSearching() {



}

void CAmdEdt_RightPanelView::GotoPageView(int iPage, PDSDK_FloatRect* dest)
{
	if (m_pPDFView) {
		m_pPDFView->GotoPage(iPage, dest);
	}
}
void CAmdEdt_RightPanelView::AddPlaceSign(const CString& csSign, BOOL bSetSel)
{



}
void CAmdEdt_RightPanelView::DoTranslate(iAmdEdt_PageView* pPageView, const CString& csSrc)
{
	if (m_pTranslateView) {
		m_pTranslateView->DoTranslate(pPageView, csSrc);
	}
}
int CAmdEdt_RightPanelView::CalcFixedWidth(int nViewType)
{
	
	
	
	
	
	
	UNREFERENCED_PARAMETER(nViewType);
	return RP_VIEW_WIDTH;
}

CAmdEdt_TitleBtn* CAmdEdt_RightPanelView::HitTestBtns(const CPoint& point)
{



	return NULL;
}
void CAmdEdt_RightPanelView::OnInitialUpdate()
{
	CView::OnInitialUpdate();
}
void CAmdEdt_RightPanelView::OnDraw(CDC* pDC)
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

	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	pWinDC->Attach(memDC.GetSafeHdc());

	memDC.FillSolidRect(rcClient, RGB(255, 255, 255));
	
	
	
	
	
	pDC->BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);

	pWinDC->Release();
	if (pOldBmp) {
		memDC.SelectObject(pOldBmp);
	}
	memBmp.DeleteObject();
	memDC.DeleteDC();
}
BOOL CAmdEdt_RightPanelView::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;
}
int CAmdEdt_RightPanelView::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CView::OnCreate(lpCreateStruct) == -1)
		return -1;
	LOGFONT lfFont;
	memset(&lfFont, 0, sizeof(lfFont));
	VERIFY(SystemParametersInfo(SPI_GETICONTITLELOGFONT, sizeof(LOGFONT), &lfFont, 0));

	m_fontTitle.CreateFontIndirect(&lfFont);
	m_ViewList.SetSize(9);

	m_pTranslateView = new CAmdEdt_TranslateView;
	m_pTranslateView->SetAmdEdtDoc(m_pAmdEdtDoc);
	m_pTranslateView->SetTransPageViewTool(m_pPageView, m_pTool);
	if (!m_pTranslateView->Create(NULL, NULL, WS_CHILD | WS_CLIPCHILDREN, CRect(0, 0, 0, 0), this, 0)) {
		delete m_pTranslateView;
		m_pTranslateView = NULL;
		return -1;
	}
	m_ViewList.SetAt(VIEW_INDEX_TRANSLATE, m_pTranslateView);
	ShowView(VIEW_INDEX_TRANSLATE);

	
	
	m_pAiView = new CAmdEdt_AiChatView;
	m_pAiView->SetAmdEdtDoc(m_pAmdEdtDoc);
	if (!m_pAiView->Create(NULL, NULL, WS_CHILD | WS_CLIPCHILDREN, CRect(0, 0, 0, 0), this, 0)) {
		delete m_pAiView;
		m_pAiView = NULL;
		return -1;
	}
	m_pAiView->ShowWindow(SW_HIDE);   
	m_ViewList.SetAt(VIEW_INDEX_AI, m_pAiView);

	m_pRedactView = new CAmdEdt_RedactView;
	m_pRedactView->SetAmdEdtDoc(m_pAmdEdtDoc);
	m_pRedactView->SetPDFView(m_pPDFView);
	if (!m_pRedactView->Create(NULL, NULL, WS_CHILD | WS_CLIPCHILDREN, CRect(0, 0, 0, 0), this, 0)) {
		delete m_pRedactView;
		m_pRedactView = NULL;
	m_pSignatureView = NULL;
		return -1;
	}
	m_pRedactView->ShowWindow(SW_HIDE);
	m_ViewList.SetAt(VIEW_INDEX_REDACT, m_pRedactView);

	m_pSignatureView = new CAmdEdt_SignatureView;
	m_pSignatureView->SetAmdEdtDoc(m_pAmdEdtDoc);
	m_pSignatureView->SetPDFView(m_pPDFView);
	if (!m_pSignatureView->Create(NULL, NULL, WS_CHILD | WS_CLIPCHILDREN, CRect(0, 0, 0, 0), this, 0)) {
		delete m_pSignatureView;
		m_pSignatureView = NULL;
		return -1;
	}
	m_pSignatureView->ShowWindow(SW_HIDE);
	m_ViewList.SetAt(VIEW_INDEX_SIGNATURE, m_pSignatureView);
	return 0;
}
void CAmdEdt_RightPanelView::OnClose()
{
	CView::OnClose();
}
void CAmdEdt_RightPanelView::OnDestroy()
{
	
	int nViews = m_ViewList.GetSize();
	for (int i = 0; i < nViews; i++) {
		CView* pView = m_ViewList.GetAt(i);
		if (pView && pView->GetSafeHwnd()) {
			pView->DestroyWindow();
		}
	}
	m_ViewList.RemoveAll();
	
	if (m_fontTitle.GetSafeHandle()) {
		m_fontTitle.DeleteObject();
	}
	
	CView::OnDestroy();
}
#define RP_TITLEBAR_HEIGHT 32
void CAmdEdt_RightPanelView::OnSize(UINT nType, int cx, int cy)
{
	CView::OnSize(nType, cx, cy);

	if (0 == cx || 0 == cy) {
		return;
	}
	
	CRect rcClient;
	this->GetClientRect(&rcClient);








	
	

	CRect rcView = rcClient;


	int nViews = m_ViewList.GetSize();
	for (int i = 0; i < nViews; i++) {
		CView* pView = m_ViewList.GetAt(i);
		if (pView && pView->GetSafeHwnd()) {
			pView->MoveWindow(rcView);
		}
	}
	
}

void CAmdEdt_RightPanelView::OnLButtonDown(UINT nFlags, CPoint point)
{
	
	







}
void CAmdEdt_RightPanelView::OnLButtonUp(UINT nFlags, CPoint point)
{
	










	
}
void CAmdEdt_RightPanelView::OnMouseMove(UINT nFlags, CPoint point)
{
	CView::OnMouseMove(nFlags, point);
	




























}

BOOL CAmdEdt_RightPanelView::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{
	
	return TRUE;
}
void CAmdEdt_RightPanelView::OnRButtonDown(UINT nFlags, CPoint point)
{
	
	

}
void CAmdEdt_RightPanelView::OnRButtonUp(UINT nFlags, CPoint point)
{
	
	AFX_MANAGE_STATE(AfxGetAppModuleState())
	
}
LRESULT CAmdEdt_RightPanelView::OnMouseLeave(WPARAM wParam, LPARAM lParam)
{
	m_uStatus &= (~CBS_OVER);
	m_uStatus &= (~CBS_TRACKING);
	






	return 0;
}
LRESULT CAmdEdt_RightPanelView::OnMouseHover(WPARAM wParam, LPARAM lParam)
{

	CView::OnMouseLeave();
	return 0;
}

void CAmdEdt_RightPanelView::OnTimer(UINT_PTR nIDEvent)
{
	
	CView::OnTimer(nIDEvent);
}
void CAmdEdt_RightPanelView::OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	






	
}

void CAmdEdt_RightPanelView::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	
	if (nChar == VK_F11 || nChar == VK_ESCAPE) {
		m_pPDFView->OnKeyDown(nChar, nRepCnt, nFlags);
	}

}


void CAmdEdt_RightPanelView::OnShowWindow(BOOL bShow, UINT nStatus)
{
	CView::OnShowWindow(bShow, nStatus);

	
}
