#pragma once
#include "../internalSDK/iAmdEdt_Tool.h"
#include "../internalSDK/iAmdEdt_Events.h"
#include "media_util.h"

class IPDF_Annot;




class CAmdEdt_MediaAnnotTool : public iAmdEdt_Tool, public iAmdEdt_DocumentEvent
{
public:
	CAmdEdt_MediaAnnotTool(const char* pszName, BOOL bAudio);
	~CAmdEdt_MediaAnnotTool();

	
	
	BOOL SetPending(const CString& csPath, const CAmdMediaInfo& info,
	                IPDF_DIBitmap* pPoster, BOOL bTempSource = FALSE);

	virtual void		Init(iAmdEdt_App* pApp);
	virtual void		Destroy();
	virtual const char*	GetName();

	virtual void		OnActivate(int bPersistent);
	virtual void		OnDeactivate(iAmdEdt_Tool* pWillActiveTool);

	virtual int			OnLButtonDown(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point);
	virtual int			OnLButtonUp(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point);
	virtual int			OnLButtonDblClk(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) { return FALSE; }
	virtual int			OnMouseMove(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point);
	virtual int			OnRButtonDown(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) { return FALSE; }
	virtual int			OnRButtonUp(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point);
	virtual int			OnRButtonDblClk(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) { return FALSE; }
	virtual int			OnMouseWheel(iAmdEdt_PageView* pPageView, UINT nFlags, short zDelta, const CPoint& point) { return FALSE; }
	virtual int			OnDraw(iAmdEdt_PageView* pPageView, HDC hDC);

	virtual int			IsProcessing();

	
	
	virtual void		OnDocActive(iAmdEdt_Document* pDoc) {}
	virtual void		OnDocDeActive(iAmdEdt_Document* pDoc) {}
	virtual void		OnDocWillOpen(iAmdEdt_Document* pDoc) {}
	virtual void		OnDocDidOpen(iAmdEdt_Document* pDoc) {}
	virtual void		OnDocWillClose(iAmdEdt_Document* pDoc) {}
	virtual void		OnDocDidClose(iAmdEdt_Document* pDoc);
	virtual void		OnDocWillSave(iAmdEdt_Document* pDoc) {}
	virtual void		OnDocDidSave(iAmdEdt_Document* pDoc) {}
	virtual void		OnDocWillPrint(iAmdEdt_Document* pDoc) {}
	virtual void		OnDocDidPrint(iAmdEdt_Document* pDoc) {}

protected:
	
	BOOL EnsureAnnot(iAmdEdt_PageView* pPageView, const CRect& rcView);
	
	void FitAspect(CRect& rcView) const;
	
	BOOL Commit(iAmdEdt_PageView* pPageView, int index);
	
	void Cancel(iAmdEdt_PageView* pPageView);
	void ResetPending();
	
	void DeleteTempSource();

protected:
	iAmdEdt_App*		m_pApp;
	const char*			m_pszName;		
	BOOL				m_bAudio;
	CString				m_csPath;
	CStringA			m_csMime;
	CAmdMediaInfo		m_info;
	BOOL				m_bTempSource;	
	IPDF_DIBitmap*		m_pPoster;		

	iAmdEdt_PageView*	m_pCurPageView;
	IPDF_Annot*			m_pCreatingAnnot;
	BOOL				m_bCommitted;
	BOOL				m_bLbtnDown;
	CPoint				m_ptStart;
	CRect				m_rcCur;
};
