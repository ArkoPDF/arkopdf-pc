#pragma once

#include "internalSDK/iAmdEdt_PageView.h"
class CAmindPDFView;
class CAmdEdt_AnnotPopupWnd;
class CAnnotPopTip;
class CAmdEdt_PDFView;

class CAmdEdt_PageViewImpl : public iAmdEdt_PageView
{
public:
	CAmdEdt_PageViewImpl(iAmdEdt_Document* pDoc);
	~CAmdEdt_PageViewImpl();

	void SetShowView(CAmdEdt_PDFView* pView);
	virtual BOOL IsVisible() { return m_bVisible; }
	virtual DWORD GetModifyFlags() {
		return m_dwModifyFlag;
	}
	virtual int GetPageViewIndex();
	virtual void SetModifyFlags(DWORD dwFlag) { m_dwModifyFlag = dwFlag; }
	void SetVisible(BOOL bVisible) { m_bVisible = bVisible; }
	void SetPDPage(IPDF_Page* pPage) { m_pPDPage = pPage; }
	
	virtual IPDF_Page* GetPDPage();
	virtual void GetCTM(IPDF_Matrix* pCTM);
	virtual iAmdEdt_Document* GetDocument();
	virtual void GetSize(float& width, float& height);
	virtual void GetVisibleRect(CRect& rcVisible);
	virtual void GetPageRect(CRect& rcPage, BOOL bIncludeMargin);
	virtual void ViewToPDF(const CPoint& point, PDSDK_FloatPoint& pdf_point);
	virtual void PDFToView(const PDSDK_FloatPoint& pdf_point, CPoint& point);
	virtual void ViewToPDF(const CRect& rect, PDSDK_FloatRect& pdf_rect);
	virtual void PDFToView(const PDSDK_FloatRect& pdf_rect, CRect& rect);
	virtual void ShowCaret(const PDSDK_FloatPoint &top, const PDSDK_FloatPoint &bottom);
	virtual void HideCaret();
	virtual IPDF_PageText* GetPageText();
	virtual void SetSelText(int iStart, int iEnd, BOOL bHilightNow = TRUE);
	virtual void GetSelText(int& iStart, int& iEnd);
	virtual void SetCaretRange(const PDSDK_FloatPoint& top, const PDSDK_FloatPoint& bottom, BOOL visible);
	virtual void OnPageContentChanged();
	virtual void ReLoadPageText();
	virtual iAmdEdt_PageContainView* GetContainView();
	
	virtual IPDF_AnnotList* GetAnnotList();
	virtual BOOL IsAnnotSelected(IPDF_Annot* pAnnot);
	void LoadAnnots();
	void DisplayAnnots(CDC* pDC, int showwidget);
	void SetAnnotListEmpty();

	virtual int GetCurDraggingType() { return m_nDragType; }
	virtual void SetCurDraggingType(int nType) { m_nDragType = nType; }
	
	virtual IPDF_LogicalStructAnalyser* GetLogicalStructAnalyser();
	void DoContentStructAnalys();

	
	virtual void ShowPopupWnd(IPDF_Annot* pAnnot, CPoint point, BOOL bShow);
	virtual void ShowPopupRope(IPDF_Annot* pAnnot, BOOL bShow);
	virtual void ClosePopup();
	virtual void UpdatePopupColor(IPDF_Annot* pAnnot);
	virtual void ShowContentAsTip(IPDF_Annot* pAnnot, CPoint point);
	virtual void ClosePopupTip(IPDF_Annot* pAnnot);
	void RePositionPopups();
	void UpdateAnnotPopupContents();
	
	
	void DrawTextSelection(CDC* pDC);
	virtual BOOL GetTextSelRgn(CRgn& lastSelRgn, CRgn& curSelRgn);

	
	void GetSelText(CString& csText);

	
	virtual BOOL IsPageObjSelected(IPDF_PageObject* pPageObj);
	
	virtual IPDF_PageObject* GetCurMouseOveringObj() {
		return m_pCurMouseOveringObj;
	}
	virtual void SetCurMouseOveringObj(IPDF_PageObject* pPageObj) {
		m_pCurMouseOveringObj = pPageObj;
	}

	virtual void AddSelectedContent(iAmdEdt_ContentSelectionNode* pNode);
	virtual int GetSelectedContentCount();
	virtual iAmdEdt_ContentSelectionNode* GetSelectedContent(int iCon);
	virtual int RemoveSelectedContent(int nType, void* data);
	virtual void ClearSelectedContent();
	virtual BOOL IsSelectedContent(int nType, void* data);
	virtual int GenerateObjID();
	virtual int AddBookmark(const CString& csTitle, float x, float y, float z);
	void SetEnsureRect(const PDSDK_FloatRect& rcPDF) { m_rcEnsure = rcPDF; }
	void GetEnuserRect(PDSDK_FloatRect& rcEnsure) { rcEnsure = m_rcEnsure; }
public:
	void InsertTrailMark();
	BOOL RemoveTrailMark();
	void SetShowBlank(BOOL bShowBlank) {
		m_bShowBlank = bShowBlank;
	}
	BOOL NeedShowBlank() {
		return m_bShowBlank;
	}
protected:
	BOOL m_bRemovedTrailMark;
	BOOL m_bShowBlank;
public:
	void* GetObjectAtPoint(const CPoint& point, CStringA& csType);
protected:
	void Clear();
protected:
	iAmdEdt_Document* m_pDocument;
	CAmdEdt_PDFView* m_pView;
	IPDF_Page* m_pPDPage;
	BOOL m_bVisible;
	IPDF_LogicalStructAnalyser* m_pAnalyser;
	IPDF_PageText* m_pPageText;

	int m_iSelStart;
	int m_iSelEnd;
	int m_iLastSelStart;
	int m_iLastSelEnd;

	DWORD m_dwModifyFlag;

	
	IPDF_AnnotList* m_pAnnotList;

	CAmdEdt_AnnotPopupWnd* m_pAnnotPopupWnd;
	CAnnotPopTip* m_pAnnotPopTip;
	int m_nDragType;

	
	IPDF_PageObject* m_pCurMouseOveringObj;

	
	PDSDK_FloatRect m_rcEnsure; 

	CTypedPtrArray<CPtrArray, iAmdEdt_ContentSelectionNode*> m_lsSelections;
};