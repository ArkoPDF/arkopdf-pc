#include "pch.h"
#include "AmindPDF.h"
#include "BlankPageSettingDlg.h"
#include "afxdialogex.h"
#include "Amd_Language.h"
#include "SkinMgr/SkinMgr.h"
#include "dlg_widgets.h"


IMPLEMENT_DYNAMIC(CBlankPageSettingDlg, CDialogEx)


CBlankPageSettingDlg::CBlankPageSettingDlg(CWnd* pParent ) : CDialogEx(CBlankPageSettingDlg::IDD, pParent)
{
	m_fWidth = 612.f;
	m_fHeight = 792.f;
	m_nDirect = 0;
	m_nPages = 1;
	m_hBg = NULL;

	m_bHoverCloseBtn = FALSE;
	m_bClickCloseBtn = FALSE;

	m_bHoverEdtSize = FALSE;
	m_bHoverEdtDirect = FALSE;
	m_bHoverEdtW = FALSE;
	m_bHoverEdtH = FALSE;
}

CBlankPageSettingDlg::~CBlankPageSettingDlg()
{
	if (m_hBg) {
		::DeleteObject(m_hBg);
	}
}
LRESULT CBlankPageSettingDlg::DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam)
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

BOOL CBlankPageSettingDlg::PreTranslateMessage(MSG* pMsg)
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
void CBlankPageSettingDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);


	DDX_Control(pDX, IDOK, m_btnOK);
	DDX_Control(pDX, IDCANCEL, m_btnCancel);
	DDX_Control(pDX, IDC_EDIT_TITLE, m_edtTitle);
	DDX_Control(pDX, IDC_EDIT_PAGES, m_edtPages);
	DDX_Control(pDX, IDC_BTN_PAGEUP, m_btnUp);
	DDX_Control(pDX, IDC_BTN_PAGEDOWN, m_btnDown);
	DDX_Control(pDX, IDC_EDIT_W, m_edtW);
	DDX_Control(pDX, IDC_EDIT_H, m_edtH);
}

BEGIN_MESSAGE_MAP(CBlankPageSettingDlg, CDialogEx)
	ON_WM_PAINT()
	ON_WM_ERASEBKGND()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()



	ON_WM_CTLCOLOR()
	ON_MESSAGE(UMSG_COMBO_SEL_CHANGE, OnSelchangeCombo)

	ON_BN_CLICKED(IDC_BTN_PAGEUP, OnBnClickedBtnUp)
	ON_BN_CLICKED(IDC_BTN_PAGEDWON, OnBnClickedBtnDwon)




END_MESSAGE_MAP()

























































void CBlankPageSettingDlg::OnBnClickedBtnUp() {
	NM_UPDOWN nm;
	nm.iDelta = 1;
	OnDeltaposPages((NMHDR*)&nm, NULL);
}
void CBlankPageSettingDlg::OnBnClickedBtnDwon() {
	NM_UPDOWN nm;
	nm.iDelta = -1;
	OnDeltaposPages((NMHDR*)&nm, NULL);
}
HBRUSH CBlankPageSettingDlg::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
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
	if (NULL == m_hBg) {
		m_hBg = ::CreateSolidBrush(pSkinMgr->m_clrDlgBg.ToCOLORREF());
	}
	return m_hBg;
}


BOOL CBlankPageSettingDlg::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;
}
void CBlankPageSettingDlg::OnPaint()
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

	
	{
		UINT uStcs[] = { IDC_STATIC_TITLE,IDC_STATIC_SIZE,IDC_STATIC_W,IDC_STATIC_H,IDC_STATIC_PT,
	IDC_STATIC_DIRECT,IDC_STATIC_PAGES };
		for (int i = 0; i < sizeof(uStcs) / sizeof(UINT); i++) {
			CRect rc;
			GetDlgItem(uStcs[i])->GetWindowRect(&rc);
			ScreenToClient(&rc);
			CString cs;
			GetDlgItemText(uStcs[i], cs);
			RectF rf; rf.X = rc.left; rf.Width = rc.Width(); rf.Y = rc.top; rf.Height = rc.Height();
			CSkinMgr::DrawText(g, cs, rf, FALSE, FALSE, TRUE, pSkinMgr->m_clrText91,
				pSkinMgr->m_csFontMain, 12 * 0.75f, FontStyleRegular, uStcs[i] == IDC_STATIC_PT);
		}
	}
	
	{
		CAmdEdt_Edit* edts[] = { &m_edtTitle, &m_edtW, &m_edtH };
		for (int i = 0; i < sizeof(edts) / sizeof(CAmdEdt_Edit*); i++) {
			CRect rcT;
			edts[i]->GetWindowRect(&rcT);
			ScreenToClient(&rcT);
			rcT.InflateRect(2, 2); 
			Color clrBorder = pSkinMgr->m_clrDlgEditBorder;
			if (i == 0) {
				m_rcEdtSize = rcT;
				if (m_bHoverEdtSize) {
					clrBorder = pSkinMgr->m_clrDlgEditBorderHov;
				}
			}
			else if (i == 1) {
				m_rcEdtW = rcT;
				if (m_bHoverEdtW) {
					clrBorder = pSkinMgr->m_clrDlgEditBorderHov;
				}
			}
			else if (i == 2) {
				m_rcEdtH = rcT;
				if (m_bHoverEdtH) {
					clrBorder = pSkinMgr->m_clrDlgEditBorderHov;
				}
			}
			CSkinMgr::DrawRoundRect(g, rcT, 6, 1, clrBorder, FALSE, 0);
		}
		
	}
	{
		CRect rcT;
		GetDlgItem(IDC_EDIT_PAGES)->GetWindowRect(&rcT);
		ScreenToClient(&rcT);
		CRect rcR;
		GetDlgItem(IDC_BTN_PAGEUP)->GetWindowRect(&rcR);
		ScreenToClient(&rcR);
		rcT.right = rcR.right;
		rcT.InflateRect(2, 2);
		m_rcEdtDirect = rcT;
		CSkinMgr::DrawRoundRect(g, rcT, 6, 1, m_bHoverEdtDirect ? pSkinMgr->m_clrDlgEditBorderHov : pSkinMgr->m_clrDlgEditBorder, FALSE, 0);
	}
	

	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	pWinDC->Release();
	memBmp.DeleteObject();
	memDC.DeleteDC();
}
void CBlankPageSettingDlg::ShowCutomCtrls(BOOL bShow)
{
	m_edtW.EnableWindow(bShow);
	m_edtH.EnableWindow(bShow);
}
BOOL CBlankPageSettingDlg::OnInitDialog()
{
	
	CDialogEx::OnInitDialog();



	theApp.EnableWindowRoundedCorners(GetSafeHwnd(), DWMWCP_ROUND_A);


	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));

	CSkinMgr::SetDlgOkCancelBtnsColor(&m_btnOK, &m_btnCancel);
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	pSkinMgr->LoadDlgEditArrows();

	CAmdEdt_Edit* edts[] = { &m_edtTitle, &m_edtPages, &m_edtW, &m_edtH };
	for (int i = 0; i < sizeof(edts) / sizeof(CAmdEdt_Edit*); i++) {
		edts[i]->SetVCenterText(FALSE);
		edts[i]->SetHCenterText(FALSE);
		edts[i]->EnableWindow(TRUE);
		
		edts[i]->SetParentDrawnBorder();
		edts[i]->SetClrNC(pSkinMgr->m_clrDlgEditBg.ToCOLORREF(), pSkinMgr->m_clrDlgEditBg.ToCOLORREF());
		if (i >= 2) {
			edts[i]->SetDisableBg(pSkinMgr->m_clrDlgEditBg.ToCOLORREF());
		}
	} 
	

	IPDF_DIBitmap* pBmpUp = CSkinMgr::Get()->GetDlgEditUpArrowIcon();
	m_btnUp.SetImgs(pBmpUp, NULL, NULL);
	m_btnUp.SetColors(RGB(255, 255, 255), RGB(216, 216, 216), RGB(192, 192, 192));
	IPDF_DIBitmap* pBmpDown = CSkinMgr::Get()->GetDlgEditDownArrowIcon();
	m_btnDown.SetImgs(pBmpDown, NULL, NULL);
	m_btnDown.SetColors(RGB(255, 255, 255), RGB(216, 216, 216), RGB(192, 192, 192));

	
	
	m_cmbPageType.CreateFromArea(IDC_COMBO_SETTEINGS, IDC_STATIC_CMBSIZE, this);
	m_cmbDirect.CreateFromArea(IDC_COMBO_BGSCALE, IDC_STATIC_CMBDIRECT, this);
	
	int iStr = 0;
	CString csFixeSizes = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_FIXEDPAGESIZE);
	_FixedPageSizeItem FixedPageSize;
	FixedPageSize.csName = wcstok((LPWSTR)(LPCWSTR)csFixeSizes, L"\n");
	CString csWidth = wcstok(NULL, L"\n");
	FixedPageSize.width = _wtoi(csWidth);
	CString csHeight = wcstok(NULL, L"\n");
	FixedPageSize.height = _wtoi(csHeight);
	m_arrFixedSize.Add(FixedPageSize);
	
	CAmdEdt_DropItem* pItem = m_cmbPageType.AddString(FixedPageSize.csName);
	m_cmbPageType.SetItemData(pItem, iStr);
	

	wchar_t* szFixedSizeName;
	while (szFixedSizeName = wcstok(NULL, L"\n")){
		FixedPageSize.csName = szFixedSizeName;
		FixedPageSize.width = _wtoi(wcstok(NULL, L"\n"));
		FixedPageSize.height = _wtoi(wcstok(NULL, L"\n"));
		m_arrFixedSize.Add(FixedPageSize);
		CAmdEdt_DropItem* p = m_cmbPageType.AddString(szFixedSizeName);
		m_cmbPageType.SetItemData(p, ++iStr);
	}
	m_cmbPageType.SetCurSel(1);
	ShowCutomCtrls(FALSE);
	CString cs;
	cs.Format(L"%.2f", m_arrFixedSize[1].width/100.f);
	m_edtW.SetWindowText(cs);
	cs.Format(L"%.2f", m_arrFixedSize[1].height / 100.f);
	m_edtH.SetWindowText(cs);

	CString csDirect = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_FIXEDPAGEDIRECT);
	wchar_t* szDirectionsStr = csDirect.GetBuffer(csDirect.GetLength());
	CAmdEdt_DropItem* pItem1 = m_cmbDirect.AddString(wcstok(szDirectionsStr, L"\n"));
	m_cmbDirect.SetItemData(pItem1, 0);
	CAmdEdt_DropItem* pItem2 = m_cmbDirect.AddString(wcstok(NULL, L"\n"));
	m_cmbDirect.SetItemData(pItem2, 1);
	csDirect.ReleaseBuffer(csDirect.GetLength());
	m_cmbDirect.SetCurSel(0);

	SetDlgItemInt(IDC_EDIT_PAGES, 1);

	CString csDefTitle = L"Untitled.pdf";
	SetDlgItemText(IDC_EDIT_TITLE, csDefTitle);
	m_csTitle = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_BLANKDOC_DLG_TITLE);

	UINT uStcs[] = { IDC_STATIC_TITLE,IDC_STATIC_SIZE,IDC_STATIC_W,IDC_STATIC_H,IDC_STATIC_PT,
	IDC_STATIC_DIRECT,IDC_STATIC_PAGES };
	for (int i = 0; i < sizeof(uStcs) / sizeof(UINT); i++) {
		GetDlgItem(uStcs[i])->ShowWindow(SW_HIDE);
	}
	return TRUE;  
	
}


LRESULT CBlankPageSettingDlg::OnSelchangeCombo(WPARAM wParam, LPARAM lParam)
{
	int ctrlID = (int)wParam;
	switch (ctrlID) {
	case IDC_COMBO_SETTEINGS:
		OnSelchangePageSize();
		break;
	case IDC_COMBO_BGSCALE:
	{
		OnSelchangePageDirect();
		
	}
	break;
	default:
		break;
	}
	return 0;
}
void CBlankPageSettingDlg::OnDeltaposPages(NMHDR* pNMHDR, LRESULT* pResult)
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	
	m_nPages = GetDlgItemInt(IDC_EDIT_PAGES) + pNMUpDown->iDelta;
	if (m_nPages < 1) {
		m_nPages = 1;
	}
	SetDlgItemInt(IDC_EDIT_PAGES, m_nPages);
}
void CBlankPageSettingDlg::OnSelchangePageSize()
{
	int iSel = m_cmbPageType.GetCurSelItem();
	if (iSel >= 0) {
		ShowCutomCtrls(iSel == 0);
		_FixedPageSizeItem item = m_arrFixedSize[iSel];
		m_fWidth = item.width / 100.f;
		m_fHeight = item.height / 100.f;
		if (iSel == 0) {
			SetDlgItemInt(IDC_EDIT_W, 0);
			SetDlgItemInt(IDC_EDIT_H, 0);
		}
		else {
			CString cs;
			cs.Format(L"%.2f", m_fWidth);
			SetDlgItemText(IDC_EDIT_W, cs);
			cs.Format(L"%.2f", m_fHeight);
			SetDlgItemText(IDC_EDIT_H, cs);
		}
	}
}
void CBlankPageSettingDlg::OnSelchangePageDirect()
{
	m_nDirect = m_cmbDirect.GetCurSelItem();
}

void CBlankPageSettingDlg::OnOK()
{
	GetDlgItemText(IDC_EDIT_TITLE, m_csDestTitle);
	int nLen = m_csDestTitle.GetLength();
	if (nLen >= 5){
		CString csExt = m_csDestTitle.Right(3);
		if (0 == csExt.CompareNoCase(L".pdf")) {
			m_csDestTitle = m_csDestTitle.Left(nLen - 4);
		}
	}
	else {

	}
	
	int iSel = m_cmbPageType.GetCurSelItem();
	if (iSel == 0) {
		CString cs;
		m_edtW.GetWindowText(cs);
		m_fWidth = _wtof(cs);
		m_edtH.GetWindowText(cs);
		m_fHeight = _wtof(cs);
	
	
	}
	if (m_nDirect == 1) {
		float temp = m_fWidth;
		m_fWidth = m_fHeight;
		m_fHeight = temp;
	}
	
	CDialogEx::OnOK();
}

void CBlankPageSettingDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
	m_bClickCloseBtn = m_rcCloseBtn.PtInRect(point);
	CDialogEx::OnLButtonDown(nFlags, point);
}
void CBlankPageSettingDlg::OnLButtonUp(UINT nFlags, CPoint point)
{
	CDialogEx::OnLButtonUp(nFlags, point);
	if (m_bClickCloseBtn && m_rcCloseBtn.PtInRect(point)) {
		SendMessage(WM_SYSCOMMAND, SC_CLOSE, 0);
		return;
	}

}
void CBlankPageSettingDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	BOOL bHov = m_bHoverCloseBtn;
	m_bHoverCloseBtn = m_rcCloseBtn.PtInRect(point);
	if (bHov != m_bHoverCloseBtn) {
		InvalidateRect(&m_rcCloseBtn);
	}
	bHov = m_bHoverEdtSize;
	m_bHoverEdtSize = m_rcEdtSize.PtInRect(point);
	if (bHov != m_bHoverEdtSize) {
		InvalidateRect(&m_rcEdtSize);
	}
	bHov = m_bHoverEdtDirect;
	m_bHoverEdtDirect = m_rcEdtDirect.PtInRect(point);
	if (bHov != m_bHoverEdtDirect) {
		InvalidateRect(&m_rcEdtDirect);
	}
	if (m_edtW.IsWindowEnabled()) {
		bHov = m_bHoverEdtW;
		m_bHoverEdtW = m_rcEdtW.PtInRect(point);
		if (bHov != m_bHoverEdtW) {
			InvalidateRect(&m_rcEdtW);
		}
	}
	
	if (m_edtH.IsWindowEnabled()) {
		bHov = m_bHoverEdtH;
		m_bHoverEdtH = m_rcEdtH.PtInRect(point);
		if (bHov != m_bHoverEdtH) {
			InvalidateRect(&m_rcEdtH);
		}

	}
	

	CDialogEx::OnMouseMove(nFlags, point);
}