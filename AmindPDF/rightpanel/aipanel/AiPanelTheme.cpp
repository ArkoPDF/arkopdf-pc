#include "pch.h"
#include "AiPanelTheme.h"

#include "../../SkinMgr/SkinMgr.h"

namespace aipanel {

Theme& Theme::Get()
{
	
	
	static Theme s_theme;
	return s_theme;
}

void Theme::Refresh()
{
	CSkinMgr* pSkin = CSkinMgr::Get();
	if (pSkin == NULL) {
		return;
	}

	m_clrDlgBg      = pSkin->m_clrDlgBg;
	




	m_clrCardBorder = pSkin->m_clrDlgEditBorder;
	m_clrFieldBorder= pSkin->m_clrDlgEditBorder;
	m_clrAccent     = pSkin->m_clrDlgBtnOk;
	m_clrAccentHover= pSkin->m_clrDlgBtnOkHov;
	m_clrNeutral    = pSkin->m_clrDlgBtnCancel;
	m_clrText       = pSkin->m_clrText61;
	m_clrTextMuted  = pSkin->m_clrText61_2;
	m_clrTextFaint  = pSkin->m_clrText61_3;
	m_clrTextHint   = pSkin->m_clrText61_4;   
	m_clrSep        = pSkin->m_clrDlgSep;

	











	











	
	m_clrSurface = pSkin->IsDarkMode()
	    ? pSkin->m_clrDlgEditBg
	    : Gdiplus::Color(255, 255, 255, 255);
	m_clrBubble  = pSkin->m_clrDlgBlockBorder;
	




	m_clrDisabled = Gdiplus::Color(255,
	    pSkin->m_clrDlgBtnCancelDisable.GetR(),
	    pSkin->m_clrDlgBtnCancelDisable.GetG(),
	    pSkin->m_clrDlgBtnCancelDisable.GetB());
	m_clrAccentWeak = Gdiplus::Color(38, m_clrAccent.GetR(), m_clrAccent.GetG(), m_clrAccent.GetB());

	m_csFont = pSkin->m_csFontMain;

	





	m_fEmBody  = 12.0f * 0.75f;
	m_fEmSmall = 11.0f * 0.75f;
	



















	m_fEmTitle = 14.0f * 0.75f;
}

} 
