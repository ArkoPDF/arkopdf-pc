#pragma once
#include "baseprinter.h"
class CPDE_QuietPrinter: public CPDE_PrinterBasePrinter
{
public:
	CPDE_QuietPrinter();
	virtual ~CPDE_QuietPrinter();


	void InitCopies(CString csPrinterName);
	void InitCollate(CString csPrinterName);
	BOOL Print();

	
	void   CountPosterPapersPerPageInRow(CReader_PTPage* pPTPage,CString csDefPrinter);
	
	int      GetPageHeight_ScrDpi(CReader_PTPage* pPTPage);							
	int      GetPageWidth_ScrDpi (CReader_PTPage* pPTPage);							
};
