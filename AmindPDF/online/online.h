#pragma once
#include "../providersdk/include/arkopdf/Progress.h"
#include "../providersdk/include/arkopdf/Text.h"
#include <WinInet.h>


BOOL _UploadFile(const CString& csSrv, const CString csFile, iAmdEdt_Progress* pProgress = NULL);
BOOL _DownloadFile(const CString& csSrv, const CString csDstFile, const CString& csMyHeader, iAmdEdt_Progress* pProgress = NULL);
CString _GetMacAddress();

BOOL AmdEdt_GetFromServer(const CString& csUrl, const CString& csMyHeader, CStringA& outRespone, iAmdEdt_Progress* pProgress = NULL);
BOOL AmdEdt_GetFromServer2(const CString& csUrl, const CString& csMyHeader, LPBYTE& pBuf, int& nLen, iAmdEdt_Progress* pProgress = NULL);
BOOL AmdEdt_PosData(const CString& csSrv, const CString csData, CStringA& outRespone, iAmdEdt_Progress* pProgress = NULL);
BOOL AmdEdt_PosJsonData(const CString& csSrv, const CString& csAuthor, const CString csJsonData, CStringA& outRespone, iAmdEdt_Progress* pProgress = NULL);
BOOL AmdEdt_PosJsonData2(const CString& csSrv, const CString& csAuthor, const CString csJsonData, LPBYTE& pBuf, int& nLen, iAmdEdt_Progress* pProgress = NULL);
BOOL AmdEdt_PostEmptyByAuthorize(const CString& csSrv, const CString csAuthorize, CStringA& outRespone);
BOOL AmdEdt_StartOCR(const CString& csSrv, const CString csFile, 
	const CStringArray& arrNames, const CStringArray& arrValues, CStringA& outRespone, iAmdEdt_Progress* pProgress = NULL);