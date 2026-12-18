#include "pch.h"
#include "dlg_widgets.h"
#include "titlebar/mainfrm_titlebtns.h"

#include "resource.h"
#include "ui_style.h"
#include "SkinMgr/SkinMgr.h"
#include "widgets/editctrl.h"
#include "widgets/soft_shadow.h"   

#define CLR_SELPAGE_PANE_BACKGROUND	RGB(250, 250, 250)

void g_DrawDlgBorder(CWnd* pWnd, CDC *pDC)
{
	if (pWnd && pWnd->GetSafeHwnd()) {
		
		CBrush Brush(RGB(251, 251, 251));
		CBrush* pOldBrush = pDC->SelectObject(&Brush);

		CRect rtWnd;
		pWnd->GetWindowRect(&rtWnd);

		CPoint point;
		point.x = rtWnd.Width();
		point.y = 0.5;
		point.x = 0.5;
		point.y = rtWnd.Height();
		pDC->PatBlt(0, 0, point.x, point.y, PATCOPY);
		point.x = rtWnd.Width();
		point.y = 0.5;
		pDC->PatBlt(0, rtWnd.Height() - point.y, point.x, point.y, PATCOPY);
		point.x = 0.5;
		point.y = rtWnd.Height();
		pDC->PatBlt(rtWnd.Width() - point.x, 0, point.x, point.y, PATCOPY);
		pDC->SelectObject(pOldBrush);
	}
}


void g_DrawDlgCloseButton(Gdiplus::Graphics& g, const CRect& rc, BOOL bHover)
{
	CSkinMgr* pSkin = CSkinMgr::Get();
	if (NULL == pSkin) return;
	const Gdiplus::Color white(255, 255, 255, 255);
	const Gdiplus::Color c61 = pSkin->m_clrText61;
	auto blend = [](const Gdiplus::Color& a, const Gdiplus::Color& b, float t) {
		return Gdiplus::Color(255,
			(BYTE)(a.GetR() * (1 - t) + b.GetR() * t + 0.5f),
			(BYTE)(a.GetG() * (1 - t) + b.GetG() * t + 0.5f),
			(BYTE)(a.GetB() * (1 - t) + b.GetB() * t + 0.5f));
	};
	if (bHover) {
		Gdiplus::GraphicsPath path;
		const float x = (float)rc.left + 0.5f, y = (float)rc.top + 0.5f;
		const float w = (float)rc.Width() - 1.f, h = (float)rc.Height() - 1.f, d = 12.f;
		path.AddArc(x, y, d, d, 180.f, 90.f);
		path.AddArc(x + w - d, y, d, d, 270.f, 90.f);
		path.AddArc(x + w - d, y + h - d, d, d, 0.f, 90.f);
		path.AddArc(x, y + h - d, d, d, 90.f, 90.f);
		path.CloseFigure();
		Gdiplus::SolidBrush br(blend(pSkin->m_clrDlgBg, white, 0.60f));
		g.FillPath(&br, &path);
	}
	Gdiplus::Color icon = bHover ? c61 : blend(c61, white, 0.45f);
	
	
	const float s = 16.f / 24.f;
	Gdiplus::Pen pen(icon, 1.7f * s);
	const float ix = (float)rc.left + 5.f + 6.f * s;
	const float iy = (float)rc.top + 5.f + 6.f * s;
	const float len = 12.f * s;
	g.DrawLine(&pen, ix, iy, ix + len, iy + len);
	g.DrawLine(&pen, ix, iy + len, ix + len, iy);
}

static void _DrawRoundRectange(Gdiplus::Graphics& g, float x, float y, float Width, float Height, float arcSize, Color lineColor, float lineWidth, BOOL bDash, BOOL fillPath, Color fillColor)
{
	
	float hew = 10;
	float heh = 10;

	
	if (fabs(hew - heh) > 10) {
		hew = heh = hew > heh ? heh : hew;
	}

	
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);


	
	GraphicsPath roundRectPath;

	
	roundRectPath.AddLine(x + hew, y, x + Width - hew, y);  
	roundRectPath.AddArc(x + Width - 2 * hew, y, 2 * hew, 2 * heh, 270, 90); 

	roundRectPath.AddLine(x + Width, y + heh, x + Width, y + Height - heh);  
	roundRectPath.AddArc(x + Width - 2 * hew, y + Height - 2 * heh, 2 * hew, 2 * heh, 0, 90); 

	roundRectPath.AddLine(x + Width - hew, y + Height, x + hew, y + Height);  
	roundRectPath.AddArc(x, y + Height - 2 * heh, 2 * hew, 2 * heh, 90, 90); 

	roundRectPath.AddLine(x, y + Height - heh, x, y + heh);  
	roundRectPath.AddArc(x, y, 2 * hew, 2 * heh, 180, 90); 

	
	Pen pen(lineColor, lineWidth);
	
	if (bDash) {
		pen.SetDashStyle(DashStyleDash);
	}


	
	g.DrawPath(&pen, &roundRectPath);

	
	if (!fillPath) {
		return;
	}
	else if (fillColor.GetAlpha() == 0) {
		fillColor = lineColor; 
	}

	
	SolidBrush brush(fillColor);

	
	g.FillPath(&brush, &roundRectPath);

}
CAmdEdt_AnnotPaneColorButton::CAmdEdt_AnnotPaneColorButton()
{
	m_uStatus = 0;
	m_clr = RGB(255, 255, 255);
	m_bDrawShading = FALSE;
	m_bCheck = FALSE;
	m_bFixedSize = FALSE;
	m_nWidth = 0;
	m_nHeight = 0;

}
CAmdEdt_AnnotPaneColorButton::~CAmdEdt_AnnotPaneColorButton()
{

}
void CAmdEdt_AnnotPaneColorButton::SetCheck(BOOL bCheck)
{
	if (m_bCheck == bCheck) {
		return;
	}
	m_bCheck = bCheck;
	Invalidate();
}
BEGIN_MESSAGE_MAP(CAmdEdt_AnnotPaneColorButton, CButton)
	ON_WM_MOUSEMOVE()
	ON_MESSAGE(WM_MOUSELEAVE, OnMouseLeave)
	ON_MESSAGE(WM_MOUSEHOVER, OnMouseHover)
END_MESSAGE_MAP()
void CAmdEdt_AnnotPaneColorButton::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct)
{
	if (NULL == lpDrawItemStruct->hDC)
		return;
	CDC *pDC = CDC::FromHandle(lpDrawItemStruct->hDC);
	int nSaveDC = pDC->SaveDC();
	UINT state = lpDrawItemStruct->itemState;

	CRect rect = lpDrawItemStruct->rcItem;
	CDC memDC;
	memDC.CreateCompatibleDC(pDC);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(pDC, rect.Width(), rect.Height());
	memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);
	memDC.FillSolidRect(rect.left, rect.top, rect.Width(), rect.Height(), RGB(247, 247, 247));

	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);


	BOOL bEnable = IsWindowEnabled();
	BOOL bOver = FALSE;
	if (bEnable)
	{
		if (m_uStatus & CBS_OVER) {
			bOver = TRUE;
		}
	}
	CRect rcNew = rect;
	
	if (state & ODS_SELECTED) {
	
	}



	if (m_bDrawShading) {
		
		if (m_bFixedSize) {
			int dx = 0, dy = 0;
			if (rect.Width() > m_nWidth) {
				dx = (rect.Width() - m_nWidth) / 2;
				rcNew.left = rect.left + dx;
				rcNew.right = rcNew.left + m_nWidth;
			}
			if (rect.Height() > m_nHeight) {
				dy = (rect.Height() - m_nHeight) / 2;
				rcNew.top = rect.top + dy;
				rcNew.bottom = rcNew.top + m_nHeight;
			}

		}
		

		LinearGradientBrush linGrBrush1(
			Point(rcNew.left, rcNew.top),
			Point(rcNew.right / 2, rcNew.bottom / 2),
			Color(255, 71, 230, 109),
			Color(255, 194, 215, 42));

		
		LinearGradientBrush linGrBrush2(
			Point(rcNew.left, rcNew.bottom / 2 + 1),
			Point(rcNew.right / 2, rcNew.bottom - 1),
			Color(255, 194, 215, 42),
			Color(255, 255, 141, 78));
		LinearGradientBrush linGrBrush3(
			Point(rcNew.right / 2, rcNew.top),
			Point(rcNew.right, rcNew.bottom / 2),
			Color(255, 55, 193, 211),
			Color(255, 181, 124, 228));
		LinearGradientBrush linGrBrush4(
			Point(rcNew.right / 2, rcNew.bottom / 2),
			Point(rcNew.right, rcNew.bottom - 1),
			Color(255, 181, 124, 228),
			Color(255, 254, 113, 178));


		CDC memDC2;
		memDC2.CreateCompatibleDC(&memDC);
		CBitmap memBmp2;
		memBmp2.CreateCompatibleBitmap(&memDC, rect.Width(), rect.Height());
		memDC2.SelectObject(&memBmp2);
		memDC2.SetBkMode(TRANSPARENT);
		memDC2.FillSolidRect(&rect, RGB(247, 247, 247));
		Gdiplus::Graphics g2(memDC2.GetSafeHdc());
		g2.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);

		
		g2.FillRectangle(&linGrBrush1, rcNew.left, rcNew.top, rcNew.right / 2, rcNew.bottom / 2);;
		g2.FillRectangle(&linGrBrush2, rcNew.left, rcNew.bottom / 2, rcNew.right / 2, rcNew.bottom - 1);
		g2.FillRectangle(&linGrBrush3, rcNew.right / 2, rcNew.top, rcNew.right - 1, rcNew.bottom / 2);
		g2.FillRectangle(&linGrBrush4, rcNew.right / 2, rcNew.bottom / 2, rcNew.right - 1, rcNew.bottom - 1);
		
		memDC.BitBlt(0, 0, rect.Width(), rect.Height(), &memDC2, 0, 0, SRCCOPY);
		memBmp2.DeleteObject();
		memDC2.DeleteDC();

		
		{
			CRect rcBounder = rcNew;
			rcBounder.InflateRect(1, 1);
			rcBounder.right -= 1;
			rcBounder.bottom -= 1;
			CBrush* pOldBr = (CBrush*)memDC.SelectStockObject(NULL_BRUSH);
			CPen pen;
			pen.CreatePen(PS_SOLID, 1, RGB(225, 225, 225));
			CPen* pOldPen = memDC.SelectObject(&pen);
			memDC.RoundRect(&rcBounder, CPoint(6, 6));
			memDC.SelectObject(pOldPen);
			memDC.SelectObject(pOldBr);
		}


	}
	else if (m_clr == (DWORD)-1) {
		CBrush* pOldBr = (CBrush*)memDC.SelectStockObject(NULL_BRUSH);
		CPen pen;
		pen.CreatePen(PS_SOLID, 1, RGB(180, 180, 180));
		CPen* pOldPen = memDC.SelectObject(&pen);
		memDC.RoundRect(&rcNew, CPoint(4, 4));
		CRect rcInner = rcNew;
		rcInner.DeflateRect(6, 6);
		GraphicsPath line;
		line.AddLine(rcInner.left, rcInner.bottom, rcInner.right, rcInner.top);
		Pen pen2(Color(255, 205, 0, 0), 2);
		g.DrawPath(&pen2, &line);

		memDC.SelectObject(pOldPen);
		memDC.SelectObject(pOldBr);

	}
	else {

		if (state & ODS_FOCUS) {
			m_uStatus |= (CBS_FOCUS | CBS_SELECTED);
		}
		else
		{
			m_uStatus &= ~(CBS_FOCUS | CBS_SELECTED);
		}
		if (state & ODS_SELECTED || state & ODS_DEFAULT)
		{
			m_uStatus |= CBS_FOCUS;
		}

		


		if (m_clr == (DWORD)-1) {
			
		}

		Color clr;
		clr.SetFromCOLORREF(m_clr);
		




		CSkinMgr::DrawRoundRect(g, rcNew, 6, 1, clr, TRUE, clr);

		CRect rcBounder = rcNew;
		rcBounder.InflateRect(1, 1);
		rcBounder.right -= 1;
		rcBounder.bottom -= 1;
		CBrush* pOldBr = (CBrush*)memDC.SelectStockObject(NULL_BRUSH);
		CPen pen;
		pen.CreatePen(PS_SOLID, 1, RGB(225, 225, 225));
		CPen* pOldPen = memDC.SelectObject(&pen);
		memDC.RoundRect(&rcBounder, CPoint(6, 6));
		memDC.SelectObject(pOldPen);
		memDC.SelectObject(pOldBr);
	}
	
	
	if (bOver || m_bCheck) {
		CPen pen;
		pen.CreatePen(PS_SOLID, 2, RGB(225, 225, 225));
		CPen* pOldPen = memDC.SelectObject(&pen);
		CRect rcInner = rcNew;
		rcInner.DeflateRect(4, 4);
		rcInner.OffsetRect(-1, -1);
		CBrush* pOld = (CBrush*)memDC.SelectStockObject(NULL_BRUSH);
		memDC.RoundRect(&rcInner, CPoint(4, 4));
		






		memDC.SelectObject(pOld);
		memDC.SelectObject(pOldPen);
		pen.DeleteObject();

	}

	pDC->BitBlt(0, 0, rect.Width(), rect.Height(), &memDC, 0, 0, SRCCOPY);
	memBmp.DeleteObject();
	memDC.DeleteDC();
	pDC->RestoreDC(nSaveDC);
}
BOOL CAmdEdt_AnnotPaneColorButton::PreTranslateMessage(MSG* pMsg)
{
	if (WM_KEYDOWN == pMsg->message
		&& this == GetFocus()
		&& pMsg->hwnd == GetSafeHwnd()
		&& VK_RETURN == pMsg->wParam)
	{
		SendMessage(BM_CLICK, 0, 0);

		return TRUE;
	}

	return CButton::PreTranslateMessage(pMsg);
}
void CAmdEdt_AnnotPaneColorButton::PreSubclassWindow()
{

	CButton::PreSubclassWindow();
	ModifyStyle(0, BS_OWNERDRAW);
}
void CAmdEdt_AnnotPaneColorButton::OnMouseMove(UINT nFlags, CPoint point)
{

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

	CButton::OnMouseMove(nFlags, point);
}
LRESULT CAmdEdt_AnnotPaneColorButton::OnMouseLeave(WPARAM wParam, LPARAM lParam)
{
	m_uStatus &= (~CBS_OVER);
	m_uStatus &= (~CBS_TRACKING);
	InvalidateRect(NULL, FALSE);

	return 0;
}
LRESULT CAmdEdt_AnnotPaneColorButton::OnMouseHover(WPARAM wParam, LPARAM lParam)
{
	m_uStatus |= CBS_OVER;
	InvalidateRect(NULL);
	return 0;
}



CAmdEdt_ImgBtn::CAmdEdt_ImgBtn()
{
	m_uStatus = 0;
	m_clrN = RGB(249, 249, 249);
	m_clrBg = RGB(249, 249, 249);
	m_clrHot = RGB(239, 239, 239);
	m_clrSel = RGB(249, 249, 249);
	m_clrCold = m_clrBg;
	m_pBmpN = NULL;
	m_pBmpHot = NULL;
	m_pColdBmp = NULL;
	m_pSelBmp = NULL;
	m_bCheck = FALSE;
	m_nBmpW = m_nBmpH = 16;
	m_bRound = TRUE;
	m_bLBtnDown = FALSE;
	m_bBorder = FALSE;
	m_clrBN = m_clrBHot = m_clrBSel = RGB(255,255,255);
	m_bStatic = FALSE;
	m_bImgAndText = FALSE;

	m_clrTextN = RGB(0, 0, 0);
	m_clrTextHot = RGB(0, 0, 0);
	m_clrTextCold = RGB(152, 152, 152);
	m_nBorder = 1;
	m_nArc = 8;
	m_pTitleFont = NULL;

	m_bFreeIcons = FALSE;
}
CAmdEdt_ImgBtn::~CAmdEdt_ImgBtn()
{
	if (m_bFreeIcons) {
		if (m_pBmpN) {
			m_pBmpN->Release();
		}
		if (m_pBmpHot) {
			m_pBmpHot->Release();
		}
		if (m_pColdBmp) {
			m_pColdBmp->Release();
		}
		if (m_pSelBmp) {
			m_pSelBmp->Release();
		}
	}
	
	
}
BEGIN_MESSAGE_MAP(CAmdEdt_ImgBtn, CButton)
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_MESSAGE(WM_MOUSELEAVE, OnMouseLeave)
	ON_MESSAGE(WM_MOUSEHOVER, OnMouseHover)
END_MESSAGE_MAP()

void CAmdEdt_ImgBtn::LoadBmps(const CString& csImg, int width, int height)
{
	IPDF_Document* pDoc = PDSDK_NewDocument();
	int n = pDoc->Open(csImg);
	if (n != 0) {
		PDSDK_ReleaseDocument(pDoc);
		return;
	}
	if (m_pBmpN) {
		m_pBmpN->Release();
	}
	if (m_pBmpHot) {
		m_pBmpHot->Release();
	}
	if (m_pSelBmp) {
		m_pSelBmp->Release();
	}
	if (m_pColdBmp) {
		m_pColdBmp->Release();
	}
	int nPages = pDoc->GetPageCount();
	if (nPages > 4) {
		nPages = 4;
	}
	for (int i = 0; i < nPages; i++) {
		IPDF_Page* pPage = pDoc->GetPage(i);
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
		if (0 == i) {
			m_pBmpN = pBmp;
		}
		else if (1 == i) {
			m_pBmpHot = pBmp;
			if (nPages == 2) {
				m_pColdBmp = pBmp;
				m_pBmpHot = NULL;
			}
		}
		else if (2 == i) {
			m_pSelBmp = pBmp;
		}
		else if (3 == i) {
			m_pColdBmp = pBmp;
		}

		pCTM->Release();
		pRender->Release();
		pPage->Release();
	}
	
	pDoc->Close();
	PDSDK_ReleaseDocument(pDoc);
}
void CAmdEdt_ImgBtn::SetImgs(IPDF_DIBitmap* pN, IPDF_DIBitmap* pHot, IPDF_DIBitmap* pSel, IPDF_DIBitmap* pCold)
{
	m_bFreeIcons = FALSE;
	m_pBmpN = pN;
	m_pBmpHot = pHot;
	m_pSelBmp = pSel;
	m_pColdBmp = pCold;
}
void CAmdEdt_ImgBtn::SetImage(const CString& csIconFile)
{
	m_bFreeIcons = TRUE;
	this->LoadBmps(csIconFile, m_nBmpW, m_nBmpH);
}
void CAmdEdt_ImgBtn::SetBtnCheck(BOOL bCheck)
{
	if (m_bCheck == bCheck) {
		return;
	}
	m_bCheck = bCheck;
	Invalidate();
}
void CAmdEdt_ImgBtn::AddSibling(CAmdEdt_ImgBtn* pBtn)
{
	if (NULL == pBtn || this == pBtn) {
		return;
	}
	int n = m_arrSbling.GetSize();
	for (int i = 0; i < n; i++) {
		if (m_arrSbling[i] == pBtn) {
			return;
		}
	}
	m_arrSbling.Add(pBtn);
}
static void _DrawRoundRectange(Gdiplus::Graphics& g, float x, float y, float Width, float Height, float arcSize, Color lineColor, float lineWidth, BOOL bBord, BOOL bDash, BOOL fillPath, Color fillColor)
{
	
	float hew = Width / arcSize / 2;
	float heh = Height / arcSize / 2;

	
	if (fabs(hew - heh) > 10) {
		hew = heh = hew > heh ? heh : hew;
	}

	
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);


	
	GraphicsPath roundRectPath;

	
	roundRectPath.AddLine(x + hew, y, x + Width - hew, y);  
	roundRectPath.AddArc(x + Width - 2 * hew, y, 2 * hew, 2 * heh, 270, 90); 

	roundRectPath.AddLine(x + Width, y + heh, x + Width, y + Height - heh);  
	roundRectPath.AddArc(x + Width - 2 * hew, y + Height - 2 * heh, 2 * hew, 2 * heh, 0, 90); 

	roundRectPath.AddLine(x + Width - hew, y + Height, x + hew, y + Height);  
	roundRectPath.AddArc(x, y + Height - 2 * heh, 2 * hew, 2 * heh, 90, 90); 

	roundRectPath.AddLine(x, y + Height - heh, x, y + heh);  
	roundRectPath.AddArc(x, y, 2 * hew, 2 * heh, 180, 90); 


	
	if (fillPath) {
		
		SolidBrush brush(fillColor);

		
		g.FillPath(&brush, &roundRectPath);

	}

	if (bBord) {
		
		Pen pen(lineColor, lineWidth);
		
		if (bDash) {
			pen.SetDashStyle(DashStyleDash);
		}


		
		g.DrawPath(&pen, &roundRectPath);
	}

}
void CAmdEdt_ImgBtn::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct)
{
	if (NULL == lpDrawItemStruct->hDC)
		return;
	CRect rect = lpDrawItemStruct->rcItem;
	CDC *pDC = CDC::FromHandle(lpDrawItemStruct->hDC);
	int nSaveDC = pDC->SaveDC();
	CDC memDC;
	memDC.CreateCompatibleDC(pDC);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(pDC, rect.Width(), rect.Height());
	memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);
	
	memDC.FillSolidRect(&rect, m_clrBg);
	BOOL bEnable = IsWindowEnabled();
	UINT state = lpDrawItemStruct->itemState;
	if (state & ODS_FOCUS) {
		m_uStatus |= (CBS_FOCUS | CBS_SELECTED);
	}
	else
	{
		m_uStatus &= ~(CBS_FOCUS | CBS_SELECTED);
	}
	BOOL bPress = FALSE;
	if (state & ODS_SELECTED || state & ODS_DEFAULT) {
		m_uStatus |= CBS_FOCUS;
		
		bPress = TRUE;
	}

	
	BOOL bOver = FALSE;
	BOOL bDimIcon = FALSE;
	CBrush bkbs;
	COLORREF clrB = m_clrN;
	if (bEnable) {
		if (m_uStatus & CBS_OVER) {
			bOver = TRUE;
			bkbs.CreateSolidBrush(m_clrHot);
			clrB = m_clrHot;
		}
		else if (m_bCheck) {
			bkbs.CreateSolidBrush(m_clrSel);
			clrB = m_clrSel;
		}
		else {
			bkbs.CreateSolidBrush(m_clrN);
		}
	}
	else {
		
		
		bkbs.CreateSolidBrush(m_clrCold);
		clrB = m_clrCold;
	}
	if (state & ODS_SELECTED) {
		if(!m_bStatic)
			rect.OffsetRect(2, 2);
	}
	
	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	memDC.FillSolidRect(rect, m_clrBg);
	CRgn rgn;
	rgn.CreateRoundRectRgn(rect.left, rect.top, rect.right, rect.bottom, 8, 8);
	
	memDC.FillRgn(&rgn, &bkbs);
	rgn.DeleteObject();
	

	COLORREF clrText = m_clrTextN;
	
	IPDF_DIBitmap* pBmp = m_pBmpN;
	if (bOver) {
		if (m_pBmpHot) {
			pBmp = m_pBmpHot;
		}
		clrText = m_clrTextHot;
	}
	else if (m_bCheck) {
		if (m_pSelBmp) {
			pBmp = m_pSelBmp;
		}
	}
	else if (!bEnable) {
		clrText = m_clrTextCold;
		
		
		
		if (m_pColdBmp && !CSkinMgr::Get()->IsDarkMode()) {
			pBmp = m_pColdBmp;
		}
		else {
			bDimIcon = TRUE;
		}
	}



	CString csTitle;
	GetWindowText(csTitle);
	int left = rect.left;
	if (pBmp) {
		IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
		pWinDC->Attach(memDC.GetSafeHdc());
		if (m_bImgAndText && !csTitle.IsEmpty()) {
			left += 4;
		}
		else {
			left = rect.left + (rect.Width() - pBmp->GetWidth()) / 2;
		}

		int top = rect.top + (rect.Height() - pBmp->GetHeight()) / 2;
		pWinDC->SetDIBits(pBmp, left, top);
		pWinDC->Release();
		if (bDimIcon) {
			
			Gdiplus::SolidBrush ov(Gdiplus::Color(150,
				GetRValue(m_clrBg), GetGValue(m_clrBg), GetBValue(m_clrBg)));
			g.FillRectangle(&ov, (Gdiplus::REAL)left, (Gdiplus::REAL)top,
				(Gdiplus::REAL)pBmp->GetWidth(), (Gdiplus::REAL)pBmp->GetHeight());
		}
		left += pBmp->GetWidth();
		left += 4;
	}
	
	if (!csTitle.IsEmpty() && m_pTitleFont) {
		COLORREF clr = memDC.SetTextColor(clrText);
		CRect rcText = rect;
		rcText.left = left;
		int nFlag = DT_VCENTER | DT_SINGLELINE;
		if (NULL == pBmp) {
			nFlag |= DT_CENTER;
		}
		else {
			nFlag |= DT_LEFT;
		}
		CFont* pOldFont = memDC.SelectObject(m_pTitleFont);
		memDC.DrawText(csTitle, rcText, nFlag);
		memDC.SetTextColor(clr);

		memDC.SelectObject(pOldFont);
	}
	if (m_bBorder) {
		COLORREF clrBorder = m_clrBN;
		if (bOver) {
			clrBorder = m_clrBHot;
		}
		else if (m_bCheck) {
			clrBorder = m_clrBSel;
		}
		else if (!bEnable) {
			clrBorder = m_clrBN;
		}

		CRect rcBorder = rect;
		Color cB;
		cB.SetFromCOLORREF(clrBorder);
		Color cF;
		cF.SetFromCOLORREF(clrB);
		
		rcBorder.bottom -= m_nBorder;
		rcBorder.right -= m_nBorder;
		if (bPress) {
			rcBorder.bottom -= 2;
			rcBorder.right -= 2;
		}
		_DrawRoundRectange(g, rcBorder.left, rcBorder.top, rcBorder.Width(), rcBorder.Height(),
			10, cB, m_nBorder, TRUE, FALSE, FALSE, cF);

	}
	bkbs.DeleteObject();
	pDC->BitBlt(0, 0, rect.Width(), rect.Height(), &memDC, 0, 0, SRCCOPY);
	memBmp.DeleteObject();
	memDC.DeleteDC();

	pDC->RestoreDC(nSaveDC);
}
void CAmdEdt_ImgBtn::PreSubclassWindow()
{
	CButton::PreSubclassWindow();
	ModifyStyle(0, BS_OWNERDRAW);
}
void CAmdEdt_ImgBtn::OnLButtonDown(UINT nFlags, CPoint point)
{
	m_bLBtnDown = TRUE;
	CButton::OnLButtonDown(nFlags, point);
}
void CAmdEdt_ImgBtn::OnLButtonUp(UINT nFlags, CPoint point) {
	if (m_bLBtnDown) {
		if (m_bStatic) {
			SetBtnCheck(TRUE);
			int n = m_arrSbling.GetSize();
			for (int i = 0; i < n; i++) {
				m_arrSbling[i]->SetBtnCheck(FALSE);
			}
		}
		
	}
	CButton::OnLButtonUp(nFlags, point);
}
void CAmdEdt_ImgBtn::OnMouseMove(UINT nFlags, CPoint point)
{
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

	CButton::OnMouseMove(nFlags, point);
}
LRESULT CAmdEdt_ImgBtn::OnMouseLeave(WPARAM wParam, LPARAM lParam)
{
	m_uStatus &= (~CBS_OVER);
	m_uStatus &= (~CBS_TRACKING);
	InvalidateRect(NULL, FALSE);
	return 0;
}
LRESULT CAmdEdt_ImgBtn::OnMouseHover(WPARAM wParam, LPARAM lParam)
{
	m_uStatus |= CBS_OVER;
	InvalidateRect(NULL);
	return 0;
}

CAmdEdt_RadioBtn::CAmdEdt_RadioBtn()
{
	m_uStatus = 0;
	m_nCheck = BST_UNCHECKED;
	m_bLBtnDown = FALSE;

	m_clrNormal = Color(255, 0, 0, 0);
	m_clrHovering = Color(255, 0, 0, 0);
	m_clrSelected = Color(255, 0, 0, 0);
	m_clrBg = Color(255, 0, 0, 0);
	m_clrBorderNormal = Color(255, 0, 0, 0);
	m_clrBorderHovering = Color(255, 0, 0, 0);
	m_clrBorderSelected = Color(255, 0, 0, 0);
	m_clrTextNormal = Color(255, 0, 0, 0);
	m_clrTextHovering = Color(255, 0, 0, 0);
	m_clrTextSelected = Color(255, 0, 0, 0);
	m_clrInnerBg = Color(255, 255, 255, 255);
	m_clrBoxBgCold = Color(255, 241, 241, 241);
	m_clrBorderCold = Color(255, 212, 212, 212);
	m_clrFillCold = Color(255, 169, 172, 179);
	m_fFontSize = 0;
}
CAmdEdt_RadioBtn::~CAmdEdt_RadioBtn()
{

}

BEGIN_MESSAGE_MAP(CAmdEdt_RadioBtn, CButton)
	ON_WM_MOUSEMOVE()
	ON_MESSAGE(WM_MOUSELEAVE, OnMouseLeave)
	ON_MESSAGE(WM_MOUSEHOVER, OnMouseHover)
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_ERASEBKGND()
END_MESSAGE_MAP()

void CAmdEdt_RadioBtn::SetCheck(int nCheck)
{
	if (nCheck == m_nCheck) {
		return;
	}
	m_nCheck = nCheck;

	if (m_nCheck == BST_CHECKED) {
		int n = m_arrSbling.GetSize();
		for (int i = 0; i < n; i++) {
			m_arrSbling[i]->SetCheck(BST_UNCHECKED);
		}
	}
	
	Invalidate();
}
void CAmdEdt_RadioBtn::AddSibling(CAmdEdt_RadioBtn* pBtn)
{
	if (NULL == pBtn || this == pBtn) {
		return;
	}
	int n = m_arrSbling.GetSize();
	for (int i = 0; i < n; i++) {
		if (m_arrSbling[i] == pBtn) {
			return;
		}
	}
	m_arrSbling.Add(pBtn);
}
int CAmdEdt_RadioBtn::GetCheck() const{
	return m_nCheck;
}
void CAmdEdt_RadioBtn::LoadColorsFromSkinMgr()
{
	CSkinMgr* p = CSkinMgr::Get();
	SetWidgetColors(p->m_clrRadioNormal, p->m_clrRadioBtnHovering, p->m_clrRadioBtnSelected);
	SetWidgetBorderColors(p->m_clrRadioNormal, p->m_clrRadioBtnHovering, p->m_clrRadioBtnSelected);
	SetWidgetTextColors(p->m_clrDlgEditText, p->m_clrDlgEditText, p->m_clrDlgEditText);
	m_clrInnerBg = p->m_clrRadioBtnBg;
	m_clrBoxBgCold = p->m_clrDlgCheckBgCold;
	m_clrBorderCold = p->m_clrDlgCheckBorderCold;
	m_clrFillCold = p->m_clrDlgCheckFillCold;
	SetFontSize(p->m_fDlgTabBtnFontSize);
}
void CAmdEdt_RadioBtn::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct)
{
	

	
	if (NULL == lpDrawItemStruct->hDC)
		return;
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CRect rect = lpDrawItemStruct->rcItem;
	CDC *pDC = CDC::FromHandle(lpDrawItemStruct->hDC);
	int nSaveDC = pDC->SaveDC();

	CDC memDC;
	memDC.CreateCompatibleDC(pDC);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(pDC, rect.Width(), rect.Height());
	memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);
	memDC.FillSolidRect(rect, m_clrBg.ToCOLORREF());
	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);

	

	BOOL bEnable = IsWindowEnabled();
	UINT state = lpDrawItemStruct->itemState;
	if (state & ODS_FOCUS) {
		m_uStatus |= (CBS_FOCUS | CBS_SELECTED);
	}
	else
	{
		m_uStatus &= ~(CBS_FOCUS | CBS_SELECTED);
	}
	if (state & ODS_SELECTED || state & ODS_DEFAULT) {
		m_uStatus |= CBS_FOCUS;
	}
	BOOL bOver = FALSE;
	if (bEnable) {
		if (m_uStatus & CBS_OVER) {
			bOver = TRUE;
		}
		else {
			
		}
	}
	CRect rcCircle = rect;
	int edgW = min(rcCircle.Height(), rcCircle.Width());
	if (edgW > 16) {
		edgW = 16;
	}
	rcCircle.right = rcCircle.left + edgW;
	rcCircle.top = rect.top + (rect.Height() - edgW) / 2;
	rcCircle.bottom = rcCircle.top + edgW;

	BOOL bChecked = FALSE;
	int sta = GetCheck();
	bChecked = sta == BST_CHECKED;

	
	
	CRect rcInner = rcCircle;
	rcInner.DeflateRect(1, 1);
	Color clrBorder = !bEnable ? m_clrBorderCold
		: (bChecked ? m_clrBorderSelected : (bOver ? m_clrBorderHovering : m_clrBorderNormal));
	
	Color clrInner = !bEnable ? (bChecked ? m_clrFillCold : m_clrBoxBgCold)
		: (bChecked ? m_clrBorderSelected : m_clrInnerBg);
	Gdiplus::SolidBrush br(clrBorder);
	g.FillEllipse(&br, rcCircle.left, rcCircle.top, rcCircle.Width(), rcCircle.Height());

	Gdiplus::SolidBrush br2(clrInner);
	g.FillEllipse(&br2, rcInner.left, rcInner.top, rcInner.Width(), rcInner.Height());

	if (bChecked) {
		CRect rcInner2 = rcInner;
		rcInner2.DeflateRect(3, 3);
		Gdiplus::SolidBrush brDot(Gdiplus::Color(255, 255, 255, 255));
		g.FillEllipse(&brDot, rcInner2.left, rcInner2.top, rcInner2.Width(), rcInner2.Height());
	}
	
	CRect rcTitle = rect;
	rcTitle.left = rcCircle.right + 8;
	CString csTitle;
	GetWindowText(csTitle);

	RectF rcT;
	rcT.X = rcTitle.left;
	rcT.Y = rcTitle.top;
	rcT.Width = rcTitle.Width();
	rcT.Height = rcTitle.Height();
	CSkinMgr::DrawTextW(g, csTitle, rcT, FALSE, FALSE, TRUE,
		(bEnable ? m_clrTextNormal : pSkinMgr->m_clrDlgEditTextCold), pSkinMgr->m_csFontMain, 12 * 0.75f, FontStyleRegular);
	pDC->BitBlt(0, 0, rect.Width(), rect.Height(), &memDC, 0, 0, SRCCOPY);
	
	memBmp.DeleteObject();
	memDC.DeleteDC();
	pDC->RestoreDC(nSaveDC);
}
void CAmdEdt_RadioBtn::PreSubclassWindow()
{
	CButton::PreSubclassWindow();
	ModifyStyle(0, BS_OWNERDRAW);
}

void CAmdEdt_RadioBtn::OnLButtonDown(UINT nFlags, CPoint point)
{
	m_bLBtnDown = TRUE;
	CButton::OnLButtonDown(nFlags, point);
}
void CAmdEdt_RadioBtn::OnLButtonUp(UINT nFlags, CPoint point)
{
	if (m_bLBtnDown) {
		m_bLBtnDown = FALSE;
		SetCheck(BST_CHECKED);
	}
	CButton::OnLButtonUp(nFlags, point);
}

void CAmdEdt_RadioBtn::OnMouseMove(UINT nFlags, CPoint point)
{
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

	CButton::OnMouseMove(nFlags, point);
}
LRESULT CAmdEdt_RadioBtn::OnMouseLeave(WPARAM wParam, LPARAM lParam)
{
	m_uStatus &= (~CBS_OVER);
	m_uStatus &= (~CBS_TRACKING);
	InvalidateRect(NULL, FALSE);
	m_bLBtnDown = FALSE;
	return 0;
}
LRESULT CAmdEdt_RadioBtn::OnMouseHover(WPARAM wParam, LPARAM lParam)
{
	m_uStatus |= CBS_OVER;

	return 0;
}
BOOL CAmdEdt_RadioBtn::OnEraseBkgnd(CDC* pDC) {
	return TRUE;
}

CAmdEdt_CheckBtn::CAmdEdt_CheckBtn()
{
	m_nCheck = BST_UNCHECKED;
	m_bLBtnDown = FALSE;
	m_clrBoxBg = Color(255, 255, 255, 255);
	m_bBoxBgSet = FALSE;
}
CAmdEdt_CheckBtn::~CAmdEdt_CheckBtn()
{

}

BEGIN_MESSAGE_MAP(CAmdEdt_CheckBtn, CButton)
	ON_WM_MOUSEMOVE()
	ON_MESSAGE(WM_MOUSELEAVE, OnMouseLeave)
	ON_MESSAGE(WM_MOUSEHOVER, OnMouseHover)
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
END_MESSAGE_MAP()

void CAmdEdt_CheckBtn::LoadColorsFromSkinMgr()
{
	CSkinMgr* p = CSkinMgr::Get();
	SetWidgetColors(p->m_clrCheckBtnNormal, p->m_clrCheckBtnHovering, p->m_clrCheckBtnSelected);
	SetWidgetBorderColors(p->m_clrCheckBtnBorderNormal, p->m_clrCheckBtnBorderHovering, p->m_clrCheckBtnBorderSelected);
	SetWidgetTextColors(p->m_clrDlgEditText, p->m_clrDlgEditText, p->m_clrDlgEditText);
	m_clrBoxBg = p->m_clrCheckBtnNormal;
	m_bBoxBgSet = TRUE;
	m_clrBoxBgCold = p->m_clrDlgCheckBgCold;
	m_clrBorderCold = p->m_clrDlgCheckBorderCold;
	m_clrFillCold = p->m_clrDlgCheckFillCold;
	SetFontSize(p->m_fDlgTabBtnFontSize);
}
void CAmdEdt_CheckBtn::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct)
{
	CRect rect = lpDrawItemStruct->rcItem;
	if (NULL == lpDrawItemStruct->hDC) {
		return;
	}
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CDC *pDC = CDC::FromHandle(lpDrawItemStruct->hDC);
	int nSaveDC = pDC->SaveDC();

	CDC memDC;
	memDC.CreateCompatibleDC(pDC);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(pDC, rect.Width(), rect.Height());
	memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);
	memDC.FillSolidRect(rect, m_clrBg.ToCOLORREF());
	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);

	BOOL bEnable = IsWindowEnabled();
	UINT state = lpDrawItemStruct->itemState;
	if (state & ODS_FOCUS) {
		m_uStatus |= (CBS_FOCUS | CBS_SELECTED);
	}
	else{
		m_uStatus &= ~(CBS_FOCUS | CBS_SELECTED);
	}
	if (state & ODS_SELECTED || state & ODS_DEFAULT) {
		m_uStatus |= CBS_FOCUS;
	}
	BOOL bOver = FALSE;
	if (bEnable) {
		if (m_uStatus & CBS_OVER) {
			bOver = TRUE;
		}
		else {

		}
	}
	CRect rcBox = rect;
	int edgW = min(rcBox.Height(), rcBox.Width());
	if (edgW > 16) {
		edgW = 16;
	}
	rcBox.right = rcBox.left + edgW;
	rcBox.top = rect.top + (rect.Height() - edgW) / 2;
	rcBox.bottom = rcBox.top + edgW;

	
	BOOL bChecked = FALSE;
	int sta = GetCheck();
	bChecked = sta == BST_CHECKED;
	Color clrBorder = !bEnable ? m_clrBorderCold
		: (bChecked ? m_clrBorderSelected : (bOver ? m_clrBorderHovering : m_clrBorderNormal));
	Color clrBox = m_bBoxBgSet ? m_clrBoxBg : m_clrBg;
	Color clrFill = !bEnable ? (bChecked ? m_clrFillCold : m_clrBoxBgCold)
		: (bChecked ? m_clrSelected : clrBox);
	CRect rcInner = rcBox;
	
	
	
	CSkinMgr::DrawRoundRect(g, rcBox, 4, 2, clrBorder, TRUE, clrFill);
	
	
	
	
	if (bChecked) {
		







		
		
		RectF rectBox(REAL(rcBox.left), REAL(rcBox.top),
			REAL(rcBox.Width()), REAL(rcBox.Height()));
		REAL x1 = rectBox.X + rectBox.Width  * 0.15f;
		REAL y1 = rectBox.Y + rectBox.Height * 0.45f;
		REAL x2 = rectBox.X + rectBox.Width  * 0.40f;
		REAL y2 = rectBox.Y + rectBox.Height * 0.70f;
		REAL x3 = rectBox.X + rectBox.Width  * 0.80f;
		REAL y3 = rectBox.Y + rectBox.Height * 0.20f;

		
		Gdiplus::Pen pen(Gdiplus::Color(255, 255, 255, 255), 2.f);
		g.DrawLine(&pen, x1, y1, x2, y2);
		g.DrawLine(&pen, x2, y2, x3, y3);
	}

	CRect rcTitle = rect;
	rcTitle.left = rcBox.right + 8;
	CString csTitle;
	GetWindowText(csTitle);




	RectF rcT;
	rcT.X = rcTitle.left;
	rcT.Y = rcTitle.top;
	rcT.Width = rcTitle.Width();
	rcT.Height = rcTitle.Height();
	CSkinMgr::DrawText(g, csTitle, rcT, FALSE, FALSE, TRUE,
		(bEnable ? m_clrTextNormal : pSkinMgr->m_clrDlgEditTextCold), pSkinMgr->m_csFontMain, 12 * 0.75f, FontStyleRegular);
	
	pDC->BitBlt(0, 0, rect.Width(), rect.Height(), &memDC, 0, 0, SRCCOPY);


	memBmp.DeleteObject();
	memDC.DeleteDC();
	pDC->RestoreDC(nSaveDC);
}
void CAmdEdt_CheckBtn::PreSubclassWindow()
{
	CButton::PreSubclassWindow();
	ModifyStyle(0, BS_OWNERDRAW);
}
void CAmdEdt_CheckBtn::OnLButtonDown(UINT nFlags, CPoint point)
{
	m_bLBtnDown = TRUE;
	CButton::OnLButtonDown(nFlags, point);
}
void CAmdEdt_CheckBtn::OnLButtonUp(UINT nFlags, CPoint point)
{
	if (m_bLBtnDown) {
		m_bLBtnDown = FALSE;
		int nCheck = GetCheck();
		SetCheck(nCheck == BST_CHECKED ? BST_UNCHECKED : BST_CHECKED);
	}
	CButton::OnLButtonUp(nFlags, point);
}
void CAmdEdt_CheckBtn::OnMouseMove(UINT nFlags, CPoint point)
{
	if (0 == (CBS_TRACKING & m_uStatus))
	{
		TRACKMOUSEEVENT tme;
		tme.cbSize = sizeof(tme);
		tme.hwndTrack = m_hWnd;
		tme.dwFlags = TME_LEAVE | TME_HOVER;
		tme.dwHoverTime = 1;
		if (_TrackMouseEvent(&tme)){
			m_uStatus |= CBS_TRACKING;
		}
		else{
			m_uStatus &= (~CBS_TRACKING);
		}
	}

	CButton::OnMouseMove(nFlags, point);
}
LRESULT CAmdEdt_CheckBtn::OnMouseLeave(WPARAM wParam, LPARAM lParam)
{
	m_uStatus &= (~CBS_OVER);
	m_uStatus &= (~CBS_TRACKING);
	InvalidateRect(NULL, FALSE);
	return 0;
}
LRESULT CAmdEdt_CheckBtn::OnMouseHover(WPARAM wParam, LPARAM lParam)
{
	m_uStatus |= CBS_OVER;
	InvalidateRect(NULL);
	return 0;
}


CAmdEdt_MulTabBtn::CAmdEdt_MulTabBtn()
{
	m_pBmpN = NULL;
	m_pBmpHot = NULL;
	m_pColdBmp = NULL;
	m_pSelBmp = NULL;
	m_bTabMode = TRUE;
	m_bReleaseIcons = FALSE;
}
CAmdEdt_MulTabBtn::~CAmdEdt_MulTabBtn()
{
	if (m_bReleaseIcons) {
		if (m_pBmpN) {
			m_pBmpN->Release();
		}
		if (m_pBmpHot) {
			m_pBmpHot->Release();
		}
		if (m_pColdBmp) {
			m_pColdBmp->Release();
		}
		if (m_pSelBmp) {
			m_pSelBmp->Release();
		}
	}
	
}















BEGIN_MESSAGE_MAP(CAmdEdt_MulTabBtn, CAmdEdt_CheckBtn)
	ON_WM_MOUSEMOVE()
	ON_MESSAGE(WM_MOUSELEAVE, OnMouseLeave)
	ON_MESSAGE(WM_MOUSEHOVER, OnMouseHover)
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
END_MESSAGE_MAP()
void CAmdEdt_MulTabBtn::LoadBmps(const CString& csImg, int width, int height)
{
	IPDF_Document* pDoc = PDSDK_NewDocument();
	int n = pDoc->Open(csImg);
	if (n != 0) {
		PDSDK_ReleaseDocument(pDoc);
		return;
	}
	if (m_pBmpN) {
		m_pBmpN->Release();
	}
	if (m_pBmpHot) {
		m_pBmpHot->Release();
	}
	if (m_pSelBmp) {
		m_pSelBmp->Release();
	}
	if (m_pColdBmp) {
		m_pColdBmp->Release();
	}
	int nPages = pDoc->GetPageCount();
	if (nPages > 4) {
		nPages = 4;
	}
	for (int i = 0; i < nPages; i++) {
		IPDF_Page* pPage = pDoc->GetPage(i);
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
		if (0 == i) {
			m_pBmpN = pBmp;
		}
		else if (1 == i) {
			m_pBmpHot = pBmp;
			if (nPages == 2) {
				m_pColdBmp = pBmp;
				m_pBmpHot = NULL;
			}
		}
		else if (2 == i) {
			m_pSelBmp = pBmp;
		}
		else if (3 == i) {
			m_pColdBmp = pBmp;
		}

		pCTM->Release();
		pRender->Release();
		pPage->Release();
	}
	
	pDoc->Close();
	PDSDK_ReleaseDocument(pDoc);
}
void CAmdEdt_MulTabBtn::SetImage(const CString& csIconFile, int width, int height)
{
	m_bReleaseIcons = TRUE;
	LoadBmps(csIconFile, width, height);
}
void CAmdEdt_MulTabBtn::SetImgs(IPDF_DIBitmap* pN, IPDF_DIBitmap* pHot, IPDF_DIBitmap* pSel, IPDF_DIBitmap* pCold)
{
	m_bReleaseIcons = FALSE;
	m_pBmpN = pN; m_pBmpHot = pHot; m_pSelBmp = pSel; m_pColdBmp = pCold;
}
void CAmdEdt_MulTabBtn::LoadColorsFromSkinMgr()
{
	CSkinMgr* p = CSkinMgr::Get();
	SetWidgetColors(p->m_clrDlgTabBtnBgN, p->m_clrDlgTabBtnBgHov, p->m_clrDlgTabBtnBgSel);
	SetWidgetBorderColors(p->m_clrDlgTabBtnBorderN, p->m_clrDlgTabBtnBorderHov, p->m_clrDlgTabBtnBorderSel);
	SetWidgetTextColors(p->m_clrDlgTabBtnTextN, p->m_clrDlgTabBtnTextHov, p->m_clrDlgTabBtnTextSel);
	SetFontSize(p->m_fDlgTabBtnFontSize);
}
void CAmdEdt_MulTabBtn::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct)
{
	CRect rect = lpDrawItemStruct->rcItem;
	if (NULL == lpDrawItemStruct->hDC)
		return;
	CDC *pDC = CDC::FromHandle(lpDrawItemStruct->hDC);
	int nSaveDC = pDC->SaveDC();

	CDC memDC;
	memDC.CreateCompatibleDC(pDC);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(pDC, rect.Width(), rect.Height());
	memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);
	
	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	CSkinMgr::FilleRect(g, rect, m_clrBg);
	CSkinMgr* pSkinMgr = CSkinMgr::Get();

	IPDF_DIBitmap* pBmp = m_pBmpN;
	BOOL bEnable = IsWindowEnabled();
	UINT state = lpDrawItemStruct->itemState;
	if (state & ODS_FOCUS) {
		m_uStatus |= (CBS_FOCUS | CBS_SELECTED);
	}
	else
	{
		m_uStatus &= ~(CBS_FOCUS | CBS_SELECTED);
	}
	if (state & ODS_SELECTED || state & ODS_DEFAULT) {
		m_uStatus |= CBS_FOCUS;
		pBmp = m_pSelBmp;
	}
	BOOL bOver = FALSE;
	if (bEnable) {
		if (m_uStatus & CBS_OVER) {
			bOver = TRUE;
			pBmp = m_pBmpHot;
		}
		else {
			pBmp = m_pBmpN;
		}
	}
	else {
		pBmp = m_pColdBmp;
	}
	CRect rcBox = rect;
	
	
	BOOL bChecked = BST_CHECKED == GetCheck();
	Color clrText = !bEnable ? pSkinMgr->m_clrDlgEditTextCold
		: (bChecked ? m_clrTextSelected : (bOver ? m_clrTextHovering : m_clrTextNormal));
	Color clrBorder = !bEnable ? m_clrBorderNormal
		: (bChecked ? m_clrBorderSelected : (bOver ? m_clrBorderHovering : m_clrBorderNormal));
	Color clrFill = !bEnable ? m_clrNormal
		: (bChecked ? m_clrSelected : (bOver ? m_clrHovering : m_clrNormal));
	CSkinMgr::DrawRoundRect(g, rcBox, 6, 1, clrBorder, TRUE, clrFill);
	
	if (bChecked && m_bTabMode) {
		CSkinMgr::DrawLine(g, pSkinMgr->m_clrDlgTabIndicator, 2,
			rcBox.left + 4, rcBox.top + 1, rcBox.right - 4, rcBox.top + 1);
	}
	
	int n = 8;
	CRect rcB = rect;
	rcB.top = rcB.bottom - n;
	CSkinMgr::FilleRect(g, rcB, clrFill);
	CSkinMgr::DrawLine(g, clrBorder, 1, rcB.left, rcB.top, rcB.left, rcB.bottom);
	CSkinMgr::DrawLine(g, clrBorder, 1, rcB.right-1, rcB.top, rcB.right-1, rcB.bottom);
	if (m_bTabMode) {
		if (!bChecked) {
			CSkinMgr::DrawLine(g, clrBorder, 1, rcB.left, rcB.bottom-1, rcB.right-1, rcB.bottom-1);
		}
	}
	else {
		CSkinMgr::DrawLine(g, clrBorder, 1, rcB.left, rcB.bottom-1, rcB.right-1, rcB.bottom-1);
	}
	
	
	CString csTitle;
	GetWindowText(csTitle);
	CRect rcTitle = rect;
	if (bChecked) {
		pBmp = m_pSelBmp ? m_pSelBmp : m_pBmpN;
	}
	
	if (!pBmp) {
		RectF rf; rf.X = rcTitle.left; rf.Width = rcTitle.Width(); rf.Y = rcTitle.top; rf.Height = rcTitle.Height();
		CSkinMgr::DrawText(g, csTitle, rf, TRUE, TRUE, TRUE,
			clrText, CSkinMgr::Get()->m_csFontMain,
			m_fFontSize, FontStyleRegular);

	}
	else {
		int w, h = 0;
		CSkinMgr::MeasureText(g, csTitle, pSkinMgr->m_csFontMain, 
			m_fFontSize, FontStyleRegular, w, h);
		int nSpace = 4;
		int total_width = pBmp->GetWidth() + nSpace + w;
		int left = rcTitle.left + (rcTitle.Width() - total_width) / 2;
		int top_bmp = rcTitle.top + (rcTitle.Height() - pBmp->GetHeight())/2;
		IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
		pWinDC->Attach(memDC.GetSafeHdc());
		pWinDC->SetDIBits(pBmp, left, top_bmp);
		pWinDC->Release();
		left += (pBmp->GetWidth() + nSpace);
		int top_text = rcTitle.top + (rcTitle.Height() - h);
		RectF rf; rf.X = left; rf.Width = rcTitle.Width()-left; rf.Y = rcTitle.top; rf.Height = rcTitle.Height();
		CSkinMgr::DrawText(g, csTitle, rf, FALSE, TRUE, TRUE,
			clrText, CSkinMgr::Get()->m_csFontMain,
			m_fFontSize, FontStyleRegular);
	}
	
	pDC->BitBlt(0, 0, rect.Width(), rect.Height(), &memDC, 0, 0, SRCCOPY);
	memBmp.DeleteObject();
	memDC.DeleteDC();
	pDC->RestoreDC(nSaveDC);
}
void CAmdEdt_MulTabBtn::OnLButtonDown(UINT nFlags, CPoint point)
{
	m_bLBtnDown = TRUE;
	CButton::OnLButtonDown(nFlags, point);
}
void CAmdEdt_MulTabBtn::OnLButtonUp(UINT nFlags, CPoint point) {
	if (m_bLBtnDown) {
		SetCheck(BST_CHECKED);
		int n = m_arrSbling.GetSize();
		for (int i = 0; i < n; i++) {
			m_arrSbling[i]->SetCheck(BST_UNCHECKED);
		}
	}
	CButton::OnLButtonUp(nFlags, point);
}
void CAmdEdt_MulTabBtn::OnMouseMove(UINT nFlags, CPoint point)
{
	if (0 == (CBS_TRACKING & m_uStatus))
	{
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

	CButton::OnMouseMove(nFlags, point);
}
LRESULT CAmdEdt_MulTabBtn::OnMouseLeave(WPARAM wParam, LPARAM lParam)
{
	m_uStatus &= (~CBS_OVER);
	m_uStatus &= (~CBS_TRACKING);
	InvalidateRect(NULL, FALSE);
	return 0;
}
LRESULT CAmdEdt_MulTabBtn::OnMouseHover(WPARAM wParam, LPARAM lParam)
{
	m_uStatus |= CBS_OVER;
	InvalidateRect(NULL);
	return 0;
}


BEGIN_MESSAGE_MAP(CAmdEdt_Slider, CSliderCtrl)
	ON_WM_PAINT()
	ON_WM_LBUTTONDOWN()
	ON_WM_ERASEBKGND()
	ON_WM_MOUSEMOVE()
	ON_WM_MOUSELEAVE()
	ON_NOTIFY_REFLECT(NM_CUSTOMDRAW, OnCustomDraw)
END_MESSAGE_MAP()

IMPLEMENT_DYNCREATE(CAmdEdt_Slider, CSliderCtrl);

CAmdEdt_Slider::CAmdEdt_Slider() {
	m_bHoverThumb = FALSE;
	m_bOpacityMode = FALSE;
	m_clrBg = RGB(218, 218, 218);
	m_clrBack = RGB(255, 255, 255);
	m_clrThumbRing = CLR_INVALID;
}

CAmdEdt_Slider::~CAmdEdt_Slider() {}

static Gdiplus::Color _SliderThumbRingColor(COLORREF clr)
{
	if (clr != CLR_INVALID) {
		Gdiplus::Color c;
		c.SetFromCOLORREF(clr);
		return c;
	}
	return CSkinMgr::Get()->m_clrDlgEditBorder;
}


static void _FillBtnBK(Gdiplus::Graphics&  g, const CRect& rc, BOOL bShading, COLORREF clrFill) {
	
	CSkinMgr::FilleRect(g, rc, CSkinMgr::Get()->m_clrDlgBg);

	Rect rect(rc.left, rc.top, rc.Width(), rc.Height());
	int cRadius = 5;  

	
	GraphicsPath myPath;
	CRect rcBound = rc;
	
	
	GraphicsPath path;
	path.AddArc(rcBound.left - rcBound.Height() / 4, rcBound.top, rcBound.Height(), rcBound.Height(), 90, 180);
	path.AddLine(rcBound.left + rcBound.Height() / 4, rcBound.top, rcBound.right, rcBound.top);
	path.AddArc(rcBound.right - rcBound.Height() / 2, rcBound.top, rcBound.Height(), rcBound.Height(), 270, 180);
	path.AddLine(rcBound.right, rcBound.bottom, rcBound.left + rcBound.Height() / 4, rcBound.bottom);
	Color clr;
	clr.SetFromCOLORREF(clrFill);


	if (bShading) {
		LinearGradientBrush linGrBrush(
			Point(rc.left, rc.top + rc.Height() / 2),
			Point(rc.right, rc.top + rc.Height() / 2),
			Color(255, 255, 255, 255),
			clr
		);
		g.FillPath(&linGrBrush, &path);
	}
	else {
		SolidBrush brush(clr);
		g.FillPath(&brush, &path);
	}


}








void CAmdEdt_Slider::OnLButtonDown(UINT nFlags, CPoint point)
{
	CSliderCtrl::OnLButtonDown(nFlags, point);

	CRect rcChannel, rcThumb;
	GetChannelRect(&rcChannel);
	GetThumbRect(&rcThumb);
	if (rcThumb.PtInRect(point)) {
		return;		
	}
	int nMin = 0, nMax = 0;
	GetRange(nMin, nMax);
	int nSpan = rcChannel.Width() - rcThumb.Width();
	if (nSpan <= 0 || nMax <= nMin) {
		return;
	}
	int x = point.x - rcChannel.left - rcThumb.Width() / 2;
	if (x < 0) x = 0;
	if (x > nSpan) x = nSpan;
	int nPos = nMin + (int)((double)x * (nMax - nMin) / nSpan + 0.5);
	SetPos(nPos);

	CWnd* pParent = GetParent();
	if (pParent) {
		pParent->SendMessage(WM_HSCROLL, MAKEWPARAM(SB_THUMBPOSITION, nPos), (LPARAM)GetSafeHwnd());
	}
}

void CAmdEdt_Slider::OnPaint()
{
	CPaintDC dc(this);
	

	CRect rcClient;
	GetClientRect(rcClient);
	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(&dc, rcClient.Width(), rcClient.Height());
	memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);
	memDC.FillSolidRect(rcClient.left, rcClient.top, rcClient.Width(), rcClient.Height(), m_clrBack);
	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);

	CRect rcChanel, rcThumb;
	GetChannelRect(&rcChanel);
	GetThumbRect(&rcThumb);
	if (m_bOpacityMode) {
		_FillBtnBK(g, rcChanel, TRUE, m_clrBg);
	}
	else {
		_FillBtnBK(g, rcChanel, FALSE, m_clrBg);

		CRect rcLeft = rcChanel;
		rcLeft.right = rcThumb.left + rcThumb.Width() / 2;
		_FillBtnBK(g, rcLeft, FALSE, RGB(0, 0, 0));
		CRect rcRight = rcChanel;
		rcRight.left = rcLeft.right + 1;
		_FillBtnBK(g, rcRight, FALSE, m_clrBg);
	}
	
	





















	CRect rc = rcThumb;
	rc.top = (rcThumb.top + rcThumb.Height()/2) - rcThumb.Width()/2;
	rc.bottom = rc.top + rcThumb.Width();
	CRect rcPoint = rc;
	CRect rcBorder = rc;
	rcBorder.InflateRect(4, 4);
	CRect rcInner = rcBorder;
	rcInner.DeflateRect(1, 1);

	Gdiplus::SolidBrush br3(_SliderThumbRingColor(m_clrThumbRing));
	g.FillEllipse(&br3, rcBorder.left, rcBorder.top, rcBorder.Width(), rcBorder.Height());

	Gdiplus::SolidBrush br2(CSkinMgr::Get()->m_clrDlgBg);
	g.FillEllipse(&br2, rcInner.left, rcInner.top, rcInner.Width(), rcInner.Height());


	Gdiplus::SolidBrush br1(CSkinMgr::Get()->m_clrText61);
	g.FillEllipse(&br1, rcPoint.left, rcPoint.top, rcPoint.Width(), rcPoint.Height());

	
	
	
	

	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	memBmp.DeleteObject();
	memDC.DeleteDC();
}



void CAmdEdt_Slider::OnCustomDraw(NMHDR * pNMHDR, LRESULT *pResult)
{
	NMCUSTOMDRAW nmcd = *(LPNMCUSTOMDRAW)pNMHDR;

	if (nmcd.dwDrawStage == CDDS_PREPAINT)
	{
		
	   
		*pResult = CDRF_NOTIFYITEMDRAW;
		return;
	}
	else if (nmcd.dwDrawStage == CDDS_ITEMPREPAINT)
	{
		if (nmcd.dwItemSpec == TBCD_THUMB)
		{
			*pResult = CDRF_DODEFAULT;
			CBrush* pBrush = NULL;
			CPen* pPen = NULL;
			switch (nmcd.uItemState)
			{
			case 0:
				if (m_bHoverThumb && IsWindowEnabled())
				{

				}
				else if (IsWindowEnabled())
				{

				}
				else
				{

				}
				break;
			case CDIS_SELECTED:

				break;
			default:

				break;
			}
			CRect rcClient;
			GetClientRect(rcClient);
			CRect rcChanel, rcThumb;
			GetChannelRect(&rcChanel);
			GetThumbRect(&rcThumb);
			CDC *pDC = CDC::FromHandle(nmcd.hdc);
			CDC memDC;
			memDC.CreateCompatibleDC(pDC);
			CBitmap memBmp;
			memBmp.CreateCompatibleBitmap(pDC, rcClient.Width(), rcClient.Height());
			memDC.SelectObject(&memBmp);
			memDC.SetBkMode(TRANSPARENT);
			memDC.FillSolidRect(rcClient.left, rcClient.top, rcClient.Width(), rcClient.Height(), RGB(255, 255, 255));
			Gdiplus::Graphics g(memDC.GetSafeHdc());
			g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);

			if (m_bOpacityMode) {
				_FillBtnBK(g, rcChanel, TRUE, m_clrBg);
			}
			else {
				_FillBtnBK(g, rcChanel, FALSE, m_clrBg);

				CRect rcLeft = rcChanel;
				rcLeft.right = rcThumb.left + rcThumb.Width() / 2;
				_FillBtnBK(g, rcLeft, FALSE, RGB(0, 0, 0));
				CRect rcRight = rcChanel;
				rcRight.left = rcLeft.right + 1;
				_FillBtnBK(g, rcRight, FALSE, m_clrBg);
			}

			
			





















			CRect rc = rcThumb;
			rc.top = (rcThumb.top + rcThumb.Height() / 2) - rcThumb.Width() / 2;
			rc.bottom = rc.top + rcThumb.Width();
			CRect rcPoint = rc;
			CRect rcBorder = rc;
			rcBorder.InflateRect(4, 4);
			CRect rcInner = rcBorder;
			rcInner.DeflateRect(1, 1);

			Gdiplus::SolidBrush br3(_SliderThumbRingColor(m_clrThumbRing));
			g.FillEllipse(&br3, rcBorder.left, rcBorder.top, rcBorder.Width(), rcBorder.Height());

			Gdiplus::SolidBrush br2(CSkinMgr::Get()->m_clrDlgBg);
			g.FillEllipse(&br2, rcInner.left, rcInner.top, rcInner.Width(), rcInner.Height());


			Gdiplus::SolidBrush br1(CSkinMgr::Get()->m_clrText61);
			g.FillEllipse(&br1, rcPoint.left, rcPoint.top, rcPoint.Width(), rcPoint.Height());

			pDC->BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
			memBmp.DeleteObject();
			memDC.DeleteDC();

			*pResult = CDRF_SKIPDEFAULT;
		}
	}

}


void CAmdEdt_Slider::OnMouseMove(UINT nFlags, CPoint point)
{
	CRect rc;
	GetThumbRect(&rc);

	if (rc.PtInRect(point))
		m_bHoverThumb = TRUE;
	else
		m_bHoverThumb = FALSE;

	
	
	Invalidate();

	CSliderCtrl::OnMouseMove(nFlags, point);
}

void CAmdEdt_Slider::OnMouseLeave()
{
	m_bHoverThumb = FALSE;
	CSliderCtrl::OnMouseLeave();

	Invalidate();
}



BOOL CAmdEdt_Slider::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;
}



CAmdEdt_DropItem::~CAmdEdt_DropItem()
{
	int n = m_arrSubItems.GetSize();
	for (int i = 0; i < n; i++) {
		CAmdEdt_DropItem* p = m_arrSubItems[i];
		delete p;
	}
}
void CAmdEdt_DropItem::CalcSize(CDC* pDC, int& w, int& h)
{
	CFont* pOldFont = pDC->SelectObject(m_pFontItem);
	pDC->SetTextColor(RGB(0, 0, 0));
	CRect rcCalc;
	pDC->DrawText(m_csText, &rcCalc, DT_LEFT | DT_CALCRECT | DT_SINGLELINE);
	pDC->SelectObject(pOldFont);
	w = rcCalc.Width();
	h = rcCalc.Height();
}
void CAmdEdt_DropItem::DrawItem(CDC* pDC, int nOffsetY)
{
	Gdiplus::Graphics g(pDC->GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	CSkinMgr* pSkinMgr = CSkinMgr::Get();

	int nPadding = 12;
	CRect rcItem = m_rcItem;
	rcItem.left += nPadding;
	
	CRect rcBg = m_rcItem;
	rcItem.OffsetRect(0, nOffsetY);
	rcBg.OffsetRect(0, nOffsetY);
	if (m_bSep) {
		CSkinMgr::FilleRect(g, rcBg, m_clrN);
		int y = m_rcItem.top + m_rcItem.Height() / 2;
		CSkinMgr::DrawLine(g, m_clrSep, 1, m_rcItem.left, y, m_rcItem.right, y);
		return;
	}
	Color clrBg = (m_bHovering) ? m_clrH : (m_bSelected ? m_clrSel : m_clrN);
	
	CSkinMgr::DrawRoundRect(g, rcBg, 6, 1, clrBg, TRUE, clrBg);
	









	RectF rcT;
	rcT.X = rcItem.left; rcT.Y = rcItem.top;
	rcT.Width = rcItem.Width(); rcT.Height = rcItem.Height();
	Color clr =(m_bEnable ? (m_bSelected ? m_clrTextSel : m_clrTextN) : m_clrTextCold);
	CSkinMgr::DrawText(g, m_csText, rcT, FALSE, FALSE, TRUE, clr, 
		pSkinMgr->m_csFontMain, m_fItemFontSize, FontStyleRegular);

	if (m_arrSubItems.GetSize() > 0) {
		
		
		int size = 12;
		CRect rc = m_rcItem;
		rc.right -= 12;
		rc.left = rc.right - size;
		
		rc.top += (m_rcItem.Height() - size) / 2;
		rc.bottom = rc.top + size;
		{
			
			CRect rcT = rc;
			rcT.DeflateRect(2, 0);

			CRect rcInner = rcT;
			Point pt1, pt2, pt3, pt4;
			pt1.X = rcInner.left; pt1.Y = rcInner.top;
			pt2.X = rcInner.right; pt2.Y = rcInner.top + rcInner.Height() / 2;
			pt3.X = rcInner.left; pt3.Y = rcInner.bottom;


			Pen p2(Color(255, 128, 128, 128), 2);
			g.DrawLine(&p2, pt1, pt2);
			g.DrawLine(&p2, pt2, pt3);
		}
	}
}
BOOL CAmdEdt_DropItem::IsPointInItem(const CPoint& pt)
{
	return m_rcItem.PtInRect(pt);
}
void CAmdEdt_DropItem::GetSubItemArray(CTypedPtrArray<CPtrArray, CAmdEdt_DropItem*>& arr)
{
	arr.Append(m_arrSubItems);
}
CAmdEdt_DropItem* CAmdEdt_DropItem::AddSubItems(const CString& csSub, UINT uID)
{
	CAmdEdt_DropItem* pItem = new CAmdEdt_DropItem;
	pItem->SetText(csSub);
	pItem->SetCmdID(uID);
	pItem->SetItemFont(m_pFontItem);
	pItem->SetColors(RGB(255, 255, 255), RGB(224, 224, 224));
	m_arrSubItems.Add(pItem);
	return pItem;
}
void CAmdEdt_DropItem::RemoveAllSubItems()
{
	for (int i = 0; i < m_arrSubItems.GetSize(); i++) {
		delete m_arrSubItems[i];
	}
	m_arrSubItems.RemoveAll();
}
CString CAmdEdt_DropItem::GetSubItem(int i)
{
	int n = m_arrSubItems.GetSize();
	if (i < 0 || i >= n) {
		return L"";
	}
	return m_arrSubItems[i]->GetText();
}
UINT CAmdEdt_DropItem::GetSubItemID(int i)
{
	int n = m_arrSubItems.GetSize();
	if (i < 0 || i >= n) {
		return 0;
	}
	return m_arrSubItems[i]->GetCmdID();
}
BOOL CAmdEdt_DropItem::IsSubItemSep(int i)
{
	int n = m_arrSubItems.GetSize();
	if (i < 0 || i >= n) {
		return 0;
	}
	return m_arrSubItems[i]->IsSep();
}
BOOL CAmdEdt_DropItem::IsSubItemChecked(int i)
{
	int n = m_arrSubItems.GetSize();
	if (i < 0 || i >= n) {
		return 0;
	}
	return m_arrSubItems[i]->IsChecked();
}


CAmdEdt_DropWnd::CAmdEdt_DropWnd(CWnd* pParent)
	:CDialogEx(IDD, pParent)
{
	m_nMinWidth = 0;
	m_pParentWnd = pParent;
	m_bMouseEnter = FALSE;
	m_nItemHeight = 32;
	m_pBackGround = NULL;
	m_pLBtnDownItem = NULL;
	m_nMaxItemWidth = 0;
	m_nOffsetY = 0;
	m_bDraggingThumb = FALSE;
	m_nDragStartY = 0;
	m_nDragStartOffset = 0;
	m_pAssoWnd = NULL;
	m_bShowDropWndTop = FALSE;
	m_fontItem.CreateFont(24, 0, 0, 0, FW_NORMAL, FALSE, FALSE, 0,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, FONT_MAIN_USED);
	m_clrBg = CLR_DLG_BG;
	m_pSubItemWnd = NULL;
	m_pParentDropWnd = NULL;
	m_bSetCaptureOnShowWindow = TRUE;
	m_nSelID = -1;

	m_clrBg = Color(255, 255, 255, 255);
	m_clrBorder = Color(255, 235, 235, 238);
	m_clrItemN = Color(255, 255, 255, 255);
	m_clrItemHov = Color(255, 239, 239, 239);
	m_clrItemSel = Color(255, 219, 219, 219);
	m_clrItemTextN = Color(255, 89, 89, 89);
	m_clrItemTextHov = Color(255, 89, 89, 89);
	m_clrItemTextSel = Color(255, 89, 89, 89);
	m_clrItemTextCold = Color(255, 89, 89, 89);
	m_clrSep = Color(255 * 0.7f, 198, 198, 198);
	m_fItemFontSize = 12.f*0.75f;
}
CAmdEdt_DropWnd::~CAmdEdt_DropWnd()
{
	int nItems = m_arrItems.GetSize();
	for (int i = 0; i < nItems; i++) {
		CAmdEdt_DropItem* pItem = m_arrItems[i];
		if (pItem && pItem->GetDelFlag()) {
			delete pItem;
		}
	}
	m_arrItems.RemoveAll();
}
BEGIN_MESSAGE_MAP(CAmdEdt_DropWnd, CDialogEx)
	
	ON_WM_PAINT()
	ON_WM_KEYDOWN()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_RBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_WM_MOUSEWHEEL()
	ON_WM_ERASEBKGND()
	ON_WM_SIZE()
	ON_WM_CTLCOLOR()

	ON_MESSAGE(WM_MOUSELEAVE, OnMouseLeave)
	ON_MESSAGE(WM_MOUSEHOVER, OnMouseHover)
	
	ON_WM_SHOWWINDOW()
END_MESSAGE_MAP()


void CAmdEdt_DropWnd::DrawBackground(CDC* pCmpDC, CDC* pDC, const CRect& rcDest, int xSrc, int ySrc)
{
	if (m_pBackGround) {
		CDC bkDC;
		bkDC.CreateCompatibleDC(pCmpDC);
		bkDC.FillSolidRect(rcDest, RGB(255, 255, 255));
		bkDC.SelectObject(m_pBackGround);
		bkDC.SetBkMode(TRANSPARENT);
		pDC->BitBlt(rcDest.left, rcDest.top, rcDest.Width(), rcDest.Height(), &bkDC, xSrc, ySrc, SRCCOPY);
		bkDC.DeleteDC();
	}
}
void CAmdEdt_DropWnd::BuildBackground()
{
	
	if (m_pBackGround) {
		m_pBackGround->DeleteObject();
		delete m_pBackGround;
	}

	
	m_pBackGround = new CBitmap;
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

	HDC hDC = ::GetDC(NULL);
	CDC dcParent;
	dcParent.Attach(hDC);
	bkDC.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &dcParent, rcWnd.left, rcWnd.top, SRCCOPY);
	::ReleaseDC(NULL, hDC);
	bkDC.DeleteDC();
	this->ReleaseDC(pDC);
}

void CAmdEdt_DropWnd::DoDataExchange(CDataExchange* pDX)    
{
	CDialogEx::DoDataExchange(pDX);
}
BOOL CAmdEdt_DropWnd::DestroyWindow()
{
	if (GetCapture() == this)
		ReleaseCapture();
	if (m_pSubItemWnd) {
		m_pSubItemWnd->DestroyWindow();
		delete m_pSubItemWnd;
		m_pSubItemWnd = NULL;
	}

	if (m_fontItem.GetSafeHandle())
		m_fontItem.DeleteObject();

	if (m_pBackGround) {
		m_pBackGround->DeleteObject();
		delete m_pBackGround;
	}
	if (m_pParentDropWnd) {
		CAmdEdt_DropItem* pSelItem = GeSelItem();
		if (pSelItem) {
			m_pParentDropWnd->SetSelID(pSelItem->GetItemData());
		}
	}
	
	return CWnd::DestroyWindow();
}


BOOL CAmdEdt_DropWnd::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	LayoutItems(FALSE);
	
	CRect rcWin;
	GetWindowRect(&rcWin);
	int nClientW = rcWin.Width() - 12;
	if (nClientW != m_nMinWidth) {
		rcWin.right = rcWin.left + m_nMinWidth +12;
		nClientW = m_nMinWidth -12;
	}

	int nClientH = rcWin.Height() - 12;
	
	BOOL bMove = FALSE;
	if (m_nMaxItemWidth > nClientW) {
		rcWin.right += (m_nMaxItemWidth - nClientW);
	}
	
	const int kMaxVisibleItems = 8;
	int nMaxH = kMaxVisibleItems * (m_nItemHeight + 1) + 16;
	int nWantH = m_rcItems.Height() + 16;
	if (nWantH > nMaxH) nWantH = nMaxH;
	rcWin.bottom = rcWin.top + nWantH;
	int dx = m_ptShow.x - rcWin.left;
	int dy = m_ptShow.y - rcWin.top;
	if (m_bShowDropWndTop) {
		dy = m_ptShow.y - rcWin.bottom;
	}
	rcWin.OffsetRect(dx, dy);

	
	CRect rcDesk;
	GetDesktopWindow()->GetWindowRect(&rcDesk);
	if (rcWin.bottom > rcDesk.bottom) {
		rcWin.bottom = rcDesk.bottom;
	}
	MoveWindow(&rcWin);
	BuildBackground();
	LayoutItems(FALSE);


	return TRUE;
}
BOOL CAmdEdt_DropWnd::PreTranslateMessage(MSG* pMsg)
{
	







	return CDialogEx::PreTranslateMessage(pMsg);
}
INT_PTR CAmdEdt_DropWnd::DoModal()
{


	return CDialogEx::DoModal();
}

void CAmdEdt_DropWnd::OnPaint() {
	CPaintDC dc(this); 

	CRect rcClient;
	GetClientRect(rcClient);
	CRect rcReal = rcClient;
	rcReal.DeflateRect(6, 6);

	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(&dc, rcClient.Width(), rcClient.Height());
	memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);


	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CSkinMgr::FilleRect(g, rcClient, m_clrBg, TRUE);
	
	
	DrawBackground(&dc, &memDC, rcClient, 0, 0);

	
	
	softshadow::Draw(g, rcReal, softshadow::PopupStyle(3.0f, 6));

	CRect rcBorder = rcReal;

	CSkinMgr::DrawRoundRect(g, rcBorder, 6, 1, m_clrBorder, TRUE, m_clrBg);
	
	int nItems = CountItems();
	for (int i = 0; i < nItems; i++) {
		CAmdEdt_DropItem* pItem = m_arrItems[i];
		if (pItem) {
			pItem->DrawItem(&memDC, m_nOffsetY);
		}
	}
	DrawScrollBar(g);

	














	
	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);

	memBmp.DeleteObject();
	memDC.DeleteDC();
}

void CAmdEdt_DropWnd::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags) {
	if (nChar == VK_ESCAPE) {
		if (GetCapture() == this)
			ReleaseCapture();
		this->ShowWindow(SW_HIDE);
		return;
	}
	int iCurHov = -1;
	CRect rcHov;
	int n = m_arrItems.GetSize();
	for (int i = 0; i < n; i++) {
		CAmdEdt_DropItem* p = m_arrItems.GetAt(i);
		if (p && p->IsEnable()) {
			if (p->IsHovering()) {
				iCurHov = i;
				rcHov = p->GetItemRect();
				rcHov.OffsetRect(0, m_nOffsetY);
				break;
			}
		}
	}

	if (nChar == VK_UP) {
		if (iCurHov > 0) {
			--iCurHov;
			CAmdEdt_DropItem* p = m_arrItems.GetAt(iCurHov);
			p->SetHovering(TRUE);

			CRect rcN = p->GetItemRect();
			rcN.OffsetRect(0, m_nOffsetY);
			CRect rcInv;
			rcInv.UnionRect(rcHov, rcN);
			if (!rcInv.IsRectEmpty()) {
				rcInv.InflateRect(0, 2);
				InvalidateRect(&rcInv);
			}
		}
	}
	else if (nChar == VK_DOWN) {
		if (iCurHov < n - 1) {
			++iCurHov;
			CAmdEdt_DropItem* p = m_arrItems.GetAt(iCurHov);
			p->SetHovering(TRUE);

			CRect rcN = p->GetItemRect();
			rcN.OffsetRect(0, m_nOffsetY);
			CRect rcInv;
			rcInv.UnionRect(rcHov, rcN);
			if (!rcInv.IsRectEmpty()) {
				rcInv.InflateRect(0, 2);
				InvalidateRect(&rcInv);
			}
		}
	}
	else if (nChar == VK_LEFT) {

	}
	else if (nChar == VK_RIGHT) {

	}
	CDialogEx::OnKeyDown(nChar, nRepCnt, nFlags);
}
void CAmdEdt_DropWnd::OnLButtonDown(UINT nFlags, CPoint point) {
	
	CRect rcClient;
	GetClientRect(&rcClient);
	if (!rcClient.PtInRect(point)) {
		if (this == GetCapture()){
			ReleaseCapture();
		}
		EndDialog(IDCANCEL);
		if (m_pParentDropWnd) {
			m_pParentDropWnd->EndDialog(IDCANCEL);
		}
		return;
	}

	if (!m_rcScrollThumb.IsRectEmpty() && m_rcScrollThumb.PtInRect(point)) {
		m_bDraggingThumb = TRUE;
		m_nDragStartY = point.y;
		m_nDragStartOffset = m_nOffsetY;
		m_pLBtnDownItem = NULL;
		SetCapture();
		return;
	}
	if (!m_rcScrollTrack.IsRectEmpty() && m_rcScrollTrack.PtInRect(point)) {
		CRect rcClient;
		GetClientRect(&rcClient);
		int nPage = rcClient.Height() - 20;
		if (nPage < 1) nPage = 1;
		m_nOffsetY += (point.y < m_rcScrollThumb.top) ? nPage : -nPage;
		const int nMax = MaxOffsetY();
		if (m_nOffsetY < -nMax) m_nOffsetY = -nMax;
		if (m_nOffsetY > 0) m_nOffsetY = 0;
		m_pLBtnDownItem = NULL;
		Invalidate();
		return;
	}

	m_pLBtnDownItem = GetItem(point);

	CDialogEx::OnLButtonDown(nFlags, point);
}
void CAmdEdt_DropWnd::OnLButtonUp(UINT nFlags, CPoint point)
{
	if (m_bDraggingThumb) {
		m_bDraggingThumb = FALSE;
		if (GetCapture() == this)
			ReleaseCapture();
		return;
	}
	CAmdEdt_DropItem* pItem = GetItem(point);
	if (pItem && pItem->IsEnable() && pItem == m_pLBtnDownItem) {
		if (m_pAssoWnd) {
			CString cs = pItem->GetText();
			EndDialog(IDCANCEL);
			m_pAssoWnd->SetTitle(cs);
			m_pAssoWnd->SetCurSel(pItem);
			return;
		}
		else {
			if (pItem->CountSubItems() == 0) {
				int nItems = m_arrItems.GetSize();
				for (int i = 0; i < nItems; i++) {
					CAmdEdt_DropItem* pItem = m_arrItems[i];
					if (pItem) {
						pItem->SetSelected(FALSE);
					}
				}
				pItem->SetSelected(TRUE);
				EndDialog(IDOK);
				if (m_pParentDropWnd) {
					m_pParentDropWnd->EndDialog(IDCANCEL);
				}
			}
			return;
		}
	}
	m_pLBtnDownItem = NULL;
	CDialogEx::OnLButtonUp(nFlags, point);
}
void CAmdEdt_DropWnd::OnRButtonDown(UINT nFlags, CPoint point)
{
	CRect rcClient;
	GetClientRect(&rcClient);
	if (!rcClient.PtInRect(point)) {
		if (this == GetCapture()) {
			ReleaseCapture();
		}
		EndDialog(IDCANCEL);
		return;
	}

	CDialogEx::OnRButtonDown(nFlags, point);
}
void CAmdEdt_DropWnd::InitColorFromSkinMgr()
{
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	SetBgClr(pSkinMgr->m_clrDlgCmbDropWndBg);
	SetBorderClr(pSkinMgr->m_clrDlgCmbDropWndBorder);

	BYTE r = pSkinMgr->m_clrDlgCmbItemHov.GetRed();
	BYTE g = pSkinMgr->m_clrDlgCmbItemHov.GetGreen();
	BYTE b = pSkinMgr->m_clrDlgCmbItemHov.GetBlue();
	SetItemClrs(pSkinMgr->m_clrDlgCmbItemN, pSkinMgr->m_clrDlgCmbItemHov, pSkinMgr->m_clrDlgCmbItemSel);

	SetItemTextClrs(pSkinMgr->m_clrDlgCmbItemTextN, pSkinMgr->m_clrDlgCmbItemTextHov,
		pSkinMgr->m_clrDlgCmbItemTextSel, pSkinMgr->m_clrDlgCmbItemTextCold);
	m_fItemFontSize = pSkinMgr->m_fDlgCmbItemTextFontSize;
}
void CAmdEdt_DropWnd::DestroySubDropWnd()
{
	if (m_pSubItemWnd) {
		m_pSubItemWnd->DestroyWindow();
		delete m_pSubItemWnd;
		
	}
	m_pSubItemWnd = NULL;
}
static CAmdEdt_DropItem* _EnumItemByID(const CTypedPtrArray<CPtrArray, CAmdEdt_DropItem*>& ls, UINT uID) {
	int nItems = ls.GetSize();
	for (int i = 0; i < nItems; i++) {
		CAmdEdt_DropItem* pItem = ls[i];
		if (pItem) {
			if (pItem->GetCmdID() == uID) {
				return pItem;
			}
			if (pItem->CountSubItems() > 0) {
				CTypedPtrArray<CPtrArray, CAmdEdt_DropItem*> lsSub;
				pItem->GetSubItemArray(lsSub);
				CAmdEdt_DropItem* pSubItem = _EnumItemByID(lsSub, uID);
				if (pSubItem && pSubItem->GetCmdID() == uID) {
					return pSubItem;
				}
			}
		}
	}
	return NULL;
}
void CAmdEdt_DropWnd::SetItemCheck(UINT uID, BOOL bCheck) {
	CAmdEdt_DropItem* p = _EnumItemByID(m_arrItems, uID);
	if (p) {
		p->SetChecked(bCheck);
	}
}

void CAmdEdt_DropWnd::OnMouseMove(UINT nFlags, CPoint point)
{
	if (m_bDraggingThumb) {
		const int nMax = MaxOffsetY();
		const int nSpan = m_rcScrollTrack.Height() - m_rcScrollThumb.Height();
		if (nMax > 0 && nSpan > 0) {
			int nOff = m_nDragStartOffset - (point.y - m_nDragStartY) * nMax / nSpan;
			if (nOff < -nMax) nOff = -nMax;
			if (nOff > 0) nOff = 0;
			if (nOff != m_nOffsetY) {
				m_nOffsetY = nOff;
				Invalidate();
			}
		}
		return;
	}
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
	if (!m_bMouseEnter) {
		m_bMouseEnter = TRUE;
	}
	
	if (!m_bNotModal) {
		if (GetCapture() != this) {
			SetCapture();
		}
		if (m_pSubItemWnd) {
			CRect rcWin;
			m_pSubItemWnd->GetWindowRect(&rcWin);
			ScreenToClient(&rcWin);
			if (rcWin.PtInRect(point)) {
				ReleaseCapture();
				return;
			}
		}
		if (m_pParentDropWnd) {
			CRect rcWin;
			m_pParentDropWnd->GetWindowRect(&rcWin);
			ScreenToClient(&rcWin);
			if (rcWin.PtInRect(point)) {
				
				ReleaseCapture();
				return;
			}
		}
	}
	
	
	CRect rcHov;
	CRect rcN;
	CPoint pt = point;
	pt.y -= m_nOffsetY;
	int nItems = m_arrItems.GetSize();
	for (int i = 0; i < nItems; i++) {
		CAmdEdt_DropItem* p = m_arrItems.GetAt(i);
		if (p && p->IsEnable()) {
			if (p->IsPointInItem(pt)) {
				if (!p->IsHovering()) {
					p->SetHovering(TRUE);
					rcHov = p->GetItemRect();
					rcHov.OffsetRect(0, m_nOffsetY);

					
					if (p->CountSubItems() > 0) {
						if (m_pSubItemWnd) {
							m_pSubItemWnd->DestroyWindow();
							delete m_pSubItemWnd;
						}
						m_pSubItemWnd = new CAmdEdt_DropWnd(this->GetParent());
						m_pSubItemWnd->SetMinWidth(m_nMinWidth);
						m_pSubItemWnd->SetItemHeight(m_nItemHeight);
						int nSubs = p->CountSubItems();
						for (int j = 0; j < nSubs; j++) {
							CString csSub = p->GetSubItem(j);
							CAmdEdt_DropItem* pSubItem = m_pSubItemWnd->AddItem(csSub);
							if (p->IsSubItemSep(j)) {
								pSubItem->SetSep(TRUE);
								continue;
							}
							pSubItem->SetItemData(p->GetSubItemID(j));
							pSubItem->SetCmdID(p->GetSubItemID(j));
							Color clrN = 0; Color clrH = 0; Color clrSel = 0; Color clrCold = 0;
							p->GetColors(clrN, clrH, clrSel);
							pSubItem->SetColors(clrN, clrH, clrSel);
							p->GetTextColors(clrN, clrCold, clrH, clrSel);
							pSubItem->SetTextColors(clrN, clrCold, clrH, clrSel);
							pSubItem->SetItemFont(p->GetItemFont());
						}
						CRect rcWin;
						this->GetWindowRect(&rcWin);
						CRect rcItem = p->GetItemRect();
						ClientToScreen(&rcItem);
						m_pSubItemWnd->m_ptShow = CPoint(rcWin.right-8, rcItem.top-8);
						m_pSubItemWnd->m_bSetCaptureOnShowWindow = FALSE;
						m_pSubItemWnd->m_pParentDropWnd = this;
						
						
						m_pSubItemWnd->Create(IDD_DROPWND_BASE, this->GetParent());
						m_pSubItemWnd->ShowWindow(SW_SHOW);
					}
					else {
						DestroySubDropWnd();
					}
				}
				else {
					if (m_pSubItemWnd && !m_pSubItemWnd->IsWindowVisible()) {
						m_pSubItemWnd->ShowWindow(SW_SHOW);
					}
				}
				
			}
			else {
				if (p->IsHovering()) {
					rcN = p->GetItemRect();
					rcN.OffsetRect(0, m_nOffsetY);
				}
				p->SetHovering(FALSE);
				
			}
		}
	}
	CRect rcInv;
	rcInv.UnionRect(rcHov, rcN);
	if (!rcInv.IsRectEmpty()) {
		rcInv.InflateRect(0, 2);
		InvalidateRect(&rcInv);
	}
	CDialogEx::OnMouseMove(nFlags, point);
}
BOOL CAmdEdt_DropWnd::OnMouseWheel(UINT nFlags, short zDelta, CPoint point)
{
	const int nMax = MaxOffsetY();
	if (nMax <= 0)
		return TRUE;
	const int nOld = m_nOffsetY;
	
	m_nOffsetY += zDelta;
	if (m_nOffsetY < -nMax) m_nOffsetY = -nMax;
	if (m_nOffsetY > 0) m_nOffsetY = 0;
	if (m_nOffsetY != nOld)
		Invalidate();
	return TRUE;
}
void CAmdEdt_DropWnd::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);
}
BOOL CAmdEdt_DropWnd::OnEraseBkgnd(CDC* pDC) {
	return TRUE;
}
HBRUSH CAmdEdt_DropWnd::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor) {
	HBRUSH hbr = CDialogEx::OnCtlColor(pDC, pWnd, nCtlColor);
	return (HBRUSH)::GetStockObject(WHITE_BRUSH);
}

LRESULT CAmdEdt_DropWnd::OnMouseLeave(WPARAM wParam, LPARAM lParam)
{
	m_uStatus &= (~CBS_OVER);
	m_uStatus &= (~CBS_TRACKING);
	
	if (m_bMouseEnter) {
		if (!m_pSubItemWnd) {
			if (this == GetCapture()) {
				ReleaseCapture();
			}
			EndDialog(IDCANCEL);
			return 0;
		}
		
	}
	m_bMouseEnter = FALSE;
	return 0;
}
LRESULT CAmdEdt_DropWnd::OnMouseHover(WPARAM wParam, LPARAM lParam)
{
	m_uStatus |= CBS_OVER;
	Invalidate();
	return 0;
}
void CAmdEdt_DropWnd::OnShowWindow(BOOL bShow, UINT nStatus)
{
	CWnd::OnShowWindow(bShow, nStatus);
	if (bShow) {
		if (m_bSetCaptureOnShowWindow) {
			SetCapture();
		}
		
	}
	else {
		if (this == GetCapture()) {
			ReleaseCapture();
		}
	}
}

CAmdEdt_DropItem* CAmdEdt_DropWnd::AddItem(const CString& csItem)
{
	CAmdEdt_DropItem* pItem = new CAmdEdt_DropItem;
	pItem->SetText(csItem);

	pItem->SetColors(m_clrItemN, m_clrItemHov, m_clrItemSel);
	pItem->SetTextColors(m_clrItemTextN, m_clrItemTextCold, m_clrItemTextHov, m_clrItemTextSel);
	m_arrItems.Add(pItem);
	return pItem;
}
void CAmdEdt_DropWnd::SetSelItem(int item)
{
	int nItems = m_arrItems.GetSize();
	for (int i = 0; i < nItems; i++) {
		CAmdEdt_DropItem* pItem = m_arrItems[i];
		if (pItem) {
			pItem->SetSelected(i == item);
		}
	}
}
static CAmdEdt_DropItem* _GetSelItem(const CTypedPtrArray<CPtrArray, CAmdEdt_DropItem*>& ls) {
	int nItems = ls.GetSize();
	for (int i = 0; i < nItems; i++) {
		CAmdEdt_DropItem* pItem = ls[i];
		if (pItem) {
			if (pItem->IsSelected()) {
				return pItem;
			}
			if (pItem->CountSubItems() > 0) {
				CTypedPtrArray<CPtrArray, CAmdEdt_DropItem*> lsSub;
				pItem->GetSubItemArray(lsSub);
				CAmdEdt_DropItem* pSubItem = _GetSelItem(lsSub);
				if (pSubItem) {
					return pSubItem;
				}
			}
		}
	}
	return NULL;
}
CAmdEdt_DropItem* CAmdEdt_DropWnd::GeSelItem()
{
	return  _GetSelItem(m_arrItems);
}
CAmdEdt_DropItem* CAmdEdt_DropWnd::GetItem(const CPoint& pt)
{
	CPoint ptOffset = pt;
	ptOffset.y -= m_nOffsetY;
	int nItems = m_arrItems.GetSize();
	for (int i = 0; i < nItems; i++) {
		CAmdEdt_DropItem* pItem = m_arrItems[i];
		if (pItem) {
			if (pItem->IsPointInItem(ptOffset)) {
				if (pItem->IsSep()) {
					return NULL;
				}
				return pItem;
			}
		}
	}
	return NULL;
}

int CAmdEdt_DropWnd::MaxOffsetY()
{
	CRect rcClient;
	GetClientRect(&rcClient);
	int nMax = m_rcItems.Height() - (rcClient.Height() - 16);
	return nMax > 0 ? nMax : 0;
}

void CAmdEdt_DropWnd::UpdateScrollBarRects()
{
	m_rcScrollTrack.SetRectEmpty();
	m_rcScrollThumb.SetRectEmpty();
	const int nMax = MaxOffsetY();
	if (nMax <= 0)
		return;
	CRect rcClient;
	GetClientRect(&rcClient);
	m_rcScrollTrack.SetRect(rcClient.right - 12, rcClient.top + 8,
	                        rcClient.right - 6, rcClient.bottom - 8);
	const int nTrackH = m_rcScrollTrack.Height();
	const int nVisible = rcClient.Height() - 16;
	int nThumbH = m_rcItems.Height() > 0
	              ? nTrackH * nVisible / m_rcItems.Height() : nTrackH;
	if (nThumbH < 24) nThumbH = 24;
	if (nThumbH > nTrackH) nThumbH = nTrackH;
	const int nSpan = nTrackH - nThumbH;
	const int y = m_rcScrollTrack.top
	              + (nSpan > 0 ? nSpan * (-m_nOffsetY) / nMax : 0);
	m_rcScrollThumb.SetRect(m_rcScrollTrack.left, y,
	                        m_rcScrollTrack.right, y + nThumbH);
}

void CAmdEdt_DropWnd::DrawScrollBar(Gdiplus::Graphics& g)
{
	UpdateScrollBarRects();
	if (m_rcScrollTrack.IsRectEmpty())
		return;
	CSkinMgr* pSkin = CSkinMgr::Get();
	Color clrThumb = pSkin->m_clrMultiDlgNoFileTipText;
	CSkinMgr::DrawRoundRect(g, m_rcScrollTrack, 3, 1, m_clrItemHov, TRUE, m_clrItemHov);
	CSkinMgr::DrawRoundRect(g, m_rcScrollThumb, 3, 1, clrThumb, TRUE, clrThumb);
}

void CAmdEdt_DropWnd::LayoutItems(BOOL bCalcOnly)
{
	CRect rcClient;
	GetClientRect(&rcClient);
	int nBorder = 6;
	int nMarginV = 8;
	int nItemSpace = 1;
	int nItems = m_arrItems.GetSize();
	int left = nBorder;
	int top = nMarginV;
	int nMaxWidth = 0;
	for (int i = 0; i < nItems; i++) {
		CAmdEdt_DropItem* pItem = m_arrItems[i];
		if (pItem) {
			if (pItem->IsSep()) {
				int h = 8;
				CRect rcItem(left, top, left + rcClient.Width() - nBorder - 6, top + h);
				pItem->SetItemRect(rcItem);
				m_rcItems.UnionRect(m_rcItems, rcItem);

				top = rcItem.bottom;
				continue;
			}
			CString cs = pItem->GetText();
			CDC* pDC = GetDC();
			int w = 0; int h = 0;
			pItem->CalcSize(pDC, w, h);
			nMaxWidth = max(nMaxWidth, w + left + 6);
			if (h < m_nItemHeight) {
				h = m_nItemHeight;
			}
			ReleaseDC(pDC);
			CRect rcItem(left, top, left + rcClient.Width() - nBorder-6, top + h);
			pItem->SetItemRect(rcItem);
			m_rcItems.UnionRect(m_rcItems, rcItem);

			top = rcItem.bottom + nItemSpace;
		}
	}
	m_nMaxItemWidth = nMaxWidth;
	m_rcItems.bottom += nMarginV;
}
void CAmdEdt_DropWnd::AppendItems(CTypedPtrArray<CPtrArray, CAmdEdt_DropItem*>& arr)
{
	int nItems = arr.GetSize();
	for (int i = 0; i < nItems; i++) {
		CAmdEdt_DropItem* pItem = arr.GetAt(i);
		if (pItem) {
			
			pItem->SetDelFlag(FALSE);
			m_arrItems.Add(pItem);

			
			pItem->SetColors(m_clrItemN, m_clrItemHov, m_clrItemSel);
			pItem->SetTextColors(m_clrItemTextN, m_clrItemTextCold, m_clrItemTextHov, m_clrItemTextSel);

		}
	}
}


CAmdEdt_ComboBox::CAmdEdt_ComboBox()
{
	m_uStatus = 0;
	m_pEdit = NULL;
	m_bMouseEnter = FALSE;
	m_pBmpDrop = NULL;
	m_bShowDropWndTop = FALSE;
	m_bEnable = TRUE;
	m_bParentBgSet = FALSE;

	m_clrParentBg = Color(255, 251, 251, 251);
	m_clrBorderN = Color(255, 212, 212, 212);
	m_clrBorderHov = Color(255, 91, 115, 255);
	m_clrBorderCold = Color(255, 212, 212, 212);
	m_clrBgN = Color(255, 255, 255, 255);
	m_clrBgHov = Color(255, 249, 249, 249);
	m_clrBgCold = Color(255, 249, 249, 249);
	m_clrText = Color(255, 89, 89, 89);

	m_iSelItem = -1;
	m_bMarquee = FALSE;
	m_nMarqueePos = 0;
	m_nMarqueeTimer = 0;
}
CAmdEdt_ComboBox::~CAmdEdt_ComboBox()
{

}
BOOL CAmdEdt_ComboBox::CreateFromArea(int nID, int nAreaID, CWnd* pParent, BOOL bSetParentBg)
{
	if (pParent == NULL)
		return FALSE;
	CWnd* pArea = pParent->GetDlgItem(nAreaID);
	if (pArea == NULL)
		return FALSE;

	
	
	CRect rcBox;
	pArea->GetWindowRect(&rcBox);
	pArea->ShowWindow(SW_HIDE);
	pParent->ScreenToClient(&rcBox);

	if (bSetParentBg)
		SetParentBg(CSkinMgr::Get()->m_clrDlgBg);

	return Create(NULL, NULL, WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN, rcBox, pParent, nID);
}

void CAmdEdt_ComboBox::Clear()
{
	int nItems = m_arrItems.GetSize();
	for (int i = 0; i < nItems; i++) {
		CAmdEdt_DropItem* pItem = m_arrItems[i];
		if (pItem && pItem->GetDelFlag()) {
			delete pItem;
		}
	}
	m_arrItems.RemoveAll();
}

BEGIN_MESSAGE_MAP(CAmdEdt_ComboBox, CWnd)
	
	ON_WM_CREATE()
	ON_WM_DESTROY()
	ON_WM_PAINT()
	ON_WM_KEYDOWN()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_RBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_WM_ERASEBKGND()
	ON_WM_SIZE()
	ON_WM_TIMER()

	ON_MESSAGE(WM_MOUSELEAVE, OnMouseLeave)
	ON_MESSAGE(WM_MOUSEHOVER, OnMouseHover)
	

END_MESSAGE_MAP()

void CAmdEdt_ComboBox::SetTitle(const CString& cs) {
	if (m_pEdit) {
		m_pEdit->SetWindowText(cs);
		m_pEdit->Invalidate();
	}
	else {
		SetWindowText(cs);
		Invalidate();
	}
}
void CAmdEdt_ComboBox::GetTitle(CString& csTitle) {
	if (m_pEdit) {
		m_pEdit->GetWindowText(csTitle);
	}
	else {
		GetWindowText(csTitle);
	}
}

void CAmdEdt_ComboBox::SetCurSel(int iItem)
{
	if (m_iSelItem == iItem) {
		return;
	}
	m_iSelItem = iItem;
	int nItems = m_arrItems.GetSize();
	if (iItem < 0 || iItem >= nItems) {
		m_iSelItem = -1;
		return;
	}
	CAmdEdt_DropItem* pItem = m_arrItems[iItem];
	if (pItem) {
		CString cs = pItem->GetText();
		SetTitle(cs);
	}
	::SendMessage(GetParent()->GetSafeHwnd(), UMSG_COMBO_SEL_CHANGE, (WPARAM)GetDlgCtrlID(), 0);
}
void CAmdEdt_ComboBox::SetCurSel(CAmdEdt_DropItem* pItem)
{
	int nItems = m_arrItems.GetSize();
	for (int i = 0; i < nItems; i++) {
		if (pItem == m_arrItems.GetAt(i)) {
			SetCurSel(i);
			break;
		}
	}
	

}
CAmdEdt_DropItem* CAmdEdt_ComboBox::GetCurSel()
{
	int nItems = m_arrItems.GetSize();
	if (m_iSelItem < 0 || m_iSelItem >= nItems) {
		return NULL;
	}
	CAmdEdt_DropItem* pItem = m_arrItems[m_iSelItem];
	return pItem;
}
int CAmdEdt_ComboBox::GetCurSelItem()
{
	return m_iSelItem;
}
void CAmdEdt_ComboBox::SetItemData(CAmdEdt_DropItem* pItem, DWORD_PTR dwData)
{
	pItem->SetItemData(dwData);
}
DWORD_PTR CAmdEdt_ComboBox::GetItemData(CAmdEdt_DropItem* pItem){
	if (NULL == pItem) {
		return 0;
	}
	return pItem->GetItemData();
}
int CAmdEdt_ComboBox::GetItemIndex(CAmdEdt_DropItem* pItem){
	int nItems = m_arrItems.GetSize();
	for (int i = 0; i < nItems; i++) {
		if (pItem == m_arrItems.GetAt(i)) {
			return i;
		}
	}
	return -1;
}
CAmdEdt_DropItem* CAmdEdt_ComboBox::AddString(const CString& cs)
{
	CAmdEdt_DropItem* pItem = new CAmdEdt_DropItem;
	pItem->SetText(cs);
	
	
	m_arrItems.Add(pItem);
	return pItem;
}
int CAmdEdt_ComboBox::FindString(int nPos, const CString& csFind)
{
	int nItems = m_arrItems.GetSize();
	for (int i = 0; i < nItems; i++) {
		CString cs = m_arrItems.GetAt(i)->GetText();
	
	
	
		if (0 == cs.Compare(csFind)) {
			return i;
		}
	}
	return -1;
}
void CAmdEdt_ComboBox::GetLBText(int iItem, CString& csItem)
{
	int nItems = m_arrItems.GetSize();
	for (int i = 0; i < nItems; i++) {
		if (i == iItem) {
			csItem = m_arrItems.GetAt(i)->GetText();
			return;
		}
	}
	csItem = L"";
}
void CAmdEdt_ComboBox::DelItem(CAmdEdt_DropItem* pItem)
{
	int nItems = m_arrItems.GetSize();
	for (int i = 0; i < nItems; i++) {
		CAmdEdt_DropItem* p = m_arrItems[i];
		if (p && p == pItem) {
			delete p;
			m_arrItems.RemoveAt(i);
			break;
		}
	}
}
static IPDF_DIBitmap* _LoadBmp(const CString& csImg, int iPage, int width, int height) {
	IPDF_Document* pDoc = PDSDK_NewDocument();
	int n = pDoc->Open(csImg);
	if (n != 0) {
		PDSDK_ReleaseDocument(pDoc);
		return NULL;
	}

	IPDF_Page* pPage = pDoc->GetPage(iPage);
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

void CAmdEdt_ComboBox::LoadColorsFromSkinMgr()
{
	CSkinMgr* p = CSkinMgr::Get();
	m_clrBorderN = p->m_clrDlgCmbBorder;
	m_clrBorderHov = p->m_clrDlgCmbBorderHov;
	m_clrBorderCold = p->m_clrDlgEditBorderCold;
	m_clrBgN = p->m_clrDlgCmbBg;
	m_clrBgHov = p->m_clrDlgCmbBg;      
	m_clrBgCold = p->m_clrDlgCmbBgCold;
	m_clrText = p->m_clrDlgCmbText;
}

int CAmdEdt_ComboBox::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;
	if (!m_bParentBgSet) {
		m_clrParentBg = CSkinMgr::Get()->m_clrDlgBg;
	}
	LoadColorsFromSkinMgr();



	return 0;
}
void CAmdEdt_ComboBox::OnDestroy()
{
	if (m_bMarquee)
		StopMarquee();
	






	int nItems = m_arrItems.GetSize();
	for (int i = 0; i < nItems; i++) {
		CAmdEdt_DropItem* pItem = m_arrItems[i];
		if (pItem && pItem->GetDelFlag()) {
			delete pItem;
		}
	}
	m_arrItems.RemoveAll();

	if (m_pBmpDrop) {
		m_pBmpDrop->Release();
		m_pBmpDrop = NULL;
	}
	CWnd::OnDestroy();
}
void CAmdEdt_ComboBox::OnPaint()
{
	CPaintDC dc(this);
	CRect rcClient;
	GetClientRect(&rcClient);

	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(&dc, rcClient.Width(), rcClient.Height());
	memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);
	
	
	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	CSkinMgr::FilleRect(g, rcClient, m_clrParentBg);
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	
	
	CRect rcBounder = rcClient;
	
	
	
	{
		BOOL bHov = m_bEnable && (CBS_OVER == (m_uStatus & CBS_OVER));
		Color clrBorder = !m_bEnable ? m_clrBorderCold : (bHov ? m_clrBorderHov : m_clrBorderN);
		Color clrBg = m_bEnable ? (bHov ? m_clrBgHov : m_clrBgN) : m_clrBgCold;
		CSkinMgr::DrawRoundRect(g, rcBounder, 8, 1, clrBorder, TRUE, clrBg);
	}
	
	
	{
		
		
		CRect rcDrop = rcBounder;
		rcDrop.right -= 4;
		rcDrop.left = rcDrop.right - 18;
		IPDF_DIBitmap* pBmp = m_pBmpDrop;
		if (!pBmp) {
			pBmp = pSkinMgr->GetDropArrowBmp();
		}
		if (pBmp) {
			int left = rcDrop.left + (rcDrop.Width() - pBmp->GetWidth()) / 2;
			int top = rcDrop.top + (rcDrop.Height() - pBmp->GetHeight()) / 2;

			IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
			pWinDC->Attach(memDC.GetSafeHdc());
			pWinDC->SetDIBits(pBmp, left, top);
			pWinDC->Release();
		}
		m_rcDropArrow = rcDrop;
	}

	
	{
		CString csTitle;
		GetWindowText(csTitle);
		CRect rcText = rcBounder;
		rcText.left += 4;
		rcText.right = m_rcDropArrow.left;
		





		RectF rcT;
		rcT.X = rcText.left;
		rcT.Y = rcText.top;
		rcT.Width = rcText.Width();
		rcT.Height = rcText.Height();
		CSkinMgr::DrawText(g, csTitle, rcT, FALSE, TRUE, TRUE, m_clrText, pSkinMgr->m_csFontMain, 12 * 0.75f, FontStyleRegular);
	}
	
	if (m_bMarquee) {
		CRect rcBar = rcBounder;
		rcBar.DeflateRect(4, 0);
		rcBar.top = rcBar.bottom - 3;
		rcBar.bottom = rcBar.bottom - 1;
		int nW = rcBar.Width() / 4;
		if (nW < 10) nW = 10;
		int nSpan = rcBar.Width() - nW;
		int x = rcBar.left + (nSpan > 0 ? nSpan * m_nMarqueePos / 100 : 0);
		CRect rcSeg(x, rcBar.top, x + nW, rcBar.bottom);
		SolidBrush br(pSkinMgr->m_clrDlgBtnOk);
		g.FillRectangle(&br, (REAL)rcSeg.left, (REAL)rcSeg.top,
		                (REAL)rcSeg.Width(), (REAL)rcSeg.Height());
	}
	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	memBmp.DeleteObject();
	memDC.DeleteDC();
}

void CAmdEdt_ComboBox::StartMarquee()
{
	if (m_bMarquee)
		return;
	m_bMarquee = TRUE;
	m_nMarqueePos = 0;
	m_nMarqueeTimer = (UINT_PTR)SetTimer(0x5BC1, 40, NULL);
	Invalidate();
}

void CAmdEdt_ComboBox::StopMarquee()
{
	if (!m_bMarquee)
		return;
	m_bMarquee = FALSE;
	if (m_nMarqueeTimer) {
		KillTimer((UINT_PTR)0x5BC1);
		m_nMarqueeTimer = 0;
	}
	Invalidate();
}

void CAmdEdt_ComboBox::OnTimer(UINT_PTR nIDEvent)
{
	if (m_bMarquee && nIDEvent == (UINT_PTR)0x5BC1) {
		m_nMarqueePos = (m_nMarqueePos + 5) % 101;
		Invalidate(FALSE);
		return;
	}
	CWnd::OnTimer(nIDEvent);
}

void CAmdEdt_ComboBox::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags){}
void CAmdEdt_ComboBox::OnLButtonDown(UINT nFlags, CPoint point)
{
	if (!m_bEnable) {
		return;
	}
	if (m_pEdit) {

	}
	else {
		




		CRect rcThis;
		this->GetClientRect(&rcThis);
		CAmdEdt_DropWnd dlg(this);
		dlg.InitColorFromSkinMgr();
		dlg.AppendItems(m_arrItems);
		dlg.SetAssocWnd(this);
		dlg.SetMinWidth(rcThis.Width()-6);
		
	
		CPoint pt = m_bShowDropWndTop ? CPoint(rcThis.left - 1, rcThis.top+2) : CPoint(rcThis.left-1, rcThis.bottom-2);
		ClientToScreen(&pt);
		dlg.m_ptShow = pt;
		dlg.m_bShowDropWndTop = m_bShowDropWndTop;
		
		
		dlg.DoModal();
	}
	CWnd::OnLButtonUp(nFlags, point);
}
void CAmdEdt_ComboBox::OnLButtonUp(UINT nFlags, CPoint point)
{
	
	CWnd::OnLButtonUp(nFlags, point);
}
void CAmdEdt_ComboBox::OnRButtonDown(UINT nFlags, CPoint point){}
void CAmdEdt_ComboBox::OnMouseMove(UINT nFlags, CPoint point)
{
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
	if (!m_bEnable) {
		return;
	}
	if (!m_bMouseEnter) {
		m_bMouseEnter = TRUE;
		Invalidate();
	}

	CWnd::OnMouseMove(nFlags, point);
}
void CAmdEdt_ComboBox::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);
}
LRESULT CAmdEdt_ComboBox::OnMouseLeave(WPARAM wParam, LPARAM lParam)
{
	m_uStatus &= (~CBS_OVER);
	m_uStatus &= (~CBS_TRACKING);
	m_bMouseEnter = FALSE;
	if (!m_bEnable) {
		return 0;
	}
	InvalidateRect(NULL, FALSE);
	return 0;
}
LRESULT CAmdEdt_ComboBox::OnMouseHover(WPARAM wParam, LPARAM lParam) 
{
	m_uStatus |= CBS_OVER;
	if (!m_bEnable) {
		return 0;
	}
	Invalidate();
	return 0;
}
BOOL CAmdEdt_ComboBox::OnEraseBkgnd(CDC* pDC) 
{
	return TRUE;
}



CAmdEdt_SelectPagePane::CAmdEdt_SelectPagePane(CWnd* pParent)
	:CDialogEx(IDD, pParent)
{
	m_pBackGround = NULL;
	m_uStatus = 0;
	m_pTargetWnd = NULL;
	m_iCurPage = 0;
	m_nPages = 0;
	m_clrBg = Color(255, 255, 255, 255);
	m_pEdtPageIndex = NULL;
	m_hBgBrush = NULL;
}

CAmdEdt_SelectPagePane::~CAmdEdt_SelectPagePane()
{

}


void CAmdEdt_SelectPagePane::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	
	DDX_Control(pDX, IDC_BTN_FIRSTPAGE, m_btnFirst);
	DDX_Control(pDX, IDC_BTN_PREVPAGE, m_btnPrev);
	DDX_Control(pDX, IDC_BTN_NEXTPAGE, m_btnNext);
	DDX_Control(pDX, IDC_BTN_LASTPAGE, m_btnLast);
	
}

BEGIN_MESSAGE_MAP(CAmdEdt_SelectPagePane, CDialogEx)
	
	ON_WM_PAINT()
	ON_WM_MOUSEMOVE()
	ON_WM_ERASEBKGND()
	ON_WM_CTLCOLOR()
	ON_MESSAGE(WM_MOUSELEAVE, OnMouseLeave)
	ON_MESSAGE(WM_MOUSEHOVER, OnMouseHover)
	

	ON_BN_CLICKED(IDC_BTN_FIRSTPAGE, &CAmdEdt_SelectPagePane::OnBnClickedBtnFirst)
	ON_BN_CLICKED(IDC_BTN_PREVPAGE, &CAmdEdt_SelectPagePane::OnBnClickedBtnPrev)
	ON_BN_CLICKED(IDC_BTN_NEXTPAGE, &CAmdEdt_SelectPagePane::OnBnClickedBtnNext)
	ON_BN_CLICKED(IDC_BTN_LASTPAGE, &CAmdEdt_SelectPagePane::OnBnClickedBtnLast)

END_MESSAGE_MAP()

void CAmdEdt_SelectPagePane::BuildBackground()
{
	
	if (m_pBackGround) {
		m_pBackGround->DeleteObject();
		delete m_pBackGround;
	}

	
	m_pBackGround = new CBitmap;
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

	HDC hDC = ::GetDC(this->GetParent()->GetSafeHwnd());
	CDC dcParent;
	dcParent.Attach(hDC);
	bkDC.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &dcParent, rcWnd.left, rcWnd.top, SRCCOPY);
	::ReleaseDC(NULL, hDC);
	bkDC.DeleteDC();
	this->ReleaseDC(pDC);
}
BOOL CAmdEdt_SelectPagePane::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	m_fontEdit.CreateFont(18, 0, 0, 0, FW_NORMAL, FALSE, FALSE, 0,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, FONT_MAIN_USED);

	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	pSkinMgr->LoadDlgSelPageBarIcons(m_lsIcons);

	m_btnFirst.SetImgs(m_lsIcons[0], NULL, NULL);

	m_btnPrev.SetImgs(m_lsIcons[1], NULL, NULL);

	m_btnNext.SetImgs(m_lsIcons[2], NULL, NULL);

	m_btnLast.SetImgs(m_lsIcons[3], NULL, NULL);

	CAmdEdt_ImgBtn* btns[4] = { &m_btnFirst, &m_btnPrev, &m_btnNext, &m_btnLast };
	int nBtns = sizeof(btns) / sizeof(CAmdEdt_ImgBtn*);
	for (int i = 0; i < nBtns; i++) {
		btns[i]->SetBgClr(pSkinMgr->m_clrDlgBg.ToCOLORREF());
		btns[i]->SetColors(pSkinMgr->m_clrDlgBg.ToCOLORREF(), RGB(245, 245, 245), RGB(192, 192, 192));
	}
	
	GetDlgItem(IDC_EDIT1_PAGEINDEX)->ShowWindow(SW_HIDE);
	CRect rcEdit;
	GetDlgItem(IDC_EDIT1_PAGEINDEX)->GetWindowRect(&rcEdit);
	ScreenToClient(&rcEdit);
	m_pEdtPageIndex = new CAmdEdt_EditEx(FALSE);
	if (!m_pEdtPageIndex->Create(NULL, NULL, WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN, rcEdit, this, 0)) {
		delete m_pEdtPageIndex;
		return FALSE;
	}
	
	m_pEdtPageIndex->SetParentBgClr(pSkinMgr->m_clrDlgBg);
	m_pEdtPageIndex->SetCtlID(IDC_EDIT1_PAGEINDEX);
	m_pEdtPageIndex->LoadColorsFromSkinMgr();
	m_pEdtPageIndex->SetTextAlign(CAmdEdt_EditEx::AlignCenter);
	m_pEdtPageIndex->ShowWindow(SW_SHOW);
	m_pEdtPageIndex->SetInt(m_iCurPage + 1);
	m_pEdtPageIndex->SetEnable(FALSE);



	return TRUE;
}

void CAmdEdt_SelectPagePane::DrawBackground(CDC* pCmpDC, CDC* pDC, const CRect& rcDest, int xSrc, int ySrc)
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
void CAmdEdt_SelectPagePane::OnPaint()
{
	CPaintDC dc(this); 

	CRect rcClient;
	GetClientRect(rcClient);



	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(&dc, rcClient.Width(), rcClient.Height());
	memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);

	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);

	
	


	CRect rcBorder = rcClient;
	rcBorder.DeflateRect(6, 6);









	CSkinMgr::FilleRect(g, rcClient, m_clrBg);
	CSkinMgr::DrawRoundRect(g, rcClient, 12, 1, CSkinMgr::Get()->m_clrDlgBlockBorder, TRUE, m_clrBg);
	
	















	
	














	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);

	memBmp.DeleteObject();
	memDC.DeleteDC();
}

BOOL CAmdEdt_SelectPagePane::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;

}

HBRUSH CAmdEdt_SelectPagePane::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialogEx::OnCtlColor(pDC, pWnd, nCtlColor);
	UINT uID = pWnd->GetDlgCtrlID();
	CRect rcClient;
	pWnd->GetClientRect(rcClient);
	if (nCtlColor == CTLCOLOR_EDIT) {
		pDC->SelectObject(&m_fontEdit);
		pDC->SetTextColor(CSkinMgr::Get()->m_clrDlgEditText.ToCOLORREF());
		return CSkinMgr::Get()->ApplyDlgField(pDC, pWnd->IsWindowEnabled());
	}
	if (m_hBgBrush) {
		CSkinMgr* pSkinMgr = CSkinMgr::Get();
		m_hBgBrush = ::CreateSolidBrush(pSkinMgr->m_clrDlgBg.ToCOLORREF());
	}
	return m_hBgBrush;
}

void CAmdEdt_SelectPagePane::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);

}
void CAmdEdt_SelectPagePane::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	if (nChar == VK_ESCAPE) {
		if (GetCapture() == this)
			ReleaseCapture();
		this->ShowWindow(SW_HIDE);
		return;
	}

	CDialogEx::OnKeyDown(nChar, nRepCnt, nFlags);
}

BOOL CAmdEdt_SelectPagePane::PreTranslateMessage(MSG* pMsg)
{
	if (WM_KEYDOWN == pMsg->message || WM_CHAR == pMsg->message){
		if (pMsg->wParam == VK_ESCAPE) {
			return TRUE;
		}
	}
	return CDialogEx::PreTranslateMessage(pMsg);
}


void CAmdEdt_SelectPagePane::OnMouseMove(UINT nFlags, CPoint point)
{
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

	CDialogEx::OnMouseMove(nFlags, point);
}
LRESULT CAmdEdt_SelectPagePane::OnMouseLeave(WPARAM wParam, LPARAM lParam)
{
	m_uStatus &= (~CBS_OVER);
	m_uStatus &= (~CBS_TRACKING);
	
	
	return 0;
}
LRESULT CAmdEdt_SelectPagePane::OnMouseHover(WPARAM wParam, LPARAM lParam)
{
	m_uStatus |= CBS_OVER;
	

	return 0;
}
BOOL CAmdEdt_SelectPagePane::DestroyWindow()
{
	
	if (GetCapture() == this)
		ReleaseCapture();

	if (m_fontEdit.GetSafeHandle())
		m_fontEdit.DeleteObject();

	if (m_pBackGround) {
		m_pBackGround->DeleteObject();
		delete m_pBackGround;
	}
	if (m_pEdtPageIndex) {
		m_pEdtPageIndex->DestroyWindow();
		delete m_pEdtPageIndex;
		m_pEdtPageIndex = NULL;
	}
	int n = m_lsIcons.GetSize();
	for (int i = 0; i < n; i++) {
		IPDF_DIBitmap* p = m_lsIcons[i];
		if (p) {
			p->Release();
		}
	}
	m_lsIcons.RemoveAll();

	if (m_hBgBrush) {
		::DeleteObject(m_hBgBrush);
	}

	return CDialogEx::DestroyWindow();
}

void CAmdEdt_SelectPagePane::SetCurPage(int iPage)
{
	if (iPage >= 0 && iPage < m_nPages) {
		m_iCurPage = iPage;
		
		m_pEdtPageIndex->SetInt(m_iCurPage + 1);
	}
}

void CAmdEdt_SelectPagePane::OnBnClickedBtnFirst()
{

	m_iCurPage = 0;
	
	m_pEdtPageIndex->SetInt(m_iCurPage + 1);
	GetDlgItem(IDC_BTN_FIRSTPAGE)->EnableWindow(FALSE);
	GetDlgItem(IDC_BTN_PREVPAGE)->EnableWindow(FALSE);
	GetDlgItem(IDC_BTN_NEXTPAGE)->EnableWindow(TRUE);
	GetDlgItem(IDC_BTN_LASTPAGE)->EnableWindow(TRUE);

	if (m_pTargetWnd) {
		m_pTargetWnd->SendMessage(WM_COMMAND, ID_CMD_CHANGEPAGE);
	}
}


void CAmdEdt_SelectPagePane::OnBnClickedBtnPrev()
{
	--m_iCurPage;
	if(0 > m_iCurPage){
		m_iCurPage = 0;
	}

	m_pEdtPageIndex->SetInt(m_iCurPage + 1);
	GetDlgItem(IDC_BTN_FIRSTPAGE)->EnableWindow(m_iCurPage>0);
	GetDlgItem(IDC_BTN_PREVPAGE)->EnableWindow(m_iCurPage>0);
	GetDlgItem(IDC_BTN_NEXTPAGE)->EnableWindow(TRUE);
	GetDlgItem(IDC_BTN_LASTPAGE)->EnableWindow(TRUE);
	if (m_pTargetWnd) {
		m_pTargetWnd->SendMessage(WM_COMMAND, ID_CMD_CHANGEPAGE);
	}
}


void CAmdEdt_SelectPagePane::OnBnClickedBtnNext()
{
	++m_iCurPage;
	if ( m_iCurPage >= m_nPages) {
		m_iCurPage = m_nPages-1;
	}

	m_pEdtPageIndex->SetInt(m_iCurPage + 1);
	GetDlgItem(IDC_BTN_FIRSTPAGE)->EnableWindow(TRUE);
	GetDlgItem(IDC_BTN_PREVPAGE)->EnableWindow(TRUE);
	GetDlgItem(IDC_BTN_NEXTPAGE)->EnableWindow(m_iCurPage != m_nPages - 1);
	GetDlgItem(IDC_BTN_LASTPAGE)->EnableWindow(m_iCurPage != m_nPages - 1);
	if (m_pTargetWnd) {
		m_pTargetWnd->SendMessage(WM_COMMAND, ID_CMD_CHANGEPAGE);
	}
}


void CAmdEdt_SelectPagePane::OnBnClickedBtnLast()
{
	m_iCurPage = m_nPages - 1;

	m_pEdtPageIndex->SetInt(m_iCurPage + 1);
	GetDlgItem(IDC_BTN_FIRSTPAGE)->EnableWindow(TRUE);
	GetDlgItem(IDC_BTN_PREVPAGE)->EnableWindow(TRUE);
	GetDlgItem(IDC_BTN_NEXTPAGE)->EnableWindow(FALSE);
	GetDlgItem(IDC_BTN_LASTPAGE)->EnableWindow(FALSE);

	if (m_pTargetWnd) {
		m_pTargetWnd->SendMessage(WM_COMMAND, ID_CMD_CHANGEPAGE);
	}
}


CAmdEdt_Edit::CAmdEdt_Edit()
{
	m_bUnderline = FALSE;
	m_bUnderLineFouseOnly = FALSE;
	m_clrN_Underline = m_clrHot_Underline = RGB(255, 255, 255);
	m_bHCenterText = FALSE;
	m_bVCenterText = FALSE;
	m_bSelfBorder = TRUE;
	m_bMutiLine = FALSE;
	m_clrNC = RGB(255, 255, 255);
	m_clrNC_Cold = RGB(255, 255, 255);
	m_bNCSet = FALSE;
	m_hBgBrush = NULL;
	m_clrBgBrush = CLR_INVALID;
	m_bBoundBox = FALSE;
	m_clrBound_N = m_clrBound_Hot = RGB(255, 255, 255);
	m_bHovering = FALSE;
	m_uStatus = 0;

	m_bUseDisBg = FALSE;
	m_clrDisBg = RGB(255, 255, 255);
}
CAmdEdt_Edit::~CAmdEdt_Edit()
{
	if (m_hBgBrush != NULL) {
		::DeleteObject(m_hBgBrush);
		m_hBgBrush = NULL;
	}
}
BEGIN_MESSAGE_MAP(CAmdEdt_Edit, CEdit)

	ON_WM_NCPAINT()
	ON_WM_PAINT()
	ON_WM_ERASEBKGND()
	ON_WM_CTLCOLOR_REFLECT()
	ON_WM_CHAR()
	ON_WM_KILLFOCUS()
	ON_WM_MOUSEMOVE()
	ON_MESSAGE(WM_MOUSELEAVE, OnMouseLeave)
	ON_MESSAGE(WM_MOUSEHOVER, OnMouseHover)

END_MESSAGE_MAP()
void CAmdEdt_Edit::OnMouseMove(UINT nFlags, CPoint point)
{
	CWnd::OnMouseMove(nFlags, point);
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
	if (!m_bHovering) {
		m_bHovering = TRUE;
		OnNcPaint();
		InvalidateParentFrame();
	}
}
LRESULT CAmdEdt_Edit::OnMouseLeave(WPARAM wParam, LPARAM lParam)
{
	m_uStatus &= (~CBS_OVER);
	m_uStatus &= (~CBS_TRACKING);
	if (m_bHovering) {
		m_bHovering = FALSE;
		OnNcPaint();
		InvalidateParentFrame();
	}
	return 0;
}
LRESULT CAmdEdt_Edit::OnMouseHover(WPARAM wParam, LPARAM lParam)
{
	
	CEdit::OnMouseLeave();
	return 0;
}
COLORREF CAmdEdt_Edit::GetBgColor()
{
	CSkinMgr* p = CSkinMgr::Get();
	if (!IsWindowEnabled()) {
		return m_bUseDisBg ? m_clrDisBg : p->m_clrDlgEditBgCold.ToCOLORREF();
	}
	if (GetStyle() & ES_READONLY) {
		return p->m_clrDlgEditBgReadonly.ToCOLORREF();
	}
	return m_bNCSet ? m_clrNC : p->m_clrDlgEditBg.ToCOLORREF();
}

COLORREF CAmdEdt_Edit::GetBorderColor()
{
	CSkinMgr* p = CSkinMgr::Get();
	if (!IsWindowEnabled()) {
		return p->m_clrDlgEditBorderCold.ToCOLORREF();
	}
	if (this == CWnd::GetFocus()) {
		return p->m_clrDlgEditBorderSel.ToCOLORREF();
	}
	if (m_bHovering) {
		return p->m_clrDlgEditBorderHov.ToCOLORREF();
	}
	return p->m_clrDlgEditBorderN.ToCOLORREF();
}

HBRUSH CAmdEdt_Edit::GetBgBrush()
{
	COLORREF clr = GetBgColor();
	if (m_hBgBrush == NULL || m_clrBgBrush != clr) {
		if (m_hBgBrush != NULL) {
			::DeleteObject(m_hBgBrush);
			m_hBgBrush = NULL;
		}
		m_hBgBrush = ::CreateSolidBrush(clr);
		m_clrBgBrush = clr;
	}
	return m_hBgBrush;
}

void CAmdEdt_Edit::InvalidateParentFrame()
{
	
	
	
	
	
	
	if (m_bSelfBorder) {
		return;
	}
	CWnd* pParent = GetParent();
	if (pParent == NULL || pParent->GetSafeHwnd() == NULL) {
		return;
	}
	
	
	CRect rcInner;
	GetWindowRect(&rcInner);
	CRect rcOuter = rcInner;
	rcOuter.InflateRect(4, 4);
	pParent->ScreenToClient(&rcInner);
	pParent->ScreenToClient(&rcOuter);
	const CRect rcRing[4] = {
		CRect(rcOuter.left,  rcOuter.top,    rcOuter.right, rcInner.top),
		CRect(rcOuter.left,  rcInner.bottom, rcOuter.right, rcOuter.bottom),
		CRect(rcOuter.left,  rcInner.top,    rcInner.left,  rcInner.bottom),
		CRect(rcInner.right, rcInner.top,    rcOuter.right, rcInner.bottom),
	};
	for (int i = 0; i < 4; i++) {
		if (!rcRing[i].IsRectEmpty()) {
			pParent->InvalidateRect(&rcRing[i], FALSE);
		}
	}
}

void CAmdEdt_Edit::OnNcPaint() {
	if (!m_bSelfBorder) {
		return;	
	}
	CWindowDC dc(this);
	CRect rect, rc;
	CDC* pDC;
	int  nSaveDC = 0;
	pDC = &dc;
	GetWindowRect(&rect);
	rect -= rect.TopLeft();
	rc = rect;
	rc.InflateRect(-GetSystemMetrics(SM_CXEDGE), -GetSystemMetrics(SM_CYEDGE));
	
	nSaveDC = pDC->SaveDC();
	pDC->ExcludeClipRect(&rc);
	
	pDC->FillSolidRect(&rect, m_bUnderline ? GetBgColor() : GetBorderColor());
	pDC->RestoreDC(nSaveDC);
	





	BOOL bFocus = this == CWnd::GetFocus();
	if (m_bUnderline) {
		if (m_bUnderLineFouseOnly) {
			if (bFocus) {
				CPen pen;
				pen.CreatePen(PS_SOLID, 1, bFocus ? RGB(148, 64, 255) : RGB(125, 125, 125));
				CPen* pOldPen = pDC->SelectObject(&pen);
				pDC->MoveTo(rect.left, rect.bottom - 1);
				pDC->LineTo(rect.right, rect.bottom - 1);
				pDC->SelectObject(pOldPen);
				pen.DeleteObject();
			}
		}
		else {
			CPen pen;
			pen.CreatePen(PS_SOLID, 1, bFocus ? RGB(148, 64, 255) : RGB(125, 125, 125));
			CPen* pOldPen = pDC->SelectObject(&pen);
			pDC->MoveTo(rect.left, rect.bottom - 1);
			pDC->LineTo(rect.right, rect.bottom - 1);
			pDC->SelectObject(pOldPen);
			pen.DeleteObject();
		}
	}
	

















}
void CAmdEdt_Edit::OnChar(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	CEdit::OnChar(nChar, nRepCnt, nFlags);
	if (nChar == VK_BACK || nChar == VK_DELETE) {
		CString csTitle;
		GetWindowText(csTitle);
		csTitle.Trim();
		if (csTitle.IsEmpty()) {
			this->Invalidate();
			OnNcPaint();
		}
	}

}

void CAmdEdt_Edit::PreSubclassWindow()
{
	CEdit::PreSubclassWindow();



	
}
BOOL CAmdEdt_Edit::PreTranslateMessage(MSG* pMsg)
{
	if(pMsg->wParam == VK_RETURN) {
		







	
	}
	if ((pMsg->message == WM_CHAR) && (pMsg->wParam == VK_RETURN)) {
	
	}
	return CEdit::PreTranslateMessage(pMsg);
}
void CAmdEdt_Edit::OnKillFocus(CWnd* pNewWnd)
{
	CEdit::OnKillFocus(pNewWnd);
	OnNcPaint();
	InvalidateParentFrame();
	Invalidate();	
}
void CAmdEdt_Edit::OnSetFocus(CWnd* pOldWnd)
{
	CEdit::OnSetFocus(pOldWnd);
	CString csTitle;
	GetWindowText(csTitle);
	csTitle.Trim();
	if (0 == csTitle.Compare(m_csTip)) {
		SetSel(0);
	}
	OnNcPaint();
	InvalidateParentFrame();
	Invalidate();	

}
HBRUSH CAmdEdt_Edit::CtlColor(CDC* pDC, UINT nCtlColor)
{
	BOOL bEnable = IsWindowEnabled();
	CSkinMgr* p = CSkinMgr::Get();
	pDC->SetBkColor(GetBgColor());
	pDC->SetBkMode(TRANSPARENT);
	pDC->SetTextColor((bEnable ? p->m_clrDlgEditText : p->m_clrDlgEditTextCold).ToCOLORREF());
	return GetBgBrush();
}
BOOL CAmdEdt_Edit::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;
}
void CAmdEdt_Edit::OnPaint()
{

	CString csTitle;
	GetWindowText(csTitle);
	csTitle.Trim(L" ");
	if (csTitle.IsEmpty()) {
		csTitle = m_csTip;
	}
	CRect rcClient;
	this->GetClientRect(rcClient);
	if (!IsWindowEnabled()) {
		CPaintDC dc(this);
		COLORREF clrBg = m_bUseDisBg ? m_clrDisBg : GetBgColor();
		dc.FillSolidRect(rcClient, clrBg);
		CFont* pFont = this->GetFont();
		dc.SelectObject(pFont);
		dc.SetTextColor(CSkinMgr::Get()->m_clrDlgEditTextCold.ToCOLORREF());
		
		int nFlags = DT_LEFT | DT_VCENTER;
		if (0 == (GetStyle() & ES_MULTILINE)) {
			nFlags |= DT_SINGLELINE;
		}
		dc.DrawText(csTitle, rcClient, nFlags);
		return;
	}

	int nBorder = m_bSelfBorder ? ::GetSystemMetrics(SM_CYEDGE) : 0;
	if (0 == csTitle.Compare(m_csTip)) {
		
		
		
		if (GetFocus() == this) {
			CEdit::OnPaint();
			return;
		}
		CPaintDC dc(this);
		dc.SetTextColor(CSkinMgr::Get()->m_clrDlgEditTextMuted.ToCOLORREF());

		CFont* pFont = this->GetFont();
		dc.SelectObject(pFont);
		dc.FillSolidRect(rcClient, GetBgColor());
		
		const BOOL bMulti = (GetStyle() & ES_MULTILINE) != 0;
		const BOOL bVCenter = m_bVCenterText || !bMulti;
		CRect rcText = rcClient;
		rcText.left = nBorder;
		if (!bVCenter) {
			rcText.OffsetRect(0, -4);
			rcText.top = nBorder;
		}
		int nFlags = m_bHCenterText ? DT_CENTER : DT_LEFT;
		if (bVCenter) {
			nFlags |= DT_VCENTER | DT_SINGLELINE;
		}
		else {
			nFlags |= DT_SINGLELINE;
		}
		dc.DrawText(csTitle, rcText, nFlags);
	}
	else if(m_bHCenterText|| m_bVCenterText){
		
		CPaintDC dc(this);
		dc.SetTextColor(CSkinMgr::Get()->m_clrDlgEditText.ToCOLORREF());

		CFont* pFont = this->GetFont();
		dc.SelectObject(pFont);
		dc.FillSolidRect(rcClient, GetBgColor());
		
		
		const BOOL bMulti = (GetStyle() & ES_MULTILINE) != 0;
		const BOOL bVCenter = m_bVCenterText || !bMulti;
		CRect rcText = rcClient;
		rcText.left = nBorder;
		if (!bVCenter) {
			rcText.OffsetRect(0, -4);
			rcText.top = nBorder;
		}
		int nFlags = m_bHCenterText ? DT_CENTER : DT_LEFT;
		if (bVCenter) {
			nFlags |= DT_VCENTER | DT_SINGLELINE;
		}
		else {
			nFlags |= DT_SINGLELINE;
		}
		dc.DrawText(csTitle, rcText, nFlags);
		
	}
	else {
		CEdit::OnPaint();
	}
}



CMaskWnd::CMaskWnd() {

}

CMaskWnd::~CMaskWnd()
{

}

BEGIN_MESSAGE_MAP(CMaskWnd, CWnd)
	ON_WM_PAINT()
	ON_WM_CREATE()
END_MESSAGE_MAP()

int CMaskWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	








	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	
	return 0;
}

BOOL CMaskWnd::PreCreateWindow(CREATESTRUCT& cs)
{
	CWnd::PreCreateWindow(cs);
	
	return TRUE;
}

void CMaskWnd::OnPaint()
{
	CPaintDC dc(this);
	CRect rcClient;
	GetClientRect(&rcClient);
	
	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(&dc, rcClient.Width(), rcClient.Height());
	memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);
	memDC.FillSolidRect(&rcClient, RGB(0, 0, 0));
	BLENDFUNCTION bf;
	bf.BlendOp = AC_SRC_OVER;
	bf.BlendFlags = 0;
	bf.AlphaFormat = 0;
	bf.SourceConstantAlpha = 100;
	dc.AlphaBlend(0, 0, rcClient.Width(), rcClient.Height(),
		&memDC, 0, 0, rcClient.Width(), rcClient.Height(), bf);
	memBmp.DeleteObject();
	memDC.DeleteDC();
}



CAlphaPromptWnd::CAlphaPromptWnd(CString csTip) {
	m_csTip = csTip;
}

CAlphaPromptWnd::~CAlphaPromptWnd()
{
	if (m_Rgn.GetSafeHandle()) {
		m_Rgn.DeleteObject();
	}
}

BEGIN_MESSAGE_MAP(CAlphaPromptWnd, CWnd)
	ON_WM_PAINT()
	ON_WM_CREATE()
	ON_WM_TIMER()
	ON_WM_SIZE()
END_MESSAGE_MAP()

int CAlphaPromptWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	








	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;


	return 0;
}
void CAlphaPromptWnd::Show(UINT uMissSec) {
	this->ShowWindow(SW_SHOW);
	this->SetTimer(1, uMissSec, NULL);
}
void CAlphaPromptWnd::OnTimer(UINT_PTR nIDEvent) {
	if (1 == nIDEvent) {
		KillTimer(1);
		this->ShowWindow(SW_HIDE);
	}
}
void CAlphaPromptWnd::OnSize(UINT nType, int cx, int cy) {
	CWnd::OnSize(nType, cx, cy);
	if (!m_Rgn.GetSafeHandle()) {
		CRect rcInner;
		GetClientRect(&rcInner);
		m_Rgn.CreateRoundRectRgn(rcInner.left, rcInner.top, rcInner.right, rcInner.bottom, 6, 6);
		this->SetWindowRgn(m_Rgn, TRUE);
	}
}

void CAlphaPromptWnd::OnPaint()
{
	CPaintDC dc(this);
	CRect rcClient;
	GetClientRect(&rcClient);
	
	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(&dc, rcClient.Width(), rcClient.Height());
	memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);
	memDC.FillSolidRect(&rcClient, CSkinMgr::Get()->m_clrTabHov.ToCOLORREF());
	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	RectF rf; rf.X = rcClient.left; rf.Width = rcClient.Width(); rf.Y = rcClient.top; rf.Height = rcClient.Height();
	CSkinMgr::DrawText(g, m_csTip, rf, TRUE, TRUE, TRUE, 
		CSkinMgr::Get()->m_clrTabTextNormal, CSkinMgr::Get()->m_csFontMain, 20 * 0.75f, FontStyleRegular);

	BLENDFUNCTION bf;
	bf.BlendOp = AC_SRC_OVER;
	bf.BlendFlags = 0;
	bf.AlphaFormat = 0;
	bf.SourceConstantAlpha = 180;
	dc.AlphaBlend(0, 0, rcClient.Width(), rcClient.Height(),
		&memDC, 0, 0, rcClient.Width(), rcClient.Height(), bf);
	memBmp.DeleteObject();
	memDC.DeleteDC();
}


BEGIN_MESSAGE_MAP(CStaticBtn, CStatic)
	
	ON_WM_PAINT()




	ON_WM_MOUSEMOVE()
	ON_WM_MOUSEWHEEL()
	ON_WM_ERASEBKGND()


	ON_MESSAGE(WM_MOUSELEAVE, OnMouseLeave)
	ON_MESSAGE(WM_MOUSEHOVER, OnMouseHover)
	
	ON_WM_SHOWWINDOW()
END_MESSAGE_MAP()
CStaticBtn::~CStaticBtn() {
	if (m_pImg) {
		m_pImg->Release();
	}
}
void CStaticBtn::SetBtnCheck(BOOL bCheck)
{
	if (m_bCheck == bCheck) {
		return;
	}
	m_bCheck = bCheck;
	Invalidate();
}

void CStaticBtn::SetImg(const CString& csIcon)
{
	m_pImg = _LoadBmp(csIcon, 0, 24, 24);
}
void CStaticBtn::OnPaint()
{
	CPaintDC dc(this);
	CRect rcClient;
	GetClientRect(&rcClient);
	
	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(&dc, rcClient.Width(), rcClient.Height());
	memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);
	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	CSkinMgr* pSkinMgr = CSkinMgr::Get();

	
	memDC.FillSolidRect(&rcClient, m_clrBK.ToCOLORREF());
	Color clrFg = m_bHover ? m_clrHov : m_clrN;
	if (m_bCheck) {
		clrFg = m_clrSel;
	}
	
	CSkinMgr::DrawRoundRect(g, rcClient, 6, 1, clrFg, TRUE, clrFg);


	
	int left = rcClient.left + pSkinMgr->m_nProtectPaneBtnMargin_H;
	if (m_pImg) {
		IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
		pWinDC->Attach(memDC.GetSafeHdc());
		int top = rcClient.top + (rcClient.Height() - m_pImg->GetHeight()) / 2;
		pWinDC->SetDIBits(m_pImg, left, top);
		pWinDC->Release();
		left += m_pImg->GetWidth();
		left += 2;
	}
	
	RectF rcInner; 
	rcInner.X = left;
	rcInner.Y = rcClient.top + pSkinMgr->m_nProtectPaneBtnMargin_V;
	rcInner.Width = rcClient.Width() - 2 * pSkinMgr->m_nProtectPaneBtnMargin_H;
	rcInner.Height = rcClient.Height() - 2 * pSkinMgr->m_nProtectPaneBtnMargin_V;
	BOOL bDescNull = m_csDesc.IsEmpty();
	if (bDescNull) {
		CSkinMgr::DrawText(g, m_csTitle, rcInner, FALSE, TRUE, TRUE,
			pSkinMgr->m_clrProtectPaneBtnTitleText, pSkinMgr->m_csFontMain, 
			pSkinMgr->m_fProtectPaneBtnTitleFontSize, FontStyleRegular);
	}
	else {
		int space = 4;
		int wT = 0, hT = 0;
		CSkinMgr::MeasureText2(g, m_csTitle,
			pSkinMgr->m_csFontMain, pSkinMgr->m_fProtectPaneBtnTitleFontSize, FontStyleRegular,
			rcInner.Width, wT, hT);
		int wDesc = 0, hDesc = 0;
		CSkinMgr::MeasureText2(g, m_csDesc,
			pSkinMgr->m_csFontMain, pSkinMgr->m_fProtectPaneBtnDescFontSize, FontStyleRegular,
			rcInner.Width, wDesc, hDesc);
		int top = rcInner.Y + (rcInner.Height - (hT + space + hDesc)) / 2.f + 0.5f;
		RectF rcT;
		rcT.X = rcInner.X;
		rcT.Y = top;
		rcT.Width = rcInner.Width; rcT.Height = hT;
		CSkinMgr::DrawText(g, m_csTitle, rcT, FALSE, TRUE, TRUE,
			pSkinMgr->m_clrProtectPaneBtnTitleText, pSkinMgr->m_csFontMain,
			pSkinMgr->m_fProtectPaneBtnTitleFontSize, FontStyleRegular);
		RectF rcDesc = rcT;
		rcDesc.Y = rcT.Y + hT + space;
		rcDesc.Height = rcInner.Height - (top + hT + space);
		CSkinMgr::DrawText(g, m_csDesc, rcDesc, FALSE, TRUE, TRUE,
			pSkinMgr->m_clrProtectPaneBtnDescText, pSkinMgr->m_csFontMain,
			pSkinMgr->m_fProtectPaneBtnDescFontSize, FontStyleRegular);

	}
	
	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);


	memBmp.DeleteObject();
	memDC.DeleteDC();
	
}
void CStaticBtn::OnMouseMove(UINT nFlags, CPoint point)
{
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
	if (!m_bHover) {
		m_bHover = TRUE;
		Invalidate();
	}
	CStatic::OnMouseMove(nFlags, point);
}
BOOL CStaticBtn::OnEraseBkgnd(CDC* pDC) {
	return TRUE;
}
LRESULT CStaticBtn::OnMouseLeave(WPARAM wParam, LPARAM lParam) {
	m_uStatus &= (~CBS_OVER);
	m_uStatus &= (~CBS_TRACKING);
	m_bHover = FALSE;
	Invalidate();
	return 0;
}
LRESULT CStaticBtn::OnMouseHover(WPARAM wParam, LPARAM lParam)
{
	m_uStatus |= CBS_OVER;
	
	return 0;
}





IMPLEMENT_DYNAMIC(CFilePathStatic, CStatic)

BEGIN_MESSAGE_MAP(CFilePathStatic, CStatic)
	ON_WM_PAINT()

	ON_WM_LBUTTONUP()
	ON_WM_LBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_WM_TIMER()
	ON_WM_DESTROY()
	ON_MESSAGE(WM_MOUSELEAVE, OnMouseLeave)
	ON_MESSAGE(WM_MOUSEHOVER, OnMouseHover)
	
	
END_MESSAGE_MAP()

static void _DrawRoundRect(Gdiplus::Graphics&  g, const CRect& rc, Color clrBorder)
{
	Rect rect(rc.left, rc.top, rc.Width(), rc.Height());
	int cRadius = 5;  

	
	GraphicsPath myPath;
	CRect rcBound = rc;
	

	Pen pen(clrBorder, 1.f);
	GraphicsPath path;
	path.AddArc(rcBound.left - rcBound.Height() / 4, rcBound.top, rcBound.Height(), rcBound.Height(), 90, 180);
	g.DrawPath(&pen, &path);
	GraphicsPath path_top;
	path_top.AddLine(rcBound.left + rcBound.Height() / 4, rcBound.top, rcBound.right, rcBound.top);
	g.DrawPath(&pen, &path_top);
	GraphicsPath path_right;
	path_right.AddArc(rcBound.right - rcBound.Height() / 2, rcBound.top, rcBound.Height(), rcBound.Height(), 270, 180);
	g.DrawPath(&pen, &path_right);

	GraphicsPath path_bottom;
	path_bottom.AddLine(rcBound.right, rcBound.bottom, rcBound.left + rcBound.Height() / 4, rcBound.bottom);
	g.DrawPath(&pen, &path_bottom);

}

static CString _GetShortPath(CString csPath, CDC* pDC, const CRect& rect)
{
	CRect rcCalc;
	pDC->DrawText(csPath, rcCalc, DT_CALCRECT);
	if (rcCalc.Width() <= rect.Width()) {
		return csPath;
	}
	int nPos = csPath.ReverseFind(L'\\');
	if (nPos <= 0) {
		return csPath;
	}
	CString csTitle = csPath.Right(csPath.GetLength() - nPos - 1);
	CString csTemp = csPath;
	while (1) {
		CString csLeft = csTemp.Left(nPos);

		int nPos2 = csLeft.ReverseFind(L'\\');
		if (nPos2 <= 0) {
			csLeft += L"...";
			CString csShort = csLeft + csTitle;
			return csShort;
		}
		int nM = nPos - nPos2;
		if (nM > 3) {
			nM = 3;
		}


		csLeft = csLeft.Left(nPos2 + nM + 1);
		csTemp = csLeft;
		nPos = nPos2;

		csLeft += L"...";
		CString csShort = csLeft + csTitle;
		CRect rcCalc2;
		pDC->DrawText(csShort, rcCalc2, DT_CALCRECT);
		if (rcCalc2.Width() <= rect.Width()) {
			return csShort;
		}
	}
	return csPath;
}
void CFilePathStatic::OnPaint()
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
	memDC.FillSolidRect(rcClient.left, rcClient.top, rcClient.Width(), rcClient.Height(), m_clrBg);

	BOOL bSel = (m_uStatus & CBS_SELECTED) == CBS_SELECTED;
	BOOL bHilight = (m_uStatus & CBS_OVER) == CBS_OVER;
	CFont* pOldFont = this->GetFont();
	LOGFONT lfFont;
	pOldFont->GetLogFont(&lfFont);
	
	
	lfFont.lfUnderline = bHilight;
	CFont font;
	font.CreateFontIndirect(&lfFont);
	memDC.SelectObject(&font);
	CString csTitle;
	this->GetWindowText(csTitle);
	if (!csTitle.IsEmpty()) {
		memDC.SetTextColor(RGB(0, 0, 250));
	
	
		memDC.DrawText(csTitle, rcClient, DT_LEFT | DT_VCENTER | DT_PATH_ELLIPSIS | DT_SINGLELINE);
	}

	memDC.SelectObject(pOldFont);
	font.DeleteObject();

	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	if (pOldBmp) {
		memDC.SelectObject(pOldBmp);
	}
	memBmp.DeleteObject();
	memDC.DeleteDC();
}
void CFilePathStatic::OnLButtonUp(UINT nFlags, CPoint point)
{
	
	CStatic::OnLButtonUp(nFlags, point);
}
void CFilePathStatic::OnLButtonDown(UINT nFlags, CPoint point)
{
	
	CStatic::OnLButtonDown(nFlags, point);
}
void CFilePathStatic::OnMouseMove(UINT nFlags, CPoint point)
{
	CStatic::OnMouseMove(nFlags, point);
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

LRESULT CFilePathStatic::OnMouseLeave(WPARAM wParam, LPARAM lParam)
{
	m_uStatus &= (~CBS_OVER);
	m_uStatus &= (~CBS_TRACKING);
	this->Invalidate();
	return 0;
}
LRESULT CFilePathStatic::OnMouseHover(WPARAM wParam, LPARAM lParam)
{
	if ((m_uStatus & CBS_OVER) == CBS_OVER) {
		return 0;
	}
	m_uStatus |= CBS_OVER;
	CWnd::OnMouseHover(wParam, lParam);
	
	this->Invalidate();
	return 0;
}

void CFilePathStatic::OnDestroy()
{
	CStatic::OnDestroy();
}





CImgBtn::CImgBtn()
{
	m_pBmpN = NULL;
	m_pBmpHov = NULL;
	m_pBmpSel = NULL;
	m_nStates = 0;
	m_clrBg = RGB(255, 255, 255);
	m_bShow = false;
}
CImgBtn::~CImgBtn() {

}

void CImgBtn::SetRect(const CRect& rc) {
	m_rect = rc;
}
BOOL CImgBtn::IsPtInBtn(const CPoint& pt) {
	return m_rect.PtInRect(pt);
}
void CImgBtn::SetState(int nState) {
	if (m_nStates == nState) {
		return;
	}
	m_nStates = nState;
}

void CImgBtn::Draw(CDC* pDC) {
	if (!m_bShow) {
		return;
	}
	IPDF_DIBitmap* pBmp = m_pBmpN;
	if (m_nStates == 1) {
		pBmp = m_pBmpHov;
	}
	else if (m_nStates == 2) {
		pBmp = m_pBmpSel;
	}
	else if (m_nStates == 3) {
		pBmp = m_pBmpSelHov;
	}
	if (pBmp) {
		pDC->FillSolidRect(&m_rect, m_clrBg);
		IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
		if (pWinDC) {
			pWinDC->Attach(pDC->GetSafeHdc());
			int left = m_rect.left + (m_rect.Width() - pBmp->GetWidth()) / 2;
			int top = m_rect.top + (m_rect.Height() - pBmp->GetHeight()) / 2;
			pWinDC->SetDIBits(pBmp, left, top);
			pWinDC->Release();
		}
	}
}



BEGIN_MESSAGE_MAP(CAmdEdt_RotateProgress, CStatic)
	ON_WM_PAINT()

	ON_WM_DESTROY()
	
	
END_MESSAGE_MAP()


void CAmdEdt_RotateProgress::OnPaint()
{
	CPaintDC dc(this);
	CRect rcClient;
	GetClientRect(rcClient);
	
	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(&dc, rcClient.Width(), rcClient.Height());
	memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);


	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);

	CSkinMgr::FilleRect(g, rcClient, CSkinMgr::Get()->m_clrDlgBg);
	int nWidth = rcClient.Width();
	int nHeight = rcClient.Height();
	int nCenterX = nWidth / 2;
	int nCenterY = nHeight / 2;
	
	int nDiameter = min(nWidth, nHeight) - m_nCircleWidth * 2;
	int nRadius = nDiameter / 2;
	
	Pen penBg(m_clrBg, m_nCircleWidth); 
	
	penBg.SetLineCap(LineCapRound, LineCapRound, DashCapRound);
	
	g.DrawArc(&penBg,
		nCenterX - nRadius, nCenterY - nRadius, 
		nDiameter, nDiameter,                   
		-90, 360);                              

	
	if (m_nProgress > 0)
	{
		Pen penProgress(m_clrProgress, m_nCircleWidth);
		penProgress.SetLineCap(LineCapRound, LineCapRound, DashCapRound);
		
		float fSweepAngle = (float)m_nProgress * 3.6f;
		g.DrawArc(&penProgress,
			nCenterX - nRadius, nCenterY - nRadius,
			nDiameter, nDiameter,
			-90, fSweepAngle); 
	}

	
	WCHAR szText[16] = { 0 };
	swprintf_s(szText, L"%d%%", m_nProgress); 

	
	StringFormat strFormat;
	strFormat.SetAlignment(StringAlignmentCenter);    
	strFormat.SetLineAlignment(StringAlignmentCenter); 

	
	g.SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAlias);
	g.SetTextRenderingHint(TextRenderingHintClearTypeGridFit);
	SolidBrush brushText(m_clrText);
	Gdiplus::Font f(CSkinMgr::Get()->m_csFontMain, 26, FontStyleBold, UnitPixel);
	g.DrawString(szText, -1, &f,
		PointF((REAL)nCenterX, (REAL)nCenterY), 
		&strFormat, &brushText);

	
	
	
	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);

	memBmp.DeleteObject();
	memDC.DeleteDC();
}

void CAmdEdt_RotateProgress::OnDestroy()
{

	CStatic::OnDestroy();
}

void CAmdEdt_RotateProgress::SetProgress(int nPos) {
	m_nProgress = max(0, min(nPos, 100));
	Invalidate();
	UpdateWindow();
}


CAccountStatic::CAccountStatic()
{
	m_uStatus = 0;
	m_clrBgNormal = RGB(255, 255, 255);
	m_clrBgOver = RGB(255, 255, 255);
	m_clrBgDisable = 0;
	

	m_fontTitle.CreateFont(28, 0, 0, 0, FW_BOLD, FALSE, FALSE, 0,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, FONT_MAIN_USED);

	m_fontDesc.CreateFont(22, 0, 0, 0, FW_BOLD, FALSE, FALSE, 0,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, FONT_MAIN_USED);

	m_bLinkStyle = TRUE;
}
CAccountStatic::~CAccountStatic()
{
	m_fontTitle.DeleteObject();
	m_fontDesc.DeleteObject();
}
void CAccountStatic::SetContents(IPDF_DIBitmap* pIcon, IPDF_DIBitmap* pArrowBmp, CString csTitle, CString csDesc)
{
	m_pIcon = pIcon;
	m_pArrowBmp = pArrowBmp;
	m_csTitle = csTitle;
	m_csDesc = csDesc;
}
BEGIN_MESSAGE_MAP(CAccountStatic, CButton)
	ON_WM_PAINT()
	ON_WM_MOUSEMOVE()
	ON_MESSAGE(WM_MOUSELEAVE, OnMouseLeave)
	ON_MESSAGE(WM_MOUSEHOVER, OnMouseHover)
END_MESSAGE_MAP()
void CAccountStatic::OnPaint()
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

	BOOL bEnable = IsWindowEnabled();
	
	BOOL bOver = FALSE;
	CBrush* pOldBrush, bkbs;
	if (bEnable)
	{
		if (m_uStatus & CBS_OVER) {
			bkbs.CreateSolidBrush(m_clrBgOver);
			bOver = TRUE;
		}
		else
		{
			bkbs.CreateSolidBrush(m_clrBgNormal);
		}
	}
	else {
		bkbs.CreateSolidBrush(m_clrBgDisable);
	}

	pOldBrush = memDC.SelectObject(&bkbs);
	memDC.FillRect(&rcClient, &bkbs);
	bkbs.DeleteObject();
	memDC.SelectObject(pOldBrush);






	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	pWinDC->Attach(memDC.GetSafeHdc());
	CRect rcIcon = rcClient;
	if (m_pIcon) {
		rcIcon.right = rcIcon.left + m_pIcon->GetWidth();
		rcIcon.bottom = rcIcon.top + m_pIcon->GetHeight();
		rcIcon.OffsetRect(10, 0);
		int left = rcIcon.left;
		int top = rcClient.top + (rcClient.Height() - rcIcon.Height()) / 2;
		pWinDC->SetDIBits(m_pIcon, left, top);
	}
	if (m_pArrowBmp && m_bLinkStyle) {
		CRect rc = rcClient;
		rc.right -= 8;
		rc.left = rc.right - m_pArrowBmp->GetWidth();
		rc.top = rcClient.top + (rcClient.Height() - m_pArrowBmp->GetHeight()) / 2;
		
		pWinDC->SetDIBits(m_pArrowBmp, rc.left, rc.top);
	}
	pWinDC->Release();

	CFont* pOldFont = memDC.SelectObject(&m_fontTitle);
	CRect rcCalc;
	memDC.DrawText(m_csTitle, &rcCalc, DT_CALCRECT);
	COLORREF clrText = memDC.SetTextColor(RGB(51, 51, 51));
	memDC.SelectObject(&m_fontDesc);
	CRect rcCalc2;
	memDC.DrawText(m_csDesc, &rcCalc2, DT_CALCRECT);
	int nTextH = rcCalc.Height() + 6 + rcCalc2.Height();
	int top = rcClient.top + (rcClient.Height() - nTextH) / 2;
	int left = rcIcon.right + 12;
	CRect rcTitle(left, top, left + rcCalc.Width(), top + rcCalc.Height());
	memDC.SelectObject(&m_fontTitle);
	memDC.DrawText(m_csTitle, &rcTitle, DT_LEFT | DT_SINGLELINE);
	top = rcTitle.bottom;
	top += 6;
	CRect rcDesc(left, top, left + rcCalc2.Width(), top + rcCalc2.Height());
	memDC.SelectObject(&m_fontDesc);
	memDC.SetTextColor(RGB(153, 153, 153));
	memDC.DrawText(m_csDesc, &rcDesc, DT_LEFT | DT_SINGLELINE);

	memDC.SelectObject(pOldFont);
	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	if (pOldBmp) {
		memDC.SelectObject(pOldBmp);
	}
	memBmp.DeleteObject();
	memDC.DeleteDC();
}

BOOL CAccountStatic::PreTranslateMessage(MSG* pMsg)
{
	return CStatic::PreTranslateMessage(pMsg);
}
void CAccountStatic::PreSubclassWindow()
{
	CStatic::PreSubclassWindow();
	ModifyStyle(0, BS_OWNERDRAW);
}
void CAccountStatic::OnMouseMove(UINT nFlags, CPoint point)
{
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
LRESULT CAccountStatic::OnMouseLeave(WPARAM wParam, LPARAM lParam)
{
	m_uStatus &= (~CBS_OVER);
	m_uStatus &= (~CBS_TRACKING);
	InvalidateRect(NULL, FALSE);
	return 0;
}
LRESULT CAccountStatic::OnMouseHover(WPARAM wParam, LPARAM lParam)
{
	m_uStatus |= CBS_OVER;
	InvalidateRect(NULL);
	return 0;
}


BEGIN_MESSAGE_MAP(CAmdEdt_TipWnd, CWnd)
	ON_WM_PAINT()
	ON_WM_CREATE()
	ON_WM_DESTROY()

	ON_WM_TIMER()
END_MESSAGE_MAP()

void CAmdEdt_TipWnd::ShowTip(CPoint point, int nPosMode, int nTime) {
	CRect rcWin;
	GetWindowRect(&rcWin);
	this->GetParent()->ScreenToClient(&rcWin);
	int left = point.x;
	int top = point.y;
	if (nPosMode == 0) {
		top -= rcWin.Height() / 2;
	}
	else if (nPosMode == 1) {
		left -= rcWin.Width() / 2;
	}
	else if (nPosMode == 2) {
		left -= rcWin.Width();
		top -= rcWin.Height() / 2;
	}
	else if (nPosMode == 3) {
		left -= rcWin.Width() / 2;
		top -= rcWin.Height();
	}
	CRect rcNew(left, top, left + rcWin.Width(), top + rcWin.Height());
	MoveWindow(rcNew);
	ShowWindow(SW_SHOW);
	SetTimer(1, nTime, NULL);
}

int CAmdEdt_TipWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;
	m_fontTip.CreateFont(24, 0, 0, 0, FW_NORMAL, FALSE, FALSE, 0,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, FONT_MAIN_3);
	CDC* pDC = GetDC();
	CFont* pOldFont = pDC->SelectObject(&m_fontTip);
	CRect rcCalc;
	pDC->DrawText(m_csTip, &rcCalc, DT_CALCRECT);
	pDC->SelectObject(pOldFont);
	ReleaseDC(pDC);
	CRect rcWin;
	GetWindowRect(&rcWin);
	this->GetParent()->ScreenToClient(&rcWin);
	rcWin.right = rcWin.left + rcCalc.Width() + 8;
	rcWin.bottom = rcWin.top + rcCalc.Height() + 8;
	MoveWindow(rcWin);
	return 0;
}
void CAmdEdt_TipWnd::OnDestroy()
{
	m_fontTip.DeleteObject();
}
void CAmdEdt_TipWnd::OnPaint()
{
	CPaintDC dc(this);
	CRect rcClient;
	GetClientRect(rcClient);

	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(&dc, rcClient.Width(), rcClient.Height());
	memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);
	
	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	memDC.FillSolidRect(&rcClient, RGB(0,0,0));
	CFont* pOldFont = memDC.SelectObject(&m_fontTip);
	COLORREF clr = memDC.SetTextColor(RGB(255, 255, 255));
	memDC.DrawText(m_csTip, rcClient, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
	memDC.SetTextColor(clr);
	memDC.SelectObject(pOldFont);

	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);

	memBmp.DeleteObject();
	memDC.DeleteDC();
}
void CAmdEdt_TipWnd::OnTimer(UINT_PTR nIDEvent)
{
	ShowWindow(SW_HIDE);
	KillTimer(nIDEvent);
}




































