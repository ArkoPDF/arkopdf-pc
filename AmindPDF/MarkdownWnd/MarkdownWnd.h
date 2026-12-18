

















#pragma once

#include <afxwin.h>
#include <gdiplus.h>
#include <vector>
#include <memory>
#include "MarkdownParser.h"
#include "ImageCache.h"

namespace MarkdownWnd {





struct Fragment {
    enum class Kind { Text, Image, Bullet, HRule, CodeBg };
    Kind        kind = Kind::Text;
    CRect       rect;          
    CString     text;          
    CString     url;           
    bool        isLink = false;
    bool        bold = false;
    bool        italic = false;
    bool        mono = false;  
    int         fontSize = 14;
    Gdiplus::Color color { 255, 32, 32, 32 };
    int         charStart = 0; 
    int         charEnd = 0;   
    int         lineIndex = 0; 
};

class CMarkdownWnd : public CWnd
{
    DECLARE_DYNAMIC(CMarkdownWnd)
public:
    CMarkdownWnd();
    virtual ~CMarkdownWnd();

    BOOL Create(DWORD dwStyle, const RECT& rect, CWnd* pParent, UINT nID);

    
    virtual BOOL PreTranslateMessage(MSG* pMsg) override;

    void SetMarkdown(const CString& text);
    void SetBaseDir(const CString& dir) { m_baseDir = dir; }
    void SetRefreshInterval(UINT ms);   

protected:
    DECLARE_MESSAGE_MAP()
    afx_msg int   OnCreate(LPCREATESTRUCT lpCreateStruct);
    afx_msg void  OnDestroy();
    afx_msg void  OnPaint();
    afx_msg BOOL  OnEraseBkgnd(CDC* pDC);
    afx_msg void  OnSize(UINT nType, int cx, int cy);
    afx_msg void  OnLButtonDown(UINT nFlags, CPoint point);
    afx_msg void  OnLButtonUp(UINT nFlags, CPoint point);
    afx_msg void  OnMouseMove(UINT nFlags, CPoint point);
    afx_msg BOOL  OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message);
    afx_msg void  OnTimer(UINT_PTR nIDEvent);
    afx_msg void  OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
    afx_msg BOOL  OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
    afx_msg void  OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
    afx_msg LRESULT OnImageReady(WPARAM, LPARAM);

private:
    void  Relayout();
    void  Render(Gdiplus::Graphics& g, const CRect& client);
    void  UpdateScrollBar();
    int   HitTest(CPoint pt, bool* onImage = nullptr, CString* imgUrl = nullptr) const;
    void  CopySelectionToClipboard();
    CString GetSelectedText() const;
    CPoint  ToContent(CPoint screenClient) const;
    void  Invalidate2() { if (GetSafeHwnd()) Invalidate(FALSE); }

    
    CString ResolveUrl(const CString& url) const;

    
    struct LayoutCtx {
        Gdiplus::Graphics* g;
        int                width;       
        int                x;           
        int                y;           
        int                lineIndex;   
        int                lineHeight;  
        std::vector<Fragment>* frags;
        int                charCounter; 
    };
    void   LayoutBlock(LayoutCtx& ctx, const Block& b);
    void   LayoutInlines(LayoutCtx& ctx, const std::vector<Inline>& runs,
                         int leftIndent, bool inQuote);
    void   EmitTextRun(LayoutCtx& ctx, const CString& text,
                       bool bold, bool italic, bool mono,
                       int fontSize, Gdiplus::Color color,
                       bool isLink, const CString& url, int leftIndent);
    void   EmitImage(LayoutCtx& ctx, const CString& url, int leftIndent);
    void   NewLine(LayoutCtx& ctx, int leftIndent);     
    void   SoftWrap(LayoutCtx& ctx, int leftIndent);    
    int    MeasureRun(Gdiplus::Graphics* g, const CString& text,
                      bool bold, bool italic, bool mono, int fontSize,
                      int* outAscent = nullptr, int* outHeight = nullptr) const;
    Gdiplus::Font* MakeFont(bool bold, bool italic, bool mono, int size) const;

    static int Clamp(int v, int lo, int hi) { return v < lo ? lo : (v > hi ? hi : v); }

private:
    ULONG_PTR                  m_gdiToken = 0;
    CString                    m_text;
    CString                    m_baseDir;
    std::vector<Block>         m_blocks;
    std::vector<Fragment>      m_frags;
    int                        m_contentHeight = 0;
    int                        m_scrollY = 0;

    
    
    
    bool                       m_selecting = false;
    int                        m_selA = -1;
    int                        m_selB = -1;
    int                        m_caret = -1;
    bool                       m_caretVisible = false;

    
    std::unique_ptr<CImageCache> m_imgs;
    UINT                       m_refreshMs = 0;
    static const UINT_PTR      kCaretTimer    = 1;
    static const UINT_PTR      kRefreshTimer  = 2;

    
    mutable std::vector<std::unique_ptr<Gdiplus::FontFamily>> m_families;
    Gdiplus::FontFamily* GetFamily(bool mono) const;
};

} 
