#pragma once

#include "../resource.h"
#include <vector>
#include <afxcmn.h>







class CFloatPaneTip
{
public:
	void Create(CWnd* pOwner);
	void Clear(CWnd* pOwner);
	void Add(CWnd* pOwner, UINT uStringID, const CRect& rc);
	void Relay(MSG* pMsg);
private:
	CToolTipCtrl m_tip;
	std::vector<UINT_PTR> m_ids;
};

class iAmdEdt_App;
class iAmdEdt_PageView;
class iAmdEdt_Document;
class CAmdEdt_FreeTextTool;
class IPDF_Annot;
class CAmdEdt_FreeTextAnnotHandler;






struct AmdFreeTextStyle
{
	COLORREF clrBorder;		
	COLORREF clrFill;		
	COLORREF clrText;		
	CString  csFont;		
	float    fSize;			
	int      nAlign;		
	int      nOpacity;		
	int      nBorderWidth;	
};






inline unsigned int AmdFtRgbFromColorref(COLORREF c)
{
    return ((unsigned int)GetRValue(c) << 16) | ((unsigned int)GetGValue(c) << 8) | (unsigned int)GetBValue(c);
}
inline COLORREF AmdFtColorrefFromRgb(unsigned int v)
{
    return RGB((BYTE)((v >> 16) & 0xFF), (BYTE)((v >> 8) & 0xFF), (BYTE)(v & 0xFF));
}


AmdFreeTextStyle* AmdFreeTextStyle_Get(int nFreeTextType);


enum AmdFreeTextProp
{
	FT_STYLE_TEXT_COLOR = 0,
	FT_STYLE_BORDER_COLOR,
	FT_STYLE_FILL_COLOR,
	FT_STYLE_FONT,
	FT_STYLE_SIZE,
	FT_STYLE_ALIGN,
	FT_STYLE_OPACITY,
	FT_STYLE_BORDER_WIDTH
};
struct AmdFreeTextChange
{
	AmdFreeTextChange() : nProp(FT_STYLE_TEXT_COLOR), clr(0), fSize(0.f), nAlign(0), fOpacity(1.f) {}
	int       nProp;
	COLORREF  clr;
	CString   csFont;
	float     fSize;
	int       nAlign;
	float     fOpacity;
};





class CFreeTextPropPane : public CDialogEx
{
public:
	enum { IDD = IDD_ANNOT_CONTEXT_PANE };

	CFreeTextPropPane(CWnd* pOwner);
	virtual ~CFreeTextPropPane();

	void SetTool(int nFreeTextType);		
	void SetOwnerTool(CAmdEdt_FreeTextTool* pTool) { m_pTool = pTool; }
	int  GetTool() const { return m_nTool; }
	BOOL IsPinned() const { return m_bPinned; }
	void HideNow();

protected:
	virtual BOOL OnInitDialog();
	virtual BOOL PreTranslateMessage(MSG* pMsg);

	afx_msg void OnPaint();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg LRESULT OnMouseLeave(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnMouseHover(WPARAM wParam, LPARAM lParam);
	afx_msg int OnMouseActivate(CWnd* pDesktopWnd, UINT nHitTest, UINT message);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	DECLARE_MESSAGE_MAP()

protected:
	
	CRect  RowRect(int iRow) const;				
	CRect  RowIconRect(int iRow) const;
	CRect  RowSwatchRect(int iRow) const;
	CRect  RowStripRect(int iRow) const;
	CRect  FontBoxRect() const;
	CRect  SizeBoxRect() const;
	CRect  PinRect() const;
	CRect  TipRect() const;
	CRect  WindowRectForContent() const;		
	int    RowCount() const;
	int    RowProp(int iRow) const;				
	CRect  StripItemRect(int iRow, int iIndex) const;
	int    StripCount(int nProp) const;
	COLORREF StripColor(int nProp, int iIndex) const;

	
	void   Relayout();
	void   NotifyChanged();
	void   PaintContent(Gdiplus::Graphics& g);
	void   PaintPopover(Gdiplus::Graphics& g);
	void   OpenPopover(int nKind);				
	void   ClosePopover();
	int    HitTest(const CPoint& pt) const;		
	void   ApplyStripColor(int nProp, COLORREF clr);
	void   NotifyTool(int nProp);		

protected:
	CWnd*	m_pOwner;
	CAmdEdt_FreeTextTool* m_pTool;	
	int		m_nTool;			
	BOOL	m_bPinned;
	int		m_nHover;			
	int		m_nOpenRow;			
	int		m_nStripOffset[3];	
	int		m_nPopKind;			
	int		m_nPopHover;
	int		m_nPopScroll;
	BOOL	m_bTracking;
	UINT_PTR m_nTimer;
};






class CFreeTextFormatBar : public CDialogEx
{
public:
	enum { IDD = IDD_ANNOT_CONTEXT_PANE };

	CFreeTextFormatBar(CWnd* pOwner);
	virtual ~CFreeTextFormatBar();

	void SetApp(iAmdEdt_App* pApp) { m_pApp = pApp; }
	void SetHandler(CAmdEdt_FreeTextAnnotHandler* pH) { m_pHandler = pH; }

	void ShowFor(IPDF_Annot* pAnnot, iAmdEdt_PageView* pPageView);
	void RefreshStyle();		
	void HideBar();
	BOOL IsFor(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot) const
	{
		return (m_pPageView == pPageView && m_pAnnot == pAnnot);
	}
	IPDF_Annot* GetAnnot() const { return m_pAnnot; }
	iAmdEdt_PageView* GetPageView() const { return m_pPageView; }

protected:
	virtual BOOL OnInitDialog();
	virtual BOOL PreTranslateMessage(MSG* pMsg);

	afx_msg void OnPaint();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg LRESULT OnMouseLeave(WPARAM wParam, LPARAM lParam);
	afx_msg int OnMouseActivate(CWnd* pDesktopWnd, UINT nHitTest, UINT message);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnActivate(UINT nState, CWnd* pWndOther, BOOL bMinimized);
	afx_msg void OnCaptureChanged(CWnd* pWnd);
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	DECLARE_MESSAGE_MAP()

protected:
	
	struct BarBtn { int nId; CRect rc; };
	int   BuildButtons(std::vector<BarBtn>& vBtns, std::vector<int>& vSeps) const;
	CRect BarRect() const;
	CRect PopRect() const;								
	int   PopWidth() const;
	int   PopColumns() const;							
	int   PopHeight() const;
	BOOL  HitWidthBox(const CPoint& pt) const;			
	void  SetWidthByX(int x);
	void  ApplyWidthDrag();
	CRect PopItemRect(int i) const;
	int   PopItemCount() const;
	CSize ContentSize() const;
	void  RelayoutWindow();
	void  UpdateTips();			

	
	void  ReadStyle();
	void  ApplyChange(const AmdFreeTextChange& ch);
	void  ApplyOpacityDrag();
	void  Repaint();
	void  RestoreViewFocus();	
	void  OpenPop(int nPop);
	void  ClosePop();
	int   HitBarButton(const CPoint& pt) const;
	int   HitPopItem(const CPoint& pt) const;
	BOOL  HitSlider(const CPoint& pt) const;
	void  SetOpacityByX(int x);

protected:
	iAmdEdt_App*					m_pApp;
	CAmdEdt_FreeTextAnnotHandler*	m_pHandler;
	IPDF_Annot*						m_pAnnot;
	iAmdEdt_PageView*				m_pPageView;

	int			m_nVariant;			
	AmdFreeTextStyle m_style;
	int			m_nHover;			
	int			m_nPop;				
	int			m_nPopHover;
	int			m_nPopScroll;
	BOOL		m_bDragOp;			
	BOOL		m_bDragWidth;		
	BOOL		m_bTracking;
	UINT_PTR	m_nTimer;
	CFloatPaneTip m_tips;
};








class CMeasurePropPane : public CDialogEx
{
public:
	enum { IDD = IDD_ANNOT_CONTEXT_PANE };
	CMeasurePropPane(CWnd* pOwner);
	virtual ~CMeasurePropPane();

	void SetMeasureType(int nType);		
	int  GetMeasureType() const { return m_nType; }
	void HideNow();

protected:
	virtual BOOL OnInitDialog();
	virtual BOOL PreTranslateMessage(MSG* pMsg);

	afx_msg void OnPaint();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg LRESULT OnMouseLeave(WPARAM wParam, LPARAM lParam);
	afx_msg int OnMouseActivate(CWnd* pDesktopWnd, UINT nHitTest, UINT message);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	DECLARE_MESSAGE_MAP()

protected:
	int   RowCount() const;			
	int   RowKind(int iRow) const;	
	CRect RowRect(int iRow) const;
	CRect RowIconRect(int iRow) const;
	CRect RowSwatchRect(int iRow) const;
	CRect SliderRect(int iRow) const;
	CRect ValueBoxRect(int iRow) const;
	CRect PinRect() const;
	CRect WindowRectForContent() const;
	void  Relayout();
	int   HitTest(const CPoint& pt) const;
	int   nSettingType() const;		
	class CAmdEdt_AnnotSetting* Setting() const;
	void  LoadValues();
	void  SaveColor(int nKind, COLORREF clr);	
	void  SaveWidth(int w);
	void  SaveOpacity(int op);
	void  SetSliderByX(int iRow, int x);
	void  OpenList(int nKind);		
	void  CloseList();

	int      m_nType;			
	BOOL     m_bPinned;
	int      m_nHover;
	int      m_nOpenRow;		
	int      m_nPopKind;		
	int      m_nPopHover;
	BOOL     m_bDragWidth;
	BOOL     m_bDragOpacity;
	BOOL     m_bTracking;
	UINT_PTR m_nTimer;
	COLORREF m_clrBorder;
	COLORREF m_clrFill;			
	int      m_nWidth;
	int      m_nOpacity;
};


class CMeasureFormatBar : public CDialogEx
{
public:
	enum { IDD = IDD_ANNOT_CONTEXT_PANE };
	CMeasureFormatBar(CWnd* pOwner);
	virtual ~CMeasureFormatBar();

	void SetApp(iAmdEdt_App* pApp) { m_pApp = pApp; }
	void ShowFor(IPDF_Annot* pAnnot, iAmdEdt_PageView* pPageView);
	void HideBar();
	void RefreshStyle();
	BOOL IsFor(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot) const
	{
		return (m_pPageView == pPageView && m_pAnnot == pAnnot);
	}
	IPDF_Annot* GetAnnot() const { return m_pAnnot; }
	iAmdEdt_PageView* GetPageView() const { return m_pPageView; }

protected:
	virtual BOOL OnInitDialog();
	virtual BOOL PreTranslateMessage(MSG* pMsg);

	afx_msg void OnPaint();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg LRESULT OnMouseLeave(WPARAM wParam, LPARAM lParam);
	afx_msg int OnMouseActivate(CWnd* pDesktopWnd, UINT nHitTest, UINT message);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnCaptureChanged(CWnd* pWnd);
	DECLARE_MESSAGE_MAP()

	struct BarBtn { int nId; CRect rc; };
	int   BuildButtons(std::vector<BarBtn>& vBtns, std::vector<int>& vSeps) const;
	CRect BarRect() const;
	CRect PopRect() const;
	int   PopWidth() const;
	int   PopColumns() const;
	int   PopHeight() const;
	CRect PopItemRect(int i) const;
	int   PopItemCount() const;
	void  RelayoutWindow();
	void  UpdateTips();			
	void  ReadStyle();
	void  Repaint();
	void  OpenPop(int nPop);
	void  ClosePop();
	int   HitBarButton(const CPoint& pt) const;
	int   HitPopItem(const CPoint& pt) const;
	BOOL  HitSlider(const CPoint& pt) const;
	void  SetSliderByX(int x);
	void  SliderRange(int& x0, int& x1) const;
	void  ApplySlider();
	void  ApplyColor(int nPop, COLORREF clr);
	void  Duplicate();
	void  DeleteAnnot();
	void  OpenComment();
	void  RestoreViewFocus();

	iAmdEdt_App*      m_pApp;
	IPDF_Annot*       m_pAnnot;
	iAmdEdt_PageView* m_pPageView;
	int      m_nType;			
	COLORREF m_clrBorder;
	COLORREF m_clrFill;			
	int      m_nWidth;
	int      m_nOpacity;
	int      m_nHover;
	int      m_nPop;			
	int      m_nPopHover;
	int      m_nPopScroll;
	BOOL     m_bDragSlider;
	BOOL     m_bTracking;
	UINT_PTR m_nTimer;
	CFloatPaneTip m_tips;
};


void AmdMeasureBar_Show(IPDF_Annot* pAnnot, iAmdEdt_PageView* pPageView, iAmdEdt_App* pApp);
void AmdMeasureBar_Hide();
void AmdMeasureBar_Refresh(IPDF_Annot* pAnnot, iAmdEdt_PageView* pPageView);



void AmdMeasureBar_DocumentClosed(iAmdEdt_Document* pDoc);
