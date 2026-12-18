#include "pch.h"
#include "dlg_crossreading.h"
#include "AmindPDFDoc.h"
#include "dlg_widgets.h"
#include "AmindPDF.h"
#include "ui_style.h"
#include "Amd_Language.h"

#include "PasswordProtectionDlg.h"
#include "FileMgr/FileDateMgr.h"
#include "SkinMgr/SkinMgr.h"

CSelectCrossingFile::CSelectCrossingFile(CWnd* pParent) :CDialogEx(IDD, pParent) 
{
	m_hBg = NULL;

	

	m_bInCloseBtn = FALSE;
	m_bInLeftView = FALSE;
	m_bInRightView = FALSE;
	m_pBrowsBmp = NULL;
	m_pSwapBmp = NULL;
	m_pBrowsBmpHov = NULL;
	m_pSwapBmpHov = NULL;
	m_pLeftPageBmp = NULL;
	m_pRightPageBmp = NULL;
	m_bInLeftSwapBtn = FALSE;
	m_bInRightSwapBtn = FALSE;
	m_bInLeftBrowsBtn = FALSE;
	m_bInRightBrowsBtn = FALSE;
}
CSelectCrossingFile::~CSelectCrossingFile()
{

}

BEGIN_MESSAGE_MAP(CSelectCrossingFile, CDialogEx)
	ON_WM_CREATE()
	ON_WM_DESTROY()
	
	ON_WM_PAINT()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_WM_CTLCOLOR()
	ON_WM_ERASEBKGND()
END_MESSAGE_MAP()

void CSelectCrossingFile::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);

	DDX_Control(pDX, IDOK, m_btnOK);
	DDX_Control(pDX, IDCANCEL, m_btnCancel);
}

LRESULT CSelectCrossingFile::DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam)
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

BOOL CSelectCrossingFile::PreTranslateMessage(MSG* pMsg)
{
	if (pMsg->message == WM_LBUTTONDOWN) {
		CPoint pt;
		GetCursorPos(&pt);
		CPoint ptClient = pt;
		ScreenToClient(&ptClient);
		CRect rcClose;
		GetDlgItem(IDC_STATIC_CLOSE)->GetWindowRect(&rcClose);
		ScreenToClient(&rcClose);

		CRect rcTitle;
		GetDlgItem(IDC_STATIC_TITLE)->GetWindowRect(&rcTitle);
		ScreenToClient(&rcTitle);

		if (rcTitle.PtInRect(ptClient) && !rcClose.PtInRect(ptClient)) {
			PostMessage(WM_NCLBUTTONDOWN, HTCAPTION, MAKELPARAM(pt.x, pt.y));
		}

	}

	if (WM_SYSKEYDOWN == pMsg->message && pMsg->wParam == VK_MENU) {
		return TRUE;
	}
	return CDialogEx::PreTranslateMessage(pMsg);
}
static IPDF_DIBitmap* _GetPageThumb(CString csFile, CStringA csPwd, int w, int h) {
	IPDF_Document* pDoc = PDSDK_NewDocument();
	
	int n = pDoc->Open(csFile);
	if (n != 0) {
		if (n == PDF_OPEN_ERROR_PASSWORD) {
			if (!csPwd.IsEmpty()) {
				pDoc->InputPassword(csPwd);
				n = pDoc->Open(csFile);
			}
		}
		if (n != 0) {
			PDSDK_ReleaseDocument(pDoc);
			return NULL;
		}
		
	}

	IPDF_Page* pPage = pDoc->GetPage(0);
	pPage->ParseContent();

	IPDF_Matrix* pCTM = PDSDK_NewMatrix();
	pPage->GetDisplayMatrix(pCTM, 0, 0, w, h, 0);
	IPDF_DIBitmap* pBmp = PDSDK_NewDIBitmap(DIB_ARGB, w, h);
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
	
	pDoc->Close();
	PDSDK_ReleaseDocument(pDoc);
	return pBmp;
}
static CString _GetFileTitle(CString csPath) {
	CString cs;
	int nPos = csPath.ReverseFind(L'.');
	int nPos2 = csPath.ReverseFind(L'\\');
	if (nPos > 0 && nPos2 > 0) {
		cs = csPath.Mid(nPos2 + 1, nPos - nPos2 - 1);
	}
	return cs;
}
BOOL CSelectCrossingFile::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	theApp.EnableWindowRoundedCorners(GetSafeHwnd(), DWMWCP_ROUND_A);

	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));
	







	

	CSkinMgr::SetDlgOkCancelBtnsColor(&m_btnOK, &m_btnCancel);
	m_btnOK.EnableWindow(FALSE);
	GetDlgItem(IDC_STATIC_LEFTVIEW)->GetWindowRect(&m_rcLeftView);
	ScreenToClient(&m_rcLeftView);
	GetDlgItem(IDC_STATIC_RIGHTVIEW)->GetWindowRect(&m_rcRightView);
	ScreenToClient(&m_rcRightView);

	


	
	UINT uIDs[8] = { IDC_STATIC_TITLE,IDC_STATIC_CLOSE, IDC_STATIC_LEFTSIDE, IDC_STATIC_RIGHTSIDE,
	IDC_STATIC_LEFTVIEW, IDC_STATIC_LEFTPAGE, IDC_STATIC_RIGHTVIEW,IDC_STATIC_RIGHTPAGE };
	int n = sizeof(uIDs) / sizeof(UINT);
	for (int i = 0; i < n; i++) {
		GetDlgItem(uIDs[i])->ShowWindow(SW_HIDE);
	}
	if (m_csLeftFile.IsEmpty()) {
		m_csLeftFile = theApp.GetCurDoc()->GetPath();
		m_csLeftPwd = ((CAmindPDFDoc*)theApp.GetCurDoc())->GetPassword();
		m_csLeftFileTitle = _GetFileTitle(m_csLeftFile);

		
		int w = m_rcLeftView.Width() * 0.8f + 0.5f;
		int h = m_rcLeftView.Height() * 0.8f + 0.5f;
		m_pLeftPageBmp = _GetPageThumb(m_csLeftFile, m_csLeftPwd, w, h);
	}
	
	m_csRightFile = L"";
	m_pRightPageBmp = NULL;
	m_csRightFileTitle = L"";

	
	
	IPDF_DIBitmap** pIcons[] = { &m_pBrowsBmp, &m_pBrowsBmpHov, &m_pSwapBmp, &m_pSwapBmpHov };
	int ws[] = { 68, 68, 16,16 };
	int hs[] = { 68, 68, 16,16 };
	CTypedPtrArray<CPtrArray, IPDF_DIBitmap*> ls;
	CSkinMgr::Get()->LoadPDFPages(ls, IDR_PDF_CROSSREADING_ICONS, 0, 3, ws, 4, hs, 4);
	for (int i = 0; i < sizeof(pIcons) / sizeof(IPDF_DIBitmap**); i++) {
		*pIcons[i] = ls[i];
	}

	UpdateData(FALSE);

	return TRUE;
}

BOOL CSelectCrossingFile::DestroyWindow()
{
	if (m_hBg) {
		::DeleteObject(m_hBg);
	}
	
	if (m_pBrowsBmp) {
		m_pBrowsBmp->Release();
	}
	if (m_pSwapBmp) {
		m_pSwapBmp->Release();
	}
	if (m_pBrowsBmpHov) {
		m_pBrowsBmpHov->Release();
	}
	if (m_pSwapBmpHov) {
		m_pSwapBmpHov->Release();
	}
	if (m_pLeftPageBmp) {
		m_pLeftPageBmp->Release();
	}
	if (m_pRightPageBmp) {
		m_pRightPageBmp->Release();
	}
	return CDialogEx::DestroyWindow();
}

HBRUSH CSelectCrossingFile::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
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

static void _DrawStatic(CSelectCrossingFile* pWnd, UINT uID, Gdiplus::Graphics& g, float font_size, Color clrText, BOOL bBold)
{
	CRect rcStc;
	pWnd->GetDlgItem(uID)->GetWindowRect(&rcStc);
	pWnd->ScreenToClient(&rcStc);
	CString csTitle;
	pWnd->GetDlgItemText(uID, csTitle);
	
	RectF rf; rf.X = rcStc.left; rf.Width = rcStc.Width(); rf.Y = rcStc.top; rf.Height = rcStc.Height();
	CSkinMgr::DrawText(g, csTitle, rf, FALSE, TRUE, TRUE,
		clrText, CSkinMgr::Get()->m_csFontMain, font_size, bBold ? FontStyleBold : FontStyleRegular);
}

static void _DrawView(Gdiplus::Graphics& g, IPDF_WindowsDevice* pWinDC,
	const CRect& rcView, BOOL bInView, const CRect& rcPage, IPDF_DIBitmap* pPageBmp,
	CRect& rcBtn, BOOL bInBtn, CString csBtnTitle, IPDF_DIBitmap* pBrowseIcon,
	CString csFileTitle, IPDF_DIBitmap* pSwapIcon, CRect& rcSwapBtn, BOOL bInSwapBtn) {
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	
	Color clrBorder = bInView ? pSkinMgr->m_clrCrossReadingDlgPageViewBorderHov : pSkinMgr->m_clrCrossReadingDlgPageViewBorder;
	Color clrBg = bInView ? pSkinMgr->m_clrCrossReadingDlgPageViewBgHov : pSkinMgr->m_clrCrossReadingDlgPageViewBg;
	Color clrPageBg = pPageBmp ? pSkinMgr->m_clrWhiter : pSkinMgr->m_clrCrossReadingDlgPageBg;
	CSkinMgr::DrawRoundRect(g, rcView, 12, 1, clrBorder, TRUE, clrBg);
	CSkinMgr::DrawRoundRect(g, rcPage, 12, 1, clrPageBg, TRUE, clrPageBg);
	
	if (pPageBmp) {
		int left = rcPage.left + (rcPage.Width() - pPageBmp->GetWidth()) / 2;
		int top = rcPage.top + (rcPage.Height() - pPageBmp->GetHeight()) / 2;
		pWinDC->SetDIBits(pPageBmp, left, top);
	}
	else {
		int nBmpW = 0;
		int nBmpH = 0;
		int wT = 0, hT = 0;
		int nSpace = 0;
		CSkinMgr::MeasureText(g, csBtnTitle, pSkinMgr->m_csFontMain, 12*0.75f,
			FontStyleRegular, wT, hT);
		int left = rcPage.left;
		int top = rcPage.top;
		if (pBrowseIcon) {
			int nSpace = 8;
			nBmpW = pBrowseIcon->GetWidth();
			nBmpH = pBrowseIcon->GetHeight();
			int w = max(wT, nBmpW);
			left = rcPage.left + (rcPage.Width() - w) / 2;
			int h = nBmpH + nSpace + hT;
			top = rcPage.top + (rcPage.Height() - h) / 2;
			CRect rcBrows(left, top, left + nBmpW, top + nBmpH);
			
			rcBtn = rcBrows;
			if (bInBtn) {
				CSkinMgr::DrawRoundRect(g, rcBtn, 6, 1,
					pSkinMgr->m_clrCrossReadingDlgBtnHov, TRUE, pSkinMgr->m_clrCrossReadingDlgBtnHov);
			}
			int l = rcPage.left + (rcPage.Width() - nBmpW) / 2;
			pWinDC->SetDIBits(pBrowseIcon, l, top);
			top += nBmpH + nSpace;
		}
		else {
			top = rcPage.top + (rcPage.Height() - hT) / 2;
		}
		RectF rf; rf.X = rcPage.left; rf.Width = rcPage.Width(); rf.Y = top; rf.Height = hT;
		CSkinMgr::DrawText(g, csBtnTitle, rf, TRUE, TRUE, TRUE,
			pSkinMgr->m_clrText129, pSkinMgr->m_csFontMain, 12*0.75f, FontStyleRegular);
	}

	
	if (!csFileTitle.IsEmpty()) {
		
		CRect rcFile = rcView;
		rcFile.top = rcPage.bottom + 1;
		if (pSwapIcon) {
			rcFile.right -= pSwapIcon->GetWidth();
			rcFile.right -= 4;
			int left = rcPage.right - pSwapIcon->GetWidth();
			int top = rcFile.top + (rcFile.Height() - pSwapIcon->GetHeight()) / 2;
			rcSwapBtn = CRect(left, top, left + pSwapIcon->GetWidth(), top + pSwapIcon->GetHeight());
			rcSwapBtn.InflateRect(2, 2);
			if (bInSwapBtn) {
				CSkinMgr::DrawRoundRect(g, rcSwapBtn, 6, 1,
					pSkinMgr->m_clrCrossReadingDlgBtnHov, TRUE, pSkinMgr->m_clrCrossReadingDlgBtnHov);
			}
			pWinDC->SetDIBits(pSwapIcon, left, top);
		}
		RectF rf; rf.X = rcFile.left; rf.Width = rcFile.Width(); rf.Y = rcFile.top; rf.Height = rcFile.Height();
		CSkinMgr::DrawText(g, csFileTitle, rf, TRUE, TRUE, TRUE,
			pSkinMgr->m_clrText129, pSkinMgr->m_csFontMain, 12 * 0.75f, FontStyleRegular);
	}
	
}

void CSelectCrossingFile::OnPaint()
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
	memDC.FillSolidRect(rcClient.left, rcClient.top, rcClient.Width(), rcClient.Height(), CSkinMgr::Get()->m_clrDlgBg.ToCOLORREF());
	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CSkinMgr::FilleRect(g, rcClient, pSkinMgr->m_clrDlgBg);
	
	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	pWinDC->Attach(memDC.GetSafeHdc());

	
	
	_DrawStatic(this, IDC_STATIC_TITLE, g, 16*0.75f, pSkinMgr->m_clrText61, TRUE);
	CRect rcSep1;
	GetDlgItem(IDC_STATIC_TITLE)->GetWindowRect(&rcSep1);
	ScreenToClient(&rcSep1);
	int bottom = rcSep1.bottom + 1;
	CSkinMgr::DrawLine(g, pSkinMgr->m_clrDlgTitleSep, 1, rcClient.left, bottom, rcClient.right, bottom);
	
	{
		
		int left = m_rcLeftView.right + (m_rcRightView.left - m_rcLeftView.right) / 2;
		memDC.MoveTo(left, m_rcLeftView.top);
		memDC.LineTo(left, m_rcLeftView.bottom);

		Pen pen(Color(255, 255, 255, 255), 1.0f);
		pen.SetDashStyle(DashStyleDash);

		
		g.DrawLine(&pen, left, m_rcLeftView.top, left, m_rcLeftView.bottom);

		
		






	
	}
	
	{

		int nMargin = 20;
		int nBtnSize = 28;
		CRect rcClose;
		GetDlgItem(IDC_STATIC_CLOSE)->GetWindowRect(&rcClose);
		ScreenToClient(&rcClose);
		rcClose.left = rcClose.right - nBtnSize;
		rcClose.bottom = rcClose.top + nBtnSize;
		m_rcCloseBtn = rcClose;

		COLORREF clrbg = m_bInCloseBtn ? RGB(255, 98, 98) : CSkinMgr::Get()->m_clrDlgBg.ToCOLORREF();
		CPen pen;
		pen.CreatePen(PS_SOLID, 1, clrbg);
		CPen* pOldPen = memDC.SelectObject(&pen);
		CBrush br;
		br.CreateSolidBrush(clrbg);
		CBrush* pOldBr = (CBrush*)memDC.SelectObject(&br);
		memDC.RoundRect(&m_rcCloseBtn, CPoint(6, 6));

		
		CRect rcInner = m_rcCloseBtn;
		rcInner.DeflateRect(8, 8);
		Gdiplus::Point pt1, pt2, pt3, pt4;
		pt1.X = rcInner.left; pt1.Y = rcInner.top;
		pt2.X = rcInner.right; pt2.Y = rcInner.bottom;
		pt3.X = rcInner.left; pt3.Y = rcInner.bottom;
		pt4.X = rcInner.right; pt4.Y = rcInner.top;

		Gdiplus::Pen p2(m_bInCloseBtn ? Gdiplus::Color(255, 225, 225, 225) : Gdiplus::Color(255, 88, 88, 88), 2);
		g.DrawLine(&p2, pt1, pt2);
		g.DrawLine(&p2, pt3, pt4);

		memDC.SelectObject(pOldPen);
		memDC.SelectObject(pOldBr);
		pen.DeleteObject();
		br.DeleteObject();
	}
	
	
	_DrawStatic(this, IDC_STATIC_LEFTSIDE, g, 14*0.75f, pSkinMgr->m_clrText89, FALSE);
	_DrawStatic(this, IDC_STATIC_RIGHTSIDE, g, 14 * 0.75f, pSkinMgr->m_clrText89, FALSE);

	
	CRect rcLeftPage;
	GetDlgItem(IDC_STATIC_LEFTPAGE)->GetWindowRect(&rcLeftPage);
	ScreenToClient(&rcLeftPage);
	CRect rcRightPage;
	GetDlgItem(IDC_STATIC_RIGHTPAGE)->GetWindowRect(&rcRightPage);
	ScreenToClient(&rcRightPage);

	IPDF_DIBitmap* pBrowsBmp = m_bInLeftBrowsBtn ? m_pBrowsBmpHov : m_pBrowsBmp;
	IPDF_DIBitmap* pSwapBmp = m_bInLeftSwapBtn ? m_pSwapBmpHov : m_pSwapBmp;
	CString csBrowse = CAmdEdt_LanguageMgr::LoadStringW("AmindPDF", IDS_BROWSFILEBTN);
	_DrawView(g, pWinDC, m_rcLeftView, m_bInLeftView, 
		rcLeftPage, m_pLeftPageBmp, m_rcLeftBrowsBtn, m_bInLeftBrowsBtn, csBrowse, pBrowsBmp,
		m_csLeftFileTitle, pSwapBmp, m_rcLeftSwapBtn, m_bInLeftSwapBtn);

	pBrowsBmp = m_bInRightBrowsBtn ? m_pBrowsBmpHov : m_pBrowsBmp;
	pSwapBmp = m_bInRightSwapBtn ? m_pSwapBmpHov : m_pSwapBmp;
	_DrawView(g, pWinDC, m_rcRightView, m_bInRightView,
		rcRightPage, m_pRightPageBmp, m_rcRightBrowsBtn, m_bInRightBrowsBtn, csBrowse, pBrowsBmp,
		m_csRightFileTitle, pSwapBmp, m_rcRightSwapBtn, m_bInRightSwapBtn);

	
	

	pWinDC->Release();

	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	memBmp.DeleteObject();
	memDC.DeleteDC();
}

BOOL CSelectCrossingFile::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;
}
void CSelectCrossingFile::OnLButtonDown(UINT nFlags, CPoint point)
{
	m_ptLBDown = point;
	CDialogEx::OnLButtonDown(nFlags, point);
}
void CSelectCrossingFile::OnLButtonUp(UINT nFlags, CPoint point)
{
	if (m_rcCloseBtn.PtInRect(point)
		&&
		m_rcCloseBtn.PtInRect(m_ptLBDown)) {
		UpdateData(TRUE);

		EndDialog(IDCANCEL);
		return;
	}
	CPoint LbD = m_ptLBDown;
	m_ptLBDown = CPoint(-1, -1);
	CRect* arrRects[4] = {  &m_rcLeftBrowsBtn, &m_rcRightBrowsBtn, 
	&m_rcLeftSwapBtn, &m_rcRightSwapBtn};
	int nBtns = sizeof(arrRects) / sizeof(CRect*);
	for (int i = 0; i < nBtns; i++) {
		if (arrRects[i]->PtInRect(point)
			&& arrRects[i]->PtInRect(LbD)) {
			if (i == 0) {
				OnClickLVSelBtn();
				return;
			}
			else if (i == 1) {
				OnClickLRSelBtn();
				return;
			}
			else if (i == 2) {
				OnSwapFile();
				return;
			}
			else if (i == 3) {
				OnSwapFile();
				return;
			}
		}
	}
	

	CDialogEx::OnLButtonUp(nFlags, point);
}
static void  _GetPassword(CString csFile, CStringA& pwd)
{
	IPDF_Document* pDoc = PDSDK_NewDocument();
	if (!pwd.IsEmpty()) {
		pDoc->InputPassword(pwd);
	}
	int n = pDoc->Open(csFile);
	if (n != 0) {
		if (n == PDF_OPEN_ERROR_PASSWORD) {
			int nTimes = 0;
			while (n == PDF_OPEN_ERROR_PASSWORD) {
				++nTimes;
				if (nTimes >= 3) {
					PDSDK_ReleaseDocument(pDoc);
					return;
				}

				CPDFPT_DlgPassword dlg;
				dlg.Init(csFile, csFile, L"", L"");
				if (IDOK == dlg.DoModal()) {
					pwd = dlg.m_csPassword;
				}
				else {
					pDoc->Close();
					PDSDK_ReleaseDocument(pDoc);
					return;
				}
			}
		}
		else {
			PDSDK_ReleaseDocument(pDoc);
			return;
		}

	}
	PDSDK_ReleaseDocument(pDoc);
}
void CSelectCrossingFile::OnClickLeftView()
{
	if (m_pLeftPageBmp) {
		return;
	}
	OnClickLeftBrows();
	
}
void CSelectCrossingFile::OnClickRightView()
{
	if (m_pRightPageBmp) {
		return;
	}
	OnClickRightBrows();
}
void CSelectCrossingFile::OnClickLVSelBtn()
{
	CString csFilter = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PDF_FILTER);
	CFileDialog dlgFile(TRUE, NULL, NULL,
		OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST
		| OFN_OVERWRITEPROMPT, csFilter);
	const int c_cMaxFiles = 200;
	const int c_cbBuffSize = sizeof(TCHAR) * ((c_cMaxFiles * (MAX_PATH + 1)) + 1);
	TCHAR* pFileName = new TCHAR[c_cbBuffSize];
	ZeroMemory(pFileName, c_cbBuffSize);
	dlgFile.m_ofn.lpstrFile = pFileName;
	dlgFile.m_ofn.nMaxFile = c_cbBuffSize;

	if (IDOK == dlgFile.DoModal()) {
		CString cs = dlgFile.GetPathName();
		if (!m_csRightFile.IsEmpty() && 0 == cs.Compare(m_csRightFile)) {
			delete[] dlgFile.m_ofn.lpstrFile;
			return;
		}
		m_csLeftFile = cs;
		if (!m_csLeftFile.IsEmpty()) {
			_GetPassword(m_csLeftFile, m_csLeftPwd);
		}
		CRect rcLeftPage;
		GetDlgItem(IDC_STATIC_LEFTPAGE)->GetWindowRect(&rcLeftPage);
		ScreenToClient(&rcLeftPage);
		int w = rcLeftPage.Width() * 0.8f + 0.5f;
		int h = rcLeftPage.Height() * 0.8f + 0.5f;
		m_pLeftPageBmp = _GetPageThumb(m_csLeftFile, m_csLeftPwd, w, h);
		m_csLeftFileTitle = _GetFileTitle(m_csLeftFile);
		InvalidateRect(rcLeftPage);
		BOOL bSelTwo = !(m_csLeftFile.IsEmpty() || m_csRightFile.IsEmpty());
		m_btnOK.EnableWindow(bSelTwo);
	}
	delete[] dlgFile.m_ofn.lpstrFile;
	
}
void CSelectCrossingFile::OnClickLRSelBtn()
{
	CString csFilter = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PDF_FILTER);
	CFileDialog dlgFile(TRUE, NULL, NULL,
		OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST
		| OFN_OVERWRITEPROMPT, csFilter);
	const int c_cMaxFiles = 200;
	const int c_cbBuffSize = sizeof(TCHAR) * ((c_cMaxFiles * (MAX_PATH + 1)) + 1);
	TCHAR* pFileName = new TCHAR[c_cbBuffSize];
	ZeroMemory(pFileName, c_cbBuffSize);
	dlgFile.m_ofn.lpstrFile = pFileName;
	dlgFile.m_ofn.nMaxFile = c_cbBuffSize;

	if (IDOK == dlgFile.DoModal()) {
		CString cs = dlgFile.GetPathName();
		if (!m_csLeftFile.IsEmpty() && 0 == cs.Compare(m_csLeftFile)) {
			delete[] dlgFile.m_ofn.lpstrFile;
			return;
		}
		m_csRightFile = cs;
		if (!m_csRightFile.IsEmpty()) {
			_GetPassword(m_csRightFile, m_csRightPwd);
		}

		
		CRect rcRightPage;
		GetDlgItem(IDC_STATIC_RIGHTPAGE)->GetWindowRect(&rcRightPage);
		ScreenToClient(&rcRightPage);

		int w = rcRightPage.Width();
		int h = rcRightPage.Height();
		m_pRightPageBmp = _GetPageThumb(m_csRightFile, m_csRightPwd, w, h);
		m_csRightFileTitle = _GetFileTitle(m_csRightFile);
		InvalidateRect(m_rcRightView);

		BOOL bSelTwo = !(m_csLeftFile.IsEmpty() || m_csRightFile.IsEmpty());
		m_btnOK.EnableWindow(bSelTwo);
	}
	delete[] dlgFile.m_ofn.lpstrFile;
}

void CSelectCrossingFile::OnClickLeftBrows()
{
	OnClickLVSelBtn();
	
}

void CSelectCrossingFile::OnClickRightBrows()
{
	OnClickLRSelBtn();
	
}
void CSelectCrossingFile::OnSwapFile()
{
	CString str = m_csLeftFile;
	CString cs = m_csLeftFileTitle;
	m_csLeftFile = m_csRightFile;
	m_csLeftFileTitle = m_csRightFileTitle;
	m_csRightFile = str;
	m_csRightFileTitle = cs;

	IPDF_DIBitmap* p = m_pLeftPageBmp;
	m_pLeftPageBmp = m_pRightPageBmp;
	m_pRightPageBmp = p;
	Invalidate();

}

BOOL CSelectCrossingFile::ProcessBtnStates(CRect rcBtn, BOOL& bInBtn, BOOL bEnable, CPoint point)
{
	if (!bEnable) {
		return FALSE;
	}
	if (rcBtn.PtInRect(point)) {

		if (!bInBtn) {
			bInBtn = TRUE;
			InvalidateRect(rcBtn);
			return TRUE;
		}
	}
	else {
		if (bInBtn) {
			bInBtn = FALSE;
			InvalidateRect(rcBtn);
		}
	}
	return FALSE;
}
void CSelectCrossingFile::OnMouseMove(UINT nFlags, CPoint point)
{
	if (m_rcCloseBtn.PtInRect(point)) {
		if (!m_bInCloseBtn) {
			m_bInCloseBtn = TRUE;
			InvalidateRect(m_rcCloseBtn);
			return;
		}
	}
	else {
		if (m_bInCloseBtn) {
			m_bInCloseBtn = FALSE;
			InvalidateRect(m_rcCloseBtn);
			return;
		}
	}

	BOOL* arrInBtn[7] = { &m_bInCloseBtn, &m_bInLeftBrowsBtn, &m_bInRightBrowsBtn, 
		&m_bInLeftView, &m_bInRightView, &m_bInLeftSwapBtn, &m_bInRightSwapBtn};
	CRect* arrRects[7] = { &m_rcCloseBtn, &m_rcLeftBrowsBtn, &m_rcRightBrowsBtn, &m_rcLeftView, &m_rcRightView,
	&m_rcLeftSwapBtn, &m_rcRightSwapBtn};
	int nBtns = sizeof(arrRects) / sizeof(CRect*);
	for (int i = 0; i < nBtns; i++) {
		if (ProcessBtnStates(*arrRects[i], (*arrInBtn[i]), TRUE, point)) {
			return;
		}
	}


	CDialogEx::OnMouseMove(nFlags, point);
}

void CSelectCrossingFile::OnOK()
{
	UpdateData(TRUE);
	CDialogEx::OnOK();
}