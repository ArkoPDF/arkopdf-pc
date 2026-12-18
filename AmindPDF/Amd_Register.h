#pragma once

typedef  void* AmdKey;
class CAmdEdt_RegisterMgr
{
public:

	CAmdEdt_RegisterMgr() { m_hKeyBase = HKEY_CURRENT_USER; m_hAppRegistryKey = NULL; }
	virtual ~CAmdEdt_RegisterMgr() { if (m_hAppRegistryKey)::RegCloseKey(m_hAppRegistryKey); }

public:
	BOOL WriteProfileInt(LPCWSTR lpszSection, LPCWSTR lpszEntry, int nValue);

	BOOL WriteProfileBinary(LPCWSTR lpszSection, LPCWSTR lpszEntry, LPBYTE pData, UINT nBytes);

	BOOL WriteProfileString(LPCWSTR lpszSection, LPCWSTR lpszEntry, LPCWSTR lpszValue);

	UINT	GetProfileInt(LPCWSTR lpszSection, LPCWSTR lpszEntry, int nDefault);

	BOOL GetProfileBinary(LPCWSTR lpszSection, LPCWSTR lpszEntry, BYTE** ppData, UINT* pBytes);

	CString GetProfileString(LPCWSTR lpszSection, LPCWSTR lpszEntry, LPCWSTR lpszDefault);

	int		GetEntryCounts(LPCWSTR lpszSection);

	CString GetEntryName(LPCWSTR lpszSection, int nIndex);

	void	RemoveSection(LPCWSTR lpszSection);

	void	RemoveEntry(LPCWSTR lpszSection, LPCWSTR lpszEntry);

	int		GetKeyCounts(LPCWSTR lpszSection);

	CString GetKeyName(LPCWSTR lpszSection, int nIndex);

	CString	GetProfilePath();

	AmdKey	CreateKey(LPCWSTR lpszSection);

	void	DestroyKey(AmdKey key);

	UINT	GetProfileInt(AmdKey key, LPCWSTR lpszEntry, int nDefault);

	BOOL GetProfileBinary(AmdKey key, LPCWSTR lpszEntry, BYTE** ppData, UINT* pBytes);

	CString GetProfileString(AmdKey key, LPCWSTR lpszEntry, LPCWSTR lpszDefault);

	virtual BOOL WriteProfileInt(AmdKey key, LPCWSTR lpszEntry, int nValue);

	virtual BOOL WriteProfileBinary(AmdKey key, LPCWSTR lpszEntry, LPBYTE pData, UINT nBytes);

	virtual BOOL WriteProfileString(AmdKey key, LPCWSTR lpszEntry, LPCWSTR lpszValue);

	virtual	CString GetEntryName(AmdKey key, int nIndex);
private:

	BOOL GetProfileBinary(HKEY hSecKey, LPCWSTR lpszEntry, BYTE** ppData, UINT* pBytes);

	UINT	GetProfileInt(HKEY hSecKey, LPCWSTR lpszEntry, int nDefault);

	CString GetProfileString(HKEY hSecKey, LPCWSTR lpszEntry, LPCWSTR lpszDefault);

	BOOL WriteProfileInt(HKEY key, LPCWSTR lpszEntry, int nValue);

	BOOL WriteProfileBinary(HKEY key, LPCWSTR lpszEntry, LPBYTE pData, UINT nBytes);

	BOOL WriteProfileString(HKEY key, LPCWSTR lpszEntry, LPCWSTR lpszValue);

	CString GetEntryName(HKEY key, int nIndex);

	LONG RecurseDeleteKey(HKEY hKey, LPCWSTR lpszKey);

	BOOL ExportRegToFile(LPCWSTR lpszFilePath);

	BOOL ImportFileToReg(LPCWSTR lpszFilePath);

protected:

	static CString m_strINIFileName;  
	static BOOL			  m_bUseIniProfile;

	HKEY     m_hKeyBase;        
	HKEY	 m_hAppRegistryKey;
	CString  m_pszRegistryKey;  
	CString  m_pszProfileName;  

public:

	static void SetINIFileName(CString strINIFileName) { m_bUseIniProfile = TRUE; m_strINIFileName = strINIFileName; }

	BOOL GetProfileInfo();

	HKEY GetAppRegistryKey();
	void SetAppRegistryKey(HKEY hKey) { m_hAppRegistryKey = hKey; }

	HKEY GetSectionKey(LPCWSTR lpszSection, BOOL bCreate = FALSE);

};

class CAmdEdt_RegUtil
{
	
public:
	CAmdEdt_RegUtil();
	virtual ~CAmdEdt_RegUtil();

	
public:

	
public:
	static BOOL				RegDeleteValue(HKEY hKey, CString szSubKey, CString szName);
	static BOOL				RegDeleteSubKey(HKEY hKey, wchar_t *szSubKey);
	static BOOL				RegDeleteKey(HKEY hKey, wchar_t * szSubKey);
	static BOOL				RegCheckValue(HKEY hKey, LPCWSTR lpSubKey, LPCWSTR lpValueName);
	static CString	RegGetString(HKEY hkey, CString csSubKey, CString csName);
	static BOOL				RegSetDword(HKEY hKey, LPCWSTR lpSubKey, LPCWSTR lpValueName, DWORD value);
	static DWORD			RegGetDword(HKEY hKey, LPCWSTR lpSubKey, LPCWSTR lpValueName);	
	static BOOL				RegSetString(HKEY hKey, LPCWSTR lpSubKey, LPCWSTR lpValueName, LPCWSTR str);
	static BOOL				RegSetValueEx(HKEY hKey, CString csSubKey, CString csValueName, DWORD dwType, BYTE* pData);
	static BOOL				RegCreateKeyEx(HKEY hKey, CString csSubKey);
	static BOOL				RegIsAdministrator();
};