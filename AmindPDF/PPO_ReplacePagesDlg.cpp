


#include "pch.h"
#include "AmindPDF.h"
#include "PPO_ReplacePagesDlg.h"
#include "afxdialogex.h"
#include "Amd_Language.h"
#include "PasswordProtectionDlg.h"
#include "online/online.h"
#include "Utilities.h"
#include "dlgs_prompt.h"
#include "SkinMgr/SkinMgr.h"




IMPLEMENT_DYNAMIC(CReplacePagesDlg, CDialogEx)

CReplacePagesDlg::CReplacePagesDlg(CWnd* pParent )
	: CDialogEx(IDD_REPLACE, pParent)
{
	m_nOrgFrom = 0;
	m_nOrgTo = 0;
	m_nOrgCount = 0;
	m_csOrgFile = L"";

	m_nReplaceFrom = 0;
	m_nReplaceTo = 0;;
	m_nReplaceCount = 0;
	m_csReplaceFile = L"";

	m_bHoverCloseBtn = FALSE;
	m_nTitleHeight = 42;
	m_nFrameWidth = 4;
	m_bNCHovering = FALSE;
	m_bNCTracking = FALSE;
	m_bNcLBtnDown = FALSE;

	m_hBgBrush = NULL;
	m_pBmpBrows = NULL;

}

CReplacePagesDlg::~CReplacePagesDlg()
{
}

void CReplacePagesDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDOK, m_btnOK);
	DDX_Control(pDX, IDCANCEL, m_btnCancel);
	DDX_Control(pDX, IDC_EDIT_ORG_FROM, m_edtReplaceFrom);
	DDX_Control(pDX, IDC_EDIT_ORG_TO, m_edtReplaceTo);
	DDX_Control(pDX, IDC_EDIT_REPLACE_FROM, m_edtSrcFrom);
	DDX_Control(pDX, IDC_EDIT_REPLACE_TO, m_edtSrcTo);
	DDX_Control(pDX, IDC_EDIT_SCRFILE, m_edtSrcFile);

	DDX_Control(pDX, IDC_BTN_REPLACEFROMUP, m_btnReplaceFromUp);
	DDX_Control(pDX, IDC_BTN_REPLACEFROMDWON, m_btnReplaceFromDown);
	DDX_Control(pDX, IDC_BTN_REPLACETOUP, m_btnReplaceToUp);
	DDX_Control(pDX, IDC_BTN_REPLACETODWON, m_btnReplaceToDown);
	DDX_Control(pDX, IDC_BTN_SRCFROMUP, m_btnSrcFromUp);
	DDX_Control(pDX, IDC_BTN_SRCFROMDWON, m_btnSrcFromDown);
	DDX_Control(pDX, IDC_BTN_SRCTOUP, m_btnSrcToUp);
	DDX_Control(pDX, IDC_BTN_SRCTODWON, m_btnSrcToDown);

	DDX_Control(pDX, IDC_BTN_BROWS, m_btnBrows);
}


BEGIN_MESSAGE_MAP(CReplacePagesDlg, CDialogEx)

	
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

	ON_BN_CLICKED(IDC_BTN_REPLACEFROMUP, OnBtnReplaceFromUp)
	ON_BN_CLICKED(IDC_BTN_REPLACEFROMDWON, OnBtnReplaceFromDown)
	ON_BN_CLICKED(IDC_BTN_REPLACETOUP, OnBtnReplaceToUp)
	ON_BN_CLICKED(IDC_BTN_REPLACETODWON, OnBtnReplaceToDown)
	ON_BN_CLICKED(IDC_BTN_SRCFROMUP, OnBtnSrcFromUp)
	ON_BN_CLICKED(IDC_BTN_SRCFROMDWON, OnBtnSrcFromDown)
	ON_BN_CLICKED(IDC_BTN_SRCTOUP, OnBtnSrcToUp)
	ON_BN_CLICKED(IDC_BTN_SRCTODWON, OnBtnSrcToDown)
	ON_BN_CLICKED(IDC_BTN_BROWS, OnBtnBrows)
END_MESSAGE_MAP()


HBRUSH CReplacePagesDlg::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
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


BOOL CReplacePagesDlg::OnInitDialog()
{
	theApp.EnableWindowRoundedCorners(GetSafeHwnd(), DWMWCP_ROUND_A);

	CDialogEx::OnInitDialog();
	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));

	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CSkinMgr::SetDlgOkCancelBtnsColor(&m_btnOK, &m_btnCancel);
	pSkinMgr->LoadDlgEditArrows();
	CAmdEdt_Edit* arrEdts[] = { &m_edtReplaceFrom, &m_edtReplaceTo, &m_edtSrcFrom, &m_edtSrcTo, &m_edtSrcFile };
	int n = sizeof(arrEdts) / sizeof(CAmdEdt_Edit*);
	for (int i = 0; i < n; i++) {
		arrEdts[i]->SetVCenterText(FALSE);
		arrEdts[i]->SetHCenterText(FALSE);
		
		arrEdts[i]->SetClrNC(pSkinMgr->m_clrDlgEditBg.ToCOLORREF(), pSkinMgr->m_clrDlgEditBgCold.ToCOLORREF());
		
		arrEdts[i]->SetParentDrawnBorder();
		arrEdts[i]->EnableWindow(i<2);
	}
	CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_BROWSFILEBTN);
	m_edtSrcFile.SetTip(csTip);

	CAmdEdt_ImgBtn* arrBtns[] = { &m_btnReplaceFromUp,&m_btnReplaceFromDown,
	&m_btnReplaceToUp,&m_btnReplaceToDown,&m_btnSrcFromUp,&m_btnSrcFromDown, &m_btnSrcToUp,&m_btnSrcToDown };
	n = sizeof(arrBtns) / sizeof(CAmdEdt_ImgBtn*);
	
	
	Gdiplus::Color clrSpinHover = CSkinMgr::MixColor(pSkinMgr->m_clrDlgEditBg, pSkinMgr->m_clrText36, 0.14f);
	COLORREF clrSpinHoverRef = clrSpinHover.ToCOLORREF();
	for (int i = 0; i < n; i++) {
		IPDF_DIBitmap* pBmp = (i%2 == 0) ? CSkinMgr::Get()->GetDlgEditUpArrowIcon(): CSkinMgr::Get()->GetDlgEditDownArrowIcon();
		arrBtns[i]->SetImgs(pBmp, NULL, NULL);
		arrBtns[i]->SetColors(pSkinMgr->m_clrDlgEditBg.ToCOLORREF(), clrSpinHoverRef, clrSpinHoverRef);
		arrBtns[i]->SetBgClr(pSkinMgr->m_clrDlgEditBg.ToCOLORREF());
		arrBtns[i]->SetColdColors(pSkinMgr->m_clrDlgEditBgCold.ToCOLORREF());
		if (i >= 4) {
			arrBtns[i]->EnableWindow(FALSE);
		}
	}
	m_btnBrows.SetBgClr(pSkinMgr->m_clrDlgBg.ToCOLORREF());
	m_btnBrows.SetColors(pSkinMgr->m_clrDlgBtnN.ToCOLORREF(),
		pSkinMgr->m_clrDlgBtnHov.ToCOLORREF(), pSkinMgr->m_clrDlgBtnSel.ToCOLORREF());
	m_pBmpBrows = CSkinMgr::LoadPDFPage(IDR_PDF_DLG_MUTIPLE_ICONS, ICON_MULTIDLG_OPEN, 32, 32);
	m_btnBrows.SetImgs(m_pBmpBrows, NULL, NULL);
	
	SetDlgItemInt(IDC_EDIT_ORG_FROM, m_nOrgFrom + 1);
	SetDlgItemInt(IDC_EDIT_ORG_TO, m_nOrgTo + 1);
	SetDlgItemInt(IDC_EDIT_REPLACE_FROM, m_nReplaceFrom + 1);
	SetDlgItemInt(IDC_EDIT_REPLACE_TO, m_nReplaceTo + 1);
	CString csCount;
	csCount.Format(L"%d", m_nOrgCount);
	SetDlgItemText(IDC_STATIC_ORG_COUNT, csCount);

	SetDlgItemText(IDC_STATIC_ORGFILE, m_csOrgFile);
	
	GetDlgItem(IDC_EDIT_REPLACE_FROM)->EnableWindow(FALSE);
	GetDlgItem(IDC_EDIT_REPLACE_TO)->EnableWindow(FALSE);
	

	UINT uStcs[2] = { IDC_STATIC_TOREPLAFE,IDC_STATIC_REPLACEFROM };
	n = sizeof(uStcs) / sizeof(UINT);
	for (int i = 0; i < n; i++) {
		GetDlgItem(uStcs[i])->ShowWindow(SW_HIDE);
	}
	UINT uStcs2[] = { IDC_STATIC_REPLACERANGE,IDC_STATIC_TO1,IDC_STATIC_OF1,IDC_STATIC_ORG_COUNT,
	IDC_STATIC_IN,IDC_STATIC_ORGFILE,IDC_STATIC_CHOSEFILE,
		IDC_STATIC_PAGERANGE,IDC_STATIC_TO2,IDC_STATIC_OF2, IDC_STATIC_REPLACE_COUNT };
	n = sizeof(uStcs2) / sizeof(UINT);
	for (int i = 0; i < n; i++) {
		GetDlgItem(uStcs2[i])->ShowWindow(SW_HIDE);
	}

	return TRUE;
	
	
}
void CReplacePagesDlg::DrawSpinBound(CDC* pDC, CAmdEdt_Edit& edt, CAmdEdt_ImgBtn& btn)
{
	CRect rcR, rcUp;
	edt.GetWindowRect(&rcR);
	btn.GetWindowRect(&rcUp);
	ScreenToClient(&rcR);
	ScreenToClient(&rcUp);
	CRect rcBound = rcR;
	rcBound.right = rcUp.right;
	rcBound.InflateRect(2, 2);
	pDC->FillSolidRect(&rcBound, CSkinMgr::Get()->m_clrDlgBg.ToCOLORREF());
	{
		CRgn rgn;
		rgn.CreateRoundRectRgn(rcBound.left, rcBound.top, rcBound.right, rcBound.bottom, 6, 6);
		CBrush br;
		br.CreateSolidBrush(RGB(255, 255, 255));
		pDC->FillRgn(&rgn, &br);
		br.DeleteObject();
		rgn.DeleteObject();

		CBrush* pOldBr = (CBrush*)pDC->SelectStockObject(NULL_BRUSH);
		CPen pen;
		pen.CreatePen(PS_SOLID, 1, CSkinMgr::Get()->m_clrDlgEditBorder.ToCOLORREF());
		CPen* pOldPen = pDC->SelectObject(&pen);
		pDC->RoundRect(&rcBound, CPoint(6, 6));
		pDC->SelectObject(pOldPen);
		pDC->SelectObject(pOldBr);
	}
}
void CReplacePagesDlg::OnPaint()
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
	


	UINT uStcs[2] = { IDC_STATIC_TOREPLAFE,IDC_STATIC_REPLACEFROM};
	int n = sizeof(uStcs) / sizeof(UINT);
	for (int i = 0; i < n; i++) {
		CRect rc;
		GetDlgItem(uStcs[i])->GetWindowRect(&rc);
		ScreenToClient(&rc);
		CString cs;
		GetDlgItemText(uStcs[i], cs);
		CSkinMgr::FilleRect(g, rc, pSkinMgr->m_clrDlgBg);
		RectF rf; rf.X = rc.left; rf.Width = rc.Width(); rf.Y = rc.top; rf.Height = rc.Height();
		CSkinMgr::DrawText(g, cs, rf, FALSE, TRUE, TRUE,
			pSkinMgr->m_clrText91, pSkinMgr->m_csFontMain, 14 * 0.75f, FontStyleBold);
		int w, h = 0;
		CSkinMgr::MeasureText(g, cs, pSkinMgr->m_csFontMain, 14 * 0.75f, FontStyleBold, w, h);
		int left = rc.left + w + 8;
		int y = rc.top + rc.Height() / 2;
		CSkinMgr::DrawLine(g, pSkinMgr->m_clrDlgSep, 1, left, y, rc.right, y);
	}
	UINT uStcs2[] = { IDC_STATIC_REPLACERANGE,IDC_STATIC_TO1,IDC_STATIC_OF1,IDC_STATIC_ORG_COUNT,
	IDC_STATIC_IN,IDC_STATIC_ORGFILE,IDC_STATIC_CHOSEFILE,
		IDC_STATIC_PAGERANGE,IDC_STATIC_TO2,IDC_STATIC_OF2, IDC_STATIC_REPLACE_COUNT };
	n = sizeof(uStcs2) / sizeof(UINT);
	for (int i = 0; i < n; i++) {
		CRect rc;
		GetDlgItem(uStcs2[i])->GetWindowRect(&rc);
		ScreenToClient(&rc);
		CString cs;
		GetDlgItemText(uStcs2[i], cs);
		CSkinMgr::FilleRect(g, rc, pSkinMgr->m_clrDlgBg);
		if (uStcs2[i] == IDC_STATIC_ORGFILE) {
			CSkinMgr::DrawRoundRect(g, rc, 6, 1, pSkinMgr->m_clrDlgEditBgCold, 
				TRUE, pSkinMgr->m_clrDlgEditBgCold);
		}
		RectF rf; rf.X = rc.left; rf.Width = rc.Width(); rf.Y = rc.top; rf.Height = rc.Height();
		CSkinMgr::DrawText(g, cs, rf, FALSE, TRUE, TRUE,
			pSkinMgr->m_clrText91, pSkinMgr->m_csFontMain, 12 * 0.75f, FontStyleRegular);
	}

	
	{
		int y = rcClient.top;
		CSkinMgr::DrawLine(g, pSkinMgr->m_clrDlgTitleSep, 2, rcClient.left, y, rcClient.right, y);
	}
	{
		CAmdEdt_ImgBtn* arrBtns[] = { &m_btnReplaceFromUp,&m_btnReplaceToUp,&m_btnSrcFromUp,&m_btnSrcToUp,NULL};
		CAmdEdt_Edit* arrEdts[] = { &m_edtReplaceFrom, &m_edtReplaceTo, &m_edtSrcFrom, &m_edtSrcTo, &m_edtSrcFile };
		int n = sizeof(arrEdts) / sizeof(CAmdEdt_Edit*);
		for (int i = 0; i < n; i++) {
			CRect rcEdit;
			arrEdts[i]->GetWindowRect(&rcEdit);
			ScreenToClient(&rcEdit);
			if (arrBtns[i]) {
				CRect rcBtn;
				arrBtns[i]->GetWindowRect(&rcBtn);
				ScreenToClient(&rcBtn);
				rcEdit.UnionRect(rcEdit, rcBtn);
			}
			
			rcEdit.InflateRect(2, 2);
			Gdiplus::Color clrBorder;
			clrBorder.SetFromCOLORREF(arrEdts[i]->GetBorderColor());
			Gdiplus::Color clrFill;
			clrFill.SetFromCOLORREF(arrEdts[i]->GetBgColor());
			CSkinMgr::DrawRoundRect(g, rcEdit, 6, 1, clrBorder, TRUE, clrFill);
		}
		
	}

	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	memBmp.DeleteObject();
	memDC.DeleteDC();
}

void CReplacePagesDlg::OnDestroy()
{
	if (m_hBgBrush) {
		::DeleteObject(m_hBgBrush);
		m_hBgBrush = NULL;
	}
	if (m_pBmpBrows) {
		m_pBmpBrows->Release();
		m_pBmpBrows = NULL;
	}

	CDialogEx::OnDestroy();
}



LRESULT CReplacePagesDlg::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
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
void CReplacePagesDlg::OnNcPaint()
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

void CReplacePagesDlg::OnNcCalcSize(BOOL bCalcValidRects, NCCALCSIZE_PARAMS* lpncsp)
{
	

	if (bCalcValidRects) {

		CRect& rc = (CRect&)lpncsp->rgrc[0];
		rc.top += m_nTitleHeight;
		
		
		
		rc.left += m_nFrameWidth;
		rc.bottom -= m_nFrameWidth;
		rc.right -= m_nFrameWidth;
	}

}
LRESULT CReplacePagesDlg::OnNcHitTest(CPoint point)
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



BOOL CReplacePagesDlg::OnNcActivate(BOOL bActive)
{
	OnNcPaint();
	return TRUE;
}

void CReplacePagesDlg::OnNcLButtonDblClk(UINT nHitTest, CPoint point)
{

}

void CReplacePagesDlg::OnNcLButtonDown(UINT nHitTest, CPoint point)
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

void CReplacePagesDlg::OnNcLButtonUp(UINT nHitTest, CPoint point)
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
void CReplacePagesDlg::OnNcRButtonDown(UINT nHitTest, CPoint point)
{
	CRect rtButton;
	CRect rcWindow;
	GetWindowRect(&rcWindow);
	CPoint pt = point;
	pt.x -= rcWindow.left;
	pt.y -= rcWindow.top;

	CDialogEx::OnNcRButtonDown(nHitTest, point);
}
void CReplacePagesDlg::OnNcRButtonUp(UINT nHitTest, CPoint point)
{
	CDialogEx::OnNcRButtonUp(nHitTest, point);
}
void CReplacePagesDlg::OnNcMouseMove(UINT nHitTest, CPoint point)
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

void CReplacePagesDlg::OnNcMouseHover(UINT nFlags, CPoint point)
{
	m_bNCHovering = TRUE;
}

void CReplacePagesDlg::OnNcMouseLeave()
{
	m_bNCTracking = FALSE;
	m_bNCHovering = FALSE;
	m_bNcLBtnDown = FALSE;

	m_bHoverCloseBtn = FALSE;
	OnNcPaint();
}


BOOL CReplacePagesDlg::OnNcCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (!CDialogEx::OnNcCreate(lpCreateStruct))
		return FALSE;
	InitTitleBar();

	return TRUE;
}
void CReplacePagesDlg::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);
	if (nType != SIZE_MINIMIZED && nType != SIZE_MAXHIDE) {
		










	}

	if (nType == SIZE_MAXIMIZED ||
		nType == SIZE_RESTORED) {
		OnNcPaint();
	}
}
void CReplacePagesDlg::InitTitleBar()
{
	m_nTitleHeight = 50;
	m_nFrameWidth = ::GetSystemMetrics(SM_CXFRAME);
	m_bNCHovering = FALSE;
	m_bNCTracking = FALSE;
	m_bNcLBtnDown = FALSE;
	
}






































void CReplacePagesDlg::OnOK()
{
	if (m_csReplaceFile.IsEmpty()) {
		CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_SELECT_REPLACESOURCE_TIP);
		MessageBox(csTip);
		return;
	}
	m_nOrgFrom = GetDlgItemInt(IDC_EDIT_ORG_FROM) - 1;
	m_nOrgTo = GetDlgItemInt(IDC_EDIT_ORG_TO) - 1;
	m_nReplaceFrom = GetDlgItemInt(IDC_EDIT_REPLACE_FROM) - 1;
	m_nReplaceTo = GetDlgItemInt(IDC_EDIT_REPLACE_TO) - 1;
	CDialogEx::OnOK();
}

void CReplacePagesDlg::OnBnClickedButton1()
{
	CFileDialog dlg(TRUE, L".pdf", L"", OFN_FILEMUSTEXIST, L"PDF Files(*.pdf)|*.pdf||");
	if (IDOK != dlg.DoModal()) {
		return;
	}
	m_csReplaceFile = dlg.GetPathName();
	if (!m_csReplaceFile.IsEmpty()) {
		CString csTitle = dlg.GetFileTitle();
		csTitle += L".pdf";
		int nTimes = 0;
		IPDF_Document* pPDDoc = PDSDK_NewDocument();
		if (pPDDoc) {
			int n = pPDDoc->Open(m_csReplaceFile);
			if (PDF_OPEN_ERROR_PASSWORD == n) {
				CPDFPT_DlgPassword dlg;
				dlg.Init(m_csReplaceFile, csTitle,L"", L"");
				while (nTimes < 3) {
					++nTimes;
					if (IDOK == dlg.DoModal()) {
						CStringA csTemp = _UnicodeToUtf8(dlg.m_csPassword);
						pPDDoc->InputPassword(csTemp);
						int nRet = pPDDoc->Open(m_csReplaceFile, 0);
						if (nRet == PDF_OPEN_ERROR_SUCCESS) {
							break;
						}
					}
					else {
						pPDDoc->Close();
						PDSDK_ReleaseDocument(pPDDoc);
						pPDDoc = NULL;
						break;
					}
				}
			}
			else if (PDF_OPEN_ERROR_SUCCESS == n) {
				m_nReplaceCount = pPDDoc->GetPageCount();
				CString csCount;
				csCount.Format(L"%d", m_nReplaceCount);

				SetDlgItemText(IDC_EDIT_SCRFILE, csTitle);
				SetDlgItemText(IDC_STATIC_REPLACE_COUNT, csCount);


				CAmdEdt_ImgBtn* arrBtns[] = { &m_btnSrcFromUp,&m_btnSrcFromDown, &m_btnSrcToUp,&m_btnSrcToDown };
				n = sizeof(arrBtns) / sizeof(CAmdEdt_ImgBtn*);
				for (int i = 0; i < n; i++) {
					arrBtns[i]->EnableWindow(TRUE);
				}
				m_edtSrcFrom.EnableWindow(TRUE);
				m_edtSrcTo.EnableWindow(TRUE);

				CRect rcInv;
				GetDlgItem(IDC_STATIC_REPLACE_COUNT)->GetWindowRect(&rcInv);
				ScreenToClient(&rcInv);
				InvalidateRect(rcInv);
				
			}
			else if (PDF_OPEN_ERROR_FORMAT == n) {
				CAmdEdt_OpenPDFErroDlg dlg;
				dlg.DoModal();
				SetDlgItemText(IDC_STATIC_REPLACEFILE, L"");

			}

			if (PDF_OPEN_ERROR_SUCCESS == n) {
				GetDlgItem(IDC_EDIT_REPLACE_FROM)->EnableWindow(TRUE);
				GetDlgItem(IDC_EDIT_REPLACE_TO)->EnableWindow(TRUE);

			}
			pPDDoc->Close();
			PDSDK_ReleaseDocument(pPDDoc);
			
		}
	}
	
}
void CReplacePagesDlg::OnBtnReplaceFromUp()
{
	NM_UPDOWN nm;
	nm.iDelta = 1;
	OnDeltaposOrgFrom((NMHDR*)&nm, NULL);
}
void CReplacePagesDlg::OnBtnReplaceFromDown()
{
	NM_UPDOWN nm;
	nm.iDelta = -1;
	OnDeltaposOrgFrom((NMHDR*)&nm, NULL);
}
void CReplacePagesDlg::OnBtnReplaceToUp()
{
	NM_UPDOWN nm;
	nm.iDelta = 1;
	OnDeltaposOrgTo((NMHDR*)&nm, NULL);
}
void CReplacePagesDlg::OnBtnReplaceToDown()
{
	NM_UPDOWN nm;
	nm.iDelta = -1;
	OnDeltaposOrgTo((NMHDR*)&nm, NULL);
}

void CReplacePagesDlg::OnBtnSrcFromUp()
{
	NM_UPDOWN nm;
	nm.iDelta = 1;
	OnDeltaposReplaceFrom((NMHDR*)&nm, NULL);
}
void CReplacePagesDlg::OnBtnSrcFromDown()
{
	NM_UPDOWN nm;
	nm.iDelta = -1;
	OnDeltaposReplaceFrom((NMHDR*)&nm, NULL);
}
void CReplacePagesDlg::OnBtnSrcToUp()
{
	NM_UPDOWN nm;
	nm.iDelta = 1;
	OnDeltaposReplaceTo((NMHDR*)&nm, NULL);
}
void CReplacePagesDlg::OnBtnSrcToDown()
{
	NM_UPDOWN nm;
	nm.iDelta = -1;
	OnDeltaposReplaceTo((NMHDR*)&nm, NULL);
}
void CReplacePagesDlg::OnBtnBrows()
{
	OnBnClickedButton1();
}
void CReplacePagesDlg::OnDeltaposOrgFrom(NMHDR* pNMHDR, LRESULT* pResult)
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	
	int iPage = GetDlgItemInt(IDC_EDIT_ORG_FROM) + pNMUpDown->iDelta;
	if (iPage < 1) {
		iPage = 1;
	}
	if (iPage > m_nOrgCount) {
		iPage = m_nOrgCount - 1;
	}
	SetDlgItemInt(IDC_EDIT_ORG_FROM, iPage);
	int iTo = GetDlgItemInt(IDC_EDIT_ORG_TO);
	if (iTo < iPage) {
		SetDlgItemInt(IDC_EDIT_ORG_TO, iPage);
	}

}
void CReplacePagesDlg::OnDeltaposOrgTo(NMHDR* pNMHDR, LRESULT* pResult)
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	int iPage = GetDlgItemInt(IDC_EDIT_ORG_TO) + pNMUpDown->iDelta;
	if (iPage < 1) {
		iPage = 1;
	}
	if (iPage > m_nOrgCount) {
		iPage = m_nOrgCount - 1;
	}
	SetDlgItemInt(IDC_EDIT_ORG_TO, iPage);

	int iFrom = GetDlgItemInt(IDC_EDIT_ORG_FROM);
	if (iFrom > iPage) {
		SetDlgItemInt(IDC_EDIT_ORG_FROM, iPage);
	}
}
void CReplacePagesDlg::OnDeltaposReplaceFrom(NMHDR* pNMHDR, LRESULT* pResult)
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	int iPage = GetDlgItemInt(IDC_EDIT_REPLACE_FROM) + pNMUpDown->iDelta;
	if (iPage < 1) {
		iPage = 1;
	}
	if (iPage > m_nReplaceCount) {
		iPage = m_nReplaceCount - 1;
	}
	SetDlgItemInt(IDC_EDIT_REPLACE_FROM, iPage);
	int iTo = GetDlgItemInt(IDC_EDIT_REPLACE_TO);
	if (iTo < iPage) {
		SetDlgItemInt(IDC_EDIT_REPLACE_TO, iPage);
	}
}
void CReplacePagesDlg::OnDeltaposReplaceTo(NMHDR* pNMHDR, LRESULT* pResult)
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	int iPage = GetDlgItemInt(IDC_EDIT_REPLACE_TO) + pNMUpDown->iDelta;
	if (iPage < 1) {
		iPage = 1;
	}
	if (iPage > m_nReplaceCount) {
		iPage = m_nReplaceCount - 1;
	}
	SetDlgItemInt(IDC_EDIT_REPLACE_TO, iPage);

	int iFrom = GetDlgItemInt(IDC_EDIT_REPLACE_FROM);
	if (iFrom > iPage) {
		SetDlgItemInt(IDC_EDIT_REPLACE_FROM, iPage);
	}
}
