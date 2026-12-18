#include "pch.h"
#include "../SkinMgr/SkinMgr.h"
#include "dlg_trust.h"

#include "../AmindPDF.h"
#include "afxdialogex.h"
#include "../Amd_Language.h"
#include "../Utilities.h"
#include "../resource.h"






static HBRUSH _TrustDlgBgBrush()
{
	static HBRUSH s_hBrush = NULL;
	static COLORREF s_clrCached = 0xFFFFFFFF;
	COLORREF clr = CSkinMgr::Get()->m_clrDlgBg.ToCOLORREF();
	if (NULL == s_hBrush || s_clrCached != clr) {
		if (s_hBrush) {
			::DeleteObject(s_hBrush);
		}
		s_hBrush = ::CreateSolidBrush(clr);
		s_clrCached = clr;
	}
	return s_hBrush;
}

IMPLEMENT_DYNAMIC(CAmdEdt_TrustLanchFileDlg, CDialogEx)

CAmdEdt_TrustLanchFileDlg::CAmdEdt_TrustLanchFileDlg(CWnd* pParent )
	: CDialogEx(IDD, pParent)
{
	m_csFile = L"";
	
}

CAmdEdt_TrustLanchFileDlg::~CAmdEdt_TrustLanchFileDlg()
{

}

void CAmdEdt_TrustLanchFileDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CAmdEdt_TrustLanchFileDlg, CDialogEx)
	ON_WM_CTLCOLOR()
END_MESSAGE_MAP()





BOOL CAmdEdt_TrustLanchFileDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	HICON hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
	SetIcon(hIcon, TRUE);

	_SetDialogFont(this);
	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));
	
	CString csTip;
	GetDlgItemText(IDC_STATIC_LUNCHTIP, csTip);
	CString csOpen;
	GetDlgItemText(IDOK, csOpen);

	int nPos = m_csFile.ReverseFind(L'\\');
	CString csFile = m_csFile.Right(m_csFile.GetLength() - nPos - 1);
	CString csNew;
	csNew.Format(csTip, csFile, csOpen);
	SetDlgItemText(IDC_STATIC_LUNCHTIP, csNew);

	SetDlgItemText(IDC_STATIC_DOCPATH, m_csFile);
	return TRUE;  
				  
}

HBRUSH CAmdEdt_TrustLanchFileDlg::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);
	UINT uID = pWnd->GetDlgCtrlID();
	CRect rcClient;
	pWnd->GetClientRect(rcClient);
	HBRUSH hBrush = _TrustDlgBgBrush();
	COLORREF clrBg = CSkinMgr::Get()->m_clrDlgBg.ToCOLORREF();
	pDC->SetBkColor(clrBg);
	pDC->SetTextColor(CSkinMgr::Get()->m_clrText36.ToCOLORREF());
	if (nCtlColor == CTLCOLOR_STATIC) {
		pDC->FillSolidRect(rcClient, clrBg);
	}
	else if (nCtlColor == CTLCOLOR_BTN) {
		pDC->FillSolidRect(rcClient, clrBg);
	}
	return hBrush;
}




IMPLEMENT_DYNAMIC(CAmdEdt_TrustWebSiteDlg, CDialogEx)

CAmdEdt_TrustWebSiteDlg::CAmdEdt_TrustWebSiteDlg(CWnd* pParent )
	: CDialogEx(IDD, pParent)
{
	m_csURL = L"";

}

CAmdEdt_TrustWebSiteDlg::~CAmdEdt_TrustWebSiteDlg()
{

}

void CAmdEdt_TrustWebSiteDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CAmdEdt_TrustWebSiteDlg, CDialogEx)
	ON_WM_CTLCOLOR()
END_MESSAGE_MAP()





BOOL CAmdEdt_TrustWebSiteDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	HICON hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
	SetIcon(hIcon, TRUE);

	_SetDialogFont(this);
	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));


	CString csTip;
	GetDlgItemText(IDC_STATIC_WARNING, csTip);
	CString csYes;
	GetDlgItemText(IDOK, csYes);
	CString csNo;
	GetDlgItemText(IDCANCEL, csNo);

	CString csNew;
	csNew.Format(csTip, m_csURL, csYes, csNo);
	SetDlgItemText(IDC_STATIC_WARNING, csNew);

	
	return TRUE;  
				  
}

HBRUSH CAmdEdt_TrustWebSiteDlg::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);
	UINT uID = pWnd->GetDlgCtrlID();
	CRect rcClient;
	pWnd->GetClientRect(rcClient);
	HBRUSH hBrush = _TrustDlgBgBrush();
	COLORREF clrBg = CSkinMgr::Get()->m_clrDlgBg.ToCOLORREF();
	pDC->SetBkColor(clrBg);
	pDC->SetTextColor(CSkinMgr::Get()->m_clrText36.ToCOLORREF());
	if (nCtlColor == CTLCOLOR_STATIC) {
		pDC->FillSolidRect(rcClient, clrBg);
	}
	else if (nCtlColor == CTLCOLOR_BTN) {
		pDC->FillSolidRect(rcClient, clrBg);
	}
	return hBrush;
}


