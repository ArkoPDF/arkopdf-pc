#pragma once

#include <gdiplus.h>



namespace redactui {

enum IconKind
{
	ICON_MARK = 0,     
	ICON_TEXT,         
	ICON_PAGE,         
	ICON_SHIELD,       
	ICON_SEARCH,       
	ICON_SETTINGS,     
	ICON_PANEL,        
	ICON_INFO,         
	ICON_CLOSE,        
	ICON_CHEVRON,      
	ICON_CHECK,        
	ICON_LOCATE,       
	ICON_TRASH,        
	ICON_PLUS          
};


void DrawIcon(Gdiplus::Graphics& g, IconKind kind, const Gdiplus::RectF& rc,
	const Gdiplus::Color& clr, float strokePx = 1.7f);

} 
