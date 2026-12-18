#include "pch.h"
#include "internalSDK/iAmdEdt_Printer.h"
#include "Amd_PrintProvider.h"
#include "AmindPDF.h"
#include "AmindPDFView.h"
#include "pdfview.h"
#include "AmindPDFDoc.h"
#include "Printer/prt_define.h"
#include "Amd_Define.h"




int iAmdEdt_PrintProvider::GetDocUnit()
{
	return UNIT_INCH;
}

CString iAmdEdt_PrintProvider::LoadUnitString(int nUnitType)
{
	switch (nUnitType)
	{
	case UNIT_POINT:
		return L"px";
	case UNIT_INCH:
		return L"in";
	case UNIT_CM:
		return L"cm";
	case UNIT_PICA:
		return L"pica";
	case UNIT_MM:
		return L"mm";
	default:
		break;
	}
	return L"";
}

void iAmdEdt_PrintProvider::GetFormatSymbolString(LPWSTR str, BOOL bInput)
{
	
}


const DEVMODE * iAmdEdt_PrintProvider::GetDefaultPrinterDevMode()
{
	return ((CAmindPDFApp *)AfxGetApp())->GetDefaultPrinterDevMode();
}

void  iAmdEdt_PrintProvider::SetDefaultPrinterDevMode(HANDLE hDevNames, HANDLE hDevMode)
{
	AfxGetApp()->SelectPrinter(hDevNames, hDevMode);
}

BOOL	iAmdEdt_PrintProvider::IsPrintUseGraphics()
{
	return 0;
}

BOOL iAmdEdt_PrintProvider::IsUseCommentSummaryfpi(void)
{

	return TRUE;
}

BOOL   iAmdEdt_PrintProvider::InstallSkinTheme(CWnd* pWnd)
{
	return FALSE;
}

int		iAmdEdt_PrintProvider::ShowMessageBox(LPCTSTR lpszPrompt, UINT nType, CString strCaption)
{
	return 0;
}

BOOL	 iAmdEdt_PrintProvider::LoadPageAnnot(IPDF_Document* pDoc, int nPageIndex)
{
	return TRUE;
}
void iAmdEdt_PrintProvider::CollectAPStreamRefCount(IPDF_Document* pDoc)
{
}
void iAmdEdt_PrintProvider::ClearAPStreamRefCount(IPDF_Document* pDoc)
{
}



CAmdEdt_PrintProvider::CAmdEdt_PrintProvider(CAmdEdt_PDFView* pView){
	m_pView = pView;
}
CAmdEdt_PrintProvider::~CAmdEdt_PrintProvider(){}

IPDF_Document* CAmdEdt_PrintProvider::GetPDDoc()
{
	return m_pView->GetAmdEdtDoc()->GetPDDoc();
}
 CString CAmdEdt_PrintProvider::GetDefaultPrinterName(){
	 return ((CAmindPDFApp *)AfxGetApp())->GetDefaultPrinterName();
 }
 HWND CAmdEdt_PrintProvider::GetCurrentPageViewHwnd(){
	 return m_pView->GetSafeHwnd();
 }
 int CAmdEdt_PrintProvider::GetCurrentPageIndex(){
	 return m_pView->GetCurPageView();
 }
 PDSDK_FloatRect CAmdEdt_PrintProvider::GetPageVisibleRect(int page_index){
	 return m_pView->GetVisiblePDFRect(page_index);
 }
 BOOL CAmdEdt_PrintProvider::IsSnapShot(){ return FALSE; }
 CString  CAmdEdt_PrintProvider::GetFilePath(){
	return m_pView->GetAmdEdtDoc()->GetPathName();
 }
 int CAmdEdt_PrintProvider::GetDispMode(){
	 int nFacings = 0;
	 return m_pView->GetLayoutShowMode(nFacings);
 }
 int CAmdEdt_PrintProvider::GetViewRotate(){
	 return m_pView->GetRotate();
 }
 BOOL CAmdEdt_PrintProvider::GetSnapShotInfo(PDSDK_FloatRect& rcRect, int& nPageIndex){
	 return FALSE;
 }
 int CAmdEdt_PrintProvider::GetICommentsAnnotCount(int nPageIndex) { return 0; }
 void CAmdEdt_PrintProvider::ReleaseAnnotPopupImage(){}

 void CAmdEdt_PrintProvider::OnBeforeDocumentPrint(){}
 void CAmdEdt_PrintProvider::OnAfterDocumentPrint(){}
	

 int CAmdEdt_PrintProvider::GetDocumentType() { return 0; }
 BOOL CAmdEdt_PrintProvider::HasPDFView(){
	 return m_pView != NULL;
 }
 BOOL CAmdEdt_PrintProvider::LoadPageAnnot(IPDF_Document* pDoc, int nPageIndex){
	 return FALSE;
 }
 void CAmdEdt_PrintProvider::CollectAPStreamRefCount(IPDF_Document* pDoc){}
 void CAmdEdt_PrintProvider::ClearAPStreamRefCount(IPDF_Document* pDoc){}
 CString CAmdEdt_PrintProvider::GetLabel(int nPage) { return L""; }
 int CAmdEdt_PrintProvider::GetPageIndexByLabel(CString csPageLabel) { return -1; }
 BOOL CAmdEdt_PrintProvider::IsUseLogicalLabel() { return FALSE; }
 HWND CAmdEdt_PrintProvider::GetPrintParentHwnd(){
	 return AfxGetMainWnd()->GetSafeHwnd();
 }
 BOOL CAmdEdt_PrintProvider::HasPrintPermission(){
	 unsigned int per = m_pView->GetAmdEdtDoc()->GetPDDoc()->GetPermission();
	 return ((per & USER_PERM_PRINT) == USER_PERM_PRINT);
 }
 int CAmdEdt_PrintProvider::GetFormFieldType(IPDF_Document* pDoc, int nPageIndex, IPDF_Annot* pAnnot){
	 return -1;
 }