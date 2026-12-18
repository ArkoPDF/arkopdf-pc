#pragma once

#include "LangCap.h"

class iAmdEdt_Progress;
class IPDF_Document;










namespace ocr {


typedef void (*LineTextFn)(void* user, const wchar_t* text,
                           float left, float bottom, float right, float top,
                           float confidence);





bool RecognizePageText(IPDF_Document* doc, int page, LineTextFn fn, void* user,
                       CString& csErr);


bool PaddleOcrAvailable();







bool RecognizePagePaddle(IPDF_Document* doc, int page, LineTextFn fn, void* user,
                         CString& csErr);


bool CloudOcrAvailable();







int OcrProviderPreference();

void SetOcrProviderPreference(int provider);


bool CloudOcrConsent();
void SetCloudOcrConsent(bool granted);


CString CloudOcrEndpoint();


void ListPaddleLangOptions(std::vector<OcrLangOption>& out);








CString ComponentRootDir();






bool RecognizePageCloud(IPDF_Document* doc, int page, const char* token,
                        LineTextFn fn, void* user, CString& csErr);

struct LocalOcrOptions
{
	CString csLangTag;      
	bool    bEditable;      
	CString csPassword;     
	CString csPageRange;    
	
	int     nProvider = -1;
	
	CStringA csLoginToken;
};


bool RunLocalOcr(const CString& csSrcPdf, const CString& csDstPdf,
                 const LocalOcrOptions& opt, iAmdEdt_Progress* pProgress,
                 CString& csErr);









bool RunDoubleLayer(const CString& csSrcPdf, const CString& csDstPdf,
                    const CString& csPageRange, const CString& csPassword,
                    iAmdEdt_Progress* pProgress, CString& csErr);

} 
