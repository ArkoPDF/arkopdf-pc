#pragma once

#include <vector>

#include "../PDSDK/include/ipdf_document.h"
#include "../PDSDK/include/ipdf_optimizer.h"
#include "opt_settings.h"




namespace optui {

enum OptDocStatus
{
	OPT_DOC_OK = 0,
	OPT_DOC_FAIL_OPEN,		
	OPT_DOC_FAIL_PASSWORD	
};

struct OptFontRow
{
	CString name;
	BOOL	embedded;
};

struct OptDocInfo
{
	long long	fileSize;		
	int			pageCount;
	BOOL		encrypted;
	std::vector<OptFontRow> fonts;
};


OptDocStatus QueryDocument(const CString& csPath, const CStringA& aPwd, OptDocInfo* pInfo);


class IOptSink
{
public:
	virtual ~IOptSink() {}
	virtual void OnProgress(int nPercent) = 0;
	virtual bool IsCancelled() = 0;
};

enum OptRunStatus
{
	OPT_RUN_OK = 0,
	OPT_RUN_CANCELLED,
	OPT_RUN_FAIL_OPEN,
	OPT_RUN_FAIL_PASSWORD,
	OPT_RUN_FAIL_OPTIMIZE,	
	OPT_RUN_FAIL_SAVE
};


int RunAudit(const CString& csPath, const CStringA& aPwd, const OptSettings& opt,
			 PDSDK_OptimizeAudit* pAudit, IOptSink* pSink);


int RunOptimize(const CString& csSrc, const CStringA& aPwd, const CString& csDest,
				const OptSettings& opt, PDSDK_OptimizeAudit* pAuditOut, IOptSink* pSink);



BOOL LoadLicenseToken(unsigned char* pBuf, UINT nCap, UINT& nLen);



BOOL DebugSkipGate();


CString FormatBytes(long long nBytes);
CString FormatPercent(long long nSaving, long long nTotal);

} 
