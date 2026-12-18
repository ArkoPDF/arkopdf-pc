#pragma once
#include "internalSDK/iAmdEdt_FontMapper.h"

class IPDF_Font;
class IPDF_Document;

struct _AmdEdt_WimFontInfo {
	int m_iBaseFont;
	LOGFONTW m_logFont;
	CString m_csPSName;
	_AmdEdt_WimFontInfo() {
		m_iBaseFont = -1;
		m_csPSName = L"";
	}
};



class CAmdEdt_FontMapper : public iAmdEdt_FontMapper
{
public:
	CAmdEdt_FontMapper();
	virtual ~CAmdEdt_FontMapper();

	virtual int FindFont(IPDF_Font* pFont, int iCharset, BOOL bVert, BOOL bItalic, BOOL bBold, BOOL bGetDefault, BOOL bUseAltName);
	virtual int FindFont(int iCharset);
	virtual int FindFont(const CString& csName);
	virtual CString GetAltFaceName(const CString& faceName);

	virtual IPDF_Font* AddFontToPDF(IPDF_Document* pPDDoc, int iFont);
	virtual int GetFontCount();
	virtual LOGFONTW* GetFontInfo(int iFont);
	virtual CString GetDefualtFontName();
	virtual CString GetDefualtFontName(int charset);


	void AddFontInfo(const LOGFONTW* pInfo);
	BOOL LoadSysFonts();
protected:
	
	
	
	CTypedPtrArray<CPtrArray, _AmdEdt_WimFontInfo*> m_arrFonts;
};