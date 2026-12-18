#pragma once;
#include "resource.h"
#define UMSG_COMBO_SEL_CHANGE		(WM_USER + 0x1234)

void g_DrawDlgBorder(CWnd* pWnd, CDC *pDC);

void g_DrawDlgCloseButton(Gdiplus::Graphics& g, const CRect& rc, BOOL bHover);
class CAmdEdt_AnnotPaneColorButton : public CButton
{
	virtual ULONG GetGestureStatus(CPoint ptTouch) { return 0; }
	
public:
	CAmdEdt_AnnotPaneColorButton();
	~CAmdEdt_AnnotPaneColorButton();
	void SetFixedSize(int w, int h)
	{
		m_bFixedSize = TRUE;
		m_nWidth = w; m_nHeight = h;
	}
	void SetColors(COLORREF clr) {
		m_clr = clr;
	}
	COLORREF GetColor() { return m_clr; }
	void SetCheck(BOOL bCheck);
	BOOL IsChecked() { return m_bCheck; }
	BOOL m_bDrawShading;
public:
	virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
protected:
	virtual void PreSubclassWindow();

	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg LRESULT OnMouseLeave(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnMouseHover(WPARAM wParam, LPARAM lParam);

	DECLARE_MESSAGE_MAP()
	COLORREF m_clr;
	enum {
		CBS_OVER = 0x00000001,
		CBS_FOCUS = 0x00000002,
		CBS_SELECTED = 0x00000004,
		CBS_TRACKING = 0x00000008
	};

	UINT m_uStatus;
	BOOL m_bCheck;
	BOOL m_bFixedSize;
	int m_nWidth;
	int m_nHeight;
};

class CAmdEdt_ImgBtn : public CButton
{
	virtual ULONG GetGestureStatus(CPoint ptTouch) { return 0; }
	
public:
	CAmdEdt_ImgBtn();
	~CAmdEdt_ImgBtn();
	void SetColors(COLORREF clrN, COLORREF clrHot, COLORREF clrSel) {
		m_clrN = clrN; m_clrHot = clrHot; m_clrSel = clrSel;
	}
	
	void SetColdColors(COLORREF clrBg, COLORREF clrText = RGB(152, 152, 152)) {
		m_clrCold = clrBg; m_clrTextCold = clrText;
	}
	void SetTextColors(COLORREF clrN, COLORREF clrHot) {
		m_clrTextN = clrN; m_clrTextHot = clrHot;
	}
	void SetImgs(IPDF_DIBitmap* pN, IPDF_DIBitmap* pHot, IPDF_DIBitmap* pSel, IPDF_DIBitmap* pCold = NULL);
	void SetBgClr(COLORREF clrBg) { m_clrBg = clrBg; }
	void SetImage(const CString& csIconFile);
	void SetBtnCheck(BOOL bCheck);
	BOOL IsBtnCheck() { return m_bCheck; }
	void SetBmpSize(int w, int h) { m_nBmpW = w; m_nBmpH = h; }
	void SetRound(BOOL b) { m_bRound = b; }
	void SetBorderColors(COLORREF clrN, COLORREF clrHot, COLORREF clrSel) {
		m_bBorder = TRUE;
		m_clrBN = clrN; m_clrBHot = clrHot; m_clrBSel = clrSel;
	}
	void SetStaticStyle() { m_bStatic = TRUE; }
	void AddSibling(CAmdEdt_ImgBtn* pSibling);
	void ShowImgAndText(BOOL bShow) { m_bImgAndText = bShow; }
	void SetBorderStyle(int line_width, int arc) { m_nBorder = line_width; m_nArc = arc; }
	void SetTitleFont(CFont* pFont) {
		m_pTitleFont = pFont;
	}
public:
	virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);
	
protected:
	CTypedPtrArray<CPtrArray, CAmdEdt_ImgBtn*> m_arrSbling;
	COLORREF m_clrBN; COLORREF m_clrBHot; COLORREF m_clrBSel;
	int m_bBorder;
	virtual void PreSubclassWindow();
	void LoadBmps(const CString& csImg, int width, int height);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg LRESULT OnMouseLeave(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnMouseHover(WPARAM wParam, LPARAM lParam);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	DECLARE_MESSAGE_MAP()
	COLORREF m_clrN;
	COLORREF m_clrHot;
	COLORREF m_clrSel;
	COLORREF m_clrBg;
	COLORREF m_clrCold;

	COLORREF m_clrTextN;
	COLORREF m_clrTextHot;
	COLORREF m_clrTextCold;
	IPDF_DIBitmap* m_pBmpN;
	IPDF_DIBitmap* m_pBmpHot;
	IPDF_DIBitmap* m_pSelBmp;
	IPDF_DIBitmap* m_pColdBmp;
	BOOL m_bFreeIcons;
	BOOL m_bCheck;
	BOOL m_bRound;
	BOOL m_bStatic;
	int m_nBmpW;
	int m_nBmpH;
	BOOL m_bLBtnDown;
	BOOL m_bImgAndText;
	enum {
		CBS_OVER = 0x00000001,
		CBS_FOCUS = 0x00000002,
		CBS_SELECTED = 0x00000004,
		CBS_TRACKING = 0x00000008
	};

	UINT m_uStatus;
	int m_nBorder;
	int m_nArc;
	CFont* m_pTitleFont;
};
using namespace Gdiplus;
class CAmdEdt_RadioBtn : public CButton
{
	virtual ULONG GetGestureStatus(CPoint ptTouch) { return 0; }
	
public:
	CAmdEdt_RadioBtn();
	~CAmdEdt_RadioBtn();
	
	void SetWidgetColors(Color clrN, Color clrHot, Color clrSel) {
		m_clrNormal = clrN; m_clrHovering = clrHot; m_clrSelected = clrSel;
	}
	void SetWidgetBorderColors(Color clrN, Color clrHot, Color clrSel) {
		m_clrBorderNormal = clrN; m_clrBorderHovering = clrHot; m_clrBorderSelected = clrSel;
	}
	void SetWidgetTextColors(Color clrN, Color clrHot, Color clrSel) {
		m_clrTextNormal = clrN; m_clrTextHovering = clrHot; m_clrTextSelected = clrSel;
	}
	virtual void LoadColorsFromSkinMgr();
	void SetFontSize(float f) { m_fFontSize = f; }
	void SetBgClr(Color clr) { m_clrBg = clr; }
	int GetCheck() const;
	void SetCheck(int nCheck);
	void AddSibling(CAmdEdt_RadioBtn* pSibling);
public:
	virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);
	
protected:
	CTypedPtrArray<CPtrArray, CAmdEdt_RadioBtn*> m_arrSbling;
	virtual void PreSubclassWindow();
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg LRESULT OnMouseLeave(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnMouseHover(WPARAM wParam, LPARAM lParam);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	DECLARE_MESSAGE_MAP()


	Color m_clrBg;
	Color m_clrNormal;
	Color m_clrHovering;
	Color m_clrSelected;
	Color m_clrBorderNormal;
	Color m_clrBorderHovering;
	Color m_clrBorderSelected;
	Color m_clrTextNormal;
	Color m_clrTextHovering;
	Color m_clrTextSelected;
	Color m_clrInnerBg;
	Color m_clrBoxBgCold;
	Color m_clrBorderCold;
	Color m_clrFillCold;
	float m_fFontSize;
	int m_nCheck;
	BOOL m_bLBtnDown;
	enum {
		CBS_OVER = 0x00000001,
		CBS_FOCUS = 0x00000002,
		CBS_SELECTED = 0x00000004,
		CBS_TRACKING = 0x00000008
	};

	UINT m_uStatus;
};

class CAmdEdt_CheckBtn : public CAmdEdt_RadioBtn
{
	virtual ULONG GetGestureStatus(CPoint ptTouch) { return 0; }
	
public:
	CAmdEdt_CheckBtn();
	~CAmdEdt_CheckBtn();
	
public:
	virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);
	virtual void LoadColorsFromSkinMgr();
	
protected:
	virtual void PreSubclassWindow();
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg LRESULT OnMouseLeave(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnMouseHover(WPARAM wParam, LPARAM lParam);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	DECLARE_MESSAGE_MAP()

	Color m_clrBoxBg;
	BOOL m_bBoxBgSet;
};

class CAmdEdt_MulTabBtn : public CAmdEdt_CheckBtn
{
	virtual ULONG GetGestureStatus(CPoint ptTouch) { return 0; }
	
public:
	CAmdEdt_MulTabBtn();
	~CAmdEdt_MulTabBtn();
	
	void SetImage(const CString& csIconFile, int width, int height);
	void SetImgs(IPDF_DIBitmap* pN, IPDF_DIBitmap* pHot, IPDF_DIBitmap* pSel, IPDF_DIBitmap* pCold);
	void SetTabMode(BOOL bTab) { m_bTabMode = bTab; }
public:
	virtual void LoadColorsFromSkinMgr();
	virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);
protected:
	void LoadBmps(const CString& csImg, int width, int height);

	IPDF_DIBitmap* m_pBmpN;
	IPDF_DIBitmap* m_pBmpHot;
	IPDF_DIBitmap* m_pSelBmp;
	IPDF_DIBitmap* m_pColdBmp;
	BOOL m_bReleaseIcons;
	BOOL m_bTabMode;
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg LRESULT OnMouseLeave(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnMouseHover(WPARAM wParam, LPARAM lParam);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	DECLARE_MESSAGE_MAP()
};



class CAmdEdt_Slider : public CSliderCtrl
{
	DECLARE_DYNCREATE(CAmdEdt_Slider)
public:
	CAmdEdt_Slider();
	virtual ~CAmdEdt_Slider();
	virtual void OnCustomDraw(NMHDR* pNMHDR, LRESULT* pResult);
	void SetBgClr(COLORREF clr) { m_clrBg = clr; Invalidate(); }
	BOOL m_bOpacityMode;
	COLORREF m_clrBg;
	void SetBackColor(COLORREF clr) { m_clrBack = clr; Invalidate(); }
	
	void SetThumbRingColor(COLORREF clr) { m_clrThumbRing = clr; Invalidate(); }
protected:
	BOOL m_bHoverThumb;
	afx_msg void OnPaint();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnMouseLeave();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	DECLARE_MESSAGE_MAP()

	COLORREF m_clrBack;
	COLORREF m_clrThumbRing;
};
class CAmdEdt_DropItem;
class CAmdEdt_ComboBox : public CWnd
{
public:
	CAmdEdt_ComboBox();
	virtual ~CAmdEdt_ComboBox();
	
	
	
	
	
	BOOL CreateFromArea(int nID, int nAreaID, CWnd* pParent, BOOL bSetParentBg = FALSE);

	void Clear();
	void SetCurSel(int iItem);
	void SetCurSel(CAmdEdt_DropItem* pItem);
	CAmdEdt_DropItem* GetCurSel();
	int GetCurSelItem();
	void SetItemData(CAmdEdt_DropItem* pItem, DWORD_PTR dwData);
	DWORD_PTR GetItemData(CAmdEdt_DropItem* pItem);
	int GetItemIndex(CAmdEdt_DropItem* pItem);
	void SetTitle(const CString& cs);
	void GetTitle(CString& csTitle);
	CAmdEdt_DropItem* AddString(const CString& cs);
	int FindString(int nPos, const CString& csFind);
	void GetLBText(int iItem, CString& csItem);
	int GetCount() { return m_arrItems.GetSize(); }
	CAmdEdt_DropItem* GetItem(int i) { return m_arrItems[i]; }
	void DelItem(CAmdEdt_DropItem* pItem);
	void SetShowDropWndTop(BOOL b) { m_bShowDropWndTop = b; }
	void SetCmbEnable(BOOL bEnable) { m_bEnable = bEnable; }
	void SetParentBg(Color clr) { m_clrParentBg = clr; m_bParentBgSet = TRUE; }
	void SetBgCold(Color clr) { m_clrBgCold = clr; }
	void LoadColorsFromSkinMgr();
	
	
	void StartMarquee();
	void StopMarquee();
protected:

	int m_iSelItem;
	CEdit* m_pEdit;
	BOOL m_bMouseEnter;
	BOOL m_bEnable;
	CTypedPtrArray<CPtrArray, CAmdEdt_DropItem*> m_arrItems;
	IPDF_DIBitmap* m_pBmpDrop;
	CRect m_rcDropArrow;
	BOOL m_bShowDropWndTop;
	BOOL m_bParentBgSet;
	Color m_clrParentBg;
	Color m_clrBorderN;
	Color m_clrBorderHov;
	Color m_clrBorderCold;
	Color m_clrBgN;
	Color m_clrBgHov;
	Color m_clrBgCold;
	Color m_clrText;
	BOOL m_bMarquee;
	int m_nMarqueePos;
	UINT_PTR m_nMarqueeTimer;

	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnDestroy();
	afx_msg void OnPaint();
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg LRESULT OnMouseLeave(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnMouseHover(WPARAM wParam, LPARAM lParam);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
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
class CAmdEdt_DropItem
{
public:
	CAmdEdt_DropItem() {
		m_uID = 0; m_bHovering = FALSE; m_pFontItem = NULL;
	m_clrSel = m_clrN = m_clrH = Color(255, 255, 255, 255); m_dwData = 0;
		m_bSelected = FALSE; m_bDel = TRUE; m_bEnable = TRUE;
		m_clrTextN = Color(255, 0, 0, 0); m_clrTextCold = Color(255, 152,152,152);
		m_clrTextH = Color(255, 0, 0, 0); m_clrTextSel = Color(255,0, 0, 0);
		m_bSep = FALSE; m_clrSep = Color(255, 230, 230, 230); m_bChecked = FALSE; m_bUseIcon = FALSE;
		m_fItemFontSize = 12.f*0.75f;
	}
	virtual ~CAmdEdt_DropItem();
	void UseIcon(BOOL bUsed) {
		m_bUseIcon = bUsed;
	}
	UINT GetCmdID() { return m_uID; }
	void SetCmdID(UINT uID) { m_uID = uID; }
	void SetText(const CString& csText) { m_csText = csText; }
	virtual void DrawItem(CDC* pDC, int nOffsetY);
	virtual void CalcSize(CDC* pDC, int& w, int& h);
	void SetHovering(BOOL bHovering) {
		m_bHovering = bHovering;
	};
	BOOL IsHovering() { return m_bHovering; }
	void SetSelected(BOOL bSel) {
		m_bSelected = bSel;
	}
	void SetEnabled(BOOL bEnable) { m_bEnable = bEnable; }
	BOOL IsEnable() { return m_bEnable; }
	BOOL IsSelected() { return m_bSelected; }
	BOOL IsChecked() { return m_bChecked; }
	void SetChecked(BOOL bCheck) { m_bChecked = bCheck; }
	void SetItemFont(CFont* pFont) { m_pFontItem = pFont; }
	CFont* GetItemFont() { return m_pFontItem; }
	void SetItemRect(const CRect& rcItem) { m_rcItem = rcItem; }
	CRect GetItemRect() { return m_rcItem; }
	void SetColors(Color clrN, Color clrH, Color clrSel = Color(255, 240, 240, 240))
	{ m_clrH = clrH; m_clrN = clrN; m_clrSel = clrSel; }
	void GetColors(Color& clrN, Color& clrH, Color& clrSel) {
		clrN = m_clrN; clrH = m_clrH;  clrSel = m_clrSel;
	}
	void SetTextColors(Color clrN, Color clrCold, Color clrH, Color clrSel)
	{
		m_clrTextN = clrN; m_clrTextCold = clrCold;
		m_clrTextH = clrH; m_clrTextSel = clrSel;
	}
	void GetTextColors(Color& clrN, Color& clrCold, Color& clrH, Color& clrSel) {
		clrN = m_clrTextN; clrCold = m_clrTextCold;
		clrH = m_clrTextH; clrSel = m_clrTextSel;
	}
	float GetItemFontSize() { return m_fItemFontSize; }
	void SetItemFontSize(float f) { m_fItemFontSize = f; }
	CString GetText() { return m_csText; }
	void SetItemData(DWORD_PTR dw) { m_dwData = dw; }
	DWORD_PTR GetItemData() { return m_dwData; }
	void SetDelFlag(BOOL bDel) { m_bDel = bDel; }
	BOOL GetDelFlag() { return m_bDel; }
	BOOL IsPointInItem(const CPoint& pt);




	void GetSubItemArray(CTypedPtrArray<CPtrArray, CAmdEdt_DropItem*>& arr);
	int CountSubItems() { return m_arrSubItems.GetSize(); }
	virtual CAmdEdt_DropItem* AddSubItems(const CString& csSub, UINT uID);
	void RemoveAllSubItems();
	CString GetSubItem(int i);
	UINT GetSubItemID(int i);
	BOOL IsSubItemSep(int i);
	BOOL IsSubItemChecked(int i);

	void SetSep(BOOL bSep) { m_bSep = bSep; }
	BOOL IsSep() {
		return m_bSep;
	}
	void SetSepClr(COLORREF clr) { m_clrSep = clr; }
protected:
	UINT m_uID;
	BOOL m_bHovering;
	BOOL m_bSelected;
	BOOL m_bEnable;
	BOOL m_bChecked;
	BOOL m_bSep;
	BOOL m_bUseIcon;
	CFont* m_pFontItem;
	Color m_clrN;
	Color m_clrH;
	Color m_clrSel;
	Color m_clrTextN;
	Color m_clrTextCold;
	Color m_clrTextH;
	Color m_clrTextSel;
	Color m_clrSep;
	float m_fItemFontSize;

	CRect m_rcItem;
	CString m_csText;
	DWORD_PTR m_dwData;
	BOOL m_bDel;
	


	CTypedPtrArray<CPtrArray, CAmdEdt_DropItem*> m_arrSubItems;
};

class CAmdEdt_DropWnd : public CDialogEx
{
public:
	CAmdEdt_DropWnd(CWnd* pParent);
	virtual ~CAmdEdt_DropWnd();

	void DrawBackground(CDC* pCmpDC, CDC* pDC, const CRect& rcDest, int xSrc, int ySrc);
	void BuildBackground();
	void SetMinWidth(int w) { m_nMinWidth = w; }
	virtual CAmdEdt_DropItem* AddItem(const CString& csItem);
	void SetItemHeight(int h) { m_nItemHeight = h; }
	void SetSelItem(int item);
	CAmdEdt_DropItem* GeSelItem();
	int CountItems() { return m_arrItems.GetSize(); }
	CAmdEdt_DropItem* GetItem(int i) { return m_arrItems[i]; }
	CAmdEdt_DropItem* GetItem(const CPoint& pt);
	void SetAssocWnd(CAmdEdt_ComboBox* pWnd) { m_pAssoWnd = pWnd; }
	void InitColorFromSkinMgr();
	void SetBgClr(Color clr) { m_clrBg = clr; }
	void SetBorderClr(Color clr) { m_clrBorder = clr; }
	void SetItemClrs(Color clrN, Color clrHov, Color clrSel) {
		m_clrItemN = clrN; m_clrItemHov = clrHov; m_clrItemSel = clrSel;
	}
	
	void SetItemTextClrs(Color clrN, Color clrHov, Color clrSel, Color clrCold)
	{
		m_clrItemTextN = clrN; m_clrItemTextHov = clrHov;
		m_clrItemTextSel = clrSel; m_clrItemTextCold = clrCold;
	}
	void SetParentDropWnd(CAmdEdt_DropWnd* pParentDropWnd) { m_pParentDropWnd = pParentDropWnd; }
	void DestroySubDropWnd();
	void SetSelID(int nID) { m_nSelID = nID; }
	int GetSelID() { return m_nSelID; }
	
	void SetSubPopWndEmpty() { m_pSubItemWnd = NULL; }
	void SetItemCheck(UINT uID, BOOL bCheck);



public:
	CPoint m_ptShow;
	BOOL m_bShowDropWndTop;
	BOOL m_bSetCaptureOnShowWindow;
	Color m_clrBg;
	Color m_clrBorder;
	Color m_clrItemN;
	Color m_clrItemHov;
	Color m_clrItemSel;
	Color m_clrItemTextN;
	Color m_clrItemTextHov;
	Color m_clrItemTextSel;
	Color m_clrItemTextCold;
	Color m_clrSep;
	float m_fItemFontSize;
	
		
	enum { IDD = IDD_DROPWND_BASE};
	


	
	
	virtual void DoDataExchange(CDataExchange* pDX);    
	virtual BOOL DestroyWindow();
	virtual BOOL OnInitDialog();
	virtual	BOOL PreTranslateMessage(MSG* pMsg);
	virtual INT_PTR DoModal();
	

	
protected:
	BOOL m_bNotModal;
	CBitmap* m_pBackGround;
	CWnd* m_pParentWnd;
	int m_nMinWidth;
	CFont m_fontItem;
	BOOL m_bMouseEnter;
	CTypedPtrArray<CPtrArray, CAmdEdt_DropItem*> m_arrItems;
	CRect m_rcItems;
	int m_nItemHeight;
	CAmdEdt_DropItem* m_pLBtnDownItem;
	CAmdEdt_ComboBox* m_pAssoWnd;
	int m_nMaxItemWidth;
	int m_nOffsetY;
	CAmdEdt_DropWnd* m_pSubItemWnd;
	CAmdEdt_DropWnd* m_pParentDropWnd;
	
	int MaxOffsetY();
	void UpdateScrollBarRects();
	void DrawScrollBar(Gdiplus::Graphics& g);
	CRect m_rcScrollTrack;
	CRect m_rcScrollThumb;
	BOOL m_bDraggingThumb;
	int m_nDragStartY;
	int m_nDragStartOffset;
	void LayoutItems(BOOL bCalcOnly);
	void AppendItems(CTypedPtrArray<CPtrArray, CAmdEdt_DropItem*>& arr);
	int m_nSelID;
	
	
	afx_msg void OnPaint();
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
	afx_msg LRESULT OnMouseLeave(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnMouseHover(WPARAM wParam, LPARAM lParam);
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	
	
	DECLARE_MESSAGE_MAP()
public:
	enum {
		CBS_OVER = 0x00000001,
		CBS_FOCUS = 0x00000002,
		CBS_SELECTED = 0x00000004,
		CBS_TRACKING = 0x00000008
	};
	UINT m_uStatus;

	friend class CAmdEdt_ComboBox;
	
};

class CAmdEdt_EditEx;
class CAmdEdt_SelectPagePane : public CDialogEx
{
	
public:
	CAmdEdt_SelectPagePane(CWnd* pParent);
	virtual ~CAmdEdt_SelectPagePane();

	void DrawBackground(CDC* pCmpDC, CDC* pDC, const CRect& rcDest, int xSrc, int ySrc);
	void BuildBackground();
	void Init(CWnd* pTarget, int nPages, int iCurPage) {
		m_pTargetWnd = pTarget; m_nPages = nPages; m_iCurPage = iCurPage;
	}
	int GetCurPage() { return m_iCurPage; }
	void SetCurPage(int iPage);
	void SetBgClr(Color clr) { m_clrBg = clr; }
public:
	
		
	enum { IDD = IDD_SELPAGE_PANE };
	




	
	
	virtual void DoDataExchange(CDataExchange* pDX);    
	virtual BOOL DestroyWindow();
	virtual BOOL OnInitDialog();
	virtual	BOOL PreTranslateMessage(MSG* pMsg);

	

	
protected:
	CBitmap* m_pBackGround;
	CFont m_fontEdit;
	CAmdEdt_ImgBtn m_btnFirst;
	CAmdEdt_ImgBtn m_btnPrev;
	CAmdEdt_ImgBtn m_btnNext;
	CAmdEdt_ImgBtn m_btnLast;
	CAmdEdt_EditEx* m_pEdtPageIndex;
	Color m_clrBg;
	HBRUSH m_hBgBrush;

	CWnd* m_pTargetWnd;
	int m_nPages;
	int m_iCurPage;
	CTypedPtrArray<CPtrArray, IPDF_DIBitmap*> m_lsIcons;
	
	
	afx_msg void OnPaint();
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);



	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
	afx_msg LRESULT OnMouseLeave(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnMouseHover(WPARAM wParam, LPARAM lParam);
	
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedBtnFirst();
	afx_msg void OnBnClickedBtnPrev();
	afx_msg void OnBnClickedBtnNext();
	afx_msg void OnBnClickedBtnLast();
	enum {
		CBS_OVER = 0x00000001,
		CBS_FOCUS = 0x00000002,
		CBS_SELECTED = 0x00000004,
		CBS_TRACKING = 0x00000008
	};
	UINT m_uStatus;
};

class CAmdEdt_Edit : public CEdit
{
public:
	CAmdEdt_Edit();
	~CAmdEdt_Edit();
	enum {
		CBS_OVER = 0x00000001,
		CBS_FOCUS = 0x00000002,
		CBS_SELECTED = 0x00000004,
		CBS_TRACKING = 0x00000008
	};

	void SetTip(const CString& csTip) { m_csTip = csTip; }
	void SetUnderline(BOOL bFouseOnly, COLORREF clrN, COLORREF clrHot) {
		m_bUnderline = TRUE; m_bUnderLineFouseOnly = bFouseOnly;
		m_clrN_Underline = clrN; m_clrHot_Underline = clrHot;
	}
	void SetBoundBoxClr(COLORREF clrN, COLORREF clrHot) {
		m_bBoundBox = TRUE; m_clrBound_N = clrN; m_clrBound_N = clrHot;
	}
	void SetDisableBg(COLORREF clrDisBg) {
		m_clrDisBg = clrDisBg;
		m_bUseDisBg = TRUE;
	}
	void SetClrNC(COLORREF clr, COLORREF clrCold) { m_clrNC = clr; m_clrNC_Cold = clrCold; m_bNCSet = TRUE; }
	void SetHCenterText(BOOL bCenter) { m_bHCenterText = bCenter; }
	COLORREF GetBgColor();
	COLORREF GetBorderColor();
	HBRUSH GetBgBrush();
	void SetVCenterText(BOOL bCenter) { m_bVCenterText = bCenter; }
	
	
	void SetParentDrawnBorder() {
		m_bSelfBorder = FALSE;
		ModifyStyle(WS_BORDER, 0);
		ModifyStyleEx(WS_EX_CLIENTEDGE | WS_EX_STATICEDGE | WS_EX_DLGMODALFRAME, 0, SWP_FRAMECHANGED);
	}


protected:
	virtual void PreSubclassWindow();
	afx_msg void OnChar(UINT nChar, UINT nRepCnt, UINT nFlags);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg void OnKillFocus(CWnd* pNewWnd);
	afx_msg void OnSetFocus(CWnd* pOldWnd);
	HBRUSH CtlColor(CDC* pDC, UINT nCtlColor);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnPaint();
	afx_msg void OnNcPaint();
	
	void InvalidateParentFrame();
	afx_msg BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
	void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg LRESULT OnMouseLeave(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnMouseHover(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()
protected:
	CString m_csTip;
	BOOL m_bUnderline;
	BOOL m_bUnderLineFouseOnly;
	COLORREF m_clrN_Underline;
	COLORREF m_clrHot_Underline;
	COLORREF m_clrNC;
	COLORREF m_clrNC_Cold;
	COLORREF m_clrDisBg;
	BOOL m_bUseDisBg;
	BOOL m_bNCSet;
	HBRUSH m_hBgBrush;
	COLORREF m_clrBgBrush;
	BOOL m_bBoundBox;
	COLORREF m_clrBound_N;
	COLORREF m_clrBound_Hot;
	BOOL m_bHCenterText;
	BOOL m_bVCenterText;
	BOOL m_bSelfBorder;
	BOOL m_bMutiLine;

	BOOL m_bHovering;
	UINT m_uStatus;
};


class CMaskWnd : public CWnd
{
public:
	CMaskWnd();
	~CMaskWnd();
public:
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
protected:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnPaint();
	DECLARE_MESSAGE_MAP()
};

class CAlphaPromptWnd : public CWnd
{
public:
	CAlphaPromptWnd(CString csTip);
	~CAlphaPromptWnd();
	void Show(UINT uMissSec);
protected:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnPaint();
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	DECLARE_MESSAGE_MAP()

	CString m_csTip;
	CRgn m_Rgn;
};

class CStaticBtn : public CStatic
{
public:
	CStaticBtn() { 
		m_clrSel = m_clrBorder = m_clrN = m_clrHov = m_clrBK = RGB(240, 240, 240);m_pImg = NULL;
		m_uStatus = 0; m_bHover = FALSE;
		m_bCheck = FALSE;
	}
	~CStaticBtn();
	void SetColors(Color clrBK, Color clrN, Color clrHov, Color clrSel, Color clrBorder)
	{
		m_clrBK = clrBK; m_clrHov = clrHov; m_clrN = clrN;
		m_clrBorder = clrBorder; m_clrSel = clrSel;
	}
	void SetText(const CString& csTitle, const CString& csDesc) {
		m_csTitle = csTitle; m_csDesc = csDesc;
	}



	void SetBtnCheck(BOOL bCheck);
	void SetImg(const CString& csIcon);
protected:
	afx_msg void OnPaint();
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg LRESULT OnMouseLeave(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnMouseHover(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()
private:
	IPDF_DIBitmap* m_pImg;
	Color m_clrBK;
	Color m_clrHov;
	Color m_clrN;
	Color m_clrSel;
	Color m_clrBorder;
	CString m_csTitle;
	CString m_csDesc;


	BOOL m_bHover;
	BOOL m_bCheck;
	enum {
		CBS_OVER = 0x00000001,
		CBS_FOCUS = 0x00000002,
		CBS_SELECTED = 0x00000004,
		CBS_TRACKING = 0x00000008
	};
	UINT m_uStatus;
};

class CFilePathStatic : public CStatic
{
	DECLARE_DYNAMIC(CFilePathStatic)
public:
	CFilePathStatic() { m_uStatus = 0; m_clrBg = RGB(255, 255, 255); };
	~CFilePathStatic() {};

	enum {
		CBS_OVER = 0x00000001,
		CBS_FOCUS = 0x00000002,
		CBS_SELECTED = 0x00000004,
		CBS_TRACKING = 0x00000008
	};
	UINT m_uStatus;
	COLORREF m_clrBg;
protected:
	afx_msg void OnPaint();
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg LRESULT OnMouseLeave(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnMouseHover(WPARAM wParam, LPARAM lParam);
	afx_msg void OnDestroy();
	DECLARE_MESSAGE_MAP()

};

class CImgBtn
{
public:
	CImgBtn();
	~CImgBtn();

	void SetRect(const CRect& rc);
	CRect GetRect() { return m_rect; }
	void SetBmps(IPDF_DIBitmap* pBmpN, IPDF_DIBitmap* pBmpHov, IPDF_DIBitmap* pBmpSel, IPDF_DIBitmap* pBmpSelHov) {
		m_pBmpN = pBmpN; m_pBmpHov = pBmpHov; m_pBmpSel = pBmpSel; m_pBmpSelHov = pBmpSelHov;
	}
	BOOL IsPtInBtn(const CPoint& pt);
	void SetBgClr(COLORREF clr) { m_clrBg = clr; }
	void SetState(int nState);
	int GetState() { return m_nStates; }
	void Draw(CDC* pDC);
	void Show(BOOL bShow) { m_bShow = bShow; }
protected:
	CRect m_rect;
	int m_nStates;
	IPDF_DIBitmap* m_pBmpN;
	IPDF_DIBitmap* m_pBmpHov;
	IPDF_DIBitmap* m_pBmpSel;
	IPDF_DIBitmap* m_pBmpSelHov;
	COLORREF m_clrBg;
	BOOL m_bShow;

};

class CAmdEdt_RotateProgress : public CStatic
{
public:
	CAmdEdt_RotateProgress() {
		m_nProgress = 0; m_nCircleWidth = 8; m_clrBg = Color(255, 243, 244, 246);
		m_clrProgress = Color(255, 116, 121, 255); m_clrText = Color(255, 0, 0, 0);
	};
	~CAmdEdt_RotateProgress() {};

	void SetProgress(int nPos);
protected:
	int m_nProgress;          
	int m_nCircleWidth;       
	Color m_clrBg;            
	Color m_clrProgress;      
	Color m_clrText;          
protected:
	afx_msg void OnPaint();

	afx_msg void OnDestroy();
	DECLARE_MESSAGE_MAP()

};

class CAccountStatic : public CStatic
{
	
public:
	CAccountStatic();
	~CAccountStatic();
	void SetColors(COLORREF clrN, COLORREF clrOver, COLORREF clrDisable)
	{
		m_clrBgNormal = clrN; m_clrBgOver = clrOver; m_clrBgDisable = clrDisable;
	}
	void SetContents(IPDF_DIBitmap* pIcon, IPDF_DIBitmap* pArrowBmp, CString csTitle, CString csDesc);
	BOOL IsLinkStyle() { return m_bLinkStyle; }
public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
protected:
	virtual void PreSubclassWindow();
	afx_msg void OnPaint();
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg LRESULT OnMouseLeave(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnMouseHover(WPARAM wParam, LPARAM lParam);

	DECLARE_MESSAGE_MAP()
	COLORREF m_clrBgNormal;
	COLORREF m_clrBgOver;
	COLORREF m_clrBgDisable;

	enum {
		CBS_OVER = 0x00000001,
		CBS_FOCUS = 0x00000002,
		CBS_SELECTED = 0x00000004,
		CBS_TRACKING = 0x00000008
	};

	UINT m_uStatus;

	IPDF_DIBitmap* m_pIcon;
	IPDF_DIBitmap* m_pArrowBmp;
	CString m_csTitle;
	CString m_csDesc;

	CFont m_fontTitle;
	CFont m_fontDesc;
	BOOL m_bLinkStyle;
};
class CAmdEdt_TipWnd : public CWnd
{
public:
	CAmdEdt_TipWnd(CString csTip) { m_clrBg = 0; m_csTip = csTip; }
	~CAmdEdt_TipWnd() {}
	COLORREF m_clrBg;
	
	
	void ShowTip(CPoint point, int nPosMode, int nTime);
	
protected:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnDestroy();
	afx_msg void OnPaint();
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	DECLARE_MESSAGE_MAP()

	CFont m_fontTip;
	CString m_csTip;

};





















