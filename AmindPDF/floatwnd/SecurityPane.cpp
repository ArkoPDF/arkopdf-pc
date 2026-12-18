#include "pch.h"
#include "../MainFrm.h"
#include "SecurityPane.h"

#include "../Amd_Language.h"
#include "../ui_style.h"
#ifndef SHARED_HANDLERS
#include "../AmindPDF.h"
#endif
#include "../SkinMgr/SkinMgr.h"



static void _DrawRoundRectange(Gdiplus::Graphics& g, float x, float y, float Width,
	float Height, float arcSize, Color lineColor, float lineWidth, BOOL bDash, BOOL fillPath, Color fillColor)
{
	
	float hew = 10;
	float heh = 10;

	
	if (fabs(hew - heh) > 10) {
		hew = heh = hew > heh ? heh : hew;
	}

	
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);


	
	GraphicsPath roundRectPath;

	
	roundRectPath.AddLine(x + hew, y, x + Width - hew, y);  
	roundRectPath.AddArc(x + Width - 2 * hew, y, 2 * hew, 2 * heh, 270, 90); 

	roundRectPath.AddLine(x + Width, y + heh, x + Width, y + Height - heh);  
	roundRectPath.AddArc(x + Width - 2 * hew, y + Height - 2 * heh, 2 * hew, 2 * heh, 0, 90); 

	roundRectPath.AddLine(x + Width - hew, y + Height, x + hew, y + Height);  
	roundRectPath.AddArc(x, y + Height - 2 * heh, 2 * hew, 2 * heh, 90, 90); 

	roundRectPath.AddLine(x, y + Height - heh, x, y + heh);  
	roundRectPath.AddArc(x, y, 2 * hew, 2 * heh, 180, 90); 

	
	Pen pen(lineColor, lineWidth);
	
	if (bDash) {
		pen.SetDashStyle(DashStyleDash);
	}


	
	g.DrawPath(&pen, &roundRectPath);

	
	if (!fillPath) {
		return;
	}
	else if (fillColor.GetAlpha() == 0) {
		fillColor = lineColor; 
	}

	
	SolidBrush brush(fillColor);

	
	g.FillPath(&brush, &roundRectPath);

}
static void _DrawShadow(IPDF_WindowsDevice* pWinDC, const CRect& rcClient, const CRect& rcRealClient) {
	int corn_clr[48] = { 207,211,215,218,221,224,
						208,212,216,219,222,225,
						209,213,217,220,223,226,
						211,215,219,222,225,228,
						212,216,220,223,226,229,
						214,218,222,225,228,231,
						216,220,224,227,229,232,
						221,225,229,232,235,238 };
	
	
	int c[6] = { 187,193,202,207,210,221 };

	int xStart = rcRealClient.left;
	int yStart = rcRealClient.top;
	int xEnd = rcRealClient.right;
	
	for (int i = 0; i < 6; i++) {
		pWinDC->DrawCosmeticLine((float)xStart, (float)yStart - i, (float)xEnd, (float)yStart - i,
			COLOR_ARGB_MAKE(45, c[i], c[i], c[i]), PDSDK_FILL_WINDING, 45);
	}
	
	yStart = rcRealClient.bottom;
	for (int i = 0; i < 6; i++) {
		pWinDC->DrawCosmeticLine((float)xStart, (float)yStart + i, (float)xEnd, (float)yStart + i,
			COLOR_ARGB_MAKE(45, c[i], c[i], c[i]), PDSDK_FILL_WINDING, 45);
	}
	
	xStart = rcClient.left;
	xEnd = rcRealClient.left;
	yStart = rcRealClient.top;
	int yEnd = rcRealClient.bottom;

	for (int i = 0; i < 6; i++) {
		pWinDC->DrawCosmeticLine((float)xEnd - i, (float)yStart, (float)xEnd - i, (float)yEnd,
			COLOR_ARGB_MAKE(45, c[i], c[i], c[i]), PDSDK_FILL_WINDING, 45);
	}

	
	xStart = rcRealClient.right + 1;
	for (int i = 0; i < 6; i++) {
		pWinDC->DrawCosmeticLine((float)xStart + i, (float)yStart, (float)xStart + i, (float)yEnd,
			COLOR_ARGB_MAKE(45, c[i], c[i], c[i]), PDSDK_FILL_WINDING, 45);
	}


	
	xStart = rcClient.left;
	yStart = rcRealClient.top;
	for (int i = 0; i < 6; i++) {
		for (int j = 0; j < 6; j++) {
			int clr = corn_clr[i * 6 + 2 + (5 - j)];
			pWinDC->DrawCosmeticLine((float)xStart + i, (float)yStart - j, (float)xStart + i, (float)yStart - j,
				COLOR_ARGB_MAKE(45, clr, clr, clr), PDSDK_FILL_WINDING, 45);
		}
	}
	
	xStart = rcRealClient.right + 1;
	for (int i = 0; i < 6; i++) {
		for (int j = 0; j < 6; j++) {
			if (i >= 4 && j >= 4)
				continue;
			int clr = corn_clr[i * 6 + 2 + j];
			pWinDC->DrawCosmeticLine((float)xStart + i, (float)yStart - j, (float)xStart + i, (float)yStart - j,
				COLOR_ARGB_MAKE(45, clr, clr, clr), PDSDK_FILL_WINDING, 45);
		}
	}

	
	xStart = rcClient.left;
	yStart = rcRealClient.bottom;
	for (int i = 0; i < 6; i++) {
		for (int j = 0; j < 6; j++) {
			if (i <= 1 && j >= 6)
				continue;
			int clr = corn_clr[i * 6 + (7 - j)];
			pWinDC->DrawCosmeticLine((float)xStart + i, (float)yStart + j, (float)xStart + i, (float)yStart + j,
				COLOR_ARGB_MAKE(45, clr, clr, clr), PDSDK_FILL_WINDING, 45);
		}
	}
	
	xStart = rcRealClient.right + 1;

	for (int i = 0; i < 6; i++) {
		for (int j = 0; j < 8; j++) {
			if (i >= 4 && j >= 6)
				continue;
			int clr = corn_clr[i * 6 + j];
			pWinDC->DrawCosmeticLine((float)xStart + i, (float)yStart + j, (float)xStart + i, (float)yStart + j,
				COLOR_ARGB_MAKE(45, clr, clr, clr), PDSDK_FILL_WINDING, 45);
		}
	}
}



CSecurityPane::CSecurityPane(CWnd* pParent)
	:CDialogEx(IDD, pParent)
{
	m_pBackGround = NULL;
	m_uToolBtnID = -1;
	m_uStatus = 0;
	m_bMouseEnter = FALSE;
	m_hParent = pParent->GetSafeHwnd();

	m_pBmpOpenPwd = NULL;
	m_pBmpPermPwd = NULL;
	m_pBmpSecAttr = NULL;

	m_hBg = NULL;

}

CSecurityPane::~CSecurityPane()
{
	
	
}


void CSecurityPane::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	
	DDX_Control(pDX, IDC_STATIC_OPENPWD, m_btnOpenPwd);
	DDX_Control(pDX, IDC_STATIC_PERMPWD, m_btnPermPwd);
	DDX_Control(pDX, IDC_STATIC_SECATTR, m_btnSecAttr);
	
}

BEGIN_MESSAGE_MAP(CSecurityPane, CDialogEx)
	
	ON_WM_PAINT()
	ON_WM_KEYDOWN()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_RBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_WM_ERASEBKGND()
	ON_WM_SIZE()

	ON_MESSAGE(WM_MOUSELEAVE, OnMouseLeave)
	ON_MESSAGE(WM_MOUSEHOVER, OnMouseHover)
	
	ON_STN_CLICKED(IDC_STATIC_OPENPWD, &CSecurityPane::OnStnClickedStaticOpenPwd)
	ON_STN_CLICKED(IDC_STATIC_PERMPWD, &CSecurityPane::OnStnClickedStaticPermPwd)
	ON_STN_CLICKED(IDC_STATIC_SECATTR, &CSecurityPane::OnStnClickedStaticSecAttr)
	
	ON_WM_SHOWWINDOW()

END_MESSAGE_MAP()
void CSecurityPane::OnCancelMode()
{
	
	if (GetCapture() == this) {
	
		this->ShowWindow(SW_HIDE);
	}
}
void CSecurityPane::OnCancel()
{
	
}
void CSecurityPane::BuildBackground()
{
	
	if (m_pBackGround) {
		m_pBackGround->DeleteObject();
		delete m_pBackGround;
	}

	
	m_pBackGround = new CBitmap;
	CRect rcClient;
	this->GetClientRect(&rcClient);
	CDC bkDC;
	CDC* pDC = GetDC();
	bkDC.CreateCompatibleDC(pDC);
	m_pBackGround->CreateCompatibleBitmap(pDC, rcClient.Width(), rcClient.Height());
	bkDC.SelectObject(m_pBackGround);
	bkDC.SetBkMode(TRANSPARENT);


	CRect rcWnd;
	this->GetWindowRect(&rcWnd);

	HDC hDC = ::GetDC(NULL);
	CDC dcParent;
	dcParent.Attach(hDC);
	bkDC.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &dcParent, rcWnd.left, rcWnd.top, SRCCOPY);
	::ReleaseDC(NULL, hDC);
	bkDC.DeleteDC();
	this->ReleaseDC(pDC);
}

BOOL CSecurityPane::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CStaticBtn* arrBtns[3] = { &m_btnOpenPwd, &m_btnPermPwd,&m_btnSecAttr };
	UINT arrIDs[6] = { IDS_SEC_PANE_OPENPWD_TITLE ,IDS_SEC_PANE_OPENPWD_DESC ,
	IDS_SEC_PANE_PERMPWD_TITLE ,IDS_SEC_PANE_PERMPWD_DESC ,
	IDS_SEC_PANE_SECATTR_TITLE ,IDS_SEC_PANE_SECATTR_DESC };
	for (int i = 0; i < sizeof(arrBtns) / sizeof(CStaticBtn*); i++) {
		arrBtns[i]->SetColors(pSkinMgr->m_clrProtectPaneBtnBgNormal, 
			pSkinMgr->m_clrProtectPaneBtnBgNormal, pSkinMgr->m_clrProtectPaneBtnBgHov,
			pSkinMgr->m_clrProtectPaneBtnBgHov, pSkinMgr->m_clrProtectPaneBtnBorderNormal);

		CString csTitle = CAmdEdt_LanguageMgr::LoadString("AmindPDF", arrIDs[2*i]);
		CString csDesc = CAmdEdt_LanguageMgr::LoadString("AmindPDF", arrIDs[2 * i + 1]);
		arrBtns[i]->SetText(csTitle, csDesc);
	}
	
	CRect rcWin;
	GetWindowRect(rcWin);
	int left = m_ptShow.x - rcWin.Width() / 2;
	int top = m_ptShow.y;
	CRect rcNew(left, top, left + rcWin.Width(), top + rcWin.Height());
	MoveWindow(&rcNew);
	
	BuildBackground();
	SetCapture();

	
	GetDlgItem(IDC_STATIC_TITLE)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_STATIC_SEP)->ShowWindow(SW_HIDE);


	return TRUE;
}

void CSecurityPane::DrawBackground(CDC* pCmpDC, CDC* pDC, const CRect& rcDest, int xSrc, int ySrc)
{
	if (m_pBackGround) {
		CDC bkDC;
		bkDC.CreateCompatibleDC(pCmpDC);
		bkDC.SelectObject(m_pBackGround);
		bkDC.SetBkMode(TRANSPARENT);
		pDC->BitBlt(rcDest.left, rcDest.top, rcDest.Width(), rcDest.Height(), &bkDC, xSrc, ySrc, SRCCOPY);
		bkDC.DeleteDC();
	}
}
void CSecurityPane::OnPaint()
{
	CPaintDC dc(this); 
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CRect rcClient;
	GetClientRect(rcClient);
	CRect rcReal = rcClient;
	rcReal.DeflateRect(6, 6);

	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(&dc, rcClient.Width(), rcClient.Height());
	memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);
	memDC.FillSolidRect(rcClient.left, rcClient.top, 
		rcClient.Width(), rcClient.Height(), pSkinMgr->m_clrProtectPaneBg.ToCOLORREF());
	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);

	DrawBackground(&dc, &memDC, rcClient, 0, 0);
	

	
	CRect rcBorder = rcClient;
	rcBorder.DeflateRect(6, 6);

















	CSkinMgr::DrawRoundRect(g, rcBorder, 6, 1, pSkinMgr->m_clrProtectPaneBorder,
		TRUE, pSkinMgr->m_clrProtectPaneBg);
	
	CString csTitle;
	GetDlgItem(IDC_STATIC_TITLE)->GetWindowText(csTitle);
	CRect rcT;
	GetDlgItem(IDC_STATIC_TITLE)->GetWindowRect(&rcT);
	ScreenToClient(&rcT);
	RectF rcTitle;
	rcTitle.X = rcT.left;
	rcTitle.Y = rcT.top;
	rcTitle.Width = rcT.Width();
	rcTitle.Height = rcT.Height();
	CSkinMgr::DrawText(g, csTitle, rcTitle, FALSE, TRUE, TRUE,
		pSkinMgr->m_clrProtectPaneTitleText, pSkinMgr->m_csFontMain,
		pSkinMgr->m_fProtectPaneTitleFontSize, FontStyleBold);
	
	CRect rcSep;
	GetDlgItem(IDC_STATIC_SEP)->GetWindowRect(&rcSep);
	this->ScreenToClient(&rcSep);
	CPen pen;
	pen.CreatePen(PS_SOLID, 1, pSkinMgr->m_clrProtectPaneSep.ToCOLORREF());
	CPen* pOldPen = memDC.SelectObject(&pen);
	int top = rcSep.top + rcSep.Height() / 2;
	memDC.MoveTo(rcSep.left, top);
	memDC.LineTo(rcSep.right, top);
	memDC.SelectObject(pOldPen);
	

	
	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	pWinDC->Attach(memDC.GetSafeHdc());
	_DrawShadow(pWinDC, rcClient, rcReal);
	pWinDC->Release();


	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);

	memBmp.DeleteObject();
	memDC.DeleteDC();
}

BOOL CSecurityPane::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;

}


















void CSecurityPane::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);

}
void CSecurityPane::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	if (nChar == VK_ESCAPE) {
		if (GetCapture() == this)
			ReleaseCapture();
		this->ShowWindow(SW_HIDE);
		return;
	}

	CDialogEx::OnKeyDown(nChar, nRepCnt, nFlags);
}

BOOL CSecurityPane::PreTranslateMessage(MSG* pMsg)
{
	if (WM_SYSKEYDOWN == pMsg->message && pMsg->wParam == VK_MENU) {
		return TRUE;
	}

	
	if (WM_KEYDOWN == pMsg->message || WM_CHAR == pMsg->message)
	{
		pMsg->hwnd = m_hParent;
		return FALSE;
	}
	return CDialogEx::PreTranslateMessage(pMsg);
}
INT_PTR CSecurityPane::DoModal()
{

	return CDialogEx::DoModal();
}
void CSecurityPane::OnShowWindow(BOOL bShow, UINT nStatus)
{
	CDialogEx::OnShowWindow(bShow, nStatus);

	BuildBackground();
	if (bShow) {
		if (GetCapture() != this) {
			SetCapture();
		}
	}
	else {
		if (GetCapture() == this) {
			ReleaseCapture();
		}
		m_bMouseEnter = FALSE;
	}
	
}


void CSecurityPane::OnLButtonDown(UINT nFlags, CPoint point)
{
	CPoint pKeep = point;

	CRect rect;
	GetWindowRect(&rect);
	ClientToScreen(&point);
	if (!rect.PtInRect(point)) {
		
		if (GetCapture() == this)
			ReleaseCapture();
	

		CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();
		CRect rcBtn;
		int nID;
		nID = pMFrm->HiTestMainTools(point, rcBtn);
		if (nID == m_uToolBtnID) {
			pMFrm->UnCheckToolBtn(m_uToolBtnID);
		}
		EndDialog(IDCANCEL);
		return;
	}
	CDialogEx::OnLButtonDown(nFlags, pKeep);
}
void CSecurityPane::OnLButtonUp(UINT nFlags, CPoint point)
{
	CPoint pKeep = point;

	CRect rect;
	GetWindowRect(&rect);
	ClientToScreen(&point);
	if (!rect.PtInRect(point)) {
		
		if (GetCapture() == this)
			ReleaseCapture();
		

		CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();

		if (pMFrm) {
			pMFrm->UnCheckToolBtn(m_uToolBtnID);
		}
		EndDialog(IDCANCEL);
		return;
	}
	CDialogEx::OnLButtonUp(nFlags, pKeep);
}
void CSecurityPane::OnRButtonDown(UINT nFlags, CPoint point)
{
	CRect rcWindow;
	GetWindowRect(&rcWindow);
	ClientToScreen(&point);
	if (!rcWindow.PtInRect(point))
	{
		if (GetCapture() == this)
			ReleaseCapture();
		EndDialog(IDCANCEL);
		return;
	}

	CDialogEx::OnRButtonDown(nFlags, point);
}
BOOL CSecurityPane::PtInMainTools(const CPoint& point)
{
	CPoint pt = point;
	ClientToScreen(&pt);
	CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();
	if (pMFrm) {
		CRect rcBtn;
		int uID = pMFrm->HiTestMainTools(pt, rcBtn);
		if (-1 != uID && uID != m_uToolBtnID) {
			return TRUE;
		}
	}
	return FALSE;
}
BOOL CSecurityPane::PtInBtns(const CPoint& point)
{
	UINT uIDs[3] = { IDC_STATIC_OPENPWD, IDC_STATIC_PERMPWD,IDC_STATIC_SECATTR};
	CPoint pt = point;
	ClientToScreen(&pt);
	for (int i = 0; i < sizeof(uIDs)/sizeof(UINT); i++) {
		CRect rc;
		GetDlgItem(uIDs[i])->GetWindowRect(&rc);
		if (rc.PtInRect(pt)) {
			return TRUE;
		}
	}
	return FALSE;
}

void CSecurityPane::OnMouseMove(UINT nFlags, CPoint point)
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
	if (GetCapture() != this) {
		SetCapture();
	}
	










	if (PtInBtns(point)) {
		if (GetCapture() == this) {
			ReleaseCapture();
			
			
		}
	}


















	CDialogEx::OnMouseMove(nFlags, point);
}
LRESULT CSecurityPane::OnMouseLeave(WPARAM wParam, LPARAM lParam)
{
	m_uStatus &= (~CBS_OVER);
	m_uStatus &= (~CBS_TRACKING);
	
	m_bMouseEnter = FALSE;
	return 0;
}
LRESULT CSecurityPane::OnMouseHover(WPARAM wParam, LPARAM lParam)
{
	m_uStatus |= CBS_OVER;
	

	return 0;
}
BOOL CSecurityPane::DestroyWindow()
{
	
	if (GetCapture() == this)
		ReleaseCapture();

	

	if (m_pBackGround) {
		m_pBackGround->DeleteObject();
		delete m_pBackGround;
	}
	if (m_pBmpOpenPwd) {
		m_pBmpOpenPwd->Release();
	}
	if (m_pBmpPermPwd) {
		m_pBmpPermPwd->Release();
	}
	if (m_pBmpSecAttr) {
		m_pBmpSecAttr->Release();
	}
	if (m_hBg) {
		::DeleteObject(m_hBg);
	}
	return CDialogEx::DestroyWindow();
}



void CSecurityPane::OnStnClickedStaticOpenPwd() {
	EndDialog(IDC_STATIC_OPENPWD);
}
void CSecurityPane::OnStnClickedStaticPermPwd()
{
	EndDialog(IDC_STATIC_PERMPWD);
}
void CSecurityPane::OnStnClickedStaticSecAttr()
{
	EndDialog(IDC_STATIC_SECATTR);
}