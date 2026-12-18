#include "pch.h"
#include "redact_draw.h"
#include "../SkinMgr/SkinMgr.h"

using namespace Gdiplus;

namespace redactui {

void FillRoundRect(Graphics& g, const RectF& rc, float radius, const Color& clr)
{
	if (rc.Width <= 0 || rc.Height <= 0) return;
	float r = radius;
	float half = (rc.Width < rc.Height ? rc.Width : rc.Height) / 2;
	if (r > half) r = half;
	GraphicsPath path;
	path.AddArc(rc.X, rc.Y, r * 2, r * 2, 180, 90);
	path.AddArc(rc.GetRight() - r * 2, rc.Y, r * 2, r * 2, 270, 90);
	path.AddArc(rc.GetRight() - r * 2, rc.GetBottom() - r * 2, r * 2, r * 2, 0, 90);
	path.AddArc(rc.X, rc.GetBottom() - r * 2, r * 2, r * 2, 90, 90);
	path.CloseFigure();
	SolidBrush br(clr);
	g.FillPath(&br, &path);
}

void StrokeRoundRect(Graphics& g, const RectF& rc, float radius, const Color& clr, float width)
{
	if (rc.Width <= 0 || rc.Height <= 0) return;
	float r = radius;
	float half = (rc.Width < rc.Height ? rc.Width : rc.Height) / 2;
	if (r > half) r = half;
	Pen pen(clr, width);
	RectF rr(rc.X + width / 2, rc.Y + width / 2,
		rc.Width - width, rc.Height - width);
	GraphicsPath path;
	float rad = r;
	path.AddArc(rr.X, rr.Y, rad * 2, rad * 2, 180, 90);
	path.AddArc(rr.GetRight() - rad * 2, rr.Y, rad * 2, rad * 2, 270, 90);
	path.AddArc(rr.GetRight() - rad * 2, rr.GetBottom() - rad * 2, rad * 2, rad * 2, 0, 90);
	path.AddArc(rr.X, rr.GetBottom() - rad * 2, rad * 2, rad * 2, 90, 90);
	path.CloseFigure();
	g.DrawPath(&pen, &path);
}

void DrawLabel(Graphics& g, const CString& text, const RectF& rc,
	const Color& clr, float emPx, const CString& family,
	int align, bool bold, bool ellipsis, bool vcenter)
{
	if (text.IsEmpty()) return;
	
	CSkinMgr::DrawText(g, text, rc, align == RTA_CENTER, ellipsis ? TRUE : FALSE, TRUE,
		clr, family, emPx * 0.75f,
		bold ? Gdiplus::FontStyleBold : Gdiplus::FontStyleRegular,
		align == RTA_RIGHT, vcenter ? FALSE : TRUE);
}

SizeF MeasureLabel(Graphics& g, const CString& text, float emPx, const CString& family, bool bold)
{
	Gdiplus::Font font(family, emPx * 0.75f,
		bold ? FontStyleBold : FontStyleRegular, UnitPoint);
	StringFormat fmt;
	fmt.SetFormatFlags(StringFormatFlagsNoWrap);
	RectF layout(0, 0, 4000, 1000);
	RectF out;
	g.MeasureString((LPCWSTR)text, text.GetLength(), &font, layout, &fmt, &out);
	return SizeF(out.Width, out.Height);
}

void DrawLabelWrap(Graphics& g, const CString& text, const RectF& rc,
	const Color& clr, float emPx, const CString& family, bool bold)
{
	if (text.IsEmpty()) return;
	CSkinMgr::DrawText(g, text, rc, FALSE, FALSE, FALSE,
		clr, family, emPx * 0.75f,
		bold ? Gdiplus::FontStyleBold : Gdiplus::FontStyleRegular,
		FALSE, TRUE);
}

} 
