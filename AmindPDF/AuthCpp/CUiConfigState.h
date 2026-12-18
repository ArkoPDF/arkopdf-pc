














#pragma once

#include <afxwin.h>
#include <afxtempl.h>

class CUiConfigState
{
public:
    
    
    
    
    
    
    
    enum {
        SIDEBAR_COLLAPSE = -1,
        SIDEBAR_UNCHANGED = 0,
        SIDEBAR_EXPAND = 1,
    };

    
    static void Set(const CStringArray& arrNames, const CStringArray& arrHomeParts,
                    const CStringArray& arrSidebarOpen, int nSidebarExpanded);

    
    
    static void Reset();

    
    static BOOL IsNameHidden(LPCTSTR pszName);

    
    
    
    
    
    
    static BOOL IsNameHiddenA(LPCSTR pszName);

    
    static BOOL IsHomePartHidden(LPCTSTR pszName);

    static BOOL HasAny();

    
    
    
    static const CStringArray& Names();

    
    
    
    static const CStringArray& SidebarDefaultOpen();

    
    static int SidebarExpanded();

    
    
    static BOOL HasSidebarConfig();

    
    
    
    
    
    
    
    
    
    static void SetFileGroupRight(BOOL b);
    static BOOL FileGroupRight();

    
    
    
    static void SetRowVisibility(BOOL bMainHidden, BOOL bUserHidden);
    static BOOL MainRowHidden();
    static BOOL UserRowHidden();

    static void SetViewToolbarHidden(BOOL b);
    static BOOL ViewToolbarHidden();

    static void SetPageBarHidden(BOOL b);
    static BOOL PageBarHidden();

    



    static void SetZoomHidden(BOOL b);
    static BOOL ZoomHidden();

    




    static void SetPageMode(int n);
    static int PageMode();

    



    static void SetPageZoom(int n);
    static int PageZoom();

    
    
    
    
    enum {
        AI_PANEL_COLLAPSE = -1,
        AI_PANEL_UNCHANGED = 0,
        AI_PANEL_OPEN = 1,
    };
    static void SetAiPanel(int nOpen, double dWidthRatio);
    static int AiPanelOpen();
    
    static double AiPanelWidthRatio();

    
    
    
    
    
    static void SetContextMenu(BOOL bAnnotateFirst, const CStringArray& arrButtons);
    static BOOL ContextMenuAnnotateFirst();
    static const CStringArray& ContextMenuButtons();

    





    static void SetContextMenuItems(BOOL bHas, const CStringArray& arrItems);
    static BOOL HasContextMenuItems();
    static const CStringArray& ContextMenuItems();

private:
    CUiConfigState();
};
