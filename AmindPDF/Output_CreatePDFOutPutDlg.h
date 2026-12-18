#pragma once




class CCreatePDFOutPutDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CCreatePDFOutPutDlg)

public:
	CCreatePDFOutPutDlg(CWnd* pParent = nullptr);   
	virtual ~CCreatePDFOutPutDlg();

BOOL m_bAllInOne;
BOOL m_bOpen;
BOOL m_bSameFolder;
	CString m_csFolder;


	enum { IDD = IDD_CREATEPDF_OUTPUT };


protected:
	virtual void DoDataExchange(CDataExchange* pDX);    
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedCheckOpen();
	afx_msg void OnBnClickedRadioAllinone();
	afx_msg void OnBnClickedRadioSingle();
	afx_msg void OnBnClickedRadioSamefolder();
	afx_msg void OnBnClickedRadioSelectfolder();
	afx_msg void OnBnClickedButton1();
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
};
