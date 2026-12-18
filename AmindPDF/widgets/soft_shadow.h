
















#pragma once

#include <afxwin.h>
#include <gdiplus.h>

namespace softshadow
{


struct Layer
{
	int  offsetY;     
	int  blurRadius;  
	BYTE alpha;
};

struct Style
{
	float radius;       
	int   spread;       
	int   layerCount;
	Layer layers[2];
	BOOL  clearInside;  
	int   clearInset;   

	







	BOOL drawRing;
	Gdiplus::Color ringColor;
	int ringInset;
	Gdiplus::Color borderColor;
	float borderWidth;

	











	int   shape;
	int   thermoBall;
	int   thermoStem;
	int   thermoTotalH;
	BOOL  thermoExpandDown;
	
	int   thermoExpand;

	Style()
		: radius(5.0f), spread(12), layerCount(0), clearInside(TRUE), clearInset(1)
		, drawRing(FALSE), ringColor(0, 0, 0, 0), ringInset(2)
		, borderColor(0, 0, 0, 0), borderWidth(0.0f)
		, shape(0), thermoBall(0), thermoStem(0), thermoTotalH(0), thermoExpandDown(TRUE)
		, thermoExpand(-1)
	{
		layers[0].offsetY = layers[0].blurRadius = 0;
		layers[0].alpha = 0;
		layers[1] = layers[0];
	}
};





Style BarStyle(float radius, const Gdiplus::Color& bgColor, const Gdiplus::Color& borderColor);










Style BarStyleDirect(float radius);










Style PopupStyle(float radius, int spread);


Style HoverStyle(float radius);


Style LegacyFloatBarStyle(float radius);







void Draw(Gdiplus::Graphics& g, const CRect& rcBody, const Style& style);






class CShadowWnd
{
public:
	CShadowWnd();
	~CShadowWnd();

	
	BOOL EnsureCreated(CWnd* pOwner);
	void Dismiss();

	
	void SetStyle(const Style& style);

	




	void Follow(const CRect& rcBarScreen, BOOL bVisible, const CRect* pClipScreen = NULL);

	
	void ForceOff();

	
	void EnsureAboveOwner();

	
	void SetAppForeground(BOOL b);

	
	void SetBarWindow(HWND hBar);

	






	void SyncOwnerVisibility(BOOL bAllowHide = TRUE);

private:
	void ResetBitmap();
	void Rebuild(int w, int h);
	void UpdateZOrder();

	HWND  m_hWnd;
	HWND  m_hOwner;
	HWND  m_hBar;            
	BOOL  m_bTopmost;
	BOOL  m_bAppForeground;
	Gdiplus::Bitmap* m_pBmp;
	HBITMAP m_hDib;
	void*   m_pDibBits;
	CRect   m_rcLast;        
	BOOL    m_bLastVisible;
	CSize   m_sz;            
	Style   m_style;
	BOOL    m_bHasClip;      
	CRect   m_rcClipLast;    
	BOOL    m_bHasClipScreen;  
	CRect   m_rcClipScreenLast;
};









enum ShadowRole
{
	ShadowRole_Toolbar = 0,     
	ShadowRole_PageBar = 1,     
	ShadowRole_NavToolbar = 2,  
	ShadowRole_Count
};
CShadowWnd* SharedShadow(int role);

BOOL IsBarInActiveDoc(HWND hBar);





void SetAppForeground(BOOL b);





void Tick(BOOL bForce = FALSE);




















enum ViewBarShadowStyle
{
	ViewBarShadowStyle_Bar = 0,     
	ViewBarShadowStyle_Float = 1    
};


void RegisterViewShadowHost(HWND hView);
void UnregisterViewShadowHost(HWND hView);
BOOL IsViewShadowHost(HWND hView);





void RegisterViewBarShadow(HWND hView, HWND hBar, ViewBarShadowStyle style, float radius);











void RegisterViewBarShadowShape(HWND hView, HWND hBar, ViewBarShadowStyle style,
                                int ballDiameter, int stemWidth, int totalHeight,
                                BOOL expandDown, int expand);

void UnregisterViewBarShadow(HWND hBar);





void UpdateViewBarShadow(HWND hBar, BOOL bImmediate = FALSE);





void DrawViewBarShadows(Gdiplus::Graphics& g, HWND hView);

}   
