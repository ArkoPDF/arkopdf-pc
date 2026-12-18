#pragma once

#include "Types.h"
#include "Progress.h"







class IOcrService
{
public:
	virtual ~IOcrService() {}

	virtual BOOL IsAvailable() const = 0;

	







	virtual BOOL Recognize(LPCTSTR pszLocalFile, LPCTSTR pszLang, LPCTSTR pszDstFile,
	                       CString& csTextOut, iAmdEdt_Progress* pProgress,
	                       CString& csErrOut, int* pnErrOut = NULL) = 0;
};
