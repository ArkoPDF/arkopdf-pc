#pragma once

#include "titlebar/mainfrm_titlebtns.h"
#include "dlg_widgets.h"
class CAmindPDFDoc;
class CAmdEdt_ToolBtnGroup;
class CAmdEdt_TitleBtn;

class CAmdEdt_NavAnnotListView;
class CAmdEdt_NavBookmarkView;
class CAmdEdt_NavCatalogView;
class CAmdEdt_NavPageThumbnView;
class CAmdEdt_LayerView;
class CAmdEdt_NavSearchingView;
class CAmdEdt_NavAttachmentView;

class CAmdEdt_PDFView;
class CAmdEdt_RightPanelView;

#define NAV_VIEW_WIDTH		320





#define RP_VIEW_WIDTH		420


class CAmdEdt_NavTitleBtn : public CAmdEdt_TitleBtn
{
public:
	CAmdEdt_NavTitleBtn() {}
	virtual ~CAmdEdt_NavTitleBtn() {}
	virtual void CalcSize(int& width, int& height, BOOL bShowTilte = TRUE);
};

class CAmdEdt_NavTitleGroup : public CAmdEdt_ToolBtnGroup
{
public:
	CAmdEdt_NavTitleGroup(CWnd* pParent, BOOL bVert);
	virtual ~CAmdEdt_NavTitleGroup() {}
	virtual void DrawBtns(Gdiplus::Graphics&  graphics, CDC* pDC, IPDF_WindowsDevice* pWinDC);
BOOL m_bDrawBorder;

	void SetBkClr(COLORREF clrSelBk, COLORREF crlHoverBk);
protected:
	COLORREF m_clrSelBK;
	COLORREF m_clrHoverBK;
};
class CAmdEdt_MainToolGroup;
class CAmdEdt_MainToolBtn;
#define NAV_TITLE_BAR_HEIGHT 40
#define NAV_TITLE_BAR_VSPACE 15
#define NAV_TITLE_BAR_HMAGIN 8
#define NAVE_TITLE_BAR_VMARGIN	12
#define NAVE_TITLE_BAR_SEARCH 40
struct _NavPaneTitleBtn {
	int uCmdID;
	UINT uTipID;
	UINT uBmpID;
	UINT uBmpColdID;
};
class CAmdEdt_NavTitleWnd : public CWnd
{
public:
	CAmdEdt_NavTitleWnd();
	virtual ~CAmdEdt_NavTitleWnd();
	virtual void OnAssocViewSelectedItem(BOOL bSel) {}
	void SetTitle(const CString& csTitle) { m_csTitle = csTitle; }
	CString GetTitle() { return m_csTitle; }
	
	virtual void RefreshTheme();
	void SetAssocWnd(CWnd* pWnd) { m_pAssocWnd = pWnd; }
	virtual void CalcSize(int& width, int& height);
	virtual void CreatWnd(CWnd* pParent, const CString& csTitle, const CRect& rcWnd) {}

	CFont* m_pFont;
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	CMFCToolTipCtrl m_TipCtrl;
	virtual void OnUpdateBtns(int iSelItem, int nPageCount) {}
	DECLARE_MESSAGE_MAP()
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnPaint();
	
protected:
	CString m_csTitle;
	CAmdEdt_MainToolGroup* m_pToolGroup;
	CWnd* m_pAssocWnd;
	CRect m_rcCloseBtn;
	BOOL m_bOveringCloseBtn;
	CPoint m_ptLBtnDown;
	BOOL m_bAssocViewItemSelected;
public:
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
};
class CAmdEdt_PagesTitleWnd : public CAmdEdt_NavTitleWnd
{
public:
	CAmdEdt_PagesTitleWnd();
	virtual ~CAmdEdt_PagesTitleWnd();
	virtual void CalcSize(int& width, int& height);
	virtual void CreatWnd(CWnd* pParent, const CString& csTitle, const CRect& rcWnd);
	CAmdEdt_MainToolBtn* HitTestBtns(const CPoint& point);
	virtual void OnAssocViewSelectedItem(BOOL bSel);
	virtual void OnUpdateBtns(int iSelItem, int nPageCount);
public:
	DECLARE_MESSAGE_MAP()
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnPaint();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg LRESULT OnIdleUpdateCmdUI(WPARAM wParam, LPARAM);
	afx_msg void OnInsertpageBlankpage();
	afx_msg void OnInsertpageFrompdf();
	afx_msg void OnInsertpageFromimage();
	afx_msg void OnEditpagethumbnReplacepage();
	afx_msg void OnEditpagethumbnExtractpage();
	afx_msg void OnEditpagethumbnDeletepage();
	afx_msg void OnEditpagethumbnRotatepage();
	afx_msg void OnEditpagethumbnRotatepageRight();
	afx_msg void OnEditpagethumbnEnlargepagethumbnails();
	afx_msg void OnEditpagethumbnReducepagethumbnails();
protected:
	CAmdEdt_MainToolBtn* m_pCurMouseOverBtn;
	CAmdEdt_MainToolBtn* m_pCurSelBtn;
	
};
class CAmdEdt_CatalogTitleWnd : public CAmdEdt_NavTitleWnd
{
public:
	CAmdEdt_CatalogTitleWnd();
	virtual ~CAmdEdt_CatalogTitleWnd();
	virtual void CalcSize(int& width, int& height);
	virtual void CreatWnd(CWnd* pParent, const CString& csTitle, const CRect& rcWnd);
	CAmdEdt_MainToolBtn* HitTestBtns(const CPoint& point);
	virtual void OnAssocViewSelectedItem(BOOL bSel);
protected:
	CAmdEdt_MainToolBtn* m_pCurMouseOverBtn;
	CAmdEdt_MainToolBtn* m_pCurSelBtn;
	int m_nFontSize;
public:
	DECLARE_MESSAGE_MAP()
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnPaint();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnEditcatalogitemDelete();
	afx_msg void OnEditcatalogitemRename();
	afx_msg void OnEditcatalogitemAdditem();
	afx_msg void OnEditcatalogitemAddchild();
	afx_msg void OnEditcatalogitemSetdestination();
	afx_msg void OnZoominBookmark();
	afx_msg void OnZoomoutBookmark();
};
class CAmdEdt_AnnotTitleWnd : public CAmdEdt_NavTitleWnd
{
public:
	CAmdEdt_AnnotTitleWnd();
	virtual ~CAmdEdt_AnnotTitleWnd();
	virtual void CalcSize(int& width, int& height);
	virtual void CreatWnd(CWnd* pParent, const CString& csTitle, const CRect& rcWnd);
	CAmdEdt_MainToolBtn* HitTestBtns(const CPoint& point);
	virtual void OnAssocViewSelectedItem(BOOL bSel);
	
	virtual void RefreshTheme();
protected:
	void UpdateSearchEditColors();
	CAmdEdt_MainToolBtn* m_pCurMouseOverBtn;
	CAmdEdt_MainToolBtn* m_pCurSelBtn;

	CAmdEdt_ImgBtn m_btnSearch;
	CAmdEdt_Edit m_edtSearch;
	CFont m_fontEdit;
	BOOL m_bSrchEdtHovering;
	CRect m_rcSearchBox;		
	CRect m_rcCloseSearching;
	BOOL m_bHoveringCloseSearching;
public:
	DECLARE_MESSAGE_MAP()
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnPaint();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnBnClickedSearch();
};
class CAmdEdt_AttachmentTitleWnd : public CAmdEdt_NavTitleWnd
{
public:
	CAmdEdt_AttachmentTitleWnd();
	virtual ~CAmdEdt_AttachmentTitleWnd();
	virtual void CalcSize(int& width, int& height);
	virtual void CreatWnd(CWnd* pParent, const CString& csTitle, const CRect& rcWnd);
	CAmdEdt_MainToolBtn* HitTestBtns(const CPoint& point);
	virtual void OnAssocViewSelectedItem(BOOL bSel);
public:
	DECLARE_MESSAGE_MAP()
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnPaint();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);

	afx_msg void OnNavAddAttach();
	afx_msg void OnNavOpenAttach();
	afx_msg void OnNavEditDescription();
	afx_msg void OnNavSaveAttach();
	afx_msg void OnNavDeleteAttach();
protected:
	CAmdEdt_MainToolBtn* m_pCurMouseOverBtn;
	CAmdEdt_MainToolBtn* m_pCurSelBtn;

};
class CAdvSchDlg;
class CAmdEdt_SearchTitleWnd : public CAmdEdt_NavTitleWnd
{
public:
	CAmdEdt_SearchTitleWnd();
	virtual ~CAmdEdt_SearchTitleWnd();
	virtual void CalcSize(int& width, int& height);
	virtual void CreatWnd(CWnd* pParent, const CString& csTitle, const CRect& rcWnd);
	virtual void OnAssocViewSelectedItem(BOOL bSel) {}
	CAmdEdt_MainToolBtn* HitTestBtns(const CPoint& point);
	void OnAdvSchDlgDestroy();

	void SetSchInfo(const CString& csFind, BOOL bCurDoc, BOOL bAllOpenDoc, const CString& csFolder) {
		m_csFindWhat = csFind;
		m_csFolder = csFolder;
		m_bCurDoc = bCurDoc;
		m_bAllOpenDoc = bAllOpenDoc;
	}
public:
	
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnPaint();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnNavSearch();
	afx_msg void OnNavSearchReplace();
	afx_msg void OnNavSearchAdvance();

	DECLARE_MESSAGE_MAP()
protected:
	CAmdEdt_MainToolBtn* m_pCurMouseOverBtn;
	CAmdEdt_MainToolBtn* m_pCurSelBtn;
	CAdvSchDlg* m_pAdvSchDlg;

	CString m_csFindWhat;
	CString m_csFolder;
	BOOL m_bCurDoc;
	BOOL m_bAllOpenDoc;
};
class CAmdEdt_LayerTitleWnd : public CAmdEdt_NavTitleWnd
{
public:
	CAmdEdt_LayerTitleWnd();
	virtual ~CAmdEdt_LayerTitleWnd();
	virtual void CalcSize(int& width, int& height);
	virtual void CreatWnd(CWnd* pParent, const CString& csTitle, const CRect& rcWnd);
	virtual void OnAssocViewSelectedItem(BOOL bSel) {}
public:
	DECLARE_MESSAGE_MAP()
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnPaint();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnSize(UINT nType, int cx, int cy);
};

class CAmdEdt_NavPanelView : public CView
{
	DECLARE_DYNCREATE(CAmdEdt_NavPanelView)
public:
BOOL IsProgressRendering();
	CAmdEdt_NavPanelView();
	virtual ~CAmdEdt_NavPanelView();
	void SetAmdEdtDoc(CAmindPDFDoc* pDoc) { m_pAmdEdtDoc = pDoc; }
	CAmindPDFDoc* GetAmdEdtDoc() { return m_pAmdEdtDoc; }
	
	int GetSearchResultCount(int nMs);
	int GetReplaceCount();
	void SetSiblingView(CAmdEdt_PDFView* pPDFView, CAmdEdt_RightPanelView* pRightView);
	enum {
		CBS_OVER = 0x00000001,
		CBS_FOCUS = 0x00000002,
		CBS_SELECTED = 0x00000004,
		CBS_TRACKING = 0x00000008
	};
	UINT m_uStatus;
	CAmdEdt_TitleBtn* HitTestBtns(const CPoint& point);
	void SetCurSelBtn(CAmdEdt_TitleBtn* pCurSelBtn);
	void ShowNavView(UINT uNavBtnCmdID);
	void ShowNavView(CView* pView);
	void CreateView(UINT uNavBtnCmdID);
	void Expand(BOOL bExpand);

	










	UINT PickConfigDefaultNavCmdID();
	UINT PickFirstVisibleNavCmdID();

	








	void SwitchToNav(UINT uNavBtnCmdID);

	










	void ApplyHiddenConfig();

	afx_msg LRESULT OnUiConfigChanged(WPARAM wParam, LPARAM lParam);
	void Collage();
	void SetExpandBtn(BOOL bExpand);
	BOOL IsExpand() { return m_bExpand; }

	void OnAddAnnot(int iPage, IPDF_Annot* pAnnot);
	void OnDelAnnot(int iPage, IPDF_Annot* pAnnot);
	void OnUpdateAnnotContent(int iPage, IPDF_Annot* pAnnot);

	void OnReOpenPDF();
	int AddBookmark(int iPage, const CString& csTitle, float x, float y, float z);
	void DoSearch(const CString& csKey);
	void DoReplace(const CString& csKey, const CString& csReplace);
	void DoAdvSearch(const CString& csFind, BOOL bCurDoc, BOOL bAllOpenDoc, const CString& csFolder);
	void SetFontInfo(const CString& csFontName, float font_size, unsigned int font_clr, int nBold, int nItalic)
	{
		m_bAuto = TRUE;
		m_csFontName = csFontName;
		m_font_size = font_size;
		m_font_clr = font_clr;
		m_nBold = nBold;
		m_nItalic = nItalic; 
	}
public:
	virtual void OnInitialUpdate();
	virtual void OnDraw(CDC* pDC);  

	virtual BOOL PreTranslateMessage(MSG* pMsg);
	CMFCToolTipCtrl m_TipCtrl;
public:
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
	afx_msg LRESULT OnMouseLeave(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnMouseHover(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnThemeChanged(WPARAM wParam, LPARAM lParam);


	afx_msg void OnShowPagesView();
	afx_msg void OnShowCatologView();
	afx_msg void OnShowBookmarkView();
	afx_msg void OnShowAnnotListView();
	afx_msg void OnShowLayerView();
	afx_msg void OnShowAttachmentView();
	afx_msg void OnShowSearchingView();
	afx_msg LRESULT OnExpandTo(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnGotoPageByBookmark(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnBookmarkChanged(WPARAM wParam, LPARAM lParam);
	afx_msg void OnExpand();
	
	
	
	afx_msg void OnPluginNavCmd(UINT nID);
	DECLARE_MESSAGE_MAP()
public:
	
	bool IsPluginNavCmd(UINT uCmdID) const;
	
	void ShowPluginNavPanel(UINT uNavBtnCmdID);
	
	void HidePluginNavPanel();
	
	void LayoutPluginNavPanel();
	
	void DestroyPluginNavPanel();
	
	void HideBuiltinNavViews();
protected:
	
	HWND m_hPluginPanel;
	
	UINT m_nPluginPanelCmd;

	CAmindPDFDoc* m_pAmdEdtDoc;
	CAmdEdt_NavTitleGroup* m_pNavBtnGroup;
	CAmdEdt_TitleBtn* m_pCurMouseOverBtn;
	CAmdEdt_TitleBtn* m_pCurSelBtn;
	CAmdEdt_TitleBtn* m_pLDownBtn;

	CFont m_fontTitle;

	CRect m_rcBar;
	
	CAmdEdt_NavPageThumbnView* m_pPageThumbView;
	CAmdEdt_NavCatalogView* m_pCatalogView;
	CAmdEdt_NavAnnotListView* m_pAnnotListView;
	CAmdEdt_NavSearchingView* m_pSearchingView;
	CAmdEdt_NavAttachmentView* m_pAttachmentView;
	CAmdEdt_LayerView* m_pLayerView;
	
	CAmdEdt_NavTitleWnd* m_pCatalogTitleWnd;
	CAmdEdt_NavTitleWnd* m_pThumbTitleWnd;
	CAmdEdt_NavTitleWnd* m_pCommentTitleWnd;
	CAmdEdt_NavTitleWnd* m_pAttachmentTitleWnd;
	CAmdEdt_NavTitleWnd* m_pSearchTitleWnd;
	CAmdEdt_NavTitleWnd* m_pLayerTitleWnd;
	
	CAmdEdt_PDFView* m_pPDFView;
	CAmdEdt_RightPanelView* m_pRightPanleView;
	
	BOOL m_bExpand;
	
	CRect m_rcSlider;
	CRect m_rcLastSlider;
	CPoint m_ptLbtnDown;
	BOOL m_bCapture;

	
	CString m_csFontName;
	float m_font_size;
	unsigned int m_font_clr;
	int m_nBold;
	int m_nItalic;
	BOOL m_bAuto;


};