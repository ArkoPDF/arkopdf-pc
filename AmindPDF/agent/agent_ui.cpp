#include "pch.h"
#include "agent_ui.h"
#include "agent_text.h"

#include <atomic>

namespace
{
std::atomic<HWND> s_hwnd(NULL);

struct UiJob
{
    std::function<bool(CString&)> fn;
    bool ok;
    CString err;
    HANDLE done;

    UiJob() : ok(false), done(NULL) {}
};

bool _IsUiThread()
{
    CWinThread* pApp = AfxGetApp();
    if (pApp == NULL)
        return false;
    return GetCurrentThreadId() == pApp->m_nThreadID;
}
} 

namespace AgentUiDispatch
{

void SetWindow(HWND hwnd)
{
    s_hwnd.store(hwnd);
}

void ClearWindow()
{
    s_hwnd.store(NULL);
}

bool HasWindow()
{
    HWND hwnd = s_hwnd.load();
    return hwnd != NULL && ::IsWindow(hwnd) != FALSE;
}

bool Run(const std::function<bool(CString&)>& fn, CString& csErrorMsg)
{
    csErrorMsg.Empty();
    if (!fn)
        return true;

    if (_IsUiThread())
        return fn(csErrorMsg);

    HWND hwnd = s_hwnd.load();
    if (hwnd == NULL || ::IsWindow(hwnd) == FALSE)
    {
        csErrorMsg = AGENT_TXT(L"UI 线程不可用，无法执行文档操作。",
                               L"The UI thread is not available; the document operation cannot run.");
        return false;
    }

    UiJob job;
    job.fn = fn;
    job.done = ::CreateEventW(NULL, TRUE, FALSE, NULL);
    if (job.done == NULL)
    {
        csErrorMsg = AGENT_TXT(L"无法创建同步事件。", L"Could not create a synchronization event.");
        return false;
    }

    if (!::PostMessageW(hwnd, WM_AGENT_RUN_UI, 0, (LPARAM)&job))
    {
        ::CloseHandle(job.done);
        csErrorMsg = AGENT_TXT(L"无法切换到 UI 线程。", L"Could not switch to the UI thread.");
        return false;
    }

    const DWORD dwStart = ::GetTickCount();
    bool bTimedOut = false;
    while (true)
    {
        const DWORD r = ::WaitForSingleObject(job.done, 500);
        if (r == WAIT_OBJECT_0)
            break;

        if (::IsWindow(hwnd) == FALSE)
        {
            ::CloseHandle(job.done);
            csErrorMsg = AGENT_TXT(L"对话框已关闭，文档操作已取消。",
                                   L"The dialog was closed; the document operation was cancelled.");
            return false;
        }

        if (::GetTickCount() - dwStart > 300000)
        {
            bTimedOut = true;
            break;
        }
    }

    if (bTimedOut)
    {
        ::CloseHandle(job.done);
        csErrorMsg = AGENT_TXT(L"文档操作超时。", L"The document operation timed out.");
        return false;
    }

    const bool bOk = job.ok;
    csErrorMsg = job.err;
    ::CloseHandle(job.done);
    return bOk;
}

void HandleMessage(LPARAM lParam)
{
    UiJob* pJob = (UiJob*)lParam;
    if (pJob == NULL)
        return;

    CString csErr;
    bool bOk = false;
    try
    {
        bOk = pJob->fn(csErr);
    }
    catch (CException* e)
    {
        if (e != NULL)
        {
            TCHAR szMsg[512] = { 0 };
            e->GetErrorMessage(szMsg, 512);
            csErr = szMsg;
            e->Delete();
        }
        else
        {
            csErr = AGENT_TXT(L"UI 线程执行文档操作失败。", L"Document operation failed on the UI thread.");
        }
    }
    catch (...)
    {
        csErr = AGENT_TXT(L"UI 线程执行文档操作失败。", L"Document operation failed on the UI thread.");
    }

    pJob->ok = bOk;
    pJob->err = csErr;
    ::SetEvent(pJob->done);
}

} 
