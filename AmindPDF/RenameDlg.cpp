


#include "pch.h"
#include "AmindPDF.h"
#include "RenameDlg.h"
#include "afxdialogex.h"
#include "ui_style.h"
#include "dlg_widgets.h"
#include "SkinMgr/SkinMgr.h"



IMPLEMENT_DYNAMIC(CRenameDlg, CDialogEx)

CRenameDlg::CRenameDlg(CWnd* pParent )
	: CDialogEx(IDD_RENAME, pParent)
	, m_csNewName(_T(""))
{
	m_hBgBrush = NULL;
	m_hBrEdit = NULL;

	m_bClickCloseBtn = FALSE;
	m_bHoverCloseBtn = FALSE;
	m_nTitleHeight = 42;
	m_nFrameWidth = 4;
	m_bNCHovering = FALSE;
	m_bNCTracking = FALSE;
	m_bNcLBtnDown = FALSE;
}

CRenameDlg::~CRenameDlg()
{
}

void CRenameDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EDIT_NEWNAME, m_csNewName);
	DDX_Control(pDX, IDC_EDIT_NEWNAME, m_edtName);
	DDX_Control(pDX, IDOK, m_btnOK);
	DDX_Control(pDX, IDCANCEL, m_btnCancel);
}


BEGIN_MESSAGE_MAP(CRenameDlg, CDialogEx)
	ON_BN_CLICKED(IDOK, &CRenameDlg::OnBnClickedOk)
	ON_EN_CHANGE(IDC_EDIT_NEWNAME, &CRenameDlg::OnEnChangeEdit)

	ON_WM_CTLCOLOR()
	ON_WM_DESTROY()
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





void CRenameDlg::OnBnClickedOk()
{
	UpdateData(TRUE);
	if (m_csNewName.IsEmpty()) {
		return;
	}
	CDialogEx::OnOK();
}


BOOL CRenameDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	theApp.EnableWindowRoundedCorners(GetSafeHwnd(), DWMWCP_ROUND_A);

	m_fontTitleBar.CreateFont(22, 0, 0, 0, FW_BOLD, FALSE, FALSE, 0,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, FONT_MAIN_USED);

	UpdateData(FALSE);
	int nChars = m_csNewName.GetLength();
	((CEdit*)GetDlgItem(IDC_EDIT_NEWNAME))->SetSel(0, nChars - 1);
	GetDlgItem(IDOK)->EnableWindow(FALSE);
	CSkinMgr::Get()->SetDlgOkCancelBtnsColor(&m_btnOK, &m_btnCancel);






	
	m_edtName.SetUnderline(TRUE, CSkinMgr::Get()->m_clrDlgBg.ToCOLORREF(),
	                       CSkinMgr::Get()->m_clrDlgBg.ToCOLORREF());
	m_edtName.SetClrNC(CSkinMgr::Get()->m_clrDlgBg.ToCOLORREF(),
	                   CSkinMgr::Get()->m_clrDlgEditBgCold.ToCOLORREF());
	m_edtName.SetVCenterText(FALSE);
	

	return TRUE;  
				  
}
void CRenameDlg::OnEnChangeEdit()
{
	CString cs;
	GetDlgItemText(IDC_EDIT_NEWNAME, cs);
	GetDlgItem(IDOK)->EnableWindow(!cs.IsEmpty() && 0 != cs.Compare(m_csNewName));
	
}
LRESULT CRenameDlg::DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam)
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
void CRenameDlg::OnNcPaint()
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


	Gdiplus::RectF destRect;
	CSkinMgr* pSkin = CSkinMgr::Get();
	Gdiplus::SolidBrush br_bg(pSkin ? pSkin->m_clrDlgBg : Gdiplus::Color(255, 240, 240, 240));

	destRect.X = 0;
	destRect.Y = 0;
	destRect.Width = rcWindow.Width();
	destRect.Height = rcWindow.Height();
	graphics.FillRectangle(&br_bg, destRect);




	
	{
		CString csTitle;
		GetWindowText(csTitle);
		CFont* pOldFont = MemDC.SelectObject(&m_fontTitleBar);
		MemDC.SetTextColor(pSkin ? pSkin->m_clrText36.ToCOLORREF() : RGB(0, 0, 0));
		CRect rcText(rcWindow.left + 12, rcWindow.top + m_nFrameWidth, rcWindow.right, rcWindow.top + m_nFrameWidth + m_nTitleHeight);
		MemDC.DrawText(csTitle, rcText, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
		MemDC.SelectObject(pOldFont);
	}
	
	{
		CBrush* pOldBr = (CBrush*)MemDC.SelectStockObject(NULL_BRUSH);
		CPen pen;
		pen.CreatePen(PS_SOLID, 1, pSkin ? pSkin->m_clrDlgBlockBorder.ToCOLORREF()
		                                : RGB(204, 204, 204));
		CPen* pOldPen = MemDC.SelectObject(&pen);
		MemDC.RoundRect(&rcWindow, CPoint(6, 6));
		MemDC.SelectObject(pOldPen);
		MemDC.SelectObject(pOldBr);
		pen.DeleteObject();
	}
	
	{
		int nMargin = 20;
		int nBtnSize = 32;
		m_rcCloseBtn = CRect(rcWindow.right - nMargin - nBtnSize, rcWindow.top,
		                     rcWindow.right - nMargin, rcWindow.top + nBtnSize);
		int nTitleHeight = m_nFrameWidth * 2 + m_nTitleHeight;
		int dy = (nTitleHeight - m_rcCloseBtn.Height()) / 2;
		if (dy > 0)
			m_rcCloseBtn.OffsetRect(0, dy);
		CRect rcGlyph = m_rcCloseBtn;
		rcGlyph.DeflateRect(3, 3);
		g_DrawDlgCloseButton(graphics, rcGlyph, m_bHoverCloseBtn);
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

void CRenameDlg::OnNcCalcSize(BOOL bCalcValidRects, NCCALCSIZE_PARAMS* lpncsp)
{
	

	if (bCalcValidRects) {

		CRect& rc = (CRect&)lpncsp->rgrc[0];
		rc.top += m_nTitleHeight;
		
		
		
		rc.left += m_nFrameWidth;
		rc.bottom -= m_nFrameWidth;
		rc.right -= m_nFrameWidth;
	}

}
LRESULT CRenameDlg::OnNcHitTest(CPoint point)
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
LRESULT CRenameDlg::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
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


BOOL CRenameDlg::OnNcActivate(BOOL bActive)
{
	OnNcPaint();
	return TRUE;
}

void CRenameDlg::OnNcLButtonDblClk(UINT nHitTest, CPoint point)
{

}

void CRenameDlg::OnNcLButtonDown(UINT nHitTest, CPoint point)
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

void CRenameDlg::OnNcLButtonUp(UINT nHitTest, CPoint point)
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
void CRenameDlg::OnNcRButtonDown(UINT nHitTest, CPoint point)
{
	CRect rtButton;
	CRect rcWindow;
	GetWindowRect(&rcWindow);
	CPoint pt = point;
	pt.x -= rcWindow.left;
	pt.y -= rcWindow.top;

	CDialogEx::OnNcRButtonDown(nHitTest, point);
}
void CRenameDlg::OnNcRButtonUp(UINT nHitTest, CPoint point)
{
	CDialogEx::OnNcRButtonUp(nHitTest, point);
}
void CRenameDlg::OnNcMouseMove(UINT nHitTest, CPoint point)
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

void CRenameDlg::OnNcMouseHover(UINT nFlags, CPoint point)
{
	m_bNCHovering = TRUE;
}

void CRenameDlg::OnNcMouseLeave()
{
	m_bNCTracking = FALSE;
	m_bNCHovering = FALSE;
	m_bNcLBtnDown = FALSE;

	m_bHoverCloseBtn = FALSE;
	OnNcPaint();
}


BOOL CRenameDlg::OnNcCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (!CDialogEx::OnNcCreate(lpCreateStruct))
		return FALSE;
	InitTitleBar();

	return TRUE;
}
void CRenameDlg::InitTitleBar()
{
	m_nTitleHeight = 50;
	m_nFrameWidth = ::GetSystemMetrics(SM_CXFRAME);
	m_bNCHovering = FALSE;
	m_bNCTracking = FALSE;
	m_bNcLBtnDown = FALSE;
	
}
HBRUSH CRenameDlg::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
{
	CRect rcClient;
	pWnd->GetClientRect(rcClient);
	if (nCtlColor == CTLCOLOR_STATIC) {
		UINT uID = pWnd->GetDlgCtrlID();
		if (uID == IDC_STATIC_NAME) {
			pDC->SetTextColor(CSkinMgr::Get()->m_clrText129.ToCOLORREF());
			pDC->SetBkColor(CLR_DLG_BG);
			pDC->FillSolidRect(rcClient, CLR_DLG_BG);
			
		}
	}
	else if (nCtlColor == CTLCOLOR_EDIT) {
		pDC->SetTextColor(CSkinMgr::Get()->m_clrDlgEditText.ToCOLORREF());
		return CSkinMgr::Get()->ApplyDlgField(pDC, pWnd->IsWindowEnabled());
	}
	if (!m_hBgBrush) {
		m_hBgBrush = ::CreateSolidBrush(CLR_DLG_BG);
	}
	return m_hBgBrush;
}

void CRenameDlg::OnDestroy()
{
	CDialogEx::OnDestroy();
	
	::DeleteObject(m_hBgBrush);
	::DeleteObject(m_hBrEdit);

	
}