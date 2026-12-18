









#pragma once

#include <afx.h>
#include <gdiplus.h>
#include <map>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <atomic>
#include <vector>

#define WM_USER_MD_IMAGE_READY (WM_USER + 421)

namespace MarkdownWnd {

class CImageCache
{
public:
    CImageCache();
    ~CImageCache();

    
    void SetOwner(HWND hWnd) { m_hOwner = hWnd; }
    void SetCellSize(int w, int h) { m_cellW = w; m_cellH = h; }

    
    
    
    
    Gdiplus::Bitmap* Get(const CString& url);

    
    
    
    bool DrawTo(const CString& url, Gdiplus::Graphics& g, int x, int y, int w, int h);

    
    void RefreshAll();

    
    void Clear();

private:
    struct Entry {
        std::unique_ptr<Gdiplus::Bitmap> bmp;       
        bool                             pending = false;
    };

    void EnqueueLoad(const CString& url);
    void WorkerProc();
    static Gdiplus::Bitmap* LoadFromUrl(const CString& url, int cellW, int cellH);
    static Gdiplus::Bitmap* ScaleTo(Gdiplus::Bitmap* src, int w, int h);

    HWND                             m_hOwner = nullptr;
    int                              m_cellW = 80;
    int                              m_cellH = 80;

    std::mutex                       m_mu;
    std::map<CString, Entry>         m_map;
    std::vector<CString>             m_queue;

    std::thread                      m_worker;
    std::atomic<bool>                m_quit{false};
    HANDLE                           m_hEvent = nullptr;
};

} 
