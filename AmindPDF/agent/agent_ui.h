#pragma once

#include <functional>

#include "agent_tool.h"


#define WM_AGENT_RUN_UI (WM_APP + 10)








namespace AgentUiDispatch
{
    void SetWindow(HWND hwnd);
    void ClearWindow();
    bool HasWindow();

    
    bool Run(const std::function<bool(CString&)>& fn, CString& csErrorMsg);

    
    void HandleMessage(LPARAM lParam);
}
