#pragma once

#include <vector>

#include "ExternalModule/json/include/json/json.h"





namespace AgentPdfUtil
{
    
    bool SaveDocument(IPDF_Document* pDoc, const CString& csPath, bool bOverwrite,
                      CString& csErrorCode, CString& csErrorMsg);

    
    IPDF_Font* AddWinFont(IPDF_Document* pDoc, const CString& csFace,
                          bool bBold, bool bItalic);

    
    float MeasureText(IPDF_Font* pFont, const CString& csText, float fFontSize);

    
    std::vector<CString> WrapText(IPDF_Font* pFont, const CString& csText,
                                  float fFontSize, float fMaxWidth);

    
    bool ParsePageSize(const Json::Value& args, float& fWidth, float& fHeight,
                       CString& csErrorMsg);

    
    bool EnsureParentDirExists(const CString& csPath, CString& csErrorMsg);

    
    CString FileExt(const CString& csPath);
}
