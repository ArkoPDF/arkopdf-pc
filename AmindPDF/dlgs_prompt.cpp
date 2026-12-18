


#include "pch.h"
#include "AmindPDF.h"
#include "dlgs_prompt.h"
#include "afxdialogex.h"
#include "Amd_Language.h"
#include "Utilities.h"

#include "dlg_widgets.h"
#include "ui_style.h"
#include "SkinMgr/SkinMgr.h"

using namespace Gdiplus;


#define CLR_SAVEPROMPTDLG_BACKGROUND		CLR_DLG_BG















































































































IMPLEMENT_DYNAMIC(CAmdEdt_OpenPDFErroDlg, CDialogEx)

CAmdEdt_OpenPDFErroDlg::CAmdEdt_OpenPDFErroDlg(CWnd* pParent )
	: CDialogEx(IDD_OPENPDF_ERRO, pParent)
{

}

CAmdEdt_OpenPDFErroDlg::~CAmdEdt_OpenPDFErroDlg()
{

}

void CAmdEdt_OpenPDFErroDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);

}


BEGIN_MESSAGE_MAP(CAmdEdt_OpenPDFErroDlg, CDialogEx)
	ON_WM_CTLCOLOR()
	
END_MESSAGE_MAP()







BOOL CAmdEdt_OpenPDFErroDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	HICON hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
	SetIcon(hIcon, TRUE);

	_SetDialogFont(this);
	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));

	return TRUE;  
				  
}

HBRUSH CAmdEdt_OpenPDFErroDlg::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
{
	CSkinMgr* pSkin = CSkinMgr::Get();
	pDC->SetTextColor(pSkin->m_clrText36.ToCOLORREF());
	pDC->SetBkColor(pSkin->m_clrDlgBg.ToCOLORREF());
	return pSkin->GetDlgBgBrush();
}















































































































































IMPLEMENT_DYNAMIC(CAmdEdt_SavePromptDlg, CDialogEx)

CAmdEdt_SavePromptDlg::CAmdEdt_SavePromptDlg(const CString& csFileTitle, CWnd* pParent )
	: CDialogEx(IDD, pParent)
{

	m_hBg = NULL;
	m_csFileName = csFileTitle;
	m_pBmpIcon = NULL;
	m_bClickCloseBtn = FALSE;
	m_bHoverCloseBtn = FALSE;
}

CAmdEdt_SavePromptDlg::~CAmdEdt_SavePromptDlg()
{

}

void CAmdEdt_SavePromptDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDOK, m_btnOK);
	DDX_Control(pDX, IDNO, m_btnNo);
	DDX_Control(pDX, IDCANCEL, m_btnCancel);
}


BEGIN_MESSAGE_MAP(CAmdEdt_SavePromptDlg, CDialogEx)
	ON_WM_CTLCOLOR()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_WM_PAINT()
	ON_WM_SIZE()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_BN_CLICKED(IDNO, &CAmdEdt_SavePromptDlg::OnBnClickedNo)
END_MESSAGE_MAP()




static void _LoadMaskBmp(const CString& csImg, int width, int height,
	IPDF_DIBitmap*& pN, IPDF_DIBitmap*& pHov, IPDF_DIBitmap*& pSel, IPDF_DIBitmap*& pSelHov) {
	IPDF_Document* pDoc = PDSDK_NewDocument();
	int n = pDoc->Open(csImg);
	if (n != 0) {
		PDSDK_ReleaseDocument(pDoc);
		return;
	}
	int nPages = pDoc->GetPageCount();
	for (int i = 0; i < nPages; i++) {
		IPDF_Page* pPage = pDoc->GetPage(i);
		pPage->ParseContent();

		IPDF_Matrix* pCTM = PDSDK_NewMatrix();
		pPage->GetDisplayMatrix(pCTM, 0, 0, width, height, 0);
		IPDF_DIBitmap* pBmp = PDSDK_NewDIBitmap(DIB_ARGB, width, height);
		pBmp->Clear(COLOR_ARGB_MAKE(0, 255, 255, 255));
		IPDF_RenderContext* pRender = PDSDK_NewRenderContext();
		pRender->Create(pPage, pCTM);
		RENDER_OPTION opt;
		opt.m_BackColor = COLOR_ARGB_MAKE(0, 255, 255, 255);
		opt.m_ForeColor = COLOR_ARGB_MAKE(0, 0, 0, 0);
		opt.m_ColorMode = PDSDK_RENDER_COLOR_NORMAL;
		opt.m_Flags = PDSDK_RENDER_CLEARTYPE;
		pRender->Render(pBmp, pCTM, &opt);
		pCTM->Release();
		pRender->Release();
		pPage->Release();

		if (i == 0) {
			pN = pBmp;
		}
		else if (i == 1) {
			if (nPages == 2) {
				pSel = pBmp;
				pHov = NULL;
			}
			else {
				pHov = pBmp;
			}

		}
		else if (i == 2) {
			pSel = pBmp;
		}
		else if (i == 3) {
			pSelHov = pBmp;
		}

	}


	pDoc->Close();
	PDSDK_ReleaseDocument(pDoc);
}
BOOL CAmdEdt_SavePromptDlg::OnInitDialog()
{
	









	theApp.EnableWindowRoundedCorners(GetSafeHwnd(), DWMWCP_ROUND_A);

	CDialogEx::OnInitDialog();
	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));
	CString csFormat = CAmdEdt_LanguageMgr::LoadStringW("AmindPDF", IDS_SAVEPROMPT_MAIN);
	CString csTip;
	csTip.Format(csFormat, m_csFileName);
	SetDlgItemText(IDC_STATIC_TIP, csTip);





	CSkinMgr::SetDlgOkCancelBtnsColor(&m_btnOK, &m_btnCancel);
	CSkinMgr::SetDlgOkCancelBtnsColor(&m_btnOK, &m_btnNo);

	CRect rcPic;
	GetDlgItem(IDC_STATIC_PIC)->GetWindowRect(&rcPic);




	m_pBmpIcon = CSkinMgr::LoadPDFPage(IDR_PDF_SAVEPROMPT_ICON, 0, rcPic.Width(), rcPic.Height());
	GetDlgItem(IDC_STATIC_PIC)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_STATIC_TIP)->ShowWindow(SW_HIDE);
	
	return TRUE;  
				  
}

void CAmdEdt_SavePromptDlg::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);
	
	
}
BOOL CAmdEdt_SavePromptDlg::DestroyWindow()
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
HBRUSH CAmdEdt_SavePromptDlg::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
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

LRESULT CAmdEdt_SavePromptDlg::DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam)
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

BOOL CAmdEdt_SavePromptDlg::PreTranslateMessage(MSG* pMsg)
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


void CAmdEdt_SavePromptDlg::OnPaint()
{
	CPaintDC dc(this); 
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CRect rcClient;
	GetClientRect(rcClient);

	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(&dc, rcClient.Width(), rcClient.Height());
	memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);
	memDC.FillSolidRect(rcClient.left, rcClient.top, rcClient.Width(), rcClient.Height(), CLR_SAVEPROMPTDLG_BACKGROUND);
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

	CRect rc;
	GetDlgItem(IDC_STATIC_TIP)->GetWindowRect(&rc);
	ScreenToClient(&rc);
	CString cs;
	GetDlgItemText(IDC_STATIC_TIP, cs);
	CSkinMgr::FilleRect(g, rc, pSkinMgr->m_clrDlgBg);
	RectF rf; rf.X = rc.left; rf.Width = rc.Width(); rf.Y = rc.top; rf.Height = rc.Height();
	CSkinMgr::DrawText(g, cs, rf, TRUE, FALSE, TRUE,
		pSkinMgr->m_clrText91, pSkinMgr->m_csFontMain, 14 * 0.75f, FontStyleBold);

	
	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);

	memBmp.DeleteObject();
	memDC.DeleteDC();
}


void CAmdEdt_SavePromptDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
	m_bClickCloseBtn = m_rcCloseBtn.PtInRect(point);
	CDialogEx::OnLButtonDown(nFlags, point);
}
void CAmdEdt_SavePromptDlg::OnLButtonUp(UINT nFlags, CPoint point)
{
	CDialogEx::OnLButtonUp(nFlags, point);
	if (m_bClickCloseBtn && m_rcCloseBtn.PtInRect(point)) {
		SendMessage(WM_SYSCOMMAND, SC_CLOSE, 0);
		return;
	}
	
}
void CAmdEdt_SavePromptDlg::OnMouseMove(UINT nFlags, CPoint point)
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


void CAmdEdt_SavePromptDlg::OnBnClickedNo()
{
	EndDialog(IDNO);
}








IMPLEMENT_DYNAMIC(CAmdEdt_PromptDlg, CDialogEx)

CAmdEdt_PromptDlg::CAmdEdt_PromptDlg(const CString& csTitle, const CString& csPrompt, CWnd* pParent )
	: CDialogEx(IDD, pParent)
{
	
	m_hBg = NULL;
	m_pBmpIcon = NULL;
	m_bClickCloseBtn = FALSE;
	m_bHoverCloseBtn = FALSE;
	m_nTitleHeight = 42;
	m_nFrameWidth = 4;
	m_bNCHovering = FALSE;
	m_bNCTracking = FALSE;
	m_bNcLBtnDown = FALSE;
	m_csTitle = csTitle;
	m_csPrompt = csPrompt;
}

CAmdEdt_PromptDlg::~CAmdEdt_PromptDlg()
{

}

void CAmdEdt_PromptDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDOK, m_btnOK);
	
	DDX_Control(pDX, IDCANCEL, m_btnCancel);
}


BEGIN_MESSAGE_MAP(CAmdEdt_PromptDlg, CDialogEx)
	ON_WM_DESTROY()
	ON_WM_CTLCOLOR()
	ON_WM_PAINT()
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




BOOL CAmdEdt_PromptDlg::OnInitDialog()
{
	









	theApp.EnableWindowRoundedCorners(GetSafeHwnd(), DWMWCP_ROUND_A);

	CDialogEx::OnInitDialog();
	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));


	CSkinMgr::SetDlgOkCancelBtnsColor(&m_btnOK, &m_btnCancel);

	CRect rcPic;
	GetDlgItem(IDC_STATIC_ICON)->GetWindowRect(&rcPic);
	m_pBmpIcon = CSkinMgr::LoadPDFPage(IDR_PDF_PROMPT_ICON, 0, rcPic.Width(), rcPic.Height());
	GetDlgItem(IDC_STATIC_ICON)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_STATIC_MSG)->ShowWindow(SW_HIDE);

	return TRUE;  
				  
}


HBRUSH CAmdEdt_PromptDlg::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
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







































































void CAmdEdt_PromptDlg::OnPaint()
{
	CPaintDC dc(this); 
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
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
	
	CSkinMgr::FilleRect(g, rcClient, pSkinMgr->m_clrDlgBg);

	
	if (m_pBmpIcon) {
		IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
		if (pWinDC) {
			pWinDC->Attach(memDC.GetSafeHdc());
			CRect rcPic;
			GetDlgItem(IDC_STATIC_ICON)->GetWindowRect(&rcPic);
			ScreenToClient(&rcPic);
			int left = rcPic.left + (rcPic.Width() - m_pBmpIcon->GetWidth()) / 2;
			int top = rcPic.top + (rcPic.Height() - m_pBmpIcon->GetHeight()) / 2;
			pWinDC->SetDIBits(m_pBmpIcon, left, top);
			pWinDC->Release();
		}
	}
	
	
	{
		int y = rcClient.top;
		CSkinMgr::DrawLine(g, pSkinMgr->m_clrDlgTitleSep, 2, rcClient.left, y, rcClient.right, y);
	}
	CRect rc;
	GetDlgItem(IDC_STATIC_MSG)->GetWindowRect(&rc);
	ScreenToClient(&rc);
	CSkinMgr::FilleRect(g, rc, pSkinMgr->m_clrDlgBg);
	
	int nLineSpace = 8;
	CStringArray arr;
	_SplitStringByCRLF(m_csPrompt, arr);
	int top = rc.top;
	for (int i = 0; i < arr.GetSize(); i++) {
		CString cs = arr[i];
		int w = 0, h = 0;
		CSkinMgr::MeasureText2(g, cs, pSkinMgr->m_csFontMain, 12 * 0.75f, FontStyleRegular, rc.Width(), w, h);
		RectF rf; rf.X = rc.left; rf.Width = rc.Width(); rf.Y = top; rf.Height = h;
		CSkinMgr::DrawText(g, cs, rf, FALSE, FALSE, FALSE,
			pSkinMgr->m_clrText91, pSkinMgr->m_csFontMain,
			12 * 0.75f, FontStyleRegular, FALSE, TRUE);
		top += (h + nLineSpace);
	}

	
	

	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);

	memBmp.DeleteObject();
	memDC.DeleteDC();
}

void CAmdEdt_PromptDlg::OnDestroy()
{
	CDialogEx::OnDestroy();
	if (m_pBmpIcon) {
		m_pBmpIcon->Release();
		m_pBmpIcon = NULL;
	}
	if (m_hBg) {
		::DeleteObject(m_hBg);
	}
}



void CAmdEdt_PromptDlg::OnNcPaint()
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
	CSkinMgr* pSkinMgr = CSkinMgr::Get();

	RectF destRect;
	SolidBrush br_bg(CSkinMgr::Get()->m_clrDlgTitleBarBg);

	destRect.X = 0;
	destRect.Y = 0;
	destRect.Width = rcWindow.Width();
	destRect.Height = rcWindow.Height();
	graphics.FillRectangle(&br_bg, destRect);
	
	
	
		
	{
		CString csTitle = m_csTitle;
		if (csTitle.IsEmpty()) {
			GetWindowText(csTitle);
		}
		
		CRect rcText(rcWindow.left + 32, rcWindow.top + m_nFrameWidth, rcWindow.right, rcWindow.top + m_nFrameWidth + m_nTitleHeight);

		RectF rf; rf.X = rcText.left; rf.Width = rcText.Width();
		rf.Y = rcText.top; rf.Height = rcText.Height();
		CSkinMgr::DrawText(graphics, csTitle, rf, FALSE, TRUE, TRUE, pSkinMgr->m_clrText36,
			pSkinMgr->m_csFontMain, 14 * 0.75f, FontStyleBold);
	}
	
	{
		CSkinMgr::DrawRoundRect(graphics, rcWindow, 6, 1, CSkinMgr::Get()->m_clrDlgBlockBorder.ToCOLORREF(), FALSE, 0);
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

void CAmdEdt_PromptDlg::OnNcCalcSize(BOOL bCalcValidRects, NCCALCSIZE_PARAMS* lpncsp)
{
	

	if (bCalcValidRects) {

		CRect& rc = (CRect&)lpncsp->rgrc[0];
		rc.top += m_nTitleHeight;
		
		
		
		rc.left += m_nFrameWidth;
		rc.bottom -= m_nFrameWidth;
		rc.right -= m_nFrameWidth;
	}
}
LRESULT CAmdEdt_PromptDlg::OnNcHitTest(CPoint point)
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



BOOL CAmdEdt_PromptDlg::OnNcActivate(BOOL bActive)
{
	OnNcPaint();
	return TRUE;
}

void CAmdEdt_PromptDlg::OnNcLButtonDblClk(UINT nHitTest, CPoint point)
{

}

void CAmdEdt_PromptDlg::OnNcLButtonDown(UINT nHitTest, CPoint point)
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

void CAmdEdt_PromptDlg::OnNcLButtonUp(UINT nHitTest, CPoint point)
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
void CAmdEdt_PromptDlg::OnNcRButtonDown(UINT nHitTest, CPoint point)
{
	CRect rtButton;
	CRect rcWindow;
	GetWindowRect(&rcWindow);
	CPoint pt = point;
	pt.x -= rcWindow.left;
	pt.y -= rcWindow.top;

	CDialogEx::OnNcRButtonDown(nHitTest, point);
}
void CAmdEdt_PromptDlg::OnNcRButtonUp(UINT nHitTest, CPoint point)
{
	CDialogEx::OnNcRButtonUp(nHitTest, point);
}
void CAmdEdt_PromptDlg::OnNcMouseMove(UINT nHitTest, CPoint point)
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

void CAmdEdt_PromptDlg::OnNcMouseHover(UINT nFlags, CPoint point)
{
	m_bNCHovering = TRUE;
}

void CAmdEdt_PromptDlg::OnNcMouseLeave()
{
	m_bNCTracking = FALSE;
	m_bNCHovering = FALSE;
	m_bNcLBtnDown = FALSE;

	m_bHoverCloseBtn = FALSE;
	OnNcPaint();
}


BOOL CAmdEdt_PromptDlg::OnNcCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (!CDialogEx::OnNcCreate(lpCreateStruct))
		return FALSE;
	InitTitleBar();

	return TRUE;
}
void CAmdEdt_PromptDlg::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);


	if (nType == SIZE_MAXIMIZED ||
		nType == SIZE_RESTORED) {
		OnNcPaint();
	}
}
void CAmdEdt_PromptDlg::InitTitleBar()
{
	m_nTitleHeight = 50;
	m_nFrameWidth = ::GetSystemMetrics(SM_CXFRAME);
	m_bNCHovering = FALSE;
	m_bNCTracking = FALSE;
	m_bNcLBtnDown = FALSE;
	
}
LRESULT CAmdEdt_PromptDlg::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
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