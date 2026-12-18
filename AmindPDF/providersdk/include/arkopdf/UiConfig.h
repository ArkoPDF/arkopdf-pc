#pragma once

#include <afxwin.h>
#include <afxtempl.h>








struct AmdUiConfigLayout
{
    CStringArray names;          
    CStringArray homeParts;      
    CStringArray sidebarOpen;    
    int          sidebarExpanded;
    BOOL         fileGroupRight;
    BOOL         mainRowHidden;
    BOOL         userRowHidden;
    BOOL         viewToolbarHidden;
    BOOL         pageBarHidden;
    
    BOOL         zoomHidden;

    BOOL         hasTheme;
    CString      themeMode;      
    CString      themeAccent;    

    
    CString      viewBackground;
    



    CString      pageMode;
    
    CString      pageZoom;

    



    int          aiPanelOpen;
    
    double       aiPanelWidthRatio;
    
    BOOL         contextMenuAnnotateFirst;
    
    CStringArray contextMenuButtons;
    







    BOOL         hasContextMenuItems;
    CStringArray contextMenuItems;

    






    int          revision;

    AmdUiConfigLayout()
        : sidebarExpanded(0)
        , fileGroupRight(FALSE)
        , mainRowHidden(FALSE)
        , userRowHidden(FALSE)
        , viewToolbarHidden(FALSE)
        , pageBarHidden(FALSE)
        , zoomHidden(FALSE)
        , hasTheme(FALSE)
        , aiPanelOpen(0)
        , aiPanelWidthRatio(0.0)
        , contextMenuAnnotateFirst(FALSE)
        , hasContextMenuItems(FALSE)
        , revision(-1)
    {
    }
};


BOOL AmdParseUiConfig(const CStringA& aBody, AmdUiConfigLayout& out);






BOOL AmdParseHiddenUiButtons(const CStringA& aBody,
                             CStringArray& arrNames,
                             CStringArray* pArrHomeParts,
                             CStringArray* pArrSidebarOpen,
                             int* pnSidebarExpanded,
                             BOOL* pbFileGroupRight);


CString AmdMapToSiteLocale(LPCTSTR pszAppLanguage);
