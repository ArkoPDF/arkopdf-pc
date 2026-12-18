#include "pch.h"
#include "../AmindPDF.h"
#include "floatpanebase.h"
#include "../Utilities.h"

CAmdEdt_FloatPaneBase::CAmdEdt_FloatPaneBase()
{
	m_uStatus = 0;
	m_nBlendAplah = 0;
	m_pBackGround = NULL;

}
CAmdEdt_FloatPaneBase::~CAmdEdt_FloatPaneBase()
{
	if (m_pBackGround) {
		delete m_pBackGround;
	}
	
}
void CAmdEdt_FloatPaneBase::CalcSize(int& w, int& h)
{
	w = 0;
	h = 0;
}


BEGIN_MESSAGE_MAP(CAmdEdt_FloatPaneBase, CWnd)
	ON_WM_CREATE()
	ON_WM_DESTROY()
	ON_WM_PAINT()
	ON_WM_SIZE()
	ON_WM_LBUTTONUP()
	ON_WM_LBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_WM_RBUTTONDOWN()
	ON_WM_RBUTTONUP()
	
	ON_MESSAGE(WM_MOUSELEAVE, OnMouseLeave)
END_MESSAGE_MAP()



int CAmdEdt_FloatPaneBase::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	NONCLIENTMETRICS ncm;
	memset(&ncm, 0, sizeof(NONCLIENTMETRICS));
	_GetCaptionLogFont(ncm);

	
	ncm.lfCaptionFont.lfWeight = FW_NORMAL;
	
	return 0;
}
void CAmdEdt_FloatPaneBase::OnDestroy()
{

	CWnd::OnDestroy();
}

void _DrawRoundRectange(Gdiplus::Graphics& g, float x, float y, float Width, float Height, float arcSize, Gdiplus::Color lineColor, float lineWidth, BOOL fillPath, Gdiplus::Color fillColor)
{
	
	float hew = 10;
	float heh = 10;

	
	if (fabs(hew - heh) > 10)
	{
		hew = heh = hew > heh ? heh : hew;
	}

	
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);


	
	Gdiplus::GraphicsPath roundRectPath;

	
	roundRectPath.AddLine(x + hew, y, x + Width - hew, y);  
	roundRectPath.AddArc(x + Width - 2 * hew, y, 2 * hew, 2 * heh, 270, 90); 

	roundRectPath.AddLine(x + Width, y + heh, x + Width, y + Height - heh);  
	roundRectPath.AddArc(x + Width - 2 * hew, y + Height - 2 * heh, 2 * hew, 2 * heh, 0, 90); 

	roundRectPath.AddLine(x + Width - hew, y + Height, x + hew, y + Height);  
	roundRectPath.AddArc(x, y + Height - 2 * heh, 2 * hew, 2 * heh, 90, 90); 

	roundRectPath.AddLine(x, y + Height - heh, x, y + heh);  
	roundRectPath.AddArc(x, y, 2 * hew, 2 * heh, 180, 90); 

	
	if (fillPath)
	{
		if (fillColor.GetAlpha() == 0)
		{
			fillColor = lineColor; 
		}

		
		Gdiplus::SolidBrush brush(fillColor);

		
		g.FillPath(&brush, &roundRectPath);
	}
	
	Gdiplus::Pen pen(lineColor, lineWidth);
	
	g.DrawPath(&pen, &roundRectPath);

}

void _DrawShadow(IPDF_WindowsDevice* pWinDC, const CRect& rcClient, const CRect& rcRealClient) {
	int corn_clr[48] = { 207,211,215,218,221,224,
						208,212,216,219,222,225,
						209,213,217,220,223,226,
						211,215,219,222,225,228,
						212,216,220,223,226,229,
						214,218,222,225,228,231,
						216,220,224,227,229,232,
						221,225,229,232,235,238 };
	
	
	int c[6] = { 187,193,202,207,210,221 };

	int xStart = rcRealClient.left;
	int yStart = rcRealClient.top;
	int xEnd = rcRealClient.right;
	
	for (int i = 0; i < 6; i++) {
		pWinDC->DrawCosmeticLine((float)xStart, (float)yStart - i, (float)xEnd, (float)yStart - i,
			COLOR_ARGB_MAKE(45, c[i], c[i], c[i]), PDSDK_FILL_WINDING, 45);
	}
	
	yStart = rcRealClient.bottom;
	for (int i = 0; i < 6; i++) {
		pWinDC->DrawCosmeticLine((float)xStart, (float)yStart + i, (float)xEnd, (float)yStart + i,
			COLOR_ARGB_MAKE(45, c[i], c[i], c[i]), PDSDK_FILL_WINDING, 45);
	}
	
	xStart = rcClient.left;
	xEnd = rcRealClient.left;
	yStart = rcRealClient.top;
	int yEnd = rcRealClient.bottom;

	for (int i = 0; i < 6; i++) {
		pWinDC->DrawCosmeticLine((float)xEnd - i, (float)yStart, (float)xEnd - i, (float)yEnd,
			COLOR_ARGB_MAKE(45, c[i], c[i], c[i]), PDSDK_FILL_WINDING, 45);
	}

	
	xStart = rcRealClient.right;
	for (int i = 0; i < 6; i++) {
		pWinDC->DrawCosmeticLine((float)xStart + i, (float)yStart, (float)xStart + i, (float)yEnd,
			COLOR_ARGB_MAKE(45, c[i], c[i], c[i]), PDSDK_FILL_WINDING, 45);
	}


	
	xStart = rcClient.left;
	yStart = rcRealClient.top;
	for (int i = 0; i < 6; i++) {
		for (int j = 0; j < 6; j++) {
			int clr = corn_clr[i * 6 + 2 + (5 - j)];
			pWinDC->DrawCosmeticLine((float)xStart + i, (float)yStart - j, (float)xStart + i, (float)yStart - j,
				COLOR_ARGB_MAKE(45, clr, clr, clr), PDSDK_FILL_WINDING, 45);
		}
	}
	
	xStart = rcRealClient.right;
	for (int i = 0; i < 6; i++) {
		for (int j = 0; j < 6; j++) {
			if (i >= 4 && j >= 4)
				continue;
			int clr = corn_clr[i * 6 + 2 + j];
			pWinDC->DrawCosmeticLine((float)xStart + i, (float)yStart - j, (float)xStart + i, (float)yStart - j,
				COLOR_ARGB_MAKE(45, clr, clr, clr), PDSDK_FILL_WINDING, 45);
		}
	}

	
	xStart = rcClient.left;
	yStart = rcRealClient.bottom;
	for (int i = 0; i < 6; i++) {
		for (int j = 0; j < 6; j++) {
			if (i <= 1 && j >= 6)
				continue;
			int clr = corn_clr[i * 6 + (7 - j)];
			pWinDC->DrawCosmeticLine((float)xStart + i, (float)yStart + j, (float)xStart + i, (float)yStart + j,
				COLOR_ARGB_MAKE(45, clr, clr, clr), PDSDK_FILL_WINDING, 45);
		}
	}
	
	xStart = rcRealClient.right;

	for (int i = 0; i < 6; i++) {
		for (int j = 0; j < 8; j++) {
			if (i >= 4 && j >= 6)
				continue;
			int clr = corn_clr[i * 6 + j];
			pWinDC->DrawCosmeticLine((float)xStart + i, (float)yStart + j, (float)xStart + i, (float)yStart + j,
				COLOR_ARGB_MAKE(45, clr, clr, clr), PDSDK_FILL_WINDING, 45);
		}
	}
}
void CAmdEdt_FloatPaneBase::GetRealClient(const CRect& rcClient, CRect& rect)
{
	rect = rcClient;
	rect.DeflateRect(SHADOW_HEIGHT, SHADOW_HEIGHT);
}
void CAmdEdt_FloatPaneBase::DrawBackground(CDC* pCmpDC, CDC* pDC, const CRect& rcDest, int xSrc, int ySrc)
{
	if (m_pBackGround) {
		CDC bkDC;
		bkDC.CreateCompatibleDC(pCmpDC);
		bkDC.SelectObject(m_pBackGround);
		bkDC.SetBkMode(TRANSPARENT);
		pDC->BitBlt(rcDest.left, rcDest.top, rcDest.Width(), rcDest.Height(), &bkDC, xSrc, ySrc, SRCCOPY);
		bkDC.DeleteDC();
	}
}
void CAmdEdt_FloatPaneBase::OnPaint()
{
	CPaintDC dc(this);
	CRect rcClient;
	this->GetClientRect(rcClient);

	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(&dc, rcClient.Width(), rcClient.Height());
	CBitmap* pOldBmp = memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);
	memDC.FillSolidRect(rcClient.left, rcClient.top, rcClient.Width(), rcClient.Height(), RGB(255, 255, 255));

	
	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	pWinDC->Attach(memDC.GetSafeHdc());

	
	DrawBackground(&dc, &memDC, rcClient, 0, 0);
	
	
	CRect rcRealClient;
	GetRealClient(rcClient, rcRealClient);

	_DrawRoundRectange(g, (Gdiplus::REAL)rcRealClient.left, (Gdiplus::REAL)rcRealClient.top,
		(Gdiplus::REAL)rcRealClient.Width(), (Gdiplus::REAL)rcRealClient.Height(),
		4.3f, Gdiplus::Color(255, 228, 228, 228),
		2.0f, TRUE, Gdiplus::Color(255, 254, 254, 254));

	
	
	_DrawShadow(pWinDC, rcClient, rcRealClient);
	


	pWinDC->Release();

	if (m_nBlendAplah > 10) {
		BLENDFUNCTION bf;
		bf.BlendOp = AC_SRC_OVER;
		bf.BlendFlags = 0;
		bf.AlphaFormat = 0;
		bf.SourceConstantAlpha = m_nBlendAplah;
		dc.AlphaBlend(0, 0, rcClient.Width(), rcClient.Height(),
			&memDC, 0, 0, rcClient.Width(), rcClient.Height(), bf);
	}
	else {
		dc.FillSolidRect(rcClient.left, rcClient.top, rcClient.Width(), rcClient.Height(), RGB(255, 255, 255));
		dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	}
	if (pOldBmp) {
		memDC.SelectObject(pOldBmp);
	}
	memBmp.DeleteObject();
	memDC.DeleteDC();
}
void CAmdEdt_FloatPaneBase::CopyBackground(IPDF_DIBitmap* pBackground)
{
	if (m_pBackGround) {
		m_pBackGround->DeleteObject();
		delete m_pBackGround;
	}
	this->ShowWindow(SW_HIDE);
	CRect rcClient;
	this->GetClientRect(&rcClient);

	
	m_pBackGround = new CBitmap;
	CDC bkDC;
	CDC* pDC = GetDC();
	bkDC.CreateCompatibleDC(pDC);
	m_pBackGround->CreateCompatibleBitmap(pDC, rcClient.Width(), rcClient.Height());
	bkDC.SelectObject(m_pBackGround);
	bkDC.SetBkMode(TRANSPARENT);


	CDC bkDC2;
	bkDC2.CreateCompatibleDC(pDC);
	CBitmap bmp;
	bmp.CreateCompatibleBitmap(pDC, pBackground->GetWidth(), pBackground->GetHeight());
	bkDC2.SelectObject(&bmp);
	bkDC2.SetBkMode(TRANSPARENT);

	IPDF_WindowsDevice* pWinDCBack = PDSDK_CreateWindowsDevice();
	if (pWinDCBack) {

		pWinDCBack->Attach(bkDC2.GetSafeHdc());
		pWinDCBack->SetDIBits(pBackground, 0, 0);
		pWinDCBack->Release();
	}


	CWnd* pParent = this->GetParent();
	if (pParent) {
		CRect rcWnd;
		this->GetWindowRect(&rcWnd);
		pParent->ScreenToClient(&rcWnd);
		bkDC.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &bkDC2, rcWnd.left, rcWnd.top, SRCCOPY);
	}

	ReleaseDC(pDC);
	bkDC.DeleteDC();
	bmp.DeleteObject();
	bkDC2.DeleteDC();

	this->ShowWindow(SW_SHOW);
}


void CAmdEdt_FloatPaneBase::CopyBackground(CDC* pParentDC)
{
	if (m_pBackGround) {
		m_pBackGround->DeleteObject();
		delete m_pBackGround;
	}
	this->ShowWindow(SW_HIDE);
	
	m_pBackGround = new CBitmap;
	CWnd* pParent = this->GetParent();
	if (pParent) {
		CRect rcClient;
		this->GetClientRect(&rcClient);
		CDC bkDC;
		CDC* pDC = GetDC();
		bkDC.CreateCompatibleDC(pDC);
		m_pBackGround->CreateCompatibleBitmap(pDC, rcClient.Width(), rcClient.Height());
		bkDC.SelectObject(m_pBackGround);
		bkDC.SetBkMode(TRANSPARENT);


		CRect rcWnd;
		this->GetWindowRect(&rcWnd);
		pParent->ScreenToClient(&rcWnd);

		bkDC.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), pParentDC, rcWnd.left, rcWnd.top, SRCCOPY);


		ReleaseDC(pDC);
		bkDC.DeleteDC();
	}
	this->ShowWindow(SW_SHOW);
}
void CAmdEdt_FloatPaneBase::BuildBackground()
{
	
	if (m_pBackGround) {
		m_pBackGround->DeleteObject();
		delete m_pBackGround;
	}
	this->ShowWindow(SW_HIDE);
	
	m_pBackGround = new CBitmap;
	CWnd* pParent = this->GetParent();
	if (pParent) {
		CRect rcClient;
		this->GetClientRect(&rcClient);
		CDC bkDC;
		CDC* pDC = GetDC();
		bkDC.CreateCompatibleDC(pDC);
		m_pBackGround->CreateCompatibleBitmap(pDC, rcClient.Width(), rcClient.Height());
		bkDC.SelectObject(m_pBackGround);
		bkDC.SetBkMode(TRANSPARENT);


		CRect rcWnd;
		this->GetWindowRect(&rcWnd);
		pParent->ScreenToClient(&rcWnd);
		CDC* pParentDC = pParent->GetDC();
		
		
		
		bkDC.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), pParentDC, rcWnd.left, rcWnd.top, SRCCOPY);
		
		pParent->ReleaseDC(pParentDC);

		ReleaseDC(pDC);
		bkDC.DeleteDC();
	}
	this->ShowWindow(SW_SHOW);
}
void CAmdEdt_FloatPaneBase::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);
	if (cx == 0 || cy == 0)
		return;

	CRect rcClient;
	this->GetClientRect(rcClient);
	

}

void CAmdEdt_FloatPaneBase::OnLButtonDown(UINT nFlags, CPoint point)
{
	
	CWnd::OnLButtonDown(nFlags, point);
}

void CAmdEdt_FloatPaneBase::OnLButtonUp(UINT nFlags, CPoint point)
{

	

	CWnd::OnLButtonUp(nFlags, point);
}
void CAmdEdt_FloatPaneBase::OnMouseMove(UINT nFlags, CPoint point)
{
	CWnd::OnMouseMove(nFlags, point);
	::SetCursor(::LoadCursor(NULL, IDC_ARROW));
	if (0 == (CBS_TRACKING & m_uStatus))
	{
		TRACKMOUSEEVENT tme;
		tme.cbSize = sizeof(tme);
		tme.hwndTrack = m_hWnd;
		tme.dwFlags = TME_LEAVE | TME_HOVER;
		tme.dwHoverTime = 1;
		if (_TrackMouseEvent(&tme))
		{
			m_uStatus |= CBS_TRACKING;
		}
		else
		{
			m_uStatus &= (~CBS_TRACKING);
		}
	}
	
}
void CAmdEdt_FloatPaneBase::OnRButtonDown(UINT nFlags, CPoint point)
{
	CWnd::OnRButtonDown(nFlags, point);
}
void CAmdEdt_FloatPaneBase::OnRButtonUp(UINT nFlags, CPoint point)
{
	CWnd::OnRButtonUp(nFlags, point);
}
LRESULT CAmdEdt_FloatPaneBase::OnMouseLeave(WPARAM wParam, LPARAM lParam)
{
	m_uStatus &= (~CBS_OVER);
	m_uStatus &= (~CBS_TRACKING);
	
	return 0;
}
LRESULT CAmdEdt_FloatPaneBase::OnMouseHover(WPARAM wParam, LPARAM lParam)
{

	CWnd::OnMouseHover(wParam, lParam);
	return 0;
}

LRESULT CAmdEdt_FloatPaneBase::OnIdleUpdateCmdUI(WPARAM wParam, LPARAM)
{
	
	return 0L;
}

BOOL CAmdEdt_FloatPaneBase::PreTranslateMessage(MSG* pMsg)
{
	
	if (pMsg->message == WM_LBUTTONDOWN ||
		pMsg->message == WM_LBUTTONUP ||
		pMsg->message == WM_MOUSEMOVE) {
		
		
		
	}

	return CWnd::PreTranslateMessage(pMsg);
}