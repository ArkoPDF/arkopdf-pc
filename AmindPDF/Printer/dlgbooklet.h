#pragma once
#include "../resource.h"
#include "pdfprint.h"
#include <afxwin.h>
#include <afxcmn.h>
#include "prt_uiwiget.h"


class CPDE_PrinterBookletDlg : public CDialogEx 
{
	virtual ULONG GetGestureStatus(CPoint ptTouch) { return 0;}
public:
	CPDE_PrinterBookletDlg(CWnd* pParent = NULL);   
	~CPDE_PrinterBookletDlg();

	
	enum { IDD = IDD_PRT_CHILD_BOOKLET };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    
	virtual BOOL OnInitDialog();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg void OnChangeBookletEditMargins();
	afx_msg void OnSelchangeComboBinding();
	afx_msg void OnSelchangeComboBookletSubset();
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
	afx_msg void OnDestroy();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnPaint();
	DECLARE_MESSAGE_MAP()

public:
	void InitBindling();
	void InitBookletSubset();
	void InitMargins();
	void SetEnableAllWindows(BOOL beEnable);
	void SetInitMargins(double dMargins){m_dInitMargins=dMargins;}
	void SetMarginsFocus();
	void SetParentWnd(CWnd* pParent){m_pParent = pParent;}

	
	void	SetBindlingDroppedWidth(CDC * screen_dc);
	void	SetBookletSubsetDroppedWidth(CDC * screen_dc);

	CString GetMarginText();
	double  GetMargin();
private:
	CComboBox	m_cobBookletSubset;
	CComboBox	m_cobBookletBlinding;
	CEdit			m_edtBookletMargins;
	double m_dEdtMargins;
	double m_dInitMargins;
	CFont m_fontStc;
private:

	CWnd* m_pParent;
	HBRUSH m_hBgBrush;
};
