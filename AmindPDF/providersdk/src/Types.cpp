#include "pch.h"
#include "arkopdf/Types.h"

void CAccountInfo::Clear()
{
    strUserId.Empty();
    strEmail.Empty();
    strNickname.Empty();
    strTier.Empty();
    strVipTrialEndsAt.Empty();
    strCreatedAt.Empty();
}

void CMembershipAi::Clear()
{
    nCopilotSpendable = 0;
    nWalletCredits = 0;
    nMonthlyGrantLeft = 0;
    bHasMonthlyGrant = FALSE;
    strMonthlyResetsAt.Empty();
    nGrantOnceLeft = 0;
    bHasGrantOnce = FALSE;
    nFreeTasteLeft = 0;
    nVipTrialLeft = 0;
    nTranslationPagesLeft = 0;
}

void CMembershipInfo::Clear()
{
    strPlan.Empty();
    strPlanLabel.Empty();
    bIsPaid = FALSE;
    bLocalToolsUnlocked = FALSE;
    strStartedAt.Empty();
    strExpiresAt.Empty();
    bAutoRenews = FALSE;
    strProvider.Empty();
    ai.Clear();
}

void CApiError::Clear()
{
    nHttpStatus = 0;
    strCode.Empty();
    strDetail.Empty();
}

void CWechatQrInfo::Clear()
{
    strTicket.Empty();
    strPollSecret.Empty();
    strQrBase64.Empty();
    nExpiresInSeconds = 0;
    nPollIntervalMs = 0;
}

void CWechatPollInfo::Clear()
{
    strStatus.Empty();
    bCreatedAccount = FALSE;
}

void CAiChatReply::Clear()
{
    strReply.Empty();
    bByok = FALSE;
}


