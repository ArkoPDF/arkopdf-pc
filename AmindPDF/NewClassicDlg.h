#pragma once




class CNewClassicDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CNewClassicDlg)

public:
	CNewClassicDlg(CWnd* pParent = nullptr);   
	virtual ~CNewClassicDlg();



	enum { IDD = IDD_NEWCLASSIC };

public:
	virtual LRESULT DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
protected:
	virtual BOOL OnInitDialog();
	virtual void DoDataExchange(CDataExchange* pDX);    
	afx_msg void OnBnClickedOk();
	DECLARE_MESSAGE_MAP()
	
public:
	CString m_csNewClassic;
};
