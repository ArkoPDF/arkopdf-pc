#include "pch.h"
#include "sign_place_draw.h"
#include "../resource.h"
#include "../Amd_Language.h"

#define IDT_RECTANGLE                   32778
#define IDT_ELLIPSE                     32780
#define IDT_CIRCLE                      32781
#define IDT_PLINE                       32782
#define IDT_ARROW                       32783
#define IDT_LINE                        32784

#define MAXOFFSET 2 

COLORREF CDrawObject::GetPenColor()
{
	if (this)
	{
		return m_PenColor;
	}
	else
	{
		return 0;
	}
}

void CDrawObject::SetPenColor(COLORREF color)
{
	if (this){
		m_PenColor = color;
	}
}

CDrawLine::CDrawLine(COLORREF color, int width)
{
	m_x1 = m_y1 = m_x2 = m_y2 = 0;
	SetPenColor(color);
	SetPenWidth(width);
	m_nStyle = IDT_LINE;
}

void CDrawLine::NewPoint(long x, long y)
{
	m_x1 = m_x2 = x;
	m_y1 = m_y2 = y;
}

void CDrawLine::MoveAt(CDC *pDC, long x, long y)
{
	
	COLORREF XorColor = pDC->GetBkColor() ^ GetPenColor();
	CPen pen(GetPenType(), GetPenWidth(), XorColor), *oldpen;
	int oldmode = pDC->GetROP2();
	oldpen = pDC->SelectObject(&pen);
	pDC->SetROP2(R2_XORPEN);
	
	pDC->MoveTo(m_x1, m_y1);
	pDC->LineTo(m_x2, m_y2);

	m_x2 = x;
	m_y2 = y;

	pDC->MoveTo(m_x1, m_y1);
	pDC->LineTo(m_x2, m_y2);

	
	pDC->SelectObject(oldpen);
	pen.DeleteObject();
}

void CDrawLine::Draw(CDC* pDC)
{
	
	CPen pen(GetPenType(), GetPenWidth(), GetPenColor()), *oldpen;
	oldpen = pDC->SelectObject(&pen);
	
	pDC->MoveTo(m_x1, m_y1);
	pDC->LineTo(m_x2, m_y2);

	
	pDC->SelectObject(oldpen);
	pen.DeleteObject();
}





CDrawCurve::CDrawCurve(COLORREF color, int width)
{
	m_x = m_y = 0;
	SetPenColor(color);
	SetPenWidth(width);
	m_nStyle = IDT_LINE;
}

void CDrawCurve::NewPoint(long x, long y)
{
	m_x = x;
	m_y = y;
}

void CDrawCurve::MoveAt(CDC *pDC, long x, long y)
{
	
	CPen pen(GetPenType(), GetPenWidth(), GetPenColor()), *oldpen;
	oldpen = pDC->SelectObject(&pen);

	pDC->MoveTo(m_x, m_y);
	m_x = x;
	m_y = y;
	pDC->LineTo(x, y);

	
	pDC->SelectObject(oldpen);
	pen.DeleteObject();
}





CDrawSelect::CDrawSelect(COLORREF color)
{
	m_x1 = m_y1 = m_x2 = m_y2 = 0;
	SetPenColor(RGB(0, 0, 0));
	m_nStyle = IDT_RECTANGLE;
	maponmouse = false;
	copied = false;
	

}
bool CDrawSelect::isin(CPoint p)
{
	if ((p.x > m_x1) && (p.y > m_y1) && (p.x < m_x2) && (p.y < m_y2))
	{

		return true;
	}
	else
	{

		return false;
	}
}

void CDrawSelect::NewPoint(long x, long y)
{
	m_x1 = m_x2 = x;
	m_y1 = m_y2 = y;
}

void CDrawSelect::MoveAt(CDC *pDC, long x, long y)
{
	
	COLORREF CopyColor = GetPenColor();
	COLORREF XorColor = pDC->GetBkColor() ^ GetPenColor();
	CPen pen(GetPenType(), 1, XorColor), *oldpen;
	int oldmode = pDC->GetROP2();
	oldpen = pDC->SelectObject(&pen);
	pDC->SetROP2(R2_XORPEN);
	
	pDC->MoveTo(m_x1, m_y1);
	pDC->LineTo(m_x1, m_y2);
	pDC->LineTo(m_x2, m_y2);
	pDC->LineTo(m_x2, m_y1);
	pDC->LineTo(m_x1, m_y1);

	m_x2 = x;
	m_y2 = y;

	
	pDC->MoveTo(m_x1, m_y1);
	pDC->LineTo(m_x1, m_y2);
	pDC->LineTo(m_x2, m_y2);
	pDC->LineTo(m_x2, m_y1);
	pDC->LineTo(m_x1, m_y1);

	
	pDC->SetROP2(oldmode);
	pDC->SelectObject(oldpen);
	pen.DeleteObject();
}

void CDrawSelect::Clear(CDC * pDC)
{
	
	COLORREF XorColor = pDC->GetBkColor() ^ GetPenColor();
	CPen pen(GetPenType(), 1, XorColor), *oldpen;
	int oldmode = pDC->GetROP2();
	oldpen = pDC->SelectObject(&pen);
	pDC->SetROP2(R2_XORPEN);
	
	pDC->MoveTo(m_x1, m_y1);
	pDC->LineTo(m_x1, m_y2);
	pDC->LineTo(m_x2, m_y2);
	pDC->LineTo(m_x2, m_y1);
	pDC->LineTo(m_x1, m_y1);

	
	pDC->SetROP2(oldmode);
	pDC->SelectObject(oldpen);
	pen.DeleteObject();
}


CDrawRect::CDrawRect(COLORREF color, int width, bool fill)
{
	m_x1 = m_y1 = m_x2 = m_y2 = 0;
	SetPenColor(color);
	SetPenWidth(width);
	SetFill(fill);
	m_nStyle = IDT_RECTANGLE;
}
void CDrawRect::Draw(CDC* pDC)
{
	CPen pen(GetPenType(), GetPenWidth(), GetPenColor());
	int oldmode = pDC->GetROP2();

	CPen* oldpen = pDC->SelectObject(&pen);
	CBrush* oldbrush;
	CBrush  brush(GetPenColor());

	if (GetFill())
		oldbrush = (CBrush*)pDC->SelectObject(&brush);
	else
		oldbrush = (CBrush*)pDC->SelectStockObject(NULL_BRUSH);

	pDC->Rectangle(m_x1, m_y1, m_x2, m_y2);

	pDC->SetROP2(oldmode);
	pDC->SelectObject(oldpen);
	pDC->SelectObject(&oldbrush);
	pen.DeleteObject();
}


void CDrawRect::NewPoint(long x, long y)
{
	m_x1 = m_x2 = x;
	m_y1 = m_y2 = y;
}

void CDrawRect::MoveAt(CDC *pDC, long x, long y)
{
	if (!GetFill())
	{
		COLORREF XorColor = pDC->GetBkColor() ^ GetPenColor();
		CPen pen(GetPenType(), GetPenWidth(), XorColor);
		int oldmode = pDC->GetROP2();

		CPen* oldpen = pDC->SelectObject(&pen);
		CBrush* oldbrush = (CBrush*)pDC->SelectStockObject(NULL_BRUSH);

		pDC->SetROP2(R2_XORPEN);
		pDC->Rectangle(m_x1, m_y1, m_x2, m_y2);
		m_x2 = x;
		m_y2 = y;
		pDC->Rectangle(m_x1, m_y1, m_x2, m_y2);

		pDC->SetROP2(oldmode);
		pDC->SelectObject(oldpen);
		pen.DeleteObject();
	}
	else
	{
		COLORREF XorColor = pDC->GetBkColor() ^ GetPenColor();
		CPen pen(GetPenType(), GetPenWidth(), XorColor);
		int oldmode = pDC->GetROP2();

		CPen* oldpen = pDC->SelectObject(&pen);
		CBrush  brush(XorColor);
		CBrush* oldbrush = (CBrush*)pDC->SelectObject(brush);

		pDC->SetROP2(R2_XORPEN);
		pDC->Rectangle(m_x1, m_y1, m_x2, m_y2);

		m_x2 = x;
		m_y2 = y;
		pDC->Rectangle(m_x1, m_y1, m_x2, m_y2);
		pDC->SetROP2(oldmode);
		pDC->SelectObject(oldpen);
		pDC->SelectObject(&oldbrush);
		pen.DeleteObject();
	}
}

CDrawEllipse::CDrawEllipse(COLORREF color, int width, bool fill)
{
	m_x1 = m_y1 = m_x2 = m_y2 = 0;
	SetPenColor(color);
	SetPenWidth(width);
	SetFill(fill);
	m_nStyle = IDT_ELLIPSE;
}

void CDrawEllipse::NewPoint(long x, long y)
{
	m_x1 = m_x2 = x;
	m_y1 = m_y2 = y;
}

void CDrawEllipse::MoveAt(CDC *pDC, long x, long y)
{
	if (!GetFill())
	{
		COLORREF XorColor = pDC->GetBkColor() ^ GetPenColor();
		CPen pen(GetPenType(), GetPenWidth(), XorColor);
		int oldmode = pDC->GetROP2();

		CPen* oldpen = pDC->SelectObject(&pen);
		CBrush* oldbrush = (CBrush*)pDC->SelectStockObject(NULL_BRUSH);

		pDC->SetROP2(R2_XORPEN);
		pDC->Ellipse(m_x1, m_y1, m_x2, m_y2);
		m_x2 = x;
		m_y2 = y;

		
		pDC->Ellipse(m_x1, m_y1, m_x2, m_y2);
		pDC->SetROP2(oldmode);
		pDC->SelectObject(oldpen);
		pen.DeleteObject();
	}
	else
	{
		COLORREF XorColor = pDC->GetBkColor() ^ GetPenColor();
		CPen pen(GetPenType(), GetPenWidth(), XorColor);
		int oldmode = pDC->GetROP2();

		CPen* oldpen = pDC->SelectObject(&pen);
		CBrush  brush(XorColor);
		CBrush* oldbrush = (CBrush*)pDC->SelectObject(brush);
		pDC->SetROP2(R2_XORPEN);
		pDC->Ellipse(m_x1, m_y1, m_x2, m_y2);
		m_x2 = x;
		m_y2 = y;
		pDC->Ellipse(m_x1, m_y1, m_x2, m_y2);
		pDC->SetROP2(oldmode);
		pDC->SelectObject(oldpen);
		pDC->SelectObject(&oldbrush);
		pen.DeleteObject();
	}

}

void CDrawEllipse::Draw(CDC* pDC)
{
	CPen pen(GetPenType(), GetPenWidth(), GetPenColor());
	int oldmode = pDC->GetROP2();

	CPen* oldpen = pDC->SelectObject(&pen);
	CBrush* oldbrush;
	CBrush  brush(GetPenColor());
	if (GetFill())
		oldbrush = (CBrush*)pDC->SelectObject(&brush);
	else
		oldbrush = (CBrush*)pDC->SelectStockObject(NULL_BRUSH);

	pDC->Ellipse(m_x1, m_y1, m_x2, m_y2);

	pDC->SetROP2(oldmode);
	pDC->SelectObject(oldpen);
	pDC->SelectObject(&oldbrush);
	pen.DeleteObject();
}


CDrawCircle::CDrawCircle(COLORREF color, int width, bool fill)
{
	m_x1 = m_y1 = m_x2 = m_y2 = 0;
	SetPenColor(color);
	SetPenWidth(width);
	SetFill(fill);
	m_nStyle = IDT_CIRCLE;
}

void CDrawCircle::NewPoint(long x, long y)
{
	m_x1 = m_x2 = x;
	m_y1 = m_y2 = y;
}

void CDrawCircle::MoveAt(CDC *pDC, long x, long y)
{
	if (!GetFill())
	{
		COLORREF XorColor = pDC->GetBkColor() ^ GetPenColor();
		CPen pen(GetPenType(), GetPenWidth(), XorColor);
		int oldmode = pDC->GetROP2();

		CPen* oldpen = pDC->SelectObject(&pen);
		CBrush* oldbrush = (CBrush*)pDC->SelectStockObject(NULL_BRUSH);

		pDC->SetROP2(R2_XORPEN);
		pDC->Ellipse(m_x1, m_y1, m_x2, m_y2);
		long min = min(abs(x - m_x1), abs(y - m_y1));
		if (x < m_x1)
			m_x2 = m_x1 - min;
		else
			m_x2 = m_x1 + min;
		if (y < m_y1)
			m_y2 = m_y1 - min;
		else
			m_y2 = m_y1 + min;
		pDC->Ellipse(m_x1, m_y1, m_x2, m_y2);
		pDC->SetROP2(oldmode);
		pDC->SelectObject(oldpen);
		pen.DeleteObject();
	}
	else
	{
		COLORREF XorColor = pDC->GetBkColor() ^ GetPenColor();
		CPen pen(GetPenType(), GetPenWidth(), XorColor);
		int oldmode = pDC->GetROP2();

		CPen* oldpen = pDC->SelectObject(&pen);
		CBrush  brush(XorColor);
		CBrush* oldbrush = (CBrush*)pDC->SelectObject(brush);


		pDC->SetROP2(R2_XORPEN);
		pDC->Ellipse(m_x1, m_y1, m_x2, m_y2);
		long min = min(abs(x - m_x1), abs(y - m_y1));
		if (x < m_x1)
			m_x2 = m_x1 - min;
		else
			m_x2 = m_x1 + min;
		if (y < m_y1)
			m_y2 = m_y1 - min;
		else
			m_y2 = m_y1 + min;
		pDC->Ellipse(m_x1, m_y1, m_x2, m_y2);
		pDC->SetROP2(oldmode);
		pDC->SelectObject(oldpen);
		pDC->SelectObject(&oldbrush);
		pen.DeleteObject();
	}

}

void CDrawCircle::Draw(CDC* pDC)
{
	CPen pen(GetPenType(), GetPenWidth(), GetPenColor());
	int oldmode = pDC->GetROP2();

	CPen* oldpen = pDC->SelectObject(&pen);
	CBrush* oldbrush;
	CBrush  brush(GetPenColor());
	if (GetFill())
		oldbrush = (CBrush*)pDC->SelectObject(&brush);
	else
		oldbrush = (CBrush*)pDC->SelectStockObject(NULL_BRUSH);

	if (GetFill())
		oldbrush = (CBrush*)pDC->SelectObject(&brush);
	pDC->Ellipse(m_x1, m_y1, m_x2, m_y2);

	pDC->SetROP2(oldmode);
	pDC->SelectObject(oldpen);
	pDC->SelectObject(&oldbrush);
	pen.DeleteObject();
}


CDrawPoly::CDrawPoly(COLORREF color, int width)
{
	m_nNumber = 0;
	SetPenColor(color);
	SetPenWidth(width);
	m_nStyle = IDT_PLINE;
}

void CDrawPoly::NewPoint(long x, long y)
{
	m_nNumber = 1;
	m_arrPoints[0].x = x;
	m_arrPoints[0].y = y;
	m_oldx = x;
	m_oldy = y;
}

int CDrawPoly::AddPoint(long x, long y)
{
	if (m_nNumber < MAXPOINTS_LINE)
	{
		m_arrPoints[m_nNumber].x = x;
		m_arrPoints[m_nNumber].y = y;
		m_oldx = x;
		m_oldy = y;
		m_nNumber++;
	}

	if (m_nNumber != MAXPOINTS_LINE)
	{
		return m_nNumber + 1;
	}
	else
		return 0;
}

void CDrawPoly::MoveAt(CDC *pDC, long x, long y)
{
	COLORREF XorColor = pDC->GetBkColor() ^ GetPenColor();
	CPen pen(GetPenType(), GetPenWidth(), XorColor);
	int oldmode = pDC->GetROP2();
	CPen* oldpen = pDC->SelectObject(&pen);
	CBrush* oldbrush = (CBrush*)pDC->SelectStockObject(NULL_BRUSH);
	pDC->SetROP2(R2_XORPEN);
	pDC->MoveTo(m_arrPoints[m_nNumber - 1].x, m_arrPoints[m_nNumber - 1].y);
	pDC->LineTo(m_oldx, m_oldy);
	m_oldx = x;
	m_oldy = y;
	pDC->MoveTo(m_arrPoints[m_nNumber - 1].x, m_arrPoints[m_nNumber - 1].y);
	pDC->LineTo(m_oldx, m_oldy);

	
	pDC->SetROP2(oldmode);
	pDC->SelectObject(oldpen);
	pDC->SelectObject(oldbrush);
	pen.DeleteObject();
}

void CDrawPoly::EndPoint(CDC* pDC)
{
	CPen pen(GetPenType(), 1, GetPenColor());
	CPen* oldpen = pDC->SelectObject(&pen);
	pDC->MoveTo(m_arrPoints[m_nNumber - 1].x, m_arrPoints[m_nNumber - 1].y);
	pDC->LineTo(m_arrPoints[0].x, m_arrPoints[0].y);
	pDC->SelectObject(oldpen);
	pen.DeleteObject();
}

void CDrawSelect::Set(CDC *pDC, long x1, long y1, long width, long heighth)
{
	m_x1 = x1;
	m_y1 = y1;
	m_x2 = x1 + width;
	m_y2 = y1 + heighth;
	COLORREF CopyColor = GetPenColor();
	COLORREF XorColor = pDC->GetBkColor() ^ GetPenColor();
	CPen pen(GetPenType(), 1, XorColor), *oldpen;
	int oldmode = pDC->GetROP2();
	oldpen = pDC->SelectObject(&pen);
	pDC->SetROP2(R2_XORPEN);

	pDC->MoveTo(m_x1, m_y1);
	pDC->LineTo(m_x1, m_y2);
	pDC->LineTo(m_x2, m_y2);
	pDC->LineTo(m_x2, m_y1);
	pDC->LineTo(m_x1, m_y1);
	pDC->SetROP2(oldmode);
	pDC->SelectObject(oldpen);
	pen.DeleteObject();
}





IMPLEMENT_DYNCREATE(CDrawSignWnd, CView)

CDrawSignWnd::CDrawSignWnd()
{
	m_bDrawing = false;
	m_bDrawing = false;
	m_image.Create(0, 0, 0);
	m_arrObjects[OBJ_LINE] = new CDrawLine();
	m_arrObjects[OBJ_RECTANGLE] = new CDrawRect();
	m_arrObjects[OBJ_ELLIPSE] = new CDrawEllipse();
	m_arrObjects[OBJ_FREEHAND] = new CDrawCurve(RGB(0, 0, 0), 5);
}

CDrawSignWnd::~CDrawSignWnd()
{
	for (int i = 0; i < MAX_OBJECT; i++){
		delete m_arrObjects[i];
	}
	m_image.Destroy();
}


BEGIN_MESSAGE_MAP(CDrawSignWnd, CWnd)
	
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_WM_PAINT()
	
END_MESSAGE_MAP()




void CDrawSignWnd::OnPaint()
{
	CPaintDC dc(this);
	CRect rcClient;
	this->GetClientRect(rcClient);
	dc.FillSolidRect(&rcClient, RGB(255, 255, 255));
	
	if (!m_image.IsNull()){
		m_image.Draw(dc.GetSafeHdc(), CRect(&rcClient));
		m_image.GetBits();
	}
}




void CDrawSignWnd::OnLButtonDown(UINT nFlags, CPoint point)
{
	SetCapture();
	m_arrObjects[m_iObjType]->SetFill(TRUE);
	m_arrObjects[m_iObjType]->NewPoint(point.x, point.y);
	m_bDrawing = 1;

	CWnd::OnLButtonDown(nFlags, point);
}

void CDrawSignWnd::OnLButtonUp(UINT nFlags, CPoint point)
{
	CDC* pDC = GetDC();

	m_arrObjects[m_iObjType]->Draw(pDC);
	m_bDrawing = false;

	CRect rcClient;
	this->GetClientRect(rcClient);

	if (!m_image.IsNull())
		m_image.Destroy();
	m_image.Create(rcClient.Width()-2, rcClient.Height()-2, 24);
	CDC DC;
	DC.CreateCompatibleDC(pDC);
	DC.SelectObject(m_image);
	DC.BitBlt(0, 0, rcClient.Width()-2, rcClient.Height()-2, pDC, 1, 1, SRCCOPY);


	ReleaseDC(pDC);
	ReleaseCapture();
	CWnd::OnLButtonUp(nFlags, point);
}

void CDrawSignWnd::OnMouseMove(UINT nFlags, CPoint point)
{
	CDC* pDC = GetDC();
	if (m_bDrawing && ((nFlags & MK_LBUTTON) == MK_LBUTTON)){
		m_arrObjects[m_iObjType]->MoveAt(pDC, point.x, point.y);
	}
	ReleaseDC(pDC);

	CWnd::OnMouseMove(nFlags, point);
}


