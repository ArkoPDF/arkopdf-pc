

#include "pch.h"
#include "pdfprint.h"
#include <math.h>
#include "dlgprinter.h"
#include "process.h"
#include "../resource.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif







CPDE_PrinterProgressCtrl::CPDE_PrinterProgressCtrl(CPDE_PrinterBasePrinter  *    pPrinter, CWnd* pParent )

: CDialogEx(CPDE_PrinterProgressCtrl::IDD, pParent)
{


	
	
	this->m_pPrinter = pPrinter;
	this->m_pPrinter->m_pProgressEvent = this;
	this->m_pPrintThread = NULL;
	m_csWindowText.Empty();
}

CPDE_PrinterProgressCtrl::~CPDE_PrinterProgressCtrl()
{


}

void CPDE_PrinterProgressCtrl::DoDataExchange(CDataExchange* pDX)
{

	
	DDX_Control(pDX, IDC_PRT_PRGS_STATIC_PROMPT, m_stcOutput);
	DDX_Control(pDX, IDC_PRT_PRGS_PROGRESS, m_PrintProgressCtrl);
	
}


BEGIN_MESSAGE_MAP(CPDE_PrinterProgressCtrl, CDialogEx)
	
	
	ON_MESSAGE(WM_PRINT_PROGRESS, &CPDE_PrinterProgressCtrl::OnUserMsg_Print_Progress)
	ON_MESSAGE(WM_PRINT_PROGRESS_FLATTENING, &CPDE_PrinterProgressCtrl::OnUserMsg_Print_Progress_Flattening)
	ON_MESSAGE(WM_PRINT_PROGRESS_STARTPRINT, &CPDE_PrinterProgressCtrl::OnUserMsg_Print_Progress_StartPrint)
	ON_MESSAGE(WM_PRINT_END, &CPDE_PrinterProgressCtrl::OnUserMsg_Print_End)
	ON_MESSAGE(WM_PRINT_PROGRESS_MARK, &CPDE_PrinterProgressCtrl::OnUserMsg_Print_Mark)
END_MESSAGE_MAP()




BOOL CPDE_PrinterProgressCtrl::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	

	GetWindowText(m_csWindowText);
	m_pPrintThread = AfxBeginThread(CPDE_PrinterBasePrinter::PrintPDFTreadProc, m_pPrinter); 

	












	
	return TRUE;  
	
}
long CPDE_PrinterProgressCtrl::OnUserMsg_Print_Progress_StartPrint(WPARAM wParam, LPARAM lParam)
{

	return 0;
}

void  CPDE_PrinterProgressCtrl::OnPrintProgress(int nIndex, int nCount)
{
	PostMessage(WM_PRINT_PROGRESS, nIndex, nCount);
}

void  CPDE_PrinterProgressCtrl::OnPrintProgress_Flattening(int nIndex, int nCount)
{
	PostMessage(WM_PRINT_PROGRESS_FLATTENING, nIndex, nCount);
}

void  CPDE_PrinterProgressCtrl::OnEndProgress()
{
	PostMessage(WM_PRINT_END, 0, 0);
}

void  CPDE_PrinterProgressCtrl::OnPrintProgres_Mark(int nIndex, int nCount)
{
	PostMessage(WM_PRINT_PROGRESS_MARK, nIndex, nCount);
}



long CPDE_PrinterProgressCtrl::OnUserMsg_Print_End(WPARAM wParam, LPARAM lParam)
{
	EndDialog(IDCANCEL);
	return 1;
}


long CPDE_PrinterProgressCtrl::OnUserMsg_Print_Progress(WPARAM wParam, LPARAM lParam)
{
	int nCount = (int)lParam;
	int nIndex = (int)wParam;
	int upper = nCount;
	int nPos = nIndex + 1;

	Progress_ChangeRange(0, upper);
	Progress_ChangePos(nPos);
	CString csOutput;
	int nPercent = (int)((float)(nPos) / (float)(upper)* 100);
	
	CString temp;
	temp = m_pPrinter->LoadString(IDS_PRT_PROGRESS);
	csOutput.Format(temp, nPos, nCount, nPercent);
	csOutput += L"%";
	Progress_ChagneOutput(csOutput);
	
	return 1;
}


long CPDE_PrinterProgressCtrl::OnUserMsg_Print_Progress_Flattening(WPARAM wParam, LPARAM lParam)
{
	int nCount = (int)lParam;
	int nIndex = (int)wParam;
	int upper = nCount;
	int nPos = nIndex;

	Progress_ChangeRange(0, upper);
	Progress_ChangePos(nPos);
	CString csOutput;
	int nPercent = (int)((float)(nPos) / (float)(upper)* 100);
	
	CString temp;
	temp = L"Flattening : %d";
	csOutput.Format(temp, nPercent);
	csOutput += L"%";
	Progress_ChagneOutput(csOutput);
	return 1;
}


long CPDE_PrinterProgressCtrl::OnUserMsg_Print_Mark(WPARAM wParam, LPARAM lParam)
{
	return 1;
}

void  CPDE_PrinterProgressCtrl::Progress_ChangeRange(short nLower, short nUpper)
{
	int nL = 0, nU = 0;
	this->m_PrintProgressCtrl.GetRange(nL, nU);
	this->m_PrintProgressCtrl.SetRange(nLower, nUpper);
}

void  CPDE_PrinterProgressCtrl::Progress_ChangePos(int nPos)
{
	this->m_PrintProgressCtrl.SetPos(nPos);
}

void  CPDE_PrinterProgressCtrl::Progress_ChagneOutput(CString csOutput)
{
	this->m_stcOutput.SetWindowText(csOutput);
}

void CPDE_PrinterProgressCtrl::OnCancel()
{
	if (m_pPrinter) 
		m_pPrinter->CancelPrint();
	
}


