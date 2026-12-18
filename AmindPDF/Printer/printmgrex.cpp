


#include "pch.h"
#include "pdfprint.h"
#include "printmgrex.h"
#include "../Amd_Language.h"
#include "../dlgs_prompt.h"



IReader_PrintMgr* IReader_PrintMgr::CreatePrintMgr(CString strFilePath,BOOL bQuietMode, CString csPassWord)
{    
	CPDE_PrinterMgrImpl *pReader_PrintMgrEx=new CPDE_PrinterMgrImpl(strFilePath,bQuietMode, csPassWord);
    if(pReader_PrintMgrEx->m_bOpenPDFFileSuccess==TRUE)
		return pReader_PrintMgrEx;
	else
	{
		if (pReader_PrintMgrEx)
		{
			delete pReader_PrintMgrEx;
			pReader_PrintMgrEx = NULL;
		}
		return NULL;
	}
}

IReader_PrintMgr* IReader_PrintMgr::CreatePrintMgr(CString strFilePath, const IPDF_Document * pPDFDocument,BOOL bQuietMode)
{
    return new CPDE_PrinterMgrImpl(strFilePath,(IPDF_Document *)pPDFDocument,bQuietMode);
}

IReader_PrintMgr* IReader_PrintMgr::CreatePrintMgr(BOOL bQuietMode)
{
	return new CPDE_PrinterMgrImpl(bQuietMode);
}

IReader_PrintMgr* IReader_PrintMgr::CreatePrintMgr(const iAmdEdt_PrintProvider * pProvider,BOOL bQuietMode,CString wsFilePathForSummarizeComments )
{
    return new CPDE_PrinterMgrImpl((iAmdEdt_PrintProvider *)pProvider,bQuietMode,wsFilePathForSummarizeComments);
}























CPDE_PrinterMgrImpl::CPDE_PrinterMgrImpl(CString strFilePath,BOOL bQuietMode, CString csPassWord)
{ 
	m_bCommandlineCall = FALSE;
	m_PDFProcess.SetPrintMgr(this);	
	m_bQuietMode=bQuietMode;
	m_pdlg=NULL;
	m_pQuietPrinter=NULL;

	SetPassWord(csPassWord);
	if(m_PDFProcess.InitPDFDocument(strFilePath)==FALSE)
	{
		m_bOpenPDFFileSuccess=FALSE;
		return ;
	}
	InitNewDocument();
	m_bAutoCloseWnd = FALSE;
}

CPDE_PrinterMgrImpl::CPDE_PrinterMgrImpl(BOOL bQuietMode)
{
	m_bCommandlineCall = FALSE;
	m_bQuietMode = bQuietMode;
	m_pdlg=NULL;
	m_pQuietPrinter=NULL;
	InitNewDocument();	
	m_bAutoCloseWnd = FALSE;
}

CPDE_PrinterMgrImpl::CPDE_PrinterMgrImpl(CString strFilePath,IPDF_Document * pPDFDocument,BOOL bQuietMode)
{	
	m_bCommandlineCall = FALSE;
    m_PDFProcess.SetOpenFile(strFilePath);
	m_PDFProcess.InitPDFDocument(pPDFDocument);
	m_bQuietMode=bQuietMode;
	m_pdlg=NULL;
	m_pQuietPrinter=NULL;
	InitNewDocument();
	m_bAutoCloseWnd = FALSE;
}

CPDE_PrinterMgrImpl::CPDE_PrinterMgrImpl(iAmdEdt_PrintProvider * pProvider,BOOL bQuietMode,CString wsFilePathForSummarizeComments)
{   
	m_bCommandlineCall = FALSE;
	m_PDFProcess.SetPrintProvider(pProvider);
	CString wsFilePath = wsFilePathForSummarizeComments;
	
	
	if (!wsFilePath.IsEmpty())
	{
		m_PDFProcess.SetOpenFile((wsFilePath));
		m_PDFProcess.InitPDFDocument(wsFilePath);
		m_Lyti.SetInSummarizeCommentsMode(TRUE);
	}
	else
	{
		m_PDFProcess.SetOpenFile(pProvider->GetFilePath());
		m_PDFProcess.InitPDFDocument(pProvider->GetPDDoc());
		m_Lyti.SetInSummarizeCommentsMode(FALSE);
	}
	
	
	m_PTProcess.SetReader_PrintProvider(pProvider);
	
	InitNewDocument();
	m_pdlg=NULL;
	m_pQuietPrinter=NULL;
    m_bQuietMode=bQuietMode;
	m_pProvider=pProvider;
	m_bAutoCloseWnd = FALSE;
}


CPDE_PrinterMgrImpl::~CPDE_PrinterMgrImpl()
{

     if(m_pQuietPrinter)
		delete m_pQuietPrinter;
	if(m_pdlg)
		delete m_pdlg;
	
}

void CPDE_PrinterMgrImpl::DestroyPrinMgr()
{
	delete this;
} 

void CPDE_PrinterMgrImpl::InitNewDocument()
{
    m_Lyti.SetPageCount(m_PDFProcess.GetPageCount());
	m_Lyti.SetPageIndex(0);
	m_bOpenPDFFileSuccess=TRUE;
	m_pProvider=NULL;
}

void CPDE_PrinterMgrImpl::SetPrintFileSource(CString strFilePath, IPDF_Document * pPDFDocument, iAmdEdt_PrintProvider * pProvider )
{
	if(pPDFDocument)
	{
		m_PDFProcess.SetOpenFile(strFilePath);
		m_PDFProcess.InitPDFDocument(pPDFDocument);
		InitNewDocument();
	}
	else if(pProvider)
	{
		
	}
	else 
	{
		if(m_PDFProcess.InitPDFDocument(strFilePath)==FALSE)
		{
			m_bOpenPDFFileSuccess=FALSE;
			return;
		}
		InitNewDocument();
		
	}
}
void CPDE_PrinterMgrImpl::CloseFileSource()
{
	m_PDFProcess.Close();
	m_PTProcess.close();
	InitNewDocument();
}


int  CPDE_PrinterMgrImpl::DoModal()
{
	if(m_PTProcess.IsExistPrinter()==FALSE)
	{   
		CString csTip = L"Before you can perform print-related tasks such as page setup or printing a document, you need to install a printer.";
		iAmdEdt_PrintProvider::ShowMessageBox(
			csTip,
			MB_ICONEXCLAMATION|MB_OK);
		return -1;
	}
	if (m_bCommandlineCall||m_Lyti.IsInSummarizeCommentsMode())
	{
		m_pProvider = NULL;
	}
	BOOL beHasPrintPermission = FALSE;
	if (m_pProvider){
		beHasPrintPermission=m_pProvider->HasPrintPermission();
	}
	else{
		beHasPrintPermission=m_PDFProcess.HasPrintPermission();
	}
	if(!beHasPrintPermission)
	{
		
		
		CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PERMISSION_RESTRICTION);
		
		CString csTitle;
		CAmdEdt_PromptDlg dlg(csTitle, csTip, NULL);
		dlg.DoModal();
		return -1;
	}
	if (m_PDFProcess.GetPDFDocument()==NULL)
	{
		return -1;
	}
	
	m_PDFProcess.DelAllPageMapItems();
	m_PDFProcess.InitAllPageMapItems();
	if(!m_bQuietMode)
	{
		if(!m_pdlg)
		{
			CWnd* pWnd = NULL;
			if (m_pProvider)
				pWnd=CWnd::FromHandle(m_pProvider->GetPrintParentHwnd());
			if (pWnd)
				m_pdlg=new CPDE_PrinterDlg(pWnd);
			else
				m_pdlg=new CPDE_PrinterDlg;
			
		}
		CString csPath = m_pProvider->GetFilePath();
		if (!csPath.IsEmpty()) {
			int nPos = csPath.ReverseFind(L'\\');
			m_pdlg->m_csTitle = csPath.Right(csPath.GetLength() - nPos - 1);
		}
		
		m_pdlg->Init(&m_Lyti,&m_PDFProcess,&m_PTProcess,m_pProvider);
		m_pdlg->m_bDoModal=TRUE;
		m_pdlg->m_bAutoCloseWnd = m_bAutoCloseWnd;
		return m_pdlg->DoModal();
	}
	else
	{
		if(!m_pQuietPrinter)
		{
			
			m_pQuietPrinter=new CPDE_QuietPrinter;
		}
		
		m_pQuietPrinter->Init(&m_Lyti,&m_PDFProcess,&m_PTProcess,m_pProvider);
        return m_pQuietPrinter->Print();
	}
	
	
}


void CPDE_PrinterMgrImpl::SetPrintMode(BOOL bQuietMode)
{
	m_bQuietMode=bQuietMode;
}


void CPDE_PrinterMgrImpl::SetDefaultPrint(CString  strPrinterName)
{
	m_PTProcess.SetDefaultPrinter(strPrinterName);
	
}


BOOL CPDE_PrinterMgrImpl::GetPrintCollate()
{
	return m_Lyti.GetCollate();
}


BOOL CPDE_PrinterMgrImpl::GetPrintAutoCenter()
{
	return m_Lyti.IsAutoCenter();
}


BOOL CPDE_PrinterMgrImpl::GetPrintAutoRotate()
{
	return m_Lyti.IsAutoRotate();
}


BOOL CPDE_PrinterMgrImpl::GetPrintReverse()
{
	return m_Lyti.IsPageReverse();
}


int CPDE_PrinterMgrImpl::GetPrintRotate()
{
	return m_Lyti.GetRotateMode();
}


CString    CPDE_PrinterMgrImpl::GetDefaultPrint()
{
	CString csDefPrinter= m_PTProcess.GetDefaultPrinter_PTP();
	if(csDefPrinter.IsEmpty()&&m_pProvider)
		csDefPrinter=m_pProvider->GetDefaultPrinterName(); 
	if(csDefPrinter.IsEmpty()){
		csDefPrinter=m_PTProcess.GetSysDefaultPrinter();
	}
	return  csDefPrinter;
}


void CPDE_PrinterMgrImpl::SetPrintDevMode(CString  strPrinterName,DEVMODE * pDevMode)
{
	PRINTERINFO * pPrinterInfo=NULL;
	pPrinterInfo=new PRINTERINFO;
	if (pPrinterInfo==NULL)
		return;
	pPrinterInfo->csPrinterName=strPrinterName;
    pPrinterInfo->pInfo_2=NULL;
	int info_size=pDevMode->dmSize+pDevMode->dmDriverExtra;
	pPrinterInfo->pDevMode=(DEVMODE*)new BYTE[info_size];	
	memcpy(pPrinterInfo->pDevMode,	pDevMode,sizeof(BYTE)*info_size);	
	m_PTProcess.m_lpPredefinePrinterInfo.Add(pPrinterInfo,(CString)pPrinterInfo->csPrinterName);
}

void CPDE_PrinterMgrImpl::SetPrintRange(int nRangeMode,int nFrom,int nTo)
{
	int i = 0;
	switch(nRangeMode) 
	{
	case PRINT_RANGE_CURRENT_VIEW:
	case PRINT_RANGE_CURRENT_PAGE:
		if(m_pProvider)
		{
			m_Lyti.SetRangeMode(nRangeMode);
			CReader_PTPage* pPTPage = m_Lyti.NewPTPage(m_pProvider->GetCurrentPageIndex());
			if(pPTPage) 
				pPTPage->m_bPVVisible=TRUE;
			m_Lyti.SetPaperIndex(0);
			m_Lyti.SetPageIndex(0);
		}
		break;
	case PRINT_RANGE_ALL:
	case PRINT_RANGE_SELECTED_PDF:
		m_Lyti.SetRangeMode(nRangeMode);
		for(i=0; i<m_Lyti.GetPageCount(); i++)
		{
			CReader_PTPage* pPTPage = m_Lyti.NewPTPage(i);
			if(pPTPage) 
				pPTPage->m_bPVVisible=TRUE;	
		}
		m_Lyti.SetPaperIndex(0);
		m_Lyti.SetPageIndex(0);
		break;
	case PRINT_RANGE_PAGES:
	{	
		ASSERT(nFrom>=0 && nFrom<=m_Lyti.GetPageCount()-1 && nTo>=0 && nTo<=m_Lyti.GetPageCount()-1);		
		m_Lyti.SetRangeMode(nRangeMode);
		int nPage = nFrom - 1;
		for(i=0; i<nTo-nFrom+1; i++)
		{
			CReader_PTPage* pPTPage = m_Lyti.NewPTPage(i);
			if(pPTPage) 
			{
				pPTPage->m_nPageIndex = nPage;
				pPTPage->m_bPVVisible=FALSE;
				nPage++;
			}
		}
		m_Lyti.SetPaperIndex(0);
		m_Lyti.SetPageIndex(0);
		break;
	}
	default:
		break;
	}
	
}

void CPDE_PrinterMgrImpl::GetPrintRange(int &nRangeMode, int &nFrom, int &nTo)
{
	nRangeMode=m_Lyti.GetRangeMode();
	if(m_Lyti.m_PageList.GetSize()==0)
	{
		nFrom = 0;
		nTo = 0;
		return;
	}
	switch(nRangeMode) 
	{
		case PRINT_RANGE_CURRENT_VIEW:
		case PRINT_RANGE_CURRENT_PAGE:
		{
			CReader_PTPage* pPage = NULL;
			pPage = m_Lyti.m_PageList.GetAt(0);
			ASSERT(pPage);
			if (pPage)
				nFrom = pPage->m_nPageIndex+1;
			nTo = nFrom+1;
			break;
		}
		case PRINT_RANGE_ALL:
		case PRINT_RANGE_SELECTED_PDF:
		{			
			CReader_PTPage* pPage = NULL;
			pPage = m_Lyti.m_PageList.GetAt(0);
			ASSERT(pPage);
			if (pPage )
				nFrom = pPage->m_nPageIndex+1;
			pPage = m_Lyti.m_PageList.GetAt(m_Lyti.m_PageList.GetSize()-1);
			ASSERT(pPage);
			if (pPage )
				nTo = pPage->m_nPageIndex+1;
			break;
		}
		case PRINT_RANGE_PAGES:
		{
			nFrom = 0;
			nTo = 0;
			break;
		}
		default:
			break;
	}
}
void CPDE_PrinterMgrImpl::SetPrintSubset(int nSubsetMode)
{
	ASSERT(nSubsetMode>=0 && nSubsetMode<=2);
	m_Lyti.SetPaperIndex(0);
	m_Lyti.SetPageIndex(0);
	m_Lyti.SetSubsetMode(nSubsetMode);
}
int  CPDE_PrinterMgrImpl::GetPrintSubset()
{
    return m_Lyti.GetSubsetMode();
}
void CPDE_PrinterMgrImpl::SetPrintScale(int nZoomToMode,float flScale)
{
	m_Lyti.SetScaleType(nZoomToMode);
	m_Lyti.SetLayoutScale(flScale);
}
void CPDE_PrinterMgrImpl::GetPrintScale          (int &nZoomToMode,float &flScale)
{
	nZoomToMode=m_Lyti.GetZoomMode();
	flScale=(float)m_Lyti.GetLayoutScale();
}
void CPDE_PrinterMgrImpl::SetPrintArrange        (int nArrangeMode)
{   
	ASSERT(nArrangeMode>=0&&nArrangeMode<=1);
	m_Lyti.SetDispMode(nArrangeMode);
}
int  CPDE_PrinterMgrImpl::GetPrintArrange        ()
{
	return m_Lyti.GetDispMode();
}
void CPDE_PrinterMgrImpl::SetPrintRotate         (int nRotateMode)
{   
	ASSERT(nRotateMode>=0&&nRotateMode<=2);
	m_Lyti.SetRotateMode(nRotateMode);	
	m_Lyti.SetRotatePos(this->m_Lyti.CalcPageRotatePos(m_Lyti.GetRotatePos(),nRotateMode));
}
void CPDE_PrinterMgrImpl::SetPrintPrintWhat      (int nPrintWhatMode)
{
	ASSERT(nPrintWhatMode>=0&&nPrintWhatMode<=1);
	m_Lyti.SetPrintWhatMode(nPrintWhatMode);
}
void CPDE_PrinterMgrImpl::SetPrintPageOrder      (int nOrderMode)
{
	ASSERT(nOrderMode>=0&&nOrderMode<=3);
	m_Lyti.SetOrderMode(nOrderMode);
}
void CPDE_PrinterMgrImpl::SetPrintPagesPerSheet(int nPerSheetMode,int nHorzs,int nVerts)
{
	m_Lyti.IsInitPagesPerSheet=TRUE;
	m_Lyti.SetPagesPerSheetMode(nPerSheetMode);
	m_Lyti.SetHorzFacingCount(nHorzs);
	m_Lyti.SetVertFacingCount(nVerts);
}
void CPDE_PrinterMgrImpl::GetPrintPagesPerSheet  (int &nHorzs,int &nVerts)
{
	nHorzs=m_Lyti.GetHorzFacingCount();
	nVerts=m_Lyti.GetVertFacingCount();
}
void CPDE_PrinterMgrImpl::SetPrintCopies         (unsigned int nCopies)
{ 
	m_Lyti.IsInitCopy=TRUE;
	m_Lyti.SetCopy(nCopies);
}
unsigned int CPDE_PrinterMgrImpl::GetPrintCopies ()
{
	return m_Lyti.GetCopy();
}
void CPDE_PrinterMgrImpl::SetPrintMargins (float flMargins)
{ 
	m_Lyti.SetMargin(flMargins);
	
}
void CPDE_PrinterMgrImpl::SetPrintReverse (BOOL bReverse)
{
	
	m_Lyti.SetPageReverse(bReverse);
	m_Lyti.SetPaperIndex(0);
	m_Lyti.SetPageIndex(0);
}
void CPDE_PrinterMgrImpl::SetPrintCollate        (BOOL bCollate)
{
	m_Lyti.IsInitCollate=TRUE;
	m_Lyti.SetCollate(bCollate);
}
void CPDE_PrinterMgrImpl::SetPrintAutoRotate     (BOOL bAutoRotate)
{
	m_Lyti.SetAutoRotate(bAutoRotate);
}
void CPDE_PrinterMgrImpl::SetPrintAutoCenter     (BOOL bAutoCenter)
{
	m_Lyti.SetAutoCenter(bAutoCenter);
}

void CPDE_PrinterMgrImpl::SetPrintGray(BOOL bGray)
{
	m_Lyti.SetPrintGray(bGray);
}

void CPDE_PrinterMgrImpl::SetPrintPageBorder     (BOOL bBorder)
{
	m_Lyti.SetDrawPageBorder(bBorder);
}

BOOL CPDE_PrinterMgrImpl::GetPrintPageBorder     ()
{
	return m_Lyti.IsDrawPageBorder();
}

void CPDE_PrinterMgrImpl::SetPrintPreview        (BOOL bPreview)
{
	
}
void CPDE_PrinterMgrImpl::SetPaperSize        (long papersize)
{     
	m_PTProcess.m_bSetpaperSize=TRUE;
	m_PTProcess.m_papersize=papersize;
}
void CPDE_PrinterMgrImpl::EnablePrintAnnot    (BOOL bEnable)
{
	m_Lyti.EnablePrintAnnot(bEnable);
}

void CPDE_PrinterMgrImpl::SetRangeMode(int nRangeMode)
{
	m_Lyti.SetRangeMode(nRangeMode);
}























int CPDE_PrinterMgrImpl::GetRangeMode()
{
	return m_Lyti.GetRangeMode();
}

BOOL CPDE_PrinterMgrImpl::GetPrintGray()
{
	return	m_Lyti.IsPrintGray();
}

void CPDE_PrinterMgrImpl::SetPrintPageArray(CWordArray& PageArray)	
{
	m_Lyti.SetRangeMode(3);			
	int nCount = PageArray.GetSize();
	if(nCount<=0)
		return;
	m_Lyti.ClearPageList(m_Lyti.m_PageList);
	for(int i=0; i<nCount; i++)
	{
		CReader_PTPage* pPTPage = m_Lyti.NewPTPage(i);
		if(pPTPage) 
		{
			pPTPage->m_nPageIndex = PageArray.GetAt(i);
			pPTPage->m_bPVVisible = TRUE;
			pPTPage->m_bPTVisible = TRUE;
		}
	}
}

void CPDE_PrinterMgrImpl::GetPrintPageArray(CWordArray& PageArray)	
{
	int nCount = m_Lyti.m_PageList.GetSize();
	if(nCount<=0)
		return;
	for(int i=0; i<nCount; i++)
	{
		CReader_PTPage* pPage = NULL;
		pPage = m_Lyti.m_PageList.GetAt(i);
		ASSERT(pPage);
		if(pPage&&pPage->m_bPTVisible)
			PageArray.Add(pPage->m_nPageIndex+1);
	}
}

void    CPDE_PrinterMgrImpl::EnumPrinterName(CStringArray& arrPrintName)
{
	m_PTProcess.EnumPrinterInfo();
	int nCount = m_PTProcess.m_lpPrinterInfo.GetCount();
	for(int i=0; i<nCount; i++)
	{
		PRINTERINFO* pPrinterInfo = NULL;
		pPrinterInfo = m_PTProcess.m_lpPrinterInfo.GetAt(i);
		if(pPrinterInfo && !pPrinterInfo->csPrinterName.IsEmpty())
		{
			arrPrintName.Add(pPrinterInfo->csPrinterName);
		}
	}
}

BOOL CPDE_PrinterMgrImpl::GetSummarizeComments()
{
	return m_Lyti.IsOpenSummarizeCommentsModeWhenQuit();
}

void	CPDE_PrinterMgrImpl::SetPrintPaperSizeByPage(BOOL bPaperSizeByPage)
{
	m_Lyti.SetPaperBySize(bPaperSizeByPage);
}
void	CPDE_PrinterMgrImpl::SetPrintAsImage(BOOL bPrintAsImage) 
{
	m_Lyti.SetPrintAsImage(bPrintAsImage);
}




void CPDE_PrinterMgrImpl::CaptureUserSettings(CPDE_PrinterPageLayout& dst) const
{
	
	dst.CopyUserSettingsFrom(m_Lyti);
}

void CPDE_PrinterMgrImpl::CapturePageOrder(CArray<int, int>& arrPageOrder) const
{
	arrPageOrder.RemoveAll();
	for (int i = 0; i < m_Lyti.m_PageList.GetSize(); i++)
	{
		CReader_PTPage* pPTPage = (CReader_PTPage*)m_Lyti.m_PageList.GetAt(i);
		if (pPTPage != NULL)
		{
			arrPageOrder.Add(pPTPage->m_nPageIndex);   
		}
	}
}

void CPDE_PrinterMgrImpl::ApplyBatchSettings(const CPDE_PrinterPageLayout& src, int nTrack,
                                             const CArray<int, int>* pPageOrder)
{
	
	
	m_Lyti.CopyUserSettingsFrom(src);

	
	
	

	if (nTrack == BATCH_TRACK_PAGES)
	{
		
		
		
		
		
		
		
		m_Lyti.SetSubsetMode(PRINT_SUBSET_ALL);
		m_Lyti.SetPageReverse(FALSE);

		m_Lyti.ClearPageList(m_Lyti.m_PageList);

		const int nTargetPages = m_Lyti.GetPageCount();
		const int nCount = (pPageOrder != NULL) ? (int)pPageOrder->GetSize() : 0;
		for (int i = 0; i < nCount; i++)
		{
			const int nPage = pPageOrder->GetAt(i);

			
			if (nPage == -1)
			{
				m_Lyti.InsertEmptyPage(m_Lyti.m_PageList.GetSize());
				continue;
			}

			
			
			if (nPage < 0 || nPage >= nTargetPages)
			{
				continue;
			}

			CReader_PTPage* pNew = m_Lyti.NewPTPage(nPage);
			if (pNew != NULL)
			{
				pNew->m_bPVVisible = TRUE;
			}
		}

		m_Lyti.SetPaperIndex(0);
		m_Lyti.SetPageIndex(0);
		return;
	}

	
	
	
	
	int nMode = m_Lyti.GetRangeMode();

	if (nMode == PRINT_RANGE_PAGES)
	{
		
		
		nMode = PRINT_RANGE_ALL;
	}
	if ((nMode == PRINT_RANGE_CURRENT_PAGE || nMode == PRINT_RANGE_CURRENT_VIEW)
	    && m_pProvider == NULL)
	{
		
		nMode = PRINT_RANGE_ALL;
	}

	
	
	SetPrintRange(nMode);
}
