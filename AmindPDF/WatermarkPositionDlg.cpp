


#include "pch.h"
#include "AmindPDF.h"
#include "WatermarkPositionDlg.h"
#include "afxdialogex.h"
#include "Amd_Language.h"
#include "Utilities.h"






IMPLEMENT_DYNAMIC(CWatermarkPositionDlg, CDialogEx)

CWatermarkPositionDlg::CWatermarkPositionDlg(CWnd* pParent )
	: CDialogEx(IDD_WM_POSITION, pParent)
{
	m_fHorizValue = 0.f;
	m_fVertiValue = 0.f;
	m_nHorizOrigin = 0;
	m_nVertiOrigin = 0;
	m_nUnit = 0;
}

CWatermarkPositionDlg::~CWatermarkPositionDlg()
{
}
void CWatermarkPositionDlg::GetOffset(float& x, float& y)
{
	if (::IsWindow(GetSafeHwnd())){
		UpdateData();
	}
	x = m_fHorizValue;
	y = m_fVertiValue;
}
void CWatermarkPositionDlg::SetOffset(float fHorizValue, float fVertiValue, UINT nUnit)
{
	m_fHorizValue = fHorizValue;
	m_fVertiValue = fVertiValue;
	m_nUnit = nUnit;

	if (::IsWindow(GetSafeHwnd())) {
		UpdateOffsetUIData();
	}
}
void CWatermarkPositionDlg::SetAlignment(UINT nHorizOrigin, UINT nVertiOrigin)
{
	m_nHorizOrigin = nHorizOrigin;
	m_nVertiOrigin = nVertiOrigin;

	if (::IsWindow(GetSafeHwnd())) {
		UpdateOriginUIData();
	}
}
BOOL CWatermarkPositionDlg::Create(CWnd *pParent, const CRect& rect)
{
	CDialogEx::Create(IDD, pParent);
	MoveWindow(rect);
	ShowWindow(SW_SHOW);
	
	return TRUE;
}
void CWatermarkPositionDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CWatermarkPositionDlg, CDialogEx)
	ON_CBN_SELCHANGE(IDC_CM_CB_VUINT, OnSelchangeCmCbVuint)
	ON_CBN_SELCHANGE(IDC_CM_CB_HUINT, OnSelchangeCmCbHuint)
	ON_CBN_SELCHANGE(IDC_CM_CB_V_FROM, OnSelchangeCmCbVFrom)
	ON_CBN_SELCHANGE(IDC_CM_CB_H_FROM, OnSelchangeCmCbHFrom)
	ON_NOTIFY(UDN_DELTAPOS, IDC_CM_SP_VERITICAL, OnDeltaposCmSpVeritical)
	ON_NOTIFY(UDN_DELTAPOS, IDC_CM_SP_HORIZONTAL, OnDeltaposCmSpHorizontal)
	ON_EN_KILLFOCUS(IDC_CM_ET_VERITICAL, OnKillfocusCmEtVeritical)
	ON_EN_KILLFOCUS(IDC_CM_ET_HORIZONTAL, OnKillfocusCmEtHorizontal)
	ON_EN_CHANGE(IDC_CM_ET_VERITICAL, OnChangeCmEtVeritical)
	ON_EN_CHANGE(IDC_CM_ET_HORIZONTAL, OnChangeCmEtHorizontal)
	ON_WM_CTLCOLOR()
END_MESSAGE_MAP()


inline static void _SetWindowFloat(CWnd* pWnd, float fValue)
{
	ASSERT(::IsWindow(pWnd->GetSafeHwnd()));
	CString strValue;
	strValue.Format(_T("%.2f"), fValue);
	
	pWnd->SetWindowText(strValue);
}


BOOL CWatermarkPositionDlg::OnTrackTabOrder(void)
{
	CEdit* petV = (CEdit*)GetDlgItem(IDC_CM_ET_VERITICAL);
	petV->SetFocus();
	petV->SetSel(0, -1);
	return TRUE;
}
HBRUSH CWatermarkPositionDlg::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
{
	return (HBRUSH)::GetStockObject(WHITE_BRUSH);
	
}

void CWatermarkPositionDlg::UpdateOffsetUIData(void)
{
	m_neHDist.SetValue(m_fHorizValue);
	m_neVDist.SetValue(m_fVertiValue);
	UINT nID = 0;
	switch (m_nUnit)
	{
	case UNIT_INCHES:
		nID = IDS_UNIT_INCHES;
		break;
	case UNIT_PERCENT:
		nID = IDS_UNIT_PERCENT;
		break;
	case UNIT_CENTIMETERS:
		nID = IDS_UNIT_CENTIMETERS;
		break;
	case UNIT_MILLIMETERS:
		nID = IDS_UNIT_MILLIMETERS;
		break;
	case UNIT_PICAS:
		nID = IDS_UNIT_PICAS;
		break;
	case UNIT_POINTS:
		nID = IDS_UNIT_POINTS;
		break;
	
	default:		
		break;
	}
	CString csUnit = CAmdEdt_LanguageMgr::LoadString("AmindPDF", nID);
	CComboBox*	pVertiUnitCom = (CComboBox*)GetDlgItem(IDC_CM_CB_VUINT);
	if (pVertiUnitCom){
		int nVertiCurSel = pVertiUnitCom->FindString(0, csUnit);
		if (nVertiCurSel >= 0)
		{
			pVertiUnitCom->SetCurSel(nVertiCurSel);
		}
	}
	CComboBox*	pHorizUnitCom = (CComboBox*)GetDlgItem(IDC_CM_CB_HUINT);
	if (NULL != pHorizUnitCom)
	{
		int nHorizCurSel = pHorizUnitCom->FindString(0, csUnit);
		if (nHorizCurSel >= 0){
			pHorizUnitCom->SetCurSel(nHorizCurSel);
		}
	}
}

void CWatermarkPositionDlg::UpdateOriginUIData(void)
{
	CComboBox* pHorizFromCom = ((CComboBox*)GetDlgItem(IDC_CM_CB_H_FROM));
	ASSERT(NULL != pHorizFromCom);
	if (NULL != pHorizFromCom)
	{
		pHorizFromCom->SetCurSel(m_nHorizOrigin);
	}
	CComboBox* pVertiFromCom = (CComboBox*)GetDlgItem(IDC_CM_CB_V_FROM);
	ASSERT(NULL != pVertiFromCom);
	if (NULL != pVertiFromCom)
	{
		pVertiFromCom->SetCurSel(m_nVertiOrigin);
	}
}


BOOL CWatermarkPositionDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	_SetDialogFont(this);
	

	InitUI();
	UpdateOffsetUIData();
	UpdateOriginUIData();

	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));
	
	return TRUE;  
				  
}

void CWatermarkPositionDlg::OnSelchangeCmCbHuint()
{
	
	CComboBox* pcbVUnit = (CComboBox*)GetDlgItem(IDC_CM_CB_VUINT),
		*pcbHUnit = (CComboBox*)GetDlgItem(IDC_CM_CB_HUINT);

	pcbVUnit->SetCurSel(pcbHUnit->GetCurSel());
	UpdateUnit(pcbHUnit);
}

void CWatermarkPositionDlg::OnSelchangeCmCbVuint()
{
	
	CComboBox* pcbVUnit = (CComboBox*)GetDlgItem(IDC_CM_CB_VUINT),
		*pcbHUnit = (CComboBox*)GetDlgItem(IDC_CM_CB_HUINT);

	pcbHUnit->SetCurSel(pcbVUnit->GetCurSel());

	UpdateUnit(pcbVUnit);
}



void CWatermarkPositionDlg::InitUI(void)
{
	
		
	CComboBox*	 pcbVUnit = (CComboBox*)GetDlgItem(IDC_CM_CB_VUINT),
		*pcbHUnit = (CComboBox*)GetDlgItem(IDC_CM_CB_HUINT);
	UINT unitIDs[] = {
		IDS_UNIT_INCHES,		
		IDS_UNIT_PERCENT,		
		IDS_UNIT_CENTIMETERS,	
		IDS_UNIT_MILLIMETERS,	
		IDS_UNIT_PICAS,			
		IDS_UNIT_POINTS			
	};
	for (int i = 0; i < sizeof(unitIDs) / sizeof(UINT); i++){
		CString csUnit = CAmdEdt_LanguageMgr::LoadString("AmindPDF", unitIDs[i]);
		pcbVUnit->InsertString(i, csUnit);
		pcbHUnit->InsertString(i, csUnit);
	}

	
	CComboBox* pcbVFrom = (CComboBox*)GetDlgItem(IDC_CM_CB_V_FROM),
		*pcbHFrom = (CComboBox*)GetDlgItem(IDC_CM_CB_H_FROM);
	UINT arrAlignV[] = {
		IDS_ALIGN_TOP,
		IDS_ALIGN_CENTER,
		IDS_ALIGN_BOTTOM
	};
	UINT arrAlignH[] = {
		IDS_ALIGN_LEFT,
		IDS_ALIGN_CENTER,
		IDS_ALIGN_RIGHT
	};
	for (int i = 0; i < sizeof(arrAlignV) / sizeof(UINT); i++){
		CString csAlignV = CAmdEdt_LanguageMgr::LoadString("AmindPDF", arrAlignV[i]);
		CString csAlignH = CAmdEdt_LanguageMgr::LoadString("AmindPDF", arrAlignH[i]);
		pcbVFrom->InsertString(i, csAlignV);
		pcbHFrom->InsertString(i, csAlignH);
	}
	m_neVDist.ModifyNumberStyle(NES_FLOAT);
	m_neVDist.SetValueRange(-100000.0f, 100000.0f);
	m_neHDist.ModifyNumberStyle(NES_FLOAT);
	m_neHDist.SetValueRange(-100000.0f, 100000.0f);

	m_neVDist.SubclassDlgItem(IDC_CM_ET_VERITICAL, this);
	m_neHDist.SubclassDlgItem(IDC_CM_ET_HORIZONTAL, this);
	((CSpinButtonCtrl*)GetDlgItem(IDC_CM_SP_VERITICAL))->SetBuddy(&m_neVDist);
	((CSpinButtonCtrl*)GetDlgItem(IDC_CM_SP_HORIZONTAL))->SetBuddy(&m_neHDist);

}


void CWatermarkPositionDlg::OnSelchangeCmCbVFrom()
{
	
	UINT nVertAlign = ((CComboBox*)GetDlgItem(IDC_CM_CB_V_FROM))->GetCurSel();

	if (nVertAlign != m_nVertiOrigin){
		m_nVertiOrigin = nVertAlign;
		SendPCMsgToParent(NM_VERTIALIGN, (LPARAM)nVertAlign);
	}
}

void CWatermarkPositionDlg::OnSelchangeCmCbHFrom()
{
	
	UINT nHorizAlign = ((CComboBox*)GetDlgItem(IDC_CM_CB_H_FROM))->GetCurSel();

	if (nHorizAlign != m_nHorizOrigin){
		m_nHorizOrigin = nHorizAlign;
		SendPCMsgToParent(NM_HORIZALIGN, (LPARAM)nHorizAlign);
	}
}


void CWatermarkPositionDlg::OnDeltaposCmSpVeritical(NMHDR* pNMHDR, LRESULT* pResult)
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	
	float fValue = (m_neVDist.GetFloat() * 10.0f - pNMUpDown->iDelta) / 10.0f;
	if (fValue < -100000.0f)	fValue = -100000.0f;
	if (fValue > 100000.0f)	fValue = 100000.0;
	if (!_EqualF(fValue, m_fVertiValue))
	{
		m_neVDist.SetValue(fValue);
		m_fVertiValue = fValue;
		SendPCMsgToParent(NM_VERTIVALUE, (LPARAM)&fValue);
	}
	*pResult = -1;
}

void CWatermarkPositionDlg::OnDeltaposCmSpHorizontal(NMHDR* pNMHDR, LRESULT* pResult)
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	
	float fValue = (m_neHDist.GetFloat() * 10.0f - pNMUpDown->iDelta) / 10.0f;
	if (fValue > 100000.0f)	fValue = 100000.0f;
	if (fValue < -100000.0f)	fValue = -100000.0f;
	if (!::_EqualF(fValue, m_fHorizValue))
	{
		m_neHDist.SetValue(fValue);
		m_fHorizValue = fValue;
		SendPCMsgToParent(NM_HORIZVALUE, (LPARAM)&fValue);
	}
	*pResult = -1;

}

void CWatermarkPositionDlg::UpdateUnit(CComboBox* pUnitCom)
{
	CString strUnit;
	pUnitCom->GetWindowText(strUnit);

	CString	strInches = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_UNIT_INCHES),
		strPercent = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_UNIT_PERCENT),
		strCentimeters = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_UNIT_CENTIMETERS),
		strMilimeters = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_UNIT_MILLIMETERS),
		strPicas = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_UNIT_PICAS),
		strPoints = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_UNIT_POINTS);
	UINT nUnit = (UINT)-1;
	if (strUnit == LPCTSTR(strInches)){
		nUnit = UNIT_INCHES;
	}
	else if (strUnit == LPCTSTR(strPercent)){
		nUnit = UNIT_PERCENT;
	}
	else if (strUnit == LPCTSTR(strCentimeters)){
		nUnit = UNIT_CENTIMETERS;
	}
	else if (strUnit == LPCTSTR(strMilimeters)){
		nUnit = UNIT_MILLIMETERS;
	}
	else if (strUnit == LPCTSTR(strPicas)){
		nUnit = UNIT_PICAS;
	}
	else if (strUnit == LPCTSTR(strPoints)){
		nUnit = UNIT_POINTS;
	}
	if (nUnit != m_nUnit)
	{
		m_nUnit = nUnit;
		SendPCMsgToParent(NM_UNIT, (LPARAM)m_nUnit);
	}
}

void CWatermarkPositionDlg::OnKillfocusCmEtVeritical()
{
	
	float fValue = m_neVDist.GetFloat();

	if (::_EqualF(fValue, m_fVertiValue))	return;
	m_fVertiValue = fValue;
	SendPCMsgToParent(NM_VERTIVALUE, (LPARAM)&fValue);
}

void CWatermarkPositionDlg::OnKillfocusCmEtHorizontal()
{
	
	float fValue = m_neHDist.GetFloat();
	if (::_EqualF(fValue, m_fHorizValue))	return;
	m_fHorizValue = fValue;
	SendPCMsgToParent(NM_HORIZVALUE, (LPARAM)&fValue);
	
}


BOOL CWatermarkPositionDlg::SendPCMsgToParent(WPARAM wParam, LPARAM lParam)
{
	CWnd* pParentWnd = GetParent();
	ASSERT(NULL != pParentWnd);
	if (NULL == pParentWnd)
		return FALSE;
	pParentWnd->SendMessage(UM_POSITIONCHANGE, wParam, lParam);
	return TRUE;
}

void CWatermarkPositionDlg::OnChangeCmEtVeritical()
{
	
	
	
	

	
	float fValue = m_neVDist.GetFloat();
	if (fValue > 100000.0f)
	{
		fValue = 100000.0f;
		m_neVDist.SetValue(fValue);
	}
	if (fValue < -100000.0f)
	{
		fValue = -100000.0f;
		m_neVDist.SetValue(fValue);
	}
	if (::_EqualF(fValue, m_fVertiValue))	return;
	m_fVertiValue = fValue;
	SendPCMsgToParent(NM_VERTIVALUE, (LPARAM)&fValue);
}

void CWatermarkPositionDlg::OnChangeCmEtHorizontal()
{
	
	
	
	

	
	float fValue = m_neHDist.GetFloat();
	if (fValue > 100000.0f)
	{
		fValue = 100000.0f;
		m_neHDist.SetValue(fValue);
	}
	if (fValue < -100000.0f)
	{
		fValue = -100000.0f;
		m_neHDist.SetValue(fValue);
	}
	if (::_EqualF(fValue, m_fHorizValue))	return;
	m_fHorizValue = fValue;
	SendPCMsgToParent(NM_HORIZVALUE, (LPARAM)&fValue);
}
BOOL CWatermarkPositionDlg::PreTranslateMessage(MSG* pMsg)
{
	
	if (WM_KEYDOWN == pMsg->message)
	{
		if ((VK_TAB == pMsg->wParam)
			&& (GetFocus()->GetDlgCtrlID() == IDC_CM_CB_SUBSET))
		{
			ASSERT(NULL != m_pNextEdit);

			m_pNextEdit->SetFocus();
			m_pNextEdit->SetSel(0, -1);
			return TRUE;
		}
		else if (VK_ESCAPE == pMsg->wParam || VK_RETURN == pMsg->wParam)
		{
			GetParent()->PreTranslateMessage(pMsg);
			return TRUE;
		}
	}
	return CDialog::PreTranslateMessage(pMsg);
}