#pragma once
#include "../resource.h"
#include "prt_uiwiget.h"
#include "pdfprint.h"
#include <afxwin.h>
#include <afxcmn.h>
#include "../dlg_widgets.h"


class CPDE_PrinterMultipleDlg : public CDialogEx
{
	
public:
	CPDE_PrinterMultipleDlg(CWnd* pParent = NULL);   
	~CPDE_PrinterMultipleDlg();

	
	enum { IDD = IDD_PRT_CHILD_MULTIPLE };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    
	virtual BOOL OnInitDialog();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg void OnSelchangeComboPagesPerSheet();
	afx_msg void OnSelchangeComboPageOrder();
	afx_msg void OnCheckPrintPageBorder();

	afx_msg void OnEnChangeEditFrom();
	afx_msg void OnEnChangeEditTo();
	afx_msg void OnChangeEditMargins();
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
	afx_msg void OnDestroy();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnPaint();
	DECLARE_MESSAGE_MAP()

public:
	void InitMargins();
	void InitPagesPerSheet();
	void InitPageOrder();
	void DoSelchangeComboPagesPerSheet();	

	void SetEnableHorzVertFacing(BOOL beEnable);
	void SetEnableAllWindows(BOOL beEnable);
	void SetCobPageOrderCurSel(int nPageOrderMode);
	void SetHorzVertFacing(int nHorzFacingCount,int nVertFacingCount);
	void SetCheckPageBorder(BOOL beCheck);
	void SetMarginsFocus();
	void SetHorzFacingFocus();
	void SetVertFacingFocus();
	void SetParentWnd(CWnd* pParent){m_pParent = pParent;}

	
	void	SetPagesPerSheetDroppedWidth(CDC * screen_dc);
	void	SetPageOrderDroppedWidth(CDC * screen_dc);

	CString GetMarginText();
	BOOL   GetBePrintPageBorder();
	double GetMargin();
	int		GetHorzFacingNum();
	int		GetVertFacingNum();

private:
	CPDE_PrinterPageRangeEdit	m_edtHorzFacing;
	CPDE_PrinterPageRangeEdit	m_edtVertFacing;
	CAmdEdt_CheckBtn m_chkBorder;
	CComboBox	m_cobPagesPerSheet;
	CComboBox	m_cobPageOrder;
	BOOL	m_bchkPrintBorder;
	CEdit	m_edtMargins;

	double m_dEdtMargins;
	CFont m_fontStc;
private:
	
	CWnd* m_pParent;
	HBRUSH m_hBgBrush;
};
