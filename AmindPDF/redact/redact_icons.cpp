#include "pch.h"
#include "redact_icons.h"

using namespace Gdiplus;

namespace redactui {

namespace {

struct Scale
{
	RectF rc;
	float s;
	float x;
	float y;

	explicit Scale(const RectF& r)
	{
		
		float side = r.Width < r.Height ? r.Width : r.Height;
		s = side / 24.0f;
		x = r.X + (r.Width - side) / 2;
		y = r.Y + (r.Height - side) / 2;
	}
	float X(float v) const { return x + v * s; }
	float Y(float v) const { return y + v * s; }
	RectF R(float l, float t, float w, float h) const { return RectF(X(l), Y(t), w * s, h * s); }
	PointF P(float px, float py) const { return PointF(X(px), Y(py)); }
};

void Line(Graphics& g, Pen& pen, const Scale& k, float x1, float y1, float x2, float y2)
{
	g.DrawLine(&pen, k.P(x1, y1), k.P(x2, y2));
}

} 

void DrawIcon(Graphics& g, IconKind kind, const RectF& rc, const Color& clr, float strokePx)
{
	Scale k(rc);
	Pen pen(clr, strokePx * k.s);
	pen.SetLineCap(LineCapRound, LineCapRound, DashCapRound);
	pen.SetLineJoin(LineJoinRound);
	SmoothingMode old = g.GetSmoothingMode();
	g.SetSmoothingMode(SmoothingModeAntiAlias);

	switch (kind)
	{
	case ICON_MARK:
		g.DrawRectangle(&pen, k.R(3.5f, 3.5f, 17.0f, 17.0f));
		Line(g, pen, k, 7.5f, 16.5f, 16.5f, 7.5f);
		Line(g, pen, k, 7.5f, 11.5f, 11.5f, 7.5f);
		Line(g, pen, k, 12.5f, 20.5f, 20.5f, 12.5f);
		break;
	case ICON_TEXT:
		Line(g, pen, k, 5.0f, 5.0f, 19.0f, 5.0f);
		Line(g, pen, k, 12.0f, 5.0f, 12.0f, 19.0f);
		Line(g, pen, k, 8.5f, 19.0f, 15.5f, 19.0f);
		break;
	case ICON_PAGE:
		Line(g, pen, k, 7.0f, 3.5f, 14.0f, 3.5f);
		Line(g, pen, k, 14.0f, 3.5f, 18.5f, 8.0f);
		Line(g, pen, k, 18.5f, 8.0f, 18.5f, 20.5f);
		Line(g, pen, k, 18.5f, 20.5f, 7.0f, 20.5f);
		Line(g, pen, k, 7.0f, 20.5f, 7.0f, 3.5f);
		Line(g, pen, k, 14.0f, 3.5f, 14.0f, 8.0f);
		Line(g, pen, k, 14.0f, 8.0f, 18.5f, 8.0f);
		Line(g, pen, k, 9.5f, 12.0f, 15.5f, 12.0f);
		Line(g, pen, k, 9.5f, 15.5f, 15.5f, 15.5f);
		break;
	case ICON_SHIELD:
		Line(g, pen, k, 12.0f, 3.5f, 19.0f, 6.0f);
		Line(g, pen, k, 19.0f, 6.0f, 19.0f, 11.5f);
		Line(g, pen, k, 19.0f, 11.5f, 17.5f, 15.5f);
		Line(g, pen, k, 17.5f, 15.5f, 12.0f, 20.5f);
		Line(g, pen, k, 12.0f, 20.5f, 6.5f, 15.5f);
		Line(g, pen, k, 6.5f, 15.5f, 5.0f, 11.5f);
		Line(g, pen, k, 5.0f, 11.5f, 5.0f, 6.0f);
		Line(g, pen, k, 5.0f, 6.0f, 12.0f, 3.5f);
		Line(g, pen, k, 9.0f, 12.0f, 11.0f, 14.0f);
		Line(g, pen, k, 11.0f, 14.0f, 15.0f, 10.0f);
		break;
	case ICON_SEARCH:
		g.DrawEllipse(&pen, k.R(4.0f, 4.0f, 13.0f, 13.0f));
		Line(g, pen, k, 15.5f, 15.5f, 20.0f, 20.0f);
		break;
	case ICON_SETTINGS:
		g.DrawEllipse(&pen, k.R(8.8f, 8.8f, 6.4f, 6.4f));
		Line(g, pen, k, 12.0f, 3.5f, 12.0f, 5.5f);
		Line(g, pen, k, 12.0f, 18.5f, 12.0f, 20.5f);
		Line(g, pen, k, 20.5f, 12.0f, 18.5f, 12.0f);
		Line(g, pen, k, 5.5f, 12.0f, 3.5f, 12.0f);
		Line(g, pen, k, 17.9f, 6.1f, 16.5f, 7.5f);
		Line(g, pen, k, 7.5f, 16.5f, 6.1f, 17.9f);
		Line(g, pen, k, 17.9f, 17.9f, 16.5f, 16.5f);
		Line(g, pen, k, 7.5f, 7.5f, 6.1f, 6.1f);
		break;
	case ICON_PANEL:
		g.DrawRectangle(&pen, k.R(3.5f, 4.5f, 17.0f, 15.0f));
		Line(g, pen, k, 15.0f, 4.5f, 15.0f, 19.5f);
		break;
	case ICON_INFO:
		g.DrawEllipse(&pen, k.R(3.5f, 3.5f, 17.0f, 17.0f));
		Line(g, pen, k, 12.0f, 11.0f, 12.0f, 16.5f);
		Line(g, pen, k, 12.0f, 7.8f, 12.0f, 7.9f);
		break;
	case ICON_CLOSE:
		Line(g, pen, k, 6.0f, 6.0f, 18.0f, 18.0f);
		Line(g, pen, k, 18.0f, 6.0f, 6.0f, 18.0f);
		break;
	case ICON_CHEVRON:
		Line(g, pen, k, 7.0f, 10.0f, 12.0f, 15.0f);
		Line(g, pen, k, 12.0f, 15.0f, 17.0f, 10.0f);
		break;
	case ICON_CHECK:
		Line(g, pen, k, 5.0f, 12.5f, 9.5f, 17.0f);
		Line(g, pen, k, 9.5f, 17.0f, 19.0f, 7.5f);
		break;
	case ICON_LOCATE:
		g.DrawEllipse(&pen, k.R(6.0f, 6.0f, 12.0f, 12.0f));
		Line(g, pen, k, 12.0f, 2.5f, 12.0f, 5.5f);
		Line(g, pen, k, 12.0f, 18.5f, 12.0f, 21.5f);
		Line(g, pen, k, 2.5f, 12.0f, 5.5f, 12.0f);
		Line(g, pen, k, 18.5f, 12.0f, 21.5f, 12.0f);
		break;
	case ICON_TRASH:
		Line(g, pen, k, 4.5f, 7.0f, 19.5f, 7.0f);
		Line(g, pen, k, 9.5f, 7.0f, 9.5f, 5.5f);
		Line(g, pen, k, 9.5f, 5.5f, 14.5f, 5.5f);
		Line(g, pen, k, 14.5f, 5.5f, 14.5f, 7.0f);
		Line(g, pen, k, 7.0f, 7.0f, 7.8f, 19.0f);
		Line(g, pen, k, 7.8f, 19.0f, 16.2f, 19.0f);
		Line(g, pen, k, 16.2f, 19.0f, 17.0f, 7.0f);
		Line(g, pen, k, 10.0f, 10.5f, 10.0f, 15.5f);
		Line(g, pen, k, 14.0f, 10.5f, 14.0f, 15.5f);
		break;
	case ICON_PLUS:
		Line(g, pen, k, 12.0f, 5.0f, 12.0f, 19.0f);
		Line(g, pen, k, 5.0f, 12.0f, 19.0f, 12.0f);
		break;
	}

	g.SetSmoothingMode(old);
}

} 
