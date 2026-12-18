#pragma once
#include "resource.h"
#include "AmdEdt_Widgets.h"

#include "AmdLoginHost.h"   
#include "Amd_AuthTask.h"   
#include "arkopdf/Types.h"   
using namespace Gdiplus;

class CVeriyCodeDlg;
class CAccountPwdDlg;
class CAccount_BindPhoneDlg;
class CAmdEdt_PicCtrl : public CStatic
{
public:
	CAmdEdt_PicCtrl();
	~CAmdEdt_PicCtrl();
	void SetImg(const CString& csImg);
protected:
	CImage m_img;
	afx_msg void OnPaint();
	DECLARE_MESSAGE_MAP()
};
class CAmdEdt_LoginButton : public CButton
{
	virtual ULONG GetGestureStatus(CPoint ptTouch) { return 0; }
	
public:
	CAmdEdt_LoginButton();
	~CAmdEdt_LoginButton();
	void SetColors(Color clrN, Color clrOver, Color clrDisable)
	{
		m_clrNormal = clrN; m_clrOver = clrOver; m_clrDisable = clrDisable;
	}
	
	void SetPrimaryColors(Color clrAccent, Color clrHover, Color clrBg);
	void SetBorderColors(Color clrN, Color clrOver, Color clrDisable) {
		m_clrBorderNormal = clrN; m_clrBorderOver = clrOver;
		m_clrBorderDisable = clrDisable;
	}
	void SetTextColors(Color clrN, Color clrOver, Color clrDisable)
	{ m_clrTextNormal = clrN; m_clrTextOver = clrOver;  m_clrTextDisable = clrDisable;
	}
	void SetBgClr(Color clr) { m_clrBg = clr; }
	void SetIconID(UINT uID, UINT iPage) { m_uIconID = uID; m_iIconPgae = iPage; }
	void SetCartonImg(UINT uID) { m_uCartonID = uID; }
	void StartPlayCarton(int nMilSecons);
	void StopPlayCarton();
	void SetTextFont(CFont* pFont) { m_pTextFont = pFont; }
public:
	virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
protected:
	virtual void PreSubclassWindow();

	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg LRESULT OnMouseLeave(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnMouseHover(WPARAM wParam, LPARAM lParam);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	DECLARE_MESSAGE_MAP()
	
	Gdiplus::Color m_clrBg;
	Gdiplus::Color m_clrNormal;
	Gdiplus::Color m_clrOver;
	Gdiplus::Color m_clrDisable;
	Gdiplus::Color m_clrBorderNormal;
	Gdiplus::Color m_clrBorderOver;
	Gdiplus::Color m_clrBorderDisable;
	Gdiplus::Color m_clrTextNormal;
	Gdiplus::Color m_clrTextOver;
	Gdiplus::Color m_clrTextDisable;
	CFont* m_pTextFont;

	UINT m_uIconID;
	UINT m_iIconPgae;
	UINT m_uCartonID;
	int m_nAngle;
	BOOL m_bLoading;
	enum {
		CBS_OVER = 0x00000001,
		CBS_FOCUS = 0x00000002,
		CBS_SELECTED = 0x00000004,
		CBS_TRACKING = 0x00000008
	};

	UINT m_uStatus;
};
class CAmdEdt_LoginEdit : public CEdit
{
public:
	CAmdEdt_LoginEdit();
	~CAmdEdt_LoginEdit();
	void SetTipID(UINT uID) { m_nTipID = uID; }
	void SetTip(const CString& csTip) { m_csTip = csTip; Invalidate(); }
	
	void SetCustomColors(COLORREF clrBg, COLORREF clrText, COLORREF clrTip)
	{
		m_bUseCustom = TRUE;
		m_clrCustomBg = clrBg;
		m_clrCustomText = clrText;
		m_clrCustomTip = clrTip;
		if (m_brCustom.GetSafeHandle())
			m_brCustom.DeleteObject();
		m_brCustom.CreateSolidBrush(clrBg);
		Invalidate();
	}
	
	void SetFixedLight(BOOL b) { m_bFixedLight = b; }
protected:
	afx_msg void OnChar(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg void OnKillFocus(CWnd* pNewWnd);
	afx_msg void OnSetFocus(CWnd* pOldWnd);
	HBRUSH CtlColor(CDC* pDC, UINT nCtlColor);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnPaint();
	afx_msg void OnNcPaint();
	afx_msg void OnDropFiles(HDROP hDrop);
	DECLARE_MESSAGE_MAP()
protected:
	CString m_csTip;
	UINT m_nTipID;
	BOOL m_bFixedLight;
	BOOL m_bUseCustom = FALSE;
	COLORREF m_clrCustomBg = RGB(255, 255, 255);
	COLORREF m_clrCustomText = RGB(0, 0, 0);
	COLORREF m_clrCustomTip = RGB(128, 128, 128);
	CBrush m_brCustom;
};
class AmdEdtLoginDlg : public CDialogEx, public CAmdLoginHost
{
	DECLARE_DYNAMIC(AmdEdtLoginDlg)

public:
	AmdEdtLoginDlg(CWnd* pParent = nullptr);   
	virtual ~AmdEdtLoginDlg();
	CString m_csEmail;
	CString m_csPwd;

	CString m_csTip;


	enum { IDD = IDD_LOGIN };

	void ShowLoginArea(int showmode);
	
	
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
	void PromptLoginErro(int nErr);


protected:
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

	BOOL m_bEmailValidate;

	virtual void DoDataExchange(CDataExchange* pDX);    
	virtual LRESULT DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	virtual BOOL OnInitDialog();
	
public:
	
	afx_msg void OnDestroy();
	afx_msg void OnPaint();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnBnClickedButtonCreateaccount();
	afx_msg void OnBnClickedButtonForgetPwd();
	afx_msg void OnBnClickedButtonUseKey();
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
	afx_msg void OnEditChange_Email();
	afx_msg void OnEditChange_Pwd();
	afx_msg void OnBnClickedOk();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);

	afx_msg void OnBnClickedButtonNext();
	afx_msg LRESULT OnAuthDone(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnThemeChanged(WPARAM wParam, LPARAM lParam);

	DECLARE_MESSAGE_MAP()
	HBRUSH m_hBgBrush;
	CAmdEdt_LoginEdit m_edtEmail;





	CAmdEdt_LoginButton m_btnNext;
	CAmdEdt_LoginButton m_btnSignGoogle;
	CAmdEdt_ColorStatic m_stcPrincy;




	CVeriyCodeDlg* m_pChildVCodeDlg;
	CAccountPwdDlg* m_pChildPwdDlg;
	CAccount_BindPhoneDlg* m_pChildBindingDlg;

protected:
	
	
	
	CAmdAuthTask* m_pAuthTask;
	BOOL m_bAuthBusy;      
	UINT m_nAuthEpoch;     

	void EndChildBusy(HWND hChild);
	
	
	void StopBusyUI();
	CString LoadErrText(const CApiError& err);
	
	
	BOOL StartRequestCode(const CString& csAccount, CWnd* pChildBusy);
	
	void ShowVCodeUI(const CString& csAccount);
	
	
	void AbandonAuthTask();
};

class CAmdEdtForgetPwdDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CAmdEdtForgetPwdDlg)

public:
	CAmdEdtForgetPwdDlg(CWnd* pParent = nullptr);   
	virtual ~CAmdEdtForgetPwdDlg();
	CString m_csEmail;
	
	
	enum { IDD = IDD_FORGETPWD};
	
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedOk();
	virtual BOOL OnInitDialog();
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
	afx_msg void OnEditChange_Email();
	CAmdEdt_LoginButton m_btnNext;

	CFont m_fontLoginTitle;
	CFont m_fontAccount;
	afx_msg void OnBnClickedBtnSendcode();
};


class CAmdEdtMailSendDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CAmdEdtMailSendDlg)

public:
	CAmdEdtMailSendDlg(CWnd* pParent = nullptr);   
	virtual ~CAmdEdtMailSendDlg();
	CString m_csEmail;
	
	
	enum { IDD = IDD_FORGETPWDMAILSEND};
	
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedOk();
	virtual BOOL OnInitDialog();
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);


	CAmdEdt_LoginButton m_btnNext;

	CFont m_fontLoginTitle;
	CFont m_fontAccount;
};

class CAmdEdtUseKeyLoginDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CAmdEdtUseKeyLoginDlg)

public:
	CAmdEdtUseKeyLoginDlg(CWnd* pParent = nullptr);   
	virtual ~CAmdEdtUseKeyLoginDlg();
	
	
	
	enum { IDD = IDD_USEKEYLOGIN};
	
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedOk();
	virtual BOOL OnInitDialog();
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
	afx_msg void OnEditChange_Email();
	CAmdEdt_LoginButton m_btnVerify;
	CAmdEdt_LoginEdit m_editKey;

	CFont m_fontLoginTitle;
	CFont m_fontAccount;
	CString m_csKey;
	CString m_csActiveFaile;
};
class CAmdEdtLoginOtherDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CAmdEdtLoginOtherDlg)

public:
	CAmdEdtLoginOtherDlg(CWnd* pParent = nullptr);   
	virtual ~CAmdEdtLoginOtherDlg();

	
	
	enum { IDD = IDD_LOGIN_INOTHER};
	
public:
	virtual LRESULT DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnPaint();
	DECLARE_MESSAGE_MAP()
	HBRUSH m_hBgBrush;
public:
	virtual BOOL OnInitDialog();
	
	CAmdEdt_LoginButton m_btnOK;
	CAmdEdt_LoginButton m_btnCancel;
	IPDF_DIBitmap* m_pBmpIcon;
	CFont m_fontTitle;
	CFont m_fontTip;
	CRect m_rcCloseBtn;
BOOL m_bClickCloseBtn;
BOOL m_bHoverCloseBtn;
};



class CAmdEdtChangePwdDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CAmdEdtChangePwdDlg)

public:
	CAmdEdtChangePwdDlg(CWnd* pParent = nullptr);   
	virtual ~CAmdEdtChangePwdDlg();

	
	
	enum { IDD = IDD_CHANGEPWD };
	
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedButtonForgetPwd();
	virtual BOOL OnInitDialog();
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
	afx_msg void OnEditChange_CurrentPwd();
	afx_msg void OnEditChange_NewPwd();
	afx_msg void OnEditChange_NewPwdConfirm();
	CAmdEdt_LoginButton m_btnVerify;
	CPDE_PD_HpperLinkCtrl m_btnForgetPwd;

	CFont m_fontLoginTitle;
	CFont m_fontAccount;
	
	afx_msg void OnBnClickedBtnResetpwd();
};

