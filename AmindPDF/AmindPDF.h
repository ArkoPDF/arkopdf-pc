


#pragma once

#ifndef __AFXWIN_H__
	#error "include 'pch.h' before including this file for PCH"
#endif

#include "resource.h"       


#include "arkopdf/Types.h"

#include "internalSDK/iAmdEdt_App.h"
#include "internalSDK/iAmdEdt_Surface.h"



class CAmdEdt_HandTool;
class CAmdEdt_FontMapper;
class CAmdEdt_MousePointHanlderMgr;


#define MSG_CLOSE_TRANS_RPANE		WM_USER + 101
#define WM_USER_APP_DOC_ACTIVE		WM_USER + 112








#define WM_LOGIN_SUCCEEDED			WM_USER + 114












#define WM_UICONFIG_CHANGED			WM_USER + 115










#define WM_PLUGIN_CHECK_READY		WM_USER + 116




void AmdBroadcastLoginSucceeded();



BOOL AmdConsumeMissedLoginBroadcast();

#define   ACCESS_READ     1   
#define   ACCESS_WRITE   2  


class IAccountService;
class CAmdEdt_LicenseMgr
{
public:
	CAmdEdt_LicenseMgr();
	~CAmdEdt_LicenseMgr();
BOOL IsAlphaTestVerison();
	
	
	
	CString GetAlphaStatus()    { return m_csAlphaStatus; }
	CString GetAlphaReason()    { return m_csAlphaReason; }
	CString GetAlphaLatestVer() { return m_csAlphaLatestVer; }
	CString GetAlphaUpdateUrl() { return m_csAlphaUpdateUrl; }
	void QueryLicenseFromServer();
	
BOOL HasLicense();
BOOL IsTrial();
	int GetLeaveDays();
	int GetLicenseType() { return m_nLicenseType; }
BOOL PromptBuy();
BOOL Login(const CString& csUser, const CString& csPwd, CStringA& csLoginToken);
	void Logout();
BOOL IsLogin() { return m_bLogin; }
BOOL DoGetBackPwd(const CString& csMail);
BOOL DoChangePwd(const CStringA& csToken, const CString& csOldPwd, const CString& csNewPwd);
BOOL DoActivatByKey(const CString& csKey);
BOOL DoQueryKeyLicense(const CString& csKey);



BOOL DoQueryKeyLicense_iMyPhone(const CString& csKey);

BOOL IsKeyMode() {
		return m_bKeyMode;
	}
BOOL NeedLogoutOnOtherDevice(){ return m_bNeedLogout; }
BOOL QueryLicense(CStringA& csLoginToken);
BOOL QueryTrailLicense(CStringA& csLoginToken);
BOOL GetLocalLicenseToken(BOOL& bKey, CStringA& csKey, BOOL& bWeixin, 
		CStringA& csStoreToken, CString& csUser, CString& csPwd, CString& csExpireDate, CString& csRefreshTocken);
BOOL QueryTrailLicens();
	CString GetUser() const { return m_csUser; }
	
	
	CString GetDisplayName() const { return m_csDisplayName; }
	CString GetExpiredDate();
	int GetRemainDays() const  { return m_nLeaveDays; }
BOOL NoUserExist() const { return m_bNoUserExist; }
BOOL m_bErroPwd;
BOOL IsTockenExpired() { return m_bExpireToken; }
	void SaveLicense(const CString& csUser, const CString& csPwd, const CStringA& csLoginToken, const CString& csTockenExpired, const CString& csExpireDate, const CString& csRefreshTocken);
	
	void DeleteLicense();
BOOL VerifyLocalLicense();
	
	
	CStringA GetLoginTocken();


	
BOOL QueryLicenseFromServer2(const CString& csAccount);

BOOL QueryTockenIsExpired2(CStringA& csLoginToken);
BOOL Login_VCode(const CString& csAccount, const CString& csCode);
BOOL Login_Pwd(const CString& csAccount, const CString& csPwd);
	void Logout2();
BOOL QureyLicense2(const CStringA& csToken);
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	BOOL FetchUiConfigBody(CStringA& aBody);

	
	
	
	
	
	
	
	BOOL ResetUiConfig(int nIfRevision, CStringA& aBody, CApiError* pErr = NULL);

	
	
	
	
	
	
	
	BOOL FetchMyPluginsBody(CStringA& aBody);
	
	BOOL FetchPluginCatalogBody(CStringA& aBody);
	BOOL FetchPrivatePluginsBody(CStringA& aBody);
	BOOL FetchTenantPluginsBody(CStringA& aBody);
	BOOL FetchRevocationsBody(CStringA& aBody);

	
	
	
	BOOL FetchHandoffTicket(LPCTSTR pszNext, CStringA& aBody);

	
	
	
	
	
	
	CString MakeClientApiUrl(LPCTSTR pszPath);
	CString MakeClientApiPath(LPCTSTR pszPath);
	CString GetSiteBaseUrl();

	
	
	CString BuildPurchaseUrl(LPCTSTR pszAppLanguage, LPCTSTR pszEmail = NULL);
	int GetErrCode() { return m_errCode; }
	void TransLicenseType(int nSrvType);
BOOL QureyKeyLicense2(const CStringA& csToken);
BOOL RefreshLoginToken();
BOOL CheckLoginOnOther(const CString& csKey);
BOOL IsBindPhone() { return m_bBindPhone; }
	void SetPhoneBind(BOOL bBindPhone) { m_bBindPhone = bBindPhone; }

	
	
	
BOOL RequestCode2(const CString& csAccount);
	
	
	
	
	
BOOL RequestCodeEx(const CString& csAccount, CApiError* pErr);
BOOL Login_VCodeEx(const CString& csAccount, const CString& csCode,
                   CApiError* pErr, BOOL* pbCreatedAccount);
BOOL Login_PwdEx(const CString& csAccount, const CString& csPwd, CApiError* pErr);
	
	
	
	
	
	
	
BOOL PollWechatTicketEx(LPCTSTR pszTicket, LPCTSTR pszPollSecret,
                        CWechatPollInfo& out, CApiError* pErr);
	
	const CApiError& GetLastApiError() const { return m_lastApiError; }
	
BOOL WasCreatedAccount() const { return m_bLastCreatedAccount; }
	
	const CMembershipInfo& GetMembershipInfo() const { return m_membership; }
protected:
	
	
BOOL QueryTockenIsExpired(CStringA& csLoginToken);
	
	
	void SaveActivationKey(const CString& csKey, const CStringA& csExpireDate);
	void SaveActivationKey2(const CString& csKey, const CStringA& csLoginToken, const CStringA& csTockenExpired, const CStringA& csExpireDate, const CStringA& csRefreshTocken);
protected:
BOOL m_bLogin;
BOOL m_bLicense;
BOOL m_bTrail;
BOOL m_bNeedLogin;
BOOL m_bLoginButNoLicense;
BOOL m_bNeedActivateEmail;
BOOL m_bNeedLogout;
BOOL m_bNoUserExist;
	int m_nLeaveDays;
	CString m_csNigName;
	CString m_csDisplayName;
	CString m_csUser;
	CString m_csPhone;
	CString m_csPwd;
	CStringA m_csExpiredDate;
	CStringA m_csTokenExpiredDate;
	CStringA m_csKey;
	CStringA m_csRefreshTocken;
BOOL m_bKeyMode;
BOOL m_bBindPhone;
	int m_nLicenseType;
BOOL m_bExpireToken;
BOOL m_bLoadLocalLicense;
BOOL m_bWeiXinMode;
	CStringA m_csToken;
	int m_errCode;
BOOL m_bRefreshedLoginToken;

	
	
	
	
	
	CString m_csAlphaStatus;
	CString m_csAlphaReason;
	CString m_csAlphaLatestVer;
	CString m_csAlphaUpdateUrl;

	
	
	
	
	
	IAccountService* m_pAccount;   
	IAccountService* Account();   

	
	
	
	
	
	
	BOOL ReadOnlyFetch(EAccountReadOnly what, LPCTSTR pszNext, CStringA& aBody);
	BOOL ReadOnlyFetchLocked(EAccountReadOnly what, LPCTSTR pszNext, CStringA& aBody);
	CRITICAL_SECTION m_csAuth;
	








	unsigned m_uSessionGen;
	CApiError m_lastApiError;
BOOL m_bLastCreatedAccount;
	CMembershipInfo m_membership;

	
	void ApplyMembership(const CMembershipInfo& m);
	
	
BOOL FetchMembership();
};

#define WM_AMD_HISTORY_LOADED   (WM_APP + 0x52)

struct _FileHistoryItem
{
	CString m_csFile;
	int m_iPage;
	float m_fPosX;
	float m_fPosY;
	float m_fScale;
	int m_ShowMode;
	int m_nFacing;
	_FileHistoryItem() {
		m_csFile = L"";
		m_iPage = 0;
		m_fPosY = m_fPosX = 0.f;
		m_fScale = 100.f;
		m_ShowMode = PDF_ZOOMEMODE_NONE;
		m_nFacing = 0;
	}
	_FileHistoryItem(const CString& csFile, int iPage, int nShowMode, int nFacing, float x, float y, float z) {
		m_csFile = csFile;
		m_iPage = iPage;
		m_fPosX = x;
		m_fPosY = y;
		m_fScale = z;
		m_ShowMode = nShowMode;
		m_nFacing = nFacing;
	}
};
class CAmdEdt_HistoryMgr
{
public:
	CAmdEdt_HistoryMgr();
	~CAmdEdt_HistoryMgr();

	void LoadHistory();
	





	void LoadHistoryAsync(CWnd* pNotify);
	
	void AdoptLoadedHistory(CTypedPtrArray<CPtrArray, _FileHistoryItem*>* pItems);
	BOOL IsHistoryLoadDone() const { return m_bLoadDone != 0; }
	void SaveHistory();
	void AddHistory(const _FileHistoryItem& new_tem);
	int CountItems();
	_FileHistoryItem* GetItem(int index);
	void RemoveItem(int index);
	_FileHistoryItem* FindItem(const CString& csFile);
protected:
	CTypedPtrArray<CPtrArray, _FileHistoryItem*> m_lsItems;
	
	volatile LONG m_bLoadDone = 0;
	void Clear();
};

class CAmdEdt_MultiDocTemplate : public CMultiDocTemplate
{
	DECLARE_DYNAMIC(CAmdEdt_MultiDocTemplate)
public:
	CAmdEdt_MultiDocTemplate(UINT nIDResource, CRuntimeClass* pDocClass,
		CRuntimeClass* pFrameClass, CRuntimeClass* pViewClass);

	virtual CDocument* OpenDocumentFile(LPCTSTR lpszPathName, BOOL bMakeVisible = TRUE);
	CDocument* OpenMemPDFDoc(IPDF_Document *pPDFDoc, LPCWSTR lpTitle, int nFlags = 0);
};

typedef HRESULT(__stdcall * DWMSETWINDOWATTRIBUTE)(HWND, DWORD, LPCVOID, DWORD);
enum WINDOW_CORNER_TYPE
{
	DWMWCP_DEFAULT_A = 0,	
	DWMWCP_DONOTROUND_A = 1,	
	DWMWCP_ROUND_A = 2,		
	DWMWCP_ROUNDSMALL_A = 3	
};
class IArkoProvider;
class IAccountService;

struct TransientSurfaceInfo
{
	HWND hwnd;
	iAmdEdt_PageView* owner;
	int flags;
};
class CAmindPDFApp : public CWinAppEx, public iAmdEdt_App
{
public:
	CAmindPDFApp() noexcept;
	virtual CDocument* OpenDocumentFile(LPCTSTR lpszFileName);
	virtual BOOL PreTranslateMessage(MSG* pMsg);

	static BOOL IsAdmin();
	static BOOL RunAsAdmin(LPCTSTR csCmd, BOOL bOnlyCmdCall = FALSE);
	static BOOL RunAsUsual(LPCTSTR szCmd);
	void  DelWin7UserChoiceReg(BOOL bRefreshDesktopIcon);
	void DelUserChoiceReg(BOOL bRefreshDesktopIcon);
	BOOL IsLicenseChecked() { return m_bCheckedLicense; }
	BOOL CheckLoginOnOther(const CString& csKey);
	virtual void SetTranslateMode(int nMode) { m_nTransMode = nMode; }
	virtual int GetTranslateMode() { return m_nTransMode; }
	virtual void SetFloatAIMode(int nMode) { m_nFloatAIMode = nMode; }
	virtual int GetFloatAIMode() { return m_nFloatAIMode; }

	virtual void RegisterPopbarToMainBtn(UINT uID, CWnd* pPopBar);
	virtual int ExportDocx(const char* pszBlocksJson, const wchar_t* pszDstPath);
	virtual int ConvertFile(const wchar_t* pszSrc, const wchar_t* pszTool, const wchar_t* pszDst);
	virtual int AiTranslateJson(const char* pszRequestJson, char* pszResultJson, int cchMax, int* pnError);
	virtual int GetSaveToken(wchar_t* pszToken, int cchMax);
	
	virtual int RequestAiConsent(const char* pszDataSummaryJson, const char* pszPurpose, char* pszToken, int cchMax);
	virtual int AiPluginRunJson(const char* pszRequestJson, const char* pszConsentToken, char* pszResultJson, int cchMax, int* pnError);
	virtual int JsonGetString(const char* pszJson, const char* pszPath, char* pszOut, int cchMax);
	virtual int JsonGetInt(const char* pszJson, const char* pszPath, int nDefault);
	virtual int JsonArrayCount(const char* pszJson, const char* pszPath);
	virtual int JsonArrayObjectString(const char* pszJson, const char* pszPath, int nIndex, const char* pszKey, char* pszOut, int cchMax);
	CString m_csAiConsentToken;
	CString m_csAiConsentPurpose;
	DWORD   m_dwAiConsentExpire = 0;
	
	
	virtual int RequestNetworkConsent(const char* pszHostsJson, const char* pszPurpose, char* pszToken, int cchMax);
	virtual int HttpRequest(const char* pszRequestJson, const char* pszConsentToken, char* pszBodyOut, int cchBody, char* pszMetaOut, int cchMeta, int* pnError);
	CString m_csNetConsentToken;
	CString m_csNetConsentPurpose;
	CString m_csNetConsentHosts;	
	DWORD   m_dwNetConsentExpire = 0;
	
	
	virtual int SubmitPluginFeedback(const char* pszPayloadJson, int* pnError);
BOOL IsWelComeDlgShowed() { return m_bShowedWelcomeDlg; }
	void SetWelComeDlgShowed(BOOL b) { m_bShowedWelcomeDlg = b; }
	void SetAlphaTestLoginShowed(BOOL b){ m_bShowedAlphaTestDlg = b; }
	BOOL IsAlphaTestLoginSHowd() { return m_bShowedAlphaTestDlg; }
	BOOL EnableWindowRoundedCorners(HWND handle, WINDOW_CORNER_TYPE type);
	BOOL SetWindowBorderColor(HWND hwnd, COLORREF clrBorder);
	BOOL IsHighContrast();




	void SetDocPwd(const CString& csPwd) { m_csPwd = csPwd; }
	CString GetDocPwd() { return m_csPwd; }

public:
	virtual BOOL InitInstance();
	virtual BOOL OnIdle(LONG lCount);   
	virtual int ExitInstance();
	virtual BOOL OnDDECommand(LPTSTR lpszCommand);
	void GetCurDPIScale(float& xScale, float& yScale);
	void GetScreenZoomFactor(float& xScreen, float& yScreen);
	DEVMODE * GetDefaultPrinterDevMode();
	CString GetDefaultPrinterName();
	CRecentFileList* GetRecentFileList() { return m_pRecentFileList; }
	CFont* GetDlgFont() { return &m_fontDialog; }
	CString GetAppVersion(BOOL bFullVer = FALSE);
	
	void ApplyTooltipTheme();
	void DoBuyNow();
	void DoBuyNowCN();
BOOL MakeSingleInstance();
BOOL IsAlwaysShowViewBar() { return m_bShowFloatViewBarAlways; }
	void SetAlwaysShowViewBar(BOOL bAlways);

	







	BOOL IsStartupWithFile() const { return m_bStartupWithFile; }
BOOL DoUnCheckMainToolBtn(int nCmdID);

BOOL  m_bHiColorIcons;

	virtual void PreLoadState();
	virtual void LoadCustomState();
	virtual void SaveCustomState();

	void DoStartupEvent();
	afx_msg void OnAppAbout();
	afx_msg BOOL OnOpenRecentFile(UINT nID);
	DECLARE_MESSAGE_MAP()

protected:
	CString m_csPwd;
	float m_xScaleDPI;
	float m_yScaleDPI;
	CFont m_fontDialog;
	void InitUIData();

	HANDLE m_hMutexForSingleApp;
	HANDLE m_hWriteRegiter;
	BOOL m_bRunned;
	BOOL m_bCheckedLicense;
	int m_nTransMode;
	int m_nFloatAIMode;
	BOOL m_bShowFloatViewBarAlways;
	BOOL m_bStartupWithFile;
	BOOL m_bShowedWelcomeDlg;
	BOOL m_bShowedAlphaTestDlg;
	HHOOK m_hMouseHook;

public:
	virtual void InitApp();
	virtual void UnInitApp();
	virtual iAmdEdt_Document* GetCurDoc();
	
	
	virtual int  RegisterNavPanel(const iAmdEdt_PanelDesc* pDesc);
	virtual int  UnregisterNavPanel(const char* pszName);
	
	virtual int  RegisterToolButton(const iAmdEdt_ToolBtnDesc* pDesc);
	virtual int  UnregisterToolButton(const char* pszName);
	virtual int  RegisterToolGroup(const iAmdEdt_ToolGroupDesc* pDesc);
	virtual int  UnregisterToolGroup(const char* pszName);
	virtual int  RegisterMenuItem(const iAmdEdt_MenuItemDesc* pDesc);
	virtual int  UnregisterMenuItem(const char* pszName);
	
	virtual int  RegisterFloatingEntry(const iAmdEdt_FloatEntryDesc* pDesc);
	virtual int  UnregisterFloatingEntry(const char* pszName);
	
	virtual void GetSkinValues(iAmdEdt_SkinValues* pOut);
	
	virtual void GetDlgWidgets(iAmdEdt_DlgWidgets* pOut);
	
	virtual void GetDrawApi(iAmdEdt_Draw* pOut);
	virtual iAmdEdt_Document* OpenMemDoc(IPDF_Document* pPDDoc, const wchar_t* szTitle, int nFlags=0);
	virtual iAmdEdt_Document* CreateBlankDoc(float width, float height, int nPages, const wchar_t* szTitle);
	virtual iAmdEdt_Document* OpenPDF(LPCWSTR lpszFile);
	
	virtual void AddTool(iAmdEdt_Tool* pTool);
	virtual iAmdEdt_Tool* GetCurTool();
	virtual void SetCurTool(iAmdEdt_Tool* pTool, BOOL bPersistant);
	virtual void SetCurTool(const char* pszToolName, BOOL bPersistant);
	virtual iAmdEdt_Tool* GetTool(const char* pszToolName);

	
	virtual void RegisterPPOEvent(iAmdEdt_PPOEvent* pEvent);
	virtual int GetPPOEventCount();
	virtual iAmdEdt_PPOEvent* GetPPOEvent(int iEvent);
	virtual void RemovePPOEvent(iAmdEdt_PPOEvent* pEvent);

	virtual void RegisterPageEvent(iAmdEdt_PageEvent* pEvent);
	virtual int GetPageEventCount();
	virtual iAmdEdt_PageEvent* GetPageEvent(int iEvent);
	virtual void RemovePageEvent(iAmdEdt_PageEvent* pEvent);

	virtual void RegisterDocumentEvent(iAmdEdt_DocumentEvent* pEvent);
	virtual int GetDocumentEventCount();
	virtual iAmdEdt_DocumentEvent* GetDocumentEvent(int iEvent);
	virtual void RemoveDcumentEvent(iAmdEdt_DocumentEvent* pEvent);
	virtual void RemoveDocumentEvent(iAmdEdt_DocumentEvent* pEvent);

	virtual void RegisterAppEvent(iAmdEdt_AppEvent* pEvent);
	virtual int GetAppEventCount();
	virtual iAmdEdt_AppEvent* GetAppEvent(int iEvent);
	virtual void RemoveAppEvent(iAmdEdt_AppEvent* pEvent);

	virtual void RegisterTextFormatEvent(iAmdEdt_FormatEvent* pEvent);
	virtual int GetTextFormatEventCount();
	virtual iAmdEdt_FormatEvent* GetTextFormatEvent(int iEvent);
	virtual void RemoveTextFormatEvent(iAmdEdt_FormatEvent* pEvent);
	
	virtual void AddModule(iAmdEdt_Module* pModule);
	virtual int GetModuleCount();
	virtual iAmdEdt_Module* GetModule(int iModule);
	virtual iAmdEdt_Module* GetModule(const char* pszName);
	
	virtual iAmdEdt_FontMapper* GetFontMapper();

	
	
	virtual BOOL MousePoint_LButtonDown(iAmdEdt_PageView *pPageView, iAmdEdt_HandlerParam* pParam, UINT nFlags, const CPoint& point);
	virtual BOOL MousePoint_LButtonUp(iAmdEdt_PageView *pPageView, iAmdEdt_HandlerParam* pParam, UINT nFlags, const CPoint& point);
	virtual BOOL MousePoint_LButtonDblClk(iAmdEdt_PageView *pPageView, iAmdEdt_HandlerParam* pParam, UINT nFlags, const CPoint& point);
	virtual BOOL MousePoint_MouseMove(iAmdEdt_PageView *pPageView, iAmdEdt_HandlerParam* pParam, UINT nFlags, const CPoint& point);
	virtual BOOL MousePoint_RButtonDown(iAmdEdt_PageView *pPageView, iAmdEdt_HandlerParam* pParam, UINT nFlags, const CPoint& point);
	virtual BOOL MousePoint_RButtonUp(iAmdEdt_PageView *pPageView, iAmdEdt_HandlerParam* pParam, UINT nFlags, const CPoint& point);
	virtual BOOL MousePoint_RButtonDblClk(iAmdEdt_PageView *pPageView, iAmdEdt_HandlerParam* pParam, UINT nFlags, const CPoint& point);
	virtual BOOL MousePoint_MouseWheel(iAmdEdt_PageView *pPageView, iAmdEdt_HandlerParam* pParam, UINT nFlags, short zDelta, const CPoint& point);
	virtual void MousePoint_OnMouseEnter(iAmdEdt_PageView *pPageView, iAmdEdt_HandlerParam* pParam);
	virtual	void MousePoint_OnMouseExit(iAmdEdt_PageView *pPageView, iAmdEdt_HandlerParam* pParam);
	

	
	
	virtual BOOL Annot_OnLButtonDown(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, const CPoint& point);
	virtual BOOL Annot_OnLButtonUp(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, const CPoint& point);
	virtual BOOL Annot_OnLButtonDblClk(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, const CPoint& point);
	virtual BOOL Annot_OnMouseMove(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, const CPoint& point);
	virtual BOOL Annot_OnMouseWheel(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, short zDelta, const CPoint& point);
	virtual BOOL Annot_OnRButtonDown(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, const CPoint& point);
	virtual BOOL Annot_OnRButtonUp(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, const CPoint& point);
	virtual BOOL Annot_OnRButtonDblClk(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, const CPoint& point);

	
	virtual void RegisterMousePointHandler(iAmdEdt_MousePointHandler* pHandler);
	virtual iAmdEdt_MousePointHandler* GetMousePointHandlerByType(const CStringA& csType);
	virtual iAmdEdt_MousePointHandler* GetCurMousePointHandler();

	
	virtual void RegisterPageObjectHandler(iAmdEdt_ObjectHandler* pObjHandler);
	virtual int GetObjHandlerCount();
	virtual iAmdEdt_ObjectHandler* GetObjHandler(int iHandler);
	virtual iAmdEdt_ObjectHandler* GetObjHandler(iAmdEdt_HandlerParam* pCapturedObj);
	virtual iAmdEdt_ObjectHandler* GetObjHandlerByObjType(int objType);

	

	virtual void RegisterAnnotHandler(iAmdEdt_AnnotHandler* pAnnotHandler);
	virtual int GetAnnotHandlerCount();
	virtual iAmdEdt_AnnotHandler* GetAnnotHandler(int iHandler);
	virtual iAmdEdt_AnnotHandler* GetAnnotHandler(iAmdEdt_HandlerParam* pCapturedObj);
	virtual iAmdEdt_AnnotHandler* GetAnnotHandlerByAnnotType(int nAnnotType);
	virtual void RemoveAnnotHandler(iAmdEdt_AnnotHandler* pHandler);
	
	
	virtual void RegisterSelectionHandler(iAmdEdt_SelectionHandler* pSelHandler);
	virtual int GetSelectionHandlerCount();
	virtual iAmdEdt_SelectionHandler* GetSelectionHandler(int i);
	virtual iAmdEdt_SelectionHandler* GetSelectionHandlerByType(const CStringA& csType);

	
	virtual void RegisterSurfaceEvent(iAmdEdt_SurfaceEvent* pEvent);
	virtual void RemoveSurfaceEvent(iAmdEdt_SurfaceEvent* pEvent);
	virtual void RegisterTransientSurface(void* hwnd, iAmdEdt_PageView* pOwner, int nFlags);
	virtual void UnregisterTransientSurface(void* hwnd);
	void NotifySurfaceActiveViewChanged(iAmdEdt_PageView* pView);
	void NotifySurfaceSelectionChanged(iAmdEdt_PageView* pView, const iAmdEdt_SurfaceRect* pRect, int nPageIndex);
	void NotifySurfaceViewChanged(iAmdEdt_PageView* pView);
	void CloseTransientSurfaces(iAmdEdt_PageView* pOwner, BOOL bAll);
	
	void QueryLicense();
	void ActiveByKey(const CString& csKey);
	void DoLogin();
	void Login(const CString& csEmail, const CString& csPwd);
	void Logout();
BOOL IsLogin();
BOOL NeedLogoutOnOtherDevice();
BOOL GetCurLoginUser(CString& csUser);
	CString GetExpiredDate() { return m_pLicenseMgr->GetExpiredDate(); }
	int GetRemainDays() const { return m_pLicenseMgr->GetRemainDays(); }
BOOL NeedBuyNow() { return m_pLicenseMgr->PromptBuy(); }
BOOL GetStoreUserInfo(BOOL& bKey, BOOL& bWeixin, CString& csUser, CString& csPwd, CString& csToken);
	virtual BOOL HasLicense();
	virtual BOOL IsTrial();
	virtual int GetTrialDays();
	int GetLicenseType();
	void RegisterLicenseEvents(iAmdEdt_LicenseEvent* pEvent) { m_arrLicenseEvents.Add(pEvent); }
	void DoLicenseEvent();
	IArkoProvider* GetProvider() { return m_pProvider; }
	CAmdEdt_LicenseMgr* GetLicenseMgr() {
		return m_pLicenseMgr;
	}
	BOOL IsTockenExpired() { return m_pLicenseMgr->IsTockenExpired(); }
	BOOL IsKeyLicenseMode() { return m_pLicenseMgr->IsKeyMode(); }
	BOOL GetLocalLicenseToken(BOOL& bKey, CStringA& csKey, BOOL& bWeixin, CStringA& csStoreToken, CString& csUser, CString& csPwd);
	BOOL DeleteLocalLicense();
	CStringA GetLoginTocken();
	
	virtual void RegisterPlaceSignEvents(iAmdEdt_PlaceSignEvent* pEvent) { m_arrPlaceSignEvents.Add(pEvent); }
	virtual void RemovePlaceSignEvents(iAmdEdt_PlaceSignEvent* pEvent);
	virtual void GetOcrInterface(iAmdEdt_Ocr* out);
	virtual void GetComponentInterface(iAmdEdt_Component* out);
	virtual void DoSelSignChanged(const CString& csSign);
public:
	void LoadBasicTool();
	void LoadPDFModules();

	BOOL CanTryTool(const CString& csTool);
	void AddAnTry(const CString& csTool);

	BOOL CanTryFile(const CString& csFile);
	void AddAnTryFile(const CString& csFile);
public:
	void OnToolChanged(iAmdEdt_Tool* pDeactiveTool, iAmdEdt_Tool* pActiveTool);

	
	
	void OnDocActive(iAmdEdt_Document* pDoc);
	void OnDocDeActive(iAmdEdt_Document* pDoc);
	void OnDocWillOpen(iAmdEdt_Document* pDoc);
	void OnDocDidOpen(iAmdEdt_Document* pDoc);
	void OnDocWillClose(iAmdEdt_Document* pDoc);
	void OnDocDidClose(iAmdEdt_Document* pDoc);
	void OnDocWillSave(iAmdEdt_Document* pDoc);
	void OnDocDidSave(iAmdEdt_Document* pDoc);
	void OnDocWillPrint(iAmdEdt_Document* pDoc);
	void OnDocDidPrint(iAmdEdt_Document* pDoc);

	
	void OnFontChanged(int iFont);
	void OnFontSizeChanged(float font_size);
	void OnAlignChanged(int nAlign);
	void OnItalicChanged(BOOL bItalic);
	void OnBoldChanged(BOOL bBold);
	void OnUnderlineChanged(BOOL bUnderline);
	void OnStrikeoutChanged(BOOL bStrikeout);
	void OnFontClrChanged(unsigned int clr);
	void OnScriptChanged(int nScript);
	void OnCharSpaceChanged(float charSpace);
	void OnWordSpaceChanged(float wordSpace);
	void OnLineSpaceChanged(float lineSpace);
	void OnHScaleChanged(float scale);
	void OnFontDefault(int iFont);
	












	virtual void	OnGotoPage(int iPage);
	virtual void	OnPageContentChanged(iAmdEdt_Document *pDoc, const CUIntArray &arrPages);
	
	virtual void	OnBeforeInsertPages(iAmdEdt_Document *pDoc, int nInsertAt, int nCount);
	virtual void	OnAfterInsertPages(iAmdEdt_Document *pDoc, int nInsertAt, int nCount);
	virtual void	OnBeforeDeletePages(iAmdEdt_Document *pDoc, int nStart, int nCount);
	virtual void	OnAfterDeletePages(iAmdEdt_Document *pDoc, int nStart, int nCount);
	virtual void	OnBeforeReplacePages(iAmdEdt_Document *pDoc, int nStart, const IPDF_Document* pSrcDoc, const CUIntArray &arrSrcPages);
	virtual void	OnAfterReplacePages(iAmdEdt_Document *pDoc, int nStart, const IPDF_Document* pSrcDoc, const CUIntArray &arrSrcPages);
	virtual void	OnBeforeSwapTwoPage(iAmdEdt_Document *pDoc, int iPage1, int iPage2);
	virtual void	OnAfterSwapTwoPage(iAmdEdt_Document *pDoc, int iPage1, int iPage2);
	virtual void	OnBeforeRotatePage(iAmdEdt_Document *pDoc, int iPage, int nRotate);
	virtual void	OnAfterRotatePage(iAmdEdt_Document *pDoc, int iPage, int nRotate);
	virtual void	OnBeforeResizePage(iAmdEdt_Document *pDoc, int iPage, const PDSDK_FloatRect *pMediaBox, const PDSDK_FloatRect *pCropBox);
	virtual void	OnAfterResizePage(iAmdEdt_Document *pDoc, int iPage, const PDSDK_FloatRect *pMediaBox, const PDSDK_FloatRect *pCropBox);
	virtual void	OnBeforeExtractPage(iAmdEdt_Document *pDoc, const CUIntArray &arrSrcPages, IPDF_Document* pDstDoc);
	virtual void	OnAfterExtractPage(iAmdEdt_Document *pDoc, const CUIntArray &arrSrcPages, IPDF_Document* pDstDoc);
	virtual void	OnBeforeModifyPageAttr(iAmdEdt_Document *pDoc, int nStart, int nCount);
	virtual void	OnAfterModifyPageAttr(iAmdEdt_Document *pDoc, int nStart, int nCount);
	virtual void	OnBeforeMovePages(iAmdEdt_Document *pDoc, int nMoveTo, const CUIntArray& pArrToMove);
	virtual void	OnAfterMovePages(iAmdEdt_Document *pDoc, int nMoveTo, const CUIntArray& pArrToMove);
	virtual void	OnAfterPageDictInserted(IPDF_Document *pDestDoc, int nInsertAt, IPDF_Document *pSrcDoc, const CUIntArray &arrSrcPages, BOOL bEntireDoc = FALSE);

	virtual void SetAnnotCurrentColor(int nAnnotType, unsigned int color);
	virtual unsigned int GetAnnotCurrentColor(int nAnnotType);
	virtual void OnAppMinimized(iAmdEdt_PageView* pPageView);
	virtual void RegisterMainToolGroupEvent(iAmdEdt_MainToolGroupEvent* pEvent);
	virtual void RemoveMainToolGroupEvent(iAmdEdt_MainToolGroupEvent* pEvent);
	virtual void OnSelectMainToolGroup(UINT iGroup);
public:
	CAmdEdt_HistoryMgr* GetHistoryMgr() { return &m_HistroyMgr; }
protected:
	CTypedPtrArray<CPtrArray, iAmdEdt_Tool*> m_arrTools;
	CTypedPtrArray<CPtrArray, iAmdEdt_Module*> m_arrModules;

	CTypedPtrArray<CPtrArray, iAmdEdt_PPOEvent*> m_arrPPOEvents;
	CTypedPtrArray<CPtrArray, iAmdEdt_MousePointHandler*> m_arrMoutsePointHandlers;
	CTypedPtrArray<CPtrArray, iAmdEdt_PageEvent*> m_arrPageEvents;
	CTypedPtrArray<CPtrArray, iAmdEdt_DocumentEvent*> m_arrDocumentEvents;
	CTypedPtrArray<CPtrArray, iAmdEdt_AppEvent*> m_arrAppEvents; 
	CTypedPtrArray<CPtrArray, iAmdEdt_FormatEvent*> m_arrTextFormatEvents;
	CTypedPtrArray<CPtrArray, iAmdEdt_ObjectHandler*> m_arrObjectHandlers;
	CTypedPtrArray<CPtrArray, iAmdEdt_AnnotHandler*> m_arrAnnotHandlers;
	CTypedPtrArray<CPtrArray, iAmdEdt_SelectionHandler*> m_arrSelectionHandlers;
	CTypedPtrArray<CPtrArray, iAmdEdt_SurfaceEvent*> m_arrSurfaceEvents;
	CArray<TransientSurfaceInfo, TransientSurfaceInfo&> m_arrTransientSurfaces;

	CTypedPtrArray<CPtrArray, iAmdEdt_PlaceSignEvent*> m_arrPlaceSignEvents;
	CTypedPtrArray < CPtrArray, iAmdEdt_LicenseEvent*> m_arrLicenseEvents;
	CTypedPtrArray<CPtrArray, iAmdEdt_MainToolGroupEvent*> m_arrMainToolGroupEvents;
	iAmdEdt_Tool* m_pCurTool;
	CAmdEdt_HandTool* m_pHandTool;
	CAmdEdt_MousePointHanlderMgr* m_pMousePointHandlerMgr;
	CAmdEdt_FontMapper* m_pFontMapper;


	CAmdEdt_LicenseMgr* m_pLicenseMgr;
	IArkoProvider* m_pProvider;   
	CWinThread* m_pQueryLicenseThread;
	CWinThread* m_pStartupEventThread;
	unsigned int m_lsAnnotCurColors[ANNOT_TYPE_APK];

	CAmdEdt_HistoryMgr m_HistroyMgr;
private:
BOOL DwmSetWindowAttribute(HWND hwnd, DWORD dwAttribute, LPCVOID pvAttribute, DWORD cbAttribute);
private:
	DWMSETWINDOWATTRIBUTE m_pfDwmSetWindowAttribute;
BOOL bIsWindows11;
	HINSTANCE m_hinstDwmapiDLL;
	
};

extern CAmindPDFApp theApp;
