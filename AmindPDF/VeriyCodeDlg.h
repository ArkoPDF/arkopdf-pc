#pragma once
#include "WXLogingDlg.h"
#include "dlg_widgets.h"
#include "AmdLoginHost.h"

class CAmdEdt_VCodeEdit : public CAmdEdt_LoginEdit
{
public:
	CAmdEdt_VCodeEdit();
	~CAmdEdt_VCodeEdit();
protected:
	afx_msg void OnChar(UINT nChar, UINT nRepCnt, UINT nFlags);





	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnPaint();
	afx_msg void OnEnUpdate();

	DECLARE_MESSAGE_MAP()
protected:
	CFont m_font;
};

class CAmdEdt_LoadingWnd;
#define TIMER_LEAVE_SECENDS 1
class CVeriyCodeDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CVeriyCodeDlg)

public:
	CVeriyCodeDlg(CWnd* pParent = nullptr);   
	virtual ~CVeriyCodeDlg();

	
	CString m_csAccount;

	
	
	
	
	CAmdLoginHost* m_pHost;

#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_VERIFYCODE };
#endif
	CAmdEdt_VCodeEdit m_editCode1;
	CAmdEdt_VCodeEdit m_editCode2;
	CAmdEdt_VCodeEdit m_editCode3;
	CAmdEdt_VCodeEdit m_editCode4;
	CAmdEdt_VCodeEdit m_editCode5;



	CAmdEdt_LoadingWnd* m_pLoadindWnd;
protected:
	CFont m_fontTip;
	CString m_csRemainSecFormat;
	int m_nRemainSecends;
	HBRUSH m_hBgBrush;
	IPDF_DIBitmap* m_pBmpBack;
	IPDF_DIBitmap* m_pBmpReGetCode;
	BOOL m_bReGetCode;
	CRect m_rcBack;
	CRect m_rcReGetCode;
	CRect m_rcAccountPwd;
	BOOL m_bLoginPwdHov;
	CPoint m_ptLBtnDown;
protected:
	
	
	BOOL m_bLoggingIn;
	afx_msg LRESULT OnAuthBusyEnd(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnThemeChanged(WPARAM wParam, LPARAM lParam);
public:
	
	
	
	
	void EndLoginBusy();
	void ResetAfterDeadCode();
protected:
	void ShowLoading(BOOL bShow);
	virtual void OnOK();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	virtual BOOL OnInitDialog();
	virtual void DoDataExchange(CDataExchange* pDX);    
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
	afx_msg void OnPaint();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnStnClickedBack();
	afx_msg void OnStnClickedReGetCode();
	afx_msg void OnStnClickedLoginPwd();
	afx_msg void OnEditChange_Code1();
	afx_msg void OnEditChange_Code2();
	afx_msg void OnEditChange_Code3();
	afx_msg void OnEditChange_Code4();
	afx_msg void OnEditChange_Code5();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	
	DECLARE_MESSAGE_MAP()
};


class CAccountPwdDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CAccountPwdDlg)

public:
	CAccountPwdDlg(CWnd* pParent = nullptr);   
	virtual ~CAccountPwdDlg();

	CString m_csAccount;

	
	CAmdLoginHost* m_pHost;
	

	enum { IDD = IDD_ACCOUNTPWD};

	CAmdEdt_LoginEdit m_edtPwd;



	CAmdEdt_LoadingWnd* m_pLoadindWnd;
	CAmdEdt_LoginButton m_btnLogin;
protected:
	CFont m_fontTip;
	HBRUSH m_hBgBrush;
	IPDF_DIBitmap* m_pBmpBack;
	CRect m_rcBack;
	CRect m_rcForgetPwd;
	CRect m_rcLoginVCode;

	BOOL m_bLoginCodeHov;
	CPoint m_ptLBtnDown;
protected:
	
	BOOL m_bLoggingIn;
	void EndLoginBusy();
	afx_msg LRESULT OnAuthBusyEnd(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnThemeChanged(WPARAM wParam, LPARAM lParam);
	void ShowLoading(BOOL bShow);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	virtual void OnOK();
	virtual BOOL OnInitDialog();
	virtual void DoDataExchange(CDataExchange* pDX);    
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
	afx_msg void OnPaint();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnStnClickedBack();
	afx_msg void OnStnClickedLoginCode();
	afx_msg void OnStnClickedForgetPwd();
	afx_msg void OnBnClickedLogin();
	afx_msg void OnEditChange_Pwd();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	
	DECLARE_MESSAGE_MAP()
};





class CAccount_BindPhoneDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CAccount_BindPhoneDlg)

public:
	CAccount_BindPhoneDlg(CWnd* pParent = nullptr);   
	virtual ~CAccount_BindPhoneDlg();

	
	
	
	CAmdLoginHost* m_pHost;
	

	enum { IDD = IDD_BINDING_PHONE};

	CAmdEdt_LoginEdit m_edtPhone;

	CEdit m_edtVCode;
	CAmdEdt_ColorStatic m_stcSendVCode;
	
	
	CAmdEdt_LoginButton m_btnBind;
	CAmdEdt_ColorStatic m_stcBanner;

	int m_nRemainSecends;
protected:
	CFont m_fontItem;
	CFont m_fontBanner;
	CFont m_fontTitle;
protected:

	virtual void OnOK();
	virtual BOOL OnInitDialog();
	virtual void DoDataExchange(CDataExchange* pDX);    
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
	afx_msg void OnBnClickedVCode();
	afx_msg void OnBnClickedBinding();
	afx_msg void OnEditChange_VCode();
	afx_msg void OnEditChange_Account();
	afx_msg void OnPaint();
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	
	DECLARE_MESSAGE_MAP()
};