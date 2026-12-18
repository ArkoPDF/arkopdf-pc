#pragma once

#include <gdiplus.h>
#include <afxwin.h>




namespace optui {

Gdiplus::Color Blend(const Gdiplus::Color& a, const Gdiplus::Color& b, float t);
Gdiplus::Color WithAlpha(const Gdiplus::Color& c, BYTE a);

class OptTheme
{
public:
	static OptTheme& Get();
	void Refresh();

	Gdiplus::Color DlgBg() const { return m_dlgBg; }
	Gdiplus::Color PanelBg() const { return m_panelBg; }
	Gdiplus::Color Card() const { return m_card; }
	Gdiplus::Color CardBorder() const { return m_cardBorder; }
	Gdiplus::Color FieldBorder() const { return m_fieldBorder; }
	Gdiplus::Color Accent() const { return m_accent; }
	Gdiplus::Color AccentHover() const { return m_accentHover; }
	Gdiplus::Color AccentWeak() const { return m_accentWeak; }
	Gdiplus::Color Danger() const { return m_danger; }
	Gdiplus::Color DangerWeak() const { return m_dangerWeak; }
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
	Gdiplus::Color Overlay() const { return m_overlay; }	

	const CString& FontFamily() const { return m_font; }

	
	static float Em(float px) { return px * 0.75f; }

private:
	OptTheme() { Refresh(); }

	Gdiplus::Color m_dlgBg, m_panelBg, m_card, m_cardBorder, m_fieldBorder;
	Gdiplus::Color m_accent, m_accentHover, m_accentWeak;
	Gdiplus::Color m_danger, m_dangerWeak;
	Gdiplus::Color m_text, m_textStrong, m_textMuted, m_textFaint, m_textLabel;
	Gdiplus::Color m_sep, m_rowHover, m_chipBg, m_slotBg, m_iconMuted, m_trackBg, m_overlay;
	CString m_font;
};

} 
