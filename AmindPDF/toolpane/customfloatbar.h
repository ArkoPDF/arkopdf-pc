

























#pragma once

#include <afxwin.h>

namespace amdcustomfloatbar
{
    
    void ApplyFromConfigBody(const CStringA& aBody);

    
    void Reset();

    
    void Destroy();

    
    BOOL IsShowing();

    



    void SyncToMainFrame();

    void OnAppActivated();
    void OnAppDeactivated();
    void SetShadowSuspended(BOOL b);
    void SetRedrawSuspended(BOOL b);

    
    BOOL IsEnabled();

    
    BOOL IsDismissed();

    
    void SetDismissed(BOOL b);

    



    CRect BlockerRect();

    




    int BlockerRects(CRect* pOut, int nMax);
}
