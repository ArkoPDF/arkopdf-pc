#include "pch.h"
#include "pdfprint.h"
#include "ptprocess.h"

#include <WinSpool.h>
#include <algorithm>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif




BOOL GetJobs(HANDLE hPrinter,       
			 JOB_INFO_2 **ppJobInfo,  
			 int *pcJobs,  
			 DWORD *pStatus);   

BOOL IsPrinterError(HANDLE hPrinter);


CReader_PTProcess::CReader_PTProcess()
{
	
	m_pAllPrinterInfo=NULL;
	m_pReader_PrintProvider=NULL;
	m_bSetpaperSize=FALSE;
	m_lpPrinterInfo.ReleaseAll();
}

CReader_PTProcess::~CReader_PTProcess(){

	ReleaseAllPrinterInfo();	
	delete []m_pAllPrinterInfo;
	m_pAllPrinterInfo=NULL;
	m_DC.DeleteDC();
}

void CReader_PTProcess::close()
{
	m_pReader_PrintProvider = NULL;
}

void CReader_PTProcess::ReleaseAllPrinterInfo(){

	DWORD dwCount=m_lpPrinterInfo.GetCount();
    for(DWORD dw=0;dw<dwCount;dw++){
		PRINTERINFO * pPrinterInfo=m_lpPrinterInfo.GetAt(dw);
		if(pPrinterInfo){
			if(pPrinterInfo->pDevMode){
		    	delete []pPrinterInfo->pDevMode;			
			}			
		}
	} 
	m_lpPrinterInfo.ReleaseAll();
}


 BOOL GetJobs(HANDLE hPrinter,       
     JOB_INFO_2 **ppJobInfo,  
     int *pcJobs,  
     DWORD *pStatus)       
{ 
     
		DWORD cByteNeeded, 
		nReturned, 
		cByteUsed; 
		JOB_INFO_2 *pJobStorage = NULL; 
		PRINTER_INFO_2 *pPrinterInfo = NULL; 
		 
		if (!GetPrinter(hPrinter, 2, NULL, 0, &cByteNeeded)) 	{ 
			if (GetLastError() != ERROR_INSUFFICIENT_BUFFER) 
			return FALSE; 
		} 

		pPrinterInfo = (PRINTER_INFO_2 *)malloc(cByteNeeded); 
		if (!(pPrinterInfo)) 
		 
		return FALSE; 

		 
		if (!GetPrinter(hPrinter, 	2, (unsigned char*)(LPSTR)pPrinterInfo, 	cByteNeeded, 	&cByteUsed))	{ 
		 
		free(pPrinterInfo); 
		pPrinterInfo = NULL; 
		return FALSE; 
		} 

		 
		if (!EnumJobs(hPrinter, 0, 	pPrinterInfo->cJobs, 2, NULL, 0, 
		(LPDWORD)&cByteNeeded, 	(LPDWORD)&nReturned)) 	{ 
			if (GetLastError() != ERROR_INSUFFICIENT_BUFFER) 	{ 
			free(pPrinterInfo); 
			pPrinterInfo = NULL; 
			return FALSE; 
			} 
		} 

		pJobStorage = (JOB_INFO_2 *)malloc(cByteNeeded); 
		if (!pJobStorage) { 
		 
		free(pPrinterInfo); 
		pPrinterInfo = NULL; 
		return FALSE; 
		} 
		ZeroMemory(pJobStorage, cByteNeeded); 
		 
		if (!EnumJobs(hPrinter, 0, 	pPrinterInfo->cJobs, 2, (LPBYTE)pJobStorage, cByteNeeded, 
		     (LPDWORD)&cByteUsed, (LPDWORD)&nReturned)) 	{ 
			free(pPrinterInfo); 
			free(pJobStorage); 
			pJobStorage = NULL; 
			pPrinterInfo = NULL; 
			return FALSE; 
		} 
		

 
		*pcJobs = nReturned; 
		*pStatus = pPrinterInfo->Status; 
		*ppJobInfo = pJobStorage; 
		free(pPrinterInfo); 
		return TRUE; 
     
} 
     
BOOL IsPrinterError(HANDLE hPrinter) 
{ 
     
     JOB_INFO_2 *pJobs; 
     int cJobs, 
     i; 
     DWORD dwPrinterStatus;      
     


 
     if (!GetJobs(hPrinter, &pJobs, &cJobs, &dwPrinterStatus)) 
     return FALSE;    
     

 
     if (dwPrinterStatus & 
     (PRINTER_STATUS_ERROR | 
     PRINTER_STATUS_PAPER_JAM | 
     PRINTER_STATUS_PAPER_OUT | 
     PRINTER_STATUS_PAPER_PROBLEM | 
     PRINTER_STATUS_OUTPUT_BIN_FULL | 
     PRINTER_STATUS_NOT_AVAILABLE | 
     PRINTER_STATUS_NO_TONER | 
     PRINTER_STATUS_OUT_OF_MEMORY | 
     PRINTER_STATUS_OFFLINE | 
     PRINTER_STATUS_DOOR_OPEN))   { 
     return TRUE; 
     } 
     
     

 
     for (i=0; i < cJobs; i++)   { 
		 if (pJobs[i].Status & JOB_STATUS_PRINTING) { 
			 





 
			 if (pJobs[i].Status &    (JOB_STATUS_ERROR |    JOB_STATUS_OFFLINE | 
			 JOB_STATUS_PAPEROUT |   JOB_STATUS_BLOCKED_DEVQ))  { 
				 return TRUE; 
			 } 
		 } 
     }      
     

 
     return FALSE; 
     
}



CString CReader_PTProcess::LoadPTStatusString(DWORD dwStringID){

	
	
	return L"";
}

CString CReader_PTProcess::GetPrinterStatus(DWORD dwStatus){	  	

	
	CString csPrinterStatus=L"";
	if(dwStatus & PRINTER_STATUS_BUSY){
		csPrinterStatus+=L",busy";
		
	}
	if(dwStatus & PRINTER_STATUS_DOOR_OPEN){
		csPrinterStatus+=L",Opened";
	}
	if(dwStatus & PRINTER_STATUS_ERROR){
		csPrinterStatus+=L",in an error state";
	}
	if(dwStatus & PRINTER_STATUS_INITIALIZING){
		csPrinterStatus+=L",initializing";
	}
	if(dwStatus&PRINTER_STATUS_IO_ACTIVE){
		csPrinterStatus+= L",in an active state";
	}
	if(dwStatus&PRINTER_STATUS_MANUAL_FEED){
		csPrinterStatus+=  L",in a manual feed state";
	}
	if(dwStatus&PRINTER_STATUS_NO_TONER){
		csPrinterStatus+=  L",out of toner";
	}
	if(dwStatus & PRINTER_STATUS_NOT_AVAILABLE){
		csPrinterStatus+=  L",not available for printing";
	}
	if(dwStatus & PRINTER_STATUS_OFFLINE){
		csPrinterStatus+=  L",offline";
	}
	if(dwStatus & PRINTER_STATUS_OUT_OF_MEMORY){
		csPrinterStatus+=  L",out of memory";
	}
	if(dwStatus&PRINTER_STATUS_OUTPUT_BIN_FULL){
		csPrinterStatus+=  L",bin is full";
	}
	if(dwStatus&PRINTER_STATUS_PAGE_PUNT){
		csPrinterStatus+=  L",cannot print the current page";
	}
	if(dwStatus&PRINTER_STATUS_PAPER_JAM){
		csPrinterStatus+=  L",paper is jammed in the printer";
	}
	if(dwStatus&PRINTER_STATUS_PAPER_OUT){
		csPrinterStatus+=  L",out of paper";
	}
	if(dwStatus&PRINTER_STATUS_PAPER_PROBLEM){
		csPrinterStatus+=  L",has a paper problem";
	}
	if(dwStatus&PRINTER_STATUS_PAUSED){
		csPrinterStatus+=  L",paused";
	}
	if(dwStatus&PRINTER_STATUS_PENDING_DELETION){
		csPrinterStatus+= L",deleting a print job";
	}
	if(dwStatus&PRINTER_STATUS_POWER_SAVE){	
		csPrinterStatus+=  L",in power save mode";
	}
	if(dwStatus&PRINTER_STATUS_PRINTING){
		csPrinterStatus+=  L",printing";
	}		
	if(dwStatus&PRINTER_STATUS_PROCESSING){
		csPrinterStatus+=  L",processing a print job";
	}
	if(dwStatus&PRINTER_STATUS_SERVER_UNKNOWN){
		csPrinterStatus+=  L",status is unknown";	
	}
	if(dwStatus&PRINTER_STATUS_TONER_LOW){	
		csPrinterStatus+=  L",low on toner";
	}
	if(dwStatus&PRINTER_STATUS_USER_INTERVENTION){
		csPrinterStatus+=  L",has an error that requires the user to do something";
	}
	if(dwStatus&PRINTER_STATUS_WAITING){
		csPrinterStatus+=  L",waiting";
	}
	if(dwStatus&PRINTER_STATUS_WARMING_UP){
		csPrinterStatus+=  L",warming up";
	}  
	if(csPrinterStatus==L"")
		 csPrinterStatus= L"ready";
	else{
		csPrinterStatus.Delete(0);
	}
    wchar_t  cHr=toupper(csPrinterStatus.GetAt(0));
	csPrinterStatus.SetAt(0,cHr);
	
	return csPrinterStatus;	
}


typedef struct PRINTER_INFO_READER {
  LPDEVMODE pDevMode;
} PRINTER_INFO_READER, *PPRINTER_INFO_READER;



BOOL   CReader_PTProcess::GetPrinterSetting(CString csPrinterName,DEVMODE& DevMode,DWORD level){

	DWORD dwVersion = GetVersion(); 
	
	DWORD dwWindowsMajorVersion=(DWORD)(LOBYTE(LOWORD(dwVersion)));
	DWORD dwWindowsMinorVersion=(DWORD)(HIBYTE(LOWORD(dwVersion)));
	
	BOOL bResult=FALSE;
	if(dwVersion < 0x80000000){
		HANDLE hPrinter=NULL;		
		if( ::OpenPrinter(csPrinterName.GetBuffer(csPrinterName.GetLength()+1),&hPrinter,NULL)) {		
			DWORD dwPiNeeded=0;
			::GetPrinter(hPrinter,level,0,0,&dwPiNeeded);
			if(dwPiNeeded >4){
				PRINTER_INFO_READER* pi9 = (PRINTER_INFO_READER*)GlobalAlloc(GPTR, dwPiNeeded);
				if(pi9){												
					if (::GetPrinter(hPrinter,level,(LPBYTE)pi9,dwPiNeeded,&dwPiNeeded)){						
						memcpy(&DevMode,pi9->pDevMode,sizeof(DEVMODE));				
						bResult=TRUE;
					}
					GlobalFree(pi9);						
				}			
			}		
			::ClosePrinter(hPrinter);
			csPrinterName.ReleaseBuffer();		
		}		
	}
	return bResult;

	return FALSE;
}

BOOL   CReader_PTProcess::GetPrinterSetting(CString csPrinterName,DEVMODE& DevMode){	
	









	if(!this->GetPrinterSetting(csPrinterName,DevMode,9)){
		if(this->GetPrinterSetting(csPrinterName,DevMode,8)){
			return TRUE;
		}		
		return FALSE;
	}
	return TRUE;
}



BOOL   CReader_PTProcess::GetPrinterSettingEx(CString csPrinterName,DEVMODE *&  pDevMode,DWORD level){

	
















	
	DWORD dwVersion = GetVersion(); 
	
	DWORD dwWindowsMajorVersion=(DWORD)(LOBYTE(LOWORD(dwVersion)));
	DWORD dwWindowsMinorVersion=(DWORD)(HIBYTE(LOWORD(dwVersion)));
	
	
	
	
	
	
	
	
	BOOL bResult=FALSE;
	if(dwVersion < 0x80000000){
		HANDLE hPrinter=NULL;
		
		
		
		
		
		
					
		if( ::OpenPrinter(csPrinterName.GetBuffer(csPrinterName.GetLength()+1),&hPrinter,NULL)) {		
			DWORD dwPiNeeded=0;
			::GetPrinter(hPrinter,level,0,0,&dwPiNeeded);
			if(dwPiNeeded >8){
				PRINTER_INFO_READER* pi9 = (PRINTER_INFO_READER*)GlobalAlloc(GPTR, dwPiNeeded);
				if(pi9){												
					if (::GetPrinter(hPrinter,level,(LPBYTE)pi9,dwPiNeeded,&dwPiNeeded)){
						int info_size=pi9->pDevMode->dmSize+pi9->pDevMode->dmDriverExtra;
						pDevMode=(DEVMODE*)new BYTE[info_size];												
						memcpy(pDevMode,	pi9->pDevMode,sizeof(BYTE)*info_size);
						bResult=TRUE;		
					
					}					
					GlobalFree(pi9);						
				}			
			}		
			::ClosePrinter(hPrinter);
			csPrinterName.ReleaseBuffer();	
		}		
	}
	return bResult;

	return FALSE;
}
BOOL  CReader_PTProcess::GetPrinterSettingEx(CString csPrinterDriver,CString csPrinterName,DEVMODE *&  pDevMode)
{
	
	if (!csPrinterDriver.CompareNoCase(L"VivPDF Printer Driver")
		||!csPrinterDriver.CompareNoCase(L"Doorixit Reader PDF Printer Driver")){
			HANDLE hPrinter=NULL;
			LPWSTR lpWstr=csPrinterName.GetBuffer(csPrinterName.GetLength());
			if( ::OpenPrinter(lpWstr,&hPrinter,NULL)) {	
				long lnSize=DocumentProperties(NULL,hPrinter,lpWstr,NULL,NULL,0);		
				pDevMode = (DEVMODE *) new BYTE[lnSize];
				pDevMode->dmSize=(unsigned short)lnSize;

				lnSize=DocumentProperties(NULL,hPrinter,lpWstr,pDevMode,NULL,DM_OUT_BUFFER );	
				::ClosePrinter(hPrinter);	
				csPrinterName.ReleaseBuffer();
				if (lnSize==IDOK) return TRUE;
				
				if (pDevMode){
					delete pDevMode;
					pDevMode = NULL;
				}
			}
			else
				csPrinterName.ReleaseBuffer();
	}

	if(!this->GetPrinterSettingEx(csPrinterName,pDevMode,9)){
		if(this->GetPrinterSettingEx(csPrinterName,pDevMode,8)){
			return TRUE;
		}		
		return FALSE;
	}
	return TRUE;
}
	

BOOL CReader_PTProcess::IsExistPrinter()
{
	DWORD cbNeeded = 0, dwPrinters=0;
	
	EnumPrinters(PRINTER_ENUM_LOCAL|PRINTER_ENUM_CONNECTIONS, NULL, 
		1, NULL, 0, &cbNeeded, &dwPrinters);
	BYTE * pAllPrinterInfo = new BYTE[cbNeeded];	
	
	BOOL bResult=EnumPrinters(PRINTER_ENUM_LOCAL|PRINTER_ENUM_CONNECTIONS, NULL, 
		1, pAllPrinterInfo, cbNeeded, &cbNeeded, &dwPrinters);
	delete []pAllPrinterInfo;
	if(!bResult) return FALSE;
	if(dwPrinters<=0) return FALSE;		
	return TRUE;
}

BOOL CReader_PTProcess::EnumPrinterInfo()
{	
	
	
	
    
	
	this->ReleaseAllPrinterInfo();


	
	
	
    
	
	DWORD cbNeeded = 0, dwPrinters=0;
	
	EnumPrinters(PRINTER_ENUM_LOCAL|PRINTER_ENUM_CONNECTIONS, NULL, 
		2, NULL, 0, &cbNeeded, &dwPrinters);

	if(m_pAllPrinterInfo) {
		delete []m_pAllPrinterInfo;
	}
	m_pAllPrinterInfo = new BYTE[cbNeeded];
	
	
	BOOL bResult=EnumPrinters(PRINTER_ENUM_LOCAL|PRINTER_ENUM_CONNECTIONS, NULL, 
		2, m_pAllPrinterInfo, cbNeeded, &cbNeeded, &dwPrinters);
	if(!bResult) return FALSE;
	if(dwPrinters<=0) return FALSE;	

	
	
	
    
	
    

	
	
	
	
    
	
	
	for(DWORD dw=0;dw<dwPrinters;dw++)
	{	
		
		PRINTERINFO * pPrinterInfo=new PRINTERINFO;
		
		PRINTER_INFO_2* allPter = (PRINTER_INFO_2*)m_pAllPrinterInfo;
		PRINTER_INFO_2* prt=&allPter[dw];
		if(allPter && prt){
			
			  pPrinterInfo->csPrinterName=prt->pPrinterName;
			
			

			
			
			pPrinterInfo->pInfo_2=&allPter[dw];	

			pPrinterInfo->pDevMode = NULL;
			
			pPrinterInfo->nDmOrientation = 0;

			pPrinterInfo->bPCLOptimization = FALSE;
			
			if(!pPrinterInfo->csPrinterName.IsEmpty())
				this->m_lpPrinterInfo.Add(pPrinterInfo,(CString)pPrinterInfo->csPrinterName);		
		}
		
	}	

	return bResult;
}

void CReader_PTProcess::GetAllPrinterName(CStringArray& csArPrinterName)
{
    
	DWORD  dwCount=this->m_lpPrinterInfo.GetCount();
	for(DWORD dw=0;dw<dwCount;dw++)
	{
		PRINTERINFO * pPrinterInfo=this->m_lpPrinterInfo.GetAt(dw);
		if(pPrinterInfo)
		   csArPrinterName.Add(pPrinterInfo->csPrinterName);
	}	
	return;
}

CString CReader_PTProcess::GetSysDefaultPrinter()
{
	wchar_t buffer[512]={0};
	DWORD dSize = 512;
	GetDefaultPrinter(buffer,&dSize);
	return ChangeCasePrinter(buffer);
}


PRINTER_INFO_2 *CReader_PTProcess::GetPrinterInfo_2(CString csPrinterName){

	if(csPrinterName.IsEmpty()) return NULL;
	PRINTERINFO* pPrinterInfo=this->LookupPrinterInfo(csPrinterName);
	if(pPrinterInfo){
			return pPrinterInfo->pInfo_2;
	}
	return NULL;	
}


PRINTERINFO* CReader_PTProcess::LookupPrinterInfo(CString csPrinterName)
{
	if(csPrinterName.IsEmpty()) return NULL;
    PRINTERINFO* pPrinterInfo=this->m_lpPrinterInfo.Lookup((CString)csPrinterName);
	return pPrinterInfo;
}


CString CReader_PTProcess::GetPrinterStatus(CString csPrinterName){

	if(csPrinterName.IsEmpty()) return L"";
	PRINTER_INFO_2 *pInfo=this->GetPrinterInfo_2(csPrinterName);
	if(!pInfo) return L"";
	CString csStatus=L"";
	csStatus=this->GetPrinterStatus(pInfo->Status);
	return csStatus;	
}

CString CReader_PTProcess::GetPrinterType(CString csPrinterName)
{
	if(csPrinterName.IsEmpty()) return L"";	
	PRINTER_INFO_2 *pInfo=this->GetPrinterInfo_2(csPrinterName);
	if(!pInfo) return L"";
	return pInfo->pDriverName;    
}
CDC * CReader_PTProcess::GetPrinterDC(CString csPrinterName, int nDEVMODEType, int nDefaultSource)
{
	if(m_DC.m_hDC!=NULL)
		m_DC.DeleteDC();
	
	if(csPrinterName.IsEmpty())
	{
		if (m_pReader_PrintProvider)
		{
			CString strWarn = L"The printer name is invalid.Please re-install it.";
			iAmdEdt_PrintProvider::ShowMessageBox(strWarn,MB_OK);
			
		}
		return NULL;
	}
	PRINTERINFO * pPrinterInfo=this->LookupPrinterInfo(csPrinterName);
	if(!pPrinterInfo)
	{
		if (m_pReader_PrintProvider)
		{
			CString strWarn = L"Could not get the information of printer.";
			iAmdEdt_PrintProvider::ShowMessageBox(strWarn,MB_OK);
			
		}
		return NULL;
	}
	if(!pPrinterInfo->pDevMode)
		SetPrinterDevMode(pPrinterInfo);

	if(nDEVMODEType!=-1)
	{
		if (pPrinterInfo->pDevMode)
			pPrinterInfo->pDevMode->dmPaperSize = nDEVMODEType;
	}
	if (nDefaultSource!=7)
	{
		if (pPrinterInfo->pDevMode)
			pPrinterInfo->pDevMode->dmDefaultSource = nDefaultSource;
	}
	if(!m_DC.CreateDC(pPrinterInfo->pInfo_2->pDriverName,
					pPrinterInfo->pInfo_2->pPrinterName,
					pPrinterInfo->pInfo_2->pPortName,
					pPrinterInfo->pDevMode))
	{

	    
		return NULL;
	}
	return &m_DC;
}


void CReader_PTProcess::SetPrinterDevMode(PRINTERINFO *pPrinterInfo)	
{	

	if(pPrinterInfo->pDevMode)
	{
		return;
	}
	ASSERT(pPrinterInfo->pInfo_2);
	if (pPrinterInfo->pInfo_2==NULL)
		return;
	DEVMODE  * pAppDevMode=NULL;

	pAppDevMode=(DEVMODE  *)iAmdEdt_PrintProvider::GetDefaultPrinterDevMode();
	

	DEVMODE * pDevMode=NULL;
	
	DEVMODE * pDvmUser=NULL;
	if(m_pReader_PrintProvider && CString((const wchar_t*)(m_pReader_PrintProvider->GetDefaultPrinterName()))==pPrinterInfo->csPrinterName && pAppDevMode){
		
		pDevMode=pAppDevMode	;
	}
	else{
		
		if(this->GetPrinterSettingEx(pPrinterInfo->pInfo_2->pDriverName,pPrinterInfo->csPrinterName ,pDvmUser)){			
			pDevMode=pDvmUser;	
		}
		else{				
			pDevMode=pPrinterInfo->pInfo_2->pDevMode;	
		}				
	}			
	if(pDevMode){
		int info_size=pDevMode->dmSize+pDevMode->dmDriverExtra;
		pPrinterInfo->pDevMode=(DEVMODE*)new BYTE[info_size];	
		memcpy(pPrinterInfo->pDevMode,	pDevMode,sizeof(BYTE)*info_size);	

		if(pAppDevMode && m_pReader_PrintProvider && CString((const wchar_t*)(m_pReader_PrintProvider->GetDefaultPrinterName()))==pPrinterInfo->csPrinterName){
						
			pPrinterInfo->pDevMode->dmOrientation   =pAppDevMode->dmOrientation;            
			pPrinterInfo->pDevMode->dmDefaultSource =pAppDevMode->dmDefaultSource ;         
			pPrinterInfo->pDevMode->dmPaperSize     =pAppDevMode->dmPaperSize;              
			memcpy(pPrinterInfo->pDevMode->dmFormName,pAppDevMode->dmFormName,CCHFORMNAME) ;
		}	
		
		pPrinterInfo->nDmOrientation = pPrinterInfo->pDevMode->dmOrientation;
	}
	else{
		pPrinterInfo->pDevMode=NULL;			
	}
	if(pDvmUser)
		delete pDvmUser;

	if (pAppDevMode)
		GlobalUnlock(pAppDevMode);
}


BOOL CReader_PTProcess::IsVirtualPrinter(PRINTERINFO *pPrinterInfo)	
{
	if(pPrinterInfo->pDevMode==NULL || pPrinterInfo->pInfo_2 ==NULL)
	{
		return FALSE;
	}
	CString strPrinterName = pPrinterInfo->csPrinterName;
	CString strPortName = pPrinterInfo ->pInfo_2->pPortName;
	if(!(pPrinterInfo->pDevMode->dmCopies & DM_COPIES) && strPortName.Find(L"USB")==-1 
			&& strPortName.Find(L"COM")==-1 && strPortName.Find(L"LPT")==-1)
	{
		return TRUE;
	}
	
	return FALSE;
}

int CReader_PTProcess::GetPSLevel1(HDC hDC)
{
		return 0;

}

CString CReader_PTProcess::LoadString( int id )
{
	
	return L"";
}



CString CReader_PTProcess::ChangeCasePrinter(CString csPrinter)
{
	CString wsDefaultPrinterf = csPrinter;
	csPrinter.MakeLower();

	DWORD  dwCount=this->m_lpPrinterInfo.GetCount();
	for(DWORD dw=0;dw<dwCount;dw++){
		PRINTERINFO * pPrinterInfo=this->m_lpPrinterInfo.GetAt(dw);
		if(pPrinterInfo){
			CString  wsTemp = pPrinterInfo->csPrinterName;
			wsTemp.MakeLower();
			if (wsTemp==csPrinter){
				wsDefaultPrinterf = pPrinterInfo->csPrinterName;
				break;
			}
		}
	}	
	return wsDefaultPrinterf;
}

void CReader_PTProcess::GetPCLOptimizationFlag(PRINTERINFO * pPrinterInfo)
{
	
}






















