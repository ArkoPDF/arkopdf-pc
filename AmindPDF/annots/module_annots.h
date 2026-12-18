#pragma once

#include "../internalSDK/iAmdEdt_Module.h"
#include "../internalSDK/iAmdEdt_Handlers.h"
class IPDF_Annot;

class CAmdEdt_AnnotSettingMgr;
class CAmdEdt_InkAnnotTool;
class CAmdEdt_InkAnnotHandler;
class CAmdEdt_EraserAnnotTool;
class CAmdEdt_HighlightAnnotTool;
class CAmdEdt_StickNoteAnnotTool;
class CAmdEdt_StickNoteAnnotHandler;
class CAmdEdt_AnnotMousePointHanderMgr;

class CAmdEdt_LinkAnnotTool;
class CAmdEdt_LinkAnnotHandler;
class CAmdEdt_LineAnnotTool;
class CAmdEdt_LineAnnotHandler;
class CAmdEdt_EllipseAnnotTool;
class CAmdEdt_EllipseAnnotHandler;
class CAmdEdt_RectAnnotTool;
class CAmdEdt_RectAnnotHandler;
class CAmdEdt_RedactTool;
class CAmdEdt_SignatureTool;
class CSignatureAnnotHandler;
class CAmdEdt_PolygonAnnotTool;
class CAmdEdt_PolygonAnnotHandler;
class CAmdEdt_PolylineAnnotTool;
class CAmdEdt_FreeTextTool;
class CAmdEdt_FreeTextAnnotHandler;
class CAmdEdt_StampAnnotTool;
class CAmdEdt_StampAnnotHandler;
class CAmdEdt_MediaAnnotTool;
class CAmdEdt_MediaAnnotHandler;
class CAmdEdt_PolylineAnnotHandler;

class CAmdEdt_HighlightAnnotTool;
class CAmdEdt_UnderlineAnnotTool;
class CAmdEdt_SquigglyAnnotTool;
class CAmdEdt_StrikeoutAnnotTool;
class CAmdEdt_CaretAnnotTool;
class CAmdEdt_HighlightHandler;
class CAmdEdt_UnderlineHandler;
class CAmdEdt_SquigglyHandler;
class CAmdEdt_StrikeoutHandler;
class CAmdEdt_CaretHandler;

#define ANNOT_POPUPWIDTH			380
#define ANNOT_POPUPHEIGHT			200
#define ANNOT_PI 3.14159265358979f
CStringA Annot_GenerateDateString();
CString Annot_PDFDateStringToNormalString(const CStringA& pdf_date);
CStringA Annot_GenerateName();
IPDF_Annot* Annot_CreatPopup(IPDF_Annot* pAnnot, iAmdEdt_PageView* pPageView);

struct _CUR_MOVING_ANNOT_RECT {
	IPDF_Annot* m_pCurMovingAnnot;
	CRect m_rcCurMoving;
};

class CAmdEdt_AnnotsModule : public iAmdEdt_Module
{
public:
	CAmdEdt_AnnotsModule();
	virtual ~CAmdEdt_AnnotsModule();

	virtual const char* GetName();
	virtual void Init(iAmdEdt_App* pApp);
	virtual void Exit();

	virtual void Execute(int iCmdID);
	virtual void LoadTools();

	static CAmdEdt_AnnotSettingMgr* GetSettingMgr();

	static CAmdEdt_AnnotSettingMgr* m_pSettingMgr;
protected:
	iAmdEdt_App* m_pApp;
	CAmdEdt_InkAnnotTool* m_pInkTool;
	CAmdEdt_InkAnnotHandler* m_pInkHandler;
	CAmdEdt_AnnotMousePointHanderMgr* m_pAnnotMousePTHandler;

	CAmdEdt_EraserAnnotTool* m_pEraserTool;
	CAmdEdt_StickNoteAnnotTool* m_pNoteTool;
	CAmdEdt_StickNoteAnnotHandler* m_pNoteHandler;

	CAmdEdt_LinkAnnotTool* m_pRectLinkTool;
	CAmdEdt_LinkAnnotHandler* m_pRectLinkHandler;
	CAmdEdt_LineAnnotTool* m_pLineTool;
	CAmdEdt_LineAnnotHandler* m_pLineHandler;
	CAmdEdt_EllipseAnnotTool* m_pEllipseTool;
	CAmdEdt_EllipseAnnotHandler* m_pElllipseHandler;
	CAmdEdt_RectAnnotTool* m_pRectTool;
	CAmdEdt_RectAnnotHandler* m_pRectHandler;
	CAmdEdt_RedactTool* m_pRedactTool;
	CAmdEdt_SignatureTool* m_pSignatureTool;
	CSignatureAnnotHandler* m_pSignatureAnnotHandler;
	CAmdEdt_PolygonAnnotTool* m_pPolygonTool;
	CAmdEdt_PolygonAnnotHandler* m_pPolygonHandler;
	CAmdEdt_PolylineAnnotTool* m_pPolylineTool;
	CAmdEdt_PolylineAnnotHandler* m_pPolylineHandler;

	
	CAmdEdt_LineAnnotTool* m_pDistanceTool;
	CAmdEdt_PolylineAnnotTool* m_pPerimeterTool;
	CAmdEdt_PolygonAnnotTool* m_pAreaTool;

	
	CAmdEdt_FreeTextTool* m_pTextBoxTool;
	CAmdEdt_FreeTextTool* m_pTypeWriterTool;
	CAmdEdt_FreeTextTool* m_pCalloutTool;
	CAmdEdt_FreeTextAnnotHandler* m_pFreeTextHandler;
	CAmdEdt_StampAnnotTool* m_pStampTool;
	CAmdEdt_StampAnnotHandler* m_pStampHandler;
	
	CAmdEdt_MediaAnnotTool* m_pMovieTool;
	CAmdEdt_MediaAnnotTool* m_pSoundTool;
	CAmdEdt_MediaAnnotHandler* m_pMediaHandler;


	CAmdEdt_HighlightAnnotTool* m_pHilightTool;
	CAmdEdt_UnderlineAnnotTool* m_pUnderlineTool;
	CAmdEdt_SquigglyAnnotTool* m_pSquigglyTool;
	CAmdEdt_StrikeoutAnnotTool* m_pStrikeoutTool;
	CAmdEdt_CaretAnnotTool* m_pCaretTool;

	CAmdEdt_HighlightHandler* m_pHighlightHandler;
	CAmdEdt_UnderlineHandler* m_pUnderlineHandler;
	CAmdEdt_SquigglyHandler* m_pSquigglyHandler;
	CAmdEdt_StrikeoutHandler* m_pStrikeoutHandler;
	CAmdEdt_CaretHandler* m_pCaretHandler;
};

iAmdEdt_Module* AmdEdt_CreateAnnotsModule(HMODULE hModule, iAmdEdt_App* pApp);

#define DRAAWINGANNOT_SELECTED_WIDTH 6 
#define DRAAWINGANNOT_INFLAT 6 
CString gGetAnnotTypeTitle(UINT nType);
#define REG_ANNOT_SETTING_SECTION	L"AnnotSetting"

class CAmdEdt_AnnotSetting
{
public:
	CAmdEdt_AnnotSetting();
	~CAmdEdt_AnnotSetting();

	void Init();
	void Load(UINT iType);
	void Save(UINT iType);
	

	int m_nType;
	int m_nBorderWidth;
	int m_nBorderEffect;
	int m_nLineStartingStyle;
	int m_nLineEndingStyle;
	COLORREF m_clrBorder;
	COLORREF m_clrFill;
	float m_fOpacity;

	CString m_csAuthor;
	CString m_csSubject;

};
class CAmdEdt_AnnotSettingMgr
{
public:
	CAmdEdt_AnnotSettingMgr();
	~CAmdEdt_AnnotSettingMgr();

	void Load();
	void Save();

	void Init();
	void Clear();
	CAmdEdt_AnnotSetting* GetSetting(UINT nType) { return m_lsSettings[nType]; }
protected:
	CAmdEdt_AnnotSetting* m_lsSettings[ANNOT_TYPE_APK + 1];
};


CStringA GetAnnotHanlderParamTypes(int nAnnotType);

class CAmdEdt_AnnotHandlerParam : public iAmdEdt_HandlerParam
{
public:
	CAmdEdt_AnnotHandlerParam(IPDF_Annot* pAnnot, iAmdEdt_PageView* pPageView);
	~CAmdEdt_AnnotHandlerParam(){}
	virtual void Release() { delete this; }
	virtual CStringA GetType() { return "Annot"; }
	virtual void* GetPrivate();
	virtual int GetSubType();
	virtual CStringA GetSelectionType() { return m_csSelType; }
	virtual iAmdEdt_HandlerParam* Clone();
	
	void SetSelType(const CStringA csSelType) { m_csSelType = csSelType; }
	void ResetAnnot(IPDF_Annot* pAnnot) { m_pAnnot = pAnnot; }
	virtual iAmdEdt_PageView* GetPageView() { return m_pPageView; }
protected:
	IPDF_Annot* m_pAnnot;
	CStringA m_csSelType;
	iAmdEdt_PageView* m_pPageView;

};

class CAmdEdt_AnnotMousePointHanderMgr : public iAmdEdt_MousePointHandler
{
public:
	CAmdEdt_AnnotMousePointHanderMgr(iAmdEdt_App* pApp);
	virtual ~CAmdEdt_AnnotMousePointHanderMgr();
	virtual CStringA	GetType();
	virtual	iAmdEdt_HandlerParam* GetObjectAtPoint(iAmdEdt_PageView *pPageView, CPoint point);

public:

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

protected:
	iAmdEdt_App* m_pApp;
	CAmdEdt_AnnotHandlerParam* m_pCurCaptureAnnot;
};


class CAmdEdt_MathUtil
{
public:
	CAmdEdt_MathUtil() {}
	~CAmdEdt_MathUtil() {}
	static double			SlopeAngle(PDSDK_FloatPoint& point);
	static double			Cosine(PDSDK_FloatPoint& pointA, PDSDK_FloatPoint& pointB);
	static double			ArcCosine(PDSDK_FloatPoint& pointA, PDSDK_FloatPoint& pointB) { return acos(Cosine(pointA, pointB)); }

	static double			Length(PDSDK_FloatPoint& point) { return sqrt(point.x * point.x + point.y * point.y); }
	static void				Normalize(PDSDK_FloatPoint& point);
	static double			DotProduct(PDSDK_FloatPoint& pointA, PDSDK_FloatPoint& pointB) { return pointA.x * pointB.x + pointA.y * pointB.y; }
};
