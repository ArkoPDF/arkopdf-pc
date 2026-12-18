#include "pch.h"
#include "pdfprint.h"
#include "prt_define.h"


static double g_dbScaleSize[] = { 0.0833f, 0.125f, 0.25f, 0.3333f, 0.50f, 0.6667f, 0.75f, 1.f,
1.25f, 1.5f, 2.f, 3.f, 4.f, 6.f, 8.f, 12.f, 16.f, 32.f, 64.f };  


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


CPDE_PrinterFormat::CPDE_PrinterFormat(){


}
CPDE_PrinterFormat::~CPDE_PrinterFormat(){


}



CString CPDE_PrinterFormat::DelZero(CString csNum){

	int nLen=csNum.GetLength();	
	while (csNum.GetAt(nLen-1)=='0') { 
		csNum.Delete(nLen-1);
		nLen=csNum.GetLength();
	}		
	if(csNum.GetAt(nLen-1)=='.'){
		csNum.Delete(nLen-1);			   
	}	
	return csNum;
}


CString CPDE_PrinterFormat::DelZero(double dbNum)
{
	CString csNum;
	csNum.Format(L"%lf",dbNum);
	return DelZero(csNum);
}




void  CPDE_PrinterFormat::InitScaleComboBox(CComboBox *pComboBox,BOOL bFixedMode){
	ASSERT(pComboBox);
	if (pComboBox==NULL)
		return;
	int nCount=pComboBox->GetCount();
	
	for (int i=nCount-1;i >=0;i--){
		pComboBox->DeleteString(i);
	}	
	
	for(int i=PAGE_SCALE_COUNT-1;i>=0;i--){		
		CString csScale=this->FormatZoomScale(g_dbScaleSize[i]);
		pComboBox->AddString(csScale);
	}
	if(bFixedMode){

		pComboBox->AddString(L"-----------------");	
		pComboBox->AddString(L"Actual Size");
		pComboBox->AddString(L"Fit Page");
		pComboBox->AddString(L"Fit Width");
	} 
	return;
}



CString CPDE_PrinterFormat::FormatZoomScale(double dbScale)
{
	long a=(long)(dbScale*100000);
	long d=(long)(dbScale*10000);
	int b=a%10;
	if(b>=5){
		d+=1;	
	}		
	double c=(double)d/10000;    
	return DelZero(c*100)+L"%";
}




CString CPDE_PrinterFormat::FormatSize(double dbSize){                   
	
	long a=(long)(dbSize*100);
	long d=(long)(dbSize*10);
	int b=a%10;
	if(b>=5){
		d+=1;	
	}		
	double c=(double)d/10;    
	
	CString csSize=DelZero(c);
	
	if(csSize.Find('.')==-1)  csSize+=L".0";
	
	return csSize;
}

CString CPDE_PrinterFormat::FormatPageIndex(int nPageCount, int nPageIndex,CString csLogicaPage){

	CString csCount= L"";
	if (csLogicaPage.IsEmpty())
		csCount.Format(L"%d / %d",nPageIndex+1,nPageCount);
	else
		csCount.Format(L" (%d / %d)",nPageIndex+1,nPageCount);
	return csLogicaPage+csCount;

}

CString CPDE_PrinterFormat::FormatPageIndex(int nPageCount,int nPageIndex)
{
	
	CString str = L"Page %d of %d";
	CString csNum=L"";
	csNum.Format(str,nPageIndex+1,nPageCount);
	return csNum;
}



CString CPDE_PrinterFormat::FormatComboBox(CString csText,int nType){
	
	if(nType==COMBOBOX_TYPE_NORMAL) return L"";
	
	CString csNum=L"";
	int nCount =csText.GetLength();
	for(int i=0;i<nCount;i++){
		wchar_t a=csText.GetAt(i);		
		if(a>=48&&a<=57){
			csNum+=a;			
		}
		else if(a=='.' && i>0 && i<nCount
			&&(nType==COMBOBOX_TYPE_ZOOMTO_PAGE 
			|| nType==COMBOBOX_TYPE_ZOOMTO_DEFAUT)){
			int b=csText.GetAt(i+1);	
			if(b>=48&&b<=57){
				csNum+=a;			
			}				 
		}
		else
			break;		
	}
	if(csNum==L""){
		if(nType==COMBOBOX_TYPE_GOTO_PAGE){		
			CString csMsg=L"";		
			csMsg.Format(L"There is no page numbered '%s' in this document.",csText);
			iAmdEdt_PrintProvider::ShowMessageBox(csMsg,MB_ICONASTERISK|MB_OK);
		}
		else if(nType==COMBOBOX_TYPE_ZOOMTO_DEFAUT){			
			CString  csMin=FormatZoomScale(g_dbScaleSize[0]);
			CString  csMax=FormatZoomScale(g_dbScaleSize[PAGE_SCALE_COUNT-1]);	
			CString csMsg3=L"";
			csMsg3.Format(L"Please enter a value between %s and %s.",csMin,csMax);			
			iAmdEdt_PrintProvider::ShowMessageBox(csMsg3,MB_ICONASTERISK|MB_OK);		
		}
		else if(nType==COMBOBOX_TYPE_ZOOMTO_MAX){
			CString  csMin=FormatZoomScale(g_dbScaleSize[0]);
			CString  csMax=FormatZoomScale(g_dbScaleSize[PAGE_SCALE_COUNT-1]);			
			CString csMsg4=L"";
			csMsg4.Format(L"Please enter a value between %s and %s.",csMin,csMax);			
			iAmdEdt_PrintProvider::ShowMessageBox(csMsg4,MB_ICONASTERISK|MB_OK);				
		}
	}
	return csNum;
}

void _gPTAfxFormatMessage(){

	DWORD error=GetLastError();
	if(error>0){
		LPVOID lpMsgBuf;
		FormatMessage( FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
			NULL,error,MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), 
			(LPTSTR) &lpMsgBuf,	0,NULL );
		AfxMessageBox((LPCTSTR)lpMsgBuf,MB_OK | MB_ICONINFORMATION);				
		LocalFree( lpMsgBuf );					
	}
	return;
}

