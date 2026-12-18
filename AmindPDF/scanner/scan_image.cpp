#include "pch.h"
#include "scan_image.h"

#include <gdiplus.h>
#include <vector>
#include <algorithm>
#include <mutex>

#include "scan_types.h"

using namespace Gdiplus;

namespace scan {

namespace {

struct DibView
{
	const BYTE*				data;
	size_t					size;
	const BITMAPINFOHEADER*	hdr;
	const BYTE*				bits;
	int						width;
	int						height;
	int						bpp;
	int						stride;
	int						paletteBytes;
	bool					hasPalette;
};

bool MakeDibView(const std::vector<BYTE>& dib, DibView& v, CString& err)
{
	memset(&v, 0, sizeof(v));
	if (dib.size() < sizeof(BITMAPINFOHEADER))
	{
		err = L"Image data is too small.";
		return false;
	}
	v.data = dib.data();
	v.size = dib.size();
	v.hdr = (const BITMAPINFOHEADER*)dib.data();
	if (v.hdr->biSize < sizeof(BITMAPINFOHEADER) || v.hdr->biSize > dib.size())
	{
		err = L"Unsupported bitmap header.";
		return false;
	}
	v.width = v.hdr->biWidth;
	v.height = abs(v.hdr->biHeight);
	v.bpp = v.hdr->biBitCount;
	if (v.width <= 0 || v.height <= 0 || v.bpp <= 0 || v.bpp > 32)
	{
		err = L"Invalid bitmap size.";
		return false;
	}
	v.stride = ((v.width * v.bpp + 31) / 32) * 4;

	int palEntries = 0;
	if (v.hdr->biClrUsed > 0)
		palEntries = (int)v.hdr->biClrUsed;
	else if (v.bpp <= 8)
		palEntries = 1 << v.bpp;
	v.paletteBytes = palEntries * (int)sizeof(RGBQUAD);

	size_t offset = v.hdr->biSize + v.paletteBytes;
	v.hasPalette = (dib.size() >= offset + (size_t)v.stride * v.height);
	if (!v.hasPalette)
	{
		offset = v.hdr->biSize;
		v.paletteBytes = 0;
		if (dib.size() < offset + (size_t)v.stride * v.height)
		{
			err = L"Bitmap data is truncated.";
			return false;
		}
	}
	v.bits = dib.data() + offset;
	return true;
}

HBITMAP CreateBitmapFromDib(const DibView& v, std::vector<BYTE>& scratch, CString& err)
{
	
	scratch.assign(v.data, v.data + v.size);
	BITMAPINFOHEADER* hdr = (BITMAPINFOHEADER*)scratch.data();
	BYTE* bits = scratch.data() + hdr->biSize + v.paletteBytes;

	if (hdr->biHeight < 0)
	{
		hdr->biHeight = -hdr->biHeight;
		int stride = v.stride;
		for (int y = 0; y < v.height / 2; ++y)
		{
			BYTE* a = bits + (size_t)y * stride;
			BYTE* b = bits + (size_t)(v.height - 1 - y) * stride;
			for (int i = 0; i < stride; ++i)
				std::swap(a[i], b[i]);
		}
	}

	HBITMAP hbm = ::CreateDIBitmap(NULL, hdr, CBM_INIT, bits,
		(const BITMAPINFO*)scratch.data(), DIB_RGB_COLORS);
	if (NULL == hbm)
		err = L"Cannot create a bitmap from the scanned image.";
	return hbm;
}

int GetEncoderClsid(const WCHAR* mime, CLSID* pClsid)
{
	UINT n = 0, size = 0;
	if (GetImageEncodersSize(&n, &size) != Ok || size == 0) return -1;
	std::vector<BYTE> buf(size);
	ImageCodecInfo* pInfo = (ImageCodecInfo*)buf.data();
	if (GetImageEncoders(n, size, pInfo) != Ok) return -1;
	for (UINT i = 0; i < n; ++i)
	{
		if (wcscmp(pInfo[i].MimeType, mime) == 0)
		{
			*pClsid = pInfo[i].Clsid;
			return (int)i;
		}
	}
	return -1;
}

bool WriteAll(const CString& path, const BYTE* data, UINT nBytes, CString& err)
{
	CFile f;
	if (!f.Open(path, CFile::modeCreate | CFile::modeWrite | CFile::shareDenyWrite))
	{
		err.Format(L"Cannot write file: %s", (LPCWSTR)path);
		return false;
	}
	try
	{
		f.Write(data, nBytes);
	}
	catch (CFileException* e)
	{
		e->Delete();
		err.Format(L"Cannot write file: %s", (LPCWSTR)path);
		return false;
	}
	f.Close();
	return true;
}

int DpiToPelsPerMeter(int dpi)
{
	if (dpi < 1) dpi = 1;
	return (int)((double)dpi / 0.0254 + 0.5);
}

bool Save1bppDirect(const DibView& v, const CString& path, int dpi, CString& err)
{
	BITMAPINFOHEADER hdr = *v.hdr;
	hdr.biSize = sizeof(BITMAPINFOHEADER);
	hdr.biCompression = BI_RGB;
	hdr.biClrUsed = 2;
	hdr.biClrImportant = 2;
	hdr.biXPelsPerMeter = DpiToPelsPerMeter(dpi);
	hdr.biYPelsPerMeter = DpiToPelsPerMeter(dpi);
	int stride = ((v.width + 31) / 32) * 4;
	hdr.biSizeImage = (DWORD)stride * v.height;
	hdr.biHeight = v.hdr->biHeight;

	RGBQUAD pal[2];
	if (v.hasPalette && v.paletteBytes >= 8)
		memcpy(pal, v.bits - v.paletteBytes, 8);
	else
	{
		pal[0].rgbBlue = pal[0].rgbGreen = pal[0].rgbRed = 0;
		pal[0].rgbReserved = 0;
		pal[1].rgbBlue = pal[1].rgbGreen = pal[1].rgbRed = 255;
		pal[1].rgbReserved = 0;
	}

	BITMAPFILEHEADER fileHdr;
	memset(&fileHdr, 0, sizeof(fileHdr));
	fileHdr.bfType = 0x4D42;
	fileHdr.bfOffBits = sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER) + 8;
	fileHdr.bfSize = fileHdr.bfOffBits + hdr.biSizeImage;

	std::vector<BYTE> out(fileHdr.bfSize);
	BYTE* p = out.data();
	memcpy(p, &fileHdr, sizeof(fileHdr)); p += sizeof(fileHdr);
	memcpy(p, &hdr, sizeof(hdr)); p += sizeof(hdr);
	memcpy(p, pal, 8); p += 8;
	memcpy(p, v.bits, (size_t)stride * v.height);
	return WriteAll(path, out.data(), (UINT)out.size(), err);
}

bool Save1bppConverted(HBITMAP hbm, int width, int height, const CString& path, int dpi, CString& err)
{
	HDC hdc = ::CreateCompatibleDC(NULL);
	if (NULL == hdc)
	{
		err = L"Cannot create a device context.";
		return false;
	}
	HGDIOBJ old = ::SelectObject(hdc, hbm);

	BITMAPINFO bmi;
	memset(&bmi, 0, sizeof(bmi));
	bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
	bmi.bmiHeader.biWidth = width;
	bmi.bmiHeader.biHeight = height;
	bmi.bmiHeader.biPlanes = 1;
	bmi.bmiHeader.biBitCount = 32;
	bmi.bmiHeader.biCompression = BI_RGB;

	int stride32 = width * 4;
	std::vector<BYTE> pixels((size_t)stride32 * height);
	if (::GetDIBits(hdc, hbm, 0, height, pixels.data(), &bmi, DIB_RGB_COLORS) == 0)
	{
		::SelectObject(hdc, old);
		::DeleteDC(hdc);
		err = L"Cannot read the scanned pixels.";
		return false;
	}
	::SelectObject(hdc, old);
	::DeleteDC(hdc);

	int stride1 = ((width + 31) / 32) * 4;
	std::vector<BYTE> mono((size_t)stride1 * height, 0);
	for (int y = 0; y < height; ++y)
	{
		const BYTE* src = pixels.data() + (size_t)y * stride32;
		BYTE* dst = mono.data() + (size_t)y * stride1;
		for (int x = 0; x < width; ++x)
		{
			int b = src[x * 4 + 0];
			int g = src[x * 4 + 1];
			int r = src[x * 4 + 2];
			int lum = (r * 299 + g * 587 + b * 114) / 1000;
			if (lum >= 128)
				dst[x >> 3] |= (BYTE)(0x80 >> (x & 7));
		}
	}

	BITMAPINFOHEADER hdr;
	memset(&hdr, 0, sizeof(hdr));
	hdr.biSize = sizeof(BITMAPINFOHEADER);
	hdr.biWidth = width;
	hdr.biHeight = height;
	hdr.biPlanes = 1;
	hdr.biBitCount = 1;
	hdr.biCompression = BI_RGB;
	hdr.biSizeImage = (DWORD)mono.size();
	hdr.biXPelsPerMeter = DpiToPelsPerMeter(dpi);
	hdr.biYPelsPerMeter = DpiToPelsPerMeter(dpi);
	hdr.biClrUsed = 2;
	hdr.biClrImportant = 2;

	RGBQUAD pal[2];
	pal[0].rgbBlue = pal[0].rgbGreen = pal[0].rgbRed = 0; pal[0].rgbReserved = 0;
	pal[1].rgbBlue = pal[1].rgbGreen = pal[1].rgbRed = 255; pal[1].rgbReserved = 0;

	BITMAPFILEHEADER fileHdr;
	memset(&fileHdr, 0, sizeof(fileHdr));
	fileHdr.bfType = 0x4D42;
	fileHdr.bfOffBits = sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER) + 8;
	fileHdr.bfSize = fileHdr.bfOffBits + hdr.biSizeImage;

	std::vector<BYTE> out(fileHdr.bfSize);
	BYTE* p = out.data();
	memcpy(p, &fileHdr, sizeof(fileHdr)); p += sizeof(fileHdr);
	memcpy(p, &hdr, sizeof(hdr)); p += sizeof(hdr);
	memcpy(p, pal, 8); p += 8;
	memcpy(p, mono.data(), mono.size());
	return WriteAll(path, out.data(), (UINT)out.size(), err);
}

bool SaveJpegFromDib(const std::vector<BYTE>& dib, const DibView& v,
	const CString& path, int quality, int dpi, CString& err)
{
	std::vector<BYTE> scratch;
	HBITMAP hbm = CreateBitmapFromDib(v, scratch, err);
	if (NULL == hbm) return false;

	bool ok = false;
	Bitmap* pBmp = Bitmap::FromHBITMAP(hbm, NULL);
	if (pBmp && pBmp->GetLastStatus() == Ok)
	{
		CLSID clsid;
		if (GetEncoderClsid(L"image/jpeg", &clsid) >= 0)
		{
			EncoderParameters params;
			params.Count = 1;
			params.Parameter[0].Guid = EncoderQuality;
			params.Parameter[0].Type = EncoderParameterValueTypeLong;
			params.Parameter[0].NumberOfValues = 1;
			ULONG q = (ULONG)quality;
			params.Parameter[0].Value = &q;
			if (pBmp->Save((LPCWSTR)path, &clsid, &params) == Ok)
				ok = true;
			else
				err.Format(L"Cannot save JPEG: %s", (LPCWSTR)path);
		}
		else
			err = L"JPEG encoder is not available.";
	}
	else
		err = L"Cannot convert the scanned image.";

	delete pBmp;
	::DeleteObject(hbm);

	if (ok)
		PatchJfifDensity(path, dpi);
	return ok;
}

} 

bool EnsureGdiplus()
{
	static std::once_flag s_once;
	static bool s_ok = false;
	std::call_once(s_once, []()
	{
		GdiplusStartupInput input;
		ULONG_PTR token = 0;
		s_ok = (GdiplusStartup(&token, &input, NULL) == Ok);
	});
	return s_ok;
}

bool EncodePageFromDib(const std::vector<BYTE>& dib, const CString& outPath,
	int targetColor, int quality, int dpi, bool& bwOut, CString& err)
{
	bwOut = false;
	if (!EnsureGdiplus())
	{
		err = L"GDI+ is not available.";
		return false;
	}

	DibView v;
	if (!MakeDibView(dib, v, err))
		return false;

	bool wantBw = (targetColor == COLOR_BW) || (v.bpp == 1);
	bwOut = wantBw;

	if (wantBw)
	{
		if (v.bpp == 1)
			return Save1bppDirect(v, outPath, dpi, err);

		std::vector<BYTE> scratch;
		HBITMAP hbm = CreateBitmapFromDib(v, scratch, err);
		if (NULL == hbm) return false;
		bool ok = Save1bppConverted(hbm, v.width, v.height, outPath, dpi, err);
		::DeleteObject(hbm);
		return ok;
	}

	return SaveJpegFromDib(dib, v, outPath, quality, dpi, err);
}

bool PatchJfifDensity(const CString& path, int dpi)
{
	if (dpi < 1) dpi = 1;
	if (dpi > 65535) dpi = 65535;

	CFile f;
	if (!f.Open(path, CFile::modeReadWrite | CFile::shareDenyWrite))
		return false;
	ULONGLONG len = f.GetLength();
	if (len < 4 || len > 32ULL * 1024ULL * 1024ULL)
	{
		f.Close();
		return false;
	}
	std::vector<BYTE> buf((size_t)len);
	try
	{
		f.Read(buf.data(), (UINT)buf.size());
	}
	catch (CFileException* e)
	{
		e->Delete();
		f.Close();
		return false;
	}

	if (buf[0] != 0xFF || buf[1] != 0xD8)
	{
		f.Close();
		return false;
	}

	size_t pos = 2;
	bool found = false;
	while (pos + 4 <= buf.size() && buf[pos] == 0xFF)
	{
		BYTE marker = buf[pos + 1];
		if (marker == 0xDA || marker == 0xD9)
			break;
		if (marker == 0x00 || marker == 0xFF)
		{
			++pos;
			continue;
		}
		size_t seglen = ((size_t)buf[pos + 2] << 8) | buf[pos + 3];
		if (seglen < 2 || pos + 2 + seglen > buf.size())
			break;
		if (marker == 0xE0 && seglen >= 16 && memcmp(&buf[pos + 4], "JFIF\0", 5) == 0)
		{
			buf[pos + 11] = 1;	
			buf[pos + 12] = (BYTE)(dpi >> 8);
			buf[pos + 13] = (BYTE)(dpi & 0xFF);
			buf[pos + 14] = (BYTE)(dpi >> 8);
			buf[pos + 15] = (BYTE)(dpi & 0xFF);
			found = true;
			break;
		}
		pos += 2 + seglen;
	}

	if (!found)
	{
		static const BYTE kApp0[18] = {
			0xFF, 0xE0, 0x00, 0x10, 'J', 'F', 'I', 'F', 0x00,
			0x01, 0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
		};
		std::vector<BYTE> insert(kApp0, kApp0 + sizeof(kApp0));
		insert[12] = (BYTE)(dpi >> 8);
		insert[13] = (BYTE)(dpi & 0xFF);
		insert[14] = (BYTE)(dpi >> 8);
		insert[15] = (BYTE)(dpi & 0xFF);
		buf.insert(buf.begin() + 2, insert.begin(), insert.end());
	}

	bool ok = true;
	try
	{
		f.SeekToBegin();
		f.Write(buf.data(), (UINT)buf.size());
		f.SetLength((ULONGLONG)buf.size());
	}
	catch (CFileException* e)
	{
		e->Delete();
		ok = false;
	}
	f.Close();
	return ok;
}

} 
