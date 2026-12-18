#pragma once
#include "internalSDK/iAmdEdt_Tool.h"
#include "internalSDK/iAmdEdt_Handlers.h"

class iAmdEdt_PageView;
class CAmindPDFView;

class CAmdEdt_HandTool : public iAmdEdt_Tool, public iAmdEdt_DocumentEvent
{
public:

	CAmdEdt_HandTool();
	virtual ~CAmdEdt_HandTool();

public:
	
	void				Init(iAmdEdt_App* pApp);

	
	void				Destroy();

	const char*		GetName();
	const wchar_t*		Tool_GetLabel();

	
	void				OnActivate(BOOL bPersistent);
	void				OnDeactivate(iAmdEdt_Tool* pWillActiveTool);

	BOOL				OnKeyDown(UINT nKeyCode, UINT nFlags);
	BOOL				OnKeyUp(UINT nKeyCode, UINT nFlags);
	BOOL				OnChar(UINT nKeyCode, UINT nFlags);

	void				OnLeavePage(iAmdEdt_PageView* pPageView);

	
	BOOL				IsEnabled();
BOOL             OnSetCursor(CWnd* pWnd, CPoint& point, UINT message);

	
	BOOL				OnLButtonDown(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point);
	BOOL				OnLButtonUp(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point);
	BOOL				OnLButtonDblClk(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point);
	BOOL				OnMouseMove(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point);
	BOOL				OnRButtonDown(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point);
	BOOL				OnRButtonUp(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point);
	BOOL				OnRButtonDblClk(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point);
	BOOL				OnMouseWheel(iAmdEdt_PageView* pPageView, UINT nFlags, short zDelta, const CPoint& point);
	BOOL				OnMouseHover(iAmdEdt_PageView* pPageView, const CPoint& point);
	
	BOOL				Tool_OnCommand(UINT nCmdId);
	BOOL				Tool_OnUpdateCmdUI(UINT nCmdId, CCmdUI* pCmdUI);

	
	int		OnDraw(iAmdEdt_PageView* pPageView, HDC hDC) { return 0; }

	BOOL				IsProcessing();
	iAmdEdt_MousePointHandler* GetMousePointHandler();
	





	virtual int				DoCopy(iAmdEdt_PageView* pPageView);
	virtual int				DoCut(iAmdEdt_PageView* pPageView);
	virtual int				DoReplace(iAmdEdt_PageView* pPageView);
	virtual int				DoDelete(iAmdEdt_PageView* pPageView);
	virtual int				DoPaste(iAmdEdt_PageView* pPageView);
	virtual int				DoCommand(iAmdEdt_PageView* pPageView, UINT nCmd);
	virtual void			OnAppMinimized(iAmdEdt_PageView* pPageView);
	
public:
	virtual void OnDocActive(iAmdEdt_Document* pDoc) {}
	virtual void OnDocDeActive(iAmdEdt_Document* pDoc);
	virtual void OnDocWillOpen(iAmdEdt_Document* pDoc) {}
	virtual void OnDocDidOpen(iAmdEdt_Document* pDoc) {}
	virtual void OnDocWillClose(iAmdEdt_Document* pDoc) {}
	virtual void OnDocDidClose(iAmdEdt_Document* pDoc) {}
	virtual void OnDocWillSave(iAmdEdt_Document* pDoc) {}
	virtual void OnDocDidSave(iAmdEdt_Document* pDoc) {}
	virtual void OnDocWillPrint(iAmdEdt_Document* pDoc) {}
	virtual void OnDocDidPrint(iAmdEdt_Document* pDoc) {}
public:

	iAmdEdt_App *	  m_pAmdApp;
	CPoint            m_ptLBtnDown;
	CPoint			  m_ptCurMouse;
	BOOL			  m_bMovePage;              
	BOOL			  m_bMouseHover;		
	BOOL			  m_bTextSelectMode;
	BOOL			  m_bPicSelectMode;
	BOOL			  m_bSelecting;
protected:

	void				Hand_LButtonDown(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point);
	void				Hand_LButtonUp(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point);
	void				Hand_RButtonDown(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point);
	void				Hand_MouseMove(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point);
	

	iAmdEdt_Tool* m_pTextSelTool;
};

class CAmdEdt_MousePointHanlderMgr : public iAmdEdt_MousePointHandler
{
public:
	CAmdEdt_MousePointHanlderMgr();

	virtual ~CAmdEdt_MousePointHanlderMgr();

	virtual CStringA	GetType();

	virtual	iAmdEdt_HandlerParam* GetObjectAtPoint(iAmdEdt_PageView *pPageView, CPoint point);

	virtual BOOL MousePoint_LButtonDown(iAmdEdt_PageView *pPageView, iAmdEdt_HandlerParam* pParam, UINT nFlags, const CPoint& point);

	virtual BOOL MousePoint_LButtonUp(iAmdEdt_PageView *pPageView, iAmdEdt_HandlerParam* pParam, UINT nFlags, const CPoint& point);

	virtual BOOL MousePoint_LButtonDblClk(iAmdEdt_PageView *pPageView, iAmdEdt_HandlerParam* pParam, UINT nFlags, const CPoint& point);

	virtual BOOL MousePoint_MouseMove(iAmdEdt_PageView *pPageView, iAmdEdt_HandlerParam* pParam, UINT nFlags, const CPoint& point);

	virtual BOOL MousePoint_RButtonDown(iAmdEdt_PageView *pPageView, iAmdEdt_HandlerParam* pParam, UINT nFlags, const CPoint& point);

	virtual BOOL MousePoint_RButtonUp(iAmdEdt_PageView *pPageView, iAmdEdt_HandlerParam* pParam, UINT nFlags, const CPoint& point);

	virtual BOOL MousePoint_RButtonDblClk(iAmdEdt_PageView *pPageView, iAmdEdt_HandlerParam* pParam, UINT nFlags, const CPoint& point);

	virtual BOOL MousePoint_MouseWheel(iAmdEdt_PageView *pPageView, iAmdEdt_HandlerParam* pParam, UINT nFlags, short zDelta, const CPoint& point);

	virtual void MousePoint_OnMouseEnter(iAmdEdt_PageView *pPageView, iAmdEdt_HandlerParam* pParam);

	virtual	void MousePoint_OnMouseExit(iAmdEdt_PageView *pPageView, iAmdEdt_HandlerParam* pParam);




};