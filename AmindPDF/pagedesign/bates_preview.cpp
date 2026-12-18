#include "pch.h"
#include "bates_preview.h"
#include "../SkinMgr/SkinMgr.h"

CAmdEdt_BatesPrevView::CAmdEdt_BatesPrevView(IPDF_PageDesigner* pDesigner)
	: CWatermarkPreview(pDesigner)
{
	m_nArtType = PAGEART_ELEMENT_TYPE_BATES;
}
CAmdEdt_BatesPrevView::~CAmdEdt_BatesPrevView()
{

}

BEGIN_MESSAGE_MAP(CAmdEdt_BatesPrevView, CWatermarkPreview)
	
	ON_WM_PAINT()
	ON_WM_DESTROY()
	
END_MESSAGE_MAP()

static void _DrawBoundRect(CDC* pDC, CRect& rect, int line_width) {
	CPen pen;
	pen.CreatePen(PS_SOLID, line_width, CSkinMgr::Get()->m_clrDlgBlockBorder.ToCOLORREF());
	CPen* pOldPen = (CPen*)pDC->SelectObject(&pen);
	pDC->MoveTo(rect.left, rect.top);
	pDC->LineTo(rect.right- line_width, rect.top);
	pDC->LineTo(rect.right- line_width, rect.bottom-line_width);
	pDC->LineTo(rect.left, rect.bottom-line_width);
	pDC->LineTo(rect.left, rect.top);

	pDC->SelectObject(pOldPen);
	pen.DeleteObject();
}
void CAmdEdt_BatesPrevView::OnPaint()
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
	float fPrevRate = float(rect.Height()) / float(rect.Width());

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
		CRect rcPage(left, top, left + page_width, top + page_height);
		memDC.FillSolidRect(rcPage, RGB(255, 255, 255));
		pWinDC->SetDIBits(pBmp, left, 0);
		_DrawBoundRect(&memDC, rcPage, 1);

		pWinDC->Release();
	}
	pCTM->Release();
	pRender->Release();
	pBmp->Release();

	dc.BitBlt(0, 0, rect.Width(), rect.Height(), &memDC, 0, 0, SRCCOPY);
	memDC.SelectObject(pOldBtimap);
	memBitmap.DeleteObject();
	memDC.DeleteDC();
	
	
}

void CAmdEdt_BatesPrevView::OnDestroy()
{
	CWnd::OnDestroy();

}