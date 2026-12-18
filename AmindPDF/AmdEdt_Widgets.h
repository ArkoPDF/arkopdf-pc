#pragma once





enum {
	NES_UNKNOW = -1,
	NES_INTEGER,
	NES_NATURALNUMBER,
	NES_FLOAT,
	NES_PERCENT
};

class CPDE_PDNumberEdit : public CEdit
{
	virtual ULONG GetGestureStatus(CPoint ptTouch) { return 0; }
	
public:
	CPDE_PDNumberEdit();

	
public:


	
public:

	
		
		
protected:
BOOL OnChildNotify(UINT message, WPARAM wParam, LPARAM lParam, LRESULT* pLResult);
	virtual void PreSubclassWindow();
	


public:
	BOOL	SetValueRange(float fMinValue, float fMaxValue);
	BOOL	SetValueRange(int nMinValue, int nMaxValue);
	BOOL	SetMaxValue(float fMaxValue);

	void	DiscardUnnecessaryZero(BOOL bDiscard = TRUE);
	TCHAR	SetSuffixChar(TCHAR cSuffix);

	BOOL	SetValue(float fValue);
	BOOL	SetValue(int nValue);
	int		GetIntegerValue(void);
	float	GetFloat(void);

	BOOL	ModifyNumberStyle(int nStyle);


	virtual ~CPDE_PDNumberEdit();
	BOOL	IsFloat(void)
	{
		return (m_nNumberStyle == NES_FLOAT);
	}
	BOOL	IsPercent(void)
	{
		return m_nNumberStyle == NES_PERCENT;
	}

	
protected:
	
	afx_msg void OnChar(UINT nChar, UINT nRepCnt, UINT nFlags);
	


	DECLARE_MESSAGE_MAP()

	void OnKillFocus(void);
BOOL OnContentChange(void);
	void Paste(void);
private:
	void RemoveZero(LPTSTR szNumber, int nLen);

	typedef union _tagNumberValue
	{
		double	fFloatValue;
		long	nIntValue;
	} NumberValue;

private:
	
	int		m_nDecimal;
	BOOL	m_bDiscardUnnecessaryZero;
	NumberValue	m_uMaxValue;
	NumberValue	m_uMinValue;
	NumberValue	m_uValue;
	BOOL	m_bDecimalPointExist;
	BOOL	m_bPercentSignExist;
	int		m_iPercentSignPos;

	double m_fPrecision;
	int m_nNumberStyle;
	TCHAR	m_nSuffixChar;
	BOOL	m_MySelfOperation;

};



enum {
	HLC_TOP = 0x00000000,
	HLC_LEFT = 0x00000000,
	HLC_MULTILINE = 0x00000000,
	HLC_BOTTOM = 0x00000001,
	HLC_RIGHT = 0x00000002,
	HLC_CENTER = 0x00000004,
	HLC_VCENTER = 0x00000008,
	HLC_SINGLELINE = 0x00000010
};
class CPDE_PD_HpperLinkCtrl : public CButton
{
	virtual ULONG GetGestureStatus(CPoint ptTouch) { return 0; }
	
public:
	CPDE_PD_HpperLinkCtrl();
	void SetUnderline(BOOL bUnderline) {
		m_bUnderline = bUnderline;
	}
	
public:
	void SetColors(COLORREF clrNormal) { m_clrNormal = clrNormal; }
	
public:

	
		
		
public:
	virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);
protected:
	virtual void PreSubclassWindow();
	


public:
	void SetCtrStyle(UINT32 uStyle, BOOL bRedraw = TRUE);
	virtual ~CPDE_PD_HpperLinkCtrl();

	
protected:
	
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg LRESULT OnMouseLeave(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnMouseHover(WPARAM wParam, LPARAM lParam);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnSetFocus(CWnd* pOldWnd);
	afx_msg void OnKillFocus(CWnd* pNewWnd);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	

	DECLARE_MESSAGE_MAP()
private:
	enum {
		HLS_NOSTATE = 0x00000000,
		HLS_MOUSEHOVER = 0x00000001,
		HLS_LBUTTON = 0x00000002,
		HLS_RBUTTON = 0x00000004,
		HLS_OWNERFOCUS = 0x00000008,
		HLS_EXECUTED = 0x00000010
	};
	COLORREF m_clrExceuted;
	COLORREF m_clrButtonDown;
	COLORREF m_clrMouseHover;
	COLORREF m_clrNormal;
	UINT32 m_uState;
	UINT32 m_uStyle;
	BOOL m_bUnderline;
	BOOL m_bExecuted;
};

class CPDE_ColorButton : public CButton
{
	virtual ULONG GetGestureStatus(CPoint ptTouch) { return 0; }
	
public:
	CPDE_ColorButton();

	
public:

	
public:

	
		
		
public:
	virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
protected:
	virtual void PreSubclassWindow();
	


public:
	COLORREF GetColor(void);
	void SetColor(COLORREF clr);
	virtual ~CPDE_ColorButton();

	
protected:
	void DrawInsideBorder(CDC *pDC, CRect* rect);
	void DoGradientFill(CDC *pDC, CRect* rect);
	
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg LRESULT OnMouseLeave(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnMouseHover(WPARAM wParam, LPARAM lParam);
	

	DECLARE_MESSAGE_MAP()
	COLORREF m_Color;
	enum {
		CBS_OVER = 0x00000001,
		CBS_FOCUS = 0x00000002,
		CBS_SELECTED = 0x00000004,
		CBS_TRACKING = 0x00000008
	};

	UINT m_uStatus;
	CBrush m_ValidBKColor;
	CBrush m_InvalidBKColor;
};


#define PROG_MODE_LOADING		1
#define PROG_MODE_CONVERTING	2
class CAmdEdt_LoadingWnd : public CWnd
{
public:
	CAmdEdt_LoadingWnd(int nMode);
	~CAmdEdt_LoadingWnd();

	enum {
		CBS_OVER = 0x00000001,
		CBS_FOCUS = 0x00000002,
		CBS_SELECTED = 0x00000004,
		CBS_TRACKING = 0x00000008
	};
	UINT m_uStatus;
	int m_nMillSecends;
protected:
	int m_nMode;
	int m_nAngle;
	CString m_csIcon;
protected:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnDestroy();
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnTimer(UINT_PTR nIDEvent);

	DECLARE_MESSAGE_MAP()


};

class CAmdEdt_ColorStatic : public CStatic
{
	virtual ULONG GetGestureStatus(CPoint ptTouch) { return 0; }
	
public:
	CAmdEdt_ColorStatic();
	~CAmdEdt_ColorStatic();
	void SetColors(COLORREF clrN, COLORREF clrOver, COLORREF clrDisable)
	{
		m_clrBgNormal = clrN; m_clrBgOver = clrOver; m_clrBgDisable = clrDisable;
	}
	void SetTextColors(COLORREF clrN, COLORREF clrOver, COLORREF clrDisable)
	{
		m_clrTextNormal = clrN; m_clrTextOver = clrOver;  m_clrTextDisable = clrDisable;
	}
	void SetBgBmp(const CString& csBg);
	void SetTextAlign(int nAlign) { m_nTextAlign = nAlign; }
	void SetSep(const CString& csSep) { m_csSep = csSep; }
	void SetUnderline(BOOL bLine) { m_bUnderLine = bLine; }
	void SetTextFont(CFont* pFont) { m_pTextFont = pFont; }
	void SetBmpIcon(IPDF_DIBitmap* pIcon) { m_pIcon = pIcon; }
public:
	
	virtual BOOL PreTranslateMessage(MSG* pMsg);
protected:
	virtual void PreSubclassWindow();
	afx_msg void OnPaint();
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg LRESULT OnMouseLeave(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnMouseHover(WPARAM wParam, LPARAM lParam);

	DECLARE_MESSAGE_MAP()
	COLORREF m_clrBgNormal;
	COLORREF m_clrBgOver;
	COLORREF m_clrBgDisable;
	COLORREF m_clrTextNormal;
	COLORREF m_clrTextOver;
	COLORREF m_clrTextDisable;
	int m_nTextAlign;
	BOOL m_bUnderLine;
	CFont* m_pTextFont;
	IPDF_DIBitmap* m_pIcon;
	BOOL m_bUseBgBmp;
	IPDF_DIBitmap* m_arrBgBmp[4];
	enum {
		CBS_OVER = 0x00000001,
		CBS_FOCUS = 0x00000002,
		CBS_SELECTED = 0x00000004,
		CBS_TRACKING = 0x00000008
	};
	CString m_csSep;
	UINT m_uStatus;
	CRect m_rcLeftCon;
	CRect m_rcRightCon;
	
	
};