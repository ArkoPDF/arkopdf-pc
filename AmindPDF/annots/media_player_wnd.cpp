#include "pch.h"
#include "../SkinMgr/SkinMgr.h"
#include "media_player_wnd.h"

#include "media_util.h"
#include "../PDSDK/include/ipdf_annots.h"

#include <mfapi.h>
#include <mfplay.h>
#include <mfidl.h>
#include <mferror.h>
#include <evr.h>
#include <shlwapi.h>

#pragma comment(lib, "mfplat.lib")
#pragma comment(lib, "mfplay.lib")
#pragma comment(lib, "mfuuid.lib")
#pragma comment(lib, "shlwapi.lib")
#pragma comment(lib, "ole32.lib")

#define WM_APP_MEDIA_VIDEO_CLICK	(WM_APP + 137)

#ifdef _DEBUG
static void _MediaPlayerLog(const char* pszFmt, ...)
{
	wchar_t szTmp[MAX_PATH] = {0};
	GetTempPathW(MAX_PATH, szTmp);
	wcscat_s(szTmp, L"arkomedia_player.log");
	FILE* fp = _wfopen(szTmp, L"a");
	if (NULL == fp) {
		return;
	}
	va_list args;
	va_start(args, pszFmt);
	vfprintf(fp, pszFmt, args);
	va_end(args);
	fclose(fp);
}
#else
#define _MediaPlayerLog(...)	((void)0)
#endif

static const int kCtrlHeight = 44;
static const int kBtnSize = 28;
static const int kVideoChildID = 0x2301;

static CAmdMediaPlayerWnd* s_pActivePlayer = NULL;

#define MEDIA_TITLE_VIDEO	L"Video"
#define MEDIA_TITLE_AUDIO	L"Audio"
#define MEDIA_CANNOT_PLAY	L"Cannot play this media.\n\nThe codec may be unsupported (for example HEVC requires a system extension), or the file is damaged."





BEGIN_MESSAGE_MAP(CAmdMediaVideoWnd, CWnd)
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_ERASEBKGND()
END_MESSAGE_MAP()

CAmdMediaVideoWnd::CAmdMediaVideoWnd()
	: m_bLBtnDown(FALSE)
{
}

CAmdMediaVideoWnd::~CAmdMediaVideoWnd()
{
}

void CAmdMediaVideoWnd::OnLButtonDown(UINT nFlags, CPoint point)
{
	m_bLBtnDown = TRUE;
	CWnd::OnLButtonDown(nFlags, point);
}

void CAmdMediaVideoWnd::OnLButtonUp(UINT nFlags, CPoint point)
{
	if (m_bLBtnDown) {
		m_bLBtnDown = FALSE;
		CWnd* pParent = GetParent();
		if (NULL != pParent && ::IsWindow(pParent->GetSafeHwnd())) {
			pParent->PostMessage(WM_APP_MEDIA_VIDEO_CLICK, 0, 0);
		}
	}
	CWnd::OnLButtonUp(nFlags, point);
}

BOOL CAmdMediaVideoWnd::OnEraseBkgnd(CDC* pDC)
{
	
	CRect rc;
	GetClientRect(&rc);
	pDC->FillSolidRect(rc, RGB(0, 0, 0));
	return TRUE;
}





BEGIN_MESSAGE_MAP(CAmdMediaPlayerWnd, CWnd)
	ON_WM_CREATE()
	ON_WM_DESTROY()
	ON_WM_PAINT()
	ON_WM_ERASEBKGND()
	ON_WM_SIZE()
	ON_WM_TIMER()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_WM_MOUSEWHEEL()
	ON_WM_CLOSE()
	ON_WM_KEYDOWN()
	ON_MESSAGE(WM_APP_MEDIA_VIDEO_CLICK, &CAmdMediaPlayerWnd::OnVideoClickMsg)
END_MESSAGE_MAP()

CAmdMediaPlayerWnd::CAmdMediaPlayerWnd()
	: m_pDocument(NULL)
	, m_pPageView(NULL)
	, m_pAnnot(NULL)
	, m_bAudio(FALSE)
	, m_bCoInit(FALSE)
	, m_bMFStarted(FALSE)
	, m_pPlayer(NULL)
	, m_pItem(NULL)
	, m_bPlaying(FALSE)
	, m_bEnded(FALSE)
	, m_bDraggingSeek(FALSE)
	, m_bHoverPlay(FALSE)
	, m_bHoverMute(FALSE)
	, m_bHoverFull(FALSE)
	, m_bMute(FALSE)
	, m_bFullScreen(FALSE)
	, m_bDocked(FALSE)
	, m_bWasDocked(FALSE)
	, m_hDockParent(NULL)
	, m_dwStyleRestore(0)
	, m_dwExStyleRestore(0)
	, m_bHoverClose(FALSE)
	, m_nVolume(100)
	, m_fDuration(0.0)
	, m_fPosition(0.0)
{
}

CAmdMediaPlayerWnd::~CAmdMediaPlayerWnd()
{
}

CAmdMediaPlayerWnd* CAmdMediaPlayerWnd::GetActive()
{
	return s_pActivePlayer;
}

void CAmdMediaPlayerWnd::CloseActive()
{
	if (NULL != s_pActivePlayer && ::IsWindow(s_pActivePlayer->GetSafeHwnd())) {
		s_pActivePlayer->SendMessage(WM_CLOSE);
	}
}

void CAmdMediaPlayerWnd::NotifyAnnotRemoved(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot)
{
	if (NULL != s_pActivePlayer && s_pActivePlayer->IsFor(pPageView, pAnnot)) {
		CloseActive();
	}
}

void CAmdMediaPlayerWnd::NotifyDocumentClosed(iAmdEdt_Document* pDocument)
{
	if (NULL != pDocument && NULL != s_pActivePlayer
		&& s_pActivePlayer->m_pDocument == pDocument) {
		CloseActive();
	}
}

BOOL CAmdMediaPlayerWnd::IsFor(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot) const
{
	return (m_pPageView == pPageView && m_pAnnot == pAnnot && NULL != m_pAnnot);
}

BOOL CAmdMediaPlayerWnd::OpenForAnnot(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot,
                                      const CString& csMediaPath, BOOL bAudio,
                                      const CString& csTitle)
{
	if (NULL == pPageView || NULL == pAnnot || csMediaPath.IsEmpty()) {
		return FALSE;
	}

	
	
	if (NULL != s_pActivePlayer && s_pActivePlayer->IsFor(pPageView, pAnnot)
		&& ::IsWindow(s_pActivePlayer->GetSafeHwnd())) {
		s_pActivePlayer->ShowWindow(SW_SHOWNA);
		return TRUE;
	}
	
	if (NULL != s_pActivePlayer) {
		CloseActive();
	}

	CAmdMediaPlayerWnd* pWnd = new CAmdMediaPlayerWnd();
	pWnd->m_pDocument = pPageView->GetDocument();
	pWnd->m_pPageView = pPageView;
	pWnd->m_pAnnot = pAnnot;
	pWnd->m_csMediaPath = csMediaPath;
	pWnd->m_csTitle = csTitle;
	pWnd->m_bAudio = bAudio;
	
	
	if (bAudio) {
		pWnd->m_bDocked = FALSE;
	}
	else {
		pWnd->m_bDocked =
			(AfxGetApp()->GetProfileInt(L"Media", L"VideoDock", 1) != 0);
	}

	CString csTitleText = csTitle;
	if (csTitleText.IsEmpty()) {
		csTitleText = bAudio ? MEDIA_TITLE_AUDIO : MEDIA_TITLE_VIDEO;
	}
	if (!pWnd->CreatePlayerWindow(pPageView, pAnnot, csTitleText)) {
		if (::IsWindow(pWnd->GetSafeHwnd())) {
			pWnd->DestroyWindow();	
		}
		else {
			delete pWnd;
		}
		return FALSE;
	}

	s_pActivePlayer = pWnd;
	if (!pWnd->StartPlayback()) {
		pWnd->ShowError(MEDIA_CANNOT_PLAY);
		pWnd->SendMessage(WM_CLOSE);
		return FALSE;
	}
	return TRUE;
}

BOOL CAmdMediaPlayerWnd::CreatePlayerWindow(iAmdEdt_PageView* pPageView,
                                            IPDF_Annot* pAnnot,
                                            const CString& csTitle)
{
	LPCTSTR pszClass = AfxRegisterWndClass(CS_HREDRAW | CS_VREDRAW | CS_DBLCLKS,
	                                       ::LoadCursor(NULL, IDC_ARROW),
	                                       (HBRUSH)::GetStockObject(BLACK_BRUSH), NULL);
	if (NULL == pszClass) {
		return FALSE;
	}

	CWnd* pContainer = (NULL != pPageView && NULL != pPageView->GetContainView())
		? pPageView->GetContainView()->GetWnd() : NULL;

	
	
	if (m_bDocked && NULL != pContainer) {
		CRect rcDock;
		pPageView->PDFToView(pAnnot->GetRect(), rcDock);
		if (rcDock.Width() < 120) rcDock.right = rcDock.left + 120;
		if (rcDock.Height() < 80) rcDock.bottom = rcDock.top + 80;
		if (!CreateEx(0, pszClass, csTitle,
		              WS_CHILD | WS_CLIPSIBLINGS | WS_CLIPCHILDREN,
		              rcDock.left, rcDock.top, rcDock.Width(), rcDock.Height(),
		              pContainer->GetSafeHwnd(), NULL, NULL)) {
			return FALSE;
		}
		m_hDockParent = pContainer->GetSafeHwnd();
		m_rcDockLast = rcDock;

		CRect rcChild(0, 0, rcDock.Width(), rcDock.Height() - kCtrlHeight);
		LPCTSTR pszChild = AfxRegisterWndClass(CS_HREDRAW | CS_VREDRAW | CS_DBLCLKS,
		                                       ::LoadCursor(NULL, IDC_ARROW),
		                                       (HBRUSH)::GetStockObject(BLACK_BRUSH), NULL);
		m_wndVideo.CreateEx(0, pszChild, L"", WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN,
		                    rcChild, this, kVideoChildID);
		ShowWindow(SW_SHOWNA);
		UpdateWindow();
		return TRUE;
	}
	m_bDocked = FALSE;	

	
	int nW = m_bAudio ? 420 : 720;
	int nH = (m_bAudio ? 120 : 405) + kCtrlHeight;

	
	CRect rcPlace(0, 0, nW, nH);
	if (NULL != pContainer) {
		CRect rcAnnot;
		pPageView->PDFToView(pAnnot->GetRect(), rcAnnot);
		CPoint pt(rcAnnot.left, rcAnnot.bottom + 8);
		pPageView->GetContainView()->View_ClientToScreen(pt);
		rcPlace.MoveToXY(pt);
	}
	HMONITOR hMon = ::MonitorFromRect(&rcPlace, MONITOR_DEFAULTTONEAREST);
	MONITORINFO mi;
	memset(&mi, 0, sizeof(mi));
	mi.cbSize = sizeof(mi);
	if (::GetMonitorInfo(hMon, &mi)) {
		const CRect& rcWork = mi.rcWork;
		if (rcPlace.right > rcWork.right) rcPlace.OffsetRect(rcWork.right - rcPlace.right, 0);
		if (rcPlace.bottom > rcWork.bottom) rcPlace.OffsetRect(0, rcWork.bottom - rcPlace.bottom);
		if (rcPlace.left < rcWork.left) rcPlace.MoveToX(rcWork.left);
		if (rcPlace.top < rcWork.top) rcPlace.MoveToY(rcWork.top);
	}

	CWnd* pOwner = AfxGetMainWnd();
	HWND hOwner = pOwner ? pOwner->GetSafeHwnd() : NULL;
	if (!CreateEx(WS_EX_TOOLWINDOW, pszClass, csTitle,
	              WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN,
	              rcPlace.left, rcPlace.top, rcPlace.Width(), rcPlace.Height(),
	              hOwner, NULL, NULL)) {
		return FALSE;
	}

	CRect rcClient;
	GetClientRect(&rcClient);
	CRect rcChild(0, 0, rcClient.Width(), rcClient.Height() - kCtrlHeight);
	if (!m_bAudio) {
		LPCTSTR pszChild = AfxRegisterWndClass(CS_HREDRAW | CS_VREDRAW | CS_DBLCLKS,
		                                       ::LoadCursor(NULL, IDC_ARROW),
		                                       (HBRUSH)::GetStockObject(BLACK_BRUSH), NULL);
		m_wndVideo.CreateEx(0, pszChild, L"", WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN,
		                    rcChild, this, kVideoChildID);
	}

	
	
	ShowWindow(SW_SHOWNA);
	UpdateWindow();
	return TRUE;
}

BOOL CAmdMediaPlayerWnd::StartPlayback()
{
	if (m_csMediaPath.IsEmpty()) {
		return FALSE;
	}

	HRESULT hrCo = ::CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);
	m_bCoInit = (hrCo == S_OK);

	if (FAILED(::MFStartup(MF_VERSION, MFSTARTUP_NOSOCKET))) {
		return FALSE;
	}
	m_bMFStarted = TRUE;

	
	HWND hVideo = m_bAudio ? NULL : m_wndVideo.GetSafeHwnd();
	HRESULT hr = ::MFPCreateMediaPlayer(NULL, FALSE, 0, NULL, hVideo, &m_pPlayer);
	if (FAILED(hr) || NULL == m_pPlayer) {
		ReleasePlayback();
		return FALSE;
	}

	
	wchar_t szUrl[2084] = {0};
	DWORD cchUrl = ARRAYSIZE(szUrl);
	LPCWSTR pszUrl = m_csMediaPath;
	if (SUCCEEDED(::UrlCreateFromPathW(m_csMediaPath, szUrl, &cchUrl, 0))) {
		pszUrl = szUrl;
	}

	hr = m_pPlayer->CreateMediaItemFromURL(pszUrl, TRUE, 0, &m_pItem);
	if (FAILED(hr) || NULL == m_pItem) {
		ReleasePlayback();
		return FALSE;
	}

	hr = m_pPlayer->SetMediaItem(m_pItem);
	if (FAILED(hr)) {
		ReleasePlayback();
		return FALSE;
	}
	m_pPlayer->SetAspectRatioMode(MFVideoARMode_PreservePicture);

	if (!m_bAudio && !m_bDocked) {
		
		SIZE szVideo = {0}, szAR = {0};
		if (SUCCEEDED(m_pPlayer->GetNativeVideoSize(&szVideo, &szAR))
			&& szVideo.cx > 0 && szVideo.cy > 0) {
			CRect rcWindow;
			GetWindowRect(&rcWindow);
			int nClientW = 720;
			int nAvailH = 640;
			int nClientH = (int)((double)nClientW * szVideo.cy / szVideo.cx + 0.5);
			if (nClientH + kCtrlHeight > nAvailH) {
				nClientH = nAvailH - kCtrlHeight;
				nClientW = (int)((double)nClientH * szVideo.cx / szVideo.cy + 0.5);
			}
			if (nClientW < 240) nClientW = 240;
			if (nClientH < 120) nClientH = 120;
			CRect rcNew(0, 0, nClientW, nClientH + kCtrlHeight);
			AdjustWindowRectEx(&rcNew, GetStyle(), FALSE, GetExStyle());
			rcNew.OffsetRect(rcWindow.left, rcWindow.top);
			SetWindowPos(NULL, rcNew.left, rcNew.top, rcNew.Width(), rcNew.Height(),
			             SWP_NOZORDER | SWP_NOACTIVATE);
		}
	}

	ApplyVolume();
	m_pPlayer->SetBorderColor(RGB(0, 0, 0));
	HRESULT hrPlay = m_pPlayer->Play();
	_MediaPlayerLog("start docked=%d audio=%d hVideo=%p hrPlay=0x%08X\n",
	                (int)m_bDocked, (int)m_bAudio, (void*)hVideo, (unsigned)hrPlay);
	m_bPlaying = TRUE;
	m_bEnded = FALSE;
	SetTimer(1, 100, NULL);
	Invalidate();
	return TRUE;
}

void CAmdMediaPlayerWnd::ReleasePlayback()
{
	if (NULL != m_pPlayer) {
		m_pPlayer->Stop();
		if (NULL != m_pItem) {
			m_pItem->Release();
			m_pItem = NULL;
		}
		m_pPlayer->Shutdown();
		m_pPlayer->Release();
		m_pPlayer = NULL;
	}
	if (m_bMFStarted) {
		::MFShutdown();
		m_bMFStarted = FALSE;
	}
	if (m_bCoInit) {
		::CoUninitialize();
		m_bCoInit = FALSE;
	}
}

void CAmdMediaPlayerWnd::ApplyVolume()
{
	if (NULL == m_pPlayer) {
		return;
	}
	float fVol = m_bMute ? 0.0f : (float)m_nVolume / 100.0f;
	if (fVol < 0.0f) fVol = 0.0f;
	if (fVol > 1.0f) fVol = 1.0f;
	m_pPlayer->SetVolume(fVol);
}

CString CAmdMediaPlayerWnd::FormatTime(double fSeconds) const
{
	if (fSeconds < 0.0) fSeconds = 0.0;
	int nTotal = (int)(fSeconds + 0.5);
	int nH = nTotal / 3600;
	int nM = (nTotal / 60) % 60;
	int nS = nTotal % 60;
	CString cs;
	if (nH > 0) {
		cs.Format(L"%d:%02d:%02d", nH, nM, nS);
	}
	else {
		cs.Format(L"%d:%02d", nM, nS);
	}
	return cs;
}

void CAmdMediaPlayerWnd::TogglePlayPause()
{
	if (NULL == m_pPlayer) {
		return;
	}
	if (m_bEnded) {
		PROPVARIANT var;
		PropVariantInit(&var);
		var.vt = VT_I8;
		var.hVal.QuadPart = 0;
		m_pPlayer->SetPosition(MFP_POSITIONTYPE_100NS, &var);
		PropVariantClear(&var);
		m_bEnded = FALSE;
		m_bPlaying = TRUE;
		m_pPlayer->Play();
		Invalidate();
		return;
	}
	if (m_bPlaying) {
		m_pPlayer->Pause();
		m_bPlaying = FALSE;
	}
	else {
		m_pPlayer->Play();
		m_bPlaying = TRUE;
	}
	Invalidate();
}

void CAmdMediaPlayerWnd::ToggleFullScreen()
{
	if (m_bFullScreen) {
		ExitFullScreen();
	}
	else {
		EnterFullScreen();
	}
}

void CAmdMediaPlayerWnd::EnterFullScreen()
{
	if (m_bFullScreen) {
		return;
	}
	GetWindowRect(&m_rcRestore);
	m_dwStyleRestore = (LONG)::GetWindowLong(m_hWnd, GWL_STYLE);
	m_dwExStyleRestore = (LONG)::GetWindowLong(m_hWnd, GWL_EXSTYLE);

	HMONITOR hMon = ::MonitorFromWindow(m_hWnd, MONITOR_DEFAULTTONEAREST);
	MONITORINFO mi;
	memset(&mi, 0, sizeof(mi));
	mi.cbSize = sizeof(mi);
	CRect rcFull = m_rcRestore;
	if (::GetMonitorInfo(hMon, &mi)) {
		rcFull = mi.rcMonitor;
	}

	
	m_bWasDocked = m_bDocked;
	if (m_bDocked) {
		::SetParent(m_hWnd, NULL);
		m_bDocked = FALSE;
	}
	::SetWindowLong(m_hWnd, GWL_STYLE,
	                WS_POPUP | WS_VISIBLE | WS_CLIPCHILDREN);
	::SetWindowLong(m_hWnd, GWL_EXSTYLE,
	                WS_EX_TOOLWINDOW | WS_EX_TOPMOST);
	m_bFullScreen = TRUE;
	SetWindowPos(&CWnd::wndTopMost, rcFull.left, rcFull.top,
	             rcFull.Width(), rcFull.Height(),
	             SWP_FRAMECHANGED | SWP_SHOWWINDOW);
	
	SetForegroundWindow();
	SetFocus();
	Invalidate();
}

void CAmdMediaPlayerWnd::ExitFullScreen()
{
	if (!m_bFullScreen) {
		return;
	}
	m_bFullScreen = FALSE;
	if (m_bWasDocked) {
		
		m_bWasDocked = FALSE;
		m_bDocked = TRUE;
		::SetWindowLong(m_hWnd, GWL_STYLE,
		                WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS | WS_CLIPCHILDREN);
		::SetWindowLong(m_hWnd, GWL_EXSTYLE, 0);
		::SetParent(m_hWnd, m_hDockParent);
		m_rcDockLast.SetRectEmpty();
		UpdateDockPosition();
		ShowWindow(SW_SHOWNA);
	}
	else {
		::SetWindowLong(m_hWnd, GWL_STYLE, m_dwStyleRestore);
		::SetWindowLong(m_hWnd, GWL_EXSTYLE, m_dwExStyleRestore);
		SetWindowPos(&CWnd::wndNoTopMost, m_rcRestore.left, m_rcRestore.top,
		             m_rcRestore.Width(), m_rcRestore.Height(),
		             SWP_FRAMECHANGED | SWP_SHOWWINDOW | SWP_NOACTIVATE);
	}
	Invalidate();
}

void CAmdMediaPlayerWnd::SeekToFraction(double fFrac)
{
	if (NULL == m_pPlayer || m_fDuration <= 0.0) {
		return;
	}
	if (fFrac < 0.0) fFrac = 0.0;
	if (fFrac > 1.0) fFrac = 1.0;
	m_fPosition = m_fDuration * fFrac;
	PROPVARIANT var;
	PropVariantInit(&var);
	var.vt = VT_I8;
	var.hVal.QuadPart = (LONGLONG)(m_fPosition * 10000000.0);
	m_pPlayer->SetPosition(MFP_POSITIONTYPE_100NS, &var);
	PropVariantClear(&var);
	m_bEnded = FALSE;
	Invalidate();
}

void CAmdMediaPlayerWnd::LayoutChildren()
{
	CRect rcClient;
	GetClientRect(&rcClient);
	if (::IsWindow(m_wndVideo.GetSafeHwnd())) {
		m_wndVideo.MoveWindow(0, 0, rcClient.Width(),
		                      rcClient.Height() - kCtrlHeight);
	}
	if (NULL != m_pPlayer) {
		m_pPlayer->UpdateVideo();
	}
}

void CAmdMediaPlayerWnd::UpdateDockPosition()
{
	if (!m_bDocked || m_bFullScreen || NULL == m_pPageView || NULL == m_pAnnot) {
		return;
	}
	CRect rc;
	m_pPageView->PDFToView(m_pAnnot->GetRect(), rc);
	if (rc.Width() < 120) rc.right = rc.left + 120;
	if (rc.Height() < 80) rc.bottom = rc.top + 80;
	if (rc != m_rcDockLast) {
		m_rcDockLast = rc;
		SetWindowPos(NULL, rc.left, rc.top, rc.Width(), rc.Height(),
		             SWP_NOZORDER | SWP_NOACTIVATE);
	}
}

void CAmdMediaPlayerWnd::RepositionForPageView(iAmdEdt_PageView* pPageView)
{
	if (NULL != s_pActivePlayer && NULL != pPageView
		&& s_pActivePlayer->m_pPageView == pPageView) {
		s_pActivePlayer->UpdateDockPosition();
	}
}

void AmdMediaPlayerRepositionForView(iAmdEdt_PageView* pPageView)
{
	CAmdMediaPlayerWnd::RepositionForPageView(pPageView);
}

void CAmdMediaPlayerWnd::ShowError(const CString& csMessage)
{
	AfxMessageBox(csMessage, MB_OK | MB_ICONWARNING);
}

LRESULT CAmdMediaPlayerWnd::OnVideoClickMsg(WPARAM , LPARAM )
{
	TogglePlayPause();
	return 0;
}

int CAmdMediaPlayerWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1) {
		return -1;
	}

	m_fontUI.CreateFontW(-12, 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET,
	                     OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
	                     DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
	return 0;
}

void CAmdMediaPlayerWnd::OnDestroy()
{
	KillTimer(1);
	ReleasePlayback();

	if (!m_csMediaPath.IsEmpty()) {
		AmdMediaDeleteTempFile(m_csMediaPath);
		m_csMediaPath.Empty();
	}
	m_pDocument = NULL;
	m_pPageView = NULL;
	m_pAnnot = NULL;
	m_hDockParent = NULL;

	if (s_pActivePlayer == this) {
		s_pActivePlayer = NULL;
	}
	CWnd::OnDestroy();
}

void CAmdMediaPlayerWnd::PostNcDestroy()
{
	CWnd::PostNcDestroy();
	delete this;
}

BOOL CAmdMediaPlayerWnd::OnEraseBkgnd(CDC* )
{
	return TRUE;
}

void CAmdMediaPlayerWnd::OnPaint()
{
	CPaintDC dc(this);
	CRect rcClient;
	GetClientRect(&rcClient);

	
	CRect rcBody(0, 0, rcClient.Width(), rcClient.Height() - kCtrlHeight);
	dc.FillSolidRect(rcBody, RGB(0, 0, 0));

	
	if (m_bAudio) {
		dc.SetBkMode(TRANSPARENT);
		CFont* pOldFont = dc.SelectObject(&m_fontUI);
		dc.SetTextColor(RGB(230, 230, 230));
		CString cs = m_csTitle.IsEmpty() ? CString(MEDIA_TITLE_AUDIO) : m_csTitle;
		CRect rcText = rcBody;
		rcText.bottom -= 8;
		dc.DrawText(cs, &rcText, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
		dc.SelectObject(pOldFont);
	}

	
	CRect rcBar(0, rcClient.Height() - kCtrlHeight, rcClient.Width(), rcClient.Height());
	dc.FillSolidRect(rcBar, RGB(32, 32, 32));
	dc.FillSolidRect(rcBar.left, rcBar.top, rcBar.Width(), 1, RGB(64, 64, 64));

	const int cy = rcBar.CenterPoint().y;

	
	m_rcPlay.SetRect(10, cy - kBtnSize / 2, 10 + kBtnSize, cy + kBtnSize / 2);
	CRect rcRightEnd(rcBar.right - kBtnSize - 12, cy - kBtnSize / 2,
	                 rcBar.right - 12, cy + kBtnSize / 2);
	
	if (m_bDocked && !m_bFullScreen) {
		m_rcClose = rcRightEnd;
		m_rcFull.SetRect(rcRightEnd.left - 6 - kBtnSize, cy - kBtnSize / 2,
		                 rcRightEnd.left - 6, cy + kBtnSize / 2);
	}
	else {
		m_rcFull = rcRightEnd;
		m_rcClose.SetRectEmpty();
	}
	m_rcMute.SetRect(m_rcFull.left - 6 - kBtnSize, cy - kBtnSize / 2,
	                 m_rcFull.left - 6, cy + kBtnSize / 2);
	const int nTimeW = 104;
	CRect rcTime(m_rcMute.left - 8 - nTimeW, cy - 8, m_rcMute.left - 8, cy + 8);
	m_rcSeek.SetRect(m_rcPlay.right + 12, cy - 6, rcTime.left - 12, cy + 6);
	if (m_rcSeek.right < m_rcSeek.left) {
		m_rcSeek.right = m_rcSeek.left;
	}

	
	if (m_bHoverPlay) {
		dc.FillSolidRect(m_rcPlay, RGB(56, 56, 56));
	}
	CRect rcIcon = m_rcPlay;
	rcIcon.DeflateRect(7, 7);
	if (m_bPlaying) {
		int nBarW = rcIcon.Width() / 3;
		dc.FillSolidRect(rcIcon.left, rcIcon.top, nBarW, rcIcon.Height(), RGB(245, 245, 245));
		dc.FillSolidRect(rcIcon.right - nBarW, rcIcon.top, nBarW, rcIcon.Height(), RGB(245, 245, 245));
	}
	else {
		POINT pts[3];
		pts[0].x = rcIcon.left;		pts[0].y = rcIcon.top;
		pts[1].x = rcIcon.left;		pts[1].y = rcIcon.bottom;
		pts[2].x = rcIcon.right;	pts[2].y = rcIcon.CenterPoint().y;
		CBrush br(RGB(245, 245, 245));
		CBrush* pOldBr = dc.SelectObject(&br);
		CPen pen(PS_SOLID, 1, RGB(245, 245, 245));
		CPen* pOldPen = dc.SelectObject(&pen);
		dc.Polygon(pts, 3);
		dc.SelectObject(pOldPen);
		dc.SelectObject(pOldBr);
	}

	
	CRect rcTrack = m_rcSeek;
	rcTrack.top = cy - 2;
	rcTrack.bottom = cy + 2;
	dc.FillSolidRect(rcTrack, RGB(80, 80, 80));
	double fFrac = 0.0;
	if (m_fDuration > 0.0) {
		fFrac = m_fPosition / m_fDuration;
	}
	if (fFrac < 0.0) fFrac = 0.0;
	if (fFrac > 1.0) fFrac = 1.0;
	CRect rcDone = rcTrack;
	rcDone.right = rcTrack.left + (int)(rcTrack.Width() * fFrac + 0.5);
	
	dc.FillSolidRect(rcDone, CSkinMgr::Get()->m_clrProgPaneProg.ToCOLORREF());
	if (::IsWindow(m_hWnd) && (m_bDraggingSeek || rcTrack.PtInRect(CPoint(m_ptHover.x, m_ptHover.y)))) {
		int nKnobX = rcDone.right;
		dc.FillSolidRect(nKnobX - 3, cy - 6, 6, 12, RGB(245, 245, 245));
	}

	
	dc.SetBkMode(TRANSPARENT);
	CFont* pOldFont = dc.SelectObject(&m_fontUI);
	dc.SetTextColor(RGB(220, 220, 220));
	CString csTime;
	csTime.Format(L"%s / %s", (LPCWSTR)FormatTime(m_fPosition),
	              (LPCWSTR)FormatTime(m_fDuration));
	dc.DrawText(csTime, &rcTime, DT_RIGHT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);

	
	if (m_bHoverMute) {
		dc.FillSolidRect(m_rcMute, RGB(56, 56, 56));
	}
	{
		CRect rcSpk = m_rcMute;
		rcSpk.DeflateRect(7, 8);
		const int nBodyW = rcSpk.Width() / 3;
		dc.FillSolidRect(rcSpk.left, rcSpk.top + rcSpk.Height() / 3,
		                 nBodyW, rcSpk.Height() / 3, RGB(230, 230, 230));
		
		POINT pts[3];
		pts[0].x = rcSpk.left + nBodyW;	pts[0].y = rcSpk.CenterPoint().y;
		pts[1].x = rcSpk.right;			pts[1].y = rcSpk.top;
		pts[2].x = rcSpk.right;			pts[2].y = rcSpk.bottom;
		CBrush br(RGB(230, 230, 230));
		CBrush* pOldBr = dc.SelectObject(&br);
		CPen pen(PS_SOLID, 1, RGB(230, 230, 230));
		CPen* pOldPen = dc.SelectObject(&pen);
		dc.Polygon(pts, 3);
		dc.SelectObject(pOldPen);
		dc.SelectObject(pOldBr);

		if (m_bMute) {
			CPen penSlash(PS_SOLID, 2, RGB(235, 90, 90));
			CPen* pOld = dc.SelectObject(&penSlash);
			dc.MoveTo(m_rcMute.left + 4, m_rcMute.bottom - 4);
			dc.LineTo(m_rcMute.right - 4, m_rcMute.top + 4);
			dc.SelectObject(pOld);
		}
	}

	
	if (!m_rcFull.IsRectEmpty() && m_bHoverFull) {
		dc.FillSolidRect(m_rcFull, RGB(56, 56, 56));
	}
	if (!m_rcFull.IsRectEmpty()) {
		CRect rc = m_rcFull;
		rc.DeflateRect(8, 8);
		const int nTick = 5;
		CPen penFull(PS_SOLID, 2, RGB(230, 230, 230));
		CPen* pOldPen2 = dc.SelectObject(&penFull);
		if (!m_bFullScreen) {
			dc.MoveTo(rc.left, rc.top + nTick); dc.LineTo(rc.left, rc.top); dc.LineTo(rc.left + nTick, rc.top);
			dc.MoveTo(rc.right - nTick, rc.top); dc.LineTo(rc.right, rc.top); dc.LineTo(rc.right, rc.top + nTick);
			dc.MoveTo(rc.left, rc.bottom - nTick); dc.LineTo(rc.left, rc.bottom); dc.LineTo(rc.left + nTick, rc.bottom);
			dc.MoveTo(rc.right - nTick, rc.bottom); dc.LineTo(rc.right, rc.bottom); dc.LineTo(rc.right, rc.bottom - nTick);
		}
		else {
			CRect rcIn = rc;
			rcIn.DeflateRect(3, 3);
			dc.MoveTo(rcIn.left, rcIn.top + nTick); dc.LineTo(rcIn.left, rcIn.top); dc.LineTo(rcIn.left + nTick, rcIn.top);
			dc.MoveTo(rcIn.right - nTick, rcIn.top); dc.LineTo(rcIn.right, rcIn.top); dc.LineTo(rcIn.right, rcIn.top + nTick);
			dc.MoveTo(rcIn.left, rcIn.bottom - nTick); dc.LineTo(rcIn.left, rcIn.bottom); dc.LineTo(rcIn.left + nTick, rcIn.bottom);
			dc.MoveTo(rcIn.right - nTick, rcIn.bottom); dc.LineTo(rcIn.right, rcIn.bottom); dc.LineTo(rcIn.right, rcIn.bottom - nTick);
		}
		dc.SelectObject(pOldPen2);
	}

	
	if (!m_rcClose.IsRectEmpty()) {
		if (m_bHoverClose) {
			dc.FillSolidRect(m_rcClose, RGB(56, 56, 56));
		}
		CRect rcX = m_rcClose;
		rcX.DeflateRect(8, 8);
		CPen penX(PS_SOLID, 2, RGB(230, 230, 230));
		CPen* pOldPenX = dc.SelectObject(&penX);
		dc.MoveTo(rcX.left, rcX.top);
		dc.LineTo(rcX.right, rcX.bottom);
		dc.MoveTo(rcX.right, rcX.top);
		dc.LineTo(rcX.left, rcX.bottom);
		dc.SelectObject(pOldPenX);
	}

	dc.SelectObject(pOldFont);
}

void CAmdMediaPlayerWnd::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);
	if (cx > 0 && cy > 0) {
		LayoutChildren();
		Invalidate();
	}
}

void CAmdMediaPlayerWnd::OnTimer(UINT_PTR nIDEvent)
{
	if (1 != nIDEvent) {
		CWnd::OnTimer(nIDEvent);
		return;
	}

	
	if (NULL != m_pDocument && NULL != m_pPageView) {
		int nCurIndex = 0;
		iAmdEdt_PageView* pCurView = m_pDocument->GetCurPageView(&nCurIndex);
		if (NULL != pCurView && pCurView != m_pPageView) {
			SendMessage(WM_CLOSE);	
			return;
		}
	}

	UpdateDockPosition();

	if (NULL == m_pPlayer) {
		return;
	}

	MFP_MEDIAPLAYER_STATE state = MFP_MEDIAPLAYER_STATE_EMPTY;
	HRESULT hrState = m_pPlayer->GetState(&state);
#ifdef _DEBUG
	{
		static int s_nStateLog = 0;
		if (s_nStateLog < 30) {
			s_nStateLog++;
			_MediaPlayerLog("tick statehr=0x%08X state=%d docked=%d dur=%.3f pos=%.3f\n",
			                (unsigned)hrState, (int)state, (int)m_bDocked,
			                m_fDuration, m_fPosition);
		}
	}
#endif
	if (SUCCEEDED(hrState)) {
		if (MFP_MEDIAPLAYER_STATE_PLAYING == state) {
			m_bPlaying = TRUE;
			m_bEnded = FALSE;
		}
		else if (MFP_MEDIAPLAYER_STATE_PAUSED == state) {
			m_bPlaying = FALSE;
		}
		else if (MFP_MEDIAPLAYER_STATE_STOPPED == state
		         || MFP_MEDIAPLAYER_STATE_SHUTDOWN == state) {
			if (m_bPlaying) {
				
				m_bEnded = TRUE;
			}
			m_bPlaying = FALSE;
		}
	}

	PROPVARIANT var;
	PropVariantInit(&var);
	
	if (NULL != m_pItem) {
		HRESULT hrDur = m_pItem->GetDuration(MFP_POSITIONTYPE_100NS, &var);
		if (SUCCEEDED(hrDur) && (VT_I8 == var.vt || VT_UI8 == var.vt)) {
			m_fDuration = (double)var.hVal.QuadPart / 10000000.0;
		}
#ifdef _DEBUG
		else {
			static int s_nDurLog = 0;
			if (s_nDurLog < 20) {
				s_nDurLog++;
				wchar_t szTmp[MAX_PATH] = {0};
				GetTempPathW(MAX_PATH, szTmp);
				wcscat_s(szTmp, L"arkomedia_player.log");
				FILE* fp = _wfopen(szTmp, L"a");
				if (NULL != fp) {
					fprintf(fp, "item.GetDuration hr=0x%08X vt=%d\n",
					        (unsigned)hrDur, (int)var.vt);
					fclose(fp);
				}
			}
		}
#endif
	}
	PropVariantClear(&var);

	if (m_fDuration <= 0.0) {
		PropVariantInit(&var);
		if (SUCCEEDED(m_pPlayer->GetDuration(MFP_POSITIONTYPE_100NS, &var))
			&& (VT_I8 == var.vt || VT_UI8 == var.vt)) {
			m_fDuration = (double)var.hVal.QuadPart / 10000000.0;
		}
		PropVariantClear(&var);
	}

	PropVariantInit(&var);
	if (SUCCEEDED(m_pPlayer->GetPosition(MFP_POSITIONTYPE_100NS, &var))
		&& (VT_I8 == var.vt || VT_UI8 == var.vt)) {
		m_fPosition = (double)var.hVal.QuadPart / 10000000.0;
	}
	PropVariantClear(&var);

	if (m_fDuration > 0.0 && m_fPosition >= m_fDuration - 0.15 && !m_bEnded) {
		_MediaPlayerLog("endcheck pause dur=%.3f pos=%.3f\n", m_fDuration, m_fPosition);
		m_bEnded = TRUE;
		m_bPlaying = FALSE;
		if (NULL != m_pPlayer) {
			m_pPlayer->Pause();
		}
	}

	Invalidate(false);
}

void CAmdMediaPlayerWnd::OnLButtonDown(UINT nFlags, CPoint point)
{
	if (m_rcPlay.PtInRect(point)) {
		TogglePlayPause();
		return;
	}
	if (m_rcMute.PtInRect(point)) {
		m_bMute = !m_bMute;
		ApplyVolume();
		Invalidate();
		return;
	}
	if (m_rcFull.PtInRect(point)) {
		ToggleFullScreen();
		return;
	}
	if (m_rcClose.PtInRect(point)) {
		SendMessage(WM_CLOSE);
		return;
	}
	if (m_rcSeek.PtInRect(point)) {
		m_bDraggingSeek = TRUE;
		SetCapture();
		int nW = m_rcSeek.Width();
		SeekToFraction(nW > 0 ? (double)(point.x - m_rcSeek.left) / (double)nW : 0.0);
		return;
	}
	CWnd::OnLButtonDown(nFlags, point);
}

void CAmdMediaPlayerWnd::OnLButtonUp(UINT nFlags, CPoint point)
{
	if (m_bDraggingSeek) {
		m_bDraggingSeek = FALSE;
		ReleaseCapture();
		Invalidate();
	}
	CWnd::OnLButtonUp(nFlags, point);
}

void CAmdMediaPlayerWnd::OnMouseMove(UINT nFlags, CPoint point)
{
	BOOL bHoverPlay = m_rcPlay.PtInRect(point) ? TRUE : FALSE;
	BOOL bHoverMute = m_rcMute.PtInRect(point) ? TRUE : FALSE;
	BOOL bHoverFull = m_rcFull.PtInRect(point) ? TRUE : FALSE;
	BOOL bHoverClose = m_rcClose.PtInRect(point) ? TRUE : FALSE;
	if (bHoverPlay != m_bHoverPlay || bHoverMute != m_bHoverMute
		|| bHoverFull != m_bHoverFull || bHoverClose != m_bHoverClose
		|| m_bDraggingSeek) {
		m_bHoverPlay = bHoverPlay;
		m_bHoverMute = bHoverMute;
		m_bHoverFull = bHoverFull;
		m_bHoverClose = bHoverClose;
	}
	m_ptHover = point;
	if (m_bDraggingSeek) {
		int nW = m_rcSeek.Width();
		SeekToFraction(nW > 0 ? (double)(point.x - m_rcSeek.left) / (double)nW : 0.0);
	}
	Invalidate(false);
	CWnd::OnMouseMove(nFlags, point);
}

BOOL CAmdMediaPlayerWnd::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{
	if (NULL != m_pPlayer) {
		m_nVolume += (zDelta > 0) ? 5 : -5;
		if (m_nVolume < 0) m_nVolume = 0;
		if (m_nVolume > 100) m_nVolume = 100;
		m_bMute = (m_nVolume == 0) ? TRUE : FALSE;
		ApplyVolume();
		Invalidate();
	}
	return TRUE;
}

void CAmdMediaPlayerWnd::OnClose()
{
	ShowWindow(SW_HIDE);
	DestroyWindow();
}

void CAmdMediaPlayerWnd::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	if (VK_SPACE == nChar) {
		TogglePlayPause();
		return;
	}
	if (VK_ESCAPE == nChar) {
		
		if (m_bFullScreen) {
			ExitFullScreen();
		}
		else {
			SendMessage(WM_CLOSE);
		}
		return;
	}
	if (VK_F11 == nChar) {
		ToggleFullScreen();
		return;
	}
	CWnd::OnKeyDown(nChar, nRepCnt, nFlags);
}
