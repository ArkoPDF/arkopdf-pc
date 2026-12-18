





#include "pch.h"
#include "MarkdownWnd.h"
#include <shlwapi.h>
#include <algorithm>

#pragma comment(lib, "gdiplus.lib")
#pragma comment(lib, "shlwapi.lib")

namespace MarkdownWnd {

IMPLEMENT_DYNAMIC(CMarkdownWnd, CWnd)

BEGIN_MESSAGE_MAP(CMarkdownWnd, CWnd)
    ON_WM_CREATE()
    ON_WM_DESTROY()
    ON_WM_PAINT()
    ON_WM_ERASEBKGND()
    ON_WM_SIZE()
    ON_WM_LBUTTONDOWN()
    ON_WM_LBUTTONUP()
    ON_WM_MOUSEMOVE()
    ON_WM_SETCURSOR()
    ON_WM_TIMER()
    ON_WM_VSCROLL()
    ON_WM_MOUSEWHEEL()
    ON_WM_KEYDOWN()
    ON_MESSAGE(WM_USER_MD_IMAGE_READY, &CMarkdownWnd::OnImageReady)
END_MESSAGE_MAP()



CMarkdownWnd::CMarkdownWnd()
{
    Gdiplus::GdiplusStartupInput in;
    Gdiplus::GdiplusStartup(&m_gdiToken, &in, nullptr);
}

CMarkdownWnd::~CMarkdownWnd()
{
    m_imgs.reset();
    m_families.clear();
    if (m_gdiToken) {
        Gdiplus::GdiplusShutdown(m_gdiToken);
        m_gdiToken = 0;
    }
}

BOOL CMarkdownWnd::Create(DWORD dwStyle, const RECT& rect, CWnd* pParent, UINT nID)
{
    static bool s_classRegistered = false;
    LPCTSTR cls = _T("MarkdownWnd_Class");
    if (!s_classRegistered) {
        WNDCLASS wc = { 0 };
        wc.style         = CS_DBLCLKS | CS_HREDRAW | CS_VREDRAW;
        wc.lpfnWndProc   = ::DefWindowProc;
        wc.hInstance     = AfxGetInstanceHandle();
        wc.hCursor       = ::LoadCursor(nullptr, IDC_ARROW);
        wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
        wc.lpszClassName = cls;
        ::RegisterClass(&wc);
        s_classRegistered = true;
    }
    return CWnd::Create(cls, _T(""), dwStyle | WS_VSCROLL, rect, pParent, nID);
}

int CMarkdownWnd::OnCreate(LPCREATESTRUCT lp)
{
    if (CWnd::OnCreate(lp) == -1) return -1;
    m_imgs = std::make_unique<CImageCache>();
    m_imgs->SetOwner(GetSafeHwnd());
    m_imgs->SetCellSize(80, 80);
    SetTimer(kCaretTimer, 500, nullptr);
    return 0;
}

void CMarkdownWnd::OnDestroy()
{
    KillTimer(kCaretTimer);
    if (m_refreshMs) KillTimer(kRefreshTimer);
    m_imgs.reset();
    CWnd::OnDestroy();
}



void CMarkdownWnd::SetMarkdown(const CString& text)
{
    m_text = text;
    m_blocks = CMarkdownParser::Parse(text);
    m_selA = m_selB = -1;
    m_caret = -1;
    m_scrollY = 0;
    Relayout();
    UpdateScrollBar();
    Invalidate2();
}

void CMarkdownWnd::SetRefreshInterval(UINT ms)
{
    if (m_refreshMs) KillTimer(kRefreshTimer);
    m_refreshMs = ms;
    if (ms && GetSafeHwnd()) SetTimer(kRefreshTimer, ms, nullptr);
}



Gdiplus::FontFamily* CMarkdownWnd::GetFamily(bool mono) const
{
    
    
    
    if (m_families.empty()) {
        m_families.resize(2);
        m_families[0].reset(new Gdiplus::FontFamily(L"Segoe UI"));
        m_families[1].reset(new Gdiplus::FontFamily(L"Consolas"));
    }
    return m_families[mono ? 1 : 0].get();
}

Gdiplus::Font* CMarkdownWnd::MakeFont(bool bold, bool italic, bool mono, int size) const
{
    int style = Gdiplus::FontStyleRegular;
    if (bold)   style |= Gdiplus::FontStyleBold;
    if (italic) style |= Gdiplus::FontStyleItalic;
    return new Gdiplus::Font(GetFamily(mono),
                             (Gdiplus::REAL)size, style, Gdiplus::UnitPixel);
}

int CMarkdownWnd::MeasureRun(Gdiplus::Graphics* g, const CString& text,
                             bool bold, bool italic, bool mono, int fontSize,
                             int* outAscent, int* outHeight) const
{
    if (text.IsEmpty()) {
        if (outAscent) *outAscent = fontSize;
        if (outHeight) *outHeight = fontSize + 4;
        return 0;
    }
    std::unique_ptr<Gdiplus::Font> f(MakeFont(bold, italic, mono, fontSize));
    Gdiplus::RectF layout(0, 0, 100000.0f, 1000.0f);
    Gdiplus::RectF bound;
    Gdiplus::StringFormat sf;
    sf.SetFormatFlags(Gdiplus::StringFormatFlagsNoWrap |
                      Gdiplus::StringFormatFlagsMeasureTrailingSpaces);
    g->MeasureString(text, text.GetLength(), f.get(), layout, &sf, &bound);
    if (outAscent) {
        Gdiplus::FontFamily* fam = GetFamily(mono);
        UINT16 a = fam->GetCellAscent(Gdiplus::FontStyleRegular);
        UINT16 e = fam->GetEmHeight(Gdiplus::FontStyleRegular);
        *outAscent = (int)((Gdiplus::REAL)fontSize * a / e + 0.5f);
    }
    if (outHeight) *outHeight = (int)(bound.Height + 0.5f);
    return (int)(bound.Width + 0.5f);
}



void CMarkdownWnd::Relayout()
{
    m_frags.clear();
    m_contentHeight = 0;

    CRect rc; GetClientRect(&rc);
    if (rc.Width() <= 16) return;

    
    HDC hdc = ::GetDC(GetSafeHwnd());
    Gdiplus::Graphics g(hdc);
    g.SetTextRenderingHint(Gdiplus::TextRenderingHintClearTypeGridFit);

    LayoutCtx ctx;
    ctx.g           = &g;
    ctx.width       = rc.Width() - 24;       
    ctx.x           = 12;
    ctx.y           = 12;
    ctx.lineIndex   = 0;
    ctx.lineHeight  = 0;
    ctx.frags       = &m_frags;
    ctx.charCounter = 0;

    for (const auto& b : m_blocks) {
        LayoutBlock(ctx, b);
    }
    if (ctx.lineHeight > 0) ctx.y += ctx.lineHeight;

    m_contentHeight = ctx.y + 12;
    ::ReleaseDC(GetSafeHwnd(), hdc);
}

void CMarkdownWnd::NewLine(LayoutCtx& ctx, int leftIndent)
{
    if (ctx.lineHeight == 0) ctx.lineHeight = 18;
    ctx.y += ctx.lineHeight + 2;
    ctx.x = 12 + leftIndent;
    ctx.lineHeight = 0;
    ctx.lineIndex++;
    
    ctx.charCounter += 1;
}

void CMarkdownWnd::SoftWrap(LayoutCtx& ctx, int leftIndent)
{
    
    
    
    if (ctx.lineHeight == 0) ctx.lineHeight = 18;
    ctx.y += ctx.lineHeight + 2;
    ctx.x = 12 + leftIndent;
    ctx.lineHeight = 0;
    ctx.lineIndex++;
}

void CMarkdownWnd::EmitTextRun(LayoutCtx& ctx, const CString& text,
                               bool bold, bool italic, bool mono,
                               int fontSize, Gdiplus::Color color,
                               bool isLink, const CString& url, int leftIndent)
{
    if (text.IsEmpty()) return;

    int rightEdge = 12 + ctx.width;
    int idx = 0;
    int n = text.GetLength();

    while (idx < n) {
        
        
        
        int avail = rightEdge - ctx.x;
        if (avail < 20 && ctx.x > 12 + leftIndent) {
            SoftWrap(ctx, leftIndent);
            continue;
        }

        
        int bestEnd = idx;
        int bestW   = 0;
        int p = idx;
        while (p < n) {
            
            int q = p;
            while (q < n && text[q] != _T(' ')) ++q;
            if (q < n) ++q; 
            CString chunk = text.Mid(idx, q - idx);
            int ascent, height;
            int w = MeasureRun(ctx.g, chunk, bold, italic, mono, fontSize, &ascent, &height);
            if (w <= avail) {
                bestEnd = q;
                bestW = w;
                p = q;
            } else {
                break;
            }
        }

        if (bestEnd == idx) {
            
            int lo = 1, hi = n - idx;
            int fit = 0, fitW = 0;
            while (lo <= hi) {
                int mid = (lo + hi) / 2;
                CString chunk = text.Mid(idx, mid);
                int w = MeasureRun(ctx.g, chunk, bold, italic, mono, fontSize);
                if (w <= avail) { fit = mid; fitW = w; lo = mid + 1; }
                else hi = mid - 1;
            }
            if (fit == 0) {
                
                if (ctx.x > 12 + leftIndent) { SoftWrap(ctx, leftIndent); continue; }
                fit = 1; 
                fitW = MeasureRun(ctx.g, text.Mid(idx, 1), bold, italic, mono, fontSize);
            }
            bestEnd = idx + fit;
            bestW = fitW;
        }

        CString seg = text.Mid(idx, bestEnd - idx);
        int ascent, height;
        MeasureRun(ctx.g, seg, bold, italic, mono, fontSize, &ascent, &height);
        if (height < fontSize + 4) height = fontSize + 4;

        Fragment f;
        f.kind      = Fragment::Kind::Text;
        f.rect      = CRect(ctx.x, ctx.y, ctx.x + bestW, ctx.y + height);
        f.text      = seg;
        f.url       = url;
        f.isLink    = isLink;
        f.bold      = bold;
        f.italic    = italic;
        f.mono      = mono;
        f.fontSize  = fontSize;
        f.color     = color;
        f.lineIndex = ctx.lineIndex;
        f.charStart = ctx.charCounter;
        f.charEnd   = ctx.charCounter + seg.GetLength();
        ctx.frags->push_back(f);

        ctx.charCounter += seg.GetLength();
        ctx.x          += bestW;
        if (height > ctx.lineHeight) ctx.lineHeight = height;
        idx = bestEnd;

        if (idx < n) {
            
            SoftWrap(ctx, leftIndent);
        }
    }
}

void CMarkdownWnd::EmitImage(LayoutCtx& ctx, const CString& url, int leftIndent)
{
    const int W = 80, H = 80;
    int rightEdge = 12 + ctx.width;
    if (ctx.x + W > rightEdge && ctx.x > 12 + leftIndent) {
        SoftWrap(ctx, leftIndent);
    }
    Fragment f;
    f.kind = Fragment::Kind::Image;
    f.rect = CRect(ctx.x, ctx.y, ctx.x + W, ctx.y + H);
    f.url  = url;
    f.lineIndex = ctx.lineIndex;
    f.charStart = ctx.charCounter;
    f.charEnd   = ctx.charCounter; 
    ctx.frags->push_back(f);

    
    if (m_imgs) m_imgs->Get(ResolveUrl(url));

    ctx.x += W + 6;
    if (H > ctx.lineHeight) ctx.lineHeight = H;
}

void CMarkdownWnd::LayoutInlines(LayoutCtx& ctx, const std::vector<Inline>& runs,
                                 int leftIndent, bool inQuote)
{
    Gdiplus::Color def(255, 32, 32, 32);
    Gdiplus::Color codeCol(255, 200, 30, 30);
    Gdiplus::Color linkCol(255, 0, 100, 200);
    Gdiplus::Color quoteCol(255, 96, 96, 96);

    Gdiplus::Color textCol = inQuote ? quoteCol : def;

    for (const auto& r : runs) {
        switch (r.kind) {
        case InlineKind::Text:
            EmitTextRun(ctx, r.text, false, false, false, 14, textCol, false, _T(""), leftIndent);
            break;
        case InlineKind::Bold:
            EmitTextRun(ctx, r.text, true, false, false, 14, textCol, false, _T(""), leftIndent);
            break;
        case InlineKind::Italic:
            EmitTextRun(ctx, r.text, false, true, false, 14, textCol, false, _T(""), leftIndent);
            break;
        case InlineKind::BoldItalic:
            EmitTextRun(ctx, r.text, true,  true, false, 14, textCol, false, _T(""), leftIndent);
            break;
        case InlineKind::Code:
            EmitTextRun(ctx, r.text, false, false, true, 14, codeCol, false, _T(""), leftIndent);
            break;
        case InlineKind::Link:
            EmitTextRun(ctx, r.text, false, false, false, 14, linkCol, true, r.url, leftIndent);
            break;
        case InlineKind::Image:
            EmitImage(ctx, r.url, leftIndent);
            break;
        case InlineKind::LineBreak:
            NewLine(ctx, leftIndent);
            break;
        }
    }
}

void CMarkdownWnd::LayoutBlock(LayoutCtx& ctx, const Block& b)
{
    
    if (!ctx.frags->empty()) {
        
        if (ctx.x > 12) NewLine(ctx, 0);
        ctx.y += 4;
    }

    switch (b.kind) {
    case BlockKind::Heading: {
        static const int sizes[7]   = { 0, 28, 24, 20, 17, 15, 14 };
        bool             bold[7]    = { false, true, true, true, true, true, true };
        int sz = sizes[Clamp(b.level, 1, 6)];
        Gdiplus::Color col(255, 16, 16, 16);
        for (const auto& r : b.inlines) {
            switch (r.kind) {
            case InlineKind::Code:
                EmitTextRun(ctx, r.text, bold[b.level], false, true, sz, col, false, _T(""), 0);
                break;
            case InlineKind::Link:
                EmitTextRun(ctx, r.text, bold[b.level], false, false, sz,
                            Gdiplus::Color(255, 0, 100, 200), true, r.url, 0);
                break;
            case InlineKind::Image:
                EmitImage(ctx, r.url, 0); break;
            case InlineKind::Italic:
                EmitTextRun(ctx, r.text, bold[b.level], true, false, sz, col, false, _T(""), 0);
                break;
            case InlineKind::Bold:
                EmitTextRun(ctx, r.text, true, false, false, sz, col, false, _T(""), 0);
                break;
            case InlineKind::BoldItalic:
                EmitTextRun(ctx, r.text, true, true, false, sz, col, false, _T(""), 0);
                break;
            case InlineKind::Text:
                EmitTextRun(ctx, r.text, bold[b.level], false, false, sz, col, false, _T(""), 0);
                break;
            case InlineKind::LineBreak:
                NewLine(ctx, 0); break;
            }
        }
        
        if (b.level <= 2) {
            if (ctx.x > 12) NewLine(ctx, 0);
            Fragment f;
            f.kind = Fragment::Kind::HRule;
            f.rect = CRect(12, ctx.y, 12 + ctx.width, ctx.y + 1);
            f.color = Gdiplus::Color(255, 220, 220, 220);
            ctx.frags->push_back(f);
            ctx.y += 6;
        }
        break;
    }
    case BlockKind::Paragraph: {
        LayoutInlines(ctx, b.inlines, 0, false);
        break;
    }
    case BlockKind::Quote: {
        
        int barX = 12;
        int yStart = ctx.y;
        ctx.x = 12 + 18;
        LayoutInlines(ctx, b.inlines, 18, true);
        if (ctx.lineHeight > 0) ctx.y += ctx.lineHeight + 2;
        ctx.lineHeight = 0;
        Fragment bar;
        bar.kind = Fragment::Kind::CodeBg;
        bar.rect = CRect(barX, yStart, barX + 4, ctx.y - 2);
        bar.color = Gdiplus::Color(255, 200, 200, 200);
        
        ctx.frags->insert(ctx.frags->begin(), bar);
        ctx.x = 12;
        break;
    }
    case BlockKind::ListItem: {
        
        Fragment bullet;
        bullet.kind = Fragment::Kind::Bullet;
        if (b.ordered) bullet.text.Format(_T("%d."), b.listIndex);
        else           bullet.text = _T("\x2022"); 
        bullet.fontSize = 14;
        bullet.color = Gdiplus::Color(255, 80, 80, 80);
        bullet.rect = CRect(ctx.x, ctx.y, ctx.x + 24, ctx.y + 18);
        bullet.lineIndex = ctx.lineIndex;
        bullet.charStart = ctx.charCounter;
        bullet.charEnd   = ctx.charCounter;
        ctx.frags->push_back(bullet);
        ctx.x = 12 + 24;
        LayoutInlines(ctx, b.inlines, 24, false);
        break;
    }
    case BlockKind::CodeBlock: {
        
        if (ctx.x > 12) NewLine(ctx, 0);
        int bgTop = ctx.y;
        int leftIndent = 0;
        ctx.x = 12 + 8;

        
        CString code = b.codeText;
        int start = 0;
        for (int i = 0; i <= code.GetLength(); ++i) {
            if (i == code.GetLength() || code[i] == _T('\n')) {
                CString ln = code.Mid(start, i - start);
                EmitTextRun(ctx, ln, false, false, true, 13,
                            Gdiplus::Color(255, 32, 32, 80),
                            false, _T(""), 8);
                if (i < code.GetLength()) NewLine(ctx, 8);
                start = i + 1;
            }
        }
        if (ctx.lineHeight > 0) { ctx.y += ctx.lineHeight + 2; ctx.lineHeight = 0; }
        int bgBot = ctx.y + 4;
        Fragment bg;
        bg.kind = Fragment::Kind::CodeBg;
        bg.rect = CRect(12, bgTop - 4, 12 + ctx.width, bgBot);
        bg.color = Gdiplus::Color(255, 245, 245, 248);
        ctx.frags->insert(ctx.frags->begin(), bg);
        ctx.x = 12;
        ctx.y = bgBot + 2;
        break;
    }
    case BlockKind::HorizontalRule: {
        if (ctx.x > 12) NewLine(ctx, 0);
        Fragment f;
        f.kind = Fragment::Kind::HRule;
        f.rect = CRect(12, ctx.y + 4, 12 + ctx.width, ctx.y + 5);
        f.color = Gdiplus::Color(255, 200, 200, 200);
        ctx.frags->push_back(f);
        ctx.y += 12;
        break;
    }
    }
}

CString CMarkdownWnd::ResolveUrl(const CString& url) const
{
    bool isAbs = (url.Left(7).CompareNoCase(_T("http://")) == 0) ||
                 (url.Left(8).CompareNoCase(_T("https://")) == 0) ||
                 (url.GetLength() >= 2 && url[1] == _T(':'));
    if (isAbs || m_baseDir.IsEmpty()) return url;
    CString out = m_baseDir;
    if (out[out.GetLength() - 1] != _T('\\') && out[out.GetLength() - 1] != _T('/'))
        out += _T("\\");
    out += url;
    return out;
}



void CMarkdownWnd::OnPaint()
{
    CPaintDC dc(this);
    CRect rc; GetClientRect(&rc);

    
    CDC mem;
    mem.CreateCompatibleDC(&dc);
    CBitmap bmp;
    bmp.CreateCompatibleBitmap(&dc, rc.Width(), rc.Height());
    CBitmap* old = mem.SelectObject(&bmp);

    {
        Gdiplus::Graphics g(mem.GetSafeHdc());
        g.SetTextRenderingHint(Gdiplus::TextRenderingHintClearTypeGridFit);
        g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
        g.Clear(Gdiplus::Color(255, 255, 255, 255));
        Render(g, rc);
    }

    dc.BitBlt(0, 0, rc.Width(), rc.Height(), &mem, 0, 0, SRCCOPY);
    mem.SelectObject(old);
}

BOOL CMarkdownWnd::OnEraseBkgnd(CDC*)
{
    
    return TRUE;
}

void CMarkdownWnd::Render(Gdiplus::Graphics& g, const CRect& client)
{
    int selLo = -1, selHi = -1;
    if (m_selA >= 0 && m_selB >= 0 && m_selA != m_selB) {
        selLo = min(m_selA, m_selB);
        selHi = max(m_selA, m_selB);
    }

    Gdiplus::SolidBrush selBrush(Gdiplus::Color(120, 0, 120, 215));
    Gdiplus::SolidBrush hRule(Gdiplus::Color(255, 220, 220, 220));

    
    
    for (const auto& f : m_frags) {
        if (f.kind != Fragment::Kind::CodeBg && f.kind != Fragment::Kind::HRule) continue;
        Gdiplus::RectF r((Gdiplus::REAL)f.rect.left,
                         (Gdiplus::REAL)(f.rect.top - m_scrollY),
                         (Gdiplus::REAL)f.rect.Width(),
                         (Gdiplus::REAL)f.rect.Height());
        Gdiplus::SolidBrush br(f.color);
        g.FillRectangle(&br, r);
    }

    
    
    if (selLo >= 0) {
        for (const auto& f : m_frags) {
            if (f.kind != Fragment::Kind::Text) continue;
            if (f.charEnd <= selLo || f.charStart >= selHi) continue;
            int a = max(selLo, f.charStart);
            int b = min(selHi, f.charEnd);
            if (a >= b) continue;
            
            int prefixW = 0, midW = 0;
            if (a > f.charStart)
                prefixW = MeasureRun(&g, f.text.Left(a - f.charStart), f.bold, f.italic, f.mono, f.fontSize);
            midW = MeasureRun(&g, f.text.Mid(a - f.charStart, b - a), f.bold, f.italic, f.mono, f.fontSize);
            Gdiplus::RectF rr((Gdiplus::REAL)(f.rect.left + prefixW),
                              (Gdiplus::REAL)(f.rect.top - m_scrollY),
                              (Gdiplus::REAL)midW,
                              (Gdiplus::REAL)f.rect.Height());
            g.FillRectangle(&selBrush, rr);
        }
    }

    
    for (const auto& f : m_frags) {
        if (f.rect.bottom - m_scrollY < 0) continue;
        if (f.rect.top - m_scrollY > client.Height()) continue;

        switch (f.kind) {
        case Fragment::Kind::Text:
        case Fragment::Kind::Bullet: {
            std::unique_ptr<Gdiplus::Font> fnt(MakeFont(f.bold, f.italic, f.mono, f.fontSize));
            Gdiplus::SolidBrush br(f.color);
            Gdiplus::PointF pt((Gdiplus::REAL)f.rect.left,
                               (Gdiplus::REAL)(f.rect.top - m_scrollY));
            Gdiplus::StringFormat sf;
            sf.SetFormatFlags(Gdiplus::StringFormatFlagsNoWrap |
                              Gdiplus::StringFormatFlagsMeasureTrailingSpaces);
            g.DrawString(f.text, f.text.GetLength(), fnt.get(), pt, &sf, &br);
            if (f.isLink) {
                
                int w = MeasureRun(&g, f.text, f.bold, f.italic, f.mono, f.fontSize);
                Gdiplus::Pen p(f.color, 1.0f);
                g.DrawLine(&p,
                           f.rect.left, f.rect.bottom - m_scrollY - 2,
                           f.rect.left + w, f.rect.bottom - m_scrollY - 2);
            }
            break;
        }
        case Fragment::Kind::Image: {
            CRect rc = f.rect; rc.OffsetRect(0, -m_scrollY);
            bool drawn = m_imgs && m_imgs->DrawTo(ResolveUrl(f.url), g,
                                                  rc.left, rc.top, rc.Width(), rc.Height());
            if (!drawn) {
                
                Gdiplus::SolidBrush bg(Gdiplus::Color(255, 240, 240, 240));
                Gdiplus::Pen border(Gdiplus::Color(255, 200, 200, 200), 1.0f);
                Gdiplus::RectF rr((Gdiplus::REAL)rc.left, (Gdiplus::REAL)rc.top,
                                  (Gdiplus::REAL)rc.Width(), (Gdiplus::REAL)rc.Height());
                g.FillRectangle(&bg, rr);
                g.DrawRectangle(&border, rr);
                std::unique_ptr<Gdiplus::Font> fnt(MakeFont(false, true, false, 11));
                Gdiplus::SolidBrush br(Gdiplus::Color(255, 120, 120, 120));
                Gdiplus::StringFormat sf;
                sf.SetAlignment(Gdiplus::StringAlignmentCenter);
                sf.SetLineAlignment(Gdiplus::StringAlignmentCenter);
                g.DrawString(L"loading...", -1, fnt.get(), rr, &sf, &br);
            }
            
            Gdiplus::Pen p(Gdiplus::Color(80, 0, 0, 0), 1.0f);
            g.DrawRectangle(&p, (Gdiplus::REAL)rc.left, (Gdiplus::REAL)rc.top,
                            (Gdiplus::REAL)(rc.Width() - 1), (Gdiplus::REAL)(rc.Height() - 1));
            break;
        }
        default: break;
        }
    }

    
    if (m_caretVisible && m_caret >= 0 && (m_selA == m_selB)) {
        for (const auto& f : m_frags) {
            if (f.kind != Fragment::Kind::Text) continue;
            if (m_caret < f.charStart || m_caret > f.charEnd) continue;
            int prefixW = MeasureRun(&g, f.text.Left(m_caret - f.charStart),
                                     f.bold, f.italic, f.mono, f.fontSize);
            Gdiplus::Pen p(Gdiplus::Color(255, 0, 0, 0), 1.0f);
            g.DrawLine(&p,
                       f.rect.left + prefixW, f.rect.top - m_scrollY + 1,
                       f.rect.left + prefixW, f.rect.bottom - m_scrollY - 1);
            break;
        }
    }
}



CPoint CMarkdownWnd::ToContent(CPoint p) const
{
    return CPoint(p.x, p.y + m_scrollY);
}

int CMarkdownWnd::HitTest(CPoint pt, bool* onImage, CString* imgUrl) const
{
    if (onImage) *onImage = false;
    if (imgUrl)  imgUrl->Empty();

    CPoint cpt = ToContent(pt);

    
    for (const auto& f : m_frags) {
        if (f.kind == Fragment::Kind::Image && f.rect.PtInRect(cpt)) {
            if (onImage) *onImage = true;
            if (imgUrl)  *imgUrl  = f.url;
            return f.charStart;
        }
    }

    
    
    
    int bestLine = -1;
    int bestDistY = INT_MAX;
    for (const auto& f : m_frags) {
        if (f.kind != Fragment::Kind::Text) continue;
        int dy;
        if (cpt.y < f.rect.top)        dy = f.rect.top - cpt.y;
        else if (cpt.y > f.rect.bottom) dy = cpt.y - f.rect.bottom;
        else dy = 0;
        if (dy < bestDistY) {
            bestDistY = dy;
            bestLine = f.lineIndex;
        }
    }
    if (bestLine < 0) return 0;

    
    const Fragment* bestFrag = nullptr;
    int bestX = INT_MAX;
    int bestPick = 0;
    for (const auto& f : m_frags) {
        if (f.kind != Fragment::Kind::Text) continue;
        if (f.lineIndex != bestLine) continue;
        if (cpt.x >= f.rect.left && cpt.x <= f.rect.right) {
            bestFrag = &f;
            break;
        }
        int d = (cpt.x < f.rect.left) ? (f.rect.left - cpt.x) : (cpt.x - f.rect.right);
        if (d < bestX) { bestX = d; bestFrag = &f; }
    }
    if (!bestFrag) return 0;

    
    HDC hdc = ::GetDC(GetSafeHwnd());
    Gdiplus::Graphics g(hdc);
    int n = bestFrag->text.GetLength();
    int prevW = 0;
    int chosen = n;
    for (int i = 1; i <= n; ++i) {
        int w = MeasureRun(&g, bestFrag->text.Left(i),
                           bestFrag->bold, bestFrag->italic, bestFrag->mono,
                           bestFrag->fontSize);
        int midX = bestFrag->rect.left + (prevW + w) / 2;
        if (cpt.x < midX) { chosen = i - 1; break; }
        prevW = w;
    }
    ::ReleaseDC(GetSafeHwnd(), hdc);
    bestPick = bestFrag->charStart + chosen;
    return bestPick;
}

void CMarkdownWnd::OnLButtonDown(UINT nFlags, CPoint point)
{
    SetFocus();
    SetCapture();
    bool onImg = false; CString url;
    int idx = HitTest(point, &onImg, &url);
    m_caret = idx;
    m_caretVisible = true;
    m_selA = idx;
    m_selB = idx;
    m_selecting = true;
    Invalidate2();
    CWnd::OnLButtonDown(nFlags, point);
}

void CMarkdownWnd::OnMouseMove(UINT nFlags, CPoint point)
{
    if (m_selecting) {
        int idx = HitTest(point);
        m_selB = idx;
        m_caret = idx;
        Invalidate2();
    }
    CWnd::OnMouseMove(nFlags, point);
}

void CMarkdownWnd::OnLButtonUp(UINT nFlags, CPoint point)
{
    if (GetCapture() == this) ReleaseCapture();
    bool wasSelecting = m_selecting;
    m_selecting = false;

    
    
    bool onImg = false; CString url;
    int idx = HitTest(point, &onImg, &url);
    bool isClick = wasSelecting && (m_selA == m_selB);
    if (onImg && isClick) {
        AfxMessageBox(url.IsEmpty() ? CString(_T("(no url)")) : url);
    }
    Invalidate2();
    CWnd::OnLButtonUp(nFlags, point);
}

BOOL CMarkdownWnd::OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message)
{
    CPoint pt; ::GetCursorPos(&pt); ScreenToClient(&pt);
    bool onImg = false; CString url;
    HitTest(pt, &onImg, &url);
    if (onImg) {
        ::SetCursor(::LoadCursor(nullptr, IDC_HAND));
    } else {
        ::SetCursor(::LoadCursor(nullptr, IDC_IBEAM));
    }
    return TRUE;
}

void CMarkdownWnd::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
    if (nChar == 'C' && (::GetKeyState(VK_CONTROL) & 0x8000)) {
        CopySelectionToClipboard();
        return;
    }
    CWnd::OnKeyDown(nChar, nRepCnt, nFlags);
}






BOOL CMarkdownWnd::PreTranslateMessage(MSG* pMsg)
{
    if (pMsg->message == WM_KEYDOWN &&
        pMsg->wParam == 'C' &&
        (::GetKeyState(VK_CONTROL) & 0x8000) &&
        GetFocus() == this)
    {
        if (m_selA >= 0 && m_selB >= 0 && m_selA != m_selB) {
            CopySelectionToClipboard();
            return TRUE; 
        }
    }
    return CWnd::PreTranslateMessage(pMsg);
}

CString CMarkdownWnd::GetSelectedText() const
{
    if (m_selA < 0 || m_selB < 0 || m_selA == m_selB) return _T("");
    int lo = min(m_selA, m_selB);
    int hi = max(m_selA, m_selB);

    
    
    CString out;
    int curLine = -1;
    for (const auto& f : m_frags) {
        if (f.kind != Fragment::Kind::Text) continue;
        if (f.charEnd <= lo) continue;
        if (f.charStart >= hi) break;
        if (curLine != -1 && f.lineIndex != curLine) out += _T("\r\n");
        curLine = f.lineIndex;
        int a = max(lo, f.charStart) - f.charStart;
        int b = min(hi, f.charEnd)   - f.charStart;
        out += f.text.Mid(a, b - a);
    }
    return out;
}

void CMarkdownWnd::CopySelectionToClipboard()
{
    CString s = GetSelectedText();
    if (s.IsEmpty()) return;
    if (!OpenClipboard()) return;
    EmptyClipboard();
    SIZE_T bytes = (s.GetLength() + 1) * sizeof(TCHAR);
    HGLOBAL hMem = ::GlobalAlloc(GMEM_MOVEABLE, bytes);
    if (hMem) {
        void* p = ::GlobalLock(hMem);
        memcpy(p, (LPCTSTR)s, bytes);
        ::GlobalUnlock(hMem);
#ifdef _UNICODE
        ::SetClipboardData(CF_UNICODETEXT, hMem);
#else
        ::SetClipboardData(CF_TEXT, hMem);
#endif
    }
    CloseClipboard();
}



void CMarkdownWnd::UpdateScrollBar()
{
    CRect rc; GetClientRect(&rc);
    SCROLLINFO si = { sizeof(si) };
    si.fMask = SIF_ALL;
    si.nMin = 0;
    si.nMax = max(0, m_contentHeight - 1);
    si.nPage = rc.Height();
    si.nPos = m_scrollY;
    SetScrollInfo(SB_VERT, &si, TRUE);
    int maxScroll = max(0, m_contentHeight - rc.Height());
    if (m_scrollY > maxScroll) m_scrollY = maxScroll;
    if (m_scrollY < 0) m_scrollY = 0;
}

void CMarkdownWnd::OnSize(UINT nType, int cx, int cy)
{
    CWnd::OnSize(nType, cx, cy);
    Relayout();
    UpdateScrollBar();
    Invalidate2();
}

void CMarkdownWnd::OnVScroll(UINT nSBCode, UINT nPos, CScrollBar*)
{
    CRect rc; GetClientRect(&rc);
    int newPos = m_scrollY;
    int line = 24;
    int page = rc.Height();
    SCROLLINFO si = { sizeof(si) }; si.fMask = SIF_TRACKPOS; GetScrollInfo(SB_VERT, &si);
    switch (nSBCode) {
    case SB_LINEUP:    newPos -= line; break;
    case SB_LINEDOWN:  newPos += line; break;
    case SB_PAGEUP:    newPos -= page; break;
    case SB_PAGEDOWN:  newPos += page; break;
    case SB_TOP:       newPos = 0; break;
    case SB_BOTTOM:    newPos = m_contentHeight; break;
    case SB_THUMBTRACK:
    case SB_THUMBPOSITION: newPos = si.nTrackPos; break;
    }
    int maxScroll = max(0, m_contentHeight - rc.Height());
    newPos = Clamp(newPos, 0, maxScroll);
    if (newPos != m_scrollY) {
        m_scrollY = newPos;
        SetScrollPos(SB_VERT, m_scrollY, TRUE);
        Invalidate2();
    }
}

BOOL CMarkdownWnd::OnMouseWheel(UINT, short zDelta, CPoint)
{
    CRect rc; GetClientRect(&rc);
    int delta = -(zDelta / WHEEL_DELTA) * 60;
    int maxScroll = max(0, m_contentHeight - rc.Height());
    int newPos = Clamp(m_scrollY + delta, 0, maxScroll);
    if (newPos != m_scrollY) {
        m_scrollY = newPos;
        SetScrollPos(SB_VERT, m_scrollY, TRUE);
        Invalidate2();
    }
    return TRUE;
}

void CMarkdownWnd::OnTimer(UINT_PTR id)
{
    if (id == kCaretTimer) {
        m_caretVisible = !m_caretVisible;
        if (m_caret >= 0 && m_selA == m_selB) Invalidate2();
        return;
    }
    if (id == kRefreshTimer) {
        if (m_imgs) m_imgs->RefreshAll();
        return;
    }
    CWnd::OnTimer(id);
}

LRESULT CMarkdownWnd::OnImageReady(WPARAM, LPARAM)
{
    Invalidate2();
    return 0;
}

} 
