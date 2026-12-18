#pragma once









#include <afxwin.h>
#include <afxtempl.h>
#include <vector>
#include "json/json.h"







enum AmdApiErr {
	AmdApiOk = 0,
	AmdApiErrLocal,           
	AmdApiErrNetwork,         
	AmdApiErrTimeout,         
	AmdApiErrUnauthorized,    
	AmdApiErrTrialExhausted,  
	AmdApiErrQuota,           
	AmdApiErrUnsupported,     
	AmdApiErrInterrupted,     
	AmdApiErrSessionStale,    
	AmdApiErrTooLarge,        
	AmdApiErrServiceDown,     
	AmdApiErrServer,          
	AmdApiErrCanceled,        
};






struct ArkCloudNode {
	CString csId;
	CString csParentId;
	CString csKind;        
	CString csName;        
	CString csPath;        
	CString csSha256;
	CString csMime;
	CString csUpdatedAt;   
	__int64 nSizeBytes;
	int     nVersion;
	BOOL    bTrashed;

	ArkCloudNode() : nSizeBytes(0), nVersion(0), bTrashed(FALSE) {}

	void Clear()
	{
		csId.Empty(); csParentId.Empty(); csKind.Empty(); csName.Empty();
		csPath.Empty(); csSha256.Empty(); csMime.Empty(); csUpdatedAt.Empty();
		nSizeBytes = 0; nVersion = 0; bTrashed = FALSE;
	}
};

struct ArkCloudQuota {
	__int64 nUsedBytes;
	__int64 nLimitBytes;
	__int64 nRemainingBytes;

	ArkCloudQuota() : nUsedBytes(0), nLimitBytes(0), nRemainingBytes(0) {}

	void Clear() { nUsedBytes = 0; nLimitBytes = 0; nRemainingBytes = 0; }
};

struct ArkCloudVersion {
	CString csNodeId;
	int     nVersion;
	CString csObjectKey;
	CString csSha256;
	CString csCreatedAt;   
	__int64 nSizeBytes;
	CString csDownloadUrl; 

	ArkCloudVersion() : nVersion(0), nSizeBytes(0) {}

	void Clear()
	{
		csNodeId.Empty(); nVersion = 0; csObjectKey.Empty(); csSha256.Empty();
		csCreatedAt.Empty(); nSizeBytes = 0; csDownloadUrl.Empty();
	}
};






struct AmdConvertState {
	CString csStatus;      
	int     nProgress;     
	int     nPosition;     
	CString csError;       
	CString csFileName;    
	int     nFileCount;    

	AmdConvertState() : nProgress(0), nPosition(0), nFileCount(0) {}

	void Clear()
	{
		csStatus.Empty(); nProgress = 0; nPosition = 0;
		csError.Empty(); csFileName.Empty(); nFileCount = 0;
	}
};






struct AmdAiTurn {
	CString csRole;      
	CString csContent;
};


struct AmdAiMindNode {
	CString csId;
	CString csLabel;
	CString csParent;
};


struct AmdAiReply {
	CString csKind;      
	CString csContent;   
	CString csRoot;      
	CArray<AmdAiMindNode, AmdAiMindNode&> arrNodes;   

	BOOL bByok;
	BOOL bUnverifiable;  
	BOOL bExcerpt;       
	BOOL bTrimmed;       
	CArray<int, int> arrSrcPages;

	AmdAiReply() : bByok(FALSE), bUnverifiable(FALSE), bExcerpt(FALSE), bTrimmed(FALSE) {}

	void Reset()
	{
		csKind.Empty();
		csContent.Empty();
		csRoot.Empty();
		arrNodes.RemoveAll();
		bByok = FALSE;
		bUnverifiable = FALSE;
		bExcerpt = FALSE;
		bTrimmed = FALSE;
		arrSrcPages.RemoveAll();
	}
};


struct AmdAiStep {
	CString csOperation;  
	CString csDispatch;   
	int     nStartPage;   
	int     nEndPage;     
	CString csOddEven;    
	Json::Value jsParams; 

	AmdAiStep() : nStartPage(-1), nEndPage(-1) {}
};

struct AmdAiIntent {
	CString csRaw;        
	CString csSummary;    
	CArray<AmdAiStep, AmdAiStep&> arrSteps;

	void Reset()
	{
		csRaw.Empty();
		csSummary.Empty();
		arrSteps.RemoveAll();
	}
};


struct AmdTranslateState {
	CString csStatus;     
	int     nProgress;    
	int     nPosition;    
	CString csPhase;      
	int     nPageTotal;
	int     nPageDone;
	CString csError;      
	CString csErrorCode;  
	CString csFileName;   
	int     nFileCount;

	AmdTranslateState() : nProgress(0), nPosition(0), nPageTotal(0), nPageDone(0), nFileCount(0) {}

	void Reset()
	{
		csStatus.Empty(); nProgress = 0; nPosition = 0;
		csPhase.Empty();  nPageTotal = 0; nPageDone = 0;
		csError.Empty();  csErrorCode.Empty();
		csFileName.Empty(); nFileCount = 0;
	}
};


struct AmdAiMsg {
	CString csRole;     
	CString csKind;     
	CString csContent;
	std::vector<int> arrPages;   

	void Clear()
	{
		csRole.Empty(); csKind.Empty(); csContent.Empty(); arrPages.clear();
	}
};


struct AmdAiSession {
	CString csId;
	CString csName;       
	CString csDocName;    
	__int64 nDocSize;     
	CString csCreatedAt;
	CString csUpdatedAt;  

	AmdAiSession() : nDocSize(0) {}

	void Clear()
	{
		csId.Empty(); csName.Empty(); csDocName.Empty(); nDocSize = 0;
		csCreatedAt.Empty(); csUpdatedAt.Empty();
	}
};





struct CAccountInfo {
	CString strUserId;
	CString strEmail;
	CString strNickname;
	CString strTier;            
	CString strVipTrialEndsAt;
	CString strCreatedAt;

	void Clear();
};

struct CMembershipAi {
	int     nCopilotSpendable;
	int     nWalletCredits;
	int     nMonthlyGrantLeft;
	BOOL    bHasMonthlyGrant;
	CString strMonthlyResetsAt;
	int     nGrantOnceLeft;
	BOOL    bHasGrantOnce;
	int     nFreeTasteLeft;
	int     nVipTrialLeft;
	int     nTranslationPagesLeft;

	void Clear();
};

struct CMembershipInfo {
	CString strPlan;        
	CString strPlanLabel;
	BOOL    bIsPaid;
	BOOL    bLocalToolsUnlocked;
	CString strStartedAt;
	CString strExpiresAt;
	BOOL    bAutoRenews;
	CString strProvider;    
	CMembershipAi ai;

	void Clear();

	BOOL IsFree() const     { return strPlan == _T("free"); }
	BOOL IsTrial() const    { return strPlan == _T("trial"); }
	BOOL IsLifetime() const { return strPlan == _T("lifetime"); }
	BOOL IsPro() const      { return strPlan == _T("pro_monthly") || strPlan == _T("pro_yearly"); }
	
	BOOL IsEnterprise() const { return strPlan == _T("enterprise"); }
	BOOL CanUseLocalTools() const { return bLocalToolsUnlocked; }
};

struct CApiError {
	int     nHttpStatus;    
	CString strCode;        
	CString strDetail;      

	void Clear();
	BOOL IsTransport() const { return nHttpStatus == 0; }
	BOOL IsUnauthorized() const { return nHttpStatus == 401; }
	BOOL IsCodeDead() const { return strCode == _T("too_many_attempts") || strCode == _T("expired"); }
};



















struct CAccountRequestCtx {
	CString strBaseUrl;         
	CString strToken;           
	CString strClientVersion;   
	CString strClientPlatform;  
	DWORD   dwTimeoutMs;        

	CAccountRequestCtx() : dwTimeoutMs(0) {}
};





enum EAccountReadOnly {
	kAccountReadUiConfig = 0,
	kAccountReadMyPlugins,
	kAccountReadPluginCatalog,
	kAccountReadPrivatePlugins,
	kAccountReadTenantPlugins,
	kAccountReadRevocations,
	kAccountReadHandoffTicket,      
};

struct CWechatQrInfo {
	CString strTicket;
	CString strPollSecret;
	CString strQrBase64;        
	int     nExpiresInSeconds;
	int     nPollIntervalMs;

	CWechatQrInfo() : nExpiresInSeconds(0), nPollIntervalMs(0) {}

	void Clear();
};

struct CWechatPollInfo {
	CString strStatus;          
	BOOL    bCreatedAccount;

	CWechatPollInfo() : bCreatedAccount(FALSE) {}

	void Clear();
};

struct CAiChatTurn {
	CString strRole;
	CString strContent;
};

struct CAiChatReply {
	CString strReply;
	BOOL    bByok;

	CAiChatReply() : bByok(FALSE) {}

	void Clear();
};
