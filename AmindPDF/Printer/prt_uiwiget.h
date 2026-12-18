#pragma once

#include <afxtempl.h>
#include "prt_define.h"
#include "../Amd_Define.h"


#define DISPLAY_SLOW		0
#define DISPLAY_MEDIUM		1
#define DISPLAY_FAST		2

#define BACKGROUND_COLOR        0
#define TOP_LEVEL_TITLE_COLOR	1
#define TOP_LEVEL_GROUP_COLOR   2
#define GROUP_TITLE_COLOR       3
#define NORMAL_TEXT_COLOR		4

#define TOP_LEVEL_TITLE_HEIGHT	0		
#define TOP_LEVEL_GROUP_HEIGHT  1     
#define GROUP_TITLE_HEIGHT    	2     
#define	NORMAL_TEXT_HEIGHT		3

#define TOP_LEVEL_TITLE			0   
#define TOP_LEVEL_GROUP         1   
#define GROUP_TITLE           	2   
#define DISPLAY_BITMAP			3   

#define GRADIENT_NONE			0
#define GRADIENT_RIGHT_DARK		1
#define GRADIENT_RIGHT_LIGHT	2
#define GRADIENT_LEFT_DARK		3
#define GRADIENT_LEFT_LIGHT		4



#define DROPM_DRAGENTER				WM_USER + 1976
#define DROPM_DRAGOVER				WM_USER + 1977
#define DROPM_DROP					WM_USER + 1978
#define DROPM_DROPEX				WM_USER + 1979
#define DROPM_DRAGLEAVE				WM_USER + 1980




#define  CUSTOM_RANGE_USER_MSG    WM_COMMAND
#define  CUSTOM_RNAGE_LINE_COUNT 3
#define  CUSTOM_RANGE_NUM_MAX   0x7FFF 
#define  CUSTOM_RNAGE_NUM_MIN   0
#define  CUSTOM_RANGE_NUM   0

class CPDE_PrinterPageRangeEdit: public CEdit
{
	
public:
	CPDE_PrinterPageRangeEdit();
	void InitProvider(iAmdEdt_PrintProvider*	pReader_PrintProvider);
protected:
	int  m_nNumFrom;
	int  m_nNumTo;
	int  m_nCurrNum;
	int  m_nTempCurrNum;
	
	double m_dbNumFrom;
	double m_dbNumTo;
	double m_dbCurrNum;
	double m_dbTempCurrNum;

	double m_dbStepNum;
	int	   m_nStepNum;

	int  m_nUserMsg;   
	BOOL m_bLock;   

	iAmdEdt_PrintProvider*	m_pReader_PrintProvider;

	int m_nType;
	
public:	
	BOOL m_bIsDouble;
	BOOL m_bUserKillInput;

	void RE_Init      (long nNumFrom=CUSTOM_RNAGE_NUM_MIN,long nNumTo =CUSTOM_RANGE_NUM_MAX,
		long nNum=CUSTOM_RANGE_NUM,    int nUserMsg=CUSTOM_RANGE_USER_MSG);
	void RE_InitDB	(double dbNumFrom =0.0, double dbNumTo=100.0 ,double dbNum=0.0, int nUserMsg=CUSTOM_RANGE_USER_MSG);
	void RE_InitDB_Units (double dbNumFrom =0.0, double dbNumTo=100.0 ,double dbNum=0.0, int nType=UNIT_POINT, int nUserMsg=CUSTOM_RANGE_USER_MSG);
	
	void RE_SetRange  (long nNumFrom,long nNumTo);
	void RE_SetRangeDB  (double dbNumFrom, double dbNumTo);
	void RE_SetRangeDB_Units (double dbNumFrom, double dbNumTo);

	void RE_SetUserMsg(int nUserMsg);
	
	BOOL RE_GetLineNum(int nLine ,long &nNum);
	BOOL RE_GetFirstLineNum(long &nNum);
	BOOL RE_GetLineNumDB(int nLine, double &dbNum);
	BOOL RE_GetFirstLineNumDB(double &dbNum);
	BOOL RE_GetLineNumDB_Units(int nLine, double &dbNum);
	BOOL RE_GetFirstLineNumDB_Units(double &dbNum);
	
	int  RE_GetCurrentLineNum();
	
	void  RE_SetNum(long nNum);
	long  RE_GetNum();
	void RE_SetNumDB(double dbNum);
	double RE_GetDBNum();
	void RE_SetNumDB_Units(double dbNum);
	double RE_GetDBNum_Units();
	
	void RE_SetLineNum(int nLine,long nNum);
	void RE_SetFirstLineNum(long nNum);
	void RE_SetLineNumDB(int nLine, double dbNum);
	void RE_SetFirstLineNumDB(double dbNum);
	void RE_SetLineNumDB_Units(int nLine, double dbNum);
	void RE_SetFirstLineNumDB_Units(double dbNum);
	
	BOOL RE_IsLock(){return this->m_bLock;}

	void RE_SetStepNum(int nStepNum);	
	void RE_SetStepNumDB(double dbStepNum);
	void RE_SetStepNumDB_Units(double dbStepNum=0.001);

	void ChangeNum(BOOL beKillFocus=FALSE);
	void DoChangeInputNum();
	
	
public:
	
	
	
public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	
	
public:
	virtual ~CPDE_PrinterPageRangeEdit();
	
protected:
	
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
	afx_msg void OnChange();
	afx_msg void OnSetFocus(CWnd * pWnd);
	afx_msg void OnKillFocus(CWnd* pNewWnd);
	
	DECLARE_MESSAGE_MAP()
};






#ifndef	FX_BTN_OK
#define	FX_BTN_OK						0
#endif
#ifndef	FX_BTN_INVALIDRESOURCE
#define	FX_BTN_INVALIDRESOURCE			1
#endif
#ifndef	FX_BTN_FAILEDMASK
#define	FX_BTN_FAILEDMASK				2
#endif
#ifndef	FX_BTN_INVALIDINDEX
#define	FX_BTN_INVALIDINDEX				3
#endif
#ifndef	FX_BTN_INVALIDALIGN
#define	FX_BTN_INVALIDALIGN				4
#endif
#ifndef	FX_BTN_BADPARAM
#define	FX_BTN_BADPARAM					5
#endif

class IPDF_DIBitmap;

class CPDE_PrinterBmpBtn :public CButton
{
virtual ULONG GetGestureStatus(CPoint ptTouch) { return 0;}
	public:
    CPDE_PrinterBmpBtn();
	virtual ~CPDE_PrinterBmpBtn();

	
    enum	{	FX_ALIGN_HORIZ	= 0,			
				FX_ALIGN_VERT,					
				FX_ALIGN_HORIZ_RIGHT			
			};

	enum	{	FX_BTN_COLOR_BK_IN	= 0,		
				FX_BTN_COLOR_FG_IN,				
				FX_BTN_COLOR_BK_OUT,				
				FX_BTN_COLOR_FG_OUT,				
				FX_BTN_COLOR_BK_FOCUS,			
				FX_BTN_COLOR_FG_FOCUS,			

				FX_BTN_MAX_COLORS
			};

	typedef struct _STRUCT_BITMAPS
	{
		HBITMAP		hBitmap;		
		DWORD		dwWidth;		
		DWORD		dwHeight;		
		HBITMAP		hMask;			
		COLORREF	crTransparent;	
	} STRUCT_BITMAPS;
	
public:
	
	




	void  SetBitmaps(IPDF_DIBitmap* pFXBitmapIn, IPDF_DIBitmap* pFXBitmapOut,IPDF_DIBitmap* pFXBitmapDisabled);	
	DWORD SetBitmaps(int nBitmapIn,          COLORREF crTransColorIn,	             
		             int nBitmapOut = NULL,  COLORREF crTransColorOut = 0,
					 int nBitmapDisable=NULL,COLORREF crTransColorDisable=0);
	DWORD SetBitmaps(HBITMAP hBitmapIn,             COLORREF crTransColorIn, 
		             HBITMAP hBitmapOut = NULL,     COLORREF crTransColorOut = 0,
					 HBITMAP hBitmapDisable = NULL, COLORREF crTransColorDisable = 0);

	DWORD SetBitmapInfo(STRUCT_BITMAPS &bmpinfo,HBITMAP hBitmap,COLORREF crTransColor);

	DWORD SetDefaultColors(BOOL bRepaint = TRUE);
	DWORD SetColor(BYTE byColorIndex, COLORREF crColor, BOOL bRepaint = TRUE);
	DWORD GetColor(BYTE byColorIndex, COLORREF* crpColor);
	DWORD OffsetColor(BYTE byColorIndex, short shOffset, BOOL bRepaint = TRUE);
	HBITMAP CreateBitmapMask(HBITMAP hSourceBitmap, DWORD dwWidth, DWORD dwHeight, COLORREF crTransColor);
	
	void  PrepareImageRect(BOOL bHasTitle, RECT* rpItem, CRect* rpTitle, BOOL bIsPressed, DWORD dwWidth, DWORD dwHeight, CRect* rpImage);
	void  CancelHover();
	void  FreeResources(BOOL bCheckForNULL = TRUE);
	DWORD OnDrawBackground(CDC* pDC, LPCRECT pRect);
	DWORD OnDrawBorder(CDC* pDC, LPCRECT pRect);
	void  DrawBitmap(CDC* pDC, BOOL bHasTitle, RECT *rItem, CRect *rCaption, BOOL bIsPressed, BOOL bIsDisabled);
public:
	
    
	protected:
	virtual LRESULT DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	virtual void PreSubclassWindow();
	virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);
	
	IPDF_DIBitmap*	m_pFX_BitmapList[3];
	STRUCT_BITMAPS	m_csBitmaps[3];
	
	HCURSOR		m_hCursor;			
	
	int			m_nCheck;			
	UINT		m_nTypeStyle;		
	
	BOOL		m_bShowDisabledBitmap;
	BOOL		m_bHasDisableBitmap;
	
	BOOL		m_bUseFXDIB;
	BOOL		m_bIsFlat;			
	BOOL		m_bMouseOnButton;	
	BOOL		m_bIsPressed;		
	BOOL		m_bIsFocused;		
	BOOL		m_bIsDisabled;		
	BOOL		m_bIsDefault;		
	BOOL		m_bIsCheckBox;		
	BYTE		m_byAlign;			
	BOOL		m_bDrawBorder;		
	BOOL		m_bDrawFlatFocus;	
	COLORREF	m_crColors[FX_BTN_MAX_COLORS];	

	protected:
	
		
	afx_msg BOOL OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message);
	afx_msg void OnKillFocus(CWnd* pNewWnd);
	afx_msg BOOL OnClicked();

	afx_msg void OnEnable(BOOL bEnable);
	
	DECLARE_MESSAGE_MAP()

};











class CPDE_PrinterGradientProgressCtrl : public CProgressCtrl
{
virtual ULONG GetGestureStatus(CPoint ptTouch) { return 0;}
	
public:
	CPDE_PrinterGradientProgressCtrl();
	
	
	void SetTextColor(COLORREF color)	{m_clrText = color;}
	void SetBkColor(COLORREF color)		{m_clrBkGround = color;}
	void SetStartColor(COLORREF color)	{m_clrStart = color;}
	void SetEndColor(COLORREF color)	{m_clrEnd = color;}
	
	void ShowPercent(BOOL bShowPercent=TRUE)	{m_bShowPercent=bShowPercent;}
	
	
	COLORREF GetTextColor(void) const	{return m_clrText;}
	COLORREF GetBkColor(void) const		{return m_clrBkGround;}
	COLORREF GetStartColor(void) const	{return m_clrStart;}
	COLORREF GetEndColor(void) const	{return m_clrEnd;}
	
	
	
public:
	
	COLORREF	m_clrStart, m_clrEnd, m_clrBkGround, m_clrText;
	BOOL		m_bShowPercent;
	
public:
	
	
	
	
	
	
	
public:
	
	
	
	virtual ~CPDE_PrinterGradientProgressCtrl();
	
	
protected:
	void DrawGradient(CPaintDC *pDC, const RECT& rectClient, const int & nMaxWidth);
	
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnPaint();
	afx_msg LRESULT OnSetPos(WPARAM, LPARAM);
	afx_msg LRESULT OnStepIt(WPARAM, LPARAM);
	afx_msg LRESULT OnSetStep(WPARAM, LPARAM);
	
	
	DECLARE_MESSAGE_MAP()
};




