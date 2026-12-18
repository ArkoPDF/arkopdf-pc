#include "CUiConfigState.h"

namespace
{


CStringArray g_arrNames;      
CStringArray g_arrHomeParts;  
CStringArray g_arrSidebarOpen;
int          g_nSidebarExpanded = CUiConfigState::SIDEBAR_UNCHANGED;
BOOL         g_bFileGroupRight = FALSE;   
BOOL         g_bMainRowHidden = FALSE;    
BOOL         g_bUserRowHidden = FALSE;    
BOOL         g_bViewToolbarHidden = FALSE; 
BOOL         g_bPageBarHidden = FALSE;     
BOOL         g_bZoomHidden = FALSE;        
int          g_nPageMode = 0;              
int          g_nPageZoom = 0;              
int          g_nAiPanelOpen = CUiConfigState::AI_PANEL_UNCHANGED; 
double       g_dAiPanelWidthRatio = 0.0;   
BOOL         g_bContextMenuAnnotateFirst = FALSE; 
CStringArray g_arrContextMenuButtons;             
BOOL         g_bHasContextMenuItems = FALSE;      
CStringArray g_arrContextMenuItems;               






BOOL IsTitlebarRedLineName(const CString& cs)
{
    return cs == _T("ID_TITLEBAR_MORESETTINGS")
        || cs == _T("ID_TITLEBAR_BUYNOW")
        || cs == _T("ID_TITLESYSBAR_ACCOUNT");
}

BOOL Contains(const CStringArray& arr, LPCTSTR pszName)
{
    if (pszName == NULL)
    {
        return FALSE;
    }
    for (INT_PTR i = 0; i < arr.GetSize(); i++)
    {
        if (arr.GetAt(i).CompareNoCase(pszName) == 0)
        {
            return TRUE;
        }
    }
    return FALSE;
}

} 

void CUiConfigState::Set(const CStringArray& arrNames, const CStringArray& arrHomeParts,
                         const CStringArray& arrSidebarOpen, int nSidebarExpanded)
{
    g_arrNames.RemoveAll();
    for (INT_PTR i = 0; i < arrNames.GetSize(); ++i)
    {
        if (IsTitlebarRedLineName(arrNames.GetAt(i)))
        {
            TRACE(_T("[ui-config] titlebar red-line ignored: %s\n"), (LPCTSTR)arrNames.GetAt(i));
            continue;
        }
        g_arrNames.Add(arrNames.GetAt(i));
    }
    g_arrHomeParts.RemoveAll();
    g_arrHomeParts.Copy(arrHomeParts);
    g_arrSidebarOpen.RemoveAll();
    g_arrSidebarOpen.Copy(arrSidebarOpen);
    g_nSidebarExpanded = nSidebarExpanded;
}

void CUiConfigState::Reset()
{
    g_arrNames.RemoveAll();
    g_arrHomeParts.RemoveAll();
    
    g_arrSidebarOpen.RemoveAll();
    g_nSidebarExpanded = SIDEBAR_UNCHANGED;
    
    g_bFileGroupRight = FALSE;
    g_bMainRowHidden = FALSE;
    g_bUserRowHidden = FALSE;
    g_bViewToolbarHidden = FALSE;
    g_bPageBarHidden = FALSE;
    g_bZoomHidden = FALSE;
    g_nPageMode = 0;
    g_nPageZoom = 0;
    
    g_nAiPanelOpen = AI_PANEL_UNCHANGED;
    g_dAiPanelWidthRatio = 0.0;
    g_bContextMenuAnnotateFirst = FALSE;
    g_arrContextMenuButtons.RemoveAll();
    g_bHasContextMenuItems = FALSE;
    g_arrContextMenuItems.RemoveAll();
}

BOOL CUiConfigState::IsNameHidden(LPCTSTR pszName)
{
    return Contains(g_arrNames, pszName);
}

BOOL CUiConfigState::IsNameHiddenA(LPCSTR pszName)
{
    if (pszName == NULL)
    {
        return FALSE;
    }
    for (INT_PTR i = 0; i < g_arrNames.GetSize(); i++)
    {
        
        
        CStringA strA(g_arrNames.GetAt(i));
        if (_stricmp((LPCSTR)strA, pszName) == 0)
        {
            return TRUE;
        }
    }
    return FALSE;
}

BOOL CUiConfigState::IsHomePartHidden(LPCTSTR pszName)
{
    return Contains(g_arrHomeParts, pszName);
}

BOOL CUiConfigState::HasAny()
{
    return g_arrNames.GetSize() > 0 || g_arrHomeParts.GetSize() > 0;
}

const CStringArray& CUiConfigState::Names()
{
    return g_arrNames;
}

const CStringArray& CUiConfigState::SidebarDefaultOpen()
{
    return g_arrSidebarOpen;
}

int CUiConfigState::SidebarExpanded()
{
    return g_nSidebarExpanded;
}

BOOL CUiConfigState::HasSidebarConfig()
{
    
    
    return g_arrSidebarOpen.GetSize() > 0 || g_nSidebarExpanded == SIDEBAR_COLLAPSE;
}

void CUiConfigState::SetFileGroupRight(BOOL b)
{
    g_bFileGroupRight = b;
}

BOOL CUiConfigState::FileGroupRight()
{
    return g_bFileGroupRight;
}

void CUiConfigState::SetRowVisibility(BOOL bMainHidden, BOOL bUserHidden)
{
    g_bMainRowHidden = bMainHidden;
    g_bUserRowHidden = bUserHidden;
}

BOOL CUiConfigState::MainRowHidden()
{
    return g_bMainRowHidden;
}

BOOL CUiConfigState::UserRowHidden()
{
    return g_bUserRowHidden;
}

void CUiConfigState::SetViewToolbarHidden(BOOL b)
{
    g_bViewToolbarHidden = b;
}

BOOL CUiConfigState::ViewToolbarHidden()
{
    return g_bViewToolbarHidden;
}

void CUiConfigState::SetPageBarHidden(BOOL b)
{
    g_bPageBarHidden = b;
}

BOOL CUiConfigState::PageBarHidden()
{
    return g_bPageBarHidden;
}

void CUiConfigState::SetZoomHidden(BOOL b)
{
    g_bZoomHidden = b;
}

BOOL CUiConfigState::ZoomHidden()
{
    return g_bZoomHidden;
}

void CUiConfigState::SetPageMode(int n)
{
    g_nPageMode = n;
}

int CUiConfigState::PageMode()
{
    return g_nPageMode;
}

void CUiConfigState::SetPageZoom(int n)
{
    g_nPageZoom = n;
}

int CUiConfigState::PageZoom()
{
    return g_nPageZoom;
}

void CUiConfigState::SetAiPanel(int nOpen, double dWidthRatio)
{
    g_nAiPanelOpen = nOpen;
    g_dAiPanelWidthRatio = (dWidthRatio > 0.0) ? dWidthRatio : 0.0;
}

int CUiConfigState::AiPanelOpen()
{
    return g_nAiPanelOpen;
}

double CUiConfigState::AiPanelWidthRatio()
{
    return g_dAiPanelWidthRatio;
}

void CUiConfigState::SetContextMenu(BOOL bAnnotateFirst, const CStringArray& arrButtons)
{
    g_bContextMenuAnnotateFirst = bAnnotateFirst;
    g_arrContextMenuButtons.RemoveAll();
    g_arrContextMenuButtons.Copy(arrButtons);
}

BOOL CUiConfigState::ContextMenuAnnotateFirst()
{
    return g_bContextMenuAnnotateFirst;
}

const CStringArray& CUiConfigState::ContextMenuButtons()
{
    return g_arrContextMenuButtons;
}

void CUiConfigState::SetContextMenuItems(BOOL bHas, const CStringArray& arrItems)
{
    g_bHasContextMenuItems = bHas;
    g_arrContextMenuItems.RemoveAll();
    if (bHas) {
        g_arrContextMenuItems.Copy(arrItems);
    }
}

BOOL CUiConfigState::HasContextMenuItems()
{
    return g_bHasContextMenuItems;
}

const CStringArray& CUiConfigState::ContextMenuItems()
{
    return g_arrContextMenuItems;
}
