#pragma once
#include "../Resource.h"
#include "../dlg_widgets.h"

class CSecurityPane : public CDialogEx
{
	
public:
	CSecurityPane(CWnd* pParent);
	virtual ~CSecurityPane();

	void DrawBackground(CDC* pCmpDC, CDC* pDC, const CRect& rcDest, int xSrc, int ySrc);
	void BuildBackground();
	void SetBtnCmdID(UINT uID) { m_uToolBtnID = uID; }
	CPoint m_ptShow;
public:
	
		
	enum { IDD = IDD_SEC_PANE };
	




	
	
	virtual void DoDataExchange(CDataExchange* pDX);    
	virtual BOOL DestroyWindow();
	virtual BOOL OnInitDialog();
	virtual	BOOL PreTranslateMessage(MSG* pMsg);
	virtual INT_PTR DoModal();
	virtual void OnCancel();
	

	
protected:

	BOOL PtInBtns(const CPoint& point);
	BOOL PtInMainTools(const CPoint& point);

	CBitmap* m_pBackGround;

	CStaticBtn m_btnOpenPwd;
	CStaticBtn m_btnPermPwd;
	CStaticBtn m_btnSecAttr;
	
	UINT m_uToolBtnID;
	
	BOOL m_bMouseEnter;
	HWND m_hParent;

	IPDF_DIBitmap* m_pBmpOpenPwd;
	IPDF_DIBitmap* m_pBmpPermPwd;
	IPDF_DIBitmap* m_pBmpSecAttr;
	HBRUSH m_hBg;
	
	
	afx_msg void OnPaint();
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
	afx_msg LRESULT OnMouseLeave(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnMouseHover(WPARAM wParam, LPARAM lParam);
	afx_msg void OnCancelMode();
	
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnStnClickedStaticOpenPwd();
	afx_msg void OnStnClickedStaticPermPwd();
	afx_msg void OnStnClickedStaticSecAttr();
	
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	enum {
		CBS_OVER = 0x00000001,
		CBS_FOCUS = 0x00000002,
		CBS_SELECTED = 0x00000004,
		CBS_TRACKING = 0x00000008
	};
	UINT m_uStatus;
};
