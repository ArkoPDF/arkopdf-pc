


#include "pch.h"
#include "AmindPDF.h"
#include "AmdEdt_BuyNowDlg.h"
#include "afxdialogex.h"
#include "Amd_Language.h"
#include "Utilities.h"



IMPLEMENT_DYNAMIC(CAmdEdt_BuyNowDlg, CDialogEx)

CAmdEdt_BuyNowDlg::CAmdEdt_BuyNowDlg(CWnd* pParent )
	: CDialogEx(IDD_BUYNOW, pParent)
{

}

CAmdEdt_BuyNowDlg::~CAmdEdt_BuyNowDlg()
{
}

void CAmdEdt_BuyNowDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CAmdEdt_BuyNowDlg, CDialogEx)
	ON_BN_CLICKED(IDC_BUTTON_BUYNOW, &CAmdEdt_BuyNowDlg::OnBnClickedButtonBuynow)
END_MESSAGE_MAP()



void CAmdEdt_BuyNowDlg::OnBnClickedButtonBuynow() {

}
BOOL CAmdEdt_BuyNowDlg::OnInitDialog() {
	CDialogEx::OnInitDialog();
	_SetDialogFont(this);
	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));
	return TRUE;

}