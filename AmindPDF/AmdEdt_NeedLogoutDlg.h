#pragma once




class CAmdEdt_NeedLogoutDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CAmdEdt_NeedLogoutDlg)

public:
	CAmdEdt_NeedLogoutDlg(CWnd* pParent = nullptr);   
	virtual ~CAmdEdt_NeedLogoutDlg();



	enum { IDD = IDD_LOGOUTPROMPT };

BOOL m_bLoginUseOtherAccount;
	CString m_csUser;
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedButtonOtheraccount();
	virtual BOOL OnInitDialog();
};
