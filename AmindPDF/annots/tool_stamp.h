#pragma once
#include "../internalSDK/iAmdEdt_Tool.h"

class iAmdEdt_PageView;






class CAmdEdt_StampAnnotTool : public iAmdEdt_Tool
{
public:
	CAmdEdt_StampAnnotTool();
	virtual ~CAmdEdt_StampAnnotTool();

	virtual void			Init(iAmdEdt_App* pApp);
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

	virtual int				IsProcessing();
	virtual iAmdEdt_MousePointHandler* GetMousePointHandler() { return NULL; }

public:
	
	void		SetPreset(int nPreset) { m_nPreset = nPreset; }
	int			GetPreset() const { return m_nPreset; }
	BOOL		HasPreview() const { return m_pPreview != NULL; }
	
	void		SetPreviewBitmap(IPDF_DIBitmap* pBmp);
	static int	GetPresetCount();
	static UINT	GetPresetLabelID(int nPreset);
	
	static void	GetPresetInfo(int nPreset, UINT& uLabelStrID, const char*& pszIcon,
	                         int& nShape, int& nFilled, unsigned int& clr);
	
	
	static float GetStampWidthForText(const CString& csText, const char* pszIcon,
	                                  const CString* pDynamic = NULL);
	
	static CString MakeDynamicLine();

public:
	
	BOOL		PlaceStamp(iAmdEdt_PageView* pPageView, const CPoint& point);
protected:

	iAmdEdt_App* m_pApp;
	int m_nPreset;
	IPDF_DIBitmap* m_pPreview;   
	CPoint m_ptCursor;
	BOOL m_bHasCursor;
};
