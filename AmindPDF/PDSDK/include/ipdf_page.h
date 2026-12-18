#pragma once
#include "ipdf_base.h"
class IPDF_Document;
class IPDF_Matrix;
class IPDF_PageObject;
class IPDF_Paragraph;
class IPDF_Table;
class IPDF_AnnotList;
class IPDF_PageText;
class IPDF_PageOrgnaizer;
class IPDF_PageDesigner;
class IPDF_Caret;
class IPDF_Font;


typedef void* PDF_PageHandler;


class IPDF_Page
{
public:
	
	virtual void Release() = 0;
	
	




	virtual PDF_PageHandler GetHandler() = 0;

	
	virtual void ParseContent() = 0;
	



	virtual int IsParsed() = 0;
	
	
	virtual float GetWidth() = 0;
	
	virtual float GetHeight() = 0;

	





	virtual void GetMediaBox(PDSDK_FloatRect* box) = 0;

	





	virtual void SetMediaBox(const PDSDK_FloatRect* box) = 0;

	





	virtual void GetCropBox(PDSDK_FloatRect* box) = 0;

	





	virtual void SetCropBox(const PDSDK_FloatRect* box) = 0;

	








	virtual void Crop(float left, float bottom, float width, float height) = 0;

	









	virtual void Rotate(int rotate) = 0;

	




	virtual int GetRotate() = 0;

	










	virtual void GetDisplayMatrix(IPDF_Matrix* out_matrix, int x, int y, int size_x, int size_y, int rotate) = 0;

	
	virtual void GenerateContent() = 0;

	




	virtual int BackgroundAlphaNeeded() = 0;

	





	virtual float GetUnit() = 0;

	
	virtual PDSDK_FloatRect GetPageBBox() = 0;
	
	





	virtual int CountPageObjects() = 0;

	






	virtual IPDF_PageObject* GetPageObject(int index) = 0;

	






	virtual IPDF_PageObject* GetPageObject(const PDSDK_FloatPoint* point) = 0;

	






	virtual int GetZOrder(IPDF_PageObject* pPageObj) = 0;

	






	virtual void AddPageObject(int z_order, IPDF_PageObject* pPageObj) = 0;

	










	virtual IPDF_PageObject* AddText(const wchar_t* text, float xPos, float yPos, IPDF_Font* font, float font_size, unsigned int color) = 0;

	











	virtual IPDF_PageObject* AddImage(const wchar_t* jpg_file, float left, float bottom, 
		float size_x, float size_y, float alpha, PDSDK_PathData* pClipPath = 0) = 0;

	











	virtual IPDF_PageObject* AddImage(const char* jpg_file_utf8, float left, float bottom, float size_x, float size_y, float alpha, PDSDK_PathData* pClipPath = 0) = 0;

	







	virtual IPDF_PageObject* ReplaceImage(IPDF_PageObject* pImgObj, const wchar_t* jpg_file) = 0;

	










	virtual IPDF_PageObject* AddPath(float line_width, unsigned int stroke_color, unsigned int fill_color, float* points, int* point_flag, int point_count) = 0;

	
	virtual void DeletePageObject(IPDF_PageObject* object) = 0;

	






	virtual int DeleteContentObjects(const PDSDK_FloatRect* rects, int rect_count) = 0;

	
	virtual void SendObjToBack(IPDF_PageObject* obj) = 0;

	
	virtual void BringObjToFront(IPDF_PageObject* obj) = 0;

	






	virtual void MovePageObject(IPDF_PageObject* pPageObj, int move_to) = 0;

	
	virtual IPDF_AnnotList* LoadAnnotList() = 0;
	
	
	virtual IPDF_PageText* GetPageText() = 0;


	
	virtual int ExistTrailmark() = 0;
	virtual int AddTrailmark(const wchar_t* trail_tip, IPDF_Font* pFont, float font_size, const char* url, float trail_width, float trail_height) = 0;
	virtual int AddTrailmark(const char* trail_tip_utf8, IPDF_Font* pFont, float font_size, const char* url, float trail_width, float trail_height) = 0;
	virtual int AddTrailmark2(const wchar_t* trail_text, IPDF_Font* pFont, float font_size, const char* url, float scale, unsigned int clrText, float opacity) = 0;
	virtual int AddTrailmark2(const char* trail_text, IPDF_Font* pFont, float font_size, const char* url, float scale, unsigned int clrText, float opacity) = 0;
	virtual int RemoveTrailmark() = 0;
	virtual int PonitInTrailmark(float x, float y) = 0;


	
	virtual int LockPage() = 0;

	
	virtual int UnlockPage() = 0;


	

	





	virtual IPDF_PageObject* AddInvisibleText(const wchar_t* text, float xPos, float yPos,
	                                          IPDF_Font* font, float font_size) = 0;
	virtual IPDF_PageObject* GetPlaceSignature(float x, float y) = 0;
};