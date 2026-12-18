#pragma once






































































































#define AMD_PLUGIN_ABI_VERSION 9




enum AmdPluginSurface
{
    AMDP_SURFACE_HOME_MENU = 1,     
    
    
    AMDP_SURFACE_NAV_PANEL = 2,
};


struct AmdPluginEntry
{
    
    
    unsigned       structSize;

    
    const wchar_t* title;

    
    int            surface;

    
    
    
    
    void         (*onClick)(long long handle);

    
    
    int          (*isEnabled)(long long handle);

    
    
};




class IAmdPluginHost
{
public:
    
    virtual int  GetApiVersion() = 0;

    
    
    virtual void GetHostVersion(wchar_t* buf, int cch) = 0;

    
    
    virtual const wchar_t* GetBuildTag() = 0;

    
    
    
    
    
    virtual void* GetMainWindow() = 0;

    
    
    
    
    
    
    virtual void* GetAppInterface() = 0;

    
    
    
    virtual int  RegisterEntry(const AmdPluginEntry* pEntry) = 0;

    
    virtual void UnregisterEntry(int handle) = 0;

    
    
    virtual void Log(const wchar_t* msg) = 0;

protected:
    
    ~IAmdPluginHost() {}
};


class IAmdPlugin
{
public:
    
    virtual int  GetApiVersion() = 0;

    
    
    virtual void Init(IAmdPluginHost* pHost) = 0;

    
    virtual void Exit() = 0;

protected:
    ~IAmdPlugin() {}
};










































#define AMD_PLUGIN_EXPORT_GETAPIVERSION  "AmdPlugin_GetApiVersion"
#define AMD_PLUGIN_EXPORT_BUILDSIGNATURE "AmdPlugin_GetBuildSignature"
#define AMD_PLUGIN_EXPORT_CREATE         "AmdPlugin_Create"













#include <stdio.h>
#include <wchar.h>

inline const wchar_t* AmdPlugin_MakeBuildSignature()
{
    static wchar_t s_sig[192];
    if (s_sig[0] == 0)
    {
        swprintf_s(s_sig, 192, L"msvc%d|%s|%s|%s",
            (int)_MSC_VER,
#ifdef _DLL
            L"MD",
#else
            L"MT",
#endif
#ifdef _AFXDLL
            L"mfc-dyn",
#else
            L"mfc-static",
#endif
            L"intl"
        );
    }
    return s_sig;
}












inline bool AmdPlugin_BuildSignaturesCompatible(const wchar_t* pszPlugin, const wchar_t* pszHost)
{
    if (pszPlugin == NULL || pszHost == NULL || *pszPlugin == L'\0' || *pszHost == L'\0')
        return false;

    int nBars = 0;
    for (const wchar_t* p = pszPlugin; *p; ++p)
    {
        if (*p != L'|')
            continue;
        if (++nBars == 3)
        {
            
            const size_t nPrefix = (size_t)(p - pszPlugin) + 1;
            return wcsncmp(pszPlugin, pszHost, nPrefix) == 0;
        }
    }
    
    return wcscmp(pszPlugin, pszHost) == 0;
}

