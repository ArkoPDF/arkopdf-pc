#pragma once

#include "Amd_emailsender.h"
class EmailSender::EventHandler;


class CPDE_SendEmail
{
public:
    CPDE_SendEmail();
    














    virtual EmailResult SendMail_UseConfig(
        CString toRecipientList,
        CString ccRecipientList,
        CString bccRecipientList,
        CString subject,
        CString message,
        CString attachmentPath,
        CString attachmentName,
        HWND hParentWnd,
        BOOL asyncMode,
        BOOL showUI, 
        EmailSender::EventHandler *handler = 0);

    virtual ~CPDE_SendEmail();
};