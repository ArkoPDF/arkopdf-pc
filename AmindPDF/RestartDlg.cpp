


#include "pch.h"
#include "AmindPDF.h"
#include "RestartDlg.h"
#include "afxdialogex.h"
#include "Utilities.h"
#include "Amd_Language.h"

#include "ui_style.h"
#include "SkinMgr/SkinMgr.h"

#define CLR_RESTARTDLG_BACKGROUND CLR_DLG_BG
IMPLEMENT_DYNAMIC(CRestartDlg, CDialogEx)

CRestartDlg::CRestartDlg(CWnd* pParent )
	: CDialogEx(IDD, pParent)
{
	m_hBg = NULL;
	m_pBmpIcon = NULL;
	m_bClickCloseBtn = FALSE;
	m_bHoverCloseBtn = FALSE;
}

CRestartDlg::~CRestartDlg()
{
}

void CRestartDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDOK, m_btnOK);
	DDX_Control(pDX, IDCANCEL, m_btnCancel);
}


BOOL CRestartDlg::DestroyWindow()
{
	
	if (m_pBmpIcon) {
		m_pBmpIcon->Release();
		m_pBmpIcon = NULL;
	}
	if (m_hBg) {
		::DeleteObject(m_hBg);
	}

	return CDialogEx::DestroyWindow();
}
BEGIN_MESSAGE_MAP(CRestartDlg, CDialogEx)
	ON_WM_CTLCOLOR()
	ON_WM_PAINT()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_WM_ERASEBKGND()
END_MESSAGE_MAP()

LRESULT CRestartDlg::DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam)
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
BOOL CRestartDlg::PreTranslateMessage(MSG* pMsg)
{
	if (pMsg->message == WM_LBUTTONDOWN
		&& pMsg->message != WM_LBUTTONUP) {
		CPoint pt;
		GetCursorPos(&pt);
		CPoint ptClient = pt;
		ScreenToClient(&ptClient);

		if (m_rcTitle.PtInRect(ptClient)&&!m_rcCloseBtn.PtInRect(ptClient)) {
			PostMessage(WM_NCLBUTTONDOWN, HTCAPTION, MAKELPARAM(pt.x, pt.y));
		}

	}
	if (WM_SYSKEYDOWN == pMsg->message && pMsg->wParam == VK_MENU) {
		return TRUE;
	}
	





	return CDialogEx::PreTranslateMessage(pMsg);
}


BOOL CRestartDlg::OnInitDialog()
{
	theApp.EnableWindowRoundedCorners(GetSafeHwnd(), DWMWCP_ROUND_A);
	CDialogEx::OnInitDialog();
	
	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));
	
	

	CSkinMgr::SetDlgOkCancelBtnsColor(&m_btnOK, &m_btnCancel);
	AdjustButtonsForText();

	CRect rcPic;
	GetDlgItem(IDC_STATIC_PIC)->GetWindowRect(&rcPic);
	m_pBmpIcon = CSkinMgr::LoadPDFPage(IDR_PDF_RESTART_DLG_ICON, 0, rcPic.Width(), rcPic.Height());
	GetDlgItem(IDC_STATIC_PIC)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_STATIC_RESTARTPROMPT)->ShowWindow(SW_HIDE);
	m_csTitle = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PROMPT_DLGS_TITLE);

	return TRUE;  
				  
}




void CRestartDlg::AdjustButtonsForText()
{
	if (!::IsWindow(m_btnOK.GetSafeHwnd()) || !::IsWindow(m_btnCancel.GetSafeHwnd())) {
		return;
	}
	CClientDC dc(this);
	Gdiplus::Graphics g(dc.GetSafeHdc());
	CSkinMgr* pSkinMgr = CSkinMgr::Get();

	CRect rcOK, rcCancel;
	m_btnOK.GetWindowRect(&rcOK);
	ScreenToClient(&rcOK);
	m_btnCancel.GetWindowRect(&rcCancel);
	ScreenToClient(&rcCancel);

	const int nPad = CSkinMgr::ScaleWidth(24);
	const int nGap = CSkinMgr::ScaleWidth(8);
	CString csText;
	int w = 0, h = 0;

	m_btnOK.GetWindowText(csText);
	CSkinMgr::MeasureText(g, csText, pSkinMgr->m_csFontMain,
		pSkinMgr->m_fDlgBtnOKFontSize, FontStyleRegular, w, h);
	int nNeed = w + nPad;
	if (nNeed > rcOK.Width()) {
		rcOK.left = rcOK.right - nNeed;
		m_btnOK.MoveWindow(&rcOK);
	}

	m_btnCancel.GetWindowText(csText);
	CSkinMgr::MeasureText(g, csText, pSkinMgr->m_csFontMain,
		pSkinMgr->m_fDlgBtnOKFontSize, FontStyleRegular, w, h);
	nNeed = w + nPad;
	if (nNeed < rcCancel.Width()) {
		nNeed = rcCancel.Width();
	}
	rcCancel.right = rcOK.left - nGap;
	rcCancel.left = rcCancel.right - nNeed;
	m_btnCancel.MoveWindow(&rcCancel);
}

void CRestartDlg::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);
}

HBRUSH CRestartDlg::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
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
BOOL CRestartDlg::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;
}
void CRestartDlg::OnPaint()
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

	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CSkinMgr::FilleRect(g, rcClient, pSkinMgr->m_clrDlgBg, TRUE);

	float xScale, yScale;
	theApp.GetCurDPIScale(xScale, yScale);
	
	if (m_pBmpIcon) {
		IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
		if (pWinDC) {
			pWinDC->Attach(memDC.GetSafeHdc());
			CRect rcPic;
			GetDlgItem(IDC_STATIC_PIC)->GetWindowRect(&rcPic);
			ScreenToClient(&rcPic);
			int left = rcPic.left + (rcPic.Width() - m_pBmpIcon->GetWidth()) / 2;
			int top = rcPic.top + (rcPic.Height() - m_pBmpIcon->GetHeight()) / 2;
			pWinDC->SetDIBits(m_pBmpIcon, left, top);
			pWinDC->Release();
		}
	}
	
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
	m_rcTitle = rcTitle;
	RectF rf; rf.X = rcTitle.left + 12; rf.Width = rcTitle.Width() - 12; 
	rf.Y = rcTitle.top; rf.Height = rcTitle.Height();
	
	CSkinMgr::DrawText(g, m_csTitle, rf, FALSE, FALSE, TRUE,
		pSkinMgr->m_clrText61, pSkinMgr->m_csFontMain, 14 * 0.75, FontStyleBold);

	CSkinMgr::DrawLine(g, pSkinMgr->m_clrDlgSep, 1, rcClient.left, rcTitle.bottom, rcClient.right, rcTitle.bottom);

	
	CRect rcTip;
	GetDlgItem(IDC_STATIC_RESTARTPROMPT)->GetWindowRect(&rcTip);
	ScreenToClient(&rcTip);
	rf.X = rcTip.left; rf.Width = rcTip.Width();
	rf.Y = rcTip.top; rf.Height = rcTip.Height();

	CString csTip;
	GetDlgItemText(IDC_STATIC_RESTARTPROMPT, csTip);
	CStringArray arr;
	_SplitStringByCRLF(csTip, arr);
	int nLineSpace = 4;
	float s = 14 * 0.75f;
	for (int i = 0; i < arr.GetSize(); i++) {
		CString cs = arr.GetAt(i);
		int w = 0, h = 0;
		CSkinMgr::MeasureText2(g, cs, pSkinMgr->m_csFontMain, s, FontStyleRegular, rcTip.Width(), w, h);
		CSkinMgr::DrawText(g, cs, rf, FALSE, FALSE, FALSE, pSkinMgr->m_clrText77, 
			pSkinMgr->m_csFontMain, s, FontStyleRegular, FALSE, TRUE);
		rf.Y += (h+nLineSpace);
	}
	
	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);

	memBmp.DeleteObject();
	memDC.DeleteDC();
}


void CRestartDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
	m_bClickCloseBtn = m_rcCloseBtn.PtInRect(point);
	CDialogEx::OnLButtonDown(nFlags, point);
}
void CRestartDlg::OnLButtonUp(UINT nFlags, CPoint point)
{
	CDialogEx::OnLButtonUp(nFlags, point);
	if (m_bClickCloseBtn && m_rcCloseBtn.PtInRect(point)) {
		SendMessage(WM_SYSCOMMAND, SC_CLOSE, 0);
		return;
	}

}
void CRestartDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	BOOL bHov = m_bHoverCloseBtn;
	m_bHoverCloseBtn = m_rcCloseBtn.PtInRect(point);
	if (bHov != m_bHoverCloseBtn) {
		InvalidateRect(&m_rcCloseBtn);
	}
	

	CDialogEx::OnMouseMove(nFlags, point);
}
