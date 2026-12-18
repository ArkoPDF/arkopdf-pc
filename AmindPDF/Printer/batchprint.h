#pragma once

#include "../internalSDK/iAmdEdt_Printer.h"
#include "../PDSDK/include/ipdf_base.h"
#include "../PDSDK/include/ipdf_document.h"
#include "printmgrex.h"

class IPDF_Document;



















struct CAmdPrintSource
{
	CString                csPath;     
	IPDF_Document*         pDoc;       
	iAmdEdt_PrintProvider* pProvider;  

	CAmdPrintSource() : pDoc(NULL), pProvider(NULL) {}
};










class CAmdBatchPrintProvider : public iAmdEdt_PrintProvider
{
public:
	CAmdBatchPrintProvider(IPDF_Document* pDoc, LPCTSTR pszPath, HWND hParent);

	virtual IPDF_Document* GetPDDoc()           { return m_pDoc; }
	virtual CString        GetFilePath()        { return m_csPath; }
	virtual HWND           GetPrintParentHwnd() { return m_hParent; }

	
	
	
	
	
	virtual CString        GetDefaultPrinterName();

	virtual BOOL           HasPrintPermission();

private:
	IPDF_Document* m_pDoc;
	CString        m_csPath;
	HWND           m_hParent;
};










class CAmdBatchPrint
{
public:
	












	static int Run(CWnd* pParent, CArray<CAmdPrintSource, CAmdPrintSource&>& arrSources,
	               CStringArray& arrProblems);

	



	static int PickFilesAndRun(CWnd* pParent, CStringArray& arrProblems);

	







	static CString Text(UINT nID, LPCWSTR pszFallback);

	
	enum { MAX_BATCH_FILES = 200 };
};
