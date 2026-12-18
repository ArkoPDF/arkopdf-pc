#pragma once
#include "CMyComboBox.h"
class CAmdEdt_TitleBtn;
class CAmdEdt_ToolBtnGroup;


class CAmdEdt_EditFastToolPane : public CWnd
{
public:
	CAmdEdt_EditFastToolPane();
	~CAmdEdt_EditFastToolPane();
	enum {
		CBS_OVER = 0x00000001,
		CBS_FOCUS = 0x00000002,
		CBS_SELECTED = 0x00000004,
		CBS_TRACKING = 0x00000008
	};
	UINT m_uStatus;
	CAmdEdt_TitleBtn* HitTestBtns(const CPoint& point);

	void SetCmdTargetWnd(CWnd* pWnd);
	CWnd* GetCmdTargetWnd() { return m_pCmdTargetWnd; }
	void SetBtnCheck(BOOL bCheck, int iBtn);
	void SetBtnStartPos(const CPoint& point);
	void Show(BOOL bShow);
	void CalculateLayout(CRect& rect);
	
	void EnableBtn(UINT nCmdID, BOOL bEnable);
	void SetBlend(int nBlend, BOOL bReDraw);


	BOOL IsAutoHide() { return m_bAutoHide; }
	void SetAutoHide(BOOL bAuto) { m_bAutoHide = bAuto; }
	void GetCurSel(int& iFont, int& iFontSize);
	
	void UpdateUI(IPDF_Font* pFont, float font_size, int align,
		BOOL bItalic, BOOL bBold, BOOL bUnderline, BOOL bStrikeout, int nScript,
		float char_space, float word_space, float line_space);
protected:
	void InitFonts();
	void InitFontSize();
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
	CString m_csFontName;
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

	CAmdEdt_ToolBtnGroup* m_pFontBtnGroup;
	CAmdEdt_ToolBtnGroup* m_pParaBtnGroup;
	CAmdEdt_TitleBtn* m_pCurMouseOverBtn;
	CAmdEdt_TitleBtn* m_pCurSelBtn;


	CWnd* m_pCmdTargetWnd;
	int m_nBtns;
	CRect m_rcTitleBar;

	BOOL m_nBlendAplah;
	CBitmap* m_pBackGround;

	CMyComboBox m_cmbFonts;
	CMyComboBox m_cmbFontSize;
	BOOL m_bAutoHide;


protected:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnDestroy();
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
	afx_msg LRESULT OnMouseLeave(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnMouseHover(WPARAM wParam, LPARAM lParam);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnMove(int x, int y);
	afx_msg void OnMoving(UINT fwSide, LPRECT pRect);
	afx_msg void OnTimer(UINT_PTR nIDEvent);


	afx_msg LRESULT OnUserMsgComboSelChange(WPARAM wParam, LPARAM lParam);
	afx_msg void OnCbnKillfocusComboFontSize();


	afx_msg void OnFontSizeUp();
	afx_msg void OnFontSizeDown();
	afx_msg void OnBold();
	afx_msg void OnItalic();
	afx_msg void OnUnderline();
	afx_msg void OnStrikeout();
	afx_msg void OnColor();
	afx_msg void OnAlignLeft();
	afx_msg void OnAlignCenter();
	afx_msg void OnAlignRight();
	afx_msg void OnAlignAdjusty();
	afx_msg void OnSupperScript();
	afx_msg void OnSubScript();
	afx_msg void OnCharSpace();
	afx_msg void OnLineSpace();
	
};
