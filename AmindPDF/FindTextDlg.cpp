#include "pch.h"
#include "FindTextDlg.h"
#include "AmindPDF.h"
#include "pdfview.h"
#include "Amd_Language.h"
#include "ui_style.h"
#include "Amd_PageViewImpl.h"
#include "SkinMgr/SkinMgr.h"

CFindTextDlg::CFindTextDlg(CWnd* pParent):CDialogEx(IDD, pParent)
{
	m_bNewPage = FALSE;
	m_hBgBrush = NULL;
	m_bInClose = FALSE;
	m_bCase = FALSE;
	m_bWord = FALSE;
	m_bEditHovering = FALSE;
	m_iStartPage = -1;
	m_pPDFView = (CAmdEdt_PDFView*)pParent;
}
CFindTextDlg::~CFindTextDlg()
{

}
void CFindTextDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);

	DDX_Control(pDX, IDC_EDIT_SEARCHWHAT, m_edtSearchWhat);
	DDX_Control(pDX, IDC_BTN_NEXT, m_btnNext);
	DDX_Control(pDX, IDC_BTN_PREV, m_btnPrev);
	DDX_Control(pDX, IDC_CHECK_CASE, m_chckCase);
	DDX_Control(pDX, IDC_CHECK_WHOLEWORD, m_chckWord);
	DDX_Text(pDX, IDC_EDIT_SEARCHWHAT, m_csSearchWhat);
}
BEGIN_MESSAGE_MAP(CFindTextDlg, CDialogEx)

	ON_WM_DESTROY()
	ON_WM_PAINT()
	ON_WM_MOUSEMOVE()
	ON_WM_CTLCOLOR()
	ON_WM_SIZE()
	ON_WM_LBUTTONDOWN()
	ON_MESSAGE(WM_AMD_THEME_CHANGED, &CFindTextDlg::OnThemeChanged)
	ON_BN_CLICKED(IDC_BTN_PREV, OnBtnClickPrev)
	ON_BN_CLICKED(IDC_BTN_NEXT, OnBtnClickNext)
	ON_BN_CLICKED(IDC_CHECK_CASE, OnCheckCase)
	ON_BN_CLICKED(IDC_CHECK_WHOLEWORD, OnCheckWord)
	ON_EN_CHANGE(IDC_EDIT_SEARCHWHAT, OnEditChange_FindText)
END_MESSAGE_MAP()


BOOL CFindTextDlg::OnInitDialog()
{
	
	
	ModifyStyle(WS_BORDER, 0, SWP_FRAMECHANGED);
	theApp.EnableWindowRoundedCorners(GetSafeHwnd(), DWMWCP_ROUND_A);

	CDialogEx::OnInitDialog();
	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));
	
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	





	m_fontBtn.CreateFont(22, 0, 0, 0, FW_NORMAL, FALSE, FALSE, 0,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, FONT_MAIN_USED);
	CAmdEdt_CheckBtn* pCheckBtns2[2] = { &m_chckCase, &m_chckWord};
	for (int i = 0; i < (sizeof(pCheckBtns2) / sizeof(CAmdEdt_CheckBtn*)); i++) {
		pCheckBtns2[i]->SetBgClr(CSkinMgr::Get()->m_clrDlgBg);
		pCheckBtns2[i]->LoadColorsFromSkinMgr();
	}

	CSkinMgr::SetDlgOkCancelBtnsColor(&m_btnNext, &m_btnPrev);
	m_edtSearchWhat.SetFont(&m_fontBtn);
	m_edtSearchWhat.SetVCenterText(FALSE);
	m_edtSearchWhat.SetHCenterText(FALSE);
	m_edtSearchWhat.SetClrNC(pSkinMgr->m_clrDlgEditBg.ToCOLORREF(), pSkinMgr->m_clrDlgEditBgCold.ToCOLORREF());
	

	GetDlgItem(IDC_STATIC_FIND)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_STATIC_SEP)->ShowWindow(SW_HIDE);
	return TRUE;
}
LRESULT CFindTextDlg::OnThemeChanged(WPARAM , LPARAM )
{
	
	CAmdEdt_CheckBtn* pCheckBtns2[2] = { &m_chckCase, &m_chckWord };
	for (int i = 0; i < 2; i++) {
		pCheckBtns2[i]->SetBgClr(CSkinMgr::Get()->m_clrDlgBg);
		pCheckBtns2[i]->LoadColorsFromSkinMgr();
	}
	CSkinMgr::SetDlgOkCancelBtnsColor(&m_btnNext, &m_btnPrev);
	m_edtSearchWhat.SetClrNC(CSkinMgr::Get()->m_clrDlgEditBg.ToCOLORREF(),
	                          CSkinMgr::Get()->m_clrDlgEditBgCold.ToCOLORREF());
	if (m_hBgBrush) {
		::DeleteObject(m_hBgBrush);
		m_hBgBrush = NULL;
	}
	Invalidate(FALSE);
	return 0;
}

void CFindTextDlg::OnDestroy()
{
	CDialogEx::OnDestroy();
	m_fontBtn.DeleteObject();

	if (m_hBgBrush) {
		::DeleteObject(m_hBgBrush);
	}
	m_Rgn.DeleteObject();

}
HBRUSH CFindTextDlg::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
{
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	UINT uID = pWnd->GetDlgCtrlID();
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

void CFindTextDlg::OnPaint()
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
	CSkinMgr::DrawRoundRect(g, rcClient, 8, 1, pSkinMgr->m_clrDlgBlockBorder, TRUE, pSkinMgr->m_clrDlgBg);
	
	{
		CRect rc;
		GetDlgItem(IDC_STATIC_FIND)->GetWindowRect(&rc);
		CString csTitle;
		GetDlgItem(IDC_STATIC_FIND)->GetWindowText(csTitle);
		ScreenToClient(&rc);
		CSkinMgr::FilleRect(g, rc, pSkinMgr->m_clrDlgBg);
		RectF rf; rf.X = rc.left; rf.Width = rc.Width(); rf.Y = rc.top; rf.Height = rc.Height();
		CSkinMgr::DrawText(g, csTitle, rf, FALSE, FALSE, TRUE,
			pSkinMgr->m_clrText91, pSkinMgr->m_csFontMain, 14 * 0.75f, FontStyleBold);
	}
	
	{
		CRect rcSep;
		GetDlgItem(IDC_STATIC_SEP)->GetWindowRect(&rcSep);
		ScreenToClient(&rcSep);
		int y = rcSep.top + rcSep.Height()/2;
		CSkinMgr::DrawLine(g, pSkinMgr->m_clrDlgTitleSep, 2, rcClient.left, y, rcClient.right, y);
	}
	

	
	
	
	int nBtnW = 26;
	CRect rcTitle;
	GetDlgItem(IDC_STATIC_FIND)->GetWindowRect(&rcTitle);
	ScreenToClient(&rcTitle);
	int nBtnCy = (rcTitle.top + rcTitle.bottom) / 2;
	m_rcClose = CRect(rcClient.right - nBtnW - 8, nBtnCy - nBtnW / 2,
		rcClient.right - 8, nBtnCy - nBtnW / 2 + nBtnW);
	if (m_bInClose) {
		CPen pen;
		pen.CreatePen(PS_SOLID, 1, pSkinMgr->m_clrDlgBtnHov.ToCOLORREF());
		CPen* pOldPen = memDC.SelectObject(&pen);
		CBrush br;
		br.CreateSolidBrush(pSkinMgr->m_clrDlgBtnHov.ToCOLORREF());
		CBrush* pOldBr = (CBrush*)memDC.SelectObject(&br);
		memDC.RoundRect(&m_rcClose, CPoint(6, 6));
	}


	
	CRect rcInner = m_rcClose;
	rcInner.DeflateRect(7, 7);
	Gdiplus::Point pt1, pt2, pt3, pt4;
	pt1.X = rcInner.left; pt1.Y = rcInner.top;
	pt2.X = rcInner.right; pt2.Y = rcInner.bottom;
	pt3.X = rcInner.left; pt3.Y = rcInner.bottom;
	pt4.X = rcInner.right; pt4.Y = rcInner.top;

	Gdiplus::Pen p2(m_bInClose ? CSkinMgr::Get()->m_clrDlgCloseBtnHov : CSkinMgr::Get()->m_clrDlgCloseBtn, 2);
	g.DrawLine(&p2, pt1, pt2);
	g.DrawLine(&p2, pt3, pt4);

	{
		CRect rcEdit;
		m_edtSearchWhat.GetWindowRect(&rcEdit);
		ScreenToClient(&rcEdit);

		rcEdit.InflateRect(2, 2);
		CSkinMgr::DrawRoundRect(g, rcEdit, 6, 1,
			CSkinMgr::Get()->m_clrDlgEditBorder, TRUE, CSkinMgr::Get()->m_clrDlgEditBg);
	}
	

	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	if (pOldBmp) {
		memDC.SelectObject(pOldBmp);
	}
	memBmp.DeleteObject();
	memDC.DeleteDC();
}
void CFindTextDlg::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);
	
		if (m_Rgn.GetSafeHandle()) {
			m_Rgn.DeleteObject();
		}

		CRect rc;
		GetWindowRect(&rc); 
		rc -= rc.TopLeft();
		m_Rgn.CreateRoundRectRgn(rc.left, rc.top, rc.right + 1, rc.bottom + 1, 8, 8); 
		SetWindowRgn(m_Rgn, TRUE); 
		
}
void CFindTextDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	CRect rcEdit;
	m_edtSearchWhat.GetWindowRect(&rcEdit);
	ScreenToClient(&rcEdit);
	rcEdit.InflateRect(5, 5);
	if (rcEdit.PtInRect(point)) {
		if (!m_bEditHovering) {
			m_bEditHovering = TRUE;
			InvalidateRect(&rcEdit);
		}
	}
	else {
		if (m_bEditHovering) {
			m_bEditHovering = FALSE;
			InvalidateRect(&rcEdit);
		}
	}
	BOOL bInclose = m_bInClose;
	m_bInClose = m_rcClose.PtInRect(point);
	if (m_bInClose != bInclose) {
		InvalidateRect(m_rcClose);
	}
	
	CDialogEx::OnMouseMove(nFlags, point);
}
void CFindTextDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
	if (m_rcClose.PtInRect(point)) {
		ClearFind();
		ShowWindow(SW_HIDE);
	}
}
void CFindTextDlg::OnBtnClickPrev()
{
	if (m_iStartPage == -1) {
		++m_iStartPage;
	}
	UpdateData(TRUE);
	FindPrev();
}
void CFindTextDlg::OnBtnClickNext()
{
	if (m_iStartPage == -1) {
		++m_iStartPage;
	}
	UpdateData(TRUE);
	FindNext();
}

void CFindTextDlg::OnCheckCase()
{
	BOOL bCase = m_bCase;
	m_bCase = m_chckCase.GetCheck() == BST_CHECKED;
	if (bCase != m_bCase) {
		ClearFind();
	}
}
void CFindTextDlg::OnCheckWord()
{
	BOOL bWord = m_bWord;
	m_bWord = m_chckWord.GetCheck() == BST_CHECKED;
	if (bWord != m_bWord) {
		ClearFind();
	}
}
void CFindTextDlg::OnEditChange_FindText() {
	UpdateData(TRUE);
	m_btnNext.EnableWindow(!m_csSearchWhat.IsEmpty());
	m_btnPrev.EnableWindow(!m_csSearchWhat.IsEmpty());
	ClearFind();
}

IPDF_PageText* CFindTextDlg::GetPageText()
{
	if (!m_pPDFView) {
		return NULL;
	}
	int nPages = m_pPDFView->GetPageViewCount();
	if (m_iStartPage < 0 || m_iStartPage >= nPages) {
		return NULL;
	}
	IPDF_Page* pPDPage = m_pPDFView->GetPageView(m_iStartPage)->GetPDPage();
	if (pPDPage && !pPDPage->IsParsed()) {
		pPDPage->ParseContent();
	}
	IPDF_PageText* pText = m_pPDFView->GetPageView(m_iStartPage)->GetPageText();
	if (pText && !pText->IsParsed()) {
		pText->ParseText();
	}
	return pText;
}
void CFindTextDlg::ClearFind()
{
	m_bNewPage = TRUE;
}
static void _GetFindResult(IPDF_PageText* pPageText, CAmdEdt_PDFView* pPDFView, int iPage) {
	int nRects = pPageText->GetMatchedTextRectCount();
	
	PDSDK_FloatRect rcLine;
	for (int i = 0; i < nRects; i++) {
		PDSDK_FloatRect rc;
		pPageText->GetMatchedTextRect(i, &rc);
		if (i == 0) {
			rcLine = rc;
			continue;
		}
		float rcCenterY = rc.top + rc.Height() / 2;
		float rcLineY = rcLine.top + rcLine.Height() / 2;
		BOOL bNewLine = rcCenterY < rcLine.bottom || rc.left < rcLine.right;
		if (bNewLine) {
			break;
		}
		else {
			PDSDK_FloatRect rcUnion = rcLine;
			rcUnion.left = min(rcLine.left, rc.left);
			rcUnion.right = max(rcLine.right, rc.right);
			rcUnion.top = max(rcLine.top, rc.top);
			rcUnion.bottom = min(rcLine.bottom, rc.bottom);
			rcLine = rcUnion;

		}
	}
	pPDFView->GotoPage(iPage, &rcLine);
}
void CFindTextDlg::FindNext()
{
	IPDF_PageText* pPageText = GetPageText();
	if (!pPageText) {
		return;
	}
	if (m_csSearchWhat.IsEmpty()) {
		return;
	}
	int nPages = m_pPDFView->GetPageViewCount();
	int nFlag = 0;
	if (m_bCase) nFlag |= PDFFIND_MATCHCASE;
	if (m_bWord) nFlag |= PDFFIND_MATCHWHOLEWORD;
	int nFind = 1;
	if (m_bNewPage) {
		nFind = pPageText->FindFirst(m_csSearchWhat, nFlag, 0);
		while (nFind <= 0) {
			++m_iStartPage;
			if (m_iStartPage >= nPages) {
				--m_iStartPage;
				m_btnNext.EnableWindow(FALSE);
				return;
			}
			pPageText = GetPageText();
			nFind = pPageText->FindFirst(m_csSearchWhat, nFlag, 0);
		}
	}
	nFind = pPageText->FindNext();
	if (nFind > 0) {
		m_bNewPage = FALSE;
		_GetFindResult(pPageText, m_pPDFView, m_iStartPage);
		m_btnPrev.EnableWindow(TRUE);
		return;
	}else{
		++m_iStartPage;
		ClearFind();
		if (m_iStartPage >= nPages) {
			--m_iStartPage;
			m_btnNext.EnableWindow(FALSE);
			return;
		}
		FindNext();
	}
}
void CFindTextDlg::FindPrev()
{
	IPDF_PageText* pPageText = GetPageText();
	if (!pPageText) {
		return;
	}
	if (m_csSearchWhat.IsEmpty()) {
		return;
	}
	int nPages = m_pPDFView->GetPageViewCount();
	int nFlag = 0;
	if (m_bCase) nFlag |= PDFFIND_MATCHCASE;
	if (m_bWord) nFlag |= PDFFIND_MATCHWHOLEWORD;
	int nFind = 1;
	if (m_bNewPage) {
		nFind = pPageText->FindFirst(m_csSearchWhat, nFlag, -1);
		while (nFind <= 0) {
			--m_iStartPage;
			if (m_iStartPage < 0) {
				++m_iStartPage;
				m_btnPrev.EnableWindow(FALSE);
				return;
			}
			pPageText = GetPageText();
			nFind = pPageText->FindFirst(m_csSearchWhat, nFlag, -1);
		}
	}
	nFind = pPageText->FindPrev();
	if (nFind > 0) {
		m_bNewPage = FALSE;
		_GetFindResult(pPageText, m_pPDFView, m_iStartPage);
		m_btnNext.EnableWindow(TRUE);
		return;
	}
	else {
		--m_iStartPage;
		ClearFind();
		if (m_iStartPage < 0) {
			++m_iStartPage;
			m_btnPrev.EnableWindow(FALSE);
			return;
		}
		FindPrev();
	}
}


LRESULT CFindTextDlg::DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam)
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

BOOL CFindTextDlg::PreTranslateMessage(MSG* pMsg)
{
	if (pMsg->message == WM_KEYDOWN) {
		if (pMsg->wParam == VK_RETURN) {
			OnBtnClickNext();
			return TRUE;
		}
	}

	if (pMsg->message == WM_LBUTTONDOWN
		&& pMsg->message != WM_LBUTTONUP) {
		CPoint pt;
		GetCursorPos(&pt);
		CPoint ptClient = pt;
		ScreenToClient(&ptClient);

		if (!m_rcClose.PtInRect(ptClient)) {
			PostMessage(WM_NCLBUTTONDOWN, HTCAPTION, MAKELPARAM(pt.x, pt.y));
			
			Invalidate();
		}

	}
	if (pMsg->message == WM_LBUTTONUP) {
		Invalidate();
	}
	if (WM_SYSKEYDOWN == pMsg->message && pMsg->wParam == VK_MENU) {
		return TRUE;
	}
	





	return CDialogEx::PreTranslateMessage(pMsg);
}