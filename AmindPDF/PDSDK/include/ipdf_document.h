#pragma once

#define _FX_WIN32_DESKTOP_		1
#define _FX_LINUX_DESKTOP_		4
#define _FX_MACOSX_				7
#define _FX_ANDROID_			12
#define _FXM_PLATFORM_WINDOWS_		1
#define _FXM_PLATFORM_LINUX_		2
#define _FXM_PLATFORM_APPLE_		3
#define _FXM_PLATFORM_ANDROID_		4

#if defined(__ANDROID__)
#define _FX_OS_ _FX_ANDROID_
#define _FXM_PLATFORM_ _FXM_PLATFORM_ANDROID_
#elif defined(_WIN32) || defined(_WIN64)
#define _FX_OS_ _FX_WIN32_DESKTOP_
#define _FXM_PLATFORM_ _FXM_PLATFORM_WINDOWS_
#elif defined(__linux__)
#define _FX_OS_ _FX_LINUX_DESKTOP_
#define _FXM_PLATFORM_ _FXM_PLATFORM_LINUX_
#elif defined(__APPLE__)
#include "TargetConditionals.h"
#if (defined(TARGET_OS_IPHONE) && TARGET_OS_IPHONE == 1) || (defined(TARGET_IPHONE_SIMULATOR) && TARGET_IPHONE_SIMULATOR == 1)
#define _FX_OS_ _FX_IOS_
#else
#define _FX_OS_ _FX_MACOSX_
#endif
#define _FXM_PLATFORM_ _FXM_PLATFORM_APPLE_
#endif

#if _FXM_PLATFORM_ == _FXM_PLATFORM_WINDOWS_
#define _CRT_SECURE_NO_WARNINGS
#include <windows.h>
#endif
#if _FXM_PLATFORM_ == _FXM_PLATFORM_APPLE_
#include <libkern/OSAtomic.h>
#if _FX_OS_ == _FX_MACOSX_
#include <Carbon/Carbon.h>
#elif _FX_OS_ == _FX_IOS_
#include <CoreText/CoreText.h>
#include <CoreGraphics/CoreGraphics.h>
#endif
#endif





 

#define PDF_OPEN_ERROR_SUCCESS		0 

#define PDF_OPEN_ERROR_FILE			1 

#define PDF_OPEN_ERROR_FORMAT		2 

#define PDF_OPEN_ERROR_PASSWORD		3 

#define PDF_OPEN_ERROR_HANDLER		4 

#define PDF_OPEN_ERROR_CERT			5 



#define USER_PERM_PRINT			0x0004
#define USER_PERM_MODIFY		0x0008
#define USER_PERM_EXTRACT		0x0010
#define USER_PERM_ANNOT_FORM	0x0020
#define USER_PERM_FILL_FORM		0x0100
#define USER_PERM_EXTRACT_ACCESS	0x0200
#define USER_PERM_ASSEMBLE			0x0400
#define USER_PERM_PRINT_HIGH		0x0800


#define ENCRYPT_CIPHER_NONE	0
#define ENCRYPT_CIPHER_RC4	1
#define ENCRYPT_CIPHER_AES	2
#define ENCRYPT_CIPHER_AES2 3




 


#define PDF_ENCODING_BUILTIN		0

#define PDF_ENCODING_WINANSI		1

#define PDF_ENCODING_MACROMAN		2

#define PDF_ENCODING_MACEXPERT		3

#define PDF_ENCODING_STANDARD		4

#define PDF_ENCODING_ADOBE_SYMBOL	5

#define PDF_ENCODING_ZAPFDINGBATS	6

#define PDF_ENCODING_PDFDOC			7

#define PDF_ENCODING_MS_SYMBOL		8

#define PDF_ENCODING_UNICODE		9


class IPDF_Page;
class IPDF_PageOrganizer;
class IPDF_PageDesigner;
class IPDF_Progress;
class IPDF_Pause;
class IPDF_Font;
class IPDF_BookmarkTree;
class IPDF_FolderFontInfo;

typedef void* PDF_PageHandler;


typedef struct _PDSDK_SignatureInfo {
	wchar_t signer_name[256];
	wchar_t time[64];
	wchar_t reason[256];
	wchar_t location[256];
	wchar_t sub_filter[64];
	wchar_t field_name[128];
	int page_index;	
	int is_valid;   
} PDSDK_SignatureInfo;




class IPDF_Document
{
public:
	







	virtual int NewBlankDoc(float page_width, float page_height, int nBlankPages = 1) = 0;

	






	virtual int Open(const wchar_t* pdf_file, int bReParse = 0) = 0;

	






	virtual int Open(const char* pdf_file_utf8, int bReParse = 0) = 0;

	






	virtual int Open(void* data, unsigned int data_len) = 0;

	




	virtual void Close(int bReParse = 0) = 0;

	




	virtual void InputPassword(const char* password) = 0;

	
	virtual int GetPageCount() = 0;

	





	virtual IPDF_Page* GetPage(int page_index) = 0;

	






	virtual void GetPageSizeQuickly(int page_count, float* page_width_array, float* page_height_array) = 0;

	




	virtual IPDF_Page* GetPageByHandler(PDF_PageHandler page_handler) = 0;
	
	




	virtual int CountExistFonts() = 0;

	











	virtual void GetExistFontInfo(int index, wchar_t facename[32], int* isEmbbed, int* type, int* code_type, wchar_t basefont[32], int* base_type) = 0;

	






	virtual IPDF_Font* AddStdFont(const char* face_name, int encoding) = 0; 

	







	virtual IPDF_Font* AddFont(const wchar_t* font_file, int charset, int isVertical = 0) = 0;
	







	virtual IPDF_Font* AddFont(const char* font_file_utf8, int charset, int isVertical = 0) = 0;
#if _FXM_PLATFORM_ == _FXM_PLATFORM_WINDOWS_	

	







	virtual IPDF_Font* AddWinFont(LOGFONTW* pLogFont, int bVert = 0, int bTranslateName = 0) = 0;
	virtual IPDF_Font* AddWinFont(LOGFONTA* pLogFont, int bVert = 0, int bTranslateName = 0) = 0;
#endif
#if _FXM_PLATFORM_ == _FXM_PLATFORM_APPLE_	
	virtual IPDF_Font* AddMacFont(CTFontRef pFont, int bVert, int bTranslateName = 0, int charset_cjk = 0) = 0;
#endif
	






	virtual IPDF_Font* AddFolderFont(IPDF_FolderFontInfo* pFontInfo, int charset) = 0;
	
	












	virtual IPDF_Font* AddFontByFaceName(const char* face_name, int charset, int isVertical = 0) = 0;

	
	virtual int IsOwner() = 0;
	
	virtual unsigned int GetPermission() = 0;

	
	virtual int IsEncrypted() = 0;
	
	virtual int GetEncryptFilterType() = 0;

	







	virtual int CheckPassword(const char* password, int pass_len, int bOwner) = 0;

	virtual int		GetCryptInfo(int& cipher, const unsigned char*& buffer, int& keylen) = 0;
	virtual int		IsMetaDataEncrypted() = 0;
	
	virtual IPDF_PageOrganizer* GetPageOrganizer() = 0;
	
	virtual IPDF_PageDesigner* GetPageDesigner() = 0;
	
	virtual IPDF_BookmarkTree* GetBookmarks() = 0;
	
	
	virtual const char* GetTitle() = 0;
	
	virtual const char* GetAuthor() = 0;
	
	virtual const char* GetCreator() = 0;
	
	virtual const char* GetCreationDate() = 0;
	
	virtual const char* GetModifyDate() = 0;
	
	virtual const char* GetSubject() = 0;
	
	virtual const char* GetProductor() = 0;

	
	virtual int GetSignatureCount() = 0;
	
	virtual int GetSignatureInfo(int index, PDSDK_SignatureInfo* info) = 0;
	


	virtual int GetSignatureData(int index, unsigned char** data, unsigned long* data_len,
	                             char** contents, int* contents_len) = 0;
	
	virtual void FreeSignatureData(unsigned char* data, char* contents) = 0;

	





	virtual void SetTitle(const char* title) = 0;

	





	virtual void SetAuthor(const char* author) = 0;

	





	virtual void SetCreator(const char* creator) = 0;

	





	virtual void SetCreationDate(const char* date) = 0;

	





	virtual void SetModifyDate(const char* date) = 0;

	





	virtual void SetSubject(const char* subject) = 0;
	
	




	virtual int IsXRefStream() = 0;
	
	




	virtual int CountNamedDests() = 0;

	






	virtual const char* GetNamedDestName(int index) = 0;
};




 


#define PDF_CREATE_INCREMENTAL		1

#define PDF_CREATE_NO_ORIGINAL		2

#define PDF_CREATE_PROGRESSIVE		4

#define PDF_CREATE_OBJECTSTREAM		8


class IPDF_Creator
{
public:
	
	virtual void Release() = 0;

	






	virtual void Init(IPDF_Document* doc, int flags) = 0;

	







	virtual int Create(const wchar_t* dest_file, IPDF_Pause* pause, IPDF_Progress* pProgress) = 0;
	virtual int Create(const char* dest_file_utf8, IPDF_Pause* pause, IPDF_Progress* pProgress) = 0;
	
	










	virtual int SetSecurity(unsigned int permissions, const char* owner_pwd, const char* user_pwd, int cipher, int keylen, int isEncryptMetaData) = 0;

	










	virtual int UpdateSecurity(unsigned int permissions, const char* owner_pwd, const char* user_pwd, int cipher, int keylen, int isEncryptMetaData) = 0;

	




	virtual int RemoveSecurity() = 0;

	












	virtual int SetLicense(const unsigned char* blob, unsigned int len)
	{
		(void)blob;
		(void)len;
		return 0;
	}
};
