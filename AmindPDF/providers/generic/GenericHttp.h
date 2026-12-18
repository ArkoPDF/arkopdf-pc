#pragma once

#include <afxwin.h>
#include <afxinet.h>
#include "arkopdf/Types.h"
#include "arkopdf/Progress.h"

struct GenericHttpResponse
{
	DWORD status;
	CStringA body;

	GenericHttpResponse() : status(0) {}
};





class CGenericHttp
{
public:
	
	static BOOL Request(LPCTSTR pszVerb, const CString& csUrl, const CString& csBearer,
	                    const CStringA* pBody, LPCTSTR pszContentType, DWORD dwTimeoutMs,
	                    GenericHttpResponse& resp, CString& csErr, int* pnErr);

	static BOOL GetToFile(const CString& csUrl, LPCTSTR pszDst,
	                      iAmdEdt_Progress* pProgress,
	                      CString& csErr, int* pnErr);

	
	static BOOL PutFile(const CString& csUrl, LPCTSTR pszSrc,
	                    iAmdEdt_Progress* pProgress,
	                    CString& csErr, int* pnErr);

	static BOOL PostMultipart(const CString& csUrl, const CString& csBearer,
	                          const CStringArray& arrNames, const CStringArray& arrValues,
	                          LPCTSTR pszFileField, LPCTSTR pszFilePath,
	                          GenericHttpResponse& resp, CString& csErr, int* pnErr);

	
	static void MapStatus(DWORD status, const CStringA& body, CString& csErr, int* pnErr);

	static CStringA ToUtf8(const CString& s);
	static CString FromUtf8(const CStringA& s);
	static CString UrlEncode(LPCTSTR psz);
	static CString MimeOfFile(LPCTSTR pszPath);
};
