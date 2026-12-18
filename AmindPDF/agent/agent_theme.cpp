#include "pch.h"
#include "agent_theme.h"

#include "SkinMgr/SkinMgr.h"

namespace
{
Gdiplus::Color _C(unsigned int rgb)
{
    return Gdiplus::Color(255,
                          (BYTE)((rgb >> 16) & 0xFF),
                          (BYTE)((rgb >> 8) & 0xFF),
                          (BYTE)(rgb & 0xFF));
}

AgentTheme s_theme;
bool s_ready = false;
} 

Gdiplus::Color AgentMix(const Gdiplus::Color& a, const Gdiplus::Color& b, float t)
{
    if (t < 0.f) t = 0.f;
    if (t > 1.f) t = 1.f;
    const float inv = 1.f - t;
    return Gdiplus::Color(
        (BYTE)(a.GetA() * inv + b.GetA() * t),
        (BYTE)(a.GetR() * inv + b.GetR() * t),
        (BYTE)(a.GetG() * inv + b.GetG() * t),
        (BYTE)(a.GetB() * inv + b.GetB() * t));
}

const AgentTheme& AgentTheme::Get()
{
    if (s_ready)
        return s_theme;

    HDC hdc = ::GetDC(NULL);
    const int nDpi = hdc ? ::GetDeviceCaps(hdc, LOGPIXELSX) : 96;
    if (hdc)
        ::ReleaseDC(NULL, hdc);

    s_theme.scale = (float)(nDpi > 0 ? nDpi : 96) / 96.f;

    CSkinMgr* pSkin = CSkinMgr::Get();
    s_theme.dark = (pSkin != NULL && pSkin->IsDarkMode());

    Gdiplus::Color accent = _C(0x2563EB);
    if (pSkin != NULL)
    {
        Gdiplus::Color skinAccent = CSkinMgr::GetThemeAccent(pSkin->GetThemeId());
        if (skinAccent.GetA() != 0)
            accent = skinAccent;
    }

    if (!s_theme.dark)
    {
        s_theme.bg            = _C(0xF4F5F7);
        s_theme.surface       = _C(0xFFFFFF);
        s_theme.surface2      = _C(0xF7F8FA);
        s_theme.surface3      = _C(0xEEF1F5);
        s_theme.border        = _C(0xE3E7EC);
        s_theme.borderStrong  = _C(0xD3D9E1);
        s_theme.text          = _C(0x1D2129);
        s_theme.text2         = _C(0x5A6472);
        s_theme.text3         = _C(0x8A94A3);

        s_theme.accent        = accent;
        s_theme.accentStrong  = AgentMix(accent, _C(0x000000), 0.18f);
        s_theme.accentSoft    = AgentMix(accent, _C(0xFFFFFF), 0.88f);
        s_theme.userBg        = accent;
        s_theme.userText      = _C(0xFFFFFF);
        s_theme.assistantBg   = _C(0xFFFFFF);
        s_theme.assistantBorder = _C(0xE3E7EC);

        s_theme.linkBg        = AgentMix(accent, _C(0xFFFFFF), 0.94f);
        s_theme.linkBorder    = AgentMix(accent, _C(0xFFFFFF), 0.76f);
        s_theme.linkText      = accent;

        s_theme.success       = _C(0x0F9D6E);
        s_theme.successBg     = _C(0xEAF8F1);
        s_theme.successBorder = _C(0xB9EAD8);
        s_theme.error         = _C(0xD92D20);
        s_theme.errorBg       = _C(0xFEF1F0);
        s_theme.errorBorder   = _C(0xF5C6C2);
        s_theme.warning       = _C(0xB54708);
        s_theme.warningBg     = _C(0xFFF6E8);
        s_theme.warningBorder = _C(0xF3D8AE);

        s_theme.codeBg        = _C(0xF1F3F6);
        s_theme.codeText      = _C(0x364152);
        s_theme.scroll        = _C(0xC7CED8);
        s_theme.shadow        = Gdiplus::Color(28, 17, 30, 54);
    }
    else
    {
        s_theme.bg            = _C(0x15161A);
        s_theme.surface       = _C(0x1E2025);
        s_theme.surface2      = _C(0x25282E);
        s_theme.surface3      = _C(0x2B2F36);
        s_theme.border        = _C(0x33373F);
        s_theme.borderStrong  = _C(0x434954);
        s_theme.text          = _C(0xEDEFF3);
        s_theme.text2         = _C(0xA8B0BC);
        s_theme.text3         = _C(0x7C8492);

        s_theme.accent        = AgentMix(accent, _C(0xFFFFFF), 0.22f);
        s_theme.accentStrong  = AgentMix(accent, _C(0xFFFFFF), 0.36f);
        s_theme.accentSoft    = AgentMix(accent, s_theme.surface, 0.18f);
        s_theme.userBg        = accent;
        s_theme.userText      = _C(0xFFFFFF);
        s_theme.assistantBg   = _C(0x23262C);
        s_theme.assistantBorder = _C(0x343840);

        s_theme.linkBg        = AgentMix(accent, s_theme.surface, 0.16f);
        s_theme.linkBorder    = AgentMix(accent, s_theme.surface, 0.42f);
        s_theme.linkText      = AgentMix(accent, _C(0xFFFFFF), 0.42f);

        s_theme.success       = _C(0x3DDC97);
        s_theme.successBg     = _C(0x122A22);
        s_theme.successBorder = _C(0x21513F);
        s_theme.error         = _C(0xFF8A80);
        s_theme.errorBg       = _C(0x2A1618);
        s_theme.errorBorder   = _C(0x5A2A2E);
        s_theme.warning       = _C(0xFFC46B);
        s_theme.warningBg     = _C(0x2B2113);
        s_theme.warningBorder = _C(0x5A4522);

        s_theme.codeBg        = _C(0x2A2D34);
        s_theme.codeText      = _C(0xD8DEE9);
        s_theme.scroll        = _C(0x4A505A);
        s_theme.shadow        = Gdiplus::Color(110, 0, 0, 0);
    }

    s_ready = true;
    return s_theme;
}

void AgentTheme::Reset()
{
    s_ready = false;
}

void AgentDrawIcon(Gdiplus::Graphics& g, AgentIconId icon,
                   const Gdiplus::RectF& rc, const Gdiplus::Color& color,
                   float stroke)
{
    const float s = AgentTheme::Get().scale;
    const float width = (stroke <= 0.f ? 1.7f : stroke) * s;
    Gdiplus::Pen pen(color, width);
    pen.SetStartCap(Gdiplus::LineCapRound);
    pen.SetEndCap(Gdiplus::LineCapRound);
    pen.SetLineJoin(Gdiplus::LineJoinRound);

    const auto P = [&](float vx, float vy) -> Gdiplus::PointF {
        return Gdiplus::PointF(rc.X + vx / 24.f * rc.Width,
                               rc.Y + vy / 24.f * rc.Height);
    };

    switch (icon)
    {
    case AgentIconSpark:
    {
        Gdiplus::GraphicsPath path;
        const Gdiplus::PointF pts[] = {
            P(12.f, 3.f), P(14.2f, 9.8f), P(21.f, 12.f), P(14.2f, 14.2f),
            P(12.f, 21.f), P(9.8f, 14.2f), P(3.f, 12.f), P(9.8f, 9.8f)
        };
        path.AddLines(pts, 8);
        path.CloseFigure();
        g.DrawPath(&pen, &path);
        break;
    }
    case AgentIconCheck:
    {
        g.DrawLine(&pen, P(5.f, 12.5f), P(9.5f, 17.f));
        g.DrawLine(&pen, P(9.5f, 17.f), P(19.f, 7.5f));
        break;
    }
    case AgentIconAlert:
    {
        Gdiplus::GraphicsPath path;
        const Gdiplus::PointF pts[] = { P(12.f, 3.f), P(21.f, 19.f), P(3.f, 19.f) };
        path.AddLines(pts, 3);
        path.CloseFigure();
        g.DrawPath(&pen, &path);
        g.DrawLine(&pen, P(12.f, 9.f), P(12.f, 14.f));
        g.DrawLine(&pen, P(12.f, 17.f), P(12.f, 17.01f));
        break;
    }
    case AgentIconInfo:
    {
        g.DrawEllipse(&pen, rc.X + rc.Width * 3.f / 24.f, rc.Y + rc.Height * 3.f / 24.f,
                      rc.Width * 18.f / 24.f, rc.Height * 18.f / 24.f);
        g.DrawLine(&pen, P(12.f, 11.f), P(12.f, 17.f));
        g.DrawLine(&pen, P(12.f, 7.5f), P(12.f, 7.51f));
        break;
    }
    case AgentIconFile:
    {
        Gdiplus::GraphicsPath path;
        path.AddLine(P(7.f, 3.f), P(14.f, 3.f));
        path.AddLine(P(14.f, 3.f), P(18.f, 7.f));
        path.AddLine(P(18.f, 7.f), P(18.f, 21.f));
        path.AddLine(P(18.f, 21.f), P(7.f, 21.f));
        path.CloseFigure();
        g.DrawPath(&pen, &path);
        g.DrawLine(&pen, P(14.f, 3.f), P(14.f, 7.f));
        g.DrawLine(&pen, P(14.f, 7.f), P(18.f, 7.f));
        break;
    }
    case AgentIconFolder:
    {
        Gdiplus::GraphicsPath path;
        path.AddLine(P(3.f, 8.f), P(3.f, 19.f));
        path.AddLine(P(3.f, 19.f), P(21.f, 19.f));
        path.AddLine(P(21.f, 19.f), P(21.f, 8.f));
        path.AddLine(P(21.f, 8.f), P(12.f, 8.f));
        path.AddLine(P(12.f, 8.f), P(10.f, 6.f));
        path.AddLine(P(10.f, 6.f), P(5.f, 6.f));
        path.AddLine(P(5.f, 6.f), P(3.f, 8.f));
        g.DrawPath(&pen, &path);
        break;
    }
    case AgentIconChevron:
        g.DrawLine(&pen, P(9.f, 6.f), P(15.f, 12.f));
        g.DrawLine(&pen, P(15.f, 12.f), P(9.f, 18.f));
        break;
    case AgentIconClose:
        g.DrawLine(&pen, P(6.f, 6.f), P(18.f, 18.f));
        g.DrawLine(&pen, P(18.f, 6.f), P(6.f, 18.f));
        break;
    case AgentIconSend:
        g.DrawLine(&pen, P(12.f, 19.f), P(12.f, 5.f));
        g.DrawLine(&pen, P(6.f, 11.f), P(12.f, 5.f));
        g.DrawLine(&pen, P(12.f, 5.f), P(18.f, 11.f));
        break;
    case AgentIconClip:
    {
        
        Gdiplus::GraphicsPath path;
        path.AddArc(P(9.f, 4.f).X - 3.f, P(9.f, 4.f).Y - 3.f, 6.f, 6.f, 180.f, 90.f);
        path.AddLine(P(6.f, 7.f), P(6.f, 15.f));
        path.AddLine(P(6.f, 15.f), P(12.f, 21.f));
        path.AddLine(P(12.f, 21.f), P(18.f, 15.f));
        path.AddLine(P(18.f, 15.f), P(18.f, 8.f));
        path.AddLine(P(18.f, 8.f), P(14.f, 4.f));
        g.DrawPath(&pen, &path);
        g.DrawLine(&pen, P(12.f, 8.f), P(12.f, 17.f));
        break;
    }
    }
}
