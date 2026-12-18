#pragma once

#include "Types.h"

class IPDF_Document;
class IPDF_Page;







class ITranslateService
{
public:
	virtual ~ITranslateService() {}

	virtual BOOL IsConfigured() const = 0;

	
	virtual BOOL IsEngineAvailable(int iEngine) const = 0;

	





	virtual BOOL DoTranslate(int iEngine, int iLanFrom, int iLanDest,
	                         const CString& csSrc, CString& csResult,
	                         int nType = 0) = 0;

	
	virtual BOOL TranslateDocumentPage(IPDF_Document* pSrcDoc, int iPage,
	                                   IPDF_Document* pDestDoc, IPDF_Page* pDestPage,
	                                   int iEngine, int iLanFrom, int iLanDest) = 0;
};
