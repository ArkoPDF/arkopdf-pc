



#pragma once
#include "internalSDK/iAmdEdt_PageView.h"

class CAmdEdt_ShowView;
class CAmdEdt_PDFView;
class CAmdEdt_NavPageThumbnView;
class IPDF_PageDesigner;
class CAmindPDFDoc;
class CAmindPDFView : public CView
{
protected: 
	CAmindPDFView() noexcept;
	DECLARE_DYNCREATE(CAmindPDFView)
BOOL CheckCommentPermission();
BOOL CheckModifyPermission();
BOOL CheckPagesPermission();
BOOL CheckCopyTextPermission();


public:
	CAmindPDFDoc* GetDocument() const;
	CAmdEdt_PDFView* GetPDFView();
	void ReOpenPDF();   
	CAmdEdt_ShowView* GetShowView() { return m_pShowView; }
	CAmdEdt_NavPageThumbnView* GetPagesView() { return m_pNavView; }

	void ShowPagesView();
	void ShowShowView();
	void AddDragedImages(const CStringArray& arrImages);
BOOL IsNavPanelShowing();

public:
	void ShowFullScreen();
	void ExitFullScreen();

public:
	virtual ~CAmindPDFView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);

	void Convert2Imgs(int nType);

protected:
	void CreatePagesView();
	
	afx_msg void OnContextMenu(CWnd* pWnd, CPoint point);

	
	afx_msg void OnTranslateMode();
	afx_msg void OnSelectTextTool();
	afx_msg void OnHandTool();
	afx_msg void OnPrevPageView();
	afx_msg void OnNextPageView();
	afx_msg LRESULT OnGotoPageView(WPARAM wParam, LPARAM lParam);
	afx_msg void OnZoomIn();
	afx_msg void OnZoomOut();
	afx_msg void OnActualSize();
	afx_msg void OnFitWidth();
	afx_msg void OnFitVisible();
	afx_msg void OnFitPage();

	afx_msg void OnReadMode();
	afx_msg void OnEditPages();
	afx_msg void OnEditEdit();
	afx_msg void OnEditAnnots();
	afx_msg void OnEditConvert();
	afx_msg void OnEditSign();
	afx_msg void OnEditProtect();
	afx_msg void OnEditTools();
	afx_msg void OnPagesInsert();
	afx_msg void OnPagesInsertBlank();
	afx_msg void OnPagesExtract();
	afx_msg void OnPagesReplace();
	afx_msg void OnPagesSplit();
	afx_msg void OnPagesDelete();
	afx_msg void OnPagesRotateLeft();
	afx_msg void OnPagesRoateRight();
	afx_msg void OnShowNavCtrlPanel();
	afx_msg void OnUpdateNavCtrlPanel(CCmdUI* pCmdUI);

	DECLARE_MESSAGE_MAP()
public:
	virtual void OnInitialUpdate();
	virtual void OnDraw(CDC* pDC);
	virtual BOOL OnScroll(UINT nScrollCode, UINT nPos, BOOL bDoScroll = TRUE);
	virtual BOOL OnDrop(COleDataObject* pDataObject, DROPEFFECT dropEffect, CPoint point);
	virtual DROPEFFECT OnDragOver(COleDataObject* pDataObject, DWORD dwKeyState, CPoint point);
	virtual void OnDragLeave();
	virtual DROPEFFECT OnDragEnter(COleDataObject* pDataObject, DWORD dwKeyState, CPoint point);
	virtual void OnActivateFrame(UINT nState, CFrameWnd* pDeactivateFrame);
	virtual void OnActivateView(BOOL bActivate, CView* pActivateView, CView* pDeactiveView);
	virtual void OnPrint(CDC* pDC, CPrintInfo* pInfo);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnClose();
	afx_msg void OnDestroy();
	
	afx_msg void OnSize(UINT nType, int cx, int cy);

	
	afx_msg void OnMBtnEditPara();
	afx_msg void OnMBtnAddText();
	afx_msg void OnMBtnAddImg();
	afx_msg void OnMBtnInsertRectLink();
	afx_msg void OnTool_PencilAnnot();
	afx_msg void OnTool_EraserAnnot();
	afx_msg void OnTool_StickNoteAnnot();
	afx_msg void OnTool_LineAnnot();
	afx_msg void OnTool_RectAnnot();
	afx_msg void OnTool_EllipseAnnot();
	afx_msg void OnTool_PolygonAnnot();
	afx_msg void OnTool_PolylineAnnot();
	afx_msg void OnTool_HilightAnnot();
	afx_msg void OnTool_UnderlineAnnot();
	afx_msg void OnTool_SquigglyAnnot();
	afx_msg void OnTool_StrikeoutAnnot();
	afx_msg void OnTool_CaretAnnot();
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
	afx_msg void OnFileSaveAs();
	afx_msg void OnUpdateFileSave(CCmdUI *pCmdUI);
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
	afx_msg void OnFind();
	afx_msg void OnFindClose();
	afx_msg void OnOCR();
	afx_msg void OnDoubleLayerPdf();
	afx_msg void OnCompressPDF();
	afx_msg void OnToolCompare();
	afx_msg void OnCombinFiles();
	afx_msg void OnCreatePDF();
	afx_msg void OnPDF2Word();
	afx_msg void OnPDF2Excel();
	afx_msg void OnPDF2PPT();
	afx_msg void OnPDF2Text();

	afx_msg void OnPDF2Png();
	afx_msg void OnPDF2Jpeg();
	afx_msg void OnPDF2Bmp();
	afx_msg void OnPDF2Tiff();
	afx_msg void OnPDF2Gif();
	afx_msg void OnPassword();
	afx_msg void OnRemovePwd();
	afx_msg void OnUpdateRemovePwd(CCmdUI *pCmdUI);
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
	afx_msg void OnCreateBlankDoc();
	afx_msg void OnCreateFromFile();

	afx_msg void OnFileProperties();
	afx_msg void OnFeedback();
	afx_msg void OnSupport();
	afx_msg void OnUerGuid();
	afx_msg void OnAbout();
	

protected:
	CAmdEdt_ShowView* m_pShowView;
	CAmdEdt_NavPageThumbnView* m_pNavView;

public:
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
};

#ifndef _DEBUG  
inline CAmindPDFDoc* CAmindPDFView::GetDocument() const
   { return reinterpret_cast<CAmindPDFDoc*>(m_pDocument); }
#endif

