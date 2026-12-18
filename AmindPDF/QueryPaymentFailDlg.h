#pragma once

#include "titlebar/mainfrm_titlebtns.h"

class CAmdEdt_TitleBtn;
class CAmdEdt_ToolBtnGroup;
class IPDF_DIBitmap;

class CRoundBtn : public CAmdEdt_TitleBtn
{
public:
	CRoundBtn();
	virtual ~CRoundBtn();


	virtual void DrawButton(Gdiplus::Graphics&  g, CDC* pDC, IPDF_WindowsDevice* pWinDC);
	void SetBorderInfo(BOOL bRound, BOOL bDrawBorder) { m_bRound = bRound; m_bDrawBorder = bDrawBorder; }
	COLORREF m_clrFill;
	COLORREF m_clrFillHover;
	COLORREF m_clrBorder;
protected:
	BOOL m_bRound;
	BOOL m_bDrawBorder;
};


class CQueryPaymentFailDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CQueryPaymentFailDlg)

public:
	CQueryPaymentFailDlg(CWnd* pParent = nullptr);   
	virtual ~CQueryPaymentFailDlg();



	enum { IDD = IDD_PAYMENT_FAILED };

	
	CString m_csTTID;
	CStringA m_csQueryRespone;
protected:
	HBRUSH m_hBkBrush;
	CFont m_fontTitle;
	CFont m_fontBtn;
	CString m_csTip1;
	CString m_csTip2;
	CAmdEdt_ToolBtnGroup* m_pBtnGroup;
	CAmdEdt_TitleBtn* m_pCurHoveringBtn;
	CString m_csLoginName;
	CString m_csLoginPwd;

	CAmdEdt_TitleBtn* HitTestBtns(const CPoint& point);
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    
	virtual BOOL DestroyWindow();
	virtual BOOL OnInitDialog();
	BOOL OnEraseBkgnd(CDC* pDC);
	DECLARE_MESSAGE_MAP()
	afx_msg void OnPaint();
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnRequery();

};
