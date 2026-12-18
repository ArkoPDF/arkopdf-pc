



#include "pch.h"
#include "arkopdf/Provider.h"

namespace {

class CNullAccount : public IAccountService
{
public:
	BOOL IsConfigured() const override { return FALSE; }
	BOOL IsSignedIn() const override { return FALSE; }
	const CString& GetToken() const override { return m_csEmpty; }
	const CString& GetDisplayName() const override { return m_csEmpty; }
	CString GetAccountEmail() const override { return CString(); }
	CString GetSiteBaseUrl() const override { return CString(); }
	CString MakeClientApiUrl(LPCTSTR) const override { return CString(); }
	CString MakeClientApiPath(LPCTSTR) const override { return CString(); }
	CString BuildPurchaseUrl(LPCTSTR, LPCTSTR) const override { return CString(); }

	BOOL RestoreSession(CApiError* pErr) override { return Fail(pErr); }
	BOOL Refresh(CApiError* pErr) override { return Fail(pErr); }
	BOOL Logout(CApiError* pErr) override { return Fail(pErr); }
	BOOL RequestCode(LPCTSTR, CApiError* pErr) override { return Fail(pErr); }
	BOOL VerifyCode(LPCTSTR, LPCTSTR, BOOL*, CApiError* pErr) override { return Fail(pErr); }
	BOOL Login(LPCTSTR, LPCTSTR, CApiError* pErr) override { return Fail(pErr); }
	BOOL Register(LPCTSTR, LPCTSTR, CApiError* pErr) override { return Fail(pErr); }
	BOOL CreateWechatTicket(CWechatQrInfo&, CApiError* pErr) override { return Fail(pErr); }
	BOOL PollWechatTicket(LPCTSTR, LPCTSTR, CWechatPollInfo&, CApiError* pErr) override { return Fail(pErr); }
	BOOL GetMe(CAccountInfo&, BOOL*, CApiError* pErr) override { return Fail(pErr); }
	BOOL UpdateNickname(LPCTSTR, CApiError* pErr) override { return Fail(pErr); }
	BOOL SetPassword(LPCTSTR, LPCTSTR, CApiError* pErr) override { return Fail(pErr); }
	BOOL GetMembership(CMembershipInfo&, CApiError* pErr) override { return Fail(pErr); }
	const CMembershipInfo& GetCachedMembership() const override { return m_membership; }
	BOOL GetAiBalance(CMembershipAi&, CApiError* pErr) override { return Fail(pErr); }
	BOOL ConsumeCopilot(int, CApiError* pErr) override { return Fail(pErr); }
	BOOL ConsumeTranslationPages(int, CApiError* pErr) override { return Fail(pErr); }
	BOOL GetHandoffTicket(LPCTSTR, CStringA&, CApiError* pErr) override { return Fail(pErr); }
	BOOL GetUiConfigBody(CStringA&, CApiError* pErr) override { return Fail(pErr); }
	BOOL GetMyPluginsBody(CStringA&, CApiError* pErr) override { return Fail(pErr); }
	BOOL GetPluginCatalogBody(CStringA&, CApiError* pErr) override { return Fail(pErr); }
	BOOL GetPrivatePluginsBody(CStringA&, CApiError* pErr) override { return Fail(pErr); }
	BOOL GetTenantPluginsBody(CStringA&, CApiError* pErr) override { return Fail(pErr); }
	BOOL GetRevocationListBody(CStringA&, CApiError* pErr) override { return Fail(pErr); }

	BOOL HasCachedMembership() const override { return FALSE; }
	BOOL CanUseLocalTools() const override { return TRUE; }
	BOOL IsPaidMember() const override { return FALSE; }
	int  GetCopilotBalance() const override { return 0; }

private:
	static BOOL Fail(CApiError* pErr)
	{
		if (pErr) {
			pErr->Clear();
			pErr->strCode = _T("not_configured");
		}
		return FALSE;
	}

	CString m_csEmpty;
	CMembershipInfo m_membership;
};

class CNullCloud : public ICloudService
{
public:
	BOOL IsConfigured() const override { return FALSE; }
	BOOL ListAll(CArray<ArkCloudNode, ArkCloudNode&>&, CString&, int* pnErr) override { return Fail(pnErr); }
	BOOL Upload(LPCTSTR, LPCTSTR, LPCTSTR, ArkCloudNode&, iAmdEdt_Progress*,
	            CString&, int* pnErr) override { return Fail(pnErr); }
	BOOL Update(LPCTSTR, LPCTSTR, ArkCloudNode&, iAmdEdt_Progress*,
	            CString&, int* pnErr) override { return Fail(pnErr); }
	BOOL Download(LPCTSTR, LPCTSTR, iAmdEdt_Progress*, CString&, int* pnErr) override { return Fail(pnErr); }
	BOOL Delete(LPCTSTR, BOOL, CString&, int* pnErr) override { return Fail(pnErr); }
	BOOL GetQuota(ArkCloudQuota&, CString&, int* pnErr) override { return Fail(pnErr); }
	BOOL ListVersions(LPCTSTR, CArray<ArkCloudVersion, ArkCloudVersion&>&,
	                  CString&, int* pnErr) override { return Fail(pnErr); }

private:
	static BOOL Fail(int* pnErr)
	{
		if (pnErr) *pnErr = AmdApiErrLocal;
		return FALSE;
	}
};

class CNullConvert : public IConvertService
{
public:
	BOOL IsConfigured() const override { return FALSE; }
	CString ResolveToolId(LPCTSTR, LPCTSTR) override { return CString(); }
	BOOL Submit(LPCTSTR, LPCTSTR, LPCTSTR, CString&, CString&, int* pnErr, iAmdEdt_Progress*) override { return Fail(pnErr); }
	BOOL Query(LPCTSTR, AmdConvertState&, CString&, int* pnErr) override { return Fail(pnErr); }
	BOOL Download(LPCTSTR, LPCTSTR, LPCTSTR, iAmdEdt_Progress*, CString*, int* pnErr) override { return Fail(pnErr); }

private:
	static BOOL Fail(int* pnErr)
	{
		if (pnErr) *pnErr = AmdApiErrLocal;
		return FALSE;
	}
};

class CNullAi : public IAiService
{
public:
	BOOL IsConfigured() const override { return FALSE; }
	BOOL Chat(LPCTSTR, const CArray<AmdAiTurn, AmdAiTurn&>*, AmdAiReply&, CString&, int* pnErr, LPCTSTR) override { return Fail(pnErr); }
	BOOL ChatStream(LPCTSTR, const CArray<AmdAiTurn, AmdAiTurn&>*, iAmdAiStream*, CString&, CString&, int* pnErr, LPCTSTR) override { return Fail(pnErr); }
	BOOL ListSessions(CArray<AmdAiSession, AmdAiSession&>&, CString&, int* pnErr) override { return Fail(pnErr); }
	BOOL GetSession(LPCTSTR, CArray<AmdAiMsg, AmdAiMsg&>&, CString&, int* pnErr) override { return Fail(pnErr); }
	BOOL RemoveSession(LPCTSTR, CString&, int* pnErr) override { return Fail(pnErr); }
	BOOL CreateSession(LPCTSTR, LPCTSTR, CString&, int*, CString&, int* pnErr, iAmdEdt_Progress*) override { return Fail(pnErr); }
	BOOL PostMessage(LPCTSTR, LPCTSTR, LPCTSTR, LPCTSTR, AmdAiReply&, CString&, int* pnErr) override { return Fail(pnErr); }
	BOOL PostMessageStream(LPCTSTR, LPCTSTR, LPCTSTR, iAmdAiStream*, AmdAiReply&, CString&, int* pnErr, LPCTSTR) override { return Fail(pnErr); }
	BOOL TranslateFile(LPCTSTR, LPCTSTR, LPCTSTR, CString&, CString&, int* pnErr, iAmdEdt_Progress*) override { return Fail(pnErr); }
	BOOL QueryTranslateJob(LPCTSTR, AmdTranslateState&, CString&, int* pnErr) override { return Fail(pnErr); }
	BOOL DownloadTranslateResult(LPCTSTR, LPCTSTR, LPCTSTR, iAmdEdt_Progress*, CString*, int* pnErr) override { return Fail(pnErr); }
	BOOL TranslateText(LPCTSTR, LPCTSTR, LPCTSTR, CString&, CString&, int* pnErr) override { return Fail(pnErr); }
	BOOL Commands(LPCTSTR, int, AmdAiIntent&, CString&, int* pnErr, CStringA*) override { return Fail(pnErr); }
	BOOL AgentPlan(LPCTSTR, LPCTSTR, CStringA&, CString&, int* pnErr) override { return Fail(pnErr); }
	BOOL ExtractFields(LPCTSTR, CStringA&, CString&, int* pnErr) override { return Fail(pnErr); }

private:
	static BOOL Fail(int* pnErr)
	{
		if (pnErr) *pnErr = AmdApiErrLocal;
		return FALSE;
	}
};

class CNullTranslate : public ITranslateService
{
public:
	BOOL IsConfigured() const override { return FALSE; }
	BOOL IsEngineAvailable(int) const override { return FALSE; }
	BOOL DoTranslate(int, int, int, const CString&, CString&, int) override { return FALSE; }
	BOOL TranslateDocumentPage(IPDF_Document*, int, IPDF_Document*, IPDF_Page*, int, int, int) override { return FALSE; }
};

class CNullOcr : public IOcrService
{
public:
	BOOL IsAvailable() const override { return FALSE; }
	BOOL Recognize(LPCTSTR, LPCTSTR, LPCTSTR, CString&, iAmdEdt_Progress*, CString&, int* pnErr) override
	{
		if (pnErr) *pnErr = AmdApiErrLocal;
		return FALSE;
	}
};

class CNullProvider : public IArkoProvider
{
public:
	IAccountService* Account() override { return &m_account; }
	ICloudService* Cloud() override { return &m_cloud; }
	IConvertService* Convert() override { return &m_convert; }
	IAiService* Ai() override { return &m_ai; }
	ITranslateService* Translate() override { return &m_translate; }
	IOcrService* Ocr() override { return &m_ocr; }

private:
	CNullAccount   m_account;
	CNullCloud     m_cloud;
	CNullConvert   m_convert;
	CNullAi        m_ai;
	CNullTranslate m_translate;
	CNullOcr       m_ocr;
};

} 

IArkoProvider* CreateArkoProvider()
{
	return new CNullProvider();
}

void DestroyArkoProvider(IArkoProvider* pProvider)
{
	delete pProvider;
}
