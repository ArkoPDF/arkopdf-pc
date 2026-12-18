


#include "pch.h"
#include "AmindPDF.h"
#include "Properties_DocSecurityDlg.h"
#include "afxdialogex.h"
#include "Amd_Language.h"
#include "PasswordProtectionDlg.h"
#include "Utilities.h"
#include "ui_style.h"
#include "SkinMgr/SkinMgr.h"
#include "Properties_DocumentPropertiesDlg.h"

#define CLR_DOCSECDLG_ITEM_BACKGROUND RGB(225, 228, 231)


IMPLEMENT_DYNAMIC(CDocSecurityDlg, CDialogEx)

CDocSecurityDlg::CDocSecurityDlg(CWnd* pParent )
	: CDialogEx(IDD_DOCSECURITY, pParent)
{
	m_pAmdDoc = NULL;
	m_hBg = NULL;
	m_hBg2 = NULL;
}

CDocSecurityDlg::~CDocSecurityDlg()
{
}

void CDocSecurityDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_COMBO_SECURITY_METHODS, m_cmbSecMethod);
	DDX_Control(pDX, IDC_BUTTON_CHANGE_ST, m_btnChange);
}


BEGIN_MESSAGE_MAP(CDocSecurityDlg, CDialogEx)
	ON_WM_CREATE()
	ON_WM_DESTROY()
	ON_BN_CLICKED(IDC_BUTTON_CHANGE_ST, OnButtonChange)
	ON_CBN_SELCHANGE(IDC_COMBO_SECURITY_METHODS, OnSelchangeComboSecurityMethod)
	ON_WM_CTLCOLOR()
	ON_WM_PAINT()
END_MESSAGE_MAP()

void CDocSecurityDlg::DrawBlockTitle(Gdiplus::Graphics& g)
{
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	UINT uBlockIDs[] = { IDC_STATIC_DOCSEC_TITLE,IDC_STATIC_SUMMARYTITLE };
	int n = sizeof(uBlockIDs) / sizeof(UINT);
	for (int i = 0; i < n; i++) {
		GetDlgItem(uBlockIDs[i])->ShowWindow(SW_HIDE);

		CString cs;
		GetDlgItem(uBlockIDs[i])->GetWindowText(cs);
		CRect rc;
		GetDlgItem(uBlockIDs[i])->GetWindowRect(&rc);
		ScreenToClient(&rc);
		RectF rf;
		rf.X = rc.left; rf.Y = rc.top; rf.Width = rc.Width(); rf.Height = rc.Height();
		CSkinMgr::DrawText(g, cs, rf, FALSE, FALSE, TRUE, pSkinMgr->m_clrText89, pSkinMgr->m_csFontMain, 13 * 0.75f, Gdiplus::FontStyleRegular);
	}
}
void CDocSecurityDlg::DrawItemTitles(Gdiplus::Graphics& g)
{
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	UINT uItemIDs[] = { IDC_STATIC_SECTIP,IDC_STATIC_SECMETHOD, IDC_STATIC_PRTTILE,
		IDC_STATIC_MODDOCTITLE,IDC_STATIC_PAGEOGN, IDC_STATIC_CONTENTACCESS, IDC_STATIC_CONCOPY ,
	IDC_STATIC_PAGEEXTRACT, IDC_STATIC_ANNOTS,
	IDC_STATIC_FORMFILL,IDC_STATIC_FORMSIGN,
		IDC_STC_ALLOW_PRINTING,IDC_STC_ALLOW_DOCCHANGE,
	IDC_STC_ALLOW_DOCASSEMBLY,IDC_STC_ALLOW_ACCESS,IDC_STC_DOCCOPING,IDC_STC_ALLOW_EXTRACT,
	IDC_STC_ALLOW_COMMENTING,IDC_STC_ALLOW_FILLFORM,IDC_STC_ALLOW_SIGNING };

	BOOL bRightAlign = FALSE;
	int n = sizeof(uItemIDs) / sizeof(UINT);
	for (int i = 0; i < n; i++) {
		GetDlgItem(uItemIDs[i])->ShowWindow(SW_HIDE);

		CString cs;
		GetDlgItem(uItemIDs[i])->GetWindowText(cs);
		CRect rc;
		GetDlgItem(uItemIDs[i])->GetWindowRect(&rc);
		ScreenToClient(&rc);
		RectF rf;
		rf.X = rc.left; rf.Y = rc.top; rf.Width = rc.Width(); rf.Height = rc.Height();
		Gdiplus::StringFormat strFormat;
		
		if (IDC_STC_ALLOW_PRINTING == uItemIDs[i]) {
			bRightAlign = TRUE;
		}
	
		CSkinMgr::DrawText(g, cs, rf, FALSE, FALSE, TRUE, pSkinMgr->m_clrText89, pSkinMgr->m_csFontMain, 11 * 0.75f, Gdiplus::FontStyleRegular, bRightAlign);
	}
}
void CDocSecurityDlg::DrawEditBorders(Gdiplus::Graphics& g)
{
	





















}

void CDocSecurityDlg::OnPaint()
{
	CPaintDC dc(this); 
	CSkinMgr* pSkinMgr = CSkinMgr::Get();

	CRect rcClient;
	GetClientRect(rcClient);
	CRect rcReal = rcClient;
	rcReal.DeflateRect(6, 6);

	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(&dc, rcClient.Width(), rcClient.Height());
	memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);

	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	memDC.FillSolidRect(&rcClient, pSkinMgr->m_clrDlgBg.ToCOLORREF());
	


















	DrawBlockTitle(g);
	DrawItemTitles(g);
	
	
	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);

	memBmp.DeleteObject();
	memDC.DeleteDC();
}
HBRUSH CDocSecurityDlg::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
{
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	HBRUSH hbr = CDialogEx::OnCtlColor(pDC, pWnd, nCtlColor);
	UINT uID = pWnd->GetDlgCtrlID();
	CRect rcClient;
	pWnd->GetClientRect(rcClient);
	if (nCtlColor == CTLCOLOR_STATIC) {
		pDC->SetTextColor(pSkinMgr->m_clrText89.ToCOLORREF());
		if (uID == IDC_STATIC_DOCSEC_TITLE
			|| uID == IDC_STATIC_SUMMARYTITLE) {
			pDC->FillSolidRect(rcClient, pSkinMgr->m_clrDlgBg.ToCOLORREF());
			pDC->SelectObject(&m_fontItemTitle);
		}
		else {
			pDC->FillSolidRect(rcClient, pSkinMgr->m_clrDlgBg.ToCOLORREF());
			if (NULL == m_hBg2) {
				m_hBg2 = ::CreateSolidBrush(pSkinMgr->m_clrDlgBg.ToCOLORREF());
			}
			return m_hBg2;
		}
	}else if(nCtlColor == CTLCOLOR_EDIT || nCtlColor == CTLCOLOR_LISTBOX){
		pDC->SetTextColor(pSkinMgr->m_clrDlgEditText.ToCOLORREF());
		pDC->SetBkColor(pSkinMgr->m_clrDlgEditBg.ToCOLORREF());
		return pSkinMgr->ApplyDlgField(pDC, pWnd->IsWindowEnabled());
	}
	if (NULL == m_hBg) {
		m_hBg = ::CreateSolidBrush(pSkinMgr->m_clrDlgBg.ToCOLORREF());
	}

	return m_hBg;
}

int CDocSecurityDlg::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CDialogEx::OnCreate(lpCreateStruct) == -1)
		return -1;

	

	return 0;
}


void CDocSecurityDlg::OnDestroy()
{
	CDialogEx::OnDestroy();
	if (m_hBg) {
		::DeleteObject(m_hBg);
		m_hBg = NULL;
	}
	if(m_hBg2) {
		::DeleteObject(m_hBg2);
		m_hBg2 = NULL;
	}
	m_fontItemTitle.DeleteObject();
}

void CDocSecurityDlg::SetPermission(DWORD dwPer)
{
	CString csAllow = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_ALLOW);
	CString csNotAllow = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_NOTALLOW);

	SetDlgItemText(IDC_STC_ALLOW_PRINTING, (dwPer & USER_PERM_PRINT) ? csAllow : csNotAllow);
	SetDlgItemText(IDC_STC_ALLOW_FILLFORM, ((dwPer & USER_PERM_FILL_FORM) ||
		(dwPer & USER_PERM_ANNOT_FORM) || (dwPer & USER_PERM_MODIFY)) ? csAllow : csNotAllow);
	SetDlgItemText(IDC_STC_ALLOW_DOCCHANGE, (dwPer & USER_PERM_MODIFY) ? csAllow : csNotAllow);
	SetDlgItemText(IDC_STC_ALLOW_DOCASSEMBLY, ((dwPer & USER_PERM_ASSEMBLE) ||
		(dwPer & USER_PERM_MODIFY)) ? csAllow : csNotAllow);
	SetDlgItemText(IDC_STC_ALLOW_ACCESS, ((dwPer & USER_PERM_EXTRACT) ||
		(dwPer & USER_PERM_EXTRACT_ACCESS)) ? csAllow : csNotAllow);
	SetDlgItemText(IDC_STC_DOCCOPING, (dwPer & USER_PERM_EXTRACT) ? csAllow : csNotAllow);
	BOOL bAllowedPageExtracting = (dwPer & USER_PERM_MODIFY) && (dwPer & USER_PERM_ANNOT_FORM);
	SetDlgItemText(IDC_STC_ALLOW_EXTRACT, bAllowedPageExtracting ? csAllow : csNotAllow);
	SetDlgItemText(IDC_STC_ALLOW_COMMENTING, (dwPer & USER_PERM_ANNOT_FORM) ? csAllow : csNotAllow);
	BOOL bCrypted = m_pAmdDoc->GetPDDoc()->IsEncrypted();
	SetDlgItemText(IDC_STC_ALLOW_SIGNING, ((dwPer & USER_PERM_FILL_FORM) ||
		(dwPer & USER_PERM_ANNOT_FORM) || (dwPer & USER_PERM_MODIFY)) && (!bCrypted) ? csAllow : csNotAllow);
}
#define ALL_PERMISSION		4294967292
#define NO_PERMISSION		4294963392
BOOL CDocSecurityDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	m_fontItemTitle.CreateFont(20, 0, 0, 0, FW_BOLD, FALSE, FALSE, 0,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, FONT_MAIN_USED);
	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));
	
	CString csNone = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_ENCRYPTTYPE_NONE);
	CString csPwdMethod = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_ENCRYPT_PASSWORD);
	CComboBox* pCmb = ((CComboBox*)GetDlgItem(IDC_COMBO_SECURITY_METHODS));
	int nItem = m_cmbSecMethod.AddString(csNone);
	m_cmbSecMethod.SetCurSel(nItem);
	m_cmbSecMethod.AddString(csPwdMethod);
	if (m_pAmdDoc) {
		unsigned int dwPer = m_pAmdDoc->GetPDDoc()->GetPermission();
		SetPermission(dwPer);
		if (!((dwPer & ALL_PERMISSION) == ALL_PERMISSION)) {
			GetDlgItem(IDC_BUTTON_CHANGE_ST)->EnableWindow(FALSE);
			GetDlgItem(IDC_COMBO_SECURITY_METHODS)->EnableWindow(FALSE);
		}
		if (m_pAmdDoc->GetPDDoc()->IsEncrypted()) {
			((CComboBox*)GetDlgItem(IDC_COMBO_SECURITY_METHODS))->SetCurSel(1);
			BOOL bOwner = m_pAmdDoc->GetPDDoc()->IsOwner();
			GetDlgItem(IDC_BUTTON_CHANGE_ST)->EnableWindow(bOwner);
			GetDlgItem(IDC_COMBO_SECURITY_METHODS)->EnableWindow(bOwner);
		}
	}

	GetDlgItem(IDC_STATIC_DOCSECURITY)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_STATIC_FILEPERMDESC)->ShowWindow(SW_HIDE);

	CSkinMgr::SetDlgOkCancelBtnsColor(&m_btnChange, NULL);

	return TRUE;  
				  
}

void CDocSecurityDlg::OnButtonChange()
{
	this->GetParent()->SendMessage(WM_CHANGE_PROTECTION, 0, 0);
	
	
	
}
void CDocSecurityDlg::OnSelchangeComboSecurityMethod()
{
	
	 this->GetParent()->SendMessage(WM_CHANGE_PROTECTION, 0, 0);
	
	
	
}


