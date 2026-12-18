


#include "pch.h"
#include "SkinMgr/SkinMgr.h"
#include "AmindPDF.h"
#include "QueryPaymentDlg.h"
#include "afxdialogex.h"
#include "Amd_Language.h"
#include "resource.h"

#include "online/online.h"
#include "ExternalModule/json/include/json/json.h"
#include "AmdEdtAccountDlg.h"
#include "MainFrm.h"



IMPLEMENT_DYNAMIC(CQueryPaymentDlg, CDialogEx)

CQueryPaymentDlg::CQueryPaymentDlg(CWnd* pParent )
	: CDialogEx(IDD_QUERYPAYMENT, pParent)
{
	m_nScends = 60;
	m_pQueryThread = NULL;
	m_csTTID = L"";
	m_csQueryRespone = L"";
	m_bNewUser = FALSE;
	m_bLogin = FALSE;
}

CQueryPaymentDlg::~CQueryPaymentDlg()
{
}

void CQueryPaymentDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CQueryPaymentDlg, CDialogEx)
	ON_WM_PAINT()
	ON_WM_CTLCOLOR()
	ON_WM_ERASEBKGND()
	ON_WM_TIMER()
	ON_MESSAGE(WM_MSG_QUERY_FINISH, OnMsgQueryFinish)
END_MESSAGE_MAP()



BOOL CQueryPaymentDlg::DestroyWindow()
{
	if (m_hBkBrush) {
		::DeleteObject(m_hBkBrush);
	}

	if (m_fontTitle.GetSafeHandle()) {
		m_fontTitle.DeleteObject();
	}
	if (m_fontScend.GetSafeHandle()) {
		m_fontScend.DeleteObject();
	}
	

	return CDialogEx::DestroyWindow();
}

static UINT _QueryPaymentThreadProc(LPVOID param) {
	CQueryPaymentDlg* pDlg = (CQueryPaymentDlg*)param;
	pDlg->m_csQueryRespone = "";
	pDlg->PostMessage(WM_MSG_QUERY_FINISH);
	return 0L;
}

BOOL CQueryPaymentDlg::OnInitDialog()
{
	if (!CDialogEx::OnInitDialog()) {
		return FALSE;
	}
	HICON hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
	SetIcon(hIcon, TRUE);

	m_csTitle = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PAYMENTPROMPT_QUERYING);

	float xScale, yScale;
	theApp.GetCurDPIScale(xScale, yScale);
	float scale = min(xScale, yScale);

	LOGFONT lfFont;
	memset(&lfFont, 0, sizeof(lfFont));
	VERIFY(SystemParametersInfo(SPI_GETICONTITLELOGFONT, sizeof(LOGFONT), &lfFont, 0));
	lfFont.lfHeight = 24 * scale;
	lfFont.lfWeight = FW_NORMAL;
	m_fontTitle.CreateFontIndirect(&lfFont);

	lfFont.lfHeight = 18 * scale;
	m_fontScend.CreateFontIndirect(&lfFont);

	m_bLogin = FALSE;
	SetTimer(1, 1000, NULL);
	
	m_pQueryThread = ::AfxBeginThread(_QueryPaymentThreadProc, this);
	return TRUE;
}

HBRUSH CQueryPaymentDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	COLORREF clrBg = CSkinMgr::Get()->m_clrDlgBg.ToCOLORREF();
	if (m_hBkBrush) {
		::DeleteObject(m_hBkBrush);
		m_hBkBrush = NULL;
	}
	m_hBkBrush = ::CreateSolidBrush(clrBg);
	return m_hBkBrush;
}

BOOL CQueryPaymentDlg::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;
}

void CQueryPaymentDlg::OnPaint()
{
	CPaintDC dc(this); 

	float xScale, yScale;
	theApp.GetCurDPIScale(xScale, yScale);
	float scale = min(xScale, yScale);

	
	CRect rcClient;
	GetClientRect(rcClient);
	
	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(&dc, rcClient.Width(), rcClient.Height());
	CBitmap* pOldBmp = memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);
	memDC.SetTextColor(CSkinMgr::Get()->m_clrText36.ToCOLORREF());
	memDC.FillSolidRect(rcClient.left, rcClient.top,
		rcClient.Width(), rcClient.Height(), CSkinMgr::Get()->m_clrDlgBg.ToCOLORREF());

	CFont* pOldFont = memDC.SelectObject(&m_fontTitle);
	if (m_bLogin) {
		CString csLogin = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_LOGINING);
		CRect rcCalc;
		memDC.DrawText(m_csTitle, rcCalc, DT_CALCRECT);
		CRect rcText = rcClient;
		rcText.top += 48;
		rcText.bottom = rcText.top + rcCalc.Height();
		memDC.DrawText(m_csTitle, rcText, DT_CENTER | DT_SINGLELINE);
		memDC.SelectObject(pOldFont);
	}
	else {
		CRect rcCalc;
		memDC.DrawText(m_csTitle, rcCalc, DT_CALCRECT);
		CRect rcText = rcClient;
		rcText.top += 48;
		rcText.bottom = rcText.top + rcCalc.Height();
		memDC.DrawText(m_csTitle, rcText, DT_CENTER | DT_SINGLELINE);
		memDC.SelectObject(pOldFont);

		CString csSec;
		csSec.Format(L"%ds", m_nScends);
		CRect rcSec = rcClient;
		rcSec.top = rcText.bottom + 48;
		pOldFont = memDC.SelectObject(&m_fontScend);
		memDC.DrawText(csSec, rcSec, DT_CENTER | DT_TOP | DT_SINGLELINE);
		memDC.SelectObject(pOldFont);

		dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	}
	
	
	if (pOldBmp) {
		memDC.SelectObject(pOldBmp);
	}
	memBmp.DeleteObject();
	memDC.DeleteDC();
}

void CQueryPaymentDlg::OnTimer(UINT_PTR nIDEvent)
{
	m_nScends--;
	if (m_nScends <= 0) {
		m_nScends = 0;
		KillTimer(1);
		EndDialog(IDCANCEL);
	}
	else {
		Invalidate();
	}
	CWnd::OnTimer(nIDEvent);
}

void CQueryPaymentDlg::ShowLoginUI(BOOL bShowLoginUI)
{
	KillTimer(1);
	m_bLogin = bShowLoginUI;
	Invalidate();
}

LRESULT CQueryPaymentDlg::OnMsgQueryFinish(WPARAM wParam, LPARAM lParam)
{
	if (!m_csQueryRespone.IsEmpty()) {
		KillTimer(1);

		Json::Reader rd;
		Json::Value root;
		if (!rd.parse((LPCSTR)m_csQueryRespone, root))
			return 0L;
		Json::Value jsStatus = root["status"];
		int nStatus = jsStatus.asInt();
		if (nStatus == 1) {
			Json::Value jsData = root["data"];
			int nPayStatus = jsData["payStatus"].asInt();
			if (1 == nPayStatus) {
				Json::Value jsUserInfo = jsData["userInfo"];
				Json::Value jsLogInfo = jsUserInfo["userLogin"];
				CStringA csLogName = jsLogInfo["loginName"].asCString();
				m_csLoginName = _Utf8ToUnicode(csLogName);
				
				int nIsNewUser = jsData["isNewUser"].asInt();
				if (1 == nIsNewUser) {
					CStringA csPwd = jsData["initPwd"].asCString();
					m_csLoginPwd = _Utf8ToUnicode(csPwd);
				}

				m_bNewUser = jsData["isNewUser"].asInt();
				if (m_bNewUser) {
					ShowLoginUI(TRUE);
					theApp.Login(m_csLoginName, m_csLoginPwd);

					if (theApp.HasLicense() && !theApp.IsTrial()) {
						CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();
						if (pMFrm) {
							pMFrm->UpdateAccountBtn(m_csLoginName);
						}
						CAmdEdtAccountDlg dlg;
						if (IDC_BUTTON_LOGOUT == dlg.DoModal()) {
							if (!theApp.HasLicense()) {
								CString csLogin = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_TITESYSBAR_ACCOUNT);
								if (pMFrm) {
									pMFrm->UpdateAccountBtn(csLogin);
								}
							}
						}
					}
				}
				EndDialog(IDOK);
			}
			else {
				EndDialog(IDCANCEL);
			}

			
		}
		else {
			
			EndDialog(IDCANCEL);
		}
	
	}
	else {

		KillTimer(1);
		EndDialog(IDCANCEL);
	}
	return 0L;
}