#include "pch.h"
#include "arkopdf/Text.h"

CStringA _UnicodeToUtf8(const CString& unicode)
{
	int len = 0;
	len = ::WideCharToMultiByte(CP_UTF8, 0, (LPCWSTR)unicode, -1, NULL, 0, NULL, NULL);
	char* szUtf8 = new char[len + 1];
	memset(szUtf8, 0, len + 1);
	::WideCharToMultiByte(CP_UTF8, 0, (LPCWSTR)unicode, -1, szUtf8, len, NULL, NULL);
	CStringA csRel = szUtf8;
	delete[] szUtf8;
	return csRel;
}

CString _Utf8ToUnicode(const CStringA& utf8)
{
	int len = ::MultiByteToWideChar(CP_UTF8, 0, (LPCSTR)utf8, -1, NULL, 0);
	LPWSTR pStr = new wchar_t[len + 1];
	memset(pStr, 0, sizeof(wchar_t) * (len + 1));
	::MultiByteToWideChar(CP_UTF8, 0, (LPCSTR)utf8, -1, pStr, len);
	CString cs = pStr;
	delete[] pStr;
	return cs;
}

CStringA AmdWToUtf8(const CString& cs)
{
	if (cs.IsEmpty()) return CStringA();
	int n = ::WideCharToMultiByte(CP_UTF8, 0, cs, cs.GetLength(), NULL, 0, NULL, NULL);
	if (n <= 0) return CStringA();
	CStringA out;
	LPSTR p = out.GetBuffer(n);
	::WideCharToMultiByte(CP_UTF8, 0, cs, cs.GetLength(), p, n, NULL, NULL);
	out.ReleaseBuffer(n);
	return out;
}

CString AmdUtf8ToW(const CStringA& a)
{
	if (a.IsEmpty()) return CString();
	int n = ::MultiByteToWideChar(CP_UTF8, 0, a, a.GetLength(), NULL, 0);
	if (n <= 0) return CString();
	CString out;
	LPWSTR p = out.GetBuffer(n);
	::MultiByteToWideChar(CP_UTF8, 0, a, a.GetLength(), p, n);
	out.ReleaseBuffer(n);
	return out;
}

CString AmdExtOf(LPCTSTR pszFile)
{
	CString cs(pszFile ? pszFile : _T(""));
	int nSlash = max(cs.ReverseFind(_T('\\')), cs.ReverseFind(_T('/')));
	int nDot = cs.ReverseFind(_T('.'));
	if (nDot <= nSlash) return CString();
	CString csExt = cs.Mid(nDot + 1);
	csExt.MakeLower();
	return csExt;
}

CString AmdFileNameOf(LPCTSTR pszFile)
{
	CString cs(pszFile ? pszFile : _T(""));
	int nSlash = max(cs.ReverseFind(_T('\\')), cs.ReverseFind(_T('/')));
	if (nSlash < 0) return cs;
	return cs.Mid(nSlash + 1);
}

CStringA AmdUrlEncodeSegment(const CString& cs)
{
	CStringA aUtf8 = AmdWToUtf8(cs);
	CStringA aOut;
	for (int i = 0; i < aUtf8.GetLength(); i++) {
		unsigned char c = (unsigned char)aUtf8[i];
		if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
		    (c >= '0' && c <= '9') ||
		    c == '-' || c == '_' || c == '.' || c == '~') {
			aOut.AppendChar((char)c);
		}
		else {
			char sz[8] = { 0 };
			sprintf_s(sz, sizeof(sz), "%%%02X", (unsigned)c);
			aOut += sz;
		}
	}
	return aOut;
}

CString AmdUrlEncode(LPCTSTR pszValue)
{
	return AmdUtf8ToW(AmdUrlEncodeSegment(CString(pszValue != NULL ? pszValue : L"")));
}
