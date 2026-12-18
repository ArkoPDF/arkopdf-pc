




#include "pch.h"

#include "tabfloatbar.h"
#include "floatbar.h"
#include "floatbars.h"                     
#include "maintoolpane.h"                  
#include "maintoolpane_btns.h"             
#include "../titlebar/mainfrm_titlebtns.h" 
#include "../MainFrm.h"                    
#include "../pdfview.h"                    
#include "../SkinMgr/SkinMgr.h"
#include "../widgets/menu.h"               
#include "../Amd_Language.h"               
#include "../resource.h"                   

#include <json/json.h>
#include <sstream>

namespace amdtabbar
{





namespace
{





CAmdEdt_ToolPane* _Pane()
{
	CMainFrame* pFrm = (CMainFrame*)AfxGetMainWnd();
	return (pFrm != NULL) ? pFrm->GetToolPane() : NULL;
}


void RefreshBarAfterLabelChange();

class CTabContent : public amdfloat::IContent
{
public:
	CTabContent() : m_pHost(NULL), m_bHover(FALSE)
	{
		









		EnsureLabel();
	}
	virtual ~CTabContent() {}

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
		EnsureLabel();   
		if (m_pHost == NULL || m_pHost->GetSafeHwnd() == NULL) {
			return;
		}
		
		
		CClientDC dc(m_pHost);
		Gdiplus::Graphics g(dc.GetSafeHdc());
		CAmdEdt_ToolPane::MeasureDropArrowWidget(g, m_csLabel, w, h);
	}

	virtual void Layout(const CRect& rcContent)
	{
		m_rcContent = rcContent;
	}

	virtual void Draw(Gdiplus::Graphics& g, CDC* pDC, IPDF_WindowsDevice* pWinDC)
	{
		EnsureLabel();
		





		CRect rcArea = m_rcContent;
		if (rcArea.IsRectEmpty() && m_pHost != NULL && m_pHost->GetSafeHwnd() != NULL) {
			m_pHost->GetClientRect(&rcArea);
		}
		
		
		CRect rcOut;
		CAmdEdt_ToolPane::DrawDropArrowWidget(g, pWinDC, rcArea, 0, m_csLabel,
		                                      m_bHover, rcOut);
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
		ShowGroupsMenu(rcScreen);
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
	










	void ShowGroupsMenu(const CRect& rcAnchorScreen)
	{
		CAmdEdt_ToolPane* pPane = _Pane();
		if (pPane == NULL || m_pHost == NULL) {
			return;
		}
		CAmdEdt_MainToolGroup* pGroup = pPane->GetTabGroup();
		if (pGroup == NULL) {
			return;   
		}

		CAmdEdt_Menu menu(m_pHost, 0);   
		menu.SetItemHeight(CSkinMgr::Get()->m_nMenuItemHeight);
		menu.SetMinWidth(140);

		const int nBtns = pGroup->GetBtnCount();
		const int iCur = pPane->GetCurSelGroup();
		for (int i = 0; i < nBtns; i++) {
			CAmdEdt_TitleBtn* pBtn = pGroup->GetBtn(i);
			
			if (pBtn == NULL || !pBtn->IsVisible()) {
				continue;
			}
			CString csTitle;
			pBtn->GetText(csTitle);
			if (csTitle.IsEmpty()) {
				continue;   
			}
			menu.AppendMenuItem(csTitle, (UINT)pBtn->GetCmdID());
			if (i == iCur) {
				menu.SetItemCheck((UINT)pBtn->GetCmdID(), TRUE);
			}
		}

		UINT uCmd = menu.TrackPopupMenu(TPM_LEFTALIGN | TPM_TOPALIGN | TPM_RETURNCMD,
		                                rcAnchorScreen.left, rcAnchorScreen.bottom + 2, m_pHost);
		if (uCmd == 0) {
			return;
		}

		
		for (int i = 0; i < nBtns; i++) {
			CAmdEdt_TitleBtn* pBtn = pGroup->GetBtn(i);
			if (pBtn != NULL && (UINT)pBtn->GetCmdID() == uCmd) {
				pPane->ClickTab(i);
				
				EnsureLabel();
				RefreshBarAfterLabelChange();
				break;
			}
		}
	}

	






	void EnsureLabel()
	{
		CAmdEdt_ToolPane* pPane = _Pane();
		CAmdEdt_MainToolGroup* pGroup = (pPane != NULL) ? pPane->GetTabGroup() : NULL;
		if (pGroup != NULL) {
			const int iCur = pPane->GetCurSelGroup();
			if (iCur >= 0 && iCur < pGroup->GetBtnCount()) {
				CAmdEdt_TitleBtn* pBtn = pGroup->GetBtn(iCur);
				if (pBtn != NULL) {
					CString cs;
					pBtn->GetText(cs);
					if (!cs.IsEmpty()) {
						m_csLabel = cs;
						return;
					}
				}
			}
		}
		if (m_csLabel.IsEmpty()) {
			m_csLabel = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_FLOATBAR_TOOLS);
		}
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

	CWnd*   m_pHost;
	CString m_csLabel;     
	BOOL    m_bHover;
	CRect   m_rcContent;   
	CRect   m_rcLast;      
};






const LPCWSTR kRegKey = L"TabFloatBar";

amdfloat::CBar* s_pBar = NULL;
CTabContent*    s_pContent = NULL;

BOOL s_bWant = FALSE;         
BOOL s_bLastWant = FALSE;     
BOOL s_bEverSynced = FALSE;   





void RefreshBarAfterLabelChange()
{
	if (s_pBar != NULL) {
		s_pBar->ResizeToContent();
	}
	SyncToMainFrame();
	







	amdfloatbars::RefitActiveToolbar();
}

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
	const Json::Value& v = layout["tab_group_float"];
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
		s_pContent = new CTabContent;
		s_pBar = new amdfloat::CBar;
		CWnd* pParent = (pHost != NULL) ? pHost : pFrm;   
		CWnd* pWork   = (pHost != NULL) ? pHost : pFrm->GetMDIClientAreaWnd();
		if (!s_pBar->Create(kRegKey, s_pContent, pParent, pWork)) {
			delete s_pBar;
			s_pBar = NULL;
			delete s_pContent;
			s_pContent = NULL;
			return;
		}
	}

	



	if (pHost != NULL) {
		s_pBar->SetParentView(pHost);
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
