


#include "pch.h"
#include "AmindPDF.h"
#include "Output_CreatePDFOutPutDlg.h"
#include "afxdialogex.h"
#include "Utilities.h"
#include "Amd_Language.h"





IMPLEMENT_DYNAMIC(CCreatePDFOutPutDlg, CDialogEx)

CCreatePDFOutPutDlg::CCreatePDFOutPutDlg(CWnd* pParent )
	: CDialogEx(IDD_CREATEPDF_OUTPUT, pParent)
{
	m_bAllInOne = TRUE;
	m_bOpen = TRUE;
	m_bSameFolder = TRUE;
	m_csFolder = L"";
}

CCreatePDFOutPutDlg::~CCreatePDFOutPutDlg()
{
}

void CCreatePDFOutPutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CCreatePDFOutPutDlg, CDialogEx)
	ON_BN_CLICKED(IDC_CHECK_OPEN, &CCreatePDFOutPutDlg::OnBnClickedCheckOpen)
	ON_BN_CLICKED(IDC_RADIO_ALLINONE, &CCreatePDFOutPutDlg::OnBnClickedRadioAllinone)
	ON_BN_CLICKED(IDC_RADIO_SINGLE, &CCreatePDFOutPutDlg::OnBnClickedRadioSingle)
	ON_BN_CLICKED(IDC_RADIO_SAMEFOLDER, &CCreatePDFOutPutDlg::OnBnClickedRadioSamefolder)
	ON_BN_CLICKED(IDC_RADIO_SELECTFOLDER, &CCreatePDFOutPutDlg::OnBnClickedRadioSelectfolder)
	ON_BN_CLICKED(IDC_BUTTON1, &CCreatePDFOutPutDlg::OnBnClickedButton1)
	ON_WM_CTLCOLOR()
END_MESSAGE_MAP()

HBRUSH CCreatePDFOutPutDlg::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
{
	return (HBRUSH)::GetStockObject(WHITE_BRUSH);
	
}


BOOL CCreatePDFOutPutDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	_SetDialogFont(this);
	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));
	if (m_bAllInOne) {
		CheckDlgButton(IDC_RADIO_ALLINONE, BST_CHECKED);
		CheckDlgButton(IDC_RADIO_SINGLE, BST_UNCHECKED);
		CheckDlgButton(IDC_CHECK_OPEN, BST_CHECKED);
		GetDlgItem(IDC_CHECK_OPEN)->EnableWindow(FALSE);

		CheckDlgButton(IDC_RADIO_SAMEFOLDER, BST_UNCHECKED);
		CheckDlgButton(IDC_RADIO_SELECTFOLDER, BST_UNCHECKED);
		GetDlgItem(IDC_RADIO_SAMEFOLDER)->EnableWindow(FALSE);
		GetDlgItem(IDC_RADIO_SELECTFOLDER)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDIT_FOLDER)->EnableWindow(FALSE);
		GetDlgItem(IDC_BUTTON1)->EnableWindow(FALSE);
		m_csFolder = L"";
	}
	else {
		CheckDlgButton(IDC_RADIO_ALLINONE, BST_UNCHECKED);
		CheckDlgButton(IDC_RADIO_SINGLE, BST_CHECKED);
		CheckDlgButton(IDC_CHECK_OPEN, BST_UNCHECKED);
		GetDlgItem(IDC_CHECK_OPEN)->EnableWindow(FALSE);
		GetDlgItem(IDC_RADIO_SAMEFOLDER)->EnableWindow(TRUE);
		GetDlgItem(IDC_RADIO_SELECTFOLDER)->EnableWindow(TRUE);
		if (m_bSameFolder) {
			CheckDlgButton(IDC_RADIO_SAMEFOLDER, BST_CHECKED);
			CheckDlgButton(IDC_RADIO_SELECTFOLDER, BST_UNCHECKED);
			GetDlgItem(IDC_EDIT_FOLDER)->EnableWindow(FALSE);
			GetDlgItem(IDC_BUTTON1)->EnableWindow(FALSE);
			m_csFolder = L"";
		}
		else {
			CheckDlgButton(IDC_RADIO_SAMEFOLDER, BST_UNCHECKED);
			CheckDlgButton(IDC_RADIO_SELECTFOLDER, BST_CHECKED);
			GetDlgItem(IDC_EDIT_FOLDER)->EnableWindow(TRUE);
			GetDlgItem(IDC_BUTTON1)->EnableWindow(TRUE);
			m_csFolder = L"";
		}
	}

	

	return TRUE;
}

void CCreatePDFOutPutDlg::OnBnClickedCheckOpen()
{
	m_bOpen = IsDlgButtonChecked(IDC_CHECK_OPEN);
}


void CCreatePDFOutPutDlg::OnBnClickedRadioAllinone()
{
	m_bAllInOne = IsDlgButtonChecked(IDC_RADIO_ALLINONE);
	CheckDlgButton(IDC_RADIO_SINGLE, m_bAllInOne ? BST_UNCHECKED : BST_CHECKED);
	if (m_bAllInOne) {
		CheckDlgButton(IDC_CHECK_OPEN, BST_CHECKED);
		GetDlgItem(IDC_CHECK_OPEN)->EnableWindow(FALSE);

		CheckDlgButton(IDC_RADIO_SAMEFOLDER, BST_UNCHECKED);
		CheckDlgButton(IDC_RADIO_SELECTFOLDER, BST_UNCHECKED);
		GetDlgItem(IDC_RADIO_SAMEFOLDER)->EnableWindow(FALSE);
		GetDlgItem(IDC_RADIO_SELECTFOLDER)->EnableWindow(FALSE);

		m_bSameFolder = TRUE;
	}
}


void CCreatePDFOutPutDlg::OnBnClickedRadioSingle()
{
	BOOL bSingle = IsDlgButtonChecked(IDC_RADIO_SINGLE);
	if (bSingle) {
		m_bAllInOne = FALSE;
		CheckDlgButton(IDC_CHECK_OPEN, BST_UNCHECKED);
		GetDlgItem(IDC_CHECK_OPEN)->EnableWindow(FALSE);

		CheckDlgButton(IDC_RADIO_SAMEFOLDER, BST_CHECKED);
		CheckDlgButton(IDC_RADIO_SELECTFOLDER, BST_UNCHECKED);
		GetDlgItem(IDC_RADIO_SAMEFOLDER)->EnableWindow(TRUE);
		GetDlgItem(IDC_RADIO_SELECTFOLDER)->EnableWindow(TRUE);
		m_bSameFolder = TRUE;
	}
}


void CCreatePDFOutPutDlg::OnBnClickedRadioSamefolder()
{
	m_bSameFolder = IsDlgButtonChecked(IDC_RADIO_SAMEFOLDER);
	if (m_bSameFolder) {
		CheckDlgButton(IDC_RADIO_SELECTFOLDER, BST_UNCHECKED);
		GetDlgItem(IDC_EDIT_FOLDER)->EnableWindow(FALSE);
		GetDlgItem(IDC_BUTTON1)->EnableWindow(FALSE);
		m_csFolder = L"";
	}
}


void CCreatePDFOutPutDlg::OnBnClickedRadioSelectfolder()
{
	BOOL bSel = IsDlgButtonChecked(IDC_RADIO_SELECTFOLDER);
	if (bSel) {
		m_bSameFolder = FALSE;
		CheckDlgButton(IDC_RADIO_SAMEFOLDER, BST_UNCHECKED);
		GetDlgItem(IDC_EDIT_FOLDER)->EnableWindow(TRUE);
		GetDlgItem(IDC_BUTTON1)->EnableWindow(TRUE);
	}
}


void CCreatePDFOutPutDlg::OnBnClickedButton1()
{
	
	CString csTitle = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_SELECTFOLDER);
	CString csFolder;
	if (_BrowseGetFolder(csTitle, csFolder, this)) {
		m_csFolder = csFolder;
		SetDlgItemText(IDC_EDIT_FOLDER, csFolder);
	}
}

void CCreatePDFOutPutDlg::OnOK()
{
	if (IsDlgButtonChecked(IDC_RADIO_SELECTFOLDER)) {
		if (m_csFolder.IsEmpty()) {
			CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_SELFOLDER_TIP);
			MessageBox(csTip, NULL, MB_OK);
			return;
		}
	}
	
	CDialogEx::OnOK();
}
