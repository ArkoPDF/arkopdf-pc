#include "pch.h"
#include "homepage_item.h"
#include "resource.h"      

CHomeItem::CHomeItem()
    : m_nCmdID(0)
    , m_eRole(ROLE_CARD)
    , m_bHovering(FALSE)
    , m_bPressed(FALSE)
    , m_bSel(FALSE)
{
    m_rc.SetRectEmpty();
}

void CHomeItem::Init(LPCTSTR pszName, UINT nCmdID, HomeItemRole eRole)
{
    m_csName = (pszName != NULL) ? pszName : _T("");
    m_csText.Empty();          
    m_nCmdID = nCmdID;
    m_eRole  = eRole;
    m_rc.SetRectEmpty();
    m_bHovering = FALSE;
    m_bPressed  = FALSE;
    m_bSel      = FALSE;
}

void InitHomeItems(CHomeItem* pItems, int nCount)
{
    if (pItems == NULL || nCount < HOME_ITEM_COUNT)
    {
        return;
    }

    
    
    
    pItems[IDX_OPEN].Init(_T("ID_FILE_OPEN"), ID_FILE_OPEN, ROLE_CARD);
    pItems[IDX_CREATE].Init(_T("ID_HOMEPAGE_CREATEPDF"), ID_HOMEPAGE_CREATEPDF, ROLE_CARD);

    pItems[IDX_QUICK_EDIT].Init(_T("ID_HOMEPAGE_EDITPDF"), ID_HOMEPAGE_EDITPDF, ROLE_QUICK);
    pItems[IDX_QUICK_MERGE].Init(_T("ID_HOMEPAGE_COMBINPDF"), ID_HOMEPAGE_COMBINPDF, ROLE_QUICK);
    pItems[IDX_QUICK_SPLIT].Init(_T("ID_HOMEPAGE_SPLITPDF"), ID_HOMEPAGE_SPLITPDF, ROLE_QUICK);
    pItems[IDX_QUICK_CONVERT].Init(_T("ID_HOMEPAGE_TOWORD"), ID_HOMEPAGE_TOWORD, ROLE_QUICK);
    pItems[IDX_QUICK_COMPRESS].Init(_T("ID_HOMEPAGE_COMPRESS"), ID_HOMEPAGE_COMPRESS, ROLE_QUICK);

    
    pItems[IDX_QUICK_FAPIAO].Init(_T(""), 0, ROLE_QUICK);

    
    
    
    pItems[IDX_QUICK_PHOTOBOOK].Init(_T("HOME_PHOTOBOOK"), 0, ROLE_QUICK);

    
    pItems[IDX_TAB_RECENT].Init(_T("HOME_TAB_RECENT"), 0, ROLE_TAB);
    pItems[IDX_TAB_STARRED].Init(_T("HOME_TAB_STARRED"), 0, ROLE_TAB);
    pItems[IDX_TAB_CLOUD].Init(_T("HOME_TAB_CLOUD"), 0, ROLE_TAB);

    
    
    pItems[IDX_LIST_REFRESH].Init(_T("HOME_LIST_REFRESH"), 0, ROLE_ICONBTN);
    pItems[IDX_LIST_ITEM_MODE].Init(_T("HOME_LIST_ITEM_MODE"), 0, ROLE_ICONBTN);
    pItems[IDX_LIST_ICON_MODE].Init(_T("HOME_LIST_ICON_MODE"), 0, ROLE_ICONBTN);
    pItems[IDX_LIST_CLEAR].Init(_T("HOME_LIST_CLEAR"), 0, ROLE_ICONBTN);
}
