


#include "pch.h"
#include "AmindPDF.h"
#include "PasswordSaveHintDlg.h"
#include "afxdialogex.h"
#include "Amd_Language.h"
#include "Utilities.h"

#include "ui_style.h"
#include "SkinMgr/SkinMgr.h"



IMPLEMENT_DYNAMIC(CPasswordSaveHintDlg, CDialogEx)

CPasswordSaveHintDlg::CPasswordSaveHintDlg(CWnd* pParent )
	: CDialogEx(IDD, pParent)
{

	m_hBg = NULL;
	m_pBmpIcon = NULL;
	m_bClickCloseBtn = m_bHoverCloseBtn = FALSE;
}

CPasswordSaveHintDlg::~CPasswordSaveHintDlg()
{
}

void CPasswordSaveHintDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDOK, m_btnOK);
	DDX_Control(pDX, IDCANCEL, m_btnCancel);
}


BEGIN_MESSAGE_MAP(CPasswordSaveHintDlg, CDialogEx)
	ON_WM_CTLCOLOR()
	ON_WM_PAINT()
	ON_WM_SIZE()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
END_MESSAGE_MAP()


HBRUSH CPasswordSaveHintDlg::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
{
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	UINT uID = pWnd->GetDlgCtrlID();
	CRect rcClient;
	pWnd->GetClientRect(rcClient);
	if (nCtlColor == CTLCOLOR_STATIC) {
		pDC->FillSolidRect(rcClient, pSkinMgr->m_clrDlgBg.ToCOLORREF());
	}
	if (NULL == m_hBg) {
		m_hBg = ::CreateSolidBrush(pSkinMgr->m_clrDlgBg.ToCOLORREF());
	}

	return m_hBg;
}



BOOL CPasswordSaveHintDlg::OnInitDialog()
{
	theApp.EnableWindowRoundedCorners(GetSafeHwnd(), DWMWCP_ROUND_A);

	CDialogEx::OnInitDialog();
	



















	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));
	
	CSkinMgr::SetDlgOkCancelBtnsColor(&m_btnOK, &m_btnCancel);
	if (!m_csTip1.IsEmpty()) {
		SetDlgItemText(IDC_STATIC_TIP, m_csTip1);
	}
	CRect rcPic;
	GetDlgItem(IDC_STATIC_PIC)->GetWindowRect(&rcPic);
	m_pBmpIcon = CSkinMgr::LoadPDFPage(IDR_PDF_SECURITYPROMPT_ICON, 0, rcPic.Width(), rcPic.Height());
	GetDlgItem(IDC_STATIC_PIC)->ShowWindow(SW_HIDE);

	UINT uStcs[] = { IDC_STATIC_TIP,IDC_STATIC_TIP2 };
	for (int i = 0; i < sizeof(uStcs) / sizeof(UINT); i++) {
		GetDlgItem(uStcs[i])->ShowWindow(SW_HIDE);
	}
	return TRUE;  
				  
}
BOOL CPasswordSaveHintDlg::DestroyWindow()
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

void CPasswordSaveHintDlg::OnOK()
{
	

	UpdateData(TRUE);

	CDialog::OnOK();
}

void CPasswordSaveHintDlg::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);
	
}
void CPasswordSaveHintDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
	m_bClickCloseBtn = m_rcCloseBtn.PtInRect(point);
	CDialogEx::OnLButtonDown(nFlags, point);
}
void CPasswordSaveHintDlg::OnLButtonUp(UINT nFlags, CPoint point)
{
	CDialogEx::OnLButtonUp(nFlags, point);
	if (m_bClickCloseBtn && m_rcCloseBtn.PtInRect(point)) {
		SendMessage(WM_SYSCOMMAND, SC_CLOSE, 0);
		return;
	}

}
void CPasswordSaveHintDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	if (!m_bHoverCloseBtn) {
		if (m_rcCloseBtn.PtInRect(point)) {
			m_bHoverCloseBtn = TRUE;
			InvalidateRect(&m_rcCloseBtn);
		}
	}
	else {
		if (!m_rcCloseBtn.PtInRect(point)) {
			m_bHoverCloseBtn = FALSE;
			InvalidateRect(&m_rcCloseBtn);
		}
	}

	CDialogEx::OnMouseMove(nFlags, point);
}
void CPasswordSaveHintDlg::OnPaint()
{
	CPaintDC dc(this); 
	CSkinMgr* pSkinMgr = CSkinMgr::Get();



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
	
	CSkinMgr::FilleRect(g, rcClient, pSkinMgr->m_clrDlgBg);

	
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
		int nMargin = 20;
		int nBtnSize = 32;
		m_rcCloseBtn = CRect(rcClient.right - nMargin - nBtnSize, rcClient.top, rcClient.right - nMargin, rcClient.top + nBtnSize);

		int dy = 12;
		if (dy > 0) {
			m_rcCloseBtn.OffsetRect(0, dy);
		}
		Color clrbg = m_bHoverCloseBtn ? pSkinMgr->m_clrCheckBtnBorderHovering : pSkinMgr->m_clrDlgBg;

		CSkinMgr::DrawRoundRect(g, m_rcCloseBtn, 6, 1,
			clrbg, TRUE, clrbg);
		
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
	}
	{
		UINT uStcs[] = { IDC_STATIC_TIP,IDC_STATIC_TIP2 };
		for (int i = 0; i < sizeof(uStcs) / sizeof(UINT); i++) {
			BOOL bBold = uStcs[i] == IDC_STATIC_TIP;
			CRect rc;
			GetDlgItem(uStcs[i])->GetWindowRect(&rc);
			ScreenToClient(&rc);
			CString cs;
			GetDlgItemText(uStcs[i], cs);
			CSkinMgr::FilleRect(g, rc, pSkinMgr->m_clrDlgBg);
			RectF rf; rf.X = rc.left; rf.Width = rc.Width(); rf.Y = rc.top; rf.Height = rc.Height();
			CSkinMgr::DrawText(g, cs, rf, TRUE, FALSE, TRUE,
				pSkinMgr->m_clrText91, pSkinMgr->m_csFontMain,
				(bBold ? 14 : 12)* 0.75f, bBold ? FontStyleBold : FontStyleRegular);
		}
	}

	
	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);

	memBmp.DeleteObject();
	memDC.DeleteDC();
}


LRESULT CPasswordSaveHintDlg::DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam)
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

BOOL CPasswordSaveHintDlg::PreTranslateMessage(MSG* pMsg)
{
	if (pMsg->message == WM_LBUTTONDOWN
		&& pMsg->message != WM_LBUTTONUP) {
		CPoint pt;
		GetCursorPos(&pt);
		CPoint ptClient = pt;
		ScreenToClient(&ptClient);

		if (!m_rcCloseBtn.PtInRect(ptClient)) {
			PostMessage(WM_NCLBUTTONDOWN, HTCAPTION, MAKELPARAM(pt.x, pt.y));
		}

	}
	if (WM_SYSKEYDOWN == pMsg->message && pMsg->wParam == VK_MENU) {
		return TRUE;
	}
	





	return CDialogEx::PreTranslateMessage(pMsg);
}



IMPLEMENT_DYNAMIC(CRemovePasswordPromptDlg, CDialogEx)

CRemovePasswordPromptDlg::CRemovePasswordPromptDlg(CWnd* pParent )
	: CDialogEx(IDD, pParent)
{

	m_hBg = NULL;
	m_pBmpIcon = NULL;
	m_bClickCloseBtn = m_bHoverCloseBtn = FALSE;
}

CRemovePasswordPromptDlg::~CRemovePasswordPromptDlg()
{
}

void CRemovePasswordPromptDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDOK, m_btnOK);
	DDX_Control(pDX, IDCANCEL, m_btnCancel);
}


BEGIN_MESSAGE_MAP(CRemovePasswordPromptDlg, CDialogEx)
	ON_WM_CTLCOLOR()
	ON_WM_PAINT()
	ON_WM_SIZE()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
END_MESSAGE_MAP()


HBRUSH CRemovePasswordPromptDlg::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
{
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	UINT uID = pWnd->GetDlgCtrlID();
	CRect rcClient;
	pWnd->GetClientRect(rcClient);
	if (nCtlColor == CTLCOLOR_STATIC) {
		pDC->FillSolidRect(rcClient, pSkinMgr->m_clrDlgBg.ToCOLORREF());
	}
	if (NULL == m_hBg) {
		m_hBg = ::CreateSolidBrush(pSkinMgr->m_clrDlgBg.ToCOLORREF());
	}
	return m_hBg;
}



BOOL CRemovePasswordPromptDlg::OnInitDialog()
{
	theApp.EnableWindowRoundedCorners(GetSafeHwnd(), DWMWCP_ROUND_A);
	CDialogEx::OnInitDialog();
	



















	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CSkinMgr::SetDlgOkCancelBtnsColor(&m_btnOK, &m_btnCancel);
	{
		m_btnOK.SetBgClr(pSkinMgr->m_clrDlgBg);
		m_btnOK.SetColors(pSkinMgr->m_clrDlgBtnOk_Red, pSkinMgr->m_clrDlgBtnOkHov_Red, pSkinMgr->m_clrDlgBtnOkDisable);
		m_btnOK.SetBorderColors(pSkinMgr->m_clrDlgBtnOk_Red, pSkinMgr->m_clrDlgBtnOkHov_Red, pSkinMgr->m_clrDlgBtnOkDisable);
		m_btnOK.SetTextColors(pSkinMgr->m_clrDlgBtnOkText, pSkinMgr->m_clrDlgBtnOkTextHov, pSkinMgr->m_clrDlgBtnOkTextDisable);
	}
	if (!m_csTip1.IsEmpty()) {
		SetDlgItemText(IDC_STATIC_TIP, m_csTip1);
	}
	CRect rcPic;
	GetDlgItem(IDC_STATIC_PIC)->GetWindowRect(&rcPic);
	m_pBmpIcon = CSkinMgr::LoadPDFPage(IDR_PDF_PROMPT_DLG_ICONS, ICON_PROMPT_DELETE, rcPic.Width(), rcPic.Height());
	GetDlgItem(IDC_STATIC_PIC)->ShowWindow(SW_HIDE);

	UINT uStcs[] = {IDC_STATIC_TIP2 };
	for (int i = 0; i < sizeof(uStcs) / sizeof(UINT); i++) {
		GetDlgItem(uStcs[i])->ShowWindow(SW_HIDE);
	}

	m_csTitle = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PROMPT_DLGS_TITLE);

	return TRUE;  
				  
}
BOOL CRemovePasswordPromptDlg::DestroyWindow()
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

void CRemovePasswordPromptDlg::OnOK()
{
	CDialog::OnOK();
}

void CRemovePasswordPromptDlg::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);

}
void CRemovePasswordPromptDlg::OnPaint()
{
	CPaintDC dc(this); 
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	
	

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
	
	CSkinMgr::FilleRect(g, rcClient, pSkinMgr->m_clrDlgBg);

	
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
	RectF rf; rf.X = rcTitle.left + 12; rf.Width = rcTitle.Width() - 12;
	rf.Y = rcTitle.top; rf.Height = rcTitle.Height();

	CSkinMgr::DrawText(g, m_csTitle, rf, FALSE, FALSE, TRUE,
		pSkinMgr->m_clrText61, pSkinMgr->m_csFontMain, 14 * 0.75, FontStyleBold);

	CSkinMgr::DrawLine(g, pSkinMgr->m_clrDlgSep, 1, rcClient.left, rcTitle.bottom, rcClient.right, rcTitle.bottom);

	
	CRect rcTip;
	GetDlgItem(IDC_STATIC_TIP2)->GetWindowRect(&rcTip);
	ScreenToClient(&rcTip);
	rf.X = rcTip.left; rf.Width = rcTip.Width();
	rf.Y = rcTip.top; rf.Height = rcTip.Height();

	CString csTip;
	GetDlgItemText(IDC_STATIC_TIP2, csTip);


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
		rf.Y += (h + nLineSpace);
	}

	
	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);

	memBmp.DeleteObject();
	memDC.DeleteDC();
}

void CRemovePasswordPromptDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
	m_bClickCloseBtn = m_rcCloseBtn.PtInRect(point);
	CDialogEx::OnLButtonDown(nFlags, point);
}
void CRemovePasswordPromptDlg::OnLButtonUp(UINT nFlags, CPoint point)
{
	CDialogEx::OnLButtonUp(nFlags, point);
	if (m_bClickCloseBtn && m_rcCloseBtn.PtInRect(point)) {
		SendMessage(WM_SYSCOMMAND, SC_CLOSE, 0);
		return;
	}

}
void CRemovePasswordPromptDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	BOOL bHov = m_bHoverCloseBtn;
	m_bHoverCloseBtn = m_rcCloseBtn.PtInRect(point);
	if (bHov != m_bHoverCloseBtn) {
		InvalidateRect(&m_rcCloseBtn);
	}
	

	CDialogEx::OnMouseMove(nFlags, point);
}
LRESULT CRemovePasswordPromptDlg::DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam)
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

BOOL CRemovePasswordPromptDlg::PreTranslateMessage(MSG* pMsg)
{
	if (pMsg->message == WM_LBUTTONDOWN
		&& pMsg->message != WM_LBUTTONUP) {
		CPoint pt;
		GetCursorPos(&pt);
		CPoint ptClient = pt;
		ScreenToClient(&ptClient);

		if (!m_rcCloseBtn.PtInRect(ptClient)) {
			PostMessage(WM_NCLBUTTONDOWN, HTCAPTION, MAKELPARAM(pt.x, pt.y));
		}

	}
	if (WM_SYSKEYDOWN == pMsg->message && pMsg->wParam == VK_MENU) {
		return TRUE;
	}
	





	return CDialogEx::PreTranslateMessage(pMsg);
}
