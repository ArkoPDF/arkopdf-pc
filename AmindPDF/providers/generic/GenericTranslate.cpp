#include "pch.h"
#include "GenericTranslate.h"
#include "GenericAi.h"
#include "../../Translator.h"
#include "../../Amd_Language.h"

namespace {

LPCSTR Bcp47For(int iLan)
{
	switch (iLan) {
	case LANGUAGE_NAME_ARABIC:              return "ar";
	case LANGUAGE_NAME_CHINESE_SIMPLIFIED:  return "zh-CN";
	case LANGUAGE_NAME_CHINESE_TRADITIONAL: return "zh-TW";
	case LANGUAGE_NAME_HONGKONG:            return "zh-HK";
	case LANGUAGE_NAME_CZECH:               return "cs";
	case LANGUAGE_NAME_DANISH:              return "da";
	case LANGUAGE_NAME_DUTCH:               return "nl";
	case LANGUAGE_NAME_ENGLISH:             return "en";
	case LANGUAGE_NAME_ESTONIAN:            return "et";
	case LANGUAGE_NAME_FINNISH:             return "fi";
	case LANGUAGE_NAME_FRENCH:              return "fr";
	case LANGUAGE_NAME_GERMAN:              return "de";
	case LANGUAGE_NAME_GREEK:               return "el";
	case LANGUAGE_NAME_ITALIAN:             return "it";
	case LANGUAGE_NAME_JAPANESE:            return "ja";
	case LANGUAGE_NAME_KOREAN:              return "ko";
	case LANGUAGE_NAME_LATVIAN:             return "lv";
	case LANGUAGE_NAME_LITHUANIAN:          return "lt";
	case LANGUAGE_NAME_NORWEGIAN:           return "nb";
	case LANGUAGE_NAME_POLISH:              return "pl";
	case LANGUAGE_NAME_PORTUGUESE:          return "pt";
	case LANGUAGE_NAME_ROMANIAN:            return "ro";
	case LANGUAGE_NAME_RUSSIAN:             return "ru";
	case LANGUAGE_NAME_SPANISH:             return "es";
	case LANGUAGE_NAME_SWEDISH:             return "sv";
	case LANGUAGE_NAME_TURKISH:             return "tr";
	case LANGUAGE_NAME_THAI:                return "th";
	default:                                return "en";
	}
}

} 

CGenericTranslate::CGenericTranslate(CGenericAi* pAi)
	: m_pAi(pAi)
{
}

BOOL CGenericTranslate::IsConfigured() const
{
	return m_pAi != NULL && m_pAi->IsConfigured();
}

BOOL CGenericTranslate::IsEngineAvailable(int iEngine) const
{
	return iEngine == ENGINE_TRANS_AI;
}

BOOL CGenericTranslate::DoTranslate(int iEngine, int iLanFrom, int iLanDest,
                                    const CString& csSrc, CString& csResult,
                                    int nType)
{
	csResult.Empty();
	if (iEngine != ENGINE_TRANS_AI || m_pAi == NULL) {
		return FALSE;
	}
	const CString csTarget = CString(Bcp47For(iLanDest));

	if (nType == TRANS_NTYPE_EXPLAIN || nType == TRANS_NTYPE_SUMMARY) {
		CString csPrompt;
		csPrompt.Format(nType == TRANS_NTYPE_EXPLAIN
			? _T("Explain the following text in %s. Return only the explanation.\n\n%s")
			: _T("Summarize the following text in %s. Return only the summary.\n\n%s"),
			(LPCTSTR)csTarget, (LPCTSTR)csSrc);
		AmdAiReply reply;
		CString csErr;
		int nErr = AmdApiOk;
		if (!m_pAi->Chat(csPrompt, NULL, reply, csErr, &nErr, csTarget)) {
			csResult = csErr;
			return FALSE;
		}
		csResult = reply.csContent;
		return !csResult.IsEmpty();
	}

	const LPCTSTR pszMode = (nType == TRANS_NTYPE_DOC_PAGE) ? _T("document") : _T("selection");
	CString csErr;
	int nErr = AmdApiOk;
	if (!m_pAi->TranslateText(csSrc, csTarget, pszMode, csResult, csErr, &nErr)) {
		csResult = csErr;
		return FALSE;
	}
	return TRUE;
}

BOOL CGenericTranslate::TranslateDocumentPage(IPDF_Document*, int, IPDF_Document*,
                                              IPDF_Page*, int, int, int)
{
	
	return FALSE;
}
