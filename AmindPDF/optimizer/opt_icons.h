#pragma once

#include <gdiplus.h>


namespace optui {

enum OptIconId
{
	OPT_ICON_IMAGE = 0,
	OPT_ICON_FONT,
	OPT_ICON_LAYERS,
	OPT_ICON_USERDATA,
	OPT_ICON_BROOM,
	OPT_ICON_AUDIT,
	OPT_ICON_WARN,
	OPT_ICON_CLOSE,
	OPT_ICON_CHECK,
	OPT_ICON_FOLDER,
	OPT_ICON_DOC,
	OPT_ICON_COMPRESS,
	OPT_ICON_TRASH
};

void DrawIcon(Gdiplus::Graphics& g, int nIconId, const Gdiplus::RectF& rc,
	const Gdiplus::Color& clr, float fWidth = 1.4f);

} 
