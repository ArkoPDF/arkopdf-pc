#pragma once
#include <afxwin.h>
#include <set>
using std::set;

#define UMSG_COMBO_SEL_CHANGE		(WM_USER + 0x1234)
#define UMSG_LISTBOX_MOUSE_POSITION (WM_USER + 0x300)
#define UMSG_EDITBOX_MOUSE_ACTION   (WM_USER + 0x301)
#define UMSG_DROPLIST_CANCELED   (WM_USER + 0x302)
#define UMSG_LISTBOX_ITEM_HOVERING   (WM_USER + 0x303)

#define DEL_BUTTON_MOUSE_ON_COLOR   (RGB(231, 17, 35))      
#define ITEM_SELECT_TEXT_COLOR      (RGB(0, 0, 0))    
#define ITEM_UNSELECT_TEXT_COLOR    (RGB(0, 0, 0))          
#define ITEM_SELECT_BK_COLOR        (RGB(238, 238, 238))
#define ITEM_UNSELECT_BK_COLOR      (RGB(255, 255, 255))    
#define COMBO_ARROW_COLOR           (RGB(86, 86, 86))       
#define COMBO_READONLY_BK_COLOR       (RGB(213, 213, 213))    
#define COMBO_DISABLED_TEXT_COLOR     (RGB(125, 109, 109))    
#define COMBO_DISABLED_BK_COLOR         (RGB(204, 204, 204))
#define COMBO_DISABLED_FRAME_COLOR      (RGB(191, 191, 191))
#define COMBO_DISABLED_EDIT_OUTTER_COLOR    (RGB(255, 255, 255))    
#define COMBO_MOUSE_ON_BK_COLOR         (RGB(229, 241, 251))      
#define COMBO_MOUSE_ON_FRAME_COLOR      (RGB(213, 213, 213))      
#define COMBO_MOUSE_ON_TEXT_COLOR       ITEM_UNSELECT_TEXT_COLOR
#define COMBO_NORMAL_FRAME_COLOR        (RGB(238, 238, 238))      
#define COMBO_NORMAL_BK_COLOR            (RGB(238, 238, 238)) 
#define COMBO_NORMAL_TEXT_COLOR         ITEM_UNSELECT_TEXT_COLOR
#define COMBO_NORMAL_MOUSE_ON_EDIT_COLOR    (RGB(23, 23, 23))       


#define RECT_PARAM(r)   r.top,r.left,r.right, r.bottom
#define POINT_PARAM(p)  p.x, p.y
#define RECT_WIDTH(r)   (r.right - r.left)
#define RECT_HEIGHT(r)  (r.bottom - r.top)


#define ID_COMB_FONTNAME 1111
#define ID_COMB_FONTSIZE 1112
class CMyComboBox : public CComboBox
{
	DECLARE_DYNAMIC(CMyComboBox)
public:
	CMyComboBox() {
		m_pBackGround = NULL; m_nBlendAplah = 0; m_pDropListCancelTargetWnd = NULL;
		m_nBoxHeight = BOX_HEIGHT;
		m_clrBk = COMBO_NORMAL_BK_COLOR;
		m_clrFrame = COMBO_NORMAL_FRAME_COLOR;
		m_clrFrameHov = COMBO_MOUSE_ON_FRAME_COLOR;
		m_clrText = COMBO_NORMAL_TEXT_COLOR;
		m_clrTextHov = COMBO_MOUSE_ON_TEXT_COLOR;
		m_clrArrow = COMBO_ARROW_COLOR;
		m_clrItemBk = ITEM_UNSELECT_BK_COLOR;
		m_clrItemBkSel = ITEM_SELECT_BK_COLOR;
		m_clrItemText = ITEM_UNSELECT_TEXT_COLOR;
		m_clrItemTextSel = ITEM_SELECT_TEXT_COLOR;
		m_clrDisBk = COMBO_DISABLED_BK_COLOR;
		m_clrDisText = COMBO_DISABLED_TEXT_COLOR;
		m_clrDisFrame = COMBO_DISABLED_FRAME_COLOR;
		m_clrDisEditOuter = COMBO_DISABLED_EDIT_OUTTER_COLOR;
		m_clrScrollBarThumb = RGB(193, 193, 193);
		m_bSkinColors = FALSE;
		m_hwndList = NULL;
		m_bScrollDrag = FALSE;
		m_nScrollDragStartY = 0;
		m_nScrollDragStartTop = 0;
	}
    virtual ~CMyComboBox() { m_fontText.DeleteObject(); }
	void SetBackGroundBmp(CBitmap* pBmp, int nBlendAlph) 
	{
		m_pBackGround = pBmp; m_nBlendAplah = nBlendAlph; Invalidate();
	}
	CString m_csTitle;
	void SetHooks();
	
	void LoadColorsFromSkinMgr();
	
	BOOL HandleListScrollMouse(HWND hList, UINT message, WPARAM wParam, LPARAM lParam);
	BOOL HandleListMouseWheel(HWND hList, WPARAM wParam);
	BOOL EraseListBackground(HWND hList, HDC hdc);
	BOOL IsListScrollable(HWND hList, int* pTop = NULL, int* pVis = NULL, int* pTotal = NULL) const;
	void EnsureListScrollBarHidden();
	void PaintListScrollBar(HWND hList);
	
	void SetBoxHeight(int h) { m_nBoxHeight = h; }
	CWnd* m_pDropListCancelTargetWnd;
protected:
	DECLARE_MESSAGE_MAP()


private:
	
    CFont m_fontText;
	CString m_strLastSelected;
	CBitmap* m_pBackGround;
	int m_nBlendAplah;
	int m_nBoxHeight;
	COLORREF m_clrBk;
	COLORREF m_clrFrame;
	COLORREF m_clrFrameHov;
	COLORREF m_clrText;
	COLORREF m_clrTextHov;
	COLORREF m_clrArrow;
	COLORREF m_clrItemBk;
	COLORREF m_clrItemBkSel;
	COLORREF m_clrItemText;
	COLORREF m_clrItemTextSel;
	COLORREF m_clrDisBk;
	COLORREF m_clrDisText;
	COLORREF m_clrDisFrame;
	COLORREF m_clrDisEditOuter;
	COLORREF m_clrScrollBarThumb;
	BOOL m_bSkinColors;
	HWND m_hwndList;
	BOOL m_bScrollDrag;
	int m_nScrollDragStartY;
	int m_nScrollDragStartTop;
    const static UINT DEL_RECT_WIDTH = 20;
	const static UINT BOX_HEIGHT = 32;
    const static UINT ARROW_HEIGHT = BOX_HEIGHT+6;
    const static UINT ARROW_WIDTH = 20;
    const static UINT ARROW_TRIANGLE_HEIGHT = 4;
    const static UINT ARROW_TRIANGLE_WIDTH = 8;
    const static UINT TIMER_REFRESH_BOX = 1;

public:
	int SetCurSel(int nSelect);
	CString GetLastSelected() const { return m_strLastSelected; }
	void SetLastSelected(CString item) { m_strLastSelected = item;  }
	afx_msg void OnCbnDropdown();

	afx_msg void OnCbnSelchange();
	afx_msg void OnCbnKillfocus();
    virtual void PreSubclassWindow();

public:
    void SetMouseOver(BOOL bOn);
    void RectResetCoord(RECT & rect, int offsetX = 0, int offsetY = 0);
    BOOL IsCaretInWindow() const;
    BOOL m_bIsDropList{ FALSE };
    BOOL m_bIsEditFocused{ FALSE };
    BOOL m_bMouseHoverOnDelBtn{ FALSE };
    CRect m_rcDelButton;
    CRect m_rcArrow;
    CRect m_rcItem;
    BOOL m_bMouseOverBox{ FALSE };
    BOOL m_bMouseOverArrow{ FALSE };
    static HWND s_hwndComboBox;
    static WNDPROC s_oldEditWndProc;
    static WNDPROC s_oldListWndProc;
    static CMap<HWND, HWND, HWND, HWND> s_mapComboWnd;
    afx_msg void OnMouseMove(UINT nFlags, CPoint point);
    virtual void DrawItem(LPDRAWITEMSTRUCT );
    virtual int CompareItem(LPCOMPAREITEMSTRUCT );
protected:
    afx_msg LRESULT OnUmsgListboxMousePosition(WPARAM wParam, LPARAM lParam);
public:
    virtual void MeasureItem(LPMEASUREITEMSTRUCT );
    afx_msg void OnPaint();
    afx_msg void OnTimer(UINT_PTR nIDEvent);
protected:
    afx_msg LRESULT OnUmsgEditboxMouseAction(WPARAM wParam, LPARAM lParam);
};

