#pragma once

#include "Types.h"
#include "Progress.h"
#include "Stream.h"







class IAiService
{
public:
	virtual ~IAiService() {}

	virtual BOOL IsConfigured() const = 0;

	
	virtual BOOL Chat(LPCTSTR pszMessage,
	                  const CArray<AmdAiTurn, AmdAiTurn&>* pArrHistory,
	                  AmdAiReply& replyOut, CString& csErrOut, int* pnErrOut = NULL,
	                  LPCTSTR pszTargetLang = NULL) = 0;

	virtual BOOL ChatStream(LPCTSTR pszMessage,
	                        const CArray<AmdAiTurn, AmdAiTurn&>* pArrHistory,
	                        iAmdAiStream* pSink,
	                        CString& csReplyOut, CString& csErrOut, int* pnErrOut = NULL,
	                        LPCTSTR pszTargetLang = NULL) = 0;

	
	virtual BOOL ListSessions(CArray<AmdAiSession, AmdAiSession&>& arrOut,
	                          CString& csErrOut, int* pnErrOut = NULL) = 0;

	virtual BOOL GetSession(LPCTSTR pszSessionId,
	                        CArray<AmdAiMsg, AmdAiMsg&>& arrMsgsOut,
	                        CString& csErrOut, int* pnErrOut = NULL) = 0;

	virtual BOOL RemoveSession(LPCTSTR pszSessionId,
	                           CString& csErrOut, int* pnErrOut = NULL) = 0;

	virtual BOOL CreateSession(LPCTSTR pszPdfFile, LPCTSTR pszName,
	                           CString& csSessionIdOut, int* pnPagesOut,
	                           CString& csErrOut, int* pnErrOut = NULL,
	                           iAmdEdt_Progress* pProgress = NULL) = 0;

	virtual BOOL PostMessage(LPCTSTR pszSessionId, LPCTSTR pszKind, LPCTSTR pszContent,
	                         LPCTSTR pszTargetLang,
	                         AmdAiReply& replyOut, CString& csErrOut,
	                         int* pnErrOut = NULL) = 0;

	virtual BOOL PostMessageStream(LPCTSTR pszSessionId, LPCTSTR pszKind, LPCTSTR pszContent,
	                               iAmdAiStream* pSink,
	                               AmdAiReply& replyOut, CString& csErrOut,
	                               int* pnErrOut = NULL,
	                               LPCTSTR pszTargetLang = NULL) = 0;

	
	virtual BOOL TranslateFile(LPCTSTR pszPdfFile, LPCTSTR pszTargetLang, LPCTSTR pszPages,
	                           CString& csJobIdOut, CString& csErrOut,
	                           int* pnErrOut = NULL,
	                           iAmdEdt_Progress* pProgress = NULL) = 0;

	virtual BOOL QueryTranslateJob(LPCTSTR pszJobId, AmdTranslateState& stateOut,
	                               CString& csErrOut, int* pnErrOut = NULL) = 0;

	virtual BOOL DownloadTranslateResult(LPCTSTR pszJobId, LPCTSTR pszFileName,
	                                     LPCTSTR pszDstFile,
	                                     iAmdEdt_Progress* pProgress = NULL,
	                                     CString* pcsErrOut = NULL,
	                                     int* pnErrOut = NULL) = 0;

	
	virtual BOOL TranslateText(LPCTSTR pszText, LPCTSTR pszTargetLang, LPCTSTR pszMode,
	                           CString& csTranslatedOut, CString& csErrOut,
	                           int* pnErrOut = NULL) = 0;

	
	virtual BOOL Commands(LPCTSTR pszText, int nPageCount,
	                      AmdAiIntent& intentOut, CString& csErrOut,
	                      int* pnErrOut = NULL, CStringA* paRawOut = NULL) = 0;

	
	virtual BOOL AgentPlan(LPCTSTR pszText, LPCTSTR pszContextJson,
	                       CStringA& aResponseOut, CString& csErrOut,
	                       int* pnErrOut = NULL) = 0;
	virtual BOOL ExtractFields(LPCTSTR pszRequestJson,
	                           CStringA& aResponseOut, CString& csErrOut,
	                           int* pnErrOut = NULL) = 0;
};
