






#include "pch.h"

#include "customfloatbar.h"
#include "customtoolbar.h"
#include "floatbar.h"
#include "floatbars.h"                     
#include "maintoolpane_btns.h"             
#include "../MainFrm.h"
#include "../SkinMgr/SkinMgr.h"
#include "../Amd_Register.h"              
#include "../Plugin/plugin_registry.h"    
#include "../Plugin/plugin_ui.h"          
#include "../internalSDK/iAmdEdt_UiEntry.h" 

#include <json/json.h>
#include <sstream>
#include <cmath>
#include <vector>
#include <utility>

namespace amdcustomfloatbar
{





class CCustomFloatContent;

namespace
{
    



    struct PluginItemView
    {
        long long      handle;
        CString        name;
        CString        title;
        IPDF_DIBitmap* pIcon;
        IPDF_DIBitmap* pIconSelected;
    };

    












    struct Slot
    {
        
        BOOL     bHas;
        BOOL     bToolbar;      
        BOOL     bVertical;
        BOOL     bSideRight;
        BOOL     bAlignCenter;
        
        int      nAnchor;
        BOOL     bLarge;
        BOOL     bExpandDown;
        
        int      nExpand;
        BOOL     bConfigHidden;
        CStringArray arrHiddenItems;
        BOOL     bHasPos;
        int      nOffX;
        int      nOffY;
        int      nVAnchor;
        CStringArray arrItems;  

        
        BOOL     bPlugin;       
        int      nPluginHandle; 
        std::vector<PluginItemView> vecPlugin;

        
        CCustomFloatContent* pContent;
        amdfloat::CBar*      pBar;
        BOOL     bEverSynced;
        BOOL     bLastWant;
        BOOL     bHiddenInitialized;
        BOOL     bLastConfigHidden;

        CString  csRegKey;      
    };

    
    const int kMaxSlots = 10;
    Slot g_slots[kMaxSlots];
    int g_slotCount = 2;
    BOOL g_slotsInit = FALSE;

    



    const int kMaxPluginSlots = 8;
    Slot g_pluginSlots[kMaxPluginSlots];
    int  g_pluginSlotCount = 0;

    void InitSlots()
    {
        if (g_slotsInit)
        {
            return;
        }
        g_slotsInit = TRUE;
        
        g_slots[0].bToolbar = TRUE;
        g_slots[0].bExpandDown = TRUE;
        g_slots[0].nExpand = 0;
        g_slots[0].nAnchor = -1;
        g_slots[0].csRegKey = _T("CustomFloatBar");
        
        static const TCHAR* kBallKeys[] = {
            _T("CustomFloatButton"),  _T("CustomFloatButton2"),
            _T("CustomFloatButton3"), _T("CustomFloatButton4"),
            _T("CustomFloatButton5"), _T("CustomFloatButton6"),
            _T("CustomFloatButton7"), _T("CustomFloatButton8"),
            _T("CustomFloatButton9"),
        };
        for (int i = 1; i < kMaxSlots; ++i)
        {
            g_slots[i].bToolbar = FALSE;
            g_slots[i].bExpandDown = TRUE;
            g_slots[i].nExpand = 0;
            g_slots[i].nAnchor = -1;
            g_slots[i].csRegKey = kBallKeys[i - 1];
        }
    }

    BOOL ParseJsonObject(const CStringA& aBody, Json::Value& root)
    {
        if (aBody.IsEmpty())
        {
            return FALSE;
        }
        Json::CharReaderBuilder builder;
        builder["collectComments"] = false;
        std::string strErrors;
        std::istringstream stream((LPCSTR)aBody);
        return Json::parseFromStream(builder, stream, &root, &strErrors) && root.isObject();
    }

    



    void ReadItems(const Json::Value& node, CStringArray& arr)
    {
        arr.RemoveAll();
        const Json::Value& items = node["items"];
        if (!items.isArray())
        {
            return;
        }
        for (Json::ArrayIndex i = 0; i < items.size(); ++i)
        {
            if (items[i].isString())
            {
                CString cs(items[i].asString().c_str());
                cs.Trim();
                if (!cs.IsEmpty())
                {
                    arr.Add(cs);
                }
            }
        }
    }
}




static void DestroyPluginSlot(Slot& s);
static void ResetPluginSlot(Slot& s);
static void CopyPluginSlot(Slot& dst, const Slot& src);





class CCustomFloatContent : public amdfloat::IContent
{
public:
    CCustomFloatContent()
        : m_pHost(NULL), m_pBar(NULL), m_pGroup(NULL), m_pTrigger(NULL), m_pRest(NULL)
        , m_pHoverBtn(NULL), m_nTotalH(0), m_nStemW(0)
        , m_bToolbar(TRUE), m_bVertical(FALSE), m_bSideRight(FALSE)
        , m_bLarge(FALSE), m_bExpandDown(TRUE), m_nExpand(0)
        , m_bPlugin(FALSE)
        , m_bExpanded(FALSE)
    {
    }
    virtual ~CCustomFloatContent()
    {
        DeleteGroups();
    }

    void DeleteGroups()
    {
        if (m_pGroup != NULL) { delete m_pGroup; m_pGroup = NULL; }
        if (m_pTrigger != NULL) { delete m_pTrigger; m_pTrigger = NULL; }
        if (m_pRest != NULL) { delete m_pRest; m_pRest = NULL; }
        m_pHoverBtn = NULL;
        ClearScaledIcons();
    }

    






    IPDF_DIBitmap* ScaledIcon(IPDF_DIBitmap* pSrc)
    {
        if (pSrc == NULL)
        {
            return NULL;
        }
        for (size_t i = 0; i < m_arrScaledIcons.size(); ++i)
        {
            if (m_arrScaledIcons[i].first == pSrc)
            {
                return m_arrScaledIcons[i].second;
            }
        }
        IPDF_DIBitmap* p = pSrc->Clone();
        if (p == NULL)
        {
            return pSrc;
        }
        const int w = max(1, p->GetWidth() * 5 / 4);
        const int h = max(1, p->GetHeight() * 5 / 4);
        p->StretchTo(w, h);
        m_arrScaledIcons.push_back(std::make_pair(pSrc, p));
        return p;
    }
    void ClearScaledIcons()
    {
        for (size_t i = 0; i < m_arrScaledIcons.size(); ++i)
        {
            if (m_arrScaledIcons[i].second != NULL)
            {
                m_arrScaledIcons[i].second->Release();
            }
        }
        m_arrScaledIcons.clear();
    }

    
    void ApplyConfig(BOOL bToolbar, BOOL bVertical, BOOL bSideRight, BOOL bLarge,
                     BOOL bExpandDown, int nExpand, const CStringArray& arrItems)
    {
        if (m_bToolbar == bToolbar && m_bVertical == bVertical
            && m_bLarge == bLarge && m_bExpandDown == bExpandDown
            && m_nExpand == nExpand
            && m_bSideRight == bSideRight && SameItems(arrItems))
        {
            return;   
        }
        m_bToolbar = bToolbar;
        m_bVertical = bVertical;
        m_bSideRight = bSideRight;
        m_bLarge = bLarge;
        m_bExpandDown = bExpandDown;
        m_nExpand = nExpand;
        m_bPlugin = FALSE;
        m_vecPlugin.clear();
        m_arrItems.Copy(arrItems);
        m_bExpanded = FALSE;
        m_pHoverBtn = NULL;
        DeleteGroups();
        if (m_pHost != NULL && m_pHost->GetSafeHwnd() != NULL)
        {
            m_pBar->ResizeToContent();
            
            m_pBar->InvalidateFrameRegion();
            m_pHost->Invalidate(FALSE);
        }
    }

    






    void ApplyPluginConfig(BOOL bToolbar, BOOL bVertical, BOOL bSideRight, BOOL bLarge,
                           BOOL bExpandDown, int nExpand,
                           const std::vector<PluginItemView>& items)
    {
        if (m_bPlugin && m_bToolbar == bToolbar && m_bVertical == bVertical
            && m_bLarge == bLarge && m_bExpandDown == bExpandDown
            && m_nExpand == nExpand && m_bSideRight == bSideRight
            && SamePluginItems(items))
        {
            return;   
        }
        m_bToolbar = bToolbar;
        m_bVertical = bVertical;
        m_bSideRight = bSideRight;
        m_bLarge = bLarge;
        m_bExpandDown = bExpandDown;
        m_nExpand = nExpand;
        m_bPlugin = TRUE;
        m_arrItems.RemoveAll();
        m_vecPlugin = items;
        m_bExpanded = FALSE;
        m_pHoverBtn = NULL;
        DeleteGroups();
        if (m_pHost != NULL && m_pHost->GetSafeHwnd() != NULL)
        {
            m_pBar->ResizeToContent();
            m_pBar->InvalidateFrameRegion();
            m_pHost->Invalidate(FALSE);
        }
    }

    BOOL SamePluginItems(const std::vector<PluginItemView>& items) const
    {
        if (items.size() != m_vecPlugin.size())
        {
            return FALSE;
        }
        for (size_t i = 0; i < items.size(); ++i)
        {
            if (items[i].handle != m_vecPlugin[i].handle
                || items[i].pIcon != m_vecPlugin[i].pIcon
                || items[i].pIconSelected != m_vecPlugin[i].pIconSelected
                || items[i].title != m_vecPlugin[i].title)
            {
                return FALSE;
            }
        }
        return TRUE;
    }

    BOOL SameItems(const CStringArray& arr) const
    {
        if (arr.GetSize() != m_arrItems.GetSize())
        {
            return FALSE;
        }
        for (INT_PTR i = 0; i < arr.GetSize(); ++i)
        {
            if (arr[i] != m_arrItems[i])
            {
                return FALSE;
            }
        }
        return TRUE;
    }

    virtual BOOL Create(CWnd* pHost)
    {
        if (pHost == NULL)
        {
            return FALSE;
        }
        m_pHost = pHost;
        m_pBar = (amdfloat::CBar*)pHost;   
        return TRUE;
    }

    virtual void CalcSize(int& w, int& h)
    {
        w = 0;
        h = 0;
        EnsureGroup();
        if (m_pHost == NULL || m_pHost->GetSafeHwnd() == NULL)
        {
            return;
        }
        const int D = FabDiameter();
        if (IsFab())
        {
            if (m_pTrigger == NULL)
            {
                return;
            }
            if (IsFabCollapsed())
            {
                w = h = D;
                return;
            }
            



            m_pTrigger->SetStartPos(CPoint(0, 0), TRUE);
            int tw = m_pTrigger->GetRect().Width();
            int th = m_pTrigger->GetRect().Height();
            int restW = 0;
            int restH = 0;
            if (m_pRest != NULL)
            {
                m_pRest->SetStartPos(CPoint(0, 0), TRUE);
                CRect rcRest = m_pRest->GetRect();
                restW = rcRest.Width();
                restH = rcRest.Height();
            }
            (void)tw;
            if (IsHorizontal())
            {
                
                int S = max(restH, D - 12);
                S = min(S, D - 4);
                m_nStemW = S;
                m_nTotalH = D + restW + (restW > 0 ? 6 : 0);
                w = m_nTotalH;
                h = D;
            }
            else
            {
                
                m_nStemW = max(restW, D - 12);
                m_nStemW = min(m_nStemW, D - 4);
                m_nTotalH = D + restH + (restH > 0 ? 6 : 0);
                w = D;
                h = m_nTotalH;
            }
            if (!m_rcContent.IsRectEmpty())
            {
                Layout(m_rcContent);
            }
            (void)th;
            return;
        }

        if (m_pGroup == NULL)
        {
            return;
        }
        



        m_pGroup->SetStartPos(CPoint(0, 0), TRUE);
        CRect rcGroup = m_pGroup->GetRect();
        w = rcGroup.Width();
        h = rcGroup.Height();
        if (!m_rcContent.IsRectEmpty())
        {
            Layout(m_rcContent);
        }
    }

    virtual void Layout(const CRect& rcContent)
    {
        m_rcContent = rcContent;
        if (IsFab())
        {
            if (m_pTrigger == NULL)
            {
                return;
            }
            const int D = FabDiameter();
            CRect rcT = m_pTrigger->GetRect();
            const int tw = rcT.Width();
            const int th = rcT.Height();
            
            if (IsHorizontal())
            {
                
                const int L = IsFabCollapsed() ? D : m_nTotalH;
                const int ballX = (m_nExpand == 3) ? 0 : (L - D);
                m_pTrigger->SetStartPos(
                    CPoint(ballX + (D - tw) / 2, (D - th) / 2), TRUE);
                if (m_pRest != NULL)
                {
                    CRect rcR = m_pRest->GetRect();
                    const int rh = rcR.Height();
                    const int restX = (m_nExpand == 3) ? (D + 4) : 0;
                    m_pRest->SetStartPos(CPoint(restX, (D - rh) / 2), TRUE);
                }
                return;
            }
            
            const int ty = (m_bExpandDown || IsFabCollapsed())
                ? (D - th) / 2
                : (m_nTotalH - D + (D - th) / 2);
            








            m_pTrigger->SetStartPos(CPoint((D - tw) / 2, ty), TRUE);
            if (m_pRest != NULL)
            {
                CRect rcR = m_pRest->GetRect();
                const int rw = rcR.Width();
                const int ry = m_bExpandDown ? D : 4;
                m_pRest->SetStartPos(CPoint((D - rw) / 2, ry), TRUE);
                




                CRect rcGroup = m_pRest->GetRect();
                const int n = m_pRest->GetBtnCount();
                int minW = 0;
                for (int i = 0; i < n; ++i)
                {
                    CAmdEdt_TitleBtn* pBtn = m_pRest->GetBtn(i);
                    if (pBtn == NULL) continue;
                    CRect r;
                    pBtn->GetRect(r);
                    if (minW <= 0 || r.Width() < minW) minW = r.Width();
                }
                if (minW > 0)
                {
                    const int x = rcGroup.left + (rcGroup.Width() - minW) / 2;
                    for (int i = 0; i < n; ++i)
                    {
                        CAmdEdt_TitleBtn* pBtn = m_pRest->GetBtn(i);
                        if (pBtn == NULL) continue;
                        CRect r;
                        pBtn->GetRect(r);
                        r.left = x;
                        r.right = x + minW;
                        pBtn->SetRect(r);
                    }
                }
            }
            return;
        }
        if (m_pGroup == NULL)
        {
            return;
        }
        m_pGroup->SetStartPos(rcContent.TopLeft(), TRUE);
        CRect rcGroup = m_pGroup->GetRect();
        
        const int dx = (rcContent.Width() - rcGroup.Width()) / 2;
        const int dy = (rcContent.Height() - rcGroup.Height()) / 2;
        if (dx != 0 || dy != 0)
        {
            m_pGroup->SetStartPos(
                CPoint(rcContent.left + (dx > 0 ? dx : 0),
                       rcContent.top + (dy > 0 ? dy : 0)), TRUE);
        }
    }

    virtual void Draw(Gdiplus::Graphics& g, CDC* pDC, IPDF_WindowsDevice* pWinDC)
    {
        EnsureGroup();
        if (IsFab())
        {
            if (m_pTrigger == NULL)
            {
                return;
            }
            if (IsFabCollapsed() || m_pRest == NULL)
            {
                DrawFabCircle(g);
            }
            else
            {
                DrawFabThermometer(g);
            }
            




            if (m_pTrigger->GetBtnCount() > 0)
            {
                DrawFabIcon(m_pTrigger->GetBtn(0), g, pDC, pWinDC, FALSE);
            }
            if (!IsFabCollapsed() && m_pRest != NULL)
            {
                for (int i = 0; i < m_pRest->GetBtnCount(); ++i)
                {
                    DrawFabIcon(m_pRest->GetBtn(i), g, pDC, pWinDC, TRUE);
                }
            }
            return;
        }
        if (m_pGroup == NULL)
        {
            return;
        }
        m_pGroup->DrawBtns(g, pDC, pWinDC);
    }

    virtual BOOL CreateFrameRegion(CRgn& rgn)
    {
        if (!IsFab() || m_pHost == NULL || m_pHost->GetSafeHwnd() == NULL)
        {
            return FALSE;
        }
        const int D = FabDiameter();
        if (IsFabCollapsed() || m_pRest == NULL)
        {
            return rgn.CreateEllipticRgn(0, 0, D, D) ? TRUE : FALSE;
        }
        if (IsHorizontal())
        {
            const int L = m_nTotalH;
            const int S = m_nStemW;
            const int ballX = (m_nExpand == 3) ? 0 : (L - D);
            CRgn bulb;
            CRgn stem;
            if (!bulb.CreateEllipticRgn(ballX, 0, ballX + D, D))
            {
                return FALSE;
            }
            const int sy = (D - S) / 2;
            const BOOL ok = (m_nExpand == 3)
                ? stem.CreateRoundRectRgn(D / 2, sy, L, sy + S, S, S)
                : stem.CreateRoundRectRgn(0, sy, L - D / 2, sy + S, S, S);
            if (!ok || rgn.CreateRectRgn(0, 0, 0, 0) == FALSE)
            {
                return FALSE;
            }
            return CombineRgn(rgn, bulb, stem, RGN_OR) != ERROR;
        }
        const int total = m_nTotalH;
        const int S = m_nStemW;
        const int sx = (D - S) / 2;
        const int bulbTop = m_bExpandDown ? 0 : total - D;
        const int stemTop = m_bExpandDown ? D / 2 : 0;
        const int stemBottom = m_bExpandDown ? total : total - D / 2;

        CRgn bulb;
        CRgn stem;
        if (!bulb.CreateEllipticRgn(0, bulbTop, D, bulbTop + D)
            || !stem.CreateRoundRectRgn(sx, stemTop, sx + S, stemBottom, S, S))
        {
            return FALSE;
        }
        if (rgn.CreateRectRgn(0, 0, 0, 0) == FALSE)
        {
            return FALSE;
        }
        return CombineRgn(rgn, bulb, stem, RGN_OR) != ERROR;
    }

    virtual BOOL HitTest(const CPoint& pt)
    {
        EnsureGroup();
        if (IsFab())
        {
            if (m_pTrigger != NULL && m_pTrigger->GetBtn(pt) != NULL)
            {
                return TRUE;
            }
            if (IsFabCollapsed())
            {
                return FALSE;
            }
            return (m_pRest != NULL && m_pRest->GetBtn(pt) != NULL) ? TRUE : FALSE;
        }
        return (m_pGroup != NULL && m_pGroup->GetBtn(pt) != NULL) ? TRUE : FALSE;
    }

    
    virtual BOOL ResizeKeepRight() { return IsHorizontal() && m_nExpand == 2; }
    virtual BOOL ResizeKeepBottom() { return !IsHorizontal() && m_nExpand == 1; }

    virtual BOOL IsDragArea(const CPoint& pt)
    {
        
        if (IsFab())
        {
            return FALSE;
        }
        return HitTest(pt) ? FALSE : TRUE;
    }

    virtual void OnMouseMove(const CPoint& pt)
    {
        EnsureGroup();
        if (m_pGroup == NULL && m_pTrigger == NULL && m_pRest == NULL)
        {
            return;
        }
        
        if (IsFabCollapsed() && HitTest(pt))
        {
            m_bExpanded = TRUE;
            m_pBar->ResizeToContent();
            m_pHost->Invalidate(FALSE);
            return;
        }
        CAmdEdt_MainToolBtn* pBtn = ButtonAt(pt);
        if (pBtn != m_pHoverBtn)
        {
            if (m_pHoverBtn != NULL)
            {
                m_pHoverBtn->MouseLeave();
            }
            m_pHoverBtn = pBtn;
            if (m_pHoverBtn != NULL)
            {
                m_pHoverBtn->MouseHover();
            }
        }
    }

    virtual void OnMouseLeave()
    {
        if (m_pHoverBtn != NULL)
        {
            m_pHoverBtn->MouseLeave();
            m_pHoverBtn = NULL;
        }
        
        if (IsFab() && m_bExpanded)
        {
            m_bExpanded = FALSE;
            if (m_pBar != NULL)
            {
                m_pBar->ResizeToContent();
            }
            if (m_pHost != NULL)
            {
                m_pHost->Invalidate(FALSE);
            }
        }
    }

    virtual void OnLButtonDown(const CPoint& pt)
    {
        EnsureGroup();
        CAmdEdt_MainToolBtn* pBtn = ButtonAt(pt);
        if (pBtn != NULL)
        {
            pBtn->LButtonDown(pt);
        }
    }

    virtual void OnLButtonUp(const CPoint& pt)
    {
        EnsureGroup();
        CAmdEdt_MainToolBtn* pBtn = ButtonAt(pt);
        if (pBtn != NULL)
        {
            pBtn->LButtonUp(pt);   
            if (m_pHost != NULL)
            {
                m_pHost->Invalidate(FALSE);
            }
        }
    }

    virtual void OnIdleUpdate()
    {
        CAmdEdt_MainToolGroup* groups[3] = { m_pGroup, m_pTrigger, m_pRest };
        for (int g = 0; g < 3; ++g)
        {
            if (groups[g] == NULL)
            {
                continue;
            }
            for (int i = 0; i < groups[g]->GetBtnCount(); i++)
            {
                CAmdEdt_TitleBtn* pBtn = groups[g]->GetBtn(i);
                if (pBtn != NULL)
                {
                    pBtn->DoUpdate();
                }
            }
        }
    }

    virtual void OnDismissedByUser()
    {
        
        SyncToMainFrame();
    }

    



    virtual BOOL DrawOwnFrame()
    {
        return IsFab() ? TRUE : FALSE;
    }

    
    virtual BOOL UseLayered()
    {
        return IsFab() ? TRUE : FALSE;
    }

    



    virtual BOOL DrawAlphaMask(Gdiplus::Graphics& g, int w, int h)
    {
        (void)w;
        (void)h;
        if (!IsFab())
        {
            return FALSE;
        }
        const int D = FabDiameter();
        if (D <= 0)
        {
            return FALSE;
        }
        Gdiplus::SolidBrush white(Gdiplus::Color(255, 255, 255, 255));
        if (IsFabCollapsed() || m_pRest == NULL)
        {
            
            g.FillEllipse(&white,
                          Gdiplus::RectF(-1.0f, -1.0f,
                                         (Gdiplus::REAL)D + 2.0f,
                                         (Gdiplus::REAL)D + 2.0f));
            return TRUE;
        }

        const Gdiplus::REAL DD = (Gdiplus::REAL)D;
        const Gdiplus::REAL S = (Gdiplus::REAL)m_nStemW;
        const Gdiplus::REAL total = (Gdiplus::REAL)m_nTotalH;
        if (S <= 0 || total <= DD)
        {
            return FALSE;
        }
        



        if (IsHorizontal())
        {
            Gdiplus::GraphicsPath hp;
            BuildThermoPolygonH(hp, total, DD, S, m_nExpand);
            g.FillPath(&white, &hp);
            Gdiplus::Pen penW(Gdiplus::Color(255, 255, 255, 255), 2.0f);
            penW.SetLineJoin(Gdiplus::LineJoinRound);
            g.DrawPath(&penW, &hp);
            return TRUE;
        }
        Gdiplus::GraphicsPath path;
        BuildThermoPolygon(path, 0, 0, DD, S, total, m_bExpandDown);
        g.FillPath(&white, &path);
        
        Gdiplus::Pen penWhite(Gdiplus::Color(255, 255, 255, 255), 2.0f);
        g.DrawPath(&penWhite, &path);
        return TRUE;
    }

    






    virtual BOOL GetShadowShape(int* pBallDiameter, int* pStemWidth,
                                int* pTotalHeight, BOOL* pbExpandDown,
                                int* pnExpand)
    {
        if (!IsFab() || pBallDiameter == NULL || pStemWidth == NULL
            || pTotalHeight == NULL || pbExpandDown == NULL || pnExpand == NULL)
        {
            return FALSE;
        }
        const int D = FabDiameter();
        
        
        const BOOL bCollapsed = IsFabCollapsed() || m_pRest == NULL;
        if (!bCollapsed && (m_nStemW <= 0 || m_nTotalH <= D))
        {
            return FALSE;
        }
        *pBallDiameter = D;
        *pStemWidth = bCollapsed ? D : m_nStemW;
        *pTotalHeight = bCollapsed ? D : m_nTotalH;
        *pbExpandDown = m_bExpandDown;
        *pnExpand = m_nExpand;
        return TRUE;
    }

private:
    BOOL IsFab() const { return m_bToolbar ? FALSE : TRUE; }
    BOOL IsFabCollapsed() const { return IsFab() && !m_bExpanded; }
    
    int FabDiameter() const { return m_bLarge ? 46 : 40; }

    CAmdEdt_MainToolBtn* ButtonAt(const CPoint& pt)
    {
        if (IsFab())
        {
            if (m_pTrigger != NULL)
            {
                CAmdEdt_TitleBtn* p = m_pTrigger->GetBtn(pt);
                if (p != NULL)
                {
                    return (CAmdEdt_MainToolBtn*)p;
                }
            }
            if (IsFabCollapsed())
            {
                return NULL;   
            }
            if (m_pRest != NULL)
            {
                CAmdEdt_TitleBtn* p = m_pRest->GetBtn(pt);
                if (p != NULL)
                {
                    return (CAmdEdt_MainToolBtn*)p;
                }
            }
            return NULL;
        }
        return (m_pGroup != NULL)
            ? (CAmdEdt_MainToolBtn*)m_pGroup->GetBtn(pt) : NULL;
    }

    
    int ItemCount() const
    {
        return m_bPlugin ? (int)m_vecPlugin.size() : (int)m_arrItems.GetSize();
    }

    
    CAmdEdt_MainToolBtn* MakePluginButton(int i)
    {
        if (!m_bPlugin || i < 0 || i >= (int)m_vecPlugin.size())
        {
            return NULL;
        }
        const PluginItemView& it = m_vecPlugin[(size_t)i];
        return amdui::CreatePluginEntryButton(it.handle, it.title, it.pIcon,
                                              it.pIconSelected, m_pHost,
                                              AfxGetMainWnd());
    }

    void AddPluginItem(CAmdEdt_MainToolGroup* pGroup, int i)
    {
        CAmdEdt_MainToolBtn* pBtn = MakePluginButton(i);
        if (pBtn != NULL)
        {
            pGroup->AddBtn(pBtn, amdui::PluginToolBtnIdOf(m_vecPlugin[(size_t)i].handle));
        }
    }

    
    void StyleFabTrigger(CAmdEdt_MainToolGroup* pGroup)
    {
        if (pGroup == NULL)
        {
            return;
        }
        pGroup->SetBtnSpace(0);
        pGroup->ShowTitle(FALSE, TRUE);
        pGroup->SetGroupVisible(TRUE);
        for (int i = 0; i < pGroup->GetBtnCount(); ++i)
        {
            if (CAmdEdt_MainToolBtn* pBtn = (CAmdEdt_MainToolBtn*)pGroup->GetBtn(i))
            {
                pBtn->UseBkg(FALSE, FALSE);
                pBtn->SetSplitBtn(FALSE);
                
                pBtn->SetHoveringBg(Gdiplus::Color(0, 0, 0, 0));
                pBtn->SetSelBgClr(Gdiplus::Color(0, 0, 0, 0));
            }
        }
    }

    
    void StyleFabRestGroup(CAmdEdt_MainToolGroup* pGroup)
    {
        if (pGroup == NULL)
        {
            return;
        }
        pGroup->SetBtnSpace(2);
        for (int i = 0; i < pGroup->GetBtnCount(); ++i)
        {
            if (CAmdEdt_MainToolBtn* pBtn = (CAmdEdt_MainToolBtn*)pGroup->GetBtn(i))
            {
                pBtn->SetSplitBtn(FALSE);
            }
        }
        pGroup->ShowTitle(FALSE, TRUE);
        pGroup->SetGroupVisible(TRUE);
    }

    void EnsureGroup()
    {
        if (m_pGroup != NULL || m_pTrigger != NULL || m_pRest != NULL)
        {
            return;
        }
        if (m_pHost == NULL || m_pHost->GetSafeHwnd() == NULL)
        {
            return;
        }
        if (ItemCount() <= 0)
        {
            return;
        }

        if (IsFab())
        {
            



            if (m_bPlugin)
            {
                m_pTrigger = new CAmdEdt_MainToolGroup(m_pHost, TRUE);
                AddPluginItem(m_pTrigger, 0);
                if (m_pTrigger->GetBtnCount() <= 0)
                {
                    delete m_pTrigger;
                    m_pTrigger = NULL;
                    return;
                }
                StyleFabTrigger(m_pTrigger);

                if (m_vecPlugin.size() > 1)
                {
                    m_pRest = new CAmdEdt_MainToolGroup(
                        m_pHost, IsHorizontal() ? FALSE : TRUE);
                    int nAdded = 0;
                    if (m_bExpandDown)
                    {
                        for (size_t i = 1; i < m_vecPlugin.size(); ++i)
                        {
                            AddPluginItem(m_pRest, (int)i);
                            ++nAdded;
                        }
                    }
                    else
                    {
                        for (int i = (int)m_vecPlugin.size() - 1; i >= 1; --i)
                        {
                            AddPluginItem(m_pRest, i);
                            ++nAdded;
                        }
                    }
                    if (nAdded <= 0 || m_pRest->GetBtnCount() <= 0)
                    {
                        delete m_pRest;
                        m_pRest = NULL;
                    }
                    else
                    {
                        StyleFabRestGroup(m_pRest);
                    }
                }
                return;
            }

            



            CStringArray arrTrigger;
            arrTrigger.Add(m_arrItems[0]);
            m_pTrigger = new CAmdEdt_MainToolGroup(m_pHost, TRUE);
            if (amdcustom::BuildNamed(m_pHost, m_pTrigger, arrTrigger, NULL) <= 0)
            {
                delete m_pTrigger;
                m_pTrigger = NULL;
                return;
            }
            
            StyleFabTrigger(m_pTrigger);

            if (m_arrItems.GetSize() > 1)
            {
                CStringArray arrRest;
                for (INT_PTR i = 1; i < m_arrItems.GetSize(); ++i)
                {
                    arrRest.Add(m_arrItems[i]);
                }
                if (!m_bExpandDown)
                {
                    CStringArray rev;
                    for (INT_PTR i = arrRest.GetSize() - 1; i >= 0; --i)
                    {
                        rev.Add(arrRest[i]);
                    }
                    arrRest.Copy(rev);
                }
                
                m_pRest = new CAmdEdt_MainToolGroup(m_pHost, IsHorizontal() ? FALSE : TRUE);
                if (amdcustom::BuildNamed(m_pHost, m_pRest, arrRest, NULL) <= 0)
                {
                    delete m_pRest;
                    m_pRest = NULL;
                }
                else
                {
                    
                    StyleFabRestGroup(m_pRest);
                }
            }
            return;
        }

        



        if (m_bPlugin)
        {
            m_pGroup = new CAmdEdt_MainToolGroup(m_pHost, m_bVertical);
            for (size_t i = 0; i < m_vecPlugin.size(); ++i)
            {
                AddPluginItem(m_pGroup, (int)i);
            }
            if (m_pGroup->GetBtnCount() <= 0)
            {
                delete m_pGroup;
                m_pGroup = NULL;
                return;   
            }
            m_pGroup->SetBtnSpace(m_bVertical ? 4 : 6);
            m_pGroup->ShowTitle(FALSE, FALSE);
            m_pGroup->SetGroupVisible(TRUE);
            return;
        }

        const BOOL bVert = m_bVertical;
        m_pGroup = new CAmdEdt_MainToolGroup(m_pHost, bVert);
        



        if (amdcustom::BuildNamed(m_pHost, m_pGroup, m_arrItems, NULL) <= 0)
        {
            delete m_pGroup;
            m_pGroup = NULL;
            return;   
        }
        m_pGroup->SetBtnSpace(bVert ? 4 : 6);
        m_pGroup->ShowTitle(FALSE, FALSE);   
        m_pGroup->SetGroupVisible(TRUE);
    }

    
    





    void DrawFabIcon(CAmdEdt_TitleBtn* pBtn, Gdiplus::Graphics& g, CDC* pDC,
                     IPDF_WindowsDevice* pWinDC, BOOL bAllowBg)
    {
        if (pBtn == NULL || pWinDC == NULL)
        {
            return;
        }
        CRect rc;
        pBtn->GetRect(rc);
        if (rc.IsRectEmpty())
        {
            return;
        }
        const BOOL bSel = pBtn->IsCheck();
        const BOOL bHover = pBtn->IsHovering() || ((CAmdEdt_TitleBtn*)m_pHoverBtn == pBtn);
        if (bAllowBg && (bSel || bHover))
        {
            









            CSkinMgr* pSkinMgr = CSkinMgr::Get();
            const Gdiplus::Color clr = (pSkinMgr != NULL)
                ? (bSel ? pSkinMgr->m_clrMainToolbarBtnChecked
                        : pSkinMgr->m_clrMainToolbarBtnHovering)
                : (bSel ? pBtn->GetSelBg() : pBtn->GetHoverBg());
            if (clr.GetA() > 0)
            {
                CSkinMgr::DrawRoundRect(g, rc, 4.3f, 0, clr, TRUE, clr);
            }
        }
        IPDF_DIBitmap* pBmp = pBtn->GetIconBitmap(bHover && !bSel, bSel);
        if (pBmp != NULL)
        {
            
            IPDF_DIBitmap* pDraw = m_bLarge ? ScaledIcon(pBmp) : pBmp;
            if (pDraw == NULL)
            {
                pDraw = pBmp;
            }
            const int iw = pDraw->GetWidth();
            const int ih = pDraw->GetHeight();
            const int x = rc.left + (rc.Width() - iw) / 2;
            const int y = rc.top + (rc.Height() - ih) / 2;
            pWinDC->SetDIBits(pDraw, x, y);
        }
    }

    






    BOOL IsTriggerChecked()
    {
        if (m_pTrigger == NULL || m_pTrigger->GetBtnCount() <= 0)
        {
            return FALSE;
        }
        CAmdEdt_TitleBtn* pBtn = m_pTrigger->GetBtn(0);
        return (pBtn != NULL && pBtn->IsCheck()) ? TRUE : FALSE;
    }

    void DrawFabCircle(Gdiplus::Graphics& g)
    {
        if (m_pHost == NULL || m_pHost->GetSafeHwnd() == NULL)
        {
            return;
        }
        CRect rc;
        m_pHost->GetClientRect(&rc);
        CSkinMgr* pSkinMgr = CSkinMgr::Get();
        if (pSkinMgr == NULL || rc.IsRectEmpty())
        {
            return;
        }
        const Gdiplus::Color clrBall = IsTriggerChecked()
            ? pSkinMgr->m_clrMainToolbarBtnChecked
            : pSkinMgr->m_clrMainToolBarBg;
        Gdiplus::SolidBrush bg(Gdiplus::Color(
            clrBall.GetA(), clrBall.GetR(), clrBall.GetG(), clrBall.GetB()));
        Gdiplus::Pen pen(Gdiplus::Color(
            pSkinMgr->m_clrMainToolBarBorder.GetA(),
            pSkinMgr->m_clrMainToolBarBorder.GetR(),
            pSkinMgr->m_clrMainToolBarBorder.GetG(),
            pSkinMgr->m_clrMainToolBarBorder.GetB()), 1.0f);
        





        const int D = FabDiameter();
        if (D <= 0)
        {
            return;
        }
        








        




        const Gdiplus::RectF rFill(-1.0f, -1.0f, (REAL)D + 2, (REAL)D + 2);
        const Gdiplus::RectF rBorder(1.0f, 1.0f, (REAL)D - 2, (REAL)D - 2);
        g.FillEllipse(&bg, rFill);
        g.DrawEllipse(&pen, rBorder);
    }

    



    





    static void BuildThermoPolygon(Gdiplus::GraphicsPath& path,
                                   Gdiplus::REAL ox, Gdiplus::REAL oy,
                                   Gdiplus::REAL d, Gdiplus::REAL s, Gdiplus::REAL tot,
                                   BOOL bDown = TRUE)
    {
        Gdiplus::PointF pts[2 * 76 + 8];
        int n = 0;
        BuildThermoPoints(pts, n, ox, oy, d, s, tot);
        if (n > 0)
        {
            if (!bDown)
            {
                for (int i = 0; i < n; ++i)
                {
                    pts[i].Y = tot - pts[i].Y;   
                }
            }
            path.AddPolygon(pts, n);
        }
    }

    
    static void BuildThermoPoints(Gdiplus::PointF* pts, int& n,
                                  Gdiplus::REAL ox, Gdiplus::REAL oy,
                                  Gdiplus::REAL d, Gdiplus::REAL s, Gdiplus::REAL tot)
    {
        n = 0;
        const Gdiplus::REAL PI = 3.14159265358979323846f;
        const Gdiplus::REAL rr = d / 2.0f;
        const Gdiplus::REAL half = s / 2.0f;
        if (rr <= 0 || half <= 0 || tot <= d)
        {
            return;
        }
        const Gdiplus::REAL neck =
            rr + (Gdiplus::REAL)sqrt((double)max(0.0f, rr * rr - half * half));
        const Gdiplus::REAL aLeft = (Gdiplus::REAL)atan2((double)(neck - rr), (double)(-half));
        const Gdiplus::REAL aRight = (Gdiplus::REAL)atan2((double)(neck - rr), (double)(half));
        Gdiplus::REAL a0 = aLeft;
        if (a0 < 0) a0 += 2 * PI;
        Gdiplus::REAL a1 = aRight;
        if (a1 < 0) a1 += 2 * PI;
        while (a1 <= a0) a1 += 2 * PI;   

        const int N = 72;
        for (int i = 0; i <= N; ++i)
        {
            const Gdiplus::REAL a = a0 + (a1 - a0) * (Gdiplus::REAL)i / (Gdiplus::REAL)N;
            pts[n].X = ox + rr + rr * (Gdiplus::REAL)cos((double)a);
            pts[n].Y = oy + rr + rr * (Gdiplus::REAL)sin((double)a);
            ++n;
        }
        pts[n].X = ox + rr + half;   
        pts[n].Y = oy + tot - half;
        ++n;
        for (int i = 1; i <= N; ++i) 
        {
            const Gdiplus::REAL a = PI * (Gdiplus::REAL)i / (Gdiplus::REAL)N;
            pts[n].X = ox + rr + half * (Gdiplus::REAL)cos((double)a);
            pts[n].Y = oy + tot - half + half * (Gdiplus::REAL)sin((double)a);
            ++n;
        }
    }

    



    static void BuildThermoPolygonH(Gdiplus::GraphicsPath& path,
                                    Gdiplus::REAL total, Gdiplus::REAL d, Gdiplus::REAL s,
                                    int nExpand)
    {
        



        Gdiplus::PointF pts[2 * 76 + 8];
        int n = 0;
        BuildThermoPoints(pts, n, 0, 0, d, s, total);
        if (n <= 0)
        {
            return;
        }
        for (int i = 0; i < n; ++i)
        {
            const Gdiplus::REAL x = pts[i].X;
            const Gdiplus::REAL y = pts[i].Y;
            if (nExpand == 2)
            {
                pts[i].X = total - y;   
                pts[i].Y = x;
            }
            else
            {
                pts[i].X = y;           
                pts[i].Y = d - x;
            }
        }
        path.AddPolygon(pts, n);
    }

    void DrawFabThermometer(Gdiplus::Graphics& g)
    {
        if (m_pHost == NULL || m_pHost->GetSafeHwnd() == NULL || m_pRest == NULL)
        {
            return;
        }
        CSkinMgr* pSkinMgr = CSkinMgr::Get();
        if (pSkinMgr == NULL)
        {
            return;
        }
        const REAL D = (REAL)FabDiameter();
        const REAL S = (REAL)m_nStemW;
        const REAL total = (REAL)m_nTotalH;
        if (D <= 0 || S <= 0 || total <= D)
        {
            return;
        }
        
        if (IsHorizontal())
        {
            Gdiplus::GraphicsPath path;
            BuildThermoPolygonH(path, total, D, S, m_nExpand);
            Gdiplus::SolidBrush bg(Gdiplus::Color(
                pSkinMgr->m_clrMainToolBarBg.GetA(),
                pSkinMgr->m_clrMainToolBarBg.GetR(),
                pSkinMgr->m_clrMainToolBarBg.GetG(),
                pSkinMgr->m_clrMainToolBarBg.GetB()));
            Gdiplus::Pen penBg(Gdiplus::Color(
                pSkinMgr->m_clrMainToolBarBg.GetA(),
                pSkinMgr->m_clrMainToolBarBg.GetR(),
                pSkinMgr->m_clrMainToolBarBg.GetG(),
                pSkinMgr->m_clrMainToolBarBg.GetB()), 2.0f);
            Gdiplus::Pen pen(Gdiplus::Color(
                pSkinMgr->m_clrMainToolBarBorder.GetA(),
                pSkinMgr->m_clrMainToolBarBorder.GetR(),
                pSkinMgr->m_clrMainToolBarBorder.GetG(),
                pSkinMgr->m_clrMainToolBarBorder.GetB()), 1.0f);
            penBg.SetLineJoin(Gdiplus::LineJoinRound);
            pen.SetLineJoin(Gdiplus::LineJoinRound);
            g.FillPath(&bg, &path);
            g.DrawPath(&penBg, &path);
            
            if (IsTriggerChecked())
            {
                const REAL ballX = (m_nExpand == 3) ? 0.0f : (total - D);
                const Gdiplus::Color c = pSkinMgr->m_clrMainToolbarBtnChecked;
                Gdiplus::SolidBrush ballBg(Gdiplus::Color(c.GetA(), c.GetR(), c.GetG(), c.GetB()));
                g.FillEllipse(&ballBg, Gdiplus::RectF(ballX - 1.0f, -1.0f, D + 2.0f, D + 2.0f));
            }
            g.DrawPath(&pen, &path);
            return;
        }
        




        auto buildPath = [&](Gdiplus::GraphicsPath& path, REAL ox, REAL oy,
                             REAL d, REAL s, REAL tot) {
            BuildThermoPolygon(path, ox, oy, d, s, tot, m_bExpandDown);
        };

        Gdiplus::GraphicsPath path;
        buildPath(path, 0, 0, D, S, total);

        Gdiplus::SolidBrush bg(Gdiplus::Color(
            pSkinMgr->m_clrMainToolBarBg.GetA(),
            pSkinMgr->m_clrMainToolBarBg.GetR(),
            pSkinMgr->m_clrMainToolBarBg.GetG(),
            pSkinMgr->m_clrMainToolBarBg.GetB()));
        Gdiplus::Pen penBg(Gdiplus::Color(
            pSkinMgr->m_clrMainToolBarBg.GetA(),
            pSkinMgr->m_clrMainToolBarBg.GetR(),
            pSkinMgr->m_clrMainToolBarBg.GetG(),
            pSkinMgr->m_clrMainToolBarBg.GetB()), 2.0f);
        Gdiplus::Pen pen(Gdiplus::Color(
            pSkinMgr->m_clrMainToolBarBorder.GetA(),
            pSkinMgr->m_clrMainToolBarBorder.GetR(),
            pSkinMgr->m_clrMainToolBarBorder.GetG(),
            pSkinMgr->m_clrMainToolBarBorder.GetB()), 1.0f);
        




        penBg.SetLineJoin(Gdiplus::LineJoinRound);
        pen.SetLineJoin(Gdiplus::LineJoinRound);

        g.FillPath(&bg, &path);
        
        
        g.DrawPath(&penBg, &path);
        
        if (IsTriggerChecked())
        {
            const REAL bulbTop = m_bExpandDown ? 0.0f : (total - D);
            const Gdiplus::Color c = pSkinMgr->m_clrMainToolbarBtnChecked;
            Gdiplus::SolidBrush ballBg(Gdiplus::Color(c.GetA(), c.GetR(), c.GetG(), c.GetB()));
            g.FillEllipse(&ballBg, Gdiplus::RectF(-1.0f, bulbTop - 1.0f, D + 2.0f, D + 2.0f));
        }

        
        if (D > 4 && S > 4 && total > 6)
        {
            Gdiplus::GraphicsPath border;
            buildPath(border, 1, 1, D - 2, S - 2, total - 2);
            g.DrawPath(&pen, &border);
        }
    }

    CWnd* m_pHost;
    amdfloat::CBar* m_pBar;
    CAmdEdt_MainToolGroup* m_pGroup;    
    CAmdEdt_MainToolGroup* m_pTrigger;  
    CAmdEdt_MainToolGroup* m_pRest;     
    CAmdEdt_MainToolBtn* m_pHoverBtn;
    CStringArray m_arrItems;
    
    BOOL m_bPlugin;
    std::vector<PluginItemView> m_vecPlugin;
    
    std::vector<std::pair<IPDF_DIBitmap*, IPDF_DIBitmap*> > m_arrScaledIcons;
    CRect m_rcContent;
    int m_nTotalH;
    int m_nStemW;
    BOOL m_bToolbar;
    BOOL m_bVertical;
    BOOL m_bSideRight;
    BOOL m_bLarge;
    BOOL m_bExpandDown;
    int  m_nExpand;   
    BOOL IsHorizontal() const { return m_nExpand == 2 || m_nExpand == 3; }
    BOOL m_bExpanded;
};









static void ParseSlot(const Json::Value& layout, const char* pszNode, Slot& slot)
{
    slot.bHas = FALSE;
    slot.bConfigHidden = FALSE;
    slot.arrHiddenItems.RemoveAll();
    slot.bHasPos = FALSE;
    slot.nOffX = 0;
    slot.nOffY = 0;
    slot.nVAnchor = 0;
    slot.arrItems.RemoveAll();
    slot.bVertical = FALSE;
    slot.bSideRight = FALSE;
    slot.bAlignCenter = FALSE;
    slot.nAnchor = -1;
    slot.bLarge = FALSE;
    slot.bExpandDown = TRUE;

    const Json::Value& node = layout[pszNode];
    if (!node.isObject())
    {
        return;
    }

    CStringArray arr;
    ReadItems(node, arr);
    if (arr.GetSize() <= 0)
    {
        return;   
    }

    





    {
        const Json::Value& state = layout["container_state"][pszNode];
        if (state.isObject())
        {
            const Json::Value& hidden = state["hidden"];
            if (hidden.isBool() && hidden.asBool())
            {
                slot.bConfigHidden = TRUE;
            }
            const Json::Value& hiddenItems = state["hidden_items"];
            if (hiddenItems.isArray())
            {
                for (Json::ArrayIndex i = 0; i < hiddenItems.size(); ++i)
                {
                    if (hiddenItems[i].isString())
                    {
                        slot.arrHiddenItems.Add(CString(hiddenItems[i].asString().c_str()));
                    }
                }
            }
        }
    }
    if (slot.arrHiddenItems.GetSize() > 0)
    {
        CStringArray visible;
        for (int i = 0; i < arr.GetSize(); ++i)
        {
            BOOL bHidden = FALSE;
            for (int j = 0; j < slot.arrHiddenItems.GetSize(); ++j)
            {
                if (arr[i] == slot.arrHiddenItems[j])
                {
                    bHidden = TRUE;
                    break;
                }
            }
            if (!bHidden)
            {
                visible.Add(arr[i]);
            }
        }
        arr.Copy(visible);
    }
    
    if (arr.GetSize() <= 0)
    {
        slot.bConfigHidden = TRUE;
    }

    



    {
        const Json::Value& pos = layout["floating_position"][pszNode];
        if (pos.isObject())
        {
            const Json::Value& off = pos["offset"];
            if (off.isObject())
            {
                if (off["x"].isNumeric())
                {
                    slot.nOffX = (int)off["x"].asDouble();
                }
                if (off["y"].isNumeric())
                {
                    slot.nOffY = (int)off["y"].asDouble();
                }
            }
            const Json::Value& va = pos["vertical_anchor"];
            if (va.isString())
            {
                if (strcmp(va.asCString(), "top") == 0) slot.nVAnchor = 1;
                else if (strcmp(va.asCString(), "middle") == 0) slot.nVAnchor = 2;
                else if (strcmp(va.asCString(), "bottom") == 0) slot.nVAnchor = 3;
            }
            slot.bHasPos = (slot.nOffX != 0 || slot.nOffY != 0 || slot.nVAnchor != 0);
        }
    }

    const Json::Value& side = node["side"];
    const Json::Value& orientation = node["orientation"];
    const Json::Value& iconSize = node["icon_size"];
    const Json::Value& expand = node["expand"];

    







    slot.bVertical = (orientation.isString()
                      && strcmp(orientation.asCString(), "vertical") == 0) ? TRUE : FALSE;
    slot.bSideRight = (side.isString() && strcmp(side.asCString(), "right") == 0) ? TRUE : FALSE;
    




    {
        const Json::Value& align = node["align"];
        slot.bAlignCenter = (align.isString() && strcmp(align.asCString(), "center") == 0) ? TRUE : FALSE;
    }
    slot.bLarge = (iconSize.isString() && strcmp(iconSize.asCString(), "large") == 0) ? TRUE : FALSE;
    slot.bExpandDown = (expand.isString() && strcmp(expand.asCString(), "up") == 0) ? FALSE : TRUE;
    slot.nExpand = slot.bExpandDown ? 0 : 1;
    
    if (!slot.bToolbar)
    {
        if (slot.bAlignCenter)
        {
            slot.nAnchor = (slot.nVAnchor == 3) ? 4 : 1;
        }
        else if (!slot.bSideRight)
        {
            slot.nAnchor = (slot.nVAnchor == 3) ? 3 : (slot.nVAnchor == 2 ? 6 : 0);
        }
        else
        {
            slot.nAnchor = (slot.nVAnchor == 3) ? 5 : (slot.nVAnchor == 2 ? 7 : 2);
        }
    }
    slot.arrItems.Copy(arr);
    slot.bHas = TRUE;
}








static void ParseFloatingButtonElement(const Json::Value& el, Slot& slot)
{
    slot.bHas = FALSE;
    slot.bToolbar = FALSE;
    slot.bVertical = FALSE;
    slot.bSideRight = FALSE;
    slot.bAlignCenter = FALSE;
    slot.nAnchor = -1;
    slot.bLarge = FALSE;
    slot.bExpandDown = TRUE;
    slot.nExpand = 0;
    slot.bConfigHidden = FALSE;
    slot.arrHiddenItems.RemoveAll();
    slot.bHasPos = FALSE;
    slot.nOffX = 0;
    slot.nOffY = 0;
    slot.nVAnchor = 0;
    slot.arrItems.RemoveAll();

    if (!el.isObject())
    {
        return;
    }
    CStringArray arr;
    ReadItems(el, arr);
    if (arr.GetSize() <= 0)
    {
        return;
    }

    const Json::Value& anchor = el["anchor"];
    const CStringA a = anchor.isString() ? anchor.asCString() : "";
    slot.bSideRight = (strstr(a, "left") != NULL) ? FALSE : TRUE;
    if (strstr(a, "middle") != NULL)
    {
        slot.nVAnchor = 1;
    }
    else if (strncmp(a, "bottom", 6) == 0)
    {
        slot.nVAnchor = 2;
    }
    else
    {
        slot.nVAnchor = 0;
    }
    
    if (strcmp(a, "top-left") == 0) slot.nAnchor = 0;
    else if (strcmp(a, "top") == 0) slot.nAnchor = 1;
    else if (strcmp(a, "top-right") == 0) slot.nAnchor = 2;
    else if (strcmp(a, "bottom-left") == 0) slot.nAnchor = 3;
    else if (strcmp(a, "bottom") == 0) slot.nAnchor = 4;
    else if (strcmp(a, "bottom-right") == 0) slot.nAnchor = 5;
    else if (strcmp(a, "left-middle") == 0) slot.nAnchor = 6;
    else if (strcmp(a, "right-middle") == 0) slot.nAnchor = 7;
    else slot.nAnchor = 2;

    const Json::Value& expand = el["expand"];
    const CStringA e = expand.isString() ? expand.asCString() : "down";
    slot.nExpand = (strcmp(e, "up") == 0) ? 1
                  : (strcmp(e, "left") == 0) ? 2
                  : (strcmp(e, "right") == 0) ? 3 : 0;
    slot.bExpandDown = (slot.nExpand == 0) ? TRUE : FALSE;

    const Json::Value& iconSize = el["icon_size"];
    slot.bLarge = (iconSize.isString()
                   && strcmp(iconSize.asCString(), "large") == 0) ? TRUE : FALSE;

    const Json::Value& off = el["offset"];
    if (off.isObject())
    {
        const Json::Value& x = off["x"];
        const Json::Value& y = off["y"];
        if (x.isInt() || x.isDouble())
        {
            slot.nOffX = x.asInt();
            slot.bHasPos = TRUE;
        }
        if (y.isInt() || y.isDouble())
        {
            slot.nOffY = y.asInt();
            slot.bHasPos = TRUE;
        }
    }

    const Json::Value& hidden = el["hidden"];
    if (hidden.isBool() && hidden.asBool())
    {
        slot.bConfigHidden = TRUE;
    }
    const Json::Value& hiddenItems = el["hidden_items"];
    if (hiddenItems.isArray())
    {
        for (Json::ArrayIndex i = 0; i < hiddenItems.size(); ++i)
        {
            if (hiddenItems[i].isString())
            {
                slot.arrHiddenItems.Add(CString(hiddenItems[i].asString().c_str()));
            }
        }
    }

    CStringArray visible;
    for (int i = 0; i < arr.GetSize(); ++i)
    {
        BOOL bHidden = FALSE;
        for (int j = 0; j < slot.arrHiddenItems.GetSize(); ++j)
        {
            if (arr[i] == slot.arrHiddenItems[j])
            {
                bHidden = TRUE;
                break;
            }
        }
        if (!bHidden)
        {
            visible.Add(arr[i]);
        }
    }
    if (visible.GetSize() <= 0)
    {
        return;
    }
    slot.arrItems.Copy(visible);
    slot.bHas = TRUE;
}









static BOOL ParseToolbarElement(const Json::Value& el, Slot& slot)
{
    slot.bHas = FALSE;
    slot.bToolbar = TRUE;
    slot.bVertical = FALSE;
    slot.bSideRight = FALSE;
    slot.bAlignCenter = FALSE;
    slot.nAnchor = -1;
    slot.bLarge = FALSE;
    slot.bExpandDown = TRUE;
    slot.nExpand = 0;
    slot.bConfigHidden = FALSE;
    slot.arrHiddenItems.RemoveAll();
    slot.bHasPos = FALSE;
    slot.nOffX = 0;
    slot.nOffY = 0;
    slot.nVAnchor = 0;
    slot.arrItems.RemoveAll();

    if (!el.isObject())
    {
        return FALSE;
    }
    CStringArray arr;
    ReadItems(el, arr);
    if (arr.GetSize() <= 0)
    {
        return FALSE;
    }

    const Json::Value& side = el["side"];
    slot.bSideRight = (side.isString() && strcmp(side.asCString(), "right") == 0) ? TRUE : FALSE;
    const Json::Value& align = el["align"];
    slot.bAlignCenter = (align.isString() && strcmp(align.asCString(), "center") == 0) ? TRUE : FALSE;
    const Json::Value& orientation = el["orientation"];
    slot.bVertical = (orientation.isString()
                      && strcmp(orientation.asCString(), "vertical") == 0) ? TRUE : FALSE;
    const Json::Value& iconSize = el["icon_size"];
    slot.bLarge = (iconSize.isString()
                   && strcmp(iconSize.asCString(), "large") == 0) ? TRUE : FALSE;

    const Json::Value& va = el["vertical_anchor"];
    if (va.isString())
    {
        if (strcmp(va.asCString(), "top") == 0) slot.nVAnchor = 1;
        else if (strcmp(va.asCString(), "middle") == 0) slot.nVAnchor = 2;
        else if (strcmp(va.asCString(), "bottom") == 0) slot.nVAnchor = 3;
    }
    const Json::Value& off = el["offset"];
    if (off.isObject())
    {
        if (off["x"].isNumeric())
        {
            slot.nOffX = (int)off["x"].asDouble();
        }
        if (off["y"].isNumeric())
        {
            slot.nOffY = (int)off["y"].asDouble();
        }
    }
    slot.bHasPos = (slot.nOffX != 0 || slot.nOffY != 0 || slot.nVAnchor != 0);

    if (el["hidden"].isBool() && el["hidden"].asBool())
    {
        slot.bConfigHidden = TRUE;
    }
    const Json::Value& hiddenItems = el["hidden_items"];
    if (hiddenItems.isArray())
    {
        for (Json::ArrayIndex i = 0; i < hiddenItems.size(); ++i)
        {
            if (hiddenItems[i].isString())
            {
                slot.arrHiddenItems.Add(CString(hiddenItems[i].asString().c_str()));
            }
        }
    }

    CStringArray visible;
    for (int i = 0; i < arr.GetSize(); ++i)
    {
        BOOL bHidden = FALSE;
        for (int j = 0; j < slot.arrHiddenItems.GetSize(); ++j)
        {
            if (arr[i] == slot.arrHiddenItems[j])
            {
                bHidden = TRUE;
                break;
            }
        }
        if (!bHidden)
        {
            visible.Add(arr[i]);
        }
    }
    if (visible.GetSize() <= 0)
    {
        return FALSE;
    }
    slot.arrItems.Copy(visible);
    slot.bHas = TRUE;
    return TRUE;
}

void ApplyFromConfigBody(const CStringA& aBody)
{
    InitSlots();
    Reset();   

    Json::Value root;
    if (!ParseJsonObject(aBody, root))
    {
        return;
    }

    const Json::Value& layout = root["config"]["layout"];

    






    int nBars = 0;
    const Json::Value& bars = layout["floating_toolbars"];
    if (bars.isArray() && bars.size() > 0)
    {
        for (Json::ArrayIndex i = 0; i < bars.size() && nBars < kMaxSlots; ++i)
        {
            if (ParseToolbarElement(bars[i], g_slots[nBars]))
            {
                ++nBars;
            }
        }
    }
    else
    {
        ParseSlot(layout, "floating_toolbar", g_slots[0]);
        nBars = 1;
    }

    



    const Json::Value& balls = layout["floating_buttons"];
    if (balls.isArray() && balls.size() > 0)
    {
        int n = 0;
        for (Json::ArrayIndex i = 0;
             i < balls.size() && nBars + n < kMaxSlots; ++i, ++n)
        {
            ParseFloatingButtonElement(balls[i], g_slots[nBars + n]);
        }
        g_slotCount = nBars + n;
    }
    else
    {
        ParseSlot(layout, "floating_button", g_slots[nBars]);
        g_slotCount = nBars + 1;
    }
    if (g_slotCount > kMaxSlots)
    {
        g_slotCount = kMaxSlots;
    }
}

void Reset()
{
    InitSlots();
    for (int i = 0; i < kMaxSlots; ++i)
    {
        Slot& s = g_slots[i];
        s.bHas = FALSE;
        s.bVertical = FALSE;
        s.bSideRight = FALSE;
        s.bAlignCenter = FALSE;
        s.nAnchor = -1;
        s.bLarge = FALSE;
        s.bExpandDown = TRUE;
        s.nExpand = 0;
        s.bConfigHidden = FALSE;
        s.arrHiddenItems.RemoveAll();
        s.bHasPos = FALSE;
        s.nOffX = 0;
        s.nOffY = 0;
        s.nVAnchor = 0;
        s.arrItems.RemoveAll();
        if (s.pContent != NULL)
        {
            CStringArray empty;
            s.pContent->ApplyConfig(s.bToolbar, FALSE, FALSE, FALSE, TRUE, 0, empty);
        }
        if (s.pBar != NULL && s.pBar->GetSafeHwnd() != NULL)
        {
            s.pBar->Hide();
        }
    }
}

void Destroy()
{
    InitSlots();
    for (int i = 0; i < kMaxSlots; ++i)
    {
        Slot& s = g_slots[i];
        if (s.pBar != NULL)
        {
            if (s.pBar->GetSafeHwnd() != NULL)
            {
                s.pBar->DestroyWindow();
            }
            delete s.pBar;
            s.pBar = NULL;
        }
        if (s.pContent != NULL)
        {
            delete s.pContent;
            s.pContent = NULL;
        }
        s.bEverSynced = FALSE;
        s.bLastWant = FALSE;
        s.bHiddenInitialized = FALSE;
        s.bLastConfigHidden = FALSE;
    }
    
    for (int i = 0; i < g_pluginSlotCount; ++i)
    {
        DestroyPluginSlot(g_pluginSlots[i]);
        ResetPluginSlot(g_pluginSlots[i]);
    }
    g_pluginSlotCount = 0;
}

BOOL IsEnabled()
{
    InitSlots();
    for (int i = 0; i < kMaxSlots; ++i)
    {
        if (g_slots[i].bHas)
        {
            return TRUE;
        }
    }
    return FALSE;
}

BOOL IsDismissed()
{
    InitSlots();
    BOOL bAny = FALSE;
    for (int i = 0; i < kMaxSlots; ++i)
    {
        Slot& s = g_slots[i];
        if (s.pBar == NULL)
        {
            continue;
        }
        bAny = TRUE;
        if (!s.pBar->IsDismissedByUser())
        {
            return FALSE;   
        }
    }
    return bAny ? TRUE : FALSE;   
}

void SetDismissed(BOOL b)
{
    InitSlots();
    for (int i = 0; i < kMaxSlots; ++i)
    {
        Slot& s = g_slots[i];
        if (s.pBar != NULL)
        {
            s.pBar->SetDismissedByUser(b);
        }
    }
    SyncToMainFrame();
}

BOOL IsShowing()
{
    InitSlots();
    for (int i = 0; i < kMaxSlots; ++i)
    {
        Slot& s = g_slots[i];
        if (s.pBar != NULL && s.pBar->IsShowing())
        {
            return TRUE;
        }
    }
    for (int i = 0; i < g_pluginSlotCount; ++i)
    {
        Slot& s = g_pluginSlots[i];
        if (s.pBar != NULL && s.pBar->IsShowing())
        {
            return TRUE;
        }
    }
    return FALSE;
}

CRect BlockerRect()
{
    CRect rc(0, 0, 0, 0);
    for (int i = 0; i < kMaxSlots; ++i)
    {
        Slot& s = g_slots[i];
        if (s.pBar != NULL && s.pBar->IsShowing() && s.pBar->GetSafeHwnd() != NULL)
        {
            s.pBar->GetWindowRect(&rc);
            return rc;   
        }
    }
    return rc;
}

int BlockerRects(CRect* pOut, int nMax)
{
    if (pOut == NULL || nMax <= 0)
    {
        return 0;
    }
    InitSlots();
    int n = 0;
    for (int i = 0; i < kMaxSlots && n < nMax; ++i)
    {
        Slot& s = g_slots[i];
        if (s.pBar != NULL && s.pBar->IsShowing() && s.pBar->GetSafeHwnd() != NULL)
        {
            s.pBar->GetWindowRect(&pOut[n]);
            n++;
        }
    }
    
    for (int i = 0; i < g_pluginSlotCount && n < nMax; ++i)
    {
        Slot& s = g_pluginSlots[i];
        if (s.pBar != NULL && s.pBar->IsShowing() && s.pBar->GetSafeHwnd() != NULL)
        {
            s.pBar->GetWindowRect(&pOut[n]);
            n++;
        }
    }
    return n;
}












static void AvoidOverlaps(CMainFrame* pFrm, CWnd* pHost, const Slot& s,
                          CSize sz, CPoint& pt)
{
    if (pFrm == NULL || pHost == NULL || sz.cx <= 0 || sz.cy <= 0)
    {
        return;
    }
    int nDir = 0;   
    if (!s.bToolbar && s.nAnchor >= 0)
    {
        switch (s.nAnchor)
        {
        case 3: case 4: case 5: nDir = 1; break;   
        case 6: nDir = 2; break;                   
        case 7: nDir = 3; break;                   
        default: nDir = 0; break;                  
        }
    }
    else
    {
        nDir = (s.nVAnchor == 3) ? 1 : 0;
    }

    






    CRect arr[16];
    int n = 0;
    if (pFrm->GetFloatHostToolBarVisible(pHost))
    {
        const CRect rcViewBar = pFrm->GetFloatHostToolBarPos(pHost);
        if (!rcViewBar.IsRectEmpty())
        {
            arr[n++] = rcViewBar;
        }
    }
    const CRect rcFind = pFrm->GetFloatHostFindRect(pHost);
    if (!rcFind.IsRectEmpty() && n < 16)
    {
        arr[n++] = rcFind;
    }
    
    CRect arrBuiltin[3];
    const int nb = amdfloatbars::BuiltinBlockerRects(arrBuiltin, 3);
    for (int i = 0; i < nb && n < 16; ++i)
    {
        arr[n++] = arrBuiltin[i];
    }
    








    for (int i = 0; i < g_slotCount && n < 16; ++i)
    {
        Slot& other = g_slots[i];
        if (&other == &s || other.pBar == NULL || other.pBar->GetSafeHwnd() == NULL
            || !other.pBar->IsShowing()
            || !::IsWindowVisible(other.pBar->GetSafeHwnd()))
        {
            continue;
        }
        const CRect rcOther = other.pBar->ContentRectScreen();
        if (!rcOther.IsRectEmpty())
        {
            arr[n++] = rcOther;
        }
    }
    
    for (int i = 0; i < g_pluginSlotCount && n < 16; ++i)
    {
        Slot& other = g_pluginSlots[i];
        if (&other == &s || other.pBar == NULL || other.pBar->GetSafeHwnd() == NULL
            || !other.pBar->IsShowing()
            || !::IsWindowVisible(other.pBar->GetSafeHwnd()))
        {
            continue;
        }
        const CRect rcOther = other.pBar->ContentRectScreen();
        if (!rcOther.IsRectEmpty())
        {
            arr[n++] = rcOther;
        }
    }

    



    int mh = 0, mv = 0;
    s.pBar->ContentMargins(&mh, &mv);
    const int cw = max(1, sz.cx - 2 * mh);
    const int ch = max(1, sz.cy - 2 * mv);

    const int kGap = 8;
    for (int iter = 0; iter < 8; ++iter)
    {
        CRect rc(pt.x + mh, pt.y + mv, pt.x + mh + cw, pt.y + mv + ch);
        BOOL bHit = FALSE;
        for (int i = 0; i < n; ++i)
        {
            CRect rcHit;
            rcHit.IntersectRect(rc, arr[i]);
            if (rcHit.IsRectEmpty())
            {
                continue;
            }
            bHit = TRUE;
            switch (nDir)
            {
            case 0: pt.y = arr[i].bottom + kGap - mv; break;
            case 1: pt.y = arr[i].top - kGap - ch - mv; break;
            case 2: pt.x = arr[i].right + kGap - mh; break;
            default: pt.x = arr[i].left - kGap - cw - mh; break;
            }
            rc.SetRect(pt.x + mh, pt.y + mv, pt.x + mh + cw, pt.y + mv + ch);
        }
        if (!bHit)
        {
            break;
        }
    }
}





static void SyncSlot(Slot& s, CMainFrame* pFrm, CWnd* pHost)
{
    
    if (s.pBar == NULL)
    {
        s.pContent = new CCustomFloatContent;
        s.pBar = new amdfloat::CBar;
        CWnd* pParent = (pHost != NULL) ? pHost : pFrm;
        CWnd* pWork = (pHost != NULL) ? pHost : pFrm->GetMDIClientAreaWnd();
        if (!s.pBar->Create(s.csRegKey, s.pContent, pParent, pWork))
        {
            delete s.pBar;
            s.pBar = NULL;
            delete s.pContent;
            s.pContent = NULL;
            return;
        }
    }
    if (s.bPlugin)
    {
        s.pContent->ApplyPluginConfig(s.bToolbar, s.bVertical, s.bSideRight, s.bLarge,
                                      s.bExpandDown, s.nExpand, s.vecPlugin);
    }
    else
    {
        s.pContent->ApplyConfig(s.bToolbar, s.bVertical, s.bSideRight, s.bLarge,
                                s.bExpandDown, s.nExpand, s.arrItems);
    }

    if (pHost != NULL)
    {
        s.pBar->SetParentView(pHost);
        s.pBar->SetWorkArea(pHost);
    }
    else
    {
        s.pBar->SetWorkArea(pFrm->GetMDIClientAreaWnd());
    }

    
    
    if (s.bToolbar && !s.bVertical)
    {
        const CRect rcViewBar = pFrm->GetFloatHostToolBarPos(pHost);
        s.pBar->SetPreferredHeight(rcViewBar.IsRectEmpty() ? 0 : rcViewBar.Height());
    }
    else
    {
        s.pBar->SetPreferredHeight(0);
    }

    
    if (s.bEverSynced && !s.bLastWant && s.bHas)
    {
        s.pBar->SetDismissedByUser(FALSE);
    }
    s.bLastWant = s.bHas;
    s.bEverSynced = TRUE;

    



    if (s.bHiddenInitialized && s.bLastConfigHidden && !s.bConfigHidden)
    {
        s.pBar->SetDismissedByUser(FALSE);
    }
    s.bHiddenInitialized = TRUE;
    s.bLastConfigHidden = s.bConfigHidden;

    const int nItems = s.bPlugin ? (int)s.vecPlugin.size() : (int)s.arrItems.GetSize();
    const BOOL bShow = (s.bHas && !s.bConfigHidden && nItems > 0
                        && !s.pBar->IsDismissedByUser()
                        && pFrm->IsDocViewShown() && pHost != NULL) ? TRUE : FALSE;
    if (!bShow)
    {
        s.pBar->Hide();
        return;
    }
    s.pBar->Show();

    





    BOOL bApply = FALSE;
    if (s.bHasPos)
    {
        CAmdEdt_RegisterMgr reg;
        const int lastX = (int)reg.GetProfileInt(s.csRegKey, L"CfgOffX", (UINT)-99999);
        const int lastY = (int)reg.GetProfileInt(s.csRegKey, L"CfgOffY", (UINT)-99999);
        const int lastA = (int)reg.GetProfileInt(s.csRegKey, L"CfgAnchor", (UINT)-99999);
        












        const BOOL bSigChanged = (lastX != s.nOffX || lastY != s.nOffY || lastA != s.nVAnchor);
        const BOOL bMoved = (reg.GetProfileInt(s.csRegKey, L"Moved", 0) != 0);
        if (bSigChanged)
        {
            reg.WriteProfileInt(s.csRegKey, L"Moved", (UINT)0);
            bApply = TRUE;
        }
        else
        {
            bApply = !bMoved;
        }
    }
    else
    {
        bApply = !s.pBar->IsPlacedByUser();
    }

    if (bApply)
    {
        const CSize sz = s.pBar->BarSizePx();
        CRect rcView;
        pHost->GetClientRect(&rcView);
        pHost->ClientToScreen(&rcView);
        if (sz.cx > 0 && sz.cy > 0)
        {
            const int kInset = 12;
            









            const CRect rcViewBar = pFrm->GetFloatHostToolBarPos(pHost);
            CPoint pt(0, 0);
            if (!s.bToolbar && s.nAnchor >= 0)
            {
                











                const int nRowBottom = rcViewBar.IsRectEmpty() ? 0 : (rcViewBar.bottom + 8);
                const int yTop = max(rcView.top + kInset, nRowBottom);
                






                const BOOL bRowFree = !pFrm->GetFloatHostToolBarVisible(pHost);
                





                int nMarginH = 0, nMarginV = 0;
                s.pBar->ContentMargins(&nMarginH, &nMarginV);
                const int nMinBallTop = rcViewBar.IsRectEmpty()
                    ? (rcView.top + kInset)
                    : (rcViewBar.top + 4 - nMarginV);   
                int yRowCenter = rcViewBar.IsRectEmpty()
                    ? (rcView.top + kInset)
                    : (bRowFree ? (rcViewBar.top + (rcViewBar.Height() - sz.cy) / 2) : yTop);
                if (bRowFree && yRowCenter < nMinBallTop)
                {
                    yRowCenter = nMinBallTop;
                }
                const int cx = rcView.left + (rcView.Width() - sz.cx) / 2;
                const int cy = rcView.top + (rcView.Height() - sz.cy) / 2;
                switch (s.nAnchor)
                {
                case 0: pt = CPoint(rcView.left + kInset, yTop); break;
                case 1: pt = CPoint(cx, yRowCenter); break;
                case 2: pt = CPoint(rcView.right - sz.cx - kInset, yTop); break;
                case 3: pt = CPoint(rcView.left + kInset, rcView.bottom - sz.cy - kInset); break;
                case 4: pt = CPoint(cx, rcView.bottom - sz.cy - kInset); break;
                case 5: pt = CPoint(rcView.right - sz.cx - kInset, rcView.bottom - sz.cy - kInset); break;
                case 6: pt = CPoint(rcView.left + kInset, cy); break;
                default: pt = CPoint(rcView.right - sz.cx - kInset, cy); break;
                }
            }
            else
            {
                if (s.bAlignCenter)
                {
                    
                    pt.x = rcView.left + (rcView.Width() - sz.cx) / 2;
                }
                else
                {
                    pt.x = s.bSideRight ? (rcView.right - sz.cx - kInset)
                                        : (rcView.left + kInset);
                }
                if (s.nVAnchor == 1)
                {
                    





                    pt.y = rcViewBar.IsRectEmpty()
                        ? (rcView.top + kInset)
                        : (rcViewBar.top + (rcViewBar.Height() - sz.cy) / 2);
                }
                else if (s.nVAnchor == 2)
                {
                    pt.y = rcView.top + (rcView.Height() - sz.cy) / 2;
                }
                else if (s.nVAnchor == 3)
                {
                    pt.y = rcView.bottom - sz.cy - kInset;
                }
                else
                {
                    pt.y = rcViewBar.IsRectEmpty() ? (rcView.top + kInset)
                                                   : (rcViewBar.bottom + 8);
                }
            }
            









            pt.x += s.nOffX;
            pt.y += s.nOffY;
            AvoidOverlaps(pFrm, pHost, s, sz, pt);
            
            if (rcView.right - sz.cx >= rcView.left)
            {
                pt.x = max(rcView.left, min(pt.x, rcView.right - sz.cx));
            }
            if (rcView.bottom - sz.cy >= rcView.top)
            {
                pt.y = max(rcView.top, min(pt.y, rcView.bottom - sz.cy));
            }
            s.pBar->PlaceAtScreen(pt);

            







            if (s.bHasPos)
            {
                CAmdEdt_RegisterMgr reg;
                reg.WriteProfileInt(s.csRegKey, L"CfgOffX", (UINT)s.nOffX);
                reg.WriteProfileInt(s.csRegKey, L"CfgOffY", (UINT)s.nOffY);
                reg.WriteProfileInt(s.csRegKey, L"CfgAnchor", (UINT)s.nVAnchor);
            }
        }
    }
}








static void DestroyPluginSlot(Slot& s)
{
    if (s.pBar != NULL)
    {
        if (s.pBar->GetSafeHwnd() != NULL)
        {
            s.pBar->DestroyWindow();
        }
        delete s.pBar;
        s.pBar = NULL;
    }
    if (s.pContent != NULL)
    {
        delete s.pContent;
        s.pContent = NULL;
    }
    s.bHas = FALSE;
    s.bPlugin = FALSE;
    s.nPluginHandle = 0;
    s.vecPlugin.clear();
    s.bEverSynced = FALSE;
    s.bLastWant = FALSE;
    s.bHiddenInitialized = FALSE;
    s.bLastConfigHidden = FALSE;
}


static void ResetPluginSlot(Slot& s)
{
    s.bHas = FALSE;
    s.bToolbar = TRUE;
    s.bVertical = FALSE;
    s.bSideRight = FALSE;
    s.bAlignCenter = FALSE;
    s.nAnchor = -1;
    s.bLarge = FALSE;
    s.bExpandDown = TRUE;
    s.nExpand = 0;
    s.bConfigHidden = FALSE;
    s.arrHiddenItems.RemoveAll();
    s.bHasPos = FALSE;
    s.nOffX = 0;
    s.nOffY = 0;
    s.nVAnchor = 0;
    s.arrItems.RemoveAll();
    s.bPlugin = FALSE;
    s.nPluginHandle = 0;
    s.vecPlugin.clear();
    s.pContent = NULL;
    s.pBar = NULL;
    s.bEverSynced = FALSE;
    s.bLastWant = FALSE;
    s.bHiddenInitialized = FALSE;
    s.bLastConfigHidden = FALSE;
    s.csRegKey.Empty();
}


static void CopyPluginSlot(Slot& dst, const Slot& src)
{
    dst.bHas = src.bHas;
    dst.bToolbar = src.bToolbar;
    dst.bVertical = src.bVertical;
    dst.bSideRight = src.bSideRight;
    dst.bAlignCenter = src.bAlignCenter;
    dst.nAnchor = src.nAnchor;
    dst.bLarge = src.bLarge;
    dst.bExpandDown = src.bExpandDown;
    dst.nExpand = src.nExpand;
    dst.bConfigHidden = src.bConfigHidden;
    dst.arrHiddenItems.Copy(src.arrHiddenItems);
    dst.bHasPos = src.bHasPos;
    dst.nOffX = src.nOffX;
    dst.nOffY = src.nOffY;
    dst.nVAnchor = src.nVAnchor;
    dst.arrItems.Copy(src.arrItems);
    dst.bPlugin = src.bPlugin;
    dst.nPluginHandle = src.nPluginHandle;
    dst.vecPlugin = src.vecPlugin;
    dst.pContent = src.pContent;
    dst.pBar = src.pBar;
    dst.bEverSynced = src.bEverSynced;
    dst.bLastWant = src.bLastWant;
    dst.bHiddenInitialized = src.bHiddenInitialized;
    dst.bLastConfigHidden = src.bLastConfigHidden;
    dst.csRegKey = src.csRegKey;
}

static void FillPluginSlot(Slot& s, const AmdFloatEntryItem& e)
{
    s.bHas = TRUE;
    s.bPlugin = TRUE;
    s.nPluginHandle = e.nHandle;
    s.bToolbar = (e.kind == AMDFLOAT_TOOLBAR) ? TRUE : FALSE;
    
    s.bVertical = (s.bToolbar && e.orientation == 1) ? TRUE : FALSE;
    s.bLarge = (e.iconSize == 1) ? TRUE : FALSE;
    s.bExpandDown = (e.expand == 0) ? TRUE : FALSE;   
    s.nExpand = e.expand;
    s.nAnchor = e.anchor;
    
    s.bSideRight = (e.anchor == 2 || e.anchor == 5 || e.anchor == 7) ? TRUE : FALSE;
    s.bAlignCenter = (e.anchor == 1 || e.anchor == 4) ? TRUE : FALSE;
    s.nVAnchor = (e.anchor == 3 || e.anchor == 4 || e.anchor == 5) ? 3
                : (e.anchor == 6 || e.anchor == 7) ? 2 : 1;
    s.bConfigHidden = FALSE;
    s.bHasPos = FALSE;      
    s.nOffX = 0;
    s.nOffY = 0;
    s.vecPlugin.clear();
    for (size_t i = 0; i < e.items.size(); ++i)
    {
        PluginItemView v;
        v.handle        = e.items[i].handle;
        v.name          = e.items[i].name;
        v.title         = e.items[i].title;
        v.pIcon         = e.items[i].pIcon;
        v.pIconSelected = e.items[i].pIconSelected;
        s.vecPlugin.push_back(v);
    }
    s.csRegKey.Format(_T("PluginFloat_%d"), (int)e.nHandle);
}

static void SyncPluginSlots(CMainFrame* pFrm, CWnd* pHost)
{
    CAmdEdt_PluginRegistry& reg = CAmdEdt_PluginRegistry::Get();
    const int n = reg.CountFloatingEntries();

    
    for (int k = g_pluginSlotCount - 1; k >= 0; --k)
    {
        Slot& s = g_pluginSlots[k];
        bool bAlive = false;
        for (int i = 0; i < n; ++i)
        {
            AmdFloatEntryItem e;
            if (reg.GetFloatingEntry(i, &e) && e.nHandle == s.nPluginHandle)
            {
                bAlive = true;
                break;
            }
        }
        if (!bAlive)
        {
            DestroyPluginSlot(s);
            ResetPluginSlot(s);
            for (int j = k; j + 1 < g_pluginSlotCount; ++j)
            {
                CopyPluginSlot(g_pluginSlots[j], g_pluginSlots[j + 1]);
            }
            --g_pluginSlotCount;
            ResetPluginSlot(g_pluginSlots[g_pluginSlotCount]);
        }
    }

    
    for (int i = 0; i < n && g_pluginSlotCount < kMaxPluginSlots; ++i)
    {
        AmdFloatEntryItem e;
        if (!reg.GetFloatingEntry(i, &e))
        {
            continue;
        }
        Slot* pSlot = NULL;
        for (int k = 0; k < g_pluginSlotCount; ++k)
        {
            if (g_pluginSlots[k].nPluginHandle == e.nHandle)
            {
                pSlot = &g_pluginSlots[k];
                break;
            }
        }
        if (pSlot == NULL)
        {
            pSlot = &g_pluginSlots[g_pluginSlotCount++];
            ResetPluginSlot(*pSlot);
            pSlot->nPluginHandle = e.nHandle;
        }
        FillPluginSlot(*pSlot, e);
    }

    
    for (int k = 0; k < g_pluginSlotCount; ++k)
    {
        SyncSlot(g_pluginSlots[k], pFrm, pHost);
    }
}

void SyncToMainFrame()
{
    InitSlots();
    CMainFrame* pFrm = (CMainFrame*)AfxGetMainWnd();
    if (pFrm == NULL)
    {
        return;
    }

    CWnd* pHost = pFrm->GetFloatHostView();
    for (int i = 0; i < g_slotCount; ++i)
    {
        SyncSlot(g_slots[i], pFrm, pHost);
    }
    
    
    SyncPluginSlots(pFrm, pHost);
}

void OnAppActivated()
{
    InitSlots();
    for (int i = 0; i < kMaxSlots; ++i)
    {
        if (g_slots[i].pBar != NULL)
        {
            g_slots[i].pBar->SetAppForeground(TRUE);
        }
    }
    for (int i = 0; i < g_pluginSlotCount; ++i)
    {
        if (g_pluginSlots[i].pBar != NULL)
        {
            g_pluginSlots[i].pBar->SetAppForeground(TRUE);
        }
    }
    SyncToMainFrame();
}

void OnAppDeactivated()
{
    InitSlots();
    for (int i = 0; i < kMaxSlots; ++i)
    {
        if (g_slots[i].pBar != NULL)
        {
            g_slots[i].pBar->DropShadowNow();
            g_slots[i].pBar->SetAppForeground(FALSE);
        }
    }
    for (int i = 0; i < g_pluginSlotCount; ++i)
    {
        if (g_pluginSlots[i].pBar != NULL)
        {
            g_pluginSlots[i].pBar->DropShadowNow();
            g_pluginSlots[i].pBar->SetAppForeground(FALSE);
        }
    }
}

void SetShadowSuspended(BOOL b)
{
    InitSlots();
    for (int i = 0; i < kMaxSlots; ++i)
    {
        if (g_slots[i].pBar != NULL)
        {
            g_slots[i].pBar->SuspendShadow(b);
        }
    }
    for (int i = 0; i < g_pluginSlotCount; ++i)
    {
        if (g_pluginSlots[i].pBar != NULL)
        {
            g_pluginSlots[i].pBar->SuspendShadow(b);
        }
    }
}

void SetRedrawSuspended(BOOL b)
{
    InitSlots();
    for (int i = 0; i < kMaxSlots; ++i)
    {
        if (g_slots[i].pBar != NULL)
        {
            g_slots[i].pBar->SuspendRedraw(b);
        }
    }
    for (int i = 0; i < g_pluginSlotCount; ++i)
    {
        if (g_pluginSlots[i].pBar != NULL)
        {
            g_pluginSlots[i].pBar->SuspendRedraw(b);
        }
    }
}

}   
