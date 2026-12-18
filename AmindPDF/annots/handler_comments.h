#pragma once
#include "../internalSDK/iAmdEdt_Handlers.h"
#include "handler_baseannot.h"
#include "../floatwnd/freetext_panes.h"
struct _CUR_MOVING_ANNOT_RECT;
class CAnnotContextPane;
class CAmdEdt_CommentsHandler : public iAmdEdt_AnnotHandler, public iAmdEdt_SelectionHandler
{
public:
	CAmdEdt_CommentsHandler(iAmdEdt_App* pApp);
	virtual ~CAmdEdt_CommentsHandler();

	
	virtual int	GetAnnotType();
	virtual CStringA GetName();
	virtual BOOL CanAnswer(IPDF_Annot* pAnnot);
	virtual void RemoveAnnot(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot);
	virtual void Annot_OnDraw(IPDF_Annot* pAnnot, iAmdEdt_PageView* pPageView, CDC* pDC);
	
	virtual void DrawAnnotSelection(IPDF_Annot* pAnnot, iAmdEdt_PageView* pPageView, CDC* pDC);
	virtual BOOL GetMovingType(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, const CPoint& point, int& nMovingType);
	virtual BOOL IsPointInAnnot(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, const CPoint& point);
	virtual void SetAnnotBorderColor(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, unsigned int  clr);
	virtual void SetAnnotFillColor(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, unsigned int clrFill);


	
	virtual BOOL Annot_OnLButtonDown(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, const CPoint& point);
	virtual BOOL Annot_OnLButtonUp(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, const CPoint& point);
	virtual BOOL Annot_OnLButtonDblClk(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, const CPoint& point);
	virtual BOOL Annot_OnMouseMove(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, const CPoint& point);
	virtual BOOL Annot_OnMouseWheel(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, short zDelta, const CPoint& point);
	virtual BOOL Annot_OnRButtonDown(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, const CPoint& point);
	virtual BOOL Annot_OnRButtonUp(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, const CPoint& point);
	virtual BOOL Annot_OnRButtonDblClk(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, const CPoint& point);

	virtual void Annot_OnMoving(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, int nMovingType, const CPoint& ptOrigin, const CPoint& ptOld,
		const CPoint& ptNew, BOOL bFirst);
	virtual void Annot_OnMoved(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, int nMovingType, const CPoint& ptOrigin, const CPoint& ptNew);
	virtual void Annot_CancelMoving(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, int nMovingType, const CPoint& ptOrigin, const CPoint& ptNew);
	virtual BOOL Annot_OnResizing(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, const CRect& rcOld, const CRect& rcNew, BOOL bFirst);
	virtual void CloseContextPane();
	virtual void SetSelection(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, BOOL bShowPane);
	
	virtual CStringA	GetSelectionType();
	virtual	void* RemoveSelection(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData, void * RemData);
	virtual	void* AddSelection(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData, void * AddmData);
	virtual BOOL Selection_KeyDown(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData, UINT nKeyCode, UINT nFlags);
	virtual BOOL Selection_KeyUp(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData, UINT nKeyCode, UINT nFlags);
	virtual BOOL Selection_KeyChar(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData, UINT nChar, UINT nFlags);

	virtual BOOL CanDelete(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData);
	virtual	void DoDelete(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData);
	virtual BOOL CanCopy(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData);
	virtual void DoCopy(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData);
	virtual BOOL CanCut(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData);
	virtual void DoCut(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData);
	virtual BOOL CanPaste(iAmdEdt_Document* pDocument);
	virtual void DoPaste(iAmdEdt_Document* pDocument);

	
	void ShowAnnotContextPane(IPDF_Annot* pAnnot, iAmdEdt_PageView* pPageView, const CPoint& point);
	void HideAnnotContextPane();
	
	virtual void OnAnnotRemoved(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot);
protected:
	iAmdEdt_App* m_pApp;
	CRect m_rcCurAnnotOrg;
BOOL m_bLBtnDown;
	CPoint m_ptLBtnDown;
	CPoint m_ptOld;

	int m_nAnnotType;
	CAmdEdt_BaseAnnotSelectionHandler m_BaseSelHandler;
	CAnnotContextPane* m_pAnnotContextPane;
};

class CAmdEdt_HighlightHandler : public CAmdEdt_CommentsHandler 
{
public:
	CAmdEdt_HighlightHandler(iAmdEdt_App* pApp);
	virtual ~CAmdEdt_HighlightHandler(){}
};
class CAmdEdt_UnderlineHandler : public CAmdEdt_CommentsHandler 
{
public:
	CAmdEdt_UnderlineHandler(iAmdEdt_App* pApp);
	virtual ~CAmdEdt_UnderlineHandler() {}
};
class CAmdEdt_SquigglyHandler : public CAmdEdt_CommentsHandler 
{
public:
	CAmdEdt_SquigglyHandler(iAmdEdt_App* pApp);
	virtual ~CAmdEdt_SquigglyHandler() {}
};
class CAmdEdt_StrikeoutHandler : public CAmdEdt_CommentsHandler 
{
public:
	CAmdEdt_StrikeoutHandler(iAmdEdt_App* pApp);
	virtual ~CAmdEdt_StrikeoutHandler() {}
};
class CAmdEdt_CaretHandler : public CAmdEdt_CommentsHandler 
{
public:
	CAmdEdt_CaretHandler(iAmdEdt_App* pApp);
	virtual ~CAmdEdt_CaretHandler() {}
};



class CAmdEdt_FreeTextAnnotHandler : public CAmdEdt_CommentsHandler
{
public:
	CAmdEdt_FreeTextAnnotHandler(iAmdEdt_App* pApp);
	virtual ~CAmdEdt_FreeTextAnnotHandler() {}
	
	virtual void DrawAnnotSelection(IPDF_Annot* pAnnot, iAmdEdt_PageView* pPageView, CDC* pDC);
	
	virtual void Annot_OnDraw(IPDF_Annot* pAnnot, iAmdEdt_PageView* pPageView, CDC* pDC);
	virtual BOOL Annot_OnMouseMove(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, const CPoint& point);
	virtual BOOL Annot_OnLButtonDblClk(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, const CPoint& point);
	virtual BOOL GetMovingType(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, const CPoint& point, int& nMovingType);
	virtual void Annot_OnMoving(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, int nMovingType, const CPoint& ptOrigin, const CPoint& ptOld,
		const CPoint& ptNew, BOOL bFirst);
	
	virtual void Annot_OnMoved(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, int nMovingType, const CPoint& ptOrigin, const CPoint& ptNew);
	virtual void Annot_CancelMoving(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, int nMovingType, const CPoint& ptOrigin, const CPoint& ptNew);
	virtual BOOL Annot_OnLButtonUp(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, const CPoint& point);
	virtual void Annot_OnMouseEnter(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot);
	virtual void Annot_OnMouseExit(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot);
	virtual BOOL Annot_OnLButtonDown(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, const CPoint& point);
	virtual void OnAnnotRemoved(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot);
	
	virtual void CloseContextPane();
	void ShowFreeTextBar(IPDF_Annot* pAnnot, iAmdEdt_PageView* pPageView);
	void RefreshFreeTextBar(IPDF_Annot* pAnnot, iAmdEdt_PageView* pPageView);
	void HideFreeTextBar();
	
	
	
	void OnDocumentClosed(iAmdEdt_Document* pDoc);
	void ApplyFreeTextChange(IPDF_Annot* pAnnot, iAmdEdt_PageView* pPageView, const AmdFreeTextChange& ch);
	void DuplicateFreeText(IPDF_Annot* pAnnot, iAmdEdt_PageView* pPageView);
	void DeleteFreeText(IPDF_Annot* pAnnot, iAmdEdt_PageView* pPageView);
	CFreeTextFormatBar* GetFreeTextBar() { return m_pFreeTextBar; }
protected:
	CFreeTextFormatBar*	m_pFreeTextBar;
	
	void CaptureDragBefore(IPDF_Annot* pAnnot, iAmdEdt_PageView* pPageView);
	void ClearDragBefore();
	IPDF_Annot*		m_pHoverAnnot;		
	IPDF_Annot*		m_pDragAnnot;		
	BOOL			m_bDragPending;		
	float			m_fDragL, m_fDragB, m_fDragR, m_fDragT;	
	BOOL			m_bDragHasCallout;
	float			m_fDragCLx, m_fDragCLy;	
};