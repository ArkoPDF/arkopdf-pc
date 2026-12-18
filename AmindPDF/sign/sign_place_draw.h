#pragma once



class CDrawObject : public CObject
{
private:
	COLORREF m_PenColor;
	int   m_iPenWidth;  
	int   m_iPenType; 
	bool  m_bFill; 

public:

	bool m_bSelected;
	long m_nStyle;
	CDrawObject() { m_bSelected = false; };

	void SetPenColor(COLORREF color);
	COLORREF GetPenColor();

	void SetPenWidth(int width) { m_iPenWidth = width; };
	int  GetPenWidth() { return  m_iPenWidth; };

	void SetPenType(int type) { m_iPenType = type; };
	int  GetPenType() { return  m_iPenType; };

	void  SetFill(bool fill) { m_bFill = fill; };
	bool GetFill() { return m_bFill; };

	virtual void Draw(CDC* pDC) = 0;
	virtual void MoveAt(CDC* pDC, long x, long y) = 0;
	virtual void NewPoint(long x, long y) = 0;
};

class CDrawLine : public CDrawObject
{
private:
	long m_x1, m_y1, m_x2, m_y2;

public:
	CDrawLine(COLORREF color = RGB(255, 0, 0), int width = 1);

	void Draw(CDC* pDC);
	void NewPoint(long x, long y);
	void MoveAt(CDC* pDC, long x, long y);
};

class CDrawCurve : public CDrawObject
{
private:
	long m_x, m_y;

public:
	CDrawCurve(COLORREF color = RGB(255, 0, 0), int width = 1);

	void NewPoint(long x, long y);
	void MoveAt(CDC* pDC, long x, long y);
	void Draw(CDC* pDC) {};
};

class CDrawRect : public CDrawObject
{
private:
	long m_x1, m_y1, m_x2, m_y2;

public:
	CDrawRect(COLORREF color = RGB(255, 0, 0), int width = 1, bool fill = false);

	void MoveAt(CDC* pDC, long x, long y);
	void  NewPoint(long x, long y);
	void Draw(CDC* pDC);

};

class CDrawSelect : public CDrawObject
{
public:
	long m_x1, m_y1, m_x2, m_y2;

public:

	void Set(CDC *pDC, long x1, long y1, long width, long heighth);
	CPoint p_maponmouse;
	CDrawSelect(COLORREF color = RGB(255, 0, 0));

	CBitmap map_select;
	CBitmap backmap;

	bool copied, maponmouse;
	bool isin(CPoint p);

	void  MoveAt(CDC* pDC, long x, long y);
	void  NewPoint(long x, long y);
	void  Clear(CDC * pDC);
	long  GetWidth() { return(m_x2 - m_x1); };
	long  GetHeight() { return(m_y2 - m_y1); };
	long  GetX() { return m_x1; };
	long  GetY() { return m_y1; };
};

class CDrawEllipse : public CDrawObject
{
private:
	long m_x1, m_y1, m_x2, m_y2;

public:
	CDrawEllipse(COLORREF color = RGB(255, 0, 0), int width = 1, bool fill = false);

	void MoveAt(CDC* pDC, long x, long y);
	void  NewPoint(long x, long y);
	void  Draw(CDC* pDC);
};

class CDrawCircle : public CDrawObject
{
private:
	long m_x1, m_y1, m_x2, m_y2;

public:
	CDrawCircle(COLORREF color = RGB(255, 0, 0), int width = 1, bool fill = false);
	void MoveAt(CDC* pDC, long x, long y);
	void  NewPoint(long x, long y);
	void  Draw(CDC* pDC);
};

#define MAXPOINTS_LINE 20

class CDrawPoly : public CDrawObject
{
private:
	CPoint m_arrPoints[MAXPOINTS_LINE];
	long m_oldx, m_oldy;

public:
	long m_nNumber;
	CDrawPoly(COLORREF color = RGB(255, 0, 0), int width = 1);

	void MoveAt(CDC* pDC, long x, long y);
	void  NewPoint(long x, long y);
	int  AddPoint(long x, long y);
	void  EndPoint(CDC* pDC);
};

typedef enum tagOBJECT_TYPE
{
	OBJ_LINE = 0,
	OBJ_RECTANGLE = 1,
	OBJ_ELLIPSE = 2,
	OBJ_FREEHAND = 3,
	MAX_OBJECT
}OBJECT_TYPE;

class CDrawSignWnd : public CWnd
{
	virtual ULONG GetGestureStatus(CPoint ptTouch) { return 0; }
public:
	CDrawSignWnd();  
	~CDrawSignWnd();
	DECLARE_DYNCREATE(CDrawSignWnd)
public:
	CImage m_image;
	
public:
	CDrawObject *GetDrawObj(int i) { return m_arrObjects[i]; };
	void SetCurrentObjType(int iObjType) { m_iObjType = iObjType; };
protected:
	BOOL m_bDrawing;
	int  m_iObjType;

	CDrawObject*  m_arrObjects[MAX_OBJECT];
	
protected:
	
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnPaint();
	
	DECLARE_MESSAGE_MAP()
};