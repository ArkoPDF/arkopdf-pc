
#include <windows.h>
#include <strsafe.h>
#include <msi.h>
#include <winreg.h>
#include <stdlib.h>
#include <locale.h>



#ifndef NDEBUG
static void DebugMessage(const wchar_t *format,...)
{
    va_list ap;
    va_start(ap,format);
    
    _locale_t loc = _create_locale(LC_ALL,"");
    const int len = _vscwprintf_p_l(format,loc,ap)+1;
    wchar_t *buffer = new wchar_t[len];

    _vswprintf_p_l(buffer,len,format,loc,ap);
    _free_locale(loc);
    va_end(ap);
    OutputDebugStringW(buffer);

    delete[] buffer;
}
static void DebugMessage(const char *format,...)
{
    va_list ap;
    va_start(ap,format);
    
    _locale_t loc = _create_locale(LC_ALL,"");
    const int len = _vscprintf_p_l(format,loc,ap)+1;
    char *buffer = new char[len];

    _vsprintf_p_l(buffer,len,format,loc,ap);
    _free_locale(loc);
    va_end(ap);
    OutputDebugStringA(buffer);

    delete[] buffer;
}

#else
#define DebugMessage(a,...)
#endif





















HMODULE GetPrivateMAPI();
void UnLoadPrivateMAPI();
void ForceOutlookMAPI();


const WCHAR WszKeyNameMailClient[] = L"Software\\Clients\\Mail";
const WCHAR WszValueNameDllPathEx[] = L"DllPathEx";
const WCHAR WszValueNameDllPath[] = L"DllPath";

const CHAR SzValueNameMSI[] = "MSIComponentID";
const CHAR SzValueNameLCID[] = "MSIApplicationLCID";

const WCHAR WszOutlookMapiClientName[] = L"Microsoft Outlook";

const WCHAR WszMAPISystemPath[] = L"%s\\%s";

static const WCHAR WszPrivateMAPI[] = L"olmapi32.dll";
static const WCHAR WszPrivateMAPI_11[] = L"msmapi32.dll";
static const WCHAR WszMapi32[] = L"mapi32.dll";
static const WCHAR WszMapiStub[] = L"mapistub.dll";

static const CHAR SzFGetComponentPath[] = "FGetComponentPath";



volatile ULONG g_ulDllSequenceNum = 1;



static bool s_fForceOutlookMAPI = false;

static volatile HMODULE		g_hinstMAPI = NULL;

HMODULE GetMAPIHandle()
{
	return g_hinstMAPI;
}

void SetMAPIHandle(HMODULE hinstMAPI)
{
	HMODULE	hinstNULL = NULL;
	HMODULE	hinstToFree = NULL;

	if (hinstMAPI == NULL)
	{
		hinstToFree = (HMODULE)InterlockedExchangePointer((PVOID*)&g_hinstMAPI, hinstNULL);
	}
	else
	{
		
		HMODULE	hinstPrev;
		hinstPrev = (HMODULE)InterlockedCompareExchangePointer(reinterpret_cast<volatile PVOID*>(&g_hinstMAPI), hinstMAPI, hinstNULL);
		if (NULL != hinstPrev)
		{
			hinstToFree = hinstMAPI;
		}

		
		
		InterlockedIncrement(reinterpret_cast<volatile LONG*>(&g_ulDllSequenceNum));
	}
	if (NULL != hinstToFree)
	{
		FreeLibrary(hinstToFree);
	}
}





DWORD RegQueryWszExpand(HKEY hKey, LPCWSTR lpValueName, LPWSTR lpValue, DWORD cchValueLen)
{
	DWORD dwErr = ERROR_SUCCESS;
	DWORD dwType = 0;

	WCHAR rgchValue[MAX_PATH];
	DWORD dwSize = sizeof(rgchValue);

	dwErr = RegQueryValueExW(hKey, lpValueName, 0, &dwType, (LPBYTE) &rgchValue, &dwSize);

	if (dwErr == ERROR_SUCCESS)
	{
		if (dwType == REG_EXPAND_SZ)
		{
			
			DWORD cch = ExpandEnvironmentStringsW(rgchValue, lpValue, cchValueLen);
			if ((0 == cch) || (cch > cchValueLen))
			{
				dwErr = ERROR_INSUFFICIENT_BUFFER;
				goto Exit;
			}
		}
		else if (dwType == REG_SZ)
		{
			wcscpy_s(lpValue, cchValueLen, rgchValue);
		}
	}
Exit:
	return dwErr;
}





HMODULE LoadMAPIFromSystemDir()
{
	WCHAR szSystemDir[MAX_PATH] = {0};

	if (GetSystemDirectoryW(szSystemDir, MAX_PATH))
	{
		WCHAR szDLLPath[MAX_PATH] = {0};
		swprintf_s(szDLLPath, _countof(szDLLPath), WszMAPISystemPath, szSystemDir, WszMapi32);
        SetDllDirectory(NULL);  
		return LoadLibraryW(szDLLPath);
	}

	return NULL;
}





HMODULE LoadMAPIStubFromSystemDir()
{
    WCHAR szSystemDir[MAX_PATH] = {0};

    if (GetSystemDirectoryW(szSystemDir, MAX_PATH))
    {
        WCHAR szDLLPath[MAX_PATH] = {0};
        swprintf_s(szDLLPath, _countof(szDLLPath), WszMAPISystemPath, szSystemDir, WszMapiStub);
        SetDllDirectory(NULL);  
        return LoadLibraryW(szDLLPath);
    }

    return NULL;
}







BOOL GetComponentPath(LPCSTR szComponent, LPSTR szQualifier, LPSTR szDllPath, DWORD cchBufferSize, BOOL fInstall)
{
	HMODULE hMapiStub = NULL;
BOOL fReturn = FALSE;

	typedef BOOL (STDAPICALLTYPE *FGetComponentPathType)(LPCSTR, LPSTR, LPSTR, DWORD, BOOL);

    SetDllDirectory(NULL);  
	hMapiStub = LoadMAPIFromSystemDir();  
	if (!hMapiStub)
		hMapiStub = LoadMAPIStubFromSystemDir();  

	if (hMapiStub)
	{
		FGetComponentPathType pFGetCompPath = (FGetComponentPathType)GetProcAddress(hMapiStub, SzFGetComponentPath);

		fReturn = pFGetCompPath(szComponent, szQualifier, szDllPath, cchBufferSize, fInstall);

		FreeLibrary(hMapiStub);
	}

	return fReturn;
}






HMODULE LoadMailClientFromMSIData(HKEY hkeyMapiClient)
{
	HMODULE		hinstMapi = NULL;
	CHAR		rgchMSIComponentID[MAX_PATH];
	CHAR		rgchMSIApplicationLCID[MAX_PATH];
	CHAR		rgchComponentPath[MAX_PATH];
	DWORD		dwType = 0;

	DWORD dwSizeComponentID = sizeof(rgchMSIComponentID);
	DWORD dwSizeLCID = sizeof(rgchMSIApplicationLCID);

	if (ERROR_SUCCESS == RegQueryValueExA(	hkeyMapiClient, SzValueNameMSI,0,
											&dwType, (LPBYTE) &rgchMSIComponentID, &dwSizeComponentID)
		&& ERROR_SUCCESS == RegQueryValueExA(	hkeyMapiClient, SzValueNameLCID,0,
												&dwType, (LPBYTE) &rgchMSIApplicationLCID, &dwSizeLCID))
	{
		if (GetComponentPath(rgchMSIComponentID, rgchMSIApplicationLCID, 
			rgchComponentPath, _countof(rgchComponentPath), FALSE))
		{
            DebugMessage("MsiComponentId:%s, MsiApplicationLCID:%s, ComponentPath:%s",rgchMSIComponentID,rgchMSIApplicationLCID,rgchComponentPath);
            SetDllDirectory(NULL);  
			hinstMapi = LoadLibraryA(rgchComponentPath);
		}
	}
	return hinstMapi;
}





HMODULE LoadMailClientFromDllPath(HKEY hkeyMapiClient)
{
	HMODULE		hinstMapi = NULL;
	WCHAR		rgchDllPath[MAX_PATH];

	DWORD dwSizeDllPath = _countof(rgchDllPath);

    DebugMessage(L"LoadMailClientFromDllPath Try %s in the registry.",WszValueNameDllPathEx);
	if (ERROR_SUCCESS == RegQueryWszExpand(	hkeyMapiClient, WszValueNameDllPathEx, rgchDllPath, dwSizeDllPath))
	{
        DebugMessage(L"LoadMailClientFromDllPath Load %s.",rgchDllPath);
        SetDllDirectory(NULL);  
		hinstMapi = LoadLibraryW(rgchDllPath);
	}

	if (!hinstMapi)
	{
        DebugMessage(L"LoadMailClientFromDllPath Load from %s failed.",WszValueNameDllPathEx);
		dwSizeDllPath = _countof(rgchDllPath);

        DebugMessage(L"LoadMailClientFromDllPath Try %s in the registry.",WszValueNameDllPath);
		if (ERROR_SUCCESS == RegQueryWszExpand(	hkeyMapiClient, WszValueNameDllPath, rgchDllPath, dwSizeDllPath))
		{
            SetDllDirectory(NULL);  
            DebugMessage(L"LoadMailClientFromDllPath Load %s.",rgchDllPath);
			hinstMapi = LoadLibraryW(rgchDllPath);
            if(!hinstMapi)
            {
                DebugMessage(L"LoadMailClientFromDllPath Load %s failed.",rgchDllPath);
            }
		}
	}
	return hinstMapi;
}








HMODULE LoadRegisteredMapiClient(LPCWSTR pwzProviderOverride)
{
    DebugMessage(L"LoadRegisteredMapiClient %s",pwzProviderOverride);
	HMODULE		hinstMapi = NULL;
	DWORD		dwType;
	HKEY 		hkey = NULL, hkeyMapiClient = NULL;
	WCHAR		rgchMailClient[MAX_PATH];
	LPCWSTR		pwzProvider = pwzProviderOverride;

	
	if (ERROR_SUCCESS == RegOpenKeyExW( HKEY_LOCAL_MACHINE,
										WszKeyNameMailClient,
										0,
										KEY_READ,
										&hkey))
	{
		
		if (!pwzProvider)
		{
			
            DebugMessage(L"LoadRegisteredMapiClient Not provider is specified, get the default provider.");
			DWORD dwSize = sizeof(rgchMailClient);
			if SUCCEEDED(RegQueryValueExW(	hkey,
				NULL,
				0,
				&dwType,
				(LPBYTE) &rgchMailClient,
				&dwSize))

				if (dwType != REG_SZ)
				goto Error;
            DebugMessage(L"LoadRegisteredMapiClient Default provider:%s",rgchMailClient);

			pwzProvider = rgchMailClient;
		}

		if (pwzProvider)
		{
			if SUCCEEDED(RegOpenKeyExW( hkey,
				pwzProvider,
				0,
				KEY_READ,
				&hkeyMapiClient))
			{
                DebugMessage(L"LoadRegisteredMapiClient Try load mail client from msi data.");
				hinstMapi = LoadMailClientFromMSIData(hkeyMapiClient);

				if (!hinstMapi)
                {
                    DebugMessage(L"LoadRegisteredMapiClient Load mail client from msi data failed.");
                    DebugMessage(L"LoadRegisteredMapiClient Try load mail client from dll path.");
					hinstMapi = LoadMailClientFromDllPath(hkeyMapiClient);
                }
			}
		}
	}

Error:
	return hinstMapi;
}



HMODULE GetDefaultMapiHandle()
{
	HMODULE	hinstMapi = NULL;

	
	
	if (s_fForceOutlookMAPI)
		hinstMapi = LoadRegisteredMapiClient(WszOutlookMapiClientName);
	else
		hinstMapi = LoadRegisteredMapiClient(NULL);

	
	if (!hinstMapi && !s_fForceOutlookMAPI)
	{
		hinstMapi = LoadMAPIFromSystemDir();
	}

	return hinstMapi;
}






HMODULE AttachToMAPIDll(const WCHAR *wzMapiDll)
{
	HMODULE	hinstPrivateMAPI = NULL;
	GetModuleHandleExW(0UL, wzMapiDll, &hinstPrivateMAPI);
	return hinstPrivateMAPI;
}


void UnLoadPrivateMAPI()
{
	HMODULE hinstPrivateMAPI = NULL;

	hinstPrivateMAPI = GetMAPIHandle();
	if (NULL != hinstPrivateMAPI)
	{
		SetMAPIHandle(NULL);
	}
}

void ForceOutlookMAPI(bool fForce)
{
	s_fForceOutlookMAPI = fForce;
}


HMODULE GetPrivateMAPI()
{
	HMODULE hinstPrivateMAPI = GetMAPIHandle();

	if (NULL == hinstPrivateMAPI)
	{
		
		hinstPrivateMAPI = AttachToMAPIDll(WszPrivateMAPI);

		
		
		if (NULL == hinstPrivateMAPI)
		{
			hinstPrivateMAPI = AttachToMAPIDll(WszPrivateMAPI_11);
		}

		
		
		if (NULL == hinstPrivateMAPI)
		{
			hinstPrivateMAPI = GetDefaultMapiHandle();
		}

		if (NULL != hinstPrivateMAPI)
		{
			SetMAPIHandle(hinstPrivateMAPI);
		}

		
		
		
		return GetMAPIHandle();
	}

	return hinstPrivateMAPI;
}
