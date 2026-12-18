


































#pragma once

#include "AmdLoginHost.h"




#define WM_APP_AUTH_DONE (WM_APP + 1)


struct CAmdAuthResult
{
    AmdAuthOp nOp;
    BOOL      bOk;
    BOOL      bCreatedAccount;   
    BOOL      bCodeDead;         
    BOOL      bTransport;        
    int       nHttpStatus;
    CString   strCode;           
    CString   strDetail;         
    CString   strEmail;          
    CString   strSecret;         
};

class CAmdAuthTask
{
public:
    CAmdAuthTask(HWND hSink, HWND hChildBusy, AmdAuthOp nOp, UINT nEpoch)
        : m_nRef(1)
        , m_hSink(hSink), m_hChildBusy(hChildBusy)
        , m_nOp(nOp), m_nEpoch(nEpoch), m_bAbandoned(FALSE)
    {
        ::InitializeCriticalSection(&m_cs);
    }

    void AddRef()
    {
        ::InterlockedIncrement(&m_nRef);
    }

    void Release()
    {
        if (::InterlockedDecrement(&m_nRef) == 0)
        {
            delete this;
        }
    }

    
    
    void Abandon()
    {
        ::EnterCriticalSection(&m_cs);
        m_bAbandoned = TRUE;
        m_hSink      = NULL;   
        m_hChildBusy = NULL;
        ::LeaveCriticalSection(&m_cs);
    }

    
    
    void PostResult(CAmdAuthResult* pResult)
    {
        ::EnterCriticalSection(&m_cs);
        HWND hSink = m_bAbandoned ? NULL : m_hSink;
        BOOL bPosted = FALSE;
        if (hSink != NULL)
        {
            bPosted = ::PostMessage(hSink, WM_APP_AUTH_DONE,
                                    (WPARAM)m_nEpoch, (LPARAM)pResult);
        }
        ::LeaveCriticalSection(&m_cs);

        if (!bPosted)
        {
            delete pResult;
        }
    }

    AmdAuthOp GetOp()    const { return m_nOp; }
    UINT      GetEpoch() const { return m_nEpoch; }

    
    
    HWND      GetChildBusy() const { return m_hChildBusy; }

private:
    ~CAmdAuthTask()
    {
        ::DeleteCriticalSection(&m_cs);
    }

    LONG      m_nRef;
    CRITICAL_SECTION m_cs;
    HWND      m_hSink;
    HWND      m_hChildBusy;
    AmdAuthOp m_nOp;
    UINT      m_nEpoch;
    BOOL      m_bAbandoned;   

    CAmdAuthTask(const CAmdAuthTask&);
    CAmdAuthTask& operator=(const CAmdAuthTask&);
};


struct CAmdAuthJob
{
    CAmdAuthTask* pTask;     
    AmdAuthOp     nOp;
    CString       strEmail;
    CString       strSecret;
};
