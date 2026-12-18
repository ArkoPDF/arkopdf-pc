#include "pch.h"
#include "AddDescDlg.h"
#include "../AmindPDF.h"
#include "../resource.h"
#include "../Amd_Language.h"

#include "attachmentview.h"
#include "../ui_style.h"
#include "../SkinMgr/SkinMgr.h"

CAddDescDlg::CAddDescDlg(CAmdEdt_AttachmentItem* pItem, CWnd* pParent)
	:CDialogEx(IDD, pParent)
{
	m_hViewBgBrush = NULL;
	m_hBgBrush = NULL;
	m_bHoverCloseBtn = FALSE;
	m_nTitleHeight = 24;
	m_nFrameWidth = 4;
	m_bNCHovering = FALSE;
	m_bNCTracking = FALSE;
	m_bNcLBtnDown = FALSE;
	m_pItem = pItem;
	m_bHoveringEdit = FALSE;
}
CAddDescDlg::~CAddDescDlg()
{

}

void CAddDescDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);

	DDX_Control(pDX, IDOK, m_btnOK);
	DDX_Control(pDX, IDCANCEL, m_btnCancel);
	DDX_Control(pDX, IDC_EDIT_DESC, m_edtDesc);
	DDX_Text(pDX, IDC_EDIT_DESC, m_csDesc);
}
BEGIN_MESSAGE_MAP(CAddDescDlg, CDialogEx)

	ON_WM_DESTROY()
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
	ON_WM_MOUSEMOVE()
	
END_MESSAGE_MAP()

BOOL CAddDescDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));

	
	m_fontItemTitle.CreateFont(22, 0, 0, 0, FW_BOLD, FALSE, FALSE, 0,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, FONT_MAIN_USED);
	m_fontTitleBar.CreateFont(22, 0, 0, 0, FW_BOLD, FALSE, FALSE, 0,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, FONT_MAIN_USED);
	m_fontBgTitle.CreateFont(22, 0, 0, 0, FW_NORMAL, FALSE, FALSE, 0,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, FONT_MAIN_USED);

	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CSkinMgr::SetDlgOkCancelBtnsColor(&m_btnOK, &m_btnCancel);



	m_edtDesc.SetVCenterText(FALSE);
	m_edtDesc.SetHCenterText(FALSE);

	GetDlgItem(IDC_STATIC_TITLE_SEP)->ShowWindow(SW_HIDE);
	m_edtDesc.SetSel(-1, -1);
	m_edtDesc.ShowCaret();
	m_edtDesc.SetFocus();
	CRect rcW;
	GetWindowRect(&rcW);
	CRect rc = rcW;
	rc.left = m_rcShow.right;
	rc.right = rc.left + rcW.Width();
	rc.top = m_rcShow.top;
	rc.bottom = rc.top + rcW.Height();
	MoveWindow(&rc);
	UpdateData(FALSE);
	return TRUE;
}
void CAddDescDlg::OnOK()
{
	
	CDialogEx::OnOK();
}
void CAddDescDlg::OnCancel()
{
	CDialogEx::OnCancel();
}

void CAddDescDlg::OnDestroy()
{
	if (m_hBgBrush) {
		::DeleteObject(m_hBgBrush);
		m_hBgBrush = NULL;
	}
	if (m_hViewBgBrush) {
		::DeleteObject(m_hViewBgBrush);
		m_hViewBgBrush = NULL;
	}
	if (m_fontItemTitle.GetSafeHandle()) {
		m_fontItemTitle.DeleteObject();
	}
	if (m_fontBgTitle.GetSafeHandle()) {
		m_fontBgTitle.DeleteObject();
	}
	if (m_fontTitleBar.GetSafeHandle()) {
		m_fontTitleBar.DeleteObject();
	}
	CDialogEx::OnDestroy();
}
HBRUSH CAddDescDlg::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
{
	CRect rcClient;
	pWnd->GetClientRect(rcClient);
	COLORREF clrBg = CSkinMgr::Get()->m_clrNavViewTitleWndBg.ToCOLORREF();
	if (nCtlColor == CTLCOLOR_STATIC) {
		UINT uID = pWnd->GetDlgCtrlID();
		
		if (uID == IDC_STATIC_DESC) {
			pDC->SelectObject(&m_fontItemTitle);
			if (NULL == m_hViewBgBrush) {
				m_hViewBgBrush = ::CreateSolidBrush(clrBg);
			}
			pDC->SetTextColor(RGB(0, 0, 0));
			pDC->FillSolidRect(rcClient, clrBg);
			return m_hViewBgBrush;
		}
		else {
			pDC->FillSolidRect(rcClient, clrBg);
		}

	}
	else if (nCtlColor == CTLCOLOR_EDIT) {
		
		pDC->SelectObject(GetFont());
		return CSkinMgr::Get()->ApplyDlgField(pDC, pWnd->IsWindowEnabled());
	}
	else if (nCtlColor == CTLCOLOR_BTN) {
		pDC->SelectObject(GetFont());
		return (HBRUSH)::GetStockObject(WHITE_BRUSH);
	}

	if (NULL == m_hBgBrush) {
		Color clr = CSkinMgr::Get()->m_clrNavViewTitleWndBg;
		m_hBgBrush = ::CreateSolidBrush(clr.ToCOLORREF());
	}
	return m_hBgBrush;
}
void CAddDescDlg::OnPaint()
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
	CSkinMgr::FilleRect(g, rcClient, CSkinMgr::Get()->m_clrNavViewTitleWndBg);
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	
	
	{
		CRect rcSep;
		GetDlgItem(IDC_STATIC_TITLE_SEP)->GetWindowRect(&rcSep);
		ScreenToClient(&rcSep);
		rcSep.left = rcClient.left;
		rcSep.right = rcClient.right;

		CPen pen;
		pen.CreatePen(PS_SOLID, 1, pSkinMgr->m_clrDlgTitleSep.ToCOLORREF());
		CPen* pOldPen = memDC.SelectObject(&pen);
		memDC.MoveTo(rcSep.left, rcSep.top);
		memDC.LineTo(rcSep.right, rcSep.top);
		memDC.SelectObject(pOldPen);
		pen.DeleteObject();
	}
	
	
	Color clrBorder = m_bHoveringEdit ? pSkinMgr->m_clrEditBorderHovering : pSkinMgr->m_clrEditBorder;
	CRect rcEdit;
	m_edtDesc.GetWindowRect(&rcEdit);
	ScreenToClient(&rcEdit);
	rcEdit.InflateRect(2, 2);
	CSkinMgr::DrawRoundRect(g, rcEdit, 6, 1, clrBorder, FALSE, clrBorder);

	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	memBmp.DeleteObject();
	memDC.DeleteDC();
}
void CAddDescDlg::OnNcPaint()
{
	CWindowDC dc(this);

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


	Gdiplus::Graphics g(MemDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	pWinDC->Attach(MemDC.GetSafeHdc());

	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	RectF destRect;
	SolidBrush br_bg(CSkinMgr::Get()->m_clrNavViewTitleWndBg);

	destRect.X = 0;
	destRect.Y = 0;
	destRect.Width = rcWindow.Width();
	destRect.Height = rcWindow.Height();
	g.FillRectangle(&br_bg, destRect);
	Region rgn;
	rgn.FromHRGN((HRGN)m_Rgn);
	g.FillRegion(&br_bg, &rgn);
	
	{
		CString csTitle;
		GetWindowText(csTitle);
	
	
		CRect rcText(rcWindow.left + 32, rcWindow.top + m_nFrameWidth, rcWindow.right, rcWindow.top + m_nFrameWidth + m_nTitleHeight);
	
	
		RectF rc2;
		rc2.X = rcText.left;
		rc2.Y = rcText.top;
		rc2.Width = rcText.Width();
		rc2.Height = rcText.Height();
		CSkinMgr::DrawText(g, csTitle, rc2, FALSE, FALSE, TRUE, pSkinMgr->m_clrText61, pSkinMgr->m_csFontMain,
			pSkinMgr->m_nDlgTitleFontSize, FontStyleRegular);
	}
	
	{
		CBrush* pOldBr = (CBrush*)MemDC.SelectStockObject(NULL_BRUSH);
		CPen pen;
		pen.CreatePen(PS_SOLID, 1, RGB(204, 204, 204));
		CPen* pOldPen = MemDC.SelectObject(&pen);
		MemDC.RoundRect(&rcWindow, CPoint(6, 6));
		MemDC.SelectObject(pOldPen);
		MemDC.SelectObject(pOldBr);
		pen.DeleteObject();
	}
	
	{
		int nMargin = 10;
		int nBtnSize = 32;
		m_rcCloseBtn = CRect(rcWindow.right - nMargin - nBtnSize, rcWindow.top, rcWindow.right - nMargin, rcWindow.top + nBtnSize);
		int nTitleHeight = m_nFrameWidth * 2 + m_nTitleHeight;
		int dy = (nTitleHeight - m_rcCloseBtn.Height()) / 2;
		if (dy > 0) {
			m_rcCloseBtn.OffsetRect(0, dy);
		}
		COLORREF clrbg = m_bHoverCloseBtn ? RGB(255, 98, 98) : pSkinMgr->m_clrNavViewBg.ToCOLORREF();
		CPen pen;
		pen.CreatePen(PS_SOLID, 1, clrbg);
		CPen* pOldPen = MemDC.SelectObject(&pen);
		CBrush br;
		br.CreateSolidBrush(clrbg);
		CBrush* pOldBr = (CBrush*)MemDC.SelectObject(&br);
		MemDC.RoundRect(&m_rcCloseBtn, CPoint(6, 6));

		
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
void CAddDescDlg::OnNcCalcSize(BOOL bCalcValidRects, NCCALCSIZE_PARAMS* lpncsp)
{
	if (bCalcValidRects) {

		CRect& rc = (CRect&)lpncsp->rgrc[0];
		rc.top += m_nTitleHeight;
		
		
		
		rc.left += m_nFrameWidth;
		rc.bottom -= m_nFrameWidth;
		rc.right -= m_nFrameWidth;
	}
}
LRESULT CAddDescDlg::OnNcHitTest(CPoint point)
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
BOOL CAddDescDlg::OnNcActivate(BOOL bActive)
{
	OnNcPaint();
	return TRUE;
}
void CAddDescDlg::OnNcLButtonDblClk(UINT nHitTest, CPoint point)
{

}
void CAddDescDlg::OnNcLButtonDown(UINT nHitTest, CPoint point)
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
void CAddDescDlg::OnNcLButtonUp(UINT nHitTest, CPoint point)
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
void CAddDescDlg::OnNcRButtonUp(UINT nHitTest, CPoint point)
{
	CRect rtButton;
	CRect rcWindow;
	GetWindowRect(&rcWindow);
	CPoint pt = point;
	pt.x -= rcWindow.left;
	pt.y -= rcWindow.top;

	CDialogEx::OnNcRButtonDown(nHitTest, point);
}
void CAddDescDlg::OnNcRButtonDown(UINT nHitTest, CPoint point)
{
	CDialogEx::OnNcRButtonUp(nHitTest, point);
}
void CAddDescDlg::OnNcMouseMove(UINT nHitTest, CPoint point)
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
void CAddDescDlg::OnNcMouseHover(UINT nFlags, CPoint point)
{
	m_bNCHovering = TRUE;
}
void CAddDescDlg::OnNcMouseLeave()
{
	m_bNCTracking = FALSE;
	m_bNCHovering = FALSE;
	m_bNcLBtnDown = FALSE;

	m_bHoverCloseBtn = FALSE;
	OnNcPaint();
}
BOOL CAddDescDlg::OnNcCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (!CDialogEx::OnNcCreate(lpCreateStruct))
		return FALSE;
	InitTitleBar();

	return TRUE;
}
void CAddDescDlg::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);
	if (nType != SIZE_MINIMIZED && nType != SIZE_MAXHIDE) {
		if (m_Rgn.GetSafeHandle()) {
			m_Rgn.DeleteObject();
		}

		CRect rc;
		GetWindowRect(&rc); 
		rc -= rc.TopLeft();
		m_Rgn.CreateRoundRectRgn(rc.left, rc.top, rc.right + 1, rc.bottom + 1, 5, 5); 
		SetWindowRgn(m_Rgn, TRUE); 
	}

	if (nType == SIZE_MAXIMIZED ||
		nType == SIZE_RESTORED) {
		OnNcPaint();
	}
}

void CAddDescDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	CRect rcEdit;
	m_edtDesc.GetWindowRect(&rcEdit);
	ScreenToClient(&rcEdit);
	rcEdit.InflateRect(2, 2);
	BOOL bHovEdit = m_bHoveringEdit;
	m_bHoveringEdit = rcEdit.PtInRect(point);
	if (bHovEdit != m_bHoveringEdit) {
		InvalidateRect(rcEdit);
	}
}

void CAddDescDlg::InitTitleBar()
{
	m_nTitleHeight = 50;
	m_nFrameWidth = ::GetSystemMetrics(SM_CXFRAME);
	m_bNCHovering = FALSE;
	m_bNCTracking = FALSE;
	m_bNcLBtnDown = FALSE;
	
}

LRESULT CAddDescDlg::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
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