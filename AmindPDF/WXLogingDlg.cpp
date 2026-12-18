#include "pch.h"
#include "arkopdf/Provider.h"
#include "arkopdf/Log.h"
#include "arkopdf/Errors.h"
#include "AmindPDF.h"
#include "WXLogingDlg.h"
#include "afxdialogex.h"
#include "Amd_Language.h"
#include "Utilities.h"
#include "online/online.h"
#include "ExternalModule/json/include/json/json.h"
#include "AmdEdtAccountDlg.h"
#include "MainFrm.h"

#include "resource.h"
#include "VeriyCodeDlg.h"
#include "ui_style.h"
#include "SkinMgr/SkinMgr.h"

static char _Base64Chars[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
static int pos(char c)
{
	char* p = NULL;

	for (p = _Base64Chars; *p; p++) {
		if (*p == c)
			return p - _Base64Chars;
	}

	return -1;
}
static unsigned int _DecodeToken(const char* token)
{
	int i;
	unsigned int val = 0;
	int marker = 0;

	if (strlen(token) < 4)
		return -1;

	for (i = 0; i < 4; i++) {
		val *= 64;

		if (token[i] == '=') {
			marker++;
		}
		else if (marker > 0) {
			return -1;
		}
		else {
			val += pos(token[i]);
		}

	}

	if (marker > 2) {
		return -1;
	}


	return (marker << 24) | val;
}
void _Base64Decode(LPCSTR str, LPBYTE& out_buf, int& out_size)
{
	const char* p = NULL;
	unsigned char* q = NULL;

	q = new BYTE[strlen(str) * 3 / 4 + 4];
	out_buf = q;

	for (p = str; *p && (*p == '=' || strchr(_Base64Chars, *p)); p += 4) {
		unsigned int val = _DecodeToken(p);
		unsigned int marker = (val >> 24) & 0xff;
		if (val == -1) return;
		*q++ = (val >> 16) & 0xff;
		if (marker < 2) *q++ = (val >> 8) & 0xff;
		if (marker < 1) *q++ = val & 0xff;
	}

	out_size = q - out_buf;
}
BOOL _gLoadBase64ImgData(CStringA& csBase64Data, CImage& im)
{
	if (!csBase64Data.IsEmpty()) {
		LPBYTE pBuf = NULL;
		int nLen = 0;

		char* pImgData = csBase64Data.GetBuffer();
		int nOffset = csBase64Data.Find("base64,");
		if (nOffset > 0) {
			nOffset += strlen("base64,");
			pImgData += nOffset;
		}
		_Base64Decode(pImgData, pBuf, nLen);
		csBase64Data.ReleaseBuffer();
		HGLOBAL hGlobal = GlobalAlloc(GMEM_MOVEABLE, nLen);
		void* pData = (char*)GlobalLock(hGlobal);
		memcpy(pData, pBuf, nLen);
		GlobalUnlock(hGlobal);
		IStream* pStm = NULL;
		if (CreateStreamOnHGlobal(hGlobal, TRUE, &pStm) == S_OK) {
			im.Load(pStm);
			pStm->Release();
			GlobalFree(hGlobal);
			return TRUE;
		}
		delete[] pBuf;
		
	}
	return FALSE;
}
static BOOL _CheckEmail(const CString& csEmail)
{
	int nMailLen = csEmail.GetLength();
	int nAt = csEmail.Find(L'@');
	int nRevAt = csEmail.ReverseFind(L'@');

	if (-1 == nAt || 0 == nAt || nMailLen - 1 == nRevAt || nAt != nRevAt)
		return FALSE;

	CString sID = csEmail.Left(nAt);
	int nIDLength = sID.GetLength();

	if (nIDLength < 2 || nIDLength>30)
		return FALSE;

	for (int i1 = 0; i1 != nIDLength; ++i1) {
		wchar_t c = sID[i1];
		if ((0 == i1 || nIDLength - 1 == i1) &&
			(L'.' == c || L'-' == c || L'_' == c))
			return FALSE;

		if (0 != i1) {
			wchar_t cPrev = sID[i1 - 1];
			if ((L'.' == c || L'-' == c || L'_' == c) &&
				(L'.' == cPrev || L'-' == cPrev || L'_' == cPrev))
				return FALSE;
		}

		if (!(c >= L'a'&&c <= L'z' || c >= L'0'&&c <= L'9' ||
			L'.' == c || L'-' == c || L'_' == c))
			return FALSE;
	}

	CString sDomain = csEmail.Right(nMailLen - nAt - 1);
	int nDomainLength = sDomain.GetLength();
	if (nDomainLength > 255 || nDomainLength < 3)
		return FALSE;

	int nDot = sDomain.Find(L'.');
	int nRevDot = sDomain.ReverseFind(L'.');
	if (-1 == nDot || 0 == nDot || nDomainLength - 1 == nRevDot)
		return FALSE;

	CStringArray sArrTitles;
	for (int i2 = nDomainLength - 2; i2 != 0; --i2) {
		if (L'.' == sDomain[i2]) {
			sArrTitles.Add(sDomain.Right(sDomain.GetLength() - 1 - i2));
			sDomain = sDomain.Left(i2);
			if (L'.' == sDomain[i2 - 1])
				return FALSE;
		}
	}
	sArrTitles.Add(sDomain);

	for (int i3 = 0; i3 != sArrTitles.GetSize(); ++i3) {
		CString sTitle = sArrTitles[i3];
		int nTitleLength = sTitle.GetLength();
		if (nTitleLength > 63 || nTitleLength < 1)
			return FALSE;

		for (int j1 = 0; j1 != nTitleLength; ++j1) {
			wchar_t c = sTitle[j1];
			if ((0 == j1 || nTitleLength - 1 == j1) && L'-' == c)
				return FALSE;

			if (0 != j1) {
				wchar_t cPrev = sTitle[j1 - 1];
				if (L'-' == c && L'-' == cPrev)
					return FALSE;
			}

			if (!(c >= L'a'&&c <= L'z' || c >= L'0'&&c <= L'9' || L'-' == c))
				return FALSE;
		}
	}
	return TRUE;
}
static BOOL _CheckAccountFormat(const CString& cs) {
	int nLen = cs.GetLength();
	BOOL bAllNumber = TRUE;
	for (int i = 0; i < nLen; i++) {
		if (cs[i] < L'0'&& cs[i] > L'9') {
			bAllNumber = FALSE;
			break;
		}
	}
	if (bAllNumber) {
		if (nLen == 11 && cs[0] == L'1') {
			return TRUE;
		}
	}
	if (_CheckEmail(cs)) {
		return TRUE;
	}
	return FALSE;
}
static BOOL _IsPhone(const CString& cs)
{
	int nLen = cs.GetLength();
	if (nLen == 11) {
		if (cs[0] == L'1') {
			for (int i = 1; i < nLen; i++) {
				if (cs[i]<L'0' || cs[i]>L'9') {
					return FALSE;
				}
			}
			return TRUE;
		}

	}
	return FALSE;
}




CWXLoginWnd::CWXLoginWnd()
{
	m_bLoadImg = FALSE;
	m_bNeedRefresh = FALSE;
	m_pDownloadThread = NULL;
	m_pQueryWXLoginStateThread = NULL;
	m_nTicketExpiresSec = 0;
	m_nPollIntervalMs = 0;
}
CWXLoginWnd::~CWXLoginWnd()
{
	m_Img.Destroy();
	
}
BEGIN_MESSAGE_MAP(CWXLoginWnd, CWnd)
	ON_WM_PAINT()
	ON_WM_CREATE()
	
	ON_WM_LBUTTONUP()
	ON_WM_LBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_WM_TIMER()
	ON_WM_DESTROY()
	
	
END_MESSAGE_MAP()

void CWXLoginWnd::DownloadCodePic()
{
	
	
	
	m_csWxTicket.Empty();
	m_csWxPollSecret.Empty();

	CWechatQrInfo qr;
	CApiError err;
	AmdLogApi(L"wxlogin: DownloadCodePic enter");
	IAccountService* pAcct = (theApp.GetProvider() != NULL) ? theApp.GetProvider()->Account() : NULL;
	AmdLogApi(pAcct != NULL ? L"wxlogin: account ok" : L"wxlogin: account NULL");
	if (pAcct == NULL || !pAcct->CreateWechatTicket(qr, &err)) {
		AmdLogApi(L"wxlogin: CreateWechatTicket failed");
		if (err.strCode == _T("wechat_unavailable")) {
			
			
			CWXLoginDlg* pDlg = (CWXLoginDlg*)GetParent();
			if (pDlg != NULL && ::IsWindow(pDlg->GetSafeHwnd())) {
				pDlg->PostMessage(NOTIFY_WECHAT_UNAVAILABLE);
			}
			return;
		}
		
		
		m_bLoadImg = FALSE;
		m_bNeedRefresh = TRUE;
		this->Invalidate();
		return;
	}

	if (qr.nPollIntervalMs > 0) m_nPollIntervalMs = qr.nPollIntervalMs;
	if (qr.nExpiresInSeconds > 0) m_nTicketExpiresSec = qr.nExpiresInSeconds;
	m_csWxTicket = qr.strTicket;
	m_csWxPollSecret = qr.strPollSecret;

	CStringA csBase64Data = _UnicodeToUtf8(qr.strQrBase64);
	LoadLoginImg(csBase64Data);
	if (!m_bLoadImg) {
		
		
		m_bNeedRefresh = TRUE;
		this->Invalidate();
	}
}

static UINT _QueryWXLoginStateThreadProc(LPVOID param) {
	CWXLoginWnd* pWnd = (CWXLoginWnd*)param;
	pWnd->QueryLoginState();
	return 0L;
}
void CWXLoginWnd::LoadLoginImg(CStringA& imgData)
{
	m_Img.Destroy();
	if (_gLoadBase64ImgData(imgData, m_Img)) {
		m_bLoadImg = TRUE;
		int w = m_Img.GetWidth();
		int h = m_Img.GetHeight();

		CRect rc;
		GetWindowRect(&rc);
		this->GetParent()->ScreenToClient(&rc);
		int x = rc.left + rc.Width() / 2;
		int y = rc.top + rc.Height() / 2;
		CRect rcImg;
		int w2 = w / 2;
		int h2 = h / 2;
		rcImg.left = x - w2/2;
		rcImg.top = y - h2/2;
		rcImg.right = rcImg.left + w2;
		rcImg.bottom = rcImg.top + h2;

		this->MoveWindow(rcImg);
		this->Invalidate();


		m_pQueryWXLoginStateThread = ::AfxBeginThread(_QueryWXLoginStateThreadProc, this);
	}

}

static UINT _GetCodePicThreadProc(LPVOID param) {
	CWXLoginWnd* pWnd = (CWXLoginWnd*)param;
	pWnd->DownloadCodePic();
	return 0L;
}
int CWXLoginWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;
	m_pDownloadThread = ::AfxBeginThread(_GetCodePicThreadProc, this);
	
	return 0;
}
void CWXLoginWnd::OnPaint()
{
	CPaintDC dc(this);
	CRect rcClient;
	this->GetClientRect(rcClient);
	dc.FillSolidRect(rcClient, RGB(255, 255, 255));
	CFont* pDlgFont = theApp.GetDlgFont();
	CFont* pOldFont = NULL;
	if (pDlgFont) {
		pOldFont = dc.SelectObject(pDlgFont);
	}

	if (m_bLoadImg) {
		







		
		m_Img.Draw(dc.GetSafeHdc(), rcClient);
	}
	else if (m_bNeedRefresh) {
		
		CString csTip = L"二维码已过期，请点击刷新二维码！";
		CRect rcCalc;
		dc.DrawText(csTip, rcCalc, DT_CALCRECT);
		CString csRefresh = L"刷新";
		CRect rcRef;
		dc.DrawText(csRefresh, rcRef, DT_CALCRECT);
		int nLineSpace = 24;

		
		
		dc.DrawText(csTip, rcClient, DT_CENTER|DT_VCENTER|DT_SINGLELINE);

		CRect rcBtn = rcClient;
		rcBtn.top = (rcClient.Height() - rcCalc.Height()) / 2 + nLineSpace;
		rcBtn.bottom = rcBtn.top + rcRef.Height() + 2;
		COLORREF clr = dc.SetTextColor(RGB(0, 0, 255));
		dc.DrawText(csRefresh, rcBtn, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
		dc.SetTextColor(clr);
		m_rcRefreshBtn = rcBtn;
	}
	else {
		CString csTip = L"二维码加载中...";
		dc.DrawText(csTip, rcClient, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
	}
	if (pOldFont) {
		dc.SelectObject(pOldFont);
	}
}
void CWXLoginWnd::OnLButtonUp(UINT nFlags, CPoint point)
{
	CWnd::OnLButtonUp(nFlags, point);
}
void CWXLoginWnd::OnLButtonDown(UINT nFlags, CPoint point)
{
	if (m_rcRefreshBtn.PtInRect(point)) {
		m_rcRefreshBtn.SetRectEmpty();
		m_bLoadImg = FALSE;
		m_bNeedRefresh = FALSE;
		this->Invalidate();
		m_pDownloadThread = ::AfxBeginThread(_GetCodePicThreadProc, this);
		
	}
	CWnd::OnLButtonDown(nFlags, point);
}
void CWXLoginWnd::OnMouseMove(UINT nFlags, CPoint point)
{
	CWnd::OnMouseMove(nFlags, point);
}
void CWXLoginWnd::QueryLoginState()
{
	
	
	
	
	const int nIntervalMs = (m_nPollIntervalMs > 0) ? m_nPollIntervalMs : 2000;
	int nMaxTries = 1;
	if (m_nTicketExpiresSec > 0) {
		nMaxTries = (m_nTicketExpiresSec * 1000) / nIntervalMs;
		if (nMaxTries < 1) nMaxTries = 1;
	}

	for (int i = 0; i < nMaxTries; ++i) {
		CWechatPollInfo info;
		CApiError err;
		
		
		if (!theApp.GetLicenseMgr()->PollWechatTicketEx(
				m_csWxTicket, m_csWxPollSecret, info, &err)) {
			if (err.nHttpStatus == 403 || err.nHttpStatus == 404) {
				break;   
			}
			
			Sleep(nIntervalMs);
			continue;
		}

		if (info.strStatus == _T("confirmed")) {
			
			
			
			
			CWXLoginDlg* pDlg = (CWXLoginDlg*)GetParent();
			if (pDlg != NULL && ::IsWindow(pDlg->GetSafeHwnd())) {
				pDlg->PostMessage(NOTIFY_QUERYLOGINING_FINISH);
			}
			return;
		}
		if (info.strStatus == _T("expired")) {
			break;   
		}
		Sleep(nIntervalMs);   
	}

	
	
	m_bLoadImg = FALSE;
	m_bNeedRefresh = TRUE;
	this->Invalidate();
}
void CWXLoginWnd::OnTimer(UINT_PTR nIDEvent)
{
	CWnd::OnTimer(nIDEvent);
	







}
void CWXLoginWnd::OnDestroy()
{
	if (m_pDownloadThread) {
		WaitForSingleObject(m_pDownloadThread->m_hThread, IGNORE);
		TerminateThread(m_pDownloadThread->m_hThread, 0);
		m_pDownloadThread = NULL;
	}
	if (m_pQueryWXLoginStateThread) {
		WaitForSingleObject(m_pQueryWXLoginStateThread->m_hThread, IGNORE);
		TerminateThread(m_pQueryWXLoginStateThread->m_hThread, 0);
		m_pQueryWXLoginStateThread = NULL;
	}
	CWnd::OnDestroy();
}





IMPLEMENT_DYNAMIC(CWXLoginDlg, CDialogEx)

CWXLoginDlg::CWXLoginDlg(CWnd* pParent )
	: CDialogEx(IDD, pParent)
{
	m_nLoginMode = LOGIN_MODE_EMAIL_PHONE; 
	m_bShowEmailFormatTip = FALSE;
	
	m_pChildVCodeDlg = NULL;
	m_bEmailOnly = FALSE;

	m_pChildPwdDlg = NULL;
	m_bShowAccountDlg = TRUE;
	m_pChildBindingDlg = NULL;

	m_hBgBrush = NULL;
	m_bClickCloseBtn = FALSE;
	m_bHoverCloseBtn = FALSE;
	m_pBmpBg = NULL;
	m_pChildVCodeDlg = NULL;
	m_pChildPwdDlg = NULL;
	m_pChildBindingDlg = NULL;
	m_bInEmailEdt = FALSE;
	
	m_pLogoBmp = NULL;

	m_pAuthTask = NULL;
	m_bAuthBusy = FALSE;
	m_nAuthEpoch = 0;
}

CWXLoginDlg::~CWXLoginDlg()
{
	if (m_wndImg.GetSafeHwnd()) {
		m_wndImg.DestroyWindow();
	}
}

void CWXLoginDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_EDIT_ACCOUNT, m_editAccount);
	DDX_Control(pDX, IDC_BUTTON_NEXT, m_btnNext);

}

BOOL CWXLoginDlg::OnInitDialog()
{
	AmdLogApi(L"wxlogin: OnInitDialog enter");
	CDialogEx::OnInitDialog();
	AmdLogApi(L"wxlogin: base OnInitDialog done");
	theApp.EnableWindowRoundedCorners(GetSafeHwnd(), DWMWCP_ROUND_A);


	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));
	if (m_csTip.IsEmpty()) {
		m_csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_LOGIN_EDIT_TIP);
	}



	
	
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	{
		CSkinMgr* pSkin = CSkinMgr::Get();
		m_btnNext.SetPrimaryColors(pSkin->m_clrAccent, pSkin->m_clrAccentHover,
		                           Color(255, 255, 255));
	}
	m_btnNext.EnableWindow(FALSE);

	m_btnNext.SetCartonImg(IDR_PDF_LODAING_MIN);
	





	
	



	CRect rcImg;
	CWnd* pStatic = GetDlgItem(IDC_STATIC_CODEPIC);
	if (pStatic) {
		pStatic->GetWindowRect(rcImg);
		this->ScreenToClient(&rcImg);
		pStatic->ShowWindow(SW_HIDE);
	}
	
	UINT uStcs[] = { IDC_STATIC_TITLE, IDC_STATIC_LOGINTYPE_WX, IDC_STATIC_LOGINTYPE_MAIL, IDC_STATIC_NOCORRECT_TIP,IDC_STATIC_NEWACCOUT_TIP,IDC_STATIC_ACCEPT_TIP1, IDC_STATIC_ACCEPT_TIP2 };
	for (int i = 0; i < sizeof(uStcs) / sizeof(UINT); i++) {
		CWnd* pCtl = GetDlgItem(uStcs[i]);
		if (pCtl == NULL) {
			CString cs; cs.Format(L"wxlogin: missing control %u", uStcs[i]);
			AmdLogApi(cs);
			continue;
		}
		pCtl->ShowWindow(SW_HIDE);
	}

	
	
	
	
	
	
	
	



	if (m_bEmailOnly) {
		m_nLoginMode = LOGIN_MODE_EMAIL_PHONE;
		
	}
	else {
		m_wndImg.Create(NULL, NULL, WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN, rcImg, this, 0);
	}
	
	
	ShowLoginMode(m_nLoginMode);

	if (GetDlgItem(IDC_STATIC_VCODEAREA) != NULL) {
		GetDlgItem(IDC_STATIC_VCODEAREA)->ShowWindow(SW_HIDE);
	} else {
		AmdLogApi(L"wxlogin: missing IDC_STATIC_VCODEAREA");
	}

	CRect rcDlg;
	GetClientRect(&rcDlg);
	m_pBmpBg = pSkinMgr->LoadPDFPage(IDR_PDF_LOGIN_ICONS, ICON_LOGINDLG_BG, rcDlg.Width(), rcDlg.Height());

	CRect rcLogo;
	CWnd* pLogo = GetDlgItem(IDC_STATIC_LOGO);
	if (pLogo != NULL) {
		pLogo->GetWindowRect(&rcLogo);
		ScreenToClient(&rcLogo);
		m_pLogoBmp = pSkinMgr->LoadPDFPage(IDR_PDF_LOGIN_ICONS, ICON_LOGINDLG_LOGO, rcLogo.Width(), rcLogo.Height());
		pLogo->ShowWindow(SW_HIDE);
	} else {
		AmdLogApi(L"wxlogin: missing IDC_STATIC_LOGO");
	}
	return TRUE;  
				  
}

BEGIN_MESSAGE_MAP(CWXLoginDlg, CDialogEx)
	ON_MESSAGE(WM_AMD_THEME_CHANGED, &CWXLoginDlg::OnThemeChanged)
	
	ON_MESSAGE(NOTIFY_QUERYLOGINING_FINISH, OnMsgQueryLoginFinish)
	ON_MESSAGE(NOTIFY_WECHAT_UNAVAILABLE, OnMsgWechatUnavailable)
	ON_WM_PAINT()
	ON_WM_CTLCOLOR()
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_EN_CHANGE(IDC_EDIT_ACCOUNT, OnEditChange_Email)
	ON_STN_CLICKED(IDC_STATIC_ACCEPT_TIP2, &CWXLoginDlg::OnStnClickedStaticAcceptTip2)
	ON_WM_DESTROY()
	ON_MESSAGE(WM_APP_AUTH_DONE, &CWXLoginDlg::OnAuthDone)
	ON_BN_CLICKED(IDC_BUTTON_NEXT, &CWXLoginDlg::OnBnClickedButtonNext)
	ON_WM_ERASEBKGND()
END_MESSAGE_MAP()


void CWXLoginDlg::OnVCodeBack()
{
	if (m_pChildVCodeDlg) {
		m_pChildVCodeDlg->DestroyWindow();
		delete m_pChildVCodeDlg;
		m_pChildVCodeDlg = NULL;
	}
	
	
	ShowLoginArea();
}
void CWXLoginDlg::OnPwdBack()
{
	if (m_pChildPwdDlg) {
		m_pChildPwdDlg->DestroyWindow();
		delete m_pChildPwdDlg;
		m_pChildPwdDlg = NULL;
	}
	ShowLoginArea();
}
void CWXLoginDlg::GotoPwdUI()
{
	CString csAccount;
	m_editAccount.GetWindowText(csAccount);
	if (NULL == m_pChildPwdDlg) {
		CRect rcChild;
		GetDlgItem(IDC_STATIC_VCODEAREA)->GetWindowRect(rcChild);
		ScreenToClient(rcChild);
		m_pChildPwdDlg = new CAccountPwdDlg(this);
		m_pChildPwdDlg->m_pHost = this;
		m_pChildPwdDlg->m_csAccount = csAccount;
		m_pChildPwdDlg->Create(IDD_ACCOUNTPWD, this);
		m_pChildPwdDlg->MoveWindow(rcChild);

	}
	m_pChildPwdDlg->ShowWindow(SW_SHOW);
	if (m_pChildVCodeDlg) {
		m_pChildVCodeDlg->ShowWindow(SW_HIDE);
		m_pChildVCodeDlg->DestroyWindow();
		delete m_pChildVCodeDlg;
		m_pChildVCodeDlg = NULL;
	}
}
void CWXLoginDlg::GotoVCode()
{
	CString csAccount;
	m_editAccount.GetWindowText(csAccount);
	
	if (NULL == m_pChildVCodeDlg) {
		CRect rcChild;
		GetDlgItem(IDC_STATIC_VCODEAREA)->GetWindowRect(rcChild);
		ScreenToClient(rcChild);
		m_pChildVCodeDlg = new CVeriyCodeDlg(this);
		m_pChildVCodeDlg->m_pHost = this;
		m_pChildVCodeDlg->m_csAccount = csAccount;
		m_pChildVCodeDlg->Create(IDD_VERIFYCODE, this);
		m_pChildVCodeDlg->MoveWindow(rcChild);

	}
	m_pChildVCodeDlg->ShowWindow(SW_SHOW);
	
	
	BeginLogin(kAmdAuthRequestCode, m_pChildVCodeDlg, csAccount, L"");

	if (m_pChildPwdDlg) {
		m_pChildPwdDlg->ShowWindow(SW_HIDE);
		m_pChildPwdDlg->DestroyWindow();
		delete m_pChildPwdDlg;
		m_pChildPwdDlg = NULL;
	}
}
void CWXLoginDlg::OnStnClickedStaticAcceptTip2()
{

}
void CWXLoginDlg::OnLoginSucess()
{
	EndDialog(IDOK);
	CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();
	if (m_bShowAccountDlg) {
		
		if (pMFrm) {
			pMFrm->OnAccount();
			
		}
	}
	else {
		CString csTitle = CAmdEdt_LanguageMgr::LoadStringW("AmindPDF", IDS_ACCOUNT_BTN_UPGRADE);
		CString csUser, csPwd, csToken;
		BOOL bKey = FALSE;
		BOOL bWeixin = FALSE;
		theApp.GetStoreUserInfo(bKey, bWeixin, csUser, csPwd, csToken);
		if (!csUser.IsEmpty()) {
			if (!bKey) {
				if (theApp.HasLicense()) {
					csTitle = csUser;
				}
			}
		}
		pMFrm->UpdateAccountBtn(csTitle);
	}
	
}
void CWXLoginDlg::OnLoginSucess_Pwd()
{
	EndDialog(IDOK);
	if (m_bShowAccountDlg) {
		CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();
		if (pMFrm) {
			pMFrm->OnLoginSuccess();
		}
	}
	
}
void CWXLoginDlg::OnLoginFail()
{
	
	

	int nErr = theApp.GetLicenseMgr()->GetErrCode();
	PromptLoginErro(nErr);
}










namespace {

UINT AFX_CDECL _WxAuthWorker(LPVOID pParam)
{
	
	CAmdAuthJob* pJob = (CAmdAuthJob*)pParam;

	CAmdAuthResult* pRes = new CAmdAuthResult;
	pRes->nOp             = pJob->nOp;
	pRes->bOk             = FALSE;
	pRes->bCreatedAccount = FALSE;
	pRes->bCodeDead       = FALSE;
	pRes->bTransport      = FALSE;
	pRes->nHttpStatus     = 0;
	pRes->strEmail        = pJob->strEmail;
	pRes->strSecret       = pJob->strSecret;

	CAmdEdt_LicenseMgr* pMgr = theApp.GetLicenseMgr();
	if (pMgr != NULL) {
		CApiError err;
		switch (pJob->nOp) {
		case kAmdAuthRequestCode:
			pRes->bOk = pMgr->RequestCodeEx(pJob->strEmail, &err);
			break;
		case kAmdAuthVerifyCode:
			pRes->bOk = pMgr->Login_VCodeEx(pJob->strEmail, pJob->strSecret,
			                                &err, &pRes->bCreatedAccount);
			break;
		case kAmdAuthLoginPwd:
			pRes->bOk = pMgr->Login_PwdEx(pJob->strEmail, pJob->strSecret, &err);
			break;
		}
		if (!pRes->bOk) {
			pRes->strCode     = err.strCode;
			pRes->strDetail   = err.strDetail;
			pRes->nHttpStatus = err.nHttpStatus;
			pRes->bTransport  = err.IsTransport();
			pRes->bCodeDead   = err.IsCodeDead();
		}
	}

	
	pJob->pTask->PostResult(pRes);
	pJob->pTask->Release();
	delete pJob;
	return 0;
}

} 

void CWXLoginDlg::AbandonAuthTask()
{
	if (m_pAuthTask != NULL) {
		m_pAuthTask->Abandon();
		m_pAuthTask->Release();
		m_pAuthTask = NULL;
	}
	m_bAuthBusy = FALSE;
}

BOOL CWXLoginDlg::BeginLogin(AmdAuthOp nOp, CWnd* pChildBusy,
                             const CString& csAccount, const CString& csSecret)
{
	if (m_bAuthBusy) {
		
		
		return FALSE;
	}

	
	if (m_pAuthTask != NULL) {
		m_pAuthTask->Release();
		m_pAuthTask = NULL;
	}

	++m_nAuthEpoch;   

	m_pAuthTask = new CAmdAuthTask(GetSafeHwnd(),
	                               pChildBusy ? pChildBusy->GetSafeHwnd() : NULL,
	                               nOp, m_nAuthEpoch);
	m_pAuthTask->AddRef();   

	CAmdAuthJob* pJob = new CAmdAuthJob;
	pJob->pTask     = m_pAuthTask;
	pJob->nOp       = nOp;
	pJob->strEmail  = csAccount;
	pJob->strSecret = csSecret;

	m_bAuthBusy = TRUE;

	CWinThread* pThread = ::AfxBeginThread(_WxAuthWorker, pJob);
	if (pThread == NULL) {
		delete pJob;
		m_pAuthTask->Release();   
		AbandonAuthTask();        
		return FALSE;
	}
	return TRUE;
}



static CString _WxErrText(const CApiError& err)
{
	struct { LPCTSTR pszCode; UINT uID; } kMap[] = {
		{ _T("invalid_code"),      IDS_ACCOUNT_ERR_VERIFYCODE  },
		{ _T("code_expired"),      IDS_ACCOUNT_ERR_VCODEEXPIRED},
		{ _T("too_many_attempts"), IDS_ACCOUNT_ERR_VCODEUPON  },
		{ _T("invalid_credentials"),IDS_ACCOUNT_ERR_PWD        },
		{ _T("invalid_session"),   IDS_ACCOUNT_ERR_LOGINMETHOD},
	};
	for (int i = 0; i < _countof(kMap); ++i) {
		if (err.strCode == kMap[i].pszCode) {
			CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", kMap[i].uID);
			if (!cs.IsEmpty()) return cs;
		}
	}
	return AmdApiErrorText(err);
}

LRESULT CWXLoginDlg::OnThemeChanged(WPARAM , LPARAM )
{
	
	if (m_pChildVCodeDlg && ::IsWindow(m_pChildVCodeDlg->GetSafeHwnd())) {
		m_pChildVCodeDlg->SendMessage(WM_AMD_THEME_CHANGED);
	}
	if (m_pChildPwdDlg && ::IsWindow(m_pChildPwdDlg->GetSafeHwnd())) {
		m_pChildPwdDlg->SendMessage(WM_AMD_THEME_CHANGED);
	}
	Invalidate();
	return 0;
}

LRESULT CWXLoginDlg::OnAuthDone(WPARAM wParam, LPARAM lParam)
{
	CAmdAuthResult* pResult = (CAmdAuthResult*)lParam;
	if (pResult == NULL) {
		return 0;
	}
	if ((UINT)wParam != m_nAuthEpoch) {
		delete pResult;   
		return 0;
	}

	m_bAuthBusy = FALSE;

	
	
	const AmdAuthOp nOp   = pResult->nOp;
	const BOOL      bOk   = pResult->bOk;
	const BOOL      bDead = pResult->bCodeDead;
	CApiError err;
	err.nHttpStatus = pResult->nHttpStatus;
	err.strCode     = pResult->strCode;
	err.strDetail   = pResult->strDetail;
	delete pResult;
	pResult = NULL;

	
	if (::IsWindow(m_btnNext.GetSafeHwnd())) {
		m_btnNext.StopPlayCarton();
		m_btnNext.EnableWindow(TRUE);
	}
	if (m_pAuthTask != NULL) {
		HWND hChild = m_pAuthTask->GetChildBusy();
		if (hChild != NULL && ::IsWindow(hChild)) {
			::PostMessage(hChild, WM_APP_AUTH_BUSY_END, 0, 0);
		}
	}

	switch (nOp) {
	case kAmdAuthRequestCode:
		if (bOk) {
			
			
			if (m_pChildVCodeDlg != NULL && ::IsWindow(m_pChildVCodeDlg->GetSafeHwnd())) {
				m_pChildVCodeDlg->ShowWindow(SW_SHOW);
				
				GetDlgItem(IDC_BUTTON_NEXT)->ShowWindow(SW_HIDE);
			} else {
				
				ShowLoginArea();
			}
		} else {
			
			ShowLoginArea();
			MessageBox(_WxErrText(err));
		}
		break;

	case kAmdAuthVerifyCode:
	case kAmdAuthLoginPwd:
		if (bOk) {
			
			if (nOp == kAmdAuthVerifyCode) {
				OnLoginSucess();
			} else {
				OnLoginSucess_Pwd();
			}
		} else {
			if (bDead && m_pChildVCodeDlg != NULL
			    && ::IsWindow(m_pChildVCodeDlg->GetSafeHwnd())) {
				
				
				m_pChildVCodeDlg->ResetAfterDeadCode();
			}
			OnLoginFail();
			MessageBox(_WxErrText(err));
		}
		break;
	}
	return 0;
}







void CWXLoginDlg::OnBindPhoneSuccess()
{
	OnLoginSucess();
}
void CWXLoginDlg::PromptLoginErro(int nErr)
{
	UINT uID = 0;
	switch (nErr)
	{
	case 1:
		uID = IDS_ACCOUNT_ERR_PWD;
		break;
	case 2:
		uID = IDS_ACCOUNT_ERR_ACCOUNTNOTUSE;
		break;
	case 3:
		uID = IDS_ACCOUNT_ERR_VERIFYCODE;
		break;
	case 4:
		uID = IDS_ACCOUNT_ERR_VCODEEXPIRED;
		break;
	case 5:
		uID = IDS_ACCOUNT_ERR_VCODEUPON;
		break;
	case 9:
		uID = IDS_ACCOUNT_ERR_LOGINMETHOD;
		break;
	default:
		break;
	}
	CString csErr = CAmdEdt_LanguageMgr::LoadString("AmindPDF", uID);
	MessageBox(csErr);
}
void CWXLoginDlg::OnBnClickedRefresh()
{
	
	
}

LRESULT CWXLoginDlg::OnMsgQueryLoginFinish(WPARAM wParam, LPARAM lParam)
{
	
	this->EndDialog(IDOK);
	if (m_bShowAccountDlg) {
		OnLoginSucess();
	}

	
	return 0L;
}

LRESULT CWXLoginDlg::OnMsgWechatUnavailable(WPARAM , LPARAM )
{
	
	
	
	
	
	if (m_wndImg.GetSafeHwnd()) {
		m_wndImg.ShowWindow(SW_HIDE);
	}
	m_nLoginMode = LOGIN_MODE_EMAIL_PHONE;
	ShowLoginMode(m_nLoginMode);
	return 0L;
}
static void _DrawImage(const CString& csImg, CRect rect, CDC* pDC, BOOL bAlignLeft = FALSE) {
	CImage img;
	if (E_FAIL == img.Load(csImg)) {
		return;
	}
	int img_w = img.GetWidth();
	int img_h = img.GetHeight();
	float scale_w = (float)rect.Width() / (float)img_w;
	float scale_h = (float)rect.Height() / (float)img_h;
	float sc = min(scale_w, scale_h);


	int left = 0;
	int top = 0;
	CRect rcBanner = rect;
	rcBanner.left = left;
	rcBanner.top = top;
	rcBanner.right = left + img_w;
	rcBanner.bottom = top + img_h;
	img.Draw(pDC->GetSafeHdc(), rcBanner);
}
void CWXLoginDlg::OnEditChange_Email()
{
	CString csTitle;
	m_editAccount.GetWindowText(csTitle);
	csTitle.Trim();
	if (csTitle.IsEmpty()) {
		csTitle = m_csTip;
	}

	m_btnNext.EnableWindow(0 != csTitle.Compare(m_csTip));
}
HBRUSH CWXLoginDlg::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
{
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CRect rcClient;
	pWnd->GetClientRect(rcClient);
	if (nCtlColor == CTLCOLOR_STATIC) {
		pDC->FillSolidRect(rcClient, Color(255,255,255).ToCOLORREF());
	}
	else if (nCtlColor == CTLCOLOR_EDIT) {
		pDC->SetTextColor(Color(255,91,91,91).ToCOLORREF());
		return (HBRUSH)::GetStockObject(WHITE_BRUSH);

	}
	if (NULL == m_hBgBrush) {
		m_hBgBrush = ::CreateSolidBrush(Color(255,255,255).ToCOLORREF());
	}
	return m_hBgBrush;
}
void CWXLoginDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	CDialogEx::OnMouseMove(nFlags, point);
	if (m_bEmailOnly) {
		return;
	}
	CRect rcWX; CRect rcMail;
	GetDlgItem(IDC_STATIC_LOGINTYPE_WX)->GetWindowRect(rcWX);
	this->ScreenToClient(&rcWX);
	GetDlgItem(IDC_STATIC_LOGINTYPE_MAIL)->GetWindowRect(rcMail);
	this->ScreenToClient(&rcMail);
	if (rcWX.PtInRect(point) || rcMail.PtInRect(point)
		|| m_rcAgreement.PtInRect(point) || m_rcLicense.PtInRect(point)) {
		::SetCursor(::LoadCursor(NULL, IDC_HAND));
		return;
	}
	else {
		::SetCursor(::LoadCursor(NULL, IDC_ARROW));
	}

	if (!m_bHoverCloseBtn) {
		if (m_rcCloseBtn.PtInRect(point)) {
			m_bHoverCloseBtn = TRUE;
			InvalidateRect(&m_rcCloseBtn);
		}
	}
	else {
		if (!m_rcCloseBtn.PtInRect(point)) {
			m_bHoverCloseBtn = FALSE;
			InvalidateRect(&m_rcCloseBtn);
		}
	}
	BOOL b = m_bInEmailEdt;
	m_bInEmailEdt = m_rcEmailEdt.PtInRect(point);
	if (b != m_bInEmailEdt) {
		InvalidateRect(&m_rcEmailEdt);
	}


}
void CWXLoginDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
	m_ptLbtnDown = point;
	m_bClickCloseBtn = m_rcCloseBtn.PtInRect(point);
	if (m_bClickCloseBtn) {
		return;
	}


	CRect rcWX; CRect rcMail;
	GetDlgItem(IDC_STATIC_LOGINTYPE_WX)->GetWindowRect(rcWX);
	this->ScreenToClient(&rcWX);
	GetDlgItem(IDC_STATIC_LOGINTYPE_MAIL)->GetWindowRect(rcMail);
	this->ScreenToClient(&rcMail);
	if (rcWX.PtInRect(point) || rcMail.PtInRect(point)) {
		if (rcWX.PtInRect(point)) {
			if (m_nLoginMode == LOGIN_MODE_WX) {
				return;
			}
			m_nLoginMode = LOGIN_MODE_WX;
		}
		else if (rcMail.PtInRect(point)) {
			if (m_nLoginMode == LOGIN_MODE_EMAIL_PHONE) {
				return;
			}
			m_nLoginMode = LOGIN_MODE_EMAIL_PHONE;
		}
		CRect rcInv = rcWX;
		rcInv.right = rcMail.right;
		rcInv.top = rcInv.bottom;
		rcInv.bottom += 16;
		
		InvalidateRect(rcInv);
	}

	ShowLoginMode(m_nLoginMode);
	CDialogEx::OnLButtonDown(nFlags, point);
}
void CWXLoginDlg::OnLButtonUp(UINT nFlags, CPoint point)
{
	
	CDialogEx::OnLButtonUp(nFlags, point);

	if (m_bClickCloseBtn && m_rcCloseBtn.PtInRect(point)) {
		CDialogEx::EndDialog(IDCANCEL);
		return;
	}
	
	if (m_rcAgreement.PtInRect(point)) {
		CString csUrl = CAmdEdt_LanguageMgr::BuildSiteUrl(_T("/account/license-agreement"));
		if (!csUrl.IsEmpty()) {
			ShellExecute(NULL, _T("open"), csUrl, NULL, NULL, SW_SHOWNORMAL);
		}
		return;
	}

	if (m_rcLicense.PtInRect(point)) {
		CString csUrl = CAmdEdt_LanguageMgr::BuildSiteUrl(_T("/account/privacy-policy"));
		if (!csUrl.IsEmpty()) {
			ShellExecute(NULL, _T("open"), csUrl, NULL, NULL, SW_SHOWNORMAL);
		}
		return;
	}
}
void CWXLoginDlg::ShowLoginMode(int nMode)
{
	
	if (m_pChildVCodeDlg) {
		m_pChildVCodeDlg->ShowWindow(SW_HIDE);
	}
	if (m_pChildPwdDlg) {
		m_pChildPwdDlg->ShowWindow(SW_HIDE);
	}
	if (nMode == LOGIN_MODE_WX) {
		if (m_wndImg.GetSafeHwnd()) {
			m_wndImg.ShowWindow(nMode == LOGIN_MODE_WX ? SW_SHOW : SW_HIDE);
		}
		
	}
	
	if (nMode == LOGIN_MODE_WX) {
		GetDlgItem(IDC_EDIT_ACCOUNT)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_STATIC_NOCORRECT_TIP)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_BUTTON_NEXT)->ShowWindow(SW_HIDE);
	
	
	
	

		
	}
	else if (nMode == LOGIN_MODE_EMAIL_PHONE) {
		if (m_wndImg.GetSafeHwnd()) {
			m_wndImg.ShowWindow(SW_HIDE);
		}
		
		GetDlgItem(IDC_EDIT_ACCOUNT)->ShowWindow(SW_SHOW);
	
		GetDlgItem(IDC_BUTTON_NEXT)->ShowWindow(SW_SHOW);
	
	
	
	
		


	}
	Invalidate();
}




void CWXLoginDlg::OnBnClickedButtonNext()
{
	m_bShowEmailFormatTip = FALSE;
	CString csAccount;
	m_editAccount.GetWindowText(csAccount);
	csAccount.Trim();
	if (!_CheckAccountFormat(csAccount)) {
		
		m_bShowEmailFormatTip = TRUE;
		CRect rcTip;
		GetDlgItem(IDC_STATIC_NOCORRECT_TIP)->GetWindowRect(&rcTip);
		ScreenToClient(&rcTip);
		InvalidateRect(rcTip);
		return;
	}
	m_btnNext.StartPlayCarton(300);
	m_btnNext.EnableWindow(FALSE);
	
	if (LOGIN_MODE_WX == m_nLoginMode)
	{
		m_wndImg.ShowWindow(SW_HIDE);
	}

	
	
	
	
	
	
	if (NULL == m_pChildVCodeDlg) {
		CRect rcChild;
		GetDlgItem(IDC_STATIC_VCODEAREA)->GetWindowRect(rcChild);
		ScreenToClient(rcChild);
		m_pChildVCodeDlg = new CVeriyCodeDlg(this);
		m_pChildVCodeDlg->m_pHost = this;
		m_pChildVCodeDlg->m_csAccount = csAccount;
		m_pChildVCodeDlg->Create(IDD_VERIFYCODE, this);
		m_pChildVCodeDlg->MoveWindow(rcChild);
	}
	m_pChildVCodeDlg->ShowWindow(SW_HIDE);   

	if (!BeginLogin(kAmdAuthRequestCode, m_pChildVCodeDlg, csAccount, L"")) {
		m_btnNext.StopPlayCarton();
		m_btnNext.EnableWindow(TRUE);
		return;
	}
	GetDlgItem(IDC_EDIT_ACCOUNT)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_STATIC_NOCORRECT_TIP)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_STATIC_NEWACCOUT_TIP)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_STATIC_ACCEPT_TIP1)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_STATIC_ACCEPT_TIP2)->ShowWindow(SW_HIDE);

	
	
	
}
void CWXLoginDlg::OnOK()
{
	OnBnClickedButtonNext();
}
void CWXLoginDlg::OnDestroy()
{
	
	
	
	AbandonAuthTask();
	CDialogEx::OnDestroy();
	::DeleteObject(m_hBgBrush);

	if (m_pBmpBg) {
		m_pBmpBg->Release();
		m_pBmpBg = NULL;
	}
	if (m_pLogoBmp) {
		m_pLogoBmp->Release();
		m_pLogoBmp = NULL;
	}
	if (m_pChildVCodeDlg) {
		m_pChildVCodeDlg->DestroyWindow();
		delete m_pChildVCodeDlg;
		m_pChildVCodeDlg = NULL;
	}
	if (m_pChildPwdDlg) {
		m_pChildPwdDlg->DestroyWindow();
		delete m_pChildPwdDlg;
		m_pChildPwdDlg = NULL;
	}
	if (m_pChildBindingDlg) {
		m_pChildBindingDlg-> DestroyWindow();
		delete m_pChildBindingDlg;
		m_pChildBindingDlg = NULL;
	}
}
BOOL CWXLoginDlg::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;
}
void CWXLoginDlg::OnPaint()
{
	CPaintDC dc(this);


	CRect rcClient;
	GetClientRect(rcClient);
	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(&dc, rcClient.Width(), rcClient.Height());
	memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);
	
	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CSkinMgr::FilleRect(g, rcClient, Color(255,255,255));

	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	pWinDC->Attach(memDC.GetSafeHdc());
	
	if (m_pBmpBg) {
		pWinDC->SetDIBits(m_pBmpBg, 0, 0);
	}
	
	CRect rc(0, 0, 0, 0);
	CWnd* pLogo = GetDlgItem(IDC_STATIC_LOGO);
	if (pLogo != NULL) {
		pLogo->GetWindowRect(&rc);
		ScreenToClient(&rc);
	}
	if (!rc.IsRectEmpty()) {
		if (m_pLogoBmp) {
			pWinDC->SetDIBits(m_pLogoBmp, rc.left, rc.top);
		}
	}

	

	
	
	{
		CRect rcArea;
		GetDlgItem(IDC_STATIC_VCODEAREA)->GetWindowRect(&rcArea);
		ScreenToClient(&rcArea);
		
		int r = 12;
		Gdiplus::RectF rcShadow;
		rcShadow.X = rcArea.left - 4;
		rcShadow.Y = rcArea.top - 4;
		rcShadow.Width = rcArea.Width() + 8;
		rcShadow.Height = rcArea.Height() + 8;
		Gdiplus::GraphicsPath pathShadow;
		pathShadow.AddArc((INT)rcShadow.X, (INT)rcShadow.Y, (INT)r, (INT)r, (REAL)180.f, (REAL)90.f);
		pathShadow.AddArc((INT)(rcShadow.X + rcShadow.Width - r - 1), (INT)(rcShadow.Y), r, r, 270, 90); 
		pathShadow.AddArc((INT)(rcShadow.X + rcShadow.Width - r - 1), (INT)(rcShadow.Y + rcShadow.Height - r - 1), r, r, 0, 90); 
		pathShadow.AddArc((INT)rcShadow.X, (INT)(rcShadow.Y + rcShadow.Height - r - 1), r, r, 90, 90); 
		pathShadow.CloseFigure(); 

		Gdiplus::Rect rcSh((REAL)rcShadow.X, (REAL)rcShadow.Y, (REAL)rcShadow.Width, (REAL)rcShadow.Height);
		Gdiplus::LinearGradientBrush brushShadow(rcSh, Color(60, 233, 212, 252), Color(255, 250, 248, 253),
			LinearGradientModeHorizontal
		);
		g.FillPath(&brushShadow, &pathShadow); 
		
		CSkinMgr::DrawRoundRect(g, rcArea, r, 1, Color(205, 251, 251, 251), TRUE, Color(205, 251, 251, 251));
	}

	
	{
		int nMargin = 16;
		int nBtnSize = 24;
		m_rcCloseBtn = CRect(rcClient.right - nMargin - nBtnSize, rcClient.top, rcClient.right - nMargin, rcClient.top + nBtnSize);

		int dy = 12;
		if (dy > 0) {
			m_rcCloseBtn.OffsetRect(0, dy);
		}

		
		CRect rcInner = m_rcCloseBtn;
		rcInner.DeflateRect(6, 6);
		Point pt1, pt2, pt3, pt4;
		pt1.X = rcInner.left; pt1.Y = rcInner.top;
		pt2.X = rcInner.right; pt2.Y = rcInner.bottom;
		pt3.X = rcInner.left; pt3.Y = rcInner.bottom;
		pt4.X = rcInner.right; pt4.Y = rcInner.top;

		Pen p2(m_bHoverCloseBtn ? Color(255, 88, 88, 88) : Color(255, 188, 188, 188), 2);
		g.DrawLine(&p2, pt1, pt2);
		g.DrawLine(&p2, pt3, pt4);
	}
	
	
	if (m_nLoginMode != LOGIN_MODE_WX) {
		
		CRect rcEdit;
		m_editAccount.GetWindowRect(&rcEdit);
		ScreenToClient(&rcEdit);
		rcEdit.InflateRect(2, 2);
		
		m_rcEmailEdt = rcEdit;
		Color clr = m_bInEmailEdt ? Color(255,148,64,255) : Color(255,217,217,217);
		CSkinMgr::DrawRoundRect(g, rcEdit, 6, 1,
			clr, TRUE, Color(255,255,255));

		CRect rc;
		GetDlgItem(IDC_STATIC_NEWACCOUT_TIP)->GetWindowRect(&rc);
		ScreenToClient(&rc);
		RectF rf; rf.X = rc.left; rf.Width = rc.Width(); rf.Y = rc.top; rf.Height = rc.Height();
		CString cs;
		GetDlgItemText(IDC_STATIC_NEWACCOUT_TIP, cs);
		float font_size = 12 * 0.75f;
		CSkinMgr::DrawText(g, cs, rf, FALSE, TRUE, FALSE,
			Color(255,61,61,61), pSkinMgr->m_csFontMain, font_size, FontStyleRegular);
		
	}
	
	
	UINT uStcs[] = { IDC_STATIC_TITLE, IDC_STATIC_LOGINTYPE_WX, IDC_STATIC_LOGINTYPE_MAIL };
	for (int i = 0; i < sizeof(uStcs) / sizeof(UINT); i++) {
		CRect rc;
		GetDlgItem(uStcs[i])->GetWindowRect(&rc);
		ScreenToClient(&rc);
		
		CString cs;
		GetDlgItemText(uStcs[i], cs);

		RectF rf; rf.X = rc.left; rf.Width = rc.Width(); rf.Y = rc.top; rf.Height = rc.Height();

		Color clr = Color(255,61,61,61);
		float font_size = 12 * 0.75f;
		BOOL bBold = FALSE;
		if (uStcs[i] == IDC_STATIC_TITLE) {
			clr = Color(255,36,36,36);
			bBold = TRUE;
			font_size = 20 * 0.75f;
		}
		else if (uStcs[i] == IDC_STATIC_LOGINTYPE_WX
			|| uStcs[i] == IDC_STATIC_LOGINTYPE_MAIL) {
			bBold = TRUE;
			font_size = 14 * 0.75f;
		}


		
		CSkinMgr::DrawText(g, cs, rf, TRUE, TRUE, FALSE,
			clr, pSkinMgr->m_csFontMain, font_size,
			bBold ? FontStyleBold : FontStyleRegular);

		if (uStcs[i] != IDC_STATIC_TITLE) {
			int w = 0, h = 0;
			CSkinMgr::MeasureText(g, cs, pSkinMgr->m_csFontMain, font_size, FontStyleRegular, w, h);
			int left = rc.left + (rc.Width()-w)/2;
			int right = left + w;
			int top = rc.bottom + 4;
			if (m_nLoginMode != LOGIN_MODE_WX && uStcs[i] == IDC_STATIC_LOGINTYPE_MAIL) {
				CSkinMgr::DrawLine(g, Color(255,0x43,0x5B,0xFD), 4, left, top, right, top);
			}
			else if (m_nLoginMode == LOGIN_MODE_WX && uStcs[i] == IDC_STATIC_LOGINTYPE_WX) {
				CSkinMgr::DrawLine(g, Color(255,0x43,0x5B,0xFD), 4, left, top, right, top);
			}
			
		}
	}
	UINT uStcs2[] = { IDC_STATIC_NOCORRECT_TIP, IDC_STATIC_ACCEPT_TIP1, IDC_STATIC_ACCEPT_TIP2 };
	for (int i = 0; i < sizeof(uStcs2) / sizeof(UINT); i++) {
		if (!m_bShowEmailFormatTip && uStcs2[i] == IDC_STATIC_NOCORRECT_TIP) {
			continue;
		}
		CRect rc;
		GetDlgItem(uStcs2[i])->GetWindowRect(&rc);
		ScreenToClient(&rc);
		CString cs;
		GetDlgItemText(uStcs2[i], cs);

		Color clr = Color(255,61,61,61);
		if (uStcs2[i] == IDC_STATIC_NOCORRECT_TIP) {
			clr = Color(255, 235, 0, 0);
		}
		float font_size = 12 * 0.75f;
		RectF rf; rf.X = rc.left; rf.Width = rc.Width(); rf.Y = rc.top; rf.Height = rc.Height();
		if (IDC_STATIC_ACCEPT_TIP2 != uStcs2[i]) {
			CSkinMgr::DrawText(g, cs, rf, uStcs2[i] == IDC_STATIC_ACCEPT_TIP1, TRUE, FALSE,
				clr, pSkinMgr->m_csFontMain, font_size,
				FontStyleRegular);
		}
		else {
			int w = 0, h = 0;
			CSkinMgr::MeasureText(g, cs, pSkinMgr->m_csFontMain, font_size, FontStyleRegular, w, h);
			if (w > rc.Width()) {
				int dx = (w - rc.Width()) / 2;
				rc.InflateRect(dx, 0);
			}
			Color clr2 = Color(255,0x43,0x5B,0xFD);
			CSkinMgr::DrawText(g, cs, rf, TRUE, TRUE, FALSE,
				clr2, pSkinMgr->m_csFontMain, font_size, FontStyleRegular);

			CString csSep = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_WXLOGIN_LICENSEANDAGREE);
			int nSep = cs.Find(csSep, 0);
			if (nSep > 0) {
				
				int wSep = 0; int hSep = 0;
				CSkinMgr::MeasureText(g, csSep, pSkinMgr->m_csFontMain, font_size, FontStyleRegular, wSep, hSep);
				CRect rcBg(rc.left + rc.Width() / 2 - wSep / 2, rc.top, rc.left + rc.Width() / 2 + wSep / 2, rc.bottom);
				CSkinMgr::FilleRect(g, rcBg, Color(255,255,255), TRUE);
				CSkinMgr::DrawText(g, csSep, rf, TRUE, TRUE, FALSE,
					clr, pSkinMgr->m_csFontMain, font_size, FontStyleRegular);
				
				m_rcAgreement = rc;
				m_rcAgreement.right = rc.left + rc.Width() / 2 - wSep/2;
				m_rcLicense = rc;
				m_rcLicense.left = rc.left + rc.Width() / 2 + wSep/2;
			}

		}
	}
	
	
	CRect rcImg;
	CWnd* pStatic = GetDlgItem(IDC_STATIC_CODEPIC);
	if (pStatic) {
		pStatic->GetWindowRect(rcImg);
		this->ScreenToClient(&rcImg);
	
	}
	
	


	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);

	pWinDC->Release();
	memBmp.DeleteObject();
	memDC.DeleteDC();
}

void CWXLoginDlg::OnTimer(UINT_PTR nIDEvent)
{
	CWnd::OnTimer(nIDEvent);

}
BOOL CWXLoginDlg::PreTranslateMessage(MSG* pMsg)
{
	if (pMsg->message == WM_LBUTTONDOWN
		&& pMsg->message != WM_LBUTTONUP) {
		CPoint pt;
		GetCursorPos(&pt);
		CPoint ptClient = pt;
		ScreenToClient(&ptClient);
		CRect rcTitleBar;
		GetClientRect(&rcTitleBar);
		rcTitleBar.bottom = rcTitleBar.top + 40;

		if (rcTitleBar.PtInRect(ptClient) && !m_rcCloseBtn.PtInRect(ptClient)) {
			PostMessage(WM_NCLBUTTONDOWN, HTCAPTION, MAKELPARAM(pt.x, pt.y));
		}

	}
	if (WM_SYSKEYDOWN == pMsg->message && pMsg->wParam == VK_MENU) {
		return TRUE;
	}

	if (m_nLoginMode != LOGIN_MODE_WX) {
		if (pMsg->message == WM_KEYDOWN) {
			if (pMsg->wParam == VK_RETURN) {
				OnBnClickedButtonNext();
				return TRUE;
			}

		}
	}
	

	return CDialogEx::PreTranslateMessage(pMsg);
}
LRESULT CWXLoginDlg::DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam)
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





IMPLEMENT_DYNAMIC(CAccountCNDlg, CDialogEx)

CAccountCNDlg::CAccountCNDlg(CWnd* pParent )
	: CDialogEx(IDD, pParent)
{
	m_bHilightLogout = FALSE;
	m_bHilightUpgrade = FALSE;

}

CAccountCNDlg::~CAccountCNDlg()
{
	
}

void CAccountCNDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BOOL CAccountCNDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	


	CString csIcon = L"";
	CImage img;
	img.Load(csIcon);

	
	UINT arrIDs[7] = { IDC_STATIC_USERLOGO, IDC_STATIC_JINSHAN, IDC_STATIC_VIP, 
		IDC_STATIC_EXPIREDATE, IDC_STATIC_XUFEI, IDC_STATIC_UPGRADEACCOUNT, IDC_STATIC_LOGOUT };
	CRect rcClient;
	this->GetClientRect(rcClient);
	int dx = img.GetWidth() - rcClient.Width();
	int dy = img.GetHeight() - rcClient.Height();
	if (dx != 0 || dy != 0) {
		CRect rcWind;
		GetWindowRect(&rcWind);
		rcWind.right += dx;
		rcWind.bottom += dy;
		MoveWindow(&rcWind);

		
		for (int i = 0; i < 7; i++) {
			CRect rcCtrl;
			GetDlgItem(arrIDs[i])->GetWindowRect(rcCtrl);
			ScreenToClient(rcCtrl);
			if (arrIDs[i] == IDC_STATIC_USERLOGO
				|| arrIDs[i] == IDC_STATIC_JINSHAN
				|| arrIDs[i] == IDC_STATIC_VIP
				|| arrIDs[i] == IDC_STATIC_EXPIREDATE
				|| arrIDs[i] == IDC_STATIC_XUFEI) {
				int x = dx;
				if (arrIDs[i] != IDC_STATIC_XUFEI) {
					x = 0;
				}
				rcCtrl.OffsetRect(x, dy / 3);
			}
			else {
				rcCtrl.OffsetRect(dx / 2, dy);
			}

			GetDlgItem(arrIDs[i])->MoveWindow(&rcCtrl);
			
		}
	}
	
	
	for (int i = 0; i < 7; i++) {
		GetDlgItem(arrIDs[i])->ShowWindow(SW_HIDE);
	}
	CRect rcLogout;
	GetDlgItem(IDC_STATIC_LOGOUT)->GetWindowRect(rcLogout);
	ScreenToClient(rcLogout);
	m_rcLogout = rcLogout;

	if (!m_rcAccountShow.IsRectEmpty()) {
		CRect rcThis;
		GetWindowRect(rcThis);
		int xOffset = (m_rcAccountShow.left + m_rcAccountShow.Width() / 2) - (rcThis.left + rcThis.Width() / 2);
		rcThis.OffsetRect(xOffset, 0);
		MoveWindow(rcThis);
	}
	
	return TRUE;  
				  
}

BEGIN_MESSAGE_MAP(CAccountCNDlg, CDialogEx)
	

ON_WM_PAINT()

ON_WM_LBUTTONUP()
ON_WM_MOUSEMOVE()
END_MESSAGE_MAP()



void CAccountCNDlg::OnLButtonUp(UINT nFlags, CPoint point)
{
	if (m_rcLogout.PtInRect(point)) {
		EndDialog(IDC_STATIC_LOGOUT);
		theApp.Logout();
		
		if (!theApp.HasLicense()) {
			CMainFrame* pFrm = (CMainFrame*)AfxGetMainWnd();
			CString csLogin = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_TITESYSBAR_ACCOUNT);
			pFrm->UpdateAccountBtn(csLogin);
			MessageBox(L"成功退出登录");
		}
	}
	else {
		CRect rcCtrl;
		GetDlgItem(IDC_STATIC_XUFEI)->GetWindowRect(rcCtrl);
		ScreenToClient(rcCtrl);
		if (rcCtrl.PtInRect(point)) {
			EndDialog(IDC_STATIC_XUFEI);
			CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();

			theApp.DoBuyNowCN();

		}
		else {
			GetDlgItem(IDC_STATIC_UPGRADEACCOUNT)->GetWindowRect(rcCtrl);
			ScreenToClient(rcCtrl);
			if (rcCtrl.PtInRect(point)) {
				EndDialog(IDC_STATIC_UPGRADEACCOUNT);

				CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();
				theApp.DoBuyNowCN();
			}
		}
	}
	CDialogEx::OnLButtonUp(nFlags, point);
}

void CAccountCNDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	CDialogEx::OnMouseMove(nFlags, point);
	if (m_rcLogout.PtInRect(point)) {
		if (!m_bHilightLogout) {
			m_bHilightLogout = TRUE;
			InvalidateRect(m_rcLogout);
		}
		
	}
	else {
		if (m_bHilightLogout) {
			m_bHilightLogout = FALSE;
			InvalidateRect(m_rcLogout);
		}
		CRect rcCtrl;
		GetDlgItem(IDC_STATIC_UPGRADEACCOUNT)->GetWindowRect(rcCtrl);
		ScreenToClient(rcCtrl);
		if (rcCtrl.PtInRect(point)) {
			if (!m_bHilightUpgrade) {
				m_bHilightUpgrade = TRUE;
				rcCtrl.InflateRect(18, 10);
				InvalidateRect(rcCtrl);
			}
			
		}
		else {
			if (m_bHilightUpgrade) {
				m_bHilightUpgrade = FALSE;
				rcCtrl.InflateRect(18, 10);
				InvalidateRect(rcCtrl);
			}
		}
	}

	
}
void CAccountCNDlg::OnBnClickedRefresh()
{
	
	
}

LRESULT CAccountCNDlg::OnMsgQueryLoginFinish(WPARAM wParam, LPARAM lParam)
{
	this->EndDialog(IDCANCEL);
	return 0L;
}


static void _FillBtnBK(Gdiplus::Graphics&  g, const CRect& rc, COLORREF clrFill) {
	Rect rect(rc.left, rc.top, rc.Width(), rc.Height());
	int cRadius = 5;  

	
	GraphicsPath myPath;
	CRect rcBound = rc;
	
	Pen pen(Color(255, 128, 128, 128), 1.f);
	GraphicsPath path;
	path.AddArc(rcBound.left - rcBound.Height() / 4, rcBound.top, rcBound.Height(), rcBound.Height(), 90, 180);
	path.AddLine(rcBound.left + rcBound.Height() / 4, rcBound.top, rcBound.right, rcBound.top);
	path.AddArc(rcBound.right - rcBound.Height() / 2, rcBound.top, rcBound.Height(), rcBound.Height(), 270, 180);
	path.AddLine(rcBound.right, rcBound.bottom, rcBound.left + rcBound.Height() / 4, rcBound.bottom);
	Color clr;
	clr.SetFromCOLORREF(clrFill);
	SolidBrush brush(clr);
	g.FillPath(&brush, &path);
}
static void _DrawRoundRect(Gdiplus::Graphics&  g, const CRect& rc, Color clrBorder)
{
	Rect rect(rc.left, rc.top, rc.Width(), rc.Height());
	int cRadius = 5;  

	
	GraphicsPath myPath;
	CRect rcBound = rc;
	

	Pen pen(clrBorder, 1.f);
	GraphicsPath path;
	path.AddArc(rcBound.left - rcBound.Height() / 4, rcBound.top, rcBound.Height(), rcBound.Height(), 90, 180);
	g.DrawPath(&pen, &path);
	GraphicsPath path_top;
	path_top.AddLine(rcBound.left + rcBound.Height() / 4, rcBound.top, rcBound.right, rcBound.top);
	g.DrawPath(&pen, &path_top);
	GraphicsPath path_right;
	path_right.AddArc(rcBound.right - rcBound.Height() / 2, rcBound.top, rcBound.Height(), rcBound.Height(), 270, 180);
	g.DrawPath(&pen, &path_right);

	GraphicsPath path_bottom;
	path_bottom.AddLine(rcBound.right, rcBound.bottom, rcBound.left + rcBound.Height() / 4, rcBound.bottom);
	g.DrawPath(&pen, &path_bottom);
}
void CAccountCNDlg::OnPaint()
{
	CPaintDC dc(this);
	CRect rcClient;
	this->GetClientRect(rcClient);
	dc.SetBkMode(TRANSPARENT);
	dc.FillSolidRect(rcClient, RGB(255, 255, 255));
	CString csIcon = L"";
	CImage img;
	img.Load(csIcon);

	CRect rcImg = rcClient;
	img.Draw(dc.GetSafeHdc(), rcImg);

	
	
	
	CRect rcIcon;
	GetDlgItem(IDC_STATIC_USERLOGO)->GetWindowRect(rcIcon);
	ScreenToClient(&rcIcon);
	CString csUserIcon = L"";
	csUserIcon += L"UserIcon.png";
	CImage imgIcon;
	imgIcon.Load(csUserIcon);
	imgIcon.Draw(dc.GetSafeHdc(), rcIcon);

	CFont fontTitle;
	NONCLIENTMETRICS ncm;
	memset(&ncm, 0, sizeof(NONCLIENTMETRICS));
#if(WINVER >= 0x0600)
	ncm.cbSize = sizeof(NONCLIENTMETRICS) - sizeof(ncm.iPaddedBorderWidth);
#else
	ncm.cbSize = sizeof(NONCLIENTMETRICS);
#endif 
	VERIFY(SystemParametersInfo(SPI_GETNONCLIENTMETRICS, sizeof(NONCLIENTMETRICS), &ncm, 0));
	float xScale = 1.f; float yScale = 1.f;
	
	
	
	ncm.lfCaptionFont.lfHeight = 32;
	CString csFamily = L"微软雅黑";
	memset(ncm.lfCaptionFont.lfFaceName, 0, sizeof(ncm.lfCaptionFont.lfFaceName));
	memcpy(ncm.lfCaptionFont.lfFaceName, (void*)(LPCWSTR)csFamily, csFamily.GetLength() * sizeof(wchar_t));
	ncm.lfCaptionFont.lfWeight = FW_BOLD;

	fontTitle.CreateFontIndirect(&ncm.lfCaptionFont);
	CFont* pOldFont = dc.SelectObject(&fontTitle);

	dc.SetTextColor(RGB(255, 255, 255));

	
	CRect rcAmd;
	GetDlgItem(IDC_STATIC_JINSHAN)->GetWindowRect(rcAmd);
	ScreenToClient(&rcAmd);
	CString csAmd = L"金闪PDF";
	CRect rcCalc;
	dc.DrawText(csAmd, rcCalc, DT_CALCRECT);
	dc.DrawText(csAmd, rcAmd, DT_VCENTER | DT_SINGLELINE);
	int left = rcAmd.left + rcCalc.Width() + 2;

	
	CRect rcVip;
	GetDlgItem(IDC_STATIC_VIP)->GetWindowRect(rcVip);
	ScreenToClient(&rcVip);
	int nW = rcVip.Width();
	rcVip.left = left;
	rcVip.right = rcVip.left+nW;

	if (theApp.HasLicense()) {
		CString csVip = L"";
		csVip += L"\\loginCN\\vip.png";
		CImage imgVip;
		imgVip.Load(csVip);
		imgVip.Draw(dc.GetSafeHdc(), rcVip);
	}
	
	


	Gdiplus::Graphics g(dc.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	CRect rcSubcript;
	GetDlgItem(IDC_STATIC_XUFEI)->GetWindowRect(rcSubcript);
	ScreenToClient(&rcSubcript);
	_FillBtnBK(g, rcSubcript, RGB(255, 255, 255));
	

	CString csSub = L"";
	csSub += L"\\loginCN\\subscript.png";
	CImage imgSub;
	imgSub.Load(csSub);
	CRect rcSubIcon = rcSubcript;
	rcSubIcon.right = rcSubcript.left + rcSubcript.Width() / 3;
	imgSub.Draw(dc.GetSafeHdc(), rcSubIcon);
	CString csSubTitle = L"续费";
	dc.SetTextColor(RGB(255, 154, 2));
	dc.DrawText(csSubTitle, rcSubcript, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
	dc.SelectObject(pOldFont);

	dc.SetTextColor(RGB(255, 255, 255));
	
	CString csDate = L"试用用户";
	if (theApp.HasLicense()) {
		csDate = L"到期日期：";
		CString csExpired = theApp.GetExpiredDate();
		if (0 == theApp.GetLicenseType() || 0 == csExpired.CompareNoCase(L"1970-01-01")) {
			csExpired = L"终身用户";
		}
		csDate += csExpired;
	}
	CRect rcDate;
	GetDlgItem(IDC_STATIC_EXPIREDATE)->GetWindowRect(rcDate);
	ScreenToClient(&rcDate);
	
	
	ncm.lfCaptionFont.lfHeight = 24;
	ncm.lfCaptionFont.lfWeight = FW_NORMAL;
	CFont fontDate;
	fontDate.CreateFontIndirect(&ncm.lfCaptionFont);
	pOldFont = dc.SelectObject(&fontDate);
	dc.DrawText(csDate, rcDate, DT_VCENTER | DT_SINGLELINE);
	dc.SelectObject(pOldFont);
	fontDate.DeleteObject();
	

	
	CRect rcUpgrade;
	GetDlgItem(IDC_STATIC_UPGRADEACCOUNT)->GetWindowRect(rcUpgrade);
	ScreenToClient(&rcUpgrade);
	_FillBtnBK(g, rcUpgrade, m_bHilightUpgrade ? RGB(233, 150, 243) : RGB(33, 150, 243));
	pOldFont = dc.SelectObject(&fontTitle);
	CString csUpgrade = L"升级账户";
	dc.DrawText(csUpgrade, rcUpgrade, DT_CENTER | DT_VCENTER | DT_SINGLELINE);

	
	CFont fontLogout;
	ncm.lfCaptionFont.lfHeight = 24;
	ncm.lfCaptionFont.lfWeight = FW_BOLD;
	fontLogout.CreateFontIndirect(&ncm.lfCaptionFont);
	pOldFont = dc.SelectObject(&fontLogout);
	dc.SetTextColor(m_bHilightLogout ? RGB(214, 180, 246) : RGB(114, 180, 246));
	CString csLogout = L"退出登录";
	dc.DrawText(csLogout, m_rcLogout, DT_CENTER | DT_VCENTER | DT_SINGLELINE);

	dc.SelectObject(pOldFont);
	fontTitle.DeleteObject();
	
	fontLogout.DeleteObject();

}





CAmdEdt_ColorStatic::CAmdEdt_ColorStatic()
{
	m_uStatus = 0;
	m_clrBgNormal = RGB(255, 255, 255);
	m_clrBgOver = RGB(255, 255, 255);
	m_clrTextNormal = RGB(255, 255, 255);
	m_clrTextOver = RGB(255, 255, 255);
	m_clrBgDisable = 0;
	m_clrTextDisable = 0;
	m_nTextAlign = DT_CENTER;
	m_bUnderLine = FALSE;
	m_pTextFont = NULL;
	m_pIcon = NULL;
	m_bUseBgBmp = FALSE;
	m_arrBgBmp[0] = NULL;
	m_arrBgBmp[1] = NULL;
	m_arrBgBmp[2] = NULL;
	m_arrBgBmp[3] = NULL;
}
CAmdEdt_ColorStatic::~CAmdEdt_ColorStatic()
{

}
BEGIN_MESSAGE_MAP(CAmdEdt_ColorStatic, CButton)
	ON_WM_PAINT()
	ON_WM_MOUSEMOVE()
	ON_MESSAGE(WM_MOUSELEAVE, OnMouseLeave)
	ON_MESSAGE(WM_MOUSEHOVER, OnMouseHover)
END_MESSAGE_MAP()
void CAmdEdt_ColorStatic :: OnPaint()
{
	CPaintDC dc(this);
	CDC *pDC = &dc;
	int nSaveDC = pDC->SaveDC();

	CRect rect;
	this->GetClientRect(rect);

	BOOL bEnable = IsWindowEnabled();
	


	BOOL bOver = FALSE;
	CBrush* pOldBrush, bkbs;
	if (bEnable)
	{
		if (m_uStatus & CBS_OVER) {
			bkbs.CreateSolidBrush(m_clrBgOver);
			bOver = TRUE;
		}
		else
		{
			bkbs.CreateSolidBrush(m_clrBgNormal);
		}
	}
	else {
		bkbs.CreateSolidBrush(m_clrBgDisable);
	}
	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	pWinDC->Attach(pDC->GetSafeHdc());
	if (m_bUseBgBmp) {
		IPDF_DIBitmap* pBmp = m_arrBgBmp[0];
		if (!bEnable) {
			pBmp = m_arrBgBmp[3];
		}
		else if (bOver) {
			pBmp = m_arrBgBmp[1];
		}
		if (pBmp) {
			pWinDC->SetDIBits(pBmp, 0, 0);
		}
	}
	else {
		pOldBrush = pDC->SelectObject(&bkbs);
		pDC->FillRect(&rect, &bkbs);
		bkbs.DeleteObject();
		pDC->SelectObject(pOldBrush);
	}
	
	int left = rect.left;
	if (m_pIcon) {
		left += 12;
		int top = rect.top + (rect.Height() - m_pIcon->GetHeight()) / 2;
		
		pWinDC->SetDIBits(m_pIcon, left, top);
		

		left += m_pIcon->GetWidth();
		left += 12;
	}
	
	CString strContent;
	GetWindowText(strContent);
	UINT uFormat = 0;
	uFormat |= DT_SINGLELINE;


	uFormat |= m_nTextAlign;

	CFont* pFont = this->GetFont();
	if (m_pTextFont) {
		pFont = m_pTextFont;
	}
	CFont fNew;
	LOGFONT lf = { 0 };
	pFont->GetLogFont(&lf);
	
	fNew.CreateFontIndirect(&lf);

	
	
	rect.left = left;
	pDC->SelectObject(&fNew);
	pDC->SetBkMode(TRANSPARENT);
	pDC->SetTextColor(bEnable ? bOver ? m_clrTextOver : m_clrTextNormal : m_clrTextDisable);
	pDC->DrawText(strContent, rect, uFormat | DT_WORDBREAK);

	pDC->SetTextColor(m_clrTextNormal);
	CRect rcAll;
	pDC->DrawText(strContent, rcAll, DT_CALCRECT);
	if (!m_csSep.IsEmpty()) {
		
		
		int nPos = strContent.Find(m_csSep);
		if (nPos > 0) {
			CString csLeft = strContent.Left(nPos);
			CRect rcLeft;
			pDC->DrawText(csLeft, rcLeft, DT_CALCRECT);
			CRect rc;
			pDC->DrawText(m_csSep, rc, DT_CALCRECT);
			int left = rect.left + (rect.Width() - rcAll.Width()) / 2 + rcLeft.Width();
			CRect rcSep = rect;
			rcSep.left = left;
			rcSep.right = left + rc.Width();
			pDC->DrawText(m_csSep, rcSep, uFormat);
			m_rcLeftCon = rect;
			m_rcLeftCon.left = left-rcLeft.Width();
			m_rcLeftCon.right = left;
			m_rcRightCon = rect;
			m_rcRightCon.left = left + rcSep.Width();
		}
		
	}
	
	if (m_bUnderLine) {
		int nW = rcAll.Width();
		int left = rect.left;
		int right = rect.right;
		if (m_nTextAlign == DT_RIGHT) {
			left = right - nW-4;
		}
		int bottom = rect.top + rcAll.Height() + 1;
		CPen pen;
		pen.CreatePen(PS_SOLID, 1, bOver ? m_clrTextOver : m_clrTextNormal);
		CPen* pOldPen = pDC->SelectObject(&pen);
		pDC->MoveTo(left, bottom);
		pDC->LineTo(right, bottom);
		pDC->SelectObject(pOldPen);
		pen.DeleteObject();
	}
	pWinDC->Release();
	pDC->SelectObject(pFont);
	fNew.DeleteObject();
	pDC->RestoreDC(nSaveDC);
}







BOOL CAmdEdt_ColorStatic::PreTranslateMessage(MSG* pMsg)
{
	return CStatic::PreTranslateMessage(pMsg);
}
void CAmdEdt_ColorStatic::PreSubclassWindow()
{
	CStatic::PreSubclassWindow();
	ModifyStyle(0, BS_OWNERDRAW);
}
void CAmdEdt_ColorStatic::OnMouseMove(UINT nFlags, CPoint point)
{
	if (0 == (CBS_TRACKING & m_uStatus))
	{
		TRACKMOUSEEVENT tme;
		tme.cbSize = sizeof(tme);
		tme.hwndTrack = m_hWnd;
		tme.dwFlags = TME_LEAVE | TME_HOVER;
		tme.dwHoverTime = 1;
		if (_TrackMouseEvent(&tme))
		{
			m_uStatus |= CBS_TRACKING;
		}
		else
		{
			m_uStatus &= (~CBS_TRACKING);
		}
	}



	
}
LRESULT CAmdEdt_ColorStatic::OnMouseLeave(WPARAM wParam, LPARAM lParam)
{
	m_uStatus &= (~CBS_OVER);
	m_uStatus &= (~CBS_TRACKING);
	InvalidateRect(NULL, FALSE);
	return 0;
}
LRESULT CAmdEdt_ColorStatic::OnMouseHover(WPARAM wParam, LPARAM lParam)
{
	m_uStatus |= CBS_OVER;
	InvalidateRect(NULL);
	return 0;
}
void CAmdEdt_ColorStatic::SetBgBmp(const CString& csBg)
{
	m_bUseBgBmp = TRUE;
	CRect rcItem;
	GetClientRect(&rcItem);
	int w = rcItem.Width();
	int h = rcItem.Height();
	IPDF_Document* pDoc = PDSDK_NewDocument();
	int n = pDoc->Open(csBg);
	if (n != 0) {
		PDSDK_ReleaseDocument(pDoc);
		return;
	}
	int nPages = pDoc->GetPageCount();
	if (nPages > 4) {
		nPages = 4;
	}
	for (int i = 0; i < nPages; i++) {
		IPDF_Page* pPage = pDoc->GetPage(i);
		pPage->ParseContent();


		IPDF_Matrix* pCTM = PDSDK_NewMatrix();
		pPage->GetDisplayMatrix(pCTM, 0, 0, w, h, 0);
		IPDF_DIBitmap* pBmp = PDSDK_NewDIBitmap(DIB_ARGB, w, h);
		pBmp->Clear(COLOR_ARGB_MAKE(0, 255, 255, 255));
		IPDF_RenderContext* pRender = PDSDK_NewRenderContext();
		pRender->Create(pPage, pCTM);
		RENDER_OPTION opt;
		opt.m_BackColor = COLOR_ARGB_MAKE(0, 255, 255, 255);
		opt.m_ForeColor = COLOR_ARGB_MAKE(0, 0, 0, 0);
		opt.m_ColorMode = PDSDK_RENDER_COLOR_NORMAL;
		opt.m_Flags = PDSDK_RENDER_CLEARTYPE;
		pRender->Render(pBmp, pCTM, &opt);
		m_arrBgBmp[i] = pBmp;
		pCTM->Release();
		pRender->Release();
		pPage->Release();

	}
	pDoc->Close();
	PDSDK_ReleaseDocument(pDoc);
	
}






