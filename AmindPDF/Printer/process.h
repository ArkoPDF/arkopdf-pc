#pragma once


#include "Winspool.h"

#define DOCTYPE_PDF				0
#define DOCTYPE_DYNIMIC_XFA		1
#define DOCTYPE_STATIC_XFA		2

class CPDE_PrinterMgrImpl;
class iAmdEdt_PrintProvider;
class IReader_PrintEventHandler;

class CPDE_PrinterProcesser  
{
public:
	CPDE_PrinterProcesser();
	virtual ~CPDE_PrinterProcesser();
	CPDE_PrinterMgrImpl*		m_pPringMgr;
	void		SetPrintMgr(CPDE_PrinterMgrImpl* pPrintMgr){m_pPringMgr = pPrintMgr;}
	int		 *	 m_pAllPagePaperSize;
protected:           
	IPDF_Document *  m_pPDFDocument;      
	CString			 m_szPDFFile;     
	int          m_nPageCount;		
	float    *   m_pAllPageHeight;      
	float    *   m_pAllPageWidth;     


public:
	IPDF_Document *   GetPDFDocument(){return  this->m_pPDFDocument;}

	CString	  GetOpenFile()   {return  this->m_szPDFFile;} 
	void              SetOpenFile(CString szfilepath){m_szPDFFile=szfilepath;}
	
	float   *         GetPageHeightList(){return this->m_pAllPageHeight;}
	float   *         GetPageWidthList() {return this->m_pAllPageWidth;}

	int               GetPageCount()  { return this->m_nPageCount;}
	void			  SetPrintProvider(iAmdEdt_PrintProvider * pProvider);
	void			  ChoosePrintPaperSize(int nPageIndex,int dmPaperSize);
	int				  GetPrintPaperSize(int nPageIndex);
	float             GetPageHeight(int page_index);
	float             GetPageWidth(int page_index);
	int				  GetRotateInDoc(int page_index);
	BOOL              HasPrintPermission();
	BOOL			  IsEncrypted();
	void			  DeletePDFPage(UINT nPageIndex);

    IPDF_Page*        GetPage(UINT nPageIndex);
	IPDF_AnnotList*   GetPageAnnotDataList(UINT nPageIndex);
    void DelAllPageMapItems();
	void InitAllPageMapItems();
	void Init();
	void Close();
public:
	
	
	
	BOOL             InitPDFDocument(CString csFile,const char* csFilePassword="");
	BOOL             InitPDFDocument(IPDF_Document * pPDFDocument);
	BOOL             EnumPageSize(float * pPageHeight,  float * pPageWidth);	
	CMap<UINT, UINT, LPPREVIEWINFO, LPPREVIEWINFO&> m_pageMap;
	CString  LoadString(int id);

public:
	void			EnumValidePrintEventHanlder();
	IReader_PrintEventHandler* m_pCurHandler;

	
public:	
	iAmdEdt_PrintProvider* GetPrintProvider(){return m_pProvider;}

protected:
	iAmdEdt_PrintProvider*		m_pProvider;
	int							m_dmPaperSize;
private:
	int				_GetPageCount();
};
