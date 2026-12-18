#pragma once





 
typedef void* IPDF_SDK;


typedef void* PDF_PageHandler;

class IPDF_FileStream;
class IPDF_Document;
class IPDF_Matrix;
class IPDF_DIBitmap;
class IPDF_Combinner;
class IPDF_RenderContext;
class IPDF_ProgressiveRenderer;
class IPDF_Viewer;
class IPDF_FxgeDevice;
class IPDF_WindowsDevice;
class IPDF_Creator;
class IPDF_LogicalStructAnalyser;
class IPDF_AndroidFontEnum;
class IPDF_ParaUndoItem;
class iAmd_XmlElement;
class IPDF_PathData;
class IPDF_Paragraph;
class IPDF_PageObject;
class IPDF_Page;
class IPDF_Annot;
class IPDF_SystemCallbacks;
class IPDF_Signer;
class IPDF_AttachmentMgr;
class IPDF_FapiaoRecgnizer;
class IPDF_PhotoBookCreator;



 


#define DIB_RGB	 	0

#define DIB_RGBA 	1

#define DIB_ARGB 	2

#define DIB_RGB32 	3



#ifdef _WIN32
#define PDSDKEXPORT __declspec(dllexport)







extern "C" PDSDKEXPORT int _stdcall PDF_LoadSDK(const char* license);





extern "C" PDSDKEXPORT void PDF_UnLoadSDK();






extern "C" PDSDKEXPORT void PDSDK_SetExtFontMapper(const char* font_folder);






extern "C" PDSDKEXPORT void PDSDK_SetSysCallbacks(IPDF_SystemCallbacks* pSysCallbacks);







extern "C" PDSDKEXPORT void PDSDK_SetLogPath(const char* logfile);






extern "C" PDSDKEXPORT void PDSDK_Log(const char* log);









extern "C" PDSDKEXPORT IPDF_Document* PDSDK_NewDocument();







extern "C" PDSDKEXPORT void PDSDK_ReleaseDocument(IPDF_Document* doc);


















extern "C" PDSDKEXPORT IPDF_Matrix* PDSDK_NewMatrix(float a = 1.f, float b = 0.f, float c = 0.f, float d = 1.f, float e = 0.f, float f = 0.f);









extern "C" PDSDKEXPORT IPDF_DIBitmap* PDSDK_NewDIBitmap(int format, int width, int height);







extern "C" PDSDKEXPORT IPDF_DIBitmap* PDSDK_LoadDIBitmap(const wchar_t* img_file);






extern "C" PDSDKEXPORT IPDF_Combinner* PDSDK_NewPDFCombinner();






extern "C" PDSDKEXPORT IPDF_RenderContext* PDSDK_NewRenderContext();






extern "C" PDSDKEXPORT IPDF_ProgressiveRenderer* PDSDK_NewProgressiveRenderer();






extern "C" PDSDKEXPORT IPDF_Creator* PDSDK_NewCreator();






extern "C" PDSDKEXPORT IPDF_Viewer* PDSDK_NewViewer();






extern "C" PDSDKEXPORT IPDF_FxgeDevice* PDSDK_CreateFxgeDevice();






extern "C" PDSDKEXPORT IPDF_WindowsDevice* PDSDK_CreateWindowsDevice();






extern "C" PDSDKEXPORT IPDF_LogicalStructAnalyser* PDSDK_CreateLogicalStructAnalyser();







extern "C" PDSDKEXPORT IPDF_ParaUndoItem* PDSDK_CreateParaUndoItem(int type);











extern "C" PDSDKEXPORT iAmd_XmlElement* PDSDK_ParseXmlFromBuf(const void* pBuffer, unsigned int size);








extern "C" PDSDKEXPORT iAmd_XmlElement* PDSDK_NewXmlElement(const char* space, const char* tag_name);







extern "C" PDSDKEXPORT IPDF_AndroidFontEnum* PDSDK_NewAndroidFontEnum();










extern "C" PDSDKEXPORT IPDF_PageObject* PDSDK_NewPageObjectFromXML(iAmd_XmlElement* pElement, IPDF_Page* pPage, float xPos, float yPos);








extern "C" PDSDKEXPORT IPDF_Annot* PDSDK_NewAnnotFromXML(iAmd_XmlElement* pElement, IPDF_Document* doc);







extern "C" PDSDKEXPORT PDF_PageHandler PDSDK_ClonePageHandler(PDF_PageHandler page_handler);







extern "C" PDSDKEXPORT void PDSDK_DestroyPageHandlerClone(PDF_PageHandler page_handler);








extern "C" PDSDKEXPORT void PDSDK_CopyPageHandler(PDF_PageHandler dest_page_handler, PDF_PageHandler src);








extern "C" PDSDKEXPORT IPDF_Signer* PDSDK_CreateSigner();









extern "C" PDSDKEXPORT void PDSDK_ArcFourCryptBlock(unsigned char* data, unsigned int size, unsigned char* const key, unsigned int keylen);






extern  "C" PDSDKEXPORT void PDSDK_MD5(const unsigned char* input, unsigned int input_len, unsigned char digest[16]);






extern  "C" PDSDKEXPORT void PDSDK_SHA256(const unsigned char* input, unsigned int input_len, unsigned char digest[32]);














extern  "C" PDSDKEXPORT void PDSDK_AESEncrypt(void* context,
	unsigned int blocklen, const unsigned char* key, unsigned int keylen, const unsigned char* iv,
	unsigned char* dest, const unsigned char* src, unsigned int size);














extern  "C" PDSDKEXPORT void PDSDK_AESDecrypt(void* context,
	unsigned int blocklen, const unsigned char* key, unsigned int keylen, const unsigned char* iv,
	unsigned char* dest, const unsigned char* src, unsigned int size);


extern "C" PDSDKEXPORT IPDF_AttachmentMgr* PDSDK_CreateAttachmentMgr(IPDF_Document* doc);
extern "C" PDSDKEXPORT IPDF_FapiaoRecgnizer* PDSDK_CreateFapiaoRecg();
extern  "C" PDSDKEXPORT IPDF_PhotoBookCreator* PDSDK_CreatePhotoBookCreator();
#else
extern "C" int PDF_LoadSDK(const char* license);
extern "C" void PDF_UnLoadSDK();
extern "C" void PDSDK_SetExtFontMapper(const char* font_folder);
extern "C" void PDSDK_SetLogPath(const char* logfile);
extern "C" void PDSDK_Log(const char* log);
extern "C" IPDF_Document* PDSDK_NewDocument();
extern "C" void PDSDK_ReleaseDocument(IPDF_Document* doc);
extern "C" IPDF_Matrix* PDSDK_NewMatrix(float a = 1.f, float b = 0.f, float c = 0.f, float d = 1.f, float e = 0.f, float f = 0.f);
extern "C" IPDF_DIBitmap* PDSDK_NewDIBitmap(int format, int width, int height);
extern "C" IPDF_Combinner* PDSDK_NewPDFCombinner();
extern "C" IPDF_RenderContext* PDSDK_NewRenderContext();
extern "C" IPDF_ProgressiveRenderer* PDSDK_NewProgressiveRenderer();
extern "C" IPDF_Creator* PDSDK_NewCreator();
extern "C" IPDF_LogicalStructAnalyser* PDSDK_CreateLogicalStructAnalyser();






extern "C" IPDF_AndroidFontEnum* PDSDK_NewAndroidFontEnum();
extern "C" IPDF_ParaUndoItem* PDSDK_CreateParaUndoItem(int type);
extern "C" IPDF_PathData* PDSDK_NewPathData();



extern "C" IPDF_Signer* PDSDK_CreateSigner();
#endif




struct PDSDK_Point{
	
	int x;

	
	int y;
};




struct PDSDK_FloatPoint{
	
	float x;

	
	float y;
};







struct PDSDK_Rect {
	
	int			left;
	
	int			top;
	
	int			right;
	
	int			bottom;

	


	PDSDK_Rect() {
		left = bottom = right = top = 0;
	}

	







	PDSDK_Rect(int l, int t, int r, int b) {
		left = l; bottom = b; right = r; top = t;
	}

	




	int Width() {
		return right - left;
	}
	




	int Height() {
		return bottom - top;
	}
	


	void Normalize()
	{
		int temp;
		if (left > right) {
			temp = left;
			left = right;
			right = temp;
		}
		if (top > bottom) {
			temp = top;
			top = bottom;
			bottom = temp;
		}
	}
	






	int IsPointIn(int x, int y) {
		return (x >= left && x <= right && y >= top && y <= bottom);
	}
};






struct PDSDK_FloatRect {
	
	float left;
	
	float bottom;
	
	float right;
	
	float top;

	


	PDSDK_FloatRect() {
		left = bottom = right = top = 0;
	}

	







	PDSDK_FloatRect(float l, float b, float r, float t) {
		left = l; bottom = b; right = r; top = t;
	}

	
	float Width() {
		return right - left;
	}
	
	float Height() {
		return top - bottom;
	}

	


	void Normalize()
	{
		float temp;
		if (left > right) {
			temp = left;
			left = right;
			right = temp;
		}
		if (bottom > top) {
			temp = top;
			top = bottom;
			bottom = temp;
		}
	}
	






	int IsPointIn(float x, float y) {
		return (x >= left && x <= right && y >= bottom && y <= top);
	}
};









struct PDSDK_FloatBox {
	
	float left_bottom_x;
	
	float left_bottom_y;

	
	float right_bottom_x;
	
	float right_bottom_y;

	
	float right_top_x;
	
	float right_top_y;

	
	float left_top_x;

	
	float left_top_y;
};










 







#define PDF_ZOOM_XYZ					1

 




#define PDF_ZOOM_FITPAGE				2






#define PDF_ZOOM_FITHORZ				3






#define PDF_ZOOM_FITVERT				4

 




#define PDF_ZOOM_FITRECT				5





#define PDF_ZOOM_FITBBOX				6






#define PDF_ZOOM_FITBHORZ				7






#define PDF_ZOOM_FITBVERT				8



struct PDSDK_Dest {
	
	int page_index;
	
	int zoom_mode;
	
	float dest[4];
};












class IPDF_Matrix
{
public:
	
	virtual void Release() = 0;
	
	









	virtual void Set(float a, float b, float c, float d, float e, float f) = 0;

	
	virtual float GetA() = 0;
	
	virtual float GetB() = 0;
	
	virtual float GetC() = 0;
	
	virtual float GetD() = 0;
	
	virtual float GetE() = 0;
	
	virtual float GetF() = 0;
	
	






	virtual void Scale(float sx, float sy, int bPrepended = 0) = 0;

	





	virtual void Rotate(float radian, int bPrepended) = 0;

	







	virtual void RotateAt(float radian, float dx, float dy, int bPrepended) = 0;

	




	virtual void TransformPoint(PDSDK_FloatPoint* point) = 0;

	




	virtual void TransformPoint(PDSDK_Point* point) = 0;

	





	virtual void TransformRect(PDSDK_FloatRect* rect) = 0;

	





	virtual void TransformRect(PDSDK_Rect* rect) = 0;

	





	virtual void TransformBox(PDSDK_FloatBox* box) = 0;

	





	virtual void MatchRect(const PDSDK_FloatRect* dest_rect, const PDSDK_FloatRect* src_rect) = 0;
	
	





	virtual void Concat(const IPDF_Matrix* matrix, int bPrepended = 0) = 0;

	





	virtual void ConcatInverse(const IPDF_Matrix* matrix, int bPrepended = 0) = 0;

	




	virtual void SetReverse(const IPDF_Matrix* src_matrix) = 0;
	
	






	virtual void Translate(float x, float y, int bPrepended = 0) = 0;
};




#define COLOR_MAKERGB(r, g, b)  ((r) | ((g) << 8) | ((b) << 16))


#define COLOR_GetRValue(rgb) ((rgb) & 0xff)


#define COLOR_GetGValue(rgb) (((rgb) >> 8) & 0xff)


#define COLOR_GetBValue(rgb) (((rgb) >> 16) & 0xff)



#define COLOR_ARGB_MAKE(a,r,g,b) (((unsigned int)(a) << 24) | ((r) << 16) | ((g) << 8) | (b))


#define COLOR_ARGB_A(argb) ((unsigned char)((argb) >> 24))


#define COLOR_ARGB_R(argb) ((unsigned char)((argb) >> 16))


#define COLOR_ARGB_G(argb) ((unsigned char)((argb) >> 8))


#define COLOR_ARGB_B(argb) ((unsigned char)(argb))






 




#define DIB_BLEND_NORMAL			0

 



#define DIB_BLEND_MULTIPLY			1





#define DIB_BLEND_SCREEN			2





#define DIB_BLEND_OVERLAY			3

 



#define DIB_BLEND_DARKEN			4





#define DIB_BLEND_LIGHTEN			5





#define DIB_BLEND_COLORDODGE		6





#define DIB_BLEND_COLORBURN			7





#define DIB_BLEND_UNSUPPORTED		-1







class IPDF_DIBitmap
{
public:
	
	virtual void Release() = 0;

	




	virtual IPDF_DIBitmap* Clone() = 0;

	




	virtual void Clear(unsigned int clr) = 0;
	


	 

	 
	virtual int GetWidth() = 0;
	
	virtual int GetHeight() = 0;

	




	virtual int GetBpp() = 0;

	
	virtual unsigned int GetPitch() = 0;

	




	virtual unsigned char* GetPixels() = 0;
	

	











	virtual int	CompositeBitmap(int dest_left, int dest_top, int width, int height,
		const IPDF_DIBitmap* src_bitmap, int src_left, int src_top,
		int blend_type = DIB_BLEND_NORMAL) = 0;

	





	virtual void StretchTo(int dest_width, int dest_height) = 0;

	





	virtual void SetPixel(int x, int y, unsigned int color) = 0;

	





	virtual void CopyBuffer(unsigned char* pOtherBuf, unsigned int len) = 0;
	
};




 
#define PDSDK_FONT_FIXED_PITCH				0x01
#define PDSDK_FONT_SERIF					0x02
#define PDSDK_FONT_SYMBOLIC					0x04
#define PDSDK_FONT_SCRIPT					0x08
#define PDSDK_FONT_ITALIC					0x40
#define PDSDK_FONT_BOLD						0x40000







 
#define PDSDK_FONT_CIDFONT_CHARSET			0x100000
#define PDSDK_FONT_ANSI_CHARSET				0
#define PDSDK_FONT_DEFAULT_CHARSET			1
#define PDSDK_FONT_SYMBOL_CHARSET			2
#define PDSDK_FONT_SHIFTJIS_CHARSET			128 
#define PDSDK_FONT_HANGEUL_CHARSET			129 
#define PDSDK_FONT_GB2312_CHARSET			134 
#define PDSDK_FONT_CHINESEBIG5_CHARSET		136 
#define PDSDK_FONT_THAI_CHARSET				222 
#define PDSDK_FONT_EASTEUROPE_CHARSET		238 
#define PDSDK_FONT_RUSSIAN_CHARSET			204 
#define PDSDK_FONT_GREEK_CHARSET			161 
#define PDSDK_FONT_TURKISH_CHARSET			162 
#define PDSDK_FONT_VIETNAMESE_CHARSET		163 
#define PDSDK_FONT_HEBREW_CHARSET			177 
#define PDSDK_FONT_ARABIC_CHARSET			178 
#define PDSDK_FONT_BALTIC_CHARSET			186 





 
#define PDSDK_FONT_FF_FIXEDPITCH	1
#define PDSDK_FONT_FF_ROMAN			(1<<4)
#define PDSDK_FONT_FF_SCRIPT		(4<<4)
#define PDSDK_FONT_FW_NORMAL		400
#define PDSDK_FONT_FW_BOLD			700





 


#define PDSDK_FONT_TYPE1			1

#define PDSDK_FONT_TRUETYPE			2

#define PDSDK_FONT_TYPE3			3

#define PDSDK_FONT_CIDFONT			4





 


#define PDSDK_CIDSET_UNKNOWN		0

#define PDSDK_CIDSET_GB1			1

#define PDSDK_CIDSET_CNS1			2

#define PDSDK_CIDSET_JAPAN1			3

#define PDSDK_CIDSET_KOREA1			4

#define PDSDK_CIDSET_UNICODE		5





 


#define PDSDK_FONT_FIXEDPITCH		1

#define PDSDK_FONT_SERIF			2

#define PDSDK_FONT_SYMBOLIC			4

#define PDSDK_FONT_SCRIPT			8

#define PDSDK_FONT_NONSYMBOLIC		32

#define PDSDK_FONT_ITALIC			64

#define PDSDK_FONT_ALLCAP			0x10000

#define PDSDK_FONT_SMALLCAP			0x20000

#define PDSDK_FONT_FORCEBOLD		0x40000

#define PDSDK_FONT_USEEXTERNATTR	0x80000



class IPDF_Font
{
public:
	





	virtual int GetType() = 0;
	
	virtual int GetFlag() = 0;
	




	virtual int IsEmbbedded() = 0; 

	





	virtual int GetCharset() = 0;

	




	virtual int IsItalic() = 0; 

	




	virtual int IsBold() = 0; 

	




	virtual int IsVertical() = 0; 

	




	virtual int Equal(IPDF_Font* other) = 0;

	




	virtual int IsCharExist(wchar_t ch) = 0;
	
	virtual const wchar_t* GetFamilyName() = 0; 

	
	virtual const wchar_t* GetFaceName() = 0; 

	
	virtual const wchar_t* GetBaseFont() = 0; 

	
	virtual const char* GetBaseFont_UTF8() = 0;
	
	virtual float GetFontHeight(float font_size) = 0;

	





	virtual float GetCharWidthF(unsigned long charcode) = 0;

	





	virtual IPDF_Font* FindSubstFont(int charset) = 0;
};

#define NEEDTOPAUSE_NO	0
#define NEEDTOPAUSE_YES	1





class IPDF_Pause
{
public:
	




    virtual int	NeedToPause() = 0;
};




class IPDF_Progress
{
public:
	




	virtual int IsCancel() = 0;

	






	virtual void SetRange(float min, float max) = 0;

	





	virtual void SetCurPos(float pos) = 0;
};

class IPDF_SystemCallbacks {
public :
	virtual const wchar_t* GetTempFolder(const wchar_t* szMyFolder) = 0;
	virtual const char* GetTempFolder_UTF8(const char* szMyFolder) = 0;
	virtual const wchar_t* GetTempFile(const wchar_t* szTempPath, const wchar_t* szPrefix, unsigned int nUnique) = 0;
	virtual const char* GetTempFile(const char* szTempPath, const char* szPrefix, unsigned int nUnique) = 0;
};

#define PDSDK_PT_LINETO				0x02
#define PDSDK_PT_BEZIERTO			0x04
#define PDSDK_PT_MOVETO				0x06
#define PDSDK_PT_TYPE				0x06
#define PDSDK_FILL_ALTERNATE		1
#define PDSDK_FILL_WINDING			2
typedef struct {
	float			m_PointX;
	float			m_PointY;
	int				m_Flag;
} PDSK_PATHPOINT;

struct PDSDK_PathData {
	int					m_PointCount;
	PDSK_PATHPOINT*		m_pPoints;
	int					m_FillType;
	int					m_bStroke;

	IPDF_Matrix*	m_pMatrix;
};





 


#define PDF_CARET_LEFT			-1

#define PDF_CARET_RIGHT			1

#define PDF_CARET_UP			-2

#define PDF_CARET_DOWN			2


