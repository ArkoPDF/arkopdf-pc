#pragma once


class CReader_PTPage;
#include "../PDSDK/include/ipdf_base.h"
#include "../PDSDK/include/ipdf_page.h"
#include "../PDSDK/include/ipdf_pagetext.h"
#include "../PDSDK/include/ipdf_annots.h"
#include "../PDSDK/include/ipdf_render.h"




#define  PRINT_PAGE_MARGIN						0.2
#define  PRINT_PAGE_MARGIN_MAX					9.9
#define  PRINT_PAGE_MARGIN_MIN					0
#define  PRINT_POSTER_OVERLAP					0.005
#define  PRINT_POSTER_OVERLAP_MAX				2
#define  PRINT_POSTER_OVERLAP_MIN				0
#define  PRINT_POSTER_LABEL_SPACE				0.2f				
#define  PRINT_BOUND_BORDER_SIZE				1
#define  PRINT_PAGE_BORDER_SIZE					1
#define  PRINT_BORDER_PREVIEW_SIZE				1


#define  PRINT_DISP_MODE_SINGLE_PAGE			0
#define  PRINT_DISP_MODE_FACING					1 

#define  PRINT_PAGE_STATUS_DISVISIBLE			-1
#define  PRINT_PAGE_STATUS_VISIBLE				1 

#define  PRINT_ROTATE_MODE_NOMAL                0
#define  PRINT_ROTATE_MODE_CLOCKWISE            1
#define  PRINT_ROTATE_MODE_COUNTERCLOCKWISE     2

#define  PRINT_ROTATE_POS_TOP					0   
#define  PRINT_ROTATE_POS_RIGHT					1   
#define  PRINT_ROTATE_POS_BOTTOM				2   
#define  PRINT_ROTATE_POS_LEFT					3   

#define  PRINT_PAGE_COUNT_HORZ					0
#define  PRINT_PAGE_COUNT_VERT					1
#define  PRINT_PAGE_COUNT_ALL					2     

#define  PRINT_SUBSET_ALL						0     
#define  PRINT_SUBSET_OLD						1     
#define  PRINT_SUBSET_EVEN						2     


#define  PRINT_RANGE_ALL						0
#define  PRINT_RANGE_CURRENT_VIEW				1 
#define  PRINT_RANGE_CURRENT_PAGE				2
#define  PRINT_RANGE_PAGES						3
#define  PRINT_RANGE_SELECTED_PDF			4


#define  PRINT_WHAT_DOCUMENT					0
#define  PRINT_WHAT_DOCUMENT_MAKEUPS			1 
#define  PRINT_WHAT_DOCUMENT_STAMPS				2  
#define  PRINT_WHAT_FORM_FIELDS_ONLY			3	

#define  PRINT_ZOOM_MODE_NONE					0 
#define  PRINT_ZOOM_MODE_FIT_PAPER				1
#define  PRINT_ZOOM_MODE_REDUCE_PAPER			2
#define  PRINT_ZOOM_MODE_MULTIPLE_PAGES			3
#define  PRINT_ZOOM_MODE_CUSTOM_SCALES			4
#define  PRINT_ZOOM_MODE_TILE_LARGE_PAGES		5
#define  PRINT_ZOOM_MODE_BOOKLET				6 

#define  PRINT_CUTMARK_NONE						0
#define  PRINT_CUTMARK_WESTERN_STYLE			1
#define  PRINT_CUTMARK_EASTERN_STYLE			2


#define  PRINT_ORDER_HORZ						0 
#define  PRINT_ORDER_HORZ_REVERSED				1 
#define  PRINT_ORDER_VERT						2 
#define  PRINT_ORDER_VERT_REVERSED				3


#define  PRINT_BOOKLET_SUBSET_BOTH				0
#define	 PRINT_BOOKLET_SUBSET_FRONT				1
#define  PRINT_BOOKLET_SUBSET_BACK				2

#define  PRINT_BOOKLET_BINDING_RIGHT			0	
#define  PRINT_BOOKLET_BINDING_LEFT				1


#define  PRINT_FACING_2							0      
#define  PRINT_FACING_4							1
#define  PRINT_FACING_6							2
#define  PRINT_FACING_9							3
#define  PRINT_FACING_16						4
#define  PRINT_FACING_CUSTOM					5 

#define  PRINT_DEFAULT_VERT_FACING				2
#define  PRINT_DEFAULT_HORZ_FACING				2


#define  PRINT_PAGE_ZOOMIN						1               
#define  PRINT_PAGE_ZOOMOUT						2    

#define  PRINT_SCALE_COUNT 15
static double g_dbPrintScale[]  = { 0.0833, 0.125 ,0.25,0.3333,0.50,0.6667,0.75,1.0,
1.25,1.5,2.0,3.0,4.0,6.0,8.0};  


#define  PRINT_HANDLING_NONE 1
#define  PRINT_HANDLING_TILELARGEPAGES 2
#define  PRINT_HANDLING_MULTIPEPAGESPERSHEET 3
#define  PRINT_HANDLING_BOOKLET 4

class CReader_Pause : public IPDF_Pause
{
public:
	CReader_Pause();
	~CReader_Pause();
	void            SetTicks(DWORD ticks);
	int         NeedToPause();
protected:
	DWORD            m_Ticks;
	DWORD            m_StartTime;
};


class CPDE_PrinterPageLayout
{
public:
	CPDE_PrinterPageLayout();
	~CPDE_PrinterPageLayout();
	static int     countpages;
	

public:
	
	BOOL           IsInitCopy;			
	BOOL           IsInitCollate;
	
	
	
	BOOL           IsInitPagesPerSheet;

	int            m_nCopy;
	int            m_bCollate;
	CTypedPtrArray<CPtrArray,CReader_PTPage*>      m_PageList;


private:
	BOOL           m_bMonochrome;
	BOOL           m_bPageReverse;      
	BOOL           m_bAutoCenter;       
	BOOL           m_bAutoRotate;       
	BOOL           m_bDrawPageBorder;   
	BOOL		   m_bPrintGray;
	BOOL		   m_bPaperBySize;
	BOOL		   m_bPrintToFile;		
	BOOL		   m_bOpenSummarizeCommentsModeWhenQuit; 
	BOOL		   m_bInSummarizeCommentsMode; 
	BOOL		   m_bCutMarks;
	BOOL		   m_bLabels;
	BOOL		   m_bPrintAsImage;

	int            m_nImageDPI;
	int            m_nDuplex;		    
	int            m_nRotateMode;       
	int            m_nRotatePos;        
	int            m_nDispMode;         
	int            m_nSubsetMode;       
	int            m_nZoomMode;         
	int				m_nTempZoomMode;	
	int            m_nOrderMode;        
	int			   m_nOrientation;		
	int            m_nPrintWhatMode;    
    int            m_nRangeMode;        
	int			   m_nBookletSubSet;
	int			   m_nBookletBind;
	
	int				m_nPaperSize;		
	int            m_nPaperCount;       
	int			   m_nPaperIndex;		
	int            m_nPageCount;        
	int            m_nPageIndex;        

	int            m_nHorzFacingCount;  
	int            m_nVertFacingCount;  
	int            m_nPagesPerSheetMode;

	int			   m_nPoster_HorzPaperCount;	
	int			   m_nPoster_VertPaperCount;	
	int			   m_nPoster_HorzPaperCount_Last;
	int			   m_nPoster_VertPaperCount_Last;
	BOOL		   m_bPoster_TileOnlyLargePages;	
	int			   m_nPoster_MousePointCol;
	int			   m_nPoster_MousePointRow;
	int				m_nPoster_MagnifyCol;
	int				m_nPoster_MagnifyRow;
	
	int            m_nPaperOffsetX;		
	int            m_nPaperOffsetY;		
	BOOL           m_bShowProgressDlg;
	int			m_nChangeOrientationType; 
	

public:
	CReader_PTPage *  NewPTPage(int page_index);
	CReader_PTPage *  InsertEmptyPage(int pos);
	void			   ClearPageList(CTypedPtrArray<CPtrArray,CReader_PTPage*>& PageList); 

	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	void CopyUserSettingsFrom(const CPDE_PrinterPageLayout& src);

	void			SetChangeOrientation(int nChangeOrientationType){m_nChangeOrientationType = nChangeOrientationType;}
	int			GetChangeOrientation(){return m_nChangeOrientationType;}




	void		   SetDisplayProgress(BOOL bShow){ m_bShowProgressDlg = bShow;}
	BOOL		   GetDisplayProgress(){   return m_bShowProgressDlg;}

    void           SetCopy(int ncopy){m_nCopy=ncopy;}
	int            GetCopy(){return m_nCopy;}
	void           SetImageDPI(int nImageDPI){m_nImageDPI=nImageDPI;}
	int            GetImageDPI(){return m_nImageDPI;}
	void           SetCollate(BOOL collate){m_bCollate=collate;}
	BOOL           GetCollate(){return m_bCollate;}
	BOOL           IsPageReverse()   {return m_bPageReverse;}	 
	BOOL           IsAutoCenter()    {return m_bAutoCenter;}     
	BOOL           IsAutoRotate()    {return m_bAutoRotate;}     
	BOOL           IsDrawPageBorder(){return m_bDrawPageBorder;} 
	BOOL		   IsPaperBySize();
	BOOL			IsCutMarks(){return m_bCutMarks;}
	BOOL			IsLabels(){return m_bLabels;}
	BOOL			IsTileOnlyLargePages(){return m_bPoster_TileOnlyLargePages;}
	BOOL		   IsPrintGray()	 {return m_bPrintGray;}
	BOOL			IsPrintAsImage()	{return m_bPrintAsImage;}
	BOOL		   IsPrintToFile()	{return m_bPrintToFile;}
	BOOL		   IsOpenSummarizeCommentsModeWhenQuit(){return m_bOpenSummarizeCommentsModeWhenQuit;}
	BOOL		   IsInSummarizeCommentsMode(){return m_bInSummarizeCommentsMode;}
	int            GetDuplex()	     {return m_nDuplex ;}
	
	int            GetRotateMode()   {return m_nRotateMode;}     
 	int            GetRotatePos()    {return m_nRotatePos;}      
	int            GetDispMode()     {return m_nDispMode;}       
	int            GetSubsetMode()   {return m_nSubsetMode;}     
	int            GetZoomMode()     {return m_nZoomMode;}       
	int				GetTempScalingType(){return m_nTempZoomMode;}
	int            GetOrderMode()    {return m_nOrderMode;}      
	int            GetPrintWhatMode(){return m_nPrintWhatMode;}  
    int            GetRangeMode()    {return m_nRangeMode;}      
	int			   GetBookletBinding()	{return m_nBookletBind;} 
	int			   GetBookletSubSet()   {return m_nBookletSubSet;} 
	
	int            GetPageCount()    {return m_nPageCount;}      
	int            GetPageIndex()    {return m_nPageIndex;}      

	int            GetPaperSize()	{return m_nPaperSize;}
	void			SetPaperSize(int nPaperSize){m_nPaperSize = nPaperSize;}
	int			   GetPaperCount()   {return m_nPaperCount;}     
	void		   SetPaperCount(int nPageCount) ;								 
	int			   GetPaperIndex()   {return m_nPaperIndex;}
	void		   SetPaperIndex(int nPaper) {m_nPaperIndex = nPaper;}
	int			GetSliderPos() {return m_nSliderPos;}
	void			SetSliderPos(int nPos){m_nSliderPos = nPos;}
	int			GetPortfolioPos() {return m_nPortfolioPos;} 
	void			SetPortfolioPos(int nPos){m_nPortfolioPos = nPos;}	

	BOOL           GetMonochrome()   {return m_bMonochrome;}
	
	int            GetHorzFacingCount()  {return m_nHorzFacingCount;}  
	int            GetVertFacingCount()  {return m_nVertFacingCount;}  
	int            GetPosterHorzPaperCount()  {return m_nPoster_HorzPaperCount;}  
	int            GetPosterVertPaperCount()  {return m_nPoster_VertPaperCount;}  
	int            GetPosterHorzPaperCount_Last()  {return m_nPoster_HorzPaperCount_Last;}  
	int            GetPosterVertPaperCount_Last()  {return m_nPoster_VertPaperCount_Last;}  
	int				GetPosterMousePointCol()	{return m_nPoster_MousePointCol;}
	int				GetPosterMousePointRow()	{return m_nPoster_MousePointRow;}
	int				GetPosterMagnifyCol()	{return m_nPoster_MagnifyCol;}
	int				GetPosterMagnifyRow()	{return m_nPoster_MagnifyRow;}
	int            GetPagesPerSheetMode(){return m_nPagesPerSheetMode;}
	int			   GetOrientation()		 {return m_nOrientation;}

	void		   SetPrintGray	    (BOOL bPrintGray)     {m_bPrintGray = bPrintGray;}

	void           SetPageReverse   (BOOL bPageReverse)   {m_bPageReverse   =bPageReverse;}    
	void           SetAutoCenter    (BOOL bAutoCenter)    {m_bAutoCenter    =bAutoCenter;}     
	void           SetAutoRotate    (BOOL bAutoRotate)    {m_bAutoRotate    =bAutoRotate;}     
	void           SetDrawPageBorder(BOOL bDrawPageBorder){m_bDrawPageBorder=bDrawPageBorder;} 
	void		   SetPaperBySize   (BOOL bPaperBySize)    {m_bPaperBySize = bPaperBySize;}
	void			SetCutMarks		(BOOL bCutMarks)		{m_bCutMarks = bCutMarks;}
	void			SetLabels		(BOOL bLabels)			{m_bLabels = bLabels;}
	void           SetOpenSummarizeCommentsModeWhenQuit(BOOL bOpenSummarizeCommentsModeWhenQuit){m_bOpenSummarizeCommentsModeWhenQuit = bOpenSummarizeCommentsModeWhenQuit;}
	void           SetInSummarizeCommentsMode(BOOL bInSummarizeCommentsMode){m_bInSummarizeCommentsMode = bInSummarizeCommentsMode;}
	void		   SetPrintToFile	(BOOL bPrintToFile)		{m_bPrintToFile = bPrintToFile;}
	void			SetPrintAsImage (BOOL bPrintAsImage)	{m_bPrintAsImage = bPrintAsImage;}
	
	void		   SetDuplex		(int nDuplex)		{m_nDuplex = nDuplex; }
	void           SetRotateMode    (int nRotateMode)   {m_nRotateMode   =nRotateMode;    }       
	void           SetRotatePos     (int nRotatePos)    {m_nRotatePos    =nRotatePos;     }       
	void           SetDispMode      (int nDispMode)     {m_nDispMode     =nDispMode;      }       
	void           SetSubsetMode    (int nSubsetMode)   {m_nSubsetMode   =nSubsetMode;    }       
	void           SetZoomMode      (int nZoomMode)     {m_nZoomMode     =nZoomMode;      }       
	void			SetTempScalingType (int nTempZoomMode) {m_nTempZoomMode = nTempZoomMode;}
	void           SetOrderMode     (int nOrderMode)    {m_nOrderMode    =nOrderMode;     }       
	void           SetPrintWhatMode (int nPrintWhatMode){m_nPrintWhatMode=nPrintWhatMode; }       
    void           SetRangeMode     (int nRangeMode)    {m_nRangeMode    =nRangeMode;     }       
	void		   SetBookletBinding(int nBookletBlind)	{m_nBookletBind=nBookletBlind;} 
	void		   SetBookletSubSet(int nBookletSubSet)   {m_nBookletSubSet=nBookletSubSet;} 

	void           SetPageCount        (int nPageCount)			{m_nPageCount=nPageCount;}
	void           SetPageIndex        (int nPageIndex)          {m_nPageIndex =nPageIndex;}      

	void           SetMonochrome       (BOOL bMonochrome){m_bMonochrome=bMonochrome;}
	void           SetHorzFacingCount  (int nHorzFacingCount)    {m_nHorzFacingCount  =nHorzFacingCount;}  
	void           SetVertFacingCount  (int nVertFacingCount)    {m_nVertFacingCount  =nVertFacingCount;}  
	void           SetPosterHorzPaperCount(int nPoster_HorzPaperCount)  {m_nPoster_HorzPaperCount = nPoster_HorzPaperCount;}  
	void           SetPosterVertPaperCount(int nPoster_VertPaperCount)  {m_nPoster_VertPaperCount = nPoster_VertPaperCount;}  
	void           SetPosterHorzPaperCount_Last(int nPoster_HorzPaperCount_Last)  {m_nPoster_HorzPaperCount_Last = nPoster_HorzPaperCount_Last;}  
	void           SetPosterVertPaperCount_Last(int nPoster_VertPaperCount_Last)  {m_nPoster_VertPaperCount_Last = nPoster_VertPaperCount_Last;}  
	void			SetPosterMousePointCol(int nPoster_MousePointCol)	{m_nPoster_MousePointCol = nPoster_MousePointCol;}
	void			SetPosterMousePointRow(int nPoster_MousePointRow)	{m_nPoster_MousePointRow = nPoster_MousePointRow;}
	void			SetPosterMagnifyCol(int nPoster_MagnifyCol)	{m_nPoster_MagnifyCol = nPoster_MagnifyCol;}
	void			SetPosterMagnifyRow(int nPoster_MagnifyRow)	{m_nPoster_MagnifyRow = nPoster_MagnifyRow;}
	void           SetPagesPerSheetMode(int nPagesPerSheetMode)  {m_nPagesPerSheetMode=nPagesPerSheetMode;}
	void		   SetOrientation		(int nOrientation)		{m_nOrientation = nOrientation;}


private:	
	int            m_nPrinterDpi_X;
	int            m_nPrinterDpi_Y;	
	int            m_nScreenDpi_X;	
	int            m_nScreenDpi_Y;
	int            m_nPaperHeight;    
	int            m_nPaperWidth;     
public:
	
	int            GetPrinterDpi_X(){return m_nPrinterDpi_X;}
	int            GetPrinterDpi_Y(){return m_nPrinterDpi_Y;}	
	int            GetScreenDpi_X() {return m_nScreenDpi_X; }	
	int            GetScreenDpi_Y() {return m_nScreenDpi_Y; }
	int            GetPaperHeight() {return m_nPaperHeight;  }    
	int            GetPaperWidth()  {return m_nPaperWidth;  }  
	int            GetPaperOffsetX(){return m_nPaperOffsetX;}
	int            GetPaperOffsetY(){return m_nPaperOffsetY;}
	
	
	void           SetPrinterDpi_X (int dpi)   {m_nPrinterDpi_X=dpi;}
	void           SetPrinterDpi_Y (int dpi)   {m_nPrinterDpi_Y=dpi;}	
	void           SetScreenDpi_X  (int dpi)   {m_nScreenDpi_X=dpi; }	
	void           SetScreenDpi_Y  (int dpi)   {m_nScreenDpi_Y=dpi; }
	void           SetPaperHeight  (int height){m_nPaperHeight=height;}    
	void           SetPaperWidth   (int width) {m_nPaperWidth =width; }  
	
	void           SetPaperOffsetX(int nOffsetX){m_nPaperOffsetX=nOffsetX;}
	void           SetPaperOffsetY(int nOffsetY){m_nPaperOffsetY=nOffsetY;}
	
public:
	float          GetPaperHeight_Inch()  { return (float)this->m_nPaperHeight/(float)this->m_nPrinterDpi_Y;}
	float          GetPaperWidth_Inch()   { return (float)this->m_nPaperWidth /(float)this->m_nPrinterDpi_X;}
	
	int            GetPaperHeight_ScrDpi(){return (int)(GetPaperHeight_Inch() * this->m_nScreenDpi_Y);}
    int            GetPaperWidth_ScrDpi() {return (int)(GetPaperWidth_Inch()  * this->m_nScreenDpi_X);}
	
	int            GetPaperHeight_PTDpi() {return m_nPaperHeight;}
    int            GetPaperWidth_PTDpi()  {return m_nPaperWidth;}
	
	
	
	float          GetPaperOffsetY_Inch()  { return (float)this->m_nPaperOffsetY/(float)this->m_nPrinterDpi_Y;}
	float          GetPaperOffsetX_Inch()  { return (float)this->m_nPaperOffsetX /(float)this->m_nPrinterDpi_X;}
	
	int            GetPaperOffsetY_ScrDpi(){return (int)(GetPaperOffsetY_Inch() * this->m_nScreenDpi_Y);}
    int            GetPaperOffsetX_ScrDpi(){return (int)(GetPaperOffsetX_Inch()  * this->m_nScreenDpi_X);}
	
	int            GetPaperOffsetY_PTDpi() {return m_nPaperOffsetY;}
    int            GetPaperOffsetX_PTDpi() {return m_nPaperOffsetX;}
	

private:	
	float          m_fMargin;           
	float			 m_fMarginH;		 
	float			 m_fMarginV;		 
	double		   m_dbOverlap;
public:
	void           SetMargin(float fMargin){m_fMargin=fMargin;}
	float          GetMargin()             {return m_fMargin;}
	void			SetOverlaps(double dbOverlap){m_dbOverlap = dbOverlap;}
	double			GetOverlaps()			{return m_dbOverlap;}


private:
	double         m_dbMapScale;        
	double         m_dbLayoutScale;      

	double         m_dbMaxScale;        
	double         m_dbMinScale;        
public:
	double         GetMapScale  ()  {return m_dbMapScale;}
    double         GetMaxScale  ()  {return m_dbMaxScale;}
	double         GetMinScale  ()  {return m_dbMinScale;}
	double         GetLayoutScale() {return m_dbLayoutScale;}


	void           SetMapScale  (double dbScale)  { m_dbMapScale  =dbScale;}
    void           SetMaxScale  (double dbScale)  { m_dbMaxScale  =dbScale;}
	void           SetMinScale  (double dbScale)  { m_dbMinScale  =dbScale;}
	void           SetLayoutScale(double dbScale) { m_dbLayoutScale=dbScale;}

public:

	int            GetPageMargin_X ()      {return (int)(m_fMargin * m_dbMapScale * m_nScreenDpi_X);}  
	int            GetPageMargin_Y ()      {return (int)(m_fMargin * m_dbMapScale * m_nScreenDpi_Y);}  
	int            GetPrintMargin_X()      {return (int)(m_fMargin * m_nPrinterDpi_X);}                
	int            GetPrintMargin_Y()      {return (int)(m_fMargin * m_nPrinterDpi_Y);}                

	int            GetPageMargin_H()      {return (int)(m_fMarginH * m_dbMapScale * m_nScreenDpi_X);}  
	int            GetPageMargin_V()      {return (int)(m_fMarginV * m_dbMapScale * m_nScreenDpi_Y);}  
	int            GetPrintMargin_H()      {return (int)(m_fMarginH * m_nPrinterDpi_X);}                
	int            GetPrintMargin_V()      {return (int)(m_fMarginV * m_nPrinterDpi_Y);}                

	int            CalcPagesPerSheet(int nFlag);
    int            CalcPageRotatePos(int nRotatePos, int nRotateMode);
	void           CalcFacingCount  (int nDispMode,  int nPagesPerSheetMode,int & nHorzFacingCount,int & nVertFacingCount);
public:
	BOOL           m_bEnablePrintAnnot;
	void           EnablePrintAnnot(BOOL bEnable){m_bEnablePrintAnnot=bEnable;}
	void			SetScaleType(int nScaleType);
	int				GetScaleType(){return m_nScaleType;}
	void			SetPageScaleType(int nPageScaleType); 
	int			GetPageScaleType(){return m_nPageScaleType;}
	void			SetPrintHandlingType(int m_nPrintHandlingType); 
	int			GetPrintHandlingType(){return m_nPrintHandlingType;}

	void			SetDlgFont(CFont* DlgFont){m_DlgFont = DlgFont;}		
	CFont*			GetDlgFont()	{return m_DlgFont;}; 
private:
	int				m_nScaleType;
	int				m_nPageScaleType;
	int				m_nPrintHandlingType;
	int				m_nSliderPos; 
	int				m_nPortfolioPos;
	CFont*			m_DlgFont;
};


class CPDE_PrinterProcesser;
class CPDE_PrinterRenderContext
{
public:
	CPDE_PrinterRenderContext() { Clear(); }
	~CPDE_PrinterRenderContext(){ Destroy();}

	void Clear();
	void Destroy();

	IPDF_WindowsDevice*			m_pDevice;
	IPDF_RenderContext*			m_pContext;
	IPDF_ProgressiveRenderer*	m_pRenderer;
	IPDF_AnnotList*				m_pAnnots;
	IPDF_FxgeDevice*				m_pFxgeDevice;

	IPDF_DIBitmap*				m_pBitmap;
	IPDF_Page*					m_pPage;
	int					m_nPageIndex;
	int					m_startx;
	int					m_starty;
	IPDF_Matrix*			m_pDisplayMatrix;
};

class CReader_PTProcess;
class iAmdEdt_PrintProvider;
class CPDE_PrinterProgressEventHandler;
 struct PRINTERINFO;
class CPDE_PrinterBasePrinter  
{
public:
	CPDE_PrinterBasePrinter();
	virtual ~CPDE_PrinterBasePrinter();
	static UINT PrintPDFTreadProc(LPVOID pParam);
public:

	

public:
	CPDE_PrinterProgressEventHandler*  m_pProgressEvent;               
	CPDE_PrinterPageLayout*  GetLayout() { return this->m_pLyti; }
	CDC*			   m_pPTDC; 
	void			   Init(CPDE_PrinterPageLayout *pLayout,CPDE_PrinterProcesser *pPDFProcess,
							CReader_PTProcess * pPTProcess, iAmdEdt_PrintProvider * pProvider);
	void               InitPdfDocument(	CPDE_PrinterPageLayout* pLyti,
									  CPDE_PrinterProcesser * pPDFProcess,								  
									 iAmdEdt_PrintProvider * pProvider);	
	void	           ClearData();											

	void			   DrawPopupContent(CPDE_PrinterRenderContext *pContext);

	int				   GetPhyPage(int nIndex);								
	int				   GetLogicPage(int page_index);						
	
	double             GetPageTemplateScale(DWORD dwFlag);                  
	
	void				EnumPage_Info();									
	BOOL				EnumPage_Visible();									
	void				EnumPage_Reverse();									
	void				EnumPage_AutoRotate();								
	void				EnumPage_Booklet(DWORD dmOrientation);				
	void				EnumPage_Booklet_Process(int nPageCount, int nBookletSubset, int nBookletBlinding);							

	void				SetBookletMode();
	void				ReleaseBookletMode();

	
	float				GetPageHeight_point(int page_index);
	float				GetPageWidth_point(int page_index);

	float				ChangeUnit(float fSrc, int nSrcType, int nDestType, int nlog=0);
	CString		GetFilenameFromFilepath(CString wsFilepath);
public:

	BOOL               DrawPage         (IPDF_WindowsDevice* pDevice, CRect page_rect ,int page_index,int nRotate,DWORD dwFlags);     
	BOOL               DrawPageBorder   (CDC * pDC, CRect page_rect, DWORD dwFlag);										
	BOOL				DrawLabel		(CDC * pDC, int col, int row, int pageindex, CString wsFilePath);
	
	BOOL				DrawCutMarks	(CDC * pDC,CReader_PTPage * pPTPage,int nPaperIndex);
	
	void				DrawCutMarks_Label(CDC * pDC, int offsetX, int offsetY,int paperwidth, int paperheight);				
	void				DrawCutMarks_Overlap(CDC * pDC, int offsetX, int offsetY,int paperwidth, int paperheight,int overlapx, int overlapy, int cur_col,int cur_row,int total_col,int total_row);
	void               DrawBound        (CDC * pDC, CRect rcBound,   int border_size,COLORREF color) ;					
  
	void			   FPDF_RenderPage_Eval(IPDF_DIBitmap* pBitmap,CPDE_PrinterRenderContext* pContext, IPDF_Page* page, int start_x, int start_y, 
						int size_x, int size_y,int nRotate,int flags,BOOL bPrintPer,int offsets=0,int offsets_per=0);
	void			   FPDF_RenderPage(IPDF_WindowsDevice* pDevice,int page_index,IPDF_Page* page, int start_x, int start_y,
						int size_x, int size_y, int nRotate,int flags);

	void				DisplayPass(IPDF_AnnotList *pList , IPDF_Page* pPage, IPDF_WindowsDevice* pDevice, 
								IPDF_RenderContext* pContext, BOOL bPrinting, IPDF_Matrix* pMatrix,
								BOOL bWidgetPass, RENDER_OPTION* pOptions, PDSDK_Rect* clip_rect, int nPageIndex);

	void				DisplayAnnots(IPDF_AnnotList *pList, IPDF_Page* pPage, IPDF_RenderContext* pContext, BOOL bPrinting,
								   IPDF_Matrix* pUser2Device, 
								   BOOL bShowWidget, RENDER_OPTION* pOptions, int nPageIndex);
	BOOL				CheckAnnotDisplay(IPDF_Annot* pAnnot, int nPageIndex, int nPrintWhat);		


public:
	CString			   LoadString		 (int id);

	BOOL               PrintPDFFile      (HDC hdc,  int nCopies,   BOOL bCollate);				
	BOOL				PrintPortfolioPDFFile(HDC hdc,  int nCopies,   BOOL bCollate);		
	void			   PrintMultiplePages(IPDF_WindowsDevice* pDevice, CDC* pDC,int nPaperIndex,int nPageCount, int nPaperCount);
	void			   PrintTileLargePages(IPDF_WindowsDevice* pDevice, CDC* pDC,int nPaperIndex,int nPageCount, int nPaperCount, CRgn* pRgn);
	void			   CancelPrint(){m_bCancelPrint=TRUE;}
	int		   GetJobStauts(int nJobId);			

	void			   DrawPluginContext(CReader_PTPage * pPTPage,int nPageIndex,CRect print_rect);
	BOOL			   InitPrintEventHander(HDC hdc,int nCopies);
	
protected:
	DWORD				m_JobStauts;

public:	

	IPDF_Page        *  GetPDFPage  (int page_index);											
	void						DeletePDFPage(int page_index,int nIndex=-1);										

		
 public:
	void                EnumPage_PTScale();	
	void				UpdatePagePTScale(CDC *pDC,int nPageIndex);
	PDSDK_FloatRect       GetPVReaderViewRect(BOOL beReverse=TRUE);

	int                 GetPageRow        (int page_index);										
	int                 GetPageCol        (int page_index);										
	int                 GetPaperIndex       (int page_index);									
	int                 GetPageOffset       (int start_index,int end_index );					
	int                 GetFirstPrintPage   ();													
	PDSDK_FloatRect       GetPTReaderViewRect();													
	CRect               GetPTReaerViewClipRect();											
	CPoint              GetPTPaper_TopLeft(int paper_index);									
	CPoint              GetPosterPTPaper_TopLeft(int page_index,int paper_index);
	CRect               GetPage_PTRect   (int page_index,int paper_index=-1);										
	CRect				GetPage_PTRect_Poster(int page_index,int paper_index);
	int                 GetAutoRotatePos  (int nRotatePos);										
	int                 CountPrintPaper   ();													
	

public:
	int					ChoosePaperByPageSize(CString csPrinterName,int iPageIndex);			



	CSize               GetPaper_PTPageBound  (int paper_index);								
	CSize               CountPaper_PTPageBound(int paper_index);								

	CSize               CountPaper_PTPageMargin();												
	CSize               CountPaper_PageMargin (CSize margin);									
	CSize               CountPosterPaper_PageMargin (CSize margin);									


public:

	int                 GetPageHeight_ScrDpi(CReader_PTPage* pPTPage);							
	int                 GetPageWidth_ScrDpi (CReader_PTPage* pPTPage);							
	int                 GetPageHeight_PTDpi (CReader_PTPage* pPTPage);							
	int                 GetPageWidth_PTDpi  (CReader_PTPage* pPTPage);							
	
public:

	double              GetFitPage_PTScale    (CReader_PTPage* pPTPage);
	double              GetFitPageScale       (CRect rcDevice,CSize page_size,CSize margin_size );

	double              GetFitReaderView_PTScale ();
	double              GetFitReaderViewScale    (CRect rcDevice, PDSDK_FloatRect rcReaderView,BOOL beRotate=FALSE);

	double				GetTileLayoutScale(CReader_PTPage* pPTPage);

public:
	double              GetPrintScale(int page_index);       

	void                DisplayEvalMarks(IPDF_WindowsDevice* pDevice, int x, int y,int width);

public:
	BOOL			   m_beQuietMode; 
	BOOL			   m_bReverse;				
	BOOL			   m_bBookletOrdered;		
	BOOL			   m_bUpdateTempScalingType;  
	BOOL               m_bCancelPrint;			
	BOOL			   m_bForcePSOutput;		
	CPDE_PrinterPageLayout*                              m_pLyti;				
	CPDE_PrinterProcesser*                                  m_pPDFProcess;
	PDSDK_FloatRect                                      m_rcReaderView;		
	int                                            m_nReaderIndex;      
	CReader_PTProcess*							   m_pPTProcess;
	iAmdEdt_PrintProvider*						   m_pReader_PrintProvider;
};



class CPDE_PrinterProgressEventHandler
{
public:
	CPDE_PrinterProgressEventHandler(){};
	~CPDE_PrinterProgressEventHandler(){};
public:
	virtual void OnPrintProgress(int nIndex,int nCount){} ;
	virtual void OnPrintProgress_Flattening(int nIndex,int nCount){} ;
	virtual void OnEndProgress() {};
	virtual void OnPrintProgres_Mark(int nIndex,int nCount){};


};
