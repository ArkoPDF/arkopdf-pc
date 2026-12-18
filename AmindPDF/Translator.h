#pragma once
#include "floatwnd/CMyComboBox.h"
class IPDF_Document;
class IPDF_Page;

#define ENGINE_TRANS_NONE		0
#define ENGINE_TRANS_GOOGLE		1
#define ENGINE_TRANS_DEEPL		2
#define ENGINE_TRANS_BING		3
#define ENGINE_TRANS_BAIDU		4
#define ENGINE_TRANS_360		5
#define ENGINE_TRANS_YOUDAO		6
#define ENGINE_TRANS_AI			7

#define ID_COMB_ENGINE 1111
#define ID_COMB_LANFROM 1112
#define ID_COMB_LANTO 1113

struct _EnginInfo {
	UINT uEngineTitleID;
	int iEngineID;
};
struct _TransLanInfo {
	UINT uLanTitleID;
	int iLanID;
};

void _LoadTransEngines(CMyComboBox& cmb);
int _CountEngines();
BOOL _GetEngine(int iEngin, int& iEnginID, UINT& uTitleID);
void _LoadTransLans(CMyComboBox& cmb);
LPCSTR _LoadLanCode(int iEngine, int iLan);

LPCSTR _LoadLanBCP47(int iLan);
CString _GetLanTitle(int iLanID);
int _CountLangs();
BOOL _GetLang(int iLan, int& iLanID, UINT& uTitleID);
CString _GetEnginTitle(int iEngine);





#define TRANS_NTYPE_SELECTION 0
#define TRANS_NTYPE_EXPLAIN   3
#define TRANS_NTYPE_SUMMARY   4
#define TRANS_NTYPE_DOC_PAGE  5

class CAmdEdt_Translator
{
public:
	CAmdEdt_Translator();
	~CAmdEdt_Translator();
	BOOL DoTranslate(int iEngine, int iLanFrom, int iLanDest, const CString& csSrc, CString& csResult, int nType=0);
	
protected:
	BOOL Translate_AI(int iLanFrom, int iLanDest, const CString& csSrc, CString& csResult, int nType=0);
};

class CAmdEdt_DocumentTranslator 
{
public:
	CAmdEdt_DocumentTranslator(IPDF_Document* pPDDoc);
	~CAmdEdt_DocumentTranslator();
	BOOL DoTranslatePage(int iPage, IPDF_Document* pDestDoc, IPDF_Page* pDestPage, int iEngine, int iLanFrom, int iLanDest);
protected:
	IPDF_Document* m_pPDDoc;
};