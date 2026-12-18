#pragma once

#include "Types.h"
#include "Progress.h"







class IConvertService
{
public:
	virtual ~IConvertService() {}

	virtual BOOL IsConfigured() const = 0;

	





	virtual CString ResolveToolId(LPCTSTR pszOp, LPCTSTR pszSrcFileName) = 0;

	
	virtual BOOL Submit(LPCTSTR pszSrcFile, LPCTSTR pszToolId, LPCTSTR pszPassword,
	                    CString& csJobIdOut, CString& csErrOut, int* pnErrOut = NULL,
	                    iAmdEdt_Progress* pProgress = NULL) = 0;

	
	virtual BOOL Query(LPCTSTR pszJobId, AmdConvertState& stateOut,
	                   CString& csErrOut, int* pnErrOut = NULL) = 0;

	
	virtual BOOL Download(LPCTSTR pszJobId, LPCTSTR pszFileName, LPCTSTR pszDstFile,
	                      iAmdEdt_Progress* pProgress = NULL,
	                      CString* pcsErrOut = NULL, int* pnErrOut = NULL) = 0;
};
