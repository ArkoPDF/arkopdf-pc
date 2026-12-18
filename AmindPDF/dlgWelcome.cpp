#include "pch.h"
#include "AmindPDF.h"
#include "dlgWelcome.h"
#include "Amd_Language.h"

#include "WXLogingDlg.h"
#include "ui_style.h"
#include "dlg_widgets.h"
#include "MainFrm.h"
#include "SkinMgr/SkinMgr.h"
CWelcomeDlg::CWelcomeDlg(CWnd* pParent)
	:CDialogEx(IDD, pParent)
{
	m_hBg = NULL;
	m_pBgBmp = NULL;
	m_pCheckBmp = NULL;
	m_pLogoBmp = NULL;
	m_bHoveringCloseBtn = FALSE;
	m_nQuitMode = QUIT_MODE_CANCEL;

	m_bHoveringUpgradeBtn = FALSE;
	m_bHoveringLaterBtn = FALSE;
	m_bHoveringEtpBtn = FALSE;
}
CWelcomeDlg::~CWelcomeDlg()
{

}
void CWelcomeDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	

}
BEGIN_MESSAGE_MAP(CWelcomeDlg, CDialogEx)
	
	ON_WM_PAINT()
	ON_WM_ERASEBKGND()
	ON_WM_CTLCOLOR()
	ON_WM_SIZE()
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONUP()
	ON_WM_LBUTTONDOWN()
	ON_STN_CLICKED(IDC_STATIC_UPGRADE, &CWelcomeDlg::OnStnClickedStaticUpgrade)
	ON_STN_CLICKED(IDC_STATIC_LATER, &CWelcomeDlg::OnStnClickedStaticLater)
	ON_STN_CLICKED(IDC_STATIC_ENTERPRISE, &CWelcomeDlg::OnStnClickedStaticEnterprise)
	ON_WM_DESTROY()
END_MESSAGE_MAP()




static const Gdiplus::Color kDefDlgBg(255, 235, 235, 235);
static const Gdiplus::Color kDefDlgBtnHov(255, 245, 245, 245);
static const Gdiplus::Color kDefCloseBtn(255, 140, 140, 157);
static const Gdiplus::Color kDefCloseBtnHov(255, 90, 90, 90);
static const Gdiplus::Color kDefText36(255, 36, 36, 36);
static const Gdiplus::Color kDefText61(255, 61, 61, 61);
static const Gdiplus::Color kDefText77(255, 77, 77, 77);
static const Gdiplus::Color kDefText77_06((BYTE)(255 * 0.6f), 77, 77, 77);
static const Gdiplus::Color kDefMainBlue(255, 91, 115, 255);
static const Gdiplus::Color kDefBtnHilight(255, 255, 140, 44);
static const Gdiplus::Color kDefBtnHilightHov(255, 255, 117, 1);
static const Gdiplus::Color kDefDlgSep(255, 244, 244, 229);
static const Gdiplus::Color kDefTextMainHilight2((BYTE)(255 * 0.22f), 116, 121, 255);
static const Gdiplus::Color kDefWhite(255, 255, 255, 255);
static const Gdiplus::Color kDefText91(255, 91, 91, 91);

BOOL CWelcomeDlg::OnInitDialog()
{
	theApp.EnableWindowRoundedCorners(GetSafeHwnd(), DWMWCP_ROUND_A);

	CDialogEx::OnInitDialog();
	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	
	if (!m_csWelcomeTitle.IsEmpty()) {
		SetDlgItemText(IDC_STATIC_WELCOM, m_csWelcomeTitle);
	}
	if (!m_csWelcomeDesc.IsEmpty()) {
		SetDlgItemText(IDC_STATIC_DESC, m_csWelcomeDesc);
	}
	if (m_nQuitMode == QUIT_MODE_ACTIVE_KEY) {
		m_csQuit = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_INPUT_KEY);
	}
	if (!m_csQuit.IsEmpty()) {
		SetDlgItemText(IDC_STATIC_LATER, m_csQuit);
	}
	CRect rcClient;
	GetClientRect(&rcClient);
	m_pBgBmp = pSkinMgr->LoadPDFPage(IDR_PDF_UPGRADE_DLG_BG, 0, rcClient.Width(), rcClient.Height());
	m_pCheckBmp = pSkinMgr->LoadPDFPage(IDR_PDF_PROMPT_DLG_ICONS, ICON_PROMPT_CHECKBENIFIT, 16, 16);
	CRect rcLogo;
	GetDlgItem(IDC_STATIC_PRO)->GetWindowRect(&rcLogo);
	ScreenToClient(&rcLogo);
	m_pLogoBmp = CSkinMgr::Get()->LoadPDFPage(IDR_PDF_LOGIN_ICONS, ICON_LOGINDLG_LOGO, rcLogo.Width(), rcLogo.Height());
	UINT uStcsBtn[] = { IDC_STATIC_SEP,IDC_STATIC_PRO, IDC_STATIC_AREA,IDC_STATIC_UPGRADE, IDC_STATIC_LATER, IDC_STATIC_ENTERPRISE };
	for (int i = 0; i < sizeof(uStcsBtn) / sizeof(UINT); i++) {
		GetDlgItem(uStcsBtn[i])->ShowWindow(SW_HIDE);
	}
	GetDlgItem(IDC_STATIC_UPGRADE)->GetWindowRect(&m_rcUpgradeBtn);
	ScreenToClient(&m_rcUpgradeBtn);
	GetDlgItem(IDC_STATIC_LATER)->GetWindowRect(&m_rcLaterBtn);
	ScreenToClient(&m_rcLaterBtn);


	UINT uStcs[] = { IDC_STATIC_WELCOM,IDC_STATIC_DESC,IDC_STATIC_UPGRADETITLE,
		IDC_STATIC_TITLE1,IDC_STATIC_SUBSCRIPT1, IDC_STATIC_TITLE2,IDC_STATIC_SUBSCRIPT2,
	IDC_STATIC_TITLE3,IDC_STATIC_SUBSCRIPT3, IDC_STATIC_TITLE4,IDC_STATIC_SUBSCRIPT4 };

	for (int i = 0; i < sizeof(uStcs) / sizeof(UINT); i++) {
		GetDlgItem(uStcs[i])->ShowWindow(SW_HIDE);
	}
	
	return TRUE;
}
void CWelcomeDlg::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);
	








}
BOOL CWelcomeDlg::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;
}
void CWelcomeDlg::OnPaint()
{
	CPaintDC dc(this);
	CRect rcClient;
	GetClientRect(&rcClient);
	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(&dc, rcClient.Width(), rcClient.Height());
	memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);
	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CSkinMgr::FilleRect(g, rcClient, kDefDlgBg, TRUE);
	
	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	pWinDC->Attach(memDC.GetSafeHdc());
	
	
	if (m_pBgBmp) {
		pWinDC->SetDIBits(m_pBgBmp, 0, 0);
		if (FALSE) {
			Gdiplus::SolidBrush scrim(Gdiplus::Color(160, 20, 21, 24));
			g.FillRectangle(&scrim, 0, 0, rcClient.Width(), rcClient.Height());
			
			
			g.Flush();
		}
	}
	
	{

		
		int nBtnW = 24;
		int nMargin = 12;
		m_rcCloseBtn = CRect(rcClient.right - nBtnW - nMargin, rcClient.top + nMargin, rcClient.right - nMargin, rcClient.top + nMargin + nBtnW);
		{
			COLORREF clrbg = m_bHoveringCloseBtn ? kDefDlgBtnHov.ToCOLORREF() : kDefDlgBg.ToCOLORREF();
			CPen pen;
			pen.CreatePen(PS_SOLID, 1, clrbg);
			CPen* pOldPen = memDC.SelectObject(&pen);
			CBrush br;
			br.CreateSolidBrush(clrbg);
			CBrush* pOldBr = (CBrush*)memDC.SelectObject(&br);
			memDC.RoundRect(&m_rcCloseBtn, CPoint(6, 6));

			
			CRect rcInner = m_rcCloseBtn;
			rcInner.DeflateRect(6, 6);
			Point pt1, pt2, pt3, pt4;
			pt1.X = rcInner.left; pt1.Y = rcInner.top;
			pt2.X = rcInner.right; pt2.Y = rcInner.bottom;
			pt3.X = rcInner.left; pt3.Y = rcInner.bottom;
			pt4.X = rcInner.right; pt4.Y = rcInner.top;

			Color clrX = FALSE
			? kDefText36
			: (m_bHoveringCloseBtn ? kDefCloseBtnHov : kDefCloseBtn);
		Pen p2(clrX, 2);
			g.DrawLine(&p2, pt1, pt2);
			g.DrawLine(&p2, pt3, pt4);

			memDC.SelectObject(pOldPen);
			memDC.SelectObject(pOldBr);
			pen.DeleteObject();
			br.DeleteObject();
		}
	}
	
	int yCenter = m_rcCloseBtn.top + m_rcCloseBtn.Height() / 2;
	CRect rcTitle = rcClient;
	rcTitle.bottom = rcClient.top + yCenter * 2;
	m_rcTitleBar = rcTitle;
	
	{
		
		
		CString csBrand;
		GetDlgItemText(IDC_STATIC_PRO, csBrand);
		if (!csBrand.IsEmpty()) {
			CRect rcLogo;
			GetDlgItem(IDC_STATIC_PRO)->GetWindowRect(&rcLogo);
			ScreenToClient(&rcLogo);
			Gdiplus::Font font(CSkinMgr::Get()->m_csFontMain,
			                   (Gdiplus::REAL)rcLogo.Height() * 1.25f,
			                   Gdiplus::FontStyleBold, Gdiplus::UnitPixel);
			Gdiplus::SolidBrush brText(FALSE
				? kDefText36
				: Gdiplus::Color(255, 41, 52, 111));
			Gdiplus::StringFormat fmt;
			fmt.SetAlignment(Gdiplus::StringAlignmentNear);
			fmt.SetLineAlignment(Gdiplus::StringAlignmentCenter);
			fmt.SetFormatFlags(Gdiplus::StringFormatFlagsNoWrap);
			g.DrawString(csBrand, -1, &font,
			             Gdiplus::RectF((Gdiplus::REAL)rcLogo.left, (Gdiplus::REAL)rcLogo.top,
			                            (Gdiplus::REAL)rcLogo.Width() * 2.f,
			                            (Gdiplus::REAL)rcLogo.Height()),
			             &fmt, &brText);
		}
	}
	CRect rcSep;
	GetDlgItem(IDC_STATIC_SEP)->GetWindowRect(&rcSep);
	ScreenToClient(&rcSep);
	CRect rcR = rcClient;
	rcR.left = rcSep.left + rcSep.Width() / 2;
	{
		Gdiplus::Color clrSep = FALSE
			? kDefDlgSep
			: Color(255 * 0.7f, 255, 255, 255);
		
		
		CSkinMgr::DrawLine(g, clrSep, 1, rcR.left, rcR.top, rcR.left, rcR.bottom);
		
		Color clrBlur = Color(255*0.18f,180, 157, 233);
		CRect rcBlur = rcClient;
		rcBlur.left = rcR.left - 2;
		rcBlur.right = rcBlur.left + 2;
		CSkinMgr::FilleRect(g, rcBlur, clrBlur, FALSE);
	
	
	
	}
	
	CRect rcArea;
	int nExtent = 0;
	{
		GetDlgItem(IDC_STATIC_AREA)->GetWindowRect(&rcArea);
		ScreenToClient(&rcArea);
		CSkinMgr::DrawRoundRect(g, rcArea, 6, 1, kDefTextMainHilight2, FALSE, 0);

		UINT uStcs[] = { IDC_STATIC_WELCOM,IDC_STATIC_DESC,IDC_STATIC_UPGRADETITLE,
		IDC_STATIC_TITLE1,IDC_STATIC_SUBSCRIPT1, IDC_STATIC_TITLE2,IDC_STATIC_SUBSCRIPT2,
	IDC_STATIC_TITLE3,IDC_STATIC_SUBSCRIPT3, IDC_STATIC_TITLE4,IDC_STATIC_SUBSCRIPT4 };

		float fs[] = { 20 * 0.75f,12 * 0.75f,12 * 0.75f, 14 * 0.75f, 12 * 0.75f, 14 * 0.75f, 12 * 0.75f ,
			14 * 0.75f, 12 * 0.75f , 14 * 0.75f, 12 * 0.75f };
		
		
		const bool bDark = FALSE;
		Color clrHead = bDark ? kDefText36 : kDefMainBlue;
		Color clrDesc = bDark ? kDefText61 : kDefText77;
		Color clrs[] = { clrHead, clrDesc, clrHead,
			kDefText61, kDefText77_06, kDefText61, kDefText77_06,
			kDefText61, kDefText77_06, kDefText61, kDefText77_06 };
		int styles[] = { FontStyleBold, FontStyleRegular, FontStyleRegular,
			FontStyleBold,FontStyleRegular,FontStyleBold,FontStyleRegular
		,FontStyleBold,FontStyleRegular ,FontStyleBold,FontStyleRegular };
		BOOL SingleLines[] = { TRUE, FALSE, TRUE, TRUE, FALSE, TRUE, FALSE, TRUE, FALSE, TRUE, FALSE };

		CRect rcUpgradeTitle;
		GetDlgItem(IDC_STATIC_UPGRADETITLE)->GetWindowRect(&rcUpgradeTitle);
		ScreenToClient(&rcUpgradeTitle);
		int nTips = sizeof(uStcs) / sizeof(UINT);
		int dy = 0;
		
		for (int i = 0; i < nTips; i++) {
			CRect rcTip;
			GetDlgItem(uStcs[i])->GetWindowRect(&rcTip);
			ScreenToClient(&rcTip);
			rcTip.OffsetRect(0, dy);
			CString cs;
			GetDlgItemText(uStcs[i], cs);

			RectF rf;
			rf.X = rcTip.left; rf.Width = rcTip.Width();
			rf.Y = rcTip.top; rf.Height = rcTip.Height();
			if (i >= 2) {
				
				
				int w = 0, h = 0;
				CSkinMgr::MeasureText2(g, cs, pSkinMgr->m_csFontMain, fs[i], FontStyleRegular, rcTip.Width(), w, h);
				if (h > rcTip.Height()) {
					dy += (h - rcTip.Height());
				}

				if (i > 2 && (i % 2 != 0)) {
					if (m_pCheckBmp) {
						int left = rcUpgradeTitle.left;
						int top = (rcTip.top + (h / 2)) - m_pCheckBmp->GetHeight()/2;
						pWinDC->SetDIBits(m_pCheckBmp, left, top);
					}
				}
			}
			CSkinMgr::DrawText(g, cs, rf, i<2, FALSE, SingleLines[i], clrs[i],
				pSkinMgr->m_csFontMain, fs[i], styles[i], FALSE, TRUE);
			if (i == nTips - 1) {
				if (rcTip.bottom >= rcArea.bottom) {
					nExtent = rcArea.bottom - rcTip.bottom;
				}
			}
		}
	}
	if (nExtent > 8) {
		CSkinMgr::DrawRoundRect(g, rcArea, 6, 1, kDefDlgBg, FALSE, 0);
		rcArea.bottom += nExtent;
		CSkinMgr::DrawRoundRect(g, rcArea, 6, 1, kDefTextMainHilight2, FALSE, 0);
	}
	
	
	{
		Color clrBtn = m_bHoveringUpgradeBtn ? kDefBtnHilightHov : kDefBtnHilight;
		pSkinMgr->DrawCircleRect_H(g, m_rcUpgradeBtn, 1, clrBtn, TRUE, clrBtn);
		CString cs;
		GetDlgItemText(IDC_STATIC_UPGRADE, cs);
		RectF rf; rf.X = m_rcUpgradeBtn.left; rf.Width = m_rcUpgradeBtn.Width(); 
		rf.Y = m_rcUpgradeBtn.top; rf.Height = m_rcUpgradeBtn.Height();
		CSkinMgr::DrawText(g, cs, rf, TRUE, TRUE, TRUE, 
			kDefWhite, pSkinMgr->m_csFontMain, 14 * 0.75f, FontStyleBold);

		
		GetDlgItemText(IDC_STATIC_LATER, cs);
		int w = 0, h = 0;
		int fs = 12 * 0.75f;
		CSkinMgr::MeasureText(g, cs, pSkinMgr->m_csFontMain, fs, FontStyleRegular, w, h);

		rf.X = m_rcLaterBtn.left; rf.Width = m_rcLaterBtn.Width();
		rf.Y = m_rcLaterBtn.top; rf.Height = m_rcLaterBtn.Height();
		Color clrText = m_bHoveringLaterBtn ? kDefMainBlue : kDefText77_06;
			CSkinMgr::DrawText(g, cs, rf, TRUE, TRUE, TRUE,
				clrText , pSkinMgr->m_csFontMain, fs, FontStyleRegular, FALSE, TRUE);
		int bottom = m_rcLaterBtn.top + h - 1;
		int left = m_rcLaterBtn.left + (m_rcLaterBtn.Width() - w)/2;
		int right = left + w;
		CSkinMgr::DrawLine(g, clrText, 1, left, bottom, right, bottom);
	}
	
	pWinDC->Release();
	
	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	memBmp.DeleteObject();
	memDC.DeleteDC();
}
HBRUSH CWelcomeDlg::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
{
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CRect rcClient;
	pWnd->GetClientRect(rcClient);
	if (nCtlColor == CTLCOLOR_STATIC) {
		pDC->FillSolidRect(rcClient, kDefDlgBg.ToCOLORREF());
	}
	else if (nCtlColor == CTLCOLOR_EDIT) {
		pDC->SetTextColor(kDefText91.ToCOLORREF());
		return CSkinMgr::Get()->ApplyDlgField(pDC, pWnd->IsWindowEnabled());

	}
	if (NULL == m_hBg) {
		m_hBg = ::CreateSolidBrush(kDefDlgBg.ToCOLORREF());
	}
	return m_hBg;
}
void CWelcomeDlg::OnStnClickedStaticUpgrade()
{
	EndDialog(IDCLOSE);
	theApp.DoBuyNow();
}
void CWelcomeDlg::OnStnClickedStaticLater()
{
	EndDialog(IDCANCEL);
	if (m_nQuitMode == QUIT_MODE_ACTIVE_KEY) {
		CMainFrame* pFrm = (CMainFrame*)AfxGetMainWnd();
		pFrm->ShowInstallKeyDlg();
	}
	
}
void CWelcomeDlg::OnStnClickedStaticEnterprise()
{
	
	
	CString csUrl = CAmdEdt_LanguageMgr::BuildSiteUrl(_T("/pricing"));
	ShellExecuteW(NULL, L"open", csUrl, NULL, NULL, SW_SHOW);
}
void CWelcomeDlg::OnDestroy()
{
	CDialogEx::OnDestroy();
	
	if (m_pBgBmp) {
		m_pBgBmp->Release();
		m_pBgBmp = NULL;
	}
	if (m_pCheckBmp) {
		m_pCheckBmp->Release();
		m_pCheckBmp = NULL;
	}
	if (m_pLogoBmp) {
		m_pLogoBmp->Release();
		m_pLogoBmp = NULL;
	}
}

void CWelcomeDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	BOOL b = m_bHoveringCloseBtn;
	m_bHoveringCloseBtn = m_rcCloseBtn.PtInRect(point);
	if (b != m_bHoveringCloseBtn) {
		InvalidateRect(&m_rcCloseBtn);
	}

	b = m_bHoveringUpgradeBtn;
	m_bHoveringUpgradeBtn = m_rcUpgradeBtn.PtInRect(point);
	if (b != m_bHoveringUpgradeBtn) {
		InvalidateRect(&m_rcUpgradeBtn);
	}
	b = m_bHoveringLaterBtn;
	m_bHoveringLaterBtn = m_rcLaterBtn.PtInRect(point);
	if (b != m_bHoveringLaterBtn) {
		InvalidateRect(&m_rcLaterBtn);
	}
	
	CDialogEx::OnMouseMove(nFlags, point);
}
void CWelcomeDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
	m_ptLBtnDown = point;
	CDialogEx::OnLButtonDown(nFlags, point);
}
void CWelcomeDlg::OnLButtonUp(UINT nFlags, CPoint point)
{
	
	CDialogEx::OnLButtonUp(nFlags, point);
	if (m_rcCloseBtn.PtInRect(m_ptLBtnDown)&&m_rcCloseBtn.PtInRect(point)) {
		EndDialog(IDCLOSE);
		return;
	}

	if (m_rcUpgradeBtn.PtInRect(m_ptLBtnDown) && m_rcUpgradeBtn.PtInRect(point)) {
		OnStnClickedStaticUpgrade();
		return;
	}

	if (m_rcLaterBtn.PtInRect(m_ptLBtnDown) && m_rcLaterBtn.PtInRect(point)) {
		OnStnClickedStaticLater();
		return;
	}
}
LRESULT CWelcomeDlg::DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	LRESULT lrst = CDialog::DefWindowProc(message, wParam, lParam);
	if (!::IsWindow(m_hWnd))
		return lrst;

	if (message == WM_MOVE 
		|| message == WM_PAINT 
		|| message == WM_NCPAINT 
		|| message == WM_NCACTIVATE 
		|| message == WM_NOTIFY){
		CDC* pWinDC = GetWindowDC();
		if (pWinDC)
			g_DrawDlgBorder(this, pWinDC);
		ReleaseDC(pWinDC);
	}
	return lrst;
}

BOOL CWelcomeDlg::PreTranslateMessage(MSG* pMsg)
{
	if (pMsg->message == WM_LBUTTONDOWN ){
		CPoint pt;
		GetCursorPos(&pt);
		CPoint ptClient = pt;
		ScreenToClient(&ptClient);

		if (m_rcTitleBar.PtInRect(ptClient) && !m_rcCloseBtn.PtInRect(ptClient)) {
			PostMessage(WM_NCLBUTTONDOWN, HTCAPTION, MAKELPARAM(pt.x, pt.y));
		}
		
	}
	if (WM_SYSKEYDOWN == pMsg->message && pMsg->wParam == VK_MENU) {
		return TRUE;
	}
	





	return CDialogEx::PreTranslateMessage(pMsg);
}




CLoginPromptDlg::CLoginPromptDlg(CWnd* pParent)
	:CDialogEx(IDD, pParent)
{

	
	m_bHoverCloseBtn = FALSE;
	m_pCheckBmp = NULL;
	m_pIconBmp = NULL;
	m_hBrushBg = NULL;

	m_bClickCloseBtn = FALSE;
	m_bHoverCloseBtn = FALSE;
}
CLoginPromptDlg::~CLoginPromptDlg()
{

}
void CLoginPromptDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_BTN_LOGGIN, m_btnLoggin);
}
BEGIN_MESSAGE_MAP(CLoginPromptDlg, CDialogEx)
	
	ON_WM_PAINT()
	ON_WM_CTLCOLOR()
	ON_WM_SIZE()
	














	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_BN_CLICKED(IDC_BTN_LOGGIN, &CLoginPromptDlg::OnBtnLoggin)
	ON_WM_DESTROY()
	ON_WM_ERASEBKGND()
END_MESSAGE_MAP()

BOOL CLoginPromptDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	theApp.EnableWindowRoundedCorners(GetSafeHwnd(), DWMWCP_ROUND_A);

	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));

	CSkinMgr::SetDlgOkCancelBtnsColor(&m_btnLoggin, NULL);
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	m_pCheckBmp = pSkinMgr->LoadPDFPage(IDR_PDF_PROMPT_DLG_ICONS, ICON_PROMPT_CHECKBENIFIT, 16, 16);
	CRect rcIcon;
	GetDlgItem(IDC_STATIC_PIC)->GetWindowRect(&rcIcon);
	ScreenToClient(&rcIcon);
	m_pIconBmp = pSkinMgr->LoadPDFPage(IDR_PDF_PROMPT_DLG_ICONS, ICON_PROMPT_USER, rcIcon.Width(), rcIcon.Height());

	UINT uStcs[] = { IDC_STATIC_PIC, IDC_STATIC_BANNER,IDC_STATIC_TIP,
		IDC_STATIC_BOUND,IDC_STATIC_MEMTITLE,IDC_STATIC_BEN1, IDC_STATIC_BEN_DESC1,
	IDC_STATIC_BEN2, IDC_STATIC_BEN_DESC2,IDC_STATIC_BEN3, IDC_STATIC_BEN_DESC3,IDC_STATIC_BEN4, IDC_STATIC_BEN_DESC4 };
	for (int i = 0; i < sizeof(uStcs) / sizeof(UINT); i++) {
		GetDlgItem(uStcs[i])->ShowWindow(SW_HIDE);
	}
	m_csTitle = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_REGISTER_REQUIR);
	return TRUE;
}
void CLoginPromptDlg::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);
	
}
BOOL CLoginPromptDlg::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;
}
void CLoginPromptDlg::OnPaint()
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
	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	
	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CSkinMgr::FilleRect(g, rcClient, pSkinMgr->m_clrDlgBg, TRUE);

	float xScale, yScale;
	theApp.GetCurDPIScale(xScale, yScale);
	
	if (m_pIconBmp) {
		
		if (pWinDC) {
			pWinDC->Attach(memDC.GetSafeHdc());
			CRect rcPic;
			GetDlgItem(IDC_STATIC_PIC)->GetWindowRect(&rcPic);
			ScreenToClient(&rcPic);
			int left = rcPic.left + (rcPic.Width() - m_pIconBmp->GetWidth()) / 2;
			int top = rcPic.top + (rcPic.Height() - m_pIconBmp->GetHeight()) / 2;
			pWinDC->SetDIBits(m_pIconBmp, left, top);
			
		}
	}
	
	{

		
		int nBtnW = 24;
		int nMargin = 12;
		m_rcCloseBtn = CRect(rcClient.right - nBtnW - nMargin, rcClient.top + nMargin, rcClient.right - nMargin, rcClient.top + nMargin + nBtnW);
		{
			COLORREF clrbg = m_bHoverCloseBtn ? CSkinMgr::Get()->m_clrDlgBtnHov.ToCOLORREF() : CSkinMgr::Get()->m_clrDlgBg.ToCOLORREF();
			CPen pen;
			pen.CreatePen(PS_SOLID, 1, clrbg);
			CPen* pOldPen = memDC.SelectObject(&pen);
			CBrush br;
			br.CreateSolidBrush(clrbg);
			CBrush* pOldBr = (CBrush*)memDC.SelectObject(&br);
			memDC.RoundRect(&m_rcCloseBtn, CPoint(6, 6));

			
			CRect rcInner = m_rcCloseBtn;
			rcInner.DeflateRect(6, 6);
			Point pt1, pt2, pt3, pt4;
			pt1.X = rcInner.left; pt1.Y = rcInner.top;
			pt2.X = rcInner.right; pt2.Y = rcInner.bottom;
			pt3.X = rcInner.left; pt3.Y = rcInner.bottom;
			pt4.X = rcInner.right; pt4.Y = rcInner.top;

			Pen p2(m_bHoverCloseBtn ? CSkinMgr::Get()->m_clrDlgCloseBtnHov : CSkinMgr::Get()->m_clrDlgCloseBtn, 2);
			g.DrawLine(&p2, pt1, pt2);
			g.DrawLine(&p2, pt3, pt4);

			memDC.SelectObject(pOldPen);
			memDC.SelectObject(pOldBr);
			pen.DeleteObject();
			br.DeleteObject();
		}
	}

	
	int yCenter = m_rcCloseBtn.top + m_rcCloseBtn.Height() / 2;
	CRect rcTitle = rcClient;
	rcTitle.bottom = rcClient.top + yCenter * 2;
	RectF rf; rf.X = rcTitle.left + 12; rf.Width = rcTitle.Width() - 12;
	rf.Y = rcTitle.top; rf.Height = rcTitle.Height();
	m_rcTitleBar = rcTitle;
	CSkinMgr::DrawText(g, m_csTitle, rf, FALSE, FALSE, TRUE,
		pSkinMgr->m_clrText61, pSkinMgr->m_csFontMain, 14 * 0.75, FontStyleBold);

	CSkinMgr::DrawLine(g, pSkinMgr->m_clrDlgSep, 1, rcClient.left, rcTitle.bottom, rcClient.right, rcTitle.bottom);

	
	
	CRect rcArea;
	int nExtent = 0;
	{
		CRect rcArea;
		GetDlgItem(IDC_STATIC_BOUND)->GetWindowRect(&rcArea);
		ScreenToClient(&rcArea);

		CSkinMgr::DrawRoundRect(g, rcArea, 6, 1, pSkinMgr->m_clrTextMainHilight2, FALSE, 0);
	}


	
	{
		UINT uStcs[] = {IDC_STATIC_BANNER,IDC_STATIC_TIP,IDC_STATIC_MEMTITLE,IDC_STATIC_BEN1, IDC_STATIC_BEN_DESC1,
	IDC_STATIC_BEN2, IDC_STATIC_BEN_DESC2,IDC_STATIC_BEN3, IDC_STATIC_BEN_DESC3,IDC_STATIC_BEN4, IDC_STATIC_BEN_DESC4 };
		float fs[] = { 16 * 0.75f,12 * 0.75f,12 * 0.75f, 14 * 0.75f, 12 * 0.75f, 14 * 0.75f, 12 * 0.75f ,
			14 * 0.75f, 12 * 0.75f , 14 * 0.75f, 12 * 0.75f };
		Color clrs[] = { pSkinMgr->m_clrText61, pSkinMgr->m_clrText77, pSkinMgr->m_clrMainBlue,
			pSkinMgr->m_clrText61, pSkinMgr->m_clrText77_06, pSkinMgr->m_clrText61, pSkinMgr->m_clrText77_06,
			pSkinMgr->m_clrText61, pSkinMgr->m_clrText77_06, pSkinMgr->m_clrText61, pSkinMgr->m_clrText77_06 };
		int styles[] = { FontStyleBold, FontStyleRegular, FontStyleRegular,
			FontStyleBold,FontStyleRegular,FontStyleBold,FontStyleRegular
		,FontStyleBold,FontStyleRegular ,FontStyleBold,FontStyleRegular };
		BOOL SingleLines[] = { TRUE, FALSE, TRUE, TRUE, FALSE, TRUE, FALSE, TRUE, FALSE, TRUE, FALSE };
		CRect rcMemTitle;
		GetDlgItem(IDC_STATIC_MEMTITLE)->GetWindowRect(&rcMemTitle);
		ScreenToClient(&rcMemTitle);

		
		int nTips = sizeof(uStcs) / sizeof(UINT);
		int dy = 0;
		for (int i = 0; i < nTips; i++) {
			CRect rcTip;
			GetDlgItem(uStcs[i])->GetWindowRect(&rcTip);
			ScreenToClient(&rcTip);
			CString cs;
			GetDlgItemText(uStcs[i], cs);
			RectF rf;
			rf.X = rcTip.left; rf.Width = rcTip.Width();
			rf.Y = rcTip.top; rf.Height = rcTip.Height();
			if (i >= 2) {


				int w = 0, h = 0;
				CSkinMgr::MeasureText2(g, cs, pSkinMgr->m_csFontMain, fs[i], FontStyleRegular, rcTip.Width(), w, h);
				if (h > rcTip.Height()) {
					dy += (h - rcTip.Height());
				}

				if (i > 2 && (i % 2 != 0)) {
					if (m_pCheckBmp) {
						int left = rcMemTitle.left;
						int top = (rcTip.top + (h / 2)) - m_pCheckBmp->GetHeight() / 2;
						pWinDC->SetDIBits(m_pCheckBmp, left, top);
					}
				}
			}
			CSkinMgr::DrawText(g, cs, rf, i < 2, FALSE, SingleLines[i], clrs[i],
				pSkinMgr->m_csFontMain, fs[i], styles[i], FALSE, TRUE);
			if (i == nTips - 1) {
				if (rcTip.bottom >= rcArea.bottom) {
					nExtent = rcArea.bottom - rcTip.bottom;
				}
			}
		}
		if (nExtent > 8) {
			CSkinMgr::DrawRoundRect(g, rcArea, 6, 1, pSkinMgr->m_clrDlgBg, FALSE, 0);
			rcArea.bottom += nExtent;
			CSkinMgr::DrawRoundRect(g, rcArea, 6, 1, pSkinMgr->m_clrTextMainHilight2, FALSE, 0);
		}
	}
	
	
	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	pWinDC->Release();
	memBmp.DeleteObject();
	memDC.DeleteDC();
}
HBRUSH CLoginPromptDlg::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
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
	if (NULL == m_hBrushBg) {
		m_hBrushBg = ::CreateSolidBrush(pSkinMgr->m_clrDlgBg.ToCOLORREF());
	}
	return m_hBrushBg;
}
void CLoginPromptDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
	m_bClickCloseBtn = m_rcCloseBtn.PtInRect(point);
	CDialogEx::OnLButtonDown(nFlags, point);
}
void CLoginPromptDlg::OnLButtonUp(UINT nFlags, CPoint point)
{
	CDialogEx::OnLButtonUp(nFlags, point);
	if (m_bClickCloseBtn && m_rcCloseBtn.PtInRect(point)) {
		SendMessage(WM_SYSCOMMAND, SC_CLOSE, 0);
		return;
}

}
void CLoginPromptDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	BOOL bHov = m_bHoverCloseBtn;
	m_bHoverCloseBtn = m_rcCloseBtn.PtInRect(point);
	if (bHov != m_bHoverCloseBtn) {
		InvalidateRect(&m_rcCloseBtn);
	}


	CDialogEx::OnMouseMove(nFlags, point);
}
void CLoginPromptDlg::OnBtnLoggin()
{
	EndDialog(IDCLOSE);
	theApp.DoLogin();
}

void CLoginPromptDlg::OnDestroy()
{
	CDialogEx::OnDestroy();
	
	::DeleteObject(m_hBrushBg);
	if (m_pCheckBmp) {
		m_pCheckBmp->Release();
		m_pCheckBmp = NULL;
	}
	if (m_pIconBmp) {
		m_pIconBmp->Release();
		m_pIconBmp = NULL;
	}
}

LRESULT CLoginPromptDlg::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if (message == 0x125) {
		OnNcPaint();
	}

	if (message == 0x00AE ||
		message == 0x00AF)
	{
		OnNcPaint();
		return 0;
	}

	return CDialogEx::WindowProc(message, wParam, lParam);
}



























































































































































































































































































LRESULT CLoginPromptDlg::DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam)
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

BOOL CLoginPromptDlg::PreTranslateMessage(MSG* pMsg)
{
	if (pMsg->message == WM_LBUTTONDOWN) {
		CPoint pt;
		GetCursorPos(&pt);
		CPoint ptClient = pt;
		ScreenToClient(&ptClient);


		if (m_rcTitleBar.PtInRect(ptClient) && !m_rcCloseBtn.PtInRect(ptClient)) {
			PostMessage(WM_NCLBUTTONDOWN, HTCAPTION, MAKELPARAM(pt.x, pt.y));
		}

		
	}
	return CDialogEx::PreTranslateMessage(pMsg);
}

