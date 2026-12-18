#pragma once
#include "../Resource.h"

#include "CMyComboBox.h"
#include "../dlg_widgets.h"

class CEditImgPane : public CDialogEx
{
	
public:
	CEditImgPane(CWnd* pParent);
	virtual ~CEditImgPane();

	void DrawBackground(CDC* pCmpDC, CDC* pDC, const CRect& rcDest, int xSrc, int ySrc);
	void BuildBackground();

	void Init(iAmdEdt_PageView* pPageView, IPDF_PageObject* pObj) {
		m_pPageView = pPageView; m_pImgObj = pObj;
	}
	BOOL IsLimitWH() { return m_bFixeWH; }
	
	
	
	void ClearObj() { KillTimer(1); KillTimer(2); KillTimer(3); m_pPageView = NULL; m_pImgObj = NULL; }
	void UpdateImgSize();
	void SetFixedWH(BOOL bFixed) { m_bFixeWH = bFixed; }
public:
	
		
	enum { IDD = IDD_EDITIMG_PANE };
	




	
	
	virtual void DoDataExchange(CDataExchange* pDX);    
	virtual BOOL DestroyWindow();
	virtual BOOL OnInitDialog();
	virtual	BOOL PreTranslateMessage(MSG* pMsg);

	

	
protected:
	CToolTipCtrl m_TipCtrl;
	iAmdEdt_PageView* m_pPageView;
	IPDF_PageObject* m_pImgObj;
	CBitmap* m_pBackGround;
	CAmdEdt_ImgBtn m_btnRL;
	CAmdEdt_ImgBtn m_btnRR;
	CAmdEdt_ImgBtn m_btnExport;
	CAmdEdt_ImgBtn m_btnClip;
	CAmdEdt_ImgBtn m_btnReplace;
	CAmdEdt_ImgBtn m_btnDel;
	CAmdEdt_ImgBtn m_btnLimitWH;
	CAmdEdt_Edit m_edtW;
	CAmdEdt_Edit m_edtH;
	CFont m_fontEdit;
	CTypedPtrArray<CPtrArray, IPDF_DIBitmap*> m_lsIcons;
	BOOL m_bInit;
	BOOL m_bUpdatWH;
	
	BOOL m_bMouseEnter;
	HWND m_hParent;

	float m_fW;
	float m_fH;
	BOOL m_bFixeWH;
	void LoadImgSize();
	void SetImgSizeToPDF();
	
	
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
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	
	
	afx_msg void OnBnClickedBtnRL();
	afx_msg void OnBnClickedBtnRR();
	afx_msg void OnBnClickedBtnExport();
	afx_msg void OnBnClickedBtnClip();
	afx_msg void OnBnClickedBtnRepalce();
	afx_msg void OnBnClickedBtnDel();
	afx_msg void OnBnClickedBtnLimitWH();
	afx_msg void OnStnClickedStaticUnit();
	afx_msg void OnCancelMode();
	
	DECLARE_MESSAGE_MAP()
public:

	enum {
		CBS_OVER = 0x00000001,
		CBS_FOCUS = 0x00000002,
		CBS_SELECTED = 0x00000004,
		CBS_TRACKING = 0x00000008
	};

	UINT m_uStatus;

	afx_msg void OnEnChangeEditWidth();
	afx_msg void OnEnChangeEditHeight();
	afx_msg void OnTimer(UINT_PTR nIDEvent);
};