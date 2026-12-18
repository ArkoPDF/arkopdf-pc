#include "pch.h"
#include "Amd_Language.h"
#include "Amd_Register.h"
#include "resource.h"
#include "./PDSDK/include/ipdf_xml.h"
#include "arkopdf/SiteInfo.h"
#include "arkopdf/UiConfig.h"






#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


#define _StrStr(t1, t2)			wcsstr(t1, t2)
#define _StrChr(t, c)			wcschr(t, c)
#define _StrRChr(t, c)			wcsrchr(t, c)


#define _WStrToAStrN(a, w, n)	WideCharToMultiByte(CP_ACP, 0, w, -1, a, n, NULL, NULL)
#define _AStrToWStrN(w, a, n)	MultiByteToWideChar(CP_ACP, 0, a, -1, w, n)

#define _WStrToStrN(t, w, n)	lstrcpyn(t, w, n)
#define _NumberOf(v)			(sizeof(v) / sizeof(v[0]))
#define _WStrToStr(t, w)		_WStrToStrN(t, w, _NumberOf(t))

#ifndef IS_INTRESOURCE
#define IS_INTRESOURCE(r)		(((ULONG) (r) >> 16) == 0)
#endif

#ifndef CDSIZEOF_STRUCT
#define CDSIZEOF_STRUCT(s, m)	(((INT) ((PBYTE) (&((s *) 0)->m) - ((PBYTE) ((s *) 0)))) + sizeof(((s *) 0)->m))
#endif

#define  REG_SECTION_LANGUAGE         _T("CmnSettings\\Lan")


#define	 REG_SECTION				  L"Software\\ArkoPDF\\ArkoPDF\\CmnSettings\\Lan"
#define	 REG_INSTALLSECTION				  L"Software\\ArkoPDF\\ArkoPDF"



#define  XML_KEY_MENUS        "Menus"
#define  XML_KEY_DIALOGS      "Dialogs" 
#define XML_KEY_VERSION		  "Version"
#define XML_KEY_NAME		  "name"
#define XML_KEY_NAMEVALUE_DES L"FileDescription"
#define XML_KEY_NAMEVALUE_LC L"LegalCopyright"
#define XML_KEY_VALUE		  "value"
#define  XML_KEY_STRINGS      "Strings" 
#define  XML_KEY_ID           "id"
#define  XML_KEY_TEXT         "text"
#define  XML_KEY_LEFT		  "left"
#define  XML_KEY_TOP		  "top"
#define  XML_KEY_WIDTH		  "width"
#define  XML_KEY_HEIGHT		  "height"
#define  XML_KEY_ALL		  "All Attrib"
#define  XML_KEY_KEY		  "key"


HFONT          CAmdEdt_LanguageMgr::m_hFont = NULL;
HINSTANCE      CAmdEdt_LanguageMgr::m_hInst = NULL;
iAmd_XmlElement * CAmdEdt_LanguageMgr::m_pXMLRoot = NULL;
LANGID         CAmdEdt_LanguageMgr::m_uMax = ID_LANGUAGE_DEFAULT;  
LANGID         CAmdEdt_LanguageMgr::m_uLanguage = ID_LANGUAGE_DEFAULT;
LANGID         CAmdEdt_LanguageMgr::m_uEmbededLanguage = ID_LANGUAGE_DEFAULT;

BOOL			CAmdEdt_LanguageMgr::m_bInitialize = FALSE;
BOOL			CAmdEdt_LanguageMgr::m_bDialog = FALSE;

CMutex g_LanguageMutex;








































_LANGFILE g_LanguageArray[] =
{
	{ ID_LANGUAGE_DEFAULT + 1, L"ae", L"Arabic", L"lang_ar_ae.xml" },
	{ ID_LANGUAGE_DEFAULT + 2, L"bg", L"Bulgarian", L"lang_bg_bg.xml" },
	{ ID_LANGUAGE_DEFAULT + 3, L"hu",  L"Hungarian", L"lang_hu_hu.xml" },
	{ ID_LANGUAGE_DEFAULT + 4, L"ca", L"Catalan", L"lang_ca_es.xml" },
	{ ID_LANGUAGE_DEFAULT + 5, L"cz", L"Czech", L"lang_cz_cz.xml" },
	{ ID_LANGUAGE_DEFAULT + 6, L"zh", L"Chinese-Simplified", L"lang_zh_cn.xml" },
	{ ID_LANGUAGE_DEFAULT + 7, L"tw", L"Chinese-Traditional", L"lang_tw_cn.xml" },
	{ ID_LANGUAGE_DEFAULT + 8, L"da", L"Danish", L"lang_da_dk.xml" },
	{ ID_LANGUAGE_DEFAULT + 9, L"nl", L"Dutch", L"lang_nl_nl.xml" },
	{ ID_LANGUAGE_DEFAULT + 10, L"en", L"English", L"lang_en_us.xml" },
	{ ID_LANGUAGE_DEFAULT + 11, L"et", L"Estonian", L"lang_et_ee.xml" },
	{ ID_LANGUAGE_DEFAULT + 12, L"fi", L"Finnish", L"lang_fi_fi.xml" },
	{ ID_LANGUAGE_DEFAULT + 13, L"fr", L"French", L"lang_fr_fr.xml" },
	{ ID_LANGUAGE_DEFAULT + 14, L"gl", L"Galician", L"lang_gl_es.xml" },
	{ ID_LANGUAGE_DEFAULT + 15, L"de", L"German", L"lang_de_de.xml" },
	{ ID_LANGUAGE_DEFAULT + 16, L"gr", L"Greek", L"lang_el_gr.xml" },
	{ ID_LANGUAGE_DEFAULT + 17, L"it", L"Italian", L"lang_it_it.xml" },
	{ ID_LANGUAGE_DEFAULT + 18, L"kr", L"Korean", L"lang_ko_kr.xml" },
	{ ID_LANGUAGE_DEFAULT + 19, L"lv", L"Latvian", L"lang_lv_lv.xml" },
	{ ID_LANGUAGE_DEFAULT + 20, L"lt", L"Lithuanian", L"lang_lt_lt.xml" },
	{ ID_LANGUAGE_DEFAULT + 21, L"no", L"Norwegian", L"lang_nb_no.xml" },
	{ ID_LANGUAGE_DEFAULT + 22, L"pl", L"Polish", L"lang_pl_pl.xml" },
	{ ID_LANGUAGE_DEFAULT + 23, L"pt", L"Portuguese", L"lang_pt_pt.xml" },
	{ ID_LANGUAGE_DEFAULT + 24, L"pt", L"Portuguese_Brazilian", L"lang_pt_br.xml" },
	{ ID_LANGUAGE_DEFAULT + 25, L"ro", L"Romanian", L"lang_ro_ro.xml" },
	{ ID_LANGUAGE_DEFAULT + 26, L"ru", L"Russian", L"lang_ru_ru.xml" },
	{ ID_LANGUAGE_DEFAULT + 27, L"si", L"Slovenian", L"lang_sl_si.xml" },
	{ ID_LANGUAGE_DEFAULT + 28, L"es", L"Spanish", L"lang_es_es.xml" },
	{ ID_LANGUAGE_DEFAULT + 29, L"se", L"Swedish", L"lang_sv_se.xml" },
	{ ID_LANGUAGE_DEFAULT + 30, L"tr", L"Turkish", L"lang_tr_tr.xml" },
	{ ID_LANGUAGE_DEFAULT + 31, L"he", L"Hebrew", L"lang_he_il.xml" },
	{ ID_LANGUAGE_DEFAULT + 32, L"jp", L"Japanese", L"lang_jp_jp.xml" },
	{ ID_LANGUAGE_DEFAULT + 33, L"th", L"Thai", L"lang_th_th.xml" },
	{ ID_LANGUAGE_DEFAULT + 34, L"va", L"Valencian", L"lang_va_es.xml" },
	{ ID_LANGUAGE_DEFAULT + 35, L"ie", L"Ireland", L"lang_ga_ie.xml" },
	{ ID_LANGUAGE_DEFAULT + 36, L"hk", L"Hong Kong", L"lang_hk_cn.xml" },
	{ ID_LANGUAGE_DEFAULT + 37, L"rs", L"Serbian", L"lang_sr_rs.xml" },
	{ ID_LANGUAGE_DEFAULT + 38, L"es_la", L"Spanish_Latin American", L"lang_es_la.xml" },
	{ ID_LANGUAGE_DEFAULT + 39, L"en_in", L"Englis_Indian", L"lang_en_in.xml" },
	{ ID_LANGUAGE_DEFAULT + 40, L"vi", L"Vietnamese", L"lang_vi_vn.xml" },
	{ ID_LANGUAGE_DEFAULT + 41, L"ms", L"Malay", L"lang_ms_my.xml" },
	{ ID_LANGUAGE_DEFAULT + 42, L"ch", L"Swiss German", L"lang_de_ch.xml" },

};
CString CAmdEdt_LanguageMgr::GetLanShortName(LANGID id)
{
	if (id <= 0) {
		return L"en";
	}
	int index = id;
	if (index > 0) {
		index--;
	}
	int nLang = sizeof(g_LanguageArray) / sizeof(struct _LANGFILE);
	if (index >= nLang) {
		index = nLang - 1;
	}
	return g_LanguageArray[index].lpShortName;
}

std::map<CString, CString > CAmdEdt_LanguageMgr::g_langsMap;

CAmdEdt_LanguageMgr::CAmdEdt_LanguageMgr(){

	m_pXMLRoot = NULL;
	g_langsMap.clear();
}

CAmdEdt_LanguageMgr::~CAmdEdt_LanguageMgr(){

	g_langsMap.clear();
}

void CAmdEdt_LanguageMgr::InitLangMap()
{
	










}

CString	CAmdEdt_LanguageMgr::GetLangTitleByName(CString wsName)
{
	CString csLangTitle = L"";
	std::map<CString, CString >::iterator iterStampsMap;
	for (iterStampsMap = g_langsMap.begin(); iterStampsMap != g_langsMap.end(); iterStampsMap++)
	{
		CString cwTemp = (CString)iterStampsMap->first;
		if (cwTemp == wsName)
		{
			csLangTitle = iterStampsMap->second;
			break;
		}
	}

	if (csLangTitle.IsEmpty())
		csLangTitle = wsName;

	return csLangTitle;
}

int CAmdEdt_LanguageMgr::CountLanType()
{
	return sizeof(g_LanguageArray) / sizeof(_LANGFILE);
}

BOOL CAmdEdt_LanguageMgr::GetLanItem(int index, LANITEM& item)
{
	int nLang = (int)(sizeof(g_LanguageArray) / sizeof(struct _LANGFILE));
	
	
	
	
	
	if (index >= 0 && index < nLang) {
		item.iLanguage = g_LanguageArray[index].iLanguage;
		item.lpShortName = g_LanguageArray[index].lpShortName;
		item.lpLangName = g_LanguageArray[index].lpLangName;
		item.lpFileName = g_LanguageArray[index].lpFileName;
		return  TRUE;
	}
	return FALSE;
}

void   CAmdEdt_LanguageMgr::SetDefaultLanguage(LANGID iLanguage){

	CString csId;
	csId.Format(L"%ud", iLanguage);
	CAmdEdt_RegisterMgr reg;
	reg.WriteProfileString(REG_SECTION_LANGUAGE, L"lang_id", csId);
	m_uLanguage = iLanguage;
}

void  CAmdEdt_LanguageMgr::ParserNameFromKey(CStdioFile &file, std::vector<CString>  &keylang){

}

LANGID  CAmdEdt_LanguageMgr::GetDefaultLanguageKey(){
	LANGID regLangId = GetDefaultLanguageOnInit();

	if(regLangId>0) return regLangId;
	return ID_LANGUAGE_DEFAULT;
}

void CAmdEdt_LanguageMgr::GetRestrictionsInKey(CString csFile, CString csItem, CString &csItemValue)
{
	int nPos = csFile.Find(csItem);
	if (nPos == -1)
		return;

	CString str = L"";
	str.Format(L"%s", L"\r");

	CString csTempFile = csFile.Mid(nPos + csItem.GetLength());
	const wchar_t* pWchar = wcsstr((LPCWSTR)csTempFile, (LPCWSTR)str);
	if (pWchar == NULL)
	{
		csItemValue = csFile.Mid(nPos + csItem.GetLength());
	}
	else
	{
		int nLineEndPos = pWchar - (wchar_t*)(LPCWSTR)csTempFile;
		csItemValue = csFile.Mid(nPos + csItem.GetLength(), nLineEndPos);
	}
}

LANGID  CAmdEdt_LanguageMgr::GetInstallLanguageId()
{
	LANGID  id = 0;

	CString strValue;
	strValue = CAmdEdt_RegUtil::RegGetString(HKEY_LOCAL_MACHINE, REG_INSTALLSECTION, L"installLangid");

	id = _wtoi(strValue);

	if (id>0)
		return id;

	return ID_LANGUAGE_DEFAULT;
}


LANGID  CAmdEdt_LanguageMgr::GetDefaultLanguage()
{
	LANGID  id = 0;
	CString strValue;
	CAmdEdt_RegisterMgr reg;
	strValue = reg.GetProfileString(REG_SECTION_LANGUAGE, L"lang_id", L"");
	id = _wtoi(strValue);
	if (id>0)
	{
		return id;
	}
	
	return ID_LANGUAGE_DEFAULT;
}

LANGID  CAmdEdt_LanguageMgr::GetDefaultLanguageOnInit()
{
	CString strValue;
	CAmdEdt_RegisterMgr reg;
	strValue = reg.GetProfileString(REG_SECTION_LANGUAGE, L"lang_id", L"");
	LANGID id = _wtoi(strValue);

	if (id>0){
		return id;
	}
	
	return ID_LANGUAGE_DEFAULT;
}

CString   CAmdEdt_LanguageMgr::GetLanguageXMLFileName(LANGID iLanguage){

	for (int i = 0; i < (sizeof(g_LanguageArray) / sizeof(struct _LANGFILE)); i++) {
		if (g_LanguageArray[i].iLanguage == iLanguage) {
			return  g_LanguageArray[i].lpFileName;
		}
	}
	return L"";
}


CString  CAmdEdt_LanguageMgr::GetCurrrentLanguageName(){
	CString csName = L"";
	if (m_uLanguage == ID_LANGUAGE_DEFAULT){
		csName = L"lang_en_us";
	}
	else{
		CString string = GetLanguageXMLFileName(m_uLanguage);
		int nPos = string.Find(L".xml");
		csName = string.Left(nPos);
	}
	return csName;

}


















static LPCWSTR _SiteLanguageTag(LANGID nAppLanguage)
{
	switch (nAppLanguage)
	{
	case LANGUAGE_NAME_ENGLISH:             return L"en";
	case LANGUAGE_NAME_JAPANESE:            return L"ja";
	case LANGUAGE_NAME_GERMAN:              return L"de";
	case LANGUAGE_NAME_FRENCH:              return L"fr";
	case LANGUAGE_NAME_SPANISH:             return L"es";
	case LANGUAGE_NAME_SPANISH_LATIN:       return L"es-419";
	case LANGUAGE_NAME_CHINESE_TRADITIONAL: return L"zh-TW";
	case LANGUAGE_NAME_HONGKONG:            return L"zh-HK";
	default:                                return L"";
	}
}

CString CAmdEdt_LanguageMgr::BuildSiteUrl(LPCTSTR pszPath, LPCTSTR pszQuery)
{
	
	CString strUrl = AmdGetSiteBaseUrl();
	while (!strUrl.IsEmpty() && strUrl.Right(1) == L'/')
	{
		strUrl.Delete(strUrl.GetLength() - 1);
	}
	if (strUrl.IsEmpty())
	{
		return CString();
	}

	LANGID nLang = GetCurrrentLanguage();
	if (nLang <= 0)
	{
		nLang = GetDefaultLanguage();
	}

	
	const BOOL bApiPath = (pszPath != NULL &&
	                       _tcsnicmp(pszPath, _T("/api/"), 5) == 0);

	const CString strLocale = bApiPath ? CString()
	                                   : AmdMapToSiteLocale(_SiteLanguageTag(nLang));
	if (!strLocale.IsEmpty())
	{
		strUrl += L"/";
		strUrl += strLocale;
	}

	if (pszPath != NULL)
	{
		strUrl += pszPath;
	}
	if (pszQuery != NULL && *pszQuery != L'\0')
	{
		











		if (*pszQuery != L'?' && *pszQuery != L'#')
		{
			strUrl += L"?";
		}
		strUrl += pszQuery;
	}
	return strUrl;
}

LANGID CAmdEdt_LanguageMgr::GetLanguageIDFromXMLFile(CString csXMLFile)
{
	int nLans = (sizeof(g_LanguageArray) / sizeof(struct _LANGFILE));
	for (int i = 0; i < nLans; i++){
		if (0 == csXMLFile.CompareNoCase(g_LanguageArray[i].lpFileName))
		{
			return  g_LanguageArray[i].iLanguage;
		}
	}
	return 0;
}

CString CAmdEdt_LanguageMgr::GetLanguageXMLFile(LANGID iLanguage){

	UINT dwLangID = CAmdEdt_LanguageMgr::GetCurrrentLanguage();
	CString csLangFileName = CAmdEdt_LanguageMgr::GetLanguageXMLFileName(dwLangID);
	if (csLangFileName.IsEmpty()) {
		csLangFileName = L"lang_en_us.xml";
	}
		
	int nPos = csLangFileName.Find(L".xml");
	csLangFileName = csLangFileName.Left(nPos);
	int nPos2 = csLangFileName.Find(L"lang_");
	CString wsLangDir = csLangFileName.Mid(nPos2 + 5);

	wchar_t tzPath[MAX_PATH];
	CString csFileName = L"";
	csFileName += GetLanguageXMLFileName(iLanguage);

	if (!csFileName.IsEmpty()){
		CString csFile = L"lang\\";
		if (wsLangDir.GetLength() > 0){
			csFile += wsLangDir;
			csFile += L"\\";
		}
		csFile += csFileName;
		GetModuleFileName(NULL, tzPath, MAX_PATH);
		lstrcpy(_StrRChr(tzPath, L'\\') + 1, csFile);
		return tzPath;
	}
	return L"";
}

CString ConvertString(CString wide_string){
	CString xml_string = wide_string;
	while (1){
		int nPos = xml_string.Find(L'\\');
		if (nPos >= 0 && nPos< xml_string.GetLength() - 1){
			wchar_t chr = xml_string.GetAt(nPos + 1);
			if (chr == L't'){
				xml_string.Delete(nPos + 1);
				xml_string.SetAt(nPos, L'\t');
			}
			else if (chr == L'n'){
				xml_string.Delete(nPos + 1);
				xml_string.SetAt(nPos, L'\n');
			}
			else{
				break;
			}
		}
		else
			break;
	}
	return xml_string;
}

CString  CAmdEdt_LanguageMgr::GetXMLString(iAmd_XmlElement *pRoot, LPCSTR lpModuleName, LPCSTR lpCatalogName,
	LPCWSTR lpSection, LPCWSTR lpKey, LPCSTR lpAttrib)
{
	CString xlm_string = L"";
	ASSERT(pRoot);
	if (lpModuleName == "" || lpCatalogName == "" || lpSection == L"") return L"";
	iAmd_XmlElement* pXMLModule = EnumXMLElementByTagName(pRoot, lpModuleName);
	if (!pXMLModule) return L"";
	iAmd_XmlElement* pXMLCatalog = EnumXMLElementByTagName(pXMLModule, lpCatalogName);
	if (!pXMLCatalog) return L"";
	iAmd_XmlElement* pXMLSection = EnumXMLElementByTagId(pXMLCatalog, lpSection);
	if (!pXMLSection) return L"";

	CString csKey = lpKey;
	if (csKey.IsEmpty() || (csKey == L"0" && m_bDialog))
	{
		CStringA csAttrs = lpAttrib;
		if(0 == csAttrs.CompareNoCase(XML_KEY_ALL)){
			if (TRUE == pXMLSection->HasAttr(XML_KEY_LEFT) &&
				TRUE == pXMLSection->HasAttr(XML_KEY_TOP) &&
				TRUE == pXMLSection->HasAttr(XML_KEY_WIDTH) &&
				TRUE == pXMLSection->HasAttr(XML_KEY_HEIGHT)){
				CString csContent = L"";
				csContent += ConvertString(pXMLSection->GetAttrValue(XML_KEY_TEXT));
				csContent += L"|||";
				csContent += ConvertString(pXMLSection->GetAttrValue(XML_KEY_LEFT));
				csContent += L"|||";
				csContent += ConvertString(pXMLSection->GetAttrValue(XML_KEY_TOP));
				csContent += L"|||";
				csContent += ConvertString(pXMLSection->GetAttrValue(XML_KEY_WIDTH));
				csContent += L"|||";
				csContent += ConvertString(pXMLSection->GetAttrValue(XML_KEY_HEIGHT));
				csContent += L"|||";
				return csContent;
			}
			else
				return ConvertString(pXMLSection->GetAttrValue(XML_KEY_TEXT));
		}
		else
			return ConvertString(pXMLSection->GetAttrValue(XML_KEY_TEXT));
	}

	return EnumXMLString(pXMLSection, lpKey, lpAttrib);
}

CString  CAmdEdt_LanguageMgr::GetXMLString(iAmd_XmlElement *pRoot,
	LPCSTR lpMouduleName,
	LPCWSTR lpSection,
	LPCWSTR lpKey,
	LPCSTR lpAttrib){

	CString xlm_string = L"";

	ASSERT(pRoot);
	if (lpMouduleName == "" || lpSection == L"") return L"";
	int nCount = pRoot->CountChildren();
	iAmd_XmlElement * pXMLModule = EnumXMLElementByTagName(pRoot, lpMouduleName);
	iAmd_XmlElement * pXMLSection = NULL;
	if (pXMLModule){
		pXMLSection = EnumXMLElementByTagId(pXMLModule, lpSection);
	}

	CString csKey = lpKey;
	if (csKey.IsEmpty() || (csKey == L"0" && m_bDialog)){

		if (pXMLSection){
			CStringA csAttrs = lpAttrib;
			if (0 == csAttrs.CompareNoCase(XML_KEY_ALL)){
				if (TRUE == pXMLSection->HasAttr(XML_KEY_LEFT) &&
					TRUE == pXMLSection->HasAttr(XML_KEY_TOP) &&
					TRUE == pXMLSection->HasAttr(XML_KEY_WIDTH) &&
					TRUE == pXMLSection->HasAttr(XML_KEY_HEIGHT)){
					CString csContent = L"";
					csContent += ConvertString(pXMLSection->GetAttrValue(XML_KEY_TEXT));
					csContent += L"|||";
					csContent += ConvertString(pXMLSection->GetAttrValue(XML_KEY_LEFT));
					csContent += L"|||";
					csContent += ConvertString(pXMLSection->GetAttrValue(XML_KEY_TOP));
					csContent += L"|||";
					csContent += ConvertString(pXMLSection->GetAttrValue(XML_KEY_WIDTH));
					csContent += L"|||";
					csContent += ConvertString(pXMLSection->GetAttrValue(XML_KEY_HEIGHT));
					csContent += L"|||";
					return csContent;
				}
				else
					return ConvertString(pXMLSection->GetAttrValue(XML_KEY_TEXT));
			}
			else
				return ConvertString(pXMLSection->GetAttrValue(XML_KEY_TEXT));
		}
	}

	if (pXMLSection){
		return EnumXMLString(pXMLSection, lpKey, lpAttrib);
	}
	return L"";

}

CString   CAmdEdt_LanguageMgr::EnumXMLString(iAmd_XmlElement* pElement, LPCWSTR lpName, LPCSTR lpAttrib){

	if (!pElement) return L"";
	
	iAmd_XmlElement * pResultElement = EnumXMLElementByTagId(pElement, lpName);
	if (pResultElement){
		CStringA csAttrs = lpAttrib;
		if (0 == csAttrs.CompareNoCase(XML_KEY_ALL)){
			if (
				TRUE == pResultElement->HasAttr(XML_KEY_LEFT) &&
				TRUE == pResultElement->HasAttr(XML_KEY_TOP) &&
				TRUE == pResultElement->HasAttr(XML_KEY_WIDTH) &&
				TRUE == pResultElement->HasAttr(XML_KEY_HEIGHT))
			{
				CString csContent = L"";
				csContent += ConvertString(pResultElement->GetAttrValue(XML_KEY_TEXT));
				csContent += L"|||";
				csContent += ConvertString(pResultElement->GetAttrValue(XML_KEY_LEFT));
				csContent += L"|||";
				csContent += ConvertString(pResultElement->GetAttrValue(XML_KEY_TOP));
				csContent += L"|||";
				csContent += ConvertString(pResultElement->GetAttrValue(XML_KEY_WIDTH));
				csContent += L"|||";
				csContent += ConvertString(pResultElement->GetAttrValue(XML_KEY_HEIGHT));
				csContent += L"|||";
				return csContent;
			}
			else
				return ConvertString(pResultElement->GetAttrValue(XML_KEY_TEXT));
		}
		else
			return ConvertString(pResultElement->GetAttrValue(XML_KEY_TEXT));
	}
	int nCount = pElement->CountChildren();
	for (int i = 0; i<nCount; i++){
		iAmd_XmlElement * pSubElement = pElement->GetElement(i);
		if (pSubElement){
			CString csLang = EnumXMLString(pSubElement, lpName, lpAttrib);
			if (!csLang.IsEmpty()) return csLang;
		}
	}
	return L"";
}

iAmd_XmlElement* CAmdEdt_LanguageMgr::EnumXMLElementByTagName(iAmd_XmlElement* pElement, LPCSTR lpName){
	if (!pElement) return NULL;
	int nCount = pElement->CountChildren();
	for (int i = 0; i<nCount; i++){
		iAmd_XmlElement * pSubElement = pElement->GetElement(i);
		if (pSubElement){
			CStringA csTag(pSubElement->GetTagName());
			if (0 == csTag.CompareNoCase(lpName)){
				return pSubElement;
			}
		}
	}
	return NULL;
}

iAmd_XmlElement*  CAmdEdt_LanguageMgr::EnumXMLElementByTagId(iAmd_XmlElement* pElement, LPCWSTR lpId){

	if (!pElement) return NULL;
	int nCount = pElement->CountChildren();
	for (int i = 0; i<nCount; i++){
		iAmd_XmlElement * pSubElement = pElement->GetElement(i);
		if (pSubElement){
			CString attr = pSubElement->GetAttrValue(XML_KEY_ID);
			if (0 == attr.CompareNoCase(lpId)){
				return pSubElement;
			}
		}
	}
	return NULL;
}

iAmd_XmlElement * CAmdEdt_LanguageMgr::CreateXMLRoot(CString csXMLFile, BOOL bOfficeLang){

	CFile file;
	iAmd_XmlElement * pXmlRoot = NULL;

	CStringA bsKey("AmindPDFLanPwd");
	if (file.Open(csXMLFile, CFile::modeRead | CFile::shareDenyNone)){
		int nCount = file.GetLength();
		BYTE * pBuf = new BYTE[nCount];
		int data_size = file.Read(pBuf, nCount);
		if (data_size> 0){
			CString csFilePath(csXMLFile);
		
			pXmlRoot = PDSDK_ParseXmlFromBuf(pBuf, data_size);
		}
		delete[] pBuf;
		file.Close();
	}
	return  pXmlRoot;
}


BOOL CAmdEdt_LanguageMgr::IsLocalConfig()
{
	if (!m_bInitialize){
		Initialize();
	}

	return TRUE;
}


BOOL CAmdEdt_LanguageMgr::GetLocalConfigInfo(LANGID& id, CString& csKeyLang)
{
	id = GetDefaultLanguage();

	UINT dwLangID = CAmdEdt_LanguageMgr::GetCurrrentLanguage();
	CString csLangFileName = CAmdEdt_LanguageMgr::GetLanguageXMLFileName(dwLangID);
	if (csLangFileName.IsEmpty())
		csLangFileName = L"lang_en_us.xml";
	int nPos = csLangFileName.Find(L".xml");
	csLangFileName = csLangFileName.Left(nPos);
	int nPos2 = csLangFileName.Find(L"lang_");
	csKeyLang = csLangFileName.Mid(nPos2 + 5);

	return TRUE;
}



void CAmdEdt_LanguageMgr::Initialize()
{
	LANGID  iLang = 0;
	if (NULL == m_pXMLRoot)
	{
		iLang = ListLanguage(NULL);
		m_uLanguage = iLang;
		CAmdEdt_LanguageMgr::ChangeinitLanguage(iLang);
		m_bInitialize = TRUE;
	}
	InitLangMap();
}







LANGID	CAmdEdt_LanguageMgr::GetSystemLocalLangID()
{
	LANGID nDefaut = LANGUAGE_NAME_DEFAULT;
	LANGID lid = GetSystemDefaultUILanguage();
	
	switch (lid)
	{
	case 0x0804:
		nDefaut = LANGUAGE_NAME_CHINESE_SIMPLIFIED;
		break;
	case 0x0404:
		nDefaut = LANGUAGE_NAME_CHINESE_TRADITIONAL;
		break;
	case 0x0c04:
		nDefaut = LANGUAGE_NAME_CHINESE_TRADITIONAL;
		break;
	case 0x0416:
		nDefaut = LANGUAGE_NAME_PORTUGUESE_BRAZILIAN;
	}

	if (nDefaut != LANGUAGE_NAME_DEFAULT)
		return nDefaut;

	WORD id = 0x3FF;
	
	lid = lid & id;

	switch (lid)
	{
	case 0x0007:
		nDefaut = LANGUAGE_NAME_GERMAN;
		break;
	case 0x000C:
		nDefaut = LANGUAGE_NAME_GALICIAN;
		break;
	case 0x000A:
		nDefaut = 38;
		break;
	case 0x0013:
		nDefaut = LANGUAGE_NAME_DUTCH;
		break;
	case 0x0010:
		nDefaut = LANGUAGE_NAME_ITALIAN;
		break;
	case 0x0019:
		nDefaut = LANGUAGE_NAME_RUSSIAN;
		break;
	case 0x0011:
		nDefaut = LANGUAGE_NAME_JAPANESE;
		break;
	case 0x0012:
		nDefaut = LANGUAGE_NAME_KOREAN;
		break;
	default:
		nDefaut = LANGUAGE_NAME_DEFAULT;
		break;
	}

	return nDefaut;
}

LANGID CAmdEdt_LanguageMgr::ListLanguage(HMENU hMenu)
{
	CAmdEdt_LanguageMgr::m_uMax = ID_LANGUAGE_DEFAULT;
	int nCount = sizeof(g_LanguageArray) / sizeof(struct _LANGFILE);
	m_uMax += nCount;

	LANGID nDefaut = GetDefaultLanguageKey();
	return nDefaut;




}




void CAmdEdt_LanguageMgr::ChangeLanguage(LANGID iLanguage, BOOL afterdown)
{
	if (!afterdown)
		return;

	int lanid = GetCurrrentLanguage();
	wchar_t tzPath[MAX_PATH];
	CString csFileName = L"";
	csFileName += GetLanguageXMLFileName(iLanguage);

	CString wsLangDir = L"";
	int nPos = csFileName.Find(L".xml");
	wsLangDir = csFileName.Left(nPos);
	int nPos2 = wsLangDir.Find(L"lang_");
	wsLangDir = wsLangDir.Mid(nPos2 + 5);

	CString csFile = L"lang\\";
	if (wsLangDir.GetLength() > 0)
	{
		csFile += wsLangDir;
		csFile += L"\\";
	}
	csFile += csFileName;
	GetModuleFileName(NULL, tzPath, MAX_PATH);
	lstrcpy(_StrRChr(tzPath, L'\\') + 1, csFile);

	CString wsMTSLangDir(tzPath);

	if (!wsMTSLangDir.IsEmpty())
	{
		if (_waccess(wsMTSLangDir, 0) == 0)
		{
			
		}
	}
}
void CAmdEdt_LanguageMgr::ChangeLanguageFromServer(LANGID iLanguage)
{
	
}


void CAmdEdt_LanguageMgr::ChangeinitLanguage(LANGID iLanguage)
{
	LANGID iLG;
	if ((iLanguage <= ID_LANGUAGE_DEFAULT) )
	{
		iLG = ID_LANGUAGE_DEFAULT;	
	}
	else
	{
		iLG = iLanguage;		
	}

	CString csFile = GetLanguageXMLFile(iLanguage);
	if (!csFile.IsEmpty() && iLanguage != m_uEmbededLanguage)
	{
		if (_waccess(csFile, 0) != 0)
		{
			
			iLG = ID_LANGUAGE_DEFAULT;
			SetDefaultLanguage(iLG);
		}
		
		
		if (_waccess(csFile, 0) == 0)
		{
			SetDefaultLanguage(iLG);
			ReleaseXMLRoot();
			m_pXMLRoot = CreateXMLRoot(csFile);
			
		}
		
	}
	else
	{
		ReleaseXMLRoot();
		SetDefaultLanguage(ID_LANGUAGE_DEFAULT);
	}
}


void CAmdEdt_LanguageMgr::ChangeLanguage(LANGID iLanguage)
{
	m_uLanguage = iLanguage;
	LANGID iLG;
	

	if ((iLanguage <= ID_LANGUAGE_DEFAULT) || (iLanguage > m_uMax))
	{
		iLG = ID_LANGUAGE_DEFAULT;	
	}
	else
	{
		iLG = iLanguage;		
	}

	CString csFile = GetLanguageXMLFile(iLanguage);
	if (!csFile.IsEmpty() && iLanguage != m_uEmbededLanguage) {
		if (_waccess(csFile, 0) == 0)
		{
			SetDefaultLanguage(iLG);
			ReleaseXMLRoot();
			m_pXMLRoot = CreateXMLRoot(csFile);
			
		}
	}
	else
	{
		ReleaseXMLRoot();
		SetDefaultLanguage(ID_LANGUAGE_DEFAULT);
	}

	g_langsMap.clear();
	InitLangMap();
}

void	CAmdEdt_LanguageMgr::TranslateMenu(HINSTANCE  hInstResource,
	CStringA bsModuleName, HMENU hMenu, LPCWSTR ptzResName)
{
	wchar_t tzSection[32];

	if (m_pXMLRoot)
	{
		
		if (IS_INTRESOURCE(ptzResName)){
			wsprintf(tzSection, L"%u", ptzResName);
		}
		else{
			lstrcpy(tzSection, ptzResName);
		}
		
		UpdateMenuFromResource(hInstResource, hMenu, ptzResName);
		UpdateMenuFromLanguage(hMenu, bsModuleName, tzSection);
	}
	else
	{
		UpdateMenuFromResource(hInstResource, hMenu, ptzResName);
	}
}

CString CAmdEdt_LanguageMgr::LoadString(CStringA bsModuleName, STRID strId)
{

	CString csText = L"";


	if (m_pXMLRoot)
	{
		g_LanguageMutex.Lock();
		wchar_t tzName[MAX_PATH];
		wsprintf(tzName, L"%u", strId);
		csText = GetXMLString(m_pXMLRoot, (LPCSTR)bsModuleName, XML_KEY_STRINGS, tzName, L"", XML_KEY_TEXT);
		g_LanguageMutex.Unlock();
	}

	if (csText.IsEmpty())
	{
		CString strRcText = L"";
		strRcText.LoadStringW(AfxGetInstanceHandle(), strId);
		csText = strRcText;


	}
	return csText;
}



void CAmdEdt_LanguageMgr::TranslateDialogItself(CStringA bsModuleName, CDialog * pDialog, LPCWSTR ptzResName)
{
	if (!m_pXMLRoot) return;

	wchar_t tzSection[32];
	if (IS_INTRESOURCE(ptzResName))
	{
		wsprintf(tzSection, L"%u", ptzResName);
	}
	else
	{
		lstrcpy(tzSection, ptzResName);
	}

	m_bDialog = TRUE;
	DLIALOG_CALLBACKDATA callbackData;
	callbackData.bsModuleName = bsModuleName;
	callbackData.wsSection = tzSection;
	CAmdEdt_LanguageMgr::UpdateDialogFromLanguage(pDialog->GetSafeHwnd(), &callbackData);
	m_bDialog = FALSE;

	iAmd_XmlElement* pXMLModule = EnumXMLElementByTagName(m_pXMLRoot, bsModuleName);
	if (!pXMLModule) return;

	iAmd_XmlElement* pXMLCatalog = EnumXMLElementByTagName(pXMLModule, XML_KEY_DIALOGS);
	if (!pXMLCatalog) return;

	iAmd_XmlElement* pXMLSection = EnumXMLElementByTagId(pXMLCatalog, tzSection);
	if (!pXMLSection) return;

	int nCount = pXMLSection->CountChildren();
	for (int i = 0; i<nCount; i++)
	{
		iAmd_XmlElement * pSubElement = pXMLSection->GetElement(i);
		if (pSubElement)
		{
			CString attr = pSubElement->GetAttrValue(XML_KEY_ID);
			CAmdEdt_LanguageMgr::UpdateDialogFromLanguage(pDialog->GetDlgItem(_wtoi(attr))->GetSafeHwnd(), &callbackData);
		}
	}
}



void CAmdEdt_LanguageMgr::TranslateDialog(CStringA bsModuleName, HWND hWnd, LPCWSTR ptzResName)
{
	if (!m_pXMLRoot) return;
	wchar_t tzSection[32];
	
	if (IS_INTRESOURCE(ptzResName))
	{
		wsprintf(tzSection, L"%u", ptzResName);
	}
	else
	{
		lstrcpy(tzSection, ptzResName);
	}
	
	m_bDialog = TRUE;
	
	DLIALOG_CALLBACKDATA callbackData;
	callbackData.bsModuleName = bsModuleName;
	callbackData.wsSection = tzSection;

	UpdateDialogFromLanguage(hWnd, &callbackData);

	m_bDialog = FALSE;
#ifndef _TRANSRECUR
	
	EnumChildWindows(hWnd, (WNDENUMPROC)UpdateDialogFromLanguage, (LPARAM)&callbackData);
#endif 

}






BOOL CAmdEdt_LanguageMgr::SetMenuString(HMENU hMenu, UINT uItemID, LPCWSTR ptzString, BOOL bByPosition)
{
	MENUITEMINFO miiItem;

	miiItem.cbSize = CDSIZEOF_STRUCT(MENUITEMINFO, cch);
#if (_WINVER >= 0x0410)
	miiItem.fMask = MIIM_STRING;
#else (_WINVER >= 0x0410)
	miiItem.fMask = MIIM_TYPE;
	miiItem.cch = 0;
	miiItem.dwTypeData = NULL;
	GetMenuItemInfo(hMenu, uItemID, bByPosition, &miiItem);
#endif (_WINVER >= 0x0410)
	miiItem.dwTypeData = (LPWSTR)ptzString;

	return SetMenuItemInfo(hMenu, uItemID, bByPosition, &miiItem);
}





void	CAmdEdt_LanguageMgr::UpdateMenuFromLanguage(HMENU hMenu, CStringA bsModuleName, LPCWSTR ptzSection, LPCWSTR ptzPath)
{
	INT i;
	INT iNum;
	wchar_t tzName[256];
	wchar_t tzText[1024];
	MENUITEMINFO miiItem;
	
	miiItem.cbSize = CDSIZEOF_STRUCT(MENUITEMINFO, cch);
	miiItem.fMask = MIIM_SUBMENU | MIIM_ID;
	iNum = GetMenuItemCount(hMenu);
	for (i = 0; i < iNum; i++)
	{
		
		GetMenuItemInfo(hMenu, i, TRUE, &miiItem);
		if (miiItem.wID)
		{
			
			if (miiItem.hSubMenu)
			{
				CString str = ptzSection;
				if (L"128" == str || L"129" == str)
				{
					if ((miiItem.wID <= 5055) || (miiItem.wID >= 5055 + 50) &&
						(miiItem.wID <= 65535) || (miiItem.wID >= 65535 + 50))
					{
						GetMenuString(hMenu, i, tzText, _NumberOf(tzText), MF_BYPOSITION);

						for (int i = 0; i<(int)wcslen(tzText); i++)
						{
							if (tzText[i] == L'\t')
							{
								for (int j = wcslen(tzText); j>i; j--)
									tzText[j + 1] = tzText[j];
								tzText[i] = L'\\';
								tzText[i + 1] = L't';
							}
						}
					}
					wsprintf(tzName, L"%s", tzText);

				}
				else
					wsprintf(tzName, L"%s|%u", ptzPath, i);

			}
			else
			{
				wsprintf(tzName, L"%u", miiItem.wID);
			}
			
			CString csText = GetXMLString(m_pXMLRoot, (LPCSTR)bsModuleName, XML_KEY_MENUS, ptzSection, tzName, XML_KEY_TEXT);
			CString csName = tzName;
			if (!csText.IsEmpty()){
				SetMenuString(hMenu, i, csText, TRUE);
			}
			
			if (miiItem.hSubMenu)
			{
				UpdateMenuFromLanguage(miiItem.hSubMenu, bsModuleName, ptzSection, tzName);
			}
		}
	}
}


void CAmdEdt_LanguageMgr::UpdateMenuFromResource(HINSTANCE hInstResource, HMENU hMenu, LPCWSTR ptzResName)
{
	
	PBYTE p;
	PBYTE pbEnd;
	BOOL bMenuEx;
	WORD wOptions;
	DWORD dwMenuID;
	HRSRC hResource;
	HGLOBAL hGlobal;
	wchar_t tzText[1024];
	MENUITEMINFO miiItem;
	
	miiItem.cbSize = CDSIZEOF_STRUCT(MENUITEMINFO, cch);
	miiItem.fMask = MIIM_SUBMENU | MIIM_ID;
	GetMenuItemInfo(hMenu, 0, TRUE, &miiItem);
	
	INT i = 0;					
	INT iPos[32] = { 0 };			
	BOOL bHilite[32] = { FALSE };	
	HMENU hMenus[32] = { hMenu };	
	
	hResource = FindResource(hInstResource, ptzResName, RT_MENU);
	
	hGlobal = LoadResource(hInstResource, hResource);
	
	
	p = (PBYTE)LockResource(hGlobal);
	pbEnd = p + SizeofResource(hInstResource, hResource);
	bMenuEx = ((PMENUITEMTEMPLATEHEADER)p)->versionNumber;

	
	p += ((PMENUITEMTEMPLATEHEADER)p)->offset + sizeof(MENUITEMTEMPLATEHEADER);
	if (bMenuEx)
	{
		p += sizeof(DWORD);
	}
	
	while (p < pbEnd)
	{
		
		if (bMenuEx)
		{
			p += 3 * sizeof(DWORD);
			dwMenuID = *((PDWORD)p);
			p += sizeof(DWORD)+sizeof(WORD);
		}
		else
		{
			wOptions = *((PWORD)p);
			p += sizeof(WORD);
			if ((wOptions & MF_POPUP) == FALSE)
			{
				dwMenuID = *((PWORD)p);
				p += sizeof(WORD);
			}
		}
		
		for (_WStrToStr(tzText, (PWSTR)p); *((PWSTR)p); p += sizeof(WCHAR));
		p += sizeof(WCHAR);

		if (bMenuEx)
		{
			
			SetMenuString(hMenu, dwMenuID, tzText);
		}
		else
		{
			
			
			iPos[i]++;
			if (wOptions & MF_POPUP)
			{
				SetMenuString(hMenus[i], iPos[i] - 1, tzText, TRUE);
				
				bHilite[i] = wOptions & MF_HILITE;
				hMenus[i + 1] = GetSubMenu(hMenus[i], iPos[i] - 1);
				i++;
				iPos[i] = 0;
			}
			else
			{
				
				
				SetMenuString(hMenus[i], dwMenuID, tzText);

				if (wOptions & MF_HILITE)
				{
					
					for (i--; (i >= 0) && bHilite[i]; i--);
					if (i < 0)
					{
						break;
					}
				}
			}
		}
	}
	FreeResource(hGlobal);
}

void CAmdEdt_LanguageMgr::ReleaseXMLRoot()
{
	if (m_pXMLRoot != NULL)
	{
		delete m_pXMLRoot;
		m_pXMLRoot = NULL;
	}
}


void CAmdEdt_LanguageMgr::GetArrribText(CString csText, CString &csTitle, int &nLeftPos, int &nTopPos, int &nWidth, int &nHeight)
{
	if (csText.IsEmpty()) return;
	if (-1 == csText.Find(L"|||"))
	{
		csTitle = csText;
		return;
	}
	CString csLeftPos = L"";
	CString csTopPos = L"";
	CString csWidth = L"";
	CString csHeight = L"";
	int nStartPos = 0;
	BOOL bText = FALSE;
	BOOL bLeft = FALSE;
	BOOL bTop = FALSE;
	BOOL bWidth = FALSE;
	BOOL bHeight = FALSE;
	while (csText.Find(L"|||") != -1)
	{
		nStartPos = csText.Find(L"|||");
		if (csTitle.IsEmpty() && !bText)
		{
			csTitle = csText.Left(nStartPos);
			bText = TRUE;
		}
		else if (csLeftPos.IsEmpty() && !bLeft)
		{
			csLeftPos = csText.Left(nStartPos);
			bLeft = TRUE;
		}
		else if (csTopPos.IsEmpty() && !bTop)
		{
			csTopPos = csText.Left(nStartPos);
			bTop = TRUE;
		}
		else if (csWidth.IsEmpty() && !bWidth)
		{
			csWidth = csText.Left(nStartPos);
			bWidth = TRUE;
		}
		else if (csHeight.IsEmpty() && !bHeight)
		{
			csHeight = csText.Left(nStartPos);
			bHeight = TRUE;
		}
		csText = csText.Right(csText.GetLength() - nStartPos - 3);
	}
	if (!csLeftPos.IsEmpty())
	{
		int nTemp = _wtoi((const wchar_t *)(LPCWSTR)csLeftPos);
		if (nTemp >= 0)
			nLeftPos = nTemp;
	}
	if (!csTopPos.IsEmpty())
	{
		int nTemp = _wtoi((const wchar_t *)(LPCWSTR)csTopPos);
		if (nTemp >= 0)
			nTopPos = nTemp;
	}
	if (!csWidth.IsEmpty())
	{
		int nTemp = _wtoi((const wchar_t *)(LPCWSTR)csWidth);
		if (nTemp>0)
			nWidth = nTemp;
	}
	if (!csHeight.IsEmpty())
	{
		int nTemp = _wtoi((const wchar_t *)(LPCWSTR)csHeight);
		if (nTemp>0)
			nHeight = nTemp;
	}
}





static HWND _FindEnclosingDialog(HWND hWnd)
{
	HWND h = hWnd;
	WCHAR szClass[64];
	while (h) {
		szClass[0] = L'\0';
		if (::GetClassNameW(h, szClass, 64) > 0 && lstrcmpiW(szClass, L"#32770") == 0) {
			return h;
		}
		h = ::GetParent(h);
	}
	return NULL;
}


BOOL CALLBACK CAmdEdt_LanguageMgr::UpdateDialogFromLanguage(HWND hWnd, DLIALOG_CALLBACKDATA* pCallbackData)
{
	

	ASSERT(pCallbackData);
	wchar_t tzName[MAX_PATH];

	
	wsprintf(tzName, L"%u", GetDlgCtrlID(hWnd));

	
	WCHAR szName[MAX_PATH];
	WCHAR szPaName[MAX_PATH];
	GetClassName(hWnd, szName, MAX_PATH);
	GetClassName(GetParent(hWnd), szPaName, MAX_PATH);

	CString strName = szName;
	CString strPaName = szPaName;
	if (!strPaName.CompareNoCase(L"SysIPAddress32") && !strName.CompareNoCase(L"Edit"))
	{
		return TRUE;
	}

	
	CString csText = GetXMLString(m_pXMLRoot, (LPCSTR)pCallbackData->bsModuleName, XML_KEY_DIALOGS,
		(LPCWSTR)pCallbackData->wsSection, tzName, XML_KEY_ALL);
	CString csTitle = L"";
	int nLeftPos = -1;
	int nTopPos = -1;
	int nWidth = -1;
	int nHeight = -1;

	GetArrribText(csText, csTitle, nLeftPos, nTopPos, nWidth, nHeight);

	

	if (nLeftPos != -1 && nTopPos != -1 && nWidth != -1 && nHeight != -1)
	{
		
		
		
		
		
		HWND hDlgWnd = _FindEnclosingDialog(hWnd);
		if (!hDlgWnd) {
			hDlgWnd = ::GetAncestor(hWnd, GA_ROOT);
		}
		RECT rcUnits = { nLeftPos, nTopPos, nLeftPos + nWidth, nTopPos + nHeight };
		if (hDlgWnd && ::MapDialogRect(hDlgWnd, &rcUnits)) {
			nLeftPos = rcUnits.left;
			nTopPos = rcUnits.top;
			nWidth = rcUnits.right - rcUnits.left;
			nHeight = rcUnits.bottom - rcUnits.top;
		}

		if (nLeftPos == 0 && nTopPos == 0)
		{
			SetWindowPos(hWnd, NULL, nLeftPos, nTopPos, nWidth, nHeight, SWP_NOMOVE | SWP_NOACTIVATE | SWP_NOZORDER);
		}
		else
		{
			SetWindowPos(hWnd, NULL, nLeftPos, nTopPos, nWidth, nHeight, SWP_NOACTIVATE | SWP_NOZORDER);
		}
	}

	if (!csTitle.IsEmpty())
	{
		SetWindowText(hWnd, csTitle);
	}
#ifdef _TRANSRECUR
	
	DLIALOG_CALLBACKDATA callbackData;
	callbackData.bsModuleName = pCallbackData->bsModuleName;
	callbackData.wsSection = ptzSection;
	EnumChildWindows(hWnd, (WNDENUMPROC)UpdateDialogFromLanguage1, (LPARAM)&callbackData);
#endif
	return TRUE;
}









































































































































































