#pragma once
#include "../Resource.h"

#include "../titlebar/mainfrm_titlebtns.h"
#include "CMyComboBox.h"
#include "../dlg_widgets.h"

class CAmdEdt_MainToolGroup;
class CAmdEdt_MainToolBtn;
class CAmdEdt_PlaceSignTool;
class IPDF_PageObject;

#define ANNOT_CLR_PANE_MARGIN_H	20
#define ANNOT_CLR_PANE_MARGIN_V	20
#define ANNOT_CLR_PANE_TITLE_COLOR_SPACE	12
#define ANNOT_CLR_PANE_BTN_SPACE	12
#define CLR_PANE_BACKGROUND	RGB(255,255,255)


class CAnnotColorPane : public CDialogEx
{
	
public:
	CAnnotColorPane(CWnd* pParent);
	virtual ~CAnnotColorPane();
	
	void DrawBackground(CDC* pCmpDC, CDC* pDC, const CRect& rcDest, int xSrc, int ySrc);
	void BuildBackground();
	void SetBtnCmdID(UINT uID) { m_uToolBtnID = uID; }
	COLORREF m_Color;
	void SetAnnot(IPDF_Annot* pAnnot, iAmdEdt_PageView* pPageView) 
	{
		m_pAnnot = pAnnot; m_pPageView = pPageView;
	}
	void SetAnnotType(int nType) { m_nAnnotType = nType; }
	BOOL IsFillOnly();
	void SetColor(COLORREF clr);
	void DoBtnEvent(int iBtn);
public:
	
		
	enum { IDD = IDD_ANNOT_COLOR_PANE};
	




	
	
	virtual void DoDataExchange(CDataExchange* pDX);    
	virtual void OnOK();
	virtual void OnCancel();
	virtual BOOL DestroyWindow();
	virtual BOOL OnInitDialog();
	virtual	BOOL PreTranslateMessage(MSG* pMsg);
	
	
	
	
protected:
	
	BOOL PtInBtns(const CPoint& point);
	BOOL PtInMainTools(const CPoint& point);
	void CheckClrBtn(UINT uID);
	void SetAnnotClr();
	void OnBtn(int iBtn);
	CBitmap* m_pBackGround;
	CFont m_fontClrTitle;
	BOOL m_bShowChildWnd;
	







	
	CRect m_rcCurClr;
	CTypedPtrArray<CPtrArray, CRect*> m_lsBtns;
	Color m_clrs[6];

	int m_iPressedBtn;
	int m_iHoveringBtn;
	IPDF_DIBitmap* m_pCheckIcon;

	UINT m_uToolBtnID;
	IPDF_Annot* m_pAnnot;
	iAmdEdt_PageView* m_pPageView;
	int m_nAnnotType;
	BOOL m_bMouseEnter;
	HWND m_hParent;
	
	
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
	afx_msg void OnActivate(UINT nState, CWnd* pWndOther, BOOL bMinimized);
	
		afx_msg LRESULT OnThemeChanged(WPARAM wParam, LPARAM lParam);
DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnStnClickedStaticIcon();
	afx_msg void OnBnClickedBtnColor1();
	afx_msg void OnBnClickedBtnColor2();
	afx_msg void OnBnClickedBtnColor3();
	afx_msg void OnBnClickedBtnColor4();
	afx_msg void OnBnClickedBtnColor5();
	afx_msg void OnBnClickedBtnColor6();
	afx_msg void OnBnClickedBtnCustomizecolor();
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	enum {
		CBS_OVER = 0x00000001,
		CBS_FOCUS = 0x00000002,
		CBS_SELECTED = 0x00000004,
		CBS_TRACKING = 0x00000008
	};
	UINT m_uStatus;
};


class CAnnotPencilPane : public CDialogEx
{
	
public:
	CAnnotPencilPane(CWnd* pParent);
	virtual ~CAnnotPencilPane();

	void DrawBackground(CDC* pCmpDC, CDC* pDC, const CRect& rcDest, int xSrc, int ySrc);
	void BuildBackground();
	void SetBtnCmdID(UINT uID) { m_uToolBtnID = uID; }
	COLORREF m_Color;
	void SetAnnot(IPDF_Annot* pAnnot, iAmdEdt_PageView* pPageView)
	{
		m_pAnnot = pAnnot; m_pPageView = pPageView;
	}
	void SetAnnotType(int nType) { m_nAnnotType = nType; }
	BOOL IsFillOnly();
	void SetOpacity(int op) { m_nOpactiy = op; }
	void SetThickness(int w) { m_nThickness = w; }
	void SetColor(COLORREF clr);
public:
	
		
	enum { IDD = IDD_ANNOT_PENCIL_PANE };
	




	
	
	virtual void DoDataExchange(CDataExchange* pDX);    
	virtual void OnOK();
	virtual void OnCancel();
	virtual BOOL DestroyWindow();
	virtual BOOL OnInitDialog();
	virtual	BOOL PreTranslateMessage(MSG* pMsg);

	

	
protected:
	void OnBtn(int iBtn);
	void DoBtnEvent(int iBtn);
	BOOL PtInBtns(const CPoint& point);
	BOOL PtInMainTools(const CPoint& point);
	void CheckClrBtn(UINT uID);
	
	void SetAnnotClr();
	CBitmap* m_pBackGround;
	CFont m_fontClrTitle;
	BOOL m_bShowChildWnd;
	








	CAmdEdt_Slider m_ctrlSliderOpacity;
	CAmdEdt_Slider m_ctrlSliderThickness;
	CMyComboBox m_cmbOpacity;
	CMyComboBox m_cmbThickness;

	CRect m_rcCurClr;
	CTypedPtrArray<CPtrArray, CRect*> m_lsBtns;
	Color m_clrs[6];
	
	int m_iPressedBtn;
	int m_iHoveringBtn;
	IPDF_DIBitmap* m_pCheckIcon;


	UINT m_uToolBtnID;
	IPDF_Annot* m_pAnnot;
	iAmdEdt_PageView* m_pPageView;
	int m_nAnnotType;
	BOOL m_bMouseEnter;
	int m_nOpactiy;
	int m_nThickness;
	HWND m_hParent;
	
	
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
	afx_msg LRESULT OnUserMsgComboSelChange(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnUserMsgComboItemOvering(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnUserDroplistCanceled(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnUserCancelMode(WPARAM wParam, LPARAM lParam);
	afx_msg void OnCancelMode();
	afx_msg void OnActivate(UINT nState, CWnd* pWndOther, BOOL bMinimized);
	
		afx_msg LRESULT OnThemeChanged(WPARAM wParam, LPARAM lParam);
DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnStnClickedStaticIcon();
	afx_msg void OnBnClickedBtnColor1();
	afx_msg void OnBnClickedBtnColor2();
	afx_msg void OnBnClickedBtnColor3();
	afx_msg void OnBnClickedBtnColor4();
	afx_msg void OnBnClickedBtnColor5();
	afx_msg void OnBnClickedBtnColor6();
	afx_msg void OnBnClickedBtnCustomizecolor();
	enum {
		CBS_OVER = 0x00000001,
		CBS_FOCUS = 0x00000002,
		CBS_SELECTED = 0x00000004,
		CBS_TRACKING = 0x00000008
	};

	UINT m_uStatus;

	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
};

class CAnnotRectPane : public CDialogEx
{
	
public:
	CAnnotRectPane(CWnd* pParent);
	virtual ~CAnnotRectPane();
	enum {
		CBS_OVER = 0x00000001,
		CBS_FOCUS = 0x00000002,
		CBS_SELECTED = 0x00000004,
		CBS_TRACKING = 0x00000008
	};

	UINT m_uStatus;
	void DrawBackground(CDC* pCmpDC, CDC* pDC, const CRect& rcDest, int xSrc, int ySrc);
	void BuildBackground();
	void SetBtnCmdID(UINT uID) { m_uToolBtnID = uID; }
	COLORREF m_Color;
	COLORREF m_FillColor;
	void SetAnnot(IPDF_Annot* pAnnot, iAmdEdt_PageView* pPageView)
	{
		m_pAnnot = pAnnot; m_pPageView = pPageView;
	}
	void SetAnnotType(int nType) { m_nAnnotType = nType; }
	void SetOpacity(int op) { m_nOpactiy = op; }
	void SetThickness(int w) { m_nThickness = w; }
	void SetColor(COLORREF clr);
	void SetFillColor(COLORREF clr);
public:
	
		
	enum { IDD = IDD_ANNOT_RECT_PANE};
	




	
	
	virtual void DoDataExchange(CDataExchange* pDX);    
	virtual void OnOK();
	virtual void OnCancel();
	virtual BOOL DestroyWindow();
	virtual BOOL OnInitDialog();
	virtual	BOOL PreTranslateMessage(MSG* pMsg);

	

	
protected:
	void OnBtn(int iBtn);
	void DoBtnEvent(int iBtn);
	void OnFillBtn(int iBtn);
	void DoFillBtnEvent(int iBtn);
	BOOL PtInBtns(const CPoint& point);
	BOOL PtInMainTools(const CPoint& point);
	void CheckClrBtn(UINT uID);
	void CheckFillClrBtn(UINT uID);
	void SetAnnotClr();
	void SetAnnotFillClr();
	CBitmap* m_pBackGround;
	CFont m_fontClrTitle;
	BOOL m_bShowChildWnd;
	















	CAmdEdt_Slider m_ctrlSliderOpacity;
	CAmdEdt_Slider m_ctrlSliderThickness;
	CMyComboBox m_cmbOpacity;
	CMyComboBox m_cmbThickness;

	CRect m_rcCurClr;
	CTypedPtrArray<CPtrArray, CRect*> m_lsBtns;
	Color m_clrs[6];
	
	int m_iPressedBtn;
	int m_iHoveringBtn;

	CRect m_rcCurFillClr;
	CTypedPtrArray<CPtrArray, CRect*> m_lsFillBtns;
	Color m_Fillclrs[6];
	
	int m_iFillPressedBtn;
	int m_iFillHoveringBtn;
	IPDF_DIBitmap* m_pCheckIcon;


	UINT m_uToolBtnID;
	IPDF_Annot* m_pAnnot;
	iAmdEdt_PageView* m_pPageView;
	int m_nAnnotType;
	BOOL m_bMouseEnter;
	int m_nOpactiy;
	int m_nThickness;
	HWND m_hParent;
	
	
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
	afx_msg LRESULT OnUserMsgComboSelChange(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnUserMsgComboItemOvering(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnUserDroplistCanceled(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnUserCancelMode(WPARAM wParam, LPARAM lParam);
	
		afx_msg LRESULT OnThemeChanged(WPARAM wParam, LPARAM lParam);
DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnStnClickedStaticIcon();
	afx_msg void OnBnClickedBtnColor1();
	afx_msg void OnBnClickedBtnColor2();
	afx_msg void OnBnClickedBtnColor3();
	afx_msg void OnBnClickedBtnColor4();
	afx_msg void OnBnClickedBtnColor5();
	afx_msg void OnBnClickedBtnColor6();
	afx_msg void OnBnClickedBtnCustomizecolor();
	afx_msg void OnBnClickedBtnFillcolor1();
	afx_msg void OnBnClickedBtnFillcolor2();
	afx_msg void OnBnClickedBtnFillcolor3();
	afx_msg void OnBnClickedBtnFillcolor4();
	afx_msg void OnBnClickedBtnFillcolor5();
	afx_msg void OnBnClickedBtnFillcolor6();
	afx_msg void OnBnClickedBtnCustomizeFillcolor();
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnCancelMode();
	afx_msg void OnActivate(UINT nState, CWnd* pWndOther, BOOL bMinimized);

	
};



class iAmdEdt_SelectionHandler;
class CAnnotContextPane : public CDialogEx
{
	
public:
	CAnnotContextPane(CWnd* pParent);
	virtual ~CAnnotContextPane();

	void DrawBackground(CDC* pCmpDC, CDC* pDC, const CRect& rcDest, int xSrc, int ySrc);
	void BuildBackground();
	void SetAnnot(IPDF_Annot* pAnnot, iAmdEdt_PageView* pPageView)
	{
		m_pAnnot = pAnnot; m_pPageView = pPageView;
		int nAnnotType = 0;
		if (m_pAnnot) {
			nAnnotType = m_pAnnot->GetType();
		}
		m_bComment = nAnnotType >= ANNOT_TYPE_HIGHLIGHT && nAnnotType <= ANNOT_TYPE_CARET;
	}
	void SetAnnotSelectionHandler(iAmdEdt_SelectionHandler* pSelHandler) { m_pSelHandler = pSelHandler; }
	iAmdEdt_PageView* GetPageView() const { return m_pPageView; }
	
	
	void SetSignObject(IPDF_PageObject* pObj, iAmdEdt_PageView* pPageView, CAmdEdt_PlaceSignTool* pTool)
	{
		m_pSignObj = pObj; m_pPageView = pPageView; m_pPlaceSignTool = pTool; m_bSignPane = TRUE;
	}
	BOOL IsSignPane() const { return m_bSignPane; }
public:
	
		
	enum { IDD = IDD_ANNOT_CONTEXT_PANE};
	




	
	
	virtual void DoDataExchange(CDataExchange* pDX);    
	virtual BOOL DestroyWindow();
	virtual BOOL OnInitDialog();
	virtual	BOOL PreTranslateMessage(MSG* pMsg);

	

	
protected:
	void DoBtnEvent(int iBtn);
	
	BOOL PtInBtns(const CPoint& point);
	CToolTipCtrl m_TipCtrl;
	CBitmap* m_pBackGround;
	CFont m_fontClrTitle;
	BOOL m_bShowChildWnd;
	BOOL m_bComment;
	





	
	IPDF_Annot* m_pAnnot;
	iAmdEdt_PageView* m_pPageView;
	IPDF_PageObject* m_pSignObj;
	CAmdEdt_PlaceSignTool* m_pPlaceSignTool;
	BOOL m_bSignPane;
	CAnnotColorPane* m_pColorPane;
	CAnnotPencilPane* m_pPencilPane;
	CAnnotRectPane* m_pRectPane;
	iAmdEdt_SelectionHandler* m_pSelHandler;
	HWND m_hParent;

	CRect m_rcCopy;
	CRect m_rcDelete;
	CRect m_rcComment;
	CRect m_rcProperty;
	int m_iHovering;
	int m_iPressed;
	
	
	afx_msg void OnPaint();
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);

	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);

	afx_msg void OnBnClickedBtnCopy();
	afx_msg void OnBnClickedBtnDelete();
	afx_msg void OnBnClickedBtnComment();
	afx_msg void OnBnClickedBtnProperties();
	afx_msg void OnCancelMode();
	afx_msg void OnActivate(UINT nState, CWnd* pWndOther, BOOL bMinimized);
	
		afx_msg LRESULT OnThemeChanged(WPARAM wParam, LPARAM lParam);
DECLARE_MESSAGE_MAP()

public:

	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	
	static void HideAllContextPanes();
	static void DestroyAllContextPanes();
	
	static void HideOnOutsideClick(HWND hTarget, BOOL bKeepPersistent = FALSE);
	
	static BOOL IsClickInsidePdfPage(HWND hTarget);
	void HideForDocumentClose();
};

