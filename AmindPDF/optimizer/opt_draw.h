#pragma once

#include <gdiplus.h>
#include <afxwin.h>


namespace optui {

void FillRoundRect(Gdiplus::Graphics& g, const Gdiplus::RectF& rc, float radius,
	const Gdiplus::Color& clr);
void StrokeRoundRect(Gdiplus::Graphics& g, const Gdiplus::RectF& rc, float radius,
	const Gdiplus::Color& clr, float width = 1.0f);

enum TextAlign { OPT_LEFT = 0, OPT_CENTER = 1, OPT_RIGHT = 2 };


void DrawLabel(Gdiplus::Graphics& g, const CString& text, const Gdiplus::RectF& rc,
	const Gdiplus::Color& clr, float emPx, const CString& family,
	int align = OPT_LEFT, bool bold = false, bool ellipsis = false, bool vcenter = true);

Gdiplus::SizeF MeasureLabel(Gdiplus::Graphics& g, const CString& text, float emPx,
	const CString& family, bool bold = false);


void DrawLabelWrap(Gdiplus::Graphics& g, const CString& text, const Gdiplus::RectF& rc,
	const Gdiplus::Color& clr, float emPx, const CString& family, bool bold = false,
	int align = OPT_LEFT);


void DrawCheckBox(Gdiplus::Graphics& g, const Gdiplus::RectF& rc, bool on,
	bool enabled, const Gdiplus::Color& accent, const Gdiplus::Color& border,
	const Gdiplus::Color& disabledFill);


void DrawProgressTrack(Gdiplus::Graphics& g, const Gdiplus::RectF& rc, float percent,
	const Gdiplus::Color& track, const Gdiplus::Color& fill);

} 
