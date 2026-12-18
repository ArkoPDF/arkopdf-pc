
#pragma once
#include <afxwin.h>
#include "pdfprint.h"
class CPDE_PrinterStatic : public CStatic
{
	virtual ULONG GetGestureStatus(CPoint ptTouch) { return 0;}
public:
	CPDE_PrinterStatic();
	virtual ~CPDE_PrinterStatic();

public:
	
protected:
	
public:
	void	SetImage(int nID);

protected:
	
	afx_msg void OnPaint();
	

	DECLARE_MESSAGE_MAP()
private:
	CBitmap m_bitmap;
};
