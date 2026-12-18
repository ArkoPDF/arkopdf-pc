#include "pch.h"
#include "Amd_sendmail.h"
#include "Amd_emailsettings.h"
#include <vector>
#include <string>

using namespace std;



CPDE_SendEmail::CPDE_SendEmail()
{
}

EmailResult CPDE_SendEmail::SendMail_UseConfig(
    CString toRecipientList, CString ccRecipientList,
    CString bccRecipientList, CString subject,
    CString message,CString attachmentPath,
    CString attachmentName, HWND hParentWnd, BOOL asyncMode, BOOL showUI,
    EmailSender::EventHandler *handler  )
{
    EmailResult error;
    
    
    EmailSetting emailSetting;
    EmailSetting::SendMethod sendMethod = 
        emailSetting.GetSendMethod();
    bool mapiClientAlwaysShowUI = emailSetting.GetShowUI();

	
	
	sendMethod = EmailSetting::DefaultEmailClient_SendMethod;
	mapiClientAlwaysShowUI = true;
	 
    
    EmailSender::Mail mail;
    mail.setToRecipientList((LPCWSTR)toRecipientList);
    mail.setCcRecipientList((LPCWSTR)ccRecipientList);
    mail.setBccRecipientList((LPCWSTR)bccRecipientList);
    mail.setSubject((LPCWSTR)subject);
    mail.setMessage((LPCWSTR)message);
	if (!attachmentPath.IsEmpty())
	{
		EmailSender::Attachment attachment;
		attachment.setDisplayName((LPCWSTR)attachmentName);
		attachment.setFullPath((LPCWSTR)attachmentPath);
		mail.addAttachment(attachment);
	}

    shared_ptr<EmailSender> sender;


    if(sendMethod == EmailSetting::DefaultEmailClient_SendMethod)
    {
        
        sender = EmailSender::createMapiSender(
            TryGetSystemDefaultMapiClient(),
            hParentWnd,mapiClientAlwaysShowUI || showUI,true);
    }
    else
    {
        
        assert(!"Not implemented yet.");
		return error;
    }

    sender->SetMail(mail);

    if(handler)
    {
        sender->AddEventHandler(handler);
    }

    
    if(asyncMode)
    {
        sender->AsyncSend();
    }
    else
    {
        error = sender->Send();
    }
    return error;
}

CPDE_SendEmail::~CPDE_SendEmail()
{
}
