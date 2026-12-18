


#include "pch.h"
#include "arkopdf/Provider.h"
#include "AmindPDF.h"
#include "AmdEdtAccountDlg.h"
#include "afxdialogex.h"
#include "Amd_Language.h"
#include "ExternalModule/json/include/json/json.h"
#include "online/online.h"
#include "Utilities.h"
#include "AmdEdtLoginDlg.h"

#include "Utilities.h"

#include "MainFrm.h"

#include "ui_style.h"
#include "SkinMgr/SkinMgr.h"






IMPLEMENT_DYNAMIC(CAmdEdtAccountDlg, CDialogEx)

CAmdEdtAccountDlg::CAmdEdtAccountDlg(CWnd* pParent )
	: CDialogEx(IDD, pParent)
{
	m_hBgBrush = NULL;
	m_bKeyMode = FALSE;
	m_pBmpUserIcon = NULL;
	m_pBmpVIP = NULL;
	m_pBmpRefresh = NULL;
	m_pBmpRefreshHov = NULL;
	m_BmpCheck = NULL;
	m_pLogoutIcon = NULL;
	m_pLogoutIconHov = NULL;
	m_pBmpMember = NULL;
	m_bInLogoutBtn = FALSE;
	m_nVipType = -1;
	m_bInRefreshBtn = FALSE;
}

CAmdEdtAccountDlg::~CAmdEdtAccountDlg()
{
	
}

void CAmdEdtAccountDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);

	DDX_Control(pDX, IDC_BTN_UPGRADE, m_btnUpdrade);

	DDX_Control(pDX, IDC_BUTTON_INPUTKEY,m_btnInstallKey);
}


BEGIN_MESSAGE_MAP(CAmdEdtAccountDlg, CDialogEx)
	ON_WM_CTLCOLOR()
	ON_WM_DESTROY()
	ON_WM_PAINT()
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_ERASEBKGND()


	ON_BN_CLICKED(IDC_BTN_UPGRADE, &CAmdEdtAccountDlg::OnBnClickedBtnUpgrade)
	ON_BN_CLICKED(IDC_BUTTON_INPUTKEY, &CAmdEdtAccountDlg::OnBnClickedBtnInstallKey)
	ON_STN_CLICKED(IDC_STATIC_HEADER, &CAmdEdtAccountDlg::OnStnClickedAccount)
	ON_STN_CLICKED(IDC_STATIC_LOGOUT, &CAmdEdtAccountDlg::OnStnClickedLogout)
	
END_MESSAGE_MAP()




BOOL CAmdEdtAccountDlg::OnInitDialog()
{
	theApp.EnableWindowRoundedCorners(GetSafeHwnd(), DWMWCP_ROUND_A);

	CDialogEx::OnInitDialog();
	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CTypedPtrArray<CPtrArray, IPDF_DIBitmap*> ls;
	int Widths[] = { 28, 18, 18, 20, 20, 15,15,15 };
	int Heights[] = { 28, 18, 18, 18, 18, 15,15,15 };
	int nIcons = sizeof(Widths) / sizeof(int);
	pSkinMgr->LoadPDFPages(ls, IDR_PDF_ACCOUNTPANE_ICONS,
		ICON_ACCOUNT_PANE_USERICON, ICON_ACCOUNT_PANE_LOGOOUT_HOV,
		Widths, nIcons, Heights, nIcons);
	IPDF_DIBitmap** Bmps[] = { &m_pBmpUserIcon, &m_pBmpRefresh, &m_pBmpRefreshHov,&m_pBmpMember,
		&m_pBmpVIP, &m_BmpCheck, &m_pLogoutIcon,&m_pLogoutIconHov };
	int nBmps = sizeof(Bmps) / sizeof(IPDF_DIBitmap**);
	if (nBmps == nIcons && nIcons == ls.GetSize()) {
		for (int i = 0; i < nBmps; i++) {
			*Bmps[i] = ls[i];
		}
	}
	
	
	
	if (m_bKeyMode) {
		CString csTrail = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PROMPT_TRIAL_TRAIL);
	
	
		m_btnInstallKey.ShowWindow(SW_SHOW);

		m_btnInstallKey.SetColors(CLR_DLG_OK_NORMAL, CLR_DLG_OK_HOVER, CLR_DLG_OK_DISABLE);
		m_btnInstallKey.SetTextColors(CLR_DLG_OK_TEXT_NORMAL, CLR_DLG_OK_TEXT_HOVER, CLR_DLG_OK_TEXT_DISABLE);
	}
	else {
		m_btnInstallKey.ShowWindow(SW_HIDE);
	}
	
	if (m_nVipType < 0) {
		CSkinMgr::SetDlgOkCancelBtnsColor(&m_btnUpdrade, NULL);
	}
	else {
		m_btnUpdrade.SetBgClr(pSkinMgr->m_clrDlgBg);
		Color clr(255, 255, 140, 44);
		Color clrHov(255, 255, 180, 94);
		m_btnUpdrade.SetColors(clr, clrHov, clrHov);
		m_btnUpdrade.SetBorderColors(clr, clrHov, clrHov);
		Color clrText = pSkinMgr->m_clrWhiter;
		m_btnUpdrade.SetTextColors(clrText, clrText, clrText);
	}
	
	
	UINT uStcs[] = { IDC_STATIC_PHOTO, IDC_STATIC_ACCOUNT,IDC_STATIC_TITLE,IDC_STATIC_VIPTYPE,IDC_STATIC_CONTENT_TITLE,
	IDC_STATIC_CON1,IDC_STATIC_CON2,IDC_STATIC_CON3,IDC_STATIC_CON4,IDC_STATIC_CON5,
	IDC_STATIC_LOGOUT,IDC_STATIC_CONTENT_BOUND,IDC_STATIC_CONTENT };
	for (int i = 0; i < sizeof(uStcs) / sizeof(UINT); i++) {
		GetDlgItem(uStcs[i])->ShowWindow(SW_HIDE);
	}

	if (GetCapture() != this) {
		SetCapture();
	}

	BOOL bHideUpgradeBtn = m_nVipType == 0;
	if (m_nVipType >= 1 && m_nVipType <= 7) {
		int n = theApp.GetRemainDays();
		bHideUpgradeBtn = (n > 7);
		if (!bHideUpgradeBtn) {
			CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_RENEW_SUBSCRIPTION);
			m_btnUpdrade.SetWindowText(cs);
		}
	}
	if (bHideUpgradeBtn) {
		m_btnUpdrade.ShowWindow(SW_HIDE);
		CRect rc;
		m_btnUpdrade.GetWindowRect(&rc);

		CRect rcLogout;
		GetDlgItem(IDC_STATIC_LOGOUT)->GetWindowRect(&rcLogout);
		ScreenToClient(&rcLogout);
		rcLogout.OffsetRect(0, -rc.Height());
		GetDlgItem(IDC_STATIC_LOGOUT)->MoveWindow(rcLogout);
		UINT uIDs[] = { IDC_STATIC_CONTENT_BOUND,IDC_STATIC_CONTENT };
		for (int i = 0; i < sizeof(uIDs) / sizeof(uIDs); i++) {
			CRect rcStc;
			GetDlgItem(uIDs[i])->GetWindowRect(&rcStc);
			ScreenToClient(&rcStc);
			rcStc.bottom -= rc.Height();
			GetDlgItem(uIDs[i])->MoveWindow(rcStc);
		}

		CRect rcDlg;
		GetWindowRect(&rcDlg);
		rcDlg.bottom = rcDlg.top + rcDlg.Height() - rc.Height();
		MoveWindow(rcDlg);
	}
	
	if (!m_rcAccountShow.IsRectEmpty()) {
		CRect rcThis;
		GetWindowRect(rcThis);
		int xOffset = (m_rcAccountShow.left + m_rcAccountShow.Width() / 2) - (rcThis.left + rcThis.Width() / 2);
		rcThis.OffsetRect(xOffset, 0);

		CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();
		if (pMFrm) {
			CRect rcMFrm;
			pMFrm->GetWindowRect(&rcMFrm);
			if (rcThis.right >= rcMFrm.right) {
				int x = rcMFrm.right - rcThis.right - 8;
				rcThis.OffsetRect(x, 0);
			}
		}
		MoveWindow(rcThis);
	}
	return TRUE;  
				  
}
LRESULT CAmdEdtAccountDlg::DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	LRESULT lrst = CDialog::DefWindowProc(message, wParam, lParam);
	if (!::IsWindow(m_hWnd))
		return lrst;

	if (message == WM_MOVE
		|| message == WM_PAINT
		|| message == WM_NCPAINT
		|| message == WM_NCACTIVATE
		|| message == WM_NOTIFY) {
		CDC* pWinDC = GetWindowDC();
		if (pWinDC)
			g_DrawDlgBorder(this, pWinDC);
		ReleaseDC(pWinDC);
	}
	return lrst;
}

BOOL CAmdEdtAccountDlg::PreTranslateMessage(MSG* pMsg)
{
	














	return CDialogEx::PreTranslateMessage(pMsg);
}

static void _DrawShadingArea(Gdiplus::Graphics& g, CRect rcArea, int radio, 
	BOOL bBorderOnly, int pen_width, Color clrStart, Color clrEnd)
{
	
	int r = radio;
	Gdiplus::RectF rcShadow;
	rcShadow.X = rcArea.left;
	rcShadow.Y = rcArea.top;
	rcShadow.Width = rcArea.Width();
	rcShadow.Height = rcArea.Height();
	Gdiplus::GraphicsPath pathShadow;
	pathShadow.AddArc((INT)rcShadow.X, (INT)rcShadow.Y, (INT)r, (INT)r, (REAL)180.f, (REAL)90.f);
	pathShadow.AddArc((INT)(rcShadow.X + rcShadow.Width - r), (INT)(rcShadow.Y), r, r, 270, 90); 
	pathShadow.AddArc((INT)(rcShadow.X + rcShadow.Width - r), (INT)(rcShadow.Y + rcShadow.Height - r), r, r, 0, 90); 
	pathShadow.AddArc((INT)rcShadow.X, (INT)(rcShadow.Y + rcShadow.Height - r), r, r, 90, 90); 
	pathShadow.CloseFigure(); 

	Gdiplus::Rect rcSh((REAL)rcShadow.X, (REAL)rcShadow.Y, (REAL)rcShadow.Width, (REAL)rcShadow.Height);
	Gdiplus::LinearGradientBrush brushShadow(rcSh, clrStart, clrEnd,
		LinearGradientModeVertical
	);
	if (bBorderOnly) {
		Pen pen(&brushShadow, (REAL)pen_width);
		g.DrawPath(&pen, &pathShadow);
	}
	else {
		g.FillPath(&brushShadow, &pathShadow); 
	}
	
}
void CAmdEdtAccountDlg::DrawBeniItem(Gdiplus::Graphics& g, IPDF_WindowsDevice* pWinDC, UINT uID, int top,
	CString csReplaceText, float font_size, Color clrText, 
	IPDF_DIBitmap* pIcon, BOOL bDrawCircle, int& bottom) 
{
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CRect rcT;
	GetDlgItem(uID)->GetWindowRect(&rcT);
	ScreenToClient(&rcT);
	int d = top - rcT.top;
	rcT.OffsetRect(0, d);

	CString cs = csReplaceText;
	if (cs.IsEmpty()) {
		GetDlgItemText(uID, cs);
	}
	int left = rcT.left;
	if (bDrawCircle) {
		wchar_t u = 0x2022;
		CString csDot;
		csDot += u;
		cs = csDot + L" " + cs;
	}
	else if(pIcon){
		int t = rcT.top + (rcT.Height() - pIcon->GetHeight()) / 2;
		pWinDC->SetDIBits(pIcon, left, t);
		left += pIcon->GetWidth() + 4;
	}
	
	int w = 0; int h = 0;
	CSkinMgr::MeasureText2(g, cs, pSkinMgr->m_csFontMain, font_size, FontStyleRegular, rcT.Width(), w, h);
	if (h > rcT.Height()) {
		rcT.bottom = rcT.top + h;
	}
	RectF rf; rf.X = left; rf.Width = rcT.Width(); rf.Y = rcT.top; rf.Height = rcT.Height();
	CSkinMgr::DrawText(g, cs, rf, FALSE, TRUE, FALSE,
		clrText, pSkinMgr->m_csFontMain, font_size, FontStyleRegular);

	
	bottom = rcT.bottom;
}
BOOL CAmdEdtAccountDlg::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;
}
void CAmdEdtAccountDlg::OnPaint()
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
	
	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CSkinMgr::FilleRect(g, rcClient, pSkinMgr->m_clrDlgBg);

	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	pWinDC->Attach(memDC.GetSafeHdc());
	
	
	
	{
		
		CRect rcIcon;
		GetDlgItem(IDC_STATIC_PHOTO)->GetWindowRect(&rcIcon);
		ScreenToClient(&rcIcon);
		if (m_pBmpUserIcon) {
			int left = rcIcon.left + (rcIcon.Width() - m_pBmpUserIcon->GetWidth()) / 2;
			int top = rcIcon.top + (rcIcon.Height() - m_pBmpUserIcon->GetHeight()) / 2;
			pWinDC->SetDIBits(m_pBmpUserIcon, left, top);
		}
		
		CRect rcAccount;
		GetDlgItem(IDC_STATIC_ACCOUNT)->GetWindowRect(&rcAccount);
		ScreenToClient(&rcAccount);
		int w = 0; int h = 0;
		float font_size = 12 * 0.75f;
		CSkinMgr::MeasureText(g, m_csAccount, pSkinMgr->m_csFontMain, font_size, FontStyleRegular, w, h);
		RectF rf; rf.X = rcAccount.left; rf.Width = w; rf.Y = rcAccount.top; rf.Height = rcAccount.Height();
		CSkinMgr::DrawText(g, m_csAccount, rf, FALSE, TRUE, FALSE,
			pSkinMgr->m_clrText61, pSkinMgr->m_csFontMain, font_size, FontStyleRegular);
		m_rcAccount = rcAccount;
		m_rcAccount.right = m_rcAccount.left + w;

		
		int space = 8;
		int left = rcAccount.left + w + space;
		IPDF_DIBitmap* pBmp = m_bInRefreshBtn ? m_pBmpRefreshHov : m_pBmpRefresh;
		if (pBmp) {
			int top = rcAccount.top + (rcAccount.Height() - pBmp->GetHeight()) / 2;
			pWinDC->SetDIBits(pBmp, left, top);
			m_rcRefresh = CRect(left, top, left + pBmp->GetWidth(), top + pBmp->GetHeight());
		}
	}
	
	
	{
		CRect rcArea;
		GetDlgItem(IDC_STATIC_CONTENT_BOUND)->GetWindowRect(&rcArea);
		ScreenToClient(&rcArea);
		BOOL bVip = m_nVipType >= 0;
		_DrawShadingArea(g, rcArea, 8, FALSE, 0, 
			bVip ? Color(255, 255, 243, 235) : Color(255, 235, 236, 255), bVip ? Color(255*0.5f, 255, 248, 246) : Color(255 * 0.5f, 247, 246, 255));

		CRect rcCon;
		GetDlgItem(IDC_STATIC_CONTENT)->GetWindowRect(&rcCon);
		ScreenToClient(&rcCon);
		CSkinMgr::DrawRoundRect(g, rcCon, 8, 1, Color(205, 251, 251, 251), TRUE, Color(205, 251, 251, 251));
		_DrawShadingArea(g, rcCon, 8, TRUE, 1, bVip ? Color(255, 255, 237, 226) : Color(255, 235, 236, 255), 
			bVip ? Color(255, 255, 251, 250) : Color(255 * 0.5f, 247, 246, 255));
		
		
	}
	
	
	{
		CRect rcMem;
		GetDlgItem(IDC_STATIC_TITLE)->GetWindowRect(&rcMem);
		ScreenToClient(&rcMem);
		IPDF_DIBitmap* pBmp = (m_nVipType < 0) ?m_pBmpMember : m_pBmpVIP;
		int nSpace = 8;
		int left = rcMem.left;
		if (pBmp) {
			int top = rcMem.top + (rcMem.Height() - pBmp->GetHeight()) / 2;
			pWinDC->SetDIBits(pBmp, left, top);
			left += pBmp->GetWidth() + nSpace;
		}
		CString cs;
		GetDlgItemText(IDC_STATIC_TITLE, cs);
		float font_size = 14 * 0.75f;
		RectF rf; rf.X = left; rf.Width = rcMem.Width(); rf.Y = rcMem.top; rf.Height = rcMem.Height();
		CSkinMgr::DrawText(g, cs, rf, FALSE, TRUE, TRUE,
			Color(255, 133, 133, 166), pSkinMgr->m_csFontMain, font_size, FontStyleBold);

		
		
		cs = L"";
		if (m_nVipType == -1) {
			cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_MEMBER_TRAIL);
		}else if (m_nVipType == 8) {
			cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_MEMBER_TRAIL_WEEK);
		}
		else if (m_nVipType == 1) {
			cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_MEMBER_MONTHLY);
		}
		else if (m_nVipType == 3) {
			cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_MEMBER_YEARLY);
		}
		else if (m_nVipType == 0) {
			GetDlgItemText(IDC_STATIC_VIPTYPE, cs);
		}
		else if (m_nVipType == 9) {
			cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_MEMBER_ENTERPRISE);
		}
		else {
			cs = m_csExpireDate;
		}

		CRect rcType;
		GetDlgItem(IDC_STATIC_VIPTYPE)->GetWindowRect(&rcType);
		ScreenToClient(&rcType);
		font_size = 12 * 0.75f;
		rf.X = rcType.left; rf.Width = rcType.Width(); rf.Y = rcType.top; rf.Height = rcType.Height();
		CSkinMgr::DrawText(g, cs, rf, FALSE, TRUE, TRUE,
			Color(255, 238, 135, 51), pSkinMgr->m_csFontMain, font_size, FontStyleRegular, TRUE);
	}
	
	{
		




		CRect rcT;
		GetDlgItem(IDC_STATIC_CONTENT_TITLE)->GetWindowRect(&rcT);
		ScreenToClient(&rcT);
		int top = rcT.top;
		int nSpace = 2;
		float font_size = 12*0.75f;

		UINT uStcs[] = {IDC_STATIC_CONTENT_TITLE,IDC_STATIC_CON1,IDC_STATIC_CON2,IDC_STATIC_CON3,IDC_STATIC_CON4,IDC_STATIC_CON5};
		for (int i = 0; i < sizeof(uStcs) / sizeof(UINT); i++) {
			int bottom = top;
			IPDF_DIBitmap* p = (i > 0 && m_nVipType > -1) ? m_BmpCheck : NULL;
			CString csReplace = L"";
			if (i == 0 && m_nVipType > -1) {
				csReplace = m_csTitleDesc;
			}
			DrawBeniItem(g, pWinDC, uStcs[i], top, csReplace, font_size, Color(255, 86, 86, 107), p, (!p && i>0), bottom);
			top = bottom + nSpace;
		}
		
	}
	
	{
		
		CRect rcOut;
		GetDlgItem(IDC_STATIC_LOGOUT)->GetWindowRect(&rcOut);
		ScreenToClient(&rcOut);
		int nSpace = 4;
		int left = rcOut.left;
		IPDF_DIBitmap* pBmp = m_bInLogoutBtn ? m_pLogoutIconHov : m_pLogoutIcon;
		if(pBmp) {
			int t = rcOut.top + (rcOut.Height() - pBmp->GetHeight()) / 2;
			pWinDC->SetDIBits(pBmp, left, t);
			left += pBmp->GetWidth() + nSpace;
		}
		CString cs;
		GetDlgItemText(IDC_STATIC_LOGOUT, cs);
		int w = 0; int h = 0;
		float font_size = 12 * 0.75f;
		CSkinMgr::MeasureText(g, cs, pSkinMgr->m_csFontMain, font_size, FontStyleRegular, w, h);

		RectF rf; rf.X = left; rf.Width = rcOut.Width(); rf.Y = rcOut.top; rf.Height = rcOut.Height();
		Color clr = m_bInLogoutBtn ? pSkinMgr->m_clrDlgEditBorderHov : pSkinMgr->m_clrText61_2;
		CSkinMgr::DrawText(g, cs, rf, FALSE, TRUE, TRUE,
			clr , pSkinMgr->m_csFontMain, font_size, FontStyleRegular);
		m_rcLogout = rcOut;
		m_rcLogout.right = left + w + 2;
	}

	

	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);

	pWinDC->Release();
	memBmp.DeleteObject();
	memDC.DeleteDC();
}

void CAmdEdtAccountDlg::OnDestroy()
{
	if (m_pBmpVIP) {
		m_pBmpVIP->Release();
		m_pBmpVIP = NULL;
	}
	if (m_pBmpUserIcon) {
		m_pBmpUserIcon->Release();
		m_pBmpUserIcon = NULL;
	}
	if (m_pBmpRefresh) {
		m_pBmpRefresh->Release();
		m_pBmpRefresh = NULL;
	}
	if (m_pBmpRefreshHov) {
		m_pBmpRefreshHov->Release();
		m_pBmpRefreshHov = NULL;
	}
	if (m_BmpCheck) {
		m_BmpCheck->Release();
		m_BmpCheck = NULL;
	}
	if (m_pLogoutIcon) {
		m_pLogoutIcon->Release();
		m_pLogoutIcon = NULL;
	}
	if (m_pLogoutIconHov) {
		m_pLogoutIconHov->Release();
		m_pLogoutIconHov = NULL;
	}
	if (m_pBmpMember) {
		m_pBmpMember->Release();
		m_pBmpMember = NULL;
	}
	
	if (GetCapture() == this) {
		ReleaseCapture();
	}
	if (m_hBgBrush) {
		::DeleteObject(m_hBgBrush);
	}
	CDialogEx::OnDestroy();
}
HBRUSH CAmdEdtAccountDlg::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
{
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CRect rcClient;
	pWnd->GetClientRect(rcClient);
	if (nCtlColor == CTLCOLOR_STATIC) {
		pDC->FillSolidRect(rcClient, pSkinMgr->m_clrDlgBg.ToCOLORREF());
	}
	else if (nCtlColor == CTLCOLOR_EDIT) {
		pDC->SetTextColor(pSkinMgr->m_clrText91.ToCOLORREF());
		return CSkinMgr::Get()->ApplyDlgField(pDC, pWnd->IsWindowEnabled());

	}
	if (NULL == m_hBgBrush) {
		m_hBgBrush = ::CreateSolidBrush(pSkinMgr->m_clrDlgBg.ToCOLORREF());
	}
	return m_hBgBrush;
}
void CAmdEdtAccountDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	
	if (GetCapture() != this) {
		SetCapture();
	}
	CRect rc;
	GetDlgItem(IDC_BTN_UPGRADE)->GetWindowRect(&rc);
	ScreenToClient(&rc);
	if (rc.PtInRect(point)) {
		ReleaseCapture();
	}
	BOOL bRef = m_bInRefreshBtn;
	m_bInRefreshBtn = m_rcRefresh.PtInRect(point);
	if (bRef != m_bInRefreshBtn) {
		InvalidateRect(m_rcRefresh);
	}
	BOOL bLog = m_bInLogoutBtn;
	m_bInLogoutBtn = m_rcLogout.PtInRect(point);
	if (bLog != m_bInLogoutBtn) {
		InvalidateRect(m_rcLogout);
	}
	BOOL bInAccount = m_rcAccount.PtInRect(point);
	if (m_bInLogoutBtn || m_bInRefreshBtn || bInAccount) {
		::SetCursor(::LoadCursor(NULL, IDC_HAND));
	}
	else {
		::SetCursor(::LoadCursor(NULL, IDC_ARROW));
	}
	CDialogEx::OnMouseMove(nFlags, point);
}
void CAmdEdtAccountDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
	m_ptLBtnDown = point;
	CRect rect;
	GetWindowRect(&rect);
	ClientToScreen(&point);
	if (!rect.PtInRect(point)) {
		
		if (GetCapture() == this)
			ReleaseCapture();
		EndDialog(IDCANCEL);
		return;
	}
	CDialogEx::OnLButtonDown(nFlags, m_ptLBtnDown);
}
void CAmdEdtAccountDlg::OnLButtonUp(UINT nFlags, CPoint point)
{
	if (m_rcAccount.PtInRect(point) && m_rcAccount.PtInRect(m_ptLBtnDown)) {
		OnStnClickedAccount();
	}else if (m_rcRefresh.PtInRect(point) && m_rcRefresh.PtInRect(m_ptLBtnDown)) {
		
	}else if (m_rcLogout.PtInRect(point) && m_rcLogout.PtInRect(m_ptLBtnDown)) {
		OnStnClickedLogout();
	}
}
void CAmdEdtAccountDlg::OnStnClickedAccount()
{
	if (m_bKeyMode) {
		return;
	}

	EndDialog(IDOK);
	CString csUrl = CAmdEdt_LanguageMgr::BuildSiteUrl(_T("/account"));
	


	ShellExecuteW(NULL, L"open", csUrl, NULL, NULL, SW_SHOW);
}
void CAmdEdtAccountDlg::OnBnClickedBtnUpgrade()
{
	EndDialog(IDOK);
	theApp.DoBuyNow();
}

void CAmdEdtAccountDlg::OnBnClickedBtnInstallKey()
{
	EndDialog(IDCANCEL);

	CMainFrame* pFrm = (CMainFrame*)AfxGetMainWnd();
	pFrm->ShowInstallKeyDlg();
	
}
void CAmdEdtAccountDlg::OnStnClickedLogout()
{
	theApp.Logout();
	CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();
	if (pMFrm) {
		pMFrm->OnAfterLogout();
	}
	EndDialog(IDOK);
}



IMPLEMENT_DYNAMIC(CAmdEdtVIPAccountDlg, CDialogEx)

CAmdEdtVIPAccountDlg::CAmdEdtVIPAccountDlg(CWnd* pParent )
	: CDialogEx(IDD, pParent)
{
	m_pUserIcon = NULL;
	m_pArrowBmp = NULL;
	m_pBg = NULL;
	m_pLogoutIcon = NULL;

	m_pChangePwdIcon = NULL;
	m_pVIPIcon = NULL;
	m_pLoadindWnd = NULL;
	m_bKeyMode = FALSE;
}

CAmdEdtVIPAccountDlg::~CAmdEdtVIPAccountDlg()
{

}

void CAmdEdtVIPAccountDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_STATIC_HEADER, m_stcTitle);
	DDX_Control(pDX, IDC_STATIC_CHANGPWD, m_stcChangePwd);
	DDX_Control(pDX, IDC_STATIC_LOGOUT, m_stcLogout);
	DDX_Control(pDX, IDC_STATIC_PURCHASING, m_stcBuy);
}


BEGIN_MESSAGE_MAP(CAmdEdtVIPAccountDlg, CDialogEx)
	ON_WM_CTLCOLOR()
	ON_WM_DESTROY()
	ON_WM_PAINT()
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONDOWN()
	ON_STN_CLICKED(IDC_STATIC_PURCHASING, &CAmdEdtVIPAccountDlg::OnStnClickedBuy)
	ON_STN_CLICKED(IDC_STATIC_CHANGPWD, &CAmdEdtVIPAccountDlg::OnStnClickedChangePwd)
	ON_STN_CLICKED(IDC_STATIC_LOGOUT, &CAmdEdtVIPAccountDlg::OnStnClickedLogout)
END_MESSAGE_MAP()




static CString _GetVipTypeString(int nVipType) {
	UINT uID = 0;
	if (nVipType == -1) {
		uID = IDS_MEMBER_TRAIL;
	}
	else if (nVipType == 0) {
		uID = IDS_MEMBER_LIFETIME;
	}else if(nVipType == 1)
	{
		uID = IDS_MEMBER_MONTHLY;
	}
	else if (nVipType == 2)
	{
		uID = IDS_MEMBER_QUARTERLY;
	}
	else if (nVipType == 3)
	{
		uID = IDS_MEMBER_YEARLY;
	}
	else if (nVipType == 4)
	{
		uID = IDS_MEMBER_HALFYEAR;
	}
	else if (nVipType == 5) {
		uID = IDS_MEMBER_TWOYEARS;
	}
	else if (nVipType == 6) {
		uID = IDS_MEMBER_THREEYEARS;
	}
	else if (nVipType == 7) {
		uID = IDS_MEMBER_FIVEYEARS;
	}
	else if (nVipType == 9) {
		uID = IDS_MEMBER_ENTERPRISE;
	}
	return CAmdEdt_LanguageMgr::LoadString("AmindPDF", uID);
}

BOOL CAmdEdtVIPAccountDlg::OnInitDialog()
{
	
	CDialogEx::OnInitDialog();
	theApp.EnableWindowRoundedCorners(GetSafeHwnd(), DWMWCP_ROUND_A);

	if (!m_rcAccountShow.IsRectEmpty()) {
		CRect rcThis;
		GetWindowRect(rcThis);
		int xOffset = (m_rcAccountShow.left + m_rcAccountShow.Width() / 2) - (rcThis.left + rcThis.Width() / 2);
		rcThis.OffsetRect(xOffset, 0);

		CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();
		if (pMFrm) {
			CRect rcMFrm;
			pMFrm->GetWindowRect(&rcMFrm);
			if (rcThis.right >= rcMFrm.right) {
				int x = rcMFrm.right - rcThis.right - 8;
				rcThis.OffsetRect(x, 0);
			}
		}
		MoveWindow(rcThis);
	}


	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));
	if (m_bKeyMode) {
		m_stcChangePwd.ShowWindow(SW_HIDE);
		CRect rcPwd;
		m_stcChangePwd.GetWindowRect(&rcPwd);
		ScreenToClient(&rcPwd);
		CRect rcLogout;
		m_stcLogout.GetWindowRect(&rcLogout);
		ScreenToClient(&rcLogout);
		CRect rcClient;
		GetClientRect(&rcClient);
		int dy = rcPwd.top - rcLogout.top;
		rcLogout.OffsetRect(0, dy);
		m_stcLogout.MoveWindow(&rcLogout);
		rcClient.bottom += dy;
		ClientToScreen(&rcClient);
		MoveWindow(rcClient);
	}
	m_fontTitle.CreateFont(28, 0, 0, 0, FW_BOLD, FALSE, FALSE, 0,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, FONT_MAIN_USED);
	m_fontBen.CreateFont(22, 0, 0, 0, FW_NORMAL, FALSE, FALSE, 0,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, FONT_MAIN_USED);
	m_fontBens.CreateFont(20, 0, 0, 0, FW_NORMAL, FALSE, FALSE, 0,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, FONT_MAIN_USED);

	theApp.GetCurLoginUser(m_csAccount);
	CString csExpDate = theApp.GetExpiredDate();
	int nPos = csExpDate.ReverseFind(L' ');
	if (nPos >0) {
		csExpDate = csExpDate.Left(nPos);
	}
	CString csExp;
	GetDlgItemText(IDC_STATIC_VIPDATE, csExp);
	csExp += csExpDate;
	SetDlgItemText(IDC_STATIC_VIPDATE, csExp);
	int vip = theApp.GetLicenseType();
	if (vip == 0) {
		GetDlgItem(IDC_STATIC_PURCHASING)->ShowWindow(SW_HIDE);
	}
	CString csVip = _GetVipTypeString(vip);
	
	
	
	csVip.MakeUpper();
	SetDlgItemText(IDC_STATIC_VIPTYPE, csVip);

	







	
	m_stcTitle.SetColors(CSkinMgr::Get()->m_clrDlgBg.ToCOLORREF(), CSkinMgr::Get()->m_clrDlgBtnHov.ToCOLORREF(), CSkinMgr::Get()->m_clrDlgBtnHov.ToCOLORREF());
	CString csUser, csPwd, csToken;
	BOOL bKey = FALSE;
	BOOL bWeixin = FALSE;
	BOOL bExistUser = theApp.GetStoreUserInfo(bKey, bWeixin, csUser, csPwd, csToken);

	CString csAccount = m_csAccount;
	if (bKey) {
		if (m_pArrowBmp) {
			m_pArrowBmp->Release();
			m_pArrowBmp = NULL;
		}
		int nPos = m_csAccount.Find(L'-');
		int nPos2 = m_csAccount.Find(L'-', nPos + 1);
		int nPos3 = m_csAccount.Find(L'-', nPos2 + 1);
		for (int i = nPos2 + 1; i < nPos3; i++) {
			csAccount.SetAt(i, L'*');
		}
	}
	

	m_stcChangePwd.SetColors(CSkinMgr::Get()->m_clrDlgBg.ToCOLORREF(), CSkinMgr::Get()->m_clrDlgBtnHov.ToCOLORREF(), CSkinMgr::Get()->m_clrDlgBtnHov.ToCOLORREF());
	m_stcChangePwd.SetTextColors(CSkinMgr::Get()->m_clrText36.ToCOLORREF(), CSkinMgr::Get()->m_clrText36.ToCOLORREF(), CSkinMgr::Get()->m_clrText36.ToCOLORREF());
	m_stcChangePwd.SetTextAlign(DT_LEFT | DT_VCENTER);
	m_stcChangePwd.SetTextFont(&m_fontBens);



	m_stcChangePwd.SetBmpIcon(m_pChangePwdIcon);

	m_stcLogout.SetColors(CSkinMgr::Get()->m_clrDlgBg.ToCOLORREF(), CSkinMgr::Get()->m_clrDlgBtnHov.ToCOLORREF(), CSkinMgr::Get()->m_clrDlgBtnHov.ToCOLORREF());
	m_stcLogout.SetTextColors(RGB(236, 97, 10), RGB(236, 97, 10), RGB(236, 97, 10));
	m_stcLogout.SetTextAlign(DT_LEFT | DT_VCENTER);
	m_stcLogout.SetTextFont(&m_fontBens);



	m_stcLogout.SetBmpIcon(m_pLogoutIcon);




	m_stcBuy.SetTextColors(CSkinMgr::Get()->m_clrText36.ToCOLORREF(), CSkinMgr::Get()->m_clrText36.ToCOLORREF(), CSkinMgr::Get()->m_clrText36.ToCOLORREF());
	m_stcBuy.SetTextAlign(DT_CENTER | DT_VCENTER);
	m_stcBuy.SetTextFont(&m_fontBen);
	
	


	CRect rcBg;
	GetDlgItem(IDC_STATIC_CONTENT)->GetWindowRect(&rcBg);
	ScreenToClient(&rcBg);

	



	

	

	GetDlgItem(IDC_STATIC_CONTENT)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_STATIC_MEMBERTITLE)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_STATIC_DESC)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_STATIC_VIPTYPE)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_STATIC_VIPDATE)->ShowWindow(SW_HIDE);

	if (GetCapture() != this) {
		SetCapture();
	}
	return TRUE;  
				  
}

LRESULT CAmdEdtVIPAccountDlg::DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	LRESULT lrst = CDialog::DefWindowProc(message, wParam, lParam);
	if (!::IsWindow(m_hWnd))
		return lrst;

	if (message == WM_MOVE
		|| message == WM_PAINT
		|| message == WM_NCPAINT
		|| message == WM_NCACTIVATE
		|| message == WM_NOTIFY) {
		CDC* pWinDC = GetWindowDC();
		if (pWinDC)
			g_DrawDlgBorder(this, pWinDC);
		ReleaseDC(pWinDC);
	}
	return lrst;
}

BOOL CAmdEdtVIPAccountDlg::PreTranslateMessage(MSG* pMsg)
{
	














	return CDialogEx::PreTranslateMessage(pMsg);
}

void CAmdEdtVIPAccountDlg::OnPaint()
{
	CPaintDC dc(this);
	CRect rcClient;
	this->GetClientRect(rcClient);
	CRect rcReal = rcClient;


	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(&dc, rcClient.Width(), rcClient.Height());
	CBitmap* pOldBmp = memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);



	memDC.FillSolidRect(&rcReal, CSkinMgr::Get()->m_clrDlgBg.ToCOLORREF());

	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	pWinDC->Attach(memDC.GetSafeHdc());
	
	CRect rcBg;
	GetDlgItem(IDC_STATIC_CONTENT)->GetWindowRect(&rcBg);
	CRgn clip_rgn;
	clip_rgn.CreateRoundRectRgn(rcBg.left, rcBg.top, rcBg.right, rcBg.bottom, 6, 6);
	
	ScreenToClient(&rcBg);
	
	if (m_pBg) {
		pWinDC->SetDIBits(m_pBg, rcBg.left, rcBg.top);
	}
	
	if (m_pBg) {
		pWinDC->SetDIBits(m_pBg, rcBg.left, rcBg.top);
	}
	UINT uIDs[] = { IDC_STATIC_MEMBERTITLE, IDC_STATIC_DESC,IDC_STATIC_VIPTYPE, IDC_STATIC_VIPDATE };
	for (int i = 0; i < sizeof(uIDs) / sizeof(UINT); i++) {
		CRect rcItem;
		GetDlgItem(uIDs[i])->GetWindowRect(&rcItem);
		ScreenToClient(&rcItem);

		int left = rcItem.left;
		
		if (uIDs[i] == IDC_STATIC_VIPTYPE) {
			
		}
		CString csLabel;
		GetDlgItemText(uIDs[i], csLabel);
		CFont* pFont = NULL;
		int nAlign = DT_LEFT;
		COLORREF clrText = RGB(0, 0, 0);
		if (uIDs[i] == IDC_STATIC_MEMBERTITLE) {
			pFont = &m_fontTitle;
			clrText = RGB(250, 232, 149);
		}
		else if (uIDs[i] == IDC_STATIC_DESC) {
			pFont = &m_fontBen;
			clrText = RGB(255, 255, 255);
		}
		else if (uIDs[i] == IDC_STATIC_VIPTYPE) {
			pFont = &m_fontTitle;
			clrText = RGB(250, 232, 149);
			nAlign = DT_RIGHT;
		}
		else if (uIDs[i] == IDC_STATIC_VIPDATE) {
			pFont = &m_fontBen;
			clrText = RGB(223, 223, 223);
			nAlign = DT_RIGHT;
		}
		CFont* pOldFont = memDC.SelectObject(pFont);
		memDC.SetTextColor(clrText);
		CRect rcCalc;
		memDC.DrawText(csLabel, &rcCalc, DT_CALCRECT);
		CRect rcText = rcItem;
		rcText.left = left;
		memDC.DrawText(csLabel, &rcText, nAlign | DT_WORDBREAK | DT_VCENTER);
		if (uIDs[i] == IDC_STATIC_VIPTYPE) {
			if (m_pVIPIcon) {
				int r = rcItem.right - rcCalc.Width() - 12;
				int l = r - m_pVIPIcon->GetWidth();
				
				int t = rcItem.top - (m_pVIPIcon->GetHeight() - rcCalc.Height()) / 2;
				pWinDC->SetDIBits(m_pVIPIcon, l, t);
			}
		}
		memDC.SelectObject(pOldFont);
	}



	pWinDC->Release();
	memDC.SelectClipRgn(NULL);

	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	if (pOldBmp) {
		memDC.SelectObject(pOldBmp);
	}
	memBmp.DeleteObject();
	memDC.DeleteDC();
}

void CAmdEdtVIPAccountDlg::OnDestroy()
{
	if (m_pArrowBmp) {
		m_pArrowBmp->Release();
		m_pArrowBmp = NULL;
	}
	if (m_pUserIcon) {
		m_pUserIcon->Release();
		m_pUserIcon = NULL;
	}
	if (m_pBg) {
		m_pBg->Release();
		m_pBg = NULL;
	}
	
	if (m_pLogoutIcon) {
		m_pLogoutIcon->Release();
		m_pLogoutIcon = NULL;
	}
	if (m_pChangePwdIcon) {
		m_pChangePwdIcon->Release();
		m_pChangePwdIcon = NULL;
	}
	m_fontTitle.DeleteObject();
	m_fontBen.DeleteObject();
	m_fontBens.DeleteObject();
	
	if (GetCapture() == this) {
		ReleaseCapture();
	}
	if (m_pLoadindWnd) {
		m_pLoadindWnd->DestroyWindow();
		delete m_pLoadindWnd;
		m_pLoadindWnd = NULL;
	}
	CDialogEx::OnDestroy();
}
HBRUSH CAmdEdtVIPAccountDlg::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);
	UINT uID = pWnd->GetDlgCtrlID();
	CRect rcClient;
	pWnd->GetClientRect(rcClient);
	if (nCtlColor == CTLCOLOR_STATIC) {

		if (uID == IDC_STATIC_VIPTYPE) {
			pDC->SelectObject(&m_fontBen);
		}
		else if (uID == IDC_STATIC_VIPDATE) {
			pDC->SetTextColor(CSkinMgr::Get()->m_clrText129.ToCOLORREF());
		}
		else if (uID == IDC_STATIC_PURCHASING) {
			pDC->SelectObject(&m_fontBen);
		}

	}
	else if (nCtlColor == CTLCOLOR_BTN) {

	}
	return (HBRUSH)::GetStockObject(NULL_BRUSH);
}
void CAmdEdtVIPAccountDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	if (GetCapture() != this) {
		SetCapture();
	}
	UINT uIDs[] = { IDC_STATIC_HEADER,IDC_STATIC_PURCHASING, IDC_STATIC_LOGOUT, IDC_STATIC_CHANGPWD };
	for (int i = 0; i < sizeof(uIDs) / sizeof(UINT); i++) {
		CRect rc;
		GetDlgItem(uIDs[i])->GetWindowRect(&rc);
		ScreenToClient(&rc);
		if (rc.PtInRect(point)) {
			ReleaseCapture();
			break;
		}
	}


	CDialogEx::OnMouseMove(nFlags, point);
}
void CAmdEdtVIPAccountDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
	CPoint pKeep = point;

	CRect rect;
	GetWindowRect(&rect);
	ClientToScreen(&point);
	if (!rect.PtInRect(point)) {
		EndDialog(IDCANCEL);
		if (GetCapture() == this)
			ReleaseCapture();
		
		return;
	}
	CDialogEx::OnLButtonDown(nFlags, pKeep);
}

void CAmdEdtVIPAccountDlg::OnStnClickedChangePwd()
{
	EndDialog(IDOK);
	CString csUrl = CAmdEdt_LanguageMgr::BuildSiteUrl(_T("/account"));
	ShellExecuteW(NULL, L"open", csUrl, NULL, NULL, SW_SHOW);
}
void CAmdEdtVIPAccountDlg::OnStnClickedLogout()
{
	ShowLoading(TRUE);
	theApp.Logout();
	CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();
	if (pMFrm) {
		pMFrm->OnAfterLogout();
	}
	ShowLoading(FALSE);
	EndDialog(IDOK);
}
void CAmdEdtVIPAccountDlg :: OnStnClickedBuy()
{
	EndDialog(IDOK);
	theApp.DoBuyNow();
}


void CAmdEdtVIPAccountDlg::ShowLoading(BOOL bShow)
{
	if (!bShow) {
		if (m_pLoadindWnd) {
			m_pLoadindWnd->ShowWindow(SW_HIDE);
			m_pLoadindWnd->DestroyWindow();
			delete m_pLoadindWnd;
			m_pLoadindWnd = NULL;
		}
		return;
	}
	if (NULL == m_pLoadindWnd) {
		CRect rcClient;
		this->GetClientRect(rcClient);
		int w = 120;
		int h = 120;
		int left = (rcClient.Width() - w) / 2;
		int top = (rcClient.Height() - h) / 2;
		m_pLoadindWnd = new CAmdEdt_LoadingWnd(PROG_MODE_LOADING);
		m_pLoadindWnd->Create(NULL, NULL, WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN,
			CRect(left, top, left + w, top + h), this, 0);

	}
	m_pLoadindWnd->ShowWindow(SW_SHOW);
}

