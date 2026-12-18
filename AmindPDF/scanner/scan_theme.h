#pragma once

#include <gdiplus.h>
#include <afxwin.h>



namespace scanui {

Gdiplus::Color Blend(const Gdiplus::Color& a, const Gdiplus::Color& b, float t);
Gdiplus::Color WithAlpha(const Gdiplus::Color& c, BYTE a);

class ScanTheme
{
public:
	static ScanTheme& Get();
	void Refresh();

	Gdiplus::Color DlgBg() const { return m_dlgBg; }
	Gdiplus::Color PanelBg() const { return m_panelBg; }
	Gdiplus::Color Card() const { return m_card; }
	Gdiplus::Color CardBorder() const { return m_cardBorder; }
	Gdiplus::Color SoftBorder() const { return m_softBorder; }
	Gdiplus::Color FieldBorder() const { return m_fieldBorder; }
	Gdiplus::Color Accent() const { return m_accent; }
	Gdiplus::Color AccentHover() const { return m_accentHover; }
	Gdiplus::Color AccentWeak() const { return m_accentWeak; }
	Gdiplus::Color Danger() const { return m_danger; }
	Gdiplus::Color DangerWeak() const { return m_dangerWeak; }
	Gdiplus::Color Success() const { return m_success; }
	Gdiplus::Color Text() const { return m_text; }
	Gdiplus::Color TextStrong() const { return m_textStrong; }
	Gdiplus::Color TextMuted() const { return m_textMuted; }
	Gdiplus::Color TextFaint() const { return m_textFaint; }
	Gdiplus::Color TextLabel() const { return m_textLabel; }
	Gdiplus::Color Sep() const { return m_sep; }
	Gdiplus::Color RowHover() const { return m_rowHover; }
	Gdiplus::Color ChipBg() const { return m_chipBg; }
	Gdiplus::Color SlotBg() const { return m_slotBg; }
	Gdiplus::Color IconMuted() const { return m_iconMuted; }
	Gdiplus::Color TrackBg() const { return m_trackBg; }
	Gdiplus::Color DisabledFill() const { return m_disabledFill; }
	Gdiplus::Color DisabledText() const { return m_disabledText; }
	Gdiplus::Color PopupBg() const { return m_popupBg; }
	Gdiplus::Color PopupBorder() const { return m_popupBorder; }

	const CString& FontFamily() const { return m_font; }

	static float Em(float px) { return px * 0.75f; }

private:
	ScanTheme() { Refresh(); }

	Gdiplus::Color m_dlgBg, m_panelBg, m_card, m_cardBorder, m_softBorder, m_fieldBorder;
	Gdiplus::Color m_accent, m_accentHover, m_accentWeak;
	Gdiplus::Color m_danger, m_dangerWeak, m_success;
	Gdiplus::Color m_text, m_textStrong, m_textMuted, m_textFaint, m_textLabel;
	Gdiplus::Color m_sep, m_rowHover, m_chipBg, m_slotBg, m_iconMuted, m_trackBg;
	Gdiplus::Color m_disabledFill, m_disabledText, m_popupBg, m_popupBorder;
	CString m_font;
};

} 
