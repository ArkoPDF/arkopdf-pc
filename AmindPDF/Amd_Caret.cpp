#include "pch.h"
#include "Amd_Caret.h"
#include "Amd_PageViewImpl.h"
#include "AmindPDFView.h"
#include "pdfview.h"

CAmdEdt_Caret::CAmdEdt_Caret()
{
	m_bShow = FALSE;
	m_pPageView = NULL;
}
CAmdEdt_Caret::~CAmdEdt_Caret()
{

}


void CAmdEdt_Caret::Show(iAmdEdt_PageView* pPageView, const PDSDK_FloatPoint& ptTop, const PDSDK_FloatPoint& ptBottom)
{
	
	Hide();

	
	m_pPageView = pPageView;
	m_ptTop = ptTop;
	m_ptBottom = ptBottom;

	CAmdEdt_PDFView* pView = (CAmdEdt_PDFView*)pPageView->GetContainView();
	if (pView) {
		m_bShow = TRUE;
	
	
	
		pView->SetTimer(TIMER_CARET, 500, NULL);
	}
}
void CAmdEdt_Caret::Hide() 
{
	BOOL bUpdate = TRUE;
	if (!m_bShow) {
		bUpdate = FALSE;
	}
	
	if (m_pPageView) {
		CAmdEdt_PDFView* pView = (CAmdEdt_PDFView*)m_pPageView->GetContainView();
		if (pView) {
			pView->KillTimer(TIMER_CARET);
		}
	}
	if(bUpdate)
		Update();
	m_bShow = FALSE;
	
}

void CAmdEdt_Caret::Reset()
{
	
	if (m_pPageView) {
		CAmdEdt_PDFView* pView = (CAmdEdt_PDFView*)m_pPageView->GetContainView();
		if (pView) {
			pView->KillTimer(TIMER_CARET);
		}
	}
	m_pPageView = NULL;
	m_bShow = FALSE;
}

void CAmdEdt_Caret::Draw(HDC hDC)
{
	if (m_pPageView && m_bShow) {
		CPoint top, bottom;
		m_pPageView->PDFToView(m_ptTop, top);
		m_pPageView->PDFToView(m_ptBottom, bottom);

		CDC dc;
		dc.Attach(hDC);

		CPen pen;
		pen.CreatePen(PS_SOLID, 1, RGB(0, 0, 0));
		CPen* pOldPen = (CPen*)dc.SelectObject(&pen);
		dc.MoveTo(top);
		dc.LineTo(bottom);
		dc.SelectObject(pOldPen);
		pen.DeleteObject();

		dc.Detach();
	}
}
void CAmdEdt_Caret::Update() {
	if (NULL == m_pPageView) {
		return;
	}
	m_bShow = !m_bShow;
	CAmdEdt_PDFView* pView = (CAmdEdt_PDFView*)m_pPageView->GetContainView();
	if (pView) {
		CPoint top, bottom;
		m_pPageView->PDFToView(m_ptTop, top);
		m_pPageView->PDFToView(m_ptBottom, bottom);

		CRgn rgn;
		POINT lpPoints[5] = {
			{top.x-1, top.y-1},
			{bottom.x-1, bottom.y+1},
			{bottom.x + 1, bottom.y+1},
			{top.x + 1, top.y-1},
			{top.x-1, top.y-1}
		};
		rgn.CreatePolygonRgn(lpPoints, 5, WINDING);
		pView->InvalidateRgn(&rgn);
		rgn.DeleteObject();
	}
}