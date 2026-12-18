#include "pch.h"
#include "AmdEdt_TranslateView.h"
#include "../AmindPDFDoc.h"
#include "../Resource.h"

#include "../Amd_Language.h"


#ifndef SHARED_HANDLERS
#include "../AmindPDF.h"
#endif
#include "../rightpanel.h"
#include "thumbbar_widgets.h"
#include "../Utilities.h"
#include "../Translator.h"
#include "../pdfview.h"

#include "../ui_style.h"
#include "../SkinMgr/SkinMgr.h"
#include "../floatwnd/TranslatePane.h"




BEGIN_MESSAGE_MAP(CAmdEdt_TranslateView, CView)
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
	ON_WM_TIMER()
	ON_WM_VSCROLL()
	ON_WM_ERASEBKGND()
	ON_WM_KEYDOWN()
	
	
	ON_MESSAGE(WM_MOUSELEAVE, OnMouseLeave)
	ON_MESSAGE(WM_MOUSEHOVER, OnMouseHover)
	ON_MESSAGE(UMSG_COMBO_SEL_CHANGE, &CAmdEdt_TranslateView::OnUserMsgComboSelChange)

	ON_COMMAND(ID_EDIT_UNDO, &CAmdEdt_TranslateView::OnEditUndo)
	ON_COMMAND(ID_EDIT_REDO, &CAmdEdt_TranslateView::OnEditRedo)

	ON_COMMAND(ID_TRANSEVIEW_COPYSRC, &CAmdEdt_TranslateView::OnCopySrc)
	ON_COMMAND(ID_TRANSEVIEW_COPYRESULT, &CAmdEdt_TranslateView::OnCopyResult)
	ON_COMMAND(ID_TRANSEVIEW_COPYALL, &CAmdEdt_TranslateView::OnCopyAll)
	ON_COMMAND(ID_TRANSEVIEW_LOCKRESULT, &CAmdEdt_TranslateView::OnLockResult)
	ON_COMMAND(ID_TRANSEVIEW_TRANSMODE, &CAmdEdt_TranslateView::OnTransMode)
	ON_COMMAND(ID_TRANSEVIEW_ZOOMTEXT, &CAmdEdt_TranslateView::OnTransZoom)
END_MESSAGE_MAP()

CAmdEdt_TranslateView::CAmdEdt_TranslateView()
{
	m_pAmdEdtDoc = NULL;
	m_bLoceTransResult = FALSE;
	m_fZoomText = 1.f;

	m_bInitUI = FALSE;
	m_iEngine = ENGINE_TRANS_GOOGLE; 

	m_iLanFrom = 0;
	m_iLanTo = -1;

	LoadTextFont(FW_BOLD, 1.f);
	m_pPageView = NULL;
	m_pTool = NULL;

}
CAmdEdt_TranslateView::~CAmdEdt_TranslateView()
{

}
void CAmdEdt_TranslateView::LoadTextFont(int weight, float zoom)
{
	if (m_fontResult.GetSafeHandle()) {
		m_fontResult.DeleteObject();
	}
	NONCLIENTMETRICS ncm;
	memset(&ncm, 0, sizeof(NONCLIENTMETRICS));
#if(WINVER >= 0x0600)
	ncm.cbSize = sizeof(NONCLIENTMETRICS) - sizeof(ncm.iPaddedBorderWidth);
#else
	ncm.cbSize = sizeof(NONCLIENTMETRICS);
#endif
	VERIFY(SystemParametersInfo(SPI_GETNONCLIENTMETRICS, sizeof(NONCLIENTMETRICS), &ncm, 0));
	LOGFONT lfFont;
	memset(&lfFont, 0, sizeof(lfFont));
	lfFont.lfHeight = ncm.lfCaptionFont.lfHeight * zoom;
	




	lfFont.lfWeight |= weight;
	lstrcpy(lfFont.lfFaceName, ncm.lfCaptionFont.lfFaceName);
	
	m_fontResult.CreateFontIndirectW(&lfFont);
}

void CAmdEdt_TranslateView::CalcLayoutSize(int& width, int& height)
{
	float xScale = 0.f; float yScale = 0.f;
	theApp.GetCurDPIScale(xScale, yScale);
	float scale = min(xScale, yScale);
	CRect rcClient;
	this->GetClientRect(&rcClient);
	
}

void CAmdEdt_TranslateView::OnInitialUpdate()
{
	CView::OnInitialUpdate();
	

	
}
void CAmdEdt_TranslateView::OnDraw(CDC* pDC)
{
	CRect rcClient;
	this->GetClientRect(&rcClient);

	CDC memDC;
	memDC.CreateCompatibleDC(pDC);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(pDC, rcClient.Width(), rcClient.Height());
	CBitmap* pOldBmp = memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);
	memDC.FillSolidRect(rcClient, CSkinMgr::Get()->m_clrDlgBg.ToCOLORREF());

	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	pWinDC->Attach(memDC.GetSafeHdc());

	
	

	pDC->BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);

	pWinDC->Release();
	if (pOldBmp) {
		memDC.SelectObject(pOldBmp);
	}
	memBmp.DeleteObject();
	memDC.DeleteDC();


}

BOOL CAmdEdt_TranslateView::PreTranslateMessage(MSG* pMsg)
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
BOOL CAmdEdt_TranslateView::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;
}

static IPDF_DIBitmap* _LoadBmps(const CString& csImg, int width, int height)
{

	IPDF_Document* pDoc = PDSDK_NewDocument();
	int n = pDoc->Open(csImg);
	if (n != 0) {
		PDSDK_ReleaseDocument(pDoc);
		return NULL;
	}

	IPDF_Page* pPage = pDoc->GetPage(0);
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
class CTransZoomBtn : public CAmdEdt_TitleBtn
{
public:
	CTransZoomBtn() {}
	virtual ~CTransZoomBtn() {}

	virtual void DrawButton(Gdiplus::Graphics&  graphics, CDC* pDC, IPDF_WindowsDevice* pWindDC)
	{
		if (m_bHovering) {
			pDC->FillSolidRect(m_rect, CSkinMgr::Get()->m_clrDlgBtnHov.ToCOLORREF());
		}
		CAmdEdt_TitleBtn::DrawButton(graphics, pDC, pWindDC);
	}

};
int CAmdEdt_TranslateView::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CView::OnCreate(lpCreateStruct) == -1)
		return -1;

	EnableToolTips(TRUE);
	m_TipCtrl.Create(this);
	m_TipCtrl.Activate(TRUE);
	










	return 0;
}
void CAmdEdt_TranslateView::OnClose()
{
	CView::OnClose();
}
void CAmdEdt_TranslateView::OnDestroy()
{
	
	if (m_fontResult.GetSafeHandle()) {
		m_fontResult.DeleteObject();
	}
	
	if (m_TipCtrl.GetSafeHwnd()) {
		m_TipCtrl.DestroyWindow();
	}
	if (m_pTransPane) {
	
	
	
	}

	CView::OnDestroy();
}
void CAmdEdt_TranslateView::OnEditRedo()
{
	m_pAmdEdtDoc->GetUndo()->Redo();
}



void CAmdEdt_TranslateView::OnEditUndo()
{
	m_pAmdEdtDoc->GetUndo()->Undo();
}

void CAmdEdt_TranslateView::OnSize(UINT nType, int cx, int cy)
{
	CView::OnSize(nType, cx, cy);

	if (0 == cx || 0 == cy) {
		return;
	}
	CRect rcClient;
	this->GetClientRect(&rcClient);



}

void CAmdEdt_TranslateView::OnLButtonDown(UINT nFlags, CPoint point)
{
	CAmdEdt_ToolBtnGroup* pHiTestGroup = NULL;
	

	CWnd::OnLButtonDown(nFlags, point);

}
void CAmdEdt_TranslateView::OnLButtonUp(UINT nFlags, CPoint point)
{
	CAmdEdt_RightPanelView* pParent = (CAmdEdt_RightPanelView*)this->GetParent();
	
	CWnd::OnLButtonUp(nFlags, point);
}
void CAmdEdt_TranslateView::OnMouseMove(UINT nFlags, CPoint point)
{
	CWnd::OnMouseMove(nFlags, point);
	::SetCursor(::LoadCursor(NULL, IDC_ARROW));
	if (0 == (CBS_TRACKING & m_uStatus)) {
		TRACKMOUSEEVENT tme;
		tme.cbSize = sizeof(tme);
		tme.hwndTrack = m_hWnd;
		tme.dwFlags = TME_LEAVE | TME_HOVER;
		tme.dwHoverTime = 1;
		if (_TrackMouseEvent(&tme)) {
			m_uStatus |= CBS_TRACKING;
		}
		else {
			m_uStatus &= (~CBS_TRACKING);
		}
	}
	
}

BOOL CAmdEdt_TranslateView::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{
	return TRUE;
}
void CAmdEdt_TranslateView::OnRButtonDown(UINT nFlags, CPoint point)
{
	

}
void CAmdEdt_TranslateView::OnRButtonUp(UINT nFlags, CPoint point)
{
	
}
LRESULT CAmdEdt_TranslateView::OnMouseLeave(WPARAM wParam, LPARAM lParam)
{
	m_uStatus &= (~CBS_OVER);
	m_uStatus &= (~CBS_TRACKING);
	
	return 0;
}
LRESULT CAmdEdt_TranslateView::OnMouseHover(WPARAM wParam, LPARAM lParam)
{

	CWnd::OnMouseHover(0,0);
	return 0;
}










LRESULT CAmdEdt_TranslateView::OnUserMsgComboSelChange(WPARAM wParam, LPARAM lParam) {
	int ctrlID = (int)wParam;
	if (!m_bInitUI) {
		return 0;
	}
	
	return 0;
}
static void _SetClipBoardText(const CString& csText)
{
	BOOL bOpened = ::OpenClipboard(NULL);
	if (!bOpened) {
		return;
	}
	::EmptyClipboard();
	
	if (!csText.IsEmpty())
	{
		DWORD dwBytes = csText.GetLength() * 2 + 32;
		HGLOBAL hMem;
		hMem = ::GlobalAlloc(0, dwBytes);
		wchar_t* pMem = (wchar_t*)::GlobalLock(hMem);

		if (pMem == NULL) {

			
			
			return;
		}
		memset(pMem, 0, dwBytes);
		wcscpy_s(pMem, csText.GetLength() + 1, (LPCWSTR)csText);

		::GlobalUnlock(hMem);
		::SetClipboardData(CF_UNICODETEXT, hMem);
	}
	::CloseClipboard();
}
void CAmdEdt_TranslateView::OnCopySrc()
{
	IPDF_PageText* pPageText = m_pPageView->GetPageText();
	if (NULL == pPageText) {
		return;
	}
	int iStart = -1, iEnd = -1;
	m_pPageView->GetSelText(iStart, iEnd);
	if (iStart >= 0 && iEnd >= 0) {
		CString csText = pPageText->GetSelectedChars(iStart, iEnd);
		if (!csText.IsEmpty()) {
			_SetClipBoardText(csText);

		}
	}
}
void CAmdEdt_TranslateView::OnCopyResult()
{

}
void CAmdEdt_TranslateView::OnCopyAll()
{
	
}
void CAmdEdt_TranslateView::OnLockResult()
{
	m_bLoceTransResult = !m_bLoceTransResult;
}
void CAmdEdt_TranslateView::OnTransMode()
{

}
static float g_fontsizescal[] = { 0.5f, 0.75f, 1.f, 1.1f, 1.5f, 1.75f, 2.f, 2.5f, 3.f, 4.5f, 6.f, 7.5f, 9.f, 12.f };
static UINT g_uMenuIDs[] = {ID_ZOOMTRANS_50, ID_ZOOMTRANS_75, ID_ZOOMTRANS_100, 
ID_ZOOMTRANS_110, ID_ZOOMTRANS_150, ID_ZOOMTRANS_175, ID_ZOOMTRANS_200, ID_ZOOMTRANS_250, 
ID_ZOOMTRANS_300, ID_ZOOMTRANS_450, ID_ZOOMTRANS_600, ID_ZOOMTRANS_750, ID_ZOOMTRANS_900, ID_ZOOMTRANS_1200, };

static float _GetZoomFactor(UINT nID) {
	int nIDs = sizeof(g_uMenuIDs) / sizeof(UINT);
	for (int i = 0; i < nIDs; i++) {
		if (nID == g_uMenuIDs[i]) {
			return g_fontsizescal[i];
		}
	}
	return 1.f;
}
static UINT _GetMenuID(float zoom) {
	int nZoom = sizeof(g_fontsizescal) / sizeof(float);
	for (int i = 0; i < nZoom; i++) {
		if (zoom == g_fontsizescal[i]) {
			return g_uMenuIDs[i];
		}
	}
	return ID_ZOOMTRANS_100;
}
void CAmdEdt_TranslateView::OnTransZoom()
{
	
}
void CAmdEdt_TranslateView::DoTranslate(iAmdEdt_PageView* pPageView, const CString& csSrc)
{
	
	m_pPageView = pPageView;
	m_csSrc = csSrc;



	
}

void CAmdEdt_TranslateView::OnTimer(UINT_PTR nIDEvent)
{
	
	CView::OnTimer(nIDEvent);
}
void CAmdEdt_TranslateView::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	
	CAmdEdt_RightPanelView* pPanel = (CAmdEdt_RightPanelView*)this->GetParent();
	if (nChar == VK_F11 || nChar == VK_ESCAPE) {
		
		pPanel->OnKeyDown(nChar, nRepCnt, nFlags);
	}
	if (nChar == L'P') {
		BOOL bC = (HIBYTE(::GetKeyState(VK_CONTROL)) != 0);
		if (bC) {
			pPanel->m_pPDFView->OnFilePrint();
		}
	}
}

