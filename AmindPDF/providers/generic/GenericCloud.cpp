#include "pch.h"
#include "GenericCloud.h"
#include "GenericAccount.h"
#include "GenericHttp.h"
#include "json/json.h"

namespace {

CString JStr(const Json::Value& v, const char* pszKey)
{
	if (!v.isObject() || !v.isMember(pszKey) || v[pszKey].isNull()) {
		return CString();
	}
	return CGenericHttp::FromUtf8(CStringA(v[pszKey].asCString()));
}

__int64 JInt64(const Json::Value& v, const char* pszKey, __int64 nDefault)
{
	if (!v.isObject() || !v.isMember(pszKey) || v[pszKey].isNull()) {
		return nDefault;
	}
	return (__int64)v[pszKey].asInt64();
}

int JInt(const Json::Value& v, const char* pszKey, int nDefault)
{
	if (!v.isObject() || !v.isMember(pszKey) || v[pszKey].isNull()) {
		return nDefault;
	}
	return v[pszKey].asInt();
}

void FillNode(const Json::Value& v, ArkCloudNode& node)
{
	node.Clear();
	node.csId = JStr(v, "id");
	node.csParentId = JStr(v, "parent_id");
	node.csKind = JStr(v, "kind");
	node.csName = JStr(v, "name");
	node.csPath = JStr(v, "path");
	if (node.csPath.IsEmpty()) {
		node.csPath = node.csName;
	}
	node.csSha256 = JStr(v, "sha256");
	node.csMime = JStr(v, "mime");
	node.csUpdatedAt = JStr(v, "updated_at");
	node.nSizeBytes = JInt64(v, "size_bytes", 0);
	node.nVersion = JInt(v, "version", 0);
	node.bTrashed = v.isObject() && v.isMember("trashed_at") && !v["trashed_at"].isNull();
}

CString FileNameOf(LPCTSTR pszPath)
{
	CString cs(pszPath != NULL ? pszPath : L"");
	int n = cs.ReverseFind(L'\\');
	if (n < 0) n = cs.ReverseFind(L'/');
	return (n >= 0) ? cs.Right(cs.GetLength() - n - 1) : cs;
}

} 

CGenericCloud::CGenericCloud(IAmdApiCaller* pAccount)
	: m_pAccount(pAccount)
{
}

BOOL CGenericCloud::IsConfigured() const
{
	return m_pAccount != NULL && m_pAccount->IsConfigured();
}

BOOL CGenericCloud::FailFromApi(const CApiError& err, CString& csErrOut, int* pnErrOut)
{
	csErrOut = err.strDetail;
	if (csErrOut.IsEmpty()) {
		csErrOut = err.strCode;
	}
	int code = AmdApiErrServer;
	if (err.nHttpStatus == 0) {
		code = AmdApiErrNetwork;
	} else if (err.nHttpStatus == 401) {
		code = AmdApiErrUnauthorized;
	} else if (err.nHttpStatus == 402) {
		code = AmdApiErrQuota;
	} else if (err.nHttpStatus == 413) {
		code = AmdApiErrTooLarge;
	} else if (err.nHttpStatus == 503) {
		code = AmdApiErrServiceDown;
	}
	if (pnErrOut) {
		*pnErrOut = code;
	}
	return FALSE;
}

BOOL CGenericCloud::ListAll(CArray<ArkCloudNode, ArkCloudNode&>& arrOut,
                            CString& csErrOut, int* pnErrOut)
{
	arrOut.RemoveAll();
	csErrOut.Empty();
	if (!IsConfigured()) {
		if (pnErrOut) *pnErrOut = AmdApiErrLocal;
		return FALSE;
	}
	return ListFolder(CString(), CString(), arrOut, 0, csErrOut, pnErrOut);
}

BOOL CGenericCloud::ListFolder(const CString& csParentId, const CString& csParentPath,
                               CArray<ArkCloudNode, ArkCloudNode&>& arrOut, int nDepth,
                               CString& csErrOut, int* pnErrOut)
{
	if (nDepth > 16) {
		return TRUE;
	}
	CString csPath = L"/documents";
	if (!csParentId.IsEmpty()) {
		csPath += L"?parent_id=";
		csPath += CGenericHttp::UrlEncode(csParentId);
	}

	CApiError err;
	Json::Value root;
	if (!m_pAccount->ApiCall(L"GET", csPath, NULL, root, &err)) {
		return FailFromApi(err, csErrOut, pnErrOut);
	}

	const Json::Value& nodes = root["nodes"];
	if (!nodes.isArray()) {
		return TRUE;
	}
	for (Json::ArrayIndex i = 0; i < nodes.size(); i++) {
		ArkCloudNode node;
		FillNode(nodes[i], node);
		if (node.csPath.IsEmpty()) {
			node.csPath = csParentPath + L"/" + node.csName;
		}
		if (node.csKind == L"folder") {
			if (!ListFolder(node.csId, node.csPath, arrOut, nDepth + 1, csErrOut, pnErrOut)) {
				return FALSE;
			}
		} else {
			arrOut.Add(node);
		}
	}
	return TRUE;
}

BOOL CGenericCloud::UploadInternal(LPCTSTR pszLocalFile, LPCTSTR pszTitle,
                                   LPCTSTR pszParentId, LPCTSTR pszOnConflict,
                                   ArkCloudNode& nodeOut, iAmdEdt_Progress* pProgress,
                                   CString& csErrOut, int* pnErrOut)
{
	CFile f;
	if (!f.Open(pszLocalFile, CFile::modeRead | CFile::shareDenyNone)) {
		if (pnErrOut) *pnErrOut = AmdApiErrLocal;
		return FALSE;
	}
	const __int64 nSize = (__int64)f.GetLength();
	f.Close();

	CString csTitle(pszTitle != NULL ? pszTitle : L"");
	if (csTitle.IsEmpty()) {
		csTitle = FileNameOf(pszLocalFile);
	}
	const CString csMime = CGenericHttp::MimeOfFile(pszLocalFile);

	Json::Value intent;
	if (pszParentId != NULL && *pszParentId != 0) {
		intent["parent_id"] = CGenericHttp::ToUtf8(CString(pszParentId)).GetString();
	} else {
		intent["parent_id"] = Json::Value::null;
	}
	intent["name"] = CGenericHttp::ToUtf8(csTitle).GetString();
	intent["size"] = (Json::Int64)nSize;
	intent["mime"] = CGenericHttp::ToUtf8(csMime).GetString();
	
	
	
	const CString csOnConflict = pszOnConflict != NULL ? pszOnConflict : L"reject";
	intent["on_conflict"] = CGenericHttp::ToUtf8(csOnConflict).GetString();

	CApiError err;
	Json::Value root;
	if (!m_pAccount->ApiCall(L"POST", L"/documents/upload-intent", &intent, root, &err)) {
		return FailFromApi(err, csErrOut, pnErrOut);
	}
	const CString csUploadUrl = JStr(root, "upload_url");
	const CString csObjectKey = JStr(root, "object_key");
	if (csUploadUrl.IsEmpty() || csObjectKey.IsEmpty()) {
		csErrOut = L"upload-intent returned no upload_url/object_key";
		if (pnErrOut) *pnErrOut = AmdApiErrServer;
		return FALSE;
	}

	if (!CGenericHttp::PutFile(csUploadUrl, pszLocalFile, pProgress, csErrOut, pnErrOut)) {
		return FALSE;
	}

	Json::Value confirm;
	confirm["object_key"] = CGenericHttp::ToUtf8(csObjectKey).GetString();
	confirm["size"] = (Json::Int64)nSize;
	confirm["mime"] = CGenericHttp::ToUtf8(csMime).GetString();
	Json::Value confirmed;
	if (!m_pAccount->ApiCall(L"POST", L"/documents/confirm", &confirm, confirmed, &err)) {
		return FailFromApi(err, csErrOut, pnErrOut);
	}

	if (confirmed["node"].isObject()) {
		FillNode(confirmed["node"], nodeOut);
	} else {
		nodeOut.Clear();
		nodeOut.csId = JStr(root, "node_id");
		nodeOut.csName = csTitle;
		nodeOut.csPath = csTitle;
		nodeOut.csKind = L"file";
		nodeOut.nSizeBytes = nSize;
		nodeOut.nVersion = JInt(root, "version", 1);
	}
	return TRUE;
}

BOOL CGenericCloud::Upload(LPCTSTR pszLocalFile, LPCTSTR pszTitle, LPCTSTR pszParentId,
                           ArkCloudNode& nodeOut, iAmdEdt_Progress* pProgress,
                           CString& csErrOut, int* pnErrOut)
{
	csErrOut.Empty();
	if (!IsConfigured()) {
		if (pnErrOut) *pnErrOut = AmdApiErrLocal;
		return FALSE;
	}
	return UploadInternal(pszLocalFile, pszTitle, pszParentId, L"reject",
	                      nodeOut, pProgress, csErrOut, pnErrOut);
}

BOOL CGenericCloud::GetNode(LPCTSTR pszNodeId, ArkCloudNode& nodeOut,
                            CString& csErrOut, int* pnErrOut)
{
	CString csPath = L"/documents/";
	csPath += pszNodeId;
	CApiError err;
	Json::Value root;
	if (!m_pAccount->ApiCall(L"GET", csPath, NULL, root, &err)) {
		return FailFromApi(err, csErrOut, pnErrOut);
	}
	FillNode(root["node"].isObject() ? root["node"] : root, nodeOut);
	return TRUE;
}

BOOL CGenericCloud::Update(LPCTSTR pszLocalFile, LPCTSTR pszNodeId,
                           ArkCloudNode& nodeOut, iAmdEdt_Progress* pProgress,
                           CString& csErrOut, int* pnErrOut)
{
	csErrOut.Empty();
	if (!IsConfigured()) {
		if (pnErrOut) *pnErrOut = AmdApiErrLocal;
		return FALSE;
	}

	ArkCloudNode existing;
	if (!GetNode(pszNodeId, existing, csErrOut, pnErrOut)) {
		return FALSE;
	}
	return UploadInternal(pszLocalFile, existing.csName, existing.csParentId, L"version",
	                      nodeOut, pProgress, csErrOut, pnErrOut);
}

BOOL CGenericCloud::Download(LPCTSTR pszNodeId, LPCTSTR pszDstFile,
                             iAmdEdt_Progress* pProgress,
                             CString& csErrOut, int* pnErrOut)
{
	csErrOut.Empty();
	if (!IsConfigured()) {
		if (pnErrOut) *pnErrOut = AmdApiErrLocal;
		return FALSE;
	}

	CString csPath = L"/documents/";
	csPath += pszNodeId;
	csPath += L"/versions";

	CApiError err;
	Json::Value root;
	if (!m_pAccount->ApiCall(L"GET", csPath, NULL, root, &err)) {
		return FailFromApi(err, csErrOut, pnErrOut);
	}

	const Json::Value& versions = root["versions"];
	CString csDownloadUrl;
	int nBest = 0;
	if (versions.isArray()) {
		for (Json::ArrayIndex i = 0; i < versions.size(); i++) {
			const Json::Value& v = versions[i];
			const CString csUrl = JStr(v, "download_url");
			const int nVersion = JInt(v, "version", 0);
			if (!csUrl.IsEmpty() && nVersion >= nBest) {
				nBest = nVersion;
				csDownloadUrl = csUrl;
			}
		}
	}
	if (csDownloadUrl.IsEmpty()) {
		csErrOut = L"no downloadable version";
		if (pnErrOut) *pnErrOut = AmdApiErrServer;
		return FALSE;
	}
	return CGenericHttp::GetToFile(csDownloadUrl, pszDstFile, pProgress, csErrOut, pnErrOut);
}

BOOL CGenericCloud::Delete(LPCTSTR pszNodeId, BOOL,
                           CString& csErrOut, int* pnErrOut)
{
	csErrOut.Empty();
	if (!IsConfigured()) {
		if (pnErrOut) *pnErrOut = AmdApiErrLocal;
		return FALSE;
	}
	CString csPath = L"/documents/";
	csPath += pszNodeId;
	CApiError err;
	Json::Value root;
	return m_pAccount->ApiCall(L"DELETE", csPath, NULL, root, &err)
		? TRUE
		: FailFromApi(err, csErrOut, pnErrOut);
}

BOOL CGenericCloud::GetQuota(ArkCloudQuota& quotaOut, CString& csErrOut, int* pnErrOut)
{
	csErrOut.Empty();
	quotaOut.Clear();
	if (!IsConfigured()) {
		if (pnErrOut) *pnErrOut = AmdApiErrLocal;
		return FALSE;
	}
	CApiError err;
	Json::Value root;
	if (!m_pAccount->ApiCall(L"GET", L"/documents/quota", NULL, root, &err)) {
		return FailFromApi(err, csErrOut, pnErrOut);
	}
	quotaOut.nUsedBytes = JInt64(root, "used_bytes", 0);
	quotaOut.nLimitBytes = JInt64(root, "limit_bytes", 0);
	quotaOut.nRemainingBytes = JInt64(root, "remaining_bytes", 0);
	return TRUE;
}

BOOL CGenericCloud::ListVersions(LPCTSTR pszNodeId,
                                 CArray<ArkCloudVersion, ArkCloudVersion&>& arrOut,
                                 CString& csErrOut, int* pnErrOut)
{
	arrOut.RemoveAll();
	csErrOut.Empty();
	if (!IsConfigured()) {
		if (pnErrOut) *pnErrOut = AmdApiErrLocal;
		return FALSE;
	}
	CString csPath = L"/documents/";
	csPath += pszNodeId;
	csPath += L"/versions";

	CApiError err;
	Json::Value root;
	if (!m_pAccount->ApiCall(L"GET", csPath, NULL, root, &err)) {
		return FailFromApi(err, csErrOut, pnErrOut);
	}
	const Json::Value& versions = root["versions"];
	if (versions.isArray()) {
		for (Json::ArrayIndex i = 0; i < versions.size(); i++) {
			const Json::Value& v = versions[i];
			ArkCloudVersion item;
			item.csNodeId = pszNodeId;
			item.nVersion = JInt(v, "version", 0);
			item.nSizeBytes = JInt64(v, "size_bytes", 0);
			item.csSha256 = JStr(v, "sha256");
			item.csCreatedAt = JStr(v, "created_at");
			item.csDownloadUrl = JStr(v, "download_url");
			arrOut.Add(item);
		}
	}
	return TRUE;
}
