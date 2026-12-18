


















#pragma once

#include <afxwin.h>

namespace amdfloat { class CBar; }   

namespace amdfilebar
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










void OnAppDeactivated();


void OnAppActivated();


void ShowFileMenu(int x_screen, int y_screen);











void SetCompact(BOOL b);
BOOL IsCompact();







void ApplyHiddenNames(const CStringArray& arrNames);

}   
