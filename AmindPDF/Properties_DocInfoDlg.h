#pragma once



class iAmdEdt_Document;
class CDocInfoDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CDocInfoDlg)

public:
	CDocInfoDlg(CWnd* pParent = nullptr);   
	virtual ~CDocInfoDlg();



	enum { IDD = IDD_DOCINFO };

	iAmdEdt_Document* m_pAmdDoc;
protected:
	HBRUSH m_hBg;
	HBRUSH m_hBg2;
	CFont m_fontItemTitle;
	virtual void DoDataExchange(CDataExchange* pDX);    
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
	afx_msg void OnPaint();
	afx_msg void OnDestroy();
	DECLARE_MESSAGE_MAP()
	void DrawBlockTitle(Gdiplus::Graphics& g);
	void DrawItemTitles(Gdiplus::Graphics& g);
	void DrawEditBorders(Gdiplus::Graphics& g);
public:
	virtual BOOL OnInitDialog();
};
