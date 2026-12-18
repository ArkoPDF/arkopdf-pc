#pragma once






































enum iAmdEdt_WidgetKind
{
	AMDWIDGET_BUTTON = 0,   
	AMDWIDGET_CHECK  = 1,   
	AMDWIDGET_RADIO  = 2,   
	AMDWIDGET_EDIT   = 3,   
	AMDWIDGET_COMBO  = 4,   
	AMDWIDGET_SLIDER = 5,   
	AMDWIDGET_TAB    = 6    
	
};


#define AMDWIDGET_F_PRIMARY   0x01   
#define AMDWIDGET_F_DISABLED  0x02   

struct iAmdEdt_WidgetDesc
{
	unsigned       structSize;   
	int            kind;         
	const wchar_t* text;         
	unsigned       id;           
	
	const wchar_t* comboItems;   
	int            comboInitSel; 
	int            flags;        
};


struct iAmdEdt_DlgWidgets
{
	unsigned structSize;         

	
	
	
	void* (*Create)(void* parentHwnd, const iAmdEdt_WidgetDesc* pDesc, const int* rcPixels);

	
	
	void (*Destroy)(void* widgetHwnd);

	void (*SetText)(void* widgetHwnd, const wchar_t* text);
	int  (*GetText)(void* widgetHwnd, wchar_t* buf, int cch);
	void (*Enable)(void* widgetHwnd, int bEnable);
	void (*MoveTo)(void* widgetHwnd, const int* rcPixels);

	
	void (*ComboAddString)(void* widgetHwnd, const wchar_t* text);
	int  (*ComboGetSel)(void* widgetHwnd);          
	void (*ComboSetSel)(void* widgetHwnd, int iSel);
	int  (*GetCheck)(void* widgetHwnd);             
	void (*SetCheck)(void* widgetHwnd, int nCheck);
	
	
	void (*AddRadioSibling)(void* widgetA, void* widgetB);
};
