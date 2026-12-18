#pragma once

#include <map>
#include <mutex>











class CAgentDocStore
{
public:
    static CAgentDocStore& Instance();

    



    CString Open(LPCTSTR pszPath, int& nPages, CString& csErrorCode, CString& csErrorMsg);

    
    IPDF_Document* Get(const CString& csDocId) const;

    
    bool GetPath(const CString& csDocId, CString& csPath) const;

    
    bool Close(const CString& csDocId);

    
    int Count() const;

private:
    CAgentDocStore() {}
    ~CAgentDocStore();
    CAgentDocStore(const CAgentDocStore&) = delete;
    CAgentDocStore& operator=(const CAgentDocStore&) = delete;

    struct Entry
    {
        CString        csId;
        CString        csPath;
        IPDF_Document* pDoc = NULL;
    };

    mutable std::mutex           m_mutex;
    std::map<CString, Entry>     m_docs;
    int                          m_nNextId = 1;
};
