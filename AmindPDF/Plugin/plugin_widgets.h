#pragma once











#include <map>
#include <set>

struct iAmdEdt_WidgetDesc;
struct iAmdEdt_DlgWidgets;

class CAmdEdt_PluginWidgets
{
public:
	static CAmdEdt_PluginWidgets& Get();

	
	void FillTable(iAmdEdt_DlgWidgets* pOut);

	
	
	static void* CreateWidget(void* parentHwnd, const iAmdEdt_WidgetDesc* pDesc, const int* rcPixels);
	static void  DestroyWidget(void* widgetHwnd);
	static void  SetText(void* widgetHwnd, const wchar_t* text);
	static int   GetText(void* widgetHwnd, wchar_t* buf, int cch);
	static void  Enable(void* widgetHwnd, int bEnable);
	static void  MoveTo(void* widgetHwnd, const int* rcPixels);
	static void ComboAddString(void* widgetHwnd, const wchar_t* text);
	static int  ComboGetSel(void* widgetHwnd);
	static void ComboSetSel(void* widgetHwnd, int iSel);
	static int  GetCheck(void* widgetHwnd);
	static void SetCheck(void* widgetHwnd, int nCheck);
	static void AddRadioSibling(void* widgetA, void* widgetB);

	
	void  DestroyAll();

private:
	CAmdEdt_PluginWidgets() {}
	CAmdEdt_PluginWidgets(const CAmdEdt_PluginWidgets&);
	CAmdEdt_PluginWidgets& operator=(const CAmdEdt_PluginWidgets&);

	
	static LRESULT CALLBACK ParentRouteProc(HWND hWnd, UINT uMsg, WPARAM wParam,
	                                        LPARAM lParam, UINT_PTR uIdSubclass, DWORD_PTR dwRefData);
	
	
	static LRESULT CALLBACK ChildCleanupProc(HWND hWnd, UINT uMsg, WPARAM wParam,
	                                         LPARAM lParam, UINT_PTR uIdSubclass, DWORD_PTR dwRefData);

	std::map<HWND, CButton*> m_objs;   
	std::map<HWND, CWnd*>    m_wndExtra;  
	CWnd* FindExtra(HWND h) const
	{
		std::map<HWND, CWnd*>::const_iterator it = m_wndExtra.find(h);
		return (it != m_wndExtra.end()) ? it->second : NULL;
	}
	std::set<HWND>        m_parents;   
};
