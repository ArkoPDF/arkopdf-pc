


#include "pch.h"
#include "AmindPDF.h"
#include "SaveArtSettingDlg.h"
#include "afxdialogex.h"
#include "Amd_Language.h"
#include <regex>
#include "Utilities.h"
#include "dlg_widgets.h"
#include "ui_style.h"
#include "SkinMgr/SkinMgr.h"



IMPLEMENT_DYNAMIC(CSaveArtSettingDlg, CDialogEx)

CSaveArtSettingDlg::CSaveArtSettingDlg(CWnd* pParent )
	: CDialogEx(IDD_SAVESETTINGS, pParent)
{
	m_nTitleHeight = 42;
	m_nFrameWidth = 4;
	m_bNCHovering = FALSE;
	m_bNCTracking = FALSE;
	m_bNcLBtnDown = FALSE;
	m_bHoverCloseBtn = FALSE;
}

CSaveArtSettingDlg::~CSaveArtSettingDlg()
{
	m_bCheck = FALSE;
	m_fontTitleBar.DeleteObject();
}

void CSaveArtSettingDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_SETNAME, m_csName);
	DDX_Control(pDX, IDC_SETNAME, m_editName);
	DDX_Control(pDX, IDOK, m_btnOK);
	DDX_Control(pDX, IDCANCEL, m_btnCancel);
}


BEGIN_MESSAGE_MAP(CSaveArtSettingDlg, CDialogEx)
	ON_EN_CHANGE(IDC_SETNAME, &CSaveArtSettingDlg::OnEnChangeSetname)
	ON_EN_KILLFOCUS(IDC_SETNAME, &CSaveArtSettingDlg::OnKillfocusEdit1)
	ON_WM_TIMER()
	ON_WM_MOVE()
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
	ON_WM_PAINT()
END_MESSAGE_MAP()



BOOL CSaveArtSettingDlg::OnInitDialog()
{
	theApp.EnableWindowRoundedCorners(GetSafeHwnd(), DWMWCP_ROUND_A);
	CDialogEx::OnInitDialog();

	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", this->GetSafeHwnd(), MAKEINTRESOURCE(IDD));
	GetDlgItem(IDOK)->EnableWindow(FALSE);
	CSkinMgr::SetDlgOkCancelBtnsColor(&m_btnOK, &m_btnCancel);
	m_editName.SetBoundBoxClr(CSkinMgr::Get()->m_clrDlgEditBorder.ToCOLORREF(),
		CSkinMgr::Get()->m_clrDlgEditBorderHov.ToCOLORREF());

	m_fontTitleBar.CreateFont(22, 0, 0, 0, FW_BOLD, FALSE, FALSE, 0,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, FONT_MAIN_USED);

	EnableToolTips();
	m_tooltip.Create(this, 0x40);
	m_tooltip.AddTool(GetDlgItem(IDC_SETNAME), _T(""));
	m_tooltip.SetMaxTipWidth(600);
	GetWindowText(m_csTitle);

	GetDlgItem(IDC_STATIC_SAVETO)->ShowWindow(SW_HIDE);
	return TRUE;  
	
}
void CSaveArtSettingDlg::OnOK()
{
	UpdateData();
	CDialog::OnOK();
}

void CSaveArtSettingDlg::OnPaint()
{
	CPaintDC dc(this);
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
	memDC.FillSolidRect(rcClient.left, rcClient.top, rcClient.Width(), rcClient.Height(), CLR_DLG_BG);
	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	memDC.FillSolidRect(&rcClient, pSkinMgr->m_clrDlgBg.ToCOLORREF());
	
	














	CRect rcEdit;
	m_editName.GetWindowRect(&rcEdit);
	ScreenToClient(&rcEdit);
	rcEdit.InflateRect(3, 3);
	CSkinMgr::DrawRoundRect(g, rcEdit, 6, 1, CSkinMgr::Get()->m_clrDlgEditBorder, FALSE, 0);
	
	CRect rcStc;
	GetDlgItem(IDC_STATIC_SAVETO)->GetWindowRect(&rcStc);
	ScreenToClient(&rcStc);
	CString cs;
	GetDlgItemText(IDC_STATIC_SAVETO, cs);
	RectF rf; rf.X = rcStc.left; rf.Width = rcStc.Width(); rf.Y = rcStc.top; rf.Height = rcStc.Height();
	CSkinMgr::DrawText(g, cs, rf, FALSE, TRUE, TRUE, pSkinMgr->m_clrText61, 
		pSkinMgr->m_csFontMain, 12 * 0.75f, FontStyleRegular);
	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);

	memBmp.DeleteObject();
	memDC.DeleteDC();
}

HBRUSH CSaveArtSettingDlg::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
{
	return (HBRUSH)::GetStockObject(WHITE_BRUSH);
	
}

void CSaveArtSettingDlg::OnEnChangeSetname()
{
	
	
	
	
	


	using namespace std;
	const std::wregex re(L"[\\/\\:\\\\*\?\"<>\\|]", std::wregex::ECMAScript);
	CString sOldText = m_csName;
	UpdateData(TRUE);
	bool bValid = false;
	BOOL bCheckLen = FALSE;
	if (m_csName.GetLength() <= 100){
		if (!m_csName.IsEmpty())
		{
			std::wstring fileName(m_csName.GetBuffer());
			bValid = !std::regex_search(fileName, re);
		}
	}
	else
	{
		bCheckLen = TRUE;
		bValid = true;
	}

	CWnd* pWnd = GetDlgItem(IDC_SETNAME);
	if (!m_csName.IsEmpty() && (!bValid || bCheckLen == TRUE)){
		CString strMsg;
		if (!bValid)
			strMsg = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PAGEDESIGN_INVALIDFILENAME);
		else
			strMsg = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_TOOLONG_NAME);
		m_tooltip.UpdateTipText(strMsg, pWnd);
		CToolInfo       sTinfo;
		m_tooltip.GetToolInfo(sTinfo, pWnd);
		sTinfo.uFlags = TTF_TRACK;
		m_tooltip.SetToolInfo(&sTinfo);

		CRect rect;
		pWnd->GetWindowRect(rect);
		m_tooltip.SendMessage(TTM_TRACKPOSITION, 0, (LPARAM)MAKELONG(rect.left, rect.bottom));
		m_tooltip.SendMessage(TTM_TRACKACTIVATE, TRUE, (LPARAM)&sTinfo);

		
		if (!bValid)
		{
			const wregex reg(L"[\\/\\:\\\\*\?\"<>\\|]", wregex::ECMAScript | wregex::icase);
			wstring ws = m_csName.GetBuffer();
			m_csName = regex_replace(ws, reg, wstring(L"")).data();
			m_bCheck = FALSE;
		}
		else
		{
			m_csName = sOldText;
			GetDlgItem(IDC_SETNAME)->SetWindowText(m_csName);
			m_bCheck = TRUE;
		}
		UpdateData(FALSE);
		SetTimer(1, 2000, NULL);

		auto len = m_csName.GetLength();
		m_editName.SetSel(len, len);

	}
	else
	{
		if (m_bCheck == FALSE)
			m_tooltip.UpdateTipText(_T(""), pWnd);
	}
	GetDlgItem(IDOK)->EnableWindow(!m_csName.IsEmpty());
}

BOOL CSaveArtSettingDlg::PreTranslateMessage(MSG* pMsg)
{
	if (WM_SYSKEYDOWN == pMsg->message && pMsg->wParam == VK_MENU) {
		return TRUE;
	}
	switch (pMsg->message)
	{
	case WM_KEYDOWN:
	case WM_SYSKEYDOWN:
	case WM_LBUTTONDOWN:
	case WM_RBUTTONDOWN:
	case WM_MBUTTONDOWN:
	case WM_LBUTTONUP:
	case WM_RBUTTONUP:
	case WM_MBUTTONUP:
	case WM_MOUSEMOVE:
		m_tooltip.RelayEvent(pMsg);
		break;
	}

	return CDialog::PreTranslateMessage(pMsg);
}

void CSaveArtSettingDlg::OnKillfocusEdit1()
{
	m_tooltip.UpdateTipText(_T(""), GetDlgItem(IDC_SETNAME));
}


void CSaveArtSettingDlg::OnTimer(UINT_PTR nIDEvent)
{
	
	m_bCheck = FALSE;
	m_tooltip.UpdateTipText(_T(""), GetDlgItem(IDC_SETNAME));
	CDialog::OnTimer(nIDEvent);
}


void CSaveArtSettingDlg::OnMove(int x, int y)
{
	CDialog::OnMove(x, y);

	if (m_hWnd && m_tooltip.m_hWnd)
		m_tooltip.UpdateTipText(_T(""), GetDlgItem(IDC_SETNAME));
}



LRESULT CSaveArtSettingDlg::DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam)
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

void CSaveArtSettingDlg::InitTitleBar()
{
	m_nTitleHeight = 50;
	m_nFrameWidth = ::GetSystemMetrics(SM_CXFRAME);
	m_bNCHovering = FALSE;
	m_bNCTracking = FALSE;
	m_bNcLBtnDown = FALSE;
	
}



void CSaveArtSettingDlg::OnNcPaint()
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


	Gdiplus::Graphics graphics(MemDC.GetSafeHdc());
	graphics.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	pWinDC->Attach(MemDC.GetSafeHdc());


	RectF destRect;
	SolidBrush br_bg(Color(255, 240, 240, 240));

	destRect.X = 0;
	destRect.Y = 0;
	destRect.Width = rcWindow.Width();
	destRect.Height = rcWindow.Height();
	graphics.FillRectangle(&br_bg, destRect);




	
	{

		CString csTitle = m_csTitle;
		CFont* pOldFont = MemDC.SelectObject(&m_fontTitleBar);
		MemDC.SetTextColor(RGB(0, 0, 0));
		CRect rcText(rcWindow.left + 32, rcWindow.top + m_nFrameWidth, rcWindow.right, rcWindow.top + m_nFrameWidth + m_nTitleHeight);
		MemDC.DrawText(csTitle, rcText, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
		MemDC.SelectObject(pOldFont);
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
		int nMargin = 20;
		int nBtnSize = 32;
		m_rcCloseBtn = CRect(rcWindow.right - nMargin - nBtnSize, rcWindow.top, rcWindow.right - nMargin, rcWindow.top + nBtnSize);
		int nTitleHeight = m_nFrameWidth * 2 + m_nTitleHeight;
		int dy = (nTitleHeight - m_rcCloseBtn.Height()) / 2;
		if (dy > 0) {
			m_rcCloseBtn.OffsetRect(0, dy);
		}
		COLORREF clrbg = m_bHoverCloseBtn ? RGB(255, 98, 98) : RGB(240, 240, 240);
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

void CSaveArtSettingDlg::OnNcCalcSize(BOOL bCalcValidRects, NCCALCSIZE_PARAMS* lpncsp)
{
	

	if (bCalcValidRects) {

		CRect& rc = (CRect&)lpncsp->rgrc[0];
		rc.top += m_nTitleHeight;
		
		
		
		rc.left += m_nFrameWidth;
		rc.bottom -= m_nFrameWidth;
		rc.right -= m_nFrameWidth;
	}

}
LRESULT CSaveArtSettingDlg::OnNcHitTest(CPoint point)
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



BOOL CSaveArtSettingDlg::OnNcActivate(BOOL bActive)
{
	OnNcPaint();
	return TRUE;
}

void CSaveArtSettingDlg::OnNcLButtonDblClk(UINT nHitTest, CPoint point)
{

}

void CSaveArtSettingDlg::OnNcLButtonDown(UINT nHitTest, CPoint point)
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

void CSaveArtSettingDlg::OnNcLButtonUp(UINT nHitTest, CPoint point)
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
void CSaveArtSettingDlg::OnNcRButtonDown(UINT nHitTest, CPoint point)
{
	CRect rtButton;
	CRect rcWindow;
	GetWindowRect(&rcWindow);
	CPoint pt = point;
	pt.x -= rcWindow.left;
	pt.y -= rcWindow.top;

	CDialogEx::OnNcRButtonDown(nHitTest, point);
}
void CSaveArtSettingDlg::OnNcRButtonUp(UINT nHitTest, CPoint point)
{
	CDialogEx::OnNcRButtonUp(nHitTest, point);
}
void CSaveArtSettingDlg::OnNcMouseMove(UINT nHitTest, CPoint point)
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

void CSaveArtSettingDlg::OnNcMouseHover(UINT nFlags, CPoint point)
{
	m_bNCHovering = TRUE;
}

void CSaveArtSettingDlg::OnNcMouseLeave()
{
	m_bNCTracking = FALSE;
	m_bNCHovering = FALSE;
	m_bNcLBtnDown = FALSE;

	m_bHoverCloseBtn = FALSE;
	OnNcPaint();
}


BOOL CSaveArtSettingDlg::OnNcCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (!CDialogEx::OnNcCreate(lpCreateStruct))
		return FALSE;
	InitTitleBar();

	return TRUE;
}

LRESULT CSaveArtSettingDlg::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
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
void CSaveArtSettingDlg::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);

	if (nType == SIZE_MAXIMIZED ||
		nType == SIZE_RESTORED) {
		OnNcPaint();
	}
}