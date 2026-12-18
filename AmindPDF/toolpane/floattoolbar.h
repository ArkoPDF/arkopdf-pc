#pragma once
#include "../dlg_widgets.h"

class CAmdEdt_MainToolGroup;
class CAmdEdt_MainToolBtn;
class CAmdEdt_TitleBtn;
namespace softshadow { class CShadowWnd; }

#define SHADOW_HEIGHT 6

class CAmdEdt_FloatBar : public CWnd
{
public:
	CAmdEdt_FloatBar();
	virtual ~CAmdEdt_FloatBar();

	enum {
		CBS_OVER = 0x00000001,
		CBS_FOCUS = 0x00000002,
		CBS_SELECTED = 0x00000004,
		CBS_TRACKING = 0x00000008
	};
	void CalcSize(int& w, int& h);
	void HideShadow();
	void ShowShadow();



	void SetCurPageToToolPane(int iPage, int nPageCount);
	void SetZoomFactor(float fScale);
	void SetViewLayoutMode(int nMode);
	void KillFocus() { _EndDrawEditCaret(); }
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
protected:
	void GetRealClient(const CRect& rcClient, CRect& rect);
	CString FormatPageNum();
	CString GetPageNumText();
	CRect _GetPageNumRect();
	void _BuildPageNumCarets();
	void _FreePageNumCarets();
	int _GetCarets(CPoint point);
	BOOL _GetCaretPos(int iCaret, CPoint& pt1, CPoint& pt2);
	int _GetPreviousCaret();
	int _GetNextCaret();
	int _GetCurCaret() { return m_iCurCaret; }
	CRect _GetCurSelRect();
	void _DrawEdit(Gdiplus::Graphics& g);
	void _StartDrawEditCaret();
	void _DrawEditCaret(Gdiplus::Graphics& g);
	void _EndDrawEditCaret();
	void _ReplaceEditText(UINT nChar);
	void _InsertEditText(UINT nChar);
	void _BackSpaceEditText();
	void _DeleteEditText();
protected:
	UINT m_uStatus;
	BOOL m_nBlendAplah;
	CBitmap* m_pBackGround;
	int m_iCurCaret;
	int m_iSelStartCaret;
	int m_iSelEndCaret;
	BOOL m_bShowCaret;
	BOOL m_bEditTextEmpty;
	CTypedPtrArray<CPtrArray, CRect*> m_lsCharPos;
	
	CMFCToolTipCtrl m_TipCtrl;

	
	softshadow::CShadowWnd* m_pShadow;
	void SyncShadow();
	
	
	CRect m_rcExpandBtn;
	BOOL m_bInExpandBtn;
	
	CRect m_rcFirstPageBtn;
	BOOL m_bInFirstPageBtn;
	
	CRect m_rcPrevPageBtn;
	BOOL m_bInPrevPageBtn;
	
	CRect m_rcGotoPageBtn;
	BOOL m_bInGotoPageBtn;
	
	CRect m_rcNextPageBtn;
	BOOL m_bInNextPageBtn;

	
	CRect m_rcLastPageBtn;
	BOOL m_bInLastPageBtn;
	












	
	int m_iPage;
	int m_nPageCount;
	int m_iStorePage;

	CPoint m_ptLBtnDown;


	void LayoutBtns(BOOL bMoveWindow = FALSE);
	BOOL ProcessBtnStates(CRect rcBtn, BOOL& bInBtn, BOOL bEnable, CPoint point);


protected:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnDestroy();
	afx_msg void OnPaint();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnMove(int x, int y);
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	afx_msg LRESULT OnThemeChanged(WPARAM wParam, LPARAM lParam);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
	afx_msg LRESULT OnMouseLeave(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnMouseHover(WPARAM wParam, LPARAM lParam);

	afx_msg LRESULT OnIdleUpdateCmdUI(WPARAM wParam, LPARAM);
	afx_msg void OnBtnNail();
	afx_msg void OnZoomTo(UINT nID);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnSetFocus(CWnd* pOldWnd);
	

	DECLARE_MESSAGE_MAP()
	void OnClickShrink();
	void OnClickFirstPage();
	void OnClickPrevPage();
	void OnClickGotoPage();
	void OnClickNextPage();
	void OnClickLastPage();
	
public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
};

class CAmdEdt_FloatPageNumPane : public CWnd
{
public:
	CAmdEdt_FloatPageNumPane();
	virtual ~CAmdEdt_FloatPageNumPane();

	enum {
		CBS_OVER = 0x00000001,
		CBS_FOCUS = 0x00000002,
		CBS_SELECTED = 0x00000004,
		CBS_TRACKING = 0x00000008
	};
	void CalcSize(int& w, int& h);
	void HideShadow();
	void ShowShadow();



	void SetCurPageToToolPane(int iPage, int nPageCount);

	virtual	BOOL PreTranslateMessage(MSG* pMsg);
protected:
	void GetRealClient(const CRect& rcClient, CRect& rect);
protected:
	UINT m_uStatus;
	BOOL m_nBlendAplah;
	CBitmap* m_pBackGround;
	CRect m_rcExpandBtn;
	BOOL m_bInExpandBtn;
	int m_iPage;
	int m_nPageCount;
	CFont m_fontBar;
	CPoint m_ptLBtnDown;
	CToolTipCtrl m_TipCtrl;

	
	softshadow::CShadowWnd* m_pShadow;
	void SyncShadow();
protected:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnDestroy();
	afx_msg void OnPaint();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnMove(int x, int y);
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	afx_msg LRESULT OnThemeChanged(WPARAM wParam, LPARAM lParam);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
	afx_msg LRESULT OnMouseLeave(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnMouseHover(WPARAM wParam, LPARAM lParam);
	
	DECLARE_MESSAGE_MAP()
};

class CGotoPagePane : public CDialogEx
{
public:
	CGotoPagePane(CWnd* pParent = nullptr);   
	virtual ~CGotoPagePane();
	enum {
		CBS_OVER = 0x00000001,
		CBS_FOCUS = 0x00000002,
		CBS_SELECTED = 0x00000004,
		CBS_TRACKING = 0x00000008
	};
	CPoint m_ptShow;
	enum { IDD = IDD_GOTOPAGEPANEL};
	int m_iPage;
	int m_nPageCount;
public:
	virtual LRESULT DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
protected:
	virtual void OnOK();
	virtual void DoDataExchange(CDataExchange* pDX);    
	virtual BOOL OnInitDialog();
	virtual BOOL DestroyWindow();
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
	afx_msg void OnPaint();
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnKeyUp(UINT nChar, UINT nRepCnt, UINT nFlags);
	
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg LRESULT OnMouseLeave(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()

	UINT m_uStatus;
	CFont m_fontBar;
	HBRUSH m_hBg;
	CAmdEdt_Edit m_edtPage;
};