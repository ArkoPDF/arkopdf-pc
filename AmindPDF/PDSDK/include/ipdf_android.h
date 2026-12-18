#pragma once
#include "ipdf_base.h"

class IPDF_FolderFontInfo
{
public:
	virtual int GetCharsetCount() = 0;
	virtual int GetCharset(int index) = 0;
	virtual int IsItalic() = 0; 
	virtual int IsBold() = 0; 
	virtual int IsFixedWidth() = 0; 
	virtual int IsVertical() = 0; 
	virtual const wchar_t* GetFamilyName() = 0; 
	virtual const wchar_t* GetFaceName() = 0; 

	virtual const wchar_t* GetPath() = 0;
};

class IPDF_AndroidFontEnum
{
public:
	virtual void Release() = 0;
	virtual void AddFontFolder(const char* font_folder) = 0;
	virtual int EnumFonts() = 0;
	virtual int GetFontCount() = 0;
	virtual IPDF_FolderFontInfo* GetFontInfo(int index) = 0;
};