#pragma once
class CThumbnRenderEventHandler;

class CAmindPDFDoc;
class iAmdEdt_Document;
class CThumbnPageView;
class CAmdEdt_ThumbnViewPPOEvnets;
class CAmdEdt_NavTitleWnd;

class CMainToolbar;
class CAmdEdt_ScrollBar;

#define PROGRASIVERENDERTIMER          1


#define DRAGMODE_SELPAGE	0
#define DRAGMODE_MOVEPAGE	1

class CAmdEdt_NavPageThumbnView : public CView, public iAmdEdt_PPOEvent, iAmdEdt_PageEvent
{
	DECLARE_DYNCREATE(CAmdEdt_NavPageThumbnView)
public:
	BOOL m_bProgressiveRendering;
	CAmdEdt_NavPageThumbnView();
	virtual ~CAmdEdt_NavPageThumbnView();
	void SetPagesEditingMode(BOOL bPagesEditingMode) { m_bPagesEditingMode = bPagesEditingMode; }
	void SetAmdEdtDoc(CAmindPDFDoc* pDoc) { m_pAmdEdtDoc = pDoc; }
	CAmindPDFDoc* GetAmdEdtDoc() { return m_pAmdEdtDoc; }
	CThumbnPageView* GetPageView(int iPage);
	IPDF_Viewer* GetViewer() { return m_pViewer; }
	int GetPageViewIndex(CThumbnPageView* pView);
	void GetPageCTM(int iPage, IPDF_Matrix* pCTM, int nRoatate);
	void SetScrolls();
	void GetPageRect(CThumbnPageView* pView, CRect& rect, BOOL bIncludMargin);
	CThumbnPageView* GetPageView(const CPoint& point, int& iPage);
	void GotoPage_PDFView(int iPage);
	void AddVisible(int iPage);
	void RemoveVisible(int iPage);
	int CountVisible();
	int GetVisible(int i);
	void RotateLeft();
	void RotateRight();
	void DeletePages(int iStart, int nCount);
	void ResetPDPage(int iPage, IPDF_Page* pPDPage);
	void SplitDocument();
	CAmdEdt_PDFView* m_pPDFView;
	CAmdEdt_NavTitleWnd* m_pTitleWnd;
	void OnReOpenPDF();
	
	void RefreshTheme();
	void InsertBlankPages(int iInsertAt, float width, float height, int nPages);
	int GetSelPageCount(){ return m_arrSelPages.GetSize(); }
	int GetPageCount() { return m_arrPageViews.GetSize(); }


public:
	virtual void OnInitialUpdate();
	virtual void OnDraw(CDC* pDC);  

	enum {
		CBS_OVER = 0x00000001,
		CBS_FOCUS = 0x00000002,
		CBS_SELECTED = 0x00000004,
		CBS_TRACKING = 0x00000008
	};
	UINT m_uStatus;
	CView* m_pRightPanleView;
public:
	BOOL PageIsSelected(int iPage);
	
	virtual void OnGotoPage(int iPage);
	virtual void OnPageContentChange(iAmdEdt_Document *pDoc, const CUIntArray &arrPages);
	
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
protected:
	afx_msg void OnDrawItem(int nIDCtl, LPDRAWITEMSTRUCT lpDrawItemStruct);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnClose();
	afx_msg void OnDestroy();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
	afx_msg LRESULT OnMouseLeave(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnMouseHover(WPARAM wParam, LPARAM lParam);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	
	afx_msg LRESULT OnIdleUpdateCmdUI(WPARAM wParam, LPARAM);
	afx_msg void OnFilePrint();

public:
	
	CRect GetMainToolBarPos();
	
	BOOL IsMainToolBarVisible();
	CRect GetMainToolBarContentRect();
	void CenterMainToolbar();   

	afx_msg void OnEditRedo();
	afx_msg void OnUpdateEditRedo(CCmdUI *pCmdUI);
	afx_msg void OnEditUndo();
	afx_msg void OnUpdateEditUndo(CCmdUI *pCmdUI);

	DECLARE_MESSAGE_MAP()
protected:
	BOOL CreateMainToolbar();
	void InitPageViews();
	void ReloadPageViews();
	int AdjustDragMode();
	int GetInsertAfterPage(const CPoint& point);
	int GetSelPages();
	BOOL GetSelPages(int& iStart, int& iEnd);
	void GetSelRangeString();
	BOOL PtInSels(const CPoint& point);
	CRect GetPageInsertAfertRect(int iPage);
	void ClearSels();
	CAmindPDFDoc* m_pAmdEdtDoc;
	CPoint m_ptLBtnDown;
	int m_nDragMode;
	CPoint m_ptCurDraging;
	CRect m_rcSel;
	CUIntArray m_arrSelPages;
	int m_iCurInsertAfter;

	CRect m_rcLastInsertAfter;
	CRect m_rcCurInsertAfter;
	
	CThumbnPageView* m_pCurSelPage;

	BOOL m_bPagesEditingMode;
	CString m_csSelRange;
	int m_iCurInsertAt;
	
protected:
	IPDF_Viewer* m_pViewer;
	CThumbnRenderEventHandler* m_pRenderEventHandler;
	CTypedPtrArray<CPtrArray, CThumbnPageView*> m_arrPageViews;
	CUIntArray m_arrVisPages;
	int m_nScrollStep_X;
	int m_nScrollStep_Y;
	int m_iCurScale;

	CFont m_fontTitle;

	CAmdEdt_ScrollBar* m_pVScrollBar;
	CAmdEdt_ScrollBar* m_pHScrollBar;

	CMainToolbar* m_pMainToolBar;
public:
	afx_msg void OnInsertpageBlankpage();
	afx_msg void OnInsertpageFrompdf();
	afx_msg void OnInsertpageFromimage();
	afx_msg void OnEditpagethumbnReplacepage();
	afx_msg void OnEditpagethumbnExtractpage();
	afx_msg void OnEditpagethumbnSplitDoc();
	afx_msg void OnEditpagethumbnRotatepage();
	afx_msg void OnEditpagethumbnRotatepageRight();
	afx_msg void OnEditpagethumbnDeletepage();
	afx_msg void OnEditpagethumbnEnlargepagethumbnails();
	afx_msg void OnEditpagethumbnReducepagethumbnails();
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
};

class CThumbnRenderEventHandler : public IViewer_RenderCallbacks
{
public:
	CThumbnRenderEventHandler(CAmdEdt_NavPageThumbnView* pView) { m_pView = pView; }
	~CThumbnRenderEventHandler() {}
	CAmdEdt_NavPageThumbnView* m_pView;

	virtual IPDF_Document* GetDocument();
	virtual IPDF_Page* GetPage(int page_index);
	virtual int ParsePage(int page_index);
	virtual int IsPageLocked();

	
	virtual unsigned int GetTickCount();

	
	virtual	void OnBeforeDraw(IPDF_DIBitmap* bmp);
	virtual	void OnAfterDraw(IPDF_DIBitmap* bmp);
	virtual	void OnDrawBackground(IPDF_DIBitmap* bmp);
	virtual	void OnDrawPShawdow(IPDF_DIBitmap* bmp, int page_index);
	virtual	void OnPageVisible(int page_index, int visible);
	virtual	void OnPageIndexChange(int page_index);
	virtual	void OnStartRendering();
	virtual	void OnFinishRendering();
	virtual	void OnRenderDataChange();
	virtual void OnScalePage(int page_index);
	virtual void OnGotoPage(int page_index);
};

class IPDF_AnnotList;
class CThumbnPageView
{
public:
	CThumbnPageView(CAmdEdt_NavPageThumbnView* pView);
	~CThumbnPageView();

	virtual BOOL IsVisible() { return m_bVisible; }
	void SetVisible(BOOL bVisible) { m_bVisible = bVisible; }

	virtual IPDF_Page* GetPDPage();
	virtual void GetCTM(IPDF_Matrix* pCTM);
	virtual iAmdEdt_Document* GetDocument();
	virtual void GetSize(float& width, float& height);
	virtual void GetVisibleRect(CRect& rcVisible);
	virtual void GetPageRect(CRect& rcPage, BOOL bIncludeMargin);
	void SetPDPageEmpty();
	void SetPDPage(IPDF_Page* pPage) { m_pPDPage = pPage; FreeAnnotList(); }
	void FreeAnnotList() { if (m_pAnnotList)m_pAnnotList->Release(); m_pAnnotList = NULL; }

	void DisplayAnnots(CDC* pDC, int showwidget);
	
protected:
	CAmdEdt_NavPageThumbnView* m_pView;
	IPDF_Page* m_pPDPage;
	BOOL m_bVisible;
	IPDF_AnnotList* m_pAnnotList;
	void LoadAnnots();
};


