#pragma once
#include "ipdf_base.h"

class IPDF_Page;
class IPDF_DIBitmap;
class IPDF_Matrix;
class IPDF_Annot;
class IPDF_PathData;




 


#define ANNOT_TYPE_UNKNOW				0

#define ANNOT_TYPE_TEXT					1

#define ANNOT_TYPE_LINK					2

#define ANNOT_TYPE_FREETEXT				3


#define ANNOT_TYPE_LINE					4

#define ANNOT_TYPE_SQUARE				5

#define ANNOT_TYPE_CIRCLE				6

#define ANNOT_TYPE_POLYGON				7

#define ANNOT_TYPE_POLYLINE				8

#define ANNOT_TYPE_INK					9



#define ANNOT_TYPE_HIGHLIGHT			10

#define ANNOT_TYPE_UNDERLINE			11

#define ANNOT_TYPE_SQUIGGLY				12

#define ANNOT_TYPE_STRIKEOUT			13

#define ANNOT_TYPE_CARET				14

#define ANNOT_TYPE_STAMP				15

#define ANNOT_TYPE_POPUP				16

#define ANNOT_TYPE_FILLATTACHMENT		17

#define ANNOT_TYPE_SOUND				18

#define ANNOT_TYPE_MOVIE				19

#define ANNOT_TYPE_WIDGET				20

#define ANNOT_TYPE_SCREEN				21

#define ANNOT_TYPE_PRINTMARK			22

#define ANNOT_TYPE_TRAPNET				23

#define ANNOT_TYPE_WATERMARK			24

#define ANNOT_TYPE_3D					25

#define ANNOT_TYPE_REPLACE				26

#define ANNOT_TYPE_HILIGHTAREA			27

#define ANNOT_TYPE_TEXTBOX				28

#define ANNOT_TYPE_APK					29

#define ANNOT_TYPE_REDACT				30

#define ANNOT_TYPE_RICHMEDIA			31









#define ANNOT_BORDER_NONE		0

#define ANNOT_BORDER_SOLID		1

#define ANNOT_BORDER_BEVELED	2

#define ANNOT_BORDER_INSET		3

#define ANNOT_BORDER_UNDERLINE	4

#define ANNOT_BORDER_DASH		5





 

#define ANNOT_BORDER_EFFECT_NORMAL	0

#define ANNOT_BORDER_EFFECT_CLOUDY	1

#define ANNOT_BORDER_EFFECT_INK    2





 

#define ANNOT_LINE_ENDINGSTYLE_NONE 		0

#define ANNOT_LINE_ENDINGSTYLE_SQUARE 		1

#define ANNOT_LINE_ENDINGSTYLE_CIRCLE 		2

#define ANNOT_LINE_ENDINGSTYLE_DIAMOND 		3

#define ANNOT_LINE_ENDINGSTYLE_OPENARROW 	4

#define ANNOT_LINE_ENDINGSTYLE_CLOSEDARROW 	5

#define ANNOT_LINE_ENDINGSTYLE_BUTT 		6

#define ANNOT_LINE_ENDINGSTYLE_ROPENARROPW 	7

#define ANNOT_LINE_ENDINGSTYLE_RCLOSEDARROW 8

#define ANNOT_LINE_ENDINGSTYLE_SLASH 		9
	




 

#define LINK_UNKNOW		-1

#define LINK_DEST		0

#define LINK_URI		1

#define LINKE_FILEPATH	2





 

#define ANNOT_APPEARANCE_NORMAL		0

#define ANNOT_APPEARANCE_ROLLOVER	1

#define ANNOT_APPEARANCE_DOWN		2





 





#define ANNOT_FLAG_INVISIBLE		1



#define ANNOT_FLAG_HIDDEN			2



#define ANNOT_FLAG_PRINT			4
 


#define ANNOT_FLAG_NOZOOM			8



#define ANNOT_FLAG_NOROTATE			0x10



#define ANNOT_FLAG_NOVIEW			0x20
 


#define ANNOT_FLAG_READONLY			0x40



#define ANNOT_FLAG_LOCKED			0x80



#define ANNOT_FLAG_TOGGLENOVIEW		0x100







#define ANNOT_HIGHLIHT_NONE			0

#define ANNOT_HIGHLIHT_INVERT		1

#define ANNOT_HIGHLIHT_OUTLINE		2

#define ANNOT_HIGHLIHT_PUSH			3


class IPDF_WindowsDevice;
struct RENDER_OPTION;


typedef void* ANNNOT_HANDLER;





class IPDF_AnnotList
{
public:
	
	virtual void Release() = 0;

	








	virtual void DisplayAnnots(IPDF_Page* page, IPDF_DIBitmap* bitmap, IPDF_Matrix* matrix, int showwidget) = 0;

	










	virtual void SetFixedIconParams(int nFixedIconType, float sx, float sy, int nRotate) = 0;

	






	virtual void GetAnnotMatrix(const IPDF_Annot* annot, const IPDF_Matrix* user2device_matrix, IPDF_Matrix* out_matrix) const = 0;
	
	virtual int Count() = 0;

	





	virtual IPDF_Annot* GetAnnot(int index) = 0;
	





	virtual int GetIndex(IPDF_Annot* pAnnot) = 0;
	
	virtual void RemoveAll() = 0;
	




	virtual void RemoveAnnot(IPDF_Annot* pAnnot) = 0;

	





	virtual void RemoveAnnotByAnnotHandler(ANNNOT_HANDLER hander) = 0;

	





	virtual IPDF_Annot* GetAnnotAt(const PDSDK_FloatPoint& point) = 0;
	





	virtual IPDF_Annot* GetAnnotByAnnotHandler(ANNNOT_HANDLER hander) = 0;
	






	virtual void SetDrawingDPI(int x, int y) = 0;

	




	virtual IPDF_Annot* AddAnnot(int annot_type) = 0;

	





	virtual IPDF_Annot* AddAnnotByHandler(int insert_at, ANNNOT_HANDLER annot_handler) = 0;

	




	virtual void AddAnnot(IPDF_Annot* pAnnot) = 0;
	
	virtual int IsFixedIcon() = 0;
};





 

#define ANNOT_SUBTYPE_ARROW			1

#define ANNOT_SUBTYPE_LINKDEST		2

#define ANNOT_SUBTYPE_LINKURI		3

#define ANNOT_SUBTYPE_LINKFILPATH	4

#define ANNOT_SUBTYPE_MARKPEN		5

#define ANNOT_SUBTYPE_AREAHILIGHT	6

#define ANNOT_SUBTYPE_TEXTBOX		7






class IPDF_Annot
{
public:
	
	virtual void Release() = 0;
	



	virtual int GetType() = 0;
	



	virtual int GetSubType() = 0;

	



	virtual void SetSubType(int sub_type) = 0;

	



	virtual int GetFlags() = 0;

	



	virtual void SetFlags(int flags) = 0;

	



	virtual ANNNOT_HANDLER GetAnnotHandler() = 0;

	



	virtual PDSDK_FloatRect GetRect() = 0;

	
	virtual bool IsSignatureWidget() { return false; }

	
	virtual const wchar_t* GetFieldName() { return L""; }

	




	virtual void SetRect(PDSDK_FloatRect* rect) = 0;

	




	virtual void Move(float dx, float dy) = 0;

	






	virtual void DrawAnnot(IPDF_Page* page, IPDF_DIBitmap* bitmap, IPDF_Matrix* matrix, int nAppearenceMode) = 0;
	
	








	virtual int DrawInContext(const IPDF_Page* page, const IPDF_RenderContext* pContext,
		const IPDF_Matrix* pUser2Device, int mode) = 0;
#ifdef _WIN32
	









	virtual int DrawAnnot(const IPDF_Page* page, const IPDF_WindowsDevice* pDevice, const IPDF_Matrix* matrix, int nAppearenceMode, const RENDER_OPTION* opts) = 0;
#endif
	



	virtual int GetLineStartingStyle() = 0;

	



	virtual void SetLineStartingStyle(int style) = 0;

	



	virtual int GetLineEndingStyle() = 0;

	



	virtual void SetLineEndingStyle(int style) = 0;

	


















	virtual int SetPoints(PDSDK_FloatPoint* points_array[], int point_count, int subType = 0) = 0;

	
	




	virtual int GetPointsCount() = 0;
	
	







	virtual int GetPoints(PDSDK_FloatPoint* points_array[], int array_length) = 0;

	




	virtual void GenerateAppearance() = 0;

	





	virtual const char* GetAnnotName() = 0;

	




	virtual void SetAnnotName(const char* name) = 0;

	





	virtual const char* GetDate(int creat_or_modify) = 0;

	






	virtual void SetDate(const char* date, int creat_or_modify) = 0;

	




	virtual const wchar_t* GetAuthor() = 0;

	





	virtual void SetAuthor(const wchar_t* author) = 0;
	





	virtual void SetAuthor(const char* author_utf8) = 0;

	




	virtual const wchar_t* GetSubject() = 0;

	





	virtual void SetSubject(const wchar_t* subject) = 0;
	





	virtual void SetSubject(const char* subject_utf8) = 0;

	





	virtual int DoEraser(const PDSDK_FloatRect& rect) = 0;

	





	virtual int IsInkPointsInRect(const PDSDK_FloatRect& rect) = 0;

	





	virtual void ScaleToRect(const PDSDK_FloatRect& dest_rect) = 0;

	






	virtual void AppendInkPoints(PDSDK_FloatPoint* points_array[], int point_count) = 0;

	





	virtual int CountInkPointsSegment() = 0;

	






	virtual int CountInkSegPoints(int iSeg) = 0;

	








	virtual int GetInkPointsSegmnet(int iSeg, PDSDK_FloatPoint* points_array[], int array_length) = 0;

	







	virtual int GetInkSegPathData(int iSeg, IPDF_PathData* path_data) = 0;
	
	






	virtual int GetColor(unsigned int& rgb) = 0;

	





	virtual void SetColor(unsigned int rgb) = 0;

	






	virtual int GetFillColor(unsigned int& rgb) = 0;

	





	virtual void SetFillColor(unsigned int rgb) = 0;

	





	virtual float GetOpacity() = 0;

	





	virtual void SetOpacity(float op) = 0;

	





	virtual int GetBorderWidth() = 0;

	





	virtual void SetBorderWidth(int width) = 0;

	





	virtual int GetBorderStyle() = 0;

	





	virtual void SetBorderStyle(int style) = 0;

	


	virtual void SetMeasureType(int type) = 0;
	virtual int GetMeasureType() = 0;

	








	virtual void SetLeaderLine(float ll, float lle) = 0;
	virtual void GetLeaderLine(float& ll, float& lle) = 0;

	


	virtual void SetFreeTextType(int type) = 0;
	virtual int GetFreeTextType() = 0;

	


	virtual void SetCalloutPoint(float x, float y) = 0;
	virtual int GetCalloutPoint(float& x, float& y) = 0;

	



	virtual void SetFreeTextContent_UTF8(const char* content, IPDF_Font* font, float font_size, unsigned int color) = 0;

	








	virtual void SetStampContent_UTF8(const char* text, const char* icon, int shape, int filled, unsigned int color, const char* dynamic) = 0;

	





	virtual IPDF_Annot* GetParent() = 0;

	





	virtual void SetParent(IPDF_Annot* pParent) = 0;

	





	virtual IPDF_Annot* GetPopup() = 0;

	





	virtual void SetPopup(IPDF_Annot* pPopup) = 0;

	





	virtual void SetPopupRect(const PDSDK_FloatRect& rect) = 0;

	





	virtual void GetPopupRect(PDSDK_FloatRect& rect) = 0;

	





	virtual void SetPopupOpen(int bOpen) = 0;

	





	virtual int ContentIsRichText() = 0;

	





	virtual const wchar_t* GetContents() = 0;

	





	virtual const char* GetContents_UTF8() = 0;

	






	virtual void SetContents(const wchar_t* contents, int bRichText) = 0;

	






	virtual void SetContents(const char* contents_utf8, int bRichText) = 0;

	





	virtual ANNNOT_HANDLER GetIRT() = 0;

	





	virtual void SetIRT(IPDF_Annot* pIRTAnnot) = 0;

	





	virtual void GroupWith(IPDF_Annot* pAnnot) = 0;

	
	





	virtual int GetDestination(PDSDK_Dest& dest) = 0;

	





	virtual void SetDestination(const PDSDK_Dest& dest) = 0;

	





	virtual int SetDestination(const wchar_t* dest_name) = 0;

	





	virtual const char* GetURI() = 0;

	





	virtual void SetURI(const char* uri) = 0;

	





	virtual const wchar_t* GetFilePath() = 0;

	





	virtual void SetFilePath(const wchar_t* path) = 0;

	





	virtual void SetFilePath(const char* path_utf8) = 0;

	





	virtual void SetHighlightStyle(int nStyle) = 0;

	







	virtual int IsPointInAnnot(float x, float y) = 0;

	







	virtual IPDF_Paragraph* StartEditText() = 0;
	
	







	virtual int IsPointInEditArea(float x, float y) = 0;
	




	virtual int GetTextRect(PDSDK_FloatRect* rect) { if (!rect) return 0; *rect = GetRect(); return 1; }
	


	virtual void SetTextRect(const PDSDK_FloatRect* rect) { }

	







	virtual void SetPrivateData(const char* key, const char* value) = 0;

	







	virtual int	IsKeyExist(const char* key) = 0;

	






	virtual const char* GetPrivateData(const char* key) = 0;

	






	virtual void SetAnnotID(const char* id) = 0;

	





	virtual const char* GetAnnotID() = 0;
#ifdef _WIN32
	





	virtual iAmd_XmlElement* ToXML() = 0;
#endif

	virtual void UpdateContent(const wchar_t* new_content, IPDF_Font* font,float font_size, unsigned int clr, float left, float top) = 0;
	virtual void UpdateContent_UTF8(const char* new_content, IPDF_Font* font, float font_size, unsigned int clr, float left, float top) = 0;
	virtual void SetAPKData(const IPDF_DIBitmap* bitmap, const unsigned char* apk_data, unsigned long len_data, float left, float bottom, float width, float height) = 0;
	virtual unsigned long GetAPKPointData(const unsigned char* apk_data, unsigned long len_data) = 0;

	virtual void GetBounderyPoints(PDSDK_FloatPoint& pt1, PDSDK_FloatPoint& pt2) = 0;

	




	virtual void* SaveFreeTextState() { return 0; }
	virtual void RestoreFreeTextState(void* pState) {}
};
#ifdef _WIN32
extern "C" PDSDKEXPORT void PDSDK_ReleaseFreeTextState(void* pState);
#else
extern "C" void PDSDK_ReleaseFreeTextState(void* pState);
#endif














#ifdef _WIN32
extern "C" PDSDKEXPORT IPDF_Annot* PDSDK_AddRichMediaAnnot(
	IPDF_AnnotList* pAnnotList, const PDSDK_FloatRect* rect,
	const wchar_t* file_path, const char* mime_type, int is_audio);
#else
extern "C" IPDF_Annot* PDSDK_AddRichMediaAnnot(
	IPDF_AnnotList* pAnnotList, const PDSDK_FloatRect* rect,
	const wchar_t* file_path, const char* mime_type, int is_audio);
#endif











#ifdef _WIN32
extern "C" PDSDKEXPORT int PDSDK_SetRichMediaPoster(
	IPDF_Annot* pAnnot, const IPDF_DIBitmap* bitmap);
#else
extern "C" int PDSDK_SetRichMediaPoster(
	IPDF_Annot* pAnnot, const IPDF_DIBitmap* bitmap);
#endif









#ifdef _WIN32
extern "C" PDSDKEXPORT long long PDSDK_GetRichMediaData(
	ANNNOT_HANDLER annot_handler, unsigned char* buffer, long long length);
#else
extern "C" long long PDSDK_GetRichMediaData(
	ANNNOT_HANDLER annot_handler, unsigned char* buffer, long long length);
#endif











#ifdef _WIN32
extern "C" PDSDKEXPORT int PDSDK_GetRichMediaInfo(
	ANNNOT_HANDLER annot_handler, int* is_audio, char* ext, int ext_capacity);
#else
extern "C" int PDSDK_GetRichMediaInfo(
	ANNNOT_HANDLER annot_handler, int* is_audio, char* ext, int ext_capacity);
#endif
