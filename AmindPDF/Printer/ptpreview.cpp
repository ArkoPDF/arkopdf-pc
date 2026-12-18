

#include "pch.h"
#include "../SkinMgr/SkinMgr.h"
#include "pdfprint.h"
#include "ptpreview.h"
#include "process.h"
#include "dlgprinter.h"
#include "../ui_style.h"

#ifdef _DEBUG

#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#include <math.h> 

#define  DRAW_LINE_TOP 1
#define  DRAW_LINE_LEFT 2
#define  DRAW_LINE_BOTTOM 3
#define  DRAW_LINE_RIGHT  4






 



CPDE_PrinterPreview::CPDE_PrinterPreview()
:m_bTracking(FALSE)
,m_bMagnifying(FALSE)
{                                    	

	this->m_StaticColor=CSkinMgr::Get()->m_clrViewBg.ToCOLORREF();	                              
	this->m_hStaticBrush = (HBRUSH)CreateSolidBrush(this->m_StaticColor); 

	m_bIsUpdate = TRUE;
	m_PTPreViewBitmap = NULL;                        
	m_pFxgeDevice = PDSDK_CreateFxgeDevice();
	m_pOptions = new RENDER_OPTION;
	
	m_Font.DeleteObject();
	VERIFY(m_Font.CreateFont(
		11,                        
		0,                         
		0,                         
		0,                         
		FW_NORMAL,                 
		FALSE,                     
		FALSE,                     
		0,                         
		ANSI_CHARSET,              
		OUT_DEFAULT_PRECIS,        
		CLIP_DEFAULT_PRECIS,       
		DEFAULT_QUALITY,           
		DEFAULT_PITCH | FF_SWISS,  
		_T("Tahoma")));	

}

CPDE_PrinterPreview::~CPDE_PrinterPreview()
{	
	
	if(m_pContextList.GetSize()!=0)
	{
		for(int i=m_pContextList.GetSize()-1; i>=0; i--)
		{
			CPDE_PrinterRenderContext* pContext = NULL;
			pContext = m_pContextList.GetAt(i);
			delete pContext;
		}
		m_pContextList.RemoveAll();
	}
	
	DeleteObject(this->m_hStaticBrush);	
	this->m_Font.DeleteObject();
	m_pFxgeDevice->Release();
	if (m_PTPreViewBitmap) {
		m_PTPreViewBitmap->Release();
	}
	delete m_pOptions;
}


BEGIN_MESSAGE_MAP(CPDE_PrinterPreview, CStatic)
	
	ON_WM_CTLCOLOR()
	ON_WM_PAINT()
	ON_WM_ERASEBKGND()
	ON_WM_TIMER()
	ON_WM_MOUSEMOVE()
	ON_MESSAGE(WM_MOUSELEAVE, OnMouseLeave)
	ON_WM_LBUTTONDBLCLK()
	ON_WM_LBUTTONDOWN()
	
END_MESSAGE_MAP()



void	CPDE_PrinterPreview::Init(CPDE_PrinterDlg * pPrinter,CPDE_PrinterPageLayout* pLyti)
{
	m_pLyti = pLyti;
	m_pPrinter = pPrinter;
	this->ModifyStyle(0,SS_NOTIFY,0);
}


void CPDE_PrinterPreview::GotoPage()
{   
	
	EnumPage_PVScale();	
	m_pPrinter->EnumPage_PTScale();
	
	m_bIsUpdate = TRUE;
	InvalidateRect(NULL,TRUE);	
	return;
}



void CPDE_PrinterPreview::EnumPage_PVScale()
{
	int nZoomToMode=this->m_pLyti->GetZoomMode();
	int nCount=m_pPrinter->m_pLyti->m_PageList.GetSize();
	for(int i=0;i<nCount;i++)
	{
		CReader_PTPage * pPTPage=m_pPrinter->m_pLyti->m_PageList.GetAt(i);	
		if(pPTPage->m_bPVVisible  && pPTPage->m_nPageIndex!=-1)
		{
			pPTPage->m_dbRotatePVScale = 0.00;
			
			if(nZoomToMode==PRINT_ZOOM_MODE_FIT_PAPER )
			{	
				if(this->m_pLyti->GetRangeMode()==PRINT_RANGE_CURRENT_VIEW)
				{ 
					
					pPTPage->m_dbPVScale= this->GetFitReaderView_PVScale(pPTPage);
					pPTPage->m_dbRotatePVScale = this->GetFitReaderView_PVScale(pPTPage,CanAutoRotate());
				}
				else
				{		
					pPTPage->m_dbPVScale=GetFitPage_PVScale(pPTPage) ;	
				}		
			}
			else if(nZoomToMode == PRINT_ZOOM_MODE_REDUCE_PAPER)
			{
				
				if(this->m_pLyti->GetRangeMode()==PRINT_RANGE_CURRENT_VIEW)
				{ 
					
					pPTPage->m_dbPVScale= this->GetFitReaderView_PVScale(pPTPage) ;
					pPTPage->m_dbRotatePVScale = this->GetFitReaderView_PVScale(pPTPage,CanAutoRotate());
				}
				else
				{		
					int nPaperWidth  = this->m_pLyti->GetPaperWidth_ScrDpi();
					int nPaperHeight = this->m_pLyti->GetPaperHeight_ScrDpi();

					int nPageWidth = m_pPrinter->GetPageWidth_ScrDpi(pPTPage);
					int nPageHeight = m_pPrinter->GetPageHeight_ScrDpi(pPTPage);
					
					if(	nPageWidth > nPaperWidth || nPageHeight>nPaperHeight)
						pPTPage->m_dbPVScale=GetFitPage_PVScale(pPTPage) ;	
					else
						pPTPage->m_dbPVScale=GetActualSize_PVScale() ;
				}		
			}
			else if(nZoomToMode==PRINT_ZOOM_MODE_NONE )
			{
				pPTPage->m_dbPVScale=GetActualSize_PVScale() ;	
				if(this->m_pLyti->GetRangeMode()==PRINT_RANGE_CURRENT_VIEW&&CanAutoRotate())
				{ 
					pPTPage->m_dbRotatePVScale=GetActualSize_PVScale(TRUE);
				}
			}
			else if(nZoomToMode==PRINT_ZOOM_MODE_CUSTOM_SCALES)
			{
				pPTPage->m_dbPVScale=GetActualScale_PVScale();
				if(this->m_pLyti->GetRangeMode()==PRINT_RANGE_CURRENT_VIEW&&CanAutoRotate())
				{ 
					pPTPage->m_dbRotatePVScale=GetActualScale_PVScale(TRUE);
				}
			}
			else if(nZoomToMode==PRINT_ZOOM_MODE_TILE_LARGE_PAGES)
			{
				
				pPTPage->m_dbPVScale=GetTileActualScale_PVScale(pPTPage);
			}
			else if(nZoomToMode==PRINT_ZOOM_MODE_BOOKLET)
			{
				pPTPage->m_dbPVScale=GetFitPage_PVScale(pPTPage) ;														  
			}			
		}
	}
	return ;
}


CSize   CPDE_PrinterPreview::GetPaper_PVPageBound (int paper_index)
{	
	CSize dpi(this->m_pLyti->GetScreenDpi_X(),this->m_pLyti->GetScreenDpi_Y());
	float bound_cx=0,bound_cy=0;
	
	int nPageCount;
	nPageCount = m_pPrinter->m_pLyti->m_PageList.GetSize();
	for(int i=0;i<nPageCount;i++){
		CReader_PTPage * pPTPage=m_pPrinter->m_pLyti->m_PageList.GetAt(i);	
		if(pPTPage){		
			if(pPTPage->m_nPaperIndex == paper_index)
			{ 
				
		        float width= (float)(pPTPage->m_PageWidth * pPTPage->m_dbPVScale);
				float height= (float)(pPTPage->m_PageHeight * pPTPage->m_dbPVScale);
				if( width  > bound_cx)	bound_cx  =width;				
				if( height  > bound_cy)	bound_cy  =height;				
				if(this->m_pLyti->GetDispMode()==PRINT_DISP_MODE_SINGLE_PAGE) 
					break;
			}	
		}
	}		
	CSize bound(0,0);
	bound.cx  =PointToPixel(bound_cx, dpi.cx);
	bound.cy  =PointToPixel(bound_cy, dpi.cy);
	return bound;
}



CSize   CPDE_PrinterPreview::CountPaper_PVPageBound(int paper_index)
{ 	
	int horz_count=this->m_pLyti->CalcPagesPerSheet(PRINT_PAGE_COUNT_HORZ);
	int vert_count=this->m_pLyti->CalcPagesPerSheet(PRINT_PAGE_COUNT_VERT);
	CSize bound_size=this->GetPaper_PVPageBound(paper_index);
	CSize count_bound(0,0);
	count_bound.cx    = horz_count * bound_size.cx;		
    count_bound.cy    = vert_count * bound_size.cy;
	return count_bound;	
}


CSize   CPDE_PrinterPreview::CountPosterPaper_PVPageBound(int paper_index)
{ 	
	CSize bound_size=this->GetPaper_PVPageBound(paper_index);
	CSize count_bound(0,0);
	count_bound.cx    = bound_size.cx;		
    count_bound.cy    = bound_size.cy;
	return count_bound;	
}


CSize  CPDE_PrinterPreview::CountPaper_PVPageMargin()
{
	CSize margin(m_pLyti->GetPageMargin_X(),m_pLyti->GetPageMargin_Y());	
	return m_pPrinter->CountPaper_PageMargin(margin);

}   


CSize  CPDE_PrinterPreview::CountPosterPaper_PVPageMargin()
{
	CSize margin(m_pLyti->GetPageMargin_X(),m_pLyti->GetPageMargin_Y());	
	return m_pPrinter->CountPosterPaper_PageMargin(margin);
	
}



double   CPDE_PrinterPreview:: GetActualSize_PVScale(BOOL beRotate)
{	
	CRect rcClient;
	this->GetClientRect(rcClient);
	rcClient.InflateRect(1,1);
	if (beRotate)
		GetRotateClientRect(rcClient);
	CRect rcPaper;
    rcPaper.SetRectEmpty();	
	rcPaper.right =this->m_pLyti->GetPaperWidth_ScrDpi();
	rcPaper.bottom=this->m_pLyti->GetPaperHeight_ScrDpi();	
	
	
	double dbScale1=(double)rcClient.Width() /(double)rcPaper.Width();	
	double dbScale2=(double)rcClient.Height()/(double)rcPaper.Height();
	if (beRotate){
		dbScale1=(double)rcClient.Width() /(double)rcPaper.Height();	
		dbScale2=(double)rcClient.Height()/(double)rcPaper.Width();
	}
	
	double dbScale3=(dbScale1<dbScale2) ?dbScale1:dbScale2;
	return dbScale3;
}



double   CPDE_PrinterPreview:: GetTileActualSize_PVScale(CSize page_size)
{	
	CRect rcClient;
	this->GetClientRect(rcClient);
	rcClient.InflateRect(1,1);
	
	CRect rcPaper;
    rcPaper.SetRectEmpty();	
	rcPaper.right =page_size.cx;
	rcPaper.bottom=page_size.cy;	
	
	
	double dbScale1=(double)rcClient.Width() /(double)rcPaper.Width();	
	double dbScale2=(double)rcClient.Height()/(double)rcPaper.Height();
	
	double dbScale3=(dbScale1<dbScale2) ?dbScale1:dbScale2;
	return dbScale3;
}


double CPDE_PrinterPreview::GetActualScale_PVScale(BOOL beRotate)
{
	double dbActualSize=this->GetActualSize_PVScale(beRotate);
	
	double dbPrintScale=this->m_pLyti->GetLayoutScale();
	return dbPrintScale * dbActualSize;
}

void CPDE_PrinterPreview::CountPosterPapersPerPageInRow(CReader_PTPage* pPTPage)
{
	PRINTERINFO * pPrinterInfo=m_pPrinter->GetCurrentPrinterInfo(); 
	if (m_pLyti->IsAutoRotate()&&pPrinterInfo){
		if (pPrinterInfo->pDevMode&&m_pLyti->GetOrientation()!=pPrinterInfo->pDevMode->dmOrientation)
		{
			pPrinterInfo->pDevMode->dmOrientation = m_pLyti->GetOrientation();
			m_pPrinter->UpdateDCInfo();
		}
	}
	CSize margin_size(0);

	
	margin_size.cx+=this->m_pLyti->GetPaperOffsetX_ScrDpi()*2;
	margin_size.cy+=this->m_pLyti->GetPaperOffsetY_ScrDpi()*2;
	
	CSize page_size (m_pPrinter->GetPageWidth_ScrDpi(pPTPage),m_pPrinter->GetPageHeight_ScrDpi(pPTPage));
	CSize page_size_scale((page_size.cx*m_pLyti->GetLayoutScale()),page_size.cy*m_pLyti->GetLayoutScale());
	
	if (m_pLyti->GetRangeMode()==PRINT_RANGE_CURRENT_VIEW)
	{
		PDSDK_FloatRect  rdv_rect=m_pPrinter->GetPVReaderViewRect();
		float width = rdv_rect.right - rdv_rect.left;
		float height = rdv_rect.top - rdv_rect.bottom;
		page_size.cx = width;
		page_size.cy = height;
		page_size_scale.cx = width * m_pLyti->GetLayoutScale();
		page_size_scale.cy = height * m_pLyti->GetLayoutScale();
	}

	CRect rcPaper;
    rcPaper.SetRectEmpty();	
	rcPaper.right =this->m_pLyti->GetPaperWidth_ScrDpi();
	rcPaper.bottom=this->m_pLyti->GetPaperHeight_ScrDpi();	

	if (m_pLyti->IsTileOnlyLargePages())
	{
		if (page_size.cx<=rcPaper.Width() && page_size.cy<=rcPaper.Height())
		{
			page_size_scale.cx = page_size.cx;
			page_size_scale.cy = page_size.cy;
			pPTPage->m_bEnableTileScale = FALSE;
		}
	}
	double dbOverlap = m_pLyti->GetOverlaps();
	dbOverlap = m_pPrinter->ChangeUnit(dbOverlap,iAmdEdt_PrintProvider::GetDocUnit(),UNIT_POINT,0);
	int dbOverlapx = PointToPixel(dbOverlap,m_pLyti->GetScreenDpi_X());
	int dbOverlapy = PointToPixel(dbOverlap,m_pLyti->GetScreenDpi_Y());
	
	int bIsLabels = 0;
	if (m_pLyti->IsLabels() || m_pLyti->IsCutMarks())
	{
		bIsLabels =1;
	}

	
	double fhorz_new;
	double fvert_new;
	if (page_size_scale.cx<=dbOverlapx || page_size_scale.cy<=dbOverlapy)
	{
		fhorz_new = ((double)page_size_scale.cx)/
			((double)rcPaper.Width()-margin_size.cx-PRINT_POSTER_LABEL_SPACE*m_pLyti->GetScreenDpi_X()*2*bIsLabels);
		fvert_new = ((double)page_size_scale.cy)/
			((double)rcPaper.Height()-margin_size.cy-PRINT_POSTER_LABEL_SPACE*m_pLyti->GetScreenDpi_Y()*2*bIsLabels);
	}
	else
	{
		fhorz_new = ((double)page_size_scale.cx-dbOverlapx)/
			((double)rcPaper.Width()-margin_size.cx-PRINT_POSTER_LABEL_SPACE*m_pLyti->GetScreenDpi_X()*2*bIsLabels-dbOverlapx);
		
		fvert_new = ((double)page_size_scale.cy-dbOverlapy)/
			((double)rcPaper.Height()-margin_size.cy-PRINT_POSTER_LABEL_SPACE*m_pLyti->GetScreenDpi_Y()*2*bIsLabels-dbOverlapy);
	}
	double fhorz = fhorz_new;
	double fvert = fvert_new;
	int  horz_count = ceil(fhorz);
	int  vert_count = ceil(fvert);
	if (m_pLyti->IsAutoRotate())
	{
		if (m_pLyti->IsTileOnlyLargePages())
		{
			if (page_size.cx<=rcPaper.Height() && page_size.cy<=rcPaper.Width())
			{
				page_size_scale.cx = page_size.cx;
				page_size_scale.cy = page_size.cy;
				pPTPage->m_bEnableTileScale = FALSE;
			}
		}
		double fhorz_new_ro;
		double fvert_new_ro;
		if (page_size_scale.cx<=dbOverlapx || page_size_scale.cy<=dbOverlapy)
		{
			fhorz_new_ro = ((double)page_size_scale.cx)/
				((double)rcPaper.Height()-margin_size.cx-PRINT_POSTER_LABEL_SPACE*m_pLyti->GetScreenDpi_X()*2*bIsLabels);
			
			fvert_new_ro = ((double)page_size_scale.cy)/
				((double)rcPaper.Width()-margin_size.cy-PRINT_POSTER_LABEL_SPACE*m_pLyti->GetScreenDpi_Y()*2*bIsLabels);
		}
		else
		{
			fhorz_new_ro = ((double)page_size_scale.cx-dbOverlapx)/
				((double)rcPaper.Height()-margin_size.cx-PRINT_POSTER_LABEL_SPACE*m_pLyti->GetScreenDpi_X()*2*bIsLabels-dbOverlapx);
			
			fvert_new_ro = ((double)page_size_scale.cy-dbOverlapy)/
				((double)rcPaper.Width()-margin_size.cy-PRINT_POSTER_LABEL_SPACE*m_pLyti->GetScreenDpi_Y()*2*bIsLabels-dbOverlapy);
		}
		double fhorz_Rotate = fhorz_new_ro;
		double fvert_Rotate = fvert_new_ro;
		int  horz_count_Rotate = ceil(fhorz_Rotate);
		int  vert_count_Rotate = ceil(fvert_Rotate);
		if (horz_count_Rotate*vert_count_Rotate<horz_count*vert_count)
		{
			
			horz_count = horz_count_Rotate;
			vert_count = vert_count_Rotate;
		
			if (pPrinterInfo->pDevMode)
				pPrinterInfo->pDevMode->dmOrientation =pPrinterInfo->pDevMode->dmOrientation==DMORIENT_PORTRAIT?DMORIENT_LANDSCAPE:DMORIENT_PORTRAIT;
			m_pPrinter->UpdateDCInfo();
			
		}
	}
	
	if (horz_count<=0) horz_count =1;
	if (vert_count<=0) vert_count =1;
	
	ASSERT(horz_count>0 && vert_count>0);

	
	m_pLyti->SetPosterVertPaperCount(vert_count);
	m_pLyti->SetPosterHorzPaperCount(horz_count);
	
	pPTPage->m_nColPaperCount = m_pLyti->GetPosterHorzPaperCount();
	pPTPage->m_nRowPaperCount = m_pLyti->GetPosterVertPaperCount();
}

double CPDE_PrinterPreview::GetTileActualScale_PVScale(CReader_PTPage* pPTPage)
{
	double dbActualSize=this->m_pLyti->GetMapScale();
	double dbPrintScale=this->m_pLyti->GetLayoutScale();
	if (pPTPage->m_bEnableTileScale){
		return dbActualSize*dbPrintScale;
	}
	else{
		return dbActualSize;
	}
}

double   CPDE_PrinterPreview::GetFitPage_PVScale(CReader_PTPage* pPTPage,BOOL beRotate)
{	
	CRect rcClient;
	this->GetClientRect(rcClient); 	
	rcClient.InflateRect(1,1);
	if (beRotate)
		GetRotateClientRect(rcClient);
	
	CSize margin_size=this->CountPaper_PVPageMargin();
	
	margin_size.cx+=(long)(this->m_pLyti->GetPageMargin_H()*2);
	margin_size.cy+=(long)(this->m_pLyti->GetPageMargin_V()*2);

	
	margin_size.cx+=(long)(this->m_pLyti->GetPaperOffsetX_ScrDpi()*this->m_pLyti->GetMapScale()*2);
	margin_size.cy+=(long)(this->m_pLyti->GetPaperOffsetY_ScrDpi()*this->m_pLyti->GetMapScale()*2);

	CSize page_size (m_pPrinter->GetPageWidth_ScrDpi(pPTPage),m_pPrinter->GetPageHeight_ScrDpi(pPTPage));
	if (beRotate)
	{
		page_size.cx = m_pPrinter->GetPageHeight_ScrDpi(pPTPage);
		page_size.cy =m_pPrinter->GetPageWidth_ScrDpi(pPTPage);
	}
	return m_pPrinter->GetFitPageScale(rcClient,page_size,margin_size);	
}

double   CPDE_PrinterPreview::GetFitReaderView_PVScale (CReader_PTPage* pPTPage,BOOL beRotate)
{
	CRect rcClient;
	this->GetClientRect(rcClient); 
	rcClient.InflateRect(1,1);
	if (beRotate) 
		GetRotateClientRect(rcClient);
	PDSDK_FloatRect recReaderView=m_pPrinter->GetPVReaderViewRect();
	

	if(m_pLyti->GetZoomMode()==PRINT_ZOOM_MODE_REDUCE_PAPER)
	{
		CRect rcPaper;
		rcPaper.SetRectEmpty();	
		rcPaper.right =this->m_pLyti->GetPaperWidth_ScrDpi();
		rcPaper.bottom=this->m_pLyti->GetPaperHeight_ScrDpi();
		
		if((recReaderView.right - recReaderView.left)>rcPaper.Width() || (recReaderView.top - recReaderView.bottom) >rcPaper.Height())
		{
			return GetFitPage_PVScale(pPTPage,beRotate);
		}
		else
		{
			
			double dbScale1=(double)rcClient.Width() /(double)rcPaper.Width();	
			double dbScale2=(double)rcClient.Height()/(double)rcPaper.Height();
			if (beRotate) 
			{
				dbScale1=(double)rcClient.Width() /(double)rcPaper.Height();	
				dbScale2=(double)rcClient.Height()/(double)rcPaper.Width();
			}
			
			double dbScale3=(dbScale1<dbScale2) ?dbScale1:dbScale2;
			return dbScale3;
		}	
	}
	return m_pPrinter->GetFitReaderViewScale(rcClient,recReaderView,beRotate);
}


CPoint   CPDE_PrinterPreview::GetPVPaper_TopLeft(int paper_index,BOOL beReverse)
{
	CRect rect;
	this->GetClientRect(&rect);	
	rect.InflateRect(1,1);
	CPoint ptTopLeft(rect.left,rect.top);
	if (!beReverse)
		GetRotateClientRect(rect);
	if(this->m_pLyti->IsAutoCenter())
	{	
		CSize count_bound;				
		if(this->m_pLyti->GetRangeMode()==PRINT_RANGE_CURRENT_VIEW)
		{	
			CReader_PTPage* pPTPage = NULL;
			pPTPage = m_pPrinter->m_pLyti->m_PageList.GetAt(0);
			if(pPTPage && pPTPage->m_nPageIndex!=-1)
			{	
				PDSDK_FloatRect rcView = m_pPrinter->GetPVReaderViewRect(beReverse);
				float	cx = rcView.Width();
				float cy = rcView.Height();
				if (!beReverse)
				{
					count_bound.cx= (long)(cx* pPTPage->m_dbRotatePVScale);
					count_bound.cy= (long)(cy* pPTPage->m_dbRotatePVScale);
				}
				else
				{
					count_bound.cx= (long)(cx* pPTPage->m_dbPVScale);
					count_bound.cy= (long)(cy* pPTPage->m_dbPVScale);
				}
			}						
		}
		else
		{
			count_bound  = this->CountPaper_PVPageBound(paper_index);				
		}

		CSize count_margin;

		{
			count_margin =this->CountPaper_PVPageMargin();
		}
						
		int XOffsets=(int)(this->m_pLyti->GetPaperOffsetX_ScrDpi()*this->m_pLyti->GetMapScale()*2);
		int YOffsets=(int)(this->m_pLyti->GetPaperOffsetY_ScrDpi()*this->m_pLyti->GetMapScale()*2);
		
		XOffsets+=(int)(this->m_pLyti->GetPageMargin_H()*2);
		YOffsets+=(int)(this->m_pLyti->GetPageMargin_V()*2);

		if (beReverse){
			ptTopLeft.x= (rect.Width()- XOffsets-count_margin.cx-count_bound.cx )/2;		
			ptTopLeft.y= (rect.Height()-YOffsets-count_margin.cy-count_bound.cy )/2;
		}
		else{
			ptTopLeft.x= (rect.Width()- XOffsets-count_margin.cx-count_bound.cx )/2;		
			ptTopLeft.y= (rect.Height()-YOffsets-count_margin.cy-count_bound.cy )/2;
		}
	}	
	return ptTopLeft;
}


CPoint   CPDE_PrinterPreview::GetPoster_PVPaper_TopLeft_Magnify(int page_index,int paper_index)
{
	CRect rect;
	this->GetClientRect(&rect);
	rect.InflateRect(1,1);
	CPoint ptTopLeft(rect.left,rect.top);	
	if(this->m_pLyti->IsAutoCenter())
	{	
		CSize count_bound;				
		if(this->m_pLyti->GetRangeMode()==PRINT_RANGE_CURRENT_VIEW)
		{	
			CReader_PTPage* pPTPage = NULL;
			pPTPage = m_pPrinter->m_pLyti->m_PageList.GetAt(0);
			if(pPTPage && pPTPage->m_nPageIndex!=-1)
			{	
				PDSDK_FloatRect rcView = m_pPrinter->GetPVReaderViewRect();
				float	cx = rcView.Width();
				float cy = rcView.Height();
				count_bound.cx= (long)(cx* pPTPage->m_dbPVScale);
				count_bound.cy= (long)(cy* pPTPage->m_dbPVScale);
			}						
		}
		else
		{
			
			CSize dpi(this->m_pLyti->GetScreenDpi_X(),this->m_pLyti->GetScreenDpi_Y());
			CReader_PTPage* pPTPage = m_pLyti->m_PageList.GetAt(page_index);
			float bound_cx=0,bound_cy=0;
			float width= (float)(pPTPage->m_PageWidth * pPTPage->m_dbPVScale);
			float height= (float)(pPTPage->m_PageHeight * pPTPage->m_dbPVScale);
			
			if( width  > bound_cx)	bound_cx  =width;				
			if( height  > bound_cy)	bound_cy  =height;
			int nbound_cx = (int)floor(bound_cx + 0.5);
			int nbound_cy = (int)floor(bound_cy + 0.5);
			CSize bound(0,0);
			bound.cx  =PointToPixel(nbound_cx, dpi.cx);
			bound.cy  =PointToPixel(nbound_cy, dpi.cy);
			count_bound = bound;			
		}
		CReader_PTPage* pPTPage = m_pLyti->m_PageList.GetAt(page_index);
		CSize count_margin = this->CountPaper_PVPageMargin();
		
		int XOffsets=(int)(this->m_pLyti->GetPaperOffsetX_ScrDpi()*this->m_pLyti->GetMapScale()*2)*pPTPage->m_nColPaperCount;
		int YOffsets=(int)(this->m_pLyti->GetPaperOffsetY_ScrDpi()*this->m_pLyti->GetMapScale()*2)*pPTPage->m_nRowPaperCount;
		
		XOffsets+=(int)(this->m_pLyti->GetPageMargin_H()*2);
		YOffsets+=(int)(this->m_pLyti->GetPageMargin_V()*2);

		double dbOverlap = m_pLyti->GetOverlaps();
		dbOverlap = m_pPrinter->ChangeUnit(dbOverlap,iAmdEdt_PrintProvider::GetDocUnit(),UNIT_POINT,0);
		int dbOverlapx = PointToPixel(dbOverlap,m_pLyti->GetScreenDpi_X())*(pPTPage->m_nColPaperCount-1)*m_pLyti->GetMapScale();
		int dbOverlapy = PointToPixel(dbOverlap,m_pLyti->GetScreenDpi_Y())*(pPTPage->m_nRowPaperCount-1)*m_pLyti->GetMapScale();
		count_bound.cx +=dbOverlapx;
		count_bound.cy +=dbOverlapy;
		
		ptTopLeft.x= (rect.Width()*pPTPage->m_nColPaperCount- XOffsets-count_margin.cx-count_bound.cx )/2;		
		ptTopLeft.y= (rect.Height()*pPTPage->m_nRowPaperCount-YOffsets-count_margin.cy-count_bound.cy )/2;
	
	}	
	return ptTopLeft;
}

CRect CPDE_PrinterPreview::GetPoster_Page_PVRect_Magnify(int page_index,int paper_index)
{
	CPoint topleft= GetPoster_PVPaper_TopLeft_Magnify(page_index,paper_index);

	CReader_PTPage* pPTPage = m_pLyti->m_PageList.GetAt(page_index);
	
	AdjustPoster_MagnifyColRow();
	int nCol = m_pLyti->GetPosterMagnifyCol();
	int nRow = m_pLyti->GetPosterMagnifyRow();
	CRect rc_Client;
	GetClientRect(rc_Client);
	rc_Client.InflateRect(1,1);
	double dbMapScale = m_pLyti->GetMapScale();

	double dbOverlap = m_pLyti->GetOverlaps();
	dbOverlap = m_pPrinter->ChangeUnit(dbOverlap,iAmdEdt_PrintProvider::GetDocUnit(),UNIT_POINT,0);
	
	int dbOverlapx = PointToPixel(dbOverlap,m_pLyti->GetScreenDpi_X());
	int dbOverlapy = PointToPixel(dbOverlap,m_pLyti->GetScreenDpi_Y());

	if(this->m_pLyti->GetRangeMode()==PRINT_RANGE_CURRENT_VIEW)
	{ 
		
		PDSDK_FloatRect recReaderView=m_pPrinter->GetPVReaderViewRect();	
		topleft.x= (long)(topleft.x +  recReaderView.left*  pPTPage->m_dbPVScale *(-1));
		topleft.y = (long)(topleft.y +  recReaderView.bottom *  pPTPage->m_dbPVScale *(-1));	
	}
	
	CSize page_size(m_pPrinter->GetPageWidth_ScrDpi(pPTPage),m_pPrinter->GetPageHeight_ScrDpi(pPTPage));
	CRect page_rect;
	page_rect.left=topleft.x;
	if (nCol)
	{
		page_rect.left= page_rect.left-nCol*(rc_Client.Width()-m_pLyti->GetPaperOffsetX_ScrDpi()*2*dbMapScale-dbOverlapx*dbMapScale);
	}	
	page_rect.right=page_rect.left+page_size.cx*pPTPage->m_dbPVScale;
	page_rect.top =topleft.y;
	if (nRow)
	{
		
		page_rect.top = page_rect.top-nRow*(rc_Client.Height()-m_pLyti->GetPaperOffsetY_ScrDpi()*2*dbMapScale-dbOverlapy*dbMapScale);
	}
	page_rect.bottom = page_rect.top+page_size.cy*pPTPage->m_dbPVScale;
	return page_rect;
}


CRect CPDE_PrinterPreview::GetPage_PVRect(int page_index)
{		
	BOOL bAutoRotate=CanAutoRotate();
	CRect rect(0,0,0,0);
	CReader_PTPage* pPTPage = NULL;
	pPTPage = m_pPrinter->m_pLyti->m_PageList.GetAt(page_index);
	if(pPTPage && pPTPage->m_nPageIndex!=-1)
	{	
		
		CPoint topleft(0,0);
		if (m_pLyti->GetScaleType()==PRINT_ZOOM_MODE_TILE_LARGE_PAGES && IsMagnifying())
		{
			return GetPoster_Page_PVRect_Magnify(page_index,pPTPage->m_nPaperIndex);	
		}
		else
		{
			if (m_pLyti->GetScaleType()==PRINT_ZOOM_MODE_TILE_LARGE_PAGES && (m_pLyti->GetPosterVertPaperCount()>1 || m_pLyti->GetPosterHorzPaperCount()>1))
			{
				AdjustPoster_MagnifyColRow();
			}
			topleft = this->GetPVPaper_TopLeft(pPTPage->m_nPaperIndex,!bAutoRotate);	
		}
		CSize page_size(m_pPrinter->GetPageWidth_ScrDpi(pPTPage),m_pPrinter->GetPageHeight_ScrDpi(pPTPage));	
		if(this->m_pLyti->GetRangeMode()==PRINT_RANGE_CURRENT_VIEW)
		{	
			PDSDK_FloatRect  rdv_rect=m_pPrinter->GetPVReaderViewRect(!bAutoRotate);
			if (bAutoRotate)
			{
				rect.left= (long)(topleft.x +  rdv_rect.left*  pPTPage->m_dbRotatePVScale *(-1));
				rect.top = (long)(topleft.y +  rdv_rect.bottom *  pPTPage->m_dbRotatePVScale *(-1)); 
				rect.right = (long)(rect.left +  page_size.cy  * pPTPage->m_dbRotatePVScale);
				rect.bottom  = (long)(rect.top  +  page_size.cx*  pPTPage->m_dbRotatePVScale);	
			}
			else
			{
				rect.left= (long)(topleft.x +  rdv_rect.left*  pPTPage->m_dbPVScale *(-1));
				rect.top = (long)(topleft.y +  rdv_rect.bottom *  pPTPage->m_dbPVScale *(-1)); 
				rect.right = (long)(rect.left +  page_size.cx  * pPTPage->m_dbPVScale);
				rect.bottom  = (long)(rect.top  +  page_size.cy*  pPTPage->m_dbPVScale);	
			}
		}
		else
		{
			int col=m_pPrinter->GetPageCol(page_index);
			int row=m_pPrinter->GetPageRow(page_index);
			
			CSize bound=this->GetPaper_PVPageBound(pPTPage->m_nPaperIndex);
			int page_margin_x=this->m_pLyti->GetPageMargin_X();
			int page_margin_y=this->m_pLyti->GetPageMargin_Y();
			rect.left=topleft.x + (bound.cx   + page_margin_x) * col + m_pLyti->GetPageMargin_H();
			rect.top =topleft.y + (bound.cy  +  page_margin_y )* row + m_pLyti->GetPageMargin_V();
			
			
			CSize offset(0,0);
			offset.cx=(long)((bound.cx-page_size.cx* pPTPage->m_dbPVScale)/2);
			offset.cy=(long)((bound.cy-page_size.cy* pPTPage->m_dbPVScale)/2);
			rect.left+=(long)((offset.cx>0)? offset.cx:0);
			rect.top +=(long)((offset.cy>0)? offset.cy:0);	
			
			rect.right = (long)(rect.left +  page_size.cx  * pPTPage->m_dbPVScale);
			rect.bottom  = (long)(rect.top  +  page_size.cy *  pPTPage->m_dbPVScale);	
		}
	
	}
	

	{
		int nOffsetX=(int)(this->m_pLyti->GetPaperOffsetX_ScrDpi()*this->m_pLyti->GetMapScale());
		int nOffsetY=(int)(this->m_pLyti->GetPaperOffsetY_ScrDpi()*this->m_pLyti->GetMapScale());
		int width=rect.Width();
		int height=rect.Height();
		rect.left+=nOffsetX;
		rect.top +=nOffsetY;
		rect.right=rect.left+width;
		rect.bottom=rect.top+height;	
	}
	return rect;
}




void CPDE_PrinterPreview::GetClientRect(LPRECT lpRect) const
{	
	CWnd ::GetClientRect(lpRect);
	lpRect->left  +=PRINT_BOUND_BORDER_SIZE;
	lpRect->right -=PRINT_BOUND_BORDER_SIZE;
	lpRect->top   +=PRINT_BOUND_BORDER_SIZE;
	lpRect->bottom-=PRINT_BOUND_BORDER_SIZE;
	return;	
}


CRect  CPDE_PrinterPreview::GetPVReaerViewClipRect()
{
	BOOL bCanAutoRotate=CanAutoRotate();
	CRect rc_Clip;	
	this->GetClientRect(rc_Clip); 
	rc_Clip.InflateRect(1,1);
	CReader_PTPage* pPTPage = NULL;
	pPTPage = m_pPrinter->m_pLyti->m_PageList.GetAt(0);
	if(pPTPage && pPTPage->m_nPageIndex!=-1)
	{
		CRect rc_View;
		CPoint topleft =this->GetPVPaper_TopLeft(pPTPage->m_nPaperIndex,!bCanAutoRotate);
		rc_View.left=(topleft.x  >0 )? topleft.x :0;
		rc_View.top= (topleft.y  >0 )? topleft.y :0;

		PDSDK_FloatRect rcReaderView= m_pPrinter->GetPVReaderViewRect(!bCanAutoRotate);
		if (bCanAutoRotate)
		{
			rc_View.right = (long)(rc_View.left + rcReaderView.Width()  * pPTPage->m_dbRotatePVScale);
			rc_View.bottom = (long)(rc_View.top  + rcReaderView.Height() * pPTPage->m_dbRotatePVScale);

			
			double dbHeight=m_pPrinter->m_dbHeight;
			double dbWidth=m_pPrinter->m_dbWidth;
			int iRealHeigh = rc_Clip.Width()/dbHeight*dbWidth; 
			int iPosHeigh = (rc_Clip.Height() - iRealHeigh)/2;

			rc_Clip.top = rc_Clip.top + iPosHeigh;
			rc_Clip.bottom = rc_Clip.top + iRealHeigh;
			rc_Clip.top = rc_Clip.top + rc_View.top;
			rc_Clip.left = rc_Clip.left + rc_View.left;
			rc_Clip.bottom = rc_Clip.top + rc_View.Height();
			rc_Clip.right = rc_Clip.left + rc_View.Width();
		}
		else
		{
			rc_View.right = (long)(rc_View.left + rcReaderView.Width()  * pPTPage->m_dbPVScale);
			rc_View.bottom = (long)(rc_View.top  + rcReaderView.Height() * pPTPage->m_dbPVScale);

			if(rc_View.left   > rc_Clip.left && rc_View.left   <rc_Clip.right ) rc_Clip.left  = rc_View.left;
			if(rc_View.right  > rc_Clip.left && rc_View.right  <rc_Clip.right ) rc_Clip.right = rc_View.right;		
			if(rc_View.top    > rc_Clip.top  && rc_View.top    <rc_Clip.bottom) rc_Clip.top   = rc_View.top;
			if(rc_View.bottom > rc_Clip.top  && rc_View.bottom <rc_Clip.bottom) rc_Clip.bottom= rc_View.bottom;
		}
	}
	return rc_Clip;
}


BOOL CPDE_PrinterPreview::CanAutoRotate()
{
	if (!m_pLyti->IsAutoRotate()||m_pLyti->GetRangeMode()!=PRINT_RANGE_CURRENT_VIEW||m_pPrinter->m_bSnapShot)
	{
		return FALSE;
	}
	CReader_PTPage* pPTPage = NULL;
	pPTPage = m_pPrinter->m_pLyti->m_PageList.GetAt(0);
	if(pPTPage && pPTPage->m_nPageIndex!=-1)
	{
		int nScreenDpi_Y=this->m_pLyti->GetScreenDpi_Y();
		int nScreenDpi_X=this->m_pLyti->GetScreenDpi_X();
		int	page_width =PointToPixel(pPTPage->m_PageWidth,nScreenDpi_X);
		int	page_height=PointToPixel(pPTPage->m_PageHeight,nScreenDpi_Y);
		if (page_width<page_height)
		{
			return FALSE;
		}

		if (m_pPrinter&&(m_pPrinter->m_dbHeight<m_pPrinter->m_dbWidth)) 
		{
			return FALSE;
		}
		return TRUE;
	}
	return FALSE;
}


void CPDE_PrinterPreview::GetRotateClientRect(CRect &rcClient)
{
	if (!m_pPrinter) return;
	
	double dbHeight=m_pPrinter->m_dbHeight;
	double dbWidth=m_pPrinter->m_dbWidth;
	int iRealHeigh = rcClient.Width()/dbHeight*dbWidth; 
	int iPosHeigh = (rcClient.Height() - iRealHeigh)/2;

	rcClient.top = rcClient.top + iPosHeigh;
	rcClient.bottom = rcClient.top + iRealHeigh;
}


void     CPDE_PrinterPreview::DrawPreviewBorder(CDC * pDC){
	ASSERT(pDC);
	if (pDC==NULL)
		return;
	CRect rect;
	CWnd::GetClientRect(&rect);
	
	if (CanAutoRotate())
		GetRotateClientRect(rect);
	CRgn rgn;	
	rgn.CreateRectRgn  (rect.left-1 , rect.top-1, rect.right+1, rect.bottom+1 );
	pDC->SelectClipRgn(&rgn);	
	m_pPrinter->DrawBound(pDC,rect,PRINT_BORDER_PREVIEW_SIZE,CLR_DLG_BG);
	rgn.DeleteObject();
	return ;
}


void CPDE_PrinterPreview::DrawPosterDottedline(CDC * pDC)
{
	int hori_count = m_pLyti->GetPosterHorzPaperCount();
	int vert_count = m_pLyti->GetPosterVertPaperCount();
	if (hori_count==1 && vert_count==1)
	{
		return;
	}
	ASSERT(pDC);
	if (pDC==NULL)
		return;
	
	CRect rc_ExceptClip_Magnify = DrawPosterLButtonDownArea(pDC);
	
	CRect rect;
	CWnd::GetClientRect(&rect);	
	CRgn rgn;	
	rgn.CreateRectRgn  (rect.left , rect.top, rect.right+1, rect.bottom+1 );
	pDC->SelectClipRgn(&rgn);
	pDC->ExcludeClipRect(rc_ExceptClip_Magnify);
	
	CRect rc_ExceptClip = DrawPosterMousePointArea(pDC);
	pDC->ExcludeClipRect(rc_ExceptClip);
	
	CPen pen;
	LOGBRUSH LogBrush;
    LogBrush.lbColor = RGB(150,150,150);
    LogBrush.lbStyle = PS_SOLID;
    pen.CreatePen( PS_COSMETIC | PS_ALTERNATE , 1, &LogBrush, 0, NULL );

	CPen *temPen = pDC->SelectObject(&pen);

	double dbOverlap = m_pLyti->GetOverlaps();
	dbOverlap = m_pPrinter->ChangeUnit(dbOverlap,iAmdEdt_PrintProvider::GetDocUnit(),UNIT_POINT,0)*m_pLyti->GetMapScale();
	int dbOverlapx = PointToPixel(dbOverlap,m_pLyti->GetScreenDpi_X());
	int dbOverlapy = PointToPixel(dbOverlap,m_pLyti->GetScreenDpi_Y());
	
	for (int i=1;i<hori_count;i++)
	{
		pDC->MoveTo((rect.right-dbOverlapx)*i/hori_count, rect.top);
		pDC->LineTo((rect.right-dbOverlapx)*i/hori_count, rect.bottom);
	}
	
	for (int j=1;j<vert_count;j++)
	{
		pDC->MoveTo(rect.left, (rect.bottom-dbOverlapy)*j/vert_count);
		pDC->LineTo(rect.right, (rect.bottom-dbOverlapy)*j/vert_count);
	}
	pDC->SelectObject(&temPen);	
	pen.DeleteObject();

	rgn.DeleteObject();
}

CRect CPDE_PrinterPreview::DrawPosterLButtonDownArea(CDC* pDC)
{
	int nCol = m_pLyti->GetPosterMagnifyCol();
	int nRow = m_pLyti->GetPosterMagnifyRow();
	if (nCol==-1 && nRow==-1)
	{
		return CRect(0,0,0,0);
	}
	CRect rc_AreaWithOverlap = CountPoster_ReDrawAreaColRow(nCol, nRow);

	ASSERT(pDC);
	if (pDC==NULL)
		return CRect(0,0,0,0);;
	CRect rect;
	CWnd::GetClientRect(&rect);	
	CRgn rgn;	
	rgn.CreateRectRgn  (rect.left , rect.top, rect.right+1, rect.bottom+1 );
	pDC->SelectClipRgn(&rgn);
	
	CPen pen;
	LOGBRUSH LogBrush;
    LogBrush.lbColor = RGB(150,150,150);
    LogBrush.lbStyle = PS_SOLID;
    pen.CreatePen( PS_COSMETIC | PS_ALTERNATE , 1, &LogBrush, 0, NULL );
	CPen *temPen = pDC->SelectObject(&pen);
	
	pDC->MoveTo(rc_AreaWithOverlap.left, rc_AreaWithOverlap.top);
	pDC->LineTo(rc_AreaWithOverlap.right , rc_AreaWithOverlap.top);
	pDC->LineTo(rc_AreaWithOverlap.right , rc_AreaWithOverlap.bottom);
	pDC->LineTo(rc_AreaWithOverlap.left , rc_AreaWithOverlap.bottom);
	pDC->LineTo(rc_AreaWithOverlap.left , rc_AreaWithOverlap.top);
	
	rc_AreaWithOverlap.InflateRect(1,1);
	m_pPrinter->DrawBound(pDC,rc_AreaWithOverlap,PRINT_BOUND_BORDER_SIZE,RGB(96,96,96));
	
	pDC->SelectObject(&temPen);	
	pen.DeleteObject();
	rgn.DeleteObject();
	return rc_AreaWithOverlap;
}

CRect CPDE_PrinterPreview::DrawPosterMousePointArea(CDC* pDC)
{
	int nCol = m_pLyti->GetPosterMousePointCol();
	int nRow = m_pLyti->GetPosterMousePointRow();
	if (nCol<0 || nRow<0) return CRect(0,0,0,0);

	CRect rc_AreaWithOverlap = CountPoster_ReDrawAreaColRow(nCol,nRow);
	
	ASSERT(pDC);
	if (pDC==NULL)
		return rc_AreaWithOverlap;

	CPen pen;
	LOGBRUSH LogBrush;
    LogBrush.lbColor = RGB(150,150,150);
    LogBrush.lbStyle = PS_SOLID;
    pen.CreatePen( PS_COSMETIC | PS_ALTERNATE , 1, &LogBrush, 0, NULL );
	CPen *temPen = pDC->SelectObject(&pen);

	pDC->MoveTo(rc_AreaWithOverlap.left, rc_AreaWithOverlap.top);
	pDC->LineTo(rc_AreaWithOverlap.right , rc_AreaWithOverlap.top);
	pDC->LineTo(rc_AreaWithOverlap.right , rc_AreaWithOverlap.bottom);
	pDC->LineTo(rc_AreaWithOverlap.left , rc_AreaWithOverlap.bottom);
	pDC->LineTo(rc_AreaWithOverlap.left , rc_AreaWithOverlap.top);
	
	rc_AreaWithOverlap.InflateRect(1,1);
	m_pPrinter->DrawBound(pDC,rc_AreaWithOverlap,PRINT_BOUND_BORDER_SIZE,RGB(128,128,128));

	pDC->SelectObject(&temPen);	
	pen.DeleteObject();
	
	return rc_AreaWithOverlap;
}


void CPDE_PrinterPreview::StartRending(CDC * pDC)
{
	
	if(m_pContextList.GetSize()!=0)
	{
		for(int i=m_pContextList.GetSize()-1; i>=0; i--)
		{
			CPDE_PrinterRenderContext* pContext = NULL;
			pContext = m_pContextList.GetAt(i);
			delete pContext;
		}
		m_pContextList.RemoveAll();
	}
	int nCount = m_pPrinter->m_pLyti->m_PageList.GetSize();
	for(int i=0;i<nCount;i++)
	{
		CReader_PTPage *pPTPage = m_pPrinter->m_pLyti->m_PageList.GetAt(i);
		if(pPTPage)
		{
			if(pPTPage->m_bPVVisible && pPTPage->m_nPageIndex!=-1)
			{
				
				int nRotate = pPTPage->m_nRotate;
				CRect page_rect = this->GetPage_PVRect(i);
				if (CanAutoRotate()){
					nRotate = 0;
				}
				
					
				this->RendingPage(pDC,page_rect,pPTPage->m_nPageIndex,nRotate,UITOOL_DRAW_DISPLAY);		
				if(this->m_pLyti->GetDispMode()==PRINT_DISP_MODE_SINGLE_PAGE)   
					break;	
			}	
		}
	}
}

BOOL CPDE_PrinterPreview::RendingPage(CDC * pDC,CRect page_rect ,
								 int page_index,int nRotate,DWORD dwFlags)
{
	ASSERT(pDC);
	if (pDC==NULL)
		return FALSE;
	
	IPDF_WindowsDevice * pDevice = PDSDK_CreateWindowsDevice();
	pDevice->Attach(pDC->m_hDC);
		
	
	IPDF_Page * pPDFPage = m_pPrinter->GetPDFPage(page_index);
	if(!pPDFPage) return FALSE; 	
		
	
	this->FPDF_PreViewRenderPage(pDevice,page_index,pPDFPage,page_rect.left,page_rect.top,
		page_rect.Width(),page_rect.Height(),nRotate,0);

	return TRUE;	
	
}

extern void DropContext( void* data);




void  CPDE_PrinterPreview::FPDF_PreViewRenderPage(IPDF_WindowsDevice* pDevice, int nPageIndex,
										 IPDF_Page* pPage, int start_x, int start_y,
										 int size_x, int size_y, int nRotate,int flags)
{
	if (pPage==NULL) return;
	
	pPage->LockPage();
	CPDE_PrinterRenderContext * pContext = new CPDE_PrinterRenderContext;
	pContext->m_pDevice = pDevice;
	pContext->m_pPage = pPage;
	pContext->m_nPageIndex = nPageIndex;
	FPDF_RenderPage_Progressive(pContext, pPage, start_x, start_y, size_x, size_y, nRotate, flags);
	m_pContextList.Add(pContext);
	pPage->UnlockPage();

}


void CPDE_PrinterPreview::FPDF_RenderPage_Progressive(CPDE_PrinterRenderContext* pContext, IPDF_Page* page, int start_x, int start_y, 
											 int size_x, int size_y,int nRotate,int flags)
{	
		IPDF_Page* pPage = page;
		if (pPage == NULL) 
			return;
	
		(iAmdEdt_PrintProvider::IsPrintUseGraphics() )?
			m_pOptions->m_Flags |= PDSDK_RENDER_PRINTGRAPHICTEXT : m_pOptions->m_Flags &= ~PDSDK_RENDER_PRINTGRAPHICTEXT;
		m_pOptions->m_Flags |= PDSDK_RENDER_PRINTPREVIEW | PDSDK_RENDER_LIMITEDIMAGECACHE;
		
		if(this->m_pLyti->IsPrintGray())
		{
			m_pOptions->m_ColorMode = PDSDK_RENDER_COLOR_GRAY;
			m_pOptions->m_BackColor = RGB(255,255,255);
			m_pOptions->m_ForeColor = RGB(0,0,0);
		}
		else
		{
			m_pOptions->m_ColorMode = PDSDK_RENDER_COLOR_NORMAL;
		}
		
	


		pPage->LockPage();

		CRect rcIntersect(0,0,0,0);
		CRect rcClient;
		GetClientRect(rcClient);
		if (m_pLyti->GetScaleType()==PRINT_ZOOM_MODE_TILE_LARGE_PAGES && IsMagnifying())
		{
			rcClient.right++;
			rcClient.bottom++;
		}

		BOOL bCanAutoRotate=CanAutoRotate();
		if (bCanAutoRotate)
		{
			
			double dbHeight=m_pPrinter->m_dbHeight;
			double dbWidth=m_pPrinter->m_dbWidth;
			int iRealHeigh = rcClient.Width()/dbHeight*dbWidth; 
			int iPosHeigh = (rcClient.Height() - iRealHeigh)/2;

			rcClient.top = 0;
			rcClient.bottom = iRealHeigh;
			rcClient.right = rcClient.Width();
			rcClient.left = 0;
		}
		CRect rcPage(start_x,start_y,start_x+size_x,start_y+size_y);
		rcIntersect.IntersectRect(rcClient,rcPage);
		if (rcIntersect.IsRectEmpty()){
			pPage->UnlockPage();
			return;
		}
		double pagestartx = rcIntersect.left-start_x;
		double pagestarty =	rcIntersect.top-start_y;
	
		
		if (NULL == pContext->m_pDisplayMatrix) {
			pContext->m_pDisplayMatrix = PDSDK_NewMatrix();
		}
		pPage->GetDisplayMatrix(pContext->m_pDisplayMatrix, -pagestartx, -pagestarty, size_x, size_y, nRotate);
		pContext->m_pDevice->SaveState();
		if(pContext->m_pContext != NULL)
			pContext->m_pContext->Release();
		pContext->m_pContext = PDSDK_NewRenderContext();
			
		int nPrintWhat=this->m_pLyti->GetPrintWhatMode();
		if (nPrintWhat == PRINT_WHAT_DOCUMENT_MAKEUPS || nPrintWhat == PRINT_WHAT_DOCUMENT 
			|| nPrintWhat == PRINT_WHAT_DOCUMENT_STAMPS)
		{
			pContext->m_pContext->Create(pPage, pContext->m_pDisplayMatrix);
		}

		pContext->m_pAnnots = pPage->LoadAnnotList();
		m_pPrinter->DisplayAnnots(pContext->m_pAnnots,pPage, pContext->m_pContext, TRUE, pContext->m_pDisplayMatrix, TRUE, m_pOptions, pContext->m_nPageIndex);

		if(pContext->m_pBitmap != NULL)
			pContext->m_pBitmap->Release();
		
		BOOL ret = FALSE;
		int format = DIB_RGB;
		if (pPage->BackgroundAlphaNeeded())			
			format = DIB_ARGB;
		pContext->m_pBitmap = PDSDK_NewDIBitmap(format, rcIntersect.Width(), rcIntersect.Height());
		pContext->m_pBitmap->Clear(RGB(255,255,255));

		if(pContext->m_pFxgeDevice != NULL)
			pContext->m_pFxgeDevice->Release();
		pContext->m_pFxgeDevice = PDSDK_CreateFxgeDevice();
		pContext->m_pFxgeDevice->Attach(pContext->m_pBitmap);

		if(pContext->m_pRenderer == NULL)
			pContext->m_pRenderer = PDSDK_NewProgressiveRenderer();

		pContext->m_startx = rcIntersect.left;
		pContext->m_starty = rcIntersect.top;

		try
		{ 
			CReader_Pause pause;
			pause.SetTicks(70);
		    pContext->m_pRenderer->Start(pContext->m_pContext, pContext->m_pFxgeDevice, m_pOptions,&pause);
		}
		catch (...) 
		{
		}	

		pPage->UnlockPage();
}

void CPDE_PrinterPreview::OnTimer(UINT nIDEvent) 
{
	if(m_bIsUpdate)
	{
		KillTimer(1);
	}
	else
	{
	   int nCount = m_pContextList.GetSize();
	   if(nCount == 0)
	   {
		   KillTimer(1);
	   }
	   else
	   {
		   for(int i=nCount-1; i>=0; i--)
		   {	
			   CPDE_PrinterRenderContext *pContext = m_pContextList.GetAt(i);
			   if(pContext->m_pRenderer && pContext->m_pRenderer->GetStatus()!=PDSDK_RENDERSTATUS_DONE)
				{
					CReader_Pause pause;
					pause.SetTicks(70);
					pContext->m_pRenderer->Continue(&pause);
				}
				else
				{
					delete pContext;
					m_pContextList.RemoveAt(i);
			
				}		
		   } 
	   }
	   InvalidateRect(NULL);
	   UpdateWindow();
	}
	CStatic::OnTimer(nIDEvent);
}




void CPDE_PrinterPreview::DoubleBufferRefresh(CDC * pDC)
{
	CRect rc_Client;
	GetClientRect(rc_Client);
	rc_Client.InflateRect(1,1);
	if (CanAutoRotate())
		GetRotateClientRect(rc_Client);

	CBitmap* pOldBitmap;
	CBitmap* pMemBitmap;
	CDC* pMemDC=NULL;
	pMemDC=new CDC();
	if (pMemDC==NULL)
		return;
	pMemBitmap=new CBitmap();
	pMemDC->CreateCompatibleDC(pDC); 
	pMemBitmap->CreateCompatibleBitmap(pDC,rc_Client.Width(),rc_Client.Height()); 
	pOldBitmap=pMemDC->SelectObject(pMemBitmap); 
	CBrush brush(CSkinMgr::Get()->m_clrViewBg.ToCOLORREF());
	pMemDC->FillRect(CRect(0,0,rc_Client.Width(),rc_Client.Height()),&brush);    
	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	pWinDC->Attach(pMemDC->GetSafeHdc());
	pWinDC->SetDIBits(m_PTPreViewBitmap, 0, 0);
	pDC->BitBlt(rc_Client.left,rc_Client.top,rc_Client.Width(),rc_Client.Height(),pMemDC,0,0,SRCCOPY);
	
	pMemBitmap->DeleteObject();
	pMemDC->DeleteDC();
	delete pMemBitmap;
	delete pMemDC;
}

void CPDE_PrinterPreview::OnPaint() 
{
	CPaintDC dc(this); 
    
	CRect rc_Clip;	
	this->GetClientRect(rc_Clip); 
	
	if(this->m_pLyti->GetRangeMode()==PRINT_RANGE_CURRENT_VIEW){
		if (m_pLyti->GetScaleType()==PRINT_ZOOM_MODE_TILE_LARGE_PAGES && IsMagnifying())
		{
			int nCount = m_pPrinter->m_pLyti->m_PageList.GetSize();
			for(int i=0;i<nCount;i++)
			{
				CReader_PTPage *pPTPage = m_pPrinter->m_pLyti->m_PageList.GetAt(i);
				if(pPTPage)
				{
					if(pPTPage->m_bPVVisible && pPTPage->m_nPageIndex!=-1)
					{
						CPoint topleft= GetPoster_PVPaper_TopLeft_Magnify(i,pPTPage->m_nPaperIndex);
						rc_Clip.left      = (topleft.x  >0 )? topleft.x:0;
						rc_Clip.top       = (topleft.y  >0 )? topleft.y:0;
						
						PDSDK_FloatRect rcReaderView=m_pPrinter->GetPVReaderViewRect();	
						int nPaperCol = m_pLyti->GetPosterMagnifyCol();
						int nPaperRow = m_pLyti->GetPosterMagnifyRow();
						if (nPaperCol !=0)
						{
							rc_Clip.left = 0;
						}
						if (nPaperRow !=0)
						{
							rc_Clip.top = 0;
						}
						if (nPaperCol == pPTPage->m_nColPaperCount-1)
						{
							rc_Clip.right -= topleft.x;
						}
						else
						{
							rc_Clip.right = (long)(rc_Clip.left+ rcReaderView.Width()  * pPTPage->m_dbPVScale);
						}
						
						if (nPaperRow == pPTPage->m_nRowPaperCount-1)
						{
							rc_Clip.bottom -= topleft.y;
						}
						else
						{
							rc_Clip.bottom = (long)(rc_Clip.top + rcReaderView.Height() * pPTPage->m_dbPVScale);
						}
						if (!m_pLyti->IsAutoCenter())
						{
							CRect rect;
							this->GetClientRect(&rect);
							rect.InflateRect(1,1);
							CPoint ptTopLeft(rect.left,rect.top);	
							PDSDK_FloatRect rcView = m_pPrinter->GetPVReaderViewRect();
							float	cx = rcView.right - rcView.left;
							float cy = rcView.top - rcView.bottom;
							CSize count_bound;
							count_bound.cx= (long)(cx* pPTPage->m_dbPVScale);
							count_bound.cy= (long)(cy* pPTPage->m_dbPVScale);

							CSize count_margin = this->CountPaper_PVPageMargin();

							int XOffsets=(int)(this->m_pLyti->GetPaperOffsetX_ScrDpi()*this->m_pLyti->GetMapScale()*2)*pPTPage->m_nColPaperCount;
							int YOffsets=(int)(this->m_pLyti->GetPaperOffsetY_ScrDpi()*this->m_pLyti->GetMapScale()*2)*pPTPage->m_nRowPaperCount;
							
							XOffsets+=(int)(this->m_pLyti->GetPageMargin_H()*2);
							YOffsets+=(int)(this->m_pLyti->GetPageMargin_V()*2);

							double dbOverlap = m_pLyti->GetOverlaps();
							dbOverlap = m_pPrinter->ChangeUnit(dbOverlap,iAmdEdt_PrintProvider::GetDocUnit(),UNIT_POINT,0);
							int dbOverlapx = PointToPixel(dbOverlap,m_pLyti->GetScreenDpi_X())*(pPTPage->m_nColPaperCount-1)*m_pLyti->GetMapScale();
							int dbOverlapy = PointToPixel(dbOverlap,m_pLyti->GetScreenDpi_Y())*(pPTPage->m_nRowPaperCount-1)*m_pLyti->GetMapScale();
							count_bound.cx +=dbOverlapx;
							count_bound.cy +=dbOverlapy;

							ptTopLeft.x= (rect.Width()*pPTPage->m_nColPaperCount- XOffsets-count_margin.cx-count_bound.cx );		
							ptTopLeft.y= (rect.Height()*pPTPage->m_nRowPaperCount-YOffsets-count_margin.cy-count_bound.cy );
							rc_Clip.bottom -= ptTopLeft.y;
							rc_Clip.right -= ptTopLeft.x;
						}
					}
				}
			}
		}
		else
		{
			rc_Clip=this->GetPVReaerViewClipRect();	
		}
	}	
	                                     
	CRgn rgn;	
	rgn.CreateRectRgn (rc_Clip.left,rc_Clip.top,rc_Clip.right+2,rc_Clip.bottom+2);
	dc.SelectClipRgn(&rgn);


	if(m_bIsUpdate)
	{
		
		CRect rcClient;
		GetClientRect(rcClient);
		rcClient.InflateRect(1,1);
		if (CanAutoRotate())
			GetRotateClientRect(rcClient);
		if (m_PTPreViewBitmap != NULL)
			m_PTPreViewBitmap->Release();
		m_PTPreViewBitmap = PDSDK_NewDIBitmap(DIB_RGB, rcClient.Width(), rcClient.Height());
		m_PTPreViewBitmap->Clear(COLOR_ARGB_MAKE(255, CSkinMgr::Get()->m_clrViewBg.GetR(), CSkinMgr::Get()->m_clrViewBg.GetG(), CSkinMgr::Get()->m_clrViewBg.GetB()));
		m_pFxgeDevice->Attach(m_PTPreViewBitmap);

		m_bIsUpdate = FALSE;
		m_pause.SetTicks(100);
		StartRending(&dc);
		
		SetTimer(1,0,NULL);
		
	}

	int nCount = m_pContextList.GetSize();
	for(int i=0; i<nCount; i++)
	{	
		CPDE_PrinterRenderContext *pContext = m_pContextList.GetAt(i);
		
			if(pContext->m_pBitmap==NULL)
				break;
			m_pFxgeDevice->SetDIBits(pContext->m_pBitmap,pContext->m_startx,pContext->m_starty);
			
			DrawPopupContent(pContext);
		
		
	}
	
	
	rgn.DeleteObject();
	
	DoubleBufferRefresh(&dc);
	

	
	
	if(this->m_pLyti->IsDrawPageBorder())
	{
		int nCount=m_pPrinter->m_pLyti->m_PageList.GetSize();
		for(int i=0;i<nCount;i++)
		{	
			CReader_PTPage *pPTPage = m_pPrinter->m_pLyti->m_PageList.GetAt(i);
			if(pPTPage)
			{
				if(pPTPage->m_bPVVisible && pPTPage->m_nPageIndex!=-1)
				{
					
					CRect page_rect=this->GetPage_PVRect(i);
					m_pPrinter->DrawPageBorder(&dc,page_rect,  UITOOL_DRAW_DISPLAY);	
					
					if(this->m_pLyti->GetDispMode()==PRINT_DISP_MODE_SINGLE_PAGE)   
						break;	
				}	
			}
		}
	}

	if (this->m_pLyti->GetScaleType()==PRINT_ZOOM_MODE_TILE_LARGE_PAGES && !IsMagnifying())
	{
		DrawPosterDottedline(&dc);
	}

	this->DrawPreviewBorder(&dc);
	
}

void   CPDE_PrinterPreview::DrawPopupContent(CPDE_PrinterRenderContext *pContext)
{

}

HBRUSH CPDE_PrinterPreview::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) 
{
	HBRUSH hbr = CStatic::OnCtlColor(pDC, pWnd, nCtlColor);
	
	return m_hStaticBrush;
	return hbr;
}

BOOL CPDE_PrinterPreview::OnEraseBkgnd(CDC* pDC) 
{
	
	if (m_pLyti->GetRangeMode()!=PRINT_RANGE_CURRENT_VIEW) return TRUE;
	
	CRect rect;
	this->GetClientRect(&rect);
	rect.InflateRect(1,1);
	if (CanAutoRotate())
		GetRotateClientRect(rect);
	pDC->FillSolidRect(rect, CSkinMgr::Get()->m_clrViewBg.ToCOLORREF());	
	return TRUE;

}

void CPDE_PrinterPreview::OnMouseMove(UINT nFlags, CPoint point) 
{
	
	if (m_pLyti->GetScaleType()!=PRINT_ZOOM_MODE_TILE_LARGE_PAGES || IsMagnifying()) return;
	int nTotalCol = m_pLyti->GetPosterHorzPaperCount();
	int nTotalRow = m_pLyti->GetPosterVertPaperCount();
	if (nTotalCol ==1 && nTotalRow==1) return;
	
	if (!m_bTracking)
	{
		TRACKMOUSEEVENT       tme;       
		tme.cbSize=sizeof(TRACKMOUSEEVENT);       
		tme.dwFlags=TME_LEAVE;         
		tme.hwndTrack=m_hWnd;   
		if (::_TrackMouseEvent(&tme)) 
        {
            m_bTracking = TRUE;   
        } 
	}
	
	BOOL bUpdate = TRUE;
	int nCol=0,nRow=0;
	int nPreCol = m_pLyti->GetPosterMousePointCol();
	int nPreRow = m_pLyti->GetPosterMousePointRow();
	CountPoster_MousePointColRow(&nCol,&nRow,point);
	m_pLyti->SetPosterMousePointCol(nCol);
	m_pLyti->SetPosterMousePointRow(nRow);
	if (nCol==nPreCol && nRow ==nPreRow)
	{
		bUpdate =FALSE;
	}
	if (bUpdate)
	{
		
		CRect rc_Clip1 = CountPoster_ReDrawAreaColRow(nPreCol,nPreRow);
		rc_Clip1.InflateRect(2,2);
		CRect rc_Clip2 = CountPoster_ReDrawAreaColRow(nCol,nRow);
		rc_Clip2.InflateRect(2,2);
		
		BOOL bResult = rc_Clip1.UnionRect(rc_Clip1,rc_Clip2);
		
		InvalidateRect(rc_Clip1);
	}
	CStatic::OnMouseMove(nFlags, point);
}

LRESULT CPDE_PrinterPreview::OnMouseLeave(WPARAM wParam, LPARAM lParam) 
{
	
	m_bTracking=FALSE;
	if (m_pLyti->GetScaleType()!=PRINT_ZOOM_MODE_TILE_LARGE_PAGES || IsMagnifying()) return 0;
	m_pLyti->SetPosterMousePointCol(-1);
	m_pLyti->SetPosterMousePointRow(-1);
	InvalidateRect(NULL);
	return TRUE;
}

void CPDE_PrinterPreview::OnLButtonDblClk(UINT nFlags, CPoint point) 
{
	
	if (m_pLyti->GetScaleType()!=PRINT_ZOOM_MODE_TILE_LARGE_PAGES) return;
	int nTotalCol = m_pLyti->GetPosterHorzPaperCount();
	int nTotalRow = m_pLyti->GetPosterVertPaperCount();
	if (nTotalCol ==1 && nTotalRow==1) return;

	if (m_bMagnifying)
	{
		m_bMagnifying = FALSE;
		m_pPrinter->GotoPage();
		return;
	}
	else
	{
		m_bMagnifying = TRUE;
	}
	int nCol=0,nRow=0;
	CountPoster_MousePointColRow(&nCol,&nRow,point);
	m_pLyti->SetPosterMagnifyCol(nCol);
	m_pLyti->SetPosterMagnifyRow(nRow);
	m_pPrinter->GotoPage();
	CStatic::OnLButtonDblClk(nFlags, point);
}

void CPDE_PrinterPreview::OnLButtonDown(UINT nFlags, CPoint point) 
{
	
	if (m_pLyti->GetScaleType()!=PRINT_ZOOM_MODE_TILE_LARGE_PAGES || IsMagnifying()) return;
	int nTotalCol = m_pLyti->GetPosterHorzPaperCount();
	int nTotalRow = m_pLyti->GetPosterVertPaperCount();
	if (nTotalCol ==1 && nTotalRow==1) return;

	BOOL bUpdate = TRUE;
	int nCol=0,nRow=0;
	int nPreCol = m_pLyti->GetPosterMagnifyCol();
	int nPreRow = m_pLyti->GetPosterMagnifyRow();
	CountPoster_MousePointColRow(&nCol,&nRow,point);
	
	m_pLyti->SetPosterMagnifyCol(nCol);
	m_pLyti->SetPosterMagnifyRow(nRow);
	if (nCol==nPreCol && nRow ==nPreRow)
	{
		bUpdate =FALSE;
	}
	if (bUpdate)
	{
		
		CRect rc_Clip1 = CountPoster_ReDrawAreaColRow(nPreCol,nPreRow);
		rc_Clip1.InflateRect(2,2);
		CRect rc_Clip2 = CountPoster_ReDrawAreaColRow(nCol,nRow);
		rc_Clip2.InflateRect(2,2);
		
		BOOL bResult = rc_Clip1.UnionRect(rc_Clip1,rc_Clip2);
		
		InvalidateRect(rc_Clip1);
	}
	if (m_pLyti->GetPosterHorzPaperCount_Last()==0&&m_pLyti->GetPosterVertPaperCount_Last()==0)
	{
		m_pLyti->SetPosterVertPaperCount_Last(m_pLyti->GetPosterVertPaperCount());
		m_pLyti->SetPosterHorzPaperCount_Last(m_pLyti->GetPosterHorzPaperCount());
	}
	CStatic::OnLButtonDown(nFlags, point);
}

void CPDE_PrinterPreview::CountPoster_MousePointColRow(int* nCol, int* nRow, CPoint point)
{
	CRect rc_client;
	GetClientRect(rc_client);
	rc_client.InflateRect(1,1);

	double dbOverlap = m_pLyti->GetOverlaps();
	dbOverlap = m_pPrinter->ChangeUnit(dbOverlap,iAmdEdt_PrintProvider::GetDocUnit(),UNIT_POINT,0)*m_pLyti->GetMapScale();
	int dbOverlapx = PointToPixel(dbOverlap,m_pLyti->GetScreenDpi_X());
	int dbOverlapy = PointToPixel(dbOverlap,m_pLyti->GetScreenDpi_Y());

	int nTotalCol = m_pLyti->GetPosterHorzPaperCount();
	int nTotalRow = m_pLyti->GetPosterVertPaperCount();
	if (point.x<dbOverlapx)
	{
		*nCol = 0;
	}
	else
	{
		*nCol = (double)(point.x-dbOverlapx)/(double)(rc_client.Width()-dbOverlapx)*nTotalCol;
	}
	if (point.y<dbOverlapy)
	{
		*nRow = 0;
	} 
	else
	{
		*nRow = (double)(point.y-dbOverlapy)/(double)(rc_client.Height()-dbOverlapy)*nTotalRow;
	}
	ASSERT(*nCol<nTotalCol && *nRow<nTotalRow);
}

CRect CPDE_PrinterPreview::CountPoster_ReDrawAreaColRow(int nCol, int nRow)
{
	int nTotalCol = m_pLyti->GetPosterHorzPaperCount();
	int nTotalRow = m_pLyti->GetPosterVertPaperCount();
	CRect rc_AreaWithOverlap;
	CRect rc_AreaWithoutOverlap;
	
	CRect rc_Client;
	GetClientRect(rc_Client);
	rc_Client.InflateRect(1,1);
	
	double dbOverlap = m_pLyti->GetOverlaps();
	dbOverlap = m_pPrinter->ChangeUnit(dbOverlap,iAmdEdt_PrintProvider::GetDocUnit(),UNIT_POINT,0)*m_pLyti->GetMapScale();
	int dbOverlapx = PointToPixel(dbOverlap,m_pLyti->GetScreenDpi_X());
	int dbOverlapy = PointToPixel(dbOverlap,m_pLyti->GetScreenDpi_Y());
	
	rc_AreaWithoutOverlap.left = rc_Client.left+(rc_Client.right-dbOverlapx)*(long)(nCol)/(long)nTotalCol;
	rc_AreaWithoutOverlap.right = (rc_Client.right-dbOverlapx)*(long)(nCol+1)/(long)nTotalCol;
	rc_AreaWithoutOverlap.top = rc_Client.top+(rc_Client.bottom-dbOverlapy)*(long)(nRow)/(long)nTotalRow;
	rc_AreaWithoutOverlap.bottom = (rc_Client.bottom-dbOverlapy)*(long)(nRow+1)/(long)nTotalRow;

	rc_AreaWithOverlap.left = rc_AreaWithoutOverlap.left;
	rc_AreaWithOverlap.top = rc_AreaWithoutOverlap.top;
	rc_AreaWithOverlap.right = rc_AreaWithoutOverlap.right+dbOverlapx;
	rc_AreaWithOverlap.bottom = rc_AreaWithoutOverlap.bottom+dbOverlapy;
	return rc_AreaWithOverlap;
}

void CPDE_PrinterPreview::AdjustPoster_MagnifyColRow()
{
	int nCol = m_pLyti->GetPosterMagnifyCol();
	int nRow = m_pLyti->GetPosterMagnifyRow();
	if(nCol ==-1 && nRow==-1) return;

	
	if (m_pLyti->GetPosterHorzPaperCount_Last()==0&&m_pLyti->GetPosterVertPaperCount_Last()==0)
	{
		m_pLyti->SetPosterVertPaperCount_Last(m_pLyti->GetPosterVertPaperCount());
		m_pLyti->SetPosterHorzPaperCount_Last(m_pLyti->GetPosterHorzPaperCount());
	}
	int nCurPapers = (nRow+1-1)*m_pLyti->GetPosterHorzPaperCount_Last()+(nCol+1);
	if (nCurPapers>(m_pLyti->GetPosterHorzPaperCount()*m_pLyti->GetPosterVertPaperCount()))
	{
		nCol = m_pLyti->GetPosterHorzPaperCount()-1;
		nRow = m_pLyti->GetPosterVertPaperCount()-1;
		m_pLyti->SetPosterMagnifyCol(nCol);
		m_pLyti->SetPosterMagnifyRow(nRow);
	}
	else
	{
		
		nCol = (nCurPapers-1)%m_pLyti->GetPosterHorzPaperCount();
		nRow = (nCurPapers-1)/m_pLyti->GetPosterHorzPaperCount();
		m_pLyti->SetPosterMagnifyCol(nCol);
		m_pLyti->SetPosterMagnifyRow(nRow);
	}
	m_pLyti->SetPosterVertPaperCount_Last(m_pLyti->GetPosterVertPaperCount());
	m_pLyti->SetPosterHorzPaperCount_Last(m_pLyti->GetPosterHorzPaperCount());
	ASSERT(nCol<m_pLyti->GetPosterHorzPaperCount() && nRow<m_pLyti->GetPosterVertPaperCount());	
}

void CPDE_PrinterPreview::InitPrintEventHander(HDC hdc)
{
	
}





























































