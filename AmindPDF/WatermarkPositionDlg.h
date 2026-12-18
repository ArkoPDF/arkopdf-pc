#pragma once

#include "watermarksettinDlg.h"

#define UM_POSITIONCHANGE	WM_USER	+ 101
#define UM_PAGERANGECHANGE	WM_USER + 102
#define NM_VERTIVALUE	10000
#define NM_VERTIALIGN	10001
#define NM_HORIZVALUE	10002
#define NM_HORIZALIGN	10003
#define NM_UNIT			10004
class CWatermarkPositionDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CWatermarkPositionDlg)

public:
	CWatermarkPositionDlg(CWnd* pParent = nullptr);   
	virtual ~CWatermarkPositionDlg();

	void GetOffset(float& x, float& y);
	void SetOffset(float fHorizValue, float fVertiValue, UINT nUnit);
	void SetAlignment(UINT nHorizOrigin, UINT nVertiOrigin);
BOOL Create(CWnd *pParent, const CRect& rect);
	
	void SetFocus()
	{
		if (NULL != m_pLastFocusWnd)
			m_pLastFocusWnd->SetFocus();
	}

BOOL OnTrackTabOrder(void);

	void SetNextEdit(CEdit* pEdit)
	{
		m_pNextEdit = pEdit;
	}
public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);


	enum { IDD = IDD_WM_POSITION };


protected:
	virtual void DoDataExchange(CDataExchange* pDX);    

protected:
	void UpdateUnit(CComboBox* pUnitCom);
	void InitUI(void);

	void UpdateOffsetUIData(void);
	void UpdateOriginUIData(void);

		
		
	virtual BOOL OnInitDialog();
	afx_msg void OnSelchangeCmCbVuint();
	afx_msg void OnSelchangeCmCbHuint();
	afx_msg void OnSelchangeCmCbVFrom();
	afx_msg void OnSelchangeCmCbHFrom();
	afx_msg void OnDeltaposCmSpVeritical(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposCmSpHorizontal(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnKillfocusCmEtVeritical();
	afx_msg void OnKillfocusCmEtHorizontal();
	afx_msg void OnChangeCmEtVeritical();
	afx_msg void OnChangeCmEtHorizontal();
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
	
	DECLARE_MESSAGE_MAP()

private:
	CWnd*			m_pLastFocusWnd;		
	
	BOOL			m_bAllPages;
	UINT			m_uSubSet;
	int 			m_uPageCount;
	int				m_nFrom;
	int				m_nTo;

	
	float			m_fHorizValue;
	float			m_fVertiValue;
	UINT				m_nHorizOrigin;
	UINT				m_nVertiOrigin;
	UINT				m_nUnit;
	CPDE_PDNumberEdit		m_neVDist;
	CPDE_PDNumberEdit		m_neHDist;
	CEdit*				m_pNextEdit;


private:
BOOL SendPCMsgToParent(WPARAM wParam = 0, LPARAM lParam = 0);
};
