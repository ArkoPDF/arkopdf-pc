


#include "pch.h"
#include "AmindPDF.h"
#include "SplitOutputDlg.h"
#include "afxdialogex.h"
#include "Utilities.h"
#include "Amd_Language.h"
#include "SkinMgr/SkinMgr.h"




IMPLEMENT_DYNAMIC(CSplitOutputDlg, CDialogEx)

CSplitOutputDlg::CSplitOutputDlg(CWnd* pParent )
	: CDialogEx(IDD_SPLIT_OUTPUT, pParent)
{
	m_nSplitType = 0;
	m_bSameFolder = TRUE;
	m_csFolder = L"";
	m_nFileName = 1;
	m_bUseLabel = TRUE;
	m_csLabel = L"Part";
	m_bUseSep = TRUE;
	m_csSep = L"-";
	m_bOverwrite = FALSE;
	
	m_bHoverCloseBtn = FALSE;
	m_nTitleHeight = 42;
	m_nFrameWidth = 4;
	m_bNCHovering = FALSE;
	m_bNCTracking = FALSE;
	m_bNcLBtnDown = FALSE;

	m_hBgBrush = NULL;
	m_pBmpBrows = NULL;
	m_bHasBookmark = TRUE;
}

CSplitOutputDlg::~CSplitOutputDlg()
{
	if (m_pBmpBrows) {
		m_pBmpBrows->Release();
	}
}

void CSplitOutputDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);

	DDX_Control(pDX, IDC_RADIO_SAMEFOLDER, m_rdoSameFolder);
	DDX_Control(pDX, IDC_RADIO_SELFOLDER, m_rdoSelectFolder);
	DDX_Control(pDX, IDC_EDIT_FOLDER, m_edtFolder);
	DDX_Control(pDX, IDC_BUTTON_BROWES, m_btnBrows);

	DDX_Control(pDX, IDC_RADIO_USEBOOKMARKNAME, m_rdoUseBM);
	DDX_Control(pDX, IDC_RADIO_ADDLEBELBEFORE, m_rdoLabelBefor);
	DDX_Control(pDX, IDC_RADIO_ADDLEBELAFTER, m_rdoLabelAfter);

	DDX_Control(pDX, IDC_CHECK_USELABEL, m_chkUseLabel);
	DDX_Control(pDX, IDC_CHECK_SEPARATOR, m_chkUseSep);
	DDX_Control(pDX, IDC_CHECK_NOTOVERWRITE, m_chkNotOverWrite);

	DDX_Control(pDX, IDC_EDIT_LABEL, m_edtLabel);
	DDX_Control(pDX, IDC_EDIT_SEPARATOR, m_edtSep);

	DDX_Control(pDX, IDOK, m_btnOK);
	DDX_Control(pDX, IDCANCEL, m_btnCancel);
}


BEGIN_MESSAGE_MAP(CSplitOutputDlg, CDialogEx)
	ON_BN_CLICKED(IDC_RADIO_SAMEFOLDER, &CSplitOutputDlg::OnBnClickedRadioSamefolder)
	ON_BN_CLICKED(IDC_RADIO_SELFOLDER, &CSplitOutputDlg::OnBnClickedRadioSelfolder)
	ON_BN_CLICKED(IDC_RADIO_USEBOOKMARKNAME, &CSplitOutputDlg::OnBnClickedRadioUsebookmarkname)
	ON_BN_CLICKED(IDC_RADIO_ADDLEBELBEFORE, &CSplitOutputDlg::OnBnClickedRadioAddlebelbefore)
	ON_BN_CLICKED(IDC_RADIO_ADDLEBELAFTER, &CSplitOutputDlg::OnBnClickedRadioAddlebelafter)
	ON_BN_CLICKED(IDC_CHECK_USELABEL, &CSplitOutputDlg::OnBnClickedCheckUselabel)
	ON_BN_CLICKED(IDC_CHECK_SEPARATOR, &CSplitOutputDlg::OnBnClickedCheckSeparator)
	ON_BN_CLICKED(IDC_CHECK_NOTOVERWRITE, &CSplitOutputDlg::OnBnClickedCheckNotoverwrite)
	ON_BN_CLICKED(IDC_BUTTON_BROWES, &CSplitOutputDlg::OnBnClickedButtonBrowes)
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



BOOL CSplitOutputDlg::OnInitDialog()
{
	theApp.EnableWindowRoundedCorners(GetSafeHwnd(), DWMWCP_ROUND_A);

	CDialogEx::OnInitDialog();

	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));

	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CSkinMgr::SetDlgOkCancelBtnsColor(&m_btnOK, &m_btnCancel);
	CAmdEdt_RadioBtn* rdos1[] = { &m_rdoSameFolder, &m_rdoSelectFolder };
	for (int i = 0; i < sizeof(rdos1) / sizeof(CAmdEdt_RadioBtn*); i++) {
		rdos1[i]->SetBgClr(pSkinMgr->m_clrDlgBg);
		rdos1[i]->LoadColorsFromSkinMgr();
	}
	
	for (int i = 0; i < sizeof(rdos1) / sizeof(CAmdEdt_RadioBtn*); i++) {
		for (int j = 0; j < sizeof(rdos1) / sizeof(CAmdEdt_RadioBtn*); j++) {
			if (i == j) continue;
			rdos1[i]->AddSibling(rdos1[j]);
		}
	}
	CAmdEdt_RadioBtn* rdos2[] = { &m_rdoUseBM, &m_rdoLabelBefor,&m_rdoLabelAfter };
	for (int i = 0; i < sizeof(rdos2) / sizeof(CAmdEdt_RadioBtn*); i++) {
		rdos2[i]->SetBgClr(pSkinMgr->m_clrDlgBg);
		rdos2[i]->LoadColorsFromSkinMgr();
	}
	
	for (int i = 0; i < sizeof(rdos2) / sizeof(CAmdEdt_RadioBtn*); i++) {
		for (int j = 0; j < sizeof(rdos2) / sizeof(CAmdEdt_RadioBtn*); j++) {
			if (i == j) continue;
			rdos2[i]->AddSibling(rdos2[j]);
		}
	}

	CAmdEdt_CheckBtn* chks[] = { &m_chkUseLabel,&m_chkUseSep,&m_chkNotOverWrite };
	for (int i = 0; i < sizeof(chks) / sizeof(CAmdEdt_CheckBtn*); i++) {
		chks[i]->SetBgClr(pSkinMgr->m_clrDlgBg);
		chks[i]->LoadColorsFromSkinMgr();
	}
	CAmdEdt_Edit* edts[] = { &m_edtFolder,&m_edtLabel,&m_edtSep };
	int n = sizeof(edts) / sizeof(CAmdEdt_Edit*);
	for (int i = 0; i < n; i++) {
		edts[i]->SetVCenterText(FALSE);
		edts[i]->SetHCenterText(FALSE);

		edts[i]->SetClrNC(pSkinMgr->m_clrDlgEditBg.ToCOLORREF(), pSkinMgr->m_clrDlgEditBgCold.ToCOLORREF());
		
	}
	CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_BROWSFILEBTN);
	m_edtFolder.SetTip(csTip);
	

	m_btnBrows.SetColors(pSkinMgr->m_clrDlgBtnN.ToCOLORREF(),
		pSkinMgr->m_clrDlgBtnHov.ToCOLORREF(), pSkinMgr->m_clrDlgBtnSel.ToCOLORREF());
	m_pBmpBrows = CSkinMgr::LoadPDFPage(IDR_PDF_DLG_MUTIPLE_ICONS, ICON_MULTIDLG_OPEN, 32, 32);
	m_btnBrows.SetImgs(m_pBmpBrows, NULL, NULL);



	m_rdoSameFolder.SetCheck(BST_CHECKED);
	m_edtFolder.EnableWindow(FALSE);
	m_btnBrows.EnableWindow(FALSE);

	if (m_nSplitType == 2) {
		if (m_bHasBookmark) {
			m_rdoUseBM.EnableWindow(TRUE);
			m_rdoUseBM.SetCheck(BST_CHECKED);
			m_rdoLabelAfter.SetCheck(BST_UNCHECKED);
			m_rdoLabelBefor.SetCheck(BST_UNCHECKED);
		}
	}
	else {
		m_rdoUseBM.EnableWindow(FALSE);
		m_rdoUseBM.SetCheck(BST_UNCHECKED);
		m_rdoLabelAfter.SetCheck(BST_UNCHECKED);
		m_rdoLabelBefor.SetCheck(m_nFileName == 1 ? BST_CHECKED : BST_UNCHECKED);
		m_rdoLabelAfter.SetCheck(m_nFileName == 2 ? BST_CHECKED : BST_UNCHECKED);
	}
	

	if (!m_bHasBookmark) {
		m_rdoUseBM.EnableWindow(FALSE);
	}

	CString csLabel = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_SPLIT_FILELABEL);
	SetDlgItemText(IDC_EDIT_LABEL, csLabel);
	SetDlgItemText(IDC_EDIT_SEPARATOR, m_csSep);

	m_chkUseLabel.SetCheck(BST_CHECKED);
	m_chkUseSep.SetCheck(BST_CHECKED);
	m_chkNotOverWrite.SetCheck(BST_CHECKED);

	
	UINT uStcs[] = { IDC_STATIC_DESTFOLDER,IDC_STATIC_LABEL };
	for (int i = 0; i < sizeof(uStcs) / sizeof(UINT); i++) {
		GetDlgItem(uStcs[i])->ShowWindow(SW_HIDE);
	}
	UINT uStcs2[] = { IDC_STATIC_FILENAME };
	for (int i = 0; i < sizeof(uStcs2) / sizeof(UINT); i++) {
		GetDlgItem(uStcs2[i])->ShowWindow(SW_HIDE);
	}

	return TRUE;
}

HBRUSH CSplitOutputDlg::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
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
	if (NULL == m_hBgBrush) {
		m_hBgBrush = ::CreateSolidBrush(pSkinMgr->m_clrDlgBg.ToCOLORREF());
	}
	return m_hBgBrush;
}

void CSplitOutputDlg::OnOK()
{
	m_bSameFolder = m_rdoSameFolder.GetCheck() == BST_CHECKED;
	if (!m_bSameFolder) {
		GetDlgItemText(IDC_EDIT_FOLDER, m_csFolder);
		if (m_csFolder.IsEmpty()) {
			CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_SELFOLDER_TIP);
			MessageBox(csTip, NULL, MB_OK);
			return;
		}
	}
	if (m_rdoUseBM.GetCheck() == BST_CHECKED) {
		m_nFileName = 0;
	}
	else if (m_rdoLabelBefor.GetCheck() == BST_CHECKED) {
		m_nFileName = 1;
	}
	else if (m_rdoLabelAfter.GetCheck() == BST_CHECKED) {
		m_nFileName = 2;
	}

	m_bUseLabel = m_chkUseLabel.GetCheck() == BST_CHECKED;
	if (m_bUseLabel) {
		GetDlgItemText(IDC_EDIT_LABEL, m_csLabel);
	}
	m_bUseSep = m_chkUseLabel.GetCheck() == BST_CHECKED;
	if (m_bUseSep) {
		GetDlgItemText(IDC_EDIT_SEPARATOR, m_csSep);
	}
	m_bOverwrite = m_chkNotOverWrite.GetCheck() != BST_CHECKED;

	CDialogEx::OnOK();
}

void CSplitOutputDlg::OnBnClickedRadioSamefolder()
{
	m_bSameFolder = TRUE;
	m_csFolder = L"";
	GetDlgItem(IDC_EDIT_FOLDER)->EnableWindow(FALSE);
	GetDlgItem(IDC_BUTTON_BROWES)->EnableWindow(FALSE);
}


void CSplitOutputDlg::OnBnClickedRadioSelfolder()
{
	m_bSameFolder = FALSE;
	GetDlgItem(IDC_EDIT_FOLDER)->EnableWindow(TRUE);
	GetDlgItem(IDC_BUTTON_BROWES)->EnableWindow(TRUE);
}


void CSplitOutputDlg::OnBnClickedRadioUsebookmarkname()
{
	m_nFileName = 0;
}


void CSplitOutputDlg::OnBnClickedRadioAddlebelbefore()
{
	m_nFileName = 1;
}


void CSplitOutputDlg::OnBnClickedRadioAddlebelafter()
{
	m_nFileName = 2;
}


void CSplitOutputDlg::OnBnClickedCheckUselabel()
{
	m_bUseLabel = m_chkUseLabel.GetCheck() == BST_CHECKED;
	GetDlgItem(IDC_EDIT_LABEL)->EnableWindow(m_bUseLabel);
}


void CSplitOutputDlg::OnBnClickedCheckSeparator()
{
	m_bUseSep = m_chkUseSep.GetCheck() == BST_CHECKED;
	GetDlgItem(IDC_EDIT_SEPARATOR)->EnableWindow(m_bUseSep);
}


void CSplitOutputDlg::OnBnClickedCheckNotoverwrite()
{
	m_bOverwrite = m_chkNotOverWrite.GetCheck() == BST_UNCHECKED;
}


void CSplitOutputDlg::OnBnClickedButtonBrowes()
{
	CString csTitle = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_SELECTFOLDER);
	CString csFolder;
	if (_BrowseGetFolder(csTitle, csFolder, this)) {
		m_csFolder = csFolder;
		SetDlgItemText(IDC_EDIT_FOLDER, csFolder);
	}
}
void CSplitOutputDlg::OnPaint()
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
	

	
	UINT uStcs[] = { IDC_STATIC_DESTFOLDER,IDC_STATIC_LABEL };
	for (int i = 0; i < sizeof(uStcs) / sizeof(UINT); i++) {
		CRect rc;
		GetDlgItem(uStcs[i])->GetWindowRect(&rc);
		ScreenToClient(&rc);
		CString cs;
		GetDlgItemText(uStcs[i], cs);
		CSkinMgr::FilleRect(g, rc, pSkinMgr->m_clrDlgBg);
		RectF rf; rf.X = rc.left; rf.Width = rc.Width(); rf.Y = rc.top; rf.Height = rc.Height();
		CSkinMgr::DrawText(g, cs, rf, FALSE, TRUE, TRUE,
			pSkinMgr->m_clrText91, pSkinMgr->m_csFontMain, 14 * 0.75f, FontStyleBold);
		int w, h = 0;
		CSkinMgr::MeasureText(g, cs, pSkinMgr->m_csFontMain, 14 * 0.75f, FontStyleBold, w, h);
		int left = rc.left + w + 8;
		int y = rc.top + rc.Height() / 2;
		CSkinMgr::DrawLine(g, pSkinMgr->m_clrDlgSep, 1, left, y, rc.right, y);
	}
	UINT uStcs2[] = { IDC_STATIC_FILENAME };
	for (int i = 0; i < sizeof(uStcs2) / sizeof(UINT); i++) {
		CRect rc;
		GetDlgItem(uStcs2[i])->GetWindowRect(&rc);
		ScreenToClient(&rc);
		CString cs;
		GetDlgItemText(uStcs2[i], cs);
		CSkinMgr::FilleRect(g, rc, pSkinMgr->m_clrDlgBg);
		if (uStcs2[i] == IDC_STATIC_ORGFILE) {
			CSkinMgr::DrawRoundRect(g, rc, 6, 1, pSkinMgr->m_clrDlgEditBgCold,
				TRUE, pSkinMgr->m_clrDlgEditBgCold);
		}
		RectF rf; rf.X = rc.left; rf.Width = rc.Width(); rf.Y = rc.top; rf.Height = rc.Height();
		CSkinMgr::DrawText(g, cs, rf, FALSE, TRUE, TRUE,
			pSkinMgr->m_clrText91, pSkinMgr->m_csFontMain, 12 * 0.75f, FontStyleRegular);
	}


	
	{
		int y = rcClient.top;
		CSkinMgr::DrawLine(g, pSkinMgr->m_clrDlgTitleSep, 2, rcClient.left, y, rcClient.right, y);
	}
	{
		
		CAmdEdt_Edit* arrEdts[] = { &m_edtFolder, &m_edtLabel, &m_edtSep};
		int n = sizeof(arrEdts) / sizeof(CAmdEdt_Edit*);
		for (int i = 0; i < n; i++) {
			CRect rcEdit;
			arrEdts[i]->GetWindowRect(&rcEdit);
			ScreenToClient(&rcEdit);
			
			rcEdit.InflateRect(2, 2);
			CSkinMgr::DrawRoundRect(g, rcEdit, 6, 1,
				CSkinMgr::Get()->m_clrDlgEditBorder, TRUE, CSkinMgr::Get()->m_clrDlgBg);
		}

	}

	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	memBmp.DeleteObject();
	memDC.DeleteDC();
}

void CSplitOutputDlg::OnDestroy()
{
	if (m_hBgBrush) {
		::DeleteObject(m_hBgBrush);
		m_hBgBrush = NULL;
	}
	if (m_pBmpBrows) {
		m_pBmpBrows->Release();
		m_pBmpBrows = NULL;
	}

	CDialogEx::OnDestroy();
}



LRESULT CSplitOutputDlg::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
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
void CSplitOutputDlg::OnNcPaint()
{
	
	CWindowDC dc(this);

	CDC MemDC;
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	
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

void CSplitOutputDlg::OnNcCalcSize(BOOL bCalcValidRects, NCCALCSIZE_PARAMS* lpncsp)
{
	

	if (bCalcValidRects) {

		CRect& rc = (CRect&)lpncsp->rgrc[0];
		rc.top += m_nTitleHeight;
		
		
		
		rc.left += m_nFrameWidth;
		rc.bottom -= m_nFrameWidth;
		rc.right -= m_nFrameWidth;
	}

}
LRESULT CSplitOutputDlg::OnNcHitTest(CPoint point)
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



BOOL CSplitOutputDlg::OnNcActivate(BOOL bActive)
{
	OnNcPaint();
	return TRUE;
}

void CSplitOutputDlg::OnNcLButtonDblClk(UINT nHitTest, CPoint point)
{

}

void CSplitOutputDlg::OnNcLButtonDown(UINT nHitTest, CPoint point)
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

void CSplitOutputDlg::OnNcLButtonUp(UINT nHitTest, CPoint point)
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
void CSplitOutputDlg::OnNcRButtonDown(UINT nHitTest, CPoint point)
{
	CRect rtButton;
	CRect rcWindow;
	GetWindowRect(&rcWindow);
	CPoint pt = point;
	pt.x -= rcWindow.left;
	pt.y -= rcWindow.top;

	CDialogEx::OnNcRButtonDown(nHitTest, point);
}
void CSplitOutputDlg::OnNcRButtonUp(UINT nHitTest, CPoint point)
{
	CDialogEx::OnNcRButtonUp(nHitTest, point);
}
void CSplitOutputDlg::OnNcMouseMove(UINT nHitTest, CPoint point)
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

void CSplitOutputDlg::OnNcMouseHover(UINT nFlags, CPoint point)
{
	m_bNCHovering = TRUE;
}

void CSplitOutputDlg::OnNcMouseLeave()
{
	m_bNCTracking = FALSE;
	m_bNCHovering = FALSE;
	m_bNcLBtnDown = FALSE;

	m_bHoverCloseBtn = FALSE;
	OnNcPaint();
}


BOOL CSplitOutputDlg::OnNcCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (!CDialogEx::OnNcCreate(lpCreateStruct))
		return FALSE;
	InitTitleBar();

	return TRUE;
}
void CSplitOutputDlg::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);
	if (nType != SIZE_MINIMIZED && nType != SIZE_MAXHIDE) {
		










	}

	if (nType == SIZE_MAXIMIZED ||
		nType == SIZE_RESTORED) {
		OnNcPaint();
	}
}
void CSplitOutputDlg::InitTitleBar()
{
	m_nTitleHeight = 50;
	m_nFrameWidth = ::GetSystemMetrics(SM_CXFRAME);
	m_bNCHovering = FALSE;
	m_bNCTracking = FALSE;
	m_bNcLBtnDown = FALSE;
	
}






































