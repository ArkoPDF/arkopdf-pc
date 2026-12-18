#pragma once
#define WIN32_LEAN_AND_MEAN
#include "windows.h"
#include <string>
#include <vector>
#include <memory>
#include <cassert>
#include "Amd_emailerros.h"









class EmailSender
{
public:
	


    enum SecurityType
    {
        SSLSecurityType,  
        TLSSecurityType,    
        NormalSecurityType,
    };

    


    class Attachment
    {
    public:
        


        void setFullPath(const std::wstring &fullPath);
        

     
        std::wstring fullPath() const;
		




        void setDisplayName(const std::wstring &displayName);
		


        std::wstring displayName() const;
    private:
        std::wstring fullPath_;
        std::wstring displayName_;
    };

	


    class Mail
    {
    public:
        void setSubject(const std::wstring &subject);
        std::wstring subject() const;
        void setMessage(const std::wstring &message);
        std::wstring message() const;

        void setToRecipientList(const std::wstring &toRecipientList);
        std::wstring toRecipientList() const;
        int toRecipientCount() const;
        std::wstring toRecipient(int index) const;

        void setCcRecipientList(const std::wstring &ccRecipientList);
        std::wstring ccRecipientList() const;
        int ccRecipientCount() const;
        std::wstring ccRecipient(int index) const;

        void setBccRecipientList(const std::wstring &bccRecipientList);
        std::wstring bccRecipientList() const;
        int bccRecipientCount() const;
        std::wstring bccRecipient(int index) const;

        int totalRecipientCount() const;

        void addAttachment(Attachment attachment);
        Attachment attachment(int index);
        int attachmentCount() const;

        
        


        bool CanConvertToLocal8Bit();

    private:
        std::wstring subject_;
        std::wstring message_;
        std::vector<std::wstring> toRecipients_;
        std::vector<std::wstring> ccRecipients_;
        std::vector<std::wstring> bccRecipients_;
        std::vector<Attachment> attachments_;
    };

    


    class SmtpAccount
    {
    public:
        SmtpAccount();

        virtual ~SmtpAccount();
        std::wstring smtpServer() const;
        void setSmtpServer(std::wstring val);
        unsigned short smtpPort() const;
        void setSmtpPort(unsigned short val);
        std::wstring userName() const;
        void setUserName(std::wstring val);
        std::wstring password() const;
        void setPassword(std::wstring val);
        std::wstring senderMail() const;
        void setSenderMail(std::wstring val);
        SecurityType securityType() const;
        void setSecurityType(SecurityType val);
        bool isValid();
    private:
        std::wstring smtpServer_;
        unsigned short smtpPort_;
        std::wstring userName_;
        std::wstring password_;
        
        std::wstring senderMail_;
        SecurityType securityType_;

    };

	




    class EventHandler
    {
    public:
        virtual ~EventHandler(){}

        



        virtual void OnSendBegin(){}

        




        virtual void OnSendFinished(EmailResult result) {}

        




        virtual void OnSendMailProgress(float nProgress) {}

        



        virtual void OnSendMailAborted() {}
		








        virtual void OnSendMailNotify(const wchar_t *event) {}
    };

    static std::shared_ptr<EmailSender> createMapiSender(
        const std::wstring &mapiClientName, HWND hParentWnd, bool showUI, bool useAgent);

    static std::shared_ptr<EmailSender> createSmtpSender(
        const SmtpAccount &account
        );
	


    virtual void AddEventHandler(EventHandler *handler) = 0;
    virtual void RemoveEventHandler(EventHandler *handler) = 0;
    virtual void RemoveAllEventHandler() = 0;

    virtual void SetMail(Mail mail) = 0;

    virtual EmailResult Send() = 0;
    virtual void AsyncSend() = 0;

    
    virtual void Abort() = 0;

    
    virtual bool IsWorking() = 0;
protected:
    EmailSender() {}
	


	virtual void NotifySendBegin() = 0;
	




	virtual void NotifySendFinished(EmailResult result) = 0;
	




	virtual void NotifySendProgress(float progress) = 0;
	




	virtual void NotifySendNotify(const wchar_t *event) = 0;
	


	virtual void NotifySendAborted() = 0;
private:
    EmailSender(const EmailSender &sender);
    EmailSender &operator = (const EmailSender &sender);
};

class HelperEmailSender : public EmailSender, public std::enable_shared_from_this<HelperEmailSender>
{
public:
    struct ThreadParam
    {
        std::shared_ptr<HelperEmailSender> sender;
    };
    HelperEmailSender()
        :hThread_(NULL)
        ,working_(0)
		,isAborting_(false)
    {

    }
    ~HelperEmailSender();

    virtual void SetMail(Mail mail);
    
    



    virtual void AddEventHandler(EventHandler *handler);
    virtual void RemoveEventHandler(EventHandler *handler);
    virtual void RemoveAllEventHandler();
    virtual EmailResult Send();
    virtual void AsyncSend();

    virtual void Abort();
    virtual bool IsWorking();
protected:
	




    virtual EmailResult SendImpl();
	




virtual bool IsAborting();

    virtual void NotifySendBegin();
    virtual void NotifySendFinished(EmailResult result);
    virtual void NotifySendProgress(float progress);
    virtual void NotifySendNotify(const wchar_t *event);
    virtual void NotifySendAborted();
protected:
    EmailSender::Mail mail_;
private:
    static unsigned __stdcall SendRoutine(void *p);

    std::vector<EventHandler *> eventHandlers_;
    HANDLE hThread_;
    volatile long working_;  
	volatile long isAborting_;  
};



