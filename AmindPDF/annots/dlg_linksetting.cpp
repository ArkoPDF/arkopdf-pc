#include "pch.h"
#include "dlg_linksetting.h"
#include "../AmindPDF.h"
#include "afxdialogex.h"
#include "../Amd_Language.h"
#include "../Utilities.h"
#include "../resource.h"
#include "../online/online.h"
#include "../rightpanel/colorpanel.h"
#include "../SkinMgr/SkinMgr.h"

IMPLEMENT_DYNAMIC(CAmdEdt_LinkSettingDlg, CDialogEx)

CAmdEdt_LinkSettingDlg::CAmdEdt_LinkSettingDlg(CWnd* pParent )
	: CDialogEx(IDD, pParent)
{
	m_csFile = L"";
	m_csURL = "";
	m_nActType = ACT_TYPE_NONE;
	m_nThickness = 1.0f;
	m_nBorderType = LINK_BORDER_SOLID;
	m_nHiglihtType = LINK_HILIGHT_NONE;
	m_clrBorder = RGB(255, 255, 255);
	m_bVisibleRect = TRUE;
	m_bTransparent = FALSE;

	m_bHoverCloseBtn = FALSE;
	m_nTitleHeight = 42;
	m_nFrameWidth = 4;
	m_bNCHovering = FALSE;
	m_bNCTracking = FALSE;
	m_bNcLBtnDown = FALSE;

	m_hBgBrush = NULL;

	m_pBmpBrows = NULL;
}

CAmdEdt_LinkSettingDlg::~CAmdEdt_LinkSettingDlg()
{
	
}

void CAmdEdt_LinkSettingDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);



	DDX_Control(pDX, IDC_BUTTON_COLOR, m_btnClr);
	DDX_Control(pDX, IDC_CHECK1, m_chkVisibleRect);

	DDX_Control(pDX, IDC_RADIO_ACT_GOTOPAGEVIEW, m_rdoGotoView);
	DDX_Control(pDX, IDC_RADIO_ACT_URL, m_rdoOpenWebPage);
	DDX_Control(pDX, IDC_RADIO_ACT_OPENFILE, m_rdoOpenFile);
	

	DDX_Control(pDX, IDC_EDIT_URL, m_edtURL);
	DDX_Control(pDX, IDC_EDIT_FILEPATH, m_edtFile);
	DDX_Control(pDX, IDC_BUTTON_BROWS, m_btnBrowse);

	DDX_Control(pDX, IDCANCEL, m_btnCancel);
	DDX_Control(pDX, IDOK, m_btnOK);
}


BEGIN_MESSAGE_MAP(CAmdEdt_LinkSettingDlg, CDialogEx)
	ON_WM_CTLCOLOR()
	ON_WM_ERASEBKGND()
	ON_BN_CLICKED(IDOK, &CAmdEdt_LinkSettingDlg::OnBnClickedButtonNext)
	ON_BN_CLICKED(IDC_RADIO_ACT_GOTOPAGEVIEW, &CAmdEdt_LinkSettingDlg::OnBnClickedRadioGotopageview)
	ON_BN_CLICKED(IDC_RADIO_ACT_URL, &CAmdEdt_LinkSettingDlg::OnBnClickedRadioUrl)
	ON_BN_CLICKED(IDC_RADIO_ACT_OPENFILE, &CAmdEdt_LinkSettingDlg::OnBnClickedRadioFile)
	ON_BN_CLICKED(IDC_BUTTON_BROWS, &CAmdEdt_LinkSettingDlg::OnBnClickedButtonBrows)
	ON_BN_CLICKED(IDC_CHECK1, &CAmdEdt_LinkSettingDlg::OnBnClickedCheck1)
	ON_BN_CLICKED(IDC_BUTTON_COLOR, &CAmdEdt_LinkSettingDlg::OnBnClickedButtonColor)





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



LRESULT CAmdEdt_LinkSettingDlg::OnSelchangeCombo(WPARAM wParam, LPARAM lParam)
{
	int ctrlID = (int)wParam;
	switch (ctrlID) {
	case IDC_COMBO_BOREDER:
		OnSelChangeBoder();
		break;
	case IDC_COMBO_THICKNESS:
	{
		OnSelChangeThickness();

	}
	break;
	case IDC_COMBO_HIGHTLIGHT:
	{
		OnSelChangeHilight();
	}
	break;
	
	default:
		break;
	}
	return 0;
}

void CAmdEdt_LinkSettingDlg::OnSelChangeBoder()
{
	CAmdEdt_DropItem* p = m_cmbBorder.GetCurSel();
	if (p) {
		m_nBorderType = m_cmbBorder.GetItemData(p);
	}
	
}
void CAmdEdt_LinkSettingDlg::OnSelChangeThickness()
{
	CAmdEdt_DropItem* p = m_cmbThickness.GetCurSel();
	if (p) {
		m_nThickness = m_cmbThickness.GetItemData(p);
	}
}
void CAmdEdt_LinkSettingDlg::OnSelChangeHilight()
{
	CAmdEdt_DropItem* p = m_cmbHilight.GetCurSel();
	if (p) {
		m_nHiglihtType = m_cmbHilight.GetItemData(p);
	}
}
void CAmdEdt_LinkSettingDlg::OnBnClickedButtonNext()
{
	
	CString csUrl;
	GetDlgItemText(IDC_EDIT_URL, csUrl);
	m_csURL = _UnicodeToUtf8(csUrl);

	GetDlgItemText(IDC_EDIT_FILEPATH, m_csFile);

	m_clrBorder = m_btnClr.GetColor();
	EndDialog(IDOK);
	
}

BOOL CAmdEdt_LinkSettingDlg::OnInitDialog()
{
	theApp.EnableWindowRoundedCorners(GetSafeHwnd(), DWMWCP_ROUND_A);

	CDialogEx::OnInitDialog();




	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));
	GetDlgItemText(IDOK, m_csBtnOK);

	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CSkinMgr::SetDlgOkCancelBtnsColor(&m_btnOK, &m_btnCancel);
	CAmdEdt_RadioBtn* rdos[] = { &m_rdoGotoView,&m_rdoOpenWebPage,&m_rdoOpenFile };
	for (int i = 0; i < sizeof(rdos) / sizeof(CAmdEdt_RadioBtn*); i++) {
		rdos[i]->SetBgClr(pSkinMgr->m_clrDlgBg);
		rdos[i]->LoadColorsFromSkinMgr();
		for (int j = 0; j < sizeof(rdos) / sizeof(CAmdEdt_RadioBtn*); j++) {
			if (i == j) continue;
			rdos[i]->AddSibling(rdos[j]);
		}
	}
	m_rdoGotoView.SetCheck(BST_CHECKED);

	m_chkVisibleRect.SetBgClr(pSkinMgr->m_clrDlgBg);
	m_chkVisibleRect.LoadColorsFromSkinMgr();
	m_chkVisibleRect.SetCheck(m_bVisibleRect ? BST_CHECKED : BST_UNCHECKED);
	m_btnClr.SetColor(RGB(248, 150, 40));

	CAmdEdt_Edit* edts[] = { &m_edtURL,&m_edtFile };
	int n = sizeof(edts) / sizeof(CAmdEdt_Edit*);
	for (int i = 0; i < n; i++) {
		edts[i]->SetVCenterText(FALSE);
		edts[i]->SetHCenterText(FALSE);
		edts[i]->SetClrNC(pSkinMgr->m_clrDlgEditBg.ToCOLORREF(), pSkinMgr->m_clrDlgEditBgCold.ToCOLORREF());
	}
	m_btnBrowse.SetColors(pSkinMgr->m_clrDlgBtnN.ToCOLORREF(),
		pSkinMgr->m_clrDlgBtnHov.ToCOLORREF(), pSkinMgr->m_clrDlgBtnSel.ToCOLORREF());
	m_pBmpBrows = CSkinMgr::LoadPDFPage(IDR_PDF_DLG_MUTIPLE_ICONS, ICON_MULTIDLG_OPEN, 32, 32);
	m_btnBrowse.SetImgs(m_pBmpBrows, NULL, NULL);

	m_nActType = ACT_TYPE_GOTOPAGEVIEW;
	GetDlgItem(IDC_EDIT_URL)->EnableWindow(FALSE);
	GetDlgItem(IDC_EDIT_FILEPATH)->EnableWindow(FALSE);
	CString csNext = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_LINK_BTN_NEXT);
	SetDlgItemText(IDOK, csNext);

	m_cmbBorder.CreateFromArea(IDC_COMBO_BOREDER, IDC_STATIC_CMB_BORDER_AREA, this);
	m_cmbThickness.CreateFromArea(IDC_COMBO_THICKNESS, IDC_STATIC_CMB_THINCKNESS_AREA, this);
	m_cmbHilight.CreateFromArea(IDC_COMBO_HIGHTLIGHT, IDC_STATIC_CMB_HILIGHT_AREA, this);
	m_cmbBorder.SetBgCold(pSkinMgr->m_clrDlgEditBgCold);
	m_cmbThickness.SetBgCold(pSkinMgr->m_clrDlgEditBgCold);
	m_cmbHilight.SetBgCold(pSkinMgr->m_clrDlgEditBgCold);

	UINT uBSIDs[] = { IDS_LINK_BORDER_SOLID, IDS_LINK_BORDER_DASHED, IDS_LINK_BORDER_UNDERLINE };
	DWORD dwTypes[] = { ANNOT_BORDER_SOLID, ANNOT_BORDER_DASH, ANNOT_BORDER_UNDERLINE };
	int nIDs = sizeof(uBSIDs) / sizeof(UINT);
	for (int i = 0; i < nIDs; i++) {
		CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", uBSIDs[i]);
		CAmdEdt_DropItem* pItem = m_cmbBorder.AddString(cs);
		pItem->SetItemData(dwTypes[i]);
	}
	m_cmbBorder.SetCurSel(0);
	for (int i = 0; i < 10; i++) {
		CString cs;
		cs.Format(L"%d", i + 1);
		CAmdEdt_DropItem* pItem = m_cmbThickness.AddString(cs);
		pItem->SetItemData(i + 1);
	}
	m_cmbThickness.SetCurSel(0);

	UINT uHiglightIDs[] = { IDS_LINK_HIGLIGHT_NONE, IDS_LINK_HIGLIGHT_INVERT, IDS_LINK_HIGLIGHT_OUTLINE, IDS_LINK_HIGLIGHT_PUSH };
	UINT dwHilights[] = { ANNOT_HIGHLIHT_NONE, ANNOT_HIGHLIHT_INVERT, ANNOT_HIGHLIHT_OUTLINE, ANNOT_HIGHLIHT_PUSH };
	nIDs = sizeof(uHiglightIDs) / sizeof(UINT);
	for (int i = 0; i < nIDs; i++) {
		CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", uHiglightIDs[i]);
		CAmdEdt_DropItem* pItem = m_cmbHilight.AddString(cs);
		pItem->SetItemData(dwHilights[i]);
	}
	m_cmbHilight.SetCurSel(0);

	GetDlgItem(IDC_BUTTON_BROWS)->ShowWindow(SW_SHOW);
	GetDlgItem(IDC_BUTTON_BROWS)->EnableWindow(FALSE);

	UINT uStcs[] = { IDC_LINKAPP,IDC_STATIC_OPT };
	for (int i = 0; i < sizeof(uStcs) / sizeof(UINT); i++) {
		GetDlgItem(uStcs[i])->ShowWindow(SW_HIDE);
	}

	UINT uStcs2[] = { IDC_STATIC_BORDER,IDC_STATIC_THICKNESS,IDC_STATIC_HIGHTLIGHT,IDC_STATIC_CLR };
	for (int i = 0; i < sizeof(uStcs2) / sizeof(UINT); i++) {
		GetDlgItem(uStcs2[i])->ShowWindow(SW_HIDE);
	}

	this->CenterWindow();
	return TRUE;  
				  
}

HBRUSH CAmdEdt_LinkSettingDlg::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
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


void CAmdEdt_LinkSettingDlg::OnBnClickedRadioGotopageview()
{
	m_nActType = ACT_TYPE_GOTOPAGEVIEW;
	GetDlgItem(IDC_EDIT_URL)->EnableWindow(FALSE);
	GetDlgItem(IDC_EDIT_FILEPATH)->EnableWindow(FALSE);
	CString csNext = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_LINK_BTN_NEXT);
	SetDlgItemText(IDOK, csNext);

	GetDlgItem(IDC_BUTTON_BROWS)->EnableWindow(FALSE);
}


void CAmdEdt_LinkSettingDlg::OnBnClickedRadioUrl()
{
	m_nActType = ACT_TYPE_URL;
	GetDlgItem(IDC_EDIT_URL)->EnableWindow(TRUE);
	GetDlgItem(IDC_EDIT_FILEPATH)->EnableWindow(FALSE);

	SetDlgItemText(IDOK, m_csBtnOK);

	GetDlgItem(IDC_BUTTON_BROWS)->EnableWindow(FALSE);
}


void CAmdEdt_LinkSettingDlg::OnBnClickedRadioFile()
{
	m_nActType = ACT_TYPE_FILE;
	GetDlgItem(IDC_EDIT_URL)->EnableWindow(FALSE);
	GetDlgItem(IDC_EDIT_FILEPATH)->EnableWindow(TRUE);

	SetDlgItemText(IDOK, m_csBtnOK);

	GetDlgItem(IDC_BUTTON_BROWS)->EnableWindow(TRUE);
}


void CAmdEdt_LinkSettingDlg::OnBnClickedButtonBrows()
{
	CFileDialog dlg(TRUE);
	if (IDOK == dlg.DoModal()) {
		m_csFile = dlg.GetPathName();
		SetDlgItemText(IDC_EDIT_FILEPATH, m_csFile);
	}
}


void CAmdEdt_LinkSettingDlg::OnBnClickedCheck1()
{
	m_bVisibleRect = m_chkVisibleRect.GetCheck() == BST_CHECKED;


	m_cmbBorder.SetCmbEnable(m_bVisibleRect);
	m_cmbBorder.Invalidate();
	m_cmbThickness.SetCmbEnable(m_bVisibleRect);
	m_cmbThickness.Invalidate();

}
void CAmdEdt_LinkSettingDlg::OnBnClickedButtonColor()
{
	CRect rc;
	m_btnClr.GetWindowRect(&rc);

	CAmdEdt_ColorPanel panel(this, rc, FALSE);
	panel.m_pCancelModeWnd = this;
	if (IDOK == panel.DoModal()) {
		m_btnClr.SetColor(panel.m_color);
		m_bTransparent = panel.m_bTransparent;
	}
}
BOOL CAmdEdt_LinkSettingDlg::OnEraseBkgnd(CDC* pDC) {
	return TRUE;
}
void CAmdEdt_LinkSettingDlg::OnPaint()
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
	
	
	UINT uStcs[] = { IDC_LINKAPP,IDC_STATIC_OPT };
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
	UINT uStcs2[] = { IDC_STATIC_BORDER,IDC_STATIC_THICKNESS,IDC_STATIC_HIGHTLIGHT,IDC_STATIC_CLR };
	for (int i = 0; i < sizeof(uStcs2) / sizeof(UINT); i++) {
		CRect rc;
		GetDlgItem(uStcs2[i])->GetWindowRect(&rc);
		ScreenToClient(&rc);
		CString cs;
		GetDlgItemText(uStcs2[i], cs);
		CSkinMgr::FilleRect(g, rc, pSkinMgr->m_clrDlgBg);
		RectF rf; rf.X = rc.left; rf.Width = rc.Width(); rf.Y = rc.top; rf.Height = rc.Height();
		CSkinMgr::DrawText(g, cs, rf, FALSE, TRUE, TRUE,
			pSkinMgr->m_clrText91, pSkinMgr->m_csFontMain, 12 * 0.75f, FontStyleRegular);
	}


	
	{
		int y = rcClient.top;
		CSkinMgr::DrawLine(g, pSkinMgr->m_clrDlgTitleSep, 2, rcClient.left, y, rcClient.right, y);
	}
	{

		CAmdEdt_Edit* arrEdts[] = { &m_edtURL, &m_edtFile};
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

void CAmdEdt_LinkSettingDlg::OnDestroy()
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



LRESULT CAmdEdt_LinkSettingDlg::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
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
void CAmdEdt_LinkSettingDlg::OnNcPaint()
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

void CAmdEdt_LinkSettingDlg::OnNcCalcSize(BOOL bCalcValidRects, NCCALCSIZE_PARAMS* lpncsp)
{
	

	if (bCalcValidRects) {

		CRect& rc = (CRect&)lpncsp->rgrc[0];
		rc.top += m_nTitleHeight;
		
		
		
		rc.left += m_nFrameWidth;
		rc.bottom -= m_nFrameWidth;
		rc.right -= m_nFrameWidth;
	}

}
LRESULT CAmdEdt_LinkSettingDlg::OnNcHitTest(CPoint point)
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



BOOL CAmdEdt_LinkSettingDlg::OnNcActivate(BOOL bActive)
{
	OnNcPaint();
	return TRUE;
}

void CAmdEdt_LinkSettingDlg::OnNcLButtonDblClk(UINT nHitTest, CPoint point)
{

}

void CAmdEdt_LinkSettingDlg::OnNcLButtonDown(UINT nHitTest, CPoint point)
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

void CAmdEdt_LinkSettingDlg::OnNcLButtonUp(UINT nHitTest, CPoint point)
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
void CAmdEdt_LinkSettingDlg::OnNcRButtonDown(UINT nHitTest, CPoint point)
{
	CRect rtButton;
	CRect rcWindow;
	GetWindowRect(&rcWindow);
	CPoint pt = point;
	pt.x -= rcWindow.left;
	pt.y -= rcWindow.top;

	CDialogEx::OnNcRButtonDown(nHitTest, point);
}
void CAmdEdt_LinkSettingDlg::OnNcRButtonUp(UINT nHitTest, CPoint point)
{
	CDialogEx::OnNcRButtonUp(nHitTest, point);
}
void CAmdEdt_LinkSettingDlg::OnNcMouseMove(UINT nHitTest, CPoint point)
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

void CAmdEdt_LinkSettingDlg::OnNcMouseHover(UINT nFlags, CPoint point)
{
	m_bNCHovering = TRUE;
}

void CAmdEdt_LinkSettingDlg::OnNcMouseLeave()
{
	m_bNCTracking = FALSE;
	m_bNCHovering = FALSE;
	m_bNcLBtnDown = FALSE;

	m_bHoverCloseBtn = FALSE;
	OnNcPaint();
}


BOOL CAmdEdt_LinkSettingDlg::OnNcCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (!CDialogEx::OnNcCreate(lpCreateStruct))
		return FALSE;
	InitTitleBar();

	return TRUE;
}
void CAmdEdt_LinkSettingDlg::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);
	if (nType != SIZE_MINIMIZED && nType != SIZE_MAXHIDE) {
		










	}

	if (nType == SIZE_MAXIMIZED ||
		nType == SIZE_RESTORED) {
		OnNcPaint();
	}
}
void CAmdEdt_LinkSettingDlg::InitTitleBar()
{
	m_nTitleHeight = 50;
	m_nFrameWidth = ::GetSystemMetrics(SM_CXFRAME);
	m_bNCHovering = FALSE;
	m_bNCTracking = FALSE;
	m_bNcLBtnDown = FALSE;
	
}









































