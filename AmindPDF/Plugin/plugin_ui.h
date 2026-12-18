#pragma once

class CMenu;
class CWnd;
class IPDF_DIBitmap;           
class CAmdEdt_Menu;            
class CAmdEdt_MainToolGroup;   
class CAmdEdt_MainToolBtn;     










namespace amdui
{
	
	
	void* CurrentPageView();

	
	
	
	
	void InvokeEntry(long long handle);

	
	
	
	
	
	
	
	
	
	
	int AppendPluginMenuItems(CMenu& menu, int nContext);
	int AppendPluginMenuItems(CAmdEdt_Menu& menu, int nContext);

	
	
	
	
	
	bool InvokeMenuById(unsigned nCmdId);

	
	
	
	
	
	
	
	
	
	
	
	

	
	int  CountPluginToolGroups();
	int  PluginGroupIdAt(int k);

	
	
	
	
	
	
	int  ToolGroupKeyForToolbarGroup(int iToolbarGroup);

	
	unsigned PluginToolBtnIdOf(long long handle);
	unsigned PluginToolTabIdOf(int k);

	
	
	
	CAmdEdt_MainToolBtn* CreatePluginEntryButton(long long handle,
	                                             const wchar_t* title,
	                                             IPDF_DIBitmap* pIcon,
	                                             IPDF_DIBitmap* pIconSelected,
	                                             CWnd* pParent,
	                                             CWnd* pTargetCmdWnd);

	
	
	
	
	
	
	
	
	
	
	
	
	int  PluginTabSlotFromName(LPCSTR pszName);

	
	
	
	
	int  AppendPluginToolButtons(CAmdEdt_MainToolGroup* pGroup, int iToolbarGroup,
	                             CWnd* pParent, CWnd* pTargetCmdWnd);
}
