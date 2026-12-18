


#include "pch.h"
#include "AmindPDF.h"
#include "WatermarkExistDlg.h"
#include "afxdialogex.h"
#include "Amd_Language.h"
#include "Utilities.h"

#include "dlg_widgets.h"
#include "SkinMgr/SkinMgr.h"


IMPLEMENT_DYNAMIC(CWatermarkExistDlg, CDialogEx)

CWatermarkExistDlg::CWatermarkExistDlg(CWnd* pParent )
	: CDialogEx(IDD, pParent)
{

}

CWatermarkExistDlg::~CWatermarkExistDlg()
{
}

void CWatermarkExistDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDOK, m_btnUpdate);
	DDX_Control(pDX, IDCANCEL, m_btnAddNew);
}
BOOL CWatermarkExistDlg::OnInitDialog()
{
	theApp.EnableWindowRoundedCorners(GetSafeHwnd(), DWMWCP_ROUND_A);

	CDialogEx::OnInitDialog();

	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));
	


	CString csNoteFormat = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PAGEDESIGN_ADDEXIST_NOTE);
	CString wsBK = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PAGEDESIGN_BACKGROUND);
	CString wsHF = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PAGEDESIGN_HEADERFOOTER);
	CString wsWM = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PAGEDESIGN_WATERMARK);

	CString wsBKInfo = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PAGEDESIGN_BK_INFO);
	CString wsHFInfo = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PAGEDESIGN_HF_INFO);
	CString wsWMInfo = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PAGEDESIGN_WM_INFO);

	CString csTitle;
	CString csInfo;
	if (0 == m_csElementName.CompareNoCase(wsBK)) {
		csInfo = wsBKInfo;
		csTitle = wsBK;
	}else if (0 == m_csElementName.CompareNoCase(wsHF)) {
		csInfo = wsHFInfo;
		csTitle = wsHF;
	}
	else if (0 == m_csElementName.CompareNoCase(wsWM)) {
		csInfo = wsWMInfo;
		csTitle = wsWM;
	}
	m_csTitle = csTitle;
	SetWindowText(csTitle);

	SetDlgItemText(IDC_ST_QUESTION, csInfo);

	CString csNote;
	csNote.Format(LPCWSTR(csNoteFormat), m_csElementName);
	SetDlgItemText(IDC_ST_NOTE, csNote);

	CSkinMgr::SetDlgOkCancelBtnsColor(&m_btnUpdate, &m_btnAddNew);

	CRect rcPic;
	GetDlgItem(IDC_STATIC_PIC)->GetWindowRect(&rcPic);
	m_pBmpIcon = CSkinMgr::LoadPDFPage(IDR_PDF_RESTART_DLG_ICON, 0, rcPic.Width(), rcPic.Height());
	GetDlgItem(IDC_STATIC_PIC)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_ST_QUESTION)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_ST_NOTE)->ShowWindow(SW_HIDE);

	return TRUE;  
				  
}

BEGIN_MESSAGE_MAP(CWatermarkExistDlg, CDialogEx)
	ON_BN_CLICKED(IDCANCEL, &CWatermarkExistDlg::OnBnClickedCancel)
	ON_WM_CTLCOLOR()
	ON_WM_PAINT()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_WM_ERASEBKGND()
END_MESSAGE_MAP()

BOOL CWatermarkExistDlg::DestroyWindow()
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


LRESULT CWatermarkExistDlg::DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam)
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
BOOL CWatermarkExistDlg::PreTranslateMessage(MSG* pMsg)
{
	if (pMsg->message == WM_LBUTTONDOWN
		&& pMsg->message != WM_LBUTTONUP) {
		CPoint pt;
		GetCursorPos(&pt);
		CPoint ptClient = pt;
		ScreenToClient(&ptClient);

		if (m_rcTitle.PtInRect(ptClient) && !m_rcCloseBtn.PtInRect(ptClient)) {
			PostMessage(WM_NCLBUTTONDOWN, HTCAPTION, MAKELPARAM(pt.x, pt.y));
		}

	}
	if (WM_SYSKEYDOWN == pMsg->message && pMsg->wParam == VK_MENU) {
		return TRUE;
	}
	





	return CDialogEx::PreTranslateMessage(pMsg);
}

void CWatermarkExistDlg::OnBnClickedCancel()
{
	
	CDialogEx::OnCancel();
}
HBRUSH CWatermarkExistDlg::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
{
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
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

BOOL CWatermarkExistDlg::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;
}
void CWatermarkExistDlg::OnPaint()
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

	
		























	float s = 16 * 0.75f;
	CString csQ;
	GetDlgItemText(IDC_ST_QUESTION, csQ);
	CRect rcQ;
	GetDlgItem(IDC_ST_QUESTION)->GetWindowRect(&rcQ);
	ScreenToClient(&rcQ);
	rf.X = rcQ.left; rf.Width = rcQ.Width();
	rf.Y = rcQ.top; rf.Height = rcQ.Height();
	CSkinMgr::DrawText(g, csQ, rf, FALSE, FALSE, FALSE, pSkinMgr->m_clrText77,
		pSkinMgr->m_csFontMain, s, FontStyleRegular, FALSE, TRUE);

	CString csNote;
	GetDlgItemText(IDC_ST_NOTE, csNote);
	s = 16 * 0.75f;
	CRect rcN;
	GetDlgItem(IDC_ST_NOTE)->GetWindowRect(&rcN);
	ScreenToClient(&rcN);

	Color clr = pSkinMgr->m_clrNoteHilightBg;
	CSkinMgr::DrawRoundRect(g, rcN, 6, 1, clr, TRUE, clr);

	int nPadding = 16;
	int w = 0, h = 0;
	CSkinMgr::MeasureText2(g, csNote, pSkinMgr->m_csFontMain, s, FontStyleRegular, rcN.Width()-2*nPadding, w, h);
	int top = rcN.top + (rcN.Height() - h) / 2;
	if (top < rcN.top) {
		top = rcN.top;
	}

	rf.X = rcN.left+nPadding; rf.Width = rcN.Width() - 2 * nPadding;
	rf.Y = top; rf.Height = h;
	
	
	CSkinMgr::DrawText(g, csNote, rf, FALSE, FALSE, FALSE, Gdiplus::Color(255, 61, 61, 61),
		pSkinMgr->m_csFontMain, s, FontStyleRegular, FALSE, TRUE);
	
	int nPos = csNote.Find(L':');
	if (nPos > 0) {
		CString csHilight = csNote.Left(nPos+1);
		rf.X = rcN.left + nPadding; rf.Width = rcN.Width() - 2 * nPadding;
		rf.Y = top; rf.Height = h;
		CSkinMgr::DrawText(g, csHilight, rf, FALSE, FALSE, FALSE, pSkinMgr->m_clrNoteTextHilight,
			pSkinMgr->m_csFontMain, s, FontStyleRegular, FALSE, TRUE);
	}
	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);

	memBmp.DeleteObject();
	memDC.DeleteDC();
}


void CWatermarkExistDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
	m_bClickCloseBtn = m_rcCloseBtn.PtInRect(point);
	CDialogEx::OnLButtonDown(nFlags, point);
}
void CWatermarkExistDlg::OnLButtonUp(UINT nFlags, CPoint point)
{
	CDialogEx::OnLButtonUp(nFlags, point);
	if (m_bClickCloseBtn && m_rcCloseBtn.PtInRect(point)) {
		SendMessage(WM_SYSCOMMAND, SC_CLOSE, 0);
		return;
	}

}
void CWatermarkExistDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	BOOL bHov = m_bHoverCloseBtn;
	m_bHoverCloseBtn = m_rcCloseBtn.PtInRect(point);
	if (bHov != m_bHoverCloseBtn) {
		InvalidateRect(&m_rcCloseBtn);
	}


	CDialogEx::OnMouseMove(nFlags, point);
}
