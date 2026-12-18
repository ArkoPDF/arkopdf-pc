#include "pch.h"
#include "sign_place_img.h"


IMPLEMENT_DYNCREATE(CImgSignWnd, CView)

CImgSignWnd::CImgSignWnd()
{
	
	m_image.Create(0, 0, 0);
	
}

CImgSignWnd::~CImgSignWnd()
{
	m_image.Destroy();
}


BEGIN_MESSAGE_MAP(CImgSignWnd, CWnd)
	
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_WM_PAINT()
	
END_MESSAGE_MAP()




void CImgSignWnd::OnPaint()
{
	CPaintDC dc(this);
	CRect rcClient;
	this->GetClientRect(rcClient);
	dc.FillSolidRect(&rcClient, RGB(255, 255, 255));

	if (!m_image.IsNull()) {
		CRect rc = rcClient;
		rc.DeflateRect(1, 1);
		int w = m_image.GetWidth();
		int h = m_image.GetHeight();
		int destW = w;
		int destH = h;
		float scaleX = 1.f;
		if (w > rc.Width()) {
			scaleX = (float)rc.Width() / (float)w;
		}
		float scaleY = 1.f;
		if (h > rc.Height()) {
			scaleY = (float)rc.Height() / (float)h;
		}
		
		float scale = 1.f;
		if (scaleX > scaleY) {
			scale = scaleY;
			destH = rc.Height();
			destW = (float)rc.Width() * scale + 0.5f;
		}
		else if (scaleX < scaleY) {
			scale = scaleX;
			destH = (float)rc.Height() * scale + 0.5f;
			destW = rc.Width();
		}
		int left = rc.left + (rc.Width() - destW) / 2;
		int top = rc.top + (rc.Height() - destH) / 2;
		m_image.Draw(dc.GetSafeHdc(), CRect(left, top, left+destW, top+destH));
		m_image.GetBits();
	}

	
}




void CImgSignWnd::OnLButtonDown(UINT nFlags, CPoint point)
{
	CWnd::OnLButtonDown(nFlags, point);
}
void CImgSignWnd::SetImage(const CString& csImg)
{
	if(!m_image.IsNull())
		m_image.Destroy();

	m_image.Load(csImg);
	this->Invalidate();
}

void CImgSignWnd::OnLButtonUp(UINT nFlags, CPoint point)
{
	


	CWnd::OnLButtonUp(nFlags, point);
}

void CImgSignWnd::OnMouseMove(UINT nFlags, CPoint point)
{
	

	CWnd::OnMouseMove(nFlags, point);
}
