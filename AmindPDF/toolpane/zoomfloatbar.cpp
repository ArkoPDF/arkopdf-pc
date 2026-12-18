




#include "pch.h"

#include "zoomfloatbar.h"
#include "floatbar.h"
#include "maintoolpane.h"                  
#include "../MainFrm.h"                    
#include "../pdfview.h"                    

#include <json/json.h>
#include <sstream>

namespace amdmzoombar
{





namespace
{









class CZoomContent : public amdfloat::IContent
{
public:
	CZoomContent() : m_pHost(NULL), m_bHover(FALSE), m_rcLast(0, 0, 0, 0) {}
	virtual ~CZoomContent() {}

	virtual BOOL Create(CWnd* pHost)
	{
		if (pHost == NULL) {
			return FALSE;
		}
		m_pHost = pHost;
		return TRUE;
	}

	virtual void CalcSize(int& w, int& h)
	{
		w = 0;
		h = 0;
		if (m_pHost == NULL || m_pHost->GetSafeHwnd() == NULL) {
			return;
		}
		




		CClientDC dc(m_pHost);
		Gdiplus::Graphics g(dc.GetSafeHdc());
		CAmdEdt_ToolPane::MeasureZoomWidget(g, ZoomPercent(), w, h);
	}

	virtual void Layout(const CRect& rcContent)
	{
		
		
		m_rcContent = rcContent;
	}

	virtual void Draw(Gdiplus::Graphics& g, CDC* pDC, IPDF_WindowsDevice* pWinDC)
	{
		
		CRect rcArea = m_rcContent;
		if (rcArea.IsRectEmpty() && m_pHost != NULL && m_pHost->GetSafeHwnd() != NULL) {
			m_pHost->GetClientRect(&rcArea);
		}
		CRect rcOut;
		CAmdEdt_ToolPane::DrawZoomWidget(g, pWinDC, rcArea, 0, ZoomPercent(), m_bHover, rcOut);
		m_rcLast = rcOut;
	}

	virtual BOOL HitTest(const CPoint& pt)
	{
		
		return m_rcLast.PtInRect(pt) ? TRUE : FALSE;
	}

	virtual void OnMouseMove(const CPoint& pt)
	{
		SetHover(HitTest(pt));
	}

	virtual void OnMouseLeave()
	{
		SetHover(FALSE);
	}

	virtual void OnLButtonUp(const CPoint& pt)
	{
		if (m_pHost == NULL || !HitTest(pt)) {
			return;
		}
		




		CRect rcScreen = m_rcLast;
		m_pHost->ClientToScreen(&rcScreen);
		CAmdEdt_ToolPane::PopupZoomMenu(m_pHost, rcScreen);
		SetHover(FALSE);
	}

	virtual void UpdateToolTip(CMFCToolTipCtrl& tipCtrl)
	{
		
	}

	virtual void OnDismissedByUser()
	{
		
		SyncToMainFrame();
	}

private:
	
	static int ZoomPercent()
	{
		return CAmdEdt_ToolPane::ZoomFactorPercent(100);
	}

	void SetHover(BOOL b)
	{
		if (m_bHover == b) {
			return;
		}
		m_bHover = b;
		if (m_pHost != NULL) {
			m_pHost->Invalidate(FALSE);
		}
	}

	CWnd* m_pHost;
	BOOL  m_bHover;
	CRect m_rcContent;   
	CRect m_rcLast;      
};






const LPCWSTR kRegKey = L"ZoomFloatBar";

amdfloat::CBar* s_pBar = NULL;
CZoomContent*   s_pContent = NULL;

BOOL s_bWant = FALSE;         
BOOL s_bLastWant = FALSE;     
BOOL s_bEverSynced = FALSE;   

}   





void ApplyFromConfigBody(const CStringA& aBody)
{
	
	s_bWant = FALSE;
	if (aBody.IsEmpty()) {
		return;
	}
	Json::CharReaderBuilder builder;
	builder["collectComments"] = false;
	std::string strErrors;
	Json::Value root;
	std::istringstream stream((LPCSTR)aBody);
	if (!Json::parseFromStream(builder, stream, &root, &strErrors) || !root.isObject()) {
		return;
	}
	const Json::Value& layout = root["config"]["layout"];
	const Json::Value& v = layout["zoom_group_float"];
	if (v.isBool()) {
		s_bWant = v.asBool() ? TRUE : FALSE;
	}
}

void Reset()
{
	s_bWant = FALSE;
}

BOOL IsShowing()
{
	return (s_pBar != NULL && s_pBar->IsShowing()) ? TRUE : FALSE;
}

BOOL IsEnabled()
{
	return s_bWant;
}

BOOL IsDismissed()
{
	
	return (s_pBar != NULL && s_pBar->IsDismissedByUser()) ? TRUE : FALSE;
}

void SetDismissed(BOOL b)
{
	
	
	if (s_pBar == NULL) {
		return;
	}
	s_pBar->SetDismissedByUser(b);   
	SyncToMainFrame();               
}

void Destroy()
{
	
	if (s_pBar != NULL) {
		if (s_pBar->GetSafeHwnd() != NULL) {
			s_pBar->DestroyWindow();
		}
		delete s_pBar;
		s_pBar = NULL;
	}
	if (s_pContent != NULL) {
		delete s_pContent;
		s_pContent = NULL;
	}
}

amdfloat::CBar* Bar()
{
	return s_pBar;
}

void SetShadowSuspended(BOOL b)
{
	if (s_pBar != NULL) {
		s_pBar->SuspendShadow(b);
	}
}

void SetRedrawSuspended(BOOL b)
{
	if (s_pBar != NULL) {
		s_pBar->SuspendRedraw(b);
	}
}

void OnAppDeactivated()
{
	
	if (s_pBar != NULL) {
		s_pBar->SetAppForeground(FALSE);
		s_pBar->DropShadowNow();
	}
}

void OnAppActivated()
{
	if (s_pBar != NULL) {
		s_pBar->SetAppForeground(TRUE);
	}
	SyncToMainFrame();
}

void RefreshIfShowing()
{
	if (s_pBar == NULL || !s_pBar->IsShowing()) {
		return;
	}
	





	s_pBar->ResizeToContent();
	s_pBar->RefreshContent();
}

void SyncToMainFrame()
{
	CMainFrame* pFrm = (CMainFrame*)AfxGetMainWnd();
	if (pFrm == NULL) {
		return;
	}

	
	CWnd* pHost = pFrm->GetFloatHostView();

	
	if (s_pBar == NULL) {
		s_pContent = new CZoomContent;
		s_pBar = new amdfloat::CBar;
		CWnd* pWork = (pHost != NULL) ? pHost : pFrm->GetMDIClientAreaWnd();
		if (!s_pBar->Create(kRegKey, s_pContent, pFrm, pWork)) {
			delete s_pBar;
			s_pBar = NULL;
			delete s_pContent;
			s_pContent = NULL;
			return;
		}
	}

	
	s_pBar->SetParentView(pHost);
	if (pHost != NULL) {
		s_pBar->SetWorkArea(pHost);
	}
	else {
		s_pBar->SetWorkArea(pFrm->GetMDIClientAreaWnd());
	}

	
	{
		const CRect rcViewBar = pFrm->GetFloatHostToolBarPos(pHost);
		s_pBar->SetPreferredHeight(rcViewBar.IsRectEmpty() ? 0 : rcViewBar.Height());
	}

	
	if (s_bEverSynced && !s_bLastWant && s_bWant) {
		s_pBar->SetDismissedByUser(FALSE);
	}
	s_bLastWant = s_bWant;
	s_bEverSynced = TRUE;

	
	
	const BOOL bShow = (s_bWant && !s_pBar->IsDismissedByUser()
	                    && pFrm->IsDocViewShown()) ? TRUE : FALSE;

	if (!bShow) {
		s_pBar->Hide();
	}
	else {
		s_pBar->Show();
	}

	










	static BOOL s_bPaneGaveWay = FALSE;
	const BOOL bGaveWay = IsShowing();
	if (bGaveWay != s_bPaneGaveWay) {
		s_bPaneGaveWay = bGaveWay;
		pFrm->RelayoutToolPane();
	}
}

}   
