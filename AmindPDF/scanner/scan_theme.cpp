#include "pch.h"
#include "scan_theme.h"

#include "../SkinMgr/SkinMgr.h"
#include "../ui_style.h"

namespace scanui {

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

static Gdiplus::Color FromColorRef(COLORREF clr)
{
	return Gdiplus::Color(255, GetRValue(clr), GetGValue(clr), GetBValue(clr));
}

ScanTheme& ScanTheme::Get()
{
	static ScanTheme s_theme;
	return s_theme;
}

void ScanTheme::Refresh()
{
	CSkinMgr* p = CSkinMgr::Get();
	m_font = p ? p->m_csFontMain : L"Microsoft YaHei";

	const Gdiplus::Color white(255, 255, 255, 255);
	m_dlgBg = p ? p->m_clrDlgBg : Gdiplus::Color(255, 235, 235, 235);
	Gdiplus::Color text61 = p ? p->m_clrText61 : Gdiplus::Color(255, 61, 61, 61);
	Gdiplus::Color text129 = p ? p->m_clrText129 : Gdiplus::Color(255, 129, 129, 129);

	m_panelBg = FromColorRef(CLR_NAV_PANEL_TOOLBAR_BG);
	m_card = p ? p->m_clrWhiter : white;
	m_cardBorder = p ? p->m_clrBorder239 : Gdiplus::Color(255, 223, 226, 231);
	m_softBorder = Blend(text61, white, 0.90f);
	m_fieldBorder = p ? p->m_clrDlgEditBorder : Gdiplus::Color(255, 206, 206, 206);
	m_accent = p ? p->m_clrDlgBtnOk : Gdiplus::Color(255, 116, 121, 255);
	m_accentHover = p ? p->m_clrDlgBtnOkHov : Gdiplus::Color(255, 85, 91, 255);
	m_accentWeak = WithAlpha(m_accent, 26);
	m_danger = p ? p->m_clrDlgBtnOk_Red : Gdiplus::Color(255, 242, 105, 105);
	m_dangerWeak = WithAlpha(m_danger, 28);
	m_success = FromColorRef(CLR_SCAN_STATUS_OK);

	m_text = text61;
	m_textStrong = p ? p->m_clrText36 : Gdiplus::Color(255, 36, 36, 36);
	m_textMuted = text129;
	m_textFaint = Blend(text61, white, 0.55f);
	m_textLabel = p ? p->m_clrText89 : Gdiplus::Color(255, 89, 89, 89);
	m_sep = Blend(text61, white, 0.90f);
	m_rowHover = Blend(m_panelBg, white, 0.60f);
	m_chipBg = Blend(text61, white, 0.94f);
	m_slotBg = Blend(text61, white, 0.88f);
	m_iconMuted = Blend(text61, white, 0.45f);
	m_trackBg = p ? p->m_clrDlgEditBorder : Gdiplus::Color(255, 221, 225, 231);
	m_disabledFill = Blend(text61, white, 0.95f);
	m_disabledText = Blend(text61, white, 0.62f);
	m_popupBg = white;
	m_popupBorder = Blend(text61, white, 0.78f);
}

} 
