#pragma once

#include <string>
#include <vector>

class IPDF_Document;







namespace AgentImage
{
    bool EnsureGdiplus();
    bool IsEncoderAvailable(const CString& csFormat);
    CString MimeForFormat(const CString& csFormat);

    bool GetImageSize(const CString& csPath, int& nWidth, int& nHeight,
                      CString& csErrorMsg);

    
    bool SaveBgra(const CString& csPath, int nWidth, int nHeight, int nPitch,
                  const unsigned char* pBgra, const CString& csFormat,
                  int nQuality, bool bWhiteBg, CString& csErrorMsg);

    
    bool ConvertImage(const CString& csSrc, const CString& csDst,
                      const CString& csFormat, int nQuality,
                      CString& csErrorMsg);

    
    bool RenderPdfPage(IPDF_Document* pDoc, int nPageIndex, int nDpi,
                       int nWidth, int nHeight, const CString& csBackground,
                       int nQuality, int nMaxPixels,
                       const CString& csOutPath, const CString& csFormat,
                       int& nOutW, int& nOutH, bool& bDownscaled,
                       CString& csErrorMsg);
}
