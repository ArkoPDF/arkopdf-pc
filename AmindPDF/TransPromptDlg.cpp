#include "pch.h"
#include "TransPromptDlg.h"
#include "AmindPDF.h"
#include "afxdialogex.h"
#include "Utilities.h"
#include "Amd_Language.h"
#include "Amd_Register.h"
#include "SkinMgr/SkinMgr.h"

IMPLEMENT_DYNAMIC(CTransPromptDlg, CDialogEx)

CTransPromptDlg::CTransPromptDlg(CWnd* pParent )
	: CDialogEx(IDD, pParent)
{
	m_hBgBrush = NULL;
	
	m_bHoverCloseBtn = FALSE;
	m_nTitleHeight = 42;
	m_nFrameWidth = 4;
	m_bNCHovering = FALSE;
	m_bNCTracking = FALSE;
	m_bNcLBtnDown = FALSE;
}

CTransPromptDlg::~CTransPromptDlg()
{
}

void CTransPromptDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);

	DDX_Control(pDX, IDC_CHECK_SHOWPROMPT, m_chkAlwaysShow);
	DDX_Control(pDX, IDOK, m_btnOK);

}
BOOL CTransPromptDlg::OnInitDialog()
{
	theApp.EnableWindowRoundedCorners(GetSafeHwnd(), DWMWCP_ROUND_A);

	CDialogEx::OnInitDialog();



	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));

	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CSkinMgr::SetDlgOkCancelBtnsColor(&m_btnOK, NULL);
	m_chkAlwaysShow.SetBgClr(pSkinMgr->m_clrDlgBg);
	m_chkAlwaysShow.LoadColorsFromSkinMgr();

	CAmdEdt_RegisterMgr Reg;
	CString csSeg = L"Common\\TransMode";
	BOOL bShow = Reg.GetProfileInt(csSeg, L"bShowPrompt", 1);
	
	m_chkAlwaysShow.SetCheck(bShow ? BST_UNCHECKED : BST_CHECKED);
	
	UINT uStcs[] = { IDC_STATIC_PROMPT,IDC_STATIC_WORD,IDC_STATIC_SENTENCE,IDC_STATIC_PARA,IDC_STATIC_FULLSCREEN };
	for (int i = 0; i < sizeof(uStcs) / sizeof(UINT); i++) {
		GetDlgItem(uStcs[i])->ShowWindow(SW_HIDE);
	}
	return TRUE;
}

void CTransPromptDlg::OnOK()
{
	CDialogEx::OnOK();
}

BEGIN_MESSAGE_MAP(CTransPromptDlg, CDialogEx)
	ON_BN_CLICKED(IDC_CHECK_SHOWPROMPT, &CTransPromptDlg::OnBnClickedCheckShowPrompt)
	ON_WM_CTLCOLOR()
	ON_WM_PAINT()
	ON_WM_DESTROY()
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

void CTransPromptDlg::OnBnClickedCheckShowPrompt()
{
	BOOL bCheck = IsDlgButtonChecked(IDC_CHECK_SHOWPROMPT);
	CAmdEdt_RegisterMgr Reg;
	CString csSeg = L"Common\\TransMode";
	Reg.WriteProfileInt(csSeg, L"bShowPrompt", !bCheck);
	
}
HBRUSH CTransPromptDlg::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
{
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CRect rcClient;
	pWnd->GetClientRect(rcClient);
	if (nCtlColor == CTLCOLOR_STATIC) {
		
		pDC->FillSolidRect(rcClient, pSkinMgr->m_clrDlgBg.ToCOLORREF());
	}
	

	if (NULL == m_hBgBrush) {
		m_hBgBrush = ::CreateSolidBrush(pSkinMgr->m_clrDlgBg.ToCOLORREF());
	}
	return m_hBgBrush;
}

void CTransPromptDlg::OnDestroy()
{
	if (m_hBgBrush) {
		::DeleteObject(m_hBgBrush);
		m_hBgBrush = NULL;
	}
	CDialogEx::OnDestroy();
}
LRESULT CTransPromptDlg::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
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
void CTransPromptDlg::OnNcPaint()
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

	pWinDC->Release();
	dc.SelectClipRgn(NULL);
	if (pOldBmp) {
		MemDC.SelectObject(pOldBmp);
	}
	bmp.DeleteObject();
	MemDC.DeleteDC();

}

void CTransPromptDlg::OnNcCalcSize(BOOL bCalcValidRects, NCCALCSIZE_PARAMS* lpncsp)
{
	

	if (bCalcValidRects) {

		CRect& rc = (CRect&)lpncsp->rgrc[0];
		rc.top += m_nTitleHeight;
		
		
		
		rc.left += m_nFrameWidth;
		rc.bottom -= m_nFrameWidth;
		rc.right -= m_nFrameWidth;
	}

}
LRESULT CTransPromptDlg::OnNcHitTest(CPoint point)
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



BOOL CTransPromptDlg::OnNcActivate(BOOL bActive)
{
	OnNcPaint();
	return TRUE;
}

void CTransPromptDlg::OnNcLButtonDblClk(UINT nHitTest, CPoint point)
{

}

void CTransPromptDlg::OnNcLButtonDown(UINT nHitTest, CPoint point)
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

void CTransPromptDlg::OnNcLButtonUp(UINT nHitTest, CPoint point)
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
void CTransPromptDlg::OnNcRButtonDown(UINT nHitTest, CPoint point)
{
	CRect rtButton;
	CRect rcWindow;
	GetWindowRect(&rcWindow);
	CPoint pt = point;
	pt.x -= rcWindow.left;
	pt.y -= rcWindow.top;

	CDialogEx::OnNcRButtonDown(nHitTest, point);
}
void CTransPromptDlg::OnNcRButtonUp(UINT nHitTest, CPoint point)
{
	CDialogEx::OnNcRButtonUp(nHitTest, point);
}
void CTransPromptDlg::OnNcMouseMove(UINT nHitTest, CPoint point)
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

void CTransPromptDlg::OnNcMouseHover(UINT nFlags, CPoint point)
{
	m_bNCHovering = TRUE;
}

void CTransPromptDlg::OnNcMouseLeave()
{
	m_bNCTracking = FALSE;
	m_bNCHovering = FALSE;
	m_bNcLBtnDown = FALSE;

	m_bHoverCloseBtn = FALSE;
	OnNcPaint();
}


BOOL CTransPromptDlg::OnNcCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (!CDialogEx::OnNcCreate(lpCreateStruct))
		return FALSE;
	InitTitleBar();

	return TRUE;
}
void CTransPromptDlg::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);
	
	if (nType == SIZE_MAXIMIZED ||
		nType == SIZE_RESTORED) {
		OnNcPaint();
	}


}
void CTransPromptDlg::InitTitleBar()
{
	m_nTitleHeight = 50;
	m_nFrameWidth = ::GetSystemMetrics(SM_CXFRAME);
	m_bNCHovering = FALSE;
	m_bNCTracking = FALSE;
	m_bNcLBtnDown = FALSE;
	
}

void CTransPromptDlg::OnPaint()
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

	UINT uStcs[] = { IDC_STATIC_PROMPT,IDC_STATIC_WORD,IDC_STATIC_SENTENCE,IDC_STATIC_PARA,IDC_STATIC_FULLSCREEN };
	for (int i = 0; i < sizeof(uStcs) / sizeof(UINT); i++) {
		BOOL bBold = uStcs[i] == IDC_STATIC_PROMPT;
		CRect rc;
		GetDlgItem(uStcs[i])->GetWindowRect(&rc);
		ScreenToClient(&rc);
		CString cs;
		GetDlgItemText(uStcs[i], cs);
		CSkinMgr::FilleRect(g, rc, pSkinMgr->m_clrDlgBg);
		RectF rf; rf.X = rc.left; rf.Width = rc.Width(); rf.Y = rc.top; rf.Height = rc.Height();
		CSkinMgr::DrawText(g, cs, rf, FALSE, TRUE, TRUE,
			pSkinMgr->m_clrText91, pSkinMgr->m_csFontMain, (bBold ? 14 : 12) * 0.75f, bBold ? FontStyleBold : FontStyleRegular);
	}

	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	memBmp.DeleteObject();
	memDC.DeleteDC();
}