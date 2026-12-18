


#include "pch.h"
#include "pdfprint.h"
#include "process.h"
#include "dlgpassword.h"

#include "printmgrex.h"
#include "../resource.h"





CPDE_PrinterProcesser::CPDE_PrinterProcesser()
{   
	m_pPringMgr = NULL;
	m_pProvider = NULL;
	Init();
	
} 

CPDE_PrinterProcesser::~CPDE_PrinterProcesser()
{   
	if (m_pPDFDocument)
	{
		iAmdEdt_PrintProvider pReader_PrintProvider;
		pReader_PrintProvider.ClearAPStreamRefCount(m_pPDFDocument);
	}
	
	Close();
	
}

void CPDE_PrinterProcesser::DelAllPageMapItems()
{
	UINT index = 0;
	LPPREVIEWINFO lpPrevInfo;
	POSITION ps = m_pageMap.GetStartPosition ( );
	while ( ps )
	{
		m_pageMap.GetNextAssoc(ps, index, lpPrevInfo);
		if ( NULL != lpPrevInfo )
		{   
			if(lpPrevInfo->pPage)
			{
				IPDF_Page* pPage = lpPrevInfo->pPage;
				pPage->Release();
			}	
			if (lpPrevInfo->pAnnotList) {
				lpPrevInfo->pAnnotList->Release();
			}
				
			delete lpPrevInfo;
		
		}
	}
		
	m_pageMap.RemoveAll();
	
}
void CPDE_PrinterProcesser::Init()
{
	m_pPDFDocument       =NULL;  
	m_szPDFFile          =L"";          
	m_nPageCount      =0;
	m_pPDFDocument    =NULL;      
	m_pAllPageHeight  =NULL;
	m_pAllPageWidth   =NULL;
	m_pProvider       = NULL;
	m_pCurHandler	= NULL;
	m_pAllPagePaperSize = NULL;
	
}
void CPDE_PrinterProcesser::SetPrintProvider(iAmdEdt_PrintProvider * pProvider)
{
	m_pProvider = pProvider;
}
void CPDE_PrinterProcesser::Close()
{
	DelAllPageMapItems();
	





  	if(m_pAllPageHeight) delete[] this->m_pAllPageHeight;
    if(m_pAllPageWidth)  delete[] this->m_pAllPageWidth;
	if(m_pAllPagePaperSize) delete[] this->m_pAllPagePaperSize;
	Init();
}

CString  CPDE_PrinterProcesser::LoadString(int id)
{
   
	return L"";
}

BOOL CPDE_PrinterProcesser::InitPDFDocument(CString csFile,const char* csFilePassword)
{
	if(csFile.IsEmpty()) return FALSE;	
	
	m_szPDFFile=csFile;
	m_szPDFFile = csFile;
	m_pPDFDocument = PDSDK_NewDocument();
	if (NULL == m_pPDFDocument) {
		return FALSE;
	}
	BOOL bFirst = TRUE;
	DWORD dwErrorCode = PDF_OPEN_ERROR_SUCCESS; 
	while (dwErrorCode = m_pPDFDocument->Open(csFile)) {
		switch (dwErrorCode) {
		case PDF_OPEN_ERROR_PASSWORD: {
			if (!bFirst) { 
				CString csMsg;
				csMsg = this->LoadString(IDS_PDFPARSE_ERROR_PASSWORD);
				iAmdEdt_PrintProvider::ShowMessageBox(csMsg, MB_ICONEXCLAMATION | MB_OK);
				return FALSE;
			}
			else if (m_pPringMgr&&m_pPringMgr->IsQuietMode() && !m_pPringMgr->m_csPassword.IsEmpty())
			{
				m_pPDFDocument->InputPassword(m_pPringMgr->m_csPassword);
				bFirst = FALSE;
				continue;
			}
			m_pPDFDocument->InputPassword(csFilePassword); 
			bFirst = FALSE;
			continue;
		}

		case PDF_OPEN_ERROR_FILE:
		{

			iAmdEdt_PrintProvider::ShowMessageBox(L"file error: not found or could not be opened.", MB_ICONEXCLAMATION | MB_OK);
		}
		return FALSE;
		case PDF_OPEN_ERROR_FORMAT: {

			iAmdEdt_PrintProvider::ShowMessageBox(L"Format Error: Not a PDF or corrupted.", MB_ICONEXCLAMATION | MB_OK);
		}
									return FALSE;
		case PDF_OPEN_ERROR_HANDLER: {

			iAmdEdt_PrintProvider::ShowMessageBox(L"This document is encrypted by an unsupported security handler. ", MB_ICONEXCLAMATION | MB_OK);
		}
									 return FALSE;
		default:
			return FALSE;
		}
	}
	
	this->m_pAllPageHeight=new float[this->m_nPageCount];
	this->m_pAllPageWidth =new float[this->m_nPageCount];
	this->m_pAllPagePaperSize = new int[m_nPageCount];
	for(int i=0; i<m_nPageCount; i++)
	{
		m_pAllPagePaperSize[i]=-1;		
	}
	this->EnumPageSize(this->m_pAllPageHeight,this->m_pAllPageWidth);
    InitAllPageMapItems();
	iAmdEdt_PrintProvider pReader_PrintProvider;
	pReader_PrintProvider.CollectAPStreamRefCount(m_pPDFDocument);
	return TRUE;
}

int  CPDE_PrinterProcesser::_GetPageCount()
{

	return m_pPDFDocument->GetPageCount();
	
}

void CPDE_PrinterProcesser::InitAllPageMapItems()
{
   UINT nHashTableSize = 0;
   	if ( 0 != m_nPageCount % 2 )
	{
		nHashTableSize = m_nPageCount;
	}
	else
	{
		nHashTableSize = m_nPageCount + 1;
	}
	m_pageMap.InitHashTable ( nHashTableSize );
   	for ( int i=0; i<m_nPageCount; i++ )
	{
		LPPREVIEWINFO lpPrvi = new PREVIEWINFO;
		lpPrvi->bParsed = FALSE;
		lpPrvi->pPage = NULL;
		lpPrvi->pAnnotList=NULL;
		lpPrvi->bAddedMarkup = FALSE;
		lpPrvi->bResetAppearance = FALSE;
		m_pageMap[i] = lpPrvi;
	}

}


BOOL   CPDE_PrinterProcesser::InitPDFDocument(IPDF_Document * pPDFDocument)
{
	m_pPDFDocument=pPDFDocument;
    if(!this->m_pPDFDocument) return FALSE;	

	this->m_nPageCount=_GetPageCount();
	if(m_nPageCount<=0){		
		
		iAmdEdt_PrintProvider::ShowMessageBox(L"This document is encrypted by an unsupported security handler. ",MB_ICONEXCLAMATION|MB_OK);
		return FALSE;
	}
	
	
	this->m_pAllPageHeight=new float[this->m_nPageCount];
	this->m_pAllPageWidth =new float[this->m_nPageCount];
	this->m_pAllPagePaperSize = new int[m_nPageCount];
	for(int i=0; i<m_nPageCount; i++)
	{
		m_pAllPagePaperSize[i]=-1;		
	}
	this->EnumPageSize(this->m_pAllPageHeight,this->m_pAllPageWidth);
	InitAllPageMapItems();
	iAmdEdt_PrintProvider pReader_PrintProvider;
	pReader_PrintProvider.CollectAPStreamRefCount(m_pPDFDocument);
	return TRUE;
}
BOOL    CPDE_PrinterProcesser::HasPrintPermission()
{
	if(m_pPDFDocument)
		return m_pPDFDocument->GetPermission()&USER_PERM_PRINT;
	else
		return TRUE;

}
BOOL CPDE_PrinterProcesser::IsEncrypted()
{
	return m_pPDFDocument->IsEncrypted();
}
BOOL    CPDE_PrinterProcesser::EnumPageSize(float * pPageHeight,  float * pPageWidth)
{
	int nPages = m_pPDFDocument->GetPageCount();
	m_pPDFDocument->GetPageSizeQuickly(nPages, pPageWidth, pPageHeight);
	return TRUE;
}


IPDF_Page* CPDE_PrinterProcesser::GetPage(UINT nPageIndex)
{
	iAmdEdt_PrintProvider pReader_PrintProvider;
	LPPREVIEWINFO lpPrevInfo;
	if ( m_pageMap.Lookup ( nPageIndex, lpPrevInfo ) )
	{
		if (!lpPrevInfo->bResetAppearance){
			pReader_PrintProvider.LoadPageAnnot(m_pPDFDocument,nPageIndex);
			lpPrevInfo->bResetAppearance = TRUE;
		}
		try{
			if ( NULL == lpPrevInfo->pPage )
			{
				lpPrevInfo->pPage = m_pPDFDocument->GetPage(nPageIndex);
			}
			if ( !lpPrevInfo->bParsed )
			{
				lpPrevInfo->pPage->ParseContent();
				lpPrevInfo->bParsed=TRUE;
			}
		}
		catch(...)
		{
			return NULL;
		}
		return lpPrevInfo->pPage;
	}

	return NULL;
}

void CPDE_PrinterProcesser::DeletePDFPage(UINT nPageIndex)
{
	
	{
		LPPREVIEWINFO lpPrevInfo;
		if (m_pageMap.Lookup(nPageIndex,lpPrevInfo))
		{
			if ( NULL != lpPrevInfo )
			{   
				if(lpPrevInfo->pPage)
				{
					IPDF_Page* pPage = lpPrevInfo->pPage;
					pPage->Release();
				}	
				if(lpPrevInfo->pAnnotList)
					lpPrevInfo->pAnnotList->Release();
				delete lpPrevInfo;
				lpPrevInfo = NULL;
			}
			m_pageMap.RemoveKey(nPageIndex);
		}
	}
}

IPDF_AnnotList* CPDE_PrinterProcesser::GetPageAnnotDataList(UINT nPageIndex)
{
	LPPREVIEWINFO lpPrevInfo;
	if ( m_pageMap.Lookup ( nPageIndex, lpPrevInfo ) )
	{
		if (NULL == lpPrevInfo->pPage) {
			lpPrevInfo->pPage = m_pPDFDocument->GetPage(nPageIndex);
		}
		
		if ( !lpPrevInfo->bParsed ){
			lpPrevInfo->pPage->ParseContent();
			lpPrevInfo->bParsed=TRUE;
		}
		if(NULL == lpPrevInfo->pAnnotList){
			lpPrevInfo->pAnnotList = lpPrevInfo->pPage->LoadAnnotList(); 
		}
		return lpPrevInfo->pAnnotList;
	}

	return NULL;
}

void CPDE_PrinterProcesser::ChoosePrintPaperSize(int nPageIndex,int dmPaperSize)
{
	if (m_pAllPagePaperSize) {
		m_pAllPagePaperSize[nPageIndex] = dmPaperSize;
	}
		
}
int CPDE_PrinterProcesser::	GetPrintPaperSize(int nPageIndex)
{
	if (m_pAllPagePaperSize) {
		return m_pAllPagePaperSize[nPageIndex];
	}
	else
		return 9;
}


int CPDE_PrinterProcesser::GetRotateInDoc(int page_index)
{
	if(m_pPDFDocument){
		IPDF_Page* pPage = m_pPDFDocument->GetPage(page_index);
		if(pPage){
			int nRotateInDoc = pPage->GetRotate();
			pPage->Release();
			return nRotateInDoc;
		}		
	}
	return 0;
}

void CPDE_PrinterProcesser::EnumValidePrintEventHanlder()
{
	
}



float CPDE_PrinterProcesser::GetPageHeight(int page_index) 
{ 
	if (page_index == -1){
		return 0.f;
	}
	return m_pAllPageHeight[page_index];
}


float CPDE_PrinterProcesser::GetPageWidth(int page_index)  
{ 
	if (page_index == -1){
		return 0.f;
	}
	return m_pAllPageWidth[page_index];
}
