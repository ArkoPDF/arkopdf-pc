#pragma once
#include "internalSDK/iAmdEdt_PageView.h"


#define WM_AMD_SHADOW_SYNC (WM_APP + 141)

class CAmdEdt_ShowView;
class CAmdEdt_PDFView;

class CAmdEdt_SelTextToolPane;
class CAmdEdt_FloatTranslatelPane;
class CPDFTransPane;

class CAmindPDFDoc;

class iAmdEdt_PageView;

class IPDF_Viewer;
class IPDF_AnnotList;
class CAmdEdt_PageViewImpl;
class CRenderEventHandler;
class CAmdEdt_PrintProvider;

class CAmdEdt_Caret;
class CAmdEdt_AnnotPopupWnd;

class CAmdEdt_FloatBar;
class CAmdEdt_FloatPageNumPane;

#define AI_ACTION_UNKNOW		-1
#define AI_ACTION_TALKPDF		0
#define AI_ACTION_SUMMARIZE		5
#define AI_ACTION_DOCMINDMAP	7
#define AI_ACTION_AGENT			8

#define MSG_FINISH_RENDERING			WM_USER+103
#define MSG_DOPAGEEVENT			       WM_USER+104
#define MSG_FINISH_TRANS_DOC			WM_USER+105
#define MSG_FINISH_TRANS_PAGE			WM_USER+106

#define PROGRASIVERENDERTIMER          1
#define TIMER_CARET						2
#define ADDVIEWRECODETIMER				3
#define TIMER_SHOWWELCOMEDLG				4
#define TIMER_DRAW_PROG				5
#define TIMER_FT_CARET				6	
typedef enum _ZOOMMODE
{
	ZOOM_MODE_NONE = 0,
	ZOOM_MODE_ACTUAL_SCALE,
	ZOOM_MODE_ACTUAL_SIZE,
	ZOOM_MODE_FIT_PAGE,
	ZOOM_MODE_FIT_WIDTH,
	ZOOM_MODE_FIT_HEIGHT,
	ZOOM_MODE_FIT_RECTANGLE,
	ZOOM_MODE_FIT_VISIBLE,

}ZOOMMODE;

#define  PAGE_ZOOM_IN                 1
#define  PAGE_ZOOM_OUT                2 

class CAmdEdt_RightPanelView;
class CAmdEdt_NavAnnotListView;
class CFindTextDlg;
class CPDFAgentDlg;
class CAmdEdt_ScrollBar;
class CMainToolbar;

class CAmdEdt_PDFView : public CView, public iAmdEdt_PageContainView, public iAmdEdt_PPOEvent, public iAmdEdt_MainToolGroupEvent
{
public: 
	CAmdEdt_PDFView() noexcept;
	DECLARE_DYNCREATE(CAmdEdt_PDFView)
	CAmindPDFDoc* GetDocument() const;
	
	BOOL m_bProgressiveRendering;
	BOOL IsNavPanelRendering();
	void ReOpenPDF();

	BOOL CreateMainToolbar();
	void CenterMainToolbar();
	
	CMainToolbar* GetMainToolbar() { return m_pMainToolBar; }
	
	void ApplyUiConfigVisibility();

	



	void ApplyPageModeFromConfig();

	



	void ApplyPageZoomFromConfig();
	afx_msg LRESULT OnUiConfigChanged(WPARAM, LPARAM);
	
public:
	void SetAmdEdtDoc(CAmindPDFDoc* pDoc) { m_pAmdEdtDoc = pDoc; }
	CAmindPDFDoc* GetAmdEdtDoc() { return m_pAmdEdtDoc; }
	void SetRightView(CAmdEdt_RightPanelView* pView);
	CAmdEdt_RightPanelView* GetRightView() { return m_pRightView; }

	CAmdEdt_PrintProvider* GetPrintProvider();
	void ResetPDPage(int iPage, IPDF_Page* pPDPage = NULL);
	void EmptyPDPages();
	void ReloadPages();
	void RefreshRenderData();
	void DeletePages(int iStart, int nCount);

	
	
	
	IPDF_FormFill* GetFormFill() { return m_pFormFill; }
	IPDF_FormFill* GetOrCreateFormFill();
	void ReleaseFormFill();
	void NotifyPageLoaded(IPDF_Page* pPage);
	void NotifyPageClosing(IPDF_Page* pPage);
	void DrawFormFields(IPDF_DIBitmap* pBmp);
	BOOL HandleFormMouseDown(CAmdEdt_PageViewImpl* pPageView, CPoint point, UINT nFlags);
	BOOL HandleFormMouseUp(CPoint point, UINT nFlags);
	void SetFormCursor(int nCursorType) { m_nFormCursorType = nCursorType; }
	
	void ShowFormDatePicker(CAmdEdt_PageViewImpl* pPageView, CPoint clientPt,
		const wchar_t* format, const wchar_t* value);
	void OnFormDatePicked(const SYSTEMTIME& st);

	void AddDragedImages(const CStringArray& arrImages);

	void DeleteAnnot(int iPage, IPDF_Annot* pAnnot);

	void OnCrossReading();
	void OnTransDoc();
	void TransDoc();
	void CancelTrasDoc() { m_bTransCanceled = TRUE; }
	void DoAiJob(int iType);

	CRect GetMainToolBarPos();
	




	BOOL IsMainToolBarVisible();

	











	CRect GetFindDlgRect();

	










	CRect GetMainToolBarContentRect();
	
public:
	int GetPageViewIndex(iAmdEdt_PageView* pView);
	int GetPageViewCount() { return m_arrPageViews.GetSize(); }
	void GetPageCTM(int iPage, IPDF_Matrix* pCTM, int nRoatate);
	CAmdEdt_PageViewImpl* GetPageView(int iPage);
	CAmdEdt_PageViewImpl* GetPageView(CPoint pt, BOOL bIncludMargin = FALSE);
	CAmdEdt_PageViewImpl* FindPageView(void* page_hander);
	void GetPageRect(iAmdEdt_PageView* pView, CRect& rect, BOOL bIncludMargin = FALSE);
	CRect GetVisibleRect(int iPage);
	PDSDK_FloatRect GetVisiblePDFRect(int iPage);
	int GetRotate() { return m_nRotate; }
	IPDF_Viewer* GetViewer() { return m_pViewer; }
	void SetScrolls();
	virtual CRect GetHScrollBarRect();
	virtual CRect GetVScrollBarRect();
	virtual CSize Scroll(int dx, int dy, BOOL bOnlyInRow);
	virtual void InvalidateView();
	virtual void InvalidateViewRect(int left, int top, int right, int bottom);
	virtual void InvalidateViewRgn(CRgn* pRgn);
	virtual void MovePage(CPoint ptDest, CPoint ptSrc);
	virtual int GetPageIndex(iAmdEdt_PageView* pPageView);
	virtual int GetPageCount();
	virtual BOOL TrackPopupMenu(UINT uiMenuResId, CPoint& ptClient);
	virtual BOOL TrackPopupMenu(CMenu* pSubMenu, CPoint& ptClient);
	virtual void View_ClientToScreen(CRect& rect);
	virtual void View_ClientToScreen(CPoint& point);
	virtual void View_ScreenToClient(CRect& rect);
	virtual void View_ScreenToClient(CPoint& point);
	virtual void SetClipBoardText(const CString& csText);
	virtual CDC* GetViewDC();
	virtual void ReleaseViewDC(CDC* pDC);
	virtual void SetViewContentChanged();
	virtual void SetPDFContentChanged();
	
	virtual void SetTextFormat(IPDF_Font* pFont, float font_size, int align,
	BOOL bItalic, BOOL bBold, BOOL bUnderline, BOOL bStrikeout, int nScript, COLORREF clrText,
		float char_space, float word_space, float line_space);
	virtual void ShowFormatPane(BOOL bShow, const CPoint& ptTop, const CPoint& ptBottom, const CPoint& ptStart, BOOL bAlwaysShow);
	virtual void EnableFormatBtn(UINT uCmdID, BOOL bEnable);
	virtual float GetZoomFactor();
	virtual CWnd* GetWnd() { return this; }
	virtual void DrawPopupDragingState(const CRect& rcOld, const CRect& rcCur, int line_width, COLORREF clr);
	virtual void ShowNavPanel(BOOL bShow);
	virtual void ShowRightPanel(BOOL bShow, int nType, iAmdEdt_PageView* pPageView, iAmdEdt_Tool* pTool);
	virtual BOOL RightPanelIsVisible(int nType);
	virtual void SetWindowFocus();
	virtual void SetDemoImgObj(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj, BOOL bReDraw);
	virtual void SetDemoAnnot(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, BOOL bReDraw);
	virtual void DoTranslate(iAmdEdt_PageView* pPageView, const CString& csSrc);
	virtual void ShowSelTextToolPane(const CPoint& pt, iAmdEdt_PageView* pPageView);
	virtual void HideSelTextToolPane();
	virtual void ShowTranslatePane(iAmdEdt_PageView* pPageView);
	virtual void HideTranslatePane();
	virtual void OnAddAnnot(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot);
	virtual void OnDelAnnot(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot);
	virtual void OnUpdateAnnotContent(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot);
	virtual void OnSetMainToolGroup(UINT iGroup);
	void RegisterMenuProcToMainTool();
	void EnsureStampPreview();
	virtual void RegisterPopbarToMainBtn(UINT uID, CWnd* pPopBar);
	
	void ScrollBarHorz(int nOldPosX, BOOL bScrollBar = TRUE);
	void ScrollBarVert(int nOldPosY, BOOL bOnlyInCurRow = FALSE, BOOL bScrollBar = TRUE);

	
	virtual void GotoPage(PDSDK_Dest* pDest) { GotoPage(*pDest); }
	void  AdjustLayoutData();
	void GotoPage(PDSDK_Dest Dest);
	void GotoPage(int page_index, BOOL bAdjustForFV = TRUE);
	void GotoPage(int page_index, float fLeft, float fTop);
	void GotoPage(int page_index, PDSDK_FloatRect* pEnusureVisRect);
	void ZoomTo(ZOOMMODE nZoomToMode, double dbScale, BOOL bZoomToSelArea = TRUE);
	void ZoomTo(ZOOMMODE nZoomToMode, double dbScalem, int nFitRcHeight, int nFitRcWidth);
	void ZoomIn(BOOL bScrol = FALSE, BOOL bZoomToSelArea = TRUE);
	void ZoomOut(BOOL bScrol = FALSE, BOOL bZoomToSelArea = TRUE);
	void GetTemplateZoomScaleArray(CArray<double, double>& array);
	double GetTemplatePageScale(CArray<double, double>& array, ZOOMMODE& zoommode, double dbOldScale, DWORD dwFlag);
	void DrawTextSelection(CDC* pDC, BOOL bSelOnly = FALSE);
	int GetZoomMode() {
		return m_pViewer->GetZoomMode();
	}

	void ShowCaret(iAmdEdt_PageView* pPageView, const PDSDK_FloatPoint &top, const PDSDK_FloatPoint &bottom);
	void HideCaret();
	int GetCurPageView() {
		return m_iCurPageView;
	}
	int GetLayoutShowMode(int& nFacingCount);
	void SetLayoutSHowMode(int nMode, int nFacingCount);
	void ChangeShowMode(int nMode, int nFacingCount);
	BOOL IsCoverPage();
	void SetCoverPage(BOOL bCover);
	void GetCurPageStates(int& iCurPage, float& zoom_factor, float& xStart, float& yStart, BOOL& bCoverPage);
	void GetPageStates(int iPgae, float& zoom_factor, float& xStart, float& yStart, BOOL& bCoverPage);
	void AddVisible(int iPage);
	void RemoveVisible(int iPage);
	int CountVisible();
	int GetVisible(int i);

	void ClearAllEnsureRect();

	void UpdateAnnotPopupContents();
	virtual CAmdEdt_AnnotPopupWnd* GetFocusedPopup() {
		return m_pFocusedPopup;
	}
	virtual void SetFocusedPopup(CAmdEdt_AnnotPopupWnd* pPopupWnd) {
		m_pFocusedPopup = pPopupWnd;
	}
	int AddBookmark(int iPage, const CString& csTitle, float x, float y, float z);
	void DoPageVisibleEvent();
	void DoPageOpenAction(int iPage);
	void ShowToolBarDisplayModeMenu(int x_screen, int y_screen);
	void ShowToolBarMenu_WM(int x_screen, int y_screen);
	void ShowToolBareMenu_BG(int x_screen, int y_screen);
	void ShowToolBarMenu_HF(int x_screen, int y_screen);
	void ShowToolBarMenu_BatesN(int x_screen, int y_screen);
	void ShowToolBarMenu_ToImages(int x_screen, int y_screen);
	void ShowToolBarMenu_CreatePDF(int x_screen, int y_screen);
	void ShowToolBarMenu_AI(int x_screen, int y_screen);

	











	void ShowToolBarMenu_AnnotDraw(int x_screen, int y_screen);
	void ShowToolBarMenu_FreeText(int x_screen, int y_screen);
	void ShowToolBarMenu_Measure(int x_screen, int y_screen);
	void ShowToolBarMenu_Media(int x_screen, int y_screen);
	void ShowToolBarMenu_Stamp(int x_screen, int y_screen);
	
	
	
	UINT ShowGroupMenuImpl(int x_screen, int y_screen, const void* pArr, int nItems,
	                       UINT uGroupCmdID, BOOL bAllDisabled);

	









	void SyncAnnotDrawBtnBmp();
	
public:
	virtual void OnDraw(CDC* pDC);  
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
protected:
	void CalcCurPageView();
	void DrawAnnots(CDC* pDC, IPDF_DIBitmap* pBmp);
	void Convert2Imgs(int nType);
	
	
protected:
	IPDF_Viewer* m_pViewer;
	CAmdEdt_PrintProvider* m_pPrintProvider;

	CAmdEdt_ScrollBar* m_pVScrollBar;
	CAmdEdt_ScrollBar* m_pHScrollBar;
protected:
	CMainToolbar* m_pMainToolBar;

	BOOL m_bShowEditFastToolPaneAlways;
	CPoint m_ptFormatPaneStart;
	int m_iCurFontSel;
	int m_iCurFontSizeSel;
	CMenu* m_pContextMenu;
	void _CalcMenuItemSize(LPMEASUREITEMSTRUCT lpMIS);

public:
	virtual ~CAmdEdt_PDFView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif
	void ShowViewContextMenu(UINT nFlags, CPoint point);
	void OnFloatBarPageNumOver(int iPage);
	void ShowReadBarOrPane(CWnd* pBar, BOOL bShow);
protected:
	CAmindPDFDoc* m_pAmdEdtDoc;
	CTypedPtrArray<CPtrArray, CAmdEdt_PageViewImpl*> m_arrPageViews;
	int m_nScrollStep_Y;
	int m_nSigMode;
	int m_nScrollStep_X;
	int m_nRotate;
	CRenderEventHandler* m_pRenderEventHandler;
	BOOL m_bCanRecord;
	BOOL m_bHasRenderData;
	BOOL m_bSigNoticePending;
	int m_iCurPageView;

	
	IPDF_FormFill* m_pFormFill;		
	IPDF_Page* m_pFormPage;			
	BOOL m_bFormEditing;			
	int m_nFormCursorType;			
	BOOL m_bDocHasFormFields;		
	BOOL m_bFormFieldsChecked;		

	
	IPDF_Page* m_pFormDatePage;
	PDSDK_FloatPoint m_ptFormDate;
	CString m_csFormDateFormat;

	
	CAmdEdt_Caret* m_pCaret;


	
	CPoint m_ptLBtnDown;
	CPoint m_ptOldMoving;
	BOOL m_bFirstMoving;
	IPDF_Annot* m_pCurMouseOverAnnot;
	CAmdEdt_AnnotPopupWnd* m_pFocusedPopup;
	CRect m_rcCurDragPopup;
	int m_nDragPopupLineWidth;
	COLORREF m_clrDragPopup;
	DWORD m_dwTickCount;

	CUIntArray m_arrVisPages;

	CAmdEdt_RightPanelView* m_pRightView;
	


	

	CAmdEdt_FloatBar* m_pFloatBar;
	CRect m_rcFloatBar;
	CAmdEdt_FloatPageNumPane* m_pNumPane;
	CFindTextDlg* m_pFindTextDlg;

	
	CWinThread* m_pTransDocThread;
	BOOL m_bTransCanceled;
	int m_iTransFailedStart;
	int m_nProgAngle;
	IPDF_PageDesigner* m_pDesigner;
	int m_nTransDocSession;
	
protected:
	BOOL CheckCommentPermission();
	BOOL CheckModifyPermission();
	BOOL CheckPagesPermission();
	BOOL CheckCopyTextPermission();

	
	afx_msg void OnShowNavCtrlPanel();
	afx_msg void OnShowBookmarkView();
	afx_msg void OnNavBarNail();
	afx_msg void OnNavBarClose();
	
	
	afx_msg void OnTranslateMode();
	afx_msg void OnSelectTextTool();
	afx_msg void OnMBtnCrossReading();
	afx_msg void OnMBtnTrancDoc();
	afx_msg void OnMBtnAI();
	
	
	afx_msg LRESULT OnFinishRendering(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnDoPageVisibleEvent(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnFinishTransDoc(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnFinishTransPage(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()
public:
	virtual void OnInitialUpdate();
	virtual BOOL OnScroll(UINT nScrollCode, UINT nPos, BOOL bDoScroll = TRUE);
	virtual BOOL OnDrop(COleDataObject* pDataObject, DROPEFFECT dropEffect, CPoint point);
	virtual DROPEFFECT OnDragOver(COleDataObject* pDataObject, DWORD dwKeyState, CPoint point);
	virtual void OnDragLeave();
	virtual DROPEFFECT OnDragEnter(COleDataObject* pDataObject, DWORD dwKeyState, CPoint point);
	virtual void OnActivateFrame(UINT nState, CFrameWnd* pDeactivateFrame);
	virtual void OnActivateView(BOOL bActivate, CView* pActivateView, CView* pDeactiveView);
	virtual void OnPrint(CDC* pDC, CPrintInfo* pInfo);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg LRESULT OnThemeChanged(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnShadowSync(WPARAM wParam, LPARAM lParam);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnClose();
	afx_msg void OnDestroy();
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnKeyUp(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMDIActivate(BOOL bActivate, CWnd* pActivateWnd, CWnd* pDeactivateWnd);
	afx_msg void OnMouseLeave();
	afx_msg void OnMouseHWheel(UINT nFlags, short zDelta, CPoint pt);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnContextMenu(CWnd* pWnd, CPoint point);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	
	
	afx_msg void OnHandTool();
	afx_msg void OnZoomOut();
	afx_msg void OnZoomIn();
	afx_msg void OnPrevPageView();
	afx_msg void OnNextPageView();
	afx_msg LRESULT OnGotoPageView(WPARAM wParam, LPARAM lParam);
	afx_msg void OnRotateLeft();
	afx_msg void OnRotateRight();
	afx_msg void OnActualSize();
	afx_msg void OnFitWidth();
	afx_msg void OnFitVisible();
	afx_msg void OnFitPage();
	afx_msg void OnFind();
	afx_msg void OnFindClose();
	afx_msg void OnUpdateHandTool(CCmdUI *pCmdUI);
	afx_msg void OnUpdateZoomOut(CCmdUI *pCmdUI);
	afx_msg void OnUpdateZoomIn(CCmdUI *pCmdUI);
		
	afx_msg void OnMBtnEditPara();
	afx_msg void OnMBtnAddText();
	afx_msg void OnMBtnAddImg();
	afx_msg void OnMBtnInsertRectLink();
	afx_msg void OnUpdateMBtnEditPara(CCmdUI *pCmdUI);
	afx_msg void OnUpdateMBtnAddText(CCmdUI *pCmdUI);
	afx_msg void OnUpdateMBtnAddImg(CCmdUI *pCmdUI);
	afx_msg void OnUpdateMBtnInsertRectLink(CCmdUI *pCmdUI);

	
	afx_msg void OnAddWatermark();
	afx_msg void OnUpdateWatermark();
	afx_msg void OnRemoveWatermark();
	afx_msg void OnAddBackground();
	afx_msg void OnUpdateBackground();
	afx_msg void OnRemoveBackground();
	afx_msg void OnAddHeaderFooter();
	afx_msg void OnUpdateHeaderFooter();
	afx_msg void OnRemoveHeaderFooter();
	afx_msg void OnAddBates();
	afx_msg void OnUpdateBates();
	afx_msg void OnRemoveBates();
	afx_msg void OnCropPages();

	
	
	
	
	afx_msg void OnMBtnAnnotDrawIcon();
	afx_msg void OnMBtnFreeTextIcon();
	afx_msg void OnMBtnMeasureIcon();

	
	afx_msg void OnInsertMovieAnnot();
	afx_msg void OnInsertSoundAnnot();
	BOOL InsertMediaAnnot(BOOL bAudio);

	afx_msg void OnTool_PencilAnnot();
	afx_msg void OnTool_EraserAnnot();
	afx_msg void OnTool_StickNoteAnnot();
	afx_msg void OnTool_LineAnnot();
	afx_msg void OnTool_RectAnnot();
	afx_msg void OnTool_EllipseAnnot();
	afx_msg void OnTool_PolygonAnnot();
	afx_msg void OnTool_PolylineAnnot();
	
	afx_msg void OnTool_TextBoxAnnot();
	afx_msg void OnUpdateTextBoxAnnot(CCmdUI *pCmdUI);
	afx_msg void OnTool_TypeWriterAnnot();
	afx_msg void OnUpdateTypeWriterAnnot(CCmdUI *pCmdUI);
	afx_msg void OnTool_StampAnnot();
	afx_msg void OnUpdateStampAnnot(CCmdUI *pCmdUI);
	afx_msg void OnTool_CalloutAnnot();
	afx_msg void OnUpdateCalloutAnnot(CCmdUI *pCmdUI);
	afx_msg void OnTool_DistanceAnnot();
	afx_msg void OnUpdateDistanceAnnot(CCmdUI *pCmdUI);
	afx_msg void OnTool_PerimeterAnnot();
	afx_msg void OnUpdatePerimeterAnnot(CCmdUI *pCmdUI);
	afx_msg void OnTool_AreaAnnot();
	afx_msg void OnUpdateAreaAnnot(CCmdUI *pCmdUI);
	afx_msg void OnTool_HilightAnnot();
	afx_msg void OnTool_UnderlineAnnot();
	afx_msg void OnTool_SquigglyAnnot();
	afx_msg void OnTool_StrikeoutAnnot();
	afx_msg void OnTool_CaretAnnot();
	afx_msg void OnUpdatePencilAnnot(CCmdUI *pCmdUI);
	afx_msg void OnUpdateStickNoteAnnot(CCmdUI *pCmdUI);
	afx_msg void OnUpdateLineAnnot(CCmdUI *pCmdUI);
	afx_msg void OnUpdateRectAnnot(CCmdUI *pCmdUI);
	afx_msg void OnUpdateEllipseAnnot(CCmdUI *pCmdUI);
	afx_msg void OnUpdatePolygonAnnot(CCmdUI *pCmdUI);
	afx_msg void OnUpdatePolylineAnnot(CCmdUI *pCmdUI);
	afx_msg void OnUpdateHilightAnnot(CCmdUI *pCmdUI);
	afx_msg void OnUpdateUnderlineAnnot(CCmdUI *pCmdUI);
	afx_msg void OnUpdateSquigglyAnnot(CCmdUI *pCmdUI);
	afx_msg void OnUpdateStrikeoutAnnot(CCmdUI *pCmdUI);
	afx_msg void OnUpdateEraserAnnot(CCmdUI *pCmdUI);
	
	
	
	
	
	afx_msg void OnUpdateAnnotDrawTool(CCmdUI *pCmdUI);
	
	afx_msg void OnUpdateFreeTextGroup(CCmdUI *pCmdUI);
	afx_msg void OnUpdateMeasureGroup(CCmdUI *pCmdUI);
	afx_msg void OnUpdateMainTools(CCmdUI *pCmdUI);
	afx_msg BOOL OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message);
	afx_msg void OnEditCopy();
	afx_msg void OnUpdateEditCopy(CCmdUI *pCmdUI);
	afx_msg void OnEditCut();
	afx_msg void OnUpdateEditCut(CCmdUI *pCmdUI);
	afx_msg void OnEditFind();
	afx_msg void OnEditPaste();
	afx_msg void OnEditRedo();
	afx_msg void OnUpdateEditRedo(CCmdUI *pCmdUI);
	afx_msg void OnEditReplace();
	afx_msg void OnUpdateEditReplace(CCmdUI *pCmdUI);
	afx_msg void OnEditSelectAll();
	afx_msg void OnUpdateEditSelectAll(CCmdUI *pCmdUI);
	afx_msg void OnEditUndo();
	afx_msg void OnUpdateEditUndo(CCmdUI *pCmdUI);
	afx_msg void OnFileClose();
	afx_msg void OnFileEmail();
	afx_msg void OnFilePrint();
	afx_msg void OnUpdateFilePrint(CCmdUI *pCmdUI);
	afx_msg void OnFileSave();
	afx_msg void OnUpdateFileSave(CCmdUI *pCmdUI);
	afx_msg void OnFileSaveAs();
	afx_msg void OnUpdateFileSaveAs(CCmdUI *pCmdUI);
	afx_msg void OnSelecttextAddbookmaek();
	afx_msg void OnUpdateSelecttextAddbookmaek(CCmdUI *pCmdUI);
	afx_msg void OnSelecttextCaret();
	afx_msg void OnUpdateSelecttextCaret(CCmdUI *pCmdUI);
	afx_msg void OnSelecttextHilight();
	afx_msg void OnUpdateSelecttextHilight(CCmdUI *pCmdUI);
	afx_msg void OnSelecttextNote();
	afx_msg void OnSelecttextSquiggly();
	afx_msg void OnUpdateSelecttextSquiggly(CCmdUI *pCmdUI);
	afx_msg void OnUpdateSelecttextNote(CCmdUI *pCmdUI);
	afx_msg void OnSelecttextStrikeout();
	afx_msg void OnUpdateSelecttextStrikeout(CCmdUI *pCmdUI);
	afx_msg void OnSelecttextUnderline();
	afx_msg void OnUpdateSelecttextUnderline(CCmdUI *pCmdUI);

	afx_msg void OnChar(UINT nChar, UINT nRepCnt, UINT nFlags);

	
	public:
		afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
		afx_msg void OnPDF2Word();
		afx_msg void OnPDF2Excel();
		afx_msg void OnPDF2PPT();
		afx_msg void OnPDF2Png();
		afx_msg void OnPDF2Jpeg();
		afx_msg void OnPDF2Bmp();
		afx_msg void OnPDF2Tiff();
		afx_msg void OnPDF2Gif();
		afx_msg void OnPassword();
		afx_msg void OnRemovePwd();
		afx_msg void OnPlaceSign();
		afx_msg void OnUpdatePlaceSign(CCmdUI *pCmdUI);
		afx_msg void OnRedactMark();
		afx_msg void OnRedactMenuPage();
		afx_msg void OnRedactMenuApply();
		afx_msg void OnRedactMenuSearch();
		afx_msg void OnRedactMenuAppearance();
		afx_msg void OnRedactMenuToggle();
		afx_msg void OnDigitalSignPlace();
		afx_msg void OnDigitalSignSignDoc();
		afx_msg void OnDigitalSignCertifyVisible();
		afx_msg void OnDigitalSignCertifyInvisible();
		afx_msg void OnDigitalSignValidate();
		afx_msg void OnDigitalSignIds();
		afx_msg void OnDigitalSignPanel();
		afx_msg void OnDigitalSignPrefs();
		afx_msg void OnOCR();
		afx_msg void OnDoubleLayerPdf();
		afx_msg void OnCompressPDF();
	afx_msg void OnToolCompare();
		afx_msg void OnCombinFiles();
		afx_msg void OnCreatePDF();
		afx_msg void OnCreateBlankDoc();
		afx_msg void OnCreateFromFile();
public:
	void OnSignaturePlaced(iAmdEdt_PageView* pPageView, const CRect& rcView);
	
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
	afx_msg void OnDrawItem(int nIDCtl, LPDRAWITEMSTRUCT lpDrawItemStruct);
	afx_msg void OnMeasureItem(int nIDCtl, LPMEASUREITEMSTRUCT lpMeasureItemStruct);
	afx_msg void OnInitMenuPopup(CMenu* pPopupMenu, UINT nIndex, BOOL bSysMenu);
	afx_msg LRESULT OnMenuPopupCreated(WPARAM wParam, LPARAM lParam);
	afx_msg void OnTabmenuProperties();
	






};

#ifndef _DEBUG  
inline CAmindPDFDoc* CAmdEdt_PDFView::GetDocument() const
{
	return reinterpret_cast<CAmindPDFDoc*>(m_pDocument);
}
#endif


class CRenderEventHandler : public IViewer_RenderCallbacks
{
public:
	CRenderEventHandler(CAmdEdt_PDFView* pView) { m_pView = pView; }
	~CRenderEventHandler() {}
	CAmdEdt_PDFView* m_pView;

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













BOOL AmdAnnotSubMenuInfo(UINT uCmd, CString& csLabel, int* pnIcon);
