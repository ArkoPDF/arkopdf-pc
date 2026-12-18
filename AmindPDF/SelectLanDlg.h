#pragma once









class CSelectLanDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CSelectLanDlg)

public:
	CSelectLanDlg(CWnd* pParent = nullptr);   
	virtual ~CSelectLanDlg();

	enum { IDD = IDD_OCRLAN };
	CComboBox m_cmbLangs;
	CComboBox m_cmbProvider;  
	CStatic   m_lblProvider;
	CStringArray m_arrTags;   
	CString m_csLans;         

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	afx_msg void OnDestroy();
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnBnClickedOk();
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
};
