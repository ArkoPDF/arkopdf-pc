#pragma once

#include "AmdEdtLoginDlg.h"


class CWatermarkExistDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CWatermarkExistDlg)

public:
	CWatermarkExistDlg(CWnd* pParent = nullptr);   
	virtual ~CWatermarkExistDlg();



	enum { IDD = IDD_PD_EXIST };

	CString m_csElementName;
protected:
	LRESULT DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	virtual void DoDataExchange(CDataExchange* pDX);    
	virtual BOOL OnInitDialog();
	virtual BOOL DestroyWindow();

	CAmdEdt_LoginButton m_btnUpdate;
	CAmdEdt_LoginButton m_btnAddNew;
	IPDF_DIBitmap* m_pBmpIcon;
	CString m_csTitle;
	CRect m_rcTitle;
	HBRUSH m_hBg;
	CRect m_rcCloseBtn;
	BOOL m_bClickCloseBtn;
	BOOL m_bHoverCloseBtn;
	
	afx_msg void OnPaint();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);

	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedCancel();
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
};
