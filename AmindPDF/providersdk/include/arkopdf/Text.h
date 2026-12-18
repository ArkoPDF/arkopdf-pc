#pragma once

#include <afxwin.h>


CStringA _UnicodeToUtf8(const CString& unicode);
CString _Utf8ToUnicode(const CStringA& utf8);
CStringA AmdWToUtf8(const CString& cs);
CString  AmdUtf8ToW(const CStringA& a);

CString AmdExtOf(LPCTSTR pszFile);
CString AmdFileNameOf(LPCTSTR pszFile);
CStringA AmdUrlEncodeSegment(const CString& cs);
CString  AmdUrlEncode(LPCTSTR pszValue);
