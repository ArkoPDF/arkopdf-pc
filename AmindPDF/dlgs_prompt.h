#pragma once
#include "AmdEdtLoginDlg.h"

































class CAmdEdt_OpenPDFErroDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CAmdEdt_OpenPDFErroDlg)

public:
	CAmdEdt_OpenPDFErroDlg(CWnd* pParent = nullptr);   
	virtual ~CAmdEdt_OpenPDFErroDlg();

	
	
	enum { IDD = IDD_OPENPDF_ERRO};
	
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()
public:
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
};

































class CMaskWnd;
class CAmdEdt_SavePromptDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CAmdEdt_SavePromptDlg)

public:
	CAmdEdt_SavePromptDlg(const CString& csFileTitle, CWnd* pParent = nullptr);   
	virtual ~CAmdEdt_SavePromptDlg();

	
	
	enum { IDD = IDD_SAVEPROMPT};
	
protected:
	CAmdEdt_LoginButton m_btnOK;
	CAmdEdt_LoginButton m_btnNo;
	CAmdEdt_LoginButton m_btnCancel;
	IPDF_DIBitmap* m_pBmpIcon;
	CString m_csFileName;



	HBRUSH m_hBg;
	CRect m_rcCloseBtn;
	BOOL m_bClickCloseBtn;
	BOOL m_bHoverCloseBtn;
	virtual void DoDataExchange(CDataExchange* pDX);    
	virtual BOOL OnInitDialog();
	virtual BOOL DestroyWindow();
public:
	virtual LRESULT DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	DECLARE_MESSAGE_MAP()
public:
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnBnClickedNo();
};


class CAmdEdt_PromptDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CAmdEdt_PromptDlg)

public:
	CAmdEdt_PromptDlg(const CString& csTitle, const CString& csPrompt, CWnd* pParent = nullptr);   
	virtual ~CAmdEdt_PromptDlg();

	
	
	enum { IDD = IDD_PROMPT};
	
protected:
	CAmdEdt_LoginButton m_btnOK;

	CAmdEdt_LoginButton m_btnCancel;
	IPDF_DIBitmap* m_pBmpIcon;
	CString m_csTitle;
	CString m_csPrompt;

	
public:
	virtual void DoDataExchange(CDataExchange* pDX);    
	virtual BOOL OnInitDialog();


	DECLARE_MESSAGE_MAP()
	afx_msg void OnDestroy();
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);

	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnPaint();


protected:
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
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	void InitTitleBar();

	HBRUSH m_hBg;
	CRect m_rcCloseBtn;
	BOOL m_bClickCloseBtn;
	BOOL m_bHoverCloseBtn;

	int m_nTitleHeight;
	int m_nFrameWidth;
	BOOL m_bNCHovering;
	BOOL m_bNCTracking;
	BOOL m_bNcLBtnDown;
};
