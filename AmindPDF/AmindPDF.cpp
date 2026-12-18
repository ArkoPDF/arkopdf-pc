



#include "pch.h"
#include "framework.h"
#include "afxwinappex.h"
#include "afxdialogex.h"
#include "AmindPDF.h"
#include "MainFrm.h"
#include "floatwnd/annot_panes.h"
#include "Amd_Language.h"
#include "ExternalModule/json/include/json/json.h"
#include "online/online.h"
#include "arkopdf/Provider.h"
#include "arkopdf/SiteInfo.h"
#include "arkopdf/Text.h"

#include "ChildFrm.h"
#include "AmindPDFDoc.h"
#include "AmindPDFView.h"
#include "AboutDlg.h"
#include "Amd_FontMapper.h"
#include "PasswordProtectionDlg.h"
#include "AmdEdtLoginDlg.h"


#include "QueryPaymentDlg.h"
#include "QueryPaymentFailDlg.h"
#include "AmdEdtAccountDlg.h"

#include "Amd_Register.h"
#include "SkinMgr/SkinMgr.h"
#include "widgets/soft_shadow.h"   
#include "Plugin/plugin_registry.h"
#include "Plugin/plugin_installer.h"
#include "Plugin/plugin_loader.h"	
#include "Plugin/plugin_task_host.h"	
#include "agent/agent_tool.h"
#include "agent/agent_runner.h"
#include "agent/agent_plan.h"
#include "agent/agent_rename.h"

#include <shellapi.h>
#include <vector>
#include "Plugin/plugin_catalog.h"		
#include "Plugin/plugin_local_state.h"	
#include "internalSDK/iAmdEdt_Component.h"
#include "internalSDK/iAmdEdt_Ocr.h"



#include "WXLogingDlg.h"



#include "online\online.h"
#include "AmdEdt_SetDefaultViewer.h"
#include "ui_style.h"

#include "dlg_waitbuy.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#endif





BEGIN_MESSAGE_MAP(CAmindPDFApp, CWinAppEx)
	ON_COMMAND(ID_APP_ABOUT, &CAmindPDFApp::OnAppAbout)
	
	ON_COMMAND(ID_FILE_NEW, &CWinAppEx::OnFileNew)
	ON_COMMAND(ID_FILE_OPEN, &CWinAppEx::OnFileOpen)
	ON_COMMAND_EX_RANGE(ID_FILE_MRU_FILE1, ID_FILE_MRU_FILE16, OnOpenRecentFile)
	
END_MESSAGE_MAP()

BOOL CAmindPDFApp::OnOpenRecentFile(UINT nID)
{
	ASSERT_VALID(this);
	ASSERT(m_pRecentFileList != NULL);
	
	ASSERT(nID >= ID_FILE_MRU_FILE1);
	ASSERT(nID < ID_FILE_MRU_FILE1 + (UINT)m_pRecentFileList->GetSize());
	int nIndex = nID - ID_FILE_MRU_FILE1;
	ASSERT((*m_pRecentFileList)[nIndex].GetLength() != 0);

	TRACE2("MRU: open file (%d) '%s'.\n", (nIndex)+1,
		(LPCTSTR)(*m_pRecentFileList)[nIndex]);

	if (OpenDocumentFile((*m_pRecentFileList)[nIndex]) == NULL)
		m_pRecentFileList->Remove(nIndex);

	return TRUE;
}
CDocument* CAmindPDFApp::OpenDocumentFile(LPCTSTR lpszFileName)
{
	POSITION pos = GetFirstDocTemplatePosition();
	while (pos) {
		CDocTemplate* pDocTempl = GetNextDocTemplate(pos);
		if (pDocTempl && pDocTempl->IsKindOf(RUNTIME_CLASS(CAmdEdt_MultiDocTemplate))) {
			CAmdEdt_MultiDocTemplate* p = (CAmdEdt_MultiDocTemplate*)pDocTempl;
			CDocument* pDocument = p->OpenDocumentFile(lpszFileName);
			return (CAmindPDFDoc*)pDocument;
		}
	}
	return NULL;
	
	
	
}





static LRESULT CALLBACK _AmdHideFloatPaneMouseProc(int nCode, WPARAM wParam, LPARAM lParam)
{
	if (nCode == HC_ACTION && lParam) {
		if (wParam == WM_LBUTTONDOWN || wParam == WM_RBUTTONDOWN || wParam == WM_MBUTTONDOWN
			|| wParam == WM_MOUSEWHEEL || wParam == WM_MOUSEHWHEEL) {
			const MOUSEHOOKSTRUCT* p = (const MOUSEHOOKSTRUCT*)lParam;
			
			
			
			
			BOOL bKeepPersistent = FALSE;
			if (wParam == WM_LBUTTONDOWN || wParam == WM_RBUTTONDOWN || wParam == WM_MBUTTONDOWN) {
				bKeepPersistent = CAnnotContextPane::IsClickInsidePdfPage(p->hwnd);
			}
			CAnnotContextPane::HideOnOutsideClick(p->hwnd, bKeepPersistent);
		}
	}
	return ::CallNextHookEx(NULL, nCode, wParam, lParam);
}

CAmindPDFApp::CAmindPDFApp() noexcept
{
	m_bShowedWelcomeDlg = FALSE;
	m_bShowedAlphaTestDlg = FALSE;
	m_hMouseHook = NULL;
	m_bHiColorIcons = TRUE;
	m_bShowFloatViewBarAlways = TRUE;
	m_bStartupWithFile = FALSE;

	
	m_dwRestartManagerSupportFlags = AFX_RESTART_MANAGER_SUPPORT_ALL_ASPECTS;
#ifdef _MANAGED
	
	
	
	System::Windows::Forms::Application::SetUnhandledExceptionMode(System::Windows::Forms::UnhandledExceptionMode::ThrowException);
#endif

	
	
	SetAppID(_T("AmindPDF.AppID.NoVersion"));

	
	
	m_pFontMapper = NULL;
	m_pCurTool = NULL;
	m_pMousePointHandlerMgr = NULL;
	m_xScaleDPI = 1.f;
	m_pQueryLicenseThread = NULL;
	m_pStartupEventThread = NULL;
	m_hMutexForSingleApp = NULL;
	m_hWriteRegiter = NULL;
	m_bRunned = FALSE;
	m_bCheckedLicense = FALSE;
	m_nTransMode = TRANS_MODE_NONE;
	m_nFloatAIMode = 0;
	m_pLicenseMgr = NULL;
	m_pProvider = NULL;
	m_pfDwmSetWindowAttribute = NULL;
	m_hinstDwmapiDLL = NULL;
	
}
IMPLEMENT_DYNAMIC(CAmdEdt_MultiDocTemplate, CMultiDocTemplate)
CAmdEdt_MultiDocTemplate::CAmdEdt_MultiDocTemplate(UINT nIDResource, CRuntimeClass* pDocClass,
	CRuntimeClass* pFrameClass, CRuntimeClass* pViewClass) :CMultiDocTemplate(nIDResource, pDocClass, pFrameClass, pViewClass)
{

}

CDocument* CAmdEdt_MultiDocTemplate::OpenDocumentFile(LPCTSTR lpszPathName, BOOL bMakeVisible)
{
	CString csPath = lpszPathName;
	CString csTitle = csPath;
	CString csFile = csPath;
	int nPos = csFile.ReverseFind(L'\\');
	
	IPDF_Document* pPDDoc = PDSDK_NewDocument();
	int nRet = pPDDoc->Open(csPath, 0);
	int nTimes = 0;
	
	if (nPos > 0) {
		csTitle = csFile.Right(csFile.GetLength() - nPos - 1);
	}
	BOOL bSuc = TRUE;
	CString csPwd;
	while (PDF_OPEN_ERROR_PASSWORD == nRet)
	{
		CPDFPT_DlgPassword dlg;
		dlg.Init(csFile, csTitle, L"", L"");
		if (IDOK == dlg.DoModal()) {
			csPwd = dlg.m_csPassword;
		
		}
		else {
			pPDDoc->Close();
			PDSDK_ReleaseDocument(pPDDoc);

		
			return NULL;
		}
		CStringA csTemp = _UnicodeToUtf8(csPwd);
		pPDDoc->InputPassword(csTemp);
		nRet = pPDDoc->Open(csPath, 0);
		if (nRet == PDF_OPEN_ERROR_SUCCESS) {
			bSuc = TRUE;
		}
		
		if (++nTimes >= 3)
		{
			bSuc = FALSE;
			break;
		}
	}
	if (!bSuc) {
		pPDDoc->Close();
		PDSDK_ReleaseDocument(pPDDoc);
		return NULL;
	}
	
	
	
	
	if (nRet != PDF_OPEN_ERROR_SUCCESS) {
		pPDDoc->Close();
		PDSDK_ReleaseDocument(pPDDoc);
		return NULL;
	}
	CMainFrame* pMF = (CMainFrame*)AfxGetMainWnd();
	if (pMF) {
		pMF->SetMDIActive(TRUE);
	}
	CDocument* pDocument = CreateNewDocument();
	if (pDocument == NULL) {
		return NULL;
	}
	ASSERT_VALID(pDocument);
	((CAmindPDFDoc*)pDocument)->SetPDFSource(pPDDoc, csTitle);
	BOOL bAutoDel = pDocument->m_bAutoDelete;
	pDocument->m_bAutoDelete = FALSE;
	CFrameWnd* pFrame = CreateNewFrame(pDocument, NULL);
	pDocument->m_bAutoDelete = bAutoDel;
	if (pFrame == NULL) {
		delete pDocument;       
		return NULL;
	}
	ASSERT_VALID(pFrame);
	

	
	CWaitCursor wait;
	
	if (!((CAmindPDFDoc*)pDocument)->OnOpenDocument(csPath))
	{
		
		TRACE0("CDocument::OnOpenDocument returned FALSE.\n");
		pFrame->DestroyWindow();
		return NULL;
	}

	pDocument->SetPathName(csPath, FALSE);
	InitialUpdateFrame(pFrame, pDocument, TRUE);
	return pDocument;
}

CDocument* CAmdEdt_MultiDocTemplate::OpenMemPDFDoc(IPDF_Document *pPDFDoc, LPCWSTR lpTitle, int nFlags)
{
	CMainFrame* pMF = (CMainFrame*)AfxGetMainWnd();
	if (pMF) {
		pMF->SetMDIActive(TRUE);
	}

	CDocument* pDocument = CreateNewDocument();
	if (pDocument == NULL){
		return NULL;
	}
	ASSERT_VALID(pDocument);

	

	BOOL bAutoDelete = pDocument->m_bAutoDelete;
	pDocument->m_bAutoDelete = FALSE;   
	CFrameWnd* pFrame = CreateNewFrame(pDocument, NULL);
	pDocument->m_bAutoDelete = bAutoDelete;
	if (pFrame == NULL){
		delete pDocument;       
		return NULL;
	}
	ASSERT_VALID(pFrame);


	
	CWaitCursor wait;
	CString csNewFileName = lpTitle;
	if (csNewFileName.IsEmpty())
		csNewFileName = ((CAmindPDFDoc*)pDocument)->GetDefaultFileName();
	if (!((CAmindPDFDoc*)pDocument)->OnOpenMemPDFDoc(pPDFDoc, csNewFileName, nFlags))
	{
		
		TRACE0("CDocument::OnOpenDocument returned FALSE.\n");
		pFrame->DestroyWindow();
		return NULL;
	}

	pDocument->SetPathName(csNewFileName, FALSE);
	InitialUpdateFrame(pFrame, pDocument, TRUE);
	return pDocument;

}



CAmindPDFApp theApp;



static UINT _QureyLicensThreadProc(LPVOID param) {
	CAmindPDFApp* pApp = (CAmindPDFApp*)param;
	pApp->QueryLicense();
	return 0L;
}
void CAmindPDFApp::InitUIData()
{
	
	if (!m_fontDialog.GetSafeHandle()) {
		NONCLIENTMETRICS ncm;
		memset(&ncm, 0, sizeof(NONCLIENTMETRICS));
#if(WINVER >= 0x0600)
		ncm.cbSize = sizeof(NONCLIENTMETRICS) - sizeof(ncm.iPaddedBorderWidth);
#else
		ncm.cbSize = sizeof(NONCLIENTMETRICS);
#endif 
		VERIFY(SystemParametersInfo(SPI_GETNONCLIENTMETRICS, sizeof(NONCLIENTMETRICS), &ncm, 0));
		








		int acp = GetACP();
		if (acp != 936 || acp != 950 || acp != 932 || acp != 949) {
			CString csFamily = FONT_MAIN_USED;
			memset(ncm.lfCaptionFont.lfFaceName, 0, sizeof(ncm.lfCaptionFont.lfFaceName));
			memcpy(ncm.lfCaptionFont.lfFaceName, (void*)(LPCWSTR)csFamily, csFamily.GetLength() * sizeof(wchar_t));
			
		}
	
		m_fontDialog.CreateFontIndirect(&ncm.lfCaptionFont);
	}
	

}

static CString  _GetAppVersion(BOOL bFullVer)
{
	HRSRC  hResource = FindResource(NULL, MAKEINTRESOURCE(VS_VERSION_INFO), RT_VERSION);
	HGLOBAL  hGlobal = LoadResource(NULL, hResource);
	PBYTE p = (PBYTE)LockResource(hGlobal);
	p += (6 + wcslen((WCHAR*)(p + 6)) * 2 + 2 + 3) / 4 * 4;
	
	
	
	

	VS_FIXEDFILEINFO* pInfo = (VS_FIXEDFILEINFO*)p;
	CString versionstr;
	int major = pInfo->dwFileVersionMS / 65536;
	int minor = pInfo->dwFileVersionMS % 65536;
	int year = pInfo->dwFileVersionLS >> 16;
	int date = pInfo->dwFileVersionLS & 0xFFFF;
	if (bFullVer)
		versionstr.Format(L"%d.%d.%d.%04d", major, minor, year, date);
	else
		versionstr.Format(L"%d.%d.%d", major, minor, year);


	FreeResource(hGlobal);
	return versionstr;
}

CString CAmindPDFApp::GetAppVersion(BOOL bFullVer)
{
	return _GetAppVersion(bFullVer);
}

void CAmindPDFApp::ApplyTooltipTheme()
{
	
	CMFCToolTipInfo tt;
	tt.m_bVislManagerTheme = FALSE;   
	tt.m_bDrawDescription = TRUE;
	tt.m_bDrawIcon = FALSE;
	tt.m_bBoldLabel = TRUE;
	tt.m_bRoundedCorners = TRUE;
	if (CSkinMgr* p = CSkinMgr::Get()) {
		tt.m_clrFill           = p->m_clrMenuBgNormal.ToCOLORREF();
		tt.m_clrFillGradient   = p->m_clrMenuBgNormal.ToCOLORREF();
		tt.m_clrBorder         = p->m_clrDlgBlockBorder.ToCOLORREF();
		tt.m_clrText           = p->m_clrText61.ToCOLORREF();
	}
	if (auto* pMgr = GetTooltipManager()) {
		pMgr->SetTooltipParams(AFX_TOOLTIP_TYPE_ALL,
			RUNTIME_CLASS(CMFCToolTipCtrl), &tt);
	}
}
BOOL CAmindPDFApp::MakeSingleInstance()
{
	SetLastError(0);
	m_hMutexForSingleApp = CreateMutex(NULL, FALSE, m_pszAppName);
	m_bRunned = (GetLastError() == ERROR_ALREADY_EXISTS);

	if (m_bRunned){
		CWnd *pWndPrev = NULL;
		if (pWndPrev = CWnd::FindWindow(L"AmindPDFMainWnd", NULL)){
			CString csSendData;
			for (int i = 0; i < __argc; i++){
				csSendData += __targv[i];
				csSendData += L"|";
			}
			COPYDATASTRUCT cpd;
			cpd.dwData = 0;
			cpd.cbData = (csSendData.GetLength() + 1) * sizeof(wchar_t);
			cpd.lpData = (void*)(LPCWSTR)csSendData;
			::SendMessage(pWndPrev->m_hWnd, WM_COPYDATA, 0, (LPARAM)&cpd);
			if (!pWndPrev->IsZoomed()) {
				pWndPrev->ShowWindow(SW_SHOW);
			}
			pWndPrev->BringWindowToTop();
			return TRUE;
		}
		else {
			return FALSE;
		}
	}

	return m_bRunned;
}

BOOL CAmindPDFApp::CanTryTool(const CString& csTool)
{
	CAmdEdt_RegisterMgr Reg;
	CString csSeg = L"TryTools";
	csSeg += L"\\" + csTool;
	UINT nTimes = Reg.GetProfileInt(csSeg, L"TryTimes", 1);
	return nTimes <= 3;
}
void CAmindPDFApp::AddAnTry(const CString& csTool)
{
	CAmdEdt_RegisterMgr Reg;
	CString csSeg = L"TryTools";
	csSeg += L"\\" + csTool;
	UINT nTimes = Reg.GetProfileInt(csSeg, L"TryTimes", 0);
	nTimes++;
	Reg.WriteProfileInt(csSeg, L"TryTimes", nTimes);
}
BOOL CAmindPDFApp::CanTryFile(const CString& csFile)
{
	CAmdEdt_RegisterMgr Reg;
	CString csSeg = L"TryFiles";
	
	UINT nTimes = Reg.GetEntryCounts(csSeg);
	return nTimes < 3;
}
void CAmindPDFApp::AddAnTryFile(const CString& csFile)
{
	CAmdEdt_RegisterMgr Reg;
	CString csSeg = L"TryFiles";
	UINT nTimes = Reg.GetEntryCounts(csSeg);
	for (int i = 0; i < nTimes; i++) {
		CString csOld;
		CString csEn;
		csEn.Format(L"%d", i+1);
		csOld = Reg.GetProfileString(csSeg, csEn, L"");
		if (0 == csOld.Compare(csFile)) {
			return;
		}
	}
	nTimes++;
	CString csEn;
	csEn.Format(L"%d", nTimes);
	Reg.WriteProfileString(csSeg, csEn, csFile);
}
void CAmindPDFApp::DoStartupEvent()
{
	CAmdEdt_RegisterMgr Reg;
	CString csSeg = L"Startup";
	csSeg += L"\\Record";
	UINT nTimes = Reg.GetProfileInt(csSeg, L"StartupTimes", 0);
	++nTimes;
	Reg.WriteProfileInt(csSeg, L"StartupTimes", nTimes);
	nTimes = nTimes > 1 ? 2 : 1;
	
}

static UINT _DoStartupEventThreadProc(LPVOID param) {
	CAmindPDFApp* pApp = (CAmindPDFApp*)param;
	pApp->DoStartupEvent();
	return 0L;
}

#define ARKOPDF_PDSDK_LICENSE_KEY "86F9BC1293C231125B4CF71B2A083A63"


BOOL CAmindPDFApp::PreTranslateMessage(MSG* pMsg)
{
	
	
	
	
	if (pMsg && (pMsg->message == WM_LBUTTONDOWN || pMsg->message == WM_RBUTTONDOWN
		|| pMsg->message == WM_NCLBUTTONDOWN || pMsg->message == WM_NCRBUTTONDOWN
		|| pMsg->message == WM_MOUSEWHEEL || pMsg->message == WM_MOUSEHWHEEL)) {
		
		
		for (int i = m_arrTransientSurfaces.GetSize() - 1; i >= 0; i--) {
			const TransientSurfaceInfo& info = m_arrTransientSurfaces[i];
			if (!(info.flags & AMDSURFACE_F_CLICKAWAY)) continue;
			if (!::IsWindow(info.hwnd)) {
				m_arrTransientSurfaces.RemoveAt(i);
				continue;
			}
			if (pMsg->hwnd == info.hwnd || ::IsChild(info.hwnd, pMsg->hwnd)) continue;
			::PostMessage(info.hwnd, WM_CLOSE, 0, 0);
		}
		BOOL bKeep = FALSE;
		if (pMsg->message == WM_LBUTTONDOWN || pMsg->message == WM_RBUTTONDOWN
			|| pMsg->message == WM_NCLBUTTONDOWN || pMsg->message == WM_NCRBUTTONDOWN) {
			bKeep = CAnnotContextPane::IsClickInsidePdfPage(pMsg->hwnd);
		}
		CAnnotContextPane::HideOnOutsideClick(pMsg->hwnd, bKeep);
	}
	return CWinAppEx::PreTranslateMessage(pMsg);
}









static bool _AgentReadFile(const CString& csPath, CStringA& aOut)
{
	aOut.Empty();
	CFile file;
	if (!file.Open(csPath, CFile::modeRead | CFile::shareDenyNone))
		return false;
	const ULONGLONG ullLen = file.GetLength();
	if (ullLen > 64ull * 1024ull * 1024ull)
	{
		file.Close();
		return false;
	}
	std::vector<char> buf((size_t)ullLen + 1, 0);
	if (ullLen > 0)
		file.Read(buf.data(), (UINT)ullLen);
	file.Close();
	aOut = CStringA(buf.data(), (int)ullLen);
	return true;
}

static bool _AgentWriteFile(const CString& csPath, const CStringA& aData)
{
	CFile file;
	if (!file.Open(csPath, CFile::modeCreate | CFile::modeWrite | CFile::shareExclusive))
		return false;
	if (!aData.IsEmpty())
		file.Write(aData.GetString(), (UINT)aData.GetLength());
	file.Close();
	return true;
}

static CStringA _AgentResultJson(const AgentToolResult& result)
{
	Json::Value out(Json::objectValue);
	out["ok"] = result.ok;
	out["summary"] = (LPCSTR)_UnicodeToUtf8(result.summary);
	out["data"] = result.data;
	out["errorCode"] = (LPCSTR)_UnicodeToUtf8(result.errorCode);
	out["errorMessage"] = (LPCSTR)_UnicodeToUtf8(result.errorMessage);
	out["warnings"] = Json::Value(Json::arrayValue);
	for (size_t i = 0; i < result.warnings.size(); ++i)
		out["warnings"].append((LPCSTR)_UnicodeToUtf8(result.warnings[i]));

	Json::FastWriter writer;
	return CStringA(writer.write(out).c_str());
}

static int _RunAgentToolCli(const CString& csTool, const CString& csInput, const CString& csOutput)
{

	CStringA aRaw;
	if (!_AgentReadFile(csInput, aRaw))
	{
		return 2;
	}

	Json::Reader reader;
	Json::Value args;
	if (!reader.parse((LPCSTR)aRaw, args) || !args.isObject())
	{
		return 2;
	}

	AgentToolResult result;
	CAgentToolRunner::Instance().Execute((LPCSTR)_UnicodeToUtf8(csTool), args, result);

	if (!_AgentWriteFile(csOutput, _AgentResultJson(result)))
	{
		return 2;
	}
	return result.ok ? 0 : 1;
}

static int _RunAgentPlanCli(const CString& csPlanPath, const CString& csOutput)
{
	CStringA aRaw;
	if (!_AgentReadFile(csPlanPath, aRaw))
		return 2;

	Json::Reader reader;
	Json::Value plan;
	if (!reader.parse((LPCSTR)aRaw, plan) || !plan.isObject())
		return 2;

	
	CAgentPlanRunner::ConfirmFn confirm = [](const CString&, Json::Value&, const CString&) -> bool { return true; };
	CAgentPlanRunner::CancelFn cancel = []() -> bool { return false; };

	Json::Value runOut;
	CString csCode, csMsg;
	const bool bOk = CAgentPlanRunner().Execute(plan, confirm, cancel,
	                                            CAgentPlanRunner::ProgressFn(),
	                                            runOut, csCode, csMsg);

	AgentToolResult result;
	result.ok = bOk;
	result.data = runOut;
	result.errorCode = csCode;
	result.errorMessage = csMsg;
	result.summary = bOk ? L"计划执行完成。" : csMsg;

	if (!_AgentWriteFile(csOutput, _AgentResultJson(result)))
		return 2;
	return bOk ? 0 : 1;
}

static int _RunAgentUndoCli(const CString& csJournalId, const CString& csOutput)
{
	Json::Value data;
	CString csCode, csMsg;
	const bool bOk = AgentRename::Undo(csJournalId, data, csCode, csMsg);

	AgentToolResult result;
	result.ok = bOk;
	result.data = data;
	result.errorCode = csCode;
	result.errorMessage = csMsg;
	result.summary = bOk ? L"已撤销改名。" : csMsg;

	if (!_AgentWriteFile(csOutput, _AgentResultJson(result)))
		return 2;
	return bOk ? 0 : 1;
}

BOOL CAmindPDFApp::InitInstance()
{
	
	
	
	INITCOMMONCONTROLSEX InitCtrls;
	InitCtrls.dwSize = sizeof(InitCtrls);
	
	
	InitCtrls.dwICC = ICC_WIN95_CLASSES;
	InitCommonControlsEx(&InitCtrls);


	
	CWinAppEx::InitInstance();
	AfxInitRichEdit();

	
	CAgentToolRegistry::Instance().RegisterBuiltins();

	
	CString str = m_lpCmdLine;

	
	
	{
		const CString kArg(L"-pluginpackverify");
		if (str.Left(kArg.GetLength()).CompareNoCase(kArg) == 0)
		{
			CString strReq = str.Mid(kArg.GetLength());
			strReq.Trim();
			if (!strReq.IsEmpty() && strReq[0] == _T('"'))
			{
				strReq.Delete(0);
				if (!strReq.IsEmpty() && strReq[strReq.GetLength() - 1] == _T('"'))
					strReq.Delete(strReq.GetLength() - 1);
			}

			CString strError;
			const bool bOk = amdplugin::VerifyPackFileForTool(strReq, strError);
			amdplugin::LogText(CString(L"[plugin] packverify ") +
			                   (bOk ? L"OK" : L"FAIL") + L" / " + strError);
			::ExitProcess(bOk ? 0 : 1);
		}
	}

	
	
	{
		const CString kArg(L"-plugintask");
		if (str.Left(kArg.GetLength()).CompareNoCase(kArg) == 0)
		{
			CString strReq = str.Mid(kArg.GetLength());
			strReq.Trim();
			if (!strReq.IsEmpty() && strReq[0] == _T('"'))
			{
				strReq.Delete(0);
				if (!strReq.IsEmpty() && strReq[strReq.GetLength() - 1] == _T('"'))
					strReq.Delete(strReq.GetLength() - 1);
			}

			std::string strError;
			const bool bOk = amdplugin::RunTaskPluginFromRequestFile(
				std::wstring((LPCWSTR)strReq), strError);
			amdplugin::LogText(CString(L"[plugin] plugintask ") +
			                   (bOk ? L"OK" : L"FAIL") + L" / " +
			                   CString(CA2W(strError.c_str(), CP_UTF8)));
			::ExitProcess(bOk ? 0 : 1);
		}
	}

	if (str.CompareNoCase(L"-register") == 0)
	{
		
		wchar_t strFullPath[MAX_PATH];
		memset(strFullPath, 0, MAX_PATH * sizeof(wchar_t));
		::GetModuleFileName(NULL, strFullPath, MAX_PATH);

		std::wstring strpath = strFullPath;
		SetDefault(L"AmindPDF.document", L".pdf", strpath);
		return TRUE;
	}
	
	if (!m_hinstDwmapiDLL)
	{
		CString csFullPath = _T("");
		::GetSystemDirectory(csFullPath.GetBuffer(MAX_PATH), MAX_PATH);
		csFullPath.ReleaseBuffer();
		if (csFullPath.Right(1) != _T("\\"))
			csFullPath += _T("\\");
		csFullPath += _T("dwmapi.dll");
		m_hinstDwmapiDLL = ::LoadLibrary(csFullPath);
	}
	if (m_hinstDwmapiDLL != NULL)
		m_pfDwmSetWindowAttribute = (DWMSETWINDOWATTRIBUTE) ::GetProcAddress(m_hinstDwmapiDLL, "DwmSetWindowAttribute");

	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	if (pSkinMgr) {
		pSkinMgr->Init();
	}
	InitApp();

	m_pFontMapper = NULL;
	PDF_LoadSDK(ARKOPDF_PDSDK_LICENSE_KEY);
	
	m_pHandTool = NULL;
	LoadBasicTool();

	
	{
		int argc = 0;
		LPWSTR* argv = ::CommandLineToArgvW(::GetCommandLineW(), &argc);
		if (argv != NULL)
		{
			for (int i = 1; i < argc; ++i)
			{
				if (_wcsicmp(argv[i], L"-agenttool") == 0 && i + 3 < argc)
				{
					const int nRc = _RunAgentToolCli(CString(argv[i + 1]),
					                                 CString(argv[i + 2]),
					                                 CString(argv[i + 3]));
					LocalFree(argv);
					::ExitProcess((UINT)nRc);
				}
				if (_wcsicmp(argv[i], L"-agentundo") == 0 && i + 2 < argc)
				{
					const int nRc = _RunAgentUndoCli(CString(argv[i + 1]),
					                                 CString(argv[i + 2]));
					LocalFree(argv);
					::ExitProcess((UINT)nRc);
				}
				if (_wcsicmp(argv[i], L"-agentplan") == 0 && i + 2 < argc)
				{
					const int nRc = _RunAgentPlanCli(CString(argv[i + 1]),
					                                 CString(argv[i + 2]));
					LocalFree(argv);
					::ExitProcess((UINT)nRc);
				}
			}
			LocalFree(argv);
		}
	}

	
	
	
	
	
	
	
	
	
	
	
	amdplugin::SettlePendingInstall();

	
	
	amdplugin::CleanupLegacyStaging();

	
	
	
	
	
	
	amdplugin::ApplyPendingRemovals();

	LoadPDFModules();



	EnableTaskbarInteraction();

	
	

	
	
	
	
	
	
	
	m_pLicenseMgr = new CAmdEdt_LicenseMgr();

	
	m_pProvider = CreateArkoProvider();
if (m_pProvider != NULL && m_pProvider->Account() != NULL) {
	AmdSetSiteBaseUrl(m_pProvider->Account()->GetSiteBaseUrl());
}

#ifdef _DEBUG
	
	
	if (str.CompareNoCase(L"-plugincatalog") == 0)
	{
		const amdplugin::CatalogResult r = amdplugin::FetchPluginCatalog();
		CString msg;
		msg.Format(L"[plugin] plugincatalog %s / %s / %d 个",
		           r.ok ? L"OK" : L"FAIL", (LPCWSTR)r.error, (int)r.entries.size());
		amdplugin::LogText(msg);
		::ExitProcess(r.ok ? 0 : 1);
	}

	
	{
		const CString kArg(L"-pluginportableinstall");
		if (str.Left(kArg.GetLength()).CompareNoCase(kArg) == 0)
		{
			CString id = str.Mid(kArg.GetLength());
			id.Trim();
			const amdplugin::CatalogResult cat = amdplugin::FetchPluginCatalog();
			if (!cat.ok)
			{
				amdplugin::LogText(CString(L"[plugin] portableinstall FAIL / ") +
				                   cat.error);
				::ExitProcess(1);
			}
			const amdplugin::CatalogEntry* hit = NULL;
			for (size_t i = 0; i < cat.entries.size(); ++i)
			{
				if (cat.entries[i].strName.CompareNoCase(id) == 0)
				{
					hit = &cat.entries[i];
					break;
				}
			}
			if (hit == NULL)
			{
				amdplugin::LogText(CString(L"[plugin] portableinstall FAIL / 目录里没有 ") + id);
				::ExitProcess(1);
			}
			CString err;
			const bool ok = amdplugin::InstallPortableTaskPackage(*hit, err);
			amdplugin::LogText(CString(L"[plugin] portableinstall ") +
			                   (ok ? L"OK" : L"FAIL / ") + err);
			::ExitProcess(ok ? 0 : 1);
		}
	}
#endif

	m_pQueryLicenseThread = ::AfxBeginThread(_QureyLicensThreadProc, this);

	SetRegistryKey(_T("ArkoPDF"));
	LoadStdProfileSettings(16);  

	
	
	
	
	if (CSkinMgr* pSkinMgr = CSkinMgr::Get()) {
		pSkinMgr->LoadThemePrefs();
	}
	
	CAmdEdt_RegisterMgr reg;
	m_bShowFloatViewBarAlways = reg.GetProfileInt(L"ViewHistory", L"AlwaysShowFloatBar", 0);

	AfxOleInit();
	InitContextMenuManager();

	InitKeyboardManager();

	InitTooltipManager();
	ApplyTooltipTheme();

	
	
	CAmdEdt_MultiDocTemplate* pDocTemplate;
	pDocTemplate = new CAmdEdt_MultiDocTemplate(IDR_AmindPDFTYPE,
		RUNTIME_CLASS(CAmindPDFDoc),
		RUNTIME_CLASS(CChildFrame), 
		RUNTIME_CLASS(CAmindPDFView));
	if (!pDocTemplate)
		return FALSE;
	AddDocTemplate(pDocTemplate);

	
	CCommandLineInfo cmdInfo;

	
	BOOL bRegister = FALSE;
	
	ParseCommandLine(cmdInfo);
	
	
	m_bStartupWithFile = !cmdInfo.m_strFileName.IsEmpty();
	if (cmdInfo.m_nShellCommand == CCommandLineInfo::AppRegister) {
		EnableShellOpen();
		RegisterShellFileTypes(TRUE);
		ProcessShellCommand(cmdInfo);
		return FALSE;
	}

	
	BOOL bDone = MakeSingleInstance();
	if (bDone) {
		
		return FALSE;
	}

	if (cmdInfo.m_strFileName.IsEmpty()) {
		cmdInfo.m_nShellCommand = CCommandLineInfo::FileNothing;
	}
	

	CAmdEdt_LanguageMgr::Initialize();
	
	
	
	
	
	












	m_bDeferShowOnFirstWindowPlacementLoad = TRUE;

	
	CMainFrame* pMainFrame = new CMainFrame;
	if (!pMainFrame || !pMainFrame->LoadFrame(IDR_MAINFRAME))
	{
		delete pMainFrame;
		return FALSE;
	}

	m_pMainWnd = pMainFrame;
	m_hMouseHook = ::SetWindowsHookExW(WH_MOUSE, _AmdHideFloatPaneMouseProc,
		NULL, ::GetCurrentThreadId());

	
	
	
	m_pMainWnd->DragAcceptFiles();

	

	
	EnableShellOpen();
	RegisterShellFileTypes(TRUE);

	
	InitUIData();
	
	
	m_HistroyMgr.LoadHistoryAsync(m_pMainWnd);



	
	
	if (!ProcessShellCommand(cmdInfo)) {
	
		return FALSE;
	}
		

	
	
	
	

	

	
	
	
	
	
	if (pMainFrame->IsZoomed() || m_nCmdShow == SW_SHOWMAXIMIZED) {
		pMainFrame->ShowWindow(SW_SHOWMAXIMIZED);
	} else {
		pMainFrame->ShowWindow(m_nCmdShow);
	}
	pMainFrame->UpdateWindow();
	
	pMainFrame->RepaintTitleBarIfPending();

	
	
	
	
	
	
	{
		wchar_t testBuf[8] = { 0 };
		const bool bTestHost =
			::GetEnvironmentVariableW(L"ARKOPDF_PLUGIN_TEST", testBuf, 8) > 0;
#ifdef _DEBUG
		const bool bAllowOpen = true;
#else
		const bool bAllowOpen = bTestHost;
#endif
		wchar_t wantBuf[256] = { 0 };
		if (bAllowOpen && ::GetEnvironmentVariableW(L"ARKOPDF_PLUGIN_OPEN", wantBuf, 255) > 0)
		{
			
			
			
			if (bTestHost)
			{
				for (int i = 0; i < 50 && pMainFrame->GetCurActiveAmdView() == NULL; ++i)
				{
					MSG msg;
					while (::PeekMessageW(&msg, NULL, 0, 0, PM_REMOVE))
					{
						::TranslateMessage(&msg);
						::DispatchMessageW(&msg);
					}
					::Sleep(100);
				}
				amdplugin::LogText(
					pMainFrame->GetCurActiveAmdView() != NULL
						? CString(L"[plugin-test] document view active")
						: CString(L"[plugin-test] document view NOT active"));
			}

			const CString want(wantBuf);
			CAmdEdt_PluginRegistry& reg = CAmdEdt_PluginRegistry::Get();
			bool bInvoked = false;
			for (int k = 0; k < reg.CountToolButtons(-1) && !bInvoked; ++k)
			{
				AmdToolBtnItem item;
				if (!reg.GetToolButton(-1, k, &item)) continue;
				if (item.name.Find(want) < 0 && item.title.Find(want) < 0) continue;
				reg.InvokeByHandle(item.handle, NULL);
				bInvoked = true;
			}
			
			for (int e = 0; e < reg.CountFloatingEntries() && !bInvoked; ++e)
			{
				AmdFloatEntryItem entry;
				if (!reg.GetFloatingEntry(e, &entry)) continue;
				for (size_t i = 0; i < entry.items.size(); ++i)
				{
					const AmdFloatItem& it = entry.items[i];
					if (it.name.Find(want) < 0 && it.title.Find(want) < 0) continue;
					reg.InvokeByHandle(it.handle, NULL);
					bInvoked = true;
					break;
				}
			}
			if (!bInvoked)
				amdplugin::LogText(CString(L"[plugin-test] no entry matched: ") + want);
			else
				amdplugin::LogText(CString(L"[plugin-test] invoked entry: ") + want);
		}
	}

	if (HasLicense()) {
		CMainFrame* pFrm = (CMainFrame*)m_pMainWnd;
		if (pFrm) {
			pFrm->OnHasLicense();
		}
	}

	m_pStartupEventThread = ::AfxBeginThread(_DoStartupEventThreadProc, this);
	return TRUE;
}

BOOL CAmindPDFApp::OnIdle(LONG lCount)
{
	







	softshadow::Tick();
	return CWinAppEx::OnIdle(lCount);
}


int CAmindPDFApp::ExitInstance()
{
	if (m_hMouseHook) {
		::UnhookWindowsHookEx(m_hMouseHook);
		m_hMouseHook = NULL;
	}
	

















	amdplugin::SpawnRelauncherIfPending();

	if (m_hMutexForSingleApp) {
		ReleaseMutex(m_hMutexForSingleApp);
	}
	CSkinMgr::Free();
	m_HistroyMgr.SaveHistory();
	if (m_pFontMapper) {
		delete m_pFontMapper;
		m_pFontMapper = NULL;
	}
	if (m_fontDialog.GetSafeHandle()) {
		m_fontDialog.DeleteObject();
	}
	if (m_pLicenseMgr) {
		delete m_pLicenseMgr;
	}
	if (m_pProvider) {
		DestroyArkoProvider(m_pProvider);
		m_pProvider = NULL;
	}
	UnInitApp();
	PDF_UnLoadSDK();
	
	if (m_pQueryLicenseThread) {
		WaitForSingleObject(m_pQueryLicenseThread->m_hThread, IGNORE);
		TerminateThread(m_pQueryLicenseThread->m_hThread, 0);
		m_pQueryLicenseThread = NULL;
	}
	
	if (m_pStartupEventThread) {
		WaitForSingleObject(m_pStartupEventThread->m_hThread, IGNORE);
		TerminateThread(m_pStartupEventThread->m_hThread, 0);
		m_pStartupEventThread = NULL;
	}
	
	
	return CWinAppEx::ExitInstance();
}
BOOL CAmindPDFApp::OnDDECommand(LPTSTR lpszCommand)
{
	
	
	::AllowSetForegroundWindow(ASFW_ANY);

	
	BOOL bRet = CWinApp::OnDDECommand(lpszCommand);

	
	if (bRet && m_pMainWnd != NULL)
	{
		if (m_pMainWnd->IsIconic())
		{
			m_pMainWnd->ShowWindow(SW_RESTORE);
		}
		else if (m_pMainWnd->IsZoomed())
		{
			m_pMainWnd->ShowWindow(SW_SHOWMAXIMIZED);
		}
		else
		{
			m_pMainWnd->ShowWindow(SW_SHOW);
		}

		
		m_pMainWnd->SetForegroundWindow();
	}

	return bRet;
}
void CAmindPDFApp::GetCurDPIScale(float& xScale, float& yScale)
{
	HDC hDC = ::GetWindowDC(NULL);
	int logx = ::GetDeviceCaps(hDC, LOGPIXELSX);
	int logy = ::GetDeviceCaps(hDC, LOGPIXELSY);
	m_xScaleDPI = ((float)logx) / 96.f;
	m_yScaleDPI = ((float)logy) / 96.f;
	::ReleaseDC(NULL, hDC);
	xScale = m_xScaleDPI; yScale = m_yScaleDPI;
}
void CAmindPDFApp::GetScreenZoomFactor(float& xScreen, float& yScreen)
{
	







	xScreen = yScreen = 1.f;
	float fixed_screen_x = 1920.f;
	float fixed_screen_y = 1080.f;
	int x = ::GetSystemMetrics(SM_CXSCREEN);
	int y = ::GetSystemMetrics(SM_CYSCREEN);
	float zoom_x = 1.f;
	float zoom_y = 1.f;
	if (x > fixed_screen_x) {
		zoom_x = (float)x / (float)fixed_screen_x;
	}
	if (y > fixed_screen_y) {
		zoom_y = (float)y / (float)fixed_screen_y;
	}
	xScreen = zoom_x;
	yScreen = zoom_y;
}





void CAmindPDFApp::OnAppAbout()
{
	CAboutDlg aboutDlg;
	aboutDlg.DoModal();
}



void CAmindPDFApp::PreLoadState()
{
	BOOL bNameValid;
	CString strName;
	bNameValid = strName.LoadString(IDS_EDIT_MENU);
	ASSERT(bNameValid);
	GetContextMenuManager()->AddMenu(strName, IDR_POPUP_EDIT);
}

void CAmindPDFApp::LoadCustomState()
{
}

void CAmindPDFApp::SaveCustomState()
{
}

DEVMODE * CAmindPDFApp::GetDefaultPrinterDevMode()
{
	return (PDEVMODE)::GlobalLock(m_hDevMode);
}
CString CAmindPDFApp::GetDefaultPrinterName()
{
	LPDEVNAMES pDevNames = (LPDEVNAMES)::GlobalLock(m_hDevNames);
	if (pDevNames) {
		CString csPrinrterName = (wchar_t *)pDevNames + pDevNames->wDeviceOffset;
		GlobalUnlock(pDevNames);
		return csPrinrterName;
	}
	return L"";
}

void CAmindPDFApp::DoBuyNow()
{

	{
		
		
		
		
		
		CString strQuery;
		const CString strEmail = GetLicenseMgr()->GetUser();
		if (!strEmail.IsEmpty()) {
			strQuery = L"?email=" + AmdUrlEncode(strEmail);
		}
		ShellExecuteW(NULL, L"open",
			CAmdEdt_LanguageMgr::BuildSiteUrl(_T("/pricing"),
				strQuery.IsEmpty() ? (LPCTSTR)NULL : (LPCTSTR)strQuery),
			NULL, NULL, SW_SHOW);
	}
	
}

void CAmindPDFApp::DoBuyNowCN()
{
}


BOOL CAmindPDFApp::IsAdmin()
{

	HANDLE    hToken;
	DWORD     dwStatus;
	DWORD     dwAccessMask;
	DWORD     dwAccessDesired;
	DWORD     dwACLSize;
	DWORD     dwStructureSize = sizeof(PRIVILEGE_SET);
	PACL      pACL = NULL;
	PSID      psidAdmin = NULL;
	BOOL      bReturn = FALSE;

	PRIVILEGE_SET       ps;
	GENERIC_MAPPING     GenericMapping;

	PSECURITY_DESCRIPTOR           psdAdmin = NULL;
	SID_IDENTIFIER_AUTHORITY       SystemSidAuthority = SECURITY_NT_AUTHORITY;

	__try {

		
		ImpersonateSelf(SecurityImpersonation);

		if (!OpenThreadToken(GetCurrentThread(), TOKEN_QUERY, FALSE, &hToken))
		{
			if (GetLastError() != ERROR_NO_TOKEN)
				__leave;
			
			
			if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &hToken))
				__leave;
		}

		if (!AllocateAndInitializeSid(&SystemSidAuthority, 2, SECURITY_BUILTIN_DOMAIN_RID,
			DOMAIN_ALIAS_RID_ADMINS, 0, 0, 0, 0, 0, 0, &psidAdmin))
			__leave;

		psdAdmin = LocalAlloc(LPTR, SECURITY_DESCRIPTOR_MIN_LENGTH);
		if (psdAdmin == NULL)
			__leave;

		if (!InitializeSecurityDescriptor(psdAdmin, SECURITY_DESCRIPTOR_REVISION))
			__leave;

		
		dwACLSize = sizeof(ACL) + sizeof(ACCESS_ALLOWED_ACE) + GetLengthSid(psidAdmin) - sizeof(DWORD);

		
		pACL = (PACL)LocalAlloc(LPTR, dwACLSize);
		if (pACL == NULL)
			__leave;

		
		if (!InitializeAcl(pACL, dwACLSize, ACL_REVISION2))
			__leave;

		dwAccessMask = ACCESS_READ | ACCESS_WRITE;

		
		if (!AddAccessAllowedAce(pACL, ACL_REVISION2, dwAccessMask, psidAdmin))
			__leave;

		
		if (!SetSecurityDescriptorDacl(psdAdmin, TRUE, pACL, FALSE))
			__leave;

		
		SetSecurityDescriptorGroup(psdAdmin, psidAdmin, FALSE);
		SetSecurityDescriptorOwner(psdAdmin, psidAdmin, FALSE);

		if (!IsValidSecurityDescriptor(psdAdmin))
			__leave;

		dwAccessDesired = ACCESS_READ;

		
		
		
		GenericMapping.GenericRead = ACCESS_READ;
		GenericMapping.GenericWrite = ACCESS_WRITE;
		GenericMapping.GenericExecute = 0;
		GenericMapping.GenericAll = ACCESS_READ | ACCESS_WRITE;

		if (!AccessCheck(psdAdmin, hToken, dwAccessDesired, &GenericMapping, &ps, &dwStructureSize,
			&dwStatus, &bReturn))
		{
			wprintf(L"AccessCheck() failed with error %lu\n", GetLastError());
			__leave;
		}
		RevertToSelf();
	}
	__finally {
		
		if (pACL)			LocalFree(pACL);
		if (psdAdmin)		LocalFree(psdAdmin);
		if (psidAdmin)	FreeSid(psidAdmin);
	}
	return bReturn;
}
BOOL CAmindPDFApp::RunAsUsual(LPCTSTR szCmd)
{
	wchar_t strFullPath[MAX_PATH];
	memset(strFullPath, 0, MAX_PATH * sizeof(wchar_t));
	::GetModuleFileName(NULL, strFullPath, MAX_PATH);
	HINSTANCE hInstace = ::ShellExecute(0, 
		L"",
		strFullPath,
		szCmd, 
		0, 
		SW_SHOWNORMAL);
	if ((INT_PTR)hInstace < 32)
	{
		return FALSE;
	}
	return TRUE;
}
BOOL CAmindPDFApp::RunAsAdmin(LPCTSTR csCmd, BOOL bOnlyCmdCall)
{
	
	DWORD dwVersion = GetVersion();
	DWORD dwWindowsMajorVersion = (DWORD)(LOBYTE(LOWORD(dwVersion)));

	if (dwWindowsMajorVersion >= 6)
	{
		if (!IsAdmin())
		{
			
			BOOL bexit;
			DWORD  dwEnableLUA = RegGetDword(HKEY_LOCAL_MACHINE, L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Policies\\System", L"EnableLUA", &bexit);
			if (bexit)
			{
				wchar_t strFullPath[MAX_PATH];
				memset(strFullPath, 0, MAX_PATH * sizeof(wchar_t));
				::GetModuleFileName(NULL, strFullPath, MAX_PATH);
				HINSTANCE hInstace = ::ShellExecute(0, 
					L"runas",
					strFullPath,
					csCmd, 
					0, 
					SW_SHOWNORMAL);
				if ((INT_PTR)hInstace < 32)
				{
					return FALSE;
				}
			}
			else
			{
				return FALSE;
			}
		}
		else if (bOnlyCmdCall)
		{
			return RunAsUsual(csCmd);
		}
	}
	else
	{
		if (!IsAdmin())
		{
			wchar_t strFullPath[MAX_PATH];
			memset(strFullPath, 0, MAX_PATH * sizeof(wchar_t));
			::GetModuleFileName(NULL, strFullPath, MAX_PATH);
			HINSTANCE hInstace = ::ShellExecute(0,
				L"runas",
				strFullPath,
				csCmd,
				0,
				SW_SHOWNORMAL);
			if ((INT_PTR)hInstace < 32)
			{
				return FALSE;
			}
		}
		else if (bOnlyCmdCall)
		{
			return RunAsUsual(csCmd);
		}
	}

	return TRUE;
	
}
BOOL IsWin8OrGreater()
{
	OSVERSIONINFO osinfo;
	osinfo.dwOSVersionInfoSize = sizeof(OSVERSIONINFO);

	if (!GetVersionEx(&osinfo)) return FALSE;

	DWORD dwPlatformId = osinfo.dwPlatformId;
	DWORD dwMinorVersion = osinfo.dwMinorVersion;
	DWORD dwMajorVersion = osinfo.dwMajorVersion;
	if (dwPlatformId == VER_PLATFORM_WIN32_NT)
	{
		
		if (dwMajorVersion > 6)
			return TRUE;
		else if (dwMajorVersion < 6)
			return FALSE;
		
		if (dwMinorVersion > 2)
			return TRUE;
		else if (dwMinorVersion < 2)
			return FALSE;
		return TRUE;
	}
	return FALSE;
}
BOOL   DeleteCurrentUserRegKey(LPCWSTR csKey, LPCWSTR csSubKey)
{
	CRegKey testReg;
	if (testReg.Open(HKEY_CURRENT_USER, csKey, KEY_ALL_ACCESS) == ERROR_SUCCESS)
	{
		testReg.DeleteSubKey(csSubKey);
		return TRUE;
	}
	return FALSE;
}
void  CAmindPDFApp::DelWin7UserChoiceReg(BOOL bRefreshDesktopIcon)
{
	if (IsWin8OrGreater()) return;
	DelUserChoiceReg(bRefreshDesktopIcon);
}
void  CAmindPDFApp::DelUserChoiceReg(BOOL bRefreshDesktopIcon)
{
	std::wstring wsFileAssocArray[] = { L".pdf" };

	int nLen = _countof(wsFileAssocArray);
	for (int i = 0; i < nLen; i++)
	{
		std::wstring wsUserChoiceExt = L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\FileExts\\";
		wsUserChoiceExt += wsFileAssocArray[i];

		DeleteCurrentUserRegKey(wsUserChoiceExt.c_str(), L"UserChoice");
	}
	
	if (bRefreshDesktopIcon) {
		SHChangeNotify(SHCNE_ASSOCCHANGED, SHCNF_IDLIST + SHCNF_FLUSH, 0, 0);
	}
}
BOOL CAmindPDFApp::CheckLoginOnOther(const CString& csKey)
{
	if (m_pLicenseMgr) {
		return m_pLicenseMgr->CheckLoginOnOther(csKey);
	}
	return 0;
}


void CAmindPDFApp::SetAlwaysShowViewBar(BOOL bAlways)
{
	CAmdEdt_RegisterMgr reg;
	reg.WriteProfileInt(L"ViewHistory", L"AlwaysShowFloatBar", bAlways);
	m_bShowFloatViewBarAlways = bAlways; 
}
struct _CmdID_Tool_MapItem{
	int m_nCmdID;
	CStringA m_csToolName;
	_CmdID_Tool_MapItem(int nID, const CStringA& cs) {
		m_nCmdID = nID;
		m_csToolName = cs;
	}
};
_CmdID_Tool_MapItem g_arrMaps[] = {
	{ID_MBTN_BASIC_SELECTTEXT, TNAME_SELECTTEXT},
	{ID_MBTN_SIGN_PLACESIGN, TNAME_PLACESIGN},
	{ID_MBTN_ANNOT_NOTE, TNAME_NOTE},
	{ID_MBTN_ANNOT_HILIGHT, TNAME_HIGHLIGHT},
	{ID_MBTN_ANNOT_UNDERLINE, TNAME_UNDERLINE},
	{ID_MBTN_ANNOT_STRIKEOUT, TNAME_STRIKEOUT},
	{ID_MBTN_ANNOT_REPLACE, TNAME_REPLACE},
	{ID_MBTN_ANNOT_CARET, TNAME_CARET},
	{ID_MBTN_ANNOT_SQUIGGLY, TNAME_SQUIGGLY},
	{ID_MBTN_ANNOT_PENCIL, TNAME_INK},
	{ID_MBTN_ANNOT_RUBBER, TNAME_ERASER},
	{ID_MBTN_ANNOT_STAMP, TNAME_STAMP},
	{ID_MBTN_ANNOT_ATTACHMENT, ""},
	{ID_MBTN_ANNOT_LINE, TNAME_LINE},
	{ID_MBTN_ANNOT_ARROW, TNAME_ARROW},
	{ID_MBTN_ANNOT_RECT, TNAME_RECTANGLE},
	{ID_MBTN_ANNOT_ECLLIPSE, TNAME_ELLIPSE},
	{ID_MBTN_ANNOT_POLYLINE, TNAME_POLYLINE},
	{ID_MBTN_ANNOT_POLYGON, TNAME_POLYGON},
	{ID_MBTN_ANNOT_DISTANCE, TNAME_DISTANCE},
	{ID_MBTN_ANNOT_PERIMETER, TNAME_PERIMETER},
	{ID_MBTN_ANNOT_AREA, TNAME_AREA},
	{ID_MBTN_ANNOT_TEXTBOX, TNAME_TEXTBOX},
	{ID_MBTN_ANNOT_TYPEWRITER, TNAME_TYPEWRITER},
	{ID_MBTN_ANNOT_CALLOUT, TNAME_CALLOUT},
	{ID_MBTN_ANNOT_CLOUDY, TNAME_CLOUDY},
	{ID_MBTN_PROTECT_SING, TNAME_PLACESIGN},
	{ID_MBTN_PROTECT_REDACTION, TNAME_REDACT},
	{ID_MBTN_PROTECT_DIGITALSIGN, TNAME_SIGNATURE}
};

BOOL CAmindPDFApp::DoUnCheckMainToolBtn(int nCmdID)
{
	iAmdEdt_Tool* pCurTool = GetCurTool();
	if (NULL == pCurTool) {
		return FALSE;
	}
	CStringA csToolName = pCurTool->GetName();
	int nMaps = sizeof(g_arrMaps) / sizeof(_CmdID_Tool_MapItem);
	for (int i = 0; i < nMaps; i++) {
		if (g_arrMaps[i].m_nCmdID == nCmdID){
			if (0 == csToolName.Compare(g_arrMaps[i].m_csToolName)) {
				this->SetCurTool(TNAME_HAND, TRUE);
				return FALSE;
			}
		}
	}
	return TRUE;
}
void CAmindPDFApp::RegisterPopbarToMainBtn(UINT uID, CWnd* pPopBar)
{
	CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();
	if (pMFrm) {
		pMFrm->RegisterPopbarToMainBtn(uID, pPopBar);
	}
}
BOOL CAmindPDFApp::EnableWindowRoundedCorners(HWND handle, WINDOW_CORNER_TYPE type)
{
	if (!m_pfDwmSetWindowAttribute)
		return FALSE;
	return DwmSetWindowAttribute(handle, 33, &type, sizeof(WINDOW_CORNER_TYPE));
}

BOOL CAmindPDFApp::SetWindowBorderColor(HWND hwnd, COLORREF clrBorder)
{
	if (!::IsWindow(hwnd)){
		ASSERT(FALSE);
		return FALSE;
	}

	if (clrBorder == (COLORREF)-1){
		clrBorder = 0xFFFFFFFF;
	}

	return DwmSetWindowAttribute(hwnd, 34, &clrBorder, sizeof(COLORREF));
}

BOOL CAmindPDFApp::IsHighContrast()
{
	HIGHCONTRAST hc;
	hc.cbSize = sizeof(HIGHCONTRAST);
	if (::SystemParametersInfo(SPI_GETHIGHCONTRAST, 0, &hc, 0))
		return (hc.dwFlags & HCF_HIGHCONTRASTON) != 0;
	return FALSE;
}




CAmdEdt_HistoryMgr::CAmdEdt_HistoryMgr()
{

}
CAmdEdt_HistoryMgr::~CAmdEdt_HistoryMgr()
{
	Clear();
}
void CAmdEdt_HistoryMgr::Clear()
{
	int nItems = CountItems();
	for (int i = 0; i < nItems; i++) {
		_FileHistoryItem* pItem = m_lsItems[i];
		if (pItem) {
			delete pItem;
		}
	}
	m_lsItems.RemoveAll();
}
#define MAX_HISTORY_ITEM_COUNT 20

namespace {




UINT AFX_CDECL _LoadHistoryThreadProc(LPVOID pParam)
{
	HWND hNotify = (HWND)pParam;
	CTypedPtrArray<CPtrArray, _FileHistoryItem*>* pItems =
		new CTypedPtrArray<CPtrArray, _FileHistoryItem*>();
	{
		CAmdEdt_RegisterMgr reg;
		int n = reg.GetKeyCounts(L"History");
		if (n > MAX_HISTORY_ITEM_COUNT) {
			n = MAX_HISTORY_ITEM_COUNT;
		}
		for (int i = 0; i < n; i++) {
			CString csSec;
			csSec.Format(L"History\\%d", i + 1);
			CString csFile = reg.GetProfileString(csSec, L"FilePath", L"");
			if (csFile.IsEmpty()) {
				continue;
			}
			int iPage = reg.GetProfileInt(csSec, L"Page", -1);
			int nMode = reg.GetProfileInt(csSec, L"ShowMode", 0);
			int nFacing = reg.GetProfileInt(csSec, L"Facing", 1);
			float x = _wtof(reg.GetProfileString(csSec, L"PosX", L"0"));
			float y = _wtof(reg.GetProfileString(csSec, L"PosY", L"0"));
			float z = _wtof(reg.GetProfileString(csSec, L"Scale", L"100"));
			pItems->Add(new _FileHistoryItem(csFile, iPage, nMode, nFacing, x, y, z));
		}
	}
	if (!::PostMessage(hNotify, WM_AMD_HISTORY_LOADED, 0, (LPARAM)pItems)) {
		for (int i = 0; i < pItems->GetSize(); i++) {
			delete pItems->GetAt(i);
		}
		delete pItems;
	}
	return 0;
}
} 

void CAmdEdt_HistoryMgr::LoadHistory()
{
	Clear();
	CAmdEdt_RegisterMgr reg;
	int n = reg.GetKeyCounts(L"History");
	if (n > MAX_HISTORY_ITEM_COUNT) {
		n = MAX_HISTORY_ITEM_COUNT;
	}
	for (int i = 0; i < n; i++) {
		CString csSec;
		csSec.Format(L"History\\%d", i + 1);
		CString csFile = reg.GetProfileString(csSec, L"FilePath", L"");
		if (csFile.IsEmpty()) {
			continue;
		}
		int iPage = reg.GetProfileInt(csSec, L"Page", -1);
		int nMode = reg.GetProfileInt(csSec, L"ShowMode", 0);
		int nFacing = reg.GetProfileInt(csSec, L"Facing", 1);
		CString csX = reg.GetProfileString(csSec, L"PosX", L"0");
		float x = _wtof(csX);
		CString csY = reg.GetProfileString(csSec, L"PosY", L"0");
		float y = _wtof(csY);
		CString csScale = reg.GetProfileString(csSec, L"Scale", L"100");
		float z = _wtof(csScale);
		_FileHistoryItem* pNewItem = new _FileHistoryItem(csFile, iPage, nMode, nFacing, x, y, z);
		m_lsItems.Add(pNewItem);
		
	}
}
void CAmdEdt_HistoryMgr::LoadHistoryAsync(CWnd* pNotify)
{
	if (pNotify == NULL || pNotify->GetSafeHwnd() == NULL) {
		LoadHistory();   
		m_bLoadDone = 1;
		return;
	}
	CWinThread* pThread = ::AfxBeginThread(_LoadHistoryThreadProc, (LPVOID)pNotify->GetSafeHwnd());
	if (pThread == NULL) {
		
		LoadHistory();
		m_bLoadDone = 1;
	}
}

void CAmdEdt_HistoryMgr::AdoptLoadedHistory(CTypedPtrArray<CPtrArray, _FileHistoryItem*>* pItems)
{
	if (pItems != NULL) {
		
		
		for (int i = 0; i < pItems->GetSize(); i++) {
			_FileHistoryItem* pNew = pItems->GetAt(i);
			if (pNew == NULL) {
				continue;
			}
			BOOL bDup = FALSE;
			for (int j = 0; j < m_lsItems.GetSize(); j++) {
				_FileHistoryItem* pOld = m_lsItems.GetAt(j);
				if (pOld != NULL && pOld->m_csFile.CompareNoCase(pNew->m_csFile) == 0) {
					bDup = TRUE;
					break;
				}
			}
			if (bDup) {
				delete pNew;
				continue;
			}
			m_lsItems.Add(pNew);
		}
		pItems->RemoveAll();
		delete pItems;
	}
	m_bLoadDone = 1;
}

void CAmdEdt_HistoryMgr::SaveHistory()
{
	
	if (!IsHistoryLoadDone()) {
		return;
	}
	CAmdEdt_RegisterMgr reg;
	reg.RemoveSection(L"History");
	int nItems = CountItems();
	if (nItems > MAX_HISTORY_ITEM_COUNT) {
		nItems = MAX_HISTORY_ITEM_COUNT;
	}
	for (int i = 0; i < nItems; i++) {
		_FileHistoryItem* pItem = m_lsItems[i];
		if (pItem) {
			CString csSec;
			csSec.Format(L"History\\%d", i + 1);
			reg.WriteProfileString(csSec, L"FilePath", pItem->m_csFile);
			reg.WriteProfileInt(csSec, L"Page", pItem->m_iPage);
			reg.WriteProfileInt(csSec, L"ShowMode", pItem->m_ShowMode);
			reg.WriteProfileInt(csSec, L"Facing", pItem->m_nFacing);
			CString csX;
			csX.Format(L"%4f", pItem->m_fPosX);
			reg.WriteProfileString(csSec, L"PosX", csX);
			CString csY;
			csY.Format(L"%4f", pItem->m_fPosY);
			reg.WriteProfileString(csSec, L"PosY", csY);
			CString csZ;
			csZ.Format(L"%4f", pItem->m_fScale);
			reg.WriteProfileString(csSec, L"Scale", csZ);
		}
	}
}
void CAmdEdt_HistoryMgr::AddHistory(const _FileHistoryItem& new_tem)
{
	int nItems = CountItems();
	for (int i = 0; i < nItems; i++) {
		_FileHistoryItem* pItem = m_lsItems[i];
		if (pItem && 0 == pItem->m_csFile.Compare(new_tem.m_csFile)) {
			m_lsItems.RemoveAt(i);
			delete pItem;
			break;
		}
	}
	_FileHistoryItem* pNewItem = new _FileHistoryItem(new_tem.m_csFile, new_tem.m_iPage, 
		new_tem.m_ShowMode, new_tem.m_nFacing,
		new_tem.m_fPosX, new_tem.m_fPosY, new_tem.m_fScale);
	m_lsItems.InsertAt(0, pNewItem);
}
int CAmdEdt_HistoryMgr::CountItems()
{
	return m_lsItems.GetSize();
}
_FileHistoryItem* CAmdEdt_HistoryMgr::GetItem(int index)
{
	int nItems = CountItems();
	if (index < 0 || index >= nItems) {
		return NULL;
	}
	return m_lsItems[index];
}
void CAmdEdt_HistoryMgr::RemoveItem(int index)
{
	int nItems = CountItems();
	if (index < 0 || index >= nItems) {
		return;
	}
	_FileHistoryItem* pItem = GetItem(index);
	if (pItem) {
		delete pItem;
	}
	m_lsItems.RemoveAt(index);
}

_FileHistoryItem* CAmdEdt_HistoryMgr::FindItem(const CString& csFile)
{
	int nItems = CountItems();
	for (int i = 0; i < nItems; i++) {
		_FileHistoryItem* pItem = m_lsItems[i];
		if (pItem && 0 == pItem->m_csFile.Compare(csFile)) {
			return pItem;
		}
	}
	return NULL;
}


BOOL CAmindPDFApp::DwmSetWindowAttribute(HWND hwnd, DWORD dwAttribute, LPCVOID pvAttribute, DWORD cbAttribute)
{
	if (m_pfDwmSetWindowAttribute == NULL)
	{
		return FALSE;
	}
	HRESULT hres = (*m_pfDwmSetWindowAttribute)(hwnd, dwAttribute, pvAttribute, cbAttribute);
	return hres == S_OK;
}

