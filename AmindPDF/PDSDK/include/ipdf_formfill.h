#pragma once
#include "ipdf_base.h"

#ifndef PDSDKEXPORT
#define PDSDKEXPORT
#endif

class IPDF_Document;
class IPDF_Page;
class IPDF_DIBitmap;






#define PDSDK_FORMFIELD_UNKNOWN			0	
#define PDSDK_FORMFIELD_PUSHBUTTON		1	
#define PDSDK_FORMFIELD_CHECKBOX		2	
#define PDSDK_FORMFIELD_RADIOBUTTON		3	
#define PDSDK_FORMFIELD_COMBOBOX		4	
#define PDSDK_FORMFIELD_LISTBOX			5	
#define PDSDK_FORMFIELD_TEXTFIELD		6	







#define PDSDK_FORM_MOD_SHIFT			0x0001
#define PDSDK_FORM_MOD_CONTROL			0x0002
#define PDSDK_FORM_MOD_ALT				0x0004








#define PDSDK_RGB(r, g, b) \
	((unsigned int)((((r) & 0xFF)) | (((g) & 0xFF) << 8) | (((b) & 0xFF) << 16)))





typedef struct _PDSDK_SystemTime
{
	unsigned short wYear;
	unsigned short wMonth;
	unsigned short wDayOfWeek;
	unsigned short wDay;
	unsigned short wHour;
	unsigned short wMinute;
	unsigned short wSecond;
	unsigned short wMilliseconds;
} PDSDK_SystemTime;








typedef struct _PDSDK_FORMFILLINFO
{
	
	int version;

	
	void* pUserData;

	













	void (*Invalidate)(void* pUserData, IPDF_Page* page, double left, double top, double right, double bottom);

	
	void (*OnChange)(void* pUserData);

	



	void (*SetCursor)(void* pUserData, int cursor_type);

	
	PDSDK_SystemTime (*GetLocalTime)(void* pUserData);
} PDSDK_FORMFILLINFO;






















class IPDF_FormFill
{
public:
	
	virtual void Release() = 0;

	



	virtual int CountFormFields() = 0;

	
	virtual void OnAfterLoadPage(IPDF_Page* page) = 0;

	
	virtual void OnBeforeClosePage(IPDF_Page* page) = 0;

	



	virtual int HasFormFieldAtPoint(IPDF_Page* page, double page_x, double page_y) = 0;

	










	virtual int GetDateFieldInfo(IPDF_Page* page, double page_x, double page_y,
		wchar_t* format_out, int format_len,
		wchar_t* value_out, int value_len) = 0;

	



	virtual int SetFieldValueAtPoint(IPDF_Page* page, double page_x, double page_y,
		const wchar_t* value) = 0;

	






	virtual int HasFocusedField() = 0;

	
	virtual int OnMouseMove(IPDF_Page* page, int modifier, double page_x, double page_y) = 0;

	
	virtual int OnLButtonDown(IPDF_Page* page, int modifier, double page_x, double page_y) = 0;

	
	virtual int OnLButtonUp(IPDF_Page* page, int modifier, double page_x, double page_y) = 0;

	
	virtual int OnKeyDown(IPDF_Page* page, int key_code, int modifier) = 0;

	
	virtual int OnKeyUp(IPDF_Page* page, int key_code, int modifier) = 0;

	
	virtual int OnChar(IPDF_Page* page, int char_code, int modifier) = 0;

	
	virtual int ForceToKillFocus() = 0;

	









	virtual void DrawFields(IPDF_Page* page, IPDF_DIBitmap* bitmap, int rotate = 0) = 0;

	











	virtual void DrawFields(IPDF_Page* page, IPDF_DIBitmap* bitmap,
		int left, int top, int width, int height, int rotate) = 0;

	




	virtual void SetHighlightColor(int field_type, unsigned int color) = 0;

	
	virtual void SetHighlightAlpha(unsigned char alpha) = 0;

	
	virtual void RemoveHighlight() = 0;
};










extern "C" PDSDKEXPORT IPDF_FormFill* PDSDK_NewFormFillEnvironment(IPDF_Document* doc, const PDSDK_FORMFILLINFO* info);
