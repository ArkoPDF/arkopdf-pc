#include "pch.h"
#include "../AmindPDF.h"
#include "AmdEdt_Updater.h"
#include "../Amd_Language.h"
#include "../MainFrm.h"
#include "../ui_style.h"
#include <vector>
#include <string>
#include "../SkinMgr/SkinMgr.h"

using namespace std;

static CString _GetUpdateIniUrl()
{
	wchar_t szBuf[1024] = { 0 };
	const DWORD n = ::GetEnvironmentVariableW(L"ARKOPDF_UPDATE_INI_URL", szBuf, 1024);
	if (n == 0 || n >= 1024) {
		return CString();
	}
	return CString(szBuf);
}


 
BYTE   CHttpDownloader::m_Buffer[1024];



static BOOL CreateUpdaterPath(wchar_t* SearchPath)
{
	wchar_t MySearchPath[MAX_PATH];
	if (SearchPath[0] != 0){
		wcscpy_s(MySearchPath, MAX_PATH, SearchPath);
	}
	else{
		return 0;
	}

	int len = wcslen(MySearchPath);
	if (MySearchPath[len - 1] == L'\\'){
		wcscat_s(MySearchPath, L"*.*");
	}
	else{
		wcscat_s(MySearchPath, L"\\*.*");
	}

	WIN32_FIND_DATA m_W32FD;
	HANDLE HandFind = FindFirstFile(MySearchPath, &m_W32FD);
	if (HandFind == INVALID_HANDLE_VALUE)
	{
		if (CreateDirectory(SearchPath, NULL) == 0)
		{
			wchar_t path[MAX_PATH];
			for (int i = len - 2; i >= 0; i--)
			{
				if (SearchPath[i] == L'\\')
				{
					wcsncpy_s(path, SearchPath, i + 1);
					path[i] = L'\0';
					break;
				}
			}
			CreateUpdaterPath(path);
			CreateDirectory(SearchPath, NULL);
		}
		SetFileAttributes(SearchPath, FILE_ATTRIBUTE_NORMAL);
		FindClose(HandFind);
		return TRUE;
	}
	FindClose(HandFind);
	return TRUE;
}

static CString _ProcessGetPrivateProfileString(LPCTSTR lpAppName,
	LPCTSTR lpKeyName,
	LPCTSTR lpDefault,
	LPCTSTR lpFileName)
{
	CString str;
	GetPrivateProfileString(lpAppName, lpKeyName, L"", str.GetBuffer(MAX_PATH), MAX_PATH, lpFileName);
	str.ReleaseBuffer();
	return str;
}

static vector<wstring> split_wstring(wstring &szInput, wstring &szToken)
{
	vector<wstring> result;
	int pos = 0;
	int begin = 0;
	const int size = szToken.size();
	while (true)
	{
		pos = szInput.find(szToken, begin);
		if (pos == wstring::npos)
		{
			result.push_back(szInput.substr(begin));
			break;
		}
		result.push_back(szInput.substr(begin, pos - begin));
		begin = pos + size;
	}
	return result;
}



static int _CompareVersion(std::wstring wszLoc, std::wstring wszSvr)
{
	
	std::vector<std::wstring> locVerFields = split_wstring(wszLoc, std::wstring(L"."));
	std::vector<std::wstring> srvVerFields = split_wstring(wszSvr, std::wstring(L"."));

	int loc_size = locVerFields.size();
	int srv_size = srvVerFields.size();
	if (loc_size != srv_size){
		return 2;
	}

	int retval = 0;
	for (int i = 0; i < locVerFields.size(); i++){
		int istrcmp = 0;
		istrcmp = locVerFields[i].compare(srvVerFields[i]);
		if (istrcmp == 0){
			if (i == locVerFields.size() - 1)
			{
				retval = 0;
				break;
				
			}
		}
		else if (istrcmp == 1){
			retval = 1;
			break;
			
		}
		else if (istrcmp < 0)
		{
			retval = -1;
			break;
			
		}
	}
	return retval;
}
BOOL CheckNewVersion(CString& csUrl, CString& csMD5, 
	CString& csUpVer, CString& csSize,
	CString& csDesc_def, CString& csDesc_CurLan)
{
	CString csLocalAppPath = L""; 
	LPITEMIDLIST pidlBeginAt;
	int nBeginAt;
	nBeginAt = CSIDL_APPDATA;
	SHGetSpecialFolderLocation(NULL, nBeginAt, &pidlBeginAt);
	SHGetPathFromIDList(pidlBeginAt, csLocalAppPath.GetBuffer(MAX_PATH));
	csLocalAppPath.ReleaseBuffer();

	CString strTempPath = csLocalAppPath + L"\\ArkoPDF\\Updater\\";
	if (!CreateUpdaterPath((wchar_t*)(LPCWSTR)strTempPath)) {
		return FALSE;
	}
	CString csIniUrl = _GetUpdateIniUrl();
	if (csIniUrl.IsEmpty()) {
		return FALSE;
	}
	CString csIni = strTempPath + L"setup.ini";
	CHttpDownloader downloader;
	if (downloader.StartDownload(csIniUrl, csIni) < 0) {
		return FALSE;
	}

	if (_waccess(csIni, 0) != -1){
		 csUrl = _ProcessGetPrivateProfileString(L"SetupInfo", L"fileurl", L"", csIni);
		 csMD5 = _ProcessGetPrivateProfileString(L"SetupInfo", L"md5", L"", csIni);
		 csUpVer = _ProcessGetPrivateProfileString(L"SetupInfo", L"Version", L"", csIni);
		 csSize = _ProcessGetPrivateProfileString(L"SetupInfo", L"size", L"", csIni);

		 
		 csDesc_def = _ProcessGetPrivateProfileString(L"Setup_desc", L"0", L"", csIni);
		 int nLan = CAmdEdt_LanguageMgr::GetCurrrentLanguage();
		 CString csLan;
		 csLan.Format(L"%d", nLan);

		 csDesc_CurLan = _ProcessGetPrivateProfileString(L"Setup_desc", csLan, L"", csIni);
		DeleteFile(csIni);

		CString csCurVer = theApp.GetAppVersion(TRUE);
		std::wstring csVersion1 = csCurVer;
		std::wstring csVersion2 = csUpVer;
		int n = _CompareVersion(csVersion1, csVersion2);
		if (n >= 0 && n != 2) {
			csUrl = L"";
			csMD5 = L"";
			csUpVer = L"";
			csSize = L"";
			return FALSE;  
		}

		return TRUE;

	}
	return FALSE;
}





IMPLEMENT_DYNAMIC(CUpdatePromptDlg, CDialogEx)


CUpdatePromptDlg::CUpdatePromptDlg(CWnd* pParent )
	: CDialogEx(CUpdatePromptDlg::IDD, pParent)
{


	m_hBgBrush = NULL;
	m_bHoverCloseBtn = FALSE;
	m_bClickCloseBtn = FALSE;
	
	m_hBgBrush = NULL;
	m_pBmpBanner = NULL;
	m_pBmpCarton = NULL;
}

CUpdatePromptDlg::~CUpdatePromptDlg()
{

}

void CUpdatePromptDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDOK, m_btnOK);
	DDX_Control(pDX, IDCANCEL, m_btnCancel);
	
	
		
}

BEGIN_MESSAGE_MAP(CUpdatePromptDlg, CDialogEx)
	ON_WM_CTLCOLOR()
	ON_WM_PAINT()
	ON_WM_DESTROY()
	ON_WM_LBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONUP()
	ON_WM_ERASEBKGND()
END_MESSAGE_MAP()

HBRUSH CUpdatePromptDlg::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
{
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CRect rcClient;
	pWnd->GetClientRect(rcClient);
	if (nCtlColor == CTLCOLOR_STATIC) {
		pDC->FillSolidRect(rcClient, pSkinMgr->m_clrDlgBg.ToCOLORREF());
	}
	else if (nCtlColor == CTLCOLOR_EDIT) {
		pDC->SetTextColor(pSkinMgr->m_clrText91.ToCOLORREF());
		return CSkinMgr::Get()->ApplyDlgField(pDC, pWnd->IsWindowEnabled());

	}
	if (NULL == m_hBgBrush) {
		m_hBgBrush = ::CreateSolidBrush(pSkinMgr->m_clrDlgBg.ToCOLORREF());
	}
	return m_hBgBrush;
}
void CUpdatePromptDlg::OnPaint()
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
	CSkinMgr::FilleRect(g, rcClient, pSkinMgr->m_clrDlgBg);

	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	pWinDC->Attach(memDC.GetSafeHdc());
	
	
	if (m_pBmpBanner) {
		pWinDC->SetDIBits(m_pBmpBanner, 0, 0);
	}
	
	if (m_pBmpCarton) {
		CRect rcCarton;
		GetDlgItem(IDC_STATIC_CARTON)->GetWindowRect(&rcCarton);
		ScreenToClient(&rcCarton);
		pWinDC->SetDIBits(m_pBmpCarton, rcCarton.left, rcCarton.top);
	}

	
	{
		int nMargin = 20;
		int nBtnSize = 32;
		m_rcCloseBtn = CRect(rcClient.right - nMargin - nBtnSize, rcClient.top, rcClient.right - nMargin, rcClient.top + nBtnSize);

		int dy = 12;
		if (dy > 0) {
			m_rcCloseBtn.OffsetRect(0, dy);
		}
	
		
		CRect rcInner = m_rcCloseBtn;
		rcInner.DeflateRect(8, 8);
		Point pt1, pt2, pt3, pt4;
		pt1.X = rcInner.left; pt1.Y = rcInner.top;
		pt2.X = rcInner.right; pt2.Y = rcInner.bottom;
		pt3.X = rcInner.left; pt3.Y = rcInner.bottom;
		pt4.X = rcInner.right; pt4.Y = rcInner.top;

		Pen p2(m_bHoverCloseBtn ? Color(255, 88, 88, 88) : Color(255, 188, 188, 188), 2);
		g.DrawLine(&p2, pt1, pt2);
		g.DrawLine(&p2, pt3, pt4);
	}
	
	
	UINT uStcs[] = { IDC_STATIC_FEATURES, IDC_STATIC_BANNER };
	for (int i = 0; i < sizeof(uStcs) / sizeof(UINT); i++) {
		BOOL bBold = uStcs[i] == IDC_STATIC_BANNER;
		CRect rc;
		GetDlgItem(uStcs[i])->GetWindowRect(&rc);
		ScreenToClient(&rc);
		CString cs;
		GetDlgItemText(uStcs[i], cs);
	
		RectF rf; rf.X = rc.left; rf.Width = rc.Width(); rf.Y = rc.top; rf.Height = rc.Height();
		CSkinMgr::DrawText(g, cs, rf, FALSE, TRUE, TRUE,
			pSkinMgr->m_clrText91, pSkinMgr->m_csFontMain, (bBold ? 16 :14)* 0.75f, FontStyleBold);

	}

	
	
	{
		CRect rcArea;
		GetDlgItem(IDC_STATIC_AREA)->GetWindowRect(&rcArea);
		ScreenToClient(&rcArea);
		int y = rcArea.top;
	
		wchar_t u = 0x2022; 
		CString csDot;
		csDot += u;
		int wDot = 0, hDot = 0;
		CSkinMgr::MeasureText2(g, csDot, pSkinMgr->m_csFontMain,
			14 * 0.75f, FontStyleRegular, rcArea.Width(), wDot, hDot);
		
		int nItems = m_arrDesc.GetSize();
		for (int i = 0; i < nItems; i++) {
		
		

			CString cs;
			cs += m_arrDesc.GetAt(i);

			
			RectF rf;
			rf.X = rcArea.left; rf.Width = rcArea.Width(); rf.Y = y; rf.Height = hDot;
			CSkinMgr::DrawText(g, csDot, rf, FALSE, FALSE, FALSE,
				pSkinMgr->m_clrText91, pSkinMgr->m_csFontMain,
				14 * 0.75f, FontStyleRegular, FALSE, TRUE);
			
			int w = 0, h = 0;
			CSkinMgr::MeasureText2(g, cs, pSkinMgr->m_csFontMain,
				14 * 0.75f, FontStyleRegular, rcArea.Width(), w, h);
			CRect rcItem(rcArea.left+wDot+4, y, rcArea.right, y + h);
			
			
			rf.X = rcItem.left; rf.Width = rcItem.Width(); rf.Y = rcItem.top; rf.Height = rcItem.Height();
			CSkinMgr::DrawText(g, cs, rf, FALSE, FALSE, FALSE, 
				pSkinMgr->m_clrText91, pSkinMgr->m_csFontMain,
				14 * 0.75f, FontStyleRegular, FALSE, TRUE);
			y = rcItem.bottom + 8;
		}
	}



	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);

	pWinDC->Release();
	memBmp.DeleteObject();
	memDC.DeleteDC();
}

BOOL CUpdatePromptDlg::OnInitDialog()
{
	theApp.EnableWindowRoundedCorners(GetSafeHwnd(), DWMWCP_ROUND_A);

	CDialogEx::OnInitDialog();
	
	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));
	GetDlgItem(IDC_STATIC_AREA)->ShowWindow(SW_HIDE);
	
	if (!m_csNewDesc.IsEmpty()) {
		
		int nStart = 0;
		int nPos = m_csNewDesc.Find(L'|', 0);
		while (nPos > 0) {
			CString cs = m_csNewDesc.Mid(nStart, nPos - nStart);
			m_arrDesc.Add(cs);
			if (nPos > 0) {
				nStart = nPos + 1;
				nPos = m_csNewDesc.Find(L'|', nStart);
			}
			
		}
		
		CString csSeg;
		if (nStart == 0 && nPos == -1) {
			csSeg = m_csNewDesc;
		}
		else {
			csSeg = m_csNewDesc.Right(m_csNewDesc.GetLength() - nStart);
		}
		m_arrDesc.Add(csSeg);
	}



	if (!m_csVersion.IsEmpty()) {
		CString csBanner;
		GetDlgItemText(IDC_STATIC_BANNER, csBanner);
		CString cs;
		cs.Format(csBanner, m_csVersion);
		SetDlgItemText(IDC_STATIC_BANNER, cs);
	}
	
	CSkinMgr::SetDlgOkCancelBtnsColor(&m_btnOK, &m_btnCancel);
	CRect rcBanner;
	GetDlgItem(IDC_STATIC_FEATURES)->GetWindowRect(&rcBanner);
	ScreenToClient(&rcBanner);
	CRect rcClient;
	GetClientRect(&rcClient);
	rcBanner.left = rcClient.left; rcBanner.top = rcClient.top;
	rcBanner.right = rcClient.right; rcBanner.bottom = rcBanner.bottom;

	m_pBmpBanner = CSkinMgr::LoadPDFPage(IDR_PDF_UPDATE_DLG_ICONS, 0, rcBanner.Width(), rcBanner.Height());
	CRect rcCarton;
	GetDlgItem(IDC_STATIC_CARTON)->GetWindowRect(&rcCarton);
	ScreenToClient(&rcCarton);
	m_pBmpCarton = CSkinMgr::LoadPDFPage(IDR_PDF_UPDATE_DLG_ICONS, 1, rcCarton.Width(), rcCarton.Height());


	GetDlgItem(IDC_STATIC_CARTON)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_STATIC_FEATURES)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_STATIC_BANNER)->ShowWindow(SW_HIDE);
	
	return TRUE;
}
void CUpdatePromptDlg::OnDestroy()
{
	CDialogEx::OnDestroy();
	
	::DeleteObject(m_hBgBrush);

	if (m_pBmpBanner) {
		m_pBmpBanner->Release();
		m_pBmpBanner = NULL;
	}
	if (m_pBmpCarton) {
		m_pBmpCarton->Release();
		m_pBmpCarton = NULL;
	}
}

void CUpdatePromptDlg::OnStnClickedStaticSkip() 
{
	CDialogEx::OnCancel();
}
void CUpdatePromptDlg::OnOK()
{
	CDialogEx::OnOK();
}
void CUpdatePromptDlg::OnCancel()
{
	CDialogEx::OnCancel();
}


void CUpdatePromptDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
	m_bClickCloseBtn = m_rcCloseBtn.PtInRect(point);
	CDialogEx::OnLButtonDown(nFlags, point);
}
void CUpdatePromptDlg::OnLButtonUp(UINT nFlags, CPoint point)
{
	CDialogEx::OnLButtonUp(nFlags, point);
	if (m_bClickCloseBtn && m_rcCloseBtn.PtInRect(point)) {
		SendMessage(WM_SYSCOMMAND, SC_CLOSE, 0);
		return;
	}

}
void CUpdatePromptDlg::OnMouseMove(UINT nFlags, CPoint point)
{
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

	CDialogEx::OnMouseMove(nFlags, point);
}
BOOL CUpdatePromptDlg::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;
}
LRESULT CUpdatePromptDlg::DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam)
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

BOOL CUpdatePromptDlg::PreTranslateMessage(MSG* pMsg)
{
	if (pMsg->message == WM_LBUTTONDOWN
		&& pMsg->message != WM_LBUTTONUP) {
		CPoint pt;
		GetCursorPos(&pt);
		CPoint ptClient = pt;
		ScreenToClient(&ptClient);

		if (!m_rcCloseBtn.PtInRect(ptClient)) {
			PostMessage(WM_NCLBUTTONDOWN, HTCAPTION, MAKELPARAM(pt.x, pt.y));
		}

	}
	if (WM_SYSKEYDOWN == pMsg->message && pMsg->wParam == VK_MENU) {
		return TRUE;
	}
	





	return CDialogEx::PreTranslateMessage(pMsg);
}



IMPLEMENT_DYNAMIC(CDownloadUpdaterDlg, CDialogEx)


CDownloadUpdaterDlg::CDownloadUpdaterDlg(CWnd* pParent ) : CDialogEx(CDownloadUpdaterDlg::IDD, pParent)
{
	m_pThreadDownload = NULL;
	m_csUrl = L"";
	m_bCancel = FALSE;
	m_dwFileLen = 0;
	m_dwTotalDown = 0;
	m_pDownloader = NULL;
	m_hBgBrush = NULL;
	m_bClickCloseBtn = FALSE;
	m_bHoverCloseBtn = FALSE;
	m_nTitleHeight = 42;
	m_nFrameWidth = 4;
	m_bNCHovering = FALSE;
	m_bNCTracking = FALSE;
	m_bNcLBtnDown = FALSE;
}

CDownloadUpdaterDlg::~CDownloadUpdaterDlg()
{

}

BEGIN_MESSAGE_MAP(CDownloadUpdaterDlg, CDialogEx)
	ON_WM_CTLCOLOR()
	ON_WM_DESTROY()
	ON_MESSAGE(MSG_SETUP_DOWNLOAD_FINISH, OnMsgDownloadFinish)
	ON_WM_PAINT()




	ON_WM_NCLBUTTONDOWN()
	ON_WM_NCLBUTTONUP()
	ON_WM_NCRBUTTONUP()
	ON_WM_NCRBUTTONDOWN()
	ON_WM_NCMOUSEMOVE()
	ON_WM_NCMOUSEHOVER()
	ON_WM_NCMOUSELEAVE()
	ON_WM_NCLBUTTONDBLCLK()
	ON_WM_NCCREATE()
	ON_WM_NCPAINT()
	ON_WM_NCCALCSIZE()
	ON_WM_NCACTIVATE()
	ON_WM_NCHITTEST()
END_MESSAGE_MAP()

void CDownloadUpdaterDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDOK, m_btnOK);
	DDX_Control(pDX, IDCANCEL, m_btnCancel);
}
HBRUSH CDownloadUpdaterDlg::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
{
	CRect rcClient;
	pWnd->GetClientRect(rcClient);
	if (nCtlColor == CTLCOLOR_STATIC) {
		UINT uID = pWnd->GetDlgCtrlID();
		if (uID == IDC_STATIC_DOWNLOADING ||
			uID == IDC_STATIC_BYTES) {
			pDC->FillSolidRect(rcClient, CLR_DLG_BG);
			
		}
	}
	if (!m_hBgBrush) {
		m_hBgBrush = ::CreateSolidBrush(CLR_DLG_BG);
	}
	return m_hBgBrush;
}

static CString _GetUpdaterPath()
{
	CString csLocalAppPath = L""; 
	LPITEMIDLIST pidlBeginAt;
	int nBeginAt;
	nBeginAt = CSIDL_APPDATA;
	SHGetSpecialFolderLocation(NULL, nBeginAt, &pidlBeginAt);
	SHGetPathFromIDList(pidlBeginAt, csLocalAppPath.GetBuffer(MAX_PATH));
	csLocalAppPath.ReleaseBuffer();

	CString strTempPath = csLocalAppPath + L"\\ArkoPDF\\Updater\\";
	if (!CreateUpdaterPath((wchar_t*)(LPCWSTR)strTempPath)) {
		return L"";
	}
	return strTempPath;
}

static UINT _StartDownloadThreadProc(LPVOID param) {
	CDownloadUpdaterDlg* pDlg = (CDownloadUpdaterDlg*)param;
	pDlg->StartDownload();
	return 0L;
}
LRESULT CDownloadUpdaterDlg::OnMsgDownloadFinish(WPARAM wParam, LPARAM lParam)
{
	m_pThreadDownload = NULL;
	






	return 0L;
}
BOOL CDownloadUpdaterDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	theApp.EnableWindowRoundedCorners(GetSafeHwnd(), DWMWCP_ROUND_A);

	m_fontTitleBar.CreateFont(22, 0, 0, 0, FW_BOLD, FALSE, FALSE, 0,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, FONT_MAIN_USED);
	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));
	m_pThreadDownload = ::AfxBeginThread(_StartDownloadThreadProc, this);
	GetDlgItem(IDOK)->EnableWindow(FALSE);

	CSkinMgr::SetDlgOkCancelBtnsColor(&m_btnOK, &m_btnCancel);
	
	return TRUE;
}
void CDownloadUpdaterDlg::OnOK()
{
	CDialogEx::OnOK();
}
void CDownloadUpdaterDlg::OnCancel()
{
	if (m_pDownloader) {
		m_pDownloader->SetCanceled(TRUE);
	}

	
	CDialogEx::OnCancel();

}

void CDownloadUpdaterDlg::OnDestroy()
{
	if (m_pThreadDownload) {
		WaitForSingleObject(m_pThreadDownload->m_hThread, IGNORE);  
		TerminateThread(m_pThreadDownload->m_hThread, 0);
		m_pThreadDownload = NULL;
	}
	if (m_pDownloader) {
		delete m_pDownloader;
	}
	if (m_hBgBrush) {
		::DeleteObject(m_hBgBrush);
	}
	m_fontTitleBar.DeleteObject();
	CDialogEx::OnDestroy();
}

void CDownloadUpdaterDlg::StartDownload()
{
	if (m_pDownloader) {
		delete m_pDownloader;
	}

	CString strTempPath = _GetUpdaterPath();
	CString csSetup = strTempPath + L"AmdPDF_Setup.exe";
	if (_waccess(csSetup, 0) != -1) {
		::DeleteFile(csSetup);
	}

	m_pDownloader = new CHttpDownloader;
	m_pDownloader->m_pNotify = this;
	m_pDownloader->StartDownload(m_csUrl, csSetup);





}

void CDownloadUpdaterDlg::OnDownloadFileLen(DWORD dwLen)
{
	m_dwFileLen = dwLen;
	DWORD dwMax = dwLen / (1024 * 64);

	((CProgressCtrl*)GetDlgItem(IDC_PROGRESS1))->SetRange(0, dwMax);
}
void CDownloadUpdaterDlg::OnDownloadProgress(DWORD nTotalDownLen, DWORD dwRate)
{
	m_dwTotalDown = nTotalDownLen;
	
	short nRate = nTotalDownLen / (1024 * 64);
	((CProgressCtrl*)GetDlgItem(IDC_PROGRESS1))->SetPos(nRate);

	DWORD dwMax = m_dwFileLen / (1024 * 64);
	float fRate = (float)nRate / (float)dwMax * 100;
	int n = fRate + 0.5f;
	if (n > 100) {
		n = 100;
	}
	CString csProgress;
	csProgress.Format(L"%d", n);
	csProgress += L"%";
	SetDlgItemText(IDC_STATIC_BYTES, csProgress);
}

void CDownloadUpdaterDlg::OnFileFinish()
{
	CString csLocalAppPath = L""; 
	CString strTempPath = _GetUpdaterPath();

	CString csSetup = strTempPath + L"AmdPDF_Setup.exe";







	m_csSetupExe = csSetup;
	GetDlgItem(IDOK)->EnableWindow(TRUE);
}

void CDownloadUpdaterDlg::OnNcPaint()
{
	
	CWindowDC dc(this);

	CDC MemDC;

	
	CRect rcWindow;
	GetWindowRect(&rcWindow);
	rcWindow.OffsetRect(-rcWindow.left, -rcWindow.top);


	CRect rcClient;
	GetClientRect(&rcClient);

	
	rcClient.OffsetRect(m_nFrameWidth, m_nTitleHeight);
	dc.ExcludeClipRect(rcClient.left, rcClient.top,
		rcClient.right, rcClient.bottom);


	MemDC.CreateCompatibleDC(&dc);

	CBitmap bmp;
	bmp.CreateCompatibleBitmap(&dc, rcWindow.Width(), rcWindow.Height());
	CBitmap* pOldBmp = MemDC.SelectObject(&bmp);
	MemDC.SetBkMode(TRANSPARENT);


	Gdiplus::Graphics graphics(MemDC.GetSafeHdc());
	graphics.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	pWinDC->Attach(MemDC.GetSafeHdc());


	RectF destRect;
	SolidBrush br_bg(Color(255, 240, 240, 240));

	destRect.X = 0;
	destRect.Y = 0;
	destRect.Width = rcWindow.Width();
	destRect.Height = rcWindow.Height();
	graphics.FillRectangle(&br_bg, destRect);
	Region rgn;
	rgn.FromHRGN((HRGN)m_Rgn);
	graphics.FillRegion(&br_bg, &rgn);

	
	{
		CString csTitle;
		GetWindowText(csTitle);
		CFont* pOldFont = MemDC.SelectObject(&m_fontTitleBar);
		MemDC.SetTextColor(RGB(0, 0, 0));
		CRect rcText(rcWindow.left + 32, rcWindow.top + m_nFrameWidth, rcWindow.right, rcWindow.top + m_nFrameWidth + m_nTitleHeight);
		MemDC.DrawText(csTitle, rcText, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
		MemDC.SelectObject(pOldFont);
	}
	
	{
		CBrush* pOldBr = (CBrush*)MemDC.SelectStockObject(NULL_BRUSH);
		CPen pen;
		pen.CreatePen(PS_SOLID, 1, RGB(204, 204, 204));
		CPen* pOldPen = MemDC.SelectObject(&pen);
		MemDC.RoundRect(&rcWindow, CPoint(6, 6));
		MemDC.SelectObject(pOldPen);
		MemDC.SelectObject(pOldBr);
		pen.DeleteObject();
	}
	
	{
		int nMargin = 20;
		int nBtnSize = 32;
		m_rcCloseBtn = CRect(rcWindow.right - nMargin - nBtnSize, rcWindow.top, rcWindow.right - nMargin, rcWindow.top + nBtnSize);
		int nTitleHeight = m_nFrameWidth * 2 + m_nTitleHeight;
		int dy = (nTitleHeight - m_rcCloseBtn.Height()) / 2;
		if (dy > 0) {
			m_rcCloseBtn.OffsetRect(0, dy);
		}
		COLORREF clrbg = m_bHoverCloseBtn ? RGB(255, 98, 98) : RGB(240, 240, 240);
		CPen pen;
		pen.CreatePen(PS_SOLID, 1, clrbg);
		CPen* pOldPen = MemDC.SelectObject(&pen);
		CBrush br;
		br.CreateSolidBrush(clrbg);
		CBrush* pOldBr = (CBrush*)MemDC.SelectObject(&br);
		MemDC.RoundRect(&m_rcCloseBtn, CPoint(6, 6));

		
		CRect rcInner = m_rcCloseBtn;
		rcInner.DeflateRect(8, 8);
		Point pt1, pt2, pt3, pt4;
		pt1.X = rcInner.left; pt1.Y = rcInner.top;
		pt2.X = rcInner.right; pt2.Y = rcInner.bottom;
		pt3.X = rcInner.left; pt3.Y = rcInner.bottom;
		pt4.X = rcInner.right; pt4.Y = rcInner.top;

		Pen p2(m_bHoverCloseBtn ? Color(255, 225, 225, 225) : Color(255, 88, 88, 88), 2);
		graphics.DrawLine(&p2, pt1, pt2);
		graphics.DrawLine(&p2, pt3, pt4);

		MemDC.SelectObject(pOldPen);
		MemDC.SelectObject(pOldBr);
		pen.DeleteObject();
		br.DeleteObject();
	}
	










	dc.BitBlt(0, 0, rcWindow.Width(), rcWindow.Height(), &MemDC, 0, 0, SRCCOPY);

	pWinDC->Release();
	dc.SelectClipRgn(NULL);
	if (pOldBmp) {
		MemDC.SelectObject(pOldBmp);
	}
	bmp.DeleteObject();
	MemDC.DeleteDC();

}

void CDownloadUpdaterDlg::OnNcCalcSize(BOOL bCalcValidRects, NCCALCSIZE_PARAMS* lpncsp)
{
	

	if (bCalcValidRects) {

		CRect& rc = (CRect&)lpncsp->rgrc[0];
		rc.top += m_nTitleHeight;
		
		
		
		rc.left += m_nFrameWidth;
		rc.bottom -= m_nFrameWidth;
		rc.right -= m_nFrameWidth;
	}

}
LRESULT CDownloadUpdaterDlg::OnNcHitTest(CPoint point)
{
	CRect rtButton;
	CRect rcWindow;
	GetWindowRect(&rcWindow);
	CPoint pt = point;
	pt.x -= rcWindow.left;
	pt.y -= rcWindow.top;

	if (m_rcCloseBtn.PtInRect(pt)) {
		return HTCLOSE;
	}

	return CDialogEx::OnNcHitTest(point);
}
LRESULT CDownloadUpdaterDlg::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if (message == 0x125) {
		OnNcPaint();
	}

	if (message == 0x00AE ||
		message == 0x00AF)
	{
		OnNcPaint();
		return 0;
	}

	return CDialogEx::WindowProc(message, wParam, lParam);
}


BOOL CDownloadUpdaterDlg::OnNcActivate(BOOL bActive)
{
	OnNcPaint();
	return TRUE;
}

void CDownloadUpdaterDlg::OnNcLButtonDblClk(UINT nHitTest, CPoint point)
{

}

void CDownloadUpdaterDlg::OnNcLButtonDown(UINT nHitTest, CPoint point)
{
	CRect rtButton;
	CRect rcWindow;
	GetWindowRect(&rcWindow);
	CPoint pt = point;
	pt.x -= rcWindow.left;
	pt.y -= rcWindow.top;



	if (nHitTest >= HTLEFT && nHitTest <= HTBOTTOMRIGHT || nHitTest == HTCAPTION) {
		m_bNcLBtnDown = TRUE;
		CDialogEx::OnNcLButtonDown(nHitTest, point);
		return;
	}
	
}

void CDownloadUpdaterDlg::OnNcLButtonUp(UINT nHitTest, CPoint point)
{
	CRect rtButton;
	CRect rcWindow;
	GetWindowRect(&rcWindow);
	CPoint pt = point;
	pt.x -= rcWindow.left;
	pt.y -= rcWindow.top;

	if (m_rcCloseBtn.PtInRect(pt)) {
		m_bNcLBtnDown = FALSE;
		SendMessage(WM_SYSCOMMAND, SC_CLOSE, 0);
	}
	m_bNcLBtnDown = FALSE;
	CDialogEx::OnNcLButtonUp(nHitTest, point);


}
void CDownloadUpdaterDlg::OnNcRButtonDown(UINT nHitTest, CPoint point)
{
	CRect rtButton;
	CRect rcWindow;
	GetWindowRect(&rcWindow);
	CPoint pt = point;
	pt.x -= rcWindow.left;
	pt.y -= rcWindow.top;

	CDialogEx::OnNcRButtonDown(nHitTest, point);
}
void CDownloadUpdaterDlg::OnNcRButtonUp(UINT nHitTest, CPoint point)
{
	CDialogEx::OnNcRButtonUp(nHitTest, point);
}
void CDownloadUpdaterDlg::OnNcMouseMove(UINT nHitTest, CPoint point)
{
	if (!m_bNCTracking) {
		TRACKMOUSEEVENT tme;
		tme.cbSize = sizeof(tme);
		tme.hwndTrack = m_hWnd;
		tme.dwFlags = TME_NONCLIENT | TME_HOVER | TME_LEAVE;
		tme.dwHoverTime = 1;
		m_bNCTracking = _TrackMouseEvent(&tme);
	}

	if (nHitTest >= HTLEFT && nHitTest <= HTBOTTOMRIGHT ||
		nHitTest == HTCAPTION) {
		CDialogEx::OnNcMouseMove(nHitTest, point);

	}

	CRect rtButton;
	CRect rcWindow;
	GetWindowRect(&rcWindow);
	point.x -= rcWindow.left;
	point.y -= rcWindow.top;
	if (!m_bHoverCloseBtn) {
		if (m_rcCloseBtn.PtInRect(point)) {
			m_bHoverCloseBtn = TRUE;
			OnNcPaint();
		}
	}
	else {
		if (!m_rcCloseBtn.PtInRect(point)) {
			m_bHoverCloseBtn = FALSE;
			OnNcPaint();
		}
	}


	if (m_bNcLBtnDown)
		OnNcPaint();
}

void CDownloadUpdaterDlg::OnNcMouseHover(UINT nFlags, CPoint point)
{
	m_bNCHovering = TRUE;
}

void CDownloadUpdaterDlg::OnNcMouseLeave()
{
	m_bNCTracking = FALSE;
	m_bNCHovering = FALSE;
	m_bNcLBtnDown = FALSE;

	m_bHoverCloseBtn = FALSE;
	OnNcPaint();
}


BOOL CDownloadUpdaterDlg::OnNcCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (!CDialogEx::OnNcCreate(lpCreateStruct))
		return FALSE;
	InitTitleBar();

	return TRUE;
}
void CDownloadUpdaterDlg::InitTitleBar()
{
	m_nTitleHeight = 50;
	m_nFrameWidth = ::GetSystemMetrics(SM_CXFRAME);
	m_bNCHovering = FALSE;
	m_bNCTracking = FALSE;
	m_bNcLBtnDown = FALSE;
	
}









