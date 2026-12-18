#pragma once














class IPDF_DIBitmap;   


struct iAmdEdt_PanelDesc
{
	
	unsigned       structSize;

	
	
	
	const char*    name;

	
	
	
	
	
	
	
	
	
	IPDF_DIBitmap* pIcon;           
	IPDF_DIBitmap* pIconSelected;   

	
	const wchar_t* title;

	
	
	
	void*          pUserData;

	
	
	
	
	
	void*        (*create)(void* parentHwnd, long long handle, void* pUserData);

	
	
	
	void         (*destroy)(void* panelHwnd, long long handle, void* pUserData);
};
