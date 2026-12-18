
#pragma once
#include "Amd_emailutil.h"
#include "Amd_emailsender.h"

static const wchar_t *REG_SECTION_EMAIL_SETTING = L"Preferences\\EmailSettings";
static const wchar_t *REG_EMAIL_SETTING_SEND_METHOD = L"nSendMethod";
static const wchar_t *REG_EMAIL_SETTING_SELECTED_EMAIL_CLIENT = L"csSelectedEmailClient";
static const wchar_t *REG_EMAIL_SETTING_SELECTED_SMTP_ACCOUNT = L"csSelectedSmtpAccount";
static const wchar_t *REG_EMAIL_SETTING_SHOW_UI = L"bShowUI";
static const wchar_t *REG_SECTION_EMAIL_SETTING_SMTP_ACCOUNTS = L"Preferences\\EmailSettings\\SmtpAccounts";
static const wchar_t *REG_EMAIL_SETTING_SMTP_ACCOUNTS_EMAIL_ADDRESS = L"csEmailAddress";
static const wchar_t *REG_EMAIL_SETTING_SMTP_ACCOUNTS_PASSWORD = L"csPassword";
static const wchar_t *REG_EMAIL_SETTING_SMTP_ACCOUNTS_SMTP_SERVER = L"csSmtpServer";
static const wchar_t *REG_EMAIL_SETTING_SMTP_ACCOUNTS_SMTP_PORT = L"csSmtpPort";
static const wchar_t *REG_EMAIL_SETTING_SMTP_ACCOUNTS_SECURITY = L"csSecurity";


class EmailSetting
{
public:
    enum SendMethod
    {
        DefaultEmailClient_SendMethod = 0,
        SelectedEmailClient_SendMethod = 1,
        SmtpAccount_SendMethod = 2,
    };

    EmailSetting();

    
    


    SendMethod GetSendMethod() const;
    
    void SetSendMethod(SendMethod sendMethod);
    CString GetSelectedEmailClient() const;
    void SetSelectedEmailClient(CString emailClient);
    bool GetShowUI() const;
    void SetShowUI(bool show);

    EmailSender::SmtpAccount GetSmtpAccount(const CString &emailAddress);
    void AddSmtpAccount(EmailSender::SmtpAccount account);
    void ModifySmtpAccount(EmailSender::SmtpAccount account);
    
    


    void DeleteSmtpAccount(const CString &emailAddress);
    
    int GetSmtpAccountCount() const;
    EmailSender::SmtpAccount GetSmtpAccount(int index);
    EmailSender::SmtpAccount GetSelectedSmtpAccount();
    CString GetSelectedSmtpAccountName();
    void SelectSmtpAccount(const CString &accountName);

    
    
    void Save();
    
    void Load();
private:
    EmailSetting(const EmailSetting &);
    EmailSetting &operator = (const EmailSetting &);
    SendMethod sendMethod_;
    CString selectedEmailClient_;
    CString selectedSmtpAccount_;
    bool showUI_;
   std::vector<EmailSender::SmtpAccount> smtpAccounts_;
};