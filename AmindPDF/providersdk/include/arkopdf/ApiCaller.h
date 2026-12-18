#pragma once

#include "Types.h"
#include "json/json.h"









class IAmdApiCaller
{
public:
    virtual ~IAmdApiCaller() {}
    virtual BOOL ApiCall(LPCTSTR pszVerb, LPCTSTR pszPath, const Json::Value* pBody,
                         Json::Value& root, CApiError* pErr) = 0;
    virtual BOOL IsConfigured() const = 0;
};
