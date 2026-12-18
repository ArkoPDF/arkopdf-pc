


#include "pch.h"
#include "AmindPDF.h"
#include "AmdEdt_NeedLogoutDlg.h"
#include "afxdialogex.h"
#include "Amd_Language.h"
#include "resource.h"
#include "Utilities.h"




IMPLEMENT_DYNAMIC(CAmdEdt_NeedLogoutDlg, CDialogEx)

CAmdEdt_NeedLogoutDlg::CAmdEdt_NeedLogoutDlg(CWnd* pParent )
	: CDialogEx(IDD_LOGOUTPROMPT, pParent)
{
	m_bLoginUseOtherAccount = FALSE;
}

CAmdEdt_NeedLogoutDlg::~CAmdEdt_NeedLogoutDlg()
{
}

void CAmdEdt_NeedLogoutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CAmdEdt_NeedLogoutDlg, CDialogEx)
	ON_BN_CLICKED(IDC_BUTTON_OTHERACCOUNT, &CAmdEdt_NeedLogoutDlg::OnBnClickedButtonOtheraccount)
END_MESSAGE_MAP()





void CAmdEdt_NeedLogoutDlg::OnBnClickedButtonOtheraccount()
{
	
	m_bLoginUseOtherAccount = TRUE;
	EndDialog(IDC_BUTTON_OTHERACCOUNT);
}


BOOL CAmdEdt_NeedLogoutDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	_SetDialogFont(this);
	
	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));
	


	CString csFormat = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_TIP_NEEDLOGOUT);
	CString csPrompt;
	csPrompt.Format(csFormat, m_csUser);
	SetDlgItemText(IDC_STATIC_PROMPT, csPrompt);


	return TRUE;  
				  
}
