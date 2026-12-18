#include "pch.h"
#include "../AmindPDF.h"
#include "../Amd_Language.h"
#include "maintoolpane.h"
#include "maintoolpane_btns.h"
#include "../titlebar/mainfrm_titlebtns.h"
#include "../titlebar/mainfrm_titletabbar.h"

#include "../Utilities.h"
#include "../MainFrm.h"
#include "../ui_style.h"
#include "../SkinMgr/SkinMgr.h"
#include "../widgets/menu.h"
#include "../Plugin/plugin_ui.h"        
#include "../Plugin/plugin_registry.h"
#include "customtoolbar.h"              
#include "filefloatbar.h"               
#include "zoomfloatbar.h"               
#include "tabfloatbar.h"                
#include "../AuthCpp/CUiConfigState.h"  
#include "../pdfview.h"


static void _ApplyMainTabTheme(CAmdEdt_MainToolGroup* pGroup);



IMPLEMENT_DYNAMIC(CAmdEdt_Rebar, CMFCReBar)

BEGIN_MESSAGE_MAP(CAmdEdt_Rebar, CMFCReBar)
	ON_WM_NCPAINT()
	ON_WM_ERASEBKGND()
	ON_WM_PAINT()
	ON_WM_SIZE()
END_MESSAGE_MAP()

CSize CAmdEdt_Rebar::CalcFixedLayout(BOOL bStretch, BOOL bHorz)
{
	return CSize(65535, m_nHeight);
}
void CAmdEdt_Rebar::OnPaint()
{
	CPaintDC dc(this);
	CRect rcClient;
	this->GetClientRect(rcClient);
	
	dc.FillSolidRect(rcClient, CSkinMgr::Get()->m_clrToolPaneBg.ToCOLORREF());
	
















	
	CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();
	if (pMFrm) {
		CAmdEdt_TabMgr* pTabMgr = pMFrm->GetTabMgr();
		if (pTabMgr) {
			CAmdEdt_Tab* pTab = pTabMgr->GetCurSelTab();
			if (pTab) {
				CRect rcTab;
				pTab->GetRect(rcTab);
				CRect rcOver = rcTab;
				rcOver.left -= 8;
				rcOver.right -= 7;
				rcOver.top = 0;
				rcOver.bottom = rcOver.top + 4;
				
				dc.FillSolidRect(rcOver, CSkinMgr::Get()->m_clrTabSel.ToCOLORREF());
			}
		}
	}
}
void CAmdEdt_Rebar::OnNcPaint()
{
	CWindowDC dc(this);
	CRect rcWnd;
	this->GetWindowRect(rcWnd);
	rcWnd.OffsetRect(-rcWnd.left, -rcWnd.top);
	CRect rcClient;
	this->GetClientRect(rcClient);


	dc.ExcludeClipRect(rcClient);
	dc.FillSolidRect(rcWnd, CSkinMgr::Get()->m_clrToolPaneBg.ToCOLORREF());

	
	Gdiplus::Graphics g(dc.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	int nBottom = rcWnd.bottom - 1;
	GraphicsPath path;
	path.AddLine((float)rcWnd.left, (float)nBottom, (float)rcWnd.right, (float)nBottom);
	Pen penBorder(CSkinMgr::Get()->m_clrNavBarBorder, 1);
	g.DrawPath(&penBorder, &path);
}
BOOL CAmdEdt_Rebar::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;
}
void CAmdEdt_Rebar::OnSize(UINT nType, int cx, int cy) {
	CMFCReBar::OnSize(nType, cx, cy);

	if (cx == 0 || cy == 0)
		return;

}
CString _GetRegPath(LPCTSTR lpszPostFix, LPCTSTR lpszProfileName)
{
	ASSERT(lpszPostFix != NULL);

	CString strReg;

	if (lpszProfileName != NULL &&
		lpszProfileName[0] != 0)
	{
		strReg = lpszProfileName;
	}
	else
	{
		CWinApp* pApp = AfxGetApp();
		ASSERT_VALID(pApp);

		if (pApp->m_pszRegistryKey == NULL ||
			pApp->m_pszProfileName == NULL)
		{
			TRACE(_T("_GetRegPath error: please call SetRegistryKey in your application InitInstance\n"));
			return strReg;
		}

		strReg = _T("SOFTWARE\\");

		CString strRegKey = pApp->m_pszRegistryKey;
		if (!strRegKey.IsEmpty())
		{
			strReg += strRegKey;
			strReg += _T("\\");
		}

		strReg += pApp->m_pszProfileName;
		strReg += _T("\\");
		strReg += lpszPostFix;
		strReg += _T("\\");
	}

	return strReg;
}

BOOL CAmdEdt_Rebar::LoadState(LPCTSTR lpszProfileName, int nIndex, UINT uiID)
{
	CString strProfileName = ::_GetRegPath(L"AmdMToolBar", lpszProfileName);
	CString strSection = strProfileName + L"AmdMToolBar";
	
























	
	return TRUE;
}

BOOL CAmdEdt_Rebar::SaveState(LPCTSTR lpszProfileName, int nIndex, UINT uiID)
{
	CString strProfileName = ::_GetRegPath(L"AmdMToolBar", lpszProfileName);
	CString strSection = strProfileName + L"AmdMToolBar";
	







































	return TRUE;
}















static BOOL _IsFileGroupFloating()
{
	return amdfilebar::IsShowing();
}










static BOOL _IsZoomWidgetFloating()
{
	return amdmzoombar::IsShowing();
}
















static BOOL _IsTabGroupFloating()
{
	return amdtabbar::IsShowing();
}

















static BOOL _IsPaneContentAllFloating()
{
	return (_IsFileGroupFloating() && _IsTabGroupFloating() && _IsZoomWidgetFloating()) ? TRUE : FALSE;
}



IMPLEMENT_DYNAMIC(CAmdEdt_ToolPane, CWnd)
BEGIN_MESSAGE_MAP(CAmdEdt_ToolPane, CWnd)
	ON_WM_CREATE()
	ON_WM_DESTROY()
	ON_WM_PAINT()
	ON_WM_SIZE()
	ON_WM_LBUTTONUP()
	ON_WM_LBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_WM_RBUTTONDOWN()
	ON_WM_RBUTTONUP()

	ON_MESSAGE(WM_IDLEUPDATECMDUI, OnIdleUpdateCmdUI)
	ON_MESSAGE(WM_MOUSELEAVE, OnMouseLeave)
	ON_MESSAGE(WM_MOUSEHOVER, OnMouseHover)
	ON_WM_CANCELMODE()
	
	
	
	
	ON_MESSAGE(WM_UICONFIG_CHANGED, OnUiConfigChanged)
END_MESSAGE_MAP()













void CAmdEdt_ToolPane::CommitPaneHeight(const CRect& rcClient)
{
	if (m_pDockedPane == NULL) {
		return;
	}
	m_pDockedPane->SetToolsHeight(m_nHeight);

	
	
	static int s_nLastToolsHeight = -1;
	if (s_nLastToolsHeight != m_nHeight) {
		s_nLastToolsHeight = m_nHeight;
		CFrameWnd* pFrm = GetParentFrame();
		if (pFrm != NULL) {
			pFrm->RecalcLayout();
		}
	}

	if (rcClient.Height() < m_nHeight) {
		CRect rcThis;
		GetWindowRect(rcThis);
		rcThis.bottom = rcThis.top + m_nHeight;
		m_pDockedPane->ScreenToClient(rcThis);
		MoveWindow(rcThis);
	}
}

void CAmdEdt_ToolPane::LayoutCustomRow(int nTopBottom)
{
	if (m_pCustomRow == NULL) {
		return;
	}
	const BOOL bRowVisible = !CUiConfigState::UserRowHidden()
		&& m_pCustomRow->GetBtnCount() > 0;
	if (!bRowVisible) {
		m_pCustomRow->SetGroupVisible(FALSE);
		return;
	}

	const int nMarginX = 8;
	const int nMarginTop = 6;
	const int nRowGap = 6;
	const int nBtnSpace = 6;
	const int yRow = (nTopBottom > 0) ? nTopBottom + nRowGap : nMarginTop;

	CRect rcClient;
	GetClientRect(rcClient);
	m_pCustomRow->SetBtnSpace(nBtnSpace);
	m_pCustomRow->SetPaneBottom(rcClient.bottom);
	m_pCustomRow->SetGroupVisible(TRUE);

	









	m_pCustomRow->SetStartPos(CPoint(0, yRow), TRUE);
	const int nGroupW = m_pCustomRow->GetRect().Width();
	int nStartX = nMarginX;
	const int nAlign = amdcustom::RowAlign();
	if (nAlign == 1)
	{
		nStartX = (rcClient.Width() - nGroupW) / 2;
	}
	else if (nAlign == 2)
	{
		





		
		
		const int nRightReserve = ZoomAreaWidth() + 24;
		nStartX = rcClient.Width() - nRightReserve - nGroupW;
	}
	if (nStartX < nMarginX)
	{
		nStartX = nMarginX;
	}
	m_pCustomRow->SetStartPos(CPoint(nStartX, yRow), TRUE);

	
	const int nBtns = m_pCustomRow->GetBtnCount();
	for (int i = 0; i < nBtns; ++i) {
		CAmdEdt_TitleBtn* pBtn = m_pCustomRow->GetBtn(i);
		if (pBtn == NULL || !pBtn->IsVisible()) {
			continue;
		}
		CRect rcBtn;
		pBtn->GetRect(rcBtn);
		m_TipCtrl.AddTool(this, pBtn->GetTip(), rcBtn, pBtn->GetCmdID());
	}
}

void CAmdEdt_ToolPane::SyncCustomRow()
{
	if (m_pCustomRow == NULL) {
		return;
	}

	
	m_pCurMouseOverBtn = NULL;
	delete m_pCustomRow;
	m_pCustomRow = new CAmdEdt_MainToolGroup(this, FALSE);
	m_pCustomRow->SetGroupVisible(FALSE);

	if (!amdcustom::IsRowMode() || CUiConfigState::UserRowHidden()) {
		return;
	}

	CAmdEdt_PDFView* pView = DYNAMIC_DOWNCAST(CAmdEdt_PDFView, m_pCmdTargetWnd);
	if (pView == NULL) {
		CMainFrame* pFrm = DYNAMIC_DOWNCAST(CMainFrame, AfxGetMainWnd());
		if (pFrm != NULL) {
			pView = pFrm->GetActivePDFView();
		}
	}
	if (pView == NULL) {
		return;   
	}

	CMainToolbar* pSource = pView->GetMainToolbar();
	if (pSource == NULL) {
		return;   
	}

	amdcustom::BuildRow(this, m_pCustomRow, pSource, pView);
}

LRESULT CAmdEdt_ToolPane::OnUiConfigChanged(WPARAM , LPARAM )
{
	amdcustom::SyncTab(m_pEditGroup, this, AfxGetMainWnd(), &m_fontMainBar);
	SyncCustomRow();
	_ApplyMainTabTheme(m_pEditGroup);

	










	return 0;
}

void CAmdEdt_ToolPane::OnCancelMode()
{

}
CAmdEdt_ToolPane::CAmdEdt_ToolPane()
{
	m_pFileGroup = NULL;

	m_pEditGroup = NULL;
	m_pCustomRow = NULL;


	



	m_pCurMouseOverBtn = NULL;
	m_pCurSelBtn = NULL;
	m_uStatus = 0;


	m_nHeight = 0;
	m_pDockedPane = NULL;
	m_pCmdTargetWnd = NULL;
	m_iCurSelGroup = 0;

	m_bInZoomBtn = FALSE;


	m_bCanDraw = FALSE;

}
CAmdEdt_ToolPane::~CAmdEdt_ToolPane()
{
	if (m_pFileGroup) {
		delete m_pFileGroup;
	}



	if (m_pEditGroup) {
		delete m_pEditGroup;
	}
	if (m_pCustomRow) {
		delete m_pCustomRow;
	}
















	
}
void CAmdEdt_ToolPane::SetMainToolGroupChecked(UINT uGroupID)
{
	int nBtns = m_pEditGroup->GetBtnCount();
	for (int i = 0; i < nBtns; i++) {
		CAmdEdt_MainToolBtn* pBtn = (CAmdEdt_MainToolBtn*)m_pEditGroup->GetBtn(i);
		if (pBtn) {
			pBtn->SetCheck(uGroupID == pBtn->GetCmdID());
		}
	}
}

void CAmdEdt_ToolPane::ApplyHidden(const CStringArray& arrNames, CStringArray* pArrUnknown)
{
	
	
	
	if (m_pFileGroup != NULL) {
		m_pFileGroup->ApplyHidden(arrNames, pArrUnknown);
	}
	if (m_pCustomRow != NULL) {
		m_pCustomRow->ApplyHidden(arrNames, pArrUnknown);
	}
	if (m_pEditGroup != NULL) {
		m_pEditGroup->ApplyHidden(arrNames, pArrUnknown);

		




























		amdcustom::SyncTab(m_pEditGroup, this, AfxGetMainWnd(), &m_fontMainBar);
	_ApplyMainTabTheme(m_pEditGroup);
	}

	








	if (m_pCurSelBtn == NULL || !m_pCurSelBtn->IsVisible()) {
		SelectFirstVisibleTab();
	}
}








int CAmdEdt_ToolPane::SelectFirstVisibleTab()
{
	if (m_pEditGroup == NULL) {
		return -1;
	}
	const int nBtns = m_pEditGroup->GetBtnCount();

	




















	if (amdcustom::Has()) {
		for (int i = 0; i < nBtns; i++) {
			CAmdEdt_MainToolBtn* pBtn = (CAmdEdt_MainToolBtn*)m_pEditGroup->GetBtn(i);
			if (pBtn == NULL || !pBtn->IsVisible() || pBtn->GetCmdID() != amdcustom::TabId()) {
				continue;
			}
			SetCurSelBtn(pBtn);
			m_iCurSelGroup = i;
			theApp.OnSelectMainToolGroup((UINT)i);
			return i;
		}
	}

	for (int i = 0; i < nBtns; i++) {
		CAmdEdt_MainToolBtn* pBtn = (CAmdEdt_MainToolBtn*)m_pEditGroup->GetBtn(i);
		if (pBtn == NULL || !pBtn->IsVisible()) {
			continue;
		}
		SetCurSelBtn(pBtn);                     
		m_iCurSelGroup = i;
		theApp.OnSelectMainToolGroup((UINT)i);  
		return i;
	}
	
	return -1;
}

void CAmdEdt_ToolPane::SelectMainToolGroup(int iBtn)
{
	if (m_pEditGroup == NULL || iBtn < 0 || iBtn >= m_pEditGroup->GetBtnCount()) {
		return;
	}
	CAmdEdt_MainToolBtn* pBtn = (CAmdEdt_MainToolBtn*)m_pEditGroup->GetBtn(iBtn);
	
	
	if (pBtn == NULL || !pBtn->IsVisible()) {
		return;
	}

	
	
	
	if (m_pCurSelBtn != NULL && m_pCurSelBtn != pBtn) {
		m_pCurSelBtn->SetCheck(FALSE);
		
		if (m_pCurSelBtn->GetCmdID() != ID_MBTN_VIEW_GROUP
		    && pBtn->GetCmdID() == ID_MBTN_VIEW_GROUP) {
			theApp.SetCurTool(TNAME_HAND, TRUE);
		}
	}
	m_pCurSelBtn = pBtn;
	pBtn->SetCheck(TRUE);
	m_iCurSelGroup = iBtn;

	








































	if (iBtn >= 7) {
		CWnd* pMFrm = AfxGetMainWnd();
		if (pMFrm != NULL) {
			pMFrm->SendMessage(WM_COMMAND, ID_MBTN_VIEW_GROUP, 0);
		}
	}

	
	theApp.OnSelectMainToolGroup(iBtn);
}

void CAmdEdt_ToolPane::ClickTab(int iBtn)
{
	if (m_pEditGroup == NULL || iBtn < 0 || iBtn >= m_pEditGroup->GetBtnCount()) {
		return;
	}
	CAmdEdt_MainToolBtn* pBtn = (CAmdEdt_MainToolBtn*)m_pEditGroup->GetBtn(iBtn);
	if (pBtn == NULL || !pBtn->IsVisible()) {
		return;
	}

	SelectMainToolGroup(iBtn);

	









	const CPoint ptEmpty(-1, -1);
	pBtn->LButtonDown(ptEmpty);
	pBtn->LButtonUp(ptEmpty);

	Invalidate();
}

CAmdEdt_MainToolBtn* CAmdEdt_ToolPane::HitTestBtns(const CPoint& point)
{
	
	
	
	if (CUiConfigState::MainRowHidden()) {
		if (m_pCustomRow != NULL && m_pCustomRow->IsVisible()
		    && !CUiConfigState::UserRowHidden()) {
			CAmdEdt_MainToolBtn* pRowBtn = (CAmdEdt_MainToolBtn*)m_pCustomRow->GetBtn(point);
			if (pRowBtn != NULL && pRowBtn->IsVisible()) {
				return pRowBtn;
			}
		}
		return NULL;
	}

	
	CAmdEdt_MainToolGroup* arr[] = {m_pFileGroup, m_pEditGroup };
	int nBars = sizeof(arr) / sizeof(CAmdEdt_MainToolGroup*);
	for (int i = 0; i < nBars; i++) {
		CAmdEdt_MainToolGroup* pGroup = arr[i];
		
		
		
		
		if (pGroup == m_pFileGroup && _IsFileGroupFloating()) {
			continue;
		}
		
		if (pGroup == m_pEditGroup && _IsTabGroupFloating()) {
			continue;
		}
		int nBtns = pGroup->GetBtnCount();
		CAmdEdt_MainToolBtn* pBtn = (CAmdEdt_MainToolBtn*)pGroup->GetBtn(point);
		if (pBtn && pBtn->IsVisible()) {
			return pBtn;
		}

	}
	
	
	if (_IsTabGroupFloating()) {
		return NULL;
	}
	
	int nBtns = m_pEditGroup->GetBtnCount();
	for (int i = 0; i < nBtns; i++) {
		CAmdEdt_MainToolBtn* pBtn = (CAmdEdt_MainToolBtn*)m_pEditGroup->GetBtn(i);
		if (pBtn) {
			CAmdEdt_ToolBtnGroup* pSubBtns = pBtn->GetSubBtns();
			if (pSubBtns && pSubBtns->IsVisible()) {
				return (CAmdEdt_MainToolBtn*)pSubBtns->GetBtn(point);
			}
		}
	}

	
	if (m_pCustomRow != NULL && m_pCustomRow->IsVisible()
	    && !CUiConfigState::UserRowHidden()) {
		CAmdEdt_MainToolBtn* pRowBtn = (CAmdEdt_MainToolBtn*)m_pCustomRow->GetBtn(point);
		if (pRowBtn != NULL && pRowBtn->IsVisible()) {
			return pRowBtn;
		}
	}
	return NULL;
}
CAmdEdt_MainToolBtn* CAmdEdt_ToolPane::HitTestBtn(CPoint point, CAmdEdt_MainToolGroup*& pGroup, int& iBtn)
{
	if (CUiConfigState::MainRowHidden()) {
		if (m_pCustomRow != NULL && m_pCustomRow->IsVisible()
		    && !CUiConfigState::UserRowHidden()) {
			CAmdEdt_MainToolBtn* pRowBtn = (CAmdEdt_MainToolBtn*)m_pCustomRow->GetBtn(point);
			if (pRowBtn != NULL && pRowBtn->IsVisible()) {
				pGroup = m_pCustomRow;
				const int nRowBtns = m_pCustomRow->GetBtnCount();
				for (int k = 0; k < nRowBtns; ++k) {
					if (m_pCustomRow->GetBtn(k) == pRowBtn) {
						iBtn = k;
						break;
					}
				}
				return pRowBtn;
			}
		}
		return NULL;
	}
	
	CAmdEdt_MainToolGroup* arr[] = { m_pFileGroup, m_pEditGroup };
	int nBars = sizeof(arr) / sizeof(CAmdEdt_MainToolGroup*);
	for (int i = 0; i < nBars; i++) {
		CAmdEdt_MainToolGroup* p = arr[i];
		
		if (p == m_pFileGroup && _IsFileGroupFloating()) {
			continue;
		}
		if (p == m_pEditGroup && _IsTabGroupFloating()) {
			continue;
		}
		int nBtns = p->GetBtnCount();
		CAmdEdt_MainToolBtn* pBtn = (CAmdEdt_MainToolBtn*)p->GetBtn(point);
		if (pBtn) {
			pGroup = p;
			for (int j = 0; j < nBtns; j++) {
				CAmdEdt_TitleBtn* pSubBtn = pGroup->GetBtn(j);
				if (pSubBtn == pBtn) {
					iBtn = j;
					break;
				}
			}
			return pBtn;
		}

	}

	if (m_pCustomRow != NULL && m_pCustomRow->IsVisible()
	    && !CUiConfigState::UserRowHidden()) {
		CAmdEdt_MainToolBtn* pRowBtn = (CAmdEdt_MainToolBtn*)m_pCustomRow->GetBtn(point);
		if (pRowBtn != NULL && pRowBtn->IsVisible()) {
			pGroup = m_pCustomRow;
			const int nRowBtns = m_pCustomRow->GetBtnCount();
			for (int k = 0; k < nRowBtns; ++k) {
				if (m_pCustomRow->GetBtn(k) == pRowBtn) {
					iBtn = k;
					break;
				}
			}
			return pRowBtn;
		}
	}
	return NULL;
}
void CAmdEdt_ToolPane::SetCmdTargetWnd(CWnd* pWnd)
{
	m_pCmdTargetWnd = pWnd;
	CAmdEdt_MainToolGroup* arr[] = { m_pFileGroup, m_pEditGroup, m_pCustomRow };
	int nBars = sizeof(arr) / sizeof(CAmdEdt_MainToolGroup*);
	for (int i = 0; i < nBars; i++) {
		CAmdEdt_MainToolGroup* pGroup = arr[i];
		if (pGroup == NULL) {
			continue;
		}
		





		if (pGroup == m_pCustomRow && DYNAMIC_DOWNCAST(CAmdEdt_PDFView, pWnd) == NULL) {
			continue;
		}
		int nBtns = pGroup->GetBtnCount();
		for (int j = 0; j < nBtns; j++) {
			CAmdEdt_MainToolBtn* pBtn = (CAmdEdt_MainToolBtn*)pGroup->GetBtn(j);
			if (pBtn) {
				UINT uID = pBtn->GetCmdID();
				if (uID != ID_FILE_OPEN) {
					pBtn->SetCmdTargetWnd(pWnd);
				}
				CAmdEdt_ToolBtnGroup* pSubGroup = pBtn->GetSubBtns();
				if (pSubGroup) {
					int nSubs = pSubGroup->GetBtnCount();
					for (int k = 0; k < nSubs; k++) {
						CAmdEdt_TitleBtn* pSubBtn = pSubGroup->GetBtn(k);
						if (pSubBtn) {
							pSubBtn->SetCmdTargetWnd(pWnd);
						}
					}
				}
			}
		}

	}

	
	if (amdcustom::IsRowMode() && m_pCustomRow != NULL
	    && m_pCustomRow->GetBtnCount() == 0) {
		SyncCustomRow();
		if (m_pCustomRow != NULL && m_pCustomRow->GetBtnCount() > 0) {
			CMainFrame* pFrm = DYNAMIC_DOWNCAST(CMainFrame, AfxGetMainWnd());
			if (pFrm != NULL) {
				pFrm->RelayoutToolPane();
			}
		}
	}
}

void CAmdEdt_ToolPane::SetCurPage(int iPage, int nPageCount)
{
	CAmdEdt_TitleBtn* pBtn = m_pEditGroup->GetBtn(0);
	if (pBtn && pBtn->GetSubBtns()) {
		CAmdEdt_ReadBarBtn* pBarBtn = (CAmdEdt_ReadBarBtn*)pBtn->GetSubBtns()->GetBtn(0);
		if (pBarBtn) {
			CAmdEdt_ReadBar* pBar = pBarBtn->GetBar();
			if (pBar) {
				pBar->SetCurPageToToolPane(iPage, nPageCount);
			}
		}
	}
}
void CAmdEdt_ToolPane::SetZoomFactor(float fScale)
{
	











	CRect rc = m_rcZoomBtn;
	rc.InflateRect(4, 0);
	InvalidateRect(rc);
	







	amdmzoombar::RefreshIfShowing();
}
void CAmdEdt_ToolPane::SetViewLayoutMode(int nMode)
{
	CAmdEdt_TitleBtn* pBtn = m_pEditGroup->GetBtn(0);
	if (pBtn && pBtn->GetSubBtns()) {
		CAmdEdt_ReadBarBtn* pBarBtn = (CAmdEdt_ReadBarBtn*)pBtn->GetSubBtns()->GetBtn(0);
		if (pBarBtn) {
			CAmdEdt_ReadBar* pBar = pBarBtn->GetBar();
			if (pBar) {
				pBar->SetViewLayoutMode(nMode);
			}
		}
	}
}
CString CAmdEdt_ToolPane::GetFindWhat()
{
	
	return L"";
}
void CAmdEdt_ToolPane::SetFindWhat(const CString& csFind)
{
	
}
HWND CAmdEdt_ToolPane::GetFindBtnEditHwnd()
{
	
	return NULL;
}
void CAmdEdt_ToolPane::SetSelPages(const CString& csRange)
{
	if (m_pEditGroup) {
		CAmdEdt_TitleBtn* pPages = m_pEditGroup->GetBtnByCmdID(ID_MBTN_PAGE_GROUP);
		if (pPages) {
			CAmdEdt_ToolBtnGroup* pSubs = pPages->GetSubBtns();
			if (pSubs) {
				CAmdEdt_PageRangeBtn* pBtn = (CAmdEdt_PageRangeBtn*)pSubs->GetBtnByCmdID(ID_MBTN_PAGES_PAGERANGE);
				if (pBtn) {
					pBtn->SetSelPages(csRange);
				}
			}
		}
	}
}
void CAmdEdt_ToolPane::GetSelPages(CString& csRange)
{
	if (m_pEditGroup) {
		CAmdEdt_TitleBtn* pPages = m_pEditGroup->GetBtnByCmdID(ID_MBTN_PAGE_GROUP);
		if (pPages) {
			CAmdEdt_ToolBtnGroup* pSubs = pPages->GetSubBtns();
			if (pSubs) {
				CAmdEdt_PageRangeBtn* pBtn = (CAmdEdt_PageRangeBtn*)pSubs->GetBtnByCmdID(ID_MBTN_PAGES_PAGERANGE);
				if (pBtn) {
					pBtn->GetSelPages(csRange);
				}
			}
		}
	}
}
void CAmdEdt_ToolPane::SetCurSelBtn(CAmdEdt_MainToolBtn* pCurSelBtn)
{
	if (NULL == pCurSelBtn) {
		return;
	}
	CAmdEdt_MainToolBtn* pOldSelBtn = m_pCurSelBtn;
	m_pCurSelBtn = pCurSelBtn;
	m_pCurSelBtn->SetCheck(TRUE);
	CAmdEdt_MainToolGroup* pSubBtns = (CAmdEdt_MainToolGroup*)pCurSelBtn->GetSubBtns();
	if (pSubBtns) {
		pSubBtns->SetVisible(TRUE);
	}
	if (pOldSelBtn) {
		pOldSelBtn->SetCheck(FALSE);
		CAmdEdt_MainToolGroup* pSubBtns = (CAmdEdt_MainToolGroup*)pOldSelBtn->GetSubBtns();
		if (pSubBtns) {
			pSubBtns->SetVisible(FALSE);
		}
	}
	this->Invalidate();
}
void CAmdEdt_ToolPane::CalcPaneSize(int& w, int& h)
{
	













	const BOOL bMainHidden = CUiConfigState::MainRowHidden();
	
	const BOOL bRowVisible = !CUiConfigState::UserRowHidden()
		&& m_pCustomRow != NULL && m_pCustomRow->GetBtnCount() > 0;
	
	const BOOL bTopEmpty = bMainHidden || _IsPaneContentAllFloating();
	if (bTopEmpty && !bRowVisible) {
		w = 0;
		h = 0;
		m_nHeight = 0;
		return;
	}

	float xScale = 0; float yScale = 0;
	theApp.GetCurDPIScale(xScale, yScale);
	float scale = 1.0f;

	int nMarginX = 8 * scale;
	
	int nMarginTop = 6;
	int nBtnSpace = 6 * scale;
	int nToolBarSpace = 24 * scale;   

	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CRect rcClient;
	this->GetClientRect(rcClient);
	int xStart = nMarginX;
	CAmdEdt_MainToolGroup* arrGroups[] = { m_pFileGroup, m_pEditGroup};
	int nGroups = sizeof(arrGroups) / sizeof(CAmdEdt_MainToolGroup*);
	const BOOL bFileFloating = _IsFileGroupFloating();
	const BOOL bTabFloating = _IsTabGroupFloating();
	int nTopBottom = 0;
	int nWidth = 0;
	if (!bTopEmpty) {
		for (int i = 0; i < nGroups; i++) {
			CAmdEdt_MainToolGroup* pGroup = arrGroups[i];
			if (pGroup) {
				pGroup->SetBtnSpace((pGroup == m_pEditGroup) ? pSkinMgr->m_nMainBarBtnSpace : nBtnSpace);
				pGroup->SetStartPos(CPoint(xStart, nMarginTop), TRUE);
				CRect rcGroup = pGroup->GetRect();
				
				
				const BOOL bThisFloats = (bFileFloating && pGroup == m_pFileGroup)
				                      || (bTabFloating && pGroup == m_pEditGroup);
				if (!bThisFloats) {
					xStart = rcGroup.right + nToolBarSpace;
				}
			}
		}
		CRect rcMenuGroup = m_pEditGroup->GetRect();
		w = rcMenuGroup.right;
		nWidth = w;

		CRect rcFileGroup = m_pFileGroup->GetRect();
		
		
		nTopBottom = max(rcFileGroup.bottom, rcMenuGroup.bottom);
	}

	if (bRowVisible) {
		const int nRowGap = 6 * scale;
		const int yRow = bTopEmpty ? nMarginTop : nTopBottom + nRowGap;
		m_pCustomRow->SetBtnSpace(nBtnSpace);
		m_pCustomRow->SetStartPos(CPoint(nMarginX, yRow), TRUE);
		CRect rcRow = m_pCustomRow->GetRect();
		nWidth = max(nWidth, rcRow.right);
		nTopBottom = max(nTopBottom, rcRow.bottom);
	}

	w = nWidth;
	m_nHeight = nTopBottom + nMarginTop;
	h = m_nHeight;
}

void CAmdEdt_ToolPane::RefreshTheme()
{
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	if (pSkinMgr == NULL) {
		return;
	}
	
	
	if (m_pFileGroup) {
		int nBtns = m_pFileGroup->GetBtnCount();
		for (int i = 0; i < nBtns; i++) {
			CAmdEdt_MainToolBtn* pBtn = (CAmdEdt_MainToolBtn*)m_pFileGroup->GetBtn(i);
			if (pBtn) {
				
				pBtn->SetHoveringBg(pSkinMgr->m_clrMainToolbarBtnHovering);
				pBtn->SetSelBgClr(pSkinMgr->m_clrMainToolbarBtnChecked);
				pBtn->SetTextClr(pSkinMgr->m_clrMainToolbarBtnText);
				pBtn->SetTextHoverClr(pSkinMgr->m_clrMainToolbarBtnTextHovering);
				pBtn->SetTextSelClr(pSkinMgr->m_clrMainToolbarBtnTextChecked);
			}
		}
	}
	
	_ApplyMainTabTheme(m_pEditGroup);
	ReCalcToolPane();
	InvalidateRect(NULL, FALSE);
	UpdateWindow();
}








static const int kZoomRightMargin = 24;   
static const int kZoomInnerSpace  = 1;    








static const int kZoomInflate = 2;













static const int kToolGroupGap = 24;

int CAmdEdt_ToolPane::ZoomFactorPercent(int nFallback)
{
	CMainFrame* pFrm = (CMainFrame*)AfxGetMainWnd();
	CAmdEdt_PDFView* pView = (pFrm != NULL) ? pFrm->GetActivePDFView() : NULL;
	if (pView == NULL) {
		return nFallback;
	}
	return pView->GetZoomFactor() * 100;
}

BOOL CAmdEdt_ToolPane::MeasureDropArrowWidget(Gdiplus::Graphics& g, const CString& csText, int& w, int& h)
{
	w = 0;
	h = 0;
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	if (pSkinMgr == NULL) {
		return FALSE;
	}
	IPDF_DIBitmap* pDropBmp = pSkinMgr->GetDropArrowBmp();
	if (pDropBmp == NULL) {
		return FALSE;
	}

	int wZ = 0, hZ = 0;
	CSkinMgr::MeasureText(g, csText, pSkinMgr->m_csFontMain, 12 * 0.75, FontStyleRegular, wZ, hZ);

	const int btnW = wZ + kZoomInnerSpace + pDropBmp->GetWidth();
	const int btnH = max(max(32, hZ), pDropBmp->GetHeight());
	w = btnW + 2 * kZoomInflate;
	h = btnH + 2 * kZoomInflate;
	return TRUE;
}

BOOL CAmdEdt_ToolPane::MeasureZoomWidget(Gdiplus::Graphics& g, int nZoomPercent, int& w, int& h)
{
	CString csZ;
	csZ.Format(L"%d%%", nZoomPercent);
	return MeasureDropArrowWidget(g, csZ, w, h);
}

void CAmdEdt_ToolPane::DrawDropArrowWidget(Gdiplus::Graphics& g, IPDF_WindowsDevice* pWinDC,
                                           const CRect& rcArea, int nRightMargin, const CString& csText,
                                           BOOL bHover, CRect& rcOut)
{
	rcOut.SetRectEmpty();
	if (pWinDC == NULL) {
		return;
	}
	int w = 0, h = 0;
	if (!MeasureDropArrowWidget(g, csText, w, h)) {
		return;
	}
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	IPDF_DIBitmap* pDropBmp = pSkinMgr->GetDropArrowBmp();
	const int btnW = w - 2 * kZoomInflate;
	const int btnH = h - 2 * kZoomInflate;

	
	
	CRect rcZoom;
	rcZoom.right = rcArea.right - nRightMargin;
	rcZoom.left = rcZoom.right - btnW;
	rcZoom.top = rcArea.top + (rcArea.Height() - btnH) / 2;
	rcZoom.bottom = rcZoom.top + btnH;
	rcZoom.InflateRect(kZoomInflate, kZoomInflate);   
	rcOut = rcZoom;

	Color clrBg = bHover ? pSkinMgr->m_clrMainBarBtnHovering : pSkinMgr->m_clrMainToolBarBg;
	CSkinMgr::DrawRoundRect(g, rcZoom, 6, 1, clrBg, TRUE, clrBg);

	int wZ = 0, hZ = 0;
	CSkinMgr::MeasureText(g, csText, pSkinMgr->m_csFontMain, 12 * 0.75, FontStyleRegular, wZ, hZ);

	Color clrText = pSkinMgr->m_clrText61;
	int left = rcZoom.left + 2;
	RectF rf;
	rf.X = (REAL)left;
	rf.Width = (REAL)wZ;
	rf.Y = (REAL)rcZoom.top;
	rf.Height = (REAL)rcZoom.Height();
	CSkinMgr::DrawText(g, csText, rf, FALSE, FALSE, TRUE, clrText, pSkinMgr->m_csFontMain, 12 * 0.75f, FontStyleRegular);

	left += (wZ + kZoomInnerSpace);
	
	const int cx = left + pDropBmp->GetWidth() / 2;
	const int cy = rcZoom.top + rcZoom.Height() / 2;
	CSkinMgr::DrawDropChevron(g, cx, cy, 8, 5,
		bHover ? pSkinMgr->m_clrText61 : pSkinMgr->m_clrText129, 1.5f);
}

void CAmdEdt_ToolPane::DrawZoomWidget(Gdiplus::Graphics& g, IPDF_WindowsDevice* pWinDC,
                                      const CRect& rcArea, int nRightMargin, int nZoomPercent,
                                      BOOL bHover, CRect& rcOut)
{
	
	CString csZ;
	csZ.Format(L"%d%%", nZoomPercent);
	DrawDropArrowWidget(g, pWinDC, rcArea, nRightMargin, csZ, bHover, rcOut);
}

int CAmdEdt_ToolPane::ZoomAreaWidth()
{
	
	
	
	if (CUiConfigState::MainRowHidden() || _IsZoomWidgetFloating()
	    || CUiConfigState::ZoomHidden()) {
		return 0;
	}

	
	
	CWindowDC dcScreen(NULL);
	Gdiplus::Graphics g(dcScreen.GetSafeHdc());

	int w = 0, h = 0;
	if (!MeasureZoomWidget(g, ZoomFactorPercent(100), w, h)) {
		return kZoomRightMargin;   
	}
	
	
	return kZoomRightMargin + (w - 2 * kZoomInflate);
}

void CAmdEdt_ToolPane::ReCalcToolPane()
{
	m_TipCtrl.DestroyWindow();
	m_TipCtrl.Create(this);
	m_TipCtrl.Activate(TRUE);

	
	CRect rcClient;
	this->GetClientRect(rcClient);
	
	
	int w, h;
	CalcPaneSize(w, h);

	
	
	
	if (CUiConfigState::MainRowHidden()) {
		if (m_pFileGroup) m_pFileGroup->SetGroupVisible(FALSE);
		if (m_pEditGroup) m_pEditGroup->SetGroupVisible(FALSE);
		m_rcZoomBtn.SetRectEmpty();
		m_bInZoomBtn = FALSE;
		LayoutCustomRow(0);
		CommitPaneHeight(rcClient);
		return;
	}





	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	float xScale = 1.f; float yScale = 1.f;

	float scale = min(xScale, yScale);

	int nMarginX = 8 * scale;
	
	int nMarginTop = 6;
	int nBtnSpace = 6 * scale;
	
	
	int nToolBarSpace = kToolGroupGap;
	
	CRect rcLastGroup;
	
	int xStart = nMarginX;
	CAmdEdt_MainToolGroup* arrGroups[] = {m_pFileGroup, m_pEditGroup};
	int nGroups = sizeof(arrGroups) / sizeof(CAmdEdt_MainToolGroup*);
	const BOOL bFileFloating = _IsFileGroupFloating();
	const BOOL bTabFloating = _IsTabGroupFloating();
	for (int i = 0; i < nGroups; i++) {
		CAmdEdt_MainToolGroup* pGroup = arrGroups[i];
		if (pGroup) {
			
			const BOOL bThisFloats = (bFileFloating && pGroup == m_pFileGroup)
			                      || (bTabFloating && pGroup == m_pEditGroup);
			
			
			
			
			
			
			
			pGroup->SetGroupVisible(!bThisFloats);

			pGroup->ShowTitle(TRUE, FALSE);
			pGroup->SetBtnSpace(m_pEditGroup == pGroup ? pSkinMgr->m_nMainBarBtnSpace : nBtnSpace);
			pGroup->SetStartPos(CPoint(xStart, nMarginTop), TRUE);
			CRect rcGroup = pGroup->GetRect();

			rcLastGroup = rcGroup;
			
			if (!bThisFloats) {
				xStart = rcGroup.right + nToolBarSpace;
			}
		}
	}
	
	CRect rcFileGroup = m_pFileGroup->GetRect();
	CRect rcEditGroup = m_pEditGroup->GetRect();

	










	{
		const int nTopRowBottom = max(rcFileGroup.bottom, rcEditGroup.bottom);
		const int nUnderlineY = nTopRowBottom + nMarginTop;
		if (m_pFileGroup != NULL) {
			m_pFileGroup->SetPaneBottom(nUnderlineY);
		}
		if (m_pEditGroup != NULL) {
			m_pEditGroup->SetPaneBottom(nUnderlineY);
		}
	}
	
	
	if (m_pFileGroup) {
		CRect rcGroup = m_pFileGroup->GetRect();
		int nBtns = m_pFileGroup->GetBtnCount();
		CAmdEdt_TitleBtn* pBtn1 = m_pFileGroup->GetBtn(0);
		CRect rcBtn;
		pBtn1->GetRect(&rcBtn);
		int w = 0; int h = 0;
		pBtn1->CalcSize(w, h, TRUE);
		if (rcBtn.Width() > w) {
			int dx = w - rcBtn.Width() + 4;
			rcBtn.right += dx;
			pBtn1->SetRect(&rcBtn);
			for (int i = 1; i < nBtns; i++) {
				CAmdEdt_TitleBtn *p = m_pFileGroup->GetBtn(i);;
				CRect rc;
				p->GetRect(&rc);
				rc.OffsetRect(dx, 0);
				p->SetRect(&rc);
			}
			rcGroup.right += dx;
			m_pFileGroup->SetRect(rcGroup, TRUE);
		}
		

	}

	
	




















	
	if (CUiConfigState::FileGroupRight() && m_pFileGroup != NULL && !_IsFileGroupFloating()) {
		CRect rcF = m_pFileGroup->GetRect();
		int xRight = rcClient.right - ZoomAreaWidth() - nToolBarSpace - rcF.Width();
		if (xRight >= 0) {
			m_pFileGroup->SetStartPos(CPoint(xRight, nMarginTop), TRUE);
		}
	}

	
	
	int xClientCenter = rcClient.left + rcClient.Width() / 2;
	CPoint pt(xClientCenter, 0);
	ClientToScreen(&pt);

	

	CommitPaneHeight(rcClient);

	
	const BOOL bRowVisible = !CUiConfigState::UserRowHidden()
		&& m_pCustomRow != NULL && m_pCustomRow->GetBtnCount() > 0;
	int nTopBottom = 0;
	if (!CUiConfigState::MainRowHidden() && !_IsPaneContentAllFloating()
	    && m_pFileGroup != NULL && m_pEditGroup != NULL) {
		nTopBottom = max(m_pFileGroup->GetRect().bottom, m_pEditGroup->GetRect().bottom);
	}
	LayoutCustomRow(nTopBottom);

	
	
	
	if (!bRowVisible) {
		CRect rcPane;
		GetClientRect(&rcPane);
		for (int i = 0; i < nGroups; i++) {
			CAmdEdt_MainToolGroup* pGroup = arrGroups[i];
			if (pGroup) {
				CRect rcGroup = pGroup->GetRect();
				int dy = (rcPane.top + rcPane.Height() / 2) - (rcGroup.top + rcGroup.Height() / 2);
				if (dy != 0) {
					pGroup->Offset(0, dy);
				}
			}
		}
	}

	
	
	
	if (m_pFileGroup && !_IsFileGroupFloating()) {
		int nBtns = m_pFileGroup->GetBtnCount();
		for (int i = 1; i < nBtns; i++) {
			CAmdEdt_TitleBtn *p = m_pFileGroup->GetBtn(i);;
			
			CString csTip = p->GetTip();
			CRect rcSubBtn;
			p->GetRect(rcSubBtn);
			m_TipCtrl.AddTool(this, csTip, rcSubBtn, p->GetCmdID());
		}
	}
}
void CAmdEdt_ToolPane::CenterMainToolsAtHorz(int x_screen)
{
	if (m_pEditGroup) {
		CRect rcFileGroup = m_pFileGroup->GetRect();
		CRect rcEditGroup = m_pEditGroup->GetRect();
		int xEditCenter = rcEditGroup.left + rcEditGroup.Width() / 2;
		CPoint pt(x_screen, 0);
		ScreenToClient(&pt);
		int mid = pt.x;
		int offsetX = mid - xEditCenter;

		







		






		if (_IsFileGroupFloating()) {
			if (offsetX != 0) {
				m_pEditGroup->Offset(offsetX, 0);
			}
		}
		else if (CUiConfigState::FileGroupRight()) {
			














			const int maxOffsetX = rcFileGroup.left - kToolGroupGap - rcEditGroup.right;
			if (offsetX > maxOffsetX) {
				offsetX = maxOffsetX;
			}
			if (offsetX != 0) {
				m_pEditGroup->Offset(offsetX, 0);
			}
		}
		else if ((rcEditGroup.left + offsetX) > rcFileGroup.right) {
			CRect rcPrv = m_pFileGroup->GetRect();
			
			
			
			int dx = rcPrv.right + kToolGroupGap - rcEditGroup.left;
			offsetX = max(offsetX, dx);
			m_pEditGroup->Offset(offsetX, 0);
		}
	}

}

void CAmdEdt_ToolPane::OnZoom()
{
	InvalidateRect(m_rcZoomBtn);




	amdmzoombar::RefreshIfShowing();   
}


struct _MainToolGroupBtn {
	int uCmdID;
	int uTitleID;
	UINT uTipID;
	UINT bmpID;
	UINT bmpColdID;
};














void CAmdEdt_ToolPane::LoadMainTools()
{
	
	
	
	m_pFileGroup = new CAmdEdt_MainToolGroup(this, FALSE);
	LoadFileTools(m_pFileGroup, this, AfxGetMainWnd());

	LoadMainEditGroup();


	LoadRightTools();


	
}
static void _ShowBtnMenu_FileMenu(void* pPrivateData, int x_screen, int y_screen) {
	if (NULL == pPrivateData) {
		return;
	}

	CAmdEdt_ToolPane* pThis = (CAmdEdt_ToolPane*)pPrivateData;
	pThis->ShowToolBarFileMenu(x_screen, y_screen);
}

static _MainToolGroupBtn g_FileGroup[] = {
	{IDM_FILE_OPEN, IDS_TOOLGROUPTITLE_FILE, 0, -1, -1},
	{ID_MBTN_SEP,0,0,-1,-1},
	{ID_FILE_SAVE, 0, IDS_TIP_MBTN_FILE_SAVE, ICON_FILEBAR_SAVE, ICON_FILEBAR_SAVE_DISABLE},
	{ID_FILE_PRINT, 0, IDS_TIP_MBTN_FILE_PRINT, ICON_FILEBAR_PINTER, -1},
	{ID_FILE_EMAIL, 0, IDS_TIP_MBTN_FILE_EMAIL, ICON_FILEBAR_EMAIL, -1},
	{ID_EDIT_UNDO, 0, IDS_TIP_MBTN_UNDO,ICON_FILEBAR_UNDO, ICON_FILEBAR_UNDO_DISABLE},
	{ID_EDIT_REDO, 0, IDS_TIP_MBTN_REDO, ICON_FILEBAR_REDO, ICON_FILEBAR_REDO_DISABLE}
	
	
	
};















void CAmdEdt_ToolPane::LoadFileTools(CAmdEdt_MainToolGroup* pGroup, CWnd* pParent, CWnd* pCmdTarget)
{
	if (pGroup == NULL || pParent == NULL) {
		return;   
	}
	pGroup->SetFixedBtnSize(24, 24);
	
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	pSkinMgr->LoadCmnIcons();
	pSkinMgr->LoadFileBarIcons();
	int nBtns = sizeof(g_FileGroup) / sizeof(_MainToolGroupBtn);
	for (int i = 0; i < nBtns; i++) {
		CString csTitle;
		if (g_FileGroup[i].uTitleID > 0) {
			csTitle = CAmdEdt_LanguageMgr::LoadString("AmindPDF", g_FileGroup[i].uTitleID);
		}
		CString csTip;
		if (g_FileGroup[i].uTipID > 0) {
			csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", g_FileGroup[i].uTipID);
		}
		
		CAmdEdt_MainToolBtn* pBtn = new CAmdEdt_MainToolBtn;
	
		
		
		pBtn->SetTextClr(pSkinMgr->m_clrMainToolbarBtnText);
		pBtn->SetTextHoverClr(pSkinMgr->m_clrMainToolbarBtnTextHovering);
		pBtn->SetTextSelClr(pSkinMgr->m_clrMainToolbarBtnTextChecked);
	
		pBtn->SetHoveringBg(pSkinMgr->m_clrMainToolbarBtnHovering);
		pBtn->SetSelBgClr(pSkinMgr->m_clrMainToolbarBtnChecked);
		pBtn->UseBkg(TRUE, TRUE);
	
		pBtn->CreateButton(csTitle, csTip, CRect(0, 0, 0, 0), pParent, pCmdTarget, L"", g_FileGroup[i].uCmdID);
		pBtn->SetBmps(pSkinMgr->GetFileBarIcon(g_FileGroup[i].bmpID), 
			(g_FileGroup[i].bmpColdID > 0) ? pSkinMgr->GetFileBarIcon(g_FileGroup[i].bmpColdID) : NULL);
		if (g_FileGroup[i].uCmdID == ID_MBTN_SEP) {
			pBtn->SetSep(TRUE);
		}
		if (g_FileGroup[i].uCmdID == IDM_FILE_OPEN) {
			
			pBtn->SetShowDropArrow(TRUE);
			pBtn->SetShouMenuFunc(&_ShowBtnMenu_FileMenu);
		}
		pBtn->SetFontStyle(pSkinMgr->m_fFileBarFontSize, pSkinMgr->m_eFileBarFontStyle);
		
		pBtn->SetMarginH(6);
		pBtn->SetMarginV(6);
		pGroup->AddBtn(pBtn, g_FileGroup[i].uCmdID);
	}

}
static _MainToolGroupBtn g_ViewGroup[] = {
	{ID_MBTN_BASIC_PREVPAGE, 0, ID_TIP_MBTN_BASIC_PREVPAGE, 0,0},
	{ID_MBTN_BASIC_NEXTPAGE, 0, ID_TIP_MBTN_BASIC_NEXTPAGE, 0,0},
	{ID_MBTN_BASIC_PAGENUM, 0, ID_TIP_MBTN_BASIC_PAGENUM, 0,0}
};
void CAmdEdt_ToolPane::LoadViewGroup()
{

}

static _MainToolGroupBtn g_ZoomGroup[] = {
	{ID_MBTN_ZOOM_ZOOMMODE, 0, IDS_TIP_MBTN_ZOOM_ZOOMMODE, 0,0},
	{ID_MBTN_ZOOM_ZOOMOUT, 0, IDS_TIP_MBTN_ZOOM_ZOOMOUT, 0,0},
	{ID_MBTN_ZOOM_ZOOMIN, 0, IDS_TIP_MBTN_ZOOM_ZOOMIN, 0,0},
	{ID_MBTN_ZOOM_ZOOMFREE, 0, IDS_TIP_MBTN_ZOOM_ZOOMFREE, 0,0}
};
static _MainToolGroupBtn g_FitBtns[] = {
	{ID_FITMODE_FITPAGE, 0, 0, 0,0},
	{ID_FITMODE_FITWIDTH, 0, 0, 0,0},
	{ID_FITMODE_FITVISIBLE, 0, 0, 0,0}
};
void CAmdEdt_ToolPane::LoadZoomTools()
{

}
static _MainToolGroupBtn g_MainEditGroup[] = {
	{ID_MBTN_VIEW_GROUP, IDS_MBTN_VIEW_GROUP, 0, 0,0},
	{ID_MBTN_EDIT_GROUP, IDS_MBTN_EDIT_GROUP, 0, 0,0},
	{ID_MBTN_ANNOT_GROUP, IDS_MBTN_ANNOT_GROUP, 0, 0,0},
	{ID_MBTN_CONVERT_GROUP, IDS_MBTN_CONVERT_GROUP, 0, 0,0},
	{ID_MBTN_PAGE_GROUP, IDS_MBTN_PAGE_GROUP, 0, 0,0},
	{ID_MBTN_PROTECT_GROUP, IDS_MBTN_PROTECT_GROUP, 0,0,0},

	{ID_MBTN_TOOLS_GROUP, IDS_MBTN_TOOLS_GROUP, 0, 0,0}

};
static UINT notitle_langs[] = { LANGUAGE_NAME_FRENCH, LANGUAGE_NAME_GERMAN, LANGUAGE_NAME_RUSSIAN };







static void _ApplyMainTabTheme(CAmdEdt_MainToolGroup* pGroup)
{
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	if (pGroup == NULL || pSkinMgr == NULL) {
		return;
	}
	const Gdiplus::Color clrText = pSkinMgr->m_clrText61;
	const Gdiplus::Color clrTransparent(0, 0, 0, 0);
	for (int i = 0; i < pGroup->GetBtnCount(); ++i) {
		CAmdEdt_TitleBtn* pBtn = pGroup->GetBtn(i);
		if (pBtn == NULL) {
			continue;
		}
		pBtn->SetTextClr(clrText);
		pBtn->SetTextHoverClr(clrText);
		pBtn->SetTextSelClr(clrText);
		pBtn->SetBgClr(clrTransparent);
		pBtn->SetHoveringBg(clrTransparent);
		pBtn->SetSelBgClr(clrTransparent);
	}
}

void CAmdEdt_ToolPane::LoadMainEditGroup()
{
	BOOL bLoadTitle = TRUE;
	UINT lang_id = CAmdEdt_LanguageMgr::GetCurrrentLanguage();
	int nLans = sizeof(notitle_langs) / sizeof(UINT);


		
		


	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CWnd* pMainFrm = AfxGetMainWnd();
	m_pEditGroup = new CAmdEdt_MainToolGroup(this, FALSE);



	int nBtns = sizeof(g_MainEditGroup) / sizeof(_MainToolGroupBtn);
	for (int i = 0; i < nBtns; i++) {
		CString csTitle;
		if (g_MainEditGroup[i].uTitleID > 0 && bLoadTitle) {
			csTitle = CAmdEdt_LanguageMgr::LoadString("AmindPDF", g_MainEditGroup[i].uTitleID);
		}
		CString csTip;
		if (g_MainEditGroup[i].uTipID > 0) {
			csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", g_MainEditGroup[i].uTipID);
		}
		CAmdEdt_ShadingBtn* pBtn = new CAmdEdt_ShadingBtn;
		pBtn->SetTitleFont(&m_fontMainBar);
		pBtn->SetTextHoverClr(Color(255, 0, 0,0));
		
		pBtn->SetTextClr(pSkinMgr->m_clrText61);
		pBtn->SetTextHoverClr(pSkinMgr->m_clrText61);
		pBtn->SetTextSelClr(pSkinMgr->m_clrText61);
		pBtn->SetFontStyle(pSkinMgr->m_fMainBarFontSize, pSkinMgr->m_eMainBarFontStyle);
	
	
	
		pBtn->CreateButton(csTitle, csTip, CRect(0, 0, 0, 0), this, pMainFrm, L"", g_MainEditGroup[i].uCmdID);
		
		pBtn->SetMarginH(12);
		m_pEditGroup->AddBtn(pBtn, g_MainEditGroup[i].uCmdID);
		
		


























	}

	
	
	
	
	
	
	
	
	
	
	
	
	for (int k = 0; k < amdui::CountPluginToolGroups(); ++k)
	{
		AmdToolGroupItem item;
		if (!CAmdEdt_PluginRegistry::Get().GetToolGroup(k, &item)) {
			continue;
		}
		
		CAmdEdt_ShadingBtn* pBtn = new CAmdEdt_ShadingBtn;
		pBtn->SetTitleFont(&m_fontMainBar);
		pBtn->SetTextHoverClr(Color(255, 0, 0, 0));
		
		pBtn->SetTextClr(pSkinMgr->m_clrText61);
		pBtn->SetTextHoverClr(pSkinMgr->m_clrText61);
		pBtn->SetTextSelClr(pSkinMgr->m_clrText61);
		pBtn->SetFontStyle(pSkinMgr->m_fMainBarFontSize, pSkinMgr->m_eMainBarFontStyle);
		const UINT uId = amdui::PluginToolTabIdOf(k);
		
		
		pBtn->CreateButton(item.title, item.title, CRect(0, 0, 0, 0), this, pMainFrm, L"", uId);
		m_pEditGroup->AddBtn(pBtn, uId);
	}

	
	
	
	
	if (m_pCustomRow == NULL) {
		m_pCustomRow = new CAmdEdt_MainToolGroup(this, FALSE);
		m_pCustomRow->SetGroupVisible(FALSE);
	}

	
	
	
	
	amdcustom::SyncTab(m_pEditGroup, this, pMainFrm, &m_fontMainBar);

	
	_ApplyMainTabTheme(m_pEditGroup);
}


void CAmdEdt_ToolPane::LoadFormTools(CAmdEdt_MainToolBtn* pBtn)
{

}

static _MainToolGroupBtn g_BasicGroup[] = {
	{ID_MBTN_BASIC_HAND, 0, ID_TIP_MBTN_BASIC_HAND, 0,0},
	{ID_MBTN_BASIC_SELECTTEXT, 0, ID_TIP_MBTN_BASIC_SELECTTEXT, 0,0},
	{ID_BASICE_TRANSLATEMODE, 0, IDS_BASICE_TRANSLATEMODE, 0,0}
};

void CAmdEdt_ToolPane::LoadBasicTools()
{
	




























}
static _MainToolGroupBtn g_FindGroup[] = {
	{ID_MBTN_FIND, 0, 0, 0,0},
	{ID_MBTN_FINDEDIT, 0, 0, 0,0},
	{ID_MBTN_FINDCLOSE, 0, 0, 0,0}
};

static _MainToolGroupBtn g_MenuGroup[] = {
	{ID_MBTN_BASIC_FILEMENU, 0, ID_TIP_MBTN_BASIC_FILEMENU, 0,0}
};
void CAmdEdt_ToolPane::LoadRightTools()
{
	
}


void CAmdEdt_ToolPane::LoadNavCtrlGroup()
{

	
}


void CAmdEdt_ToolPane::LoadUndoTools()
{
	
















}







void CAmdEdt_ToolPane::LoadHelpTools(CAmdEdt_MainToolBtn* pBtn)
{
}



int CAmdEdt_ToolPane::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;







	m_fontMainBar.CreateFont(24, 0, 0, 0, FW_BOLD, FALSE, FALSE, 0,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, FONT_MAIN_TOOLPANE);


	m_fontSubBar.CreateFont(22, 0, 0, 0, FW_NORMAL, FALSE, FALSE, 0,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, FONT_MAIN_TOOLPANE);

	EnableToolTips(TRUE);
	m_TipCtrl.Create(this);
	m_TipCtrl.Activate(TRUE);

	LoadMainTools();

	
	
	
	
	SelectFirstVisibleTab();
	return 0;
}
void CAmdEdt_ToolPane::OnDestroy()
{







	if (m_fontMainBar.GetSafeHandle()) {
		m_fontMainBar.DeleteObject();
	}
	if (m_fontSubBar.GetSafeHandle()) {
		m_fontSubBar.DeleteObject();
	}

	if (m_TipCtrl.GetSafeHwnd()) {
		m_TipCtrl.DestroyWindow();
	}

	CWnd::OnDestroy();
}
static void _DrawSelBound(Gdiplus::Graphics& g, const CRect& rcGroup, const CRect& rcSel, Color clr, float line_width) {
	
	float hew = rcSel.Width() / 2.3f / 2.f;
	float heh = rcSel.Height() / 2.3f / 2.f;

	
	if (fabs(hew - heh) > 10)
	{
		hew = heh = hew > heh ? heh : hew;
	}

	
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);


	
	float x = (float)rcSel.left;
	float y = (float)rcSel.top;
	float Width = (float)rcSel.Width();
	float Height = (float)rcSel.Height();
	
	
	Pen pen(clr, line_width);
	GraphicsPath path_left_bottom;
	path_left_bottom.AddLine((float)rcGroup.left, (float)rcGroup.bottom, x - hew, (float)rcGroup.bottom);
	g.DrawPath(&pen, &path_left_bottom);
	GraphicsPath path_left_bottom_arc;
	path_left_bottom_arc.AddArc(x - 2*hew, (float)rcGroup.bottom - heh * 2, hew * 2, heh * 2, 90, -50);
	g.DrawPath(&pen, &path_left_bottom_arc);

	GraphicsPath path_left_v;
	path_left_v.AddLine(x - hew / 4, (float)rcGroup.bottom - heh / 2 + 1, x - hew / 4, y);  
	g.DrawPath(&pen, &path_left_v);

	GraphicsPath path_left_top;
	path_left_top.AddArc(x - hew / 4, y - heh, 2 * hew, 2 * heh, 180, 90); 
	g.DrawPath(&pen, &path_left_top);

	GraphicsPath path_top;
	path_top.AddLine(x + hew-2, y - heh, x + Width - hew, y - heh);  
	g.DrawPath(&pen, &path_top);

	GraphicsPath path_right_top_arc;
	path_right_top_arc.AddArc(x + Width - 2 * hew, y - heh, 2 * hew, 2 * heh, 270, 90); 
	g.DrawPath(&pen, &path_right_top_arc);

	GraphicsPath path_right_v;
	path_right_v.AddLine(x + Width, y, x + Width, (float)rcGroup.bottom - heh / 2 - heh / 4);  
	g.DrawPath(&pen, &path_right_v);

	GraphicsPath path_right_bottom_arc;
	path_right_bottom_arc.AddArc(x + Width, (float)rcGroup.bottom - 2 * heh+2, hew * 2, heh * 2, 180, -50);
	g.DrawPath(&pen, &path_right_bottom_arc);

	GraphicsPath path_right_bottom;
	path_right_bottom.AddLine(x + Width + hew / 2 - 1, (float)rcGroup.bottom, (float)rcGroup.right, (float)rcGroup.bottom);
	g.DrawPath(&pen, &path_right_bottom);
	

}
void CAmdEdt_ToolPane::OnPaint()
{
	CPaintDC dc(this);
	CRect rcClient;
	this->GetClientRect(rcClient);

	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(&dc, rcClient.Width(), rcClient.Height());
	CBitmap* pOldBmp = memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);
	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	pWinDC->Attach(memDC.GetSafeHdc());


	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CSkinMgr::FilleRect(g, rcClient, pSkinMgr->m_clrMainFrmBorder);
	if (!m_bCanDraw) {
		dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
		if (pOldBmp) {
			memDC.SelectObject(pOldBmp);
		}
		memBmp.DeleteObject();
		memDC.DeleteDC();
		return;
	}

	
	
	const BOOL bRowVisible = !CUiConfigState::UserRowHidden()
		&& m_pCustomRow != NULL && m_pCustomRow->GetBtnCount() > 0;
	if (CUiConfigState::MainRowHidden() && !bRowVisible) {
		m_rcZoomBtn.SetRectEmpty();
		m_bInZoomBtn = FALSE;
		pWinDC->Release();
		dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
		if (pOldBmp) {
			memDC.SelectObject(pOldBmp);
		}
		memBmp.DeleteObject();
		memDC.DeleteDC();
		return;
	}

	
	
	if (!CUiConfigState::MainRowHidden()) {
		CRect rcEdit = m_pEditGroup->GetRect();
		
		
		






		if (_IsZoomWidgetFloating() || CUiConfigState::ZoomHidden()) {
			
			
			m_rcZoomBtn.SetRectEmpty();
			m_bInZoomBtn = FALSE;
		}
		
		
		
		
		
		
		
		else if (_IsTabGroupFloating() || rcEdit.right <= rcClient.right - ZoomAreaWidth()) {
			DrawZoomWidget(g, pWinDC, rcClient, kZoomRightMargin, ZoomFactorPercent(0), m_bInZoomBtn, m_rcZoomBtn);
		}
		else {
			m_rcZoomBtn.SetRectEmpty();
			m_bInZoomBtn = FALSE;
		}
	}
	else {
		m_rcZoomBtn.SetRectEmpty();
		m_bInZoomBtn = FALSE;
	}


	CRect rcBottom = rcClient;
	rcBottom.top = rcClient.bottom - rcClient.Height() / 2 - 12;

	if (!CUiConfigState::MainRowHidden()) {
		CAmdEdt_MainToolGroup* arrGroups[] = {m_pFileGroup, m_pEditGroup};
		int nGroups = sizeof(arrGroups) / sizeof(CAmdEdt_MainToolGroup*);
		for (int i = 0; i < nGroups; i++) {
			CAmdEdt_MainToolGroup* pGroup = arrGroups[i];
			if (pGroup) {
				pGroup->DrawBtns(g, &memDC, pWinDC);
		












			}
		}
	}

	
	if (bRowVisible && m_pCustomRow != NULL) {
		m_pCustomRow->DrawBtns(g, &memDC, pWinDC);
	}
	pWinDC->Release();
	
	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	if (pOldBmp) {
		memDC.SelectObject(pOldBmp);
	}
	memBmp.DeleteObject();
	memDC.DeleteDC();
}
void CAmdEdt_ToolPane::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);
	if (cx == 0 || cy == 0)
		return;
	ReCalcToolPane();
}

void CAmdEdt_ToolPane::OnLButtonDown(UINT nFlags, CPoint point)
{
	m_ptLBtnDown = point;
	CAmdEdt_MainToolBtn* pBtn = HitTestBtns(point);
	if (pBtn) {



		pBtn->LButtonDown(point);
		return;
	}
	CWnd::OnLButtonDown(nFlags, point);
}
void CAmdEdt_ToolPane::ShowZoomMenu()
{
	
	CRect rcWin = m_rcZoomBtn;
	ClientToScreen(&rcWin);
	PopupZoomMenu(this, rcWin);
	InvalidateRect(m_rcZoomBtn);
}

void CAmdEdt_ToolPane::PopupZoomMenu(CWnd* pOwner, const CRect& rcAnchorScreen)
{
	CAmdEdt_PDFView* pView = NULL;
	CMainFrame* pFrm = (CMainFrame*)AfxGetMainWnd();
	if (pFrm) {
		pView = pFrm->GetActivePDFView();
	}
	if (!pView) {
		return;
	}
	
	
	const CRect& rcWin = rcAnchorScreen;

	CAmdEdt_Menu m(pOwner, IDR_MENU_ZOOM);
	m.SetMinWidth(100);
	
	m.SetItemHeight(CSkinMgr::Get()->m_nMenuItemHeight/3*2);
	m.UseIcon(TRUE);

	int factors[8] = { 500, 300,200,150,100,75,50,25 };
	UINT uIDs[8] = { ID_ZOOMMENU_500, ID_ZOOMMENU_300,ID_ZOOMMENU_200,ID_ZOOMMENU_150,ID_ZOOMMENU_100,
	ID_ZOOMMENU_75,ID_ZOOMMENU_50, ID_ZOOMMENU_25};
	float z = pView->GetZoomFactor();
	int nFactor = z * 100;
	UINT uChecked = 0;
	for (int i = 0; i < sizeof(factors) / sizeof(UINT); i++) {
		if (nFactor == factors[i]) {
			m.SetItemCheck(uIDs[i], TRUE);
			uChecked = uIDs[i];
			break;
		}
	}
	if (uChecked == 0) {
		int nMode = pView->GetZoomMode();
		_ZOOMMODE Modes[4] = { ZOOM_MODE_FIT_PAGE, ZOOM_MODE_ACTUAL_SIZE, ZOOM_MODE_FIT_WIDTH,ZOOM_MODE_FIT_HEIGHT };
		UINT uModeIDs[] = { ID_ZOOMMENU_FITPAGE, 0,ID_ZOOMMENU_FITWIDTH, ID_ZOOMMENU_FITHEIGHT };
		for (int i = 0; i < sizeof(uModeIDs) / sizeof(UINT); i++) {
			if (nMode == Modes[i]) {
				m.SetItemCheck(uModeIDs[i], TRUE);
				break;
			}
		}
	}
	UINT uCmd = m.TrackPopupMenu(TPM_CENTERALIGN | TPM_TOPALIGN | TPM_RETURNCMD,
		rcWin.left, rcWin.bottom+1, pOwner);

	if (uCmd == uChecked || uCmd == 0) {
		return;
	}

	{
		BOOL b = FALSE;
		for (int i = 0; i < sizeof(uIDs) / sizeof(UINT); i++) {
			if (uCmd == uIDs[i]) {
				pView->ZoomTo(ZOOM_MODE_ACTUAL_SCALE, factors[i] / 100.f);
				b = TRUE;
				break;
			}
		}

		
		if (!b) {
			if (uCmd == ID_ZOOMMENU_FITPAGE) {
				pView->ZoomTo(ZOOM_MODE_FIT_PAGE, 1.f);
			}
			else if (uCmd == ID_ZOOMMENU_FITWIDTH) {
				pView->ZoomTo(ZOOM_MODE_FIT_WIDTH, 1.f);
			}
			else if (uCmd == ID_ZOOMMENU_FITHEIGHT) {
				pView->ZoomTo(ZOOM_MODE_FIT_HEIGHT, 1.f);
			}
		}

	}
	
	
}
void CAmdEdt_ToolPane::OnLButtonUp(UINT nFlags, CPoint point)
{
	if (m_rcZoomBtn.PtInRect(point)) {
		if (m_rcZoomBtn.PtInRect(m_ptLBtnDown)) {
			ShowZoomMenu();
		}
		return;
	}


	CAmdEdt_MainToolGroup* pGroup = NULL;
	int iBtn = -1;
	CAmdEdt_MainToolBtn* pBtn = HitTestBtn(point, pGroup, iBtn);
	if (pBtn) {
		
		
		
		
		if (pGroup == m_pCustomRow) {
			pBtn->LButtonUp(point);
			Invalidate();
			CWnd::OnLButtonUp(nFlags, point);
			return;
		}
		if (pBtn != m_pCurSelBtn) {
			if (m_pCurSelBtn) {
				m_pCurSelBtn->SetCheck(FALSE);
				if (m_pCurSelBtn->GetCmdID() != ID_MBTN_VIEW_GROUP) {
					if (pBtn->GetCmdID() == ID_MBTN_VIEW_GROUP) {
						theApp.SetCurTool(TNAME_HAND, TRUE);
					}
				}
			}
			m_pCurSelBtn = pBtn;
			if (pGroup == m_pEditGroup) {
				
				
				
				
				SelectMainToolGroup(iBtn);
			}
		}
		
















































































	
			pBtn->LButtonUp(point);
	
		Invalidate();
	}
	
	CWnd::OnLButtonUp(nFlags, point);
}
void CAmdEdt_ToolPane::OnMouseMove(UINT nFlags, CPoint point)
{
	CWnd::OnMouseMove(nFlags, point);
	::SetCursor(::LoadCursor(NULL, IDC_ARROW));
	if (0 == (CBS_TRACKING & m_uStatus))
	{
		TRACKMOUSEEVENT tme;
		tme.cbSize = sizeof(tme);
		tme.hwndTrack = m_hWnd;
		tme.dwFlags = TME_LEAVE | TME_HOVER;
		tme.dwHoverTime = 1;
		if (_TrackMouseEvent(&tme))
		{
			m_uStatus |= CBS_TRACKING;
		}
		else
		{
			m_uStatus &= (~CBS_TRACKING);
		}
	}
	BOOL bInZoom = m_bInZoomBtn;
	m_bInZoomBtn = m_rcZoomBtn.PtInRect(point);
	if (bInZoom != m_bInZoomBtn) {
		InvalidateRect(m_rcZoomBtn);
	}
	if (m_bInZoomBtn) {
		return;
	}
	CAmdEdt_MainToolBtn* pBtn = HitTestBtns(point);
	if (pBtn != m_pCurMouseOverBtn) {
		if (m_pCurMouseOverBtn) {
			m_pCurMouseOverBtn->MouseLeave();
			m_pCurMouseOverBtn = NULL;
		}
		if (pBtn) {
			m_pCurMouseOverBtn = pBtn;
			m_pCurMouseOverBtn->MouseHover();
		}
	}
}
void CAmdEdt_ToolPane::OnRButtonDown(UINT nFlags, CPoint point)
{
	CWnd::OnRButtonDown(nFlags, point);
}
void CAmdEdt_ToolPane::OnRButtonUp(UINT nFlags, CPoint point)
{
	CWnd::OnRButtonUp(nFlags, point);
}
LRESULT CAmdEdt_ToolPane::OnMouseLeave(WPARAM wParam, LPARAM lParam)
{
	m_uStatus &= (~CBS_OVER);
	m_uStatus &= (~CBS_TRACKING);
	if (m_pCurMouseOverBtn){
		m_pCurMouseOverBtn->MouseLeave();
		m_pCurMouseOverBtn = NULL;
	}
	if (m_bInZoomBtn) {
		m_bInZoomBtn = FALSE;
		InvalidateRect(m_rcZoomBtn);
	}
	return 0;
}
LRESULT CAmdEdt_ToolPane::OnMouseHover(WPARAM wParam, LPARAM lParam)
{
	
	CWnd::OnMouseHover(wParam, lParam);
	return 0;
}
void CAmdEdt_ToolPane::OnNcPaint()
{
	CWindowDC dc(this);
	CDC MemDC;

	
	CRect rcWindow;
	GetWindowRect(&rcWindow);
	rcWindow.OffsetRect(-rcWindow.left, -rcWindow.top);


	CRect rcClient;
	GetClientRect(&rcClient);

	dc.ExcludeClipRect(rcClient.left, rcClient.top,
	rcClient.right, rcClient.bottom);


	MemDC.CreateCompatibleDC(&dc);
	CBitmap bmp;
	bmp.CreateCompatibleBitmap(&dc, rcWindow.Width(), rcWindow.Height());
	MemDC.SelectObject(&bmp);
	MemDC.SetBkMode(TRANSPARENT);

	MemDC.FillSolidRect(rcWindow, CSkinMgr::Get()->m_clrToolPaneBg.ToCOLORREF());
	









	
	









	dc.BitBlt(0, 0, rcWindow.Width(), rcWindow.Height(), &MemDC, 0, 0, SRCCOPY);
	dc.SelectClipRgn(NULL);
	bmp.DeleteObject();
	MemDC.DeleteDC();
}
LRESULT CAmdEdt_ToolPane::OnIdleUpdateCmdUI(WPARAM wParam, LPARAM)
{

	CAmdEdt_MainToolGroup* arrGroups[] = {m_pFileGroup,  m_pEditGroup};
	int nGroups = sizeof(arrGroups) / sizeof(CAmdEdt_MainToolGroup*);
	for (int i = 0; i < nGroups; i++) {
		CAmdEdt_MainToolGroup* pGroup = arrGroups[i];
		if (pGroup) {
			int nBtns = pGroup->GetBtnCount();
			for (int j = 0; j < nBtns; j++) {
				CAmdEdt_MainToolBtn* pBtn = (CAmdEdt_MainToolBtn*)pGroup->GetBtn(j);
				if (pBtn) {
					pBtn->DoUpdate();

					CAmdEdt_ToolBtnGroup* pSubBtns = pBtn->GetSubBtns();
					if (pSubBtns) {
						int n = pSubBtns->GetBtnCount();
						for (int j = 0; j < n; j++) {
							CAmdEdt_MainToolBtn* p = (CAmdEdt_MainToolBtn*)pSubBtns->GetBtn(j);
							if (p->GetCmdID() == ID_MBTN_PROTECT_REMOVEPWD) {
								CCmdUI state;
								state.m_nID = p->GetCmdID();
							}
							
							
							
							p->DoUpdate();

						}
					}
				}
			}
			
		}
	}

	return 0L;
}


BOOL CAmdEdt_ToolPane::PreTranslateMessage(MSG* pMsg)
{
	
	if (pMsg->message == WM_LBUTTONDOWN ||
		pMsg->message == WM_LBUTTONUP ||
		pMsg->message == WM_MOUSEMOVE) {
		if (m_TipCtrl.GetSafeHwnd()) {
			m_TipCtrl.RelayEvent(pMsg);
		}
	}
	
	return CWnd::PreTranslateMessage(pMsg);
}

void CAmdEdt_ToolPane::RegisterPopbarToMainBtn(UINT uID, CWnd* pPopBar)
{
	CAmdEdt_MainToolGroup* arrGroups[] = { m_pFileGroup,  m_pEditGroup};
	int nGroups = sizeof(arrGroups) / sizeof(CAmdEdt_MainToolGroup*);
	for (int i = 0; i < nGroups; i++) {
		CAmdEdt_MainToolGroup* pGroup = arrGroups[i];
		if (pGroup) {
			int nBtns = pGroup->GetBtnCount();
			for (int j = 0; j < nBtns; j++) {
				CAmdEdt_MainToolBtn* pBtn = (CAmdEdt_MainToolBtn*)pGroup->GetBtn(j);
				if (pBtn) {
					CAmdEdt_ToolBtnGroup* pSubBtns = pBtn->GetSubBtns();
					if (pSubBtns) {
						int n = pSubBtns->GetBtnCount();
						for (int j = 0; j < n; j++) {
							CAmdEdt_MainToolBtn* p = (CAmdEdt_MainToolBtn*)pSubBtns->GetBtn(j);
							if (uID == p->GetCmdID()) {
								p->SetPopBar(pPopBar);
								return;
							}

						}
					}
				}
			}

		}
	}
}

void CAmdEdt_ToolPane::GetBtnRect(UINT uID, CRect& rcBtn)
{
	CAmdEdt_MainToolGroup* arrGroups[] = { m_pFileGroup,  m_pEditGroup };
	int nGroups = sizeof(arrGroups) / sizeof(CAmdEdt_MainToolGroup*);
	for (int i = 0; i < nGroups; i++) {
		CAmdEdt_MainToolGroup* pGroup = arrGroups[i];
		if (pGroup) {
			int nBtns = pGroup->GetBtnCount();
			for (int j = 0; j < nBtns; j++) {
				CAmdEdt_MainToolBtn* pBtn = (CAmdEdt_MainToolBtn*)pGroup->GetBtn(j);
				if (pBtn) {
					CAmdEdt_ToolBtnGroup* pSubBtns = pBtn->GetSubBtns();
					if (pSubBtns) {
						int n = pSubBtns->GetBtnCount();
						for (int j = 0; j < n; j++) {
							CAmdEdt_MainToolBtn* p = (CAmdEdt_MainToolBtn*)pSubBtns->GetBtn(j);
							if (uID == p->GetCmdID()) {
								p->GetRect(&rcBtn);
								ClientToScreen(&rcBtn);
								return;
							}

						}
					}
				}
			}

		}
	}
}
CRect CAmdEdt_ToolPane::GetAiBtnPos()
{
	if (m_pEditGroup) {
		CAmdEdt_MainToolBtn* pReadBtn = (CAmdEdt_MainToolBtn*)m_pEditGroup->GetBtn(0);
		if (pReadBtn) {
			CAmdEdt_ReadBarBtn* pRdBarBtn = (CAmdEdt_ReadBarBtn*)pReadBtn->GetSubBtns()->GetBtn(0);
			CAmdEdt_ReadBar* pBar = pRdBarBtn->GetBar();
			if (pBar) {
				CRect rcBtn = pBar->GetLastBtnRect();
				pBar->ClientToScreen(&rcBtn);
				return rcBtn;
			}
		}
	}
	return CRect();
}
void CAmdEdt_ToolPane::UnCheckBtn(UINT uID)
{
	CAmdEdt_MainToolGroup* arrGroups[] = { m_pFileGroup,  m_pEditGroup};
	int nGroups = sizeof(arrGroups) / sizeof(CAmdEdt_MainToolGroup*);
	for (int i = 0; i < nGroups; i++) {
		CAmdEdt_MainToolGroup* pGroup = arrGroups[i];
		if (pGroup) {
			int nBtns = pGroup->GetBtnCount();
			for (int j = 0; j < nBtns; j++) {
				CAmdEdt_MainToolBtn* pBtn = (CAmdEdt_MainToolBtn*)pGroup->GetBtn(j);
				if (pBtn) {
					CAmdEdt_ToolBtnGroup* pSubBtns = pBtn->GetSubBtns();
					if (pSubBtns) {
						int n = pSubBtns->GetBtnCount();
						for (int j = 0; j < n; j++) {
							CAmdEdt_MainToolBtn* p = (CAmdEdt_MainToolBtn*)pSubBtns->GetBtn(j);
							if (uID == p->GetCmdID()) {
								p->SetCheck(FALSE);
								theApp.SetCurTool(TNAME_HAND, TRUE);
								return;
							}

						}
					}
				}
			}

		}
	}
}

void CAmdEdt_ToolPane::ShowToolBarFileMenu(int x_screen, int y_screen)
{
	ShowFileMenuAt(this, x_screen, y_screen);

	CRect rcBtn;
	m_pFileGroup->GetBtnByCmdID(IDM_FILE_OPEN)->GetRect(&rcBtn);
	m_pFileGroup->GetBtnByCmdID(IDM_FILE_OPEN)->SetCheck(FALSE);
	rcBtn.InflateRect(4, 4);
	InvalidateRect(rcBtn);
}

void CAmdEdt_ToolPane::ShowFileMenuAt(CWnd* pOwner, int x_screen, int y_screen)
{
	if (pOwner == NULL) {
		return;
	}
	CPoint pt = CPoint(x_screen, y_screen);
	CAmdEdt_Menu m(pOwner, IDR_MENU_FILE);
	m.SetMinWidth(200);
	m.SetItemHeight(CSkinMgr::Get()->m_nMenuItemHeight);

	UINT uCmd = m.TrackPopupMenu(TPM_LEFTALIGN | TPM_TOPALIGN | TPM_RETURNCMD,
		pt.x, pt.y, pOwner);
	if (uCmd > 0) {
		CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();
		if (pMFrm != NULL) {
			pMFrm->SendMessage(WM_COMMAND, uCmd);
		}
	}
}
BOOL AmdFileGroupLabelFromCmd(UINT uCmdID, CString& csOut)
{
	csOut.Empty();
	struct _Table { const _MainToolGroupBtn* pArr; int n; };
	static const _Table kTables[] = {
		{ g_FileGroup,      _countof(g_FileGroup)      },
		{ g_ViewGroup,      _countof(g_ViewGroup)      },
		{ g_ZoomGroup,      _countof(g_ZoomGroup)      },
		{ g_FitBtns,        _countof(g_FitBtns)        },
		{ g_MainEditGroup,  _countof(g_MainEditGroup)  },
		{ g_BasicGroup,     _countof(g_BasicGroup)     },
		{ g_FindGroup,      _countof(g_FindGroup)      },
		{ g_MenuGroup,      _countof(g_MenuGroup)      },
	};
	for (int t = 0; t < _countof(kTables); ++t) {
		for (int i = 0; i < kTables[t].n; ++i) {
			const _MainToolGroupBtn& e = kTables[t].pArr[i];
			if (e.uCmdID != (int)uCmdID) continue;
			const UINT uStr = (e.uTitleID > 0) ? (UINT)e.uTitleID : e.uTipID;
			if (uStr > 0) {
				csOut = CAmdEdt_LanguageMgr::LoadString("AmindPDF", uStr);
			}
			return !csOut.IsEmpty();
		}
	}
	return FALSE;
}

BOOL AmdFileGroupMenuIconFromCmd(UINT uCmdID, int* pnFamily, int* pnIcon)
{
	if (pnFamily == NULL || pnIcon == NULL) return FALSE;
	for (int i = 0; i < _countof(g_FileGroup); ++i) {
		if (g_FileGroup[i].uCmdID == (int)uCmdID && g_FileGroup[i].bmpID > 0) {
			*pnFamily = 3;   
			*pnIcon = (int)g_FileGroup[i].bmpID;
			return TRUE;
		}
	}
	return FALSE;
}
