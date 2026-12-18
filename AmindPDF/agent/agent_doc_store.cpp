#include "pch.h"
#include "agent_doc_store.h"
#include "agent_text.h"

namespace
{
const int kMaxOpenDocs = 5;

void _SetError(CString& csCode, CString& csMsg, LPCSTR pszCode, LPCTSTR pszMsg)
{
    csCode = CString(pszCode);
    csMsg  = pszMsg;
}
}

CAgentDocStore& CAgentDocStore::Instance()
{
    static CAgentDocStore s_store;
    return s_store;
}

CAgentDocStore::~CAgentDocStore()
{
    std::lock_guard<std::mutex> lock(m_mutex);
    for (auto it = m_docs.begin(); it != m_docs.end(); ++it)
    {
        if (it->second.pDoc != NULL)
        {
            it->second.pDoc->Close();
            PDSDK_ReleaseDocument(it->second.pDoc);
        }
    }
    m_docs.clear();
}

CString CAgentDocStore::Open(LPCTSTR pszPath, int& nPages, CString& csErrorCode, CString& csErrorMsg)
{
    nPages = 0;
    csErrorCode.Empty();
    csErrorMsg.Empty();

    if (pszPath == NULL || *pszPath == _T('\0'))
    {
        _SetError(csErrorCode, csErrorMsg, "invalid_args", AGENT_TXT(L"缺少 PDF 路径。", L"PDF path is required."));
        return CString();
    }

    CString csPath(pszPath);
    if (GetFileAttributes(csPath) == INVALID_FILE_ATTRIBUTES)
    {
        _SetError(csErrorCode, csErrorMsg, "file_not_found", AGENT_TXT(L"文件不存在。", L"File does not exist."));
        return CString();
    }

    std::lock_guard<std::mutex> lock(m_mutex);
    if ((int)m_docs.size() >= kMaxOpenDocs)
    {
        _SetError(csErrorCode, csErrorMsg, "too_many_documents",
                  AGENT_TXT(L"同时打开的文档过多，请先关闭不再使用的文档。", L"Too many open documents; close unused ones first."));
        return CString();
    }

    IPDF_Document* pDoc = PDSDK_NewDocument();
    if (pDoc == NULL)
    {
        _SetError(csErrorCode, csErrorMsg, "internal", AGENT_TXT(L"无法创建 PDF 文档对象。", L"Could not create a PDF document object."));
        return CString();
    }

    const int nOpen = pDoc->Open((LPCTSTR)csPath);
    if (nOpen != PDF_OPEN_ERROR_SUCCESS)
    {
        PDSDK_ReleaseDocument(pDoc);

        switch (nOpen)
        {
        case PDF_OPEN_ERROR_FILE:
            _SetError(csErrorCode, csErrorMsg, "file_not_found", AGENT_TXT(L"文件无法打开或已被占用。", L"File cannot be opened or is in use."));
            break;
        case PDF_OPEN_ERROR_FORMAT:
            _SetError(csErrorCode, csErrorMsg, "invalid_pdf", AGENT_TXT(L"不是有效的 PDF 文件。", L"Not a valid PDF file."));
            break;
        case PDF_OPEN_ERROR_PASSWORD:
            _SetError(csErrorCode, csErrorMsg, "needs_password", AGENT_TXT(L"PDF 已加密，需要密码。", L"PDF is encrypted and requires a password."));
            break;
        case PDF_OPEN_ERROR_HANDLER:
            _SetError(csErrorCode, csErrorMsg, "unsupported_security",
                      AGENT_TXT(L"PDF 使用了不支持的加密方式。", L"PDF uses an unsupported encryption method."));
            break;
        case PDF_OPEN_ERROR_CERT:
            _SetError(csErrorCode, csErrorMsg, "needs_certificate",
                      AGENT_TXT(L"PDF 需要数字证书才能打开。", L"PDF requires a digital certificate."));
            break;
        default:
            _SetError(csErrorCode, csErrorMsg, "open_failed", AGENT_TXT(L"打开 PDF 失败。", L"Failed to open PDF."));
            break;
        }
        return CString();
    }

    Entry entry;
    entry.csId   = CString();
    entry.csPath = csPath;
    entry.pDoc   = pDoc;

    CString csId;
    csId.Format(L"doc-%d", m_nNextId++);
    entry.csId = csId;

    nPages = pDoc->GetPageCount();
    m_docs[csId] = entry;
    return csId;
}

IPDF_Document* CAgentDocStore::Get(const CString& csDocId) const
{
    std::lock_guard<std::mutex> lock(m_mutex);
    auto it = m_docs.find(csDocId);
    if (it == m_docs.end())
        return NULL;
    return it->second.pDoc;
}

bool CAgentDocStore::GetPath(const CString& csDocId, CString& csPath) const
{
    std::lock_guard<std::mutex> lock(m_mutex);
    auto it = m_docs.find(csDocId);
    if (it == m_docs.end())
        return false;
    csPath = it->second.csPath;
    return true;
}

bool CAgentDocStore::Close(const CString& csDocId)
{
    Entry entry;
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        auto it = m_docs.find(csDocId);
        if (it == m_docs.end())
            return false;
        entry = it->second;
        m_docs.erase(it);
    }

    if (entry.pDoc != NULL)
    {
        entry.pDoc->Close();
        PDSDK_ReleaseDocument(entry.pDoc);
    }
    return true;
}

int CAgentDocStore::Count() const
{
    std::lock_guard<std::mutex> lock(m_mutex);
    return (int)m_docs.size();
}
