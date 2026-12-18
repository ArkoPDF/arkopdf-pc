#pragma once

#include "../internalSDK/iAmdEdt_Tool.h"
#include "../internalSDK/iAmdEdt_Events.h"

class iAmdEdt_PageView;
class IPDF_PageText;





class CAmdEdt_RedactTool : public iAmdEdt_Tool, public iAmdEdt_DocumentEvent
{
public:
	CAmdEdt_RedactTool();
	virtual ~CAmdEdt_RedactTool();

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
	virtual int				IsProcessing();
	virtual iAmdEdt_MousePointHandler* GetMousePointHandler();

	virtual int				DoCopy(iAmdEdt_PageView* pPageView);
	virtual int				DoCut(iAmdEdt_PageView* pPageView);
	virtual int				DoReplace(iAmdEdt_PageView* pPageView);
	virtual int				DoDelete(iAmdEdt_PageView* pPageView);
	virtual int				DoPaste(iAmdEdt_PageView* pPageView);

	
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
	virtual void OnAppMinimized(iAmdEdt_PageView* pPageView);

protected:
	void CreateMarksFromSelection(iAmdEdt_PageView* pPageView, int iStart, int iEnd);
	void CreateMarkFromRect(iAmdEdt_PageView* pPageView, const CRect& rcView);

	iAmdEdt_App* m_pApp;
	iAmdEdt_PageView* m_pCurPageView;
	BOOL m_bLbtnDown;
	BOOL m_bProcessing;
	BOOL m_bTextMode;
	int m_nStartCaret;
	CPoint m_ptStart;
	CPoint m_ptEnd;
	CRect m_rcCur;
};
