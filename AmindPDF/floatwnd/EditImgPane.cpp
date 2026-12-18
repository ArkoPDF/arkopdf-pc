#include "pch.h"
#include "EditImgPane.h"
#include "../internalSDK/iAmdEdt_Handlers.h"
#include "../editcontent/pageobj_handler.h"
#include "../MainFrm.h"
#include "annot_panes.h"
#include "../resource.h"

#include "../Amd_Language.h"
#include "../Utilities.h"
#ifndef SHARED_HANDLERS
#include "../AmindPDF.h"
#endif
#include "../rightpanel/colorpanel.h"
#include "../SkinMgr/SkinMgr.h"

#define CLR_EDITIMG_PANE_BACKGROUND	RGB(240, 240, 240)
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
CEditImgPane::CEditImgPane(CWnd* pParent)
	:CDialogEx(IDD, pParent)
{
	m_pBackGround = NULL;
	m_uStatus = 0;
	m_bMouseEnter = FALSE;
	m_hParent = pParent->GetSafeHwnd();

	m_pPageView = NULL;
	m_pImgObj = NULL;

	m_fW = 0;
	m_fH = 0;
	m_bFixeWH = FALSE;
	m_bInit = FALSE;
	m_bUpdatWH = FALSE;
}

CEditImgPane::~CEditImgPane()
{
	
}
static iAmdEdt_ObjectHandler* _GetImgObjHandler() {
	int n = theApp.GetObjHandlerCount();
	for (int i = 0; i < n; i++) {
		iAmdEdt_ObjectHandler* p = theApp.GetObjHandler(i);
		if (p && PAGEOBJ_IMAGE == p->GetObjType()) {
			return p;
		}
	}
	return NULL;
}
void CEditImgPane::DrawBackground(CDC* pCmpDC, CDC* pDC, const CRect& rcDest, int xSrc, int ySrc)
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

void CEditImgPane::BuildBackground()
{
	
	if (m_pBackGround) {
		m_pBackGround->DeleteObject();
		delete m_pBackGround;
	}

	
	m_pBackGround = new CBitmap;
	CRect rcClient;
	this->GetClientRect(&rcClient);
	CDC bkDC;
	CDC* pDC = this->GetDC();
	bkDC.CreateCompatibleDC(pDC);
	m_pBackGround->CreateCompatibleBitmap(pDC, rcClient.Width(), rcClient.Height());
	bkDC.SelectObject(m_pBackGround);
	bkDC.SetBkMode(TRANSPARENT);


	CRect rcWnd;
	this->GetWindowRect(&rcWnd);

	HDC hDC =  ::GetDC(NULL);
	CDC dcParent;
	dcParent.Attach(hDC);
	bkDC.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &dcParent, rcWnd.left, rcWnd.top, SRCCOPY);
	::ReleaseDC(NULL, hDC);
	bkDC.DeleteDC();
	this->ReleaseDC(pDC);
}

void CEditImgPane::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	
	DDX_Control(pDX, IDC_BTN_ROTAT_LEFT, m_btnRL);
	DDX_Control(pDX, IDC_BTN_ROTAT_RIGHT, m_btnRR);
	DDX_Control(pDX, IDC_BTN_EXPORT_IMG, m_btnExport);
	DDX_Control(pDX, IDC_BTN_CLIP_IMG, m_btnClip);
	DDX_Control(pDX, IDC_BTN_REPLACE_IMG, m_btnReplace);
	DDX_Control(pDX, IDC_BTN_DELETE_IMG, m_btnDel);
	DDX_Control(pDX, IDC_BTN_LIMITWH, m_btnLimitWH);

	DDX_Control(pDX, IDC_EDIT_WIDTH, m_edtW);
	DDX_Control(pDX, IDC_EDIT_HEIGHT, m_edtH);
	
	
}

BEGIN_MESSAGE_MAP(CEditImgPane, CDialogEx)
	
	ON_WM_PAINT()
	ON_WM_KEYDOWN()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_RBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_WM_ERASEBKGND()
	ON_WM_SIZE()
	ON_WM_CTLCOLOR()
	ON_MESSAGE(WM_MOUSELEAVE, OnMouseLeave)
	ON_MESSAGE(WM_MOUSEHOVER, OnMouseHover)
	
	
	
	ON_STN_CLICKED(IDC_STATIC_UNIT, &CEditImgPane::OnStnClickedStaticUnit)
	ON_BN_CLICKED(IDC_BTN_ROTAT_LEFT, &CEditImgPane::OnBnClickedBtnRL)
	ON_BN_CLICKED(IDC_BTN_ROTAT_RIGHT, &CEditImgPane::OnBnClickedBtnRR)
	ON_BN_CLICKED(IDC_BTN_EXPORT_IMG, &CEditImgPane::OnBnClickedBtnExport)
	ON_BN_CLICKED(IDC_BTN_CLIP_IMG, &CEditImgPane::OnBnClickedBtnClip)
	ON_BN_CLICKED(IDC_BTN_REPLACE_IMG, &CEditImgPane::OnBnClickedBtnRepalce)
	ON_BN_CLICKED(IDC_BTN_DELETE_IMG, &CEditImgPane::OnBnClickedBtnDel)
	ON_BN_CLICKED(IDC_BTN_LIMITWH, &CEditImgPane::OnBnClickedBtnLimitWH)
	ON_WM_SHOWWINDOW()
	ON_EN_CHANGE(IDC_EDIT_WIDTH, &CEditImgPane::OnEnChangeEditWidth)
	ON_EN_CHANGE(IDC_EDIT_HEIGHT, &CEditImgPane::OnEnChangeEditHeight)
	ON_WM_TIMER()

END_MESSAGE_MAP()
void CEditImgPane::OnCancelMode()
{
	if (GetCapture() == this) {
		ReleaseCapture();
	}
	this->ShowWindow(SW_HIDE);
}
static BOOL checkFloatType(float num) {
	
	float num_times_2 = num * 2.f;
	
	int rounded = llround(num_times_2);
	
	if (fabs(num_times_2 - rounded) < DBL_EPSILON) {
		
		if (rounded % 2 == 0) {
			return TRUE;
		}
		else {

		}
	}
	else {

	}
	return FALSE;
}
void CEditImgPane::LoadImgSize()
{
	if (m_pImgObj) {
		PDSDK_FloatRect rc;
		m_pImgObj->GetBBox(&rc);
		float w = rc.Width();
		float h = rc.Height();
		CString csW;
		BOOL bInt = checkFloatType(w);
		csW.Format(bInt ? L"%.0f" : L"%.1f", w);

		bInt = checkFloatType(h);
		CString csH;
		csH.Format(bInt ? L"%.0f" : L"%.1f", h);
		SetDlgItemText(IDC_EDIT_WIDTH, csW);
		SetDlgItemText(IDC_EDIT_HEIGHT, csH);
	}
}
BOOL CEditImgPane::OnInitDialog()
{
	theApp.EnableWindowRoundedCorners(GetSafeHwnd(), DWMWCP_ROUND_A);
	CDialogEx::OnInitDialog();

	GetDlgItem(IDC_STATIC_SEP)->ShowWindow(SW_HIDE);
	LoadImgSize();

	






















	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	pSkinMgr->LoadEditImgPaneIcons(m_lsIcons);
	CAmdEdt_ImgBtn* btns[7] = { &m_btnRL, &m_btnRR, &m_btnExport, &m_btnClip,
	&m_btnReplace, &m_btnDel, &m_btnLimitWH};
	int nBtns = sizeof(btns) / sizeof(CAmdEdt_ImgBtn*);
	ASSERT(nBtns == m_lsIcons.GetSize());
	for (int i = 0; i < nBtns; i++) {
		btns[i]->SetBgClr(pSkinMgr->m_clrEditPaneBtnBg.ToCOLORREF());
		btns[i]->SetColors(pSkinMgr->m_clrEditPaneBtnBg.ToCOLORREF(),
			pSkinMgr->m_clrEditPaneBtnBgHov.ToCOLORREF(),
			pSkinMgr->m_clrEditPaneBtnBgChecked.ToCOLORREF());
		btns[i]->SetImgs(m_lsIcons[i], NULL, NULL);
	}
	m_btnLimitWH.SetBtnCheck(m_bFixeWH);
	
	CClientDC dc(this);

	Gdiplus::Font font(CSkinMgr::Get()->m_csFontMain, 14*0.75f, FontStyleRegular, Gdiplus::UnitPoint);
	Gdiplus::Graphics g(dc.m_hDC);
	LOGFONTW lg;
	font.GetLogFontW(&g, &lg);
	m_fontEdit.CreateFontIndirectW(&lg);

	
	
	CAmdEdt_Edit* pEdits[2] = { &m_edtW, &m_edtH };
	for (int i = 0; i < 2; i++) {
		pEdits[i]->SetParentDrawnBorder();
		pEdits[i]->SetHCenterText(TRUE);
		pEdits[i]->SetFont(&m_fontEdit);
	}

	auto S = [](int v) { return CSkinMgr::ScaleWidth(v); };

	
	
	CWnd* pAct[6] = { &m_btnRL, &m_btnRR, &m_btnClip, &m_btnExport, &m_btnReplace, &m_btnDel };
	const int nActX[6] = { 12, 48, 93, 129, 165, 201 };
	for (int i = 0; i < 6; i++) {
		pAct[i]->SetWindowPos(NULL, S(nActX[i]), S(10), S(30), S(30),
			SWP_NOZORDER | SWP_NOACTIVATE);
	}
	
	m_btnDel.SetColors(pSkinMgr->m_clrEditPaneBtnBg.ToCOLORREF(),
		CSkinMgr::MixColor(pSkinMgr->m_clrEditPaneBtnBg,
			Gdiplus::Color(255, 242, 105, 105), 0.16f).ToCOLORREF(),
		pSkinMgr->m_clrEditPaneBtnBgChecked.ToCOLORREF());

	
	m_edtW.MoveWindow(S(48), S(58), S(54), S(24));
	m_edtH.MoveWindow(S(146), S(58), S(54), S(24));
	m_btnLimitWH.SetWindowPos(NULL, S(110), S(56), S(28), S(28),
		SWP_NOZORDER | SWP_NOACTIVATE);

	
	GetDlgItem(IDC_STATIC_WIDTH)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_STATIC_HEIGHT)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_STATIC_UNIT)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_STATIC_SEP)->ShowWindow(SW_HIDE);

	SetWindowPos(NULL, 0, 0, S(252), S(100), SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);


	EnableToolTips(TRUE);
	m_TipCtrl.Create(this);
	m_TipCtrl.Activate(TRUE);
	m_TipCtrl.SetTipTextColor(RGB(0, 0, 255));
	UINT arrTips[7] = { IDS_TIP_IMG_ROTATELEFT,IDS_TIP_IMG_ROTATERIGHT,
		IDS_IMG_EXPORT,IDS_IMG_CROP, IDS_IMG_REPLACE,
	IDS_IMG_DELETE,IDS_IMG_TIP_FIXEDSCALE };
	int nTips = sizeof(arrTips) / sizeof(UINT);
	for (int i = 0; i < nTips; i++) {
		CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", arrTips[i]);
		m_TipCtrl.AddTool(btns[i], csTip);
	}
	m_bInit = TRUE;
	return TRUE;
}
void CEditImgPane::SetImgSizeToPDF()
{
	if (NULL == m_pImgObj || NULL == m_pPageView) {
		return;
	}
	CString csW;
	GetDlgItemText(IDC_EDIT_WIDTH, csW);
	CString csH;
	GetDlgItemText(IDC_EDIT_HEIGHT, csH);
	if (csW.IsEmpty() || csH.IsEmpty()) {
		return;
	}
	float w = _wtof(csW);
	float h = _wtof(csH);

	iAmdEdt_ObjectHandler* p = _GetImgObjHandler();
	if (p) {
		p->SetImgSize(m_pImgObj, m_pPageView, w, h);
	}

}
void CEditImgPane::OnPaint()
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

	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	
	memDC.FillSolidRect(&rcClient, pSkinMgr->m_clrFloatPaneBg.ToCOLORREF());

	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);

	auto S = [](int v) { return CSkinMgr::ScaleWidth(v); };

	
	CSkinMgr::DrawLine(g, pSkinMgr->m_clrDlgSep, 1, S(12), S(48), S(240), S(48));
	CSkinMgr::DrawLine(g, pSkinMgr->m_clrDlgSep, 1, S(84), S(15), S(84), S(35));

	
	UINT uEdts[] = { IDC_EDIT_WIDTH, IDC_EDIT_HEIGHT };
	for (int i = 0; i < sizeof(uEdts) / sizeof(UINT); i++) {
		CRect rcW;
		GetDlgItem(uEdts[i])->GetWindowRect(&rcW);
		ScreenToClient(&rcW);
		rcW.InflateRect(2, 2);
		
		
		CSkinMgr::DrawRoundRect(g, rcW, 6, 1,
			pSkinMgr->m_clrDlgEditBorder, TRUE, pSkinMgr->m_clrDlgEditBg);
	}

	
	const CString csSize = L"Size";
	RectF rfSize((Gdiplus::REAL)S(12), (Gdiplus::REAL)S(56), (Gdiplus::REAL)S(32), (Gdiplus::REAL)S(28));
	CSkinMgr::DrawText(g, csSize, rfSize, FALSE, TRUE, TRUE,
		pSkinMgr->m_clrText129, pSkinMgr->m_csFontMain, 12 * 0.75f, FontStyleRegular);

	CString csUnit;
	GetDlgItemText(IDC_STATIC_UNIT, csUnit);
	RectF rfUnit((Gdiplus::REAL)S(206), (Gdiplus::REAL)S(56), (Gdiplus::REAL)S(18), (Gdiplus::REAL)S(28));
	CSkinMgr::DrawText(g, csUnit, rfUnit, TRUE, TRUE, TRUE,
		pSkinMgr->m_clrText129, pSkinMgr->m_csFontMain, 12 * 0.75f, FontStyleRegular);

	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);

	memBmp.DeleteObject();
	memDC.DeleteDC();
}

static HBRUSH _PaneBgBrush()
{
	static HBRUSH s_h = NULL;
	static COLORREF s_clr = CLR_INVALID;
	COLORREF clr = CSkinMgr::Get()->m_clrFloatPaneBg.ToCOLORREF();
	if (s_h == NULL || s_clr != clr) {
		if (s_h) ::DeleteObject(s_h);
		s_h = ::CreateSolidBrush(clr);
		s_clr = clr;
	}
	return s_h;
}

BOOL CEditImgPane::OnEraseBkgnd(CDC* pDC)
{
	CRect rc;
	GetClientRect(&rc);
	pDC->FillSolidRect(&rc, CSkinMgr::Get()->m_clrFloatPaneBg.ToCOLORREF());
	return TRUE;
}
HBRUSH CEditImgPane::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
{
	if (nCtlColor == CTLCOLOR_DLG) {
		pDC->SetBkColor(CSkinMgr::Get()->m_clrFloatPaneBg.ToCOLORREF());
		return _PaneBgBrush();
	}
	HBRUSH hbr = CDialogEx::OnCtlColor(pDC, pWnd, nCtlColor);
	if (nCtlColor == CTLCOLOR_EDIT) {
		return CSkinMgr::Get()->ApplyDlgField(pDC, pWnd->IsWindowEnabled());
	}
	pDC->SetTextColor(CSkinMgr::Get()->m_clrText61.ToCOLORREF());
	return (HBRUSH)::GetStockObject(NULL_BRUSH);
}
void CEditImgPane::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);

}
void CEditImgPane::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	if (nChar == VK_ESCAPE) {
		this->ShowWindow(SW_HIDE);
		return;
	}

	CDialogEx::OnKeyDown(nChar, nRepCnt, nFlags);
}

BOOL CEditImgPane::PreTranslateMessage(MSG* pMsg)
{
	if (WM_SYSKEYDOWN == pMsg->message && pMsg->wParam == VK_MENU) {
		return TRUE;
	}
	

	
	if (WM_KEYDOWN == pMsg->message)
	{
		if (pMsg->wParam == VK_DELETE) {
			this->ShowWindow(SW_HIDE);
			pMsg->hwnd = m_hParent;
			return FALSE;
		}
		
		CWnd* pEditW = GetDlgItem(IDC_EDIT_WIDTH);
		CWnd* pEditH = GetDlgItem(IDC_EDIT_HEIGHT);
		CWnd* pFocus = GetFocus();
		if (pFocus && (pFocus == pEditW || pFocus == pEditH)) {
			if (pMsg->wParam == VK_RETURN) {
				SetImgSizeToPDF();
				return TRUE;
			}
			
			if ((pMsg->wParam >= L'0' && pMsg->wParam <= L'9')
				||(pMsg->wParam >= VK_NUMPAD0 && pMsg->wParam <= VK_NUMPAD9) 
				|| pMsg->message == VK_DECIMAL
				|| pMsg->wParam == L'.' 
				|| pMsg->wParam == VK_BACK
				|| pMsg->wParam == VK_LEFT
				|| pMsg->wParam == VK_RIGHT) {
				return CDialogEx::PreTranslateMessage(pMsg);
			}
			else {
				return TRUE;
			}
		}
		else {
			this->ShowWindow(SW_HIDE);
			pMsg->hwnd = m_hParent;
			return FALSE;
		}
		
	}
	if (m_TipCtrl.GetSafeHwnd()) {
		m_TipCtrl.RelayEvent(pMsg);
	}
	return CDialogEx::PreTranslateMessage(pMsg);
}
void CEditImgPane::OnShowWindow(BOOL bShow, UINT nStatus)
{
	CDialogEx::OnShowWindow(bShow, nStatus);
	BuildBackground();
}


void CEditImgPane::OnLButtonDown(UINT nFlags, CPoint point)
{

	CDialogEx::OnLButtonDown(nFlags, point);
}
void CEditImgPane::OnLButtonUp(UINT nFlags, CPoint point)
{
	CDialogEx::OnLButtonUp(nFlags, point);
}
void CEditImgPane::OnRButtonDown(UINT nFlags, CPoint point)
{
	CDialogEx::OnRButtonDown(nFlags, point);
}

void CEditImgPane::OnMouseMove(UINT nFlags, CPoint point)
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

	CDialogEx::OnMouseMove(nFlags, point);
}
LRESULT CEditImgPane::OnMouseLeave(WPARAM wParam, LPARAM lParam)
{
	m_uStatus &= (~CBS_OVER);
	m_uStatus &= (~CBS_TRACKING);
	return 0;
}
LRESULT CEditImgPane::OnMouseHover(WPARAM wParam, LPARAM lParam)
{
	m_uStatus |= CBS_OVER;
	

	return 0;
}
BOOL CEditImgPane::DestroyWindow()
{
	if (m_pBackGround) {
		m_pBackGround->DeleteObject();
		delete m_pBackGround;
		m_pBackGround = NULL;
	}
	m_fontEdit.DeleteObject();
	if (m_TipCtrl.GetSafeHwnd()) {
		m_TipCtrl.DestroyWindow();
	}
	int n = m_lsIcons.GetSize();
	for (int i = 0; i < n; i++) {
		IPDF_DIBitmap* p = m_lsIcons.GetAt(i);
		if (p) {
			p->Release();
		}
	}
	m_lsIcons.RemoveAll();

	return CDialogEx::DestroyWindow();
}

void CEditImgPane::OnBnClickedBtnRL()
{
	CAmdEdt_ImgObjHandler* p = (CAmdEdt_ImgObjHandler*)_GetImgObjHandler();
	if (p) {
		p->OnRotateLeft(m_pPageView, m_pImgObj);

	}
}
void CEditImgPane::OnBnClickedBtnRR()
{
	CAmdEdt_ImgObjHandler* p = (CAmdEdt_ImgObjHandler*)_GetImgObjHandler();
	if (p) {
		p->OnRotateRight(m_pPageView, m_pImgObj);

	}
}
void CEditImgPane::OnBnClickedBtnExport()
{
	CAmdEdt_ImgObjHandler* p = (CAmdEdt_ImgObjHandler*)_GetImgObjHandler();
	if (p) {
		p->OnExport(m_pPageView, m_pImgObj);
	}
}
void CEditImgPane::OnBnClickedBtnClip()
{
	CAmdEdt_ImgObjHandler* p = (CAmdEdt_ImgObjHandler*)_GetImgObjHandler();
	if (p) {
		p->OnCrop(m_pPageView, m_pImgObj);
	}
}
void CEditImgPane::OnBnClickedBtnRepalce()
{
	CAmdEdt_ImgObjHandler* p = (CAmdEdt_ImgObjHandler*)_GetImgObjHandler();
	if (p) {
		p->OnReplace(m_pPageView, m_pImgObj);
	}
}
void CEditImgPane::OnBnClickedBtnDel()
{
	CAmdEdt_ImgObjHandler* p = (CAmdEdt_ImgObjHandler*)_GetImgObjHandler();
	if (p) {
		p->OnDelete(m_pPageView, m_pImgObj);
		m_pPageView = NULL;
		m_pImgObj = NULL;
		this->ShowWindow(SW_HIDE);
	}
}
void CEditImgPane::OnBnClickedBtnLimitWH()
{
	m_bFixeWH = !m_bFixeWH;
	m_btnLimitWH.SetBtnCheck(m_bFixeWH);
	CAmdEdt_ImgObjHandler* p = (CAmdEdt_ImgObjHandler*)_GetImgObjHandler();
	if (p) {
		p->SetFixedWH(m_bFixeWH);
	}
}
void CEditImgPane::OnStnClickedStaticUnit()
{

}


void CEditImgPane::UpdateImgSize() { 
	m_bUpdatWH = TRUE;
	LoadImgSize(); 
	SetTimer(3, 400, NULL);
}
void CEditImgPane::OnEnChangeEditWidth()
{
	if (!m_bInit) {
		return;
	}
	if (m_bUpdatWH) {
		return;
	}

	KillTimer(1);
	
	CString cs;
	GetDlgItemText(IDC_EDIT_WIDTH, cs);
	if (!cs.IsEmpty()) {
		float w = _wtof(cs);
		if (w == m_fW) {
			return;
		}
		m_fW = w;
		if (m_fW < 0) {
			return;
		}
		
		
		SetTimer(1, 300, NULL);
		
	}
}


void CEditImgPane::OnEnChangeEditHeight()
{
	if (!m_bInit) {
		return;
	}
	if (m_bUpdatWH) {
		return;
	}
	KillTimer(2);
	CString cs;
	GetDlgItemText(IDC_EDIT_HEIGHT, cs);
	if (!cs.IsEmpty()) {
		float h = _wtof(cs);
		if (h == m_fH) {
			return;
		}
		m_fH = h;
		if (m_fH < 0) {
			return;
		}
		SetTimer(2, 300, NULL);
	}
}


void CEditImgPane::OnTimer(UINT_PTR nIDEvent)
{
	if (nIDEvent == 1) {
		KillTimer(1);
		SetImgSizeToPDF();
	}
	else if (nIDEvent == 2) {
		KillTimer(2);
		SetImgSizeToPDF();
	}
	else if (nIDEvent == 3) {
		KillTimer(3);
		m_bUpdatWH = FALSE;
	}

	CDialogEx::OnTimer(nIDEvent);
}
