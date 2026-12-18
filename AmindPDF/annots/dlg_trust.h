#pragma once
#include "../resource.h"
class CAmdEdt_TrustLanchFileDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CAmdEdt_TrustLanchFileDlg)

public:
	CAmdEdt_TrustLanchFileDlg(CWnd* pParent = nullptr);   
	virtual ~CAmdEdt_TrustLanchFileDlg();


	
	
	enum { IDD = IDD_FILETRUSTPROMPT};
	
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    

	DECLARE_MESSAGE_MAP()
public:

	virtual BOOL OnInitDialog();
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);

	CString m_csFile;
};

class CAmdEdt_TrustWebSiteDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CAmdEdt_TrustWebSiteDlg)

public:
	CAmdEdt_TrustWebSiteDlg(CWnd* pParent = nullptr);   
	virtual ~CAmdEdt_TrustWebSiteDlg();


	
	
	enum { IDD = IDD_TRUSTWEBSITE};
	
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    

	DECLARE_MESSAGE_MAP()
public:

	virtual BOOL OnInitDialog();
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);

	CString m_csURL;
};