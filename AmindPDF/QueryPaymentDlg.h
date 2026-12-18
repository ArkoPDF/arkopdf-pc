#pragma once



#define WM_MSG_QUERY_FINISH WM_USER + 100

class CQueryPaymentDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CQueryPaymentDlg)

public:
	CQueryPaymentDlg(CWnd* pParent = nullptr);   
	virtual ~CQueryPaymentDlg();



	enum { IDD = IDD_QUERYPAYMENT };


	HBRUSH m_hBkBrush;
	CFont m_fontTitle;
	CFont m_fontScend;
	int m_nScends;
	CString m_csTitle;
	CWinThread* m_pQueryThread;

	CString m_csTTID;
	CStringA m_csQueryRespone;

	CString m_csLoginName;
	CString m_csLoginPwd;
BOOL m_bNewUser;
	void ShowLoginUI(BOOL bShowLoginUI);
protected:
BOOL m_bLogin;
	virtual void DoDataExchange(CDataExchange* pDX);    
	virtual BOOL DestroyWindow();
	virtual BOOL OnInitDialog();
BOOL OnEraseBkgnd(CDC* pDC);
	DECLARE_MESSAGE_MAP()
	afx_msg void OnPaint();
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg LRESULT OnMsgQueryFinish(WPARAM wParam, LPARAM lParam);
};
