#pragma once
#include "../internalSDK/iAmdEdt_Handlers.h"
#include "handler_baseannot.h"
struct _CUR_MOVING_ANNOT_RECT;
class CAnnotContextPane;
class CAmdEdt_RectAnnotHandler : public iAmdEdt_AnnotHandler, public iAmdEdt_SelectionHandler
{
public:
	CAmdEdt_RectAnnotHandler(iAmdEdt_App* pApp);
	virtual ~CAmdEdt_RectAnnotHandler();

	
	virtual int	GetAnnotType();
	virtual CStringA GetName();
	virtual BOOL CanAnswer(IPDF_Annot* pAnnot);
	virtual BOOL ShowContentTip() { return TRUE; }
	virtual void RemoveAnnot(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot);
	virtual void Annot_OnDraw(IPDF_Annot* pAnnot, iAmdEdt_PageView* pPageView, CDC* pDC);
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
	void CloseContextPane();
	void HideAnnotContextPane();
protected:
	
	virtual void AdjustResizeRect(const CRect& rcOld, CRect& rcCur) {}
	iAmdEdt_App* m_pApp;
	CRect m_rcCurAnnotOrg;
BOOL m_bLBtnDown;
	CPoint m_ptLBtnDown;
	CPoint m_ptOld;
	CAmdEdt_BaseAnnotSelectionHandler m_BaseSelHandler;
	CAnnotContextPane* m_pAnnotContextPane;

	CTypedPtrArray<CPtrArray, _CUR_MOVING_ANNOT_RECT*> m_arrCurMovingAnnots;
	void AddCurMovingAnnot(const _CUR_MOVING_ANNOT_RECT& info);
	void CleareCurMovingAnnot();
};




class CAmdEdt_StampAnnotHandler : public CAmdEdt_RectAnnotHandler
{
public:
	CAmdEdt_StampAnnotHandler(iAmdEdt_App* pApp) : CAmdEdt_RectAnnotHandler(pApp) {}
	virtual ~CAmdEdt_StampAnnotHandler() {}
	
	virtual BOOL ShowContentTip() { return FALSE; }
	virtual int GetAnnotType();
	virtual BOOL CanAnswer(IPDF_Annot* pAnnot);
	
	virtual void AdjustResizeRect(const CRect& rcOld, CRect& rcCur);
};
