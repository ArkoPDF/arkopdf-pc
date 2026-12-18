#include "sign_crypto.h"
#include "../ui_style.h"   
#include "../Resource.h"

#include <gdiplus.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

#pragma comment(lib, "crypt32.lib")
#pragma comment(lib, "advapi32.lib")
#pragma comment(lib, "gdiplus.lib")

using namespace Gdiplus;

namespace {

std::wstring FileTimeToString(const FILETIME& ft)
{
	SYSTEMTIME st = { 0 };
	FILETIME local = ft;
	FileTimeToLocalFileTime(&ft, &local);
	FileTimeToSystemTime(&local, &st);
	wchar_t buf[32] = { 0 };
	_snwprintf_s(buf, _countof(buf), _TRUNCATE, L"%04d-%02d-%02d",
		st.wYear, st.wMonth, st.wDay);
	return buf;
}

std::wstring CertNameString(PCCERT_CONTEXT cert, DWORD type, DWORD flags)
{
	DWORD n = CertGetNameStringW(cert, type, flags, NULL, NULL, 0);
	if (n <= 1) return std::wstring();
	std::vector<wchar_t> buf(n);
	CertGetNameStringW(cert, type, flags, NULL, buf.data(), n);
	return buf.data();
}

std::wstring CertX500String(PCCERT_CONTEXT cert, BOOL issuer)
{
	DWORD flags = CERT_X500_NAME_STR | (issuer ? CERT_NAME_ISSUER_FLAG : 0);
	DWORD n = CertNameToStrW(cert->dwCertEncodingType, &cert->pCertInfo->Subject,
		flags, NULL, 0);
	if (issuer) {
		n = CertNameToStrW(cert->dwCertEncodingType, &cert->pCertInfo->Issuer, flags, NULL, 0);
	}
	if (n <= 1) return std::wstring();
	std::vector<wchar_t> buf(n);
	if (issuer) {
		CertNameToStrW(cert->dwCertEncodingType, &cert->pCertInfo->Issuer, flags, buf.data(), n);
	}
	else {
		CertNameToStrW(cert->dwCertEncodingType, &cert->pCertInfo->Subject, flags, buf.data(), n);
	}
	return buf.data();
}

std::wstring ThumbprintString(PCCERT_CONTEXT cert)
{
	DWORD cb = 0;
	if (!CertGetCertificateContextProperty(cert, CERT_SHA1_HASH_PROP_ID, NULL, &cb) || cb == 0) {
		return std::wstring();
	}
	std::vector<BYTE> hash(cb);
	if (!CertGetCertificateContextProperty(cert, CERT_SHA1_HASH_PROP_ID, hash.data(), &cb)) {
		return std::wstring();
	}
	static const wchar_t* hex = L"0123456789ABCDEF";
	std::wstring out;
	for (DWORD i = 0; i < cb; i++) {
		if (i) out += L':';
		out += hex[hash[i] >> 4];
		out += hex[hash[i] & 0x0F];
	}
	return out;
}


bool CertCanSignDocuments(PCCERT_CONTEXT cert)
{
	
	
	DWORD cb = 0;
	if (!CertGetEnhancedKeyUsage(cert, 0, NULL, &cb) || cb == 0) return true;
	std::vector<BYTE> buf(cb);
	CERT_ENHKEY_USAGE* eku = (CERT_ENHKEY_USAGE*)buf.data();
	if (!CertGetEnhancedKeyUsage(cert, 0, eku, &cb)) return true;
	if (eku->cUsageIdentifier == 0) return true;
	static const char kDocSigning[] = "1.3.6.1.5.5.7.3.36";
	for (DWORD i = 0; i < eku->cUsageIdentifier; i++) {
		if (eku->rgpszUsageIdentifier[i] &&
			strcmp(eku->rgpszUsageIdentifier[i], kDocSigning) == 0) return true;
	}
	return false;
}

bool CertIsExpired(PCCERT_CONTEXT cert)
{
	SYSTEMTIME now = { 0 };
	GetLocalTime(&now);
	FILETIME ftNow = { 0 };
	SystemTimeToFileTime(&now, &ftNow);
	return CompareFileTime(&ftNow, &cert->pCertInfo->NotAfter) > 0;
}

void FillCertInfo(PCCERT_CONTEXT cert, DigitalCertItem& item)
{
	item.name = CertNameString(cert, CERT_NAME_SIMPLE_DISPLAY_TYPE, 0);
	if (item.name.empty()) {
		item.name = CertNameString(cert, CERT_NAME_ATTR_TYPE, 0);
	}
	item.email = CertNameString(cert, CERT_NAME_EMAIL_TYPE, 0);
	item.issuer = CertNameString(cert, CERT_NAME_SIMPLE_DISPLAY_TYPE, CERT_NAME_ISSUER_FLAG);
	item.subject = CertX500String(cert, FALSE);
	item.valid_from = FileTimeToString(cert->pCertInfo->NotBefore);
	item.valid_to = FileTimeToString(cert->pCertInfo->NotAfter);
	item.thumbprint = ThumbprintString(cert);
	
	item.usage.clear();
	item.expired = CertIsExpired(cert);
	DWORD cb = 0;
	item.has_private_key = CertGetCertificateContextProperty(cert, CERT_KEY_PROV_INFO_PROP_ID, NULL, &cb) ? TRUE : FALSE;
}

bool GetPngEncoder(CLSID* clsid)
{
	UINT num = 0, size = 0;
	if (GetImageEncodersSize(&num, &size) != Ok || size == 0) return false;
	std::vector<BYTE> buf(size);
	ImageCodecInfo* codecs = (ImageCodecInfo*)buf.data();
	if (GetImageEncoders(num, size, codecs) != Ok) return false;
	for (UINT i = 0; i < num; i++) {
		if (wcscmp(codecs[i].MimeType, L"image/png") == 0) {
			*clsid = codecs[i].Clsid;
			return true;
		}
	}
	return false;
}

void DrawTextLine(Graphics& g, const std::wstring& label, const std::wstring& value,
	REAL x, REAL y, REAL w, REAL h, REAL size, bool bold, Color labelColor, Color valueColor)
{
	Font* pFont = NULL;
	FontFamily family(FONT_MAIN_USED);
	pFont = new Font(&family, size, bold ? FontStyleBold : FontStyleRegular, UnitPixel);
	StringFormat fmt;
	fmt.SetTrimming(StringTrimmingEllipsisCharacter);
	fmt.SetFormatFlags(StringFormatFlagsNoWrap);
	fmt.SetAlignment(StringAlignmentNear);

	REAL labelW = 0;
	if (!label.empty()) {
		RectF lb(x, y, w, h);
		SolidBrush brush(labelColor);
		g.DrawString(label.c_str(), -1, pFont, lb, &fmt, &brush);
		labelW = 54.0f * (size / 14.0f);	
	}
	if (!value.empty()) {
		RectF vb(x + labelW, y, w - labelW, h);
		SolidBrush brush(valueColor);
		g.DrawString(value.c_str(), -1, pFont, vb, &fmt, &brush);
	}
	delete pFont;
}

void DrawShieldMark(Graphics& g, REAL x, REAL y, REAL size, bool red)
{
	Color bg = red ? Color(24, 242, 105, 105) : Color(255, 238, 240, 244);
	Color fg = red ? Color(255, 200, 55, 55) : Color(255, 92, 98, 107);
	SolidBrush bgBrush(bg);
	g.FillRectangle(&bgBrush, RectF(x, y, size, size));

	Pen pen(fg, 1.8f);
	pen.SetLineJoin(LineJoinRound);
	REAL sx = x + size * 0.22f, sy = y + size * 0.16f;
	REAL sw = size * 0.56f, sh = size * 0.68f;
	GraphicsPath shield;
	shield.AddLine(sx + sw / 2, sy, sx + sw, sy + sh * 0.22f);
	shield.AddLine(sx + sw, sy + sh * 0.22f, sx + sw, sy + sh * 0.55f);
	shield.AddBezier(sx + sw, sy + sh * 0.55f, sx + sw, sy + sh * 0.82f,
		sx + sw * 0.70f, sy + sh * 0.95f, sx + sw / 2, sy + sh);
	shield.AddBezier(sx + sw / 2, sy + sh, sx + sw * 0.30f, sy + sh * 0.95f,
		sx, sy + sh * 0.82f, sx, sy + sh * 0.55f);
	shield.AddLine(sx, sy + sh * 0.55f, sx, sy + sh * 0.22f);
	shield.CloseFigure();
	g.DrawPath(&pen, &shield);

	
	g.DrawLine(&pen, sx + sw * 0.34f, sy + sh * 0.66f, sx + sw * 0.68f, sy + sh * 0.34f);
	g.DrawLine(&pen, sx + sw * 0.34f, sy + sh * 0.66f, sx + sw * 0.28f, sy + sh * 0.74f);
}


static bool DrawAppLogo(Graphics& g, REAL x, REAL y, REAL w, REAL h)
{
	HICON hIcon = (HICON)::LoadImage(GetModuleHandle(NULL), MAKEINTRESOURCE(IDR_MAINFRAME),
		IMAGE_ICON, 0, 0, LR_DEFAULTCOLOR | LR_SHARED);
	if (NULL == hIcon) return false;
	
	
	HDC hdc = g.GetHDC();
	::DrawIconEx(hdc, (int)x, (int)y, hIcon, (int)w, (int)h, 0, NULL, DI_NORMAL);
	g.ReleaseHDC(hdc);
	return true;
}



static REAL DrawGraphicMark(Graphics& g, const SigAppearanceOptions& opt,
	const DigitalCertItem& cert, REAL x, REAL y, REAL w, REAL h, bool redShield)
{
	if (opt.graphic == 0) return x;
	REAL textX = x + w + w * 0.16f;
	if (opt.graphic == 2) {
		Gdiplus::FontFamily family(FONT_MAIN_USED);
		Gdiplus::Font f(&family, h * 0.26f, Gdiplus::FontStyleBold, Gdiplus::UnitPixel);
		Gdiplus::SolidBrush br(Gdiplus::Color(255, 36, 40, 46));
		Gdiplus::StringFormat fmt;
		fmt.SetAlignment(Gdiplus::StringAlignmentCenter);
		fmt.SetLineAlignment(Gdiplus::StringAlignmentCenter);
		fmt.SetFormatFlags(Gdiplus::StringFormatFlagsNoWrap);
		fmt.SetTrimming(Gdiplus::StringTrimmingEllipsisCharacter);
		const std::wstring& t = opt.graphic_text.empty() ? cert.name : opt.graphic_text;
		g.DrawString(t.c_str(), -1, &f, RectF(x, y, w, h), &fmt, &br);
		return textX;
	}
	if (!opt.image_path.empty()) {
		Gdiplus::Image img(opt.image_path.c_str());
		if (img.GetLastStatus() == Gdiplus::Ok && img.GetWidth() > 0 && img.GetHeight() > 0) {
			REAL s = min(w / (REAL)img.GetWidth(), h / (REAL)img.GetHeight());
			REAL dw = img.GetWidth() * s, dh = img.GetHeight() * s;
			g.DrawImage(&img, RectF(x + (w - dw) / 2, y + (h - dh) / 2, dw, dh));
			return textX;
		}
	}
	if (!DrawAppLogo(g, x, y, w, h)) {
		DrawShieldMark(g, x, y, min(w, h), redShield);
	}
	return textX;
}

} 

CDigitalCertStore::CDigitalCertStore()
{
}

CDigitalCertStore::~CDigitalCertStore()
{
	Release();
}

void CDigitalCertStore::Release()
{
	for (size_t i = 0; i < m_certs.size(); i++) {
		if (m_certs[i]) CertFreeCertificateContext(m_certs[i]);
	}
	m_certs.clear();
	m_items.clear();
}

int CDigitalCertStore::LoadMyStore(BOOL private_only)
{
	Release();
	HCERTSTORE hStore = CertOpenStore(CERT_STORE_PROV_SYSTEM_W, 0, NULL,
		CERT_SYSTEM_STORE_CURRENT_USER | CERT_STORE_READONLY_FLAG, L"MY");
	if (NULL == hStore) return 0;

	PCCERT_CONTEXT pCert = NULL;
	while ((pCert = CertEnumCertificatesInStore(hStore, pCert)) != NULL) {
		DigitalCertItem item;
		FillCertInfo(pCert, item);
		if (private_only && !item.has_private_key) continue;
		if (!CertCanSignDocuments(pCert)) continue;
		PCCERT_CONTEXT pCopy = CertDuplicateCertificateContext(pCert);
		if (NULL == pCopy) continue;
		m_certs.push_back(pCopy);
		m_items.push_back(item);
	}
	CertCloseStore(hStore, 0);
	return (int)m_certs.size();
}

PCCERT_CONTEXT CDigitalCertStore::Cert(int index) const
{
	if (index < 0 || index >= (int)m_certs.size()) return NULL;
	return m_certs[index];
}

const DigitalCertItem* CDigitalCertStore::Get(int index) const
{
	if (index < 0 || index >= (int)m_items.size()) return NULL;
	return &m_items[index];
}

int CDigitalCertStore::FindByThumbprint(const std::wstring& thumb) const
{
	for (size_t i = 0; i < m_items.size(); i++) {
		if (_wcsicmp(m_items[i].thumbprint.c_str(), thumb.c_str()) == 0) return (int)i;
	}
	return -1;
}

unsigned int CDigitalSignCallback::EstimateSignedMessageLength(unsigned char*, unsigned long)
{
	
	return 8192;
}

int CDigitalSignCallback::EncodeSignedData(int nDigestAlg, unsigned char* pData2BSigned,
	unsigned long ulData2BSignedLen, unsigned char** ppSignedData,
	unsigned long* pSignedDataLen, bool bIsContentDetached)
{
	if (NULL == m_cert || NULL == pData2BSigned || NULL == ppSignedData || NULL == pSignedDataLen) {
		return -1;
	}
	*ppSignedData = NULL;
	*pSignedDataLen = 0;

	CRYPT_SIGN_MESSAGE_PARA para;
	ZeroMemory(&para, sizeof(para));
	para.cbSize = sizeof(para);
	para.dwMsgEncodingType = X509_ASN_ENCODING | PKCS_7_ASN_ENCODING;
	para.pSigningCert = m_cert;
	para.HashAlgorithm.pszObjId = const_cast<char*>(nDigestAlg == 3 ? szOID_RSA_MD5 :
		(nDigestAlg == 0 ? szOID_OIWSEC_sha1 : szOID_NIST_sha256));
	para.cMsgCert = 1;
	para.rgpMsgCert = &m_cert;

	const BYTE* rgpb[1] = { pData2BSigned };
	DWORD rgcb[1] = { (DWORD)ulData2BSignedLen };
	DWORD cbSigned = 0;
	if (!CryptSignMessage(&para, bIsContentDetached ? TRUE : FALSE, 1, rgpb, rgcb, NULL, &cbSigned)) {
		return (int)GetLastError();
	}
	BYTE* pBuf = (BYTE*)malloc(cbSigned);
	if (NULL == pBuf) return -1;
	if (!CryptSignMessage(&para, bIsContentDetached ? TRUE : FALSE, 1, rgpb, rgcb, pBuf, &cbSigned)) {
		int err = (int)GetLastError();
		free(pBuf);
		return err;
	}
	*ppSignedData = pBuf;
	*pSignedDataLen = cbSigned;
	return 0;
}


bool CreateSelfSignedSigningCert(const std::wstring& common_name, const std::wstring& email,
	int valid_days, std::wstring* thumbprint,
	const std::wstring& organization, const std::wstring& department,
	const std::wstring& country)
{
	if (common_name.empty()) return false;
	if (thumbprint) thumbprint->clear();
	if (valid_days < 1) valid_days = 1;

	HCERTSTORE hStore = CertOpenStore(CERT_STORE_PROV_SYSTEM_W, 0, NULL,
		CERT_SYSTEM_STORE_CURRENT_USER, L"MY");
	if (NULL == hStore) return false;

	HCRYPTPROV hProv = 0;
	HCRYPTKEY hKey = 0;
	bool ok = false;
	const wchar_t* kProvider = L"Microsoft Enhanced RSA and AES Cryptographic Provider";
	wchar_t container[64] = { 0 };
	swprintf_s(container, L"ArkoPDF-Sign-%u", GetTickCount());
	if (!CryptAcquireContextW(&hProv, container, kProvider, PROV_RSA_AES, CRYPT_NEWKEYSET)) {
		CertCloseStore(hStore, 0);
		return false;
	}
	if (CryptGenKey(hProv, AT_SIGNATURE, (2048 << 16) | CRYPT_EXPORTABLE, &hKey)) {
		CRYPT_KEY_PROV_INFO kpi;
		ZeroMemory(&kpi, sizeof(kpi));
		kpi.pwszContainerName = container;
		kpi.pwszProvName = const_cast<LPWSTR>(kProvider);
		kpi.dwProvType = PROV_RSA_AES;
		kpi.dwKeySpec = AT_SIGNATURE;

		std::wstring subject;
		if (!country.empty()) subject += L"C=" + country + L", ";
		if (!organization.empty()) subject += L"O=" + organization + L", ";
		if (!department.empty()) subject += L"OU=" + department + L", ";
		subject += L"CN=" + common_name;
		if (!email.empty()) subject += L", E=" + email;
		DWORD cbName = 0;
		CertStrToNameW(X509_ASN_ENCODING, subject.c_str(), CERT_X500_NAME_STR, NULL, NULL, &cbName, NULL);
		std::vector<BYTE> nameBuf(cbName);
		if (cbName > 0 && CertStrToNameW(X509_ASN_ENCODING, subject.c_str(), CERT_X500_NAME_STR,
			NULL, nameBuf.data(), &cbName, NULL)) {
			CERT_NAME_BLOB subjectBlob;
			subjectBlob.cbData = cbName;
			subjectBlob.pbData = nameBuf.data();

			CRYPT_ALGORITHM_IDENTIFIER alg;
			ZeroMemory(&alg, sizeof(alg));
			alg.pszObjId = const_cast<LPSTR>(szOID_NIST_sha256);

			SYSTEMTIME stStart, stEnd;
			GetLocalTime(&stStart);
			stEnd = stStart;
			FILETIME ft;
			SystemTimeToFileTime(&stEnd, &ft);
			ULARGE_INTEGER ul;
			ul.LowPart = ft.dwLowDateTime;
			ul.HighPart = ft.dwHighDateTime;
			ul.QuadPart += (ULONGLONG)valid_days * 24ULL * 60ULL * 60ULL * 10000000ULL;
			ft.dwLowDateTime = ul.LowPart;
			ft.dwHighDateTime = ul.HighPart;
			FileTimeToSystemTime(&ft, &stEnd);

			
			static char kDocSigningOid[] = "1.3.6.1.5.5.7.3.36";
			LPSTR rgosOid[1] = { kDocSigningOid };
			CERT_ENHKEY_USAGE eku;
			eku.cUsageIdentifier = 1;
			eku.rgpszUsageIdentifier = rgosOid;
			DWORD cbEku = 0;
			bool hasEku = false;
			CERT_EXTENSION ext;
			ZeroMemory(&ext, sizeof(ext));
			std::vector<BYTE> ekuBuf;
			if (CryptEncodeObject(X509_ASN_ENCODING, szOID_ENHANCED_KEY_USAGE, &eku, NULL, &cbEku) && cbEku > 0) {
				ekuBuf.resize(cbEku);
				if (CryptEncodeObject(X509_ASN_ENCODING, szOID_ENHANCED_KEY_USAGE, &eku, ekuBuf.data(), &cbEku)) {
					ext.pszObjId = const_cast<LPSTR>(szOID_ENHANCED_KEY_USAGE);
					ext.fCritical = FALSE;
					ext.Value.cbData = cbEku;
					ext.Value.pbData = ekuBuf.data();
					hasEku = true;
				}
			}
			CERT_EXTENSIONS exts;
			exts.cExtension = hasEku ? 1 : 0;
			exts.rgExtension = hasEku ? &ext : NULL;

			PCCERT_CONTEXT pCert = CertCreateSelfSignCertificate(NULL, &subjectBlob, 0, &kpi,
				&alg, &stStart, &stEnd, hasEku ? &exts : NULL);
			if (pCert) {
				if (CertAddCertificateContextToStore(hStore, pCert, CERT_STORE_ADD_REPLACE_EXISTING, NULL)) {
					if (thumbprint) *thumbprint = ThumbprintString(pCert);
					ok = true;
				}
				CertFreeCertificateContext(pCert);
			}
		}
	}
	if (hKey) CryptDestroyKey(hKey);
	if (hProv) CryptReleaseContext(hProv, 0);
	CertCloseStore(hStore, 0);
	return ok;
}

DigSigStatus VerifyDetachedPkcs7(const unsigned char* signed_data, unsigned long signed_size,
	const unsigned char* pkcs7, unsigned long pkcs7_size,
	std::wstring* signer, std::wstring* issuer, std::wstring* thumbprint,
	BOOL* cert_expired)
{
	if (signer) signer->clear();
	if (issuer) issuer->clear();
	if (thumbprint) thumbprint->clear();
	if (cert_expired) *cert_expired = FALSE;
	if (NULL == signed_data || signed_size == 0 || NULL == pkcs7 || pkcs7_size == 0) {
		return DSIG_UNKNOWN;
	}

	CRYPT_VERIFY_MESSAGE_PARA para;
	ZeroMemory(&para, sizeof(para));
	para.cbSize = sizeof(para);
	para.dwMsgAndCertEncodingType = X509_ASN_ENCODING | PKCS_7_ASN_ENCODING;

	const BYTE* rgpb[1] = { signed_data };
	DWORD rgcb[1] = { (DWORD)signed_size };
	PCCERT_CONTEXT pCert = NULL;
	BOOL ok = CryptVerifyDetachedMessageSignature(&para, 0, pkcs7, (DWORD)pkcs7_size,
		1, rgpb, rgcb, &pCert);

	if (!ok && GetLastError() == NTE_BAD_ALGID) {
		HCRYPTPROV hProv = NULL;
		const char* provider = MS_ENH_RSA_AES_PROV_A;
		if (CryptAcquireContextA(&hProv, NULL, provider, PROV_RSA_AES, CRYPT_VERIFYCONTEXT) ||
			CryptAcquireContextA(&hProv, NULL, provider, PROV_RSA_AES,
				CRYPT_NEWKEYSET | CRYPT_VERIFYCONTEXT)) {
			para.hCryptProv = hProv;
			SetLastError(0);
			ok = CryptVerifyDetachedMessageSignature(&para, 0, pkcs7, (DWORD)pkcs7_size,
				1, rgpb, rgcb, &pCert);
			CryptReleaseContext(hProv, 0);
		}
	}
	if (!ok) {
		if (pCert) CertFreeCertificateContext(pCert);
		return DSIG_INVALID;
	}
	if (pCert) {
		DigitalCertItem item;
		FillCertInfo(pCert, item);
		if (signer) *signer = item.name;
		if (issuer) *issuer = item.issuer;
		if (thumbprint) *thumbprint = item.thumbprint;
		if (cert_expired) *cert_expired = item.expired;
		CertFreeCertificateContext(pCert);
		return item.expired ? DSIG_EXPIRED : DSIG_VALID;
	}
	return DSIG_VALID;
}

int CollectDocumentSignatures(IPDF_Document* doc, std::vector<DigitalSignatureItem>& out)
{
	out.clear();
	if (NULL == doc) return 0;
	int nFields = doc->GetSignatureCount();
	for (int i = 0; i < nFields; i++) {
		PDSDK_SignatureInfo info;
		if (doc->GetSignatureInfo(i, &info) != 0) continue;	

		DigitalSignatureItem item;
		item.signer = info.signer_name;
		item.reason = info.reason;
		item.location = info.location;
		item.time = FormatPdfTime(info.time);
		item.field = info.field_name;
		item.sub_filter = info.sub_filter;
		item.page = info.page_index;
		item.checked = NowString();
		item.status = DSIG_UNKNOWN;

		if (_wcsicmp(info.sub_filter, L"adbe.pkcs7.detached") == 0 ||
			_wcsicmp(info.sub_filter, L"ETSI.CAdES.detached") == 0) {
			unsigned char* data = NULL;
			unsigned long dataLen = 0;
			char* contents = NULL;
			int contentsLen = 0;
			if (doc->GetSignatureData(i, &data, &dataLen, &contents, &contentsLen) == 0 &&
				contentsLen > 0) {
				std::wstring certSigner, certIssuer, thumb;
				BOOL expired = FALSE;
				item.status = VerifyDetachedPkcs7(data, dataLen,
					(const unsigned char*)contents, (unsigned long)contentsLen,
					&certSigner, &certIssuer, &thumb, &expired);
				if (item.signer.empty()) item.signer = certSigner;
				item.issuer = certIssuer;
				item.thumbprint = thumb;
				doc->FreeSignatureData(data, contents);
			}
		}
		out.push_back(item);
	}
	return (int)out.size();
}

bool RenderSignatureAppearance(const std::wstring& png_path, int cx, int cy,
	const DigitalCertItem& cert, const std::wstring& reason, const std::wstring& location,
	const std::wstring& date, int style)
{
	SigAppearanceOptions opt;
	opt.style = style;
	return RenderSignatureAppearance(png_path, cx, cy, cert, reason, location, date, opt);
}

bool RenderSignatureAppearance(const std::wstring& png_path, int cx, int cy,
	const DigitalCertItem& cert, const std::wstring& reason, const std::wstring& location,
	const std::wstring& date, const SigAppearanceOptions& opt)
{
	if (cx < 40 || cy < 30 || png_path.empty()) return false;

	GdiplusStartupInput input;
	ULONG_PTR token = 0;
	if (GdiplusStartup(&token, &input, NULL) != Ok) return false;

	bool saved = false;
	{
		Bitmap bmp(cx, cy, PixelFormat32bppARGB);
		Graphics g(&bmp);
		g.SetSmoothingMode(SmoothingModeAntiAlias);
		g.SetTextRenderingHint(TextRenderingHintAntiAliasGridFit);

		SolidBrush white(Color(255, 255, 255, 255));
		g.FillRectangle(&white, 0, 0, cx, cy);
		Pen border(Color(255, 201, 206, 214), 1.0f);
		g.DrawRectangle(&border, RectF(0.5f, 0.5f, (REAL)cx - 1.0f, (REAL)cy - 1.0f));

		bool bFullImage = false;
		if (opt.graphic == 1 && !opt.image_path.empty()) {
			Gdiplus::Image img(opt.image_path.c_str());
			if (img.GetLastStatus() == Gdiplus::Ok && img.GetWidth() > 0 && img.GetHeight() > 0) {
				
				REAL s = min((REAL)cx / (REAL)img.GetWidth(), (REAL)cy / (REAL)img.GetHeight());
				REAL dw = img.GetWidth() * s, dh = img.GetHeight() * s;
				g.DrawImage(&img, RectF(((REAL)cx - dw) / 2, ((REAL)cy - dh) / 2, dw, dh));
				bFullImage = true;
			}
		}
		if (!bFullImage) {
		REAL pad = (REAL)max(6, cy / 14);
		REAL markSize = (REAL)max(28, cy - pad * 2);
		if (markSize > 104) markSize = 104;   
		REAL markY = pad;   
		REAL textX = (opt.style == 2)
			? pad
			: DrawGraphicMark(g, opt, cert, pad, markY, markSize, markSize, opt.style == 1);
		Color nameColor(255, 36, 40, 46);
		REAL textW = (REAL)cx - textX - pad;
		REAL nameSize = (REAL)max(18, min(40, cy * 2 / 7));
		REAL lineSize = (REAL)max(14, min(28, cy * 2 / 9));
		REAL nameGap = (opt.style == 2) ? 20.0f : 10.0f;
		REAL lineGap = 8.0f;
		REAL y = pad * 0.7f;
		
		int nLines = 0;
		if (opt.show_date) nLines++;
		if (opt.style != 2) {
			if (opt.show_reason) nLines++;
			if (opt.show_location && !location.empty()) nLines++;
		}
		REAL needH = 0.0f;
		if (opt.show_name) needH += nameSize + nameGap;
		if (nLines > 0) needH += nLines * lineSize + (nLines - 1) * lineGap;
		REAL availH = (REAL)cy - y - pad * 0.5f;
		if (needH > availH && needH > 0.0f) {
			REAL k = (availH > 0.0f) ? (availH / needH) : 0.0f;
			nameSize *= k;
			lineSize *= k;
			nameGap *= k;
			lineGap *= k;
		}
		REAL lineH = lineSize + lineGap;
		Color labelColor(255, 138, 143, 152);
		Color valueColor(255, 92, 98, 107);

		if (opt.style == 2 && opt.show_name) {
			FontFamily family(FONT_MAIN_USED);
			Font nameFont(&family, nameSize + 4, FontStyleRegular, UnitPixel);
			SolidBrush nameBrush(nameColor);
			StringFormat fmt;
			fmt.SetFormatFlags(StringFormatFlagsNoWrap);
			fmt.SetTrimming(StringTrimmingEllipsisCharacter);
			RectF rc(textX, y + 4, textW, nameSize + 12);
			g.DrawString(cert.name.c_str(), -1, &nameFont, rc, &fmt, &nameBrush);
			y += nameSize + nameGap;
		}
		else if (opt.show_name) {
			FontFamily family(FONT_MAIN_USED);
			Font nameFont(&family, nameSize, FontStyleBold, UnitPixel);
			SolidBrush nameBrush(nameColor);
			StringFormat fmt;
			fmt.SetFormatFlags(StringFormatFlagsNoWrap);
			fmt.SetTrimming(StringTrimmingEllipsisCharacter);
			RectF rc(textX, y, textW, nameSize + 12);
			const std::wstring& t = opt.graphic_text.empty() ? cert.name : opt.graphic_text;
			g.DrawString(t.c_str(), -1, &nameFont, rc, &fmt, &nameBrush);
			y += nameSize + nameGap;
		}

		if (opt.show_date) {
			DrawTextLine(g, opt.show_labels ? L"Date:" : L"", date, textX, y, textW, lineH, lineSize, false, labelColor, valueColor);
			y += lineH;
		}
		if (opt.style != 2) {
			if (opt.show_reason) {
				DrawTextLine(g, opt.show_labels ? L"Reason:" : L"", reason, textX, y, textW, lineH, lineSize, false, labelColor, valueColor);
				y += lineH;
			}
			if (opt.show_location && !location.empty()) {
				DrawTextLine(g, opt.show_labels ? L"Location:" : L"", location, textX, y, textW, lineH, lineSize, false, labelColor, valueColor);
			}
		}
		}

		CLSID pngClsid;
		if (GetPngEncoder(&pngClsid) && bmp.Save(png_path.c_str(), &pngClsid, NULL) == Ok) {
			saved = true;
		}
	}
	GdiplusShutdown(token);
	return saved;
}

int SignPageWithCert(IPDF_Document* doc, IPDF_Page* page, PDSDK_FloatRect rect,
	CDigitalCertStore& store, int cert_index, const std::wstring& reason,
	const std::wstring& location, int mdp, const std::wstring& appearance_png,
	const wchar_t* out_path)
{
	if (NULL == doc || NULL == page || NULL == out_path) return -1;
	const DigitalCertItem* item = store.Get(cert_index);
	PCCERT_CONTEXT cert = store.Cert(cert_index);
	if (NULL == item || NULL == cert) return -2;

	IPDF_Signer* signer = PDSDK_CreateSigner();
	if (NULL == signer) return -3;

	CDigitalSignCallback callback(cert);
	std::wstring when = NowString();
	signer->SetDigtialSignInfo(item->name.c_str(), location.c_str(), item->subject.c_str(),
		L"", when.c_str(), reason.c_str(), appearance_png.c_str());
	signer->SetDigitalSignNameStyle(SIGN_NAME_SHOW_IMAGE);
	signer->SetDigitalSignMDP(mdp);
	signer->SetDigitalSignCallback(&callback);

	int ret = signer->DoDigitaSign(page, rect, out_path);
	signer->SetDigitalSignCallback(NULL);
	signer->Release();
	return ret;
}

std::wstring FormatPdfTime(const wchar_t* pdf_time)
{
	if (NULL == pdf_time || pdf_time[0] == 0) return std::wstring();
	std::wstring s(pdf_time);
	if (s.size() >= 16 && s[0] == L'D' && s[1] == L':') {
		
		wchar_t buf[32] = { 0 };
		_snwprintf_s(buf, _countof(buf), _TRUNCATE, L"%.4s-%.2s-%.2s %.2s:%.2s:%.2s",
			s.c_str() + 2, s.c_str() + 6, s.c_str() + 8,
			s.c_str() + 10, s.c_str() + 12, s.c_str() + 14);
		return buf;
	}
	return s;
}

std::wstring NowString()
{
	SYSTEMTIME st = { 0 };
	GetLocalTime(&st);
	wchar_t buf[40] = { 0 };
	_snwprintf_s(buf, _countof(buf), _TRUNCATE, L"%04d-%02d-%02d %02d:%02d:%02d",
		st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond);
	return buf;
}