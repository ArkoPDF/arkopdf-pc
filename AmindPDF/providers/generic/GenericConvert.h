#pragma once

#include "arkopdf/IConvertService.h"

class CGenericAccount;


class CGenericConvert : public IConvertService
{
public:
	explicit CGenericConvert(CGenericAccount* pAccount);

	BOOL IsConfigured() const override;
	CString ResolveToolId(LPCTSTR pszOp, LPCTSTR pszSrcFileName) override;
	BOOL Submit(LPCTSTR pszSrcFile, LPCTSTR pszToolId, LPCTSTR pszPassword,
	            CString& csJobIdOut, CString& csErrOut, int* pnErrOut = NULL,
	            iAmdEdt_Progress* pProgress = NULL) override;
	BOOL Query(LPCTSTR pszJobId, AmdConvertState& stateOut,
	           CString& csErrOut, int* pnErrOut = NULL) override;
	BOOL Download(LPCTSTR pszJobId, LPCTSTR pszFileName, LPCTSTR pszDstFile,
	              iAmdEdt_Progress* pProgress = NULL,
	              CString* pcsErrOut = NULL, int* pnErrOut = NULL) override;

private:
	CGenericAccount* m_pAccount;
};
