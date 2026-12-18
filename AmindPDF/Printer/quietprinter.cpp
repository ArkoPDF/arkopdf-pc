


#include "pch.h"
#include "pdfprint.h"
#include "process.h"
#include "ptprocess.h"
#include "quietprinter.h"
#include "dlgprinter.h"
#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif





CPDE_QuietPrinter::CPDE_QuietPrinter()
{
 
}

CPDE_QuietPrinter::~CPDE_QuietPrinter()
{

}

int CPDE_QuietPrinter::GetPageHeight_ScrDpi(CReader_PTPage* pPTPage)							
{
	int nScreenDpi_Y=this->m_pLyti->GetScreenDpi_Y();
	return PointToPixel(pPTPage->m_PageHeight,nScreenDpi_Y);
}
int CPDE_QuietPrinter::GetPageWidth_ScrDpi (CReader_PTPage* pPTPage)							
{
	int nScreenDpi_X=this->m_pLyti->GetScreenDpi_X();
	return PointToPixel(pPTPage->m_PageWidth,nScreenDpi_X);
}


void CPDE_QuietPrinter::CountPosterPapersPerPageInRow(CReader_PTPage* pPTPage,CString csDefPrinter)
{
	CSize margin_size(0);

	
	margin_size.cx+=this->m_pLyti->GetPaperOffsetX_ScrDpi()*2;
	margin_size.cy+=this->m_pLyti->GetPaperOffsetY_ScrDpi()*2;

	CSize page_size (GetPageWidth_ScrDpi(pPTPage),GetPageHeight_ScrDpi(pPTPage));
	CSize page_size_scale((page_size.cx*m_pLyti->GetLayoutScale()),page_size.cy*m_pLyti->GetLayoutScale());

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
			PRINTERINFO * pPrinterInfo=this->m_pPTProcess->LookupPrinterInfo(csDefPrinter);
			if (pPrinterInfo&&pPrinterInfo->pDevMode)
				pPrinterInfo->pDevMode->dmOrientation =pPrinterInfo->pDevMode->dmOrientation==DMORIENT_PORTRAIT?DMORIENT_LANDSCAPE:DMORIENT_PORTRAIT;
			
			m_pPTDC=m_pPTProcess->GetPrinterDC(csDefPrinter);
			if(m_pPTDC){
				m_pLyti->SetPrinterDpi_Y(m_pPTDC->GetDeviceCaps(LOGPIXELSY));
				m_pLyti->SetPrinterDpi_X(m_pPTDC->GetDeviceCaps(LOGPIXELSX));
				m_pLyti->SetPaperWidth  (m_pPTDC->GetDeviceCaps(PHYSICALWIDTH));
				m_pLyti->SetPaperHeight (m_pPTDC->GetDeviceCaps(PHYSICALHEIGHT));
				m_pLyti->SetPaperOffsetX(m_pPTDC->GetDeviceCaps(PHYSICALOFFSETX));
				m_pLyti->SetPaperOffsetY(m_pPTDC->GetDeviceCaps(PHYSICALOFFSETY));
			}
			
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

BOOL CPDE_QuietPrinter::Print()
{
	HDC hdc = ::GetDC(NULL);
	CDC * screen_dc=CDC::FromHandle(hdc);
	if(m_pLyti&&screen_dc)
	{		
		m_pLyti->SetScreenDpi_Y(screen_dc->GetDeviceCaps(LOGPIXELSY));
		m_pLyti->SetScreenDpi_X(screen_dc->GetDeviceCaps(LOGPIXELSX));	
	}
	ReleaseDC(NULL,hdc);
		
	
	CStringArray csArPrinterName;
	if(m_pPTProcess->EnumPrinterInfo()){
		m_pPTProcess->GetAllPrinterName(csArPrinterName);		
	}	
	else{
		_gPTAfxFormatMessage(); 
	}

	
	CString csDefPrinter=m_pPTProcess->GetDefaultPrinter_PTP();
	if (csDefPrinter.IsEmpty() && m_pReader_PrintProvider) {
		csDefPrinter = (const wchar_t*)m_pReader_PrintProvider->GetDefaultPrinterName(); 
	}
    	
	if(csDefPrinter.IsEmpty()){
		csDefPrinter=m_pPTProcess->GetSysDefaultPrinter();
	}	
	
	m_pPTDC=m_pPTProcess->GetPrinterDC(csDefPrinter);

	if(m_pPTDC){
		m_pLyti->SetPrinterDpi_Y(m_pPTDC->GetDeviceCaps(LOGPIXELSY));
		m_pLyti->SetPrinterDpi_X(m_pPTDC->GetDeviceCaps(LOGPIXELSX));
		m_pLyti->SetPaperWidth  (m_pPTDC->GetDeviceCaps(PHYSICALWIDTH));
		m_pLyti->SetPaperHeight (m_pPTDC->GetDeviceCaps(PHYSICALHEIGHT));
		m_pLyti->SetPaperOffsetX(m_pPTDC->GetDeviceCaps(PHYSICALOFFSETX));
		m_pLyti->SetPaperOffsetY(m_pPTDC->GetDeviceCaps(PHYSICALOFFSETY));
		
	}
	else
	{
		return FALSE;
	}

	PRINTERINFO * pPrinterInfo=this->m_pPTProcess->LookupPrinterInfo(csDefPrinter);
	if (pPrinterInfo){
		this->m_pPTProcess->GetPCLOptimizationFlag(pPrinterInfo);
	}

	int nScaleType=m_pLyti->GetScaleType();
	 if (nScaleType==PRINT_ZOOM_MODE_BOOKLET)
	{
		if (!pPrinterInfo) return FALSE;
		m_pLyti->SetOrderMode(PRINT_ORDER_HORZ); 
		int nDispMode=PRINT_DISP_MODE_FACING;
		m_pLyti->SetDispMode(nDispMode);
		
		if (pPrinterInfo->pDevMode){
			pPrinterInfo->pDevMode->dmOrientation = DMORIENT_LANDSCAPE; 
			if (pPrinterInfo->pDevMode->dmPaperSize==256){
				if (pPrinterInfo->pDevMode->dmPaperWidth>pPrinterInfo->pDevMode->dmPaperLength){
					pPrinterInfo->pDevMode->dmOrientation = DMORIENT_PORTRAIT;
				}
			}
			
			int nBookletSubset = m_pLyti->GetBookletSubSet();
			if (nBookletSubset == PRINT_BOOKLET_SUBSET_BOTH){
				pPrinterInfo->pDevMode->dmDuplex = DMDUP_HORIZONTAL;
			}
			else{
				pPrinterInfo->pDevMode->dmDuplex = DMDUP_SIMPLEX;
			}
			m_pLyti->SetDuplex(pPrinterInfo->pDevMode->dmDuplex);
		}
		
		m_pPTDC=m_pPTProcess->GetPrinterDC(csDefPrinter);
		if(m_pPTDC){
			m_pLyti->SetPrinterDpi_Y(m_pPTDC->GetDeviceCaps(LOGPIXELSY));
			m_pLyti->SetPrinterDpi_X(m_pPTDC->GetDeviceCaps(LOGPIXELSX));
			m_pLyti->SetPaperWidth  (m_pPTDC->GetDeviceCaps(PHYSICALWIDTH));
			m_pLyti->SetPaperHeight (m_pPTDC->GetDeviceCaps(PHYSICALHEIGHT));
			m_pLyti->SetPaperOffsetX(m_pPTDC->GetDeviceCaps(PHYSICALOFFSETX));
			m_pLyti->SetPaperOffsetY(m_pPTDC->GetDeviceCaps(PHYSICALOFFSETY));
		}
		else{
			return FALSE;
		}
		m_pLyti->SetVertFacingCount(1);
		m_pLyti->SetHorzFacingCount(2);
		EnumPage_Booklet(DMORIENT_LANDSCAPE);
	}
	
   	if(!m_pLyti->IsInitCopy)
		InitCopies(csDefPrinter);

	
	
	if(!m_pLyti->IsInitCollate)
		InitCollate(csDefPrinter);
	
	
	if(!EnumPage_Visible()) 
		return FALSE;

	
	EnumPage_Info();

	
	EnumPage_AutoRotate();

	
	if (nScaleType==PRINT_ZOOM_MODE_TILE_LARGE_PAGES){
		int nCount=m_pLyti->m_PageList.GetSize();
		for(int i=0;i<nCount;i++)
		{
			CReader_PTPage * pPTPage=m_pLyti->m_PageList.GetAt(i);
			if(pPTPage->m_nPageIndex!=-1)
			{
				CountPosterPapersPerPageInRow(pPTPage,csDefPrinter);
			}
		}
	}
	
	
	EnumPage_PTScale();
	
	m_beQuietMode = TRUE;
	return PrintPDFFile(m_pPTDC->m_hDC,m_pLyti->GetCopy(),m_pLyti->GetCollate());
	
}

void CPDE_QuietPrinter::InitCopies(CString csPrinterName){

	PRINTERINFO * pPrinterInfo=m_pPTProcess->LookupPrinterInfo(csPrinterName);
	
	if(pPrinterInfo&&pPrinterInfo->pDevMode && pPrinterInfo->pDevMode->dmFields&DM_COPIES){
		
	  m_pLyti->SetCopy(pPrinterInfo->pDevMode->dmCopies);
	
	}
	else
	{ 
	   
	  
	  m_pLyti->SetCopy(1);
	}	
}

void CPDE_QuietPrinter::InitCollate(CString csPrinterName){

	PRINTERINFO * pPrinterInfo=this->m_pPTProcess->LookupPrinterInfo(csPrinterName);
	
	if(pPrinterInfo&&pPrinterInfo->pDevMode && pPrinterInfo->pDevMode->dmFields&DM_COLLATE){
		
		if(pPrinterInfo->pDevMode->dmCollate==DMCOLLATE_TRUE){
			m_pLyti->SetCollate(TRUE);
		}
		else if(pPrinterInfo->pDevMode->dmCollate==DMCOLLATE_FALSE){
			m_pLyti->SetCollate(FALSE);
		}				
		
	}
	else{
		
		m_pLyti->SetCollate(FALSE);
	}

}

