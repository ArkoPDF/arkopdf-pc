#pragma once
#include "../floatwnd/CMyComboBox.h"

class CAmindPDFDoc;
class iAmdEdt_Document;

class CAmdEdt_TextFormatGroup;
class CAmdEdt_ToolBtnGroup;
class CAmdEdt_TitleBtn;

class CAmdEdt_TextFormatView : public CView
{
	DECLARE_DYNCREATE(CAmdEdt_TextFormatView)
public:
	CAmdEdt_TextFormatView();
	virtual ~CAmdEdt_TextFormatView();
	void SetAmdEdtDoc(CAmindPDFDoc* pDoc) { m_pAmdEdtDoc = pDoc; }
	CAmindPDFDoc* GetAmdEdtDoc() { return m_pAmdEdtDoc; }
	void CalcLayoutSize(int& width, int& height);
	CAmdEdt_TitleBtn* HitTestBtns(const CPoint& point, CAmdEdt_ToolBtnGroup*& pGroup);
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
	void EnableBtn(UINT nCmdID, BOOL bEnable);
	BOOL IsGroup(CAmdEdt_TitleBtn* pBtn1, CAmdEdt_TitleBtn* pBtn2);
	void UpdateFormatUI(IPDF_Font* pFont, float font_size, int align,
		BOOL bItalic, BOOL bBold, BOOL bUnderline, BOOL bStrikeout, int nScript, COLORREF clrText,
		float char_space, float word_space, float line_space);
public:
	virtual void OnInitialUpdate();
	virtual void OnDraw(CDC* pDC);  
	virtual BOOL PreTranslateMessage(MSG* pMsg);

	enum {
		CBS_OVER = 0x00000001,
		CBS_FOCUS = 0x00000002,
		CBS_SELECTED = 0x00000004,
		CBS_TRACKING = 0x00000008
	};
	UINT m_uStatus;
	CView* m_pLeftNavView;
	CToolTipCtrl m_TipCtrl;
	CString m_csFont;
	CString m_csFontSize;
	void OnThumbFontChange(int iFont);
	void OnThumbFontSizeChange(int iFontSize);
	void OnThumbAlignChange(int nAlign);
	void OnThumbTextClrChange(COLORREF clr);
protected:
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnClose();
	afx_msg void OnDestroy();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
	afx_msg LRESULT OnMouseLeave(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnMouseHover(WPARAM wParam, LPARAM lParam);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	
	
	

	afx_msg LRESULT OnUserMsgComboSelChange(WPARAM wParam, LPARAM lParam);
	afx_msg void OnCbnKillfocusComboFontSize();
	afx_msg LRESULT OnUserMsgComboItemOvering(WPARAM wParam, LPARAM lParam);
	
	
	afx_msg void OnFontSizeUp();
	afx_msg void OnFontSizeDown();
	afx_msg void OnBold();
	afx_msg void OnItalic();
	afx_msg void OnUnderline();
	afx_msg void OnStrikeout();
	afx_msg void OnColor();
	afx_msg void OnColor1();
	afx_msg void OnColor2();
	afx_msg void OnColor3();
	afx_msg void OnColor4();
	afx_msg void OnColor5();
	afx_msg void OnAlignLeft();
	afx_msg void OnAlignCenter();
	afx_msg void OnAlignRight();
	afx_msg void OnAlignAdjusty();
	afx_msg void OnSupperScript();
	afx_msg void OnSubScript();
	afx_msg void OnCharSpace();
	afx_msg void OnLineSpace();

	afx_msg void OnThumbFont();
	afx_msg void OnThumbFontsize();
	afx_msg void OnThumbAlign();
	afx_msg void OnThumbFontClr();

	afx_msg void OnEditUndo();
	afx_msg void OnEditRedo();
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
protected:
	void InitFontSize();
	void InitFonts();
	void OnColorX(UINT uBtnID);
protected:
	CAmindPDFDoc* m_pAmdEdtDoc;
	CAmdEdt_ToolBtnGroup* m_pThmbnGroup;

	





	CAmdEdt_TextFormatGroup* m_pAlignGroup;
	CAmdEdt_ToolBtnGroup* m_pTextPropertiesGroup;

	CAmdEdt_ToolBtnGroup* m_pClrGroup;
	CRect m_rcDemoArea;
	CAmdEdt_TitleBtn* m_pCurHoveringBtn;
	CAmdEdt_TitleBtn* m_pCurSelBtn;

	CMyComboBox m_cmbFonts;
	CMyComboBox m_cmbFontSize;
	CFont* m_pCurFont;
	CString m_csSample;
	CFont m_fontLabel;
	CRect m_rcFontLable;
	CRect m_rcClrLable;
	CRect m_rcFontLine;


	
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
	int m_iCurHoveringFontItem;
	int m_iCurHoveringFontSizeItem;
	BOOL m_bCurHoveringUnderline;
	BOOL m_bCurHoveringStrikeout;
	unsigned int m_clrCurHovering;
	BOOL m_bHoveringBold;
	BOOL m_bHoveringItalic;
	void InitHoveringData();
};