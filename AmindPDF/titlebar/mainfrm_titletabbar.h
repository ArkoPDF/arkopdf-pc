#pragma once
class IPDF_DIBitmap;
class CAmdEdt_TitleBtn;
using namespace Gdiplus;
#define TAB_SPACE 2
class CAmdEdt_Tab
{
public:
	CAmdEdt_Tab();
	~CAmdEdt_Tab(){}

	enum State
	{
		NormalTab,
		HilightTab,
		SelectedTab
	};

	void SetAssociateWnd(CWnd* pWnd){ m_pAssociateWnd = pWnd; }
	CWnd* GetAssociateWnd(){ return m_pAssociateWnd; }
	void SetRect(const CRect& rc, int nSelExpand);
	void GetRect(CRect& rc){ rc = m_rect; }
	void SetSate(CAmdEdt_Tab::State state){ m_state = state; }
	
	void SetLabel(const CString& csLabel){ m_csLabel = csLabel; }
	CString GetLable() { return m_csLabel; }
	CAmdEdt_Tab::State GetState(){ return m_state; }
	void SetTextFont(CFont* pFont) { m_pFont = pFont; }

	void Draw(CDC* pDC);
	BOOL IsPtInTab(CPoint point){ return m_rect.PtInRect(point); }
	BOOL IsPtInTabCloseBtn(CPoint point){ return m_rcCloseBtn.PtInRect(point); }
	void SetCloseBtnHilight(BOOL bHilight){ m_bHilightCloseBtn = bHilight; }
	BOOL IsCloseBtnHilight(){ return m_bHilightCloseBtn; }
	void SetCloseBtnPressed(BOOL bPressed){ m_bPressedCloseBtn = bPressed; }
	BOOL IsCloseBtnPressed(){ return m_bPressedCloseBtn; }
	void SetFixed(BOOL bFixed) { m_bFixed = bFixed; }
	BOOL IsFixed() { return m_bFixed; }
	void DoCloseEvent(){ if (m_pAssociateWnd) m_pAssociateWnd->SendMessage(WM_CLOSE); }
	void SetBmps(IPDF_DIBitmap* pCloseBtnBmp, IPDF_DIBitmap* pCloseBmpHov);
	void SetCloseCanceled(BOOL bCanceld) { m_bCloseCanceld = bCanceld; }
	BOOL IsCloseCanceled() { return m_bCloseCanceld; }
protected:
	CRect m_rect;
	CRect m_rcCloseBtn;
	State m_state;
	State m_CloseBtnState;
	CWnd* m_pAssociateWnd;
	BOOL m_bHilightCloseBtn;
	BOOL m_bPressedCloseBtn;
	CString m_csLabel;
	IPDF_DIBitmap* m_pCloseBtnBmp;
	IPDF_DIBitmap* m_pCloseBtnBmpHov;
	BOOL m_bFixed;
	CFont* m_pFont;
	BOOL m_bCloseCanceld;
private:
};

class CAmdEdt_TabMgr
{
public:
	CAmdEdt_TabMgr();
	~CAmdEdt_TabMgr();

	void SetBackWindow(CWnd* pWnd){ m_pBackWnd = pWnd; }
	void SetTabSize(int nWidth, int nHeight){ m_nTabWidth = nWidth; m_nTabHeight = nHeight; }
	void SetTabBound(int nLeft, int nTop, int nWidth, int nHeight){ 
		m_nStartLeft = nLeft; m_nStartTop = nTop; 
	m_nBarWidth = nWidth; m_nBarHeight = nHeight; 
	m_rect = CRect(nLeft, nTop, nLeft + nWidth, nTop + nHeight);
	
	}
	void SetTextFont(CFont* pFont) { m_pTextFont = pFont; }
	void ActiveTab(CWnd* pAssociatedWnd);
	void AddNewTab(CWnd* pTabAssociatedWnd);
	void AddNewTab_Wnd(CWnd* pTabAssociatedWnd, const CString& csTitle);
	void OnMouseMove(CPoint point);
	void OnMouseLeave();
	void OnClick(CPoint point, BOOL bProcessCloseBtn);
	void OnRClick(CPoint point);
	void ScrollLeft();
	void ScrollRight();

	void CalcTabLayout();
	void DrawTabs(CDC* pDC);
	int CountTabs(){ return m_arrTabs.GetSize(); }

	CRect GetRect() { return m_rect; }
	void Create();
	CAmdEdt_Tab* GetTab(int iTab) { return m_arrTabs[iTab]; }
	CAmdEdt_Tab* GetCurSelTab();
	void SetCurActiveTabNormal();
	BOOL IsPtInTabCloseBtn(const CPoint& pt);
	void ResetBoundWidth(int width);
	void CloseThisTab();
	
	
	void RemoveTabByWindow(CWnd* pWnd);
	BOOL IsTabbedWindow(CWnd* pWnd);
protected:
	void LoadBtns();
protected:
	CTypedPtrArray<CPtrArray, CAmdEdt_Tab*> m_arrTabs;
	
	CRect m_rect;
	int m_nTabWidth;
	int m_nTabHeight;
	int m_nStartLeft;
	int m_nStartTop;
	int m_nBarWidth;
	int m_nBarHeight;

	CRect m_rcLeftScrollBtn;
	CRect m_rcRightScrollBtn;
	IPDF_DIBitmap* m_pCloseBtnBmp;
	IPDF_DIBitmap* m_pCloseBtnBmpHov;

	
	CAmdEdt_TitleBtn* m_pNewFileBtn;

	int m_nCurOffset;
	CWnd *m_pBackWnd;
	CFont* m_pTextFont;

	int m_iRClickedTab;

};