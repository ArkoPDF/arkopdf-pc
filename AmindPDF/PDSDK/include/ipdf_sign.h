#pragma once
#include "ipdf_base.h"

class IPDF_Document;
class IPDF_Page;
class IPDF_PageObject;
class IPDF_DIBitmap;

class IPDF_DigitalSignCallback
{
public:
	virtual unsigned int EstimateSignedMessageLength(unsigned char* buf_data, unsigned long data_size) = 0;














	virtual int EncodeSignedData(int nDigestAlg, unsigned char *pData2BSigned, unsigned long ulData2BSignedLen, unsigned char **ppSignedData, unsigned long *pSignedDataLen, bool bIsContentDetached) = 0;
};


#define SIGN_NAME_SHOW_NONE				0
#define SIGN_NAME_SHOW_IMAGE			1
#define SIGN_NAME_SHOW_COMMONNAME		2



#define SIGN_SHOW_DETAIL_LEFT			0
#define SIGN_SHOW_DETAIL_RIGHT			1


class IPDF_Signer
{
public:
	
	virtual void Release() = 0;
	
	









	virtual int CreateSignature(const wchar_t* jpg_file, IPDF_Document* doc_signature) = 0;

	









	virtual int CreateSignature_UTF8(const char* jpg_file, IPDF_Document* doc_signature) = 0;

	












	virtual IPDF_PageObject* PlaceSignature(IPDF_Page* dest_page, float left, float bottom, int width, int height, IPDF_Document* doc_signature) = 0;

	
	virtual void SetDigtialSignInfo(const wchar_t* signer_name, const wchar_t* location, const wchar_t* distingushed_name, 
		const wchar_t* logo_path, const wchar_t* date, const wchar_t* reason, const wchar_t* signer_name_image) = 0;
	virtual void SetSignerImageOpacity(float opacity) = 0;
	virtual void SetDigitalSignTextDirect(int direct) = 0;
	virtual void SetDigitalSignNameStyle(int name_style) = 0;
	virtual void SetDigitalSignShowDetailLabel(int bShow) = 0;
	


	virtual void SetDigitalSignMDP(int permissions) = 0;
	virtual void SetDigitalSignCallback(IPDF_DigitalSignCallback* callback) = 0;
	virtual IPDF_DIBitmap* GetDigitalSignaturePreview() = 0;

	
	virtual int DoDigitaSign(IPDF_Page* page_tosigned, PDSDK_FloatRect rect, const wchar_t* signed_file_path) = 0;
};    