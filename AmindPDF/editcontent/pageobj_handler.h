#pragma once

#include "../internalSDK/iAmdEdt_Handlers.h"
class CAmdEdt_PageObjUndo_Move;
class CEditImgPane;
class CAmdEdt_ImgObjHandler : public iAmdEdt_ObjectHandler
{
public:
	CAmdEdt_ImgObjHandler();
	virtual ~CAmdEdt_ImgObjHandler();

	virtual int GetObjType();
	virtual BOOL CanAnswer(IPDF_PageObject* pObj);

	virtual void RotateImg(IPDF_PageObject* pObj, iAmdEdt_PageView* pPageView, int nAngle);
	virtual void CropImg(IPDF_PageObject* pObj, iAmdEdt_PageView* pPageView);
	virtual IPDF_PageObject* ReplaceImg(IPDF_PageObject* pObj, iAmdEdt_PageView* pPageView, const CString& csNewImgPath);
	virtual void Export(IPDF_PageObject* pObj, iAmdEdt_PageView* pPageView, const CString& dest_jpg_path);
	virtual void Delete(IPDF_PageObject* pObj, iAmdEdt_PageView* pPageView);
	virtual void SetImgSize(IPDF_PageObject* pObj, iAmdEdt_PageView* pPageView, float w, float h);
	virtual BOOL PtInObjEditRect(IPDF_PageObject* pObj, iAmdEdt_PageView* pPageView, const CPoint& point);
	virtual void Object_OnDraw(IPDF_PageObject* pPageObj, iAmdEdt_PageView* pPageView, CDC* pDC);
	
	virtual void Object_OnMouseEnter(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj);
	virtual void Object_OnMouseExit(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj);

	
	virtual BOOL Object_OnLButtonDown(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj, UINT nFlags, const CPoint& point);
	virtual BOOL Object_OnLButtonUp(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj, UINT nFlags, const CPoint& point);
	virtual BOOL Object_OnLButtonDblClk(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj, UINT nFlags, const CPoint& point);
	virtual BOOL Object_OnMouseMove(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj, UINT nFlags, const CPoint& point);
	virtual BOOL Object_OnMouseWheel(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj, UINT nFlags, short zDelta, const CPoint& point);
	virtual BOOL Object_OnRButtonDown(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj, UINT nFlags, const CPoint& point);
	virtual BOOL Object_OnRButtonUp(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj, UINT nFlags, const CPoint& point);
	virtual BOOL Object_OnRButtonDblClk(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj, UINT nFlags, const CPoint& point);
	virtual BOOL Object_OnKeyDown(iAmdEdt_PageView* pPageView, iAmdEdt_HandlerParam* selData, UINT nKeyCode, UINT nFlags);
	virtual BOOL Object_OnKeyUp(iAmdEdt_PageView* pPageView, iAmdEdt_HandlerParam* selData, UINT nKeyCode, UINT nFlags);

	virtual void Object_OnMoving(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj, int nMovingType, const CPoint& ptOrigin, const CPoint& ptOld, const CPoint& ptNew, BOOL bFirst);
	
	virtual void Object_OnMoved(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj, int nMovingType, const CPoint& ptOrigin, const CPoint& ptNew);
	
	virtual void Object_CancelMoving(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj, int nMovingType, const CPoint& ptOrigin, const CPoint& ptNew) {}
	virtual BOOL Object_OnResizing(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj, const CRect& rcOld, const CRect& rcNew, BOOL bFirst) { return FALSE; }
	
	virtual void Object_OnMovedOutPage(iAmdEdt_PageView* pSrcPageView, iAmdEdt_PageView *pDestPageView, IPDF_PageObject* pPageObj, const CRect& rcOrigin, const CRect& rcNew) {}

	
public:
	void OnRotateLeft(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj);
	void OnRotateRight(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj);
	void OnCrop(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj);
	void OnExport(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj);
	void OnReplace(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj);
	void OnDelete(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj);
	void OnCut(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj);
	void OnCopy(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj);
	void OnSendtoBack(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj);
	void OnBringtoTop(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj);
	void ShowImgPane(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj, const CPoint& point);
	void CloseImgPane();
	void DetachImgPane();
	void SetFixedWH(BOOL bFixed) { m_bFixedWH = bFixed; }
protected:

	CPoint m_ptLBtnDown;
	BOOL m_bLBtnDown;
	BOOL m_bCroping;
	CRect m_rcCroping;
	CAmdEdt_PageObjUndo_Move* m_pCurMovingUndo;
	CEditImgPane* m_pContextPane;
	BOOL m_bFixedWH;
};

class CAmdEdt_PathObjHandler : public iAmdEdt_ObjectHandler
{
public:
	CAmdEdt_PathObjHandler();
	virtual ~CAmdEdt_PathObjHandler();

	virtual int GetObjType();
	virtual BOOL CanAnswer(IPDF_PageObject* pObj);

	virtual void RotateImg(IPDF_PageObject* pObj, iAmdEdt_PageView* pPageView, int nAngle){}
	virtual void CropImg(IPDF_PageObject* pObj, iAmdEdt_PageView* pPageView){}
	virtual IPDF_PageObject* ReplaceImg(IPDF_PageObject* pObj, iAmdEdt_PageView* pPageView, const CString& csNewImgPath) { return NULL; }
	virtual void Export(IPDF_PageObject* pObj, iAmdEdt_PageView* pPageView, const CString& dest_jpg_path){}
	virtual void Delete(IPDF_PageObject* pObj, iAmdEdt_PageView* pPageView);
	virtual void SetImgSize(IPDF_PageObject* pObj, iAmdEdt_PageView* pPageView, float w, float h) {}

	virtual BOOL PtInObjEditRect(IPDF_PageObject* pObj, iAmdEdt_PageView* pPageView, const CPoint& point) { return FALSE; }
	virtual void Object_OnDraw(IPDF_PageObject* pPageObj, iAmdEdt_PageView* pPageView, CDC* pDC);
	
	virtual void Object_OnMouseEnter(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj);
	virtual void Object_OnMouseExit(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj);

	
	virtual BOOL Object_OnLButtonDown(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj, UINT nFlags, const CPoint& point);
	virtual BOOL Object_OnLButtonUp(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj, UINT nFlags, const CPoint& point);
	virtual BOOL Object_OnLButtonDblClk(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj, UINT nFlags, const CPoint& point);
	virtual BOOL Object_OnMouseMove(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj, UINT nFlags, const CPoint& point);
	virtual BOOL Object_OnMouseWheel(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj, UINT nFlags, short zDelta, const CPoint& point);
	virtual BOOL Object_OnRButtonDown(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj, UINT nFlags, const CPoint& point);
	virtual BOOL Object_OnRButtonUp(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj, UINT nFlags, const CPoint& point);
	virtual BOOL Object_OnRButtonDblClk(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj, UINT nFlags, const CPoint& point);
	virtual BOOL Object_OnKeyDown(iAmdEdt_PageView* pPageView, iAmdEdt_HandlerParam* selData, UINT nKeyCode, UINT nFlags);
	virtual BOOL Object_OnKeyUp(iAmdEdt_PageView* pPageView, iAmdEdt_HandlerParam* selData, UINT nKeyCode, UINT nFlags);

	virtual void Object_OnMoving(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj, int nMovingType, const CPoint& ptOrigin, const CPoint& ptOld, const CPoint& ptNew, BOOL bFirst);
	
	virtual void Object_OnMoved(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj, int nMovingType, const CPoint& ptOrigin, const CPoint& ptNew);
	
	virtual void Object_CancelMoving(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj, int nMovingType, const CPoint& ptOrigin, const CPoint& ptNew) {}
	virtual BOOL Object_OnResizing(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj, const CRect& rcOld, const CRect& rcNew, BOOL bFirst) { return FALSE; }
	
	virtual void Object_OnMovedOutPage(iAmdEdt_PageView* pSrcPageView, iAmdEdt_PageView *pDestPageView, IPDF_PageObject* pPageObj, const CRect& rcOrigin, const CRect& rcNew) {}

protected:
	CPoint m_ptLBtnDown;
BOOL m_bLBtnDown;
	CAmdEdt_PageObjUndo_Move* m_pCurMovingUndo;
};