#pragma once

#include "arkopdf/IAccountService.h"
#include "arkopdf/ApiCaller.h"

namespace Json { class Value; }







class CGenericAccount : public IAccountService, public IAmdApiCaller
{
public:
	CGenericAccount();
	BOOL IsConfigured() const override;
	BOOL IsSignedIn() const override;
	const CString& GetToken() const override;
	const CString& GetDisplayName() const override;
	CString GetAccountEmail() const override;
	CString GetSiteBaseUrl() const override;
	CString MakeClientApiUrl(LPCTSTR pszPath) const override;
	CString MakeClientApiPath(LPCTSTR pszPath) const override;
	CString BuildPurchaseUrl(LPCTSTR pszAppLanguage, LPCTSTR pszEmail = NULL) const override;

	BOOL RestoreSession(CApiError* pErr = NULL) override;
	BOOL Refresh(CApiError* pErr = NULL) override;
	BOOL Logout(CApiError* pErr = NULL) override;

	BOOL RequestCode(LPCTSTR pszEmail, CApiError* pErr = NULL) override;
	BOOL VerifyCode(LPCTSTR pszEmail, LPCTSTR pszCode,
	                BOOL* pbCreatedAccount = NULL, CApiError* pErr = NULL) override;
	BOOL Login(LPCTSTR pszEmail, LPCTSTR pszPassword, CApiError* pErr = NULL) override;
	BOOL Register(LPCTSTR pszEmail, LPCTSTR pszPassword, CApiError* pErr = NULL) override;

	BOOL CreateWechatTicket(CWechatQrInfo& out, CApiError* pErr = NULL) override;
	BOOL PollWechatTicket(LPCTSTR pszTicket, LPCTSTR pszPollSecret,
	                      CWechatPollInfo& out, CApiError* pErr = NULL) override;

	BOOL GetMe(CAccountInfo& out, BOOL* pbHasPassword = NULL, CApiError* pErr = NULL) override;
	BOOL UpdateNickname(LPCTSTR pszNickname, CApiError* pErr = NULL) override;
	BOOL SetPassword(LPCTSTR pszNewPassword, LPCTSTR pszCurrentPassword,
	                 CApiError* pErr = NULL) override;

	BOOL GetMembership(CMembershipInfo& out, CApiError* pErr = NULL) override;
	const CMembershipInfo& GetCachedMembership() const override;
	BOOL GetAiBalance(CMembershipAi& out, CApiError* pErr = NULL) override;
	BOOL ConsumeCopilot(int nAmount, CApiError* pErr = NULL) override;
	BOOL ConsumeTranslationPages(int nPages, CApiError* pErr = NULL) override;

	BOOL GetHandoffTicket(LPCTSTR pszNext, CStringA& aBody, CApiError* pErr = NULL) override;
	BOOL GetUiConfigBody(CStringA& aBody, CApiError* pErr = NULL) override;
	BOOL GetMyPluginsBody(CStringA& aBody, CApiError* pErr = NULL) override;
	BOOL GetPluginCatalogBody(CStringA& aBody, CApiError* pErr = NULL) override;
	BOOL GetPrivatePluginsBody(CStringA& aBody, CApiError* pErr = NULL) override;
	BOOL GetTenantPluginsBody(CStringA& aBody, CApiError* pErr = NULL) override;
	BOOL GetRevocationListBody(CStringA& aBody, CApiError* pErr = NULL) override;

	
	BOOL ApiCall(LPCTSTR pszVerb, LPCTSTR pszPath, const Json::Value* pBody,
	             Json::Value& root, CApiError* pErr);
	BOOL ApiCallRaw(LPCTSTR pszVerb, LPCTSTR pszPath,
	                CStringA& aBody, int* pnStatus, CApiError* pErr);

	BOOL HasCachedMembership() const override;
	BOOL CanUseLocalTools() const override;
	BOOL IsPaidMember() const override;
	int  GetCopilotBalance() const override;

private:
	BOOL Call(LPCTSTR pszVerb, LPCTSTR pszPath, const Json::Value* pBody,
	          Json::Value& root, CApiError* pErr, BOOL bAuth);
	BOOL CallRaw(LPCTSTR pszVerb, LPCTSTR pszPath, const Json::Value* pBody,
	             CStringA& aBody, int* pnStatus, CApiError* pErr, BOOL bAuth);
	BOOL ApplySession(const Json::Value& root);
	void ClearSession();

	CString m_csToken;
	CString m_csUserId;
	CString m_csEmail;
	CString m_csDisplayName;
	CMembershipInfo m_membership;
	BOOL m_bHasMembership;
};
