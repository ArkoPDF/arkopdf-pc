


#include "pch.h"
#include "AmindPDF.h"
#include "PPO_InsertBlankPagesDlg.h"
#include "afxdialogex.h"
#include "Amd_Language.h"
#include "Utilities.h"
#include "SkinMgr/SkinMgr.h"



IMPLEMENT_DYNAMIC(CInsertBlankPagesDlg, CDialogEx)

CInsertBlankPagesDlg::CInsertBlankPagesDlg(CWnd* pParent )
	: CDialogEx(IDD_INSERTBLANK, pParent)
{
	m_nCount = 1;
	m_nPageCount = 0;
	m_nPage = 1;
	m_nLocation = 0;
	m_nInsertAt = 0;
	m_bHoverCloseBtn = FALSE;
	m_nTitleHeight = 42;
	m_nFrameWidth = 4;
	m_bNCHovering = FALSE;
	m_bNCTracking = FALSE;
	m_bNcLBtnDown = FALSE;

	m_hBgBrush = NULL;
}

CInsertBlankPagesDlg::~CInsertBlankPagesDlg()
{
}

void CInsertBlankPagesDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDOK, m_btnOK);

	DDX_Control(pDX, IDC_EDIT_AMOUNT, m_edtPages);
	DDX_Control(pDX, IDC_EDIT_INSERTAT, m_edtInsertAt);
	DDX_Control(pDX, IDC_BTN_UP, m_btnUp);
	DDX_Control(pDX, IDC_BTN_DWON, m_btnDown);
}
BOOL CInsertBlankPagesDlg::OnInitDialog()
{
	theApp.EnableWindowRoundedCorners(GetSafeHwnd(), DWMWCP_ROUND_A);
	CDialogEx::OnInitDialog();

	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));

	SetDlgItemInt(IDC_EDIT_AMOUNT, 1);
	CSkinMgr::SetDlgOkCancelBtnsColor(&m_btnOK, NULL);
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	pSkinMgr->LoadDlgEditArrows();

	m_edtPages.SetVCenterText(FALSE);
	m_edtPages.SetHCenterText(FALSE);
	m_edtPages.EnableWindow(TRUE);
	m_edtPages.SetClrNC(pSkinMgr->m_clrDlgEditBg.ToCOLORREF(), pSkinMgr->m_clrDlgEditBgCold.ToCOLORREF());
	
	
	m_edtPages.SetParentDrawnBorder();

	m_edtInsertAt.SetVCenterText(FALSE);
	m_edtInsertAt.SetHCenterText(FALSE);
	m_edtInsertAt.EnableWindow(TRUE);
	m_edtInsertAt.SetClrNC(pSkinMgr->m_clrDlgEditBg.ToCOLORREF(), pSkinMgr->m_clrDlgEditBgCold.ToCOLORREF());
	m_edtInsertAt.SetParentDrawnBorder();
	if (m_nPage < 1) {
		m_nPage = 1;
	}
	if (m_nPageCount > 0 && m_nPage > m_nPageCount) {
		m_nPage = m_nPageCount;
	}
	SetDlgItemInt(IDC_EDIT_INSERTAT, m_nPage);

	m_cmbLocation.CreateFromArea(IDC_CMB_BLANKLOCATION, IDC_STATIC_BLANKLOCATIONCOMBOAREA, this, TRUE);
	m_cmbLocation.AddString(CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PPO_INSERTFILE_BEFOR));
	m_cmbLocation.AddString(CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PPO_INSERTFILE_AFTER));
	m_cmbLocation.SetCurSel(m_nLocation == 1 ? 1 : 0);

	
	
	Gdiplus::Color clrSpinHover = CSkinMgr::MixColor(pSkinMgr->m_clrDlgEditBg, pSkinMgr->m_clrText36, 0.14f);
	COLORREF clrSpinHoverRef = clrSpinHover.ToCOLORREF();
	IPDF_DIBitmap* pBmpUp = CSkinMgr::Get()->GetDlgEditUpArrowIcon();
	m_btnUp.SetImgs(pBmpUp, NULL, NULL);
	m_btnUp.SetColors(pSkinMgr->m_clrDlgEditBg.ToCOLORREF(), clrSpinHoverRef, clrSpinHoverRef);
	m_btnUp.SetBgClr(pSkinMgr->m_clrDlgEditBg.ToCOLORREF());
	IPDF_DIBitmap* pBmpDown = CSkinMgr::Get()->GetDlgEditDownArrowIcon();
	m_btnDown.SetImgs(pBmpDown, NULL, NULL);
	m_btnDown.SetColors(pSkinMgr->m_clrDlgEditBg.ToCOLORREF(), clrSpinHoverRef, clrSpinHoverRef);
	m_btnDown.SetBgClr(pSkinMgr->m_clrDlgEditBg.ToCOLORREF());

	GetDlgItem(IDC_STATIC_PAGECOUNT)->ShowWindow(SW_HIDE);
	
	GetDlgItem(IDC_STATIC_INSERTAT)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_STATIC_BLANKLOCATION)->ShowWindow(SW_HIDE);
	return TRUE;
	
	
}
void CInsertBlankPagesDlg::OnOK()
{
	m_nCount = GetDlgItemInt(IDC_EDIT_AMOUNT);
	if (m_nCount < 1) {
		m_nCount = 1;
	}

	int nPage = GetDlgItemInt(IDC_EDIT_INSERTAT);
	if (nPage < 1) {
		nPage = 1;
	}
	if (m_nPageCount > 0 && nPage > m_nPageCount) {
		nPage = m_nPageCount;
	}
	m_nPage = nPage;
	m_nLocation = (m_cmbLocation.GetCurSelItem() == 1) ? 1 : 0;
	m_nInsertAt = m_nPage - 1;
	if (m_nLocation == 1) {
		m_nInsertAt += 1;
	}
	CDialogEx::OnOK();
}

BEGIN_MESSAGE_MAP(CInsertBlankPagesDlg, CDialogEx)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_AMOUNT, OnDeltaposAmount)
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(IDC_BTN_UP, OnBnClickedBtnUp)
	ON_BN_CLICKED(IDC_BTN_DWON, OnBnClickedBtnDwon)
	ON_WM_PAINT()

	ON_WM_SIZE()
	ON_WM_NCLBUTTONDOWN()
	ON_WM_NCLBUTTONUP()
	ON_WM_NCRBUTTONUP()
	ON_WM_NCRBUTTONDOWN()
	ON_WM_NCMOUSEMOVE()
	ON_WM_NCMOUSEHOVER()
	ON_WM_NCMOUSELEAVE()
	ON_WM_NCLBUTTONDBLCLK()
	ON_WM_NCCREATE()
	ON_WM_NCPAINT()
	ON_WM_NCCALCSIZE()
	ON_WM_NCACTIVATE()
	ON_WM_NCHITTEST()
END_MESSAGE_MAP()

HBRUSH CInsertBlankPagesDlg::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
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
void CInsertBlankPagesDlg::DrawSpinBound(CDC* pDC, CAmdEdt_Edit& edt, CAmdEdt_ImgBtn& btn)
{
	CRect rcR, rcUp;
	edt.GetWindowRect(&rcR);
	btn.GetWindowRect(&rcUp);
	ScreenToClient(&rcR);
	ScreenToClient(&rcUp);
	CRect rcBound = rcR;
	rcBound.right = rcUp.right;
	rcBound.InflateRect(2, 2);
	rcBound.right += 2;
	pDC->FillSolidRect(&rcBound, CSkinMgr::Get()->m_clrDlgBg.ToCOLORREF());
	{
		
		
		CRgn rgn;
		rgn.CreateRoundRectRgn(rcBound.left, rcBound.top, rcBound.right, rcBound.bottom, 6, 6);
		CBrush br;
		br.CreateSolidBrush(edt.GetBgColor());
		pDC->FillRgn(&rgn, &br);
		br.DeleteObject();
		rgn.DeleteObject();

		CBrush* pOldBr = (CBrush*)pDC->SelectStockObject(NULL_BRUSH);
		CPen pen;
		pen.CreatePen(PS_SOLID, 1, edt.GetBorderColor());
		CPen* pOldPen = pDC->SelectObject(&pen);
		pDC->RoundRect(&rcBound, CPoint(6, 6));
		pDC->SelectObject(pOldPen);
		pDC->SelectObject(pOldBr);
	}
}
void CInsertBlankPagesDlg::OnPaint()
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
	CSkinMgr::FilleRect(g, rcClient, pSkinMgr->m_clrDlgBg);
	
	

	UINT uStcs2[3] = { IDC_STATIC_PAGECOUNT, IDC_STATIC_INSERTAT, IDC_STATIC_BLANKLOCATION };
	int n = sizeof(uStcs2) / sizeof(UINT);
	for (int i = 0; i < n; i++) {
		CRect rc;
		GetDlgItem(uStcs2[i])->GetWindowRect(&rc);
		ScreenToClient(&rc);
		CString cs;
		GetDlgItemText(uStcs2[i], cs);
		CSkinMgr::FilleRect(g, rc, pSkinMgr->m_clrDlgBg);
		RectF rf; rf.X = rc.left; rf.Width = rc.Width(); rf.Y = rc.top; rf.Height = rc.Height();
		CSkinMgr::DrawText(g, cs, rf, FALSE, TRUE, TRUE,
			pSkinMgr->m_clrText91, pSkinMgr->m_csFontMain, 12 * 0.75f, FontStyleRegular);
	}
	
	
	{
		int y = rcClient.top;
		CSkinMgr::DrawLine(g, pSkinMgr->m_clrDlgTitleSep, 2, rcClient.left, y, rcClient.right, y);
	}
	{
		DrawSpinBound(&memDC, m_edtPages, m_btnUp);

		CRect rcEdit;
		m_edtInsertAt.GetWindowRect(&rcEdit);
		ScreenToClient(&rcEdit);
		rcEdit.InflateRect(2, 2);
		Gdiplus::Color clrBorder;
		clrBorder.SetFromCOLORREF(m_edtInsertAt.GetBorderColor());
		Gdiplus::Color clrFill;
		clrFill.SetFromCOLORREF(m_edtInsertAt.GetBgColor());
		CSkinMgr::DrawRoundRect(g, rcEdit, 6, 1, clrBorder, TRUE, clrFill);
	}

	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	memBmp.DeleteObject();
	memDC.DeleteDC();
}

void CInsertBlankPagesDlg::OnDestroy()
{
	if (m_hBgBrush) {
		::DeleteObject(m_hBgBrush);
		m_hBgBrush = NULL;
	}
	
	CDialogEx::OnDestroy();
}


void CInsertBlankPagesDlg::OnDeltaposAmount(NMHDR* pNMHDR, LRESULT* pResult)
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	
	m_nCount = GetDlgItemInt(IDC_EDIT_AMOUNT) + pNMUpDown->iDelta;
	if (m_nCount < 1) {
		m_nCount = 1;
	}
	SetDlgItemInt(IDC_EDIT_AMOUNT, m_nCount);

}

void CInsertBlankPagesDlg::OnBnClickedBtnUp() {
	NM_UPDOWN nm;
	nm.iDelta = 1;
	OnDeltaposAmount((NMHDR*)&nm, NULL);
}
void CInsertBlankPagesDlg::OnBnClickedBtnDwon() {
	NM_UPDOWN nm;
	nm.iDelta = -1;
	OnDeltaposAmount((NMHDR*)&nm, NULL);
}

LRESULT CInsertBlankPagesDlg::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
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
void CInsertBlankPagesDlg::OnNcPaint()
{
	
	CWindowDC dc(this);

	CDC MemDC;
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	
	CRect rcWindow;
	GetWindowRect(&rcWindow);
	rcWindow.OffsetRect(-rcWindow.left, -rcWindow.top);


	CRect rcClient;
	GetClientRect(&rcClient);

	
	rcClient.OffsetRect(m_nFrameWidth, m_nTitleHeight);
	dc.ExcludeClipRect(rcClient.left, rcClient.top,
		rcClient.right, rcClient.bottom);


	MemDC.CreateCompatibleDC(&dc);

	CBitmap bmp;
	bmp.CreateCompatibleBitmap(&dc, rcWindow.Width(), rcWindow.Height());
	CBitmap* pOldBmp = MemDC.SelectObject(&bmp);
	MemDC.SetBkMode(TRANSPARENT);


	Gdiplus::Graphics graphics(MemDC.GetSafeHdc());
	graphics.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	pWinDC->Attach(MemDC.GetSafeHdc());


	RectF destRect;
	SolidBrush br_bg(CSkinMgr::Get()->m_clrDlgTitleBarBg);

	destRect.X = 0;
	destRect.Y = 0;
	destRect.Width = rcWindow.Width();
	destRect.Height = rcWindow.Height();
	graphics.FillRectangle(&br_bg, destRect);
	
	
	
		
	{
		CString csTitle;
		GetWindowText(csTitle);
		CRect rcText(rcWindow.left + 32, rcWindow.top + m_nFrameWidth, rcWindow.right, rcWindow.top + m_nFrameWidth + m_nTitleHeight);
		
		RectF rf; rf.X = rcText.left; rf.Width = rcText.Width();
		rf.Y = rcText.top; rf.Height = rcText.Height();
		CSkinMgr::DrawText(graphics, csTitle, rf, FALSE, TRUE, TRUE, pSkinMgr->m_clrText36,
			pSkinMgr->m_csFontMain, 14 * 0.75f, FontStyleBold);
	}
	
	{
		CSkinMgr::DrawRoundRect(graphics, rcWindow, 6, 1, CSkinMgr::Get()->m_clrDlgBlockBorder.ToCOLORREF(), FALSE, 0);
	}
	
	{
		int nMargin = 20;
		int nBtnSize = 24;
		m_rcCloseBtn = CRect(rcWindow.right - nMargin - nBtnSize, rcWindow.top - 5, rcWindow.right - nMargin, rcWindow.top + nBtnSize - 5);
		int nTitleHeight = m_nFrameWidth * 2 + m_nTitleHeight;
		int dy = (nTitleHeight - m_rcCloseBtn.Height()) / 2;
		if (dy > 0) {
			m_rcCloseBtn.OffsetRect(0, dy);
		}
		COLORREF clrbg = m_bHoverCloseBtn ? CSkinMgr::Get()->m_clrDlgBtnHov.ToCOLORREF() : CSkinMgr::Get()->m_clrDlgBg.ToCOLORREF();
		CPen pen;
		pen.CreatePen(PS_SOLID, 1, clrbg);
		CPen* pOldPen = MemDC.SelectObject(&pen);
		CBrush br;
		br.CreateSolidBrush(clrbg);
		CBrush* pOldBr = (CBrush*)MemDC.SelectObject(&br);
		MemDC.RoundRect(&m_rcCloseBtn, CPoint(6, 6));

		
		CRect rcInner = m_rcCloseBtn;
		rcInner.DeflateRect(6, 6);
		Point pt1, pt2, pt3, pt4;
		pt1.X = rcInner.left; pt1.Y = rcInner.top;
		pt2.X = rcInner.right; pt2.Y = rcInner.bottom;
		pt3.X = rcInner.left; pt3.Y = rcInner.bottom;
		pt4.X = rcInner.right; pt4.Y = rcInner.top;

		Pen p2(m_bHoverCloseBtn ? CSkinMgr::Get()->m_clrDlgCloseBtnHov : CSkinMgr::Get()->m_clrDlgCloseBtn, 2);
		graphics.DrawLine(&p2, pt1, pt2);
		graphics.DrawLine(&p2, pt3, pt4);

		MemDC.SelectObject(pOldPen);
		MemDC.SelectObject(pOldBr);
		pen.DeleteObject();
		br.DeleteObject();
	}
	










	dc.BitBlt(0, 0, rcWindow.Width(), rcWindow.Height(), &MemDC, 0, 0, SRCCOPY);

	pWinDC->Release();
	dc.SelectClipRgn(NULL);
	if (pOldBmp) {
		MemDC.SelectObject(pOldBmp);
	}
	bmp.DeleteObject();
	MemDC.DeleteDC();

}

void CInsertBlankPagesDlg::OnNcCalcSize(BOOL bCalcValidRects, NCCALCSIZE_PARAMS* lpncsp)
{
	

	if (bCalcValidRects) {

		CRect& rc = (CRect&)lpncsp->rgrc[0];
		rc.top += m_nTitleHeight;
		
		
		
		rc.left += m_nFrameWidth;
		rc.bottom -= m_nFrameWidth;
		rc.right -= m_nFrameWidth;
	}

}
LRESULT CInsertBlankPagesDlg::OnNcHitTest(CPoint point)
{
	CRect rtButton;
	CRect rcWindow;
	GetWindowRect(&rcWindow);
	CPoint pt = point;
	pt.x -= rcWindow.left;
	pt.y -= rcWindow.top;

	if (m_rcCloseBtn.PtInRect(pt)) {
		return HTCLOSE;
	}

	return CDialogEx::OnNcHitTest(point);
}



BOOL CInsertBlankPagesDlg::OnNcActivate(BOOL bActive)
{
	OnNcPaint();
	return TRUE;
}

void CInsertBlankPagesDlg::OnNcLButtonDblClk(UINT nHitTest, CPoint point)
{

}

void CInsertBlankPagesDlg::OnNcLButtonDown(UINT nHitTest, CPoint point)
{
	CRect rtButton;
	CRect rcWindow;
	GetWindowRect(&rcWindow);
	CPoint pt = point;
	pt.x -= rcWindow.left;
	pt.y -= rcWindow.top;



	if (nHitTest >= HTLEFT && nHitTest <= HTBOTTOMRIGHT || nHitTest == HTCAPTION) {
		m_bNcLBtnDown = TRUE;
		CDialogEx::OnNcLButtonDown(nHitTest, point);
		return;
	}
	
}

void CInsertBlankPagesDlg::OnNcLButtonUp(UINT nHitTest, CPoint point)
{
	CRect rtButton;
	CRect rcWindow;
	GetWindowRect(&rcWindow);
	CPoint pt = point;
	pt.x -= rcWindow.left;
	pt.y -= rcWindow.top;

	if (m_rcCloseBtn.PtInRect(pt)) {
		m_bNcLBtnDown = FALSE;
		SendMessage(WM_SYSCOMMAND, SC_CLOSE, 0);
	}
	m_bNcLBtnDown = FALSE;
	CDialogEx::OnNcLButtonUp(nHitTest, point);


}
void CInsertBlankPagesDlg::OnNcRButtonDown(UINT nHitTest, CPoint point)
{
	CRect rtButton;
	CRect rcWindow;
	GetWindowRect(&rcWindow);
	CPoint pt = point;
	pt.x -= rcWindow.left;
	pt.y -= rcWindow.top;

	CDialogEx::OnNcRButtonDown(nHitTest, point);
}
void CInsertBlankPagesDlg::OnNcRButtonUp(UINT nHitTest, CPoint point)
{
	CDialogEx::OnNcRButtonUp(nHitTest, point);
}
void CInsertBlankPagesDlg::OnNcMouseMove(UINT nHitTest, CPoint point)
{
	if (!m_bNCTracking) {
		TRACKMOUSEEVENT tme;
		tme.cbSize = sizeof(tme);
		tme.hwndTrack = m_hWnd;
		tme.dwFlags = TME_NONCLIENT | TME_HOVER | TME_LEAVE;
		tme.dwHoverTime = 1;
		m_bNCTracking = _TrackMouseEvent(&tme);
	}

	if (nHitTest >= HTLEFT && nHitTest <= HTBOTTOMRIGHT ||
		nHitTest == HTCAPTION) {
		CDialogEx::OnNcMouseMove(nHitTest, point);

	}

	CRect rtButton;
	CRect rcWindow;
	GetWindowRect(&rcWindow);
	point.x -= rcWindow.left;
	point.y -= rcWindow.top;
	if (!m_bHoverCloseBtn) {
		if (m_rcCloseBtn.PtInRect(point)) {
			m_bHoverCloseBtn = TRUE;
			OnNcPaint();
		}
	}
	else {
		if (!m_rcCloseBtn.PtInRect(point)) {
			m_bHoverCloseBtn = FALSE;
			OnNcPaint();
		}
	}


	if (m_bNcLBtnDown)
		OnNcPaint();
}

void CInsertBlankPagesDlg::OnNcMouseHover(UINT nFlags, CPoint point)
{
	m_bNCHovering = TRUE;
}

void CInsertBlankPagesDlg::OnNcMouseLeave()
{
	m_bNCTracking = FALSE;
	m_bNCHovering = FALSE;
	m_bNcLBtnDown = FALSE;

	m_bHoverCloseBtn = FALSE;
	OnNcPaint();
}


BOOL CInsertBlankPagesDlg::OnNcCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (!CDialogEx::OnNcCreate(lpCreateStruct))
		return FALSE;
	InitTitleBar();

	return TRUE;
}
void CInsertBlankPagesDlg::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);
	if (nType != SIZE_MINIMIZED && nType != SIZE_MAXHIDE) {
		










	}

	if (nType == SIZE_MAXIMIZED ||
		nType == SIZE_RESTORED) {
		OnNcPaint();
	}
}
void CInsertBlankPagesDlg::InitTitleBar()
{
	m_nTitleHeight = 50;
	m_nFrameWidth = ::GetSystemMetrics(SM_CXFRAME);
	m_bNCHovering = FALSE;
	m_bNCTracking = FALSE;
	m_bNcLBtnDown = FALSE;
	
}






































