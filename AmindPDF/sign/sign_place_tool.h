#pragma once
#include "../internalSDK/iAmdEdt_Tool.h"
#include "../internalSDK/iAmdEdt_Handlers.h"
#include "../internalSDK/iAmdEdt_Events.h"
class CSignPane;
class CAnnotContextPane;
class iAmdEdt_PageView;
class CAmdEdt_PlaceSignTool : public iAmdEdt_Tool, public iAmdEdt_DocumentEvent, public iAmdEdt_PlaceSignEvent
{
public:
	CAmdEdt_PlaceSignTool();
	~CAmdEdt_PlaceSignTool();

	void DeleteSelObj(iAmdEdt_PageView* pPageView);
public:
	
	void				Init(iAmdEdt_App* pApp);

	
	void				Destroy();

	const char*		GetName();
	const wchar_t*	Tool_GetLabel();

	
	void				OnActivate(int bPersistent);
	void				OnDeactivate(iAmdEdt_Tool* pWillActiveTool);

	BOOL				OnKeyDown(UINT nKeyCode, UINT nFlags);
	BOOL				OnKeyUp(UINT nKeyCode, UINT nFlags);
	BOOL				OnChar(UINT nKeyCode, UINT nFlags);

	void				OnLeavePage(iAmdEdt_PageView* pPageView);

	
	BOOL				IsEnabled();
	BOOL             OnSetCursor(CWnd* pWnd, CPoint& point, UINT message) { return FALSE; }

	
	BOOL				OnLButtonDown(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point);
	BOOL				OnLButtonUp(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point);
	BOOL				OnLButtonDblClk(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point);
	BOOL				OnMouseMove(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point);
	BOOL				OnRButtonDown(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point);
	BOOL				OnRButtonUp(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point);
	BOOL				OnRButtonDblClk(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point);
	BOOL				OnMouseWheel(iAmdEdt_PageView* pPageView, UINT nFlags, short zDelta, const CPoint& point) { return FALSE; }
	BOOL				OnMouseHover(iAmdEdt_PageView* pPageView, const CPoint& point) { return FALSE; }
	
	BOOL				Tool_OnCommand(UINT nCmdId) { return FALSE; }
	BOOL				Tool_OnUpdateCmdUI(UINT nCmdId, CCmdUI* pCmdUI) { return FALSE; }

	
	int		OnDraw(iAmdEdt_PageView* pPageView, HDC hDC);

	BOOL				IsProcessing() { return FALSE; }
	iAmdEdt_MousePointHandler* GetMousePointHandler() { return NULL; }
	
	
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

	virtual void OnSelSignChanged(const CString& csNewSign);
	void ShowAnnotContextPane(IPDF_PageObject* pObj, iAmdEdt_PageView* pPageView, const CPoint& point);
	void CloseContextPane();
protected:

	iAmdEdt_App *	  m_pAmdApp;
	CPoint            m_ptLBtnDown;
	CPoint			  m_ptCurMouse;
	CString m_csSign;
	IPDF_DIBitmap* m_pSignThumbBmp;
	void LoadSignThumbBmp();
	int GetDragRect(const CRect& rcObj, const CPoint& point);
	void SetDragCursor();
	int m_iDragType;
	IPDF_PageObject* m_pCurSignObj;
	IPDF_PageObject* m_pCurHilightSignObj;

	iAmdEdt_PageView* m_pCurSelSingView;
	CRect m_rcDraging;

	CSignPane* m_pSignPane;
	CAnnotContextPane* m_pSignContextPage;
};