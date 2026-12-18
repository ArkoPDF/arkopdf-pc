






#include "pch.h"

#include "customtoolbar.h"
#include "maintoolbar.h"
#include "maintoolpane.h"       
#include "maintoolpane_btns.h"
#include "../titlebar/mainfrm_titlebtns.h"
#include "../AuthCpp/CUiConfigState.h"
#include "../Plugin/plugin_ui.h"
#include "../SkinMgr/SkinMgr.h"
#include "../MainFrm.h"
#include "../pdfview.h"   
#include "../Amd_Language.h"

#include <json/json.h>
#include <sstream>

namespace amdcustom
{





namespace
{
    
    
    
    
    
    BOOL     g_bHas = FALSE;
    BOOL     g_bRow = FALSE;          
    
    int      g_nRowAlign = 0;
    
    BOOL     g_bShowLabels = FALSE;
    



    BOOL     g_bConfigHidden = FALSE;
    CString  g_csTitle;
    CStringArray g_arrBtns;   

    
    CString SanitizeName(const CString& csRaw)
    {
        CString cs;
        for (int i = 0; i < csRaw.GetLength(); ++i)
        {
            WCHAR ch = csRaw[i];
            
            if (ch < 0x20 || ch == 0x7F)
            {
                continue;
            }
            cs += ch;
        }
        cs.Trim();
        
        
        const int kMax = 12;
        if (cs.GetLength() > kMax)
        {
            int n = kMax;
            
            if (n > 0 && n < cs.GetLength() && cs[n] >= 0xDC00 && cs[n] <= 0xDFFF
                && cs[n - 1] >= 0xD800 && cs[n - 1] <= 0xDBFF)
            {
                --n;
            }
            cs = cs.Left(n);
        }
        return cs;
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
}





void Reset()
{
    g_bHas = FALSE;
    g_bRow = FALSE;
    g_nRowAlign = 0;
    g_bShowLabels = FALSE;
    g_bConfigHidden = FALSE;
    g_csTitle.Empty();
    g_arrBtns.RemoveAll();
}









void ApplyFromConfigBody(const CStringA& aBody)
{
    Reset();

    Json::Value root;
    if (!ParseJsonObject(aBody, root))
    {
        return;
    }

    const Json::Value& layout = root["config"]["layout"];
    const Json::Value& custom = layout["toolbar_custom"];
    if (!custom.isObject())
    {
        return;   
    }

    const Json::Value& name = custom["name"];
    const Json::Value& btns = custom["buttons"];
    if (!name.isString() || !btns.isArray())
    {
        return;
    }

    CString csName = SanitizeName(CString(name.asString().c_str()));
    if (csName.IsEmpty())
    {
        return;   
    }

    CStringArray arr;
    for (Json::ArrayIndex i = 0; i < btns.size(); ++i)
    {
        if (btns[i].isString())
        {
            CString cs(btns[i].asString().c_str());
            cs.Trim();
            if (!cs.IsEmpty())
            {
                arr.Add(cs);
            }
        }
    }
    





    {
        const Json::Value& cs = layout["container_state"];
        const Json::Value& state = cs["toolbar_custom"];
        if (state.isObject())
        {
            const Json::Value& hidden = state["hidden"];
            if (hidden.isBool() && hidden.asBool())
            {
                g_bConfigHidden = TRUE;
            }
            const Json::Value& hiddenItems = state["hidden_items"];
            if (hiddenItems.isArray())
            {
                for (Json::ArrayIndex i = 0; i < hiddenItems.size(); ++i)
                {
                    if (!hiddenItems[i].isString())
                    {
                        continue;
                    }
                    const CString csHidden(hiddenItems[i].asString().c_str());
                    for (INT_PTR k = arr.GetSize() - 1; k >= 0; --k)
                    {
                        if (arr[k] == csHidden)
                        {
                            arr.RemoveAt(k);
                        }
                    }
                }
            }
        }
    }
    if (arr.GetSize() == 0)
    {
        
        
        g_bConfigHidden = TRUE;
        return;
    }

    g_csTitle = csName;
    g_arrBtns.Copy(arr);
    const Json::Value& mode = custom["mode"];
    g_bRow = mode.isString() && strcmp(mode.asCString(), "row") == 0;
    



    {
        const Json::Value& align = custom["align"];
        if (g_bRow && align.isString())
        {
            if (strcmp(align.asCString(), "center") == 0) g_nRowAlign = 1;
            else if (strcmp(align.asCString(), "right") == 0) g_nRowAlign = 2;
        }
    }
    const Json::Value& labels = custom["show_labels"];
    
    g_bShowLabels = labels.isBool() ? (labels.asBool() ? TRUE : FALSE) : FALSE;
    g_bHas = TRUE;
}

BOOL Has()             { return g_bHas && !g_bConfigHidden; }
BOOL IsRowMode()       { return g_bRow; }
int  RowAlign()        { return g_nRowAlign; }
BOOL ShowLabels()      { return g_bShowLabels; }
const CString& Title() { return g_csTitle; }

int GroupIndex()
{
    
    return 7 + amdui::CountPluginToolGroups();
}

UINT TabId()
{
    
    return 34890;
}































CAmdEdt_MainToolBtn* MakeBottomButton(UINT uCmd, CMainToolbar* pToolbar)
{
    int nIcon = -1;
    int nCold = -1;
    UINT uTip = 0;
    if (uCmd == ID_MBTN_BASIC_PREVPAGE) {
        nIcon = ICON_BOTTOMVIEWBAR_PREVPAGE;
        nCold = ICON_BOTTOMVIEWBAR_PREVPAGE_COLD;
        uTip = ID_TIP_MBTN_BASIC_PREVPAGE;
    }
    else if (uCmd == ID_MBTN_BASIC_NEXTPAGE) {
        nIcon = ICON_BOTTOMVIEWBAR_NEXTPAGE;
        nCold = ICON_BOTTOMVIEWBAR_NEXTPAGE_COLD;
        uTip = ID_TIP_MBTN_BASIC_NEXTPAGE;
    }
    if (nIcon < 0 || pToolbar == NULL) {
        return NULL;
    }

    CSkinMgr* pSkinMgr = CSkinMgr::Get();
    if (pSkinMgr == NULL) {
        return NULL;
    }
    pSkinMgr->LoadBottomViewBarIcons();
    CAmdEdt_MainToolBtn* pBtn = new CAmdEdt_MainToolBtn;
    pBtn->SetBmps(pSkinMgr->GetBottomViewIcon(nIcon), pSkinMgr->GetBottomViewIcon(nCold));
    pBtn->SetBmpWidth(pSkinMgr->GetBottomViewIconWidth(), pSkinMgr->GetBottomViewIconWidth());
    pBtn->UseBkg(TRUE, TRUE);
    pBtn->SetTextClr(pSkinMgr->m_clrMainToolbarBtnText);
    pBtn->SetTextHoverClr(pSkinMgr->m_clrMainToolbarBtnTextHovering);
    pBtn->SetTextSelClr(pSkinMgr->m_clrMainToolbarBtnTextChecked);
    
    pBtn->SetHoveringBg(pSkinMgr->m_clrMainToolbarBtnHovering);
    pBtn->SetSelBgClr(pSkinMgr->m_clrMainToolbarBtnChecked);
    CString csTip;
    if (uTip > 0) {
        csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", uTip);
    }
    pBtn->CreateButton(_T(""), csTip, CRect(0, 0, 0, 0), pToolbar,
                       pToolbar->GetParent(), _T(""), uCmd);
    pBtn->ShowTitle(FALSE);
    return pBtn;
}











static void ShowFileMenuForCustom(void* pOwner, int x_screen, int y_screen)
{
    CAmdEdt_ToolPane::ShowFileMenuAt((CWnd*)pOwner, x_screen, y_screen);
}

CAmdEdt_MainToolBtn* MakeGenericCommandButton(UINT uCmd, CMainToolbar* pToolbar)
{
    if (uCmd == 0 || pToolbar == NULL)
    {
        return NULL;
    }
    CSkinMgr* pSkinMgr = CSkinMgr::Get();
    if (pSkinMgr == NULL)
    {
        return NULL;
    }

    CString csLabel;
    AmdFileGroupLabelFromCmd(uCmd, csLabel);

    int nFamily = 0;
    int nIcon = 0;
    const BOOL bHasIcon = AmdFileGroupMenuIconFromCmd(uCmd, &nFamily, &nIcon)
                          && nIcon > 0;
    if (!bHasIcon && csLabel.IsEmpty())
    {
        return NULL;
    }

    CAmdEdt_MainToolBtn* pBtn = new CAmdEdt_MainToolBtn;
    if (bHasIcon)
    {
        const int nWidth = pSkinMgr->GetFileBarIconWidth(nIcon);
        pBtn->SetBmps(pSkinMgr->GetFileBarIcon(nIcon), NULL);
        pBtn->SetBmpWidth(nWidth, nWidth);
        pBtn->ShowTitle(FALSE);
    }
    else
    {
        pBtn->ShowTitle(TRUE);
        pBtn->SetText(csLabel);
        






        pBtn->SetFontStyle(pSkinMgr->m_fMainBarFontSize, pSkinMgr->m_eMainBarFontStyle);
    }
    pBtn->UseBkg(TRUE, TRUE);
    pBtn->SetTextClr(pSkinMgr->m_clrMainToolbarBtnText);
    pBtn->SetTextHoverClr(pSkinMgr->m_clrMainToolbarBtnTextHovering);
    pBtn->SetTextSelClr(pSkinMgr->m_clrMainToolbarBtnTextChecked);
    





    pBtn->SetHoveringBg(pSkinMgr->m_clrMainToolbarBtnHovering);
    pBtn->SetSelBgClr(pSkinMgr->m_clrMainToolbarBtnChecked);
    pBtn->CreateButton(csLabel, csLabel, CRect(0, 0, 0, 0), pToolbar,
                       pToolbar->GetParent(), _T(""), uCmd);
    if (uCmd == IDM_FILE_OPEN)
    {
        
        pBtn->SetShowDropArrow(TRUE);
        pBtn->SetShouMenuFunc(&ShowFileMenuForCustom);
    }
    return pBtn;
}


void ReparentGroup(CAmdEdt_ToolBtnGroup* pGroup, CWnd* pParent, CWnd* pTarget)
{
    if (pGroup == NULL) {
        return;
    }
    const int n = pGroup->GetBtnCount();
    for (int i = 0; i < n; ++i) {
        CAmdEdt_TitleBtn* pBtn = pGroup->GetBtn(i);
        if (pBtn == NULL) {
            continue;
        }
        pBtn->SetParentWnd(pParent);
        if (pTarget != NULL) {
            pBtn->SetCmdTargetWnd(pTarget);
        }
        CAmdEdt_ToolBtnGroup* pSub = pBtn->GetSubBtns();
        if (pSub != NULL) {
            ReparentGroup(pSub, pParent, pTarget);
        }
    }
}









void ApplyButtonLabels(CAmdEdt_ToolBtnGroup* pGroup)
{
    
    if (!g_bShowLabels || !g_bRow || pGroup == NULL) {
        return;
    }
    const int n = pGroup->GetBtnCount();
    for (int i = 0; i < n; ++i) {
        CAmdEdt_TitleBtn* pBtn = pGroup->GetBtn(i);
        if (pBtn == NULL || pBtn->IsSep()) {
            continue;
        }
        CString cs;
        pBtn->GetText(cs);
        if (cs.IsEmpty()) {
            cs = pBtn->GetTip();
            const int nBreak = cs.FindOneOf(_T("\r\n"));
            if (nBreak > 0) {
                cs = cs.Left(nBreak);
            }
            cs.Trim();
            if (cs.GetLength() > 14) {
                cs = cs.Left(14) + _T("…");
            }
            if (!cs.IsEmpty()) {
                pBtn->SetText(cs);
            }
        }
        if (!cs.IsEmpty()) {
            pBtn->ShowTitle(TRUE);
        }
    }
}

namespace
{




int AppendButtonsFrom(CMainToolbar* pToolbar, CAmdEdt_MainToolGroup* pGroup,
                      const CStringArray& arrNames, BOOL bLabels)
{
    if (pToolbar == NULL || pGroup == NULL)
    {
        return 0;
    }

    
    
    
    CAmdEdt_MainToolGroup tmp(pToolbar, FALSE);
    pToolbar->LoadReadTools(&tmp);
    pToolbar->LoadEditTools(&tmp);
    pToolbar->LoadAnnotTools(&tmp);
    pToolbar->LoadConvertTools(&tmp);
    pToolbar->LoadPagesTools(&tmp);
    pToolbar->LoadProtectTools(&tmp);
    pToolbar->LoadToolTools(&tmp);

    int nAdded = 0;
    for (INT_PTR i = 0; i < arrNames.GetSize(); ++i)
    {
        UINT uCmd = 0;
        CStringA strA(arrNames.GetAt(i));
        if (!AmdUiCmdIDFromName((LPCSTR)strA, uCmd))
        {
            
            
            TRACE(_T("[custom-toolbar] 本构建没有这个按钮，已跳过: %s\n"), (LPCTSTR)arrNames.GetAt(i));
            continue;
        }

        CAmdEdt_TitleBtn* pBtn = tmp.GetBtnByCmdID((int)uCmd);
        if (pBtn == NULL
            && (uCmd == ID_MBTN_BASIC_PREVPAGE || uCmd == ID_MBTN_BASIC_NEXTPAGE)
            && pGroup->GetBtnByCmdID((int)uCmd) == NULL)
        {
            
            
            CAmdEdt_MainToolBtn* pBottom = MakeBottomButton(uCmd, pToolbar);
            if (pBottom != NULL) {
                pGroup->AddBtn(pBottom, uCmd);
                ++nAdded;
                continue;
            }
        }
        if (pBtn == NULL)
        {
            
            
            
            
            CAmdEdt_MainToolBtn* pSub = AmdMakeAnnotSubButton(uCmd, pToolbar);
            if (pSub != NULL)
            {
                pGroup->AddBtn(pSub, uCmd);
                ++nAdded;
                continue;
            }
            


            CAmdEdt_MainToolBtn* pGeneric = MakeGenericCommandButton(uCmd, pToolbar);
            if (pGeneric != NULL)
            {
                pGroup->AddBtn(pGeneric, uCmd);
                ++nAdded;
                continue;
            }
            TRACE(_T("[custom-toolbar] %s 不是工具条上的按钮，已跳过\n"), (LPCTSTR)arrNames.GetAt(i));
            continue;
        }

        tmp.RemoveBtn(pBtn);              
        pGroup->AddBtn(pBtn, uCmd);
        ++nAdded;
    }

    












    if (bLabels) {
        ApplyButtonLabels(pGroup);
    }
    return nAdded;
}
}   

int AppendButtons(CMainToolbar* pToolbar, CAmdEdt_MainToolGroup* pGroup)
{
    if (!Has() || pToolbar == NULL || pGroup == NULL)
    {
        return 0;
    }
    return AppendButtonsFrom(pToolbar, pGroup, g_arrBtns, TRUE);
}

int BuildNamed(CWnd* pParent, CAmdEdt_MainToolGroup* pGroup,
               const CStringArray& arrNames, CWnd* pTarget)
{
    if (pGroup == NULL || arrNames.GetSize() <= 0)
    {
        return 0;
    }
    CAmdEdt_PDFView* pView = (pTarget != NULL)
        ? DYNAMIC_DOWNCAST(CAmdEdt_PDFView, pTarget) : NULL;
    if (pView == NULL)
    {
        CMainFrame* pFrm = DYNAMIC_DOWNCAST(CMainFrame, AfxGetMainWnd());
        if (pFrm != NULL)
        {
            pView = pFrm->GetActivePDFView();
        }
    }
    if (pView == NULL)
    {
        return 0;
    }
    CMainToolbar* pSource = pView->GetMainToolbar();
    if (pSource == NULL)
    {
        return 0;
    }
    const int nAdded = AppendButtonsFrom(pSource, pGroup, arrNames, FALSE);
    if (nAdded > 0)
    {
        ReparentGroup(pGroup, pParent, pView);
    }
    return nAdded;
}

void BuildRow(CWnd* pPane, CAmdEdt_MainToolGroup* pRow,
              CMainToolbar* pSource, CWnd* pTarget)
{
    if (pRow == NULL) {
        return;
    }
    pRow->SetGroupVisible(FALSE);
    if (!Has() || !g_bRow || pPane == NULL || pSource == NULL) {
        return;
    }

    const int nAdded = AppendButtons(pSource, pRow);
    if (nAdded <= 0) {
        return;
    }

    
    
    
    ReparentGroup(pRow, pPane, pTarget != NULL ? pTarget : pSource->GetParent());
    pRow->SetGroupVisible(TRUE);
}





void AppendTab(CAmdEdt_MainToolGroup* pEditGroup, CWnd* pParent, CWnd* pTarget, CFont* pFont)
{
    if (!Has() || g_bRow || pEditGroup == NULL)
    {
        return;   
    }

    
    
    CSkinMgr* pSkinMgr = CSkinMgr::Get();
    CAmdEdt_ShadingBtn* pBtn = new CAmdEdt_ShadingBtn;
    if (pFont != NULL)
    {
        pBtn->SetTitleFont(pFont);
    }
    pBtn->SetTextHoverClr(Color(255, 0, 0, 0));
    pBtn->SetTextClr(Color(255, 51, 51, 51));
    pBtn->SetTextSelClr(Color(255, 51, 51, 51));
    if (pSkinMgr != NULL)
    {
        pBtn->SetFontStyle(pSkinMgr->m_fMainBarFontSize, pSkinMgr->m_eMainBarFontStyle);
    }

    
    pBtn->CreateButton(g_csTitle, g_csTitle, CRect(0, 0, 0, 0), pParent, pTarget, L"", TabId());
    pEditGroup->AddBtn(pBtn, TabId());
}





void SyncTab(CAmdEdt_MainToolGroup* pEditGroup, CWnd* pParent, CWnd* pTarget, CFont* pFont)
{
    if (pEditGroup == NULL)
    {
        return;
    }

    CAmdEdt_TitleBtn* pExisting = pEditGroup->GetBtnByCmdID((int)TabId());

    if (pExisting == NULL)
    {
        if (Has() && !g_bRow)
        {
            AppendTab(pEditGroup, pParent, pTarget, pFont);
            pEditGroup->LayoutBtns();
        }
        return;
    }

    























    const BOOL bShowTab = Has() && !g_bRow;
    pExisting->SetVisible(bShowTab ? TRUE : FALSE);
    if (bShowTab)
    {
        
        
        pExisting->SetText(g_csTitle);
    }
    pEditGroup->LayoutBtns();
}

}   
