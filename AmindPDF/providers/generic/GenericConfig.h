#pragma once

#include <afxwin.h>










class CGenericConfig
{
public:
	static CString Endpoint();
	static CString Token();
	static CString ApiUrl(LPCTSTR pszPath);
	static CString ConfigPath();
};
