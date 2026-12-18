#include "pch.h"
#include "Amd_emailsettings.h"

EmailSetting::EmailSetting()
    :sendMethod_(DefaultEmailClient_SendMethod)
    ,showUI_(true)
{
    Load();
    
}

EmailSetting::SendMethod EmailSetting::GetSendMethod() const
{
    return sendMethod_;
}

CString EmailSetting::GetSelectedEmailClient() const
{
    return selectedEmailClient_;
}

void EmailSetting::SetSendMethod( SendMethod sendMethod )
{
    sendMethod_ = sendMethod;
}

void EmailSetting::SetSelectedEmailClient( CString emailClient )
{
    selectedEmailClient_ = emailClient;
}

void EmailSetting::Save()
{
    
}

void EmailSetting::Load()
{
    
	
    sendMethod_ = DefaultEmailClient_SendMethod;

    if(selectedEmailClient_.IsEmpty())
    {
        selectedEmailClient_ = TryGetSystemDefaultMapiClient().c_str();
    }
	 
    selectedSmtpAccount_ = L"";

	showUI_ = 1;

	







































}

bool EmailSetting::GetShowUI() const
{
    return showUI_;
}

void EmailSetting::SetShowUI( bool show )
{
    showUI_ = show;
}

int EmailSetting::GetSmtpAccountCount() const
{
    return smtpAccounts_.size();
}

EmailSender::SmtpAccount EmailSetting::GetSmtpAccount( int index )
{
    assert(index >= 0 && index < smtpAccounts_.size());
    return smtpAccounts_[index];
}

EmailSender::SmtpAccount EmailSetting::GetSmtpAccount( const CString &emailAddress )
{
    for(int i = 0; i < smtpAccounts_.size(); i++)
    {
        if(smtpAccounts_[i].userName() == (LPCWSTR)emailAddress)
        {
            return smtpAccounts_[i];
        }
    }
    
    EmailSender::SmtpAccount account;
    return account;
}

void EmailSetting::AddSmtpAccount( EmailSender::SmtpAccount account )
{
    bool alreadyExists = false;
    for(int i = 0; i < smtpAccounts_.size(); i++)
    {
        if(smtpAccounts_[i].userName() == account.userName())
        {
            alreadyExists = true;
            break;
        }
    }

    if(!alreadyExists)
    {
        smtpAccounts_.push_back(account);
    }

    if(smtpAccounts_.size() == 1)
    {
        selectedSmtpAccount_ = smtpAccounts_[0].userName().c_str();
    }
    
}

void EmailSetting::ModifySmtpAccount(EmailSender::SmtpAccount account )
{
    for(int i = 0; i < smtpAccounts_.size(); i++)
    {
        if(smtpAccounts_[i].userName() == account.userName())
        {
            
            smtpAccounts_[i] = account;
        }
    }
}

void EmailSetting::DeleteSmtpAccount( const CString &emailAddress )
{
    for(int i = 0; i < smtpAccounts_.size(); i++)
    {
        if(smtpAccounts_[i].userName() == (LPCWSTR)emailAddress)
        {
            
            smtpAccounts_.erase(smtpAccounts_.begin()+i);
        }
    }
    if(emailAddress == selectedSmtpAccount_
        && !smtpAccounts_.empty())
    {
        selectedSmtpAccount_ = smtpAccounts_[0].userName().c_str();
    }
}

CString EmailSetting::GetSelectedSmtpAccountName()
{
    return selectedSmtpAccount_;
}

EmailSender::SmtpAccount EmailSetting::GetSelectedSmtpAccount()
{
    for(int i = 0; i < smtpAccounts_.size(); i++)
    {
        if(smtpAccounts_[i].userName() == (LPCWSTR)selectedSmtpAccount_)
        {
            return smtpAccounts_[i];
        }
    }

    EmailSender::SmtpAccount account;
    return account;
}

void EmailSetting::SelectSmtpAccount( const CString &accountName )
{
    for(int i = 0; i < smtpAccounts_.size(); i++)
    {
        if(smtpAccounts_[i].userName() == (LPCWSTR)accountName)
        {
            selectedSmtpAccount_ = accountName;
            break;
        }
    }
}

