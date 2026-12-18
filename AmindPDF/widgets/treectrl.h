#pragma once
#include<GdiPlus.h>
using namespace Gdiplus;
class IPDF_DIBitmap;
class CTreeItem
{
public:
	
	CTreeItem* m_pParent;
	CTreeItem* m_pFirstChild;   
	CTreeItem* m_pNextSibling;  
	int m_nLevel;
	CString m_strText;
	BOOL m_bHover;
	BOOL m_bHilight;
	BOOL m_bSelected;
	
	CTreeItem();
	CTreeItem(const CString& csText, IPDF_DIBitmap* pIcon, IPDF_DIBitmap* pIconSel);
	~CTreeItem();
	CTreeItem* Clone(int nLevel);
	void CloneChild(CTreeItem* pParent, CTreeItem* pChild);
	void AddChild(CTreeItem* pChild);
	void RemoveChild(CTreeItem* pChild);
	void DeleteChild(CTreeItem* pChild);
	CTreeItem* GetFirstChild() { return m_pFirstChild; }
	CTreeItem* GetNextSpling() { return m_pNextSibling; }
	void* GetItemData() { return m_pItemData; }
	void SetItemData(void* p) { m_pItemData = p; }
	BOOL HasChildren() const { return m_pFirstChild != NULL; }
	BOOL IsExpanded()const { return m_bExpanded; }
	void SetExpand(BOOL b) { m_bExpanded = b; }
	void DrawItem(CDC* pDC, int nOffsetX, int nOffsetY);
	void DrawItemStatic(CDC* pDC);
	BOOL OnClickedAt(CPoint point, int nOffsetX, int nOffsetY);
	CRect GetTitleRect() { return m_rcTitle; }
	CRect GetRect() { return m_rcItem; }
	void SetRect(CRect rc);
	void CalcSize(CDC* pDC, Graphics& g, int& w, int& h);
	
protected:
	void* m_pItemData;

	IPDF_DIBitmap* m_pIcon;
	IPDF_DIBitmap* m_pIconSel;
	BOOL m_bExpanded;
	CRect m_rcItem;
	CRect m_rcExpandBtn;
	CRect m_rcTitle;

	
	BOOL m_bEditing;
	int m_nCaretPos;
};



const int SPACE_ITEM_V = 4;
const int ICON_SIZE = 16;
const int LEVEL_OFFSET = 20;
const int SCROLL_STEP = 20;
class IPDF_BookmarkTree;
class CAmdEdt_SetDestDlg;
class CAmdEdit_TreeCtrlEdit;
class CAmdEdt_ScrollBar;
class CAmdEdt_TreeCtrl2 : public CWnd
{
	DECLARE_DYNAMIC(CAmdEdt_TreeCtrl2)

public:
	enum {
		CBS_OVER = 0x00000001,
		CBS_FOCUS = 0x00000002,
		CBS_SELECTED = 0x00000004,
		CBS_TRACKING = 0x00000008
	};
	UINT m_uStatus;
	CAmdEdt_TreeCtrl2();
	virtual ~CAmdEdt_TreeCtrl2();

	UINT m_msgSelItem;
	UINT m_msgChanged;

	CTreeItem* AddItem(CTreeItem* pParent, LPCTSTR szText);
	CTreeItem* AddSbling(CTreeItem* pPrev, LPCTSTR szText);
	
	void DeleteSelectedItems();
	void MoveSelectedItemsTo(CTreeItem* pInsertAfter);
	void DeleteAllItems();
	void LayoutTree();
	void SetPDFTree(IPDF_BookmarkTree* pTree) { m_pPDFBkTree = pTree; }
	void SetDest(int iPage, float zoom, float x, float y);
	void BindPDBookmark(CTreeItem* pItem, const CString& csTitle);

	afx_msg void OnEditcatalogitemDelete();
	afx_msg void OnEditcatalogitemRename();
	afx_msg void OnEditcatalogitemAdditem();
	afx_msg void OnEditcatalogitemAddchild();
	afx_msg void OnEditcatalogitemSetdestination();
protected:
	void DrawNode(CTreeItem* pNode, Graphics& g, CDC* pDC);
	void Layout(CTreeItem* pNode, int& top);
	CTreeItem* HitTest(CTreeItem* pNode, CPoint point);
	void ExpandItem(CTreeItem* pItem);
	BOOL PreTranslateMessage(MSG* pMsg);

	void BuildDragingBmp();
	void DrawDragingState(CDC* pDC);
	void EnsureItemVisible(CTreeItem* pItem);


	DECLARE_MESSAGE_MAP()

	afx_msg void OnPaint();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
	afx_msg void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg BOOL OnToolTipText(UINT id, NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnKillFocus(CWnd* pNewWnd);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnDestroy();


	afx_msg LRESULT OnEndEditNode(WPARAM wParam, LPARAM lParam);
	afx_msg void OnMouseLeave();
	
	void UpdateScrollBar();

	void InitToolTip();

	
	void StartEdit(CTreeItem* pItem);
	void EndEdit(BOOL bSave = TRUE);

	CTreeItem* m_pHoverItem;
	CTreeItem* m_pSelectItem;
	CTreeItem* m_pEditItem;
	CTreeItem* m_pRClickedItem;
	IPDF_DIBitmap* m_pIcon;
	IPDF_DIBitmap* m_pIconSel;

	CTreeItem* m_pRoot;
	CTypedPtrArray<CPtrArray, CTreeItem*> m_arrSelItems;

	CToolTipCtrl m_toolTip;

	BOOL m_bEditingMode;

	int m_nScrollPosY;
	int m_nScrollPosX;
	int m_nTotalHeight;
	int m_nMaxWidth;

	BOOL m_bDragging;          
	CTreeItem* m_pDropTarget; 
	int m_nInsertAtTopOrBottom; 
	CPoint m_ptLbtnDown;
	CPoint m_ptCurMoving;
	CBitmap* m_pDragBmp;

	IPDF_BookmarkTree* m_pPDFBkTree;
	CAmdEdt_SetDestDlg* m_pSetDestDlg;

	CAmdEdit_TreeCtrlEdit* m_pEdit;
	CFont m_fontEdit;

	CAmdEdt_ScrollBar* m_pVScrollBar;
	CAmdEdt_ScrollBar* m_pHScrollBar;
};
