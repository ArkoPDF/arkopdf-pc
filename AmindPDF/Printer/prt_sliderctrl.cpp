
#include "pch.h"
#include "pdfprint.h"
#include "prt_sliderctrl.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif



CPDE_PrinterSilderCtrl::CPDE_PrinterSilderCtrl()
{ 
}

CPDE_PrinterSilderCtrl::~CPDE_PrinterSilderCtrl() 
{
}

BEGIN_MESSAGE_MAP(CPDE_PrinterSilderCtrl, CSliderCtrl)

	ON_NOTIFY_REFLECT(NM_CUSTOMDRAW, OnCustomdraw)
	ON_WM_ERASEBKGND()
	ON_WM_LBUTTONUP()
	ON_WM_KEYUP()
	ON_WM_LBUTTONDOWN()

END_MESSAGE_MAP()




void CPDE_PrinterSilderCtrl::OnCustomdraw(NMHDR* pNMHDR, LRESULT* pResult) 
{
	
	LPNMCUSTOMDRAW lpcd = (LPNMCUSTOMDRAW)pNMHDR; 
	CDC *pDC = CDC::FromHandle(lpcd->hdc); 
	switch(lpcd->dwDrawStage) 
	{ 
	case CDDS_PREPAINT: 
		*pResult = CDRF_NOTIFYITEMDRAW ; 
		break; 
		
	case CDDS_ITEMPREPAINT: 
		if (lpcd->dwItemSpec == TBCD_THUMB) 
		{ 
			*pResult = CDRF_DODEFAULT; 
			break; 
		} 
		if (lpcd->dwItemSpec == TBCD_CHANNEL) 
		{ 
			CClientDC clientDC(GetParent()); 
			CRect crect; 
			CRect wrect; 
			GetClientRect(crect); 
			GetWindowRect(wrect); 
			GetParent()->ScreenToClient(wrect); 
			if (m_dcBk.m_hDC == NULL) 
			{ 
				m_dcBk.CreateCompatibleDC(&clientDC); 
				m_bmpBk.CreateCompatibleBitmap(&clientDC, crect.Width(), crect.Height()); 
				m_bmpBkOld = m_dcBk.SelectObject(&m_bmpBk); 
				m_dcBk.BitBlt(0, 0, crect.Width(), crect.Height(), &clientDC, wrect.left, wrect.top, SRCCOPY); 
			} 
			
			
			
			CDC SaveCDC; 
			CBitmap SaveCBmp, maskBitmap; 
			
			COLORREF crOldBack = pDC->SetBkColor(RGB(0,0,0)); 
			COLORREF crOldText = pDC->SetTextColor(RGB(255,255,255)); 
			CDC maskDC; 
			int iWidth = crect.Width(); 
			int iHeight = crect.Height(); 
			SaveCDC.CreateCompatibleDC(pDC); 
			SaveCBmp.CreateCompatibleBitmap(&SaveCDC, iWidth, iHeight); 
			CBitmap* SaveCBmpOld = (CBitmap *)SaveCDC.SelectObject(SaveCBmp); 
			
			maskDC.CreateCompatibleDC(&SaveCDC); 
			
			maskBitmap.CreateBitmap(iWidth, iHeight, 1, 1, NULL); 
			
			CBitmap* OldmaskBitmap = maskDC.SelectObject(&maskBitmap); 
			
			SaveCDC.BitBlt(0, 0, iWidth, iHeight, pDC, crect.left, crect.top, SRCCOPY); 
			
			BitBlt(lpcd->hdc, 0, 0, iWidth, iHeight, m_dcBk.m_hDC, 0, 0, SRCCOPY); 
			
			maskDC.BitBlt(0, 0, iWidth, iHeight, &SaveCDC, 0, 0, SRCCOPY); 
			
			pDC->BitBlt(0, 0, iWidth, iHeight, &SaveCDC, 0, 0, SRCINVERT); 
			pDC->BitBlt(0, 0, iWidth, iHeight, &maskDC, 0, 0, SRCAND); 
			pDC->BitBlt(0, 0, iWidth, iHeight, &SaveCDC, 0, 0, SRCINVERT); 
			
			pDC->SetBkColor(crOldBack); 
			pDC->SetTextColor(crOldText); 
			DeleteObject(SelectObject(SaveCDC, SaveCBmpOld)); 
			DeleteDC(SaveCDC); 
			DeleteObject(maskDC.SelectObject(OldmaskBitmap)); 
			DeleteDC(maskDC); 
			SaveCBmp.DeleteObject();
			maskBitmap.DeleteObject();
			*pResult = 0; 
			break; 
		} 
	} 
	
}

BOOL CPDE_PrinterSilderCtrl::OnEraseBkgnd(CDC* pDC) 
{
	

	
	return FALSE;
}
void CPDE_PrinterSilderCtrl::OnLButtonDown(UINT nFlags, CPoint point)
{
	
	CSliderCtrl::OnLButtonDown(nFlags, point);
}
void CPDE_PrinterSilderCtrl::OnLButtonUp(UINT nFlags, CPoint point)
{
	
	::SendMessage( this->GetParent()->GetSafeHwnd(), USERMSG_PRINT_SLIDER_ONLBTNUP, 0, 0 ) ; 
	CSliderCtrl::OnLButtonUp(nFlags, point);
}

void CPDE_PrinterSilderCtrl::OnKeyUp(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	if ( nChar == VK_LEFT || nChar == VK_RIGHT || nChar == VK_UP || nChar == VK_DOWN ) 
	{ 
		::SendMessage( this->GetParent()->GetSafeHwnd(), USERMSG_PRINT_SLIDER_ONKEYUP, 0, 0 ) ; 
	} 
	CSliderCtrl::OnKeyUp(nChar,nRepCnt,nFlags);
}