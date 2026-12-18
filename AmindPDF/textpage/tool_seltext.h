#pragma once;
#include "../internalSDK/iAmdEdt_Tool.h"

class CAmdEdt_SetDestDlg;
class CSelTextToolPane;
class CAmdEdt_FloatTranslatelPane;
class CAmdEdt_SelTextTool : public iAmdEdt_Tool, public iAmdEdt_DocumentEvent
{
public:
	CAmdEdt_SelTextTool();
	~CAmdEdt_SelTextTool();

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

	virtual int				OnKeyDown(UINT nKeyCode, UINT nFlags) { return FALSE; }
	virtual int				OnKeyUp(UINT nKeyCode, UINT nFlags) { return FALSE; }
	virtual int				OnChar(UINT nKeyCode, UINT nFlags) { return FALSE; }

	virtual void			NeedSetCursor(BOOL bSetCur) { m_bSetCursor = bSetCur; }
	virtual int				IsProcessing(); 

	virtual int				DoCopy(iAmdEdt_PageView* pPageView);
	virtual int				DoCut(iAmdEdt_PageView* pPageView);
	virtual int				DoReplace(iAmdEdt_PageView* pPageView);
	virtual int				DoDelete(iAmdEdt_PageView* pPageView);
	virtual int				DoPaste(iAmdEdt_PageView* pPageView);
	virtual int				DoCommand(iAmdEdt_PageView* pPageView, UINT nCmd);
	virtual void			OnAppMinimized(iAmdEdt_PageView* pPageView);

	BOOL GetSetenceAt(const CPoint& point, iAmdEdt_PageView* pPageView, int& iStartCaret, int& iEndCaret);
	BOOL GetParaAt(const CPoint& point, iAmdEdt_PageView* pPageView, int& iStartCaret, int& iEndCaret);

	IPDF_Annot* CreateLinkAnnot(iAmdEdt_PageView* pPageView, const CRect& rcAnnot);
	void ShowContextPane(iAmdEdt_Tool* pTool, iAmdEdt_PageView* pPageView, const CPoint& point);
	void CloseContextPane();
	void DoTranslate(iAmdEdt_PageView* pPageView, int iStart, int iEnd, BOOL bShowRightPane);

	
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
protected:
	int m_iStartChar;
	int m_iEndChar;
	int m_iCurChar;
	BOOL m_bLBtnDown;

	iAmdEdt_App* m_pApp;
	iAmdEdt_PageView* m_pSelStartPageView;
	iAmdEdt_PageView* m_pCurMouseOverPageView;
	
	BOOL m_bSetCursor;
	HCURSOR m_hCurSel;

	CSelTextToolPane* m_pTextContextPane;
	CAmdEdt_FloatTranslatelPane* m_pTransPane;
	CAmdEdt_SetDestDlg* m_pDestDlg;
};