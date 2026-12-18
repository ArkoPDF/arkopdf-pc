


























#pragma once

#include <afxwin.h>


enum AmdAuthOp
{
    kAmdAuthRequestCode = 1,   
    kAmdAuthVerifyCode,        
    kAmdAuthLoginPwd           
};





#define WM_APP_AUTH_BUSY_END (WM_APP + 2)

class CAmdLoginHost
{
public:
    virtual ~CAmdLoginHost() {}

    
    virtual void OnVCodeBack() = 0;
    virtual void OnPwdBack() = 0;
    virtual void GotoPwdUI() = 0;
    virtual void GotoVCode() = 0;
    virtual void OnLoginSucess() = 0;
    virtual void OnLoginSucess_Pwd() = 0;
    virtual void OnLoginFail() = 0;
    virtual void OnBindPhoneSuccess() = 0;

    
    
    
    
    
    
    
    
    
    
    
    
    
    
    virtual BOOL BeginLogin(AmdAuthOp nOp, CWnd* pChildBusy,
                            const CString& csAccount,
                            const CString& csSecret) = 0;
};
