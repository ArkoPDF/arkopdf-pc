#pragma once

#include "../internalSDK/iAmdEdt_Handlers.h"

class iAmdEdt_App;




class CSignatureAnnotHandler : public iAmdEdt_AnnotHandler
{
public:
	explicit CSignatureAnnotHandler(iAmdEdt_App* pApp);

	virtual int GetAnnotType();
	virtual CStringA GetName();
	virtual BOOL CanAnswer(IPDF_Annot* annot);
	virtual void Annot_OnDraw(IPDF_Annot* annot, iAmdEdt_PageView* pPageView, CDC* dc);
	virtual BOOL IsPointInAnnot(iAmdEdt_PageView* pPageView, IPDF_Annot* annot, const CPoint& point);
	virtual BOOL Annot_OnMouseMove(iAmdEdt_PageView* pPageView, IPDF_Annot* annot, UINT flags, const CPoint& point);
	virtual BOOL Annot_OnLButtonDown(iAmdEdt_PageView* pPageView, IPDF_Annot* annot, UINT flags, const CPoint& point);
	virtual BOOL Annot_OnLButtonUp(iAmdEdt_PageView* pPageView, IPDF_Annot* annot, UINT flags, const CPoint& point);
	virtual BOOL Annot_OnLButtonDblClk(iAmdEdt_PageView* pPageView, IPDF_Annot* annot, UINT flags, const CPoint& point);

private:
	bool IsReadMode() const;
	bool IsFieldSigned(iAmdEdt_PageView* pPageView, IPDF_Annot* annot);
	void ShowStatus(iAmdEdt_PageView* pPageView, IPDF_Annot* annot);
	void ShowProps(iAmdEdt_PageView* pPageView, IPDF_Annot* annot);

	iAmdEdt_App* m_pApp;
};
