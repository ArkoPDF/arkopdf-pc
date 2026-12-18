#include "pch.h"
#include "opt_theme.h"

#include "../SkinMgr/SkinMgr.h"

namespace optui {

Gdiplus::Color Blend(const Gdiplus::Color& a, const Gdiplus::Color& b, float t)
{
	if (t < 0) t = 0;
	if (t > 1) t = 1;
	return Gdiplus::Color(
		255,
		(BYTE)(a.GetR() * (1 - t) + b.GetR() * t + 0.5f),
		(BYTE)(a.GetG() * (1 - t) + b.GetG() * t + 0.5f),
		(BYTE)(a.GetB() * (1 - t) + b.GetB() * t + 0.5f));
}

Gdiplus::Color WithAlpha(const Gdiplus::Color& c, BYTE a)
{
	return Gdiplus::Color(a, c.GetR(), c.GetG(), c.GetB());
}

OptTheme& OptTheme::Get()
{
	static OptTheme s_theme;
	return s_theme;
}

void OptTheme::Refresh()
{
	CSkinMgr* p = CSkinMgr::Get();
	m_font = p ? p->m_csFontMain : L"Microsoft YaHei";

	const Gdiplus::Color white(255, 255, 255, 255);
	m_dlgBg = p ? p->m_clrDlgBg : Gdiplus::Color(255, 235, 235, 235);
	Gdiplus::Color text61 = p ? p->m_clrText61 : Gdiplus::Color(255, 61, 61, 61);
	Gdiplus::Color text129 = p ? p->m_clrText129 : Gdiplus::Color(255, 129, 129, 129);

	
	
	
	const BOOL bDark = p && p->IsDarkMode();

	
	m_panelBg = Blend(m_dlgBg, text61, 0.03f);

	
	
	
	m_card = bDark ? p->m_clrDlgEditBg : Blend(m_dlgBg, white, 0.55f);
	m_cardBorder = p ? p->m_clrDlgBlockBorder : Gdiplus::Color(255, 226, 228, 236);
	m_fieldBorder = p ? p->m_clrDlgEditBorder : Gdiplus::Color(255, 206, 206, 206);
	m_accent = p ? p->m_clrDlgBtnOk : Gdiplus::Color(255, 116, 121, 255);
	m_accentHover = p ? p->m_clrDlgBtnOkHov : Gdiplus::Color(255, 85, 91, 255);
	m_accentWeak = WithAlpha(m_accent, 26);		
	m_danger = p ? p->m_clrDlgBtnOk_Red : Gdiplus::Color(255, 242, 105, 105);
	m_dangerWeak = WithAlpha(m_danger, 28);

	m_text = text61;
	m_textStrong = p ? p->m_clrText36 : Gdiplus::Color(255, 36, 36, 36);
	m_textMuted = text129;
	m_textFaint = Blend(text129, m_dlgBg, 0.35f);
	m_textLabel = p ? p->m_clrText89 : Gdiplus::Color(255, 89, 89, 89);
	m_sep = Blend(text61, m_dlgBg, 0.88f);
	
	m_rowHover = Blend(m_card, text61, bDark ? 0.10f : 0.05f);
	m_chipBg = p ? p->m_clrDlgEditBgCold : Blend(m_card, text61, 0.05f);
	m_slotBg = p ? p->m_clrDlgEditBgCold : Blend(m_card, text61, 0.05f);
	m_iconMuted = text129;
	m_trackBg = p ? m_fieldBorder : Gdiplus::Color(255, 221, 225, 231);
	m_overlay = Gdiplus::Color(72, 20, 22, 28);	
}

} 
