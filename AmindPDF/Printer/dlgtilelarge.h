#pragma once
#include "../resource.h"
#include "pdfprint.h"
#include <afxwin.h>
#include <afxcmn.h>
#include "prt_uiwiget.h"
#include "../dlg_widgets.h"


class CPDE_PrinterTileLargeDlg : public CDialogEx
{
	virtual ULONG GetGestureStatus(CPoint ptTouch) { return 0;}
public:
	CPDE_PrinterTileLargeDlg(CWnd* pParent = NULL);   
	~CPDE_PrinterTileLargeDlg();

	
	enum { IDD = IDD_PRT_CHILD_POSTER };
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    
	virtual BOOL OnInitDialog();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg void OnUpdateEditScaleCustom();
	afx_msg void OnUpdateEditOverlaps();
	afx_msg void OnCheckCutMarks();
	afx_msg void OnCheckLabels();
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
	afx_msg void OnDestroy();
	DECLARE_MESSAGE_MAP()

public:
	void InitCFXRangeEdit_Overlap();
	void SetEnableAllWindows(BOOL beEnable);
	void SetNumDB(double dbPageZoom);
	void SetOverlapFocus();
	void SetPageZoomScaleFocus();
	void SetParentWnd(CWnd* pParent){m_pParent = pParent;}

	CString GetOverlapText();
	CString GetPageZoomScaleText();
private:
	CPDE_PrinterPageRangeEdit   m_edtPageZoom;
	CPDE_PrinterPageRangeEdit	m_edtOverlap;
	CAmdEdt_CheckBtn m_chkMark;
	CAmdEdt_CheckBtn m_chkLabel;
	CAmdEdt_CheckBtn m_chkLarge;
	BOOL	m_bchkCutMarks;
	BOOL	m_bchkLabels;
	double m_dbTitlePercent;
	double m_dbOverlap;
	CFont m_fontStc;
private:

	CWnd* m_pParent;
	HBRUSH m_hBgBrush;
public:
	afx_msg void OnEnChangePrtEditTilescale();
	afx_msg void OnEnChangePrtEditPosterOverlap();
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnPaint();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
};
