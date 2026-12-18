#pragma once
#include "../internalSDK/iAmdEdt_Tool.h"
#include "../internalSDK/iAmdEdt_Events.h"
class iAmdEdt_PageView;
class CAnnotPencilPane;
class CAmdEdt_InkAnnotTool : public iAmdEdt_Tool, public iAmdEdt_DocumentEvent
{
public:
	CAmdEdt_InkAnnotTool();
	~CAmdEdt_InkAnnotTool();

	virtual void			Init(iAmdEdt_App* pApp);
	virtual void			Destroy();
	virtual const char*		GetName();

	
	virtual void			OnActivate(int bPersistent);
	virtual void			OnDeactivate(iAmdEdt_Tool* pWillActiveTool);

	
	virtual int				OnLButtonDown(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point);
	virtual int				OnLButtonUp(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point);
	virtual int				OnLButtonDblClk(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point);
	virtual int				OnMouseMove(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point);
	virtual int				OnRButtonDown(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point);
	virtual int				OnRButtonUp(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point);
	virtual int				OnRButtonDblClk(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point);
	virtual int				OnMouseWheel(iAmdEdt_PageView* pPageView, UINT nFlags, short zDelta, const CPoint& point);

	virtual int				OnDraw(iAmdEdt_PageView* pPageView, HDC hDC);

	virtual int				OnKeyDown(UINT nKeyCode, UINT nFlags);
	virtual int				OnKeyUp(UINT nKeyCode, UINT nFlags);
	virtual int				OnChar(UINT nKeyCode, UINT nFlags);

	virtual int				IsProcessing();
	virtual iAmdEdt_MousePointHandler* GetMousePointHandler();

	virtual int				DoCopy();
	virtual int				DoCut();
	virtual int				DoReplace();
	virtual int				DoDelete();
	virtual int				DoPaste();
	
public:
	virtual void OnDocActive(iAmdEdt_Document* pDoc);
	virtual void OnDocDeActive(iAmdEdt_Document* pDoc);
	virtual void OnDocWillOpen(iAmdEdt_Document* pDoc);
	virtual void OnDocDidOpen(iAmdEdt_Document* pDoc);
	virtual void OnDocWillClose(iAmdEdt_Document* pDoc);
	virtual void OnDocDidClose(iAmdEdt_Document* pDoc);
	virtual void OnDocWillSave(iAmdEdt_Document* pDoc);
	virtual void OnDocDidSave(iAmdEdt_Document* pDoc);
	virtual void OnDocWillPrint(iAmdEdt_Document* pDoc);
	virtual void OnDocDidPrint(iAmdEdt_Document* pDoc);

protected:
	iAmdEdt_App* m_pApp;
BOOL m_bProcessing;
BOOL m_bLbtnDown;
	CPoint m_pStartPoint;
	CArray<CPoint, CPoint&> m_lsPoints;
	iAmdEdt_PageView* m_pCurPageView;
BOOL m_bPersistant;
	CAnnotPencilPane* m_pColorPane;
};