#pragma once
#include "AmdEdtLoginDlg.h"
#include "dlg_widgets.h"
#include "WXLogingDlg.h"
class CAmdEdt_LoadingWnd;


class CAmdEdtAccountDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CAmdEdtAccountDlg)

public:
	CAmdEdtAccountDlg(CWnd* pParent = nullptr);   
	virtual ~CAmdEdtAccountDlg();

	CRect m_rcAccountShow;
	BOOL m_bKeyMode;


	enum { IDD = IDD_ACCOUNT };

	CString m_csAccount;
	CString m_csTitleDesc;
	int m_nVipType;
	CString m_csExpireDate;
protected:
	void DrawBeniItem(Gdiplus::Graphics& g, IPDF_WindowsDevice* pWinDC, UINT uID, int top, CString csReplaceText, float font_size,
		Color clrText, IPDF_DIBitmap* pIcon, BOOL bDrawCircle, int& bottom);

	virtual void DoDataExchange(CDataExchange* pDX);    

	DECLARE_MESSAGE_MAP()

public:
	virtual LRESULT DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
public:
	
	afx_msg void OnStnClickedAccount();
	afx_msg void OnBnClickedBtnInstallKey();
	afx_msg void OnBnClickedBtnUpgrade();
	afx_msg void OnStnClickedLogout();
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	virtual BOOL OnInitDialog();
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
	afx_msg void OnDestroy();
	afx_msg void OnPaint();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);

	HBRUSH m_hBgBrush;

	CAmdEdt_LoginButton m_btnUpdrade;
	CAmdEdt_LoginButton m_btnInstallKey;



	IPDF_DIBitmap* m_pBmpUserIcon;
	IPDF_DIBitmap* m_pBmpMember;
	IPDF_DIBitmap* m_pBmpVIP;
	IPDF_DIBitmap* m_pBmpRefresh;
	IPDF_DIBitmap* m_pBmpRefreshHov;
	IPDF_DIBitmap* m_BmpCheck;
	IPDF_DIBitmap* m_pLogoutIcon;
	IPDF_DIBitmap* m_pLogoutIconHov;

	CPoint m_ptLBtnDown;
	CRect m_rcAccount;
	CRect m_rcRefresh;
	CRect m_rcLogout;
	BOOL m_bInLogoutBtn;
	BOOL m_bInRefreshBtn;







	
};


class CAmdEdtVIPAccountDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CAmdEdtVIPAccountDlg)

public:
	CAmdEdtVIPAccountDlg(CWnd* pParent = nullptr);   
	virtual ~CAmdEdtVIPAccountDlg();

	CRect m_rcAccountShow;
	
	
	enum { IDD = IDD_ACCOUNT_VIP };
	
	CString m_csAccount;
	CString m_csTitleDesc;
BOOL m_bKeyMode;
protected:

	virtual void DoDataExchange(CDataExchange* pDX);    

	DECLARE_MESSAGE_MAP()

public:
	virtual LRESULT DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
public:
	

	afx_msg void OnStnClickedChangePwd();
	afx_msg void OnStnClickedLogout();
	afx_msg void OnStnClickedBuy();
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	virtual BOOL OnInitDialog();
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
	afx_msg void OnDestroy();
	afx_msg void OnPaint();



	CAccountStatic m_stcTitle;
	CAmdEdt_ColorStatic m_stcBuy;
	CAmdEdt_ColorStatic m_stcChangePwd;
	CAmdEdt_ColorStatic m_stcLogout;
	
	
	IPDF_DIBitmap* m_pUserIcon;
	IPDF_DIBitmap* m_pArrowBmp;
	IPDF_DIBitmap* m_pBg;

	IPDF_DIBitmap* m_pLogoutIcon;
	IPDF_DIBitmap* m_pChangePwdIcon;
	IPDF_DIBitmap* m_pVIPIcon;

	CFont m_fontTitle;
	CFont m_fontBen;
	CFont m_fontBens;
	CAmdEdt_LoadingWnd* m_pLoadindWnd;
	void ShowLoading(BOOL bShow);
};

