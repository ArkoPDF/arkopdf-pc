


#include "pch.h"
#include "AmindPDF.h"
#include "PPO_InsertFilesDlg.h"
#include "afxdialogex.h"
#include "Amd_Language.h"
#include "Utilities.h"
#include "SkinMgr/SkinMgr.h"




IMPLEMENT_DYNAMIC(CInsertFilesDlg, CDialogEx)

CInsertFilesDlg::CInsertFilesDlg(CWnd* pParent )
	: CDialogEx(IDD_INSERTFROMFILE, pParent)
{
	m_bAllPage = TRUE;
	m_OddEvenPages = 0;
	m_nPageCount = 0;
	m_nLocation = 0;
	m_nStartInsert = -1;
	m_nSrcPages = 0;

	m_bHoverCloseBtn = FALSE;
	
	m_nTitleHeight=50;
	m_nFrameWidth=4;
	m_bNCHovering = FALSE;
	m_bNCTracking = FALSE;
	m_bNcLBtnDown = FALSE;
}

CInsertFilesDlg::~CInsertFilesDlg()
{
	
}

void CInsertFilesDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDOK, m_btnOK);
	DDX_Control(pDX, IDCANCEL, m_btnCancel);

	DDX_Control(pDX, IDC_EDIT_RANGE, m_edtPageRange);
	DDX_Control(pDX, IDC_EDIT_PAGENUM, m_edtPages);

	DDX_Control(pDX, IDC_RADIO_ALL, m_rdoAll);
	DDX_Control(pDX, IDC_RADIO_RANGE, m_rdoPageRange);

	DDX_Control(pDX, IDC_RADIO_FIRST, m_rdoFirstPage);
	DDX_Control(pDX, IDC_RADIO_LAST, m_rdoLastPage);
	DDX_Control(pDX, IDC_RADIO_PAGE, m_rdoPages);


}


BEGIN_MESSAGE_MAP(CInsertFilesDlg, CDialogEx)
	ON_BN_CLICKED(IDC_RADIO_ALL, OnAll)
	ON_BN_CLICKED(IDC_RADIO_RANGE, OnRange)
	ON_BN_CLICKED(IDC_RADIO_FIRST, OnInsertFirst)
	ON_BN_CLICKED(IDC_RADIO_LAST, OnInsertLast)
	ON_BN_CLICKED(IDC_RADIO_PAGE, OnInsertAtPage)
	ON_WM_VSCROLL()
	ON_WM_PAINT()
	ON_WM_CTLCOLOR()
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

	ON_MESSAGE(UMSG_COMBO_SEL_CHANGE, OnSelchangeCombo)
END_MESSAGE_MAP()

HBRUSH CInsertFilesDlg::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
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

LRESULT CInsertFilesDlg::OnSelchangeCombo(WPARAM wParam, LPARAM lParam)
{
	









	return 1L;
}

void CInsertFilesDlg::OnAll()
{
	m_bAllPage = TRUE;
	m_csRange = L"";
	this->GetDlgItem(IDC_EDIT_RANGE)->EnableWindow(FALSE);
}
void CInsertFilesDlg::OnRange()
{
	m_bAllPage = FALSE;
	m_csRange = L"";
	this->GetDlgItem(IDC_EDIT_RANGE)->EnableWindow(TRUE);
}
void CInsertFilesDlg::OnInsertFirst()
{
	m_nLocation = 0;
	this->GetDlgItem(IDC_EDIT_PAGENUM)->EnableWindow(FALSE);
}
void CInsertFilesDlg::OnInsertLast()
{
	m_nLocation = 1;
	this->GetDlgItem(IDC_EDIT_PAGENUM)->EnableWindow(FALSE);
}
void CInsertFilesDlg::OnInsertAtPage()
{
	m_nLocation = 2;
	this->GetDlgItem(IDC_EDIT_PAGENUM)->EnableWindow(TRUE);
}

BOOL CInsertFilesDlg::OnInitDialog()
{
	theApp.EnableWindowRoundedCorners(GetSafeHwnd(), DWMWCP_ROUND_A);

	CDialogEx::OnInitDialog();

	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));
	CSkinMgr::SetDlgOkCancelBtnsColor(&m_btnOK, &m_btnCancel);
	CSkinMgr* pSkinMgr = CSkinMgr::Get();

	CAmdEdt_RadioBtn* rdos1[2] = { &m_rdoAll,&m_rdoPageRange};
	for (int i = 0; i < sizeof(rdos1) / sizeof(CAmdEdt_RadioBtn*); i++) {
		rdos1[i]->SetBgClr(pSkinMgr->m_clrDlgBg);
		rdos1[i]->LoadColorsFromSkinMgr();
	}
	
	for (int i = 0; i < sizeof(rdos1) / sizeof(CAmdEdt_RadioBtn*); i++) {
		for (int j = 0; j < sizeof(rdos1) / sizeof(CAmdEdt_RadioBtn*); j++) {
			if (i == j) continue;
			rdos1[i]->AddSibling(rdos1[j]);
		}
	}
	m_rdoAll.SetCheck(BST_CHECKED);
	
	

	
	m_edtPageRange.SetVCenterText(FALSE);
	m_edtPageRange.SetHCenterText(FALSE);
	m_edtPageRange.EnableWindow(TRUE);
	m_edtPageRange.SetClrNC(pSkinMgr->m_clrDlgEditBg.ToCOLORREF(), pSkinMgr->m_clrDlgEditBgCold.ToCOLORREF());
	m_edtPageRange.SetParentDrawnBorder();
	m_edtPages.SetVCenterText(FALSE);
	m_edtPages.SetHCenterText(FALSE);
	m_edtPages.EnableWindow(m_nLocation == 2);
	m_edtPages.SetClrNC(pSkinMgr->m_clrDlgEditBg.ToCOLORREF(), pSkinMgr->m_clrDlgEditBgCold.ToCOLORREF());
	m_edtPages.SetParentDrawnBorder();
	this->SetDlgItemInt(IDC_EDIT_PAGENUM, 1);


	CAmdEdt_RadioBtn* rdos[3] = { &m_rdoFirstPage,&m_rdoLastPage,&m_rdoPages };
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


	CString cs;
	cs.Format(L"/ %d", m_nPageCount);
	this->SetDlgItemText(IDC_STATIC_PAGECOUNT, cs);
	if (m_nStartInsert >= 0) {
		m_nLocation = 2;
		
		m_rdoPages.SetCheck(BST_CHECKED);
		this->GetDlgItem(IDC_EDIT_PAGENUM)->EnableWindow(TRUE);
		this->SetDlgItemInt(IDC_EDIT_PAGENUM, m_nStartInsert+1);
	}
	else {
		
		m_rdoFirstPage.SetCheck(BST_CHECKED);
	}
	
	
	m_cmbLocation.CreateFromArea(IDC_CMB_LOCATION, IDC_STATIC_LOCATIONCOMBOAREA, this);
	CString csBefore = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PPO_INSERTFILE_BEFOR);
	CString csAfter = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PPO_INSERTFILE_AFTER);




	m_cmbLocation.AddString(csBefore);
	m_cmbLocation.AddString(csAfter);
	m_cmbLocation.SetCurSel(1);

	int nPos = m_csFilePath.ReverseFind(L'\\');
	if (nPos > 0){
		CString csFile = m_csFilePath.Right(m_csFilePath.GetLength() - nPos - 1);
		this->SetDlgItemTextW(IDC_STC_FILEFROM, csFile);
	}

	UINT arrIDs[] = {
		IDS_SUBSET_ALL,
		IDS_SUBSET_ODD,
		IDS_SUBSET_EVEN
	};
	m_cmbSubset.CreateFromArea(IDC_COMBO_RANGESUBSET, IDC_STATIC_SUBSETCOMBOAREA, this);
	
	for (int i = 0; i < sizeof(arrIDs) / sizeof(UINT); i++) {
		CString csSet = CAmdEdt_LanguageMgr::LoadString("AmindPDF", arrIDs[i]);
		
		m_cmbSubset.AddString(csSet);
	}
	
	m_cmbSubset.SetCurSel(0);

	
	SetDlgItemText(IDC_EDIT_RANGE, L"1");
	this->GetDlgItem(IDC_EDIT_RANGE)->EnableWindow(FALSE);
	CString csFormat = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PPO_INSERTFILE_OFWHAT);
	CString csOf;
	csOf.Format(csFormat, m_nSrcPages+1);
	SetDlgItemText(IDC_STATIC_RANGEOF, csOf);


	UINT uStcs[2] = { IDC_STATIC_PAGERANGE,IDC_STATIC_INSERTTO };
	for (int i = 0; i < sizeof(uStcs) / sizeof(UINT); i++) {
		GetDlgItem(uStcs[i])->ShowWindow(SW_HIDE);
	}

	UINT uStcs2[7] = { IDC_STATIC_INSERTFILE,IDC_STC_FILEFROM,IDC_STATIC_RANGEOF,
	IDC_STATIC_EG,IDC_STATIC_SUBSETRANGE,IDC_STATIC_PAGECOUNT,IDC_STATIC_POS };
	for (int i = 0; i < sizeof(uStcs2) / sizeof(UINT); i++) {
		GetDlgItem(uStcs2[i])->ShowWindow(SW_HIDE);
	}

	return TRUE;
	
	
}
void CInsertFilesDlg::OnDestroy()
{
	CDialogEx::OnDestroy();
	if (m_hBgBrush) {
		::DeleteObject(m_hBgBrush);
		m_hBgBrush = NULL;
	}
}

void CInsertFilesDlg::OnPaint()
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
	
	
	
	{
		int y = rcClient.top;
		CSkinMgr::DrawLine(g, pSkinMgr->m_clrDlgTitleSep, 2, rcClient.left, y, rcClient.right, y);
	}
	UINT uStcs[2] = { IDC_STATIC_PAGERANGE,IDC_STATIC_INSERTTO };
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

	UINT uStcs2[7] = { IDC_STATIC_INSERTFILE,IDC_STC_FILEFROM,IDC_STATIC_RANGEOF,
	IDC_STATIC_EG,IDC_STATIC_SUBSETRANGE,IDC_STATIC_PAGECOUNT,IDC_STATIC_POS };

	n = sizeof(uStcs2) / sizeof(UINT);
	for (int i = 0; i < n; i++) {
		CRect rc;
		GetDlgItem(uStcs2[i])->GetWindowRect(&rc);
		ScreenToClient(&rc);
		CString cs;
		GetDlgItemText(uStcs2[i], cs);
		CSkinMgr::FilleRect(g, rc, pSkinMgr->m_clrDlgBg);
		if (uStcs2[i] == IDC_STC_FILEFROM) {
			CSkinMgr::DrawRoundRect(g, rc, 6, 1, pSkinMgr->m_clrDlgEditBgCold,
				TRUE, pSkinMgr->m_clrDlgEditBgCold);
		}
		CSkinMgr::FilleRect(g, rc, pSkinMgr->m_clrDlgBg);
		RectF rf; rf.X = rc.left; rf.Width = rc.Width(); rf.Y = rc.top; rf.Height = rc.Height();
		CSkinMgr::DrawText(g, cs, rf, FALSE, TRUE, TRUE,
			pSkinMgr->m_clrText91, pSkinMgr->m_csFontMain, 12 * 0.75f, FontStyleRegular);
	}
	
	CAmdEdt_Edit* pEdts[2] = { &m_edtPageRange, &m_edtPages};
	for (int i = 0; i < sizeof(pEdts) / sizeof(CAmdEdt_Edit*); i++) {
		CRect rc;
		pEdts[i]->GetWindowRect(&rc);
		ScreenToClient(&rc);
		rc.InflateRect(2, 2);
		Gdiplus::Color clrBorder;
		clrBorder.SetFromCOLORREF(pEdts[i]->GetBorderColor());
		Gdiplus::Color clrFill;
		clrFill.SetFromCOLORREF(pEdts[i]->GetBgColor());
		CSkinMgr::DrawRoundRect(g, rc, 6, 1, clrBorder, TRUE, clrFill);
	}

	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	memBmp.DeleteObject();
	memDC.DeleteDC();
}
LRESULT CInsertFilesDlg::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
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
void CInsertFilesDlg::OnNcPaint()
{
	
	CWindowDC dc(this);
	CSkinMgr* pSkinMgr = CSkinMgr::Get();

	CDC MemDC;

	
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
		CBrush* pOldBr = (CBrush*)MemDC.SelectStockObject(NULL_BRUSH);
		CPen pen;
		pen.CreatePen(PS_SOLID, 1, CSkinMgr::Get()->m_clrDlgBlockBorder.ToCOLORREF());
		CPen* pOldPen = MemDC.SelectObject(&pen);
		MemDC.RoundRect(&rcWindow, CPoint(6, 6));
		MemDC.SelectObject(pOldPen);
		MemDC.SelectObject(pOldBr);
		pen.DeleteObject();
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

	
	dc.SelectClipRgn(NULL);
	if (pOldBmp) {
		MemDC.SelectObject(pOldBmp);
	}
	bmp.DeleteObject();
	MemDC.DeleteDC();

}

void CInsertFilesDlg::OnNcCalcSize(BOOL bCalcValidRects, NCCALCSIZE_PARAMS* lpncsp)
{
	

	if (bCalcValidRects) {

		CRect& rc = (CRect&)lpncsp->rgrc[0];
		rc.top += m_nTitleHeight;
		
		
		
		rc.left += m_nFrameWidth;
		rc.bottom -= m_nFrameWidth;
		rc.right -= m_nFrameWidth;
	}

}
LRESULT CInsertFilesDlg::OnNcHitTest(CPoint point)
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



BOOL CInsertFilesDlg::OnNcActivate(BOOL bActive)
{
	OnNcPaint();
	return TRUE;
}

void CInsertFilesDlg::OnNcLButtonDblClk(UINT nHitTest, CPoint point)
{

}

void CInsertFilesDlg::OnNcLButtonDown(UINT nHitTest, CPoint point)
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

void CInsertFilesDlg::OnNcLButtonUp(UINT nHitTest, CPoint point)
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
void CInsertFilesDlg::OnNcRButtonDown(UINT nHitTest, CPoint point)
{
	CRect rtButton;
	CRect rcWindow;
	GetWindowRect(&rcWindow);
	CPoint pt = point;
	pt.x -= rcWindow.left;
	pt.y -= rcWindow.top;

	CDialogEx::OnNcRButtonDown(nHitTest, point);
}
void CInsertFilesDlg::OnNcRButtonUp(UINT nHitTest, CPoint point)
{
	CDialogEx::OnNcRButtonUp(nHitTest, point);
}
void CInsertFilesDlg::OnNcMouseMove(UINT nHitTest, CPoint point)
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

void CInsertFilesDlg::OnNcMouseHover(UINT nFlags, CPoint point)
{
	m_bNCHovering = TRUE;
}

void CInsertFilesDlg::OnNcMouseLeave()
{
	m_bNCTracking = FALSE;
	m_bNCHovering = FALSE;
	m_bNcLBtnDown = FALSE;

	m_bHoverCloseBtn = FALSE;
	OnNcPaint();
}


BOOL CInsertFilesDlg::OnNcCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (!CDialogEx::OnNcCreate(lpCreateStruct))
		return FALSE;
	InitTitleBar();

	return TRUE;
}
void CInsertFilesDlg::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);
	

	if (nType == SIZE_MAXIMIZED ||
		nType == SIZE_RESTORED) {
		OnNcPaint();
	}
}
void CInsertFilesDlg::InitTitleBar()
{
	m_nTitleHeight = 50;
	m_nFrameWidth = ::GetSystemMetrics(SM_CXFRAME);
	m_bNCHovering = FALSE;
	m_bNCTracking = FALSE;
	m_bNcLBtnDown = FALSE;
	
}

void CInsertFilesDlg::OnOK()
{
	
	int nLocation = m_cmbLocation.GetCurSelItem();
	m_nStartInsert = 0;
	if (0 == m_nLocation){
		m_nStartInsert = 0;
	}
	else if (1 == m_nLocation){
		m_nStartInsert = m_nPageCount;
	}
	else {
		m_nStartInsert = this->GetDlgItemInt(IDC_EDIT_PAGENUM) - 1;
	}
	if (1 == nLocation)
		m_nStartInsert += 1;
	if (m_nStartInsert < 0)
		m_nStartInsert = 0;
	if (m_nStartInsert > m_nPageCount)
		m_nStartInsert = m_nPageCount;
	
	if (m_rdoPageRange.GetCheck() == BST_CHECKED) {
		GetDlgItemText(IDC_EDIT_RANGE, m_csRange);
	}
	m_OddEvenPages = m_cmbSubset.GetCurSelItem();
	
	CDialogEx::OnOK();

}