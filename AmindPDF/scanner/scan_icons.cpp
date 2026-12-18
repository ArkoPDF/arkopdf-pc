#include "pch.h"
#include "scan_icons.h"

#include <initializer_list>
#include <vector>

using namespace Gdiplus;

namespace scanui {

static void AddRoundRect(GraphicsPath& path, const RectF& rc, float r)
{
	if (r <= 0)
	{
		path.AddRectangle(rc);
		return;
	}
	path.AddArc(rc.X, rc.Y, r * 2, r * 2, 180, 90);
	path.AddArc(rc.GetRight() - r * 2, rc.Y, r * 2, r * 2, 270, 90);
	path.AddArc(rc.GetRight() - r * 2, rc.GetBottom() - r * 2, r * 2, r * 2, 0, 90);
	path.AddArc(rc.X, rc.GetBottom() - r * 2, r * 2, r * 2, 90, 90);
	path.CloseFigure();
}

static void AddLines(GraphicsPath& path, std::initializer_list<PointF> pts, bool close)
{
	std::vector<PointF> v(pts.begin(), pts.end());
	if (v.empty()) return;
	path.AddLines(v.data(), (INT)v.size());
	if (close) path.CloseFigure();
}

void DrawIcon(Graphics& g, int nIconId, const RectF& rc, const Color& clr, float fWidth)
{
	GraphicsPath path;

	switch (nIconId)
	{
	case SCAN_ICON_SCANNER:
		AddRoundRect(path, RectF(3.5f, 5.0f, 17.0f, 6.5f), 1.5f);
		AddLines(path, { PointF(5.5f, 11.5f), PointF(18.5f, 11.5f), PointF(18.5f, 19.0f), PointF(5.5f, 19.0f) }, true);
		AddLines(path, { PointF(8.0f, 15.5f), PointF(16.0f, 15.5f) }, false);
		path.AddEllipse(RectF(16.2f, 7.4f, 1.6f, 1.6f));
		break;

	case SCAN_ICON_REFRESH:
		path.AddArc(RectF(4.5f, 4.5f, 15.0f, 15.0f), -55.0f, 285.0f);
		AddLines(path, { PointF(19.0f, 4.5f), PointF(19.0f, 9.0f), PointF(14.5f, 9.0f) }, false);
		break;

	case SCAN_ICON_DOC:
		AddLines(path, { PointF(6.5f, 3.5f), PointF(14.0f, 3.5f), PointF(18.0f, 7.5f), PointF(18.0f, 20.5f), PointF(6.5f, 20.5f) }, true);
		AddLines(path, { PointF(14.0f, 3.5f), PointF(14.0f, 7.5f), PointF(18.0f, 7.5f) }, false);
		break;

	case SCAN_ICON_PLUS_DOC:
		AddLines(path, { PointF(6.5f, 3.5f), PointF(14.0f, 3.5f), PointF(18.0f, 7.5f), PointF(18.0f, 20.5f), PointF(6.5f, 20.5f) }, true);
		AddLines(path, { PointF(14.0f, 3.5f), PointF(14.0f, 7.5f), PointF(18.0f, 7.5f) }, false);
		AddLines(path, { PointF(9.0f, 14.0f), PointF(14.0f, 14.0f) }, false);
		AddLines(path, { PointF(11.5f, 11.5f), PointF(11.5f, 16.5f) }, false);
		break;

	case SCAN_ICON_CHECK:
		AddLines(path, { PointF(5.0f, 12.5f), PointF(9.5f, 17.0f), PointF(19.0f, 7.5f) }, false);
		break;

	case SCAN_ICON_PLUS:
		AddLines(path, { PointF(5.0f, 12.0f), PointF(19.0f, 12.0f) }, false);
		AddLines(path, { PointF(12.0f, 5.0f), PointF(12.0f, 19.0f) }, false);
		break;

	case SCAN_ICON_IMAGE:
		AddRoundRect(path, RectF(3.5f, 4.5f, 17.0f, 15.0f), 2.0f);
		path.AddEllipse(RectF(7.4f, 8.4f, 3.2f, 3.2f));
		AddLines(path, { PointF(5.0f, 17.0f), PointF(9.5f, 13.0f), PointF(12.5f, 15.5f), PointF(15.0f, 13.5f), PointF(19.0f, 17.0f) }, false);
		break;

	case SCAN_ICON_CHECK_CIRCLE:
		path.AddEllipse(RectF(3.5f, 3.5f, 17.0f, 17.0f));
		AddLines(path, { PointF(8.0f, 12.2f), PointF(10.7f, 14.9f), PointF(16.1f, 9.3f) }, false);
		break;

	case SCAN_ICON_CLOSE:
		AddLines(path, { PointF(6.0f, 6.0f), PointF(18.0f, 18.0f) }, false);
		AddLines(path, { PointF(18.0f, 6.0f), PointF(6.0f, 18.0f) }, false);
		break;

	case SCAN_ICON_CHEVRON:
		AddLines(path, { PointF(7.0f, 10.0f), PointF(12.0f, 15.0f), PointF(17.0f, 10.0f) }, false);
		break;

	case SCAN_ICON_WARN:
		AddLines(path, { PointF(12.0f, 3.8f), PointF(21.0f, 20.0f), PointF(3.0f, 20.0f) }, true);
		AddLines(path, { PointF(12.0f, 9.0f), PointF(12.0f, 14.0f) }, false);
		AddLines(path, { PointF(12.0f, 17.2f), PointF(12.0f, 17.4f) }, false);
		break;

	case SCAN_ICON_INFO:
		path.AddEllipse(RectF(3.5f, 3.5f, 17.0f, 17.0f));
		AddLines(path, { PointF(12.0f, 11.0f), PointF(12.0f, 16.5f) }, false);
		AddLines(path, { PointF(12.0f, 7.8f), PointF(12.0f, 8.0f) }, false);
		break;

	case SCAN_ICON_SAVE:
		AddLines(path, { PointF(4.5f, 4.5f), PointF(16.5f, 4.5f), PointF(19.5f, 7.5f), PointF(19.5f, 19.5f), PointF(4.5f, 19.5f) }, true);
		AddLines(path, { PointF(8.0f, 4.5f), PointF(8.0f, 9.5f), PointF(15.0f, 9.5f), PointF(15.0f, 4.5f) }, false);
		AddLines(path, { PointF(8.0f, 19.5f), PointF(8.0f, 13.5f), PointF(16.0f, 13.5f), PointF(16.0f, 19.5f) }, false);
		break;

	case SCAN_ICON_LAYERS:
		AddLines(path, { PointF(12.0f, 3.5f), PointF(20.5f, 8.0f), PointF(12.0f, 12.5f), PointF(3.5f, 8.0f) }, true);
		AddLines(path, { PointF(3.5f, 12.0f), PointF(12.0f, 16.5f), PointF(20.5f, 12.0f) }, false);
		AddLines(path, { PointF(3.5f, 16.0f), PointF(12.0f, 20.5f), PointF(20.5f, 16.0f) }, false);
		break;

	case SCAN_ICON_TRAY:
		AddLines(path, { PointF(4.0f, 5.5f), PointF(20.0f, 5.5f), PointF(20.0f, 15.5f), PointF(4.0f, 15.5f) }, true);
		AddLines(path, { PointF(4.0f, 12.0f), PointF(8.0f, 12.0f), PointF(9.5f, 14.0f), PointF(14.5f, 14.0f), PointF(16.0f, 12.0f), PointF(20.0f, 12.0f) }, false);
		AddLines(path, { PointF(9.0f, 8.5f), PointF(15.0f, 8.5f) }, false);
		break;

	default:
		return;
	}

	Matrix m;
	m.Translate(rc.X, rc.Y);
	m.Scale(rc.Width / 24.0f, rc.Height / 24.0f);
	path.Transform(&m);

	Pen pen(clr, fWidth);
	pen.SetStartCap(LineCapRound);
	pen.SetEndCap(LineCapRound);
	pen.SetLineJoin(LineJoinRound);
	g.DrawPath(&pen, &path);
}

} 
