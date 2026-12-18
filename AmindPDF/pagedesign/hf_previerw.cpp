#include "pch.h"
#include "hf_previerw.h"
#include "hf_dlg.h"
#include "../SkinMgr/SkinMgr.h"

CAmdEdt_HFPrevView::CAmdEdt_HFPrevView(IPDF_PageDesigner* pDesigner)
	: CWatermarkPreview(pDesigner)
{
	m_nArtType = PAGEART_ELEMENT_TYPE_HEADERANDFOOTER;
}
CAmdEdt_HFPrevView::~CAmdEdt_HFPrevView()
{

}

BEGIN_MESSAGE_MAP(CAmdEdt_HFPrevView, CWatermarkPreview)
	
	ON_WM_PAINT()
	ON_WM_DESTROY()
	
END_MESSAGE_MAP()

void CAmdEdt_HFPrevView::OnPaint()
{
	CPaintDC dc(this); 
	if (!m_pCurPage) {
		return;
	}
	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap memBitmap;
	CRect rect;
	GetClientRect(&rect);

	int width = rect.Width();
	int height = rect.Height();

	memBitmap.CreateCompatibleBitmap(&dc, width, height);
	
	CBitmap* pOldBtimap = memDC.SelectObject(&memBitmap);
	
	memDC.FillSolidRect(rect, CSkinMgr::Get()->m_clrDlgBlockBg.ToCOLORREF());

	int logx = memDC.GetDeviceCaps(LOGPIXELSX);
	int logy = memDC.GetDeviceCaps(LOGPIXELSY);
	int page_width = m_pCurPage->GetWidth() / 72.f * logx + 0.5f;
	int page_height = m_pCurPage->GetHeight() / 72.f * logy + 0.5f;
	
	float scale = 1.f;
	if (page_width > width) {
		scale = (float)width / (float)page_width;
	}

	if (page_height > height) {
		float sc = (float)height / (float)page_height;
		if (sc < scale) {
			scale = sc;
		}
	}
	page_width *= scale;
	page_height *= scale;


	
	
	
	
	IPDF_Matrix* pCTM = PDSDK_NewMatrix();




	
	m_pCurPage->GetDisplayMatrix(pCTM, 0, 0, page_width, page_height, 0);
	IPDF_DIBitmap* pBmp = PDSDK_NewDIBitmap(DIB_ARGB, page_width, page_height);
	pBmp->Clear(COLOR_ARGB_MAKE(255, 255, 255, 255));
	IPDF_RenderContext* pRender = PDSDK_NewRenderContext();
	pRender->Create(m_pCurPage, pCTM);
	RENDER_OPTION opt;
	opt.m_BackColor = COLOR_ARGB_MAKE(0, 255, 255, 255);
	opt.m_ForeColor = COLOR_ARGB_MAKE(0, 0, 0, 0);
	opt.m_ColorMode = PDSDK_RENDER_COLOR_NORMAL;
	opt.m_Flags = PDSDK_RENDER_CLEARTYPE;
	pRender->Render(pBmp, pCTM, &opt);
	IPDF_AnnotList* pAnnots = m_pCurPage->LoadAnnotList();
	if (pAnnots) {
		int nAnnots = pAnnots->Count();
		for (int i = 0; i < nAnnots; i++) {
			IPDF_Annot* pAnnot = pAnnots->GetAnnot(i);
			pAnnot->DrawAnnot(m_pCurPage, pBmp, pCTM, ANNOT_APPEARANCE_NORMAL);
		}
		pAnnots->Release();
	}

	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	if (pWinDC) {
		pWinDC->Attach(memDC.GetSafeHdc());

		
	
		int left = (width - page_width) / 2;
		int top = (height - page_height) / 2;

		int line_width = 1;
		CRect rcPage(left, top, left + page_width- line_width, top + page_height- line_width);
		memDC.FillSolidRect(rcPage, RGB(255, 255, 255));
		pWinDC->SetDIBits(pBmp, left, top);
		pWinDC->Release();

		m_nPreViewOffsetX = left;
		m_nPreViewOffsetY = top;
		
		DrawMarginLines(&memDC, m_pCurPage, pCTM, rcPage);
		
		{
			
			CPen pen;
			pen.CreatePen(PS_SOLID, line_width, CSkinMgr::Get()->m_clrDlgBlockBorder.ToCOLORREF());
			CPen* pOldPen = (CPen*)memDC.SelectObject(&pen);
			memDC.MoveTo(rcPage.left, rcPage.top);
			memDC.LineTo(rcPage.right, rcPage.top);
			memDC.LineTo(rcPage.right, rcPage.bottom);
			memDC.LineTo(rcPage.left, rcPage.bottom);
			memDC.LineTo(rcPage.left, rcPage.top);

			memDC.SelectObject(pOldPen);
			pen.DeleteObject();
		}
	}

	dc.BitBlt(0, 0, rect.Width(), rect.Height(), &memDC, 0, 0, SRCCOPY);

	pCTM->Release();
	pRender->Release();
	pBmp->Release();

	memDC.SelectObject(pOldBtimap);
	memBitmap.DeleteObject();
	memDC.DeleteDC();
	
}

void CAmdEdt_HFPrevView::OnDestroy()
{
	CWnd::OnDestroy();

}