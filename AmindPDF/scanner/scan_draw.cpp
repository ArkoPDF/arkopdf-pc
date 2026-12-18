#include "pch.h"
#include "scan_draw.h"

using namespace Gdiplus;

namespace scanui {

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
	RectF rr(rc.X + width / 2, rc.Y + width / 2, rc.Width - width, rc.Height - width);
	GraphicsPath path;
	path.AddArc(rr.X, rr.Y, r * 2, r * 2, 180, 90);
	path.AddArc(rr.GetRight() - r * 2, rr.Y, r * 2, r * 2, 270, 90);
	path.AddArc(rr.GetRight() - r * 2, rr.GetBottom() - r * 2, r * 2, r * 2, 0, 90);
	path.AddArc(rr.X, rr.GetBottom() - r * 2, r * 2, r * 2, 90, 90);
	path.CloseFigure();
	g.DrawPath(&pen, &path);
}

void DrawLabel(Graphics& g, const CString& text, const RectF& rc,
	const Color& clr, float emPx, const CString& family,
	int align, bool bold, bool ellipsis, bool vcenter)
{
	if (text.IsEmpty()) return;
	Gdiplus::Font font(family, emPx * 0.75f,
		bold ? FontStyleBold : FontStyleRegular, UnitPoint);
	SolidBrush brush(clr);
	StringFormat fmt;
	fmt.SetFormatFlags(StringFormatFlagsNoWrap);
	fmt.SetAlignment(align == SCAN_CENTER ? StringAlignmentCenter :
		(align == SCAN_RIGHT ? StringAlignmentFar : StringAlignmentNear));
	fmt.SetLineAlignment(vcenter ? StringAlignmentCenter : StringAlignmentNear);
	if (ellipsis)
		fmt.SetTrimming(StringTrimmingEllipsisCharacter);
	g.DrawString((LPCWSTR)text, text.GetLength(), &font, rc, &fmt, &brush);
}

SizeF MeasureLabel(Graphics& g, const CString& text, float emPx, const CString& family, bool bold)
{
	Gdiplus::Font font(family, emPx * 0.75f, bold ? FontStyleBold : FontStyleRegular, UnitPoint);
	StringFormat fmt;
	fmt.SetFormatFlags(StringFormatFlagsNoWrap);
	RectF layout(0, 0, 4000, 1000);
	RectF out;
	g.MeasureString((LPCWSTR)text, text.GetLength(), &font, layout, &fmt, &out);
	return SizeF(out.Width, out.Height);
}

void DrawLabelWrap(Graphics& g, const CString& text, const RectF& rc,
	const Color& clr, float emPx, const CString& family, bool bold, int align)
{
	if (text.IsEmpty()) return;
	Gdiplus::Font font(family, emPx * 0.75f, bold ? FontStyleBold : FontStyleRegular, UnitPoint);
	SolidBrush brush(clr);
	StringFormat fmt;
	fmt.SetAlignment(align == SCAN_CENTER ? StringAlignmentCenter :
		(align == SCAN_RIGHT ? StringAlignmentFar : StringAlignmentNear));
	fmt.SetLineAlignment(StringAlignmentNear);
	g.DrawString((LPCWSTR)text, text.GetLength(), &font, rc, &fmt, &brush);
}

void DrawCheckBox(Graphics& g, const RectF& rc, bool on, bool enabled,
	const Color& accent, const Color& border, const Color& disabledFill)
{
	float r = 4.0f;
	if (!enabled)
	{
		FillRoundRect(g, rc, r, disabledFill);
		StrokeRoundRect(g, rc, r, border, 1.0f);
		return;
	}
	if (!on)
	{
		SolidBrush white(Color(255, 255, 255, 255));
		GraphicsPath path;
		float rr = r;
		path.AddArc(rc.X, rc.Y, rr * 2, rr * 2, 180, 90);
		path.AddArc(rc.GetRight() - rr * 2, rc.Y, rr * 2, rr * 2, 270, 90);
		path.AddArc(rc.GetRight() - rr * 2, rc.GetBottom() - rr * 2, rr * 2, rr * 2, 0, 90);
		path.AddArc(rc.X, rc.GetBottom() - rr * 2, rr * 2, rr * 2, 90, 90);
		path.CloseFigure();
		g.FillPath(&white, &path);
		StrokeRoundRect(g, rc, r, border, 1.0f);
		return;
	}

	FillRoundRect(g, rc, r, accent);
	Pen pen(Color(255, 255, 255, 255), 1.6f);
	pen.SetStartCap(LineCapRound);
	pen.SetEndCap(LineCapRound);
	PointF p1(rc.X + rc.Width * 0.24f, rc.Y + rc.Height * 0.52f);
	PointF p2(rc.X + rc.Width * 0.43f, rc.Y + rc.Height * 0.71f);
	PointF p3(rc.X + rc.Width * 0.76f, rc.Y + rc.Height * 0.31f);
	g.DrawLine(&pen, p1, p2);
	g.DrawLine(&pen, p2, p3);
}

void DrawRadioDot(Graphics& g, const RectF& rc, bool on, bool enabled,
	const Color& accent, const Color& border, const Color& disabledFill)
{
	float d = rc.Width < rc.Height ? rc.Width : rc.Height;
	RectF rr(rc.X + (rc.Width - d) / 2, rc.Y + (rc.Height - d) / 2, d, d);
	Color fillClr = enabled ? Color(255, 255, 255, 255) : disabledFill;
	SolidBrush fill(fillClr);
	g.FillEllipse(&fill, rr);
	Pen pen(enabled ? (on ? accent : border) : border, 1.0f);
	g.DrawEllipse(&pen, rr);
	if (on && enabled)
	{
		SolidBrush dot(accent);
		float inset = d * 0.28f;
		RectF inner(rr.X + inset, rr.Y + inset, d - inset * 2, d - inset * 2);
		g.FillEllipse(&dot, inner);
	}
}

void DrawProgressTrack(Graphics& g, const RectF& rc, float percent,
	const Color& track, const Color& fill)
{
	if (percent < 0) percent = 0;
	if (percent > 100) percent = 100;
	FillRoundRect(g, rc, rc.Height / 2, track);
	if (percent > 0)
	{
		RectF rcf(rc.X, rc.Y, rc.Width * percent / 100.0f, rc.Height);
		FillRoundRect(g, rcf, rc.Height / 2, fill);
	}
}

} 
