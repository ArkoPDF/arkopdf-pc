#include "pch.h"
#include "opt_icons.h"

using namespace Gdiplus;

namespace optui {

static PointF P(const RectF& rc, float x, float y)
{
	return PointF(rc.X + rc.Width * x, rc.Y + rc.Height * y);
}

static void Line(Graphics& g, Pen& pen, const RectF& rc, float x1, float y1, float x2, float y2)
{
	PointF a = P(rc, x1, y1), b = P(rc, x2, y2);
	g.DrawLine(&pen, a, b);
}

void DrawIcon(Graphics& g, int nIconId, const RectF& rc,
	const Color& clr, float fWidth)
{
	Pen pen(clr, fWidth);
	pen.SetStartCap(LineCapRound);
	pen.SetEndCap(LineCapRound);
	pen.SetLineJoin(LineJoinRound);
	g.SetSmoothingMode(SmoothingModeHighQuality);

	switch (nIconId)
	{
	case OPT_ICON_IMAGE:
	{
		RectF box(rc.X + rc.Width * 0.08f, rc.Y + rc.Height * 0.16f,
			rc.Width * 0.84f, rc.Height * 0.68f);
		g.DrawRectangle(&pen, box);
		SolidBrush br(clr);
		g.FillEllipse(&br, rc.X + rc.Width * 0.24f, rc.Y + rc.Height * 0.30f,
			rc.Width * 0.14f, rc.Height * 0.14f);
		PointF pts[3] = {
			P(rc, 0.16f, 0.80f), P(rc, 0.44f, 0.46f), P(rc, 0.70f, 0.80f)
		};
		g.DrawLines(&pen, pts, 3);
		break;
	}
	case OPT_ICON_FONT:
	{
		Line(g, pen, rc, 0.22f, 0.84f, 0.50f, 0.16f);
		Line(g, pen, rc, 0.50f, 0.16f, 0.78f, 0.84f);
		Line(g, pen, rc, 0.34f, 0.60f, 0.66f, 0.60f);
		break;
	}
	case OPT_ICON_LAYERS:
	{
		PointF top[4] = { P(rc, 0.50f, 0.14f), P(rc, 0.90f, 0.36f), P(rc, 0.50f, 0.58f), P(rc, 0.10f, 0.36f) };
		g.DrawPolygon(&pen, top, 4);
		Line(g, pen, rc, 0.10f, 0.56f, 0.50f, 0.78f);
		Line(g, pen, rc, 0.50f, 0.78f, 0.90f, 0.56f);
		break;
	}
	case OPT_ICON_USERDATA:
	{
		g.DrawEllipse(&pen, rc.X + rc.Width * 0.33f, rc.Y + rc.Height * 0.14f,
			rc.Width * 0.34f, rc.Height * 0.34f);
		GraphicsPath path;
		path.AddArc(rc.X + rc.Width * 0.16f, rc.Y + rc.Height * 0.52f,
			rc.Width * 0.68f, rc.Height * 0.62f, 180.0f, 180.0f);
		g.DrawPath(&pen, &path);
		break;
	}
	case OPT_ICON_BROOM:
	{
		Line(g, pen, rc, 0.72f, 0.20f, 0.40f, 0.58f);
		Line(g, pen, rc, 0.40f, 0.58f, 0.22f, 0.80f);
		Line(g, pen, rc, 0.40f, 0.58f, 0.60f, 0.72f);
		Line(g, pen, rc, 0.22f, 0.80f, 0.60f, 0.72f);
		Line(g, pen, rc, 0.40f, 0.58f, 0.50f, 0.84f);
		break;
	}
	case OPT_ICON_AUDIT:
	{
		g.DrawEllipse(&pen, rc.X + rc.Width * 0.12f, rc.Y + rc.Height * 0.12f,
			rc.Width * 0.56f, rc.Height * 0.56f);
		Line(g, pen, rc, 0.62f, 0.62f, 0.88f, 0.88f);
		break;
	}
	case OPT_ICON_WARN:
	{
		PointF tri[3] = { P(rc, 0.50f, 0.12f), P(rc, 0.94f, 0.86f), P(rc, 0.06f, 0.86f) };
		g.DrawPolygon(&pen, tri, 3);
		Line(g, pen, rc, 0.50f, 0.40f, 0.50f, 0.62f);
		SolidBrush br(clr);
		g.FillEllipse(&br, rc.X + rc.Width * 0.46f, rc.Y + rc.Height * 0.70f,
			rc.Width * 0.08f, rc.Height * 0.08f);
		break;
	}
	case OPT_ICON_CLOSE:
	{
		Line(g, pen, rc, 0.24f, 0.24f, 0.76f, 0.76f);
		Line(g, pen, rc, 0.76f, 0.24f, 0.24f, 0.76f);
		break;
	}
	case OPT_ICON_CHECK:
	{
		PointF pts[3] = { P(rc, 0.16f, 0.54f), P(rc, 0.42f, 0.78f), P(rc, 0.86f, 0.24f) };
		g.DrawLines(&pen, pts, 3);
		break;
	}
	case OPT_ICON_FOLDER:
	{
		Line(g, pen, rc, 0.08f, 0.28f, 0.40f, 0.28f);
		Line(g, pen, rc, 0.40f, 0.28f, 0.50f, 0.40f);
		Line(g, pen, rc, 0.50f, 0.40f, 0.92f, 0.40f);
		Line(g, pen, rc, 0.92f, 0.40f, 0.92f, 0.82f);
		Line(g, pen, rc, 0.92f, 0.82f, 0.08f, 0.82f);
		Line(g, pen, rc, 0.08f, 0.82f, 0.08f, 0.28f);
		break;
	}
	case OPT_ICON_DOC:
	{
		RectF box(rc.X + rc.Width * 0.20f, rc.Y + rc.Height * 0.10f,
			rc.Width * 0.60f, rc.Height * 0.80f);
		g.DrawRectangle(&pen, box);
		Line(g, pen, rc, 0.34f, 0.36f, 0.66f, 0.36f);
		Line(g, pen, rc, 0.34f, 0.52f, 0.66f, 0.52f);
		Line(g, pen, rc, 0.34f, 0.68f, 0.56f, 0.68f);
		break;
	}
	case OPT_ICON_COMPRESS:
	{
		Line(g, pen, rc, 0.50f, 0.10f, 0.50f, 0.44f);
		Line(g, pen, rc, 0.32f, 0.28f, 0.50f, 0.46f);
		Line(g, pen, rc, 0.68f, 0.28f, 0.50f, 0.46f);
		Line(g, pen, rc, 0.50f, 0.90f, 0.50f, 0.56f);
		Line(g, pen, rc, 0.32f, 0.72f, 0.50f, 0.54f);
		Line(g, pen, rc, 0.68f, 0.72f, 0.50f, 0.54f);
		break;
	}
	case OPT_ICON_TRASH:
	{
		Line(g, pen, rc, 0.14f, 0.26f, 0.86f, 0.26f);
		Line(g, pen, rc, 0.38f, 0.26f, 0.42f, 0.14f);
		Line(g, pen, rc, 0.42f, 0.14f, 0.58f, 0.14f);
		Line(g, pen, rc, 0.58f, 0.14f, 0.62f, 0.26f);
		Line(g, pen, rc, 0.22f, 0.26f, 0.28f, 0.88f);
		Line(g, pen, rc, 0.78f, 0.26f, 0.72f, 0.88f);
		Line(g, pen, rc, 0.28f, 0.88f, 0.72f, 0.88f);
		break;
	}
	default:
		break;
	}
}

} 
