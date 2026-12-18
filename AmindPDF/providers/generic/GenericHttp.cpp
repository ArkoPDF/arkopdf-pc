#include "pch.h"
#include "GenericHttp.h"
#include "json/json.h"

namespace {

const DWORD kConnectTimeoutMs = 15000;
const DWORD kIoTimeoutMs = 300000;

struct HttpUrl
{
	DWORD service;
	CString server;
	CString object;
	INTERNET_PORT port;
};

bool ParseUrl(const CString& csUrl, HttpUrl& out)
{
	out.service = 0;
	out.port = 0;
	if (csUrl.IsEmpty()) {
		return false;
	}
	return AfxParseURL(csUrl, out.service, out.server, out.object, out.port) != FALSE;
}

DWORD FlagsFor(const HttpUrl& url)
{
	DWORD flags = INTERNET_FLAG_RELOAD | INTERNET_FLAG_NO_CACHE_WRITE;
	if (url.service == AFX_INET_SERVICE_HTTPS) {
		flags |= INTERNET_FLAG_SECURE;
	}
	return flags;
}

void CloseHandles(CHttpFile*& pFile, CHttpConnection*& pConn)
{
	if (pFile != NULL) {
		pFile->Close();
		delete pFile;
		pFile = NULL;
	}
	if (pConn != NULL) {
		pConn->Close();
		delete pConn;
		pConn = NULL;
	}
}

BOOL NetFail(CInternetException* pEx, CString& csErr, int* pnErr)
{
	const DWORD dw = (pEx != NULL) ? pEx->m_dwError : 0;
	if (pEx != NULL) {
		pEx->Delete();
	}
	if (pnErr) *pnErr = AmdApiErrNetwork;
	csErr.Format(L"network error (%lu)", (unsigned long)dw);
	return FALSE;
}

BOOL ReadAll(CHttpFile* pFile, CStringA& aBody)
{
	char buf[8192];
	UINT n = 0;
	while ((n = pFile->Read(buf, sizeof(buf))) > 0) {
		aBody.Append(buf, (int)n);
	}
	return TRUE;
}

CString FileNameOf(LPCTSTR pszPath)
{
	CString cs(pszPath);
	const int nPos = cs.ReverseFind(L'\\');
	if (nPos >= 0) {
		return cs.Right(cs.GetLength() - nPos - 1);
	}
	const int nPos2 = cs.ReverseFind(L'/');
	if (nPos2 >= 0) {
		return cs.Right(cs.GetLength() - nPos2 - 1);
	}
	return cs;
}

} 

CStringA CGenericHttp::ToUtf8(const CString& s)
{
	if (s.IsEmpty()) {
		return CStringA();
	}
	const int n = ::WideCharToMultiByte(CP_UTF8, 0, s, s.GetLength(), NULL, 0, NULL, NULL);
	if (n <= 0) {
		return CStringA();
	}
	CStringA out;
	LPSTR p = out.GetBuffer(n);
	::WideCharToMultiByte(CP_UTF8, 0, s, s.GetLength(), p, n, NULL, NULL);
	out.ReleaseBuffer(n);
	return out;
}

CString CGenericHttp::FromUtf8(const CStringA& s)
{
	if (s.IsEmpty()) {
		return CString();
	}
	const int n = ::MultiByteToWideChar(CP_UTF8, 0, s, s.GetLength(), NULL, 0);
	if (n <= 0) {
		return CString();
	}
	CString out;
	LPWSTR p = out.GetBuffer(n);
	::MultiByteToWideChar(CP_UTF8, 0, s, s.GetLength(), p, n);
	out.ReleaseBuffer(n);
	return out;
}

CString CGenericHttp::UrlEncode(LPCTSTR psz)
{
	const CStringA a = ToUtf8(CString(psz != NULL ? psz : L""));
	CStringA out;
	for (int i = 0; i < a.GetLength(); i++) {
		const unsigned char c = (unsigned char)a.GetAt(i);
		if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
		    (c >= '0' && c <= '9') || c == '-' || c == '_' || c == '.' || c == '~') {
			out.AppendChar((char)c);
		} else {
			CStringA part;
			part.Format("%%%02X", c);
			out += part;
		}
	}
	return FromUtf8(out);
}

CString CGenericHttp::MimeOfFile(LPCTSTR pszPath)
{
	CString cs(pszPath != NULL ? pszPath : L"");
	cs.MakeLower();
	if (cs.Right(4) == L".pdf") return L"application/pdf";
	if (cs.Right(5) == L".docx") return L"application/vnd.openxmlformats-officedocument.wordprocessingml.document";
	if (cs.Right(5) == L".xlsx") return L"application/vnd.openxmlformats-officedocument.spreadsheetml.sheet";
	if (cs.Right(5) == L".pptx") return L"application/vnd.openxmlformats-officedocument.presentationml.presentation";
	if (cs.Right(4) == L".png") return L"image/png";
	if (cs.Right(4) == L".jpg" || cs.Right(5) == L".jpeg") return L"image/jpeg";
	if (cs.Right(4) == L".txt") return L"text/plain";
	return L"application/octet-stream";
}

BOOL CGenericHttp::Request(LPCTSTR pszVerb, const CString& csUrl, const CString& csBearer,
                           const CStringA* pBody, LPCTSTR pszContentType, DWORD dwTimeoutMs,
                           GenericHttpResponse& resp, CString& csErr, int* pnErr)
{
	resp = GenericHttpResponse();
	csErr.Empty();

	HttpUrl url;
	if (!ParseUrl(csUrl, url)) {
		if (pnErr) *pnErr = AmdApiErrLocal;
		csErr = L"invalid endpoint";
		return FALSE;
	}

	CInternetSession session;
	session.SetOption(INTERNET_OPTION_CONNECT_TIMEOUT, kConnectTimeoutMs);
	session.SetOption(INTERNET_OPTION_SEND_TIMEOUT, dwTimeoutMs);
	session.SetOption(INTERNET_OPTION_RECEIVE_TIMEOUT, dwTimeoutMs);

	CHttpConnection* pConn = NULL;
	CHttpFile* pFile = NULL;
	try {
		pConn = session.GetHttpConnection(url.server, url.port);
		if (pConn == NULL) {
			if (pnErr) *pnErr = AmdApiErrNetwork;
			return FALSE;
		}
		pFile = pConn->OpenRequest(pszVerb, url.object, NULL, 0, 0, _T("HTTP/1.1"), FlagsFor(url));
		if (pFile == NULL) {
			CloseHandles(pFile, pConn);
			if (pnErr) *pnErr = AmdApiErrNetwork;
			return FALSE;
		}

		CString csHeaders = L"Accept: application/json\r\n";
		if (pszContentType != NULL && *pszContentType != 0) {
			csHeaders += L"Content-Type: ";
			csHeaders += pszContentType;
			csHeaders += L"\r\n";
		}
		if (!csBearer.IsEmpty()) {
			csHeaders += L"Authorization: Bearer ";
			csHeaders += csBearer;
			csHeaders += L"\r\n";
		}

		BOOL bSent = FALSE;
		if (pBody != NULL) {
			bSent = pFile->SendRequest(csHeaders, (DWORD)-1,
			                           (LPVOID)pBody->GetString(), (DWORD)pBody->GetLength());
		} else {
			bSent = pFile->SendRequest(csHeaders, (DWORD)-1);
		}
		if (!bSent) {
			CloseHandles(pFile, pConn);
			if (pnErr) *pnErr = AmdApiErrNetwork;
			return FALSE;
		}

		DWORD dwStatus = 0;
		pFile->QueryInfoStatusCode(dwStatus);
		resp.status = dwStatus;
		ReadAll(pFile, resp.body);
		CloseHandles(pFile, pConn);
		return TRUE;
	} catch (CInternetException* pEx) {
		CloseHandles(pFile, pConn);
		return NetFail(pEx, csErr, pnErr);
	}
}

BOOL CGenericHttp::GetToFile(const CString& csUrl, LPCTSTR pszDst,
                             iAmdEdt_Progress* pProgress,
                             CString& csErr, int* pnErr)
{
	csErr.Empty();
	HttpUrl url;
	if (!ParseUrl(csUrl, url)) {
		if (pnErr) *pnErr = AmdApiErrLocal;
		return FALSE;
	}

	CInternetSession session;
	session.SetOption(INTERNET_OPTION_CONNECT_TIMEOUT, kConnectTimeoutMs);
	session.SetOption(INTERNET_OPTION_SEND_TIMEOUT, kIoTimeoutMs);
	session.SetOption(INTERNET_OPTION_RECEIVE_TIMEOUT, kIoTimeoutMs);

	CHttpConnection* pConn = NULL;
	CHttpFile* pFile = NULL;
	CFile out;
	try {
		pConn = session.GetHttpConnection(url.server, url.port);
		if (pConn == NULL) {
			if (pnErr) *pnErr = AmdApiErrNetwork;
			return FALSE;
		}
		pFile = pConn->OpenRequest(L"GET", url.object, NULL, 0, 0, _T("HTTP/1.1"), FlagsFor(url));
		if (pFile == NULL) {
			CloseHandles(pFile, pConn);
			if (pnErr) *pnErr = AmdApiErrNetwork;
			return FALSE;
		}
		if (!pFile->SendRequest()) {
			CloseHandles(pFile, pConn);
			if (pnErr) *pnErr = AmdApiErrNetwork;
			return FALSE;
		}

		DWORD dwStatus = 0;
		pFile->QueryInfoStatusCode(dwStatus);
		if (dwStatus < 200 || dwStatus >= 300) {
			CStringA body;
			ReadAll(pFile, body);
			MapStatus(dwStatus, body, csErr, pnErr);
			CloseHandles(pFile, pConn);
			return FALSE;
		}

		if (!out.Open(pszDst, CFile::modeCreate | CFile::modeWrite | CFile::shareDenyNone)) {
			CloseHandles(pFile, pConn);
			if (pnErr) *pnErr = AmdApiErrLocal;
			return FALSE;
		}
		if (pProgress != NULL) {
			pProgress->SetRange(0.f, 100.f);
		}
		char buf[65536];
		UINT n = 0;
		while ((n = pFile->Read(buf, sizeof(buf))) > 0) {
			out.Write(buf, n);
			if (pProgress != NULL && pProgress->IsCancel() != 0) {
				out.Close();
				CloseHandles(pFile, pConn);
				if (pnErr) *pnErr = AmdApiErrCanceled;
				return FALSE;
			}
		}
		out.Close();
		CloseHandles(pFile, pConn);
		if (pProgress != NULL) {
			pProgress->SetCurPos(100.f);
		}
		return TRUE;
	} catch (CInternetException* pEx) {
		if (out.m_hFile != CFile::hFileNull) {
			out.Close();
		}
		CloseHandles(pFile, pConn);
		return NetFail(pEx, csErr, pnErr);
	}
}

BOOL CGenericHttp::PutFile(const CString& csUrl, LPCTSTR pszSrc,
                           iAmdEdt_Progress* pProgress,
                           CString& csErr, int* pnErr)
{
	csErr.Empty();
	HttpUrl url;
	if (!ParseUrl(csUrl, url)) {
		if (pnErr) *pnErr = AmdApiErrLocal;
		return FALSE;
	}

	CFile src;
	if (!src.Open(pszSrc, CFile::modeRead | CFile::shareDenyNone)) {
		if (pnErr) *pnErr = AmdApiErrLocal;
		return FALSE;
	}
	const ULONGLONG nLen = src.GetLength();

	CInternetSession session;
	session.SetOption(INTERNET_OPTION_CONNECT_TIMEOUT, kConnectTimeoutMs);
	session.SetOption(INTERNET_OPTION_SEND_TIMEOUT, kIoTimeoutMs);
	session.SetOption(INTERNET_OPTION_RECEIVE_TIMEOUT, kIoTimeoutMs);

	CHttpConnection* pConn = NULL;
	CHttpFile* pFile = NULL;
	try {
		pConn = session.GetHttpConnection(url.server, url.port);
		if (pConn == NULL) {
			src.Close();
			if (pnErr) *pnErr = AmdApiErrNetwork;
			return FALSE;
		}
		pFile = pConn->OpenRequest(L"PUT", url.object, NULL, 0, 0, _T("HTTP/1.1"), FlagsFor(url));
		if (pFile == NULL) {
			src.Close();
			CloseHandles(pFile, pConn);
			if (pnErr) *pnErr = AmdApiErrNetwork;
			return FALSE;
		}

		
		if (!pFile->SendRequestEx((DWORD)nLen)) {
			src.Close();
			CloseHandles(pFile, pConn);
			if (pnErr) *pnErr = AmdApiErrNetwork;
			return FALSE;
		}
		if (pProgress != NULL) {
			pProgress->SetRange(0.f, 100.f);
		}
		BYTE buf[65536];
		ULONGLONG nDone = 0;
		UINT n = 0;
		while ((n = src.Read(buf, sizeof(buf))) > 0) {
			pFile->Write(buf, n);
			nDone += n;
			if (pProgress != NULL) {
				const float f = (nLen > 0) ? (float)((double)nDone * 100.0 / (double)nLen) : 100.f;
				pProgress->SetCurPos(f);
				if (pProgress->IsCancel() != 0) {
					src.Close();
					CloseHandles(pFile, pConn);
					if (pnErr) *pnErr = AmdApiErrCanceled;
					return FALSE;
				}
			}
		}
		src.Close();
		pFile->EndRequest();

		DWORD dwStatus = 0;
		pFile->QueryInfoStatusCode(dwStatus);
		CStringA body;
		ReadAll(pFile, body);
		CloseHandles(pFile, pConn);
		if (dwStatus < 200 || dwStatus >= 300) {
			MapStatus(dwStatus, body, csErr, pnErr);
			return FALSE;
		}
		return TRUE;
	} catch (CInternetException* pEx) {
		if (src.m_hFile != CFile::hFileNull) {
			src.Close();
		}
		CloseHandles(pFile, pConn);
		return NetFail(pEx, csErr, pnErr);
	}
}

BOOL CGenericHttp::PostMultipart(const CString& csUrl, const CString& csBearer,
                                 const CStringArray& arrNames, const CStringArray& arrValues,
                                 LPCTSTR pszFileField, LPCTSTR pszFilePath,
                                 GenericHttpResponse& resp, CString& csErr, int* pnErr)
{
	resp = GenericHttpResponse();
	csErr.Empty();

	HttpUrl url;
	if (!ParseUrl(csUrl, url)) {
		if (pnErr) *pnErr = AmdApiErrLocal;
		return FALSE;
	}

	const CString csBoundary = L"----ArkoPDFBoundary7d3f1a9c";
	CStringA aBody;
	for (int i = 0; i < arrNames.GetSize(); i++) {
		CStringA part;
		part += "--"; part += ToUtf8(csBoundary); part += "\r\n";
		part += "Content-Disposition: form-data; name=\"";
		part += ToUtf8(arrNames[i]);
		part += "\"\r\n\r\n";
		part += ToUtf8(arrValues[i]);
		part += "\r\n";
		aBody += part;
	}

	CFile src;
	ULONGLONG nFileLen = 0;
	CStringA aFileHead;
	if (pszFilePath != NULL && *pszFilePath != 0 && pszFileField != NULL && *pszFileField != 0) {
		if (!src.Open(pszFilePath, CFile::modeRead | CFile::shareDenyNone)) {
			if (pnErr) *pnErr = AmdApiErrLocal;
			return FALSE;
		}
		nFileLen = src.GetLength();
		aFileHead += "--"; aFileHead += ToUtf8(csBoundary); aFileHead += "\r\n";
		aFileHead += "Content-Disposition: form-data; name=\"";
		aFileHead += ToUtf8(CString(pszFileField));
		aFileHead += "\"; filename=\"";
		aFileHead += ToUtf8(FileNameOf(pszFilePath));
		aFileHead += "\"\r\n";
		aFileHead += "Content-Type: application/octet-stream\r\n\r\n";
		aBody += aFileHead;
	}

	CStringA aTail;
	aTail += "\r\n--"; aTail += ToUtf8(csBoundary); aTail += "--\r\n";
	const DWORD nTotal = (DWORD)(aBody.GetLength() + nFileLen + aTail.GetLength());

	CInternetSession session;
	session.SetOption(INTERNET_OPTION_CONNECT_TIMEOUT, kConnectTimeoutMs);
	session.SetOption(INTERNET_OPTION_SEND_TIMEOUT, kIoTimeoutMs);
	session.SetOption(INTERNET_OPTION_RECEIVE_TIMEOUT, kIoTimeoutMs);

	CHttpConnection* pConn = NULL;
	CHttpFile* pFile = NULL;
	try {
		pConn = session.GetHttpConnection(url.server, url.port);
		if (pConn == NULL) {
			if (src.m_hFile != CFile::hFileNull) src.Close();
			if (pnErr) *pnErr = AmdApiErrNetwork;
			return FALSE;
		}
		pFile = pConn->OpenRequest(L"POST", url.object, NULL, 0, 0, _T("HTTP/1.1"), FlagsFor(url));
		if (pFile == NULL) {
			if (src.m_hFile != CFile::hFileNull) src.Close();
			CloseHandles(pFile, pConn);
			if (pnErr) *pnErr = AmdApiErrNetwork;
			return FALSE;
		}

		CString csHeaders;
		csHeaders.Format(L"Content-Type: multipart/form-data; boundary=%s\r\n",
		                 (LPCTSTR)csBoundary);
		csHeaders += L"Accept: application/json\r\n";
		if (!csBearer.IsEmpty()) {
			csHeaders += L"Authorization: Bearer ";
			csHeaders += csBearer;
			csHeaders += L"\r\n";
		}

		pFile->AddRequestHeaders(csHeaders);
		if (!pFile->SendRequestEx(nTotal)) {
			if (src.m_hFile != CFile::hFileNull) src.Close();
			CloseHandles(pFile, pConn);
			if (pnErr) *pnErr = AmdApiErrNetwork;
			return FALSE;
		}
		if (aBody.GetLength() > 0) {
			pFile->Write(aBody.GetString(), (UINT)aBody.GetLength());
		}
		if (src.m_hFile != CFile::hFileNull) {
			BYTE buf[65536];
			UINT n = 0;
			while ((n = src.Read(buf, sizeof(buf))) > 0) {
				pFile->Write(buf, n);
			}
			src.Close();
		}
		pFile->Write(aTail.GetString(), (UINT)aTail.GetLength());
		pFile->EndRequest();

		DWORD dwStatus = 0;
		pFile->QueryInfoStatusCode(dwStatus);
		resp.status = dwStatus;
		ReadAll(pFile, resp.body);
		CloseHandles(pFile, pConn);
		return TRUE;
	} catch (CInternetException* pEx) {
		if (src.m_hFile != CFile::hFileNull) {
			src.Close();
		}
		CloseHandles(pFile, pConn);
		return NetFail(pEx, csErr, pnErr);
	}
}

void CGenericHttp::MapStatus(DWORD status, const CStringA& body, CString& csErr, int* pnErr)
{
	int code = AmdApiErrServer;
	if (status == 401) {
		code = AmdApiErrUnauthorized;
	} else if (status == 402) {
		code = AmdApiErrQuota;
	} else if (status == 413) {
		code = AmdApiErrTooLarge;
	} else if (status == 503) {
		code = AmdApiErrServiceDown;
	} else if (status >= 400 && status < 500) {
		code = AmdApiErrUnsupported;
	}

	csErr.Empty();
	Json::Reader rd;
	Json::Value root;
	if (!body.IsEmpty() && rd.parse((LPCSTR)body, root)) {
		if (!root["error"].isNull()) {
			const CString csCode = FromUtf8(CStringA(root["error"].asCString()));
			if (csCode == L"trial_exhausted") {
				code = AmdApiErrTrialExhausted;
			} else if (csCode == L"credits_empty" || csCode == L"credits_too_low") {
				code = AmdApiErrQuota;
			}
			if (!root["message"].isNull()) {
				csErr = FromUtf8(CStringA(root["message"].asCString()));
			} else {
				csErr = csCode;
			}
		}
	}
	if (csErr.IsEmpty()) {
		csErr.Format(L"HTTP %lu", (unsigned long)status);
	}
	if (pnErr) {
		*pnErr = code;
	}
}
