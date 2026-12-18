#include "pch.h"
#include "Amd_Register.h"
#include "Lm.h"

CString CAmdEdt_RegisterMgr::m_strINIFileName = L"";

BOOL	CAmdEdt_RegisterMgr::m_bUseIniProfile = FALSE;



BOOL CAmdEdt_RegisterMgr::WriteProfileInt(AmdKey key, LPCWSTR lpszEntry, int nValue)
{
	return WriteProfileInt((HKEY)key, lpszEntry, nValue);
}

BOOL CAmdEdt_RegisterMgr::WriteProfileBinary(AmdKey key, LPCWSTR lpszEntry, LPBYTE pData, UINT nBytes)
{
	return WriteProfileBinary((HKEY)key, lpszEntry, pData, nBytes);
}

BOOL CAmdEdt_RegisterMgr::WriteProfileString(AmdKey key, LPCWSTR lpszEntry, LPCWSTR lpszValue)
{
	return WriteProfileString((HKEY)key, lpszEntry, lpszValue);
}

BOOL CAmdEdt_RegisterMgr::WriteProfileInt(HKEY hSecKey, LPCWSTR lpszEntry, int nValue)
{
	if (hSecKey == NULL)
		return FALSE;
	LONG lResult = ::RegSetValueEx(hSecKey, lpszEntry, NULL, REG_DWORD,
		(LPBYTE)&nValue, sizeof(nValue));
	return lResult == ERROR_SUCCESS;
}
BOOL CAmdEdt_RegisterMgr::WriteProfileBinary(HKEY hSecKey, LPCWSTR lpszEntry, LPBYTE pData, UINT nBytes)
{
	if (hSecKey == NULL)
		return FALSE;
	LONG lResult = ::RegSetValueEx(hSecKey, lpszEntry, NULL, REG_BINARY,
		pData, nBytes);
	return lResult == ERROR_SUCCESS;
}

BOOL CAmdEdt_RegisterMgr::WriteProfileString(HKEY hSecKey, LPCWSTR lpszEntry, LPCWSTR lpszValue)
{

	LONG lResult;

	if (lpszValue == NULL)
	{
		if (hSecKey == NULL)
			return FALSE;
		
		lResult = ::RegDeleteValue(hSecKey, (LPTSTR)lpszEntry);
	}
	else
	{
		if (hSecKey == NULL)
			return FALSE;
		lResult = ::RegSetValueEx(hSecKey, lpszEntry, NULL, REG_SZ,
			(LPBYTE)lpszValue, (lstrlen(lpszValue) + 1)*sizeof(wchar_t));

	}
	return lResult == ERROR_SUCCESS;
}

BOOL CAmdEdt_RegisterMgr::WriteProfileInt(LPCWSTR lpszSection, LPCWSTR lpszEntry, int nValue)
{
	ASSERT(lpszSection != NULL);
	ASSERT(lpszEntry != NULL);

	if (!m_bUseIniProfile)
	{
		if (!GetProfileInfo())
			return FALSE;

		HKEY hSecKey = GetSectionKey(lpszSection, TRUE);
		BOOL bRet = WriteProfileInt(hSecKey, lpszEntry, nValue);
		::RegCloseKey(hSecKey);
		return bRet;
	}
	else
	{
		ASSERT(m_strINIFileName.IsEmpty() == FALSE);

		wchar_t szT[16];
		wsprintf(szT, L"%d", nValue);
		return ::WritePrivateProfileString(lpszSection, lpszEntry, szT,
			m_strINIFileName);
	}

}

BOOL CAmdEdt_RegisterMgr::WriteProfileBinary(LPCWSTR lpszSection, LPCWSTR lpszEntry, LPBYTE pData, UINT nBytes)
{
	ASSERT(lpszSection != NULL);
	if (!m_bUseIniProfile)
	{
		if (!GetProfileInfo())
			return FALSE;

		HKEY hSecKey = GetSectionKey(lpszSection, TRUE);
		BOOL bRet = WriteProfileBinary(hSecKey, lpszEntry, pData, nBytes);
		::RegCloseKey(hSecKey);
		return bRet;
	}
	else
	{

		
		LPWSTR lpsz = new wchar_t[nBytes * 2 + 1];
		UINT i;
		for (i = 0; i < nBytes; i++)
		{
			lpsz[i * 2] = (wchar_t)((pData[i] & 0x0F) + L'A'); 
			lpsz[i * 2 + 1] = (wchar_t)(((pData[i] >> 4) & 0x0F) + L'A'); 
		}
		lpsz[i * 2] = 0;

		ASSERT(m_strINIFileName.IsEmpty() == FALSE);

		BOOL bResult = WriteProfileString(lpszSection, lpszEntry, lpsz);
		delete[] lpsz;
		return bResult;
	}
}

BOOL CAmdEdt_RegisterMgr::WriteProfileString(LPCWSTR lpszSection, LPCWSTR lpszEntry, LPCWSTR lpszValue)
{
	ASSERT(lpszSection != NULL);
	if (!m_bUseIniProfile)
	{
		if (!GetProfileInfo())
			return FALSE;

		HKEY hSecKey = GetSectionKey(lpszSection, TRUE);
		BOOL bRet = WriteProfileString(hSecKey, lpszEntry, lpszValue);
		::RegCloseKey(hSecKey);
		return bRet;
	}
	else
	{

		ASSERT(m_strINIFileName.IsEmpty() == FALSE);
		ASSERT(m_strINIFileName.GetLength() < 4095); 
		return ::WritePrivateProfileString(lpszSection, lpszEntry, lpszValue,
			m_strINIFileName);
	}
}


UINT CAmdEdt_RegisterMgr::GetProfileInt(LPCWSTR lpszSection, LPCWSTR lpszEntry, int nDefault)
{
	ASSERT(lpszSection != NULL);
	ASSERT(lpszEntry != NULL);
	if (!m_bUseIniProfile) 
	{
		if (!GetProfileInfo())
			return nDefault;

		HKEY hSecKey = GetSectionKey(lpszSection);
		if (hSecKey == NULL)
			return nDefault;
		DWORD dwValue;
		DWORD dwType;
		DWORD dwCount = sizeof(DWORD);
		LONG lResult = ::RegQueryValueEx(hSecKey, lpszEntry, NULL, &dwType,
			(LPBYTE)&dwValue, &dwCount);
		::RegCloseKey(hSecKey);
		if (lResult == ERROR_SUCCESS)
		{
			ASSERT(dwType == REG_DWORD);
			ASSERT(dwCount == sizeof(dwValue));
			return (UINT)dwValue;
		}
		return nDefault;
	}
	else
	{

		ASSERT(m_strINIFileName.IsEmpty() == FALSE);
		return ::GetPrivateProfileInt(lpszSection, lpszEntry, nDefault,
			m_strINIFileName);
	}
}
AmdKey	CAmdEdt_RegisterMgr::CreateKey(LPCWSTR lpszSection)
{
	if (!m_bUseIniProfile)
	{
		HKEY hSecKey = GetSectionKey(lpszSection, TRUE);
		if (!hSecKey)
			return NULL;
		else
			return hSecKey;
	}
	else
	{
		return NULL;
	}
}

void	CAmdEdt_RegisterMgr::DestroyKey(AmdKey key)
{
	::RegCloseKey((HKEY)key);
}

UINT	CAmdEdt_RegisterMgr::GetProfileInt(AmdKey key, LPCWSTR lpszEntry, int nDefault)
{
	return	GetProfileInt((HKEY)key, lpszEntry, nDefault);
}

BOOL CAmdEdt_RegisterMgr::GetProfileBinary(AmdKey key, LPCWSTR lpszEntry, BYTE** ppData, UINT* pBytes)
{
	return  GetProfileBinary((HKEY)key, lpszEntry, ppData, pBytes);
}

CString CAmdEdt_RegisterMgr::GetProfileString(AmdKey key, LPCWSTR lpszEntry, LPCWSTR lpszDefault)
{
	return	GetProfileString((HKEY)key, lpszEntry, lpszDefault);
}

BOOL CAmdEdt_RegisterMgr::GetProfileBinary(LPCWSTR lpszSection, LPCWSTR lpszEntry, BYTE** ppData, UINT* pBytes)
{
	ASSERT(lpszSection != NULL);
	ASSERT(lpszEntry != NULL);
	ASSERT(ppData != NULL);
	ASSERT(pBytes != NULL);

	*ppData = NULL;
	*pBytes = 0;

	if (!m_bUseIniProfile)
	{
		if (!GetProfileInfo())
			return FALSE;

		HKEY hSecKey = GetSectionKey(lpszSection);
		BOOL bRet = GetProfileBinary(hSecKey, lpszEntry, ppData, pBytes);
		if (hSecKey != NULL)
			::RegCloseKey(hSecKey);

		return bRet;
	}
	else
	{

		ASSERT(m_strINIFileName.IsEmpty() == FALSE);

		CString str = GetProfileString(lpszSection, lpszEntry, NULL);
		if (str.IsEmpty())
			return FALSE;
		ASSERT(str.GetLength() % 2 == 0);
		int nLen = str.GetLength();
		*pBytes = nLen / 2;
		*ppData = new BYTE[*pBytes];
		int i;
		for (i = 0; i<nLen; i += 2)
		{
			(*ppData)[i / 2] = (BYTE)
				(((str[i + 1] - 'A') << 4) + (str[i] - 'A'));
		}
		return TRUE;
	}
}

CString CAmdEdt_RegisterMgr::GetProfileString(LPCWSTR lpszSection, LPCWSTR lpszEntry, LPCWSTR lpszDefault)
{

	ASSERT(lpszSection != NULL);
	ASSERT(lpszEntry != NULL);
	if (!m_bUseIniProfile)
	{
		if (!GetProfileInfo())
			return lpszDefault;

		HKEY hSecKey = GetSectionKey(lpszSection);
		CString csValue = GetProfileString(hSecKey, lpszEntry, lpszDefault);

		if (hSecKey != NULL)
			::RegCloseKey(hSecKey);

		return csValue;
	}
	else
	{

		wchar_t chNil = L'\0';

		ASSERT(m_strINIFileName.IsEmpty() == FALSE);

		if (lpszDefault == NULL) {
			lpszDefault = &chNil;    
		}


		CString  string;
		for (int maxSize = 1024; 1; maxSize *= 2)
		{
			LPWSTR pBytes = string.GetBuffer(maxSize);
			
			int size = GetPrivateProfileString(lpszSection, lpszEntry, lpszDefault, pBytes, maxSize, m_strINIFileName);

			if (size < maxSize - 2)
			{
				string.ReleaseBuffer();
				return string;

			}
			string.ReleaseBuffer();

		}
		return L"";
	}

}

BOOL CAmdEdt_RegisterMgr::GetProfileBinary(HKEY hSecKey, LPCWSTR lpszEntry, BYTE** ppData, UINT* pBytes)
{
	if (hSecKey == NULL)
		return FALSE;

	DWORD dwType, dwCount;
	LONG lResult = ::RegQueryValueEx(hSecKey, lpszEntry, NULL, &dwType,
		NULL, &dwCount);
	*pBytes = dwCount;
	if (lResult == ERROR_SUCCESS)
	{
		ASSERT(dwType == REG_BINARY);
		*ppData = new BYTE[*pBytes];
		lResult = ::RegQueryValueEx(hSecKey, lpszEntry, NULL, &dwType,
			*ppData, &dwCount);
	}
	if (lResult == ERROR_SUCCESS)
	{
		ASSERT(dwType == REG_BINARY);
		return TRUE;
	}
	else
	{
		delete[] * ppData;
		*ppData = NULL;
	}
	return FALSE;
}

UINT	CAmdEdt_RegisterMgr::GetProfileInt(HKEY hSecKey, LPCWSTR lpszEntry, int nDefault)
{
	if (hSecKey == NULL)
		return nDefault;

	DWORD dwValue;
	DWORD dwType;
	DWORD dwCount = sizeof(DWORD);
	LONG lResult = ::RegQueryValueEx(hSecKey, lpszEntry, NULL, &dwType,
		(LPBYTE)&dwValue, &dwCount);
	if (lResult == ERROR_SUCCESS)
	{
		ASSERT(dwType == REG_DWORD);
		ASSERT(dwCount == sizeof(dwValue));
		return (UINT)dwValue;
	}
	return nDefault;
}

CString CAmdEdt_RegisterMgr::GetProfileString(HKEY hSecKey, LPCWSTR lpszEntry, LPCWSTR lpszDefault)
{
	if (hSecKey == NULL)
		return lpszDefault;
	CString strValue;
	DWORD dwType, dwCount;
	LONG lResult = ::RegQueryValueEx(hSecKey, lpszEntry, NULL, &dwType,
		NULL, &dwCount);
	if (lResult == ERROR_SUCCESS)
	{
		ASSERT(dwType == REG_SZ);
		lResult = ::RegQueryValueEx(hSecKey, lpszEntry, NULL, &dwType,
			(LPBYTE)strValue.GetBuffer(dwCount / sizeof(wchar_t)), &dwCount);
		strValue.ReleaseBuffer();
	}
	if (lResult == ERROR_SUCCESS)
	{
		ASSERT(dwType == REG_SZ);
		
		return strValue;
	}
	return lpszDefault;
}

int CAmdEdt_RegisterMgr::GetEntryCounts(LPCWSTR lpszSection)
{

	


	if (!m_bUseIniProfile)
	{
		HKEY hSecKey = GetSectionKey(lpszSection);
		if (!hSecKey)
			return 0;
		wchar_t szValue[512];
		DWORD dwLen = 512;
		DWORD dwType;
		int index = 0;
		while (::RegEnumValue(hSecKey, index++, szValue, &dwLen,
			NULL, &dwType, NULL, NULL) == ERROR_SUCCESS)
		{
			dwLen = 512;
		}
		::RegCloseKey(hSecKey);
		return --index;
	}
	else
	{
		CString  string;
		for (int maxSize = 512; 1; maxSize *= 2)
		{
			LPWSTR pBytes = string.GetBuffer(maxSize);
			
			int size = GetPrivateProfileString(lpszSection, 0, L"", pBytes, maxSize, m_strINIFileName);

			if (size < maxSize - 2)
			{
				int nSize = 0;
				wchar_t * pEntry = pBytes;
				while (*pEntry != NULL)
				{		
					nSize++;
					pEntry += wcslen(pEntry) + 1;

				}
				string.ReleaseBuffer();
				return nSize;

			}
			string.ReleaseBuffer();

		}
	}
	return 0;
}
CString CAmdEdt_RegisterMgr::GetEntryName(AmdKey key, int nIndex)
{
	return GetEntryName((HKEY)key, nIndex);
}
CString CAmdEdt_RegisterMgr::GetEntryName(HKEY hSecKey, int nIndex)
{
	if (!hSecKey)
		return L"";
	wchar_t szValue[512];
	memset(szValue, 0, 512);
	DWORD dwLen = 512;
	DWORD dwType;
	int index = 0;
	while (::RegEnumValue(hSecKey, index++, szValue, &dwLen,
		NULL, &dwType, NULL, NULL) == ERROR_SUCCESS)
	{
		if (nIndex == index - 1)
		{
			break;
		}
		dwLen = 512;
	}
	return szValue;
}
CString CAmdEdt_RegisterMgr::GetEntryName(LPCWSTR lpszSection, int nIndex)
{
	if (!m_bUseIniProfile)
	{
		HKEY hSecKey = GetSectionKey(lpszSection);
		if (!hSecKey)
			return L"";
		CString szValue = GetEntryName(hSecKey, nIndex);
		::RegCloseKey(hSecKey);
		return szValue;
	}
	else
	{
		CString  string;
		for (int maxSize = 512; 1; maxSize *= 2)
		{
			LPWSTR pBytes = string.GetBuffer(maxSize);
			
			int size = GetPrivateProfileString(lpszSection, 0, L"", pBytes, maxSize, m_strINIFileName);

			if (size < maxSize - 2)
			{
				int nSize = 0;
				wchar_t * pEntry = pBytes;
				while (*pEntry != NULL)
				{
					if (nIndex == nSize)
					{
						break;
					}
					nSize++;
					pEntry += wcslen(pEntry) + 1;

				}
				string.ReleaseBuffer();
				return pEntry;

			}
			string.ReleaseBuffer();

		}
		return L"";
	}
}

int		CAmdEdt_RegisterMgr::GetKeyCounts(LPCWSTR lpszSection)
{
	if (!m_bUseIniProfile)
	{
		HKEY hSecKey = GetSectionKey(lpszSection);
		if (!hSecKey)
			return 0;
		wchar_t szValue[512];
		memset(szValue, 0, 512);


		
		wchar_t     achClass[MAX_PATH] = L"";  
		DWORD    cchClassName = MAX_PATH;  
		DWORD    cSubKeys;                 
		DWORD    cbMaxSubKey;              
		DWORD    cchMaxClass;              
		DWORD    cValues;              
		DWORD    cchMaxValue;          
		DWORD    cbMaxValueData;       
		DWORD    cbSecurityDescriptor; 
		FILETIME ftLastWriteTime;      

		
		RegQueryInfoKey(hSecKey,        
			achClass,                
			&cchClassName,           
			NULL,                    
			&cSubKeys,               
			&cbMaxSubKey,            
			&cchMaxClass,            
			&cValues,                
			&cchMaxValue,            
			&cbMaxValueData,         
			&cbSecurityDescriptor,   
			&ftLastWriteTime);       

		DWORD dwLen = 512;
		int index = 0;
		while (::RegEnumKeyEx(hSecKey, index, szValue, &dwLen,
			NULL, NULL, NULL, NULL) == ERROR_SUCCESS)
		{
			index++;
			dwLen = 512;
		}
		::RegCloseKey(hSecKey);
		return index;
	}
	else
	{
		return 0;
	}
}

CString CAmdEdt_RegisterMgr::GetKeyName(LPCWSTR lpszSection, int nIndex)
{
	if (!m_bUseIniProfile)
	{
		HKEY hSecKey = GetSectionKey(lpszSection);
		if (!hSecKey)
			return L"";
		wchar_t szValue[512];
		DWORD dwLen = 512;
		int index = 0;
		while (::RegEnumKeyEx(hSecKey, index++, szValue, &dwLen,
			NULL, NULL, NULL, NULL) == ERROR_SUCCESS)
		{
			if (nIndex == index - 1)
			{
				break;
			}
			dwLen = 512;
		}
		::RegCloseKey(hSecKey);
		return szValue;
	}
	else
	{
		return L"";
	}
}
LONG CAmdEdt_RegisterMgr::RecurseDeleteKey(HKEY hKey, LPCWSTR lpszKey)
{
	HKEY hSubKey;
	LONG lRes = ::RegOpenKeyEx(hKey, lpszKey, 0, KEY_READ | KEY_WRITE, &hSubKey);
	if (lRes != ERROR_SUCCESS)
		return lRes;

	FILETIME time;
	DWORD dwSize = 256;
	wchar_t szBuffer[256];

	while (::RegEnumKeyEx(hSubKey, 0, szBuffer, &dwSize, NULL, NULL, NULL,
		&time) == ERROR_SUCCESS)
	{
		lRes = RecurseDeleteKey(hSubKey, szBuffer);
		if (lRes != ERROR_SUCCESS)
		{
			::RegCloseKey(hSubKey);
			return lRes;
		}

		dwSize = 256;
	}

	lRes = ::RegDeleteKey(hKey, lpszKey);
	::RegCloseKey(hSubKey);
	return lRes;
}

void CAmdEdt_RegisterMgr::RemoveSection(LPCWSTR lpszSection)
{
	if (!m_bUseIniProfile)
	{
		HKEY hAPPKey = GetAppRegistryKey();
		if (!hAPPKey)
			return;
		RecurseDeleteKey(hAPPKey, lpszSection);

	}
	else
	{
		WritePrivateProfileString(lpszSection, 0, L"", m_strINIFileName);
	}
}

void CAmdEdt_RegisterMgr::RemoveEntry(LPCWSTR lpszSection, LPCWSTR lpszEntry)
{
	if (!m_bUseIniProfile)
	{
		HKEY hSecKey = GetSectionKey(lpszSection);
		if (!hSecKey)
			return;
		::RegDeleteValue(hSecKey, lpszEntry);
		::RegCloseKey(hSecKey);
	}
	else
	{
		WritePrivateProfileString(lpszSection, lpszEntry, 0, m_strINIFileName);
	}
}
HKEY CAmdEdt_RegisterMgr::GetAppRegistryKey()
{
	if (!m_hAppRegistryKey)
	{
		if (!GetProfileInfo())
			return NULL;

		HKEY hAppKey = NULL;
		HKEY hSoftKey = NULL;
		HKEY hCompanyKey = NULL;
		if (::RegOpenKeyEx(m_hKeyBase, L"Software", 0, KEY_WRITE | KEY_READ,
			&hSoftKey) == ERROR_SUCCESS)
		{
			DWORD dw;
			if (::RegCreateKeyEx(hSoftKey, m_pszRegistryKey, 0, REG_NONE,
				REG_OPTION_NON_VOLATILE, KEY_WRITE | KEY_READ, NULL,
				&hCompanyKey, &dw) == ERROR_SUCCESS)
			{
				::RegCreateKeyEx(hCompanyKey, m_pszProfileName, 0, REG_NONE,
					REG_OPTION_NON_VOLATILE, KEY_WRITE | KEY_READ, NULL,
					&hAppKey, &dw);
			}
		}
		if (hSoftKey != NULL)
			::RegCloseKey(hSoftKey);
		if (hCompanyKey != NULL)
			::RegCloseKey(hCompanyKey);

		m_hAppRegistryKey = hAppKey;
	}

	return m_hAppRegistryKey;
}

CString	CAmdEdt_RegisterMgr::GetProfilePath()
{
	CString csReturnPath = L"";
	if (!m_bUseIniProfile)
	{
		if (!GetProfileInfo())
			return L"";
		csReturnPath = L"HKEY_CURRENT_USER\\";
		csReturnPath += L"Software\\";
		csReturnPath += m_pszRegistryKey;
		csReturnPath += L"\\";
		csReturnPath += m_pszProfileName;
	}
	else
	{
		csReturnPath = m_strINIFileName;
	}
	return csReturnPath;
}

HKEY CAmdEdt_RegisterMgr::GetSectionKey(LPCWSTR lpszSection, BOOL bCreate)
{
	ASSERT(lpszSection != NULL);

	HKEY hAppKey = GetAppRegistryKey();
	if (hAppKey == NULL || lpszSection == NULL)
		return NULL;

	HKEY hParentKey = hAppKey;
	CString strRegistryKey = lpszSection;
	

	HKEY hValueKey;
	if (bCreate)
	{
		DWORD dw;
		if (::RegCreateKeyEx(hParentKey, strRegistryKey, 0, REG_NONE, REG_OPTION_NON_VOLATILE, KEY_ALL_ACCESS, NULL, &hValueKey, &dw))
			return NULL;
	}
	else
	{
		if (::RegOpenKeyEx(hParentKey, strRegistryKey, 0, KEY_ALL_ACCESS, &hValueKey) != ERROR_SUCCESS)
			return NULL;
	}
	if (hParentKey != m_hAppRegistryKey)
		::RegCloseKey(hParentKey);
	return hValueKey;
}
BOOL CAmdEdt_RegisterMgr::GetProfileInfo()
{
	if (m_pszRegistryKey == L"" ||
		m_pszProfileName == L"")
	{
		CWinApp* pWinApp = AfxGetApp();
		if (pWinApp != NULL)
		{
			m_pszRegistryKey = pWinApp->m_pszRegistryKey;
			m_pszProfileName = pWinApp->m_pszProfileName;
		}

		if (m_pszRegistryKey == L"" ||
			m_pszProfileName == L"")
		{
			return FALSE;
		}
	}

	return TRUE;
}
BOOL CAmdEdt_RegisterMgr::ExportRegToFile(LPCWSTR lpszFilePath)
{
	return TRUE;
}

BOOL CAmdEdt_RegisterMgr::ImportFileToReg(LPCWSTR lpszFilePath)
{
	return FALSE;
}




CAmdEdt_RegUtil::CAmdEdt_RegUtil()
{
}

CAmdEdt_RegUtil::~CAmdEdt_RegUtil()
{
}




extern "C" {
	typedef void(*ALLOCATEANDINITIALIZESID)(
		PSID_IDENTIFIER_AUTHORITY pIdentifierAuthority, 
		BYTE nSubAuthorityCount,                        
		DWORD dwSubAuthority0,                          
		DWORD dwSubAuthority1,                          
		DWORD dwSubAuthority2,                          
		DWORD dwSubAuthority3,                          
		DWORD dwSubAuthority4,                          
		DWORD dwSubAuthority5,                          
		DWORD dwSubAuthority6,                          
		DWORD dwSubAuthority7,                          
		PSID *pSid                                      
		);
	typedef void(*LOOKUPACCOUNTSIDW)(
		LPCTSTR lpSystemName,  
		PSID Sid,              
		LPTSTR Name,           
		LPDWORD cbName,        
		LPTSTR DomainName,     
		LPDWORD cbDomainName,  
		PSID_NAME_USE peUse    
		);
	typedef int(*NETLOCALGROUPGETMEMBERS)(
		LPCWSTR servername,
		LPCWSTR localgroupname,
		DWORD level,
		LPBYTE *bufptr,
		DWORD prefmaxlen,
		LPDWORD entriesread,
		LPDWORD totalentries,
		DWORD resumehandle
		);
	typedef void(*NETAPIBUFFERFREE)(
		LPVOID Buffer
		);
	typedef void(*NETUSERGETLOCALGROUPS)(
		LPCWSTR servername,
		LPCWSTR username,
		DWORD level,
		DWORD flags,
		LPBYTE *bufptr,
		DWORD prefmaxlen,
		LPDWORD entriesread,
		LPDWORD totalentries
		);
};


BOOL   CAmdEdt_RegUtil::RegIsAdministrator() {

	
	return FALSE;
}

BOOL CAmdEdt_RegUtil::RegDeleteValue(HKEY hKey, CString szSubKey, CString szName) {

	HKEY hAppValuKey;
	if (::RegOpenKeyEx(hKey, szSubKey, 0, KEY_SET_VALUE, &hAppValuKey) != ERROR_SUCCESS) {
		return FALSE;
	}
	LONG ret = ::RegDeleteValue(hAppValuKey, szName);
	RegCloseKey(hAppValuKey);

	if (ret != ERROR_SUCCESS) {
		return FALSE;
	}
	return TRUE;

}


BOOL CAmdEdt_RegUtil::RegDeleteKey(HKEY hKey, wchar_t * szSubKey) {





		return ::RegDeleteKey(hKey, szSubKey);

	return FALSE;
}




#define  VALUE_DATA_SIZE 1000
BOOL CAmdEdt_RegUtil::RegDeleteSubKey(HKEY hKey, wchar_t *szSubKey) {
	HKEY hResultKey;
	if (::RegOpenKeyEx(hKey, szSubKey, 0, KEY_ALL_ACCESS, &hResultKey) != ERROR_SUCCESS) {
		return FALSE;
	}
	wchar_t  szClass[MAX_PATH] = L"";   
	DWORD dwcClass = MAX_PATH;               
	DWORD dwReserved = NULL;             
	DWORD dwSubKeys;              
	DWORD dwcMaxSubKeyLen;        
	DWORD dwcMaxClassLen;         
	DWORD dwcValues;              
	DWORD dwcMaxValueNameLen;     
	DWORD dwcMaxValueLen;         
	DWORD dwcbSecurityDescripto = NULL; 
	FILETIME lpftLastWriteTime;    
	
	if (::RegQueryInfoKey(
		hResultKey,             
		szClass,                
		&dwcClass,              
		NULL,                   
		&dwSubKeys,             
		&dwcMaxSubKeyLen,       
		&dwcMaxClassLen,           
		&dwcValues,             
		&dwcMaxValueNameLen,    
		&dwcMaxValueLen,        
		NULL,                   
		&lpftLastWriteTime      
	) != ERROR_SUCCESS) {
	}
	
	for (DWORD idx = 0; idx < dwcValues; idx++) {
		wchar_t szName[256];
		memset(szName, 0, 256);
		DWORD dwNameSize = 256;
		DWORD dwType = 0;
		BYTE pByteData[VALUE_DATA_SIZE];
		DWORD dwDataSize = VALUE_DATA_SIZE;
		RegEnumValue(hResultKey, 0, szName, &dwNameSize, NULL, &dwType, pByteData, &dwDataSize);
		if (::RegDeleteValue(hResultKey, szName) != ERROR_SUCCESS) {
			return false;
		}
	}
	
	for (DWORD idx = 0; idx < dwSubKeys; idx++) {
		wchar_t lpSubKeyName[256];
		memset(lpSubKeyName, 0, 256);
		unsigned long dwLen = 256;           
		FILETIME pLastWriteTime;           
		if (::RegEnumKeyEx(hResultKey,       
			0,              
			lpSubKeyName,     
			&dwLen,           
			NULL,             
			NULL,             
			NULL,             
			&pLastWriteTime   
		) != ERROR_SUCCESS) {
			return FALSE;
		}
		wchar_t szDelName[MAX_PATH];
		memset(szDelName, 0, MAX_PATH);
		wcscpy(szDelName, szSubKey);
		if (szDelName[0] != 0 && lpSubKeyName[0] != 0) {
			wcscat(szDelName, L"\\");
			wcscat(szDelName, lpSubKeyName);
		}
		else {
			wcscpy(szDelName, lpSubKeyName);
		}
		RegDeleteSubKey(hKey, szDelName);
	}
	
	if (::RegDeleteKey(hKey, szSubKey) != ERROR_SUCCESS) {
		return FALSE;
	}
	RegCloseKey(hResultKey);
	return TRUE;
}




BOOL  CAmdEdt_RegUtil::RegCreateKeyEx(HKEY hKey, CString csSubKey) {
	HKEY  hCreateKey = NULL;
	DWORD dwDp = 0;
	if (::RegCreateKeyEx(hKey, csSubKey, 0, NULL, REG_OPTION_NON_VOLATILE, KEY_ALL_ACCESS,
		NULL, &hCreateKey, &dwDp) != ERROR_SUCCESS) return FALSE;

	RegCloseKey(hCreateKey);
	RegCloseKey(hKey);

	return TRUE;
}


BOOL  CAmdEdt_RegUtil::RegSetValueEx(HKEY hKey,
	CString csSubKey,
	CString csValueName,
	DWORD dwType,
	BYTE* pData) {
	CString csData = (wchar_t*)pData;
	DWORD cbData = csData.GetLength();
	HKEY hResultKey;
	if (::RegOpenKeyEx(hKey, csSubKey, 0, KEY_ALL_ACCESS, &hResultKey) != ERROR_SUCCESS) return FALSE;
	if (::RegSetValueEx(hResultKey, csValueName, 0, dwType, pData, cbData) != ERROR_SUCCESS) {
		RegCloseKey(hResultKey);
		return FALSE;
	}
	RegCloseKey(hResultKey);
	RegCloseKey(hKey);
	return TRUE;
}

CString  CAmdEdt_RegUtil::RegGetString(HKEY hkey, CString csSubKey, CString csName) {

	HKEY hAppValuKey;
	if (::RegOpenKeyEx(hkey, csSubKey, 0, KEY_QUERY_VALUE, &hAppValuKey) == ERROR_SUCCESS) {
		BYTE pBuf[MAX_PATH];
		DWORD dwType = 0;
		DWORD dwSize = MAX_PATH;
		if (::RegQueryValueEx(hAppValuKey, csName, NULL, &dwType, pBuf, &dwSize) == ERROR_SUCCESS)
		{
			::RegCloseKey(hAppValuKey);
			return (wchar_t*)pBuf;
		}
		::RegCloseKey(hAppValuKey);
	}
	return L"";
}

BOOL CAmdEdt_RegUtil::RegSetDword(HKEY hKey, LPCWSTR lpSubKey, LPCWSTR lpValueName, DWORD value)
{
	HKEY hSubKey;
	if (::RegCreateKeyEx(hKey, lpSubKey, 0, NULL, 0, KEY_SET_VALUE, NULL, &hSubKey, NULL) != ERROR_SUCCESS)
		return FALSE;
	::RegSetValueEx(hSubKey, lpValueName, 0, REG_DWORD, (LPBYTE)&value, sizeof(DWORD));
	::RegCloseKey(hSubKey);
	return TRUE;
}

DWORD CAmdEdt_RegUtil::RegGetDword(HKEY hKey, LPCWSTR lpSubKey, LPCWSTR lpValueName)
{
	HKEY hAppValuKey;
	if (::RegOpenKeyEx(hKey, lpSubKey, 0, KEY_QUERY_VALUE, &hAppValuKey) == ERROR_SUCCESS) {
		DWORD   dwDest;
		DWORD dwType = 0;
		DWORD dwSize = sizeof(DWORD);
		if (::RegQueryValueEx(hAppValuKey, lpValueName, NULL, &dwType, (BYTE*)&dwDest, &dwSize) == ERROR_SUCCESS) {
			return dwDest;
		}
	}
	return 0;
}
BOOL CAmdEdt_RegUtil::RegSetString(HKEY hKey, LPCWSTR lpSubKey, LPCWSTR lpValueName, LPCWSTR str)
{
	HKEY hSubKey;
	if (::RegCreateKeyEx(hKey, lpSubKey, 0, NULL, 0, KEY_SET_VALUE, NULL, &hSubKey, NULL) != ERROR_SUCCESS)
		return FALSE;
	::RegSetValueEx(hSubKey, lpValueName, 0, REG_SZ, (LPBYTE)str, (wcslen(str) + 1) * sizeof(wchar_t));
	::RegCloseKey(hSubKey);
	return TRUE;
}
BOOL CAmdEdt_RegUtil::RegCheckValue(HKEY hKey, LPCWSTR  lpSubKey, LPCWSTR lpValueName) {

	HKEY hValueKey;
	if (::RegOpenKeyEx(hKey, lpSubKey, 0, KEY_QUERY_VALUE, &hValueKey) != ERROR_SUCCESS) return FALSE;
	BYTE pBuf[128];
	DWORD dwType, dwSize = 128;
	if (::RegQueryValueEx(hValueKey, lpValueName, NULL, &dwType, pBuf, &dwSize) != ERROR_SUCCESS) return FALSE;
	RegCloseKey(hKey);
	RegCloseKey(hValueKey);
	return TRUE;
}
