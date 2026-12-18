#include "pch.h"
#include "AboutDlg.h"
#include "AmindPDF.h"
#include "Amd_Language.h"

#include "dlg_widgets.h"
#include "SkinMgr/SkinMgr.h"



CAmdEdt_BaseBtn::CAmdEdt_BaseBtn()
{
	m_uStatus = 0;
}

CAmdEdt_BaseBtn::~CAmdEdt_BaseBtn()
{

}
void CAmdEdt_BaseBtn::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct)
{
	if (NULL == lpDrawItemStruct->hDC)
		return;
	CDC *pDC = CDC::FromHandle(lpDrawItemStruct->hDC);
	CRect rcBtn;
	GetClientRect(rcBtn);


	CDC memDC;
	memDC.CreateCompatibleDC(pDC);

	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(pDC, rcBtn.Width(), rcBtn.Height());
	memDC.SelectObject(memBmp);

	int nCheck = this->GetCheck();
	UINT state = lpDrawItemStruct->itemState;
	if (state & ODS_FOCUS)
	{
		m_uStatus |= CBS_FOCUS;
	}
	else
	{
		m_uStatus &= ~CBS_FOCUS;
	}
	if (state & ODS_SELECTED)
	{
		m_uStatus |= CBS_SELECTED;
	}
	if (m_uStatus & CBS_OVER )
	{

		DrawFoucs(&memDC, rcBtn);
	}
	else if (m_uStatus & CBS_SELECTED || m_uStatus & CBS_CHECKED)
	{
		DrawSelected(&memDC, rcBtn);
	}
	else if (state & ODS_DISABLED)
	{
		DrawDisabled(&memDC, rcBtn);
	}
	else {
		DrawNormal(&memDC, rcBtn);
	}
	pDC->BitBlt(0, 0, rcBtn.Width(), rcBtn.Height(), &memDC, 0, 0, SRCCOPY);
	memBmp.DeleteObject();
}
BOOL CAmdEdt_BaseBtn::PreTranslateMessage(MSG* pMsg)
{
	if (WM_KEYDOWN == pMsg->message
		&& this == GetFocus()
		&& pMsg->hwnd == GetSafeHwnd()
		&& VK_RETURN == pMsg->wParam)
	{
		SendMessage(BM_CLICK, 0, 0);

		return TRUE;
	}

	return CButton::PreTranslateMessage(pMsg);
}
void CAmdEdt_BaseBtn::PreSubclassWindow()
{
	CButton::PreSubclassWindow();
	ModifyStyle(0, BS_OWNERDRAW);


}


CFont* CAmdEdt_LinkButton::LoadFont()
{
	if (NULL == m_pFont){
		m_pFont = new CFont;
		LOGFONTW lf;
		memset(&lf, 0, sizeof(LOGFONT));
		_tcscpy_s(lf.lfFaceName, LF_FACESIZE, (LPCWSTR)m_csFontName);
		lf.lfCharSet = ANSI_CHARSET;
		lf.lfHeight = m_nSize;
		lf.lfPitchAndFamily = DEFAULT_PITCH | FF_SWISS;
		lf.lfWeight = m_nWeight;
		lf.lfQuality = DEFAULT_QUALITY;
		lf.lfItalic = FALSE;
		lf.lfUnderline = 0;


	}
	return m_pFont;
}
void CAmdEdt_LinkButton::SetUrl(CString& csURL, BOOL bReCalcSize, CRect* pNewPos)
{
	m_csURL = csURL;
	if (bReCalcSize){
		CRect rcText(0, 0, 1000, 50);
		CDC* pDC = this->GetDC();
		LoadFont();
		CFont* pOldFont = (CFont*)pDC->SelectObject(m_pFont);
		pDC->DrawText(csURL, rcText, DT_CALCRECT);
		pDC->SelectObject(pOldFont);
		this->ReleaseDC(pDC);

		CRect rcThis;
		this->GetWindowRect(rcThis);
		CWnd* pParent = this->GetParent();
		if (NULL == pParent)
			return;
		pParent->ScreenToClient(rcThis);
		rcThis.right = rcThis.left + rcText.Width() + 2;
		rcThis.top = rcThis.bottom - rcText.Height() - 2;
		this->MoveWindow(rcThis, TRUE);

		pNewPos->left = rcThis.left;
		pNewPos->right = rcThis.right;
		pNewPos->top = rcThis.top;
		pNewPos->bottom = rcThis.bottom;
	}

}
BEGIN_MESSAGE_MAP(CAmdEdt_LinkButton, CAmdEdt_BaseBtn)
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_MESSAGE(WM_MOUSELEAVE, OnMouseLeave)
	ON_MESSAGE(WM_MOUSEHOVER, OnMouseHover)
END_MESSAGE_MAP()

void CAmdEdt_LinkButton::OnMouseMove(UINT nFlags, CPoint point)
{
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

	CButton::OnMouseMove(nFlags, point);

	
}

LRESULT CAmdEdt_LinkButton::OnMouseLeave(WPARAM wParam, LPARAM lParam)
{
	m_uStatus &= (~CBS_OVER);
	m_uStatus &= (~CBS_TRACKING);
	InvalidateRect(NULL, FALSE);

	return 0;
}

LRESULT CAmdEdt_LinkButton::OnMouseHover(WPARAM wParam, LPARAM lParam)
{
	m_uStatus |= CBS_OVER;
	InvalidateRect(NULL);

	return 0;
}
void CAmdEdt_LinkButton::OnLButtonDown(UINT nFlags, CPoint point)
{
	m_uStatus |= CBS_SELECTED;
	InvalidateRect(NULL);
}

void CAmdEdt_LinkButton::OnLButtonUp(UINT nFlags, CPoint point)
{
	BOOL bSendMessage = m_uStatus & CBS_SELECTED;
	if (m_uStatus & CBS_SELECTED){
		if (m_uStatus & CBS_CHECKED)
			m_uStatus &= ~CBS_CHECKED;
		else
			m_uStatus |= CBS_CHECKED;
	}

	m_uStatus &= ~CBS_SELECTED;

	Invalidate();
	if (bSendMessage)
	{
		int nID = this->GetDlgCtrlID();
		CWnd* pWnd = this->GetParent();
		pWnd->SendMessage(WM_COMMAND, MAKELPARAM(nID, BN_CLICKED), 0);
	}
}
CAmdEdt_LinkButton::~CAmdEdt_LinkButton()
{
	if (m_pFont)
	{
		m_pFont->DeleteObject();
		delete m_pFont;
	}
}
void CAmdEdt_LinkButton::DrawNormal(CDC* pDC, CRect rect)
{
	pDC->SetBkMode(TRANSPARENT);
	pDC->FillSolidRect(rect, m_clrBk);
	pDC->SetBkMode(TRANSPARENT);
	CRect rcText = rect;
	rcText.bottom -= 4;
	CFont* pOldFont = (CFont*)pDC->SelectObject(m_pFont);
	pDC->SetTextColor(m_clrFont);
	pDC->DrawText(m_csURL, rcText, DT_LEFT | DT_BOTTOM | DT_SINGLELINE);
	pDC->SelectObject(pOldFont);
}
void CAmdEdt_LinkButton::DrawFoucs(CDC* pDC, CRect rect)
{
	DrawNormal(pDC, rect);
	CPen pen;
	pen.CreatePen(PS_SOLID, 1, m_clrFont);
	CPen* pOldPen = (CPen*)pDC->SelectObject(&pen);
	pDC->MoveTo(rect.left, rect.bottom - 4);
	pDC->LineTo(rect.right, rect.bottom - 4);
	pDC->SelectObject(pOldPen);
}
void CAmdEdt_LinkButton::DrawSelected(CDC* pDC, CRect rect)
{
	DrawFoucs(pDC, rect);
}
void CAmdEdt_LinkButton::DrawDisabled(CDC* pDC, CRect rect)
{
	DrawNormal(pDC, rect);
}



BEGIN_MESSAGE_MAP(CAmdEdt_ImageCtrl, CStatic)
	ON_WM_PAINT()
END_MESSAGE_MAP()
static IPDF_DIBitmap* _LoadPDFImg(const CString& csImg, int iPage, int width, int height)
{
	IPDF_Document* pPDDoc = PDSDK_NewDocument();
	if (pPDDoc) {
		if (0 == pPDDoc->Open(csImg)) {
			IPDF_Page* pPage = pPDDoc->GetPage(iPage);
			if (pPage) {
				pPage->ParseContent();
				
				IPDF_Matrix* pCTM = PDSDK_NewMatrix();
				pPage->GetDisplayMatrix(pCTM, 0, 0, width, height, 0);
				IPDF_DIBitmap* pBmp = PDSDK_NewDIBitmap(DIB_ARGB, width, height);
				pBmp->Clear(COLOR_ARGB_MAKE(0, 255, 255, 255));
				IPDF_RenderContext* pRender = PDSDK_NewRenderContext();
				pRender->Create(pPage, pCTM);
				RENDER_OPTION opt;
				opt.m_BackColor = COLOR_ARGB_MAKE(0, 255, 255, 255);
				opt.m_ForeColor = COLOR_ARGB_MAKE(0, 0, 0, 0);
				opt.m_ColorMode = PDSDK_RENDER_COLOR_NORMAL;
				opt.m_Flags = PDSDK_RENDER_CLEARTYPE;
				pRender->Render(pBmp, pCTM, &opt);
				
				pCTM->Release();
				pRender->Release();
				pPage->Release();

				return pBmp;
			}
		}


		PDSDK_ReleaseDocument(pPDDoc);
	}

	return NULL;
}
void CAmdEdt_ImageCtrl::OnPaint()
{
	CPaintDC dc(this);
	CRect rcClient;
	this->GetClientRect(rcClient);
	dc.FillSolidRect(rcClient, GetSysColor(COLOR_BTNFACE));


	if (NULL == m_pImg)
	{
	
	
	}
	if (m_pImg)
	{
		IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
		pWinDC->Attach(dc.GetSafeHdc());
		pWinDC->SetDIBits(m_pImg, 0, 0);
		pWinDC->Release();
	}
}


CAboutDlg::CAboutDlg() noexcept : CDialogEx(IDD_ABOUTBOX)
{
	m_bInClose = FALSE;
	m_pBmpBanner = NULL;
	m_pBmpLogo = NULL;
	m_pMaskWnd = NULL;
}

CAboutDlg::~CAboutDlg() {

}



BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
	
	ON_WM_DESTROY()
	ON_WM_CREATE()
	ON_WM_PAINT()
	
	
	
	
	
	
	ON_WM_SIZE()
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(IDC_BTN_VISITURL, &CAboutDlg::OnBnClickedVisitURL)
	
		
	ON_WM_LBUTTONDOWN()
	ON_WM_MOUSEMOVE()
END_MESSAGE_MAP()

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);


	
}

void CAboutDlg::OnPaint()
{
	CPaintDC dc(this); 

	CRect rcClient;
	GetClientRect(rcClient);
	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(&dc, rcClient.Width(), rcClient.Height());
	memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);
	memDC.FillSolidRect(rcClient.left, rcClient.top, rcClient.Width(), rcClient.Height(), RGB(255, 255, 255));
	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	pWinDC->Attach(memDC.GetSafeHdc());
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	
	CSkinMgr::FilleRect(g, rcClient, Gdiplus::Color(255, 240, 240, 240), FALSE);
	CRect rcBanner;
	GetDlgItem(IDC_STATIC_BANNER)->GetWindowRect(&rcBanner);
	if (m_pBmpBanner)
	{
		pWinDC->SetDIBits(m_pBmpBanner, 0, 0);
	}
	if (m_pBmpLogo) {
		CRect rc;
		GetDlgItem(IDC_STATIC_LOGO)->GetWindowRect(&rc);
		ScreenToClient(&rc);
		pWinDC->SetDIBits(m_pBmpLogo, rc.left, rc.top);
	}

	
	{

		int nMargin = 20;
		int nBtnSize = 32;
		m_rcClose = CRect(rcClient.right - nMargin - nBtnSize, rcClient.top, rcClient.right - nMargin, rcClient.top + nBtnSize);

		int dy = 12;
		if (dy > 0) {
			m_rcClose.OffsetRect(0, dy);
		}
		





		
		CRect rcInner = m_rcClose;
		rcInner.DeflateRect(8, 8);
		Point pt1, pt2, pt3, pt4;
		pt1.X = rcInner.left; pt1.Y = rcInner.top;
		pt2.X = rcInner.right; pt2.Y = rcInner.bottom;
		pt3.X = rcInner.left; pt3.Y = rcInner.bottom;
		pt4.X = rcInner.right; pt4.Y = rcInner.top;

		Pen p2(m_bInClose ? Color(255, 255, 255, 255) : Color(255, 229, 229, 245), 2);
		g.DrawLine(&p2, pt1, pt2);
		g.DrawLine(&p2, pt3, pt4);
	}
	
	UINT uStcs[] = { IDC_STC_TITLE,IDC_STC_VER,IDC_STATIC_COPYRIGHT };
	float fSizes[] = { 26 * 0.75f, 14 * 0.75f, 12 * 0.75f };
	Color clrs[] = { Gdiplus::Color(255, 36, 36, 36), Gdiplus::Color(255, 89, 89, 89), Gdiplus::Color(255, 129, 129, 129) };
	for (int i = 0; i < sizeof(uStcs) / sizeof(UINT); i++) {
		CString cs;
		GetDlgItemText(uStcs[i], cs);
		CRect rc;
		GetDlgItem(uStcs[i])->GetWindowRect(&rc);
		ScreenToClient(&rc);
		RectF rf;
		rf.X = rc.left; rf.Width = rc.Width(); rf.Y = rc.top; rf.Height = rc.Height();
		CSkinMgr::DrawText(g, cs, rf, TRUE, FALSE, TRUE, clrs[i],
			pSkinMgr->m_csFontMain, fSizes[i], (IDC_STC_TITLE == uStcs[i]) ? FontStyleBold : FontStyleRegular);
	}



	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);

	pWinDC->Release();
	memBmp.DeleteObject();
	memDC.DeleteDC();
}
void CAboutDlg::LoadStcFont()
{
	HDC dc = ::GetDC(NULL);
	double dev_dpi_rate_cx = GetDeviceCaps(dc, LOGPIXELSX) / 96.0f;

	LOGFONTW lf;
	memset(&lf, 0, sizeof(LOGFONT));
	_tcscpy_s(lf.lfFaceName, LF_FACESIZE, _T("Arial"));
	lf.lfCharSet = ANSI_CHARSET;
	
	lf.lfHeight = 230;
	lf.lfPitchAndFamily = DEFAULT_PITCH | FF_SWISS;
	lf.lfWeight = FW_NORMAL;
	lf.lfQuality = DEFAULT_QUALITY;
	lf.lfItalic = FALSE;
	lf.lfUnderline = 0;




::ReleaseDC(NULL, dc);
}
void CAboutDlg::OnBnClickedVisitURL()
{
	CString strURL;

	if (strURL.IsEmpty()) {
		strURL = (theApp.GetLicenseMgr() != NULL) ? theApp.GetLicenseMgr()->GetSiteBaseUrl() : CString();
		if (strURL.IsEmpty()) {
			return;
		}
	}
	
	
	strURL.Replace(L"\u00AD", L"-");
	if (0 != strURL.Find(L"https://")) {
		CString cs = L"https://" + strURL;
		strURL = cs;
	}
	ShellExecuteW(NULL, L"open", strURL, NULL, NULL, SW_SHOW);
}


static CString  _GetAppVersion(BOOL bFullVer)
{
	HRSRC  hResource = FindResource(NULL, MAKEINTRESOURCE(VS_VERSION_INFO), RT_VERSION);
	HGLOBAL  hGlobal = LoadResource(NULL, hResource);
	PBYTE p = (PBYTE)LockResource(hGlobal);
	p += (6 + wcslen((WCHAR*)(p + 6)) * 2 + 2 + 3) / 4 * 4;
	
	
	
	

	VS_FIXEDFILEINFO* pInfo = (VS_FIXEDFILEINFO*)p;
	CString versionstr;
	int major = pInfo->dwFileVersionMS / 65536;
	int minor = pInfo->dwFileVersionMS % 65536;
	int year = pInfo->dwFileVersionLS >> 16;
	int date = pInfo->dwFileVersionLS & 0xFFFF;
	if (bFullVer)
		versionstr.Format(L"%d.%d.%d.%04d", major, minor, year, date);
	else
		versionstr.Format(L"%d.%d.%d", major, minor, year);


	FreeResource(hGlobal);
	return versionstr;
}
BOOL CAboutDlg::OnInitDialog()
{
	if (!m_pMaskWnd) {
		CRect rcMain;
		AfxGetMainWnd()->GetWindowRect(&rcMain);
		AfxGetMainWnd()->ScreenToClient(&rcMain);
		m_pMaskWnd = new CMaskWnd();
		m_pMaskWnd->Create(NULL, NULL, WS_VISIBLE | WS_CLIPCHILDREN, rcMain, AfxGetMainWnd(), 0);
		m_pMaskWnd->ShowWindow(SW_SHOW);
	}
	theApp.EnableWindowRoundedCorners(GetSafeHwnd(), DWMWCP_ROUND_A);
	CDialog::OnInitDialog();

	m_fontItemTitle.CreateFont(48, 0, 0, 0, FW_BOLD, FALSE, FALSE, 0,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Arial");
	m_fontItemVer.CreateFont(20, 0, 0, 0, FW_BOLD, FALSE, FALSE, 0,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Arial");

	
	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", this->m_hWnd, MAKEINTRESOURCE(IDD));
	
	CRect rcBanner;
	GetDlgItem(IDC_STATIC_BANNER)->GetWindowRect(&rcBanner);
	m_pBmpBanner = CSkinMgr::Get()->LoadPDFPage(IDR_PDF_ABOUTBOX_ICONS, 0, rcBanner.Width(), rcBanner.Height());
	GetDlgItem(IDC_STATIC_LOGO)->GetWindowRect(&rcBanner);
	m_pBmpLogo = CSkinMgr::Get()->LoadPDFPage(IDR_PDF_ABOUTBOX_ICONS, 1, rcBanner.Width(), rcBanner.Height());




	CString csVer = _GetAppVersion(TRUE);

	CString csStcVer;
	this->GetDlgItemTextW(IDC_STC_VER, csStcVer);
	csStcVer += csVer;
	this->SetDlgItemTextW(IDC_STC_VER, csStcVer);

	
	CString csCopy;
	GetDlgItemText(IDC_STATIC_COPYRIGHT, csCopy);
	int nPos = csCopy.Find(L"202");
	if (nPos > 0) {
		CString cs = csCopy.Mid(nPos, 4);
		CTime tmCur = CTime::GetCurrentTime();
		int nYear = tmCur.GetYear();
		CString csT;
		csT.Format(L"%d", nYear);
		if (csT.Compare(cs) > 0) {
			csCopy.Replace(cs, csT);
			SetDlgItemText(IDC_STATIC_COPYRIGHT, csCopy);
		}
		
	}



	CRect rcNewPos;
	CString strURL = L"";
	GetDlgItemText(IDC_BTN_VISITURL, strURL);
	if (strURL.IsEmpty()) {
		strURL = (theApp.GetLicenseMgr() != NULL) ? theApp.GetLicenseMgr()->GetSiteBaseUrl() : CString();
	}

	UINT uStcs[] = { IDC_STATIC_BANNER,IDC_STATIC_LOGO,IDC_STC_TITLE,IDC_STC_VER,IDC_STATIC_COPYRIGHT };
	for (int i = 0; i < sizeof(uStcs) / sizeof(UINT); i++) {
		GetDlgItem(uStcs[i])->ShowWindow(SW_HIDE);
	}


	return TRUE;  
	
}

void CAboutDlg::OnDestroy()
{
	CDialogEx::OnDestroy();
	
	::DeleteObject(m_hBgBrush);

	m_fontItemTitle.DeleteObject();
	m_fontItemVer.DeleteObject();

	if (m_pBmpBanner) {
		m_pBmpBanner->Release();
		m_pBmpBanner = NULL;
	}
	if (m_pBmpLogo) {
		m_pBmpLogo->Release();
		m_pBmpLogo = NULL;
	}
	if (m_pMaskWnd) {
		m_pMaskWnd->DestroyWindow();
		m_pMaskWnd = NULL;
	}
}

BOOL CAboutDlg::PreTranslateMessage(MSG* pMsg)
{
	
	if (WM_SYSKEYDOWN == pMsg->message && pMsg->wParam == VK_MENU) {
		return TRUE;
	}
	return CDialogEx::PreTranslateMessage(pMsg);
}

void CAboutDlg::OnSize(UINT nType, int cx, int cy)
{
	CDialog::OnSize(nType, cx, cy);
	if (m_Rgn.GetSafeHandle()) {
		m_Rgn.DeleteObject();
	}
	CRect rc;
	GetWindowRect(&rc); 
	rc -= rc.TopLeft();
	m_Rgn.CreateRoundRectRgn(rc.left, rc.top, rc.right, rc.bottom, 6, 6); 
	SetWindowRgn(m_Rgn, TRUE); 
}
HBRUSH CAboutDlg::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
{
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CRect rcClient;
	pWnd->GetClientRect(rcClient);
	if (nCtlColor == CTLCOLOR_STATIC) {
		pDC->FillSolidRect(rcClient, RGB(240, 240, 240));
	}
	else if (nCtlColor == CTLCOLOR_EDIT) {
		pDC->SetTextColor(RGB(91, 91, 91));
		return (HBRUSH)::GetStockObject(WHITE_BRUSH);

	}
	if (NULL == m_hBgBrush) {
		m_hBgBrush = ::CreateSolidBrush(RGB(240, 240, 240));
	}
	return m_hBgBrush;
}
int CAboutDlg::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CDialog::OnCreate(lpCreateStruct) == -1)
		return -1;

	m_hBgBrush = CreateSolidBrush(RGB(245, 249, 255));
	LoadStcFont();
	return 0;
}
LRESULT CAboutDlg::DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	







		return CDialog::DefWindowProc(message, wParam, lParam);
}



void CAboutDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
	if (m_rcClose.PtInRect(point)) {
		EndDialog(IDCANCEL);
		return;
	}
	CDialogEx::OnLButtonDown(nFlags, point);
}


void CAboutDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	BOOL bInv = FALSE;;
	if (m_rcClose.PtInRect(point)) {
		if (!m_bInClose) {
			m_bInClose = TRUE;
			bInv = TRUE;
		}
	}
	else {
		if (m_bInClose) {
			m_bInClose = FALSE;
			bInv = TRUE;
		}
	}
	if (bInv) {
		CRect rc = m_rcClose;
		rc.InflateRect(1, 1);
		InvalidateRect(&rc);
	}
	CDialogEx::OnMouseMove(nFlags, point);
}
