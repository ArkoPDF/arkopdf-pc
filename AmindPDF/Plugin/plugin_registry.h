#pragma once

#include <vector>

struct AmdPluginEntry;        
struct iAmdEdt_PanelDesc;     
struct iAmdEdt_ToolBtnDesc;   
struct iAmdEdt_ToolGroupDesc; 
struct iAmdEdt_MenuItemDesc;  
class IPDF_DIBitmap;          
typedef void (*iAmdEdt_OnEntryClick)(long long, void*, void*);




#define AMD_SURFACE_NAV_PANEL   2
#define AMD_SURFACE_TOOL_BTN    3
#define AMD_SURFACE_TOOL_GROUP  4
#define AMD_SURFACE_MENU_ITEM   5


#define AMD_SURFACE_FLOAT_ENTRY 6
#define AMD_SURFACE_FLOAT_ITEM  7



#define AMD_TOOLGROUP_FIRST_PLUGIN  100




struct AmdPluginItem                 
{
	long long handle;
	CString   title;
	int       surface;
	void    (*onClick)(long long);
	int     (*isEnabled)(long long);
};

struct AmdNavPanelItem               
{
	long long      handle;
	CString        name;
	CString        title;
	IPDF_DIBitmap* pIcon;
	IPDF_DIBitmap* pIconSelected;
	void*          pUserData;
	void*        (*create)(void* parentHwnd, long long handle, void* pUserData);
	void         (*destroy)(void* panelHwnd, long long handle, void* pUserData);
};

struct AmdToolMenuItem
{
	CString              name;
	CString              title;
	IPDF_DIBitmap*       pIcon;
	void*                pUserData;
	iAmdEdt_OnEntryClick onClick;
};

struct AmdToolBtnItem                
{
	long long            handle;
	CString              name;
	CString              title;
	IPDF_DIBitmap*       pIcon;
	IPDF_DIBitmap*       pIconSelected;
	int                  group;
	void*                pUserData;
	iAmdEdt_OnEntryClick onClick;
	std::vector<AmdToolMenuItem> menuItems;
};

struct AmdToolGroupItem              
{
	long long      handle;
	CString        name;
	CString        title;
	IPDF_DIBitmap* pIcon;
	IPDF_DIBitmap* pIconSelected;
	int            nGroupId;         
};

struct AmdMenuItem                   
{
	long long            handle;
	CString              name;
	CString              title;
	int                  context;
	void*                pUserData;
	iAmdEdt_OnEntryClick onClick;
};



struct AmdFloatItem
{
	long long            handle;
	CString              name;
	CString              title;
	IPDF_DIBitmap*       pIcon;
	IPDF_DIBitmap*       pIconSelected;
	void*                pUserData;
	iAmdEdt_OnEntryClick onClick;
};



struct AmdFloatEntryItem
{
	int                 nHandle;      
	CString             name;         
	int                 kind;         
	int                 anchor;       
	int                 orientation;  
	int                 expand;       
	int                 iconSize;     
	std::vector<AmdFloatItem> items;
};















class CAmdEdt_PluginRegistry
{
public:
	static CAmdEdt_PluginRegistry& Get();

	
	int  Register(const AmdPluginEntry* pEntry);
	void Unregister(int handle);
	BOOL IsValid(int handle) const;
	int  Count(int nSurface) const;
	bool GetItem(int nSurface, int i, AmdPluginItem* pOut) const;
	UINT GetCmdId(int nSurface, int i) const;   
	bool GetItemByCmdId(UINT nID, int nSurface, AmdPluginItem* pOut) const;
	bool Dispatch(UINT nID, int nSurface);

	
	int  RegisterNavPanel(const iAmdEdt_PanelDesc* pDesc);
	int  UnregisterNavPanelByName(const char* pszName);
	void UnregisterAllNavPanels();              
	void TrackPanelWindow(int nHandle, void* hwnd);
	void UntrackPanelWindow(int nHandle, void* hwnd);
	int  CountNavPanels() const;
	bool GetNavPanel(int i, AmdNavPanelItem* pOut) const;
	bool GetNavPanelByCmdId(UINT nID, AmdNavPanelItem* pOut) const;
	UINT GetNavPanelCmdId(int i) const;

	
	
	int  RegisterToolButton(const iAmdEdt_ToolBtnDesc* pDesc);
	int  UnregisterToolButton(const char* pszName);
	int  RegisterToolGroup(const iAmdEdt_ToolGroupDesc* pDesc);
	int  UnregisterToolGroup(const char* pszName);
	int  RegisterMenuItem(const iAmdEdt_MenuItemDesc* pDesc);
	int  UnregisterMenuItem(const char* pszName);

	
	
	int  RegisterFloatingEntry(const iAmdEdt_FloatEntryDesc* pDesc);
	int  UnregisterFloatingEntry(const char* pszName);
	int  CountFloatingEntries() const;
	bool GetFloatingEntry(int i, AmdFloatEntryItem* pOut) const;
	
	int  FloatingRevision() const { return m_nFloatRevision; }

	
	
	int  CountToolButtons(int nGroup) const;
	bool GetToolButton(int nGroup, int i, AmdToolBtnItem* pOut) const;
	
	int  CountToolGroups() const;
	bool GetToolGroup(int i, AmdToolGroupItem* pOut) const;
	
	bool GetToolGroupByGroupId(int nGroupId, AmdToolGroupItem* pOut) const;

	
	int  CountMenuItems(int nContext) const;
	bool GetMenuItem(int nContext, int i, AmdMenuItem* pOut) const;
	
	
	UINT MenuCmdIdOf(int nContext, int i) const;
	
	
	
	
	bool GetMenuContextByCmdId(UINT nCmdID, int* pOutContext) const;
	
	
	
	bool InvokeMenuItem(UINT nCmdId, void* pContext);

	
	
	
	bool InvokeByHandle(long long handle, void* pContext);

	
	
	void UnregisterAllUiEntries();

private:
	
	
	CAmdEdt_PluginRegistry() : m_nNextHandle(1), m_nNextGroupId(AMD_TOOLGROUP_FIRST_PLUGIN), m_nFloatRevision(0) {}
	CAmdEdt_PluginRegistry(const CAmdEdt_PluginRegistry&);
	CAmdEdt_PluginRegistry& operator=(const CAmdEdt_PluginRegistry&);

	struct Item
	{
		CString title;
		int     surface;
		
		void  (*onClick)(long long);
		int   (*isEnabled)(long long);
		
		CString        name;
		IPDF_DIBitmap* pIcon;
		IPDF_DIBitmap* pIconSelected;
		void* (*createPanel)(void* parentHwnd, long long, void*);
		void  (*destroyPanel)(void* panelHwnd, long long, void*);
		std::vector<void*> liveWindows;   
		
		void*                pUserData;
		iAmdEdt_OnEntryClick onClickEntry;
		
		int     group;
		int     nGroupId;
		
		int     context;
		
		std::vector<AmdToolMenuItem> menuItems;

		int     handle;     
	};

	const Item* RawAt(int i) const;
	int  MatchIndex(int nSurface, int i) const;
	
	int  FindIndexByName(const char* pszName, int nSurface, bool bValidOnly) const;
	
	
	int  MatchIndexEx(int nSurface, int nFilter, int i) const;
	
	void InvalidateAt(int k);

	std::vector<Item> m_items;      
	int               m_nNextHandle;
	int               m_nNextGroupId;
	
	std::vector<AmdFloatEntryItem> m_floatEntries;
	int               m_nFloatRevision;   
};
