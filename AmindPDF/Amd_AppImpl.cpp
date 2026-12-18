#include "pch.h"
#include "AmindPDF.h"
#include "arkopdf/Provider.h"
#include "AmindPDFDoc.h"
#include "internalSDK/iAmdEdt_Tool.h"
#include "internalSDK/iAmdEdt_Module.h"
#include "internalSDK/iAmdEdt_Handlers.h"
#include "internalSDK/iAmdEdt_Ocr.h"
#include "internalSDK/iAmdEdt_Component.h"
#include <shellapi.h>
#include <bcrypt.h>
#include <winhttp.h>
#include <ws2tcpip.h>
#include <afxcmn.h>
#include <process.h>
#include "Plugin/plugin_trust.h"
#include "Plugin/plugin_manifest.h"
#pragma comment(lib, "bcrypt.lib")
#pragma comment(lib, "winhttp.lib")
#include "ocr_local/LocalOcr.h"
#include "ocr_local/WinOcrEngine.h"
#include "Tool_Hand.h"
#include "Amd_FontMapper.h"
#include "ChildFrm.h"
#include "MainFrm.h"
#include "AmindPDFView.h"
#include "WXLogingDlg.h"
#include "arkopdf/Log.h"

#include "online/online.h"
#include "ExternalModule/json/include/json/json.h"

#include "Amd_Language.h"
#include "agent/agent_export_doc.h"
#include "watermarksettinDlg.h"


#include "Plugin/plugin_loader.h"
#include "Plugin/plugin_registry.h"          
#include "internalSDK/iAmdEdt_Panel.h"       
#include "internalSDK/iAmdEdt_UiEntry.h"      
#include "toolpane/floatbars.h"               
#include "internalSDK/iAmdEdt_Skin.h"        
#include "internalSDK/iAmdEdt_DlgWidgets.h"  
#include "Plugin/plugin_widgets.h"           
#include "Plugin/plugin_draw.h"               
#include "SkinMgr/SkinMgr.h"                 



void CAmindPDFApp::InitApp()
{
	m_pCurTool = NULL;

	for (int i = 0; i < ANNOT_TYPE_APK; i++){
		m_lsAnnotCurColors[i] = (unsigned int)-1;
	}
}
void CAmindPDFApp::UnInitApp(){
	
	amdplugin::UnloadAll();

	int nModules = m_arrModules.GetSize();
	for (int i = 0; i < nModules; i++) {
		iAmdEdt_Module* p = m_arrModules[i];
 		p->Exit();
	}
	m_arrModules.RemoveAll();

	if (m_pHandTool) {
		m_pHandTool->Destroy();
		delete m_pHandTool;
		m_pHandTool = NULL;
	}
	if (m_pMousePointHandlerMgr) {
		delete m_pMousePointHandlerMgr;
		m_pMousePointHandlerMgr = NULL;
	}
	
	CWatermarkPreview::UnregisterPreview();

	m_arrDocumentEvents.RemoveAll();
	m_arrMoutsePointHandlers.RemoveAll();
	m_arrPageEvents.RemoveAll();
	m_arrPPOEvents.RemoveAll();
	m_arrTools.RemoveAll();
	m_arrAppEvents.RemoveAll();
	m_arrSelectionHandlers.RemoveAll();
	m_pCurTool = NULL;
}




int CAmindPDFApp::RegisterNavPanel(const iAmdEdt_PanelDesc* pDesc)
{
	return CAmdEdt_PluginRegistry::Get().RegisterNavPanel(pDesc);
}

int CAmindPDFApp::UnregisterNavPanel(const char* pszName)
{
	return CAmdEdt_PluginRegistry::Get().UnregisterNavPanelByName(pszName);
}




int CAmindPDFApp::RegisterToolButton(const iAmdEdt_ToolBtnDesc* pDesc)
{
	return CAmdEdt_PluginRegistry::Get().RegisterToolButton(pDesc);
}

int CAmindPDFApp::UnregisterToolButton(const char* pszName)
{
	return CAmdEdt_PluginRegistry::Get().UnregisterToolButton(pszName);
}

int CAmindPDFApp::RegisterToolGroup(const iAmdEdt_ToolGroupDesc* pDesc)
{
	return CAmdEdt_PluginRegistry::Get().RegisterToolGroup(pDesc);
}

int CAmindPDFApp::UnregisterToolGroup(const char* pszName)
{
	return CAmdEdt_PluginRegistry::Get().UnregisterToolGroup(pszName);
}

int CAmindPDFApp::RegisterMenuItem(const iAmdEdt_MenuItemDesc* pDesc)
{
	return CAmdEdt_PluginRegistry::Get().RegisterMenuItem(pDesc);
}

int CAmindPDFApp::UnregisterMenuItem(const char* pszName)
{
	return CAmdEdt_PluginRegistry::Get().UnregisterMenuItem(pszName);
}





int CAmindPDFApp::RegisterFloatingEntry(const iAmdEdt_FloatEntryDesc* pDesc)
{
	const int h = CAmdEdt_PluginRegistry::Get().RegisterFloatingEntry(pDesc);
	if (h > 0)
	{
		amdfloatbars::SyncToMainFrame();
	}
	return h;
}

int CAmindPDFApp::UnregisterFloatingEntry(const char* pszName)
{
	const int ok = CAmdEdt_PluginRegistry::Get().UnregisterFloatingEntry(pszName);
	if (ok > 0)
	{
		amdfloatbars::SyncToMainFrame();
	}
	return ok;
}







void CAmindPDFApp::GetSkinValues(iAmdEdt_SkinValues* pOut)
{
	if (pOut == NULL)
		return;
	
	
	
	if (pOut->structSize != sizeof(iAmdEdt_SkinValues))
		return;
	CSkinMgr* pSkin = CSkinMgr::Get();
	if (pSkin == NULL)
	{
		
		memset(pOut, 0, sizeof(*pOut));
		pOut->structSize   = sizeof(iAmdEdt_SkinValues);
		pOut->dpiScaleX    = 1.0f;
		pOut->dpiScaleY    = 1.0f;
		pOut->clrDlgBg     = RGB(240, 240, 240);
		pOut->clrBlockBg   = RGB(240, 240, 240);
		pOut->clrBlockBorder = RGB(215, 215, 215);
		pOut->clrText      = RGB(60, 60, 60);
		pOut->clrTextCold  = RGB(140, 140, 140);
		pOut->clrAccent    = RGB(116, 121, 255);
		pOut->clrAccentText = RGB(255, 255, 255);
		pOut->clrFieldBg   = RGB(255, 255, 255);
		pOut->clrFieldBorder = RGB(215, 215, 215);
		pOut->clrFieldText = RGB(60, 60, 60);
		pOut->clrBtnBg     = RGB(255, 255, 255);
		pOut->clrBtnText   = RGB(60, 60, 60);
		pOut->clrTitle     = RGB(61, 61, 61);
		pOut->clrCloseBtn  = RGB(140, 140, 157);
		pOut->clrCloseBtnHov = RGB(61, 61, 61);
		pOut->clrCloseBtnBgHov = RGB(240, 240, 240);
		pOut->fontFamily   = L"Microsoft YaHei UI";
		pOut->fontSizeBody = 9.0f;
		pOut->fontSizeSmall = 8.0f;
		pOut->fontSizeTitle = 10.0f;
		pOut->fontSizeBtn  = 10.0f;
		pOut->fontSizeField = 9.0f;
		pOut->rowHeight    = 22;
		pOut->cornerRadius = 4;
		pOut->groupPadding = 6;
		return;
	}

	memset(pOut, 0, sizeof(*pOut));
	pOut->structSize = sizeof(iAmdEdt_SkinValues);

	float sx = 1.0f, sy = 1.0f;
	GetCurDPIScale(sx, sy);
	pOut->dpiScaleX = sx;
	pOut->dpiScaleY = sy;

	pOut->clrDlgBg         = pSkin->m_clrDlgBg.ToCOLORREF();
	pOut->clrBlockBg       = pSkin->m_clrDlgBlockBg.ToCOLORREF();
	pOut->clrBlockBorder   = pSkin->m_clrDlgBlockBorder.ToCOLORREF();
	pOut->clrSep           = pSkin->m_clrDlgSep.ToCOLORREF();
	pOut->clrText          = pSkin->m_clrDlgEditText.ToCOLORREF();
	pOut->clrTextCold      = pSkin->m_clrDlgEditTextCold.ToCOLORREF();
	pOut->clrAccent        = pSkin->m_clrDlgBtnOk.ToCOLORREF();
	pOut->clrAccentText    = pSkin->m_clrDlgBtnOkText.ToCOLORREF();
	pOut->clrFieldBg       = pSkin->m_clrDlgCmbBg.ToCOLORREF();
	pOut->clrFieldBorder   = pSkin->m_clrDlgCmbBorder.ToCOLORREF();
	pOut->clrFieldBorderHov = pSkin->m_clrDlgCmbBorderHov.ToCOLORREF();
	pOut->clrFieldText     = pSkin->m_clrDlgCmbText.ToCOLORREF();
	pOut->clrBtnBg         = pSkin->m_clrDlgBtnCancel.ToCOLORREF();
	pOut->clrBtnBgHover    = pSkin->m_clrDlgBtnCancelHov.ToCOLORREF();
	pOut->clrBtnText       = pSkin->m_clrDlgBtnCancelText.ToCOLORREF();
	pOut->clrBtnTextCold   = pSkin->m_clrDlgBtnCancelTextDisable.ToCOLORREF();
	pOut->clrTitle         = pSkin->m_clrText61.ToCOLORREF();
	pOut->clrCloseBtn      = pSkin->m_clrDlgCloseBtn.ToCOLORREF();
	pOut->clrCloseBtnHov   = pSkin->m_clrDlgCloseBtnHov.ToCOLORREF();
	
	pOut->clrCloseBtnBgHov = RGB(240, 240, 240);

	
	
	pOut->fontFamily = (LPCWSTR)pSkin->m_csFontMain;

	
	pOut->fontSizeBody  = pSkin->m_fDlgEditFontSize;
	pOut->fontSizeSmall = pSkin->m_fDlgCmbItemTextFontSize;
	pOut->fontSizeTitle = pSkin->m_nDlgTitleFontSize;
	pOut->fontSizeBtn   = pSkin->m_fDlgBtnOKFontSize;
	pOut->fontSizeField = pSkin->m_fDlgEditFontSize;

	
	
	pOut->cornerRadius = 4;
	pOut->rowHeight    = 22;
	pOut->groupPadding = 6;
}



void CAmindPDFApp::GetDlgWidgets(iAmdEdt_DlgWidgets* pOut)
{
	if (pOut == NULL)
		return;
	
	if (pOut->structSize != sizeof(iAmdEdt_DlgWidgets))
		return;
	CAmdEdt_PluginWidgets::Get().FillTable(pOut);
}





void CAmindPDFApp::GetDrawApi(iAmdEdt_Draw* pOut)
{
	if (pOut == NULL)
		return;
	
	if (pOut->structSize != sizeof(iAmdEdt_Draw))
		return;
	amddraw::FillTable(pOut);
}

iAmdEdt_Document* CAmindPDFApp::GetCurDoc(){
	














	
	CMainFrame * pMain = (CMainFrame*)m_pMainWnd;
	if (m_pMainWnd != NULL && pMain->GetCurActiveAmdView()) {
		return (iAmdEdt_Document*)pMain->GetCurActiveAmdView()->GetDocument();
	}
	
	
	
	return NULL;
}
iAmdEdt_Document* CAmindPDFApp::OpenMemDoc(IPDF_Document* pPDDoc, const wchar_t* szTitle, int nFlags)
{
	if (NULL == pPDDoc) {
		return NULL;
	}
	POSITION pos = GetFirstDocTemplatePosition();
	while (pos) {
		CDocTemplate* pDocTempl = GetNextDocTemplate(pos);
		if (pDocTempl && pDocTempl->IsKindOf(RUNTIME_CLASS(CAmdEdt_MultiDocTemplate))) {
			CAmdEdt_MultiDocTemplate* p = (CAmdEdt_MultiDocTemplate*)pDocTempl;
			CDocument* pDocument = p->OpenMemPDFDoc(pPDDoc, szTitle, nFlags);
			return (CAmindPDFDoc*)pDocument;
		}
	}
	return NULL;
}
iAmdEdt_Document* CAmindPDFApp::CreateBlankDoc(float width, float height, int nPages, const wchar_t* szTitle)
{
	IPDF_Document* pPDDoc = PDSDK_NewDocument();
	if (NULL == pPDDoc) {
		return NULL;
	}
	pPDDoc->NewBlankDoc(width, height, nPages);
	iAmdEdt_Document* pAmdDoc = OpenMemDoc(pPDDoc, szTitle);
	if (pAmdDoc) {
		pAmdDoc->SetChanged(TRUE);
	}
	else {
		PDSDK_ReleaseDocument(pPDDoc);
	}
	return pAmdDoc;
}

iAmdEdt_Document* CAmindPDFApp::OpenPDF(LPCWSTR lpszFile)
{
	
	return (CAmindPDFDoc*)this->OpenDocumentFile(lpszFile);
}

void CAmindPDFApp::AddTool(iAmdEdt_Tool* pTool){
	m_arrTools.Add(pTool);
}
iAmdEdt_Tool* CAmindPDFApp::GetCurTool(){
	return m_pCurTool;
}
void CAmindPDFApp::SetCurTool(iAmdEdt_Tool* pTool, BOOL bPersistant){
	iAmdEdt_Tool* pOldTool = m_pCurTool;
	
	if (pOldTool == pTool) {
		return;
	}
	if (pOldTool) {
		m_pCurTool = NULL; 
		pOldTool->OnDeactivate(pTool);
	}

	m_pCurTool = pTool;
	m_pCurTool->OnActivate(bPersistant);
}



void CAmindPDFApp::SetCurTool(const char* pszToolName, BOOL bPersistant){
	
	iAmdEdt_Tool* pTool = GetTool(pszToolName);
	if (pTool) {
		SetCurTool(pTool, bPersistant);
	}
}
iAmdEdt_Tool* CAmindPDFApp::GetTool(const char* pszToolName){
	int n = m_arrTools.GetSize();
	for (int i = 0; i < n; i++) {
		iAmdEdt_Tool* pTool = m_arrTools[i];
		const char* pName = pTool->GetName();
		if (0 == strcmp(pszToolName, pName)) {
			return pTool;
		}
	}
	return NULL;
}


void CAmindPDFApp::RegisterPPOEvent(iAmdEdt_PPOEvent* pEvent){
	m_arrPPOEvents.Add(pEvent);
}
int CAmindPDFApp::GetPPOEventCount(){
	return m_arrPPOEvents.GetSize();
}
iAmdEdt_PPOEvent* CAmindPDFApp::GetPPOEvent(int iEvent){
	return m_arrPPOEvents[iEvent];
}
void CAmindPDFApp::RemovePPOEvent(iAmdEdt_PPOEvent* pEvent)
{
	int nEvents = m_arrPPOEvents.GetSize();
	for (int i = 0; i < nEvents; i++) {
		iAmdEdt_PPOEvent* p = m_arrPPOEvents[i];
		if (p == pEvent) {
			m_arrPPOEvents.RemoveAt(i);
			break;
		}
	}
}

void CAmindPDFApp::RegisterPageEvent(iAmdEdt_PageEvent* pEvent){
	m_arrPageEvents.Add(pEvent);
}
int CAmindPDFApp::GetPageEventCount(){
	return m_arrPageEvents.GetSize();
}
iAmdEdt_PageEvent* CAmindPDFApp::GetPageEvent(int iEvent){
	return m_arrPageEvents.GetAt(iEvent);
}
void CAmindPDFApp::RemovePageEvent(iAmdEdt_PageEvent* pEvent)
{
	int nEvents = m_arrPageEvents.GetSize();
	for (int i = 0; i < nEvents; i++) {
		iAmdEdt_PageEvent* p = m_arrPageEvents[i];
		if (p == pEvent) {
			m_arrPageEvents.RemoveAt(i);
			break;
		}
	}
}

void CAmindPDFApp::RegisterDocumentEvent(iAmdEdt_DocumentEvent* pEvent){
	m_arrDocumentEvents.Add(pEvent);
}
int CAmindPDFApp::GetDocumentEventCount(){
	return m_arrDocumentEvents.GetSize();
}
iAmdEdt_DocumentEvent* CAmindPDFApp::GetDocumentEvent(int iEvent){
	return m_arrDocumentEvents.GetAt(iEvent);
}
void CAmindPDFApp::RemoveDcumentEvent(iAmdEdt_DocumentEvent* pEvent)
{
	int nEvents = m_arrDocumentEvents.GetSize();
	for (int i = 0; i < nEvents; i++) {
		iAmdEdt_DocumentEvent* p = m_arrDocumentEvents[i];
		if (p == pEvent) {
			m_arrDocumentEvents.RemoveAt(i);
			break;
		}
	}
}
void CAmindPDFApp::RemoveDocumentEvent(iAmdEdt_DocumentEvent* pEvent)
{
	RemoveDcumentEvent(pEvent);
}
void CAmindPDFApp::RemoveAppEvent(iAmdEdt_AppEvent* pEvent)
{
	int nEvents = m_arrAppEvents.GetSize();
	for (int i = 0; i < nEvents; i++) {
		if (m_arrAppEvents[i] == pEvent) { m_arrAppEvents.RemoveAt(i); break; }
	}
}
void CAmindPDFApp::RemoveTextFormatEvent(iAmdEdt_FormatEvent* pEvent)
{
	int nEvents = m_arrTextFormatEvents.GetSize();
	for (int i = 0; i < nEvents; i++) {
		if (m_arrTextFormatEvents[i] == pEvent) { m_arrTextFormatEvents.RemoveAt(i); break; }
	}
}
void CAmindPDFApp::RemoveAnnotHandler(iAmdEdt_AnnotHandler* pHandler)
{
	int nHandlers = m_arrAnnotHandlers.GetSize();
	for (int i = 0; i < nHandlers; i++) {
		if (m_arrAnnotHandlers[i] == pHandler) { m_arrAnnotHandlers.RemoveAt(i); break; }
	}
}
void CAmindPDFApp::RemovePlaceSignEvents(iAmdEdt_PlaceSignEvent* pEvent)
{
	int nEvents = m_arrPlaceSignEvents.GetSize();
	for (int i = 0; i < nEvents; i++) {
		if (m_arrPlaceSignEvents[i] == pEvent) { m_arrPlaceSignEvents.RemoveAt(i); break; }
	}
}


static int PluginOcrProviderAvailable(int provider)
{
	const bool windows = ocr::Probe().supported;
	const bool paddle = ocr::PaddleOcrAvailable();
	const bool cloud = ocr::CloudOcrAvailable();
	if (provider == AMDOCR_PADDLE)
		return paddle ? 1 : 0;
	if (provider == AMDOCR_WINDOWS)
		return windows ? 1 : 0;
	if (provider == AMDOCR_CLOUD)
		return cloud ? 1 : 0;
	return (windows || paddle || cloud) ? 1 : 0;
}

static int PluginOcrRecognizePage(IPDF_Document* doc, int page, int provider,
                                  iAmdEdt_OcrLineFn fn, void* user,
                                  wchar_t* err, int cchErr)
{
	if (err != NULL && cchErr > 0)
		err[0] = 0;
	if (provider == AMDOCR_AUTO) {
		
		const int pref = ocr::OcrProviderPreference();
		if (pref == AMDOCR_WINDOWS || pref == AMDOCR_PADDLE || pref == AMDOCR_CLOUD)
			provider = pref;
	}
	CStringA loginToken;
	if (theApp.GetLicenseMgr() != NULL)
		loginToken = theApp.GetLicenseMgr()->GetLoginTocken();
	const char* cloudToken = loginToken.IsEmpty() ? NULL : loginToken.GetString();

	CString csErr;
	bool ok = false;
	if (provider == AMDOCR_WINDOWS)
	{
		ok = ocr::RecognizePageText(doc, page, fn, user, csErr);
	}
	else if (provider == AMDOCR_PADDLE)
	{
		ok = ocr::RecognizePagePaddle(doc, page, fn, user, csErr);
	}
	else if (provider == AMDOCR_CLOUD)
	{
		ok = ocr::RecognizePageCloud(doc, page, cloudToken, fn, user, csErr);
	}
	else
	{
		
		if (ocr::Probe().supported)
			ok = ocr::RecognizePageText(doc, page, fn, user, csErr);
		if (!ok && ocr::PaddleOcrAvailable())
			ok = ocr::RecognizePagePaddle(doc, page, fn, user, csErr);
		if (!ok && ocr::CloudOcrAvailable())
			ok = ocr::RecognizePageCloud(doc, page, cloudToken, fn, user, csErr);
		if (!ok && csErr.IsEmpty())
			csErr = L"no OCR provider available";
	}
	if (!ok && err != NULL && cchErr > 0)
		wcsncpy_s(err, (size_t)cchErr, (LPCWSTR)csErr, _TRUNCATE);
	return ok ? 1 : 0;
}

void CAmindPDFApp::GetOcrInterface(iAmdEdt_Ocr* out)
{
	if (out == NULL)
		return;
	memset(out, 0, sizeof(*out));
	out->structSize = sizeof(*out);
	out->ProviderAvailable = &PluginOcrProviderAvailable;
	out->RecognizePage = &PluginOcrRecognizePage;
}


static CString WideFromUtf8(const char* text)
{
	if (text == NULL || text[0] == 0)
		return CString();
	const int count = ::MultiByteToWideChar(CP_UTF8, 0, text, -1, NULL, 0);
	if (count <= 0)
		return CString(text);
	CString out;
	::MultiByteToWideChar(CP_UTF8, 0, text, -1, out.GetBuffer(count), count);
	out.ReleaseBuffer();
	return out;
}

static CString ComponentEnvVar(const wchar_t* name)
{
	wchar_t buf[32768] = { 0 };
	const DWORD n = ::GetEnvironmentVariableW(name, buf, _countof(buf));
	return (n > 0 && n < _countof(buf)) ? CString(buf, n) : CString();
}

static CString ComponentRoot()
{
	
	
	return ocr::ComponentRootDir();
}

static CString ComponentCurrentDir(const CString& id)
{
	const CString root = ComponentRoot();
	return root.IsEmpty() ? CString() : root + L"\\" + id + L"\\current";
}

static bool ComponentPathExists(const CString& path)
{
	return !path.IsEmpty() && ::GetFileAttributesW(path) != INVALID_FILE_ATTRIBUTES;
}

static bool ReadComponentManifest(const CString& dir, CString* id, CString* version,
                                  CString* entry)
{
	const CString path = dir + L"\\component.json";
	FILE* f = _wfopen(path, L"rb");
	if (f == NULL)
		return false;
	std::string text;
	char buf[4096];
	size_t n = 0;
	while ((n = fread(buf, 1, sizeof(buf), f)) > 0)
		text.append(buf, n);
	fclose(f);

	Json::Value root;
	Json::Reader reader;
	if (!reader.parse(text, root))
		return false;
	*id = CString(root["id"].asString().c_str());
	*version = CString(root["version"].asString().c_str());
	*entry = CString(root["entry"].asString().c_str());
	return !id->IsEmpty() && !version->IsEmpty();
}

static void ParseVersion(const CString& text, int parts[4])
{
	memset(parts, 0, sizeof(int) * 4);
	swscanf_s(text.GetString(), L"%d.%d.%d.%d", &parts[0], &parts[1], &parts[2], &parts[3]);
}

static int CompareVersion(const CString& a, const CString& b)
{
	int va[4], vb[4];
	ParseVersion(a, va);
	ParseVersion(b, vb);
	for (int i = 0; i < 4; ++i) {
		if (va[i] != vb[i])
			return va[i] < vb[i] ? -1 : 1;
	}
	return 0;
}

static std::vector<wchar_t> DoubleNullPath(const CString& path)
{
	std::vector<wchar_t> buf(static_cast<size_t>(path.GetLength()) + 2, 0);
	memcpy(buf.data(), path.GetString(), static_cast<size_t>(path.GetLength()) * sizeof(wchar_t));
	return buf;
}

static bool DeleteComponentDir(const CString& dir)
{
	if (!ComponentPathExists(dir))
		return true;
	std::vector<wchar_t> from = DoubleNullPath(dir);
	SHFILEOPSTRUCTW op = {};
	op.wFunc = FO_DELETE;
	op.pFrom = from.data();
	op.fFlags = FOF_NOCONFIRMATION | FOF_SILENT | FOF_NOERRORUI;
	return ::SHFileOperationW(&op) == 0;
}

static bool CopyComponentContents(const CString& src, const CString& dst)
{
	std::vector<wchar_t> from = DoubleNullPath(src + L"\\*");
	std::vector<wchar_t> to = DoubleNullPath(dst);
	SHFILEOPSTRUCTW op = {};
	op.wFunc = FO_COPY;
	op.pFrom = from.data();
	op.pTo = to.data();
	op.fFlags = FOF_NOCONFIRMATION | FOF_SILENT | FOF_NOCONFIRMMKDIR | FOF_NOERRORUI;
	return ::SHFileOperationW(&op) == 0 && !op.fAnyOperationsAborted;
}

static CString MakeComponentTempDir()
{
	wchar_t temp[MAX_PATH] = { 0 };
	if (::GetTempPathW(MAX_PATH, temp) == 0)
		return CString();
	CString dir;
	dir.Format(L"%socr-comp-%lu", temp, ::GetCurrentProcessId());
	::CreateDirectoryW(dir, NULL);
	return dir;
}

static bool ExtractComponentZip(const CString& zip, const CString& dest)
{
	CString systemRoot = ComponentEnvVar(L"SystemRoot");
	if (systemRoot.IsEmpty())
		systemRoot = L"C:\\Windows";
	CString cmd;
	cmd.Format(L"\"%s\\System32\\tar.exe\" -xf \"%s\" -C \"%s\"", systemRoot.GetString(),
	           zip.GetString(), dest.GetString());
	std::vector<wchar_t> mutableCmd(static_cast<size_t>(cmd.GetLength()) + 1, 0);
	wcscpy_s(mutableCmd.data(), mutableCmd.size(), cmd.GetString());

	STARTUPINFOW si = {};
	si.cb = sizeof(si);
	si.dwFlags = STARTF_USESHOWWINDOW;
	si.wShowWindow = SW_HIDE;
	PROCESS_INFORMATION pi = {};
	if (!::CreateProcessW(NULL, mutableCmd.data(), NULL, NULL, FALSE, CREATE_NO_WINDOW, NULL,
	                      NULL, &si, &pi))
		return false;
	const DWORD wait = ::WaitForSingleObject(pi.hProcess, 120000);
	DWORD code = 1;
	::GetExitCodeProcess(pi.hProcess, &code);
	if (wait != WAIT_OBJECT_0)
		::TerminateProcess(pi.hProcess, 1);
	::CloseHandle(pi.hThread);
	::CloseHandle(pi.hProcess);
	return wait == WAIT_OBJECT_0 && code == 0;
}

static bool Sha256FileHex(const CString& path, CString& hex)
{
	hex.Empty();
	CFile f;
	if (!f.Open(path, CFile::modeRead | CFile::shareDenyNone))
		return false;
	const ULONGLONG len = f.GetLength();
	if (len == 0 || len > (256ull * 1024ull * 1024ull)) {
		f.Close();
		return false;
	}
	std::vector<unsigned char> data((size_t)len);
	f.Read(data.data(), (UINT)len);
	f.Close();

	BCRYPT_ALG_HANDLE hAlg = NULL;
	BCRYPT_HASH_HANDLE hHash = NULL;
	unsigned char hash[32] = { 0 };
	bool ok = false;
	if (BCryptOpenAlgorithmProvider(&hAlg, BCRYPT_SHA256_ALGORITHM, NULL, 0) >= 0 &&
	    BCryptCreateHash(hAlg, &hHash, NULL, 0, NULL, 0, 0) >= 0) {
		ok = BCryptHashData(hHash, data.data(), (ULONG)data.size(), 0) >= 0 &&
		     BCryptFinishHash(hHash, hash, sizeof(hash), 0) >= 0;
	}
	if (hHash != NULL) BCryptDestroyHash(hHash);
	if (hAlg != NULL) BCryptCloseAlgorithmProvider(hAlg, 0);
	if (!ok)
		return false;
	for (int i = 0; i < 32; ++i) {
		wchar_t b[3] = { 0 };
		swprintf_s(b, L"%02x", hash[i]);
		hex += b;
	}
	return true;
}

static bool ReadFileBytes(const CString& path, std::string& out)
{
	out.clear();
	FILE* f = _wfopen(path, L"rb");
	if (f == NULL)
		return false;
	char buf[8192];
	size_t n = 0;
	while ((n = fread(buf, 1, sizeof(buf), f)) > 0)
		out.append(buf, n);
	fclose(f);
	return true;
}

static bool IsHttpUrl(const CString& value)
{
	return value.Left(7).CompareNoCase(L"http://") == 0 ||
	       value.Left(8).CompareNoCase(L"https://") == 0;
}

struct ComponentProgressState
{
	volatile LONG percent = 0;
	volatile LONG stage = 0;   
	volatile LONG cancel = 0;
	volatile LONG done = 0;
};

class CComponentProgressWnd : public CWnd
{
public:
	ComponentProgressState* m_state = NULL;
	CStatic m_stage;
	CProgressCtrl m_bar;

	BOOL Create(ComponentProgressState* state, CWnd* parent)
	{
		m_state = state;
		const CString cls = AfxRegisterWndClass(
		    CS_HREDRAW | CS_VREDRAW, ::LoadCursor(NULL, IDC_ARROW),
		    (HBRUSH)::GetStockObject(WHITE_BRUSH), NULL);
		CRect rect(0, 0, 440, 140);
		if (!CWnd::CreateEx(WS_EX_TOPMOST | WS_EX_DLGMODALFRAME, cls, L"安装组件",
		                    WS_POPUP | WS_CAPTION | WS_SYSMENU | WS_VISIBLE, rect, parent,
		                    NULL))
			return FALSE;
		m_stage.Create(L"正在下载组件…", WS_CHILD | WS_VISIBLE | SS_LEFT,
		               CRect(16, 14, 424, 44), this);
		m_bar.Create(WS_CHILD | WS_VISIBLE | PBS_SMOOTH, CRect(16, 56, 424, 78), this, 1);
		m_bar.SetRange32(0, 100);
		CenterWindow(parent);
		return TRUE;
	}

	void SetState(int percent, const wchar_t* text)
	{
		if (GetSafeHwnd() == NULL)
			return;
		m_bar.SetPos(percent);
		m_stage.SetWindowText(text);
	}

	afx_msg void OnClose()
	{
		if (m_state != NULL)
			::InterlockedExchange(&m_state->cancel, 1);
		ShowWindow(SW_HIDE);
	}
	DECLARE_MESSAGE_MAP()
};

BEGIN_MESSAGE_MAP(CComponentProgressWnd, CWnd)
	ON_WM_CLOSE()
END_MESSAGE_MAP()

static bool ComponentDownloadFile(const CString& url, const CString& dest,
                                  ComponentProgressState* progress = NULL,
                                  LONG startPercent = 0, LONG endPercent = 100)
{
	if (!IsHttpUrl(url))
		return false;

	wchar_t host[512] = { 0 };
	wchar_t path[4096] = { 0 };
	URL_COMPONENTS uc = {};
	uc.dwStructSize = sizeof(uc);
	uc.lpszHostName = host;
	uc.dwHostNameLength = _countof(host);
	uc.lpszUrlPath = path;
	uc.dwUrlPathLength = _countof(path);
	if (!::WinHttpCrackUrl(url, 0, 0, &uc))
		return false;

	HINTERNET session = ::WinHttpOpen(L"ArkoPDF/1.0", WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY,
	                                  WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
	if (session == NULL)
		session = ::WinHttpOpen(L"ArkoPDF/1.0", WINHTTP_ACCESS_TYPE_DEFAULT_PROXY,
		                        WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
	if (session == NULL)
		return false;
	::WinHttpSetTimeouts(session, 10000, 10000, 30000, 60000);

	
	
	const bool https = url.Left(6).CompareNoCase(L"https:") == 0;
	const INTERNET_PORT port =
	    uc.nPort != 0 ? uc.nPort
	                  : (https ? INTERNET_DEFAULT_HTTPS_PORT : INTERNET_DEFAULT_HTTP_PORT);
	HINTERNET connect = ::WinHttpConnect(session, host, port, 0);
	const DWORD flags = https ? WINHTTP_FLAG_SECURE : 0;
	HINTERNET request = connect
	                        ? ::WinHttpOpenRequest(connect, L"GET", path, NULL,
	                                               WINHTTP_NO_REFERER,
	                                               WINHTTP_DEFAULT_ACCEPT_TYPES, flags)
	                        : NULL;

	bool ok = false;
	FILE* f = NULL;
	DWORD status = 0;
	std::string failBody;
	if (request != NULL &&
	    ::WinHttpSendRequest(request, WINHTTP_NO_ADDITIONAL_HEADERS, 0,
	                         WINHTTP_NO_REQUEST_DATA, 0, 0, 0) &&
	    ::WinHttpReceiveResponse(request, NULL)) {
		DWORD len = sizeof(status);
		::WinHttpQueryHeaders(request, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
		                      WINHTTP_HEADER_NAME_BY_INDEX, &status, &len,
		                      WINHTTP_NO_HEADER_INDEX);
		if (status == 200) {
			ULONGLONG total = 0;
			{
				wchar_t lenText[64] = { 0 };
				DWORD lenSize = sizeof(lenText);
				if (::WinHttpQueryHeaders(request, WINHTTP_QUERY_CONTENT_LENGTH,
				                          WINHTTP_HEADER_NAME_BY_INDEX, lenText, &lenSize,
				                          WINHTTP_NO_HEADER_INDEX))
					total = _wtoi64(lenText);
			}
			ULONGLONG downloaded = 0;
			f = _wfopen(dest, L"wb");
			if (f != NULL) {
				ok = true;
				for (;;) {
					DWORD available = 0;
					if (!::WinHttpQueryDataAvailable(request, &available) || available == 0)
						break;
					std::vector<char> buf(available);
					DWORD read = 0;
					if (!::WinHttpReadData(request, buf.data(), available, &read) || read == 0)
						break;
					if (fwrite(buf.data(), 1, read, f) != read) {
						ok = false;
						break;
					}
					downloaded += read;
					if (progress != NULL) {
						if (total > 0) {
							const LONG span = endPercent - startPercent;
							::InterlockedExchange(
							    &progress->percent,
							    startPercent + (LONG)((downloaded * (ULONGLONG)span) / total));
						}
						if (::InterlockedCompareExchange(&progress->cancel, 0, 0) != 0) {
							ok = false;
							break;
						}
					}
				}
			}
		} else {
			char buf[512] = { 0 };
			DWORD read = 0;
			if (::WinHttpReadData(request, buf, sizeof(buf) - 1, &read) && read > 0)
				failBody.assign(buf, read);
		}
	}

	if (f != NULL)
		fclose(f);
	if (request != NULL)
		::WinHttpCloseHandle(request);
	if (connect != NULL)
		::WinHttpCloseHandle(connect);
	if (session != NULL)
		::WinHttpCloseHandle(session);
	if (!ok || !ComponentPathExists(dest)) {
		const DWORD last = ::GetLastError();
		CString msg;
		msg.Format(L"[component] download failed status=%lu err=%lu https=%d host=%s port=%u path=%s url=%s",
		           status, last, https ? 1 : 0, host, (unsigned)port, path,
		           url.GetString());
		amdplugin::LogText(msg);
		if (!failBody.empty())
			amdplugin::LogText(CString(L"[component] body=") +
			                   WideFromUtf8(failBody.c_str()));
		::DeleteFileW(dest);
		return false;
	}
	return true;
}

static bool VerifyCatalogSignature(const std::string& bytes, const CString& catalogPath,
                                   const CString& catalogUrl, CString& error)
{
	std::string sigText;
	bool haveSig = false;

	CString sigSource = ComponentEnvVar(L"ARKOPDF_COMPONENT_CATALOG_SIG");
	if (!sigSource.IsEmpty()) {
		if (IsHttpUrl(sigSource)) {
			const CString temp = MakeComponentTempDir();
			const CString file = temp + L"\\catalog.sig";
			if (!temp.IsEmpty() && ComponentDownloadFile(sigSource, file) &&
			    ReadFileBytes(file, sigText)) {
				haveSig = true;
			}
			if (!temp.IsEmpty())
				DeleteComponentDir(temp);
		} else {
			haveSig = ReadFileBytes(sigSource, sigText);
		}
	} else if (!catalogPath.IsEmpty()) {
		haveSig = ReadFileBytes(catalogPath + L".sig", sigText);
	} else if (IsHttpUrl(catalogUrl)) {
		const CString temp = MakeComponentTempDir();
		const CString file = temp + L"\\catalog.sig";
		if (!temp.IsEmpty() && ComponentDownloadFile(catalogUrl + L".sig", file) &&
		    ReadFileBytes(file, sigText)) {
			haveSig = true;
		}
		if (!temp.IsEmpty())
			DeleteComponentDir(temp);
	}

	if (!haveSig) {
		if (ComponentEnvVar(L"ARKOPDF_ALLOW_UNSIGNED_CATALOG") == L"1")
			return true;
		error = L"组件目录未签名（开发可用 ARKOPDF_ALLOW_UNSIGNED_CATALOG=1）";
		return false;
	}

	std::vector<unsigned char> sig;
	if (!amdplugin::Base64UrlDecode(sigText, sig) || sig.size() != 64) {
		error = L"组件目录签名格式不正确";
		return false;
	}
	std::string reason;
	if (!amdplugin::VerifyWithPlatformRoots(
	        reinterpret_cast<const unsigned char*>(bytes.data()), bytes.size(),
	        sig.data(), reason)) {
		error = CString(reason.c_str());
		if (error.IsEmpty())
			error = L"组件目录签名校验失败";
		return false;
	}
	return true;
}

struct ComponentCatalogEntry
{
	CString id;
	CString version;
	CString url;
	CString sha256;
	__int64 size = 0;
};

static bool ParseComponentCatalog(const std::string& text,
                                  std::vector<ComponentCatalogEntry>& out, CString& error)
{
	Json::Value root;
	Json::Reader reader;
	if (!reader.parse(text, root) || !root.isObject() ||
	    !root["components"].isArray()) {
		error = L"组件目录不是合法 JSON（缺 components 数组）";
		return false;
	}
	const Json::Value& arr = root["components"];
	for (Json::ArrayIndex i = 0; i < arr.size(); ++i) {
		const Json::Value& item = arr[i];
		ComponentCatalogEntry e;
		e.id = CString(item["id"].asString().c_str());
		e.version = CString(item["version"].asString().c_str());
		e.url = CString(item["url"].asString().c_str());
		e.sha256 = CString(item["sha256"].asString().c_str());
		e.size = item["size"].isInt64() ? item["size"].asInt64() : 0;
		if (!e.id.IsEmpty() && !e.url.IsEmpty() && !e.sha256.IsEmpty())
			out.push_back(e);
	}
	return true;
}

static CString ComponentCatalogDefault()
{
	return CString();
}












static bool VerifySignedComponentEnvelope(const Json::Value& root, std::string& signedJson,
                                          CString& error)
{
	const CString alg = root["signature_alg"].isString()
	                        ? CString(root["signature_alg"].asString().c_str())
	                        : CString();
	const CString sigText = root["signature"].isString()
	                            ? CString(root["signature"].asString().c_str())
	                            : CString();
	const CString bytesText = root["components_bytes"].isString()
	                              ? CString(root["components_bytes"].asString().c_str())
	                              : CString();
	if (bytesText.IsEmpty()) {
		error = L"组件目录缺少 components_bytes";
		return false;
	}

	CStringA bytesA(bytesText);
	std::vector<unsigned char> bytes;
	if (!amdplugin::Base64UrlDecode(std::string(bytesA.GetString(), bytesA.GetLength()),
	                                bytes) ||
	    bytes.empty()) {
		error = L"components_bytes 解不开";
		return false;
	}
	signedJson.assign(bytes.begin(), bytes.end());

	if (alg.CompareNoCase(_T("ed25519")) == 0) {
		if (sigText.IsEmpty()) {
			error = L"组件目录签名缺失";
			return false;
		}
		const Json::Value& cert = root["certificate"];
		if (!cert.isObject()) {
			error = L"组件目录发布证书缺失";
			return false;
		}

		CStringA sigA(sigText);
		std::vector<unsigned char> sig;
		if (!amdplugin::Base64UrlDecode(std::string(sigA.GetString(), sigA.GetLength()),
		                                sig) ||
		    sig.size() != 64) {
			error = L"组件目录签名格式不合法";
			return false;
		}

		unsigned char releaseKey[32] = { 0 };
		std::string certReason;
		if (!amdplugin::VerifyPlatformCertificate(cert, releaseKey, certReason)) {
			error = L"组件目录发布证书验不过：" + CString(certReason.c_str());
			return false;
		}
		if (!amdplugin::Ed25519Verify(releaseKey, bytes.data(), bytes.size(), sig.data())) {
			error = L"组件目录签名验不过";
			return false;
		}
	} else {
#ifdef _DEBUG
		
#else
		error = L"组件目录未签名（正式构建拒绝）";
		return false;
#endif
	}
	return true;
}

static bool FetchComponentCatalog(std::vector<ComponentCatalogEntry>& out, CString& error)
{
	
	CString source = ComponentEnvVar(L"ARKOPDF_COMPONENT_CATALOG");
	if (source.IsEmpty())
		source = ComponentCatalogDefault();
	amdplugin::LogText(L"[component] catalog=" + source);

	std::string text;
	CString localPath;
	if (IsHttpUrl(source)) {
		const CString temp = MakeComponentTempDir();
		const CString file = temp + L"\\components.json";
		const bool ok = !temp.IsEmpty() && ComponentDownloadFile(source, file) &&
		                ReadFileBytes(file, text);
		if (!temp.IsEmpty())
			DeleteComponentDir(temp);
		if (!ok) {
			error = L"下载组件目录失败";
			return false;
		}
	} else {
		localPath = source;
		if (!ReadFileBytes(localPath, text)) {
			error = L"读取组件目录失败";
			return false;
		}
	}

	Json::Reader reader;
	Json::Value root;
	if (!reader.parse(text, root) || !root.isObject()) {
		error = L"组件目录不是合法 JSON";
		return false;
	}

	
	if (root["components_bytes"].isString()) {
		std::string signedJson;
		if (!VerifySignedComponentEnvelope(root, signedJson, error))
			return false;
		return ParseComponentCatalog(signedJson, out, error);
	}

	
	if (!VerifyCatalogSignature(text, localPath, source, error))
		return false;
	return ParseComponentCatalog(text, out, error);
}

static int EnsureFromCatalog(const char* id, const char* minVersion, wchar_t* err, int cchErr,
                             ComponentProgressState* progress = NULL)
{
	auto fail = [&](const CString& message) {
		if (err != NULL && cchErr > 0)
			wcsncpy_s(err, static_cast<size_t>(cchErr), message, _TRUNCATE);
		return AMDCOMP_FAILED;
	};

	std::vector<ComponentCatalogEntry> entries;
	CString error;
	if (!FetchComponentCatalog(entries, error))
		return fail(error);

	const CString idw = WideFromUtf8(id);
	const CString minw = WideFromUtf8(minVersion);
	const ComponentCatalogEntry* found = NULL;
	for (size_t i = 0; i < entries.size(); ++i) {
		if (entries[i].id.CompareNoCase(idw) == 0 &&
		    CompareVersion(entries[i].version, minw) >= 0) {
			found = &entries[i];
			break;
		}
	}
	if (found == NULL)
		return fail(CString(L"组件目录里没有满足版本要求的 ") + idw);

	if (progress == NULL && ComponentEnvVar(L"ARKOPDF_COMPONENT_NO_PROMPT") != L"1") {
		CString text;
		text.Format(L"插件需要组件 %s（版本 %s）。\n\n来源：%s\n大小：%.1f MB\n\n是否现在下载并安装？",
		            found->id.GetString(), found->version.GetString(), found->url.GetString(),
		            found->size / (1024.0 * 1024.0));
		if (::AfxMessageBox(text, MB_YESNO | MB_ICONQUESTION) != IDYES)
			return AMDCOMP_DECLINED;
	}

	const CString temp = MakeComponentTempDir();
	if (temp.IsEmpty())
		return fail(L"无法创建临时目录");
	const CString zip = temp + L"\\component.zip";
	const CString unpack = temp + L"\\unpack";
	::CreateDirectoryW(unpack, NULL);

	int result = AMDCOMP_FAILED;
	if (progress != NULL) {
		::InterlockedExchange(&progress->stage, 0);
		::InterlockedExchange(&progress->percent, 0);
	}
	if (!ComponentDownloadFile(found->url, zip, progress, 0, 80)) {
		result = fail(L"组件下载失败");
	} else {
		if (progress != NULL) {
			::InterlockedExchange(&progress->stage, 1);
			::InterlockedExchange(&progress->percent, 85);
		}
		const ULONGLONG size = [] (const CString& p) -> ULONGLONG {
			WIN32_FILE_ATTRIBUTE_DATA data = {};
			return ::GetFileAttributesExW(p, GetFileExInfoStandard, &data)
			           ? ((ULONGLONG)data.nFileSizeHigh << 32) | data.nFileSizeLow
			           : 0;
		} (zip);
		if (found->size > 0 && size != (ULONGLONG)found->size) {
			result = fail(L"组件下载大小不匹配");
		} else {
			CString sha;
			if (!Sha256FileHex(zip, sha) || sha.CompareNoCase(found->sha256) != 0) {
				result = fail(L"组件包 SHA-256 校验失败");
			} else if (!ExtractComponentZip(zip, unpack)) {
				result = fail(L"组件包解压失败");
			} else {
				CString cid, version, entry;
				if (!ReadComponentManifest(unpack, &cid, &version, &entry) ||
				    cid.CompareNoCase(idw) != 0) {
					result = fail(L"组件清单无效或 id 不匹配");
				} else {
					
					std::string manifestText;
					if (!ReadFileBytes(unpack + L"\\component.json", manifestText)) {
						result = fail(L"读取组件清单失败");
					} else {
						Json::Value mroot;
						Json::Reader mreader;
						bool filesOk = mreader.parse(manifestText, mroot) &&
						               mroot["files"].isArray();
						if (filesOk) {
							const Json::Value& files = mroot["files"];
							for (Json::ArrayIndex i = 0; i < files.size() && filesOk; ++i) {
								if (progress != NULL) {
									if (::InterlockedCompareExchange(&progress->cancel, 0, 0) != 0) {
										filesOk = false;
										break;
									}
									if (files.size() > 0)
										::InterlockedExchange(
										    &progress->percent,
										    85 + (LONG)((ULONGLONG)i * 10 / files.size()));
								}
								CString rel(files[i]["path"].asString().c_str());
								CString want(files[i]["sha256"].asString().c_str());
								CString got;
								if (rel.IsEmpty() || want.IsEmpty() ||
								    !Sha256FileHex(unpack + L"\\" + rel, got) ||
								    got.CompareNoCase(want) != 0) {
									filesOk = false;
								}
							}
						}
						if (!filesOk) {
							result = fail(L"组件文件校验失败");
						} else {
							if (progress != NULL) {
								::InterlockedExchange(&progress->stage, 2);
								::InterlockedExchange(&progress->percent, 95);
							}
							const CString dest = ComponentCurrentDir(idw);
							::CreateDirectoryW(ComponentRoot(), NULL);
							const CString parent = ComponentRoot() + L"\\" + idw;
							::CreateDirectoryW(parent, NULL);
							DeleteComponentDir(dest);
							if (!CopyComponentContents(unpack, dest) ||
							    !ComponentPathExists(dest + L"\\" + entry)) {
								result = fail(L"组件安装失败");
							} else {
								if (progress != NULL)
									::InterlockedExchange(&progress->percent, 100);
								result = AMDCOMP_OK;
							}
						}
					}
				}
			}
		}
	}
	DeleteComponentDir(temp);
	return result;
}

struct ComponentInstallJob
{
	char id[128];
	char minVersion[32];
	ComponentProgressState* state;
	int result;
	wchar_t error[512];
};

static unsigned __stdcall ComponentInstallThread(void* param)
{
	ComponentInstallJob* job = static_cast<ComponentInstallJob*>(param);
	job->result = EnsureFromCatalog(job->id, job->minVersion, job->error, 512, job->state);
	::InterlockedExchange(&job->state->done, 1);
	return 0;
}

static int PluginComponentStatus(const char* id, const char* minVersion)
{
	const CString idw = WideFromUtf8(id);
	if (idw.IsEmpty())
		return AMDCOMP_FAILED;
	const CString dir = ComponentCurrentDir(idw);
	if (dir.IsEmpty())
		return AMDCOMP_UNSUPPORTED;

	CString cid, version, entry;
	if (!ReadComponentManifest(dir, &cid, &version, &entry))
		return AMDCOMP_NEEDS_INSTALL;
	if (cid.CompareNoCase(idw) != 0)
		return AMDCOMP_NEEDS_INSTALL;
	if (CompareVersion(version, WideFromUtf8(minVersion)) < 0)
		return AMDCOMP_NEEDS_INSTALL;
	if (!ComponentPathExists(dir + L"\\" + entry))
		return AMDCOMP_NEEDS_INSTALL;
	return AMDCOMP_OK;
}

static int PluginComponentEnsure(const char* id, const char* minVersion, wchar_t* err,
                                 int cchErr)
{
	if (err != NULL && cchErr > 0)
		err[0] = 0;
	int status = PluginComponentStatus(id, minVersion);
	if (status == AMDCOMP_OK)
		return status;

	auto fail = [&](const wchar_t* message) {
		if (err != NULL && cchErr > 0)
			wcsncpy_s(err, static_cast<size_t>(cchErr), message, _TRUNCATE);
		return AMDCOMP_FAILED;
	};

	const CString source = ComponentEnvVar(L"ARKOPDF_COMPONENT_SOURCE");
	if (source.IsEmpty()) {
		
		if (ComponentEnvVar(L"ARKOPDF_COMPONENT_NO_PROMPT") == L"1")
			return EnsureFromCatalog(id, minVersion, err, cchErr, NULL);

		
		
		std::vector<ComponentCatalogEntry> entries;
		CString catError;
		if (!FetchComponentCatalog(entries, catError))
			return fail(catError);
		const CString idw = WideFromUtf8(id);
		const CString minw = WideFromUtf8(minVersion);
		const ComponentCatalogEntry* found = NULL;
		for (size_t i = 0; i < entries.size(); ++i) {
			if (entries[i].id.CompareNoCase(idw) == 0 &&
			    CompareVersion(entries[i].version, minw) >= 0) {
				found = &entries[i];
				break;
			}
		}
		if (found == NULL)
			return fail(CString(L"组件目录里没有满足版本要求的 ") + idw);

		CString text;
		text.Format(L"插件需要组件 %s（版本 %s）。\n\n来源：%s\n大小：%.1f MB\n\n是否现在下载并安装？",
		            found->id.GetString(), found->version.GetString(), found->url.GetString(),
		            found->size / (1024.0 * 1024.0));
		if (::AfxMessageBox(text, MB_YESNO | MB_ICONQUESTION) != IDYES)
			return AMDCOMP_DECLINED;

		ComponentProgressState state;
		CComponentProgressWnd wnd;
		CWnd* parent = AfxGetMainWnd();
		if (!wnd.Create(&state, parent))
			return EnsureFromCatalog(id, minVersion, err, cchErr, NULL);
		if (parent != NULL)
			parent->EnableWindow(FALSE);

		ComponentInstallJob job;
		memset(&job, 0, sizeof(job));
		strncpy_s(job.id, sizeof(job.id), id, _TRUNCATE);
		strncpy_s(job.minVersion, sizeof(job.minVersion),
		          minVersion != NULL ? minVersion : "0.0.0", _TRUNCATE);
		job.state = &state;
		job.result = AMDCOMP_FAILED;

		unsigned tid = 0;
		HANDLE th = (HANDLE)_beginthreadex(NULL, 0, &ComponentInstallThread, &job, 0, &tid);
		if (th == NULL) {
			wnd.DestroyWindow();
			if (parent != NULL)
				parent->EnableWindow(TRUE);
			return fail(L"无法启动组件安装线程");
		}

		for (;;) {
			MSG msg;
			while (::PeekMessage(&msg, NULL, 0, 0, PM_REMOVE)) {
				::TranslateMessage(&msg);
				::DispatchMessage(&msg);
			}
			const LONG stage = ::InterlockedCompareExchange(&state.stage, 0, 0);
			const wchar_t* stageText = stage == 0 ? L"正在下载组件…"
			                         : stage == 1 ? L"正在校验组件…"
			                                      : L"正在安装组件…";
			wnd.SetState((int)::InterlockedCompareExchange(&state.percent, 0, 0), stageText);
			if (::WaitForSingleObject(th, 50) == WAIT_OBJECT_0)
				break;
		}
		::CloseHandle(th);
		wnd.DestroyWindow();
		if (parent != NULL)
			parent->EnableWindow(TRUE);
		if (job.result != AMDCOMP_OK && err != NULL && cchErr > 0)
			wcsncpy_s(err, static_cast<size_t>(cchErr), job.error, _TRUNCATE);
		return job.result;
	}

	CString sourceDir = source;
	CString tempDir;
	if (source.Right(4).CompareNoCase(L".zip") == 0) {
		tempDir = MakeComponentTempDir();
		if (tempDir.IsEmpty() || !ExtractComponentZip(source, tempDir)) {
			if (!tempDir.IsEmpty())
				DeleteComponentDir(tempDir);
			return fail(L"组件包解压失败");
		}
		sourceDir = tempDir;
	}

	CString cid, version, entry;
	if (!ReadComponentManifest(sourceDir, &cid, &version, &entry)) {
		if (!tempDir.IsEmpty())
			DeleteComponentDir(tempDir);
		return fail(L"组件清单 component.json 无效");
	}
	const CString idw = WideFromUtf8(id);
	if (cid.CompareNoCase(idw) != 0) {
		if (!tempDir.IsEmpty())
			DeleteComponentDir(tempDir);
		return fail(L"组件 id 不匹配");
	}

	if (ComponentEnvVar(L"ARKOPDF_COMPONENT_NO_PROMPT") != L"1") {
		CString text;
		text.Format(L"插件需要本地组件 %s（版本 %s）。\n\n是否现在安装？",
		            idw.GetString(), version.GetString());
		if (::AfxMessageBox(text, MB_YESNO | MB_ICONQUESTION) != IDYES) {
			if (!tempDir.IsEmpty())
				DeleteComponentDir(tempDir);
			return AMDCOMP_DECLINED;
		}
	}

	const CString dest = ComponentCurrentDir(idw);
	::CreateDirectoryW(ComponentRoot(), NULL);
	const CString parent = ComponentRoot() + L"\\" + idw;
	::CreateDirectoryW(parent, NULL);
	DeleteComponentDir(dest);
	if (!CopyComponentContents(sourceDir, dest) ||
	    !ComponentPathExists(dest + L"\\" + entry)) {
		if (!tempDir.IsEmpty())
			DeleteComponentDir(tempDir);
		return fail(L"组件安装失败");
	}
	if (!tempDir.IsEmpty())
		DeleteComponentDir(tempDir);
	return AMDCOMP_OK;
}

static const wchar_t* PluginComponentPath(const char* id)
{
	static CString s_path;
	const CString idw = WideFromUtf8(id);
	const CString dir = ComponentCurrentDir(idw);
	if (!ComponentPathExists(dir + L"\\component.json"))
		return NULL;
	s_path = dir;
	return s_path.GetString();
}

void CAmindPDFApp::GetComponentInterface(iAmdEdt_Component* out)
{
	if (out == NULL)
		return;
	memset(out, 0, sizeof(*out));
	out->structSize = sizeof(*out);
	out->Status = &PluginComponentStatus;
	out->Ensure = &PluginComponentEnsure;
	out->Path = &PluginComponentPath;
}
void CAmindPDFApp::RegisterAppEvent(iAmdEdt_AppEvent* pEvent) {
	m_arrAppEvents.Add(pEvent);
}
int CAmindPDFApp::GetAppEventCount() {
	return m_arrAppEvents.GetSize();
}
iAmdEdt_AppEvent* CAmindPDFApp::GetAppEvent(int iEvent) {
	return m_arrAppEvents.GetAt(iEvent);
}
void CAmindPDFApp::RegisterTextFormatEvent(iAmdEdt_FormatEvent* pEvent)
{
	m_arrTextFormatEvents.Add(pEvent);
}
int CAmindPDFApp::GetTextFormatEventCount()
{
	return m_arrTextFormatEvents.GetSize();
}
iAmdEdt_FormatEvent* CAmindPDFApp::GetTextFormatEvent(int iEvent)
{
	return m_arrTextFormatEvents.GetAt(iEvent);
}

void CAmindPDFApp::AddModule(iAmdEdt_Module* pModule){
	m_arrModules.Add(pModule);
}
int CAmindPDFApp::GetModuleCount(){
	return m_arrModules.GetSize();
}
iAmdEdt_Module* CAmindPDFApp::GetModule(int iModule){
	return m_arrModules.GetAt(iModule);
}
iAmdEdt_Module* CAmindPDFApp::GetModule(const char* pszName){
	int n = GetModuleCount();
	for (int i = 0; i < n; i++) {
		iAmdEdt_Module* pModule = m_arrModules[i];
		const char* pName = pModule->GetName();
		if (0 == strcmp(pszName, pName)) {
			return pModule;
		}
	}
	return NULL;
}

iAmdEdt_FontMapper* CAmindPDFApp::GetFontMapper()
{
	if (NULL == m_pFontMapper) {
		m_pFontMapper = new CAmdEdt_FontMapper;
		m_pFontMapper->LoadSysFonts();
	}
	return m_pFontMapper;
}

void CAmindPDFApp::OnToolChanged(iAmdEdt_Tool* pDeactiveTool, iAmdEdt_Tool* pActiveTool)
{
	int nEvents = m_arrAppEvents.GetSize();
	for (int i = 0; i < nEvents; i++) {
		iAmdEdt_AppEvent* pEvents = m_arrAppEvents.GetAt(i);
		if (pEvents) {
			
		}
	}
}

void CAmindPDFApp::LoadBasicTool()
{
	m_pHandTool = new CAmdEdt_HandTool;
	m_pHandTool->Init(this);
	AddTool(m_pHandTool);
	m_pMousePointHandlerMgr = new CAmdEdt_MousePointHanlderMgr;
	RegisterMousePointHandler(m_pMousePointHandlerMgr);
	
	SetCurTool(m_pHandTool, TRUE);
}
typedef iAmdEdt_Module* (*AmdEdt_CreateModuleFunc)   (HMODULE hModule, iAmdEdt_App* pApp);
extern iAmdEdt_Module* AmdEdt_CreateTextModule(HMODULE hModule, iAmdEdt_App* pApp);
extern iAmdEdt_Module* AmdEdt_CreateEditContentModule(HMODULE hModule, iAmdEdt_App* pApp);
extern iAmdEdt_Module* AmdEdt_CreateAnnotsModule(HMODULE hModule, iAmdEdt_App* pApp);
extern iAmdEdt_Module* AmdEdt_CreateSignModule(HMODULE hModule, iAmdEdt_App* pApp);

const extern AmdEdt_CreateModuleFunc _gModuleCreateFuncs[] = {
	AmdEdt_CreateTextModule,
	AmdEdt_CreateEditContentModule,
	AmdEdt_CreateAnnotsModule,
	AmdEdt_CreateSignModule
};
void CAmindPDFApp::LoadPDFModules() {
	HINSTANCE hInstance = AfxGetInstanceHandle();
	int nModules = sizeof(_gModuleCreateFuncs) / sizeof(AmdEdt_CreateModuleFunc);
	for (int i = 0; i < nModules; i++) {
		iAmdEdt_Module* pModule = _gModuleCreateFuncs[i](hInstance, this);
		if (pModule) {
			m_arrModules.Add(pModule);
			pModule->LoadTools();
		}
	}

	CWatermarkPreview::RegisterPreview();

	
	
	
	
	amdplugin::LoadAll();
}




void CAmindPDFApp::OnDocActive(iAmdEdt_Document* pDoc){
	int nEvents = m_arrDocumentEvents.GetSize();
	for (int i = 0; i < nEvents; i++) {
		iAmdEdt_DocumentEvent* p = m_arrDocumentEvents[i];
		p->OnDocActive(pDoc);
	}
}
void CAmindPDFApp::OnDocDeActive(iAmdEdt_Document* pDoc){
	int nEvents = m_arrDocumentEvents.GetSize();
	for (int i = 0; i < nEvents; i++) {
		iAmdEdt_DocumentEvent* p = m_arrDocumentEvents[i];
		p->OnDocDeActive(pDoc);
	}
}
void CAmindPDFApp::OnDocWillOpen(iAmdEdt_Document* pDoc){
	int nEvents = m_arrDocumentEvents.GetSize();
	for (int i = 0; i < nEvents; i++) {
		iAmdEdt_DocumentEvent* p = m_arrDocumentEvents[i];
		p->OnDocWillOpen(pDoc);
	}
}
void CAmindPDFApp::OnDocDidOpen(iAmdEdt_Document* pDoc){
	int nEvents = m_arrDocumentEvents.GetSize();
	for (int i = 0; i < nEvents; i++) {
		iAmdEdt_DocumentEvent* p = m_arrDocumentEvents[i];
		p->OnDocDidOpen(pDoc);
	}
}
void CAmindPDFApp::OnDocWillClose(iAmdEdt_Document* pDoc){
	int nEvents = m_arrDocumentEvents.GetSize();
	for (int i = 0; i < nEvents; i++) {
		iAmdEdt_DocumentEvent* p = m_arrDocumentEvents[i];
		p->OnDocWillClose(pDoc);
	}
}
void CAmindPDFApp::OnDocDidClose(iAmdEdt_Document* pDoc){
	CloseTransientSurfaces(NULL, TRUE);
	int nEvents = m_arrDocumentEvents.GetSize();
	for (int i = 0; i < nEvents; i++) {
		iAmdEdt_DocumentEvent* p = m_arrDocumentEvents[i];
		p->OnDocDidClose(pDoc);
	}
}
void CAmindPDFApp::OnDocWillSave(iAmdEdt_Document* pDoc){
	int nEvents = m_arrDocumentEvents.GetSize();
	for (int i = 0; i < nEvents; i++) {
		iAmdEdt_DocumentEvent* p = m_arrDocumentEvents[i];
		p->OnDocWillSave(pDoc);
	}
}
void CAmindPDFApp::OnDocDidSave(iAmdEdt_Document* pDoc){
	int nEvents = m_arrDocumentEvents.GetSize();
	for (int i = 0; i < nEvents; i++) {
		iAmdEdt_DocumentEvent* p = m_arrDocumentEvents[i];
		p->OnDocDidSave(pDoc);
	}
}
void CAmindPDFApp::OnDocWillPrint(iAmdEdt_Document* pDoc){
	int nEvents = m_arrDocumentEvents.GetSize();
	for (int i = 0; i < nEvents; i++) {
		iAmdEdt_DocumentEvent* p = m_arrDocumentEvents[i];
		p->OnDocWillPrint(pDoc);
	}
}
void CAmindPDFApp::OnDocDidPrint(iAmdEdt_Document* pDoc){
	int nEvents = m_arrDocumentEvents.GetSize();
	for (int i = 0; i < nEvents; i++) {
		iAmdEdt_DocumentEvent* p = m_arrDocumentEvents[i];
		p->OnDocDidPrint(pDoc);
	}
}


void CAmindPDFApp::OnFontChanged(int iFont){
	int nEvents = m_arrTextFormatEvents.GetSize();
	for (int i = 0; i < nEvents; i++) {
		iAmdEdt_FormatEvent* p = m_arrTextFormatEvents[i];
		p->OnFontChanged(iFont);
	}
}

void CAmindPDFApp::OnFontDefault(int iFont)
{
	int nEvents = m_arrTextFormatEvents.GetSize();
	for (int i = 0; i < nEvents; i++) {
		iAmdEdt_FormatEvent* p = m_arrTextFormatEvents[i];
		p->OnFontDefault(iFont);
	}
}
void CAmindPDFApp::OnFontSizeChanged(float font_size){
	int nEvents = m_arrTextFormatEvents.GetSize();
	for (int i = 0; i < nEvents; i++) {
		iAmdEdt_FormatEvent* p = m_arrTextFormatEvents[i];
		p->OnFontSizeChanged(font_size);
	}
}
void CAmindPDFApp::OnAlignChanged(int nAlign){
	int nEvents = m_arrTextFormatEvents.GetSize();
	for (int i = 0; i < nEvents; i++) {
		iAmdEdt_FormatEvent* p = m_arrTextFormatEvents[i];
		p->OnAlignChanged(nAlign);
	}
}
void CAmindPDFApp::OnItalicChanged(BOOL bItalic){
	int nEvents = m_arrTextFormatEvents.GetSize();
	for (int i = 0; i < nEvents; i++) {
		iAmdEdt_FormatEvent* p = m_arrTextFormatEvents[i];
		p->OnItalicChanged(bItalic);
	}
}
void CAmindPDFApp::OnBoldChanged(BOOL bBold){
	int nEvents = m_arrTextFormatEvents.GetSize();
	for (int i = 0; i < nEvents; i++) {
		iAmdEdt_FormatEvent* p = m_arrTextFormatEvents[i];
		p->OnBoldChanged(bBold);
	}
}
void CAmindPDFApp::OnUnderlineChanged(BOOL bUnderline){
	int nEvents = m_arrTextFormatEvents.GetSize();
	for (int i = 0; i < nEvents; i++) {
		iAmdEdt_FormatEvent* p = m_arrTextFormatEvents[i];
		p->OnUnderlineChanged(bUnderline);
	}
}
void CAmindPDFApp::OnStrikeoutChanged(BOOL bStrikeout){
	int nEvents = m_arrTextFormatEvents.GetSize();
	for (int i = 0; i < nEvents; i++) {
		iAmdEdt_FormatEvent* p = m_arrTextFormatEvents[i];
		p->OnStrikeoutChanged(bStrikeout);
	}
}
void CAmindPDFApp::OnFontClrChanged(unsigned int clr){
	int nEvents = m_arrTextFormatEvents.GetSize();
	for (int i = 0; i < nEvents; i++) {
		iAmdEdt_FormatEvent* p = m_arrTextFormatEvents[i];
		p->OnFontClrChanged(clr);
	}
}
void CAmindPDFApp::OnScriptChanged(int nScript){
	int nEvents = m_arrTextFormatEvents.GetSize();
	for (int i = 0; i < nEvents; i++) {
		iAmdEdt_FormatEvent* p = m_arrTextFormatEvents[i];
		p->OnScriptChanged(nScript);
	}
}
void CAmindPDFApp::OnCharSpaceChanged(float charSpace){
	int nEvents = m_arrTextFormatEvents.GetSize();
	for (int i = 0; i < nEvents; i++) {
		iAmdEdt_FormatEvent* p = m_arrTextFormatEvents[i];
		p->OnCharSpaceChanged(charSpace);
	}
}
void CAmindPDFApp::OnWordSpaceChanged(float wordSpace){
	int nEvents = m_arrTextFormatEvents.GetSize();
	for (int i = 0; i < nEvents; i++) {
		iAmdEdt_FormatEvent* p = m_arrTextFormatEvents[i];
		p->OnWordSpaceChanged(wordSpace);
	}
}
void CAmindPDFApp::OnLineSpaceChanged(float lineSpace){
	int nEvents = m_arrTextFormatEvents.GetSize();
	for (int i = 0; i < nEvents; i++) {
		iAmdEdt_FormatEvent* p = m_arrTextFormatEvents[i];
		p->OnLineSpaceChanged(lineSpace);
	}
}
void CAmindPDFApp::OnHScaleChanged(float scale){
	int nEvents = m_arrTextFormatEvents.GetSize();
	for (int i = 0; i < nEvents; i++) {
		iAmdEdt_FormatEvent* p = m_arrTextFormatEvents[i];
		p->OnHScaleChanged(scale);
	}
}

















static iAmdEdt_MousePointHandler* _GetMousePtHandler(iAmdEdt_HandlerParam* pParam)
{
	iAmdEdt_Tool* pCurTool = theApp.GetCurTool();
	if (pCurTool) {
		iAmdEdt_MousePointHandler* pMousePt = pCurTool->GetMousePointHandler();
		if (pMousePt) {
			return pMousePt;
		}
	}
	if (pParam && 0 == pParam->GetType().CompareNoCase(MPTH_OBJTYPE_ANNOT)) {
		return theApp.GetMousePointHandlerByType(MPTH_NAME_BASE);
	}
	return NULL;
}

BOOL CAmindPDFApp::MousePoint_LButtonDown(iAmdEdt_PageView *pPageView, iAmdEdt_HandlerParam* pParam, UINT nFlags, const CPoint& point)
{
	iAmdEdt_MousePointHandler* pMousePt = _GetMousePtHandler(pParam);
	if (pMousePt) {
		return pMousePt->MousePoint_LButtonDown(pPageView, pParam, nFlags, point);
	}
	return FALSE;
}
BOOL CAmindPDFApp::MousePoint_LButtonUp(iAmdEdt_PageView *pPageView, iAmdEdt_HandlerParam* pParam, UINT nFlags, const CPoint& point)
{
	iAmdEdt_MousePointHandler* pMousePt = _GetMousePtHandler(pParam);
	if (pMousePt) {
		return pMousePt->MousePoint_LButtonUp(pPageView, pParam, nFlags, point);
	}
	return FALSE;
}
BOOL CAmindPDFApp::MousePoint_LButtonDblClk(iAmdEdt_PageView *pPageView, iAmdEdt_HandlerParam* pParam, UINT nFlags, const CPoint& point)
{
	iAmdEdt_MousePointHandler* pMousePt = _GetMousePtHandler(pParam);
	if (pMousePt) {
		return pMousePt->MousePoint_LButtonDblClk(pPageView, pParam, nFlags, point);
	}
	return FALSE;
}
BOOL CAmindPDFApp::MousePoint_MouseMove(iAmdEdt_PageView *pPageView, iAmdEdt_HandlerParam* pParam, UINT nFlags, const CPoint& point)
{
	iAmdEdt_MousePointHandler* pMousePt = _GetMousePtHandler(pParam);
	if (pMousePt) {
		return pMousePt->MousePoint_MouseMove(pPageView, pParam, nFlags, point);
	}
	return FALSE;
}
BOOL CAmindPDFApp::MousePoint_RButtonDown(iAmdEdt_PageView *pPageView, iAmdEdt_HandlerParam* pParam, UINT nFlags, const CPoint& point)
{
	iAmdEdt_MousePointHandler* pMousePt = _GetMousePtHandler(pParam);
	if (pMousePt) {
		return pMousePt->MousePoint_RButtonDown(pPageView, pParam, nFlags, point);
	}
	return FALSE;
}
BOOL CAmindPDFApp::MousePoint_RButtonUp(iAmdEdt_PageView *pPageView, iAmdEdt_HandlerParam* pParam, UINT nFlags, const CPoint& point)
{
	iAmdEdt_MousePointHandler* pMousePt = _GetMousePtHandler(pParam);
	if (pMousePt) {
		return pMousePt->MousePoint_RButtonUp(pPageView, pParam, nFlags, point);
	}
	return FALSE;
}
BOOL CAmindPDFApp::MousePoint_RButtonDblClk(iAmdEdt_PageView *pPageView, iAmdEdt_HandlerParam* pParam, UINT nFlags, const CPoint& point)
{
	iAmdEdt_MousePointHandler* pMousePt = _GetMousePtHandler(pParam);
	if (pMousePt) {
		return pMousePt->MousePoint_RButtonDblClk(pPageView, pParam, nFlags, point);
	}
	return FALSE;
}
BOOL CAmindPDFApp::MousePoint_MouseWheel(iAmdEdt_PageView *pPageView, iAmdEdt_HandlerParam* pParam, UINT nFlags, short zDelta, const CPoint& point)
{
	iAmdEdt_MousePointHandler* pMousePt = _GetMousePtHandler(pParam);
	if (pMousePt) {
		return pMousePt->MousePoint_MouseWheel(pPageView, pParam, nFlags, zDelta, point);
	}
	return FALSE;
}
void CAmindPDFApp::MousePoint_OnMouseEnter(iAmdEdt_PageView *pPageView, iAmdEdt_HandlerParam* pParam)
{
	iAmdEdt_MousePointHandler* pMousePt = _GetMousePtHandler(pParam);
	if (pMousePt) {
		pMousePt->MousePoint_OnMouseEnter(pPageView, pParam);
	}
}
void CAmindPDFApp::MousePoint_OnMouseExit(iAmdEdt_PageView *pPageView, iAmdEdt_HandlerParam* pParam)
{
	iAmdEdt_MousePointHandler* pMousePt = _GetMousePtHandler(pParam);
	if (pMousePt) {
		pMousePt->MousePoint_OnMouseExit(pPageView, pParam);
	}
}



BOOL CAmindPDFApp::Annot_OnLButtonDown(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, const CPoint& point)
{
	int nHandlers = m_arrAnnotHandlers.GetSize();
	for (int i = 0; i < nHandlers; i++) {
		iAmdEdt_AnnotHandler* pHandler = m_arrAnnotHandlers.GetAt(i);
		if (pHandler) {
			if (pHandler->CanAnswer(pAnnot)) {
				return pHandler->Annot_OnLButtonDown(pPageView, pAnnot, nFlags, point);
			}
		}
	}
	return FALSE;
}
BOOL CAmindPDFApp::Annot_OnLButtonUp(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, const CPoint& point)
{
	int nHandlers = m_arrAnnotHandlers.GetSize();
	for (int i = 0; i < nHandlers; i++) {
		iAmdEdt_AnnotHandler* pHandler = m_arrAnnotHandlers.GetAt(i);
		if (pHandler) {
			if (pHandler->CanAnswer(pAnnot)) {
				return pHandler->Annot_OnLButtonUp(pPageView, pAnnot, nFlags, point);
			}
		}
	}
	return FALSE;
}
BOOL CAmindPDFApp::Annot_OnLButtonDblClk(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, const CPoint& point)
{
	int nHandlers = m_arrAnnotHandlers.GetSize();
	for (int i = 0; i < nHandlers; i++) {
		iAmdEdt_AnnotHandler* pHandler = m_arrAnnotHandlers.GetAt(i);
		if (pHandler) {
			if (pHandler->CanAnswer(pAnnot)) {
				return pHandler->Annot_OnLButtonDblClk(pPageView, pAnnot, nFlags, point);
			}
		}
	}
	return FALSE;
}
BOOL CAmindPDFApp::Annot_OnMouseMove(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, const CPoint& point)
{
	int nHandlers = m_arrAnnotHandlers.GetSize();
	for (int i = 0; i < nHandlers; i++) {
		iAmdEdt_AnnotHandler* pHandler = m_arrAnnotHandlers.GetAt(i);
		if (pHandler) {
			if (pHandler->CanAnswer(pAnnot)) {
				return pHandler->Annot_OnMouseMove(pPageView, pAnnot, nFlags, point);
			}
		}
	}
	return FALSE;
}
BOOL CAmindPDFApp::Annot_OnMouseWheel(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, short zDelta, const CPoint& point)
{
	int nHandlers = m_arrAnnotHandlers.GetSize();
	for (int i = 0; i < nHandlers; i++) {
		iAmdEdt_AnnotHandler* pHandler = m_arrAnnotHandlers.GetAt(i);
		if (pHandler) {
			if (pHandler->CanAnswer(pAnnot)) {
				return pHandler->Annot_OnMouseWheel(pPageView, pAnnot, nFlags, zDelta, point);
			}
		}
	}
	return FALSE;
}
BOOL CAmindPDFApp::Annot_OnRButtonDown(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, const CPoint& point)
{
	int nHandlers = m_arrAnnotHandlers.GetSize();
	for (int i = 0; i < nHandlers; i++) {
		iAmdEdt_AnnotHandler* pHandler = m_arrAnnotHandlers.GetAt(i);
		if (pHandler) {
			if (pHandler->CanAnswer(pAnnot)) {
				return pHandler->Annot_OnRButtonDown(pPageView, pAnnot, nFlags, point);
			}
		}
	}
	return FALSE;
}
BOOL CAmindPDFApp::Annot_OnRButtonUp(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, const CPoint& point)
{
	int nHandlers = m_arrAnnotHandlers.GetSize();
	for (int i = 0; i < nHandlers; i++) {
		iAmdEdt_AnnotHandler* pHandler = m_arrAnnotHandlers.GetAt(i);
		if (pHandler) {
			if (pHandler->CanAnswer(pAnnot)) {
				return pHandler->Annot_OnRButtonUp(pPageView, pAnnot, nFlags, point);
			}
		}
	}
	return FALSE;
}
BOOL CAmindPDFApp::Annot_OnRButtonDblClk(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, const CPoint& point)
{
	int nHandlers = m_arrAnnotHandlers.GetSize();
	for (int i = 0; i < nHandlers; i++) {
		iAmdEdt_AnnotHandler* pHandler = m_arrAnnotHandlers.GetAt(i);
		if (pHandler) {
			if (pHandler->CanAnswer(pAnnot)) {
				return pHandler->Annot_OnRButtonDblClk(pPageView, pAnnot, nFlags, point);
			}
		}
	}
	return FALSE;
}


void CAmindPDFApp::RegisterMousePointHandler(iAmdEdt_MousePointHandler* pHandler)
{
	m_arrMoutsePointHandlers.Add(pHandler);
}
iAmdEdt_MousePointHandler* CAmindPDFApp::GetMousePointHandlerByType(const CStringA& csType)
{
	int nHandlers = m_arrMoutsePointHandlers.GetSize();
	for (int i = 0; i < nHandlers; i++) {
		iAmdEdt_MousePointHandler* p = m_arrMoutsePointHandlers[i];
		if (p) {
			if (0 == p->GetType().CompareNoCase(csType)) {
				return p;
			}
		}
	}
	return NULL;
}
iAmdEdt_MousePointHandler* CAmindPDFApp::GetCurMousePointHandler()
{
	iAmdEdt_Tool* pCurTool = GetCurTool();
	if (pCurTool) {
		iAmdEdt_MousePointHandler* pMousePt = pCurTool->GetMousePointHandler();
		return pMousePt;
	}
	return NULL;
}


void CAmindPDFApp::RegisterPageObjectHandler(iAmdEdt_ObjectHandler* pObjHandler)
{
	m_arrObjectHandlers.Add(pObjHandler);
}
int CAmindPDFApp::GetObjHandlerCount() {
	return m_arrObjectHandlers.GetSize();
}
iAmdEdt_ObjectHandler* CAmindPDFApp::GetObjHandler(int iHandler)
{
	return m_arrObjectHandlers.GetAt(iHandler);
}
iAmdEdt_ObjectHandler* CAmindPDFApp::GetObjHandler(iAmdEdt_HandlerParam* pCapturedObj)
{
	IPDF_PageObject* pObj = (IPDF_PageObject*)pCapturedObj->GetPrivate();
	int nHandlers = m_arrObjectHandlers.GetSize();
	for (int i = 0; i < nHandlers; i++) {
		iAmdEdt_ObjectHandler* pHandler = m_arrObjectHandlers.GetAt(i);
		if (pHandler) {
			if (pHandler->CanAnswer(pObj)) {
				return pHandler;
			}
		}
	}
	return NULL;
}
iAmdEdt_ObjectHandler* CAmindPDFApp::GetObjHandlerByObjType(int objType) {
	int nHandlers = m_arrObjectHandlers.GetSize();
	for (int i = 0; i < nHandlers; i++) {
		iAmdEdt_ObjectHandler* pHandler = m_arrObjectHandlers.GetAt(i);
		if (pHandler) {
			if (pHandler->GetObjType() == objType) {
				return pHandler;
			}
		}
	}
	return NULL;
}




void CAmindPDFApp::RegisterAnnotHandler(iAmdEdt_AnnotHandler* pAnnotHandler)
{
	m_arrAnnotHandlers.Add(pAnnotHandler);
}
int CAmindPDFApp::GetAnnotHandlerCount()
{
	return m_arrAnnotHandlers.GetSize();
}
iAmdEdt_AnnotHandler* CAmindPDFApp::GetAnnotHandler(int iHandler)
{
	return m_arrAnnotHandlers[iHandler];
}
iAmdEdt_AnnotHandler* CAmindPDFApp::GetAnnotHandler(iAmdEdt_HandlerParam* pCapturedObj)
{
	if (0 != pCapturedObj->GetType().CompareNoCase("Annot")) {
		return NULL;
	}
	IPDF_Annot* pAnnot = (IPDF_Annot*)pCapturedObj->GetPrivate();
	








	iAmdEdt_PageView* pPageView = pCapturedObj->GetPageView();
	if (pPageView) {
		IPDF_Page* pPage = pPageView->GetPDPage();
		IPDF_AnnotList* pList = pPage ? pPage->LoadAnnotList() : NULL;
		if (pList) {
			BOOL bAlive = FALSE;
			int nCount = pList->Count();
			for (int i = 0; i < nCount; i++) {
				if (pList->GetAnnot(i) == pAnnot) {
					bAlive = TRUE;
					break;
				}
			}
			if (!bAlive) {
				return NULL;
			}
		}
	}
	int nHandlers = m_arrAnnotHandlers.GetSize();
	for (int i = 0; i < nHandlers; i++) {
		iAmdEdt_AnnotHandler* pHandler = m_arrAnnotHandlers.GetAt(i);
		if (pHandler) {
			if (pHandler->CanAnswer(pAnnot)) {
				return pHandler;
			}
		}
	}
	return NULL;
}
iAmdEdt_AnnotHandler* CAmindPDFApp::GetAnnotHandlerByAnnotType(int nAnnotType)
{
	int nHandlers = m_arrAnnotHandlers.GetSize();
	for (int i = 0; i < nHandlers; i++) {
		iAmdEdt_AnnotHandler* pHandler = m_arrAnnotHandlers.GetAt(i);
		if (pHandler) {
			if (pHandler->GetAnnotType() == nAnnotType) {
				return pHandler;
			}
		}
	}
	return NULL;
}


void CAmindPDFApp::RegisterSelectionHandler(iAmdEdt_SelectionHandler* pSelHandler)
{
	m_arrSelectionHandlers.Add(pSelHandler);
}
int CAmindPDFApp::GetSelectionHandlerCount()
{
	return m_arrSelectionHandlers.GetSize();
}
iAmdEdt_SelectionHandler* CAmindPDFApp::GetSelectionHandler(int i)
{
	return m_arrSelectionHandlers[i];
}
iAmdEdt_SelectionHandler* CAmindPDFApp::GetSelectionHandlerByType(const CStringA& csType)
{
	int nHandlers = m_arrSelectionHandlers.GetSize();
	for (int i = 0; i < nHandlers; i++) {
		iAmdEdt_SelectionHandler* pHandler = m_arrSelectionHandlers[i];
		if (pHandler) {
			CStringA csSelType = pHandler->GetSelectionType();
			if (csSelType.CompareNoCase(csType) == 0) {
				return pHandler;
			}
		}
	}
	return NULL;
}


void CAmindPDFApp::RegisterSurfaceEvent(iAmdEdt_SurfaceEvent* pEvent)
{
	if (!pEvent) return;
	for (int i = 0; i < m_arrSurfaceEvents.GetSize(); i++) {
		if (m_arrSurfaceEvents[i] == pEvent) return;
	}
	m_arrSurfaceEvents.Add(pEvent);
}

void CAmindPDFApp::RemoveSurfaceEvent(iAmdEdt_SurfaceEvent* pEvent)
{
	if (!pEvent) return;
	for (int i = m_arrSurfaceEvents.GetSize() - 1; i >= 0; i--) {
		if (m_arrSurfaceEvents[i] == pEvent) {
			m_arrSurfaceEvents.RemoveAt(i);
		}
	}
}

void CAmindPDFApp::NotifySurfaceActiveViewChanged(iAmdEdt_PageView* pView)
{
	CTypedPtrArray<CPtrArray, iAmdEdt_SurfaceEvent*> copy;
	copy.Copy(m_arrSurfaceEvents);
	for (int i = 0; i < copy.GetSize(); i++) {
		if (copy[i]) copy[i]->OnActiveViewChanged(pView);
	}
}

void CAmindPDFApp::NotifySurfaceSelectionChanged(iAmdEdt_PageView* pView,
	const iAmdEdt_SurfaceRect* pRect, int nPageIndex)
{
	CTypedPtrArray<CPtrArray, iAmdEdt_SurfaceEvent*> copy;
	copy.Copy(m_arrSurfaceEvents);
	for (int i = 0; i < copy.GetSize(); i++) {
		if (copy[i]) copy[i]->OnSelectionChanged(pView, pRect, nPageIndex);
	}
}

void CAmindPDFApp::NotifySurfaceViewChanged(iAmdEdt_PageView* pView)
{
	CTypedPtrArray<CPtrArray, iAmdEdt_SurfaceEvent*> copy;
	copy.Copy(m_arrSurfaceEvents);
	for (int i = 0; i < copy.GetSize(); i++) {
		if (copy[i]) copy[i]->OnViewChanged(pView);
	}
}

void CAmindPDFApp::RegisterTransientSurface(void* hwnd, iAmdEdt_PageView* pOwner, int nFlags)
{
	HWND h = (HWND)hwnd;
	if (!::IsWindow(h)) return;
	UnregisterTransientSurface(hwnd);
	TransientSurfaceInfo info;
	info.hwnd = h;
	info.owner = pOwner;
	info.flags = nFlags;
	m_arrTransientSurfaces.Add(info);
	if (nFlags & AMDSURFACE_F_NOACTIVATE) {
		LONG_PTR ex = ::GetWindowLongPtr(h, GWL_EXSTYLE);
		::SetWindowLongPtr(h, GWL_EXSTYLE, ex | WS_EX_NOACTIVATE);
	}
	if (nFlags & AMDSURFACE_F_TOPMOST) {
		::SetWindowPos(h, HWND_TOPMOST, 0, 0, 0, 0,
			SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
	}
}

void CAmindPDFApp::UnregisterTransientSurface(void* hwnd)
{
	HWND h = (HWND)hwnd;
	for (int i = m_arrTransientSurfaces.GetSize() - 1; i >= 0; i--) {
		if (m_arrTransientSurfaces[i].hwnd == h) {
			m_arrTransientSurfaces.RemoveAt(i);
		}
	}
}

void CAmindPDFApp::CloseTransientSurfaces(iAmdEdt_PageView* pOwner, BOOL bAll)
{
	for (int i = m_arrTransientSurfaces.GetSize() - 1; i >= 0; i--) {
		const TransientSurfaceInfo& info = m_arrTransientSurfaces[i];
		if (!bAll && info.owner != pOwner) continue;
		if (::IsWindow(info.hwnd)) {
			::PostMessage(info.hwnd, WM_CLOSE, 0, 0);
		}
		m_arrTransientSurfaces.RemoveAt(i);
	}
}

void CAmindPDFApp::OnGotoPage(int iPage)
{
	int nEvnets = m_arrPageEvents.GetSize();
	for (int i = 0; i < nEvnets; i++) {
		iAmdEdt_PageEvent* pEvent = m_arrPageEvents[i];
		if (pEvent) {
			pEvent->OnGotoPage(iPage);
		}
	}
}
void CAmindPDFApp::OnPageContentChanged(iAmdEdt_Document *pDoc, const CUIntArray &arrPages)
{
	int nEvnets = m_arrPageEvents.GetSize();
	for (int i = 0; i < nEvnets; i++) {
		iAmdEdt_PageEvent* pEvent = m_arrPageEvents[i];
		if (pEvent) {
			pEvent->OnPageContentChange(pDoc, arrPages);
		}
	}
}

void CAmindPDFApp::OnBeforeInsertPages(iAmdEdt_Document *pDoc, int nInsertAt, int nCount)
{
	int iEvents = m_arrPPOEvents.GetSize();
	for (int i = 0; i < iEvents; i++) {
		iAmdEdt_PPOEvent* pEvent = m_arrPPOEvents.GetAt(i);
		if (pEvent) {
			pEvent->OnBeforeInsertPages(pDoc, nInsertAt, nCount);
		}
	}
}
void CAmindPDFApp::OnAfterInsertPages(iAmdEdt_Document *pDoc, int nInsertAt, int nCount)
{
	int iEvents = m_arrPPOEvents.GetSize();
	for (int i = 0; i < iEvents; i++) {
		iAmdEdt_PPOEvent* pEvent = m_arrPPOEvents.GetAt(i);
		if (pEvent) {
			pEvent->OnAfterInsertPages(pDoc, nInsertAt, nCount);
		}
	}
}
void CAmindPDFApp::OnBeforeDeletePages(iAmdEdt_Document *pDoc, int nStart, int nCount)
{
	int iEvents = m_arrPPOEvents.GetSize();
	for (int i = 0; i < iEvents; i++) {
		iAmdEdt_PPOEvent* pEvent = m_arrPPOEvents.GetAt(i);
		if (pEvent) {
			pEvent->OnBeforeDeletePages(pDoc, nStart, nCount);
		}
	}
}
void CAmindPDFApp::OnAfterDeletePages(iAmdEdt_Document *pDoc, int nStart, int nCount)
{
	int iEvents = m_arrPPOEvents.GetSize();
	for (int i = 0; i < iEvents; i++) {
		iAmdEdt_PPOEvent* pEvent = m_arrPPOEvents.GetAt(i);
		if (pEvent) {
			pEvent->OnAfterDeletePages(pDoc, nStart, nCount);
		}
	}
}
void CAmindPDFApp::OnBeforeReplacePages(iAmdEdt_Document *pDoc, int nStart, const IPDF_Document* pSrcDoc, const CUIntArray &arrSrcPages)
{
	int iEvents = m_arrPPOEvents.GetSize();
	for (int i = 0; i < iEvents; i++) {
		iAmdEdt_PPOEvent* pEvent = m_arrPPOEvents.GetAt(i);
		if (pEvent) {
			pEvent->OnBeforeReplacePages(pDoc, nStart, pSrcDoc, arrSrcPages);
		}
	}
}
void CAmindPDFApp::OnAfterReplacePages(iAmdEdt_Document *pDoc, int nStart, const IPDF_Document* pSrcDoc, const CUIntArray &arrSrcPages)
{
	int iEvents = m_arrPPOEvents.GetSize();
	for (int i = 0; i < iEvents; i++) {
		iAmdEdt_PPOEvent* pEvent = m_arrPPOEvents.GetAt(i);
		if (pEvent) {
			pEvent->OnAfterReplacePages(pDoc, nStart, pSrcDoc, arrSrcPages);
		}
	}
}
void CAmindPDFApp::OnBeforeSwapTwoPage(iAmdEdt_Document *pDoc, int iPage1, int iPage2)
{
	int iEvents = m_arrPPOEvents.GetSize();
	for (int i = 0; i < iEvents; i++) {
		iAmdEdt_PPOEvent* pEvent = m_arrPPOEvents.GetAt(i);
		if (pEvent) {
			pEvent->OnBeforeSwapTwoPage(pDoc, iPage1, iPage2);
		}
	}
}
void CAmindPDFApp::OnAfterSwapTwoPage(iAmdEdt_Document *pDoc, int iPage1, int iPage2)
{
	int iEvents = m_arrPPOEvents.GetSize();
	for (int i = 0; i < iEvents; i++) {
		iAmdEdt_PPOEvent* pEvent = m_arrPPOEvents.GetAt(i);
		if (pEvent) {
			pEvent->OnAfterSwapTwoPage(pDoc, iPage1, iPage2);
		}
	}
}
void CAmindPDFApp::OnBeforeRotatePage(iAmdEdt_Document *pDoc, int iPage, int nRotate)
{
	int iEvents = m_arrPPOEvents.GetSize();
	for (int i = 0; i < iEvents; i++) {
		iAmdEdt_PPOEvent* pEvent = m_arrPPOEvents.GetAt(i);
		if (pEvent) {
			pEvent->OnBeforeRotatePage(pDoc, iPage, nRotate);
		}
	}
}
void CAmindPDFApp::OnAfterRotatePage(iAmdEdt_Document *pDoc, int iPage, int nRotate)
{
	int iEvents = m_arrPPOEvents.GetSize();
	for (int i = 0; i < iEvents; i++) {
		iAmdEdt_PPOEvent* pEvent = m_arrPPOEvents.GetAt(i);
		if (pEvent) {
			pEvent->OnAfterRotatePage(pDoc, iPage, nRotate);
		}
	}
}
void CAmindPDFApp::OnBeforeResizePage(iAmdEdt_Document *pDoc, int iPage, const PDSDK_FloatRect *pMediaBox, const PDSDK_FloatRect *pCropBox)
{
	int iEvents = m_arrPPOEvents.GetSize();
	for (int i = 0; i < iEvents; i++) {
		iAmdEdt_PPOEvent* pEvent = m_arrPPOEvents.GetAt(i);
		if (pEvent) {
			pEvent->OnBeforeResizePage(pDoc, iPage, pMediaBox, pCropBox);
		}
	}
}
void CAmindPDFApp::OnAfterResizePage(iAmdEdt_Document *pDoc, int iPage, const PDSDK_FloatRect *pMediaBox, const PDSDK_FloatRect *pCropBox)
{
	int iEvents = m_arrPPOEvents.GetSize();
	for (int i = 0; i < iEvents; i++) {
		iAmdEdt_PPOEvent* pEvent = m_arrPPOEvents.GetAt(i);
		if (pEvent) {
			pEvent->OnAfterResizePage(pDoc, iPage, pMediaBox, pCropBox);
		}
	}
}
void CAmindPDFApp::OnBeforeExtractPage(iAmdEdt_Document *pDoc, const CUIntArray &arrSrcPages, IPDF_Document* pDstDoc)
{
	int iEvents = m_arrPPOEvents.GetSize();
	for (int i = 0; i < iEvents; i++) {
		iAmdEdt_PPOEvent* pEvent = m_arrPPOEvents.GetAt(i);
		if (pEvent) {
			pEvent->OnBeforeExtractPage(pDoc, arrSrcPages, pDstDoc);
		}
	}
}
void CAmindPDFApp::OnAfterExtractPage(iAmdEdt_Document *pDoc, const CUIntArray &arrSrcPages, IPDF_Document* pDstDoc)
{
	int iEvents = m_arrPPOEvents.GetSize();
	for (int i = 0; i < iEvents; i++) {
		iAmdEdt_PPOEvent* pEvent = m_arrPPOEvents.GetAt(i);
		if (pEvent) {
			pEvent->OnAfterExtractPage(pDoc, arrSrcPages, pDstDoc);
		}
	}
}
void CAmindPDFApp::OnBeforeModifyPageAttr(iAmdEdt_Document *pDoc, int nStart, int nCount)
{
	int iEvents = m_arrPPOEvents.GetSize();
	for (int i = 0; i < iEvents; i++) {
		iAmdEdt_PPOEvent* pEvent = m_arrPPOEvents.GetAt(i);
		if (pEvent) {
			pEvent->OnBeforeModifyPageAttr(pDoc, nStart, nCount);
		}
	}
}
void CAmindPDFApp::OnAfterModifyPageAttr(iAmdEdt_Document *pDoc, int nStart, int nCount)
{
	int iEvents = m_arrPPOEvents.GetSize();
	for (int i = 0; i < iEvents; i++) {
		iAmdEdt_PPOEvent* pEvent = m_arrPPOEvents.GetAt(i);
		if (pEvent) {
			pEvent->OnAfterModifyPageAttr(pDoc, nStart, nCount);
		}
	}
}
void CAmindPDFApp::OnBeforeMovePages(iAmdEdt_Document *pDoc, int nMoveTo, const CUIntArray& pArrToMove)
{
	int iEvents = m_arrPPOEvents.GetSize();
	for (int i = 0; i < iEvents; i++) {
		iAmdEdt_PPOEvent* pEvent = m_arrPPOEvents.GetAt(i);
		if (pEvent) {
			pEvent->OnBeforeMovePages(pDoc, nMoveTo, pArrToMove);
		}
	}
}
void CAmindPDFApp::OnAfterMovePages(iAmdEdt_Document *pDoc, int nMoveTo, const CUIntArray& pArrToMove)
{
	int iEvents = m_arrPPOEvents.GetSize();
	for (int i = 0; i < iEvents; i++) {
		iAmdEdt_PPOEvent* pEvent = m_arrPPOEvents.GetAt(i);
		if (pEvent) {
			pEvent->OnAfterMovePages(pDoc, nMoveTo, pArrToMove);
		}
	}
}
void CAmindPDFApp::OnAfterPageDictInserted(IPDF_Document *pDestDoc, int nInsertAt, IPDF_Document *pSrcDoc, const CUIntArray &arrSrcPages, BOOL bEntireDoc)
{
	int iEvents = m_arrPPOEvents.GetSize();
	for (int i = 0; i < iEvents; i++) {
		iAmdEdt_PPOEvent* pEvent = m_arrPPOEvents.GetAt(i);
		if (pEvent) {
			pEvent->OnAfterPageDictInserted(pDestDoc, nInsertAt, pSrcDoc, arrSrcPages, bEntireDoc);
		}
	}
}
void CAmindPDFApp::ActiveByKey(const CString& csKey)
{
	m_pLicenseMgr->DoActivatByKey(csKey);
}
void CAmindPDFApp::DoLogin()
{

	
	{
		if (!IsLogin()) {
			AmdEdtLoginDlg dlg;
			dlg.DoModal();
		}
		
	}
}
void CAmindPDFApp::Login(const CString& csEmail, const CString& csPwd)
{
	CStringA csToken;
	m_pLicenseMgr->Login(csEmail, csPwd, csToken);
}
void CAmindPDFApp::Logout()
{
	m_pLicenseMgr->Logout2();
	
}
BOOL CAmindPDFApp::IsLogin()
{
	return m_pLicenseMgr->IsLogin();
}

BOOL CAmindPDFApp::NeedLogoutOnOtherDevice()
{
	return m_pLicenseMgr->NeedLogoutOnOtherDevice();
}
BOOL CAmindPDFApp::GetCurLoginUser(CString& csUser)
{
	
	BOOL bKey = FALSE;
	CStringA csKey;
	CString csPwd;
	CStringA csToken;
	BOOL bWeixin = FALSE;
	CString csExpireDate;
	CString csRefreshToken;
	if (!m_pLicenseMgr->GetLocalLicenseToken(bKey, csKey, bWeixin, csToken, csUser, csPwd, csExpireDate, csRefreshToken)){
		csUser = m_pLicenseMgr->GetUser();
	}
	if (bKey && !csKey.IsEmpty()) {
		csUser = _Utf8ToUnicode(csKey);
	}
	
	
	if (csUser.IsEmpty()) {
		csUser = m_pLicenseMgr->GetDisplayName();
	}
	if (!csUser.IsEmpty()) {
		if (bKey) {
			return 1;
		}
		return 2;
	}
	return FALSE;
}

BOOL CAmindPDFApp::GetStoreUserInfo(BOOL& bKey, BOOL& bWeixin, CString& csUser, CString& csPwd, CString& csToken)
{
	
	bKey = FALSE;
	bWeixin = FALSE;
	csPwd.Empty();
	csUser.Empty();
	csToken.Empty();

	if (!m_pLicenseMgr->IsLogin()) {
		return FALSE;
	}

	csToken = _Utf8ToUnicode(m_pLicenseMgr->GetLoginTocken());
	csUser = m_pLicenseMgr->GetUser();
	
	
	if (csUser.IsEmpty()) {
		csUser = m_pLicenseMgr->GetDisplayName();
	}
	return !csToken.IsEmpty();
}

void CAmindPDFApp::QueryLicense()
{
	
	m_pLicenseMgr->QueryLicenseFromServer2(CString());

	m_bCheckedLicense = TRUE;

	if (IsLogin()) {
		CMainFrame* pFrm = (CMainFrame*)m_pMainWnd;
		if (pFrm) {
			pFrm->OnHasLicense();
		}
	}

}
BOOL CAmindPDFApp::HasLicense()
{
	return m_pLicenseMgr->HasLicense();
}
BOOL CAmindPDFApp::IsTrial()
{
	return m_pLicenseMgr->IsTrial();
}
int CAmindPDFApp::GetTrialDays()
{
	return m_pLicenseMgr->GetLeaveDays();
}
int CAmindPDFApp::GetLicenseType() {
	return m_pLicenseMgr->GetLicenseType();
}

void CAmindPDFApp::DoLicenseEvent()
{
	int nEvents = m_arrLicenseEvents.GetSize();
	for (int i = 0; i < nEvents; i++) {

	}
}
BOOL CAmindPDFApp::GetLocalLicenseToken(BOOL& bKey, CStringA& csKey, BOOL& bWeixin, CStringA& csStoreToken, CString& csUser, CString& csPwd)
{
	CString csExpireDate;
	CString csRefreshToken;
	return m_pLicenseMgr->GetLocalLicenseToken(bKey, csKey, bWeixin, 
		csStoreToken, csUser, csPwd, csExpireDate, csRefreshToken);
}

BOOL CAmindPDFApp::DeleteLocalLicense()
{
	m_pLicenseMgr->DeleteLicense();
	return TRUE;
}
int CAmindPDFApp::AiTranslateJson(const char* pszRequestJson, char* pszResultJson, int cchMax, int* pnError)
{
	(void)pszRequestJson; (void)pszResultJson; (void)cchMax;
	if (pnError) *pnError = -1;
	return 0; 
}

int CAmindPDFApp::RequestAiConsent(const char* pszDataSummaryJson, const char* pszPurpose,
                                   char* pszToken, int cchMax)
{
	if (!pszToken || cchMax <= 1) return 0;
	CString csPurpose = AmdUtf8ToW(CStringA(pszPurpose ? pszPurpose : ""));
	CString csSummary = AmdUtf8ToW(CStringA(pszDataSummaryJson ? pszDataSummaryJson : ""));
	if (csSummary.GetLength() > 800) csSummary = csSummary.Left(800);

	
	
	wchar_t szTest[8] = { 0 };
	const bool bTestHost = ::GetEnvironmentVariableW(L"ARKOPDF_PLUGIN_TEST", szTest, 8) > 0;
	if (bTestHost)
	{
		amdplugin::LogText(CString(L"[amdtest] consent auto-accepted purpose=") + csPurpose);
	}
	else
	{
		CString msg = L"The plugin wants to send this document's text to the AI service for analysis.";
		msg += L"\n\nPurpose: ";
		msg += csPurpose;
		msg += L"\nData: ";
		msg += csSummary;
		msg += L"\n\nOnly structured text is sent; the original PDF is not uploaded.";
		msg += L"\n\nAllow this?";
		if (AfxMessageBox(msg, MB_YESNO | MB_ICONWARNING | MB_DEFBUTTON2) != IDYES)
			return 0;
	}

	CString token;
	token.Format(L"%08lx%08lx%08lx", GetTickCount(), (DWORD)GetCurrentProcessId(), (DWORD)rand());
	m_csAiConsentToken = token;
	m_csAiConsentPurpose = csPurpose;
	m_dwAiConsentExpire = GetTickCount() + 10 * 60 * 1000;
	CStringA aToken = AmdWToUtf8(token);
	strncpy_s(pszToken, cchMax, (LPCSTR)aToken, _TRUNCATE);
	return 1;
}

int CAmindPDFApp::AiPluginRunJson(const char* pszRequestJson, const char* pszConsentToken,
                                  char* pszResultJson, int cchMax, int* pnError)
{
	(void)pszRequestJson; (void)pszConsentToken; (void)pszResultJson; (void)cchMax;
	if (pnError) *pnError = -1;
	return 0; 
}












static CString NetHostOf(const CString& url)
{
	const int i = url.Find(L"://");
	if (i < 0) return CString();
	CString rest = url.Mid(i + 3);
	int end = rest.FindOneOf(L"/?#");
	CString hp = end >= 0 ? rest.Left(end) : rest;
	int at = hp.ReverseFind(L'@');
	if (at >= 0) hp = hp.Mid(at + 1);	
	if (hp.Left(1) == L"[") {
		int rb = hp.Find(L']');
		hp = rb > 0 ? hp.Mid(1, rb - 1) : CString();
	} else {
		int colon = hp.Find(L':');
		if (colon >= 0) hp = hp.Left(colon);
	}
	hp.MakeLower();
	return hp;
}

static bool NetHostLooksLikeIp(const CString& h)
{
	if (h.IsEmpty()) return true;
	for (int i = 0; i < h.GetLength(); ++i) {
		const wchar_t c = h[i];
		if (!((c >= L'0' && c <= L'9') || c == L'.' || c == L':')) return false;
	}
	return true;
}

static bool NetHostIsBlockedName(const CString& h)
{
	if (h.IsEmpty()) return true;
	if (h == L"localhost" || h == L"localhost.localdomain") return true;
	if (h.Right(6) == L".local" || h.Right(9) == L".internal" || h.Right(12) == L".localdomain")
		return true;
	return false;
}

static bool NetSockaddrIsPrivate(const sockaddr* sa)
{
	if (sa == NULL) return true;
	if (sa->sa_family == AF_INET) {
		const sockaddr_in* v4 = (const sockaddr_in*)sa;
		const unsigned char* b = (const unsigned char*)&v4->sin_addr.s_addr;
		if (b[0] == 0 || b[0] == 10 || b[0] == 127) return true;
		if (b[0] == 169 && b[1] == 254) return true;
		if (b[0] == 172 && b[1] >= 16 && b[1] <= 31) return true;
		if (b[0] == 192 && b[1] == 168) return true;
		if (b[0] == 100 && b[1] >= 64 && b[1] <= 127) return true;
		if (b[0] >= 224) return true;
		return false;
	}
	if (sa->sa_family == AF_INET6) {
		const sockaddr_in6* v6 = (const sockaddr_in6*)sa;
		const unsigned char* b = v6->sin6_addr.s6_addr;
		bool allZero = true;
		for (int i = 0; i < 16; ++i) if (b[i] != 0) { allZero = false; break; }
		if (allZero) return true;
		if (b[0] == 0 && b[1] == 0 && b[2] == 0 && b[3] == 0 && b[4] == 0 && b[5] == 0 &&
		    b[6] == 0 && b[7] == 0 && b[8] == 0 && b[9] == 0 && b[10] == 0 && b[11] == 0 &&
		    b[12] == 0 && b[13] == 0 && b[14] == 0 && b[15] == 1) return true;	
		if ((b[0] & 0xfe) == 0xfc) return true;	
		if (b[0] == 0xfe && (b[1] & 0xc0) == 0x80) return true;	
		if (b[0] == 0xff) return true;	
		return false;
	}
	return true;
}

static bool NetHostResolvesPrivate(const CString& h)
{
	WSADATA wsa;
	if (::WSAStartup(MAKEWORD(2, 2), &wsa) != 0) return true;	
	addrinfo hints = {};
	hints.ai_family = AF_UNSPEC;
	hints.ai_socktype = SOCK_STREAM;
	addrinfo* res = NULL;
	CStringA a = AmdWToUtf8(h);
	const int rc = ::getaddrinfo(a.GetString(), "443", &hints, &res);
	bool priv = (rc != 0) || (res == NULL);
	for (addrinfo* p = res; p != NULL && !priv; p = p->ai_next)
		if (NetSockaddrIsPrivate(p->ai_addr)) priv = true;
	if (res != NULL) ::freeaddrinfo(res);
	::WSACleanup();
	return priv;
}

static CString NetJoinHosts(const std::vector<CString>& hosts)
{
	CString out;
	for (size_t i = 0; i < hosts.size(); ++i) {
		if (i > 0) out += L"|";
		out += hosts[i];
	}
	return out;
}

static CString NetMakeToken()
{
	CString token;
	token.Format(L"%08lx%08lx%08lx", ::GetTickCount(), (DWORD)::GetCurrentProcessId(), (DWORD)rand());
	return token;
}


static CString NetResolveUrl(const CString& base, const CString& loc)
{
	if (loc.Left(5).CompareNoCase(L"https:") == 0 || loc.Left(4).CompareNoCase(L"http:") == 0)
		return loc;
	const int sch = base.Find(L"://");
	if (sch < 0) return CString();
	if (loc.Left(2) == L"//") return base.Left(sch + 1) + loc;
	const int pathStart = base.Find(L"/", sch + 3);
	const CString origin = pathStart >= 0 ? base.Left(pathStart) : base;
	if (loc.Left(1) == L"/") return origin + loc;
	CString dir = pathStart >= 0 ? base.Left(base.ReverseFind(L'/') + 1) : base + L"/";
	return dir + loc;
}

static void NetFillMeta(Json::Value& meta, DWORD status, const CString& contentType,
                        size_t bytes, const CString& finalUrl, bool truncated, const char* error)
{
	meta["status"] = (int)status;
	meta["contentType"] = AmdWToUtf8(contentType).GetString();
	meta["bytes"] = (Json::UInt)bytes;
	meta["url"] = AmdWToUtf8(finalUrl).GetString();
	meta["truncated"] = truncated;
	if (error != NULL && error[0] != 0) meta["error"] = error;
	else meta["error"] = Json::Value(Json::nullValue);
}

int CAmindPDFApp::RequestNetworkConsent(const char* pszHostsJson, const char* pszPurpose,
                                        char* pszToken, int cchMax)
{
	if (pszToken == NULL || cchMax <= 1) return 0;
	pszToken[0] = 0;

	Json::Value hosts;
	Json::Reader rd;
	if (pszHostsJson == NULL || !rd.parse(pszHostsJson, hosts) || !hosts.isArray() ||
	    hosts.size() == 0 || hosts.size() > 8) {
		amdplugin::LogText(L"[net] consent rejected: bad hosts json");
		return 0;
	}
	std::vector<CString> list;
	for (Json::ArrayIndex i = 0; i < hosts.size(); ++i) {
		if (!hosts[i].isString()) return 0;
		CString h = AmdUtf8ToW(CStringA(hosts[i].asString().c_str()));
		h.Trim();
		h.MakeLower();
		if (h.IsEmpty() || h.Find(L"://") >= 0 || h.Find(L"/") >= 0 ||
		    NetHostLooksLikeIp(h) || NetHostIsBlockedName(h))
			return 0;
		list.push_back(h);
	}
	const CString csHosts = NetJoinHosts(list);
	const CString csPurpose = AmdUtf8ToW(CStringA(pszPurpose ? pszPurpose : ""));

	
	if (!m_csNetConsentToken.IsEmpty() && ::GetTickCount() <= m_dwNetConsentExpire &&
	    m_csNetConsentHosts == csHosts && m_csNetConsentPurpose == csPurpose) {
		CStringA aToken = AmdWToUtf8(m_csNetConsentToken);
		strncpy_s(pszToken, cchMax, (LPCSTR)aToken, _TRUNCATE);
		return 1;
	}

	wchar_t szTest[8] = { 0 };
	const bool bTestHost = ::GetEnvironmentVariableW(L"ARKOPDF_PLUGIN_TEST", szTest, 8) > 0;
	if (bTestHost) {
		CString log;
		log.Format(L"[amdtest] net consent auto-accepted hosts=%s", (LPCTSTR)csHosts);
		amdplugin::LogText(log);
	} else {
		CString msg = L"A plugin wants to access the internet.\n\n";
		msg += L"Purpose: ";
		msg += csPurpose.IsEmpty() ? L"(not stated)" : (LPCTSTR)csPurpose;
		msg += L"\n\nIt will contact:\n";
		for (size_t i = 0; i < list.size(); ++i) {
			msg += L"  - ";
			msg += list[i];
			msg += L"\n";
		}
		msg += L"\nOnly the request data the plugin prepares is sent. The open document is "
		       L"not uploaded automatically.\n\nAllow for 10 minutes?";
		if (AfxMessageBox(msg, MB_YESNO | MB_ICONWARNING | MB_DEFBUTTON2) != IDYES) {
			amdplugin::LogText(L"[net] consent denied");
			return 0;
		}
	}

	m_csNetConsentToken = NetMakeToken();
	m_csNetConsentPurpose = csPurpose;
	m_csNetConsentHosts = csHosts;
	m_dwNetConsentExpire = ::GetTickCount() + 10 * 60 * 1000;
	CStringA aToken = AmdWToUtf8(m_csNetConsentToken);
	strncpy_s(pszToken, cchMax, (LPCSTR)aToken, _TRUNCATE);
	return 1;
}

int CAmindPDFApp::HttpRequest(const char* pszRequestJson, const char* pszConsentToken,
                              char* pszBodyOut, int cchBody, char* pszMetaOut, int cchMeta,
                              int* pnError)
{
	if (pnError) *pnError = 0;
	if (pszRequestJson == NULL || pszBodyOut == NULL || cchBody <= 1 || pszMetaOut == NULL ||
	    cchMeta <= 1)
		return 0;
	pszBodyOut[0] = 0;
	pszMetaOut[0] = 0;

	Json::Value meta(Json::objectValue);
	NetFillMeta(meta, 0, CString(), 0, CString(), false, "not_sent");
	Json::FastWriter metaWriter;
	auto flushMeta = [&]() {
		const std::string m = metaWriter.write(meta);
		strncpy_s(pszMetaOut, cchMeta, m.c_str(), _TRUNCATE);
	};
	auto fail = [&](int err, const char* why) {
		if (pnError) *pnError = err;
		meta["error"] = why;
		flushMeta();
		CString log;
		log.Format(L"[net] request failed code=%d reason=%S", err, why);
		amdplugin::LogText(log);
		return 0;
	};

	
	if (m_csNetConsentToken.IsEmpty() || ::GetTickCount() > m_dwNetConsentExpire)
		return fail(-1, "consent_missing_or_expired");
	if (pszConsentToken == NULL || m_csNetConsentToken != AmdUtf8ToW(CStringA(pszConsentToken)))
		return fail(-1, "consent_token_mismatch");

	Json::Value req;
	Json::Reader rd;
	if (!rd.parse(pszRequestJson, req) || !req.isObject())
		return fail(-1, "bad_request_json");

	CString method = L"GET";
	if (req.isMember("method") && req["method"].isString())
		method = AmdUtf8ToW(CStringA(req["method"].asString().c_str()));
	method.MakeUpper();
	if (method != L"GET" && method != L"POST" && method != L"PUT" && method != L"DELETE")
		return fail(-1, "bad_method");

	CString url = req.isMember("url") && req["url"].isString()
	                  ? AmdUtf8ToW(CStringA(req["url"].asString().c_str()))
	                  : CString();
	if (url.IsEmpty() || url.GetLength() > 2048)
		return fail(-2, "bad_url");

	const CString origHost = NetHostOf(url);
	if (origHost.IsEmpty() || NetHostLooksLikeIp(origHost) || NetHostIsBlockedName(origHost))
		return fail(-2, "host_not_allowed");
	bool allowed = false;
	{
		const CString joined = L"|" + m_csNetConsentHosts + L"|";
		allowed = joined.Find(L"|" + origHost + L"|") >= 0;
	}
	if (!allowed) return fail(-2, "host_not_consented");
	if (NetHostResolvesPrivate(origHost)) return fail(-2, "host_resolves_private");

	
	wchar_t szTest[8] = { 0 };
	const bool bTestHost = ::GetEnvironmentVariableW(L"ARKOPDF_PLUGIN_TEST", szTest, 8) > 0;
	CString finalUrl = url;
	if (bTestHost) {
		wchar_t szMap[4096] = { 0 };
		if (::GetEnvironmentVariableW(L"ARKOPDF_PLUGIN_TEST_HTTP_MAP", szMap, 4096) > 0) {
			Json::Value map;
			Json::Reader mrd;
			const std::string mapText = AmdWToUtf8(szMap).GetString();
			const std::string hostKey = AmdWToUtf8(origHost).GetString();
			if (mrd.parse(mapText, map) && map.isObject() && map.isMember(hostKey)) {
				CString base = AmdUtf8ToW(CStringA(map[hostKey].asString().c_str()));
				base.TrimRight(L"/");
				const int i = url.Find(L"://");
				const int slash = i >= 0 ? url.Find(L"/", i + 3) : -1;
				finalUrl = base + (slash >= 0 ? url.Mid(slash) : CString());
			}
		}
	}

	int timeoutMs = 15000;
	if (req.isMember("timeoutMs") && req["timeoutMs"].isInt())
		timeoutMs = req["timeoutMs"].asInt();
	if (timeoutMs < 1000) timeoutMs = 1000;
	if (timeoutMs > 30000) timeoutMs = 30000;
	int maxBytes = 1048576;
	if (req.isMember("maxBytes") && req["maxBytes"].isInt())
		maxBytes = req["maxBytes"].asInt();
	if (maxBytes < 65536) maxBytes = 65536;
	if (maxBytes > 4 * 1024 * 1024) maxBytes = 4 * 1024 * 1024;

	CString body;
	if (req.isMember("body") && req["body"].isString() && method != L"GET")
		body = AmdUtf8ToW(CStringA(req["body"].asString().c_str()));
	if (body.GetLength() > 262144) return fail(-1, "request_body_too_large");

	CString headers;
	if (req.isMember("headers") && req["headers"].isObject()) {
		const Json::Value::Members keys = req["headers"].getMemberNames();
		if (keys.size() > 16) return fail(-1, "too_many_headers");
		for (size_t i = 0; i < keys.size(); ++i) {
			const CString name = AmdUtf8ToW(CStringA(keys[i].c_str()));
			const CString value = req["headers"][keys[i]].isString()
			                          ? AmdUtf8ToW(CStringA(req["headers"][keys[i]].asString().c_str()))
			                          : CString();
			if (name.FindOneOf(L"\r\n:") >= 0 || value.FindOneOf(L"\r\n") >= 0 ||
			    value.GetLength() > 1024)
				return fail(-1, "bad_header");
			if (name.CompareNoCase(L"Host") == 0 || name.CompareNoCase(L"Content-Length") == 0)
				continue;
			headers += name + L": " + value + L"\r\n";
		}
	}

	std::string out;
	DWORD lastStatus = 0;
	CString finalUsed = finalUrl;
	CString contentType;
	bool truncated = false;

	for (int hop = 0; hop <= 3; ++hop) {
		const bool https = finalUsed.Left(6).CompareNoCase(L"https:") == 0;
		if (!https && !bTestHost) return fail(-2, "https_required");

		wchar_t host[512] = { 0 };
		wchar_t path[4096] = { 0 };
		URL_COMPONENTS uc = {};
		uc.dwStructSize = sizeof(uc);
		uc.lpszHostName = host;
		uc.dwHostNameLength = _countof(host);
		uc.lpszUrlPath = path;
		uc.dwUrlPathLength = _countof(path);
		if (!::WinHttpCrackUrl(finalUsed, 0, 0, &uc)) return fail(-2, "bad_url");

		HINTERNET session = ::WinHttpOpen(L"ArkoPDF/1.0", WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY,
		                                  WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
		if (session == NULL)
			session = ::WinHttpOpen(L"ArkoPDF/1.0", WINHTTP_ACCESS_TYPE_DEFAULT_PROXY,
			                        WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
		if (session == NULL) return fail(-3, "winhttp_open_failed");
		::WinHttpSetTimeouts(session, timeoutMs, timeoutMs, timeoutMs, timeoutMs);

		const INTERNET_PORT port = uc.nPort != 0
		                               ? uc.nPort
		                               : (https ? INTERNET_DEFAULT_HTTPS_PORT
		                                        : INTERNET_DEFAULT_HTTP_PORT);
		HINTERNET connect = ::WinHttpConnect(session, host, port, 0);
		HINTERNET request = connect
		    ? ::WinHttpOpenRequest(connect, method, path, NULL, WINHTTP_NO_REFERER,
		                           WINHTTP_DEFAULT_ACCEPT_TYPES, https ? WINHTTP_FLAG_SECURE : 0)
		    : NULL;
		bool ok = false;
		if (request != NULL) {
			
			DWORD redir = WINHTTP_OPTION_REDIRECT_POLICY_NEVER;
			::WinHttpSetOption(request, WINHTTP_OPTION_REDIRECT_POLICY, &redir, sizeof(redir));
			CStringA aBody = AmdWToUtf8(body);
			LPCWSTR pszHeaders = headers.IsEmpty() ? WINHTTP_NO_ADDITIONAL_HEADERS : (LPCWSTR)headers;
			const DWORD bodyLen = method == L"GET" ? 0 : (DWORD)aBody.GetLength();
			LPVOID pBody = bodyLen > 0 ? (LPVOID)aBody.GetString() : NULL;
			ok = ::WinHttpSendRequest(request, pszHeaders, (DWORD)-1L, pBody, bodyLen, bodyLen, 0) &&
			     ::WinHttpReceiveResponse(request, NULL);
		}
		if (!ok) {
			if (request != NULL) ::WinHttpCloseHandle(request);
			if (connect != NULL) ::WinHttpCloseHandle(connect);
			::WinHttpCloseHandle(session);
			return fail(-3, "network_failed");
		}

		DWORD status = 0;
		DWORD len = sizeof(status);
		::WinHttpQueryHeaders(request, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
		                      WINHTTP_HEADER_NAME_BY_INDEX, &status, &len,
		                      WINHTTP_NO_HEADER_INDEX);
		lastStatus = status;

		if (status >= 300 && status < 400 && status != 304) {
			wchar_t loc[2048] = { 0 };
			DWORD locLen = sizeof(loc);
			const bool hasLoc = ::WinHttpQueryHeaders(
			    request, WINHTTP_QUERY_LOCATION, WINHTTP_HEADER_NAME_BY_INDEX, loc, &locLen,
			    WINHTTP_NO_HEADER_INDEX) != FALSE;
			if (hasLoc) {
				const CString next = NetResolveUrl(finalUsed, loc);
				const CString nextHost = NetHostOf(next);
				const CString joined = L"|" + m_csNetConsentHosts + L"|";
				::WinHttpCloseHandle(request);
				::WinHttpCloseHandle(connect);
				::WinHttpCloseHandle(session);
				if (hop >= 3) return fail(-3, "too_many_redirects");
				if (next.IsEmpty() || nextHost.IsEmpty() ||
				    joined.Find(L"|" + nextHost + L"|") < 0)
					return fail(-2, "redirect_host_not_consented");
				finalUsed = next;
				continue;
			}
		}

		DWORD ctypeLen = 0;
		if (::WinHttpQueryHeaders(request, WINHTTP_QUERY_CONTENT_TYPE, WINHTTP_HEADER_NAME_BY_INDEX,
		                          NULL, &ctypeLen, WINHTTP_NO_HEADER_INDEX) &&
		    ::GetLastError() == ERROR_INSUFFICIENT_BUFFER && ctypeLen >= sizeof(wchar_t)) {
			std::vector<wchar_t> buf(ctypeLen / sizeof(wchar_t) + 2, 0);
			if (::WinHttpQueryHeaders(request, WINHTTP_QUERY_CONTENT_TYPE,
			                          WINHTTP_HEADER_NAME_BY_INDEX, buf.data(), &ctypeLen,
			                          WINHTTP_NO_HEADER_INDEX))
				contentType = buf.data();
		}

		for (;;) {
			DWORD available = 0;
			if (!::WinHttpQueryDataAvailable(request, &available) || available == 0) break;
			const size_t room = (size_t)maxBytes >= out.size() ? (size_t)maxBytes - out.size() : 0;
			if (available > room) {
				std::vector<char> buf(room + 1);
				DWORD read = 0;
				if (room > 0) {
					::WinHttpReadData(request, buf.data(), (DWORD)room, &read);
					out.append(buf.data(), read);
				}
				truncated = true;
				break;
			}
			std::vector<char> buf(available);
			DWORD read = 0;
			if (!::WinHttpReadData(request, buf.data(), available, &read) || read == 0) break;
			out.append(buf.data(), read);
		}

		::WinHttpCloseHandle(request);
		::WinHttpCloseHandle(connect);
		::WinHttpCloseHandle(session);
		break;
	}

	const bool fits = out.size() + 1 <= (size_t)cchBody;
	const size_t copyLen = fits ? out.size() : (size_t)cchBody - 1;
	memcpy(pszBodyOut, out.data(), copyLen);
	pszBodyOut[copyLen] = 0;
	if (!fits) truncated = true;

	NetFillMeta(meta, lastStatus, contentType, out.size(), finalUsed, truncated, nullptr);
	flushMeta();

	if (!fits) {
		if (pnError) *pnError = -4;
	} else if (truncated) {
		if (pnError) *pnError = -4;
	}

	CString log;
	log.Format(L"[net] %s host=%s status=%lu bytes=%d truncated=%d",
	           (LPCTSTR)method, (LPCTSTR)origHost, lastStatus, (int)out.size(),
	           truncated ? 1 : 0);
	amdplugin::LogText(log);
	return 1;
}




static CString FeedbackQueueDir()
{
	wchar_t szBase[MAX_PATH] = { 0 };
	DWORD n = ::GetEnvironmentVariableW(L"LOCALAPPDATA", szBase, MAX_PATH);
	CString dir;
	if (n == 0 || n >= MAX_PATH)
		dir = L"C:\\ProgramData\\ArkoPDF\\feedback";
	else
		dir = CString(szBase) + L"\\ArkoPDF\\feedback";
	::CreateDirectoryW(dir, NULL);	
	return dir;
}

static BOOL QueueFeedbackPayload(const CStringA& aPayload)
{
	const CString dir = FeedbackQueueDir();
	CString path;
	path.Format(L"%s\\pending-%08lx-%08lx.json", (LPCTSTR)dir,
	            (DWORD)::GetTickCount(), (DWORD)::GetCurrentProcessId());
	FILE* fp = NULL;
	if (_wfopen_s(&fp, path, L"wb") != 0 || fp == NULL) return FALSE;
	const size_t wrote = fwrite(aPayload.GetString(), 1, (size_t)aPayload.GetLength(), fp);
	fclose(fp);
	return wrote == (size_t)aPayload.GetLength();
}

int CAmindPDFApp::SubmitPluginFeedback(const char* pszPayloadJson, int* pnError)
{
	(void)pszPayloadJson;
	if (pnError) *pnError = -1;
	return 0; 
}

static const Json::Value* AiJsonLookup(const Json::Value& root, const char* pszPath)
{
	if (!pszPath || pszPath[0] == 0) return NULL;
	CStringA path(pszPath);
	const Json::Value* cur = &root;
	int start = 0;
	while (start < path.GetLength())
	{
		int dot = path.Find('.', start);
		if (dot < 0) dot = path.GetLength();
		CStringA key = path.Mid(start, dot - start);
		if (!cur->isObject() || !cur->isMember(key.GetString())) return NULL;
		cur = &((*cur)[key.GetString()]);
		start = dot + 1;
	}
	return cur;
}

int CAmindPDFApp::JsonGetString(const char* pszJson, const char* pszPath, char* pszOut, int cchMax)
{
	if (!pszJson || !pszPath || !pszOut || cchMax <= 1) return 0;
	pszOut[0] = 0;
	Json::Value root; Json::Reader rd;
	if (!rd.parse(pszJson, root)) return 0;
	const Json::Value* v = AiJsonLookup(root, pszPath);
	if (!v) return 0;
	CStringA out;
	if (v->isString()) out = v->asString().c_str();
	else if (v->isBool()) out = v->asBool() ? "true" : "false";
	else if (v->isInt() || v->isUInt()) out.Format("%d", v->asInt());
	else if (v->isDouble()) out.Format("%.6g", v->asDouble());
	else return 0;
	strncpy_s(pszOut, cchMax, (LPCSTR)out, _TRUNCATE);
	return 1;
}

int CAmindPDFApp::JsonGetInt(const char* pszJson, const char* pszPath, int nDefault)
{
	if (!pszJson || !pszPath) return nDefault;
	Json::Value root; Json::Reader rd;
	if (!rd.parse(pszJson, root)) return nDefault;
	const Json::Value* v = AiJsonLookup(root, pszPath);
	if (!v) return nDefault;
	if (v->isInt() || v->isUInt() || v->isBool()) return v->asInt();
	if (v->isString())
	{
		const char* s = v->asString().c_str();
		if (s && s[0]) return atoi(s);
	}
	return nDefault;
}

int CAmindPDFApp::JsonArrayCount(const char* pszJson, const char* pszPath)
{
	if (!pszJson || !pszPath) return 0;
	Json::Value root; Json::Reader rd;
	if (!rd.parse(pszJson, root)) return 0;
	const Json::Value* v = AiJsonLookup(root, pszPath);
	return (v && v->isArray()) ? (int)v->size() : 0;
}

int CAmindPDFApp::JsonArrayObjectString(const char* pszJson, const char* pszPath, int nIndex,
                                        const char* pszKey, char* pszOut, int cchMax)
{
	if (!pszJson || !pszPath || !pszKey || !pszOut || cchMax <= 1) return 0;
	pszOut[0] = 0;
	Json::Value root; Json::Reader rd;
	if (!rd.parse(pszJson, root)) return 0;
	const Json::Value* v = AiJsonLookup(root, pszPath);
	if (!v || !v->isArray() || nIndex < 0 || nIndex >= (int)v->size()) return 0;
	const Json::Value& item = (*v)[(Json::ArrayIndex)nIndex];
	if (!item.isObject() || !item.isMember(pszKey)) return 0;
	const Json::Value& val = item[pszKey];
	if (!val.isString()) return 0;
	strncpy_s(pszOut, cchMax, val.asString().c_str(), _TRUNCATE);
	return 1;
}

int CAmindPDFApp::GetSaveToken(wchar_t* pszToken, int cchMax)
{
	(void)pszToken; (void)cchMax;
	return 0; 
}

int CAmindPDFApp::ConvertFile(const wchar_t* pszSrc, const wchar_t* pszTool, const wchar_t* pszDst)
{
	(void)pszSrc; (void)pszTool; (void)pszDst;
	return 0; 
}

int CAmindPDFApp::ExportDocx(const char* pszBlocksJson, const wchar_t* pszDstPath)
{
	if (!pszBlocksJson || !pszDstPath) return 0;
	Json::Value args;
	Json::Reader reader;
	if (!reader.parse(pszBlocksJson, args)) return 0;
	args["format"] = "docx";
	args["outputPath"] = (LPCSTR)_UnicodeToUtf8(pszDstPath);
	AgentToolResult out;
	return AgentExportDoc::Export(args, out) ? 1 : 0;
}

CStringA CAmindPDFApp::GetLoginTocken()
{
	return m_pLicenseMgr->GetLoginTocken();
}
void CAmindPDFApp::DoSelSignChanged(const CString& csSign)
{
	int nEvents = m_arrPlaceSignEvents.GetSize();
	for (int i = 0; i < nEvents; i++) {
		iAmdEdt_PlaceSignEvent* pEvent = m_arrPlaceSignEvents.GetAt(i);
		if (pEvent) {
			pEvent->OnSelSignChanged(csSign);
		}
	}
}



void CAmindPDFApp::SetAnnotCurrentColor(int nAnnotType, unsigned int color)
{
	if (nAnnotType <= ANNOT_TYPE_UNKNOW || nAnnotType >= ANNOT_TYPE_APK) {
		return;
	}
	m_lsAnnotCurColors[nAnnotType] = color;
}
unsigned int CAmindPDFApp::GetAnnotCurrentColor(int nAnnotType)
{
	if (nAnnotType <= ANNOT_TYPE_UNKNOW || nAnnotType >= ANNOT_TYPE_APK) {
		return (unsigned int)-1;
	}
	return m_lsAnnotCurColors[nAnnotType];
}
void CAmindPDFApp::OnAppMinimized(iAmdEdt_PageView* pPageView) {
	int n = m_arrTools.GetSize();
	for (int i = 0; i < n; i++) {
		iAmdEdt_Tool* pTool = m_arrTools[i];
		if (pTool) {
			pTool->OnAppMinimized(pPageView);
		}
	}
}
void CAmindPDFApp::RegisterMainToolGroupEvent(iAmdEdt_MainToolGroupEvent* pEvent)
{
	m_arrMainToolGroupEvents.Add(pEvent);
}
void CAmindPDFApp::RemoveMainToolGroupEvent(iAmdEdt_MainToolGroupEvent* pEvent)
{
	int n = m_arrMainToolGroupEvents.GetSize();
	for (int i = 0; i < n; i++) {
		iAmdEdt_MainToolGroupEvent* p = m_arrMainToolGroupEvents[i];
		if (p && p == pEvent) {
			m_arrMainToolGroupEvents.RemoveAt(i);
			return;
		}
	}
}
void CAmindPDFApp::OnSelectMainToolGroup(UINT iGroup)
{
	int n = m_arrMainToolGroupEvents.GetSize();
	for (int i = 0; i < n; i++) {
		iAmdEdt_MainToolGroupEvent* pEvent = m_arrMainToolGroupEvents[i];
		if (pEvent) {
			pEvent->OnSetMainToolGroup(iGroup);
		}
	}
}


CAmdEdt_LicenseMgr::CAmdEdt_LicenseMgr()
{
	m_bLogin = FALSE;
	m_bLicense = FALSE;
	m_bTrail = TRUE;
	m_bNeedLogin = FALSE;
	m_nLeaveDays = 0;
	m_bLoginButNoLicense = FALSE;
	m_bNeedActivateEmail = FALSE;
	m_bNeedLogout = FALSE;
	m_bNoUserExist = FALSE;
	m_bErroPwd = FALSE;
	m_bKeyMode = FALSE;
	m_nLicenseType = -1;
	m_bExpireToken = FALSE;
	m_bLoadLocalLicense = FALSE;
	m_bWeiXinMode = FALSE;
	m_errCode = 65535;
	m_bRefreshedLoginToken = FALSE;
	m_bBindPhone = FALSE;

	m_pAccount = NULL;

	m_uSessionGen = 0;      

	::InitializeCriticalSection(&m_csAuth);
	m_bLastCreatedAccount = FALSE;
}
CAmdEdt_LicenseMgr::~CAmdEdt_LicenseMgr()
{
	::DeleteCriticalSection(&m_csAuth);
}





void CAmdEdt_LicenseMgr::QueryLicenseFromServer()
{
	QueryLicenseFromServer2(CString());
}






namespace {

class CAmdAuthLock
{
public:
	







	explicit CAmdAuthLock(CRITICAL_SECTION& cs, LPCWSTR pszWho = NULL)
		: m_pcs(&cs), m_pszWho(pszWho)
	{
		const DWORD dwTid = ::GetCurrentThreadId();
		if (m_pszWho != NULL) {
			CString cs;
			cs.Format(_T("lock: 等 m_csAuth  ← %s (tid=%u)"), m_pszWho, (unsigned)dwTid);
			AmdLogApi(cs);
		}
		::EnterCriticalSection(m_pcs);
		if (m_pszWho != NULL) {
			CString cs;
			cs.Format(_T("lock: 进 m_csAuth  ✓ %s (tid=%u)"), m_pszWho, (unsigned)dwTid);
			AmdLogApi(cs);
		}
	}
	~CAmdAuthLock()
	{
		::LeaveCriticalSection(m_pcs);
		if (m_pszWho != NULL) {
			CString cs;
			cs.Format(_T("lock: 出 m_csAuth    %s (tid=%u)"), m_pszWho, (unsigned)::GetCurrentThreadId());
			AmdLogApi(cs);
		}
	}
private:
	CRITICAL_SECTION* m_pcs;
	LPCWSTR m_pszWho;
	CAmdAuthLock(const CAmdAuthLock&);
	CAmdAuthLock& operator=(const CAmdAuthLock&);
};







#define AMD_AUTH_LOCK(cs) CAmdAuthLock amdAuthLock##__LINE__(cs, __FUNCTIONW__)

} 



namespace
{
	





	BOOL g_bLoginBroadcastMissed = FALSE;
}

void AmdBroadcastLoginSucceeded()
{
	CWnd* pMain = AfxGetMainWnd();
	if (pMain != NULL && pMain->GetSafeHwnd() != NULL) {
		




		pMain->PostMessage(WM_LOGIN_SUCCEEDED);
		return;
	}
	g_bLoginBroadcastMissed = TRUE;
}

BOOL AmdConsumeMissedLoginBroadcast()
{
	if (!g_bLoginBroadcastMissed) {
		return FALSE;
	}
	g_bLoginBroadcastMissed = FALSE;
	return TRUE;
}





BOOL CAmdEdt_LicenseMgr::ReadOnlyFetch(EAccountReadOnly what, LPCTSTR pszNext, CStringA& aBody)
{
	IAccountService* pSvc = NULL;
	CAccountRequestCtx ctx;
	unsigned uGenSnap = 0;
	BOOL bCanSplit = FALSE;

	
	{
		AMD_AUTH_LOCK(m_csAuth);
		uGenSnap = m_uSessionGen;
		pSvc = Account();
		bCanSplit = (pSvc != NULL) && pSvc->CaptureRequestCtx(ctx);
	}

	if (!bCanSplit) {
		
		
		return ReadOnlyFetchLocked(what, pszNext, aBody);
	}

	
	CApiError err;
	BOOL bSessionInvalid = FALSE;
	const BOOL bOk = pSvc->FetchReadOnlyBody(ctx, what, pszNext, aBody, &err, &bSessionInvalid);

	
	
	
	
	if (bSessionInvalid) {
		AMD_AUTH_LOCK(m_csAuth);
		if (m_uSessionGen == uGenSnap) {
			pSvc->DropSession();   
			m_uSessionGen++;       
		}
	}
	return bOk;
}

BOOL CAmdEdt_LicenseMgr::ReadOnlyFetchLocked(EAccountReadOnly what, LPCTSTR pszNext,
                                             CStringA& aBody)
{
	AMD_AUTH_LOCK(m_csAuth);

	CApiError err;
	IAccountService* pSvc = Account();
	if (pSvc == NULL) {
		aBody.Empty();
		return FALSE;
	}

	switch (what) {
	case kAccountReadUiConfig:       return pSvc->GetUiConfigBody(aBody, &err);
	case kAccountReadMyPlugins:      return pSvc->GetMyPluginsBody(aBody, &err);
	case kAccountReadPluginCatalog:  return pSvc->GetPluginCatalogBody(aBody, &err);
	case kAccountReadPrivatePlugins: return pSvc->GetPrivatePluginsBody(aBody, &err);
	case kAccountReadTenantPlugins:  return pSvc->GetTenantPluginsBody(aBody, &err);
	case kAccountReadRevocations:    return pSvc->GetRevocationListBody(aBody, &err);
	case kAccountReadHandoffTicket:  return pSvc->GetHandoffTicket(pszNext, aBody, &err);
	default:
		aBody.Empty();
		return FALSE;
	}
}

BOOL CAmdEdt_LicenseMgr::FetchUiConfigBody(CStringA& aBody)
{
	return ReadOnlyFetch(kAccountReadUiConfig, NULL, aBody);
}







BOOL CAmdEdt_LicenseMgr::ResetUiConfig(int nIfRevision, CStringA& aBody, CApiError* pErr)
{
	IAccountService* pSvc = NULL;
	CAccountRequestCtx ctx;
	unsigned uGenSnap = 0;
	BOOL bCanSplit = FALSE;

	
	{
		AMD_AUTH_LOCK(m_csAuth);
		uGenSnap = m_uSessionGen;
		pSvc = Account();
		bCanSplit = (pSvc != NULL) && pSvc->CaptureRequestCtx(ctx);
	}

	if (!bCanSplit) {
		
		AMD_AUTH_LOCK(m_csAuth);
		if (pSvc == NULL) {
			if (pErr != NULL) {
				pErr->Clear();
				pErr->nHttpStatus = 400;
				pErr->strCode = _T("unsupported");
			}
			return FALSE;
		}
		CApiError err;
		BOOL bSessionInvalid = FALSE;
		const BOOL bOk = pSvc->ResetUiConfigBody(ctx, nIfRevision, aBody, &err, &bSessionInvalid);
		if (pErr != NULL) { *pErr = err; }
		if (bSessionInvalid) {
			pSvc->DropSession();
			m_uSessionGen++;
		}
		return bOk;
	}

	
	CApiError err;
	BOOL bSessionInvalid = FALSE;
	const BOOL bOk = pSvc->ResetUiConfigBody(ctx, nIfRevision, aBody, &err, &bSessionInvalid);
	if (pErr != NULL) { *pErr = err; }

	
	if (bSessionInvalid) {
		AMD_AUTH_LOCK(m_csAuth);
		if (m_uSessionGen == uGenSnap) {
			pSvc->DropSession();
			m_uSessionGen++;
		}
	}
	return bOk;
}

BOOL CAmdEdt_LicenseMgr::FetchMyPluginsBody(CStringA& aBody)
{
	return ReadOnlyFetch(kAccountReadMyPlugins, NULL, aBody);
}

BOOL CAmdEdt_LicenseMgr::FetchPluginCatalogBody(CStringA& aBody)
{
	return ReadOnlyFetch(kAccountReadPluginCatalog, NULL, aBody);
}

BOOL CAmdEdt_LicenseMgr::FetchPrivatePluginsBody(CStringA& aBody)
{
	return ReadOnlyFetch(kAccountReadPrivatePlugins, NULL, aBody);
}

BOOL CAmdEdt_LicenseMgr::FetchTenantPluginsBody(CStringA& aBody)
{
	return ReadOnlyFetch(kAccountReadTenantPlugins, NULL, aBody);
}

BOOL CAmdEdt_LicenseMgr::FetchRevocationsBody(CStringA& aBody)
{
	return ReadOnlyFetch(kAccountReadRevocations, NULL, aBody);
}

BOOL CAmdEdt_LicenseMgr::FetchHandoffTicket(LPCTSTR pszNext, CStringA& aBody)
{
	return ReadOnlyFetch(kAccountReadHandoffTicket, pszNext, aBody);
}

CString CAmdEdt_LicenseMgr::MakeClientApiUrl(LPCTSTR pszPath)
{
	
	AMD_AUTH_LOCK(m_csAuth);
	return Account()->MakeClientApiUrl(pszPath);
}

CString CAmdEdt_LicenseMgr::MakeClientApiPath(LPCTSTR pszPath)
{
	AMD_AUTH_LOCK(m_csAuth);
	return Account()->MakeClientApiPath(pszPath);
}

CString CAmdEdt_LicenseMgr::GetSiteBaseUrl()
{
	AMD_AUTH_LOCK(m_csAuth);
	return Account()->GetSiteBaseUrl();
}

CString CAmdEdt_LicenseMgr::BuildPurchaseUrl(LPCTSTR pszAppLanguage, LPCTSTR pszEmail)
{
	
	AMD_AUTH_LOCK(m_csAuth);
	return Account()->BuildPurchaseUrl(pszAppLanguage, pszEmail);
}

BOOL CAmdEdt_LicenseMgr::QueryLicenseFromServer2(const CString& csAccount)
{
	
	UNREFERENCED_PARAMETER(csAccount);

	
	IAccountService& lm = *Account();
	CApiError err;
	unsigned uGenSnap = 0;
	BOOL bRefreshed = FALSE;
	BOOL bNeedNetwork = FALSE;

	
	{
		AMD_AUTH_LOCK(m_csAuth);
		uGenSnap = m_uSessionGen;
		if (lm.GetToken().IsEmpty()) {
			bNeedNetwork = TRUE;          
		} else {
			bRefreshed = lm.RestoreSession(&err);   
		}
	}

	
	if (bNeedNetwork) {
		bRefreshed = lm.RestoreSession(&err);
	}

	
	AMD_AUTH_LOCK(m_csAuth);
	if (m_uSessionGen != uGenSnap) {
		return FALSE;
	}
	if (!bRefreshed) {
		
		
		m_lastApiError = err;
		m_bLogin = FALSE;
		m_bNeedLogin = TRUE;
		m_bLicense = FALSE;
		m_bTrail = FALSE;
		m_nLeaveDays = 0;
		return FALSE;
	}

	m_bLogin = TRUE;
	m_bNeedLogin = FALSE;
	m_lastApiError.Clear();

	
	m_csUser = Account()->GetAccountEmail();
	
	m_csDisplayName = lm.GetDisplayName();

	
	
	if (lm.HasCachedMembership()) {
		ApplyMembership(lm.GetCachedMembership());
	} else {
		return FetchMembership();
	}
	return TRUE;
}

BOOL CAmdEdt_LicenseMgr::Login_VCode(const CString& csAccount, const CString& csCode)
{
	return Login_VCodeEx(csAccount, csCode, NULL, NULL);
}
BOOL CAmdEdt_LicenseMgr::Login_Pwd(const CString& csAccount, const CString& csPwd)
{
	return Login_PwdEx(csAccount, csPwd, NULL);
}






BOOL CAmdEdt_LicenseMgr::RequestCodeEx(const CString& csAccount, CApiError* pErr)
{
	AMD_AUTH_LOCK(m_csAuth);

	CApiError err;
	IAccountService& lm = *Account();
	const BOOL bOk = lm.RequestCode(csAccount, &err);
	if (pErr != NULL) { *pErr = err; }
	m_lastApiError = err;
	return bOk;
}

BOOL CAmdEdt_LicenseMgr::Login_VCodeEx(const CString& csAccount, const CString& csCode,
                                       CApiError* pErr, BOOL* pbCreatedAccount)
{
	AMD_AUTH_LOCK(m_csAuth);

	CApiError err;
	BOOL bCreated = FALSE;
	IAccountService& lm = *Account();
	const BOOL bOk = lm.VerifyCode(csAccount, csCode, &bCreated, &err);
	if (pErr != NULL)             { *pErr = err; }
	if (pbCreatedAccount != NULL) { *pbCreatedAccount = bCreated; }
	m_lastApiError = err;
	m_bLastCreatedAccount = bCreated;

	if (!bOk) {
		m_bLogin = FALSE;
		return FALSE;
	}

	m_csUser = csAccount;
	m_csDisplayName = lm.GetDisplayName();
	m_csPwd.Empty();
	m_bLogin = TRUE;
	m_bNeedLogin = FALSE;

	if (lm.HasCachedMembership()) {
		ApplyMembership(lm.GetCachedMembership());
	} else {
		FetchMembership();
	}
	return TRUE;
}

BOOL CAmdEdt_LicenseMgr::Login_PwdEx(const CString& csAccount, const CString& csPwd,
                                     CApiError* pErr)
{
	AMD_AUTH_LOCK(m_csAuth);

	CApiError err;
	IAccountService& lm = *Account();
	const BOOL bOk = lm.Login(csAccount, csPwd, &err);
	if (pErr != NULL) { *pErr = err; }
	m_lastApiError = err;

	if (!bOk) {
		m_bLogin = FALSE;
		return FALSE;
	}

	m_csUser = csAccount;
	m_csDisplayName = lm.GetDisplayName();
	m_csPwd = csPwd;
	m_bLogin = TRUE;
	m_bNeedLogin = FALSE;
	m_bLastCreatedAccount = FALSE;

	if (lm.HasCachedMembership()) {
		ApplyMembership(lm.GetCachedMembership());
	} else {
		FetchMembership();
	}
	return TRUE;
}

BOOL CAmdEdt_LicenseMgr::PollWechatTicketEx(LPCTSTR pszTicket, LPCTSTR pszPollSecret,
                                            CWechatPollInfo& out, CApiError* pErr)
{
	AMD_AUTH_LOCK(m_csAuth);

	CApiError err;
	IAccountService& lm = *Account();
	const BOOL bOk = lm.PollWechatTicket(pszTicket, pszPollSecret, out, &err);
	if (pErr != NULL) { *pErr = err; }
	m_lastApiError = err;
	if (!bOk) {
		return FALSE;
	}

	
	if (out.strStatus == _T("confirmed")) {
		
		m_csUser.Empty();
		
		
		m_csDisplayName = lm.GetDisplayName();
		m_csPwd.Empty();
		m_bLogin = TRUE;
		m_bNeedLogin = FALSE;
		m_bLastCreatedAccount = out.bCreatedAccount;

		if (lm.HasCachedMembership()) {
			ApplyMembership(lm.GetCachedMembership());
		} else {
			FetchMembership();
		}
	}
	return TRUE;
}


BOOL CAmdEdt_LicenseMgr::FetchMembership()
{
	AMD_AUTH_LOCK(m_csAuth);   

	CApiError err;
	CMembershipInfo info;
	IAccountService& lm = *Account();
	if (lm.GetMembership(info, &err)) {
		ApplyMembership(info);
		m_lastApiError.Clear();
		return TRUE;
	}

	
	m_lastApiError = err;
	if (lm.HasCachedMembership()) {
		ApplyMembership(lm.GetCachedMembership());
		return TRUE;
	}
	return FALSE;
}





	
void CAmdEdt_LicenseMgr::ApplyMembership(const CMembershipInfo& m)
{
	




	m_uSessionGen++;

	m_membership = m;

	if (m.IsTrial()) {
		m_bLicense = TRUE;
		m_bTrail = TRUE;
		m_nLicenseType = -1;
	} else if (m.IsLifetime()) {
		m_bLicense = TRUE;
		m_bTrail = FALSE;
		m_nLicenseType = 0;
	} else if (m.IsEnterprise()) {
		
		
		m_bLicense = TRUE;
		m_bTrail = FALSE;
		m_nLicenseType = 9;
	} else if (m.IsPro()) {
		m_bLicense = TRUE;
		m_bTrail = FALSE;
		m_nLicenseType = (m.strPlan == _T("pro_monthly")) ? 1 : 3;
	} else {
		
		m_bLicense = FALSE;
		m_bTrail = FALSE;
		m_nLicenseType = -1;
	}

	
	m_csExpiredDate = _UnicodeToUtf8(m.strExpiresAt);

	















	AmdBroadcastLoginSucceeded();
}


IAccountService* CAmdEdt_LicenseMgr::Account()
{
	if (m_pAccount == NULL) {
		IArkoProvider* p = theApp.GetProvider();
		
		m_pAccount = (p != NULL) ? p->Account() : NULL;
	}
	return m_pAccount;
}

BOOL CAmdEdt_LicenseMgr::RequestCode2(const CString& csAccount)
{
	return RequestCodeEx(csAccount, NULL);
}

CStringA CAmdEdt_LicenseMgr::GetLoginTocken()
{
	
	AMD_AUTH_LOCK(m_csAuth);
	return _UnicodeToUtf8(Account()->GetToken());
}

void CAmdEdt_LicenseMgr::Logout2()
{
	AMD_AUTH_LOCK(m_csAuth);

	
	m_uSessionGen++;

	
	
	CApiError err;
	Account()->Logout(&err);
	m_lastApiError = err;

	
	DeleteLicense();

	m_bLicense = FALSE;
	m_bTrail = FALSE;
	m_bNeedLogin = TRUE;
	m_bLogin = FALSE;
	m_nLicenseType = -1;
	m_bLoadLocalLicense = FALSE;
	m_bLastCreatedAccount = FALSE;
	m_membership.Clear();
	m_csToken = "";
	m_csExpiredDate = L"";
	m_csTokenExpiredDate = L"";
	m_csRefreshTocken = L"";
	m_csUser = L"";
	m_csDisplayName = L"";
	m_csKey = L"";
}
BOOL CAmdEdt_LicenseMgr::IsAlphaTestVerison()
{
	m_csAlphaStatus = L"ok";
	m_csAlphaReason.Empty();
	m_csAlphaLatestVer.Empty();
	m_csAlphaUpdateUrl.Empty();
	return TRUE;
}
BOOL CAmdEdt_LicenseMgr::QureyLicense2(const CStringA& csToken)
{
	UNREFERENCED_PARAMETER(csToken);
	return FetchMembership();
}
BOOL CAmdEdt_LicenseMgr::QueryTockenIsExpired2(CStringA& csLoginToken)
{
	AMD_AUTH_LOCK(m_csAuth);

	IAccountService* pSvc = Account();
	if (pSvc == NULL || pSvc->GetToken().IsEmpty()) {
		return TRUE;
	}

	CApiError err;
	if (!pSvc->Refresh(&err)) {
		if (err.IsUnauthorized()) {
			m_bExpireToken = TRUE;
			return TRUE;
		}
		m_lastApiError = err;
		return FALSE;
	}

	m_lastApiError.Clear();
	m_bExpireToken = FALSE;
	csLoginToken = _UnicodeToUtf8(pSvc->GetToken());
	if (pSvc->HasCachedMembership()) {
		ApplyMembership(pSvc->GetCachedMembership());
	}
	return FALSE;
}





BOOL CAmdEdt_LicenseMgr::RefreshLoginToken()
{
	return FALSE;
}
BOOL CAmdEdt_LicenseMgr::CheckLoginOnOther(const CString& csKey)
{
	UNREFERENCED_PARAMETER(csKey);
	return FALSE;
}
void CAmdEdt_LicenseMgr::TransLicenseType(int nSrvType)
{
	if (nSrvType == 0 || nSrvType == 1) m_nLicenseType = 1;
	else if (nSrvType == 2) m_nLicenseType = 2;
	else if (nSrvType == 3 || nSrvType == 4) m_nLicenseType = 3;
	else if (nSrvType == 5) m_nLicenseType = 5;
	else if (nSrvType == 6) m_nLicenseType = 0;
	else if (nSrvType == 7) m_nLicenseType = 8;
	else if (nSrvType == 8) m_nLicenseType = 6;
	else if (nSrvType == 9) m_nLicenseType = 7;
}
BOOL CAmdEdt_LicenseMgr::QueryTrailLicens()
{
	return FALSE;
}
CString CAmdEdt_LicenseMgr::GetExpiredDate()
{
	if (!m_csExpiredDate.IsEmpty()) {
		return _Utf8ToUnicode(m_csExpiredDate);
	}
	return L"";
}
BOOL CAmdEdt_LicenseMgr::Login(const CString& csUser, const CString& csPwd, CStringA& csLoginToken)
{
	UNREFERENCED_PARAMETER(csUser);
	UNREFERENCED_PARAMETER(csPwd);
	csLoginToken.Empty();
	return FALSE;
}
void CAmdEdt_LicenseMgr::Logout()
{
	m_bLogin = FALSE;
	m_bLicense = FALSE;
	m_bTrail = FALSE;
	m_nLeaveDays = 0;
	m_csUser.Empty();
	m_csDisplayName.Empty();
	m_csPwd.Empty();
	m_csToken.Empty();
}
BOOL CAmdEdt_LicenseMgr::DoGetBackPwd(const CString& csMail)
{
	UNREFERENCED_PARAMETER(csMail);
	return FALSE;
}
BOOL CAmdEdt_LicenseMgr::DoChangePwd(const CStringA& csToken, const CString& csOldPwd, const CString& csNewPwd)
{
	UNREFERENCED_PARAMETER(csToken);
	UNREFERENCED_PARAMETER(csOldPwd);
	UNREFERENCED_PARAMETER(csNewPwd);
	return FALSE;
}
BOOL CAmdEdt_LicenseMgr::DoActivatByKey(const CString& csKey)
{
	UNREFERENCED_PARAMETER(csKey);
	return FALSE;
}
BOOL CAmdEdt_LicenseMgr::QureyKeyLicense2(const CStringA& csToken)
{
	UNREFERENCED_PARAMETER(csToken);
	return FALSE;
}
BOOL CAmdEdt_LicenseMgr::DoQueryKeyLicense_iMyPhone(const CString& csKey)
{
	UNREFERENCED_PARAMETER(csKey);
	return FALSE;
}
BOOL CAmdEdt_LicenseMgr::DoQueryKeyLicense(const CString& csKey)
{
	UNREFERENCED_PARAMETER(csKey);
	return FALSE;
}
BOOL CAmdEdt_LicenseMgr::QueryLicense(CStringA& csLoginToken)
{
	UNREFERENCED_PARAMETER(csLoginToken);
	return FALSE;
}
BOOL CAmdEdt_LicenseMgr::QueryTrailLicense(CStringA& csLoginToken)
{
	UNREFERENCED_PARAMETER(csLoginToken);
	return FALSE;
}
BOOL CAmdEdt_LicenseMgr::QueryTockenIsExpired(CStringA& csLoginToken)
{
	UNREFERENCED_PARAMETER(csLoginToken);
	return TRUE;
}
BOOL CAmdEdt_LicenseMgr::GetLocalLicenseToken(BOOL& bKey, CStringA& csKey, BOOL& bWeixin, CStringA& csStoreToken, CString& csUser, CString& csPwd, CString& csExpireDate, CString& csRefreshTocken)
{
	bKey = FALSE;
	bWeixin = FALSE;
	csKey.Empty();
	csStoreToken.Empty();
	csUser.Empty();
	csPwd.Empty();
	csExpireDate.Empty();
	csRefreshTocken.Empty();
	return FALSE;
}
void CAmdEdt_LicenseMgr::DeleteLicense()
{
}
void CAmdEdt_LicenseMgr::SaveActivationKey2(const CString& csKey, const CStringA& csLoginToken, const CStringA& csTockenExpired, const CStringA& csExpireDate, const CStringA& csRefreshTocken)
{
	UNREFERENCED_PARAMETER(csKey);
	UNREFERENCED_PARAMETER(csLoginToken);
	UNREFERENCED_PARAMETER(csTockenExpired);
	UNREFERENCED_PARAMETER(csExpireDate);
	UNREFERENCED_PARAMETER(csRefreshTocken);
}
void CAmdEdt_LicenseMgr::SaveActivationKey(const CString& csKey, const CStringA& csExpireDate)
{
	UNREFERENCED_PARAMETER(csKey);
	UNREFERENCED_PARAMETER(csExpireDate);
}
void CAmdEdt_LicenseMgr::SaveLicense(const CString& csUser, const CString& csPwd, const CStringA& csLoginToken, const CString& csTockenExpired, const CString& csExpireDate, const CString& csRefreshTocken)
{
	UNREFERENCED_PARAMETER(csUser);
	UNREFERENCED_PARAMETER(csPwd);
	UNREFERENCED_PARAMETER(csLoginToken);
	UNREFERENCED_PARAMETER(csTockenExpired);
	UNREFERENCED_PARAMETER(csExpireDate);
	UNREFERENCED_PARAMETER(csRefreshTocken);
}
BOOL CAmdEdt_LicenseMgr::HasLicense()
{
	return m_bLicense;
}
BOOL CAmdEdt_LicenseMgr::IsTrial()
{
	return m_bTrail;
}
int CAmdEdt_LicenseMgr::GetLeaveDays()
{
	return m_nLeaveDays;
}
BOOL CAmdEdt_LicenseMgr::PromptBuy()
{
	return m_bLoginButNoLicense || m_nLeaveDays == 0;
}
BOOL CAmdEdt_LicenseMgr::VerifyLocalLicense()
{
	return FALSE;
}
