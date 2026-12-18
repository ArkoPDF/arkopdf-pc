#pragma once
#include <afxcmn.h>

#define USERMSG_PRINT_SLIDER_ONLBTNUP	  (WM_USER+2)
#define USERMSG_PRINT_SLIDER_ONKEYDOWN  (WM_USER+3)
#define USERMSG_PRINT_SLIDER_ONKEYUP    (WM_USER+4)

class CPDE_PrinterSilderCtrl: public CSliderCtrl 
{
public : 
	CPDE_PrinterSilderCtrl() ; 
	virtual ~CPDE_PrinterSilderCtrl() ; 
	
protected:
	
	afx_msg void OnCustomdraw(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnKeyUp(UINT nChar, UINT nRepCnt, UINT nFlags);
	

	DECLARE_MESSAGE_MAP()
	
private:
	CDC			m_dcBk; 
	CBitmap		m_bmpBk; 
	CBitmap     *m_bmpBkOld; 
	
	CPen m_penThumb; 
	CPen m_penThumbLight; 
	CPen m_penThumbLighter; 
	CPen m_penThumbDark; 
	CPen m_penThumbDarker; 
	COLORREF m_crThumb; 
	COLORREF m_crThumbLight; 
	COLORREF m_crThumbLighter; 
	COLORREF m_crThumbDark; 
	COLORREF m_crThumbDarker; 
};
