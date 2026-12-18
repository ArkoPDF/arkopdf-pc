






























#pragma once

#include <afxwin.h>



























enum HomeItemRole
{
    ROLE_CARD = 0,   
    ROLE_QUICK,      
    ROLE_TAB,        
    ROLE_ICONBTN,    
};

class CHomeItem
{
public:
    CHomeItem();

    
    void Init(LPCTSTR pszName, UINT nCmdID, HomeItemRole eRole);

    
    HomeItemRole Role() const { return m_eRole; }

    LPCTSTR Name()    const { return m_csName; }
    UINT    CmdID()   const { return m_nCmdID; }
    BOOL    HasCmdID() const { return m_nCmdID != 0; }

    






    void SetText(const CString& cs) { m_csText = cs; }
    const CString& Text() const { return m_csText; }
    BOOL HasText() const { return !m_csText.IsEmpty(); }

    



    CRect&       Rect()       { return m_rc; }
    const CRect& Rect() const { return m_rc; }

    
    BOOL IsVisible() const { return !m_rc.IsRectEmpty(); }

    void SetHovering(BOOL b) { m_bHovering = b; }
    BOOL IsHovering() const  { return m_bHovering; }

    void SetPressed(BOOL b)  { m_bPressed = b; }
    BOOL IsPressed() const   { return m_bPressed; }

    void SetSel(BOOL b)      { m_bSel = b; }
    BOOL IsSel() const       { return m_bSel; }

private:
    CString      m_csName;   
    CString      m_csText;   
    UINT         m_nCmdID;   
    HomeItemRole m_eRole;    
    CRect        m_rc;       
    BOOL         m_bHovering;
    BOOL         m_bPressed;
    BOOL         m_bSel;
};













enum HomeItemIndex
{
    
    IDX_OPEN = 0,        
    IDX_CREATE,          
    
    
    
    
    IDX_QUICK_EDIT,      
    IDX_QUICK_MERGE,     
    IDX_QUICK_SPLIT,     
    IDX_QUICK_CONVERT,   
    IDX_QUICK_COMPRESS,  
    IDX_QUICK_FAPIAO,    
    IDX_QUICK_PHOTOBOOK, 
    
    IDX_TAB_RECENT,
    IDX_TAB_STARRED,
    IDX_TAB_CLOUD,
    
    IDX_LIST_REFRESH,
    IDX_LIST_ITEM_MODE,
    IDX_LIST_ICON_MODE,
    IDX_LIST_CLEAR,

    HOME_ITEM_COUNT
};








enum
{
    IDX_QUICK_FIRST = IDX_QUICK_EDIT,
    IDX_QUICK_LAST  = IDX_QUICK_PHOTOBOOK,
};


void InitHomeItems(CHomeItem* pItems, int nCount);
