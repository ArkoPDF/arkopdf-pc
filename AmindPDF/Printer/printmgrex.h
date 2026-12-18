#pragma once
#include "baseprinter.h"
#include "dlgprinter.h"
#include "ptprocess.h"
#include "process.h"
#include "quietprinter.h"
#include "prt_define.h"


enum EBatchSettingsTrack
{
	
	
	BATCH_TRACK_MODE = 0,

	
	
	
	BATCH_TRACK_PAGES = 1,
};

class CPDE_PrinterMgrImpl : public IReader_PrintMgr
{
public:
	virtual ~CPDE_PrinterMgrImpl();
	CPDE_PrinterMgrImpl(CString strFilePath,BOOL bQuietMode, CString csPassWord);
	CPDE_PrinterMgrImpl(CString strFilePath,IPDF_Document * pPDFDocument,BOOL bQuietMode);
	CPDE_PrinterMgrImpl(iAmdEdt_PrintProvider * pProvider,BOOL bQuietMode,CString wsFilePathForSummarizeComments);
	CPDE_PrinterMgrImpl(BOOL bQuietMode);

	void InitNewDocument();
	
	CStringA		m_csPassword;

public:
	virtual void DestroyPrinMgr(); 
	virtual BOOL GetSummarizeComments();
	virtual int  DoModal();
	
    virtual void SetPrintFileSource		(CString strFilePath, IPDF_Document * pPDFDocument = NULL, iAmdEdt_PrintProvider * pProvider = NULL);
    virtual void CloseFileSource		();
	virtual void SetPrintMode			(BOOL bQuietMode);
	virtual void SetDefaultPrint		(CString  strPrinterName);
	virtual CString    GetDefaultPrint();
	virtual void SetPrintDevMode		(CString  strPrinterName,DEVMODE * devMode);

	virtual void SetPrintRange          (int nRangeMode,int nFrom=0 ,int nTo=0);
	virtual void GetPrintRange			(int &nRangeMode, int &nFrom, int &nTo);
	virtual void SetPrintSubset         (int nSubsetMode);
	virtual int  GetPrintSubset          ();
	virtual void SetPrintScale          (int nZoomToMode,float flScale=1.0);
	virtual void GetPrintScale          (int &nZoomToMode,float &flScale);
	virtual void SetPrintArrange        (int nArrangeMode);
	virtual int  GetPrintArrange        ();
	virtual void SetPrintRotate         (int nRotateMode);
	virtual int GetPrintRotate();
	virtual void SetPrintPrintWhat      (int nPrintWhatMode);
	virtual void SetPrintPageOrder      (int nOrderMode);
	virtual void SetPrintPagesPerSheet  (int nPerSheetMode,int nHorzs,int nVerts);
	virtual void GetPrintPagesPerSheet  (int &nHorzs,int &nVerts);
	virtual void SetPrintCopies         (unsigned int nCopies);
	virtual unsigned int GetPrintCopies ();
	virtual void SetPrintMargins         (float flMargins);
	virtual void SetPrintReverse        (BOOL bReverse);
	virtual BOOL GetPrintReverse		();
	virtual void SetPrintCollate        (BOOL bCollate);
	virtual BOOL GetPrintCollate		();
	virtual void SetPrintAutoRotate     (BOOL bAutoRotate);
	virtual BOOL GetPrintAutoRotate	();
	virtual void SetPrintAutoCenter     (BOOL bAutoCenter);
	virtual BOOL GetPrintAutoCenter	();
	virtual void SetPrintPageBorder     (BOOL bBorder);
	virtual BOOL GetPrintPageBorder  ();
	virtual void SetPrintPreview        (BOOL bPreview);
	virtual void SetPaperSize			(long papersize);
	virtual void SetPassWord(CString csPWD){m_csPassword = csPWD;}
	virtual void SetProvider(iAmdEdt_PrintProvider * pProvider,BOOL bCommandlineCall){m_pProvider = pProvider;m_bCommandlineCall = bCommandlineCall;}

	virtual BOOL GetPrintGray();
	virtual void SetPrintGray(BOOL bGray);
	virtual void	SetPrintPaperSizeByPage(BOOL bPaperSizeByPage);
	virtual void	SetPrintAsImage(BOOL bPrintAsImage);

	virtual void EnablePrintAnnot		(BOOL bEnable);
	virtual void	SetRangeMode	(int nRangeMode);
	virtual int		GetRangeMode	();
	virtual void	SetPrintPageArray(CWordArray& PageArray);
	virtual void	GetPrintPageArray(CWordArray& PageArray);

	virtual void    EnumPrinterName(CStringArray& arrPrintName);

	BOOL			IsQuietMode(){return m_bQuietMode;}
	iAmdEdt_PrintProvider* getPrintProvider(){return m_pProvider;}
	virtual void	SetbAutoCloseWnd(BOOL bAutoCloseWnd){m_bAutoCloseWnd = bAutoCloseWnd;}

	









	
	
	void CaptureUserSettings(CPDE_PrinterPageLayout& dst) const;

	
	
	
	
	
	void CapturePageOrder(CArray<int, int>& arrPageOrder) const;

	
	
	
	
	
	
	
	
	
	
	void ApplyBatchSettings(const CPDE_PrinterPageLayout& src, int nTrack,
	                        const CArray<int, int>* pPageOrder);

private:
	BOOL				m_bAutoCloseWnd;
	BOOL				m_bDoModal;
	BOOL				m_bCommandlineCall;
	CReader_PTProcess	m_PTProcess;
	CPDE_PrinterProcesser		m_PDFProcess;
	BOOL				m_bQuietMode;
	CPDE_PrinterDlg *m_pdlg;
	CPDE_QuietPrinter *m_pQuietPrinter;
	CPDE_PrinterPageLayout	m_Lyti;  
	iAmdEdt_PrintProvider * m_pProvider;


public:
	BOOL m_bOpenPDFFileSuccess;

};
