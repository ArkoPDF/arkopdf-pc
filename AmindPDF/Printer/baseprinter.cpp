


#include "pch.h"
#include "pdfprint.h"
#include <winspool.h>
#include "baseprinter.h"
#include "process.h"
#include "prt_define.h"
#include "ptprocess.h"
#include "dlgprinter.h"
#include "../Amd_Language.h"
#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif







UINT CPDE_PrinterBasePrinter::PrintPDFTreadProc(LPVOID pParam) {
	CPDE_PrinterBasePrinter* pPrint = (CPDE_PrinterBasePrinter*)pParam;
	if (!pPrint) return 0;
	BOOL bPrintSucc = pPrint->PrintPDFFile(pPrint->m_pPTDC->m_hDC, pPrint->m_pLyti->GetCopy(), pPrint->m_pLyti->GetCollate());

	if (!bPrintSucc)
	{
		_gPTAfxFormatMessage();
		return FALSE;
	}
	return 1;
}



CPDE_PrinterBasePrinter::CPDE_PrinterBasePrinter()
{
	m_beQuietMode = FALSE;
	ClearData();
	m_pProgressEvent = NULL;
	

}

CPDE_PrinterBasePrinter::~CPDE_PrinterBasePrinter()
{
   ClearData();
   m_pProgressEvent= NULL;
}



void CPDE_PrinterBasePrinter::ClearData()
{	
	m_bCancelPrint=FALSE;
    m_pPDFProcess =NULL;
	m_rcReaderView.left = m_rcReaderView.top = m_rcReaderView.right = m_rcReaderView.bottom = 0;
	m_nReaderIndex = -1;
	m_pPTProcess = NULL;
    m_pReader_PrintProvider =NULL;
	
	m_pPTDC =NULL;
	m_bReverse = FALSE;
	m_bBookletOrdered = FALSE;
	m_bUpdateTempScalingType = TRUE;
	m_pLyti = NULL;

	m_JobStauts = 0;
	m_bForcePSOutput = FALSE;
}




float  CPDE_PrinterBasePrinter:: GetPageHeight_point(int page_index)
{
	
	CReader_PTPage* pPTPage=(CReader_PTPage*)m_pLyti->m_PageList.GetAt(page_index);
	if(pPTPage) 
		return pPTPage->m_PageHeight;	
	return 0;
	
}
float  CPDE_PrinterBasePrinter::GetPageWidth_point(int page_index)
{
	
	CReader_PTPage* pPTPage=(CReader_PTPage*)m_pLyti->m_PageList.GetAt(page_index);
	if(pPTPage) 
		return pPTPage->m_PageWidth;	
	return 0;
}




int  CPDE_PrinterBasePrinter::GetPhyPage(int nIndex)
{
	CReader_PTPage* pPTPage=(CReader_PTPage*)m_pLyti->m_PageList.GetAt(nIndex);
	if(pPTPage)
		return pPTPage->m_nPageIndex;
	else
		return -1;
}


int CPDE_PrinterBasePrinter::GetLogicPage(int page_index)
{
	int nPageCount = m_pLyti->m_PageList.GetSize();
	for(int i=0; i<nPageCount; i++)
	{
		CReader_PTPage* pPTPage = NULL;
		pPTPage = m_pLyti->m_PageList.GetAt(i);
		if(pPTPage && pPTPage->m_nPageIndex == page_index)
			return i;
	}
	return -1;
}


void  CPDE_PrinterBasePrinter:: EnumPage_Info( )
{
	int nPageCount = m_pLyti->m_PageList.GetSize();
	if(m_pLyti->GetRangeMode()==PRINT_RANGE_CURRENT_VIEW)
	{
		CReader_PTPage * pPTPage=m_pLyti->m_PageList.GetAt(0);
		
		
		int nViewRotate = m_pReader_PrintProvider->GetViewRotate();
		int nRotate = (nViewRotate+m_pLyti->GetRotatePos())%4;
		if(nRotate==PRINT_ROTATE_POS_LEFT || nRotate==PRINT_ROTATE_POS_RIGHT)
		{
			pPTPage->m_PageHeight    = m_pPDFProcess->GetPageWidth(pPTPage->m_nPageIndex);
			pPTPage->m_PageWidth     = m_pPDFProcess->GetPageHeight(pPTPage->m_nPageIndex);
			pPTPage->m_nRotate = nRotate;
		}
		else
		{
			pPTPage->m_PageHeight    = m_pPDFProcess->GetPageHeight(pPTPage->m_nPageIndex);
			pPTPage->m_PageWidth     = m_pPDFProcess->GetPageWidth(pPTPage->m_nPageIndex);
			pPTPage->m_nRotate = nRotate;
		}		
		
		pPTPage->m_nPaperIndex       = this->GetPaperIndex(0);	
	}
	else
	{
		for(int i=0; i<nPageCount; i++)
		{	
			CReader_PTPage * pPTPage=NULL;
			pPTPage=m_pLyti->m_PageList.GetAt(i);	
			if(pPTPage && pPTPage->m_nPageIndex!=-1)
			{
				
				if( this->m_pLyti->GetRotatePos()==PRINT_ROTATE_POS_LEFT || 
					this->m_pLyti->GetRotatePos()==PRINT_ROTATE_POS_RIGHT )
				{	
					pPTPage->m_PageHeight    = m_pPDFProcess->GetPageWidth(pPTPage->m_nPageIndex);
					pPTPage->m_PageWidth     = m_pPDFProcess->GetPageHeight(pPTPage->m_nPageIndex);
					pPTPage->m_nRotate = m_pLyti->GetRotatePos();
				}
				else
				{
					pPTPage->m_PageHeight    = m_pPDFProcess->GetPageHeight(pPTPage->m_nPageIndex);
					pPTPage->m_PageWidth     = m_pPDFProcess->GetPageWidth(pPTPage->m_nPageIndex);
					pPTPage->m_nRotate = m_pLyti->GetRotatePos();
				}		
				
				pPTPage->m_nPaperIndex       = this->GetPaperIndex(i);						
			}
		}
	}
	return;
}



BOOL CPDE_PrinterBasePrinter::EnumPage_Visible()
{
	int nShowCount = this->m_pLyti->CalcPagesPerSheet(PRINT_PAGE_COUNT_ALL);						  
	int nSubsetMode= this->m_pLyti->GetSubsetMode();
	int nZoomMode = this->m_pLyti->GetZoomMode();
	int nRangeMode = m_pLyti->GetRangeMode();
	if((nRangeMode==PRINT_RANGE_ALL 
		|| nRangeMode==PRINT_RANGE_PAGES||nRangeMode==PRINT_RANGE_SELECTED_PDF)
		&&nZoomMode!=PRINT_ZOOM_MODE_BOOKLET) 
	{
		if(nSubsetMode == PRINT_SUBSET_OLD)
		{
			
			int nPageCount = m_pLyti->m_PageList.GetSize();
			for(int i=nPageCount-1; i>=0; i--)
			{
				CReader_PTPage* pPtPage = m_pLyti->m_PageList.GetAt(i);
				if(pPtPage && pPtPage->m_nPageIndex!=-1 && pPtPage->m_nPageIndex%2!=0)
				{
					m_pLyti->m_PageList.RemoveAt(i);
					delete pPtPage;
				}
			}
		}
		else if(nSubsetMode == PRINT_SUBSET_EVEN)
		{
			
			int nPageCount = m_pLyti->m_PageList.GetSize();
			for(int i=nPageCount-1; i>=0; i--)
			{
				CReader_PTPage* pPtPage = m_pLyti->m_PageList.GetAt(i);
				if(pPtPage &&  pPtPage->m_nPageIndex!=-1 && pPtPage->m_nPageIndex%2==0)
				{
					m_pLyti->m_PageList.RemoveAt(i);
					delete pPtPage;
				}
			}
		}
	}

	if(this->m_pLyti->IsPageReverse() && m_bReverse)
	{
		EnumPage_Reverse();
		m_bReverse = FALSE;
	}

	
	int nPageCount = m_pLyti->m_PageList.GetSize();
	for(int i=0; i<nPageCount; i++)
	{
		CReader_PTPage* pPtPage = m_pLyti->m_PageList.GetAt(i);
		if(pPtPage)
		{
			pPtPage->m_bPVVisible = FALSE;
		}	
	}

	for(int i=0; i<nPageCount; i++)
	{
		CReader_PTPage* pPtPage = m_pLyti->m_PageList.GetAt(i);
		if(pPtPage)
		{
			
			if(i>=this->m_pLyti->GetPageIndex() && i<=this->m_pLyti->GetPageIndex()+nShowCount-1)
			{
				pPtPage->m_bPVVisible = TRUE;
			}
			pPtPage->m_bPTVisible = TRUE;
		}
	}
	return TRUE; 
}


void CPDE_PrinterBasePrinter::EnumPage_Booklet_Process(int nPageCount, int nBookletSubset, int nBookletBlinding)
{
	int nSubsetMode= this->m_pLyti->GetSubsetMode();
	int nRangeMode = m_pLyti->GetRangeMode();
	if(nRangeMode==PRINT_RANGE_ALL 
		|| nRangeMode==PRINT_RANGE_PAGES) 
	{
		if(nSubsetMode == PRINT_SUBSET_OLD)
		{
			
			int nCount = m_pLyti->m_PageList.GetSize();
			for(int i=nCount-1; i>=0; i--)
			{
				CReader_PTPage* pPtPage = NULL;
				pPtPage =m_pLyti->m_PageList.GetAt(i);
				if(pPtPage && pPtPage->m_nPageIndex!=-1 && pPtPage->m_nPageIndex%2!=0)
				{
					m_pLyti->m_PageList.RemoveAt(i);
					delete pPtPage;
				}
			}
		}
		else if(nSubsetMode == PRINT_SUBSET_EVEN)
		{
			
			int nCount = m_pLyti->m_PageList.GetSize();
			for(int i=nCount-1; i>=0; i--)
			{
				CReader_PTPage* pPtPage = m_pLyti->m_PageList.GetAt(i);
				if(pPtPage &&  pPtPage->m_nPageIndex!=-1 && pPtPage->m_nPageIndex%2==0)
				{
					m_pLyti->m_PageList.RemoveAt(i);
					delete pPtPage;
				}
			}
		}
		nPageCount = m_pLyti->m_PageList.GetSize();
	}
	
	if (nPageCount == 1)
	{
		if (nBookletBlinding == PRINT_BOOKLET_BINDING_RIGHT)
		{
			m_pLyti->InsertEmptyPage(1);
		} 
		else if (nBookletBlinding == PRINT_BOOKLET_BINDING_LEFT)
		{
			m_pLyti->InsertEmptyPage(0);
		}

		nPageCount = 2;

		if(m_pLyti->m_PageList.GetSize()==0)
		{
			CString strWarn = L"Please enter a valid range.";
			iAmdEdt_PrintProvider::ShowMessageBox(strWarn,MB_OK);
		}
		return;
	}
	
	
	if (nPageCount%4)
	{
		int nResidue= 4 - nPageCount%4;
		
		for (int nEmptyPageInsert = nPageCount;nEmptyPageInsert<nPageCount+nResidue;nEmptyPageInsert++)
		{
			m_pLyti->InsertEmptyPage(nEmptyPageInsert); 
		}
		nPageCount+=nResidue;
	}
	if (nPageCount==0)
	{
		return;
	}
	
	CTypedPtrArray<CPtrArray,CReader_PTPage*>  m_TempPageList;
	m_TempPageList.Copy(m_pLyti->m_PageList);
	
	int nFirstSection = 0;
	int nSecondSection = nPageCount-1;
	int nTempSection = nFirstSection;
	BOOL bEndWhile = FALSE;
	int nTempIndex = 0;
	while(!bEndWhile)
	{
		if (nSecondSection > nFirstSection)
		{
			if (nBookletBlinding == PRINT_BOOKLET_BINDING_RIGHT)
			{
				m_pLyti->m_PageList.SetAt(nTempIndex, m_TempPageList.GetAt(nFirstSection));
				nTempIndex++;
				m_pLyti->m_PageList.SetAt(nTempIndex, m_TempPageList.GetAt(nSecondSection));
				nTempIndex++;
			} 
			else if (nBookletBlinding == PRINT_BOOKLET_BINDING_LEFT)
			{
				m_pLyti->m_PageList.SetAt(nTempIndex, m_TempPageList.GetAt(nSecondSection));
				nTempIndex++;
				m_pLyti->m_PageList.SetAt(nTempIndex, m_TempPageList.GetAt(nFirstSection));
				nTempIndex++;
			}
			
			nTempSection = nFirstSection;
			nFirstSection = nSecondSection -1;
			nSecondSection = nTempSection +1;
		}
		else
		{
			if (nBookletBlinding == PRINT_BOOKLET_BINDING_RIGHT)
			{
				m_pLyti->m_PageList.SetAt(nTempIndex, m_TempPageList.GetAt(nFirstSection));
				nTempIndex++;
				m_pLyti->m_PageList.SetAt(nTempIndex, m_TempPageList.GetAt(nSecondSection));
				nTempIndex++;
			} 
			else if (nBookletBlinding == PRINT_BOOKLET_BINDING_LEFT)
			{
				m_pLyti->m_PageList.SetAt(nTempIndex, m_TempPageList.GetAt(nSecondSection));
				nTempIndex++;
				m_pLyti->m_PageList.SetAt(nTempIndex, m_TempPageList.GetAt(nFirstSection));
				nTempIndex++;
			}
			nTempSection = nSecondSection;
			nSecondSection = nFirstSection -1;
			nFirstSection = nTempSection +1;
		}
		
		if (nFirstSection == nSecondSection +1)
		{
			bEndWhile = TRUE;
			
			if (nBookletBlinding == PRINT_BOOKLET_BINDING_RIGHT)
			{
				m_pLyti->m_PageList.SetAt(nTempIndex, m_TempPageList.GetAt(nFirstSection));
				nTempIndex++;
				m_pLyti->m_PageList.SetAt(nTempIndex, m_TempPageList.GetAt(nSecondSection));
				nTempIndex++;
			} 
			else if (nBookletBlinding == PRINT_BOOKLET_BINDING_LEFT)
			{
				m_pLyti->m_PageList.SetAt(nTempIndex, m_TempPageList.GetAt(nSecondSection));
				nTempIndex++;
				m_pLyti->m_PageList.SetAt(nTempIndex, m_TempPageList.GetAt(nFirstSection));
				nTempIndex++;
			}
			
		}
	}

	nPageCount = m_pLyti->m_PageList.GetSize();	
	ASSERT((nPageCount-nTempIndex)==(nSecondSection+1-nFirstSection));
	
	if(nBookletSubset != PRINT_BOOKLET_SUBSET_BOTH)
	{
		nPageCount = m_pLyti->m_PageList.GetSize();
		
		if (nPageCount > 1)
		{
			int i=0;
			int flag = 1;
			for(i=nPageCount-1; i>=0; i=i-2)
			{
				if(nBookletSubset == PRINT_BOOKLET_SUBSET_FRONT && flag%2!=0)
				{
					CReader_PTPage* pPtPage = m_pLyti->m_PageList.GetAt(i);
					if(pPtPage)
					{	
						delete pPtPage;
						m_pLyti->m_PageList.RemoveAt(i);
					}
					if(i==0) break;
					pPtPage = m_pLyti->m_PageList.GetAt(i-1);
					if(pPtPage)
					{
						delete pPtPage;
						m_pLyti->m_PageList.RemoveAt(i-1);
					}
				}	
				else if(nBookletSubset == PRINT_BOOKLET_SUBSET_BACK && flag%2==0)
				{
					CReader_PTPage* pPtPage = m_pLyti->m_PageList.GetAt(i);
					if(pPtPage)
					{	
						delete pPtPage;
						m_pLyti->m_PageList.RemoveAt(i);
					}
					if(i==0) break;
					pPtPage = m_pLyti->m_PageList.GetAt(i-1);
					if(pPtPage)
					{
						delete pPtPage;
						m_pLyti->m_PageList.RemoveAt(i-1);
					}
				}
				flag++;	
			}
		}
	}
}

void CPDE_PrinterBasePrinter::EnumPage_Booklet(DWORD dmOrientation)
{
	int nPageCount = m_pLyti->m_PageList.GetSize();
	int nBookletSubset = m_pLyti->GetBookletSubSet();
	int nBookletBinding = m_pLyti->GetBookletBinding();

	
	if (dmOrientation == DMORIENT_PORTRAIT)
	{
		EnumPage_Booklet_Process(nPageCount, nBookletSubset,nBookletBinding);
	}
	else if (dmOrientation == DMORIENT_LANDSCAPE)
	{
		
		EnumPage_Booklet_Process(nPageCount, nBookletSubset,nBookletBinding);
	}
	
}



void CPDE_PrinterBasePrinter::EnumPage_Reverse()
{
	
	int nZoomMode = m_pLyti->GetZoomMode();
	int nShowCount = this->m_pLyti->CalcPagesPerSheet(PRINT_PAGE_COUNT_ALL);
	int nPageCount = m_pLyti->m_PageList.GetSize();
	int nStep = nPageCount/nShowCount;
	int nResidue = nPageCount%nShowCount;	
	int nNullPage = 0;
	if(nResidue!=0)
	{
		nStep++;
		nNullPage = nShowCount - nResidue;
	}
	for(int i=0; i<nNullPage; i++)
	{
		CReader_PTPage* pPTPage = m_pLyti->NewPTPage(-1); 
	}
	
	int nPosStart = 0;
	int nPosEnd = 0;
	for(int i=0; i<nStep/2; i++)
	{
		nPosStart = i*nShowCount;
		nPosEnd = nShowCount * (nStep-i-1);
		for(int j=0; j<nShowCount; j++)
		{
			CReader_PTPage* temp;
			temp = m_pLyti->m_PageList[nPosStart];
			m_pLyti->m_PageList[nPosStart] = m_pLyti->m_PageList[nPosEnd];
			m_pLyti->m_PageList[nPosEnd] = temp;
			nPosStart++;
			nPosEnd++;
		}
	}
}


void  CPDE_PrinterBasePrinter:: EnumPage_AutoRotate()
{
	
	int nRotatePos_Page=this->m_pLyti->GetRotatePos();	
	if(this->m_pLyti->IsAutoRotate() && nRotatePos_Page==PRINT_ROTATE_POS_TOP && this->m_pLyti->GetZoomMode()!=PRINT_ZOOM_MODE_TILE_LARGE_PAGES)
	{
		int nPageCount=m_pLyti->m_PageList.GetSize();			
		BOOL bHeightGreatWidth = FALSE;
		if (m_pLyti->GetDispMode() == PRINT_DISP_MODE_FACING)
		{
			
			if(m_pLyti->GetPaperHeight()/m_pLyti->GetVertFacingCount() >m_pLyti->GetPaperWidth()/m_pLyti->GetHorzFacingCount())
				bHeightGreatWidth = TRUE;
		}
		else
		{
			if(m_pLyti->GetPaperHeight() > m_pLyti->GetPaperWidth())
				bHeightGreatWidth = TRUE;
		}
		for(int i=0;i<nPageCount;i++)
		{
			CReader_PTPage * pPTPage=m_pLyti->m_PageList.GetAt(i);	
			if(bHeightGreatWidth && pPTPage->m_nPageIndex!=-1)
			{
				if(this->m_pLyti->GetRangeMode()==PRINT_RANGE_CURRENT_VIEW) 
				{
					int nRotateInDoc = m_pPDFProcess->GetRotateInDoc(i);
					int nRotatePos = pPTPage->m_nRotate;
					nRotatePos = (nRotatePos+nRotateInDoc/90)%4;
					int nHeight=0, nWidth=0;
					if(nRotatePos==PRINT_ROTATE_POS_LEFT || nRotatePos==PRINT_ROTATE_POS_RIGHT)
					{
						nHeight = (int)m_rcReaderView.right - m_rcReaderView.left;
						nWidth = (int)m_rcReaderView.top - m_rcReaderView.bottom;
					}
					else
					{
						nHeight = (int)m_rcReaderView.top - m_rcReaderView.bottom;
						nWidth = (int)m_rcReaderView.right - m_rcReaderView.left;
					}
					if(nHeight < nWidth)
					{			
						nRotatePos = pPTPage->m_nRotate;
						pPTPage->m_nRotate = (PRINT_ROTATE_POS_LEFT + pPTPage->m_nRotate)%4;
						if(nRotatePos-pPTPage->m_nRotate==1 || nRotatePos-pPTPage->m_nRotate==-1
							 || nRotatePos-pPTPage->m_nRotate==3 || nRotatePos-pPTPage->m_nRotate==-3)
						{						
							int nTemp = (int)pPTPage->m_PageHeight;
							pPTPage->m_PageHeight = pPTPage->m_PageWidth;
							pPTPage->m_PageWidth = (float)nTemp;
						}
					}
				}
				else																			
				{
					if(m_pPDFProcess->GetPageHeight(pPTPage->m_nPageIndex) < m_pPDFProcess->GetPageWidth(pPTPage->m_nPageIndex))
					{	
						pPTPage->m_PageHeight    = m_pPDFProcess->GetPageWidth(pPTPage->m_nPageIndex);
						pPTPage->m_PageWidth     = m_pPDFProcess->GetPageHeight(pPTPage->m_nPageIndex);
						pPTPage->m_nRotate = PRINT_ROTATE_POS_LEFT;
					}
				}
			}
			else
			{
			
				if(this->m_pLyti->GetRangeMode()==PRINT_RANGE_CURRENT_VIEW)
				{
					int nRotateInDoc = m_pPDFProcess->GetRotateInDoc(i);
					int nRotatePos = pPTPage->m_nRotate;
					nRotatePos = (nRotatePos+nRotateInDoc/90)%4;
					int nHeight=0, nWidth=0;
					if(nRotatePos==PRINT_ROTATE_POS_LEFT || nRotatePos==PRINT_ROTATE_POS_RIGHT)
					{
						nHeight = (int)m_rcReaderView.right - m_rcReaderView.left;
						nWidth = (int)m_rcReaderView.top - m_rcReaderView.bottom;
					}
					else
					{
						nHeight = (int)m_rcReaderView.top - m_rcReaderView.bottom;
						nWidth = (int)m_rcReaderView.right - m_rcReaderView.left;
					}
					if(nHeight > nWidth)
					{			
						nRotatePos = pPTPage->m_nRotate;
						pPTPage->m_nRotate = (PRINT_ROTATE_POS_LEFT + pPTPage->m_nRotate)%4;
						if(nRotatePos-pPTPage->m_nRotate==1 || nRotatePos-pPTPage->m_nRotate==-1
							 || nRotatePos-pPTPage->m_nRotate==3 || nRotatePos-pPTPage->m_nRotate==-3)
						{	int nTemp = (int)pPTPage->m_PageHeight;
							pPTPage->m_PageHeight = pPTPage->m_PageWidth;
							pPTPage->m_PageWidth = (float)nTemp;
						}
					}
				}
				else
				{
					if(m_pPDFProcess->GetPageHeight(pPTPage->m_nPageIndex) > m_pPDFProcess->GetPageWidth(pPTPage->m_nPageIndex))
					{				
						pPTPage->m_PageHeight    = m_pPDFProcess->GetPageWidth(pPTPage->m_nPageIndex);
						pPTPage->m_PageWidth     = m_pPDFProcess->GetPageHeight(pPTPage->m_nPageIndex);
						pPTPage->m_nRotate = PRINT_ROTATE_POS_LEFT;
					}
				}			
			}
		}		
	}
}


void   CPDE_PrinterBasePrinter::UpdatePagePTScale(CDC *pDC,int nPageIndex)
{
	m_pLyti->SetPrinterDpi_Y(pDC->GetDeviceCaps(LOGPIXELSY));
	m_pLyti->SetPrinterDpi_X(pDC->GetDeviceCaps(LOGPIXELSX));
	
	m_pLyti->SetPaperWidth  (pDC->GetDeviceCaps(PHYSICALWIDTH));
	m_pLyti->SetPaperHeight (pDC->GetDeviceCaps(PHYSICALHEIGHT));
	m_pLyti->SetPaperOffsetX(pDC->GetDeviceCaps(PHYSICALOFFSETX));
	m_pLyti->SetPaperOffsetY(pDC->GetDeviceCaps(PHYSICALOFFSETY));

	int nZoomToMode=this->m_pLyti->GetZoomMode();
	CReader_PTPage * pPTPage=NULL;
	pPTPage=m_pLyti->m_PageList.GetAt(nPageIndex);	
	if(pPTPage && pPTPage->m_bPTVisible)
	{
		
		if(nZoomToMode==PRINT_ZOOM_MODE_FIT_PAPER || nZoomToMode==PRINT_ZOOM_MODE_REDUCE_PAPER)
		{	
			
			if(this->m_pLyti->GetRangeMode()==PRINT_RANGE_CURRENT_VIEW)
			{ 
				
				pPTPage->m_dbPTScale = GetFitReaderView_PTScale() ;			
			}
			else
			{
				
				pPTPage->m_dbPTScale = GetFitPage_PTScale(pPTPage) ;	
			}		
		}
		else if(nZoomToMode==PRINT_ZOOM_MODE_NONE)
		{
			
			pPTPage->m_dbPTScale=1.0;	
		}
	}
}


void   CPDE_PrinterBasePrinter::EnumPage_PTScale()
{
	
	int nZoomToMode=this->m_pLyti->GetZoomMode();
	int nCount=m_pLyti->m_PageList.GetSize();
	for(int i=0;i<nCount;i++)
	{
		CReader_PTPage * pPTPage=m_pLyti->m_PageList.GetAt(i);	
		if(pPTPage->m_bPTVisible && pPTPage->m_nPageIndex!=-1)
		{
			
			if(nZoomToMode==PRINT_ZOOM_MODE_FIT_PAPER || nZoomToMode==PRINT_ZOOM_MODE_REDUCE_PAPER)
			{	
				
				if(this->m_pLyti->GetRangeMode()==PRINT_RANGE_CURRENT_VIEW)
				{ 
					
					pPTPage->m_dbPTScale= this->GetFitReaderView_PTScale() ;			
				}
				else
				{
					
					pPTPage->m_dbPTScale=GetFitPage_PTScale(pPTPage) ;	
				}		
			}
			else if(nZoomToMode==PRINT_ZOOM_MODE_NONE)
			{
				
				pPTPage->m_dbPTScale=1.0;	
			}
			else if(nZoomToMode==PRINT_ZOOM_MODE_BOOKLET)
			{
				pPTPage->m_dbPTScale=GetFitPage_PTScale(pPTPage);
			}
			else if (nZoomToMode == PRINT_ZOOM_MODE_TILE_LARGE_PAGES)
			{
				pPTPage->m_dbPTScale=GetTileLayoutScale(pPTPage);
			}
			else
			{
				
				pPTPage->m_dbPTScale=this->m_pLyti->GetLayoutScale();															  
			}			
		}
	}
	return ;
}


CSize   CPDE_PrinterBasePrinter::GetPaper_PTPageBound (int paper_index)
{
	CSize dpi(this->m_pLyti->GetPrinterDpi_X(),this->m_pLyti->GetPrinterDpi_Y());
	float bound_cx=0,bound_cy=0;
	int nPageCount =  m_pLyti->m_PageList.GetSize();
	for(int i=0;i<nPageCount;i++)
	{
		CReader_PTPage * pPTPage=m_pLyti->m_PageList.GetAt(i);	
		if(pPTPage)
		{		
			if(pPTPage->m_nPaperIndex==paper_index)
			{ 
				float width= (float)(pPTPage->m_PageWidth * pPTPage->m_dbPTScale);
				float height= (float)(pPTPage->m_PageHeight * pPTPage->m_dbPTScale);

				if( width  > bound_cx)	bound_cx  =width;				
				if( height  > bound_cy)	bound_cy  =height;				
				if(this->m_pLyti->GetDispMode()==PRINT_DISP_MODE_SINGLE_PAGE) break;		
			}	
		}
	}
	int nbound_cx = (int)floor(bound_cx + 0.5);
	int nbound_cy = (int)floor(bound_cy + 0.5);
	CSize bound(0,0);
	bound.cx  =PointToPixel(nbound_cx, dpi.cx);
	bound.cy  =PointToPixel(nbound_cy, dpi.cy);
	return bound;
}



CSize   CPDE_PrinterBasePrinter::CountPaper_PTPageBound(int paper_index)
{ 
	int horz_count=this->m_pLyti->CalcPagesPerSheet(PRINT_PAGE_COUNT_HORZ);
	int vert_count=this->m_pLyti->CalcPagesPerSheet(PRINT_PAGE_COUNT_VERT);
	CSize bound_size=this->GetPaper_PTPageBound(paper_index);
	CSize count_bound(0,0);
	count_bound.cx    = horz_count * bound_size.cx;		
    count_bound.cy    = vert_count * bound_size.cy;
	return count_bound;	
}


 
CSize     CPDE_PrinterBasePrinter:: CountPaper_PageMargin(CSize margin)
{
	int horz_count=this->m_pLyti->CalcPagesPerSheet(PRINT_PAGE_COUNT_HORZ);
	int vert_count=this->m_pLyti->CalcPagesPerSheet(PRINT_PAGE_COUNT_VERT);
	
	CSize margin_size(0,0);
	margin_size.cx=  (horz_count-1) * margin.cx;	 
	margin_size.cy=  (vert_count-1) * margin.cy;
	
	return margin_size;
}


CSize     CPDE_PrinterBasePrinter:: CountPosterPaper_PageMargin(CSize margin)
{
	CSize margin_size(0,0);
	margin_size.cx=  margin.cx;	 
	margin_size.cy=  margin.cy;
	
	return margin_size;
}

 
CSize   CPDE_PrinterBasePrinter::CountPaper_PTPageMargin()
{
	CSize margin(m_pLyti->GetPrintMargin_X(), m_pLyti->GetPrintMargin_Y());
	return CountPaper_PageMargin(margin);
}     



int  CPDE_PrinterBasePrinter::GetPageHeight_ScrDpi(CReader_PTPage* pPTPage)
{
	int nScreenDpi_Y=this->m_pLyti->GetScreenDpi_Y();
	return PointToPixel(pPTPage->m_PageHeight,nScreenDpi_Y);
}

int  CPDE_PrinterBasePrinter::GetPageWidth_ScrDpi(CReader_PTPage* pPTPage)
{	
	int nScreenDpi_X=this->m_pLyti->GetScreenDpi_X();
	return PointToPixel(pPTPage->m_PageWidth,nScreenDpi_X);
}

int  CPDE_PrinterBasePrinter::GetPageHeight_PTDpi(CReader_PTPage* pPTPage)
{ 
	
	int nPrinterDpi_Y=this->m_pLyti->GetPrinterDpi_Y();
	return PointToPixel(pPTPage->m_PageHeight,nPrinterDpi_Y);
}

int  CPDE_PrinterBasePrinter::GetPageWidth_PTDpi (CReader_PTPage* pPTPage)
{ 
	
	int nPrinterDpi_X=this->m_pLyti->GetPrinterDpi_X();
	return PointToPixel(pPTPage->m_PageWidth,nPrinterDpi_X);	
}	




void  CPDE_PrinterBasePrinter::InitPdfDocument(CPDE_PrinterPageLayout* pLyti,
										   CPDE_PrinterProcesser *pProcess,										   
										   iAmdEdt_PrintProvider * pProvider)
{
	
	m_pLyti=pLyti;
	this->m_pReader_PrintProvider = pProvider;
	this->m_pPDFProcess             =pProcess;
	this->m_rcReaderView         =pProvider?pProvider->GetPageVisibleRect(pProvider->GetCurrentPageIndex()) :PDSDK_FloatRect(0,0,0,0);
	this->m_nReaderIndex         =pProvider?pProvider->GetCurrentPageIndex():0 ;	
	if(pProvider && pProvider->IsSnapShot())
	{
		pProvider->GetSnapShotInfo(m_rcReaderView,m_nReaderIndex);
	}
	IPDF_Document* pPDFDocument = this->m_pPDFProcess->GetPDFDocument();
	if(!pPDFDocument)
		return;
	
}


int  CPDE_PrinterBasePrinter::GetAutoRotatePos(int nRotatePos)
{
	if(nRotatePos==PRINT_ROTATE_POS_TOP || nRotatePos==PRINT_ROTATE_POS_BOTTOM) 
		return PRINT_ROTATE_POS_RIGHT;
	if(nRotatePos==PRINT_ROTATE_POS_LEFT|| nRotatePos==PRINT_ROTATE_POS_RIGHT)  
		return PRINT_ROTATE_POS_TOP;
	return nRotatePos;
 }




int CPDE_PrinterBasePrinter::CountPrintPaper()
{ 
	int nPrintCount = m_pLyti->m_PageList.GetSize();
	if (m_pLyti->GetZoomMode()==PRINT_ZOOM_MODE_TILE_LARGE_PAGES)
	{
		int nTotalCount = 0;
		for(int i=0;i<nPrintCount;i++)
		{
			CReader_PTPage * pPTPage=m_pLyti->m_PageList.GetAt(i);
			if(pPTPage->m_nPageIndex!=-1)
			{
				pPTPage->m_nPaperIndexStart = nTotalCount;
				
				nTotalCount+=pPTPage->m_nColPaperCount*pPTPage->m_nRowPaperCount;
			}
		}
		return nTotalCount;
	}
	if(m_pLyti->GetRangeMode()==PRINT_RANGE_CURRENT_VIEW || m_pLyti->GetRangeMode()==PRINT_RANGE_CURRENT_PAGE)
		return 1;
	int nShowCount =this->m_pLyti->CalcPagesPerSheet(PRINT_PAGE_COUNT_ALL);
	int nPaperCount=(nPrintCount-nPrintCount%nShowCount)/nShowCount;
	if(nPrintCount%nShowCount>0) 
		nPaperCount++;
	return nPaperCount;
}

CString CPDE_PrinterBasePrinter::GetFilenameFromFilepath(CString wsFilepath)
{
	if (wsFilepath.IsEmpty())
		return L"Select a file first!";

	TCHAR drive[MAX_PATH];
	TCHAR dir[MAX_PATH];
	TCHAR fname[MAX_PATH];
	TCHAR ext[MAX_PATH]; 
	_wsplitpath_s(wsFilepath.GetBuffer(wsFilepath.GetLength()), drive, dir, fname, ext);
	
	
	CString wsFileName(fname);
	wsFileName+=ext;
	return wsFileName;
}

float CPDE_PrinterBasePrinter::ChangeUnit(float fSrc, int nSrcType, int nDestType, int nlog)
{
	float fInch = 0.0f;
	switch(nSrcType)
	{
	case UNIT_POINT:
		fInch = fSrc / 72.0f;
		break;
	case UNIT_INCH:
		fInch = fSrc;
		break;
	case UNIT_CM:
		fInch = fSrc / 2.54f;
		break;
	case UNIT_PICA:
		fInch = fSrc / 6.0f;
		break;
	case UNIT_MM:
		fInch = fSrc / 25.4f;
		break;
	default:
		break;
	}
	
	switch(nDestType)
	{
	case UNIT_POINT:
		fInch *=  72.0f;
		break;
	case UNIT_INCH:
		
		break;
	case UNIT_CM:
		fInch *= 2.54f;
		break;
		
	case UNIT_PICA:
		fInch *= 6.0f;
		break;
	case UNIT_MM:
		fInch *= 25.4f;
		break;
	default:
		break;
	}
	
	return fInch;
}




































































int CPDE_PrinterBasePrinter::GetPaperIndex(int page_index)
{
	int nShowCount = this->m_pLyti->CalcPagesPerSheet(PRINT_PAGE_COUNT_ALL);
	int nPageCount = m_pLyti->m_PageList.GetSize();
	int nPaperCount = nPageCount/nShowCount;
	if(nPageCount%nShowCount!=0)
		nPaperCount++;
	int paper_index = page_index/nShowCount;
	if(paper_index < nPaperCount)
		return paper_index;
	else
		return nPaperCount;
}



double CPDE_PrinterBasePrinter::GetPageTemplateScale(DWORD dwFlag)
{
	double dbOldScale=1.0;
	CReader_PTPage * pPTPage =NULL;
	pPTPage =m_pLyti->m_PageList.GetAt(m_pLyti->GetPageIndex());
	if(pPTPage && pPTPage->m_nPageIndex!=-1)
	{	
		dbOldScale=pPTPage->m_dbPTScale;
	}
	double dbNewScale=1.0;
	if(dwFlag==PRINT_PAGE_ZOOMOUT)
	{
		for(int i=PRINT_SCALE_COUNT-1;i>=0;i--)
		{
			if(g_dbPrintScale[i]<dbOldScale)
			{
				dbNewScale=g_dbPrintScale[i];	
				break;
			}
		}
	}
	else if(dwFlag==PRINT_PAGE_ZOOMIN){
		for(int i=0;i<PRINT_SCALE_COUNT;i++)
		{
			if(g_dbPrintScale[i] > dbOldScale)
			{
				dbNewScale=g_dbPrintScale[i];
				break;
			}
		}	
	}
	return dbNewScale;
}




double   CPDE_PrinterBasePrinter::GetFitPage_PTScale  (CReader_PTPage* pPTPage)  
{	
	CRect rcPaper;
    rcPaper.SetRectEmpty();	
	rcPaper.right =this->m_pLyti->GetPaperWidth_PTDpi();
	rcPaper.bottom=this->m_pLyti->GetPaperHeight_PTDpi();
	
	CSize margin_size=this->CountPaper_PTPageMargin();		
	
	margin_size.cx+=this->m_pLyti->GetPrintMargin_H()*2;
	margin_size.cy+=this->m_pLyti->GetPrintMargin_V()*2;

	
	margin_size.cx+=this->m_pLyti->GetPaperOffsetX_PTDpi()*2;
	margin_size.cy+=this->m_pLyti->GetPaperOffsetY_PTDpi()*2;
		
	CSize page_size (this->GetPageWidth_PTDpi(pPTPage),this->GetPageHeight_PTDpi(pPTPage));
	return this->GetFitPageScale(rcPaper,page_size,margin_size);
}


double   CPDE_PrinterBasePrinter::GetFitPageScale  (CRect rcDevice,CSize page_size,CSize margin_size )
{	
	
	int horz_count=this->m_pLyti->CalcPagesPerSheet(PRINT_PAGE_COUNT_HORZ);
	int vert_count=this->m_pLyti->CalcPagesPerSheet(PRINT_PAGE_COUNT_VERT);	
	
	
	int disp_width= rcDevice.Width()- margin_size.cx;	 
	int disp_height=rcDevice.Height()-margin_size.cy;	
	
	double dbScale1=(double)disp_width /horz_count /(double)page_size.cx;
	double dbScale2=(double)disp_height/vert_count /(double)page_size.cy;
	if(dbScale1<0 || dbScale2<0 )
	{
		dbScale1 = 0.0;   
		dbScale2 = 0.0;
	}
	
	double dbScale3=(dbScale1<dbScale2) ?dbScale1:dbScale2;
	if(m_pLyti->GetZoomMode()==PRINT_ZOOM_MODE_REDUCE_PAPER && dbScale3>1.0)
	{
		dbScale3 = 1.0;
	}
	return dbScale3;
}



double CPDE_PrinterBasePrinter::GetFitReaderViewScale(CRect rcDevice, PDSDK_FloatRect rcReaderView,BOOL beRotate)
{	
	
	double width = rcReaderView.right - rcReaderView.left;
	double height = rcReaderView.top - rcReaderView.bottom;
	double dbScale1=(double)rcDevice.Width()/(double)width;
	
	double dbScale2=(double)rcDevice.Height()/(double)height;
	if (beRotate)
	{
		dbScale1=(double)rcDevice.Height()/(double)width;
		
		dbScale2=(double)rcDevice.Width()/(double)height;
	}
	if(dbScale2<0)		
		dbScale2 = -dbScale2;
	
	double dbScale3=(dbScale1<dbScale2) ?dbScale1:dbScale2;
	if(dbScale3>1.0 && m_pLyti->GetZoomMode()==PRINT_ZOOM_MODE_REDUCE_PAPER)
	{
		dbScale3 = 1.0;
	}
	return dbScale3;
}


double   CPDE_PrinterBasePrinter::           GetFitReaderView_PTScale ()
{
	CRect rcPaper;
    rcPaper.SetRectEmpty();	
	rcPaper.right =this->m_pLyti->GetPaperWidth_PTDpi();
	rcPaper.bottom=this->m_pLyti->GetPaperHeight_PTDpi();
	PDSDK_FloatRect recReaderView=this->GetPTReaderViewRect();
	
	return this->GetFitReaderViewScale(rcPaper,recReaderView);
}

double   CPDE_PrinterBasePrinter::GetTileLayoutScale(CReader_PTPage* pPTPage)
{
	if (pPTPage->m_bEnableTileScale)
	{
		return m_pLyti->GetLayoutScale();
	}
	else
	{
		return 1.00;
	}
}

double   CPDE_PrinterBasePrinter::GetPrintScale(int page_index)
{
	if(m_pLyti->m_PageList.GetSize()==0)
		return 0;
	CReader_PTPage* pPTPage = m_pLyti->m_PageList.GetAt(page_index);
	if (pPTPage->m_nPageIndex == -1) {
		pPTPage = (page_index + 1 >= m_pLyti->m_PageList.GetSize()) ? NULL : m_pLyti->m_PageList.GetAt(page_index + 1);
	}
	if (pPTPage){
		return pPTPage->m_dbPTScale;
	}

	return 0;
}


int   CPDE_PrinterBasePrinter::GetPageOffset(int start_index,int end_index ){
	
	int nOffset= (int)fabs((float)(end_index-start_index));
	return nOffset;	

}


int CPDE_PrinterBasePrinter::GetPageRow(int page_index)
{
	int nRow        =0;
	int nOffset     =this->GetPageOffset(0,page_index);
	int nOrderMode  =this->m_pLyti->GetOrderMode();    
	int nHorzCount  =this->m_pLyti->CalcPagesPerSheet(PRINT_PAGE_COUNT_HORZ);
	int nVertCount  =this->m_pLyti->CalcPagesPerSheet(PRINT_PAGE_COUNT_VERT);	
	int nShowCount  =this->m_pLyti->CalcPagesPerSheet(PRINT_PAGE_COUNT_ALL);
	nOffset=nOffset%nShowCount;	
	
	if(nOrderMode==PRINT_ORDER_HORZ || nOrderMode==PRINT_ORDER_HORZ_REVERSED)
	{	
		nRow=nOffset/nHorzCount;	
	}
	else if(nOrderMode==PRINT_ORDER_VERT ||nOrderMode==PRINT_ORDER_VERT_REVERSED)
	{	
		nRow=nOffset%nVertCount;	
	}
    return nRow;	
}


int CPDE_PrinterBasePrinter::GetPageCol(int page_index)
{
	int nCol        =0;
	int nOffset     =this->GetPageOffset(0,page_index);
	int nOrderMode  =this->m_pLyti->GetOrderMode();
	int nHorzCount  =this->m_pLyti->CalcPagesPerSheet(PRINT_PAGE_COUNT_HORZ);
	int nVertCount  =this->m_pLyti->CalcPagesPerSheet(PRINT_PAGE_COUNT_VERT);	
	int nShowCount  =this->m_pLyti->CalcPagesPerSheet(PRINT_PAGE_COUNT_ALL);
	nOffset=nOffset%nShowCount;	
	
	if(nOrderMode==PRINT_ORDER_HORZ )
	{			
		nCol=nOffset%nHorzCount;	
	}
	else if(nOrderMode==PRINT_ORDER_HORZ_REVERSED)
	{	
		nCol=nHorzCount-1-nOffset%nHorzCount;	
	}
	else if(nOrderMode==PRINT_ORDER_VERT )
	{		
		nCol=nOffset/nVertCount;		
	}
	else if(nOrderMode==PRINT_ORDER_VERT_REVERSED)
	{		
		nCol=nHorzCount-1 - nOffset/nVertCount;				
	}	
    return nCol;    
}

int  CPDE_PrinterBasePrinter::GetFirstPrintPage()
{
	int nFristPage = m_pLyti->m_PageList.GetAt(0)->m_nPageIndex;
	return nFristPage;
}


PDSDK_FloatRect  CPDE_PrinterBasePrinter:: GetPTReaderViewRect()
{
	CReader_PTPage* Page = m_pLyti->m_PageList.GetAt(0); 
	int nScreenDpi_Y=this->m_pLyti->GetPrinterDpi_Y();
	int nScreenDpi_X=this->m_pLyti->GetPrinterDpi_X();

	int	page_width =PointToPixel(Page->m_PageWidth,nScreenDpi_X);
	int	page_height=PointToPixel(Page->m_PageHeight,nScreenDpi_Y);

	PDSDK_FloatRect rect=m_rcReaderView;
	IPDF_Matrix* pMt = PDSDK_NewMatrix();
	IPDF_Page* pPage=GetPDFPage(m_nReaderIndex);
	pPage->GetDisplayMatrix(pMt,0,0,page_width,page_height,Page->m_nRotate);
	pMt->TransformRect(&rect);
	pMt->Release();
	PDSDK_FloatRect rc;
	rc.left = rect.left; rc.bottom = rect.bottom; rc.right = rect.right; rc.top = rect.top;
	return rc;
	
}

PDSDK_FloatRect CPDE_PrinterBasePrinter:: GetPVReaderViewRect(BOOL beReverse)
{
	CReader_PTPage* Page = m_pLyti->m_PageList.GetAt(0);
	int nScreenDpi_Y=this->m_pLyti->GetScreenDpi_Y();
	int nScreenDpi_X=this->m_pLyti->GetScreenDpi_X();

	int	page_width =PointToPixel(Page->m_PageWidth,nScreenDpi_X);
	int	page_height=PointToPixel(Page->m_PageHeight,nScreenDpi_Y);

	PDSDK_FloatRect rect=m_rcReaderView;
	IPDF_Matrix* pMt = PDSDK_NewMatrix();
	IPDF_Page* pPage=GetPDFPage(m_nReaderIndex);
	if (beReverse)
		pPage->GetDisplayMatrix(pMt,0,0,page_width,page_height,Page->m_nRotate);
	else
		pPage->GetDisplayMatrix(pMt,0,0,page_height,page_width,0);
	pMt->TransformRect(&rect);
	pMt->Release();
	PDSDK_FloatRect rc;
	rc.left = rect.left; rc.bottom = rect.bottom; rc.right = rect.right; rc.top = rect.top;
	return rc;
}

CPoint   CPDE_PrinterBasePrinter::GetPTPaper_TopLeft(int paper_index)
{
	CPoint ptTopLeft(0,0);
	if(this->m_pLyti->IsAutoCenter())
	{  
		
		CSize count_bound;				
		if(this->m_pLyti->GetRangeMode()==PRINT_RANGE_CURRENT_VIEW)
		{
			CReader_PTPage* pPTPage =NULL;
			pPTPage =m_pLyti->m_PageList.GetAt(0);
			if(pPTPage && pPTPage->m_nPageIndex!=-1)
			{	
				PDSDK_FloatRect recReaderView=this->GetPTReaderViewRect();
				float cx = recReaderView.Width();
				float cy = recReaderView.Height();
				count_bound.cx= (long)(cx* pPTPage->m_dbPTScale);
				count_bound.cy= (long)(cy* pPTPage->m_dbPTScale);
			}
		}
		else
		{	
			
			count_bound  = this->CountPaper_PTPageBound(paper_index);				
		}
		CSize count_margin = this->CountPaper_PTPageMargin();	
		
		count_margin.cx+=this->m_pLyti->GetPrintMargin_H()*2;
		count_margin.cy+=this->m_pLyti->GetPrintMargin_V()*2;

		int paper_width     = this->m_pLyti->GetPaperWidth_PTDpi();
		int paper_height    = this->m_pLyti->GetPaperHeight_PTDpi();			
		

		int XOffsets=0;
		int YOffsets=0;
		
		{
			 XOffsets=this->m_pLyti->GetPaperOffsetX_PTDpi()*2;
			 YOffsets=this->m_pLyti->GetPaperOffsetY_PTDpi()*2;
		}
		ptTopLeft.x= (paper_width -XOffsets- count_margin.cx-count_bound.cx  )/2;		
		ptTopLeft.y= (paper_height-YOffsets- count_margin.cy-count_bound.cy  )/2;	
	}		
	return ptTopLeft;
}

CPoint   CPDE_PrinterBasePrinter::GetPosterPTPaper_TopLeft(int page_index,int paper_index)
{
	CPoint ptTopLeft(0,0);
	if(this->m_pLyti->IsAutoCenter())
	{  
		
		CSize count_bound;				
		if(this->m_pLyti->GetRangeMode()==PRINT_RANGE_CURRENT_VIEW)
		{
			CReader_PTPage* pPTPage =NULL;
			pPTPage =m_pLyti->m_PageList.GetAt(0);
			if(pPTPage && pPTPage->m_nPageIndex!=-1)
			{	
				PDSDK_FloatRect recReaderView=this->GetPTReaderViewRect();
				float cx = recReaderView.Width();
				float cy = recReaderView.Height();
				count_bound.cx= (long)(cx* pPTPage->m_dbPTScale);
				count_bound.cy= (long)(cy* pPTPage->m_dbPTScale);
			}
		}
		else
		{	
			
			CSize dpi(this->m_pLyti->GetPrinterDpi_X(),this->m_pLyti->GetPrinterDpi_Y());
			CReader_PTPage* pPTPage = m_pLyti->m_PageList.GetAt(page_index);
			float bound_cx=0,bound_cy=0;
			float width= (float)(pPTPage->m_PageWidth * pPTPage->m_dbPTScale);
			float height= (float)(pPTPage->m_PageHeight * pPTPage->m_dbPTScale);
			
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
		CSize count_margin = this->CountPaper_PTPageMargin();	
		
		count_margin.cx+=this->m_pLyti->GetPrintMargin_H()*2;
		count_margin.cy+=this->m_pLyti->GetPrintMargin_V()*2;

		int paper_width     = this->m_pLyti->GetPaperWidth_PTDpi()*pPTPage->m_nColPaperCount;
		int paper_height    = this->m_pLyti->GetPaperHeight_PTDpi()*pPTPage->m_nRowPaperCount;			
		
		
		int XOffsets=0;
		int YOffsets=0;
		
		{
			XOffsets=this->m_pLyti->GetPaperOffsetX_PTDpi()*2*pPTPage->m_nColPaperCount;
			YOffsets=this->m_pLyti->GetPaperOffsetY_PTDpi()*2*pPTPage->m_nRowPaperCount;
		}
		
		double dbOverlap = m_pLyti->GetOverlaps();
		dbOverlap = ChangeUnit(dbOverlap,iAmdEdt_PrintProvider::GetDocUnit(),UNIT_POINT,0);
		int dbOverlapx = PointToPixel(dbOverlap,m_pLyti->GetPrinterDpi_X())*(pPTPage->m_nColPaperCount-1);
		int dbOverlapy = PointToPixel(dbOverlap,m_pLyti->GetPrinterDpi_Y())*(pPTPage->m_nRowPaperCount-1);
		count_bound.cx +=dbOverlapx;
		count_bound.cy +=dbOverlapy;

		if (m_pLyti->IsLabels() || m_pLyti->IsCutMarks())
		{
			ptTopLeft.x=(paper_width -XOffsets- count_margin.cx-count_bound.cx-m_pLyti->GetPrinterDpi_X()*PRINT_POSTER_LABEL_SPACE*pPTPage->m_nColPaperCount)/2;
			ptTopLeft.y=(paper_height-YOffsets- count_margin.cy-count_bound.cy-m_pLyti->GetPrinterDpi_Y()*PRINT_POSTER_LABEL_SPACE*pPTPage->m_nRowPaperCount)/2;
		}
		else
		{
			ptTopLeft.x= (paper_width -XOffsets- count_margin.cx-count_bound.cx)/2;		
			ptTopLeft.y= (paper_height-YOffsets- count_margin.cy-count_bound.cy)/2;	
		}	
	}
	else
	{
		if (m_pLyti->IsLabels() || m_pLyti->IsCutMarks())
		{
			ptTopLeft.x=m_pLyti->GetPrinterDpi_X()*PRINT_POSTER_LABEL_SPACE;
			ptTopLeft.y=m_pLyti->GetPrinterDpi_Y()*PRINT_POSTER_LABEL_SPACE;
		}
	}
	return ptTopLeft;
}



CRect  CPDE_PrinterBasePrinter::GetPage_PTRect(int page_index,int paper_index)
{
	
	CRect rect;
	CReader_PTPage* pPTPage =NULL;
	pPTPage =m_pLyti->m_PageList.GetAt(page_index); 
	if(pPTPage && pPTPage->m_nPageIndex!=-1)
	{
		CPoint topleft;
		if (m_pLyti->GetZoomMode()==PRINT_ZOOM_MODE_TILE_LARGE_PAGES)
		{
			rect.bottom = this->m_pLyti->GetPaperHeight_PTDpi();
			rect.right = this->m_pLyti->GetPaperWidth_PTDpi();
			topleft= this->GetPosterPTPaper_TopLeft(page_index,pPTPage->m_nPaperIndex);
			CPoint temptopleft(topleft);
			int nPaperCol = (paper_index-pPTPage->m_nPaperIndexStart)%pPTPage->m_nColPaperCount;
			int nPaperRow = (paper_index-pPTPage->m_nPaperIndexStart)/pPTPage->m_nColPaperCount;
			

			if (nPaperCol !=0)
			{
				if (m_pLyti->IsLabels() || m_pLyti->IsCutMarks())
				{
					topleft.x =m_pLyti->GetPrinterDpi_X()*PRINT_POSTER_LABEL_SPACE+m_pLyti->GetPaperOffsetX_PTDpi();
					topleft.x = m_pLyti->GetPrinterDpi_X()*PRINT_POSTER_LABEL_SPACE;
				}
				else
				{
					topleft.x = m_pLyti->GetPaperOffsetX_PTDpi();
					topleft.x = 0;
				}
				
			}
			if (nPaperRow !=0)
			{
				if (m_pLyti->IsLabels() || m_pLyti->IsCutMarks())
				{
					topleft.y =m_pLyti->GetPrinterDpi_Y()*PRINT_POSTER_LABEL_SPACE+m_pLyti->GetPaperOffsetY_PTDpi();
					topleft.y = m_pLyti->GetPrinterDpi_Y()*PRINT_POSTER_LABEL_SPACE;
				}
				else
				{
					topleft.y = m_pLyti->GetPaperOffsetY_PTDpi();
					topleft.y = 0;
				}
				
			}
			if (m_pLyti->GetRangeMode()==PRINT_RANGE_CURRENT_VIEW)
			{
				rect.left      = (topleft.x  >0 )? topleft.x :0;
				rect.top       = (topleft.y  >0 )? topleft.y:0;		
				PDSDK_FloatRect rcReaderView = GetPTReaderViewRect();
				if (nPaperCol == pPTPage->m_nColPaperCount-1)
				{
					rect.right -= temptopleft.x;
				}
				else
				{
					rect.right = (long)(rect.left+ rcReaderView.Width()  * pPTPage->m_dbPTScale);
				}
				
				if (nPaperRow == pPTPage->m_nRowPaperCount-1)
				{
					rect.bottom -= temptopleft.y;
				}
				else
				{
					rect.bottom = (long)(rect.top + rcReaderView.Height() * pPTPage->m_dbPTScale);
				}
				if (!m_pLyti->IsAutoCenter()){
					CPoint ptTopLeft(0,0);	
					CSize count_bound;				
					float cx = rcReaderView.Width();
					float cy = rcReaderView.Height();
					count_bound.cx= (long)(cx* pPTPage->m_dbPTScale);
					count_bound.cy= (long)(cy* pPTPage->m_dbPTScale);

					CSize count_margin = this->CountPaper_PTPageMargin();	
					
					count_margin.cx+=this->m_pLyti->GetPrintMargin_H()*2;
					count_margin.cy+=this->m_pLyti->GetPrintMargin_V()*2;

					int paper_width     = this->m_pLyti->GetPaperWidth_PTDpi()*pPTPage->m_nColPaperCount;
					int paper_height    = this->m_pLyti->GetPaperHeight_PTDpi()*pPTPage->m_nRowPaperCount;			
					

					int XOffsets=0;
					int YOffsets=0;
					XOffsets=this->m_pLyti->GetPaperOffsetX_PTDpi()*2*pPTPage->m_nColPaperCount;
					YOffsets=this->m_pLyti->GetPaperOffsetY_PTDpi()*2*pPTPage->m_nRowPaperCount;

					double dbOverlap = m_pLyti->GetOverlaps();
					dbOverlap = ChangeUnit(dbOverlap,iAmdEdt_PrintProvider::GetDocUnit(),UNIT_POINT,0);
					int dbOverlapx = PointToPixel(dbOverlap,m_pLyti->GetPrinterDpi_X())*(pPTPage->m_nColPaperCount-1);
					int dbOverlapy = PointToPixel(dbOverlap,m_pLyti->GetPrinterDpi_Y())*(pPTPage->m_nRowPaperCount-1);
					count_bound.cx +=dbOverlapx;
					count_bound.cy +=dbOverlapy;

					if (m_pLyti->IsLabels() || m_pLyti->IsCutMarks())
					{
						ptTopLeft.x=(paper_width -XOffsets- count_margin.cx-count_bound.cx-m_pLyti->GetPrinterDpi_X()*PRINT_POSTER_LABEL_SPACE*pPTPage->m_nColPaperCount);
						ptTopLeft.y=(paper_height-YOffsets- count_margin.cy-count_bound.cy-m_pLyti->GetPrinterDpi_Y()*PRINT_POSTER_LABEL_SPACE*pPTPage->m_nRowPaperCount);
					}
					else
					{
						ptTopLeft.x= (paper_width -XOffsets- count_margin.cx-count_bound.cx);		
						ptTopLeft.y= (paper_height-YOffsets- count_margin.cy-count_bound.cy);	
					}
					rect.right -= ptTopLeft.x;
					rect.bottom -= ptTopLeft.y;
				}
			}
			else
			{
				rect.left=topleft.x;
				rect.top =topleft.y;
				rect.right-=m_pLyti->GetPaperOffsetX_PTDpi()*2;
				rect.bottom-=m_pLyti->GetPaperOffsetY_PTDpi()*2;
			}
		
			
			if (m_pLyti->IsLabels() || m_pLyti->IsCutMarks())
			{
				rect.right-=m_pLyti->GetPrinterDpi_X()*PRINT_POSTER_LABEL_SPACE;
				rect.bottom-=m_pLyti->GetPrinterDpi_Y()*PRINT_POSTER_LABEL_SPACE;
				
			}
			return rect;
		}
		else
		{
			topleft= this->GetPTPaper_TopLeft(pPTPage->m_nPaperIndex);
		}

		CSize page_size(GetPageWidth_PTDpi(pPTPage),GetPageHeight_PTDpi(pPTPage));

		if(this->m_pLyti->GetRangeMode()==PRINT_RANGE_CURRENT_VIEW)
		{ 
			
			PDSDK_FloatRect recReaderView=this->GetPTReaderViewRect();	
			
			rect.left= (long)(topleft.x +  recReaderView.left*  pPTPage->m_dbPTScale *(-1));
			rect.top = (long)(topleft.y +  recReaderView.bottom *  pPTPage->m_dbPTScale *(-1));	
		}
		else
		{
			
			int col=this->GetPageCol(page_index);
			int row=this->GetPageRow(page_index);			

			CSize bound=this->GetPaper_PTPageBound(pPTPage->m_nPaperIndex);
			int print_margin_x=this->m_pLyti->GetPrintMargin_X();
			int print_margin_y=this->m_pLyti->GetPrintMargin_Y();	
			
			rect.left=topleft.x + (bound.cx  + print_margin_x) * col +m_pLyti->GetPrintMargin_H();
			rect.top =topleft.y + (bound.cy  + print_margin_y )* row+m_pLyti->GetPrintMargin_V();
			
			
			CSize offset(0,0);
			offset.cx=(long)((bound.cx-page_size.cx* pPTPage->m_dbPTScale)/2);
			offset.cy=(long)((bound.cy-page_size.cy* pPTPage->m_dbPTScale)/2);
			rect.left+=(offset.cx>0)? offset.cx:0;
			rect.top +=(offset.cy>0)? offset.cy:0;
		}	
		rect. right = (long)(rect.left + page_size.cx  *  pPTPage->m_dbPTScale);
		rect. bottom = (long)(rect.top + page_size.cy  *  pPTPage->m_dbPTScale);	
	}
	return rect;
}

CRect CPDE_PrinterBasePrinter::GetPage_PTRect_Poster(int page_index,int paper_index)
{
	CReader_PTPage * pPTPage = m_pLyti->m_PageList.GetAt(page_index);
	double dbOverlap = m_pLyti->GetOverlaps();
	dbOverlap = ChangeUnit(dbOverlap,iAmdEdt_PrintProvider::GetDocUnit(),UNIT_POINT,0);
	int dbOverlapx = PointToPixel(dbOverlap,m_pLyti->GetPrinterDpi_X());
	int dbOverlapy = PointToPixel(dbOverlap,m_pLyti->GetPrinterDpi_Y());
		
	int nLabelSpacex = PRINT_POSTER_LABEL_SPACE*m_pLyti->GetPrinterDpi_X();
	int nLabelSpacey = PRINT_POSTER_LABEL_SPACE*m_pLyti->GetPrinterDpi_Y();
	int bLabel = 0;
	if (m_pLyti->IsLabels() || m_pLyti->IsCutMarks())
	{
		bLabel = 1;
	}
	
	int nPaperCol = (paper_index-pPTPage->m_nPaperIndexStart)%pPTPage->m_nColPaperCount;
	int nPaperRow = (paper_index-pPTPage->m_nPaperIndexStart)/pPTPage->m_nColPaperCount;
				
	CPoint topleft = this->GetPosterPTPaper_TopLeft(page_index,pPTPage->m_nPaperIndex);
	if(this->m_pLyti->GetRangeMode()==PRINT_RANGE_CURRENT_VIEW)
	{ 
		
		PDSDK_FloatRect recReaderView=this->GetPTReaderViewRect();	
		
		topleft.x= (long)(topleft.x +  recReaderView.left*  pPTPage->m_dbPTScale *(-1));
		topleft.y = (long)(topleft.y +  recReaderView.bottom *  pPTPage->m_dbPTScale *(-1));	
	}
				
	CSize page_size(GetPageWidth_PTDpi(pPTPage),GetPageHeight_PTDpi(pPTPage));
	CRect page_rect;
	page_rect.left=topleft.x;
	if (nPaperCol)
	{
		page_rect.left= page_rect.left-nPaperCol*(m_pLyti->GetPaperWidth_PTDpi()-m_pLyti->GetPaperOffsetX_PTDpi()*2-dbOverlapx-bLabel*nLabelSpacex*2);
	}	
	page_rect.right=page_rect.left+page_size.cx*pPTPage->m_dbPTScale;
	page_rect.top =topleft.y;
	if (nPaperRow)
	{
		
		page_rect.top = page_rect.top-nPaperRow*(m_pLyti->GetPaperHeight_PTDpi()-m_pLyti->GetPaperOffsetY_PTDpi()*2-dbOverlapy-bLabel*nLabelSpacey*2);
	}
	page_rect.bottom = page_rect.top+page_size.cy*pPTPage->m_dbPTScale;
	return page_rect;
}

IPDF_Page  * CPDE_PrinterBasePrinter::GetPDFPage(int page_index)
{
    return this->m_pPDFProcess->GetPage(page_index);
}

void CPDE_PrinterBasePrinter::DeletePDFPage(int page_index,int nIndex)
{
	if (nIndex!=-1){
		BOOL beCanDeletePage = TRUE;
		if (nIndex+1<m_pLyti->m_PageList.GetSize()){
			for (int i=nIndex+1;i<m_pLyti->m_PageList.GetSize();i++){
				CReader_PTPage*pTempPTPage = m_pLyti->m_PageList.GetAt(i);
				if (pTempPTPage->m_nPageIndex==page_index){
					beCanDeletePage = FALSE; 
					break;
				}
			}
		}
		if (!beCanDeletePage)
			return;
	}
	this->m_pPDFProcess->DeletePDFPage(page_index);
}

void CPDE_PrinterBasePrinter::DrawBound(CDC* pDC, CRect rcBound,int border_size,COLORREF color) 
{	
	CPen pen;
	pen.CreatePen(PS_SOLID,border_size, color) ; 
	CPen *temPen = pDC->SelectObject(&pen);
	
	if(border_size>=2){
		rcBound.left+=border_size/2;
		rcBound.top+=border_size/2;
		rcBound.right-=border_size/2;
		rcBound.bottom-=border_size/2;	
	}
	
	pDC->MoveTo(rcBound.left, rcBound.top);
	pDC->LineTo(rcBound.right , rcBound.top);
	pDC->LineTo(rcBound.right , rcBound.bottom);
	pDC->LineTo(rcBound.left , rcBound.bottom);
	pDC->LineTo(rcBound.left , rcBound.top);
	
	pDC->SelectObject(&temPen);	
	pen.DeleteObject();	
}	


void  CPDE_PrinterBasePrinter::	Init(CPDE_PrinterPageLayout *pLayout,
								CPDE_PrinterProcesser *pPDFProcess,							
								CReader_PTProcess * pPTProcess,
								iAmdEdt_PrintProvider * pProvider)
{
	ClearData();
	this->m_pLyti = pLayout;
	this->m_pReader_PrintProvider=pProvider;
	this->m_pPTProcess=pPTProcess;
	InitPdfDocument(pLayout,pPDFProcess,pProvider);
	return;
}

void CPDE_PrinterBasePrinter::DrawPluginContext(CReader_PTPage * pPTPage,int nPageIndex,CRect print_rect)
{
	
}

void CPDE_PrinterBasePrinter::PrintMultiplePages(IPDF_WindowsDevice* pDevice, CDC* pDC,
	int nPaperIndex,int nPageCount, int nPaperCount)
{
	if(pDC->StartPage()>0)
	{
		if (nPaperIndex == 0) {
			pDevice->StartRendering();
		}
		pDevice->Begin();
		for(int n=0; n<nPageCount; n++)
		{
			
			if(m_bCancelPrint) break;       
			CReader_PTPage * pPTPage = NULL;
			pPTPage = m_pLyti->m_PageList.GetAt(n);
			if(pPTPage&&pPTPage->m_nPaperIndex==nPaperIndex && pPTPage->m_bPTVisible)
			{
				CRect print_rect = this->GetPage_PTRect(n);
				if (pPTPage->m_nPageIndex==-1) continue;
				if (pPTPage->m_nPageIndex!=-1)
				{
					DrawPluginContext(pPTPage,pPTPage->m_nPageIndex,print_rect);
				}
				this->DrawPage  (pDevice, print_rect, pPTPage->m_nPageIndex, pPTPage->m_nRotate, UITOOL_DRAW_PRINT)  ;
				this->DrawPageBorder(pDC, print_rect, UITOOL_DRAW_PRINT);
				if (pPTPage->m_nPageIndex!=-1)
				{
					DeletePDFPage(pPTPage->m_nPageIndex,n);
				}
			}
		}
		pDevice->End();
		if (nPaperIndex == nPaperCount - 1) {
			pDevice->EndRendering();
		}
		pDC->EndPage();
	}
}

void CPDE_PrinterBasePrinter::PrintTileLargePages(IPDF_WindowsDevice* pDevice, CDC* pDC,
	int nPaperIndex,int nPageCount, int nPaperCount, CRgn* pRgn)
{
	
	if(pDC->StartPage()>0)
	{
		if (nPaperIndex == 0) pDevice->StartRendering();
		for(int n=0; n<nPageCount; n++)
		{
			
			if(m_bCancelPrint) break;       
			CReader_PTPage * pPTPage = m_pLyti->m_PageList.GetAt(n);
			int nPaperEnd = pPTPage->m_nPaperIndexStart+pPTPage->m_nColPaperCount*pPTPage->m_nRowPaperCount;
			if(nPaperIndex>=pPTPage->m_nPaperIndexStart && nPaperIndex<nPaperEnd && pPTPage->m_bPTVisible)
			{
				CRect print_rect = this->GetPage_PTRect(n,nPaperIndex);
				pRgn->CreateRectRgn(print_rect.left,print_rect.top,print_rect.right,print_rect.bottom);	
				pDC->SelectClipRgn(pRgn);

				CRect page_rect = GetPage_PTRect_Poster(n,nPaperIndex);
				DrawPluginContext(pPTPage,pPTPage->m_nPageIndex,page_rect);
				this->DrawPage  (pDevice,page_rect,pPTPage->m_nPageIndex,pPTPage->m_nRotate,UITOOL_DRAW_PRINT);
				this->DrawPageBorder(pDC,page_rect, UITOOL_DRAW_PRINT);

				
				pRgn->DeleteObject();
				pRgn->CreateRectRgn (0,0,m_pLyti->GetPaperWidth_PTDpi(),m_pLyti->GetPaperHeight_PTDpi());
				pDC->SelectClipRgn(pRgn);

				int nPaperCol = (nPaperIndex-pPTPage->m_nPaperIndexStart)%pPTPage->m_nColPaperCount;
				int nPaperRow = (nPaperIndex-pPTPage->m_nPaperIndexStart)/pPTPage->m_nColPaperCount;
				this->DrawLabel(pDC,nPaperCol,nPaperRow,n,m_pPDFProcess->GetOpenFile());
				this->DrawCutMarks(pDC,pPTPage,nPaperIndex);
				pRgn->DeleteObject();	
				if (nPaperIndex+1==nPaperEnd)
				{
					DeletePDFPage(pPTPage->m_nPageIndex,n);
				}
				break;
			}
		}
		if (nPaperIndex == nPaperCount - 1) pDevice->EndRendering();
		pDC->EndPage();
	}
}

BOOL CPDE_PrinterBasePrinter::PrintPortfolioPDFFile(HDC hdc, int nCopies, BOOL bCollate)
{
	return FALSE;
}

BOOL CPDE_PrinterBasePrinter::PrintPDFFile(HDC  hdc, int  nCopies,  BOOL bCollate)
{
    m_bCancelPrint = FALSE;
	m_bForcePSOutput = FALSE;
	ASSERT(hdc);
	CDC dc;		
	dc.Attach(hdc);
	DOCINFO di;
	::ZeroMemory (&di, sizeof (DOCINFO));
	di.cbSize      =  sizeof(DOCINFO);
	CString wsFileName = this->GetFilenameFromFilepath(m_pPDFProcess->GetOpenFile());
	di.lpszDocName = wsFileName.GetBuffer(wsFileName.GetLength());
	wsFileName.ReleaseBuffer(wsFileName.GetLength());
	if (m_pLyti->IsPrintToFile())
	{
		di.lpszOutput = L"FILE:";
	}

	







		
	BOOL   bPrint=FALSE;    
	int nJob = dc.StartDoc(&di);
	if (nJob > 0)
	{	
		
		bPrint = TRUE;	
		CRgn rgn;		
		
		if(this->m_pLyti->GetRangeMode() == PRINT_RANGE_CURRENT_VIEW && m_pLyti->GetScaleType() != PRINT_ZOOM_MODE_TILE_LARGE_PAGES)
		{
			CRect rc_Clip = this->GetPTReaerViewClipRect();	
			rgn.CreateRectRgn(rc_Clip.left, rc_Clip.top, rc_Clip.right, rc_Clip.bottom);	
			dc.SelectClipRgn(&rgn);
		}

		CString			wsPrinterName; 
		PRINTERINFO*	pPrinterInfo = NULL;
		if (m_beQuietMode)
		{
			
			if (m_pReader_PrintProvider)
				wsPrinterName = m_pReader_PrintProvider->GetDefaultPrinterName();
			if (wsPrinterName.IsEmpty())
				wsPrinterName = m_pPTProcess->GetDefaultPrinter_PTP();
			if (wsPrinterName.IsEmpty())
				wsPrinterName = m_pPTProcess->GetSysDefaultPrinter();	

			if (!wsPrinterName.IsEmpty())
				pPrinterInfo = this->m_pPTProcess->LookupPrinterInfo((CString)wsPrinterName);
		}
		else
		{
			pPrinterInfo = ((CPDE_PrinterDlg*)this)->GetCurrentPrinterInfo();
		}

		IPDF_WindowsDevice* pDevice = NULL;
		if (pPrinterInfo->bPCLOptimization)
		{
		}
		else
		{
			pDevice = PDSDK_CreateWindowsDevice();
			pDevice->Attach(dc.GetSafeHdc(), FALSE, m_bForcePSOutput);
		}
				
		for (int iCopy = 0; iCopy < nCopies; iCopy++) {
			
			int nPaperCount = this->CountPrintPaper();
			ASSERT(nPaperCount > 0);
			
			int bReversed = FALSE;
			int nPageCount = m_pLyti->m_PageList.GetSize();
			try
			{
				for (int i = 0; i < nPaperCount; i++)	
				{
					if (m_bCancelPrint)
					{
						if (m_pLyti->GetScaleType() == PRINT_ZOOM_MODE_MULTIPLE_PAGES
							|| m_pLyti->GetScaleType() == PRINT_ZOOM_MODE_BOOKLET
							|| m_pLyti->GetZoomMode() == PRINT_ZOOM_MODE_TILE_LARGE_PAGES)
						{
							pDevice->EndRendering();
						}
						break;
					}
					if (m_pLyti->GetScaleType() == PRINT_ZOOM_MODE_MULTIPLE_PAGES || m_pLyti->GetScaleType() == PRINT_ZOOM_MODE_BOOKLET)
					{
						PrintMultiplePages(pDevice, &dc, i, nPageCount, nPaperCount);
					}
					else if (m_pLyti->GetZoomMode() == PRINT_ZOOM_MODE_TILE_LARGE_PAGES)
					{
						PrintTileLargePages(pDevice, &dc, i, nPageCount, nPaperCount, &rgn);
					}
					else
					{
						for (int nPage = 0; nPage < nPageCount; nPage++)		
						{
							if (m_bCancelPrint) break;       
							CReader_PTPage * pPTPage = m_pLyti->m_PageList.GetAt(nPage);
							if (pPTPage->m_nPaperIndex == i && pPTPage->m_bPTVisible)	
							{
								
								int nPaperSize = m_pPDFProcess->GetPrintPaperSize(pPTPage->m_nPageIndex);
								CString csPrinterName;
								if (m_pLyti->IsPaperBySize() && m_pReader_PrintProvider)
								{
									csPrinterName = m_pPTProcess->GetDefaultPrinter_PTP();
									if (!csPrinterName.IsEmpty())
									{
										if (nPaperSize == -1)
										{
											nPaperSize = ChoosePaperByPageSize(csPrinterName, pPTPage->m_nPageIndex);
										}
										PRINTERINFO * pPrinterInfo = this->m_pPTProcess->LookupPrinterInfo((CString)csPrinterName);
										if (pPrinterInfo && pPrinterInfo->pDevMode && pPrinterInfo->pDevMode->dmPaperSize != nPaperSize)
										{
											pPrinterInfo->pDevMode->dmPaperSize = nPaperSize;
											pPrinterInfo->pDevMode->dmCollate = bCollate;
											dc.ResetDC(pPrinterInfo->pDevMode);
										}
										
										UpdatePagePTScale(&dc, nPage);
									}
								}
								
								if (m_beQuietMode && m_pLyti->IsPaperBySize())
								{
									if (!wsPrinterName.IsEmpty())
									{
										if (nPaperSize == -1)
										{
											nPaperSize = ChoosePaperByPageSize(wsPrinterName, pPTPage->m_nPageIndex);
										}
										PRINTERINFO * pPrinterInfo = this->m_pPTProcess->LookupPrinterInfo((CString)wsPrinterName);
										if (pPrinterInfo && pPrinterInfo->pDevMode && pPrinterInfo->pDevMode->dmPaperSize != nPaperSize)
										{
											pPrinterInfo->pDevMode->dmPaperSize = nPaperSize;
											pPrinterInfo->pDevMode->dmCollate = bCollate;
											dc.ResetDC(pPrinterInfo->pDevMode);
										}
										
										UpdatePagePTScale(&dc, nPage);
									}
								}
								if (dc.StartPage() > 0)
								{
									if (i == 0) pDevice->StartRendering();
									CRect print_rect = this->GetPage_PTRect(nPage);
									DrawPluginContext(pPTPage, i, print_rect);
									this->DrawPage(pDevice, print_rect, pPTPage->m_nPageIndex, pPTPage->m_nRotate, UITOOL_DRAW_PRINT);
									if (m_bCancelPrint)
									{
										pDevice->EndRendering();
										dc.EndPage();
										break;
									}
									this->DrawPageBorder(&dc, print_rect, UITOOL_DRAW_PRINT);

									if (i == nPaperCount - 1) pDevice->EndRendering();
									
									dc.EndPage();
							
									if (this->m_pLyti->GetDispMode() == PRINT_DISP_MODE_SINGLE_PAGE)
										break;
								}
								else
								{
									bPrint = FALSE;
									break;
								}

							}
						}
					}
					
					if (GetJobStauts(nJob) != 0)
					{
						pDevice->EndRendering();
						break;
					}

					
					if (m_pProgressEvent)
						m_pProgressEvent->OnPrintProgress(i, nPaperCount);
				}
			}
			catch (...)
			{
				
				if (m_pProgressEvent)
					m_pProgressEvent->OnPrintProgress(nPaperCount - 1, nPaperCount);
			}
		}
		
	
		dc.EndDoc(); 	
		pDevice->Release();
		pDevice = NULL;
			
		
		if(this->m_pLyti->GetRangeMode() == PRINT_RANGE_CURRENT_VIEW)
		{	
			
			rgn.DeleteObject();
			rgn.CreateRectRgn (0, 0, m_pLyti->GetPaperWidth_PTDpi(), m_pLyti->GetPaperHeight_PTDpi());
			dc.SelectClipRgn(&rgn);			
			rgn.DeleteObject();	
		}
	}
	dc.Detach();	
	if(m_pProgressEvent)
		m_pProgressEvent->OnEndProgress();
	return bPrint;
}










int   CPDE_PrinterBasePrinter::ChoosePaperByPageSize(CString csPrinterName,int iPageIndex)
{
	int   iBufSize=0,iFlag=0,iSize=0;				
    double fPageHeight = 0;
	double fPageWidth = 0;

	if(csPrinterName.IsEmpty())
		return -1;
	
	fPageHeight = m_pPDFProcess->GetPageHeight(iPageIndex); 
	fPageWidth = m_pPDFProcess->GetPageWidth(iPageIndex);
	

	fPageWidth = ((int)((double)(fPageWidth/72 * 2.54 +0.05)*10))*10;				
	fPageHeight = ((int)((double)(fPageHeight/72 * 2.54 +0.05)*10))*10;


	iFlag = DeviceCapabilities(csPrinterName,NULL, DC_PAPERS, NULL,NULL);
	if(iFlag == -1){
		return -1;
	} 
	wchar_t* pPageType;
	pPageType = new wchar_t[iFlag];		
	iFlag = DeviceCapabilities(csPrinterName,NULL, DC_PAPERS, pPageType,NULL);

	iSize = DeviceCapabilities(csPrinterName,NULL, DC_PAPERSIZE, NULL,NULL);
	POINT* pPaperSize;
	pPaperSize = new POINT[iSize];			
	iSize = DeviceCapabilities(csPrinterName,NULL, DC_PAPERSIZE, (LPWSTR)pPaperSize,NULL);
	if(iSize == -1)
	{
		if(pPaperSize)
			delete[] pPaperSize;
		if(pPageType)
			delete[] pPageType;
		return -1;
	} 

	int nType=-1;
	double dbDistance=-1.0;
	int nCountSmallerPaper =0;
	int* parrSmallerPaper = new int[iSize];
	ZeroMemory(parrSmallerPaper,iSize);

	
	for(int i=0; i<iSize; i++)
	{
		double fPaperWidth = (double)pPaperSize[i].x;
		double fPaperHeight = (double)pPaperSize[i].y;
		
		
		fPaperWidth = ((int)(fPaperWidth/10 + 0.5))*10;
		fPaperHeight = ((int)(fPaperHeight/10 + 0.5))*10;
		double x = 0.0;
		double y = 0.0;
	
		if((fPaperWidth<=fPaperHeight)&&(fPageWidth<=fPageHeight)||(fPaperWidth>=fPaperHeight)&&(fPageWidth>=fPageHeight))
		{
			x = fPaperWidth - fPageWidth;
			y = fPaperHeight - fPageHeight;
		}
		else if((fPaperWidth>=fPaperHeight)&&(fPageWidth<=fPageHeight)||(fPaperWidth<=fPaperHeight)&&(fPageWidth>=fPageHeight))
		{
			x = fPaperWidth - fPageHeight;
			y = fPaperHeight - fPageWidth;
		}
		
		if((x < 0 ) || (y < 0 ))
		{
			if( x < 0 && y < 0 )
			{
				parrSmallerPaper[nCountSmallerPaper]=i;
				nCountSmallerPaper++;
				continue;
			}
			if (x < 0&&!(y>=-0.00001 && y<=0.00001) 
				|| y < 0&&!(x>=-0.00001 && x<=0.00001)) 
			{
				continue;
			}
		}
		double dbPos = sqrt(x*x+y*y);
		if(dbPos==0)
		{
			nType = i;
			break;
		}
		if(dbDistance>0)
		{	
			if(dbDistance>dbPos)
			{
				nType = i;
				dbDistance = dbPos;
			}
		}
		else
		{
			dbDistance = dbPos;
			nType = i;
		}		
	}

	if(nType==-1)	
	{
		if(nCountSmallerPaper)
		{
			nType=-1;
			double dbDistance=-1.0;
			for(int j=0; j<nCountSmallerPaper; j++)
			{
				double fPaperWidth = (double)pPaperSize[parrSmallerPaper[j]].x;
				double fPaperHeight = (double)pPaperSize[parrSmallerPaper[j]].y;
				
				double x = 0.0;
				double y = 0.0;
				
				if((fPaperWidth<=fPaperHeight)&&(fPageWidth<=fPageHeight)||(fPaperWidth>=fPaperHeight)&&(fPageWidth>=fPageHeight))
				{
					x = fPaperWidth - fPageWidth;
					y = fPaperHeight - fPageHeight;
				}
				else if((fPaperWidth>=fPaperHeight)&&(fPageWidth<=fPageHeight)||(fPaperWidth<=fPaperHeight)&&(fPageWidth>=fPageHeight))
				{
					x = fPaperWidth - fPageHeight;
					y = fPaperHeight - fPageWidth;
				}

				double dbPos = sqrt(x*x+y*y);
				if(dbPos==0)
				{
					nType = parrSmallerPaper[j];
					break;
				}
				if(dbDistance>0)
				{	
					if(dbDistance>dbPos)
					{
						nType = parrSmallerPaper[j];
						dbDistance = dbPos;
					}
				}
				else
				{
					dbDistance = dbPos;
					nType = parrSmallerPaper[j];
				}		
			}
		}	
	}

	if(nType == -1)	
	{
		if(pPaperSize)
			delete[] pPaperSize;
		
		if(pPageType)
			delete[] pPageType;
		if(parrSmallerPaper)
		delete[] parrSmallerPaper;
		return -1;
	}

	nType = pPageType[nType];
	
	
	
	if(pPaperSize)
		delete[] pPaperSize;

	if(pPageType)
		delete[] pPageType;
	if(parrSmallerPaper)
		delete[] parrSmallerPaper;
	m_pPDFProcess->ChoosePrintPaperSize(iPageIndex,nType);
	return nType;
} 




int CPDE_PrinterBasePrinter::GetJobStauts(int nJobId)
{
	HANDLE hPrinter = NULL;
	DWORD dwNeeded = 0;
	DWORD dwUsed =0;
	CString csPrinterName;
	if (m_pReader_PrintProvider)
	{
		csPrinterName = m_pReader_PrintProvider->GetDefaultPrinterName();
	}	 
	if(!::OpenPrinter(csPrinterName.GetBuffer(csPrinterName.GetLength()+1),&hPrinter,NULL))
		return 0;
	::GetJob(hPrinter,nJobId,2,NULL,0,&dwNeeded);
	BYTE*   pBuf=(BYTE*)malloc(dwNeeded);   
	memset(pBuf,0,dwNeeded);   
	int nRes = ::GetJob(hPrinter,nJobId,2,pBuf,dwNeeded,&dwUsed);   
	if(nRes)
	{	
		JOB_INFO_2* JobInfo2=NULL;
		JobInfo2=(JOB_INFO_2*)pBuf;
		if (JobInfo2==NULL)
		{
			free(pBuf);
			return 0;
		}
		if(m_JobStauts==0)
			m_JobStauts = JobInfo2->Status;
		if(m_JobStauts!=0 && JobInfo2->Status!=m_JobStauts)				
		{		
			if(JobInfo2->Status & JOB_STATUS_ERROR || 
			JobInfo2->Status & JOB_STATUS_DELETED || 
			JobInfo2->Status & JOB_STATUS_DELETING )
			{
				m_JobStauts = 0;
				return JobInfo2->Status;
			}
			else
			{
				m_JobStauts = JobInfo2->Status;
			}
		}
	}
	free(pBuf);
	return 0;
}

CRect  CPDE_PrinterBasePrinter::GetPTReaerViewClipRect()
{
	CReader_PTPage* pPTPage = NULL;
	pPTPage =m_pLyti->m_PageList.GetAt(0);
	if(pPTPage && pPTPage->m_nPageIndex!=-1)
	{
		CRect rc_Clip;		
		CPoint topleft    =this->GetPTPaper_TopLeft(pPTPage->m_nPaperIndex);
		rc_Clip.left      = (topleft.x  >0 )? topleft.x :0;
		rc_Clip.top       = (topleft.y  >0 )? topleft.y:0;				
		
		PDSDK_FloatRect rcReaderView = GetPTReaderViewRect();
		float w = rcReaderView.right - rcReaderView.left;
		float h = rcReaderView.top - rcReaderView.bottom;
		rc_Clip.right     = (long)(rc_Clip.left+ w * pPTPage->m_dbPTScale);
		rc_Clip.bottom    = (long)(rc_Clip.top + h * pPTPage->m_dbPTScale);
		return rc_Clip;		
	}	
	return CRect();
}



void CPDE_PrinterBasePrinter::FPDF_RenderPage_Eval(IPDF_DIBitmap* pBitmap,CPDE_PrinterRenderContext* pContext,IPDF_Page* page, int start_x, int start_y, 
											 int size_x, int size_y,int nRotate,int flags,BOOL bPrintPer,int offsets,int offsets_per)
{
	IPDF_Page* pPage = page;
	if (pPage == NULL) return;

	RENDER_OPTION  options;
	(iAmdEdt_PrintProvider::IsPrintUseGraphics())?
		options.m_Flags |= PDSDK_RENDER_PRINTGRAPHICTEXT : options.m_Flags &= ~PDSDK_RENDER_PRINTGRAPHICTEXT;
	options.m_Flags |= PDSDK_RENDER_PRINTPREVIEW;
	options.m_Flags |= PDSDK_RENDER_LIMITEDIMAGECACHE;

	if(this->m_pLyti->IsPrintGray())
	{
		options.m_ColorMode = PDSDK_RENDER_COLOR_GRAY;
		options.m_BackColor = RGB(255,255,255);
		options.m_ForeColor = RGB(0,0,0);
	}
	else {
		options.m_ColorMode = PDSDK_RENDER_COLOR_NORMAL;
		options.m_BackColor = RGB(255, 255, 255);
		options.m_ForeColor = RGB(0, 0, 0);
	}

	

	pPage->LockPage();
	IPDF_Matrix* matrix = PDSDK_NewMatrix();
	if (bPrintPer&&(m_pLyti->GetScaleType()==PRINT_ZOOM_MODE_MULTIPLE_PAGES||m_pLyti->GetScaleType()==PRINT_ZOOM_MODE_BOOKLET))
		pPage->GetDisplayMatrix(matrix, 0, -offsets, size_x, size_y, nRotate);  
	else
		pPage->GetDisplayMatrix(matrix, start_x, start_y, size_x, size_y, nRotate);
	PDSDK_Rect clip;
	clip.left = start_x;
	clip.right = start_x + size_x;
	clip.top = start_y;
	clip.bottom = start_y + size_y;
	pContext->m_pDevice->SaveState();
	if (!bPrintPer)
		pContext->m_pDevice->SetClip_Rect(&clip);
	
	pContext->m_pContext = PDSDK_NewRenderContext();
	
	int nPrintWhat = this->m_pLyti->GetPrintWhatMode();
	if (nPrintWhat == PRINT_WHAT_DOCUMENT_MAKEUPS || nPrintWhat == PRINT_WHAT_DOCUMENT 
		|| nPrintWhat == PRINT_WHAT_DOCUMENT_STAMPS)
	{
		
		pContext->m_pContext->Create(pPage, matrix);
	}

	pContext->m_pAnnots = pPage->LoadAnnotList();
	DisplayAnnots(pContext->m_pAnnots, pPage, pContext->m_pContext, TRUE, matrix, TRUE, &options, pContext->m_nPageIndex);

	if (bPrintPer) 
	{
		if (pPage->BackgroundAlphaNeeded())
			pBitmap->Clear(0);
		else
			pBitmap->Clear(0xffffffff);

		IPDF_FxgeDevice* pFxgeDevice = PDSDK_CreateFxgeDevice();
		pFxgeDevice->Attach(pBitmap);

		if (!(m_pLyti->GetScaleType()==PRINT_ZOOM_MODE_MULTIPLE_PAGES||m_pLyti->GetScaleType()==PRINT_ZOOM_MODE_BOOKLET)){
			PDSDK_Rect clipgedevice(start_x, start_y + offsets, start_x + size_x, start_y + size_y + offsets);
			clipgedevice.top = 0;
			pFxgeDevice->SetClip_Rect(&clipgedevice);
		}

		pContext->m_pRenderer = PDSDK_NewProgressiveRenderer();

		CReader_Pause pause;
		pause.SetTicks(70);
		pContext->m_pRenderer->Start(pContext->m_pContext, pFxgeDevice, &options,&pause);
		while(pContext->m_pRenderer->GetStatus()!=PDSDK_RENDERSTATUS_DONE
			&&pContext->m_pRenderer->GetStatus()!=PDSDK_RENDERSTATUS_FAILED
			&&m_bCancelPrint==FALSE)
		{
			CReader_Pause pause_case;
			pause_case.SetTicks(70);
			pContext->m_pRenderer->Continue(&pause_case);
		}

		
		IPDF_WindowsDevice* pWindowDevice = pContext->m_pDevice;
		ASSERT(pWindowDevice!=NULL);
		pWindowDevice->SaveState();
		if (pPage->BackgroundAlphaNeeded())
		{
			IPDF_DIBitmap* pDst = PDSDK_NewDIBitmap(DIB_RGB32, pBitmap->GetWidth(), pBitmap->GetHeight());
			
			pDst->Clear(0xffffffff);
			pDst->CompositeBitmap(0, 0, pBitmap->GetWidth() , pBitmap->GetHeight(), pBitmap, 0 ,0);
			
			if (m_pLyti->GetScaleType()==PRINT_ZOOM_MODE_MULTIPLE_PAGES||m_pLyti->GetScaleType()==PRINT_ZOOM_MODE_BOOKLET)
				pContext->m_pDevice->SetDIBits(pDst,start_x,start_y);
			else
				pContext->m_pDevice->SetDIBits(pDst,0,offsets);
			delete pDst;
		}
		else{
			if (m_pLyti->GetScaleType()==PRINT_ZOOM_MODE_MULTIPLE_PAGES||m_pLyti->GetScaleType()==PRINT_ZOOM_MODE_BOOKLET)
				pContext->m_pDevice->SetDIBits(pBitmap,start_x,start_y);
			else
				pContext->m_pDevice->SetDIBits(pBitmap,0,offsets);
		}

		pWindowDevice->RestoreState();
		pFxgeDevice->Release();
	}
	else 
	{	
		pContext->m_pRenderer = PDSDK_NewProgressiveRenderer();
		CReader_Pause pause;
		pause.SetTicks(70);
		pContext->m_pRenderer->Start(pContext->m_pContext, pContext->m_pDevice, &options,&pause);
		while(pContext->m_pRenderer->GetStatus()!=PDSDK_RENDERSTATUS_DONE
			&&pContext->m_pRenderer->GetStatus()!=PDSDK_RENDERSTATUS_FAILED
			&&m_bCancelPrint==FALSE)
		{
			CReader_Pause pause_case;
			pause_case.SetTicks(70);
			pContext->m_pRenderer->Continue(&pause_case);
		}

	}
	pContext->m_pDevice->RestoreState();
	pPage->UnlockPage();
}


#include <locale.h>
#ifdef PRINTPCLLOG
static void DebugMessage(const wchar_t *format,...)
{
	va_list ap;
	va_start(ap,format);
	
	_locale_t loc = _create_locale(LC_ALL,"");
	const int len = _vscwprintf_p_l(format,loc,ap)+1;
	wchar_t *buffer = new wchar_t[len];

	_vswprintf_p_l(buffer,len,format,loc,ap);
	_free_locale(loc);
	va_end(ap);
	OutputDebugStringW(buffer);

	delete[] buffer;
}
#else
#define DebugMessage(a,...)
#endif

BOOL CPDE_PrinterBasePrinter::DrawPage(IPDF_WindowsDevice* pDevice, CRect page_rect ,
								 int page_index,int nRotate,DWORD dwFlags)
{
		IPDF_Page * pPDFPage = this->GetPDFPage(page_index);
		if(!pPDFPage) return FALSE; 
		this->FPDF_RenderPage(pDevice, page_index, pPDFPage, page_rect.left, page_rect.top,
			page_rect.Width(), page_rect.Height(), nRotate, 0);
		return TRUE;
	
	return TRUE;
}


void  CPDE_PrinterBasePrinter::FPDF_RenderPage(IPDF_WindowsDevice* pDevice,
										 int page_index,IPDF_Page* page, int start_x, int start_y,
										 int size_x, int size_y, int nRotate,int flags)
{
	if (page==NULL) return;
	IPDF_Page* pPage = (IPDF_Page*)page;
	
	
	pPage->LockPage();

	CPDE_PrinterRenderContext* pContext = new CPDE_PrinterRenderContext;


	pContext->m_pDevice = pDevice;
	pContext->m_pPage = page;
	pContext->m_nPageIndex = page_index;

	
	iAmdEdt_PrintProvider* pProvider = m_pReader_PrintProvider;
	BOOL bPrintOpacity = FALSE;


	BOOL bIsPSDriver = pContext->m_pDevice->IsPSPrintDriver();
	m_bForcePSOutput = bIsPSDriver;

	if ( this->m_pLyti->GetScaleType()!=PRINT_ZOOM_MODE_TILE_LARGE_PAGES &&
		(pPage->BackgroundAlphaNeeded() || m_pLyti->IsPrintAsImage() || (bIsPSDriver && bPrintOpacity)))
	{
		if(m_pLyti->GetScaleType() != PRINT_ZOOM_MODE_MULTIPLE_PAGES && m_pLyti->GetScaleType() != PRINT_ZOOM_MODE_BOOKLET)
			pDevice->Begin();
		int nOffsetY = m_pLyti->GetPaperOffsetY_PTDpi();
		int nPaperHeight = m_pLyti->GetPaperHeight_PTDpi()-nOffsetY*2;
		int nPaperWidth = m_pLyti->GetPaperWidth_PTDpi();
		if (m_pLyti->GetScaleType()==PRINT_ZOOM_MODE_MULTIPLE_PAGES||
			m_pLyti->GetScaleType()==PRINT_ZOOM_MODE_BOOKLET){
				nPaperWidth = size_x;
				nPaperHeight = size_y;
		}
		else{
			bool beFitWH = false;
			if (nPaperHeight>size_y){
				nPaperHeight = size_y;
				beFitWH = true;
			}
 			if (nPaperWidth>size_x){
 				nPaperWidth = size_x;
				beFitWH = true;
			}
			if (beFitWH&&m_pLyti->IsAutoCenter()){
				nPaperHeight += start_y>0?start_y:0;
				nPaperWidth += start_x>0?start_x:0;
			}
		}
		int offsets = 0;
		int peroffset = 1024;
		int nFlatteningTimes = ceil((double)(nPaperHeight)/peroffset);
		if (nPaperHeight<peroffset)
			peroffset = nPaperHeight; 
		
		IPDF_DIBitmap* pBitmap = NULL;
		if (pPage->BackgroundAlphaNeeded())
			pBitmap = PDSDK_NewDIBitmap(DIB_ARGB, nPaperWidth, peroffset);
		else
			pBitmap = PDSDK_NewDIBitmap(DIB_RGB, nPaperWidth, peroffset);
		for (int i = 1;i<=nFlatteningTimes;i++)
		{
			if (m_bCancelPrint) 
				break;
			if (i==nFlatteningTimes && i>1)
			{
				peroffset = nPaperHeight-(i-1)*peroffset;
				
				if (peroffset!=1024){
					if (pBitmap!=NULL){
						pBitmap->Release();
						pBitmap = NULL;
					}
					if (pPage->BackgroundAlphaNeeded())
						pBitmap = PDSDK_NewDIBitmap(DIB_ARGB, nPaperWidth, peroffset);
					else
						pBitmap = PDSDK_NewDIBitmap(DIB_RGB, nPaperWidth, peroffset);
				}
			}
			if (m_pLyti->GetScaleType()==PRINT_ZOOM_MODE_MULTIPLE_PAGES||m_pLyti->GetScaleType()==PRINT_ZOOM_MODE_BOOKLET)
				FPDF_RenderPage_Eval(pBitmap,pContext, page, start_x, start_y+offsets, size_x, size_y, nRotate, flags, TRUE,offsets,peroffset);
			else
				FPDF_RenderPage_Eval(pBitmap,pContext, page, start_x, start_y-offsets, size_x, size_y, nRotate, flags, TRUE,offsets,peroffset);
			if (pContext->m_pContext) {
				pContext->m_pContext->Release();
				pContext->m_pContext=NULL;
			}
			if (pContext->m_pRenderer) {
				pContext->m_pRenderer->Release();
				pContext->m_pRenderer=NULL;
			}
			if (pContext->m_pAnnots) {
				pContext->m_pAnnots->Release();
				pContext->m_pAnnots=NULL;
			}
			if(m_pProgressEvent)
				m_pProgressEvent->OnPrintProgress_Flattening(i,nFlatteningTimes);
			offsets+=peroffset;
		}
		if (pBitmap!=NULL){
			pBitmap->Release();
			pBitmap = NULL;
		}
		if(m_pLyti->GetScaleType() != PRINT_ZOOM_MODE_MULTIPLE_PAGES && m_pLyti->GetScaleType() != PRINT_ZOOM_MODE_BOOKLET)
			pDevice->End();
	}
	else
	{
		
		if(m_pLyti->GetScaleType() != PRINT_ZOOM_MODE_MULTIPLE_PAGES && m_pLyti->GetScaleType() != PRINT_ZOOM_MODE_BOOKLET)
			pDevice->Begin();
		FPDF_RenderPage_Eval(NULL,pContext, page, start_x, start_y, size_x, size_y, nRotate, flags, FALSE);
		if(m_pLyti->GetScaleType() != PRINT_ZOOM_MODE_MULTIPLE_PAGES && m_pLyti->GetScaleType() != PRINT_ZOOM_MODE_BOOKLET)
			pDevice->End();
	}
	pContext->m_pDevice = NULL;
	delete pContext;
	pPage->UnlockPage();
}

void   CPDE_PrinterBasePrinter::DrawPopupContent(CPDE_PrinterRenderContext *pContext)
{
}


BOOL CPDE_PrinterBasePrinter::CheckAnnotDisplay(IPDF_Annot* pAnnot, int nPageIndex, int nPrintWhat)
{
	int type = pAnnot->GetType();
	if (type == ANNOT_TYPE_TEXT) return FALSE;
	if (nPrintWhat != PRINT_WHAT_FORM_FIELDS_ONLY && (type == ANNOT_TYPE_WIDGET)) 
		return TRUE;
	
	int arrCanPrint[] = { ANNOT_TYPE_MOVIE, ANNOT_TYPE_SCREEN, ANNOT_TYPE_PRINTMARK, ANNOT_TYPE_TRAPNET, ANNOT_TYPE_WATERMARK, ANNOT_TYPE_3D, ANNOT_TYPE_LINK };
	for (int i = 0; i < (sizeof(arrCanPrint) / sizeof(int)); ++i){
		if (nPrintWhat != PRINT_WHAT_FORM_FIELDS_ONLY && type == arrCanPrint[i]){
			return TRUE;
		}
	}

	

	BOOL bDisplay = FALSE;
	if (nPrintWhat == PRINT_WHAT_DOCUMENT){
		if (type >= ANNOT_TYPE_TEXT && type <= ANNOT_TYPE_APK) {
			bDisplay = FALSE;
		}
		
	}
	else if (nPrintWhat == PRINT_WHAT_DOCUMENT_MAKEUPS){
		if (type >= ANNOT_TYPE_TEXT && type <= ANNOT_TYPE_APK) {
			bDisplay = TRUE;
		}
	}
	else if (nPrintWhat == PRINT_WHAT_DOCUMENT_STAMPS){
		if (type == ANNOT_TYPE_STAMP){
			bDisplay = TRUE;
		}
	}
	else if (nPrintWhat == PRINT_WHAT_FORM_FIELDS_ONLY)
	{
		if (type == ANNOT_TYPE_WIDGET) 
		{
			bDisplay = TRUE;
			int nFormFieldType = m_pReader_PrintProvider ? m_pReader_PrintProvider->GetFormFieldType(m_pPDFProcess->GetPDFDocument(), 
				nPageIndex, pAnnot) : -1;
			if (nFormFieldType == 0)
			{  
				bDisplay = FALSE;
			}
		}
		else
		{
			bDisplay = FALSE;
		}
	}
	return bDisplay;
}

void		CPDE_PrinterBasePrinter::DisplayPass(IPDF_AnnotList *pList,IPDF_Page* pPage, IPDF_WindowsDevice* pDevice, 
								IPDF_RenderContext* pContext, BOOL bPrinting, IPDF_Matrix* pMatrix,
								BOOL bWidgetPass, RENDER_OPTION* pOptions, PDSDK_Rect* clip_rect, int nPageIndex)
{
	int nPrintWhat = this->m_pLyti->GetPrintWhatMode();

	for (int i = 0; i < pList->Count(); i ++) 
	{
		IPDF_Annot* pAnnot = (IPDF_Annot*)pList->GetAnnot(i);
		int type = pAnnot->GetType();
		BOOL bWidget = (type == ANNOT_TYPE_WIDGET);
		
		if ((bWidgetPass && !bWidget) || (!bWidgetPass && bWidget)) continue;
		
		
		if (!CheckAnnotDisplay(pAnnot, nPageIndex, nPrintWhat)) continue;
		
		DWORD annot_flags = pAnnot->GetFlags();
		if (annot_flags & ANNOT_FLAG_HIDDEN) continue;	
		if (bPrinting && (annot_flags & ANNOT_FLAG_PRINT) == 0) continue; 
		if (!bPrinting && (annot_flags & ANNOT_FLAG_NOVIEW)) continue; 
		
		if (pContext)
		{
			pAnnot->DrawInContext(pPage, pContext, pMatrix, ANNOT_APPEARANCE_NORMAL);
		} 
		else 
		{
			
			PDSDK_FloatRect annot_rect_f = pAnnot->GetRect();
			pMatrix->TransformRect(&annot_rect_f);
			
			PDSDK_Rect annot_rect;
			annot_rect.left = (int)floor(annot_rect_f.left);
			annot_rect.right = (int)ceil(annot_rect_f.right);
			annot_rect.top = (int)floor(annot_rect_f.bottom);
			annot_rect.bottom = (int)ceil(annot_rect_f.top);
			CRect rcAnnot(annot_rect.left, annot_rect.top, annot_rect.right, annot_rect.bottom);
			CRect rcClip(clip_rect->left, clip_rect->top, clip_rect->right, clip_rect->bottom);
			CRect rcInter;
			rcInter.IntersectRect(rcAnnot, rcClip);
			if (rcInter.IsRectEmpty()) continue;

			
			RENDER_OPTION opt;
			opt.m_BackColor = pOptions->m_BackColor;
			opt.m_ForeColor = pOptions->m_ForeColor;
			opt.m_ColorMode = pOptions->m_ColorMode;
			opt.m_Flags = pOptions->m_Flags;
			BOOL bRet = pAnnot->DrawAnnot(pPage, pDevice, pMatrix, ANNOT_APPEARANCE_NORMAL, &opt);
			
			
		}
	}
}

void		CPDE_PrinterBasePrinter::DisplayAnnots(IPDF_AnnotList *pList, IPDF_Page* pPage, IPDF_RenderContext* pContext, BOOL bPrinting,
								   IPDF_Matrix* pUser2Device, 
								   BOOL bShowWidget, RENDER_OPTION* pOptions, int nPageIndex)
{
	
	DisplayPass(pList,pPage, NULL, pContext, bPrinting, pUser2Device, FALSE, pOptions, NULL, nPageIndex);

	if (bShowWidget)	
		DisplayPass(pList,pPage, NULL, pContext, bPrinting, pUser2Device, TRUE, pOptions, NULL, nPageIndex);
}

CString CPDE_PrinterBasePrinter::LoadString(int id)
{
	CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", id);
	return cs;

}

BOOL CPDE_PrinterBasePrinter::InitPrintEventHander(HDC hdc,int nCopies)
{
	return FALSE;
}





BOOL  CPDE_PrinterBasePrinter::DrawPageBorder(CDC * pDC, CRect page_rect, DWORD dwFlag)
{
	ASSERT(pDC);
	if (pDC==NULL)
		return FALSE;
	if(this->m_pLyti->IsDrawPageBorder())
	{		
		CRect rcBound=page_rect;
		int offsetX = m_pLyti->GetPaperOffsetX();
		int offsetY = m_pLyti->GetPaperOffsetY();
		
		{ 
			int  paper_width =this->m_pLyti->GetPaperWidth_PTDpi();
			int  paper_height=this->m_pLyti->GetPaperHeight_PTDpi();		
			if(rcBound.left   <=0)             rcBound.left  +=PRINT_BOUND_BORDER_SIZE;
			if(rcBound.top    <=0)             rcBound.top   +=PRINT_BOUND_BORDER_SIZE;
			if(rcBound.right  >=paper_width - offsetX*2)    rcBound.right -= PRINT_BOUND_BORDER_SIZE;
			if(rcBound.bottom >=paper_height- offsetY*2)   rcBound.bottom-=PRINT_BOUND_BORDER_SIZE;			
		}								
		this->DrawBound(pDC,rcBound,PRINT_PAGE_BORDER_SIZE,RGB(0,0,0));	
		return TRUE;
	}		
	return FALSE;
}


BOOL  CPDE_PrinterBasePrinter::DrawLabel(CDC * pDC,  int col, int row, int pageindex, CString wsFilePath)
{
	ASSERT(pDC);
	if (pDC==NULL)
		return FALSE;
	if(this->m_pLyti->IsLabels())
	{	
		pDC->SetBkMode(TRANSPARENT);
		CFont   * pFont=m_pLyti->GetDlgFont();      
		ASSERT(pFont);
		CObject * pOldFont=pDC->SelectObject(pFont);
		int nMapMode = pDC->GetMapMode();
 		pDC->SetMapMode(MM_ANISOTROPIC); 
		
		
		int x=GetSystemMetrics(SM_CXSCREEN);
		
		int y=GetSystemMetrics(SM_CYSCREEN);
		CSize   size   =   CSize(x, y); 
		pDC->SetWindowExt(size); 
		
		int  xLogPixPerInch  =  pDC->GetDeviceCaps(LOGPIXELSX); 
		int  yLogPixPerInch  =  pDC->GetDeviceCaps(LOGPIXELSY); 
		double  xExt  =  xLogPixPerInch/96*2/3; 
		double  yExt  =  yLogPixPerInch/96*2/3; 
		pDC->SetViewportExt((int)size.cx*xExt,   (int)size.cy*yExt); 

		CString wsFileName = this->GetFilenameFromFilepath(wsFilePath);

		double dbOverlap = m_pLyti->GetOverlaps();
		dbOverlap = ChangeUnit(dbOverlap,iAmdEdt_PrintProvider::GetDocUnit(),UNIT_POINT,0);
		int iOverlapx = PointToPixel(dbOverlap,m_pLyti->GetPrinterDpi_X());
		int iOverlapy = PointToPixel(dbOverlap,m_pLyti->GetPrinterDpi_Y());

		CString csLabel = L"";
		CTime tm; 
		tm=CTime::GetCurrentTime();
		csLabel.Format(L"(%d,%d) -%d- %s %d-%d-%d %d:%d:%d",col+1,row+1,pageindex+1,wsFileName.GetBuffer(wsFileName.GetLength())
			,tm.GetYear(),tm.GetMonth(),tm.GetDay(),tm.GetHour(),tm.GetMinute(),tm.GetSecond());
		pDC->TextOut((m_pLyti->GetPrinterDpi_X()*PRINT_POSTER_LABEL_SPACE+iOverlapx)/xExt,(m_pLyti->GetPrinterDpi_Y()*PRINT_POSTER_LABEL_SPACE*0.1)/yExt,csLabel);
		
		pDC->SetMapMode(nMapMode);
		pDC->SelectObject(pOldFont);
		return TRUE;
	}		
	return FALSE;
}

BOOL CPDE_PrinterBasePrinter::DrawCutMarks	(CDC * pDC,CReader_PTPage * pPTPage,int nPaperIndex)
{
	ASSERT(pDC);
	if(this->m_pLyti->IsCutMarks())
	{		
		int offsetX = m_pLyti->GetPrinterDpi_X()*PRINT_POSTER_LABEL_SPACE;
		int offsetY = m_pLyti->GetPrinterDpi_Y()*PRINT_POSTER_LABEL_SPACE;
		int nPaperWidth = m_pLyti->GetPaperWidth_PTDpi();
		int nPaperHeight = m_pLyti->GetPaperHeight_PTDpi();
		this->DrawCutMarks_Label(pDC, offsetX-1, offsetY-1,nPaperWidth,nPaperHeight);

		int nPaperCol = (nPaperIndex-pPTPage->m_nPaperIndexStart)%pPTPage->m_nColPaperCount;
		int nPaperRow = (nPaperIndex-pPTPage->m_nPaperIndexStart)/pPTPage->m_nColPaperCount;
		
		double dbOverlap = m_pLyti->GetOverlaps();
		dbOverlap = ChangeUnit(dbOverlap,iAmdEdt_PrintProvider::GetDocUnit(),UNIT_POINT,0);
		int iOverlapx = PointToPixel(dbOverlap,m_pLyti->GetPrinterDpi_X());
		int iOverlapy = PointToPixel(dbOverlap,m_pLyti->GetPrinterDpi_Y());
		if (iOverlapx && iOverlapy)
		{
			this->DrawCutMarks_Overlap(pDC,offsetX-1,offsetY-1,nPaperWidth,nPaperHeight,iOverlapx,iOverlapy,nPaperCol,nPaperRow,pPTPage->m_nColPaperCount,pPTPage->m_nRowPaperCount);
		}
		return TRUE;
	}
	return FALSE;
}

void CPDE_PrinterBasePrinter::DrawCutMarks_Label(CDC *pDC, int offsetX, int offsetY,int paperwidth, int paperheight)
{
	int noffsetX_margin=m_pLyti->GetPaperOffsetX_PTDpi();
	int noffsetY_margin=m_pLyti->GetPaperOffsetY_PTDpi();

	CPen pen;
	pen.CreatePen(PS_SOLID,1, RGB(0,0,0)) ; 
	CPen *temPen = pDC->SelectObject(&pen);
	
	pDC->MoveTo(0, offsetY);
	pDC->LineTo(offsetX, offsetY);
	pDC->LineTo(offsetX , 0);

	pDC->MoveTo(paperwidth-noffsetX_margin*2, offsetY);
	pDC->LineTo(paperwidth-offsetX-noffsetX_margin*2, offsetY);
	pDC->LineTo(paperwidth-offsetX-noffsetX_margin*2, 0);

	pDC->MoveTo(paperwidth-noffsetX_margin*2, paperheight-offsetY-noffsetY_margin*2);
	pDC->LineTo(paperwidth-offsetX-noffsetX_margin*2, paperheight-offsetY-noffsetY_margin*2);
	pDC->LineTo(paperwidth-offsetX-noffsetX_margin*2, paperheight-noffsetY_margin*2);

	pDC->MoveTo(0, paperheight-offsetY-noffsetY_margin*2);
	pDC->LineTo(offsetX , paperheight-offsetY-noffsetY_margin*2);
	pDC->LineTo(offsetX, paperheight-noffsetY_margin*2);
	
	pDC->SelectObject(&temPen);	
	pen.DeleteObject();	
}	

void CPDE_PrinterBasePrinter::DrawCutMarks_Overlap(CDC * pDC, int offsetX, int offsetY,int paperwidth, 
										 int paperheight,int overlapx, int overlapy, int cur_col,
										 int cur_row,int total_col,int total_row)
{
	int noffsetX_margin=m_pLyti->GetPaperOffsetX_PTDpi();
	int noffsetY_margin=m_pLyti->GetPaperOffsetY_PTDpi();

	CPen pen;
	pen.CreatePen(PS_SOLID,1, RGB(0,0,0)) ; 
	CPen *temPen = pDC->SelectObject(&pen);
	
	if (cur_col!=0)
	{
		pDC->MoveTo(offsetX+overlapx/2, offsetY/3*2);
		pDC->LineTo(offsetX+overlapx/2 , offsetY);
		pDC->MoveTo(offsetX+overlapx, offsetY/3);
		pDC->LineTo(offsetX+overlapx, offsetY);
		pDC->LineTo(offsetX+overlapx+offsetY/3, offsetY);

		pDC->MoveTo(offsetX+1, paperheight/2);
		pDC->LineTo(offsetX+1+overlapx/2, paperheight/2);
		pDC->MoveTo(offsetX+1+overlapx/2, paperheight/2-offsetY/3*2);
		pDC->LineTo(offsetX+1+overlapx/2, paperheight/2+offsetY/3*2);

		pDC->MoveTo(offsetX+overlapx/2, paperheight-noffsetY_margin*2-offsetY/3*2);
		pDC->LineTo(offsetX+overlapx/2 , paperheight-noffsetY_margin*2-offsetY);
		pDC->MoveTo(offsetX+overlapx, paperheight-noffsetY_margin*2-offsetY/3);
		pDC->LineTo(offsetX+overlapx, paperheight-noffsetY_margin*2-offsetY);
		pDC->LineTo(offsetX+overlapx+offsetY/3, paperheight-noffsetY_margin*2-offsetY);
	}
	if (cur_col!=total_col-1)
	{
		pDC->MoveTo(paperwidth-offsetX-noffsetX_margin*2-overlapx/2, offsetY/3*2);
		pDC->LineTo(paperwidth-offsetX-noffsetX_margin*2-overlapx/2 , offsetY);
		pDC->MoveTo(paperwidth-offsetX-noffsetX_margin*2-overlapx, offsetY/3);
		pDC->LineTo(paperwidth-offsetX-noffsetX_margin*2-overlapx, offsetY);
		pDC->LineTo(paperwidth-offsetX-noffsetX_margin*2-overlapx-offsetY/3, offsetY);

		pDC->MoveTo(paperwidth-offsetX-noffsetX_margin*2-1, paperheight/2);
		pDC->LineTo(paperwidth-offsetX-noffsetX_margin*2-1-overlapx/2, paperheight/2);
		pDC->MoveTo(paperwidth-offsetX-noffsetX_margin*2-1-overlapx/2, paperheight/2-offsetY/3*2);
		pDC->LineTo(paperwidth-offsetX-noffsetX_margin*2-1-overlapx/2, paperheight/2+offsetY/3*2);
		
		pDC->MoveTo(paperwidth-offsetX-noffsetX_margin*2-overlapx/2, paperheight-noffsetY_margin*2-offsetY/3*2);
		pDC->LineTo(paperwidth-offsetX-noffsetX_margin*2-overlapx/2 , paperheight-noffsetY_margin*2-offsetY);
		pDC->MoveTo(paperwidth-offsetX-noffsetX_margin*2-overlapx, paperheight-noffsetY_margin*2-offsetY/3);
		pDC->LineTo(paperwidth-offsetX-noffsetX_margin*2-overlapx, paperheight-noffsetY_margin*2-offsetY);
		pDC->LineTo(paperwidth-offsetX-noffsetX_margin*2-overlapx-offsetY/3, paperheight-noffsetY_margin*2-offsetY);
	}
	if (cur_row!=0)
	{
		pDC->MoveTo(offsetX/3*2, offsetY+overlapy/2);
		pDC->LineTo(offsetX , offsetY+overlapy/2);
		pDC->MoveTo(offsetX/3, offsetY+overlapy);
		pDC->LineTo(offsetX, offsetY+overlapy);
		pDC->LineTo(offsetX, offsetY+overlapy+offsetX/3);

		pDC->MoveTo(paperwidth/2, offsetY+1);
		pDC->LineTo(paperwidth/2, offsetY+1+overlapy/2);
		pDC->MoveTo(paperwidth/2-offsetX/3*2, offsetY+1+overlapy/2);
		pDC->LineTo(paperwidth/2+offsetX/3*2, offsetY+1+overlapy/2);
		
		pDC->MoveTo(paperwidth-noffsetX_margin*2-offsetX/3*2, offsetY+overlapy/2);
		pDC->LineTo(paperwidth-noffsetX_margin*2-offsetX , offsetY+overlapy/2);
		pDC->MoveTo(paperwidth-noffsetX_margin*2-offsetX/3, offsetY+overlapy);
		pDC->LineTo(paperwidth-noffsetX_margin*2-offsetX, offsetY+overlapy);
		pDC->LineTo(paperwidth-noffsetX_margin*2-offsetX, offsetY+overlapy+offsetX/3);
	}
	if (cur_row!=total_row-1)
	{
		pDC->MoveTo(offsetX/3*2, paperheight-offsetY-noffsetY_margin*2-overlapy/2);
		pDC->LineTo(offsetX , paperheight-offsetY-noffsetY_margin*2-overlapy/2);
		pDC->MoveTo(offsetX/3, paperheight-offsetY-noffsetY_margin*2-overlapy);
		pDC->LineTo(offsetX, paperheight-offsetY-noffsetY_margin*2-overlapy);
		pDC->LineTo(offsetX, paperheight-offsetY-noffsetY_margin*2-overlapy-offsetX/3);

		pDC->MoveTo(paperwidth/2, paperheight-offsetY-noffsetY_margin*2-1);
		pDC->LineTo(paperwidth/2, paperheight-offsetY-noffsetY_margin*2-1-overlapy/2);
		pDC->MoveTo(paperwidth/2-offsetX/3*2, paperheight-offsetY-noffsetY_margin*2-1-overlapy/2);
		pDC->LineTo(paperwidth/2+offsetX/3*2, paperheight-offsetY-noffsetY_margin*2-1-overlapy/2);
		
		pDC->MoveTo(paperwidth-noffsetX_margin*2-offsetX/3*2, paperheight-offsetY-noffsetY_margin*2-overlapy/2);
		pDC->LineTo(paperwidth-noffsetX_margin*2-offsetX , paperheight-offsetY-noffsetY_margin*2-overlapy/2);
		pDC->MoveTo(paperwidth-noffsetX_margin*2-offsetX/3, paperheight-offsetY-noffsetY_margin*2-overlapy);
		pDC->LineTo(paperwidth-noffsetX_margin*2-offsetX, paperheight-offsetY-noffsetY_margin*2-overlapy);
		pDC->LineTo(paperwidth-noffsetX_margin*2-offsetX, paperheight-offsetY-noffsetY_margin*2-overlapy-offsetX/3);
	}
	pDC->SelectObject(&temPen);	
	pen.DeleteObject();	
}
