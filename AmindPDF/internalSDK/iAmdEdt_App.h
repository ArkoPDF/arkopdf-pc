#pragma once

struct iAmdEdt_Ocr;
struct iAmdEdt_Component;
class iAmdEdt_App;
class iAmdEdt_Module;
struct iAmdEdt_PanelDesc;
struct iAmdEdt_ToolBtnDesc;    
struct iAmdEdt_ToolGroupDesc;  
struct iAmdEdt_MenuItemDesc;   
struct iAmdEdt_FloatEntryDesc; 
class iAmdEdt_Tool;
class iAmdEdt_PPOEvent;
class iAmdEdt_MousePointEvent;
class iAmdEdt_DocumentEvent;
class iAmdEdt_PageEvent;
class iAmdEdt_AppEvent;
class iAmdEdt_FormatEvent;
class iAmdEdt_Document;
class iAmdEdt_PageView;
class iAmdEdt_FontMapper;

class iAmdEdt_HandlerParam;
class iAmdEdt_MousePointHandler;
class iAmdEdt_SelectionHandler;
class iAmdEdt_AnnotHandler;
class iAmdEdt_ObjectHandler;

class iAmdEdt_PlaceSignEvent;
class iAmdEdt_MainToolGroupEvent;
class iAmdEdt_SurfaceEvent;
struct iAmdEdt_SkinValues;   
struct iAmdEdt_DlgWidgets;  
struct iAmdEdt_Draw;        

typedef iAmdEdt_Module* (*AmdEdt_CreateModuleProc)   (iAmdEdt_App* pApp);

#define TRANS_MODE_NONE	0
#define TRANS_MODE_RIGHTPANEL	0x0001
#define TRANS_MODE_FLOATTINGPANEL	0x0002


#define OPEN_MEMDOC_FLAG_NONE			0
#define OPEN_MEMDOC_FLAG_TRANSDOC_ONLY		1 
#define OPEN_MEMDOC_FLAG_TRANSDOC_CROSS	2 

class iAmdEdt_HandlerParam
{
public:
	virtual void Release() = 0;
	virtual CStringA GetType() = 0;
	virtual void* GetPrivate() = 0;
	virtual int GetSubType() = 0;
	virtual CStringA GetSelectionType() = 0;
	virtual iAmdEdt_HandlerParam* Clone() = 0;
	virtual iAmdEdt_PageView* GetPageView() = 0;
};


class iAmdEdt_App
{
public:
	virtual void InitApp() = 0;
	virtual void UnInitApp() = 0;
	virtual iAmdEdt_Document* GetCurDoc() = 0;
	virtual iAmdEdt_Document* OpenMemDoc(IPDF_Document* pdfDoc, const wchar_t* title, int flags=0) = 0;
	virtual iAmdEdt_Document* CreateBlankDoc(float width, float height, int pageCount, const wchar_t* title) = 0;
	virtual iAmdEdt_Document* OpenPDF(LPCWSTR filePath) = 0;
	
	virtual void AddTool(iAmdEdt_Tool* tool) = 0;
	virtual iAmdEdt_Tool* GetCurTool() = 0;
	virtual void SetCurTool(iAmdEdt_Tool* tool, BOOL persistent) = 0;
	virtual void SetCurTool(const char* toolName, BOOL persistent) = 0;
	virtual iAmdEdt_Tool* GetTool(const char* toolName) = 0;
	
	
	virtual void RegisterPPOEvent(iAmdEdt_PPOEvent* event) = 0;
	virtual int GetPPOEventCount() = 0;
	virtual iAmdEdt_PPOEvent* GetPPOEvent(int eventIndex) = 0;
	
	




	
	virtual void RegisterPageEvent(iAmdEdt_PageEvent* event) = 0;
	virtual int GetPageEventCount() = 0;
	virtual iAmdEdt_PageEvent* GetPageEvent(int eventIndex) = 0;
	
	virtual void RegisterDocumentEvent(iAmdEdt_DocumentEvent* event) = 0;
	virtual int GetDocumentEventCount() = 0;
	virtual iAmdEdt_DocumentEvent* GetDocumentEvent(int eventIndex) = 0;
	
	virtual void RegisterAppEvent(iAmdEdt_AppEvent* event) = 0;
	virtual int GetAppEventCount() = 0;
	virtual iAmdEdt_AppEvent* GetAppEvent(int eventIndex) = 0;
	
	virtual void RegisterTextFormatEvent(iAmdEdt_FormatEvent* event) = 0;
	virtual int GetTextFormatEventCount() = 0;
	virtual iAmdEdt_FormatEvent* GetTextFormatEvent(int eventIndex) = 0;

	
	virtual void AddModule(iAmdEdt_Module* module) = 0;
	virtual int GetModuleCount() = 0;
	virtual iAmdEdt_Module* GetModule(int moduleIndex) = 0;
	virtual iAmdEdt_Module* GetModule(const char* name) = 0;

	
	
	
	
	virtual int  RegisterNavPanel(const iAmdEdt_PanelDesc* desc) = 0;
	
	
	virtual int  UnregisterNavPanel(const char* name) = 0;

	
	
	
	
	virtual int  RegisterToolButton(const iAmdEdt_ToolBtnDesc* desc) = 0;
	virtual int  UnregisterToolButton(const char* name) = 0;
	
	
	virtual int  RegisterToolGroup(const iAmdEdt_ToolGroupDesc* desc) = 0;
	virtual int  UnregisterToolGroup(const char* name) = 0;
	virtual int  RegisterMenuItem(const iAmdEdt_MenuItemDesc* desc) = 0;
	virtual int  UnregisterMenuItem(const char* name) = 0;

	
	virtual iAmdEdt_FontMapper* GetFontMapper() = 0;


	
	
	virtual BOOL MousePoint_LButtonDown(iAmdEdt_PageView *pageView, iAmdEdt_HandlerParam* param, UINT flags, const CPoint& point) = 0;
	virtual BOOL MousePoint_LButtonUp(iAmdEdt_PageView *pageView, iAmdEdt_HandlerParam* param, UINT flags, const CPoint& point) = 0;
	virtual BOOL MousePoint_LButtonDblClk(iAmdEdt_PageView *pageView, iAmdEdt_HandlerParam* param, UINT flags, const CPoint& point) = 0;
	virtual BOOL MousePoint_MouseMove(iAmdEdt_PageView *pageView, iAmdEdt_HandlerParam* param, UINT flags, const CPoint& point) = 0;
	virtual BOOL MousePoint_RButtonDown(iAmdEdt_PageView *pageView, iAmdEdt_HandlerParam* param, UINT flags, const CPoint& point) = 0;
	virtual BOOL MousePoint_RButtonUp(iAmdEdt_PageView *pageView, iAmdEdt_HandlerParam* param, UINT flags, const CPoint& point) = 0;
	virtual BOOL MousePoint_RButtonDblClk(iAmdEdt_PageView *pageView, iAmdEdt_HandlerParam* param, UINT flags, const CPoint& point) = 0;
	virtual BOOL MousePoint_MouseWheel(iAmdEdt_PageView *pageView, iAmdEdt_HandlerParam* param, UINT flags, short zDelta, const CPoint& point) = 0;
	virtual void MousePoint_OnMouseEnter(iAmdEdt_PageView *pageView, iAmdEdt_HandlerParam* param) = 0;
	virtual	void MousePoint_OnMouseExit(iAmdEdt_PageView *pageView, iAmdEdt_HandlerParam* param) = 0;
	

	
	
	virtual BOOL Annot_OnLButtonDown(iAmdEdt_PageView* pageView, IPDF_Annot* annot, UINT flags, const CPoint& point) = 0;
	virtual BOOL Annot_OnLButtonUp(iAmdEdt_PageView* pageView, IPDF_Annot* annot, UINT flags, const CPoint& point) = 0;
	virtual BOOL Annot_OnLButtonDblClk(iAmdEdt_PageView* pageView, IPDF_Annot* annot, UINT flags, const CPoint& point) = 0;
	virtual BOOL Annot_OnMouseMove(iAmdEdt_PageView* pageView, IPDF_Annot* annot, UINT flags, const CPoint& point) = 0;
	virtual BOOL Annot_OnMouseWheel(iAmdEdt_PageView* pageView, IPDF_Annot* annot, UINT flags, short zDelta, const CPoint& point) = 0;
	virtual BOOL Annot_OnRButtonDown(iAmdEdt_PageView* pageView, IPDF_Annot* annot, UINT flags, const CPoint& point) = 0;
	virtual BOOL Annot_OnRButtonUp(iAmdEdt_PageView* pageView, IPDF_Annot* annot, UINT flags, const CPoint& point) = 0;
	virtual BOOL Annot_OnRButtonDblClk(iAmdEdt_PageView* pageView, IPDF_Annot* annot, UINT flags, const CPoint& point) = 0;

	
	virtual void RegisterMousePointHandler(iAmdEdt_MousePointHandler* handler) = 0;
	virtual iAmdEdt_MousePointHandler* GetMousePointHandlerByType(const CStringA& type) = 0;
	virtual iAmdEdt_MousePointHandler* GetCurMousePointHandler() = 0;

	
	virtual void RegisterPageObjectHandler(iAmdEdt_ObjectHandler* objHandler) = 0;
	virtual int GetObjHandlerCount() = 0;
	virtual iAmdEdt_ObjectHandler* GetObjHandler(int handlerIndex) = 0;
	virtual iAmdEdt_ObjectHandler* GetObjHandler(iAmdEdt_HandlerParam* capturedObj) = 0;
	virtual iAmdEdt_ObjectHandler* GetObjHandlerByObjType(int objType) = 0;
	
	virtual void RegisterAnnotHandler(iAmdEdt_AnnotHandler* annotHandler) = 0;
	virtual int GetAnnotHandlerCount() = 0;
	virtual iAmdEdt_AnnotHandler* GetAnnotHandler(int handlerIndex) = 0;
	virtual iAmdEdt_AnnotHandler* GetAnnotHandler(iAmdEdt_HandlerParam* capturedObj) = 0;
	virtual iAmdEdt_AnnotHandler* GetAnnotHandlerByAnnotType(int annotType) = 0;
	
	
	virtual void RegisterSelectionHandler(iAmdEdt_SelectionHandler* selHandler) = 0;
	virtual int GetSelectionHandlerCount() = 0;
	virtual iAmdEdt_SelectionHandler* GetSelectionHandler(int index) = 0;
	virtual iAmdEdt_SelectionHandler* GetSelectionHandlerByType(const CStringA& type) = 0;

	
	virtual BOOL HasLicense() = 0;
	virtual BOOL IsTrial() = 0;
	virtual int GetTrialDays() = 0;

	
	virtual void RegisterPlaceSignEvents(iAmdEdt_PlaceSignEvent* event) = 0;
	virtual void DoSelSignChanged(const CString& sign) = 0;

	
	virtual void SetAnnotCurrentColor(int annotType, unsigned int color) = 0;
	virtual unsigned int GetAnnotCurrentColor(int annotType) = 0;

	virtual void SetTranslateMode(int mode) = 0;
	virtual int GetTranslateMode() = 0;

	virtual void RegisterPopbarToMainBtn(UINT id, CWnd* popBar) = 0;
	virtual void OnAppMinimized(iAmdEdt_PageView* pageView) = 0;

	virtual void RegisterMainToolGroupEvent(iAmdEdt_MainToolGroupEvent* event) = 0;
	virtual void RemoveMainToolGroupEvent(iAmdEdt_MainToolGroupEvent* event) = 0;
	virtual void OnSelectMainToolGroup(UINT group) = 0;

	
	
	
	
	virtual void GetSkinValues(iAmdEdt_SkinValues* out) = 0;

	
	
	virtual void GetDlgWidgets(iAmdEdt_DlgWidgets* out) = 0;

	
	
	
	virtual void GetDrawApi(iAmdEdt_Draw* out) = 0;

	
	virtual void RemovePPOEvent(iAmdEdt_PPOEvent* event) = 0;
	virtual void RemovePageEvent(iAmdEdt_PageEvent* event) = 0;
	virtual void RemoveDocumentEvent(iAmdEdt_DocumentEvent* event) = 0;
	virtual void RemoveAppEvent(iAmdEdt_AppEvent* event) = 0;
	virtual void RemoveTextFormatEvent(iAmdEdt_FormatEvent* event) = 0;
	virtual void RemoveAnnotHandler(iAmdEdt_AnnotHandler* handler) = 0;
	virtual void RemovePlaceSignEvents(iAmdEdt_PlaceSignEvent* event) = 0;
	
	virtual void GetOcrInterface(iAmdEdt_Ocr* out) = 0;
	
	virtual void GetComponentInterface(iAmdEdt_Component* out) = 0;
	
	
	virtual int  RegisterFloatingEntry(const iAmdEdt_FloatEntryDesc* desc) = 0;
	virtual int  UnregisterFloatingEntry(const char* name) = 0;

	
	virtual int  ExportDocx(const char* pszBlocksJson, const wchar_t* pszDstPath) { (void)pszBlocksJson; (void)pszDstPath; return 0; }

	
	virtual int  ConvertFile(const wchar_t* pszSrc, const wchar_t* pszTool, const wchar_t* pszDst) { (void)pszSrc; (void)pszTool; (void)pszDst; return 0; }

	
	virtual int  AiTranslateJson(const char* pszRequestJson, char* pszResultJson, int cchMax, int* pnError) { (void)pszRequestJson; (void)pszResultJson; (void)cchMax; if (pnError) *pnError = -1; return 0; }

	
	
	virtual int  RequestAiConsent(const char* pszDataSummaryJson, const char* pszPurpose, char* pszToken, int cchMax) { (void)pszDataSummaryJson; (void)pszPurpose; (void)pszToken; (void)cchMax; return 0; }
	virtual int  AiPluginRunJson(const char* pszRequestJson, const char* pszConsentToken, char* pszResultJson, int cchMax, int* pnError) { (void)pszRequestJson; (void)pszConsentToken; (void)pszResultJson; (void)cchMax; if (pnError) *pnError = -1; return 0; }

	
	
	virtual int  JsonGetString(const char* pszJson, const char* pszPath, char* pszOut, int cchMax) { (void)pszJson; (void)pszPath; (void)pszOut; (void)cchMax; return 0; }
	virtual int  JsonGetInt(const char* pszJson, const char* pszPath, int nDefault) { (void)pszJson; (void)pszPath; return nDefault; }
	virtual int  JsonArrayCount(const char* pszJson, const char* pszPath) { (void)pszJson; (void)pszPath; return 0; }
	virtual int  JsonArrayObjectString(const char* pszJson, const char* pszPath, int nIndex, const char* pszKey, char* pszOut, int cchMax) { (void)pszJson; (void)pszPath; (void)nIndex; (void)pszKey; (void)pszOut; (void)cchMax; return 0; }

	
	virtual int  GetSaveToken(wchar_t* pszToken, int cchMax) { (void)pszToken; (void)cchMax; return 0; }

	
	
	
	virtual void RegisterSurfaceEvent(iAmdEdt_SurfaceEvent* event) = 0;
	virtual void RemoveSurfaceEvent(iAmdEdt_SurfaceEvent* event) = 0;
	
	
	virtual void RegisterTransientSurface(void* hwnd, iAmdEdt_PageView* owner, int flags) = 0;
	virtual void UnregisterTransientSurface(void* hwnd) = 0;
	
























	virtual int  RequestNetworkConsent(const char* pszHostsJson, const char* pszPurpose, char* pszToken, int cchMax) { (void)pszHostsJson; (void)pszPurpose; (void)pszToken; (void)cchMax; return 0; }
	virtual int  HttpRequest(const char* pszRequestJson, const char* pszConsentToken, char* pszBodyOut, int cchBody, char* pszMetaOut, int cchMeta, int* pnError) { (void)pszRequestJson; (void)pszConsentToken; (void)pszBodyOut; (void)cchBody; (void)pszMetaOut; (void)cchMeta; if (pnError) *pnError = -1; return 0; }
	
	
	
	
	virtual int  SubmitPluginFeedback(const char* pszPayloadJson, int* pnError) { (void)pszPayloadJson; if (pnError) *pnError = -1; return 0; }
};