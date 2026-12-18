#include "pch.h"
#include "module_annots.h"
#include "../internalSDK/iAmdEdt_Names.h"
#include "../internalSDK/iAmdEdt_App.h"
#include "../PDSDK/include/ipdf_page.h"

#include "../Amd_Register.h"
#include "../sign_digital/sign_tool.h"
#include "../sign_digital/sign_annot_handler.h"
#include "tool_eraser.h"
#include "tool_comments.h"
#include "handler_comments.h"
#include "tool_ink.h"
#include "handler_ink.h"
#include "tool_sticknote.h"
#include "handler_sticknote.h"
#include "tool_link.h"
#include "handler_link.h"
#include "tool_line.h"
#include "handler_line.h"
#include "tool_ellipse.h"
#include "handler_ellipse.h"
#include "tool_rectangle.h"
#include "handler_rectangle.h"
#include "../redact/redact_tool.h"
#include "tool_polygon.h"
#include "handler_polygon.h"
#include "tool_polyline.h"
#include "tool_freetext.h"
#include "tool_stamp.h"
#include "tool_media.h"
#include "handler_media.h"
#include "handler_polyline.h"
#include "../PDSDK/include/ipdf_annots.h"
#include "../internalSDK/iAmdEdt_PageView.h"
#include "annot_undo.h"
#include "../floatwnd/freetext_panes.h"

#include "../resource.h"
#include "../Amd_Language.h"





static CMeasurePropPane* s_pMeasurePane[3] = { NULL, NULL, NULL };

static void _EnsureMeasurePane(int nType)
{
	if (nType < 1 || nType > 3) {
		return;
	}
	if (s_pMeasurePane[nType - 1]) {
		s_pMeasurePane[nType - 1]->SetMeasureType(nType);
		return;
	}
	CWnd* pOwner = AfxGetMainWnd();
	if (NULL == pOwner) {
		return;
	}
	CMeasurePropPane* pPane = new CMeasurePropPane(pOwner);
	if (!pPane->Create(IDD_ANNOT_CONTEXT_PANE, pOwner)) {
		delete pPane;
		return;
	}
	pPane->SetMeasureType(nType);
	s_pMeasurePane[nType - 1] = pPane;
}

#define MEASURE_TOOL_BODY(nType, nIdx, baseCls) \
	virtual UINT GetGroupBtnID() { return ID_MBTN_ANNOT_MEASURE_GRP; } \
	virtual void OnActivate(int bPersistent) \
	{ \
		baseCls::OnActivate(bPersistent); \
		 \
		m_bPersistant = FALSE; \
		_EnsureMeasurePane(nType); \
		if (s_pMeasurePane[nIdx] && m_pApp) { \
			m_pApp->RegisterPopbarToMainBtn(ID_MBTN_ANNOT_MEASURE_GRP, s_pMeasurePane[nIdx]); \
		} \
	} \
	virtual void OnDeactivate(iAmdEdt_Tool* pWillActiveTool) \
	{ \
		if (s_pMeasurePane[nIdx]) s_pMeasurePane[nIdx]->HideNow(); \
		baseCls::OnDeactivate(pWillActiveTool); \
	}

class CAmdEdt_DistanceAnnotTool : public CAmdEdt_LineAnnotTool
{
public:
	CAmdEdt_DistanceAnnotTool() { m_nMeasureType = 1; }
	virtual const char* GetName() { return TNAME_DISTANCE; }
	virtual UINT GetToolBtnID() { return ID_MBTN_ANNOT_DISTANCE; }
	MEASURE_TOOL_BODY(1, 0, CAmdEdt_LineAnnotTool)
};

class CAmdEdt_PerimeterAnnotTool : public CAmdEdt_PolylineAnnotTool
{
public:
	CAmdEdt_PerimeterAnnotTool() { m_nMeasureType = 2; }
	virtual const char* GetName() { return TNAME_PERIMETER; }
	virtual UINT GetToolBtnID() { return ID_MBTN_ANNOT_PERIMETER; }
	MEASURE_TOOL_BODY(2, 1, CAmdEdt_PolylineAnnotTool)
};

class CAmdEdt_AreaAnnotTool : public CAmdEdt_PolygonAnnotTool
{
public:
	CAmdEdt_AreaAnnotTool() { m_nMeasureType = 3; }
	virtual const char* GetName() { return TNAME_AREA; }
	virtual UINT GetToolBtnID() { return ID_MBTN_ANNOT_AREA; }
	MEASURE_TOOL_BODY(3, 2, CAmdEdt_PolygonAnnotTool)
};

LPCSTR g_AnnotHanderParamTyps[] = {
	"Annot_Note","Annot_Link","Annot_FreeText","Annot_Line", "Annot_Rect",
	"Annot_Oval","Annot_Polygon","Annot_PolyLine","Annot_Ink","Annot_Comment",
	"Annot_Comment","Annot_Comment","Annot_Comment","Annot_Comment","Annot_Stamp",
	"Annot_Popup", "Annot_FileAttachment", "Annot_Sound", "Annot_Movie","Annot_Widget",
	"Annot_Screen", "Annot_PrintMark", "Annot_TrapNet","Annot_WaterMark","Annot_3D",
	"Annot_Replace","Annot_HilightArea", "Annot_TextBox", "Annot_APK"
};
CStringA GetAnnotHanlderParamTypes(int nAnnotType) {
	return g_AnnotHanderParamTyps[nAnnotType];
}

CAmdEdt_AnnotSettingMgr* CAmdEdt_AnnotsModule::m_pSettingMgr = NULL;

CAmdEdt_AnnotSettingMgr* CAmdEdt_AnnotsModule::GetSettingMgr()
{
	if (NULL == m_pSettingMgr) {
		CAmdEdt_AnnotsModule::m_pSettingMgr = new CAmdEdt_AnnotSettingMgr();
	}
	return CAmdEdt_AnnotsModule::m_pSettingMgr;
}

CStringA Annot_GenerateDateString() {
	SYSTEMTIME dt;
	GetLocalTime(&dt);
	CStringA csDate1;
	csDate1.Format("D:%04d%02d%02d%02d%02d%02d", dt.wYear, dt.wMonth, dt.wDay, dt.wHour, dt.wMinute, dt.wSecond);

	_tzset();
	char tzHour = _timezone / 3600 * -1;
	BYTE tzMinute = tzMinute = (abs(_timezone) % 3600) / 60;
	if (tzHour < 0)
		csDate1 += CStringA("-");
	else
		csDate1 += CStringA("+");
	CStringA csDate2;
	csDate2.Format("%02d'%02d'", abs(tzHour), tzMinute);
	CStringA cs = csDate1 + csDate2;
	return cs;
}
static CString _FormatToCommonDataString(int nYear, int nMonth, int nDay, int nHour, int nMin, int nSec) {
	CString str;
	str.Format(L"%04d-%02d-%02d %02d:%02d:%02d", nYear, nMonth, nDay, nHour, nMin, nSec);
	return str;
}
CString Annot_PDFDateStringToNormalString(const CStringA& pdf_date) {
	int nYear = 0;
	int nMonth = 0;
	int nDay = 0;
	int nHour = 0;
	int nMin = 0;
	int nSec = 0;
	int tzHour = 0;
	int tzMin = 0;
	int strLength = pdf_date.GetLength();
	if (strLength > 0)
	{
		int i = 0;
		int j, k;
		char ch;
		while (i < strLength)
		{
			ch = pdf_date[i];
			if (ch >= '0' && ch <= '9') break;
			i++;
		}
		if (i >= strLength) {
			return _FormatToCommonDataString(nYear, nMonth, nDay, nHour, nMin, nSec);
		}

		j = 0;
		k = 0;
		while (i < strLength && j < 4)
		{
			ch = pdf_date[i];
			k = k * 10 + ch - '0';
			j++;
			if (ch < '0' || ch > '9') break;
			i++;
		}
		nYear = (unsigned short)k;
		if (i >= strLength || j < 4) {
			return _FormatToCommonDataString(nYear, nMonth, nDay, nHour, nMin, nSec);
		}

		j = 0;
		k = 0;
		while (i < strLength && j < 2)
		{
			ch = pdf_date[i];

			if (ch < '0' || ch > '9')
			{
				i++;
				continue;
			} 

			k = k * 10 + ch - '0';
			j++;
			
			i++;
		}
		nMonth = (unsigned short)k;
		if (i >= strLength || j < 2) {
			return _FormatToCommonDataString(nYear, nMonth, nDay, nHour, nMin, nSec);
		}

		j = 0;
		k = 0;
		while (i < strLength && j < 2)
		{
			ch = pdf_date[i];
			if (ch < '0' || ch > '9'){
				i++;
				continue;
			}
			k = k * 10 + ch - '0';
			j++;
			i++;
		}
		nDay = (unsigned)k;
		if (i >= strLength || j < 2) {
			return _FormatToCommonDataString(nYear, nMonth, nDay, nHour, nMin, nSec);
		}

		j = 0;
		k = 0;
		while (i < strLength && j < 2)
		{
			ch = pdf_date[i];
			if (ch < '0' || ch > '9'){
				i++;
				continue;
			}
			k = k * 10 + ch - '0';
			j++;
			i++;
		}
		nHour = (unsigned short)k;
		if (i >= strLength || j < 2) {
			return _FormatToCommonDataString(nYear, nMonth, nDay, nHour, nMin, nSec);
		}

		j = 0;
		k = 0;
		while (i < strLength && j < 2)
		{
			ch = pdf_date[i];
			if (ch < '0' || ch > '9'){
				i++;
				continue;
			} 
			k = k * 10 + ch - '0';
			j++;
			i++;
		}
		nMin = (unsigned short)k;
		if (i >= strLength || j < 2) {
			return _FormatToCommonDataString(nYear, nMonth, nDay, nHour, nMin, nSec);
		}

		j = 0;
		k = 0;
		while (i < strLength && j < 2)
		{
			ch = pdf_date[i];
			if (ch < '0' || ch > '9'){
				i++;
				continue;
			} 
			k = k * 10 + ch - '0';
			j++;
			i++;
		}
		nSec = (unsigned short)k;
		if (i >= strLength || j < 2) {
			return _FormatToCommonDataString(nYear, nMonth, nDay, nHour, nMin, nSec);
		}

		ch = pdf_date[i++];
		if (ch != '-' && ch != '+') {
			return _FormatToCommonDataString(nYear, nMonth, nDay, nHour, nMin, nSec);
		}
		if (ch == '-')
			tzHour = -1;
		else
			tzHour = 1;
		j = 0;
		k = 0;
		while (i < strLength && j < 2)
		{
			ch = pdf_date[i];
			k = k * 10 + ch - '0';
			j++;
			if (ch < '0' || ch > '9') break;
			i++;
		}
		tzHour *= (char)k;
		if (i >= strLength || j < 2) {
			return _FormatToCommonDataString(nYear, nMonth, nDay, nHour, nMin, nSec);
		}

		ch = pdf_date[i++];
		if (ch != '\'') {
			return _FormatToCommonDataString(nYear, nMonth, nDay, nHour, nMin, nSec);
		}
		j = 0;
		k = 0;
		while (i < strLength && j < 2)
		{
			ch = pdf_date[i];
			k = k * 10 + ch - '0';
			j++;
			if (ch < '0' || ch > '9') break;
			i++;
		}
		tzMin = (unsigned short)k;
		if (i >= strLength || j < 2) {
			return _FormatToCommonDataString(nYear, nMonth, nDay, nHour, nMin, nSec);
		}
	}
	return _FormatToCommonDataString(nYear, nMonth, nDay, nHour, nMin, nSec);
}
CStringA Annot_GenerateName() {
	UUID uID;
	RPC_STATUS rs = UuidCreate(&uID);
	if (rs == RPC_S_OK)
	{
		unsigned char * pStr = NULL;
		rs = UuidToStringA(&uID, (unsigned char **)&pStr);
		if (rs == RPC_S_OK)
		{
			CStringA cs = (LPCSTR)pStr;
			RpcStringFreeA((unsigned char **)&pStr);
			return cs;
		}
	}

	return "";
}

IPDF_Annot* Annot_CreatPopup(IPDF_Annot* pAnnot, iAmdEdt_PageView* pPageView)
{
	CRect rcAnnot;
	PDSDK_FloatRect rcCreateing = pAnnot->GetRect();
	pPageView->PDFToView(rcCreateing, rcAnnot);
	CRect rcPage;
	pPageView->GetVisibleRect(rcPage);
	CRect rcPopup = rcAnnot;
	rcPopup.top = rcAnnot.bottom + 32;
	rcPopup.right = rcPage.right - 20;
	rcPopup.left = rcPage.right - ANNOT_POPUPWIDTH;
	rcPopup.bottom = rcPopup.top + ANNOT_POPUPHEIGHT;
	PDSDK_FloatRect rcPDFPopup(0, 0, 0, 0);
	
	pPageView->ViewToPDF(rcPopup, rcPDFPopup);
	rcPDFPopup.Normalize();

	IPDF_AnnotList* pList = pPageView->GetPDPage()->LoadAnnotList();
	IPDF_Annot* pPopup = pList->AddAnnot(ANNOT_TYPE_POPUP);
	pPopup->SetRect(&rcPDFPopup);
	pPopup->SetFlags(ANNOT_FLAG_PRINT | ANNOT_FLAG_NOZOOM | ANNOT_FLAG_NOROTATE);
	CStringA csPopupName = Annot_GenerateName();
	pPopup->SetAnnotName(csPopupName);
	pAnnot->GetDate(0);
	pPopup->SetDate(pAnnot->GetDate(0), 0);
	pPopup->SetDate(pAnnot->GetDate(1), 1);
	pPopup->SetAuthor(pAnnot->GetAuthor());
	pPopup->SetParent(pAnnot);
	pAnnot->SetPopup(pPopup);
	return pPopup;
}
iAmdEdt_Module* AmdEdt_CreateAnnotsModule(HMODULE hModule, iAmdEdt_App* pApp) {
	CAmdEdt_AnnotsModule* pAnnotsModule = new CAmdEdt_AnnotsModule();
	pAnnotsModule->Init(pApp);
	return pAnnotsModule;
}

CAmdEdt_AnnotsModule::CAmdEdt_AnnotsModule() {
	m_pInkTool = NULL;
	m_pInkHandler = NULL;
	m_pApp = NULL;
	m_pAnnotMousePTHandler = NULL;
	m_pEraserTool = NULL;
	m_pNoteTool = NULL;
	m_pNoteHandler = NULL;

	m_pLineTool = NULL;
	m_pRectLinkHandler = NULL;
	m_pRectLinkTool = NULL;
	m_pLineHandler = NULL;
	m_pEllipseTool = NULL;
	m_pElllipseHandler = NULL;
	m_pRectTool = NULL;
	m_pRectHandler = NULL;
	m_pRedactTool = NULL;
	m_pSignatureTool = NULL;
	m_pSignatureAnnotHandler = NULL;
	m_pPolygonTool = NULL;
	m_pPolygonHandler = NULL;
	m_pPolylineTool = NULL;
	m_pPolylineHandler = NULL;
	m_pDistanceTool = NULL;
	m_pPerimeterTool = NULL;
	m_pAreaTool = NULL;
	m_pTextBoxTool = NULL;
	m_pTypeWriterTool = NULL;
	m_pCalloutTool = NULL;
	m_pFreeTextHandler = NULL;
	m_pStampTool = NULL;
	m_pStampHandler = NULL;
	m_pMovieTool = NULL;
	m_pSoundTool = NULL;
	m_pMediaHandler = NULL;

	m_pHilightTool = NULL;
	m_pUnderlineTool = NULL;
	m_pSquigglyTool = NULL;
	m_pStrikeoutTool = NULL;
	m_pCaretTool = NULL;
	m_pHighlightHandler = NULL;
	m_pUnderlineHandler = NULL;
	m_pSquigglyHandler = NULL;
	m_pStrikeoutHandler = NULL;
	m_pCaretHandler = NULL;
}
CAmdEdt_AnnotsModule::~CAmdEdt_AnnotsModule()
{
	if (m_pSettingMgr) {
		delete m_pSettingMgr;
		m_pSettingMgr = NULL;
	}
	if (m_pInkTool) {
		delete m_pInkTool;
	}
	if (m_pInkHandler) {
		delete m_pInkHandler;
	}
	if (m_pAnnotMousePTHandler) {
		delete m_pAnnotMousePTHandler;
	}
	if (m_pEraserTool) {
		delete m_pEraserTool;
	}
	if (m_pNoteTool) {
		delete m_pNoteTool;
	}
	if (m_pNoteHandler) {
		delete m_pNoteHandler;
	}
	if (m_pRectLinkTool) {
		delete m_pRectLinkTool;
	}
	if (m_pRectLinkHandler) {
		delete m_pRectLinkHandler;
	}
	if (m_pLineTool) {
		delete m_pLineTool;
	}
	if (m_pLineHandler) {
		delete m_pLineHandler;
	}


	if (m_pEllipseTool) {
		delete m_pEllipseTool;
	}
	if (m_pElllipseHandler) {
		delete m_pElllipseHandler;
	}
	if (m_pRectTool) {
		delete m_pRectTool;
	}
	if (m_pRectHandler) {
		delete m_pRectHandler;
	}
	if (m_pSignatureTool) {
		delete m_pSignatureTool;
		m_pSignatureTool = NULL;
	m_pSignatureAnnotHandler = NULL;
	}
	if (m_pRedactTool) {
		delete m_pRedactTool;
	}
	if (m_pPolygonTool) {
		delete m_pPolygonTool;
	}
	if (m_pPolygonHandler) {
		delete m_pPolygonHandler;
	}
	if (m_pPolylineTool) {
		delete m_pPolylineTool;
	}
	if (m_pDistanceTool) {
		delete m_pDistanceTool;
		m_pDistanceTool = NULL;
	}
	if (m_pPerimeterTool) {
		delete m_pPerimeterTool;
		m_pPerimeterTool = NULL;
	}
	if (m_pAreaTool) {
		delete m_pAreaTool;
		m_pAreaTool = NULL;
	}
	if (m_pTextBoxTool) {
		delete m_pTextBoxTool;
		m_pTextBoxTool = NULL;
	}
	if (m_pTypeWriterTool) {
		delete m_pTypeWriterTool;
		m_pTypeWriterTool = NULL;
	}
	if (m_pCalloutTool) {
		delete m_pCalloutTool;
		m_pCalloutTool = NULL;
	}
	if (m_pFreeTextHandler) {
		delete m_pFreeTextHandler;
		m_pFreeTextHandler = NULL;
	}
	if (m_pStampTool) {
		delete m_pStampTool;
		m_pStampTool = NULL;
	}
	if (m_pStampHandler) {
		delete m_pStampHandler;
		m_pStampHandler = NULL;
	}
	if (m_pMovieTool) {
		delete m_pMovieTool;
		m_pMovieTool = NULL;
	}
	if (m_pSoundTool) {
		delete m_pSoundTool;
		m_pSoundTool = NULL;
	}
	if (m_pMediaHandler) {
		delete m_pMediaHandler;
		m_pMediaHandler = NULL;
	}
	if (m_pPolylineHandler) {
		delete m_pPolylineHandler;
	}


	if (m_pHilightTool) {
		delete m_pHilightTool;
	}
	if (m_pUnderlineTool) {
		delete m_pUnderlineTool;
	}
	if (m_pSquigglyTool) {
		delete m_pSquigglyTool;
	}
	if (m_pStrikeoutTool) {
		delete m_pStrikeoutTool;
	}
	if (m_pCaretTool) {
		delete m_pCaretTool;
	}
	if (m_pHighlightHandler) {
		delete m_pHighlightHandler;
	}
	if (m_pUnderlineHandler) {
		delete m_pUnderlineHandler;
	}
	if (m_pSquigglyHandler) {
		delete m_pSquigglyHandler;
	}
	if (m_pStrikeoutHandler) {
		delete m_pStrikeoutHandler;
	}
	if (m_pCaretHandler) {
		delete m_pCaretHandler;
	}
}

const char* CAmdEdt_AnnotsModule::GetName()
{
	return "module_annotation";
}
void CAmdEdt_AnnotsModule::Init(iAmdEdt_App* pApp)
{
	m_pApp = pApp;
}
void CAmdEdt_AnnotsModule::Exit()
{
	delete this;
}

void CAmdEdt_AnnotsModule::Execute(int iCmdID)
{

}
void CAmdEdt_AnnotsModule::LoadTools()
{
	m_pInkTool = new CAmdEdt_InkAnnotTool;
	m_pInkHandler = new CAmdEdt_InkAnnotHandler(m_pApp);
	m_pInkTool->Init(m_pApp);
	m_pApp->AddTool(m_pInkTool);
	m_pApp->RegisterAnnotHandler(m_pInkHandler);
	m_pApp->RegisterSelectionHandler(m_pInkHandler);

	m_pAnnotMousePTHandler = new CAmdEdt_AnnotMousePointHanderMgr(m_pApp);
	m_pApp->RegisterMousePointHandler(m_pAnnotMousePTHandler);

	m_pEraserTool = new CAmdEdt_EraserAnnotTool;
	m_pEraserTool->Init(m_pApp);
	m_pApp->AddTool(m_pEraserTool);

	m_pNoteTool = new CAmdEdt_StickNoteAnnotTool;
	m_pNoteTool->Init(m_pApp);
	m_pApp->AddTool(m_pNoteTool);
	m_pNoteHandler = new CAmdEdt_StickNoteAnnotHandler(m_pApp);
	m_pApp->RegisterAnnotHandler(m_pNoteHandler);
	m_pApp->RegisterSelectionHandler(m_pNoteHandler);

	m_pRectLinkTool = new CAmdEdt_LinkAnnotTool;
	m_pRectLinkTool->Init(m_pApp);
	m_pApp->AddTool(m_pRectLinkTool);
	m_pRectLinkHandler = new CAmdEdt_LinkAnnotHandler(m_pApp);
	m_pApp->RegisterAnnotHandler(m_pRectLinkHandler);
	m_pApp->RegisterSelectionHandler(m_pRectLinkHandler);

	m_pLineTool = new CAmdEdt_LineAnnotTool;
	m_pLineTool->Init(m_pApp);
	m_pApp->AddTool(m_pLineTool);
	m_pLineHandler = new CAmdEdt_LineAnnotHandler(m_pApp);
	m_pApp->RegisterAnnotHandler(m_pLineHandler);
	m_pApp->RegisterSelectionHandler(m_pLineHandler);

	m_pRectTool = new CAmdEdt_RectAnnotTool;
	m_pRectTool->Init(m_pApp);
	m_pApp->AddTool(m_pRectTool);
	m_pRectHandler = new CAmdEdt_RectAnnotHandler(m_pApp);
	m_pApp->RegisterAnnotHandler(m_pRectHandler);
	m_pApp->RegisterSelectionHandler(m_pRectHandler);

	m_pRedactTool = new CAmdEdt_RedactTool;
	m_pRedactTool->Init(m_pApp);
	m_pApp->AddTool(m_pRedactTool);

	m_pSignatureTool = new CAmdEdt_SignatureTool;
	m_pSignatureTool->Init(m_pApp);
	m_pApp->AddTool(m_pSignatureTool);

	m_pSignatureAnnotHandler = new CSignatureAnnotHandler(m_pApp);
	m_pApp->RegisterAnnotHandler(m_pSignatureAnnotHandler);

	m_pEllipseTool = new CAmdEdt_EllipseAnnotTool;
	m_pEllipseTool->Init(m_pApp);
	m_pApp->AddTool(m_pEllipseTool);
	m_pElllipseHandler = new CAmdEdt_EllipseAnnotHandler(m_pApp);
	m_pApp->RegisterAnnotHandler(m_pElllipseHandler);
	m_pApp->RegisterSelectionHandler(m_pElllipseHandler);

	m_pPolygonTool = new CAmdEdt_PolygonAnnotTool;
	m_pPolygonTool->Init(m_pApp);
	m_pApp->AddTool(m_pPolygonTool);
	m_pPolygonHandler = new CAmdEdt_PolygonAnnotHandler(m_pApp);
	m_pApp->RegisterAnnotHandler(m_pPolygonHandler);
	m_pApp->RegisterSelectionHandler(m_pPolygonHandler);


	m_pPolylineTool = new CAmdEdt_PolylineAnnotTool;
	m_pPolylineTool->Init(m_pApp);
	m_pApp->AddTool(m_pPolylineTool);
	m_pPolylineHandler = new CAmdEdt_PolylineAnnotHandler(m_pApp);
	m_pApp->RegisterAnnotHandler(m_pPolylineHandler);
	m_pApp->RegisterSelectionHandler(m_pPolylineHandler);

	
	m_pDistanceTool = new CAmdEdt_DistanceAnnotTool;
	m_pDistanceTool->Init(m_pApp);
	m_pApp->AddTool(m_pDistanceTool);

	m_pPerimeterTool = new CAmdEdt_PerimeterAnnotTool;
	m_pPerimeterTool->Init(m_pApp);
	m_pApp->AddTool(m_pPerimeterTool);

	m_pAreaTool = new CAmdEdt_AreaAnnotTool;
	m_pAreaTool->Init(m_pApp);
	m_pApp->AddTool(m_pAreaTool);

	
	m_pTextBoxTool = new CAmdEdt_FreeTextTool(0, TNAME_TEXTBOX, ID_MBTN_ANNOT_TEXTBOX);
	m_pTextBoxTool->Init(m_pApp);
	m_pApp->AddTool(m_pTextBoxTool);

	m_pTypeWriterTool = new CAmdEdt_FreeTextTool(1, TNAME_TYPEWRITER, ID_MBTN_ANNOT_TYPEWRITER);
	m_pTypeWriterTool->Init(m_pApp);
	m_pApp->AddTool(m_pTypeWriterTool);

	m_pCalloutTool = new CAmdEdt_FreeTextTool(2, TNAME_CALLOUT, ID_MBTN_ANNOT_CALLOUT);
	m_pCalloutTool->Init(m_pApp);
	m_pApp->AddTool(m_pCalloutTool);

	
	m_pFreeTextHandler = new CAmdEdt_FreeTextAnnotHandler(m_pApp);
	m_pApp->RegisterAnnotHandler(m_pFreeTextHandler);
	m_pApp->RegisterSelectionHandler(m_pFreeTextHandler);

	
	m_pStampTool = new CAmdEdt_StampAnnotTool;
	m_pStampTool->Init(m_pApp);
	m_pApp->AddTool(m_pStampTool);
	m_pStampHandler = new CAmdEdt_StampAnnotHandler(m_pApp);
	m_pApp->RegisterAnnotHandler(m_pStampHandler);
	m_pApp->RegisterSelectionHandler(m_pStampHandler);

	
	m_pMovieTool = new CAmdEdt_MediaAnnotTool(TNAME_MOVIE, FALSE);
	m_pMovieTool->Init(m_pApp);
	m_pApp->AddTool(m_pMovieTool);
	m_pSoundTool = new CAmdEdt_MediaAnnotTool(TNAME_SOUND, TRUE);
	m_pSoundTool->Init(m_pApp);
	m_pApp->AddTool(m_pSoundTool);

	
	m_pMediaHandler = new CAmdEdt_MediaAnnotHandler(m_pApp);
	m_pApp->RegisterAnnotHandler(m_pMediaHandler);
	m_pApp->RegisterSelectionHandler(m_pMediaHandler);

	m_pHilightTool = new CAmdEdt_HighlightAnnotTool;
	m_pHilightTool->Init(m_pApp);
	m_pApp->AddTool(m_pHilightTool);
	m_pHighlightHandler = new CAmdEdt_HighlightHandler(m_pApp);
	m_pApp->RegisterAnnotHandler(m_pHighlightHandler);
	m_pApp->RegisterSelectionHandler(m_pHighlightHandler);

	m_pUnderlineTool = new CAmdEdt_UnderlineAnnotTool;
	m_pUnderlineTool->Init(m_pApp);
	m_pApp->AddTool(m_pUnderlineTool);
	m_pUnderlineHandler = new CAmdEdt_UnderlineHandler(m_pApp);
	m_pApp->RegisterAnnotHandler(m_pUnderlineHandler);
	m_pApp->RegisterSelectionHandler(m_pUnderlineHandler);

	m_pSquigglyTool = new CAmdEdt_SquigglyAnnotTool;
	m_pSquigglyTool->Init(m_pApp);
	m_pApp->AddTool(m_pSquigglyTool);
	m_pSquigglyHandler = new CAmdEdt_SquigglyHandler(m_pApp);
	m_pApp->RegisterAnnotHandler(m_pSquigglyHandler);
	m_pApp->RegisterSelectionHandler(m_pSquigglyHandler);

	m_pStrikeoutTool = new CAmdEdt_StrikeoutAnnotTool;
	m_pStrikeoutTool->Init(m_pApp);
	m_pApp->AddTool(m_pStrikeoutTool);
	m_pStrikeoutHandler = new CAmdEdt_StrikeoutHandler(m_pApp);
	m_pApp->RegisterAnnotHandler(m_pStrikeoutHandler);
	m_pApp->RegisterSelectionHandler(m_pStrikeoutHandler);

	m_pCaretTool = new CAmdEdt_CaretAnnotTool;
	m_pCaretTool->Init(m_pApp);
	m_pApp->AddTool(m_pCaretTool);
	m_pCaretHandler = new CAmdEdt_CaretHandler(m_pApp);
	m_pApp->RegisterAnnotHandler(m_pCaretHandler);
	m_pApp->RegisterSelectionHandler(m_pCaretHandler);

}

CAmdEdt_AnnotSetting::CAmdEdt_AnnotSetting()
{
	
}
CAmdEdt_AnnotSetting::~CAmdEdt_AnnotSetting(){
	
}
static UINT ANNOTNAME_IDS[] = { IDS_ANNOTTYPE_UNKNOWN,
	IDS_ANNOTTYPE_TEXT,
	IDS_ANNOTTYPE_LINK,
	IDS_ANNOTTYPE_REETEXT,
	IDS_ANNOTTYPE_LINE,
	IDS_ANNOTTYPE_SQUARE,
	IDS_ANNOTTYPE_OVAL,
	IDS_ANNOTTYPE_POLYGON,
	IDS_ANNOTTYPE_POLYLINE,
	IDS_ANNOTTYPE_PENCIL,
	IDS_ANNOTTYPE_HILIGHT,
	IDS_ANNOTTYPE_UNDERLINE,
	IDS_ANNOTTYPE_SQUIGGLY,
	IDS_ANNOTTYPE_STRIKEOUT,
	IDS_ANNOTTYPE_CARET,
	IDS_ANNOTTYPE_STAMP,
	IDS_ANNOTTYPE_POPUP,
	IDS_ANNOTTYPE_FILLATTACH,
	IDS_ANNOTTYPE_SOUND,
	IDS_ANNOTTYPE_MOVIE,
	IDS_ANNOTTYPE_WIDGET,
	IDS_ANNOTTYPE_SCREEN,
	IDS_ANNOTTYPE_TRAPNET,
	IDS_ANNOTTYPE_PRINTMARK,
	IDS_ANNOTTYPE_WATERMARK,
	IDS_ANNOTTYPE_3D,
	IDS_ANNOTTYPE_REPLACE,
	IDS_ANNOTTYPE_HILIHTAREA,
	IDS_ANNOTTYPE_TEXTBOX
};
CString gGetAnnotTypeTitle(UINT nType)
{
	if (nType >= sizeof(ANNOTNAME_IDS) / sizeof(UINT)) {
		return L"";
	}
	return CAmdEdt_LanguageMgr::LoadString("AmindPDF", ANNOTNAME_IDS[nType]);
}

void CAmdEdt_AnnotSetting::Init()
{
	m_nType = ANNOT_TYPE_UNKNOW;
	m_nBorderWidth = 1;
	m_nBorderEffect = ANNOT_BORDER_EFFECT_NORMAL;
	m_nLineStartingStyle = ANNOT_LINE_ENDINGSTYLE_NONE;
	m_nLineEndingStyle = ANNOT_LINE_ENDINGSTYLE_NONE;
	m_clrBorder = RGB(255, 0, 0);
	m_clrFill = RGB(255, 0, 0);
	m_fOpacity = 1.0f;

	DWORD dwLength = 1024;
BOOL bGetAuthor = ::GetUserName(m_csAuthor.GetBuffer(1024), &dwLength);
	m_csAuthor.ReleaseBuffer();

	m_csSubject = gGetAnnotTypeTitle(m_nType);
}

static COLORREF _GetDefaultColor(UINT iType) {
	if (iType >= ANNOT_TYPE_LINE && iType <= ANNOT_TYPE_INK) {
		return RGB(255, 0, 0);
	}
	else if (iType == ANNOT_TYPE_HIGHLIGHT || iType == ANNOT_TYPE_HILIGHTAREA) {
		return RGB(255, 238, 54);
	}
	else if (iType == ANNOT_TYPE_UNDERLINE) {
		return RGB(0, 128, 0);
	}
	else if (iType == ANNOT_TYPE_SQUIGGLY) {
		return RGB(239, 54, 54);
	}
	else if (iType == ANNOT_TYPE_STRIKEOUT) {
		return RGB(255, 0, 0);
	}
	else if (iType == ANNOT_TYPE_CARET || iType == ANNOT_TYPE_REPLACE) {
		return RGB(128, 0, 128);
	}
	else if (iType == ANNOT_TYPE_FREETEXT || iType == ANNOT_TYPE_TEXTBOX) {
		return RGB(255, 0, 0);
	}
	return RGB(255, 238, 54);
}






static COLORREF _GetDefaultFillColor(UINT iType) {
	if (iType == ANNOT_TYPE_SQUARE || iType == ANNOT_TYPE_POLYGON) {
		return (COLORREF)-1;
	}
	return _GetDefaultColor(iType);
}

static float _GetDefaultOpacity(UINT iType) {
	if (iType >= ANNOT_TYPE_LINE && ANNOT_TYPE_INK <= 9) {
		return 1.f;
	}
	else if (iType >= ANNOT_TYPE_HIGHLIGHT || iType <= ANNOT_TYPE_CARET) {
		return 0.8f;
	}
	else if (iType == ANNOT_TYPE_FREETEXT || iType == ANNOT_TYPE_TEXTBOX) {
		return 1.f;
	}
	return 1.f;
}

void CAmdEdt_AnnotSetting::Load(UINT iType)
{
	CAmdEdt_RegisterMgr Reg;
	CString csName = gGetAnnotTypeTitle(iType);
	CString csSeg = REG_ANNOT_SETTING_SECTION;
	csSeg += L"\\" + csName;
	m_nType = Reg.GetProfileInt(csSeg, L"Type", iType);
	m_nBorderWidth = Reg.GetProfileInt(csSeg, L"BorderWith", 1);
	m_nBorderEffect = Reg.GetProfileInt(csSeg, L"BorderEffect", ANNOT_BORDER_EFFECT_NORMAL);
	m_nLineStartingStyle = Reg.GetProfileInt(csSeg, L"LineStartStyle", ANNOT_LINE_ENDINGSTYLE_NONE);
	m_nLineEndingStyle = Reg.GetProfileInt(csSeg, L"LineEndStyle", ANNOT_LINE_ENDINGSTYLE_NONE);
	m_clrBorder = _GetDefaultColor(iType);
	m_clrBorder = Reg.GetProfileInt(csSeg, L"BoderColor", m_clrBorder);
	m_clrFill = _GetDefaultFillColor(iType);
	m_clrFill = Reg.GetProfileInt(csSeg, L"FillColor", m_clrFill);
	
	
	if ((iType == ANNOT_TYPE_SQUARE || iType == ANNOT_TYPE_POLYGON)
		&& m_clrFill == RGB(255, 0, 0)) {
		m_clrFill = (COLORREF)-1;
	}
	m_fOpacity = _GetDefaultOpacity(iType);
	m_fOpacity = (float)Reg.GetProfileInt(csSeg, L"Opacity", m_fOpacity*10) / 10.0f;
	m_csAuthor = Reg.GetProfileString(csSeg, L"Author", m_csAuthor);
	m_csSubject = Reg.GetProfileString(csSeg, L"Subject", L"");

}
void CAmdEdt_AnnotSetting::Save(UINT iType)
{
	CAmdEdt_RegisterMgr Reg;
	CString csName = gGetAnnotTypeTitle(iType);
	CString csSeg = REG_ANNOT_SETTING_SECTION;
	csSeg += L"\\" + csName;
	Reg.WriteProfileInt(csSeg, L"Type", m_nType);
	Reg.WriteProfileInt(csSeg, L"BorderWith", m_nBorderWidth);
	Reg.WriteProfileInt(csSeg, L"BorderEffect", m_nBorderEffect);
	Reg.WriteProfileInt(csSeg, L"LineStartStyle", m_nLineStartingStyle);
	Reg.WriteProfileInt(csSeg, L"LineEndStyle", m_nLineEndingStyle);
	Reg.WriteProfileInt(csSeg, L"BoderColor", m_clrBorder);
	Reg.WriteProfileInt(csSeg, L"FillColor", m_clrFill);
	Reg.WriteProfileInt(csSeg, L"Opacity", m_fOpacity*10);
	Reg.WriteProfileString(csSeg, L"Author", m_csAuthor);
	Reg.WriteProfileString(csSeg, L"Subject", m_csSubject);
}


CAmdEdt_AnnotSettingMgr::CAmdEdt_AnnotSettingMgr()
{
	Init();
	Load();
}
CAmdEdt_AnnotSettingMgr::~CAmdEdt_AnnotSettingMgr()
{
	Clear();
}

void CAmdEdt_AnnotSettingMgr::Load()
{
	for (int i = 0; i <= ANNOT_TYPE_TEXTBOX; i++) {
		CAmdEdt_AnnotSetting* pSetting = m_lsSettings[i];
		pSetting->Load(i);
	}
}
void CAmdEdt_AnnotSettingMgr::Save()
{
	for (int i = 0; i <= ANNOT_TYPE_TEXTBOX; i++) {
		CAmdEdt_AnnotSetting* pSetting = m_lsSettings[i];
		pSetting->Save(i);
	}
}

void CAmdEdt_AnnotSettingMgr::Init()
{
	for (int i = 0; i <= ANNOT_TYPE_TEXTBOX; i++) {
		CAmdEdt_AnnotSetting* pSetting = new CAmdEdt_AnnotSetting;
		pSetting->Init();
		m_lsSettings[i] = pSetting;
	}
}
void CAmdEdt_AnnotSettingMgr::Clear()
{
	for (int i = 0; i <= ANNOT_TYPE_TEXTBOX; i++) {
		CAmdEdt_AnnotSetting* pSetting = m_lsSettings[i];
		delete pSetting;
		m_lsSettings[i] = NULL;
	}
}


CAmdEdt_AnnotHandlerParam::CAmdEdt_AnnotHandlerParam(IPDF_Annot* pAnnot,iAmdEdt_PageView* pPageView)
{
	m_pAnnot = pAnnot;
	m_pPageView = pPageView;
}
void* CAmdEdt_AnnotHandlerParam::GetPrivate() {
	return m_pAnnot;
}
int CAmdEdt_AnnotHandlerParam::GetSubType() {
	return m_pAnnot->GetType();
}

iAmdEdt_HandlerParam* CAmdEdt_AnnotHandlerParam::Clone()
{
	CAmdEdt_AnnotHandlerParam* pClone = new CAmdEdt_AnnotHandlerParam(m_pAnnot, m_pPageView);
	pClone->SetSelType(m_csSelType);
	return pClone;
}


CAmdEdt_AnnotMousePointHanderMgr::CAmdEdt_AnnotMousePointHanderMgr(iAmdEdt_App* pApp)
{
	m_pApp = pApp;
	m_pCurCaptureAnnot = NULL;
}
CAmdEdt_AnnotMousePointHanderMgr::~CAmdEdt_AnnotMousePointHanderMgr() {
	if (m_pCurCaptureAnnot) {
		delete m_pCurCaptureAnnot;
	}
}
CStringA CAmdEdt_AnnotMousePointHanderMgr::GetType() {
	return MPTH_NAME_ANNOT;
}
iAmdEdt_HandlerParam* CAmdEdt_AnnotMousePointHanderMgr::GetObjectAtPoint(iAmdEdt_PageView *pPageView, CPoint point) {
	PDSDK_FloatPoint pt;
	pPageView->ViewToPDF(point, pt);
	
	

	IPDF_AnnotList* pAnnots = pPageView->GetAnnotList();
	int nAnnots = pAnnots->Count();
	for (int i = 0; i < nAnnots; i++) {
		IPDF_Annot* pAnnot = pAnnots->GetAnnot(i);
		CAmdEdt_AnnotHandlerParam param(pAnnot, pPageView);
		iAmdEdt_AnnotHandler* pHandler = m_pApp->GetAnnotHandler(&param);

	BOOL bGet = FALSE;
		if (pHandler) {
			bGet = pHandler->IsPointInAnnot(pPageView, pAnnot, point);
		}
		if (bGet) {
			if (m_pCurCaptureAnnot) {
				m_pCurCaptureAnnot->ResetAnnot(pAnnot);
			}
			else {
				m_pCurCaptureAnnot = new CAmdEdt_AnnotHandlerParam(pAnnot, pPageView);
			}
			return m_pCurCaptureAnnot;
		}
		
	}

	return NULL;
}



BOOL CAmdEdt_AnnotMousePointHanderMgr::MousePoint_LButtonDown(iAmdEdt_PageView *pPageView, iAmdEdt_HandlerParam* pParam, UINT nFlags, const CPoint& point)
{
	iAmdEdt_AnnotHandler* pHandler = m_pApp->GetAnnotHandler(pParam);
	if (pHandler) {
		return pHandler->Annot_OnLButtonDown(pPageView, (IPDF_Annot*)pParam->GetPrivate(), nFlags, point);
	}
	return FALSE;
}

BOOL CAmdEdt_AnnotMousePointHanderMgr::MousePoint_LButtonUp(iAmdEdt_PageView *pPageView, iAmdEdt_HandlerParam* pParam, UINT nFlags, const CPoint& point)
{
	iAmdEdt_AnnotHandler* pHandler = m_pApp->GetAnnotHandler(pParam);
	if (pHandler) {
		return pHandler->Annot_OnLButtonUp(pPageView, (IPDF_Annot*)pParam->GetPrivate(), nFlags, point);
	}
	return FALSE;
}

BOOL CAmdEdt_AnnotMousePointHanderMgr::MousePoint_LButtonDblClk(iAmdEdt_PageView *pPageView, iAmdEdt_HandlerParam* pParam, UINT nFlags, const CPoint& point)
{
	iAmdEdt_AnnotHandler* pHandler = m_pApp->GetAnnotHandler(pParam);
	if (pHandler) {
		return pHandler->Annot_OnLButtonDblClk(pPageView, (IPDF_Annot*)pParam->GetPrivate(), nFlags, point);
	}
	return FALSE;
}

BOOL CAmdEdt_AnnotMousePointHanderMgr::MousePoint_MouseMove(iAmdEdt_PageView *pPageView, iAmdEdt_HandlerParam* pParam, UINT nFlags, const CPoint& point)
{
	iAmdEdt_AnnotHandler* pHandler = m_pApp->GetAnnotHandler(pParam);
	if (pHandler) {
		return pHandler->Annot_OnMouseMove(pPageView, (IPDF_Annot*)pParam->GetPrivate(), nFlags, point);
	}
	return FALSE;
}

BOOL CAmdEdt_AnnotMousePointHanderMgr::MousePoint_RButtonDown(iAmdEdt_PageView *pPageView, iAmdEdt_HandlerParam* pParam, UINT nFlags, const CPoint& point)
{
	iAmdEdt_AnnotHandler* pHandler = m_pApp->GetAnnotHandler(pParam);
	if (pHandler) {
		return pHandler->Annot_OnRButtonDown(pPageView, (IPDF_Annot*)pParam->GetPrivate(), nFlags, point);
	}
	return FALSE;
}

BOOL CAmdEdt_AnnotMousePointHanderMgr::MousePoint_RButtonUp(iAmdEdt_PageView *pPageView, iAmdEdt_HandlerParam* pParam, UINT nFlags, const CPoint& point)
{
	iAmdEdt_AnnotHandler* pHandler = m_pApp->GetAnnotHandler(pParam);
	if (pHandler) {
		return pHandler->Annot_OnRButtonUp(pPageView, (IPDF_Annot*)pParam->GetPrivate(), nFlags, point);
	}
	return FALSE;
}

BOOL CAmdEdt_AnnotMousePointHanderMgr::MousePoint_RButtonDblClk(iAmdEdt_PageView *pPageView, iAmdEdt_HandlerParam* pParam, UINT nFlags, const CPoint& point)
{
	iAmdEdt_AnnotHandler* pHandler = m_pApp->GetAnnotHandler(pParam);
	if (pHandler) {
		return pHandler->Annot_OnRButtonDblClk(pPageView, (IPDF_Annot*)pParam->GetPrivate(), nFlags, point);
	}
	return FALSE;
}

BOOL CAmdEdt_AnnotMousePointHanderMgr::MousePoint_MouseWheel(iAmdEdt_PageView *pPageView, iAmdEdt_HandlerParam* pParam, UINT nFlags, short zDelta, const CPoint& point)
{
	iAmdEdt_AnnotHandler* pHandler = m_pApp->GetAnnotHandler(pParam);
	if (pHandler) {
		return pHandler->Annot_OnMouseWheel(pPageView, (IPDF_Annot*)pParam->GetPrivate(), nFlags, zDelta, point);
	}
	return FALSE;
}

void CAmdEdt_AnnotMousePointHanderMgr::MousePoint_OnMouseEnter(iAmdEdt_PageView *pPageView, iAmdEdt_HandlerParam* pParam)
{
	iAmdEdt_AnnotHandler* pHandler = m_pApp->GetAnnotHandler(pParam);
	if (pHandler) {
		pHandler->Annot_OnMouseEnter(pPageView, (IPDF_Annot*)pParam->GetPrivate());
	}
	
}

void CAmdEdt_AnnotMousePointHanderMgr::MousePoint_OnMouseExit(iAmdEdt_PageView *pPageView, iAmdEdt_HandlerParam* pParam)
{
	iAmdEdt_AnnotHandler* pHandler = m_pApp->GetAnnotHandler(pParam);
	if (pHandler) {
		pHandler->Annot_OnMouseExit(pPageView, (IPDF_Annot*)pParam->GetPrivate());
	}
	
}




double CAmdEdt_MathUtil::SlopeAngle(PDSDK_FloatPoint& point) {
	PDSDK_FloatPoint pointB;
	pointB.x = 1.f; pointB.y = 0.f;
	return ArcCosine(point, pointB); 
}
double CAmdEdt_MathUtil::Cosine(PDSDK_FloatPoint& pointA, PDSDK_FloatPoint& pointB) {
	double dotProduct = (double)DotProduct(pointA, pointB);
	return dotProduct / (Length(pointA) * Length(pointB));
}
void CAmdEdt_MathUtil::Normalize(PDSDK_FloatPoint& point) {
	double dLen = Length(point);
	point.x = ((double)point.x / dLen);
	point.y = ((double)point.y / dLen);
}




void iAmdEdt_AnnotHandler::SetAnnotBorderWidth(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, float width)
{
	if (!pAnnot) {
		return;
	}

	int nType = pAnnot->GetType();
	switch (nType) {
	case ANNOT_TYPE_LINE:
	case ANNOT_TYPE_SQUARE:
	case ANNOT_TYPE_CIRCLE:
	case ANNOT_TYPE_POLYGON:
	case ANNOT_TYPE_POLYLINE:
	case ANNOT_TYPE_INK:
	{
		CAmdEdt_AnnotUndo_SetBorderWidth* pUndoItem = new CAmdEdt_AnnotUndo_SetBorderWidth(pPageView->GetDocument(), pPageView->GetPageViewIndex(),
			pPageView->GetPDPage()->GetHandler(), pAnnot->GetAnnotHandler(), NULL);
		pUndoItem->m_nAnnotType = nType;
		pUndoItem->m_fOldWidth = pAnnot->GetBorderWidth();

		pAnnot->SetBorderWidth(width);
		pAnnot->GenerateAppearance();

		pUndoItem->m_fCurWidth = width;
		pPageView->GetDocument()->GetUndo()->AddItem(pUndoItem);
		pPageView->GetDocument()->SetChanged(TRUE);
		if (pPageView) {
			pPageView->GetContainView()->InvalidateView();
		}

		if (nType == ANNOT_TYPE_LINE) {
			CAmdEdt_AnnotSetting* pSetting = CAmdEdt_AnnotsModule::GetSettingMgr()->GetSetting(ANNOT_TYPE_LINE);
			pSetting->m_nBorderWidth = width;
			pSetting->Save(ANNOT_TYPE_LINE);
		}
		
	}
		break;
	default:
		break;
	}

}
void iAmdEdt_AnnotHandler::SetAnnotBorderColor(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, unsigned int clr)
{
	if (!pAnnot) {
		return;
	}

	int nType = pAnnot->GetType();
	switch (nType) {
	case ANNOT_TYPE_LINE:
	case ANNOT_TYPE_SQUARE:
	case ANNOT_TYPE_CIRCLE:
	case ANNOT_TYPE_POLYGON:
	case ANNOT_TYPE_POLYLINE:
	case ANNOT_TYPE_INK:
	{
		CAmdEdt_AnnotUndo_SetBorderColor* pUndoItem = new CAmdEdt_AnnotUndo_SetBorderColor(pPageView->GetDocument(), pPageView->GetPageViewIndex(),
			pPageView->GetPDPage()->GetHandler(), pAnnot->GetAnnotHandler(), NULL);
		pUndoItem->m_nAnnotType = nType;
		pAnnot->GetColor(pUndoItem->m_clrOld);

		pAnnot->SetColor(clr);
		pAnnot->GenerateAppearance();
		

		pUndoItem->m_clrCur = clr;
		pPageView->GetDocument()->GetUndo()->AddItem(pUndoItem);
		pPageView->GetDocument()->SetChanged(TRUE);
		if (pPageView) {
			pPageView->GetContainView()->InvalidateView();
			pPageView->UpdatePopupColor(pAnnot);
		}
	}
	break;
	default:
		break;
	}
}
void iAmdEdt_AnnotHandler::SetAnnotFillColor(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, unsigned int clrFill)
{
	if (!pAnnot) {
		return;
	}
	
	int nType = pAnnot->GetType();
	switch (nType) {
	case ANNOT_TYPE_SQUARE:
	case ANNOT_TYPE_CIRCLE:
	case ANNOT_TYPE_POLYGON:
	{
		CAmdEdt_AnnotUndo_SetFillColor* pUndoItem = new CAmdEdt_AnnotUndo_SetFillColor(pPageView->GetDocument(), pPageView->GetPageViewIndex(),
			pPageView->GetPDPage()->GetHandler(), pAnnot->GetAnnotHandler(), NULL);
		pUndoItem->m_nAnnotType = nType;
		pAnnot->GetFillColor(pUndoItem->m_clrOld);

		pAnnot->SetFillColor(clrFill);
		pAnnot->GenerateAppearance();

		pUndoItem->m_clrCur = clrFill;
		pPageView->GetDocument()->GetUndo()->AddItem(pUndoItem);
		pPageView->GetDocument()->SetChanged(TRUE);
		if (pPageView) {
			pPageView->GetContainView()->InvalidateView();
			pPageView->UpdatePopupColor(pAnnot);
		}
	}
	break;
	case ANNOT_TYPE_TEXT:
	case ANNOT_TYPE_HIGHLIGHT:
	case ANNOT_TYPE_UNDERLINE:
	case ANNOT_TYPE_SQUIGGLY:
	case ANNOT_TYPE_STRIKEOUT:
	case ANNOT_TYPE_CARET:
	{
		CAmdEdt_AnnotUndo_SetFillColor* pUndoItem = new CAmdEdt_AnnotUndo_SetFillColor(pPageView->GetDocument(), pPageView->GetPageViewIndex(),
			pPageView->GetPDPage()->GetHandler(), pAnnot->GetAnnotHandler(), NULL);
		pUndoItem->m_nAnnotType = nType;
		pAnnot->GetColor(pUndoItem->m_clrOld);

		pAnnot->SetColor(clrFill);
		pAnnot->GenerateAppearance();

		pUndoItem->m_clrCur = clrFill;
		pPageView->GetDocument()->GetUndo()->AddItem(pUndoItem);
		pPageView->GetDocument()->SetChanged(TRUE);
		if (pPageView) {
			pPageView->GetContainView()->InvalidateView();
			pPageView->UpdatePopupColor(pAnnot);
		}
	}
	break;
	default:
		break;
	}
}
void iAmdEdt_AnnotHandler::SetAnnotOpacity(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, float op)
{
	if (pAnnot) {
		pAnnot->SetOpacity(op);
		pAnnot->GenerateAppearance();
	}
	if (pPageView) {
		pPageView->GetContainView()->InvalidateView();
		pPageView->GetDocument()->SetChanged(TRUE);
	
	}
}
