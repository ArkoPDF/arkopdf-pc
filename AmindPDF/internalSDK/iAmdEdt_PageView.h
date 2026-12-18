#pragma once
class iAmdEdt_Document;
class iAmdEdt_PageView;
class iAmdEdt_PageContainView;

class IPDF_Font;
class IPDF_Document;
class IPDF_Page;
class IPDF_Matrix;
class IPDF_PageText;
class IPDF_LogicalStructAnalyser;
class IPDF_Annot;


#define TYPE_SEL_NODE_UNKNOW		0
#define TYPE_SEL_NODE_PARA			1
#define TYPE_SEL_NODE_PATHOBJ		2
#define TYPE_SEL_NODE_IMGOBJ		3
class iAmdEdt_ContentSelectionNode
{
public:
	virtual int GetDataType() = 0;
	virtual void* GetData() = 0;
	virtual void Release() = 0;
};

#define PAGE_MODIFY_NONE		0
#define PAGE_MODIFY_PARA		1
#define PAGE_MODIFY_PAGEOBJ		2
#define PAGE_MODIFY_ANNOTS		4
#define PAGE_MODIFY_PAGES		8
#define PAGE_MODIFY_BOOKMARK	16
#define PAGE_MODIFY_PROTECT		32

#define SEL_MODE_TEXT 0
#define SEL_MODE_PARA 1
class iAmdEdt_PageView
{
public:
	virtual BOOL IsVisible() = 0;
	virtual DWORD GetModifyFlags() = 0;
	virtual void SetModifyFlags(DWORD flag) = 0;
	virtual int GetPageViewIndex() = 0;
	virtual IPDF_Page* GetPDPage() = 0;
	virtual void GetCTM(IPDF_Matrix* ctm) = 0;
	virtual iAmdEdt_Document* GetDocument() = 0;
	virtual void GetSize(float& width, float& height) = 0;
	virtual void GetVisibleRect(CRect& visibleRect) = 0;
	virtual void GetPageRect(CRect& pageRect, BOOL includeMargin) = 0;
	virtual void ViewToPDF(const CPoint& point, PDSDK_FloatPoint& pdfPoint) = 0;
	virtual void PDFToView(const PDSDK_FloatPoint& pdfPoint, CPoint& point) = 0;
	virtual void ViewToPDF(const CRect& rect, PDSDK_FloatRect& pdfRect) = 0;
	virtual void PDFToView(const PDSDK_FloatRect& pdfRect, CRect& rect) = 0;
	virtual void ShowCaret(const PDSDK_FloatPoint &top, const PDSDK_FloatPoint &bottom) = 0;
	virtual void HideCaret() = 0;

	
	virtual IPDF_PageText* GetPageText() = 0;
	virtual void SetSelText(int start, int end, BOOL highlightNow = TRUE) = 0;
	virtual void GetSelText(int& start, int& end) = 0;
	virtual void SetCaretRange(const PDSDK_FloatPoint& top, const PDSDK_FloatPoint& bottom, BOOL visible) = 0;
	virtual void OnPageContentChanged() = 0;
	virtual void ReLoadPageText() = 0;
	
	virtual iAmdEdt_PageContainView* GetContainView() = 0;
	virtual BOOL GetTextSelRgn(CRgn& lastSelRgn, CRgn& curSelRgn) = 0;
	
	
	virtual IPDF_LogicalStructAnalyser* GetLogicalStructAnalyser() = 0;

	
	virtual IPDF_AnnotList* GetAnnotList() = 0;
	virtual BOOL IsAnnotSelected(IPDF_Annot* annot) = 0;

	
	virtual int GetCurDraggingType() = 0;
	virtual void SetCurDraggingType(int type) = 0;

	
	virtual void ShowPopupWnd(IPDF_Annot* annot, CPoint point, BOOL show) = 0;
	virtual void ShowPopupRope(IPDF_Annot* annot, BOOL show) = 0;
	virtual void ClosePopup() = 0;
	virtual void UpdatePopupColor(IPDF_Annot* annot) = 0;
	virtual void ShowContentAsTip(IPDF_Annot* annot, CPoint point) = 0;
	virtual void ClosePopupTip(IPDF_Annot* annot) = 0;
	
	virtual BOOL IsPageObjSelected(IPDF_PageObject* pageObj) = 0;
	virtual IPDF_PageObject* GetCurMouseOveringObj() = 0;
	virtual void SetCurMouseOveringObj(IPDF_PageObject* pageObj) = 0;


	
	virtual void AddSelectedContent(iAmdEdt_ContentSelectionNode* node) = 0;
	virtual int GetSelectedContentCount() = 0;
	virtual iAmdEdt_ContentSelectionNode* GetSelectedContent(int contentIndex) = 0;
	virtual int RemoveSelectedContent(int type, void* data) = 0;
	virtual void ClearSelectedContent() = 0;
	virtual BOOL IsSelectedContent(int type, void* data) = 0;

	
	virtual int GenerateObjID() = 0;
	virtual int AddBookmark(const CString& title, float x, float y, float z) = 0;
public:
	virtual void InsertTrailMark() = 0;
	virtual BOOL RemoveTrailMark() = 0;
};


#define TYPE_RIGHT_PANE_FORMAT			1
#define TYPE_RIGHT_PANE_IMG				2
#define TYPE_RIGHT_PANE_ANNOT			3
#define TYPE_RIGHT_PANE_SEARCHING		4
#define TYPE_RIGHT_PANE_PLACESIGN		5
#define TYPE_RIGHT_PANE_TRANSLATE		6









class CMenu;
class CDC;
class CAmdEdt_AnnotPopupWnd;
class iAmdEdt_PageContainView
{
public:
	virtual void InvalidateView() = 0;
	virtual void InvalidateViewRect(int left, int top, int right, int bottom) = 0;
	virtual void InvalidateViewRgn(CRgn* rgn) = 0;
	virtual CSize Scroll(int dx, int dy, BOOL onlyInRow) = 0;
	virtual void MovePage(CPoint destPoint, CPoint srcPoint) = 0;
	virtual int GetPageIndex(iAmdEdt_PageView* pageView) = 0;
	virtual int GetPageCount() = 0;
	virtual BOOL TrackPopupMenu(UINT menuResId, CPoint& clientPoint) = 0;
	virtual BOOL TrackPopupMenu(CMenu* subMenu, CPoint& clientPoint) = 0;

	virtual void View_ClientToScreen(CRect& rect) = 0;
	virtual void View_ClientToScreen(CPoint& point) = 0;
	virtual void View_ScreenToClient(CRect& rect) = 0;
	virtual void View_ScreenToClient(CPoint& point) = 0;
	virtual void SetClipBoardText(const CString& text) = 0;
	virtual CDC* GetViewDC() = 0;
	virtual void ReleaseViewDC(CDC* dc) = 0;

	virtual void SetViewContentChanged() = 0;
	virtual void SetPDFContentChanged() = 0;
	virtual CRect GetHScrollBarRect() = 0;
	virtual CRect GetVScrollBarRect() = 0;
	virtual void GotoPage(PDSDK_Dest* dest) = 0;
	
	virtual void SetTextFormat(IPDF_Font* font, float fontSize, int align,
	BOOL italic, BOOL bold, BOOL underline, BOOL strikeout, int script, COLORREF textColor,
		float charSpace, float wordSpace, float lineSpace) = 0;
	virtual void ShowFormatPane(BOOL show, const CPoint& top, const CPoint& bottom, const CPoint& startPoint, BOOL alwaysShow) = 0;
	virtual void EnableFormatBtn(UINT cmdId, BOOL enable) = 0;

	virtual float GetZoomFactor() = 0;
	virtual CWnd* GetWnd() = 0;

	virtual void DrawPopupDragingState(const CRect& oldRect, const CRect& curRect, int lineWidth, COLORREF color) = 0;

	virtual void ShowNavPanel(BOOL show) = 0;
	virtual void ShowRightPanel(BOOL show, int type, iAmdEdt_PageView* pageView, iAmdEdt_Tool* tool) = 0;
	virtual BOOL RightPanelIsVisible(int type) = 0;

	virtual void SetWindowFocus() = 0;
	virtual void SetDemoImgObj(iAmdEdt_PageView* pageView, IPDF_PageObject* pageObj, BOOL reDraw) = 0;
	virtual void SetDemoAnnot(iAmdEdt_PageView* pageView, IPDF_Annot* annot, BOOL reDraw) = 0;

	virtual CAmdEdt_AnnotPopupWnd* GetFocusedPopup() = 0;
	virtual void SetFocusedPopup(CAmdEdt_AnnotPopupWnd* popupWnd) = 0;
	virtual void DoTranslate(iAmdEdt_PageView* pageView, const CString& src) = 0;
	virtual void ShowSelTextToolPane(const CPoint& pt, iAmdEdt_PageView* pageView) = 0;
	virtual void HideSelTextToolPane() = 0;

	virtual void ShowTranslatePane(iAmdEdt_PageView* pageView) = 0;
	virtual void HideTranslatePane() = 0;
	virtual void OnAddAnnot(iAmdEdt_PageView* pageView, IPDF_Annot* annot) = 0;
	virtual void OnDelAnnot(iAmdEdt_PageView* pageView, IPDF_Annot* annot) = 0;
	virtual void OnUpdateAnnotContent(iAmdEdt_PageView* pageView, IPDF_Annot* annot) = 0;
	virtual void RegisterPopbarToMainBtn(UINT id, CWnd* popBar) = 0;
};