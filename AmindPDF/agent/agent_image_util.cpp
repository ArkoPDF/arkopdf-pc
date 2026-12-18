#include "pch.h"
#include "agent_image_util.h"
#include "agent_text.h"

#include "providersdk/include/arkopdf/Text.h"

#include <gdiplus.h>
#pragma comment(lib, "gdiplus.lib")

#include <algorithm>
#include <cmath>
#include <mutex>
#include <vector>

namespace AgentImage
{

namespace
{
bool _IsJpeg(const CString& f)
{
    return f == L"jpeg";
}

bool _IsLosslessAlpha(const CString& f)
{
    return f == L"png" || f == L"tiff" || f == L"webp";
}

int _GetEncoderClsid(const CString& csFormat, CLSID* pClsid)
{
    const CString csMime = MimeForFormat(csFormat);
    if (csMime.IsEmpty())
        return -1;

    UINT nNum = 0, nSize = 0;
    if (Gdiplus::GetImageEncodersSize(&nNum, &nSize) != Gdiplus::Ok || nSize == 0)
        return -1;

    std::vector<BYTE> buf(nSize);
    Gdiplus::ImageCodecInfo* pInfo = (Gdiplus::ImageCodecInfo*)buf.data();
    if (Gdiplus::GetImageEncoders(nNum, nSize, pInfo) != Gdiplus::Ok)
        return -1;

    for (UINT i = 0; i < nNum; ++i)
    {
        if (csMime.CompareNoCase(pInfo[i].MimeType) == 0)
        {
            *pClsid = pInfo[i].Clsid;
            return (int)i;
        }
    }
    return -1;
}

bool _SaveBitmap(const CString& csPath, Gdiplus::Bitmap& bmp,
                 const CString& csFormat, int nQuality, CString& csErrorMsg)
{
    CLSID clsid;
    if (_GetEncoderClsid(csFormat, &clsid) < 0)
    {
        csErrorMsg = AGENT_TXT(L"当前系统不支持该图片格式的编码器。",
                               L"No image encoder is available for this format on this system.");
        return false;
    }

    Gdiplus::EncoderParameters params;
    ::memset(&params, 0, sizeof(params));

    if (_IsJpeg(csFormat))
    {
        LONG nQ = (LONG)(nQuality < 1 ? 90 : (nQuality > 100 ? 100 : nQuality));
        params.Count = 1;
        params.Parameter[0].Guid = Gdiplus::EncoderQuality;
        params.Parameter[0].Type = Gdiplus::EncoderParameterValueTypeLong;
        params.Parameter[0].NumberOfValues = 1;
        params.Parameter[0].Value = &nQ;
    }

    const Gdiplus::Status st = bmp.Save((LPCWSTR)csPath, &clsid,
                                        params.Count > 0 ? &params : NULL);
    if (st != Gdiplus::Ok)
    {
        csErrorMsg = AGENT_TXT(L"保存图片失败。", L"Failed to save the image.");
        return false;
    }
    return true;
}

bool _DrawOntoWhite(const CString& csPath, Gdiplus::Image& src,
                    const CString& csFormat, int nQuality, CString& csErrorMsg)
{
    const int w = (int)src.GetWidth();
    const int h = (int)src.GetHeight();
    if (w <= 0 || h <= 0)
    {
        csErrorMsg = AGENT_TXT(L"图片尺寸无效。", L"The image size is invalid.");
        return false;
    }

    Gdiplus::Bitmap bmp(w, h, PixelFormat24bppRGB);
    Gdiplus::Graphics g(&bmp);
    g.Clear(Gdiplus::Color(255, 255, 255));
    g.SetInterpolationMode(Gdiplus::InterpolationModeHighQualityBicubic);
    g.DrawImage(&src, 0, 0, w, h);
    return _SaveBitmap(csPath, bmp, csFormat, nQuality, csErrorMsg);
}
}

bool EnsureGdiplus()
{
    static std::once_flag s_once;
    static bool s_ok = false;
    std::call_once(s_once, []() {
        Gdiplus::GdiplusStartupInput input;
        ULONG_PTR token = 0;
        s_ok = (Gdiplus::GdiplusStartup(&token, &input, NULL) == Gdiplus::Ok);
    });
    return s_ok;
}

CString MimeForFormat(const CString& csFormat)
{
    if (csFormat == L"png")  return CString(L"image/png");
    if (csFormat == L"jpeg") return CString(L"image/jpeg");
    if (csFormat == L"tiff") return CString(L"image/tiff");
    if (csFormat == L"bmp")  return CString(L"image/bmp");
    if (csFormat == L"webp") return CString(L"image/webp");
    return CString();
}

bool IsEncoderAvailable(const CString& csFormat)
{
    if (!EnsureGdiplus())
        return false;
    CLSID clsid;
    return _GetEncoderClsid(csFormat, &clsid) >= 0;
}

bool GetImageSize(const CString& csPath, int& nWidth, int& nHeight,
                  CString& csErrorMsg)
{
    nWidth = 0;
    nHeight = 0;
    if (!EnsureGdiplus())
    {
        csErrorMsg = AGENT_TXT(L"无法初始化图片组件。", L"Could not initialize the image component.");
        return false;
    }

    Gdiplus::Image image((LPCWSTR)csPath);
    if (image.GetLastStatus() != Gdiplus::Ok)
    {
        csErrorMsg = AGENT_TXT(L"无法读取图片。", L"Could not read the image.");
        return false;
    }
    nWidth = (int)image.GetWidth();
    nHeight = (int)image.GetHeight();
    return nWidth > 0 && nHeight > 0;
}

bool SaveBgra(const CString& csPath, int nWidth, int nHeight, int nPitch,
              const unsigned char* pBgra, const CString& csFormat,
              int nQuality, bool bWhiteBg, CString& csErrorMsg)
{
    if (!EnsureGdiplus())
    {
        csErrorMsg = AGENT_TXT(L"无法初始化图片组件。", L"Could not initialize the image component.");
        return false;
    }
    if (nWidth <= 0 || nHeight <= 0 || pBgra == NULL || nPitch < nWidth * 4)
    {
        csErrorMsg = AGENT_TXT(L"位图参数无效。", L"Invalid bitmap parameters.");
        return false;
    }

    Gdiplus::Bitmap src(nWidth, nHeight, nPitch, PixelFormat32bppARGB,
                        const_cast<BYTE*>(pBgra));
    if (src.GetLastStatus() != Gdiplus::Ok)
    {
        csErrorMsg = AGENT_TXT(L"无法创建位图对象。", L"Could not create the bitmap object.");
        return false;
    }

    if (_IsJpeg(csFormat) || bWhiteBg)
        return _DrawOntoWhite(csPath, src, csFormat, nQuality, csErrorMsg);

    return _SaveBitmap(csPath, src, csFormat, nQuality, csErrorMsg);
}

bool ConvertImage(const CString& csSrc, const CString& csDst,
                  const CString& csFormat, int nQuality,
                  CString& csErrorMsg)
{
    if (!EnsureGdiplus())
    {
        csErrorMsg = AGENT_TXT(L"无法初始化图片组件。", L"Could not initialize the image component.");
        return false;
    }

    CLSID clsid;
    if (_GetEncoderClsid(csFormat, &clsid) < 0)
    {
        csErrorMsg = AGENT_TXT(L"当前系统不支持该图片格式的编码器。",
                               L"No image encoder is available for this format on this system.");
        return false;
    }

    Gdiplus::Image image((LPCWSTR)csSrc);
    if (image.GetLastStatus() != Gdiplus::Ok)
    {
        csErrorMsg = AGENT_TXT(L"无法读取输入图片。", L"Could not read the input image.");
        return false;
    }

    if (_IsJpeg(csFormat))
        return _DrawOntoWhite(csDst, image, csFormat, nQuality, csErrorMsg);

    const int w = (int)image.GetWidth();
    const int h = (int)image.GetHeight();
    if (w <= 0 || h <= 0)
    {
        csErrorMsg = AGENT_TXT(L"图片尺寸无效。", L"The image size is invalid.");
        return false;
    }

    Gdiplus::Bitmap bmp(w, h, PixelFormat32bppARGB);
    Gdiplus::Graphics g(&bmp);
    g.Clear(Gdiplus::Color(0, 255, 255, 255));
    g.SetInterpolationMode(Gdiplus::InterpolationModeHighQualityBicubic);
    g.DrawImage(&image, 0, 0, w, h);
    return _SaveBitmap(csDst, bmp, csFormat, nQuality, csErrorMsg);
}

bool RenderPdfPage(IPDF_Document* pDoc, int nPageIndex, int nDpi,
                   int nWidth, int nHeight, const CString& csBackground,
                   int nQuality, int nMaxPixels,
                   const CString& csOutPath, const CString& csFormat,
                   int& nOutW, int& nOutH, bool& bDownscaled,
                   CString& csErrorMsg)
{
    nOutW = 0;
    nOutH = 0;
    bDownscaled = false;

    if (!EnsureGdiplus())
    {
        csErrorMsg = AGENT_TXT(L"无法初始化图片组件。", L"Could not initialize the image component.");
        return false;
    }

    CLSID clsid;
    if (_GetEncoderClsid(csFormat, &clsid) < 0)
    {
        csErrorMsg = AGENT_TXT(L"当前系统不支持该图片格式的编码器。",
                               L"No image encoder is available for this format on this system.");
        return false;
    }

    IPDF_Page* pPage = pDoc->GetPage(nPageIndex);
    if (pPage == NULL)
    {
        csErrorMsg = AGENT_TXT(L"无法取得页面。", L"Could not get the page.");
        return false;
    }
    if (!pPage->IsParsed())
        pPage->ParseContent();

    float fPageW = pPage->GetWidth();
    float fPageH = pPage->GetHeight();
    const int nRot = pPage->GetRotate() & 3;
    if (nRot == 1 || nRot == 3)
        std::swap(fPageW, fPageH);

    if (fPageW <= 0.f || fPageH <= 0.f)
    {
        pPage->Release();
        csErrorMsg = AGENT_TXT(L"页面尺寸无效。", L"The page size is invalid.");
        return false;
    }

    const int nDpiUse = (nDpi <= 0) ? 150 : nDpi;
    int w = 0, h = 0;
    if (nWidth > 0 || nHeight > 0)
    {
        if (nWidth > 0 && nHeight > 0)
        {
            w = nWidth;
            h = nHeight;
        }
        else if (nWidth > 0)
        {
            w = nWidth;
            h = (int)std::lround((double)nWidth * fPageH / fPageW);
        }
        else
        {
            h = nHeight;
            w = (int)std::lround((double)nHeight * fPageW / fPageH);
        }
    }
    else
    {
        w = (int)std::lround((double)fPageW * nDpiUse / 72.0);
        h = (int)std::lround((double)fPageH * nDpiUse / 72.0);
    }

    if (w < 1) w = 1;
    if (h < 1) h = 1;

    const long long nMaxPx = (nMaxPixels > 0) ? (long long)nMaxPixels : 40000000LL;
    const long long nPx = (long long)w * h;
    if (nPx > nMaxPx)
    {
        const double fScale = std::sqrt((double)nMaxPx / (double)nPx);
        w = (std::max)(1, (int)std::lround((double)w * fScale));
        h = (std::max)(1, (int)std::lround((double)h * fScale));
        bDownscaled = true;
    }

    IPDF_DIBitmap* pBmp = PDSDK_NewDIBitmap(DIB_ARGB, w, h);
    if (pBmp == NULL)
    {
        pPage->Release();
        csErrorMsg = AGENT_TXT(L"内存不足，无法分配页面位图。",
                               L"Out of memory while allocating the page bitmap.");
        return false;
    }

    const bool bTransparent = csBackground.CompareNoCase(L"transparent") == 0;
    const unsigned int nBack = bTransparent ? 0x00000000u : 0xFFFFFFFFu;
    pBmp->Clear(nBack);

    IPDF_Matrix* pMat = PDSDK_NewMatrix();
    IPDF_RenderContext* pRender = PDSDK_NewRenderContext();
    if (pMat == NULL || pRender == NULL)
    {
        if (pMat != NULL) pMat->Release();
        if (pRender != NULL) pRender->Release();
        pBmp->Release();
        pPage->Release();
        csErrorMsg = AGENT_TXT(L"无法创建渲染组件。", L"Could not create the render components.");
        return false;
    }

    pPage->GetDisplayMatrix(pMat, 0, 0, w, h, 0);

    RENDER_OPTION opt;
    ::memset(&opt, 0, sizeof(opt));
    opt.m_BackColor = nBack;
    opt.m_ForeColor = 0xFF000000u;
    opt.m_ColorMode = PDSDK_RENDER_COLOR_NORMAL;
    opt.m_Flags = PDSDK_RENDER_CLEARTYPE;

    pRender->Create(pPage, pMat);
    pRender->Render(pBmp, pMat, &opt);

    const int nPitch = (int)pBmp->GetPitch();
    const unsigned char* pPixels = pBmp->GetPixels();

    bool bOk = false;
    if (pPixels != NULL)
    {
        bOk = SaveBgra(csOutPath, w, h, nPitch, pPixels, csFormat, nQuality,
                       _IsJpeg(csFormat) || !bTransparent || !_IsLosslessAlpha(csFormat),
                       csErrorMsg);
    }
    else
    {
        csErrorMsg = AGENT_TXT(L"页面渲染结果为空。", L"The rendered page is empty.");
    }

    pRender->Release();
    pMat->Release();
    pBmp->Release();
    pPage->Release();

    if (bOk)
    {
        nOutW = w;
        nOutH = h;
    }
    return bOk;
}

} 
