#include "pch.h"
#include "PhotoBookView.h"
#include "AmindPDF.h"
#include "dlg_widgets.h"
#include "SkinMgr/SkinMgr.h"
#include "Amd_Language.h"
#include "widgets/scrollbar.h"
#include "AmdEdt_ProgresseCtrl.h"





CPhotoPageSizeDlg::CPhotoPageSizeDlg(CWnd* pParent) : CDialogEx(IDD, pParent)
{
	m_uStatus = 0;
	m_hBg = NULL;
	m_iSelItem = -1;
	m_iHovItem = -1;
	m_fW = 0;
	m_fH = 0;
	
}
CPhotoPageSizeDlg::~CPhotoPageSizeDlg()
{

}
BEGIN_MESSAGE_MAP(CPhotoPageSizeDlg, CDialogEx)
	
	ON_WM_ERASEBKGND()
	ON_WM_CTLCOLOR()
	ON_WM_PAINT()
	ON_WM_LBUTTONUP()
	ON_WM_LBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_MESSAGE(WM_MOUSELEAVE, OnMouseLeave)
	ON_MESSAGE(WM_MOUSEHOVER, OnMouseHover)
END_MESSAGE_MAP()
LRESULT CPhotoPageSizeDlg::DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	LRESULT lrst = CDialogEx::DefWindowProc(message, wParam, lParam);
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
void CPhotoPageSizeDlg::GetSelPaperSize(int& iSize, CString& csSize, int& w, int & h)
{
	iSize = m_iSelItem;
	csSize = m_csCurItemTitle;
	w = m_fW;
	h = m_fH;
}
void CPhotoPageSizeDlg::GetCurrentSel(int& iSize, CString& csSize, int& page_width, int& page_height)
{
	UINT uStcs[] = { IDC_STATIC_ITEM1,IDC_STATIC_ITEM2,IDC_STATIC_ITEM3,IDC_STATIC_ITEM4,
		IDC_STATIC_ITEM5,IDC_STATIC_ITEM6 };
	UINT uWs[] = { 216, 279, 203,210, 148 };
	UINT uHs[] = { 279, 216, 254,297, 210 };
	int nItems = sizeof(uStcs) / sizeof(UINT);
	if (m_iSelItem >= 0 && m_iSelItem < nItems) {
		iSize = m_iSelItem;

		CString cs;
		GetDlgItemText(uStcs[iSize], cs);
		m_csCurItemTitle = cs;
		if (m_iSelItem == nItems - 1) {
			page_width =  GetDlgItemInt(IDC_EDIT_WIDTH);
			page_height = GetDlgItemInt(IDC_EDIT_HEIGHT);
		}
		else {
			page_width = uWs[m_iSelItem];
			page_height = uHs[m_iSelItem];
		}
	}
	
}
BOOL CPhotoPageSizeDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	theApp.EnableWindowRoundedCorners(GetSafeHwnd(), DWMWCP_ROUNDSMALL_A);




	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	if (!m_rcParentCmb.IsRectEmpty())
	{
		CRect rc;
		GetWindowRect(&rc);
		int dx = m_rcParentCmb.right - rc.right;
		int dy = m_rcParentCmb.bottom - rc.top;
		rc.OffsetRect(dx, dy);
		MoveWindow(rc);
	}
	UINT uStcs[] = { IDC_STATIC_ITEM1,IDC_STATIC_ITEM2,IDC_STATIC_ITEM3,
		IDC_STATIC_ITEM4,IDC_STATIC_ITEM5,IDC_STATIC_ITEM6,
		IDC_STATIC_CUSTOMIZE,IDC_STATIC_W,IDC_STATIC_H };
	for (int i = 0; i < sizeof(uStcs) / sizeof(UINT); i++) {
		GetDlgItem(uStcs[i])->ShowWindow(SW_HIDE);
	}
	if (m_iSelItem == -1) {
		m_iSelItem = 3;
	}
	if (m_iSelItem == 5) {
		SetDlgItemInt(IDC_EDIT_WIDTH, m_fW);
		SetDlgItemInt(IDC_EDIT_HEIGHT, m_fH);
	}
	GetDlgItem(IDC_EDIT_WIDTH)->EnableWindow(m_iSelItem == 5);
	GetDlgItem(IDC_EDIT_HEIGHT)->EnableWindow(m_iSelItem == 5);

	SetCapture();

	return TRUE;
}
BOOL CPhotoPageSizeDlg::DestroyWindow()
{
	::DeleteObject(m_hBg);
	return CDialogEx::DestroyWindow();
}
void CPhotoPageSizeDlg::OnPaint()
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
	
	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	pWinDC->Attach(memDC.GetSafeHdc());
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CSkinMgr::FilleRect(g, rcClient, pSkinMgr->m_clrDlgBg);

	UINT uStcs[] = { IDC_STATIC_ITEM1,IDC_STATIC_ITEM2,IDC_STATIC_ITEM3,
		IDC_STATIC_ITEM4,IDC_STATIC_ITEM5,IDC_STATIC_ITEM6,
		IDC_STATIC_CUSTOMIZE,IDC_STATIC_W,IDC_STATIC_H };
	
	Color clrText = pSkinMgr->m_clrText61;
	for (int i = 0; i < sizeof(uStcs) / sizeof(UINT); i++) {
		if (uStcs[i] == IDC_STATIC_CUSTOMIZE
			|| uStcs[i] == IDC_STATIC_W
			|| uStcs[i] == IDC_STATIC_H) {
			clrText = (uStcs[m_iSelItem] != IDC_STATIC_CUSTOMIZE) ? pSkinMgr->m_clrText61_4 : pSkinMgr->m_clrText61_3;
		}
		CRect rc;
		GetDlgItem(uStcs[i])->GetWindowRect(&rc);
		ScreenToClient(&rc);
		CString cs;
		CString csSub;
		CRect rcCheck;
		int left = rc.left;
		int width = rc.Width();
		GetDlgItemText(uStcs[i], cs);
		if (i >= 0 && i <= 5) {
			int nPos = cs.Find(L'|');
			if (nPos > 0) {
				CString csLeft = cs.Left(nPos - 1);
				csSub = cs.Right(cs.GetLength() - nPos - 1);
				cs = csLeft;
			}
			if (m_iHovItem == i) {
				CRect rcItem = rc;
				rcItem.InflateRect(4, 0);
				CSkinMgr::DrawRoundRect(g, rcItem, 6, 1, pSkinMgr->m_clrDlgCmbItemHov, TRUE, pSkinMgr->m_clrDlgCmbItemHov);
			}
			int nMarginLeft = 2;
			int nSpace = 4;
			int nBtnW = 16;
			rcCheck = rc;
			rcCheck.left += nMarginLeft;
			rcCheck.right = rcCheck.left + nBtnW;
			rcCheck.top = rc.top + (rc.Height() - nBtnW) / 2;
			rcCheck.bottom = rcCheck.top + nBtnW;
			CSkinMgr::DrawRoundRect(g, rcCheck, 2, 1, pSkinMgr->m_clrCheckBtnBorderNormal, FALSE, 0);
			if (i == m_iSelItem) {
				CSkinMgr::DrawRoundRect(g, rcCheck, 2, 1, 
					pSkinMgr->m_clrCheckBtnBorderSelected, TRUE, pSkinMgr->m_clrCheckBtnBorderSelected);
			
				RectF rectBox(REAL(rcCheck.left), REAL(rcCheck.top),
					REAL(rcCheck.Width()), REAL(rcCheck.Height()));
				REAL x1 = rectBox.X + rectBox.Width  * 0.15f;
				REAL y1 = rectBox.Y + rectBox.Height * 0.45f;
				REAL x2 = rectBox.X + rectBox.Width  * 0.40f;
				REAL y2 = rectBox.Y + rectBox.Height * 0.70f;
				REAL x3 = rectBox.X + rectBox.Width  * 0.80f;
				REAL y3 = rectBox.Y + rectBox.Height * 0.20f;

				
				Gdiplus::Pen pen(Gdiplus::Color(255, 255, 255, 255), 2.f);
				g.DrawLine(&pen, x1, y1, x2, y2);
				g.DrawLine(&pen, x2, y2, x3, y3);
			}
			left = rcCheck.right + nSpace;
			width -= (left - rc.left);
		}
		RectF rf; rf.X = left; rf.Width = width; rf.Y = rc.top; rf.Height = rc.Height();
		CSkinMgr::DrawText(g, cs, rf, FALSE, FALSE, TRUE, 
			clrText, pSkinMgr->m_csFontMain, 12 * 0.75f, FontStyleRegular);
		if (!csSub.IsEmpty()) {
			rf.Width -= 8;
			CSkinMgr::DrawText(g, csSub, rf, FALSE, FALSE, TRUE,
				pSkinMgr->m_clrText61_3, pSkinMgr->m_csFontMain, 12 * 0.75f, FontStyleRegular, TRUE);
		}
	}
	
	{
		CRect rc;
		GetDlgItem(IDC_STATIC_ITEM1)->GetWindowRect(&rc);
		ScreenToClient(&rc);
		CRect rc2;
		GetDlgItem(IDC_STATIC_CUSTOMIZE)->GetWindowRect(&rc2);
		ScreenToClient(&rc2);
		int x = rc.right + (rc2.left - rc.right) / 2;
		CSkinMgr::DrawLine(g, pSkinMgr->m_clrDlgSep, 1, x, rc.top, x, rcClient.bottom);
	}
	
	{
		UINT uStcs[] = { IDC_STATIC_ITEM1,IDC_STATIC_ITEM2,IDC_STATIC_ITEM3,IDC_STATIC_ITEM4,
		IDC_STATIC_ITEM5,IDC_STATIC_ITEM6 };
		
		CString csUnit = L"mm";
		int w = 0, h = 0;
		CSkinMgr::MeasureText(g, csUnit, pSkinMgr->m_csFontMain, 12 * 0.75f, FontStyleRegular, w, h);
			UINT uEdts[] = { IDC_EDIT_WIDTH,IDC_EDIT_HEIGHT };
			for (int i = 0; i < sizeof(uEdts) / sizeof(UINT); i++) {
				CRect rc;
				GetDlgItem(uEdts[i])->GetWindowRect(&rc);
				ScreenToClient(&rc);
				rc.InflateRect(2, 2);
				Color clrBorder = m_iSelItem == 5 ? pSkinMgr->m_clrDlgEditBorder : pSkinMgr->m_clrDlgEditBorderCold;
				
				Color clrBg = m_iSelItem == 5 ? pSkinMgr->m_clrDlgEditBg : pSkinMgr->m_clrDlgEditBgCold;
				CSkinMgr::DrawRoundRect(g, rc, 6, 1, clrBorder, TRUE, clrBg);

				
				CRect rcU(rc.right + 4, rc.top, rc.right + 4 + w, rc.bottom);
				RectF rf; rf.X = rcU.left; rf.Width = rcU.Width(); rf.Y = rcU.top; rf.Height = rcU.Height();
				CSkinMgr::DrawText(g, csUnit, rf, FALSE, FALSE, TRUE, 
					pSkinMgr->m_clrText61_3, pSkinMgr->m_csFontMain, 12 * 0.75f, FontStyleRegular);
			}
		
		
	}

	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	pWinDC->Release();
	memBmp.DeleteObject();
	memDC.DeleteDC();
}
void CPhotoPageSizeDlg::OnLButtonUp(UINT nFlags, CPoint point)
{
	UINT uStcs[] = { IDC_STATIC_ITEM1,IDC_STATIC_ITEM2,IDC_STATIC_ITEM3,IDC_STATIC_ITEM4,
		IDC_STATIC_ITEM5,IDC_STATIC_ITEM6 };
	int iSelItem = m_iSelItem;
	for (int i = 0; i < sizeof(uStcs) / sizeof(UINT); i++) {
		CRect rc;
		GetDlgItem(uStcs[i])->GetWindowRect(&rc);
		ScreenToClient(&rc);
		if (rc.PtInRect(point)) {
			m_iSelItem = i;
			break;
		}
	}
	if (m_iSelItem >= 0 && m_iSelItem < 5) {
		GetCurrentSel(m_iSelItem, m_csCurItemTitle, m_fW, m_fH);
		EndDialog(IDOK);
		return;
	}
	if (iSelItem != m_iSelItem) {
		Invalidate();	
	}
	UINT uEdts[] = { IDC_EDIT_WIDTH,IDC_EDIT_HEIGHT };
	for (int i = 0; i < sizeof(uEdts) / sizeof(UINT); i++) {
		GetDlgItem(uEdts[i])->EnableWindow(m_iSelItem == 5);
	}
	
	CDialogEx::OnLButtonUp(nFlags, point);
}
void CPhotoPageSizeDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
	CRect rcClient;
	GetClientRect(&rcClient);
	if (!rcClient.PtInRect(point)) {
		GetCurrentSel(m_iSelItem, m_csCurItemTitle, m_fW, m_fH);
		CDialogEx::EndDialog(IDCANCEL);
		return;
	}
	CDialogEx::OnLButtonDown(nFlags, point);
}
void CPhotoPageSizeDlg::OnOK()
{
	GetCurrentSel(m_iSelItem, m_csCurItemTitle, m_fW, m_fH);
	CDialogEx::OnOK();
}
void CPhotoPageSizeDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	CWnd::OnMouseMove(nFlags, point);

	::SetCursor(::LoadCursor(NULL, IDC_ARROW));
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
	UINT uStcs[] = { IDC_STATIC_ITEM1,IDC_STATIC_ITEM2,IDC_STATIC_ITEM3,
		IDC_STATIC_ITEM4,IDC_STATIC_ITEM5,IDC_STATIC_ITEM6 };
	int iHov = m_iHovItem;
	for (int i = 0; i < sizeof(uStcs) / sizeof(UINT); i++) {
		CRect rc;
		GetDlgItem(uStcs[i])->GetWindowRect(&rc);
		ScreenToClient(&rc);
		if (rc.PtInRect(point)) {
			m_iHovItem = i;
			break;
		}
	}
	if (iHov != m_iHovItem) {
		CRect rc1;
		if (iHov >= 0) {
			GetDlgItem(uStcs[iHov])->GetWindowRect(&rc1);
			ScreenToClient(&rc1);
		}
		CRect rc2;
		if (m_iHovItem >= 0) {
			GetDlgItem(uStcs[m_iHovItem])->GetWindowRect(&rc2);
			ScreenToClient(&rc2);
		}
		CRect rcInv;
		rcInv.UnionRect(rc1, rc2);
		rcInv.InflateRect(4, 0);
		InvalidateRect(rcInv);
	}
	if (GetCapture() != this) {
		SetCapture();
	}

	if (m_iSelItem == 5) {
		UINT uEdts[] = { IDC_EDIT_WIDTH,IDC_EDIT_HEIGHT };
		for (int i = 0; i < sizeof(uEdts) / sizeof(UINT); i++) {
			CRect rc;
			GetDlgItem(uEdts[i])->GetWindowRect(&rc);
			ScreenToClient(&rc);
			rc.InflateRect(2, 2);
			if (rc.PtInRect(point)) {
				ReleaseCapture();
			}
		}
	}
	
	
}
LRESULT CPhotoPageSizeDlg::OnMouseLeave(WPARAM wParam, LPARAM lParam)
{
	return 0L;
}
LRESULT CPhotoPageSizeDlg::OnMouseHover(WPARAM wParam, LPARAM lParam)
{
	return 0L;
}
BOOL CPhotoPageSizeDlg::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;
}
HBRUSH CPhotoPageSizeDlg::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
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


CPhotoPageSettingsDlg::CPhotoPageSettingsDlg(CWnd* pParent) : CDialogEx(IDD, pParent)
{
	m_uStatus = 0;
	m_hBg = NULL;
	m_bInCmbPageSize = FALSE;
	m_bInStyle1 = m_bInStyle2 = m_bInStyle3 = FALSE;
	m_iPageSize = 3;
	m_csCurPageSize = L"A4(210 ¡Á 297 mm£©";
	m_iSelLayout = -1;
	m_pCheckBmp = NULL;
}
CPhotoPageSettingsDlg::~CPhotoPageSettingsDlg()
{

}
BEGIN_MESSAGE_MAP(CPhotoPageSettingsDlg, CDialogEx)
	
	ON_WM_ERASEBKGND()
	ON_WM_CTLCOLOR()
	ON_WM_PAINT()
	ON_WM_LBUTTONUP()
	ON_WM_LBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_MESSAGE(WM_MOUSELEAVE, OnMouseLeave)
	ON_MESSAGE(WM_MOUSEHOVER, OnMouseHover)
END_MESSAGE_MAP()
LRESULT CPhotoPageSettingsDlg::DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	LRESULT lrst = CDialogEx::DefWindowProc(message, wParam, lParam);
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
void CPhotoPageSettingsDlg::OnPaperChanged(int iPaper, const CString& csItem, int w, int h)
{
	m_iPageSize = iPaper;
	m_csCurPageSize = csItem;
	
	if (w > 0 && h > 0) {
		CPhotoBookView* pView = (CPhotoBookView*)GetParent();
		if (pView) {
			pView->OnPaperChange(iPaper, w, h);
		}
	}

	InvalidateRect(m_rcCmbPageSize);
}
BOOL CPhotoPageSettingsDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	theApp.EnableWindowRoundedCorners(GetSafeHwnd(), DWMWCP_ROUNDSMALL_A);
	
	
	

	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));
	
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	m_pCheckBmp = pSkinMgr->LoadPDFPage(IDR_PDF_PHOTOMBOOK_CHCEK, 0, 22, 22);

	UINT uStcs[] = { IDC_STATIC_TITLE,IDC_STATIC_PAGESIZE,IDC_STATIC_COMBOX_PAGESIZE,
	IDC_STATIC_LAYOUTSTYLE,IDC_STATIC_PHOTODEMO,IDC_STATIC_STYLE1,IDC_STATIC_STYLE2,IDC_STATIC_STYLE3
	 };
	
	for (int i = 0; i < sizeof(uStcs) / sizeof(UINT); i++) {
		GetDlgItem(uStcs[i])->ShowWindow(SW_HIDE);
		if (uStcs[i] == IDC_STATIC_COMBOX_PAGESIZE) {
			GetDlgItem(uStcs[i])->GetWindowRect(&m_rcCmbPageSize);
			ScreenToClient(&m_rcCmbPageSize);
		}

		if (uStcs[i] == IDC_STATIC_PHOTODEMO) {
			GetDlgItem(uStcs[i])->GetWindowRect(&m_rcStyleDemo1);
			ScreenToClient(&m_rcStyleDemo1);
		}
		int w = m_rcStyleDemo1.Width();
		int h = m_rcStyleDemo1.Height();

		if (uStcs[i] == IDC_STATIC_STYLE1) {
			GetDlgItem(uStcs[i])->GetWindowRect(&m_rcStyle1);
			ScreenToClient(&m_rcStyle1);
			








		}

		if (uStcs[i] == IDC_STATIC_STYLE2) {
			GetDlgItem(uStcs[i])->GetWindowRect(&m_rcStyle2);
			ScreenToClient(&m_rcStyle2);
			m_rcStyleDemo2 = m_rcStyleDemo1;
			m_rcStyleDemo2.OffsetRect(m_rcStyle2.left - m_rcStyle1.left, 0);
		}

		if (uStcs[i] == IDC_STATIC_STYLE3) {
			GetDlgItem(uStcs[i])->GetWindowRect(&m_rcStyle3);
			ScreenToClient(&m_rcStyle3);
			m_rcStyleDemo3 = m_rcStyleDemo1;
			m_rcStyleDemo3.OffsetRect(m_rcStyle3.left - m_rcStyle1.left, 0);
		}
		
	}
	m_iSelLayout = 2;
	int cols[] = { 2, 2, 3 };
	int rows[] = { 2, 3, 3 };
	CPhotoBookView* pView = (CPhotoBookView*)GetParent();
	if (pView) {
		pView->OnPhotoLayoutChanged(cols[m_iSelLayout], rows[m_iSelLayout]);
	}
	return TRUE;
}
BOOL CPhotoPageSettingsDlg::DestroyWindow()
{
	::DeleteObject(m_hBg);
	if (m_pCheckBmp) {
		m_pCheckBmp->Release();
	}
	return CDialogEx::DestroyWindow();
}
static void _DrawCombo(CDC* pDC, Gdiplus::Graphics& g,
	IPDF_WindowsDevice* pWinDC, CRect rcBtn, IPDF_DIBitmap* pIcon, IPDF_DIBitmap* pDropBmp,
	Color clr_fill, Color clr_border,
	const CString& csText)
{

	CSkinMgr::DrawRoundRect(g, rcBtn, 6, 1, clr_border, TRUE, clr_fill);
	CRect rcDrop = rcBtn;
	int margin = 10;
	rcDrop.right -= margin;
	int w = pDropBmp ? pDropBmp->GetWidth() : 12;
	rcDrop.left = rcDrop.right - w;
	rcDrop.top = rcBtn.top + (rcBtn.Height() - w) / 2;
	rcDrop.bottom = rcDrop.top + w;
	if (pDropBmp) {
		pWinDC->SetDIBits(pDropBmp, rcDrop.left, rcDrop.top);
	}
	int left = rcBtn.left + margin;
	if (pIcon) {
		int top = rcBtn.top + (rcBtn.Height() - pIcon->GetHeight()) / 2;
		pWinDC->SetDIBits(pIcon, left, top);
		left += pIcon->GetWidth();
	}
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	RectF rf; rf.X = left; rf.Width = rcDrop.left - left; rf.Y = rcBtn.top; rf.Height = rcBtn.Height();
	CSkinMgr::DrawText(g, csText, rf, FALSE, TRUE, TRUE,
		pSkinMgr->m_clrText89, pSkinMgr->m_csFontMain, 12 * 0.75f, FontStyleRegular);
}
void CPhotoPageSettingsDlg::OnPaint()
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
	
	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	pWinDC->Attach(memDC.GetSafeHdc());
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CSkinMgr::FilleRect(g, rcClient, pSkinMgr->m_clrDlgBg);

	UINT uStcs[] = { IDC_STATIC_TITLE,IDC_STATIC_PAGESIZE,IDC_STATIC_LAYOUTSTYLE };
	for (int i = 0; i < sizeof(uStcs) / sizeof(UINT); i++) {
		CRect rc;
		GetDlgItem(uStcs[i])->GetWindowRect(&rc);
		ScreenToClient(&rc);
		if ((uStcs[i]) == IDC_STATIC_TITLE) {
			CRect rcT = rcClient;
			rcT.bottom = rc.bottom;
			CSkinMgr::FilleRect(g, rcT, pSkinMgr->m_clrDlgTitleBarBg, TRUE);
		}
		CString cs;
		GetDlgItemText(uStcs[i], cs);
		RectF rf;
		rf.X = rc.left; rf.Width = rc.Width(); rf.Y = rc.top; rf.Height = rc.Height();
		CSkinMgr::DrawText(g, cs, rf, FALSE, FALSE, TRUE, 
			pSkinMgr->m_clrText61, pSkinMgr->m_csFontMain, 14 * 0.75f, FontStyleBold);
		if ((uStcs[i]) == IDC_STATIC_TITLE) {
			int bottom = rc.bottom;
			CSkinMgr::DrawLine(g, pSkinMgr->m_clrDlgSep, 1, rcClient.left, bottom, rcClient.right, bottom);
		}
	}
	
	Color clrBg = m_bInCmbPageSize ? pSkinMgr->m_clrDlgCmbBg : pSkinMgr->m_clrTransPaneCmbEngineBg;
	Color clrBorder = m_bInCmbPageSize ? pSkinMgr->m_clrDlgCmbBorderHov : pSkinMgr->m_clrDlgCmbBorder;
	_DrawCombo(&memDC, g, pWinDC, m_rcCmbPageSize, NULL, 
		pSkinMgr->GetDropArrowBmp(), clrBg, clrBorder, m_csCurPageSize);

	_DrawLayoutModes(g, pWinDC);

	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	pWinDC->Release();
	memBmp.DeleteObject();
	memDC.DeleteDC();
}
void CPhotoPageSettingsDlg::_DrawLayoutModes(Gdiplus::Graphics& g, IPDF_WindowsDevice* pWinDC)
{
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	Color clrBg = pSkinMgr->m_clrPhotoLayoutModeBg;
	Color clrBorder = m_bInStyle1 ? pSkinMgr->m_clrPhotoLayoutModeBorderHov : pSkinMgr->m_clrPhotoLayoutModeBorder;
	if (m_iSelLayout == 0) {
		clrBorder = pSkinMgr->m_clrPhotoLayoutModeBorderHov;
	}
	CSkinMgr::DrawRoundRect(g, m_rcStyle1, 6, 1, clrBorder, TRUE, clrBg);
	if (m_iSelLayout == 0) {
		
		if (m_pCheckBmp) {
			int left = m_rcStyle1.right - m_pCheckBmp->GetWidth()/2;
			int top = m_rcStyle1.top - m_pCheckBmp->GetHeight()/2;
			pWinDC->SetDIBits(m_pCheckBmp, left - 4, top + 4);
		}
	}
	int nSquareW = 32;
	int nSquareH = 32;
	int nSpace = 4;
	int left = m_rcStyleDemo1.left + (m_rcStyleDemo1.Width() - (2 * nSquareW + nSpace)) / 2;
	int top = m_rcStyleDemo1.top + (m_rcStyleDemo1.Height() - (2 * nSquareH + nSpace)) / 2;
	int xStart = left;
	int yStart = top;
	for (int i = 0; i < 4; i++) {
		CRect rc(xStart, yStart, xStart + nSquareW, yStart + nSquareH);
		CSkinMgr::DrawRoundRect(g, rc, 1.6f, 0.81f, 
			pSkinMgr->m_clrPhotoLayoutModeSquareBorder, TRUE, pSkinMgr->m_clrPhotoLayoutModeBorderBg);
		xStart += nSquareW + nSpace;
		if ((i % 2) == 1) {
			xStart = left;
			yStart += nSquareH + nSpace;
		}
	}

	CRect rcDesc(m_rcStyleDemo1.left, m_rcStyleDemo1.bottom, m_rcStyleDemo1.right, m_rcStyle1.bottom);
	CString cs = L"2¡Á2";
	RectF rf; rf.X = rcDesc.left; rf.Width = rcDesc.Width(); rf.Y = rcDesc.top; rf.Height = rcDesc.Height();
	CSkinMgr::DrawText(g, cs, rf, TRUE, FALSE, TRUE,
		pSkinMgr->m_clrPhotoViewThumPageIndex, pSkinMgr->m_csFontMain, 16 * 0.75f, FontStyleRegular);


	clrBorder = m_bInStyle2 ? pSkinMgr->m_clrPhotoLayoutModeBorderHov : pSkinMgr->m_clrPhotoLayoutModeBorder;
	if (m_iSelLayout == 1) {
		clrBorder = pSkinMgr->m_clrPhotoLayoutModeBorderHov;
	}
	CSkinMgr::DrawRoundRect(g, m_rcStyle2, 6, 1, clrBorder, TRUE, clrBg);
	if (m_iSelLayout == 1) {
		if (m_pCheckBmp) {
			int left = m_rcStyle2.right - m_pCheckBmp->GetWidth() / 2;
			int top = m_rcStyle2.top - m_pCheckBmp->GetHeight() / 2;
			pWinDC->SetDIBits(m_pCheckBmp, left - 4, top + 4);
		}
	}

	nSquareW = 21;
	nSquareH = 32;
	nSpace = 4;
	left = m_rcStyleDemo2.left + (m_rcStyleDemo2.Width() - (3 * nSquareW + 2*nSpace)) / 2;
	top = m_rcStyleDemo2.top + (m_rcStyleDemo2.Height() - (2 * nSquareH + nSpace)) / 2;
	xStart = left;
	yStart = top;
	for (int i = 0; i < 6; i++) {
		CRect rc(xStart, yStart, xStart + nSquareW, yStart + nSquareH);
		CSkinMgr::DrawRoundRect(g, rc, 1.6f, 0.81f,
			pSkinMgr->m_clrPhotoLayoutModeSquareBorder, TRUE, pSkinMgr->m_clrPhotoLayoutModeBorderBg);
		xStart += nSquareW + nSpace;
		if (i==2) {
			xStart = left;
			yStart += nSquareH + nSpace;
		}
	}
	
	rcDesc = CRect(m_rcStyleDemo2.left, m_rcStyleDemo2.bottom, m_rcStyleDemo2.right, m_rcStyle2.bottom);
	cs = L"2¡Á3";
	rf.X = rcDesc.left; rf.Width = rcDesc.Width(); rf.Y = rcDesc.top; rf.Height = rcDesc.Height();
	CSkinMgr::DrawText(g, cs, rf, TRUE, FALSE, TRUE,
		pSkinMgr->m_clrPhotoViewThumPageIndex, pSkinMgr->m_csFontMain, 16 * 0.75f, FontStyleRegular);

	clrBorder = m_bInStyle3 ? pSkinMgr->m_clrPhotoLayoutModeBorderHov : pSkinMgr->m_clrPhotoLayoutModeBorder;
	if (m_iSelLayout == 2) {
		clrBorder = pSkinMgr->m_clrPhotoLayoutModeBorderHov;
	}
	CSkinMgr::DrawRoundRect(g, m_rcStyle3, 6, 1, clrBorder, TRUE, clrBg);
	if (m_iSelLayout == 2) {
		if (m_pCheckBmp) {
			int left = m_rcStyle3.right - m_pCheckBmp->GetWidth() / 2;
			int top = m_rcStyle3.top - m_pCheckBmp->GetHeight() / 2;
			pWinDC->SetDIBits(m_pCheckBmp, left-4, top + 4);
		}
	}
	nSquareW = 22;
	nSquareH = 22;
	nSpace = 4;
	left = m_rcStyleDemo3.left + (m_rcStyleDemo3.Width() - (3 * nSquareW + 2 * nSpace)) / 2;
	top = m_rcStyleDemo3.top + (m_rcStyleDemo3.Height() - (3 * nSquareH + 2*nSpace)) / 2;
	xStart = left;
	yStart = top;
	for (int i = 0; i < 9; i++) {
		CRect rc(xStart, yStart, xStart + nSquareW, yStart + nSquareH);
		CSkinMgr::DrawRoundRect(g, rc, 1.6f, 0.81f,
			pSkinMgr->m_clrPhotoLayoutModeSquareBorder, TRUE, pSkinMgr->m_clrPhotoLayoutModeBorderBg);
		xStart += nSquareW + nSpace;
		if ((i % 3) == 2) {
			xStart = left;
			yStart += nSquareH + nSpace;
		}
	}
	
	rcDesc = CRect(m_rcStyleDemo3.left, m_rcStyleDemo3.bottom, m_rcStyleDemo3.right, m_rcStyle3.bottom);
	cs = L"3¡Á3";
	rf.X = rcDesc.left; rf.Width = rcDesc.Width(); rf.Y = rcDesc.top; rf.Height = rcDesc.Height();
	CSkinMgr::DrawText(g, cs, rf, TRUE, FALSE, TRUE,
		pSkinMgr->m_clrPhotoViewThumPageIndex, pSkinMgr->m_csFontMain, 16 * 0.75f, FontStyleRegular);
}
void CPhotoPageSettingsDlg::OnLButtonUp(UINT nFlags, CPoint point)
{
	if (m_rcCmbPageSize.PtInRect(point) && m_rcCmbPageSize.PtInRect(m_ptLBtnDown)) {
		OnClickCmbPageSize();
		return;
	}
	int cols[] = { 2, 2, 3 };
	int rows[] = { 2, 3, 3 };
	int iSelLayout = m_iSelLayout;
	CPhotoBookView* pView = (CPhotoBookView*)GetParent();
	CRect* rects[] = { &m_rcStyle1, &m_rcStyle2, &m_rcStyle3 };
	for (int i = 0; i < sizeof(rects) / sizeof(CRect*); i++) {
		if (rects[i]->PtInRect(m_ptLBtnDown) && rects[i]->PtInRect(point)) {
			m_iSelLayout = i;
			CRect rc;
			rc.UnionRect(m_rcStyle1, m_rcStyle2);
			rc.UnionRect(rc, m_rcStyle3);
			rc.top -= 24;
			rc.right += 24;
			InvalidateRect(rc);

			if (m_iSelLayout >= 0 && iSelLayout != m_iSelLayout && m_iSelLayout < (sizeof(cols)/sizeof(int))) {
				if (pView) {
					pView->OnPhotoLayoutChanged(cols[m_iSelLayout], rows[m_iSelLayout]);
				}
			}
			
			return;
		}
	}

}
void CPhotoPageSettingsDlg::OnClickCmbPageSize()
{
	CPhotoPageSizeDlg dlg(this);
	dlg.m_rcParentCmb = m_rcCmbPageSize;
	ClientToScreen(dlg.m_rcParentCmb);
	dlg.SetSel(m_iPageSize);
	if (5 == m_iPageSize) {
		dlg.SetPaperSize(m_paperW, m_paperH);
	}
	dlg.DoModal();
	
	dlg.GetSelPaperSize(m_iPageSize, m_csCurPageSize, m_paperW, m_paperH);
	OnPaperChanged(m_iPageSize, m_csCurPageSize, m_paperW, m_paperH);
	if (5 == m_iPageSize) {
		CString cs;
		cs.Format(L"|%d¡Á%d mm", m_paperW, m_paperH);
		m_csCurPageSize += cs;
	}
	m_bInCmbPageSize = FALSE;
	InvalidateRect(m_rcCmbPageSize);
}
void CPhotoPageSettingsDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
	m_ptLBtnDown = point;
}
void CPhotoPageSettingsDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	CWnd::OnMouseMove(nFlags, point);

	::SetCursor(::LoadCursor(NULL, IDC_ARROW));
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
	BOOL bHov = m_bInCmbPageSize;
	m_bInCmbPageSize = m_rcCmbPageSize.PtInRect(point);
	if (bHov != m_bInCmbPageSize) {
		InvalidateRect(m_rcCmbPageSize);
	}
	bHov = m_bInStyle1;
	m_bInStyle1 = m_rcStyle1.PtInRect(point);
	if (bHov != m_bInStyle1) {
		InvalidateRect(m_rcStyle1);
	}
	bHov = m_bInStyle2;
	m_bInStyle2 = m_rcStyle2.PtInRect(point);
	if (bHov != m_bInStyle2) {
		InvalidateRect(m_rcStyle2);
	}
	bHov = m_bInStyle3;
	m_bInStyle3 = m_rcStyle3.PtInRect(point);
	if (bHov != m_bInStyle3) {
		InvalidateRect(m_rcStyle3);
	}
}
LRESULT CPhotoPageSettingsDlg::OnMouseLeave(WPARAM wParam, LPARAM lParam)
{
	return 0L;
}
LRESULT CPhotoPageSettingsDlg::OnMouseHover(WPARAM wParam, LPARAM lParam)
{
	return 0L;
}
BOOL CPhotoPageSettingsDlg::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;
}
HBRUSH CPhotoPageSettingsDlg::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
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



static void DrawRoundImage(Gdiplus::Graphics* pGraphics, Image* pImage, CRect rc, int radius)
{
	if (pImage == NULL || pImage->GetLastStatus() != Ok)
		return;

	

	


}
float mmToPt(float mm)
{
	return mm * 72.0f / 25.4f;
}


float ptToMm(float pt)
{
	return pt * 25.4f / 72.0f;
}


void PhotoNode::LoadImg()
{
	m_pImg = Image::FromFile(m_csFile.AllocSysString());
	if (m_pImg == NULL || m_pImg->GetLastStatus() != Ok)
	{
		delete m_pImg;
		m_pImg = NULL;
	}
}
CThumbPage::CThumbPage(PaperType paperType, int cols, int rows) :m_nPageIndex(0) {
	m_paper = paperType;
	m_cols = cols;
	m_rows = rows;
}
CThumbPage::~CThumbPage() { m_lstPhotos.clear(); }


void CThumbPage::CalculateLayout(const PageMargins& margins,float hSpacing,float vSpacing)
{
	m_lsLayouts.clear();

	float contentW = m_paperW - margins.left - margins.right;
	float contentH = m_paperH - margins.top - margins.bottom;

	float totalHSpace = (m_cols - 1) * hSpacing;
	float totalVSpace = (m_rows - 1) * vSpacing;

	float availW = contentW - totalHSpace;
	float availH = contentH - totalVSpace;

	float cellW = availW / m_cols;
	float cellH = availH / m_rows;

	
	auto itNode = m_lstPhotos.begin();

	for (int row = 0; row < m_rows && itNode != m_lstPhotos.end(); row++)
	{
		for (int col = 0; col < m_cols && itNode != m_lstPhotos.end(); col++)
		{
			PhotoNode* pNode = *itNode;
			itNode++;

			float ratio = (pNode->m_nHVMode == 1)
				? DEFAULT_RATIO_VERTICAL
				: DEFAULT_RATIO_HORIZONTAL;

			float picW=0.f, picH=0.f;
			if (cellW / cellH > ratio)
			{
				picH = cellH;
				picW = picH * ratio;
			}
			else
			{
				picW = cellW;
				picH = picW / ratio;
			}

			float ox = (cellW - picW) * 0.5f;
			float oy = (cellH - picH) * 0.5f;

			PhotoLayout item;
			item.x = margins.left + col * cellW + col * hSpacing + ox;
			item.y = margins.top + row * cellH + row * vSpacing + oy;
			item.width = picW;
			item.height = picH;

			m_lsLayouts.push_back(item);
		}
	}

}



void CThumbPage::DrawThumbnailImage(Gdiplus::Graphics& g, int xStart, int yStart, int targetWidth, int targetHeight)
{
	
	REAL paperRatio = m_paperW / m_paperH;
	REAL targetRatio = (REAL)targetWidth / targetHeight;
	REAL scale = 1.0f;

	if (targetRatio > paperRatio)
		scale = (REAL)targetHeight / m_paperH;
	else
		scale = (REAL)targetWidth / m_paperW;

	INT renderW = (INT)(m_paperW * scale);
	INT renderH = (INT)(m_paperH * scale);

	





	
	
	if (m_lsLayouts.empty()) return;

	auto itNode = m_lstPhotos.begin();
	const REAL cornerRadius = 8.0f; 



	
	for (const PhotoLayout& item : m_lsLayouts)
	{
		if (itNode == m_lstPhotos.end()) break;
		PhotoNode* pNode = *itNode;
		++itNode;

		
		REAL x = item.x * scale + xStart;
		REAL y = item.y * scale + yStart;
		REAL w = item.width * scale;
		REAL h = item.height * scale;

		
		
		
		GraphicsPath path;
		path.AddArc(x, y, cornerRadius, cornerRadius, 180, 90);              
		path.AddArc(x + w - cornerRadius, y, cornerRadius, cornerRadius, 270, 90); 
		path.AddArc(x + w - cornerRadius, y + h - cornerRadius, cornerRadius, cornerRadius, 0, 90); 
		path.AddArc(x, y + h - cornerRadius, cornerRadius, cornerRadius, 90, 90);  
		path.CloseAllFigures();

		
		GraphicsState state = g.Save();
		g.SetClip(&path); 

		
		
		if (!pNode->m_pImg) {
			pNode->LoadImg();
		}
		if (pNode->m_pImg)
		{
			if(!pNode->m_pPreviewImg){
				pNode->m_pPreviewImg = new Bitmap(w, h);
				Gdiplus::Graphics g2(pNode->m_pPreviewImg);
				g2.DrawImage(pNode->m_pImg, 0.f, 0.f, w, h);
			}
			
			g.DrawImage(pNode->m_pPreviewImg, x, y, w, h);
		}
		else
		{
			
			SolidBrush brushError(Color(220, 220, 220));
			g.FillRectangle(&brushError, x, y, w, h);
		}
		

		
		
		g.Restore(state);

		
		
		
	
	
	}
}



CPhotoBookView::CPhotoBookView()
{
	m_uStatus = 0;
	m_pSettingsDlg = NULL;
	m_pBmpEmpty = NULL;
	m_pBmpPlus = NULL;
	m_pBmpPlusHov = NULL;
	m_pBmpPrevViewDel = NULL;
	m_pBmpPhotoDel = NULL;
	m_nMaxWidth = 0;

	m_bInAddBtn = FALSE;
	m_bInApplyBtn = FALSE;

	m_pPhotoHead = NULL;
	m_bDragging = FALSE;
	
	m_nScrollOffset = 0;
	m_nPreviewScrollOffset = 0;
	m_nMaxPagesHeight = 0;
	
	m_nRows = 2;
	m_nCols = 2;
	m_nPaper = PAPER_A4;
	m_customPaper = CSize(612, 795);

	m_pCurHovPage = NULL;
	m_pCurHovNode = NULL;

	m_pVScrollBar = NULL;
	m_pHScrollBar = NULL;
	m_pInsertAfterNode = NULL;
	
}
CPhotoBookView::~CPhotoBookView()
{
	PhotoNode* p = m_pPhotoHead;
	while (p)
	{
		PhotoNode* tmp = p;
		p = p->m_pNext;
		delete tmp;
	}
	
	for (auto p : m_vPages) delete p;
	m_vPages.clear();
}
void CPhotoBookView::GetPageSize(PaperType ePaper, float& ptW, float& ptH)
{
	switch (ePaper)
	{
	case PAPER_LETTER: {
		ptW = mmToPt(216.f);
		ptH = mmToPt(279.f);
		break;
	}
	case PAPER_LETTER_H: {
		ptW = mmToPt(279.f);
		ptH = mmToPt(216.f);
		break;
	}
	case PAPER_PORTRAIT: {
		ptW = mmToPt(203.f);
		ptH = mmToPt(254.f);
		break;
	}
	case PAPER_A4: {
		ptW = mmToPt(210.f);
		ptH = mmToPt(297.f);
		break;
	}
	case PAPER_A5: {
		ptW = mmToPt(148.f);
		ptH = mmToPt(210.f);
		break;
	}
	case PAPER_CUSTOM:
	{
		ptW = mmToPt(m_customPaper.cx);
		ptH = mmToPt(m_customPaper.cy);
		break;
	}
	default:
		ptW = 0;
		ptH = 0;
		break;
	}

}
void CPhotoBookView::DeletePhotos(list<PhotoNode*>& ls)
{
	for (auto pNode : ls)
	{
		if (pNode->m_pPrev) pNode->m_pPrev->m_pNext = pNode->m_pNext;
		if (pNode->m_pNext) pNode->m_pNext->m_pPrev = pNode->m_pPrev;
		if (m_pPhotoHead == pNode) m_pPhotoHead = pNode->m_pNext;
		delete pNode;
	}
	ls.clear();
}
void CPhotoBookView::OnPaperChange(int iPaper, int w, int h)
{
	
	switch (iPaper)
	{
	case 0:
		m_nPaper = PAPER_LETTER;
		break;
	case 1:
		m_nPaper = PAPER_LETTER_H;
		break;
	case 2:
		m_nPaper = PAPER_PORTRAIT;
		break;
	case 3:
		m_nPaper = PAPER_A4;
		break;
	case 4:
		m_nPaper = PAPER_A5;
		break;
	case 5:
	{
		m_nPaper = PAPER_CUSTOM;
		m_customPaper.cx = w;
		m_customPaper.cy = h;
		break;
	}
	default:
		break;
	}
	if (m_pPhotoHead) {
		PhotoNode* p = m_pPhotoHead;
		while (p) {
			if (p->m_pPreviewImg) {
				delete p->m_pPreviewImg;
				p->m_pPreviewImg = NULL;
			}
			p = p->m_pNext;
		}
		GeneratePages();
		LayoutPages();
		m_nPreviewScrollOffset = 0;
		SetScrolls();
		InvalidateRect(m_rcPreView);
	}
	
}

void CPhotoBookView::OnPhotoLayoutChanged(int cols, int rows)
{
	m_nCols = cols;
	m_nRows = rows;
	if (m_pPhotoHead) {
		PhotoNode* p = m_pPhotoHead;
		while (p) {
			if (p->m_pPreviewImg) {
				delete p->m_pPreviewImg;
				p->m_pPreviewImg = NULL;
			}
			p = p->m_pNext;
		}
		GeneratePages();
		LayoutPages();
		m_nPreviewScrollOffset = 0;
		SetScrolls();
		InvalidateRect(m_rcPreView);
	}
}
BEGIN_MESSAGE_MAP(CPhotoBookView, CWnd)
	ON_WM_PAINT()
	ON_WM_CREATE()
	ON_WM_DESTROY()
	ON_WM_PAINT()
	ON_WM_SIZE()
	ON_WM_LBUTTONUP()
	ON_WM_LBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_WM_MOUSEWHEEL()
	ON_WM_RBUTTONDOWN()
	ON_WM_RBUTTONUP()
	ON_WM_ERASEBKGND()
	ON_WM_KEYDOWN()
	ON_WM_KEYUP()
	ON_WM_HSCROLL()
	ON_WM_VSCROLL()
	ON_MESSAGE(WM_AMD_THEME_CHANGED, &CPhotoBookView::OnThemeChanged)
END_MESSAGE_MAP()

BOOL CPhotoBookView::PreTranslateMessage(MSG* pMsg)
{
	









	return CWnd::PreTranslateMessage(pMsg);
}
int CPhotoBookView::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	
	






	m_pSettingsDlg = new CPhotoPageSettingsDlg;
	m_pSettingsDlg->Create(IDD_PHOTOSETTINGS, this);
	
	m_pBmpEmpty = CSkinMgr::LoadPDFPage(IDR_PDF_PHOTOMBOOK_EMPTY, 0, 364, 290);
	
	CSkinMgr::Get()->ThemeMonochromeBitmap(m_pBmpEmpty);
	m_pBmpPlus = CSkinMgr::LoadPDFPage(IDR_PDF_PHOTOMBOOK_PLUS, 0, 12, 12);
	m_pBmpPlusHov = CSkinMgr::LoadPDFPage(IDR_PDF_PHOTOMBOOK_PLUS, 1, 12, 12);
	m_pBmpPrevViewDel = CSkinMgr::LoadPDFPage(IDR_PDF_PHOTOMBOOK_PREVIEW_DELBTN, 0, 34, 34);
	m_pBmpPhotoDel = CSkinMgr::LoadPDFPage(IDR_PDF_PHOTOMBOOK_PREVIEW_DELBTN, 0, 24, 24);

	m_csEmptyTitle = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PHOTOBOOK_EMPTY_TITLE);
	m_csEmptyDesc = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PHOTOBOOK_EMPTY_DESC);
	m_csAddImgs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PHOTOBOOK_ADDIMG);
	m_csApply = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PHOTOBOOK_APPLY);
	m_csImgs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PHOTOBOOK_IMAGES);
	m_csDragTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PHOTOBOOK_DRAGTIP);
	m_csPreView = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PHOTOBOOK_PREVIEW);

	return 0;

}

void CPhotoBookView::_CalcEmptyEmlements()
{
	int left = 0;
	int top = 0;
	int width = 0;
	int height = 0;
	int nBmpW = 0;
	int nBmpH = 0;
	if (m_pBmpEmpty) {
		nBmpW = m_pBmpEmpty->GetWidth();
		nBmpH = m_pBmpEmpty->GetHeight();
		height = nBmpH;
	}
	int nImgTitleSpace = 12;
	CDC* pDC = GetDC();
	Gdiplus::Graphics g(pDC->GetSafeHdc());
	g.SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAlias);
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	int w = 0; int h = 0;
	CSkinMgr::MeasureText(g, m_csEmptyTitle, CSkinMgr::Get()->m_csFontMain, 16 * 0.75f, FontStyleBold, w, h);
	width = max(width, nBmpW);
	height += nImgTitleSpace + h;
	int nTitleDescSpace = 8;

	int wDesc = 0; int hDesc = 0;
	CSkinMgr::MeasureText(g, m_csEmptyDesc, CSkinMgr::Get()->m_csFontMain, 14 * 0.75f, FontStyleRegular, wDesc, hDesc);
	width = max(width, wDesc);

	height += nTitleDescSpace + hDesc;
	int nDescBtnSpace = 20;

	int nBtnW = 206;
	int nBtnH = 50;
	width = max(width, nBtnW);
	height += nDescBtnSpace + nBtnH;

	left = m_rcRight.left + (m_rcRight.Width() - width) / 2;
	top = m_rcRight.top + (m_rcRight.Height() - height) / 2;

	ReleaseDC(pDC);
	

	m_rcEmptyImg = m_rcRight;
	m_rcEmptyImg.left = left;
	m_rcEmptyImg.top = top;
	m_rcEmptyImg.right = left + nBmpW;
	m_rcEmptyImg.bottom = top + nBmpH;
	int y = m_rcEmptyImg.bottom + nImgTitleSpace;

	m_rcEmptyTitle = m_rcRight;
	m_rcEmptyTitle.left = left+(width - w)/2;
	m_rcEmptyTitle.top = y;
	m_rcEmptyTitle.right = m_rcEmptyTitle.left + w;
	m_rcEmptyTitle.bottom = y + h;

	y += h + nTitleDescSpace;
	m_rcEmptyDesc = m_rcRight;
	m_rcEmptyDesc.left = left + (width - wDesc) / 2;
	m_rcEmptyDesc.top = y;
	m_rcEmptyDesc.right = m_rcEmptyDesc.left + wDesc;
	m_rcEmptyDesc.bottom = y + hDesc;

	y += hDesc + nDescBtnSpace;
	m_rcBtnAdd = m_rcRight;
	m_rcBtnAdd.left = left + (width - nBtnW) / 2;
	m_rcBtnAdd.top = y;
	m_rcBtnAdd.right = m_rcBtnAdd.left + nBtnW;
	m_rcBtnAdd.bottom = y + nBtnH;

	m_rcPhotoArea.SetRectEmpty();
	m_rcToolArea.SetRectEmpty();
	m_rcPreView.SetRectEmpty();
}
void CPhotoBookView::_CalcRightEmlements()
{
	int nMarginV = 16;
	int nImages = CountImages();
	CString csTitle;
	csTitle.Format(m_csImgs, nImages);

	CDC* pDC = GetDC();
	Gdiplus::Graphics g(pDC->GetSafeHdc());
	g.SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAlias);
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);

	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	int w = 0, h = 0;
	CSkinMgr::MeasureText(g, csTitle, pSkinMgr->m_csFontMain, 16 * 0.75f, FontStyleBold, w, h);
	int nTextSpace = 8;
	int h2 = 0;
	CSkinMgr::MeasureText(g, m_csDragTip, pSkinMgr->m_csFontMain, 14 * 0.75f, FontStyleRegular, w, h2);
	int nToolsH = h+nTextSpace+h2+16;

	int h3 = 0;
	CSkinMgr::MeasureText(g, m_csPreView, pSkinMgr->m_csFontMain, 16 * 0.75f, FontStyleBold, w, h3);
	
	ReleaseDC(pDC);

	int nImageH = 106;
	int nSpace = 16;
	int nScrollBarH = 16;
	int nToolAreaH = nToolsH + nSpace + nImageH + nScrollBarH;
	m_rcToolArea = m_rcRight;
	m_rcToolArea.bottom = m_rcToolArea.top + nToolAreaH;

	m_rcPreviewTitle = m_rcRight;
	m_rcPreviewTitle.top = m_rcToolArea.bottom + nSpace;
	m_rcPreviewTitle.bottom = m_rcPreviewTitle.top + h3;

	m_rcPreView = m_rcRight;
	m_rcPreView.top = m_rcPreviewTitle.bottom + nSpace;
	
	m_rcPhotoArea = m_rcToolArea;
	
	m_rcPhotoArea.top = m_rcToolArea.top + nToolsH;

	m_rcToolArea.DeflateRect(18, 0);
	m_rcPreView.DeflateRect(18, 0);
	m_rcPhotoArea.DeflateRect(18, 0);
	m_rcPreviewTitle.DeflateRect(18, 0);

	LayoutPages();
	SetScrolls();
}
void CPhotoBookView::SetScrolls() {
	if (m_nScrollOffset > 0) {
		int right = 0;
		PhotoNode* p = m_pPhotoHead;
		while (p) {
			right = p->m_rcPos.right - m_nScrollOffset;
			p = p->m_pNext;
		}
		if (right < m_rcPhotoArea.right) {
			m_nScrollOffset -= (m_rcPhotoArea.right - right);
			m_nScrollOffset = max(0, m_nScrollOffset);
		}
	}
	if (m_nPreviewScrollOffset > 0) {
		int bottom = 0;
		for (auto p : m_vPages) {
			bottom = p->m_rcPage.bottom - m_nPreviewScrollOffset;
		}
		if (bottom < m_rcPreView.bottom) {
			m_nPreviewScrollOffset -= (m_rcPreView.bottom - bottom);
			m_nPreviewScrollOffset = max(0, m_nPreviewScrollOffset);
		}
	}
	
	{
		if (m_rcPhotoArea.Width() >= m_nMaxWidth)
		{
			if (m_pHScrollBar) {
				delete m_pHScrollBar;
				m_pHScrollBar = NULL;
			}

		}
		else
		{

			CRect rcScroll;
			if (!m_pHScrollBar) {
				m_pHScrollBar = new CAmdEdt_ScrollBar(this, SB_HORZ);

			}
			int nScrollBarH = 8;
			rcScroll = m_rcPhotoArea;
			rcScroll.top = rcScroll.bottom - nScrollBarH;
			m_pHScrollBar->SetRect(rcScroll);
			m_pHScrollBar->SetScrollInfo(0, m_nMaxWidth, rcScroll.Width() + 1);
			m_pHScrollBar->SetScrollPos(m_nScrollOffset);

			InvalidateRect(&rcScroll);
		}
	}
	
	{
		if (m_rcPreView.Height() >= m_nMaxPagesHeight)
		{
			if (m_pVScrollBar) {
				delete m_pVScrollBar;
				m_pVScrollBar = NULL;
			}

		}
		else
		{

			CRect rcScroll;
			if (!m_pVScrollBar) {
				m_pVScrollBar = new CAmdEdt_ScrollBar(this, SB_VERT);

			}
			int nScrollBarH = 8;
			rcScroll = m_rcPreView;
			rcScroll.left = rcScroll.right;
			rcScroll.right += nScrollBarH;
			m_pVScrollBar->SetRect(rcScroll);
			m_pVScrollBar->SetScrollInfo(0, m_nMaxPagesHeight, rcScroll.Height() + 1);
			m_pVScrollBar->SetScrollPos(m_nPreviewScrollOffset);

			InvalidateRect(&rcScroll);
		}
	}
	
}
void CPhotoBookView::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);
	if (cx == 0 || cy == 0)
		return;

	CRect rcClient;
	this->GetClientRect(rcClient);
	m_rcRight = rcClient;
	if (m_pSettingsDlg) {
		CRect rcDlg;
		m_pSettingsDlg->GetWindowRect(&rcDlg);
		ScreenToClient(&rcDlg);
		CRect rc = rcClient;
		rc.right = rc.left + rcDlg.Width();
		rc.bottom = rc.top + rcDlg.Height();
		m_pSettingsDlg->MoveWindow(&rc);
		m_pSettingsDlg->ShowWindow(SW_SHOW);
		m_rcRight.left = rc.right+1;
	}
	if (NULL == m_pPhotoHead) {
		_CalcEmptyEmlements();
	}
	else {
		_CalcRightEmlements();
	}
	

}

void CPhotoBookView::OnLButtonDown(UINT nFlags, CPoint point)
{
	m_ptLBtnDown = point;
	this->SetFocus();
	this->SetActiveWindow();
	if (m_pVScrollBar && m_pVScrollBar->OnLBtnDown(point)) {
		return;
	}
	if (m_pHScrollBar && m_pHScrollBar->OnLBtnDown(point)) {
		return;
	}

	
	CWnd::OnLButtonDown(nFlags, point);
}

void CPhotoBookView::OnLButtonUp(UINT nFlags, CPoint point)
{
	if (m_pVScrollBar && m_pVScrollBar->OnLBtnUp(point)) {
		return;
	}
	if (m_pHScrollBar && m_pHScrollBar->OnLBtnUp(point)) {
		return;
	}

	if (m_bDragging)
	{
		if (m_pInsertAfterNode) {
			BOOL bInsertAtHead = FALSE;
			if (m_pInsertAfterNode == m_pPhotoHead) {
				CRect rc = m_pInsertAfterNode->m_rcPos;
				rc.OffsetRect(-m_nScrollOffset, 0);
				int xMid = rc.left + rc.Width() / 2;
				bInsertAtHead = (point.x < xMid);
			}
			
			MovePhoto(m_pInsertAfterNode, bInsertAtHead);
			LayoutPhotos();
			
			GeneratePages();
			LayoutPages();
			m_ptDraging = CPoint(-1, -1);
		}
		m_bDragging = FALSE;
		m_pInsertAfterNode = NULL;
		
		
		m_rcInsertPos.SetRectEmpty();
		m_lstSelected.clear();
		Invalidate();
	}
	else {
		
		if (m_rcPhotoArea.PtInRect(point))
		{
			int imgSize = 60;
			int x = m_rcPhotoArea.left - m_nScrollOffset;
			int y = m_rcPhotoArea.top + (m_rcPhotoArea.Height() - imgSize) / 2;
			PhotoNode* pNode = m_pPhotoHead;
			while (pNode)
			{
				CRect rcImg = pNode->m_rcPos;
				rcImg.OffsetRect(-m_nScrollOffset, 0);
				if (rcImg.PtInRect(point))
				{
					
					SelectPhoto(pNode, (nFlags & MK_CONTROL));
					InvalidateRect(m_rcPhotoArea);
					break;
				}

				pNode = pNode->m_pNext;
			}
		}
		else {
			if (m_lstSelected.size() > 0) {
				m_lstSelected.clear();
				InvalidateRect(m_rcPhotoArea);
			}
		}
		
		if (m_rcBtnAdd.PtInRect(point) && m_rcBtnAdd.PtInRect(m_ptLBtnDown))
		{
			AddPhotos();

		}else if (m_rcBtnPrevDel.PtInRect(point) && m_rcBtnPrevDel.PtInRect(m_ptLBtnDown))
		{
			DeletePageAt(point);
		}else if (m_rcBtnPhotoDel.PtInRect(point) && m_rcBtnPhotoDel.PtInRect(m_ptLBtnDown))
		{
			DeletePhotoAt(point);
			if (!m_pPhotoHead) {
				_CalcEmptyEmlements();
				InvalidateRect(m_rcRight);
			}
		}
		else if (m_rcBtnApply.PtInRect(point) && m_rcBtnApply.PtInRect(m_ptLBtnDown)) {
			CreatePhotoBook();
		}
	}
	
	m_ptLBtnDown = CPoint(-1, -1);
	CWnd::OnLButtonUp(nFlags, point);
}
class CAmdEdt_PhotoBookCreatProress : public IPDF_Progress
{
public:
	CAmdEdt_PhotoBookCreatProress() { m_bCancel = FALSE; m_pProgress = NULL; }
	virtual ~CAmdEdt_PhotoBookCreatProress() {}

	virtual int IsCancel() { return m_bCancel; }
	virtual void SetRange(float min, float max) { m_pProgress->SetRange(min, max); }
	virtual void SetCurPos(float pos) {
		m_pProgress->SetPos(pos);
		m_pProgress->PeekAndPump();
		if (m_pProgress->Cancelled()) {
			SetCancel();
		}
	}

	void SetCancel() { m_bCancel = TRUE; }
	void SetUIProgress(CAmdEdt_ProgressPanel* p) { m_pProgress = p; }
protected:
	BOOL m_bCancel;
	CAmdEdt_ProgressPanel* m_pProgress;
};
void CPhotoBookView::CreatePhotoBook()
{
	if (!m_pPhotoHead) {
		return;
	}
	IPDF_PhotoBookCreator* pCreator = PDSDK_CreatePhotoBookCreator();
	if (pCreator) {
		float w = 0, h = 0;
		GetPageSize(m_nPaper, w, h);
		pCreator->Init(w, h, m_nCols, m_nRows, 45.f, 45.f, 6.f, 6.f, CThumbPage::DEFAULT_RATIO_VERTICAL);
		PhotoNode* p = m_pPhotoHead;
		while (p) {
			if (!p->m_pImg) {
				p->LoadImg();
			}
			pCreator->AddImage(p->m_csFile, p->m_pImg->GetWidth(), p->m_pImg->GetHeight());
			p = p->m_pNext;
		}

		CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_CREATINGPDF);
		CAmdEdt_ProgressPanel uiProgress(this, csTip);
		uiProgress.SetText(csTip);

		uiProgress.GoModal();
		CAmdEdt_PhotoBookCreatProress prog;
		prog.SetUIProgress(&uiProgress);

		pCreator->BuildPhotoBook(&prog);
		if (!prog.IsCancel()) {
			IPDF_Document* pPDDoc = pCreator->GetPDDoc(TRUE);
			CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_UNTITLED);
			
			iAmdEdt_Document* pDoc = theApp.OpenMemDoc(pPDDoc, cs);
			if (pDoc) {
				pDoc->SetChanged(FALSE);
				pDoc->SetChanged(TRUE);
			}
		}
		pCreator->Release();
	}

}
void CPhotoBookView::DeletePhotoAt(CPoint point)
{
	PhotoNode* pNode = m_pPhotoHead;
	while (pNode) {
		CRect rcImg = pNode->m_rcPos;
		rcImg.OffsetRect(-m_nScrollOffset, 0);
		if (rcImg.PtInRect(point)) {
			DeletePhoto(pNode);
			break;
		}
		pNode = pNode->m_pNext;
	}
}
void CPhotoBookView::DeletePhoto(PhotoNode* pNode)
{
	if (pNode->m_pPrev) pNode->m_pPrev->m_pNext = pNode->m_pNext;
	if (pNode->m_pNext) pNode->m_pNext->m_pPrev = pNode->m_pPrev;
	if (m_pPhotoHead == pNode) m_pPhotoHead = pNode->m_pNext;
	delete pNode;
	LayoutPhotos();
	GeneratePages();
	LayoutPages();
	SetScrolls();
	Invalidate();
}
void CPhotoBookView::GetInsertPos(CPoint point)
{
	if (!m_pInsertAfterNode) {
		return;
	}
	m_rcInsertPos.SetRectEmpty();

	CRect rc = m_pInsertAfterNode->m_rcPos;
	rc.OffsetRect(-m_nScrollOffset, 0);

	int w = 4;
	if (m_pInsertAfterNode == m_pPhotoHead) {
		int xMid = rc.left + rc.Width() / 2;
		if (point.x < xMid) {
			m_rcInsertPos = rc;
			m_rcInsertPos.right = m_rcInsertPos.left + w;
		}
		else {
			m_rcInsertPos = rc;
			m_rcInsertPos.right = m_rcInsertPos.left + w;
			if (m_pInsertAfterNode->m_pNext) {
				CRect rcNext = m_pInsertAfterNode->m_pNext->m_rcPos;
				rcNext.OffsetRect(-m_nScrollOffset, 0);
				m_rcInsertPos = rc;
				int xMid = rc.right + (rcNext.left - rc.right) / 2;
				m_rcInsertPos.left = xMid - (w / 2);
				m_rcInsertPos.right = xMid + (w / 2);
			}
		}
	}
	else if (!m_pInsertAfterNode->m_pNext) {
	m_rcInsertPos = rc;
	m_rcInsertPos.left = m_rcInsertPos.right - w;
	return;
	}
	else {
	CRect rcNext = m_pInsertAfterNode->m_pNext->m_rcPos;
	rcNext.OffsetRect(-m_nScrollOffset, 0);
	m_rcInsertPos = rc;
	int xMid = rc.right + (rcNext.left - rc.right) / 2;
	m_rcInsertPos.left = xMid - (w / 2);
	m_rcInsertPos.right = xMid + (w / 2);
	}

}
void CPhotoBookView::DeletePageAt(CPoint point) {
	CThumbPage* pDel = NULL;
	for (auto p : m_vPages) {
		CRect rcPage = p->m_rcPage;
		rcPage.OffsetRect(0, -m_nPreviewScrollOffset);
		if (rcPage.PtInRect(point)) {
			list<PhotoNode*>& ls = p->GetPhotos();
			DeletePhotos(ls);
			

			pDel = p;
			break;
		}
	}
	if (pDel) {
		for (auto it = m_vPages.begin(); it != m_vPages.end(); )
		{
			if ((*it) == pDel)
			{
				it = m_vPages.erase(it);
				break;
			}
			else
			{
				++it;
			}
		}
		delete pDel;
		LayoutPhotos();
		
		LayoutPages();
		SetScrolls();
		if (m_pPhotoHead == NULL) {
			_CalcEmptyEmlements();
		}
		Invalidate();
	}
}
void CPhotoBookView::OnMouseMove(UINT nFlags, CPoint point)
{
	CWnd::OnMouseMove(nFlags, point);

	if (m_pVScrollBar && m_pVScrollBar->OnMouseMove(nFlags, point)) {
		return;
	}
	if (m_pHScrollBar && m_pHScrollBar->OnMouseMove(nFlags, point)) {
		return;
	}
	::SetCursor(::LoadCursor(NULL, IDC_ARROW));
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
	if (m_rcRight.PtInRect(point)) {
		if ((nFlags & MK_LBUTTON)) {
			if (m_lstSelected.size() == 0) {
				PhotoNode* p = m_pPhotoHead;
				while (p) {
					CRect rcImg = p->m_rcPos;
					rcImg.OffsetRect(-m_nScrollOffset, 0);
					if (rcImg.PtInRect(point)) {
						SelectPhoto(p, FALSE);
						
					}
					p = p->m_pNext;
				}
				return;
			}
			m_bDragging = TRUE;
			m_ptDraging = point;
			
			PhotoNode* p = m_pPhotoHead;
			PhotoNode* pLast = m_pPhotoHead;
			while (p) {
				CRect rcImg = p->m_rcPos;
				rcImg.OffsetRect(-m_nScrollOffset, 0);
				if (rcImg.PtInRect(point)) {
					m_pInsertAfterNode = p;
					int xMid = rcImg.left + rcImg.Width() / 2;
					if ((point.x < xMid) && p->m_pPrev) {
						m_pInsertAfterNode = p->m_pPrev;
					}
					break;
				}
				pLast = p;
				p = p->m_pNext;

				
			}
			if (NULL == m_pInsertAfterNode && pLast) {
				CRect rcImg = pLast->m_rcPos;
				rcImg.OffsetRect(-m_nScrollOffset, 0);
				if (rcImg.right < point.x) {
					m_pInsertAfterNode = pLast;
				}
			}
			if (m_lstSelected.size() > 0) {
				PhotoNode* pSelf = *m_lstSelected.begin();
				if (m_pInsertAfterNode == pSelf) {
					m_pInsertAfterNode = NULL;
				}
			}
			
			GetInsertPos(point);

			m_pCurHovNode = NULL;
			Invalidate(FALSE);
			if (point.x >= m_rcPhotoArea.right) {
				ScrollToLeft();
				
			}
			else if (point.x <= m_rcPhotoArea.left) {
				ScrollToRight();
			}
			return;
		}

		BOOL bHov = m_bInAddBtn;
		m_bInAddBtn = m_rcBtnAdd.PtInRect(point);
		if (bHov != m_bInAddBtn) {
			InvalidateRect(&m_rcBtnAdd);
		}
		bHov = m_bInApplyBtn;
		m_bInApplyBtn = m_rcBtnApply.PtInRect(point);
		if (bHov != m_bInApplyBtn) {
			InvalidateRect(&m_rcBtnApply);
		}
		PhotoNode* pHovNode = m_pCurHovNode;
		m_pCurHovNode = NULL;
		PhotoNode* p = m_pPhotoHead;
		while (p) {
			CRect rc = p->m_rcPos;
			rc.OffsetRect(-m_nScrollOffset, 0);
			if (rc.PtInRect(point)) {
				m_pCurHovNode = p;
				break;
			}
			p = p->m_pNext;
		}
		if (pHovNode != m_pCurHovNode) {
			CRect rcInv;
			if (pHovNode) {
				rcInv = pHovNode->m_rcPos;
			}
			if (m_pCurHovNode) {
				CRect rc = m_pCurHovNode->m_rcPos;
				rcInv.UnionRect(rc, rcInv);
			}
			rcInv.InflateRect(2, 2);
			rcInv.OffsetRect(-m_nScrollOffset, 0);
			InvalidateRect(rcInv);
		}

		
		CThumbPage* pHov = m_pCurHovPage;
		m_pCurHovPage = NULL;
		for (auto p : m_vPages) {
			CRect rc = p->m_rcPage;
			rc.OffsetRect(0, -m_nPreviewScrollOffset);
			if (rc.PtInRect(point)) {
				m_pCurHovPage = p;
				break;
			}
		}
		if (pHov != m_pCurHovPage) {
			CRect rcInv;
			if (pHov) {
				rcInv = pHov->m_rcPage;
			}
			if (m_pCurHovPage) {
				CRect rc = m_pCurHovPage->m_rcPage;
				rcInv.UnionRect(rc, rcInv);
			}
			rcInv.InflateRect(2, 2);
			rcInv.OffsetRect(0, -m_nPreviewScrollOffset);
			InvalidateRect(rcInv);
		}
	}
	else {
		if (m_pCurHovPage) {
			CRect rc = m_pCurHovPage->m_rcPage;
			rc.InflateRect(2, 2);
			rc.OffsetRect(0, -m_nPreviewScrollOffset);
			InvalidateRect(rc);

			m_pCurHovPage = NULL;
			m_rcBtnPrevDel.SetRectEmpty();
		}
		if (m_pCurHovNode) {
			CRect rc = m_pCurHovNode->m_rcPos;
			rc.InflateRect(2, 2);
			rc.OffsetRect(-m_nScrollOffset, 0);
			InvalidateRect(rc);

			m_pCurHovNode = NULL;
			
		}
	}
	
}
void CPhotoBookView::ScrollToLeft()
{
	int nOld = m_nScrollOffset;
	m_nScrollOffset += 30;
	m_nScrollOffset = min(m_nScrollOffset, m_nMaxWidth - m_rcPhotoArea.Width());
	m_nScrollOffset = max(0, m_nScrollOffset); 
	if (m_bDragging) {
		m_ptLBtnDown.x -= (m_nScrollOffset - nOld);
	}
	if (m_pHScrollBar) {
		m_pHScrollBar->SetScrollPos(m_nScrollOffset);
	}
	InvalidateRect(m_rcPhotoArea);
}
void CPhotoBookView::ScrollToRight()
{
	int nOld = m_nScrollOffset;
	m_nScrollOffset -= 30;
	m_nScrollOffset = max(0, m_nScrollOffset); 
	if (m_bDragging) {
		m_ptLBtnDown.x += (nOld - m_nScrollOffset);
	}
	if (m_pHScrollBar) {
		m_pHScrollBar->SetScrollPos(m_nScrollOffset);
	}
	InvalidateRect(m_rcPhotoArea);
}
void CPhotoBookView::OnRButtonDown(UINT nFlags, CPoint point)
{
	CWnd::OnRButtonDown(nFlags, point);
}
void CPhotoBookView::OnRButtonUp(UINT nFlags, CPoint point)
{
	CWnd::OnRButtonUp(nFlags, point);
}
LRESULT CPhotoBookView::OnMouseLeave(WPARAM wParam, LPARAM lParam)
{
	m_uStatus &= (~CBS_OVER);
	m_uStatus &= (~CBS_TRACKING);
	
	if (m_pCurHovPage) {
		CRect rc = m_pCurHovPage->m_rcPage;
		rc.InflateRect(2, 2);
		rc.OffsetRect(0, -m_nPreviewScrollOffset);
		InvalidateRect(rc);

		m_pCurHovPage = NULL;
		m_rcBtnPrevDel.SetRectEmpty();
	}
	if (m_pCurHovNode) {
		CRect rc = m_pCurHovNode->m_rcPos;
		rc.InflateRect(2, 2);
		rc.OffsetRect(-m_nScrollOffset, 0);
		InvalidateRect(rc);

		m_pCurHovNode = NULL;
		
	}
	return 0;
}
void CPhotoBookView::OnDestroy()
{
	CWnd::OnDestroy();




	if (m_pBmpEmpty) {
		m_pBmpEmpty->Release();
	}
	if (m_pBmpPlus) {
		m_pBmpPlus->Release();
	}
	if (m_pBmpPlusHov) {
		m_pBmpPlusHov->Release();
	}
	if (m_pBmpPrevViewDel) {
		m_pBmpPrevViewDel->Release();
	}
	if (m_pBmpPhotoDel) {
		m_pBmpPhotoDel->Release();
	}
	if (m_pSettingsDlg) {
		m_pSettingsDlg->DestroyWindow();
		delete m_pSettingsDlg;
	}
	if (m_pVScrollBar) {
		delete m_pVScrollBar;
		m_pVScrollBar = NULL;
	}
	if (m_pHScrollBar) {
		delete m_pHScrollBar;
		m_pHScrollBar = NULL;
	}
}
void CPhotoBookView::OnKeyUp(UINT nChar, UINT nRepCnt, UINT nFlags)
{

}
void CPhotoBookView::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	
	if (nChar == VK_DELETE)
	{
		DeleteSelectedPhotos();
		LayoutPhotos();
		GeneratePages();
		LayoutPages();
		SetScrolls();
		Invalidate();
	}
	CWnd::OnKeyDown(nChar, nRepCnt, nFlags);
}
BOOL CPhotoBookView::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{
	CRect rcClient;
	GetClientRect(&rcClient);
	ScreenToClient(&pt);
	if (m_pPhotoHead) {
		
		CRect rcPhoto = m_rcToolArea;
		rcPhoto.InflateRect(16, 0);
		if (rcPhoto.PtInRect(pt))
		{
			
			int nOld = m_nScrollOffset;
			m_nScrollOffset -= zDelta;
			m_nScrollOffset = min(m_nScrollOffset, m_nMaxWidth - m_rcPhotoArea.Width());
			m_nScrollOffset = max(0, m_nScrollOffset); 
			if (m_pHScrollBar) {
				m_pHScrollBar->SetScrollPos(m_nScrollOffset);
			}
			if (m_bDragging) {
				m_ptLBtnDown.x += (nOld - m_nScrollOffset);

				PhotoNode* p = m_pPhotoHead;
				PhotoNode* pLast = m_pPhotoHead;
				while (p) {
					CRect rcImg = p->m_rcPos;
					rcImg.OffsetRect(-m_nScrollOffset, 0);
					if (rcImg.PtInRect(pt)) {
						m_pInsertAfterNode = p;
						int xMid = rcImg.left + rcImg.Width() / 2;
						if ((pt.x < xMid) && p->m_pPrev) {
							m_pInsertAfterNode = p->m_pPrev;
						}
						break;
					}
					pLast = p;
					p = p->m_pNext;


				}
				if (NULL == m_pInsertAfterNode && pLast) {
					CRect rcImg = pLast->m_rcPos;
					rcImg.OffsetRect(-m_nScrollOffset, 0);
					if (rcImg.right < pt.x) {
						m_pInsertAfterNode = pLast;
					}
				}
				if (m_lstSelected.size() > 0) {
					PhotoNode* pSelf = *m_lstSelected.begin();
					if (m_pInsertAfterNode == pSelf) {
						m_pInsertAfterNode = NULL;
					}
				}

				GetInsertPos(pt);

				m_pCurHovNode = NULL;
			}
			InvalidateRect(m_rcPhotoArea);
			return TRUE;
		}

		
		if (m_rcPreView.PtInRect(pt))
		{
			
			m_nPreviewScrollOffset -= zDelta / 5;  
			m_nPreviewScrollOffset = min(m_nPreviewScrollOffset, m_nMaxPagesHeight - m_rcPreView.Height());
			m_nPreviewScrollOffset = max(0, m_nPreviewScrollOffset); 
			if (m_pVScrollBar) {
				m_pVScrollBar->SetScrollPos(m_nPreviewScrollOffset);
			}
			CRect rc = m_rcPreView;
			rc.InflateRect(12, 0);
			InvalidateRect(rc);
			return TRUE;
		}
	}
	
	return TRUE;
}
void CPhotoBookView::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	unsigned nOldPosY = m_nScrollOffset;
	BOOL bUpdateView = TRUE;
	switch (nSBCode) {
	case SB_LINEDOWN:
		m_nScrollOffset += 136;

		break;
	case SB_LINEUP:
		m_nScrollOffset -= 136;

		break;
	case SB_PAGEDOWN:
		

		break;
	case SB_PAGEUP:
		

		break;
	case SB_BOTTOM:
		break;

	case SB_TOP:

		m_nScrollOffset = 0;
		break;
	case SB_THUMBTRACK:
	{
		unsigned long nPos = m_pHScrollBar->GetScrollPos();
		m_nScrollOffset = nPos;
		long dy = abs(long(nPos - nOldPosY));
		if (dy <= 5) {
			bUpdateView = FALSE;
		}
		else {
			bUpdateView = TRUE;
		}
		break;
	}
	case SB_THUMBPOSITION:
	{
		unsigned long nPos = m_pHScrollBar->GetScrollPos();
		m_nScrollOffset = nPos;

		break;
	}
	default:
		break;
	}

	int nMin = min(m_nScrollOffset, m_nMaxWidth - m_rcPhotoArea.Width());
	m_nScrollOffset = max(0, nMin);
	if (nOldPosY == m_nScrollOffset)
		return;
	m_pHScrollBar->SetScrollPos(m_nScrollOffset);
	
	InvalidateRect(m_rcPhotoArea);;
	UpdateWindow();
}
void CPhotoBookView::OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	unsigned nOldPosY = m_nPreviewScrollOffset;
	BOOL bUpdateView = TRUE;
	switch (nSBCode) {
	case SB_LINEDOWN:
		m_nPreviewScrollOffset += 136;

		break;
	case SB_LINEUP:
		m_nPreviewScrollOffset -= 136;

		break;
	case SB_PAGEDOWN:
		

		break;
	case SB_PAGEUP:
		

		break;
	case SB_BOTTOM:
		break;

	case SB_TOP:

		m_nPreviewScrollOffset = 0;
		break;
	case SB_THUMBTRACK:
	{
		unsigned long nPos = m_pVScrollBar->GetScrollPos();
		m_nPreviewScrollOffset = nPos;
		
		break;
	}
	case SB_THUMBPOSITION:
	{
		unsigned long nPos = m_pVScrollBar->GetScrollPos();
		m_nPreviewScrollOffset = nPos;

		break;
	}
	default:
		break;
	}

	int nMin = min(m_nPreviewScrollOffset, m_nMaxPagesHeight - m_rcPreView.Height());
	m_nPreviewScrollOffset = max(0, nMin);
	if (nOldPosY == m_nPreviewScrollOffset)
		return;
	m_pVScrollBar->SetScrollPos(m_nPreviewScrollOffset);
	
	InvalidateRect(m_rcPreView);;
	UpdateWindow();
}

BOOL CPhotoBookView::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;
}


void CPhotoBookView::OnPaint()
{
	
	

	CPaintDC dc(this);
	CRect rcClient;
	this->GetClientRect(rcClient);

	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(&dc, rcClient.Width(), rcClient.Height());
	CBitmap* pOldBmp = memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);
	
	
	
	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAlias);
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighSpeed); 
	g.SetInterpolationMode(Gdiplus::InterpolationModeLowQuality); 
	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	pWinDC->Attach(memDC.GetSafeHdc());

	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CSkinMgr::FilleRect(g, rcClient, pSkinMgr->m_clrDlgBg, TRUE);

	CSkinMgr::FilleRect(g, m_rcRight, pSkinMgr->m_clrPhotoPreViewBg, TRUE);
	CSkinMgr::DrawLine(g, pSkinMgr->m_clrPhotoPreViewBorder,1,
		m_rcRight.left, m_rcRight.top, m_rcRight.left, m_rcRight.bottom);

	
	

	if (_IsImgEmpty()) {
		_DrawEmpty(g, pWinDC);
	}
	else {
		if (m_pHScrollBar) {
			m_pHScrollBar->Draw(&memDC);
		}
		if (m_pVScrollBar) {
			m_pVScrollBar->Draw(&memDC);
		}
		_DrawRight(g, &memDC, pWinDC);
		
		if (m_bDragging && m_lstSelected.size() > 0) {
			PhotoNode* pNode = *m_lstSelected.begin();
			if (pNode) {
				CRect rcImg = pNode->m_rcPos;
				rcImg.OffsetRect(-m_nScrollOffset, 0);
				
				int dx = m_ptDraging.x - m_ptLBtnDown.x;
				int dy = m_ptDraging.y - m_ptLBtnDown.y;
				rcImg.OffsetRect(dx, dy);
				
				INT radius = 8;
				Gdiplus::GraphicsPath path;
				path.AddArc(rcImg.left, rcImg.top, radius, radius, 180, 90);
				path.AddArc(rcImg.right - radius, rcImg.top, radius, radius, 270, 90);
				path.AddArc(rcImg.right - radius, rcImg.bottom - radius, radius, radius, 0, 90);
				path.AddArc(rcImg.left, rcImg.bottom - radius, radius, radius, 90, 90);
				path.CloseAllFigures();

				g.SetClip(&path);
				g.DrawImage(pNode->m_pSmallImg, (INT)rcImg.left, (INT)rcImg.top);
				g.ResetClip();
				
			}
			if (!m_rcInsertPos.IsRectEmpty()) {
				int w = 4;
				CRect rcInsert = m_rcInsertPos;
				
				CSkinMgr::DrawLine(g, pSkinMgr->m_clrPhotoPreViewThumbPageBorderHov, 4,
					rcInsert.left, rcInsert.top, rcInsert.left, rcInsert.bottom);
			}
		}
	}
	
	

	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);

	pWinDC->Release();
	if (pOldBmp) {
		memDC.SelectObject(pOldBmp);
	}
	memBmp.DeleteObject();
	memDC.DeleteDC();
}

LRESULT CPhotoBookView::OnThemeChanged(WPARAM, LPARAM)
{
	
	if (m_pBmpEmpty) {
		m_pBmpEmpty->Release();
		m_pBmpEmpty = CSkinMgr::LoadPDFPage(IDR_PDF_PHOTOMBOOK_EMPTY, 0, 364, 290);
		CSkinMgr::Get()->ThemeMonochromeBitmap(m_pBmpEmpty);
	}
	
	Invalidate();
	return 0;
}

BOOL CPhotoBookView::_IsImgEmpty()
{
	return NULL == m_pPhotoHead;
}

void CPhotoBookView::_DrawEmpty(Gdiplus::Graphics& g, IPDF_WindowsDevice* pWinDC)
{
	if (m_pBmpEmpty) {
		pWinDC->SetDIBits(m_pBmpEmpty, m_rcEmptyImg.left, m_rcEmptyImg.top);
	}

	
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	RectF rf;
	rf.X = m_rcEmptyTitle.left; rf.Width = m_rcEmptyTitle.Width();
	rf.Y = m_rcEmptyTitle.top; rf.Height = m_rcEmptyTitle.Height();
	CSkinMgr::DrawText(g, m_csEmptyTitle, rf, TRUE, FALSE, TRUE, pSkinMgr->m_clrText61,
		pSkinMgr->m_csFontMain, 16 * 0.75f, FontStyleBold);

	
	rf.X = m_rcEmptyDesc.left; rf.Width = m_rcEmptyDesc.Width();
	rf.Y = m_rcEmptyDesc.top; rf.Height = m_rcEmptyDesc.Height();
	CSkinMgr::DrawText(g, m_csEmptyDesc, rf, TRUE, FALSE, TRUE, pSkinMgr->m_clrPhotoViewDescText,
		pSkinMgr->m_csFontMain, 14 * 0.75f, FontStyleRegular);

	
	int font_size = 14 * 0.75f;
	Color clrBorder = m_bInAddBtn ? pSkinMgr->m_clrPhotoViewBtnAddMoreBorderHov : pSkinMgr->m_clrPhotoViewBtnAddMoreBorder;
	Color clrBg = m_bInAddBtn ? pSkinMgr->m_clrPhotoViewBtnAddMoreBgHov : pSkinMgr->m_clrPhotoViewBtnAddMoreBg;
	CSkinMgr::DrawRoundRect(g, m_rcBtnAdd, 8, 1.3f, clrBorder, TRUE, clrBg);
	int w = 0, h = 0;
	CSkinMgr::MeasureText(g, m_csAddImgs, pSkinMgr->m_csFontMain, font_size, FontStyleRegular, w, h);
	int nSpace = 8;
	int left = m_rcBtnAdd.left;
	IPDF_DIBitmap* pBmp = m_bInAddBtn ? m_pBmpPlusHov : m_pBmpPlus;
	if (pBmp) {
		int width = pBmp->GetWidth() + nSpace + w;
		left = left + (m_rcBtnAdd.Width() - width)/2;
		int top = m_rcBtnAdd.top + (m_rcBtnAdd.Height() - pBmp->GetHeight()) / 2;
		pWinDC->SetDIBits(pBmp, left, top);
		left += pBmp->GetWidth();
		left += nSpace;
	}
	rf.X = left; rf.Width = m_rcBtnAdd.Width();
	rf.Y = m_rcBtnAdd.top; rf.Height = m_rcBtnAdd.Height();
	CSkinMgr::DrawText(g, m_csAddImgs, rf, !m_pBmpPlus ? TRUE : FALSE, FALSE, TRUE,
		m_bInAddBtn ? pSkinMgr->m_clrPhotoViewBtnAddMoreTextHov : pSkinMgr->m_clrPhotoViewBtnAddMoreText,
		pSkinMgr->m_csFontMain, font_size, FontStyleRegular);

}

void CPhotoBookView::_DrawRight(Gdiplus::Graphics& g, CDC* pDC, IPDF_WindowsDevice* pWinDC)
{
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	
	
	int nMarginV = 16;
	
	
	int nImages = CountImages();
	CString csTitle;
	csTitle.Format(m_csImgs, nImages);

	
	int w = 0, h = 0;
	CSkinMgr::MeasureText(g, csTitle, pSkinMgr->m_csFontMain, 16 * 0.75f, FontStyleBold, w, h);

	int y = m_rcToolArea.top + nMarginV;
	int x = m_rcToolArea.left;
	CSkinMgr::DrawText(g, csTitle, x, y, pSkinMgr->m_clrText61, pSkinMgr->m_csFontMain, 16 * 0.75f, FontStyleBold);
	int nTextSpace = 8;
	y += h + nTextSpace;

	
	int h2 = 0;
	CSkinMgr::DrawText(g, m_csDragTip, x, y, pSkinMgr->m_clrPhotoViewDescText, pSkinMgr->m_csFontMain, 14 * 0.75f, FontStyleRegular);
	CSkinMgr::MeasureText(g, m_csDragTip, pSkinMgr->m_csFontMain, 14 * 0.75f, FontStyleRegular, w, h2);

	float font_size = 14 * 0.75f;
	y = m_rcToolArea.top + nMarginV + (h + nTextSpace + h2) / 2;
	int nBtnW = 158;
	int nBtnH = 38;
	int nBtnSpace = 8;
	int nBtnPadding = 4;
	m_rcBtnApply.top = y - nBtnH / 2;
	m_rcBtnApply.bottom = m_rcBtnApply.top + nBtnH;
	m_rcBtnApply.right = m_rcToolArea.right;
	m_rcBtnApply.left = m_rcBtnApply.right - nBtnW;
	CSkinMgr::MeasureText(g, m_csApply, pSkinMgr->m_csFontMain, font_size, FontStyleRegular, w, h);
	int nNewWidth = w + nBtnPadding * 2;
	if (nNewWidth > nBtnW) {
		m_rcBtnApply.left = m_rcBtnApply.right - nNewWidth;
	}
	

	
	int nSpace = 4;
	CSkinMgr::MeasureText(g, m_csAddImgs, pSkinMgr->m_csFontMain, font_size, FontStyleRegular, w, h);
	nNewWidth = w + nBtnPadding * 2;
	IPDF_DIBitmap* pBmp = m_bInAddBtn ? m_pBmpPlusHov : m_pBmpPlus;
	if (pBmp) {
		nNewWidth = pBmp->GetWidth() + nSpace + w + nBtnPadding * 2;
	}

	m_rcBtnAdd.right = m_rcBtnApply.left - nBtnSpace;
	m_rcBtnAdd.left = m_rcBtnAdd.right - nBtnW;
	
	if (nNewWidth > nBtnW) {
		m_rcBtnAdd.left = m_rcBtnAdd.right - nNewWidth;
	}
	m_rcBtnAdd.top = m_rcBtnApply.top;
	m_rcBtnAdd.bottom = m_rcBtnApply.bottom;

	
	

	Color clrBorder = m_bInAddBtn ? pSkinMgr->m_clrPhotoViewBtnAddMoreBorderHov : pSkinMgr->m_clrPhotoViewBtnAddMoreBorder;
	Color clrBg = m_bInAddBtn ? pSkinMgr->m_clrPhotoViewBtnAddMoreBgHov : pSkinMgr->m_clrPhotoViewBtnAddMoreBg;
	CSkinMgr::DrawRoundRect(g, m_rcBtnAdd, 8, 1.3f, clrBorder, TRUE, clrBg);

	
	int left = m_rcBtnAdd.left;
	
	if (pBmp) {
		int width = pBmp->GetWidth() + nSpace + w;
		left = left + (m_rcBtnAdd.Width() - width) / 2 + nBtnPadding;
		int top = m_rcBtnAdd.top + (m_rcBtnAdd.Height() - pBmp->GetHeight()) / 2;
		pWinDC->SetDIBits(pBmp, left, top);
		left += pBmp->GetWidth();
		left += nSpace;
	}
	
	RectF rf;
	rf.X = left; rf.Width = m_rcBtnAdd.Width();
	rf.Y = m_rcBtnAdd.top; rf.Height = m_rcBtnAdd.Height();
	CSkinMgr::DrawText(g, m_csAddImgs, rf, !m_pBmpPlus ? TRUE : FALSE, FALSE, TRUE,
		m_bInAddBtn ? pSkinMgr->m_clrPhotoViewBtnAddMoreTextHov : pSkinMgr->m_clrPhotoViewBtnAddMoreText,
		pSkinMgr->m_csFontMain, font_size, FontStyleRegular);

	clrBorder = m_bInApplyBtn ? pSkinMgr->m_clrPhotoViewBtnCreateBorderHov : pSkinMgr->m_clrPhotoViewBtnCreateBorder;
	clrBg = m_bInApplyBtn ? pSkinMgr->m_clrPhotoViewBtnCreateBgHov : pSkinMgr->m_clrPhotoViewBtnCreateBg;
	CSkinMgr::DrawRoundRect(g, m_rcBtnApply, 8, 1.3f, clrBorder, TRUE, clrBg);
	rf.X = m_rcBtnApply.left; rf.Width = m_rcBtnApply.Width();
	rf.Y = m_rcBtnApply.top; rf.Height = m_rcBtnApply.Height();
	CSkinMgr::DrawText(g, m_csApply, rf, TRUE, FALSE, TRUE,
		m_bInApplyBtn ? pSkinMgr->m_clrPhotoViewBtnCreateTextHov : pSkinMgr->m_clrPhotoViewBtnCreateText,
		pSkinMgr->m_csFontMain, font_size, FontStyleRegular);

	
	
	pDC->IntersectClipRect(m_rcPhotoArea);

	BOOL bStartVis = FALSE;
	PhotoNode* pNode = m_pPhotoHead;
	while (pNode)
	{
		CRect rcImg = pNode->m_rcPos;
		rcImg.OffsetRect(-m_nScrollOffset, 0);
		CRect rcInter;
		rcInter.IntersectRect(rcImg, m_rcPhotoArea);
		if (!rcInter.IsRectEmpty()) {
			if (!bStartVis) {
				bStartVis = TRUE;
			}
		}
		else {
			if (bStartVis) {
				break;
			}
		}
		
		if (m_pCurHovNode == pNode || find(m_lstSelected.begin(), m_lstSelected.end(), pNode) != m_lstSelected.end())
		{
			CRect rc = rcImg;
			
			CSkinMgr::DrawRoundRect(g, rc, 8, 1, pSkinMgr->m_clrPhotoPreViewThumbPageBorderHov,
				TRUE, pSkinMgr->m_clrPhotoPreViewThumbPageBgHov);
		}
		rcImg.DeflateRect(2, 2);
		
		if (!pNode->m_pImg) {
			pNode->LoadImg();
		}
		if (pNode->m_pImg) {
			if (!pNode->m_pSmallImg) {
				pNode->m_pSmallImg = new Bitmap(rcImg.Width(), rcImg.Height());
				Gdiplus::Graphics g2(pNode->m_pSmallImg);
				g2.DrawImage(pNode->m_pImg, 0, 0, rcImg.Width(), rcImg.Height());
			}
			
			INT radius = 8;
			Gdiplus::GraphicsPath path;
			path.AddArc(rcImg.left, rcImg.top, radius, radius, 180, 90);
			path.AddArc(rcImg.right - radius, rcImg.top, radius, radius, 270, 90);
			path.AddArc(rcImg.right - radius, rcImg.bottom - radius, radius, radius, 0, 90);
			path.AddArc(rcImg.left, rcImg.bottom - radius, radius, radius, 90, 90);
			path.CloseAllFigures();

			g.SetClip(&path);
			g.DrawImage(pNode->m_pSmallImg, (INT)rcImg.left, (INT)rcImg.top);
			g.ResetClip();
		}
		if (m_pCurHovNode == pNode) {
			
			int nMargin = 4;
			int nW = 16;
			if (m_pBmpPhotoDel) {
				nW = m_pBmpPhotoDel->GetWidth();
			}
			m_rcBtnPhotoDel.right = rcImg.right - nMargin;
			m_rcBtnPhotoDel.left = m_rcBtnPhotoDel.right - nW;
			m_rcBtnPhotoDel.top = rcImg.top + nMargin;
			m_rcBtnPhotoDel.bottom = m_rcBtnPhotoDel.top + nW;
			if (m_pBmpPhotoDel) {
				pWinDC->SetDIBits(m_pBmpPhotoDel, m_rcBtnPhotoDel.left, m_rcBtnPhotoDel.top);
			}
		}
		
		
		pNode = pNode->m_pNext;
	}
	pDC->SelectClipRgn(NULL);
	if (m_pHScrollBar) {
		CRect rc = m_pHScrollBar->GetRect();
		CSkinMgr::DrawLine(g, Color(255, 229, 230, 234), 1,
			rc.left, rc.bottom, rc.right, rc.bottom);
	}
	
	
	
	CSkinMgr::DrawText(g, m_csPreView, m_rcPreviewTitle.left, m_rcPreviewTitle.top, pSkinMgr->m_clrText61, pSkinMgr->m_csFontMain, 16 * 0.75f, FontStyleBold);

	bStartVis = FALSE;
	pDC->IntersectClipRect(m_rcPreView);
	for (auto pPage : m_vPages)
	{
		CRect rcPage = pPage->m_rcPage;
		rcPage.OffsetRect(0, -m_nPreviewScrollOffset);
		CRect rcInter;
		rcInter.IntersectRect(rcPage, m_rcPreView);
		if (!rcInter.IsRectEmpty()) {
			if (!bStartVis) {
				bStartVis = TRUE;
			}
		}
		else {
			if (bStartVis) {
				break;
			}
		}

		Color clrBorder = (m_pCurHovPage == pPage) ? pSkinMgr->m_clrPhotoPreViewThumbPageBorderHov : pSkinMgr->m_clrPhotoPreViewThumbPageBorder;
		Color clrBg = (m_pCurHovPage == pPage) ? pSkinMgr->m_clrPhotoPreViewThumbPageBgHov : pSkinMgr->m_clrPhotoPreViewThumbPageBg;
		CSkinMgr::DrawRoundRect(g, rcPage, 8, 1, clrBorder, TRUE, clrBg);
		pPage->DrawThumbnailImage(g, rcPage.left, rcPage.top, rcPage.Width(), rcPage.Height());
		if (m_pCurHovPage == pPage) {
			int nMargin = 12;
			int nW = 34;
			if (m_pBmpPrevViewDel) {
				nW = m_pBmpPrevViewDel->GetWidth();
			}
			m_rcBtnPrevDel.right = rcPage.right - nMargin;
			m_rcBtnPrevDel.left = m_rcBtnPrevDel.right - nW;
			m_rcBtnPrevDel.top = rcPage.top + nMargin;
			m_rcBtnPrevDel.bottom = m_rcBtnPrevDel.top + nW;
			if (m_pBmpPrevViewDel) {
				pWinDC->SetDIBits(m_pBmpPrevViewDel, m_rcBtnPrevDel.left, m_rcBtnPrevDel.top);
			}
		}
	}
	pDC->SelectClipRgn(NULL);
}


void CPhotoBookView::DeleteSelectedPhotos()
{
	for (auto pNode : m_lstSelected)
	{
		if (pNode->m_pPrev) pNode->m_pPrev->m_pNext = pNode->m_pNext;
		if (pNode->m_pNext) pNode->m_pNext->m_pPrev = pNode->m_pPrev;
		if (m_pPhotoHead == pNode) m_pPhotoHead = pNode->m_pNext;
		delete pNode;
	}
	m_lstSelected.clear();
	
}


void CPhotoBookView::AddPhotos()
{
	CString csFilter = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_SOURCEFILE_FILTER);
	CFileDialog dlg(TRUE, L"jpg", NULL, OFN_HIDEREADONLY | OFN_ALLOWMULTISELECT,
		csFilter, this);
	int nMaxPreLoad = 16;
	int iPreLoad = 0;
	if (dlg.DoModal() == IDOK)
	{
		POSITION pos = dlg.GetStartPosition();
		while (pos)
		{
			CString path = dlg.GetNextPathName(pos);
			PhotoNode* pNode = new PhotoNode(path, 1);
			if (++iPreLoad <= nMaxPreLoad) {
				pNode->LoadImg();
			}
			
			
			if (!m_pPhotoHead) m_pPhotoHead = pNode;
			else
			{
				PhotoNode* tail = m_pPhotoHead;
				while (tail->m_pNext) tail = tail->m_pNext;
				tail->m_pNext = pNode;
				pNode->m_pPrev = tail;
			}
		}
		if (m_pPhotoHead) {
			_CalcRightEmlements();
			LayoutPhotos();
			GeneratePages();
			Invalidate();
			SetScrolls();
		}
		
	}
}
void CPhotoBookView::LayoutPhotos()
{
	int imgW = 136;
	int imgH = 106;
	int nSpace = 12;
	int x = m_rcPhotoArea.left;
	int y = m_rcPhotoArea.top + (m_rcPhotoArea.Height() - imgH) / 2;

	PhotoNode* p = m_pPhotoHead;
	while (p) {
		CRect rcImg(x, y, x + imgW, y + imgH);
		p->m_rcPos = rcImg;
		x += imgW + nSpace;
		m_nMaxWidth = (rcImg.right- m_rcPhotoArea.left);
		p = p->m_pNext;
	}
}

void CPhotoBookView::GeneratePages()
{
	
	for (auto p : m_vPages) delete p;
	m_vPages.clear();
	m_pCurHovPage = NULL;

	int total = 0;
	PhotoNode* p = m_pPhotoHead;
	while (p) { total++; p = p->m_pNext; }
	if (total == 0) return;

	int perPage = m_nRows * m_nCols;
	int pageCount = (total + perPage - 1) / perPage;

	p = m_pPhotoHead;
	for (int i = 0; i < pageCount; i++)
	{
		CThumbPage* pPage = new CThumbPage(m_nPaper, m_nCols, m_nRows);
		pPage->m_nPageIndex = i + 1;
		for (int j = 0; j < perPage && p; j++)
		{
			pPage->m_lstPhotos.push_back(p);
			p = p->m_pNext;
		}
		m_vPages.push_back(pPage);
		float w=0, h=0;
		GetPageSize(m_nPaper, w, h);
		pPage->SetPaperSize(w, h);
		pPage->CalculateLayout();
	}

	LayoutPages();
}
void CPhotoBookView::LayoutPages()
{
	float w = 0, h = 0;
	GetPageSize(m_nPaper, w, h);
	float scale = 0.2f;
	int pageW = (w/72.f*96.f)*scale+0.5f;
	int pageH = (h / 72.f*96.f)*scale + 0.5f;;
	int pageX = m_rcPreView.left;
	int pageY = m_rcPreView.top;
	int nSpace = 20;
	for (auto pPage : m_vPages){
		CRect rcPage(pageX, pageY, pageX + pageW, pageY + pageH);
		pPage->m_rcPage = rcPage;
		m_nMaxPagesHeight = rcPage.bottom - m_rcPreView.top;
		pageX += pageW + nSpace;
		if (pageX + pageW > m_rcPreView.right)
		{
			pageX = m_rcPreView.left;
			pageY += pageH + nSpace;
		}
	}
}
int CPhotoBookView::CountImages() {
	int n = 0;
	PhotoNode* p = m_pPhotoHead;
	while (p) {
		++n;
		p = p->m_pNext;
	}
	return n;
}

void CPhotoBookView::SelectPhoto(PhotoNode* pNode, BOOL bCtrl)
{
	if (!bCtrl) m_lstSelected.clear();
	auto it = find(m_lstSelected.begin(), m_lstSelected.end(), pNode);
	if (it != m_lstSelected.end()) m_lstSelected.erase(it);
	else m_lstSelected.push_back(pNode);
}

void CPhotoBookView::MovePhoto(PhotoNode* pInsertAfterNode, BOOL bInsertAtHeader)
{
	if (m_lstSelected.empty())
		return;

	
	PhotoNode* pFirst = nullptr;  
	PhotoNode* pLast = nullptr;   
	BOOL bSelHead = FALSE;
	for (auto pNode : m_lstSelected)
	{
		
		if (pNode == pInsertAfterNode)
			return;
		if (pNode == m_pPhotoHead) {
			bSelHead = TRUE;
		}
		
		if (pNode->m_pPrev)
			pNode->m_pPrev->m_pNext = pNode->m_pNext;
		if (pNode->m_pNext)
			pNode->m_pNext->m_pPrev = pNode->m_pPrev;

		
		if (!pFirst) pFirst = pNode;
		pLast = pNode;
	}

	
	if (bInsertAtHeader) {
		pLast->m_pNext = m_pPhotoHead;
		pLast->m_pNext->m_pPrev = pLast;
		m_pPhotoHead = pFirst;
	}
	else
	{
		
		if (pInsertAfterNode->m_pNext)
			pInsertAfterNode->m_pNext->m_pPrev = pLast;

		pLast->m_pNext = pInsertAfterNode->m_pNext;
		pInsertAfterNode->m_pNext = pFirst;
		pFirst->m_pPrev = pInsertAfterNode;

		if (bSelHead) {
			PhotoNode* p = pInsertAfterNode;
			while (p) {
				m_pPhotoHead = p;
				p = p->m_pPrev;
			}
		}
	}
	
}