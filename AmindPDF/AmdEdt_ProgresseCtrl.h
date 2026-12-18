#pragma once

class CAmdEdt_TitleBtn;

#define NOTIFY_PARENT_CANCEL WM_USER + 1340

class CAmdEdt_DrawManager : public CObject
{
public:
	CAmdEdt_DrawManager(CDC& dc);
	virtual ~CAmdEdt_DrawManager() {}

	CDC& GetDC() const{
		return m_dc;
	}

	
BOOL DrawShadow(CRect rect,					
		int nDepth,						
		int iMinBrightness = 100,		
		int iMaxBrightness = 50,		
		CBitmap* pBmpSaveBottom = NULL,	
		CBitmap* pBmpSaveRight = NULL,	
		COLORREF clrBase = (COLORREF)-1,	
	BOOL bRightShadow = TRUE);		

BOOL HighlightRect(CRect rect,					
		int nPercentage = -1,		
		COLORREF clrTransparent =	
		(COLORREF)-1,
		int nTolerance = 0,
		COLORREF clrBlend = (COLORREF)-1);

	void FillGradient(CRect rect,
		COLORREF colorStart, COLORREF colorFinish,
	BOOL bHorz = TRUE,
		int nStartFlatPercentage = 0,
		int nEndFlatPercentage = 0);

	void FillGradient2(CRect rect, COLORREF colorStart, COLORREF colorFinish,
		int nAngle = 0 );

	void Fill4ColorsGradient(CRect rect,
		COLORREF colorStart1, COLORREF colorFinish1,
		COLORREF colorStart2, COLORREF colorFinish2,
	BOOL bHorz = TRUE,
		int nPercentage = 50);	

BOOL GrayRect(CRect rect,					
		int nPercentage = -1,		
		COLORREF clrTransparent =	
		(COLORREF)-1,
		COLORREF clrDisabled =		
		(COLORREF)-1);

	
BOOL DrawGradientRing(CRect rect,
		COLORREF colorStart, COLORREF colorFinish,
		COLORREF colorBorder,
		int nAngle ,
		int nWidth,
		COLORREF clrFace = (COLORREF)-1);
	static HBITMAP CreateBitmap_32(const CSize& size, void** pBits);
	static HBITMAP CreateBitmap_32(HBITMAP bitmap, COLORREF clrTransparent = -1);
	
	static COLORREF PixelAlpha(COLORREF srcPixel, int percent);
	static COLORREF PixelAlpha(COLORREF srcPixel, double percentR, double percentG, double percentB);
	static COLORREF PixelAlpha(COLORREF srcPixel, COLORREF dstPixel, int percent);
	static void SetAlphaPixel(COLORREF* pBits, CRect rect, int x, int y, int percent, int iShadowSize,
		COLORREF clrBase = (COLORREF)-1, BOOL bIsRight = TRUE);
	static void SetPixel(COLORREF* pBits, int cx, int cy, int x, int y, COLORREF color);

protected:
	void _FillGradient(CRect rect,
		COLORREF colorStart, COLORREF colorFinish,
	BOOL bHorz = TRUE,
		int nStartFlatPercentage = 0,
		int nEndFlatPercentage = 0);

	
protected:
	CDC&	m_dc;
};


class CProgressStatic : public CStatic
{
	virtual ULONG GetGestureStatus(CPoint ptTouch) { return 0; }
	
public:
	CProgressStatic();

	
public:

	
public:
	
	
	
	

	
public:
	virtual ~CProgressStatic();

	
protected:
	
	afx_msg void OnPaint();
	afx_msg HBRUSH CtlColor(CDC* pDC, UINT nCtlColor);
	

	DECLARE_MESSAGE_MAP()
};
class CAmdEdt_ProgressCtrl : public CProgressCtrl
{
	virtual ULONG GetGestureStatus(CPoint ptTouch) { return 0; }
	
public:
	CAmdEdt_ProgressCtrl();

	
	void SetTextColor(COLORREF color) { m_clrText = color; }
	void SetBkColor(COLORREF color) { m_clrBkGround = color; }
	void SetStartColor(COLORREF color) { m_clrStart = color; }
	void SetEndColor(COLORREF color) { m_clrEnd = color; }
	
	void ShowPercent(BOOL bShowPercent = TRUE) { m_bShowPercent = bShowPercent; }

	
	COLORREF GetTextColor(void) const { return m_clrText; }
	COLORREF GetBkColor(void) const { return m_clrBkGround; }
	COLORREF GetStartColor(void) const { return m_clrStart; }
	COLORREF GetEndColor(void) const { return m_clrEnd; }


	
public:
	
	COLORREF	m_clrStart;
	COLORREF		m_clrEnd;
	COLORREF		m_clrBkGround;
	COLORREF		m_clrText;
	BOOL		m_bShowPercent;
	CFont*	m_pFont;
	
public:

	
	
	
	

	
public:
	
	
	
	virtual ~CAmdEdt_ProgressCtrl();
protected:
	void DrawGradient(CPaintDC *pDC, const RECT& rectClient, const int & nMaxWidth);
	
protected:
	
	
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnPaint();
	afx_msg LRESULT OnSetPos(WPARAM, LPARAM);
	afx_msg LRESULT OnStepIt(WPARAM, LPARAM);
	afx_msg LRESULT OnSetStep(WPARAM, LPARAM);
	

	DECLARE_MESSAGE_MAP()
};
class CAmdEdt_ProgressPanel : public CWnd
{
	virtual ULONG GetGestureStatus(CPoint ptTouch) { return 0; }
	
public:
	CAmdEdt_ProgressPanel();
	CAmdEdt_ProgressPanel(CWnd* pParent, LPCWSTR pszTitle, BOOL bSmooth = FALSE, BOOL bMainFramWnd = TRUE, BOOL bShowCancelButton = TRUE);
	virtual ~CAmdEdt_ProgressPanel();

	BOOL Create(CWnd* pParent, LPCWSTR pszTitle, BOOL bSmooth = FALSE, BOOL bShowCancelButton = TRUE);
	BOOL GoModal(LPCWSTR pszTitle = L"Progress", BOOL bSmooth = FALSE);
	enum {
		CBS_OVER = 0x00000001,
		CBS_FOCUS = 0x00000002,
		CBS_SELECTED = 0x00000004,
		CBS_TRACKING = 0x00000008
	};
	UINT m_uStatus;
protected:
	void CommonConstruct();

	
public:
	void SetRange(int nLower, int nUpper, int nStep = 1);
	
	int OffsetPos(int nPos);                        
	int StepIt();                                   
	int SetStep(int nStep);                         
	int SetPos(int nPos);                           
	void SetText(LPCWSTR fmt, ...);                 
	int GetPos();

	void Clear();                                   
	void Hide();                                    
	void Show();                                    

	BOOL Cancelled() { return m_bCancelled; }       
	void SetWindowSize(int nNumTextLines, int nWindowWidth = 350);
	void SetWindowOrgPos();
	void PeekAndPump(BOOL bCancelOnESCkey = TRUE);  
	BOOL DoCancel(BOOL beKill = FALSE);

	BOOL PumpMessage();
	
protected:
	
	
	BOOL m_nBlendAplah;
	CBitmap* m_pBackGround;

	void BuildBackground();
	void CopyBackground(CDC* pParentDC);
	void CopyBackground(IPDF_DIBitmap* pBackground);
protected:
	HWND m_hRenenableWnd;

	BOOL m_bCancelled;
	BOOL m_bModal;
	BOOL m_bShowCancelButton;
	BOOL m_bPersistantPosition;
	int  m_nPrevPos, m_nPrevPercent;
	int  m_nStep;
	int  m_nMaxValue, m_nMinValue;
	int  m_nNumTextLines;

	CProgressStatic				 m_Text;
	
	CAmdEdt_ProgressCtrl m_wndProgress;

	CAmdEdt_TitleBtn*		m_pBtnCancel;
	CString			m_strTitle;
	CString			m_strCancelLabel;
	CFont					 m_font;
	BOOL					 m_bMainFramWnd;
	CWnd* 					 m_pOldFocusWnd;

	
	
	
public:
	virtual BOOL DestroyWindow();
	

	
	afx_msg void OnCancel();
protected:
	
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg BOOL OnNcCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg LRESULT OnMouseLeave(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnMouseHover(WPARAM wParam, LPARAM lParam);
	
	
	afx_msg void OnPaint();
	DECLARE_MESSAGE_MAP()
};

