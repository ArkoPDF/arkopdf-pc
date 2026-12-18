#pragma once

#include "arkopdf/ICloudService.h"
#include "arkopdf/ApiCaller.h"

class CGenericAccount;





class CGenericCloud : public ICloudService
{
public:
	explicit CGenericCloud(IAmdApiCaller* pAccount);

	BOOL IsConfigured() const override;
	BOOL ListAll(CArray<ArkCloudNode, ArkCloudNode&>& arrOut,
	             CString& csErrOut, int* pnErrOut = NULL) override;
	BOOL Upload(LPCTSTR pszLocalFile, LPCTSTR pszTitle, LPCTSTR pszParentId,
	            ArkCloudNode& nodeOut, iAmdEdt_Progress* pProgress,
	            CString& csErrOut, int* pnErrOut = NULL) override;
	BOOL Update(LPCTSTR pszLocalFile, LPCTSTR pszNodeId,
	            ArkCloudNode& nodeOut, iAmdEdt_Progress* pProgress,
	            CString& csErrOut, int* pnErrOut = NULL) override;
	BOOL Download(LPCTSTR pszNodeId, LPCTSTR pszDstFile,
	              iAmdEdt_Progress* pProgress,
	              CString& csErrOut, int* pnErrOut = NULL) override;
	BOOL Delete(LPCTSTR pszNodeId, BOOL bPermanent,
	            CString& csErrOut, int* pnErrOut = NULL) override;
	BOOL GetQuota(ArkCloudQuota& quotaOut,
	              CString& csErrOut, int* pnErrOut = NULL) override;
	BOOL ListVersions(LPCTSTR pszNodeId,
	                  CArray<ArkCloudVersion, ArkCloudVersion&>& arrOut,
	                  CString& csErrOut, int* pnErrOut = NULL) override;

private:
	BOOL ListFolder(const CString& csParentId, const CString& csParentPath,
	                CArray<ArkCloudNode, ArkCloudNode&>& arrOut, int nDepth,
	                CString& csErrOut, int* pnErrOut);
	BOOL GetNode(LPCTSTR pszNodeId, ArkCloudNode& nodeOut,
	             CString& csErrOut, int* pnErrOut);
	BOOL UploadInternal(LPCTSTR pszLocalFile, LPCTSTR pszTitle,
	                    LPCTSTR pszParentId, LPCTSTR pszOnConflict,
	                    ArkCloudNode& nodeOut, iAmdEdt_Progress* pProgress,
	                    CString& csErrOut, int* pnErrOut);
	BOOL FailFromApi(const class CApiError& err, CString& csErrOut, int* pnErrOut);

	IAmdApiCaller* m_pAccount;
};
