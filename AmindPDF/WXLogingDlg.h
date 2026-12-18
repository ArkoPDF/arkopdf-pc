#pragma once
#include "AmdEdtLoginDlg.h"
#include "AmdLoginHost.h"   
#include "Amd_AuthTask.h"   


class CVeriyCodeDlg;
class CAccountPwdDlg;
class CAccount_BindPhoneDlg;
#define TIMER_TIMEOUT 1
#define TIMER_QUERY_LOGININ 2

BOOL _gLoadBase64ImgData(CStringA& csBase64Data, CImage& im);
class CWXLoginWnd : public CWnd
{
public:
	CWXLoginWnd();
	~CWXLoginWnd();

	void DownloadCodePic();
	void LoadLoginImg(CStringA& imgData);
	void QueryLoginState();
protected:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnPaint();
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnDestroy();


	DECLARE_MESSAGE_MAP()


	CRect m_rcRefreshBtn;
	CImage m_Img;
	BOOL m_bLoadImg;
	BOOL m_bNeedRefresh;
	CWinThread* m_pDownloadThread;
	CWinThread* m_pQueryWXLoginStateThread;
	
	
	CString m_csWxTicket;
	CString m_csWxPollSecret;
	
	
	int m_nTicketExpiresSec;
	int m_nPollIntervalMs;
};




#define NOTIFY_QUERYLOGINING_FINISH WM_USER + 100



#define NOTIFY_WECHAT_UNAVAILABLE WM_USER + 101
#define LOGIN_MODE_WX 1
#define LOGIN_MODE_EMAIL_PHONE 2

class CWXLoginDlg : public CDialogEx, public CAmdLoginHost
{
	DECLARE_DYNAMIC(CWXLoginDlg)

public:
	CWXLoginDlg(CWnd* pParent = nullptr);   
	virtual ~CWXLoginDlg();
	BOOL m_bEmailOnly;
	BOOL m_bShowAccountDlg;
	
	
	
	enum { IDD = IDD_WX_LOGIN };
	
	
	
	virtual void OnVCodeBack();
	virtual void OnPwdBack();
	virtual void GotoPwdUI();
	virtual void GotoVCode();
	virtual void OnLoginSucess();
	virtual void OnLoginSucess_Pwd();
	virtual void OnLoginFail();
	virtual void OnBindPhoneSuccess();
	
	
	virtual BOOL BeginLogin(AmdAuthOp nOp, CWnd* pChildBusy,
	                        const CString& csAccount, const CString& csSecret);
	CWXLoginWnd m_wndImg;
	CAmdEdt_LoginEdit m_editAccount;
	CAmdEdt_LoginButton m_btnNext;

	void ShowLoginArea() { ShowLoginMode(m_nLoginMode); }
	void PromptLoginErro(int nErr);
public:
	virtual LRESULT DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
protected:
	CString m_csTip;
	BOOL m_bShowEmailFormatTip;
protected:
	void ShowLoginMode(int nMode);
	virtual void DoDataExchange(CDataExchange* pDX);    
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()
	int m_nLoginMode;
	CVeriyCodeDlg* m_pChildVCodeDlg;

	
	
	
	
	CAmdAuthTask* m_pAuthTask;
	BOOL m_bAuthBusy;      
	UINT m_nAuthEpoch;     

	CAccountPwdDlg* m_pChildPwdDlg;
	CAccount_BindPhoneDlg* m_pChildBindingDlg;

	HBRUSH m_hBgBrush;
	CRect m_rcCloseBtn;
	BOOL m_bClickCloseBtn;
	BOOL m_bHoverCloseBtn;
	IPDF_DIBitmap* m_pBmpBg;
	IPDF_DIBitmap* m_pLogoBmp;
	CRect m_rcCreateAccount;
	CRect m_rcEmailEdt;
	BOOL m_bInEmailEdt;

	CRect m_rcAgreement;
	CRect m_rcLicense;

	CPoint m_ptLbtnDown;


	virtual void OnOK();
public:
	afx_msg void OnBnClickedRefresh();
	afx_msg LRESULT OnMsgQueryLoginFinish(WPARAM wParam, LPARAM lParam);
	
	afx_msg LRESULT OnMsgWechatUnavailable(WPARAM wParam, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg void OnEditChange_Email();
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
	afx_msg void OnStnClickedStaticAcceptTip2();
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnDestroy();
	afx_msg LRESULT OnAuthDone(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnThemeChanged(WPARAM wParam, LPARAM lParam);
	
	void AbandonAuthTask();
	afx_msg void OnBnClickedButtonNext();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);

};

class CAccountCNDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CAccountCNDlg)

public:
	CAccountCNDlg(CWnd* pParent = nullptr);   
	virtual ~CAccountCNDlg();

	
	
	enum { IDD = IDD_ACCOUNT_CN };
	

	CRect m_rcAccountShow;
	CRect m_rcLogout;


protected:
	BOOL m_bHilightLogout;
	BOOL m_bHilightUpgrade;
	virtual void DoDataExchange(CDataExchange* pDX);    
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedRefresh();
	afx_msg LRESULT OnMsgQueryLoginFinish(WPARAM wParam, LPARAM lParam);
	afx_msg void OnPaint();

	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
};

