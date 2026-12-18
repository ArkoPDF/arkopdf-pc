#pragma once

#include <gdiplus.h>


namespace scanui {

enum ScanIconId
{
	SCAN_ICON_SCANNER = 0,
	SCAN_ICON_REFRESH,
	SCAN_ICON_DOC,
	SCAN_ICON_PLUS_DOC,
	SCAN_ICON_CHECK,
	SCAN_ICON_PLUS,
	SCAN_ICON_IMAGE,
	SCAN_ICON_CHECK_CIRCLE,
	SCAN_ICON_CLOSE,
	SCAN_ICON_CHEVRON,
	SCAN_ICON_WARN,
	SCAN_ICON_INFO,
	SCAN_ICON_SAVE,
	SCAN_ICON_LAYERS,
	SCAN_ICON_TRAY
};

void DrawIcon(Gdiplus::Graphics& g, int nIconId, const Gdiplus::RectF& rc,
	const Gdiplus::Color& clr, float fWidth = 1.4f);

} 
