





























#pragma once

#include <afxwin.h>

namespace amdfloat { class CBar; }   

namespace amdtabbar
{






void ApplyFromConfigBody(const CStringA& aBody);


void Reset();


BOOL IsShowing();


BOOL IsEnabled();


BOOL IsDismissed();


void SetDismissed(BOOL b);


void Destroy();





void SetShadowSuspended(BOOL b);




void SetRedrawSuspended(BOOL b);




amdfloat::CBar* Bar();









void SyncToMainFrame();









void RefreshIfShowing();


void OnAppDeactivated();


void OnAppActivated();

}   
