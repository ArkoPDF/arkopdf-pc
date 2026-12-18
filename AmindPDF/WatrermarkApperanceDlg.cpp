


#include "pch.h"
#include "AmindPDF.h"
#include "WatrermarkApperanceDlg.h"
#include "afxdialogex.h"
#include "Amd_Language.h"
#include "Utilities.h"

#define _UncheckButton(id)		( ((CButton*)GetDlgItem(id))->SetCheck(BST_UNCHECKED)	)
#define _CheckButton(id)		( ((CButton*)GetDlgItem(id))->SetCheck(BST_CHECKED)		)
#define	_ButtonChecked(id)		( ((CButton*)GetDlgItem(id))->GetCheck() == BST_CHECKED	)




IMPLEMENT_DYNAMIC(CWatrermarkApperanceDlg, CDialogEx)

CWatrermarkApperanceDlg::CWatrermarkApperanceDlg(CWnd* pParent )
	: CDialogEx(IDD_WM_APPERANCE, pParent)
{
	m_bDisplay = TRUE;
	m_bPrinting = TRUE;
	m_bKeepSize = FALSE;

}

CWatrermarkApperanceDlg::~CWatrermarkApperanceDlg()
{
}

void CWatrermarkApperanceDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CWatrermarkApperanceDlg, CDialogEx)
	ON_WM_CTLCOLOR()
END_MESSAGE_MAP()



void CWatrermarkApperanceDlg::OnOK()
{
	
	m_bDisplay = _ButtonChecked(IDC_WM_SHOW_DISPLAYING);
	m_bPrinting = _ButtonChecked(IDC_WM_SHOW_PRINTING);
	m_bKeepSize = _ButtonChecked(IDC_WM_SHOW_KEEP);
	CDialogEx::OnOK();
}

BOOL CWatrermarkApperanceDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	_SetDialogFont(this);
	
	
	if (m_bPrinting){
		_CheckButton(IDC_WM_SHOW_PRINTING);
	}
	else{
		_UncheckButton(IDC_WM_SHOW_PRINTING);
	}
	if (m_bDisplay){
		_CheckButton(IDC_WM_SHOW_DISPLAYING);
	}
	else{
		_UncheckButton(IDC_WM_SHOW_DISPLAYING);
	}

	if (m_bKeepSize){
		_CheckButton(IDC_WM_SHOW_KEEP);
	}
	else{
		_UncheckButton(IDC_WM_SHOW_KEEP);
	}

	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));
	return TRUE;  
				  
}

HBRUSH CWatrermarkApperanceDlg::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
{
	return (HBRUSH)::GetStockObject(WHITE_BRUSH);
	
}
