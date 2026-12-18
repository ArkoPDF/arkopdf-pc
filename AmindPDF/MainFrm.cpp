




#include "pch.h"
#include "framework.h"
#include "AmindPDF.h"
#include "AmindPDFDoc.h"
#include "showview.h"
#include "navviews/pagethumbview.h"
#include "rightpanel/AmdEdt_AiChatView.h"   
#include "pdfview.h"
#include "pdfnavpanel.h"
#include "dlg_pdfagent.h"

#include "MainFrm.h"
#include "floatwnd/annot_panes.h"
#include "internalSDK/iAmdEdt_UiEntry.h"
#include "ChildFrm.h"
#include "SkinMgr/SkinMgr.h"    
#include "arkopdf/UiConfig.h"
#include "AuthCpp/CUiConfigCache.h"
#include "AuthCpp/CUiConfigState.h"
#include "toolpane/customtoolbar.h"   
#include "toolpane/floatbars.h"   
#include "firstrun_wizard.h"      
#include "widgets/soft_shadow.h"  

#include "titlebar/mainfrm_titlebtns.h"
#include "titlebar/mainfrm_titletabbar.h"
#include "Amd_Language.h"
#include "Amd_Register.h"   
#include "AmindPDFView.h"
#include "Printer/batchprint.h"   
#include "Amd_PrintProvider.h"    
                                  
                                  
#include "AmdEdtAccountDlg.h"
#include "AmdEdtLoginDlg.h"
#include "AmdEdt_NeedLogoutDlg.h"

#include "online/online.h"
#include "Properties_DocumentPropertiesDlg.h"
#include "AboutDlg.h"
#include "AmdEdt_SetDefaultViewer.h"
#include "RestartDlg.h"
#include "Amd_Register.h"
#include "Updater/AmdEdt_Updater.h"
#include "scanner/scan_dlg.h"
#include "Updater/dlgAlphaTestExpried.h"
#include "BlankPageSettingDlg.h"

#include "WXLogingDlg.h"





#include "Output_CreatePDFOutPutDlg.h"
#include "AmdEdt_ProgresseCtrl.h"
#include "dlgs_prompt.h"
#include "dlgWelcome.h"
#include "MultipleDlg.h"
#include "ui_style.h"
#include "FileMgr/FileDateMgr.h"

#include "PhotoBookView.h"
#include "compare/compare_view.h"
#include "Plugin/plugin_installer.h"   
#include "Plugin/plugin_loader.h"      
#include "Plugin/plugin_prompt_dlg.h"  
#include "Plugin/plugin_manager.h"     

#include <json/json.h>                 











namespace {

const TCHAR* const kUiConfigRegSection    = _T("UiConfig");
const TCHAR* const kUiConfigRegPending    = _T("PendingReset");
const TCHAR* const kUiConfigRegIfRevision = _T("IfRevision");


bool LoadPendingUiConfigReset(int* pnIfRevision)
{
	CAmdEdt_RegisterMgr reg;
	const bool bPending =
		reg.GetProfileInt(kUiConfigRegSection, kUiConfigRegPending, 0) != 0;
	
	
	const UINT uStored =
		reg.GetProfileInt(kUiConfigRegSection, kUiConfigRegIfRevision, 0);
	if (pnIfRevision != NULL) {
		*pnIfRevision = (int)uStored - 1;
	}
	return bPending;
}

void SavePendingUiConfigReset(int nIfRevision)
{
	CAmdEdt_RegisterMgr reg;
	reg.WriteProfileInt(kUiConfigRegSection, kUiConfigRegPending, 1);
	reg.WriteProfileInt(kUiConfigRegSection, kUiConfigRegIfRevision, nIfRevision + 1);
}

void ClearPendingUiConfigReset()
{
	CAmdEdt_RegisterMgr reg;
	reg.WriteProfileInt(kUiConfigRegSection, kUiConfigRegPending, 0);
}

} 

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

CAmdEdt_MainToolPane::CAmdEdt_MainToolPane()
{

}
CAmdEdt_MainToolPane::~CAmdEdt_MainToolPane()
{

}
CSize CAmdEdt_MainToolPane::CalcFixedLayout(BOOL bStretch, BOOL bHorz) {
	return CSize(32767, 180);
}

CSize CAmdEdt_MainToolPane::CalcSize(BOOL bVertDock)
{
	return CSize(32767, 180);
}
BEGIN_MESSAGE_MAP(CAmdEdt_MainToolPane, CPane)
	ON_WM_DESTROY()
	ON_WM_CREATE()
	ON_WM_PAINT()
	ON_WM_LBUTTONDOWN()
END_MESSAGE_MAP()


void CAmdEdt_MainToolPane::OnDestroy()
{
	CPane::OnDestroy();

	
}


int CAmdEdt_MainToolPane::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CPane::OnCreate(lpCreateStruct) == -1)
		return -1;

	

	return 0;
}


void CAmdEdt_MainToolPane::OnPaint()
{
	CPaintDC dc(this); 
					   
					   
	CRect rcClient;
	this->GetClientRect(rcClient);
	dc.FillSolidRect(rcClient, RGB(255, 255, 255));
}


void CAmdEdt_MainToolPane::OnLButtonDown(UINT nFlags, CPoint point)
{
	

	CPane::OnLButtonDown(nFlags, point);
}

BEGIN_MESSAGE_MAP(CAmdEdt_SepWnd, CWnd)
	ON_WM_PAINT()
END_MESSAGE_MAP()
void CAmdEdt_SepWnd::OnPaint() {
	CPaintDC dc(this);
	CRect rcClient;
	this->GetClientRect(rcClient);
	rcClient.DeflateRect(4, 0);
	
	dc.FillSolidRect(rcClient, CLR_MAIN);
	
	








}

IMPLEMENT_DYNAMIC(CMainFrame, CMDIFrameWndEx)

BEGIN_MESSAGE_MAP(CMainFrame, CMDIFrameWndEx)
	ON_COMMAND(ID_MBTN_PROTECT_DOUBLELAYER, &CMainFrame::OnDoubleLayerPdf)
	ON_MESSAGE(WM_COMPARE_CLOSE, &CMainFrame::OnCompareClose)
	ON_WM_CREATE()
	
	ON_WM_MDIACTIVATE()
	ON_WM_ACTIVATE()
	ON_WM_SHOWWINDOW()
	ON_MESSAGE(kMsgNcPaintCoalesced, &CMainFrame::OnNcPaintCoalesced)
	ON_WM_SIZE()
	ON_WM_ENTERSIZEMOVE()
	ON_MESSAGE(WM_FLOATBARS_SYNC, OnFloatBarsSync)
	ON_WM_EXITSIZEMOVE()
	ON_WM_NCLBUTTONDOWN()
	ON_WM_NCLBUTTONUP()
	ON_WM_NCRBUTTONUP()
	ON_WM_NCRBUTTONDOWN()
	ON_WM_NCMOUSEMOVE()
	ON_WM_NCMOUSEHOVER()
	ON_WM_NCMOUSELEAVE()
	ON_WM_NCLBUTTONDBLCLK()
	ON_WM_NCCREATE()
	ON_WM_CANCELMODE()
	ON_WM_NCPAINT()
	ON_WM_NCCALCSIZE()
	ON_WM_NCACTIVATE()
	ON_WM_COPYDATA()
	ON_WM_TIMER()
	ON_WM_DROPFILES()
	ON_WM_GETMINMAXINFO()
	
	ON_COMMAND(ID_WINDOW_NEXT, &CMainFrame::OnWindowNext)
	ON_MESSAGE(ID_MBTN_BASIC_PAGENUM, &CMainFrame::OnMainToolBtnPageNumChange)
	ON_MESSAGE(WM_MBTN_PAGEOVEREDIT, &CMainFrame::OnMainToolBtnPageNumOver)
	ON_UPDATE_COMMAND_UI_RANGE(ID_MBTN_FILE_FILE, ID_MBTN_HELP_HELP, &OnUpdateMainTools)
	ON_UPDATE_COMMAND_UI_RANGE(ID_FILE_OPEN, ID_FILE_PRINT, &OnUpdateMainTools)
	
	ON_COMMAND(ID_TITLEBAR_HOMEPAGE, &CMainFrame::OnHomePage)
	ON_COMMAND(ID_TITLESYSBAR_HLEP, OnHelp)
	ON_COMMAND(ID_TITLESYSBAR_ACCOUNT, OnAccount)

	ON_COMMAND(ID_MAINMENU_APPEARANCE, &CMainFrame::OnMainMenuAppearance)
	ON_WM_SETTINGCHANGE()
	ON_MESSAGE(WM_AMD_THEME_CHANGED, &CMainFrame::OnThemeChanged)
	ON_COMMAND(ID_MAINMENU_PROPERTIES, OnFileProperties)
	ON_COMMAND(ID_FILE_PRINT, OnFilePrint)
	ON_COMMAND(ID_MAINMENU_FEEDBACK, OnFeedback)
	ON_COMMAND(ID_MAINMENU_SUPPORT, OnSupport)
	ON_COMMAND(ID_MAINMENU_USERGUIDER, OnUerGuid)
	ON_COMMAND(ID_MAINMENU_ABOUT, OnAbout)

ON_COMMAND(ID_TOIMAGES_TOJPEG, OnPDF2Jpeg)
ON_COMMAND(ID_TOIMAGES_TOPNG, OnPDF2Png)
ON_COMMAND(ID_TOIMAGES_TOBITMAP, OnPDF2Bmp)
ON_COMMAND(ID_TOIMAGES_TOTIFF, OnPDF2Tiff)
ON_COMMAND(ID_TOIMAGES_TOGIF, OnPDF2Gif)

ON_COMMAND(ID_WM_ADD, OnAddWatermark)
ON_COMMAND(ID_WM_UPDATE, OnUpdateWatermark)
ON_COMMAND(ID_WM_REMOVE, OnRemoveWatermark)
ON_COMMAND(ID_BG_ADD, OnAddBackground)
ON_COMMAND(ID_BG_UPDATE, OnUpdateBackground)
ON_COMMAND(ID_BG_REMOVE, OnRemoveBackground)
ON_COMMAND(ID_HF_ADD, OnAddHeaderFooter)
ON_COMMAND(ID_HF_UPDATE, OnUpdateHeaderFooter)
ON_COMMAND(ID_HF_REMOVE, OnRemoveHeaderFooter)
ON_COMMAND(ID_BATES_ADD, OnAddBates)
ON_COMMAND(ID_BATES_UPDATE, OnUpdateBates)
ON_COMMAND(ID_BATES_REMOVE, OnRemoveBates)

ON_COMMAND(IDR_MENU_CREATPDF_BLANK, OnCreateBlankDoc)
ON_COMMAND(IDR_MENU_CREATPDF_FROMFILE, OnCreateFromFile)

ON_WM_DESTROY()
ON_WM_CLOSE()
ON_MESSAGE(WM_RESTARTPRROCESS, OnRestartProcess)
ON_MESSAGE(WM_STARTINSTALL, OnStartInstall)
ON_MESSAGE(WM_GETUPDATER, OnGetUpdate)
ON_MESSAGE(WM_ALPAHTEST_EXPRIED, OnAlphaTestExpired)
ON_MESSAGE(WM_UICONFIG_READY, OnUiConfigReady)
ON_MESSAGE(WM_UICONFIG_RESET_DONE, OnUiConfigResetDone)
ON_COMMAND(ID_MAINMENU_RESTORE_DEFAULT, OnMainMenuRestoreDefault)
ON_MESSAGE(WM_AMD_FIRSTRUN_CHECK, OnFirstRunCheck)
ON_MESSAGE(WM_AMD_HISTORY_LOADED, OnHistoryLoaded)
ON_MESSAGE(WM_PLUGIN_CHECK_READY, OnPluginCheckReady)
ON_COMMAND(ID_MAINMENU_AI_CUSTOM, &CMainFrame::OnMainmenuAiCustom)
ON_COMMAND(ID_MAINMENU_AI_PLUGIN, &CMainFrame::OnMainmenuAiPlugin)
ON_COMMAND(ID_MAINMENU_PLUGINS, &CMainFrame::OnMainmenuPlugins)
ON_MESSAGE(WM_LOGIN_SUCCEEDED, OnLoginSucceeded)
ON_MESSAGE(WM_ALPHATEST_NOTICE, OnAlphaTestNotice)
ON_COMMAND(ID_MAINMENU_SETASDEFAULTPDFREADER, &CMainFrame::OnMainmenuSetasdefaultpdfreader)
ON_COMMAND(ID_LAN_EN, OnViewLanEN)
ON_UPDATE_COMMAND_UI(ID_LAN_EN, OnUpdateViewLanEN)
ON_COMMAND(ID_LANGUAGES_ENGLISHINDIAN, OnViewLanEN_Indian)
ON_UPDATE_COMMAND_UI(ID_LANGUAGES_ENGLISHINDIAN, OnUpdateViewLanEN_Indian)
ON_COMMAND(ID_LAN_FR, OnViewLanFR)
ON_UPDATE_COMMAND_UI(ID_LAN_FR, OnUpdateViewLanFR)
ON_COMMAND(ID_LAN_DE, OnViewLanDE)
ON_UPDATE_COMMAND_UI(ID_LAN_DE, OnUpdateViewLanDE)
ON_COMMAND(ID_LAN_IT, OnViewLanIT)
ON_UPDATE_COMMAND_UI(ID_LAN_IT, OnUpdateViewLanIT)
ON_COMMAND(ID_LAN_ES, OnViewLanES)
ON_UPDATE_COMMAND_UI(ID_LAN_ES, OnUpdateViewLanES)
ON_COMMAND(ID_LAN_ES_LA, OnViewLanES_Latin)
ON_UPDATE_COMMAND_UI(ID_LAN_ES_LA, OnUpdateViewLanES_Latin)
ON_COMMAND(ID_LAN_PT, OnViewLanPT)
ON_UPDATE_COMMAND_UI(ID_LAN_PT, OnUpdateViewLanPT)
ON_COMMAND(ID_LAN_PORTUGUBARZIL, OnViewLanPT_BR)
ON_UPDATE_COMMAND_UI(ID_LAN_PORTUGUBARZIL, OnUpdateViewLanPT_BR)
ON_COMMAND(ID_LAN_NL, OnViewLanDL)
ON_UPDATE_COMMAND_UI(ID_LAN_NL, OnUpdateViewLanDL)

ON_COMMAND(ID_LAN_CN, OnViewLanChineseSimple)
ON_UPDATE_COMMAND_UI(ID_LAN_CN, OnUpdateViewLanChineseSimple)
ON_COMMAND(ID_LAN_TW, OnViewLanChineseTW)
ON_UPDATE_COMMAND_UI(ID_LAN_TW, OnUpdateViewLanTW)
ON_COMMAND(ID_LAN_JP, OnViewLanJP)
ON_UPDATE_COMMAND_UI(ID_LAN_JP, OnUpdateViewLanJP)

ON_COMMAND(ID_LAN_CZ, OnViewLanCZ)
ON_UPDATE_COMMAND_UI(ID_LAN_CZ, OnUpdateViewLanCZ)
ON_COMMAND(ID_LAN_DANSK, OnViewLanDansk)
ON_UPDATE_COMMAND_UI(ID_LAN_DANSK, OnUpdateViewLanDansk)

ON_COMMAND(ID_LAN_NORSK, OnViewLanNorsk)
ON_UPDATE_COMMAND_UI(ID_LAN_NORSK, OnUpdateViewLanNorsk)

ON_COMMAND(ID_LAN_SVENSKA, OnViewLanSvenska)
ON_UPDATE_COMMAND_UI(ID_LAN_SVENSKA, OnUpdateViewLanSvenska)
ON_COMMAND(ID_LAN_TR, OnViewLanTR)
ON_UPDATE_COMMAND_UI(ID_LAN_TR, OnUpdateViewLanTR)
ON_COMMAND(ID_LAN_GR, OnViewLanGreek)
ON_UPDATE_COMMAND_UI(ID_LAN_GR, OnUpdateViewLanGreek)
ON_COMMAND(ID_LAN_RUSSIAN, OnViewLanRussian)
ON_UPDATE_COMMAND_UI(ID_LAN_RUSSIAN, OnUpdateViewLanRussian)
ON_COMMAND(ID_LAN_THAI, OnViewLanThai)
ON_COMMAND_RANGE(ID_LAN_DYNAMIC_BASE, ID_LAN_DYNAMIC_END, OnViewLanDynamic)
ON_UPDATE_COMMAND_UI(ID_LAN_THAI, OnUpdateViewLanThai)
ON_WM_KEYDOWN()
ON_WM_KEYUP()
ON_WM_MEASUREITEM()
ON_WM_DRAWITEM()

ON_COMMAND(ID_NEWFILEBTN_CREATEBLANKDOCUMENT, &CMainFrame::OnNewfilebtnCreateblankdocument)
ON_COMMAND(ID_NEWFILEBTN_CREATEFROMMSWORD, &CMainFrame::OnNewfilebtnCreatefrommsword)
ON_COMMAND(ID_NEWFILEBTN_CREATEFROMPOWERPOINT, &CMainFrame::OnNewfilebtnCreatefrompowerpoint)
ON_COMMAND(ID_NEWFILEBTN_CREATEFROMMSEXCEL, &CMainFrame::OnNewfilebtnCreatefrommsexcel)
ON_COMMAND(ID_NEWFILEBTN_CREATEFROMIMAGES, &CMainFrame::OnNewfilebtnCreatefromimages)
ON_COMMAND(ID_NEWFILEBTN_COMBINPDFS, &CMainFrame::OnNewfilebtnCombinpdfs)
ON_COMMAND(ID_TABMENU_CLOSETHISTAB, &CMainFrame::OnTabmenuClosethistab)
ON_COMMAND(ID_TABMENU_PRINTALL, &CMainFrame::OnTabmenuPrintall)
ON_COMMAND(ID_TABMENU_PRINT, &CMainFrame::OnTabmenuPrint)

ON_COMMAND(ID_MBTN_NAVCTRL, &OnShowNavCtrlPanel)
ON_UPDATE_COMMAND_UI(ID_MBTN_NAVCTRL, OnUpdateNavCtrlPanel)
ON_UPDATE_COMMAND_UI(ID_MBTN_PROTECT_SING, OnUpdatePlaceSign)

ON_COMMAND(ID_MBTN_VIEW_GROUP, OnReadMode)
ON_COMMAND(ID_MBTN_PAGE_GROUP, OnEditPages)
ON_COMMAND(ID_MBTN_EDIT_GROUP, OnEditEdit)
ON_COMMAND(ID_MBTN_ANNOT_GROUP, OnEditAnnots)
ON_COMMAND(ID_MBTN_CONVERT_GROUP, OnEditConvert)
ON_COMMAND(ID_MBTN_SIGN_GROUP, OnEditSign)
ON_COMMAND(ID_MBTN_PROTECT_GROUP, OnEditProtect)
ON_COMMAND(ID_MBTN_TOOLS_GROUP, OnEditTools)
ON_COMMAND(ID_TITLEBAR_BUYNOW, OnBuyNow)

	ON_UPDATE_COMMAND_UI(ID_FILEITEMMENU_OPEN, OnUpdateToolOpen)
	
ON_COMMAND(ID_OPENRECENT_RECENTFILE1, OnRecentList1)
ON_COMMAND(ID_OPENRECENT_RECENTFILE2, OnRecentList2)
ON_COMMAND(ID_OPENRECENT_RECENTFILE3, OnRecentList3)
ON_COMMAND(ID_OPENRECENT_RECENTFILE4, OnRecentList4)
ON_COMMAND(ID_OPENRECENT_RECENTFILE5, OnRecentList5)
ON_COMMAND(ID_OPENRECENT_RECENTFILE6, OnRecentList6)
ON_COMMAND(ID_OPENRECENT_RECENTFILE7, OnRecentList7)
ON_COMMAND(ID_OPENRECENT_RECENTFILE8, OnRecentList8)
ON_COMMAND(ID_OPENRECENT_RECENTFILE9, OnRecentList9)
ON_COMMAND(ID_OPENRECENT_RECENTFILE10, OnRecentList10)

ON_COMMAND(ID_FILE_SAVE_CLOUD,OnFileSaveToCloud)
ON_COMMAND(ID_EXPORTTO_IMAGE, OnFileExportToImg)
ON_COMMAND(ID_EXPORTTO_WORD, OnFileExportToMSWord)
ON_COMMAND(ID_EXPORTTO_PPT, OnFileExportToPpt)
ON_COMMAND(ID_EXPORTTO_EXCEL, OnFileExportToExcel)

ON_COMMAND(ID_CREATE_BLANKDOCUMENT, OnFileCreateBlankDoc)
ON_COMMAND(ID_CREATE_FROMWORD, OnFileCreateFromWord)
ON_COMMAND(ID_CREATE_FROMEXCEL, OnFileCreateFromExcel)
ON_COMMAND(ID_CREATE_FROMPPT, OnFileCreateFromPPT)
ON_COMMAND(ID_CREATE_FROMOFD, OnFileCreateFromOFD)
ON_COMMAND(ID_CREATE_FROMIMAGE, OnFileCreateFromImg)
ON_COMMAND(ID_CREATE_FROMTEXT, OnFileCreateFromText)
ON_COMMAND(ID_CREATE_FROMSCANER, OnFileCreateFromScanner)
ON_WM_ERASEBKGND()
ON_COMMAND(ID_EDIT_FIND, OnFindText)
ON_COMMAND(ID_MBTN_BASIC_ACTUALSIZE, OnActualSize)
ON_COMMAND(ID_MBTN_BASIC_FITWIDTH, OnFitWidth)
ON_COMMAND(ID_MBTN_BASIC_FITVISIBLE, OnFitVisible)
ON_COMMAND(ID_MBTN_BASIC_FITPAGE, OnFitPage)


END_MESSAGE_MAP()


void CMainFrame::OnFindText()
{
	CAmdEdt_PDFView* pView = GetActivePDFView();
	if (pView) {
		pView->OnEditFind();
	}
}

void CMainFrame::OnActualSize()
{
	CAmdEdt_PDFView* pView = GetActivePDFView();
	if (pView) {
		pView->OnActualSize();
	}
}
void CMainFrame::OnFitWidth()
{
	CAmdEdt_PDFView* pView = GetActivePDFView();
	if (pView) {
		pView->OnFitWidth();
	}
}
void CMainFrame::OnFitVisible()
{
	CAmdEdt_PDFView* pView = GetActivePDFView();
	if (pView) {
		pView->OnFitVisible();
	}
}
void CMainFrame::OnFitPage()
{
	CAmdEdt_PDFView* pView = GetActivePDFView();
	if (pView) {
		pView->OnFitPage();
	}
}
void CMainFrame::OnFitHeight()
{
	CAmdEdt_PDFView* pView = GetActivePDFView();
	if (pView) {
		pView->ZoomTo(ZOOM_MODE_FIT_HEIGHT, 1); 
	}
}
void CMainFrame::OnBuyNow()
{
	theApp.DoBuyNow();
}
LRESULT CMainFrame::OnRestartProcess(WPARAM wParam, LPARAM lParam)
{
	BOOL bOpenFile = (BOOL)wParam;
	::SendMessage(GetSafeHwnd(), WM_CLOSE, 0, 0);
	char strSelfpath[MAX_PATH];
	GetModuleFileNameA(NULL, strSelfpath, MAX_PATH);
	CStringA  strCmdline = (CStringA)strSelfpath;
	strCmdline += " /restart";



	

	WinExec(strCmdline, SW_SHOW);
	return 1L;
}

LRESULT CMainFrame::OnGetUpdate(WPARAM wParam, LPARAM lParam)
{
	m_bShowUpdating = TRUE;
	_UpdateInfo* pInfo = (_UpdateInfo*)lParam;
	if (pInfo) {
		CUpdatePromptDlg dlg;
		dlg.m_csNewDesc = pInfo->csDescCurLan.IsEmpty() ? pInfo->csDescDef : pInfo->csDescCurLan;
		dlg.m_csVersion = pInfo->csUpVer;

		if (IDOK == dlg.DoModal()) {
			CDownloadUpdaterDlg dlg_updater;
			dlg_updater.m_csUrl = pInfo->csUrl;
			int nRet = dlg_updater.DoModal();
			CString csSetup = dlg_updater.GetSetupExe();
			if (IDOK == nRet){
				
				
				OnStartInstall(0, (LPARAM)&csSetup);
			}
			else if (IDCANCEL == nRet || IDCLOSE == nRet) {
				::DeleteFile(csSetup);
			}
		}
	}
	m_bShowUpdating = FALSE;
	return 1L;
}
LRESULT CMainFrame::OnAlphaTestExpired(WPARAM wParam, LPARAM lParam)
{
	return 0L;
}
LRESULT CMainFrame::OnStartInstall(WPARAM wParam, LPARAM lParam)
{
	CString csSetup = *((CString*)lParam);
	if (_waccess(csSetup, 0) == -1) {
		return 0L;
	}

	

	DWORD dPorcInfo = 0;
	SHELLEXECUTEINFO ShExecInfo = { 0 };
	ShExecInfo.cbSize = sizeof(SHELLEXECUTEINFO);
	ShExecInfo.fMask = SEE_MASK_NOCLOSEPROCESS;
	ShExecInfo.hwnd = NULL;
	ShExecInfo.lpVerb = L"runas";
	ShExecInfo.lpFile = csSetup;
	ShExecInfo.lpParameters = NULL;
	ShExecInfo.lpDirectory = NULL;
	ShExecInfo.nShow = SW_SHOW;
	ShExecInfo.hInstApp = NULL;
	int uReturnValue = ShellExecuteEx(&ShExecInfo);
	HINSTANCE result = (HINSTANCE)ShExecInfo.hProcess;

	this->PostMessage(WM_CLOSE);
	return 1L;
}
void CMainFrame::SetLanuage(UINT uLanID)
{
	CAmdEdt_LanguageMgr::SetDefaultLanguage(uLanID);
	CRestartDlg dlg;
	if (IDOK == dlg.DoModal()) {
		SendMessage(WM_RESTARTPRROCESS, TRUE);
	}
}
void CMainFrame::OnViewLanEN()
{
	SetLanuage(ID_LANGUAGE_DEFAULT);
}
void CMainFrame::OnUpdateViewLanEN(CCmdUI* pCmdUI)
{
	LANGID id = CAmdEdt_LanguageMgr::GetDefaultLanguage();
	pCmdUI->SetCheck(id == ID_LANGUAGE_DEFAULT);
}
void CMainFrame::OnViewLanEN_Indian()
{
	SetLanuage(LANGUAGE_NAME_INDIANENGLISH);
}
void CMainFrame::OnUpdateViewLanEN_Indian(CCmdUI* pCmdUI)
{
	LANGID id = CAmdEdt_LanguageMgr::GetDefaultLanguage();
	pCmdUI->SetCheck(id == LANGUAGE_NAME_INDIANENGLISH);
}
void CMainFrame::OnViewLanFR()
{
	SetLanuage(LANGUAGE_NAME_FRENCH);
}
void CMainFrame::OnUpdateViewLanFR(CCmdUI* pCmdUI)
{
	LANGID id = CAmdEdt_LanguageMgr::GetDefaultLanguage();
	pCmdUI->SetCheck(id == LANGUAGE_NAME_FRENCH);
}

void CMainFrame::OnViewLanDE()
{
	SetLanuage(LANGUAGE_NAME_GERMAN);
}
void CMainFrame::OnUpdateViewLanDE(CCmdUI* pCmdUI)
{
	LANGID id = CAmdEdt_LanguageMgr::GetDefaultLanguage();
	pCmdUI->SetCheck(id == LANGUAGE_NAME_GERMAN);
}

void CMainFrame::OnViewLanIT()
{
	SetLanuage(LANGUAGE_NAME_ITALIAN);
}
void CMainFrame::OnUpdateViewLanIT(CCmdUI* pCmdUI)
{
	LANGID id = CAmdEdt_LanguageMgr::GetDefaultLanguage();
	pCmdUI->SetCheck(id == LANGUAGE_NAME_ITALIAN);
}
void CMainFrame::OnViewLanES()
{
	SetLanuage(LANGUAGE_NAME_SPANISH);
}
void CMainFrame::OnUpdateViewLanES(CCmdUI* pCmdUI)
{
	LANGID id = CAmdEdt_LanguageMgr::GetDefaultLanguage();
	pCmdUI->SetCheck(id == LANGUAGE_NAME_SPANISH);
}

void CMainFrame::OnViewLanES_Latin()
{
	SetLanuage(LANGUAGE_NAME_SPANISH_LATIN);
}
void CMainFrame::OnUpdateViewLanES_Latin(CCmdUI* pCmdUI)
{
	LANGID id = CAmdEdt_LanguageMgr::GetDefaultLanguage();
	pCmdUI->SetCheck(id == LANGUAGE_NAME_SPANISH_LATIN);
}

void CMainFrame::OnViewLanPT()
{
	SetLanuage(LANGUAGE_NAME_PORTUGUESE);
}
void CMainFrame::OnUpdateViewLanPT(CCmdUI* pCmdUI)
{
	LANGID id = CAmdEdt_LanguageMgr::GetDefaultLanguage();
	pCmdUI->SetCheck(id == LANGUAGE_NAME_PORTUGUESE);
}

void CMainFrame::OnViewLanPT_BR()
{
	SetLanuage(LANGUAGE_NAME_PORTUGUESE_BRAZILIAN);
}
void CMainFrame::OnUpdateViewLanPT_BR(CCmdUI* pCmdUI)
{
	LANGID id = CAmdEdt_LanguageMgr::GetDefaultLanguage();
	pCmdUI->SetCheck(id == LANGUAGE_NAME_PORTUGUESE_BRAZILIAN);
}

void CMainFrame::OnViewLanDL()
{
	SetLanuage(LANGUAGE_NAME_DUTCH);
}
void CMainFrame::OnUpdateViewLanDL(CCmdUI* pCmdUI)
{
	LANGID id = CAmdEdt_LanguageMgr::GetDefaultLanguage();
	pCmdUI->SetCheck(id == LANGUAGE_NAME_DUTCH);
}
void CMainFrame::OnViewLanChineseSimple()
{
	SetLanuage(LANGUAGE_NAME_CHINESE_SIMPLIFIED);
}
void CMainFrame::OnUpdateViewLanChineseSimple(CCmdUI* pCmdUI)
{
	LANGID id = CAmdEdt_LanguageMgr::GetDefaultLanguage();
	pCmdUI->SetCheck(id == LANGUAGE_NAME_CHINESE_SIMPLIFIED);
}
void CMainFrame::OnViewLanChineseTW()
{
	SetLanuage(LANGUAGE_NAME_CHINESE_TRADITIONAL);
}
void CMainFrame::OnUpdateViewLanTW(CCmdUI* pCmdUI)
{
	LANGID id = CAmdEdt_LanguageMgr::GetDefaultLanguage();
	pCmdUI->SetCheck(id == LANGUAGE_NAME_CHINESE_TRADITIONAL);
}
void CMainFrame::OnViewLanJP()
{
	SetLanuage(LANGUAGE_NAME_JAPANESE);
}
void CMainFrame::OnUpdateViewLanJP(CCmdUI* pCmdUI)
{
	LANGID id = CAmdEdt_LanguageMgr::GetDefaultLanguage();
	pCmdUI->SetCheck(id == LANGUAGE_NAME_JAPANESE);
}

void CMainFrame::OnViewLanCZ()
{
	SetLanuage(LANGUAGE_NAME_CZECH);
}
void CMainFrame::OnUpdateViewLanCZ(CCmdUI* pCmdUI)
{
	LANGID id = CAmdEdt_LanguageMgr::GetDefaultLanguage();
	pCmdUI->SetCheck(id == LANGUAGE_NAME_CZECH);
}
void CMainFrame::OnViewLanDansk()
{
	SetLanuage(LANGUAGE_NAME_DANISH);
}
void CMainFrame::OnUpdateViewLanDansk(CCmdUI* pCmdUI)
{
	LANGID id = CAmdEdt_LanguageMgr::GetDefaultLanguage();
	pCmdUI->SetCheck(id == LANGUAGE_NAME_DANISH);
}
void CMainFrame::OnViewLanNorsk()
{
	SetLanuage(LANGUAGE_NAME_NORWEGIAN);
}
void CMainFrame::OnUpdateViewLanNorsk(CCmdUI* pCmdUI)
{
	LANGID id = CAmdEdt_LanguageMgr::GetDefaultLanguage();
	pCmdUI->SetCheck(id == LANGUAGE_NAME_NORWEGIAN);
}
void CMainFrame::OnViewLanSvenska()
{
	SetLanuage(LANGUAGE_NAME_SWEDISH);
}
void CMainFrame::OnUpdateViewLanSvenska(CCmdUI* pCmdUI)
{
	LANGID id = CAmdEdt_LanguageMgr::GetDefaultLanguage();
	pCmdUI->SetCheck(id == LANGUAGE_NAME_SWEDISH);
}
void CMainFrame::OnViewLanTR()
{
	SetLanuage(LANGUAGE_NAME_TURKISH);
}
void CMainFrame::OnUpdateViewLanTR(CCmdUI* pCmdUI)
{
	LANGID id = CAmdEdt_LanguageMgr::GetDefaultLanguage();
	pCmdUI->SetCheck(id == LANGUAGE_NAME_TURKISH);
}
void CMainFrame::OnViewLanGreek()
{
	SetLanuage(LANGUAGE_NAME_GREEK);
}
void CMainFrame::OnUpdateViewLanGreek(CCmdUI* pCmdUI)
{
	LANGID id = CAmdEdt_LanguageMgr::GetDefaultLanguage();
	pCmdUI->SetCheck(id == LANGUAGE_NAME_GREEK);
}
void CMainFrame::OnViewLanRussian()
{
	SetLanuage(LANGUAGE_NAME_RUSSIAN);
}
void CMainFrame::OnUpdateViewLanRussian(CCmdUI* pCmdUI)
{
	LANGID id = CAmdEdt_LanguageMgr::GetDefaultLanguage();
	pCmdUI->SetCheck(id == LANGUAGE_NAME_RUSSIAN);
}


void CMainFrame::OnViewLanDynamic(UINT nID)
{
	if (nID < ID_LAN_DYNAMIC_BASE || nID > ID_LAN_DYNAMIC_END) {
		return;
	}
	int nIndex = (int)(nID - ID_LAN_DYNAMIC_BASE);
	LANITEM item;
	if (CAmdEdt_LanguageMgr::GetLanItem(nIndex, item)) {
		SetLanuage(item.iLanguage);
	}
}

void CMainFrame::OnViewLanThai()
{
	SetLanuage(LANGUAGE_NAME_THAI);
}
void CMainFrame::OnUpdateViewLanThai(CCmdUI* pCmdUI)
{
	LANGID id = CAmdEdt_LanguageMgr::GetDefaultLanguage();
	pCmdUI->SetCheck(id == LANGUAGE_NAME_THAI);
}
void CMainFrame::OnFileProperties()
{
	CAmindPDFView* pAmdView = GetCurActiveAmdView();
	if (pAmdView) {
		CDocumentPropertiesDlg dlg;
		dlg.m_pAmdDoc = (iAmdEdt_Document*)pAmdView->GetDocument();
		dlg.DoModal();
	}
	
}
void CMainFrame::OnFilePrint()
{
	CAmindPDFView* pAmdView = GetCurActiveAmdView();
	if (pAmdView) {
		CAmindPDFView* pAmdView = GetCurActiveAmdView();
		pAmdView->OnFilePrint();
	}
}
void CMainFrame::OnFeedback()
{

	CString csUrl = CAmdEdt_LanguageMgr::BuildSiteUrl(_T("/contact"));


	ShellExecuteW(NULL, L"open", csUrl, NULL, NULL, SW_SHOW);
}
void CMainFrame::OnSupport()
{

	ShellExecuteW(NULL, L"open", CAmdEdt_LanguageMgr::BuildSiteUrl(_T("/contact")), NULL, NULL, SW_SHOW);
}

void CMainFrame::OnUerGuid()
{

	ShellExecuteW(NULL, L"open", CAmdEdt_LanguageMgr::BuildSiteUrl(_T("/docs/user-guide")), NULL, NULL, SW_SHOW);
}
void CMainFrame::OnAbout()
{
	CAboutDlg dlg;
	dlg.DoModal();
}


CMainFrame::CMainFrame() noexcept
{
	
	m_nTitleHeight = 40;
	m_nFrameWidth = 4;
	m_bNcLBtnDown = FALSE;
	m_bNCTracking = FALSE;
	m_pBkImage = NULL;
	m_bWasMaximized = FALSE;
	m_pTitleAccountToolbar = NULL;
	m_pTitleSysToolbar = NULL;
	m_pCurMouseOverBtn = NULL;
	m_bNCHovering = FALSE;
	m_pTabMgr = NULL;


	m_pCurActiveAmdView = NULL;
	m_pAgentDlg = NULL;
	m_bShowEditPages = FALSE;
	m_bWeixinLoginDlgShowing = FALSE;
	m_pCheckUpdateThread = NULL;
	m_pUpdateInfo = NULL;
	m_bShowUpdating = FALSE;
	m_bFullScreen = FALSE;
	m_bToolsColl = FALSE;

	m_pIsAlphaTestValideThread = NULL;
	m_pAlphaNotice = NULL;

	m_hBgBrush = NULL;
	m_pPhotoBookView = NULL;
	m_pCompareView = NULL;
	m_bMDIActive = FALSE;
	m_bShowHomePage = FALSE;
	m_bNcPaintPending = FALSE;
	m_bNcPaintQueued = FALSE;
	m_bPendingHomeConfig = FALSE;
	m_uUiConfigEpoch = 0;
	m_nUiConfigRevision = -1;
}
void CMainFrame::ActiveFrm(CWnd *pWnd)
{
	if (NULL == pWnd) return;
	CRect rc;
	

	MDIActivate(pWnd);
	


}
void CMainFrame::UpdataTabLabel(const CString& csTitle, BOOL bModified, BOOL bEncrypted, BOOL bLocked)
{
	if (m_pTabMgr) {
		CAmdEdt_Tab* pTab = m_pTabMgr->GetCurSelTab();
		if (pTab) {
			CString csLabel = pTab->GetLable();
			CWnd* pChildFrm = pTab->GetAssociateWnd();
			if (pChildFrm && pChildFrm->IsKindOf(RUNTIME_CLASS(CChildFrame))) {
				
				csLabel = ((CChildFrame*)pChildFrm)->GetPDFDocName();
				if (csLabel.IsEmpty() || csLabel.GetLength() == 0) {
					csLabel = csTitle;
				}
				if (csLabel.GetLength() > 0) {
					int nPos = csLabel.ReverseFind(L'.');
					if (nPos > 0) {
						CString csExt = csLabel.Right(3);
						if (0 == csExt.CompareNoCase(L"pdf")) {
							csLabel = csLabel.Left(nPos);
						}
					}
				}
				
				
			}
			if (bEncrypted) {
				CString csEncrypt = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_ENCRYPTED);
				csLabel += L"[";
				csLabel += csEncrypt;
				csLabel += L"]";
			}
			else if (bLocked) {

			}
			if(bModified) {
				csLabel += L"*";
			}

			pTab->SetLabel(csLabel);
			OnNcPaint();
		}
	}
}
void CMainFrame::SetTabCloseCanceled(CChildFrame* pChildFrm, BOOL bCanceld)
{
	if (m_pTabMgr) {
		int nTabs = m_pTabMgr->CountTabs();
		for (int i = 0; i < nTabs; i++) {
			CAmdEdt_Tab* pTab = m_pTabMgr->GetTab(i);
			if (pTab) {
				if (pChildFrm && pChildFrm == pTab->GetAssociateWnd()) {
					pTab->SetCloseCanceled(bCanceld);
					break;
				}
			}
		}
	}
}
CMainFrame::~CMainFrame()
{
	if (m_pAgentDlg) {
		m_pAgentDlg->DestroyWindow();
		delete m_pAgentDlg;
		m_pAgentDlg = NULL;
	}






	if (m_pTitleAccountToolbar) {
		delete m_pTitleAccountToolbar;
	}
	
	if (m_pTitleSysToolbar) {
		delete m_pTitleSysToolbar;
	}
	if (m_pTabMgr) {
		delete m_pTabMgr;
	}
	if (m_fontTitleBar.GetSafeHandle()) {
		m_fontTitleBar.DeleteObject();
	}
	if (m_pUpdateInfo) {
		delete m_pUpdateInfo;
	}
	if (m_fontTitleBar2.GetSafeHandle()) {
		m_fontTitleBar2.DeleteObject();
	}



}

int CMainFrame::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CMDIFrameWndEx::OnCreate(lpCreateStruct) == -1)
		return -1;
	if (!m_wndReBar.Create(this)) {
		return -1;
	}
	

































	
	



	int nPaneHeight = 42;
	if (!m_wndToolPane.Create(NULL, NULL,
		WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN,
		CRect(0, 0, 0, nPaneHeight), &m_wndReBar, 0)){
		return -1;
	}
	m_wndToolPane.SetDockPane(&m_wndReBar);
	DWORD dwStyle = RBBS_NOGRIPPER | RBBS_FIXEDBMP | RBBS_BREAK;
	m_wndReBar.AddBar(&m_wndToolPane, NULL, NULL, dwStyle);
	
	EnableDocking(CBRS_ALIGN_TOP);
	m_wndReBar.EnableDocking(CBRS_ALIGN_TOP);
	DockPane(&m_wndReBar);
	m_wndReBar.ShowWindow(SW_SHOW);

	














	if (!theApp.IsStartupWithFile()) {
		EnsureHomePage();
	}

	
	
	ApplyUiConfigFromCache();

	






























	int nPendingIfRevision = -1;
	if (!LoadPendingUiConfigReset(&nPendingIfRevision)) {
		ApplyUiConfigAsync();
	}

	










	







	if (AmdConsumeMissedLoginBroadcast()) {
		PostMessage(WM_LOGIN_SUCCEEDED);
	}

	






	SetTimer(TIMER_PLUGIN_CHECK, 3000, NULL);

	
	









	
	
	SetCustomTitle();

	
	BOOL bCheckUpdate = FALSE;
	CAmdEdt_RegisterMgr reg;
	CString csLast = reg.GetProfileString(REG_SECTION_UPDATER, L"last_updater", L"");
	if (csLast.IsEmpty()) {
		bCheckUpdate = TRUE;
	}
	else {
		int nPos = csLast.Find(L'-');
		if (nPos > 0) {
			int nPos2 = csLast.Find(L'-', nPos+1);
			if (nPos2 > nPos) {
				CString csYear = csLast.Left(nPos);
				CString csMonth = csLast.Mid(nPos + 1, nPos2 - nPos - 1);
				if (nPos2 < csLast.GetLength()) {
					CString csDay = csLast.Right(csLast.GetLength() - nPos2 - 1);
					int y = _wtoi(csYear);
					int m = _wtoi(csMonth);
					int d = _wtoi(csDay);
					CTime tm(y, m, d, 0, 0, 0);
					CTime cur = CTime::GetCurrentTime();
					CTimeSpan sp = cur - tm;
					if (sp.GetDays() >= 7) {
						bCheckUpdate = TRUE;
					}
				}
				
			}
			
		}
	}
	if (bCheckUpdate) {
		SetTimer(TIMER_CHECKUPDATE, 1000, NULL);
		CTime tm = CTime::GetCurrentTime();
		CString csDate = tm.Format(L"%Y-%m-%d");
		reg.WriteProfileString(REG_SECTION_UPDATER, L"last_updater", csDate);
	}

	







	amdfirstrun::ApplySavedLayout();
	PostMessage(WM_AMD_FIRSTRUN_CHECK, 0, 0);

	
	return 0;
}




LRESULT CMainFrame::OnFirstRunCheck(WPARAM , LPARAM )
{
	amdfirstrun::ShowIfNeeded(this);
	return 0;
}




LRESULT CMainFrame::OnHistoryLoaded(WPARAM , LPARAM lParam)
{
	theApp.GetHistoryMgr()->AdoptLoadedHistory(
		(CTypedPtrArray<CPtrArray, _FileHistoryItem*>*)lParam);
	return 0;
}
void CMainFrame::CreatePhotoView()
{
	if (!m_pPhotoBookView) {
		CRect rcClient;
		this->GetClientRect(rcClient);
		m_pPhotoBookView = new CPhotoBookView();
		m_pPhotoBookView->Create(NULL, NULL, WS_CHILD | WS_CLIPCHILDREN, rcClient, this, 0);
	}
	if (!m_pTabMgr->IsTabbedWindow(m_pPhotoBookView)) {
		CString csTitle = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PHOTOBOOK);
		AddTab_Wnd(m_pPhotoBookView, csTitle);
		m_pTabMgr->ActiveTab(m_pPhotoBookView);
	}
}




void CMainFrame::CreateCompareView(const CString& oldPath, const CString& newPath,
	const std::vector<compare::PageDiff>& pages,
	const std::vector<compare::PageRevision>& revisions,
	const compare::CompareOptions& opt, const compare::AiCompareResult* ai)
{
	if (!m_pCompareView) {
		CRect rcClient;
		GetClientRect(rcClient);
		m_pCompareView = new CAmdEdt_CompareView();
		if (!m_pCompareView->Create(NULL, NULL, WS_CHILD | WS_CLIPCHILDREN, rcClient, this, 0)) {
			delete m_pCompareView;
			m_pCompareView = NULL;
			return;
		}
		m_pCompareView->SetBackTarget(this);
	}
	m_pCompareView->SetResult(oldPath, newPath, &pages, &revisions, opt, ai);
	if (m_pTabMgr && !m_pTabMgr->IsTabbedWindow(m_pCompareView)) {
		CString csTitle = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_CMP_TITLE);
		AddTab_Wnd(m_pCompareView, csTitle);
		m_pTabMgr->ActiveTab(m_pCompareView);
	}
	ShowCompareView(TRUE);
}

void CMainFrame::CloseCompareView()
{
	if (m_pTabMgr && m_pTabMgr->CountTabs() == 0) {
		ShowCompareView(FALSE);
		
		if (EnsureHomePage()) m_wndHome.BringWindowToTop();
	}
	if (m_pCompareView) {
		
		
		
		
		
		CAmdEdt_CompareView* pView = m_pCompareView;
		m_pCompareView = NULL;
		pView->DestroyWindow();
	}
}

void CMainFrame::ShowCompareView(BOOL bShow)
{
	if (!m_pCompareView) return;
	if (bShow) {
		ShowHomePage(FALSE);
		
		if (m_pPhotoBookView) m_pPhotoBookView->ShowWindow(SW_HIDE);
		CRect rcClient;
		GetClientRect(rcClient);
		m_pCompareView->MoveWindow(rcClient);
		m_pCompareView->ShowWindow(SW_SHOW);
		m_pCompareView->BringWindowToTop();
		m_pCompareView->RedrawWindow(NULL, NULL,
			RDW_INVALIDATE | RDW_UPDATENOW | RDW_ALLCHILDREN | RDW_ERASE);
		m_pCompareView->SetFocus();
	}
	else {
		m_pCompareView->ShowWindow(SW_HIDE);
		ShowHomePage(TRUE);
	}
	
	softshadow::Tick(TRUE);
}

LRESULT CMainFrame::OnCompareClose(WPARAM , LPARAM )
{
	
	
	if (m_pTabMgr && m_pCompareView) {
		m_pTabMgr->RemoveTabByWindow(m_pCompareView);
	}
	CloseCompareView();
	return 0;
}

void CMainFrame::ClosePhotoView()
{
	if (m_pTabMgr->CountTabs() == 0) {
		ShowPhotoView(FALSE);
		
		if (EnsureHomePage()) m_wndHome.BringWindowToTop();
	}
	if (m_pPhotoBookView) {
		m_pPhotoBookView->DestroyWindow();
		delete m_pPhotoBookView;
		m_pPhotoBookView = NULL;
	}
	
}
void CMainFrame::ShowPhotoView(BOOL bShow)
{
	if (!m_pPhotoBookView) {
		return;
	}
	if (bShow) {
		
		
		
		
		
		
		
		ShowHomePage(FALSE);
		m_pPhotoBookView->ShowWindow(SW_SHOW);
		m_pPhotoBookView->BringWindowToTop();
	}
	else {
		m_pPhotoBookView->ShowWindow(SW_HIDE);
		
		
		ShowHomePage(TRUE);
	}
	
	
	
	amdfloatbars::SyncToMainFrame();
	softshadow::Tick(TRUE);   
}



void CMainFrame::HideNonDocViews()
{
	if (m_pPhotoBookView) {
		m_pPhotoBookView->ShowWindow(SW_HIDE);
	}
	if (m_pCompareView) {
		m_pCompareView->ShowWindow(SW_HIDE);
	}
	
	
	
	amdfloatbars::SyncToMainFrame();

	
	softshadow::Tick(TRUE);
}











BOOL CMainFrame::IsDocViewShown()
{
	if (m_bShowHomePage) {
		return FALSE;   
	}
	if (m_pPhotoBookView != NULL && m_pPhotoBookView->GetSafeHwnd() != NULL
	    && m_pPhotoBookView->IsWindowVisible()) {
		return FALSE;
	}
	if (m_pCompareView != NULL && m_pCompareView->GetSafeHwnd() != NULL
	    && m_pCompareView->IsWindowVisible()) {
		return FALSE;
	}
	if (MDIGetActive() == NULL) {
		return FALSE;   
	}
	return TRUE;
}



void CMainFrame::CloseNonDocView(CWnd* pWnd)
{
	if (pWnd == NULL) {
		return;
	}
	if (pWnd == m_pPhotoBookView) {
		ClosePhotoView();
		return;
	}
	if (pWnd == m_pCompareView) {
		CloseCompareView();
		return;
	}
}


void CMainFrame::SetCustomTitle()
{
	CString csTitle = L"ArkoPDF";
	LANGID id = CAmdEdt_LanguageMgr::GetDefaultLanguage();

	if (id == LANGUAGE_NAME_CHINESE_SIMPLIFIED) {
		csTitle = L"ArkoPDF";
	}
	SetWindowText(csTitle);
	SetTitle(csTitle);
	return;
}

BOOL CMainFrame::PreCreateWindow(CREATESTRUCT& cs)
{
	m_hBgBrush = CreateSolidBrush(RGB(255, 255, 255));
	WNDCLASS wnd;
	HINSTANCE hInst = AfxGetInstanceHandle();
	LPCWSTR lpszName = L"AmindPDFMainWnd";
	if (!(::GetClassInfo(hInst, lpszName, &wnd)))
	{
		
		wnd.style = CS_DBLCLKS | CS_HREDRAW | CS_VREDRAW;
		wnd.lpfnWndProc = ::DefWindowProc;
		wnd.cbClsExtra = wnd.cbWndExtra = 0;
		wnd.hInstance = hInst;
		wnd.hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
		wnd.hCursor = AfxGetApp()->LoadStandardCursor(IDC_ARROW);
		wnd.hbrBackground = m_hBgBrush;
		wnd.lpszMenuName = NULL;
		wnd.lpszClassName = lpszName;
		AfxRegisterClass(&wnd);

	}
	cs.lpszClass = lpszName;

	
	if( !CMDIFrameWndEx::PreCreateWindow(cs) )
		return FALSE;
	
	
	cs.style = WS_OVERLAPPED | WS_CAPTION | FWS_ADDTOTITLE
		| WS_THICKFRAME | WS_MINIMIZEBOX | WS_MAXIMIZEBOX;
	return TRUE;
}



#ifdef _DEBUG
void CMainFrame::AssertValid() const
{
	CMDIFrameWndEx::AssertValid();
}

void CMainFrame::Dump(CDumpContext& dc) const
{
	CMDIFrameWndEx::Dump(dc);
}
#endif 




void CMainFrame::OnWindowManager()
{
	ShowWindowsDialog();
}

void CMainFrame::OnViewCustomize()
{
	CMFCToolBarsCustomizeDialog* pDlgCust = new CMFCToolBarsCustomizeDialog(this, TRUE );
	pDlgCust->Create();
}

LRESULT CMainFrame::OnToolbarCreateNew(WPARAM wp,LPARAM lp)
{
	LRESULT lres = CMDIFrameWndEx::OnToolbarCreateNew(wp,lp);
	if (lres == 0)
	{
		return 0;
	}

	CMFCToolBar* pUserToolbar = (CMFCToolBar*)lres;
	ASSERT_VALID(pUserToolbar);

	BOOL bNameValid;
	CString strCustomize;
	bNameValid = strCustomize.LoadString(IDS_TOOLBAR_CUSTOMIZE);
	ASSERT(bNameValid);

	pUserToolbar->EnableCustomizeButton(TRUE, ID_VIEW_CUSTOMIZE, strCustomize);
	return lres;
}


BOOL CMainFrame::LoadFrame(UINT nIDResource, DWORD dwDefaultStyle, CWnd* pParentWnd, CCreateContext* pContext)
{
	if (!CMDIFrameWndEx::LoadFrame(nIDResource, dwDefaultStyle, pParentWnd, pContext))
	{
		return FALSE;
	}
	return TRUE;
}

void CMainFrame::ActivateFrame(int nCmdShow) {
	if (IsZoomed()) {
		
		return;
	}

	

	CMDIFrameWnd::ActivateFrame(nCmdShow);
}
static void _LayoutShowView(CChildFrame* pChild) {
	CView* pView = pChild->GetActiveView();
	if (pView && pView->IsKindOf(RUNTIME_CLASS(CAmindPDFView))) {
		CAmindPDFView* pPDFView = (CAmindPDFView*)pView;
		CAmdEdt_ShowView* pShowView = pPDFView->GetShowView();
		if (pShowView) {
			pShowView->LayoutViews();
		}
	}
}
void CMainFrame::SwitchToTab(int iTab)
{
	
	CAnnotContextPane::HideAllContextPanes();
	CAmdEdt_Tab* pTab = m_pTabMgr->GetTab(iTab);
	if (pTab) {
		CWnd* pWnd = pTab->GetAssociateWnd();
		if (!pWnd) {
			return;
		}
		if (pWnd->IsKindOf(RUNTIME_CLASS(CChildFrame)))
		{
			CChildFrame* pChild = (CChildFrame*)pWnd;

			CMDIChildWnd* pOldFrame = MDIGetActive();

			LockWindowUpdate();

			
			HideNonDocViews();

			
			if (pOldFrame != NULL && pOldFrame != pChild)
			{
				pOldFrame->ShowWindow(SW_HIDE);
			}
			pChild->ShowWindow(SW_HIDE);
			pChild->MDIMaximize();

			UnlockWindowUpdate();

			
			pChild->BringWindowToTop();
			pChild->SetActiveWindow();
			pChild->SetFocus();
			m_pTabMgr->ActiveTab(pChild);
			OnActiveChildFrame();

			CView* pView = pChild->GetActiveView();
			if (pView && pView->IsKindOf(RUNTIME_CLASS(CAmindPDFView)))
			{
				CAmindPDFView* pAmndPDView = (CAmindPDFView*)pView;
				SetToolPaneCmdTargetWnd(pView);
				SetCurActiveAmdView(pAmndPDView);
				
				
				
				{
					const int nGroup = m_wndToolPane.GetCurSelGroup();
					if (nGroup == AMDGRP_PAGES) {
						pAmndPDView->ShowPagesView();
					}
					else if (nGroup >= 0) {
						pAmndPDView->ShowShowView();
					}
				}
				CAmindPDFDoc* pDoc = pAmndPDView->GetDocument();
				if (pDoc && pDoc->GetPDDoc()) {
					PostMessage(WM_USER_APP_DOC_ACTIVE, (WPARAM)pDoc);
				}
			}
		}
		else {
			if (pWnd == m_pCompareView) {
				ShowCompareView(TRUE);
			}
			else if (pWnd == m_pPhotoBookView) {
				ShowPhotoView(TRUE);
			}
		}
	}
}

void CMainFrame::OnMDIActivate(BOOL bActivate, CWnd* pActivateWnd, CWnd* pDeactivateWnd)
{
	if (m_wndHome.IsWindowVisible() && !m_bMDIActive) {
		return;
	}
	CMDIFrameWndEx::OnMDIActivate(bActivate, pActivateWnd, pDeactivateWnd);
}
LRESULT CMainFrame::OnNcPaintCoalesced(WPARAM , LPARAM )
{
	m_bNcPaintQueued = FALSE;
	OnNcPaint();
	return 0;
}

void CMainFrame::OnShowWindow(BOOL bShow, UINT nStatus)
{
	CMDIFrameWndEx::OnShowWindow(bShow, nStatus);
	
	if (bShow) {
		RepaintTitleBarIfPending();
	}
}

void CMainFrame::OnActivate(UINT nState, CWnd* pWndOther, BOOL bMinimized)
{
	







	if (nState != WA_INACTIVE) {
		
		
		

	}

	CMDIFrameWndEx::OnActivate(nState, pWndOther, bMinimized);

	












	
	
	
	softshadow::SetAppForeground(nState != WA_INACTIVE);

	if (nState == WA_INACTIVE) {
		amdfloatbars::OnAppDeactivated();
	}
	else {
		amdfloatbars::OnAppActivated();
	}

	












	amdfloatbars::SyncToMainFrame();
	
	
	if ((nState == WA_ACTIVE || nState == WA_CLICKACTIVE) && !bMinimized)
	{
		
		if (m_wndHome.GetSafeHwnd() && m_bShowHomePage)
		{
			ShowHomePage(TRUE, 0);

			
			
		}
	}
}
void CMainFrame::SetMainToolPaneCanDraw(BOOL bDraw)
{
	m_wndToolPane.SetCanDraw(bDraw);
}
void CMainFrame::SetMainToolGroupChecked(UINT uGroupID)
{
	m_wndToolPane.SetMainToolGroupChecked(uGroupID);
}

void CMainFrame::CenterMainToolsAtHorz(int x_screen)
{
	m_wndToolPane.CenterMainToolsAtHorz(x_screen);
	m_wndToolPane.Invalidate();
}








void CMainFrame::CenterToolGroupTabsToView(CAmdEdt_PDFView* pView)
{
	if (pView != NULL) {
		const CRect rcBar = pView->GetMainToolBarPos();
		if (!rcBar.IsRectEmpty()) {
			CenterMainToolsAtHorz(rcBar.left + rcBar.Width() / 2);
			return;
		}
		
		
		CRect rcPDF;
		pView->GetWindowRect(&rcPDF);
		CenterMainToolsAtHorz(rcPDF.CenterPoint().x);
		return;
	}

	
	CRect rcClient;
	GetClientRect(&rcClient);
	ClientToScreen(&rcClient);
	CenterMainToolsAtHorz(rcClient.left + rcClient.Width() / 2);
}






















void CMainFrame::RelayoutToolPane()
{
	if (NULL == m_wndReBar.GetSafeHwnd()) {
		return;   
	}

	m_wndToolPane.ReCalcToolPane();

	
	
	
	
	
	
	CenterToolGroupTabsToView(GetActivePDFView());

	m_wndToolPane.Invalidate();
	m_wndReBar.RedrawWindow();

	
	
	
	
	
	









	amdfloatbars::SyncToMainFrame();
}
















LRESULT CMainFrame::OnFloatBarsSync(WPARAM , LPARAM )
{
	amdfloatbars::SyncToMainFrame();
	
	amdfloatbars::RefitActiveToolbar();
	return 0;
}

void CMainFrame::OnEnterSizeMove()
{

	























	







	
	
	
}

void CMainFrame::OnExitSizeMove()
{
	





	amdfloatbars::SyncToMainFrame();   
}

void CMainFrame::OnSize(UINT nType, int cx, int cy)
{
	m_bWasMaximized = (nType == SIZE_MAXIMIZED);
	BOOL bShowHome = m_bShowHomePage;
	CMDIFrameWndEx::OnSize(nType, cx, cy);
	if (nType == SIZE_MINIMIZED) {
		theApp.OnAppMinimized(NULL);
		if (bShowHome) {
			ShowHomePage(TRUE);
		}
	}
	if (nType == SIZE_MAXIMIZED) {
		CMDIChildWnd* pActive = MDIGetActive();
		if (pActive && pActive->IsKindOf(RUNTIME_CLASS(CChildFrame))) {
			CChildFrame* pChild = (CChildFrame*)pActive;
			pChild->ShowWindow(SW_HIDE);
			pChild->MDIMaximize();
		}
	}

	OnSize_TitleBar(nType, cx, cy);

	CRect rcClient;
	this->GetClientRect(rcClient);
	int nTabs = m_pTabMgr->CountTabs();
	if (m_pCompareView && m_pCompareView->GetSafeHwnd()) {
		m_pCompareView->MoveWindow(rcClient);
	}
	if (m_wndHome.GetSafeHwnd()) {
		m_wndHome.MoveWindow(rcClient);

		
		
		
		
		
		
		
		
		
		
		if (0 == nTabs || m_bShowHomePage) {
			ShowHomePage(TRUE);
		}
		else {
			m_wndHome.ShowWindow(SW_HIDE);
		}

	}
	if (m_pPhotoBookView) {
		m_pPhotoBookView->MoveWindow(rcClient);
	}
	LayoutAlphaNotice();
	
	
	
	
	
	RelayoutToolPane();

	
	
	
	RedrawWindow(NULL, NULL, RDW_INVALIDATE | RDW_ALLCHILDREN);

	


















}


void CMainFrame::PreSubclassWindow()
{
	
	CMDIFrameWndEx::PreSubclassWindow();
}
BOOL CMainFrame::OnCopyData(CWnd* pWnd, COPYDATASTRUCT* pCopyDataStruct)
{
	CString strRecievedText = (LPCWSTR)(pCopyDataStruct->lpData);

	int nLen = strRecievedText.GetLength();
	if (nLen > 0) {
		int nPos1 = strRecievedText.Find(L'|', 0);
		int nPos2 = strRecievedText.ReverseFind(L'|');
		if (nPos2 >= 0 && nPos2 > nPos1) {
			CString csParam = strRecievedText.Mid(nPos1 + 1, nPos2 - nPos1 - 1);
			if (csParam.GetLength() > 0) {
				if (csParam.Find(L'-') == 0) {

				}
				else {
					theApp.OpenDocumentFile(csParam);

					
					{
						
	
						::AllowSetForegroundWindow(ASFW_ANY);

						
						
						
						if (IsIconic())
						{
							ShowWindow(SW_RESTORE);
						}
						else if (IsZoomed())
						{
							ShowWindow(SW_SHOWMAXIMIZED);
						}
						else
						{
							ShowWindow(SW_SHOW);
						}

						
						SetForegroundWindow();
					}
					UpdateWindow();
					return TRUE;
				}
			}
			
		}
	}
	return CMDIFrameWnd::OnCopyData(pWnd, pCopyDataStruct);
}

BOOL CMainFrame::OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext)
{

	








	BOOL bRet = CMDIFrameWndEx::OnCreateClient(lpcs, pContext);
	return bRet;
}

void CMainFrame::OnWindowNext()
{
	
	
}

void CMainFrame::OnMainmenuSetasdefaultpdfreader()
{
	












	
	
	
	OPENASINFO oai;
	oai.pcszFile = L".pdf";       
	oai.pcszClass = NULL;         

	
	
	
	oai.oaifInFlags = OAIF_FORCE_REGISTRATION | OAIF_REGISTER_EXT | OAIF_EXEC;

	
	
	SHOpenWithDialog(m_hWnd, &oai);

	
	
}
void CMainFrame::RegisterPopbarToMainBtn(UINT uID, CWnd* pPopBar)
{

	if (m_pTabMgr) {
		int nTabs = m_pTabMgr->CountTabs();
		if (nTabs > 0) {
			
			for (int i = nTabs - 1; i >= 0; i--) {
				CWnd* pWnd = m_pTabMgr->GetTab(i)->GetAssociateWnd();
				if (pWnd && pWnd->IsKindOf(RUNTIME_CLASS(CChildFrame))) {
					CChildFrame* pChildFrm = (CChildFrame*)pWnd;
					CView* pView = (CView*)pChildFrm->GetAmdEdtView();
					if (pView) {
						if (pView->IsKindOf(RUNTIME_CLASS(CAmindPDFView))) {
							CAmindPDFView* pAmndPDView = (CAmindPDFView*)pView;
							if (pAmndPDView) {
								
								CAmdEdt_PDFView* pPDFView = pAmndPDView->GetPDFView();
								if (pPDFView) {
									pPDFView->RegisterPopbarToMainBtn(uID, pPopBar);
								}
					
							}
						}

					}
				}
			}
		}
	}
}
void CMainFrame::GetToolBtnRect(UINT uID, CRect& rcBtnWin)
{
	m_wndToolPane.GetBtnRect(uID, rcBtnWin);
}
void CMainFrame::OnDestroy()
{
	
	if (m_pAlphaNotice) {
		if (m_pAlphaNotice->GetSafeHwnd()) m_pAlphaNotice->DestroyWindow();
		delete m_pAlphaNotice;
		m_pAlphaNotice = NULL;
	}
	
	
	amdfloatbars::Destroy();
	CMDIFrameWndEx::OnDestroy();
	if (m_hBgBrush) {
		::DeleteObject(m_hBgBrush);
		m_hBgBrush = NULL;
	}
	m_wndToolPane.DestroyWindow();
	m_wndReBar.DestroyWindow();

	
	if (m_wndHome.GetSafeHwnd()) {
		m_wndHome.DestroyWindow();
	}

	if (m_pPhotoBookView) {
		m_pPhotoBookView->DestroyWindow();
		delete m_pPhotoBookView;
		m_pPhotoBookView = NULL;
	}

}

LRESULT CMainFrame::OnMainToolBtnPageNumChange(WPARAM wParam, LPARAM lParam)
{
	int nToPage = (int)lParam;
	return 0;
}

LRESULT CMainFrame::OnMainToolBtnPageNumOver(WPARAM wParam, LPARAM lParam) 
{
	int nToPage = (int)lParam;
	m_wndToolPane.ReCalcToolPane();
	m_wndToolPane.Invalidate();
	return 0;
}
void CMainFrame::OnHomePage()
{
	m_pTabMgr->SetCurActiveTabNormal();
	ShowHomePage(TRUE, TRUE);

	OnNcPaint();
	
}








BOOL CMainFrame::EnsureHomePage()
{
	if (m_wndHome.GetSafeHwnd()) {
		return TRUE;
	}

	CRect rcClient;
	GetClientRect(&rcClient);
	if (!m_wndHome.Create(NULL, NULL, WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN,
	                      rcClient, this, 0)) {
		return FALSE;
	}

	
	if (m_bPendingHomeConfig) {
		m_wndHome.ApplyHidden(m_arrPendingHomeParts, m_arrPendingHomeNames);
		m_bPendingHomeConfig = FALSE;
		m_arrPendingHomeParts.RemoveAll();
		m_arrPendingHomeNames.RemoveAll();
	}
	return TRUE;
}

void CMainFrame::ShowHomePage(BOOL bShow, BOOL bUpdateRecentList)
{
	if (bShow) {
		
		if (!EnsureHomePage()) {
			return;
		}
		if (!m_wndHome.IsWindowVisible()) {
			
			m_wndHome.UpdateRecentList();
			
			m_wndHome.ShowWindow(SW_SHOW);
			
			
		}
		
		
		
		
		
		
		
		
		
		
		
		
		
		if (m_pPhotoBookView) {
			m_pPhotoBookView->ShowWindow(SW_HIDE);
		}
		m_wndHome.BringWindowToTop();
		m_bShowHomePage = TRUE;
	}
	else {
		m_bShowHomePage = FALSE;
		
		if (m_wndHome.GetSafeHwnd()) {
			m_wndHome.ShowWindow(SW_HIDE);
		}
	
	
	
		
		RequestNcPaint();

	}

	
	
	
	amdfloatbars::SyncToMainFrame();

	
	
	softshadow::Tick(TRUE);
}

CString CMainFrame::GetFindWhat()
{
	return m_wndToolPane.GetFindWhat();
}
void CMainFrame::SetFindWhat(const CString& csFind)
{
	m_wndToolPane.SetFindWhat(csFind);
}
void CMainFrame::SetSelPages(const CString& csRange)
{
	m_wndToolPane.SetSelPages(csRange);
}
void CMainFrame::GetSelPages(CString& csRange)
{
	m_wndToolPane.GetSelPages(csRange);
}
void CMainFrame::OnUpdateMainTools(CCmdUI *pCmdUI)
{
	
	if (pCmdUI->m_nID == ID_FILE_EMAIL
		|| (pCmdUI->m_nID >= 0xE103 && pCmdUI->m_nID <= ID_FILE_PRINT)) {
		int nTabs = m_pTabMgr->CountTabs();
		if (nTabs == 1) {
		
			return;
		}
	}else if (pCmdUI->m_nID >= ID_MBTN_FILE_FILE && pCmdUI->m_nID <= ID_MBTN_HELP_HELP) {
		
		iAmdEdt_Tool* pCurTool = theApp.GetCurTool();
		const char* pszName = NULL;
		if (pCurTool) {
			pszName = pCurTool->GetName();
		}
		if (pCmdUI->m_nID == ID_MBTN_EDIT_EDITTEXT) {
			if (0 == strcmp(pszName, TNAME_EDITPARA)) {
				pCmdUI->SetCheck(1);
			}
		}
		
		
	}
}


void CMainFrame::OnClose()
{
	
	
	if (m_pTabMgr) {
		int nTabs = m_pTabMgr->CountTabs();
		if (nTabs > 0) {
			CWnd* pWnd = m_pTabMgr->GetTab(0)->GetAssociateWnd();
			if (pWnd && pWnd->IsKindOf(RUNTIME_CLASS(CChildFrame))) {
				CChildFrame* pChildFrm = (CChildFrame*)pWnd;
				CView* pView = (CView*)pChildFrm->GetAmdEdtView();
				if (pView) {
					if (pView->IsKindOf(RUNTIME_CLASS(CAmindPDFView))) {
						CAmindPDFView* pAmndPDView = (CAmindPDFView*)pView;
						if (pAmndPDView) {
							pAmndPDView->OnFindClose();
						}
					}

				}
			}
			
			for (int i = nTabs - 1; i >= 0; i--) {
				CWnd* pWnd = m_pTabMgr->GetTab(i)->GetAssociateWnd();
				if (pWnd && pWnd->IsKindOf(RUNTIME_CLASS(CChildFrame))) {
					CChildFrame* pChildFrm = (CChildFrame*)pWnd;
					CView* pView = (CView*)pChildFrm->GetAmdEdtView();
					if (pView) {
						if (pView->IsKindOf(RUNTIME_CLASS(CAmindPDFView))) {
							CAmindPDFView* pAmndPDView = (CAmindPDFView*)pView;
							if (pAmndPDView) {
								
								CAmdEdt_PDFView* pPDFView = pAmndPDView->GetPDFView();
								if (pPDFView) {
									pPDFView->UpdateAnnotPopupContents();
								}
								
								CAmindPDFDoc* pDoc = pAmndPDView->GetDocument();
								if (pDoc) {
									if (pDoc->IsChanged()) {
										CString csTitle = pDoc->GetTitle();
										CAmdEdt_SavePromptDlg dlg(csTitle, this);
										int nRet = dlg.DoModal();
										if (nRet == IDOK) {
											pDoc->Save();
										}
										else if (nRet == IDCANCEL) {
											return;
										}

									}
								}
							}
						}

					}
				}
			}
		}
	}
	
	CMDIFrameWndEx::OnClose();
}

void CMainFrame::OnHelp()
{

	ShellExecuteW(NULL, L"open", CAmdEdt_LanguageMgr::BuildSiteUrl(_T("/docs")), NULL, NULL, SW_SHOW);
}
void CMainFrame::OnPDF2Png()
{
	CAmindPDFView* pAmdView = GetCurActiveAmdView();
	if (pAmdView) {
		pAmdView->OnPDF2Png();
	}
}
void CMainFrame::OnPDF2Jpeg()
{
	CAmindPDFView* pAmdView = GetCurActiveAmdView();
	if (pAmdView) {
		pAmdView->OnPDF2Jpeg();
	}
}
void CMainFrame::OnPDF2Bmp()
{
	CAmindPDFView* pAmdView = GetCurActiveAmdView();
	if (pAmdView) {
		pAmdView->OnPDF2Bmp();
	}
}
void CMainFrame::OnPDF2Tiff()
{
	CAmindPDFView* pAmdView = GetCurActiveAmdView();
	if (pAmdView) {
		pAmdView->OnPDF2Tiff();
	}
}
void CMainFrame::OnPDF2Gif()
{
	CAmindPDFView* pAmdView = GetCurActiveAmdView();
	if (pAmdView) {
		pAmdView->OnPDF2Gif();
	}
}
void CMainFrame::OnAddWatermark()
{
	CAmindPDFView* pAmdView = GetCurActiveAmdView();
	if (pAmdView) {
		pAmdView->OnAddWatermark();
	}
}
void CMainFrame::OnUpdateWatermark()
{
	CAmindPDFView* pAmdView = GetCurActiveAmdView();
	if (pAmdView) {
		pAmdView->OnUpdateWatermark();
	}
}
void CMainFrame::OnRemoveWatermark()
{
	CAmindPDFView* pAmdView = GetCurActiveAmdView();
	if (pAmdView) {
		pAmdView->OnRemoveWatermark();
	}
}
void CMainFrame::OnAddBackground()
{
	CAmindPDFView* pAmdView = GetCurActiveAmdView();
	if (pAmdView) {
		pAmdView->OnAddBackground();
	}
}
void CMainFrame::OnUpdateBackground()
{
	CAmindPDFView* pAmdView = GetCurActiveAmdView();
	if (pAmdView) {
		pAmdView->OnUpdateBackground();
	}
}
void CMainFrame::OnRemoveBackground()
{
	CAmindPDFView* pAmdView = GetCurActiveAmdView();
	if (pAmdView) {
		pAmdView->OnRemoveBackground();
	}
}
void CMainFrame::OnAddHeaderFooter()
{
	CAmindPDFView* pAmdView = GetCurActiveAmdView();
	if (pAmdView) {
		pAmdView->OnAddHeaderFooter();
	}
}
void CMainFrame::OnUpdateHeaderFooter()
{
	CAmindPDFView* pAmdView = GetCurActiveAmdView();
	if (pAmdView) {
		pAmdView->OnUpdateHeaderFooter();
	}
}
void CMainFrame::OnRemoveHeaderFooter()
{
	CAmindPDFView* pAmdView = GetCurActiveAmdView();
	if (pAmdView) {
		pAmdView->OnRemoveHeaderFooter();
	}
}
void CMainFrame::OnAddBates()
{
	CAmindPDFView* pAmdView = GetCurActiveAmdView();
	if (pAmdView) {
		pAmdView->OnAddBates();
	}
}

void CMainFrame::OnUpdateBates()
{
	CAmindPDFView* pAmdView = GetCurActiveAmdView();
	if (pAmdView) {
		pAmdView->OnUpdateBates();
	}
}
void CMainFrame::OnRemoveBates()
{
	CAmindPDFView* pAmdView = GetCurActiveAmdView();
	if (pAmdView) {
		pAmdView->OnRemoveBates();
	}
}
void CMainFrame::OnCreateBlankDoc()
{
	
	CAmindPDFView* pAmdView = GetCurActiveAmdView();
	if (pAmdView) {
		pAmdView->OnCreateBlankDoc();
	}
}
void CMainFrame::OnCreateFromFile()
{
	CAmindPDFView* pAmdView = GetCurActiveAmdView();
	if (pAmdView) {
		pAmdView->OnCreateFromFile();
	}
}
void CMainFrame::SetRegisterBtnText(const CString& cs)
{
	CRect rcBtn;
	CAmdEdt_TitleBtn* pBtn = this->GetTitleBtnByCmdID(ID_TITLESYSBAR_ACCOUNT);
	if (pBtn) {
		pBtn->GetRect(rcBtn);
		this->ClientToScreen(rcBtn);

		
		pBtn->SetText(cs);
		
		CRect rcSysBtns;
		if (m_pTitleSysToolbar) {
			rcSysBtns = m_pTitleSysToolbar->GetRect();
		}

		CRect rcAccount;
		if (m_pTitleAccountToolbar) {
			CPoint pt(0, 0);
			m_pTitleAccountToolbar->SetStartPos(pt, TRUE);
			CRect rc = m_pTitleAccountToolbar->GetRect();
			int dx = rcSysBtns.left - 24 - rc.right;
			int dy = (rcSysBtns.top + rcSysBtns.Height() / 2) - (rc.top + rc.Height() / 2);
			m_pTitleAccountToolbar->Offset(dx, dy + 2);
			m_pTitleAccountToolbar->DeflateBtns(0, 2);
			rcAccount = m_pTitleAccountToolbar->GetRect();
		}
		OnNcPaint();
	}
	
}
void CMainFrame::DleBuyNowBtn()
{
	CRect rcBtn;
	CAmdEdt_TitleBtn* pBtn = this->GetTitleBtnByCmdID(ID_TITLEBAR_BUYNOW);
	if (pBtn) {
		pBtn->GetRect(rcBtn);
		this->ClientToScreen(rcBtn);

		
		
		m_pTitleAccountToolbar->RemoveBtn(pBtn);
		
		
		CRect rcSysBtns;
		if (m_pTitleSysToolbar) {
			rcSysBtns = m_pTitleSysToolbar->GetRect();
		}

		CRect rcAccount;
		if (m_pTitleAccountToolbar) {
			CPoint pt(0, 0);
			m_pTitleAccountToolbar->SetStartPos(pt, TRUE);
			CRect rc = m_pTitleAccountToolbar->GetRect();
			int dx = rcSysBtns.left - 24 - rc.right;
			int dy = (rcSysBtns.top + rcSysBtns.Height() / 2) - (rc.top + rc.Height() / 2);
			m_pTitleAccountToolbar->Offset(dx, dy + 2);
			m_pTitleAccountToolbar->DeflateBtns(0, 2);
		}
		OnNcPaint();
	}
}
void CMainFrame::OnHasLicense()
{
	CString csUser, csPwd, csToken;
	BOOL bKey = FALSE;
	BOOL bWeixin = FALSE;
	BOOL bExistUser = theApp.GetStoreUserInfo(bKey, bWeixin, csUser, csPwd, csToken);
	if (theApp.HasLicense()) {
		DleBuyNowBtn();
		if (bExistUser && !bKey) {
			SetRegisterBtnText(csUser);
			
		}
		else {
			UpdateAccountBtn(L"");
		}
	}
	else {
		CString csTitle = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_TITESYSBAR_ACCOUNT);
		if (!csUser.IsEmpty()) {
			if (!bKey) {
				csTitle = CAmdEdt_LanguageMgr::LoadStringW("AmindPDF", IDS_ACCOUNT_BTN_UPGRADE);
			}
			else {
				csTitle = CAmdEdt_LanguageMgr::LoadStringW("AmindPDF", IDS_ACTIVE);
			}

		}
		else {

		}
		SetRegisterBtnText(csUser);
	}
}
void CMainFrame::OnAfterLogout()
{
	CString csReg = CAmdEdt_LanguageMgr::LoadStringW("AmindPDF", IDS_TITLEBAR_LOGIN);
	SetRegisterBtnText(csReg);

	
	
	
	
	
	
	
	CUiConfigCache::Clear();
	
	
	CUiConfigState::Reset();

	
	
	
	
	
	
	
	
	
	amdcustom::Reset();

	
	
	amdfloatbars::Reset();

	





	SendMessageToDescendants(WM_UICONFIG_CHANGED, 0, 0, TRUE, TRUE);

	
	
	
	RelayoutToolPane();

	
	if (m_wndHome.GetSafeHwnd()) {
		m_wndHome.OnAfterLogout();
	}
}
void CMainFrame::ShowVIPAccountDlg()
{
	CRect rcBtn;
	CAmdEdt_TitleBtn* pBtn = this->GetTitleBtnByCmdID(ID_TITLESYSBAR_ACCOUNT);
	if (pBtn) {
		pBtn->GetRect(rcBtn);
		this->ClientToScreen(rcBtn);

		CString csUser, csPwd, csToken;
		BOOL bKey = FALSE;
		BOOL bWeixin = FALSE;
		BOOL bExistUser = theApp.GetStoreUserInfo(bKey, bWeixin, csUser, csPwd, csToken);
		
		CAmdEdtVIPAccountDlg dlg;
		dlg.m_bKeyMode = bKey;
		dlg.m_rcAccountShow = rcBtn;
		dlg.DoModal();
	}
	
}
void CMainFrame::ShowInstallKeyDlg()
{
	CAmdEdtUseKeyLoginDlg dlg;
	if (IDOK == dlg.DoModal()) {
		if (theApp.HasLicense()) {
			UpdateAccountBtn(L"");
			DleBuyNowBtn();
			
			ShowVIPAccountDlg();
		}
	}
}
void CMainFrame::OnLoginSuccess()
{
	
	CRect rcBtn;
	CAmdEdt_TitleBtn* pBtn = this->GetTitleBtnByCmdID(ID_TITLESYSBAR_ACCOUNT);
	if (pBtn) {
		pBtn->GetRect(rcBtn);
		this->ClientToScreen(rcBtn);
	}
	CString csUser, csPwd, csToken;
	BOOL bKey = FALSE;
	BOOL bWeixin = FALSE;
	if (theApp.GetStoreUserInfo(bKey, bWeixin, csUser, csPwd, csToken)) {
		if (theApp.HasLicense()) {
			
			
			SetRegisterBtnText(csUser);
		}
		else {
			
			CString csUpgrade = CAmdEdt_LanguageMgr::LoadStringW("AmindPDF", IDS_ACCOUNT_BTN_UPGRADE);
			SetRegisterBtnText(csUpgrade);
		}
	}
	
	
	
	
	
	
	
	
	
	
	
	
}
































namespace
{






struct UiConfigFetchJob
{
	CMainFrame* pFrm;
	unsigned    uEpoch;
};

struct UiConfigResetJob
{
	CMainFrame* pFrm;
	unsigned    uEpoch;
	int         nIfRevision;
};


struct UiConfigResetResult
{
	int      kind;
	CStringA body;
};







UINT _UiConfigThreadProc(LPVOID param)
{
	UiConfigFetchJob* pJob = (UiConfigFetchJob*)param;
	CMainFrame* pFrm = (pJob != NULL) ? pJob->pFrm : NULL;
	const unsigned uEpoch = (pJob != NULL) ? pJob->uEpoch : 0;
	delete pJob;

	CStringA* pBody = new CStringA;

	CAmdEdt_LicenseMgr* pMgr = theApp.GetLicenseMgr();
	if (pMgr == NULL || !pMgr->FetchUiConfigBody(*pBody)) {
		delete pBody;
		pBody = NULL;   
	}

	if (pFrm != NULL && pFrm->GetSafeHwnd() != NULL) {
		
		if (pFrm->PostMessage(WM_UICONFIG_READY, uEpoch, (LPARAM)pBody) == FALSE) {
			delete pBody;   
		}
	}
	else {
		delete pBody;
	}
	return 0;
}







UINT _UiConfigResetThreadProc(LPVOID param)
{
	UiConfigResetJob* pJob = (UiConfigResetJob*)param;
	CMainFrame* pFrm = (pJob != NULL) ? pJob->pFrm : NULL;
	const unsigned uEpoch = (pJob != NULL) ? pJob->uEpoch : 0;
	const int nIfRevision = (pJob != NULL) ? pJob->nIfRevision : -1;
	delete pJob;

	CStringA aBody;
	CApiError err;
	CAmdEdt_LicenseMgr* pMgr = theApp.GetLicenseMgr();
	const BOOL bOk = (pMgr != NULL) && pMgr->ResetUiConfig(nIfRevision, aBody, &err);
	const BOOL bConflict = (!bOk && err.nHttpStatus == 409);
	if (!bOk && !bConflict) {
		return 0;   
	}

	UiConfigResetResult* pRes = new UiConfigResetResult;
	pRes->kind = bOk ? 1 : 2;
	pRes->body = aBody;

	if (pFrm != NULL && pFrm->GetSafeHwnd() != NULL) {
		if (pFrm->PostMessage(WM_UICONFIG_RESET_DONE, uEpoch, (LPARAM)pRes) == FALSE) {
			delete pRes;
		}
	}
	else {
		delete pRes;
	}
	return 0;
}

} 












LRESULT CMainFrame::OnLoginSucceeded(WPARAM , LPARAM )
{
	
	
	
	ApplyUiConfigFromCache();

	
	
	
	int nIfRevision = -1;
	if (LoadPendingUiConfigReset(&nIfRevision)) {
		StartUiConfigReset(nIfRevision);
	} else {
		ApplyUiConfigAsync();
	}

	












	amdplugin::CheckMyPluginsAsync(GetSafeHwnd(), false);

	













	













	for (POSITION posTpl = theApp.GetFirstDocTemplatePosition(); posTpl != NULL; ) {
		CDocTemplate* pTpl = theApp.GetNextDocTemplate(posTpl);
		if (pTpl == NULL) continue;
		for (POSITION posDoc = pTpl->GetFirstDocPosition(); posDoc != NULL; ) {
			CDocument* pDoc = pTpl->GetNextDoc(posDoc);
			if (pDoc == NULL) continue;
			for (POSITION posView = pDoc->GetFirstViewPosition(); posView != NULL; ) {
				CView* pView = pDoc->GetNextView(posView);
				CAmindPDFView* pAmdView = DYNAMIC_DOWNCAST(CAmindPDFView, pView);
				if (pAmdView == NULL) {
					continue;
				}
				
				CAmdEdt_ShowView* pShow = pAmdView->GetShowView();
				if (pShow == NULL) {
					continue;
				}
				CAmdEdt_AiChatView* pAi = pShow->GetAiView();
				if (pAi != NULL) {
					pAi->OnAccountChanged();
				}
			}
		}
	}

	return 0;
}































void CMainFrame::LaunchAiBuilderPage(LPCTSTR pszNext)
{
	CAmdEdt_LicenseMgr* pMgr = theApp.GetLicenseMgr();
	if (pMgr == NULL || pszNext == NULL || *pszNext == _T('\0'))
		return;

	







	if (!pMgr->IsLogin())
	{
		AmdEdtLoginDlg dlg;
		if (dlg.DoModal() != IDOK)
			return;
		if (!pMgr->IsLogin())
			return;
		LaunchAiBuilderPage(pszNext);	
		return;
	}

	CStringA aBody;
	if (!pMgr->FetchHandoffTicket(pszNext, aBody) || aBody.GetLength() <= 0)
	{
		
		AfxMessageBox(CAmdEdt_LanguageMgr::LoadStringW("AmindPDF", IDS_ERR_NETWORK),
		              MB_ICONWARNING | MB_OK);
		return;
	}

	
	CString strTicket;
	{
		Json::Value root;
		Json::Reader reader;
		const std::string utf8((LPCSTR)aBody.GetString());
		if (reader.parse(utf8, root, false) && root.isObject())
		{
			const Json::Value& v = root["ticket"];
			if (v.isString())
				strTicket = CString(CA2W(v.asCString(), CP_UTF8));
		}
	}
	if (strTicket.IsEmpty())
	{
		AfxMessageBox(CAmdEdt_LanguageMgr::LoadStringW("AmindPDF", IDS_ERR_GENERIC),
		              MB_ICONWARNING | MB_OK);
		return;
	}

	
	const CString strQuery = CString(_T("t=")) + strTicket;
	const CString strUrl = CAmdEdt_LanguageMgr::BuildSiteUrl(_T("/api/v1/auth/handoff"), strQuery);
	::ShellExecuteW(NULL, L"open", strUrl, NULL, NULL, SW_SHOW);
}

void CMainFrame::OnMainmenuAiCustom()
{
	
	
	
	LaunchAiBuilderPage(_T("/ai/builder?tab=custom"));
}






void CMainFrame::OnMainmenuAiPlugin()
{
	
	LaunchAiBuilderPage(_T("/ai/builder?tab=develop"));
}







void CMainFrame::OnMainmenuPlugins()
{
	CPluginManagerDlg dlg(this);
	dlg.DoModal();
}

LRESULT CMainFrame::OnPluginCheckReady(WPARAM , LPARAM lParam)
{
	std::vector<amdplugin::PluginCandidate>* pItems =
		(std::vector<amdplugin::PluginCandidate>*)lParam;
	if (pItems == NULL)
		return 0;
	if (pItems->empty())
	{
		delete pItems;
		return 0;
	}

	
	
	
	if (!IsWindowVisible())
	{
		delete pItems;
		
		
		return 0;
	}

	const std::vector<amdplugin::PluginCandidate> items = *pItems;
	delete pItems;		

	CPluginInstallPromptDlg dlg(CPluginInstallPromptDlg::ModeInstall, items, this);
	
	
	
	
	amdplugin::LogText(L"[plugin] 正在询问用户是否安装（模态框已打开）");
	const INT_PTR nChoice = dlg.DoModal();
	{
		CString strMsg;
		strMsg.Format(L"[plugin] 用户在安装确认框上选了：%s（nResult=%d）",
		              (nChoice == IDOK) ? L"现在安装" :
		              (nChoice == IDCANCEL) ? L"以后再说" : L"异常/对话框没建出来",
		              (int)nChoice);
		amdplugin::LogText(strMsg);
	}
	if (nChoice == IDABORT)
		return 0;		
	if (nChoice != IDOK)
	{
		
		
		amdplugin::MarkDeclined(items);
		return 0;
	}

	





	amdplugin::LogText(L"[plugin] 安装包已就绪：关闭客户端 → 安装 → 自动拉回来");
	PostMessage(WM_CLOSE);
	return 0;
}

LRESULT CMainFrame::OnUiConfigReady(WPARAM wParam, LPARAM lParam)
{
	CStringA* pBody = (CStringA*)lParam;

	
	
	if ((unsigned)wParam != m_uUiConfigEpoch) {
		delete pBody;
		return 0;
	}

	if (pBody == NULL) {
		return 0;   
	}

	
	
	
	CUiConfigCache::Save(*pBody);
	ApplyUiConfigBody(*pBody);

	delete pBody;
	return 0;
}










LRESULT CMainFrame::OnUiConfigResetDone(WPARAM wParam, LPARAM lParam)
{
	UiConfigResetResult* pRes = (UiConfigResetResult*)lParam;
	if (pRes == NULL) {
		return 0;
	}

	if ((unsigned)wParam != m_uUiConfigEpoch) {
		delete pRes;   
		return 0;
	}

	if (pRes->kind == 1) {
		ClearPendingUiConfigReset();

		
		
		AmdUiConfigLayout cfg;
		const int nRev = AmdParseUiConfig(pRes->body, cfg) ? cfg.revision : -1;
		CStringA aCache;
		if (nRev >= 0) {
			aCache.Format("{\"config\":{\"version\":1},\"revision\":%d}", nRev);
			m_nUiConfigRevision = nRev;
		} else {
			aCache = "{\"config\":{\"version\":1}}";
			m_nUiConfigRevision = -1;
		}
		CUiConfigCache::Save(aCache);
	}
	else if (pRes->kind == 2) {
		ClearPendingUiConfigReset();

		
		
		if (!pRes->body.IsEmpty()) {
			CUiConfigCache::Save(pRes->body);
			ApplyUiConfigBody(pRes->body);
		}

		CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_UICONFIG_RESET_CONFLICT);
		if (cs.IsEmpty()) {
			cs = L"A newer customization was applied on another device. "
			     L"That one has been applied to this computer instead.";
		}
		AfxMessageBox(cs, MB_OK | MB_ICONINFORMATION);
	}

	delete pRes;
	return 0;
}











void CMainFrame::OnMainMenuRestoreDefault()
{
	CString csConfirm =
		CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_UICONFIG_RESET_CONFIRM);
	if (csConfirm.IsEmpty()) {
		csConfirm = L"Restore the default interface and appearance?\r\n\r\n"
		            L"This clears the layout applied by AI Customize and resets the "
		            L"theme to the default. The change is saved to your account.";
	}
	if (AfxMessageBox(csConfirm, MB_YESNO | MB_ICONQUESTION) != IDYES) {
		return;
	}

	
	const int nIfRevision = m_nUiConfigRevision;

	
	m_uUiConfigEpoch++;

	
	const CStringA aEmpty = "{\"config\":{\"version\":1}}";
	ApplyUiConfigBody(aEmpty);

	
	if (CSkinMgr* pSkin = CSkinMgr::Get()) {
		pSkin->RestoreDefaultAppearance(TRUE, TRUE);
		pSkin->ClearAccountAppearance();
	}

	
	CUiConfigCache::Save(aEmpty);

	
	SavePendingUiConfigReset(nIfRevision);
	StartUiConfigReset(nIfRevision);
}

void CMainFrame::StartUiConfigReset(int nIfRevision)
{
	UiConfigResetJob* pJob = new UiConfigResetJob;
	pJob->pFrm = this;
	pJob->uEpoch = m_uUiConfigEpoch;
	pJob->nIfRevision = nIfRevision;
	::AfxBeginThread(_UiConfigResetThreadProc, pJob);
}

void CMainFrame::ApplyUiConfigFromCache()
{
	CStringA aBody;
	if (!CUiConfigCache::Load(aBody)) {
		return;   
	}
	ApplyUiConfigBody(aBody);
}

void CMainFrame::ApplyUiConfigAsync()
{
	UiConfigFetchJob* pJob = new UiConfigFetchJob;
	pJob->pFrm = this;
	pJob->uEpoch = m_uUiConfigEpoch;
	::AfxBeginThread(_UiConfigThreadProc, pJob);
}

void CMainFrame::ApplyUiConfigBody(const CStringA& aBody)
{
	CStringArray arrUnknown;

	
	
	AmdUiConfigLayout cfg;
	if (!AmdParseUiConfig(aBody, cfg)) {
		return;
	}

	
	
	if (cfg.revision >= 0) {
		m_nUiConfigRevision = cfg.revision;
	}

	CStringArray& arrNames = cfg.names;
	CStringArray& arrHomeParts = cfg.homeParts;
	CStringArray& arrSidebarOpen = cfg.sidebarOpen;
	const int nSidebarExpanded = cfg.sidebarExpanded;
	const BOOL bFileGroupRight = cfg.fileGroupRight;

	
	
	
	CUiConfigState::Set(arrNames, arrHomeParts, arrSidebarOpen, nSidebarExpanded);
	
	
	CUiConfigState::SetFileGroupRight(bFileGroupRight);
	CUiConfigState::SetViewToolbarHidden(cfg.viewToolbarHidden);
	CUiConfigState::SetPageBarHidden(cfg.pageBarHidden);
	
	CUiConfigState::SetZoomHidden(cfg.zoomHidden);
	
	
	{
		int nPageMode = 0;
		if (cfg.pageMode.CompareNoCase(_T("single")) == 0) nPageMode = 1;
		else if (cfg.pageMode.CompareNoCase(_T("continuous")) == 0) nPageMode = 2;
		else if (cfg.pageMode.CompareNoCase(_T("single_facing")) == 0) nPageMode = 3;
		else if (cfg.pageMode.CompareNoCase(_T("continuous_facing")) == 0) nPageMode = 4;
		else if (cfg.pageMode.CompareNoCase(_T("cover")) == 0) nPageMode = 5;
		CUiConfigState::SetPageMode(nPageMode);
	}
	
	{
		int nPageZoom = 0;
		if (cfg.pageZoom.CompareNoCase(_T("fit_width")) == 0) nPageZoom = 1;
		else if (cfg.pageZoom.CompareNoCase(_T("fit_page")) == 0) nPageZoom = 2;
		else if (cfg.pageZoom.CompareNoCase(_T("fit_height")) == 0) nPageZoom = 3;
		else if (cfg.pageZoom.CompareNoCase(_T("actual_size")) == 0) nPageZoom = 4;
		CUiConfigState::SetPageZoom(nPageZoom);
	}
	
	
	
	CUiConfigState::SetAiPanel(cfg.aiPanelOpen, cfg.aiPanelWidthRatio);
	CUiConfigState::SetContextMenu(cfg.contextMenuAnnotateFirst, cfg.contextMenuButtons);
	
	
	CUiConfigState::SetContextMenuItems(cfg.hasContextMenuItems, cfg.contextMenuItems);

	










	if (CSkinMgr* pSkin = CSkinMgr::Get()) {
		if (pSkin->AccountAppearanceIsNewer(cfg.revision)) {
			if (cfg.hasTheme) {
				pSkin->ApplyUiConfigTheme(cfg.themeMode, cfg.themeAccent, TRUE);
			}
			if (!cfg.viewBackground.IsEmpty()) {
				pSkin->ApplyUiConfigViewBg(cfg.viewBackground, TRUE);
			}
			pSkin->MarkAccountAppearanceApplied(cfg.revision);
		}
	}

	
	
	
	
	
	
	
	amdcustom::ApplyFromConfigBody(aBody);

	
	
	CUiConfigState::SetRowVisibility(cfg.mainRowHidden, cfg.userRowHidden);

	
	
	
	
	
	
	amdfloatbars::ApplyFromConfigBody(aBody);

	














	SendMessageToDescendants(WM_UICONFIG_CHANGED, 0, 0, TRUE, TRUE);

	
	m_wndToolPane.ApplyHidden(arrNames, &arrUnknown);
	
	
	amdfloatbars::ApplyHiddenNamesToFileBar(arrNames);

	















	RelayoutToolPane();
	







	amdfloatbars::RefitActiveToolbar();

	
	
	
	
	
	
	
	
	if (m_wndHome.GetSafeHwnd()) {
		m_wndHome.ApplyHidden(arrHomeParts, arrNames);
	}
	else {
		m_arrPendingHomeParts.RemoveAll();
		m_arrPendingHomeParts.Copy(arrHomeParts);
		m_arrPendingHomeNames.RemoveAll();
		m_arrPendingHomeNames.Copy(arrNames);
		m_bPendingHomeConfig = TRUE;
	}

	if (arrUnknown.GetSize() > 0) {
		CString csLog;
		for (INT_PTR i = 0; i < arrUnknown.GetSize(); i++) {
			csLog += arrUnknown.GetAt(i);
			csLog += _T(" ");
		}
		TRACE(_T("[ui-config] 本构建没有这些按钮，已忽略: %s\n"), (LPCTSTR)csLog);
	}
}
	










void CMainFrame::OnAccount()
{
	

































































	CRect rcBtn;
	CAmdEdt_TitleBtn* pBtn = this->GetTitleBtnByCmdID(ID_TITLESYSBAR_ACCOUNT);
	if (pBtn) {
		pBtn->GetRect(rcBtn);
		this->ClientToScreen(rcBtn);
	}
	CString csUser, csPwd, csToken;
	BOOL bKey = FALSE;
	BOOL bWeixin = FALSE;
	BOOL bExistUser = theApp.GetStoreUserInfo(bKey, bWeixin, csUser, csPwd, csToken);
	
	if (bExistUser) {
		if (theApp.HasLicense()) {
			SetRegisterBtnText(csUser);
		}
		else {
			CString csUpgrade = CAmdEdt_LanguageMgr::LoadStringW("AmindPDF", IDS_ACCOUNT_BTN_UPGRADE);
			SetRegisterBtnText(csUpgrade);
		}

		
		CAmdEdtAccountDlg dlg;
		
		dlg.m_rcAccountShow = rcBtn;
		dlg.m_csAccount = csUser;
		dlg.m_nVipType = theApp.GetLicenseType();
		dlg.m_csExpireDate = theApp.GetExpiredDate();
		dlg.m_csTitleDesc = dlg.m_nVipType < 0 ? L"" : CAmdEdt_LanguageMgr::LoadStringW("AmindPDF", IDS_ACCOUNTPANE_CONTENTTITLE);
		dlg.DoModal();
		return;
	}
	else {
		AmdEdtLoginDlg dlg;
		if (IDOK == dlg.DoModal()) {
			
			
			
			
			{
				BOOL bKey2 = FALSE;
				BOOL bWeixin2 = FALSE;
				CString csUser2, csPwd2, csToken2;
				if (theApp.GetStoreUserInfo(bKey2, bWeixin2, csUser2, csPwd2, csToken2)) {
					csUser = csUser2;
				}
			}

			if (theApp.HasLicense()) {
				SetRegisterBtnText(csUser);
			}
			else {
				CString csUpgrade = CAmdEdt_LanguageMgr::LoadStringW("AmindPDF", IDS_ACCOUNT_BTN_UPGRADE);
				SetRegisterBtnText(csUpgrade);
			}

			CAmdEdtAccountDlg dlg;
			
			dlg.m_rcAccountShow = rcBtn;
			dlg.m_csAccount = csUser;
			dlg.m_nVipType = theApp.GetLicenseType();
			dlg.m_csExpireDate = theApp.GetExpiredDate();
			dlg.m_csTitleDesc = dlg.m_nVipType < 0 ? L"" : CAmdEdt_LanguageMgr::LoadStringW("AmindPDF", IDS_ACCOUNTPANE_CONTENTTITLE);
			dlg.DoModal();
		}
	}

}
void CMainFrame::OnActiveChildFrame()
{
	
	
	
	
	HideNonDocViews();
	ShowHomePage(FALSE);
}
void CMainFrame::ShowLoginDlg()
{
	CString csUser, csPwd, csToken;
	BOOL bKey = FALSE;
	BOOL bWeixin = FALSE;
	BOOL bExistUser = theApp.GetStoreUserInfo(bKey, bWeixin, csUser, csPwd, csToken);
	BOOL bShow = TRUE;
	if (bExistUser) {
		if (theApp.HasLicense()) {
			bShow = FALSE;
		}
	}
	if (bShow) {
		CWXLoginDlg dlg;
		dlg.m_bEmailOnly = TRUE;

		m_bWeixinLoginDlgShowing = TRUE;
		int nRet = dlg.DoModal();
		m_bWeixinLoginDlgShowing = FALSE;
		if (nRet == IDOK) {
			CString csUser, csPwd, csToken;
			BOOL bKey = FALSE;
			BOOL bWeixin = FALSE;
			if (theApp.GetStoreUserInfo(bKey, bWeixin, csUser, csPwd, csToken)) {
				if (theApp.HasLicense()) {
					
					ShowVIPAccountDlg();
					return;
				}
			}
		}
	}
}

BOOL CMainFrame::PreTranslateMessage(MSG* pMsg)
{
	
	if (pMsg && (pMsg->message == WM_LBUTTONDOWN || pMsg->message == WM_RBUTTONDOWN
		|| pMsg->message == WM_NCLBUTTONDOWN || pMsg->message == WM_NCRBUTTONDOWN)) {
		CAnnotContextPane::HideOnOutsideClick(pMsg->hwnd,
			CAnnotContextPane::IsClickInsidePdfPage(pMsg->hwnd));
	}
	













	
	if (pMsg->message == WM_KEYDOWN || pMsg->message == WM_CHAR)
	{
		BOOL bCtrl = ::GetKeyState(VK_CONTROL) < 0;
		BOOL bShift = ::GetKeyState(VK_SHIFT) < 0;
		CAmdEdt_PDFView* pView = GetActivePDFView();
		if (bCtrl && bShift) {
			if (pMsg->wParam == 'S') {
				
				if (pView) {
					CAmindPDFDoc* pDoc = pView->GetAmdEdtDoc();
					if (pDoc) {
						pDoc->SaveAs();
					}
				}
				return TRUE;
			}
		}
		if (bCtrl) {
			if (pMsg->wParam == 'Q') {
				SendMessage(WM_SYSCOMMAND, SC_CLOSE, 0);
				return TRUE;
			}
			else if (pMsg->wParam == 'D') {
				OnFileProperties();
				return TRUE;
			}
			else if (pMsg->wParam == '0') {
				OnActualSize(); 
				return TRUE;
			}
			else if (pMsg->wParam == '1') {
				OnFitPage();
				return TRUE;
			}
			else if (pMsg->wParam == '2') {
				OnFitWidth();
				return TRUE;
			}
			else if (pMsg->wParam == '3') {
				OnFitHeight();
				return TRUE;
			}
			else if (pMsg->wParam == VK_ADD) {
				pView->OnZoomIn();
				return TRUE;
			}
			else if (pMsg->wParam == VK_SUBTRACT) {
				pView->OnZoomOut();
				return TRUE;
			}
		}
		




		if (WM_KEYDOWN == pMsg->message && pMsg->wParam == VK_F4) {
			CAmdEdt_PDFView* pView = GetActivePDFView();
			if (pView) {
				CAmdEdt_ShowView* pShowView = (CAmdEdt_ShowView*)pView->GetParent();
				if (pShowView) {
					CAmdEdt_NavPanelView* pPanelView = pShowView->GetNavPanelView();
					if (pPanelView) {
						pPanelView->Expand(!pPanelView->IsExpand());
					}
				}
			}
			return TRUE;
		}
	}

	


	
	return CMDIFrameWndEx::PreTranslateMessage(pMsg);
}







#define ALPHA_BAR_HEIGHT	36



#define CLR_ALPHA_BAR_BG       RGB(38, 38, 42)
#define CLR_ALPHA_BAR_BORDER   RGB(72, 72, 80)
#define CLR_ALPHA_BAR_TEXT     RGB(232, 232, 238)
#define CLR_ALPHA_BAR_LINK     RGB(94, 168, 255)
#define CLR_ALPHA_BAR_LINK_HOT RGB(150, 205, 255)

IMPLEMENT_DYNAMIC(CAlphaNoticeBar, CWnd)

CAlphaNoticeBar::CAlphaNoticeBar()
	: m_bShown(FALSE), m_bCanUpdate(FALSE), m_bHot(FALSE), m_bTracking(FALSE)
{
}

CAlphaNoticeBar::~CAlphaNoticeBar()
{
}

BEGIN_MESSAGE_MAP(CAlphaNoticeBar, CWnd)
	ON_WM_PAINT()
	ON_WM_ERASEBKGND()
	ON_WM_LBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_WM_MOUSELEAVE()
END_MESSAGE_MAP()

BOOL CAlphaNoticeBar::Create(CWnd* pParentWnd)
{
	LPCTSTR pszClass = AfxRegisterWndClass(CS_HREDRAW | CS_VREDRAW,
	                                        ::LoadCursor(NULL, IDC_ARROW), NULL, NULL);
	
	return CWnd::CreateEx(WS_EX_TOOLWINDOW, pszClass, _T(""),
	                      WS_CHILD | WS_CLIPSIBLINGS, CRect(0, 0, 0, 0),
	                      pParentWnd, 0);
}

void CAlphaNoticeBar::Show(const CString& csText, BOOL bCanUpdate)
{
	m_csText = csText;
	m_bCanUpdate = bCanUpdate;
	m_bHot = FALSE;
	m_bShown = TRUE;

	if (!m_font.GetSafeHandle()) {
		m_font.CreateFont(-14, 0, 0, 0, FW_NORMAL, FALSE, FALSE, 0,
		                  DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		                  CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE,
		                  _T("Microsoft YaHei"));
	}
	ShowWindow(SW_SHOW);
	Invalidate();
}

void CAlphaNoticeBar::Hide()
{
	m_bShown = FALSE;
	ShowWindow(SW_HIDE);
}

void CAlphaNoticeBar::Layout(const CRect& rcHost)
{
	if (!GetSafeHwnd() || !m_bShown) return;
	MoveWindow(rcHost.left, rcHost.top, rcHost.Width(), ALPHA_BAR_HEIGHT);
	BringWindowToTop();
}

void CAlphaNoticeBar::RecalcRects(const CRect& rcClient)
{
	const int nTop = (ALPHA_BAR_HEIGHT - 18) / 2;
	m_rcClose = CRect(rcClient.right - 26, rcClient.top + nTop,
	                  rcClient.right - 8, rcClient.top + nTop + 18);
	m_rcUpdate.SetRectEmpty();
	if (m_bCanUpdate) {
		m_rcUpdate = CRect(m_rcClose.left - 12 - 76, rcClient.top,
		                   m_rcClose.left - 12, rcClient.bottom);
	}
}

BOOL CAlphaNoticeBar::OnEraseBkgnd(CDC* )
{
	return TRUE;   
}

void CAlphaNoticeBar::OnPaint()
{
	CPaintDC dc(this);
	CRect rc;
	GetClientRect(rc);
	if (rc.IsRectEmpty()) return;

	dc.FillSolidRect(rc, CLR_ALPHA_BAR_BG);
	dc.FillSolidRect(rc.left, rc.bottom - 1, rc.Width(), 1, CLR_ALPHA_BAR_BORDER);

	RecalcRects(rc);
	dc.SetBkMode(TRANSPARENT);
	CFont* pOldFont = dc.SelectObject(&m_font);

	CRect rcText = rc;
	rcText.left += 14;
	rcText.right = (m_bCanUpdate ? m_rcUpdate.left : m_rcClose.left) - 10;
	dc.SetTextColor(CLR_ALPHA_BAR_TEXT);
	dc.DrawText(m_csText, rcText, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);

	if (m_bCanUpdate) {
		dc.SetTextColor(m_bHot ? CLR_ALPHA_BAR_LINK_HOT : CLR_ALPHA_BAR_LINK);
		dc.DrawText(_T("立即更新"), m_rcUpdate,
		            DT_CENTER | DT_VCENTER | DT_SINGLELINE);
	}

	
	CPen pen(PS_SOLID, 1, m_bHot ? CLR_ALPHA_BAR_LINK_HOT : RGB(150, 150, 158));
	CPen* pOldPen = dc.SelectObject(&pen);
	dc.MoveTo(m_rcClose.left, m_rcClose.top);
	dc.LineTo(m_rcClose.right, m_rcClose.bottom);
	dc.MoveTo(m_rcClose.right, m_rcClose.top);
	dc.LineTo(m_rcClose.left, m_rcClose.bottom);
	dc.SelectObject(pOldPen);

	dc.SelectObject(pOldFont);
}

void CAlphaNoticeBar::OnLButtonDown(UINT nFlags, CPoint point)
{
	CRect rc;
	GetClientRect(rc);
	RecalcRects(rc);

	if (m_rcClose.PtInRect(point)) {
		Hide();                      
		return;
	}
	if (m_bCanUpdate && m_rcUpdate.PtInRect(point)) {
		
		CMainFrame* pFrm = (CMainFrame*)AfxGetMainWnd();
		if (pFrm) pFrm->StartCheckUpdate();
		return;
	}
	CWnd::OnLButtonDown(nFlags, point);
}

void CAlphaNoticeBar::OnMouseMove(UINT nFlags, CPoint point)
{
	CRect rc;
	GetClientRect(rc);
	RecalcRects(rc);

	BOOL bHot = (m_bCanUpdate && m_rcUpdate.PtInRect(point)) ? TRUE : FALSE;
	if (bHot != m_bHot) {
		m_bHot = bHot;
		Invalidate(FALSE);
	}
	if (!m_bTracking) {
		TRACKMOUSEEVENT tme;
		tme.cbSize = sizeof(TRACKMOUSEEVENT);
		tme.dwFlags = TME_LEAVE;
		tme.hwndTrack = m_hWnd;
		tme.dwHoverTime = 0;
		::TrackMouseEvent(&tme);
		m_bTracking = TRUE;
	}
	CWnd::OnMouseMove(nFlags, point);
}

void CAlphaNoticeBar::OnMouseLeave()
{
	m_bTracking = FALSE;
	if (m_bHot) {
		m_bHot = FALSE;
		Invalidate(FALSE);
	}
	CWnd::OnMouseLeave();
}

void CMainFrame::LayoutAlphaNotice()
{
	if (!m_pAlphaNotice || !m_pAlphaNotice->GetSafeHwnd()) return;
	CRect rcClient;
	GetClientRect(rcClient);
	m_pAlphaNotice->Layout(rcClient);
}

LRESULT CMainFrame::OnAlphaTestNotice(WPARAM , LPARAM )
{
	return 0L;
}

static UINT _StartCheckUpdateThreadProc(LPVOID param) {
	CMainFrame* pMFrm = (CMainFrame*)param;
	pMFrm->StartCheckUpdate();
	return 0L;
}

void CMainFrame::StartCheckUpdate()
{
	CString csUrl; CString csMD5; CString csUpVer; CString csSize;
	CString csDescDef; CString csDescCurLan;
	BOOL bNewVer = CheckNewVersion(csUrl, csMD5, csUpVer, csSize, csDescDef, csDescCurLan);
	if (bNewVer) {
		if(m_pUpdateInfo){
			delete m_pUpdateInfo;
			
		}
		m_pUpdateInfo = new _UpdateInfo;
		m_pUpdateInfo->csMD5 = csMD5;
		m_pUpdateInfo->csUpVer = csUpVer;
		m_pUpdateInfo->csUrl = csUrl;
		m_pUpdateInfo->csSize = csSize;
		m_pUpdateInfo->csDescDef = csDescDef;
		m_pUpdateInfo->csDescCurLan = csDescCurLan;
		PostMessage(WM_GETUPDATER, 0, (LPARAM)m_pUpdateInfo);
	}
}
void CMainFrame::OnTimer(UINT_PTR nIDEvent)
{
	CWnd::OnTimer(nIDEvent);

	if (nIDEvent == TIMER_PLUGIN_CHECK) {
		KillTimer(nIDEvent);
		if (theApp.IsLogin()) {
			amdplugin::CheckMyPluginsAsync(GetSafeHwnd(), false);
		}
		return;
	}
	

	if (nIDEvent == TIMER_CHECKUPDATE) {

		if (m_bWeixinLoginDlgShowing) {
			return;
		}

		m_bShowUpdating = TRUE;
		KillTimer(nIDEvent);
		m_pCheckUpdateThread = ::AfxBeginThread(_StartCheckUpdateThreadProc, this);
	}
	return;
}

void CMainFrame::OnDropFiles(HDROP hDropInfo)
{
	
	int n = DragQueryFile(hDropInfo, -1, NULL, 0);
	if (n <= 0){
		return;
	}
	CStringArray arrImgs;
	for (int i = 0; i < n; i++) {
		TCHAR str[256];
		memset(str, 0, sizeof(str));
		DragQueryFile(hDropInfo, i, str, _countof(str));
		CString csFile = str;
		int nPos = csFile.ReverseFind(L'.');
		if (nPos > 0) {
			CString csExt = csFile.Right(csFile.GetLength() - nPos - 1);
			if (0 == csExt.CompareNoCase(L"png")
				|| 0 == csExt.CompareNoCase(L"jpg")
				|| 0 == csExt.CompareNoCase(L"bmp")
				|| 0 == csExt.CompareNoCase(L"gif")
				|| 0 == csExt.CompareNoCase(L"tiff")) {
				arrImgs.Add(csFile);
			}
		}
	}
	if (arrImgs.GetSize() > 0) {
		if (m_pTabMgr) {
			int nTabs = m_pTabMgr->CountTabs();
			if (nTabs > 0) {
				CWnd* pWnd = m_pTabMgr->GetCurSelTab()->GetAssociateWnd();
				if (pWnd && pWnd->IsKindOf(RUNTIME_CLASS(CChildFrame))) {
					CChildFrame* pChildFrm = (CChildFrame*)pWnd;
					CView* pView = (CView*)pChildFrm->GetAmdEdtView();
					if (pView) {
						if (pView->IsKindOf(RUNTIME_CLASS(CAmindPDFView))) {
							CAmindPDFView* pAmndPDView = (CAmindPDFView*)pView;
							if (pAmndPDView) {
								pAmndPDView->AddDragedImages(arrImgs);
							}
						}

					}
				}
			}
		}
		return;
	}
	
	



	

	CMDIFrameWndEx::OnDropFiles(hDropInfo);
}


void CMainFrame::ShowFullScreen()
{
	CMDIChildWnd* pChildWnd = MDIGetActive();
	if (NULL == pChildWnd) {
		return;
	}
	CWnd* pViewWnd = pChildWnd->GetActiveView();
	if (NULL == pViewWnd) {
		return;
	}
	CRect rectFrame, rectView, rectChild, rcScreen, rcWork;
	GetWindowRect(&rectFrame);
	m_rectFramePrev = rectFrame;
	MONITORINFO mi;
	mi.cbSize = sizeof(MONITORINFO);
	int nYOffset = 0;
	if (GetMonitorInfo(MonitorFromPoint(rectFrame.CenterPoint(), MONITOR_DEFAULTTONEAREST),
		&mi))
	{
		rcScreen = mi.rcMonitor;
		rcWork = mi.rcWork;
		if (mi.dwFlags != MONITORINFOF_PRIMARY){
			nYOffset = 1;
		}
	}
	
	SetRedraw(FALSE);

	pChildWnd->GetWindowRect(&rectChild);
	pViewWnd->GetWindowRect(&rectView);

	
	CRect rectClient;
	GetClientRect(&rectClient);
	ClientToScreen(&rectClient);
	rectFrame.InflateRect(
		(rectClient.left - rcScreen.left),
		(rectClient.top - rcScreen.top + (rectChild.top - rectFrame.top)-12),
		(rcScreen.right - rectClient.right),
		rcScreen.bottom - rectClient.bottom);
	rectFrame.InflateRect(1, 1);
	
	
	m_rectFullScreenWindow = rectFrame;
	m_bFullScreen = TRUE;

	m_rtNewChildFram = rectFrame;
	
	if (pChildWnd){
		pChildWnd->ModifyStyle(WS_THICKFRAME | WS_BORDER | WS_CAPTION, 0, SWP_NOSENDCHANGING | SWP_NOSIZE | SWP_NOZORDER | SWP_NOMOVE);
		pChildWnd->SetWindowPos(NULL,
			rectFrame.left, rectFrame.top, rectFrame.Width(), rectFrame.Height(),
			SWP_NOSENDCHANGING | SWP_NOSIZE | SWP_NOZORDER | SWP_NOMOVE);

	}
	ModifyStyle(WS_THICKFRAME | WS_BORDER | WS_CAPTION, 0, SWP_NOSENDCHANGING | SWP_NOSIZE | SWP_NOZORDER | SWP_NOMOVE);

	SetWindowPos(NULL, rectFrame.left, rectFrame.top,
		rectFrame.Width(), rectFrame.Height()+40, SWP_SHOWWINDOW | SWP_DRAWFRAME);
		
	RedrawWindow(NULL, NULL, RDW_INVALIDATE | RDW_UPDATENOW |
		RDW_ERASE | RDW_ALLCHILDREN);

}
void CMainFrame::ExitFullScreen()
{
	m_bFullScreen = FALSE;
	ModifyStyle(0, WS_THICKFRAME | WS_BORDER | WS_CAPTION, SWP_NOSIZE);

	SetRedraw(FALSE);
	SetWindowPos(NULL, m_rectFramePrev.left, m_rectFramePrev.top,
		m_rectFramePrev.Width(), m_rectFramePrev.Height(), SWP_NOZORDER);
	
	SetRedraw(TRUE);
	RedrawWindow(NULL, NULL, RDW_INVALIDATE | RDW_UPDATENOW |
		RDW_ERASE | RDW_ALLCHILDREN);
	AdjustDockingLayout();
}


void CMainFrame::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	

	CMDIFrameWndEx::OnKeyDown(nChar, nRepCnt, nFlags);
}
void CMainFrame::OnKeyUp(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	CMDIFrameWndEx::OnKeyUp(nChar, nRepCnt, nFlags);
}

void CMainFrame::OnMeasureItem(int nIDCtl, LPMEASUREITEMSTRUCT lpMeasureItemStruct)
{
	

	CMDIFrameWndEx::OnMeasureItem(nIDCtl, lpMeasureItemStruct);
}


void CMainFrame::OnDrawItem(int nIDCtl, LPDRAWITEMSTRUCT lpDrawItemStruct)
{
	

	CMDIFrameWndEx::OnDrawItem(nIDCtl, lpDrawItemStruct);
}


void CMainFrame::OnNewfilebtnOpenfile()
{
	
}


void CMainFrame::OnNewfilebtnCreateblankdocument()
{
	CBlankPageSettingDlg dlg;
	if (dlg.DoModal() == IDOK) {
		theApp.CreateBlankDoc(dlg.m_fWidth, dlg.m_fHeight, dlg.m_nPages, dlg.m_csDestTitle);
	}
}


void CMainFrame::OnNewfilebtnCreatefrommsword()
{
	
}


void CMainFrame::OnNewfilebtnCreatefrompowerpoint()
{
	
}


void CMainFrame::OnNewfilebtnCreatefrommsexcel()
{
	
}


void CMainFrame::OnNewfilebtnCreatefromimages()
{
	CMultiplDlg dlg;
	dlg.m_nBatchType = TYPE_BATCH_CREAT;
	dlg.m_csOp = L"";
	dlg.m_csOpTitle = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_HOMEPAGE_CREATEPDF);
	dlg.m_csTitle = dlg.m_csOpTitle;
	dlg.m_csDestExt = L".pdf";
	dlg.DoModal();
	return;
	





















































































































































}


void CMainFrame::OnNewfilebtnCombinpdfs()
{
	CMultiplDlg dlg;
	dlg.m_nBatchType = TYPE_BATCH_CREAT;
	dlg.m_csOp = L"";
	dlg.m_csOpTitle = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_HOMEPAGE_CREATEPDF);
	dlg.m_csTitle = dlg.m_csOpTitle;
	dlg.m_csDestExt = L".pdf";
	dlg.DoModal();
	return;
	




































































}


void CMainFrame::OnTabmenuClosethistab()
{
	if (m_pTabMgr) {
		m_pTabMgr->CloseThisTab();
	}
}


void CMainFrame::OnTabmenuPrintall()
{
	
	
	
	
	
	
	if (m_pTabMgr == NULL)
	{
		return;
	}

	CArray<CAmdPrintSource, CAmdPrintSource&> arrSources;

	
	
	for (int i = 0; i < m_pTabMgr->CountTabs(); i++)
	{
		CAmdEdt_Tab* pTab = m_pTabMgr->GetTab(i);
		if (pTab == NULL)
		{
			continue;
		}

		CWnd* pWnd = pTab->GetAssociateWnd();
		if (pWnd == NULL || !pWnd->IsKindOf(RUNTIME_CLASS(CChildFrame)))
		{
			continue;
		}

		CView* pView = (CView*)((CChildFrame*)pWnd)->GetAmdEdtView();
		if (pView == NULL || !pView->IsKindOf(RUNTIME_CLASS(CAmindPDFView)))
		{
			continue;
		}

		CAmdEdt_PDFView* pPDFView = ((CAmindPDFView*)pView)->GetPDFView();
		if (pPDFView == NULL)
		{
			continue;
		}

		CAmindPDFDoc* pDoc = pPDFView->GetAmdEdtDoc();
		if (pDoc == NULL || pDoc->GetPDDoc() == NULL || pDoc->GetPDDoc()->GetPageCount() <= 0)
		{
			continue;
		}

		CAmdPrintSource src;
		src.csPath    = pDoc->GetPathName();             
		src.pDoc      = pDoc->GetPDDoc();                
		src.pProvider = pPDFView->GetPrintProvider();    
		arrSources.Add(src);
	}

	if (arrSources.GetSize() == 0)
	{
		return;
	}

	CStringArray arrProblems;
	CAmdBatchPrint::Run(this, arrSources, arrProblems);
}


void CMainFrame::OnTabmenuPrint()
{
	OnFilePrint();
}
void CMainFrame::OnShowNavCtrlPanel()
{
	CAmindPDFView* pAmdView = GetCurActiveAmdView();
	if (pAmdView) {
		pAmdView->ShowPagesView();
	}
}

void CMainFrame::OnUpdateNavCtrlPanel(CCmdUI* pCmdUI)
{
	int nTabs = GetTabMgr()->CountTabs();
	if (0 == nTabs) {
		return;
	}
	CAmindPDFView* pAmdView = GetCurActiveAmdView();
	if (pAmdView) {
		pCmdUI->SetCheck(pAmdView->IsNavPanelShowing());
	}
}
void CMainFrame::OnUpdatePlaceSign(CCmdUI* pCmdUI)
{
	CStringA csName = theApp.GetCurTool()->GetName();
	BOOL bSignTool = 0 == csName.Compare(TNAME_PLACESIGN);
	pCmdUI->SetCheck(bSignTool);
}
void CMainFrame::OnReadMode()
{
	CAmindPDFView* pAmdView = GetCurActiveAmdView();
	if (pAmdView) {
		pAmdView->ShowShowView();
	}
}
void CMainFrame::OnEditPages()
{
	CAmindPDFView* pAmdView = GetCurActiveAmdView();
	if (pAmdView) {
		pAmdView->ShowPagesView();
	}
}
void CMainFrame::OnEditEdit()
{
	CAmindPDFView* pAmdView = GetCurActiveAmdView();
	if (pAmdView) {
		pAmdView->ShowShowView();
	}
}

void CMainFrame::OnEditAnnots()
{
	CAmindPDFView* pAmdView = GetCurActiveAmdView();
	if (pAmdView) {
		pAmdView->ShowShowView();
	}
}
void CMainFrame::OnEditConvert()
{
	CAmindPDFView* pAmdView = GetCurActiveAmdView();
	if (pAmdView) {
		pAmdView->ShowShowView();
	}
}
void CMainFrame::OnEditSign()
{
	CAmindPDFView* pAmdView = GetCurActiveAmdView();
	if (pAmdView) {
		pAmdView->ShowShowView();
	}
}
void CMainFrame::OnEditProtect()
{
	CAmindPDFView* pAmdView = GetCurActiveAmdView();
	if (pAmdView) {
		pAmdView->ShowShowView();
	}
}
void CMainFrame::OnEditTools()
{
	CAmindPDFView* pAmdView = GetCurActiveAmdView();
	if (pAmdView) {
		pAmdView->ShowShowView();
	}
}

void CMainFrame::OnUpdateToolOpen(CCmdUI* pCmdUI)
{
	pCmdUI->Enable(TRUE);
}

void CMainFrame::OpenRecentList(int iItem)
{
	CAmdEdt_RecntFileListMgr mgr;
	int nFiles = mgr.CountRecord();
	if (iItem >= 0 && iItem < nFiles) {
		CString csFile; BOOL bStick;
		mgr.GetRecord(iItem, csFile, bStick);
		if (::PathFileExists(csFile)) {
			theApp.OpenPDF(csFile);
		}
		else {
			CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_OPENRECENT_FILENOTEXIST);
			
			CString csTitle;
			CAmdEdt_PromptDlg dlg(csTitle, cs, NULL);
			int n = dlg.DoModal();
			if(n == IDOK){
				mgr.DeleteRecord(iItem);
			}
		}
		
	}
}
void CMainFrame::OnRecentList1()
{
	OpenRecentList(0);
}
void CMainFrame::OnRecentList2()
{
	OpenRecentList(1);
}
void CMainFrame::OnRecentList3()
{
	OpenRecentList(2);
}
void CMainFrame::OnRecentList4()
{
	OpenRecentList(3);
}
void CMainFrame::OnRecentList5()
{
	OpenRecentList(4);
}
void CMainFrame::OnRecentList6()
{
	OpenRecentList(5);
}
void CMainFrame::OnRecentList7()
{
	OpenRecentList(6);
}
void CMainFrame::OnRecentList8()
{
	OpenRecentList(7);
}
void CMainFrame::OnRecentList9()
{
	OpenRecentList(8);
}
void CMainFrame::OnRecentList10()
{
	OpenRecentList(9);
}

CWnd* CMainFrame::GetFloatHostView()
{
	CChildFrame* pChildWnd = (CChildFrame*)MDIGetActive();
	if (pChildWnd == NULL) {
		return NULL;
	}
	CView* pView = (CView*)pChildWnd->GetAmdEdtView();
	if (pView == NULL || !pView->IsKindOf(RUNTIME_CLASS(CAmindPDFView))) {
		return NULL;
	}
	CAmindPDFView* pAmdView = (CAmindPDFView*)pView;

	





	CAmdEdt_PDFView* pPDF = pAmdView->GetPDFView();
	if (pPDF != NULL && pPDF->GetSafeHwnd() != NULL && pPDF->IsWindowVisible()) {
		return pPDF;
	}
	CAmdEdt_NavPageThumbnView* pNav = pAmdView->GetPagesView();
	if (pNav != NULL && pNav->GetSafeHwnd() != NULL && pNav->IsWindowVisible()) {
		return pNav;
	}
	CAmdEdt_ShowView* pShow = pAmdView->GetShowView();
	if (pShow != NULL && pShow->GetSafeHwnd() != NULL && pShow->IsWindowVisible()) {
		return pShow;
	}
	return NULL;
}


CRect CMainFrame::GetFloatHostToolBarPos(CWnd* pHost)
{
	if (pHost == NULL) {
		pHost = GetFloatHostView();
	}
	if (pHost == NULL) {
		return CRect(0, 0, 0, 0);
	}
	if (pHost->IsKindOf(RUNTIME_CLASS(CAmdEdt_PDFView))) {
		return ((CAmdEdt_PDFView*)pHost)->GetMainToolBarPos();
	}
	if (pHost->IsKindOf(RUNTIME_CLASS(CAmdEdt_NavPageThumbnView))) {
		return ((CAmdEdt_NavPageThumbnView*)pHost)->GetMainToolBarPos();
	}
	return CRect(0, 0, 0, 0);
}

BOOL CMainFrame::GetFloatHostToolBarVisible(CWnd* pHost)
{
	if (pHost == NULL) {
		pHost = GetFloatHostView();
	}
	if (pHost == NULL) {
		return FALSE;
	}
	if (pHost->IsKindOf(RUNTIME_CLASS(CAmdEdt_PDFView))) {
		return ((CAmdEdt_PDFView*)pHost)->IsMainToolBarVisible();
	}
	if (pHost->IsKindOf(RUNTIME_CLASS(CAmdEdt_NavPageThumbnView))) {
		return ((CAmdEdt_NavPageThumbnView*)pHost)->IsMainToolBarVisible();
	}
	return FALSE;
}

CRect CMainFrame::GetFloatHostToolBarContentRect(CWnd* pHost)
{
	if (pHost == NULL) {
		pHost = GetFloatHostView();
	}
	if (pHost == NULL) {
		return CRect(0, 0, 0, 0);
	}
	if (pHost->IsKindOf(RUNTIME_CLASS(CAmdEdt_PDFView))) {
		return ((CAmdEdt_PDFView*)pHost)->GetMainToolBarContentRect();
	}
	if (pHost->IsKindOf(RUNTIME_CLASS(CAmdEdt_NavPageThumbnView))) {
		return ((CAmdEdt_NavPageThumbnView*)pHost)->GetMainToolBarContentRect();
	}
	return CRect(0, 0, 0, 0);
}

CRect CMainFrame::GetFloatHostFindRect(CWnd* pHost)
{
	if (pHost == NULL) {
		pHost = GetFloatHostView();
	}
	if (pHost != NULL && pHost->IsKindOf(RUNTIME_CLASS(CAmdEdt_PDFView))) {
		return ((CAmdEdt_PDFView*)pHost)->GetFindDlgRect();
	}
	return CRect(0, 0, 0, 0);
}

CAmdEdt_PDFView* CMainFrame::GetActivePDFView()
{
	CChildFrame* pChildWnd = (CChildFrame*)MDIGetActive();
	if (NULL == pChildWnd) {
		return NULL;
	}
	CView* pView = (CView*)pChildWnd->GetAmdEdtView();
	if (pView) {
		if (pView->IsKindOf(RUNTIME_CLASS(CAmindPDFView))) {
			CAmindPDFView* pAmndPDView = (CAmindPDFView*)pView;
			if (pAmndPDView) {
				CAmdEdt_PDFView* pPDFView = pAmndPDView->GetPDFView();
				return pPDFView;
				






			}
		}
	}
	return NULL;
}
class CUploadToCloudProgress : public iAmdEdt_Progress
{
public:
	CUploadToCloudProgress() {}
	~CUploadToCloudProgress() {}
	virtual int IsCancel() { return m_pPane->Cancelled(); }
	virtual void SetRange(float min, float max) {
		m_pPane->SetRange(min, max);
	}
	virtual void SetCurPos(float pos) {
		m_pPane->SetPos(pos);
		m_pPane->PeekAndPump();
	}

	CAmdEdt_ProgressPanel* m_pPane;
};
void CMainFrame::OnFileSaveToCloud()
{
	if (!theApp.IsLogin()) {
		theApp.DoLogin();
		return;
	}
	CAmdEdt_PDFView* pPDFView = GetActivePDFView();
	if (pPDFView) {
		CAmindPDFDoc* pDoc = pPDFView->GetAmdEdtDoc();
		if (pDoc) {
			CString csPath = pDoc->GetPath();
			if (csPath.IsEmpty()) {
				pDoc->Save();
				return;
			}
			else {
				CString csTitle = csPath;
				int nPos = csPath.ReverseFind(L'\\');
			
			
			
			
				csTitle = csPath.Right(csPath.GetLength() - nPos - 1);
				CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_UPLOADING);
				CAmdEdt_ProgressPanel pane(this, csTip, TRUE);
				pane.SetText(csTip);
				pane.SetRange(0, 100);
				pane.SetPos(0);
				pane.GoModal();
				
				CAmdEdt_CloudFileMgr mgr;
				CString csFID;
				CUploadToCloudProgress prog;
				prog.m_pPane = &pane;
				mgr.UploadFile(csPath, csTitle, csFID, &prog);
			}
		}
	}
}
void CMainFrame::OnFileExportToImg()
{
	CAmindPDFView* pPDFView = GetCurActiveAmdView();
	if (pPDFView) {
		CAmindPDFDoc* pDoc = pPDFView->GetDocument();
		if (pDoc) {
			CString csPath = pDoc->GetPath();
			if (csPath.IsEmpty()) {
				pDoc->Save();
				return;
			}
		}
		pPDFView->Convert2Imgs(2);
	}
}
void CMainFrame::OnFileExportToMSWord()
{
	CAmindPDFView* pPDFView = GetCurActiveAmdView();
	if (pPDFView) {
		CAmindPDFDoc* pDoc = pPDFView->GetDocument();
		if (pDoc) {
			CString csPath = pDoc->GetPath();
			if (csPath.IsEmpty()) {
				pDoc->Save();
				return;
			}
		}
		pPDFView->OnPDF2Word();
	}
}
void CMainFrame::OnFileExportToPpt()
{
	CAmindPDFView* pPDFView = GetCurActiveAmdView();
	if (pPDFView) {
		CAmindPDFDoc* pDoc = pPDFView->GetDocument();
		if (pDoc) {
			CString csPath = pDoc->GetPath();
			if (csPath.IsEmpty()) {
				pDoc->Save();
				return;
			}
		}
		pPDFView->OnPDF2PPT();
	}
}
void CMainFrame::OnFileExportToExcel()
{
	CAmindPDFView* pPDFView = GetCurActiveAmdView();
	if (pPDFView) {
		CAmindPDFDoc* pDoc = pPDFView->GetDocument();
		if (pDoc) {
			CString csPath = pDoc->GetPath();
			if (csPath.IsEmpty()) {
				pDoc->Save();
				return;
			}
		}
		pPDFView->OnPDF2Excel();
	}
}

void CMainFrame::OnFileCreateBlankDoc()
{
	CAmindPDFView* pPDFView = GetCurActiveAmdView();
	if (pPDFView) {
		CAmindPDFDoc* pDoc = pPDFView->GetDocument();
		if (pDoc) {
			CString csPath = pDoc->GetPath();
			if (csPath.IsEmpty()) {
				pDoc->Save();
				return;
			}
		}
		pPDFView->OnCreateBlankDoc();
	}
}
void CMainFrame::OnFileCreateFromWord()
{
	CAmindPDFView* pPDFView = GetCurActiveAmdView();
	if (pPDFView) {
		CAmindPDFDoc* pDoc = pPDFView->GetDocument();
		if (pDoc) {
			CString csPath = pDoc->GetPath();
			if (csPath.IsEmpty()) {
				pDoc->Save();
				return;
			}
		}
		pPDFView->OnCreatePDF();
	}
}
void CMainFrame::OnFileCreateFromExcel()
{
	OnFileCreateFromWord();
}
void CMainFrame::OnFileCreateFromPPT()
{
	OnFileCreateFromWord();
}
void CMainFrame::OnFileCreateFromOFD()
{
	OnFileCreateFromWord();
}
void CMainFrame::OnFileCreateFromImg()
{
	OnFileCreateFromWord();
}
void CMainFrame::OnFileCreateFromText()
{
	OnFileCreateFromWord();
}
void CMainFrame::OnFileCreateFromScanner()
{
	CScannerDlg dlg(this);
	dlg.DoModal();
}
BOOL CMainFrame::CanMDIActive()
{
	







	return (!::IsWindowVisible(m_wndHome.GetSafeHwnd()) || m_bMDIActive);
}





void CMainFrame::OnDoubleLayerPdf()
{
	
	CMultiplDlg batch;
	batch.m_nBatchType = TYPE_BATCH_DOUBLELAYER;
	batch.m_csOp = L"double-layer";
	batch.m_csOpTitle = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_DL_TITLE);
	batch.m_csTitle = batch.m_csOpTitle;
	batch.m_csDestExt = L".pdf";
	batch.DoModal();
}

