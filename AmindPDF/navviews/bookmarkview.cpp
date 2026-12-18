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

#include "bookmarkview.h"

IMPLEMENT_DYNCREATE(CAmdEdt_NavBookmarkView, CView)

BEGIN_MESSAGE_MAP(CAmdEdt_NavBookmarkView, CView)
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


CAmdEdt_NavBookmarkView::CAmdEdt_NavBookmarkView()
{
	m_pRightPanleView = NULL;
}
CAmdEdt_NavBookmarkView::~CAmdEdt_NavBookmarkView()
{
}



void CAmdEdt_NavBookmarkView::OnInitialUpdate()
{
	CView::OnInitialUpdate();
}
void CAmdEdt_NavBookmarkView::OnDraw(CDC* pDC)
{
	
























}
BOOL CAmdEdt_NavBookmarkView::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;
}

int CAmdEdt_NavBookmarkView::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CView::OnCreate(lpCreateStruct) == -1)
		return -1;

	return 0;
}
void CAmdEdt_NavBookmarkView::OnClose()
{
	CView::OnClose();
}
void CAmdEdt_NavBookmarkView::OnDestroy()
{

	CView::OnDestroy();
}

void CAmdEdt_NavBookmarkView::OnSize(UINT nType, int cx, int cy)
{
	CView::OnSize(nType, cx, cy);

	if (0 == cx || 0 == cy) {
		return;
	}
	
	CRect rcClient;
	this->GetClientRect(&rcClient);
	
}


void CAmdEdt_NavBookmarkView::OnLButtonDown(UINT nFlags, CPoint point)
{
	
	CWnd::OnLButtonDown(nFlags, point);
}
void CAmdEdt_NavBookmarkView::OnLButtonUp(UINT nFlags, CPoint point)
{
	
	CWnd::OnLButtonUp(nFlags, point);
}
void CAmdEdt_NavBookmarkView::OnMouseMove(UINT nFlags, CPoint point)
{
	CWnd::OnMouseMove(nFlags, point);
	
}
void CAmdEdt_NavBookmarkView::OnRButtonDown(UINT nFlags, CPoint point)
{
	CWnd::OnRButtonDown(nFlags, point);
}
void CAmdEdt_NavBookmarkView::OnRButtonUp(UINT nFlags, CPoint point)
{
	CWnd::OnRButtonUp(nFlags, point);
}
LRESULT CAmdEdt_NavBookmarkView::OnMouseLeave(WPARAM wParam, LPARAM lParam)
{
	m_uStatus &= (~CBS_OVER);
	m_uStatus &= (~CBS_TRACKING);

	return 0;
}
LRESULT CAmdEdt_NavBookmarkView::OnMouseHover(WPARAM wParam, LPARAM lParam)
{

	CWnd::OnMouseLeave();
	return 0;
}