#pragma once

#include "dlg_widgets.h"
#include "AmdEdtLoginDlg.h"


class CRestartDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CRestartDlg)

public:
	CRestartDlg(CWnd* pParent = nullptr);   
	virtual ~CRestartDlg();



	enum { IDD = IDD_RESTART };

public:
	
protected:
	CAmdEdt_LoginButton m_btnOK;
	CAmdEdt_LoginButton m_btnCancel;
	IPDF_DIBitmap* m_pBmpIcon;

	
	
	CString m_csTitle;
	CRect m_rcTitle;
	HBRUSH m_hBg;
	CRect m_rcCloseBtn;
	BOOL m_bClickCloseBtn;
	BOOL m_bHoverCloseBtn;
	
	virtual void DoDataExchange(CDataExchange* pDX);    
	virtual BOOL OnInitDialog();
	virtual BOOL DestroyWindow();
	
	void AdjustButtonsForText();
	LRESULT DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
	afx_msg void OnPaint();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	DECLARE_MESSAGE_MAP()
};
