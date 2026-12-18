
































#pragma once

#include <afxwin.h>
#include <afxcmn.h>          

class IPDF_WindowsDevice;
namespace softshadow { class CShadowWnd; }

namespace amdfloat
{








class IContent
{
public:
	virtual ~IContent() {}

	



	virtual BOOL Create(CWnd* pHost) = 0;

	
	virtual void CalcSize(int& w, int& h) = 0;

	
	virtual void Layout(const CRect& rcContent) = 0;

	
	virtual void Draw(Gdiplus::Graphics& g, CDC* pDC, IPDF_WindowsDevice* pWinDC) = 0;

	
	virtual BOOL HitTest(const CPoint& pt) = 0;

	




	virtual BOOL IsDragArea(const CPoint& pt) { return !HitTest(pt); }

	virtual void OnLButtonDown(const CPoint& pt) {}
	virtual void OnLButtonUp(const CPoint& pt) {}
	virtual void OnMouseMove(const CPoint& pt) {}
	virtual void OnMouseLeave() {}

	



	virtual BOOL ResizeKeepRight() { return FALSE; }
	virtual BOOL ResizeKeepBottom() { return FALSE; }

	
	virtual void UpdateToolTip(CMFCToolTipCtrl& tipCtrl) {}

	
	virtual void OnIdleUpdate() {}

	



	virtual void OnDismissedByUser() {}

	









	virtual BOOL DrawOwnFrame() { return FALSE; }

	



	virtual BOOL DrawAlphaMask(Gdiplus::Graphics& g, int w, int h) { return FALSE; }

	
	virtual BOOL UseLayered() { return FALSE; }

	





	virtual BOOL CreateFrameRegion(CRgn& rgn)
	{
		UNREFERENCED_PARAMETER(rgn);
		return FALSE;
	}

	







	virtual BOOL GetShadowShape(int* pBallDiameter, int* pStemWidth,
	                            int* pTotalHeight, BOOL* pbExpandDown,
	                            int* pnExpand)
	{
		UNREFERENCED_PARAMETER(pBallDiameter);
		UNREFERENCED_PARAMETER(pStemWidth);
		UNREFERENCED_PARAMETER(pTotalHeight);
		UNREFERENCED_PARAMETER(pbExpandDown);
		UNREFERENCED_PARAMETER(pnExpand);
		return FALSE;
	}
};

























class CBar : public CWnd
{
public:
	CBar();
	virtual ~CBar();

	










	BOOL Create(LPCTSTR pszKey, IContent* pContent, CWnd* pParent, CWnd* pWorkArea);

	
	void Show();

	
	void Hide();

	BOOL IsShowing() const { return m_bShowing; }

	
	BOOL IsDismissedByUser();

	
	void SetDismissedByUser(BOOL b);

	




	void ReSync();

	
	void ResizeToContent();

	
	void RenderLayered();

	







	void SetWorkArea(CWnd* pWnd);

	





	void SetParentView(CWnd* pView);

	







	void SetPreferredHeight(int nPx) { m_nPreferredHeight = nPx; }

	



	void SuspendShadow(BOOL b);

	



	void SuspendRedraw(BOOL b);

	




	void DropShadowNow();

	








	void SetAppForeground(BOOL b);

	
	IContent* Content() { return m_pContent; }

	
	
	

	















	BOOL IsPlacedByUser();

	
	CRect BarRectScreen();

	






	CRect ContentRectScreen();

	
	void ContentMargins(int* pnH, int* pnV);

	







	CSize BarSizePx();

	






	void PlaceAtScreen(const CPoint& ptTopLeftScreen);

	


	void RefreshContent() { Invalidate(FALSE); }

protected:
	
	softshadow::CShadowWnd* m_pShadow;

	
	void SyncShadow(BOOL bShow);

	







	void LayContent();

	
	CRect WorkAreaRect();

	
	CSize BarSize();

	
	void ApplyPos(BOOL bRaise);

	




	void MoveSelfAndShadow(int x, int y, int cx, int cy, BOOL bRaise);


	void LoadLocalOnce();
	void SavePos();
	void SaveDismissed();

	afx_msg int  OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnDestroy();
	afx_msg void OnPaint();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnSize(UINT nType, int cx, int cy);

public:
	



	void InvalidateFrameRegion();
protected:
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg BOOL OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message);
	afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
	afx_msg LRESULT OnMouseLeave(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnThemeChanged(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnIdleUpdateCmdUI(WPARAM wParam, LPARAM lParam);
	afx_msg void OnContextMenu(CWnd* pWnd, CPoint point);

	virtual BOOL PreTranslateMessage(MSG* pMsg);
	DECLARE_MESSAGE_MAP()

protected:
	CString  m_csKey;            
	IContent* m_pContent;        
	CWnd*    m_pWorkArea;        
	CMFCToolTipCtrl m_TipCtrl;
	CMFCToolTipInfo m_TipInfo;

	
	BOOL     m_bDragging;
	CPoint   m_ptDragCursor;     
	CRect    m_rcDragOrg;        

	BOOL     m_bTracking;        
	BOOL     m_bShowing;
	BOOL     m_bAppForeground;   
	int      m_nPreferredHeight; 

	
	




	CSize    m_szLastRgn;

	
	BOOL     m_bShadowSuspended;

	
	BOOL     m_bRedrawSuspended;

	BOOL     m_bLocalLoaded;
	BOOL     m_bDismissed;
	int      m_nOffX;            
	int      m_nOffY;
};











#define IDM_FLOATBAR_CLOSE   34891

}   
