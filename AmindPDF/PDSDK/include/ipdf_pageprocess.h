#pragma once

class IPDF_Font;
class IPDF_Document;
class IPDF_Page;
class IPDF_Progress;
class IPDF_DIBitmap;
struct PDSDK_FloatRect;





 


#define PAGEART_ELEMENT_TYPE_UNKNOW				-1

#define PAGEART_ELEMENT_TYPE_BACKGROUND			0

#define PAGEART_ELEMENT_TYPE_WATERMARK			1

#define PAGEART_ELEMENT_TYPE_HEADERANDFOOTER	2

#define PAGEART_ELEMENT_TYPE_BATES				3






 


#define PAGEARTS_SOURCETYPE_UNKNOWN -1


#define PAGEARTS_SOURCETYPE_TEXT	0

#define PAGEARTS_SOURCETYPE_PATH	1

#define PAGEARTS_SOURCETYPE_PDF		2

#define PAGEARTS_SOURCETYPE_IMGAGE	3






 


#define UNIT_INCHES 		0

#define UNIT_PERCENT 		1

#define UNIT_CENTIMETERS 	2

#define UNIT_MILLIMETERS 	3

#define UNIT_PICAS		 	4

#define UNIT_POINTS		 	5






 


#define PAGEARTS_ALIGTN_TOP 	0

#define PAGEARTS_ALIGTN_VCENTER	1

#define PAGEARTS_ALIGTN_BOTTOM	2

#define PAGEARTS_ALIGTN_LEFT 	3

#define PAGEARTS_ALIGTN_HCENTER	4

#define PAGEARTS_ALIGTN_RIGHT	5






 


#define PAGEARTS_ALIGTN_HF_LEFT		0

#define PAGEARTS_ALIGTN_HF_CENTER	1

#define PAGEARTS_ALIGTN_HF_RIGTH	2






 

#define DATEFORMAT_TYPE_SLASH_MD			0 
#define DATEFORMAT_TYPE_SLASH_MDYY			1 
#define DATEFORMAT_TYPE_SLASH_MDYYYY		2 
#define DATEFORMAT_TYPE_SLASH_MMDDYY		3 
#define DATEFORMAT_TYPE_SLASH_MMDDYYYY		4 
#define DATEFORMAT_TYPE_SLASH_DMYY			5 
#define DATEFORMAT_TYPE_SLASH_DMYYYY		6 
#define DATEFORMAT_TYPE_SLASH_DDMMYY		7 
#define DATEFORMAT_TYPE_SLASH_DDMMYYYY		8 
#define DATEFORMAT_TYPE_SLASH_MMYY			9 
#define DATEFORMAT_TYPE_SLASH_MMYYYY		10 
#define DATEFORMAT_TYPE_DOT_MDYY			11 
#define DATEFORMAT_TYPE_DOT_MDYYYY			12 
#define DATEFORMAT_TYPE_DOT_MMDDYY			13 
#define DATEFORMAT_TYPE_DOT_MMDDYYYY		14 
#define DATEFORMAT_TYPE_DOT_MMYY			15 
#define DATEFORMAT_TYPE_DOT_DMYYYY			16 
#define DATEFORMAT_TYPE_DOT_DDMMYY			17 
#define DATEFORMAT_TYPE_DOT_DDMMYYYY		18 
#define DATEFORMAT_TYPE_LINE_YYMMDD			19 
#define DATEFORMAT_TYPE_LINE_YYYYMMDD		20 






 

#define PAGENUMBERFORMAT_TYPE_NUMBER				0 
#define PAGENUMBERFORMAT_TYPE_NUMBER_OF_COUNT		1 
#define PAGENUMBERFORMAT_TYPE_NUMBER_SLASH_COUNT	2 
#define PAGENUMBERFORMAT_TYPE_PAGE_NUMBER			3 
#define PAGENUMBERFORMAT_TYPE_PAGE_NUMBER_OF_COUNT	4 




class IPDF_PageOrganizer
{
public:
	
	virtual void Release() = 0;

	







	virtual void InsertBlankAt(int page_index, float width, float height) = 0;

	








	virtual void InsertPagesFrom(int insert_at, const IPDF_Document* doc_from, int* pages_from_array, int array_len) = 0;

	






	virtual void DeletePages(int start, int page_count) = 0;

	









	virtual void RepalcePages(int start, int page_count, const IPDF_Document* doc_from, int* pages_from_array, int array_len) = 0;

	






	virtual void SwapPages(int page1, int page2) = 0;

	







	virtual void ExtractPages(int* to_extarct_pages_array, int array_len, IPDF_Document* doc_dest) = 0;

	







	virtual void MovePages(int nMoveAt, const unsigned int* to_moved_pages_array, int len_pages_array) = 0;

	






	virtual void RotatePage(int iPage, int nRotateFlag) = 0;

	






	virtual void ResetMediaBox(int iPage, const PDSDK_FloatRect* rect) = 0;

	






	virtual void ResetCropBox(int iPage, const PDSDK_FloatRect* rect) = 0;

};


class IPDF_PageDesigner
{
public:
	
	virtual void Release() = 0;

	
	virtual void SetPreviewMode(int bPrevViewOnly) = 0;
	
	virtual IPDF_Document* GetDocument() = 0;
	
	virtual void ResetDoc(IPDF_Document* pDoc) = 0;
	


	 

	










	virtual void SetFontInfo(int element_type, IPDF_Font* font, const wchar_t* font_face_name, float font_size, int charset, int underline) = 0;

	








	virtual IPDF_Font* GetFontInfo(int element_type, float* font_size, int* charset, int* underline) = 0;

	





	virtual const wchar_t* GetFontName(int element_type) = 0;

	






	virtual void SetFixedPrint(int element_type, int fixed_printin) = 0;

	
	virtual int IsFixedPrint(int element_type) = 0;

	






	virtual void SetBackgroundOrTextColor(int element_type, unsigned int color) = 0;

	





	virtual unsigned int GetColor(int element_type) = 0;

	









	virtual void SetPageRange(int element_type, int start_page, int end_page, int bOddPagesOnly, int bEvenPagesOnly) = 0;

	









	virtual void GetPageRange(int element_type, int* start_page, int* end_page, int* bOddPagesOnly, int* bEvenPagesOnly) = 0;
	
	


	


	 

	










	virtual void SetSource(int element_type, int type, const wchar_t* text_watermark, const wchar_t* file_source, const char* pwd, int page_index) = 0;

	
	virtual const wchar_t* GetWatermarkText() = 0;

	
	virtual int GetSourceType(int element_type) = 0;
	
	virtual const wchar_t* GetSourceFilePath(int element_type) = 0;
	
	virtual int GetSourceIndex(int element_type) = 0;
	
	virtual const char* GetPassword(int element_type) = 0;
	






	virtual void SetSourceIndex(int element_type, int index) = 0;

	











	virtual void SetElementPosition(int element_type, int is_showontop, int unit_type, int align_h, float space_h, int align_v, float space_v) = 0;

	











	virtual void GetElementPosition(int element_type, int* is_showontop, int* unit_type, int* align_h, float* space_h, int* align_v, float* space_v) = 0;

	

	








	virtual void SetBasicSettings(int element_type, float scale, float rotate, float opacity) = 0;

	








	virtual void GetBasicSettings(int element_type, float* scale, float* rotate, float* opacity) = 0;

	







	virtual void SetApperanceSettings(int element_type, int display_screen, int display_printing) = 0;

	







	virtual void GetApperanceSettings(int element_type, int* display_screen, int* display_printing) = 0;

	







	virtual void SetCurDate(int nYear, int nMonth, int nDay) = 0;
	
	


	 

	









	virtual void SetTextMargins(int element_type, float left_margin, float right_margin, float top_margin, float bottom_margin) = 0;

	









	virtual void GetTextMargins(int element_type, float* left_margin, float* right_margin, float* top_margin, float* bottom_margin) = 0;

	






	virtual void SetShrink(int element_type, int shrink) = 0;

	






	virtual void GetShrink(int element_type, int* shrink) = 0;

	






	virtual void SetPageNumberSetting(int start_page_index, int type_pagenumber) = 0;

	





	virtual void SetDateType(int type_date) = 0;

	








	virtual void SetHeaderText(int element_type, const wchar_t* left_text, const wchar_t* center_text, const wchar_t* right_text) = 0;

	








	virtual void SetFooterText(int element_type, const wchar_t* left_text, const wchar_t* center_text, const wchar_t* right_text) = 0;

	
	virtual const wchar_t* GetHeaderText_Left(int element_type) = 0;
	
	virtual const wchar_t* GetHeaderText_Center(int element_type) = 0;
	
	virtual const wchar_t* GetHeaderText_Right(int element_type) = 0;

	
	virtual const wchar_t* GetFooterText_Left(int element_type) = 0;
	
	virtual const wchar_t* GetFooterText_Center(int element_type) = 0;
	
	virtual const wchar_t* GetFooterText_Right(int element_type) = 0;

	

	


	 

	








	virtual void SetBatesNumberingFormat(int digits, long long start_number, const wchar_t* prefix, const wchar_t* suffix) = 0;
	
	virtual int GetBatesNumberingDigits() = 0;
	
	virtual long long GetBatesNumberingStartNumber() = 0;
	
	virtual const wchar_t* GetBatesNumberingPrefix() = 0;
	
	virtual const wchar_t* GetBatesNumberingSuffix() = 0;

	

	






	virtual int IsExistBackground(int page_index, int bLoadSettings = 0) = 0;

	






	virtual int IsExistWatermark(int page_index, int bLoadSettings = 0) = 0;

	






	virtual int IsExistHeaderAndFooter(int page_index, int bLoadSettings = 0) = 0;

	






	virtual int IsExistBates(int page_index, int bLoadSettings = 0) = 0;

	







	virtual int DoInsert(IPDF_Page* page, int page_index, int element_type) = 0;

	







	virtual int DoUpdate(IPDF_Page* page, int page_index, int element_type) = 0;

	






	virtual int DoRemove(IPDF_Page* page, int element_type) = 0;

};


class IPDF_Combinner
{
public:
	
	virtual void Release() = 0;

	







	virtual void SetDeviceDPI(int logx, int logy) = 0;

	









	virtual int StartCombin(const wchar_t* imgfile_or_pdffile, 
		const wchar_t* bookmark_title, const char* password = 0) = 0;

	









	virtual int StartCombin(const char* imgfile_or_pdffile_utf8, 
		const char* bookmark_title_utf8, const char* password = 0) = 0;

	









	virtual int StartCombin(const unsigned short* imgfile_or_pdffile_utf16,
		const unsigned short* bookmark_title_utf16, const char* password = 0) = 0;

	







	virtual int EndCombin(int bBookmark = 1) = 0;

	






	virtual IPDF_Document* GetDestDoc() = 0;

	






	virtual IPDF_Document* TakeDestDoc() = 0;
};