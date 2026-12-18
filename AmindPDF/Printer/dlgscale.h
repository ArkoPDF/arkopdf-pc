#pragma once
#include "prt_uiwiget.h"
#include "../resource.h"
#include "pdfprint.h"
#include <afxwin.h>
#include <afxcmn.h>
#include "../dlg_widgets.h"



class CPDE_PrinterScaleDlg : public CDialogEx
{

public:
	CPDE_PrinterScaleDlg(CWnd* pParent = NULL);   
	~CPDE_PrinterScaleDlg();

	
	enum { IDD = IDD_PRT_CHILD_SIZE };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    
	virtual BOOL OnInitDialog();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg void OnRadioScaleNone();
	afx_msg void OnRadioScaleFitToPrinterMargins();
	afx_msg void OnRadioScaleReduceToPrinterSheet();
	afx_msg void OnRadioScaleCustom();
	afx_msg void OnCheckPaperBySize();
	afx_msg void OnUpdateEditCustomScale();
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	DECLARE_MESSAGE_MAP()
	CAmdEdt_RadioBtn m_rdoActual;
	CAmdEdt_RadioBtn m_rdoFit;
	CAmdEdt_RadioBtn m_rdoSheet;
	CAmdEdt_RadioBtn m_rdoCustom;
	CAmdEdt_CheckBtn m_chkPaper;
	double m_dbZoomPercent;
public:
	void SetWindowTextCustomScale(CString csScale);
	void SetEnableAllWindows(BOOL beEnable);
	void DoSelChangeCustomScale(double dbCustomScale);
	void InitButton();
	void InitRadioWindowText();
	void SetCustomScaleFocus();
	void SetParentWnd(CWnd* pParent){m_pParent = pParent;}
	void DoShowCustomScale(BOOL beShow);
	void DoShowPageBySize(BOOL beShow);

	BOOL GetBePaperBySize(){return m_bchkPaperBySize;}
	CString GetCustomScaleText();
private:
	CPDE_PrinterPageRangeEdit	m_edtCustomScale;
	BOOL	m_bchkPaperBySize;

private:

	CWnd* m_pParent;
	HBRUSH m_hBgBrush;
public:
	afx_msg void OnEnChangePrtEditSizeCustom();
	afx_msg void OnTimer(UINT_PTR nIDEvent);
};
