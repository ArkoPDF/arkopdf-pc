#include "pch.h"
#include "plugin_draw.h"

#include <GdiPlus.h>
#include <GdiPlusTypes.h>
#include "../SkinMgr/SkinMgr.h"                    
#include "../internalSDK/iAmdEdt_Draw.h"

#pragma comment(lib, "gdiplus.lib")

namespace amddraw
{












static Gdiplus::Graphics* g_pFrame = NULL;
static HDC                g_hFrameDC = NULL;






static void EnsureGdiplus()
{
	static bool s_bOnce = false;
	if (s_bOnce)
		return;
	s_bOnce = true;
	ULONG_PTR token = 0;
	Gdiplus::GdiplusStartupInput in;
	Gdiplus::GdiplusStartup(&token, &in, NULL);
}




static void EndP();     

static void BeginP(void* hdc)
{
	AFX_MANAGE_STATE(AfxGetAppModuleState());
	if (hdc == NULL)
		return;
	EnsureGdiplus();
	if (g_pFrame != NULL)          
		EndP();
	g_hFrameDC = (HDC)hdc;
	g_pFrame = new Gdiplus::Graphics(g_hFrameDC);
	g_pFrame->SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
}

static void EndP()
{
	AFX_MANAGE_STATE(AfxGetAppModuleState());
	if (g_pFrame == NULL)
		return;
	g_pFrame->Flush(Gdiplus::FlushIntentionSync);   
	delete g_pFrame;                                
	g_pFrame = NULL;
	g_hFrameDC = NULL;
}


static void DrawRoundRectP(void* hdc, const int* rc, float radius, float borderWidth,
                           unsigned clrBorder, int bFill, unsigned clrFill)
{
	
	AFX_MANAGE_STATE(AfxGetAppModuleState());
	if (g_pFrame == NULL || rc == NULL)
		return;
	CSkinMgr::DrawRoundRect(*g_pFrame, CRect(rc[0], rc[1], rc[2], rc[3]), radius, borderWidth,
	                        Gdiplus::Color(clrBorder), bFill ? TRUE : FALSE,
	                        Gdiplus::Color(clrFill));
	(void)hdc;   
}


static void DrawEllipseP(void* hdc, const int* rc, float borderWidth,
                         unsigned clrBorder, int bFill, unsigned clrFill)
{
	AFX_MANAGE_STATE(AfxGetAppModuleState());
	if (g_pFrame == NULL || rc == NULL)
		return;
	const Gdiplus::RectF rf((REAL)rc[0], (REAL)rc[1],
	                        (REAL)(rc[2] - rc[0]), (REAL)(rc[3] - rc[1]));
	if (bFill)
	{
		
		
		
		Gdiplus::SolidBrush br{Gdiplus::Color(clrFill)};
		g_pFrame->FillEllipse(&br, rf);
	}
	if (borderWidth > 0.0f && rf.Width > borderWidth && rf.Height > borderWidth)
	{
		
		
		const Gdiplus::RectF rb(rf.X + borderWidth / 2, rf.Y + borderWidth / 2,
		                        rf.Width - borderWidth, rf.Height - borderWidth);
		Gdiplus::Pen pen(Gdiplus::Color(clrBorder), borderWidth);
		g_pFrame->DrawEllipse(&pen, rb);
	}
	(void)hdc;
}


static void DrawLineP(void* hdc, unsigned clr, float width, int x0, int y0, int x1, int y1)
{
	AFX_MANAGE_STATE(AfxGetAppModuleState());
	if (g_pFrame == NULL)
		return;
	Gdiplus::Pen pen(Gdiplus::Color(clr), width);
	pen.SetStartCap(Gdiplus::LineCapRound);
	pen.SetEndCap(Gdiplus::LineCapRound);
	g_pFrame->DrawLine(&pen, (REAL)x0, (REAL)y0, (REAL)x1, (REAL)y1);
	(void)hdc;
}


static void DrawTextP(void* hdc, const wchar_t* text, const int* rc,
                      int bHCenter, int bEllipsis, int bSingleLine, int bAlignRight, int bAlignTop,
                      unsigned clr, const wchar_t* fontFamily, float emSize, int fontStyle)
{
	AFX_MANAGE_STATE(AfxGetAppModuleState());
	if (g_pFrame == NULL || text == NULL || rc == NULL)
		return;
	
	
	const CString csFamily = (fontFamily != NULL) ? CString(fontFamily)
	                                              : CSkinMgr::Get()->m_csFontMain;
	const Gdiplus::RectF rf((REAL)rc[0], (REAL)rc[1],
	                        (REAL)(rc[2] - rc[0]), (REAL)(rc[3] - rc[1]));
	CSkinMgr::DrawText(*g_pFrame, CString(text), rf, bHCenter, bEllipsis, bSingleLine,
	                   Gdiplus::Color(clr), csFamily, emSize, fontStyle,
	                   bAlignRight, bAlignTop);
	(void)hdc;
}

void FillTable(iAmdEdt_Draw* pOut)
{
	if (pOut == NULL || pOut->structSize != sizeof(iAmdEdt_Draw))
		return;
	pOut->Begin     = &BeginP;
	pOut->End       = &EndP;
	pOut->RoundRect = &DrawRoundRectP;
	pOut->Ellipse   = &DrawEllipseP;
	pOut->Line      = &DrawLineP;
	pOut->Text      = &DrawTextP;
}

} 
