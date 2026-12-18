#pragma once














class IPDF_DIBitmap;      
class iAmdEdt_PageView;   















typedef void (*iAmdEdt_OnEntryClick)(long long handle, void* pUserData, void* pContext);


















enum iAmdEdt_ToolGroup
{
	AMDGRP_READ         = 0,   
	AMDGRP_EDIT         = 1,   
	AMDGRP_ANNOT        = 2,   
	AMDGRP_CONVERT      = 3,   
	AMDGRP_PAGES        = 4,   
	AMDGRP_PROTECT      = 5,   
	AMDGRP_TOOLS        = 6,   
	AMDGRP_FIRST_PLUGIN = 100  
};




























enum iAmdEdt_MenuContext
{
	AMDUI_CTX_TITLEBAR_MORE = 1,   
	AMDUI_CTX_DOCVIEW       = 2,   
	AMDUI_CTX_PAGETHUMB     = 3,   
	AMDUI_CTX_ANNOTLIST     = 4,   
	AMDUI_CTX_ATTACHMENT    = 5,   
	AMDUI_CTX_FILELIST      = 6,   
	AMDUI_CTX_HOME          = 7    
};




struct iAmdEdt_ToolMenuItemDesc
{
	unsigned       structSize;      
	const char*    name;            
	const wchar_t* title;           
	IPDF_DIBitmap* pIcon;           
	void*          pUserData;       
	iAmdEdt_OnEntryClick onClick;   
};


struct iAmdEdt_ToolBtnDesc
{
	unsigned       structSize;      
	const char*    name;            
	const wchar_t* title;           
	IPDF_DIBitmap* pIcon;           
	IPDF_DIBitmap* pIconSelected;   
	int            group;           
	void*          pUserData;       
	iAmdEdt_OnEntryClick onClick;   
	
	const iAmdEdt_ToolMenuItemDesc* pMenuItems;
	int            menuItemCount;
};




struct iAmdEdt_ToolGroupDesc
{
	unsigned       structSize;      
	const char*    name;            
	const wchar_t* title;           
	IPDF_DIBitmap* pIcon;           
	IPDF_DIBitmap* pIconSelected;   
	int*           pOutGroupId;     
};


struct iAmdEdt_MenuItemDesc
{
	unsigned       structSize;      
	const char*    name;            
	const wchar_t* title;           
	int            context;         
	void*          pUserData;       
	iAmdEdt_OnEntryClick onClick;   
};





















enum iAmdEdt_FloatKind
{
	AMDFLOAT_TOOLBAR = 1,   
	AMDFLOAT_FAB     = 2    
};

struct iAmdEdt_FloatItemDesc
{
	unsigned       structSize;      
	const char*    name;            
	const wchar_t* title;           
	IPDF_DIBitmap* pIcon;           
	IPDF_DIBitmap* pIconSelected;   
	void*          pUserData;       
	iAmdEdt_OnEntryClick onClick;   
};

struct iAmdEdt_FloatEntryDesc
{
	unsigned                     structSize;   
	const char*                  name;         
	int                          kind;         
	int                          anchor;       
	int                          orientation;  
	int                          expand;       
	int                          iconSize;     
	int                          itemCount;    
	const iAmdEdt_FloatItemDesc* items;        
};

