


#include "pch.h"
#include "AmindPDF.h"
#include "SplitPDFDlg.h"
#include "afxdialogex.h"
#include "Utilities.h"
#include "Amd_Language.h"
#include "SkinMgr/SkinMgr.h"
#include "ui_style.h"





IMPLEMENT_DYNAMIC(CSplitPDFDlg, CDialogEx)

CSplitPDFDlg::CSplitPDFDlg(CWnd* pParent )
	: CDialogEx(IDD_SLPITPDF, pParent)
{
	m_nSplitType = 0;
	m_bShowApplytoMultiple = FALSE;
	m_nMaxPage = 1;
	m_nMaxMB = 1;

	m_hBgBrush = NULL;
	m_bHoverCloseBtn = FALSE;
	m_nTitleHeight = 42;
	m_nFrameWidth = 4;
	m_bNCHovering = FALSE;
	m_bNCTracking = FALSE;
	m_bNcLBtnDown = FALSE;
	m_bHasBookmark = TRUE;
}

CSplitPDFDlg::~CSplitPDFDlg()
{
}

void CSplitPDFDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_EDIT_MAXPAGES, m_editMaxPages);
	DDX_Control(pDX, IDC_EDIT_MAXMB, m_editMaxMB);

	DDX_Control(pDX, IDC_RADIO_NUMBEROFPAGES, m_rdoPages);
	DDX_Control(pDX, IDC_RADIO_FILSESIZE, m_rdoSize);
	DDX_Control(pDX, IDC_RADIO_BOOKMARK, m_rdoBM);

	DDX_Control(pDX, IDC_BTN_PAGEUP, m_btnPagesUp);
	DDX_Control(pDX, IDC_BTN_PAGEDWON, m_btnPagesDown);
	DDX_Control(pDX, IDC_BTN_MBUP, m_btnSizeUp);
	DDX_Control(pDX, IDC_BTN_MBDWON, m_btnSizeDown);

	DDX_Control(pDX, IDC_BUTTON_OUTPUT, m_btnOutput);

	DDX_Control(pDX, IDOK, m_btnOK);
	DDX_Control(pDX, IDCANCEL, m_btnCancel);
}

BEGIN_MESSAGE_MAP(CSplitPDFDlg, CDialogEx)
	ON_BN_CLICKED(IDC_BUTTON_OUTPUT, &CSplitPDFDlg::OnBnClickedButtonOutput)
	
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_MAXPAGES, OnDeltaposMaxPages)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_MAXMB, OnDeltaposMaxMB)
	ON_BN_CLICKED(IDC_RADIO_NUMBEROFPAGES, &CSplitPDFDlg::OnBnClickedRadioNumberofpages)
	ON_BN_CLICKED(IDC_RADIO_FILSESIZE, &CSplitPDFDlg::OnBnClickedRadioFilsesize)
	ON_BN_CLICKED(IDC_RADIO_BOOKMARK, &CSplitPDFDlg::OnBnClickedRadioBookmark)

	ON_BN_CLICKED(IDC_BTN_PAGEUP, &CSplitPDFDlg::OnBtnPagesUp)
	ON_BN_CLICKED(IDC_BTN_PAGEDWON, &CSplitPDFDlg::OnBtnPagesDown)
	ON_BN_CLICKED(IDC_BTN_MBUP, &CSplitPDFDlg::OnBtnSizeUp)
	ON_BN_CLICKED(IDC_BTN_MBDWON, &CSplitPDFDlg::OnBtnSizeDown)
	
	ON_WM_CTLCOLOR()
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
BOOL CSplitPDFDlg::OnInitDialog()
{
	theApp.EnableWindowRoundedCorners(GetSafeHwnd(), DWMWCP_ROUND_A);
	CDialogEx::OnInitDialog();
	CSkinMgr::SetDlgOkCancelBtnsColor(&m_btnOK, &m_btnCancel);
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	pSkinMgr->LoadDlgEditArrows();

	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));

	
	
	m_btnOutput.SetBgClr(pSkinMgr->m_clrDlgBg.ToCOLORREF());
	m_btnOutput.SetColors(pSkinMgr->m_clrDlgBg.ToCOLORREF(),
		pSkinMgr->m_clrDlgBg.ToCOLORREF(), pSkinMgr->m_clrDlgBg.ToCOLORREF());
	m_btnOutput.SetBorderColors(pSkinMgr->m_clrDlgEditBorder.ToCOLORREF(),
		pSkinMgr->m_clrDlgEditBorderHov.ToCOLORREF(), pSkinMgr->m_clrDlgEditBorder.ToCOLORREF());
	m_btnOutput.SetTitleFont(theApp.GetDlgFont());
	m_btnOutput.SetTextColors(pSkinMgr->m_clrText36.ToCOLORREF(), pSkinMgr->m_clrText36.ToCOLORREF());

	CAmdEdt_ImgBtn* arrBtns[] = { &m_btnPagesDown,&m_btnPagesUp,&m_btnSizeDown,&m_btnSizeUp };
	
	Gdiplus::Color clrSpinHover = CSkinMgr::MixColor(pSkinMgr->m_clrDlgEditBg, pSkinMgr->m_clrText36, 0.14f);
	COLORREF clrSpinHoverRef = clrSpinHover.ToCOLORREF();
	for (int i = 0; i < sizeof(arrBtns) / sizeof(CAmdEdt_ImgBtn*); i++) {
		IPDF_DIBitmap* pBmp = ((i%2) == 0) ? CSkinMgr::Get()->GetDlgEditDownArrowIcon(): CSkinMgr::Get()->GetDlgEditUpArrowIcon();
		arrBtns[i]->SetImgs(pBmp, NULL, NULL);
		arrBtns[i]->SetColors(pSkinMgr->m_clrDlgEditBg.ToCOLORREF(), clrSpinHoverRef, clrSpinHoverRef);
		arrBtns[i]->SetBgClr(pSkinMgr->m_clrDlgEditBg.ToCOLORREF());
		arrBtns[i]->SetColdColors(pSkinMgr->m_clrDlgEditBgCold.ToCOLORREF());
	}

	m_editMaxPages.SetVCenterText(FALSE);
	m_editMaxPages.SetHCenterText(FALSE);
	m_editMaxPages.EnableWindow(TRUE);
	m_editMaxPages.SetClrNC(pSkinMgr->m_clrDlgEditBg.ToCOLORREF(), pSkinMgr->m_clrDlgEditBgCold.ToCOLORREF());
	m_editMaxPages.SetParentDrawnBorder();
	m_editMaxMB.SetVCenterText(FALSE);
	m_editMaxMB.SetHCenterText(FALSE);
	m_editMaxMB.EnableWindow(TRUE);
	m_editMaxMB.SetClrNC(pSkinMgr->m_clrDlgEditBg.ToCOLORREF(), pSkinMgr->m_clrDlgEditBgCold.ToCOLORREF());
	m_editMaxMB.SetParentDrawnBorder();

	
	CAmdEdt_RadioBtn* rdos[3] = { &m_rdoPages,&m_rdoSize,&m_rdoBM };
	for (int i = 0; i < sizeof(rdos) / sizeof(CAmdEdt_RadioBtn*); i++) {
		rdos[i]->SetBgClr(pSkinMgr->m_clrDlgBg);
		rdos[i]->LoadColorsFromSkinMgr();
	}
	
	for (int i = 0; i < sizeof(rdos) / sizeof(CAmdEdt_RadioBtn*); i++) {
		for (int j = 0; j < sizeof(rdos) / sizeof(CAmdEdt_RadioBtn*); j++) {
			if (i == j) continue;
			rdos[i]->AddSibling(rdos[j]);
		}
	}
	m_rdoPages.SetCheck(BST_CHECKED);
	SetDlgItemInt(IDC_EDIT_MAXPAGES, 1);
	m_editMaxMB.EnableWindow(FALSE);
	m_btnSizeUp.EnableWindow(FALSE);
	m_btnSizeDown.EnableWindow(FALSE);
	if (!m_bHasBookmark) {
		m_rdoBM.EnableWindow(FALSE);
	}

	UINT uStcs[] = { IDC_STATIC_SPLITMODE,IDC_STATIC_MAXPAGE,IDC_STATIC_MAXSIZE };
	for (int i = 0; i < sizeof(uStcs) / sizeof(UINT); i++) {
		GetDlgItem(uStcs[i])->ShowWindow(SW_HIDE);
	}
	
	return TRUE;
}
void CSplitPDFDlg::OnOK()
{
	CString cs;
	m_editMaxPages.GetWindowText(cs);
	m_nMaxPage = _wtoi(cs);
	m_editMaxMB.GetWindowText(cs);
	m_nMaxMB = _wtof(cs);
	CDialogEx::OnOK();
}


HBRUSH CSplitPDFDlg::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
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

void CSplitPDFDlg::OnBtnPagesUp()
{
	NM_UPDOWN nm;
	nm.iDelta = -1;
	OnDeltaposMaxPages((NMHDR*)&nm, NULL);
}
void CSplitPDFDlg::OnBtnPagesDown()
{
	NM_UPDOWN nm;
	nm.iDelta = 1;
	OnDeltaposMaxPages((NMHDR*)&nm, NULL);
}
void CSplitPDFDlg::OnBtnSizeUp()
{
	NM_UPDOWN nm;
	nm.iDelta = -1;
	OnDeltaposMaxMB((NMHDR*)&nm, NULL);
}
void CSplitPDFDlg::OnBtnSizeDown()
{
	NM_UPDOWN nm;
	nm.iDelta = 1;
	OnDeltaposMaxMB((NMHDR*)&nm, NULL);
}
void CSplitPDFDlg::OnDeltaposMaxPages(NMHDR* pNMHDR, LRESULT* pResult) {
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	
	int nValue = GetDlgItemInt(IDC_EDIT_MAXPAGES) - pNMUpDown->iDelta;
	if (nValue < 1) {
		nValue = 1;
	}
	
	SetDlgItemInt(IDC_EDIT_MAXPAGES, nValue);
}
void CSplitPDFDlg::OnDeltaposMaxMB(NMHDR* pNMHDR, LRESULT* pResult)
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	CString cs;
	m_editMaxMB.GetWindowText(cs);
	float f = _wtof(cs);
	float size = f - pNMUpDown->iDelta;
	if (size < 1.00f) {
		size = 1.00f;
	}
	CString csV;
	csV.Format(L"%.2f", size);
	SetDlgItemText(IDC_EDIT_MAXMB, csV);
	
}

void CSplitPDFDlg::OnBnClickedButtonOutput()
{
	m_outputDlg.m_nSplitType = m_nSplitType;
	m_outputDlg.m_bHasBookmark = m_bHasBookmark;
	m_outputDlg.DoModal();

}


void CSplitPDFDlg::OnBnClickedButtonMultiple()
{
	
}


void CSplitPDFDlg::OnBnClickedRadioNumberofpages()
{
	m_nSplitType = 0;

	GetDlgItem(IDC_EDIT_MAXPAGES)->EnableWindow(TRUE);
	m_btnPagesUp.EnableWindow(TRUE);
	m_btnPagesDown.EnableWindow(TRUE);

	GetDlgItem(IDC_EDIT_MAXMB)->EnableWindow(FALSE);


	m_btnSizeUp.EnableWindow(FALSE);
	m_btnSizeDown.EnableWindow(FALSE);
}


void CSplitPDFDlg::OnBnClickedRadioFilsesize()
{
	m_nSplitType = 1;
	GetDlgItem(IDC_EDIT_MAXPAGES)->EnableWindow(FALSE);
	m_btnPagesUp.EnableWindow(FALSE);
	m_btnPagesDown.EnableWindow(FALSE);

	GetDlgItem(IDC_EDIT_MAXMB)->EnableWindow(TRUE);
	SetDlgItemInt(IDC_EDIT_MAXMB, 1);
	m_btnSizeUp.EnableWindow(TRUE);
	m_btnSizeDown.EnableWindow(TRUE);
}


void CSplitPDFDlg::OnBnClickedRadioBookmark()
{
	m_nSplitType = 2;
	GetDlgItem(IDC_EDIT_MAXPAGES)->EnableWindow(FALSE);
	m_btnPagesUp.EnableWindow(FALSE);
	m_btnPagesDown.EnableWindow(FALSE);
	GetDlgItem(IDC_EDIT_MAXMB)->EnableWindow(FALSE);
	m_btnSizeUp.EnableWindow(FALSE);
	m_btnSizeDown.EnableWindow(FALSE);
}

void CSplitPDFDlg::OnPaint()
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
	

	UINT uStcs[] = { IDC_STATIC_SPLITMODE,IDC_STATIC_MAXPAGE,IDC_STATIC_MAXSIZE };
	for (int i = 0; i < sizeof(uStcs) / sizeof(UINT); i++) {
		CRect rc;
		GetDlgItem(uStcs[i])->GetWindowRect(&rc);
		ScreenToClient(&rc);
		CString cs;
		GetDlgItemText(uStcs[i], cs);
		CSkinMgr::FilleRect(g, rc, pSkinMgr->m_clrDlgBg);
		RectF rf; rf.X = rc.left; rf.Width = rc.Width(); rf.Y = rc.top; rf.Height = rc.Height();
		CSkinMgr::DrawText(g, cs, rf, FALSE, TRUE, TRUE,
			pSkinMgr->m_clrText91, pSkinMgr->m_csFontMain, 
			12 * 0.75f, FontStyleRegular, i > 0);
	}

	
	{
		int y = rcClient.top;
		CSkinMgr::DrawLine(g, pSkinMgr->m_clrDlgTitleSep, 2, rcClient.left, y, rcClient.right, y);
	}
	{
		
		CAmdEdt_ImgBtn* arrBtns[] = { &m_btnPagesUp,&m_btnSizeUp};
		CAmdEdt_Edit* arrEdts[] = { &m_editMaxPages, &m_editMaxMB};
		
		int n = sizeof(arrEdts) / sizeof(CAmdEdt_Edit*);
		for (int i = 0; i < n; i++) {
			CRect rcEdit;
			arrEdts[i]->GetWindowRect(&rcEdit);
			ScreenToClient(&rcEdit);
			CRect rcBtn;
			arrBtns[i]->GetWindowRect(&rcBtn);
			ScreenToClient(&rcBtn);
			rcEdit.UnionRect(rcEdit, rcBtn);

			rcEdit.InflateRect(2, 2);
			Gdiplus::Color clrBorder;
			clrBorder.SetFromCOLORREF(arrEdts[i]->GetBorderColor());
			Gdiplus::Color clrFill;
			clrFill.SetFromCOLORREF(arrEdts[i]->GetBgColor());
			CSkinMgr::DrawRoundRect(g, rcEdit, 6, 1, clrBorder, TRUE, clrFill);

			
			
		}
	}
	
	CAmdEdt_RadioBtn* arrRdo[] = { &m_rdoPages, &m_rdoSize,&m_rdoBM };
	CRect rcBtn;
	m_btnPagesUp.GetWindowRect(&rcBtn);
	ScreenToClient(&rcBtn);
	int n = sizeof(arrRdo) / sizeof(CAmdEdt_RadioBtn*);
	for (int i = 0; i < n; i++) {
		if (i > 0) {
			CRect rcRdo;
			arrRdo[i - 1]->GetWindowRect(&rcRdo);
			ScreenToClient(&rcRdo);
			CRect rc;
			arrRdo[i]->GetWindowRect(&rc);
			ScreenToClient(&rc);
			int x = rcRdo.left;
			int y = rcRdo.bottom + (rc.top - rcRdo.bottom) / 2;
			int r = rcBtn.right;
			CSkinMgr::DrawLine(g, pSkinMgr->m_clrDlgSep, 1, x, y, r, y);
		}
	}
	

	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	memBmp.DeleteObject();
	memDC.DeleteDC();
}

void CSplitPDFDlg::OnDestroy()
{
	if (m_hBgBrush) {
		::DeleteObject(m_hBgBrush);
		m_hBgBrush = NULL;
	}
	CDialogEx::OnDestroy();
}

LRESULT CSplitPDFDlg::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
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
void CSplitPDFDlg::OnNcPaint()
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

void CSplitPDFDlg::OnNcCalcSize(BOOL bCalcValidRects, NCCALCSIZE_PARAMS* lpncsp)
{
	

	if (bCalcValidRects) {

		CRect& rc = (CRect&)lpncsp->rgrc[0];
		rc.top += m_nTitleHeight;
		
		
		
		rc.left += m_nFrameWidth;
		rc.bottom -= m_nFrameWidth;
		rc.right -= m_nFrameWidth;
	}

}
LRESULT CSplitPDFDlg::OnNcHitTest(CPoint point)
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



BOOL CSplitPDFDlg::OnNcActivate(BOOL bActive)
{
	OnNcPaint();
	return TRUE;
}

void CSplitPDFDlg::OnNcLButtonDblClk(UINT nHitTest, CPoint point)
{

}

void CSplitPDFDlg::OnNcLButtonDown(UINT nHitTest, CPoint point)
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

void CSplitPDFDlg::OnNcLButtonUp(UINT nHitTest, CPoint point)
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
void CSplitPDFDlg::OnNcRButtonDown(UINT nHitTest, CPoint point)
{
	CRect rtButton;
	CRect rcWindow;
	GetWindowRect(&rcWindow);
	CPoint pt = point;
	pt.x -= rcWindow.left;
	pt.y -= rcWindow.top;

	CDialogEx::OnNcRButtonDown(nHitTest, point);
}
void CSplitPDFDlg::OnNcRButtonUp(UINT nHitTest, CPoint point)
{
	CDialogEx::OnNcRButtonUp(nHitTest, point);
}
void CSplitPDFDlg::OnNcMouseMove(UINT nHitTest, CPoint point)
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

void CSplitPDFDlg::OnNcMouseHover(UINT nFlags, CPoint point)
{
	m_bNCHovering = TRUE;
}

void CSplitPDFDlg::OnNcMouseLeave()
{
	m_bNCTracking = FALSE;
	m_bNCHovering = FALSE;
	m_bNcLBtnDown = FALSE;

	m_bHoverCloseBtn = FALSE;
	OnNcPaint();
}


BOOL CSplitPDFDlg::OnNcCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (!CDialogEx::OnNcCreate(lpCreateStruct))
		return FALSE;
	InitTitleBar();

	return TRUE;
}
void CSplitPDFDlg::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);
	if (nType != SIZE_MINIMIZED && nType != SIZE_MAXHIDE) {
		










	}

	if (nType == SIZE_MAXIMIZED ||
		nType == SIZE_RESTORED) {
		OnNcPaint();
	}
}
void CSplitPDFDlg::InitTitleBar()
{
	m_nTitleHeight = 50;
	m_nFrameWidth = ::GetSystemMetrics(SM_CXFRAME);
	m_bNCHovering = FALSE;
	m_bNCTracking = FALSE;
	m_bNcLBtnDown = FALSE;
	
}









































