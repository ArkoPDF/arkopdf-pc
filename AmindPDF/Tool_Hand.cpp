#include "pch.h"

#include "Tool_Hand.h"
#include "internalSDK/iAmdEdt_App.h"
#include "internalSDK/iAmdEdt_Document.h"
#include "internalSDK/iAmdEdt_Names.h"
#include "internalSDK/iAmdEdt_PageView.h"

#include "textpage/tool_seltext.h"
#include "Resource.h"

static BOOL _IsTextCanSel(iAmdEdt_PageView* pPageView, const CPoint& point)
{
	IPDF_PageText* pPageText = pPageView->GetPageText();
	if (NULL == pPageText) {
		return 0;
	}
	PDSDK_FloatPoint pt;
	pt.x = pt.y = -1;
	pPageView->ViewToPDF(point, pt);
	int iCurChar = pPageText->GetCaret(&pt, 10.f, 10.f);
	return iCurChar >= 0;
}

CAmdEdt_HandTool::CAmdEdt_HandTool()
{
	m_ptLBtnDown = CPoint(0, 0);
	m_ptCurMouse = CPoint(0, 0);
	m_bMovePage = FALSE;
	m_bTextSelectMode = FALSE;
	m_bPicSelectMode = FALSE;
	m_bSelecting = FALSE;
	m_pTextSelTool = NULL;
}

CAmdEdt_HandTool::~CAmdEdt_HandTool()
{
	if (m_pTextSelTool) {
		m_pTextSelTool->Destroy();
		m_pTextSelTool = NULL;
	}
}








BOOL             CAmdEdt_HandTool::OnSetCursor(CWnd* pWnd, CPoint& point, UINT message)
{
	
	return TRUE;
}
void				CAmdEdt_HandTool::Init(iAmdEdt_App* pApp)
{
	m_pAmdApp = pApp;

}


void             CAmdEdt_HandTool::Destroy()
{
	if (m_pTextSelTool) {

		m_pTextSelTool = NULL;
	}
}

const char*		CAmdEdt_HandTool::GetName()
{
	return TNAME_HAND;
}

const wchar_t*		CAmdEdt_HandTool::Tool_GetLabel()
{
	return L"Click to drag pages";
}



void		CAmdEdt_HandTool::OnActivate(BOOL bPersistent)
{
	
	
	
	
}

void		CAmdEdt_HandTool::OnDeactivate(iAmdEdt_Tool* pWillActiveTool)
{

}


BOOL			CAmdEdt_HandTool::OnKeyDown(UINT nKeyCode, UINT nFlags)
{
	return FALSE;
}

BOOL		CAmdEdt_HandTool::OnKeyUp(UINT nKeyCode, UINT nFlags)
{
	return FALSE;
}

BOOL		CAmdEdt_HandTool::OnChar(UINT nKeyCode, UINT nFlags)
{
	return FALSE;
}

void				CAmdEdt_HandTool::OnLeavePage(iAmdEdt_PageView* pPageView)
{

}

BOOL				CAmdEdt_HandTool::IsEnabled()
{
	return TRUE;
}

BOOL		CAmdEdt_HandTool::OnLButtonDown(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point)
{
	if (!pPageView) {
		return FALSE;
	}
	m_ptLBtnDown = point;
	if (_IsTextCanSel(pPageView, point)) {
		if (!m_pTextSelTool) {
			
			
			m_pTextSelTool = m_pAmdApp->GetTool(TNAME_SELECTTEXT);
		}
		m_pTextSelTool->OnLButtonDown(pPageView, nFlags, point);
	}
	else {
		if (m_pTextSelTool) {
			m_pTextSelTool->OnLButtonDown(pPageView, nFlags, point);
			
			m_pTextSelTool = NULL;
		}
		Hand_LButtonDown(pPageView, nFlags, point);
	}
	
	return TRUE;
}

void	CAmdEdt_HandTool::Hand_LButtonDown(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point)
{

	




	this->m_bMovePage = TRUE;       
	::SetCursor(AfxGetApp()->LoadCursor(IDC_CUR_CATCH)); 
	this->m_ptCurMouse = point; 


}


void	CAmdEdt_HandTool::Hand_LButtonUp(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point)
{
	::ReleaseCapture();
	if (this->m_bMovePage)
	{
		::SetCursor(AfxGetApp()->LoadCursor(IDC_CUR_HAND));
		this->m_bMovePage = FALSE; 			
	}
	
}
void	CAmdEdt_HandTool::Hand_RButtonDown(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point)
{


}

void     CAmdEdt_HandTool::Hand_MouseMove(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point)
{
	iAmdEdt_PageContainView* pView = pPageView->GetContainView();
	if (this->m_bMovePage){
		::SetCursor(AfxGetApp()->LoadCursor(IDC_CUR_CATCH));
	
		pView->MovePage(point, m_ptCurMouse);
		m_ptCurMouse = point;
	}
	else{
		CRect rcHScrollBar = pView->GetHScrollBarRect();
		CRect rcVScrollBar = pView->GetVScrollBarRect();
		if (rcHScrollBar.PtInRect(point) || rcVScrollBar.PtInRect(point)) {
			::SetCursor(::LoadCursor(NULL, IDC_ARROW));
		}
		else {
			::SetCursor(AfxGetApp()->LoadCursor(IDC_CUR_HAND));
		}
		
	}
}

BOOL		CAmdEdt_HandTool::OnLButtonUp(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point)
{
	if (m_pTextSelTool) {
		m_pTextSelTool->OnLButtonUp(pPageView, nFlags, point);
	}
	else {
		Hand_LButtonUp(pPageView, nFlags, point);
	}
	
	return TRUE;
}

BOOL		CAmdEdt_HandTool::OnLButtonDblClk(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point)
{
	if (_IsTextCanSel(pPageView, point)) {
		if (m_pTextSelTool) {
			m_pTextSelTool->OnLButtonDblClk(pPageView, nFlags, point);
		}
	}
	return FALSE;
}

BOOL				CAmdEdt_HandTool::OnMouseHover(iAmdEdt_PageView* pPageView, const CPoint& point)
{
	
	return TRUE;
}

BOOL		CAmdEdt_HandTool::OnMouseMove(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point)
{

	if (!pPageView) {
		return FALSE;
	}

	if (m_pTextSelTool && m_pTextSelTool->IsProcessing()) {
		m_pTextSelTool->OnMouseMove(pPageView, nFlags, point);
	}
	else {
		
		if (_IsTextCanSel(pPageView, point)) {
			::SetCursor(::LoadCursor(NULL, IDC_IBEAM));

		}
		else {
			Hand_MouseMove(pPageView, nFlags, point);
		}
	}

	
		
	
	return TRUE;
}
BOOL	CAmdEdt_HandTool::OnRButtonDown(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point)
{
	if (!pPageView) {
		return FALSE;
	}
		
	if (m_pTextSelTool) {
	BOOL b = m_pTextSelTool->OnRButtonDown(pPageView, nFlags, point);
		if (b) {
			return TRUE;
		}
	}
	Hand_RButtonDown(pPageView, nFlags, point);

	return TRUE;
}

BOOL	CAmdEdt_HandTool::OnRButtonUp(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point)
{
	if (m_pTextSelTool) {
	BOOL b = m_pTextSelTool->OnRButtonUp(pPageView, nFlags, point);
		if (b) {
			return TRUE;
		}
	}
BOOL bPtInRect = FALSE;
	return FALSE;
}

BOOL	CAmdEdt_HandTool::OnRButtonDblClk(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point)
{

	return FALSE;
}

BOOL	CAmdEdt_HandTool::OnMouseWheel(iAmdEdt_PageView* pPageView, UINT nFlags, short zDelta, const CPoint& point)
{
	if (m_pTextSelTool) {
		BOOL b = m_pTextSelTool->OnMouseWheel(pPageView, nFlags, zDelta, point);
		if (b) {
			return TRUE;
		}
	}

	if (!m_bTextSelectMode && !m_bSelecting)
		::SetCursor(AfxGetApp()->LoadCursor(IDC_CUR_HAND));
	return FALSE;
}


BOOL	CAmdEdt_HandTool::Tool_OnCommand(UINT nCmdId)
{
	return FALSE;
}

BOOL	CAmdEdt_HandTool::Tool_OnUpdateCmdUI(UINT nCmdId, CCmdUI* pCmdUI)
{
	return FALSE;
}



BOOL		CAmdEdt_HandTool::IsProcessing()
{
	if (m_pTextSelTool) {
		return m_pTextSelTool->IsProcessing();
	}
	if (m_bMovePage || m_bSelecting)
		return TRUE;
	else
		return FALSE;
}


iAmdEdt_MousePointHandler*		CAmdEdt_HandTool::GetMousePointHandler()
{
	return m_pAmdApp->GetMousePointHandlerByType(MPTH_NAME_BASE);
}


int CAmdEdt_HandTool::DoCopy(iAmdEdt_PageView* pPageView)
{
	if (m_pTextSelTool) {
		return m_pTextSelTool->DoCopy(pPageView);
	}
	return 0;
}
int CAmdEdt_HandTool::DoCut(iAmdEdt_PageView* pPageView) { return 0; }
int CAmdEdt_HandTool::DoReplace(iAmdEdt_PageView* pPageView) { return 0; }
int CAmdEdt_HandTool::DoDelete(iAmdEdt_PageView* pPageView) { return 0; }
int CAmdEdt_HandTool::DoPaste(iAmdEdt_PageView* pPageView) { return 0; }
int CAmdEdt_HandTool::DoCommand(iAmdEdt_PageView* pPageView, UINT nCmd) 
{
	if (m_pTextSelTool) {
		return m_pTextSelTool->DoCommand(pPageView, nCmd);
	}
	return 0;
}
void CAmdEdt_HandTool::OnAppMinimized(iAmdEdt_PageView* pPageView)
{
	if (m_pTextSelTool) {
		m_pTextSelTool->OnAppMinimized(pPageView);
	}
}

void CAmdEdt_HandTool::OnDocDeActive(iAmdEdt_Document* pDoc) {
	if (m_pTextSelTool) {
		iAmdEdt_DocumentEvent* p = (iAmdEdt_DocumentEvent*)m_pTextSelTool;
		p->OnDocDeActive(pDoc);
	}
}
