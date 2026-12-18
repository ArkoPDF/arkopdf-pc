


#include "pch.h"
#include "AmindPDF.h"
#include "SkinMgr/SkinMgr.h"
#include "SelectLanDlg.h"
#include "afxdialogex.h"
#include "Amd_Language.h"
#include "Utilities.h"
#include "ocr_local/WinOcrEngine.h"
#include "ocr_local/LocalOcr.h"
#include "internalSDK/iAmdEdt_Ocr.h"



IMPLEMENT_DYNAMIC(CSelectLanDlg, CDialogEx)

CSelectLanDlg::CSelectLanDlg(CWnd* pParent )
	: CDialogEx(IDD_OCRLAN, pParent)
{

}

CSelectLanDlg::~CSelectLanDlg()
{
}

void CSelectLanDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CSelectLanDlg, CDialogEx)
	ON_WM_DESTROY()
	ON_WM_CREATE()
	ON_BN_CLICKED(IDOK, &CSelectLanDlg::OnBnClickedOk)
	ON_WM_CTLCOLOR()
END_MESSAGE_MAP()





BOOL CSelectLanDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	_SetDialogFont(this);
	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));

	CRect rcGroup;
	CWnd* pGroup = GetDlgItem(IDC_STATIC_SELLANGROUP);
	if (pGroup) {
		pGroup->GetWindowRect(&rcGroup);
		ScreenToClient(&rcGroup);
		rcGroup.DeflateRect(12, 22, 12, 12);
	} else {
		GetClientRect(&rcGroup);
		rcGroup.DeflateRect(16, 30, 16, 60);
	}

	m_cmbLangs.Create(WS_CHILD | WS_VISIBLE | WS_VSCROLL | WS_TABSTOP | CBS_DROPDOWNLIST,
	                  rcGroup, this, 1001);
	if (CFont* pFont = GetFont())
		m_cmbLangs.SetFont(pFont);

	
	m_cmbLangs.AddString(L"自动（跟随系统）");
	m_arrTags.Add(CString());

	ocr::OcrEngineInfo info = ocr::Probe();
	for (size_t i = 0; i < info.languages.size(); ++i) {
		const ocr::OcrLanguage& lang = info.languages[i];
		CString csName;
		if (!lang.display.empty())
			csName = lang.display.c_str();
		else if (!lang.native.empty())
			csName = lang.native.c_str();
		else
			csName = lang.tag.c_str();
		m_cmbLangs.AddString(csName);
		m_arrTags.Add(CString(lang.tag.c_str()));
	}

	m_cmbLangs.SetCurSel(0);

	

	CRect rcDlg;
	GetWindowRect(&rcDlg);
	SetWindowPos(NULL, 0, 0, rcDlg.Width(), rcDlg.Height() + 50,
	             SWP_NOMOVE | SWP_NOZORDER);
	auto moveButton = [&](UINT id) {
		CWnd* p = GetDlgItem(id);
		if (p) {
			CRect r;
			p->GetWindowRect(&r);
			ScreenToClient(&r);
			r.OffsetRect(0, 50);
			p->SetWindowPos(NULL, r.left, r.top, 0, 0, SWP_NOSIZE | SWP_NOZORDER);
		}
	};
	moveButton(IDOK);
	moveButton(IDCANCEL);

	const wchar_t* kProviderLabel = L"Plugin OCR engine";
	const wchar_t* kProviderAuto = L"Auto (Windows -> Paddle)";
	const wchar_t* kProviderWindows = L"Windows OCR only";
	const wchar_t* kProviderPaddle = L"PaddleOCR component only";
	const wchar_t* kProviderCloud = L"Cloud OCR (upload page image)";
	m_lblProvider.Create(kProviderLabel, WS_CHILD | WS_VISIBLE | SS_LEFT,
	                     CRect(16, 190, 207, 204), this);
	m_cmbProvider.Create(WS_CHILD | WS_VISIBLE | WS_VSCROLL | WS_TABSTOP | CBS_DROPDOWNLIST,
	                     CRect(16, 204, 207, 230), this, 1002);
	if (CFont* pFont = GetFont()) {
		m_lblProvider.SetFont(pFont);
		m_cmbProvider.SetFont(pFont);
	}
	m_cmbProvider.AddString(kProviderAuto);
	m_cmbProvider.AddString(kProviderWindows);
	m_cmbProvider.AddString(kProviderPaddle);
	m_cmbProvider.AddString(kProviderCloud);

	DWORD provider = 0;
	DWORD providerSize = sizeof(provider);
	HKEY hKey = NULL;
	if (RegOpenKeyExW(HKEY_CURRENT_USER, L"Software\\ArkoPDF\\Ocr", 0, KEY_READ, &hKey) ==
	    ERROR_SUCCESS) {
		RegQueryValueExW(hKey, L"Provider", NULL, NULL,
		                 reinterpret_cast<BYTE*>(&provider), &providerSize);
		RegCloseKey(hKey);
	}
	m_cmbProvider.SetCurSel(provider <= 3 ? (int)provider : 0);
	return TRUE;
}


void CSelectLanDlg::OnDestroy()
{
	CDialogEx::OnDestroy();

	
}


int CSelectLanDlg::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CDialogEx::OnCreate(lpCreateStruct) == -1)
		return -1;

	

	return 0;
}

HBRUSH CSelectLanDlg::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
{
	if (nCtlColor == CTLCOLOR_EDIT || nCtlColor == CTLCOLOR_LISTBOX) {
		CSkinMgr* p = CSkinMgr::Get();
		pDC->SetTextColor(p->m_clrDlgCmbText.ToCOLORREF());
		pDC->SetBkColor(p->m_clrDlgCmbBg.ToCOLORREF());
		return p->ApplyDlgField(pDC, pWnd->IsWindowEnabled());
	}
	return CSkinMgr::Get()->ApplyDlgField(pDC, pWnd->IsWindowEnabled());
}

void CSelectLanDlg::OnBnClickedOk()
{
	const int sel = m_cmbLangs.GetCurSel();
	if (sel > 0 && sel < m_arrTags.GetSize())
		m_csLans = m_arrTags[sel];
	else
		m_csLans.Empty();

	int providerSel = m_cmbProvider.GetCurSel();
	DWORD provider = providerSel == 1 ? AMDOCR_WINDOWS
	                  : providerSel == 2 ? AMDOCR_PADDLE
	                  : providerSel == 3 ? AMDOCR_CLOUD
	                                     : AMDOCR_AUTO;
	bool setConsent = false;
	bool cloudConsent = false;
	if (provider == AMDOCR_CLOUD) {
		const CString url = ocr::CloudOcrEndpoint();
		CString text;
		text.Format(L"Cloud OCR uploads the rendered page image to:\n%s\n\nOnly the image is sent; no PDF file, file name or other content. Enable?",
		            url.GetString());
		setConsent = true;
		if (AfxMessageBox(text, MB_YESNO | MB_ICONQUESTION) != IDYES) {
			provider = AMDOCR_AUTO;
			providerSel = 0;
			cloudConsent = false;
		} else {
			cloudConsent = true;
		}
	}

	ocr::SetOcrProviderPreference((int)provider);
	if (setConsent)
		ocr::SetCloudOcrConsent(cloudConsent);

	CDialogEx::OnOK();
}
