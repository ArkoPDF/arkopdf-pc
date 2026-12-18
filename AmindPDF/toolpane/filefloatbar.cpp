




#include "pch.h"

#include "filefloatbar.h"
#include "floatbar.h"
#include "maintoolpane.h"                  
#include "maintoolpane_btns.h"             
#include "../MainFrm.h"                    
#include "../pdfview.h"                    
#include "../SkinMgr/SkinMgr.h"
#include "../widgets/menu.h"               
#include "../Amd_Language.h"               
#include "../resource.h"                   

#include <json/json.h>
#include <sstream>

namespace amdfilebar
{





namespace
{

class CFileContent;


static CAmdEdt_TitleBtn* s_pFloatOpenBtn = NULL;
static CWnd*            s_pFloatHostForMenu = NULL;

static void _ShowFileMenuFloat(void* pOwner, int x_screen, int y_screen)
{
	CAmdEdt_ToolPane::ShowFileMenuAt((CWnd*)pOwner, x_screen, y_screen);
	
	
	if (s_pFloatOpenBtn != NULL) {
		s_pFloatOpenBtn->SetCheck(FALSE);
	}
	if (s_pFloatHostForMenu != NULL && s_pFloatHostForMenu->GetSafeHwnd() != NULL) {
		s_pFloatHostForMenu->Invalidate(FALSE);
	}
}

class CFileContent : public amdfloat::IContent
{
public:
	CFileContent() : m_pHost(NULL), m_bHover(FALSE), m_bCompact(TRUE),
	                 m_pBar(NULL), m_pGroup(NULL), m_pHoverBtn(NULL)
	{
		




		m_csLabel = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_TOOLGROUPTITLE_FILE);
	}
	virtual ~CFileContent()
	{
		if (m_pGroup != NULL) {
			delete m_pGroup;      
			m_pGroup = NULL;
		}
	}

	






	void SetCompact(BOOL b)
	{
		if (m_bCompact == b) {
			return;
		}
		m_bCompact = b;
		ResetHover();
		if (b) {
			EnsureLabel();
		}
		else {
			EnsureGroup();
		}
		if (m_pHost != NULL && m_pHost->GetSafeHwnd() != NULL) {
			m_pHost->Invalidate(FALSE);
		}
	}

	BOOL IsCompact() const { return m_bCompact; }

	
	void ApplyHiddenNames(const CStringArray& arrNames)
	{
		m_arrHidden.RemoveAll();
		m_arrHidden.Copy(arrNames);
		if (m_pGroup != NULL) {
			m_pGroup->ApplyHidden(m_arrHidden, NULL);
			if (m_pHost != NULL) {
				m_pHost->Invalidate(FALSE);
			}
		}
	}

	













	virtual BOOL Create(CWnd* pHost)
	{
		if (pHost == NULL) {
			return FALSE;
		}
		m_pHost = pHost;
		m_pBar = (amdfloat::CBar*)pHost;   
		s_pFloatHostForMenu = pHost;
		if (!m_bCompact) {
			EnsureGroup();
		}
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

		if (!m_bCompact) {
			EnsureGroup();
			if (m_pGroup == NULL) {
				return;
			}
			






			m_pGroup->SetBtnSpace(6);
			m_pGroup->SetStartPos(CPoint(0, 0), TRUE);
			CRect rcGroup = m_pGroup->GetRect();
			w = rcGroup.Width();
			h = rcGroup.Height();
			if (!m_rcContent.IsRectEmpty()) {
				
				
				m_pGroup->SetStartPos(m_rcContent.TopLeft(), TRUE);
				CRect rcNow = m_pGroup->GetRect();
				const int dy = (m_rcContent.Height() - rcNow.Height()) / 2;
				m_pGroup->SetStartPos(CPoint(m_rcContent.left, m_rcContent.top + dy), TRUE);
			}
			return;
		}

		
		CClientDC dc(m_pHost);
		Gdiplus::Graphics g(dc.GetSafeHdc());
		CAmdEdt_ToolPane::MeasureDropArrowWidget(g, m_csLabel, w, h);
	}

	virtual void Layout(const CRect& rcContent)
	{
		m_rcContent = rcContent;
		
		
		
		if (!m_bCompact && m_pGroup != NULL) {
			m_pGroup->SetStartPos(rcContent.TopLeft(), TRUE);
			CRect rcGroup = m_pGroup->GetRect();
			const int dy = (rcContent.Height() - rcGroup.Height()) / 2;
			if (dy != 0) {
				m_pGroup->SetStartPos(CPoint(rcContent.left, rcContent.top + dy), TRUE);
			}
		}
	}

	virtual void Draw(Gdiplus::Graphics& g, CDC* pDC, IPDF_WindowsDevice* pWinDC)
	{
		if (!m_bCompact) {
			EnsureGroup();
			EnsureGroupTexts();
			if (m_pGroup != NULL) {
				m_pGroup->DrawBtns(g, pDC, pWinDC);
			}
			return;
		}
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
		if (!m_bCompact) {
			EnsureGroup();
			return (m_pGroup != NULL && m_pGroup->GetBtn(pt) != NULL) ? TRUE : FALSE;
		}
		return m_rcLast.PtInRect(pt) ? TRUE : FALSE;
	}

	virtual BOOL IsDragArea(const CPoint& pt)
	{
		
		return HitTest(pt) ? FALSE : TRUE;
	}

	virtual void OnMouseMove(const CPoint& pt)
	{
		if (!m_bCompact) {
			EnsureGroup();
			if (m_pGroup == NULL) {
				return;
			}
			CAmdEdt_MainToolBtn* pBtn = (CAmdEdt_MainToolBtn*)m_pGroup->GetBtn(pt);
			if (pBtn != m_pHoverBtn) {
				if (m_pHoverBtn != NULL) {
					m_pHoverBtn->MouseLeave();
				}
				m_pHoverBtn = pBtn;
				if (m_pHoverBtn != NULL) {
					m_pHoverBtn->MouseHover();
				}
			}
			return;
		}
		SetHover(HitTest(pt));
	}

	virtual void OnMouseLeave()
	{
		if (!m_bCompact) {
			if (m_pHoverBtn != NULL) {
				m_pHoverBtn->MouseLeave();
				m_pHoverBtn = NULL;
			}
			return;
		}
		SetHover(FALSE);
	}

	virtual void OnLButtonDown(const CPoint& pt)
	{
		if (!m_bCompact) {
			EnsureGroup();
			CAmdEdt_MainToolBtn* pBtn = (m_pGroup != NULL)
				? (CAmdEdt_MainToolBtn*)m_pGroup->GetBtn(pt) : NULL;
			if (pBtn != NULL) {
				pBtn->LButtonDown(pt);   
			}
		}
	}

	virtual void OnLButtonUp(const CPoint& pt)
	{
		if (!m_bCompact) {
			EnsureGroup();
			CAmdEdt_MainToolBtn* pBtn = (m_pGroup != NULL)
				? (CAmdEdt_MainToolBtn*)m_pGroup->GetBtn(pt) : NULL;
			if (pBtn != NULL) {
				pBtn->LButtonUp(pt);     
				if (m_pHost != NULL) {
					m_pHost->Invalidate(FALSE);
				}
			}
			return;
		}
		if (m_pHost == NULL || !HitTest(pt)) {
			return;
		}
		CRect rcScreen = m_rcLast;
		m_pHost->ClientToScreen(&rcScreen);
		ShowFileMenu(rcScreen.left, rcScreen.bottom + 2);
		SetHover(FALSE);
	}

	virtual void UpdateToolTip(CMFCToolTipCtrl& tipCtrl)
	{
		
	}

	virtual void OnIdleUpdate()
	{
		
		if (!m_bCompact && m_pGroup != NULL) {
			for (int i = 0; i < m_pGroup->GetBtnCount(); i++) {
				CAmdEdt_TitleBtn* pBtn = m_pGroup->GetBtn(i);
				if (pBtn != NULL) {
					pBtn->DoUpdate();
				}
			}
		}
	}

	virtual void OnDismissedByUser()
	{
		
		SyncToMainFrame();
	}

	
	void ShowFileMenu(int x_screen, int y_screen)
	{
		if (m_pHost == NULL) {
			return;
		}
		





		CAmdEdt_Menu menu(m_pHost, IDR_MENU_FILE);
		menu.SetMinWidth(180);
		menu.SetItemHeight(CSkinMgr::Get()->m_nMenuItemHeight);

		
















		UINT uCmd = menu.TrackPopupMenu(TPM_LEFTALIGN | TPM_TOPALIGN | TPM_RETURNCMD,
		                                x_screen, y_screen, m_pHost);
		if (uCmd > 0) {
			CWnd* pMFrm = AfxGetMainWnd();
			if (pMFrm != NULL) {
				pMFrm->SendMessage(WM_COMMAND, uCmd);
			}
		}
		m_pHost->Invalidate(FALSE);
	}

private:
	







	void EnsureLabel()
	{
		if (!m_csLabel.IsEmpty()) {
			return;
		}
		m_csLabel = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_TOOLGROUPTITLE_FILE);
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

	void ResetHover()
	{
		if (m_pHoverBtn != NULL) {
			m_pHoverBtn->MouseLeave();
			m_pHoverBtn = NULL;
		}
		m_bHover = FALSE;
	}

	






	void EnsureGroup()
	{
		if (m_pGroup != NULL || m_pHost == NULL || m_pHost->GetSafeHwnd() == NULL) {
			return;
		}
		m_pGroup = new CAmdEdt_MainToolGroup(m_pHost, FALSE);
		CAmdEdt_ToolPane::LoadFileTools(m_pGroup, m_pHost, AfxGetMainWnd());
		
		
		
		
		
		m_pGroup->ApplyHidden(m_arrHidden, NULL);
		m_pGroup->SetBtnSpace(6);
		m_pGroup->ShowTitle(TRUE, FALSE);
		m_pGroup->SetGroupVisible(TRUE);

		
		
		CAmdEdt_TitleBtn* pOpen = m_pGroup->GetBtnByCmdID(IDM_FILE_OPEN);
		if (pOpen != NULL) {
			
			
			CString csTitle = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_TOOLGROUPTITLE_FILE);
			if (csTitle.IsEmpty()) {
				csTitle = L"File";
			}
			pOpen->SetText(csTitle);
			
			
			
			pOpen->SetMarginH(0);
			
			
			pOpen->SetDropAreaWidth(pOpen->GetDropAreaWidth() + 10);
			pOpen->SetShouMenuFunc(&_ShowFileMenuFloat);
			s_pFloatOpenBtn = pOpen;
		}
	}

	



	void EnsureGroupTexts()
	{
		if (m_pGroup == NULL) {
			return;
		}
		CAmdEdt_TitleBtn* pOpen = m_pGroup->GetBtnByCmdID(IDM_FILE_OPEN);
		if (pOpen == NULL) {
			return;
		}
		CString csCur;
		pOpen->GetText(csCur);
		CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_TOOLGROUPTITLE_FILE);
		if (cs.IsEmpty()) {
			cs = L"File";
		}
		
		if (!csCur.IsEmpty() && (csCur != L"File" || cs == L"File")) {
			return;
		}
		if (csCur == cs) {
			return;
		}
		pOpen->SetText(cs);
		CRect rcGroup = m_pGroup->GetRect();
		m_pGroup->SetStartPos(rcGroup.TopLeft(), TRUE);   
		if (m_pBar != NULL) {
			m_pBar->ResizeToContent();                    
		}
		if (m_pHost != NULL) {
			m_pHost->Invalidate(FALSE);
		}
	}

	CWnd*   m_pHost;
	CString m_csLabel;     
	BOOL    m_bHover;
	BOOL    m_bCompact;    
	amdfloat::CBar*        m_pBar;     
	CAmdEdt_MainToolGroup* m_pGroup;   
	CAmdEdt_MainToolBtn*   m_pHoverBtn;
	CStringArray           m_arrHidden;   
	CRect   m_rcContent;   
	CRect   m_rcLast;      
};






const LPCWSTR kRegKey = L"FileFloatBar";

amdfloat::CBar* s_pBar = NULL;
CFileContent*   s_pContent = NULL;

BOOL s_bWant = FALSE;         
BOOL s_bLastWant = FALSE;     
BOOL s_bEverSynced = FALSE;   
BOOL s_bPaneGaveWay = FALSE;  
BOOL s_bCompact = TRUE;       
CStringArray s_arrHidden;     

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
	const Json::Value& v = layout["file_group_float"];
	if (v.isBool()) {
		s_bWant = v.asBool() ? TRUE : FALSE;
	}
}

void Reset()
{
	s_bWant = FALSE;
}

void SetCompact(BOOL b)
{
	b = b ? TRUE : FALSE;
	if (s_bCompact == b) {
		return;
	}
	s_bCompact = b;
	if (s_pContent != NULL) {
		s_pContent->SetCompact(b);
	}
	if (s_pBar != NULL) {
		
		s_pBar->ResizeToContent();
	}
}

BOOL IsCompact()
{
	return s_bCompact;
}

void ApplyHiddenNames(const CStringArray& arrNames)
{
	s_arrHidden.RemoveAll();
	s_arrHidden.Copy(arrNames);
	if (s_pContent != NULL) {
		s_pContent->ApplyHiddenNames(s_arrHidden);
	}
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
	
	s_pFloatOpenBtn = NULL;
	s_pFloatHostForMenu = NULL;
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

void SyncToMainFrame()
{
	CMainFrame* pFrm = (CMainFrame*)AfxGetMainWnd();
	if (pFrm == NULL) {
		return;
	}

	
	CWnd* pHost = pFrm->GetFloatHostView();

	
	if (s_pBar == NULL) {
		s_pContent = new CFileContent;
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
		
		s_pContent->SetCompact(s_bCompact);
		s_pContent->ApplyHiddenNames(s_arrHidden);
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

	
	const BOOL bGaveWay = IsShowing();
	if (bGaveWay != s_bPaneGaveWay) {
		s_bPaneGaveWay = bGaveWay;
		pFrm->RelayoutToolPane();
	}
}

void ShowFileMenu(int x_screen, int y_screen)
{
	if (s_pContent != NULL) {
		s_pContent->ShowFileMenu(x_screen, y_screen);
	}
}

}   
