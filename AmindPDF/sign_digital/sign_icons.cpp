#include "pch.h"
#include "sign_icons.h"

using namespace Gdiplus;

namespace sigicons {

namespace {
PointF P(const RectF& rc, float x, float y)
{
	return PointF(rc.X + x * rc.Width / 24.0f, rc.Y + y * rc.Height / 24.0f);
}
} 

void DrawStatusIcon(Graphics& g, const RectF& rc, DigSigStatus status)
{
	Color fill, stroke;
	switch (status) {
	case DSIG_VALID:
		fill = Color(32, 47, 143, 88);
		stroke = Color(255, 47, 143, 88);
		break;
	case DSIG_INVALID:
		fill = Color(30, 224, 85, 85);
		stroke = Color(255, 224, 85, 85);
		break;
	case DSIG_EXPIRED:
		fill = Color(32, 183, 121, 31);
		stroke = Color(255, 183, 121, 31);
		break;
	default:
		fill = Color(255, 238, 240, 243);
		stroke = Color(255, 122, 128, 138);
		break;
	}

	GraphicsPath shield;
	shield.AddLine(P(rc, 12, 2.8f), P(rc, 19.5f, 5.7f));
	shield.AddLine(P(rc, 19.5f, 5.7f), P(rc, 19.5f, 10.8f));
	shield.AddBezier(P(rc, 19.5f, 10.8f), P(rc, 19.5f, 15.5f),
		P(rc, 16.5f, 18.9f), P(rc, 12, 20.4f));
	shield.AddBezier(P(rc, 12, 20.4f), P(rc, 7.5f, 18.9f),
		P(rc, 4.5f, 15.5f), P(rc, 4.5f, 10.8f));
	shield.AddLine(P(rc, 4.5f, 10.8f), P(rc, 4.5f, 5.7f));
	shield.CloseFigure();

	SolidBrush bg(fill);
	g.FillPath(&bg, &shield);
	float w = rc.Width / 24.0f * 1.8f;
	if (w < 1.3f) w = 1.3f;
	Pen pen(stroke, w);
	pen.SetLineJoin(LineJoinRound);
	pen.SetStartCap(LineCapRound);
	pen.SetEndCap(LineCapRound);
	g.DrawPath(&pen, &shield);

	if (status == DSIG_VALID) {
		g.DrawLine(&pen, P(rc, 8.3f, 11.8f), P(rc, 10.8f, 14.3f));
		g.DrawLine(&pen, P(rc, 10.8f, 14.3f), P(rc, 15.7f, 9.2f));
	}
	else if (status == DSIG_INVALID) {
		g.DrawLine(&pen, P(rc, 8.5f, 8.8f), P(rc, 15.5f, 15.8f));
		g.DrawLine(&pen, P(rc, 15.5f, 8.8f), P(rc, 8.5f, 15.8f));
	}
	else if (status == DSIG_EXPIRED) {
		g.DrawLine(&pen, P(rc, 12, 8.2f), P(rc, 12, 13.6f));
		g.DrawLine(&pen, P(rc, 12, 16.8f), P(rc, 12, 17.0f));
	}
	else {
		GraphicsPath q;
		q.AddBezier(P(rc, 9.3f, 9.2f), P(rc, 9.3f, 7.4f), P(rc, 10.5f, 6.5f), P(rc, 12, 6.5f));
		q.AddBezier(P(rc, 12, 6.5f), P(rc, 13.7f, 6.5f), P(rc, 14.7f, 7.5f), P(rc, 14.7f, 8.9f));
		q.AddBezier(P(rc, 14.7f, 8.9f), P(rc, 14.7f, 10.1f), P(rc, 13.8f, 10.8f), P(rc, 12.8f, 11.3f));
		q.AddBezier(P(rc, 12.8f, 11.3f), P(rc, 12.2f, 11.7f), P(rc, 12, 12.0f), P(rc, 12, 12.8f));
		g.DrawPath(&pen, &q);
		g.DrawLine(&pen, P(rc, 12, 15.6f), P(rc, 12, 15.8f));
	}
}

} 
