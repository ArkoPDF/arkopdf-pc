#include "pch.h"
#include "GenericAccount.h"
#include "GenericConfig.h"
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

BOOL JBool(const Json::Value& v, const char* pszKey, BOOL bDefault)
{
	if (!v.isObject() || !v.isMember(pszKey) || v[pszKey].isNull()) {
		return bDefault;
	}
	return v[pszKey].asBool() ? TRUE : FALSE;
}

void FillAi(const Json::Value& ai, CMembershipAi& out)
{
	out.Clear();
	out.nCopilotSpendable = JInt(ai, "copilot_spendable", 0);
	out.nWalletCredits = JInt(ai, "wallet_credits", 0);
	out.bHasMonthlyGrant = ai.isObject() && ai.isMember("monthly_grant_left") && !ai["monthly_grant_left"].isNull();
	out.nMonthlyGrantLeft = JInt(ai, "monthly_grant_left", 0);
	out.strMonthlyResetsAt = JStr(ai, "monthly_resets_at");
	out.bHasGrantOnce = ai.isObject() && ai.isMember("grant_once_left") && !ai["grant_once_left"].isNull();
	out.nGrantOnceLeft = JInt(ai, "grant_once_left", 0);
	out.nFreeTasteLeft = JInt(ai, "free_taste_left", 0);
	out.nVipTrialLeft = JInt(ai, "vip_trial_left", 0);
	out.nTranslationPagesLeft = JInt(ai, "translation_pages_left", 0);
}

void FillMembership(const Json::Value& m, CMembershipInfo& out)
{
	out.Clear();
	if (!m.isObject()) {
		return;
	}
	out.strPlan = JStr(m, "plan");
	out.strPlanLabel = JStr(m, "plan_label");
	out.bIsPaid = JBool(m, "is_paid", FALSE);
	out.bLocalToolsUnlocked = JBool(m, "local_tools_unlocked", FALSE);
	out.strStartedAt = JStr(m, "started_at");
	out.strExpiresAt = JStr(m, "expires_at");
	out.bAutoRenews = JBool(m, "auto_renews", FALSE);
	out.strProvider = JStr(m, "provider");
	if (m.isMember("ai") && m["ai"].isObject()) {
		FillAi(m["ai"], out.ai);
	}
}

void FillAccount(const Json::Value& u, CAccountInfo& out)
{
	out.Clear();
	if (!u.isObject()) {
		return;
	}
	out.strUserId = JStr(u, "user_id");
	out.strEmail = JStr(u, "email");
	out.strNickname = JStr(u, "nickname");
	out.strTier = JStr(u, "tier");
	out.strVipTrialEndsAt = JStr(u, "vip_trial_ends_at");
	out.strCreatedAt = JStr(u, "created_at");
}

void FillErr(CApiError* pErr, int nStatus, const CString& csCode, const CString& csDetail)
{
	if (pErr == NULL) {
		return;
	}
	pErr->nHttpStatus = nStatus;
	pErr->strCode = csCode;
	pErr->strDetail = csDetail;
}

CString JsonString(const Json::Value& value)
{
	Json::FastWriter writer;
	return CGenericHttp::FromUtf8(CStringA(writer.write(value).c_str()));
}

} 

CGenericAccount::CGenericAccount()
	: m_bHasMembership(FALSE)
{
}

BOOL CGenericAccount::Call(LPCTSTR pszVerb, LPCTSTR pszPath, const Json::Value* pBody,
                           Json::Value& root, CApiError* pErr, BOOL bAuth)
{
	CStringA aBody;
	if (pBody != NULL) {
		Json::FastWriter writer;
		aBody = writer.write(*pBody).c_str();
	}

	CString csErr;
	int nErr = AmdApiOk;
	GenericHttpResponse resp;
	const CString csUrl = CGenericConfig::ApiUrl(pszPath);
	if (csUrl.IsEmpty()) {
		FillErr(pErr, 0, L"not_configured", CString());
		return FALSE;
	}
	if (!CGenericHttp::Request(pszVerb, csUrl, bAuth ? m_csToken : CString(),
	                           pBody != NULL ? &aBody : NULL,
	                           L"application/json; charset=utf-8",
	                           120000, resp, csErr, &nErr)) {
		FillErr(pErr, 0, L"network_error", csErr);
		return FALSE;
	}
	{
		CString s; s.Format(L"call %s %s -> %lu", pszVerb, pszPath, (unsigned long)resp.status);
	}

	Json::Reader rd;
	if (!resp.body.IsEmpty()) {
		rd.parse((LPCSTR)resp.body, root);
	}
	if (resp.status < 200 || resp.status >= 300) {
		CString csCode, csMsg;
		if (root.isObject() && !root["error"].isNull()) {
			csCode = CGenericHttp::FromUtf8(CStringA(root["error"].asCString()));
		}
		if (root.isObject() && !root["message"].isNull()) {
			csMsg = CGenericHttp::FromUtf8(CStringA(root["message"].asCString()));
		}
		if (csMsg.IsEmpty()) {
			csMsg = csErr;
		}
		FillErr(pErr, (int)resp.status, csCode, csMsg);
		return FALSE;
	}
	return TRUE;
}

BOOL CGenericAccount::CallRaw(LPCTSTR pszVerb, LPCTSTR pszPath, const Json::Value* pBody,
                              CStringA& aBody, int* pnStatus, CApiError* pErr, BOOL bAuth)
{
	aBody.Empty();
	if (pnStatus != NULL) {
		*pnStatus = 0;
	}

	CStringA aRequest;
	if (pBody != NULL) {
		Json::FastWriter writer;
		aRequest = writer.write(*pBody).c_str();
	}

	CString csErr;
	int nErr = AmdApiOk;
	GenericHttpResponse resp;
	const CString csUrl = CGenericConfig::ApiUrl(pszPath);
	if (csUrl.IsEmpty()) {
		FillErr(pErr, 0, L"not_configured", CString());
		return FALSE;
	}
	if (!CGenericHttp::Request(pszVerb, csUrl, bAuth ? m_csToken : CString(),
	                           pBody != NULL ? &aRequest : NULL,
	                           L"application/json; charset=utf-8",
	                           120000, resp, csErr, &nErr)) {
		FillErr(pErr, 0, L"network_error", csErr);
		return FALSE;
	}
	if (pnStatus != NULL) {
		*pnStatus = (int)resp.status;
	}
	aBody = resp.body;
	if (resp.status < 200 || resp.status >= 300) {
		CString csMsg = csErr;
		if (csMsg.IsEmpty()) {
			csMsg.Format(L"HTTP %lu", (unsigned long)resp.status);
		}
		FillErr(pErr, (int)resp.status, L"server_error", csMsg);
		return FALSE;
	}
	return TRUE;
}

BOOL CGenericAccount::ApplySession(const Json::Value& root)
{
	if (!root.isObject()) {
		return FALSE;
	}
	if (!root["token"].isNull()) {
		m_csToken = CGenericHttp::FromUtf8(CStringA(root["token"].asCString()));
	}
	if (root["user"].isObject()) {
		const Json::Value& u = root["user"];
		m_csUserId = JStr(u, "user_id");
		m_csEmail = JStr(u, "email");
		m_csDisplayName = JStr(u, "displayName");
		if (m_csDisplayName.IsEmpty()) {
			m_csDisplayName = JStr(u, "nickname");
		}
	}
	if (root["membership"].isObject()) {
		FillMembership(root["membership"], m_membership);
		m_bHasMembership = !m_membership.strPlan.IsEmpty();
	}
	return !m_csToken.IsEmpty();
}

void CGenericAccount::ClearSession()
{
	m_csToken.Empty();
	m_csUserId.Empty();
	m_csEmail.Empty();
	m_csDisplayName.Empty();
	m_membership.Clear();
	m_bHasMembership = FALSE;
}

BOOL CGenericAccount::IsConfigured() const
{
	return !CGenericConfig::Endpoint().IsEmpty();
}

BOOL CGenericAccount::IsSignedIn() const
{
	return !m_csToken.IsEmpty();
}

const CString& CGenericAccount::GetToken() const
{
	return m_csToken;
}

const CString& CGenericAccount::GetDisplayName() const
{
	return m_csDisplayName;
}

CString CGenericAccount::GetAccountEmail() const
{
	return m_csEmail;
}

CString CGenericAccount::GetSiteBaseUrl() const
{
	return CGenericConfig::Endpoint();
}

CString CGenericAccount::MakeClientApiUrl(LPCTSTR pszPath) const
{
	return CGenericConfig::ApiUrl(pszPath);
}

CString CGenericAccount::MakeClientApiPath(LPCTSTR pszPath) const
{
	CString csPath(pszPath != NULL ? pszPath : L"");
	if (!csPath.IsEmpty() && csPath.Left(1) != L"/") {
		csPath = L"/" + csPath;
	}
	return CString(L"/api/v1") + csPath;
}

CString CGenericAccount::BuildPurchaseUrl(LPCTSTR, LPCTSTR pszEmail) const
{
	CString cs = CGenericConfig::Endpoint();
	if (cs.IsEmpty()) {
		return CString();
	}
	cs += L"/pricing";
	if (pszEmail != NULL && *pszEmail != 0) {
		cs += L"?email=";
		cs += CGenericHttp::UrlEncode(pszEmail);
	}
	return cs;
}

BOOL CGenericAccount::RestoreSession(CApiError* pErr)
{
	if (m_csToken.IsEmpty()) {
		m_csToken = CGenericConfig::Token();
	}
	if (m_csToken.IsEmpty()) {
		FillErr(pErr, 401, L"no_stored_session", CString());
		return FALSE;
	}
	return Refresh(pErr);
}

BOOL CGenericAccount::Refresh(CApiError* pErr)
{
	Json::Value root;
	if (!Call(L"POST", L"/auth/refresh", NULL, root, pErr, TRUE)) {
		if (pErr != NULL && pErr->IsUnauthorized()) {
			ClearSession();
		}
		return FALSE;
	}
	if (!ApplySession(root)) {
		FillErr(pErr, 200, L"bad_response", CString());
		return FALSE;
	}
	return TRUE;
}

BOOL CGenericAccount::Logout(CApiError* pErr)
{
	Json::Value root;
	const BOOL bOk = Call(L"DELETE", L"/auth/refresh", NULL, root, pErr, TRUE);
	ClearSession();
	return bOk;
}

BOOL CGenericAccount::RequestCode(LPCTSTR pszEmail, CApiError* pErr)
{
	Json::Value body;
	body["email"] = CGenericHttp::ToUtf8(CString(pszEmail)).GetString();
	Json::Value root;
	return Call(L"POST", L"/auth/request-code", &body, root, pErr, FALSE);
}

BOOL CGenericAccount::VerifyCode(LPCTSTR pszEmail, LPCTSTR pszCode,
                                 BOOL* pbCreatedAccount, CApiError* pErr)
{
	Json::Value body;
	body["email"] = CGenericHttp::ToUtf8(CString(pszEmail)).GetString();
	body["code"] = CGenericHttp::ToUtf8(CString(pszCode)).GetString();
	Json::Value root;
	if (!Call(L"POST", L"/auth/verify-code", &body, root, pErr, FALSE)) {
		return FALSE;
	}
	if (pbCreatedAccount != NULL) {
		*pbCreatedAccount = JBool(root, "created", FALSE) || JBool(root, "created_account", FALSE);
	}
	return ApplySession(root);
}

BOOL CGenericAccount::Login(LPCTSTR pszEmail, LPCTSTR pszPassword, CApiError* pErr)
{
	Json::Value body;
	body["email"] = CGenericHttp::ToUtf8(CString(pszEmail)).GetString();
	body["password"] = CGenericHttp::ToUtf8(CString(pszPassword)).GetString();
	Json::Value root;
	if (!Call(L"POST", L"/auth/login", &body, root, pErr, FALSE)) {
		return FALSE;
	}
	return ApplySession(root);
}

BOOL CGenericAccount::Register(LPCTSTR pszEmail, LPCTSTR pszPassword, CApiError* pErr)
{
	Json::Value body;
	body["email"] = CGenericHttp::ToUtf8(CString(pszEmail)).GetString();
	body["password"] = CGenericHttp::ToUtf8(CString(pszPassword)).GetString();
	Json::Value root;
	if (!Call(L"POST", L"/auth/register", &body, root, pErr, FALSE)) {
		return FALSE;
	}
	return ApplySession(root);
}

BOOL CGenericAccount::CreateWechatTicket(CWechatQrInfo&, CApiError* pErr)
{
	FillErr(pErr, 0, L"unsupported", CString());
	return FALSE;
}

BOOL CGenericAccount::PollWechatTicket(LPCTSTR, LPCTSTR, CWechatPollInfo&, CApiError* pErr)
{
	FillErr(pErr, 0, L"unsupported", CString());
	return FALSE;
}

BOOL CGenericAccount::GetMe(CAccountInfo& out, BOOL* pbHasPassword, CApiError* pErr)
{
	Json::Value root;
	if (!Call(L"GET", L"/auth/me", NULL, root, pErr, TRUE)) {
		return FALSE;
	}
	FillAccount(root.isMember("user") ? root["user"] : root, out);
	if (pbHasPassword != NULL) {
		*pbHasPassword = JBool(root, "has_password", FALSE);
	}
	return TRUE;
}

BOOL CGenericAccount::UpdateNickname(LPCTSTR pszNickname, CApiError* pErr)
{
	Json::Value body;
	body["nickname"] = CGenericHttp::ToUtf8(CString(pszNickname)).GetString();
	Json::Value root;
	return Call(L"PATCH", L"/auth/me", &body, root, pErr, TRUE);
}

BOOL CGenericAccount::SetPassword(LPCTSTR pszNewPassword, LPCTSTR pszCurrentPassword,
                                  CApiError* pErr)
{
	Json::Value body;
	body["new_password"] = CGenericHttp::ToUtf8(CString(pszNewPassword)).GetString();
	if (pszCurrentPassword != NULL && *pszCurrentPassword != 0) {
		body["current_password"] = CGenericHttp::ToUtf8(CString(pszCurrentPassword)).GetString();
	}
	Json::Value root;
	return Call(L"POST", L"/auth/password", &body, root, pErr, TRUE);
}

BOOL CGenericAccount::GetMembership(CMembershipInfo& out, CApiError* pErr)
{
	Json::Value root;
	if (!Call(L"GET", L"/membership", NULL, root, pErr, TRUE)) {
		return FALSE;
	}
	FillMembership(root, out);
	if (out.strPlan.IsEmpty()) {
		FillErr(pErr, 200, L"bad_response", CString());
		return FALSE;
	}
	m_membership = out;
	m_bHasMembership = TRUE;
	return TRUE;
}

const CMembershipInfo& CGenericAccount::GetCachedMembership() const
{
	return m_membership;
}

BOOL CGenericAccount::GetAiBalance(CMembershipAi& out, CApiError* pErr)
{
	Json::Value root;
	if (!Call(L"GET", L"/copilot/balance", NULL, root, pErr, TRUE)) {
		return FALSE;
	}
	FillAi(root.isMember("ai") ? root["ai"] : root, out);
	return TRUE;
}

BOOL CGenericAccount::ConsumeCopilot(int nAmount, CApiError* pErr)
{
	Json::Value body;
	body["amount"] = nAmount;
	Json::Value root;
	if (!Call(L"POST", L"/copilot/consume", &body, root, pErr, TRUE)) {
		return FALSE;
	}
	CMembershipInfo info;
	if (GetMembership(info, NULL)) {
		m_membership = info;
		m_bHasMembership = TRUE;
	}
	return TRUE;
}

BOOL CGenericAccount::ConsumeTranslationPages(int nPages, CApiError* pErr)
{
	Json::Value body;
	body["pages"] = nPages;
	Json::Value root;
	return Call(L"POST", L"/copilot/consume", &body, root, pErr, TRUE);
}

BOOL CGenericAccount::GetHandoffTicket(LPCTSTR pszNext, CStringA& aBody, CApiError* pErr)
{
	CString csPath = L"/auth/handoff?next=";
	csPath += CGenericHttp::UrlEncode(pszNext != NULL ? pszNext : L"/");
	int nStatus = 0;
	return CallRaw(L"POST", csPath, NULL, aBody, &nStatus, pErr, TRUE);
}

BOOL CGenericAccount::GetUiConfigBody(CStringA& aBody, CApiError* pErr)
{
	int nStatus = 0;
	return CallRaw(L"GET", L"/client/ui-config", NULL, aBody, &nStatus, pErr, TRUE);
}

BOOL CGenericAccount::GetMyPluginsBody(CStringA& aBody, CApiError* pErr)
{
	int nStatus = 0;
	return CallRaw(L"GET", L"/client/plugins/mine", NULL, aBody, &nStatus, pErr, TRUE);
}

BOOL CGenericAccount::GetPluginCatalogBody(CStringA& aBody, CApiError* pErr)
{
	int nStatus = 0;
	
	return CallRaw(L"GET", L"/client/plugins", NULL, aBody, &nStatus, pErr, FALSE);
}

BOOL CGenericAccount::GetPrivatePluginsBody(CStringA& aBody, CApiError* pErr)
{
	int nStatus = 0;
	return CallRaw(L"GET", L"/client/plugins/private", NULL, aBody, &nStatus, pErr, TRUE);
}

BOOL CGenericAccount::GetTenantPluginsBody(CStringA& aBody, CApiError* pErr)
{
	int nStatus = 0;
	return CallRaw(L"GET", L"/client/plugins/tenant", NULL, aBody, &nStatus, pErr, TRUE);
}

BOOL CGenericAccount::GetRevocationListBody(CStringA& aBody, CApiError* pErr)
{
	int nStatus = 0;
	return CallRaw(L"GET", L"/client/plugins/revocations", NULL, aBody, &nStatus, pErr, TRUE);
}

BOOL CGenericAccount::ApiCall(LPCTSTR pszVerb, LPCTSTR pszPath,
                              const Json::Value* pBody, Json::Value& root, CApiError* pErr)
{
	return Call(pszVerb, pszPath, pBody, root, pErr, TRUE);
}

BOOL CGenericAccount::ApiCallRaw(LPCTSTR pszVerb, LPCTSTR pszPath,
                                 CStringA& aBody, int* pnStatus, CApiError* pErr)
{
	return CallRaw(pszVerb, pszPath, NULL, aBody, pnStatus, pErr, TRUE);
}

BOOL CGenericAccount::HasCachedMembership() const
{
	return m_bHasMembership;
}

BOOL CGenericAccount::CanUseLocalTools() const
{
	return TRUE;
}

BOOL CGenericAccount::IsPaidMember() const
{
	return m_membership.bIsPaid;
}

int CGenericAccount::GetCopilotBalance() const
{
	return m_membership.ai.nCopilotSpendable;
}
