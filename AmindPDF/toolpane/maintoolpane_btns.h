#pragma once;

#include "../titlebar/mainfrm_titlebtns.h"

class iAmdEdt_Document;

class CAmdEdt_MainToolBtn;
class CAmdEdt_MainToolGroup;
class CAmdEdt_PageNumBtn;
class CAmdEdt_FindBtn;



class CAmdEdt_MainToolBtn : public CAmdEdt_TitleBtn
{
public:
	CAmdEdt_MainToolBtn();
	virtual ~CAmdEdt_MainToolBtn();
	virtual void DrawButton(Gdiplus::Graphics&  graphics, CDC* pDC, IPDF_WindowsDevice* pWindDC);
	virtual CAmdEdt_ToolBtnGroup* GetSubBtns() {
		return m_pSubBtns;
	}
	void SetSubBtns(CAmdEdt_ToolBtnGroup* pGroup) {
		m_pSubBtns = pGroup; 
	}
	void UseBkg(BOOL bUseHoverBkg, BOOL bUseSelBkg) {
		m_bUseHoverBkg = bUseHoverBkg;
		m_bUseSelBkg = bUseSelBkg;
	}
	void SetUnderline(BOOL bUnderline) { m_bDrawUnderline = bUnderline; }
	
	virtual void LButtonDown(const CPoint& pt);
	virtual void LButtonUp(const CPoint& pt);
	virtual void MouseLeave();
	void SetCanUnCheck(BOOL bCanUnCheck) {
		m_bCanUnCheck = bCanUnCheck;
	}
	BOOL CanUnCheck() {
		return m_bCanUnCheck;
	}
	void SetBgHoveringBmp(IPDF_DIBitmap* pBmp) { m_pBgHoveringBmp = pBmp; }
	
protected:
	CAmdEdt_ToolBtnGroup* m_pSubBtns;
	BOOL m_bDrawUnderline;
	BOOL m_bUseHoverBkg;
	BOOL m_bUseSelBkg;
	BOOL m_bCanUnCheck;
	IPDF_DIBitmap* m_pBgHoveringBmp;
};
class CAmdEdt_ShadingBtn : public CAmdEdt_MainToolBtn
{
public:
	CAmdEdt_ShadingBtn() {}
	virtual ~CAmdEdt_ShadingBtn() {}
	virtual void DrawButton(Gdiplus::Graphics&  graphics, CDC* pDC, IPDF_WindowsDevice* pWindDC);
};
class CAmdEdt_3StateBtn : public CAmdEdt_MainToolBtn
{
public:
	CAmdEdt_3StateBtn() {}
	virtual ~CAmdEdt_3StateBtn(){}

	virtual void LButtonDown(const CPoint& pt);
	virtual void LButtonUp(const CPoint& pt);
};

struct _FitmodeIcons
{
	IPDF_DIBitmap* m_pBmp;
	IPDF_DIBitmap* m_pSelBmp;
	IPDF_DIBitmap* m_pHoverBmp;
	IPDF_DIBitmap* m_pDisabledBmp;
	_FitmodeIcons() {
		m_pBmp = NULL; m_pSelBmp = NULL; m_pHoverBmp = NULL; m_pDisabledBmp = NULL;
	}
	~_FitmodeIcons() {
		if (m_pBmp) {
			m_pBmp->Release();
		}
		if (m_pSelBmp) {
			m_pSelBmp->Release();
		}
		if (m_pHoverBmp) {
			m_pHoverBmp->Release();
		}
		if (m_pDisabledBmp) {
			m_pDisabledBmp->Release();
		}
	}
};
class CAmdEdt_FitModeBtn : public CAmdEdt_MainToolBtn
{
public:
	CAmdEdt_FitModeBtn();
	virtual ~CAmdEdt_FitModeBtn();

	virtual void DrawButton(Gdiplus::Graphics&  graphics, CDC* pDC, IPDF_WindowsDevice* pWindDC);
	virtual void LButtonDown(const CPoint& pt);
	virtual void LButtonUp(const CPoint& pt);
	virtual void MouseLeave();




protected:
	CTypedPtrArray<CPtrArray, _FitmodeIcons*> m_arrFitBtnIcon;
	UINT m_nCheckID;
};


class CAmdEdt_PageNumEdit : public CEdit
{
public:
	CAmdEdt_PageNumEdit() { m_nCmdID = -1; m_pUIFont = NULL; m_pBtn = NULL; }
	virtual ~CAmdEdt_PageNumEdit() {}

	void SetUIFont(CFont* pFont) { this->SetFont(pFont); m_pUIFont = pFont; }
	UINT m_nCmdID;
	CAmdEdt_PageNumBtn* m_pBtn;
protected:

	afx_msg void OnNcPaint();
	afx_msg void OnPaint();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg HBRUSH CtlColor(CDC* pDC, UINT nCtlColor);
	DECLARE_MESSAGE_MAP()

	CFont* m_pUIFont;
	
public:
	afx_msg void OnChar(UINT nChar, UINT nRepCnt, UINT nFlags);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg void OnKillFocus(CWnd* pNewWnd);
};

class CAmdEdt_PageNumBtn : public CAmdEdt_MainToolBtn
{
public:
	CAmdEdt_PageNumBtn();
	virtual ~CAmdEdt_PageNumBtn();

	virtual void CreateButton(LPCTSTR lpszCaption, LPCTSTR lpszTip, LPRECT lpRect, 
		CWnd* pParent, CWnd* pTargetCmdWnd, const CString& csIconFile, UINT nID = 0);
	virtual void DrawButton(Gdiplus::Graphics&  graphics, CDC* pDC, IPDF_WindowsDevice* pWinDC);
	virtual void CalcSize(int& width, int& height, BOOL bShowTitle = TRUE);
	virtual void SetRect(LPCRECT lpRect);



	virtual void SetVisible(BOOL bVisible);
	virtual void LockSubWnd();
	virtual void UnLockSubWnd();

	void SetPage(int iPage, int nPages);
	int GetPageCount() { return m_nPages; }
	void GotoPage(int iPage);
	int GetCurPage() { return m_iCurPage; }
	BOOL NeedReCalcEditWidth(int iPage);
protected:
	CAmdEdt_PageNumEdit m_editPageNum;
	int m_iCurPage;
	int m_nPages;
};

class CAmdEdt_ZoomMenuBtn : public CAmdEdt_MainToolBtn
{
public:
	CAmdEdt_ZoomMenuBtn();
	virtual ~CAmdEdt_ZoomMenuBtn();
	virtual void DrawButton(Gdiplus::Graphics&  graphics, CDC* pDC, IPDF_WindowsDevice* pWinDC);
	virtual void CalcSize(int& width, int& height, BOOL bShowTitle = TRUE);
	virtual void LButtonDown(const CPoint& pt);
	virtual void LButtonUp(const CPoint& pt);
	void SetCheckID(UINT uID) { m_nCheckID = uID; }
protected:
	UINT m_nCheckID;
};

class CAmdEdt_MainToolGroup : public CAmdEdt_ToolBtnGroup
{
public:
	CAmdEdt_MainToolGroup(CWnd* pParent, BOOL bVert);
	virtual ~CAmdEdt_MainToolGroup() {}
	virtual void LayoutBtns();
	void SetBtnFitGroupWidth(BOOL bFit) { m_bFitBtnToGroupWidth = bFit; }
	
	void SetPaneBottom(int bottom);
protected:
	BOOL m_bFitBtnToGroupWidth;
	
};
class CAmdEdt_FindGroup : public CAmdEdt_MainToolGroup
{
public:
	CAmdEdt_FindGroup(CWnd* pParent, BOOL bVert);
	virtual ~CAmdEdt_FindGroup() {}
	virtual void DrawBtns(Gdiplus::Graphics&  graphics, CDC* pDC, IPDF_WindowsDevice* pWinDC);
	virtual void LayoutBtns();
};
class CAmdEdt_FindEdit : public CEdit
{
public:
	CAmdEdt_FindEdit() { m_nCmdID = -1; m_pUIFont = NULL; 
	m_pBtn = NULL; m_pCloseBtn = NULL; m_clrBg = RGB(237, 237, 237);
	}
	virtual ~CAmdEdt_FindEdit() { m_brBg.DeleteObject(); }

	void SetUIFont(CFont* pFont) { this->SetFont(pFont); m_pUIFont = pFont; }
	UINT m_nCmdID;
	CAmdEdt_FindBtn* m_pBtn;
	CAmdEdt_MainToolBtn* m_pCloseBtn;
	CBrush m_brBg;
public:
	afx_msg void OnChar(UINT nChar, UINT nRepCnt, UINT nFlags);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg void OnKillFocus(CWnd* pNewWnd);
	afx_msg void OnSetFocus(CWnd* pOldWnd);
	HBRUSH CtlColor(CDC* pDC, UINT nCtlColor);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
protected:
	DECLARE_MESSAGE_MAP()
	CFont* m_pUIFont;
	COLORREF m_clrBg;
public:
	
};
class CAmdEdt_FindBtn : public CAmdEdt_MainToolBtn
{
public:
	CAmdEdt_FindBtn();
	virtual ~CAmdEdt_FindBtn();

	virtual void CreateButton(LPCTSTR lpszCaption, LPCTSTR lpszTip, LPRECT lpRect,
		CWnd* pParent, CWnd* pTargetCmdWnd, const CString& csIconFile, UINT nID = 0);
	virtual void DrawButton(Gdiplus::Graphics&  graphics, CDC* pDC, IPDF_WindowsDevice* pWinDC);
	virtual void CalcSize(int& width, int& height, BOOL bShowTitle = TRUE);
	virtual void SetRect(LPCRECT lpRect);
	virtual void SetVisible(BOOL bVisible);
	void SetFindContent(const CString& csFind, BOOL bUpdateEdit);
	CString GetFindContent() { return m_csFind; }
	void SetCloseBtn(CAmdEdt_MainToolBtn* pCloseBtn) { m_pCloseBtn = pCloseBtn; m_editFind.m_pCloseBtn = pCloseBtn; }
	HWND GetEditHwnd() { return m_editFind.GetSafeHwnd(); }
	virtual void LockSubWnd();
	virtual void UnLockSubWnd();
protected:
	CAmdEdt_FindEdit m_editFind;
	CString m_csFind;
	CAmdEdt_MainToolBtn* m_pCloseBtn;
	
};


class CAmdEdt_PageRangeEdit : public CEdit
{
public:
	CAmdEdt_PageRangeEdit() { m_nCmdID = -1; m_pUIFont = NULL;  }
	virtual ~CAmdEdt_PageRangeEdit() {}

	void SetUIFont(CFont* pFont) { this->SetFont(pFont); m_pUIFont = pFont; }
	UINT m_nCmdID;
protected:

	afx_msg void OnNcPaint();
	afx_msg void OnPaint();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
	virtual HBRUSH CtlColor(CDC* pDC, UINT nCtlColor);
	DECLARE_MESSAGE_MAP()

	CFont* m_pUIFont;

public:
	afx_msg void OnChar(UINT nChar, UINT nRepCnt, UINT nFlags);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg void OnKillFocus(CWnd* pNewWnd);
};

class CAmdEdt_PageRangeBtn : public CAmdEdt_MainToolBtn
{
public:
	CAmdEdt_PageRangeBtn();
	virtual ~CAmdEdt_PageRangeBtn();

	virtual void CreateButton(LPCTSTR lpszCaption, LPCTSTR lpszTip, LPRECT lpRect,
		CWnd* pParent, CWnd* pTargetCmdWnd, const CString& csIconFile, UINT nID = 0);
	virtual void DrawButton(Gdiplus::Graphics&  graphics, CDC* pDC, IPDF_WindowsDevice* pWinDC);
	virtual void CalcSize(int& width, int& height, BOOL bShowTitle = TRUE);
	virtual void SetRect(LPCRECT lpRect);
	virtual void SetVisible(BOOL bVisible);

	void SetSelPages(const CString& csRange);
	void GetSelPages(CString& csRange);
protected:
	CAmdEdt_PageRangeEdit m_editRange;
	CString m_csRangeFormat;

};

class CAmdEdt_MainFileBtn : public CAmdEdt_MainToolBtn
{
public:
	CAmdEdt_MainFileBtn();
	virtual ~CAmdEdt_MainFileBtn();

	virtual void LButtonDown(const CPoint& pt);
	virtual void LButtonUp(const CPoint& pt);
};

class CAmdEdt_ReadBar;
class CAmdEdt_ReadBarBtn : public CAmdEdt_MainToolBtn
{
public:
	CAmdEdt_ReadBarBtn();
	virtual ~CAmdEdt_ReadBarBtn();
	CAmdEdt_ReadBar* GetBar() { return m_pBar; }
	virtual void SetRect(LPCRECT lpRect);
	virtual void DrawButton(Gdiplus::Graphics&  graphics, CDC* pDC, IPDF_WindowsDevice* pWindDC);
	virtual void CreateButton(LPCTSTR lpszCaption, LPCTSTR lpszTip, LPRECT lpRect, CWnd* pParent, CWnd* pTargetCmdWnd, const CString& csIconFile, UINT nID = 0);
	virtual void CalcSize(int& width, int& height, BOOL bShowTitle = TRUE);
	virtual void LButtonDown(const CPoint& pt) {}
	virtual void LButtonUp(const CPoint& pt) {}
	virtual void MouseHover() {}
	virtual void MouseLeave() {}
	virtual BOOL IsVisible();
	virtual void SetVisible(BOOL bVisible);
private:
	CAmdEdt_ReadBar* m_pBar;
};

class CAmdEdt_PDFView;
class CAmdEdt_ReadBar : public CWnd
{
public:
	CAmdEdt_ReadBar();
	virtual ~CAmdEdt_ReadBar();

	enum {
		CBS_OVER = 0x00000001,
		CBS_FOCUS = 0x00000002,
		CBS_SELECTED = 0x00000004,
		CBS_TRACKING = 0x00000008
	};
	void CalcSize(int& w, int& h);
	
	void SetCurPageToToolPane(int iPage, int nPageCount);
	void SetZoomFactor(float fScale);
	void SetViewLayoutMode(int nMode);
	CAmdEdt_PDFView* GetPDFView();
	CRect GetLastBtnRect() { return m_rcCrossReadBtn; }
protected:
	UINT m_uStatus;
	CMFCToolTipCtrl m_TipCtrl;
	
	CRect m_rcViewModeBtn;
	BOOL m_bInViewModeBtn;
	int m_nViewMode;
	IPDF_DIBitmap* m_BmpViewMode[5];
	
	CRect m_rcZoomOutBtn;
	BOOL m_bInZoomOutBtn;
	IPDF_DIBitmap* m_pBmpZoomout;
	IPDF_DIBitmap* m_pBmpZoomoutCold;
	
	CRect m_rcZoomBtn;
	BOOL m_bInZoomBtn;

	
	CRect m_rcZoomInBtn;
	BOOL m_bInZoomInBtn;
	IPDF_DIBitmap* m_pBmpZoomin;
	IPDF_DIBitmap* m_pBmpZoominCold;
	
	CRect m_rcSep1;
	
	CRect m_rcFirstPageBtn;
	BOOL m_bInFirstPageBtn;
	IPDF_DIBitmap* m_pBmpFirstPage;
	IPDF_DIBitmap* m_pBmpFirstPageCold;
	
	CRect m_rcPrevPageBtn;
	BOOL m_bInPrevPageBtn;
	IPDF_DIBitmap* m_pBmpPrevPage;
	IPDF_DIBitmap* m_pBmpPrevPageCold;
	
	CRect m_rcGotoPageBtn;
	BOOL m_bInGotoPageBtn;
	
	CRect m_rcNextPageBtn;
	BOOL m_bInNextPageBtn;
	IPDF_DIBitmap* m_pBmpNextPage;
	IPDF_DIBitmap* m_pBmpNextPageCold;
	
	CRect m_rcLastPageBtn;
	BOOL m_bInLastPageBtn;
	IPDF_DIBitmap* m_pBmpLastPage;
	IPDF_DIBitmap* m_pBmpLastPageCold;
	
	CRect m_rcSep2;
	CRect m_rcRotateRightBtn;
	BOOL m_bInRotaateRightBtn;
	IPDF_DIBitmap* m_pBmpRotateRight;
	CRect m_rcRotateLeftBtn;
	BOOL m_bInRotaateLeftBtn;
	IPDF_DIBitmap* m_pBmpRotateLeft;
	
	CRect m_rcSep3;
	
	CRect m_rcCrossReadBtn;
	BOOL m_bInCrossReadBtn;
	IPDF_DIBitmap* m_pBmpCrossRead;
	













	int m_iPage;
	int m_nPageCount;
	CFont m_fontBar;
	CPoint m_ptLBtnDown;
	int m_nZoom;
	int m_nLayoutMode;
	void LayoutBtns(BOOL bMoveWindow = FALSE);
	BOOL ProcessBtnStates(CRect rcBtn, BOOL& bInBtn, BOOL bEnable, CPoint point);
	IPDF_DIBitmap* GetCurModeBmp();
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

	afx_msg LRESULT OnIdleUpdateCmdUI(WPARAM wParam, LPARAM lParam);
	afx_msg void OnBtnNail();
	afx_msg void OnZoomTo(UINT nID);
	
	DECLARE_MESSAGE_MAP()
	void OnClickViewMode();
	void OnClickZoomout();
	void OnClickZoom();
	void OnClickZoomin();
	void OnClickFirstPage();
	void OnClickPrevPage();
	void OnClickGotoPage();
	void OnClickNextPage();
	void OnClickLastPage();
	void OnClickRotateLeft();
	void OnClickRotateRight();
	void OnClickCrossReading();
	void OnClickTransDoc();
	void OnClickAI();

public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
};
