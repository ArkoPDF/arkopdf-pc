#pragma once
#include "../internalSDK/iAmdEdt_Tool.h"
#include "../internalSDK/iAmdEdt_Events.h"
class iAmdEdt_PageView;
class CAnnotPencilPane;
class CAnnotContextPane;
class CAmdEdt_LineAnnotTool : public iAmdEdt_Tool, public iAmdEdt_DocumentEvent
{
public:
	CAmdEdt_LineAnnotTool();
	~CAmdEdt_LineAnnotTool();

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
	
	virtual UINT			GetToolBtnID();
	virtual UINT			GetGroupBtnID();	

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

	void ShowAnnotContextPane(IPDF_Annot* pAnnot, iAmdEdt_PageView* pPageView, const CPoint& point);
	void CloseContextPane();
protected:
BOOL CreateCurAnnot();
	
	
	
	
	int OnMeasureLButtonUp(iAmdEdt_PageView* pPageView, const CPoint& point);
	
	void UpdateMeasureLeader(const CPoint& pt);
	
	BOOL FinishCurAnnot(iAmdEdt_PageView* pPageView);
protected:
	iAmdEdt_App* m_pApp;
	int m_nMeasureType;	
	int m_nMeasureStage;	
	BOOL m_bMeasureDown;	
	IPDF_Annot* m_pCreatingAnnot;
BOOL m_bProcessing;
BOOL m_bLbtnDown;
	CPoint m_ptStartPoint;
	CPoint m_ptEndPoint;
	
	iAmdEdt_PageView* m_pCurPageView;
BOOL m_bPersistant;
	CAnnotPencilPane* m_pColorPane;
	CAnnotContextPane* m_pAnnotContextPane;
};