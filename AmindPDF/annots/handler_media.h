#pragma once

#include "handler_rectangle.h"








class CAmdEdt_MediaAnnotHandler : public CAmdEdt_RectAnnotHandler
{
public:
	CAmdEdt_MediaAnnotHandler(iAmdEdt_App* pApp);
	virtual ~CAmdEdt_MediaAnnotHandler();

	virtual int		GetAnnotType();
	virtual CStringA GetName();
	virtual BOOL	CanAnswer(IPDF_Annot* pAnnot);
	virtual BOOL	ShowContentTip() { return FALSE; }

	virtual BOOL Annot_OnLButtonDown(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot,
	                                 UINT nFlags, const CPoint& point);
	virtual BOOL Annot_OnLButtonUp(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot,
	                               UINT nFlags, const CPoint& point);
	virtual BOOL Annot_OnLButtonDblClk(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot,
	                                   UINT nFlags, const CPoint& point);
	virtual void OnAnnotRemoved(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot);

	virtual BOOL CanCopy(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData) { return FALSE; }
	virtual BOOL CanCut(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData) { return FALSE; }

protected:
	void PlayAnnot(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot);
};
