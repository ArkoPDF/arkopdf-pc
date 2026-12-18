#pragma once
#include "resource.h"
#include "AmdEdt_Widgets.h"
#include "AmdEdtLoginDlg.h"
#include "dlg_widgets.h"

struct _FixedPageSizeItem
{
	CString		csName;
	int			width;
	int			height;
};
typedef CArray<_FixedPageSizeItem, _FixedPageSizeItem&> CFixedPageSizeArray;

class CBlankPageSettingDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CBlankPageSettingDlg)

public:
	CBlankPageSettingDlg(CWnd* pParent = nullptr);   
	virtual ~CBlankPageSettingDlg();

	float m_fWidth;
	float m_fHeight;
	int m_nPages;
	CString m_csDestTitle;
	
	enum { IDD = IDD_BLANKSETTINGS};
	
public:
	virtual LRESULT DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	virtual BOOL PreTranslateMessage(MSG* pMsg);

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    
	virtual BOOL OnInitDialog();
	virtual void OnOK();

	afx_msg void OnDeltaposPages(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnSelchangePageSize();
	afx_msg void OnSelchangePageDirect();
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);

	afx_msg void OnPaint();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnBnClickedBtnUp();
	afx_msg void OnBnClickedBtnDwon();
	afx_msg LRESULT OnSelchangeCombo(WPARAM wParam, LPARAM lParam);





	DECLARE_MESSAGE_MAP()

	void ShowCutomCtrls(BOOL bShow);
private:
	CFixedPageSizeArray m_arrFixedSize;




	CAmdEdt_LoginButton m_btnOK;
	CAmdEdt_LoginButton m_btnCancel;
	CAmdEdt_Edit m_edtTitle;
	CAmdEdt_Edit m_edtPages;
	CAmdEdt_Edit m_edtW;
	CAmdEdt_Edit m_edtH;
	CAmdEdt_ImgBtn m_btnUp;
	CAmdEdt_ImgBtn m_btnDown;
	CAmdEdt_ComboBox m_cmbPageType;
	CAmdEdt_ComboBox m_cmbDirect;

	CRect m_rcEdtW;
	CRect m_rcEdtH;
	BOOL m_bHoverEdtW;
	BOOL  m_bHoverEdtH;
	
	int m_nDirect;

	HBRUSH m_hBg;
	CString m_csTitle;
	CRect m_rcTitleBar;
	CRect m_rcCloseBtn;
	BOOL m_bHoverCloseBtn;
	BOOL m_bClickCloseBtn;

	CRect m_rcEdtSize;
	CRect m_rcEdtDirect;
	BOOL m_bHoverEdtSize;
	BOOL m_bHoverEdtDirect;
};