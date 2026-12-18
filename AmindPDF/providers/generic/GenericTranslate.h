#pragma once

#include "arkopdf/ITranslateService.h"

class CGenericAi;


class CGenericTranslate : public ITranslateService
{
public:
	explicit CGenericTranslate(CGenericAi* pAi);

	BOOL IsConfigured() const override;
	BOOL IsEngineAvailable(int iEngine) const override;
	BOOL DoTranslate(int iEngine, int iLanFrom, int iLanDest,
	                 const CString& csSrc, CString& csResult,
	                 int nType = 0) override;
	BOOL TranslateDocumentPage(IPDF_Document* pSrcDoc, int iPage,
	                           IPDF_Document* pDestDoc, IPDF_Page* pDestPage,
	                           int iEngine, int iLanFrom, int iLanDest) override;

private:
	CGenericAi* m_pAi;
};
