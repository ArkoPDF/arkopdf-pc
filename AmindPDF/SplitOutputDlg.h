#pragma once

#include "dlg_widgets.h"
#include "AmdEdtLoginDlg.h"


class CSplitOutputDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CSplitOutputDlg)

public:
	CSplitOutputDlg(CWnd* pParent = nullptr);   
	virtual ~CSplitOutputDlg();

	int m_nSplitType;
	BOOL m_bSameFolder;
	CString m_csFolder;
	int m_nFileName;
	BOOL m_bUseLabel;
	CString m_csLabel;
	BOOL m_bUseSep;
	CString m_csSep;
	BOOL m_bOverwrite;
	BOOL m_bHasBookmark;



	enum { IDD = IDD_SPLIT_OUTPUT };


protected:
	virtual void DoDataExchange(CDataExchange* pDX);    
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	
	CAmdEdt_LoginButton m_btnOK;
	CAmdEdt_LoginButton m_btnCancel;

	CAmdEdt_RadioBtn m_rdoSameFolder;
	CAmdEdt_RadioBtn m_rdoSelectFolder;
	CAmdEdt_RadioBtn m_rdoUseBM;
	CAmdEdt_RadioBtn m_rdoLabelBefor;
	CAmdEdt_RadioBtn m_rdoLabelAfter;
	CAmdEdt_CheckBtn m_chkUseLabel;
	CAmdEdt_CheckBtn m_chkUseSep;
	CAmdEdt_CheckBtn m_chkNotOverWrite;
	CAmdEdt_ImgBtn m_btnBrows;
	IPDF_DIBitmap* m_pBmpBrows;

	CAmdEdt_Edit m_edtFolder;
	CAmdEdt_Edit m_edtLabel;
	CAmdEdt_Edit m_edtSep;

	HBRUSH m_hBgBrush;
	
	int m_nTitleHeight;
	int m_nFrameWidth;
	BOOL m_bNCHovering;
	BOOL m_bNCTracking;
	BOOL m_bNcLBtnDown;
	
	BOOL m_bHoverCloseBtn;
	CRect m_rcCloseBtn;
	
	
protected:
	DECLARE_MESSAGE_MAP()
	afx_msg void OnBnClickedRadioSamefolder();
	afx_msg void OnBnClickedRadioSelfolder();
	afx_msg void OnBnClickedRadioUsebookmarkname();
	afx_msg void OnBnClickedRadioAddlebelbefore();
	afx_msg void OnBnClickedRadioAddlebelafter();
	afx_msg void OnBnClickedCheckUselabel();
	afx_msg void OnBnClickedCheckSeparator();
	afx_msg void OnBnClickedCheckNotoverwrite();
	afx_msg void OnBnClickedButtonBrowes();
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);

	afx_msg void OnPaint();
	afx_msg void OnDestroy();
	afx_msg void OnNcPaint();
	afx_msg void OnNcCalcSize(BOOL bCalcValidRects, NCCALCSIZE_PARAMS* lpncsp);
	afx_msg LRESULT OnNcHitTest(CPoint point);
	afx_msg BOOL OnNcActivate(BOOL bActive);
	afx_msg void OnNcLButtonDblClk(UINT nHitTest, CPoint point);
	afx_msg void OnNcLButtonDown(UINT nHitTest, CPoint point);
	afx_msg void OnNcLButtonUp(UINT nHitTest, CPoint point);
	afx_msg void OnNcRButtonUp(UINT nHitTest, CPoint point);
	afx_msg void OnNcRButtonDown(UINT nHitTest, CPoint point);
	afx_msg void OnNcMouseMove(UINT nHitTest, CPoint point);
	afx_msg void OnNcMouseHover(UINT nFlags, CPoint point);
	afx_msg void OnNcMouseLeave();
	afx_msg BOOL OnNcCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnSize(UINT nType, int cx, int cy);

	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	void InitTitleBar();
};
