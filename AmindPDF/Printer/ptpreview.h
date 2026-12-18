#pragma once

#include "baseprinter.h"


class    CPDE_PrinterPageLayout;
class    CPDE_PrinterDlg;
class    IReader_PrintEventHandler;

class IPDF_DIBitmap;
class IPDF_FxgeDevice;

class CPDE_PrinterPreview : public CStatic
{


public:
	CPDE_PrinterPreview();
public:	
	CPDE_PrinterPageLayout*  m_pLyti;
	CPDE_PrinterDlg * m_pPrinter;
	
protected:	
	HBRUSH	           m_hStaticBrush;		
	COLORREF           m_StaticColor;		
	CFont              m_Font;				
	

public:	
	CReader_Pause	   m_pause;				
	BOOL			   m_bIsUpdate;			
	CTypedPtrArray<CPtrArray, CPDE_PrinterRenderContext *>m_pContextList;
	IPDF_DIBitmap*	   m_PTPreViewBitmap;	

	void			   Init(CPDE_PrinterDlg * pPrinter,CPDE_PrinterPageLayout* pLyti);
	void               GotoPage       ();	

	void			   CountPosterPapersPerPageInRow(CReader_PTPage* pPTPage);

	void			   DrawPopupContent(CPDE_PrinterRenderContext *pContext);
	
	BOOL		   CanAutoRotate();
	
	void			   GetRotateClientRect(CRect &rcClient);
protected:

    void               DrawPreviewBorder(CDC * pDC);   
	void				DrawPosterDottedline(CDC * pDC);			
	CRect				DrawPosterMousePointArea(CDC* pDC);
	CRect				DrawPosterLButtonDownArea(CDC* pDC);

protected:
	void                EnumPage_PVScale();			 
	CRect               GetPVReaerViewClipRect();
	CPoint              GetPVPaper_TopLeft(int paper_index,BOOL beReverse=TRUE);	
	CPoint              GetPoster_PVPaper_TopLeft_Magnify(int page_index,int paper_index);
	CRect				GetPoster_Page_PVRect_Magnify(int page_index,int paper_index);
	CRect               GetPage_PVRect   (int page_index);		

protected:
	
	
	
	CSize               GetPaper_PVPageBound  (int paper_index); 
   	CSize               CountPaper_PVPageBound(int paper_index); 
	CSize               CountPosterPaper_PVPageBound(int paper_index); 
    CSize               CountPaper_PVPageMargin();               
	CSize               CountPosterPaper_PVPageMargin();               

public:

	IPDF_FxgeDevice*	m_pFxgeDevice ;
	RENDER_OPTION*  m_pOptions;
	void				StartRending(CDC * pDC);				
	BOOL				RendingPage(CDC * pDC,CRect page_rect ,int page_index,int nRotate,DWORD dwFlags);
	void				FPDF_PreViewRenderPage(IPDF_WindowsDevice* pDevice,int nPageIndex,IPDF_Page* page, int start_x, int start_y,
										 int size_x, int size_y, int nRotate,int flags);
	void				FPDF_RenderPage_Progressive(CPDE_PrinterRenderContext* pContext, IPDF_Page* page, int start_x, int start_y, 
									 int size_x, int size_y,int nRotate,int flags);

	void				InitPrintEventHander(HDC hdc);
protected:

	double              GetFitPage_PVScale   (CReader_PTPage* pPTPage,BOOL beRotate=FALSE);	
	double              GetFitReaderView_PVScale (CReader_PTPage* pPTPage,BOOL beRotate=FALSE);						
	double              GetActualSize_PVScale    (BOOL beRotate=FALSE);
	double              GetTileActualSize_PVScale    (CSize page_size);
	double              GetActualScale_PVScale   (BOOL beRotate=FALSE);
	double				GetTileActualScale_PVScale(CReader_PTPage* pPTPage);

public:
	virtual      void   GetClientRect(LPRECT lpRect) const;
private:
	BOOL m_bTracking;
	BOOL m_bMagnifying;
public:
	BOOL				IsMagnifying(){return m_bMagnifying;}

	
	
	

public:
	virtual ~CPDE_PrinterPreview();
private:
	void	CountPoster_MousePointColRow(int* nCol, int* nRow,CPoint point);
	CRect	CountPoster_ReDrawAreaColRow(int nCol, int nRow);
	void	AdjustPoster_MagnifyColRow();
	void	DoubleBufferRefresh(CDC * pDC);
	
protected:
	
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnPaint();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnTimer(UINT nIDEvent);

	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg LRESULT OnMouseLeave(WPARAM wParam, LPARAM lParam);
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	

	DECLARE_MESSAGE_MAP()

};
