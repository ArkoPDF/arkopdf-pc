#pragma once
#include "ipdf_base.h"

class IPDF_Font;
class IPDF_Matrix;
class IPDF_PageObject;
class IPDF_TextObject;
class IPDF_ImageObject;
class IPDF_PathObject;
class IPDF_InlineImages;
class IPDF_FormObject;
class IPDF_ShadingObject;

class IPDF_DIBitmap;



 


#define PDF_PAGEOBJ_TEXT		1

#define PDF_PAGEOBJ_PATH		2

#define PDF_PAGEOBJ_IMAGE		3

#define PDF_PAGEOBJ_SHADING		4

#define PDF_PAGEOBJ_FORM		5

#define PDF_PAGEOBJ_INLINES		6







 

 



#define PDF_PATHFLAG_CLOSE		0x01
  
#define PDF_PATHFLAG_LINETO		0x02

#define PDF_PATHFLAG_BEZIERTO	0x04

#define PDF_PATHFLAG_MOVETO		0x06

#define PDF_PATHFLAG_TYPE		0x06









class IPDF_PageObject
{
public:
	
	virtual int GetType() = 0;
	
	virtual int GetObjID() = 0;
	
	virtual void SetObjID(int nID) = 0;
	
	virtual void GetBBox(PDSDK_FloatRect* box) = 0;
	
	virtual IPDF_TextObject* GetTextObject() = 0;

	
	virtual IPDF_ImageObject* GetImageObject() = 0;

	
	virtual IPDF_PathObject* GetPathObject() = 0;

	
	virtual IPDF_FormObject* GetFormObject() = 0;

	
	virtual IPDF_ShadingObject* GetShadingObject() = 0;
	
	





	virtual unsigned int GetStrokeColor() = 0;

	






	virtual void SetStrokeColor(unsigned int stroke_rgb) = 0;

	





	virtual unsigned int GetFillColor() = 0;

	





	virtual void SetFillColor(unsigned int fill_rgb) = 0;
	
	




	virtual void Transform(IPDF_Matrix* matrix) = 0;

	





	virtual void Offset(float dx, float dy) = 0;

	





	virtual void Rotate(float angle) = 0;
	
	

	






	virtual IPDF_PageObject* Clone() = 0;

	





	virtual int Copy(IPDF_PageObject* pSrcObj) = 0;

	





	virtual void Release() = 0;

#ifdef _WIN32
	
	virtual iAmd_XmlElement* ToXML(const wchar_t* temp_img_file) = 0;
#endif 

	
};

class IPDF_TextObject
{
public:
	






	virtual int GetText(unsigned short* unicode_buf, int buf_len) = 0;

	






	virtual void GetBaseLine(float* x, float* y) = 0;

	





	virtual void SetFont(IPDF_Font* font) = 0;
	






	virtual void SetFontSize(float font_size) = 0;
	







	virtual void SetTextMode(int mode) = 0;

};


class IPDF_ImageObject
{
public:
	




	virtual int GetImgType() = 0; 

	







	virtual int GetImgData(unsigned char* buf, int buf_len) = 0;

	






	virtual int SaveImgAsJpeg(const wchar_t* path) = 0;

	






	virtual int SaveImgAsJpegUTF8(const char* path_utf8) = 0;

	
	virtual void FlipImg_H() = 0;

	
	virtual void FlipImg_V() = 0;

	








	virtual void FitRect(float left, float bottom, float right, float top) = 0;
	
	








	virtual void SetClip(float left, float bottom, float right, float top) = 0;

	
	virtual int GetPixelWidth() = 0;
	
	virtual int GetPixelHeight() = 0;

	








	virtual IPDF_DIBitmap* GetBitmap(int dest_width, int dest_height) = 0;
};





class IPDF_PathObject
{
public:
	
	virtual int GetPathPointCount() = 0;

	







	virtual void GetPathPoint(int index, int* flag, PDSDK_FloatPoint* point) = 0;


	





	virtual int PathIsRect() = 0;
};


class IPDF_FormObject
{
public:
	virtual int GetPageObjCount() = 0;
	virtual IPDF_PageObject* GetPageObj(int index) = 0;
	virtual void DeletePageObj(IPDF_PageObject* obj) = 0;
	virtual IPDF_PageObject* GetPageObjAtPoint(PDSDK_FloatPoint point) = 0;
};