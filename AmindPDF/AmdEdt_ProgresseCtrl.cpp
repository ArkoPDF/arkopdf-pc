#include "pch.h"
#include "AmdEdt_ProgresseCtrl.h"
#include "resource.h"
#include "Amd_Language.h"
#include "titlebar/mainfrm_titlebtns.h"

#include "SkinMgr/SkinMgr.h"
#include "ui_style.h"

static const double PI = 3.1415926;
#define IDC_CANCEL   10
#define IDC_TEXT     11
#define IDC_PROGRESS 12
#define SPANMARGIN	 40

LPCWSTR szEntryX = L"X";
LPCWSTR szEntryY = L"Y";

CAmdEdt_DrawManager::CAmdEdt_DrawManager(CDC& dc) : m_dc(dc)
{

}
void CAmdEdt_DrawManager::_FillGradient(CRect rect,
	COLORREF colorStart, COLORREF colorFinish,
	BOOL bHorz,
	int nStartFlatPercentage,
	int nEndFlatPercentage)
{
	if (colorStart == colorFinish)
	{
		CBrush br(colorStart);
		m_dc.FillRect(rect, &br);
		return;
	}

	if (nStartFlatPercentage > 0)
	{
		nStartFlatPercentage = min(nStartFlatPercentage, 100);

		if (bHorz)
		{
			CRect rectTop = rect;
			rectTop.bottom = rectTop.top +
				rectTop.Height() * nStartFlatPercentage / 100;
			rect.top = rectTop.bottom;

			CBrush br(colorFinish);
			m_dc.FillRect(rectTop, &br);
		}
		else
		{
			CRect rectLeft = rect;
			rectLeft.right = rectLeft.left +
				rectLeft.Width() * nStartFlatPercentage / 100;
			rect.left = rectLeft.right;

			CBrush br(colorStart);
			m_dc.FillRect(rectLeft, &br);
		}
	}

	if (nEndFlatPercentage > 0)
	{
		nEndFlatPercentage = min(nEndFlatPercentage, 100);

		if (bHorz)
		{
			CRect rectBottom = rect;
			rectBottom.top = rectBottom.bottom -
				rectBottom.Height() * nEndFlatPercentage / 100;
			rect.bottom = rectBottom.top;

			CBrush br(colorStart);
			m_dc.FillRect(rectBottom, &br);
		}
		else
		{
			CRect rectRight = rect;
			rectRight.left = rectRight.right -
				rectRight.Width() * nEndFlatPercentage / 100;
			rect.right = rectRight.left;

			CBrush br(colorFinish);
			m_dc.FillRect(rectRight, &br);
		}
	}

	if (nEndFlatPercentage + nStartFlatPercentage > 100)
	{
		ASSERT(FALSE);
		return;
	}

	
	int nShift = 6;
	int nSteps = 1 << nShift;

	for (int i = 0; i < nSteps; i++)
	{
		
		BYTE bR = (BYTE)((GetRValue(colorStart) * (nSteps - i) +
			GetRValue(colorFinish) * i) >> nShift);
		BYTE bG = (BYTE)((GetGValue(colorStart) * (nSteps - i) +
			GetGValue(colorFinish) * i) >> nShift);
		BYTE bB = (BYTE)((GetBValue(colorStart) * (nSteps - i) +
			GetBValue(colorFinish) * i) >> nShift);

		CBrush br(RGB(bR, bG, bB));

		
		CRect r2 = rect;
		if (bHorz)
		{
			r2.bottom = rect.bottom -
				((i * rect.Height()) >> nShift);
			r2.top = rect.bottom -
				(((i + 1) * rect.Height()) >> nShift);
			if (r2.Height() > 0)
				m_dc.FillRect(r2, &br);
		}
		else
		{
			r2.left = rect.left +
				((i * rect.Width()) >> nShift);
			r2.right = rect.left +
				(((i + 1) * rect.Width()) >> nShift);
			if (r2.Width() > 0)
				m_dc.FillRect(r2, &br);
		}
	}
}
void CAmdEdt_DrawManager::FillGradient(CRect rect,
	COLORREF colorStart, COLORREF colorFinish,
	BOOL bHorz,
	int nStartFlatPercentage,
	int nEndFlatPercentage)
{
	
	if(1)
	{
		_FillGradient(rect, colorStart, colorFinish, bHorz,
			nStartFlatPercentage, nEndFlatPercentage);
	}
	else
	{
		CRect rt(rect);
		rt.NormalizeRect();

		CSize size(rt.Size());
		if (size.cx == 0 || size.cy == 0)
		{
			return;
		}

		
		
		
		CDC dcMem;
		if (!dcMem.CreateCompatibleDC(&m_dc))
		{
			ASSERT(FALSE);
			return;
		}

		
		
		
		CBitmap	bmpMem;
		if (!bmpMem.CreateCompatibleBitmap(&m_dc, size.cx, size.cy))
		{
			ASSERT(FALSE);
			return;
		}

		CBitmap* pOldBmp = dcMem.SelectObject(&bmpMem);
		if (pOldBmp == NULL)
		{
			return;
		}

		COLORREF* pBits;
		HBITMAP hmbpDib = CreateBitmap_32(size, (LPVOID*)&pBits);

		if (hmbpDib == NULL || pBits == NULL)
		{
			ASSERT(FALSE);
			return;
		}

		dcMem.SelectObject(hmbpDib);

		CAmdEdt_DrawManager dm(dcMem);
		dm._FillGradient(CRect(CPoint(0, 0), size), colorStart, colorFinish, bHorz,
			nStartFlatPercentage, nEndFlatPercentage);

		int sizeImage = size.cx * size.cy;
		for (int i = 0; i < sizeImage; i++)
		{
			*pBits |= 0xFF000000;
			pBits++;
		}

		
		
		

		m_dc.BitBlt(rt.left, rt.top, size.cx, size.cy, &dcMem, 0, 0, SRCCOPY);

		dcMem.SelectObject(pOldBmp);
		DeleteObject(hmbpDib);
		bmpMem.DeleteObject();	
	}
}

void CAmdEdt_DrawManager::FillGradient2(CRect rect, COLORREF colorStart, COLORREF colorFinish,
	int nAngle)
{
	if (rect.Width() <= 0 || rect.Height() <= 0)
	{
		return;
	}

	if (colorStart == colorFinish)
	{
		CBrush br(colorStart);
		m_dc.FillRect(rect, &br);
		return;
	}

	
	
	
	switch (nAngle)
	{
	case 0:
	case 360:
		FillGradient(rect, colorStart, colorFinish, FALSE);
		return;

	case 90:
		FillGradient(rect, colorStart, colorFinish, TRUE);
		return;

	case 180:
		FillGradient(rect, colorFinish, colorStart, FALSE);
		return;

	case 270:
		FillGradient(rect, colorFinish, colorStart, TRUE);
		return;
	}

	
	
	
	CDC dcMem;
	if (!dcMem.CreateCompatibleDC(&m_dc))
	{
		ASSERT(FALSE);
		return;
	}

	CBitmap	bmpMem;
	if (!bmpMem.CreateCompatibleBitmap(&m_dc, rect.Width(), rect.Height()))
	{
		ASSERT(FALSE);
		return;
	}

	CBitmap* pOldBmp = dcMem.SelectObject(&bmpMem);
	if (pOldBmp == NULL)
	{
		return;
	}

	CPen* pOldPen = (CPen*)dcMem.SelectStockObject(NULL_PEN);

	int nShift = 6;
	int nSteps = 1 << nShift;

	const double fAngle = PI * (nAngle + 180) / 180;
	const int nOffset = (int)(cos(fAngle) * rect.Height());
	const int nTotalWidth = rect.Width() + abs(nOffset);

	const int xStart = nOffset > 0 ? -nOffset : 0;

	for (int i = 0; i < nSteps; i++)
	{
		
		BYTE bR = (BYTE)((GetRValue(colorStart) * (nSteps - i) +
			GetRValue(colorFinish) * i) >> nShift);
		BYTE bG = (BYTE)((GetGValue(colorStart) * (nSteps - i) +
			GetGValue(colorFinish) * i) >> nShift);
		BYTE bB = (BYTE)((GetBValue(colorStart) * (nSteps - i) +
			GetBValue(colorFinish) * i) >> nShift);

		CBrush br(RGB(bR, bG, bB));

		int x11 = xStart + ((i * nTotalWidth) >> nShift);
		int x12 = xStart + (((i + 1) * nTotalWidth) >> nShift);

		if (x11 == x12)
		{
			continue;
		}

		int x21 = x11 + nOffset;
		int x22 = x21 + (x12 - x11);

		POINT points[4];
		points[0].x = x11;
		points[0].y = 0;
		points[1].x = x12;
		points[1].y = 0;
		points[2].x = x22;
		points[2].y = rect.Height();
		points[3].x = x21;
		points[3].y = rect.Height();

		CBrush* pOldBrush = dcMem.SelectObject(&br);
		dcMem.Polygon(points, 4);
		dcMem.SelectObject(pOldBrush);
	}

	dcMem.SelectObject(pOldPen);

	
	
	
	m_dc.BitBlt(rect.left, rect.top, rect.Width(), rect.Height(), &dcMem, 0, 0, SRCCOPY);
	dcMem.SelectObject(pOldBmp);
	bmpMem.DeleteObject();	
}

void CAmdEdt_DrawManager::Fill4ColorsGradient(CRect rect,
	COLORREF colorStart1, COLORREF colorFinish1,
	COLORREF colorStart2, COLORREF colorFinish2,
	BOOL bHorz,
	int nPercentage)	
{
	nPercentage = min(max(0, nPercentage), 100);

	CRect rectFirst = rect;
	CRect rectSecond = rect;

	if (!bHorz)
	{
		rectFirst.right = rectFirst.left + rectFirst.Width() * nPercentage / 100;
		rectSecond.left = rectFirst.right;
	}
	else
	{
		rectFirst.bottom = rectFirst.top + rectFirst.Height() * nPercentage / 100;
		rectSecond.top = rectFirst.bottom;
	}

	FillGradient(rectFirst, colorStart1, colorFinish1, bHorz);
	FillGradient(rectSecond, colorStart2, colorFinish2, bHorz);
}

BOOL CAmdEdt_DrawManager::DrawGradientRing(CRect rect,
	COLORREF colorStart, COLORREF colorFinish,
	COLORREF colorBorder,
	int nAngle ,
	int nWidth,
	COLORREF clrFace )
{
	int cx = rect.Width();
	int cy = rect.Height();

	if (cx <= 4 || cy <= 4)
	{
		
		
		
		return FALSE;
	}

	int xOrig = rect.left;
	int yOrig = rect.top;

	
	
	
	CDC dcMem;
	if (!dcMem.CreateCompatibleDC(&m_dc))
	{
		ASSERT(FALSE);
		return FALSE;
	}

	CBitmap	bmpMem;
	if (!bmpMem.CreateCompatibleBitmap(&m_dc, cx, cy))
	{
		ASSERT(FALSE);
		return FALSE;
	}

	CBitmap* pOldBmp = dcMem.SelectObject(&bmpMem);
	if (pOldBmp == NULL)
	{
		return FALSE;
	}

	COLORREF* pBits;
	HBITMAP hmbpDib = CreateBitmap_32(CSize(cx, cy), (LPVOID*)&pBits);

	if (hmbpDib == NULL || pBits == NULL)
	{
		ASSERT(FALSE);
		return FALSE;
	}

	dcMem.SelectObject(hmbpDib);
	dcMem.BitBlt(0, 0, cx, cy, &m_dc, rect.left, rect.top, SRCCOPY);

	rect.OffsetRect(-xOrig, -yOrig);

	const int xCenter = (rect.left + rect.right) / 2;
	const int yCenter = (rect.top + rect.bottom) / 2;

	const int nSteps = 360;
	const double fDelta = 2. * PI / nSteps;
	const double fStart = PI * nAngle / 180;
	const double fFinish = fStart + 2. * PI;

	double rDelta = (double)(.5 + GetRValue(colorFinish) - GetRValue(colorStart)) / nSteps * 2;
	double gDelta = (double)(.5 + GetGValue(colorFinish) - GetGValue(colorStart)) / nSteps * 2;
	double bDelta = (double)(.5 + GetBValue(colorFinish) - GetBValue(colorStart)) / nSteps * 2;

	for (int nLevel = 0; nLevel < nWidth; nLevel++)
	{
		int i = 0;
		const int nRadius = min(rect.Width(), rect.Height()) / 2;
		const int nRectDelta = rect.Width() - rect.Height();

		if (clrFace != (COLORREF)-1 && nLevel == 0)
		{
			
			
			
			CBrush brFill(clrFace);
			CBrush* pOldBrush = dcMem.SelectObject(&brFill);
			CPen* pOldPen = (CPen*)dcMem.SelectStockObject(NULL_PEN);

			if (nRectDelta == 0)	
			{
				dcMem.Ellipse(rect);
			}
			else if (nRectDelta > 0)	
			{
				dcMem.Ellipse(rect.left, rect.top, rect.left + rect.Height(), rect.bottom);
				dcMem.Ellipse(rect.right - rect.Height(), rect.top, rect.right, rect.bottom);
				dcMem.Rectangle(rect.left + rect.Height() / 2, rect.top, rect.right - rect.Height() / 2, rect.bottom);
			}
			else	
			{
				dcMem.Ellipse(rect.left, rect.top, rect.right, rect.top + rect.Width());
				dcMem.Ellipse(rect.left, rect.bottom - rect.Width(), rect.right, rect.bottom);
				dcMem.Rectangle(rect.left, rect.top + rect.Width() / 2, rect.right, rect.bottom - rect.Width() / 2);
			}

			dcMem.SelectObject(pOldBrush);
			dcMem.SelectObject(pOldPen);
		}

		int xPrev = -1;
		int yPrev = -1;

		for (double fAngle = fStart; fAngle < fFinish + fDelta; fAngle += fDelta, i++)
		{
			const int nStep = fAngle <= (fFinish + fStart) / 2 ? i : nSteps - i;

			const BYTE bR = (BYTE)max(0, min(255, (.5 + rDelta * nStep + GetRValue(colorStart))));
			const BYTE bG = (BYTE)max(0, min(255, (.5 + gDelta * nStep + GetGValue(colorStart))));
			const BYTE bB = (BYTE)max(0, min(255, (.5 + bDelta * nStep + GetBValue(colorStart))));

			COLORREF color = nLevel == 0 && colorBorder != -1 ?
				colorBorder : RGB(bR, bG, bB);

			double dx = 
0;
			double dy = 0;

			int x = xCenter + (int)(dx + cos(fAngle) * nRadius);
			int y = yCenter + (int)(dy + sin(fAngle) * nRadius);

			if (nRectDelta > 0)
			{
				if (x > xCenter)
				{
					x += (int)(.5 * nRectDelta);
				}
				else
				{
					x -= (int)(.5 * nRectDelta);
				}

				if (xPrev != -1 && (xPrev > xCenter) != (x > xCenter))
				{
					for (int x1 = min(x, xPrev); x1 < max(x, xPrev); x1++)
					{
						SetPixel(pBits, cx, cy, x1, y, color);
					}
				}
			}
			else if (nRectDelta < 0)
			{
				if (y > yCenter)
				{
					y -= (int)(.5 * nRectDelta);
				}
				else
				{
					y += (int)(.5 * nRectDelta);
				}

				if (yPrev != -1 && (yPrev > yCenter) != (y > yCenter))
				{
					for (int y1 = min(y, yPrev); y1 < max(y, yPrev); y1++)
					{
						SetPixel(pBits, cx, cy, x, y1, color);
					}
				}
			}

			SetPixel(pBits, cx, cy, x, y, color);

			xPrev = x;
			yPrev = y;
		}

		rect.DeflateRect(1, 1);
	}


	
	
	
	m_dc.BitBlt(xOrig, yOrig, cx, cy, &dcMem, 0, 0, SRCCOPY);

	dcMem.SelectObject(pOldBmp);
	DeleteObject(hmbpDib);
	bmpMem.DeleteObject();	

	return TRUE;
}

BOOL CAmdEdt_DrawManager::DrawShadow(CRect rect, int nDepth,
	int iMinBrightness, int iMaxBrightness,
	CBitmap* pBmpSaveBottom,
	CBitmap* pBmpSaveRight,
	COLORREF clrBase,
	BOOL bRightShadow)
{
	if (nDepth <= 0 || rect.IsRectEmpty())
	{
		return TRUE;
	}

	int cx = rect.Width();
	int cy = rect.Height();

	const BOOL bIsLeft = !bRightShadow;

	if (pBmpSaveRight != NULL && pBmpSaveRight->GetSafeHandle() != NULL &&
		pBmpSaveBottom != NULL && pBmpSaveBottom->GetSafeHandle() != NULL)
	{
		
		
		
		
		m_dc.DrawState(CPoint(
			bIsLeft ? rect.left - nDepth : rect.right,
			rect.top),
			CSize(nDepth, cy + nDepth),
			pBmpSaveRight, DSS_NORMAL);

		m_dc.DrawState(CPoint(
			bIsLeft ? rect.left - nDepth : rect.left,
			rect.bottom),
			CSize(cx + nDepth, nDepth),
			pBmpSaveBottom, DSS_NORMAL);
		return TRUE;
	}

	ASSERT(pBmpSaveRight == NULL || pBmpSaveRight->GetSafeHandle() == NULL);
	ASSERT(pBmpSaveBottom == NULL || pBmpSaveBottom->GetSafeHandle() == NULL);

	
	
	
	CDC dcMem;
	if (!dcMem.CreateCompatibleDC(&m_dc))
	{
		ASSERT(FALSE);
		return FALSE;
	}

	
	
	
	CBitmap	bmpMem;
	if (!bmpMem.CreateCompatibleBitmap(&m_dc, cx + nDepth, cy + nDepth))
	{
		ASSERT(FALSE);
		return FALSE;
	}

	CBitmap* pOldBmp = dcMem.SelectObject(&bmpMem);
	if (pOldBmp == NULL)
	{
		return FALSE;
	}

	COLORREF* pBits;
	HBITMAP hmbpDib = CreateBitmap_32(CSize(cx + nDepth, cy + nDepth), (LPVOID*)&pBits);

	if (hmbpDib == NULL || pBits == NULL)
	{
		ASSERT(FALSE);
		return FALSE;
	}

	dcMem.SelectObject(hmbpDib);
	dcMem.BitBlt(0, 0, cx + nDepth, cy + nDepth, &m_dc,
		bIsLeft ? rect.left - nDepth : rect.left,
		rect.top, SRCCOPY);

	BOOL bOldAlgorithm = TRUE;











	if (bOldAlgorithm)
	{
		
		
		
		
		
		
		
		
		
		
		
		

		
		
		int iShadowOffset = (iMaxBrightness - iMinBrightness) / nDepth;

		
		
		for (int c = 0; c < nDepth; c++)
		{
			
			for (int y = cy; y < cy + (nDepth - c); y++)
			{
				SetAlphaPixel(pBits, rect, c + nDepth, y,
					iMaxBrightness - ((nDepth - c) * (iShadowOffset)), nDepth, clrBase, bIsLeft);
			}

			
			for (int x = nDepth + (nDepth - c); x < cx + c; x++)
			{
				SetAlphaPixel(pBits, rect, x, cy + c,
					iMaxBrightness - ((c) * (iShadowOffset)), nDepth, clrBase, bIsLeft);
			}

			
			for (int y1 = nDepth + (nDepth - c); y1 < cy + c + 1; y1++)
			{
				SetAlphaPixel(pBits, rect, cx + c, y1,
					iMaxBrightness - ((c) * (iShadowOffset)),
					nDepth, clrBase, bIsLeft);
			}

			
			for (int x1 = cx; x1 < cx + (nDepth - c); x1++)
			{
				SetAlphaPixel(pBits, rect, x1, c + nDepth,
					iMaxBrightness - ((nDepth - c) * (iShadowOffset)),
					nDepth, clrBase, bIsLeft);
			}
		}
	}

	
	
	
	m_dc.BitBlt(bIsLeft ? rect.left - nDepth : rect.left,
		rect.top,
		cx + nDepth, cy + nDepth, &dcMem, 0, 0, SRCCOPY);

	
	
	
	if (pBmpSaveRight != NULL)
	{
		pBmpSaveRight->CreateCompatibleBitmap(&m_dc, nDepth + 1, cy + nDepth);

		dcMem.SelectObject(pBmpSaveRight);
		dcMem.BitBlt(0, 0, nDepth, cy + nDepth,
			&m_dc, bIsLeft ? 0 : rect.right, rect.top, SRCCOPY);
	}

	if (pBmpSaveBottom != NULL)
	{
		pBmpSaveBottom->CreateCompatibleBitmap(&m_dc, cx + nDepth, nDepth + 1);

		dcMem.SelectObject(pBmpSaveBottom);
		dcMem.BitBlt(0, 0, cx + nDepth, nDepth, &m_dc,
			bIsLeft ? rect.left - nDepth : rect.left,
			rect.bottom, SRCCOPY);
	}

	dcMem.SelectObject(pOldBmp);
	DeleteObject(hmbpDib);
	bmpMem.DeleteObject();	
	if (pBmpSaveBottom)
	{
		pBmpSaveBottom->DeleteObject();
	}
	if (pBmpSaveRight)
	{
		pBmpSaveRight->DeleteObject();
	}

	return TRUE;
}

HBITMAP CAmdEdt_DrawManager::CreateBitmap_32(const CSize& size, void** pBits)
{
	ASSERT(0 < size.cx);
	ASSERT(0 != size.cy);

	if (pBits != NULL)
	{
		*pBits = NULL;
	}

	if (size.cx <= 0 || size.cy == 0)
	{
		return NULL;
	}

	BITMAPINFO bi = { 0 };

	
	bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
	bi.bmiHeader.biWidth = size.cx;
	bi.bmiHeader.biHeight = size.cy;
	bi.bmiHeader.biSizeImage = size.cx * abs(size.cy);
	bi.bmiHeader.biPlanes = 1;
	bi.bmiHeader.biBitCount = 32;
	bi.bmiHeader.biCompression = BI_RGB;

	LPVOID pData = NULL;
	HBITMAP hbmp = ::CreateDIBSection(NULL, &bi, DIB_RGB_COLORS, &pData, NULL, 0);

	if (pData != NULL && hbmp != NULL && pBits != NULL)
	{
		*pBits = pData;
	}

	return hbmp;
}

HBITMAP CAmdEdt_DrawManager::CreateBitmap_32(HBITMAP bitmap, COLORREF clrTransparent)
{
	if (bitmap == NULL)
	{
		ASSERT(FALSE);
		return NULL;
	}

	BITMAP bmp;
	if (::GetObject(bitmap, sizeof(BITMAP), &bmp) == 0)
	{
		ASSERT(FALSE);
		return NULL;
	}

	if (bmp.bmBits == NULL)
	{
		ASSERT(FALSE);
		return NULL;
	}

	int nHeight = bmp.bmHeight;
	LPVOID lpBits = NULL;
	HBITMAP hbmp = CreateBitmap_32(CSize(bmp.bmWidth, nHeight), &lpBits);
	nHeight = abs(nHeight);

	if (hbmp != NULL)
	{
		DWORD nSizeImage = bmp.bmWidth * nHeight;

		if (bmp.bmBitsPixel == 32)
		{
			memcpy(lpBits, bmp.bmBits, nSizeImage * 4);
		}
		else
		{
			CDC dcSrc;
			dcSrc.CreateCompatibleDC(NULL);
			HBITMAP hbmpSrc = (HBITMAP)dcSrc.SelectObject(bitmap);

			if (hbmpSrc != NULL)
			{
				CDC dcDst;
				dcDst.CreateCompatibleDC(NULL);
				HBITMAP hbmpDst = (HBITMAP)dcDst.SelectObject(hbmp);

				dcDst.BitBlt(0, 0, bmp.bmWidth, nHeight, &dcSrc, 0, 0, SRCCOPY);

				dcDst.SelectObject(hbmpDst);
				dcSrc.SelectObject(hbmpSrc);

				COLORREF* pBits = (COLORREF*)lpBits;
				if (clrTransparent == -1)
				{
					for (DWORD i = 0; i < nSizeImage; i++)
					{
						*pBits |= 0xFF000000;
						pBits++;
					}
				}
				else
				{
					COLORREF clrTrans = RGB(GetBValue(clrTransparent),
						GetGValue(clrTransparent),
						GetRValue(clrTransparent));

					for (DWORD i = 0; i < nSizeImage; i++)
					{
						if (*pBits != clrTrans)
						{
							*pBits |= 0xFF000000;
						}
						else
						{
							*pBits = (COLORREF)0;
						}

						pBits++;
					}
				}
			}
		}
	}

	return hbmp;
}

void CAmdEdt_DrawManager::SetAlphaPixel(COLORREF* pBits,
	CRect rect, int x, int y,
	int percent, int m_iShadowSize,
	COLORREF clrBase,
	BOOL bIsRight)
{
	
	y = (rect.Height() + m_iShadowSize) - y;

	COLORREF* pColor = (COLORREF*)(bIsRight ?
		(pBits + (rect.Width() + m_iShadowSize) * (y + 1) - x) :
		(pBits + (rect.Width() + m_iShadowSize) * y + x));

	*pColor = PixelAlpha(*pColor, percent);

	if (clrBase == (COLORREF)-1)
	{
		return;
	}

	*pColor = RGB(min(255, (3 * GetRValue(*pColor) + GetBValue(clrBase)) / 4),
		min(255, (3 * GetGValue(*pColor) + GetGValue(clrBase)) / 4),
		min(255, (3 * GetBValue(*pColor) + GetRValue(clrBase)) / 4));
}

COLORREF CAmdEdt_DrawManager::PixelAlpha(COLORREF srcPixel, int percent)
{
	
	
	
	
	
	
	
	
	
	
	

	COLORREF clrFinal = RGB(min(255, (GetRValue(srcPixel) * percent) / 100),
		min(255, (GetGValue(srcPixel) * percent) / 100),
		min(255, (GetBValue(srcPixel) * percent) / 100));

	
	return (clrFinal);

}

static inline int AdjustChannel(int nValue, double nPercent)
{
	int nNewValue = (int)(.5 + nPercent * nValue);
	if (nValue == 0 && nPercent > 1.)
	{
		nNewValue = (int)(.5 + (nPercent - 1.) * 255);
	}

	return min(nNewValue, 255);
}

COLORREF CAmdEdt_DrawManager::PixelAlpha(COLORREF srcPixel, double percentR, double percentG, double percentB)
{
	COLORREF clrFinal = RGB(AdjustChannel(GetRValue(srcPixel), percentR),
		AdjustChannel(GetGValue(srcPixel), percentG),
		AdjustChannel(GetBValue(srcPixel), percentB));

	return (clrFinal);

}

















COLORREF CAmdEdt_DrawManager::PixelAlpha(COLORREF srcPixel, COLORREF dstPixel, int percent)
{
	int ipercent = 100 - percent;
	COLORREF clrFinal = RGB((GetRValue(srcPixel) * percent + GetRValue(dstPixel) * ipercent) / 100,
		(GetGValue(srcPixel) * percent + GetGValue(dstPixel) * ipercent) / 100,
		(GetBValue(srcPixel) * percent + GetBValue(dstPixel) * ipercent) / 100);

	return (clrFinal);

}

void CAmdEdt_DrawManager::SetPixel(COLORREF* pBits, int cx, int cy, int x, int y,
	COLORREF color)
{
	
	y = cy - y;

	int nOffset = cx * y + x;
	if (nOffset < cx * cy)
	{
		COLORREF* pColor = (COLORREF*)(pBits + nOffset);
		*pColor = RGB(GetBValue(color), GetGValue(color), GetRValue(color));
	}
}




CProgressStatic::CProgressStatic()
{
}

CProgressStatic::~CProgressStatic()
{

}

BEGIN_MESSAGE_MAP(CProgressStatic, CStatic)
	
	ON_WM_PAINT()
	ON_WM_CTLCOLOR_REFLECT()
	
END_MESSAGE_MAP()



void CProgressStatic::OnPaint()
{
	CPaintDC dc(this); 
}

HBRUSH CProgressStatic::CtlColor(CDC* pDC, UINT nCtlColor)
{
	
	pDC->SetTextColor(CSkinMgr::Get()->m_clrText91.ToCOLORREF());
	pDC->SetBkColor(CSkinMgr::Get()->m_clrDlgBg.ToCOLORREF());
	return (HBRUSH)GetStockObject(NULL_BRUSH);
}




CAmdEdt_ProgressCtrl::CAmdEdt_ProgressCtrl()
{
	
	SetStartColor(CSkinMgr::Get()->m_clrProgPaneProg.ToCOLORREF());
	SetEndColor(CSkinMgr::Get()->m_clrProgPaneProg.ToCOLORREF());
	SetBkColor(CSkinMgr::Get()->m_clrProgPaneProgBg.ToCOLORREF());
	SetTextColor(CSkinMgr::Get()->m_clrWhiter.ToCOLORREF());
	
	m_bShowPercent = FALSE;
	m_pFont = NULL;
}

CAmdEdt_ProgressCtrl::~CAmdEdt_ProgressCtrl()
{
	if (m_pFont){
		m_pFont->DeleteObject();
		delete m_pFont;

	}
}


BEGIN_MESSAGE_MAP(CAmdEdt_ProgressCtrl, CProgressCtrl)
	
	ON_WM_ERASEBKGND()
	ON_WM_PAINT()
	ON_MESSAGE(PBM_SETPOS, OnSetPos)
	ON_MESSAGE(PBM_STEPIT, OnStepIt)
	ON_MESSAGE(PBM_SETSTEP, OnSetStep)
	
END_MESSAGE_MAP()




LRESULT CAmdEdt_ProgressCtrl::OnSetPos(WPARAM newPos, LPARAM)
{
	return Default();
}

LRESULT CAmdEdt_ProgressCtrl::OnSetStep(WPARAM nStepInc, LPARAM)
{
	return Default();
}

LRESULT CAmdEdt_ProgressCtrl::OnStepIt(WPARAM, LPARAM)
{
	return Default();
}


BOOL CAmdEdt_ProgressCtrl::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;
}
class CProgressCtrlMemDC : public CDC
{
public:
	CProgressCtrlMemDC(CDC* pDC)
	{
		m_pDC = pDC;
		m_pOldBitmap = NULL;
		m_bMemDC = !pDC->IsPrinting();
		if (m_bMemDC){
			pDC->GetClipBox(&m_rect);
			CreateCompatibleDC(pDC);
			m_bitmap.CreateCompatibleBitmap(pDC, m_rect.Width(), m_rect.Height());
			m_pOldBitmap = SelectObject(&m_bitmap);
			SetWindowOrg(m_rect.left, m_rect.top);
		}
		else		
		{
			m_bPrinting = pDC->m_bPrinting;
			m_hDC = pDC->m_hDC;
			m_hAttribDC = pDC->m_hAttribDC;
		}
	}
	CProgressCtrlMemDC* operator->() { return this; }
	operator CProgressCtrlMemDC*() { return this; }
	virtual ~CProgressCtrlMemDC()
	{
		if (m_bMemDC){
			m_pDC->BitBlt(m_rect.left, m_rect.top, m_rect.Width(), m_rect.Height(),
				this, m_rect.left, m_rect.top, SRCCOPY);
			SelectObject(m_pOldBitmap);
		}
		else
		{
			m_hDC = m_hAttribDC = NULL;
		}
	}

private:
	CBitmap	m_bitmap;
	CBitmap*	m_pOldBitmap;
	CDC*	m_pDC;
	CRect	m_rect;
	BOOL	m_bMemDC;


};
void CAmdEdt_ProgressCtrl::DrawGradient(CPaintDC *pDC, const RECT &rectClient, const int &nMaxWidth)
{
	RECT	rectFill;		
	float	fStep;			
	CBrush	brush;			
	CProgressCtrlMemDC	memDC(pDC);

	int		r, g, b;
	float	rStep, gStep, bStep;
	
	r = GetRValue(m_clrEnd) - GetRValue(m_clrStart);
	g = GetGValue(m_clrEnd) - GetGValue(m_clrStart);
	b = GetBValue(m_clrEnd) - GetBValue(m_clrStart);
	
	int	nSteps = max(abs(r), max(abs(g), abs(b)));
	
	if (nSteps == 0) nSteps = 1;
	fStep = (float)rectClient.right / (float)nSteps;
	
	rStep = r / (float)nSteps;
	gStep = g / (float)nSteps;
	bStep = b / (float)nSteps;

	r = GetRValue(m_clrStart);
	g = GetGValue(m_clrStart);
	b = GetBValue(m_clrStart);

	
	for (int iOnBand = 0; iOnBand < nSteps; iOnBand++){
		::SetRect(&rectFill,
			
			(int)(iOnBand*fStep),
			0,
			(int)((iOnBand + 1)*fStep),
			rectClient.bottom + 1);

		VERIFY(brush.CreateSolidBrush(RGB(r + rStep * iOnBand, g + gStep * iOnBand, b + bStep * iOnBand)));
		memDC.FillRect(&rectFill, &brush);
		VERIFY(brush.DeleteObject());
		
		if (rectFill.right > nMaxWidth)
		{
			::SetRect(&rectFill, rectFill.right, 0, rectClient.right, rectClient.bottom);
			VERIFY(brush.CreateSolidBrush(m_clrBkGround));
			memDC.FillRect(&rectFill, &brush);
			VERIFY(brush.DeleteObject());
			return;
		}
	}
}


void CAmdEdt_ProgressCtrl::OnPaint()
{
	CPaintDC dc(this); 
	CRect rcClient;
	this->GetClientRect(rcClient);
	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(&dc, rcClient.Width(), rcClient.Height());
	memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);
	memDC.FillSolidRect(rcClient, CSkinMgr::Get()->m_clrProgPaneBg.ToCOLORREF());

	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);

	
	int nLower, nUpper;
	GetRange(nLower, nUpper);
	int nPos;
	nPos = GetPos();
	if (nPos < nLower || nPos > nUpper)
	{
		CRect rect;
		GetClientRect(rect);
		CBrush brush;
		brush.CreateSolidBrush(::GetSysColor(COLOR_3DFACE));
		memDC.FillRect(&rect, &brush);
		brush.DeleteObject();
		return;
	}

	CRect rectClient;
	GetClientRect(rectClient);
	
	int maxWidth = (float)nPos / (float)nUpper*(float)rectClient.Width();
	maxWidth = max(maxWidth, rectClient.Height());
	CRect rectFill(rectClient.left, rectClient.top, rectClient.left + (LONG)maxWidth, rectClient.bottom);

	
	
	





	CSkinMgr::FilleRect(g, rectClient, pSkinMgr->m_clrProgPaneBg);
	
	CSkinMgr::DrawCircleRect_H(g, rectClient, 1, pSkinMgr->m_clrProgPaneProgBg, TRUE, pSkinMgr->m_clrProgPaneProgBg);
	CSkinMgr::DrawCircleRect_H(g, rectFill, 1, pSkinMgr->m_clrProgPaneProg, TRUE, pSkinMgr->m_clrProgPaneProg);
	
	

	
	
	if (m_bShowPercent)
	{
		CString percent;
		percent.Format(L"%d%%", (int)(100 * (float)nPos / nUpper));
		if (NULL == m_pFont)
		{
			m_pFont = new CFont;
			
			m_pFont->CreateFont(14, 0, 0, 0, FW_NORMAL, FALSE, FALSE, 0,
				DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
				DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, FONT_MAIN_USED);
		}
		CFont* pOldFont = dc.SelectObject(m_pFont);
		
		
		const int nCenterX = (rectClient.left + rectClient.right) / 2;
		COLORREF clrPercent = RGB(255, 255, 255);
		if (rectClient.left + (int)maxWidth < nCenterX) {
			clrPercent = pSkinMgr->m_clrText61.ToCOLORREF();
		}
		memDC.SetTextColor(clrPercent);
		memDC.SetBkMode(TRANSPARENT);
		memDC.DrawText(percent, &rectClient, DT_VCENTER | DT_CENTER | DT_SINGLELINE);
		memDC.SelectObject(pOldFont);
	}
	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	memDC.DeleteDC();
	
}





CAmdEdt_ProgressPanel::CAmdEdt_ProgressPanel()
{
	m_uStatus = 0;
	m_nBlendAplah = 0;
	m_pBackGround = NULL;
	CommonConstruct();
}

CAmdEdt_ProgressPanel::CAmdEdt_ProgressPanel(CWnd* pParent, LPCWSTR pszTitle, BOOL bSmooth , BOOL bMainFramWnd , BOOL bShowCancelButton)
{
	m_uStatus = 0;
	m_nBlendAplah = 0;
	m_pBackGround = NULL;

	CommonConstruct();
	m_strTitle = pszTitle;
	m_bMainFramWnd = bMainFramWnd;

	Create(pParent, pszTitle, bSmooth, bShowCancelButton);
}

void CAmdEdt_ProgressPanel::CommonConstruct()
{

	m_hRenenableWnd = NULL;

	m_nNumTextLines = 1;
	m_nPrevPos = 0;
	m_nPrevPercent = 0;
	m_nStep = 1;
	m_nMinValue = 0;
	m_nMaxValue = 100;

	m_strTitle = L"Progress";
	
	m_strCancelLabel = L" Cancel ";
	m_bCancelled = FALSE;
	m_bModal = FALSE;

	m_bPersistantPosition = TRUE;   

	m_bMainFramWnd = TRUE;
	m_pOldFocusWnd = NULL;

	m_bShowCancelButton = FALSE;
}

CAmdEdt_ProgressPanel::~CAmdEdt_ProgressPanel()
{
	DestroyWindow();
}

BOOL CAmdEdt_ProgressPanel::OnNcCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (!CWnd::OnNcCreate(lpCreateStruct))
		return FALSE;
	CFrameWnd* pTopFrm = GetTopLevelFrame();
	if (pTopFrm && pTopFrm->GetExStyle()& WS_EX_LAYOUTRTL)
	{
		if ((lpCreateStruct->dwExStyle &  WS_EX_LAYOUTRTL) == 0)
			ModifyStyleEx(0, WS_EX_LAYOUTRTL);
	}
	return TRUE;
}
void CAmdEdt_ProgressPanel::OnLButtonUp(UINT nFlags, CPoint point)
{
	CRect rcBtn;
	m_pBtnCancel->GetRect(rcBtn);
	if (rcBtn.PtInRect(point)) {
		m_pBtnCancel->LButtonUp(point);
	}
	CWnd::OnLButtonUp(nFlags, point);
}
void CAmdEdt_ProgressPanel::OnLButtonDown(UINT nFlags, CPoint point)
{
	CRect rcBtn;
	m_pBtnCancel->GetRect(rcBtn);
	if (rcBtn.PtInRect(point)) {
		m_pBtnCancel->LButtonDown(point);
	}
	CWnd::OnLButtonDown(nFlags, point);
}

void CAmdEdt_ProgressPanel::OnMouseMove(UINT nFlags, CPoint point)
{
	CWnd::OnMouseMove(nFlags, point);
	CRect rcBtn;
	m_pBtnCancel->GetRect(rcBtn);
	if (rcBtn.PtInRect(point)) {
		m_pBtnCancel->MouseHover();
	}
	else {
		m_pBtnCancel->MouseLeave();
	}
}
LRESULT CAmdEdt_ProgressPanel::OnMouseLeave(WPARAM wParam, LPARAM lParam)
{
	m_pBtnCancel->MouseLeave();
	return 0;
}
LRESULT CAmdEdt_ProgressPanel::OnMouseHover(WPARAM wParam, LPARAM lParam)
{
	return 0;
}

BOOL CAmdEdt_ProgressPanel::Create(CWnd* pParent, LPCWSTR pszTitle, BOOL bSmooth , BOOL bShowCancelButton)
{
	BOOL bSuccess;
	m_pOldFocusWnd = GetFocus();
	
	CString csClassName = AfxRegisterWndClass(CS_OWNDC | CS_HREDRAW | CS_VREDRAW,
		::LoadCursor(NULL, IDC_APPSTARTING),
		CBrush(::GetSysColor(COLOR_BTNFACE)));
	

	
	CSkinMgr* pSkinFont = CSkinMgr::Get();
	HDC hdcFont = ::GetDC(pParent ? pParent->GetSafeHwnd() : NULL);
	int nFontH = -MulDiv((int)(pSkinFont->m_fMainBarFontSize * 10.0f),
		::GetDeviceCaps(hdcFont, LOGPIXELSY), 720);
	if (pParent) ::ReleaseDC(pParent->GetSafeHwnd(), hdcFont);
	else ::ReleaseDC(NULL, hdcFont);
	m_font.CreateFont(nFontH, 0, 0, 0, FW_NORMAL, FALSE, FALSE, 0,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, pSkinFont->m_csFontMain);
		
	if (!pParent)
		pParent = AfxGetMainWnd();

	
	bSuccess = CreateEx(0, 
		csClassName,                       
		pszTitle,                          
		WS_POPUP,     
		0, 0,                               
		20, 20,                           
		pParent->GetSafeHwnd(),            
		0,                                 
		NULL);
	if (!bSuccess)
		return FALSE;

	
	CRect TempRect(0, 0, 10, 10);

	bSuccess = m_Text.Create(L"", WS_CHILD | WS_VISIBLE | SS_NOPREFIX | SS_LEFTNOWORDWRAP,
		TempRect, this, IDC_TEXT);
	if (!bSuccess)
		return FALSE;

	DWORD dwProgressStyle = WS_CHILD | WS_VISIBLE;
#ifdef PBS_SMOOTH    
	if (bSmooth)
		dwProgressStyle |= PBS_SMOOTH;
#endif
	bSuccess = m_wndProgress.Create(dwProgressStyle, TempRect, this, IDC_PROGRESS);
	if (!bSuccess)
		return FALSE;
	m_wndProgress.ShowPercent(TRUE);
	m_pBtnCancel = new CAmdEdt_TitleBtn;
	m_pBtnCancel->ShowTitle(FALSE);
	
	
	IPDF_DIBitmap* pBmp = CSkinMgr::Get()->GetTitleBarIcon(ICON_TITLEBAR_CLOSE);
	m_pBtnCancel->SetBmps(pBmp);
	m_pBtnCancel->CreateButton(NULL, NULL, CRect(0, 0, 0, 0), this, this, L"", IDC_CANCEL);
	m_bShowCancelButton = bShowCancelButton;
	m_pBtnCancel->m_bTransparent = FALSE;
	
	Color clr = CSkinMgr::Get()->GetTitleBarBtnHoveringClr();
	m_pBtnCancel->SetHoveringBg(clr);
	


	m_Text.SetFont(&m_font, TRUE);
	
	
	SetWindowSize(m_nNumTextLines, 320);
	SetWindowOrgPos();

	BuildBackground();

	Show();

	return TRUE;
}


void CAmdEdt_ProgressPanel::SetWindowOrgPos()
{
	CWnd * parent = NULL;
	if (m_bMainFramWnd)
	{
		parent = GetParent();
	}
	else
		parent = GetParent()->GetParent();
	CRect parentrect, rect;
	parent->GetWindowRect(&parentrect);
	GetClientRect(&rect);
	







	{
		SetWindowPos(NULL, parentrect.right - rect.Width() - SPANMARGIN,
			parentrect.bottom - rect.Height() - SPANMARGIN - 5, 0, 0, SWP_NOSIZE | SWP_NOZORDER);
	}
}

BOOL CAmdEdt_ProgressPanel::GoModal(LPCWSTR pszTitle , BOOL bSmooth )
{
	CWnd *pMainWnd = AfxGetMainWnd();

	if (!::IsWindow(m_hWnd) && !Create(pMainWnd, pszTitle, bSmooth))
		return FALSE;

	
	CWnd * wnd = this;
	do {
		CWnd * parent = wnd->GetParent();

		
		
		
		if (!parent || !parent->IsWindowEnabled()) {
			m_hRenenableWnd = wnd->GetSafeHwnd();
			::EnableWindow(m_hRenenableWnd, FALSE);
			break;
		}
		wnd = parent;
	} while (1);

	
	EnableWindow(TRUE);

	m_bModal = TRUE;

	return TRUE;
}

void CAmdEdt_ProgressPanel::SetWindowSize(int nNumTextLines, int nWindowWidth )
{
	int nMargin = 18;
	int nSpace = 12;
	int w = 0; int h = 0;

	
	CRect rcTitle;
	CDC* pDC = GetDC();
	if (pDC)
	{
		CFont* pOldFont = pDC->SelectObject(&m_font);
		CString str;
		m_Text.GetWindowText(str);

		if (str.IsEmpty()) {
			str = L"M";
			for (int i = 0; i < nNumTextLines - 1; i++)
				str += L"\nM";
		}
		pDC->DrawText(str, rcTitle, DT_CALCRECT | DT_NOCLIP | DT_NOPREFIX);
		pDC->SelectObject(pOldFont);
		ReleaseDC(pDC);

	}

	int wBtn = 0; int hBtn = 0;
	m_pBtnCancel->CalcSize(wBtn, hBtn);
	int nMinWidth = rcTitle.Width() + 2 * nMargin + nSpace + wBtn;
	int n = nWindowWidth;
	if (nWindowWidth < nMinWidth) {
		n = nMinWidth;
	}
	w = n;

	h += nMargin;
	h += rcTitle.Height();
	h += nSpace;
	int yProg = h;
	h += hBtn/2;
	h += nMargin;

	CRect rcWnd;
	
	GetWindowRect(rcWnd);
	rcWnd.right = rcWnd.left + w;
	rcWnd.bottom = rcWnd.top + h;
	MoveWindow(rcWnd);

	CRect rcClient;
	GetClientRect(rcClient);

	int wProg = w - 2 * nMargin;
	CRect rcProg = rcClient;
	rcProg.left = nMargin;
	rcProg.right = rcProg.left + wProg;
	rcProg.top = yProg;
	rcProg.bottom = rcProg.top + hBtn/2;
	rcProg.InflateRect(0, 1);

	m_wndProgress.MoveWindow(rcProg);
	
	int nTitleH = rcTitle.Height();
	m_Text.GetWindowRect(&rcTitle);
	ScreenToClient(&rcTitle);
	rcTitle.left += nMargin;
	rcTitle.right = (rcClient.right - nMargin - wBtn);
	rcTitle.top = rcClient.top + nMargin;
	rcTitle.bottom = rcTitle.top + nTitleH;
	m_Text.MoveWindow(rcTitle);

	int top = rcTitle.top / 2;
	CRect rcBtn(rcClient.right - nMargin/2 - wBtn, top, rcClient.right - nMargin/2, top + hBtn);
	m_pBtnCancel->SetRect(rcBtn);
}

void CAmdEdt_ProgressPanel::Clear()
{
	SetText(L"");
	SetPos(0);
	m_bCancelled = FALSE;
	m_nPrevPos = 0;

	if (::IsWindow(GetSafeHwnd()))
		UpdateWindow();
}

void CAmdEdt_ProgressPanel::Hide()
{
	if (!::IsWindow(GetSafeHwnd()))
		return;

	if (IsWindowVisible())
	{
		ShowWindow(SW_HIDE);
		ModifyStyle(WS_VISIBLE, 0);
	}
}

void CAmdEdt_ProgressPanel::Show()
{
	if (!::IsWindow(GetSafeHwnd()))
		return;

	if (!IsWindowVisible())
	{
		ModifyStyle(0, WS_VISIBLE);
		ShowWindow(SW_SHOWNA);
		RedrawWindow(NULL, NULL, RDW_ALLCHILDREN | RDW_ERASE | RDW_FRAME | RDW_INVALIDATE | RDW_UPDATENOW);
	}
}

void CAmdEdt_ProgressPanel::SetRange(int nLower, int nUpper, int nStep )
{
	if (!::IsWindow(GetSafeHwnd()))
		return;

	
	
	
	
#ifdef PBM_SETRANGE32
	ASSERT(-0x7FFFFFFF <= nLower && nLower <= 0x7FFFFFFF);
	ASSERT(-0x7FFFFFFF <= nUpper && nUpper <= 0x7FFFFFFF);
	m_wndProgress.SendMessage(PBM_SETRANGE32, (WPARAM)nLower, (LPARAM)nUpper);
#else
	ASSERT(0 <= nLower && nLower <= 65535);
	ASSERT(0 <= nUpper && nUpper <= 65535);
	m_wndProgress.SetRange(nLower, nUpper);
#endif

	m_nMaxValue = nUpper;
	m_nMinValue = nLower;
	m_nStep = nStep;

	m_wndProgress.SetStep(nStep);
}

int CAmdEdt_ProgressPanel::OffsetPos(int nPos)
{
	if (!::IsWindow(GetSafeHwnd()))
		return m_nPrevPos;

	Show();

	return SetPos(m_nPrevPos + nPos);
}

int CAmdEdt_ProgressPanel::StepIt()
{
	if (!::IsWindow(GetSafeHwnd()))
		return m_nPrevPos;

	Show();

	return SetPos(m_nPrevPos + m_nStep);
}

int CAmdEdt_ProgressPanel::SetStep(int nStep)
{
	int nOldStep = m_nStep;
	m_nStep = nStep;
	if (!::IsWindow(GetSafeHwnd()))
		return nOldStep;

	return m_wndProgress.SetStep(nStep);
}

int CAmdEdt_ProgressPanel::SetPos(int nPos)
{
#ifdef PBM_SETRANGE32
	ASSERT(-0x7FFFFFFF <= nPos && nPos <= 0x7FFFFFFF);
#else
	ASSERT(0 <= nPos && nPos <= 65535);
#endif

	if (!::IsWindow(GetSafeHwnd()))
		return m_nPrevPos;

	Show();

	CString strTitle;
	int nPercentage;

	m_nPrevPos = nPos;

	if (m_nMaxValue > m_nMinValue)
		nPercentage = (int)(((nPos - m_nMinValue)*100.0) / (m_nMaxValue - m_nMinValue) + 0.5);
	else
		nPercentage = 0;

	if (nPercentage != m_nPrevPercent)
	{
		m_nPrevPercent = nPercentage;
		strTitle.Format(L"%s [%d%%]", (LPCWSTR)m_strTitle, nPercentage);
		SetWindowText(strTitle);
		m_wndProgress.SetPos(nPos);
		m_wndProgress.Invalidate();
	}

	return 0;
}

int CAmdEdt_ProgressPanel::GetPos()
{
	return m_wndProgress.GetPos();
}

void CAmdEdt_ProgressPanel::SetText(LPCWSTR fmt, ...)
{
	if (!::IsWindow(GetSafeHwnd()))
		return;
	CString stroldText;
	CString strText(fmt);
	m_Text.GetWindowText(stroldText);
	stroldText.TrimRight();
	stroldText.TrimLeft();
	int length = stroldText.GetLength() - strText.GetLength();
	if (length > 0)
	{
		CString cs = fmt;
		for (int i = 0; i <= length + 20; i++){
			cs += L"  ";
		}
	
		fmt = (LPCWSTR)cs;
		va_list args;
		wchar_t buffer[512];

		va_start(args, fmt);
		vswprintf(buffer, fmt, args);
		va_end(args);
		m_Text.SetWindowText(buffer);
	}
	else
	{
		va_list args;
		wchar_t buffer[512];

		va_start(args, fmt);
		vswprintf(buffer, fmt, args);
		va_end(args);
		m_Text.SetWindowText(buffer);
	}
}

BEGIN_MESSAGE_MAP(CAmdEdt_ProgressPanel, CWnd)
	
	ON_WM_ERASEBKGND()
	ON_WM_NCCREATE()
	ON_WM_PAINT()
	ON_WM_LBUTTONUP()
	ON_WM_LBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_MESSAGE(WM_MOUSELEAVE, OnMouseLeave)
	ON_MESSAGE(WM_MOUSEHOVER, OnMouseHover)
	
	ON_BN_CLICKED(IDC_CANCEL, OnCancel)
END_MESSAGE_MAP()

BOOL CAmdEdt_ProgressPanel::OnEraseBkgnd(CDC* pDC)
{
	
	return TRUE;
























}

void CAmdEdt_ProgressPanel::OnCancel()
{
	m_bCancelled = TRUE;
	Hide();
	CWnd *pWnd = GetParent();
	if (pWnd && ::IsWindow(pWnd->m_hWnd)) {
		pWnd->SetForegroundWindow();
		pWnd->SendMessage(NOTIFY_PARENT_CANCEL, 0, 0);
	}
		
}

void CAmdEdt_ProgressPanel::CopyBackground(IPDF_DIBitmap* pBackground)
{
	if (m_pBackGround) {
		m_pBackGround->DeleteObject();
		delete m_pBackGround;
	}
	CRect rcClient;
	this->GetClientRect(&rcClient);

	
	m_pBackGround = new CBitmap;
	CDC bkDC;
	CDC* pDC = GetDC();
	bkDC.CreateCompatibleDC(pDC);
	m_pBackGround->CreateCompatibleBitmap(pDC, rcClient.Width(), rcClient.Height());
	bkDC.SelectObject(m_pBackGround);
	bkDC.SetBkMode(TRANSPARENT);


	CDC bkDC2;
	bkDC2.CreateCompatibleDC(pDC);
	CBitmap bmp;
	bmp.CreateCompatibleBitmap(pDC, pBackground->GetWidth(), pBackground->GetHeight());
	bkDC2.SelectObject(&bmp);
	bkDC2.SetBkMode(TRANSPARENT);

	IPDF_WindowsDevice* pWinDCBack = PDSDK_CreateWindowsDevice();
	if (pWinDCBack) {

		pWinDCBack->Attach(bkDC2.GetSafeHdc());
		pWinDCBack->SetDIBits(pBackground, 0, 0);
		pWinDCBack->Release();
	}


	CWnd* pParent = this->GetParent();
	if (pParent) {
		CRect rcWnd;
		this->GetWindowRect(&rcWnd);
		pParent->ScreenToClient(&rcWnd);
		bkDC.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &bkDC2, rcWnd.left, rcWnd.top, SRCCOPY);
	}

	ReleaseDC(pDC);
	bkDC.DeleteDC();
	bmp.DeleteObject();
	bkDC2.DeleteDC();
}


void CAmdEdt_ProgressPanel::CopyBackground(CDC* pParentDC)
{
	if (m_pBackGround) {
		m_pBackGround->DeleteObject();
		delete m_pBackGround;
	}
	
	m_pBackGround = new CBitmap;
	CWnd* pParent = this->GetParent();
	if (pParent) {
		CRect rcClient;
		this->GetClientRect(&rcClient);
		CDC bkDC;
		CDC* pDC = GetDC();
		bkDC.CreateCompatibleDC(pDC);
		m_pBackGround->CreateCompatibleBitmap(pDC, rcClient.Width(), rcClient.Height());
		bkDC.SelectObject(m_pBackGround);
		bkDC.SetBkMode(TRANSPARENT);


		CRect rcWnd;
		this->GetWindowRect(&rcWnd);
		pParent->ScreenToClient(&rcWnd);

		bkDC.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), pParentDC, rcWnd.left, rcWnd.top, SRCCOPY);


		ReleaseDC(pDC);
		bkDC.DeleteDC();
	}
}
void CAmdEdt_ProgressPanel::BuildBackground()
{
	
	if (m_pBackGround) {
		m_pBackGround->DeleteObject();
		delete m_pBackGround;
		m_pBackGround = NULL;
	}
	
	m_pBackGround = new CBitmap;
	CWnd* pParent = this->GetParent();
	if (pParent) {
		CRect rcClient;
		this->GetClientRect(&rcClient);
		CDC bkDC;
		CDC* pDC = GetDC();
		bkDC.CreateCompatibleDC(pDC);
		m_pBackGround->CreateCompatibleBitmap(pDC, rcClient.Width(), rcClient.Height());
		bkDC.SelectObject(m_pBackGround);
		bkDC.SetBkMode(TRANSPARENT);


		CRect rcWnd;
		this->GetWindowRect(&rcWnd);
		pParent->ScreenToClient(&rcWnd);
		CDC* pParentDC = pParent->GetDC();
		
		
		
		bkDC.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), pParentDC, rcWnd.left, rcWnd.top, SRCCOPY);
		
		pParent->ReleaseDC(pParentDC);

		ReleaseDC(pDC);
		bkDC.DeleteDC();
	}
}

static void _DrawRoundRectange(Gdiplus::Graphics& g, float x, float y, float Width, float Height, float arcSize, Gdiplus::Color lineColor, float lineWidth, BOOL fillPath, Gdiplus::Color fillColor)
{
	
	float hew = Width / arcSize / 2;
	float heh = Height / arcSize / 2;

	
	if (fabs(hew - heh) > 10)
	{
		hew = heh = hew > heh ? heh : hew;
	}

	
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);


	
	Gdiplus::GraphicsPath roundRectPath;

	
	roundRectPath.AddLine(x + hew, y, x + Width - hew, y);  
	roundRectPath.AddArc(x + Width - 2 * hew, y, 2 * hew, 2 * heh, 270, 90); 

	roundRectPath.AddLine(x + Width, y + heh, x + Width, y + Height - heh);  
	roundRectPath.AddArc(x + Width - 2 * hew, y + Height - 2 * heh, 2 * hew, 2 * heh, 0, 90); 

	roundRectPath.AddLine(x + Width - hew, y + Height, x + hew, y + Height);  
	roundRectPath.AddArc(x, y + Height - 2 * heh, 2 * hew, 2 * heh, 90, 90); 

	roundRectPath.AddLine(x, y + Height - heh, x, y + heh);  
	roundRectPath.AddArc(x, y, 2 * hew, 2 * heh, 180, 90); 

	
	if (fillPath)
	{
		if (fillColor.GetAlpha() == 0)
		{
			fillColor = lineColor; 
		}

		
		Gdiplus::SolidBrush brush(fillColor);

		
		g.FillPath(&brush, &roundRectPath);
	}
	
	Gdiplus::Pen pen(lineColor, lineWidth);
	
	g.DrawPath(&pen, &roundRectPath);
}
void CAmdEdt_ProgressPanel::OnPaint()
{
	
	CPaintDC dc(this); 
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CRect rcClient;
	GetClientRect(rcClient);
	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(&dc, rcClient.Width(), rcClient.Height());
	CBitmap* pOldBmp = memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);
	memDC.FillSolidRect(rcClient, pSkinMgr->m_clrProgPaneBg.ToCOLORREF());

	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	pWinDC->Attach(memDC.GetSafeHdc());

	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);

	
	if (m_pBackGround) {
		CDC bkDC;
		bkDC.CreateCompatibleDC(&dc);
		bkDC.SelectObject(m_pBackGround);
		bkDC.SetBkMode(TRANSPARENT);
		memDC.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &bkDC, 0, 0, SRCCOPY);
		bkDC.DeleteDC();
	}
	
	
	CRect rcRealClient = rcClient;
	
	rcRealClient.DeflateRect(6, 6);
	CSkinMgr::DrawRoundRect(g, rcRealClient, 6, 1, pSkinMgr->m_clrBottomViewBarBorder,
		TRUE, pSkinMgr->m_clrProgPaneBg);
	CRect rcText = rcClient;
	rcText.left += 12;
	rcText.top += 12;
	rcText.bottom = rcText.top + 20;



	
	if (m_pBtnCancel && m_bShowCancelButton) {
		m_pBtnCancel->DrawButton(g, &memDC, pWinDC);
	}







	
	CSkinMgr::DrawShadow(pWinDC, rcClient, rcRealClient);

	pWinDC->Release();

	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);

	if (pOldBmp) {
		memDC.SelectObject(pOldBmp);
	}
	memBmp.DeleteObject();
	memDC.DeleteDC();
}


BOOL CAmdEdt_ProgressPanel::DestroyWindow()
{
	if (m_pBackGround) {
		m_pBackGround->DeleteObject();
	
		m_pBackGround = NULL;
	}
	if (m_bModal)
	{
		m_bModal = FALSE;
		CWnd * parent = GetParent();

		
		
		
		::EnableWindow(parent->GetSafeHwnd(), TRUE);

	}

	BOOL bRet = CWnd::DestroyWindow();
	if (m_pOldFocusWnd && ::IsWindow(m_pOldFocusWnd->m_hWnd))
		m_pOldFocusWnd->SetFocus();
	return bRet;
}




void CAmdEdt_ProgressPanel::PeekAndPump(BOOL bCancelOnESCkey )
{
	if (m_bModal && ::GetFocus() != m_hWnd)
		SetFocus();

	MSG msg;
	while (!m_bCancelled && ::PeekMessage(&msg, NULL, 0, 0, PM_NOREMOVE))
	{
		if (bCancelOnESCkey && (msg.message == WM_CHAR) && (msg.wParam == VK_ESCAPE))
			OnCancel();

		
		if (m_bModal && (msg.message == WM_LBUTTONUP))
		{
			CRect rect;
			m_pBtnCancel->GetRect(rect);
			if (rect.PtInRect(msg.pt))
				OnCancel();
		}
		
		if (!this->PumpMessage())
		{
			::PostQuitMessage(0);
			return;
		}
	}
}

BOOL CAmdEdt_ProgressPanel::PumpMessage()
{
	_AFX_THREAD_STATE *pState = AfxGetThreadState();

	if (!::GetMessage(&(pState->m_msgCur), NULL, NULL, NULL))
	{
		
		
		return FALSE;
	}


	

	if (pState->m_msgCur.message != WM_KICKIDLE)
	{
		::TranslateMessage(&(pState->m_msgCur));
		::DispatchMessage(&(pState->m_msgCur));
	}
	return TRUE;
}

BOOL CAmdEdt_ProgressPanel::DoCancel(BOOL beKill)
{
	if (beKill)
		OnCancel();
	else
		m_bCancelled = TRUE;
	return TRUE;
}