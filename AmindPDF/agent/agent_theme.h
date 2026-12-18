#pragma once

#include <afxwin.h>
#include <gdiplus.h>







struct AgentTheme
{
    bool  dark;
    float scale;

    Gdiplus::Color bg;
    Gdiplus::Color surface;
    Gdiplus::Color surface2;
    Gdiplus::Color surface3;
    Gdiplus::Color border;
    Gdiplus::Color borderStrong;
    Gdiplus::Color text;
    Gdiplus::Color text2;
    Gdiplus::Color text3;

    Gdiplus::Color accent;
    Gdiplus::Color accentStrong;
    Gdiplus::Color accentSoft;

    Gdiplus::Color userBg;
    Gdiplus::Color userText;
    Gdiplus::Color assistantBg;
    Gdiplus::Color assistantBorder;

    Gdiplus::Color linkBg;
    Gdiplus::Color linkBorder;
    Gdiplus::Color linkText;

    Gdiplus::Color success;
    Gdiplus::Color successBg;
    Gdiplus::Color successBorder;
    Gdiplus::Color error;
    Gdiplus::Color errorBg;
    Gdiplus::Color errorBorder;
    Gdiplus::Color warning;
    Gdiplus::Color warningBg;
    Gdiplus::Color warningBorder;

    Gdiplus::Color codeBg;
    Gdiplus::Color codeText;
    Gdiplus::Color scroll;
    Gdiplus::Color shadow;

    int S(int px) const
    {
        int v = (int)(px * scale + 0.5f);
        return v < 1 ? 1 : v;
    }

    static const AgentTheme& Get();
    static void Reset();
};

Gdiplus::Color AgentMix(const Gdiplus::Color& a, const Gdiplus::Color& b, float t);

enum AgentIconId
{
    AgentIconSpark,
    AgentIconCheck,
    AgentIconAlert,
    AgentIconInfo,
    AgentIconFile,
    AgentIconFolder,
    AgentIconChevron,
    AgentIconClose,
    AgentIconSend,
    AgentIconClip,
};


void AgentDrawIcon(Gdiplus::Graphics& g, AgentIconId icon,
                   const Gdiplus::RectF& rc, const Gdiplus::Color& color,
                   float stroke = 1.7f);
