#include "pch.h"
#include "rightpanelbtns.h"
#include "../AmindPDF.h"
#include "colorpanel.h"
#include <GdiPlus.h>
using namespace Gdiplus;

CAmdEdt_TextFormatBtn::CAmdEdt_TextFormatBtn()
{
	
}
CAmdEdt_TextFormatBtn::~CAmdEdt_TextFormatBtn()
{

}

void CAmdEdt_TextFormatBtn::DrawButton(Gdiplus::Graphics&  graphics, CDC* pDC, IPDF_WindowsDevice* pWinDC)
{
	CAmdEdt_TitleBtn::DrawButton(graphics, pDC, pWinDC);
}
void CAmdEdt_TextFormatBtn::CalcSize(int& width, int& height, BOOL bShowTilte)
{
	if (m_pBmp == NULL)
	{
		width = 0;
		height = 0;
		return;
	}

	width = m_pBmp->GetWidth() + 2 * m_nMarginH;
	height = m_pBmp->GetHeight() + 2 * 4;
}
void CAmdEdt_TextFormatBtn::LButtonDown(const CPoint& pt)
{
	if (!m_bVisible) {
		return;
	}

	CAmdEdt_TitleBtn::LButtonDown(pt);
}
void CAmdEdt_TextFormatBtn::LButtonUp(const CPoint& pt)
{
	if (!m_bVisible) {
		return;
	}

	CAmdEdt_TitleBtn::LButtonUp(pt);
}




CAmdEdt_TextFormatGroup::CAmdEdt_TextFormatGroup(CWnd* pParent, BOOL bVert) : CAmdEdt_ToolBtnGroup(pParent, bVert)
{
	m_bDrawBorder = TRUE;
	m_clrSelBK = RGB(255, 255, 255);
	m_clrHoverBK = RGB(255, 255, 255);
	m_clrNormalBK = RGB(255, 255, 255);
}
void CAmdEdt_TextFormatGroup::SetBkClr(COLORREF clrSelBk, COLORREF crlHoverBk, COLORREF clrNormalBK )
{
	m_clrSelBK = clrSelBk;
	m_clrHoverBK = crlHoverBk;
	m_clrNormalBK = clrNormalBK;
}


static void _FillBtnBK(CDC* pDC, const CRect& rcBtn, int nRoundCorner, COLORREF clrFill) {
	if (0 == nRoundCorner) {
		pDC->FillSolidRect(rcBtn, clrFill);
	}
	else if (1 == nRoundCorner) {
		CRect rcLeft = rcBtn;
		rcLeft.right = rcBtn.left + rcBtn.Width() / 2;
		CRect rcRight = rcBtn;
		rcRight.left = rcLeft.right-8;

		CRgn     rgnRound;                       
		CBrush   brFill;
		brFill.CreateSolidBrush(clrFill);
		rgnRound.CreateRoundRectRgn(rcLeft.left, rcLeft.top, rcLeft.right, rcLeft.bottom+1, 8, 8);  
		pDC->FillRgn(&rgnRound, &brFill);
		brFill.DeleteObject();
		rgnRound.DeleteObject();

		rcRight.right += 1;
		pDC->FillSolidRect(rcRight, clrFill);
		
	}
	else if (2 == nRoundCorner) {
		CRect rcLeft = rcBtn;
		rcLeft.right = rcBtn.left + rcBtn.Width() / 2;
		CRect rcRight = rcBtn;
		rcRight.left = rcLeft.right;

		CRgn     rgnRound;                       
		CBrush   brFill;
		brFill.CreateSolidBrush(clrFill);
		rgnRound.CreateRoundRectRgn(rcRight.left, rcRight.top, rcRight.right+1, rcRight.bottom+1, 8, 8);  
		pDC->FillRgn(&rgnRound, &brFill);
		brFill.DeleteObject();
		rgnRound.DeleteObject();

		rcLeft.right += 8;
		pDC->FillSolidRect(rcLeft, clrFill);


	}
	else if (3 == nRoundCorner) {
		CRgn     rgnRound;                       
		CBrush   brFill;
		brFill.CreateSolidBrush(clrFill);
		rgnRound.CreateRoundRectRgn(rcBtn.left, rcBtn.top, rcBtn.right+1, rcBtn.bottom, 8, 8);  
		pDC->FillRgn(&rgnRound, &brFill);
		brFill.DeleteObject();
		rgnRound.DeleteObject();

	}
}
static void _DrawRoundRect(Gdiplus::Graphics&  g, const CRect& rc, Color clrBorder, BOOL bFill = FALSE)
{
	Rect rect(rc.left, rc.top, rc.Width(), rc.Height());
	int cRadius = 5;  

	
	GraphicsPath myPath;
	myPath.StartFigure();

	myPath.AddArc(Rect(Point(rect.X, rect.Y), Size(2 * cRadius, 2 * cRadius)), 180, 90);
	myPath.AddLine(Point(rect.X + cRadius, rect.Y), Point(rect.X+rect.Width - cRadius, rect.Y));
	myPath.AddArc(Rect(Point(rect.X + rect.Width - 2 * cRadius, rect.Y), Size(2 * cRadius, 2 * cRadius)), 270, 90);
	myPath.AddLine(Point(rect.X + rect.Width, rect.Y + cRadius), Point(rect.X + rect.Width, rect.Y+rect.Height - cRadius));
	myPath.AddArc(Rect(Point(rect.X + rect.Width - 2 * cRadius, rect.Y + rect.Height - 2 * cRadius), Size(2 * cRadius, 2 * cRadius)), 0, 90);
	myPath.AddLine(Point(rect.X + rect.Width - cRadius, rect.Y + rect.Height), Point(rect.X + cRadius, rect.Y + rect.Height));
	myPath.AddArc(Rect(Point(rect.X, rect.Y + rect.Height - 2 * cRadius), Size(2 * cRadius, 2 * cRadius)), 90, 90);
	myPath.AddLine(Point(rect.X, rect.Y + rect.Height - cRadius), Point(rect.X, rect.Y + cRadius));
	myPath.CloseFigure();
	Pen pen(clrBorder, 1);
	g.DrawPath(&pen, &myPath);
	if (bFill) {
		SolidBrush br(clrBorder);
		g.FillPath(&br, &myPath);
	}
	
}
void CAmdEdt_TextFormatGroup::DrawBtns(Gdiplus::Graphics&  graphics, CDC* pDC, IPDF_WindowsDevice* pWinDC)
{
	int nBtns = m_arrBtns.GetSize();
	if (m_bDrawBorder) {
		
		
		CRect rcGroup = GetRect();
		rcGroup.InflateRect(1, 1);
		
		
		
		CRect rcBound = m_rect;
		rcBound.InflateRect(0, 1);
		rcBound.bottom -= 1;
		rcBound.left -= 1;
		Color clrBK;
		clrBK.SetFromCOLORREF(m_clrNormalBK);
		_DrawRoundRect(graphics, rcBound, clrBK, TRUE);

		CPen pen;
		pen.CreatePen(PS_SOLID, 2, RGB(228, 228, 228));
		CPen* pOldPen = pDC->SelectObject(&pen);
		CBrush* pOldBr = (CBrush*)pDC->SelectObject(GetStockObject(NULL_BRUSH));

		POINT pt;
		pt.x = 8; pt.y = 8;
		for (int i = 0; i < nBtns - 1; i++) {
			CAmdEdt_TextFormatBtn* pBtn = (CAmdEdt_TextFormatBtn*)m_arrBtns.GetAt(i);
			if (pBtn) {
				CRect rcBtn;
				pBtn->GetRect(rcBtn);
				pDC->MoveTo(rcBtn.right + 1, rcBtn.top + 1);
				pDC->LineTo(rcBtn.right + 1, rcBtn.bottom);
			}
		}
		pDC->SelectObject(pOldPen);
		pen.DeleteObject();
	}
	

	
	if (1 == nBtns) {
		
		CAmdEdt_TextFormatBtn* pBtn = (CAmdEdt_TextFormatBtn*)m_arrBtns.GetAt(0);
		if (pBtn->IsCheck() || pBtn->IsHovering()) {
			CRect rcBtn;
			pBtn->GetRect(rcBtn);
			COLORREF clrFill = pBtn->IsCheck() ? m_clrSelBK : (pBtn->IsHovering() ? m_clrHoverBK : m_clrNormalBK);
			_FillBtnBK(pDC, rcBtn, 3, clrFill);
		}
		
	}
	else {
		for (int i = 0; i < nBtns; i++) {
			CAmdEdt_TextFormatBtn* pBtn = (CAmdEdt_TextFormatBtn*)m_arrBtns.GetAt(i);
			if (pBtn->IsCheck() || pBtn->IsHovering()) {
				CRect rcBtn;
				pBtn->GetRect(rcBtn);
				COLORREF clrFill = pBtn->IsCheck() ? m_clrSelBK : (pBtn->IsHovering() ? m_clrHoverBK : m_clrNormalBK);
				int iRound = 0;
				if (i == 0) {
					iRound = 1;
				}
				else if (i == nBtns - 1) {
					iRound = 2;
				}
				_FillBtnBK(pDC, rcBtn, iRound , clrFill);
			}
		}
	}

	
	CAmdEdt_ToolBtnGroup::DrawBtns(graphics, pDC, pWinDC);
}



CAmdEdt_ColorSelBtn::CAmdEdt_ColorSelBtn()
{
	m_Clr = RGB(0, 0, 0);
	m_pCancelModeWnd = NULL;
}
CAmdEdt_ColorSelBtn::~CAmdEdt_ColorSelBtn()
{

}
static void _DrawClrArea(Gdiplus::Graphics&  graphics, const CRect& rcBtn, int size, BOOL bTrans, Color clrFill)
{
	
	CRect rcClr = rcBtn;
	rcClr.left = rcBtn.left + (rcBtn.Width() - size) / 2;
	rcClr.right = rcClr.left + size;
	rcClr.top = rcBtn.top + (rcBtn.Height() - size) / 2;
	rcClr.bottom = rcClr.top + size;
	Rect rc;
	rc.X = rcClr.left;
	rc.Y = rcClr.top;
	rc.Width = rcClr.Width();
	rc.Height = rcClr.Height();

	if (!bTrans) {
		SolidBrush br(clrFill);
		graphics.FillEllipse(&br, rc);
	}
	else {
		Pen pen(Color(255, 0, 0, 0));
		graphics.DrawEllipse(&pen, rc);
		GraphicsPath path;
		path.AddLine(rc.X, rc.Y+rc.Height, rc.X + rc.Width, rc.Y);
		graphics.DrawPath(&pen, &path);
	}
	
}
void CAmdEdt_ColorSelBtn::DrawButton(Gdiplus::Graphics&  graphics, CDC* pDC, IPDF_WindowsDevice* pWinDC)
{
	Color clrBorder = m_bHovering ? Color(255, 231, 235, 239) : Color(255, 238, 238, 238);

	_DrawRoundRect(graphics, m_rect, clrBorder, TRUE);

	CRect rcClr = m_rect;
	CRect rcDrop = GetDropBtnRect();
	rcClr.right = rcDrop.left - 1;
	
	Color clr;
	clr.SetFromCOLORREF(m_Clr);
	_DrawClrArea(graphics, rcClr, 24, m_bTrans, clr);
	
	
	
	GraphicsPath myPath;
	
	int xCenter = rcDrop.left + rcDrop.Width() / 2;
	int yCenter = rcDrop.top + rcDrop.Height() / 2;
	int left = xCenter - 4;
	int right = xCenter + 4;
	int top = yCenter - 2;
	int bottom = yCenter + 2;
	myPath.AddLine(Point(left, top), Point(xCenter, bottom));
	myPath.AddLine(Point(xCenter, bottom), Point(right, top));
	
	Pen pen(Color(255, 151, 151, 151), 2);
	graphics.DrawPath(&pen, &myPath);
}
void CAmdEdt_ColorSelBtn::CalcSize(int& width, int& height, BOOL bShowTilte)
{
	float xScale = 0;
	float yScale = 0;
	theApp.GetCurDPIScale(xScale, yScale);
	float scale = 1.0f;
	int size = 24*scale + 0.5f;
	int nMarginH = 10 * scale + 0.5f;
	int nMarginV = 4 * scale + 0.5f;
	width = 2 * nMarginH + size;
	height = 2 * nMarginV + size;

	
	int sizeDrop = 18 * scale + 0.5f;
	width += sizeDrop;

}
CRect CAmdEdt_ColorSelBtn::GetDropBtnRect()
{
	float xScale = 0;
	float yScale = 0;
	theApp.GetCurDPIScale(xScale, yScale);
	float scale = min(xScale, yScale);
	int sizeDrop = 20 * scale + 0.5f;
	CRect rcDrop = m_rect;
	rcDrop.left = rcDrop.right - sizeDrop;
	return rcDrop;
}
void CAmdEdt_ColorSelBtn::LButtonDown(const CPoint& pt)
{
	CAmdEdt_TitleBtn::LButtonDown(pt);
}
void CAmdEdt_ColorSelBtn::LButtonUp(const CPoint& pt)
{
	CRect rcDrop = GetDropBtnRect();
	if (rcDrop.PtInRect(pt)) {
		
		if (m_pCmdTargetWnd) {
			CRect rcBtn = m_rect;
			m_pCmdTargetWnd->ClientToScreen(rcBtn);
			CAmdEdt_ColorPanel panel(m_pCmdTargetWnd, rcBtn, TRUE);
			panel.m_pCancelModeWnd = m_pCancelModeWnd;
			if (IDOK == panel.DoModal()) {
				m_Clr = panel.m_color;
				m_bTransparent = panel.m_bTransparent;
				m_bPressed = TRUE;
			}
		}
	}
	else {
		




		
	}
	CAmdEdt_TitleBtn::LButtonUp(pt);
}





CAmdEdt_ColorBtn::CAmdEdt_ColorBtn()
{
	m_Clr = RGB(255, 255, 255);
	m_nInnerSize = 20;
	m_bFillState = FALSE;
	m_bTrans = FALSE;
}
CAmdEdt_ColorBtn::~CAmdEdt_ColorBtn()
{

}
void CAmdEdt_ColorBtn::DrawButton(Gdiplus::Graphics&  graphics, CDC* pDC, IPDF_WindowsDevice* pWinDC)
{
	CRect rcClr = m_rect;
	rcClr.DeflateRect(8, 8);
	Color clr;
	clr.SetFromCOLORREF(m_Clr);
	if (m_bCheck) {
		CRect rcBorder = m_rect;
		rcBorder.DeflateRect(8, 8);
		_DrawClrArea(graphics, rcBorder, m_nInnerSize+2, m_bTrans, Color(255, 255, 255, 255));

		_DrawClrArea(graphics, rcClr, m_nInnerSize, m_bTrans, clr);
		CRect rcInner = rcClr;
		rcInner.DeflateRect(4, 4);
		_DrawClrArea(graphics, rcInner, m_nInnerSize / 2, m_bTrans, Color(255, 255, 255, 255));
		return;
	
	}
	if (m_bFillState) {
		_DrawClrArea(graphics, rcClr, m_nInnerSize+2, m_bTrans, Color(255, 0, 0, 0));
	}
	
	_DrawClrArea(graphics, rcClr, m_nInnerSize, m_bTrans, clr);
	
	if (m_bHovering || m_bCheck) {
		CRect rcBorder = m_rect;
		rcBorder.DeflateRect(8, 8);
		_DrawClrArea(graphics, rcBorder, m_nInnerSize+2, m_bTrans, Color(255, 255, 255, 255));
		_DrawClrArea(graphics, rcClr, m_nInnerSize, m_bTrans, clr);
		CRect rcInner = rcClr;
		rcInner.DeflateRect(4, 4);
		_DrawClrArea(graphics, rcInner, m_nInnerSize/2, m_bTrans, Color(255, 255, 255, 255));
	
	
	}
	
}
void CAmdEdt_ColorBtn::CalcSize(int& width, int& height, BOOL bShowTilte)
{



	float scale = 1.0;
	int size = 28 * scale + 0.5f;
	int nMarginH = 2 * scale + 0.5f;
	int nMarginV = 2 * scale + 0.5f;
	width = 2 * nMarginH + size;
	height = 2 * nMarginV + size;
}



CAmdEdt_ImgEditBtn::CAmdEdt_ImgEditBtn()
{
	m_bRound = TRUE;
	m_bDrawBorder = TRUE;
}
CAmdEdt_ImgEditBtn::~CAmdEdt_ImgEditBtn()
{

}


void CAmdEdt_ImgEditBtn::DrawButton(Gdiplus::Graphics&  graphics, CDC* pDC, IPDF_WindowsDevice* pWinDC)
{
	if (m_bSep) {
		Gdiplus::Pen pen(Color(255, 125, 125, 125));
		int left = m_rect.left + (m_rect.Width()) / 2;
		graphics.DrawLine(&pen, left, m_rect.top, left, m_rect.bottom);
		return;
	}
	if (!m_bVisible) {
		return;
	}

	
	if (m_bHovering) {
		_FillBtnBK(pDC, m_rect, m_bRound ? 3 : 0, RGB(245, 245, 245));
	}
	
	IPDF_DIBitmap* pBmp = m_pBmp;
	if (pBmp == NULL) {
		pBmp = m_pBmp;
	}

	int nImgeAndTextSpace = 10;
	int nBmpWidth = pBmp->GetWidth();
	int nBmpHeight = pBmp->GetHeight();
	int TitleW = 0;
	int TitleH = 0;
	GetTextSize(TitleW, TitleH);
	
	int width = nBmpWidth + nImgeAndTextSpace + TitleW;
	int height = max(nBmpHeight, TitleH);
	int xStart = m_rect.left + (m_rect.Width() - width) / 2;
	int yOffset = (m_rect.Height() - height) / 2;
	if (yOffset < 0) {
		yOffset = 0;
	}
	int yStart = m_rect.top + yOffset;
	if (pBmp) {
		pWinDC->SetDIBits(pBmp, xStart, yStart);
		
	}


	if (!m_csText.IsEmpty()){
		
		
		CFont* pOldFont = pDC->SelectObject(m_pFont);
		
		

		int TitleW = 0;
		int TitleH = 0;
		GetTextSize(TitleW, TitleH);

		
		yStart = m_rect.top + (m_rect.Height() - TitleH) / 2;
		Color clr = m_clrText;
		int x = xStart + nBmpWidth + nImgeAndTextSpace;
		CRect rcDraw(x, yStart, x+ TitleW,  yStart + nBmpHeight);
		COLORREF clr_old = pDC->SetTextColor(m_clrText.ToCOLORREF());
		pDC->DrawText(m_csText, rcDraw, DT_LEFT | DT_SINGLELINE | DT_NOPREFIX | DT_NOCLIP);
		pDC->SetTextColor(clr_old);
		pDC->SelectObject(pOldFont);

		
		
		
	}
	if (m_bDrawBorder) {
		_DrawRoundRect(graphics, m_rect, Color(255, 151, 151, 151));
	}
	
}
