
#include <iosfwd>
#include "Amd_emailutil.h"
#include "Amd_emailsender.h"
#include "MapiStubLibrary/StubUtils.h"
#include <regex>
#include <vector>
#include "Outlook2010MAPIHeaders\Mapi.h"
#include <mapiform.h>
#include <mapiutil.h>
#include <mapival.h>
#include <mapispi.h>

#include <imessage.h>
#include <tnef.h>
#include <msi.h>
#include <assert.h>
#include <memory>



#pragma comment(lib,"msi.lib")

using namespace std;

const wchar_t *g_outlookQualifiedComponents[] = 
{
	L"{E83B4360-C208-4325-9504-0D23003A74A5}", 
	L"{1E77DE88-BCAB-4C37-B9E5-073AF52DFD7A}", 
	L"{24AAE126-0911-478F-A019-07B875EB9996}", 
	L"{BC174BAD-2F53-4855-A1D5-0D575C19B1EA}", 
	L"{BC174BAD-2F53-4855-A1D5-1D575C19B1EA}", 
	0,
};


bool IsMAPISendMailWAvailable( const std::wstring &mapiClientName )
{
    bool bMAPISendMailWAvailable = false;

    if(!mapiClientName.empty())
    {
        HMODULE hMod = LoadRegisteredMapiClient(mapiClientName.c_str());
        if(hMod)
        {
            if(::GetProcAddress(hMod,"MAPISendMailW"))
            {
                bMAPISendMailWAvailable = true;
            }
            FreeLibrary(hMod);
        }
    }

    return bMAPISendMailWAvailable;
}

bool IsMapiV1Available( const std::wstring &mapiClientName)
{
    if(mapiClientName.empty())
    {
        return false;
    }

    HRESULT hRes = S_OK;
    bool isSupported = false;

    HMODULE hMod = TryLoadMapiClientDll(mapiClientName.c_str());
    if(hMod)
    {
        MAPIINIT_0 mapiInit = {MAPI_INIT_VERSION,MAPI_MULTITHREAD_NOTIFICATIONS};
        hRes = MAPIInitialize(&mapiInit);
        if (SUCCEEDED(hRes))
        {
            MAPIUninitialize();
            isSupported = true;
        }
    }

    return isSupported;
}


bool IsMapiClientNeedAgent( const std::wstring &mapiClientName )
{

	if(mapiClientName != L"Microsoft Outlook")
	{
		return false;
	}

	SYSTEM_INFO si;
	GetNativeSystemInfo(&si);
	if(si.wProcessorArchitecture == PROCESSOR_ARCHITECTURE_INTEL)
	{
		
		return false;
	}
	
	if(si.wProcessorArchitecture != PROCESSOR_ARCHITECTURE_AMD64)
	{
		return false;
	}

	assert(si.wProcessorArchitecture == PROCESSOR_ARCHITECTURE_AMD64);

	
BOOL currentProcessIs32Bit = FALSE;

    BOOL ok = IsWow64Process(GetCurrentProcess(),&currentProcessIs32Bit);
    if(!ok)
    {
        
        return true;
    }

    bool outlookIs32Bit = !Outlook64BitDetected();
	

    if(currentProcessIs32Bit && outlookIs32Bit)
    {
        return false;
    }
    else if(!currentProcessIs32Bit && !outlookIs32Bit)
    {
        return false;
    }
    else
    {
        return true;
    }
}

bool IsMapiClientSupportAddressBook( const std::wstring &mapiClientName )
{
	const wchar_t *clientsSupportAddressBook[] = 
	{
		L"Microsoft Outlook",
		0,
	};

	int index = 0;
	while(clientsSupportAddressBook[index])
	{
		if(mapiClientName == clientsSupportAddressBook[index])
		{
			return true;
		}
		index++;
	}
	return false;
}

bool IsEmailAddressValid( const wchar_t *emailAddress )
{
    using namespace std;
    wstring atext = L"[A-Za-z0-9!#\\$%&'\\*\\+/=\\?\\^_`\\{\\|\\}~-]";
    wstring dotAtom = atext+L"+(\\."+atext+L"+)*";
    wstring addrSpec = L"^" +dotAtom + L"@" + dotAtom + L"$";
    wregex re(addrSpec);
    bool bFound =  regex_search(emailAddress,re);
    return bFound;
}

bool EmailAddressListContainsInvalidEntry( const wchar_t *emailAddressList )
{
    auto emailAddresses = SplitEmailAddress(emailAddressList);

    for(int i = 0; i < emailAddresses.size(); i++)
    {
        if(emailAddresses[i].empty())
        {
			
            continue; 
        }
        else if(!IsEmailAddressValid(emailAddresses[i].c_str()))
        {
			
            return true;
        }
    }
    return false;
}

static std::wstring trim( const std::wstring &s,const std::wstring &trimChars = L" " )
{
    using namespace std;
    std::wstring result = s;
    
    while(!result.empty())
    {
        if(trimChars.find(result.back()) != wstring::npos)
        {
            result.pop_back();
        }
        else
        {
            break;
        }
    }
    
    while(!result.empty())
    {
        if(trimChars.find(result.front()) != wstring::npos)
        {
            result.erase(result.begin());
        }
        else
        {
            break;
        }
    }
    return result;
}


std::vector<std::wstring> SplitEmailAddress( const std::wstring &emailAddressList )
{
    std::vector<std::wstring> result;
    if(emailAddressList.empty())
    {
        return result;
    }

	
	std::wstring emailAddressListProcessed = emailAddressList;

	size_t newLinePos = std::wstring::npos;
	do
	{
		newLinePos = emailAddressListProcessed.find(L"\r\n");
		if(newLinePos != std::wstring::npos)
		{
			assert(newLinePos+2 <= emailAddressListProcessed.size());
			emailAddressListProcessed.replace(newLinePos,2,L";");
		}
	}while(newLinePos != std::wstring::npos);
	
	do 
	{
		newLinePos = emailAddressListProcessed.find(L"\n");
		if(newLinePos != std::wstring::npos)
		{
			assert(newLinePos+1 <= emailAddressListProcessed.size());
			emailAddressListProcessed.replace(newLinePos,1,L";");
		}
	} while (newLinePos != std::wstring::npos);

	
    int pos = 0;
    int semicolonPos = 0;
    while(true)
    {
        semicolonPos = emailAddressListProcessed.find(L';',pos);
        if(semicolonPos == wstring::npos)
        {
            std::wstring emailAddress = trim(emailAddressListProcessed.substr(pos));
            if(!emailAddress.empty() 
                && find(result.begin(),result.end(),emailAddress) == result.end())
            {
                result.push_back(emailAddress);
            }
            break;
        }
        else
        {
            if(semicolonPos > pos)
            {
                std::wstring emailAddress = trim(emailAddressListProcessed.substr(pos,semicolonPos-pos));
                if(!emailAddress.empty() 
                    && find(result.begin(),result.end(),emailAddress) == result.end())
                {
                    result.push_back(emailAddress);
                }
            }
            pos = semicolonPos+1;
            if(pos >= emailAddressListProcessed.size())
            {
                break;
            }
        }
    }
    return result;
}

std::wstring JoinEmailAddress( const std::vector<std::wstring> &emailAddresses )
{
    std::wstring result;
    for(int i = 0; i < emailAddresses.size(); i++)
    {
        if(IsEmailAddressValid(emailAddresses[i].c_str()))
        {
            result += emailAddresses[i];
            if(i != emailAddresses.size() - 1)
            {
                result += L";";
            }
        }
    }
    return result;
}

EmailResult ShowAddressBook_MapiV0( std::vector<std::wstring> &toRecipients,
    std::vector<std::wstring> &ccRecipients, 
    std::vector<std::wstring> &bccRecipients,
    const std::wstring &mapiClientName,HWND hWndParent,int editFields )
{
    EmailResult result;
	



































































































































    return result;
}

std::vector<std::wstring> GetRegisteredMapiClients()
{
    std::vector<std::wstring> result;
    HKEY hKey = NULL;
    if(RegOpenKeyEx(HKEY_LOCAL_MACHINE,L"SOFTWARE\\Clients\\Mail",0,KEY_READ,&hKey) != ERROR_SUCCESS)
    {
        return result;
    }

    DWORD nMaxSubKeyLen = 0;
    DWORD nSubKeyCount = 0;
    if(RegQueryInfoKey(hKey,NULL,NULL,NULL,&nSubKeyCount,&nMaxSubKeyLen,NULL,NULL,NULL,NULL,NULL,NULL) != ERROR_SUCCESS)
    {
        RegCloseKey(hKey);
        return result;
    }
    if(nSubKeyCount <= 0 || nMaxSubKeyLen <= 0)
    {
        RegCloseKey(hKey);
        return result;
    }

    wchar_t *buf = new wchar_t[nMaxSubKeyLen+1];
    for(int i = 0; i < nSubKeyCount; i++)
    {
        DWORD nBufSize = nMaxSubKeyLen+1;
        if(RegEnumKeyEx(hKey,i,buf,&nBufSize,NULL,NULL,NULL,NULL) == ERROR_SUCCESS)
        {
            BOOL bIsMapiClient = FALSE;
            HKEY hKeyMapiClient = NULL;

            if(RegOpenKeyEx(hKey,buf,0,KEY_READ,&hKeyMapiClient) == ERROR_SUCCESS)
            {
                DWORD nBufSize = 0;
                if(RegQueryValueEx(hKeyMapiClient,L"DllPath",0,0,0,&nBufSize) == ERROR_SUCCESS)
                {
                    wchar_t *valueBuf = new wchar_t[nBufSize/2+1];
                    if(RegQueryValueEx(hKeyMapiClient,L"DllPath",0,0,(LPBYTE)valueBuf,&nBufSize) == ERROR_SUCCESS)
                    {
                        valueBuf[nBufSize/2] = L'\0';
                        if(wcslen(valueBuf))
                        {
                            bIsMapiClient = TRUE;
                        }
                    }
                    delete [] valueBuf;
                }

                if(RegQueryValueEx(hKeyMapiClient,L"DllPathEx",0,0,0,&nBufSize) == ERROR_SUCCESS)
                {
                    wchar_t *valueBuf = new wchar_t[nBufSize/2+1];
                    if(RegQueryValueEx(hKeyMapiClient,L"DllPathEx",0,0,(LPBYTE)valueBuf,&nBufSize) == ERROR_SUCCESS)
                    {
                        valueBuf[nBufSize/2] = L'\0';
                        if(wcslen(valueBuf))
                        {
                            bIsMapiClient = TRUE;
                        }
                    }
                    delete [] valueBuf;
                }
                if(RegQueryValueEx(hKeyMapiClient,L"MSIComponentID",0,0,0,&nBufSize) == ERROR_SUCCESS)
                {
                    wchar_t *valueBuf = new wchar_t[nBufSize/2+1];
                    if(RegQueryValueEx(hKeyMapiClient,L"MSIComponentID",0,0,(LPBYTE)valueBuf,&nBufSize) == ERROR_SUCCESS)
                    {
                        valueBuf[nBufSize/2] = L'\0';
                        if(wcslen(valueBuf))
                        {
                            bIsMapiClient = TRUE;
                        }
                    }
                    delete [] valueBuf;
                }
                RegCloseKey(hKeyMapiClient);
            }
            if(bIsMapiClient)
            {
                result.push_back(buf);
            }
        }
    }
    delete [] buf;
    RegCloseKey(hKey);
    return result;
}

bool IsMapiClientPresent( const std::wstring &mapiClientName )
{
    vector<wstring> registeredMapiClients = GetRegisteredMapiClients();
    vector<wstring>::const_iterator it = 
        find(registeredMapiClients.begin(),registeredMapiClients.end(),mapiClientName);
    return it != registeredMapiClients.end();
}

std::wstring TryGetSystemDefaultMapiClient()
{
    
    
    std::wstring result;
    HKEY hKey = NULL;
    if(RegOpenKeyEx(HKEY_CURRENT_USER,L"SOFTWARE\\Clients\\Mail",0,KEY_READ,&hKey) == ERROR_SUCCESS)
    {
        DWORD nBufSize = 0;
        if(RegQueryValueEx(hKey,L"",0,0,0,&nBufSize) == ERROR_SUCCESS)
        {

            wchar_t *valueBuf = new wchar_t[nBufSize/2+1];
            if(RegQueryValueEx(hKey,L"",0,0,(LPBYTE)valueBuf,&nBufSize) == ERROR_SUCCESS)
            {
                valueBuf[nBufSize/2] = L'\0';
                result = valueBuf;
            }
            delete [] valueBuf;
        }
    }
    RegCloseKey(hKey);

    if(!result.empty())
    {
        
        
        if(IsMapiClientPresent(result))
        {
            return result;
        }
        else
        {
            
        }
    }

    hKey = NULL;
    if(RegOpenKeyEx(HKEY_LOCAL_MACHINE,L"SOFTWARE\\Clients\\Mail",0,KEY_READ,&hKey) == ERROR_SUCCESS)
    {
        DWORD nBufSize = 0;
        if(RegQueryValueEx(hKey,L"",0,0,0,&nBufSize) == ERROR_SUCCESS)
        {

            wchar_t *valueBuf = new wchar_t[nBufSize/2+1];
            if(RegQueryValueEx(hKey,L"",0,0,(LPBYTE)valueBuf,&nBufSize) == ERROR_SUCCESS)
            {
                valueBuf[nBufSize/2] = L'\0';
                result = valueBuf;
            }
            delete [] valueBuf;
        }
    }
    RegCloseKey(hKey);

    
    

    return result;
}

HMODULE TryLoadMapiClientDll( const std::wstring &mapiClientName ) 
{
	
	HMODULE hMod = NULL;
    if(!mapiClientName.empty())
    {
		
        hMod = LoadRegisteredMapiClient(mapiClientName.c_str());
        if(hMod)
        {
			
            UnLoadPrivateMAPI();
            SetMAPIHandle(hMod);
        }
    }
	else
	{
		
		hMod = LoadMAPIFromSystemDir();
	}

	
	return hMod;
}

namespace
{




class ShowAddressBook_MapiV1_Resources
{
public:
    ShowAddressBook_MapiV1_Resources()
        :mapiV1Inited(false)
        ,lpMapiSession(0)
        ,lpAdrBook(0)
        ,lpAdrList(0)
    {
    }
    virtual ~ShowAddressBook_MapiV1_Resources()
    {
        if(lpAdrList)
        {
            FreePadrlist(lpAdrList);
            lpAdrList = 0;
        }

        if(lpAdrBook)
        {
            lpAdrBook->Release();
            lpAdrBook = 0;
        }

        if(lpMapiSession)
        {
            lpMapiSession->Logoff(0,0,0);
            lpMapiSession->Release();
            lpMapiSession = 0;
        }

        if(mapiV1Inited)
        {
            MAPIUninitialize();
        }
    }
    bool mapiV1Inited;
    LPMAPISESSION lpMapiSession;
    LPADRBOOK lpAdrBook;
    LPADRLIST lpAdrList;
};

}

EmailResult ShowAddressBook_MapiV1( std::vector<std::wstring> &toRecipients,
    std::vector<std::wstring> &ccRecipients,
    std::vector<std::wstring> &bccRecipients,
    const std::wstring &mapiClientName,HWND hWndParent,int editFields )
{
    
    ShowAddressBook_MapiV1_Resources resources;

    EmailResult result;
    TryLoadMapiClientDll(mapiClientName);

	
    HRESULT ret = S_OK;
    MAPIINIT_0 MAPIINIT= { MAPI_INIT_VERSION, MAPI_MULTITHREAD_NOTIFICATIONS} ;
    ret = MAPIInitialize(&MAPIINIT);
    if(ret != S_OK)
    {
        result.setErrorCode(EmailResult::MapiV1InitFailed);
        result.setSpecificErrorCode(ret);
        return result;
    }
    resources.mapiV1Inited = true;

    LPMAPISESSION lpMapiSession = 0;
    ret = MAPILogonEx(
        reinterpret_cast<ULONG_PTR>(hWndParent),
        NULL,
        0,
        MAPI_USE_DEFAULT | MAPI_UNICODE | MAPI_EXTENDED | MAPI_LOGON_UI ,
        &lpMapiSession);
    if(ret != S_OK)
    {
        result.setErrorCode(EmailResult::MapiV1InitFailed);
        result.setSpecificErrorCode(ret);
        return result;
    }
    resources.lpMapiSession = lpMapiSession;

	
    LPADRBOOK lpAdrBook = 0;
	
    ret = lpMapiSession->OpenAddressBook(reinterpret_cast<ULONG_PTR>(hWndParent),NULL,NULL,&lpAdrBook);
    if(ret != MAPI_W_ERRORS_RETURNED && ret != S_OK)
    {
        assert(!"What OpenAddressBook returns is neither S_OK nor MAPI_W_ERRORS_RETURNED");
		result.setErrorCode(EmailResult::GeneralFailure);
		result.setSpecificErrorCode(ret);
		return result;
    }
    resources.lpAdrBook = lpAdrBook;

    ADRPARM adrparam = {0};
    adrparam.ulFlags =  AB_RESOLVE |DIALOG_MODAL;
    adrparam.cDestFields = editFields;

    ULONG nRecips = toRecipients.size() + ccRecipients.size() + bccRecipients.size();

    LPADRLIST lpAdrList = NULL;
    MAPIAllocateBuffer(CbNewSRowSet(nRecips),(LPVOID *)&lpAdrList);
    ZeroMemory(lpAdrList,CbNewSRowSet(nRecips));
    lpAdrList->cEntries = nRecips;

    int index = 0;
    for(int i = 0; i < toRecipients.size(); i++)
    {
        const int PROPERTY_COUNT = 3;

        lpAdrList->aEntries[index].cValues = PROPERTY_COUNT;
        MAPIAllocateBuffer(PROPERTY_COUNT*sizeof(SPropValue),(LPVOID *)&(lpAdrList->aEntries[index].rgPropVals));
        ZeroMemory(lpAdrList->aEntries[index].rgPropVals,PROPERTY_COUNT*sizeof(SPropValue));

        lpAdrList->aEntries[index].rgPropVals[0].ulPropTag = PR_DISPLAY_NAME_W;
		MAPIAllocateMore((toRecipients[i].size()+1)*sizeof(wchar_t),
			lpAdrList->aEntries[index].rgPropVals, (LPVOID*)&lpAdrList->aEntries[index].rgPropVals[0].Value.lpszW);
		wcscpy_s(lpAdrList->aEntries[index].rgPropVals[0].Value.lpszW, 
			(toRecipients[i].size()+1),
			toRecipients[i].c_str());
        
		lpAdrList->aEntries[index].rgPropVals[1].ulPropTag = PR_EMAIL_ADDRESS_W;
		MAPIAllocateMore((toRecipients[i].size()+1)*sizeof(wchar_t),
			lpAdrList->aEntries[index].rgPropVals, (LPVOID*)&lpAdrList->aEntries[index].rgPropVals[1].Value.lpszW);
		wcscpy_s(lpAdrList->aEntries[index].rgPropVals[1].Value.lpszW, 
			(toRecipients[i].size()+1),
			toRecipients[i].c_str());

        lpAdrList->aEntries[index].rgPropVals[2].ulPropTag = PR_RECIPIENT_TYPE;
        lpAdrList->aEntries[index].rgPropVals[2].Value.l = MAPI_TO;
        
		index++;
    }

    for(int i = 0; i < ccRecipients.size(); i++)
    {
        const int PROPERTY_COUNT = 3;

        lpAdrList->aEntries[index].cValues = PROPERTY_COUNT;
        MAPIAllocateBuffer(PROPERTY_COUNT*sizeof(SPropValue),(LPVOID *)&(lpAdrList->aEntries[index].rgPropVals));
        ZeroMemory(lpAdrList->aEntries[index].rgPropVals,PROPERTY_COUNT*sizeof(SPropValue));

		lpAdrList->aEntries[index].rgPropVals[0].ulPropTag = PR_DISPLAY_NAME_W;
		MAPIAllocateMore((ccRecipients[i].size()+1)*sizeof(wchar_t),
			lpAdrList->aEntries[index].rgPropVals, (LPVOID*)&lpAdrList->aEntries[index].rgPropVals[0].Value.lpszW);
		wcscpy_s(lpAdrList->aEntries[index].rgPropVals[0].Value.lpszW, 
			(ccRecipients[i].size()+1),
			ccRecipients[i].c_str());

		lpAdrList->aEntries[index].rgPropVals[1].ulPropTag = PR_EMAIL_ADDRESS_W;
		MAPIAllocateMore((ccRecipients[i].size()+1)*sizeof(wchar_t),
			lpAdrList->aEntries[index].rgPropVals, (LPVOID*)&lpAdrList->aEntries[index].rgPropVals[1].Value.lpszW);
		wcscpy_s(lpAdrList->aEntries[index].rgPropVals[1].Value.lpszW, 
			(ccRecipients[i].size()+1),
			ccRecipients[i].c_str());

        lpAdrList->aEntries[index].rgPropVals[2].ulPropTag = PR_RECIPIENT_TYPE;
        lpAdrList->aEntries[index].rgPropVals[2].Value.l = MAPI_CC;

        index++;
    }

    for(int i = 0; i < bccRecipients.size(); i++)
    {
        const int PROPERTY_COUNT = 3;

        lpAdrList->aEntries[index].cValues = PROPERTY_COUNT;
        MAPIAllocateBuffer(PROPERTY_COUNT*sizeof(SPropValue),(LPVOID *)&(lpAdrList->aEntries[index].rgPropVals));
        ZeroMemory(lpAdrList->aEntries[index].rgPropVals,PROPERTY_COUNT*sizeof(SPropValue));

		lpAdrList->aEntries[index].rgPropVals[0].ulPropTag = PR_DISPLAY_NAME_W;
		MAPIAllocateMore((bccRecipients[i].size()+1)*sizeof(wchar_t),
			lpAdrList->aEntries[index].rgPropVals, (LPVOID*)&lpAdrList->aEntries[index].rgPropVals[0].Value.lpszW);
		wcscpy_s(lpAdrList->aEntries[index].rgPropVals[0].Value.lpszW, 
			(bccRecipients[i].size()+1),
			bccRecipients[i].c_str());

		lpAdrList->aEntries[index].rgPropVals[1].ulPropTag = PR_EMAIL_ADDRESS_W;
		MAPIAllocateMore((bccRecipients[i].size()+1)*sizeof(wchar_t),
			lpAdrList->aEntries[index].rgPropVals, (LPVOID*)&lpAdrList->aEntries[index].rgPropVals[1].Value.lpszW);
		wcscpy_s(lpAdrList->aEntries[index].rgPropVals[1].Value.lpszW, 
			(bccRecipients[i].size()+1),
			bccRecipients[i].c_str());

        lpAdrList->aEntries[index].rgPropVals[2].ulPropTag = PR_RECIPIENT_TYPE;
        lpAdrList->aEntries[index].rgPropVals[2].Value.l = MAPI_BCC;

        index++;
    }

    ULONG_PTR hWnd = reinterpret_cast<ULONG_PTR>(hWndParent);
    ret = lpAdrBook->Address(&hWnd,&adrparam,&lpAdrList);

    resources.lpAdrList = lpAdrList;

    
    if(ret != S_OK)
	{
		result.setErrorCode(EmailResult::GeneralFailure);
		result.setSpecificErrorCode(ret);
		return result;
	}


    toRecipients.resize(0);
    ccRecipients.resize(0);
    bccRecipients.resize(0);

	const ULONG PR_SMTP_ADDRESS = 0x39FE001E;

    for(int i = 0; i < lpAdrList->cEntries; i++)
    {
        std::wstring emailAddress;

        
        LPSPropValue lpEmailAddress = 
            PpropFindProp(lpAdrList->aEntries[i].rgPropVals,lpAdrList->aEntries[i].cValues,PR_EMAIL_ADDRESS_W);
        if(!lpEmailAddress)
        {
            lpEmailAddress = 
                PpropFindProp(lpAdrList->aEntries[i].rgPropVals,lpAdrList->aEntries[i].cValues,PR_EMAIL_ADDRESS_A);
            if(!lpEmailAddress)
            {
                continue;
            }
        }

        if(lpEmailAddress->ulPropTag == PR_EMAIL_ADDRESS_W)
        {
            emailAddress = lpEmailAddress->Value.lpszW;
        }
        else if(lpEmailAddress->ulPropTag == PR_EMAIL_ADDRESS_A)
        {
            emailAddress = Utf8ToUtf16(lpEmailAddress->Value.lpszA);
        }
        else
        {
            assert(!"lpEmailAddress->ulPropTag is invalid.");
        }

        if(!IsEmailAddressValid(emailAddress.c_str()))
        {
            
            LPSPropValue lpSmtpAddress = 
                PpropFindProp(lpAdrList->aEntries[i].rgPropVals,lpAdrList->aEntries[i].cValues,PR_SMTP_ADDRESS);
            if(!lpSmtpAddress)
            {
                continue;
            }
            emailAddress = Utf8ToUtf16(lpSmtpAddress->Value.lpszA);
        }

        if(!IsEmailAddressValid(emailAddress.c_str()))
        {
            continue;
        }

        LPSPropValue lpType = 
            PpropFindProp(lpAdrList->aEntries[i].rgPropVals,lpAdrList->aEntries[i].cValues,PR_RECIPIENT_TYPE);
		assert(lpType);
        if(lpType->Value.l == MAPI_TO)
        {
            toRecipients.push_back(emailAddress);
        }
		else if(lpType->Value.l == MAPI_CC)
		{
			ccRecipients.push_back(emailAddress);
		}
		else if(lpType->Value.l == MAPI_BCC)
		{
			bccRecipients.push_back(emailAddress);
		}
		else
		{
			assert(!"Unknown recipient type.");
		}
    }

    return result;
}

static std::wstring GetOutlookPath(const std::wstring outlookQualifiedComponent,bool *is64Bit)
{
	std::wstring result;
    HRESULT hRes = S_OK;
    DWORD dwValueBuf = 0;
    UINT ret = 0;

    if (is64Bit) *is64Bit = false;

    ret = MsiProvideQualifiedComponentW(
        outlookQualifiedComponent.c_str(),
        L"outlook.x64.exe", 
        (DWORD) INSTALLMODE_DEFAULT,
        NULL,
        &dwValueBuf);
    if (ERROR_SUCCESS == ret)
    {
        if (is64Bit) *is64Bit = true;
    }
    else
    {
        ret = ERROR_SUCCESS;
        ret = MsiProvideQualifiedComponentW(
            outlookQualifiedComponent.c_str(),
            L"outlook.exe", 
            (DWORD) INSTALLMODE_DEFAULT,
            NULL,
            &dwValueBuf);
    }

    if (ERROR_SUCCESS == ret)
    {
        LPTSTR lpszTempPath = NULL;
        dwValueBuf += 1;
        lpszTempPath = new TCHAR[dwValueBuf];

        if (lpszTempPath != NULL)
        {
            ret = MsiProvideQualifiedComponentW(
                outlookQualifiedComponent.c_str(),
                L"outlook.x64.exe", 
                (DWORD) INSTALLMODE_DEFAULT,
                lpszTempPath,
                &dwValueBuf);
            if (ERROR_SUCCESS != ret)
            {
                ret = ERROR_SUCCESS;
                ret = MsiProvideQualifiedComponentW(
                    outlookQualifiedComponent.c_str(),
                    L"outlook.exe", 
                    (DWORD) INSTALLMODE_DEFAULT,
                    lpszTempPath,
                    &dwValueBuf);
            }

            if (ERROR_SUCCESS == ret)
            {
                assert(lpszTempPath);
                result = lpszTempPath;
            }

            delete[] lpszTempPath;
        }
    }

    return result;
}

bool Outlook64BitDetected()
{
#ifdef EMAIL_UTIL_TESTING
    return !EMAIL_UTIL_TEST_OUTLOOK_IS_32BIT;
#endif

    int i = 0;
    while(g_outlookQualifiedComponents[i])
    {
        bool is64Bit = false;
        std::wstring outlookPath = GetOutlookPath(g_outlookQualifiedComponents[i],&is64Bit);
        if(outlookPath.empty())
        {
            
        }
        else
        {
            
            return is64Bit;
        }
        i++;
    }
    
    return false;
}

static std::wstring g_mapi64BitAdapterPath;
void SetSendMailAgentPath( const std::wstring &path )
{
    g_mapi64BitAdapterPath = path;
}

std::wstring GetSendMailAgentPath()
{
    return g_mapi64BitAdapterPath;
}


std::wstring Utf8ToUtf16( const std::string &utf8 )
{
    wstring result;

    int requiredSize = MultiByteToWideChar(CP_UTF8,0,utf8.c_str(),utf8.size(),0,0);
    if(requiredSize == 0)
    {
        return result;
    }
    wchar_t *dest = new wchar_t[requiredSize];
    int numWritten = MultiByteToWideChar(CP_UTF8,0,utf8.c_str(),utf8.size(),dest,requiredSize);
    if(numWritten == 0)
    {
        delete []dest;
        return result;
    }

    result.assign(dest,requiredSize);  
    delete []dest;

    return result;
}

std::string Utf16ToUtf8( const std::wstring &utf16 )
{
    string result;
    if(utf16.empty())
    {
        return result;
    }
    int requiredSize = WideCharToMultiByte(CP_UTF8,0,utf16.c_str(),utf16.size(),0,0,0,0);
    if(requiredSize == 0)
    {
        return result;
    }
    char *dest = new char[requiredSize];
    int numWritten = WideCharToMultiByte(CP_UTF8,0,utf16.c_str(),utf16.size(),dest,requiredSize,0,0);
    if(numWritten == 0)
    {
        delete []dest;
        return result;
    }

    result.assign(dest,requiredSize);  
    delete []dest;

    return result;
}

std::wstring Local8BitToUtf16( const std::string &local8Bit )
{
    wstring result;

    int requiredSize = MultiByteToWideChar(CP_ACP,0,local8Bit.c_str(),local8Bit.size(),0,0);
    if(requiredSize == 0)
    {
        return result;
    }
    wchar_t *dest = new wchar_t[requiredSize];
    int numWritten = MultiByteToWideChar(CP_ACP,0,local8Bit.c_str(),local8Bit.size(),dest,requiredSize);
    if(numWritten == 0)
    {
        delete []dest;
        return result;
    }

    result.assign(dest,requiredSize);  
    delete []dest;

    return result;
}

std::string Utf16ToLocal8Bit( const std::wstring &utf16 )
{
    string result;
    if(utf16.empty())
    {
        return result;
    }
    int requiredSize = WideCharToMultiByte(CP_ACP,0,utf16.c_str(),utf16.size(),0,0,0,0);
    if(requiredSize == 0)
    {
        return result;
    }
    char *dest = new char[requiredSize];
    int numWritten = WideCharToMultiByte(CP_ACP,0,utf16.c_str(),utf16.size(),dest,requiredSize,0,0);
    if(numWritten == 0)
    {
        delete []dest;
        return result;
    }

    result.assign(dest,requiredSize);  
    delete []dest;

    return result;
}

EmailResult MapiSendMail_Simple(
    const std::wstring &toRecipientList, const std::wstring &ccRecipientList,
    const std::wstring &bccRecipientList, const std::wstring &subject,
    const std::wstring &message,bool showUI,const std::wstring &attachmentPath,
    const std::wstring &attachmentName,HWND hWndParent,const std::wstring &mapiClient)
{
    
    
 
    std::wstring mapiClientUsed = 
        mapiClient.empty() ? TryGetSystemDefaultMapiClient() : mapiClient;
    if(mapiClientUsed.empty())
    {
        
        EmailResult error;
        error.setErrorCode(EmailResult::GeneralFailure);
        return error;
    }

    std::vector<std::wstring> toRecipients = SplitEmailAddress(toRecipientList);
    std::vector<std::wstring> ccRecipients = SplitEmailAddress(ccRecipientList);
    std::vector<std::wstring> bccRecipients = SplitEmailAddress(bccRecipientList);

    
    if(toRecipients.empty())
    {
        assert(showUI && "showUI must be true when toRecipients is empty.");
        showUI = true;
    }

    
    if(EmailAddressListContainsInvalidEntry(toRecipientList.c_str())
        || EmailAddressListContainsInvalidEntry(ccRecipientList.c_str())
        || EmailAddressListContainsInvalidEntry(bccRecipientList.c_str()))
    {
        EmailResult error;
        error.setErrorCode(EmailResult::InvalidRecipient);
        return error;
    }

    
    auto sender = 
        EmailSender::createMapiSender(mapiClientUsed,hWndParent,showUI,true);

    EmailSender::Mail mail;
    mail.setSubject(subject);
    mail.setMessage(message);
    mail.setToRecipientList(toRecipientList);
    mail.setCcRecipientList(ccRecipientList);
    mail.setBccRecipientList(bccRecipientList);
    if(!attachmentPath.empty())
    {
        EmailSender::Attachment attachment;
        attachment.setFullPath(attachmentPath);
        attachment.setDisplayName(attachmentName);
        mail.addAttachment(attachment);
    }

    sender->SetMail(mail);

    EmailResult error = sender->Send();

    return error;
}

EmailResult ShowAddressBook_Simple( 
    std::vector<std::wstring> &toRecipients, std::vector<std::wstring> &ccRecipients, std::vector<std::wstring> &bccRecipients,
    const std::wstring &mapiClientName,HWND hWndParent,int editFields, bool allowUseAgent )
{
    EmailResult error;

    if(allowUseAgent && IsMapiClientNeedAgent(mapiClientName))
    {
        
		if(IsMailAgentAvailable())
		{
			error = ShowAddressBook_UseAgent(toRecipients, ccRecipients, bccRecipients,
				mapiClientName, hWndParent, editFields);
		}
		else
		{
			error = ShowAddressBook_MapiV0(toRecipients, ccRecipients, bccRecipients,
				mapiClientName, hWndParent, editFields);
		}
    }
    else if(IsMapiV1Available(mapiClientName))
    {
        
        error = ShowAddressBook_MapiV1(toRecipients, ccRecipients, bccRecipients,
            mapiClientName, hWndParent, editFields);
    }
    else
    {
        
        error = ShowAddressBook_MapiV0(toRecipients, ccRecipients, bccRecipients,
            mapiClientName, hWndParent, editFields);
    }
	
    return error;
}

EmailResult ShowAddressBook_UseAgent( std::vector<std::wstring> &toRecipients,
	std::vector<std::wstring> &ccRecipients, std::vector<std::wstring> &bccRecipients,
	const std::wstring &mapiClientName,HWND hWndParent,int editFields )
{
    EmailResult result;
	






























































    return result;
}

bool IsMailAgentAvailable()
{
	





	return false;
}

std::wstring GetOutlookVersion()
{
	std::wstring result;

	int i = 0;
	while(g_outlookQualifiedComponents[i])
	{
		bool b64 = false;
		std::wstring outlookPath = GetOutlookPath(g_outlookQualifiedComponents[i], &b64);

		if (!outlookPath.empty())
		{
			wchar_t version[MAX_PATH] = L"";

			DWORD bufSize = MAX_PATH;
			UINT ret = MsiGetFileVersion(outlookPath.c_str(),
				version,
				&bufSize,
				0,
				0);
			if (ERROR_SUCCESS == ret)
			{
				result = version;
			}
		}

		i++;
	}

	return result;

}

int GetOutlookMajorVersion()
{
	std::wstring version = GetOutlookVersion();
	size_t pos = version.find(L'.');
	if(pos != std::wstring::npos)
	{
		std::wstring majorVersion = version.substr(0,pos);
		if(majorVersion.size() > 2)
		{
			return 0;
		}

		return _wtoi(majorVersion.c_str());
	}
	return 0;
}

bool IsMAPISendMailW_SupportedBySystem()
{
	HMODULE hMapi32 = LoadMAPIFromSystemDir();
	if(hMapi32)
	{
		FARPROC func = GetProcAddress(hMapi32,"MAPISendMailW");
		if(func)
		{
			FreeLibrary(hMapi32);
			return true;
		}
		FreeLibrary(hMapi32);
	}
	return false;
}

