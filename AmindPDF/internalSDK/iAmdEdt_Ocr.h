#pragma once















class IPDF_Document;

enum iAmdEdt_OcrProvider
{
	AMDOCR_AUTO    = 0,
	AMDOCR_WINDOWS = 1,
	AMDOCR_PADDLE  = 2,
	AMDOCR_CLOUD   = 3
};

typedef void (*iAmdEdt_OcrLineFn)(void* user, const wchar_t* text,
                                  float left, float bottom, float right, float top,
                                  float confidence);

struct iAmdEdt_Ocr
{
	unsigned structSize;   

	
	int (*ProviderAvailable)(int provider);

	
	
	int (*RecognizePage)(IPDF_Document* doc, int page, int provider,
	                     iAmdEdt_OcrLineFn fn, void* user,
	                     wchar_t* err, int cchErr);
};
