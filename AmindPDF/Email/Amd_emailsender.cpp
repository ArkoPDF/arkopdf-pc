#include "pch.h"
#include "Amd_emailsender.h"
#include <algorithm>
#include <process.h>
#include <cassert>
#include "Amd_emailutil.h"
#include "Amd_mapiemailsender.h"


using namespace std;


EmailResult HelperEmailSender::Send()
{
	isAborting_ = false;
    NotifySendBegin();
    NotifySendProgress(0);

    EmailResult error = SendImpl();
    
    return error;
}

void HelperEmailSender::AsyncSend()
{
    
    NotifySendBegin();
    NotifySendProgress(0);
    long prev = InterlockedCompareExchange(&working_,1,0);
    if(prev == 0 && working_ == 1)
    {
        

    }
    else
    {
        
        assert(working_ == 1);
        assert(prev == 1);
        
       
        NotifySendProgress(0);
        EmailResult error;
        error.setErrorCode(EmailResult::AsyncSendingInProgress);
        NotifySendFinished(error);
        return;
    }

	
	isAborting_ = false;

    
    if(hThread_ != NULL)
    {
        CloseHandle(hThread_);
        hThread_ = 0;
    }
    ThreadParam *param = new ThreadParam;
    param->sender = shared_from_this();
    hThread_ = (HANDLE)_beginthreadex(0,0,HelperEmailSender::SendRoutine,(void *)param,0,0);
    if(hThread_ == NULL)
    {
        delete param;
        
        NotifySendProgress(0);
        EmailResult error;
        error.setErrorCode(EmailResult::AsyncCreateThreadFailed);
        NotifySendFinished(error);
        InterlockedCompareExchange(&working_,0,1);
    }

}

unsigned __stdcall HelperEmailSender::SendRoutine( void *p )
{
    ThreadParam *param = reinterpret_cast<ThreadParam *>(p);
    auto sender = param->sender;
    delete param;

    sender->SendImpl();

    InterlockedCompareExchange(&sender->working_,0,1);
    return 0;
}

void HelperEmailSender::AddEventHandler( EventHandler *handler )
{
    auto it = std::find(eventHandlers_.begin(),eventHandlers_.end(),handler);
    if(it == eventHandlers_.end())  
    {
        eventHandlers_.push_back(handler);
    }
}

void HelperEmailSender::RemoveEventHandler( EventHandler *handler )
{
    auto it = std::find(eventHandlers_.begin(),eventHandlers_.end(),handler);
    if(it != eventHandlers_.end())
    {
        eventHandlers_.erase(it);
    }
}

void HelperEmailSender::RemoveAllEventHandler()
{
    eventHandlers_.erase(eventHandlers_.begin(),eventHandlers_.end());
}

HelperEmailSender::~HelperEmailSender()
{
    
    if(hThread_)
    {
		WaitForSingleObject(hThread_,INFINITE);
        CloseHandle(hThread_);
        hThread_ = 0;
    }
}

bool HelperEmailSender::IsAborting()
{
	return isAborting_;
}

EmailResult HelperEmailSender::SendImpl()
{
	assert(!"HelperEmailSender::SendImpl is being called.");

	EmailResult result;
	result.setErrorCode(EmailResult::GeneralFailure);
	NotifySendFinished(result);

	return result;
}

bool HelperEmailSender::IsWorking()
{
	return working_;
}

void HelperEmailSender::NotifySendBegin()
{
	for (int i = 0; i < eventHandlers_.size(); i++)
	{
		eventHandlers_[i]->OnSendBegin();
	}
}

void HelperEmailSender::NotifySendFinished( EmailResult result )
{
	for (int i = 0; i < eventHandlers_.size(); i++)
	{
		eventHandlers_[i]->OnSendFinished(result);
	}
}

void HelperEmailSender::NotifySendProgress( float progress )
{
	for (int i = 0; i < eventHandlers_.size(); i++)
	{
		eventHandlers_[i]->OnSendMailProgress(progress);
	}
}

void HelperEmailSender::NotifySendNotify( const wchar_t *event )
{
	assert(event);
	for(int i = 0; i < eventHandlers_.size(); i++)
	{
		eventHandlers_[i]->OnSendMailNotify(event);
	}
}

void HelperEmailSender::NotifySendAborted()
{
	for (int i = 0; i < eventHandlers_.size(); i++)
	{
		eventHandlers_[i]->OnSendMailAborted();
	}
}

void HelperEmailSender::Abort()
{
	isAborting_ = true;
}

void HelperEmailSender::SetMail( Mail mail )
{
	mail_ = mail;
}


void EmailSender::Mail::setSubject( const std::wstring &subject )
{
    subject_ = subject;
}

std::wstring EmailSender::Mail::subject() const
{
    return subject_;
}

void EmailSender::Mail::setMessage( const std::wstring &message )
{
    message_ = message;
}

std::wstring EmailSender::Mail::message() const
{
    return message_;
}

std::wstring EmailSender::Mail::toRecipientList() const
{
    return JoinEmailAddress(toRecipients_);
}

std::wstring EmailSender::Mail::ccRecipientList() const
{
    return JoinEmailAddress(ccRecipients_);
}

std::wstring EmailSender::Mail::bccRecipientList() const
{
    return JoinEmailAddress(bccRecipients_);
}

int EmailSender::Mail::totalRecipientCount() const
{
    return toRecipients_.size() + ccRecipients_.size() + bccRecipients_.size();
}

int EmailSender::Mail::toRecipientCount() const
{
    return toRecipients_.size();
}

std::wstring EmailSender::Mail::toRecipient( int index ) const
{
    assert(index >= 0 && index < toRecipients_.size());
    return toRecipients_[index];
}

int EmailSender::Mail::ccRecipientCount() const
{
    return ccRecipients_.size();
}

std::wstring EmailSender::Mail::ccRecipient( int index ) const
{
    assert(index >= 0 && index < ccRecipients_.size());
    return ccRecipients_[index];
}

int EmailSender::Mail::bccRecipientCount() const
{
    return bccRecipients_.size();
}

std::wstring EmailSender::Mail::bccRecipient(int index) const
{
    assert(index >= 0 && index < bccRecipients_.size());
    return bccRecipients_[index];
}

int EmailSender::Mail::attachmentCount() const
{
    return attachments_.size();
}

EmailSender::Attachment EmailSender::Mail::attachment( int index )
{
    return attachments_[index];
}

void EmailSender::Mail::setToRecipientList( const std::wstring &toRecipientList )
{
    toRecipients_ = SplitEmailAddress(toRecipientList);
}

void EmailSender::Mail::setCcRecipientList( const std::wstring &ccRecipientList )
{
    ccRecipients_ = SplitEmailAddress(ccRecipientList);
}

void EmailSender::Mail::setBccRecipientList( const std::wstring &bccRecipientList )
{
    bccRecipients_ = SplitEmailAddress(bccRecipientList);
}

void EmailSender::Mail::addAttachment( Attachment attachment )
{
    assert(!attachment.fullPath().empty());
    attachments_.push_back(attachment);
}

static bool CanConvertToLocal8Bit(const std::wstring &src)
{
    if(src.empty())
    {
        return TRUE;
    }
    BOOL bUsedDefaultChar = FALSE;
    int nSizeRequired = WideCharToMultiByte(CP_ACP,WC_NO_BEST_FIT_CHARS,src.c_str(),src.size(),
        0,0,"?",&bUsedDefaultChar);
    if(!nSizeRequired || bUsedDefaultChar)
    {
        return false;
    }
    else
    {
        return true;
    }
}


bool EmailSender::Mail::CanConvertToLocal8Bit()
{
    if(!::CanConvertToLocal8Bit(subject_))
    {
        return false;
    }

    if(!::CanConvertToLocal8Bit(message_))
    {
        return false;
    }

    for(int i = 0; i < attachments_.size(); i++)
    {
        if(!::CanConvertToLocal8Bit(attachments_[i].fullPath()))
        {
            return false;
        }
        if(!::CanConvertToLocal8Bit(attachments_[i].displayName()))
        {
            return false;
        }
    }
    return true;
}


std::shared_ptr<EmailSender> EmailSender::createMapiSender( const std::wstring &mapiClientName,
    HWND hParentWnd, bool showUI, bool useAgent )
{
    return std::shared_ptr<EmailSender>(new MapiEmailSender(mapiClientName,hParentWnd,showUI,useAgent));
}

std::shared_ptr<EmailSender> EmailSender::createSmtpSender( const SmtpAccount &account )
{

	EmailSender *sender = new HelperEmailSender();

    return std::shared_ptr<EmailSender>(sender);
}

bool EmailSender::SmtpAccount::isValid()
{
    if(smtpServer_.empty())
    {
        return false;
    }

    if(smtpPort_ == 0)
    {
        return false;
    }

    if(userName_.empty())
    {
        return false;
    }

    if(password_.empty())
    {
        return false;
    }

    return true;
}

void EmailSender::Attachment::setFullPath( const std::wstring &fullPath )
{
	fullPath_ = fullPath;
}

std::wstring EmailSender::Attachment::fullPath() const
{
	return fullPath_;
}

void EmailSender::Attachment::setDisplayName( const std::wstring &displayName )
{
	displayName_ = displayName;
}

std::wstring EmailSender::Attachment::displayName() const
{
	return displayName_;
}

EmailSender::SmtpAccount::SmtpAccount()
	:smtpPort_(0)
	,securityType_(NormalSecurityType)
{

}

EmailSender::SmtpAccount::~SmtpAccount()
{

}

std::wstring EmailSender::SmtpAccount::smtpServer() const
{
	return smtpServer_;
}

void EmailSender::SmtpAccount::setSmtpServer( std::wstring val )
{
	smtpServer_ = val;
}

unsigned short EmailSender::SmtpAccount::smtpPort() const
{
	return smtpPort_;
}

void EmailSender::SmtpAccount::setSmtpPort( unsigned short val )
{
	smtpPort_ = val;
}

std::wstring EmailSender::SmtpAccount::userName() const
{
	return userName_;
}

void EmailSender::SmtpAccount::setUserName( std::wstring val )
{
	userName_ = val;
}

std::wstring EmailSender::SmtpAccount::password() const
{
	return password_;
}

void EmailSender::SmtpAccount::setPassword( std::wstring val )
{
	password_ = val;
}

std::wstring EmailSender::SmtpAccount::senderMail() const
{
	return senderMail_;
}

void EmailSender::SmtpAccount::setSenderMail( std::wstring val )
{
	senderMail_ = val;
}

EmailSender::SecurityType EmailSender::SmtpAccount::securityType() const
{
	return securityType_;
}

void EmailSender::SmtpAccount::setSecurityType( SecurityType val )
{
	securityType_ = val;
}
