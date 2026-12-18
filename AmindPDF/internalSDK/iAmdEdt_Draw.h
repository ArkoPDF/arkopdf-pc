#pragma once


































































struct iAmdEdt_Draw
{
	unsigned structSize;         

	
	
	
	
	
	
	
	
	
	
	
	void (*Begin)(void* hdc);    
	void (*End)(void);           

	
	
	
	
	
	void (*RoundRect)(void* hdc, const int* rcPixels, float radius, float borderWidth,
	                  unsigned clrBorderARGB, int bFill, unsigned clrFillARGB);

	
	
	
	void (*Ellipse)(void* hdc, const int* rcPixels, float borderWidth,
	                unsigned clrBorderARGB, int bFill, unsigned clrFillARGB);

	
	
	
	
	void (*Line)(void* hdc, unsigned clrARGB, float width, int x0, int y0, int x1, int y1);

	
	
	
	
	void (*Text)(void* hdc, const wchar_t* text, const int* rcPixels,
	             int bHCenter, int bEllipsis, int bSingleLine, int bAlignRight, int bAlignTop,
	             unsigned clrARGB, const wchar_t* fontFamily, float emSize, int fontStyle);
};
