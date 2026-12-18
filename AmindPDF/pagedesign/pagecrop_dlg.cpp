#include "pch.h"
#include "pagecrop_dlg.h"
#include "../AmindPDF.h"
#include "../resource.h"
#include "../Amd_Language.h"
#include "../Utilities.h"
#include "../dlg_widgets.h"
#include "../SkinMgr/SkinMgr.h"
#include "../ui_style.h"















IMPLEMENT_DYNAMIC(CCropPageDlg, CDialogEx)
CCropPageDlg::CCropPageDlg(IPDF_Document* pPDFDoc, IPDF_Page* pPage, CWnd* pParent) :CDialogEx(IDD_PAGESETUP, pParent)
{
	m_pPDFDoc = pPDFDoc;
	m_pPage = pPage;
	m_iPage = -1;

	m_nUnit = 0;
	m_nSubset = 0;

	m_Left = 0;
	m_Right = 0;
	m_Top = 0;
	m_Bottom = 0;
	m_bInitdone = FALSE;
	m_hBgBrush = NULL;

	m_bHoverCloseBtn = FALSE;
	m_nTitleHeight = 42;
	m_nFrameWidth = 4;
	m_bNCHovering = FALSE;
	m_bNCTracking = FALSE;
	m_bNcLBtnDown = FALSE;
	m_nTab = 0;
	m_nTabHover = -1;
	m_bTabTracking = FALSE;
	m_bDidSplit = FALSE;
	m_nSplitPage = 0;
	m_nSplitMode = 0;
	m_nSplitFirstPage = -1;
	m_pSplitPageObj = NULL;
}
CCropPageDlg::~CCropPageDlg()
{
	if (m_pSplitPageObj) {
		m_pSplitPageObj->Release();
		m_pSplitPageObj = NULL;
	}

}
void CCropPageDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDOK, m_btnOK);
	DDX_Control(pDX, IDCANCEL, m_btnCancel);
	DDX_Control(pDX, IDC_BUTTON_RESET, m_btnReset);
	DDX_Control(pDX, IDC_EDIT_MARGINTOP, m_edtTopMargin);
	DDX_Control(pDX, IDC_BTN_TOP_UP, m_btnTopUp);
	DDX_Control(pDX, IDC_BTN_TOP_DWON, m_btnTopDown);
	DDX_Control(pDX, IDC_EDIT_MARGINBOTTOM, m_edtBottomMargin);
	DDX_Control(pDX, IDC_BTN_BOTTOM_UP, m_btnBottomUp);
	DDX_Control(pDX, IDC_BTN_BOTTOM_DWON, m_btnBottomDown);
	DDX_Control(pDX, IDC_EDIT_MARGINLEFT, m_edtLeftMargin);
	DDX_Control(pDX, IDC_BTN_LEFT_UP, m_btnLeftUp);
	DDX_Control(pDX, IDC_BTN_LEFT_DWON, m_btnLeftDown);
	DDX_Control(pDX, IDC_EDIT_MARGINRIGHT, m_edtRightMargin);
	DDX_Control(pDX, IDC_BTN_RIGHT_UP, m_btnRightUp);
	DDX_Control(pDX, IDC_BTN_RIGHT_DWON, m_btnRightDown);
	DDX_Control(pDX, IDC_EDIT_RANGE, m_edtCustomRange);
	DDX_Control(pDX, IDC_PS_RB_CUR, m_rbCur);
	DDX_Control(pDX, IDC_PS_RB_ALL, m_rbAll);
	DDX_Control(pDX, IDC_PS_RB_ROWS, m_rbRows);
	DDX_Control(pDX, IDC_PS_RB_COLS, m_rbCols);
	DDX_Control(pDX, IDC_PS_RB_GRID, m_rbGrid);
	DDX_Control(pDX, IDC_PS_CHK_KEEP, m_chkKeep);
	DDX_Control(pDX, IDC_PS_BTN_RESET, m_btnSplitReset);
	DDX_Control(pDX, IDC_PS_BTN_PREV, m_btnPrevPage);
	DDX_Control(pDX, IDC_PS_BTN_NEXT, m_btnNextPage);
	
}

BEGIN_MESSAGE_MAP(CCropPageDlg, CDialogEx)




	ON_MESSAGE(UMSG_COMBO_SEL_CHANGE, OnSelchangeCombo)
	ON_BN_CLICKED(IDC_BUTTON_RESET, OnReset)
	ON_BN_CLICKED(IDC_BTN_TOP_UP, &CCropPageDlg::OnBnClickedBtnTopUp)
	ON_BN_CLICKED(IDC_BTN_TOP_DWON, &CCropPageDlg::OnBnClickedBtnTopDwon)
	ON_BN_CLICKED(IDC_BTN_LEFT_UP, &CCropPageDlg::OnBnClickedBtnLeftUp)
	ON_BN_CLICKED(IDC_BTN_LEFT_DWON, &CCropPageDlg::OnBnClickedBtnLeftDwon)
	ON_BN_CLICKED(IDC_BTN_BOTTOM_UP, &CCropPageDlg::OnBnClickedBtnBottomUp)
	ON_BN_CLICKED(IDC_BTN_BOTTOM_DWON, &CCropPageDlg::OnBnClickedBtnBottomDwon)
	ON_BN_CLICKED(IDC_BTN_RIGHT_UP, &CCropPageDlg::OnBnClickedBtnRightUp)
	ON_BN_CLICKED(IDC_BTN_RIGHT_DWON, &CCropPageDlg::OnBnClickedBtnRightDwon)
	ON_EN_CHANGE(IDC_EDIT_MARGINTOP, OnEditChange_PosTop)
	ON_EN_CHANGE(IDC_EDIT_MARGINBOTTOM, OnEditChange_PosBottom)
	ON_EN_CHANGE(IDC_EDIT_MARGINLEFT, OnEditChange_PosLeft)
	ON_EN_CHANGE(IDC_EDIT_MARGINRIGHT, OnEditChange_PosRight)
	
	ON_CBN_SELCHANGE(IDC_COMBO_UNIT, OnSelchangeUnit)
	ON_CBN_SELCHANGE(IDC_COMBO_CROP_SUBSET, OnSelchangeSubset)
	ON_WM_CTLCOLOR()
	ON_WM_PAINT()
	ON_WM_LBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_MESSAGE(WM_MOUSELEAVE, OnMouseLeave)
	ON_BN_CLICKED(IDC_PS_RB_ROWS, &CCropPageDlg::OnBnClickedSplitMode)
	ON_BN_CLICKED(IDC_PS_RB_COLS, &CCropPageDlg::OnBnClickedSplitMode)
	ON_BN_CLICKED(IDC_PS_RB_GRID, &CCropPageDlg::OnBnClickedSplitMode)
	ON_BN_CLICKED(IDC_PS_BTN_RESET, &CCropPageDlg::OnBnClickedSplitReset)
	ON_BN_CLICKED(IDC_PS_BTN_PREV, &CCropPageDlg::OnBnClickedSplitPage)
	ON_BN_CLICKED(IDC_PS_BTN_NEXT, &CCropPageDlg::OnBnClickedSplitPage)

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
static float _ChangUnit(float data, int nDstUnit, int nSrcUnit) {
	if (nDstUnit == nSrcUnit) {
		return data;
	}
	if (nDstUnit == IDS_UNIT_INCHES) {
		if (nSrcUnit == IDS_UNIT_CENTIMETERS) {
			return data / 2.54f;
		}
		else if (nSrcUnit == IDS_UNIT_MILLIMETERS) {
			return data / 25.4f;
		}
		else if (nSrcUnit == IDS_UNIT_PERCENT) {
			return data * 100 / 72.f;
		}
		else if (nSrcUnit == IDS_UNIT_PICAS) {
			return data / 6.f;
		}
		else if (nSrcUnit == IDS_UNIT_POINTS) {
			return data / 72.f;
		}
	}
	else if (nDstUnit == IDS_UNIT_CENTIMETERS) {

		if (nSrcUnit == IDS_UNIT_INCHES) {
			return data * 2.54f;
		}
		else if (nSrcUnit == IDS_UNIT_MILLIMETERS) {
			return data / 10.f;
		}
		else if (nSrcUnit == IDS_UNIT_PERCENT) {
			return data * 100 / 72.f * 2.54f;
		}
		else if (nSrcUnit == IDS_UNIT_PICAS) {
			return (data / 6.f) * 2.54f;
		}
		else if (nSrcUnit == IDS_UNIT_POINTS) {
			return (data * 2.54f)/ 72.f;
		}
	}
	else if (nDstUnit == IDS_UNIT_MILLIMETERS) {
		if (nSrcUnit == IDS_UNIT_INCHES) {
			return data * 25.4f;
		}
		else if (nSrcUnit == IDS_UNIT_CENTIMETERS) {
			return data * 10.f;
		}
		else if (nSrcUnit == IDS_UNIT_PERCENT) {
			return data * 100 / 72.f * 25.4f;
		}
		else if (nSrcUnit == IDS_UNIT_PICAS) {
			return (data / 6.f) * 25.4f;
		}
		else if (nSrcUnit == IDS_UNIT_POINTS) {
			return data / 72.f* 25.4f;
		}
	}
	else if (nDstUnit == IDS_UNIT_PICAS) {
		if (nSrcUnit == IDS_UNIT_INCHES) {
			return data * 6.f;
		}
		else if (nSrcUnit == IDS_UNIT_CENTIMETERS) {
			
			return (data / 2.54f) * 6.f;
		}
		else if (nSrcUnit == IDS_UNIT_PERCENT) {
			return (data * 100.f) / 72.f / 0.166f;
		}
		else if (nSrcUnit == IDS_UNIT_MILLIMETERS) {
		
			return (data * 6.f) / 25.4f;
		}
		else if (nSrcUnit == IDS_UNIT_POINTS) {
			return (data / 72.f) * 6.f;
		}
	}
	else if (nDstUnit == IDS_UNIT_POINTS) {
		if (nSrcUnit == IDS_UNIT_INCHES) {
			return data * 72.f;
		}
		else if (nSrcUnit == IDS_UNIT_CENTIMETERS) {
			return (data / 2.54f) * 72.f;
		}
		else if (nSrcUnit == IDS_UNIT_PERCENT) {
			return data * 100.f;
		}
		else if (nSrcUnit == IDS_UNIT_MILLIMETERS) {
			return (data / 25.4f) * 72.f;
		}
		else if (nSrcUnit == IDS_UNIT_PICAS) {
			return (data / 6.f) * 72.f;
		}
	}
	else if (nDstUnit == IDS_UNIT_PERCENT) {
		if (nSrcUnit == IDS_UNIT_INCHES) {
			return (data * 72.f) / 100.f;
		}
		else if (nSrcUnit == IDS_UNIT_CENTIMETERS) {
			return ((data / 2.54f) * 72.f) / 100.f;
		}
		else if (nSrcUnit == IDS_UNIT_PICAS) {
			return ((data / 6.f) * 72.f) / 100.f;
		}
		else if (nSrcUnit == IDS_UNIT_MILLIMETERS) {
			return ((data / 25.4f) * 72.f) / 100.f;
		}
		else if (nSrcUnit == IDS_UNIT_POINTS) {
			return data / 100.f;
		}
	}
	return data;
}
BOOL CCropPageDlg::OnInitDialog()
{
	theApp.EnableWindowRoundedCorners(GetSafeHwnd(), DWMWCP_ROUND_A);
	CDialogEx::OnInitDialog();

	m_fontTitleBar.CreateFont(22, 0, 0, 0, FW_BOLD, FALSE, FALSE, 0,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, FONT_MAIN_USED);
	m_fontBtn.CreateFont(20, 0, 0, 0, FW_NORMAL, FALSE, FALSE, 0,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, FONT_MAIN_USED);

	CSkinMgr::SetDlgOkCancelBtnsColor(&m_btnOK, &m_btnCancel);
	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	pSkinMgr->LoadDlgEditArrows();
	pSkinMgr->LoadCropDlgIcons(m_lsIcons);
	CAmdEdt_Edit* arrEdits[4] = { &m_edtTopMargin, &m_edtBottomMargin, &m_edtLeftMargin,&m_edtRightMargin };
	for (int i = 0; i < sizeof(arrEdits) / sizeof(CAmdEdt_Edit*); i++) {
		
		arrEdits[i]->SetVCenterText(FALSE);
		arrEdits[i]->SetHCenterText(FALSE);
	}
	m_edtCustomRange.SetVCenterText(FALSE);
	m_edtCustomRange.SetHCenterText(FALSE);
	
	for (int i = 0; i < 4; i++) {
		arrEdits[i]->SetParentDrawnBorder();
	}
	m_edtCustomRange.SetParentDrawnBorder();
	m_edtCustomRange.EnableWindow(FALSE);
	m_edtCustomRange.SetClrNC(pSkinMgr->m_clrDlgEditBgCold.ToCOLORREF(), pSkinMgr->m_clrDlgEditBgCold.ToCOLORREF());
	
	
	CAmdEdt_ImgBtn* arrUpDowns[8] = { &m_btnTopUp,&m_btnTopDown,&m_btnBottomUp, &m_btnBottomDown,
	&m_btnLeftUp,&m_btnLeftDown,&m_btnRightUp,&m_btnRightDown };
	for (int i = 0; i < sizeof(arrUpDowns) / sizeof(CAmdEdt_ImgBtn*); i++) {
		BOOL bUp = (i == 0 || i == 2 || i == 4 || i == 6);
		IPDF_DIBitmap* pBmp = bUp ? CSkinMgr::Get()->GetDlgEditUpArrowIcon() : CSkinMgr::Get()->GetDlgEditDownArrowIcon();
		arrUpDowns[i]->SetImgs(pBmp, NULL, NULL);
		arrUpDowns[i]->SetColors(RGB(255, 255, 255), RGB(216, 216, 216), RGB(192, 192, 192));
	}
	
	m_btnReset.SetBgClr(pSkinMgr->m_clrDlgBg.ToCOLORREF());
	m_btnReset.SetTextColors(RGB(157, 157, 157), RGB(147, 147, 147));
	m_btnReset.SetColors(pSkinMgr->m_clrDlgBg.ToCOLORREF(), 
		pSkinMgr->m_clrDlgBlockBg.ToCOLORREF(),
		pSkinMgr->m_clrDlgBlockBg.ToCOLORREF());
	m_btnReset.SetTitleFont(&m_fontBtn);
	m_btnReset.SetBmpSize(12, 12);
	m_btnReset.SetImgs(m_lsIcons[0], NULL, NULL);
	m_btnReset.ShowImgAndText(TRUE);

	
	CAmdEdt_RadioBtn* arrRadios[] = { &m_rbCur, &m_rbAll, &m_rbRows, &m_rbCols, &m_rbGrid };
	for (int i = 0; i < _countof(arrRadios); ++i) {
		arrRadios[i]->SetBgClr(pSkinMgr->m_clrDlgBg);
		arrRadios[i]->LoadColorsFromSkinMgr();
	}
	m_rbCur.AddSibling(&m_rbAll);
	m_rbAll.AddSibling(&m_rbCur);
	CAmdEdt_RadioBtn* arrMode[] = { &m_rbRows, &m_rbCols, &m_rbGrid };
	for (int i = 0; i < _countof(arrMode); ++i) {
		for (int j = 0; j < _countof(arrMode); ++j) {
			if (i != j) arrMode[i]->AddSibling(arrMode[j]);
		}
	}
	m_chkKeep.SetBgClr(pSkinMgr->m_clrDlgBg);
	m_chkKeep.LoadColorsFromSkinMgr();

	CAmdEdt_ImgBtn* arrSplitBtns[] = { &m_btnSplitReset, &m_btnPrevPage, &m_btnNextPage };
	for (int i = 0; i < _countof(arrSplitBtns); ++i) {
		CAmdEdt_ImgBtn* pBtn = arrSplitBtns[i];
		pBtn->SetBgClr(pSkinMgr->m_clrDlgBg.ToCOLORREF());
		pBtn->SetTextColors(pSkinMgr->m_clrText129.ToCOLORREF(), pSkinMgr->m_clrText91.ToCOLORREF());
		pBtn->SetColors(pSkinMgr->m_clrDlgBg.ToCOLORREF(),
			pSkinMgr->m_clrDlgBlockBg.ToCOLORREF(), pSkinMgr->m_clrDlgBlockBg.ToCOLORREF());
		pBtn->SetTitleFont(&m_fontBtn);
		pBtn->SetBmpSize(12, 12);
	}
	m_btnSplitReset.SetImgs(m_lsIcons[0], NULL, NULL);
	m_btnSplitReset.ShowImgAndText(TRUE);

	
	m_cmbUnits.CreateFromArea(IDC_COMBO_UNIT, IDC_STATIC_UNITCOMBOAREA, this);
	m_cmbPageRange.CreateFromArea(IDC_COMBO_PAGERANGE, IDC_STATIC_PAGERANGECOMBOAREA, this);
	m_cmbSubset.CreateFromArea(IDC_COMBO_CROP_SUBSET, IDC_STATIC_SUBSETCOMBOAREA, this);
	
	UINT unitIDs[] = {
		IDS_UNIT_INCHES,		
		IDS_UNIT_PERCENT,		
		IDS_UNIT_CENTIMETERS,	
		IDS_UNIT_MILLIMETERS,	
		IDS_UNIT_PICAS,			
		IDS_UNIT_POINTS			
	};
	for (int i = 0; i < sizeof(unitIDs) / sizeof(UINT); i++) {
		CString csUnit = CAmdEdt_LanguageMgr::LoadString("AmindPDF", unitIDs[i]);
		CAmdEdt_DropItem* pItem = m_cmbUnits.AddString(csUnit);
		pItem->SetItemData(unitIDs[i]);
	}
	m_cmbUnits.SetCurSel(0);

	UINT arrRangeIDs[] = {
		IDS_PRT_PAGERANGE_ALLPAGES,
		IDS_PRT_PAGERANGE_CURRENTPAGE,
		IDS_PRT_PAGERANGE_CUSTOMIZE
	};
	for (int i = 0; i < sizeof(arrRangeIDs) / sizeof(UINT); i++) {
		CString csSet = CAmdEdt_LanguageMgr::LoadString("AmindPDF", arrRangeIDs[i]);
		CAmdEdt_DropItem* pItem = m_cmbPageRange.AddString(csSet);
		pItem->SetItemData(arrRangeIDs[i]);
	}
	m_cmbPageRange.SetCurSel(1);
	m_edtCustomRange.EnableWindow(FALSE);

	UINT arrIDs[] = {
		IDS_SUBSET_ALL,
		IDS_SUBSET_EVEN,
		IDS_SUBSET_ODD
	};
	for (int i = 0; i < sizeof(arrIDs) / sizeof(UINT); i++) {
		CString csSet = CAmdEdt_LanguageMgr::LoadString("AmindPDF", arrIDs[i]);
		CAmdEdt_DropItem* pItem = m_cmbSubset.AddString(csSet);
		pItem->SetItemData(arrIDs[i]);
	}
	m_cmbSubset.SetCurSel(0);

	if (m_iPage < 0) {
		m_iPage = 0;
	}
	if (m_iPage >= m_pPDFDoc->GetPageCount()) {
		m_iPage = m_pPDFDoc->GetPageCount() - 1;
	}
	CString csPage;
	csPage.Format(L"%d,", m_iPage + 1);
	SetDlgItemText(IDC_EDIT_RANGE, csPage);





	m_wndPrevView.m_pPage = m_pPage;
	m_wndPrevView.Create(NULL, NULL, WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN, CRect(0, 0, 0, 0), this, 0);
	CRect rcView;
	GetDlgItem(IDC_PS_PREVIEW_CROP)->GetWindowRect(rcView);
	ScreenToClient(rcView);
	m_wndPrevView.MoveWindow(&rcView);
	

	if (m_pPage) {
		PDSDK_FloatRect rcMedia;
		m_pPage->GetMediaBox(&rcMedia);
		PDSDK_FloatRect rcCrop;
		m_pPage->GetCropBox(&rcCrop);
		if (rcCrop.Width() == 0.f || rcCrop.Height() == 0.f){
			rcCrop = rcMedia;
		}
		float top = rcMedia.top - rcCrop.top;
		float bottom = rcCrop.bottom - rcMedia.bottom;
		float left = rcCrop.left - rcMedia.left;
		float right = rcMedia.right - rcCrop.right;
		m_wndPrevView.SetMargin(top, bottom, left, right);

		m_nUnit = IDS_UNIT_INCHES;
		top /= 72.f;
		bottom /= 72.f;
		left /= 72.f;
		right /= 72.f;
		CString cs;
		cs.Format(L"%.2f", top);
		m_edtTopMargin.SetWindowText(cs);
		cs.Format(L"%.2f", bottom);
		m_edtBottomMargin.SetWindowText(cs);
		cs.Format(L"%.2f", left);
		m_edtLeftMargin.SetWindowText(cs);
		cs.Format(L"%.2f", right);
		m_edtRightMargin.SetWindowText(cs);
	}
	GetDlgItem(IDC_PS_PREVIEW_SPLIT)->ShowWindow(SW_HIDE);

	
	UINT uStcs[4] = { IDC_PS_GRP_CROP1, IDC_PS_GRP_CROP2, IDC_PS_GRP_RANGE, IDC_PS_GRP_SPLIT };
	int n = sizeof(uStcs) / sizeof(UINT);
	for (int i = 0; i < n; i++) {
		GetDlgItem(uStcs[i])->ShowWindow(SW_HIDE);
	}

	UINT uStcs2[8] = { IDC_STATIC_UNIT, IDC_STATIC_MTOP,
		IDC_STATIC_MBOTTOM,IDC_STATIC_MLEFT,IDC_STATIC_MRIGHT,
	IDC_STATIC_RANGE, IDC_STATIC_CROP_SUBSET,IDC_PS_TXT_CROPSIZE };
	n = sizeof(uStcs2) / sizeof(UINT);
	for (int i = 0; i < n; i++) {
		GetDlgItem(uStcs2[i])->ShowWindow(SW_HIDE);
	}

	m_bDidSplit = FALSE;
	m_nSplitPage = m_iPage;
	m_nSplitMode = 0;
	m_nSplitFirstPage = -1;
	m_pSplitPageObj = NULL;
	CreateSplitControls();
	CalcTabRects();
	SetPrimaryButtonText();
	SwitchTab(0);

	m_bInitdone = TRUE;
	return TRUE;
}
void CCropPageDlg::OnBnClickedBtnTopUp()
{
	NM_UPDOWN nm;
	nm.iDelta = 1;
	OnDeltaposMarginTop((NMHDR*)&nm, NULL);
}


void CCropPageDlg::OnBnClickedBtnTopDwon()
{
	NM_UPDOWN nm;
	nm.iDelta = -1;
	OnDeltaposMarginTop((NMHDR*)&nm, NULL);
}


void CCropPageDlg::OnBnClickedBtnLeftUp()
{
	NM_UPDOWN nm;
	nm.iDelta = 1;
	OnDeltaposMarginLeft((NMHDR*)&nm, NULL);
}


void CCropPageDlg::OnBnClickedBtnLeftDwon()
{
	NM_UPDOWN nm;
	nm.iDelta = -1;
	OnDeltaposMarginLeft((NMHDR*)&nm, NULL);
}


void CCropPageDlg::OnBnClickedBtnBottomUp()
{
	NM_UPDOWN nm;
	nm.iDelta = 1;
	OnDeltaposMarginBottom((NMHDR*)&nm, NULL);
}


void CCropPageDlg::OnBnClickedBtnBottomDwon()
{
	NM_UPDOWN nm;
	nm.iDelta = -1;
	OnDeltaposMarginBottom((NMHDR*)&nm, NULL);
}


void CCropPageDlg::OnBnClickedBtnRightUp()
{
	NM_UPDOWN nm;
	nm.iDelta = 1;
	OnDeltaposMarginRight((NMHDR*)&nm, NULL);
}


void CCropPageDlg::OnBnClickedBtnRightDwon()
{
	NM_UPDOWN nm;
	nm.iDelta = -1;
	OnDeltaposMarginRight((NMHDR*)&nm, NULL);
}
LRESULT CCropPageDlg::OnSelchangeCombo(WPARAM wParam, LPARAM lParam)
{
	int ctrlID = (int)wParam;
	switch (ctrlID) {
	case IDC_COMBO_UNIT:
		OnSelchangeUnit();
		break;
	case IDC_COMBO_PAGERANGE:
	{
		OnSelchangePageRange();
	}
	break;
	case IDC_COMBO_CROP_SUBSET:
	{
		OnSelchangeSubset();
	}
	break;
	case IDC_PS_CB_ROWS:
	case IDC_PS_CB_COLS:
	case IDC_PS_CB_GR:
	case IDC_PS_CB_GC:
		OnBnClickedSplitMode();
		break;
	
	
	default:
		break;
	}
	return 0;
}
void CCropPageDlg::OnOK()
{
	if (m_nTab == 1) {
		if (DoSplit()) {
			m_bDidSplit = TRUE;
			CDialogEx::OnOK();
		}
		return;
	}
	CAmdEdt_DropItem* pItem = m_cmbUnits.GetCurSel();
	if (pItem) {
		UINT uID = (UINT)m_cmbUnits.GetItemData(pItem);
		CString cs;
		m_edtTopMargin.GetWindowText(cs);
		float top = _wtof(cs);
		m_edtBottomMargin.GetWindowText(cs);
		float bottom = _wtof(cs);
		m_edtLeftMargin.GetWindowText(cs);
		float left = _wtof(cs);
		m_edtRightMargin.GetWindowText(cs);
		float right = _wtof(cs);

		m_Top = top;
		m_Bottom = bottom;
		m_Right = right;
		m_Left = left;
		if (uID != IDS_UNIT_INCHES) {
			m_Top = _ChangUnit(m_Top, IDS_UNIT_INCHES, uID);
			m_Bottom = _ChangUnit(m_Bottom, IDS_UNIT_INCHES, uID);
			m_Right = _ChangUnit(m_Right, IDS_UNIT_INCHES, uID);
			m_Left = _ChangUnit(m_Left, IDS_UNIT_INCHES, uID);
		}
		m_Top *= 72.f;
		m_Bottom *= 72.f;
		m_Right *= 72.f;
		m_Left *= 72.f;
	}

	
	GetSubsetPages(m_arrPages);
	
	CDialogEx::OnOK();
}
void CCropPageDlg::OnCancel()
{
	CDialogEx::OnCancel();
}
void CCropPageDlg::DrawSpinBound(CDC* pDC, CAmdEdt_Edit& edt, CAmdEdt_ImgBtn& btn)
{
	CRect rcR, rcUp;
	edt.GetWindowRect(&rcR);
	btn.GetWindowRect(&rcUp);
	ScreenToClient(&rcR);
	ScreenToClient(&rcUp);
	CRect rcBound = rcR;
	rcBound.right = rcUp.right;
	rcBound.InflateRect(2, 2);
	pDC->FillSolidRect(&rcBound, CSkinMgr::Get()->m_clrDlgBg.ToCOLORREF());
	{
		CRgn rgn;
		rgn.CreateRoundRectRgn(rcBound.left, rcBound.top, rcBound.right, rcBound.bottom, 6, 6);
		CBrush br;
		br.CreateSolidBrush(CSkinMgr::Get()->m_clrDlgEditBg.ToCOLORREF());
		pDC->FillRgn(&rgn, &br);
		br.DeleteObject();
		rgn.DeleteObject();

		CBrush* pOldBr = (CBrush*)pDC->SelectStockObject(NULL_BRUSH);
		CPen pen;
		pen.CreatePen(PS_SOLID, 1, CSkinMgr::Get()->m_clrDlgEditBorder.ToCOLORREF());
		CPen* pOldPen = pDC->SelectObject(&pen);
		pDC->RoundRect(&rcBound, CPoint(6, 6));
		pDC->SelectObject(pOldPen);
		pDC->SelectObject(pOldBr);
	}
}
void CCropPageDlg::CalcTabRects()
{
	
	CRect rcStrip(0, 24, 140, 46);
	MapDialogRect(&rcStrip);
	CRect rcClient;
	GetClientRect(&rcClient);
	int x = (rcClient.Width() - rcStrip.Width()) / 2;
	if (x < 0) x = 0;
	rcStrip.OffsetRect(x, 0);
	m_rcTabCrop = rcStrip;
	m_rcTabCrop.right = rcStrip.left + rcStrip.Width() / 2;
	m_rcTabSplit = rcStrip;
	m_rcTabSplit.left = m_rcTabCrop.right;
}

void CCropPageDlg::SetPrimaryButtonText()
{
	CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF",
		m_nTab == 0 ? IDS_PS_APPLY_CROP : IDS_PS_APPLY_SPLIT);
	SetDlgItemText(IDOK, cs);
}

void CCropPageDlg::SwitchTab(int nTab)
{
	m_nTab = nTab;
	const BOOL bCrop = (nTab == 0);

	CWnd* pCrop[] = { &m_edtTopMargin, &m_edtBottomMargin, &m_edtLeftMargin, &m_edtRightMargin,
		&m_btnTopUp, &m_btnTopDown, &m_btnBottomUp, &m_btnBottomDown,
		&m_btnLeftUp, &m_btnLeftDown, &m_btnRightUp, &m_btnRightDown,
		&m_btnReset, &m_cmbUnits, &m_cmbPageRange, &m_edtCustomRange, &m_cmbSubset };
	for (int i = 0; i < _countof(pCrop); ++i)
		pCrop[i]->ShowWindow(bCrop ? SW_SHOW : SW_HIDE);

	UINT uCropStc[] = { IDC_STATIC_UNIT, IDC_STATIC_MTOP, IDC_STATIC_MBOTTOM,
		IDC_STATIC_MLEFT, IDC_STATIC_MRIGHT, IDC_STATIC_RANGE,
		IDC_STATIC_CROP_SUBSET, IDC_PS_TXT_CROPSIZE, IDC_PS_TXT_CROPHINT };
	for (int i = 0; i < _countof(uCropStc); ++i)
		if (CWnd* p = GetDlgItem(uCropStc[i])) p->ShowWindow(bCrop ? SW_SHOW : SW_HIDE);

	CWnd* pSplit[] = { &m_rbCur, &m_rbAll, &m_rbRows, &m_rbCols, &m_rbGrid,
		&m_chkKeep, &m_cmbRows, &m_cmbCols, &m_cmbGr, &m_cmbGc,
		&m_btnSplitReset, &m_btnPrevPage, &m_btnNextPage };
	for (int i = 0; i < _countof(pSplit); ++i)
		pSplit[i]->ShowWindow(!bCrop ? SW_SHOW : SW_HIDE);

	UINT uSplitStc[] = { IDC_PS_TXT_PAGE, IDC_PS_TXT_H, IDC_PS_TXT_V,
		IDC_PS_TXT_RESULT, IDC_PS_TXT_NOTE, IDC_PS_TXT_X,
		IDC_PS_AREA_ROWS, IDC_PS_AREA_COLS, IDC_PS_AREA_GR, IDC_PS_AREA_GC };
	for (int i = 0; i < _countof(uSplitStc); ++i)
		if (CWnd* p = GetDlgItem(uSplitStc[i])) p->ShowWindow(!bCrop ? SW_SHOW : SW_HIDE);

	m_wndPrevView.ShowWindow(SW_SHOW);
	if (bCrop) {
		m_wndPrevView.SetSplitMode(FALSE);
		m_wndPrevView.ReloadPage(m_pPage);
	}
	else {
		LoadSplitPage();
		m_wndPrevView.SetSplitMode(TRUE);
		ApplySplitMode();
	}
	m_wndPrevView.Invalidate(FALSE);

	SetPrimaryButtonText();
	Invalidate(FALSE);
}

void CCropPageDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
	if (m_rcTabCrop.PtInRect(point)) { SwitchTab(0); return; }
	if (m_rcTabSplit.PtInRect(point)) { SwitchTab(1); return; }
	CDialogEx::OnLButtonDown(nFlags, point);
}
void CCropPageDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	int nHover = -1;
	if (m_rcTabCrop.PtInRect(point)) nHover = 0;
	else if (m_rcTabSplit.PtInRect(point)) nHover = 1;
	if (nHover != m_nTabHover) {
		m_nTabHover = nHover;
		Invalidate(FALSE);
	}
	if (!m_bTabTracking) {
		TRACKMOUSEEVENT tme = { 0 };
		tme.cbSize = sizeof(tme);
		tme.hwndTrack = m_hWnd;
		tme.dwFlags = TME_LEAVE;
		m_bTabTracking = _TrackMouseEvent(&tme) ? TRUE : FALSE;
	}
	CDialogEx::OnMouseMove(nFlags, point);
}
LRESULT CCropPageDlg::OnMouseLeave(WPARAM, LPARAM)
{
	m_bTabTracking = FALSE;
	if (m_nTabHover != -1) {
		m_nTabHover = -1;
		Invalidate(FALSE);
	}
	return 0;
}

void CCropPageDlg::OnPaint()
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
	
	UINT uStcs[4] = { IDC_PS_GRP_CROP1, IDC_PS_GRP_CROP2, IDC_PS_GRP_RANGE, IDC_PS_GRP_SPLIT };
	int n = sizeof(uStcs) / sizeof(UINT);
	for (int i = 0; i < n; i++) {
		if ((i < 2) != (m_nTab == 0)) continue;   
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

	UINT uStcs2[8] = { IDC_STATIC_UNIT, IDC_STATIC_MTOP,
		IDC_STATIC_MBOTTOM,IDC_STATIC_MLEFT,IDC_STATIC_MRIGHT,
	IDC_STATIC_RANGE, IDC_STATIC_CROP_SUBSET,IDC_PS_TXT_CROPSIZE };
	n = sizeof(uStcs2) / sizeof(UINT);
	for (int i = 0; m_nTab == 0 && i < n; i++) {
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
		CString csTab[2] = {
			CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PS_TAB_CROP),
			CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PS_TAB_SPLIT) };
		CRect rcTab[2] = { m_rcTabCrop, m_rcTabSplit };
		CRect rcAll = m_rcTabCrop;
		rcAll.right = m_rcTabSplit.right;
		CSkinMgr::DrawRoundRect(g, rcAll, 12, 2,
			pSkinMgr->m_clrProtectDlgBtnBorderNormal, TRUE, pSkinMgr->m_clrDlgBg);
		for (int i = 0; i < 2; ++i) {
			BOOL bSel = (i == m_nTab);
			if (bSel) {
				CSkinMgr::DrawRoundRect(g, rcTab[i], 12, 2,
					pSkinMgr->m_clrProtectDlgBtnBorderNormal, TRUE, pSkinMgr->m_clrProtectDlgBtnSel);
			}
			else if (i == m_nTabHover) {
				CSkinMgr::DrawRoundRect(g, rcTab[i], 12, 2,
					pSkinMgr->m_clrProtectDlgBtnBorderNormal, TRUE, pSkinMgr->m_clrProtectDlgBtnHov);
			}
			RectF rf; rf.X = (float)rcTab[i].left; rf.Width = (float)rcTab[i].Width();
			rf.Y = (float)rcTab[i].top; rf.Height = (float)rcTab[i].Height();
			Gdiplus::Color clrTabText = bSel ? Gdiplus::Color(255, 255, 255)
				: (i == m_nTabHover ? pSkinMgr->m_clrText36
					: pSkinMgr->m_clrProtectPaneTitleText);
			CSkinMgr::DrawText(g, csTab[i], rf, TRUE, TRUE, TRUE,
				clrTabText, pSkinMgr->m_csFontMain,
				pSkinMgr->m_fProtectPaneBtnTitleFontSize,
				bSel ? FontStyleBold : FontStyleRegular);
		}
	}

	
	
	CRect rcView;
	GetDlgItem(IDC_PS_PREVIEW_CROP)->GetWindowRect(&rcView);
	ScreenToClient(&rcView);
	
	CSkinMgr::DrawRoundRect(g, rcView, 6, 1,
		pSkinMgr->m_clrDlgBlockBorder, TRUE, pSkinMgr->m_clrDlgBlockBg);
	
	{
		int y = rcClient.top;
		CSkinMgr::DrawLine(g, pSkinMgr->m_clrDlgTitleSep, 2, rcClient.left, y, rcClient.right, y);
	}
	if (m_nTab == 0) {
		DrawSpinBound(&memDC, m_edtTopMargin, m_btnTopUp);
		DrawSpinBound(&memDC, m_edtBottomMargin, m_btnBottomUp);
		DrawSpinBound(&memDC, m_edtLeftMargin, m_btnLeftUp);
		DrawSpinBound(&memDC, m_edtRightMargin, m_btnRightUp);

		
		CRect rc;
		m_edtCustomRange.GetWindowRect(&rc);
		ScreenToClient(&rc);
		rc.InflateRect(2, 2);
		CSkinMgr::FilleRect(g, rc, pSkinMgr->m_clrDlgBg);
		CSkinMgr::DrawRoundRect(g, rc, 6, 1, pSkinMgr->m_clrDlgEditBorder,
			!m_edtCustomRange.IsWindowEnabled(), pSkinMgr->m_clrDlgEditBgCold);
	}

	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	memBmp.DeleteObject();
	memDC.DeleteDC();
}

void CCropPageDlg::OnDestroy()
{
	if (m_hBgBrush) {
		::DeleteObject(m_hBgBrush);
		m_hBgBrush = NULL;
	}
	if (m_fontTitleBar.GetSafeHandle()) {
		m_fontTitleBar.DeleteObject();
	}
	if (m_fontBtn.GetSafeHandle()) {
		m_fontBtn.DeleteObject();
	}
	m_wndPrevView.DestroyWindow();
	int n = m_lsIcons.GetSize();
	for (int i = 0; i < n; i++) {
		IPDF_DIBitmap* p = m_lsIcons[i];
		p->Release();
	}
	CDialogEx::OnDestroy();
}
void CCropPageDlg::OnEditChange_PosTop()
{
	NotifyPrevViewMargins();
}
void CCropPageDlg::OnDeltaposMarginTop(NMHDR* pNMHDR, LRESULT* pResult)
{
	if (!m_bInitdone)	return;
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	CString cs;
	m_edtTopMargin.GetWindowText(cs);
	float top = _wtof(cs);

	top += (pNMUpDown->iDelta)*0.5f;
	if (top < 0) {
		top = 0;
	}
	CString csV;
	csV.Format(L"%.2f", top);
	m_edtTopMargin.SetWindowText(csV);
	
	NotifyPrevViewMargins();
}
void CCropPageDlg::OnEditChange_PosBottom()
{
	NotifyPrevViewMargins();
}
void CCropPageDlg::OnDeltaposMarginBottom(NMHDR* pNMHDR, LRESULT* pResult)
{
	if (!m_bInitdone)	return;
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	CString cs;
	m_edtBottomMargin.GetWindowText(cs);
	float bottom = _wtof(cs);
	bottom += (pNMUpDown->iDelta)*0.5f;
	if (bottom < 0) {
		bottom = 0;
	}
	CString csV;
	csV.Format(L"%.2f", bottom);
	m_edtBottomMargin.SetWindowText(csV);
	NotifyPrevViewMargins();
}
void CCropPageDlg::OnEditChange_PosLeft()
{
	NotifyPrevViewMargins();
}
void CCropPageDlg::OnDeltaposMarginLeft(NMHDR* pNMHDR, LRESULT* pResult)
{
	if (!m_bInitdone)	return;
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	CString cs;
	m_edtLeftMargin.GetWindowText(cs);
	float left = _wtof(cs);
	left += (pNMUpDown->iDelta)*0.5f;
	if (left < 0) {
		left = 0;

	}
	CString csV;
	csV.Format(L"%.2f", left);
	m_edtLeftMargin.SetWindowText(csV);

	NotifyPrevViewMargins();
}
void CCropPageDlg::OnEditChange_PosRight()
{
	NotifyPrevViewMargins();
}
void CCropPageDlg::OnDeltaposMarginRight(NMHDR* pNMHDR, LRESULT* pResult)
{
	if (!m_bInitdone)	return;
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	CString cs;
	m_edtRightMargin.GetWindowText(cs);
	float right = _wtof(cs);
	right += (pNMUpDown->iDelta)*0.5f;
	if (right < 0) {
		right = 0;
	}
	CString csV;
	csV.Format(L"%.2f", right);
	m_edtRightMargin.SetWindowText(csV);
	NotifyPrevViewMargins();
}


void CCropPageDlg::OnSelchangeUnit()
{
	int nLastUnit = m_nUnit;
	CAmdEdt_DropItem* pItem = m_cmbUnits.GetCurSel();
	if (pItem) {
		UINT uID = (UINT)m_cmbUnits.GetItemData(pItem);
		if (uID == m_nUnit) {
			return;
		}

		CString cs;
		m_edtTopMargin.GetWindowText(cs);
		float top = _wtof(cs);
		m_edtBottomMargin.GetWindowText(cs);
		float bottom = _wtof(cs);
		m_edtLeftMargin.GetWindowText(cs);
		float left = _wtof(cs);
		m_edtRightMargin.GetWindowText(cs);
		float right = _wtof(cs);

		top = _ChangUnit(top, uID, nLastUnit);
		bottom = _ChangUnit(bottom, uID, nLastUnit);
		right = _ChangUnit(right, uID, nLastUnit);
		left = _ChangUnit(left, uID, nLastUnit);
		m_nUnit = uID;

		cs.Format(L"%.2f", top);
		m_edtTopMargin.SetWindowText(cs);
		cs.Format(L"%.2f", bottom);
		m_edtBottomMargin.SetWindowText(cs);
		cs.Format(L"%.2f", left);
		m_edtLeftMargin.SetWindowText(cs);
		cs.Format(L"%.2f", right);
		m_edtRightMargin.SetWindowText(cs);
	}
	

	
}
void CCropPageDlg::GetSubsetPages(CUIntArray& arrPages)
{
	CAmdEdt_DropItem* pItem = m_cmbPageRange.GetCurSel();
	if (pItem) {
		UINT u = m_cmbPageRange.GetItemData(pItem);
		if (IDS_PRT_PAGERANGE_ALLPAGES == u) {
			for (int i = 1; i <= m_pPDFDoc->GetPageCount(); i++) {
				if (m_nSubset == IDS_SUBSET_EVEN) {
					if (i % 2 == 0) {
						arrPages.Add(i - 1);
					}
				}
				else if (m_nSubset == IDS_SUBSET_ODD)
				{
					if (i % 2 != 0) {
						arrPages.Add(i - 1);
					}
				}
				else {
					arrPages.Add(i - 1);
				}
			}
		}else if(IDS_PRT_PAGERANGE_CURRENTPAGE == u 
			|| IDS_PRT_PAGERANGE_CUSTOMIZE == u){
			CString csRanges;
			GetDlgItemText(IDC_EDIT_RANGE, csRanges);
			if (0 == csRanges.Compare(L"e.g.(1,3,5,7-10)")) {
				return;
			}
			int flag = 0;
			for (int j = 0; j < csRanges.GetLength(); j++)
			{
				if (csRanges.GetAt(j) == ',')
				{
					CString str = csRanges.Mid(flag, j - flag);
					flag = j + 1;
					int iPage = _wtoi(str);
					if (m_nSubset == IDS_SUBSET_EVEN) {
						if (iPage % 2 == 0) {
							arrPages.Add(iPage - 1);
						}
					}
					else if (m_nSubset == IDS_SUBSET_ODD)
					{
						if (iPage % 2 != 0) {
							arrPages.Add(iPage - 1);
						}
					}
					else {
						arrPages.Add(iPage - 1);
					}
				}
				if (j == csRanges.GetLength() - 1)
				{
					if (csRanges.GetAt(j) != ',')
					{
						CString str1 = csRanges.Mid(flag, j - flag + 1);
						int iPage = _wtoi(str1);
						if (m_nSubset == IDS_SUBSET_EVEN) {
							if (iPage % 2 == 0) {
								arrPages.Add(iPage - 1);
							}
						}
						else if (m_nSubset == IDS_SUBSET_ODD)
						{
							if (iPage % 2 != 0) {
								arrPages.Add(iPage - 1);
							}
						}
						else {
							arrPages.Add(iPage - 1);
						}
					}
				}
			}
		}
		
	}
	
}
void CCropPageDlg::OnSelchangeSubset()
{
	CAmdEdt_DropItem* pItem = m_cmbSubset.GetCurSel();
	if (pItem) {
		m_nSubset = m_cmbSubset.GetItemData(pItem);
	}
}
void CCropPageDlg::OnSelchangePageRange()
{
	CString cs;
	CAmdEdt_DropItem* pItem = m_cmbPageRange.GetCurSel();
	if (pItem) {
		BOOL bEnable = FALSE;
		UINT u = (UINT)m_cmbPageRange.GetItemData(pItem);
		switch (u)
		{
		case IDS_PRT_PAGERANGE_ALLPAGES:
		{
			
			int n = m_pPDFDoc->GetPageCount();
			cs.Format(L"%d - %d", m_iPage + 1, n);
		}
		break;
		case IDS_PRT_PAGERANGE_CURRENTPAGE:
		{
			
			cs.Format(L"%d,", m_iPage + 1);
		}
			break;
		case IDS_PRT_PAGERANGE_CUSTOMIZE:
		{
			
			cs = L"e.g.(1,3,5,7-10)";
			bEnable = TRUE;
		}
			break;
		default:
			break;
		}
		SetDlgItemText(IDC_EDIT_RANGE, cs);
		m_edtCustomRange.EnableWindow(bEnable);
		m_edtCustomRange.SetClrNC( CSkinMgr::Get()->m_clrDlgBg.ToCOLORREF()
			, CSkinMgr::Get()->m_clrDlgEditBgCold.ToCOLORREF());
	}
}
void CCropPageDlg::OnReset()
{
	





	CString cs = L"0";
	m_edtTopMargin.SetWindowText(cs);
	m_edtBottomMargin.SetWindowText(cs);
	m_edtLeftMargin.SetWindowText(cs);
	m_edtRightMargin.SetWindowText(cs);
	
	m_wndPrevView.SetMargin(0, 0, 0, 0);

}

void CCropPageDlg::UpdateMargins(float top, float bottom, float left, float right)
{
	top /= 72.f;
	bottom /= 72.f;
	left /= 72.f;
	right /= 72.f;

	if (m_nUnit != IDS_UNIT_INCHES) {
		top = _ChangUnit(top, m_nUnit, IDS_UNIT_INCHES);
		bottom = _ChangUnit(bottom, m_nUnit, IDS_UNIT_INCHES);
		left = _ChangUnit(left, m_nUnit, IDS_UNIT_INCHES);
		right = _ChangUnit(right, m_nUnit, IDS_UNIT_INCHES);
	}

	
	CString cs;
	cs.Format(L"%.2f", top);
	m_edtTopMargin.SetWindowText(cs);
	cs.Format(L"%.2f", bottom);
	m_edtBottomMargin.SetWindowText(cs);
	cs.Format(L"%.2f", left);
	m_edtLeftMargin.SetWindowText(cs);
	cs.Format(L"%.2f", right);
	m_edtRightMargin.SetWindowText(cs);
}

void CCropPageDlg::NotifyPrevViewMargins()
{
	if (!m_bInitdone)	
		return;
	CString cs;
	m_edtTopMargin.GetWindowText(cs);
	float top = _wtof(cs);
	m_edtBottomMargin.GetWindowText(cs);
	float bottom = _wtof(cs);
	m_edtLeftMargin.GetWindowText(cs);
	float left = _wtof(cs);
	m_edtRightMargin.GetWindowText(cs);
	float right = _wtof(cs);
	if (m_nUnit != IDS_UNIT_INCHES) {
		top = _ChangUnit(top, IDS_UNIT_INCHES, m_nUnit);
		bottom = _ChangUnit(bottom, IDS_UNIT_INCHES, m_nUnit);
		left = _ChangUnit(left, IDS_UNIT_INCHES, m_nUnit);
		right = _ChangUnit(right, IDS_UNIT_INCHES, m_nUnit);
	}
	top *= 72.f;
	bottom *= 72.f;
	left *= 72.f;
	right *= 72.f;
	m_wndPrevView.SetMargin(top, bottom, left, right);

	
	float w = 0; float h = 0;
	m_wndPrevView.GetCropSize(w, h);
	float w2 = _ChangUnit(w, m_nUnit, IDS_UNIT_POINTS);
	float h2 = _ChangUnit(h, m_nUnit, IDS_UNIT_POINTS);
	CString csSize;
	csSize.Format(L"  %.2f ¡Á %.2f ", w2, h2);
	CString csUnit = CAmdEdt_LanguageMgr::LoadString("AmindPDF", m_nUnit);
	csSize += csUnit;

	CString csStc;
	GetDlgItemText(IDC_PS_TXT_CROPSIZE, csStc);
	if (!csStc.IsEmpty()) {
		int nPos = csStc.ReverseFind(L':');
		if (nPos > 0) {
			CString csNew = csStc.Left(nPos + 1);
			csNew += csSize;
			SetDlgItemText(IDC_PS_TXT_CROPSIZE, csNew);

			CRect rc;
			GetDlgItem(IDC_PS_TXT_CROPSIZE)->GetWindowRect(&rc);
			ScreenToClient(&rc);
			rc.InflateRect(2, 2);
			InvalidateRect(&rc);
		}
		
	}
}

HBRUSH CCropPageDlg::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
{
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CRect rcClient;
	pWnd->GetClientRect(rcClient);
	if (nCtlColor == CTLCOLOR_STATIC) {
		pDC->SetTextColor(pSkinMgr->m_clrText91.ToCOLORREF());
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
LRESULT CCropPageDlg::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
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
void CCropPageDlg::OnNcPaint()
{
	
	CWindowDC dc(this);
	CSkinMgr* pSkinMgr = CSkinMgr::Get();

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
		CBrush* pOldBr = (CBrush*)MemDC.SelectStockObject(NULL_BRUSH);
		CPen pen;
		pen.CreatePen(PS_SOLID, 1, CSkinMgr::Get()->m_clrDlgBlockBorder.ToCOLORREF());
		CPen* pOldPen = MemDC.SelectObject(&pen);
		MemDC.RoundRect(&rcWindow, CPoint(6, 6));
		MemDC.SelectObject(pOldPen);
		MemDC.SelectObject(pOldBr);
		pen.DeleteObject();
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

void CCropPageDlg::OnNcCalcSize(BOOL bCalcValidRects, NCCALCSIZE_PARAMS* lpncsp)
{
	

	if (bCalcValidRects) {

		CRect& rc = (CRect&)lpncsp->rgrc[0];
		rc.top += m_nTitleHeight;
		
		
		
		rc.left += m_nFrameWidth;
		rc.bottom -= m_nFrameWidth;
		rc.right -= m_nFrameWidth;
	}

}
LRESULT CCropPageDlg::OnNcHitTest(CPoint point)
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



BOOL CCropPageDlg::OnNcActivate(BOOL bActive)
{
	OnNcPaint();
	return TRUE;
}

void CCropPageDlg::OnNcLButtonDblClk(UINT nHitTest, CPoint point)
{

}

void CCropPageDlg::OnNcLButtonDown(UINT nHitTest, CPoint point)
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

void CCropPageDlg::OnNcLButtonUp(UINT nHitTest, CPoint point)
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
void CCropPageDlg::OnNcRButtonDown(UINT nHitTest, CPoint point)
{
	CRect rtButton;
	CRect rcWindow;
	GetWindowRect(&rcWindow);
	CPoint pt = point;
	pt.x -= rcWindow.left;
	pt.y -= rcWindow.top;

	CDialogEx::OnNcRButtonDown(nHitTest, point);
}
void CCropPageDlg::OnNcRButtonUp(UINT nHitTest, CPoint point)
{
	CDialogEx::OnNcRButtonUp(nHitTest, point);
}
void CCropPageDlg::OnNcMouseMove(UINT nHitTest, CPoint point)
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

void CCropPageDlg::OnNcMouseHover(UINT nFlags, CPoint point)
{
	m_bNCHovering = TRUE;
}

void CCropPageDlg::OnNcMouseLeave()
{
	m_bNCTracking = FALSE;
	m_bNCHovering = FALSE;
	m_bNcLBtnDown = FALSE;

	m_bHoverCloseBtn = FALSE;
	OnNcPaint();
}


BOOL CCropPageDlg::OnNcCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (!CDialogEx::OnNcCreate(lpCreateStruct))
		return FALSE;
	InitTitleBar();

	return TRUE;
}
void CCropPageDlg::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);
	if (nType != SIZE_MINIMIZED && nType != SIZE_MAXHIDE) {
		










	}

	if (nType == SIZE_MAXIMIZED ||
		nType == SIZE_RESTORED) {
		OnNcPaint();
	}
}
void CCropPageDlg::InitTitleBar()
{
	m_nTitleHeight = 50;
	m_nFrameWidth = ::GetSystemMetrics(SM_CXFRAME);
	m_bNCHovering = FALSE;
	m_bNCTracking = FALSE;
	m_bNcLBtnDown = FALSE;
	
}

BOOL CCropPageDlg::PreTranslateMessage(MSG* pMsg)
{
	
	



























	if (WM_SYSKEYDOWN == pMsg->message && pMsg->wParam == VK_MENU) {
		return TRUE;
	}
	return CDialogEx::PreTranslateMessage(pMsg);
}




void CCropPageDlg::CreateSplitControls()
{
	m_cmbRows.CreateFromArea(IDC_PS_CB_ROWS, IDC_PS_AREA_ROWS, this);
	m_cmbCols.CreateFromArea(IDC_PS_CB_COLS, IDC_PS_AREA_COLS, this);
	m_cmbGr.CreateFromArea(IDC_PS_CB_GR, IDC_PS_AREA_GR, this);
	m_cmbGc.CreateFromArea(IDC_PS_CB_GC, IDC_PS_AREA_GC, this);

	CAmdEdt_ComboBox* arr[] = { &m_cmbRows, &m_cmbCols, &m_cmbGr, &m_cmbGc };
	for (int c = 0; c < _countof(arr); ++c) {
		for (int i = 2; i <= 8; ++i) {
			CString cs; cs.Format(L"%d", i);
			CAmdEdt_DropItem* pItem = arr[c]->AddString(cs);
			pItem->SetItemData(i);
		}
		arr[c]->SetCurSel(0);   
	}

	m_rbCur.SetCheck(BST_CHECKED);
	m_rbRows.SetCheck(BST_CHECKED);
	m_chkKeep.SetCheck(BST_UNCHECKED);

}

void CCropPageDlg::LoadSplitPage()
{
	if (m_pSplitPageObj) {
		m_pSplitPageObj->Release();
		m_pSplitPageObj = NULL;
	}
	if (m_pPDFDoc && m_nSplitPage >= 0 && m_nSplitPage < m_pPDFDoc->GetPageCount()) {
		m_pSplitPageObj = m_pPDFDoc->GetPage(m_nSplitPage);
	}
	m_wndPrevView.ReloadPage(m_pSplitPageObj);
	CString cs; cs.Format(L"%d / %d", m_nSplitPage + 1, m_pPDFDoc ? m_pPDFDoc->GetPageCount() : 0);
	SetDlgItemText(IDC_PS_TXT_PAGE, cs);
}

void CCropPageDlg::ApplySplitMode()
{
	
	if (!m_bInitdone) return;
	int nRows = 1, nCols = 1;
	CAmdEdt_DropItem* p = NULL;
	if (m_rbGrid.GetCheck() == BST_CHECKED) {
		p = m_cmbGr.GetCurSel(); nRows = p ? (int)p->GetItemData() : 2;
		p = m_cmbGc.GetCurSel(); nCols = p ? (int)p->GetItemData() : 2;
		m_nSplitMode = 2;
	}
	else if (m_rbCols.GetCheck() == BST_CHECKED) {
		p = m_cmbCols.GetCurSel(); nCols = p ? (int)p->GetItemData() : 2;
		m_nSplitMode = 1;
	}
	else {
		p = m_cmbRows.GetCurSel(); nRows = p ? (int)p->GetItemData() : 2;
		m_nSplitMode = 0;
	}

	
	m_cmbRows.EnableWindow(m_nSplitMode == 0);
	m_cmbCols.EnableWindow(m_nSplitMode == 1);
	m_cmbGr.EnableWindow(m_nSplitMode == 2);
	m_cmbGc.EnableWindow(m_nSplitMode == 2);

	m_wndPrevView.ResetSplit(nRows, nCols);
	UpdateSplitLabels();
}

void CCropPageDlg::UpdateSplitLabels()
{
	AmdSplitModel& m = m_wndPrevView.Split();
	CString cs;
	cs.Format(L"H: %d", m.nH);
	SetDlgItemText(IDC_PS_TXT_H, cs);
	cs.Format(L"V: %d", m.nV);
	SetDlgItemText(IDC_PS_TXT_V, cs);
	cs.Format(L"=> %d pages", m.Blocks());
	SetDlgItemText(IDC_PS_TXT_RESULT, cs);

	CString csNote = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PS_TXT_NOTE);
	SetDlgItemText(IDC_PS_TXT_NOTE, csNote);
}

void CCropPageDlg::OnSplitChanged()
{
	UpdateSplitLabels();
}

void CCropPageDlg::OnBnClickedSplitMode()
{
	ApplySplitMode();
}

void CCropPageDlg::OnBnClickedSplitReset()
{
	if (m_nSplitMode == 2) m_rbRows.SetCheck(BST_CHECKED);
	ApplySplitMode();
}

void CCropPageDlg::OnBnClickedSplitPage()
{
	int nCount = m_pPDFDoc ? m_pPDFDoc->GetPageCount() : 0;
	CWnd* pBtn = GetFocus();
	if (pBtn && pBtn->GetDlgCtrlID() == IDC_PS_BTN_PREV) {
		if (m_nSplitPage > 0) --m_nSplitPage;
	}
	else {
		if (m_nSplitPage + 1 < nCount) ++m_nSplitPage;
	}
	LoadSplitPage();
	m_wndPrevView.Invalidate(FALSE);
	UpdateSplitLabels();
}


BOOL CCropPageDlg::DoSplit()
{
	AmdSplitModel& m = m_wndPrevView.Split();
	if (m.Blocks() <= 1) {
		AfxMessageBox(CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PS_MSG_NOSPLIT));
		return FALSE;
	}
	iAmdEdt_Document* pDoc = theApp.GetCurDoc();
	if (!pDoc) return FALSE;

	IPDF_Document* pPDDoc = pDoc->GetPDDoc();
	if (!pPDDoc) return FALSE;
	const int nPages = pPDDoc->GetPageCount();

	const BOOL bAll = (m_rbAll.GetCheck() == BST_CHECKED);
	const BOOL bKeep = (m_chkKeep.GetCheck() == BST_CHECKED);

	CUIntArray targets;
	if (bAll) {
		for (int i = 0; i < nPages; ++i) {
			targets.Add(i);
		}
	}
	else {
		if (m_nSplitPage < 0 || m_nSplitPage >= nPages) return FALSE;
		targets.Add(m_nSplitPage);
	}
	if (targets.GetSize() <= 0) return FALSE;

	
	for (int t = 0; t < targets.GetSize(); ++t) {
		IPDF_Page* pPage = pPDDoc->GetPage(targets[t]);
		if (pPage && pPage->GetRotate() != 0) {
			AfxMessageBox(CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PS_MSG_ROTATED));
			return FALSE;
		}
	}

	
	
	
	IPDF_Document* pSrc = PDSDK_NewDocument();
	if (!pSrc) return FALSE;
	pSrc->NewBlankDoc(1, 1, 0);
	if (!pDoc->ExtractPages(targets, pSrc) || pSrc->GetPageCount() < targets.GetSize()) {
		PDSDK_ReleaseDocument(pSrc);
		return FALSE;
	}

	
	if (m_pSplitPageObj) {
		m_pSplitPageObj->Release();
		m_pSplitPageObj = NULL;
	}
	m_wndPrevView.ReloadPage(NULL);

	BOOL bOk = TRUE;
	iAmdEdt_Undo* pUndo = pDoc->GetUndo();
	iAmdEdt_UndoItem* pGroup = pUndo ? pUndo->BeginGroup(CString(L"Split pages")) : NULL;

	int iFirstBlock = -1;
	
	
	for (int t = targets.GetSize() - 1; t >= 0 && bOk; --t) {
		const int iBase = targets[t];
		IPDF_Page* pSrcPage = pSrc->GetPage(t);
		if (!pSrcPage) { bOk = FALSE; break; }

		PDSDK_FloatRect rcMedia;
		pSrcPage->GetMediaBox(&rcMedia);
		const float fW = rcMedia.right - rcMedia.left;
		const float fH = rcMedia.top - rcMedia.bottom;

		CUIntArray srcSel;
		srcSel.Add((UINT)t);
		int k = 0;
		for (int i = 0; i <= m.nH && bOk; ++i) {
			for (int j = 0; j <= m.nV && bOk; ++j, ++k) {
				if (!pDoc->InsertPages(iBase + 1 + k, pSrc, srcSel)) { bOk = FALSE; break; }
				PDSDK_FloatRect box;
				box.left = rcMedia.left + ((j == 0) ? 0.f : m.fV[j - 1]) * fW;
				box.right = rcMedia.left + ((j == m.nV) ? 1.f : m.fV[j]) * fW;
				box.top = rcMedia.top - ((i == 0) ? 0.f : m.fH[i - 1]) * fH;
				box.bottom = rcMedia.top - ((i == m.nH) ? 1.f : m.fH[i]) * fH;
				if (!pDoc->ResizePage(iBase + 1 + k, &box, &box)) { bOk = FALSE; break; }
			}
		}
		if (!bOk) break;
		if (!bKeep) {
			if (!pDoc->DeletePages(iBase, 1)) { bOk = FALSE; break; }
		}
		iFirstBlock = bKeep ? (iBase + 1) : iBase;
	}

	if (pGroup && pUndo) pUndo->EndGroup();
	pSrc->Close();
	PDSDK_ReleaseDocument(pSrc);

	if (!bOk) {
		LoadSplitPage();
		return FALSE;
	}
	m_nSplitFirstPage = (iFirstBlock >= 0) ? iFirstBlock : 0;
	pDoc->SetChanged(TRUE);
	AfxMessageBox(CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PS_MSG_DONE));
	return TRUE;
}
