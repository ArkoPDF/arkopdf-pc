#include "CUiConfigCache.h"
#include "CTokenStore.h"

namespace
{

const TCHAR kFileName[] = _T("ui-config.json");




const ULONGLONG kMaxBytes = 64 * 1024;

} 

CString CUiConfigCache::FilePath()
{
    
    
    
    
    
    
    CString strToken = CTokenStore::FilePath();
    if (strToken.IsEmpty())
    {
        return CString();
    }

    const int nSlash = strToken.ReverseFind(_T('\\'));
    if (nSlash < 0)
    {
        return CString();
    }
    return strToken.Left(nSlash + 1) + kFileName;
}

BOOL CUiConfigCache::Save(const CStringA& aBody)
{
    if (aBody.IsEmpty())
    {
        
        
        
        return FALSE;
    }

    const CString strPath = FilePath();
    if (strPath.IsEmpty())
    {
        return FALSE;
    }

    CFile file;
    CFileException ex;
    if (!file.Open(strPath,
                   CFile::modeCreate | CFile::modeWrite | CFile::shareExclusive,
                   &ex))
    {
        return FALSE;
    }

    BOOL bOk = TRUE;
    try
    {
        file.Write((LPCSTR)aBody, (UINT)aBody.GetLength());
    }
    catch (CFileException* pEx)
    {
        pEx->Delete();
        bOk = FALSE;
    }
    file.Close();
    return bOk;
}

BOOL CUiConfigCache::Load(CStringA& aBody)
{
    aBody.Empty();

    const CString strPath = FilePath();
    if (strPath.IsEmpty())
    {
        return FALSE;
    }

    CFile file;
    CFileException ex;
    if (!file.Open(strPath, CFile::modeRead | CFile::shareDenyWrite, &ex))
    {
        return FALSE;
    }

    const ULONGLONG ullLen = file.GetLength();
    if (ullLen == 0 || ullLen > kMaxBytes)
    {
        file.Close();
        return FALSE;
    }

    char* psz = aBody.GetBuffer((int)ullLen);
    UINT nRead = 0;
    BOOL bOk = TRUE;
    try
    {
        nRead = file.Read(psz, (UINT)ullLen);
    }
    catch (CFileException* pEx)
    {
        pEx->Delete();
        bOk = FALSE;
    }
    aBody.ReleaseBuffer(bOk ? (int)nRead : 0);
    file.Close();

    if (!bOk || nRead == 0)
    {
        aBody.Empty();
        return FALSE;
    }
    return TRUE;
}

BOOL CUiConfigCache::Clear()
{
    const CString strPath = FilePath();
    if (strPath.IsEmpty())
    {
        return FALSE;
    }
    return ::DeleteFile(strPath) != FALSE;
}
