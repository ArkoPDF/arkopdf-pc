#include "pch.h"
#include "../AmindPDF.h"
#include "pd_bg_dlg.h"
#include "../Utilities.h"
#include "../Amd_Language.h"
#include "../PDSDK/include/ipdf_xml.h"
#include "../SaveArtSettingDlg.h"
#include "../rightpanel/colorpanel.h"

#include "../PasswordProtectionDlg.h"
#include "../online/online.h"
#include "../AmdEdt_ProgresseCtrl.h"
#include "../WatermarkExistDlg.h"

#include "../PagerangeDlg.h"
#include "../MultipleDlg.h"
#include "../ui_style.h"
#include "../SkinMgr/SkinMgr.h"
#include "../widgets/editctrl.h"
#include "../dlgs_prompt.h"

#define REG_AMDEDT_BACKGROUND			_T("PageDesign\\Background")
#define BACK_GROUND				L"AmindPDF\\PageDesign\\Background"

#define _CheckButton(id)		(((CButton*)GetDlgItem(id))->SetCheck(BST_CHECKED))
#define	_ButtonChecked(id)		(((CButton*)GetDlgItem(id))->GetCheck() == BST_CHECKED)
#define _UncheckButton(id)		(((CButton*)GetDlgItem(id))->SetCheck(BST_UNCHECKED))

static int g_scales[9] = { 50, 70, 75,100, 125,150,200,300,500 };
static int g_ops[6] = { 0,10,25,50,75,100 };

IMPLEMENT_DYNAMIC(CBackgroundDlg, CDialogEx)

CBackgroundDlg::CBackgroundDlg(IPDF_PageDesigner* pDesigner, int iPage, BOOL bUpdate, CWnd* pParent)
	: CDialogEx(IDD, pParent), m_Preview(pDesigner)
{
	m_pDesigner = pDesigner;
	
	m_iCurPage = 0;
	m_pCurPage = NULL;
	m_nPDFSoucePages = 0;
	m_nSubset = -1;
	m_bUpdate = bUpdate;
	m_bInitdone = FALSE;
	m_Color = DWORD(-1);

	m_hBgBrush = NULL;

	m_bHoverCloseBtn = FALSE;
	m_nTitleHeight = 42;
	m_nFrameWidth = 4;
	m_bNCHovering = FALSE;
	m_bNCTracking = FALSE;
	m_bNcLBtnDown = FALSE;
	m_pPageBmp = NULL;


	m_pEdtRotate = NULL;
	m_pEdtOpacity = NULL;
	m_pEdtScale = NULL;
}
CBackgroundDlg::~CBackgroundDlg()
{

}

void CBackgroundDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDOK, m_btnOK);
	DDX_Control(pDX, IDCANCEL, m_btnCancel);

	DDX_Control(pDX, IDC_SLIDER_OPACITY, m_ctlOpacity);
	DDX_Control(pDX, IDC_SLIDER_SCALE, m_ctlScale);

	DDX_Control(pDX, IDC_BTN_COLOR, m_btnColor);
	DDX_Control(pDX, IDC_BTN_IMAGE, m_btnImg);
	DDX_Control(pDX, IDC_BTN_PDF, m_btnPDF);
	DDX_Control(pDX, IDC_BTN_SELCOLOR, m_btnSelColor);
	DDX_Control(pDX, IDC_BTN_SEL_IMG, m_btnSelImg);
	DDX_Control(pDX, IDC_BTN_SEL_PDF, m_btnSelPDF);
	
	DDX_Control(pDX, IDC_BUTTON_DELETE, m_btnDelTempl);
	DDX_Control(pDX, IDC_BUTTON_SAVESETTINGS, m_btnAddTempl);
	DDX_Control(pDX, IDC_PRT_BTN_MULTIPL, m_btnMutipl);
	DDX_Control(pDX, IDC_PRT_BTN_APPEARANCE, m_btnApperance);
	DDX_Control(pDX, IDC_PRT_BTN_PAGERANG, m_btnPageRange);

	DDX_Control(pDX, IDC_EDIT_IMG, m_edtImg);
	DDX_Control(pDX, IDC_EDIT_PDF, m_edtPDF);
	DDX_Control(pDX, IDC_EDIT_SOURE_PAGENO, m_edtPageIndex);
	
}

BEGIN_MESSAGE_MAP(CBackgroundDlg, CDialogEx)
	ON_WM_VSCROLL()
	ON_WM_MOUSEWHEEL()
	ON_WM_PAINT()
	ON_MESSAGE(UMSG_COMBO_SEL_CHANGE, OnSelchangeCombo)
	ON_WM_DESTROY()
	ON_CBN_SELCHANGE(IDC_COMBO_SETTEINGS, OnSelChangeSetting)
	ON_BN_CLICKED(IDC_BUTTON_DELETE, OnDeleteSet)
	ON_BN_CLICKED(IDC_BUTTON_SAVESETTINGS, OnSaveSet)
	ON_BN_CLICKED(IDC_PRT_BTN_MULTIPL, OnBtnMultiple)
	ON_EN_CHANGE(IDC_EDIT_SOURE_PAGENO, OnEditChange_SourcePageNo)
	
	
	ON_NOTIFY(NM_RELEASEDCAPTURE, IDC_SLIDER_SCALE, OnReleasedcaptureSdScale)
	ON_NOTIFY(NM_RELEASEDCAPTURE, IDC_SLIDER_OPACITY, OnReleasedcaptureSdOpacity)
	

	ON_EN_CHANGE(IDC_ET_CUSTOM_ROTATION, OnChangeEditRotate)
	ON_EN_CHANGE(IDC_ET_CUSTOM_SCAL, OnChangeEditScale)
	ON_EN_CHANGE(IDC_ET_CUSTOM_OPACITY, OnChangeEditOpacity)

	ON_WM_CTLCOLOR()

	ON_BN_CLICKED(IDC_BTN_COLOR, &CBackgroundDlg::OnBnClickedBtnColor)
	ON_BN_CLICKED(IDC_BTN_IMAGE, &CBackgroundDlg::OnBnClickedBtnImage)
	ON_BN_CLICKED(IDC_BTN_PDF, &CBackgroundDlg::OnBnClickedBtnPdf)
	
	ON_BN_CLICKED(IDC_BTN_SELCOLOR, &CBackgroundDlg::OnBnClickedBtnSelcolor2)
	ON_BN_CLICKED(IDC_PRT_BTN_PAGERANG, &CBackgroundDlg::OnBnClickedPrtBtnPagerang)
	
	ON_BN_CLICKED(IDC_BTN_SEL_IMG, &CBackgroundDlg::OnBnClickedBtnSelImg)
	ON_BN_CLICKED(IDC_BTN_SEL_PDF, &CBackgroundDlg::OnBnClickedBtnSelPdf)
	ON_COMMAND(ID_CMD_CHANGEPAGE, OnPageChanged)
	ON_WM_TIMER()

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

INT_PTR CBackgroundDlg::DoModal()
{
	if (NULL == m_pDesigner) {
		return 0;
	}
	BOOL bExist = FALSE;
	IPDF_Document* pPDDoc = m_pDesigner->GetDocument();
	if (pPDDoc) {
		CWnd* pMF = AfxGetMainWnd();
		CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_FIND_BACKGROUND);
		CAmdEdt_ProgressPanel uiProgress(pMF, csTip);
		uiProgress.SetText(csTip);
		int nPages = pPDDoc->GetPageCount();
		uiProgress.SetRange(0, nPages, 1);
		uiProgress.GoModal();
		for (int i = 0; i < nPages; i++) {
			uiProgress.SetPos(i);
			uiProgress.PeekAndPump();
			if (uiProgress.Cancelled()) {
				break;
			}
			if (m_pDesigner->IsExistBackground(i, 1)) {
				bExist = TRUE;
				break;
			}
		}
	}
	if (!m_bUpdate) {
		if (bExist) {
			CWatermarkExistDlg dlg;
			dlg.m_csElementName = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PAGEDESIGN_BACKGROUND);
			int ret = dlg.DoModal();
			if (IDOK == ret) {
				m_bUpdate = TRUE;
			}
			else if (IDCANCEL == ret) {
				m_bUpdate = FALSE;
				
			}
			else if (IDCLOSE == ret) {
				return 0;
			}
		}
	}
	
	return CDialogEx::DoModal();
}
void CBackgroundDlg::EnableSourcePage(BOOL bEnable)
{

}

CAmdEdt_EditEx* CBackgroundDlg::ReplaceEdit(UINT uID, BOOL bUpDownBtns)
{
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	GetDlgItem(uID)->ShowWindow(SW_HIDE);
	CRect rcEdit;
	GetDlgItem(uID)->GetWindowRect(&rcEdit);
	ScreenToClient(&rcEdit);
	CAmdEdt_EditEx* p = new CAmdEdt_EditEx(bUpDownBtns);
	if (!p->Create(NULL, NULL, WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN, rcEdit, this, 0)) {
		delete p;
		return NULL;
	}
	if (bUpDownBtns) {
		pSkinMgr->LoadDlgEditArrows();
	}
	p->SetParentBgClr(pSkinMgr->m_clrDlgBg);
	p->SetCtlID(uID);
	p->LoadColorsFromSkinMgr();
	p->ShowWindow(SW_SHOW);
	return p;
}
void CBackgroundDlg::InitUI()
{
	GetDlgItem(IDC_BUTTON_DELETE)->EnableWindow(FALSE);

	m_csBg = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_BACKGROUND_TITLE);
	m_csTitle = m_csBg;
	m_csBg.MakeUpper();
	CSkinMgr::SetDlgOkCancelBtnsColor(&m_btnOK, &m_btnCancel);
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	pSkinMgr->LoadWMDlgIcons(m_lsWMIcons);
	pSkinMgr->LoadPDTemplIcons(m_lsTemplIcons);



	CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_BACKGROUND_NOSOURCE);
	m_edtImg.SetTip(csTip);
	m_edtPDF.SetTip(csTip);
	m_edtPageIndex.SetHCenterText(TRUE);

	
	m_btnSelImg.SetImgs(m_lsWMIcons[0], NULL, NULL);
	m_btnSelPDF.SetImgs(m_lsWMIcons[0], NULL, NULL);
	m_btnSelImg.SetBgClr(pSkinMgr->m_clrDlgBg.ToCOLORREF());
	m_btnSelImg.SetColors(pSkinMgr->m_clrDlgBtnN.ToCOLORREF(),
		pSkinMgr->m_clrDlgBtnHov.ToCOLORREF(), pSkinMgr->m_clrDlgBtnSel.ToCOLORREF());

	m_btnSelPDF.SetBgClr(pSkinMgr->m_clrDlgBg.ToCOLORREF());
	m_btnSelPDF.SetColors(pSkinMgr->m_clrDlgBtnN.ToCOLORREF(),
		pSkinMgr->m_clrDlgBtnHov.ToCOLORREF(), pSkinMgr->m_clrDlgBtnSel.ToCOLORREF());

	CAmdEdt_MulTabBtn* arrBtns[3] = { &m_btnColor, &m_btnImg, &m_btnPDF};
	for (int i = 0; i < sizeof(arrBtns)/sizeof(CAmdEdt_MulTabBtn*); i++) {
		arrBtns[i]->SetBgClr(CSkinMgr::Get()->m_clrDlgBg);
		arrBtns[i]->LoadColorsFromSkinMgr();
		for (int j = 0; j < sizeof(arrBtns) / sizeof(CAmdEdt_MulTabBtn*); j++) {
			arrBtns[i]->AddSibling(arrBtns[j]);
		}
	}
	m_btnColor.SetCheck(BST_CHECKED);
	ShowSourceArea(PAGEARTS_SOURCETYPE_PATH);

	m_btnSelColor.SetImgs(m_lsWMIcons[5], NULL, NULL);
	m_btnSelColor.SetBgClr(pSkinMgr->m_clrDlgBg.ToCOLORREF());
	m_btnSelColor.SetColors(pSkinMgr->m_clrDlgBtnN.ToCOLORREF(),
		pSkinMgr->m_clrDlgBtnHov.ToCOLORREF(), pSkinMgr->m_clrDlgBtnSel.ToCOLORREF());
	
	
	m_pEdtRotate = ReplaceEdit(IDC_ET_CUSTOM_ROTATION, TRUE);
	m_pEdtRotate->SetNumberMode(TRUE);
	m_pEdtRotate->SetRange(-360, 360);
	CString csSufix = L"бу";
	
	m_pEdtRotate->SetSuffix(csSufix);

	
	m_pEdtOpacity = ReplaceEdit(IDC_ET_CUSTOM_OPACITY, TRUE);
	m_pEdtOpacity->SetNumberMode(TRUE);
	m_pEdtOpacity->SetRange(0, 100);
	m_pEdtOpacity->SetSuffix(L"%");
	m_pEdtOpacity->SetInt(100);
	m_ctlOpacity.SetBackColor(pSkinMgr->m_clrDlgBg.ToCOLORREF());
	m_ctlOpacity.m_bOpacityMode = TRUE;
	m_ctlOpacity.SetBgClr(RGB(0, 0, 0));
	m_ctlOpacity.SetRange(0, 100);
	m_ctlOpacity.SetPos(100);
	
	
	
	
	
	
	m_pEdtScale = ReplaceEdit(IDC_ET_CUSTOM_SCAL, TRUE);
	m_pEdtScale->SetNumberMode(TRUE);
	m_pEdtScale->SetRange(0, 500);
	m_pEdtScale->SetSuffix(L"%");
	m_pEdtScale->SetInt(100);

	m_ctlScale.SetBackColor(pSkinMgr->m_clrDlgBg.ToCOLORREF());
	m_ctlScale.m_bOpacityMode = FALSE;
	m_ctlScale.SetRange(0, 500);
	m_ctlScale.SetPos(100);
	
	
	CRect rcTool;
	GetDlgItem(IDC_STATIC_TOOLBAR)->GetWindowRect(&rcTool);
	ScreenToClient(&rcTool);
	m_pSelPagePane = new CAmdEdt_SelectPagePane(this);
	m_pSelPagePane->Init(this, m_pDesigner->GetDocument()->GetPageCount(), m_iCurPage);
	m_pSelPagePane->SetBgClr(CSkinMgr::Get()->m_clrDlgBlockBg);
	m_pSelPagePane->Create(IDD_SELPAGE_PANE, this);
	
	CRect rcPane;
	m_pSelPagePane->GetWindowRect(&rcPane);
	ScreenToClient(&rcPane);
	int dx = (rcTool.left + rcTool.Width() / 2) - (rcPane.left + rcPane.Width() / 2);
	int dy = rcTool.top - rcPane.top;
	rcPane.OffsetRect(dx, dy);
	m_pSelPagePane->MoveWindow(&rcPane);
	m_pSelPagePane->ShowWindow(SW_SHOW);
	GetDlgItem(IDC_STATIC_TOOLBAR)->ShowWindow(SW_HIDE);

	
	m_cmbTempl.CreateFromArea(IDC_COMBO_SETTEINGS, IDC_STATIC_SETTING_TEMPL_AREA, this);
	m_cmbRotation.CreateFromArea(IDC_COMBO_BGSCALE, IDC_STATIC_CMB_ROTATION, this);
	
	
	
	LPCWSTR pAngles[] = { L"45бу",L"0бу" ,L"-45бу" ,L"-90бу" };
	for (int i = 0; i < sizeof(pAngles) / sizeof(LPCWSTR); i++) {
		CAmdEdt_DropItem* pItem = m_cmbRotation.AddString(pAngles[i]);
		pItem->SetItemData((DWORD_PTR)i);
	}
	m_cmbRotation.SetCurSel(1);
	
	
	

	if (m_pDesigner) {
		m_pDesigner->SetPreviewMode(TRUE);
	}
	
	CString csNonSet = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PAGEDESIGN_NONSET);
	CAmdEdt_DropItem* pItem = m_cmbTempl.AddString(csNonSet);
	pItem->SetItemData(NULL);
	m_cmbTempl.SetTitle(csNonSet);
	m_cmbTempl.SetShowDropWndTop(TRUE);

	TCHAR sAppDataPath[MAX_PATH];
	if (SHGetSpecialFolderPath(NULL, sAppDataPath, CSIDL_APPDATA, TRUE) == FALSE){
		return;
	}
	TCHAR tchProfileFile[MAX_PATH] = { 0 };
	_stprintf(tchProfileFile, _T("%s\\%s"), sAppDataPath, BACK_GROUND);

	CString csFind = tchProfileFile;
	csFind += L"\\";
	csFind += L"*.xml";
	CFileFind finder;
	BOOL bFind = finder.FindFile(csFind);
	while (bFind) {
		bFind = finder.FindNextFile();
		if (finder.IsDots())
			continue;
		if (finder.IsDirectory()) {
			continue;
		}
		else{
			CString  str = finder.GetFilePath();
			wchar_t drive[_MAX_DRIVE];
			wchar_t dir[_MAX_DIR];
			wchar_t fname[_MAX_FNAME];
			wchar_t ext[_MAX_EXT];
			errno_t err;
			err = ::_wsplitpath_s(str, drive, _MAX_DRIVE, dir, _MAX_DIR,
				fname, _MAX_FNAME, ext, _MAX_EXT);
			CAmdEdt_DropItem* p = m_cmbTempl.AddString(fname);
			p->SetItemData((DWORD_PTR)new CString(str));
		}

	}

	
	

	

	
	
	m_Preview.SubclassWindow(GetDlgItem(IDC_STATIC_PREVIEW)->GetSafeHwnd());
	m_Preview.SetCurPageView(m_iCurPage);

	GetDlgItem(IDC_STATIC_VIEWAREA)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_STATIC_DEMOAREA)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_STATIC_DEMOVIEW)->ShowWindow(SW_HIDE);
	m_btnApperance.ShowWindow(SW_HIDE);

	
	CRect rcStc, rcBtn;
	GetDlgItem(IDC_STATIC_COLOR)->GetWindowRect(&rcStc);
	GetDlgItem(IDC_BTN_SELCOLOR)->GetWindowRect(&rcBtn);
	ScreenToClient(&rcStc);
	ScreenToClient(&rcBtn);
	CRect rcEdit, rcBrows;
	GetDlgItem(IDC_EDIT_IMG)->GetWindowRect(&rcEdit);
	GetDlgItem(IDC_BTN_SEL_IMG)->GetWindowRect(&rcBrows);
	ScreenToClient(&rcEdit);
	ScreenToClient(&rcBrows);
	dy = rcBtn.top - rcBrows.top;
	rcBrows.OffsetRect(0, dy);
	GetDlgItem(IDC_BTN_SEL_IMG)->MoveWindow(&rcBrows);
	
	rcEdit.OffsetRect(0, dy);
	
	GetDlgItem(IDC_EDIT_IMG)->MoveWindow(&rcEdit);
	int top = rcEdit.top;
	int bottom = rcEdit.bottom;
	
	CRect rcEditPDF, rcPages, rcPageNum;
	GetDlgItem(IDC_EDIT_PDF)->GetWindowRect(&rcEditPDF);
	GetDlgItem(IDC_BTN_SEL_PDF)->GetWindowRect(&rcBrows);
	GetDlgItem(IDC_EDIT_SOURE_PAGENO)->GetWindowRect(&rcPages);
	GetDlgItem(IDC_STATIC_PAGECOUNT)->GetWindowRect(&rcPageNum);
	ScreenToClient(&rcEditPDF);
	ScreenToClient(&rcBrows);
	ScreenToClient(&rcPages);
	ScreenToClient(&rcPageNum);
	dy = rcBtn.top - rcEditPDF.top;
	rcPageNum.OffsetRect(0, dy);
	GetDlgItem(IDC_STATIC_PAGECOUNT)->MoveWindow(&rcPageNum);
	rcPages.OffsetRect(0, dy);
	rcEditPDF.OffsetRect(0, dy);
	rcBrows.OffsetRect(0, dy);
	GetDlgItem(IDC_EDIT_SOURE_PAGENO)->MoveWindow(&rcPages);
	GetDlgItem(IDC_BTN_SEL_PDF)->MoveWindow(&rcBrows);
	GetDlgItem(IDC_EDIT_PDF)->MoveWindow(&rcEditPDF);

	CAmdEdt_ImgBtn* imgBtns[4] = { &m_btnDelTempl,&m_btnAddTempl,&m_btnMutipl,&m_btnPageRange };
	for (int i = 0; i < sizeof(imgBtns) / sizeof(CAmdEdt_ImgBtn*); i++) {
		if (i == 0) {
			imgBtns[i]->SetImgs(m_lsTemplIcons[0], NULL, NULL, m_lsTemplIcons[1]);
		}
		else {
			imgBtns[i]->SetImgs(m_lsTemplIcons[i + 1], NULL, NULL, NULL);
		}
		imgBtns[i]->SetBgClr(pSkinMgr->m_clrDlgBg.ToCOLORREF());
		
		imgBtns[i]->SetColors(pSkinMgr->m_clrDlgBg.ToCOLORREF(),
			pSkinMgr->m_clrDlgBtnHov.ToCOLORREF(),
			pSkinMgr->m_clrDlgBtnSel.ToCOLORREF());
		imgBtns[i]->SetColdColors(pSkinMgr->m_clrDlgBtnCold.ToCOLORREF(),
			pSkinMgr->m_clrDlgEditTextCold.ToCOLORREF());
	}

	EnableToolTips(TRUE);
	m_TipCtrl.Create(this);
	m_TipCtrl.Activate(TRUE);

	int arrTips[] = { IDS_PD_SAVETEMPL_TIP ,IDS_PD_DELTEMPL_TIP ,IDS_PD_APPERANCE_TIP ,IDS_PD_APPLYMUTI_TIP ,IDS_PD_PAGERANGE_TIP };
	CAmdEdt_ImgBtn* arrTipBtns[] = { &m_btnAddTempl, &m_btnDelTempl, NULL, &m_btnMutipl, &m_btnPageRange };
	for (int i = 0; i < sizeof(arrTipBtns) / sizeof(CAmdEdt_ImgBtn*); i++) {
		CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", arrTips[i]);
		CRect rcBtn;
		int nID = 0;
		if (arrTipBtns[i]) {
			m_TipCtrl.AddTool(arrTipBtns[i], cs);
		}
	}
	UINT uStcs[2] = { IDC_STATIC_BACKGROUND, IDC_STATIC_APPEARANCE };
	int n = sizeof(uStcs) / sizeof(UINT);
	for (int i = 0; i < n; i++) {
		GetDlgItem(uStcs[i])->ShowWindow(SW_HIDE);
	}

	UINT uStcs2[4] = { IDC_STATIC_COLOR, IDC_STATIC_ROTATING,IDC_STATIC_SCALE,IDC_STATIC_OPACITY };
	n = sizeof(uStcs2) / sizeof(UINT);
	for (int i = 0; i < n; i++) {
		GetDlgItem(uStcs2[i])->ShowWindow(SW_HIDE);
	}
}
void CBackgroundDlg::ShowSourceArea(int iSource) {
	
	GetDlgItem(IDC_EDIT_PDF)->ShowWindow(PAGEARTS_SOURCETYPE_PDF == iSource ? SW_SHOW : SW_HIDE);
	GetDlgItem(IDC_EDIT_SOURE_PAGENO)->ShowWindow(PAGEARTS_SOURCETYPE_PDF == iSource) ? SW_SHOW : SW_HIDE;
	GetDlgItem(IDC_BTN_SEL_PDF)->ShowWindow(PAGEARTS_SOURCETYPE_PDF == iSource ? SW_SHOW : SW_HIDE);
	GetDlgItem(IDC_STATIC_PAGECOUNT)->ShowWindow(PAGEARTS_SOURCETYPE_PDF == iSource ? SW_SHOW : SW_HIDE);
	
	GetDlgItem(IDC_EDIT_IMG)->ShowWindow(PAGEARTS_SOURCETYPE_IMGAGE == iSource ? SW_SHOW : SW_HIDE);
	GetDlgItem(IDC_BTN_SEL_IMG)->ShowWindow(PAGEARTS_SOURCETYPE_IMGAGE == iSource ? SW_SHOW : SW_HIDE);

	
	GetDlgItem(IDC_STATIC_COLOR)->ShowWindow(PAGEARTS_SOURCETYPE_PATH == iSource ? SW_SHOW : SW_HIDE);
	GetDlgItem(IDC_BTN_SELCOLOR)->ShowWindow(PAGEARTS_SOURCETYPE_PATH == iSource ? SW_SHOW : SW_HIDE);

	CRect rcDemo;
	GetDlgItem(IDC_STATIC_DEMOAREA)->GetWindowRect(&rcDemo);
	ScreenToClient(&rcDemo);
	rcDemo.InflateRect(2, 2);
	CRect rcEdit;
	GetDlgItem(IDC_EDIT_IMG)->GetWindowRect(&rcEdit);
	ScreenToClient(&rcEdit);
	rcEdit.InflateRect(4, 4);
	rcDemo.UnionRect(rcDemo, rcEdit);
	InvalidateRect(rcDemo);

}
void CBackgroundDlg::InitUIData()
{
	if (NULL == m_pDesigner) {
		return;
	}
	SetDlgItemInt(IDC_EDIT_SOURE_PAGENO, 1);

	int nSourcType = m_pDesigner->GetSourceType(PAGEART_ELEMENT_TYPE_BACKGROUND);
	if (-1 == nSourcType) {
		return;
	}
	ShowSourceArea(nSourcType);
	if (PAGEARTS_SOURCETYPE_PDF == nSourcType
		|| PAGEARTS_SOURCETYPE_IMGAGE == nSourcType) {
		
		
		const wchar_t* csFileName = m_pDesigner->GetSourceFilePath(PAGEART_ELEMENT_TYPE_BACKGROUND);
		if (PAGEARTS_SOURCETYPE_PDF == nSourcType) {
			m_btnPDF.SetCheck(BST_CHECKED);
			SetDlgItemText(IDC_EDIT_PDF, csFileName);
			int iPage = m_pDesigner->GetSourceIndex(PAGEART_ELEMENT_TYPE_BACKGROUND);
			SetDlgItemInt(IDC_EDIT_SOURE_PAGENO, iPage);
		}
		else {
			m_btnImg.SetCheck(BST_CHECKED);
			SetDlgItemText(IDC_EDIT_IMG, csFileName);
		}
	}
	else {
		m_btnColor.SetCheck(BST_CHECKED);
	}

	
	unsigned int bgClr = m_pDesigner->GetColor(PAGEART_ELEMENT_TYPE_BACKGROUND);
	if (bgClr != 0) {
		m_Color = bgClr;
	}
	float scale = 0; float rotate = 0; float opacity = 0;
	m_pDesigner->GetBasicSettings(PAGEART_ELEMENT_TYPE_BACKGROUND, &scale, &rotate, &opacity);

	const float fOpacity = opacity * 100.0f;
	int nOp = fOpacity;
	m_ctlOpacity.SetPos(nOp);
	m_pEdtOpacity->SetInt(nOp);

	
	
	if (::_EqualF(rotate, 0.0f))
	{
	
		m_cmbRotation.SetCurSel(1);
	}
	else if (::_EqualF(rotate, 45.0f))
	{
	
		m_cmbRotation.SetCurSel(0);
	}
	else if (::_EqualF(rotate, -45.0f))
	{
	
		m_cmbRotation.SetCurSel(2);
	}
	else if (::_EqualF(rotate, -90.f)) {
	
		m_cmbRotation.SetCurSel(3);
	}

	
	
	
	int nS = (int)(-scale * 100.0f + 0.5f);
	if (nS < 0) {
		nS = 0;
	}
	else if (nS > 500) {
		nS = 500;
	}
	m_ctlScale.SetPos(nS);
	m_pEdtScale->SetInt(nS);

}
BOOL CBackgroundDlg::OnInitDialog()
{
	










	theApp.EnableWindowRoundedCorners(GetSafeHwnd(), DWMWCP_ROUND_A);

	CDialogEx::OnInitDialog();
	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));

	
	m_fontItemTitle.CreateFont(22, 0, 0, 0, FW_BOLD, FALSE, FALSE, 0,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, FONT_MAIN_USED);
	m_fontTitleBar.CreateFont(22, 0, 0, 0, FW_BOLD, FALSE, FALSE, 0,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, FONT_MAIN_USED);
	m_fontBgTitle.CreateFont(22, 0, 0, 0, FW_NORMAL, FALSE, FALSE, 0,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, FONT_MAIN_USED);

	if (NULL == m_pDesigner) {
		return FALSE;
	}
	
	InitUI();
	InitUIData();
	
	if (m_bUpdate) {
		m_Preview.UpdateView();
	}
	m_bInitdone = TRUE;

	
	
	HDC hdc = GetDC()->GetSafeHdc();
	int nCurrentDPI_X = GetDeviceCaps(hdc, LOGPIXELSX);
	int nCurrentDPI_Y = GetDeviceCaps(hdc, LOGPIXELSY);
	ReleaseDC(GetDC());
	m_dScaleX = (double)nCurrentDPI_X / 96.0;
	m_dScaleY = (double)nCurrentDPI_Y / 96.0;
	UpdateScrollBar();

	return TRUE;  
	
}
void CBackgroundDlg::UpdateScrollBar()
{
	
	CRect rcDlgOrig;
	GetClientRect(&rcDlgOrig); 

	
	int nTotalHeight = (int)(rcDlgOrig.Height() * m_dScaleY);
	
	int nClientHeight = rcDlgOrig.Height();

	int nMaxScroll = max(0, nTotalHeight - nClientHeight);

	if (nMaxScroll) {
		
		SCROLLINFO si = { 0 };
		si.cbSize = sizeof(SCROLLINFO);
		si.fMask = SIF_ALL;
		si.nMin = 0;
		si.nMax = nMaxScroll;          
		si.nPage = nClientHeight / 4; 
		si.nPos = m_nScrollPos;        
		SetScrollInfo(SB_VERT, &si, TRUE);
		EnableScrollBar(SB_VERT, ESB_ENABLE_BOTH);
	}
	else {
		EnableScrollBar(SB_VERT, ESB_DISABLE_BOTH);
		m_nScrollPos = 0;
	}
}

void CBackgroundDlg::ScrollContent(int nDelta)
{
	
	
	int nNewPos = m_nScrollPos - nDelta;

	CRect rcDlgOrig;
	GetClientRect(&rcDlgOrig); 

	
	int nTotalHeight = (int)(rcDlgOrig.Height() * m_dScaleY);
	
	int nClientHeight = rcDlgOrig.Height();

	int nMaxScroll = max(0, nTotalHeight - nClientHeight);
	nNewPos = max(0, min(nNewPos, nMaxScroll));
	if (nNewPos >= (nClientHeight - nMaxScroll)) {
		return;
	}
	
	int nOffset = nNewPos - m_nScrollPos;
	if (nOffset == 0) return; 

	
	m_nScrollPos = nNewPos;

	
	CWnd* pWnd = GetWindow(GW_CHILD);
	while (pWnd != nullptr)
	{
		CRect rcCtrl;
		pWnd->GetClientRect(&rcCtrl);
		pWnd->GetWindowRect(&rcCtrl);
		ScreenToClient(&rcCtrl);

		
		rcCtrl.OffsetRect(0, -nOffset);
		pWnd->MoveWindow(rcCtrl);


		pWnd = pWnd->GetNextWindow();
	}

	
	SetScrollPos(SB_VERT, m_nScrollPos, TRUE);
	this->Invalidate();
	this->UpdateWindow();
}


void CBackgroundDlg::OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	int nDelta = 0;

	CRect rcDlgOrig;
	GetClientRect(&rcDlgOrig); 

	
	int nTotalHeight = (int)(rcDlgOrig.Height() * m_dScaleY);
	
	int nClientHeight = rcDlgOrig.Height();
	int nMaxScroll = max(0, nTotalHeight - nClientHeight);

	
	switch (nSBCode)
	{
	case SB_LINEUP:       
		nDelta = (int)(20 * m_dScaleY); 
		break;
	case SB_LINEDOWN:     
		nDelta = -(int)(20 * m_dScaleY);
		break;
	case SB_PAGEUP:       
		nDelta = nClientHeight / 2; 
		break;
	case SB_PAGEDOWN:     
		nDelta = -nClientHeight / 2;
		break;
	case SB_THUMBPOSITION:
		nDelta = m_nScrollPos - (int)nPos;
		break;
	case SB_THUMBTRACK:   
		nDelta = m_nScrollPos - (int)nPos;
		break;
	case SB_TOP:          
		nDelta = m_nScrollPos;
		break;
	case SB_BOTTOM:       
		nDelta = m_nScrollPos - nMaxScroll;
		break;
	default:
		break;
	}

	
	ScrollContent(nDelta);

	CDialogEx::OnVScroll(nSBCode, nPos, pScrollBar);
}
BOOL CBackgroundDlg::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{
	ScrollContent(zDelta);
	return CDialogEx::OnMouseWheel(nFlags, zDelta, pt);
}

void CBackgroundDlg::OnDestroy()
{
	if (m_pDesigner) {
		m_pDesigner->SetPreviewMode(FALSE);
	}
	int n = m_lsWMIcons.GetSize();
	for (int i = 0; i < n; i++) {
		IPDF_DIBitmap* p = m_lsWMIcons[i];
		if (p) {
			p->Release();
		}
	}
	m_lsWMIcons.RemoveAll();
	n = m_lsTemplIcons.GetSize();
	for (int i = 0; i < n; i++) {
		IPDF_DIBitmap* p = m_lsTemplIcons[i];
		if (p) {
			p->Release();
		}
	}
	m_lsTemplIcons.RemoveAll();
	int cnt = m_cmbTempl.GetCount();
	while (cnt--){
		CAmdEdt_DropItem* pItem = m_cmbTempl.GetItem(cnt);
		if (pItem) {
			DWORD_PTR pData = m_cmbTempl.GetItemData(pItem);
			CString* pStr = (CString*)pData;
			if (pStr) {
				delete pStr;
				pStr = NULL;
			}
		}
	}

	if (m_hBgBrush) {
		::DeleteObject(m_hBgBrush);
		m_hBgBrush = NULL;
	}
	
	if (m_fontItemTitle.GetSafeHandle()) {
		m_fontItemTitle.DeleteObject();
	}
	if (m_fontBgTitle.GetSafeHandle()) {
		m_fontBgTitle.DeleteObject();
	}
	if (m_fontTitleBar.GetSafeHandle()) {
		m_fontTitleBar.DeleteObject();
	}
	if (m_pSelPagePane) {
		m_pSelPagePane->DestroyWindow();
		delete m_pSelPagePane;
		m_pSelPagePane = NULL;
	}
	if (m_pPageBmp) {
		m_pPageBmp->Release();
		m_pPageBmp = NULL;
	}
	if (m_pEdtRotate) {
		m_pEdtRotate->DestroyWindow();
		delete m_pEdtRotate;
		m_pEdtRotate = NULL;
	}
	if (m_pEdtScale) {
		m_pEdtScale->DestroyWindow();
		delete m_pEdtScale;
		m_pEdtScale = NULL;
	}
	if (m_pEdtOpacity) {
		m_pEdtOpacity->DestroyWindow();
		delete m_pEdtOpacity;
		m_pEdtOpacity = NULL;
	}
	






	CDialogEx::OnDestroy();
}

void CBackgroundDlg::OnOK()
{
	
	if (m_btnColor.GetCheck() == BST_CHECKED && m_Color == (COLORREF)-1) {
		CDialogEx::OnCancel();
		return;
	}
	if (m_btnColor.GetCheck() == BST_CHECKED && m_Color != (COLORREF)-1) {
		m_pDesigner->SetSource(PAGEART_ELEMENT_TYPE_BACKGROUND, PAGEARTS_SOURCETYPE_PATH, NULL,
			NULL, NULL, -1);
	}
	else {
		const wchar_t* pszFile = m_pDesigner->GetSourceFilePath(PAGEART_ELEMENT_TYPE_BACKGROUND);
		if (pszFile) {
			HANDLE hFind;
			WIN32_FIND_DATA findFileData;
			hFind = FindFirstFile(pszFile, &findFileData);
			if (hFind == INVALID_HANDLE_VALUE)
			{
				CString csWarning = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_FILENOTEXISTING);
				
				CString csTitle;
				CAmdEdt_PromptDlg dlg(csTitle, csWarning, NULL);
				int n = dlg.DoModal();
				if (IDCANCEL == n)
					return;
				CDialog::OnCancel();
				return;
			}
		}
		else {
			CDialogEx::OnCancel();
			return;
		}
	}


		float scale = 0; float rotate = 0; float opacity = 0;
		m_pDesigner->GetBasicSettings(PAGEART_ELEMENT_TYPE_BACKGROUND, &scale, &rotate, &opacity);
		
		
		float uiScale = (float)m_ctlScale.GetPos() / 100.0f;
		m_pDesigner->SetBasicSettings(PAGEART_ELEMENT_TYPE_BACKGROUND, -uiScale, rotate, opacity);



	CDialogEx::OnOK();
}
void CBackgroundDlg::OnCancel()
{
	CDialogEx::OnCancel();
}

void CBackgroundDlg::SetDefault()
{
	
	
	m_btnColor.SetCheck(BST_CHECKED);
	m_Color = (DWORD)-1;
	ShowSourceArea(PAGEARTS_SOURCETYPE_PATH);

	
	m_ctlOpacity.SetPos(100);
	m_ctlOpacity.Invalidate();
	
	m_ctlScale.SetPos(100);
	m_ctlScale.Invalidate();
	
	m_Preview.SetCurPageView(m_iCurPage);
	m_Preview.UpdateView();
	InvalidateDemoView();
}
void CBackgroundDlg::OnSelChangeSetting()
{
	int nIndex = m_cmbTempl.GetCurSelItem();
	CString sSaveName;
	if (nIndex == 0) {
		SetDefault();
		GetDlgItem(IDC_BUTTON_DELETE)->EnableWindow(FALSE);
		return;
	}
	else {
		GetDlgItem(IDC_BUTTON_DELETE)->EnableWindow(TRUE);
	}
	CAmdEdt_DropItem* pItem = m_cmbTempl.GetItem(nIndex);
	CString* pStrXMLFile = (CString*)m_cmbTempl.GetItemData(pItem);
	if (!pStrXMLFile) {
		return;
	}
	CFile xmlFile;
	if (xmlFile.Open(*pStrXMLFile, CFile::modeRead)) {
		int nLen = xmlFile.GetLength();
		BYTE* pBuf = new BYTE[nLen];
		memset(pBuf, 0, nLen);
		xmlFile.Read(pBuf, nLen);
		xmlFile.Close();
		

		
		iAmd_XmlElement* pRoot = PDSDK_ParseXmlFromBuf(pBuf, nLen);
		if (pRoot) {
			int nType = pRoot->GetAttrInt("Type");
			int bg_clr = pRoot->GetAttrInt("BG_Color");
			float rotation = pRoot->GetAttrFloat("Rotation");
			float opacity = pRoot->GetAttrFloat("Opacity");
			BOOL bRelativeScale = pRoot->GetAttrInt("IsRelativeSacle");
			float scale = pRoot->GetAttrFloat("RelativeScale");

			ShowSourceArea(nType);
			BOOL bPath = nType == PAGEARTS_SOURCETYPE_PATH;
			if (bPath) {
				m_Color = bg_clr;
				m_pDesigner->SetBackgroundOrTextColor(PAGEART_ELEMENT_TYPE_BACKGROUND, m_Color);
			}
			if (rotation == 45.f) {
				m_cmbRotation.SetCurSel(0);
			}
			else if (rotation == 0.f) {
				m_cmbRotation.SetCurSel(1);
			}
			else if (rotation == -45.f) {
				m_cmbRotation.SetCurSel(2);
			}
			else if (rotation == -90.f) {
				m_cmbRotation.SetCurSel(3);
			}
			else {
				m_pEdtRotate->SetInt(int(rotation));
				
			}
			
			m_ctlOpacity.SetPos(int(opacity));
			m_pEdtOpacity->SetInt(int(opacity));
			if (bRelativeScale) {
				
				
			}
			else {
				
			}
			m_ctlScale.SetPos(int(scale));
			m_pEdtScale->SetInt(int(scale));

			
			
			m_pDesigner->SetBasicSettings(PAGEART_ELEMENT_TYPE_BACKGROUND, -scale/100.f, rotation, opacity/100.f);
			
			if (nType != PAGEARTS_SOURCETYPE_PATH) {
				BOOL bPDF = FALSE;
				CString csFile = pRoot->GetAttrValue("FileName");
				if (!csFile.IsEmpty()) {
					int nPos = csFile.ReverseFind(L'.');
					if (nPos > 0) {
						CString csExt = csFile.Right(csFile.GetLength() - nPos - 1);
						if (0 == csExt.CompareNoCase(L"pdf")) {
							bPDF = TRUE;
							SetDlgItemText(IDC_EDIT_PDF, csFile);
							int iPage = pRoot->GetAttrInt("PageIndex");
							SetDlgItemInt(IDC_EDIT_SOURE_PAGENO, iPage+1);
							m_pDesigner->SetSource(PAGEART_ELEMENT_TYPE_BACKGROUND, PAGEARTS_SOURCETYPE_PDF,
								L"", csFile, "", iPage);
						}
					}
					if (!bPDF) {
						SetDlgItemText(IDC_EDIT_IMG, csFile);
						m_pDesigner->SetSource(PAGEART_ELEMENT_TYPE_BACKGROUND, PAGEARTS_SOURCETYPE_IMGAGE,
							L"", csFile, "", 0);
					}
					else {
						m_Preview.SetCurPageView(m_iCurPage);
						IPDF_Document* pPDDoc = PDSDK_NewDocument();
						if (pPDDoc) {
							int n = pPDDoc->Open(csFile);
							if (PDF_OPEN_ERROR_PASSWORD == n) {
								
							}
							else {
								m_nPDFSoucePages = pPDDoc->GetPageCount();
							}
							pPDDoc->Close();
							PDSDK_ReleaseDocument(pPDDoc);
						}
						CString csPages;
						csPages.Format(L"/ %d", m_nPDFSoucePages);
						SetDlgItemText(IDC_STATIC_PAGECOUNT, csPages);
						
						LoadDemoPDFView();
					}
					
				}
			}

			int iStart = pRoot->GetAttrInt("Start");
			int iEnd = pRoot->GetAttrInt("End");
			BOOL bEven = pRoot->GetAttrInt("Even");
			BOOL bOdd = pRoot->GetAttrInt("Odd");
			m_pDesigner->SetPageRange(PAGEART_ELEMENT_TYPE_BACKGROUND, iStart, iEnd, bOdd, bEven);

			pRoot->Release();


			if (nType == PAGEARTS_SOURCETYPE_PATH) {
				m_btnColor.SetCheck(BST_CHECKED);
				OnBnClickedBtnColor();
			}
			else if (nType == PAGEARTS_SOURCETYPE_PDF) {
				m_btnPDF.SetCheck(BST_CHECKED);
				OnBnClickedBtnPdf();
			}
			else if (nType == PAGEARTS_SOURCETYPE_IMGAGE) {
				m_btnImg.SetCheck(BST_CHECKED);
				OnBnClickedBtnImage();
			}
		}
		delete[] pBuf;
	}

	
	m_Preview.m_bRemoveLast = TRUE;
	m_Preview.UpdateView();
	InvalidateDemoView();
}
void CBackgroundDlg::OnDeleteSet()
{
	int iSel = m_cmbTempl.GetCurSelItem();
	if (iSel <= 0) {
		return;
	}
	CString csFormat = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PAGEDESIGN_DELETESET);
	CAmdEdt_DropItem* pItem = m_cmbTempl.GetCurSel();
	CString sSaveName = pItem->GetText();
	CString csPrompt;
	csPrompt.Format(csFormat, sSaveName);
	CString csTitle;
	CAmdEdt_PromptDlg dlg(csTitle, csPrompt, NULL);
	int n = dlg.DoModal();
	if (IDOK == n) {
		DWORD_PTR pData = m_cmbTempl.GetItemData(pItem);
		CString* pStr = (CString*)pData;
		_wremove(pStr->GetBuffer());
		delete pStr;
		pStr = NULL;
		m_cmbTempl.DelItem(pItem);
		m_cmbTempl.SetCurSel(0);
		m_btnDelTempl.EnableWindow(FALSE);
	}
}
void CBackgroundDlg::OnSaveSet()
{
	CSaveArtSettingDlg dlg;
	if (IDOK != dlg.DoModal()) {
		return;
	}

	TCHAR sSaveName[MAX_PATH] = { 0 };
	_tcscpy(sSaveName, (LPCWSTR)dlg.m_csName);
	if (_tcscmp(sSaveName, _T("")) == 0) {
		return;
	}
	CAmdEdt_DropItem* pItem = NULL;
	int err = m_cmbTempl.FindString(0, sSaveName);
	if (err == CB_ERR) {
		pItem = m_cmbTempl.AddString(sSaveName);
	
	}
	else {
		CString csPrompt = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PAGEDESIGN_ALREADYSET);
		CString csTitle;
		CAmdEdt_PromptDlg dlg(csTitle, csPrompt, NULL);
		int n = dlg.DoModal();
		if (IDCANCEL == n) {
			return;
		}
	}
	GetDlgItem(IDC_BUTTON_DELETE)->EnableWindow(TRUE);

	
	
	TCHAR sAppDataPath[MAX_PATH];
	if (SHGetSpecialFolderPath(NULL, sAppDataPath, CSIDL_APPDATA, TRUE) == FALSE) {
		return;
	}
	TCHAR tchProfileFile[MAX_PATH] = { 0 };
	_stprintf(tchProfileFile, _T("%s\\%s"), sAppDataPath, BACK_GROUND);
	int res = SHCreateDirectory(NULL, tchProfileFile);
	BOOL bContinue = (ERROR_SUCCESS == res || ERROR_FILE_EXISTS == res || ERROR_ALREADY_EXISTS == res);
	if (!bContinue) {
		return;
	}

	_tcscat(tchProfileFile, _T("\\"));
	_tcscat(tchProfileFile, sSaveName);
	_tcscat(tchProfileFile, _T(".xml"));
	HANDLE hFile = CreateFile(tchProfileFile, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
	if (hFile == INVALID_HANDLE_VALUE || hFile == NULL) {
		return;
	}
	CloseHandle(hFile);

	
	
	iAmd_XmlElement* pRoot = PDSDK_NewXmlElement("Background", "Background");
	if (pRoot) {
		int nType = PAGEARTS_SOURCETYPE_PATH;

		if (m_btnColor.GetCheck() != BST_CHECKED) {
			nType = m_pDesigner->GetSourceType(PAGEART_ELEMENT_TYPE_BACKGROUND);
		}
		pRoot->SetAttrValueInt("Type", nType);
		
		if (nType == PAGEARTS_SOURCETYPE_PATH) {
			pRoot->SetAttrValueInt("BG_Color", (DWORD)m_Color);
		}
		else {
			CString csFile = m_pDesigner->GetSourceFilePath(PAGEART_ELEMENT_TYPE_BACKGROUND);
			pRoot->SetAttrValueUnicode("FileName", csFile);
			if (m_pDesigner->GetSourceType(PAGEART_ELEMENT_TYPE_BACKGROUND) == PAGEARTS_SOURCETYPE_PDF) {
			
				pRoot->SetAttrValueInt("PageIndex", m_pDesigner->GetSourceIndex(PAGEART_ELEMENT_TYPE_BACKGROUND));
			}

		}

	
		int nR = m_pEdtRotate->GetInt();
		pRoot->SetAttrValueFloat("Rotation", (float)nR);
		pRoot->SetAttrValueFloat("Opacity", m_ctlOpacity.GetPos());
		pRoot->SetAttrValueFloat("RelativeScale", m_ctlScale.GetPos());
		pRoot->SetAttrValueFloat("IsRelativeSacle", FALSE);

		
		
		int start_page = -1;
		int end_page = -1;
		int bOddPagesOnly = 0;
		int bEvenPagesOnly = 0;
		m_pDesigner->GetPageRange(PAGEART_ELEMENT_TYPE_BACKGROUND,
			&start_page, &end_page, &bOddPagesOnly, &bEvenPagesOnly);
		pRoot->SetAttrValueInt("Even", bEvenPagesOnly);
		pRoot->SetAttrValueInt("Odd", bOddPagesOnly);
		pRoot->SetAttrValueInt("Start", start_page);
		pRoot->SetAttrValueInt("End", end_page);
		
		unsigned char* pBuf;
		int nLen = -1;
		int n = pRoot->OutputStream(NULL, -1);
		if (n > 0) {
			pBuf = new BYTE[n];
			memset(pBuf, 0, n);
			pRoot->OutputStream(pBuf, n);

			CFile xmlFile;
			if (xmlFile.Open(tchProfileFile, CFile::modeCreate | CFile::modeWrite)) {
				xmlFile.Write(pBuf, n);
				xmlFile.Close();
			}

			delete[] pBuf;
		}
		pRoot->Release();
	}

	
	if (NULL == pItem) {
		pItem = m_cmbTempl.GetItem(err);
		if (NULL == pItem) {
			return;
		}
		m_cmbTempl.SetWindowText(pItem->GetText());
	}
	CString* pStr = (CString*)m_cmbTempl.GetItemData(pItem);
	if (NULL != pStr) {
		delete pStr;
		pStr = NULL;
	}
	m_cmbTempl.SetItemData(pItem, (DWORD_PTR)new CString(tchProfileFile));
	m_cmbTempl.SetCurSel(pItem);
}
void CBackgroundDlg::OnBtnMultiple() {
	CMultiplDlg dlg;
	dlg.m_csOp = m_bUpdate ? "update-bg" : "add-bg";
	dlg.m_nBatchType = TYPE_BATCH_BG;
	dlg.SetPageDesigner(m_pDesigner);
	dlg.DoModal();
}

void CBackgroundDlg::OnBtnColor()
{
	CRect rc; 
	m_btnSelColor.GetWindowRect(&rc);

	CAmdEdt_ColorPanel panel(this, rc, FALSE);
	panel.m_pCancelModeWnd = this;
	if (IDOK == panel.DoModal()) {
		m_pDesigner->SetBackgroundOrTextColor(PAGEART_ELEMENT_TYPE_BACKGROUND, panel.m_color);
		m_Color = panel.m_color;
		m_ctlOpacity.SetBgClr(m_Color);
		m_Preview.m_bRemoveLast = TRUE;
		m_Preview.UpdateView();

		InvalidateDemoView();
	}
}
void CBackgroundDlg::OnBtnBrowse(BOOL bSelPDF)
{
	CString csFilter = CAmdEdt_LanguageMgr::LoadString("AmindPDF", bSelPDF ? IDS_PDF_FILTER : IDS_SOURCEFILE_FILTER);
	CFileDialog fileDlg(TRUE, NULL, NULL,
		OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT | OFN_FILEMUSTEXIST,
		csFilter, this);
	if (::GetVersion() >= 5) {
		fileDlg.m_ofn.lStructSize = 88;
	}
	if (IDOK == fileDlg.DoModal()) {
		CString csFileName = fileDlg.GetPathName();
		BOOL bPDF = FALSE;
		CStringA csPwd = "";
		int nPos = csFileName.ReverseFind(L'.');
		if (nPos > 0) {
			CString csExt = csFileName.Right(csFileName.GetLength() - nPos - 1);
			if (0 == csExt.CompareNoCase(L"pdf")) {
				bPDF = TRUE;

				IPDF_Document* pPDDoc = PDSDK_NewDocument();
				if (pPDDoc) {
					int n = pPDDoc->Open(csFileName);
					if (PDF_OPEN_ERROR_PASSWORD == n) {
						CString csTitle = csFileName;
						CString csFile = csFileName;
						int nPos2 = csFile.ReverseFind(L'\\');
						if (nPos2 > 0) {
							csTitle = csFile.Right(csFile.GetLength() - nPos2 - 1);
							CPDFPT_DlgPassword dlg;
							dlg.Init(csFile, csTitle,L"", L"");
							if (IDOK == dlg.DoModal()) {
								CStringA csTemp = _UnicodeToUtf8(dlg.m_csPassword);
								pPDDoc->InputPassword(csTemp);
								int nRet = pPDDoc->Open(csFileName, 0);
								if (nRet == PDF_OPEN_ERROR_SUCCESS) {
									csPwd = csTemp;
								}
							}
							else {
								pPDDoc->Close();
							}
							m_nPDFSoucePages = pPDDoc->GetPageCount();

							
						}
					}
					else if (PDF_OPEN_ERROR_SUCCESS == 0) {
						m_nPDFSoucePages = pPDDoc->GetPageCount();
						pPDDoc->Close();
					}
					PDSDK_ReleaseDocument(pPDDoc);
				}
			}
		}

		
		const char* pszPwd = NULL;
		if (bPDF && !csPwd.IsEmpty()) {
			pszPwd = (LPCSTR)csPwd;
		}
		m_pDesigner->SetSource(PAGEART_ELEMENT_TYPE_BACKGROUND,
			bPDF ? PAGEARTS_SOURCETYPE_PDF : PAGEARTS_SOURCETYPE_IMGAGE,
			NULL, csFileName, pszPwd, 0);
		if (bPDF) {
			SetDlgItemText(IDC_EDIT_PDF, fileDlg.GetPathName());
			SetDlgItemInt(IDC_EDIT_SOURE_PAGENO, 1);
			m_Preview.SetCurPageView(m_iCurPage);
			CString csPages;
			csPages.Format(L"/ %d", m_nPDFSoucePages);
			SetDlgItemText(IDC_STATIC_PAGECOUNT, csPages);

			LoadDemoPDFView();
		}
		else {
			SetDlgItemText(IDC_EDIT_IMG, fileDlg.GetPathName());
		}
		m_Preview.UpdateView();
		InvalidateDemoView();
	}
}
void CBackgroundDlg::OnEditChange_SourcePageNo()
{
	if (!m_bInitdone || 0 == m_nPDFSoucePages) {
		return;
	}
	SetTimer(1, 200, NULL);
	
}
void CBackgroundDlg::OnDeltaposSourcePageNo(NMHDR* pNMHDR, LRESULT* pResult)
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	int nPage = GetDlgItemInt(IDC_EDIT_SOURE_PAGENO) - pNMUpDown->iDelta;
	SetDlgItemInt(IDC_EDIT_SOURE_PAGENO, nPage);
}

void CBackgroundDlg::OnChangeEditRotate()
{
	if (!m_bInitdone) {
		return;
	}
	if (m_pEdtRotate) {
		int n = m_pEdtRotate->GetInt();

		float scale = 0; float rotate = 0; float opacity = 0;
		m_pDesigner->GetBasicSettings(PAGEART_ELEMENT_TYPE_BACKGROUND, &scale, &rotate, &opacity);
		m_pDesigner->SetBasicSettings(PAGEART_ELEMENT_TYPE_BACKGROUND, scale, n, opacity);

		
		m_Preview.UpdateView();

		BOOL bSel = FALSE;
		int rs[4] = { 45, 0, -45, -90 };
		int nItem = m_cmbRotation.GetCount();
		for (int i = 0; i < nItem; i++) {
			CAmdEdt_DropItem* p = m_cmbRotation.GetItem(i);
			int index = p->GetItemData();
			if (index < 4 && index >= 0) {
				int r = rs[index];
				if (r == n) {
					bSel = TRUE;
					m_cmbRotation.SetCurSel(i);
					break;
				}
			}

		}
		if (!bSel) {
			CString cs;
			cs.Format(L"%dбу", n);
			m_cmbRotation.SetTitle(cs);
		}
	}
}
void CBackgroundDlg::OnChangeEditScale()
{
	if (!m_bInitdone) {
		return;
	}
	if (m_pEdtScale) {
		int n = m_pEdtScale->GetInt();

		m_ctlScale.SetPos(int(n));
		m_ctlScale.Invalidate();

		float scale = 0; float rotate = 0; float opacity = 0;
		m_pDesigner->GetBasicSettings(PAGEART_ELEMENT_TYPE_BACKGROUND, &scale, &rotate, &opacity);
		m_pDesigner->SetBasicSettings(PAGEART_ELEMENT_TYPE_BACKGROUND, -n / 100.f, rotate, opacity);

		m_Preview.UpdateView();

	}
}
void CBackgroundDlg::OnChangeEditOpacity()
{
	if (!m_bInitdone)	return;
	int op = m_pEdtOpacity->GetInt();
	m_ctlOpacity.SetPos(op);
	m_ctlOpacity.Invalidate();
	float n = op / 100.f;
	float scale = 0; float rotate = 0; float opacity = 0;
	m_pDesigner->GetBasicSettings(PAGEART_ELEMENT_TYPE_BACKGROUND, &scale, &rotate, &opacity);
	if (n == opacity) {
		return;
	}
	m_pDesigner->SetBasicSettings(PAGEART_ELEMENT_TYPE_BACKGROUND, scale, rotate, n);

	m_Preview.UpdateView();
}
void CBackgroundDlg::OnEditChange_Opacity()
{
	



}
void CBackgroundDlg::OnReleasedcaptureSdOpacity(NMHDR* pNMHDR, LRESULT* pResult)
{
	float fValue = (float)((CSliderCtrl*)GetDlgItem(IDC_SLIDER_OPACITY))->GetPos(),
		fDocValue = fValue / 100.0f;
	int v = fValue;
	m_pEdtOpacity->SetInt(v);
	m_ctlOpacity.Invalidate();

	float scale = 0; float rotate = 0; float opacity = 0;
	m_pDesigner->GetBasicSettings(PAGEART_ELEMENT_TYPE_BACKGROUND, &scale, &rotate, &opacity);
	m_pDesigner->SetBasicSettings(PAGEART_ELEMENT_TYPE_BACKGROUND, scale, rotate, fDocValue);


	m_Preview.UpdateView();
	*pResult = -1;


	InvalidateDemoView();
}
void CBackgroundDlg::OnReleasedcaptureSdScale(NMHDR* pNMHDR, LRESULT* pResult)
{
	float fValue = (float)m_ctlScale.GetPos();
	
	int v = fValue;
	if (v > 500) {
		v = 500;
	}
	m_pEdtScale->SetInt(v);
	m_ctlScale.Invalidate();

	float scale = 0; float rotate = 0; float opacity = 0;
	m_pDesigner->GetBasicSettings(PAGEART_ELEMENT_TYPE_BACKGROUND, &scale, &rotate, &opacity);
	m_pDesigner->SetBasicSettings(PAGEART_ELEMENT_TYPE_BACKGROUND, -fValue/100.f, rotate, opacity);

	
	m_Preview.UpdateView();
	*pResult = -1;
}

HBRUSH CBackgroundDlg::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
{
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CRect rcClient;
	pWnd->GetClientRect(rcClient);
	if (nCtlColor == CTLCOLOR_STATIC) {
		UINT uID = pWnd->GetDlgCtrlID();
		if (uID == IDC_STATIC_ROTATING
			|| uID == IDC_STATIC_SCALE
			|| uID == IDC_STATIC_OPACITY
			|| uID == IDC_STATIC_POSITION
			) {
			
		}
		
		pDC->FillSolidRect(rcClient, pSkinMgr->m_clrDlgBg.ToCOLORREF());
	}
	else if (nCtlColor == CTLCOLOR_EDIT) {
		
		
		pDC->SetTextColor(pSkinMgr->m_clrText91.ToCOLORREF());
		return CSkinMgr::Get()->ApplyDlgField(pDC, pWnd->IsWindowEnabled());
	}
	else if (nCtlColor == CTLCOLOR_BTN) {
		
		return (HBRUSH)::GetStockObject(WHITE_BRUSH);
	}

	if (NULL == m_hBgBrush) {
		m_hBgBrush = ::CreateSolidBrush(pSkinMgr->m_clrDlgBg.ToCOLORREF());
	}
	return m_hBgBrush;
}

void CBackgroundDlg::OnBnClickedBtnColor()
{
	if (!m_bInitdone) {
		return;
	}
	m_pDesigner->SetSource(PAGEART_ELEMENT_TYPE_BACKGROUND,
		PAGEARTS_SOURCETYPE_PATH,
		NULL, L"", "", 0);
	if ((DWORD)-1 != m_Color) {
		m_pDesigner->SetBackgroundOrTextColor(PAGEART_ELEMENT_TYPE_BACKGROUND, m_Color);
	}
	ShowSourceArea(PAGEARTS_SOURCETYPE_PATH);
	
	m_Preview.m_bRemoveLast = TRUE;
	m_Preview.UpdateView();
	CRect rcBound;
	GetImgSelBound(rcBound);
	rcBound.InflateRect(2, 2);
	InvalidateRect(rcBound);
}


void CBackgroundDlg::OnBnClickedBtnImage()
{
	if (!m_bInitdone) {
		return;
	}
	ShowSourceArea(PAGEARTS_SOURCETYPE_IMGAGE);
	CString csFile = L"";
	GetDlgItemText(IDC_EDIT_IMG, csFile);
	m_pDesigner->SetSource(PAGEART_ELEMENT_TYPE_BACKGROUND,
		PAGEARTS_SOURCETYPE_IMGAGE,
		NULL, csFile, "", 0);
	m_Preview.m_bRemoveLast = TRUE;
	m_Preview.UpdateView();

	CRect rcBound;
	GetImgSelBound(rcBound);
	rcBound.InflateRect(2, 2);
	InvalidateRect(rcBound);
}


void CBackgroundDlg::OnBnClickedBtnPdf()
{
	if (!m_bInitdone) {
		return;
	}
	ShowSourceArea(PAGEARTS_SOURCETYPE_PDF);

	CString csFile = L"";
	GetDlgItemText(IDC_EDIT_PDF, csFile);
	CStringA csPwd;
	BOOL bPDF = FALSE;
	int index = -1;
	if (!csFile.IsEmpty()) {
		int nPos = csFile.ReverseFind(L'.');
		if (nPos > 0) {
			CString csExt = csFile.Right(csFile.GetLength() - nPos - 1);
			if (0 == csExt.CompareNoCase(L"pdf")) {
				bPDF = TRUE;
				csPwd = m_pDesigner->GetPassword(PAGEART_ELEMENT_TYPE_BACKGROUND);
				index = m_pDesigner->GetSourceIndex(PAGEART_ELEMENT_TYPE_BACKGROUND);

				m_pDesigner->SetSource(PAGEART_ELEMENT_TYPE_BACKGROUND,
					PAGEARTS_SOURCETYPE_PDF,
					NULL, csFile, csPwd, index);
				
				
			}
		}
		
	}
	else {
		m_pDesigner->SetSource(PAGEART_ELEMENT_TYPE_BACKGROUND,
			PAGEARTS_SOURCETYPE_PDF,
			NULL, L"", "", 0);
	}
	m_Preview.m_bRemoveLast = TRUE;
	m_Preview.UpdateView();
	
	CRect rcBound;
	GetImgSelBound(rcBound);
	rcBound.InflateRect(2, 4);
	InvalidateRect(rcBound);
	
}


void CBackgroundDlg::OnBnClickedBtnSelcolor2()
{
	OnBtnColor();
}


void CBackgroundDlg::OnBnClickedPrtBtnPagerang()
{
	enum {
		SS_ALL,
		SS_EVEN,
		SS_ODD
	};
	CPagerangeDlg dlg;
	dlg.SetPageCount(m_pDesigner->GetDocument()->GetPageCount());


	int start_page = -1;
	int end_page = -1;
	int bOddPagesOnly = 0;
	int bEvenPagesOnly = 0;
	m_pDesigner->GetPageRange(PAGEART_ELEMENT_TYPE_BACKGROUND,
		&start_page, &end_page, &bOddPagesOnly, &bEvenPagesOnly);
	dlg.SetPageRange(start_page, end_page, bOddPagesOnly, bEvenPagesOnly);
	CRect rcBtn;
	m_btnPageRange.GetWindowRect(&rcBtn);
	dlg.m_rcShow = rcBtn;
	dlg.m_bShowAtTop = TRUE;
	if (IDOK == dlg.DoModal()) {
		if (dlg.m_bAllPages) {
			switch (dlg.m_uSubSet)
			{
			case SS_ALL:
				m_pDesigner->SetPageRange(PAGEART_ELEMENT_TYPE_BACKGROUND, -1, -1, 1, 1);
				break;
			case SS_EVEN:
				m_pDesigner->SetPageRange(PAGEART_ELEMENT_TYPE_BACKGROUND, -1, -1, 0, 1);
				break;
			case SS_ODD:
				m_pDesigner->SetPageRange(PAGEART_ELEMENT_TYPE_BACKGROUND, -1, -1, 1, 0);
				break;
			default:
				m_pDesigner->SetPageRange(PAGEART_ELEMENT_TYPE_BACKGROUND, -1, -1, 1, 1);
				break;
			}
		}
		else {
			
			switch (dlg.m_uSubSet)
			{
			case SS_ALL:
				m_pDesigner->SetPageRange(PAGEART_ELEMENT_TYPE_BACKGROUND, dlg.m_nFrom - 1, dlg.m_nTo - 1, 1, 1);
				break;
			case SS_EVEN:
				m_pDesigner->SetPageRange(PAGEART_ELEMENT_TYPE_BACKGROUND, dlg.m_nFrom - 1, dlg.m_nTo - 1, 0, 1);
				break;
			case SS_ODD:
				m_pDesigner->SetPageRange(PAGEART_ELEMENT_TYPE_BACKGROUND, dlg.m_nFrom - 1, dlg.m_nTo - 1, 1, 0);
				break;
			default:
				m_pDesigner->SetPageRange(PAGEART_ELEMENT_TYPE_BACKGROUND, dlg.m_nFrom - 1, dlg.m_nTo - 1, 1, 1);
				break;
			}
		}
	}
	
}



void CBackgroundDlg::OnBnClickedBtnSelImg()
{
	OnBtnBrowse(FALSE);
}


void CBackgroundDlg::OnBnClickedBtnSelPdf()
{
	OnBtnBrowse(TRUE);
}



LRESULT CBackgroundDlg::OnSelchangeCombo(WPARAM wParam, LPARAM lParam)
{
	
	
	
	if (!m_bInitdone) {
		return 0;
	}
	int ctrlID = (int)wParam;
	switch (ctrlID) {
	case IDC_COMBO_SETTEINGS:
		OnSelChangeSetting();
		break;
	case IDC_COMBO_BGSCALE:
	{
		CAmdEdt_DropItem* p = m_cmbRotation.GetCurSel();
		if (p) {
			int s = p->GetItemData();
			int rs[] = { 45, 0, -45, -90 };
			
			int r = rs[s];
			m_pEdtRotate->SetInt(r);

			float scale = 0; float rotate = 0; float opacity = 0;
			m_pDesigner->GetBasicSettings(PAGEART_ELEMENT_TYPE_BACKGROUND, &scale, &rotate, &opacity);
			m_pDesigner->SetBasicSettings(PAGEART_ELEMENT_TYPE_BACKGROUND, scale, r, opacity);

			
			m_Preview.UpdateView();
		}
	}
		break;
	case IDC_COMBO_BGOPACITY:
	{
		
	}
			break;
	}
	return 0;
}


void CBackgroundDlg::OnPaint()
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
	
	CRect rcView, rcDemo;
	GetDlgItem(IDC_STATIC_VIEWAREA)->GetWindowRect(&rcView);
	ScreenToClient(&rcView);
	
	CSkinMgr::DrawRoundRect(g, rcView, 6, 1,
		pSkinMgr->m_clrDlgBlockBorder, TRUE, pSkinMgr->m_clrDlgBlockBg);
	







	
	GetDlgItem(IDC_STATIC_DEMOAREA)->GetWindowRect(&rcDemo);
	ScreenToClient(&rcDemo);
	
	CSkinMgr::FilleRect(g, rcDemo, pSkinMgr->m_clrDlgPageDesignContentBlock);

	
	UINT uStcs[2] = { IDC_STATIC_BACKGROUND, IDC_STATIC_APPEARANCE };
	int n = sizeof(uStcs) / sizeof(UINT);
	for (int i = 0; i < n; i++) {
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

	UINT uStcs2[4] = { IDC_STATIC_COLOR, IDC_STATIC_ROTATING,IDC_STATIC_SCALE,IDC_STATIC_OPACITY };
	n = sizeof(uStcs2) / sizeof(UINT);
	for (int i = 0; i < n; i++) {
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

	if (m_btnImg.GetCheck() == BST_CHECKED) {
		CRect rcEdit;
		GetDlgItem(IDC_EDIT_IMG)->GetWindowRect(&rcEdit);
		
		ScreenToClient(&rcEdit);
		rcEdit.InflateRect(1, 2);
		
		CSkinMgr::DrawRoundRect(g, rcEdit, 6, 1,
			pSkinMgr->m_clrDlgEditBorder, FALSE, 0);
	}
	else if (m_btnPDF.GetCheck() == BST_CHECKED) {
		CRect rcEdit;
		GetDlgItem(IDC_EDIT_PDF)->GetWindowRect(&rcEdit);
		ScreenToClient(&rcEdit);
		rcEdit.InflateRect(1, 2);
		CSkinMgr::DrawRoundRect(g, rcEdit, 6, 1,
			pSkinMgr->m_clrDlgEditBorder, FALSE, 0);


		CRect rcIndex;
		GetDlgItem(IDC_EDIT_SOURE_PAGENO)->GetWindowRect(&rcIndex);
		ScreenToClient(&rcIndex);
		rcIndex.InflateRect(1, 1);
		CSkinMgr::DrawRoundRect(g, rcIndex, 6, 1,
			pSkinMgr->m_clrDlgEditBorder, TRUE, pSkinMgr->m_clrDlgBg);
	}
	else if (m_btnColor.GetCheck() == BST_CHECKED) {
		
















	}
	DrawDemoView(&memDC);
	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	memBmp.DeleteObject();
	memDC.DeleteDC();
}

void CBackgroundDlg::GetImgSelBound(CRect& rcBound)
{
	CRect rcEdit, rcBrows;
	GetDlgItem(IDC_EDIT_IMG)->GetWindowRect(&rcEdit);
	GetDlgItem(IDC_BTN_SEL_IMG)->GetWindowRect(&rcBrows);
	ScreenToClient(&rcEdit);
	ScreenToClient(&rcBrows);
	CRect rcDemo;
	GetDlgItem(IDC_STATIC_DEMOAREA)->GetWindowRect(&rcDemo);
	ScreenToClient(&rcDemo);
	rcBound = rcEdit;
	rcBound.left = rcDemo.left;
	rcBound.right = rcDemo.right;
}


void CBackgroundDlg::OnTimer(UINT_PTR nIDEvent)
{
	
	if (1 == nIDEvent) {
		CString cs;
		GetDlgItemText(IDC_EDIT_SOURE_PAGENO, cs);
		if (cs.IsEmpty()) {
			return;
		}
		KillTimer(1);

		int nPage = GetDlgItemInt(IDC_EDIT_SOURE_PAGENO);
		int nPageCount = m_nPDFSoucePages;
		if (nPage > nPageCount) {
			nPage = nPageCount;
			SetDlgItemInt(IDC_EDIT_SOURE_PAGENO, nPage);
		}
		if (nPage < 1) {
			nPage = 1;
			SetDlgItemInt(IDC_EDIT_SOURE_PAGENO, 1);
		}

		CString csFile = m_pDesigner->GetSourceFilePath(PAGEART_ELEMENT_TYPE_BACKGROUND);
		
		
		m_pDesigner->SetSource(PAGEART_ELEMENT_TYPE_BACKGROUND,
			PAGEARTS_SOURCETYPE_PDF,
			NULL, csFile, "", nPage-1);
		m_Preview.UpdateView();

		LoadDemoPDFView();
		InvalidateDemoView();
	}
	CDialogEx::OnTimer(nIDEvent);
}

LRESULT CBackgroundDlg::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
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
void CBackgroundDlg::OnNcPaint()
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
		CString csTitle = m_csTitle;
	
	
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

void CBackgroundDlg::OnNcCalcSize(BOOL bCalcValidRects, NCCALCSIZE_PARAMS* lpncsp)
{
	

	if (bCalcValidRects) {

		CRect& rc = (CRect&)lpncsp->rgrc[0];
		rc.top += m_nTitleHeight;
		
		
		
		rc.left += m_nFrameWidth;
		rc.bottom -= m_nFrameWidth;
		rc.right -= m_nFrameWidth;
	}

}
LRESULT CBackgroundDlg::OnNcHitTest(CPoint point)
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



BOOL CBackgroundDlg::OnNcActivate(BOOL bActive)
{
	OnNcPaint();
	return TRUE;
}

void CBackgroundDlg::OnNcLButtonDblClk(UINT nHitTest, CPoint point)
{

}

void CBackgroundDlg::OnNcLButtonDown(UINT nHitTest, CPoint point)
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

void CBackgroundDlg::OnNcLButtonUp(UINT nHitTest, CPoint point)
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
void CBackgroundDlg::OnNcRButtonDown(UINT nHitTest, CPoint point)
{
	CRect rtButton;
	CRect rcWindow;
	GetWindowRect(&rcWindow);
	CPoint pt = point;
	pt.x -= rcWindow.left;
	pt.y -= rcWindow.top;

	CDialogEx::OnNcRButtonDown(nHitTest, point);
}
void CBackgroundDlg::OnNcRButtonUp(UINT nHitTest, CPoint point)
{
	CDialogEx::OnNcRButtonUp(nHitTest, point);
}
void CBackgroundDlg::OnNcMouseMove(UINT nHitTest, CPoint point)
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

void CBackgroundDlg::OnNcMouseHover(UINT nFlags, CPoint point)
{
	m_bNCHovering = TRUE;
}

void CBackgroundDlg::OnNcMouseLeave()
{
	m_bNCTracking = FALSE;
	m_bNCHovering = FALSE;
	m_bNcLBtnDown = FALSE;

	m_bHoverCloseBtn = FALSE;
	OnNcPaint();
}


BOOL CBackgroundDlg::OnNcCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (!CDialogEx::OnNcCreate(lpCreateStruct))
		return FALSE;
	InitTitleBar();

	return TRUE;
}
void CBackgroundDlg::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);
	if (nType != SIZE_MINIMIZED && nType != SIZE_MAXHIDE) {
		if (m_Rgn.GetSafeHandle()) {
			m_Rgn.DeleteObject();
		}

		CRect rc;
		GetWindowRect(&rc); 
		rc -= rc.TopLeft();
		m_Rgn.CreateRoundRectRgn(rc.left, rc.top, rc.right + 1, rc.bottom + 1, 5, 5); 
		SetWindowRgn(m_Rgn, TRUE); 
	}

	if (nType == SIZE_MAXIMIZED ||
		nType == SIZE_RESTORED) {
		OnNcPaint();
	}
}
BOOL CBackgroundDlg::PreTranslateMessage(MSG* pMsg)
{
	m_TipCtrl.RelayEvent(pMsg);
	if (WM_SYSKEYDOWN == pMsg->message && pMsg->wParam == VK_MENU) {
		return TRUE;
	}
	return CDialogEx::PreTranslateMessage(pMsg);
 }
void CBackgroundDlg::InitTitleBar()
{
	m_nTitleHeight = 50;
	m_nFrameWidth = ::GetSystemMetrics(SM_CXFRAME);
	m_bNCHovering = FALSE;
	m_bNCTracking = FALSE;
	m_bNcLBtnDown = FALSE;
	
}

void CBackgroundDlg::DrawDemoView(CDC* pDC)
{
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	Gdiplus::Graphics g(pDC->GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality); 

	CRect rcArea;
	GetDlgItem(IDC_STATIC_DEMOAREA)->GetWindowRect(&rcArea);
	ScreenToClient(&rcArea);
	pDC->FillSolidRect(&rcArea, pSkinMgr->m_clrDlgBg.ToCOLORREF());
	{
		CRect rcT;
		m_btnColor.GetWindowRect(&rcT);
		ScreenToClient(&rcT);
		rcArea.left = min(rcT.left, rcArea.left);
		CRect rcP;
		m_btnPDF.GetWindowRect(&rcP);
		ScreenToClient(&rcP);
		rcArea.right = max(rcP.right, rcArea.right);

		CSkinMgr::DrawRoundRect(g, rcArea, 2, 1,
			CSkinMgr::Get()->m_clrDlgBlockBorder, TRUE, CSkinMgr::Get()->m_clrDlgBlockBg);
	}

	CRect rcView;
	GetDlgItem(IDC_STATIC_DEMOVIEW)->GetWindowRect(&rcView);
	ScreenToClient(&rcView);
	pDC->FillSolidRect(&rcView, pSkinMgr->m_clrDlgBg.ToCOLORREF());

	CRect rcBottom;
	if (m_btnImg.GetCheck() == BST_CHECKED) {
		CString csImg;
		GetDlgItemText(IDC_EDIT_IMG, csImg);
		if (!csImg.IsEmpty()) {
			CImage img;
			if (E_FAIL == img.Load(csImg)) {
				return;
			}
			int img_w = img.GetWidth();
			int img_h = img.GetHeight();
			float scale_w = (float)rcView.Width() / (float)img_w;
			float scale_h = (float)rcView.Height() / (float)img_h;
			float sc = min(scale_w, scale_h);
			img_w *= sc;
			img_h *= sc;
			int left = rcView.left + (rcView.Width() - img_w) / 2;
			int top = rcView.top + (rcView.Height() - img_h) / 2;
			CRect rcBanner = rcView;
			rcBanner.top = top;
			rcBanner.left = left;
			rcBanner.right = left + img_w;
			rcBanner.bottom = top + img_h;
			img.Draw(pDC->GetSafeHdc(), rcBanner);
		}
		m_btnImg.GetWindowRect(&rcBottom);
		ScreenToClient(&rcBottom);

	}
	else if (m_btnPDF.GetCheck() == BST_CHECKED) {
		CString csPDF;
		GetDlgItemText(IDC_EDIT_PDF, csPDF);
		if (!csPDF.IsEmpty()) {
			if (m_pPageBmp) {
				IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
				pWinDC->Attach(pDC->GetSafeHdc());
				pWinDC->SetDIBits(m_pPageBmp, rcView.left, rcView.top, DIB_BLEND_NORMAL);
				pWinDC->Release();
			}

		}
		m_btnPDF.GetWindowRect(&rcBottom);
		ScreenToClient(&rcBottom);
	}
	else {
		if (m_Color != (DWORD)-1) {
			CRect rcInner = rcView;
			
			PDSDK_PATHPOINT pts[5] = { {rcInner.left, rcInner.top, PDSDK_PT_MOVETO},{rcInner.right, rcInner.top, PDSDK_PT_LINETO},
									{rcInner.right, rcInner.bottom, PDSDK_PT_LINETO},{rcInner.left, rcInner.bottom, PDSDK_PT_LINETO},{rcInner.left, rcInner.top, PDSDK_PT_LINETO} };

			IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
			pWinDC->Attach(pDC->GetSafeHdc());
			int nOp = m_ctlOpacity.GetPos() / 100.f*255.f;
			BYTE r = GetRValue(m_Color); BYTE g = GetGValue(m_Color); BYTE b = GetBValue(m_Color);
			pWinDC->DrawPath(pts, 5, 1, 0, COLOR_ARGB_MAKE(nOp, r, g, b), PDSDK_FILL_ALTERNATE);

			pWinDC->Release();
		}

		m_btnColor.GetWindowRect(&rcBottom);
		ScreenToClient(&rcBottom);
	}

	int y = rcBottom.bottom;
	rcBottom.top = rcBottom.bottom - 1;
	rcBottom.bottom += 2;
	CSkinMgr::FilleRect(g, rcBottom, CSkinMgr::Get()->m_clrDlgBlockBg);
	
}

void CBackgroundDlg::InvalidateDemoView()
{
	

	CRect rcView;
	GetDlgItem(IDC_STATIC_DEMOVIEW)->GetWindowRect(&rcView);
	ScreenToClient(&rcView);
	InvalidateRect(rcView);
}

static IPDF_DIBitmap* _LoadBmp(const CString& csImg, int iPage, int op,  int width, int height) {
	IPDF_Document* pDoc = PDSDK_NewDocument();
	int n = pDoc->Open(csImg);
	if (n != 0) {
		PDSDK_ReleaseDocument(pDoc);
		return NULL;
	}

	IPDF_Page* pPage = pDoc->GetPage(iPage);
	pPage->ParseContent();

	IPDF_Matrix* pCTM = PDSDK_NewMatrix();
	pPage->GetDisplayMatrix(pCTM, 0, 0, width, height, 0);
	IPDF_DIBitmap* pBmp = PDSDK_NewDIBitmap(DIB_ARGB, width, height);
	pBmp->Clear(COLOR_ARGB_MAKE(op, 255, 255, 255));
	IPDF_RenderContext* pRender = PDSDK_NewRenderContext();
	pRender->Create(pPage, pCTM);
	RENDER_OPTION opt;
	opt.m_BackColor = COLOR_ARGB_MAKE(op, 255, 255, 255);
	opt.m_ForeColor = COLOR_ARGB_MAKE(op, 0, 0, 0);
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

void CBackgroundDlg::LoadDemoPDFView()
{
	CString csPDF;
	GetDlgItemText(IDC_EDIT_PDF, csPDF);
	if (!csPDF.IsEmpty()) {
		int iPage = GetDlgItemInt(IDC_EDIT_SOURE_PAGENO)-1;
		if (iPage < 0) {
			return;
		}
		if (m_pPageBmp) {
			m_pPageBmp->Release();
		}
		CRect rcView;
		GetDlgItem(IDC_STATIC_DEMOVIEW)->GetWindowRect(&rcView);
		int nOp = m_ctlOpacity.GetPos() / 100.f*255.f;
		m_pPageBmp = _LoadBmp(csPDF, iPage, nOp, rcView.Width(), rcView.Height());
	}
}
void CBackgroundDlg::GotoPage() {
	
	m_Preview.SetCurPageView(m_iCurPage);
	m_Preview.UpdateView();
	
}
void CBackgroundDlg::OnPageChanged()
{
	m_iCurPage = m_pSelPagePane->GetCurPage();
	GotoPage();
}