#include "pch.h"
#ifndef SHARED_HANDLERS
#include "AmindPDF.h"
#endif
#include "AmindPDFView.h"
#include "pdfview.h"
#include "Amd_PageViewImpl.h"
#include "AmindPDFDoc.h"
#include "PDSDK/include/ipdf_render.h"
#include "internalSDK/iAmdEdt_Names.h"
#include "SkinMgr/SkinMgr.h"


IPDF_Document* CRenderEventHandler::GetDocument()
{
	return m_pView->GetAmdEdtDoc()->GetPDDoc();
}
IPDF_Page* CRenderEventHandler::GetPage(int page_index)
{
	return m_pView->GetPageView(page_index)->GetPDPage();
}
int CRenderEventHandler::ParsePage(int page_index)
{
	IPDF_Page* pSDKPage = GetPage(page_index);
	pSDKPage->ParseContent();
	return 1;
}
int CRenderEventHandler::IsPageLocked()
{
	return FALSE;
}


unsigned int CRenderEventHandler::GetTickCount()
{
	return ::GetTickCount();
}


void CRenderEventHandler::OnBeforeDraw(IPDF_DIBitmap* bmp)
{
}
void CRenderEventHandler::OnAfterDraw(IPDF_DIBitmap* bmp)
{
}
#define  DRAW_LINE_TOP 1
#define  DRAW_LINE_LEFT 2
#define  DRAW_LINE_BOTTOM 3
#define  DRAW_LINE_RIGHT  4






























































































































static void  _DrawShawdowLine(CDC* pDC, IPDF_FxgeDevice * pFXDC, CRect rcMargin, CRect  rcClient, WORD unFlag)
{
	
	CPoint sp, ep;
	if (unFlag == DRAW_LINE_TOP)
	{
		sp.x = (rcClient.left > rcMargin.left) ? rcClient.left : rcMargin.left;
		sp.y = rcMargin.top;

		ep.x = (rcClient.right < rcMargin.right) ? rcClient.right : rcMargin.right;
		ep.y = rcMargin.top;

		pFXDC->DrawCosmeticLine((float)sp.x, (float)sp.y, (float)ep.x,
			(float)ep.y,
			COLOR_ARGB_MAKE(100, 206, 214, 225));

	}
	if (unFlag == DRAW_LINE_LEFT)
	{
		sp.y = (rcClient.top > rcMargin.top) ? rcClient.top : rcMargin.top;
		sp.x = rcMargin.left;

		ep.y = (rcClient.bottom < rcMargin.bottom) ? rcClient.bottom : rcMargin.bottom;
		ep.x = rcMargin.left;
		pFXDC->DrawCosmeticLine((float)sp.x, (float)sp.y, (float)ep.x, (float)ep.y,
			COLOR_ARGB_MAKE(100, 206, 214, 225));
	}
	if (unFlag == DRAW_LINE_BOTTOM)
	{
		sp.x = (rcClient.left > rcMargin.left) ? rcClient.left : rcMargin.left;
		sp.y = rcMargin.bottom;


		ep.x = (rcClient.right < rcMargin.right) ? rcClient.right : rcMargin.right;
		ep.y = rcMargin.bottom;

		pFXDC->DrawCosmeticLine((float)sp.x, (float)sp.y, (float)ep.x, (float)ep.y,
			COLOR_ARGB_MAKE(100, 206, 214, 225), PDSDK_FILL_WINDING, 45);

	}
	if (unFlag == DRAW_LINE_RIGHT)
	{
		sp.y = (rcClient.top > rcMargin.top) ? rcClient.top : rcMargin.top;
		sp.x = rcMargin.right;

		ep.y = (rcClient.bottom < rcMargin.bottom) ? rcClient.bottom : rcMargin.bottom;
		ep.x = rcMargin.right;

		pFXDC->DrawCosmeticLine((float)sp.x, (float)sp.y, (float)ep.x, (float)ep.y,
			COLOR_ARGB_MAKE(100, 206, 214, 225));
	}
}
void CRenderEventHandler::OnDrawBackground(IPDF_DIBitmap* bmp)
{
	
	
	Gdiplus::Color clr = CSkinMgr::Get()->m_clrViewBg;
	bmp->Clear(COLOR_ARGB_MAKE(clr.GetA(), clr.GetR(), clr.GetG(), clr.GetB()));
}
void CRenderEventHandler::OnDrawPShawdow(IPDF_DIBitmap* bmp, int page_index)
{
	PDSDK_Rect rcPage = m_pView->GetViewer()->GetPageRectInCanvas(page_index);
	CRect rcPageRect;
	rcPageRect.left = rcPage.left; rcPageRect.right = rcPage.right; rcPageRect.top = rcPage.top; rcPageRect.bottom = rcPage.bottom;

	CRect rcClient;
	m_pView->GetClientRect(rcClient);
	IPDF_FxgeDevice* pFxgeDevice = PDSDK_CreateFxgeDevice();
	pFxgeDevice->Attach(bmp);
	CDC* pDC = m_pView->GetDC();
	_DrawShawdowLine(pDC, pFxgeDevice, rcPageRect, rcClient, DRAW_LINE_TOP);
	_DrawShawdowLine(pDC, pFxgeDevice, rcPageRect, rcClient, DRAW_LINE_LEFT);
	_DrawShawdowLine(pDC, pFxgeDevice, rcPageRect, rcClient, DRAW_LINE_BOTTOM);
	_DrawShawdowLine(pDC, pFxgeDevice, rcPageRect, rcClient, DRAW_LINE_RIGHT);
	m_pView->ReleaseDC(pDC);
	pFxgeDevice->Release();
}
void CRenderEventHandler::OnPageVisible(int page_index, int visible)
{
	CAmdEdt_PageViewImpl* pPageView = m_pView->GetPageView(page_index);
	if (NULL == pPageView) {
		return;
	}
	pPageView->SetVisible(visible);
	if (visible) {
		if (theApp.HasLicense()) {
			BOOL bRemoved = pPageView->RemoveTrailMark();
			if (bRemoved) {
				m_pView->Invalidate();
				if (m_pView->GetAmdEdtDoc()) {
					m_pView->GetAmdEdtDoc()->SetChanged(TRUE);
				}
			}
		}
		
		m_pView->AddVisible(page_index);
		iAmdEdt_Tool* pCurTool = theApp.GetCurTool();
		if (pCurTool) {
			const char* pszName = pCurTool->GetName();
			if (0 == strcmp(pszName, TNAME_EDITPARA)) {
				pPageView->DoContentStructAnalys();
			}
			
		}
		
	}
	else {
		m_pView->RemoveVisible(page_index);
	}


}
void CRenderEventHandler::OnPageIndexChange(int page_index)
{

}
void CRenderEventHandler::OnStartRendering()
{
	m_pView->SetTimer(PROGRASIVERENDERTIMER, 0, NULL);
	m_pView->SetTimer(ADDVIEWRECODETIMER, 500, NULL);
	m_pView->m_bProgressiveRendering = TRUE;
}
void CRenderEventHandler::OnFinishRendering()
{
	m_pView->KillTimer(PROGRASIVERENDERTIMER);
	
	m_pView->PostMessage(MSG_DOPAGEEVENT, 0, 0);
	m_pView->m_bProgressiveRendering = FALSE;

	
}
void CRenderEventHandler::OnRenderDataChange()
{

}
void CRenderEventHandler::OnScalePage(int page_index)
{
	m_pView->SetScrolls();

	m_pView->Invalidate();
}
void CRenderEventHandler::OnGotoPage(int page_index)
{
	m_pView->SetScrolls();
	m_pView->Invalidate();
	m_pView->UpdateWindow();
}
