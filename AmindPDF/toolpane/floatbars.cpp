







#include "pch.h"

#include "floatbars.h"
#include "filefloatbar.h"
#include "zoomfloatbar.h"
#include "tabfloatbar.h"
#include "customfloatbar.h"        
#include "floatbar.h"               
#include "../widgets/menu.h"        
#include "../Amd_Language.h"        
#include "../resource.h"            
#include "../MainFrm.h"             
#include "../pdfview.h"             
#include "../navviews/pagethumbview.h"  
#include "maintoolbar.h"            

namespace amdfloatbars
{

namespace
{













void _AppendOne(CAmdEdt_Menu& menu, UINT uStrId, UINT uCmd, BOOL bEnabled, BOOL bDismissed)
{
	if (!bEnabled) {
		return;   
	}
	menu.AppendMenuItem(CAmdEdt_LanguageMgr::LoadString("AmindPDF", uStrId), uCmd);
	menu.SetItemCheck(uCmd, bDismissed ? FALSE : TRUE);   
}

}   

void AppendMenuItems(CAmdEdt_Menu& menu)
{
	
	_AppendOne(menu, IDS_FLOATBAR_FILE_TOGGLE, IDM_FLOATBAR_TOGGLE_FILE,
	           amdfilebar::IsEnabled(), amdfilebar::IsDismissed());
	_AppendOne(menu, IDS_FLOATBAR_ZOOM_TOGGLE, IDM_FLOATBAR_TOGGLE_ZOOM,
	           amdmzoombar::IsEnabled(), amdmzoombar::IsDismissed());
	_AppendOne(menu, IDS_FLOATBAR_TAB_TOGGLE, IDM_FLOATBAR_TOGGLE_TAB,
	           amdtabbar::IsEnabled(), amdtabbar::IsDismissed());
	_AppendOne(menu, IDS_FLOATBAR_CUSTOM_TOGGLE, IDM_FLOATBAR_TOGGLE_CUSTOM,
	           amdcustomfloatbar::IsEnabled(), amdcustomfloatbar::IsDismissed());
}

BOOL HandleMenuCommand(UINT uCmd)
{
	switch (uCmd) {
	case IDM_FLOATBAR_TOGGLE_FILE:
		amdfilebar::SetDismissed(amdfilebar::IsDismissed() ? FALSE : TRUE);
		return TRUE;
	case IDM_FLOATBAR_TOGGLE_ZOOM:
		amdmzoombar::SetDismissed(amdmzoombar::IsDismissed() ? FALSE : TRUE);
		return TRUE;
	case IDM_FLOATBAR_TOGGLE_TAB:
		amdtabbar::SetDismissed(amdtabbar::IsDismissed() ? FALSE : TRUE);
		return TRUE;
	case IDM_FLOATBAR_TOGGLE_CUSTOM:
		amdcustomfloatbar::SetDismissed(amdcustomfloatbar::IsDismissed() ? FALSE : TRUE);
		return TRUE;
	default:
		return FALSE;
	}
}

void ApplyFromConfigBody(const CStringA& aBody)
{
	amdfilebar::ApplyFromConfigBody(aBody);
	amdmzoombar::ApplyFromConfigBody(aBody);
	amdtabbar::ApplyFromConfigBody(aBody);
	amdcustomfloatbar::ApplyFromConfigBody(aBody);
}

void Reset()
{
	amdfilebar::Reset();
	amdmzoombar::Reset();
	amdtabbar::Reset();
	amdcustomfloatbar::Reset();
}

void Destroy()
{
	amdfilebar::Destroy();
	amdmzoombar::Destroy();
	amdtabbar::Destroy();
	amdcustomfloatbar::Destroy();
}

void SyncToMainFrame()
{
	amdfilebar::SyncToMainFrame();
	amdmzoombar::SyncToMainFrame();
	amdtabbar::SyncToMainFrame();
	amdcustomfloatbar::SyncToMainFrame();
	
	ApplyDefaultLayout();
}

void OnAppDeactivated()
{
	amdfilebar::OnAppDeactivated();
	amdmzoombar::OnAppDeactivated();
	amdtabbar::OnAppDeactivated();
	amdcustomfloatbar::OnAppDeactivated();
}






int BuiltinBlockerRects(CRect* pOut, int nMax)
{
	if (pOut == NULL || nMax <= 0)
	{
		return 0;
	}
	struct { amdfloat::CBar* pBar; } arr[] = {
		{ amdfilebar::Bar() },
		{ amdtabbar::Bar()  },
		{ amdmzoombar::Bar() },
	};
	int n = 0;
	for (int i = 0; i < _countof(arr) && n < nMax; ++i)
	{
		amdfloat::CBar* pBar = arr[i].pBar;
		
		
		if (pBar == NULL || pBar->GetSafeHwnd() == NULL || !pBar->IsShowing()
		    || !::IsWindowVisible(pBar->GetSafeHwnd()))
		{
			continue;
		}
		
		
		pOut[n] = pBar->ContentRectScreen();
		if (!pOut[n].IsRectEmpty())
		{
			++n;
		}
	}
	return n;
}

void SetShadowSuspended(BOOL b)
{
	amdfilebar::SetShadowSuspended(b);
	amdmzoombar::SetShadowSuspended(b);
	amdtabbar::SetShadowSuspended(b);
	amdcustomfloatbar::SetShadowSuspended(b);
}









void SetRedrawSuspended(BOOL b)
{
	amdfilebar::SetRedrawSuspended(b);
	amdmzoombar::SetRedrawSuspended(b);
	amdtabbar::SetRedrawSuspended(b);
	amdcustomfloatbar::SetRedrawSuspended(b);
}

void OnAppActivated()
{
	amdfilebar::OnAppActivated();
	amdmzoombar::OnAppActivated();
	amdtabbar::OnAppActivated();
	amdcustomfloatbar::OnAppActivated();
}





namespace
{











const int kBarGap = 22;


const int kRowInset = 12;





const int kMaxBlockers = 10;
CRect g_arrBlocked[kMaxBlockers];
int   g_nBlocked = 0;

void _AddBlocker(const CRect& rc)
{
	if (g_nBlocked < kMaxBlockers) {
		g_arrBlocked[g_nBlocked++] = rc;
	}
}





BOOL _HitsAny(const CRect& rc)
{
	for (int i = 0; i < g_nBlocked; i++) {
		CRect tmp;
		if (tmp.IntersectRect(&rc, &g_arrBlocked[i])) {
			return TRUE;
		}
	}
	return FALSE;
}





CPoint _ClampToWork(const CPoint& pt, int w, int h, const CRect& rcWork, int nMinY)
{
	











	CPoint p = pt;
	const int xMin = rcWork.left + kRowInset;
	
	
	
	const int yMin = nMinY;
	const int xMax = rcWork.right - kRowInset - w;
	const int yMax = rcWork.bottom - kRowInset - h;
	if (xMax >= xMin) {
		p.x = max(xMin, min(p.x, xMax));
	}
	else {
		p.x = xMin;   
	}
	if (yMax >= yMin) {
		p.y = max(yMin, min(p.y, yMax));
	}
	else {
		p.y = yMin;
	}
	return p;
}


struct _Anchor
{
	int  x;
	BOOL bRight;   
};











CRect _PlaceOne(amdfloat::CBar* pBar, const _Anchor* pAnchors, int nAnchors, int nNextRowX,
                int nTopY, const CRect& rcWork, BOOL bRow2 = FALSE)
{
	CRect rcNone(0, 0, 0, 0);
	if (pBar == NULL || !pBar->IsShowing() || pBar->IsPlacedByUser()) {
		return rcNone;   
	}
	
	
	const CSize szBar = pBar->BarSizePx();
	const int w = szBar.cx;
	const int h = szBar.cy;
	if (w <= 0 || h <= 0) {
		return rcNone;
	}

	







	const int yBand = nTopY;
	
	const int nMinY = min(rcWork.top + kRowInset, nTopY);

	





	const int kMaxCand = 8;
	CPoint cand[kMaxCand];
	int nCand = 0;
	
	
	
	
	if (!bRow2) {
		for (int k = 0; k < nAnchors && nCand < kMaxCand; k++) {
			cand[nCand++] = CPoint(pAnchors[k].bRight ? (pAnchors[k].x - w) : pAnchors[k].x, yBand);
		}
	}
	for (int k = 0; k < nAnchors && nCand < kMaxCand; k++) {
		cand[nCand++] = CPoint(pAnchors[k].bRight ? (pAnchors[k].x - w) : pAnchors[k].x,
		                       yBand + h + kBarGap);
	}
	if (nCand < kMaxCand) {
		cand[nCand++] = CPoint(rcWork.left + kRowInset, yBand + h + kBarGap);
	}

	









	CPoint pt(0, 0);
	BOOL bPlaced = FALSE;
	for (int k = 0; k < nCand; k++) {
		const CPoint p = _ClampToWork(cand[k], w, h, rcWork, nMinY);
		CRect rcTest(p.x, p.y, p.x + w, p.y + h);
		if (!_HitsAny(rcTest)) {
			pt = p;
			bPlaced = TRUE;
			break;
		}
	}
	if (!bPlaced) {
		
		pt = _ClampToWork(cand[nCand - 1], w, h, rcWork, nMinY);
	}

	pBar->PlaceAtScreen(pt);   

	const CRect rcPlaced(pt.x, pt.y, pt.x + w, pt.y + h);
	_AddBlocker(rcPlaced);     
	return rcPlaced;
}







int _AutoBarWidth(amdfloat::CBar* pBar)
{
	if (pBar == NULL || !pBar->IsShowing() || pBar->IsPlacedByUser()) {
		return 0;
	}
	





	CRect rc;
	pBar->GetWindowRect(&rc);
	if (rc.Width() > 0) {
		return rc.Width();
	}
	const CSize sz = pBar->BarSizePx();
	return (sz.cx > 0) ? sz.cx : 0;
}

}   







static int s_nLayoutTier = FLOAT_ROW_ALL;

void SetLayoutTier(int nTier)
{
	if (nTier < FLOAT_ROW_ALL || nTier > FLOAT_ROW_BAR_ONLY) {
		nTier = FLOAT_ROW_ALL;
	}
	s_nLayoutTier = nTier;
}

int LayoutTier()
{
	return s_nLayoutTier;
}

void SetFileBarCompact(BOOL b)
{
	amdfilebar::SetCompact(b);
}

CRect FitMainToolbar(CMainToolbar* pBar, const CRect& rcView)
{
	CRect rcOut(0, 0, 0, 0);
	if (pBar == NULL) {
		return rcOut;
	}
	
	SyncToMainFrame();

	const int margin = 12;
	const int margin_v = 6;

	int w = 0, h = 0;
	int nTier = FLOAT_ROW_ALL;
	int nUsedL = 0, nUsedR = 0;

	









	SetFileBarCompact(FALSE);
	AutoFloatRowUsage(FLOAT_ROW_ALL, nUsedL, nUsedR);
	int nAvail = rcView.Width() - nUsedL - nUsedR;
	if (nAvail < 1) nAvail = 1;
	
	
	const BOOL bFullShrunk = pBar->ApplySpaceFit(nAvail);
	pBar->CalcSize(w, h);
	if (!bFullShrunk && w <= nAvail) {
		nTier = FLOAT_ROW_ALL;
	}
	else {
		
		SetFileBarCompact(TRUE);
		AutoFloatRowUsage(FLOAT_ROW_ALL, nUsedL, nUsedR);
		nAvail = rcView.Width() - nUsedL - nUsedR;
		if (nAvail < 1) nAvail = 1;
		pBar->ApplySpaceFit(nAvail);
		pBar->CalcSize(w, h);
		if (w <= nAvail) {
			nTier = FLOAT_ROW_ALL;
		}
		else {
			
			nTier = FLOAT_ROW_BAR_ONLY;
			AutoFloatRowUsage(FLOAT_ROW_BAR_ONLY, nUsedL, nUsedR);
			nAvail = rcView.Width() - nUsedL - nUsedR;
			if (nAvail < 1) nAvail = 1;
			pBar->ApplySpaceFit(nAvail);
			pBar->CalcSize(w, h);
		}
	}
	SetLayoutTier(nTier);

	
	const int xMin = max(rcView.left + margin, rcView.left + nUsedL);
	const int xMax = min(rcView.right - margin - w, rcView.right - nUsedR - w);
	int x = (xMax >= xMin) ? (xMin + (xMax - xMin) / 2) : xMin;
	int y = rcView.top + margin_v;
	if (x <= (rcView.left + margin)) {
		x = rcView.left + margin;
	}
	return CRect(x, y, x + w, y + h);
}

BOOL IsFileBarCompact()
{
	return amdfilebar::IsCompact();
}

void ApplyHiddenNamesToFileBar(const CStringArray& arrNames)
{
	amdfilebar::ApplyHiddenNames(arrNames);
}

void RefitActiveToolbar()
{
	CMainFrame* pFrm = (CMainFrame*)AfxGetMainWnd();
	if (pFrm == NULL) {
		return;
	}
	CWnd* pHost = pFrm->GetFloatHostView();
	if (pHost == NULL) {
		return;
	}
	if (pHost->IsKindOf(RUNTIME_CLASS(CAmdEdt_PDFView))) {
		((CAmdEdt_PDFView*)pHost)->CenterMainToolbar();
	}
	else if (pHost->IsKindOf(RUNTIME_CLASS(CAmdEdt_NavPageThumbnView))) {
		((CAmdEdt_NavPageThumbnView*)pHost)->CenterMainToolbar();
	}
}

void DetachFromView(HWND hViewRoot)
{
	CMainFrame* pFrm = (CMainFrame*)AfxGetMainWnd();
	if (pFrm == NULL || hViewRoot == NULL) {
		return;
	}
	amdfloat::CBar* const arr[3] = { amdfilebar::Bar(), amdtabbar::Bar(), amdmzoombar::Bar() };
	for (int i = 0; i < 3; i++) {
		amdfloat::CBar* pBar = arr[i];
		if (pBar == NULL || pBar->GetSafeHwnd() == NULL) {
			continue;
		}
		CWnd* pParent = pBar->GetParent();
		if (pParent == NULL || pParent->GetSafeHwnd() == NULL) {
			continue;
		}
		
		if (pParent->GetSafeHwnd() == hViewRoot || ::IsChild(hViewRoot, pParent->GetSafeHwnd())) {
			pBar->SetParentView(pFrm);                       
			pBar->SetWorkArea(pFrm->GetMDIClientAreaWnd());
			pBar->Hide();                                    
		}
	}
}

void AutoFloatRowUsage(int nTier, int& nLeftNeed, int& nRightNeed)
{
	const int wFile = _AutoBarWidth(amdfilebar::Bar());
	const int wTab  = _AutoBarWidth(amdtabbar::Bar());
	const int wZoom = _AutoBarWidth(amdmzoombar::Bar());

	








	int nLeft = 0;
	int nRight = 0;
	if (nTier == FLOAT_ROW_ALL) {
		nLeft = (wFile > 0 ? (wFile + kBarGap) : 0) + wTab;
		nRight = wZoom;
	}
	else if (nTier == FLOAT_ROW_FILE_DOWN) {
		nLeft = wTab;
		nRight = wZoom;
	}

	
	nLeftNeed  = kRowInset + nLeft  + (nLeft  > 0 ? kBarGap : 0);
	nRightNeed = kRowInset + nRight + (nRight > 0 ? kBarGap : 0);
}

int AutoFloatSideReserve(int nTier)
{
	int nLeftNeed = 0, nRightNeed = 0;
	AutoFloatRowUsage(nTier, nLeftNeed, nRightNeed);
	return max(nLeftNeed, nRightNeed);
}

void ApplyDefaultLayout()
{
	CMainFrame* pFrm = (CMainFrame*)AfxGetMainWnd();
	if (pFrm == NULL) {
		return;
	}
	




	CWnd* pHost = pFrm->GetFloatHostView();
	if (pHost == NULL) {
		return;   
	}

	


	CRect rcWork;
	pHost->GetWindowRect(&rcWork);

	
	const CRect rcViewBar = pFrm->GetFloatHostToolBarPos(pHost);
	const BOOL bHasViewBar = !rcViewBar.IsRectEmpty();

	









	const CRect rcBarContent = pFrm->GetFloatHostToolBarContentRect(pHost);
	const int nTopY = bHasViewBar
	                  ? rcViewBar.top
	                  : (rcBarContent.IsRectEmpty() ? (rcWork.top + kRowInset)
	                                                : rcBarContent.top);

	





	g_nBlocked = 0;
	if (bHasViewBar) {
		_AddBlocker(rcViewBar);
	}
	const CRect rcFind = pFrm->GetFloatHostFindRect(pHost);
	if (!rcFind.IsRectEmpty()) {
		_AddBlocker(rcFind);
	}
	
	
	{
		CRect arrCustom[2];
		const int nCustom = amdcustomfloatbar::BlockerRects(arrCustom, 2);
		for (int i = 0; i < nCustom; ++i) {
			if (!arrCustom[i].IsRectEmpty()) {
				_AddBlocker(arrCustom[i]);
			}
		}
	}

	
	amdfloat::CBar* const arrAll[3] = { amdfilebar::Bar(), amdtabbar::Bar(), amdmzoombar::Bar() };
	for (int i = 0; i < 3; i++) {
		if (arrAll[i] != NULL && arrAll[i]->IsShowing() && arrAll[i]->IsPlacedByUser()) {
			_AddBlocker(arrAll[i]->BarRectScreen());
		}
	}

	



















	const int xLeftDefault = rcWork.left + kRowInset;

	
	amdfloat::CBar* const pFile = amdfilebar::Bar();
	amdfloat::CBar* const pTab  = amdtabbar::Bar();
	amdfloat::CBar* const pZoom = amdmzoombar::Bar();
	const BOOL bFileAuto = (pFile != NULL && pFile->IsShowing() && !pFile->IsPlacedByUser());
	const BOOL bTabAuto  = (pTab  != NULL && pTab->IsShowing()  && !pTab->IsPlacedByUser());
	const BOOL bZoomAuto = (pZoom != NULL && pZoom->IsShowing() && !pZoom->IsPlacedByUser());
	const int wFile = bFileAuto ? pFile->BarSizePx().cx : 0;
	const int wTab  = bTabAuto  ? pTab->BarSizePx().cx  : 0;

	


















	{
		static CRect s_rcLastView(0, 0, 0, 0);
		static CRect s_rcLastBar(0, 0, 0, 0);
		static int   s_nLastMask = -1;
		static CRect s_rcLastPinned[3];
		static int   s_nLastPinned = -1;
		
		
		
		static int   s_nLastTier = -1;
		
		
		static int   s_nLastFileW = -1;

		int nMask = (bFileAuto ? 1 : 0) | (bTabAuto ? 2 : 0) | (bZoomAuto ? 4 : 0);
		CRect arrPinned[3];
		int nPinned = 0;
		amdfloat::CBar* const arrAll2[3] = { pFile, pTab, pZoom };
		for (int i = 0; i < 3; i++) {
			if (arrAll2[i] != NULL && arrAll2[i]->IsShowing() && arrAll2[i]->IsPlacedByUser()) {
				arrPinned[nPinned++] = arrAll2[i]->BarRectScreen();
			}
		}

		const int nTierNow = LayoutTier();
		BOOL bSame = (s_nLastMask == nMask && s_nLastPinned == nPinned
		              && s_nLastTier == nTierNow && s_nLastFileW == wFile
		              && s_rcLastView == rcWork && s_rcLastBar == rcBarContent);
		for (int i = 0; bSame && i < nPinned; i++) {
			if (!(s_rcLastPinned[i] == arrPinned[i])) {
				bSame = FALSE;
			}
		}
		if (bSame) {
			return;   
		}
		s_rcLastView = rcWork;
		s_rcLastBar = rcBarContent;
		s_nLastMask = nMask;
		s_nLastPinned = nPinned;
		s_nLastTier = nTierNow;
		s_nLastFileW = wFile;
		for (int i = 0; i < nPinned && i < 3; i++) {
			s_rcLastPinned[i] = arrPinned[i];
		}
	}

	













	const int xPair = xLeftDefault;

	









	const int nTier = LayoutTier();

	















	if (nTier == FLOAT_ROW_BAR_ONLY) {
		



		const int xL = rcWork.left + kRowInset;
		const _Anchor aZoomRow2[1] = { { xL, FALSE } };
		_PlaceOne(pZoom, aZoomRow2, 1, xL, nTopY, rcWork, TRUE);

		
		const int xTabRight = rcWork.right - kRowInset;
		const _Anchor aTabRow2[1] = { { xTabRight, TRUE } };
		const CRect rcTab2 = _PlaceOne(pTab, aTabRow2, 1, xTabRight, nTopY, rcWork, TRUE);

		const int xFileRight = rcTab2.IsRectEmpty() ? xTabRight : (rcTab2.left - kBarGap);
		const _Anchor aFileRow2[1] = { { xFileRight, TRUE } };
		_PlaceOne(pFile, aFileRow2, 1, xFileRight, nTopY, rcWork, TRUE);

		return;
	}

	{
		








		const int xTabWant = (nTier == FLOAT_ROW_ALL)
		                     ? (xPair + wFile + (wFile > 0 ? kBarGap : 0))
		                     : xLeftDefault;
		const _Anchor aTab[2] = {
			{ xTabWant, FALSE },
			{ bHasViewBar ? (rcViewBar.left - kBarGap) : xLeftDefault, TRUE },
		};
		const CRect rcTab = _PlaceOne(pTab, aTab, 2, xLeftDefault, nTopY, rcWork);

		
















		const int xTabLeft = rcTab.IsRectEmpty() ? xLeftDefault : rcTab.left;
		const _Anchor aFile[2] = {
			{ xTabLeft - kBarGap, TRUE },   
			{ xTabLeft, FALSE },            
		};
		_PlaceOne(pFile, aFile, (nTier == FLOAT_ROW_ALL) ? 2 : 1, xTabLeft, nTopY, rcWork);
	}

	
	{
		const int wZoom = (pZoom != NULL && pZoom->IsShowing() && !pZoom->IsPlacedByUser())
		                  ? pZoom->BarSizePx().cx : 0;
		const int xRight = rcWork.right - kRowInset - wZoom;
		const int xHug = bHasViewBar ? (rcViewBar.right + kBarGap) : xRight;
		const int xZoom = max(xRight, xHug);   

		const _Anchor aZoom[2] = {
			{ xZoom, FALSE },
			{ bHasViewBar ? (rcViewBar.right + kBarGap) : xRight, FALSE },
		};
		_PlaceOne(pZoom, aZoom, 2, xZoom, nTopY, rcWork);
	}
}

}   
