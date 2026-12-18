#pragma once

#include "Types.h"
#include "Progress.h"







class ICloudService
{
public:
	virtual ~ICloudService() {}

	virtual BOOL IsConfigured() const = 0;

	




	virtual BOOL ListAll(CArray<ArkCloudNode, ArkCloudNode&>& arrOut,
	                     CString& csErrOut, int* pnErrOut = NULL) = 0;

	





	virtual BOOL Upload(LPCTSTR pszLocalFile, LPCTSTR pszTitle, LPCTSTR pszParentId,
	                    ArkCloudNode& nodeOut, iAmdEdt_Progress* pProgress,
	                    CString& csErrOut, int* pnErrOut = NULL) = 0;

	


	virtual BOOL Update(LPCTSTR pszLocalFile, LPCTSTR pszNodeId,
	                    ArkCloudNode& nodeOut, iAmdEdt_Progress* pProgress,
	                    CString& csErrOut, int* pnErrOut = NULL) = 0;

	
	virtual BOOL Download(LPCTSTR pszNodeId, LPCTSTR pszDstFile,
	                      iAmdEdt_Progress* pProgress,
	                      CString& csErrOut, int* pnErrOut = NULL) = 0;

	
	virtual BOOL Delete(LPCTSTR pszNodeId, BOOL bPermanent,
	                    CString& csErrOut, int* pnErrOut = NULL) = 0;

	virtual BOOL GetQuota(ArkCloudQuota& quotaOut,
	                      CString& csErrOut, int* pnErrOut = NULL) = 0;

	virtual BOOL ListVersions(LPCTSTR pszNodeId,
	                          CArray<ArkCloudVersion, ArkCloudVersion&>& arrOut,
	                          CString& csErrOut, int* pnErrOut = NULL) = 0;
};
