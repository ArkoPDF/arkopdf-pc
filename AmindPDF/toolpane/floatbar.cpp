







#include "pch.h"
#include <vector>

#include "floatbar.h"
#include "../widgets/soft_shadow.h"
#include "../SkinMgr/SkinMgr.h"
#include "../Amd_Register.h"       
#include "../widgets/menu.h"       

namespace amdfloat
{

namespace
{
	
	
	const int kDefaultInset = 12;

	







	const int kMinContentMarginH = 10;
	int MarginH()
	{
		return max(CSkinMgr::Get()->GetMainToolBarMarginH(), kMinContentMarginH);
	}
	int MarginV() { return CSkinMgr::Get()->GetMainToolBarMarginV(); }

	const float kBodyRadius  = 10.0f; 
}

BEGIN_MESSAGE_MAP(CBar, CWnd)
	ON_WM_CREATE()
	ON_WM_DESTROY()
	ON_WM_PAINT()
	ON_WM_ERASEBKGND()
	ON_WM_SIZE()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_WM_SETCURSOR()
	ON_WM_RBUTTONUP()
	ON_MESSAGE(WM_MOUSELEAVE, OnMouseLeave)
	ON_MESSAGE(WM_IDLEUPDATECMDUI, OnIdleUpdateCmdUI)
	ON_MESSAGE(WM_AMD_THEME_CHANGED, OnThemeChanged)
END_MESSAGE_MAP()

LRESULT CBar::OnThemeChanged(WPARAM , LPARAM )
{
	CSkinMgr* p = CSkinMgr::Get();
	if (p != NULL) {
		
		m_TipInfo.m_clrFill = p->m_clrTabHov.ToCOLORREF();
		m_TipInfo.m_clrBorder = p->m_clrDlgBlockBorder.ToCOLORREF();
		m_TipInfo.m_clrText = p->m_clrText61.ToCOLORREF();
		if (m_TipCtrl.GetSafeHwnd()) {
			m_TipCtrl.SetParams(&m_TipInfo);
		}
	}
	Invalidate();
	return 0;
}

CBar::CBar()
	: m_pContent(NULL)
	, m_pWorkArea(NULL)
	, m_pShadow(NULL)
	, m_bDragging(FALSE)
	, m_bTracking(FALSE)
	, m_bShowing(FALSE)
	, m_nPreferredHeight(0)
	, m_bLocalLoaded(FALSE)
	, m_bDismissed(FALSE)
	, m_nOffX(-1)
	, m_nOffY(-1)
	, m_szLastRgn(0, 0)
	, m_bShadowSuspended(FALSE)
	, m_bRedrawSuspended(FALSE)
{
}

CBar::~CBar()
{
	
	if (m_pShadow != NULL) {
		delete m_pShadow;
		m_pShadow = NULL;
	}
	
}

BOOL CBar::Create(LPCTSTR pszKey, IContent* pContent, CWnd* pParent, CWnd* pWorkArea)
{
	if (pContent == NULL || pParent == NULL) {
		return FALSE;
	}
	if (GetSafeHwnd() != NULL) {
		return TRUE;   
	}

	m_csKey = pszKey;
	m_pContent = pContent;
	m_pWorkArea = pWorkArea;

	













	LPCTSTR pszClass = AfxRegisterWndClass(0,
	                                        ::LoadCursor(NULL, IDC_ARROW), NULL, NULL);
	
	if (!CWnd::CreateEx(WS_EX_TOOLWINDOW, pszClass, _T(""),
	                    WS_CHILD | WS_CLIPSIBLINGS, CRect(0, 0, 0, 0), pParent, 0)) {
		return FALSE;
	}

	
	if (m_pContent->UseLayered()) {
		ModifyStyleEx(0, WS_EX_LAYERED, 0);
	}

	
	
	if (!m_pContent->Create(this)) {
		DestroyWindow();
		return FALSE;
	}

	ResizeToContent();
	return TRUE;
}

int CBar::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1) {
		return -1;
	}

	
	m_TipCtrl.Create(this);
	m_TipInfo.m_bDrawDescription = TRUE;
	m_TipInfo.m_bDrawIcon = FALSE;
	m_TipInfo.m_bBoldLabel = TRUE;
	m_TipInfo.m_bRoundedCorners = TRUE;
	m_TipInfo.m_clrFill = CSkinMgr::Get()->m_clrTabHov.ToCOLORREF();
	
	m_TipInfo.m_clrBorder = CSkinMgr::Get()->m_clrDlgBlockBorder.ToCOLORREF();
	m_TipInfo.m_clrText = CSkinMgr::Get()->m_clrText61.ToCOLORREF();
	m_TipCtrl.SetParams(&m_TipInfo);
	return 0;
}

void CBar::OnDestroy()
{
	
	softshadow::UnregisterViewBarShadow(GetSafeHwnd());
	m_TipCtrl.DestroyWindow();
	CWnd::OnDestroy();
}

BOOL CBar::PreTranslateMessage(MSG* pMsg)
{
	if (m_TipCtrl.GetSafeHwnd()) {
		m_TipCtrl.RelayEvent(pMsg);
	}
	return CWnd::PreTranslateMessage(pMsg);
}





CSize CBar::BarSize()
{
	CSize sz(0, 0);
	if (m_pContent == NULL) {
		return sz;
	}
	int w = 0, h = 0;
	m_pContent->CalcSize(w, h);
	
	
	
	
	sz.cx = w + 2 * MarginH();
	sz.cy = h + 2 * MarginV();
	










	if (m_nPreferredHeight > 0) {
		sz.cy = m_nPreferredHeight;
	}
	return sz;
}

void CBar::SetAppForeground(BOOL b)
{
	m_bAppForeground = b;
	if (m_pShadow != NULL) {
		m_pShadow->SetAppForeground(b);
	}
}

void CBar::DropShadowNow()
{
	if (m_pShadow != NULL) {
		m_pShadow->ForceOff();
	}
}

void CBar::LayContent()
{
	if (m_pContent == NULL || GetSafeHwnd() == NULL) {
		return;
	}
	CRect rc;
	GetClientRect(&rc);
	if (rc.IsRectEmpty()) {
		return;
	}
	
	rc.DeflateRect(MarginH(), MarginV());
	if (rc.right <= rc.left || rc.bottom <= rc.top) {
		return;
	}
	m_pContent->Layout(rc);
	if (m_TipCtrl.GetSafeHwnd()) {
		m_pContent->UpdateToolTip(m_TipCtrl);   
	}
	






	if (GetSafeHwnd() != NULL) {
		Invalidate(FALSE);
	}
}

void CBar::SetParentView(CWnd* pView)
{
	if (GetSafeHwnd() == NULL || pView == NULL || pView->GetSafeHwnd() == NULL) {
		return;
	}
	if (GetParent() == pView) {
		SetWorkArea(pView);
		return;
	}

	





	SetParent(pView);
	SetWorkArea(pView);

	
	SetWindowPos(&wndTop, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
	ResizeToContent();
}

void CBar::SetWorkArea(CWnd* pWnd)
{
	const BOOL bChanged = (pWnd != m_pWorkArea);
	m_pWorkArea = pWnd;
	
	
	
	if (bChanged && GetSafeHwnd() != NULL) {
		SetWindowPos(&wndTop, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
	}
	SyncShadow(m_bShowing);
}

CRect CBar::WorkAreaRect()
{
	CWnd* pParent = GetParent();
	if (pParent == NULL) {
		return CRect(0, 0, 0, 0);
	}
	if (m_pWorkArea == NULL || m_pWorkArea->GetSafeHwnd() == NULL) {
		CRect rc;
		pParent->GetClientRect(&rc);
		return rc;
	}
	
	CRect rc;
	m_pWorkArea->GetWindowRect(&rc);
	pParent->ScreenToClient(&rc);
	return rc;
}

void CBar::ApplyPos(BOOL bRaise)
{
	if (GetSafeHwnd() == NULL) {
		return;
	}
	
	
	LoadLocalOnce();
	const CSize sz = BarSize();
	if (sz.cx <= 0 || sz.cy <= 0) {
		return;
	}

	
















	if (!IsPlacedByUser()) {
		LayContent();
		SyncShadow(m_bShowing);
		return;
	}

	const CRect rcWork = WorkAreaRect();

	
	int x = (m_nOffX < 0) ? (rcWork.left + kDefaultInset) : (rcWork.left + m_nOffX);
	int y = (m_nOffY < 0) ? (rcWork.top + kDefaultInset) : (rcWork.top + m_nOffY);

	
	const int xMax = rcWork.right - sz.cx;
	const int yMax = rcWork.bottom - sz.cy;
	if (xMax >= rcWork.left) {
		x = max(rcWork.left, min(x, xMax));
	}
	else {
		x = rcWork.left;   
	}
	if (yMax >= rcWork.top) {
		y = max(rcWork.top, min(y, yMax));
	}
	else {
		y = rcWork.top;
	}

	
	
	
	





	{
		CRect rcCur;
		GetWindowRect(&rcCur);
		if (rcCur.left != x || rcCur.top != y
		    || rcCur.Width() != sz.cx || rcCur.Height() != sz.cy) {
			MoveSelfAndShadow(x, y, sz.cx, sz.cy, bRaise);   
		}
	}

	
	
	LayContent();

	
	SyncShadow(m_bShowing);
}











void CBar::MoveSelfAndShadow(int x, int y, int cx, int cy, BOOL bRaise)
{
	









	















	CRect rcOld;
	GetWindowRect(&rcOld);          

	SetWindowPos(bRaise ? &wndTop : NULL, x, y, cx, cy,
	             SWP_NOACTIVATE | (bRaise ? 0 : SWP_NOZORDER) | SWP_NOREDRAW);

	
	CWnd* pParent = GetParent();
	if (pParent != NULL && pParent->GetSafeHwnd() != NULL) {
		CRect rcNew(x, y, x + cx, y + cy);
		CRect rcUnion;
		rcUnion.UnionRect(&rcOld, &rcNew);
		pParent->ScreenToClient(&rcUnion);
		pParent->InvalidateRect(&rcUnion, FALSE);
	}
	
	Invalidate(FALSE);

	
	SyncShadow(m_bShowing);
}


























void CBar::SuspendRedraw(BOOL b)
{
	if (m_bRedrawSuspended == b) {
		return;
	}
	m_bRedrawSuspended = b;
	if (GetSafeHwnd() == NULL) {
		return;
	}
	SetRedraw(b ? FALSE : TRUE);
	if (!b) {
		
		RedrawWindow(NULL, NULL, RDW_INVALIDATE | RDW_UPDATENOW);
	}
}

void CBar::SuspendShadow(BOOL b)
{
	if (m_bShadowSuspended == b) {
		return;
	}
	m_bShadowSuspended = b;
	if (b) {
		SyncShadow(FALSE);      
	}
	
}

void CBar::ReSync()
{
	if (GetSafeHwnd() == NULL) {
		return;
	}
	ApplyPos(TRUE);
	if (m_bShowing) {
		ShowWindow(SW_SHOW);
	}
	
	LayContent();
}

BOOL CBar::IsPlacedByUser()
{
	LoadLocalOnce();   
	return (m_nOffX >= 0 && m_nOffY >= 0) ? TRUE : FALSE;
}

CSize CBar::BarSizePx()
{
	return BarSize();
}

CRect CBar::BarRectScreen()
{
	CRect rc(0, 0, 0, 0);
	if (GetSafeHwnd() == NULL) {
		return rc;
	}
	GetWindowRect(&rc);
	return rc;
}

void CBar::ContentMargins(int* pnH, int* pnV)
{
	if (pnH != NULL) { *pnH = MarginH(); }
	if (pnV != NULL) { *pnV = MarginV(); }
}

CRect CBar::ContentRectScreen()
{
	CRect rc(0, 0, 0, 0);
	if (GetSafeHwnd() == NULL) {
		return rc;
	}
	GetWindowRect(&rc);
	rc.DeflateRect(MarginH(), MarginV());
	return rc;
}

void CBar::PlaceAtScreen(const CPoint& ptTopLeftScreen)
{
	if (GetSafeHwnd() == NULL) {
		return;
	}
	








	const CSize sz = BarSize();
	if (sz.cx <= 0 || sz.cy <= 0) {
		return;
	}

	















	












	{
		CRect rcCur;
		GetWindowRect(&rcCur);
		if (rcCur.left == ptTopLeftScreen.x && rcCur.top == ptTopLeftScreen.y
		    && rcCur.Width() == sz.cx && rcCur.Height() == sz.cy) {
			












			if (GetWindow(GW_HWNDPREV) != NULL) {
				SetWindowPos(&wndTop, 0, 0, 0, 0,
				             SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
			}
			return;
		}
	}

	CPoint pt = ptTopLeftScreen;
	CWnd* pParent = GetParent();
	if (pParent != NULL && pParent->GetSafeHwnd() != NULL) {
		pParent->ScreenToClient(&pt);
	}
	





	MoveSelfAndShadow(pt.x, pt.y, sz.cx, sz.cy, TRUE);   

	
	LayContent();
	SyncShadow(m_bShowing);
	





	Invalidate(FALSE);
}

void CBar::ResizeToContent()
{
	if (GetSafeHwnd() == NULL) {
		return;
	}
	







	const CSize sz = BarSize();
	if (sz.cx > 0 && sz.cy > 0) {
		CRect rc;
		GetWindowRect(&rc);
		if (rc.Width() != sz.cx || rc.Height() != sz.cy) {
			CWnd* pParent = GetParent();
			if (pParent != NULL && pParent->GetSafeHwnd() != NULL) {
				



				int x = rc.left;
				int y = rc.top;
				if (m_pContent != NULL) {
					if (m_pContent->ResizeKeepRight()) x = rc.right - sz.cx;
					if (m_pContent->ResizeKeepBottom()) y = rc.bottom - sz.cy;
				}
				CPoint pt(x, y);
				pParent->ScreenToClient(&pt);
				SetWindowPos(NULL, pt.x, pt.y, sz.cx, sz.cy,
				             SWP_NOZORDER | SWP_NOACTIVATE);
			}
		}
	}
	ApplyPos(TRUE);
	
	
	if (m_bShowing && !IsWindowVisible()) {
		ShowWindow(SW_SHOW);
	}
	
	if (m_pContent != NULL && m_pContent->UseLayered()) {
		RenderLayered();
	}
}











void CBar::RenderLayered()
{
	if (m_pContent == NULL || GetSafeHwnd() == NULL) {
		return;
	}
	



	if ((::GetWindowLong(GetSafeHwnd(), GWL_EXSTYLE) & WS_EX_LAYERED) == 0) {
		ModifyStyleEx(0, WS_EX_LAYERED, 0);
	}
	CRect rc;
	GetClientRect(&rc);
	const int w = rc.Width();
	const int h = rc.Height();
	if (w <= 0 || h <= 0) {
		return;
	}

	HDC hScreen = ::GetDC(NULL);
	if (hScreen == NULL) {
		return;
	}

	BITMAPINFO bi;
	memset(&bi, 0, sizeof(bi));
	bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
	bi.bmiHeader.biWidth = w;
	bi.bmiHeader.biHeight = -h;          
	bi.bmiHeader.biPlanes = 1;
	bi.bmiHeader.biBitCount = 32;
	bi.bmiHeader.biCompression = BI_RGB;

	void* pColor = NULL;
	void* pMask = NULL;
	HBITMAP hColor = ::CreateDIBSection(hScreen, &bi, DIB_RGB_COLORS, &pColor, NULL, 0);
	HBITMAP hMask = ::CreateDIBSection(hScreen, &bi, DIB_RGB_COLORS, &pMask, NULL, 0);
	if (hColor == NULL || hMask == NULL || pColor == NULL || pMask == NULL) {
		if (hColor != NULL) ::DeleteObject(hColor);
		if (hMask != NULL) ::DeleteObject(hMask);
		::ReleaseDC(NULL, hScreen);
		return;
	}
	memset(pColor, 0, (size_t)w * h * 4);
	memset(pMask, 0, (size_t)w * h * 4);

	HDC hdcColor = ::CreateCompatibleDC(hScreen);
	HDC hdcMask = ::CreateCompatibleDC(hScreen);
	HBITMAP hOldColor = (HBITMAP)::SelectObject(hdcColor, hColor);
	HBITMAP hOldMask = (HBITMAP)::SelectObject(hdcMask, hMask);

	
	
	{
		Gdiplus::Graphics g(hdcColor);
		g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
		CDC dc;
		dc.Attach(hdcColor);
		IPDF_WindowsDevice* pWin = PDSDK_CreateWindowsDevice();
		if (pWin != NULL) {
			pWin->Attach(hdcColor);
		}
		m_pContent->Draw(g, &dc, pWin);
		if (pWin != NULL) {
			pWin->Release();
		}
		dc.Detach();
	}
	
	{
		Gdiplus::Graphics g(hdcMask);
		g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
		m_pContent->DrawAlphaMask(g, w, h);
	}
	
	{
		BYTE* c = (BYTE*)pColor;
		const BYTE* m = (const BYTE*)pMask;
		const int n = w * h;
		for (int i = 0; i < n; ++i) {
			c[i * 4 + 3] = m[i * 4 + 1];   
		}
	}
	
	{
		CRect wrc;
		GetWindowRect(&wrc);
		POINT ptDst = { wrc.left, wrc.top };
		



		HWND hParent = ::GetParent(GetSafeHwnd());
		if (hParent != NULL) {
			::ScreenToClient(hParent, &ptDst);
		}
		SIZE size = { w, h };
		POINT ptSrc = { 0, 0 };
		BLENDFUNCTION bf;
		bf.BlendOp = AC_SRC_OVER;
		bf.BlendFlags = 0;
		bf.SourceConstantAlpha = 255;
		bf.AlphaFormat = AC_SRC_ALPHA;
		::UpdateLayeredWindow(GetSafeHwnd(), hScreen, &ptDst, &size, hdcColor,
		                      &ptSrc, 0, &bf, ULW_ALPHA);
	}

	::SelectObject(hdcColor, hOldColor);
	::SelectObject(hdcMask, hOldMask);
	::DeleteDC(hdcColor);
	::DeleteDC(hdcMask);
	::DeleteObject(hColor);
	::DeleteObject(hMask);
	::ReleaseDC(NULL, hScreen);
}

void CBar::Show()
{
	m_bShowing = TRUE;
	ResizeToContent();      
	SyncShadow(TRUE);
	
	Invalidate(FALSE);
}

void CBar::Hide()
{
	m_bShowing = FALSE;
	if (GetSafeHwnd() != NULL) {
		ShowWindow(SW_HIDE);
	}
	SyncShadow(FALSE);      
}

void CBar::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);

	
	
	









	CRect rc;
	GetClientRect(&rc);
	const CSize szNow(rc.Width(), rc.Height());
	if (szNow.cx > 0 && szNow.cy > 0 && szNow != m_szLastRgn) {
		m_szLastRgn = szNow;   

		if (m_pContent != NULL && m_pContent->UseLayered()) {
			
			SetWindowRgn(NULL, FALSE);
		}
		else {
			CRgn rgn;
			const BOOL bCustomRegion =
				(m_pContent != NULL && m_pContent->CreateFrameRegion(rgn));
			if (!bCustomRegion) {
				if (m_pContent != NULL && m_pContent->DrawOwnFrame()) {
					
					rgn.CreateEllipticRgn(rc.left, rc.top, rc.right, rc.bottom);
				}
				else {
					
					rgn.CreateRoundRectRgn(rc.left, rc.top, rc.right, rc.bottom, 10, 10);
				}
			}
			if (rgn.GetSafeHandle() != NULL) {
				
				SetWindowRgn((HRGN)rgn.Detach(), TRUE);
			}
		}
	}

	
	LayContent();
}

void CBar::InvalidateFrameRegion()
{
	m_szLastRgn = CSize(0, 0);
	CRect rc;
	GetClientRect(&rc);
	if (rc.Width() > 0 && rc.Height() > 0)
	{
		OnSize(SIZE_RESTORED, rc.Width(), rc.Height());
	}
}





BOOL CBar::OnEraseBkgnd(CDC* )
{
	return TRUE;   
}

void CBar::OnPaint()
{
	CPaintDC dc(this);
	CRect rcClient;
	GetClientRect(rcClient);
	if (rcClient.IsRectEmpty()) {
		return;
	}

	
	if (m_pContent != NULL && m_pContent->UseLayered()) {
		RenderLayered();
		return;
	}

	
	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(&dc, rcClient.Width(), rcClient.Height());
	CBitmap* pOldBmp = memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	







	







	memDC.FillSolidRect(rcClient, pSkinMgr->m_clrMainToolBarBg.ToCOLORREF());

	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);

	






	










	










	










	








	const BOOL bOwnFrame = (m_pContent != NULL && m_pContent->DrawOwnFrame());
	if (!bOwnFrame) {
		CRect rcBorder = rcClient;
		rcBorder.bottom -= 1;
		rcBorder.right -= 1;
		CSkinMgr::DrawRoundRect(g, rcBorder, kBodyRadius, 1,
		                        pSkinMgr->m_clrMainToolBarBorder, TRUE, pSkinMgr->m_clrMainToolBarBg);
	}

	if (m_pContent != NULL) {
		IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
		if (pWinDC != NULL) {
			pWinDC->Attach(memDC.GetSafeHdc());
			m_pContent->Draw(g, &memDC, pWinDC);
			pWinDC->Release();
		}
	}

	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	memDC.SelectObject(pOldBmp);
	memBmp.DeleteObject();
	memDC.DeleteDC();
}

void CBar::SyncShadow(BOOL bShow)
{
	if (GetSafeHwnd() == NULL) {
		return;
	}
	if (m_bShadowSuspended) {
		bShow = FALSE;   
	}

	




	HWND hView = (m_pWorkArea != NULL) ? m_pWorkArea->GetSafeHwnd() : NULL;
	









	const BOOL bWorkAreaVisible = (m_pWorkArea != NULL
	                               && m_pWorkArea->GetSafeHwnd() != NULL
	                               && m_pWorkArea->IsWindowVisible());
	if (bWorkAreaVisible && softshadow::IsViewShadowHost(hView)) {
		if (m_pShadow != NULL) {
			m_pShadow->ForceOff();        
		}
		if (bShow) {
			
			
			
			
			
			
			
			int nBall = 0;
			int nStem = 0;
			int nTotal = 0;
			BOOL bDown = TRUE;
			int nExpand = 0;
			if (m_pContent != NULL && m_pContent->GetShadowShape(&nBall, &nStem, &nTotal, &bDown, &nExpand)) {
				softshadow::RegisterViewBarShadowShape(hView, GetSafeHwnd(),
				                                       softshadow::ViewBarShadowStyle_Bar,
				                                       nBall, nStem, nTotal, bDown, nExpand);
			}
			else {
				softshadow::RegisterViewBarShadow(hView, GetSafeHwnd(),
				                                  softshadow::ViewBarShadowStyle_Bar,
				                                  kBodyRadius / 2);
			}
		}
		else {
			softshadow::UnregisterViewBarShadow(GetSafeHwnd());
		}
		return;
	}

	









	softshadow::UnregisterViewBarShadow(GetSafeHwnd());
	if (m_pShadow != NULL) {
		m_pShadow->ForceOff();
	}
}





void CBar::OnLButtonDown(UINT nFlags, CPoint point)
{
	if (m_pContent == NULL) {
		CWnd::OnLButtonDown(nFlags, point);
		return;
	}

	




	if (m_pContent->IsDragArea(point)) {
		m_bDragging = TRUE;
		GetWindowRect(&m_rcDragOrg);
		GetCursorPos(&m_ptDragCursor);
		SetCapture();
	}
	else {
		m_pContent->OnLButtonDown(point);
	}
	CWnd::OnLButtonDown(nFlags, point);
}

BOOL CBar::OnSetCursor(CWnd* , UINT , UINT )
{
	





	::SetCursor(::LoadCursor(NULL, IDC_ARROW));
	return TRUE;
}

void CBar::OnMouseMove(UINT nFlags, CPoint point)
{
	if (m_bDragging && this == GetCapture()) {
		CPoint ptCur;
		GetCursorPos(&ptCur);

		CRect rcWin = m_rcDragOrg;
		rcWin.OffsetRect(ptCur.x - m_ptDragCursor.x, ptCur.y - m_ptDragCursor.y);

		
		CRect rcWork;
		if (m_pWorkArea != NULL && m_pWorkArea->GetSafeHwnd() != NULL) {
			m_pWorkArea->GetWindowRect(&rcWork);
		}
		else {
			GetParent()->GetWindowRect(&rcWork);
		}
		const int xMax = rcWork.right - rcWin.Width();
		const int yMax = rcWork.bottom - rcWin.Height();
		if (xMax >= rcWork.left) {
			rcWin.left = max(rcWork.left, min(rcWin.left, xMax));
		}
		else {
			rcWin.left = rcWork.left;
		}
		if (yMax >= rcWork.top) {
			rcWin.top = max(rcWork.top, min(rcWin.top, yMax));
		}
		else {
			rcWin.top = rcWork.top;
		}

		CWnd* pParent = GetParent();
		
		CRect rcOldScreen;
		GetWindowRect(&rcOldScreen);

		CPoint ptNew = rcWin.TopLeft();
		pParent->ScreenToClient(&ptNew);
		SetWindowPos(NULL, ptNew.x, ptNew.y, 0, 0,
		             SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
		SyncShadow(m_bShowing);     
		
		softshadow::UpdateViewBarShadow(GetSafeHwnd(), TRUE);

		










		if (pParent != NULL && pParent->GetSafeHwnd() != NULL) {
			CRect rcOld = rcOldScreen;
			pParent->ScreenToClient(&rcOld);
			pParent->InvalidateRect(&rcOld, TRUE);
			pParent->UpdateWindow();
		}
	}
	else {
		if (!m_bTracking) {
			TRACKMOUSEEVENT tme;
			tme.cbSize = sizeof(tme);
			tme.hwndTrack = m_hWnd;
			tme.dwFlags = TME_LEAVE | TME_HOVER;
			tme.dwHoverTime = 1;
			if (_TrackMouseEvent(&tme)) {
				m_bTracking = TRUE;
			}
		}
		if (m_pContent != NULL) {
			m_pContent->OnMouseMove(point);
		}
	}
	CWnd::OnMouseMove(nFlags, point);
}

void CBar::OnLButtonUp(UINT nFlags, CPoint point)
{
	if (m_bDragging) {
		
		m_bDragging = FALSE;
		if (this == GetCapture()) {
			ReleaseCapture();
		}
		CRect rcWin, rcWork;
		GetWindowRect(&rcWin);
		if (m_pWorkArea != NULL && m_pWorkArea->GetSafeHwnd() != NULL) {
			m_pWorkArea->GetWindowRect(&rcWork);
		}
		else {
			GetParent()->GetWindowRect(&rcWork);
		}
		m_nOffX = rcWin.left - rcWork.left;
		m_nOffY = rcWin.top - rcWork.top;
		SavePos();
	}
	else if (m_pContent != NULL) {
		m_pContent->OnLButtonUp(point);
	}
	CWnd::OnLButtonUp(nFlags, point);
}

LRESULT CBar::OnMouseLeave(WPARAM , LPARAM )
{
	m_bTracking = FALSE;
	if (m_pContent != NULL) {
		m_pContent->OnMouseLeave();
	}
	Invalidate(FALSE);
	return 0;
}

LRESULT CBar::OnIdleUpdateCmdUI(WPARAM , LPARAM )
{
	if (m_pContent != NULL) {
		m_pContent->OnIdleUpdate();   
	}
	
	
	if (m_pShadow != NULL && m_bShowing) {
		m_pShadow->EnsureAboveOwner();
	}
	return 0L;
}





void CBar::OnRButtonUp(UINT nFlags, CPoint point)
{
	CAmdEdt_Menu menu(this, 0);       
	menu.SetItemHeight(CSkinMgr::Get()->m_nMenuItemHeight);
	
	
	
	menu.AppendMenuItem(L"关闭浮动工具栏", IDM_FLOATBAR_CLOSE);

	CRect rc;
	GetWindowRect(&rc);
	UINT uCmd = menu.TrackPopupMenu(TPM_LEFTALIGN | TPM_TOPALIGN | TPM_RETURNCMD,
	                                rc.left, rc.bottom, this);
	if (uCmd == IDM_FLOATBAR_CLOSE) {
		SetDismissedByUser(TRUE);
		Hide();
		if (m_pContent != NULL) {
			m_pContent->OnDismissedByUser();   
		}
	}
	CWnd::OnRButtonUp(nFlags, point);
}





void CBar::LoadLocalOnce()
{
	if (m_bLocalLoaded) {
		return;
	}
	m_bLocalLoaded = TRUE;
	if (m_csKey.IsEmpty()) {
		return;
	}
	CAmdEdt_RegisterMgr reg;
	m_bDismissed = (reg.GetProfileInt(m_csKey, L"Dismissed", 0) != 0);
	m_nOffX = (int)reg.GetProfileInt(m_csKey, L"PosX", (UINT)-1);
	m_nOffY = (int)reg.GetProfileInt(m_csKey, L"PosY", (UINT)-1);
}

BOOL CBar::IsDismissedByUser()
{
	LoadLocalOnce();
	return m_bDismissed;
}

void CBar::SetDismissedByUser(BOOL b)
{
	LoadLocalOnce();
	m_bDismissed = b;
	SaveDismissed();
}

void CBar::SavePos()
{
	if (m_csKey.IsEmpty()) {
		return;
	}
	CAmdEdt_RegisterMgr reg;
	reg.WriteProfileInt(m_csKey, L"PosX", m_nOffX);
	reg.WriteProfileInt(m_csKey, L"PosY", m_nOffY);
	






	reg.WriteProfileInt(m_csKey, L"Moved", 1);
}

void CBar::SaveDismissed()
{
	if (m_csKey.IsEmpty()) {
		return;
	}
	CAmdEdt_RegisterMgr reg;
	reg.WriteProfileInt(m_csKey, L"Dismissed", m_bDismissed ? 1 : 0);
}

}   
