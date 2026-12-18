#pragma once
#include <vector>
class iAmd_XmlElement;


#ifndef DS_SHELLFONT
#define DS_SHELLFONT		0x00000048L
#endif



#define	 ID_LANGUAGE_DEFAULT            0




#define LANGUAGE_NAME_DEFAULT              0                      
#define LANGUAGE_NAME_ARABIC               1
#define LANGUAGE_NAME_BULGARIAN            2
#define LANGUAGE_NAME_HUNGARIAN            3
#define LANGUAGE_NAME_CATALAN              4
#define LANGUAGE_NAME_CZECH                5
#define LANGUAGE_NAME_CHINESE_SIMPLIFIED   6
#define LANGUAGE_NAME_CHINESE_TRADITIONAL  7
#define LANGUAGE_NAME_DANISH               8
#define LANGUAGE_NAME_DUTCH                9
#define LANGUAGE_NAME_ENGLISH              10
#define LANGUAGE_NAME_ESTONIAN             11
#define LANGUAGE_NAME_FINNISH              12
#define LANGUAGE_NAME_FRENCH               13
#define LANGUAGE_NAME_GALICIAN             14
#define LANGUAGE_NAME_GERMAN               15
#define LANGUAGE_NAME_GREEK                16
#define LANGUAGE_NAME_ITALIAN              17
#define LANGUAGE_NAME_KOREAN               18
#define LANGUAGE_NAME_LATVIAN              19
#define LANGUAGE_NAME_LITHUANIAN           20
#define LANGUAGE_NAME_NORWEGIAN            21
#define LANGUAGE_NAME_POLISH               22
#define LANGUAGE_NAME_PORTUGUESE           23
#define LANGUAGE_NAME_PORTUGUESE_BRAZILIAN 24
#define LANGUAGE_NAME_ROMANIAN             25
#define LANGUAGE_NAME_RUSSIAN              26
#define LANGUAGE_NAME_SLOVENIAN            27
#define LANGUAGE_NAME_SPANISH              28
#define LANGUAGE_NAME_SWEDISH              29
#define LANGUAGE_NAME_TURKISH              30
#define LANGUAGE_NAME_HEBREW               31
#define LANGUAGE_NAME_JAPANESE             32
#define LANGUAGE_NAME_THAI                 33
#define LANGUAGE_NAME_VALENCIAN            34
#define LANGUAGE_NAME_IRELAND				35
#define LANGUAGE_NAME_HONGKONG				36
#define LANGUAGE_NAME_SERBIAN				37
#define LANGUAGE_NAME_SPANISH_LATIN			38
#define LANGUAGE_NAME_INDIANENGLISH        39



typedef  WORD   LANGID;
typedef  int    STRID;

#include <map>
class CFX_ResourceMgr;


typedef struct _LANGFILE{
	LANGID iLanguage;
	LPCWSTR lpShortName;
	LPCWSTR lpLangName;
	LPCWSTR lpFileName;
}LANITEM;

typedef struct _DLIALOG_CALLBACKDATA
{
	CStringA bsModuleName;
	CString wsSection;
}DLIALOG_CALLBACKDATA;



class CAmdEdt_LanguageMgr
{
public:
	CAmdEdt_LanguageMgr();
	~CAmdEdt_LanguageMgr();
	static LANGID	GetSystemLocalLangID();
	static CString GetLanShortName(LANGID id);
public:

	static void					TranslateMenu(HINSTANCE  hInstResource, CStringA bsModuleName, HMENU hMenu, LPCWSTR ptzResName);

	

	

	static void					TranslateDialog(CStringA bsModuleName, HWND hWnd, LPCWSTR ptzResName);

	static void					TranslateDialogItself(CStringA bsModuleName, CDialog * pDialog, LPCWSTR ptzResName);
	

	static CString       LoadString(CStringA bsModuleName, STRID strId);
public:
	
	static BOOL					SetMenuString(HMENU hMenu, UINT uItemID, LPCWSTR ptzString, BOOL bByPosition = FALSE);

	
	static void					UpdateMenuFromLanguage(HMENU hMenu, CStringA bsModuleName, LPCWSTR ptzSection, LPCWSTR ptzPath = L"");

	
	static void					UpdateMenuFromResource(HINSTANCE hInstResource, HMENU hMenu, LPCWSTR ptzResName);


	static void					ReleaseXMLRoot();

	
	static BOOL  CALLBACK		UpdateDialogFromLanguage(HWND hWnd, DLIALOG_CALLBACKDATA* pCallbackData);

	









public:
	static int					CountLanType();
	static BOOL					GetLanItem(int index, LANITEM& item);
	static LANGID				GetEmbededLanguage(){ return m_uEmbededLanguage; }
	static void					Initialize();
	static void					SetDefaultLanguage(LANGID iLanguage);
	static LANGID				GetDefaultLanguage();
	static LANGID				GetDefaultLanguageOnInit();
	static LANGID				GetDefaultLanguageKey();
	static LANGID				GetInstallLanguageId();
	static void					ParserNameFromKey(CStdioFile &file, std::vector<CString>  &keylang);
	static LANGID				GetCurrrentLanguage(){ return m_uLanguage; }
	static CString       GetCurrrentLanguageName();
	
	
	
	static CString			BuildSiteUrl(LPCTSTR pszPath, LPCTSTR pszQuery = NULL);
	static BOOL			        GetLocalConfigInfo(LANGID& id, CString& csKeyLang);
	static BOOL			        IsLocalConfig();

	
	static LANGID				GetLanguageIDFromXMLFile(CString csXMLFile);
	static CString		GetLanguageXMLFile(LANGID iLanguage);
	static CString		GetLanguageXMLFileName(LANGID iLanguage);
	static iAmd_XmlElement*		CreateXMLRoot(CString csXMLFile, BOOL bOfficeLang = TRUE);
	static CString       GetXMLString(iAmd_XmlElement *pRoot, LPCSTR lpMouduleName, LPCWSTR lpSection, LPCWSTR lpKey, LPCSTR lpAttrib);
	static CString       GetXMLString(iAmd_XmlElement *pRoot, LPCSTR lpModuleName, LPCSTR lpCatalogName,
		LPCWSTR lpSection, LPCWSTR lpKey, LPCSTR lpAttrib);
	static iAmd_XmlElement*		EnumXMLElementByTagName(iAmd_XmlElement* pElement, LPCSTR lpName);
	static iAmd_XmlElement*		EnumXMLElementByTagId(iAmd_XmlElement* pElement, LPCWSTR lpId);
	static CString       EnumXMLString(iAmd_XmlElement* pElement, LPCWSTR lpName, LPCSTR lpAttrib);

	static void					GetArrribText(CString csText, CString &csTitle, int &nLeftPos,
		int &nTopPos, int &nWidth, int &nHeight);


public:
	static LANGID				ListLanguage(HMENU hMenu);
	static void					ChangeinitLanguage(LANGID iLanguage);
	static void					ChangeLanguage(LANGID iLanguage);
	static void					ChangeLanguage(LANGID iLanguage, BOOL afterdown);
	
	static void					ChangeLanguageFromServer(LANGID iLanguage);
	static void				    GetRestrictionsInKey(CString csFile, CString csItem, CString &csItemValue);


private:
	static	BOOL				m_bDialog;

	static HFONT				m_hFont; 
	static HINSTANCE			m_hInst; 
	static iAmd_XmlElement* m_pXMLRoot;
	static LANGID				m_uMax;   
	static LANGID				m_uLanguage;
	static LANGID				m_uEmbededLanguage; 
	static BOOL					m_bInitialize;
	static BOOL				    m_uOfficeLang; 
	static std::map<CString, CString > g_langsMap;
	static void						InitLangMap();
	static CString			GetLangTitleByName(CString wsName);
};


