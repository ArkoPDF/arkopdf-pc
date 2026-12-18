#pragma once;

class iAmdEdt_App;
class iAmdEdt_PageView;
class iAmdEdt_MousePointHandler;
class IPDF_Paragraph;
class iAmdEdt_Tool
{
public:
	virtual void			Init(iAmdEdt_App* app) = 0;
	virtual void			Destroy(){}
	virtual const char*		GetName() = 0;
	virtual void			SetPrivateData(void* data) {}
	virtual void*			GetPrivateData() { return NULL; }
	virtual void			Clear(IPDF_Paragraph* para, iAmdEdt_PageView* pageView) {}
	
	virtual void			OnActivate(int persistent) = 0;
	virtual void			OnDeactivate(iAmdEdt_Tool* willActiveTool) = 0;

	
	virtual int				OnLButtonDown(iAmdEdt_PageView* pageView, UINT flags, const CPoint& point) = 0;
	virtual int				OnLButtonUp(iAmdEdt_PageView* pageView, UINT flags, const CPoint& point) = 0;
	virtual int				OnLButtonDblClk(iAmdEdt_PageView* pageView, UINT flags, const CPoint& point) = 0;
	virtual int				OnMouseMove(iAmdEdt_PageView* pageView, UINT flags, const CPoint& point) = 0;
	virtual int				OnRButtonDown(iAmdEdt_PageView* pageView, UINT flags, const CPoint& point) = 0;
	virtual int				OnRButtonUp(iAmdEdt_PageView* pageView, UINT flags, const CPoint& point) = 0;
	virtual int				OnRButtonDblClk(iAmdEdt_PageView* pageView, UINT flags, const CPoint& point) = 0;
	virtual int				OnMouseWheel(iAmdEdt_PageView* pageView, UINT flags, short zDelta, const CPoint& point)= 0;
	
	virtual int				OnDraw(iAmdEdt_PageView* pageView, HDC dc) = 0;
	
	virtual int				OnKeyDown(UINT keyCode, UINT flags) {return FALSE;}
	virtual int				OnKeyUp(UINT keyCode, UINT flags)   {return FALSE;}
	virtual int				OnChar(UINT keyCode, UINT flags)    {return FALSE;}

	virtual void			NeedSetCursor(BOOL setCur) {}

	virtual int				IsProcessing() { return FALSE; }
	virtual iAmdEdt_MousePointHandler* GetMousePointHandler() { return NULL; }

	virtual int				DoCopy(iAmdEdt_PageView* pageView) { return FALSE; }
	virtual int				DoCut(iAmdEdt_PageView* pageView) { return FALSE; }
	virtual int				DoReplace(iAmdEdt_PageView* pageView) { return FALSE; }
	virtual int				DoDelete(iAmdEdt_PageView* pageView) { return FALSE; }
	virtual int				DoPaste(iAmdEdt_PageView* pageView) { return FALSE; }
	virtual int				DoSelectAll(iAmdEdt_PageView* pageView) { return FALSE; }
	virtual int				DoDeselectAll(iAmdEdt_PageView* pageView) { return FALSE; }

	virtual int				DoCommand(iAmdEdt_PageView* pageView, UINT cmd) { return 0; }
	virtual void			OnAppMinimized(iAmdEdt_PageView* pageView) {};

	
	virtual void			OnAfterUndoRedo() {}
};