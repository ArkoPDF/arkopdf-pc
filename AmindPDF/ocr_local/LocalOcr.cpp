






#include "pch.h"

#include "LocalOcr.h"
#include "WinOcrEngine.h"
#include "arkopdf/Progress.h"
#include "../ExternalModule/json/include/json/json.h"
#include <cstdio>
#include <winhttp.h>
#pragma comment(lib, "winhttp.lib")

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <cwchar>
#include <vector>

#include <gdiplus.h>
#pragma comment(lib, "gdiplus.lib")


#ifdef min
#undef min
#endif
#ifdef max
#undef max
#endif



BOOL AmdLoadLicenseToken(unsigned char* pBuf, UINT nCap, UINT& nLen);

namespace ocr {



enum
{
	kOcrAuto = 0,
	kOcrWindows = 1,
	kOcrPaddle = 2,
	kOcrCloud = 3
};

namespace {

const float kDpi = 250.f;


float RenderDpi()
{
	static float s_dpi = 0.f;
	if (s_dpi <= 0.f) {
		s_dpi = kDpi;
		if (const char* p = std::getenv("OCR_DPI")) {
			const float d = (float)atof(p);
			if (d >= 72.f && d <= 1200.f)
				s_dpi = d;
		}
	}
	return s_dpi;
}

struct Affine
{
	float a = 1.f, b = 0.f, c = 0.f, d = 1.f, e = 0.f, f = 0.f;
};

CStringA Utf8(const CString& cs)
{
	CStringA out;
	if (cs.IsEmpty())
		return out;
	int n = WideCharToMultiByte(CP_UTF8, 0, cs, cs.GetLength(), NULL, 0, NULL, NULL);
	if (n <= 0)
		return out;
	WideCharToMultiByte(CP_UTF8, 0, cs, cs.GetLength(), out.GetBuffer(n), n, NULL, NULL);
	out.ReleaseBuffer(n);
	return out;
}

bool Invert(const Affine& m, Affine& out)
{
	const float det = m.a * m.d - m.b * m.c;
	if (fabsf(det) < 1e-9f)
		return false;
	const float id = 1.f / det;
	out.a = m.d * id;
	out.b = -m.b * id;
	out.c = -m.c * id;
	out.d = m.a * id;
	out.e = (m.c * m.f - m.d * m.e) * id;
	out.f = (m.b * m.e - m.a * m.f) * id;
	return true;
}

void Map(const Affine& m, float x, float y, float& ox, float& oy)
{
	ox = m.a * x + m.c * y + m.e;
	oy = m.b * x + m.d * y + m.f;
}





IPDF_Font* PickScriptFont(IPDF_Document* doc, const std::wstring& tag)
{
	if (!tag.empty()) {
		const wchar_t* t = tag.c_str();
		auto starts = [t](const wchar_t* p) { return wcsncmp(t, p, wcslen(p)) == 0; };

		LOGFONTW lf = {};
		lf.lfHeight = -1000;
		lf.lfWeight = FW_NORMAL;

		if (starts(L"zh")) {
			const bool traditional = (wcsstr(t, L"Hant") != NULL) || (wcsstr(t, L"TW") != NULL) ||
			                         (wcsstr(t, L"HK") != NULL) || (wcsstr(t, L"MO") != NULL);
			lf.lfCharSet = traditional ? CHINESEBIG5_CHARSET : GB2312_CHARSET;
			lstrcpyW(lf.lfFaceName, traditional ? L"MingLiU" : L"SimSun");
			return doc->AddWinFont(&lf, 0, TRUE);
		}
		if (starts(L"ja")) {
			lf.lfCharSet = SHIFTJIS_CHARSET;
			lstrcpyW(lf.lfFaceName, L"MS Gothic");
			return doc->AddWinFont(&lf, 0, TRUE);
		}
		if (starts(L"ko")) {
			lf.lfCharSet = HANGUL_CHARSET;
			lstrcpyW(lf.lfFaceName, L"Malgun Gothic");
			return doc->AddWinFont(&lf, 0, TRUE);
		}
	}
	return doc->AddStdFont("Helvetica", PDF_ENCODING_WINANSI);
}




IPDF_Font* PickLatinFont(IPDF_Document* doc, const std::wstring& tag, bool serif, bool bold)
{
	const wchar_t* t = tag.empty() ? L"en" : tag.c_str();
	if (wcsncmp(t, L"en", 2) == 0) {
		if (serif)
			return doc->AddStdFont(bold ? "Times-Bold" : "Times-Roman", PDF_ENCODING_WINANSI);
		return doc->AddStdFont(bold ? "Helvetica-Bold" : "Helvetica", PDF_ENCODING_WINANSI);
	}

	
	
	LOGFONTW lf = {};
	lf.lfHeight = -1000;
	lf.lfWeight = bold ? FW_BOLD : FW_NORMAL;
	lf.lfCharSet = DEFAULT_CHARSET;
	lstrcpyW(lf.lfFaceName, serif ? L"Times New Roman" : L"Arial");
	return doc->AddWinFont(&lf, 0, TRUE);
}




bool HasCjk(const std::wstring& text)
{
    for (size_t i = 0; i < text.size(); ++i) {
        const wchar_t c = text[i];
        if ((c >= 0x2E80 && c <= 0x9FFF) || (c >= 0xF900 && c <= 0xFAFF) ||
            (c >= 0xFF00 && c <= 0xFFEF))
            return true;
    }
    return false;
}



bool HasLowerAscender(const std::wstring& text)
{
    static const wchar_t* kAsc = L"bdfhklt";
    for (size_t i = 0; i < text.size(); ++i) {
        const wchar_t c = text[i];
        if (c < 128 && wcschr(kAsc, c))
            return true;
    }
    return false;
}

bool HasCapOrDigit(const std::wstring& text)
{
    for (size_t i = 0; i < text.size(); ++i) {
        const wchar_t c = text[i];
        if (c < 128 && ((c >= L'A' && c <= L'Z') || (c >= L'0' && c <= L'9')))
            return true;
    }
    return false;
}





bool IsBlank(wchar_t c)
{
    return c == L' ' || c == L'	' || c == L' ';
}

float DescenderFraction(const std::wstring& text)
{
    float frac = 0.f;
    for (size_t i = 0; i < text.size(); ++i) {
        const wchar_t c = text[i];
        if (c >= 128)
            continue;
        if (wcschr(L"gjpqy", c))
            frac = std::max(frac, 0.20f);
        else if (c == L'Q' || c == L'J')
            frac = std::max(frac, 0.14f);
        else if (wcschr(L"()[]{}|\\/", c))
            frac = std::max(frac, 0.18f);
        else if (c == L',' || c == L';')
            frac = std::max(frac, 0.10f);
    }
    return frac;
}





float InkRatioFor(const std::wstring& text)
{
    if (HasCjk(text))
        return 0.88f;
    const float top = HasLowerAscender(text) ? 0.73f
                    : (HasCapOrDigit(text) ? 0.68f : 0.52f);
    const float desc = DescenderFraction(text);
    
    
    return desc > 0.f ? (top + desc + 0.04f) : top;
}


unsigned int SampleBackground(const uint8_t* pixels, int width, int height, int pitch,
                              const OcrLine& line)
{
	if (!pixels)
		return 0xFFFFFFFF;

	int x0 = (int)line.x - 3;
	int y0 = (int)line.y - 3;
	int x1 = (int)(line.x + line.w) + 3;
	int y1 = (int)(line.y + line.h) + 3;
	x0 = std::max(0, x0);
	y0 = std::max(0, y0);
	x1 = std::min(width - 1, x1);
	y1 = std::min(height - 1, y1);

	std::vector<int> rs, gs, bs;
	rs.reserve(256); gs.reserve(256); bs.reserve(256);

	const int step = 2;
	for (int y = y0; y <= y1; y += step) {
		for (int x = x0; x <= x1; x += step) {
			const bool inside = (x > x0 + 3 && x < x1 - 3 && y > y0 + 3 && y < y1 - 3);
			if (inside)
				continue;
			const uint8_t* p = pixels + (size_t)y * pitch + (size_t)x * 4;
			bs.push_back(p[0]);
			gs.push_back(p[1]);
			rs.push_back(p[2]);
		}
	}
	if (rs.empty())
		return 0xFFFFFFFF;

	std::sort(rs.begin(), rs.end());
	std::sort(gs.begin(), gs.end());
	std::sort(bs.begin(), bs.end());
	const size_t mid = rs.size() / 2;
	return 0xFF000000u | ((unsigned)rs[mid] << 16) | ((unsigned)gs[mid] << 8) | (unsigned)bs[mid];
}






float SerifScore(const uint8_t* pixels, int width, int height, int pitch,
                 float fx, float fy, float fw, float fh)
{
	int x0 = (int)fx, y0 = (int)fy;
	int x1 = (int)(fx + fw + 0.5f), y1 = (int)(fy + fh + 0.5f);
	x0 = std::max(0, x0); y0 = std::max(0, y0);
	x1 = std::min(width, x1); y1 = std::min(height, y1);
	const int W = x1 - x0, H = y1 - y0;
	if (W <= 4 || H <= 6)
		return 0.f;

	auto dark = [&](int x, int y) {
		const uint8_t* p = pixels + (size_t)(y0 + y) * pitch + (size_t)(x0 + x) * 4;
		return (p[0] + p[1] + p[2]) < 3 * 160;
	};
	auto runWidth = [&](int x, int y) {
		if (y < 0 || y >= H || !dark(x, y))
			return 0;
		int a = x, b = x;
		while (a > 0 && dark(a - 1, y)) --a;
		while (b < W - 1 && dark(b + 1, y)) ++b;
		return b - a + 1;
	};

	std::vector<float> ratios;
	const int dy = std::max(2, (int)(H * 0.12f));
	for (int x = 1; x < W - 1; x += 2) {
		int top = -1, bottom = -1, count = 0;
		for (int y = 0; y < H; ++y) {
			if (dark(x, y)) {
				if (top < 0) top = y;
				bottom = y;
				++count;
			}
		}
		
		
		if (top < 0 || count < (int)(H * 0.45f))
			continue;
		const int wb = runWidth(x, bottom - 1);
		const int wm = runWidth(x, bottom - dy);
		if (wb > 0 && wm > 0)
			ratios.push_back((float)wb / (float)wm);
	}
	if (ratios.empty())
		return 0.f;
	std::sort(ratios.begin(), ratios.end());
	return ratios[ratios.size() / 2];
}







float BoldScore(const uint8_t* pixels, int width, int height, int pitch,
                float fx, float fy, float fw, float fh, float emPx)
{
	int x0 = (int)fx, y0 = (int)fy;
	int x1 = (int)(fx + fw + 0.5f), y1 = (int)(fy + fh + 0.5f);
	x0 = std::max(0, x0); y0 = std::max(0, y0);
	x1 = std::min(width, x1); y1 = std::min(height, y1);
	const int W = x1 - x0, H = y1 - y0;
	if (W <= 4 || H <= 6 || emPx <= 0.f)
		return 0.f;

	auto gray = [&](int x, int y) {
		const uint8_t* p = pixels + (size_t)(y0 + y) * pitch + (size_t)(x0 + x) * 4;
		return (int)((p[0] + p[1] + p[2]) / 3);
	};
	auto inked = [&](int x, int y) { return gray(x, y) < 200; };

	std::vector<float> widths;
	for (int x = 0; x < W; ++x) {
		
		int bestStart = 0, bestLen = 0;
		int runStart = -1;
		for (int y = 0; y < H; ++y) {
			if (inked(x, y)) {
				if (runStart < 0)
					runStart = y;
			} else if (runStart >= 0) {
				if (y - runStart > bestLen) {
					bestLen = y - runStart;
					bestStart = runStart;
				}
				runStart = -1;
			}
		}
		if (runStart >= 0 && H - runStart > bestLen) {
			bestLen = H - runStart;
			bestStart = runStart;
		}
		
		if ((float)bestLen < emPx * 0.5f)
			continue;
		for (int k = 0; k < 2; ++k) {
			const float frac = k ? 0.60f : 0.35f;
			const int yy = bestStart + (int)(bestLen * frac);
			if (!inked(x, yy))
				continue;
			int lo = x, hi = x;
			while (lo > 0 && inked(lo - 1, yy)) --lo;
			while (hi < W - 1 && inked(hi + 1, yy)) ++hi;
			float mass = 0.f;
			for (int xx = lo; xx <= hi; ++xx)
				mass += (255.f - (float)gray(xx, yy)) / 255.f;
			widths.push_back(mass);
		}
	}
	if (widths.empty())
		return 0.f;
	std::sort(widths.begin(), widths.end());
	return widths[widths.size() / 2] / emPx;
}




float BoldScoreLine(const uint8_t* pixels, int width, int height, int pitch,
                    const OcrLine& line, float emPx)
{
	std::vector<float> vals;
	for (size_t i = 0; i < line.words.size(); ++i) {
		const OcrWord& w = line.words[i];
		int letters = 0;
		for (size_t k = 0; k < w.text.size(); ++k) {
			const wchar_t c = w.text[k];
			if ((c >= L'A' && c <= L'Z') || (c >= L'a' && c <= L'z'))
				++letters;
		}
		if (letters < 3)
			continue;
		const float v = BoldScore(pixels, width, height, pitch,
		                          w.x, w.y, w.w, w.h, emPx);
		if (v > 0.f)
			vals.push_back(v);
	}
	if (vals.empty())
		return BoldScore(pixels, width, height, pitch,
		                 line.x, line.y, line.w, line.h, emPx);
	std::sort(vals.begin(), vals.end());
	return vals[(vals.size() - 1) / 2];
}







void ComputeLineSizes(const std::vector<OcrLine>& lines, float pxPerUnit,
                      std::vector<float>& out, std::vector<int>& groupOf)
{
	const int n = (int)lines.size();
	out.assign((size_t)n, 0.f);
	groupOf.assign((size_t)n, -1);
	if (n <= 0)
		return;

	std::vector<float> raw((size_t)n, 0.f);
	for (int i = 0; i < n; ++i) {
		const OcrLine& l = lines[(size_t)i];
		if (pxPerUnit <= 0.f)
			continue;
		
		
		
		
		
		
		
		bool splitBaselines = false;
		{
			std::vector<float> base;
			float medH = 0.f;
			std::vector<float> hs;
			for (size_t wi = 0; wi < l.words.size(); ++wi) {
				const OcrWord& w = l.words[wi];
				if (w.h <= 0.f)
					continue;
				hs.push_back(w.h);
				const float em = (w.h / pxPerUnit) / InkRatioFor(w.text);
				base.push_back(w.y + w.h - em * DescenderFraction(w.text));
			}
			if (hs.size() > 1) {
				std::sort(hs.begin(), hs.end());
				medH = hs[(hs.size() - 1) / 2];
				std::sort(base.begin(), base.end());
				for (size_t k = 1; k < base.size(); ++k) {
					if (base[k] - base[k - 1] > medH * 0.5f) {
						splitBaselines = true;
						break;
					}
				}
			}
		}
		if (splitBaselines) {
			std::vector<float> wordSizes;
			for (size_t wi = 0; wi < l.words.size(); ++wi) {
				const OcrWord& w = l.words[wi];
				if (w.h > 0.f)
					wordSizes.push_back((w.h / pxPerUnit) / InkRatioFor(w.text));
			}
			std::sort(wordSizes.begin(), wordSizes.end());
			raw[(size_t)i] = wordSizes[(wordSizes.size() - 1) / 2];
		} else if (l.h > 0.f) {
			raw[(size_t)i] = (l.h / pxPerUnit) / InkRatioFor(l.text);
		}
	}

	
	
	std::vector<int> order((size_t)n);
	for (int i = 0; i < n; ++i)
		order[(size_t)i] = i;
	std::stable_sort(order.begin(), order.end(), [&lines](int a, int b) {
		const float ya = lines[(size_t)a].y, yb = lines[(size_t)b].y;
		if (fabsf(ya - yb) > 0.5f)
			return ya < yb;
		return lines[(size_t)a].x < lines[(size_t)b].x;
	});

	int start = 0;
	int groupId = 0;
	for (int k = 1; k <= n; ++k) {
		bool sameGroup = false;
		if (k < n) {
			const OcrLine& a = lines[(size_t)order[(size_t)k - 1]];
			const OcrLine& b = lines[(size_t)order[(size_t)k]];
			const float sa = raw[(size_t)order[(size_t)k - 1]];
			const float sb = raw[(size_t)order[(size_t)k]];
			const float smin = std::min(sa, sb);
			const float smax = std::max(sa, sb);
			const float hmin = std::min(a.h, b.h);
			const float gap = b.y - (a.y + a.h);
			
			
			
			
			sameGroup = smin > 0.f && hmin > 0.f
			            && gap <= hmin * 0.8f + 2.f
			            && smax <= smin * 1.35f;
		}
		if (!sameGroup) {
			std::vector<float> group;
			for (int j = start; j < k; ++j) {
				const float s = raw[(size_t)order[(size_t)j]];
				if (s > 0.f)
					group.push_back(s);
			}
			if (!group.empty()) {
				std::sort(group.begin(), group.end());
				
				
				const float median = group[(group.size() - 1) / 2];
				for (int j = start; j < k; ++j) {
					out[(size_t)order[(size_t)j]] = median;
					groupOf[(size_t)order[(size_t)j]] = groupId;
				}
			}
			++groupId;
			start = k;
		}
	}
}



void TransformAbout(IPDF_PageObject* obj, float ox, float oy,
                    float a, float b, float c, float d)
{
	if (fabsf(a - 1.f) < 1e-4f && fabsf(b) < 1e-4f &&
	    fabsf(c) < 1e-4f && fabsf(d - 1.f) < 1e-4f)
		return;
	const float e = ox - (a * ox + c * oy);
	const float f = oy - (b * ox + d * oy);
	IPDF_Matrix* m = PDSDK_NewMatrix(a, b, c, d, e, f);
	if (m) {
		obj->Transform(m);
		m->Release();
	}
}




int HidePageText(IPDF_PageObject* obj, int depth)
{
	if (obj == NULL || depth > 8)
		return 0;
	int n = 0;
	if (obj->GetType() == PDF_PAGEOBJ_TEXT) {
		IPDF_TextObject* text = obj->GetTextObject();
		if (text) {
			text->SetTextMode(3);
			++n;
		}
	} else if (obj->GetType() == PDF_PAGEOBJ_FORM) {
		IPDF_FormObject* form = obj->GetFormObject();
		if (form) {
			const int count = form->GetPageObjCount();
			for (int i = 0; i < count; ++i) {
				IPDF_PageObject* child = form->GetPageObj(i);
				if (child) {
					n += HidePageText(child, depth + 1);
					child->Release();   
				}
			}
		}
	}
	return n;
}



bool GetJpegEncoderClsid(CLSID* pClsid)
{
	UINT nEncoders = 0, nBytes = 0;
	Gdiplus::GetImageEncodersSize(&nEncoders, &nBytes);
	if (nBytes == 0)
		return false;
	std::vector<BYTE> buf(nBytes);
	Gdiplus::ImageCodecInfo* pInfo = (Gdiplus::ImageCodecInfo*)buf.data();
	if (Gdiplus::GetImageEncoders(nEncoders, nBytes, pInfo) != Gdiplus::Ok)
		return false;
	for (UINT i = 0; i < nEncoders; ++i) {
		if (wcscmp(pInfo[i].MimeType, L"image/jpeg") == 0) {
			*pClsid = pInfo[i].Clsid;
			return true;
		}
	}
	return false;
}


bool SaveDibAsJpeg(const CString& csPath, int w, int h, int pitch,
                   const uint8_t* px, int quality)
{
	ULONG_PTR token = 0;
	Gdiplus::GdiplusStartupInput in;
	if (Gdiplus::GdiplusStartup(&token, &in, NULL) != Gdiplus::Ok)
		return false;

	bool ok = false;
	{
		Gdiplus::Bitmap bmp((INT)w, (INT)h, pitch, PixelFormat32bppARGB,
		                    const_cast<BYTE*>(px));
		CLSID clsid;
		if (bmp.GetLastStatus() == Gdiplus::Ok && GetJpegEncoderClsid(&clsid)) {
			Gdiplus::EncoderParameters ep;
			ep.Count = 1;
			ep.Parameter[0].Guid = Gdiplus::EncoderQuality;
			ep.Parameter[0].Type = Gdiplus::EncoderParameterValueTypeLong;
			ep.Parameter[0].NumberOfValues = 1;
			ep.Parameter[0].Value = &quality;
			ok = (bmp.Save((LPCWSTR)csPath, &clsid, &ep) == Gdiplus::Ok);
		}
	}
	Gdiplus::GdiplusShutdown(token);
	return ok;
}


void RotateDibClockwise(const uint8_t* src, int w, int h, int pitch,
                        int quarterTurns, std::vector<uint8_t>& out,
                        int& outW, int& outH)
{
	quarterTurns &= 3;
	if (quarterTurns == 0) {
		outW = w; outH = h;
		out.assign((size_t)h * pitch, 0);
		for (int y = 0; y < h; ++y)
			memcpy(out.data() + (size_t)y * pitch, src + (size_t)y * pitch, (size_t)w * 4);
		return;
	}
	const int dw = (quarterTurns == 2) ? w : h;
	const int dh = (quarterTurns == 2) ? h : w;
	out.assign((size_t)dw * dh * 4, 0);
	for (int y = 0; y < dh; ++y) {
		for (int x = 0; x < dw; ++x) {
			int sx, sy;
			if (quarterTurns == 1) {         
				sx = y;  sy = h - 1 - x;
			} else if (quarterTurns == 2) {  
				sx = w - 1 - x; sy = h - 1 - y;
			} else {                         
				sx = w - 1 - y; sy = x;
			}
			memcpy(out.data() + ((size_t)y * dw + x) * 4,
			       src + (size_t)sy * pitch + (size_t)sx * 4, 4);
		}
	}
	outW = dw; outH = dh;
}

} 




namespace {
std::wstring MakeTempFile();
bool SaveDibAsPng(const std::wstring& path, IPDF_DIBitmap* bmp, int w, int h);
std::wstring PaddleLangFromTag(const CString& tag);
std::wstring FontTagForLang(const CString& selected, const std::wstring& paddleLang);
} 

static std::string NarrowUtf8(const std::wstring& value);
static bool CloudConsent();
static std::wstring CloudUrl();
static std::string Base64Encode(const std::string& in);
static bool HttpPostJson(const std::wstring& url, const std::string& token,
                         const std::string& body, std::string& response, CString& csErr);
static bool ParseOcrJsonLines(const std::string& text, OcrPageResult& out, CString& csErr);
static void DispatchOcrResult(const OcrPageResult& result, const Affine& inv, LineTextFn fn,
                              void* user);
static bool RecognizePngPaddle(const std::wstring& pngPath, const CString& langTag,
                               OcrPageResult& out, CString& csErr);
static bool RecognizePngCloud(const std::wstring& pngPath, const CString& langTag, int page,
                              const char* token, OcrPageResult& out, CString& csErr);



static bool ParsePageRange(const CString& csRange, int nPages, std::vector<char>& keep)
{
	keep.assign((size_t)nPages, 0);
	CString s = csRange;
	s.Trim();
	if (s.IsEmpty()) {
		std::fill(keep.begin(), keep.end(), (char)1);
		return nPages > 0;
	}
	int pos = 0;
	while (pos < s.GetLength()) {
		CString rest = s.Mid(pos);
		const int commaRel = rest.FindOneOf(L",;");
		int comma = (commaRel < 0) ? s.GetLength() : pos + commaRel;
		CString tok = s.Mid(pos, comma - pos);
		tok.Trim();
		pos = comma + 1;
		if (tok.IsEmpty())
			continue;
		int dash = tok.Find(L'-');
		if (dash > 0) {
			int a = _wtoi(tok.Left(dash));
			int b = _wtoi(tok.Mid(dash + 1));
			if (a <= 0 || b <= 0)
				return false;
			if (a > b) { int tmp = a; a = b; b = tmp; }
			if (b > nPages) b = nPages;
			for (int p = a; p <= b; ++p)
				keep[(size_t)p - 1] = 1;
		} else {
			int a = _wtoi(tok);
			if (a <= 0)
				return false;
			if (a <= nPages)
				keep[(size_t)a - 1] = 1;
		}
	}
	for (int i = 0; i < nPages; ++i)
		if (keep[(size_t)i])
			return true;
	return false;
}

bool RunLocalOcr(const CString& csSrcPdf, const CString& csDstPdf,
                 const LocalOcrOptions& opt, iAmdEdt_Progress* pProgress,
                 CString& csErr)
{
	csErr.Empty();

	OcrEngineInfo info = Probe();

	
	int provider = opt.nProvider;
	if (provider != kOcrWindows && provider != kOcrPaddle && provider != kOcrCloud)
		provider = OcrProviderPreference();

	if (provider == kOcrAuto) {
		if (info.supported)
			provider = kOcrWindows;
		else if (PaddleOcrAvailable())
			provider = kOcrPaddle;
		else if (CloudOcrAvailable())
			provider = kOcrCloud;
	}
	if (provider == kOcrAuto) {
		csErr = L"no OCR provider available";
		return false;
	}

	if (provider == kOcrWindows && !info.supported) {
		csErr = L"no Windows OCR engine on this system";
		return false;
	}
	if (provider == kOcrPaddle && !PaddleOcrAvailable()) {
		csErr = L"PaddleOCR component is not installed";
		return false;
	}
	if (provider == kOcrCloud && !CloudOcrAvailable()) {
		csErr = CloudOcrConsent() ? L"cloud OCR endpoint is not configured"
		                          : L"cloud OCR consent required";
		return false;
	}

	Engine engine;
	std::wstring werr;
	if (provider == kOcrWindows) {
		if (!engine.Create(opt.csLangTag.IsEmpty() ? std::wstring()
		                                           : std::wstring(opt.csLangTag),
		                   werr)) {
			csErr = werr.c_str();
			return false;
		}
	}

	IPDF_Document* doc = PDSDK_NewDocument();
	if (!doc) {
		csErr = L"cannot create document";
		return false;
	}
	if (!opt.csPassword.IsEmpty())
		doc->InputPassword(Utf8(opt.csPassword));

	const int rc = doc->Open(csSrcPdf);
	if (rc != PDF_OPEN_ERROR_SUCCESS) {
		csErr.Format(L"cannot open source (code %d)", rc);
		return false;
	}

	const int pageCount = doc->GetPageCount();
	if (pageCount <= 0) {
		csErr = L"no pages";
		return false;
	}
	std::vector<char> keep;
	if (!ParsePageRange(opt.csPageRange, pageCount, keep)) {
		csErr = L"invalid page range";
		return false;
	}
	int nToDo = 0;
	for (int i = 0; i < pageCount; ++i)
		if (keep[(size_t)i]) ++nToDo;
	if (pProgress)
		pProgress->SetRange(0.f, (float)nToDo);

	const std::wstring langTag =
	    (provider == kOcrWindows)
	        ? engine.LanguageTag()
	        : FontTagForLang(opt.csLangTag, PaddleLangFromTag(opt.csLangTag));
	const char* cloudToken = opt.csLoginToken.IsEmpty() ? NULL : opt.csLoginToken.GetString();
	IPDF_Font* fontScript = NULL;
	IPDF_Font* fontSans = NULL;
	IPDF_Font* fontSerif = NULL;
	IPDF_Font* fontSansBold = NULL;
	IPDF_Font* fontSerifBold = NULL;
	int nDone = 0;

	for (int i = 0; i < pageCount; ++i) {
		if (pProgress && pProgress->IsCancel()) {
			csErr = L"canceled";
			return false;
		}
		if (!keep[(size_t)i])
			continue;

		IPDF_Page* page = doc->GetPage(i);
		if (!page)
			continue;
		if (!page->IsParsed())
			page->ParseContent();

		
		
		
		
		
		const float pw = page->GetWidth();
		const float ph = page->GetHeight();
		if (pw <= 0.f || ph <= 0.f) {
			page->Release();
			continue;
		}

		const float scale = RenderDpi() / 72.f;
		int w = (int)(pw * scale + 0.5f);
		int h = (int)(ph * scale + 0.5f);
		const int maxDim =
		    (provider == kOcrWindows && info.maxImageDimension > 0) ? info.maxImageDimension
		                                                           : 10000;
		if (w > maxDim || h > maxDim) {
			const float k = std::min((float)maxDim / w, (float)maxDim / h);
			w = std::max(1, (int)(w * k));
			h = std::max(1, (int)(h * k));
		}

		IPDF_DIBitmap* bmp = PDSDK_NewDIBitmap(DIB_ARGB, w, h);
		IPDF_Matrix* mat = PDSDK_NewMatrix();
		IPDF_RenderContext* render = PDSDK_NewRenderContext();
		if (!bmp || !mat || !render) {
			if (bmp) bmp->Release();
			if (mat) mat->Release();
			if (render) render->Release();
			page->Release();
			csErr = L"out of memory";
			return false;
		}

		bmp->Clear(0xFFFFFFFF);
		page->GetDisplayMatrix(mat, 0, 0, w, h, 0);

		Affine m;
		m.a = mat->GetA(); m.b = mat->GetB(); m.c = mat->GetC();
		m.d = mat->GetD(); m.e = mat->GetE(); m.f = mat->GetF();

		RENDER_OPTION ropt = {};
		ropt.m_BackColor = 0xFFFFFFFF;
		ropt.m_ForeColor = 0xFF000000;
		ropt.m_ColorMode = PDSDK_RENDER_COLOR_NORMAL;
		render->Create(page, mat);
		render->Render(bmp, mat, &ropt);
		render->Release();

		OcrPageResult pageResult;
		bool ok = false;
		if (provider == kOcrWindows) {
			ok = engine.Recognize(bmp->GetPixels(), w, h, (int)bmp->GetPitch(), pageResult,
			                      werr);
		} else {
			
			
			const std::wstring png = MakeTempFile();
			CString csRecErr;
			if (png.empty() || !SaveDibAsPng(png, bmp, w, h)) {
				csRecErr = L"cannot write OCR input image";
			} else if (provider == kOcrPaddle) {
				ok = RecognizePngPaddle(png, opt.csLangTag, pageResult, csRecErr);
			} else {
				ok = RecognizePngCloud(png, opt.csLangTag, i, cloudToken, pageResult,
				                       csRecErr);
			}
			if (!png.empty())
				::DeleteFileW(png.c_str());
			if (!ok)
				werr = std::wstring(csRecErr.GetString());
		}

		if (!ok) {
			bmp->Release();
			mat->Release();
			page->Release();
			csErr = werr.c_str();
			return false;
		}

		if (std::getenv("OCR_DEBUG")) {
			int nonWhite = 0;
			const uint8_t* dbg = bmp->GetPixels();
			const int dbgPitch = (int)bmp->GetPitch();
			for (int yy = 0; yy < h; yy += 4)
				for (int xx = 0; xx < w; xx += 4) {
					const uint8_t* p = dbg + (size_t)yy * dbgPitch + (size_t)xx * 4;
					if (p[0] < 250 || p[1] < 250 || p[2] < 250)
						++nonWhite;
				}
			wprintf(L"[ocr] page %d: %d lines, nonWhite=%d, matrix %.3f %.3f %.3f %.3f %.3f %.3f\n",
			        i, (int)pageResult.lines.size(), nonWhite, m.a, m.b, m.c, m.d, m.e, m.f);
			if (!pageResult.lines.empty()) {
				const OcrLine& l0 = pageResult.lines[0];
				wprintf(L"[ocr] line0=[%s] words=%d line box %.1f,%.1f %.1fx%.1f\n",
				        l0.text.c_str(), (int)l0.words.size(),
				        l0.x, l0.y, l0.w, l0.h);
				const float dbgPxPerUnit = sqrtf(m.a * m.a + m.b * m.b);
				for (size_t wi = 0; wi < l0.words.size(); ++wi) {
					const OcrWord& wd = l0.words[wi];
					wprintf(L"[ocr]   w[%d]=[%s] %.1f,%.1f %.1fx%.1f size=%.2f\n",
					        (int)wi, wd.text.c_str(), wd.x, wd.y, wd.w, wd.h,
					        (wd.h > 0.f && dbgPxPerUnit > 0.f)
					            ? (wd.h / dbgPxPerUnit) / InkRatioFor(wd.text) : 0.f);
				}
			}
		}

		Affine inv;
		if (!Invert(m, inv)) {
			bmp->Release();
			mat->Release();
			page->Release();
			csErr = L"bad display matrix";
			return false;
		}

		const float pxPerUnit = sqrtf(m.a * m.a + m.b * m.b);
		if (pxPerUnit <= 0.f) {
			bmp->Release();
			mat->Release();
			page->Release();
			csErr = L"bad render scale";
			return false;
		}

		
		const float phi = atan2f(inv.b, inv.a);
		const float cosPhi = cosf(phi);
		const float sinPhi = sinf(phi);

		
		std::vector<float> lineSizes;
		std::vector<int> groupOf;
		ComputeLineSizes(pageResult.lines, pxPerUnit, lineSizes, groupOf);

		
		
		int groupCount = 0;
		for (size_t li2 = 0; li2 < groupOf.size(); ++li2)
			if (groupOf[li2] >= 0)
				groupCount = std::max(groupCount, groupOf[li2] + 1);
		std::vector<char> groupCjk((size_t)groupCount, 0);
		std::vector<std::vector<float>> groupScores((size_t)groupCount);
		std::vector<std::vector<float>> groupBoldScores((size_t)groupCount);
		std::vector<float> lineBoldScore(pageResult.lines.size(), 0.f);
		std::vector<float> pageScores;
		for (size_t li2 = 0; li2 < pageResult.lines.size(); ++li2) {
			const int g = groupOf[li2];
			if (g < 0)
				continue;
			const OcrLine& dl = pageResult.lines[li2];
			if (HasCjk(dl.text)) {
				groupCjk[(size_t)g] = 1;
				continue;
			}
			const float sc = SerifScore(bmp->GetPixels(), w, h, (int)bmp->GetPitch(),
			                            dl.x, dl.y, dl.w, dl.h);
			if (sc > 0.f) {
				groupScores[(size_t)g].push_back(sc);
				pageScores.push_back(sc);
			}
			const float bs = BoldScoreLine(bmp->GetPixels(), w, h, (int)bmp->GetPitch(),
			                               dl, lineSizes[li2] * pxPerUnit);
			if (bs > 0.f) {
				lineBoldScore[li2] = bs;
				groupBoldScores[(size_t)g].push_back(bs);
			}
		}
		float pageScore = 0.f;
		if (!pageScores.empty()) {
			std::sort(pageScores.begin(), pageScores.end());
			pageScore = pageScores[(pageScores.size() - 1) / 2];
		}
		std::vector<char> groupSerif((size_t)groupCount, pageScore > 1.3f ? 1 : 0);
		for (int g = 0; g < groupCount; ++g) {
			std::vector<float>& sc = groupScores[(size_t)g];
			if (sc.empty())
				continue;
			std::sort(sc.begin(), sc.end());
			groupSerif[(size_t)g] = (sc[(sc.size() - 1) / 2] > 1.3f) ? 1 : 0;
		}
		
		
		
		
		
		std::vector<float> pageBoldScores;
		for (size_t li2 = 0; li2 < lineBoldScore.size(); ++li2)
			if (lineBoldScore[li2] > 0.f)
				pageBoldScores.push_back(lineBoldScore[li2]);
		float p25 = 0.f;
		if (!pageBoldScores.empty()) {
			std::sort(pageBoldScores.begin(), pageBoldScores.end());
			p25 = pageBoldScores[(pageBoldScores.size() - 1) / 4];
		}
		const bool pageUniformBold = p25 > 0.115f;
		const float boldThr = std::max(0.126f, p25 * 1.40f);
		std::vector<char> groupBold((size_t)groupCount, 0);
		for (int g = 0; g < groupCount; ++g) {
			std::vector<float>& bs = groupBoldScores[(size_t)g];
			if (bs.empty())
				continue;
			std::sort(bs.begin(), bs.end());
			groupBold[(size_t)g] = (bs[(bs.size() - 1) / 2] > boldThr) ? 1 : 0;
		}

		if (std::getenv("OCR_DEBUG_WORDS")) {
			for (size_t li2 = 0; li2 < pageResult.lines.size(); ++li2) {
				const OcrLine& dl = pageResult.lines[li2];
				wprintf(L"[ocr] line %d: [%s]\n", (int)li2, dl.text.c_str());
				for (size_t wi2 = 0; wi2 < dl.words.size(); ++wi2) {
					const OcrWord& dw = dl.words[wi2];
					wprintf(L"[ocr]   w %.1f,%.1f %.1fx%.1f [%s]\n",
					        dw.x, dw.y, dw.w, dw.h, dw.text.c_str());
				}
			}
		}
		if (std::getenv("OCR_DEBUG")) {
			for (size_t li2 = 0; li2 < pageResult.lines.size(); ++li2) {
				const OcrLine& dl = pageResult.lines[li2];
				wprintf(L"[ocr] line %d box %.1f,%.1f %.1fx%.1f -> %.2fpt bold=%.3f [%.40s]\n",
				        (int)li2, dl.x, dl.y, dl.w, dl.h, lineSizes[li2],
				        lineBoldScore[li2], dl.text.c_str());
			}
		}

		if (fontScript == NULL)
			fontScript = PickScriptFont(doc, langTag);
		if (fontSans == NULL)
			fontSans = PickLatinFont(doc, langTag, false, false);
		if (fontSerif == NULL)
			fontSerif = PickLatinFont(doc, langTag, true, false);
		if (fontSansBold == NULL)
			fontSansBold = PickLatinFont(doc, langTag, false, true);
		if (fontSerifBold == NULL)
			fontSerifBold = PickLatinFont(doc, langTag, true, true);
		if (fontScript == NULL || fontSans == NULL || fontSerif == NULL ||
		    fontSansBold == NULL || fontSerifBold == NULL) {
			bmp->Release();
			mat->Release();
			page->Release();
			csErr = L"cannot create font";
			return false;
		}

		for (size_t li = 0; li < pageResult.lines.size(); ++li) {
			const OcrLine& line = pageResult.lines[li];
			if (line.text.empty() || line.w <= 0.f || line.h <= 0.f)
				continue;

			const int group = (li < groupOf.size()) ? groupOf[li] : -1;
			const bool groupIsCjk = group >= 0 && group < groupCount && groupCjk[(size_t)group];
			const bool useSerif = !groupIsCjk && group >= 0 && group < groupCount &&
			                      groupSerif[(size_t)group] != 0;
			
			
			
			bool useBold = false;
			if (!groupIsCjk) {
				if (li < lineBoldScore.size() && lineBoldScore[li] > 0.f)
					useBold = pageUniformBold || lineBoldScore[li] > boldThr;
				else if (group >= 0 && group < groupCount)
					useBold = pageUniformBold || groupBold[(size_t)group] != 0;
			}
			IPDF_Font* lineFont = groupIsCjk
			    ? fontScript
			    : (useSerif ? (useBold ? fontSerifBold : fontSerif)
			                : (useBold ? fontSansBold : fontSans));

			
			float ux0 = 1e9f, uy0 = 1e9f, ux1 = -1e9f, uy1 = -1e9f;
			const float cx[4] = { line.x, line.x + line.w, line.x + line.w, line.x };
			const float cy[4] = { line.y, line.y, line.y + line.h, line.y + line.h };
			for (int k = 0; k < 4; ++k) {
				float ux, uy;
				Map(inv, cx[k], cy[k], ux, uy);
				ux0 = std::min(ux0, ux);
				uy0 = std::min(uy0, uy);
				ux1 = std::max(ux1, ux);
				uy1 = std::max(uy1, uy);
			}

			
			
			const float fontSize = (li < lineSizes.size()) ? lineSizes[li] : 0.f;
			if (fontSize <= 0.5f)
				continue;

			
			
			const float emPx = fontSize * pxPerUnit;

			if (opt.bEditable) {
				
				
				
				
				
				
				unsigned int bg = SampleBackground(bmp->GetPixels(), w, h,
				                                   (int)bmp->GetPitch(), line);
				if (bg == 0xFFFFFFFFu)
					bg = 0xFFFFFFFEu;
				float pts[8] = { ux0, uy0, ux1, uy0, ux1, uy1, ux0, uy1 };
				int flags[4] = { PDF_PATHFLAG_MOVETO, PDF_PATHFLAG_LINETO,
				                 PDF_PATHFLAG_LINETO, PDF_PATHFLAG_LINETO | PDF_PATHFLAG_CLOSE };
				IPDF_PageObject* cover = page->AddPath(0.f, (unsigned int)-1, bg, pts, flags, 4);
				(void)cover;
			}

			
			
			
			
			
			const size_t nWords = line.words.empty() ? 1 : line.words.size();
			for (size_t wi = 0; wi < nWords; ++wi) {
				std::wstring text;
				float wordX = line.x, wordW = line.w;
				bool haveWord = !line.words.empty();
				if (!haveWord) {
					text = line.text;
				} else {
					const OcrWord& word = line.words[wi];
					if (word.text.empty() || word.w <= 0.f)
						continue;
					text = word.text;
					wordX = word.x;
					wordW = word.w;
				}

				
				
				
				
				
				if (haveWord && wi + 1 < line.words.size()) {
					const OcrWord& next = line.words[wi + 1];
					const float nextBottom = next.y + next.h;
					const float thisBottom = line.words[wi].y + line.words[wi].h;
					const bool sameBaseline =
					    fabsf(nextBottom - thisBottom) <= 0.4f * std::max(line.words[wi].h, next.h);
					const float gap = next.x - (line.words[wi].x + line.words[wi].w);
					const bool nextStartsBlank = !next.text.empty() && IsBlank(next.text[0]);
					const bool thisEndsBlank = !text.empty() && IsBlank(text[text.size() - 1]);
					
					
					
					if (sameBaseline && next.x > wordX && gap <= emPx * 1.2f &&
					    !nextStartsBlank && !thisEndsBlank &&
					    !HasCjk(text) && !HasCjk(next.text)) {
						text += L' ';
					}
				}

				
				
				
				const float descentPx = emPx * DescenderFraction(text);
				const float baselineY = (haveWord ? line.words[wi].y + line.words[wi].h
				                                  : line.y + line.h) - descentPx;
				float wx, wy;
				Map(inv, wordX, baselineY, wx, wy);

				IPDF_PageObject* obj = opt.bEditable
					? page->AddText(text.c_str(), wx, wy, lineFont, fontSize, 0xFF000000)
					: page->AddInvisibleText(text.c_str(), wx, wy, lineFont, fontSize);
				if (!obj)
					continue;

				float sx = 1.f;
				PDSDK_FloatRect bb;
				obj->GetBBox(&bb);
				const float natural = bb.right - bb.left;
				const float target = wordW / pxPerUnit;
				if (natural > 0.01f && target > 0.01f) {
					sx = target / natural;
					if (sx < 0.5f) sx = 0.5f;
					else if (sx > 2.0f) sx = 2.0f;
				}
				
				TransformAbout(obj, wx, wy,
				               cosPhi * sx, sinPhi * sx, -sinPhi, cosPhi);
			}
		}

		bmp->Release();
		mat->Release();

		if (std::getenv("OCR_DEBUG"))
			wprintf(L"[ocr] page %d objects=%d\n", i, page->CountPageObjects());

		page->GenerateContent();
		page->Release();

		++nDone;
		if (pProgress)
			pProgress->SetCurPos((float)(i + 1));
	}

	IPDF_Creator* creator = PDSDK_NewCreator();
	if (!creator) {
		csErr = L"cannot create writer";
		return false;
	}
	creator->Init(doc, PDF_CREATE_OBJECTSTREAM);

	
	
	unsigned char licBuf[512];
	UINT licLen = 0;
	if (AmdLoadLicenseToken(licBuf, sizeof(licBuf), licLen))
		creator->SetLicense(licBuf, licLen);

	const int ok = creator->Create(csDstPdf, NULL, NULL);
	creator->Release();
	doc->Close();

	if (!ok) {
		csErr = L"cannot write output";
		return false;
	}
	if (nDone == 0) {
		csErr = L"no page was processed";
		return false;
	}
	return true;
}

bool RecognizePageText(IPDF_Document* doc, int pageIndex, LineTextFn fn, void* user,
                       CString& csErr)
{
	csErr.Empty();
	if (doc == NULL || fn == NULL)
	{
		csErr = L"invalid argument";
		return false;
	}

	OcrEngineInfo info = Probe();
	if (!info.supported)
	{
		csErr = L"no OCR engine on this system";
		return false;
	}

	Engine engine;
	std::wstring werr;
	if (!engine.Create(std::wstring(), werr))
	{
		csErr = werr.c_str();
		return false;
	}

	IPDF_Page* page = doc->GetPage(pageIndex);
	if (page == NULL)
	{
		csErr = L"page not found";
		return false;
	}
	if (!page->IsParsed())
		page->ParseContent();

	const float pw = page->GetWidth();
	const float ph = page->GetHeight();
	if (pw <= 0.f || ph <= 0.f)
	{
		page->Release();
		csErr = L"empty page";
		return false;
	}

	const float scale = RenderDpi() / 72.f;
	int w = (int)(pw * scale + 0.5f);
	int h = (int)(ph * scale + 0.5f);
	const int maxDim = info.maxImageDimension > 0 ? info.maxImageDimension : 10000;
	if (w > maxDim || h > maxDim)
	{
		const float k = std::min((float)maxDim / w, (float)maxDim / h);
		w = std::max(1, (int)(w * k));
		h = std::max(1, (int)(h * k));
	}

	IPDF_DIBitmap* bmp = PDSDK_NewDIBitmap(DIB_ARGB, w, h);
	IPDF_Matrix* mat = PDSDK_NewMatrix();
	IPDF_RenderContext* render = PDSDK_NewRenderContext();
	if (bmp == NULL || mat == NULL || render == NULL)
	{
		if (bmp) bmp->Release();
		if (mat) mat->Release();
		if (render) render->Release();
		page->Release();
		csErr = L"out of memory";
		return false;
	}

	bmp->Clear(0xFFFFFFFF);
	page->GetDisplayMatrix(mat, 0, 0, w, h, 0);

	Affine m;
	m.a = mat->GetA(); m.b = mat->GetB(); m.c = mat->GetC();
	m.d = mat->GetD(); m.e = mat->GetE(); m.f = mat->GetF();
	Affine inv;
	if (!Invert(m, inv))
	{
		bmp->Release();
		mat->Release();
		render->Release();
		page->Release();
		csErr = L"bad page matrix";
		return false;
	}

	RENDER_OPTION ropt = {};
	ropt.m_BackColor = 0xFFFFFFFF;
	ropt.m_ForeColor = 0xFF000000;
	ropt.m_ColorMode = PDSDK_RENDER_COLOR_NORMAL;
	render->Create(page, mat);
	render->Render(bmp, mat, &ropt);
	render->Release();

	OcrPageResult result;
	const bool ok = engine.Recognize(bmp->GetPixels(), w, h, (int)bmp->GetPitch(),
	                                 result, werr);
	bmp->Release();
	mat->Release();
	page->Release();

	if (!ok)
	{
		csErr = werr.c_str();
		return false;
	}

	for (size_t i = 0; i < result.lines.size(); ++i)
	{
		const OcrLine& line = result.lines[i];
		if (line.text.empty() || line.w <= 0.f || line.h <= 0.f)
			continue;
		float ux0 = 1e9f, uy0 = 1e9f, ux1 = -1e9f, uy1 = -1e9f;
		const float cx[4] = { line.x, line.x + line.w, line.x + line.w, line.x };
		const float cy[4] = { line.y, line.y, line.y + line.h, line.y + line.h };
		for (int k = 0; k < 4; ++k)
		{
			float ux, uy;
			Map(inv, cx[k], cy[k], ux, uy);
			ux0 = std::min(ux0, ux);
			uy0 = std::min(uy0, uy);
			ux1 = std::max(ux1, ux);
			uy1 = std::max(uy1, uy);
		}
		fn(user, line.text.c_str(), ux0, uy0, ux1, uy1, 0.0f);
	}
	return true;
}

namespace {

std::wstring PaddleRootDir()
{
	wchar_t buf[32768] = { 0 };
	DWORD n = ::GetEnvironmentVariableW(L"ARKOPDF_PADDLE_OCR_DIR", buf, _countof(buf));
	if (n > 0 && n < _countof(buf))
		return std::wstring(buf, n);
	const CString root = ComponentRootDir();
	if (!root.IsEmpty())
		return std::wstring(root.GetString()) + L"\\ocr.paddle\\current";
	return std::wstring();
}

std::wstring PaddleModelsDir(const std::wstring& root)
{
	wchar_t buf[32768] = { 0 };
	DWORD n = ::GetEnvironmentVariableW(L"ARKOPDF_PADDLE_OCR_MODELS", buf, _countof(buf));
	if (n > 0 && n < _countof(buf))
		return std::wstring(buf, n);
	return root.empty() ? std::wstring() : root + L"\\models";
}

bool FileExistsW(const std::wstring& path)
{
	const DWORD attr = ::GetFileAttributesW(path.c_str());
	return attr != INVALID_FILE_ATTRIBUTES && (attr & FILE_ATTRIBUTE_DIRECTORY) == 0;
}

bool DirExistsW(const std::wstring& path)
{
	const DWORD attr = ::GetFileAttributesW(path.c_str());
	return attr != INVALID_FILE_ATTRIBUTES && (attr & FILE_ATTRIBUTE_DIRECTORY) != 0;
}

std::wstring PaddleExePath()
{
	const std::wstring root = PaddleRootDir();
	if (root.empty())
		return std::wstring();
	const std::wstring direct = root + L"\\PdfOcrImageCli.exe";
	if (FileExistsW(direct))
		return direct;
	const std::wstring nested = root + L"\\bin\\PdfOcrImageCli.exe";
	if (FileExistsW(nested))
		return nested;
	return std::wstring();
}

int GetEncoderClsid(const WCHAR* format, CLSID* clsid)
{
	UINT num = 0, size = 0;
	Gdiplus::GetImageEncodersSize(&num, &size);
	if (size == 0)
		return -1;
	std::vector<BYTE> buffer(size);
	Gdiplus::ImageCodecInfo* info = reinterpret_cast<Gdiplus::ImageCodecInfo*>(buffer.data());
	Gdiplus::GetImageEncoders(num, size, info);
	for (UINT i = 0; i < num; ++i) {
		if (wcscmp(info[i].MimeType, format) == 0) {
			*clsid = info[i].Clsid;
			return static_cast<int>(i);
		}
	}
	return -1;
}

bool SaveDibAsPng(const std::wstring& path, IPDF_DIBitmap* bmp, int w, int h)
{
	Gdiplus::GdiplusStartupInput input;
	ULONG_PTR token = 0;
	if (Gdiplus::GdiplusStartup(&token, &input, NULL) != Gdiplus::Ok)
		return false;
	bool ok = false;
	{
		Gdiplus::Bitmap image(w, h, (INT)bmp->GetPitch(), PixelFormat32bppARGB,
		                      static_cast<BYTE*>(bmp->GetPixels()));
		CLSID clsid;
		if (image.GetLastStatus() == Gdiplus::Ok && GetEncoderClsid(L"image/png", &clsid) >= 0)
			ok = image.Save(path.c_str(), &clsid, NULL) == Gdiplus::Ok;
	}
	Gdiplus::GdiplusShutdown(token);
	return ok;
}

std::wstring MakeTempFile()
{
	wchar_t dir[MAX_PATH] = { 0 };
	wchar_t name[MAX_PATH] = { 0 };
	if (::GetTempPathW(MAX_PATH, dir) == 0)
		return std::wstring();
	if (::GetTempFileNameW(dir, L"ark", 0, name) == 0)
		return std::wstring();
	return name;
}

std::wstring PaddleLang()
{
	wchar_t buf[32] = { 0 };
	DWORD n = ::GetEnvironmentVariableW(L"ARKOPDF_PADDLE_LANG", buf, _countof(buf));
	return (n > 0 && n < _countof(buf)) ? std::wstring(buf, n) : std::wstring(L"ch");
}

std::wstring PaddleLangFromTag(const CString& tag)
{
	if (tag.IsEmpty())
		return PaddleLang();
	CString t = tag;
	t.MakeLower();
	if (t.Left(2) == L"zh") {
		if (t.Find(L"tw") >= 0 || t.Find(L"hk") >= 0 || t.Find(L"hant") >= 0)
			return L"cht";
		return L"ch";
	}
	if (t.Left(2) == L"ja") return L"japan";
	if (t.Left(2) == L"ko") return L"korean";
	if (t.Left(2) == L"en") return L"en";
	if (t.Left(2) == L"fr") return L"fr";
	if (t.Left(2) == L"de") return L"de";
	if (t.Left(2) == L"it") return L"it";
	if (t.Left(2) == L"ru") return L"ru";
	return PaddleLang();
}

std::wstring FontTagForLang(const CString& selected, const std::wstring& paddleLang)
{
	if (!selected.IsEmpty())
		return std::wstring(selected.GetString());
	if (paddleLang == L"cht") return L"zh-Hant-TW";
	if (paddleLang == L"ch") return L"zh-Hans-CN";
	if (paddleLang == L"japan") return L"ja-JP";
	if (paddleLang == L"korean") return L"ko-KR";
	if (paddleLang == L"fr") return L"fr-FR";
	if (paddleLang == L"de") return L"de-DE";
	if (paddleLang == L"it") return L"it-IT";
	if (paddleLang == L"ru") return L"ru-RU";
	return L"en-US";
}

bool RunPaddleCli(const std::wstring& exe, const std::wstring& image,
                  const std::wstring& models, const std::wstring& jsonOut,
                  const std::wstring& lang, std::wstring& err)
{
	const std::wstring cmd = L"\"" + exe + L"\" --image \"" + image + L"\" --lang \"" +
	                         lang + L"\" --models \"" + models + L"\" --json \"" +
	                         jsonOut + L"\" --quiet";
	STARTUPINFOW si;
	PROCESS_INFORMATION pi;
	memset(&si, 0, sizeof(si));
	memset(&pi, 0, sizeof(pi));
	si.cb = sizeof(si);
	si.dwFlags = STARTF_USESHOWWINDOW;
	si.wShowWindow = SW_HIDE;
	std::vector<wchar_t> mutableCmd(cmd.begin(), cmd.end());
	mutableCmd.push_back(0);
	if (!::CreateProcessW(NULL, mutableCmd.data(), NULL, NULL, FALSE, CREATE_NO_WINDOW, NULL,
	                      NULL, &si, &pi)) {
		err = L"cannot start PdfOcrImageCli";
		return false;
	}
	const DWORD wait = ::WaitForSingleObject(pi.hProcess, 120000);
	DWORD code = 1;
	::GetExitCodeProcess(pi.hProcess, &code);
	if (wait != WAIT_OBJECT_0)
		::TerminateProcess(pi.hProcess, 1);
	::CloseHandle(pi.hThread);
	::CloseHandle(pi.hProcess);
	if (wait != WAIT_OBJECT_0) {
		err = L"PdfOcrImageCli timed out";
		return false;
	}
	if (code != 0) {
		err = L"PdfOcrImageCli failed (exit " + std::to_wstring(code) + L")";
		return false;
	}
	return true;
}

std::wstring WideFromUtf8(const std::string& value)
{
	if (value.empty())
		return std::wstring();
	const int count = ::MultiByteToWideChar(CP_UTF8, 0, value.data(), (int)value.size(), NULL, 0);
	if (count <= 0)
		return std::wstring(value.begin(), value.end());
	std::wstring out((size_t)count, L'\0');
	::MultiByteToWideChar(CP_UTF8, 0, value.data(), (int)value.size(), &out[0], count);
	return out;
}

std::string ReadFileUtf8(const std::wstring& path)
{
	FILE* f = _wfopen(path.c_str(), L"rb");
	if (f == NULL)
		return std::string();
	std::string out;
	char buf[8192];
	size_t n = 0;
	while ((n = fread(buf, 1, sizeof(buf), f)) > 0)
		out.append(buf, n);
	fclose(f);
	return out;
}

} 







static bool EnsureWritableDir(const CString& dir)
{
	if (dir.IsEmpty())
		return false;
	::CreateDirectoryW(dir, NULL);
	const DWORD attr = ::GetFileAttributesW(dir);
	if (attr == INVALID_FILE_ATTRIBUTES || (attr & FILE_ATTRIBUTE_DIRECTORY) == 0)
		return false;

	
	wchar_t probe[MAX_PATH] = { 0 };
	if (::GetTempFileNameW(dir, L"cmp", 0, probe) == 0)
		return false;
	::DeleteFileW(probe);
	return true;
}

CString ComponentRootDir()
{
	wchar_t exe[32768] = { 0 };
	const DWORD n = ::GetModuleFileNameW(NULL, exe, _countof(exe));
	if (n > 0 && n < _countof(exe)) {
		CString dir(exe);
		const int slash = dir.ReverseFind(L'\\');
		if (slash > 0) {
			dir = dir.Left(slash);
			const CString preferred = dir + L"\\components";
			if (EnsureWritableDir(preferred))
				return preferred;
		}
	}

	wchar_t appdata[32768] = { 0 };
	const DWORD m = ::GetEnvironmentVariableW(L"APPDATA", appdata, _countof(appdata));
	if (m > 0 && m < _countof(appdata))
		return CString(appdata) + L"\\ArkoPDF\\components";
	return CString();
}





int OcrProviderPreference()
{
	HKEY h = NULL;
	DWORD value = 0;
	DWORD size = sizeof(value);
	DWORD type = 0;
	if (::RegOpenKeyExW(HKEY_CURRENT_USER, L"Software\\ArkoPDF\\Ocr", 0, KEY_READ, &h) ==
	    ERROR_SUCCESS) {
		::RegQueryValueExW(h, L"Provider", NULL, &type, reinterpret_cast<BYTE*>(&value),
		                   &size);
		::RegCloseKey(h);
	}
	return (value == kOcrWindows || value == kOcrPaddle || value == kOcrCloud) ? (int)value
	                                                                          : kOcrAuto;
}

void SetOcrProviderPreference(int provider)
{
	if (provider != kOcrWindows && provider != kOcrPaddle && provider != kOcrCloud)
		provider = kOcrAuto;
	HKEY h = NULL;
	if (::RegCreateKeyExW(HKEY_CURRENT_USER, L"Software\\ArkoPDF\\Ocr", 0, NULL, 0,
	                      KEY_SET_VALUE, NULL, &h, NULL) == ERROR_SUCCESS) {
		const DWORD value = (DWORD)provider;
		::RegSetValueExW(h, L"Provider", 0, REG_DWORD,
		                 reinterpret_cast<const BYTE*>(&value), sizeof(value));
		::RegCloseKey(h);
	}
}

bool CloudOcrConsent()
{
	return CloudConsent();
}

void SetCloudOcrConsent(bool granted)
{
	HKEY h = NULL;
	if (::RegCreateKeyExW(HKEY_CURRENT_USER, L"Software\\ArkoPDF\\Ocr", 0, NULL, 0,
	                      KEY_SET_VALUE, NULL, &h, NULL) == ERROR_SUCCESS) {
		const DWORD value = granted ? 1 : 0;
		::RegSetValueExW(h, L"CloudConsent", 0, REG_DWORD,
		                 reinterpret_cast<const BYTE*>(&value), sizeof(value));
		::RegCloseKey(h);
	}
}

CString CloudOcrEndpoint()
{
	return CString(CloudUrl().c_str());
}

void ListPaddleLangOptions(std::vector<OcrLangOption>& out)
{
	out.clear();
	struct Entry
	{
		const wchar_t* tag;
		const wchar_t* name;
	};
	static const Entry kEntries[] = {
	    { L"zh-Hans-CN", L"Chinese (Simplified)" },
	    { L"zh-Hant-TW", L"Chinese (Traditional)" },
	    { L"en-US", L"English" },
	    { L"ja-JP", L"Japanese" },
	    { L"ko-KR", L"Korean" },
	    { L"fr-FR", L"French" },
	    { L"de-DE", L"German" },
	    { L"it-IT", L"Italian" },
	    { L"ru-RU", L"Russian" },
	};
	for (const Entry& e : kEntries) {
		OcrLangOption option;
		option.csTag = e.tag;
		option.csName = e.name;
		
		option.bInstalled = true;
		out.push_back(option);
	}
}

bool PaddleOcrAvailable()
{
	const std::wstring exe = PaddleExePath();
	const std::wstring models = PaddleModelsDir(PaddleRootDir());
	return !exe.empty() && !models.empty() && DirExistsW(models);
}

static bool RenderPageToPng(IPDF_Document* doc, int pageIndex,
                            const std::wstring& pngPath, int& w, int& h, Affine& inv,
                            CString& csErr)
{
	IPDF_Page* page = doc->GetPage(pageIndex);
	if (page == NULL) {
		csErr = L"page not found";
		return false;
	}
	if (!page->IsParsed())
		page->ParseContent();

	const float pw = page->GetWidth();
	const float ph = page->GetHeight();
	if (pw <= 0.f || ph <= 0.f) {
		page->Release();
		csErr = L"empty page";
		return false;
	}

	const float scale = RenderDpi() / 72.f;
	w = (int)(pw * scale + 0.5f);
	h = (int)(ph * scale + 0.5f);
	const int maxDim = 10000;
	if (w > maxDim || h > maxDim) {
		const float k = std::min((float)maxDim / w, (float)maxDim / h);
		w = std::max(1, (int)(w * k));
		h = std::max(1, (int)(h * k));
	}

	IPDF_DIBitmap* bmp = PDSDK_NewDIBitmap(DIB_ARGB, w, h);
	IPDF_Matrix* mat = PDSDK_NewMatrix();
	IPDF_RenderContext* render = PDSDK_NewRenderContext();
	if (bmp == NULL || mat == NULL || render == NULL) {
		if (bmp) bmp->Release();
		if (mat) mat->Release();
		if (render) render->Release();
		page->Release();
		csErr = L"out of memory";
		return false;
	}

	bmp->Clear(0xFFFFFFFF);
	page->GetDisplayMatrix(mat, 0, 0, w, h, 0);
	Affine m;
	m.a = mat->GetA(); m.b = mat->GetB(); m.c = mat->GetC();
	m.d = mat->GetD(); m.e = mat->GetE(); m.f = mat->GetF();
	if (!Invert(m, inv)) {
		bmp->Release();
		mat->Release();
		render->Release();
		page->Release();
		csErr = L"bad page matrix";
		return false;
	}

	RENDER_OPTION ropt = {};
	ropt.m_BackColor = 0xFFFFFFFF;
	ropt.m_ForeColor = 0xFF000000;
	ropt.m_ColorMode = PDSDK_RENDER_COLOR_NORMAL;
	render->Create(page, mat);
	render->Render(bmp, mat, &ropt);
	render->Release();

	const bool ok = SaveDibAsPng(pngPath, bmp, w, h);
	bmp->Release();
	mat->Release();
	page->Release();
	if (!ok) {
		csErr = L"cannot write OCR input image";
		return false;
	}
	return true;
}







static bool ParseOcrJsonLines(const std::string& text, OcrPageResult& out, CString& csErr)
{
	out.lines.clear();
	if (text.empty()) {
		csErr = L"empty OCR JSON";
		return false;
	}
	Json::Value root;
	Json::Reader reader;
	if (!reader.parse(text, root) || !root["ok"].asBool()) {
		csErr = WideFromUtf8(root["error"].asString()).c_str();
		if (csErr.IsEmpty())
			csErr = L"OCR JSON reported failure";
		return false;
	}
	const Json::Value& lines = root["lines"];
	for (Json::ArrayIndex i = 0; i < lines.size(); ++i) {
		const Json::Value& line = lines[i];
		const std::string t = line["text"].asString();
		if (t.empty())
			continue;
		const Json::Value& box = line["box"];
		float x0 = 1e9f, y0 = 1e9f, x1 = -1e9f, y1 = -1e9f;
		for (Json::ArrayIndex k = 0; k < box.size(); ++k) {
			if (box[k].size() < 2)
				continue;
			const float x = box[k][0].asFloat();
			const float y = box[k][1].asFloat();
			x0 = std::min(x0, x);
			y0 = std::min(y0, y);
			x1 = std::max(x1, x);
			y1 = std::max(y1, y);
		}
		if (x0 > x1 || y0 > y1)
			continue;
		OcrLine parsed;
		parsed.text = WideFromUtf8(t);
		parsed.x = x0;
		parsed.y = y0;
		parsed.w = x1 - x0;
		parsed.h = y1 - y0;
		parsed.confidence = line["confidence"].asFloat();
		out.lines.push_back(parsed);
	}
	return true;
}


static void DispatchOcrResult(const OcrPageResult& result, const Affine& inv, LineTextFn fn,
                              void* user)
{
	for (const OcrLine& line : result.lines) {
		if (line.text.empty() || line.w <= 0.f || line.h <= 0.f)
			continue;
		float ux0 = 1e9f, uy0 = 1e9f, ux1 = -1e9f, uy1 = -1e9f;
		const float cx[4] = { line.x, line.x + line.w, line.x + line.w, line.x };
		const float cy[4] = { line.y, line.y, line.y + line.h, line.y + line.h };
		for (int k = 0; k < 4; ++k) {
			float ux, uy;
			Map(inv, cx[k], cy[k], ux, uy);
			ux0 = std::min(ux0, ux);
			uy0 = std::min(uy0, uy);
			ux1 = std::max(ux1, ux);
			uy1 = std::max(uy1, uy);
		}
		fn(user, line.text.c_str(), ux0, uy0, ux1, uy1, line.confidence);
	}
}

static bool RecognizePngPaddle(const std::wstring& pngPath, const CString& langTag,
                               OcrPageResult& out, CString& csErr)
{
	csErr.Empty();
	const std::wstring exe = PaddleExePath();
	const std::wstring models = PaddleModelsDir(PaddleRootDir());
	if (exe.empty() || models.empty() || !DirExistsW(models)) {
		csErr = L"PaddleOCR component is not installed";
		return false;
	}

	const std::wstring json = MakeTempFile();
	if (json.empty()) {
		csErr = L"cannot create temporary file";
		return false;
	}
	std::wstring err;
	const bool ran =
	    RunPaddleCli(exe, pngPath, models, json, PaddleLangFromTag(langTag), err);
	const std::string text = ran ? ReadFileUtf8(json) : std::string();
	::DeleteFileW(json.c_str());
	if (!ran) {
		csErr = err.c_str();
		return false;
	}
	return ParseOcrJsonLines(text, out, csErr);
}

static bool RecognizePngCloud(const std::wstring& pngPath, const CString& langTag, int page,
                              const char* token, OcrPageResult& out, CString& csErr)
{
	(void)pngPath; (void)langTag; (void)page; (void)token; (void)out;
	csErr = L"cloud OCR is not available in the public build";
	return false;
}


static std::string NarrowUtf8(const std::wstring& value)
{
	if (value.empty())
		return std::string();
	const int n = ::WideCharToMultiByte(CP_UTF8, 0, value.data(), (int)value.size(), NULL,
	                                    0, NULL, NULL);
	if (n <= 0)
		return std::string(value.begin(), value.end());
	std::string out((size_t)n, '\0');
	::WideCharToMultiByte(CP_UTF8, 0, value.data(), (int)value.size(), &out[0], n, NULL,
	                      NULL);
	return out;
}

static std::string Base64Encode(const std::string& in)
{
	static const char* table =
	    "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
	std::string out;
	out.reserve(((in.size() + 2) / 3) * 4);
	size_t i = 0;
	while (i + 2 < in.size()) {
		const unsigned v = ((unsigned char)in[i] << 16) | ((unsigned char)in[i + 1] << 8) |
		                   (unsigned char)in[i + 2];
		out += table[(v >> 18) & 63];
		out += table[(v >> 12) & 63];
		out += table[(v >> 6) & 63];
		out += table[v & 63];
		i += 3;
	}
	const size_t rest = in.size() - i;
	if (rest == 1) {
		const unsigned v = (unsigned char)in[i] << 16;
		out += table[(v >> 18) & 63];
		out += table[(v >> 12) & 63];
		out += "==";
	} else if (rest == 2) {
		const unsigned v = ((unsigned char)in[i] << 16) | ((unsigned char)in[i + 1] << 8);
		out += table[(v >> 18) & 63];
		out += table[(v >> 12) & 63];
		out += table[(v >> 6) & 63];
		out += '=';
	}
	return out;
}

static bool CloudConsent()
{
	wchar_t env[8] = { 0 };
	const DWORD n = ::GetEnvironmentVariableW(L"ARKOPDF_CLOUD_OCR_CONSENT", env,
	                                          _countof(env));
	if (n > 0 && env[0] == L'1')
		return true;

	HKEY h = NULL;
	DWORD value = 0;
	DWORD size = sizeof(value);
	DWORD type = 0;
	if (::RegOpenKeyExW(HKEY_CURRENT_USER, L"Software\\ArkoPDF\\Ocr", 0, KEY_READ, &h) ==
	    ERROR_SUCCESS) {
		::RegQueryValueExW(h, L"CloudConsent", NULL, &type,
		                   reinterpret_cast<BYTE*>(&value), &size);
		::RegCloseKey(h);
	}
	return value == 1;
}

static std::wstring CloudUrl()
{
	return std::wstring();
}


static bool HttpPostJson(const std::wstring& url, const std::string& token,
                         const std::string& body, std::string& response, CString& csErr)
{
	(void)url; (void)token; (void)body; (void)response;
	csErr = L"cloud OCR is not available in the public build";
	return false;
}


bool CloudOcrAvailable()
{
	return CloudConsent() && !CloudUrl().empty();
}

bool RecognizePageCloud(IPDF_Document* doc, int pageIndex, const char* token,
                        LineTextFn fn, void* user, CString& csErr)
{
	csErr.Empty();
	if (doc == NULL || fn == NULL) {
		csErr = L"invalid argument";
		return false;
	}

	const std::wstring png = MakeTempFile();
	if (png.empty()) {
		csErr = L"cannot create temporary file";
		return false;
	}
	int w = 0, h = 0;
	Affine inv;
	if (!RenderPageToPng(doc, pageIndex, png, w, h, inv, csErr)) {
		::DeleteFileW(png.c_str());
		return false;
	}

	OcrPageResult result;
	const bool ok = RecognizePngCloud(png, CString(), pageIndex, token, result, csErr);
	::DeleteFileW(png.c_str());
	if (!ok)
		return false;
	DispatchOcrResult(result, inv, fn, user);
	return true;
}

bool RecognizePagePaddle(IPDF_Document* doc, int pageIndex, LineTextFn fn, void* user,
                         CString& csErr)
{
	csErr.Empty();
	if (doc == NULL || fn == NULL) {
		csErr = L"invalid argument";
		return false;
	}

	IPDF_Page* page = doc->GetPage(pageIndex);
	if (page == NULL) {
		csErr = L"page not found";
		return false;
	}
	if (!page->IsParsed())
		page->ParseContent();

	const float pw = page->GetWidth();
	const float ph = page->GetHeight();
	if (pw <= 0.f || ph <= 0.f) {
		page->Release();
		csErr = L"empty page";
		return false;
	}

	const float scale = RenderDpi() / 72.f;
	int w = (int)(pw * scale + 0.5f);
	int h = (int)(ph * scale + 0.5f);
	const int maxDim = 10000;
	if (w > maxDim || h > maxDim) {
		const float k = std::min((float)maxDim / w, (float)maxDim / h);
		w = std::max(1, (int)(w * k));
		h = std::max(1, (int)(h * k));
	}

	IPDF_DIBitmap* bmp = PDSDK_NewDIBitmap(DIB_ARGB, w, h);
	IPDF_Matrix* mat = PDSDK_NewMatrix();
	IPDF_RenderContext* render = PDSDK_NewRenderContext();
	if (bmp == NULL || mat == NULL || render == NULL) {
		if (bmp) bmp->Release();
		if (mat) mat->Release();
		if (render) render->Release();
		page->Release();
		csErr = L"out of memory";
		return false;
	}

	bmp->Clear(0xFFFFFFFF);
	page->GetDisplayMatrix(mat, 0, 0, w, h, 0);

	Affine m;
	m.a = mat->GetA(); m.b = mat->GetB(); m.c = mat->GetC();
	m.d = mat->GetD(); m.e = mat->GetE(); m.f = mat->GetF();
	Affine inv;
	if (!Invert(m, inv)) {
		bmp->Release();
		mat->Release();
		render->Release();
		page->Release();
		csErr = L"bad page matrix";
		return false;
	}

	RENDER_OPTION ropt = {};
	ropt.m_BackColor = 0xFFFFFFFF;
	ropt.m_ForeColor = 0xFF000000;
	ropt.m_ColorMode = PDSDK_RENDER_COLOR_NORMAL;
	render->Create(page, mat);
	render->Render(bmp, mat, &ropt);
	render->Release();

	const std::wstring png = MakeTempFile();
	OcrPageResult result;
	bool ok = false;
	if (png.empty() || !SaveDibAsPng(png, bmp, w, h)) {
		csErr = L"cannot write OCR input image";
	} else {
		ok = RecognizePngPaddle(png, CString(), result, csErr);
	}
	if (!png.empty())
		::DeleteFileW(png.c_str());
	bmp->Release();
	mat->Release();
	page->Release();
	if (ok)
		DispatchOcrResult(result, inv, fn, user);
	return ok;
}

bool RunDoubleLayer(const CString& csSrcPdf, const CString& csDstPdf,
                    const CString& csPageRange, const CString& csPassword,
                    iAmdEdt_Progress* pProgress, CString& csErr)
{
	csErr.Empty();

	IPDF_Document* doc = PDSDK_NewDocument();
	if (!doc) {
		csErr = L"cannot create document";
		return false;
	}
	if (!csPassword.IsEmpty())
		doc->InputPassword(Utf8(csPassword));

	const int rc = doc->Open(csSrcPdf);
	if (rc != PDF_OPEN_ERROR_SUCCESS) {
		csErr.Format(L"cannot open source (code %d)", rc);
		return false;
	}

	const int pageCount = doc->GetPageCount();
	if (pageCount <= 0) {
		csErr = L"no pages";
		return false;
	}
	std::vector<char> keep;
	if (!ParsePageRange(csPageRange, pageCount, keep)) {
		csErr = L"invalid page range";
		return false;
	}
	int nToDo = 0;
	for (int i = 0; i < pageCount; ++i)
		if (keep[(size_t)i])
			++nToDo;
	if (nToDo == 0) {
		csErr = L"no page was processed";
		return false;
	}
	if (pProgress)
		pProgress->SetRange(0.f, (float)nToDo);

	
	
	
	{
		
		
		
		std::vector<int> selected;
		for (int i = 0; i < pageCount; ++i)
			if (keep[(size_t)i])
				selected.push_back(i);
		const size_t nSel = selected.size();
		const size_t nSample = std::min<size_t>(5, nSel);
		bool hasText = false;
		for (size_t s = 0; s < nSample && !hasText; ++s) {
			const size_t pos = (nSample <= 1) ? 0 : (s * (nSel - 1) / (nSample - 1));
			IPDF_Page* page = doc->GetPage(selected[pos]);
			if (!page)
				continue;
			if (!page->IsParsed())
				page->ParseContent();
			
			
			IPDF_PageText* text = page->GetPageText();
			if (text) {
				text->ParseText();
				if (text->CountChars() > 0)
					hasText = true;
				text->Release();
			}
			page->Release();
		}
		if (!hasText) {
			doc->Close();
			PDSDK_ReleaseDocument(doc);
			csErr = L"scanned";
			return false;
		}
	}

	
	wchar_t tmpDir[MAX_PATH] = {};
	GetTempPathW(MAX_PATH, tmpDir);
	CString csJpg;
	csJpg.Format(L"%sarkopdf_dl_%u.jpg", tmpDir, (unsigned)GetCurrentProcessId());

	const float scale = 200.f / 72.f;
	int nDone = 0;
	for (int i = 0; i < pageCount; ++i) {
		if (!keep[(size_t)i])
			continue;
		if (pProgress && pProgress->IsCancel()) {
			csErr = L"canceled";
			return false;
		}

		IPDF_Page* page = doc->GetPage(i);
		if (!page)
			continue;
		if (!page->IsParsed())
			page->ParseContent();

		const float pw = page->GetWidth();
		const float ph = page->GetHeight();
		if (pw <= 0.f || ph <= 0.f) {
			page->Release();
			continue;
		}

		const int w = (int)(pw * scale + 0.5f);
		const int h = (int)(ph * scale + 0.5f);
		IPDF_DIBitmap* bmp = PDSDK_NewDIBitmap(DIB_ARGB, w, h);
		IPDF_Matrix* mat = PDSDK_NewMatrix();
		IPDF_RenderContext* render = PDSDK_NewRenderContext();
		if (!bmp || !mat || !render) {
			if (bmp) bmp->Release();
			if (mat) mat->Release();
			if (render) render->Release();
			page->Release();
			csErr = L"out of memory";
			return false;
		}

		bmp->Clear(0xFFFFFFFF);
		page->GetDisplayMatrix(mat, 0, 0, w, h, 0);
		RENDER_OPTION ropt = {};
		ropt.m_BackColor = 0xFFFFFFFF;
		ropt.m_ForeColor = 0xFF000000;
		ropt.m_ColorMode = PDSDK_RENDER_COLOR_NORMAL;
		render->Create(page, mat);
		render->Render(bmp, mat, &ropt);
		render->Release();

		
		
		
		const int rot = page->GetRotate() & 3;
		const int quarterTurns = (4 - rot) & 3;
		const uint8_t* px = bmp->GetPixels();
		int outW = w, outH = h;
		int outPitch = (int)bmp->GetPitch();
		std::vector<uint8_t> rotated;
		if (quarterTurns != 0) {
			RotateDibClockwise(px, w, h, outPitch, quarterTurns, rotated, outW, outH);
			px = rotated.data();
			outPitch = outW * 4;
		}

		const bool encoded = SaveDibAsJpeg(csJpg, outW, outH, outPitch, px, 90);
		bmp->Release();
		mat->Release();
		if (!encoded) {
			page->Release();
			csErr = L"cannot encode page image";
			return false;
		}

		
		
		
		
		
		
		
		
		
		
		std::vector<IPDF_PageObject*> toDelete;
		const int nObjs = page->CountPageObjects();
		for (int k = 0; k < nObjs; ++k) {
			IPDF_PageObject* obj = page->GetPageObject(k);
			if (!obj)
				continue;
			const int type = obj->GetType();
			if (type == PDF_PAGEOBJ_TEXT) {
				HidePageText(obj, 0);
			} else if (type == PDF_PAGEOBJ_IMAGE || type == PDF_PAGEOBJ_PATH ||
			           type == PDF_PAGEOBJ_SHADING || type == PDF_PAGEOBJ_INLINES) {
				toDelete.push_back(obj);
			}
		}
		for (size_t k = 0; k < toDelete.size(); ++k)
			page->DeletePageObject(toDelete[k]);

		PDSDK_FloatRect box = page->GetPageBBox();
		IPDF_PageObject* img = page->AddImage(csJpg, box.left, box.bottom,
		                                      box.right - box.left, box.top - box.bottom, 1.f);
		if (!img) {
			page->Release();
			DeleteFileW(csJpg);
			csErr = L"cannot add page image";
			return false;
		}
		page->GenerateContent();
		page->Release();
		DeleteFileW(csJpg);

		++nDone;
		if (pProgress)
			pProgress->SetCurPos((float)nDone);
	}
	DeleteFileW(csJpg);

	IPDF_Creator* creator = PDSDK_NewCreator();
	if (!creator) {
		csErr = L"cannot create writer";
		return false;
	}
	
	
	
	
	creator->Init(doc, PDF_CREATE_OBJECTSTREAM | PDF_CREATE_NO_ORIGINAL);

	unsigned char licBuf[512];
	UINT licLen = 0;
	if (AmdLoadLicenseToken(licBuf, sizeof(licBuf), licLen))
		creator->SetLicense(licBuf, licLen);

	const int ok = creator->Create(csDstPdf, NULL, NULL);
	creator->Release();
	doc->Close();

	if (!ok) {
		csErr = L"cannot write output";
		return false;
	}
	if (nDone == 0) {
		csErr = L"no page was processed";
		return false;
	}
	return true;
}

} 
