#pragma once
#include "ipdf_base.h"
class IPDF_Page;




 


#define PDFFIND_MATCHCASE      0x00000001

#define PDFFIND_MATCHWHOLEWORD 0x00000002

#define PDFFIND_CONSECUTIVE	0x00000004




typedef struct _PDSDK_CharInfo {
	wchar_t	unicode;		
	float	origin_x;		
	float	origin_y;		
	float	box_left;		
	float	box_top;		
	float	box_right;		
	float	box_bottom;		
	float	font_size;		
	int		flag;			
} PDSDK_CharInfo;


class IPDF_PageText
{
public:
	
	virtual void Release() = 0;

	







	virtual int GetAllText(char* in_out_buf, int* in_out_buflen) = 0;

	







	virtual int GetAllText_Unicode(wchar_t* in_out_buf, int* in_out_buflen) = 0;
	
	




	virtual int ParseText() = 0;

	




	virtual int IsParsed() = 0;
	
	


	

	




	virtual int CountChars() = 0;

	








	virtual int GetCaret(const PDSDK_FloatPoint* point, float xTorelance, float yTorelance) = 0;

	








	virtual int GetCaretPos(int caret, PDSDK_FloatPoint* top, PDSDK_FloatPoint* bottom) = 0;

	







	virtual int GetNextCaret(int caret, int direct) = 0;

	







	virtual const wchar_t* GetSelectedChars(int caret_start, int caret_end) = 0;

	







	virtual const char* GetSelCharUTF8(int caret_start, int caret_end) = 0;

	







	virtual int CountSelectedCharBox(int caret_start, int caret_end) = 0;

	







	virtual int GetSelectedCharBox(int index, PDSDK_FloatRect* rect) = 0;

	






	virtual const wchar_t* GetTextByRect(const PDSDK_FloatRect* rect) = 0;

	






	virtual const char* GetTextByRectUTF8(const PDSDK_FloatRect* rect) = 0;

	
	virtual int GetWordBreak(int caret, int direction) const = 0;

	





	virtual void GetCharInfo(int index, PDSDK_CharInfo* info) = 0;

	

	


	

	








	virtual int FindFirst(const wchar_t* find_what, int find_flag, int start_pos = 0) = 0;

	




	virtual int FindNext() = 0;

	




	virtual int FindPrev() = 0;

	
	virtual int GetCurFindOrder() = 0;

	
	virtual int GetMatchedCount() = 0;

	
	virtual int GetMatchedTextRectCount() = 0;

	






	virtual void GetMatchedTextRect(int index, PDSDK_FloatRect* rect) = 0;

	






	virtual const char* GetTextAbstract(int start, int count) = 0;

	






	virtual const wchar_t* GetTextAbstract_Unicode(int start, int count) = 0;

	

	







	virtual const wchar_t* GetWordAt(int caret, int& iStart, int& iEnd) = 0;
;
};