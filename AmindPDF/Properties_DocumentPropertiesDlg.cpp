


#include "pch.h"
#include "AmindPDF.h"
#include "Properties_DocumentPropertiesDlg.h"
#include "afxdialogex.h"
#include "Amd_Language.h"
#include "Properties_DocInfoDlg.h"
#include "Properties_DocSecurityDlg.h"
#include "resource.h"
#include "Utilities.h"

#include "ui_style.h"
#include "SkinMgr/SkinMgr.h"





IMPLEMENT_DYNAMIC(CDocumentPropertiesDlg, CDialogEx)

CDocumentPropertiesDlg::CDocumentPropertiesDlg(CWnd* pParent )
	: CDialogEx(IDD_PROPERTIES, pParent)
{
	m_pDocInfoDlg = NULL;
	m_pDocSecDlg = NULL;
	m_pAmdDoc = NULL;
	m_nCurSel = -1;

	m_bHoverCloseBtn = FALSE;
	m_iBtnHov = -1;
}

CDocumentPropertiesDlg::~CDocumentPropertiesDlg()
{
}

CRect CDocumentPropertiesDlg::GetTitleRect()
{
	CRect rc1;
	GetDlgItem(IDC_STATIC_DESC)->GetWindowRect(&rc1);
	ScreenToClient(&rc1);
	CRect rc2;
	GetDlgItem(IDC_STATIC_SECURITY)->GetWindowRect(&rc2);
	ScreenToClient(&rc2);
	CRect rcTitle;
	rcTitle.UnionRect(rc1, rc2);
	return rcTitle;
}

void CDocumentPropertiesDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);


}


BEGIN_MESSAGE_MAP(CDocumentPropertiesDlg, CDialogEx)
	ON_WM_DESTROY()
	ON_WM_CREATE()
	ON_WM_CTLCOLOR()
	ON_WM_PAINT()
	ON_STN_CLICKED(IDC_STATIC_DESC, OnStnClickedStaticOpenPwd)
	ON_STN_CLICKED(IDC_STATIC_SECURITY, OnStnClickedStaticPermPwd)
	ON_WM_SIZE()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_WM_ERASEBKGND()
	ON_MESSAGE(WM_CHANGE_PROTECTION, OnMsgChangeProtection)
END_MESSAGE_MAP()
void CDocumentPropertiesDlg::OnStnClickedStaticOpenPwd() {
	SetCurSelBtn(0);
	ShowSubDlg();
}
void CDocumentPropertiesDlg::OnStnClickedStaticPermPwd()
{
	SetCurSelBtn(1);
	ShowSubDlg();
}
void CDocumentPropertiesDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
	CDialogEx::OnLButtonDown(nFlags, point);
	CRect rcTitle = GetTitleRect();
	if (rcTitle.PtInRect(point)) {
		int nSel = m_nCurSel;
		int xMid = rcTitle.left + rcTitle.Width() / 2;
		if (point.x < xMid) {
			nSel = 0;
		}
		else {
			nSel = 1;
		}
		if (nSel != m_nCurSel) {
			m_nCurSel = nSel;
			InvalidateRect(rcTitle);
			if (m_nCurSel == 0) {
				OnStnClickedStaticOpenPwd();
			}
			else if (m_nCurSel == 1) {
				OnStnClickedStaticPermPwd();
			}
		}
	}
}
void CDocumentPropertiesDlg::OnLButtonUp(UINT nFlags, CPoint point)
{
	CDialogEx::OnLButtonUp(nFlags, point);
	if (m_rcCloseBtn.PtInRect(point)) {
		SendMessage(WM_SYSCOMMAND, SC_CLOSE, 0);
		return;
	}
}
void CDocumentPropertiesDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	if (!m_bHoverCloseBtn) {
		if (m_rcCloseBtn.PtInRect(point)) {
			m_bHoverCloseBtn = TRUE;
			InvalidateRect(&m_rcCloseBtn);
		}
	}
	else {
		if (!m_rcCloseBtn.PtInRect(point)) {
			m_bHoverCloseBtn = FALSE;
			InvalidateRect(&m_rcCloseBtn);
		}
	}
	CRect rcTitle = GetTitleRect();
	if (rcTitle.PtInRect(point)) {
		int iHov = m_iBtnHov;
		int xMid = rcTitle.left + rcTitle.Width() / 2;
		if (point.x < xMid) {
			iHov = 0;
		}
		else {
			iHov = 1;
		}
		if (iHov != m_iBtnHov) {
			m_iBtnHov = iHov;
			InvalidateRect(rcTitle);
		}
	}
	else {
		if (m_iBtnHov >= 0) {
			m_iBtnHov = -1;
			InvalidateRect(rcTitle);
		}
	}
	CDialogEx::OnMouseMove(nFlags, point);
}
void CDocumentPropertiesDlg::SetCurSelBtn(int iSel) {
	if (m_nCurSel == iSel) {
		return;
	}
	m_nCurSel = iSel;
	Invalidate();
}
void CDocumentPropertiesDlg::InitSubDlgShow()
{
	CRect rcSub;
	GetDlgItem(IDC_STATIC_SUBDLG)->GetWindowRect(&rcSub);
	ScreenToClient(&rcSub);

	CDialogEx* pDlg = NULL;
	CDialogEx* pHideDlg = NULL;
	if (0 == m_nCurSel) {
		pDlg = m_pDocInfoDlg;
		pHideDlg = m_pDocSecDlg;
	}
	else if (1 == m_nCurSel) {
		pDlg = m_pDocSecDlg;
		pHideDlg = m_pDocInfoDlg;
	}
	if (pHideDlg) {
		pHideDlg->ShowWindow(SW_HIDE);
	}
	
	CDialogEx* arrDlgs[] = { m_pDocInfoDlg,m_pDocSecDlg };
	for (int i = 0; i < sizeof(arrDlgs) / sizeof(CDialogEx*); i++) {
		CRect rcDlg;
		arrDlgs[i]->GetWindowRect(&rcDlg);
		ScreenToClient(&rcDlg);
		rcDlg.bottom = rcDlg.top + rcSub.Height();
		int x = rcSub.left - rcDlg.left;
		int y = rcSub.top - rcDlg.top;
		rcDlg.OffsetRect(x, y);
		arrDlgs[i]->MoveWindow(&rcDlg);
	}


	if (pDlg) {
		pDlg->ShowWindow(SW_SHOW);
	}
}

void CDocumentPropertiesDlg::ShowSubDlg()
{
	CRect rcSub;
	GetDlgItem(IDC_STATIC_SUBDLG)->GetWindowRect(&rcSub);
	ScreenToClient(&rcSub);
	CDialogEx* pDlg = NULL;
	CDialogEx* pHideDlg = NULL;
	if (0 == m_nCurSel) {
		pDlg = m_pDocInfoDlg;
		pHideDlg = m_pDocSecDlg;
	}
	else if (1 == m_nCurSel) {
		pDlg = m_pDocSecDlg;
		pHideDlg = m_pDocInfoDlg;
	}
	if (pHideDlg) {
		
		pHideDlg->ShowWindow(SW_HIDE);
	}
	if (pDlg) {
		pDlg->ShowWindow(SW_SHOW);
	}
}


HBRUSH CDocumentPropertiesDlg::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
{
	return (HBRUSH)::GetStockObject(WHITE_BRUSH);
	
}

void CDocumentPropertiesDlg::DrawProtectionModeBtns(Gdiplus::Graphics& g, IPDF_WindowsDevice* pWinDC)
{
	CRect rcTitle = GetTitleRect();
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CSkinMgr::DrawRoundRect(g, rcTitle, 12, 2,
		pSkinMgr->m_clrProtectDlgBtnBorderNormal, TRUE, pSkinMgr->m_clrDlgBg);
	int xMid = rcTitle.left + rcTitle.Width() / 2;
	int extent = 10;
	CRect rcLeft = rcTitle;
	rcLeft.right = xMid;
	CRect rcRight = rcTitle;
	rcRight.left = xMid;
	
	Gdiplus::Color clrTabSelBorder = pSkinMgr->GetAccentColor();
	Gdiplus::Color clrTabHover = CSkinMgr::MixColor(pSkinMgr->m_clrDlgBg, pSkinMgr->GetAccentColor(), 0.14f);
	if (m_nCurSel == 0) {

		CSkinMgr::DrawRoundRect(g, rcLeft, 12, 2,
			clrTabSelBorder, TRUE, pSkinMgr->m_clrProtectDlgBtnSel);

	}
	else {

		CSkinMgr::DrawRoundRect(g, rcRight, 12, 2,
			clrTabSelBorder, TRUE, pSkinMgr->m_clrProtectDlgBtnSel);

	}

	if (m_iBtnHov == 0) {
		if (m_nCurSel == 1) {

			CSkinMgr::DrawRoundRect(g, rcLeft, 12, 2,
				pSkinMgr->m_clrDlgEditBorderHov, TRUE, clrTabHover);

		}
	}
	else if (m_iBtnHov == 1) {
		if (m_nCurSel == 0) {

			CSkinMgr::DrawRoundRect(g, rcRight, 12, 2,
				pSkinMgr->m_clrDlgEditBorderHov, TRUE, clrTabHover);

		}
	}

	
	int nSpace = 4;
	CString csLeft;
	GetDlgItem(IDC_STATIC_DESC)->GetWindowText(csLeft);
	int w = 0, h = 0;
	CSkinMgr::MeasureText(g, csLeft, pSkinMgr->m_csFontMain,
		pSkinMgr->m_fProtectPaneBtnTitleFontSize, FontStyleRegular, w, h);
	
	int total_w = w + nSpace;
	int topBmp = rcLeft.top;
	IPDF_DIBitmap* pPwdBmp = pSkinMgr->GetProtectionPaneIcons(ICON_PROTECTION_PANE_DESCRIPTION);
	if (pPwdBmp) {
		total_w += pPwdBmp->GetWidth();
		topBmp = rcLeft.top + (rcLeft.Height() - pPwdBmp->GetHeight()) / 2;
	}
	int left = rcLeft.left + (rcLeft.Width() - total_w) / 2;
	if (pPwdBmp) {
		pWinDC->SetDIBits(pPwdBmp, left, topBmp);
		left += pPwdBmp->GetWidth();
		left += nSpace;
	}
	int topText = rcLeft.top + (rcLeft.Height() - h) / 2;
	
	Gdiplus::Color clrLeftText = (m_nCurSel == 0) ? pSkinMgr->m_clrDlgBtnOkText : pSkinMgr->m_clrProtectPaneTitleText;
	CSkinMgr::DrawText(g, csLeft, left, topText, clrLeftText, pSkinMgr->m_csFontMain,
		pSkinMgr->m_fProtectPaneBtnTitleFontSize, FontStyleRegular);
	
	CString csRight;
	GetDlgItem(IDC_STATIC_SECURITY)->GetWindowText(csRight);
	w = 0; h = 0;
	CSkinMgr::MeasureText(g, csRight, pSkinMgr->m_csFontMain,
		pSkinMgr->m_fProtectPaneBtnTitleFontSize, FontStyleRegular, w, h);
	
	total_w = w + nSpace;
	IPDF_DIBitmap* pPermBmp = pSkinMgr->GetProtectionPaneIcons(ICON_PROTECTION_PANE_PROTECTION);
	if (pPermBmp) {
		total_w += pPermBmp->GetWidth();
	}

	left = rcRight.left + (rcRight.Width() - total_w) / 2;
	if (pPermBmp) {
		pWinDC->SetDIBits(pPermBmp, left, topBmp);
		left += pPermBmp->GetWidth();
		left += nSpace;
	}
	Gdiplus::Color clrRightText = (m_nCurSel == 1) ? pSkinMgr->m_clrDlgBtnOkText : pSkinMgr->m_clrProtectPaneTitleText;
	CSkinMgr::DrawText(g, csRight, left, topText, clrRightText, pSkinMgr->m_csFontMain,
		pSkinMgr->m_fProtectPaneBtnTitleFontSize, FontStyleRegular);
}
BOOL CDocumentPropertiesDlg::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;
}
void CDocumentPropertiesDlg::OnPaint()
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
	
	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	memDC.FillSolidRect(&rcClient, pSkinMgr->m_clrDlgBg.ToCOLORREF());
	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	pWinDC->Attach(memDC.GetSafeHdc());

	DrawProtectionModeBtns(g, pWinDC);

	pWinDC->Release();

	

	
	{
		int nMargin = 20;
		int nBtnSize = 24;
		m_rcCloseBtn = CRect(rcClient.right - nMargin - nBtnSize, rcClient.top, rcClient.right - nMargin, rcClient.top + nBtnSize);
		
		int dy = 8;
		if (dy > 0) {
			m_rcCloseBtn.OffsetRect(0, dy);
		}
		









		Color clrbg = m_bHoverCloseBtn ? pSkinMgr->m_clrDlgBtnOkHov : pSkinMgr->m_clrDlgBg;
		CSkinMgr::DrawRoundRect(g, m_rcCloseBtn, 6, 1, clrbg, TRUE, clrbg);
		
		CRect rcInner = m_rcCloseBtn;
		rcInner.DeflateRect(8, 8);
		Point pt1, pt2, pt3, pt4;
		pt1.X = rcInner.left; pt1.Y = rcInner.top;
		pt2.X = rcInner.right; pt2.Y = rcInner.bottom;
		pt3.X = rcInner.left; pt3.Y = rcInner.bottom;
		pt4.X = rcInner.right; pt4.Y = rcInner.top;

		Pen p2(m_bHoverCloseBtn ? Color(255, 225, 225, 225) : Color(255, 88, 88, 88), 2);
		g.DrawLine(&p2, pt1, pt2);
		g.DrawLine(&p2, pt3, pt4);
		





	}
	
	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);

	memBmp.DeleteObject();
	memDC.DeleteDC();
}


void CDocumentPropertiesDlg::OnDestroy()
{
	CDialogEx::OnDestroy();

	
	if (m_pDocInfoDlg) {
		m_pDocInfoDlg->DestroyWindow();
		delete m_pDocInfoDlg;
		m_pDocInfoDlg = NULL;
	}
	if (m_pDocSecDlg) {
		m_pDocSecDlg->DestroyWindow();
		delete m_pDocSecDlg;
		m_pDocSecDlg = NULL;
	}
	m_fontItemTitle.DeleteObject();
	
}


int CDocumentPropertiesDlg::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CDialogEx::OnCreate(lpCreateStruct) == -1)
		return -1;
	

	return 0;
}


BOOL CDocumentPropertiesDlg::OnInitDialog()
{
	









	CDialogEx::OnInitDialog();
	theApp.EnableWindowRoundedCorners(GetSafeHwnd(), DWMWCP_ROUND_A);
	
	m_fontItemTitle.CreateFont(22, 0, 0, 0, FW_BOLD, FALSE, FALSE, 0,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, FONT_MAIN_USED);

	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));
	GetDlgItem(IDC_STATIC_SUBDLG)->ShowWindow(SW_HIDE);
	














	GetDlgItem(IDC_STATIC_DESC)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_STATIC_SECURITY)->ShowWindow(SW_HIDE);
	

	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	pSkinMgr->LoadProtectionPaneIcons();


	m_pDocInfoDlg = new CDocInfoDlg(this);
	m_pDocInfoDlg->m_pAmdDoc = m_pAmdDoc;
	m_pDocInfoDlg->Create(IDD_DOCINFO, this);
	
	m_pDocSecDlg = new CDocSecurityDlg(this);
	m_pDocSecDlg->m_pAmdDoc = m_pAmdDoc;
	m_pDocSecDlg->Create(IDD_DOCSECURITY, this);

	InitSubDlgShow();
	SetCurSelBtn((m_nCurSel== -1) ? 0 : m_nCurSel);
	ShowSubDlg();
	Invalidate();
	return TRUE;  
				  
}
void CDocumentPropertiesDlg::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);
	
}

LRESULT CDocumentPropertiesDlg::OnMsgChangeProtection(WPARAM wParam, LPARAM lParam)
{
	if (m_pAmdDoc) {
		EndDialog(IDOK);
		CPasswordProtectionDlg dlg(FALSE);
		dlg.Init(m_pAmdDoc->GetPDDoc());
		dlg.DoModal();
	}
	
	
	return 0L;
}