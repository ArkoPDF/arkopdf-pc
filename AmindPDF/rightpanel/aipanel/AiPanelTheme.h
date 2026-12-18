#pragma once

#include <gdiplus.h>
#include <afxwin.h>
















namespace aipanel {

class Theme
{
public:
	static Theme& Get();

	
	
	Gdiplus::Color DlgBg() const { return m_clrDlgBg; }
	
	Gdiplus::Color Surface() const { return m_clrSurface; }
	
	Gdiplus::Color CardBorder() const { return m_clrCardBorder; }
	
	Gdiplus::Color FieldBorder() const { return m_clrFieldBorder; }
	
	Gdiplus::Color Accent() const { return m_clrAccent; }
	
	Gdiplus::Color AccentHover() const { return m_clrAccentHover; }
	
	Gdiplus::Color AccentWeak() const { return m_clrAccentWeak; }
	
	Gdiplus::Color Neutral() const { return m_clrNeutral; }
	
	Gdiplus::Color Bubble() const { return m_clrBubble; }
	
	Gdiplus::Color Text() const { return m_clrText; }
	
	Gdiplus::Color TextMuted() const { return m_clrTextMuted; }
	
	Gdiplus::Color TextFaint() const { return m_clrTextFaint; }
	








	Gdiplus::Color TextHint() const { return m_clrTextHint; }
	








	Gdiplus::Color TextHintOn(const Gdiplus::Color& clrBg) const
	{
		const Gdiplus::REAL a = (Gdiplus::REAL)m_clrTextHint.GetA() / 255.0f;
		const Gdiplus::REAL b = 1.0f - a;
		return Gdiplus::Color(
		    255,
		    (BYTE)(m_clrTextHint.GetR() * a + clrBg.GetR() * b + 0.5f),
		    (BYTE)(m_clrTextHint.GetG() * a + clrBg.GetG() * b + 0.5f),
		    (BYTE)(m_clrTextHint.GetB() * a + clrBg.GetB() * b + 0.5f));
	}
	
	Gdiplus::Color Sep() const { return m_clrSep; }
	













	Gdiplus::Color DisabledSurface() const { return m_clrDisabled; }

	
	
	const CString& FontFamily() const { return m_csFont; }
	float EmBody() const { return m_fEmBody; }
	float EmSmall() const { return m_fEmSmall; }
	float EmTitle() const { return m_fEmTitle; }

	
	int RadiusBody() const { return 10; }   
	int RadiusPill() const { return 999; }  
	int PadPanel() const { return 12; }
	int Gap() const { return 8; }

	
	void Refresh();

private:
	Theme() { Refresh(); }

	Gdiplus::Color m_clrDlgBg, m_clrSurface, m_clrCardBorder, m_clrFieldBorder;
	Gdiplus::Color m_clrAccent, m_clrAccentHover, m_clrAccentWeak, m_clrNeutral, m_clrBubble;
	Gdiplus::Color m_clrText, m_clrTextMuted, m_clrTextFaint, m_clrTextHint, m_clrSep;
	
	Gdiplus::Color m_clrDisabled;
	CString m_csFont;
	float m_fEmBody, m_fEmSmall, m_fEmTitle;
};

} 
