#include "pch.h"
#include "plugin_ui.h"
#include "plugin_registry.h"
#include "plugin_ids.h"
#include "plugin_loader.h"                  
#include "../AmindPDF.h"
#include "../internalSDK/iAmdEdt_Document.h"
#include "../internalSDK/iAmdEdt_PageView.h"
#include "../internalSDK/iAmdEdt_UiEntry.h"
#include "../toolpane/maintoolpane_btns.h"   
#include "../SkinMgr/SkinMgr.h"               
#include "../titlebar/mainfrm_titlebtns.h"
#include "../widgets/menu.h"                  

namespace amdui
{

void* CurrentPageView()
{
	
	
	
	iAmdEdt_Document* pDoc = theApp.GetCurDoc();
	if (pDoc == NULL)
		return NULL;
	return (void*)pDoc->GetCurPageView();
}

void InvokeEntry(long long handle)
{
	
	
	CAmdEdt_PluginRegistry::Get().InvokeByHandle(handle, CurrentPageView());
}

int AppendPluginMenuItems(CMenu& menu, int nContext)
{
	CAmdEdt_PluginRegistry& reg = CAmdEdt_PluginRegistry::Get();
	const int n = reg.CountMenuItems(nContext);
	if (n <= 0)
		return 0;

	
	
	menu.AppendMenu(MF_SEPARATOR);
	int nAdded = 0;
	for (int i = 0; i < n; ++i)
	{
		AmdMenuItem item;
		if (!reg.GetMenuItem(nContext, i, &item))
			continue;
		
		
		
		menu.AppendMenu(MF_STRING, (UINT_PTR)reg.MenuCmdIdOf(nContext, i), item.title);
		++nAdded;
	}
	return nAdded;
}

int AppendPluginMenuItems(CAmdEdt_Menu& menu, int nContext)
{
	
	
	
	CAmdEdt_PluginRegistry& reg = CAmdEdt_PluginRegistry::Get();
	const int n = reg.CountMenuItems(nContext);
	if (n <= 0)
		return 0;

	
	
	CAmdEdt_MenuItem* pSep = (CAmdEdt_MenuItem*)menu.AddItem(L"");
	if (pSep != NULL)
		pSep->SetSep(TRUE);

	int nAdded = 0;
	for (int i = 0; i < n; ++i)
	{
		AmdMenuItem item;
		if (!reg.GetMenuItem(nContext, i, &item))
			continue;
		
		
		menu.AppendMenuItem(item.title, reg.MenuCmdIdOf(nContext, i));
		++nAdded;
	}
	return nAdded;
}

bool InvokeMenuById(unsigned nCmdId)
{
	CAmdEdt_PluginRegistry& reg = CAmdEdt_PluginRegistry::Get();
	int nCtx = 0;
	if (!reg.GetMenuContextByCmdId((UINT)nCmdId, &nCtx))
		return false;              

	
	void* pCtx = NULL;
	switch (nCtx)
	{
	case AMDUI_CTX_DOCVIEW:
	case AMDUI_CTX_PAGETHUMB:
		pCtx = CurrentPageView();
		break;
	default:
		pCtx = NULL;               
		break;
	}
	return reg.InvokeMenuItem((UINT)nCmdId, pCtx);
}














class CAmdEdt_PluginToolBtn : public CAmdEdt_MainToolBtn
{
public:
	CAmdEdt_PluginToolBtn() : m_nPluginHandle(0) {}

	void SetPluginHandle(long long h) { m_nPluginHandle = h; }

	
	void SetFunctionMenu(const std::vector<AmdToolMenuItem>& items)
	{
		m_menuItems = items;
		if (!m_menuItems.empty())
		{
			SetShowDropArrow(TRUE);
			SetShouMenuFunc(&CAmdEdt_PluginToolBtn::ShowMenuThunk);
		}
	}

	static void ShowMenuThunk(void* pThis, int x, int y)
	{
		if (pThis != NULL)
			((CAmdEdt_PluginToolBtn*)pThis)->ShowFunctionMenu(x, y);
	}

	void ShowFunctionMenu(int x, int y)
	{
		if (m_menuItems.empty()) return;
		CAmdEdt_Menu menu(GetParentWnd(), 0);
		menu.SetMinWidth(CSkinMgr::Get()->m_nContextMenuMinWidth / 2);
		menu.SetSubItemMinWidth(CSkinMgr::Get()->m_nContextSubMenuMinWidth);
		menu.SetItemHeight(CSkinMgr::Get()->m_nMenuItemHeight);
		for (size_t i = 0; i < m_menuItems.size(); ++i)
			menu.AppendMenuItem(m_menuItems[i].title, (UINT)(i + 1));
		UINT uCmd = (UINT)menu.TrackPopupMenu(
			TPM_LEFTALIGN | TPM_TOPALIGN | TPM_RETURNCMD, x, y, GetParentWnd());
		if (uCmd > 0 && uCmd <= (UINT)m_menuItems.size())
		{
			const AmdToolMenuItem& item = m_menuItems[uCmd - 1];
			if (item.onClick != NULL)
				item.onClick(m_nPluginHandle, item.pUserData, amdui::CurrentPageView());
		}
	}

	virtual void LButtonUp(const CPoint& pt)
	{
		if (!m_bVisible || m_bDisabled) {
			return;
		}
		
		if (!m_bPressed) {
			return;
		}
		m_bPressed = FALSE;
		if (m_pParent != NULL) {
			m_pParent->Invalidate();
		}
		
		amdui::InvokeEntry(m_nPluginHandle);
	}

private:
	long long m_nPluginHandle;   
	std::vector<AmdToolMenuItem> m_menuItems;
};

int CountPluginToolGroups()
{
	return CAmdEdt_PluginRegistry::Get().CountToolGroups();
}

int PluginGroupIdAt(int k)
{
	AmdToolGroupItem item;
	if (!CAmdEdt_PluginRegistry::Get().GetToolGroup(k, &item))
		return -1;
	return item.nGroupId;
}

unsigned PluginToolBtnIdOf(long long handle)
{
	
	
	return (unsigned)(ID_PLUGIN_UIID_FIRST + (unsigned)handle);
}

unsigned PluginToolTabIdOf(int k)
{
	return (unsigned)(ID_PLUGIN_UIID_TAB_BASE + k);
}

int PluginTabSlotFromName(LPCSTR pszName)
{
	
	static const char kPrefix[] = "PLUGIN_TAB_";
	const size_t nPrefix = sizeof(kPrefix) - 1;

	if (pszName == NULL) {
		return -1;
	}
	if (strncmp(pszName, kPrefix, nPrefix) != 0) {
		return -1;
	}

	const char* p = pszName + nPrefix;

	
	
	
	
	
	
	
	if (p[0] == 0 || (p[0] == '0' && p[1] != 0)) {
		return -1;
	}

	int k = 0;
	for (; *p != 0; ++p) {
		if (*p < '0' || *p > '9') {
			return -1;
		}
		k = k * 10 + (*p - '0');
		if (k >= ID_PLUGIN_UIID_TAB_COUNT) {
			
			return -1;
		}
	}
	return k;
}

int ToolGroupKeyForToolbarGroup(int iToolbarGroup)
{
	
	
	if (iToolbarGroup >= 0 && iToolbarGroup < 7)
		return iToolbarGroup;
	
	if (iToolbarGroup >= 7)
		return PluginGroupIdAt(iToolbarGroup - 7);
	return -1;
}

CAmdEdt_MainToolBtn* CreatePluginEntryButton(long long handle,
                                             const wchar_t* title,
                                             IPDF_DIBitmap* pIcon,
                                             IPDF_DIBitmap* pIconSelected,
                                             CWnd* pParent,
                                             CWnd* pTargetCmdWnd)
{
	
	
	if (pIcon == NULL || title == NULL || title[0] == 0)
	{
		CString msg;
		msg.Format(L"[plugin-ui] create failed: icon=%p title=%p handle=%lld",
		           (void*)pIcon, (const void*)title, handle);
		amdplugin::LogText(msg);
		return NULL;
	}

	CAmdEdt_PluginToolBtn* pBtn = new CAmdEdt_PluginToolBtn;
	pBtn->SetPluginHandle(handle);
	
	
	const unsigned uId = PluginToolBtnIdOf(handle);
	pBtn->CreateButton(title, title, CRect(0, 0, 0, 0),
	                   pParent, pTargetCmdWnd, L"", uId);
	
	
	
	
	
	
	if (CSkinMgr* pSkinMgr = CSkinMgr::Get()) {
		pBtn->SetHoveringBg(pSkinMgr->m_clrMainToolbarBtnHovering);
		pBtn->SetSelBgClr(pSkinMgr->m_clrMainToolbarBtnChecked);
	}
	
	
	
	
	
	
	pBtn->SetThemeTintedBmps(pIcon, pIconSelected);
	return pBtn;
}

int AppendPluginToolButtons(CAmdEdt_MainToolGroup* pGroup, int iToolbarGroup,
                            CWnd* pParent, CWnd* pTargetCmdWnd)
{
	if (pGroup == NULL)
		return 0;

	
	const int nGroup = ToolGroupKeyForToolbarGroup(iToolbarGroup);
	if (nGroup < 0)
		return 0;

	CAmdEdt_PluginRegistry& reg = CAmdEdt_PluginRegistry::Get();
	const int n = reg.CountToolButtons(nGroup);
	int nAdded = 0;
	for (int i = 0; i < n; ++i)
	{
		AmdToolBtnItem item;
		if (!reg.GetToolButton(nGroup, i, &item))
			continue;

		CAmdEdt_MainToolBtn* pBtn = CreatePluginEntryButton(
		    item.handle, item.title, item.pIcon, item.pIconSelected,
		    pParent, pTargetCmdWnd);
		if (pBtn == NULL)
		{
			CString msg;
			msg.Format(L"[plugin-ui] skip handle=%lld title=%s",
			           item.handle,
			           item.title.IsEmpty() ? L"(null)" : (LPCWSTR)item.title);
			amdplugin::LogText(msg);
			continue;
		}
		if (!item.menuItems.empty())
			static_cast<CAmdEdt_PluginToolBtn*>(pBtn)->SetFunctionMenu(item.menuItems);
		pGroup->AddBtn(pBtn, PluginToolBtnIdOf(item.handle));
		++nAdded;
	}
	return nAdded;
}

} 
