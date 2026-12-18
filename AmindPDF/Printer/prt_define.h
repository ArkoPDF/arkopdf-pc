#pragma once

class iAmdEdt_PrintProvider;


#define  DEFAULT_PAGEMARGIN         8
#define  DEFAULT_FACING_COUNT       2
#define  MIN_PAGE_MARGIN            0
#define  MAX_PAGE_MARGIN            100
#define  MIN_FACING_COUNT           1
#define  MAX_FACING_COUNT           99
#define  MIN_PRINTER_COPIES         1
#define  MAX_PRINTER_COPIES         10000

static int  PointToPixel(float dbPoint,int nLogPixel){return (int)((dbPoint*nLogPixel)/72);}



#define  WM_PRINT_PROGRESS             WM_USER+4
#define  WM_PRINT_END                  WM_USER+5
#define  WM_PRINT_PROGRESS_FLATTENING  WM_USER+6
#define	  WM_PRINT_PROGRESS_MARK WM_USER+7
#define WM_PRINT_PROGRESS_STARTPRINT WM_USER+126

#define  PAGE_SCALE_COUNT 19





class CReader_PTPage
{
public:
	int         m_nPageIndex;  
	int         m_nPaperIndex; 
	BOOL        m_bPVVisible;  
	BOOL        m_bPTVisible;  
	float       m_PageHeight;  
	float       m_PageWidth;   
	double      m_dbPVScale;   
	double		m_dbRotatePVScale;
	double      m_dbPTScale;   
	int			m_nRotate;     
	
	int			m_nColPaperCount;
	int			m_nRowPaperCount;
	int			m_nPaperIndexStart;
	BOOL		m_bEnableTileScale;
	CReader_PTPage(){m_bEnableTileScale = TRUE;}
	~CReader_PTPage(){;}
};


class CPDF_TextPage;
typedef struct _PreviewInfo
{  
	BOOL                bParsed;    
	IPDF_Page *         pPage;      
	BOOL				bAddedMarkup;
	IPDF_AnnotList *    pAnnotList ;
	BOOL				bResetAppearance; 
}PREVIEWINFO, *LPPREVIEWINFO;



#define  SHOW_MODE_SINGLE            0
#define  SHOW_MODE_CONTINUOUS        1
#define  SHOW_MODE_FACING            2      
#define  SHOW_MODE_CONTINUOUS_FACING 3  

#define  ROTATE_MODE_NOMAL                        0
#define  ROTATE_MODE_CLOCKWISE                    1
#define  ROTATE_MODE_COUNTERCLOCKWISE             2


#define UITOOL_DRAW_DISPLAY         0x00000001
#define UITOOL_DRAW_PRINT           0x00000002






#define  COMBOBOX_TYPE_NORMAL          0
#define  COMBOBOX_TYPE_GOTO_PAGE       1
#define  COMBOBOX_TYPE_ZOOMTO_PAGE     2 
#define  COMBOBOX_TYPE_ZOOMTO_DEFAUT   3
#define  COMBOBOX_TYPE_ZOOMTO_MAX      4
extern void _gPTAfxFormatMessage();


class CPDE_PrinterFormat :public CObject
{
public:
    CPDE_PrinterFormat();
    ~CPDE_PrinterFormat();
public:
	
	void  InitScaleComboBox(CComboBox *pComboBox,BOOL bFixedMode=TRUE);	
	
	CString DelZero(double dbNum);
	CString DelZero(CString csNum);
	
	CString FormatZoomScale(double flScale);
	CString FormatPageIndex(int     nPageCount, int nPageIndex,CString csLogicaPage);
	CString FormatPageIndex(int nPageCount,int nPageIndex);
	
	CString FormatComboBox(CString csText,int nType);
	
	CString FormatSize(double dbSize);                  
};


#include "process.h"

typedef struct _base_portfolio_ 
{
	CString	csPDFFilePath;
	CString	csPDFFileName;
	const char*		csPDFFilePassword;
	CPDE_PrinterProcesser		PDFProcess;
	CTypedPtrArray<CPtrArray,CReader_PTPage*>      PageList;
}PBASE_PORTFOLIO,*LPBASE_PORTFOLIO;

typedef struct _portfolio_PreviewInfo_ 
{
	CMap<UINT, UINT, LPBASE_PORTFOLIO, LPBASE_PORTFOLIO&> m_allPortfolioMap; 
	CMap<UINT, UINT, LPBASE_PORTFOLIO, LPBASE_PORTFOLIO&> m_selPortfolioMap;
}PORTFOLIO_PREVIEWINFO,*LPORTFOLIO_PREVIEWINFO;






class IReader_PrintEventHandler
{
public:
	virtual ~IReader_PrintEventHandler() {}
	virtual BOOL ToMast(void* pPrivateData) = 0;
	virtual BOOL CanBePrinted(void* pPrivateData,
		int nCopies,
		BOOL bTotalPages,
		CDWordArray* arrPages,
		BOOL bPostScript,
		BOOL bLocal,
		BOOL bNetWork,
		BOOL bShared,
		const char** pszPrinter,
		const char** pszPrinterModel,
		const char** pszPrinterDriver,
		const char** pszPrinterData,
		const char** pszPrinterProt
	) = 0;

	virtual int CountOwnerTextPrintInfo(void* pPrivateData, int iPage) = 0;
	virtual int CountOwnerImgPrintInfo(void* pPrivateData, int iPage) = 0;

	virtual const char* GetOwnerTextPrintInfo(void* pPrivateData,
		int iPage,
		int nStartX,
		int nStartY,
		int nWidth,
		int nHeight,
		int iInfo,
		int* textLeftPos,
		int* textTopPos,
		float* textOpacity,
		DWORD* textColor,
		LOGFONTW* textUseFont,
		IPDF_Matrix* textMatrix
	) = 0;

	virtual IPDF_DIBitmap* GetOwnerImgPrintInfo(void* pPrivateData,
		int iPage,
		int nStartX,
		int nStartY,
		int nWidth,
		int nHeight,
		int iInfo,
		int* imgLeftPos,
		int* imgTopPos,
		float* imgOpacity,
		IPDF_Matrix* imgMatrix
	) = 0;

	virtual void OnPrintPreviewDidRender(void* pPrivateData, IPDF_Matrix* pMatrix, IPDF_Page* pPage,
		int iPage, IPDF_WindowsDevice* pDevice) = 0;

	virtual void OnPrintDidRender(void* pPrivateData, IPDF_Matrix* pMatrix, IPDF_Page* pPage,
		int iPage, IPDF_WindowsDevice* pDevice) = 0;

	virtual BOOL IsPrintOpacity(void* pPrivateData, IPDF_Page* pPage, int iPage) = 0;
};


class IReader_PrintMgr {

protected:
	virtual ~IReader_PrintMgr() {}
public:
	static  IReader_PrintMgr* CreatePrintMgr(CString strFilePath, BOOL bQuietMode = FALSE, CString csPassWord = L"");
	static  IReader_PrintMgr* CreatePrintMgr(CString strFilePath, const IPDF_Document * pPDFDocument, BOOL bQuietMode = FALSE);
	static  IReader_PrintMgr* CreatePrintMgr(const iAmdEdt_PrintProvider * pProvider, BOOL bQuietMode = FALSE, CString wsFilePathForSummarizeComments = L"");
	static  IReader_PrintMgr* CreatePrintMgr(BOOL bQuietMode = FALSE);


	virtual void DestroyPrinMgr() {}
	virtual BOOL GetSummarizeComments() { return FALSE; }

	virtual int  DoModal() { return 0; }
	virtual void SetPrintFileSource(const char* strFilePath, IPDF_Document * pPDFDocument = NULL, iAmdEdt_PrintProvider * pProvider = NULL) {}
	virtual void CloseFileSource() {};
	virtual void SetProgressDisplay(BOOL bShow) {}
	virtual void SetDefaultPrint(CString  strPrinterName) {}
	virtual CString    GetDefaultPrint() { return L""; }
	virtual void SetPrintDevMode(const char*  strPrinterName, DEVMODE * devMode) {}

	virtual void SetPrintMode(BOOL bQuietMode) {}
	virtual void SetPrintRange(int nRangeMode, int nFrom = 0, int nTo = 0) {}
	virtual void GetPrintRange(int &nRangeMode, int &nFrom, int &nTo) {}
	virtual void SetPrintSubset(int nSubsetMode) {}
	virtual int  GetPrintSubset() { return 0; }
	virtual void SetPrintScale(int nZoomToMode, float flScale = 1.0) {}
	virtual void GetPrintScale(int &nZoomToMode, float &flScale) {}
	virtual void SetPrintArrange(int nArrangeMode) {}
	virtual int  GetPrintArrange() { return 0; }
	virtual void SetPrintRotate(int nRotateMode) {}
	virtual int	 GetPrintRotate() { return 0; }
	virtual void SetPrintPrintWhat(int nPrintWhatMode) {}
	virtual void SetPrintPageOrder(int nOrderMode) {}
	virtual void SetPrintPagesPerSheet(int nPerSheetMode, int nHorzs, int nVerts) {}
	virtual void GetPrintPagesPerSheet(int &nHorzs, int &nVerts) {}
	virtual void SetPrintCopies(unsigned int nCopies) {}
	virtual unsigned int GetPrintCopies() { return 1; }
	virtual void SetPrintMargins(float flMargins) {}
	virtual void SetPrintReverse(BOOL bReverse) {}
	virtual	BOOL GetPrintReverse() { return FALSE; }
	virtual void SetPrintCollate(BOOL bCollate) {}
	virtual BOOL	GetPrintCollate() { return FALSE; }
	virtual void  SetPrintGray(BOOL bGray) {}
	virtual BOOL GetPrintGray() { return FALSE; }
	virtual void SetPrintAutoRotate(BOOL bAutoRotate) {}
	virtual BOOL	GetPrintAutoRotate() { return FALSE; }
	virtual void SetPrintAutoCenter(BOOL bAutoCenter) {}
	virtual BOOL	GetPrintAutoCenter() { return FALSE; }
	virtual void SetPrintPageBorder(BOOL bBorder) {}
	virtual BOOL GetPrintPageBorder() { return FALSE; }
	virtual void SetPrintPreview(BOOL bPreview) {}
	virtual void SetPaperSize(long papersize) {}
	virtual void EnablePrintAnnot(BOOL bEnable) {}
	virtual void SetPassWord(CString csPWD) {}
	virtual void SetProvider(iAmdEdt_PrintProvider * pProvider, BOOL bCommandlineCall) {}
	virtual void	SetRangeMode(int nRangeMode) {}
	virtual int		GetRangeMode() { return 0; }
	virtual void	SetPrintPageArray(CWordArray& PageArray) {}
	virtual void	GetPrintPageArray(CWordArray& PageArray) {}
	virtual void	SetPrintPaperSizeByPage(BOOL bPaperSizeByPage) {}
	virtual void	SetPrintAsImage(BOOL bPrintAsImage) {}

	virtual void    EnumPrinterName(CStringArray& arrPrintName) {}
	virtual void	SetbAutoCloseWnd(BOOL bAutoCloseWnd) {}
};





