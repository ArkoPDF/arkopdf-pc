#include "pch.h"
#include "../SkinMgr/SkinMgr.h"
#include "dlg_media_insert.h"

#define MEDIA_INSERT_TITLE	L"Insert media"
#define MEDIA_LABEL_SIZE	L"Size"
#define MEDIA_LABEL_LENGTH	L"Duration"
#define MEDIA_LABEL_PICTURE	L"Picture"
#define MEDIA_LABEL_CODEC	L"Codec"
#define MEDIA_LABEL_POS		L"Playback"
#define MEDIA_POS_DOCK		L"In page"
#define MEDIA_POS_FLOAT		L"Floating window"
#define MEDIA_TRANSCODE		L"Convert to H.264 (recommended: better compatibility, smaller file)"
#define MEDIA_BTN_INSERT	L"Insert"
#define MEDIA_BTN_CANCEL	L"Cancel"
#define MEDIA_AUDIO_TEXT	L"Audio"
#define MEDIA_WARN_HEVC		L"HEVC / H.265 may require a system decoder, and some PDF readers cannot play it. Convert to H.264 first if possible."
#define MEDIA_WARN_OTHER	L"This video codec is less compatible than H.264; some readers may not play it."

static CString _FormatDuration(double fSeconds)
{
	if (fSeconds < 0.0) {
		fSeconds = 0.0;
	}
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

static CString _FormatFileSize(const CString& csPath)
{
	WIN32_FILE_ATTRIBUTE_DATA fad;
	if (!::GetFileAttributesExW(csPath, GetFileExInfoStandard, &fad)) {
		return CString();
	}
	const LONGLONG nSize = ((LONGLONG)fad.nFileSizeHigh << 32) | fad.nFileSizeLow;
	CString cs;
	if (nSize >= 1024LL * 1024 * 1024) {
		cs.Format(L"%.1f GB", (double)nSize / (1024.0 * 1024.0 * 1024.0));
	}
	else if (nSize >= 1024LL * 1024) {
		cs.Format(L"%.1f MB", (double)nSize / (1024.0 * 1024.0));
	}
	else {
		cs.Format(L"%.0f KB", (double)nSize / 1024.0);
	}
	return cs;
}

static CString _FileNameOf(const CString& csPath)
{
	int nPos = csPath.ReverseFind(L'\\');
	int nPos2 = csPath.ReverseFind(L'/');
	if (nPos2 > nPos) {
		nPos = nPos2;
	}
	return nPos >= 0 ? csPath.Mid(nPos + 1) : csPath;
}

static void _DrawButton(CDC& dc, const CRect& rc, LPCWSTR pszText,
                        BOOL bPrimary, BOOL bHover)
{
	CSkinMgr* pSkin = CSkinMgr::Get();
	COLORREF clrBg = bPrimary
		? (bHover ? pSkin->m_clrDlgBtnOkHov.ToCOLORREF() : pSkin->m_clrDlgBtnOk.ToCOLORREF())
		: (bHover ? pSkin->m_clrDlgBtnHov.ToCOLORREF() : pSkin->m_clrDlgBtnN.ToCOLORREF());
	COLORREF clrBorder = bPrimary
		? pSkin->m_clrDlgBtnOk.ToCOLORREF()
		: pSkin->m_clrDlgBlockBorder.ToCOLORREF();
	CPen pen(PS_SOLID, 1, clrBorder);
	CBrush br(clrBg);
	CPen* pOldPen = dc.SelectObject(&pen);
	CBrush* pOldBr = dc.SelectObject(&br);
	dc.RoundRect(rc, CPoint(6, 6));
	dc.SelectObject(pOldBr);
	dc.SelectObject(pOldPen);

	dc.SetBkMode(TRANSPARENT);
	dc.SetTextColor(bPrimary ? pSkin->m_clrDlgBtnOkText.ToCOLORREF()
	                         : pSkin->m_clrDlgBtnCancelText.ToCOLORREF());
	CRect rcText = rc;
	dc.DrawText(pszText, &rcText, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
}

BEGIN_MESSAGE_MAP(CAmdMediaInsertDlg, CWnd)
	ON_WM_CREATE()
	ON_WM_PAINT()
	ON_WM_ERASEBKGND()
	ON_WM_LBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_WM_MOUSELEAVE()
	ON_WM_KEYDOWN()
	ON_WM_CLOSE()
END_MESSAGE_MAP()

CAmdMediaInsertDlg::CAmdMediaInsertDlg(const CString& csPath,
                                       const CAmdMediaInfo& info, BOOL bAudio)
	: m_csPath(csPath)
	, m_bAudio(bAudio)
	, m_bDockVideo(TRUE)
	, m_bShowTranscode(FALSE)
	, m_bTranscode(FALSE)
	, m_nHover(HOVER_NONE)
{
	m_csName = _FileNameOf(csPath);
	m_csSize = _FormatFileSize(csPath);
	m_csDuration = _FormatDuration(info.fDuration);
	if (bAudio) {
		m_csPicture = MEDIA_AUDIO_TEXT;
		int nDot = m_csName.ReverseFind(L'.');
		m_csCodec = (nDot >= 0) ? m_csName.Mid(nDot + 1).MakeUpper() : CString(L"—");
	}
	else {
		CString csPicture;
		csPicture.Format(L"%d × %d", info.nWidth, info.nHeight);
		if (90 == info.nRotation || 270 == info.nRotation) {
			CString csRot;
			csRot.Format(L"  (%d°)", info.nRotation);
			csPicture += csRot;
		}
		m_csPicture = csPicture;
		m_csCodec = AmdMediaCodecName(info.nVideoCodec);
	}
	if (m_csCodec.IsEmpty()) {
		m_csCodec = L"—";
	}

	if (!bAudio) {
		if (AmdMediaCodecIsHevc(info.nVideoCodec)) {
			m_csWarning = MEDIA_WARN_HEVC;
		}
		else if (info.nVideoCodec != 0 && !AmdMediaCodecIsH264(info.nVideoCodec)) {
			m_csWarning = MEDIA_WARN_OTHER;
		}
		
		m_bShowTranscode = (info.nVideoCodec != 0
			&& !AmdMediaCodecIsH264(info.nVideoCodec)) ? TRUE : FALSE;
		m_bTranscode = m_bShowTranscode;
	}
}

CAmdMediaInsertDlg::~CAmdMediaInsertDlg()
{
}

BOOL CAmdMediaInsertDlg::Ask(CWnd* pParent, const CString& csPath,
                             const CAmdMediaInfo& info, BOOL bAudio,
                             BOOL* pbTranscode)
{
	if (NULL != pbTranscode) {
		*pbTranscode = FALSE;
	}
	CAmdMediaInsertDlg* pDlg = new CAmdMediaInsertDlg(csPath, info, bAudio);
	pDlg->m_bDockVideo = (AfxGetApp()->GetProfileInt(L"Media", L"VideoDock", 1) != 0);

	if (!pDlg->CreateDlgWindow(pParent)) {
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
	int nRet = pDlg->RunModalLoop();
	BOOL bDock = pDlg->m_bDockVideo;
	BOOL bTranscode = (pDlg->m_bShowTranscode && pDlg->m_bTranscode) ? TRUE : FALSE;
	if (NULL != pBlock) {
		pBlock->EnableWindow(TRUE);
		pBlock->SetActiveWindow();
	}
	pDlg->DestroyWindow();	

	if (IDOK == nRet) {
		AfxGetApp()->WriteProfileInt(L"Media", L"VideoDock", bDock ? 1 : 0);
		if (NULL != pbTranscode) {
			*pbTranscode = bTranscode;
		}
		return TRUE;
	}
	return FALSE;
}

BOOL CAmdMediaInsertDlg::CreateDlgWindow(CWnd* pParent)
{
	LPCTSTR pszClass = AfxRegisterWndClass(CS_HREDRAW | CS_VREDRAW | CS_DBLCLKS,
	                                       ::LoadCursor(NULL, IDC_ARROW),
	                                       (HBRUSH)::GetStockObject(WHITE_BRUSH), NULL);
	if (NULL == pszClass) {
		return FALSE;
	}
	const DWORD dwStyle = WS_POPUP | WS_CAPTION | WS_SYSMENU | WS_CLIPCHILDREN;
	CRect rc(0, 0, 500, 330);
	AdjustWindowRectEx(&rc, dwStyle, FALSE, 0);
	HWND hParent = (NULL != pParent) ? pParent->GetSafeHwnd() : NULL;
	if (!CreateEx(0, pszClass, MEDIA_INSERT_TITLE, dwStyle,
	              rc.left, rc.top, rc.Width(), rc.Height(), hParent, NULL, NULL)) {
		return FALSE;
	}
	CenterWindow(pParent);
	return TRUE;
}

void CAmdMediaInsertDlg::Finish(int nResult)
{
	if (m_nHover != HOVER_NONE) {
		m_nHover = HOVER_NONE;
	}
	EndModalLoop(nResult);
}

int CAmdMediaInsertDlg::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1) {
		return -1;
	}
	const wchar_t* pszFace = L"Segoe UI";
	m_fontTitle.CreateFontW(-15, 0, 0, 0, FW_SEMIBOLD, 0, 0, 0, DEFAULT_CHARSET,
	                        OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
	                        DEFAULT_PITCH | FF_DONTCARE, pszFace);
	m_fontUI.CreateFontW(-12, 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET,
	                     OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
	                     DEFAULT_PITCH | FF_DONTCARE, pszFace);
	m_fontLabel.CreateFontW(-12, 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET,
	                        OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
	                        DEFAULT_PITCH | FF_DONTCARE, pszFace);
	m_fontBold.CreateFontW(-12, 0, 0, 0, FW_SEMIBOLD, 0, 0, 0, DEFAULT_CHARSET,
	                       OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
	                       DEFAULT_PITCH | FF_DONTCARE, pszFace);
	return 0;
}

BOOL CAmdMediaInsertDlg::OnEraseBkgnd(CDC* pDC)
{
	CRect rc;
	GetClientRect(&rc);
	pDC->FillSolidRect(rc, CSkinMgr::Get()->m_clrDlgBg.ToCOLORREF());
	return TRUE;
}

void CAmdMediaInsertDlg::OnPaint()
{
	CPaintDC dc(this);
	CRect rcClient;
	GetClientRect(&rcClient);
	dc.FillSolidRect(rcClient, CSkinMgr::Get()->m_clrDlgBg.ToCOLORREF());
	dc.SetBkMode(TRANSPARENT);

	const int nW = rcClient.Width();
	const int nH = rcClient.Height();

	
	CFont* pOldFont = dc.SelectObject(&m_fontTitle);
	dc.SetTextColor(CSkinMgr::Get()->m_clrText36.ToCOLORREF());
	CRect rcName(20, 14, nW - 20, 40);
	dc.DrawText(m_csName, &rcName, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
	dc.SelectObject(&m_fontUI);

	dc.FillSolidRect(20, 48, nW - 40, 1, CSkinMgr::Get()->m_clrDlgSep.ToCOLORREF());

	
	struct _Row { LPCWSTR pszLabel; const CString* pValue; };
	_Row rows[4] = {
		{ MEDIA_LABEL_SIZE,    &m_csSize },
		{ MEDIA_LABEL_LENGTH,  &m_csDuration },
		{ MEDIA_LABEL_PICTURE, &m_csPicture },
		{ MEDIA_LABEL_CODEC,   &m_csCodec },
	};
	int y = 62;
	for (int i = 0; i < 4; i++) {
		dc.SelectObject(&m_fontLabel);
		dc.SetTextColor(CSkinMgr::Get()->m_clrText129.ToCOLORREF());
		CRect rcLabel(20, y, 100, y + 20);
		dc.DrawText(rows[i].pszLabel, &rcLabel, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
		dc.SelectObject(&m_fontUI);
		dc.SetTextColor(CSkinMgr::Get()->m_clrText36.ToCOLORREF());
		CRect rcValue(104, y, nW - 20, y + 20);
		dc.DrawText(*rows[i].pValue, &rcValue, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
		y += 26;
	}

	
	const int nBtnW = 92;
	const int nBtnH = 32;
	m_rcOk.SetRect(nW - 20 - nBtnW, nH - 18 - nBtnH, nW - 20, nH - 18);
	m_rcCancel.SetRect(m_rcOk.left - 10 - nBtnW, m_rcOk.top,
	                   m_rcOk.left - 10, m_rcOk.bottom);

	
	if (!m_bAudio) {
		const int nRadioY = m_rcOk.top - 36;
		m_rcDock.SetRect(104, nRadioY - 4, 250, nRadioY + 22);
		m_rcFloat.SetRect(268, nRadioY - 4, 420, nRadioY + 22);

		dc.SelectObject(&m_fontLabel);
		dc.SetTextColor(CSkinMgr::Get()->m_clrText129.ToCOLORREF());
		CRect rcPosLabel(20, nRadioY - 2, 100, nRadioY + 20);
		dc.DrawText(MEDIA_LABEL_POS, &rcPosLabel, DT_LEFT | DT_VCENTER | DT_SINGLELINE);

		dc.SelectObject(&m_fontUI);
		const CRect rcs[2] = { m_rcDock, m_rcFloat };
		const BOOL bOn[2] = { m_bDockVideo, !m_bDockVideo };
		const LPCWSTR pszText[2] = { MEDIA_POS_DOCK, MEDIA_POS_FLOAT };
		for (int i = 0; i < 2; i++) {
			CRect rcCircle(rcs[i].left, nRadioY, rcs[i].left + 14, nRadioY + 14);
			CPen pen(PS_SOLID, 1, bOn[i] ? CSkinMgr::Get()->m_clrRadioBtnSelected.ToCOLORREF() : CSkinMgr::Get()->m_clrRadioNormal.ToCOLORREF());
			CBrush br(CSkinMgr::Get()->m_clrDlgBg.ToCOLORREF());
			CPen* pOldPen = dc.SelectObject(&pen);
			CBrush* pOldBr = dc.SelectObject(&br);
			dc.Ellipse(rcCircle);
			dc.SelectObject(pOldBr);
			dc.SelectObject(pOldPen);
			if (bOn[i]) {
				CBrush brOn(CSkinMgr::Get()->m_clrRadioBtnSelected.ToCOLORREF());
				CPen penOn(PS_SOLID, 1, CSkinMgr::Get()->m_clrRadioBtnSelected.ToCOLORREF());
				pOldPen = dc.SelectObject(&penOn);
				pOldBr = dc.SelectObject(&brOn);
				CRect rcDot = rcCircle;
				rcDot.DeflateRect(4, 4);
				dc.Ellipse(rcDot);
				dc.SelectObject(pOldBr);
				dc.SelectObject(pOldPen);
			}
			dc.SetTextColor(CSkinMgr::Get()->m_clrText36.ToCOLORREF());
			CRect rcText(rcs[i].left + 20, nRadioY - 3, rcs[i].right, nRadioY + 17);
			dc.DrawText(pszText[i], &rcText, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
		}
	}

	
	if (!m_csWarning.IsEmpty()) {
		const int nWarnBottom = m_bAudio ? (m_rcOk.top - 12) : (m_rcOk.top - 68);
		CRect rcWarn(20, 168, nW - 20, nWarnBottom);
		dc.SetTextColor(CSkinMgr::Get()->IsDarkMode() ? RGB(255, 176, 96) : RGB(190, 80, 0));
		dc.DrawText(m_csWarning, &rcWarn, DT_LEFT | DT_TOP | DT_WORDBREAK | DT_NOPREFIX);
	}

	
	if (!m_bAudio && m_bShowTranscode) {
		m_rcTranscode.SetRect(20, m_rcOk.top - 64, nW - 20, m_rcOk.top - 40);
		CRect rcBox(20, m_rcTranscode.top + 3, 34, m_rcTranscode.top + 17);
		CPen pen(PS_SOLID, 1, m_bTranscode ? CSkinMgr::Get()->m_clrCheckBtnBorderSelected.ToCOLORREF() : CSkinMgr::Get()->m_clrCheckBtnBorderNormal.ToCOLORREF());
		CBrush br(m_bTranscode ? CSkinMgr::Get()->m_clrCheckBtnSelected.ToCOLORREF() : CSkinMgr::Get()->m_clrDlgBg.ToCOLORREF());
		CPen* pOldPen = dc.SelectObject(&pen);
		CBrush* pOldBr = dc.SelectObject(&br);
		dc.Rectangle(rcBox);
		dc.SelectObject(pOldBr);
		dc.SelectObject(pOldPen);
		if (m_bTranscode) {
			CPen penCheck(PS_SOLID, 2, CSkinMgr::Get()->m_clrDlgBtnOkText.ToCOLORREF());
			pOldPen = dc.SelectObject(&penCheck);
			dc.MoveTo(rcBox.left + 3, rcBox.top + 7);
			dc.LineTo(rcBox.left + 6, rcBox.top + 10);
			dc.LineTo(rcBox.left + 12, rcBox.top + 3);
			dc.SelectObject(pOldPen);
		}
		dc.SetTextColor(CSkinMgr::Get()->m_clrText36.ToCOLORREF());
		CRect rcLabel(rcBox.right + 8, m_rcTranscode.top, nW - 20, m_rcTranscode.bottom);
		dc.DrawText(MEDIA_TRANSCODE, &rcLabel,
		            DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
	}

	
	dc.SelectObject(&m_fontBold);
	_DrawButton(dc, m_rcCancel, MEDIA_BTN_CANCEL, FALSE, m_nHover == HOVER_CANCEL);
	_DrawButton(dc, m_rcOk, MEDIA_BTN_INSERT, TRUE, m_nHover == HOVER_OK);

	dc.SelectObject(pOldFont);
}

void CAmdMediaInsertDlg::UpdateHover(int nHover)
{
	if (nHover == m_nHover) {
		return;
	}
	m_nHover = nHover;
	Invalidate(FALSE);
}

void CAmdMediaInsertDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	int nHover = HOVER_NONE;
	if (m_rcOk.PtInRect(point)) {
		nHover = HOVER_OK;
	}
	else if (m_rcCancel.PtInRect(point)) {
		nHover = HOVER_CANCEL;
	}
	else if (!m_bAudio && m_rcDock.PtInRect(point)) {
		nHover = HOVER_DOCK;
	}
	else if (!m_bAudio && m_rcFloat.PtInRect(point)) {
		nHover = HOVER_FLOAT;
	}
	else if (!m_bAudio && m_bShowTranscode && m_rcTranscode.PtInRect(point)) {
		nHover = HOVER_TRANSCODE;
	}
	UpdateHover(nHover);

	TRACKMOUSEEVENT tme;
	memset(&tme, 0, sizeof(tme));
	tme.cbSize = sizeof(tme);
	tme.dwFlags = TME_LEAVE;
	tme.hwndTrack = m_hWnd;
	::TrackMouseEvent(&tme);

	CWnd::OnMouseMove(nFlags, point);
}

void CAmdMediaInsertDlg::OnMouseLeave()
{
	UpdateHover(HOVER_NONE);
}

void CAmdMediaInsertDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
	if (m_rcOk.PtInRect(point)) {
		Finish(IDOK);
		return;
	}
	if (m_rcCancel.PtInRect(point)) {
		Finish(IDCANCEL);
		return;
	}
	if (!m_bAudio && m_rcDock.PtInRect(point)) {
		m_bDockVideo = TRUE;
		Invalidate(FALSE);
		return;
	}
	if (!m_bAudio && m_rcFloat.PtInRect(point)) {
		m_bDockVideo = FALSE;
		Invalidate(FALSE);
		return;
	}
	if (!m_bAudio && m_bShowTranscode && m_rcTranscode.PtInRect(point)) {
		m_bTranscode = m_bTranscode ? FALSE : TRUE;
		Invalidate(FALSE);
		return;
	}
	CWnd::OnLButtonDown(nFlags, point);
}

void CAmdMediaInsertDlg::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	if (VK_RETURN == nChar) {
		Finish(IDOK);
		return;
	}
	if (VK_ESCAPE == nChar) {
		Finish(IDCANCEL);
		return;
	}
	CWnd::OnKeyDown(nChar, nRepCnt, nFlags);
}

void CAmdMediaInsertDlg::OnClose()
{
	Finish(IDCANCEL);
}

void CAmdMediaInsertDlg::PostNcDestroy()
{
	CWnd::PostNcDestroy();
	delete this;
}
