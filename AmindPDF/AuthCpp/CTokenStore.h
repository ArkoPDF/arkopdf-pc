













#pragma once

#include <afxwin.h>

class CTokenStore
{
public:
    
    
    static BOOL Save(LPCTSTR pszToken, LPCTSTR pszEmail, LPCTSTR pszUserId = NULL);
    static BOOL Load(CString& strToken, CString& strEmail);
    





    static BOOL Load(CString& strToken, CString& strEmail, CString& strUserId);
    static BOOL Exists();
    static BOOL Clear();

    
    static CString FilePath();

    
    
    static BOOL Wipe();

private:
    static BOOL EnsureDirectory(LPCTSTR pszPath);

    CTokenStore();
};
