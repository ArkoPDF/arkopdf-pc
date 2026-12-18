#pragma once
#include "../Resource.h"

#include "../dlg_widgets.h"
#include "CMyComboBox.h"

class CEditTextPane : public CDialogEx
{
	
public:
	CEditTextPane(CWnd* pParent);
	virtual ~CEditTextPane();

	void DrawBackground(CDC* pCmpDC, CDC* pDC, const CRect& rcDest, int xSrc, int ySrc);
	void BuildBackground();
	void CalcSize(int&w, int& h);
	
	void SetBold(BOOL bBold);
	void SetItalic(BOOL bItalic);
	void SetTextColor(COLORREF clr);
	void SetUnerline(BOOL bUnder);
	void SetStrikeout(BOOL bStrikeout);
	void SetFont(const CString& csFontName);
	void SetFontSize(float size);
	void SetScript(int nScript);
	void SetAlign(int nAlign);
	void SetCharSpace(float space);
	void SetLineSpace(float space);
	void CheckAlignBtn(int nAlign);
	void UpdateFormatUI(IPDF_Font* pFont, float font_size, int align,
		BOOL bItalic, BOOL bBold, BOOL bUnderline, BOOL bStrikeout, int nScript, COLORREF clrText,
		float char_space, float word_space, float line_space);
public:
	
		
	enum { IDD = IDD_EDITTEXT_PANE};
	




	
	



	virtual BOOL DestroyWindow();
	virtual BOOL OnInitDialog();
	virtual	BOOL PreTranslateMessage(MSG* pMsg);

	

	
protected:
	void LayoutBtns();
	BOOL PtInBtns(const CPoint& point);
	void InitFonts();
	void InitFontSize();
	CToolTipCtrl m_TipCtrl;
	CBitmap* m_pBackGround;

	IPDF_DIBitmap* m_pBmpTip;
	CString m_csCurFontName;
	





	












	BOOL m_bMouseEnter;

	CFont* m_pCurFont;
	
	float m_fFontSize;
	COLORREF m_clrText;
	BOOL m_bBold;
	BOOL m_bItalic;
	BOOL m_bUnderline;
	BOOL m_bStrikeout;
	int m_nScript;
	int m_nAlign;
	float m_fCharSpace;
	float m_fLineSpace;
	HWND m_hParent;
	BOOL m_bInit;
	CPoint m_ptLBtnDown;

	CTypedPtrArray<CPtrArray, IPDF_DIBitmap*> m_arrBtnBmps;
	CTypedPtrArray<CPtrArray, CRect*> m_arrBtnRect;
	int m_iHovBtn;
	int m_iPressedBtn;
	
	
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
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
	afx_msg LRESULT OnUserMsgComboSelChange(WPARAM wParam, LPARAM lParam);
	afx_msg void OnCbnKillfocusComboFontSize();
	
	afx_msg void OnBnClickedBtnColor();
	afx_msg void OnBnClickedBtnBold();
	afx_msg void OnBnClickedBtnItalic();
	afx_msg void OnBnClickedBtnUnderline();
	afx_msg void OnBnClickedBtnAlignLeft();
	afx_msg void OnBnClickedBtnAlignCenter();
	afx_msg void OnBnClickedBtnAlignRight();
	afx_msg void OnBnClickedBtnAlignAjust();
	afx_msg void OnBnClickedBtnSupperScript();
	afx_msg void OnBnClickedBtnSubScript();
	afx_msg void OnCancelMode();
	afx_msg void OnActivate(UINT nState, CWnd* pWndOther, BOOL bMinimized);
	
	DECLARE_MESSAGE_MAP()
public:

	enum {
		CBS_OVER = 0x00000001,
		CBS_FOCUS = 0x00000002,
		CBS_SELECTED = 0x00000004,
		CBS_TRACKING = 0x00000008
	};

	UINT m_uStatus;

};