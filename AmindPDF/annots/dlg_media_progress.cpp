#include "pch.h"
#include "../SkinMgr/SkinMgr.h"
#include "dlg_media_progress.h"
#include "media_util.h"

#define PROG_TITLE		L"Converting"
#define PROG_TEXT		L"Transcoding the video to H.264 (better compatibility, smaller size)…"
#define PROG_CANCEL		L"Cancel"
#define PROG_CANCELING	L"Cancelling…"
#define PROG_THREAD_ERR	L"Could not start the transcode thread."

static CString _ProgFileName(const CString& csPath)
{
	int nPos = csPath.ReverseFind(L'\\');
	int nPos2 = csPath.ReverseFind(L'/');
	if (nPos2 > nPos) {
		nPos = nPos2;
	}
	return nPos >= 0 ? csPath.Mid(nPos + 1) : csPath;
}

BEGIN_MESSAGE_MAP(CAmdMediaProgressDlg, CWnd)
	ON_WM_CREATE()
	ON_WM_PAINT()
	ON_WM_ERASEBKGND()
	ON_WM_TIMER()
	ON_WM_LBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_WM_CLOSE()
	ON_WM_KEYDOWN()
END_MESSAGE_MAP()

CAmdMediaProgressDlg::CAmdMediaProgressDlg(const CString& csSrcPath)
	: m_pJob(NULL)
	, m_pThread(NULL)
	, m_bCancelReq(FALSE)
	, m_bFinished(FALSE)
	, m_bHoverCancel(FALSE)
{
	m_csSrcName = _ProgFileName(csSrcPath);
}

CAmdMediaProgressDlg::~CAmdMediaProgressDlg()
{
}

BOOL CAmdMediaProgressDlg::RunTranscode(CWnd* pParent, const CString& csSrcPath,
                                        CString& csOutPath, CString* pError)
{
	csOutPath.Empty();
	if (NULL != pError) {
		pError->Empty();
	}

	CAmdTranscodeJob* pJob = new CAmdTranscodeJob();
	pJob->csSrc = csSrcPath;
	pJob->csDst = AmdTranscodeMakeTempPath(csSrcPath);

	CAmdMediaProgressDlg* pDlg = new CAmdMediaProgressDlg(csSrcPath);
	pDlg->m_pJob = pJob;
	if (!pDlg->CreateDlgWindow(pParent)) {
		delete pJob;
		delete pDlg;
		return FALSE;
	}

	pDlg->ShowWindow(SW_SHOW);
	pDlg->SetForegroundWindow();
	pDlg->SetFocus();

	CWnd* pBlock = AfxGetMainWnd();
	if (NULL != pBlock) {
		pBlock->EnableWindow(FALSE);
	}

	pDlg->m_pThread = AfxBeginThread(AmdTranscodeThreadProc, pJob,
	                                 THREAD_PRIORITY_BELOW_NORMAL, 0, 0, NULL);
	BOOL bOk = FALSE;
	int nRet = IDCANCEL;
	if (NULL != pDlg->m_pThread) {
		pDlg->SetTimer(1, 100, NULL);
		nRet = pDlg->RunModalLoop();
		pDlg->KillTimer(1);
		
		::WaitForSingleObject(pDlg->m_pThread->m_hThread, 5000);
	}
	else {
		if (NULL != pError) {
			*pError = PROG_THREAD_ERR;
		}
		else {
			AfxMessageBox(PROG_THREAD_ERR, MB_OK | MB_ICONWARNING);
		}
	}

	const LONG nState = InterlockedCompareExchange(&pJob->lState, 0, 0);
	if (IDOK == nRet && 1 == nState) {
		csOutPath = pJob->csDst;
		bOk = TRUE;
	}
	else {
		AmdMediaDeleteTempFile(pJob->csDst);
		if (2 == nState && !pJob->csError.IsEmpty()) {
			if (NULL != pError) {
				*pError = pJob->csError;
			}
			else {
				AfxMessageBox(pJob->csError, MB_OK | MB_ICONWARNING);
			}
		}
	}

	if (NULL != pBlock) {
		pBlock->EnableWindow(TRUE);
		pBlock->SetActiveWindow();
	}
	pDlg->DestroyWindow();	
	delete pJob;
	return bOk;
}

BOOL CAmdMediaProgressDlg::CreateDlgWindow(CWnd* pParent)
{
	LPCTSTR pszClass = AfxRegisterWndClass(CS_HREDRAW | CS_VREDRAW,
	                                       ::LoadCursor(NULL, IDC_ARROW),
	                                       (HBRUSH)::GetStockObject(WHITE_BRUSH), NULL);
	if (NULL == pszClass) {
		return FALSE;
	}
	const DWORD dwStyle = WS_POPUP | WS_CAPTION | WS_SYSMENU;
	CRect rc(0, 0, 460, 170);
	AdjustWindowRectEx(&rc, dwStyle, FALSE, 0);
	HWND hParent = (NULL != pParent) ? pParent->GetSafeHwnd() : NULL;
	if (!CreateEx(0, pszClass, PROG_TITLE, dwStyle,
	              rc.left, rc.top, rc.Width(), rc.Height(), hParent, NULL, NULL)) {
		return FALSE;
	}
	CenterWindow(pParent);
	return TRUE;
}

void CAmdMediaProgressDlg::RequestCancel()
{
	if (NULL != m_pJob && !m_bCancelReq) {
		m_bCancelReq = TRUE;
		InterlockedExchange(&m_pJob->lCancel, 1);
		Invalidate(FALSE);
	}
}

void CAmdMediaProgressDlg::Finish(BOOL bOk)
{
	if (m_bFinished) {
		return;
	}
	m_bFinished = TRUE;
	EndModalLoop(bOk ? IDOK : IDCANCEL);
}

int CAmdMediaProgressDlg::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1) {
		return -1;
	}
	const wchar_t* pszFace = L"Segoe UI";
	m_fontBold.CreateFontW(-14, 0, 0, 0, FW_SEMIBOLD, 0, 0, 0, DEFAULT_CHARSET,
	                       OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
	                       DEFAULT_PITCH | FF_DONTCARE, pszFace);
	m_fontUI.CreateFontW(-12, 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET,
	                     OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
	                     DEFAULT_PITCH | FF_DONTCARE, pszFace);
	return 0;
}

BOOL CAmdMediaProgressDlg::OnEraseBkgnd(CDC* pDC)
{
	CRect rc;
	GetClientRect(&rc);
	pDC->FillSolidRect(rc, CSkinMgr::Get()->m_clrDlgBg.ToCOLORREF());
	return TRUE;
}

void CAmdMediaProgressDlg::OnPaint()
{
	CPaintDC dc(this);
	CRect rcClient;
	GetClientRect(&rcClient);
	dc.FillSolidRect(rcClient, CSkinMgr::Get()->m_clrDlgBg.ToCOLORREF());
	dc.SetBkMode(TRANSPARENT);

	const int nW = rcClient.Width();
	const int nH = rcClient.Height();

	CFont* pOldFont = dc.SelectObject(&m_fontBold);
	dc.SetTextColor(CSkinMgr::Get()->m_clrText36.ToCOLORREF());
	CRect rcName(20, 14, nW - 20, 38);
	dc.DrawText(m_csSrcName, &rcName, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);

	dc.SelectObject(&m_fontUI);
	dc.SetTextColor(CSkinMgr::Get()->m_clrText89.ToCOLORREF());
	CRect rcText(20, 42, nW - 20, 66);
	dc.DrawText(PROG_TEXT, &rcText, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);

	
	LONG nProgress = (NULL != m_pJob) ? InterlockedCompareExchange(&m_pJob->lProgress, 0, 0) : 0;
	if (nProgress < 0) nProgress = 0;
	if (nProgress > 1000) nProgress = 1000;
	CRect rcBar(20, 78, nW - 20, 92);
	dc.FillSolidRect(rcBar, CSkinMgr::Get()->m_clrProgPaneProgBg.ToCOLORREF());
	CRect rcDone = rcBar;
	rcDone.right = rcBar.left + (int)((LONGLONG)rcBar.Width() * nProgress / 1000);
	dc.FillSolidRect(rcDone, CSkinMgr::Get()->m_clrProgPaneProg.ToCOLORREF());

	CString csPercent;
	csPercent.Format(L"%d%%", (int)(nProgress / 10));
	dc.SetTextColor(CSkinMgr::Get()->m_clrText61.ToCOLORREF());
	CRect rcPercent(20, 96, nW - 20, 116);
	dc.DrawText(csPercent, &rcPercent, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);

	
	const int nBtnW = 92;
	const int nBtnH = 32;
	m_rcCancel.SetRect(nW - 20 - nBtnW, nH - 18 - nBtnH, nW - 20, nH - 18);
	CSkinMgr* pSkin = CSkinMgr::Get();
	COLORREF clrBg = m_bCancelReq
		? pSkin->m_clrDlgBtnCold.ToCOLORREF()
		: (m_bHoverCancel ? pSkin->m_clrDlgBtnHov.ToCOLORREF() : pSkin->m_clrDlgBtnN.ToCOLORREF());
	CPen pen(PS_SOLID, 1, pSkin->m_clrDlgBlockBorder.ToCOLORREF());
	CBrush br(clrBg);
	CPen* pOldPen = dc.SelectObject(&pen);
	CBrush* pOldBr = dc.SelectObject(&br);
	dc.RoundRect(m_rcCancel, CPoint(6, 6));
	dc.SelectObject(pOldBr);
	dc.SelectObject(pOldPen);
	dc.SetTextColor(m_bCancelReq ? pSkin->m_clrDlgBtnCancelTextDisable.ToCOLORREF() : pSkin->m_clrDlgBtnCancelText.ToCOLORREF());
	CRect rcBtn = m_rcCancel;
	dc.DrawText(m_bCancelReq ? PROG_CANCELING : PROG_CANCEL, &rcBtn,
	            DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);

	dc.SelectObject(pOldFont);
}

void CAmdMediaProgressDlg::OnTimer(UINT_PTR nIDEvent)
{
	if (1 != nIDEvent) {
		CWnd::OnTimer(nIDEvent);
		return;
	}
	if (NULL == m_pJob) {
		return;
	}
	const LONG nState = InterlockedCompareExchange(&m_pJob->lState, 0, 0);
	if (0 != nState) {
		Finish(1 == nState);
		return;
	}
	Invalidate(FALSE);
}

void CAmdMediaProgressDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
	if (m_rcCancel.PtInRect(point)) {
		RequestCancel();
		return;
	}
	CWnd::OnLButtonDown(nFlags, point);
}

void CAmdMediaProgressDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	BOOL bHover = m_rcCancel.PtInRect(point) ? TRUE : FALSE;
	if (bHover != m_bHoverCancel) {
		m_bHoverCancel = bHover;
		Invalidate(FALSE);
	}
	CWnd::OnMouseMove(nFlags, point);
}

void CAmdMediaProgressDlg::OnClose()
{
	
	RequestCancel();
}

void CAmdMediaProgressDlg::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	if (VK_ESCAPE == nChar) {
		RequestCancel();
		return;
	}
	CWnd::OnKeyDown(nChar, nRepCnt, nFlags);
}

void CAmdMediaProgressDlg::PostNcDestroy()
{
	CWnd::PostNcDestroy();
	delete this;
}
