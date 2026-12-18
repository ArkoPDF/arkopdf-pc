#pragma once

#include <string>
#include <vector>

#include "agent_tool.h"

class IPDF_Document;







namespace AgentExportUtil
{
    
    CString JsStr(const Json::Value& js, LPCSTR pszKey, LPCWSTR pszDef = L"");
    bool    JsBool(const Json::Value& js, LPCSTR pszKey, bool bDef);
    int     JsInt(const Json::Value& js, LPCSTR pszKey, int nDef);
    double  JsDouble(const Json::Value& js, LPCSTR pszKey, double dDef);
    CString JsonText(const Json::Value& v);

    
    std::string U8(const CString& cs);
    CString     Wide(const std::string& utf8);
    std::string XmlEscape(const std::string& utf8, bool bAttr);
    std::string MdEscape(const std::string& utf8);
    std::string RtfEscape(const CString& cs);
    std::string Base64Encode(const std::vector<unsigned char>& data);
    CString     EncLabel(const CString& csEncoding);
    std::vector<unsigned char> EncodeText(const std::string& utf8,
                                          const CString& csEncoding, bool bDefaultBom);

    
    
    void SetUserPaths(const CString& csDesktop, const CString& csDocuments);
    void ClearUserPaths();
    CString UserDesktopPath();
    CString ExpandEnvPath(const CString& csPath);

    



    CString NormalizeUserOutput(const CString& csPath, bool& bIsDirectory,
                                CString& csWarning);

    
    bool VerifyFileWritten(const CString& csPath, CString& csErrorMsg);

    CString FileExt(const CString& csPath);
    CString StripExt(const CString& csPath);
    CString DirOf(const CString& csPath);
    CString UniqueOutputPath(const CString& csPath);
    bool    EnsureParent(const CString& csPath, CString& csErrorMsg);
    bool    IsExisting(const CString& csPath);
    long long FileSize(const CString& csPath);

    CString NormFormat(const CString& csFormat);
    bool    IsDataFormat(const CString& csFormat);
    bool    IsDocFormat(const CString& csFormat);
    bool    IsImageFormat(const CString& csFormat);
    CString FormatFromExt(const CString& csExt);
    CString ExtForFormat(const CString& csFormat);
    bool    ExtMatchesFormat(const CString& csExt, const CString& csFormat);

    
    bool NormalizeOutput(const CString& csOutputPath, const CString& csFormat,
                         bool bIsImage, CString& csBaseOut, AgentToolResult& out);

    
    bool WriteBytes(const CString& csPath, const std::vector<unsigned char>& bytes,
                    CString& csErrorMsg);
    bool WriteText(const CString& csPath, const std::string& utf8,
                   const CString& csEncoding, bool bDefaultBom, CString& csErrorMsg);
    bool ReadFileBytes(const CString& csPath, std::vector<unsigned char>& bytes,
                       CString& csErrorMsg);
    bool ReadFileUtf8(const CString& csPath, std::string& utf8, CString& csErrorMsg);

    
    
    bool ResolveDoc(const Json::Value& args, IPDF_Document*& pDoc, CString& csDocId,
                    bool& bTemp, AgentToolResult& out);
    void CloseTempDoc(const CString& csDocId, bool bTemp);

    bool ParsePages(const CString& csSpec, int nPageCount, std::vector<int>& arrOut,
                    CString& csErrorMsg);
    CString ExtractPageText(IPDF_Document* pDoc, int nPageIndex, bool& bHasText);

    
    bool IsSelfItem(const Json::Value& item, const CString& csBaseOutput);
}
