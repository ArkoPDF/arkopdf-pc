#include "pch.h"
#include "AmindPDF.h"
#include "Translator.h"
#include "Resource.h"
#include "Amd_Language.h"

static _EnginInfo _TransEngines[] = {
	{IDS_AI, ENGINE_TRANS_AI},



};

static _TransLanInfo _TransLans[] = {
	{IDS_TRANSE_LAN_AUTO, 0},
	{IDS_TRANSE_LAN_ARABIC, LANGUAGE_NAME_ARABIC},



{IDS_TRANSE_LAN_CHINESEPRC, LANGUAGE_NAME_CHINESE_SIMPLIFIED},
{IDS_TRANSE_LAN_CHINESETW, LANGUAGE_NAME_CHINESE_TRADITIONAL},




{IDS_TRANSE_LAN_FRENCH, LANGUAGE_NAME_FRENCH},

{IDS_TRANSE_LAN_GERMAN, LANGUAGE_NAME_GERMAN},
{IDS_TRANSE_LAN_GEEK, LANGUAGE_NAME_GREEK},
{IDS_TRANSE_LAN_ITALIC, LANGUAGE_NAME_ITALIAN},
{IDS_TRANSE_LAN_KOREAN, LANGUAGE_NAME_KOREAN},




{IDS_TRANSE_LAN_PORTUGESE, LANGUAGE_NAME_PORTUGUESE},

{IDS_TRANSE_LAN_RUSSIAN, LANGUAGE_NAME_RUSSIAN},

{IDS_TRANSE_LAN_SPANISH, LANGUAGE_NAME_SPANISH},

{IDS_TRANSE_LAN_TURKISH, LANGUAGE_NAME_TURKISH},

{IDS_TRANSE_LAN_JAPANESE, LANGUAGE_NAME_JAPANESE},
{IDS_TRANSE_LAN_THAI, LANGUAGE_NAME_THAI},

{IDS_TRANSE_LAN_IRELAND, LANGUAGE_NAME_IRELAND},

{IDS_TRANSE_LAN_ENGLISH, LANGUAGE_NAME_ENGLISH}
};

void _LoadTransEngines(CMyComboBox& cmb)
{
	int nEngs = sizeof(_TransEngines) / sizeof(_EnginInfo);
	for (int i = 0; i < nEngs; i++) {
		CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", _TransEngines[i].uEngineTitleID);
		int n = cmb.AddString(cs);
		cmb.SetItemData(n, _TransEngines[i].iEngineID);
	}
	
}
int  _CountEngines(){
	return sizeof(_TransEngines) / sizeof(_EnginInfo);
}
BOOL _GetEngine(int iEngin, int& iEnginID, UINT& uTitleID)
{
	int nEngs = sizeof(_TransEngines) / sizeof(_EnginInfo);
	if (iEngin < 0 || iEngin > nEngs) {
		return FALSE;
	}
	iEnginID = _TransEngines[iEngin].iEngineID;
	uTitleID = _TransEngines[iEngin].uEngineTitleID;
	return TRUE;
}
void _LoadTransLans(CMyComboBox& cmb) {
	int nEngs = sizeof(_TransLans) / sizeof(_TransLanInfo);
	for (int i = 0; i < nEngs; i++) {
		CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", _TransLans[i].uLanTitleID);
		int n = cmb.AddString(cs);
		cmb.SetItemData(n, _TransLans[i].iLanID);
	}
}
CString _GetLanTitle(int iLanID)
{
	int nEngs = sizeof(_TransLans) / sizeof(_TransLanInfo);
	for (int i = 0; i < nEngs; i++) {
		if (iLanID == _TransLans[i].iLanID) {
			return CAmdEdt_LanguageMgr::LoadString("AmindPDF", _TransLans[i].uLanTitleID);
		}
	}
	return L"";
}

int _CountLangs() {
	return sizeof(_TransLans) / sizeof(_TransLanInfo);
}
BOOL _GetLang(int iLan, int& iLanID, UINT& uTitleID)
{
	int nLans = sizeof(_TransLans) / sizeof(_TransLanInfo);
	if (iLan < 0 || iLan > nLans) {
		return FALSE;
	}
	iLanID = _TransLans[iLan].iLanID;
	uTitleID = _TransLans[iLan].uLanTitleID;
	return TRUE;
}

CString _GetEnginTitle(int iEngine)
{
	int nEngs = sizeof(_TransEngines) / sizeof(_EnginInfo);
	for (int i = 0; i < nEngs; i++) {
		if (iEngine == _TransEngines[i].iEngineID) {
			return CAmdEdt_LanguageMgr::LoadString("AmindPDF", _TransEngines[i].uEngineTitleID);
		}
	}
	return L"";
}

struct _LanCodeMapItem{
	LPCSTR pszCodeAI;
	LPCSTR pszCodeBaidu;
	LPCSTR pszCodeGoogle;
	LPCSTR pszCodeBing;
	LPCSTR pszCodeDeepl;
	LPCSTR pszCodeYoudao;
	LPCSTR pszCodeTencent;
	






	LPCSTR pszCodeBCP47;
	int iLan;
};
static _LanCodeMapItem _TransLanCodeMap[] = {
{"en","auto", "auto", "", "", "", "auto", "", 0},
{"ar","arabic", "ara", "ar", "", "", "ar", "", LANGUAGE_NAME_ARABIC},
{"bg","bulgarian", "bul", "bg", "", "", "bg", "", LANGUAGE_NAME_BULGARIAN},
{"hu","huangarian", "hu", "hu", "", "", "hu", "", LANGUAGE_NAME_HUNGARIAN},
{"cs","czech", "cs", "cs", "", "", "cs", "", LANGUAGE_NAME_CZECH},
{"zh-CN","chinese", "zh", "zh", "", "", "zh-CHS", "", LANGUAGE_NAME_CHINESE_SIMPLIFIED},
{"zh-TW","Traditional Chinese", "cht", "zh_TW", "", "", "zh-CHT", "", LANGUAGE_NAME_CHINESE_TRADITIONAL},
{"da","danish", "dan", "da", "", "", "da", "", LANGUAGE_NAME_DANISH},
{"nl","dutch", "nl", "nl", "", "", "nl", "", LANGUAGE_NAME_DUTCH},
{"et","estonian", "est", "et", "", "", "et", "", LANGUAGE_NAME_ESTONIAN},
{"fi","finnish", "fin", "fi", "", "", "fi", "", LANGUAGE_NAME_FINNISH},
{"fr","french", "fra", "fr", "", "", "fr", "", LANGUAGE_NAME_FRENCH},
{"gl","galician", "glg", "gl", "", "", "gl", "", LANGUAGE_NAME_GALICIAN},
{"de","german", "de", "de", "", "", "de", "", LANGUAGE_NAME_GERMAN},
{"el","geek", "el", "el", "", "", "el", "", LANGUAGE_NAME_GREEK},
{"it","italian", "it", "it", "", "", "it", "", LANGUAGE_NAME_ITALIAN},
{"ko","korean", "kor", "ko", "", "", "ko", "", LANGUAGE_NAME_KOREAN},
{"lv","latvian", "lav", "lv", "", "", "lv", "", LANGUAGE_NAME_LATVIAN},
{"lt","lithuanian", "lit", "lt", "", "", "lt", "", LANGUAGE_NAME_LITHUANIAN},
{"nb","norwegian", "nor", "no", "", "", "no", "", LANGUAGE_NAME_NORWEGIAN},
{"pl","polish", "pl", "pl", "", "", "pl", "", LANGUAGE_NAME_POLISH},
{"pt","portuguese", "pt", "pt", "", "", "pt", "", LANGUAGE_NAME_PORTUGUESE},
{"ro","romanian", "rom", "ro", "", "", "ro", "",  LANGUAGE_NAME_ROMANIAN},
{"ru","russian", "ru", "ru", "", "", "ru", "", LANGUAGE_NAME_RUSSIAN},
{"sl","slovenian", "slo", "sl", "", "", "sl", "", LANGUAGE_NAME_SLOVENIAN},
{"es","spanish", "spa", "es", "", "", "es", "", LANGUAGE_NAME_SPANISH},
{"sv","swedish", "swe", "sv", "", "", "sv", "", LANGUAGE_NAME_SWEDISH},
{"tr","turkish", "tr", "tr", "", "", "tr", "", LANGUAGE_NAME_TURKISH},
{"he","hebrew", "heb", "he", "", "", "he", "", LANGUAGE_NAME_HEBREW},
{"ja","japanese", "jp", "jp", "", "", "ja", "", LANGUAGE_NAME_JAPANESE},
{"th","thai", "th", "th", "", "", "th", "", LANGUAGE_NAME_THAI},
{"ca","valencian", "cat", "ca", "", "", "ca", "", LANGUAGE_NAME_VALENCIAN},
{"ga","ireland", "gle", "ga", "", "", "ga", "", LANGUAGE_NAME_IRELAND},
{"sr","serbian", "srp", "sr", "", "", "sr-Cyrl", "", LANGUAGE_NAME_SERBIAN},
{"en","english", "en", "en", "", "", "en", "", LANGUAGE_NAME_ENGLISH}
};
LPCSTR _LoadLanCode(int iEngine, int iLan)
{
	int nLans = sizeof(_TransLanCodeMap) / sizeof(_LanCodeMapItem);
	for (int i = 0; i < nLans; i++) {
		if (_TransLanCodeMap[i].iLan == iLan) {
			switch (iEngine) {
			case ENGINE_TRANS_GOOGLE:
				return _TransLanCodeMap[i].pszCodeGoogle;
			case ENGINE_TRANS_DEEPL:
				return _TransLanCodeMap[i].pszCodeDeepl;
			case ENGINE_TRANS_BING:
				return _TransLanCodeMap[i].pszCodeBing;
			case ENGINE_TRANS_BAIDU:
				return _TransLanCodeMap[i].pszCodeBaidu;
			case ENGINE_TRANS_360:
				return "";
			case ENGINE_TRANS_YOUDAO:
				return _TransLanCodeMap[i].pszCodeYoudao;
			case ENGINE_TRANS_AI:
				return _TransLanCodeMap[i].pszCodeAI;
			default:
				return "en";
			}
		}
	}

	return "en";
}


LPCSTR _LoadLanBCP47(int iLan)
{
	int nLans = sizeof(_TransLanCodeMap) / sizeof(_LanCodeMapItem);
	for (int i = 0; i < nLans; i++) {
		if (_TransLanCodeMap[i].iLan == iLan) {
			return _TransLanCodeMap[i].pszCodeBCP47;
		}
	}
	return NULL;
}

