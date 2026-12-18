#pragma once

class IPDF_Document;
struct PDSDK_Dest;




 

 
#define PDF_BOOKMARK_ITALIC			1

#define PDF_BOOKMARK_BOLD			2








class IPDF_Bookmark
{
public:
	
	virtual void Release() = 0;

	
	virtual const wchar_t* GetTitle() = 0;
	
	virtual const char* GetTitleUTF8() = 0;

	




	virtual void SetTitle(const wchar_t* title) = 0;

	




	virtual void SetTitle(const char* title_utf8) = 0;
	
	virtual unsigned int GetColor() = 0;

	




	virtual void SetColor(unsigned int color) = 0;

	
	virtual int GetFontStyle() = 0;

	





	virtual void SetFontStyle(int style) = 0;
	






	virtual void GetDestInfo(PDSDK_Dest* dest, IPDF_Document* sdk_doc) = 0;

	







	virtual void SetDestInfo(const PDSDK_Dest* dest, IPDF_Document* sdk_doc) = 0;
};

class IPDF_BookmarkTree
{
public:
	
	virtual void Release() = 0;
	
	






	virtual IPDF_Bookmark*		GetFirstChild(const IPDF_Bookmark* parent) = 0;
	





	virtual IPDF_Bookmark*		GetNextSibling(const IPDF_Bookmark* bookmark) = 0;

	









	virtual IPDF_Bookmark*		InsertBookmark(const wchar_t* title, IPDF_Bookmark* parent, IPDF_Bookmark* insert_after) = 0;
	









	virtual IPDF_Bookmark*		InsertBookmark(const char* title_utf8, IPDF_Bookmark* parent, IPDF_Bookmark* insert_after) = 0;

	









	virtual int          		MoveBookmark(IPDF_Bookmark* bookmark, IPDF_Bookmark* parent_moveto, IPDF_Bookmark* insert_after) = 0;

	



	virtual void				RemoveBookmark(IPDF_Bookmark* bookmark) = 0;
};