#include "pch.h"
#include "homepage_layout.h"
#include "resource.h"      

#include <math.h>









namespace
{































const int kCardDesignW = 572;    
const int kOpenImgDX   = 287;
const int kOpenImgDY   = 6;
const int kOpenImgW    = 120;
const int kOpenImgH    = 106;
const int kCreateImgDX = 497;    
const int kCreateImgDY = 20;
const int kCreateImgW  = 62;
const int kCreateImgH  = 62;

const int kCreatePlusW = 62;
const int kMinOpenW    = 190;    
const int kMinQuickW   = 91;     
const int kMinListItemW= 580;    
const int kQuickIconW  = 32;
const int kQuickIconTextSpace = 8;   
const int kQuickTextIconSpace = 12;  
const int kListBtnW    = 28;     
const int kListBtnSpace= 12;

int Scale(int v, float fScale)
{
    return (int)floor(v * fScale + 0.5f);
}


float CardRatio(int nCardW, float fScale)
{
    const int nDesignW = Scale(kCardDesignW, fScale);
    return (nDesignW > 0) ? ((float)nCardW / (float)nDesignW) : 1.0f;
}


CRect IconRectProportional(const CRect& rcCard, int nDx, int nDy, int nW, int nH,
                           float fRatio, float fScale)
{
    const int left = rcCard.left + (int)(Scale(nDx, fScale) * fRatio + 0.5f);
    const int top  = rcCard.top  + Scale(nDy, fScale);
    const int w    = (int)(Scale(nW, fScale) * fRatio + 0.5f);
    const int h    = (int)(Scale(nH, fScale) * fRatio + 0.5f);
    return CRect(left, top, left + max(w, 1), top + max(h, 1));
}

} 

const HomeMetrics& DefaultHomeMetrics()
{
    static const HomeMetrics s_default =
    {
         60,
         27,
         24,
         32,     
         94,
         12,
         182,
         68,
         12,
         24,     
         82,     
         96,
         28,
         12,
         8,
         1160,
         32,     
    };
    return s_default;
}





namespace
{




















struct _QuickDef { LPCTSTR pszName; };

const _QuickDef kQuickDefs[HOME_QUICK_COUNT] =
{
    { _T("ID_HOMEPAGE_EDITPDF")   },  
    { _T("ID_HOMEPAGE_COMBINPDF") },  
    { _T("ID_HOMEPAGE_SPLITPDF")  },  
    { _T("ID_HOMEPAGE_TOWORD")    },  
    { _T("ID_HOMEPAGE_COMPRESS")  },  
    
    { _T("ID_HOMEPAGE_FAPIAO")    },
    { _T("HOME_PHOTOBOOK")        },  
};

const LPCTSTR kTabNames[HOME_TAB_COUNT] =
{
    _T("HOME_TAB_RECENT"),
    _T("HOME_TAB_STARRED"),
    _T("HOME_TAB_CLOUD"),
};

} 

BOOL HomeLayoutBuilder::IsHidden(const CStringArray& arr, LPCTSTR pszName)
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

LPCTSTR HomeLayoutBuilder::QuickItemName(int iSlot)
{
    return (iSlot >= 0 && iSlot < HOME_QUICK_COUNT) ? kQuickDefs[iSlot].pszName : NULL;
}

LPCTSTR HomeLayoutBuilder::TabName(int iTab)
{
    return (iTab >= 0 && iTab < HOME_TAB_COUNT) ? kTabNames[iTab] : NULL;
}





float HomeLayoutBuilder::DpiScaleFor(HWND hWnd)
{
    
    
    
    typedef UINT (WINAPI *PFN_GetDpiForWindow)(HWND);
    static PFN_GetDpiForWindow s_pfn = NULL;
    static BOOL s_bResolved = FALSE;
    if (!s_bResolved)
    {
        HMODULE hUser = ::GetModuleHandle(_T("user32.dll"));
        if (hUser != NULL)
        {
            s_pfn = (PFN_GetDpiForWindow)::GetProcAddress(hUser, "GetDpiForWindow");
        }
        s_bResolved = TRUE;
    }

    UINT nDpi = 0;
    if (s_pfn != NULL && hWnd != NULL && ::IsWindow(hWnd))
    {
        nDpi = s_pfn(hWnd);
    }
    if (nDpi == 0)
    {
        
        
        HDC hDC = (hWnd != NULL) ? ::GetDC(hWnd) : ::GetDC(NULL);
        if (hDC != NULL)
        {
            nDpi = (UINT)::GetDeviceCaps(hDC, LOGPIXELSX);
            ::ReleaseDC(hWnd, hDC);
        }
    }
    if (nDpi == 0)
    {
        nDpi = 96;
    }

    
    if (nDpi < 96)  nDpi = 96;
    if (nDpi > 384) nDpi = 384;   
    return (float)nDpi / 96.0f;
}





void HomeLayoutBuilder::Build(const CSize& szClient,
                              float fScale,
                              const HomeMetrics& m,
                              const CStringArray& arrHiddenRows,
                              const CStringArray& arrHiddenNames,
                              HomeLayout& out)
{
    if (fScale <= 0.0f)
    {
        fScale = 1.0f;
    }

    out.fScale = fScale;

    
    const BOOL bHideOpenCreate = IsHidden(arrHiddenRows, _T("HOME_OPEN_CREATE"));
    const BOOL bHideQuick      = IsHidden(arrHiddenRows, _T("HOME_QUICK_TOOLS"));
    const BOOL bHideList       = IsHidden(arrHiddenRows, _T("HOME_FILE_LIST"));

    

    const int nMarginX  = Scale(m.nMargin, fScale);
    const int nContentW = Scale(m.nListItemW, fScale);
    int nAvail = szClient.cx - nMarginX * 2;
    if (nAvail < 1)
    {
        nAvail = 1;   
    }
    int nLeft = nMarginX;
    if (nAvail > nContentW)
    {
        nLeft += (nAvail - nContentW) / 2;   
    }
    const int nUsableW = min(nAvail, nContentW);

    out.nContentWidth = nContentW;

    
    out.nQuickIconWidth        = Scale(kQuickIconW, fScale);
    out.nQuickIconTextSpace    = Scale(kQuickIconTextSpace, fScale);
    out.nQuickTextIconSpace    = Scale(kQuickTextIconSpace, fScale);
    out.nCreateBtnPlusIconWidth= Scale(kCreatePlusW, fScale);
    out.nMinOpenBtnWidth       = Scale(kMinOpenW, fScale);
    out.nMinQuickBtnWidth      = Scale(kMinQuickW, fScale);
    out.nMinListItemWidth      = Scale(kMinListItemW, fScale);
    out.nListItemWidth         = Scale(m.nListItemW, fScale);

    const int nVSpaceTitle = Scale(m.nVSpaceTitle, fScale);
    const int nTitleH      = Scale(m.nTitleH, fScale);

    
    
    
    const int nRow1H   = Scale(m.nCardH, fScale);
    const int nHalfSp  = Scale(m.nHalfGap, fScale);

    
    int nHalf = (nUsableW - nHalfSp) / 2;
    const BOOL bStackRow1 = (nHalf < out.nMinOpenBtnWidth);
    if (bStackRow1)
    {
        
        nHalf = nUsableW;
    }

    int y = Scale(m.nTopGap + m.nTitleH + m.nVSpaceTitle, fScale);   
    out.rcOpenBtn = CRect(nLeft, y, nLeft + nHalf, y + nRow1H);
    
    const float fCardRatio = CardRatio(nHalf, fScale);
    out.rcOpenBtnImg = IconRectProportional(out.rcOpenBtn, kOpenImgDX, kOpenImgDY,
                                            kOpenImgW, kOpenImgH, fCardRatio, fScale);

    if (bStackRow1)
    {
        const int nNextTop = y + nRow1H + nVSpaceTitle;
        out.rcCreateBtn = CRect(nLeft, nNextTop, nLeft + nHalf, nNextTop + nRow1H);
        y = nNextTop;
    }
    else
    {
        const int nRight = nLeft + nHalf + nHalfSp;
        out.rcCreateBtn = CRect(nRight, y, nRight + nHalf, y + nRow1H);
    }
    
    out.rcCreateBtnImg = IconRectProportional(out.rcCreateBtn, kCreateImgDX, kCreateImgDY,
                                              kCreateImgW, kCreateImgH, fCardRatio, fScale);

    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    if (bHideOpenCreate)
    {
        out.rcOpenBtn.SetRectEmpty();
        out.rcOpenBtnImg.SetRectEmpty();
        out.rcCreateBtn.SetRectEmpty();
        out.rcCreateBtnImg.SetRectEmpty();
    }

    const int nRow1Bottom = max(out.rcCreateBtn.bottom, out.rcOpenBtn.bottom);

    

    const BOOL bHideQuickAccTitle = (bHideOpenCreate && bHideQuick);
    const int yTitle = Scale(m.nTopGap, fScale);
    out.rcQuickAccess = bHideQuickAccTitle
        ? CRect(0, 0, 0, 0)
        : CRect(nLeft, yTitle, nLeft + Scale(m.nQuickW, fScale), yTitle + nTitleH);

    
    
    
    const int nQuickH   = Scale(m.nQuickH, fScale);
    const int nQuickSpH = Scale(m.nQuickSpaceH, fScale);
    const int nQuickSpV = Scale(m.nQuickSpaceV, fScale);

    
    
    
    
    
    
    
    
    
    
    
    const int nNeedW = Scale(m.nQuickW, fScale);
    int nBtnW   = 1;
    int nPerRow = 1;
    for (int n = HOME_QUICK_COUNT; n >= 1; n--)
    {
        nPerRow = n;
        nBtnW   = (nUsableW - nQuickSpH * (n - 1)) / n;
        if (nBtnW >= nNeedW || n == 1)
        {
            break;
        }
    }
    if (nBtnW < 1)
    {
        nBtnW = 1;
    }

    int nQuickRows = 0;
    if (!bHideQuick)
    {
        nQuickRows = (HOME_QUICK_COUNT + nPerRow - 1) / nPerRow;
    }

    
    int nY = bHideOpenCreate
        ? (bHideQuickAccTitle ? yTitle : out.rcQuickAccess.bottom + nVSpaceTitle)
        : (nRow1Bottom + nVSpaceTitle);

    
    
    int arrSlotOf[HOME_QUICK_COUNT];
    for (int i = 0; i < HOME_QUICK_COUNT; i++)
    {
        arrSlotOf[i] = -1;
    }
    {
        int nSlot = 0;
        for (int i = 0; i < HOME_QUICK_COUNT; i++)
        {
            if (bHideQuick || IsHidden(arrHiddenNames, kQuickDefs[i].pszName))
            {
                continue;
            }
            arrSlotOf[i] = nSlot++;
        }
    }

    for (int i = 0; i < HOME_QUICK_COUNT; i++)
    {
        if (arrSlotOf[i] < 0)
        {
            out.rcQuickBtn[i] = CRect(0, 0, 0, 0);   
            continue;
        }
        const int nRow = arrSlotOf[i] / nPerRow;
        const int nCol = arrSlotOf[i] % nPerRow;
        const int x    = nLeft + nCol * (nBtnW + nQuickSpH);
        const int yy   = nY + nRow * (nQuickH + nQuickSpV);
        out.rcQuickBtn[i] = CRect(x, yy, x + nBtnW, yy + nQuickH);
    }

    
    
    
    
    
    
    
    
    
    int nQuickBottom;
    if (nQuickRows > 0)
    {
        nQuickBottom = nY + nQuickRows * nQuickH + (nQuickRows - 1) * nQuickSpV;
    }
    else if (!bHideOpenCreate)
    {
        nQuickBottom = nRow1Bottom;                 
    }
    else if (!bHideQuickAccTitle)
    {
        nQuickBottom = out.rcQuickAccess.bottom;    
    }
    else
    {
        nQuickBottom = yTitle;                      
    }

    
    
    
    const int nTitleY = nQuickBottom + Scale(m.nBlockSpace, fScale);
    out.rcAllFile = bHideList
        ? CRect(0, 0, 0, 0)
        : CRect(nLeft, nTitleY, nLeft + nTitleH * 3, nTitleY + nTitleH);

    const int nTabY  = bHideList ? nTitleY : out.rcAllFile.bottom + nVSpaceTitle;
    const int nTabW  = Scale(m.nTabW, fScale);
    const int nTabH  = Scale(m.nTabH, fScale);
    const int nTabSp = Scale(m.nTabSpace, fScale);

    int arrTabSlotOf[HOME_TAB_COUNT];
    for (int i = 0; i < HOME_TAB_COUNT; i++)
    {
        arrTabSlotOf[i] = -1;
    }
    {
        int nSlot = 0;
        for (int i = 0; i < HOME_TAB_COUNT; i++)
        {
            
            
            
            
            
            
            
            
            
            
            if (bHideList || IsHidden(arrHiddenRows, kTabNames[i]))
            {
                continue;
            }
            arrTabSlotOf[i] = nSlot++;
        }
    }

    for (int i = 0; i < HOME_TAB_COUNT; i++)
    {
        if (arrTabSlotOf[i] < 0)
        {
            out.rcTab[i] = CRect(0, 0, 0, 0);
            continue;
        }
        const int x = nLeft + arrTabSlotOf[i] * (nTabW + nTabSp);
        out.rcTab[i] = CRect(x, nTabY, x + nTabW, nTabY + nTabH);
    }

    
    
    
    
    
    
    
    
    
    int nListW = min(out.nListItemWidth, nUsableW);
    if (nListW < 1)
    {
        nListW = 1;   
    }
    out.nListItemWidth = nListW;

    
    const int nBtnW2  = Scale(kListBtnW, fScale);
    const int nBtnSp2 = Scale(kListBtnSpace, fScale);
    const int xRight  = nLeft + nListW;
    out.rcListClear      = CRect(xRight - nBtnW2, nTabY, xRight, nTabY + nTabH);
    out.rcListIconMode   = CRect(out.rcListClear.left - nBtnSp2 - nBtnW2, nTabY,
                                 out.rcListClear.left - nBtnSp2, nTabY + nTabH);
    out.rcListItemMode   = CRect(out.rcListIconMode.left - nBtnSp2 - nBtnW2, nTabY,
                                 out.rcListIconMode.left - nBtnSp2, nTabY + nTabH);
    out.rcListRefresh    = CRect(out.rcListItemMode.left - nBtnSp2 - nBtnW2, nTabY,
                                 out.rcListItemMode.left - nBtnSp2, nTabY + nTabH);
    if (bHideList)
    {
        out.rcListClear.SetRectEmpty();
        out.rcListIconMode.SetRectEmpty();
        out.rcListItemMode.SetRectEmpty();
        out.rcListRefresh.SetRectEmpty();
    }

    
    out.nListLeft = bHideList ? 0 : nLeft;
    out.nListTop  = bHideList ? 0 : (nTabY + nTabH + Scale(m.nListGapTop, fScale));

    
    
    
    
    
    
    const int nPad = Scale(m.nPanelPad, fScale);
    const int nColRight = nLeft + nUsableW;

    
    
    out.rcQuickPanel.SetRectEmpty();
    if (!bHideQuickAccTitle)
    {
        int nTop = out.rcQuickAccess.top;
        int nBottom = 0;
        if (!bHideOpenCreate)
        {
            
            nBottom = max(out.rcOpenBtn.bottom, out.rcCreateBtn.bottom);
        }
        if (!bHideQuick && nQuickRows > 0)
        {
            nBottom = max(nBottom, nQuickBottom);
        }
        if (nBottom > nTop)
        {
            out.rcQuickPanel = CRect(nLeft - nPad, nTop - nPad,
                                     nColRight + nPad, nBottom + nPad);
        }
    }

    
    out.rcFilesPanel.SetRectEmpty();
    if (!bHideList)
    {
        const int nRight = out.rcQuickPanel.IsRectEmpty()
            ? nColRight + nPad      
            : out.rcQuickPanel.right;
        out.rcFilesPanel = CRect(nLeft - nPad, out.rcAllFile.top - nPad,
                                 nRight, szClient.cy);
    }
}
