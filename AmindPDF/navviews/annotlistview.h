#pragma once
class CAmindPDFDoc;
class IPDF_Annot;
class IPDF_DIBitmap;

#define MARGIN_ANNOTITEM_V 12
#define MARGIN_ANNOTITEM_H 12
#define TITLE_HEIGHT_ANNOTITEM 24
#define TITLE_CONTENT_SPACE 12
#define TITEL_HEIGHT_PAGEANNOTS 60
#define MARGIN_ICON_CONTENT 12;

class CAmdEdt_AnnotItemView {
public:
	CAmdEdt_AnnotItemView(IPDF_Annot* pAnnot);
	~CAmdEdt_AnnotItemView();
	IPDF_Annot* GetPDAnnot() { return m_pAnnot; }
	void CalcItemHeight(CDC* pDC, int w, int& height);

	void SetRect(const CRect& rect) { m_rect = rect; }
	CRect GetRect() { return m_rect; }

	void DrawItem(CDC* pDC, int nOffsetY);
	BOOL PtInItem(const CPoint& point) { return m_rect.PtInRect(point); }

	void SetPressed(BOOL bPressed) { m_bPressed = bPressed; }
	BOOL IsPressed() { return m_bPressed; }
	void SetHovering(BOOL bHovering) { m_bHovering = bHovering; }
	BOOL IsHovering() { return m_bHovering; }
	void SetCheck(BOOL bCheck) { m_bCheck = bCheck; }
	BOOL IsCheck() {
		return m_bCheck;
	}
	void SetShowBtnFlag(BOOL bShow) { m_bShowBtn = bShow; }
	BOOL IsBtnShowing() { return m_bShowBtn; }
	void SetFont(CFont* pFont, CFont* pTitleFont) { m_pFont = pFont; m_pTitleFont = pTitleFont; }
	void SetIcon(IPDF_DIBitmap* pIcon) { m_pIcon = pIcon; }
	
	CRect GetBtnRect();
	void SetBtnBmp(IPDF_DIBitmap* pBmp) { m_pBtnBmp = pBmp; }
	void SetBtnHovering(BOOL bHovering) { m_bBtnHovering = bHovering; }
	BOOL IsBtnHovering() { return m_bBtnHovering; }
	void SetBtnPressed(BOOL bPress) { m_bBtnPressed = bPress; }
	BOOL IsBtnPressed() { return m_bBtnPressed; }
	void Copy(CAmdEdt_AnnotItemView* pOther);
	void GetParam(CFont*& pFont, CFont*& pTitleFont, IPDF_DIBitmap*& pIcon, IPDF_DIBitmap*& pBmp) {

		pFont = m_pFont; pTitleFont = m_pTitleFont; pIcon = m_pIcon; pBmp = m_pBtnBmp;
	}
	int m_iPage;
protected:
	IPDF_Annot* m_pAnnot;
	CRect m_rect;

	BOOL m_bPressed;
	BOOL	m_bHovering;
	BOOL	m_bCheck;
	BOOL	m_bShowBtn;

	BOOL m_bBtnHovering;
	BOOL m_bBtnPressed;
	
	
	CFont* m_pFont;
	CFont* m_pTitleFont;
	IPDF_DIBitmap* m_pIcon;
	IPDF_DIBitmap* m_pBtnBmp;
	

};

class CAmdEdt_PageAnnotViews
{
public:
	CAmdEdt_PageAnnotViews(int iPage) {
		m_pAmdEdtDoc = NULL; m_iPage = iPage; m_bExpand = TRUE; m_pTitleFont = NULL;
		m_bExpandBtnHovering = FALSE; m_bExpandBtnPressed = FALSE;
		m_pBmpExpand = NULL;
		m_pBmpCollage = NULL;
	}
	~CAmdEdt_PageAnnotViews();

	void LoadAnnots(CAmindPDFDoc* pDoc, int iPage);
	void DeleteItem(CAmdEdt_AnnotItemView* pItem);
	void AppendItem(CAmdEdt_AnnotItemView* pItem);
	void DrawAnnots(CDC* pDC, int xOffset, int yOffset);
	void SetStartPos(CDC* pDC, int left, int top);
	int GetPageIndex() { return m_iPage; }
	void Collage();
	void Expand();
	BOOL IsExpand() { return m_bExpand; }
	int GetItemsHeight();
	void Offset(int dx, int dy);
	
	void SetFont(CFont* pFont, CFont* pTitleFont);
	void SetItemWidth(int nWidth);
	void SetTitleFont(CFont* pFont) { m_pTitleFont = pFont; }
	int CountAnnotItem() { return m_lsItems.GetSize(); }
	CAmdEdt_AnnotItemView* GetAnnotItem(int i) { return m_lsItems.GetAt(i); }
	CRect GetRect() { return m_rect; }
	CRect GetExpandBtnRect();
	void SetExpandBtnHovering(BOOL bHovering);
	BOOL IsExpandBtnHovering() { return m_bExpandBtnHovering; }
	void SetExpandBtnPressed(BOOL bPress) { m_bExpandBtnPressed = bPress; }
	BOOL IsExpandBtnPressed() {
		return m_bExpandBtnPressed;
	}
	void SetExpandBtnBmps(IPDF_DIBitmap* pExpandBmp, IPDF_DIBitmap* pCollageBmp) {
		m_pBmpExpand = pExpandBmp; m_pBmpCollage = pCollageBmp;
	}
	iAmdEdt_PageView* GetPageView();
protected:
	CAmindPDFDoc* m_pAmdEdtDoc;
	int m_iPage;
	BOOL m_bExpand;
	int m_iItemWidth;
	CRect m_rect;
	CFont* m_pTitleFont;
	BOOL m_bExpandBtnHovering;
	BOOL	m_bExpandBtnPressed;
	IPDF_DIBitmap* m_pBmpExpand;
	IPDF_DIBitmap* m_pBmpCollage;
	CTypedPtrArray<CPtrArray, CAmdEdt_AnnotItemView*> m_lsItems;
};

class CAmdEdt_NavAnnotListView : public CView, public iAmdEdt_PPOEvent
{
	DECLARE_DYNCREATE(CAmdEdt_NavAnnotListView)
public:

	CAmdEdt_NavAnnotListView();
	virtual ~CAmdEdt_NavAnnotListView();
	void SetAmdEdtDoc(CAmindPDFDoc* pDoc) { m_pAmdEdtDoc = pDoc; }
	CAmindPDFDoc* GetAmdEdtDoc() { return m_pAmdEdtDoc; }
	void LoadAnnotItems();
	void LoadPageItems(int iPage); 
	void ExpandItems(int iItems, BOOL bExpand);
	enum {
		CBS_OVER = 0x00000001,
		CBS_FOCUS = 0x00000002,
		CBS_SELECTED = 0x00000004,
		CBS_TRACKING = 0x00000008
	};
	UINT m_uStatus;
	CView* m_pRightPanleView;
	CAmdEdt_PDFView* m_pPDFView;
	CAmdEdt_NavTitleWnd* m_pTitleWnd;

	CAmdEdt_PageAnnotViews* HitTestPageItems(const CPoint& point);
	CAmdEdt_AnnotItemView* HitTestAnnotItem(const CPoint& point, int& iPage);
	void DeleteAnnotItem(CAmdEdt_PageAnnotViews* pVs, CAmdEdt_AnnotItemView* pAnnotItem);
	void DeleteAnnotItem(CAmdEdt_AnnotItemView* pAnnotItem);
	void LayoutItems();

	void OnAddAnnot(int iPage, IPDF_Annot* pAnnot);
	void OnDelAnnot(int iPage, IPDF_Annot* pAnnot);
	void OnUpdateAnnotContent(int iPage, IPDF_Annot* pAnnot);

	void OnReOpenPDF();
	void OnSearch(CString& csSearch);
	void OnCancelSearch();
	void ClearSearchedItems();
	void LayoutSearchedItems();
	
public:
	
	virtual void	OnBeforeInsertPages(iAmdEdt_Document *pDoc, int nInsertAt, int nCount);
	virtual void	OnAfterInsertPages(iAmdEdt_Document *pDoc, int nInsertAt, int nCount);
	virtual void	OnBeforeDeletePages(iAmdEdt_Document *pDoc, int nStart, int nCount);
	virtual void	OnAfterDeletePages(iAmdEdt_Document *pDoc, int nStart, int nCount);
	virtual void	OnBeforeReplacePages(iAmdEdt_Document *pDoc, int nStart, const IPDF_Document* pSrcDoc, const CUIntArray &arrSrcPages);
	virtual void	OnAfterReplacePages(iAmdEdt_Document *pDoc, int nStart, const IPDF_Document* pSrcDoc, const CUIntArray &arrSrcPages);
	virtual void	OnBeforeSwapTwoPage(iAmdEdt_Document *pDoc, int iPage1, int iPage2);
	virtual void	OnAfterSwapTwoPage(iAmdEdt_Document *pDoc, int iPage1, int iPage2);
	virtual void	OnBeforeRotatePage(iAmdEdt_Document *pDoc, int iPage, int nRotate);
	virtual void	OnAfterRotatePage(iAmdEdt_Document *pDoc, int iPage, int nRotate);
	virtual void	OnBeforeResizePage(iAmdEdt_Document *pDoc, int iPage, const PDSDK_FloatRect *pMediaBox, const PDSDK_FloatRect *pCropBox);
	virtual void	OnAfterResizePage(iAmdEdt_Document *pDoc, int iPage, const PDSDK_FloatRect *pMediaBox, const PDSDK_FloatRect *pCropBox);
	virtual void	OnBeforeExtractPage(iAmdEdt_Document *pDoc, const CUIntArray &arrSrcPages, IPDF_Document* pDstDoc);
	virtual void	OnAfterExtractPage(iAmdEdt_Document *pDoc, const CUIntArray &arrSrcPages, IPDF_Document* pDstDoc);
	virtual void	OnBeforeModifyPageAttr(iAmdEdt_Document *pDoc, int nStart, int nCount);
	virtual void	OnAfterModifyPageAttr(iAmdEdt_Document *pDoc, int nStart, int nCount);
	virtual void	OnBeforeMovePages(iAmdEdt_Document *pDoc, int nMoveTo, const CUIntArray& pArrToMove);
	virtual void	OnAfterMovePages(iAmdEdt_Document *pDoc, int nMoveTo, const CUIntArray& pArrToMove);
	virtual void	OnAfterPageDictInserted(IPDF_Document *pDestDoc, int nInsertAt, IPDF_Document *pSrcDoc, const CUIntArray &arrSrcPages, BOOL bEntireDoc = FALSE);
public:
	virtual void OnInitialUpdate();
	virtual void OnDraw(CDC* pDC);  

protected:
	IPDF_DIBitmap* GetAnnotIcon(IPDF_Annot* pAnnot);
	void LoadExpandIcons();
	void BuildList();
	BOOL HasStaleAnnotItems();
	void ReloadAnnotViews();
protected:
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnClose();
	afx_msg void OnDestroy();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
	afx_msg BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
	afx_msg LRESULT OnMouseLeave(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnMouseHover(WPARAM wParam, LPARAM lParam);

	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	
	
	

	DECLARE_MESSAGE_MAP()
	void FreeAnnotViews();
protected:
	CAmindPDFDoc* m_pAmdEdtDoc;
	CTypedPtrArray<CPtrArray, CAmdEdt_PageAnnotViews*> m_lsPageItems;
	CTypedPtrArray<CPtrArray, IPDF_DIBitmap*> m_lsIcons;
	CTypedPtrArray<CPtrArray, CAmdEdt_AnnotItemView*> m_lsSearchedItems;
	CFont m_fontItemTitle;
	CFont m_fontPageTitle;
	CFont m_fontItemContent;
	int m_nOffsetY;
	int m_nOffsetY2;
	CAmdEdt_AnnotItemView* m_pHoveringItem;
	CAmdEdt_AnnotItemView* m_pSelItem;
	CAmdEdt_AnnotItemView* m_pHoveringItem2;
	CAmdEdt_AnnotItemView* m_pSelItem2;
	IPDF_DIBitmap* m_pBmpExpand;
	IPDF_DIBitmap* m_pBmpCollage;
	IPDF_DIBitmap* m_pBmpItemBtn;
	IPDF_DIBitmap* m_pNoCommentsBmp;


	BOOL m_bAnnotListLoaded;
	int m_iCurLoadPage;
	BOOL m_bReloadingAnnotViews;

public:
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
};