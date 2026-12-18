#pragma once
#include "../internalSDK/iAmdEdt_Tool.h"
#include "../internalSDK/iAmdEdt_Events.h"

class CAnnotColorPane;
class CAmdEdt_CommentsTool : public iAmdEdt_Tool, public iAmdEdt_DocumentEvent
{
public:
	CAmdEdt_CommentsTool();
	virtual ~CAmdEdt_CommentsTool();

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
	iAmdEdt_PageView* m_pCurPageView;
BOOL m_bPersistant;
	int m_nAnnotType;
	CPoint m_ptLbtnDown;
	CAnnotColorPane* m_pColorPane;
};

class CAmdEdt_HighlightAnnotTool : public CAmdEdt_CommentsTool
{
public:
	CAmdEdt_HighlightAnnotTool() { m_nAnnotType = ANNOT_TYPE_HIGHLIGHT; }
	virtual ~CAmdEdt_HighlightAnnotTool(){}
	virtual const char*		GetName() { return TNAME_HIGHLIGHT; }
};

class CAmdEdt_UnderlineAnnotTool : public CAmdEdt_CommentsTool
{
public:
	CAmdEdt_UnderlineAnnotTool() { m_nAnnotType = ANNOT_TYPE_UNDERLINE; }
	virtual ~CAmdEdt_UnderlineAnnotTool(){}
	virtual const char*		GetName() { return TNAME_UNDERLINE; }
};

class CAmdEdt_SquigglyAnnotTool : public CAmdEdt_CommentsTool
{
public:
	CAmdEdt_SquigglyAnnotTool() { m_nAnnotType = ANNOT_TYPE_SQUIGGLY; }
	virtual ~CAmdEdt_SquigglyAnnotTool(){}
	virtual const char*		GetName() { return TNAME_SQUIGGLY; }
};
class CAmdEdt_StrikeoutAnnotTool : public CAmdEdt_CommentsTool
{
public:
	CAmdEdt_StrikeoutAnnotTool() { m_nAnnotType = ANNOT_TYPE_STRIKEOUT; }
	virtual ~CAmdEdt_StrikeoutAnnotTool(){}
	virtual const char*		GetName() { return TNAME_STRIKEOUT; }
};
class CAmdEdt_CaretAnnotTool : public CAmdEdt_CommentsTool
{
public:
	CAmdEdt_CaretAnnotTool() { m_nAnnotType = ANNOT_TYPE_CARET; }
	virtual ~CAmdEdt_CaretAnnotTool(){}
	virtual const char*		GetName() { return TNAME_CARET; }
};