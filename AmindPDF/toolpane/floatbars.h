



















#pragma once

#include <afxwin.h>

class CAmdEdt_Menu;

class CMainToolbar;   

namespace amdfloatbars
{













#define IDM_FLOATBAR_TOGGLE_FILE   34892
#define IDM_FLOATBAR_TOGGLE_ZOOM   34893
#define IDM_FLOATBAR_TOGGLE_TAB    34894
#define IDM_FLOATBAR_TOGGLE_CUSTOM 34895   















#define WM_FLOATBARS_SYNC          (WM_APP + 77)













































void AppendMenuItems(CAmdEdt_Menu& menu);






BOOL HandleMenuCommand(UINT uCmd);


































void ApplyDefaultLayout();
















enum {
	FLOAT_ROW_ALL       = 0,   
	FLOAT_ROW_FILE_DOWN = 1,   
	FLOAT_ROW_BAR_ONLY  = 2,   
};


























int AutoFloatSideReserve(int nTier);










void AutoFloatRowUsage(int nTier, int& nLeftNeed, int& nRightNeed);











void SetLayoutTier(int nTier);
int  LayoutTier();







void SetFileBarCompact(BOOL b);
BOOL IsFileBarCompact();















CRect FitMainToolbar(CMainToolbar* pBar, const CRect& rcView);


void ApplyHiddenNamesToFileBar(const CStringArray& arrNames);








void RefitActiveToolbar();








void DetachFromView(HWND hViewRoot);


void ApplyFromConfigBody(const CStringA& aBody);


void Reset();


void Destroy();







void SyncToMainFrame();








void OnAppDeactivated();
void OnAppActivated();












void SetShadowSuspended(BOOL b);








void SetRedrawSuspended(BOOL b);








int BuiltinBlockerRects(CRect* pOut, int nMax);

}   
