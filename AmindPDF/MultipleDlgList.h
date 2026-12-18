#pragma once

class CAmdEdt_ScrollBar;

#define LIST_ITEM_STATE_NORMAL		0
#define LIST_ITEM_STATE_HOVERING		1
#define LIST_ITEM_STATE_SELECTED		2
#define LIST_ITEM_STATE_PROCESSING		3


#define LIST_ITEM_CLICKED_POS_NOITEM			0
#define LIST_ITEM_CLICKED_POS_CODE			1
#define LIST_ITEM_CLICKED_POS_DETAILBTN		2
#define LIST_ITEM_CLICKED_POS_MOREBTN		3
#define LIST_ITEM_CLICKED_POS_ITEM			4
#define LIST_ITEM_CLICKED_POS_CHECKBOX		5


#define LIST_ITEM_BTN_UP			0
#define LIST_ITEM_BTN_DOWN			1
#define LIST_ITEM_BTN_OPEN			2
#define LIST_ITEM_BTN_DEL			3


#define LIST_ITEM_PROCESS_NONE			0
#define LIST_ITEM_PROCESS_PROCESSING		1
#define LIST_ITEM_PROCESS_SUCCESS		2
#define LIST_ITEM_PROCESS_FAIL			3

class CMultiDlgListItem
{
public:
	CMultiDlgListItem(CWnd* pParent);
	virtual ~CMultiDlgListItem();

	CRect GetRect() { return m_rect; }
	int GetStates() { return m_nState; }
	void SetStates(int nStates) { m_nState = nStates; }
	CString GetFile() { return m_csFile; }
	virtual void SetRect(LPCRECT lpRect);
	virtual void Draw(int index, int nItems, BOOL bHovering, CDC* pDC);
	virtual void DrawStatic(int index, int nMarginX, int nMarginY, CDC* pDC);
	virtual BOOL Create(const CString& csFile, CWnd* pParent);
	
	void SetChecked(BOOL bChecked);
	BOOL IsChecked();
	void SetProcessState(int nState);
	void SetProcess(int nProg);
	virtual int OnClickedAt(const CPoint& point);
	void SetHoveringBtn(int iBtn);
	int GetHoveringBtn() { return m_iHoveringBtn; }

	
	int HitBtn(CPoint point);
	void SetImgList(const CTypedPtrArray<CPtrArray, IPDF_DIBitmap*>& ls);
protected:
	CRect m_rect;





	CWnd* m_pParent;
	int m_nState;
	int m_nProcessState;
	int m_nProg;
	CString m_csFile;
	CString m_csFileSize;
	
	

	CRect* m_lsBtnRects[LIST_ITEM_BTN_DEL + 1];
	int m_iHoveringBtn;
	

	CTypedPtrArray<CPtrArray, IPDF_DIBitmap*> m_lsIcons;
};

class CMutiDlg_FileListWnd : public CWnd
{
public:
	CMutiDlg_FileListWnd();
	~CMutiDlg_FileListWnd();
	enum {
		CBS_OVER = 0x00000001,
		CBS_FOCUS = 0x00000002,
		CBS_SELECTED = 0x00000004,
		CBS_TRACKING = 0x00000008
	};
	UINT m_uStatus;
	
	void SetNoFileIcon(IPDF_DIBitmap* p) { m_pNoFileIcon = p; }
	int CountSel();
	void SelectAll(BOOL bSel);

	int CountItems() { return m_arrItems.GetSize(); }
	CMultiDlgListItem* GetItem(int i) { return m_arrItems.GetAt(i); }
	void RemoveItem(CMultiDlgListItem* pItem);
	void RemoveItem(const CString& csFile);
	int GetItemIndex(CMultiDlgListItem* pItem);
	
	
public:
	
	void AddFile(const CString& csFile);
	
	void SortItemsByName();
	
	void RefreshTheme();
	
protected:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnDestroy();
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
	afx_msg LRESULT OnMouseLeave(WPARAM wParam, LPARAM lParam);

	afx_msg BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	DECLARE_MESSAGE_MAP()
protected:
	CMultiDlgListItem* HitTestBtns(const CPoint& point, int& iItem);
	CRect GetItemRect(int iItem);
	void MoveItemTo(int iItem, int iMoveTo);
	void GetInsertAfterPage(const CPoint& point);
	void EnsureItemVisible(int iItem);
	void BuildDragingBmp();
	void RemoveItems();
	void LayoutItems();
	int GetViewHeight();      
	int GetContentHeight();   
	int GetMaxScrollPos();    
	void EnableScrollV();
	
	void ScrollTo(int nPos);
	void OffsetItemsV(int nOffsetV);
	void DrawDragingState(CDC* pDC);
	BOOL EndDraging();
	BOOL IsItemInDragingList(CMultiDlgListItem* pItem);
	

	
	int m_nInnerMarginH;
	int m_nInnerMarginV;

	int m_nOffsetY;
	CFont m_fontItem;
	CMultiDlgListItem* m_pCurMouseOverItem;
	CMultiDlgListItem* m_pLBtnDownItem;
	CMultiDlgListItem* m_pInsertAfterItem;
	BOOL m_bLbtnDown;
	CPoint m_ptLbtnDown;
	CPoint m_ptCurMoving;
	BOOL m_bDraging;
	CTypedPtrArray <CPtrArray, CMultiDlgListItem*> m_arrItems;

	CTypedPtrArray <CPtrArray, CMultiDlgListItem*> m_arrDragingItems;

	CRect m_rcItems;

	int m_nItemHeight;
	int m_nItemSpace;
	CBitmap* m_pDragBmp;
	IPDF_DIBitmap* m_pNoFileIcon;
	CAmdEdt_ScrollBar* m_pVScrollBar;
	CTypedPtrArray<CPtrArray, IPDF_DIBitmap*> m_lsIcons;
};