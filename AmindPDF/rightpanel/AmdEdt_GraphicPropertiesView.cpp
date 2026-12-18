#include "pch.h"
#include "AmdEdt_GraphicPropertiesView.h"


IMPLEMENT_DYNCREATE(CAmdEdt_GraphicPropertyView, CView)

BEGIN_MESSAGE_MAP(CAmdEdt_GraphicPropertyView, CView)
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
	
	
	ON_MESSAGE(WM_MOUSELEAVE, OnMouseLeave)
	ON_MESSAGE(WM_MOUSEHOVER, OnMouseHover)
END_MESSAGE_MAP()

CAmdEdt_GraphicPropertyView::CAmdEdt_GraphicPropertyView()
{

}
CAmdEdt_GraphicPropertyView::~CAmdEdt_GraphicPropertyView()
{

}
void CAmdEdt_GraphicPropertyView::CalcLayoutSize(int& width, int& height)
{

}
void CAmdEdt_GraphicPropertyView::OnInitialUpdate()
{
	CView::OnInitialUpdate();

	
}
void CAmdEdt_GraphicPropertyView::OnDraw(CDC* pDC)
{

	CRect rcClient;
	this->GetClientRect(&rcClient);

	CDC memDC;
	memDC.CreateCompatibleDC(pDC);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(pDC, rcClient.Width(), rcClient.Height());
	memDC.SelectObject(&memBmp);
	
	


	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);

	
	






	pDC->BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	memDC.DeleteDC();


}
BOOL CAmdEdt_GraphicPropertyView::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;
}

int CAmdEdt_GraphicPropertyView::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CView::OnCreate(lpCreateStruct) == -1)
		return -1;
	return 0;
}
void CAmdEdt_GraphicPropertyView::OnClose()
{
	CView::OnClose();
}
void CAmdEdt_GraphicPropertyView::OnDestroy()
{

	CView::OnDestroy();
}

void CAmdEdt_GraphicPropertyView::OnSize(UINT nType, int cx, int cy)
{
	CView::OnSize(nType, cx, cy);

	if (0 == cx || 0 == cy) {
		return;
	}

	CRect rcClient;
	this->GetClientRect(&rcClient);

}


void CAmdEdt_GraphicPropertyView::OnLButtonDown(UINT nFlags, CPoint point)
{

	CWnd::OnLButtonDown(nFlags, point);
}


void CAmdEdt_GraphicPropertyView::OnLButtonUp(UINT nFlags, CPoint point)
{

	CWnd::OnLButtonUp(nFlags, point);
}
void CAmdEdt_GraphicPropertyView::OnMouseMove(UINT nFlags, CPoint point)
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

BOOL CAmdEdt_GraphicPropertyView::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{

	return TRUE;
}
void CAmdEdt_GraphicPropertyView::OnRButtonDown(UINT nFlags, CPoint point)
{
	

}
void CAmdEdt_GraphicPropertyView::OnRButtonUp(UINT nFlags, CPoint point)
{
	
	











}
LRESULT CAmdEdt_GraphicPropertyView::OnMouseLeave(WPARAM wParam, LPARAM lParam)
{
	m_uStatus &= (~CBS_OVER);
	m_uStatus &= (~CBS_TRACKING);

	return 0;
}
LRESULT CAmdEdt_GraphicPropertyView::OnMouseHover(WPARAM wParam, LPARAM lParam)
{

	CWnd::OnMouseLeave();
	return 0;
}

void CAmdEdt_GraphicPropertyView::OnTimer(UINT_PTR nIDEvent)
{

	CView::OnTimer(nIDEvent);
}
void CAmdEdt_GraphicPropertyView::OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	SCROLLINFO scrollinfo;
	scrollinfo.cbSize = sizeof(SCROLLINFO);
	scrollinfo.fMask = SIF_ALL;
	GetScrollInfo(SB_VERT, &scrollinfo);
	


	CRect rc;
	GetClientRect(&rc);

	BOOL bUpdateView = TRUE;
	switch (nSBCode) {
	case SB_LINEDOWN:

		break;
	case SB_LINEUP:

		break;
	case SB_PAGEDOWN:
		

		break;
	case SB_PAGEUP:
		

		break;
	case SB_BOTTOM:

		break;

	case SB_TOP:

		break;
	case SB_THUMBTRACK:
	{

		break;
	}
	case SB_THUMBPOSITION:
	{
		break;
	}
	default:
		break;
	}


	








	
	
	
}