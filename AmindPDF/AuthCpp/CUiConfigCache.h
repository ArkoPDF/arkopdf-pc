






















#pragma once

#include <afxwin.h>

class CUiConfigCache
{
public:
    
    static BOOL Save(const CStringA& aBody);

    
    
    
    static BOOL Load(CStringA& aBody);

    static BOOL Clear();

    
    
    static CString FilePath();

private:
    CUiConfigCache();
};
