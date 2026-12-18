#include "pch.h"
#include "agent_path.h"
#include "agent_text.h"

#include "providersdk/include/arkopdf/Text.h"

#include <vector>

namespace
{
bool _HasDotDot(const CString& csPath)
{
    int nStart = 0;
    while (nStart <= csPath.GetLength())
    {
        int nEnd = -1;
        for (int i = nStart; i < csPath.GetLength(); ++i)
        {
            if (csPath[i] == L'\\' || csPath[i] == L'/')
            {
                nEnd = i;
                break;
            }
        }
        const CString csPart = (nEnd < 0) ? csPath.Mid(nStart)
                                          : csPath.Mid(nStart, nEnd - nStart);
        if (csPart == L"..")
            return true;
        if (nEnd < 0)
            break;
        nStart = nEnd + 1;
    }
    return false;
}

bool _IsAbsolute(const CString& csPath)
{
    if (csPath.GetLength() >= 3 && csPath[1] == L':' &&
        (csPath[2] == L'\\' || csPath[2] == L'/'))
        return true;
    return csPath.Left(2) == L"\\\\";
}

CString _ExpandEnv(const CString& csPath)
{
    CString cs = csPath;
    cs.Trim();
    if (cs.IsEmpty())
        return cs;

    const DWORD nNeed = ExpandEnvironmentStringsW(cs, NULL, 0);
    if (nNeed == 0)
        return cs;

    std::vector<wchar_t> buf((size_t)nNeed + 1, 0);
    if (ExpandEnvironmentStringsW(cs, buf.data(), nNeed + 1) == 0)
        return cs;

    CString csOut(buf.data());
    csOut.Replace(L'/', L'\\');
    return csOut;
}

bool _IsPathKey(const CStringA& csKey)
{
    static const LPCSTR s_keys[] = {
        "path", "root", "outputPath", "imagePath", "sourcePath", "from", "to",
    };
    for (size_t i = 0; i < sizeof(s_keys) / sizeof(s_keys[0]); ++i)
    {
        if (csKey.CompareNoCase(s_keys[i]) == 0)
            return true;
    }
    return false;
}

bool _CheckValue(const Json::Value& value, const CString& csKey, CString& csError);

bool _CheckObject(const Json::Value& obj, CString& csError)
{
    if (!obj.isObject())
        return true;

    for (auto it = obj.begin(); it != obj.end(); ++it)
    {
        const CStringA csKey(it.key().asCString());
        const Json::Value& v = *it;

        if (_IsPathKey(csKey) && v.isString())
        {
            const CString csPath = _Utf8ToUnicode(CStringA(v.asCString()));
            const bool bOutput = (csKey.CompareNoCase("outputPath") == 0);
            const bool bAllowed = bOutput
                ? CAgentPathPolicy::Instance().IsOutputAllowed(csPath, csError)
                : CAgentPathPolicy::Instance().IsAllowed(csPath, csError);
            if (!bAllowed)
                return false;
        }
        else if (csKey.CompareNoCase("images") == 0 && v.isArray())
        {
            for (Json::ArrayIndex i = 0; i < v.size(); ++i)
            {
                if (v[i].isString())
                {
                    const CString csPath = _Utf8ToUnicode(CStringA(v[i].asCString()));
                    if (!CAgentPathPolicy::Instance().IsAllowed(csPath, csError))
                        return false;
                }
            }
        }
        else if (v.isObject() || v.isArray())
        {
            if (!_CheckValue(v, CString(), csError))
                return false;
        }
    }
    return true;
}

bool _CheckValue(const Json::Value& value, const CString& csKey, CString& csError)
{
    if (value.isObject())
        return _CheckObject(value, csError);
    if (value.isArray())
    {
        for (Json::ArrayIndex i = 0; i < value.size(); ++i)
        {
            if (!_CheckValue(value[i], csKey, csError))
                return false;
        }
    }
    return true;
}
}

CAgentPathPolicy& CAgentPathPolicy::Instance()
{
    static CAgentPathPolicy s_policy;
    return s_policy;
}

void CAgentPathPolicy::SetAllowedRoots(const std::vector<CString>& arrRoots)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    m_roots.clear();
    for (size_t i = 0; i < arrRoots.size(); ++i)
    {
        const CString csRoot = _Normalize(arrRoots[i]);
        if (!csRoot.IsEmpty())
            m_roots.push_back(csRoot);
    }
}

void CAgentPathPolicy::ClearAllowedRoots()
{
    std::lock_guard<std::mutex> lock(m_mutex);
    m_roots.clear();
}

void CAgentPathPolicy::SetOutputRoots(const std::vector<CString>& arrRoots)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    m_outputRoots.clear();
    for (size_t i = 0; i < arrRoots.size(); ++i)
    {
        const CString csRoot = _Normalize(arrRoots[i]);
        if (!csRoot.IsEmpty())
            m_outputRoots.push_back(csRoot);
    }
}

void CAgentPathPolicy::ClearOutputRoots()
{
    std::lock_guard<std::mutex> lock(m_mutex);
    m_outputRoots.clear();
}

bool CAgentPathPolicy::IsEnforced() const
{
    std::lock_guard<std::mutex> lock(m_mutex);
    return !m_roots.empty();
}

CString CAgentPathPolicy::_Normalize(const CString& csPath)
{
    if (csPath.IsEmpty())
        return CString();

    DWORD nLen = GetFullPathNameW(csPath, 0, NULL, NULL);
    if (nLen == 0)
        return CString();

    std::vector<wchar_t> buf((size_t)nLen + 1, 0);
    const DWORD nWritten = GetFullPathNameW(csPath, nLen + 1, buf.data(), NULL);
    if (nWritten == 0 || nWritten > nLen)
        return CString();

    CString csOut(buf.data());
    csOut.Replace(L'/', L'\\');

    while (csOut.GetLength() > 3 && csOut[csOut.GetLength() - 1] == L'\\')
        csOut = csOut.Left(csOut.GetLength() - 1);
    return csOut;
}

bool CAgentPathPolicy::_IsUnder(const CString& csPath, const CString& csRoot)
{
    if (csPath.CompareNoCase(csRoot) == 0)
        return true;

    CString csPrefix = csRoot;
    if (!csPrefix.IsEmpty() && csPrefix[csPrefix.GetLength() - 1] != L'\\')
        csPrefix += L'\\';

    return csPath.GetLength() > csPrefix.GetLength() &&
           csPath.Left(csPrefix.GetLength()).CompareNoCase(csPrefix) == 0;
}

bool CAgentPathPolicy::IsAllowed(const CString& csPath, CString& csError) const
{
    csError.Empty();

    if (csPath.IsEmpty())
    {
        csError = AGENT_TXT(L"路径为空。", L"Path is empty.");
        return false;
    }

    
    CString csCheck = _ExpandEnv(csPath);
    if (csCheck.GetLength() == 2 && csCheck[1] == L':')
        csCheck += L'\\';

    if (!_IsAbsolute(csCheck))
    {
        csError = AGENT_TXT(L"只接受绝对路径：", L"Absolute path required: ") + csPath;
        return false;
    }
    if (_HasDotDot(csCheck))
    {
        csError = AGENT_TXT(L"路径不能包含 ..：", L"Path must not contain ..: ") + csPath;
        return false;
    }

    std::lock_guard<std::mutex> lock(m_mutex);
    if (m_roots.empty())
        return true; 

    const CString csNorm = _Normalize(csCheck);
    if (csNorm.IsEmpty())
    {
        csError = AGENT_TXT(L"路径无法规范化：", L"Path cannot be normalized: ") + csPath;
        return false;
    }

    for (size_t i = 0; i < m_roots.size(); ++i)
    {
        if (_IsUnder(csNorm, m_roots[i]))
            return true;
    }

    csError = AGENT_TXT(L"路径不在本次任务允许的目录内：", L"Path is outside the allowed folders: ") + csPath;
    return false;
}

bool CAgentPathPolicy::IsOutputAllowed(const CString& csPath, CString& csError) const
{
    csError.Empty();

    if (csPath.IsEmpty())
    {
        csError = AGENT_TXT(L"路径为空。", L"Path is empty.");
        return false;
    }

    CString csCheck = _ExpandEnv(csPath);
    if (csCheck.GetLength() == 2 && csCheck[1] == L':')
        csCheck += L'\\';

    if (!_IsAbsolute(csCheck))
    {
        csError = AGENT_TXT(L"只接受绝对路径：", L"Absolute path required: ") + csPath;
        return false;
    }
    if (_HasDotDot(csCheck))
    {
        csError = AGENT_TXT(L"路径不能包含 ..：", L"Path must not contain ..: ") + csPath;
        return false;
    }

    std::lock_guard<std::mutex> lock(m_mutex);
    if (m_roots.empty() && m_outputRoots.empty())
        return true; 

    const CString csNorm = _Normalize(csCheck);
    if (csNorm.IsEmpty())
    {
        csError = AGENT_TXT(L"路径无法规范化：", L"Path cannot be normalized: ") + csPath;
        return false;
    }

    for (size_t i = 0; i < m_roots.size(); ++i)
    {
        if (_IsUnder(csNorm, m_roots[i]))
            return true;
    }
    for (size_t i = 0; i < m_outputRoots.size(); ++i)
    {
        if (_IsUnder(csNorm, m_outputRoots[i]))
            return true;
    }

    csError = AGENT_TXT(L"输出路径不在本次任务允许的目录内：",
                        L"Output path is outside the allowed folders: ") + csPath;
    return false;
}

bool CAgentPathPolicy::CheckToolArgs(const Json::Value& args, CString& csError) const
{
    csError.Empty();
    if (!args.isObject())
        return true;
    return _CheckObject(args, csError);
}
