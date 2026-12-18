#pragma once

#include "Types.h"









class IAccountService
{
public:
	virtual ~IAccountService() {}

	
	virtual BOOL IsConfigured() const = 0;

	
	virtual BOOL IsSignedIn() const = 0;

	
	virtual const CString& GetToken() const = 0;

	
	virtual const CString& GetDisplayName() const = 0;
	
	virtual CString GetAccountEmail() const = 0;

	
	virtual CString GetSiteBaseUrl() const = 0;

	
	virtual CString MakeClientApiUrl(LPCTSTR pszPath) const = 0;
	virtual CString MakeClientApiPath(LPCTSTR pszPath) const = 0;
	
	virtual CString BuildPurchaseUrl(LPCTSTR pszAppLanguage, LPCTSTR pszEmail = NULL) const = 0;

	
	virtual BOOL RestoreSession(CApiError* pErr = NULL) = 0;

	
	virtual BOOL Refresh(CApiError* pErr = NULL) = 0;

	
	virtual BOOL Logout(CApiError* pErr = NULL) = 0;

	
	virtual BOOL RequestCode(LPCTSTR pszEmail, CApiError* pErr = NULL) = 0;
	virtual BOOL VerifyCode(LPCTSTR pszEmail, LPCTSTR pszCode,
	                        BOOL* pbCreatedAccount = NULL, CApiError* pErr = NULL) = 0;

	
	virtual BOOL Login(LPCTSTR pszEmail, LPCTSTR pszPassword, CApiError* pErr = NULL) = 0;
	virtual BOOL Register(LPCTSTR pszEmail, LPCTSTR pszPassword, CApiError* pErr = NULL) = 0;

	
	virtual BOOL CreateWechatTicket(CWechatQrInfo& out, CApiError* pErr = NULL) = 0;
	virtual BOOL PollWechatTicket(LPCTSTR pszTicket, LPCTSTR pszPollSecret,
	                              CWechatPollInfo& out, CApiError* pErr = NULL) = 0;

	
	virtual BOOL GetMe(CAccountInfo& out, BOOL* pbHasPassword = NULL, CApiError* pErr = NULL) = 0;
	virtual BOOL UpdateNickname(LPCTSTR pszNickname, CApiError* pErr = NULL) = 0;
	virtual BOOL SetPassword(LPCTSTR pszNewPassword, LPCTSTR pszCurrentPassword,
	                         CApiError* pErr = NULL) = 0;

	
	virtual BOOL GetMembership(CMembershipInfo& out, CApiError* pErr = NULL) = 0;
	



	virtual BOOL GetLicenseToken(CStringA& aB64, CApiError* pErr = NULL)
	{
		aB64.Empty();
		if (pErr != NULL)
		{
			pErr->Clear();
			pErr->strCode = _T("unsupported");
		}
		return FALSE;
	}

	
	virtual const CMembershipInfo& GetCachedMembership() const = 0;
	virtual BOOL GetAiBalance(CMembershipAi& out, CApiError* pErr = NULL) = 0;
	virtual BOOL ConsumeCopilot(int nAmount, CApiError* pErr = NULL) = 0;
	virtual BOOL ConsumeTranslationPages(int nPages, CApiError* pErr = NULL) = 0;

	
	virtual BOOL GetHandoffTicket(LPCTSTR pszNext, CStringA& aBody, CApiError* pErr = NULL) = 0;

	
	virtual BOOL GetUiConfigBody(CStringA& aBody, CApiError* pErr = NULL) = 0;

	
	virtual BOOL GetMyPluginsBody(CStringA& aBody, CApiError* pErr = NULL) = 0;

	
	virtual BOOL GetPluginCatalogBody(CStringA& aBody, CApiError* pErr = NULL) = 0;

	
	virtual BOOL GetPrivatePluginsBody(CStringA& aBody, CApiError* pErr = NULL) = 0;

	
	virtual BOOL GetTenantPluginsBody(CStringA& aBody, CApiError* pErr = NULL) = 0;

	
	virtual BOOL GetRevocationListBody(CStringA& aBody, CApiError* pErr = NULL) = 0;

	













	





	virtual BOOL CaptureRequestCtx(CAccountRequestCtx& out) const
	{
		UNREFERENCED_PARAMETER(out);
		return FALSE;
	}

	









	virtual BOOL FetchReadOnlyBody(const CAccountRequestCtx& ctx, EAccountReadOnly what,
	                               LPCTSTR pszNext, CStringA& aBody,
	                               CApiError* pErr = NULL, BOOL* pbSessionInvalid = NULL)
	{
		UNREFERENCED_PARAMETER(ctx);
		UNREFERENCED_PARAMETER(what);
		UNREFERENCED_PARAMETER(pszNext);
		aBody.Empty();
		if (pbSessionInvalid != NULL) { *pbSessionInvalid = FALSE; }
		if (pErr != NULL)
		{
			pErr->Clear();
			pErr->nHttpStatus = 400;
			pErr->strCode = _T("unsupported");
		}
		return FALSE;
	}

	








	virtual BOOL ResetUiConfigBody(const CAccountRequestCtx& ctx, int ifRevision,
	                               CStringA& aBody, CApiError* pErr = NULL,
	                               BOOL* pbSessionInvalid = NULL)
	{
		UNREFERENCED_PARAMETER(ctx);
		UNREFERENCED_PARAMETER(ifRevision);
		aBody.Empty();
		if (pbSessionInvalid != NULL) { *pbSessionInvalid = FALSE; }
		if (pErr != NULL)
		{
			pErr->Clear();
			pErr->nHttpStatus = 400;
			pErr->strCode = _T("unsupported");
		}
		return FALSE;
	}

	



	virtual void DropSession() {}

	
	virtual BOOL HasCachedMembership() const = 0;
	virtual BOOL CanUseLocalTools() const = 0;
	virtual BOOL IsPaidMember() const = 0;
	virtual int  GetCopilotBalance() const = 0;
};
