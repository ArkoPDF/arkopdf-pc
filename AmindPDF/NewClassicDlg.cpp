


#include "pch.h"
#include "AmindPDF.h"
#include "NewClassicDlg.h"
#include "afxdialogex.h"
#include "Amd_Language.h"
#include "dlg_widgets.h"



IMPLEMENT_DYNAMIC(CNewClassicDlg, CDialogEx)

CNewClassicDlg::CNewClassicDlg(CWnd* pParent )
	: CDialogEx(IDD, pParent)
	, m_csNewClassic(_T(""))
{

}

CNewClassicDlg::~CNewClassicDlg()
{
}

void CNewClassicDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EDIT_NEWCLASSIC, m_csNewClassic);
}


BEGIN_MESSAGE_MAP(CNewClassicDlg, CDialogEx)
	ON_BN_CLICKED(IDOK, &CNewClassicDlg::OnBnClickedOk)
END_MESSAGE_MAP()




BOOL CNewClassicDlg::OnInitDialog()
{

	CDialogEx::OnInitDialog();
	theApp.EnableWindowRoundedCorners(GetSafeHwnd(), DWMWCP_ROUND_A);
	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));

	return TRUE;  
				  
}
LRESULT CNewClassicDlg::DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam)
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

BOOL CNewClassicDlg::PreTranslateMessage(MSG* pMsg)
{
	














	return CDialogEx::PreTranslateMessage(pMsg);
}

void CNewClassicDlg::OnBnClickedOk()
{
	UpdateData(TRUE);
	if (m_csNewClassic.IsEmpty()) {
		return;
	}
	CDialogEx::OnOK();
}
