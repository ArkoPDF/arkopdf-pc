






















#pragma once

#include <afxwin.h>
#include <afxtempl.h>













enum HomeRow
{
    HOME_ROW_OPEN_CREATE = 0,   
    HOME_ROW_QUICK_TOOLS,       
    HOME_ROW_FILE_LIST,         
    HOME_ROW_COUNT
};












enum { HOME_QUICK_COUNT = 7 };

enum { HOME_TAB_COUNT = 3 };

enum { HOME_OPENCREATE_COUNT = 2 };












struct HomeLayout
{
    
    CRect rcOpenBtn;        
    CRect rcOpenBtnImg;
    CRect rcCreateBtn;      
    CRect rcCreateBtnImg;

    
    CRect rcQuickAccess;    
    CRect rcQuickBtn[HOME_QUICK_COUNT];

    
    CRect rcAllFile;        
    CRect rcTab[HOME_TAB_COUNT];   
    CRect rcListRefresh;    
    CRect rcListItemMode;
    CRect rcListIconMode;
    CRect rcListClear;

    
    int nListLeft;
    int nListTop;
    int nListItemWidth;

    
    
    
    
    
    
    
    
    
    
    
    
    CRect rcQuickPanel;   
    CRect rcFilesPanel;   

    
    int nQuickIconWidth;
    int nQuickIconTextSpace;
    int nQuickTextIconSpace;
    int nCreateBtnPlusIconWidth;
    int nMinOpenBtnWidth;
    int nMinQuickBtnWidth;
    int nMinListItemWidth;

    
    int nContentWidth;

    
    float fScale;
};

























struct HomeMetrics
{
    int nTopGap;      
    int nTitleH;      
    int nVSpaceTitle; 
    int nMargin;      
    int nCardH;       
    int nHalfGap;     
    
    
    
    int nQuickW;
    int nQuickH;      
    int nQuickSpaceH; 
    int nQuickSpaceV; 
    int nBlockSpace;  
    int nTabW;        
    int nTabH;        
    int nTabSpace;    
    int nListGapTop;  
    int nListItemW;   
    
    
    
    int nPanelPad;
};


const HomeMetrics& DefaultHomeMetrics();





namespace HomeLayoutBuilder
{
    







    float DpiScaleFor(HWND hWnd);

    












    void Build(const CSize& szClient,
               float fScale,
               const HomeMetrics& metrics,
               const CStringArray& arrHiddenRows,
               const CStringArray& arrHiddenNames,
               HomeLayout& out);

    
    BOOL IsHidden(const CStringArray& arr, LPCTSTR pszName);

    
    LPCTSTR QuickItemName(int iSlot);

    







    LPCTSTR TabName(int iTab);
}
