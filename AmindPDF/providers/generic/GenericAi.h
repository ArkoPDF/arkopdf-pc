#pragma once

#include "arkopdf/IAiService.h"

class CGenericAccount;


class CGenericAi : public IAiService
{
public:
	explicit CGenericAi(CGenericAccount* pAccount);

	BOOL IsConfigured() const override;

	BOOL Chat(LPCTSTR pszMessage,
	          const CArray<AmdAiTurn, AmdAiTurn&>* pArrHistory,
	          AmdAiReply& replyOut, CString& csErrOut, int* pnErrOut = NULL,
	          LPCTSTR pszTargetLang = NULL) override;
	BOOL ChatStream(LPCTSTR pszMessage,
	                const CArray<AmdAiTurn, AmdAiTurn&>* pArrHistory,
	                iAmdAiStream* pSink,
	                CString& csReplyOut, CString& csErrOut, int* pnErrOut = NULL,
	                LPCTSTR pszTargetLang = NULL) override;

	BOOL ListSessions(CArray<AmdAiSession, AmdAiSession&>& arrOut,
	                  CString& csErrOut, int* pnErrOut = NULL) override;
	BOOL GetSession(LPCTSTR pszSessionId,
	                CArray<AmdAiMsg, AmdAiMsg&>& arrMsgsOut,
	                CString& csErrOut, int* pnErrOut = NULL) override;
	BOOL RemoveSession(LPCTSTR pszSessionId,
	                   CString& csErrOut, int* pnErrOut = NULL) override;
	BOOL CreateSession(LPCTSTR pszPdfFile, LPCTSTR pszName,
	                   CString& csSessionIdOut, int* pnPagesOut,
	                   CString& csErrOut, int* pnErrOut = NULL,
	                   iAmdEdt_Progress* pProgress = NULL) override;
	BOOL PostMessage(LPCTSTR pszSessionId, LPCTSTR pszKind, LPCTSTR pszContent,
	                 LPCTSTR pszTargetLang,
	                 AmdAiReply& replyOut, CString& csErrOut,
	                 int* pnErrOut = NULL) override;
	BOOL PostMessageStream(LPCTSTR pszSessionId, LPCTSTR pszKind, LPCTSTR pszContent,
	                       iAmdAiStream* pSink,
	                       AmdAiReply& replyOut, CString& csErrOut,
	                       int* pnErrOut = NULL,
	                       LPCTSTR pszTargetLang = NULL) override;

	BOOL TranslateFile(LPCTSTR pszPdfFile, LPCTSTR pszTargetLang, LPCTSTR pszPages,
	                   CString& csJobIdOut, CString& csErrOut,
	                   int* pnErrOut = NULL,
	                   iAmdEdt_Progress* pProgress = NULL) override;
	BOOL QueryTranslateJob(LPCTSTR pszJobId, AmdTranslateState& stateOut,
	                       CString& csErrOut, int* pnErrOut = NULL) override;
	BOOL DownloadTranslateResult(LPCTSTR pszJobId, LPCTSTR pszFileName,
	                             LPCTSTR pszDstFile,
	                             iAmdEdt_Progress* pProgress = NULL,
	                             CString* pcsErrOut = NULL,
	                             int* pnErrOut = NULL) override;

	BOOL TranslateText(LPCTSTR pszText, LPCTSTR pszTargetLang, LPCTSTR pszMode,
	                   CString& csTranslatedOut, CString& csErrOut,
	                   int* pnErrOut = NULL) override;

	BOOL Commands(LPCTSTR pszText, int nPageCount,
	              AmdAiIntent& intentOut, CString& csErrOut,
	              int* pnErrOut = NULL, CStringA* paRawOut = NULL) override;

	BOOL AgentPlan(LPCTSTR pszText, LPCTSTR pszContextJson,
	               CStringA& aResponseOut, CString& csErrOut,
	               int* pnErrOut = NULL) override;
	BOOL ExtractFields(LPCTSTR pszRequestJson,
	                   CStringA& aResponseOut, CString& csErrOut,
	                   int* pnErrOut = NULL) override;

private:
	BOOL FailFromApi(const CApiError& err, CString& csErrOut, int* pnErrOut);

	CGenericAccount* m_pAccount;
};
