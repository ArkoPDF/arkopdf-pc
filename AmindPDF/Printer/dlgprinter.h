#pragma once

#include "../dlg_widgets.h"


#include "ptprocess.h"
#include "ptpreview.h"
#include "prt_uiwiget.h"
#include "process.h"
#include "../resource.h"
#include "baseprinter.h"
#include "prt_sliderctrl.h"
#include "prt_static.h"

#include "dlgscale.h"
#include "dlgtilelarge.h"
#include "dlgmultiple.h"
#include "dlgbooklet.h"
#include "../AmdEdtLoginDlg.h"

class    CPDE_PrinterPageRangeEdit;
class    CPDE_PrinterBmpBtn;
class    CPDE_PrinterPageLayout;
class    CReader_PTProcess;
class    CPDE_PrinterProgressCtrl;
class    CPDE_PrinterDlg;
class	 CPDE_PrinterPreview;

#define  PRINT_ARROW_LENGTH  7             
#define  PRINT_SPLIT_LENGTH  10			   

#define  COMBOBOX_TYPE_NORMAL          0
#define  COMBOBOX_TYPE_GOTO_PAGE       1
#define  COMBOBOX_TYPE_ZOOMTO_PAGE     2 
#define  COMBOBOX_TYPE_ZOOMTO_DEFAUT   3
#define  COMBOBOX_TYPE_ZOOMTO_MAX      4


#define  PRINT_HANDLING_SCALE_WND	0
#define  PRINT_HANDLING_TILELARGEPAGES_WND 1
#define  PRINT_HANDLING_MULTIPEPAGESPERSHEET_WND 2
#define  PRINT_HANDLING_BOOKLET_WND 3

class CAmdEdt_EditEx;



class CPDE_PrinterDlg : public CDialogEx ,public CPDE_PrinterBasePrinter
{
	
public:
	CPDE_PrinterDlg(CWnd* pParent = NULL);   
	~CPDE_PrinterDlg();
	CString m_csTitle;
	void            HideButtonFromProvider();
	void			ReSetPrintRange();
	CAmdEdt_CheckBtn m_btnCheckCollate;
	CAmdEdt_CheckBtn m_btnCheckGray;
	CAmdEdt_CheckBtn m_btnCheckAsImg;
	CAmdEdt_CheckBtn m_btnCheckRevers;
	CAmdEdt_CheckBtn m_btnCheckBothSide;
	CAmdEdt_CheckBtn m_btnCheckAutoRotate;
	CAmdEdt_CheckBtn m_btnCheckAutoCenter;
	CAmdEdt_ComboBox m_cmbPrinterName;
	CAmdEdt_ComboBox m_cmbPrintWhat;
	CAmdEdt_ComboBox m_cmbPageRange;
	CAmdEdt_ComboBox m_cmbOddEvenRange;
	CAmdEdt_ComboBox m_cmbPaperSize;
	CAmdEdt_ComboBox m_cmbDirect;
	CAmdEdt_ComboBox m_cmbBothSideDirect;

	CAmdEdt_EditEx* m_pEdtPageRange;
	CAmdEdt_EditEx* m_pEdtCopies;

	CAmdEdt_MulTabBtn	m_btnScale;
	CAmdEdt_MulTabBtn	m_btnTile;
	CAmdEdt_MulTabBtn	m_btnMultiple;
	CAmdEdt_MulTabBtn	m_btnBooklet;

	CAmdEdt_ImgBtn m_btnProperties;


	CAmdEdt_ImgBtn m_btnRangeTip;
	CAmdEdt_LoginButton m_btnOK;
	CAmdEdt_LoginButton m_btnCancel;
public:	 
	CString	GetCurrentPrinterName();							
	CDC * 			GetCurrentPrinterDC();								
	PRINTERINFO *	GetCurrentPrinterInfo();							
	CString	FormatDocumentSize();								
	CString	FormatPaperSize();									
	CString	FormatMarginsSize(float fMargins,BOOL bePrint=FALSE);

	HANDLE		    GetDevNames(PRINTERINFO * pPTi);					
	HANDLE		    GetDevMode(PRINTERINFO  *pPTi);						
	double          GetPrintScale();



	BOOL            IsMonochrome()  {return this->m_bchkMonochrome;}    




public:	
	void			GotoPage();	                                        
	void			MovePreview();										
	void			DrawPaperSizeArrow();                               
	void			DrawArrow    (CDC *pDC,CPoint m_One, CPoint m_Two, int nBlank); 
	void			DrawSpiltLine(CDC *pDC,CPoint m_One, CPoint m_Two); 
	
public:		
	void			InitPaperSize(CString csPrinterName);
	void            InitCopies(CString csPrinterName);					
	void            InitCollate(CString csPrinterName);					
	void            InitMonochrome(CString csPrinterName);				
	void			InitDuplex(CString csPrinterName);					
	void			SyncBothSideUI();									
	void			DoOnePrintPass();									
	BOOL			DoManualDuplex();									
	void			SelectSheetsForDuplex(CArray<CReader_PTPage*,CReader_PTPage*>& arrAll,int nPerSheet,int nParity,BOOL bReverse);

	void			ShowScaling();										
	void			DispModeEnableWindow();								
	void			DisableAllWindows();								
	void			EnableAllWindows();
	void			EnableNavigative();									

	void			EnableCollate();									
	void			EnableReverse();									
	BOOL		UpdateDCInfo();										
	void			EnumPage_PaperSize();
public:	
	void			SaveState();										
	void			LoadState();										
	void			DoChangeBookletOrientation(PRINTERINFO*pPrinterInfo);  
	void			DoChangeOrientation(int nPagePersheet);					
	
	CString  LoadUnitString(int nUnitType);

	void			EnumPage_TileLargePages();
	
	void			InitDocument_ChangeMode(int rangemode,int pageIndex,int oldPageIndex,BOOL beChangeMode);
	
	void			SaveDocument_Portfolio(int rangemode,int oldPageIndex,BOOL beChangeMode);	
	CString	m_csTipPortfolio;
public:
	BOOL			AlterRangPagesDots(CString& edtRangePages,CStringArray& AlteredRangePages);          
	BOOL			IsPagesCorrect(CString& edtRangePages);													  
	BOOL			MakePagesCorrect(CString& edtRangePages, CStringArray& pAlteredRangePages);	   	
	void			AlterPagesToPTRangePages(CStringArray& pAlteredRangePages);								 
	BOOL            IsRangePagesCorrect(CString& edtRangePages);												
	BOOL			IsInputPagesCorrect(CString& edtRangePages);														
	void				DoChangeComboPageScaling();																						
	void				DoChangePrintHandlingType(int nScaleType,BOOL beInit=FALSE);			
	void				GoToFirstPage();	
	
	void			GetPrintPageRange(CString &csPageFrom,CString &csPageTo);

public:
	
	BOOL                   m_bInit;                
	int                    m_Reader_DispMode;	   
	int                    m_Reader_RotateMode;	   
	BOOL                   m_bHorzFacingEvent;     
	BOOL                   m_bVertFacingEvent;     
	int                    m_nCopies;              

	CWinThread           * m_pPrintThread;         
	BOOL                   m_bSnapShot;			   
	BOOL			       m_bDoModal;			   
	short				   m_DefaultPaperSize;
	
	double				   m_dbCustomScale;
	double				   m_dbPageZoom;
	BOOL				   m_bUncheckPaperBySize;   
	double				m_dbHeight; 
	double				m_dbWidth; 
	BOOL			m_bRefreshWnd;
	BOOL			m_bPressReturnKey;
	int					m_nPageOrderMode;

	CPDE_PrinterScaleDlg*			m_pdlgScale;	
	CPDE_PrinterTileLargeDlg*		m_pdlgTileLarge;
	CPDE_PrinterMultipleDlg*		m_pdlgMultiple;
	CPDE_PrinterBookletDlg*		m_pdlgBooklet;
	BOOL				m_bAutoCloseWnd;			
private:
	void			InitScaleType();				
	void			ResetEnableScalingType(int nRangeMode);
	void			UpdatePaperBySizeInfo();
	BOOL			SetUncheckPaperBySize(int nScaleType);
	BOOL			CheckValidityOfInputData();

public: 
	void			CreatePrintHandlingSonWnd(int nSonWndType);     
	void			DestroyPrintHandlingSonWnd();	
	void			GetPrintHandlingSonWndRect(CRect&moverect);
	void			DoCancel();
	void          GetPreviewWindowRect(CRect &rcPreview);
protected:
	void			SyncScroll();

protected:
	float m_dScaleX = 1.f;
	float m_dScaleY = 1.f;
	int m_nScrollPos = 0;
	void UpdateScrollBar();
	void ScrollContent(int nDelta);
	
	CMaskWnd* m_pMaskWnd;

	
	enum { IDD = IDD_PRINTER2 };
	CEdit	m_edtMagnification;







	CStatic			m_stcPreview;


	CPDE_PrinterPreview	m_stcPTPreview;






	BOOL	m_bchkReversePages;
	BOOL	m_bchkAutoCenter;
	BOOL	m_bchkAutoRotate;
	BOOL	m_bchkCollate;
	BOOL	m_bchkPrintGary;
	BOOL	m_bchkPrintAsImage;
	BOOL	m_bIsEnableCollate;
	CString	m_csPageRanges;;
	BOOL	m_bchkMonochrome;
	BOOL	m_bchkBothSide;
	BOOL	m_bSupportDuplex;		
	


	HBRUSH m_hBgBrush;
	HBRUSH m_hViewBgBrush;
	CFont m_fontItemTitle;

	CAmdEdt_SelectPagePane* m_pSelPagePane;
	CRect m_rcCloseBtn;
	BOOL m_bHoverCloseBtn;
	
	
	
	int m_nTitleHeight;
	int m_nFrameWidth;
	BOOL m_bNCHovering;
	BOOL m_bNCTracking;
	BOOL m_bNcLBtnDown;
	CRgn m_Rgn;
	CTypedPtrArray<CPtrArray, IPDF_DIBitmap*> m_lsIcons;

	
	
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    
	


protected:
	
	
	CAmdEdt_EditEx* ReplaceEdit(UINT uID, BOOL bUpDownBtns);
	afx_msg void OnSelchangeComboPrinterName();	
	virtual void OnOK();
	virtual void OnCancel();
	void OnSelChangePageRange();
	void OnSelChangePaper();
	void OnSelChangePaperDirect();
	void OnselChangeBothsizeInert();
	afx_msg void OnCheckReversePages();
	afx_msg void OnCheckBothSide();
	afx_msg void OnCheckCollate();
	afx_msg void OnButtonPrinterProperties();
	afx_msg void OnRadioRangeAll();
	afx_msg void OnRadioRangeCurrentPage();
	afx_msg void OnRadioRangeCurrentView();
	afx_msg void OnUpdateEditCopies();
	afx_msg void OnCheckAutoCenter();
	afx_msg void OnCheckAutoRotate();
	afx_msg void OnCheckPrintGary();
	afx_msg void OnCheckPrintToFile();
	afx_msg void OnCheckPrintAsImage();
	afx_msg void OnSelchangeComboSubset();

	afx_msg void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);

	void DrawShadow(CDC* pDC, COLORREF shadowColor, CRect rect, int shadowOffset, int shadowBlur);
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg void OnSelchangeComboPrintWhat();
	afx_msg void OnRadioRangePages();
	afx_msg void OnChangeEditRangePages();
	afx_msg void OnDestroy();
	afx_msg int  OnCreate(LPCREATESTRUCT lpCreateStruct);
	
	afx_msg void OnButtonPrintHandlingScale();
	afx_msg void OnButtonPrintHandlingTileLargePages();
	afx_msg void OnButtonPrintHandlingMultiplePages();
	afx_msg void OnButtonPrintHandlingBooklet();

	afx_msg LRESULT OnSelchangeComboTest(WPARAM wParam, LPARAM lParam);
	

	
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	
	virtual void OnSetFocus(CWnd* pOldWnd);
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
	DECLARE_MESSAGE_MAP()

public:
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnPageChanged();
	afx_msg void OnBnClickedBtnRangeTip();
	afx_msg void OnBnClickedBtnCopiesUp();
	afx_msg void OnBnClickedBtnCopiesDwon();
protected:
	afx_msg void OnNcPaint();
	afx_msg void OnNcCalcSize(BOOL bCalcValidRects, NCCALCSIZE_PARAMS* lpncsp);
	afx_msg LRESULT OnNcHitTest(CPoint point);
	afx_msg BOOL OnNcActivate(BOOL bActive);
	afx_msg void OnNcLButtonDblClk(UINT nHitTest, CPoint point);
	afx_msg void OnNcLButtonDown(UINT nHitTest, CPoint point);
	afx_msg void OnNcLButtonUp(UINT nHitTest, CPoint point);
	afx_msg void OnNcRButtonUp(UINT nHitTest, CPoint point);
	afx_msg void OnNcRButtonDown(UINT nHitTest, CPoint point);
	afx_msg void OnNcMouseMove(UINT nHitTest, CPoint point);
	afx_msg void OnNcMouseHover(UINT nFlags, CPoint point);
	afx_msg void OnNcMouseLeave();
	afx_msg BOOL OnNcCreate(LPCREATESTRUCT lpCreateStruct);


	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	void InitTitleBar();
	
public:
	afx_msg void OnSize(UINT nType, int cx, int cy);
};



class CPDE_PrinterProgressCtrl : public CDialogEx ,public CPDE_PrinterProgressEventHandler
{

	
public:
	CPDE_PrinterProgressCtrl(CPDE_PrinterBasePrinter* pPrinter,CWnd* pParent = NULL);   
	~CPDE_PrinterProgressCtrl();
protected:
	CPDE_PrinterBasePrinter  *    m_pPrinter;			   
	CWinThread           *	  m_pPrintThread;          
	CString						 m_csWindowText;

public:  
	void    Progress_ChangeRange(short nLower, short nUpper );		
	void    Progress_ChangePos(int nPos);							
	void    Progress_ChagneOutput(CString csOutput);				
	void	OnPrintProgress(int nIndex,int nCount);		
	void	OnPrintProgress_Flattening(int nIndex,int nCount);
	void	OnPrintProgres_Mark(int nIndex,int nCount);
	void	OnEndProgress();

	
public:
	
	
	enum { IDD = IDD_PRT_PROGRESS };
	CStatic	m_stcOutput;
	CProgressCtrl	m_PrintProgressCtrl;
	
	
	
	
	
	
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    
	
	
	
protected:
	
	
	
	virtual BOOL OnInitDialog();
	virtual void OnCancel();
	
	afx_msg long OnUserMsg_Print_Progress(WPARAM wParam, LPARAM lParam);
	afx_msg long OnUserMsg_Print_Progress_Flattening(WPARAM wParam, LPARAM lParam);
	afx_msg long OnUserMsg_Print_Progress_StartPrint(WPARAM wParam, LPARAM lParam);
	afx_msg long OnUserMsg_Print_End(WPARAM wParam,LPARAM lParam);
	afx_msg long OnUserMsg_Print_Mark(WPARAM wParam,LPARAM lParam);
	DECLARE_MESSAGE_MAP()
public:
	
};























