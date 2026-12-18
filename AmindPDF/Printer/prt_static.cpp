#include "pch.h"
#include "pdfprint.h"
#include "prt_static.h"



CPDE_PrinterStatic::CPDE_PrinterStatic()
{
	
}

CPDE_PrinterStatic::~CPDE_PrinterStatic()
{
	
	if (m_bitmap.GetSafeHandle())
		m_bitmap.DeleteObject();
}



BEGIN_MESSAGE_MAP(CPDE_PrinterStatic, CStatic)
	
	ON_WM_PAINT()
	
END_MESSAGE_MAP()


void CPDE_PrinterStatic::OnPaint() 
{
	CPaintDC dc(this);
	CRect rect = CRect(0, 0, 0, 0);
	this->GetClientRect(rect);
	dc.SetBkMode(TRANSPARENT);

	CDC pDC;
	pDC.CreateCompatibleDC(&dc);
	CBitmap* pBitmap=pDC.SelectObject(&m_bitmap);
	dc.BitBlt(rect.left,rect.top,rect.Width(),rect.Height(),&pDC,0,0,SRCCOPY);
	pDC.SelectObject(pBitmap);
	pDC.DeleteDC();
}

void	CPDE_PrinterStatic::SetImage(int nID)
{
	m_bitmap.LoadBitmap(nID);

}