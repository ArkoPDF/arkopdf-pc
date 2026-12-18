


#include "pch.h"
#include "AmindPDF.h"
#include "PDF2ImgDlg.h"
#include "afxdialogex.h"
#include "Amd_Language.h"
#include "Utilities.h"
#include "SkinMgr/SkinMgr.h"
#include "dlgs_prompt.h"




IMPLEMENT_DYNAMIC(CPDF2ImgDlg, CDialogEx)

CPDF2ImgDlg::CPDF2ImgDlg(CWnd* pParent )
	: CDialogEx(IDD_PDF2IMGS, pParent)
{
	m_pThread = NULL;
	m_bCanceled = FALSE;

	m_hBg = NULL;
	
	m_bClickCloseBtn = FALSE;
	m_bHoverCloseBtn = FALSE;
	m_nTitleHeight = 42;
	m_nFrameWidth = 4;
	m_bNCHovering = FALSE;
	m_bNCTracking = FALSE;
	m_bNcLBtnDown = FALSE;
}

CPDF2ImgDlg::~CPDF2ImgDlg()
{
}

void CPDF2ImgDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_PROGRESS1, m_Progress);

}


BEGIN_MESSAGE_MAP(CPDF2ImgDlg, CDialogEx)
	ON_MESSAGE(MSG_COVERTIMG_FINISH, OnMsgConvertFinish)
	ON_BN_CLICKED(IDCANCEL, &CPDF2ImgDlg::OnBnClickedCancel)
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


HBRUSH CPDF2ImgDlg::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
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
void CPDF2ImgDlg::OnPaint()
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
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality); 

	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CSkinMgr::FilleRect(g, rcClient, pSkinMgr->m_clrDlgBg);
	
	{
		int y = rcClient.top;
		CSkinMgr::DrawLine(g, pSkinMgr->m_clrDlgTitleSep, 2, rcClient.left, y, rcClient.right, y);
	}
	UINT uStcs[] = { IDC_STATIC_PROGNUM };
	for (int i = 0; i < sizeof(uStcs) / sizeof(UINT); i++) {
		CRect rc;
		GetDlgItem(uStcs[i])->GetWindowRect(&rc);
		ScreenToClient(&rc);
		CString cs;
		GetDlgItemText(uStcs[i], cs);
		CSkinMgr::FilleRect(g, rc, pSkinMgr->m_clrDlgBg);
		RectF rf; rf.X = rc.left; rf.Width = rc.Width(); rf.Y = rc.top; rf.Height = rc.Height();
		CSkinMgr::DrawText(g, cs, rf, FALSE, TRUE, TRUE,
			pSkinMgr->m_clrText91, pSkinMgr->m_csFontMain,
			12 * 0.75f, FontStyleRegular, IDC_STATIC_PROGNUM == uStcs[i]);

	}
	














	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	if (pOldBmp) {
		memDC.SelectObject(pOldBmp);
	}
	memBmp.DeleteObject();
	memDC.DeleteDC();
}

LRESULT CPDF2ImgDlg::OnMsgConvertFinish(WPARAM wParam, LPARAM lParam)
{
	m_pThread = NULL;
	EndDialog(IDOK);

	
	
	
	

	CString csTitle;
	CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_CONVER_OPENFOLDER);
	CAmdEdt_PromptDlg dlg(csTitle, cs, NULL);
	if (IDOK == dlg.DoModal()) {
		if (!m_csDestFolder.IsEmpty()) {
			ShellExecute(0, L"open", L"Explorer.exe", m_csDestFolder, 0, SW_SHOW);
		}
	}
	
	return 0L;
}
static HBITMAP _GetHBmp(IPDF_DIBitmap* pBmp, HDC hDC) {
	BITMAPINFOHEADER bmh;
	memset(&bmh, 0, sizeof(BITMAPINFOHEADER));
	bmh.biSize = sizeof(BITMAPINFOHEADER);
	bmh.biBitCount = pBmp->GetBpp();
	bmh.biCompression = BI_RGB;
	bmh.biHeight = -(int)pBmp->GetHeight();
	bmh.biPlanes = 1;
	bmh.biWidth = pBmp->GetWidth();

	BITMAPINFO bmi;
	bmi.bmiHeader = bmh;

	HBITMAP hBitmap = CreateDIBitmap(hDC, (BITMAPINFOHEADER*)&bmh, CBM_INIT,
		pBmp->GetPixels(), (BITMAPINFO*)&bmi, 0);
	return hBitmap;
}
void CPDF2ImgDlg::DoConvert()
{
	int nPos = m_csPDF.ReverseFind(L'.');
	int nPos2 = m_csPDF.ReverseFind(L'\\');
	if (nPos2 > 0 && nPos > nPos2) {
		CString csTitle = m_csPDF.Mid(nPos2 + 1, nPos - nPos2 - 1);
		CString csDestFolder = m_csDestFolder;
		int nLen = csDestFolder.GetLength();
		if (csDestFolder[nLen - 1] != L'\\') {
			csDestFolder += L"\\";
		}
		csDestFolder += csTitle;
		m_csDestFolder = csDestFolder;
		if (!PathIsDirectory(m_csDestFolder)) {
			CreateDirectory(m_csDestFolder, 0);
		}
		
		csDestFolder += L"\\";

		CString csExt = L"";
		GUID guid_type = GUID_NULL;
		switch (m_nDestType)
		{
		case 0:
			csExt = L".bmp";
			
			break;
		case 1:
			csExt = L".jpg";
			
			break;
		case 2:
			csExt = L".png";
			
			break;
		case 3:
			csExt = L".tiff";
			
			break;
		case 4:
			csExt = L".gif";
			
			break;
		default:
			break;
		}
		CString csTipFormat = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_TIP_PDF2IMG_CURPAGE);
		IPDF_Document* pPDDoc = PDSDK_NewDocument();
		if (pPDDoc) {
			if (!m_csPwd.IsEmpty()) {
				pPDDoc->InputPassword(m_csPwd);
			}
			
			CDC* pDC = GetWindowDC();
			int logx = 96.f;
			int logy = 96.f;

			int ret = pPDDoc->Open(m_csPDF, 0);
			if (ret == PDF_OPEN_ERROR_SUCCESS) {
				int nPages = pPDDoc->GetPageCount();
				m_Progress.SetRange(0, nPages);
				for (int i = 0; i < nPages; i++) {
					if (m_bCanceled) {
						pPDDoc->Close();
						PDSDK_ReleaseDocument(pPDDoc);
						return;
					}
					m_Progress.SetPos(i + 1);
					
					IPDF_Page* pPage = pPDDoc->GetPage(i);
					if (pPage) {
						pPage->ParseContent();
						int width = pPage->GetWidth() / 72.0f * logx + 0.5f;
						int height = pPage->GetHeight() / 72.f * logy + 0.5f;

						IPDF_Matrix* pCTM = PDSDK_NewMatrix();
						pPage->GetDisplayMatrix(pCTM, 0, 0, width, height, 0);
						IPDF_DIBitmap* pBmp = PDSDK_NewDIBitmap(DIB_RGB, width, height);
						pBmp->Clear(COLOR_MAKERGB(255, 255, 255));
						IPDF_RenderContext* pRender = PDSDK_NewRenderContext();
						pRender->Create(pPage, pCTM);
						RENDER_OPTION opt;
						opt.m_BackColor = COLOR_MAKERGB(255, 255, 255);
						opt.m_ForeColor = COLOR_MAKERGB(0, 0, 0);
						opt.m_ColorMode = PDSDK_RENDER_COLOR_NORMAL;
						opt.m_Flags = PDSDK_RENDER_CLEARTYPE;
						pRender->Render(pBmp, pCTM, &opt);
						

						pCTM->Release();
						pRender->Release();
						pPage->Release();

						if (m_bCanceled) {
							pPDDoc->Close();
							PDSDK_ReleaseDocument(pPDDoc);
							pBmp->Release();
							return;
						}

						
					
					
					

						CString csProg;
						int n = ((float)m_Progress.GetPos()/(float)nPages)*100.f;
						csProg.Format(L"%d%%", n);
						SetDlgItemText(IDC_STATIC_PROGNUM, csProg);
						CRect rcProg;
						GetDlgItem(IDC_STATIC_PROGNUM)->GetWindowRect(&rcProg);
						ScreenToClient(&rcProg);
						InvalidateRect(rcProg);

						CString cs;
						cs.Format(L"_Page%d", i + 1);
						cs += csExt;
						CString csFile = csTitle + cs;
						
						HBITMAP hBmp = _GetHBmp(pBmp, pDC->GetSafeHdc());
						if (hBmp) {
							CString csDestFile = csDestFolder + csFile;
							
							
							CImage img;
							img.Attach(hBmp);
							img.Save(csDestFile);
							DeleteObject(hBmp);
						}
						pBmp->Release();
					}
					
					if (m_bCanceled) {
						pPDDoc->Close();
						PDSDK_ReleaseDocument(pPDDoc);
						return;
					}
				}

				pPDDoc->Close();
			}
			PDSDK_ReleaseDocument(pPDDoc);
			ReleaseDC(pDC);
		}
	}
	
	PostMessage(MSG_COVERTIMG_FINISH);

}
static UINT _StartPDF2ImgProc(LPVOID param) {
	CPDF2ImgDlg* pDlg = (CPDF2ImgDlg*)param;
	pDlg->DoConvert();
	return 0L;
}




BOOL CPDF2ImgDlg::OnInitDialog()
{
	theApp.EnableWindowRoundedCorners(GetSafeHwnd(), DWMWCP_ROUND_A);

	CDialogEx::OnInitDialog();
	

	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));
	GetDlgItem(IDC_STATIC_PROGNUM)->ShowWindow(SW_HIDE);

	m_pThread = ::AfxBeginThread(_StartPDF2ImgProc, this);
	return TRUE;  
				  
}


void CPDF2ImgDlg::OnBnClickedCancel()
{
	
	m_bCanceled = TRUE;
	if (m_pThread) {
		WaitForSingleObject(m_pThread->m_hThread, INFINITE);   
		TerminateThread(m_pThread->m_hThread, 0);
		m_pThread = NULL;
	}
	CDialogEx::OnCancel();
	
}


void CPDF2ImgDlg::OnDestroy()
{
	CDialogEx::OnDestroy();

	m_bCanceled = TRUE;
	if (m_pThread) {
		WaitForSingleObject(m_pThread->m_hThread, INFINITE);   
		TerminateThread(m_pThread->m_hThread, 0);
		m_pThread = NULL;
	}
	if (m_hBg) {
		::DeleteObject(m_hBg);
		m_hBg = NULL;
	}
}


void CPDF2ImgDlg::OnNcPaint()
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
		CString csTitle;
		GetWindowText(csTitle);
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

void CPDF2ImgDlg::OnNcCalcSize(BOOL bCalcValidRects, NCCALCSIZE_PARAMS* lpncsp)
{
	

	if (bCalcValidRects) {

		CRect& rc = (CRect&)lpncsp->rgrc[0];
		rc.top += m_nTitleHeight;
		
		
		
		rc.left += m_nFrameWidth;
		rc.bottom -= m_nFrameWidth;
		rc.right -= m_nFrameWidth;
	}

}
LRESULT CPDF2ImgDlg::OnNcHitTest(CPoint point)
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



BOOL CPDF2ImgDlg::OnNcActivate(BOOL bActive)
{
	OnNcPaint();
	return TRUE;
}

void CPDF2ImgDlg::OnNcLButtonDblClk(UINT nHitTest, CPoint point)
{

}

void CPDF2ImgDlg::OnNcLButtonDown(UINT nHitTest, CPoint point)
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

void CPDF2ImgDlg::OnNcLButtonUp(UINT nHitTest, CPoint point)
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
void CPDF2ImgDlg::OnNcRButtonDown(UINT nHitTest, CPoint point)
{
	CRect rtButton;
	CRect rcWindow;
	GetWindowRect(&rcWindow);
	CPoint pt = point;
	pt.x -= rcWindow.left;
	pt.y -= rcWindow.top;

	CDialogEx::OnNcRButtonDown(nHitTest, point);
}
void CPDF2ImgDlg::OnNcRButtonUp(UINT nHitTest, CPoint point)
{
	CDialogEx::OnNcRButtonUp(nHitTest, point);
}
void CPDF2ImgDlg::OnNcMouseMove(UINT nHitTest, CPoint point)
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

void CPDF2ImgDlg::OnNcMouseHover(UINT nFlags, CPoint point)
{
	m_bNCHovering = TRUE;
}

void CPDF2ImgDlg::OnNcMouseLeave()
{
	m_bNCTracking = FALSE;
	m_bNCHovering = FALSE;
	m_bNcLBtnDown = FALSE;

	m_bHoverCloseBtn = FALSE;
	OnNcPaint();
}


BOOL CPDF2ImgDlg::OnNcCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (!CDialogEx::OnNcCreate(lpCreateStruct))
		return FALSE;
	InitTitleBar();

	return TRUE;
}
void CPDF2ImgDlg::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);


	if (nType == SIZE_MAXIMIZED ||
		nType == SIZE_RESTORED) {
		OnNcPaint();
	}
}
void CPDF2ImgDlg::InitTitleBar()
{
	m_nTitleHeight = 50;
	m_nFrameWidth = ::GetSystemMetrics(SM_CXFRAME);
	m_bNCHovering = FALSE;
	m_bNCTracking = FALSE;
	m_bNcLBtnDown = FALSE;
	
}
LRESULT CPDF2ImgDlg::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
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
