


#include "pch.h"
#include "pdfprint.h"
#include <winspool.h>
#include "baseprinter.h"
#include "process.h"
#include "prt_define.h"
#include "ptprocess.h"
#include "dlgprinter.h"
#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#define new DEBUG_NEW
#endif





CPDE_PrinterPageLayout::CPDE_PrinterPageLayout()
{
	
	m_nRotateMode = PRINT_ROTATE_MODE_NOMAL;        
	m_nRotatePos = PRINT_ROTATE_POS_TOP;           
	m_nDispMode = PRINT_DISP_MODE_SINGLE_PAGE;    
	m_nSubsetMode = PRINT_SUBSET_ALL;               
	m_nZoomMode = PRINT_ZOOM_MODE_FIT_PAPER;      
	m_nTempZoomMode = PRINT_ZOOM_MODE_FIT_PAPER;
	m_nScaleType = PRINT_ZOOM_MODE_FIT_PAPER;
	m_nPageScaleType = PRINT_ZOOM_MODE_FIT_PAPER;
	m_nPrintHandlingType = -1;
	m_nOrderMode = PRINT_ORDER_HORZ;               
	m_nPrintWhatMode = PRINT_WHAT_DOCUMENT_MAKEUPS; 
	m_nRangeMode = PRINT_RANGE_ALL;                
	m_nHorzFacingCount = PRINT_DEFAULT_HORZ_FACING;      
	m_nVertFacingCount = PRINT_DEFAULT_VERT_FACING;      
	IsInitPagesPerSheet = FALSE;                         
	m_nPoster_HorzPaperCount = 1;
	m_nPoster_VertPaperCount = 1;
	m_nPoster_HorzPaperCount_Last = 0;
	m_nPoster_VertPaperCount_Last = 0;
	m_bPoster_TileOnlyLargePages = FALSE;
	m_nPoster_MousePointCol = -1;
	m_nPoster_MousePointRow = -1;
	m_nPoster_MagnifyCol = -1;
	m_nPoster_MagnifyRow = -1;

	m_nPagesPerSheetMode = PRINT_FACING_CUSTOM;            
	m_nBookletBind = PRINT_BOOKLET_BINDING_LEFT;
	m_nBookletSubSet = PRINT_BOOKLET_SUBSET_BOTH;

	m_bPageReverse = FALSE;   
	m_bAutoCenter = TRUE;    
	m_bAutoRotate = TRUE;   
	m_bDrawPageBorder = FALSE;   
	m_bPrintGray = FALSE;
	m_bPaperBySize = FALSE;
	m_bPrintToFile = FALSE;	
	m_bOpenSummarizeCommentsModeWhenQuit = FALSE;   
	m_bInSummarizeCommentsMode = FALSE;
	m_bLabels = FALSE;
	m_bCutMarks = FALSE;
	m_bPrintAsImage = FALSE;

	m_nImageDPI = 300;
	m_nPaperSize = DMPAPER_A4;
	m_nPaperCount = 0;                
	m_nPageCount = 0;                
	m_nPageIndex = 0;                
	m_nPaperCount = 0;
	m_nPaperIndex = 0;
	m_nCopy = 1;

	
	m_nPrinterDpi_X = 0;
	m_nPrinterDpi_Y = 0;
	m_nScreenDpi_X = 0;
	m_nScreenDpi_Y = 0;
	m_nPaperHeight = 0;             
	m_nPaperWidth = 0;             
	m_nOrientation = DMORIENT_PORTRAIT;

	m_nPaperOffsetX = 0;
	m_nPaperOffsetY = 0;

	
	m_fMargin = (float)PRINT_PAGE_MARGIN;                 
	m_dbOverlap = (double)PRINT_POSTER_OVERLAP;			

	
	m_dbMapScale = 1.0;                                
	m_dbLayoutScale = 1.0;
	m_dbMaxScale = g_dbPrintScale[PRINT_SCALE_COUNT - 1];
	m_dbMinScale = g_dbPrintScale[0];                  

	m_nDuplex = 1;
	m_bEnablePrintAnnot = TRUE;
	m_bShowProgressDlg = TRUE;


	m_DlgFont = NULL;
	m_nChangeOrientationType = 0;
	m_nSliderPos = -1;
	m_nPortfolioPos = -1;
	m_fMarginH = 0.02;		 
	m_fMarginV = 0.02;		 
}


CPDE_PrinterPageLayout::~CPDE_PrinterPageLayout()
{
	for (int i = 0; i<m_PageList.GetSize(); i++)
	{
		CReader_PTPage * pPTPage = (CReader_PTPage*)m_PageList.GetAt(i);
		if (pPTPage)
		{
			delete pPTPage;
		}
	}
	m_PageList.RemoveAll();
	
}


CReader_PTPage *  CPDE_PrinterPageLayout::NewPTPage(int page_index)
{
	CReader_PTPage * pPTPage = new CReader_PTPage;
	pPTPage->m_nPaperIndex = 0;
	pPTPage->m_nPageIndex = page_index;
	pPTPage->m_bPVVisible = FALSE;
	pPTPage->m_bPTVisible = FALSE;
	pPTPage->m_nRotate = PRINT_ROTATE_POS_TOP;
	pPTPage->m_PageHeight = 0;
	pPTPage->m_PageWidth = 0;
	pPTPage->m_dbPTScale = 1.0;
	pPTPage->m_dbPVScale = 1.0;
	

	int nIndex = m_PageList.GetSize();
	m_PageList.InsertAt(nIndex, pPTPage);
	return pPTPage;
}


CReader_PTPage *  CPDE_PrinterPageLayout::InsertEmptyPage(int pos)
{
	CReader_PTPage * pPTPage = new CReader_PTPage;
	pPTPage->m_nPaperIndex = 0;
	pPTPage->m_nPageIndex = -1;
	pPTPage->m_bPVVisible = FALSE;
	pPTPage->m_bPTVisible = FALSE;
	pPTPage->m_nRotate = PRINT_ROTATE_POS_TOP;
	pPTPage->m_PageHeight = 0;
	pPTPage->m_PageWidth = 0;
	pPTPage->m_dbPTScale = 1.0;
	pPTPage->m_dbPVScale = 1.0;
	
	m_PageList.InsertAt(pos, pPTPage);
	return pPTPage;
}



void CPDE_PrinterPageLayout::ClearPageList(CTypedPtrArray<CPtrArray, CReader_PTPage*>& PageList)
{
	int nCount = PageList.GetSize();
	for (int i = 0; i<nCount; i++)
	{
		CReader_PTPage* pPTPage = (CReader_PTPage*)PageList.GetAt(i);
		if (pPTPage)
			delete pPTPage;
	}
	PageList.RemoveAll();
}






void CPDE_PrinterPageLayout::CopyUserSettingsFrom(const CPDE_PrinterPageLayout& src)
{
	

	
	
	
	IsInitCopy           = src.IsInitCopy;
	IsInitCollate        = src.IsInitCollate;
	IsInitPagesPerSheet  = src.IsInitPagesPerSheet;
	m_nCopy              = src.m_nCopy;
	m_bCollate           = src.m_bCollate;

	
	m_bMonochrome        = src.m_bMonochrome;
	m_bPrintGray         = src.m_bPrintGray;
	m_bDrawPageBorder    = src.m_bDrawPageBorder;
	m_bCutMarks          = src.m_bCutMarks;
	m_bLabels            = src.m_bLabels;

	
	m_bAutoCenter        = src.m_bAutoCenter;
	m_bAutoRotate        = src.m_bAutoRotate;
	m_nRotateMode        = src.m_nRotateMode;
	m_nRotatePos         = src.m_nRotatePos;
	m_nSubsetMode        = src.m_nSubsetMode;
	m_nZoomMode          = src.m_nZoomMode;
	m_nOrderMode         = src.m_nOrderMode;
	m_nOrientation       = src.m_nOrientation;
	m_nPaperSize         = src.m_nPaperSize;
	m_nPaperOffsetX      = src.m_nPaperOffsetX;
	m_nPaperOffsetY      = src.m_nPaperOffsetY;

	
	m_nPagesPerSheetMode = src.m_nPagesPerSheetMode;
	m_nHorzFacingCount   = src.m_nHorzFacingCount;
	m_nVertFacingCount   = src.m_nVertFacingCount;

	
	m_bPoster_TileOnlyLargePages  = src.m_bPoster_TileOnlyLargePages;
	m_nPoster_HorzPaperCount      = src.m_nPoster_HorzPaperCount;
	m_nPoster_VertPaperCount      = src.m_nPoster_VertPaperCount;
	m_nPoster_HorzPaperCount_Last = src.m_nPoster_HorzPaperCount_Last;
	m_nPoster_VertPaperCount_Last = src.m_nPoster_VertPaperCount_Last;

	
	
	m_nPrintWhatMode     = src.m_nPrintWhatMode;
	m_nRangeMode         = src.m_nRangeMode;
	m_nBookletSubSet     = src.m_nBookletSubSet;
	m_nBookletBind       = src.m_nBookletBind;
	m_nDuplex            = src.m_nDuplex;
	m_bPrintAsImage      = src.m_bPrintAsImage;
	m_nImageDPI          = src.m_nImageDPI;
	m_bPrintToFile       = src.m_bPrintToFile;

	
	
	
	
	
	
	
	
	
	
	
	
}



void CPDE_PrinterPageLayout::SetPaperCount(int nPageCount)
{
	int nPrePage = CalcPagesPerSheet(PRINT_PAGE_COUNT_ALL);
	if (nPageCount%nPrePage == 0)
		m_nPaperCount = nPageCount / nPrePage;
	else
		m_nPaperCount = nPageCount / nPrePage + 1;
}


int CPDE_PrinterPageLayout::CalcPagesPerSheet(int nFlag)
{
	int nShowCount = 0;
	if (this->m_nDispMode == PRINT_DISP_MODE_SINGLE_PAGE)
	{
		nShowCount = 1;
	}
	else if (m_nDispMode == PRINT_DISP_MODE_FACING)
	{

		if (nFlag == PRINT_PAGE_COUNT_VERT)
		{
			nShowCount = m_nVertFacingCount;
		}
		else if (nFlag == PRINT_PAGE_COUNT_HORZ)
		{
			nShowCount = m_nHorzFacingCount;
		}
		else if (nFlag == PRINT_PAGE_COUNT_ALL)
		{
			nShowCount = m_nVertFacingCount * m_nHorzFacingCount;
		}
	}
	return nShowCount;
}


int  CPDE_PrinterPageLayout::CalcPageRotatePos(int nRotatePos, int nRotateMode)
{
	int pos = nRotatePos;
	if (nRotateMode == ROTATE_MODE_NOMAL)
	{
		pos = PRINT_ROTATE_POS_TOP;
	}
	else if (nRotateMode == ROTATE_MODE_CLOCKWISE)
	{
		if (nRotatePos == PRINT_ROTATE_POS_TOP)
		{
			pos = PRINT_ROTATE_POS_RIGHT;
		}
		else if (nRotatePos == PRINT_ROTATE_POS_RIGHT)
		{
			pos = PRINT_ROTATE_POS_BOTTOM;

		}
		else if (nRotatePos == PRINT_ROTATE_POS_BOTTOM)
		{
			pos = PRINT_ROTATE_POS_LEFT;

		}
		else if (nRotatePos == PRINT_ROTATE_POS_LEFT)
		{
			pos = PRINT_ROTATE_POS_TOP;
		}
	}
	else if (nRotateMode == ROTATE_MODE_COUNTERCLOCKWISE)
	{

		if (nRotatePos == PRINT_ROTATE_POS_TOP)
		{
			pos = PRINT_ROTATE_POS_LEFT;
		}
		else if (nRotatePos == PRINT_ROTATE_POS_LEFT)
		{
			pos = PRINT_ROTATE_POS_BOTTOM;
		}
		else if (nRotatePos == PRINT_ROTATE_POS_BOTTOM)
		{
			pos = PRINT_ROTATE_POS_RIGHT;
		}
		else if (nRotatePos == PRINT_ROTATE_POS_RIGHT)
		{
			pos = PRINT_ROTATE_POS_TOP;
		}
	}
	return pos;
}


void   CPDE_PrinterPageLayout::CalcFacingCount(int nDispMode,
	int nPagesPerSheetMode,
	int & nHorzFacingCount,
	int & nVertFacingCount)
{

	if (nDispMode == PRINT_DISP_MODE_SINGLE_PAGE)
	{
		nHorzFacingCount = 1;
		nVertFacingCount = 1;
	}
	else{
		if (nPagesPerSheetMode == PRINT_FACING_2)
		{
			if (GetChangeOrientation() == 1)
			{
				nHorzFacingCount = 1;
				nVertFacingCount = 2;
			}
			else
			{
				nHorzFacingCount = 2;
				nVertFacingCount = 1;
			}

		}
		else if (nPagesPerSheetMode == PRINT_FACING_4)
		{

			nHorzFacingCount = 2;
			nVertFacingCount = 2;
		}
		else if (nPagesPerSheetMode == PRINT_FACING_6)
		{
			if (m_nOrientation == DMORIENT_PORTRAIT)
			{
				nHorzFacingCount = 2;
				nVertFacingCount = 3;
			}
			else
			{
				nHorzFacingCount = 3;
				nVertFacingCount = 2;
			}
		}
		else if (nPagesPerSheetMode == PRINT_FACING_9)
		{
			nHorzFacingCount = 3;
			nVertFacingCount = 3;
		}
		else if (nPagesPerSheetMode == PRINT_FACING_16)
		{
			nHorzFacingCount = 4;
			nVertFacingCount = 4;
		}
		else if (nPagesPerSheetMode == PRINT_FACING_CUSTOM)
		{
			nHorzFacingCount = m_nHorzFacingCount;
			nVertFacingCount = m_nVertFacingCount;
		}
	}
	return;
}

BOOL		  CPDE_PrinterPageLayout::IsPaperBySize()
{
	int nScaleType = GetScaleType();
	if (nScaleType == PRINT_ZOOM_MODE_NONE || nScaleType == PRINT_ZOOM_MODE_FIT_PAPER || nScaleType == PRINT_ZOOM_MODE_REDUCE_PAPER)
		return m_bPaperBySize;
	else
		return FALSE;
}

void CPDE_PrinterPageLayout::SetScaleType(int nScaleType)
{
	m_nScaleType = nScaleType;
	if (nScaleType == PRINT_ZOOM_MODE_MULTIPLE_PAGES )
	{
		SetZoomMode(PRINT_ZOOM_MODE_FIT_PAPER);
		SetDispMode(PRINT_DISP_MODE_FACING);
	}
	else
		SetZoomMode(nScaleType);
}

void CPDE_PrinterPageLayout::SetPageScaleType(int nPageScaleType)
{
	m_nPageScaleType = nPageScaleType;
}

void CPDE_PrinterPageLayout::SetPrintHandlingType(int nPrintHandlingType) 
{
	m_nPrintHandlingType = nPrintHandlingType;
}