#include "pch.h"
#include "GenericConfig.h"

namespace {

CString ReadEnv(LPCTSTR pszName)
{
	wchar_t szBuf[1024] = {0};
	DWORD n = ::GetEnvironmentVariableW(pszName, szBuf, 1024);
	return (n > 0 && n < 1024) ? CString(szBuf) : CString();
}

CString ReadIni(LPCTSTR pszKey)
{
	wchar_t szBuf[1024] = {0};
	::GetPrivateProfileStringW(L"provider", pszKey, L"", szBuf, 1024,
	                           CGenericConfig::ConfigPath());
	return CString(szBuf);
}

CString TrimTrailingSlash(CString s)
{
	while (!s.IsEmpty() && (s.Right(1) == L"/" || s.Right(1) == L"\\")) {
		s.Delete(s.GetLength() - 1);
	}
	return s;
}

} 

CString CGenericConfig::ConfigPath()
{
	wchar_t szAppData[MAX_PATH] = {0};
	if (::GetEnvironmentVariableW(L"APPDATA", szAppData, MAX_PATH) == 0) {
		return CString();
	}
	CString cs(szAppData);
	cs += L"\\ArkoPDF\\provider.ini";
	return cs;
}

CString CGenericConfig::Endpoint()
{
	CString cs = ReadEnv(L"ARKOPDF_PROVIDER_ENDPOINT");
	if (cs.IsEmpty()) {
		cs = ReadIni(L"endpoint");
	}
	return TrimTrailingSlash(cs);
}

CString CGenericConfig::Token()
{
	CString cs = ReadEnv(L"ARKOPDF_PROVIDER_TOKEN");
	if (cs.IsEmpty()) {
		cs = ReadIni(L"token");
	}
	return cs;
}

CString CGenericConfig::ApiUrl(LPCTSTR pszPath)
{
	CString csEndpoint = Endpoint();
	if (csEndpoint.IsEmpty()) {
		return CString();
	}
	CString csPath(pszPath != NULL ? pszPath : L"");
	if (!csPath.IsEmpty() && csPath.Left(1) != L"/") {
		csPath = L"/" + csPath;
	}
	return csEndpoint + L"/api/v1" + csPath;
}
