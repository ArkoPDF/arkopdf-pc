#include "pch.h"
#include "GenericAi.h"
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

int JInt(const Json::Value& v, const char* pszKey, int nDefault)
{
	if (!v.isObject() || !v.isMember(pszKey) || v[pszKey].isNull()) {
		return nDefault;
	}
	return v[pszKey].asInt();
}

void FillReply(const Json::Value& m, AmdAiReply& out)
{
	out.Reset();
	if (!m.isObject()) {
		return;
	}
	out.csKind = JStr(m, "kind");
	out.csContent = JStr(m, "content");

	const Json::Value& payload = m["payload"];
	if (!payload.isObject()) {
		return;
	}
	const Json::Value& sources = payload["sources"];
	if (sources.isArray()) {
		for (Json::ArrayIndex i = 0; i < sources.size(); i++) {
			if (sources[i]["page"].isInt()) {
				out.arrSrcPages.Add(sources[i]["page"].asInt());
			}
		}
	}
	if (payload["byok"].isBool())         out.bByok = payload["byok"].asBool();
	if (payload["unverifiable"].isBool()) out.bUnverifiable = payload["unverifiable"].asBool();
	if (payload["excerpt"].isBool())      out.bExcerpt = payload["excerpt"].asBool();
	if (payload["trimmed"].isObject())    out.bTrimmed = TRUE;

	const Json::Value& points = payload["key_points"];
	if (points.isArray() && points.size() > 0) {
		CString csPoints;
		for (Json::ArrayIndex i = 0; i < points.size(); i++) {
			CString csLine;
			if (points[i].isString()) {
				csLine = CGenericHttp::FromUtf8(CStringA(points[i].asCString()));
			} else {
				csLine = JStr(points[i], "text");
			}
			if (!csLine.IsEmpty()) {
				csPoints += L"- ";
				csPoints += csLine;
				csPoints += L"\r\n";
			}
		}
		if (!csPoints.IsEmpty()) {
			if (!out.csContent.IsEmpty()) {
				out.csContent += L"\r\n\r\n";
			}
			out.csContent += csPoints;
		}
	}

	const Json::Value& tree = payload["tree"];
	if (tree.isObject()) {
		out.csRoot = JStr(tree, "root");
		const Json::Value& nodes = tree["nodes"];
		if (nodes.isArray()) {
			for (Json::ArrayIndex i = 0; i < nodes.size(); i++) {
				AmdAiMindNode node;
				node.csId = JStr(nodes[i], "id");
				node.csLabel = JStr(nodes[i], "label");
				node.csParent = JStr(nodes[i], "parent");
				out.arrNodes.Add(node);
			}
		}
	}
}

void FillMsg(const Json::Value& m, AmdAiMsg& out)
{
	out.Clear();
	out.csRole = JStr(m, "role");
	out.csKind = JStr(m, "kind");
	out.csContent = JStr(m, "content");
	const Json::Value& sources = m["payload"]["sources"];
	if (sources.isArray()) {
		for (Json::ArrayIndex i = 0; i < sources.size(); i++) {
			if (sources[i]["page"].isInt()) {
				out.arrPages.push_back(sources[i]["page"].asInt());
			}
		}
	}
}

void FillSession(const Json::Value& s, AmdAiSession& out)
{
	out.Clear();
	out.csId = JStr(s, "id");
	out.csName = JStr(s, "name");
	const Json::Value& doc = s["doc"];
	if (doc.isObject()) {
		out.csDocName = JStr(doc, "name");
		out.nDocSize = (__int64)doc["size_bytes"].asInt64();
	} else {
		out.csDocName = JStr(s, "doc_name");
		if (out.csDocName.IsEmpty()) out.csDocName = JStr(s, "docName");
		out.nDocSize = (__int64)s["doc_size"].asInt64();
	}
	out.csCreatedAt = JStr(s, "created_at");
	if (out.csCreatedAt.IsEmpty()) out.csCreatedAt = JStr(s, "createdAt");
	out.csUpdatedAt = JStr(s, "updated_at");
	if (out.csUpdatedAt.IsEmpty()) out.csUpdatedAt = JStr(s, "updatedAt");
}

} 

CGenericAi::CGenericAi(CGenericAccount* pAccount)
	: m_pAccount(pAccount)
{
}

BOOL CGenericAi::FailFromApi(const CApiError& err, CString& csErrOut, int* pnErrOut)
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
	} else if (err.nHttpStatus == 503) {
		code = AmdApiErrServiceDown;
	}
	if (pnErrOut) *pnErrOut = code;
	return FALSE;
}

BOOL CGenericAi::IsConfigured() const
{
	return m_pAccount != NULL && m_pAccount->IsConfigured();
}

BOOL CGenericAi::Chat(LPCTSTR pszMessage,
                      const CArray<AmdAiTurn, AmdAiTurn&>* pArrHistory,
                      AmdAiReply& replyOut, CString& csErrOut, int* pnErrOut,
                      LPCTSTR pszTargetLang)
{
	replyOut.Reset();
	csErrOut.Empty();
	if (!IsConfigured()) {
		if (pnErrOut) *pnErrOut = AmdApiErrLocal;
		return FALSE;
	}

	Json::Value body;
	body["message"] = CGenericHttp::ToUtf8(CString(pszMessage)).GetString();
	if (pszTargetLang != NULL && *pszTargetLang != 0) {
		body["target_lang"] = CGenericHttp::ToUtf8(CString(pszTargetLang)).GetString();
	}
	if (pArrHistory != NULL) {
		Json::Value history(Json::arrayValue);
		for (int i = 0; i < pArrHistory->GetSize(); i++) {
			const AmdAiTurn& turn = (*pArrHistory)[i];
			Json::Value item;
			item["role"] = CGenericHttp::ToUtf8(turn.csRole).GetString();
			item["content"] = CGenericHttp::ToUtf8(turn.csContent).GetString();
			history.append(item);
		}
		body["history"] = history;
	}

	CApiError err;
	Json::Value root;
	if (!m_pAccount->ApiCall(L"POST", L"/ai/chat", &body, root, &err)) {
		return FailFromApi(err, csErrOut, pnErrOut);
	}
	replyOut.csKind = L"chat";
	replyOut.csContent = JStr(root, "reply");
	replyOut.bByok = root["byok"].isBool() && root["byok"].asBool();
	return TRUE;
}

BOOL CGenericAi::ChatStream(LPCTSTR pszMessage,
                            const CArray<AmdAiTurn, AmdAiTurn&>* pArrHistory,
                            iAmdAiStream* pSink,
                            CString& csReplyOut, CString& csErrOut, int* pnErrOut,
                            LPCTSTR pszTargetLang)
{
	csReplyOut.Empty();
	if (pSink != NULL && pSink->IsCancelled()) {
		if (pnErrOut) *pnErrOut = AmdApiErrInterrupted;
		return FALSE;
	}
	AmdAiReply reply;
	if (!Chat(pszMessage, pArrHistory, reply, csErrOut, pnErrOut, pszTargetLang)) {
		return FALSE;
	}
	csReplyOut = reply.csContent;
	if (pSink != NULL && !reply.csContent.IsEmpty()) {
		pSink->OnDelta(reply.csContent);
	}
	return TRUE;
}

BOOL CGenericAi::ListSessions(CArray<AmdAiSession, AmdAiSession&>& arrOut,
                              CString& csErrOut, int* pnErrOut)
{
	arrOut.RemoveAll();
	csErrOut.Empty();
	if (!IsConfigured()) {
		if (pnErrOut) *pnErrOut = AmdApiErrLocal;
		return FALSE;
	}
	CApiError err;
	Json::Value root;
	if (!m_pAccount->ApiCall(L"GET", L"/workspace/sessions", NULL, root, &err)) {
		return FailFromApi(err, csErrOut, pnErrOut);
	}
	const Json::Value& sessions = root["sessions"];
	if (sessions.isArray()) {
		for (Json::ArrayIndex i = 0; i < sessions.size(); i++) {
			AmdAiSession session;
			FillSession(sessions[i], session);
			if (!session.csId.IsEmpty()) {
				arrOut.Add(session);
			}
		}
	}
	return TRUE;
}

BOOL CGenericAi::GetSession(LPCTSTR pszSessionId,
                            CArray<AmdAiMsg, AmdAiMsg&>& arrMsgsOut,
                            CString& csErrOut, int* pnErrOut)
{
	arrMsgsOut.RemoveAll();
	csErrOut.Empty();
	if (!IsConfigured()) {
		if (pnErrOut) *pnErrOut = AmdApiErrLocal;
		return FALSE;
	}
	CString csPath = L"/workspace/sessions/";
	csPath += pszSessionId;
	CApiError err;
	Json::Value root;
	if (!m_pAccount->ApiCall(L"GET", csPath, NULL, root, &err)) {
		return FailFromApi(err, csErrOut, pnErrOut);
	}
	const Json::Value& messages = root["messages"];
	if (messages.isArray()) {
		for (Json::ArrayIndex i = 0; i < messages.size(); i++) {
			AmdAiMsg msg;
			FillMsg(messages[i], msg);
			arrMsgsOut.Add(msg);
		}
	}
	return TRUE;
}

BOOL CGenericAi::RemoveSession(LPCTSTR pszSessionId,
                               CString& csErrOut, int* pnErrOut)
{
	csErrOut.Empty();
	if (!IsConfigured()) {
		if (pnErrOut) *pnErrOut = AmdApiErrLocal;
		return FALSE;
	}
	CString csPath = L"/workspace/sessions/";
	csPath += pszSessionId;
	CApiError err;
	Json::Value root;
	return m_pAccount->ApiCall(L"DELETE", csPath, NULL, root, &err)
		? TRUE
		: FailFromApi(err, csErrOut, pnErrOut);
}

BOOL CGenericAi::CreateSession(LPCTSTR pszPdfFile, LPCTSTR pszName,
                               CString& csSessionIdOut, int* pnPagesOut,
                               CString& csErrOut, int* pnErrOut,
                               iAmdEdt_Progress*)
{
	csSessionIdOut.Empty();
	csErrOut.Empty();
	if (pnPagesOut != NULL) *pnPagesOut = 0;
	if (!IsConfigured()) {
		if (pnErrOut) *pnErrOut = AmdApiErrLocal;
		return FALSE;
	}

	CStringArray names, values;
	if (pszName != NULL && *pszName != 0) {
		names.Add(L"name");
		values.Add(pszName);
	}

	GenericHttpResponse resp;
	const CString csUrl = m_pAccount->MakeClientApiUrl(L"/workspace/sessions");
	if (!CGenericHttp::PostMultipart(csUrl, m_pAccount->GetToken(), names, values,
	                                 L"file", pszPdfFile, resp, csErrOut, pnErrOut)) {
		return FALSE;
	}
	if (resp.status != 200 && resp.status != 201) {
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
	csSessionIdOut = JStr(root["session"], "id");
	if (csSessionIdOut.IsEmpty()) {
		csSessionIdOut = JStr(root, "session_id");
	}
	if (pnPagesOut != NULL) {
		*pnPagesOut = root["pages"].isInt() ? root["pages"].asInt() : 0;
	}
	if (csSessionIdOut.IsEmpty()) {
		csErrOut = L"server returned no session id";
		if (pnErrOut) *pnErrOut = AmdApiErrServer;
		return FALSE;
	}
	return TRUE;
}

BOOL CGenericAi::PostMessage(LPCTSTR pszSessionId, LPCTSTR pszKind, LPCTSTR pszContent,
                             LPCTSTR pszTargetLang,
                             AmdAiReply& replyOut, CString& csErrOut, int* pnErrOut)
{
	replyOut.Reset();
	csErrOut.Empty();
	if (!IsConfigured()) {
		if (pnErrOut) *pnErrOut = AmdApiErrLocal;
		return FALSE;
	}

	Json::Value body;
	body["kind"] = CGenericHttp::ToUtf8(CString(pszKind)).GetString();
	body["content"] = CGenericHttp::ToUtf8(CString(pszContent)).GetString();
	if (pszTargetLang != NULL && *pszTargetLang != 0) {
		body["target_lang"] = CGenericHttp::ToUtf8(CString(pszTargetLang)).GetString();
	}

	CString csPath = L"/workspace/sessions/";
	csPath += pszSessionId;
	csPath += L"/messages";

	CApiError err;
	Json::Value root;
	if (!m_pAccount->ApiCall(L"POST", csPath, &body, root, &err)) {
		return FailFromApi(err, csErrOut, pnErrOut);
	}
	FillReply(root["assistant"].isObject() ? root["assistant"] : root, replyOut);
	return TRUE;
}

BOOL CGenericAi::PostMessageStream(LPCTSTR pszSessionId, LPCTSTR pszKind,
                                   LPCTSTR pszContent, iAmdAiStream* pSink,
                                   AmdAiReply& replyOut, CString& csErrOut,
                                   int* pnErrOut, LPCTSTR pszTargetLang)
{
	if (pSink != NULL && pSink->IsCancelled()) {
		if (pnErrOut) *pnErrOut = AmdApiErrInterrupted;
		return FALSE;
	}
	if (!PostMessage(pszSessionId, pszKind, pszContent, pszTargetLang,
	                 replyOut, csErrOut, pnErrOut)) {
		return FALSE;
	}
	if (pSink != NULL && !replyOut.csContent.IsEmpty()) {
		pSink->OnDelta(replyOut.csContent);
	}
	return TRUE;
}

BOOL CGenericAi::TranslateFile(LPCTSTR, LPCTSTR, LPCTSTR, CString&,
                               CString& csErrOut, int* pnErrOut, iAmdEdt_Progress*)
{
	csErrOut = L"full-document translation is not implemented by the generic provider";
	if (pnErrOut) *pnErrOut = AmdApiErrUnsupported;
	return FALSE;
}

BOOL CGenericAi::QueryTranslateJob(LPCTSTR, AmdTranslateState&,
                                   CString& csErrOut, int* pnErrOut)
{
	csErrOut = L"full-document translation is not implemented by the generic provider";
	if (pnErrOut) *pnErrOut = AmdApiErrUnsupported;
	return FALSE;
}

BOOL CGenericAi::DownloadTranslateResult(LPCTSTR, LPCTSTR, LPCTSTR,
                                         iAmdEdt_Progress*, CString* pcsErrOut,
                                         int* pnErrOut)
{
	if (pcsErrOut) *pcsErrOut = L"full-document translation is not implemented";
	if (pnErrOut) *pnErrOut = AmdApiErrUnsupported;
	return FALSE;
}

BOOL CGenericAi::TranslateText(LPCTSTR pszText, LPCTSTR pszTargetLang, LPCTSTR pszMode,
                               CString& csTranslatedOut, CString& csErrOut,
                               int* pnErrOut)
{
	csTranslatedOut.Empty();
	csErrOut.Empty();
	if (!IsConfigured()) {
		if (pnErrOut) *pnErrOut = AmdApiErrLocal;
		return FALSE;
	}

	Json::Value body;
	body["text"] = CGenericHttp::ToUtf8(CString(pszText)).GetString();
	body["target_lang"] = CGenericHttp::ToUtf8(CString(pszTargetLang)).GetString();
	body["mode"] = CGenericHttp::ToUtf8(CString(pszMode)).GetString();

	CApiError err;
	Json::Value root;
	if (!m_pAccount->ApiCall(L"POST", L"/translate", &body, root, &err)) {
		return FailFromApi(err, csErrOut, pnErrOut);
	}
	csTranslatedOut = JStr(root, "translated");
	return !csTranslatedOut.IsEmpty();
}

BOOL CGenericAi::Commands(LPCTSTR pszText, int nPageCount,
                          AmdAiIntent& intentOut, CString& csErrOut,
                          int* pnErrOut, CStringA* paRawOut)
{
	intentOut.Reset();
	csErrOut.Empty();
	if (paRawOut != NULL) paRawOut->Empty();
	if (!IsConfigured()) {
		if (pnErrOut) *pnErrOut = AmdApiErrLocal;
		return FALSE;
	}

	Json::Value body;
	body["text"] = CGenericHttp::ToUtf8(CString(pszText)).GetString();
	body["pageCount"] = nPageCount;
	Json::FastWriter writer;
	const CStringA aBody = writer.write(body).c_str();

	CApiError err;
	CStringA aResponse;
	int nStatus = 0;
	const CString csUrl = m_pAccount->MakeClientApiUrl(L"/ai/commands");
	GenericHttpResponse resp;
	CString csErr;
	int nErr = AmdApiOk;
	if (!CGenericHttp::Request(L"POST", csUrl, m_pAccount->GetToken(), &aBody,
	                           L"application/json; charset=utf-8", 120000,
	                           resp, csErr, &nErr)) {
		csErrOut = csErr;
		if (pnErrOut) *pnErrOut = AmdApiErrNetwork;
		return FALSE;
	}
	if (resp.status < 200 || resp.status >= 300) {
		CGenericHttp::MapStatus(resp.status, resp.body, csErrOut, pnErrOut);
		return FALSE;
	}
	if (paRawOut != NULL) {
		*paRawOut = resp.body;
	}

	Json::Reader rd;
	Json::Value root;
	if (!rd.parse((LPCSTR)resp.body, root)) {
		csErrOut = L"invalid server response";
		if (pnErrOut) *pnErrOut = AmdApiErrServer;
		return FALSE;
	}
	const Json::Value& intent = root["intent"];
	intentOut.csRaw = JStr(intent, "raw");
	intentOut.csSummary = JStr(intent, "summary");
	const Json::Value& steps = intent["steps"];
	if (steps.isArray()) {
		for (Json::ArrayIndex i = 0; i < steps.size(); i++) {
			const Json::Value& s = steps[i];
			AmdAiStep step;
			step.csOperation = JStr(s, "operation");
			step.csDispatch = JStr(s, "dispatch");
			const Json::Value& scope = s["scope"];
			if (scope.isObject()) {
				step.nStartPage = JInt(scope, "start_page", -1);
				step.nEndPage = JInt(scope, "end_page", -1);
				step.csOddEven = JStr(scope, "odd_even");
			}
			if (s["params"].isObject()) {
				step.jsParams = s["params"];
			}
			intentOut.arrSteps.Add(step);
		}
	}
	return TRUE;
}

BOOL CGenericAi::AgentPlan(LPCTSTR pszText, LPCTSTR pszContextJson,
                           CStringA& aResponseOut, CString& csErrOut, int* pnErrOut)
{
	aResponseOut.Empty();
	csErrOut.Empty();
	if (!IsConfigured()) {
		if (pnErrOut) *pnErrOut = AmdApiErrLocal;
		return FALSE;
	}

	Json::Value body(Json::objectValue);
	body["turn"] = "plan";
	body["text"] = CGenericHttp::ToUtf8(CString(pszText)).GetString();
	if (pszContextJson != NULL && *pszContextJson != _T('\0')) {
		Json::Reader rd;
		Json::Value ctx;
		CStringA aCtx = CGenericHttp::ToUtf8(CString(pszContextJson));
		if (rd.parse((LPCSTR)aCtx, ctx) && ctx.isObject())
			body["context"] = ctx;
	}

	Json::FastWriter writer;
	const CStringA aBody = writer.write(body).c_str();
	const CString csUrl = m_pAccount->MakeClientApiUrl(L"/ai/agent");

	GenericHttpResponse resp;
	CString csErr;
	int nErr = AmdApiOk;
	if (!CGenericHttp::Request(L"POST", csUrl, m_pAccount->GetToken(), &aBody,
	                           L"application/json; charset=utf-8", 120000,
	                           resp, csErr, &nErr)) {
		csErrOut = csErr;
		if (pnErrOut) *pnErrOut = AmdApiErrNetwork;
		return FALSE;
	}
	if (resp.status < 200 || resp.status >= 300) {
		CGenericHttp::MapStatus(resp.status, resp.body, csErrOut, pnErrOut);
		return FALSE;
	}

	aResponseOut = resp.body;
	return TRUE;
}

BOOL CGenericAi::ExtractFields(LPCTSTR pszRequestJson,
                               CStringA& aResponseOut, CString& csErrOut, int* pnErrOut)
{
	aResponseOut.Empty();
	csErrOut.Empty();
	if (!IsConfigured()) {
		if (pnErrOut) *pnErrOut = AmdApiErrLocal;
		return FALSE;
	}

	Json::Value body;
	Json::Reader rd;
	CStringA aReq = CGenericHttp::ToUtf8(CString(pszRequestJson != NULL ? pszRequestJson : _T("")));
	if (!rd.parse((LPCSTR)aReq, body) || !body.isObject()) {
		csErrOut = L"字段抽取请求不是有效 JSON。";
		if (pnErrOut) *pnErrOut = AmdApiErrLocal;
		return FALSE;
	}

	Json::FastWriter writer;
	const CStringA aBody = writer.write(body).c_str();
	const CString csUrl = m_pAccount->MakeClientApiUrl(L"/ai/extract");

	GenericHttpResponse resp;
	CString csErr;
	int nErr = AmdApiOk;
	if (!CGenericHttp::Request(L"POST", csUrl, m_pAccount->GetToken(), &aBody,
	                           L"application/json; charset=utf-8", 120000,
	                           resp, csErr, &nErr)) {
		csErrOut = csErr;
		if (pnErrOut) *pnErrOut = AmdApiErrNetwork;
		return FALSE;
	}
	if (resp.status < 200 || resp.status >= 300) {
		CGenericHttp::MapStatus(resp.status, resp.body, csErrOut, pnErrOut);
		return FALSE;
	}

	aResponseOut = resp.body;
	return TRUE;
}
