#include "pch.h"
#include "plugin_registry.h"
#include "plugin_ids.h"
#include "../../pluginsdk/amdplugin.h"
#include "../internalSDK/iAmdEdt_Panel.h"
#include "../internalSDK/iAmdEdt_UiEntry.h"   

CAmdEdt_PluginRegistry& CAmdEdt_PluginRegistry::Get()
{
	static CAmdEdt_PluginRegistry s_inst;
	return s_inst;
}

const CAmdEdt_PluginRegistry::Item* CAmdEdt_PluginRegistry::RawAt(int i) const
{
	if (i < 0 || i >= (int)m_items.size())
		return NULL;
	return &m_items[i];
}





int CAmdEdt_PluginRegistry::Register(const AmdPluginEntry* pEntry)
{
	if (pEntry == NULL)
		return -1;

	
	
	if (pEntry->structSize != sizeof(AmdPluginEntry))
		return -1;
	if (pEntry->title == NULL || pEntry->title[0] == 0)
		return -1;

	
	
	if (pEntry->surface != AMDP_SURFACE_HOME_MENU)
		return -1;
	if (pEntry->onClick == NULL)		
		return -1;

	const size_t nCapacity = (size_t)(ID_PLUGIN_CMD_LAST - ID_PLUGIN_CMD_FIRST + 1);
	if (m_items.size() >= nCapacity)
		return -1;

	Item it;
	it.title         = pEntry->title;	
	it.surface       = pEntry->surface;
	it.onClick       = pEntry->onClick;
	it.isEnabled     = pEntry->isEnabled;
	it.pIcon         = NULL;
	it.pIconSelected = NULL;
	it.createPanel   = NULL;
	it.destroyPanel  = NULL;
	it.handle        = m_nNextHandle++;
	m_items.push_back(it);
	return it.handle;
}

void CAmdEdt_PluginRegistry::Unregister(int handle)
{
	if (handle <= 0)
		return;
	for (size_t i = 0; i < m_items.size(); ++i)
	{
		if (m_items[i].handle == handle)
		{
			
			
			m_items[i].handle       = 0;
			m_items[i].onClick      = NULL;
			m_items[i].createPanel  = NULL;
			m_items[i].destroyPanel = NULL;
			m_items[i].liveWindows.clear();
			return;
		}
	}
}

UINT CAmdEdt_PluginRegistry::GetCmdId(int nSurface, int i) const
{
	const int k = MatchIndex(nSurface, i);
	if (k < 0)
		return 0;
	
	
	return (UINT)(ID_PLUGIN_CMD_FIRST + k);
}





int CAmdEdt_PluginRegistry::RegisterNavPanel(const iAmdEdt_PanelDesc* pDesc)
{
	if (pDesc == NULL)
		return -1;
	if (pDesc->structSize != sizeof(iAmdEdt_PanelDesc))
		return -1;
	if (pDesc->name == NULL || pDesc->name[0] == 0)
		return -1;						
	if (pDesc->title == NULL || pDesc->title[0] == 0)
		return -1;
	if (pDesc->create == NULL || pDesc->destroy == NULL)
		return -1;
	
	
	if (pDesc->pIcon == NULL)
		return -1;

	
	for (size_t i = 0; i < m_items.size(); ++i)
	{
		if (m_items[i].handle > 0 && m_items[i].surface == AMDP_SURFACE_NAV_PANEL &&
		    m_items[i].name.Compare(CString(pDesc->name)) == 0)
			return -1;
	}

	const size_t nCapacity = (size_t)(ID_PLUGIN_CMD_LAST - ID_PLUGIN_CMD_FIRST + 1);
	if (m_items.size() >= nCapacity)
		return -1;

	Item it;
	it.title         = pDesc->title;
	it.surface       = AMDP_SURFACE_NAV_PANEL;
	it.onClick       = NULL;
	it.isEnabled     = NULL;
	it.name          = pDesc->name;
	it.pUserData     = pDesc->pUserData;		
	it.pIcon         = pDesc->pIcon;			
	it.pIconSelected = pDesc->pIconSelected;
	it.createPanel   = pDesc->create;
	it.destroyPanel  = pDesc->destroy;
	it.handle        = m_nNextHandle++;
	m_items.push_back(it);
	return it.handle;
}

void CAmdEdt_PluginRegistry::TrackPanelWindow(int nHandle, void* hwnd)
{
	if (nHandle <= 0 || hwnd == NULL)
		return;
	for (size_t i = 0; i < m_items.size(); ++i)
	{
		if (m_items[i].handle == nHandle)
		{
			m_items[i].liveWindows.push_back(hwnd);
			return;
		}
	}
}

void CAmdEdt_PluginRegistry::UntrackPanelWindow(int nHandle, void* hwnd)
{
	if (nHandle <= 0)
		return;
	for (size_t i = 0; i < m_items.size(); ++i)
	{
		if (m_items[i].handle != nHandle)
			continue;
		std::vector<void*>& v = m_items[i].liveWindows;
		for (size_t k = 0; k < v.size(); ++k)
		{
			if (v[k] == hwnd)
			{
				v.erase(v.begin() + k);
				return;
			}
		}
		return;
	}
}



int CAmdEdt_PluginRegistry::UnregisterNavPanelByName(const char* pszName)
{
	if (pszName == NULL || pszName[0] == 0)
		return 0;
	for (size_t i = 0; i < m_items.size(); ++i)
	{
		Item& it = m_items[i];
		if (it.handle <= 0 || it.surface != AMDP_SURFACE_NAV_PANEL)
			continue;
		if (it.name.Compare(CString(pszName)) != 0)
			continue;

		if (it.destroyPanel != NULL)
		{
			for (size_t k = 0; k < it.liveWindows.size(); ++k)
				it.destroyPanel(it.liveWindows[k], (long long)it.handle, it.pUserData);
		}
		it.liveWindows.clear();

		it.handle        = 0;			
		it.createPanel   = NULL;
		it.destroyPanel  = NULL;
		it.pIcon         = NULL;
		it.pIconSelected = NULL;
		return 1;
	}
	return 0;
}

void CAmdEdt_PluginRegistry::UnregisterAllNavPanels()
{
	for (size_t i = 0; i < m_items.size(); ++i)
	{
		Item& it = m_items[i];
		if (it.handle <= 0 || it.surface != AMDP_SURFACE_NAV_PANEL)
			continue;
		if (it.destroyPanel != NULL)
		{
			for (size_t k = 0; k < it.liveWindows.size(); ++k)
				it.destroyPanel(it.liveWindows[k], (long long)it.handle, it.pUserData);
		}
		it.liveWindows.clear();
		it.handle        = 0;
		it.createPanel   = NULL;
		it.destroyPanel  = NULL;
		it.pIcon         = NULL;
		it.pIconSelected = NULL;
	}
}

BOOL CAmdEdt_PluginRegistry::IsValid(int handle) const
{
	if (handle <= 0)
		return FALSE;
	for (size_t i = 0; i < m_items.size(); ++i)
		if (m_items[i].handle == handle)
			return TRUE;
	return FALSE;
}

int CAmdEdt_PluginRegistry::MatchIndex(int nSurface, int i) const
{
	if (i < 0)
		return -1;
	int nSeen = 0;
	for (int k = 0; k < (int)m_items.size(); ++k)
	{
		const Item& it = m_items[k];
		if (it.handle <= 0 || it.surface != nSurface)
			continue;
		if (nSeen == i)
			return k;
		++nSeen;
	}
	return -1;
}

int CAmdEdt_PluginRegistry::Count(int nSurface) const
{
	int n = 0;
	for (size_t i = 0; i < m_items.size(); ++i)
	{
		if (m_items[i].handle > 0 && m_items[i].surface == nSurface)
			++n;
	}
	return n;
}

bool CAmdEdt_PluginRegistry::GetItem(int nSurface, int i, AmdPluginItem* pOut) const
{
	const int k = MatchIndex(nSurface, i);
	if (k < 0 || pOut == NULL)
		return false;
	const Item& it = m_items[k];
	pOut->handle        = it.handle;
	pOut->title         = it.title;
	pOut->surface       = it.surface;
	pOut->onClick       = it.onClick;
	pOut->isEnabled     = it.isEnabled;
	return true;
}



int CAmdEdt_PluginRegistry::CountNavPanels() const
{
	return Count(AMDP_SURFACE_NAV_PANEL);
}

bool CAmdEdt_PluginRegistry::GetNavPanel(int i, AmdNavPanelItem* pOut) const
{
	const int k = MatchIndex(AMDP_SURFACE_NAV_PANEL, i);
	if (k < 0 || pOut == NULL)
		return false;
	const Item& it = m_items[k];
	pOut->handle        = it.handle;
	pOut->name          = it.name;
	pOut->title         = it.title;
	pOut->pIcon         = it.pIcon;
	pOut->pIconSelected = it.pIconSelected;
	pOut->pUserData     = it.pUserData;
	pOut->create        = it.createPanel;
	pOut->destroy       = it.destroyPanel;
	return true;
}

UINT CAmdEdt_PluginRegistry::GetNavPanelCmdId(int i) const
{
	const int k = MatchIndex(AMDP_SURFACE_NAV_PANEL, i);
	if (k < 0)
		return 0;
	
	return (UINT)(ID_PLUGIN_CMD_FIRST + k);
}

bool CAmdEdt_PluginRegistry::GetNavPanelByCmdId(UINT nID, AmdNavPanelItem* pOut) const
{
	if (nID < (UINT)ID_PLUGIN_CMD_FIRST || nID > (UINT)ID_PLUGIN_CMD_LAST)
		return false;
	const int k = (int)(nID - (UINT)ID_PLUGIN_CMD_FIRST);
	const Item* p = RawAt(k);
	if (p == NULL || p->handle <= 0 || p->surface != AMDP_SURFACE_NAV_PANEL)
		return false;
	if (pOut == NULL)
		return true;
	pOut->handle        = p->handle;
	pOut->name          = p->name;
	pOut->title         = p->title;
	pOut->pIcon         = p->pIcon;
	pOut->pIconSelected = p->pIconSelected;
	pOut->pUserData     = p->pUserData;
	pOut->create        = p->createPanel;
	pOut->destroy       = p->destroyPanel;
	return true;
}

bool CAmdEdt_PluginRegistry::GetItemByCmdId(UINT nID, int nSurface, AmdPluginItem* pOut) const
{
	if (nID < (UINT)ID_PLUGIN_CMD_FIRST || nID > (UINT)ID_PLUGIN_CMD_LAST)
		return false;
	const int k = (int)(nID - (UINT)ID_PLUGIN_CMD_FIRST);
	const Item* p = RawAt(k);
	if (p == NULL || p->handle <= 0 || p->surface != nSurface)
		return false;
	if (pOut == NULL)
		return true;
	pOut->handle    = p->handle;
	pOut->title     = p->title;
	pOut->surface   = p->surface;
	pOut->onClick   = p->onClick;
	pOut->isEnabled = p->isEnabled;
	return true;
}

bool CAmdEdt_PluginRegistry::Dispatch(UINT nID, int nSurface)
{
	if (nID < (UINT)ID_PLUGIN_CMD_FIRST || nID > (UINT)ID_PLUGIN_CMD_LAST)
		return false;	

	const int k = (int)(nID - (UINT)ID_PLUGIN_CMD_FIRST);
	const Item* p = RawAt(k);
	
	
	if (p == NULL || p->handle <= 0 || p->onClick == NULL || p->surface != nSurface)
		return true;

	
	
	
	
	
	
	
	

	p->onClick((long long)p->handle);
	return true;
}









int CAmdEdt_PluginRegistry::FindIndexByName(const char* pszName, int nSurface, bool bValidOnly) const
{
	if (pszName == NULL || pszName[0] == 0)
		return -1;
	for (size_t i = 0; i < m_items.size(); ++i)
	{
		const Item& it = m_items[i];
		if (it.surface != nSurface)
			continue;
		if (bValidOnly && it.handle <= 0)
			continue;
		if (it.name.Compare(CString(pszName)) == 0)
			return (int)i;
	}
	return -1;
}

int CAmdEdt_PluginRegistry::MatchIndexEx(int nSurface, int nFilter, int i) const
{
	if (i < 0)
		return -1;
	int nSeen = 0;
	for (int k = 0; k < (int)m_items.size(); ++k)
	{
		const Item& it = m_items[k];
		if (it.handle <= 0 || it.surface != nSurface)
			continue;
		if (nFilter >= 0)
		{
			
			const int nItemField = (nSurface == AMD_SURFACE_MENU_ITEM) ? it.context : it.group;
			if (nItemField != nFilter)
				continue;
		}
		if (nSeen == i)
			return k;
		++nSeen;
	}
	return -1;
}

void CAmdEdt_PluginRegistry::InvalidateAt(int k)
{
	if (k < 0 || k >= (int)m_items.size())
		return;
	Item& it = m_items[k];
	
	it.handle        = 0;
	it.onClick       = NULL;
	it.createPanel   = NULL;
	it.destroyPanel  = NULL;
	it.onClickEntry  = NULL;
	it.pUserData     = NULL;
	it.pIcon         = NULL;
	it.pIconSelected = NULL;
	it.menuItems.clear();
	it.liveWindows.clear();
}



int CAmdEdt_PluginRegistry::RegisterToolButton(const iAmdEdt_ToolBtnDesc* pDesc)
{
	if (pDesc == NULL)
		return -1;
	
	const size_t kLegacyToolBtnSize = offsetof(iAmdEdt_ToolBtnDesc, pMenuItems);
	if (pDesc->structSize < kLegacyToolBtnSize)
		return -1;
	const bool hasMenu = pDesc->structSize >= sizeof(iAmdEdt_ToolBtnDesc);
	if (pDesc->name == NULL || pDesc->name[0] == 0)
		return -1;
	if (pDesc->title == NULL || pDesc->title[0] == 0)
		return -1;
	if (pDesc->onClick == NULL)
		return -1;
	
	
	if (pDesc->pIcon == NULL)
		return -1;
	if (pDesc->group < 0)
		return -1;
	if (FindIndexByName(pDesc->name, AMD_SURFACE_TOOL_BTN, true) >= 0)
		return -1;                       

	const size_t nCapacity = (size_t)(ID_PLUGIN_CMD_LAST - ID_PLUGIN_CMD_FIRST + 1);
	if (m_items.size() >= nCapacity)
		return -1;

	Item it;
	it.title         = pDesc->title;
	it.surface       = AMD_SURFACE_TOOL_BTN;
	it.name          = pDesc->name;
	it.pIcon         = pDesc->pIcon;          
	it.pIconSelected = pDesc->pIconSelected;
	it.pUserData     = pDesc->pUserData;
	it.onClickEntry  = pDesc->onClick;
	it.group         = pDesc->group;
	it.context       = 0;
	it.nGroupId      = 0;
	it.handle        = m_nNextHandle++;
	m_items.push_back(it);
	return it.handle;
}

int CAmdEdt_PluginRegistry::UnregisterToolButton(const char* pszName)
{
	const int k = FindIndexByName(pszName, AMD_SURFACE_TOOL_BTN, true);
	if (k < 0)
		return 0;
	InvalidateAt(k);
	return 1;
}

int CAmdEdt_PluginRegistry::CountToolButtons(int nGroup) const
{
	int n = 0;
	for (size_t i = 0; i < m_items.size(); ++i)
	{
		const Item& it = m_items[i];
		if (it.handle <= 0 || it.surface != AMD_SURFACE_TOOL_BTN)
			continue;
		if (nGroup >= 0 && it.group != nGroup)
			continue;
		++n;
	}
	return n;
}

bool CAmdEdt_PluginRegistry::GetToolButton(int nGroup, int i, AmdToolBtnItem* pOut) const
{
	const int k = MatchIndexEx(AMD_SURFACE_TOOL_BTN, nGroup, i);
	if (k < 0 || pOut == NULL)
		return false;
	const Item& it = m_items[k];
	pOut->handle        = it.handle;
	pOut->name          = it.name;
	pOut->title         = it.title;
	pOut->pIcon         = it.pIcon;
	pOut->pIconSelected = it.pIconSelected;
	pOut->group         = it.group;
	pOut->pUserData     = it.pUserData;
	pOut->onClick       = it.onClickEntry;
	pOut->menuItems     = it.menuItems;
	return true;
}



int CAmdEdt_PluginRegistry::RegisterToolGroup(const iAmdEdt_ToolGroupDesc* pDesc)
{
	if (pDesc == NULL || pDesc->structSize != sizeof(iAmdEdt_ToolGroupDesc))
		return -1;
	if (pDesc->name == NULL || pDesc->name[0] == 0)
		return -1;
	if (pDesc->title == NULL || pDesc->title[0] == 0)
		return -1;
	if (pDesc->pIcon == NULL)
		return -1;                       
	if (FindIndexByName(pDesc->name, AMD_SURFACE_TOOL_GROUP, true) >= 0)
		return -1;

	const size_t nCapacity = (size_t)(ID_PLUGIN_CMD_LAST - ID_PLUGIN_CMD_FIRST + 1);
	if (m_items.size() >= nCapacity)
		return -1;

	
	const int nGroupId = m_nNextGroupId++;

	Item it;
	it.title         = pDesc->title;
	it.surface       = AMD_SURFACE_TOOL_GROUP;
	it.name          = pDesc->name;
	it.pIcon         = pDesc->pIcon;
	it.pIconSelected = pDesc->pIconSelected;
	it.nGroupId      = nGroupId;
	it.group         = nGroupId;      
	it.context       = 0;
	it.pUserData     = NULL;
	it.onClickEntry  = NULL;
	it.handle        = m_nNextHandle++;
	m_items.push_back(it);

	if (pDesc->pOutGroupId != NULL)
		*(pDesc->pOutGroupId) = nGroupId;
	return it.handle;
}

int CAmdEdt_PluginRegistry::UnregisterToolGroup(const char* pszName)
{
	const int k = FindIndexByName(pszName, AMD_SURFACE_TOOL_GROUP, true);
	if (k < 0)
		return 0;
	
	
	InvalidateAt(k);
	return 1;
}

int CAmdEdt_PluginRegistry::CountToolGroups() const
{
	return Count(AMD_SURFACE_TOOL_GROUP);
}

bool CAmdEdt_PluginRegistry::GetToolGroup(int i, AmdToolGroupItem* pOut) const
{
	const int k = MatchIndex(AMD_SURFACE_TOOL_GROUP, i);
	if (k < 0 || pOut == NULL)
		return false;
	const Item& it = m_items[k];
	pOut->handle        = it.handle;
	pOut->name          = it.name;
	pOut->title         = it.title;
	pOut->pIcon         = it.pIcon;
	pOut->pIconSelected = it.pIconSelected;
	pOut->nGroupId      = it.nGroupId;
	return true;
}

bool CAmdEdt_PluginRegistry::GetToolGroupByGroupId(int nGroupId, AmdToolGroupItem* pOut) const
{
	for (size_t i = 0; i < m_items.size(); ++i)
	{
		const Item& it = m_items[i];
		if (it.handle > 0 && it.surface == AMD_SURFACE_TOOL_GROUP && it.nGroupId == nGroupId)
		{
			if (pOut == NULL)
				return true;
			pOut->handle        = it.handle;
			pOut->name          = it.name;
			pOut->title         = it.title;
			pOut->pIcon         = it.pIcon;
			pOut->pIconSelected = it.pIconSelected;
			pOut->nGroupId      = it.nGroupId;
			return true;
		}
	}
	return false;
}



int CAmdEdt_PluginRegistry::RegisterMenuItem(const iAmdEdt_MenuItemDesc* pDesc)
{
	if (pDesc == NULL || pDesc->structSize != sizeof(iAmdEdt_MenuItemDesc))
		return -1;
	if (pDesc->name == NULL || pDesc->name[0] == 0)
		return -1;
	if (pDesc->title == NULL || pDesc->title[0] == 0)
		return -1;
	if (pDesc->onClick == NULL)
		return -1;
	if (pDesc->context <= 0)
		return -1;                       
	if (FindIndexByName(pDesc->name, AMD_SURFACE_MENU_ITEM, true) >= 0)
		return -1;

	const size_t nCapacity = (size_t)(ID_PLUGIN_CMD_LAST - ID_PLUGIN_CMD_FIRST + 1);
	if (m_items.size() >= nCapacity)
		return -1;

	Item it;
	it.title         = pDesc->title;
	it.surface       = AMD_SURFACE_MENU_ITEM;
	it.name          = pDesc->name;
	it.context       = pDesc->context;
	it.pUserData     = pDesc->pUserData;
	it.onClickEntry  = pDesc->onClick;
	it.pIcon         = NULL;             
	it.pIconSelected = NULL;
	it.group         = 0;
	it.nGroupId      = 0;
	it.handle        = m_nNextHandle++;
	m_items.push_back(it);
	return it.handle;
}

int CAmdEdt_PluginRegistry::UnregisterMenuItem(const char* pszName)
{
	const int k = FindIndexByName(pszName, AMD_SURFACE_MENU_ITEM, true);
	if (k < 0)
		return 0;
	InvalidateAt(k);
	return 1;
}

int CAmdEdt_PluginRegistry::CountMenuItems(int nContext) const
{
	int n = 0;
	for (size_t i = 0; i < m_items.size(); ++i)
	{
		const Item& it = m_items[i];
		if (it.handle > 0 && it.surface == AMD_SURFACE_MENU_ITEM && it.context == nContext)
			++n;
	}
	return n;
}

bool CAmdEdt_PluginRegistry::GetMenuItem(int nContext, int i, AmdMenuItem* pOut) const
{
	const int k = MatchIndexEx(AMD_SURFACE_MENU_ITEM, nContext, i);
	if (k < 0 || pOut == NULL)
		return false;
	const Item& it = m_items[k];
	pOut->handle    = it.handle;
	pOut->name      = it.name;
	pOut->title     = it.title;
	pOut->context   = it.context;
	pOut->pUserData = it.pUserData;
	pOut->onClick   = it.onClickEntry;
	return true;
}






static const UINT kMenuIdBase = 0x9000;

UINT CAmdEdt_PluginRegistry::MenuCmdIdOf(int nContext, int i) const
{
	const int k = MatchIndexEx(AMD_SURFACE_MENU_ITEM, nContext, i);
	if (k < 0)
		return 0;
	return (UINT)(kMenuIdBase + k);
}

bool CAmdEdt_PluginRegistry::GetMenuContextByCmdId(UINT nCmdID, int* pOutContext) const
{
	if (nCmdID < kMenuIdBase)
		return false;
	const UINT nOff = nCmdID - kMenuIdBase;
	if (nOff >= (UINT)m_items.size())
		return false;
	const Item* p = RawAt((int)nOff);
	if (p == NULL || p->surface != AMD_SURFACE_MENU_ITEM)
		return false;                    
	if (pOutContext != NULL)
		*(pOutContext) = p->context;
	
	
	
	return true;
}

bool CAmdEdt_PluginRegistry::InvokeMenuItem(UINT nCmdId, void* pContext)
{
	if (nCmdId < kMenuIdBase)
		return false;
	const UINT nOff = nCmdId - kMenuIdBase;
	if (nOff >= (UINT)m_items.size())
		return false;
	const Item* p = RawAt((int)nOff);
	if (p == NULL || p->surface != AMD_SURFACE_MENU_ITEM)
		return false;                    
	if (p->handle <= 0 || p->onClickEntry == NULL)
		return true;                     

	
	
	
	
	
	

	p->onClickEntry((long long)p->handle, p->pUserData, pContext);
	return true;
}

bool CAmdEdt_PluginRegistry::InvokeByHandle(long long handle, void* pContext)
{
	if (handle <= 0)
		return false;
	for (size_t i = 0; i < m_items.size(); ++i)
	{
		const Item& it = m_items[i];
		if (it.handle != handle)
			continue;
		if (it.surface != AMD_SURFACE_TOOL_BTN && it.surface != AMD_SURFACE_MENU_ITEM &&
		    it.surface != AMD_SURFACE_FLOAT_ITEM)
			return false;
		if (it.onClickEntry == NULL)
			return true;

		
		

		it.onClickEntry((long long)it.handle, it.pUserData, pContext);
		return true;
	}
	return false;
}

void CAmdEdt_PluginRegistry::UnregisterAllUiEntries()
{
	for (size_t i = 0; i < m_items.size(); ++i)
	{
		const int nSurf = m_items[i].surface;
		if (nSurf == AMD_SURFACE_TOOL_BTN || nSurf == AMD_SURFACE_MENU_ITEM ||
		    nSurf == AMD_SURFACE_TOOL_GROUP || nSurf == AMD_SURFACE_FLOAT_ITEM)
		{
			InvalidateAt((int)i);        
		}
	}
	m_floatEntries.clear();
	++m_nFloatRevision;
}








int CAmdEdt_PluginRegistry::RegisterFloatingEntry(const iAmdEdt_FloatEntryDesc* pDesc)
{
	if (pDesc == NULL || pDesc->structSize != sizeof(iAmdEdt_FloatEntryDesc))
		return -1;
	if (pDesc->name == NULL || pDesc->name[0] == 0)
		return -1;
	if (pDesc->kind != AMDFLOAT_TOOLBAR && pDesc->kind != AMDFLOAT_FAB)
		return -1;
	if (pDesc->anchor < 0 || pDesc->anchor > 7)
		return -1;
	if (pDesc->kind == AMDFLOAT_TOOLBAR &&
	    (pDesc->orientation < 0 || pDesc->orientation > 1))
		return -1;
	if (pDesc->kind == AMDFLOAT_FAB && (pDesc->expand < 0 || pDesc->expand > 3))
		return -1;
	if (pDesc->iconSize < 0 || pDesc->iconSize > 1)
		return -1;

	
	const int nMaxItems = (pDesc->kind == AMDFLOAT_FAB) ? 9 : 12;
	if (pDesc->items == NULL || pDesc->itemCount <= 0 || pDesc->itemCount > nMaxItems)
		return -1;

	
	for (size_t e = 0; e < m_floatEntries.size(); ++e)
	{
		if (m_floatEntries[e].name == pDesc->name)
			return -1;
	}
	
	
	if ((int)m_floatEntries.size() >= 8)
		return -1;

	const size_t nCapacity = (size_t)(ID_PLUGIN_CMD_LAST - ID_PLUGIN_CMD_FIRST + 1);
	if (m_items.size() + (size_t)pDesc->itemCount > nCapacity)
		return -1;

	
	for (int i = 0; i < pDesc->itemCount; ++i)
	{
		const iAmdEdt_FloatItemDesc& d = pDesc->items[i];
		if (d.structSize != sizeof(iAmdEdt_FloatItemDesc))
			return -1;
		if (d.name == NULL || d.name[0] == 0)
			return -1;
		if (d.title == NULL || d.title[0] == 0)
			return -1;
		if (d.pIcon == NULL)
			return -1;   
		if (d.onClick == NULL)
			return -1;
		for (int j = 0; j < i; ++j)
		{
			if (strcmp(d.name, pDesc->items[j].name) == 0)
				return -1;   
		}
	}

	AmdFloatEntryItem entry;
	entry.nHandle     = m_nNextHandle++;
	entry.name        = pDesc->name;
	entry.kind        = pDesc->kind;
	entry.anchor      = pDesc->anchor;
	entry.orientation = pDesc->orientation;
	entry.expand      = pDesc->expand;
	entry.iconSize    = pDesc->iconSize;

	for (int i = 0; i < pDesc->itemCount; ++i)
	{
		const iAmdEdt_FloatItemDesc& d = pDesc->items[i];
		Item it;
		it.title         = d.title;              
		it.surface       = AMD_SURFACE_FLOAT_ITEM;
		it.name          = d.name;
		it.onClick       = NULL;
		it.isEnabled     = NULL;
		it.pIcon         = d.pIcon;              
		it.pIconSelected = d.pIconSelected;
		it.pUserData     = d.pUserData;
		it.onClickEntry  = d.onClick;
		it.group         = 0;
		it.context       = 0;
		it.nGroupId      = 0;
		it.handle        = m_nNextHandle++;
		m_items.push_back(it);

		AmdFloatItem fi;
		fi.handle        = it.handle;
		fi.name          = d.name;
		fi.title         = d.title;
		fi.pIcon         = d.pIcon;
		fi.pIconSelected = d.pIconSelected;
		fi.pUserData     = d.pUserData;
		fi.onClick       = d.onClick;
		entry.items.push_back(fi);
	}

	m_floatEntries.push_back(entry);
	++m_nFloatRevision;
	return entry.nHandle;
}

int CAmdEdt_PluginRegistry::UnregisterFloatingEntry(const char* pszName)
{
	if (pszName == NULL || pszName[0] == 0)
		return 0;
	for (size_t e = 0; e < m_floatEntries.size(); ++e)
	{
		if (m_floatEntries[e].name != pszName)
			continue;
		const AmdFloatEntryItem& entry = m_floatEntries[e];
		for (size_t j = 0; j < entry.items.size(); ++j)
		{
			const long long h = entry.items[j].handle;
			for (size_t k = 0; k < m_items.size(); ++k)
			{
				if (m_items[k].handle == h)
				{
					InvalidateAt((int)k);   
					break;
				}
			}
		}
		m_floatEntries.erase(m_floatEntries.begin() + e);
		++m_nFloatRevision;
		return 1;
	}
	return 0;
}

int CAmdEdt_PluginRegistry::CountFloatingEntries() const
{
	return (int)m_floatEntries.size();
}

bool CAmdEdt_PluginRegistry::GetFloatingEntry(int i, AmdFloatEntryItem* pOut) const
{
	if (i < 0 || i >= (int)m_floatEntries.size() || pOut == NULL)
		return false;
	*pOut = m_floatEntries[(size_t)i];
	return true;
}
