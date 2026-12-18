#pragma once







#include "../PDSDK/include/ipdf_document.h"
#include "../PDSDK/include/ipdf_sign.h"

#include <windows.h>
#include <wincrypt.h>

#include <string>
#include <vector>

enum DigSigStatus
{
	DSIG_UNKNOWN = 0,
	DSIG_VALID = 1,
	DSIG_INVALID = -1,
	DSIG_EXPIRED = 2,	
};

struct DigitalCertItem
{
	std::wstring name;		
	std::wstring email;
	std::wstring issuer;
	std::wstring subject;
	std::wstring valid_from;
	std::wstring valid_to;
	std::wstring thumbprint;
	std::wstring usage;
	BOOL expired;
	BOOL has_private_key;
};

class CDigitalCertStore
{
public:
	CDigitalCertStore();
	~CDigitalCertStore();

	void Release();
	int LoadMyStore(BOOL private_only = TRUE);
	int Count() const { return (int)m_certs.size(); }
	PCCERT_CONTEXT Cert(int index) const;
	const DigitalCertItem* Get(int index) const;
	int FindByThumbprint(const std::wstring& thumb) const;

private:
	std::vector<PCCERT_CONTEXT> m_certs;
	std::vector<DigitalCertItem> m_items;
};

struct DigitalSignatureItem
{
	std::wstring signer;
	std::wstring reason;
	std::wstring location;
	std::wstring time;
	std::wstring field;
	std::wstring sub_filter;
	std::wstring issuer;
	std::wstring thumbprint;
	std::wstring checked;
	int page;
	DigSigStatus status;
};


class CDigitalSignCallback : public IPDF_DigitalSignCallback
{
public:
	explicit CDigitalSignCallback(PCCERT_CONTEXT cert) : m_cert(cert) {}
	virtual unsigned int EstimateSignedMessageLength(unsigned char* buf_data, unsigned long data_size);
	virtual int EncodeSignedData(int nDigestAlg, unsigned char* pData2BSigned,
		unsigned long ulData2BSignedLen, unsigned char** ppSignedData,
		unsigned long* pSignedDataLen, bool bIsContentDetached);

private:
	PCCERT_CONTEXT m_cert;
};


DigSigStatus VerifyDetachedPkcs7(const unsigned char* signed_data, unsigned long signed_size,
	const unsigned char* pkcs7, unsigned long pkcs7_size,
	std::wstring* signer, std::wstring* issuer, std::wstring* thumbprint,
	BOOL* cert_expired);


int CollectDocumentSignatures(IPDF_Document* doc, std::vector<DigitalSignatureItem>& out);

struct SigAppearanceOptions
{
	int style;			
	int graphic;		
	std::wstring image_path;	
	std::wstring graphic_text;	
	bool show_name;
	bool show_date;
	bool show_reason;
	bool show_location;
	bool show_dn;
	bool show_labels;
	bool show_logo;
	int opacity;		

	SigAppearanceOptions()
		: style(0), graphic(1), show_name(true), show_date(true), show_reason(true),
		  show_location(true), show_dn(false), show_labels(true), show_logo(false),
		  opacity(100) {}
};



bool RenderSignatureAppearance(const std::wstring& png_path, int cx, int cy,
	const DigitalCertItem& cert, const std::wstring& reason, const std::wstring& location,
	const std::wstring& date, int style);

bool RenderSignatureAppearance(const std::wstring& png_path, int cx, int cy,
	const DigitalCertItem& cert, const std::wstring& reason, const std::wstring& location,
	const std::wstring& date, const SigAppearanceOptions& opt);



int SignPageWithCert(IPDF_Document* doc, IPDF_Page* page, PDSDK_FloatRect rect,
	CDigitalCertStore& store, int cert_index, const std::wstring& reason,
	const std::wstring& location, int mdp, const std::wstring& appearance_png,
	const wchar_t* out_path);




bool CreateSelfSignedSigningCert(const std::wstring& common_name, const std::wstring& email,
	int valid_days, std::wstring* thumbprint,
	const std::wstring& organization = L"",
	const std::wstring& department = L"",
	const std::wstring& country = L"");

std::wstring FormatPdfTime(const wchar_t* pdf_time);
std::wstring NowString();
