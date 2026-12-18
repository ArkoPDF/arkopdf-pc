#pragma once
#include "WXLogingDlg.h"
#define QUIT_MODE_CANCEL				1
#define QUIT_MODE_SAVE_WITHWARTMARK		2
#define QUIT_MODE_ACTIVE_KEY			3
class CWelcomeDlg : public CDialogEx
{
public:
	CWelcomeDlg(CWnd* pParent = nullptr);   
	virtual ~CWelcomeDlg();

	void SetWelcomeTitle(const CString& cs) { m_csWelcomeTitle = cs; }
	void SetWelcomeDesc(const CString& cs) { m_csWelcomeDesc = cs; }
	void SetQuitTitle(const CString& cs) { m_csQuit = cs; }
	void SetQuitEventMode(int nQuitMode) { m_nQuitMode = nQuitMode; }
	
	
	enum { IDD = IDD_WELCOME};
	



	IPDF_DIBitmap* m_pBgBmp;
	IPDF_DIBitmap* m_pCheckBmp;
	IPDF_DIBitmap* m_pLogoBmp;



	CRect m_rcTitleBar;
	CRect m_rcCloseBtn;
	BOOL m_bHoveringCloseBtn;
	CRect m_rcUpgradeBtn;
	BOOL m_bHoveringUpgradeBtn;
	CRect m_rcLaterBtn;
	BOOL m_bHoveringLaterBtn;
	CRect m_rcEnterpriseBtn;
	BOOL m_bHoveringEtpBtn;
	CPoint m_ptLBtnDown;
public:
	virtual LRESULT DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	virtual BOOL PreTranslateMessage(MSG* pMsg);

protected:
	CString m_csWelcomeTitle;
	CString m_csWelcomeDesc;
	CString m_csQuit;
	int m_nQuitMode;

	HBRUSH m_hBg;

	virtual void DoDataExchange(CDataExchange* pDX);    
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
	afx_msg void OnStnClickedStaticUpgrade();
	afx_msg void OnStnClickedStaticLater();
	afx_msg void OnStnClickedStaticEnterprise();
	afx_msg void OnDestroy();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	DECLARE_MESSAGE_MAP()
};


class CLoginPromptDlg : public CDialogEx
{
public:
	CLoginPromptDlg(CWnd* pParent = nullptr);   
	virtual ~CLoginPromptDlg();

	
	
	enum { IDD = IDD_LOGIN_PROMPT };
	
	CAmdEdt_LoginButton m_btnLoggin;
	

	
	
public:
	virtual LRESULT DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	virtual BOOL PreTranslateMessage(MSG* pMsg);

protected:
	CString m_csTitle;
	CRect m_rcTitleBar;
	HBRUSH m_hBrushBg;
	CRect m_rcCloseBtn;
	BOOL m_bHoverCloseBtn;
	BOOL m_bClickCloseBtn;
	IPDF_DIBitmap* m_pCheckBmp;
	IPDF_DIBitmap* m_pIconBmp;
	














	afx_msg void OnSize(UINT nType, int cx, int cy);

	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	

	virtual void DoDataExchange(CDataExchange* pDX);    
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
	afx_msg void OnDestroy();
	afx_msg void OnBtnLoggin();

	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	DECLARE_MESSAGE_MAP()
};