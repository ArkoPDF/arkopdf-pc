#include "pch.h"
#include "pagenumber_date_setting_dlg.h"
#include "../AmindPDF.h"
#include "../resource.h"
#include "../Amd_Language.h"
#include "../Utilities.h"

IMPLEMENT_DYNAMIC(CPageNumberDateSettingDlg, CDialogEx)


CPageNumberDateSettingDlg::CPageNumberDateSettingDlg(IPDF_PageDesigner* pDesigner, CWnd* pParent)
	: CDialogEx(IDD, pParent)
{
	m_pDesigner = pDesigner;
	m_nDateFormat = 0;
	m_nPageNumberFormat = 0;
	m_nStartPage = 0;
}
CPageNumberDateSettingDlg::~CPageNumberDateSettingDlg()
{

}

void CPageNumberDateSettingDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CPageNumberDateSettingDlg, CDialogEx)
	ON_WM_DESTROY()
	ON_CBN_SELCHANGE(IDC_COMBO_DATEFORMAT, OnSelChangeDate)
	ON_CBN_SELCHANGE(IDC_COMBO_PAGENUMBER, OnSelChangePageNumber)
	ON_EN_CHANGE(IDC_EDIT_STARTPAGE, OnEditChange_StartPage)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_STARTPAGE, OnDeltaposStartPage)
END_MESSAGE_MAP()

BOOL CPageNumberDateSettingDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	_SetDialogFont(this);

	CComboBox* pCmbDate = (CComboBox*)GetDlgItem(IDC_COMBO_DATEFORMAT);
	if (pCmbDate) {
		int nFormat = 21;
		for (int i = 0; i < nFormat; i++) {
			LPCWSTR str = g_arrDateFormatText[i];
			int nItem = pCmbDate->AddString(str);
			pCmbDate->SetItemData(nItem, i);
		}
		pCmbDate->SetCurSel(m_nDateFormat);
	}

	CComboBox* pCmbPN = (CComboBox*)GetDlgItem(IDC_COMBO_PAGENUMBER);
	if (pCmbPN) {
		int nFormat = 6;
		for (int i = 0; i < nFormat; i++) {
			LPCWSTR str = g_arrPageNumberFormatTexts[i];
			int nItem = pCmbPN->AddString(str);
			pCmbPN->SetItemData(nItem, i);
		}
		pCmbPN->SetCurSel(m_nPageNumberFormat);
	}
	
	m_edtStartPage.ModifyNumberStyle(NES_INTEGER);
	m_edtStartPage.SetValueRange(1, m_pDesigner->GetDocument()->GetPageCount());
	m_edtStartPage.SubclassDlgItem(IDC_EDIT_STARTPAGE, this);
	m_edtStartPage.SetValue(1);
	((CSpinButtonCtrl*)GetDlgItem(IDC_SPIN_STARTPAGE))->SetBuddy(&m_edtStartPage);

	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));

	return TRUE;
}
void CPageNumberDateSettingDlg::OnOK()
{
	CDialogEx::OnOK();
}
void CPageNumberDateSettingDlg::OnCancel()
{
	CDialogEx::OnCancel();
}
void CPageNumberDateSettingDlg::OnDestroy()
{
	
	CDialogEx::OnDestroy();
}

void CPageNumberDateSettingDlg::OnSelChangeDate()
{
	CComboBox* pCmbDate = (CComboBox*)GetDlgItem(IDC_COMBO_DATEFORMAT);
	if (pCmbDate) {
		int iItem = pCmbDate->GetCurSel();
		m_nDateFormat = pCmbDate->GetItemData(iItem);
	}

	
}
void CPageNumberDateSettingDlg::OnSelChangePageNumber()
{
	CComboBox* pCmbPN = (CComboBox*)GetDlgItem(IDC_COMBO_PAGENUMBER);
	if (pCmbPN) {
		int iItem = pCmbPN->GetCurSel();
		m_nPageNumberFormat = pCmbPN->GetItemData(iItem);
	}
}

void CPageNumberDateSettingDlg::OnEditChange_StartPage()
{
	m_nStartPage = m_edtStartPage.GetIntegerValue()-1;
}
void CPageNumberDateSettingDlg::OnDeltaposStartPage(NMHDR* pNMHDR, LRESULT* pResult)
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	int nStart = m_edtStartPage.GetIntegerValue() - pNMUpDown->iDelta;
	if (nStart < 1) {
		nStart = 1;
	}
	int nPages = m_pDesigner->GetDocument()->GetPageCount();
	if (nStart > nPages) {
		nStart = nPages;
	}
	m_edtStartPage.SetValue(nStart);
	m_nStartPage = nStart-1;
}
