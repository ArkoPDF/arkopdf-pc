#include "pch.h"
#include "../../online/online.h"









BOOL _UploadFile(const CString&, const CString, iAmdEdt_Progress*)
{
	return FALSE;
}

BOOL _DownloadFile(const CString&, const CString, const CString&, iAmdEdt_Progress*)
{
	return FALSE;
}

CString _GetMacAddress()
{
	return CString();
}

BOOL AmdEdt_GetFromServer(const CString&, const CString&, CStringA&, iAmdEdt_Progress*)
{
	return FALSE;
}

BOOL AmdEdt_GetFromServer2(const CString&, const CString&, LPBYTE& pBuf, int& nLen,
                           iAmdEdt_Progress*)
{
	pBuf = NULL;
	nLen = 0;
	return FALSE;
}

BOOL AmdEdt_PosData(const CString&, const CString, CStringA&, iAmdEdt_Progress*)
{
	return FALSE;
}

BOOL AmdEdt_PosJsonData(const CString&, const CString&, const CString, CStringA&,
                        iAmdEdt_Progress*)
{
	return FALSE;
}

BOOL AmdEdt_PosJsonData2(const CString&, const CString&, const CString, LPBYTE& pBuf,
                         int& nLen, iAmdEdt_Progress*)
{
	pBuf = NULL;
	nLen = 0;
	return FALSE;
}

BOOL AmdEdt_PostEmptyByAuthorize(const CString&, const CString, CStringA&)
{
	return FALSE;
}

BOOL AmdEdt_StartOCR(const CString&, const CString,
                     const CStringArray&, const CStringArray&,
                     CStringA&, iAmdEdt_Progress*)
{
	return FALSE;
}
