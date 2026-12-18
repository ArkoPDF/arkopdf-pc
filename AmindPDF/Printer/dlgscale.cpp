

#include "pch.h"
#include "pdfprint.h"
#include "dlgscale.h"
#include "dlgprinter.h"
#include "../Amd_Language.h"
#include "../SkinMgr/SkinMgr.h"

CPDE_PrinterScaleDlg::CPDE_PrinterScaleDlg(CWnd* pParent )
	: CDialogEx(CPDE_PrinterScaleDlg::IDD, pParent)
{
	m_bchkPaperBySize = FALSE;
	m_hBgBrush = NULL;
	m_dbZoomPercent = 0;
}

CPDE_PrinterScaleDlg::~CPDE_PrinterScaleDlg()
{
	if (m_hBgBrush) {
		::DeleteObject(m_hBgBrush);
	}
}

void CPDE_PrinterScaleDlg::DoDataExchange(CDataExchange* pDX)
{
	
	DDX_Control(pDX, IDC_PRT_EDIT_SIZE_CUSTOM,      m_edtCustomScale);
	DDX_Check(pDX, IDC_PRT_CHECK_SIZE_CHOOSEPAPER,         m_bchkPaperBySize);

	DDX_Control(pDX, IDC_PRT_RADIO_SIZE_ACTUAL, m_rdoActual);
	DDX_Control(pDX, IDC_PRT_RADIO_SIZE_FIT, m_rdoFit);
	DDX_Control(pDX, IDC_PRT_RADIO_SIZE_SHRINK, m_rdoSheet);
	DDX_Control(pDX, IDC_PRT_RADIO_SIZE_ACTUAL, m_rdoActual);
	DDX_Control(pDX, IDC_PRT_RADIO_SIZE_CUSTOM, m_rdoCustom);
	DDX_Control(pDX, IDC_PRT_CHECK_SIZE_CHOOSEPAPER, m_chkPaper);

}


BEGIN_MESSAGE_MAP(CPDE_PrinterScaleDlg, CDialogEx)
	ON_BN_CLICKED(IDC_PRT_RADIO_SIZE_ACTUAL, OnRadioScaleNone)
	ON_BN_CLICKED(IDC_PRT_RADIO_SIZE_FIT, OnRadioScaleFitToPrinterMargins)
	ON_BN_CLICKED(IDC_PRT_RADIO_SIZE_SHRINK, OnRadioScaleReduceToPrinterSheet)
	ON_BN_CLICKED(IDC_PRT_RADIO_SIZE_CUSTOM, OnRadioScaleCustom)
	ON_BN_CLICKED(IDC_PRT_CHECK_SIZE_CHOOSEPAPER, OnCheckPaperBySize)
	ON_EN_UPDATE(IDC_PRT_EDIT_SIZE_CUSTOM, OnUpdateEditCustomScale)
	ON_WM_CTLCOLOR()
	ON_EN_CHANGE(IDC_PRT_EDIT_SIZE_CUSTOM, &CPDE_PrinterScaleDlg::OnEnChangePrtEditSizeCustom)
	ON_WM_TIMER()
	ON_WM_ERASEBKGND()
END_MESSAGE_MAP()

BOOL CPDE_PrinterScaleDlg::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;
}
HBRUSH CPDE_PrinterScaleDlg::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
{
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	UINT uID = pWnd->GetDlgCtrlID();
	CRect rcClient;
	pWnd->GetClientRect(rcClient);
	if (nCtlColor == CTLCOLOR_STATIC) {
		pDC->FillSolidRect(rcClient, pSkinMgr->m_clrDlgBg.ToCOLORREF());
		pDC->SetTextColor(RGB(0, 0, 0));
	}
	else if (nCtlColor == CTLCOLOR_EDIT) {
		
		pDC->SelectObject(GetFont());
		return CSkinMgr::Get()->ApplyDlgField(pDC, pWnd->IsWindowEnabled());
	}
	if (m_hBgBrush == NULL) {
		m_hBgBrush = ::CreateSolidBrush(pSkinMgr->m_clrDlgBg.ToCOLORREF());
	}
	return m_hBgBrush;
}





BOOL CPDE_PrinterScaleDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));
	ModifyStyleEx(0, WS_EX_CONTROLPARENT);
	CPDE_PrinterDlg*pdlgPrinter = ((CPDE_PrinterDlg*)m_pParent);
	if (pdlgPrinter==NULL) return TRUE;

	
	this->m_edtCustomScale.InitProvider(pdlgPrinter->m_pReader_PrintProvider);
	this->m_edtCustomScale.RE_InitDB(0.1,800,100);
	this->m_edtCustomScale.RE_SetStepNumDB(0.1);

	
	this->m_bchkPaperBySize= pdlgPrinter->m_pLyti->IsPaperBySize();
	
	int nPageScale = pdlgPrinter->m_pLyti->GetPageScaleType();
	if (nPageScale==PRINT_ZOOM_MODE_CUSTOM_SCALES){
		m_edtCustomScale.ShowWindow(SW_SHOW);
		m_edtCustomScale.EnableWindow(TRUE);
		GetDlgItem(IDC_PRT_CHECK_SIZE_CHOOSEPAPER)->ShowWindow(SW_HIDE);
	}
	else{
		m_edtCustomScale.EnableWindow(FALSE);
	
		
	}
	
	m_chkPaper.SetBgClr(pSkinMgr->m_clrDlgBg);
	m_chkPaper.LoadColorsFromSkinMgr();
	CAmdEdt_RadioBtn* rdos[4] = { &m_rdoActual,&m_rdoFit,&m_rdoSheet,&m_rdoCustom };
	for (int i = 0; i < sizeof(rdos) / sizeof(CAmdEdt_RadioBtn*); i++) {
		
		
		rdos[i]->SetBgClr(pSkinMgr->m_clrDlgBg);
		rdos[i]->LoadColorsFromSkinMgr();
	}
	
	for (int i = 0; i < sizeof(rdos) / sizeof(CAmdEdt_RadioBtn*); i++) {
		for (int j = 0; j < sizeof(rdos) / sizeof(CAmdEdt_RadioBtn*); j++) {
			if (i == j) continue;
			rdos[i]->AddSibling(rdos[j]);
		}
	}
	m_rdoFit.SetCheck(BST_CHECKED);
	OnRadioScaleFitToPrinterMargins();
	
	this->UpdateData(FALSE);
	return TRUE;
}

BOOL CPDE_PrinterScaleDlg::PreTranslateMessage(MSG* pMsg) 
{
	if (WM_SYSKEYDOWN == pMsg->message && pMsg->wParam == VK_MENU) {
		return TRUE;
	}
	if(pMsg->message== WM_KEYDOWN){ 
		if (pMsg->wParam==VK_ESCAPE)
		{
			if (m_pParent)
				((CPDE_PrinterDlg*)m_pParent)->DoCancel();
			return TRUE;
		}
		else if (pMsg->wParam==VK_RETURN)
		{
			return TRUE;
		}
	}
	return CDialogEx::PreTranslateMessage(pMsg);
}

void CPDE_PrinterScaleDlg::SetWindowTextCustomScale(CString csScale)
{
	m_edtCustomScale.SetWindowText(csScale);
}

void CPDE_PrinterScaleDlg::DoSelChangeCustomScale(double dbCustomScale)
{
	m_edtCustomScale.EnableWindow(TRUE);
	m_edtCustomScale.ShowWindow(SW_SHOW);
	m_edtCustomScale.RE_SetNumDB(dbCustomScale);
}

void CPDE_PrinterScaleDlg::InitButton()
{
	CPDE_PrinterDlg*pdlgPrinter = ((CPDE_PrinterDlg*)m_pParent);
	if (pdlgPrinter==NULL) return;

	int nPageScale = pdlgPrinter->m_pLyti->GetPageScaleType();
	if (nPageScale==PRINT_ZOOM_MODE_NONE){
		this->CheckDlgButton(IDC_PRT_CHECK_SIZE_CHOOSEPAPER,BST_CHECKED);
		this->CheckDlgButton(IDC_PRT_RADIO_SIZE_FIT,0);
		this->CheckDlgButton(IDC_PRT_RADIO_SIZE_SHRINK,0);
		this->CheckDlgButton(IDC_PRT_RADIO_SIZE_CUSTOM,0);
	}
	else if (nPageScale==PRINT_ZOOM_MODE_FIT_PAPER){
		this->CheckDlgButton(IDC_PRT_CHECK_SIZE_CHOOSEPAPER,0);
		this->CheckDlgButton(IDC_PRT_RADIO_SIZE_FIT,BST_CHECKED);
		this->CheckDlgButton(IDC_PRT_RADIO_SIZE_SHRINK,0);
		this->CheckDlgButton(IDC_PRT_RADIO_SIZE_CUSTOM,0);
	}
	else if (nPageScale==PRINT_ZOOM_MODE_REDUCE_PAPER){
		this->CheckDlgButton(IDC_PRT_CHECK_SIZE_CHOOSEPAPER,0);
		this->CheckDlgButton(IDC_PRT_RADIO_SIZE_FIT,0);
		this->CheckDlgButton(IDC_PRT_RADIO_SIZE_SHRINK,BST_CHECKED);
		this->CheckDlgButton(IDC_PRT_RADIO_SIZE_CUSTOM,0);
	}
	else if (nPageScale==PRINT_ZOOM_MODE_CUSTOM_SCALES){
		this->CheckDlgButton(IDC_PRT_CHECK_SIZE_CHOOSEPAPER,0);
		this->CheckDlgButton(IDC_PRT_RADIO_SIZE_FIT,0);
		this->CheckDlgButton(IDC_PRT_RADIO_SIZE_SHRINK,0);
		this->CheckDlgButton(IDC_PRT_RADIO_SIZE_CUSTOM,BST_CHECKED);
	}
}



void CPDE_PrinterScaleDlg::OnRadioScaleNone()
{
	m_edtCustomScale.EnableWindow(FALSE);

	
	if (!GetDlgItem(IDC_PRT_CHECK_SIZE_CHOOSEPAPER)->IsWindowVisible())
		GetDlgItem(IDC_PRT_CHECK_SIZE_CHOOSEPAPER)->ShowWindow(SW_SHOW);
	CPDE_PrinterDlg*pdlgPrinter = ((CPDE_PrinterDlg*)m_pParent);
	if (pdlgPrinter==NULL) return;

	pdlgPrinter->m_pLyti->SetPageScaleType(PRINT_ZOOM_MODE_NONE);
	pdlgPrinter->DoChangePrintHandlingType(PRINT_ZOOM_MODE_NONE);
}

void CPDE_PrinterScaleDlg::OnRadioScaleFitToPrinterMargins()
{
	m_edtCustomScale.EnableWindow(FALSE);

	
	if (!GetDlgItem(IDC_PRT_CHECK_SIZE_CHOOSEPAPER)->IsWindowVisible())
		GetDlgItem(IDC_PRT_CHECK_SIZE_CHOOSEPAPER)->ShowWindow(SW_SHOW);
	CPDE_PrinterDlg*pdlgPrinter = ((CPDE_PrinterDlg*)m_pParent);
	if (pdlgPrinter==NULL) return;

	pdlgPrinter->m_pLyti->SetPageScaleType(PRINT_ZOOM_MODE_FIT_PAPER);
	pdlgPrinter->DoChangePrintHandlingType(PRINT_ZOOM_MODE_FIT_PAPER);
}

void CPDE_PrinterScaleDlg::OnRadioScaleReduceToPrinterSheet()
{
	m_edtCustomScale.EnableWindow(FALSE);

	
	if (!GetDlgItem(IDC_PRT_CHECK_SIZE_CHOOSEPAPER)->IsWindowVisible())
		GetDlgItem(IDC_PRT_CHECK_SIZE_CHOOSEPAPER)->ShowWindow(SW_SHOW);
	CPDE_PrinterDlg*pdlgPrinter = ((CPDE_PrinterDlg*)m_pParent);
	if (pdlgPrinter==NULL) return;

	pdlgPrinter->m_pLyti->SetPageScaleType(PRINT_ZOOM_MODE_REDUCE_PAPER);
	pdlgPrinter->DoChangePrintHandlingType(PRINT_ZOOM_MODE_REDUCE_PAPER);
}

void CPDE_PrinterScaleDlg::OnRadioScaleCustom()
{
	m_edtCustomScale.EnableWindow(TRUE);
	m_edtCustomScale.ShowWindow(SW_SHOW);
	
	GetDlgItem(IDC_PRT_CHECK_SIZE_CHOOSEPAPER)->ShowWindow(SW_HIDE);
	CPDE_PrinterDlg*pdlgPrinter = ((CPDE_PrinterDlg*)m_pParent);
	if (pdlgPrinter==NULL) return;

	pdlgPrinter->m_pLyti->SetPageScaleType(PRINT_ZOOM_MODE_CUSTOM_SCALES);
	pdlgPrinter->DoChangePrintHandlingType(PRINT_ZOOM_MODE_CUSTOM_SCALES);
}


void CPDE_PrinterScaleDlg::OnCheckPaperBySize()
{
	CPDE_PrinterDlg*pdlgPrinter = ((CPDE_PrinterDlg*)m_pParent);
	if (pdlgPrinter==NULL) return;

	this->UpdateData(TRUE);
	pdlgPrinter->m_pLyti->SetPaperBySize(m_bchkPaperBySize);
	pdlgPrinter->m_bUncheckPaperBySize = !m_bchkPaperBySize;
	
	
	CRect rcPreview;
	pdlgPrinter->GetPreviewWindowRect(rcPreview);
	pdlgPrinter->ScreenToClient(rcPreview);
	pdlgPrinter->InvalidateRect(rcPreview);
	pdlgPrinter->GotoPage();
}



void CPDE_PrinterScaleDlg::OnUpdateEditCustomScale() 
{
	CPDE_PrinterDlg*pdlgPrinter = ((CPDE_PrinterDlg*)m_pParent);
	if (pdlgPrinter==NULL) return;

	double dbZoomPercent = m_edtCustomScale.RE_GetDBNum();
	double dbZoom = dbZoomPercent/100.0;
	if(dbZoom!=0)
	{
		if (dbZoom==pdlgPrinter->m_pLyti->GetLayoutScale()) return;
		
		pdlgPrinter->m_pLyti->SetLayoutScale (dbZoom) ;
		pdlgPrinter->m_dbCustomScale = dbZoomPercent;
		
		pdlgPrinter->GotoPage();
		
	}
}

void CPDE_PrinterScaleDlg::SetEnableAllWindows(BOOL beEnable)
{
	this->GetDlgItem(IDC_PRT_CHECK_SIZE_CHOOSEPAPER)->EnableWindow(beEnable);
	this->GetDlgItem(IDC_PRT_RADIO_SIZE_FIT)->EnableWindow(beEnable);
	this->GetDlgItem(IDC_PRT_RADIO_SIZE_SHRINK)->EnableWindow(beEnable);
	this->GetDlgItem(IDC_PRT_RADIO_SIZE_CUSTOM)->EnableWindow(beEnable);
	m_edtCustomScale.EnableWindow(beEnable);
	
	this->GetDlgItem(IDC_PRT_CHECK_SIZE_CHOOSEPAPER)->EnableWindow(beEnable);
}

void CPDE_PrinterScaleDlg::SetCustomScaleFocus()
{
	m_edtCustomScale.SetFocus();
}

CString CPDE_PrinterScaleDlg::GetCustomScaleText()
{
	CString szNum;
	m_edtCustomScale.GetWindowText(szNum);
	return szNum;
}

void CPDE_PrinterScaleDlg::DoShowCustomScale(BOOL beShow)
{
	UINT nShow = beShow?SW_SHOW:SW_HIDE;
	m_edtCustomScale.ShowWindow(nShow);
	
}

void CPDE_PrinterScaleDlg::DoShowPageBySize(BOOL beShow)
{
	UINT nShow = beShow?SW_SHOW:SW_HIDE;
	GetDlgItem(IDC_PRT_CHECK_SIZE_CHOOSEPAPER)->ShowWindow(beShow);
}

void CPDE_PrinterScaleDlg::InitRadioWindowText()
{
	CPDE_PrinterDlg*pdlgPrinter = ((CPDE_PrinterDlg*)m_pParent);
	if (pdlgPrinter==NULL) return;

}

void CPDE_PrinterScaleDlg::OnEnChangePrtEditSizeCustom()
{
	
	
	
	

	
	m_dbZoomPercent = m_edtCustomScale.RE_GetDBNum();
	
	SetTimer(1, 500, NULL);
}


void CPDE_PrinterScaleDlg::OnTimer(UINT_PTR nIDEvent)
{
	
	double dbZoomPercent = m_edtCustomScale.RE_GetDBNum();
	CString cs;
	m_edtCustomScale.GetWindowText(cs);
	dbZoomPercent = _wtof(cs);
	if (dbZoomPercent != m_dbZoomPercent) {
		m_edtCustomScale.RE_SetNumDB(dbZoomPercent);
		CPDE_PrinterDlg*pdlgPrinter = ((CPDE_PrinterDlg*)m_pParent);
		if (pdlgPrinter) {
			pdlgPrinter->m_pLyti->SetPageScaleType(PRINT_ZOOM_MODE_CUSTOM_SCALES);
			pdlgPrinter->DoChangePrintHandlingType(PRINT_ZOOM_MODE_CUSTOM_SCALES);
		}
		
	}
	KillTimer(1);
	CDialogEx::OnTimer(nIDEvent);
}
