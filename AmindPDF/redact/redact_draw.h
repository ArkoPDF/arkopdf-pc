#pragma once

#include <gdiplus.h>
#include <afxwin.h>


namespace redactui {

void FillRoundRect(Gdiplus::Graphics& g, const Gdiplus::RectF& rc, float radius,
	const Gdiplus::Color& clr);
void StrokeRoundRect(Gdiplus::Graphics& g, const Gdiplus::RectF& rc, float radius,
	const Gdiplus::Color& clr, float width = 1.0f);

enum TextAlign { RTA_LEFT = 0, RTA_CENTER = 1, RTA_RIGHT = 2 };


void DrawLabel(Gdiplus::Graphics& g, const CString& text, const Gdiplus::RectF& rc,
	const Gdiplus::Color& clr, float emPx, const CString& family,
	int align = RTA_LEFT, bool bold = false, bool ellipsis = false, bool vcenter = true);

Gdiplus::SizeF MeasureLabel(Gdiplus::Graphics& g, const CString& text, float emPx,
	const CString& family, bool bold = false);


void DrawLabelWrap(Gdiplus::Graphics& g, const CString& text, const Gdiplus::RectF& rc,
	const Gdiplus::Color& clr, float emPx, const CString& family, bool bold = false);

} 
