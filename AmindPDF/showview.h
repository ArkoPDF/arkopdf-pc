#pragma once

#include "internalSDK/iAmdEdt_PageView.h"


class CAmdEdt_PDFView;
class CAmdEdt_NavPanelView;
class CAmdEdt_RightPanelView;
class CAmdEdt_AiChatView;
class CAmindPDFDoc;
class CAmdEdt_ShowView : public CView
{
	DECLARE_DYNCREATE(CAmdEdt_ShowView)
public:
	CAmdEdt_ShowView();
	virtual ~CAmdEdt_ShowView();
	void SetAmdEdtDoc(CAmindPDFDoc* pDoc) { m_pAmdEdtDoc = pDoc; }
	CAmindPDFDoc* GetAmdEdtDoc() { return m_pAmdEdtDoc; }
	CAmdEdt_PDFView* GetPDFView() { return m_pPDFView; }
	CAmdEdt_NavPanelView* GetNavPanelView() { return m_pNavView; }
	BOOL IsNavPanelRendering();
	BOOL IsNavPanelExpand();
	void ShowNavPanel(BOOL bShow);
	void ShowRightPanel(BOOL bShow, int nType, iAmdEdt_PageView* pPageView, iAmdEdt_Tool* pTool);
	BOOL RightPanelIsVisible(int nType);

	
	
	
	
	
	
	
	
	void ApplyAiPanelFromConfig();

	
	int CalcRightPanelWidth() const;
	
	CAmdEdt_AiChatView* GetAiView();
	virtual void SetDemoImgObj(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj, BOOL bReDraw);
	void SetDemoAnnot(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, BOOL bReDraw);
	void UpdateFormatUI(IPDF_Font* pFont, float font_size, int align,
	BOOL bItalic, BOOL bBold, BOOL bUnderline, BOOL bStrikeout, int nScript, COLORREF clrText,
		float char_space, float word_space, float line_space);

	void AddPlaceSign(const CString& csSign, BOOL bSetSel = FALSE);
	void DoTranslate(iAmdEdt_PageView* pPageView, const CString& csSrc);
	


	void OnAddAnnot(int iPage, IPDF_Annot* pAnnot);
	void OnDelAnnot(int iPage, IPDF_Annot* pAnnot);
	void OnUpdateAnnotContent(int iPage, IPDF_Annot* pAnnot);
public:
	virtual void OnInitialUpdate();
	virtual void OnDraw(CDC* pDC);  
	void ReOpenPDF();
	int AddBookmark(int iPage, const CString& csTitle, float x, float y, float z);
	void LayoutViews();

protected:
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnClose();
	afx_msg void OnDestroy();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg LRESULT OnCloseRightTransPane(WPARAM wParam, LPARAM lParam);
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	afx_msg void OnActivate(UINT nState, CWnd* pWndOther, BOOL bMinimized);
	DECLARE_MESSAGE_MAP()
	virtual void OnActivateView(BOOL bActivate, CView* pActivateView, CView* pDeactiveView);
	
protected:
	
	CAmindPDFDoc* m_pAmdEdtDoc;
	CAmdEdt_PDFView* m_pPDFView;
	CAmdEdt_NavPanelView* m_pNavView;
	CAmdEdt_RightPanelView* m_pRightView;

};

