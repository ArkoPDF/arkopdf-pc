#pragma once;
#include "resource.h"
#include "AmdEdtLoginDlg.h"

class CSelectCrossingFile : public CDialogEx
{
	

public:
	CSelectCrossingFile(CWnd* pParent = nullptr);   
	virtual ~CSelectCrossingFile();

	
	enum { IDD = IDD_SELCROSSINGFILE};
	void GetSelFiles(CString& csLeft, CStringA& csPwd1, CString& csRight, CStringA& csPwd2) 
	{
		csLeft = m_csLeftFile; csPwd1 = m_csLeftPwd; 
		csRight = m_csRightFile; csPwd2 = m_csRightPwd;
	}
public:
	virtual LRESULT DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
protected:
	virtual void OnOK();
	virtual void DoDataExchange(CDataExchange* pDX);    
	virtual BOOL OnInitDialog();
	virtual BOOL DestroyWindow();
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
	afx_msg void OnPaint();
	
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	DECLARE_MESSAGE_MAP()

	BOOL ProcessBtnStates(CRect rcBtn, BOOL& bInBtn, BOOL bEnable, CPoint point);
	void OnClickLeftView();
	void OnClickRightView();
	void OnClickLVSelBtn();
	void OnClickLRSelBtn();

	void OnClickLeftBrows();

	void OnClickRightBrows();
	void OnSwapFile();
protected:
	HBRUSH m_hBg;



	
	CPoint m_ptLBDown;
	CRect m_rcCloseBtn;
	BOOL m_bInCloseBtn;

	
	CString m_csLeftFile;
	CString m_csRightFile;
	CString m_csLeftFileTitle;
	CString m_csRightFileTitle;
	CStringA m_csLeftPwd;
	CStringA m_csRightPwd;
	CRect m_rcLeftView;
	CRect m_rcRightView;
	BOOL m_bInLeftView;
	BOOL m_bInRightView;
	CRect m_rcLeftSwapBtn;
	CRect m_rcRightSwapBtn;
	BOOL m_bInLeftSwapBtn;
	BOOL m_bInRightSwapBtn;




	CRect m_rcLeftBrowsBtn;
	BOOL m_bInLeftBrowsBtn;
	CRect m_rcRightBrowsBtn;
	BOOL m_bInRightBrowsBtn;

	IPDF_DIBitmap* m_pBrowsBmp;
	IPDF_DIBitmap* m_pBrowsBmpHov;

	IPDF_DIBitmap* m_pLeftPageBmp;
	IPDF_DIBitmap* m_pRightPageBmp;
	IPDF_DIBitmap* m_pSwapBmp;
	IPDF_DIBitmap* m_pSwapBmpHov;
public:
	CAmdEdt_LoginButton m_btnOK;
	CAmdEdt_LoginButton m_btnCancel;
};