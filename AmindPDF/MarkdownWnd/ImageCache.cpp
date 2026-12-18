
#include "pch.h"
#include "ImageCache.h"
#include <wininet.h>
#include <shlwapi.h>

#pragma comment(lib, "wininet.lib")
#pragma comment(lib, "gdiplus.lib")
#pragma comment(lib, "shlwapi.lib")

namespace MarkdownWnd {

CImageCache::CImageCache()
{
    m_hEvent = ::CreateEvent(nullptr, FALSE, FALSE, nullptr);
    m_worker = std::thread(&CImageCache::WorkerProc, this);
}

CImageCache::~CImageCache()
{
    Clear();
    m_quit = true;
    if (m_hEvent) ::SetEvent(m_hEvent);
    if (m_worker.joinable()) m_worker.join();
    if (m_hEvent) { ::CloseHandle(m_hEvent); m_hEvent = nullptr; }
}

void CImageCache::Clear()
{
    std::lock_guard<std::mutex> lk(m_mu);
    m_map.clear();
    m_queue.clear();
}

Gdiplus::Bitmap* CImageCache::Get(const CString& url)
{
    std::lock_guard<std::mutex> lk(m_mu);
    auto it = m_map.find(url);
    if (it == m_map.end()) {
        Entry e; e.pending = true;
        m_map.emplace(url, std::move(e));
        m_queue.push_back(url);
        if (m_hEvent) ::SetEvent(m_hEvent);
        return nullptr;
    }
    return it->second.bmp.get();
}

bool CImageCache::DrawTo(const CString& url, Gdiplus::Graphics& g, int x, int y, int w, int h)
{
    std::lock_guard<std::mutex> lk(m_mu);
    auto it = m_map.find(url);
    if (it == m_map.end()) {
        
        Entry e; e.pending = true;
        m_map.emplace(url, std::move(e));
        m_queue.push_back(url);
        if (m_hEvent) ::SetEvent(m_hEvent);
        return false;
    }
    if (!it->second.bmp) return false;
    g.DrawImage(it->second.bmp.get(), x, y, w, h);
    return true;
}

void CImageCache::RefreshAll()
{
    std::lock_guard<std::mutex> lk(m_mu);
    for (auto& kv : m_map) {
        
        if (!kv.second.pending) {
            kv.second.pending = true;
            m_queue.push_back(kv.first);
        }
    }
    if (m_hEvent) ::SetEvent(m_hEvent);
}

void CImageCache::EnqueueLoad(const CString& url)
{
    std::lock_guard<std::mutex> lk(m_mu);
    auto it = m_map.find(url);
    if (it == m_map.end()) {
        Entry e; e.pending = true;
        m_map.emplace(url, std::move(e));
    } else {
        if (it->second.pending) return;
        it->second.pending = true;
    }
    m_queue.push_back(url);
    if (m_hEvent) ::SetEvent(m_hEvent);
}

Gdiplus::Bitmap* CImageCache::ScaleTo(Gdiplus::Bitmap* src, int w, int h)
{
    if (!src) return nullptr;
    Gdiplus::Bitmap* dst = new Gdiplus::Bitmap(w, h, PixelFormat32bppARGB);
    Gdiplus::Graphics g(dst);
    g.SetInterpolationMode(Gdiplus::InterpolationModeHighQualityBicubic);
    g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
    g.Clear(Gdiplus::Color(0, 0, 0, 0));
    g.DrawImage(src, 0, 0, w, h);
    return dst;
}


Gdiplus::Bitmap* CImageCache::LoadFromUrl(const CString& url, int cellW, int cellH)
{
    Gdiplus::Bitmap* raw = nullptr;

    bool isHttp = (url.Left(7).CompareNoCase(_T("http://")) == 0) ||
                  (url.Left(8).CompareNoCase(_T("https://")) == 0);

    if (!isHttp) {
        
        raw = new Gdiplus::Bitmap(url);
        if (!raw || raw->GetLastStatus() != Gdiplus::Ok) {
            delete raw;
            return nullptr;
        }
    } else {
        
        HINTERNET hSession = ::InternetOpen(_T("MarkdownWnd/1.0"),
                                            INTERNET_OPEN_TYPE_PRECONFIG, nullptr, nullptr, 0);
        if (!hSession) return nullptr;
        DWORD flags = INTERNET_FLAG_RELOAD | INTERNET_FLAG_NO_CACHE_WRITE |
                      INTERNET_FLAG_PRAGMA_NOCACHE;
        if (url.Left(8).CompareNoCase(_T("https://")) == 0) flags |= INTERNET_FLAG_SECURE;
        HINTERNET hUrl = ::InternetOpenUrl(hSession, url, nullptr, 0, flags, 0);
        if (!hUrl) {
            ::InternetCloseHandle(hSession);
            return nullptr;
        }
        std::vector<BYTE> buf;
        BYTE block[8192];
        DWORD got = 0;
        while (::InternetReadFile(hUrl, block, sizeof(block), &got) && got > 0) {
            size_t n = buf.size();
            buf.resize(n + got);
            memcpy(buf.data() + n, block, got);
        }
        ::InternetCloseHandle(hUrl);
        ::InternetCloseHandle(hSession);
        if (buf.empty()) return nullptr;

        HGLOBAL hMem = ::GlobalAlloc(GMEM_MOVEABLE, buf.size());
        if (!hMem) return nullptr;
        void* p = ::GlobalLock(hMem);
        memcpy(p, buf.data(), buf.size());
        ::GlobalUnlock(hMem);
        IStream* pStream = nullptr;
        if (FAILED(::CreateStreamOnHGlobal(hMem, TRUE, &pStream))) {
            ::GlobalFree(hMem);
            return nullptr;
        }
        raw = Gdiplus::Bitmap::FromStream(pStream);
        pStream->Release();
        if (!raw || raw->GetLastStatus() != Gdiplus::Ok) {
            delete raw; raw = nullptr;
        }
    }

    if (!raw) return nullptr;
    Gdiplus::Bitmap* scaled = ScaleTo(raw, cellW, cellH);
    delete raw;
    return scaled;
}

void CImageCache::WorkerProc()
{
    for (;;) {
        if (m_quit) break;

        CString url;
        {
            std::lock_guard<std::mutex> lk(m_mu);
            if (!m_queue.empty()) {
                url = m_queue.front();
                m_queue.erase(m_queue.begin());
            }
        }

        if (url.IsEmpty()) {
            ::WaitForSingleObject(m_hEvent, 1000);
            continue;
        }

        int w = m_cellW, h = m_cellH;
        Gdiplus::Bitmap* bmp = LoadFromUrl(url, w, h);

        {
            std::lock_guard<std::mutex> lk(m_mu);
            auto it = m_map.find(url);
            if (it != m_map.end()) {
                it->second.pending = false;
                if (bmp) it->second.bmp.reset(bmp);
                else if (!it->second.bmp) {
                    
                    Gdiplus::Bitmap* ph = new Gdiplus::Bitmap(w, h, PixelFormat32bppARGB);
                    Gdiplus::Graphics g(ph);
                    g.Clear(Gdiplus::Color(255, 230, 230, 230));
                    Gdiplus::Pen pen(Gdiplus::Color(255, 200, 60, 60), 2.0f);
                    g.DrawLine(&pen, 4, 4, w - 5, h - 5);
                    g.DrawLine(&pen, w - 5, 4, 4, h - 5);
                    it->second.bmp.reset(ph);
                }
            } else {
                delete bmp;
            }
        }

        if (m_hOwner) {
            ::PostMessage(m_hOwner, WM_USER_MD_IMAGE_READY, 0, 0);
        }
    }
}

} 
