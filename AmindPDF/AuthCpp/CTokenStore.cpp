#include "CTokenStore.h"

#include <wincrypt.h>
#include <shlobj.h>
#include <knownfolders.h>

#pragma comment(lib, "crypt32.lib")
#pragma comment(lib, "shell32.lib")
#pragma comment(lib, "ole32.lib")
#pragma comment(lib, "uuid.lib")     













namespace
{




const char kEntropy[] = "ArkoPDF.CLicenseManager.v1";
const TCHAR kFolderName[] = _T("ArkoPDF");
const TCHAR kFileName[]   = _T("session.dat");

CString MakeFilePath()
{
    CString strDir;
    PWSTR pszKnown = NULL;
    if (SUCCEEDED(::SHGetKnownFolderPath(FOLDERID_RoamingAppData, 0, NULL, &pszKnown)) &&
        pszKnown != NULL)
    {
        strDir = pszKnown;
        ::CoTaskMemFree(pszKnown);
    }
    else
    {
        
        
        TCHAR szBuf[MAX_PATH] = { 0 };
        const DWORD dwLen = ::GetEnvironmentVariable(_T("APPDATA"), szBuf, MAX_PATH);
        if (dwLen > 0 && dwLen < MAX_PATH)
        {
            strDir = szBuf;
        }
    }

    if (strDir.IsEmpty())
    {
        return CString();
    }
    if (strDir.Right(1) == _T("\\"))
    {
        strDir.Delete(strDir.GetLength() - 1);
    }
    return strDir + _T("\\") + kFolderName + _T("\\") + kFileName;
}

BOOL DpapiProtect(const BYTE* pPlain, DWORD cbPlain, CByteArray& out)
{
    DATA_BLOB in;
    in.pbData = (BYTE*)pPlain;
    in.cbData = cbPlain;

    DATA_BLOB entropy;
    entropy.pbData = (BYTE*)kEntropy;
    entropy.cbData = (DWORD)(sizeof(kEntropy) - 1);

    DATA_BLOB blob;
    ::ZeroMemory(&blob, sizeof(blob));

    
    
    
    if (!::CryptProtectData(&in, L"ArkoPDF session", &entropy, NULL, NULL,
                            CRYPTPROTECT_UI_FORBIDDEN, &blob))
    {
        return FALSE;
    }

    out.SetSize((INT_PTR)blob.cbData);
    if (blob.cbData > 0)
    {
        ::CopyMemory(out.GetData(), blob.pbData, blob.cbData);
    }
    ::LocalFree(blob.pbData);
    return TRUE;
}

BOOL DpapiUnprotect(const BYTE* pCipher, DWORD cbCipher, CByteArray& out)
{
    DATA_BLOB in;
    in.pbData = (BYTE*)pCipher;
    in.cbData = cbCipher;

    DATA_BLOB entropy;
    entropy.pbData = (BYTE*)kEntropy;
    entropy.cbData = (DWORD)(sizeof(kEntropy) - 1);

    DATA_BLOB blob;
    ::ZeroMemory(&blob, sizeof(blob));

    if (!::CryptUnprotectData(&in, NULL, &entropy, NULL, NULL,
                              CRYPTPROTECT_UI_FORBIDDEN, &blob))
    {
        return FALSE;
    }

    out.SetSize((INT_PTR)blob.cbData);
    if (blob.cbData > 0)
    {
        ::CopyMemory(out.GetData(), blob.pbData, blob.cbData);
    }
    ::LocalFree(blob.pbData);
    return TRUE;
}


void SplitPayload(const CStringA& utf8, CString& strToken, CString& strEmail,
                  CString& strUserId)
{
    strToken.Empty();
    strEmail.Empty();
    strUserId.Empty();

    
    CStringA aRest = utf8;
    CStringA aFields[3];
    for (int i = 0; i < 3; ++i)
    {
        const int nBreak = aRest.Find('\n');
        if (nBreak < 0)
        {
            aFields[i] = aRest;
            aRest.Empty();
            continue;
        }
        aFields[i] = aRest.Left(nBreak);
        aRest = aRest.Mid(nBreak + 1);
    }
    for (int i = 0; i < 3; ++i)
    {
        aFields[i].Trim();
    }

    strToken  = CString(aFields[0]);
    strEmail  = CString(aFields[1]);
    strUserId = CString(aFields[2]);
}

} 

CTokenStore::CTokenStore()
{
}

CString CTokenStore::FilePath()
{
    return MakeFilePath();
}

BOOL CTokenStore::EnsureDirectory(LPCTSTR pszFilePath)
{
    CString strPath(pszFilePath);
    const int nSlash = strPath.ReverseFind(_T('\\'));
    if (nSlash <= 0)
    {
        return FALSE;
    }
    const CString strDir = strPath.Left(nSlash);

    const DWORD dwAttr = ::GetFileAttributes(strDir);
    if (dwAttr != INVALID_FILE_ATTRIBUTES && (dwAttr & FILE_ATTRIBUTE_DIRECTORY))
    {
        return TRUE;
    }
    return ::CreateDirectory(strDir, NULL) != FALSE;
}

BOOL CTokenStore::Save(LPCTSTR pszToken, LPCTSTR pszEmail, LPCTSTR pszUserId)
{
    const CString strPath = MakeFilePath();
    if (strPath.IsEmpty())
    {
        return FALSE;
    }
    if (!EnsureDirectory(strPath))
    {
        return FALSE;
    }

    CStringA aPlain;
    aPlain += CStringA(pszToken);
    aPlain += "\n";
    if (pszEmail != NULL)
    {
        aPlain += CStringA(pszEmail);
    }
    aPlain += "\n";
    if (pszUserId != NULL)
    {
        aPlain += CStringA(pszUserId);
    }

    CByteArray cipher;
    if (!DpapiProtect((const BYTE*)(LPCSTR)aPlain, (DWORD)aPlain.GetLength(), cipher))
    {
        return FALSE;
    }

    BOOL bOk = FALSE;
    CFile file;
    CFileException ex;
    if (file.Open(strPath, CFile::modeCreate | CFile::modeWrite | CFile::typeBinary, &ex))
    {
        const UINT cbWrite = (UINT)(cipher.GetSize());
        if (cbWrite > 0)
        {
            file.Write(cipher.GetData(), cbWrite);
        }
        file.Close();
        bOk = TRUE;
    }

    
    
    ::SecureZeroMemory((void*)(LPCSTR)aPlain, aPlain.GetLength());

    return bOk;
}

BOOL CTokenStore::Load(CString& strToken, CString& strEmail)
{
    CString strIgnoredUserId;
    return Load(strToken, strEmail, strIgnoredUserId);
}

BOOL CTokenStore::Load(CString& strToken, CString& strEmail, CString& strUserId)
{
    strToken.Empty();
    strEmail.Empty();
    strUserId.Empty();

    const CString strPath = MakeFilePath();
    if (strPath.IsEmpty())
    {
        return FALSE;
    }
    if (::GetFileAttributes(strPath) == INVALID_FILE_ATTRIBUTES)
    {
        return TRUE;    
    }

    CByteArray cipher;
    CFile file;
    CFileException ex;
    if (!file.Open(strPath, CFile::modeRead | CFile::typeBinary, &ex))
    {
        return FALSE;
    }
    const ULONGLONG ullLen = file.GetLength();
    if (ullLen == 0 || ullLen > (ULONGLONG)(1024 * 64))
    {
        file.Close();
        return FALSE;
    }
    cipher.SetSize((INT_PTR)ullLen);
    file.Read(cipher.GetData(), (UINT)ullLen);
    file.Close();

    CByteArray plain;
    if (!DpapiUnprotect(cipher.GetData(), (DWORD)cipher.GetSize(), plain))
    {
        
        
        
        return TRUE;
    }

    CStringA aPlain;
    if (plain.GetSize() > 0)
    {
        aPlain.Append((LPCSTR)plain.GetData(), (int)plain.GetSize());
    }
    SplitPayload(aPlain, strToken, strEmail, strUserId);

    ::SecureZeroMemory((void*)plain.GetData(), plain.GetSize());
    return TRUE;
}

BOOL CTokenStore::Exists()
{
    const CString strPath = MakeFilePath();
    if (strPath.IsEmpty())
    {
        return FALSE;
    }
    return ::GetFileAttributes(strPath) != INVALID_FILE_ATTRIBUTES;
}

BOOL CTokenStore::Clear()
{
    return Wipe();
}

BOOL CTokenStore::Wipe()
{
    const CString strPath = MakeFilePath();
    if (strPath.IsEmpty())
    {
        return FALSE;
    }
    if (::GetFileAttributes(strPath) == INVALID_FILE_ATTRIBUTES)
    {
        return TRUE;
    }

    
    
    
    CFile file;
    CFileException ex;
    if (file.Open(strPath, CFile::modeWrite | CFile::typeBinary, &ex))
    {
        const ULONGLONG ullLen = file.GetLength();
        if (ullLen > 0 && ullLen <= (ULONGLONG)(1024 * 64))
        {
            const UINT cb = (UINT)ullLen;
            BYTE* pZeros = new BYTE[cb];
            ::ZeroMemory(pZeros, cb);
            file.SeekToBegin();
            file.Write(pZeros, cb);
            delete[] pZeros;
        }
        file.Close();
    }

    return ::DeleteFile(strPath) != FALSE;
}
