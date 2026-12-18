#include "pch.h"
#include "soft_shadow.h"
#include "../SkinMgr/SkinMgr.h"
#include "../MainFrm.h"     

#include <map>
#include <vector>
#include <math.h>   

namespace softshadow
{

namespace
{
	BOOL g_bAppForeground = TRUE;

	
	std::vector<CShadowWnd*>& Live()
	{
		static std::vector<CShadowWnd*> s_live;
		return s_live;
	}

	int Scaled(int v)
	{
		const float s = CSkinMgr::m_fScale;
		if (s <= 0.0f) {
			return v;
		}
		return (int)(v * s + 0.5f);
	}

	void AddRoundRect(Gdiplus::GraphicsPath& path, Gdiplus::REAL x, Gdiplus::REAL y,
	                  Gdiplus::REAL w, Gdiplus::REAL h, Gdiplus::REAL r)
	{
		
		const Gdiplus::REAL rMax = (w < h ? w : h) / 2.0f;
		if (r > rMax) r = rMax;
		if (r < 0.0f) r = 0.0f;
		const Gdiplus::REAL d = r * 2.0f;   
		path.AddArc(x, y, d, d, 180, 90);
		path.AddArc(x + w - d, y, d, d, 270, 90);
		path.AddArc(x + w - d, y + h - d, d, d, 0, 90);
		path.AddArc(x, y + h - d, d, d, 90, 90);
		path.CloseFigure();
	}

	





	
	static void BuildThermoPts(Gdiplus::PointF* pts, int& n,
	                           Gdiplus::REAL ox, Gdiplus::REAL oy,
	                           Gdiplus::REAL D, Gdiplus::REAL S, Gdiplus::REAL total)
	{
		n = 0;
		const Gdiplus::REAL PI = 3.14159265358979323846f;
		const Gdiplus::REAL r = D / 2.0f;
		const Gdiplus::REAL half = S / 2.0f;
		if (r <= 0 || half <= 0 || total <= D) return;
		const Gdiplus::REAL neck = r + (Gdiplus::REAL)sqrt((double)max(0.0f, r * r - half * half));
		const Gdiplus::REAL aL = (Gdiplus::REAL)atan2((double)(neck - r), (double)(-half));
		const Gdiplus::REAL aR = (Gdiplus::REAL)atan2((double)(neck - r), (double)(half));
		Gdiplus::REAL a0 = aL; if (a0 < 0) a0 += 2 * PI;
		Gdiplus::REAL a1 = aR; if (a1 < 0) a1 += 2 * PI;
		while (a1 <= a0) a1 += 2 * PI;
		const int N = 72;
		for (int i = 0; i <= N; ++i) {
			const Gdiplus::REAL a = a0 + (a1 - a0) * (Gdiplus::REAL)i / (Gdiplus::REAL)N;
			pts[n].X = ox + r + r * (Gdiplus::REAL)cos((double)a);
			pts[n].Y = oy + r + r * (Gdiplus::REAL)sin((double)a);
			++n;
		}
		pts[n].X = ox + r + half; pts[n].Y = oy + total - half; ++n;
		for (int i = 1; i <= N; ++i) {
			const Gdiplus::REAL a = PI * (Gdiplus::REAL)i / (Gdiplus::REAL)N;
			pts[n].X = ox + r + half * (Gdiplus::REAL)cos((double)a);
			pts[n].Y = oy + total - half + half * (Gdiplus::REAL)sin((double)a);
			++n;
		}
	}

	void AddThermometerPath(Gdiplus::GraphicsPath& path, Gdiplus::REAL x, Gdiplus::REAL y,
	                        Gdiplus::REAL D, Gdiplus::REAL S, Gdiplus::REAL total,
	                        int expand)
	{
		if (D <= 0.0f || S <= 0.0f) return;
		if (total <= D) {
			path.AddEllipse(Gdiplus::RectF(x, y, D, D));
			path.CloseFigure();
			return;
		}
		




		Gdiplus::PointF pts[2 * 76 + 8];
		int n = 0;
		BuildThermoPts(pts, n, x, y, D, S, total);
		if (n <= 0) return;
		if (expand >= 2) {
			for (int i = 0; i < n; ++i) {
				const Gdiplus::REAL px = pts[i].X - x;
				const Gdiplus::REAL py = pts[i].Y - y;
				if (expand == 2) {
					pts[i].X = x + total - py;   
					pts[i].Y = y + px;
				} else {
					pts[i].X = x + py;           
					pts[i].Y = y + (D - px);
				}
			}
		} else if (expand != 0) {
			for (int i = 0; i < n; ++i) {
				pts[i].Y = y + total - (pts[i].Y - y);   
			}
		}
		path.AddPolygon(pts, n);
	}

	
	void AddBodyPath(Gdiplus::GraphicsPath& path, const Style& s,
	                 Gdiplus::REAL x, Gdiplus::REAL y,
	                 Gdiplus::REAL w, Gdiplus::REAL h, Gdiplus::REAL r)
	{
		if (s.shape == 1) {
			const int exp = s.thermoExpand >= 0
			    ? s.thermoExpand
			    : (s.thermoExpandDown ? 0 : 1);
			AddThermometerPath(path, x, y, (Gdiplus::REAL)s.thermoBall,
			                   (Gdiplus::REAL)s.thermoStem,
			                   (Gdiplus::REAL)s.thermoTotalH, exp);
			return;
		}
		AddRoundRect(path, x, y, w, h, r);
	}

	BOOL InRoundRect(Gdiplus::REAL px, Gdiplus::REAL py, Gdiplus::REAL x, Gdiplus::REAL y,
	                 Gdiplus::REAL w, Gdiplus::REAL h, Gdiplus::REAL r)
	{
		
		if (px < x || px >= x + w || py < y || py >= y + h) {
			return FALSE;
		}
		const Gdiplus::REAL cxL = x + r, cxR = x + w - r, cyT = y + r, cyB = y + h - r;
		Gdiplus::REAL cx = px, cy = py;
		if (px < cxL) cx = cxL; else if (px > cxR) cx = cxR;
		if (py < cyT) cy = cyT; else if (py > cyB) cy = cyB;
		const Gdiplus::REAL dx = px - cx, dy = py - cy;
		return (dx * dx + dy * dy) <= (r * r);
	}

	
	void BoxBlurAlpha(Gdiplus::Bitmap* pBmp, int radius)
	{
		if (pBmp == NULL || radius < 1) {
			return;
		}
		Gdiplus::Rect rcLock(0, 0, pBmp->GetWidth(), pBmp->GetHeight());
		Gdiplus::BitmapData bd;
		if (pBmp->LockBits(&rcLock, Gdiplus::ImageLockModeRead | Gdiplus::ImageLockModeWrite,
		                   PixelFormat32bppPARGB, &bd) != Gdiplus::Ok) {
			return;
		}
		const int w = bd.Width, h = bd.Height;
		if (w <= 0 || h <= 0) {
			pBmp->UnlockBits(&bd);
			return;
		}
		std::vector<BYTE> a((size_t)w * h), t((size_t)w * h);
		for (int y = 0; y < h; ++y) {
			const BYTE* p = (const BYTE*)bd.Scan0 + (size_t)y * bd.Stride;
			for (int x = 0; x < w; ++x) {
				a[(size_t)y * w + x] = p[x * 4 + 3];
			}
		}
		const int win = 2 * radius + 1;
		for (int pass = 0; pass < 3; ++pass) {
			for (int y = 0; y < h; ++y) {
				const BYTE* s = &a[(size_t)y * w];
				BYTE* d = &t[(size_t)y * w];
				int sum = 0;
				for (int i = -radius; i <= radius; ++i) {
					sum += s[max(0, min(w - 1, i))];
				}
				for (int x = 0; x < w; ++x) {
					d[x] = (BYTE)(sum / win);
					sum += s[min(w - 1, x + radius + 1)] - s[max(0, x - radius)];
				}
			}
			for (int x = 0; x < w; ++x) {
				int sum = 0;
				for (int i = -radius; i <= radius; ++i) {
					sum += t[(size_t)max(0, min(h - 1, i)) * w + x];
				}
				for (int y = 0; y < h; ++y) {
					a[(size_t)y * w + x] = (BYTE)(sum / win);
					sum += t[(size_t)min(h - 1, y + radius + 1) * w + x]
					     - t[(size_t)max(0, y - radius) * w + x];
				}
			}
		}
		for (int y = 0; y < h; ++y) {
			BYTE* p = (BYTE*)bd.Scan0 + (size_t)y * bd.Stride;
			for (int x = 0; x < w; ++x) {
				const BYTE al = a[(size_t)y * w + x];
				p[x * 4 + 0] = 0;
				p[x * 4 + 1] = 0;
				p[x * 4 + 2] = 0;
				p[x * 4 + 3] = al;      
			}
		}
		pBmp->UnlockBits(&bd);
	}

	
	void ClearInsideRoundRect(Gdiplus::Bitmap* pBmp, Gdiplus::REAL x, Gdiplus::REAL y,
	                          Gdiplus::REAL w, Gdiplus::REAL h, Gdiplus::REAL r)
	{
		if (pBmp == NULL || w <= 0 || h <= 0) {
			return;
		}
		Gdiplus::Rect rcLock(0, 0, pBmp->GetWidth(), pBmp->GetHeight());
		Gdiplus::BitmapData bd;
		if (pBmp->LockBits(&rcLock, Gdiplus::ImageLockModeRead | Gdiplus::ImageLockModeWrite,
		                   PixelFormat32bppPARGB, &bd) != Gdiplus::Ok) {
			return;
		}
		for (int py = 0; py < bd.Height; ++py) {
			BYTE* pRow = (BYTE*)bd.Scan0 + (size_t)py * bd.Stride;
			for (int px = 0; px < bd.Width; ++px) {
				if (InRoundRect((Gdiplus::REAL)px + 0.5f, (Gdiplus::REAL)py + 0.5f, x, y, w, h, r)) {
					pRow[px * 4 + 0] = 0;
					pRow[px * 4 + 1] = 0;
					pRow[px * 4 + 2] = 0;
					pRow[px * 4 + 3] = 0;
				}
			}
		}
		pBmp->UnlockBits(&bd);
	}

	
	void ClearInsidePath(Gdiplus::Bitmap* pBmp, const Gdiplus::GraphicsPath& path)
	{
		if (pBmp == NULL) {
			return;
		}
		Gdiplus::Graphics g(pBmp);
		g.SetCompositingMode(Gdiplus::CompositingModeSourceCopy);
		Gdiplus::SolidBrush clear(Gdiplus::Color(0, 0, 0, 0));
		g.FillPath(&clear, &path);
	}

	
	void ClearOutsideRect(Gdiplus::Bitmap* pBmp, const CRect& rcKeep)
	{
		if (pBmp == NULL) {
			return;
		}
		Gdiplus::Rect rcLock(0, 0, pBmp->GetWidth(), pBmp->GetHeight());
		Gdiplus::BitmapData bd;
		if (pBmp->LockBits(&rcLock, Gdiplus::ImageLockModeRead | Gdiplus::ImageLockModeWrite,
		                   PixelFormat32bppPARGB, &bd) != Gdiplus::Ok) {
			return;
		}
		for (int py = 0; py < bd.Height; ++py) {
			BYTE* pRow = (BYTE*)bd.Scan0 + (size_t)py * bd.Stride;
			const BOOL bRowIn = (py >= rcKeep.top && py < rcKeep.bottom);
			for (int px = 0; px < bd.Width; ++px) {
				if (!bRowIn || px < rcKeep.left || px >= rcKeep.right) {
					pRow[px * 4 + 3] = 0;
				}
			}
		}
		pBmp->UnlockBits(&bd);
	}

	



	Gdiplus::Bitmap* RenderShadow(int bodyW, int bodyH, const Style& style)
	{
		if (bodyW <= 0 || bodyH <= 0 || style.layerCount <= 0 || style.spread < 0) {
			return NULL;
		}
		const int W = bodyW + 2 * style.spread;
		const int H = bodyH + 2 * style.spread;

		Gdiplus::Bitmap* pFinal = new Gdiplus::Bitmap(W, H, PixelFormat32bppPARGB);
		if (pFinal == NULL) {
			return NULL;
		}
		{
			Gdiplus::Graphics g(pFinal);
			g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
			g.Clear(Gdiplus::Color(0, 0, 0, 0));

			
			for (int i = 0; i < style.layerCount; ++i) {
				const Layer& L = style.layers[i];
				Gdiplus::Bitmap* pLayer = new Gdiplus::Bitmap(W, H, PixelFormat32bppPARGB);
				if (pLayer == NULL) {
					continue;
				}
				{
					Gdiplus::Graphics gl(pLayer);
					gl.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
					gl.Clear(Gdiplus::Color(0, 0, 0, 0));
					Gdiplus::GraphicsPath path;
					AddBodyPath(path, style,
					            (Gdiplus::REAL)style.spread,
					            (Gdiplus::REAL)(style.spread + L.offsetY),
					            (Gdiplus::REAL)bodyW,
					            (Gdiplus::REAL)bodyH,
					            style.radius);
					Gdiplus::SolidBrush br(Gdiplus::Color(L.alpha, 0, 0, 0));
					gl.FillPath(&br, &path);
				}
				BoxBlurAlpha(pLayer, L.blurRadius);
				g.DrawImage(pLayer, 0, 0, W, H);
				delete pLayer;
			}
		}

		if (style.clearInside) {
			
			
			const int inset = style.clearInset;
			if (style.shape == 1) {
				










				const int kInset = 3;
				Gdiplus::GraphicsPath clearPath;
				const Gdiplus::REAL bx = (Gdiplus::REAL)(style.spread + kInset);
				const Gdiplus::REAL by = (Gdiplus::REAL)(style.spread + kInset);
				const int ball = max(1, style.thermoBall - 2 * kInset);
				const int stem = max(1, style.thermoStem - 2 * kInset);
				const int total = max(ball, style.thermoTotalH - 2 * kInset);
				const int exp = style.thermoExpand >= 0
				    ? style.thermoExpand
				    : (style.thermoExpandDown ? 0 : 1);
				AddThermometerPath(clearPath, bx, by,
				                   (Gdiplus::REAL)ball, (Gdiplus::REAL)stem,
				                   (Gdiplus::REAL)total, exp);
				ClearInsidePath(pFinal, clearPath);
			}
			else {
				ClearInsideRoundRect(pFinal,
				                     (Gdiplus::REAL)(style.spread + inset),
				                     (Gdiplus::REAL)(style.spread + inset),
				                     (Gdiplus::REAL)(bodyW - 2 * inset),
				                     (Gdiplus::REAL)(bodyH - 2 * inset),
				                     style.radius);
			}
		}

		if (style.drawRing && style.ringInset > 0) {
			const Gdiplus::REAL rx = (Gdiplus::REAL)style.spread;
			{
				
				Gdiplus::Graphics gr(pFinal);
				gr.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
				Gdiplus::GraphicsPath path;
				AddRoundRect(path, rx, rx, (Gdiplus::REAL)bodyW, (Gdiplus::REAL)bodyH, style.radius);
				Gdiplus::SolidBrush br(style.ringColor);
				gr.FillPath(&br, &path);
			}
			
			const int in = style.ringInset;
			const Gdiplus::REAL rin = style.radius - (Gdiplus::REAL)in;
			ClearInsideRoundRect(pFinal,
			                     rx + (Gdiplus::REAL)in,
			                     rx + (Gdiplus::REAL)in,
			                     (Gdiplus::REAL)(bodyW - 2 * in),
			                     (Gdiplus::REAL)(bodyH - 2 * in),
			                     rin > 0.0f ? rin : 0.0f);
			
			if (style.borderWidth > 0.0f) {
				Gdiplus::Graphics gb(pFinal);
				gb.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
				Gdiplus::GraphicsPath path;
				AddRoundRect(path, rx, rx, (Gdiplus::REAL)bodyW, (Gdiplus::REAL)bodyH, style.radius);
				Gdiplus::Pen pen(style.borderColor, style.borderWidth);
				gb.DrawPath(&pen, &path);
			}
		}
		return pFinal;
	}

	
	HBITMAP CreateDibFromBitmap(Gdiplus::Bitmap* pBmp, int w, int h, void** ppBits)
	{
		if (ppBits != NULL) {
			*ppBits = NULL;
		}
		if (pBmp == NULL || w <= 0 || h <= 0) {
			return NULL;
		}
		HBITMAP hDib = NULL;
		HDC hScreen = ::GetDC(NULL);
		HDC hMem = (hScreen != NULL) ? ::CreateCompatibleDC(hScreen) : NULL;
		if (hMem != NULL) {
			BITMAPINFO bi = { 0 };
			bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
			bi.bmiHeader.biWidth = w;
			bi.bmiHeader.biHeight = -h;          
			bi.bmiHeader.biPlanes = 1;
			bi.bmiHeader.biBitCount = 32;
			bi.bmiHeader.biCompression = BI_RGB;
			void* pBits = NULL;
			hDib = ::CreateDIBSection(hMem, &bi, DIB_RGB_COLORS, &pBits, NULL, 0);
			if (hDib != NULL && pBits != NULL) {
				Gdiplus::BitmapData bd;
				Gdiplus::Rect rcLock(0, 0, w, h);
				if (pBmp->LockBits(&rcLock, Gdiplus::ImageLockModeRead,
				                   PixelFormat32bppPARGB, &bd) == Gdiplus::Ok && bd.Stride > 0) {
					for (int y = 0; y < h; ++y) {
						memcpy((BYTE*)pBits + (size_t)y * w * 4,
						       (BYTE*)bd.Scan0 + (size_t)y * bd.Stride,
						       (size_t)w * 4);
					}
					pBmp->UnlockBits(&bd);
				}
				if (ppBits != NULL) {
					*ppBits = pBits;
				}
			}
			else if (hDib != NULL) {
				::DeleteObject(hDib);
				hDib = NULL;
			}
			::DeleteDC(hMem);
		}
		if (hScreen != NULL) {
			::ReleaseDC(NULL, hScreen);
		}
		return hDib;
	}

	struct CacheKey
	{
		int   w, h;
		float radius;
		int   spread;
		int   layerCount;
		int   offsetY[2];
		int   blurRadius[2];
		int   alpha[2];
		BOOL  clearInside;
		int   clearInset;      
		BOOL  drawRing;
		int   ringARGB;
		int   ringInset;
		int   borderARGB;
		float borderWidth;
		int   shape;           
		int   thermoBall;
		int   thermoStem;
		int   thermoTotalH;
		BOOL  thermoExpandDown;
		int   thermoExpand;

		bool operator<(const CacheKey& o) const
		{
			if (w != o.w) return w < o.w;
			if (h != o.h) return h < o.h;
			if (radius != o.radius) return radius < o.radius;
			if (spread != o.spread) return spread < o.spread;
			if (layerCount != o.layerCount) return layerCount < o.layerCount;
			if (offsetY[0] != o.offsetY[0]) return offsetY[0] < o.offsetY[0];
			if (offsetY[1] != o.offsetY[1]) return offsetY[1] < o.offsetY[1];
			if (blurRadius[0] != o.blurRadius[0]) return blurRadius[0] < o.blurRadius[0];
			if (blurRadius[1] != o.blurRadius[1]) return blurRadius[1] < o.blurRadius[1];
			if (alpha[0] != o.alpha[0]) return alpha[0] < o.alpha[0];
			if (alpha[1] != o.alpha[1]) return alpha[1] < o.alpha[1];
			if (clearInside != o.clearInside) return clearInside < o.clearInside;
			if (clearInset != o.clearInset) return clearInset < o.clearInset;
			if (drawRing != o.drawRing) return drawRing < o.drawRing;
			if (ringARGB != o.ringARGB) return ringARGB < o.ringARGB;
			if (ringInset != o.ringInset) return ringInset < o.ringInset;
			if (borderARGB != o.borderARGB) return borderARGB < o.borderARGB;
			if (borderWidth != o.borderWidth) return borderWidth < o.borderWidth;
			if (shape != o.shape) return shape < o.shape;
			if (thermoBall != o.thermoBall) return thermoBall < o.thermoBall;
			if (thermoStem != o.thermoStem) return thermoStem < o.thermoStem;
			if (thermoTotalH != o.thermoTotalH) return thermoTotalH < o.thermoTotalH;
			if (thermoExpandDown != o.thermoExpandDown) return thermoExpandDown < o.thermoExpandDown;
			return thermoExpand < o.thermoExpand;
		}
	};

	std::map<CacheKey, HBITMAP>& DrawCache()
	{
		static std::map<CacheKey, HBITMAP> s_cache;
		return s_cache;
	}

	CacheKey MakeKey(int w, int h, const Style& s)
	{
		CacheKey k;
		memset(&k, 0, sizeof(k));
		k.w = w;
		k.h = h;
		k.radius = s.radius;
		k.spread = s.spread;
		k.layerCount = s.layerCount;
		k.clearInside = s.clearInside;
		k.clearInset = s.clearInset;
		k.drawRing = s.drawRing;
		k.ringARGB = (int)s.ringColor.GetValue();
		k.ringInset = s.ringInset;
		k.borderARGB = (int)s.borderColor.GetValue();
		k.borderWidth = s.borderWidth;
		k.shape = s.shape;
		k.thermoBall = s.thermoBall;
		k.thermoStem = s.thermoStem;
		k.thermoTotalH = s.thermoTotalH;
		k.thermoExpandDown = s.thermoExpandDown;
		k.thermoExpand = s.thermoExpand;
		for (int i = 0; i < 2 && i < s.layerCount; ++i) {
			k.offsetY[i] = s.layers[i].offsetY;
			k.blurRadius[i] = s.layers[i].blurRadius;
			k.alpha[i] = s.layers[i].alpha;
		}
		return k;
	}

	HBITMAP GetCachedDib(int w, int h, const Style& style)
	{
		const CacheKey key = MakeKey(w, h, style);
		std::map<CacheKey, HBITMAP>& cache = DrawCache();
		std::map<CacheKey, HBITMAP>::iterator it = cache.find(key);
		if (it != cache.end()) {
			return it->second;
		}
		Gdiplus::Bitmap* pBmp = RenderShadow(w, h, style);
		HBITMAP hDib = NULL;
		if (pBmp != NULL) {
			hDib = CreateDibFromBitmap(pBmp, pBmp->GetWidth(), pBmp->GetHeight(), NULL);
			delete pBmp;
		}
		
		if (cache.size() > 32) {
			for (std::map<CacheKey, HBITMAP>::iterator it = cache.begin(); it != cache.end(); ++it) {
				if (it->second != NULL) {
					::DeleteObject(it->second);
				}
			}
			cache.clear();
		}
		cache[key] = hDib;
		return hDib;
	}

	BOOL SameStyle(const Style& a, const Style& b)
	{
if (a.radius != b.radius || a.spread != b.spread ||
		    a.layerCount != b.layerCount || a.clearInside != b.clearInside ||
		    a.clearInset != b.clearInset ||
		    a.drawRing != b.drawRing || a.ringInset != b.ringInset ||
		    a.borderWidth != b.borderWidth ||
		    a.shape != b.shape || a.thermoBall != b.thermoBall ||
		    a.thermoStem != b.thermoStem || a.thermoTotalH != b.thermoTotalH ||
		    a.thermoExpandDown != b.thermoExpandDown ||
		    a.thermoExpand != b.thermoExpand) {
			return FALSE;
		}
		if (a.drawRing &&
		    (a.ringColor.GetValue() != b.ringColor.GetValue() ||
		     a.borderColor.GetValue() != b.borderColor.GetValue())) {
			return FALSE;
		}
		for (int i = 0; i < a.layerCount && i < 2; ++i) {
			if (a.layers[i].offsetY != b.layers[i].offsetY ||
			    a.layers[i].blurRadius != b.layers[i].blurRadius ||
			    a.layers[i].alpha != b.layers[i].alpha) {
				return FALSE;
			}
		}
		return TRUE;
	}

}   






Style BarStyle(float radius, const Gdiplus::Color& bgColor, const Gdiplus::Color& borderColor)
{
	CSkinMgr* pSkin = CSkinMgr::Peek();
	const BOOL bDark = (pSkin != NULL) ? pSkin->IsDarkMode() : FALSE;

	Style s;
	s.radius = radius;
	s.spread = Scaled(12);
	s.layerCount = 2;
	s.clearInside = TRUE;
	s.clearInset = 0;   

	
	s.drawRing = TRUE;
	s.ringColor = bgColor;
	s.ringInset = 2;
	s.borderColor = borderColor;
	s.borderWidth = (float)max(1, Scaled(1));

	
	
	s.layers[0].offsetY = Scaled(2);
	s.layers[0].blurRadius = max(1, Scaled(4));
	s.layers[0].alpha = bDark ? 128 : 46;      

	s.layers[1].offsetY = Scaled(1);
	s.layers[1].blurRadius = max(1, Scaled(1));
	s.layers[1].alpha = bDark ? 89 : 28;       
	return s;
}

Style BarStyleDirect(float radius)
{
	
	
	
	Style s = BarStyle(radius, Gdiplus::Color(0, 0, 0, 0), Gdiplus::Color(0, 0, 0, 0));
	s.drawRing = FALSE;
	





	s.clearInset = 2;
	return s;
}

Style PopupStyle(float radius, int spread)
{
	
	Style s = BarStyleDirect(radius);
	if (spread > 0) {
		s.spread = spread;
	}
	return s;
}

Style HoverStyle(float radius)
{
	CSkinMgr* pSkin = CSkinMgr::Peek();
	const BOOL bDark = (pSkin != NULL) ? pSkin->IsDarkMode() : FALSE;

	Style s;
	s.radius = radius;
	s.spread = Scaled(10);
	s.layerCount = 1;
	s.clearInside = FALSE;
	s.clearInset = 0;
	s.layers[0].offsetY = Scaled(2);
	s.layers[0].blurRadius = max(1, Scaled(3));
	s.layers[0].alpha = bDark ? 46 : 26;       
	return s;
}

Style LegacyFloatBarStyle(float radius)
{
	Style s;
	s.radius = radius;
	s.spread = 22;                             
	s.layerCount = 1;
	s.clearInside = TRUE;
	s.clearInset = 1;   
	s.layers[0].offsetY = 0;
	s.layers[0].blurRadius = 5;
	s.layers[0].alpha = 75;
	return s;
}






void Draw(Gdiplus::Graphics& g, const CRect& rcBody, const Style& style)
{
	const int w = rcBody.Width();
	const int h = rcBody.Height();
	if (w <= 0 || h <= 0 || style.layerCount <= 0) {
		return;
	}
	HBITMAP hDib = GetCachedDib(w, h, style);
	if (hDib == NULL) {
		return;
	}
	HDC hdc = g.GetHDC();
	if (hdc == NULL) {
		return;
	}
	const int W = w + 2 * style.spread;
	const int H = h + 2 * style.spread;
	HDC hMem = ::CreateCompatibleDC(hdc);
	if (hMem != NULL) {
		HGDIOBJ hOld = ::SelectObject(hMem, hDib);
		BLENDFUNCTION bf = { AC_SRC_OVER, 0, 255, AC_SRC_ALPHA };
		::AlphaBlend(hdc,
		             rcBody.left - style.spread,
		             rcBody.top - style.spread,
		             W, H,
		             hMem, 0, 0, W, H,
		             bf);
		::SelectObject(hMem, hOld);
		::DeleteDC(hMem);
	}
	g.ReleaseHDC(hdc);
}






CShadowWnd::CShadowWnd()
	: m_hWnd(NULL), m_hOwner(NULL), m_hBar(NULL), m_bTopmost(FALSE), m_bAppForeground(TRUE)
	, m_pBmp(NULL), m_hDib(NULL), m_pDibBits(NULL)
	, m_bLastVisible(FALSE), m_bHasClip(FALSE), m_bHasClipScreen(FALSE)
{
	m_sz.cx = m_sz.cy = 0;
	m_rcLast.SetRectEmpty();
	m_rcClipLast.SetRectEmpty();
	m_rcClipScreenLast.SetRectEmpty();
	Live().push_back(this);
}

CShadowWnd::~CShadowWnd()
{
	std::vector<CShadowWnd*>& live = Live();
	for (size_t i = 0; i < live.size(); ++i) {
		if (live[i] == this) {
			live.erase(live.begin() + i);
			break;
		}
	}
	Dismiss();
}

BOOL CShadowWnd::EnsureCreated(CWnd* pOwner)
{
	if (m_hWnd != NULL) {
		return TRUE;
	}
	if (pOwner == NULL || pOwner->GetSafeHwnd() == NULL) {
		return FALSE;
	}
	m_hOwner = pOwner->GetSafeHwnd();
	LPCTSTR pszClass = AfxRegisterWndClass(CS_HREDRAW | CS_VREDRAW,
	                                        ::LoadCursor(NULL, IDC_ARROW), NULL, NULL);
	
	
	m_hWnd = ::CreateWindowEx(WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW
	                          | WS_EX_NOACTIVATE,
	                          pszClass, _T(""), WS_POPUP,
	                          0, 0, 0, 0, m_hOwner, NULL,
	                          AfxGetInstanceHandle(), NULL);
	return (m_hWnd != NULL);
}

void CShadowWnd::ResetBitmap()
{
	if (m_pBmp != NULL) {
		delete m_pBmp;
		m_pBmp = NULL;
	}
	if (m_hDib != NULL) {
		::DeleteObject(m_hDib);
		m_hDib = NULL;
		m_pDibBits = NULL;
	}
}

void CShadowWnd::Dismiss()
{
	ResetBitmap();
	if (m_hWnd != NULL) {
		if (::IsWindow(m_hWnd)) {
			::DestroyWindow(m_hWnd);
		}
		m_hWnd = NULL;
	}
	m_sz.cx = m_sz.cy = 0;
	m_rcLast.SetRectEmpty();
	m_bLastVisible = FALSE;
	m_bTopmost = FALSE;
	m_bHasClip = FALSE;
	m_rcClipLast.SetRectEmpty();
}

void CShadowWnd::SetStyle(const Style& style)
{
	if (SameStyle(m_style, style)) {
		return;
	}
	m_style = style;
	ResetBitmap();          
}

void CShadowWnd::SetBarWindow(HWND hBar)
{
	m_hBar = hBar;
}

void CShadowWnd::SyncOwnerVisibility(BOOL bAllowHide)
{
	if (m_hWnd == NULL || m_hBar == NULL) {
		return;
	}
	
	if (!::IsWindow(m_hBar) || !::IsWindowVisible(m_hBar)) {
		if (bAllowHide && m_bLastVisible) {
			ForceOff();
			m_bLastVisible = FALSE;
		}
		return;
	}
	CMainFrame* pFrame = (CMainFrame*)AfxGetMainWnd();

	






	{
		CWnd* pBar = CWnd::FromHandle(m_hBar);
		CWnd* pParent = (pBar != NULL) ? pBar->GetParent() : NULL;
		CWnd* pTop = (pParent != NULL) ? pParent->GetParentFrame() : NULL;
		if (pTop != NULL && pTop->IsKindOf(RUNTIME_CLASS(CMDIChildWnd))) {
			CFrameWnd* pActiveChild = (pFrame != NULL) ? pFrame->GetActiveFrame() : NULL;
			if (pActiveChild != NULL && pTop != pActiveChild) {
				if (bAllowHide && m_bLastVisible) {
					ForceOff();
					m_bLastVisible = FALSE;
				}
				return;
			}
		}
	}

	
	
	if (pFrame != NULL && !pFrame->IsDocViewShown()) {
		if (bAllowHide && m_bLastVisible) {
			ForceOff();
			m_bLastVisible = FALSE;
		}
		return;
	}
	
	if (!m_bLastVisible && !m_rcLast.IsRectEmpty()) {
		Follow(m_rcLast, TRUE, m_bHasClipScreen ? &m_rcClipScreenLast : NULL);
	}
}

void CShadowWnd::ForceOff()
{
	if (m_hWnd == NULL) {
		return;
	}
	if (::IsWindowVisible(m_hWnd)) {
		::ShowWindow(m_hWnd, SW_HIDE);
	}
	
	
	
}

void CShadowWnd::EnsureAboveOwner()
{
	if (m_hWnd == NULL || m_hOwner == NULL || !::IsWindow(m_hOwner)) {
		return;
	}
	if (!m_bAppForeground || !g_bAppForeground) {
		ForceOff();
		return;
	}
	if (!m_bTopmost) {
		::SetWindowPos(m_hWnd, HWND_TOPMOST, 0, 0, 0, 0,
		               SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
		m_bTopmost = TRUE;
	}
	if (!::IsWindowVisible(m_hWnd)) {
		::ShowWindow(m_hWnd, SW_SHOWNOACTIVATE);
	}
}

void CShadowWnd::SetAppForeground(BOOL b)
{
	m_bAppForeground = b;
	if (b) {
		EnsureAboveOwner();
	}
	else {
		ForceOff();
	}
}

void CShadowWnd::Rebuild(int w, int h)
{
	ResetBitmap();
	m_sz.cx = w;
	m_sz.cy = h;

	const int bodyW = w - 2 * m_style.spread;
	const int bodyH = h - 2 * m_style.spread;
	if (bodyW <= 0 || bodyH <= 0) {
		return;
	}
	Gdiplus::Bitmap* pBmp = RenderShadow(bodyW, bodyH, m_style);
	if (pBmp == NULL) {
		return;
	}
	if (m_bHasClip) {
		ClearOutsideRect(pBmp, m_rcClipLast);
	}
	m_pBmp = pBmp;
	m_hDib = CreateDibFromBitmap(pBmp, w, h, &m_pDibBits);
}

void CShadowWnd::Follow(const CRect& rcBarScreen, BOOL bVisible, const CRect* pClipScreen)
{
	if (m_hWnd == NULL) {
		return;
	}
	






	if (bVisible && m_hBar != NULL) {
		CMainFrame* pFrame = (CMainFrame*)AfxGetMainWnd();

		
		if (pFrame != NULL && !pFrame->IsDocViewShown()) {
			bVisible = FALSE;
		}

		
		
		
		if (bVisible) {
			CWnd* pBar = CWnd::FromHandle(m_hBar);
			CWnd* pParent = (pBar != NULL) ? pBar->GetParent() : NULL;
			CWnd* pFrameOfBar = (pParent != NULL) ? pParent->GetParentFrame() : NULL;
			if (pFrameOfBar != NULL && pFrameOfBar->IsKindOf(RUNTIME_CLASS(CMDIChildWnd))) {
				CFrameWnd* pActive = (pFrame != NULL) ? pFrame->GetActiveFrame() : NULL;
				if (pActive != NULL && pFrameOfBar != pActive) {
					bVisible = FALSE;
				}
			}
		}
	}
	if (!bVisible) {
		
		
		if (!rcBarScreen.IsRectEmpty()) {
			m_rcLast = rcBarScreen;
			m_bHasClipScreen = (pClipScreen != NULL);
			if (pClipScreen != NULL) {
				m_rcClipScreenLast = *pClipScreen;
			}
		}
		if (m_bLastVisible) {
			::ShowWindow(m_hWnd, SW_HIDE);
			m_bLastVisible = FALSE;
		}
		return;
	}

	const int w = rcBarScreen.Width() + 2 * m_style.spread;
	const int h = rcBarScreen.Height() + 2 * m_style.spread;
	if (w <= 0 || h <= 0) {
		if (m_bLastVisible) {
			::ShowWindow(m_hWnd, SW_HIDE);
			m_bLastVisible = FALSE;
		}
		return;
	}

	
	const BOOL bHasClip = (pClipScreen != NULL);
	CRect rcClipLocal(0, 0, 0, 0);
	if (bHasClip) {
		rcClipLocal = *pClipScreen;
		rcClipLocal.OffsetRect(-(rcBarScreen.left - m_style.spread),
		                       -(rcBarScreen.top - m_style.spread));
		m_bHasClipScreen = TRUE;
		m_rcClipScreenLast = *pClipScreen;
	}
	else {
		m_bHasClipScreen = FALSE;
	}
	const BOOL bClipChanged = (m_bHasClip != bHasClip) ||
	                          (bHasClip && m_rcClipLast != rcClipLocal);

	BOOL bRebuilt = FALSE;
	if (m_pBmp == NULL || m_sz.cx != w || m_sz.cy != h || bClipChanged) {
		m_bHasClip = bHasClip;
		m_rcClipLast = rcClipLocal;
		Rebuild(w, h);
		bRebuilt = TRUE;
	}

	if (m_hDib == NULL || m_pDibBits == NULL) {
		return;
	}
	if (!bRebuilt && m_bLastVisible && m_rcLast == rcBarScreen && !bClipChanged) {
		return;   
	}

	
	HDC hScreen = ::GetDC(NULL);
	HDC hMem = ::CreateCompatibleDC(hScreen);
	HGDIOBJ hOld = ::SelectObject(hMem, m_hDib);

	POINT ptDst = { rcBarScreen.left - m_style.spread, rcBarScreen.top - m_style.spread };
	POINT ptSrc = { 0, 0 };
	SIZE sz = { w, h };
	BLENDFUNCTION bf = { AC_SRC_OVER, 0, 255, AC_SRC_ALPHA };
	::UpdateLayeredWindow(m_hWnd, hScreen, &ptDst, &sz, hMem, &ptSrc, 0, &bf, ULW_ALPHA);

	::SelectObject(hMem, hOld);
	::DeleteDC(hMem);
	::ReleaseDC(NULL, hScreen);

	m_rcLast = rcBarScreen;
	m_bLastVisible = TRUE;
	EnsureAboveOwner();
}

void SetAppForeground(BOOL b)
{
	g_bAppForeground = b;
	std::vector<CShadowWnd*>& live = Live();
	for (size_t i = 0; i < live.size(); ++i) {
		if (b) {
			
			live[i]->SyncOwnerVisibility();
		}
		else {
			live[i]->ForceOff();
		}
	}
}

void Tick(BOOL bForce)
{
	
	static DWORD s_last = 0;
	const DWORD now = ::GetTickCount();
	if (!bForce && (now - s_last) < 120) {
		return;
	}
	s_last = now;
	std::vector<CShadowWnd*>& live = Live();
	
	for (size_t i = 0; i < live.size(); ++i) {
		live[i]->SyncOwnerVisibility(FALSE);
	}
	for (size_t i = 0; i < live.size(); ++i) {
		live[i]->SyncOwnerVisibility(TRUE);
	}
}

BOOL IsBarInActiveDoc(HWND hBar)
{
	if (hBar == NULL || !::IsWindow(hBar)) {
		return FALSE;
	}
	CWnd* pBar = CWnd::FromHandle(hBar);
	CWnd* pParent = (pBar != NULL) ? pBar->GetParent() : NULL;
	CWnd* pFrameOfBar = (pParent != NULL) ? pParent->GetParentFrame() : NULL;
	if (pFrameOfBar == NULL || !pFrameOfBar->IsKindOf(RUNTIME_CLASS(CMDIChildWnd))) {
		return TRUE;   
	}
	CMainFrame* pMain = (CMainFrame*)AfxGetMainWnd();
	CFrameWnd* pActive = (pMain != NULL) ? pMain->GetActiveFrame() : NULL;
	return (pActive == NULL || pFrameOfBar == pActive);
}

CShadowWnd* SharedShadow(int role)
{
	if (role < 0 || role >= ShadowRole_Count) {
		return NULL;
	}
	static CShadowWnd* s_shadows[ShadowRole_Count] = { NULL };
	if (s_shadows[role] == NULL) {
		s_shadows[role] = new CShadowWnd();
	}
	return s_shadows[role];
}






namespace
{
	struct ViewBarEntry
	{
		HWND  hBar;
		HWND  hView;
		ViewBarShadowStyle style;
		float radius;
		
		int   shape;
		int   thermoBall;
		int   thermoStem;
		int   thermoTotalH;
		BOOL  thermoExpandDown;
		int   thermoExpand;
		CRect rcLast;      
	};

	std::vector<ViewBarEntry>& ViewBars()
	{
		static std::vector<ViewBarEntry> s_bars;
		return s_bars;
	}

	
	void RegisterEntry(HWND hView, HWND hBar, ViewBarShadowStyle style, float radius,
	                   int shape, int ball, int stem, int totalH, BOOL expandDown,
	                   int expand)
	{
		std::vector<ViewBarEntry>& bars = ViewBars();
		for (size_t i = 0; i < bars.size(); ++i) {
			if (bars[i].hBar == hBar) {
				bars[i].hView = hView;
				bars[i].style = style;
				bars[i].radius = radius;
				bars[i].shape = shape;
				bars[i].thermoBall = ball;
				bars[i].thermoStem = stem;
				bars[i].thermoTotalH = totalH;
				bars[i].thermoExpandDown = expandDown;
				bars[i].thermoExpand = expand;
				return;
			}
		}
		ViewBarEntry e;
		e.hBar = hBar;
		e.hView = hView;
		e.style = style;
		e.radius = radius;
		e.shape = shape;
		e.thermoBall = ball;
		e.thermoStem = stem;
		e.thermoTotalH = totalH;
		e.thermoExpandDown = expandDown;
		e.thermoExpand = expand;
		e.rcLast.SetRectEmpty();   
		bars.push_back(e);
	}

	std::vector<HWND>& ViewHosts()
	{
		static std::vector<HWND> s_hosts;
		return s_hosts;
	}

	Style StyleFor(ViewBarShadowStyle style, float radius)
	{
		return (style == ViewBarShadowStyle_Float)
			? LegacyFloatBarStyle(radius)
			: BarStyleDirect(radius);
	}

	
	BOOL ScreenToHostClient(HWND hView, CRect& rc)
	{
		if (hView == NULL || !::IsWindow(hView)) {
			return FALSE;
		}
		::MapWindowPoints(NULL, hView, (LPPOINT)&rc, 2);
		return TRUE;
	}
}


void RegisterViewShadowHost(HWND hView)
{
	if (hView == NULL) {
		return;
	}
	std::vector<HWND>& hosts = ViewHosts();
	for (size_t i = 0; i < hosts.size(); ++i) {
		if (hosts[i] == hView) {
			return;
		}
	}
	hosts.push_back(hView);
}

void UnregisterViewShadowHost(HWND hView)
{
	std::vector<HWND>& hosts = ViewHosts();
	for (size_t i = 0; i < hosts.size(); ++i) {
		if (hosts[i] == hView) {
			hosts.erase(hosts.begin() + i);
			break;
		}
	}
	
	std::vector<ViewBarEntry>& bars = ViewBars();
	for (size_t i = 0; i < bars.size(); ) {
		if (bars[i].hView == hView) {
			bars.erase(bars.begin() + i);
		}
		else {
			++i;
		}
	}
}

BOOL IsViewShadowHost(HWND hView)
{
	if (hView == NULL || !::IsWindow(hView)) {
		return FALSE;
	}
	std::vector<HWND>& hosts = ViewHosts();
	for (size_t i = 0; i < hosts.size(); ++i) {
		if (hosts[i] == hView) {
			return TRUE;
		}
	}
	return FALSE;
}

void RegisterViewBarShadow(HWND hView, HWND hBar, ViewBarShadowStyle style, float radius)
{
	if (hView == NULL || hBar == NULL) {
		return;
	}
	RegisterEntry(hView, hBar, style, radius, 0, 0, 0, 0, TRUE, -1);
	UpdateViewBarShadow(hBar, FALSE);
}

void RegisterViewBarShadowShape(HWND hView, HWND hBar, ViewBarShadowStyle style,
                                int ballDiameter, int stemWidth, int totalHeight,
                                BOOL expandDown, int expand)
{
	if (hView == NULL || hBar == NULL) {
		return;
	}
	if (ballDiameter <= 0 || stemWidth <= 0) {
		RegisterViewBarShadow(hView, hBar, style, 5.0f);
		return;
	}
	RegisterEntry(hView, hBar, style, 5.0f, 1, ballDiameter, stemWidth,
	              totalHeight > 0 ? totalHeight : ballDiameter, expandDown, expand);
	UpdateViewBarShadow(hBar, FALSE);
}

void UnregisterViewBarShadow(HWND hBar)
{
	if (hBar == NULL) {
		return;
	}
	std::vector<ViewBarEntry>& bars = ViewBars();
	for (size_t i = 0; i < bars.size(); ++i) {
		if (bars[i].hBar != hBar) {
			continue;
		}
		
		if (!bars[i].rcLast.IsRectEmpty()) {
			CRect rcInv = bars[i].rcLast;
			const int nPad = StyleFor(bars[i].style, bars[i].radius).spread + 2;
			rcInv.InflateRect(nPad, nPad);
			if (ScreenToHostClient(bars[i].hView, rcInv)) {
				::InvalidateRect(bars[i].hView, &rcInv, FALSE);
			}
		}
		bars.erase(bars.begin() + i);
		return;
	}
}

void UpdateViewBarShadow(HWND hBar, BOOL bImmediate)
{
	if (hBar == NULL) {
		return;
	}
	std::vector<ViewBarEntry>& bars = ViewBars();
	for (size_t i = 0; i < bars.size(); ++i) {
		if (bars[i].hBar != hBar) {
			continue;
		}
		ViewBarEntry& e = bars[i];

		CRect rcNew(0, 0, 0, 0);
		if (::IsWindow(hBar) && ::IsWindow(e.hView) && ::IsWindowVisible(hBar)) {
			::GetWindowRect(hBar, &rcNew);
		}

		
		
		if (rcNew == e.rcLast) {
			return;
		}
		CRect rcInv;
		rcInv.UnionRect(&e.rcLast, &rcNew);
		if (!rcInv.IsRectEmpty()) {
			const int nPad = StyleFor(e.style, e.radius).spread + 2;
			rcInv.InflateRect(nPad, nPad);
			if (ScreenToHostClient(e.hView, rcInv)) {
				::InvalidateRect(e.hView, &rcInv, FALSE);
				if (bImmediate) {
					
					::UpdateWindow(e.hView);
				}
			}
		}
		e.rcLast = rcNew;
		return;
	}
}

void DrawViewBarShadows(Gdiplus::Graphics& g, HWND hView)
{
	if (hView == NULL) {
		return;
	}
	std::vector<ViewBarEntry>& bars = ViewBars();
	for (size_t i = 0; i < bars.size(); ) {
		ViewBarEntry& e = bars[i];
		if (!::IsWindow(e.hBar) || !::IsWindow(e.hView)) {
			bars.erase(bars.begin() + i);
			continue;
		}
		if (e.hView == hView && ::IsWindowVisible(e.hBar)) {
			CRect rc;
			::GetWindowRect(e.hBar, &rc);
			if (ScreenToHostClient(hView, rc)) {
				Style s = StyleFor(e.style, e.radius);
				if (e.shape == 1) {
					s.shape = 1;
					s.thermoBall = e.thermoBall;
					s.thermoStem = e.thermoStem;
					s.thermoTotalH = e.thermoTotalH;
					s.thermoExpandDown = e.thermoExpandDown;
					s.thermoExpand = e.thermoExpand;
					




					int cw = e.thermoBall;
					int ch = e.thermoBall;
					if (e.thermoTotalH > e.thermoBall) {
						if (e.thermoExpand == 2 || e.thermoExpand == 3) {
							cw = e.thermoTotalH;   
							ch = e.thermoBall;
						}
						else {
							cw = e.thermoBall;     
							ch = e.thermoTotalH;
						}
					}
					rc.right = rc.left + cw;
					rc.bottom = rc.top + ch;
				}
				Draw(g, rc, s);
			}
		}
		++i;
	}
}

}   
