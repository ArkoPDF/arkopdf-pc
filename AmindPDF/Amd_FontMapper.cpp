#include "pch.h"
#include "Amd_FontMapper.h"
#include <map>
using namespace std;
const char* g_Base14FontNames[14] = {
	"Courier",
	"Courier-Bold",
	"Courier-BoldOblique",
	"Courier-Oblique",
	"Helvetica",
	"Helvetica-Bold",
	"Helvetica-BoldOblique",
	"Helvetica-Oblique",
	"Times-Roman",
	"Times-Bold",
	"Times-BoldItalic",
	"Times-Italic",
	"Symbol",
	"ZapfDingbats",
};
const struct _Base14_AltFontName {
	const char*  m_pszName;
	int    m_index;
} g_Base14AltFontNames[] = {
	{"Arial", 4},
	{"Arial,Bold", 5},
	{"Arial,BoldItalic", 6},
	{"Arial,Italic", 7},
	{"Arial-Bold", 5},
	{"Arial-BoldItalic", 6},
	{"Arial-BoldItalicMT", 6},
	{"Arial-BoldMT", 5},
	{"Arial-Italic", 7},
	{"Arial-ItalicMT", 7},
	{"ArialBold", 5},
	{"ArialBoldItalic", 6},
	{"ArialItalic", 7},
	{"ArialMT", 4},
	{"ArialMT,Bold", 5},
	{"ArialMT,BoldItalic", 6},
	{"ArialMT,Italic", 7},
	{"ArialRoundedMTBold", 5},
	{"Courier", 0},
	{"Courier,Bold", 1},
	{"Courier,BoldItalic", 2},
	{"Courier,Italic", 3},
	{"Courier-Bold", 1},
	{"Courier-BoldOblique", 2},
	{"Courier-Oblique", 3},
	{"CourierBold", 1},
	{"CourierBoldItalic", 2},
	{"CourierItalic", 3},
	{"CourierNew", 0},
	{"CourierNew,Bold", 1},
	{"CourierNew,BoldItalic", 2},
	{"CourierNew,Italic", 3},
	{"CourierNew-Bold", 1},
	{"CourierNew-BoldItalic", 2},
	{"CourierNew-Italic", 3},
	{"CourierNewBold", 1},
	{"CourierNewBoldItalic", 2},
	{"CourierNewItalic", 3},
	{"CourierNewPS-BoldItalicMT", 2},
	{"CourierNewPS-BoldMT", 1},
	{"CourierNewPS-ItalicMT", 3},
	{"CourierNewPSMT", 0},
	{"CourierStd", 0},
	{"CourierStd-Bold", 1},
	{"CourierStd-BoldOblique", 2},
	{"CourierStd-Oblique", 3},
	{"Helvetica", 4},
	{"Helvetica,Bold", 5},
	{"Helvetica,BoldItalic", 6},
	{"Helvetica,Italic", 7},
	{"Helvetica-Bold", 5},
	{"Helvetica-BoldItalic", 6},
	{"Helvetica-BoldOblique", 6},
	{"Helvetica-Italic", 7},
	{"Helvetica-Oblique", 7},
	{"HelveticaBold", 5},
	{"HelveticaBoldItalic", 6},
	{"HelveticaItalic", 7},
	{"Symbol", 12},
	{"SymbolMT", 12},
	{"Times-Bold", 9},
	{"Times-BoldItalic", 10},
	{"Times-Italic", 11},
	{"Times-Roman", 8},
	{"TimesBold", 9},
	{"TimesBoldItalic", 10},
	{"TimesItalic", 11},
	{"TimesNewRoman", 8},
	{"TimesNewRoman,Bold", 9},
	{"TimesNewRoman,BoldItalic", 10},
	{"TimesNewRoman,Italic", 11},
	{"TimesNewRoman-Bold", 9},
	{"TimesNewRoman-BoldItalic", 10},
	{"TimesNewRoman-Italic", 11},
	{"TimesNewRomanBold", 9},
	{"TimesNewRomanBoldItalic", 10},
	{"TimesNewRomanItalic", 11},
	{"TimesNewRomanPS", 8},
	{"TimesNewRomanPS-Bold", 9},
	{"TimesNewRomanPS-BoldItalic", 10},
	{"TimesNewRomanPS-BoldItalicMT", 10},
	{"TimesNewRomanPS-BoldMT", 9},
	{"TimesNewRomanPS-Italic", 11},
	{"TimesNewRomanPS-ItalicMT", 11},
	{"TimesNewRomanPSMT", 8},
	{"TimesNewRomanPSMT,Bold", 9},
	{"TimesNewRomanPSMT,BoldItalic", 10},
	{"TimesNewRomanPSMT,Italic", 11},
	{"ZapfDingbats", 13}
};

const struct _CJKAltNames {
	const char* m_pszPDFontName;
	const wchar_t* m_pszWinFontName;
}g_CJK_AltFontName[] = {
	{"dengxian", L"等线"},
	{"dengxian-light", L"等线 Light"},
	{"songti", L"宋体"},
	{"simsun", L"宋体"},
	{"microsoftyahei", L"微软雅黑"},
	{"msyahei", L"微软雅黑"},
	{"yahei", L"微软雅黑"},
	{"microsoftyaheiui", L"微软雅黑 UI"},
	{"msyaheiui", L"微软雅黑 UI"},
	{"yaheiui", L"微软雅黑 UI"},
	{"microsoftyaheilight", L"微软雅黑 Light"},
	{"msyaheilight", L"微软雅黑 Light"},
	{"yaheilight", L"微软雅黑 Light"},
	{"fangsong", L"仿宋"},
	{"simhei", L"黑体"},
	{"youyuan", L"幼圆"},
	{"kaiti", L"楷体"},
	{"nsimsun", L"新宋体"},
	{"lisu", L"隶书"},
	{"fzstk--gbk1-0", L"方正舒体"},
	{"fzytk--gbk1-0", L"方正姚体"},
	{"stfontsong", L"华文仿宋"},
	{"sthupo", L"华文琥珀"},
	{"stkaiti", L"华文楷体"},
	{"stliti", L"华文隶书"},
	{"stsong", L"华文宋体"},
	{"stxihei", L"华文细黑"},
	{"stxinwei", L"华文新魏"},
	{"stxingkai", L"华文行楷"},
	{"stzhongsong", L"华文中宋"},
	{"microsoftjhengHeiregular", L"Microsoft JhengHei"},
	{"microsofthhengheilight", L"Microsoft JhengHei Light"},
	{"mircrosoftjhengheiuiregular", L"Microsoft JhengHei UI"},
	{"microsoftjhengheiuilight", L"Microsoft JhengHei UI Light"},
	{"malgungothic", L"Malgun Gothic"},
	{"malgungothic-semilight", L"Malgun Gothic semilight"},
	{"ms-gothic", L"MS Gothic"},
	{"gothic", L"MS Gothic"},
	{"ms-pggothic", L"MS PGothic"},
	{"pggothic", L"MS PGothic"},

	{"ms mincho", L"MingLiU-ExtB"},
	{"ms pmincho", L"PMingLiU-ExtB"},
	{"mincho", L"MS Mincho"},
	{"pmincho", L"MS PMincho"},

	{"gulim", L"Gulim"}
};


static CStringA _WideStr2ByteStr(const wchar_t* pwsz) {
	CString ws(pwsz);
	int nLen = ws.GetLength();
	int n = WideCharToMultiByte(CP_ACP, 0, pwsz, nLen, NULL, 0, NULL, NULL);
	char* pBuf = new char[n + 1];
	memset(pBuf, 0, sizeof(char)*(n + 1));
	WideCharToMultiByte(CP_ACP, 0, pwsz, nLen, pBuf, n, NULL, NULL);
	CStringA bs(pBuf);
	delete[] pBuf;
	return bs;

}
static CString _MultiStr2WideStr(const char* psz) {
	CStringA bs(psz);
	int nLen = bs.GetLength();
	int n = MultiByteToWideChar(CP_ACP, 0, psz, nLen, NULL, 0);
	wchar_t* pBuf = new wchar_t[n + 1];
	memset(pBuf, 0, sizeof(wchar_t)*(n + 1));
	MultiByteToWideChar(CP_ACP, 0, psz, nLen, pBuf, n);
	CString ws(pBuf);
	delete[] pBuf;
	return ws;
}

CAmdEdt_FontMapper::CAmdEdt_FontMapper()
{

}
CAmdEdt_FontMapper::~CAmdEdt_FontMapper()
{
	int nFonts = m_arrFonts.GetSize();
	for (int i = 0; i < nFonts; i++) {
		_AmdEdt_WimFontInfo* pFontInfo = m_arrFonts[i];
		if (pFontInfo) {
			delete pFontInfo;
		}
	}
	m_arrFonts.RemoveAll();
}
static int _GetBaseFontByAlt(CStringA& csAlt, BOOL bItalic, BOOL bBold) {
	int nAlts = sizeof(g_Base14AltFontNames) / sizeof(_Base14_AltFontName);
	if (bItalic && bBold) {
		if (-1 == csAlt.Find("BoldItalic") || -1 == csAlt.Find("BoldOblique")) {
			CStringA csBoldOblique = csAlt + "-BoldOblique";
			CStringA csBoldItalic = csAlt + ",BoldItalic";
			for (int i = 0; i < nAlts; i++) {
				_Base14_AltFontName alt = g_Base14AltFontNames[i];
				if (0 == csBoldOblique.CompareNoCase(alt.m_pszName)
					|| 0 == csBoldItalic.CompareNoCase(alt.m_pszName)) {
					return alt.m_index;
				}
			}
		}
	}
	else if (bItalic) {
		if (-1 == csAlt.Find("Italic") || -1 == csAlt.Find("Oblique")) {
			CStringA csBoldOblique = csAlt + "-Oblique";
			CStringA csBoldItalic = csAlt + ",Italic";
			for (int i = 0; i < nAlts; i++) {
				_Base14_AltFontName alt = g_Base14AltFontNames[i];
				if (0 == csBoldOblique.CompareNoCase(alt.m_pszName)
					|| 0 == csBoldItalic.CompareNoCase(alt.m_pszName)) {
					return alt.m_index;
				}
			}
		}
	}
	else if (bBold) {
		if (-1 == csAlt.Find("Bold")) {
			CStringA csBoldOblique = csAlt + "-Bold";
			CStringA csBoldItalic = csAlt + ",Bold";
			for (int i = 0; i < nAlts; i++) {
				const _Base14_AltFontName& alt = g_Base14AltFontNames[i];
				if (0 == csBoldOblique.CompareNoCase(alt.m_pszName)
					|| 0 == csBoldItalic.CompareNoCase(alt.m_pszName)) {
					return alt.m_index;
				}
			}
		}
	}
	return -1;
}

static int _GetCJKNameByAlt(const char* pszName, CString& csFind) {
	CStringA csAlt(pszName);
	int nAlts = sizeof(g_CJK_AltFontName) / sizeof(_CJKAltNames);
	for (int i = 0; i < nAlts; i++) {
		const _CJKAltNames& alt = g_CJK_AltFontName[i];
		if (0 == csAlt.CompareNoCase(alt.m_pszPDFontName)) {
			csFind = alt.m_pszWinFontName;
			return i;
		}
		else {
			if (0 == csAlt.Find(alt.m_pszPDFontName)) {
				csFind = alt.m_pszWinFontName;
				return i;
			}
		}
	}
	return -1;
}
int CAmdEdt_FontMapper::FindFont(const CString& csName)
{
	if (csName.IsEmpty()) {
		return -1;
	}
	int nFonts = m_arrFonts.GetSize();
	for (int i = 0; i < nFonts; i++) {
		_AmdEdt_WimFontInfo* pFontInfo = m_arrFonts[i];
		if (pFontInfo) {
			CString csTemp = csName;
			csTemp.Remove(L' ');
			if (0 == csName.CompareNoCase(pFontInfo->m_logFont.lfFaceName)
				|| 0 == csName.CompareNoCase(pFontInfo->m_csPSName)
				|| 0 == csTemp.CompareNoCase(pFontInfo->m_csPSName))
				return i;
		}
	}
	return -1;
}
int CAmdEdt_FontMapper::FindFont(int iCharset)
{
	int nFonts = m_arrFonts.GetSize();
	for (int i = 0; i < nFonts; i++) {
		_AmdEdt_WimFontInfo* pFontInfo = m_arrFonts[i];
		if (pFontInfo && iCharset == pFontInfo->m_logFont.lfCharSet) {
			
			return i;
		}
	}
	return -1;
}
#define GET_TT_SHORT(w)  (WORD)(((w)[0] << 8) | (w)[1])
#define GET_TT_LONG(w) (DWORD)(((w)[0] << 24) | ((w)[1] << 16) | ((w)[2] << 8) | (w)[3])
CString CAmdEdt_FontMapper::GetAltFaceName(const CString& faceName){
	CString csFind = faceName;
	CStringA csBase = _WideStr2ByteStr(faceName);
	_GetCJKNameByAlt(csBase, csFind);
	
	return csFind;
}
CStringA _FPDF_GetNameFromTT(LPBYTE name_table, DWORD name_id)
{
	LPBYTE ptr = name_table + 2;
	int name_count = GET_TT_SHORT(ptr);
	int string_offset = GET_TT_SHORT(ptr + 2);
	LPBYTE string_ptr = name_table + string_offset;
	ptr += 4;
	for (int i = 0; i < name_count; i++) {
		




		DWORD nameID = GET_TT_SHORT(ptr + 6);
		DWORD plant_id = GET_TT_SHORT(ptr);
		DWORD spcifed_id = GET_TT_SHORT(ptr + 2);
		if (nameID == name_id) {
			DWORD dwOffset = GET_TT_SHORT(ptr + 10);
			DWORD dwLen = GET_TT_SHORT(ptr + 8);
			if (spcifed_id == 0) {
				char* pPtr = new char[dwLen + 1];
				memset(pPtr, 0, dwLen + 1);
				memcpy(pPtr, string_ptr + dwOffset, dwLen);
				CStringA bsFace(pPtr);
				delete[] pPtr;
				return bsFace;
			}
			else if (spcifed_id == 1) {
				LPBYTE pBuffer = string_ptr + dwOffset;
				CString ws;
				for (int n = 0; n < dwLen; n++) {
					if (n % 2 != 0) {
						ws += pBuffer[n];
					}
				}
				CStringA bsFace = _WideStr2ByteStr(ws);
				return bsFace;
			}

		}
		ptr += 12;
	}
	return CStringA();
}
CStringA _GetPSNameFromTT(HDC hDC)
{
	CStringA result;
	DWORD size = ::GetFontData(hDC, 'eman', 0, NULL, 0);
	if (size != GDI_ERROR) {
		LPBYTE buffer = (LPBYTE)malloc(size);
		::GetFontData(hDC, 'eman', 0, buffer, size);
		result = _FPDF_GetNameFromTT(buffer, 6);
		free(buffer);
	}
	return result;
}
static CString _GetPSName(LOGFONTW* pLogFont) {
	pLogFont->lfHeight = -1000;
	pLogFont->lfWidth = 0;
	HGDIOBJ hFont = CreateFontIndirectW(pLogFont);
	HDC hDC = CreateCompatibleDC(NULL);
	hFont = SelectObject(hDC, hFont);
	int tm_size = GetOutlineTextMetrics(hDC, 0, NULL);
	if (tm_size == 0) {
		hFont = SelectObject(hDC, hFont);
		DeleteObject(hFont);
		DeleteDC(hDC);
		return NULL;
	}
	CStringA basefont = _GetPSNameFromTT(hDC);
	CString csFaceName = _MultiStr2WideStr(basefont);

	hFont = SelectObject(hDC, hFont);
	DeleteObject(hFont);
	DeleteDC(hDC);
	return csFaceName;
}

const struct _AltFontName {
	const wchar_t*  m_pszSrcName;
	const wchar_t*  m_pszAltName;
} g_AltFontNames[] = {
	{L"MyriadPro", L"Calibri"},
	{L"Minion", L"Times New Roman"}
};

static CString _GetAltFontName(const wchar_t* szSrcName) {
	CString cs(szSrcName);
	int nAlts = sizeof(g_AltFontNames) / sizeof(_AltFontName);
	for (int i = 0; i < nAlts; i++) {
		_AltFontName alt = g_AltFontNames[i];
		if (0 == cs.CompareNoCase(alt.m_pszSrcName)) {
			return CString(alt.m_pszAltName);
		}
		if (cs.Find(alt.m_pszSrcName) >= 0) {
			return CString(alt.m_pszAltName);
		}
	}
	return L"";
}

int CAmdEdt_FontMapper::FindFont(IPDF_Font* pFont, int iCharset, BOOL bVert, BOOL bItalic, BOOL bBold, BOOL bGetDefault, BOOL bUseAltName)
{
	const wchar_t* pszBaseFont = pFont->GetBaseFont();
	const wchar_t* pszFaceName = pFont->GetFaceName();
	const wchar_t* pszFamily = pFont->GetFamilyName();
	
	
	int iBaseFont = -1;
	int nAlts = sizeof(g_Base14AltFontNames) / sizeof(_Base14_AltFontName);
	if (pszBaseFont) {
		CStringA cs = _WideStr2ByteStr(pszBaseFont);
		if (pFont->IsEmbbedded()) {
			int iPos = cs.Find('+');
			if (iPos == 6) {
				CStringA csSub = cs.Right(cs.GetLength() - iPos - 1);
				cs = csSub;
			}
		}
		iBaseFont = _GetBaseFontByAlt(cs, bItalic, bBold);
		if (iBaseFont > -1) {
			return iBaseFont;
		}
	}
	if (pszFaceName) {
		CStringA cs = _WideStr2ByteStr(pszFaceName);
		if (pFont->IsEmbbedded()) {
			int iPos = cs.Find('+');
			if (iPos == 6) {
				CStringA csSub = cs.Right(cs.GetLength() - iPos - 1);
				cs = csSub;
			}
		}
		iBaseFont = _GetBaseFontByAlt(cs, bItalic, bBold);
		if (iBaseFont > -1) {
			return iBaseFont;
		}
	}
	if (pszFamily) {
		CStringA cs = _WideStr2ByteStr(pszFamily);
		if (pFont->IsEmbbedded()) {
			int iPos = cs.Find('+');
			if (iPos == 6) {
				CStringA csSub = cs.Right(cs.GetLength() - iPos - 1);
				cs = csSub;
			}
		}
		iBaseFont = _GetBaseFontByAlt(cs, bItalic, bBold);
		if (iBaseFont > -1) {
			return iBaseFont;
		}
	}
	
	CString csAltName = _GetAltFontName(pszFaceName);
	
	CString csFaceName(pszFaceName);
	CString csFamily(pszFamily);
	int iFamily = -1;
	int nFonts = m_arrFonts.GetSize();
	for (int i = 0; i < nFonts; i++) {
		_AmdEdt_WimFontInfo* pFontInfo = m_arrFonts[i];
		if (pFontInfo) {
			if (pFontInfo->m_logFont.lfCharSet == PDSDK_FONT_SHIFTJIS_CHARSET
				|| pFontInfo->m_logFont.lfCharSet == PDSDK_FONT_HANGEUL_CHARSET
				|| pFontInfo->m_logFont.lfCharSet == PDSDK_FONT_GB2312_CHARSET
				|| pFontInfo->m_logFont.lfCharSet == PDSDK_FONT_CHINESEBIG5_CHARSET) {
				CString csPSName = pFontInfo->m_csPSName;
				if (!csPSName.IsEmpty()) {
					if (0 == csFaceName.CompareNoCase(csPSName)) {
						return i;
					}
					if (0 == csFamily.CompareNoCase(csPSName)) {
						iFamily = i;
						break;
					}
				}
			}
			if (0 == csFaceName.CompareNoCase(pFontInfo->m_logFont.lfFaceName)) {
				return i;
			}
			if (bUseAltName) {
				if (0 == csAltName.CompareNoCase(pFontInfo->m_logFont.lfFaceName)) {
					return i;
				}
			}
			
			if (0 == csFamily.CompareNoCase(pFontInfo->m_logFont.lfFaceName)) {
				iFamily = i;
				break;
			}
		}
	}
	if (iFamily >= 0) {
		return iFamily;
	}


	
	
	BOOL bCJK = iCharset == PDSDK_FONT_SHIFTJIS_CHARSET ||
		iCharset == PDSDK_FONT_HANGEUL_CHARSET
		|| iCharset == PDSDK_FONT_GB2312_CHARSET
		|| iCharset == PDSDK_FONT_CHINESEBIG5_CHARSET;
	int iAlt = -1;
	CString cs;
	if (pszBaseFont) {
		CStringA csBase = _WideStr2ByteStr(pszBaseFont);
		csBase.Remove(' ');
		if (pFont->IsEmbbedded()) {
			int iPos = csBase.Find('+');
			if (iPos == 6) {
				CStringA csSub = csBase.Right(csBase.GetLength() - iPos - 1);
				csBase = csSub;
				int iPos2 = csBase.Find('-');
				if (iPos2 > 0) {
					csSub = csBase.Left(iPos2);
					csBase = csSub;
				}
				
			}
		}
		iAlt = _GetCJKNameByAlt(csBase, cs);
	}
	if (iAlt == -1 && pszFaceName) {
		CStringA csBase = _WideStr2ByteStr(pszFaceName);
		if (pFont->IsEmbbedded()) {
			int iPos = csBase.Find('+');
			if (iPos == 6) {
				CStringA csSub = csBase.Right(csBase.GetLength() - iPos - 1);
				csBase = csSub;
				int iPos2 = csBase.Find('-');
				if (iPos2 > 0) {
					csSub = csBase.Left(iPos2);
					csBase = csSub;
				}
			}
		}
		iAlt = _GetCJKNameByAlt(csBase, cs);
	}
	if (iAlt == -1 && pszFamily) {
		CStringA csBase = _WideStr2ByteStr(pszFamily);
		if (pFont->IsEmbbedded()) {
			int iPos = csBase.Find('+');
			if (iPos == 6) {
				CStringA csSub = csBase.Right(csBase.GetLength() - iPos - 1);
				csBase = csSub;
			}
		}
		iAlt = _GetCJKNameByAlt(csBase, cs);
	}

	if (iAlt == -1 && bGetDefault) {
		if (iCharset == PDSDK_FONT_SHIFTJIS_CHARSET) {
			cs = L"MS Gothic";
		}
		else if (iCharset == PDSDK_FONT_HANGEUL_CHARSET) {
			
			cs = L"Gulim";
		}
		else if (iCharset == PDSDK_FONT_GB2312_CHARSET) {
			cs = L"宋体";
		}
		else if (iCharset == PDSDK_FONT_CHINESEBIG5_CHARSET) {
			CString csFamily(pszFamily);
			if (csFamily.Find(L"MSung") >= 0)
				cs = L"MingLiu";
			else
				cs = L"PMingLiU";
		}
	
	
	
	}
	int iFont = -1;
	if (cs.IsEmpty()) {
		if (pszBaseFont) {
			CStringA csBase = _WideStr2ByteStr(pszBaseFont);
			if (pFont->IsEmbbedded()) {
				int iPos = csBase.Find('+');
				if (iPos == 6) {
					CStringA csSub = csBase.Right(csBase.GetLength() - iPos - 1);
					csBase = csSub;
				}
			}
			cs = csBase;
		}
	}
	iFont = FindFont(cs);
	if (iFont == -1 && iCharset >= 0) {
		iFont = FindFont(iCharset);
	}
	if (iFont == -1 && bGetDefault) {
		return 4;
	}
	return iFont;
}
IPDF_Font* CAmdEdt_FontMapper::AddFontToPDF(IPDF_Document* pPDDoc, int iFont)
{
	if (iFont < 0) {
		return NULL;
	}
	int nFonts = m_arrFonts.GetSize();
	if (iFont >= nFonts) {
		return NULL;
	}
	_AmdEdt_WimFontInfo* pInfo = m_arrFonts[iFont];
	if (pInfo->m_iBaseFont < 14) {
		return pPDDoc->AddStdFont(g_Base14FontNames[pInfo->m_iBaseFont], PDF_ENCODING_WINANSI);
	}
	
	return pPDDoc->AddWinFont(&pInfo->m_logFont, 0, TRUE);
}
int CAmdEdt_FontMapper::GetFontCount()
{ 
	return m_arrFonts.GetSize();
}
LOGFONTW* CAmdEdt_FontMapper::GetFontInfo(int iFont)
{
	_AmdEdt_WimFontInfo* pInfo = m_arrFonts[iFont];
	if (pInfo) {
		return &pInfo->m_logFont;
	}
	return NULL;
}
CString CAmdEdt_FontMapper::GetDefualtFontName()
{
	




	return L"Arial";
}

CString CAmdEdt_FontMapper::GetDefualtFontName(int charset)
{
	switch (charset)
	{
	case PDSDK_FONT_ANSI_CHARSET:
	case PDSDK_FONT_DEFAULT_CHARSET:
	case PDSDK_FONT_SYMBOL_CHARSET:
		return L"Arial";
	case PDSDK_FONT_SHIFTJIS_CHARSET:
		return L"Meiryo";
	case PDSDK_FONT_HANGEUL_CHARSET:
		return L"Malgun Gothic";
	case PDSDK_FONT_GB2312_CHARSET:
		return L"SimSun";
	case PDSDK_FONT_CHINESEBIG5_CHARSET:
		return L"Microsoft JhenHei";
	case PDSDK_FONT_THAI_CHARSET:
		return L"Leelawadee";
	case PDSDK_FONT_EASTEUROPE_CHARSET:
	case PDSDK_FONT_RUSSIAN_CHARSET:
	case PDSDK_FONT_GREEK_CHARSET:
	case PDSDK_FONT_TURKISH_CHARSET:
	case PDSDK_FONT_VIETNAMESE_CHARSET:
	case PDSDK_FONT_HEBREW_CHARSET:
	case PDSDK_FONT_ARABIC_CHARSET:
	case PDSDK_FONT_BALTIC_CHARSET:
		return L"Arial";
	default:
		break;
	}
	return L"Arial";
}

static int CALLBACK FontEnumProc(
	const LOGFONTW *plf,
	const TEXTMETRICW *lpntme,
	DWORD FontType,
	LPARAM lParam
)
{
	CAmdEdt_FontMapper* pMapper = (CAmdEdt_FontMapper*)lParam;
	pMapper->AddFontInfo(plf);
	return 1;
}
struct _SysFontNode {
	map<CString, _AmdEdt_WimFontInfo*> tmpMap;
	int iCharset;
};
static CTypedPtrArray<CPtrArray, _SysFontNode*>* g_pFontArray = NULL;
void CAmdEdt_FontMapper::AddFontInfo(const LOGFONTW* pInfo)
{
	LOGFONTW tmpFont;
	memcpy(&tmpFont, pInfo, sizeof(LOGFONTW));
	CString csPSName = _GetPSName(&tmpFont);
	int nFonts = m_arrFonts.GetSize();
	for (int i = 0; i < nFonts; i++)
	{
		_AmdEdt_WimFontInfo* p = m_arrFonts.GetAt(i);
		if (p)
		{
			

			
			CString csFace(p->m_logFont.lfFaceName);
			CString csFace2(pInfo->lfFaceName);
			if (csFace2[0] == L'@' || 0 == csFace.CompareNoCase(csFace2))
				return;
		}
	}
	
	
	_AmdEdt_WimFontInfo* pFontInfo = new _AmdEdt_WimFontInfo;
	pFontInfo->m_iBaseFont = nFonts+14;
	pFontInfo->m_csPSName = csPSName;
	memcpy(&pFontInfo->m_logFont, pInfo, sizeof(LOGFONTW));
	m_arrFonts.Add(pFontInfo);
	
	
	if (NULL == g_pFontArray) {
		g_pFontArray = new CTypedPtrArray<CPtrArray, _SysFontNode*>();
	}
	int iInsertAt = -1;
	
	int nCharsets = g_pFontArray->GetSize();
	for (int i = 0; i < nCharsets; i++) {
		_SysFontNode* pNode = g_pFontArray->GetAt(i);
		CString csName(pInfo->lfFaceName);
		if (pInfo->lfCharSet == pNode->iCharset) {
			pNode->tmpMap.insert(make_pair(csName, pFontInfo));
			return;
		}
		else if (pNode->iCharset > pInfo->lfCharSet) {
			iInsertAt = i;

			break;
		}
	}
	_SysFontNode* pNewNode = new _SysFontNode;
	pNewNode->iCharset = pInfo->lfCharSet;
	CString csName(pInfo->lfFaceName);
	pNewNode->tmpMap.insert(make_pair(csName, pFontInfo));
	if (iInsertAt == -1) {
		g_pFontArray->Add(pNewNode);
	}
	else {
		g_pFontArray->InsertAt(iInsertAt, pNewNode);
	}
}


BOOL CAmdEdt_FontMapper::LoadSysFonts()
{
	CWindowDC dc(NULL);
	LOGFONTW lf;
	memset(&lf, 0, sizeof(LOGFONTW));
	lf.lfCharSet = DEFAULT_CHARSET;
	lf.lfFaceName[0] = 0;
	lf.lfPitchAndFamily = 0;
	int n = EnumFontFamiliesExW(dc.GetSafeHdc(), &lf, (FONTENUMPROCW)FontEnumProc, (LPARAM)this, 0);
	
	if (g_pFontArray) {
		







		const int kPreferred[2] = { PDSDK_FONT_ANSI_CHARSET, PDSDK_FONT_DEFAULT_CHARSET };
		const wchar_t* pszFirstFont = L"Arial";
		const int nPreferred = sizeof(kPreferred) / sizeof(kPreferred[0]);

		m_arrFonts.RemoveAll();
		int nNodes = g_pFontArray->GetSize();
		_AmdEdt_WimFontInfo* pFirstFontInfo = NULL;

		
		for (int k = 0; k < nPreferred; k++) {
			for (int i = 0; i < nNodes; i++) {
				_SysFontNode* pNode = g_pFontArray->GetAt(i);
				if (NULL == pNode || pNode->iCharset != kPreferred[k]) {
					continue;
				}
				if (NULL == pFirstFontInfo) {
					for (map<CString, _AmdEdt_WimFontInfo*>::iterator it = pNode->tmpMap.begin(); it != pNode->tmpMap.end(); ++it) {
						BOOL bMatch = (0 == it->first.CompareNoCase(pszFirstFont));
						
						if (!bMatch && 0 == wcscmp(pszFirstFont, L"宋体")) {
							bMatch = (0 == it->first.CompareNoCase(L"SimSun"));
						}
						if (bMatch) {
							pFirstFontInfo = it->second;
							m_arrFonts.Add(it->second);
							break;
						}
					}
				}
				for (map<CString, _AmdEdt_WimFontInfo*>::iterator it = pNode->tmpMap.begin(); it != pNode->tmpMap.end(); ++it) {
					if (it->second != pFirstFontInfo) {
						m_arrFonts.Add(it->second);
					}
				}
			}
		}

		
		for (int i = 0; i < nNodes; i++) {
			_SysFontNode* pNode = g_pFontArray->GetAt(i);
			BOOL bPreferredNode = FALSE;
			for (int k = 0; k < nPreferred; k++) {
				if (pNode->iCharset == kPreferred[k]) {
					bPreferredNode = TRUE;
					break;
				}
			}
			if (!bPreferredNode) {
				for (map<CString, _AmdEdt_WimFontInfo*>::iterator it = pNode->tmpMap.begin(); it != pNode->tmpMap.end(); ++it) {
					m_arrFonts.Add(it->second);
				}
			}
			delete pNode;
		}
		delete g_pFontArray;
		g_pFontArray = NULL;
	}
	return n;
}

