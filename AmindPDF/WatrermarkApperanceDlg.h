#pragma once




class CWatrermarkApperanceDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CWatrermarkApperanceDlg)

public:
	CWatrermarkApperanceDlg(CWnd* pParent = nullptr);   
	virtual ~CWatrermarkApperanceDlg();
public:
	BOOL				m_bDisplay;
	BOOL				m_bPrinting;
	BOOL				m_bKeepSize;


	enum { IDD = IDD_WM_APPERANCE };


protected:
	virtual void DoDataExchange(CDataExchange* pDX);    
	virtual void OnOK();
	virtual BOOL OnInitDialog();
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
	DECLARE_MESSAGE_MAP()
};
