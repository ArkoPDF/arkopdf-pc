#include "pch.h"
#include "GenericConvert.h"
#include "GenericAccount.h"
#include "GenericHttp.h"
#include "json/json.h"

namespace {

CString ExtOf(LPCTSTR pszFile)
{
	CString cs(pszFile != NULL ? pszFile : L"");
	const int n = cs.ReverseFind(L'.');
	if (n < 0) {
		return CString();
	}
	CString csExt = cs.Right(cs.GetLength() - n - 1);
	csExt.MakeLower();
	return csExt;
}

CString JStr(const Json::Value& v, const char* pszKey)
{
	if (!v.isObject() || !v.isMember(pszKey) || v[pszKey].isNull()) {
		return CString();
	}
	return CGenericHttp::FromUtf8(CStringA(v[pszKey].asCString()));
}

} 

CGenericConvert::CGenericConvert(CGenericAccount* pAccount)
	: m_pAccount(pAccount)
{
}

BOOL CGenericConvert::IsConfigured() const
{
	return m_pAccount != NULL && m_pAccount->IsConfigured();
}

CString CGenericConvert::ResolveToolId(LPCTSTR pszOp, LPCTSTR pszSrcFileName)
{
	CString csOp(pszOp != NULL ? pszOp : L"");
	if (csOp == L"pdf-to-word")  return L"pdf2word";
	if (csOp == L"word-to-pdf")  return L"word2pdf";
	if (csOp == L"pdf-to-excel") return L"pdf2excel";
	if (csOp == L"excel-to-pdf") return L"excel2pdf";
	if (csOp == L"pdf-to-ppt")   return L"pdf2ppt";
	if (csOp == L"ppt-to-pdf")   return L"ppt2pdf";
	if (csOp == L"pdf-to-text")  return L"pdf2txt";
	if (csOp == L"images-to-pdf") {
		const CString csExt = ExtOf(pszSrcFileName);
		if (csExt == L"png") return L"png2pdf";
		if (csExt == L"jpg" || csExt == L"jpeg") return L"jpg2pdf";
		return CString();
	}
	return CString();
}

BOOL CGenericConvert::Submit(LPCTSTR pszSrcFile, LPCTSTR pszToolId, LPCTSTR pszPassword,
                             CString& csJobIdOut, CString& csErrOut, int* pnErrOut,
                             iAmdEdt_Progress* pProgress)
{
	csJobIdOut.Empty();
	csErrOut.Empty();
	if (!IsConfigured()) {
		if (pnErrOut) *pnErrOut = AmdApiErrLocal;
		return FALSE;
	}

	CStringArray names, values;
	names.Add(L"tool");
	values.Add(pszToolId != NULL ? pszToolId : L"");
	if (pszPassword != NULL && *pszPassword != 0) {
		names.Add(L"password");
		values.Add(pszPassword);
	}

	GenericHttpResponse resp;
	const CString csUrl = m_pAccount->MakeClientApiUrl(L"/convert/file");
	if (!CGenericHttp::PostMultipart(csUrl, m_pAccount->GetToken(), names, values,
	                                 L"file", pszSrcFile, resp, csErrOut, pnErrOut)) {
		return FALSE;
	}
	if (resp.status != 200 && resp.status != 201 && resp.status != 202) {
		CGenericHttp::MapStatus(resp.status, resp.body, csErrOut, pnErrOut);
		return FALSE;
	}

	Json::Reader rd;
	Json::Value root;
	if (!rd.parse((LPCSTR)resp.body, root)) {
		csErrOut = L"invalid server response";
		if (pnErrOut) *pnErrOut = AmdApiErrServer;
		return FALSE;
	}
	csJobIdOut = JStr(root, "job_id");
	if (csJobIdOut.IsEmpty()) {
		csErrOut = L"server returned no job_id";
		if (pnErrOut) *pnErrOut = AmdApiErrServer;
		return FALSE;
	}
	return TRUE;
}

BOOL CGenericConvert::Query(LPCTSTR pszJobId, AmdConvertState& stateOut,
                            CString& csErrOut, int* pnErrOut)
{
	stateOut.Clear();
	csErrOut.Empty();
	if (!IsConfigured()) {
		if (pnErrOut) *pnErrOut = AmdApiErrLocal;
		return FALSE;
	}

	CString csPath = L"/convert/file/jobs/";
	csPath += pszJobId;

	CApiError err;
	Json::Value root;
	if (!m_pAccount->ApiCall(L"GET", csPath, NULL, root, &err)) {
		csErrOut = err.strDetail.IsEmpty() ? err.strCode : err.strDetail;
		if (pnErrOut) {
			*pnErrOut = (err.nHttpStatus == 401) ? AmdApiErrUnauthorized : AmdApiErrServer;
		}
		return FALSE;
	}

	stateOut.csStatus = JStr(root, "status");
	stateOut.nProgress = root["progress"].isInt() ? root["progress"].asInt() : 0;
	stateOut.nPosition = root["position"].isInt() ? root["position"].asInt() : 0;
	stateOut.csError = JStr(root, "error");
	const Json::Value& files = root["files"];
	if (files.isArray()) {
		stateOut.nFileCount = (int)files.size();
		if (files.size() > 0) {
			stateOut.csFileName = JStr(files[0], "name");
		}
	}
	return TRUE;
}

BOOL CGenericConvert::Download(LPCTSTR pszJobId, LPCTSTR pszFileName, LPCTSTR pszDstFile,
                               iAmdEdt_Progress* pProgress,
                               CString* pcsErrOut, int* pnErrOut)
{
	CString csErr;
	csErr.Empty();
	if (!IsConfigured()) {
		if (pnErrOut) *pnErrOut = AmdApiErrLocal;
		if (pcsErrOut) *pcsErrOut = csErr;
		return FALSE;
	}

	CString csPath = L"/convert/file/";
	csPath += pszJobId;
	csPath += L"/";
	csPath += CGenericHttp::UrlEncode(pszFileName);

	const CString csUrl = m_pAccount->MakeClientApiUrl(csPath);
	const BOOL bOk = CGenericHttp::GetToFile(csUrl, pszDstFile, pProgress, csErr, pnErrOut);
	if (pcsErrOut != NULL) {
		*pcsErrOut = csErr;
	}
	return bOk;
}
