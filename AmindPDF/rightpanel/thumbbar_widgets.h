#pragma once
#include "../Resource.h"
#include "../floatwnd/CMyComboBox.h"
class CAmdEdt_TextFormatGroup;
class CAmdEdt_ToolBtnGroup;
class CAmdEdt_TitleBtn;
class CAmdEdt_TextFormatView;

class CThumbBaseDlg : public CDialogEx
{
	
public:
	CThumbBaseDlg(CWnd* pParent, const CRect& rcPos, BOOL bTransparentVisible);
	virtual ~CThumbBaseDlg();

	void SetChild(UINT uDlgID) { m_uChildID = uDlgID; }
	void DrawBackground(CDC* pCmpDC, CDC* pDC, const CRect& rcDest, int xSrc, int ySrc);
	
	int m_iCurSelFont;
	CString m_csFont;
	int m_iCurSelFontSize;
	CString m_csFontSize;
	COLORREF m_Color;
	int m_nAlign;

	
	float m_fLineWidth;
	CWnd* m_pFormatWnd;
	int m_nView; 
	BOOL m_bFillColor;
public:
	
		
	enum { IDD = IDD_THUMBBASE};
	




	
	
	virtual void DoDataExchange(CDataExchange* pDX);    
	virtual void OnOK();
	virtual void OnCancel();
	virtual BOOL DestroyWindow();
	virtual BOOL OnInitDialog();
	virtual	BOOL PreTranslateMessage(MSG* pMsg);
	
	void BuildBackground();
	
protected:
	CBitmap* m_pBackGround;
	CFont           m_cFont;
	LONG            m_iFontHeight;
	HWND			m_hParent;
	CRect			m_rcPosition;
	CRgn m_rgn;
	CDialogEx* m_pChildDlg;
	UINT m_uChildID;
	
	
	afx_msg void OnPaint();
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg LRESULT OnUserDroplistCanceled(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnUserCancelMode(WPARAM wParam, LPARAM lParam);
	
	DECLARE_MESSAGE_MAP()
};

#define FONT_THUMBDLG  0
#define FONTSIZE_THUMBGLG 1
class CThumbFontDlg : public CDialogEx
{
public:
	CThumbFontDlg(CWnd* pParent = NULL);
	virtual ~CThumbFontDlg();
	void InitFonts();
	CMyComboBox m_cmbFonts;
	CMyComboBox m_cmbFontSize;
	float m_fFontSize;
	void InitFontSize();
	HBRUSH m_hBkBrush;

	int m_nFontOrSize;
	
	int m_iCurSelFont;
	int m_iCurSelFontSize;
	CString m_csFont;
	CString m_csFontSize;
	CAmdEdt_TextFormatView* m_pTextFormatView;
public:
	
		
	enum { IDD = IDD_THUMBFONT};
	


	virtual BOOL DestroyWindow();
	virtual BOOL OnInitDialog();
	virtual void DoDataExchange(CDataExchange* pDX);    
protected:



	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg LRESULT OnUserMsgComboSelChange(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()
};


class CThumbTextAlginDlg : public CDialogEx
{
public:
	CThumbTextAlginDlg(CWnd* pParent = NULL);
	virtual ~CThumbTextAlginDlg();
	HBRUSH m_hBkBrush;
	enum {
		CBS_OVER = 0x00000001,
		CBS_FOCUS = 0x00000002,
		CBS_SELECTED = 0x00000004,
		CBS_TRACKING = 0x00000008
	};
	UINT m_uStatus;
	int m_nAlign;
	CAmdEdt_TextFormatView* m_pTextFormatView;
protected:
	CAmdEdt_TitleBtn* HitTestBtns(const CPoint& point);
	CAmdEdt_TextFormatGroup* m_pAlignGroup;
	CAmdEdt_TitleBtn* m_pCurHoveringBtn;
	CAmdEdt_TitleBtn* m_pCurSelBtn;
	
public:
	
		
	enum { IDD = IDD_THUMBALIGN };
	


	virtual BOOL DestroyWindow();
	virtual BOOL OnInitDialog();
	BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnPaint();
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	DECLARE_MESSAGE_MAP()


};

class CAmdEdt_AnnotPropertyView;
class CThumbColorDlg : public CDialogEx
{
public:
	CThumbColorDlg(CWnd* pParent = NULL);
	virtual ~CThumbColorDlg();
	HBRUSH m_hBkBrush;
	enum {
		CBS_OVER = 0x00000001,
		CBS_FOCUS = 0x00000002,
		CBS_SELECTED = 0x00000004,
		CBS_TRACKING = 0x00000008
	};
	UINT m_uStatus;
	COLORREF m_Color;
	CAmdEdt_TextFormatView* m_pTextFormatView;
	CAmdEdt_AnnotPropertyView* m_pAnnotView;
	BOOL m_bFillColor;
	
protected:
	CAmdEdt_TitleBtn* HitTestBtns(const CPoint& point);
	CAmdEdt_ToolBtnGroup* m_pClrGroup;
	CAmdEdt_TitleBtn* m_pCurHoveringBtn;
	CAmdEdt_TitleBtn* m_pCurSelBtn;
	
	void OnColorX(UINT uBtnID);
	void OnFillColorX(UINT uBtnID);
public:
	
		
	enum { IDD = IDD_THUMBALIGN };
	


	virtual BOOL DestroyWindow();
	virtual BOOL OnInitDialog();
	BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnPaint();
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);

	afx_msg void OnColor();
	afx_msg void OnColor1();
	afx_msg void OnColor2();
	afx_msg void OnColor3();
	afx_msg void OnColor4();
	afx_msg void OnColor5();

	afx_msg void OnFillColor();
	afx_msg void OnFillColor1();
	afx_msg void OnFillColor2();
	afx_msg void OnFillColor3();
	afx_msg void OnFillColor4();
	afx_msg void OnFillColor5();
	DECLARE_MESSAGE_MAP()

};

class CThumbLineWidthDlg : public CDialogEx
{
public:
	CThumbLineWidthDlg(CWnd* pParent = NULL);
	virtual ~CThumbLineWidthDlg();
	void InitLineWidth();
	CMyComboBox m_cmbLineWidth;
	float m_fLineWidth;
	
	HBRUSH m_hBkBrush;
	CAmdEdt_AnnotPropertyView* m_pAnnotView;
public:
	
		
	enum { IDD = IDD_THUMBLINEWIDTH };
	


	virtual BOOL DestroyWindow();
	virtual BOOL OnInitDialog();
	virtual void DoDataExchange(CDataExchange* pDX);    
protected:
	
	
	
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg LRESULT OnUserMsgComboSelChange(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()
};

