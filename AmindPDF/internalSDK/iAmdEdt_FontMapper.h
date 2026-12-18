#pragma once

class IPDF_Document;
class IPDF_Font;
class iAmdEdt_FontMapper {
public:
	virtual int FindFont(IPDF_Font* font, int charset, BOOL vert, BOOL italic, BOOL bold, BOOL getDefault, BOOL useAltName) = 0;
	virtual int FindFont(int charset) = 0;
	virtual int FindFont(const CString& name) = 0;
	virtual CString GetAltFaceName(const CString& faceName) = 0;

	virtual IPDF_Font* AddFontToPDF(IPDF_Document* pdfDoc, int fontIndex) = 0;
	virtual int GetFontCount() = 0;
	virtual LOGFONTW* GetFontInfo(int fontIndex) = 0;
	virtual CString GetDefualtFontName() = 0;
	virtual CString GetDefualtFontName(int charset) = 0;
};