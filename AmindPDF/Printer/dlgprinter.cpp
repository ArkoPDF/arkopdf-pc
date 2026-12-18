

#include "pch.h"
#include "pdfprint.h"
#include "../MainFrm.h"
#include <math.h>
#include "dlgprinter.h"
#include "process.h"
#include "prt_define.h"
#include "../Amd_Language.h"
#include "../Amd_Register.h"

#include "../ui_style.h"
#include "../SkinMgr/SkinMgr.h"
#include "../widgets/editctrl.h"
#include "../dlgs_prompt.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif



CPDE_PrinterDlg::CPDE_PrinterDlg(CWnd* pParent ): CDialogEx(CPDE_PrinterDlg::IDD, pParent)
{
	
	
		


	m_bchkReversePages = FALSE;
	m_bchkAutoCenter = FALSE;
	m_bchkAutoRotate = FALSE;
	m_bchkCollate = FALSE; m_bchkCollate = FALSE;
	m_csPageRanges = _T("");
	m_bchkMonochrome = FALSE;
	m_bchkPrintGary = FALSE;    
	m_bchkBothSide = FALSE;     
	m_bSupportDuplex = FALSE;   
	

	
	
	m_Reader_DispMode  =0;	
	
	m_Reader_RotateMode=0;
	m_bHorzFacingEvent=FALSE;    
	m_bVertFacingEvent=FALSE;    
	m_pLyti=NULL;	
	m_bInit=FALSE;

	m_nCopies=1;
	m_bSnapShot=FALSE;
	
	m_bDoModal=FALSE;
	m_bIsEnableCollate = TRUE;

	m_dbCustomScale = 100.0;
	m_dbPageZoom = 100.0;
	

	m_bUncheckPaperBySize = FALSE;
	m_dbHeight = 0.00;
	m_dbWidth = 0.00;
	m_bRefreshWnd = TRUE;
	m_bPressReturnKey = FALSE;
	m_nPageOrderMode = PRINT_ORDER_HORZ;

	m_pdlgScale = NULL;
	m_pdlgTileLarge = NULL;
	m_pdlgMultiple = NULL;
	m_pdlgBooklet = NULL;

	m_bchkPrintAsImage = FALSE;
	m_bAutoCloseWnd = FALSE;
	m_hBgBrush = NULL;
	m_hViewBgBrush = NULL;
	m_pSelPagePane = NULL;

	m_bHoverCloseBtn = FALSE;
	m_nTitleHeight = 42;
	m_nFrameWidth = 4;
	m_bNCHovering = FALSE;
	m_bNCTracking = FALSE;
	m_bNcLBtnDown = FALSE;

	m_pMaskWnd = NULL;
	m_pEdtPageRange = NULL;
	m_pEdtCopies = NULL;

}

CPDE_PrinterDlg::~CPDE_PrinterDlg()
{

	
	DestroyPrintHandlingSonWnd();
}


void CPDE_PrinterDlg::DoDataExchange(CDataExchange* pDX)
{
	DDX_Control(pDX, IDOK, m_btnOK);
	DDX_Control(pDX, IDCANCEL, m_btnCancel);


	DDX_Control(pDX, IDC_BTN_RANGE_TIP, m_btnRangeTip);

	DDX_Control(pDX, IDC_PRT_BTN_PROPERTIES, m_btnProperties);
	DDX_Control(pDX, IDC_CHECK_COLLATE, m_btnCheckCollate);
	DDX_Control(pDX, IDC_CHCK_ZSB_PRINT_GRAY, m_btnCheckGray);
	DDX_Control(pDX, IDC_CHECK_PRINT_ASIMAGE, m_btnCheckAsImg);
	DDX_Control(pDX, IDC_PRT_CHECK_REVERSE_PAGES, m_btnCheckRevers);
	DDX_Control(pDX, IDC_CHECK_PRINT_DOUBLESIDED, m_btnCheckBothSide);
	DDX_Control(pDX, IDC_PRT_CHECK_AUTO_ROTATE, m_btnCheckAutoRotate);
	DDX_Control(pDX, IDC_PRT_CHECK_AUTO_CENTER, m_btnCheckAutoCenter);

	DDX_Control(pDX, IDC_PRT_RADIO_HANDLING_SIZE, m_btnScale);
	DDX_Control(pDX, IDC_PRT_RADIO_HANDLING_POSTER, m_btnTile);
	DDX_Control(pDX, IDC_PRT_RADIO_HANDLING_MUTIPLE, m_btnMultiple);
	DDX_Control(pDX, IDC_PRT_RADIO_HANDLING_BOOKLET, m_btnBooklet);
	
	
		

	
	DDX_Control(pDX, IDC_STATIC_VIEWAREA,        m_stcPreview);


	DDX_Control(pDX, IDC_PRT_STATIC_PREVIWER,      m_stcPTPreview);

	DDX_Check(pDX, IDC_PRT_CHECK_REVERSE_PAGES,         m_bchkReversePages);
	DDX_Check(pDX, IDC_PRT_CHECK_AUTO_CENTER,           m_bchkAutoCenter);
	DDX_Check(pDX, IDC_PRT_CHECK_AUTO_ROTATE,           m_bchkAutoRotate);
	DDX_Check(pDX, IDC_CHECK_COLLATE, m_bchkCollate);
	DDX_Check(pDX, IDC_CHCK_ZSB_PRINT_GRAY,			m_bchkPrintGary);
	



	
}

LRESULT CPDE_PrinterDlg::OnSelchangeComboTest(WPARAM wParam, LPARAM lParam)
{
	int ctrlID = (int)wParam;
	switch (ctrlID) {
	case IDC_COMBO_PRINTER_NAME:
		OnSelchangeComboPrinterName();
		break;
	case IDC_PRT_COMBO_COMMENTFORM:
		OnSelchangeComboPrintWhat();
		break;
	case IDC_PRT_COMBO_ODDEVEN:
		OnSelchangeComboSubset();
		break;
	case IDC_COMBO_PAGERANGE:
		OnSelChangePageRange();
		break;
	case IDC_COMBO_PAPERSIZE:
		OnSelChangePaper();
		break;
	case IDC_COMBO_PAPERDIRECT:
		OnSelChangePaperDirect();
		break;
	case IDC_COMBO_BOTHSIDEDIRECT:
		OnselChangeBothsizeInert();
		break;
	}
	return 0;
}


void CPDE_PrinterDlg::OnSelChangePageRange()
{
	CAmdEdt_DropItem* p = m_cmbPageRange.GetCurSel();
	if (p) {
		int id = p->GetItemData();
		switch (id)
		{
		case IDS_PRT_PAGERANGE_ALLPAGES:
			OnRadioRangeAll();
			break;
		case IDS_PRT_PAGERANGE_CURRENTPAGE:
			OnRadioRangeCurrentPage();
			break;
		case IDS_PRT_PAGERANGE_CURRENTVIEW:
		
			break;
		case IDS_PRT_PAGERANGE_CUSTOMIZE:
			OnRadioRangePages();
			break;
		default:
			break;
		}
	}
}

void CPDE_PrinterDlg::OnSelChangePaper()
{
	CAmdEdt_DropItem* p = m_cmbPaperSize.GetCurSel();
	if (p) {
		int type = p->GetItemData();

		PRINTERINFO * pPrinterInfo = this->GetCurrentPrinterInfo();
		if (!pPrinterInfo || !pPrinterInfo->pDevMode) {
			return;
		}
		pPrinterInfo->pDevMode->dmPaperSize = type;
		m_pLyti->SetPaperSize(type);
		this->UpdateDCInfo();
		
		this->GotoPage();
		
	}
}


void CPDE_PrinterDlg::OnSelChangePaperDirect()
{
	PRINTERINFO * pPrinterInfo = this->GetCurrentPrinterInfo();
	if (!pPrinterInfo || !pPrinterInfo->pDevMode) {
		return;
	}
	CAmdEdt_DropItem* p = m_cmbDirect.GetCurSel();
	if (p) {
		int d = p->GetItemData();
		pPrinterInfo->pDevMode->dmOrientation = d;
		m_pLyti->SetOrientation(d);
		this->UpdateDCInfo();
		this->GotoPage();
	}
	



















}
void CPDE_PrinterDlg::OnselChangeBothsizeInert()
{
	if (m_cmbPrinterName.GetCurSelItem() < 0) {
		return;
	}
	CString csPrinterName;
	m_cmbPrinterName.GetLBText(m_cmbPrinterName.GetCurSelItem(), csPrinterName);
	if (csPrinterName.IsEmpty()) {
		return;
	}
	PRINTERINFO * pPrinterInfo=this->m_pPTProcess->LookupPrinterInfo(csPrinterName);
	if(pPrinterInfo&&pPrinterInfo->pDevMode && pPrinterInfo->pDevMode->dmFields&DM_DUPLEX)
	{
		if(pPrinterInfo->pDevMode->dmDuplex!=DMDUP_SIMPLEX)
		{
			m_pLyti->SetDuplex(pPrinterInfo->pDevMode->dmDuplex);
		}					
	}
	else
	{		
		m_pLyti->SetDuplex(DMDUP_SIMPLEX);
	}

	
	if (pPrinterInfo&&pPrinterInfo->pDevMode && pPrinterInfo->pDevMode->dmFields&DM_DUPLEX && m_pLyti->GetZoomMode() == PRINT_ZOOM_MODE_BOOKLET)
	{
		pPrinterInfo->pDevMode->dmDuplex = DMDUP_VERTICAL;
		m_pLyti->SetDuplex(DMDUP_VERTICAL);
	}
}

BEGIN_MESSAGE_MAP(CPDE_PrinterDlg, CDialogEx)
	
	ON_WM_VSCROLL()
	ON_WM_MOUSEWHEEL()

	ON_MESSAGE(UMSG_COMBO_SEL_CHANGE, OnSelchangeComboTest)
	ON_COMMAND(ID_CMD_CHANGEPAGE, OnPageChanged)
		ON_WM_CREATE()

		ON_BN_CLICKED(IDC_PRT_CHECK_REVERSE_PAGES, OnCheckReversePages)
		ON_BN_CLICKED(IDC_CHECK_COLLATE, OnCheckCollate)
		ON_BN_CLICKED(IDC_PRT_BTN_PROPERTIES, OnButtonPrinterProperties)
		ON_BN_CLICKED(IDC_CHECK_PRINT_DOUBLESIDED, OnCheckBothSide)
	
		
	
		ON_EN_CHANGE(IDC_PRT_EDIT_COPIES, OnUpdateEditCopies)
		ON_BN_CLICKED(IDC_PRT_CHECK_AUTO_CENTER, OnCheckAutoCenter)
		ON_BN_CLICKED(IDC_PRT_CHECK_AUTO_ROTATE, OnCheckAutoRotate)
		ON_BN_CLICKED(IDC_CHCK_ZSB_PRINT_GRAY, OnCheckPrintGary)

		ON_BN_CLICKED(IDC_CHECK_PRINT_ASIMAGE,OnCheckPrintAsImage)
		ON_CBN_SELCHANGE(IDC_PRT_COMBO_ODDEVEN, OnSelchangeComboSubset)

	    ON_WM_PAINT()

		ON_BN_CLICKED(IDC_PRT_RADIO_PAGESEC, OnRadioRangePages)
		ON_EN_CHANGE(IDC_PRT_EDIT_PAGERANGE, OnChangeEditRangePages)
		ON_WM_DESTROY()
		ON_WM_VSCROLL()
		ON_BN_CLICKED(IDC_PRT_RADIO_HANDLING_SIZE, OnButtonPrintHandlingScale)
		ON_BN_CLICKED(IDC_PRT_RADIO_HANDLING_POSTER, OnButtonPrintHandlingTileLargePages)
		ON_BN_CLICKED(IDC_PRT_RADIO_HANDLING_MUTIPLE, OnButtonPrintHandlingMultiplePages)
		ON_BN_CLICKED(IDC_PRT_RADIO_HANDLING_BOOKLET, OnButtonPrintHandlingBooklet)
		
		
		
	
		
		ON_WM_SHOWWINDOW()
		
		ON_WM_SETFOCUS()
	ON_WM_CTLCOLOR()
	ON_WM_ERASEBKGND()

	ON_WM_SIZE()
	ON_WM_NCLBUTTONDOWN()
	ON_WM_NCLBUTTONUP()
	ON_WM_NCRBUTTONUP()
	ON_WM_NCRBUTTONDOWN()
	ON_WM_NCMOUSEMOVE()
	ON_WM_NCMOUSEHOVER()
	ON_WM_NCMOUSELEAVE()
	ON_WM_NCLBUTTONDBLCLK()
	ON_WM_NCCREATE()
	ON_WM_NCPAINT()
	ON_WM_NCCALCSIZE()
	ON_WM_NCACTIVATE()
	ON_WM_NCHITTEST()

	ON_BN_CLICKED(IDC_BTN_RANGE_TIP, &CPDE_PrinterDlg::OnBnClickedBtnRangeTip)



END_MESSAGE_MAP()



HBRUSH CPDE_PrinterDlg::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
{
	
	
	
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CRect rcClient;
	pWnd->GetClientRect(rcClient);
	if (nCtlColor == CTLCOLOR_STATIC) {
		UINT uID = pWnd->GetDlgCtrlID();
		if (uID == IDC_STATIC_PAGESIZE 
			|| uID == IDC_STATIC_DIRECT
			|| uID == IDC_STATIC_ODDEVEN
			|| uID == IDC_STATIC_COPIES) {
			pDC->FillSolidRect(rcClient, pSkinMgr->m_clrDlgBg.ToCOLORREF());
			
			pDC->SetTextColor(pSkinMgr->m_clrText91.ToCOLORREF());
		

		}
		else {
			pDC->FillSolidRect(rcClient, pSkinMgr->m_clrDlgBg.ToCOLORREF());
		}
		if (uID == IDC_STATIC_PRINTRANG
			|| uID == IDC_STATIC_PRINTMODE) {
			pDC->SelectObject(&m_fontItemTitle);
		}
		pDC->SetTextColor(pSkinMgr->m_clrText91.ToCOLORREF());
	}
	else if (nCtlColor == CTLCOLOR_EDIT || nCtlColor == CTLCOLOR_LISTBOX) {
		
		
		pDC->SetTextColor(pSkinMgr->m_clrDlgEditText.ToCOLORREF());
		pDC->SetBkColor(pSkinMgr->m_clrDlgEditBg.ToCOLORREF());
	
		return pSkinMgr->ApplyDlgField(pDC, pWnd->IsWindowEnabled());
	}

	if (NULL == m_hBgBrush) {
		m_hBgBrush = ::CreateSolidBrush(pSkinMgr->m_clrDlgBg.ToCOLORREF());
	}
	return m_hBgBrush;

}


void CPDE_PrinterDlg::OnDestroy()
{
	CDialogEx::OnDestroy();
	m_bDoModal=FALSE;
	if (m_hBgBrush) {
		::DeleteObject(m_hBgBrush);
		m_hBgBrush = NULL;
	}
	if (m_hViewBgBrush) {
		::DeleteObject(m_hViewBgBrush);
		m_hViewBgBrush = NULL;
	}
	if (m_fontItemTitle.GetSafeHandle()) {
		m_fontItemTitle.DeleteObject();
	}



	if (m_pSelPagePane) {
		m_pSelPagePane->DestroyWindow();
		delete m_pSelPagePane;
		m_pSelPagePane = NULL;
	}
	if (m_Rgn.GetSafeHandle()) {
		m_Rgn.DeleteObject();
	}
	if (m_pMaskWnd) {
		m_pMaskWnd->DestroyWindow();
		delete m_pMaskWnd;
		m_pMaskWnd = NULL;
	}
	if (m_pEdtPageRange) {
		m_pEdtPageRange->DestroyWindow();
		delete m_pEdtPageRange;
		m_pEdtPageRange = NULL;
	}
	if (m_pEdtCopies) {
		m_pEdtCopies->DestroyWindow();
		delete m_pEdtCopies;
		m_pEdtCopies = NULL;
	}
	int n = m_lsIcons.GetSize();
	for (int i = 0; i < n; i++) {
		IPDF_DIBitmap* p = m_lsIcons[i];
		if (p) {
			p->Release();
		}
	}
	m_lsIcons.RemoveAll();
} 

CString CPDE_PrinterDlg::LoadUnitString(int nUnitType)
{
	return L"PrinterDlg::LoadUnitString";
}


void CPDE_PrinterDlg::GotoPage()
{	
	if(!this->m_bInit) 
		return;	
	
	
	if(!EnumPage_Visible()) 
		return;
	UpdatePaperBySizeInfo();
	
	EnumPage_Info();
	
	EnumPage_AutoRotate();
	MovePreview();


	CRect rcPTPreview;
	this->m_stcPTPreview.GetWindowRect(rcPTPreview);
	this->ScreenToClient(rcPTPreview);
	
		
	m_stcPTPreview.GotoPage();			
	this->InvalidateRect(rcPTPreview);
	this->UpdateWindow();
	
	this->EnableReverse();              
	this->EnableCollate();	            
	this->EnableNavigative();			
	if(m_pLyti->m_PageList.GetSize()==0){  
		return;
	}


	CRect rcSep;
	GetDlgItem(IDC_STATIC_SEP1)->GetWindowRect(&rcSep);
	ScreenToClient(&rcSep);
	InvalidateRect(&rcSep);












	
	
	
	

	
	return;	
}


BOOL CPDE_PrinterDlg::AlterRangPagesDots(CString& edtRangePages,CStringArray& pArray)
{
	if (!IsRangePagesCorrect(edtRangePages)) 
	{
		CString str;
		str.Format(L"1-%ld", m_pLyti->GetPageCount());
		pArray.Add(str);
		return FALSE;
	}
	
	int flag=0;
	for (int j=0; j<edtRangePages.GetLength(); j++)
	{
		if (edtRangePages.GetAt(j)==',')
		{
			CString str=edtRangePages.Mid(flag,j-flag);
			flag = j+1;
			pArray.Add(str);
		}
		if (j==edtRangePages.GetLength()-1)
		{
			if(edtRangePages.GetAt(j) != ',')
			{	
				CString str1 = edtRangePages.Mid(flag,j-flag+1);
				pArray.Add(str1);
			}
		}
	}
	return TRUE;
}

BOOL CPDE_PrinterDlg::MakePagesCorrect(CString& edtRangePages, CStringArray& pAlteredRangePages)
{
	int nCount = pAlteredRangePages.GetSize();
	for(int i=0; i<nCount; i++)
	{
		CString RangePages = pAlteredRangePages[i];
		int nPos = 0;
		int nPageFrom = 0, nPageTo = 0;
		nPos = RangePages.Find('-');
		if(nPos >= 0)
		{
			nPageFrom = _wtoi(RangePages.Mid(0,nPos));
			nPageTo = _wtoi(RangePages.Right(RangePages.GetLength()-nPos-1));
			int nPageCount = 0;
			if(nPageTo >= nPageFrom)
				nPageCount = nPageTo - nPageFrom + 1;
			else
				nPageCount = nPageFrom - nPageTo + 1;
			
			if (nPageCount<=0 || nPageFrom<=0 || nPageTo<=0 || nPageCount>m_pLyti->GetPageCount() 
				|| nPageTo>m_pLyti->GetPageCount() || nPageFrom>m_pLyti->GetPageCount())	
			{
				CString str;
				str.Format(L"1-%ld", m_pLyti->GetPageCount());
				pAlteredRangePages.RemoveAll();
				pAlteredRangePages.Add(str);
				return FALSE;
			}
		}
		else
		{
			nPageTo = _wtoi(RangePages) - 1;
			if(nPageTo<0 || nPageTo>m_pLyti->GetPageCount()-1)
			{
				CString str;
				str.Format(L"1-%ld", m_pLyti->GetPageCount());
				pAlteredRangePages.RemoveAll();
				pAlteredRangePages.Add(str);
				return FALSE;
			}
		}
		
		RangePages = L"";
	}
	return TRUE;
}

BOOL CPDE_PrinterDlg::IsPagesCorrect(CString& edtRangePages)
{
	CStringArray pAlteredRangePages;
	if(!AlterRangPagesDots(edtRangePages,pAlteredRangePages))  
		return FALSE;
	int nCount = pAlteredRangePages.GetSize();
	for(int i=0; i<nCount; i++)
	{
		CString RangePages = pAlteredRangePages[i];
		int nPos = 0;
		int nPageFrom = 0, nPageTo = 0;
		nPos = RangePages.Find('-');
		if(nPos >= 0)
		{
			nPageFrom = _wtoi(RangePages.Mid(0,nPos));
			nPageTo = _wtoi(RangePages.Right(RangePages.GetLength()-nPos-1));
			int nPageCount = 0;
			if(nPageTo >= nPageFrom)
				nPageCount = nPageTo - nPageFrom + 1;
			else
				nPageCount = nPageFrom - nPageTo + 1;
			
			if (nPageCount<=0 || nPageFrom<=0 || nPageTo<=0 || nPageCount>m_pLyti->GetPageCount() 
				|| nPageTo>m_pLyti->GetPageCount() || nPageFrom>m_pLyti->GetPageCount())	
			{
				return FALSE;
			}
		}
		else
		{
			 nPageTo = _wtoi(RangePages) - 1;
			 if(nPageTo<0 || nPageTo>m_pLyti->GetPageCount()-1)
			 {
				 return FALSE;
			 }
		}
	
		RangePages = L"";
	}
	return TRUE;
}



void CPDE_PrinterDlg::AlterPagesToPTRangePages(CStringArray& pAlteredRangePages)
{
	int nCount = pAlteredRangePages.GetSize();
	m_pLyti->ClearPageList(m_pLyti->m_PageList);
	for(int i=0; i<nCount; i++)
	{
		CString RangePages = pAlteredRangePages[i];
		int nPos = 0;
		int nPageFrom = 0, nPageTo = 0;
		nPos = RangePages.Find('-');
		
		if(nPos >= 0)
		{
			nPageFrom = _wtoi(RangePages.Mid(0,nPos))-1;
			nPageTo = _wtoi(RangePages.Right(RangePages.GetLength()-nPos-1))-1;
			if(nPageFrom<0 || nPageFrom>m_pLyti->GetPageCount() || nPageTo<0 || nPageTo>m_pLyti->GetPageCount())
			{
				nPageFrom = 0;
				nPageTo = m_pLyti->GetPageCount()-1;
			}
			int nPageCount = 0;
			int nPage = nPageFrom;
			if(nPageTo >= nPageFrom)
				nPageCount = nPageTo - nPageFrom + 1;
			else
				nPageCount = nPageFrom - nPageTo + 1;
			for(int j=0; j<nPageCount; j++)
			{
				CReader_PTPage* pPTPage = m_pLyti->NewPTPage(nPage);
				if(pPTPage) 
				{
					pPTPage->m_nPageIndex = nPage;
					pPTPage->m_bPVVisible=FALSE;
					if(nPageTo >= nPageFrom)
						nPage++;
					else
						nPage--;
				}
			}
		}
		else
		{
			int nPage = _wtoi(RangePages) - 1;
			if(nPage<0 || nPage>m_pLyti->GetPageCount())
			{
				nPage = 0;
			}
			CReader_PTPage* pPTPage = m_pLyti->NewPTPage(nPage);
			if(pPTPage) 
			{
				pPTPage->m_nPageIndex = nPage;
				pPTPage->m_bPVVisible=FALSE;
			}
		}
		RangePages = L"";
	}
}

BOOL CPDE_PrinterDlg::IsInputPagesCorrect(CString& edtRangePages)
{
	
	CStringArray pArray;
	int flag=0;
	for (int j=0; j<edtRangePages.GetLength(); j++)
	{
		if (edtRangePages.GetAt(j)==',')
		{
			CString str=edtRangePages.Mid(flag,j-flag);
			flag = j+1;
			pArray.Add(str);
		}
		if (j==edtRangePages.GetLength()-1)
		{
			if(edtRangePages.GetAt(j) != ',')
			{	
				CString str1 = edtRangePages.Mid(flag,j-flag+1);
				pArray.Add(str1);
			}
		}
	}
	
	CString csPagesFormat;
	CString csPageFrom;
	CString csPageTo;
	int nCount = pArray.GetSize();
	for(int i=0; i<nCount; i++)
	{
		CString RangePages = pArray[i];
		int nPos = 0;
		int nPageFrom = 0, nPageTo = 0;
		nPos = RangePages.Find('-');
		if(nPos >= 0)
		{
			csPageFrom = RangePages.Mid(0,nPos);
			int nFrom=m_pReader_PrintProvider?m_pReader_PrintProvider->GetPageIndexByLabel(csPageFrom):-2;
			if (nFrom==-1) 
				nPageFrom = _wtoi(csPageFrom);
			else
				nPageFrom = nFrom+1;
		
			csPageTo = RangePages.Right(RangePages.GetLength()-nPos-1);
			nFrom=m_pReader_PrintProvider?m_pReader_PrintProvider->GetPageIndexByLabel(csPageTo):-2;
			if (nFrom==-1) 
				nPageTo = _wtoi(csPageTo);
			else
				nPageTo = nFrom+1;

			int nPageCount = 0;
			if(nPageTo >= nPageFrom)
				nPageCount = nPageTo - nPageFrom + 1;
			else
				nPageCount = nPageFrom - nPageTo + 1;

			if (nPageCount<=0 || nPageFrom<=0 || nPageTo<=0 || nPageCount>m_pLyti->GetPageCount() 
				|| nPageTo>m_pLyti->GetPageCount() || nPageFrom>m_pLyti->GetPageCount())	
			{
				return FALSE;
			}
			RangePages.Format(L"%d-%d",nPageFrom,nPageTo);
		}
		else
		{
			csPageTo = RangePages;
			int nTo =m_pReader_PrintProvider?m_pReader_PrintProvider->GetPageIndexByLabel(csPageTo):-2;
			if (nTo==-1) 
				nPageTo = _wtoi(csPageTo)-1;
			else
				nPageTo = nTo+1;
			if(nPageTo<0 || nPageTo>m_pLyti->GetPageCount())
			{
				return FALSE;
			}
			if (nTo==-1)
				nPageTo++;
			RangePages.Format(L"%d",nPageTo);
		}
		csPagesFormat += RangePages;
		if (i!=nCount-1)
			csPagesFormat += L",";
		RangePages = L"";
		csPageFrom = L"";
		csPageTo = L"";
	}
	edtRangePages = csPagesFormat;
	return TRUE;
}

BOOL CPDE_PrinterDlg::IsRangePagesCorrect(CString& edtRangePages)
{
	if (this->m_pLyti->GetRangeMode()==PRINT_RANGE_PAGES){ 

		if (edtRangePages==L""||edtRangePages[0]==L'-'||edtRangePages[0]==L','||
			edtRangePages[edtRangePages.GetLength()-1]==L'-') 
		{
			
			return FALSE;
		}
		if (m_pReader_PrintProvider?m_pReader_PrintProvider->IsUseLogicalLabel():0){ 
			
			return IsInputPagesCorrect(edtRangePages);
		}
		for (int i=0;i<edtRangePages.GetLength();i++)
		{
			if (edtRangePages[i]!='1' && edtRangePages[i]!='2' &&
				edtRangePages[i]!='3' && edtRangePages[i]!='4' &&
				edtRangePages[i]!='5' && edtRangePages[i]!='6' &&
				edtRangePages[i]!='7' && edtRangePages[i]!='8' &&
				edtRangePages[i]!='9' && edtRangePages[i]!='0' &&
				edtRangePages[i]!=',' && edtRangePages[i]!='-' && 
				edtRangePages[i]!=' ')
			{
				
				return FALSE;
			}
		}
		for (int j=1;j<edtRangePages.GetLength()-1;j++)
		{
			if (edtRangePages[j]==','||edtRangePages[j]=='-')
			{
				if ((edtRangePages[j-1]!='1' && edtRangePages[j-1]!='2' &&
					edtRangePages[j-1]!='3' && edtRangePages[j-1]!='4' &&
					edtRangePages[j-1]!='5' && edtRangePages[j-1]!='6' &&
					edtRangePages[j-1]!='7' && edtRangePages[j-1]!='8' &&
					edtRangePages[j-1]!='9' && edtRangePages[j-1]!='0' && 
					edtRangePages[j-1]!=' ') ||
					(edtRangePages[j+1]!='1' && edtRangePages[j+1]!='2' &&
					edtRangePages[j+1]!='3' && edtRangePages[j+1]!='4' &&
					edtRangePages[j+1]!='5' && edtRangePages[j+1]!='6' &&
					edtRangePages[j+1]!='7' && edtRangePages[j+1]!='8' &&
					edtRangePages[j+1]!='9' && edtRangePages[j+1]!='0' && 
					edtRangePages[j+1]!=' '))
				{
					
					return FALSE;
				}
			} 
		}
	}
	return TRUE;
}


CString  CPDE_PrinterDlg::FormatDocumentSize()
{
	
	CPDE_PrinterFormat mat;
	int page_index=this->m_pLyti->GetPageIndex();
	if (m_pLyti->m_PageList.GetAt(page_index)->m_nPageIndex == -1)
	{
		
		page_index++;
		if (page_index>=m_pLyti->m_PageList.GetSize())
		{
			return L"";
		}
		ASSERT(page_index<m_pLyti->m_PageList.GetSize());
	}
	int nUnitType = iAmdEdt_PrintProvider::GetDocUnit();
	double dbHeight;
	double dbWidth;
	if (m_pLyti->GetRangeMode()==PRINT_RANGE_CURRENT_VIEW)
	{
		dbHeight = ChangeUnit(m_rcReaderView.top - m_rcReaderView.bottom, UNIT_POINT,nUnitType,this->m_pLyti->GetScreenDpi_Y());
		dbWidth = ChangeUnit(m_rcReaderView.right - m_rcReaderView.left, UNIT_POINT,nUnitType,this->m_pLyti->GetScreenDpi_X());
	}
	else
	{
		dbHeight = ChangeUnit(GetPageHeight_point(page_index),UNIT_POINT,nUnitType,this->m_pLyti->GetScreenDpi_Y());
		dbWidth = ChangeUnit(GetPageWidth_point(page_index),UNIT_POINT,nUnitType,this->m_pLyti->GetScreenDpi_X());
	}
	
	
	CString csHeight=mat.FormatSize(dbHeight);
	CString csWidth =mat.FormatSize(dbWidth);
	
	if(m_pReader_PrintProvider)
	{
		iAmdEdt_PrintProvider::GetFormatSymbolString((LPWSTR)(LPCWSTR)csHeight,FALSE);
		iAmdEdt_PrintProvider::GetFormatSymbolString((LPWSTR)(LPCWSTR)csWidth,FALSE);
	}

	
	CString strUnit = iAmdEdt_PrintProvider::LoadUnitString(nUnitType);
	return csWidth + L" x "+ csHeight + L" "+ strUnit;	 
}


CString CPDE_PrinterDlg::FormatMarginsSize(float fMargins,BOOL bePrint)
{
	int nUnitType = iAmdEdt_PrintProvider::GetDocUnit();;
	float fMarginsChange=0.00;
	if (!bePrint)
		fMarginsChange= ChangeUnit(fMargins,UNIT_INCH,nUnitType,this->m_pLyti->GetScreenDpi_Y());
	else
		fMarginsChange= ChangeUnit(fMargins,nUnitType,UNIT_INCH,this->m_pLyti->GetScreenDpi_Y());

	CString csMargins;
	if (!bePrint)
	{
		if (nUnitType==UNIT_POINT||nUnitType==UNIT_MM)
			csMargins.Format(L"%0.1f",fMarginsChange);
		else if (nUnitType==UNIT_CM||nUnitType==UNIT_PICA)
			csMargins.Format(L"%0.2f",fMarginsChange);
		else
			csMargins.Format(L"%0.3f",fMarginsChange);
	}
	else
		csMargins.Format(L"%lf",fMarginsChange);
	return csMargins;
}

CString  CPDE_PrinterDlg::FormatPaperSize()
{	
	CPDE_PrinterFormat mat;
	int nUnitType = iAmdEdt_PrintProvider::GetDocUnit();
	double dbHeight = ChangeUnit(m_pLyti->GetPaperHeight_Inch(),UNIT_INCH,nUnitType,m_pLyti->GetPrinterDpi_Y());
	double dbWidth = ChangeUnit(m_pLyti->GetPaperWidth_Inch(),UNIT_INCH,nUnitType,m_pLyti->GetPrinterDpi_X());
	CString csHeight=mat.FormatSize(dbHeight);
	CString csWidth =mat.FormatSize(dbWidth);
	if(m_pReader_PrintProvider)
	{
		iAmdEdt_PrintProvider::GetFormatSymbolString((LPWSTR)(LPCWSTR)csHeight,FALSE);
		iAmdEdt_PrintProvider::GetFormatSymbolString((LPWSTR)(LPCWSTR)csWidth,FALSE);
	}
	CString strUnit = iAmdEdt_PrintProvider::LoadUnitString(nUnitType);
	return csWidth +L" x "+csHeight + L" " + strUnit;	 
}


void   CPDE_PrinterDlg::EnableReverse()
{	
	int nCount = m_pLyti->m_PageList.GetSize();
	CWnd * pWnd=GetDlgItem(IDC_PRT_CHECK_REVERSE_PAGES);
	if(nCount<=1)
	{
		pWnd->EnableWindow(FALSE);	
	}
	else
	{
		pWnd->EnableWindow(TRUE);	
	}
	return;
}


void CPDE_PrinterDlg::OnCheckCollate()
{
	
	m_bchkCollate = m_btnCheckCollate.GetCheck() == BST_CHECKED;
	this->m_pLyti->SetCollate(m_bchkCollate);
}


void CPDE_PrinterDlg::EnableCollate()
{	
	
}


void CPDE_PrinterDlg::InitCopies(CString csPrinterName)
{
	PRINTERINFO * pPrinterInfo=this->m_pPTProcess->LookupPrinterInfo(csPrinterName);
	if(pPrinterInfo&&pPrinterInfo->pDevMode && pPrinterInfo->pDevMode->dmFields&DM_COPIES)
	{	
		
		m_pEdtCopies->SetInt(pPrinterInfo->pDevMode->dmCopies);
		m_pLyti->SetCopy(pPrinterInfo->pDevMode->dmCopies);
	}
	else
	{
		
		
		m_pEdtCopies->SetInt(1);
		m_pLyti->SetCopy(1);
	}	
	this->m_pLyti->IsInitCopy=TRUE;
}


void CPDE_PrinterDlg::InitCollate(CString csPrinterName)
{
	
	
	PRINTERINFO * pPrinterInfo = this->m_pPTProcess->LookupPrinterInfo(csPrinterName);
	CWnd * pWnd = this->GetDlgItem(IDC_CHECK_COLLATE);
	if (pPrinterInfo&&pPrinterInfo->pDevMode && pPrinterInfo->pDevMode->dmFields&DM_COLLATE)
	{
		pWnd->EnableWindow(TRUE);
		if (pPrinterInfo->pDevMode->dmCollate == DMCOLLATE_TRUE)
		{
			this->m_bchkCollate = TRUE;
			this->m_bIsEnableCollate = TRUE;
		}
		else if (pPrinterInfo->pDevMode->dmCollate == DMCOLLATE_FALSE)
		{
			this->m_bchkCollate = FALSE;
			this->m_bIsEnableCollate = TRUE;
		}
	}
	else {
		pWnd->EnableWindow(FALSE); 
		this->m_bchkCollate = FALSE;
		this->m_bIsEnableCollate = FALSE;
	}
	m_pLyti->SetCollate(m_bchkCollate);

	this->UpdateData(FALSE);
	this->m_pLyti->IsInitCollate = TRUE;
	m_btnCheckCollate.SetCheck(m_bchkCollate ? BST_CHECKED : BST_UNCHECKED);
}


















void CPDE_PrinterDlg::InitDuplex(CString csPrinterName)
{
	PRINTERINFO * pPrinterInfo=this->m_pPTProcess->LookupPrinterInfo(csPrinterName);
	
	m_bSupportDuplex = (pPrinterInfo && pPrinterInfo->pDevMode && (pPrinterInfo->pDevMode->dmFields & DM_DUPLEX)) ? TRUE : FALSE;

	if(m_bSupportDuplex)
	{
		if(pPrinterInfo->pDevMode->dmDuplex!=DMDUP_SIMPLEX)
		{
			m_pLyti->SetDuplex(pPrinterInfo->pDevMode->dmDuplex);
		}
	}
	else
	{
		m_pLyti->SetDuplex(DMDUP_SIMPLEX);
	}

	
	if (m_bSupportDuplex && m_pLyti->GetZoomMode() == PRINT_ZOOM_MODE_BOOKLET)
	{
		pPrinterInfo->pDevMode->dmDuplex = DMDUP_VERTICAL;
		m_pLyti->SetDuplex(DMDUP_VERTICAL);
	}

	SyncBothSideUI();
}





void CPDE_PrinterDlg::SyncBothSideUI()
{
	
	m_btnCheckBothSide.SetCheck(m_bchkBothSide ? BST_CHECKED : BST_UNCHECKED);
	
	m_cmbBothSideDirect.EnableWindow(m_bchkBothSide);
}


void CPDE_PrinterDlg::DoOnePrintPass()
{
	if(m_pPDFProcess->GetPDFDocument())
	{
		if(m_pLyti->GetDisplayProgress())
		{
			CPDE_PrinterProgressCtrl* pDlgPTProgress = new CPDE_PrinterProgressCtrl(this);
			pDlgPTProgress->DoModal();
			delete pDlgPTProgress;
		}
		else
		{
			PrintPDFFile(m_pPTDC->m_hDC,m_pLyti->GetCopy(),m_pLyti->GetCollate());
		}
	}
}






void CPDE_PrinterDlg::SelectSheetsForDuplex(CArray<CReader_PTPage*,CReader_PTPage*>& arrAll,int nPerSheet,int nParity,BOOL bReverse)
{
	if(nPerSheet<=0)
		nPerSheet=1;
	int nCount=arrAll.GetSize();
	int nSheets=(nCount+nPerSheet-1)/nPerSheet;
	m_pLyti->m_PageList.RemoveAll();
	for(int k=0;k<nSheets;k++)
	{
		int nSheet = bReverse ? (nSheets-1-k) : k;
		if(nSheet%2!=nParity)
			continue;
		for(int j=0;j<nPerSheet;j++)
		{
			int nIdx=nSheet*nPerSheet+j;
			if(nIdx<nCount)
				m_pLyti->m_PageList.Add(arrAll[nIdx]);
		}
	}
	m_pLyti->SetPaperIndex(0);
	m_pLyti->SetPageIndex(0);
}



static const BOOL  g_bManualDuplexReverseSecondPass = TRUE;




BOOL CPDE_PrinterDlg::DoManualDuplex()
{
	int nPerSheet = m_pLyti->CalcPagesPerSheet(PRINT_PAGE_COUNT_ALL);
	if(nPerSheet<=0)
		nPerSheet=1;
	int nCount=m_pLyti->m_PageList.GetSize();
	int nSheets=(nCount+nPerSheet-1)/nPerSheet;
	if(nSheets<2)   
		return FALSE;

	
	CArray<CReader_PTPage*,CReader_PTPage*> arrAll;
	for(int i=0;i<nCount;i++)
		arrAll.Add(m_pLyti->m_PageList.GetAt(i));

	int nFlip=DMDUP_VERTICAL;
	CAmdEdt_DropItem* pFlip=m_cmbBothSideDirect.GetCurSel();
	if(pFlip && pFlip->GetItemData()==DMDUP_HORIZONTAL)
		nFlip=DMDUP_HORIZONTAL;

	
	SelectSheetsForDuplex(arrAll,nPerSheet,0,FALSE);
	DoOnePrintPass();

	
	CString csFlip=CAmdEdt_LanguageMgr::LoadString("AmindPDF",(nFlip==DMDUP_HORIZONTAL)?IDS_FLIP_SHORT:IDS_FLIP_LONG);
	if(csFlip.IsEmpty())
		csFlip=(nFlip==DMDUP_HORIZONTAL)?L"short edge":L"long edge";
	CString csTip=CAmdEdt_LanguageMgr::LoadString("AmindPDF",IDS_PRT_MANUAL_DUPLEX_TIP);
	if(csTip.IsEmpty())   
		csTip=L"Side 1 is done.\nFlip the paper (%s) and put it back, then click OK to print side 2. Cancel stops after side 1.";
	CString csMsg;
	csMsg.Format(csTip,(LPCTSTR)csFlip);
	if(iAmdEdt_PrintProvider::ShowMessageBox(csMsg,MB_OKCANCEL|MB_ICONINFORMATION)!=IDOK)
	{
		
		m_pLyti->m_PageList.RemoveAll();
		for(int i=0;i<nCount;i++)
			m_pLyti->m_PageList.Add(arrAll[i]);
		return TRUE;
	}

	
	SelectSheetsForDuplex(arrAll,nPerSheet,1,g_bManualDuplexReverseSecondPass);
	DoOnePrintPass();

	
	m_pLyti->m_PageList.RemoveAll();
	for(int i=0;i<nCount;i++)
		m_pLyti->m_PageList.Add(arrAll[i]);
	m_pLyti->SetPaperIndex(0);
	m_pLyti->SetPageIndex(0);
	return TRUE;
}









void CPDE_PrinterDlg::InitMonochrome(CString csPrinterName)
{
	BOOL bPrinterMonoOnly = FALSE;   
	PRINTERINFO * pPrinterInfo=this->m_pPTProcess->LookupPrinterInfo(csPrinterName);
	if(pPrinterInfo&&pPrinterInfo->pDevMode && pPrinterInfo->pDevMode->dmFields&DM_COLOR)
	{
		if(pPrinterInfo->pDevMode->dmColor==DMCOLOR_MONOCHROME)
		{
			bPrinterMonoOnly=TRUE;
		}
	}
	
	if(bPrinterMonoOnly)
	{
		this->m_pLyti->SetPrintGray(TRUE);
	}
	this->m_bchkMonochrome=bPrinterMonoOnly;   
	this->m_pLyti->SetMonochrome(m_bchkMonochrome);

	this->m_bchkPrintGary=this->m_pLyti->IsPrintGray();
	this->UpdateData(FALSE);
	m_btnCheckGray.SetCheck(m_bchkPrintGary ? BST_CHECKED : BST_UNCHECKED);
}


void CPDE_PrinterDlg::ShowScaling()
{	
	
	CPDE_PrinterFormat mat;	
    CString csScale,csTemp;
	csTemp.Format(L"%0.2lf",this->GetPrintScale()*100);
	csScale=mat.DelZero(csTemp)+L"%";
	
	if(m_pReader_PrintProvider)
		iAmdEdt_PrintProvider::GetFormatSymbolString((LPWSTR)(LPCWSTR)csScale,FALSE);
	this->m_edtMagnification.SetWindowText(csScale);
	if(m_pLyti->GetScaleType()!=PRINT_ZOOM_MODE_CUSTOM_SCALES && m_pLyti->GetScaleType()!=PRINT_ZOOM_MODE_TILE_LARGE_PAGES)
	{
		for(int i=0;i<CUSTOM_RNAGE_LINE_COUNT-1;i++)		
				csScale+=L"\r\n";	
		if (m_pdlgScale->GetSafeHwnd()){
			m_pdlgScale->SetWindowTextCustomScale(csScale);
		}
	}
	return;
}


double CPDE_PrinterDlg::GetPrintScale()
{ 
    if(m_pPDFProcess->GetPDFDocument())
		return CPDE_PrinterBasePrinter::GetPrintScale(this->m_pLyti->GetPageIndex());
	return m_pLyti->GetLayoutScale(); 
}


CString CPDE_PrinterDlg::GetCurrentPrinterName()
{
	if(this->m_cmbPrinterName.GetCount()<=0) return L"";
	CString csPrinterName = L"";
	this->m_cmbPrinterName.GetLBText(this->m_cmbPrinterName.GetCurSelItem(),csPrinterName);
	CString wPrintName(csPrinterName);
	return wPrintName;
}


CDC*  CPDE_PrinterDlg::GetCurrentPrinterDC()
{
	CString csPrinterName=this->GetCurrentPrinterName();
	if(!csPrinterName.IsEmpty()) {
		CDC* pDC = m_pPTProcess->GetPrinterDC(csPrinterName);
		
 		PRINTERINFO * pPrinterInfo= m_pPTProcess->LookupPrinterInfo(csPrinterName);
 		if(pPrinterInfo && pPrinterInfo->pDevMode->dmPaperSize){
 			m_DefaultPaperSize = pPrinterInfo->pDevMode->dmPaperSize;
 		}
		return pDC;
	}
	return NULL;
}


PRINTERINFO * CPDE_PrinterDlg::GetCurrentPrinterInfo()
{
	CString csPrinterName=this->GetCurrentPrinterName();
    return this->m_pPTProcess->LookupPrinterInfo(csPrinterName);
}
















static BOOL _GetPaperSize(int nType, float& w, float& h) {
	switch (nType)
	{
	case DMPAPER_LETTER:
		w = 8.5f;h = 11.f;
		break;
	case DMPAPER_TABLOID:
		w = 11.f;h = 17.f;
		break;
	case DMPAPER_LEDGER:
		w = 17.f;h = 11.f;
		break;
	case DMPAPER_LEGAL:
		w = 8.5f;h = 14.f;
		break;
	case DMPAPER_A2:
		w = 420 * 0.03937f;h = 594 * 0.03937;
		break;
	case DMPAPER_A3:
		w = 297 * 0.03937f;h = 420 * 0.03937;
		break;
	case DMPAPER_A4:
		w = 210 * 0.03937f;h = 297 * 0.03937;
		break;
	case DMPAPER_A5:
		w = 148 * 0.03937f;h = 210 * 0.03937;
		break;
	case DMPAPER_B4:
		w = 250 * 0.03937f;h = 354 * 0.03937;
		break;
	case DMPAPER_B5:
		w = 182 * 0.03937f;h = 257 * 0.03937;
		break;
	default:
		return FALSE;
		break;
	}
	return TRUE;
}

BOOL CPDE_PrinterDlg::UpdateDCInfo()
{
	
	m_pPTDC = this->GetCurrentPrinterDC();
	if(m_pPTDC){
		m_pLyti->SetPrinterDpi_Y(m_pPTDC->GetDeviceCaps(LOGPIXELSY));
		m_pLyti->SetPrinterDpi_X(m_pPTDC->GetDeviceCaps(LOGPIXELSX));
		
		m_pLyti->SetPaperWidth  (m_pPTDC->GetDeviceCaps(PHYSICALWIDTH));
		m_pLyti->SetPaperHeight (m_pPTDC->GetDeviceCaps(PHYSICALHEIGHT));
	
	
	
	

		m_pLyti->SetPaperOffsetX(m_pPTDC->GetDeviceCaps(PHYSICALOFFSETX));
		m_pLyti->SetPaperOffsetY(m_pPTDC->GetDeviceCaps(PHYSICALOFFSETY));	
	}
	else
	{
		DisableAllWindows();
		m_cmbPrinterName.EnableWindow(TRUE);
		CString strWarn = L"The current printing driver is not available. Please reinstall this printing driver or choose other printing drivers!";
		iAmdEdt_PrintProvider::ShowMessageBox(strWarn,MB_OK);
		return FALSE;
	}
	
	return TRUE;
}


void CPDE_PrinterDlg::DrawArrow(CDC *pDC,CPoint start, CPoint end, int nBlank)
{
	double slopy , cosy , siny;
	double Par = PRINT_ARROW_LENGTH;
	slopy = atan2( (float)( start.y - end.y ),(float)( start.x - end.x ) );
	cosy = cos( slopy );
	siny = sin( slopy );	
	
	CPoint ptBlankFront,ptBlankBack;
	pDC->MoveTo( start );
	if(start.y == end.y ){
		  ptBlankFront.x = start.x + abs(end.x-start.x)/2-nBlank/2-2;
		  ptBlankFront.y = start.y;
		  ptBlankBack.x = start.x + abs(end.x-start.x)/2+nBlank/2+2;
		  ptBlankBack.y = start.y;
	}
	else
	{
		ptBlankFront.x = start.x;
		ptBlankFront.y = start.y + abs(end.y-start.y)/2-nBlank/2-2;
		ptBlankBack.y = start.y + abs(end.y-start.y)/2+nBlank/2+2;
		ptBlankBack.x = start.x;
	}
	pDC->LineTo(ptBlankFront);
	pDC->MoveTo(ptBlankBack);
	pDC->LineTo(end);

	
	
	pDC->MoveTo( start);
	int x1=start.x + int( - Par * cosy - ( Par / 2.0 * siny ) );
	int y1=start.y + int( - Par * siny + ( Par / 2.0 * cosy ) ) ;
	pDC->LineTo( x1,y1);
	int x2=start.x + int( - Par * cosy + ( Par / 2.0 * siny ) );
	int y2=start.y - int( Par / 2.0 * cosy + Par * siny )  ;
	pDC->MoveTo( x2,y2);
	pDC->LineTo( start );	
	
	pDC->MoveTo( end );
	pDC->LineTo( end.x + int( Par * cosy - ( Par / 2.0 * siny ) ),
		end.y + int( Par * siny + ( Par / 2.0 * cosy ) ) );
	pDC->MoveTo( end.x + int( Par * cosy + Par / 2.0 * siny ),
		end.y - int( Par / 2.0 * cosy - Par * siny ) );
	pDC->LineTo( end );	
}


void CPDE_PrinterDlg::DrawSpiltLine(CDC *pDC,CPoint start, CPoint end)
{ 
	
	if(start.x !=end.x && end.y!= end.y) return;
	if(start.x!=end.x){ 
		pDC->MoveTo(start.x,start.y-PRINT_SPLIT_LENGTH/2);
		pDC->LineTo(start.x,start.y+PRINT_SPLIT_LENGTH/2);
		pDC->MoveTo(end.x,end.y-PRINT_SPLIT_LENGTH/2);
		pDC->LineTo(end.x,end.y+PRINT_SPLIT_LENGTH/2);	
	}
	else if(start.y!=end.y){

		pDC->MoveTo(start.x-PRINT_SPLIT_LENGTH/2,start.y);
		pDC->LineTo(start.x+PRINT_SPLIT_LENGTH/2,start.y);
		pDC->MoveTo(end.x-PRINT_SPLIT_LENGTH/2,end.y);
		pDC->LineTo(end.x+PRINT_SPLIT_LENGTH/2,end.y);
	
	}
	return;
}


void CPDE_PrinterDlg::DrawPaperSizeArrow()
{	
	return;
	







































































































































}


void  CPDE_PrinterDlg::MovePreview()
{
	
	
	int paper_height;
	int paper_width;
	if (m_pLyti->GetZoomMode()==PRINT_ZOOM_MODE_TILE_LARGE_PAGES)
	{
		int nCount=m_pLyti->m_PageList.GetSize();
		for(int i=0;i<nCount;i++)
		{
			CReader_PTPage * pPTPage=m_pLyti->m_PageList.GetAt(i);
			if(pPTPage->m_bPVVisible  && pPTPage->m_nPageIndex!=-1)
			{
				m_stcPTPreview.CountPosterPapersPerPageInRow(pPTPage);
				break;
			}
		}
		if (m_stcPTPreview.IsMagnifying())
		{
			paper_height=this->m_pLyti->GetPaperHeight_ScrDpi();
			paper_width =this->m_pLyti->GetPaperWidth_ScrDpi();
		}
		else
		{
			double dbOverlap = m_pLyti->GetOverlaps();
			dbOverlap = ChangeUnit(dbOverlap,iAmdEdt_PrintProvider::GetDocUnit(),UNIT_POINT,0);
			int dbOverlapx = PointToPixel(dbOverlap,m_pLyti->GetScreenDpi_X());
			int dbOverlapy = PointToPixel(dbOverlap,m_pLyti->GetScreenDpi_Y());
			
			paper_height=this->m_pLyti->GetPaperHeight_ScrDpi()*m_pLyti->GetPosterVertPaperCount();
			paper_width =this->m_pLyti->GetPaperWidth_ScrDpi()*m_pLyti->GetPosterHorzPaperCount();	
			
			paper_height-=dbOverlapy*(m_pLyti->GetPosterVertPaperCount()-1);
			paper_width-=dbOverlapx*(m_pLyti->GetPosterHorzPaperCount()-1);
		}
		ASSERT(paper_height>0 && paper_width>0);
		
	}
	else
	{
		
		paper_height=this->m_pLyti->GetPaperHeight_ScrDpi();
		paper_width =this->m_pLyti->GetPaperWidth_ScrDpi();
	}

	
	CRect rc_client;
	this->m_stcPreview.GetClientRect(rc_client);	
	
	CRect rc_window,rc_static_botom, rc_static_top,rc_preview;
	this->GetDlgItem(IDC_STATIC_SEP1)->GetWindowRect(rc_static_top);
	this->GetDlgItem(IDC_STATIC_SEP2)->GetWindowRect(rc_static_botom);
	this->m_stcPreview.GetWindowRect(rc_preview);
	int offset_height = rc_static_botom.bottom - (rc_static_top.top + rc_static_top.Height() / 2);
	this->ScreenToClient(rc_static_top);
	this->ScreenToClient(rc_preview);
	
	
	
	HDC dc = ::GetDC(NULL);
	double dev_dpi_rate_cx = GetDeviceCaps(dc, LOGPIXELSX)/96.0f;
	double dev_dpi_rate_cy = GetDeviceCaps(dc, LOGPIXELSY)/96.0f;
	double b1= (double)(offset_height-20*dev_dpi_rate_cy)/(double)paper_height;
	double b2= (double)(rc_client.Width()-20*dev_dpi_rate_cx)/(double)paper_width;
	b1=(b1<b2) ? b1 :b2; 
	m_pLyti->SetMapScale(b1);
	rc_window.left =rc_preview.left + 10*dev_dpi_rate_cx; 
	rc_window.top = rc_static_top.bottom + 10*dev_dpi_rate_cy;	
	rc_window.right= (long)(rc_window.left+paper_width * b1);
	rc_window.bottom=(long)(rc_window.top +paper_height* b1);
	
	int nPosWidth = (rc_client.Width()-20*dev_dpi_rate_cx-rc_window.Width())/2;
	int nPosHeight = (offset_height-20*dev_dpi_rate_cy-rc_window.Height())/2;
	rc_window.left += nPosWidth;
	rc_window.right += nPosWidth;
	rc_window.top += nPosHeight;
	rc_window.bottom += nPosHeight;
	
	this->m_stcPTPreview.MoveWindow(rc_window);
	::ReleaseDC(NULL, dc);
}


void  CPDE_PrinterDlg::DispModeEnableWindow()
{	

	int nDispMode=this->m_pLyti->GetDispMode();
	if(nDispMode==PRINT_DISP_MODE_FACING){	
		if(m_pLyti->GetZoomMode()!=PRINT_ZOOM_MODE_BOOKLET){	
			int nPagesPerSheetMode=this->m_pLyti->GetPagesPerSheetMode();

			if (m_pdlgMultiple->GetSafeHwnd()){
				if(nPagesPerSheetMode==PRINT_FACING_CUSTOM)
					m_pdlgMultiple->SetEnableHorzVertFacing(TRUE);
				else
					m_pdlgMultiple->SetEnableHorzVertFacing(FALSE);
			}
		}
	}
	return;
}


void  CPDE_PrinterDlg:: DisableAllWindows()
{
	this->GetDlgItem(IDC_PRT_RADIO_HANDLING_SIZE)->EnableWindow(FALSE);
	this->GetDlgItem(IDC_PRT_RADIO_HANDLING_MUTIPLE)->EnableWindow(FALSE);
	this->GetDlgItem(IDC_PRT_RADIO_HANDLING_BOOKLET)->EnableWindow(FALSE);
	this->GetDlgItem(IDC_PRT_RADIO_HANDLING_POSTER)->EnableWindow(FALSE);
	
	if (m_pdlgScale->GetSafeHwnd()){
		m_pdlgScale->SetEnableAllWindows(FALSE);
	}
	if (m_pdlgTileLarge->GetSafeHwnd()){
		m_pdlgTileLarge->SetEnableAllWindows(FALSE);
	}
	if (m_pdlgMultiple->GetSafeHwnd()){
		m_pdlgMultiple->SetEnableAllWindows(FALSE);
	}
	if (m_pdlgBooklet->GetSafeHwnd()){
		m_pdlgBooklet->SetEnableAllWindows(FALSE);
	}
	
	this->GetDlgItem(IDC_PRT_CHECK_REVERSE_PAGES)->EnableWindow(FALSE);
	this->GetDlgItem(IDC_PRT_COMBO_ODDEVEN)->EnableWindow(FALSE);

	this->GetDlgItem(IDC_PRT_BTN_PROPERTIES)->EnableWindow(FALSE);
	this->GetDlgItem(IDC_PRT_BTN_SUMMARIZE)->EnableWindow(FALSE);

	this->GetDlgItem(IDC_PRT_CHECK_REVERSE_PAGES)->EnableWindow(FALSE);
	this->GetDlgItem(IDC_PRT_CHECK_AUTO_CENTER)->EnableWindow(FALSE);
	this->GetDlgItem(IDC_PRT_CHECK_AUTO_ROTATE)->EnableWindow(FALSE);

	this->GetDlgItem(IDC_CHCK_ZSB_PRINT_GRAY)->EnableWindow(FALSE);
	
	this->GetDlgItem(IDC_PRT_RADIO_ALLPAGES)->EnableWindow(FALSE);
	this->GetDlgItem(IDC_PRT_RADIO_CRUVIEW)->EnableWindow(FALSE);
	this->GetDlgItem(IDC_PRT_RADIO_CURPAGE)->EnableWindow(FALSE);
	this->GetDlgItem(IDC_PRT_RADIO_PAGESEC)->EnableWindow(FALSE);

	m_pEdtPageRange->SetEnable(FALSE);


	this->GetDlgItem(IDOK)->EnableWindow(FALSE);
	
	m_edtMagnification.EnableWindow(FALSE);
	
	
	m_pEdtCopies->SetEnable(FALSE);
	m_cmbPrinterName.EnableWindow(FALSE);
	m_cmbPrintWhat.EnableWindow(FALSE);
	m_cmbOddEvenRange.EnableWindow(FALSE);
}


void CPDE_PrinterDlg::EnableNavigative()
{	
	
	return;
}







int CPDE_PrinterDlg::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CDialogEx::OnCreate(lpCreateStruct) == -1)
		return -1;
	
	
	
	
	
	return 0;
}






























































void CPDE_PrinterDlg::SyncScroll()
{
	CRect rtWorkArea;
	SystemParametersInfo(SPI_GETWORKAREA, 0, &rtWorkArea, 0);   

	CRect rtdialog;
	GetWindowRect(&rtdialog);                                                    
	
	if (rtWorkArea.Height()<rtdialog.Height())
	{
		
		SCROLLINFO scrollinfo; 
		scrollinfo.fMask = SIF_PAGE | SIF_RANGE | SIF_POS;
		scrollinfo.nMin = 0;
		scrollinfo.nMax = rtdialog.Height();
		scrollinfo.nPos = 0;
		scrollinfo.nPage = rtWorkArea.Height() + 1;
		SetScrollInfo(SB_VERT, &scrollinfo, TRUE);
	}
}

void CPDE_PrinterDlg::GetPreviewWindowRect(CRect &rcPreview)
{
	m_stcPTPreview.GetWindowRect(rcPreview);
}
BOOL CPDE_PrinterDlg::OnInitDialog() 
{
	if (!m_pMaskWnd) {
		CRect rcMain;
		AfxGetMainWnd()->GetWindowRect(&rcMain);
		AfxGetMainWnd()->ScreenToClient(&rcMain);
		m_pMaskWnd = new CMaskWnd();
		m_pMaskWnd->Create(NULL, NULL, WS_VISIBLE | WS_CLIPCHILDREN, rcMain, AfxGetMainWnd(), 0);
		m_pMaskWnd->ShowWindow(SW_SHOW);
	}
	CDialogEx::OnInitDialog();
	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));
	m_fontItemTitle.CreateFont(22, 0, 0, 0, FW_BOLD, FALSE, FALSE, 0,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, FONT_MAIN_USED);


	

	
	m_pEdtPageRange = ReplaceEdit(IDC_PRT_EDIT_PAGERANGE, FALSE);
	m_pEdtPageRange->SetRange(1, 32767);
	m_pEdtCopies = ReplaceEdit(IDC_PRT_EDIT_COPIES, TRUE);
	m_pEdtCopies->SetRange(1, 1000);

	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CSkinMgr::SetDlgOkCancelBtnsColor(&m_btnOK, &m_btnCancel);
	
	pSkinMgr->LoadDlgPrinterIcons(m_lsIcons);
	
	m_btnProperties.SetBmpSize(24, 24);
	m_btnProperties.SetImgs(m_lsIcons[0], NULL, NULL);
	m_btnProperties.SetBgClr(pSkinMgr->m_clrDlgBg.ToCOLORREF());
	
	
	
	m_btnRangeTip.SetBmpSize(24, 24);
	m_btnRangeTip.SetImgs(m_lsIcons[1], NULL, NULL);
	m_btnRangeTip.SetBgClr(pSkinMgr->m_clrDlgBg.ToCOLORREF());
	
	GetDlgItem(IDC_PRT_STATIC_HANDLING_WND)->ShowWindow(SW_HIDE);
	CAmdEdt_CheckBtn* pCheckBtns[4] = { &m_btnCheckCollate,&m_btnCheckGray,&m_btnCheckAsImg,
	&m_btnCheckBothSide};
	for (int i = 0; i < (sizeof(pCheckBtns) / sizeof(CAmdEdt_CheckBtn*)); i++) {
	
		pCheckBtns[i]->SetCheck(BST_CHECKED);
		
		pCheckBtns[i]->SetBgClr(pSkinMgr->m_clrDlgBg);
		pCheckBtns[i]->LoadColorsFromSkinMgr();
	}
	CAmdEdt_CheckBtn* pCheckBtns2[3] = { &m_btnCheckRevers, &m_btnCheckAutoCenter, &m_btnCheckAutoRotate };
	for (int i = 0; i < (sizeof(pCheckBtns2) / sizeof(CAmdEdt_CheckBtn*)); i++) {
	
		pCheckBtns2[i]->SetCheck(BST_CHECKED);
		pCheckBtns2[i]->SetBgClr(pSkinMgr->m_clrDlgBg);
		pCheckBtns2[i]->LoadColorsFromSkinMgr();
	}
	m_btnCheckAsImg.SetCheck(BST_UNCHECKED);
	m_btnCheckRevers.SetCheck(BST_UNCHECKED);
	m_btnCheckBothSide.SetCheck(BST_UNCHECKED);   
	
	

	CAmdEdt_MulTabBtn* arrBtns[4] = { &m_btnScale, &m_btnTile, &m_btnMultiple, &m_btnBooklet };
	for (int i = 0; i < 4; i++) {
	
		arrBtns[i]->SetBgClr(pSkinMgr->m_clrDlgBg);
		arrBtns[i]->LoadColorsFromSkinMgr();
		for (int j = 0; j < 4; j++) {
			arrBtns[i]->AddSibling(arrBtns[j]);
		}
	}
	

	int iDlg = 0;
	if (m_pReader_PrintProvider) {
		m_btnMultiple.SetCheck(BST_CHECKED);
		iDlg = m_pReader_PrintProvider->GetShowChildDlg();
	}
	if (iDlg == 3) {
		OnButtonPrintHandlingMultiplePages();
	}
	else {
		m_btnScale.SetCheck(BST_CHECKED);
		OnButtonPrintHandlingScale();
	}
	
	m_cmbPrinterName.CreateFromArea(IDC_COMBO_PRINTER_NAME, IDC_STATIC_PRINTNAME, this, TRUE);
	m_cmbPrintWhat.CreateFromArea(IDC_PRT_COMBO_COMMENTFORM, IDC_STATIC_PRINTWHAT, this, TRUE);
	m_cmbPageRange.CreateFromArea(IDC_COMBO_PAGERANGE, IDC_STATIC_PRINTRANGECOMBO, this, TRUE);
	m_cmbOddEvenRange.CreateFromArea(IDC_PRT_COMBO_ODDEVEN, IDC_STATIC_ODDEVEN_RANGCOMBO, this, TRUE);
	m_cmbPaperSize.CreateFromArea(IDC_COMBO_PAPERSIZE, IDC_STATIC_PAGESIZECOMBO, this, TRUE);
	m_cmbDirect.CreateFromArea(IDC_COMBO_PAPERDIRECT, IDC_STATIC_DIRECTCOMBO, this, TRUE);
	m_cmbBothSideDirect.CreateFromArea(IDC_COMBO_BOTHSIDEDIRECT, IDC_STATIC_DOUBLESIDEDFLIPCOMBO, this, TRUE);

	
	UINT uRangeIDs[3] = { IDS_PRT_PAGERANGE_ALLPAGES,IDS_PRT_PAGERANGE_CURRENTPAGE,
	IDS_PRT_PAGERANGE_CUSTOMIZE };
	for (int i = 0; i < sizeof(uRangeIDs) / sizeof(UINT); i++) {
		CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", uRangeIDs[i]);
		CAmdEdt_DropItem* p = m_cmbPageRange.AddString(cs);
		if (p) {
			p->SetItemData(uRangeIDs[i]);
		}
	}
	m_cmbPageRange.SetCurSel(0);
	
	m_pEdtPageRange->SetEnable(FALSE);

	
	UINT uDirectTitleIDs[2] = { IDS_DMDUP_VERTICAL,IDS_DMDUP_HORIZONTAL};
	UINT uDirectIDs[2] = { DMORIENT_PORTRAIT, DMORIENT_LANDSCAPE };
	for (int i = 0; i < sizeof(uDirectTitleIDs) / sizeof(UINT); i++) {
		CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", uDirectTitleIDs[i]);
		CAmdEdt_DropItem* p = m_cmbDirect.AddString(cs);
		if (p) {
			p->SetItemData(uDirectIDs[i]);
		}
	}
	m_cmbDirect.SetCurSel(0);
	
	UINT uFlipTitleIDs[2] = { IDS_FLIP_LONG,IDS_FLIP_SHORT };
	UINT uFlipIDs[2] = { DMDUP_VERTICAL, DMDUP_HORIZONTAL };
	for (int i = 0; i < sizeof(uFlipTitleIDs) / sizeof(UINT); i++) {
		CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", uFlipTitleIDs[i]);
		CAmdEdt_DropItem* p = m_cmbBothSideDirect.AddString(cs);
		if (p) {
			p->SetItemData(uFlipIDs[i]);
		}
	}

	m_cmbBothSideDirect.SetCurSel(0);
	
	m_stcPTPreview.Init(this ,m_pLyti);
	
	m_pLyti->SetDlgFont(this->GetFont());
	
	
	CDC * screen_dc=this->GetDC();
	if(m_pLyti){		
		m_pLyti->SetPageIndex(0); 
		if(screen_dc)
		{
			m_pLyti->SetScreenDpi_Y(screen_dc->GetDeviceCaps(LOGPIXELSY));
			m_pLyti->SetScreenDpi_X(screen_dc->GetDeviceCaps(LOGPIXELSX));	
		}
	}

	this->ReleaseDC(screen_dc);
	screen_dc = NULL;


	
	CStringArray csArPrinterName;
	if(m_pPTProcess->EnumPrinterInfo()){
		m_pPTProcess->GetAllPrinterName(csArPrinterName);		
	}	
	else{
		_gPTAfxFormatMessage(); 
	}
    
	
	CString csDefPrinter=m_pPTProcess->GetDefaultPrinter_PTP();
     
	if(csDefPrinter.IsEmpty()&&m_pReader_PrintProvider)
    	csDefPrinter = m_pReader_PrintProvider->GetDefaultPrinterName(); 
	if(csDefPrinter.IsEmpty()){
		csDefPrinter=m_pPTProcess->GetSysDefaultPrinter();
	}
	
	int nDefPrinterItem = CB_ERR;	
	for (int i = csArPrinterName.GetSize() - 1; i >= 0; i--) {
		CAmdEdt_DropItem* p = m_cmbPrinterName.AddString(csArPrinterName[i]);
	}
		
	
	nDefPrinterItem = m_cmbPrinterName.FindString(0, csDefPrinter);
	if (nDefPrinterItem == CB_ERR) 
		nDefPrinterItem = csArPrinterName.GetSize() == 0 ? -1 : 0;
	if (nDefPrinterItem != CB_ERR) {
		this->m_cmbPrinterName.SetCurSel(nDefPrinterItem);
	}
		
	if (nDefPrinterItem != CB_ERR && nDefPrinterItem < csArPrinterName.GetSize()){
		CString csName = L"";
		m_cmbPrinterName.GetLBText(nDefPrinterItem, csName);
		m_pPTProcess->SetDefaultPrinter( (LPCWSTR)csName);
	}
	
    
	
	 if (!this->UpdateDCInfo()){
		 OnCancel();
		 return FALSE;
	 }
	 
	 PRINTERINFO* printerInfo = this->GetCurrentPrinterInfo();
	 if (printerInfo&&printerInfo->pDevMode)
		this->m_pLyti->SetOrientation(printerInfo->pDevMode->dmOrientation);
	
	
	
	


    HideButtonFromProvider();
	
	if(m_pReader_PrintProvider&&m_pReader_PrintProvider->IsSnapShot()){
        m_pLyti->SetRangeMode(PRINT_RANGE_CURRENT_VIEW);
		m_pLyti->SetPageIndex       (0);


		m_bSnapShot = TRUE;
	}

	int nRangeMode = this->m_pLyti->GetRangeMode();
	{
		if(nRangeMode==PRINT_RANGE_ALL){
			m_cmbPageRange.SetCurSel(0);
		}
		else if(nRangeMode==PRINT_RANGE_CURRENT_VIEW){
			m_cmbPageRange.SetCurSel(2);
		}
		else if(nRangeMode==PRINT_RANGE_CURRENT_PAGE){
			m_cmbPageRange.SetCurSel(1);
		}
		else if(nRangeMode==PRINT_RANGE_PAGES){
			m_cmbPageRange.SetCurSel(3);
		}
	}

	int nPageCount=this->m_pLyti->GetPageCount();
	if(m_pLyti->m_PageList.GetSize()!=0 && m_pLyti->GetRangeMode()==PRINT_RANGE_PAGES )  
	{
		int nCount = m_pLyti->m_PageList.GetSize();
		for(int i=0; i<nCount; i++){
			CReader_PTPage* pPage = m_pLyti->m_PageList.GetAt(i);
			int nPageIndex = pPage->m_nPageIndex+1;
			CString csTmp;
			csTmp.Format(L"%d,",nPageIndex);
			m_csPageRanges = m_csPageRanges + (LPCTSTR)csTmp;
		}
	}
	else{
		CString csPageFrom;
		CString csPageTo;
		
		GetPrintPageRange(csPageFrom,csPageTo);
		if (csPageFrom.IsEmpty() && csPageTo.IsEmpty()){
			long nPageFormat = nPageCount;
			long nPageFrom = 1;
			csPageFrom.Format(L"%ld",nPageFrom);
			csPageTo.Format(L"%ld",nPageFormat);
			if (m_pReader_PrintProvider?m_pReader_PrintProvider->IsUseLogicalLabel():0){ 
				csPageFrom = m_pReader_PrintProvider->GetLabel(0);
				csPageTo = m_pReader_PrintProvider->GetLabel(nPageCount-1);
				nPageFormat = _wtoi(csPageFrom);
				nPageFrom = _wtoi(csPageTo);
				if (nPageFormat == -1) {
					csPageTo.Format(L"%ld", nPageFormat);
				}
					
			}
		}
		m_csPageRanges = csPageFrom + L"-" + csPageTo;
	}
	
	int nSubsetMode=this->m_pLyti->GetSubsetMode();	
	CString str;
	str=LoadString(IDS_PRT_ALLPAGE);
	CAmdEdt_DropItem* p = m_cmbOddEvenRange.AddString(str);
	p->SetItemData(IDS_PRT_ALLPAGE);
    str=LoadString(IDS_PRT_ODDPAGE);
	p = m_cmbOddEvenRange.AddString(str);
	p->SetItemData(IDS_PRT_ODDPAGE);
    str=LoadString(IDS_PRT_EVENPAGE);
	p = m_cmbOddEvenRange.AddString(str);
	p->SetItemData(IDS_PRT_EVENPAGE);
	this->m_cmbOddEvenRange.SetCurSel(nSubsetMode);

	
	
	
		

	
	this->m_bchkAutoRotate = m_pLyti->IsAutoRotate();
	this->m_bchkAutoCenter = m_pLyti->IsAutoCenter();
	m_btnCheckAutoRotate.SetCheck(m_bchkAutoRotate ? BST_CHECKED : BST_UNCHECKED);
	m_btnCheckAutoCenter.SetCheck(m_bchkAutoCenter ? BST_CHECKED : BST_UNCHECKED);
    
	CString csPrinterName=GetCurrentPrinterName();
	





	if (m_pLyti->IsInitCopy) {
		
		m_pEdtCopies->SetInt(m_pLyti->GetCopy());
	}
	
	this->EnableCollate();


	if (m_pLyti->IsInitCollate) {
		m_bchkCollate = m_pLyti->GetCollate();
	}
	InitCollate(csPrinterName);
	
	InitPaperSize(csPrinterName);

	
	this->InitMonochrome(csPrinterName);

	
	this->InitDuplex(csPrinterName);

	
	m_nPageOrderMode=this->m_pLyti->GetOrderMode();
	
	
	m_bHorzFacingEvent=FALSE;
	m_bVertFacingEvent=FALSE;


	
	
	int nPrintWhatMode = this->m_pLyti->GetPrintWhatMode();
	if(m_pLyti->m_bEnablePrintAnnot){
		UINT IDs[4] = { IDS_PRINT_WHAT_DOCONLY ,IDS_PRINT_WHAT_DOC_MARKS ,
		IDS_PRINT_WHAT_DOC_STAMPS ,IDS_PRINT_WHAT_FORMONLY };
		int Modes[4] = { PRINT_WHAT_DOCUMENT,PRINT_WHAT_DOCUMENT_MAKEUPS,
		PRINT_WHAT_DOCUMENT_STAMPS,PRINT_WHAT_FORM_FIELDS_ONLY };
		for (int i = 0; i < sizeof(IDs) / sizeof(UINT); i++) {
			CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDs[i]);
			CAmdEdt_DropItem* p = m_cmbPrintWhat.AddString(cs);
			p->SetItemData(Modes[i]);
		}
		if(nPrintWhatMode<0||nPrintWhatMode>3)   
			nPrintWhatMode=PRINT_WHAT_DOCUMENT;
	}
	else
	{
		CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PRINT_WHAT_DOCONLY);
		CAmdEdt_DropItem* p = m_cmbPrintWhat.AddString(cs);
		p->SetItemData(PRINT_WHAT_DOCUMENT);
		nPrintWhatMode=0;
	}
	m_pLyti->SetPrintWhatMode(nPrintWhatMode);
	this->m_cmbPrintWhat.SetCurSel(nPrintWhatMode);
	
	

	
	
	
	
	this->UpdateData(FALSE);
	
	if (m_bSnapShot) {
		m_pLyti->NewPTPage(m_nReaderIndex);
	}
	else
	{
		if (m_pLyti->m_PageList.GetSize() == 0) {
			for (int page = 0; page < nPageCount; page++) {
				CReader_PTPage* pPTPage = m_pLyti->NewPTPage(page);
				if (pPTPage) {
					pPTPage->m_nPageIndex = page;
					pPTPage->m_bPVVisible = FALSE;
				}
			}
		}
	}
	
	this->MovePreview();

	
	this->DispModeEnableWindow();
	
	m_Reader_DispMode = m_pReader_PrintProvider ? m_pReader_PrintProvider->GetDispMode() : 0;
	if (this->m_Reader_DispMode != SHOW_MODE_SINGLE && m_bSnapShot == FALSE) {
		
	}
	LoadState();
	
	if (!m_bSnapShot)
		InitScaleType();
	else { 
		m_pLyti->SetPageScaleType(PRINT_ZOOM_MODE_FIT_PAPER);
		OnButtonPrintHandlingScale();
		m_btnScale.SetCheck(BST_CHECKED);
	}
	int nZoomToMode = this->m_pLyti->GetZoomMode();

	this->UpdateData(FALSE);
	OnCheckAutoRotate();
	OnCheckAutoCenter();

	
	this->m_bchkReversePages = m_pLyti->IsPageReverse();
	if (m_bchkReversePages)
		m_bReverse = TRUE;
	
		
	int nCountPage = m_pPDFProcess->GetPageCount();
	for (int j = 0; j < nCountPage; j++) {
		m_pPDFProcess->m_pAllPagePaperSize[j] = -1;
	}

	IPDF_Document* pDoc = m_pPDFProcess->GetPDFDocument();
	DWORD dwPermissions = pDoc ? pDoc->GetPermission() : 0x02;
	BOOL bHasPermissionSuCo = (dwPermissions & 0x02 || ((dwPermissions | 0x3) == ~DWORD(0)));
	if (m_pLyti->IsInSummarizeCommentsMode() || !bHasPermissionSuCo) {
		if (m_pLyti->IsInSummarizeCommentsMode()) {
			
			
		}
	}
	else
	{
		if (m_pReader_PrintProvider) {
			if (!m_pReader_PrintProvider->IsUseCommentSummaryfpi()) {
				
			}
		}
	}

	
	if (this->m_cmbPrinterName.GetCount() <= 0) {
		this->DisableAllWindows();
	}
	else {
		this->m_bInit = TRUE;
		this->GotoPage();
	}
	if (m_bAutoCloseWnd) {
		OnOK();
	}

	
	GetDlgItem(IDC_STATIC_VIEWAREA)->ShowWindow(SW_HIDE);

	GetDlgItem(IDC_STATIC_TITLE_SEP)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_STATIC_SEP1)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_STATIC_SEP2)->ShowWindow(SW_HIDE);
	

	
	CRect rcTool;
	GetDlgItem(IDC_STATIC_TOOLBAR)->GetWindowRect(&rcTool);
	ScreenToClient(&rcTool);
	m_pSelPagePane = new CAmdEdt_SelectPagePane(this);
	m_pSelPagePane->Init(this, m_pLyti->GetPageCount(), m_pLyti->GetPageIndex());
	m_pSelPagePane->SetBgClr(CSkinMgr::Get()->m_clrDlgBlockBg);
	m_pSelPagePane->Create(IDD_SELPAGE_PANE, this);
	
	CRect rcPane;
	m_pSelPagePane->GetWindowRect(&rcPane);
	ScreenToClient(&rcPane);
	int dx = (rcTool.left + rcTool.Width() / 2) - (rcPane.left + rcPane.Width() / 2);
	int dy = rcTool.top - rcPane.top;
	rcPane.OffsetRect(dx, dy);
	
	m_pSelPagePane->MoveWindow(&rcPane);
	m_pSelPagePane->ShowWindow(SW_SHOW);
	GetDlgItem(IDC_STATIC_TOOLBAR)->ShowWindow(SW_HIDE);

	
	
	
	UINT uStcs[] = { IDC_STATIC_COPIES,IDC_STATIC_PAGESIZE,IDC_STATIC_DIRECT,IDC_STATIC_PRINTRANG,IDC_STATIC_PRINTMODE };
	int n = sizeof(uStcs) / sizeof(UINT);
	for (int i = 0; i < n; i++) {
		GetDlgItem(uStcs[i])->ShowWindow(SW_HIDE);
	}
	
	
	HDC hdc = GetDC()->GetSafeHdc();
	int nCurrentDPI_X = GetDeviceCaps(hdc, LOGPIXELSX);
	int nCurrentDPI_Y = GetDeviceCaps(hdc, LOGPIXELSY);
	ReleaseDC(GetDC());
	m_dScaleX = (double)nCurrentDPI_X / 96.0;
	m_dScaleY = (double)nCurrentDPI_Y / 96.0;
	UpdateScrollBar();
	return TRUE;  
	              
}

void CPDE_PrinterDlg::UpdateScrollBar()
{
	
	CRect rcDlgOrig;
	GetClientRect(&rcDlgOrig); 

	
	int nTotalHeight = (int)(rcDlgOrig.Height() * m_dScaleY);
	
	int nClientHeight = rcDlgOrig.Height();

	int nMaxScroll = max(0, nTotalHeight - nClientHeight);

	if (nMaxScroll) {
		
		SCROLLINFO si = { 0 };
		si.cbSize = sizeof(SCROLLINFO);
		si.fMask = SIF_ALL;
		si.nMin = 0;
		si.nMax = nMaxScroll;          
		si.nPage = nClientHeight / 4; 
		si.nPos = m_nScrollPos;        
		SetScrollInfo(SB_VERT, &si, TRUE);
		EnableScrollBar(SB_VERT, ESB_ENABLE_BOTH);
	}
	else {
		EnableScrollBar(SB_VERT, ESB_DISABLE_BOTH);
		m_nScrollPos = 0;
	}
}

void CPDE_PrinterDlg::ScrollContent(int nDelta)
{
	
	
	int nNewPos = m_nScrollPos - nDelta;

	CRect rcDlgOrig;
	GetClientRect(&rcDlgOrig); 

	
	int nTotalHeight = (int)(rcDlgOrig.Height() * m_dScaleY);
	
	int nClientHeight = rcDlgOrig.Height();

	int nMaxScroll = max(0, nTotalHeight - nClientHeight);
	nNewPos = max(0, min(nNewPos, nMaxScroll));
	if (nNewPos >= (nClientHeight - nMaxScroll)) {
		return;
	}
	
	int nOffset = nNewPos - m_nScrollPos;
	if (nOffset == 0) return; 

	
	m_nScrollPos = nNewPos;

	
	CWnd* pWnd = GetWindow(GW_CHILD);
	while (pWnd != nullptr)
	{
		CRect rcCtrl;
		pWnd->GetClientRect(&rcCtrl);
		pWnd->GetWindowRect(&rcCtrl);
		ScreenToClient(&rcCtrl);

		
		rcCtrl.OffsetRect(0, -nOffset);
		pWnd->MoveWindow(rcCtrl);


		pWnd = pWnd->GetNextWindow();
	}

	
	SetScrollPos(SB_VERT, m_nScrollPos, TRUE);
	this->Invalidate();
	this->UpdateWindow();
}


void CPDE_PrinterDlg::OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	int nDelta = 0;

	CRect rcDlgOrig;
	GetClientRect(&rcDlgOrig); 

	
	int nTotalHeight = (int)(rcDlgOrig.Height() * m_dScaleY);
	
	int nClientHeight = rcDlgOrig.Height();
	int nMaxScroll = max(0, nTotalHeight - nClientHeight);

	
	switch (nSBCode)
	{
	case SB_LINEUP:       
		nDelta = (int)(20 * m_dScaleY); 
		break;
	case SB_LINEDOWN:     
		nDelta = -(int)(20 * m_dScaleY);
		break;
	case SB_PAGEUP:       
		nDelta = nClientHeight / 2; 
		break;
	case SB_PAGEDOWN:     
		nDelta = -nClientHeight / 2;
		break;
	case SB_THUMBPOSITION:
		nDelta = m_nScrollPos - (int)nPos;
		break;
	case SB_THUMBTRACK:   
		nDelta = m_nScrollPos - (int)nPos;
		break;
	case SB_TOP:          
		nDelta = m_nScrollPos;
		break;
	case SB_BOTTOM:       
		nDelta = m_nScrollPos - nMaxScroll;
		break;
	default:
		break;
	}

	
	ScrollContent(nDelta);

	CDialogEx::OnVScroll(nSBCode, nPos, pScrollBar);
}
BOOL CPDE_PrinterDlg::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{
	ScrollContent(zDelta);
	return CDialogEx::OnMouseWheel(nFlags, zDelta, pt);
}

CAmdEdt_EditEx* CPDE_PrinterDlg::ReplaceEdit(UINT uID, BOOL bUpDownBtns)
{
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	GetDlgItem(uID)->ShowWindow(SW_HIDE);
	CRect rcEdit;
	GetDlgItem(uID)->GetWindowRect(&rcEdit);
	ScreenToClient(&rcEdit);
	CAmdEdt_EditEx* p = new CAmdEdt_EditEx(bUpDownBtns);
	if (!p->Create(NULL, NULL, WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN, rcEdit, this, 0)) {
		delete p;
		return NULL;
	}
	if (bUpDownBtns) {
		pSkinMgr->LoadDlgEditArrows();
	}
	p->SetParentBgClr(pSkinMgr->m_clrDlgBg);
	p->SetCtlID(uID);
	p->LoadColorsFromSkinMgr();
	p->ShowWindow(SW_SHOW);
	return p;
}

void CPDE_PrinterDlg::DrawShadow(CDC* pDC, COLORREF shadowColor, CRect rect, int shadowOffset, int shadowBlur)
{
	Gdiplus::Graphics graphics(pDC->GetSafeHdc());
	graphics.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);

	
	SolidBrush shadowBrush(shadowColor);

	
	Rect shadowRect(rect.left + shadowOffset, rect.top + shadowOffset, rect.Width(), rect.Height());
	GraphicsPath shadowPath;
	shadowPath.AddRectangle(shadowRect);

	
	PathGradientBrush shadowGradientBrush(&shadowPath);
	Color colors[] = { Color(255, 0, 0, 0), Color(255, 0, 0, 0) };
	REAL pos[] = { 0, shadowBlur };
	int count = 2;
	shadowGradientBrush.SetSurroundColors(colors, &count);

	

	
	PointF point(shadowRect.X + shadowRect.Width, shadowRect.Y + shadowRect.Height / 2.0f);
	graphics.FillRectangle(&shadowBrush, shadowRect);
	graphics.FillRectangle(&shadowGradientBrush, shadowRect);
}

void CPDE_PrinterDlg::GetPrintPageRange(CString &csPageFrom,CString &csPageTo)
{
	
}

void CPDE_PrinterDlg::OnShowWindow(BOOL bShow, UINT nStatus)
{
	int nScaleType = this->m_pLyti->GetScaleType();
	if (nScaleType==PRINT_ZOOM_MODE_BOOKLET){
		this->CheckDlgButton(IDC_PRT_RADIO_HANDLING_BOOKLET,BST_CHECKED);
	}
	else if (nScaleType==PRINT_ZOOM_MODE_MULTIPLE_PAGES){
		this->CheckDlgButton(IDC_PRT_RADIO_HANDLING_MUTIPLE,BST_CHECKED);
	}
	else if (nScaleType==PRINT_ZOOM_MODE_TILE_LARGE_PAGES){
		this->CheckDlgButton(IDC_PRT_RADIO_HANDLING_POSTER,BST_CHECKED);
	}
	else{
		this->CheckDlgButton(IDC_PRT_RADIO_HANDLING_SIZE,BST_CHECKED);
	}
	CDialogEx::OnShowWindow(bShow,nStatus);
}

void CPDE_PrinterDlg::HideButtonFromProvider()
{
	if(!m_pReader_PrintProvider&&!m_pLyti->IsInSummarizeCommentsMode())
	{
		GetDlgItem(IDC_PRT_RADIO_CRUVIEW)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_PRT_RADIO_CURPAGE)->ShowWindow(SW_HIDE);
	}
}

void CPDE_PrinterDlg::OnPaint() 
{
	CPaintDC dc(this); 
	

	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CRect rcClient;
	GetClientRect(&rcClient);
	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(&dc, rcClient.Width(), rcClient.Height());
	memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);
	COLORREF clrBg = pSkinMgr->m_clrDlgBg.ToCOLORREF();
	memDC.FillSolidRect(&rcClient, clrBg);
	
	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality); 
	g.SetCompositingQuality(Gdiplus::CompositingQualityHighQuality); 
	g.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHighQuality);

	CRect rcView, rcRange, rcMode;
	GetDlgItem(IDC_STATIC_VIEWAREA)->GetWindowRect(&rcView);

	GetDlgItem(IDC_PRT_STATIC_HANDLING_WND)->GetWindowRect(&rcMode);
	ScreenToClient(&rcView);

	ScreenToClient(&rcMode);
	CSkinMgr::DrawRoundRect(g, rcView, 6, 1, 
		CSkinMgr::Get()->m_clrDlgBlockBorder, TRUE, CSkinMgr::Get()->m_clrDlgBlockBg);

	memDC.FillSolidRect(&rcMode, clrBg);

	UINT uStcs[] = { IDC_STATIC_COPIES,IDC_STATIC_PAGESIZE,IDC_STATIC_DIRECT,IDC_STATIC_PRINTRANG,IDC_STATIC_PRINTMODE };
	int n = sizeof(uStcs) / sizeof(UINT);
	for (int i = 0; i < n; i++) {
		CRect rc;
		GetDlgItem(uStcs[i])->GetWindowRect(&rc);
		ScreenToClient(&rc);
		CString cs;
		GetDlgItem(uStcs[i])->GetWindowText(cs);
		RectF rf;
		rf.X = rc.left; rf.Width = rc.Width(); rf.Y = rc.top; rf.Height = rc.Height();
		if (i > 2) {
			CSkinMgr::DrawText(g, cs, rf, FALSE, FALSE, TRUE, 
				pSkinMgr->m_clrText61, pSkinMgr->m_csFontMain, 14*0.75f, FontStyleBold);
		}
		else {
			CSkinMgr::DrawText(g, cs, rf, FALSE, FALSE, TRUE,
				pSkinMgr->m_clrText91, pSkinMgr->m_csFontMain, 12 * 0.75f, FontStyleRegular);

		}
	}

	
	
	{
		CRect rcSep;
		GetDlgItem(IDC_STATIC_TITLE_SEP)->GetWindowRect(&rcSep);
		ScreenToClient(&rcSep);

		int y = rcSep.top + rcSep.Height() / 2;
		CSkinMgr::DrawLine(g, pSkinMgr->m_clrDlgTitleSep, 2,rcSep.left, y, rcSep.right, y);
	}

	
	CRect rcSep1;
	GetDlgItem(IDC_STATIC_SEP1)->GetWindowRect(&rcSep1);
	ScreenToClient(&rcSep1);
	CPDE_PrinterFormat mat;
	CString csScale, csTemp;
	csTemp.Format(L"%0.2lf", this->GetPrintScale() * 100);
	csScale = mat.DelZero(csTemp) + L"%";
	int y = rcSep1.top + rcSep1.Height() / 2;
	CSkinMgr::DrawLine(g, pSkinMgr->m_clrDlgSep, 1, rcSep1.left, y, rcSep1.right, y);

	int w, h;
	CSkinMgr::MeasureText(g, csScale, pSkinMgr->m_csFontMain, 12.f*0.75f, FontStyleRegular, w, h);
	CRect rcText;
	rcText.left = rcSep1.left + (rcSep1.Width() / 2 - w/2);
	rcText.right = rcText.left + w;
	rcText.top = rcSep1.top - (rcSep1.Height() / 2 - h/2);
	rcText.bottom = rcText.top + h;
	rcText.InflateRect(4, 1);
	CSkinMgr::FilleRect(g, rcText, pSkinMgr->m_clrDlgBg);
	RectF rf;
	rf.X = rcText.left; rf.Y = rcText.top; rf.Width = rcText.Width();rf.Height = rcText.Height();
	CSkinMgr::DrawText(g, csScale, rf, TRUE, TRUE, TRUE, 
		Color(255, 168, 168, 168), pSkinMgr->m_csFontMain, 12.f*0.75f, FontStyleRegular);

	

	
	CRect rcModeBound = rcMode;
	CRect rc1;
	m_btnScale.GetWindowRect(&rc1);
	ScreenToClient(&rc1);
	CRect rc2;
	m_btnBooklet.GetWindowRect(&rc2);
	ScreenToClient(&rc2);
	rcModeBound.left = rc1.left;
	rcModeBound.right = rc2.right;
	rcModeBound.bottom += 2;
	CSkinMgr::DrawRoundRect(g, rcModeBound, 2, 1,
		CSkinMgr::Get()->m_clrDlgBlockBorder, TRUE, CSkinMgr::Get()->m_clrDlgBlockBg);
	

	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(),&memDC, 0, 0, SRCCOPY);
	memBmp.DeleteObject();
	memDC.DeleteDC();
	
}



void CPDE_PrinterDlg::OnSelchangeComboPrinterName() 
{
	CString strPrinterName = L"";
	this->m_cmbPrinterName.GetLBText(this->m_cmbPrinterName.GetCurSelItem(),strPrinterName);
	CString csPrinterName = (LPCWSTR)strPrinterName;
	
	m_pPTProcess->SetDefaultPrinter(csPrinterName);

	
	if (m_pLyti->GetZoomMode() == PRINT_ZOOM_MODE_BOOKLET)
	{
		m_pPTDC = this->GetCurrentPrinterDC();
		PRINTERINFO * pPrinterInfo=this->m_pPTProcess->LookupPrinterInfo(csPrinterName);
		DoChangeBookletOrientation(pPrinterInfo);
	}

	BOOL bSuccess = this->UpdateDCInfo();	
	this->InitCopies(csPrinterName);
	this->InitCollate(csPrinterName);
	this->InitMonochrome(csPrinterName);
    this->InitDuplex(csPrinterName);

	
	if (bSuccess)
	{
		if (!this->GetDlgItem(IDC_PRT_BTN_PROPERTIES)->IsWindowEnabled() && 
			!this->GetDlgItem(IDC_PRT_RADIO_ALLPAGES)->IsWindowEnabled())
		{
			this->EnableAllWindows();
			int nRageMode = this->m_pLyti->GetRangeMode();
			
			if (nRageMode==PRINT_RANGE_ALL||nRageMode==PRINT_RANGE_SELECTED_PDF)
				this->OnRadioRangeAll();
			else if (nRageMode==PRINT_RANGE_CURRENT_PAGE)
				this->OnRadioRangeCurrentPage();
			
			
			else if (nRageMode==PRINT_RANGE_PAGES)
				this->OnRadioRangePages();
		}
	}
	PRINTERINFO * pPrinterInfo=this->m_pPTProcess->LookupPrinterInfo(csPrinterName);
	int nPaperSize = m_pLyti->GetPaperSize();
	if (pPrinterInfo&&pPrinterInfo->pDevMode)
		m_pLyti->SetPaperSize(pPrinterInfo->pDevMode->dmPaperSize);

	int nCountPage = m_pPDFProcess->GetPageCount();
	for(int j=0; j<nCountPage; j++)
	{
		m_pPDFProcess->m_pAllPagePaperSize[j] = -1;	
	}
	if (m_pLyti->GetScaleType()==PRINT_ZOOM_MODE_MULTIPLE_PAGES)
	{
		if (pPrinterInfo&&pPrinterInfo->pDevMode)
			pPrinterInfo->pDevMode->dmOrientation = pPrinterInfo->nDmOrientation;
		if (pPrinterInfo)
			m_pLyti->SetOrientation(pPrinterInfo->nDmOrientation);

		int nPagePersheet = this->m_pLyti->GetPagesPerSheetMode();
		
		DoChangeOrientation(nPagePersheet);
		int nHorzFacingCount=0;
		int nVertFacingCount=0;
		this->m_pLyti->CalcFacingCount(this->m_pLyti->GetDispMode(),nPagePersheet,nHorzFacingCount,nVertFacingCount);
		if (m_pdlgMultiple->GetSafeHwnd()){
			m_pdlgMultiple->SetHorzVertFacing(nHorzFacingCount,nVertFacingCount);
		}
		
		m_pLyti->SetHorzFacingCount(nHorzFacingCount);
		m_pLyti->SetVertFacingCount(nVertFacingCount);
	}
	if (bSuccess)
		UpdateDCInfo();
	this->MovePreview();
	
	
	if (pPrinterInfo&&pPrinterInfo->pDevMode&&nPaperSize!=pPrinterInfo->pDevMode->dmPaperSize)
	{
		CRect rcPreview;
		this->m_stcPTPreview.GetWindowRect(rcPreview);
		this->ScreenToClient(rcPreview);
		this->InvalidateRect(rcPreview);
	}
	this->GotoPage();	
	
	
}





void CPDE_PrinterDlg::OnButtonPrinterProperties() 
{
	this->UpdateData(TRUE); 
	
	CString strPrinterName = L"";
	this->m_cmbPrinterName.GetLBText(this->m_cmbPrinterName.GetCurSelItem(),strPrinterName);
	CString csPrinterName = (LPCWSTR)strPrinterName;
	
	HANDLE hPrinter;
	PRINTERINFO * pPrinterInfo=this->m_pPTProcess->LookupPrinterInfo(csPrinterName);
	if(pPrinterInfo==NULL) return;		

	
	LPTSTR strPrnName=pPrinterInfo->pInfo_2->pPrinterName;
	int nOldOrientation = 0;
	if(pPrinterInfo->pDevMode)
	{
		
		pPrinterInfo->pDevMode->dmCollate = (m_bchkCollate) ? DMCOLLATE_TRUE : DMCOLLATE_FALSE;
		
		pPrinterInfo->pDevMode->dmCopies = m_pEdtCopies->GetInt();
	pPrinterInfo->pDevMode->dmPaperSize =m_pLyti->GetPaperSize();
		if (m_pLyti->GetZoomMode() == PRINT_ZOOM_MODE_BOOKLET || m_pLyti->GetZoomMode() == PRINT_ZOOM_MODE_TILE_LARGE_PAGES
			||m_pLyti->GetScaleType()==PRINT_ZOOM_MODE_MULTIPLE_PAGES)
		{
			nOldOrientation = pPrinterInfo->pDevMode->dmOrientation;
			pPrinterInfo->pDevMode->dmOrientation = m_pLyti->GetOrientation();
		}
	}
	
	if(OpenPrinter(strPrnName, &hPrinter, NULL))
	{	
		
		long lnSize=DocumentProperties(this->m_hWnd,hPrinter,strPrnName,NULL,NULL,0);		
		DEVMODE * devModeOutput = (DEVMODE *) new BYTE[lnSize];
		devModeOutput->dmSize=(unsigned short)lnSize;	

		
		
		
		
		
		int nPaperSize = 0;
		if (pPrinterInfo->pDevMode)
			nPaperSize=pPrinterInfo->pDevMode->dmPaperSize;
		
		lnSize=DocumentProperties(this->m_hWnd,hPrinter,
							strPrnName,
							devModeOutput,
							 pPrinterInfo->pDevMode?pPrinterInfo->pDevMode:NULL,
							DM_OUT_BUFFER | DM_IN_PROMPT|DM_IN_BUFFER);	
		

		
		if(lnSize<0)  {  _gPTAfxFormatMessage();  }
		
		
		if(lnSize==IDOK )
		{	
			
			if(pPrinterInfo->pDevMode){
				delete []pPrinterInfo->pDevMode;
			}			
			int info_size=devModeOutput->dmSize+devModeOutput->dmDriverExtra;
			pPrinterInfo->pDevMode=(DEVMODE *) new BYTE[info_size];
			memcpy(pPrinterInfo->pDevMode,devModeOutput,sizeof(BYTE)*info_size);
						
			
			if(devModeOutput->dmCopies>0)
			{
				
				
				m_pEdtCopies->SetInt(devModeOutput->dmCopies);
			}	
			
			if(devModeOutput->dmDuplex!=DMDUP_SIMPLEX)
			{
				m_pLyti->SetDuplex(devModeOutput->dmDuplex);
			}
			
			if (devModeOutput->dmCollate == DMCOLLATE_TRUE) {
				this->m_bchkCollate = TRUE;
			}
			else if (devModeOutput->dmCollate == DMCOLLATE_FALSE) {
				this->m_bchkCollate = FALSE;
			}
			
			
			if(devModeOutput->dmColor==DMCOLOR_MONOCHROME){
				this->m_bchkMonochrome=TRUE;
				this->m_pLyti->SetMonochrome(m_bchkMonochrome);
			}
			else if(devModeOutput->dmColor==DMCOLOR_COLOR){
				this->m_bchkMonochrome=FALSE;
				this->m_pLyti->SetMonochrome(m_bchkMonochrome);
			}
			
 			
			m_pLyti->SetPaperSize(devModeOutput->dmPaperSize);
			
			pPrinterInfo->nDmOrientation = devModeOutput->dmOrientation;
			if (devModeOutput->dmOrientation == DMORIENT_PORTRAIT)
			{
				this->m_pLyti->SetOrientation(DMORIENT_PORTRAIT);
			}
			else
			{	
				this->m_pLyti->SetOrientation(DMORIENT_LANDSCAPE);
			}
			if (m_pLyti->GetZoomMode() == PRINT_ZOOM_MODE_BOOKLET) 
			{
				DoChangeBookletOrientation(pPrinterInfo);
			}
			this->UpdateData(FALSE);		

			
			this->UpdateDCInfo();	

			
			this->MovePreview();
			
			
			if (nPaperSize!=pPrinterInfo->pDevMode->dmPaperSize)
			{
				CRect rcPreview;
				this->m_stcPTPreview.GetWindowRect(rcPreview);
				this->ScreenToClient(rcPreview);
				this->InvalidateRect(rcPreview);
			}

			this->GotoPage();
			
			if (this->m_pLyti->GetScaleType() == PRINT_ZOOM_MODE_MULTIPLE_PAGES)
			{
				if (m_pdlgMultiple->GetSafeHwnd()){
					m_pdlgMultiple->DoSelchangeComboPagesPerSheet();
				}
			}
		}
		else
		{
			if (m_pLyti->GetScaleType()==PRINT_ZOOM_MODE_MULTIPLE_PAGES||m_pLyti->GetZoomMode() == PRINT_ZOOM_MODE_TILE_LARGE_PAGES)
				pPrinterInfo->pDevMode->dmOrientation = nOldOrientation;
		}
		delete []devModeOutput;
	}	
	else
	{
		if (m_pLyti->GetScaleType()==PRINT_ZOOM_MODE_MULTIPLE_PAGES||m_pLyti->GetZoomMode() == PRINT_ZOOM_MODE_TILE_LARGE_PAGES){
			if (pPrinterInfo->pDevMode)
				pPrinterInfo->pDevMode->dmOrientation = nOldOrientation;
		}
	}
	ClosePrinter(hPrinter);
	return;
}


HANDLE CPDE_PrinterDlg::GetDevNames(PRINTERINFO  *pPTi)
{
	
    CString strDriver = pPTi->pInfo_2->pDriverName;
    CString strPort = pPTi->pInfo_2->pPortName;

	
    int nDriverLen =  strDriver.GetLength();
    int nDeviceLen = _tcslen(pPTi->csPrinterName);
    int nPortLen =    strPort.GetLength();
    
    DWORD dwSize = sizeof(DEVNAMES) + ((nDriverLen + nDeviceLen +nPortLen + 5) * sizeof(TCHAR));		
    HANDLE hDevNames;
    if ((hDevNames = ::GlobalAlloc(GMEM_ZEROINIT|GMEM_MOVEABLE, dwSize)) ==NULL)
        return NULL;
    
    LPDEVNAMES pDevNames = (LPDEVNAMES)::GlobalLock(hDevNames);
    if (!pDevNames)
        return NULL;
    
    pDevNames->wDriverOffset = sizeof(DEVNAMES) / sizeof(TCHAR);

	
    _tcscpy((LPTSTR)pDevNames + pDevNames->wDriverOffset, strDriver);

    pDevNames->wDeviceOffset = pDevNames->wDriverOffset + nDriverLen + 1 ;  

	_tcscpy((LPTSTR)pDevNames + pDevNames->wDeviceOffset, pPTi->csPrinterName);

    pDevNames->wOutputOffset = pDevNames->wDeviceOffset + nDeviceLen + 1 ;

    _tcscpy((LPTSTR)pDevNames + pDevNames->wOutputOffset, strPort);
    
    ::GlobalUnlock(hDevNames);
    
    return hDevNames;
}


HANDLE  CPDE_PrinterDlg::GetDevMode(PRINTERINFO  *pPTi)
{
	if(!pPTi || !pPTi->pDevMode) return NULL;
	int info_size=pPTi->pDevMode->dmSize+pPTi->pDevMode->dmDriverExtra;
	
    HANDLE hDevMode;
    if ((hDevMode = ::GlobalAlloc(GMEM_ZEROINIT|GMEM_MOVEABLE, info_size))==NULL) 
	{      		
        return NULL;
    }
    
    LPDEVMODE pDevMode = (LPDEVMODE)::GlobalLock(hDevMode);
    if (!pDevMode) {
        ::GlobalFree(hDevMode);       
        return NULL;
    }
	memcpy(pDevMode,pPTi->pDevMode,info_size);
    
    ::GlobalUnlock(hDevMode);
    
    return hDevMode;

}



void CPDE_PrinterDlg::OnCheckReversePages() 
{
	m_pLyti->SetPageIndex(0);
	m_pLyti->SetPaperIndex(0);
	if(m_pLyti->IsPageReverse()){
		m_pLyti->SetPageReverse(FALSE);
		m_bReverse = FALSE;
	}
	else
	{
		m_pLyti->SetPageReverse(TRUE);
		m_bReverse = TRUE;
	}
	ReSetPrintRange();
	if (m_pLyti->GetZoomMode() == PRINT_ZOOM_MODE_BOOKLET)
	{
		PRINTERINFO * pPrinterInfo=this->GetCurrentPrinterInfo();
		if (pPrinterInfo&&pPrinterInfo->pDevMode)
			EnumPage_Booklet(pPrinterInfo->pDevMode->dmOrientation);
	}
	GotoPage();
}

void CPDE_PrinterDlg::OnCheckBothSide()
{
	m_bchkBothSide = m_btnCheckBothSide.GetCheck() == BST_CHECKED;
	
	if(m_bSupportDuplex)
	{
		CAmdEdt_DropItem* pFlip = m_cmbBothSideDirect.GetCurSel();
		int nFlip = (pFlip && pFlip->GetItemData() == DMDUP_HORIZONTAL) ? DMDUP_HORIZONTAL : DMDUP_VERTICAL;
		m_pLyti->SetDuplex(m_bchkBothSide ? nFlip : DMDUP_SIMPLEX);
	}
	SyncBothSideUI();
}

BOOL CPDE_PrinterDlg::SetUncheckPaperBySize(int nScaleType)
{
	if (m_pLyti->IsPaperBySize() && nScaleType == PRINT_ZOOM_MODE_CUSTOM_SCALES ||nScaleType == PRINT_ZOOM_MODE_MULTIPLE_PAGES||
		nScaleType == PRINT_ZOOM_MODE_TILE_LARGE_PAGES||nScaleType == PRINT_ZOOM_MODE_BOOKLET)
	{
		return TRUE;
	}
	return FALSE;	
}
void CPDE_PrinterDlg::UpdatePaperBySizeInfo()
{
	if (m_pLyti->m_PageList.GetSize()==0)
		return;
	CString csPrintName;
	csPrintName = GetCurrentPrinterName();
	BOOL bUpdate = FALSE;
	
	if(!csPrintName.IsEmpty() )
	{	
		if(m_pLyti->IsPaperBySize())
		{
			
			PRINTERINFO * pPrinterInfo=this->m_pPTProcess->LookupPrinterInfo(csPrintName);			
			int nPaperSizeType = 0;
			CReader_PTPage * pPTPage = m_pLyti->m_PageList.GetAt(m_pLyti->GetPageIndex());
			if(pPTPage)
			{
			
			
					nPaperSizeType = ChoosePaperByPageSize((CString)csPrintName,pPTPage->m_nPageIndex);	
			}
			pPrinterInfo=this->m_pPTProcess->LookupPrinterInfo(csPrintName);
			if(pPrinterInfo!=NULL && pPrinterInfo->pDevMode)
			{
				m_pPTDC = m_pPTProcess->GetPrinterDC(csPrintName,nPaperSizeType, pPrinterInfo->pDevMode->dmDefaultSource);
				bUpdate = TRUE;
			}	
		}
		else if (m_bUncheckPaperBySize)
		{
			PRINTERINFO * pPrinterInfo=this->m_pPTProcess->LookupPrinterInfo(csPrintName);
			if(pPrinterInfo!=NULL && pPrinterInfo->pDevMode)
			{
				if(pPrinterInfo->pDevMode->dmPaperSize != 0)
				{
					if (m_bUncheckPaperBySize)
					{
						m_bUncheckPaperBySize = FALSE;
						m_pPTDC = m_pPTProcess->GetPrinterDC(csPrintName,m_pLyti->GetPaperSize(), pPrinterInfo->pDevMode->dmDefaultSource);
						bUpdate = TRUE;
					}
				}
			}
		}
		if(m_pPTDC && bUpdate)
		{	
			m_pLyti->SetPrinterDpi_Y(m_pPTDC->GetDeviceCaps(LOGPIXELSY));
			m_pLyti->SetPrinterDpi_X(m_pPTDC->GetDeviceCaps(LOGPIXELSX));
			
			m_pLyti->SetPaperWidth  (m_pPTDC->GetDeviceCaps(PHYSICALWIDTH));
			m_pLyti->SetPaperHeight (m_pPTDC->GetDeviceCaps(PHYSICALHEIGHT));
			





			m_pLyti->SetPaperOffsetX(m_pPTDC->GetDeviceCaps(PHYSICALOFFSETX));
			m_pLyti->SetPaperOffsetY(m_pPTDC->GetDeviceCaps(PHYSICALOFFSETY));
		}
	}	
}

void CPDE_PrinterDlg::ResetEnableScalingType(int nRangeMode)
{
	
	CString str(L"");
	int nScalingType = m_pLyti->GetTempScalingType();
	if (m_pdlgScale->GetSafeHwnd())
		m_pdlgScale->InitRadioWindowText();

	
	switch(nRangeMode)
	{
	case PRINT_RANGE_CURRENT_VIEW:
		{
			if (nScalingType== PRINT_ZOOM_MODE_MULTIPLE_PAGES || nScalingType==PRINT_ZOOM_MODE_BOOKLET)
			{
				m_bUpdateTempScalingType = FALSE;
			}
		}
		break;
	case PRINT_RANGE_CURRENT_PAGE:
		{
			if (nScalingType== PRINT_ZOOM_MODE_MULTIPLE_PAGES || nScalingType==PRINT_ZOOM_MODE_BOOKLET)
			{
				m_bUpdateTempScalingType = FALSE;
			}
		}
		break;
	default:
		break;
	}

}

void CPDE_PrinterDlg::OnRadioRangeAll() 
{
	
	m_pLyti->SetRangeMode(PRINT_RANGE_ALL);
	m_pLyti->SetPageIndex(0);
	m_bReverse = TRUE;
	int nCount = m_pLyti->GetPageCount();
	
	m_pLyti->ClearPageList(m_pLyti->m_PageList);
	for(int i=0; i<nCount; i++)
	{
		CReader_PTPage* pPTPage = m_pLyti->NewPTPage(i);
		if(pPTPage) 
			pPTPage->m_bPVVisible=FALSE;	
	}
	m_pLyti->SetPaperIndex(0);
	m_pLyti->SetPageIndex(0);
	ResetEnableScalingType(m_pLyti->GetRangeMode());
	int nScaleType = this->m_pLyti->GetScaleType();
	int nScaleTempType = m_pLyti->GetTempScalingType();
	if (nScaleType!=nScaleTempType){ 
		m_pLyti->SetScaleType(nScaleTempType);
		InitScaleType();
	}
	else
		DoChangeComboPageScaling();
	m_bRefreshWnd = FALSE;

	if (nCount > 0) {
		m_csPageRanges.Format(L"1-%d", nCount);
		
		m_pEdtPageRange->SetText(m_csPageRanges);
	}



	m_pEdtPageRange->SetEnable(FALSE);





}


void CPDE_PrinterDlg::OnRadioRangeCurrentPage() 
{
	m_pLyti->SetRangeMode       (PRINT_RANGE_CURRENT_PAGE);
	m_pLyti->SetPageIndex		(0);
	m_bReverse = TRUE;
	
	m_pLyti->ClearPageList(m_pLyti->m_PageList);
	CReader_PTPage* pPTPage = m_pLyti->NewPTPage(m_nReaderIndex);
	if(pPTPage) 
		pPTPage->m_bPVVisible=FALSE;	
	m_pLyti->SetPaperIndex(0);
	m_pLyti->SetPageIndex(0);
	ResetEnableScalingType(m_pLyti->GetRangeMode());
	int nScaleType = this->m_pLyti->GetScaleType();
	int nScaleTempType = m_pLyti->GetTempScalingType();
	if (nScaleType!=nScaleTempType
		||nScaleType==PRINT_ZOOM_MODE_MULTIPLE_PAGES
		||nScaleType==PRINT_ZOOM_MODE_BOOKLET)
	{
		m_bRefreshWnd = TRUE;
	}
	else
	{
		m_bRefreshWnd = FALSE;
	}
	
	if (!m_bUpdateTempScalingType&&
		(nScaleType==PRINT_ZOOM_MODE_MULTIPLE_PAGES
		||nScaleType==PRINT_ZOOM_MODE_BOOKLET)){
			m_pLyti->SetPageScaleType(PRINT_ZOOM_MODE_FIT_PAPER);
	
	
	
			OnButtonPrintHandlingScale();
	}
	else
		DoChangeComboPageScaling();
		

	int n = m_pLyti->GetPageIndex();
	if (n >= 0) {
		m_csPageRanges.Format(L"%d", n+1);
		
		
		m_pEdtPageRange->SetText(m_csPageRanges);
	}
	

	m_pEdtPageRange->SetEnable(FALSE);


	this->GetDlgItem(IDC_PRT_COMBO_ODDEVEN)->EnableWindow(FALSE);

	this->GetDlgItem(IDC_PRT_RADIO_HANDLING_BOOKLET)->EnableWindow(FALSE);
	this->GetDlgItem(IDC_PRT_RADIO_HANDLING_MUTIPLE)->EnableWindow(FALSE);
}


void CPDE_PrinterDlg::OnRadioRangeCurrentView() 
{
	
	m_pLyti->SetRangeMode       (PRINT_RANGE_CURRENT_VIEW);
	m_pLyti->SetPageIndex		(0);
	m_bReverse = TRUE;
	
	m_pLyti->ClearPageList(m_pLyti->m_PageList);
	CReader_PTPage* pPTPage = m_pLyti->NewPTPage(m_nReaderIndex);
	if(pPTPage) 
		pPTPage->m_bPVVisible=FALSE;
	m_pLyti->SetPaperIndex(0);
	m_pLyti->SetPageIndex(0);
	ResetEnableScalingType(m_pLyti->GetRangeMode());
	int nScaleType = this->m_pLyti->GetScaleType();
	int nScaleTempType = m_pLyti->GetTempScalingType();
	if (nScaleType!=nScaleTempType
		||nScaleType==PRINT_ZOOM_MODE_MULTIPLE_PAGES
		||nScaleType==PRINT_ZOOM_MODE_BOOKLET)
	{
		m_bRefreshWnd = TRUE;
	}
	else
	{
		m_bRefreshWnd = FALSE;
	}
	
	if (!m_bUpdateTempScalingType&&
		(nScaleType==PRINT_ZOOM_MODE_MULTIPLE_PAGES
		||nScaleType==PRINT_ZOOM_MODE_BOOKLET)){
			m_pLyti->SetPageScaleType(PRINT_ZOOM_MODE_FIT_PAPER);
	
	
	
			OnButtonPrintHandlingScale();
	}
	else
		DoChangeComboPageScaling();

	
	
	m_pEdtPageRange->SetEnable(FALSE);

	this->GetDlgItem(IDC_PRT_COMBO_ODDEVEN)->EnableWindow(FALSE);
	this->GetDlgItem(IDC_PRT_RADIO_HANDLING_BOOKLET)->EnableWindow(FALSE);
	this->GetDlgItem(IDC_PRT_RADIO_HANDLING_MUTIPLE)->EnableWindow(FALSE);
}


void CPDE_PrinterDlg::OnRadioRangePages() 
{
	UpdateData();
	int nCount = m_pLyti->GetPageCount();
	if (nCount > 0) {
		m_csPageRanges.Format(L"1-%d", nCount);
		m_pEdtPageRange->SetText(m_csPageRanges);
	}
	
	m_pEdtPageRange->SetEnable(TRUE);
	m_pLyti->SetRangeMode(PRINT_RANGE_PAGES);
	m_pLyti->SetPageIndex(0);
	m_bReverse = TRUE;
	CStringArray alteredRangePages;
	this->AlterRangPagesDots((CString)m_csPageRanges,alteredRangePages);
	CString edtRangePages =(CString)m_csPageRanges;
	MakePagesCorrect(edtRangePages,alteredRangePages);
	AlterPagesToPTRangePages(alteredRangePages);
	m_pLyti->SetPaperIndex(0);
	m_pLyti->SetPageIndex(0);
	ResetEnableScalingType(m_pLyti->GetRangeMode());

	m_bBookletOrdered=TRUE;

	int nScaleType = this->m_pLyti->GetScaleType();
	int nScaleTempType = m_pLyti->GetTempScalingType();
	if (nScaleType!=nScaleTempType){ 
		m_pLyti->SetScaleType(nScaleTempType);
		InitScaleType();
	}
	else
		DoChangeComboPageScaling();
	m_bRefreshWnd = FALSE;

	



	this->GetDlgItem(IDC_PRT_COMBO_ODDEVEN)->EnableWindow(TRUE);
	this->GetDlgItem(IDC_PRT_RADIO_HANDLING_BOOKLET)->EnableWindow(TRUE);
	this->GetDlgItem(IDC_PRT_RADIO_HANDLING_MUTIPLE)->EnableWindow(TRUE);
}


void CPDE_PrinterDlg::OnUpdateEditCopies() 
{
	
	int nCopy = m_pEdtCopies->GetInt();
	m_pLyti->SetCopy(nCopy);
	this->EnableCollate();
}

void CPDE_PrinterDlg::OnCheckAutoCenter() 
{
	
	m_bchkAutoCenter = m_btnCheckAutoCenter.GetCheck() == BST_CHECKED;
	m_pLyti->SetAutoCenter(m_bchkAutoCenter);
	m_btnCheckAutoCenter.SetCheck(m_bchkAutoCenter ? BST_CHECKED : BST_UNCHECKED);
	this->GotoPage();
}

void CPDE_PrinterDlg::OnCheckAutoRotate() 
{

	m_bchkAutoRotate = m_btnCheckAutoRotate.GetCheck() == BST_CHECKED;
	m_pLyti->SetAutoRotate(m_bchkAutoRotate);
	m_btnCheckAutoRotate.SetCheck(m_bchkAutoRotate ? BST_CHECKED : BST_UNCHECKED);
	if (m_pLyti->GetZoomMode()==PRINT_ZOOM_MODE_TILE_LARGE_PAGES)
	{
		PRINTERINFO * pPrinterInfo=this->GetCurrentPrinterInfo();
		if (pPrinterInfo&&pPrinterInfo->pDevMode&&pPrinterInfo->pDevMode->dmOrientation !=m_pLyti->GetOrientation())
		{
			pPrinterInfo->pDevMode->dmOrientation =m_pLyti->GetOrientation();
			UpdateDCInfo();

		}
	}
	this->GotoPage();	
}

void CPDE_PrinterDlg::OnCheckPrintGary()
{

	m_bchkPrintGary = m_btnCheckGray.GetCheck() == BST_CHECKED;
	m_pLyti->SetPrintGray(m_bchkPrintGary);
	this->GotoPage();
}

void CPDE_PrinterDlg::OnCheckPrintAsImage()
{

	m_bchkPrintAsImage = m_btnCheckAsImg.GetCheck() == BST_CHECKED;
	m_pLyti->SetPrintAsImage(m_bchkPrintAsImage);
}

void CPDE_PrinterDlg::OnCheckPrintToFile()
{
	this->UpdateData(TRUE);

}





void CPDE_PrinterDlg::OnSelchangeComboSubset() 
{
	int nSel=this->m_cmbOddEvenRange.GetCurSelItem();
	int nSubSetMode = PRINT_SUBSET_ALL;
	int nRangeMode = m_pLyti->GetRangeMode();
	
	if(nSel==0)
	{	
		nSubSetMode=PRINT_SUBSET_ALL;
	}
	else if(nSel==1) 
	{
		nSubSetMode = PRINT_SUBSET_OLD;
	}
	else if(nSel==2)
	{
		nSubSetMode= PRINT_SUBSET_EVEN;
	}
	m_pLyti->SetSubsetMode(nSubSetMode);
	m_bReverse = TRUE; 
	
	
	switch(nRangeMode)
	{
		case PRINT_RANGE_ALL:
			OnRadioRangeAll();
			break;
		case PRINT_RANGE_CURRENT_VIEW:
		case PRINT_RANGE_SELECTED_PDF:
			OnRadioRangeCurrentView();
			break;
		case PRINT_RANGE_CURRENT_PAGE:
			OnRadioRangeCurrentPage();
			break;
		case PRINT_RANGE_PAGES:
			OnRadioRangePages();
			break;
	}
}

void CPDE_PrinterDlg::DoChangeComboPageScaling()
{
	int nSel = m_pLyti->GetScaleType();
	int nRangeMode = m_pLyti->GetRangeMode();
	int nZoomMode = m_pLyti->GetZoomMode();
	m_pLyti->SetDispMode(PRINT_DISP_MODE_SINGLE_PAGE);
	if (m_bRefreshWnd)
		this->DispModeEnableWindow();
	m_pLyti->SetDrawPageBorder(FALSE);

	
	if (nZoomMode!=PRINT_ZOOM_MODE_MULTIPLE_PAGES&&this->m_pLyti->GetChangeOrientation()!=0){
		PRINTERINFO * pPrinterInfo=this->GetCurrentPrinterInfo();
		if (pPrinterInfo&&pPrinterInfo->pDevMode)
			pPrinterInfo->pDevMode->dmOrientation =pPrinterInfo->pDevMode->dmOrientation==DMORIENT_PORTRAIT?DMORIENT_LANDSCAPE:DMORIENT_PORTRAIT;
		
		this->UpdateDCInfo();	
		this->m_pLyti->SetChangeOrientation(0);
	}

	if(nZoomMode==PRINT_ZOOM_MODE_BOOKLET)
	{
		if (this->m_pLyti->GetRangeMode()!=PRINT_RANGE_CURRENT_PAGE
			&&this->m_pLyti->GetRangeMode()!=PRINT_RANGE_CURRENT_VIEW)
		{
			ReSetPrintRange();
		}
		
		PRINTERINFO * pPrinterInfo=this->GetCurrentPrinterInfo();
		if (pPrinterInfo&&pPrinterInfo->pDevMode&&pPrinterInfo->pDevMode->dmOrientation !=m_pLyti->GetOrientation())
		{
			pPrinterInfo->pDevMode->dmOrientation =m_pLyti->GetOrientation();
			UpdateDCInfo();
		}
		m_bBookletOrdered=FALSE;
	}
	if(nZoomMode==PRINT_ZOOM_MODE_TILE_LARGE_PAGES)
	{
		PRINTERINFO * pPrinterInfo=this->GetCurrentPrinterInfo();
		if (pPrinterInfo&&pPrinterInfo->pDevMode&&pPrinterInfo->pDevMode->dmOrientation !=m_pLyti->GetOrientation())
		{
			pPrinterInfo->pDevMode->dmOrientation =m_pLyti->GetOrientation();
			UpdateDCInfo();
		}
	}
	
	int nPrintHandlingType = m_pLyti->GetPrintHandlingType();
	if (nPrintHandlingType==PRINT_HANDLING_BOOKLET)
		nSel = PRINT_ZOOM_MODE_BOOKLET;
	else if (nPrintHandlingType==PRINT_HANDLING_MULTIPEPAGESPERSHEET)
		nSel = PRINT_ZOOM_MODE_MULTIPLE_PAGES;
	else if (nPrintHandlingType==PRINT_HANDLING_TILELARGEPAGES)
		nSel = PRINT_ZOOM_MODE_TILE_LARGE_PAGES;
	else if (nPrintHandlingType==PRINT_HANDLING_NONE)
		nSel = m_pLyti->GetPageScaleType();
	m_bUncheckPaperBySize = SetUncheckPaperBySize(nSel);

	if(nSel==PRINT_ZOOM_MODE_NONE)
	{	
		m_pLyti->SetScaleType(PRINT_ZOOM_MODE_NONE);
		if (m_pdlgScale->GetSafeHwnd())
			m_pdlgScale->DoShowPageBySize(TRUE);
	}
	else if(nSel==PRINT_ZOOM_MODE_FIT_PAPER) 
	{	
		m_pLyti->SetScaleType(PRINT_ZOOM_MODE_FIT_PAPER);
		if (m_pdlgScale->GetSafeHwnd())
			m_pdlgScale->DoShowPageBySize(TRUE);
	}
	else if(nSel==PRINT_ZOOM_MODE_REDUCE_PAPER)
	{ 
		
		m_pLyti->SetScaleType(PRINT_ZOOM_MODE_REDUCE_PAPER);
		if (m_pdlgScale->GetSafeHwnd())
			m_pdlgScale->DoShowPageBySize(TRUE);
	}
	else if(nSel==PRINT_ZOOM_MODE_MULTIPLE_PAGES)
	{	
		if (m_pdlgMultiple->GetSafeHwnd()){
			m_pLyti->SetDrawPageBorder(m_pdlgMultiple->GetBePrintPageBorder());
			m_pLyti->SetOrderMode(m_nPageOrderMode); 
			if (m_nPageOrderMode>=0&&m_nPageOrderMode<=3){
				m_pdlgMultiple->SetCobPageOrderCurSel(m_nPageOrderMode);
			}
			m_pLyti->SetMargin((float)m_pdlgMultiple->GetMargin());
		}
		
		m_pLyti->SetScaleType(PRINT_ZOOM_MODE_MULTIPLE_PAGES);
		int nDispMode=PRINT_DISP_MODE_FACING;	
		m_pLyti->SetDispMode(nDispMode);
		if (m_bRefreshWnd)
		{
			this->DispModeEnableWindow();
		}
		if (m_pdlgMultiple->GetSafeHwnd()){
			if(m_pLyti->IsDrawPageBorder())
				m_pdlgMultiple->SetCheckPageBorder(TRUE);			
			else
				m_pdlgMultiple->SetCheckPageBorder(FALSE);
		}
		
		m_pLyti->SetPageIndex(0);
		m_pLyti->SetPaperIndex(0);
		if (m_pdlgMultiple->GetSafeHwnd()){
			m_pdlgMultiple->DoSelchangeComboPagesPerSheet();
		}
	}
	else if(nSel==PRINT_ZOOM_MODE_CUSTOM_SCALES)
	{
		m_pLyti->SetScaleType(PRINT_ZOOM_MODE_CUSTOM_SCALES);	
		m_pLyti->SetLayoutScale (m_dbCustomScale/100);
		if (m_pdlgScale->GetSafeHwnd()){
			m_pdlgScale->DoSelChangeCustomScale(m_dbCustomScale);
			m_pdlgScale->DoShowCustomScale(TRUE);
		}
	}
	else if(nSel==PRINT_ZOOM_MODE_BOOKLET)
	{
		if (m_pdlgBooklet->GetSafeHwnd())
			m_pLyti->SetMargin((float)m_pdlgBooklet->GetMargin());
		m_pLyti->SetOrderMode(PRINT_ORDER_HORZ); 

		
		m_pLyti->SetScaleType(PRINT_ZOOM_MODE_BOOKLET);
		
		int nDispMode=PRINT_DISP_MODE_FACING;
		m_pLyti->SetDispMode(nDispMode);
		if (m_bRefreshWnd)
		{
			this->DispModeEnableWindow();
		}
		
		PRINTERINFO * pPrinterInfo=this->GetCurrentPrinterInfo();
		DoChangeBookletOrientation(pPrinterInfo);
		
		
		int nBookletSubset = m_pLyti->GetBookletSubSet();
		if (pPrinterInfo->pDevMode){
			if (nBookletSubset == PRINT_BOOKLET_SUBSET_BOTH)
			{
				pPrinterInfo->pDevMode->dmDuplex = DMDUP_VERTICAL;
			}
			else
			{
				pPrinterInfo->pDevMode->dmDuplex = DMDUP_SIMPLEX;
			}
			m_pLyti->SetDuplex(pPrinterInfo->pDevMode->dmDuplex);
		}
		
		UpdateDCInfo();
		m_pLyti->SetVertFacingCount(1);
		m_pLyti->SetHorzFacingCount(2);

		ReSetPrintRange();
		EnumPage_Booklet(DMORIENT_LANDSCAPE);
	}	
	else if (nSel==PRINT_ZOOM_MODE_TILE_LARGE_PAGES)
	{
		m_pLyti->SetScaleType(PRINT_ZOOM_MODE_TILE_LARGE_PAGES);
		m_pLyti->SetLayoutScale (m_dbPageZoom);
		if (m_pdlgTileLarge->GetSafeHwnd()){
			m_pdlgTileLarge->SetNumDB(m_dbPageZoom);
		}
	}

	if (!m_bUpdateTempScalingType)
	{
		m_bUpdateTempScalingType = TRUE;
	}
	else
	{
		m_pLyti->SetTempScalingType(m_pLyti->GetScaleType());
	}
	this->GotoPage();	
}

void CPDE_PrinterDlg::ReSetPrintRange()
{	
	
	int nRangeMode = m_pLyti->GetRangeMode();
	m_bReverse = TRUE;
	switch(nRangeMode)
	{	
		case PRINT_RANGE_ALL:
		case PRINT_RANGE_SELECTED_PDF:
		{
			int nCount = m_pLyti->GetPageCount();
			
			m_pLyti->ClearPageList(m_pLyti->m_PageList);
			for(int i=0; i<nCount; i++)
			{
				CReader_PTPage* pPTPage = m_pLyti->NewPTPage(i);
				if(pPTPage) 
					pPTPage->m_bPVVisible=FALSE;	
			}
			m_pLyti->SetPaperIndex(0);
			m_pLyti->SetPageIndex(0);
			break;
		}
		case PRINT_RANGE_PAGES:
		{
			CStringArray alteredRangePages;
			AlterRangPagesDots((CString)m_csPageRanges,alteredRangePages);
			MakePagesCorrect((CString)m_csPageRanges,alteredRangePages);
			AlterPagesToPTRangePages(alteredRangePages);
			m_pLyti->SetPaperIndex(0);	
			m_pLyti->SetPageIndex(0);
			break;	
		}
		case PRINT_RANGE_CURRENT_VIEW:
			OnRadioRangeCurrentView();
			break;
		case PRINT_RANGE_CURRENT_PAGE:
			OnRadioRangeCurrentPage();
			break;
	}
	if(m_pLyti->GetZoomMode()==PRINT_ZOOM_MODE_BOOKLET)
	{
		m_bBookletOrdered=TRUE;
	}
}

void CPDE_PrinterDlg::DoChangeBookletOrientation(PRINTERINFO*pPrinterInfo)
{
	if (!pPrinterInfo||!pPrinterInfo->pDevMode) return;
	if (pPrinterInfo->pDevMode->dmPaperSize==256){
		if (pPrinterInfo->pDevMode->dmPaperWidth>pPrinterInfo->pDevMode->dmPaperLength){
			pPrinterInfo->pDevMode->dmOrientation = DMORIENT_PORTRAIT;
			return;
		}
	}
	pPrinterInfo->pDevMode->dmOrientation = DMORIENT_LANDSCAPE; 
}


void CPDE_PrinterDlg::DoChangeOrientation(int nPagePersheet)
{
	if (m_pLyti->GetScaleType()!=PRINT_ZOOM_MODE_MULTIPLE_PAGES) return;
	PRINTERINFO * pPrinterInfo=this->GetCurrentPrinterInfo();
	if (!pPrinterInfo||!pPrinterInfo->pDevMode) return;
	if (nPagePersheet==PRINT_FACING_2){
		if (pPrinterInfo->pDevMode->dmOrientation == DMORIENT_PORTRAIT
			&& m_pLyti->GetOrientation() == DMORIENT_PORTRAIT){
				pPrinterInfo->pDevMode->dmOrientation  = DMORIENT_LANDSCAPE;
				this->UpdateDCInfo();	
				if (pPrinterInfo->pDevMode->dmPaperSize==256&&pPrinterInfo->pDevMode->dmPaperWidth>pPrinterInfo->pDevMode->dmPaperLength) 
					this->m_pLyti->SetChangeOrientation(1);
				else
					this->m_pLyti->SetChangeOrientation(2);
		}
		else if (pPrinterInfo->pDevMode->dmOrientation == DMORIENT_LANDSCAPE 
			&& m_pLyti->GetOrientation() == DMORIENT_LANDSCAPE){
				pPrinterInfo->pDevMode->dmOrientation  = DMORIENT_PORTRAIT;
				this->UpdateDCInfo();	
				if (pPrinterInfo->pDevMode->dmPaperSize==256&&pPrinterInfo->pDevMode->dmPaperWidth>pPrinterInfo->pDevMode->dmPaperLength) 
					this->m_pLyti->SetChangeOrientation(2);
				else
					this->m_pLyti->SetChangeOrientation(1);
		}
	}
	else{
		if (this->m_pLyti->GetChangeOrientation()!=0||pPrinterInfo->pDevMode->dmOrientation != m_pLyti->GetOrientation()){ 
			pPrinterInfo->pDevMode->dmOrientation = m_pLyti->GetOrientation();
			this->UpdateDCInfo();	
			this->m_pLyti->SetChangeOrientation(0);
			
			int nTemp = m_pLyti->GetHorzFacingCount() + this->m_pLyti->GetVertFacingCount();
			this->m_pLyti->SetHorzFacingCount(nTemp-m_pLyti->GetHorzFacingCount());
			this->m_pLyti->SetVertFacingCount(nTemp-this->m_pLyti->GetVertFacingCount());
		}
	}
}

void CPDE_PrinterDlg::OnSelchangeComboPrintWhat() 
{
	int nPrintWhatMode = PRINT_WHAT_DOCUMENT;
	if (m_cmbPrintWhat.GetCurSelItem() == 1)
	{
		nPrintWhatMode = PRINT_WHAT_DOCUMENT_MAKEUPS;
	}
	else if (m_cmbPrintWhat.GetCurSelItem() == 2)
	{
		nPrintWhatMode=PRINT_WHAT_DOCUMENT_STAMPS;
	}
	else if (m_cmbPrintWhat.GetCurSelItem() == 3)
	{
		nPrintWhatMode=PRINT_WHAT_FORM_FIELDS_ONLY;
	}
	m_pLyti->SetPrintWhatMode(nPrintWhatMode);
	this->GotoPage();	
}






































void CPDE_PrinterDlg::GoToFirstPage()
{
	m_pLyti->SetPageIndex(0);
	m_pLyti->SetPaperIndex(0);
	this->GotoPage();
	return;
}


BOOL CPDE_PrinterDlg::PreTranslateMessage(MSG* pMsg) 
{
	
	if (WM_SYSKEYDOWN == pMsg->message && pMsg->wParam == VK_MENU) {
		return TRUE;
	}
	if(pMsg->message== WM_KEYDOWN){ 
		BOOL bC=(HIBYTE(::GetKeyState(VK_CONTROL)) !=0);
		if (pMsg->wParam==VK_PRIOR)
		{
			int nPageIndex=m_pLyti->GetPageIndex();
			
			
			
			return TRUE;
		}
		else if (pMsg->wParam==VK_NEXT)
		{
			int nPerPages = m_pLyti->CalcPagesPerSheet(PRINT_PAGE_COUNT_ALL); 
			int nPageCount = m_pLyti->m_PageList.GetSize();
			int nPageIndex=m_pLyti->GetPageIndex();
			int paper = nPageCount/nPerPages;
			if(nPageCount%nPerPages!=0)
				paper++;
			int lastIndex = (paper-1)*nPerPages;
			
			
			return TRUE;
		}
		m_bPressReturnKey = FALSE;
		if (pMsg->wParam==VK_RETURN){
			m_bPressReturnKey = TRUE;
		}
	
	}
	return CDialogEx::PreTranslateMessage(pMsg);
}


void CPDE_PrinterDlg::OnChangeEditRangePages() 
{
	
	
	
	
	
	UpdateData();
	CStringArray alteredRangePages;
	m_csPageRanges = m_pEdtPageRange->GetText();
	CString edtRangePages =(CString)m_csPageRanges;
	this->AlterRangPagesDots(edtRangePages,alteredRangePages);

	MakePagesCorrect(edtRangePages,alteredRangePages);
	AlterPagesToPTRangePages(alteredRangePages);

	m_pLyti->SetPaperIndex(0);
	m_pLyti->SetPageIndex(0);
	m_bBookletOrdered=TRUE;

	m_pLyti->SetPageIndex(0);
	m_bReverse = TRUE;
	ResetEnableScalingType(m_pLyti->GetRangeMode());
	m_bRefreshWnd = FALSE;
	DoChangeComboPageScaling();

}


#define  PTV_REG_SECTION_PRINTER  L"printer"
static wchar_t* _gPrinterKey[] = 
{
	L"ZoomMode",
	L"LayoutScale",
	L"Arrange",
	L"PageOrder",
	L"PagesPerSheetMode",
	L"HorzFacingCount",
	L"VertFacingCount",
	L"PrintBorder",
	L"AutoCenter",
	L"AutoRotate",
	L"PrintWhat",
	L"PrinterName",
	L"Collate",
	L"Gray",
	L"CustomScale",
	L"PaperSizeByPage",
	L"ReversePages",
	L"PrintAsImage",
	L"Margins",
	L"PageScale",
	L"PageZoom",
	L"BookletMargins"
};






#define  PTV_ENTRY_HORZ_FACING_COUNT      L"HorzFacingCount"
#define  PTV_ENTRY_VERT_FACING_COUNT      L"VertFacingCount"





void  CPDE_PrinterDlg::SaveState()
{
	this->UpdateData(TRUE);
	if(this->m_pLyti->IsInitPagesPerSheet)
		return;
	CAmdEdt_RegisterMgr reg;
	reg.WriteProfileInt(PTV_REG_SECTION_PRINTER, PTV_ENTRY_HORZ_FACING_COUNT, m_pLyti->GetHorzFacingCount());
	reg.WriteProfileInt(PTV_REG_SECTION_PRINTER, PTV_ENTRY_VERT_FACING_COUNT, m_pLyti->GetVertFacingCount());
}


void  CPDE_PrinterDlg::LoadState()
{
	BOOL beBooklet = FALSE;

	if(this->m_pLyti->IsInitPagesPerSheet)
		return;
	CAmdEdt_RegisterMgr reg;
	
	if(reg.GetEntryCounts(PTV_REG_SECTION_PRINTER)<=0)
		return;
	m_pLyti->SetHorzFacingCount(reg.GetProfileInt(PTV_REG_SECTION_PRINTER, PTV_ENTRY_HORZ_FACING_COUNT, m_pLyti->GetHorzFacingCount()));
	m_pLyti->SetVertFacingCount(reg.GetProfileInt(PTV_REG_SECTION_PRINTER, PTV_ENTRY_VERT_FACING_COUNT, m_pLyti->GetVertFacingCount()));
}


void	CPDE_PrinterDlg::EnumPage_PaperSize()
{
	int nCountPage = m_pPDFProcess->GetPageCount();
	for(int j=0; j<nCountPage; j++)
	{
		m_pPDFProcess->m_pAllPagePaperSize[j] = 9;		
	}
	
	CString csPrintName;
	csPrintName = GetCurrentPrinterName();
	float fPrevPageHeight = 0.0;
	float fPrevPageWidth = 0.0;
	int		nPrevType = -1;
	for(int i=0; i<nCountPage; i++)
	{
		int nType = -1;
		float fPageHeight = m_pPDFProcess->GetPageHeight(i);
		float fPageWidth = m_pPDFProcess->GetPageWidth(i);
		if(fPageWidth==fPrevPageWidth && fPageHeight==fPrevPageHeight && nPrevType!=-1)
		{
			m_pPDFProcess->ChoosePrintPaperSize(i,nPrevType);
		}
		else
		{
			nType = ChoosePaperByPageSize((CString)csPrintName,i);
		}
		fPrevPageWidth = fPageWidth;
		fPrevPageHeight = fPageHeight;
		nPrevType=nType;
	}
}
BOOL CPDE_PrinterDlg::CheckValidityOfInputData()
{
	if (this->m_pLyti->GetRangeMode()==PRINT_RANGE_PAGES)
	{
		if (!IsPagesCorrect((CString)m_csPageRanges)) 
		{
			CString strWarn = this->LoadString(IDS_PRINTER_RANGEVALID);
			iAmdEdt_PrintProvider::ShowMessageBox(strWarn,MB_ICONEXCLAMATION|MB_OK);
			return FALSE;
		}
	}

	CString strText(L"");

	strText = m_pEdtCopies->GetText();
	strText.TrimLeft();
	strText.TrimRight(); 
	if(strText.IsEmpty())
	{
		iAmdEdt_PrintProvider::ShowMessageBox(L"The value of 'copies' cannot be empty. Please enter a value.",MB_OK);
		
		m_pEdtCopies->SetInt(1);
		return FALSE;	
	}
	else
	{	int nCopy = _ttoi(strText.GetBuffer(strText.GetLength()));
	if (nCopy<=0)
	{
		iAmdEdt_PrintProvider::ShowMessageBox(L"The value of 'copies' cannot be empty. Please enter a value.",MB_OK);
		
		m_pEdtCopies->SetInt(1);
		return FALSE;	
	}
	if(nCopy>=10 && nCopy<=10000)
	{
		CString csCopies=L"";
		csCopies.Format(this->LoadString(IDS_PRINT_COPIES),nCopy);
		if(iAmdEdt_PrintProvider::ShowMessageBox(csCopies,MB_ICONEXCLAMATION|MB_YESNO )==IDNO)
			return FALSE;	
	}
	if (nCopy>10000)
	{
		iAmdEdt_PrintProvider::ShowMessageBox(L"The value of 'copies' cannot be empty. Please enter a value.",MB_OK);
		
		m_pEdtCopies->SetInt(1);
		return FALSE;
	}

	}
	int nScaleType = m_pLyti->GetScaleType();
	
	if (nScaleType==PRINT_ZOOM_MODE_MULTIPLE_PAGES||nScaleType==PRINT_ZOOM_MODE_BOOKLET)
	{
		CString szNum;
		if (nScaleType==PRINT_ZOOM_MODE_MULTIPLE_PAGES){
			if (m_pdlgMultiple->GetSafeHwnd()){
					szNum = m_pdlgMultiple->GetMarginText();
			}
		}
		else{
			if (m_pdlgBooklet->GetSafeHwnd()){
					szNum = m_pdlgBooklet->GetMarginText();
			}
		}
		double dbNum =0.2;

		float fMarginsMax = ChangeUnit(PRINT_PAGE_MARGIN_MAX,UNIT_INCH,iAmdEdt_PrintProvider::GetDocUnit(),0);
		CString csDefMarginsMax;
		if (iAmdEdt_PrintProvider::GetDocUnit()==UNIT_POINT||iAmdEdt_PrintProvider::GetDocUnit()==UNIT_MM)
			csDefMarginsMax.Format(L"%.1f",fMarginsMax);
		else if (iAmdEdt_PrintProvider::GetDocUnit()==UNIT_CM||iAmdEdt_PrintProvider::GetDocUnit()==UNIT_PICA)
			csDefMarginsMax.Format(L"%.2f",fMarginsMax);
		else
			csDefMarginsMax.Format(L"%.3f",fMarginsMax);

		if(m_pReader_PrintProvider)
		{
			iAmdEdt_PrintProvider::GetFormatSymbolString((LPWSTR)(LPCWSTR)csDefMarginsMax,FALSE);
		}
		double dbMarginsMax = wcstod(csDefMarginsMax.GetBuffer(csDefMarginsMax.GetLength()),NULL);
		double dTemp = dbNum-dbMarginsMax;
		BOOL   beNumber = TRUE;
		int		bPointCount = 0;
		for (int i=0;i<szNum.GetLength();i++)
		{
			wchar_t wCh = szNum.GetAt(i);
			if (wCh=='.')
			{
				bPointCount++;
				if (bPointCount>=2)
				{
					beNumber = FALSE;
					break;
				}
				continue;
			}
			if (isdigit(wCh)==0)
			{
				beNumber = FALSE;
				break;
			}
		}

	}
	
	if (nScaleType==PRINT_ZOOM_MODE_TILE_LARGE_PAGES)
	{
		CString szNum;
		if (m_pdlgTileLarge->GetSafeHwnd()){
			szNum = m_pdlgTileLarge->GetOverlapText();
		}
		if(m_pReader_PrintProvider)
			iAmdEdt_PrintProvider::GetFormatSymbolString((LPWSTR)(LPCWSTR)szNum,TRUE);
		double dbNum =(double)wcstod(szNum.GetBuffer(szNum.GetLength()),NULL);

		float fOverlapsMax = ChangeUnit(PRINT_POSTER_OVERLAP_MAX,UNIT_INCH,iAmdEdt_PrintProvider::GetDocUnit(),0);
		CString csDefOverlapMax;
		if (iAmdEdt_PrintProvider::GetDocUnit()==UNIT_POINT||iAmdEdt_PrintProvider::GetDocUnit()==UNIT_MM)
			csDefOverlapMax.Format(L"%.1f",fOverlapsMax);
		else if (iAmdEdt_PrintProvider::GetDocUnit()==UNIT_CM||iAmdEdt_PrintProvider::GetDocUnit()==UNIT_PICA)
			csDefOverlapMax.Format(L"%.2f",fOverlapsMax);
		else
			csDefOverlapMax.Format(L"%.3f",fOverlapsMax);
		if(m_pReader_PrintProvider)
		{
			iAmdEdt_PrintProvider::GetFormatSymbolString((LPWSTR)(LPCWSTR)csDefOverlapMax,FALSE);
		}
		double dbOverlapMax = wcstod(csDefOverlapMax.GetBuffer(csDefOverlapMax.GetLength()),NULL);

	}
	
	if (nScaleType==PRINT_ZOOM_MODE_TILE_LARGE_PAGES || nScaleType == PRINT_ZOOM_MODE_CUSTOM_SCALES)
	{
		CString szNum;
		if (nScaleType==PRINT_ZOOM_MODE_TILE_LARGE_PAGES){
			if (m_pdlgTileLarge->GetSafeHwnd()){
				szNum = m_pdlgTileLarge->GetPageZoomScaleText();
			}
		}
		else if (nScaleType == PRINT_ZOOM_MODE_CUSTOM_SCALES){
			if (m_pdlgScale->GetSafeHwnd()){
				szNum = m_pdlgScale->GetCustomScaleText();
			}
		}
		if(m_pReader_PrintProvider)
			iAmdEdt_PrintProvider::GetFormatSymbolString((LPWSTR)(LPCWSTR)szNum,TRUE);
		double dbNum =(double)wcstod(szNum.GetBuffer(szNum.GetLength()),NULL);
		if (dbNum<=0.00 || dbNum >800.00)
		{
			CString wsTemp = L"Page zoom must be between %.1f%% and %d%% ";
			
			CString wsWarn = L"";
			wsWarn.Format(wsTemp,0.1,800);
			iAmdEdt_PrintProvider::ShowMessageBox(wsWarn,MB_OK|MB_ICONEXCLAMATION);
			if (nScaleType==PRINT_ZOOM_MODE_TILE_LARGE_PAGES){
				if (m_pdlgTileLarge->GetSafeHwnd()){
					m_pdlgTileLarge->SetPageZoomScaleFocus();
				}
			}
			else if (nScaleType == PRINT_ZOOM_MODE_CUSTOM_SCALES){
				if (m_pdlgScale->GetSafeHwnd()){
					m_pdlgScale->SetCustomScaleFocus();
				}
			}
			return FALSE;
		}
	}
	
	if (m_pdlgMultiple->GetSafeHwnd()){
		int nHorzFacingCount=m_pdlgMultiple->GetHorzFacingNum();
		int nVertFacingCount=m_pdlgMultiple->GetVertFacingNum();					

	}
	if(GetPrintScale() <= 0.0)
	{
		iAmdEdt_PrintProvider::ShowMessageBox(L"Please enter a different scale value.",MB_OK|MB_ICONEXCLAMATION);
		return FALSE;
	}
	return TRUE;
}

void CPDE_PrinterDlg::EnumPage_TileLargePages()
{
	PRINTERINFO * pPrinterInfo=this->GetCurrentPrinterInfo();
	if(pPrinterInfo)
	{
		if(pPrinterInfo->pDevMode)
		{	
			pPrinterInfo->pDevMode->dmCopies=m_nCopies; 
			pPrinterInfo->pDevMode->dmCollate = (m_bchkCollate) ? DMCOLLATE_TRUE : DMCOLLATE_FALSE;	   
			pPrinterInfo->pDevMode->dmColor = (m_bchkMonochrome) ? DMCOLOR_MONOCHROME : DMCOLOR_COLOR;  
			if (m_pLyti->GetZoomMode() == PRINT_ZOOM_MODE_BOOKLET)
			{
				
				int nBookletSubset = m_pLyti->GetBookletSubSet();
				if (nBookletSubset == PRINT_BOOKLET_SUBSET_BOTH)
				{
					pPrinterInfo->pDevMode->dmDuplex = DMDUP_HORIZONTAL;
				}
				else
				{
					pPrinterInfo->pDevMode->dmDuplex = DMDUP_SIMPLEX;
				}
			}

			this->m_pLyti->SetMonochrome(m_bchkMonochrome); 
		}		
		UpdateDCInfo();
		HANDLE hDevNames=this->GetDevNames(pPrinterInfo);
		HANDLE hDevMode =this->GetDevMode(pPrinterInfo);
		if(hDevNames && hDevMode)
		{
			iAmdEdt_PrintProvider::SetDefaultPrinterDevMode(hDevNames,hDevMode);		
		}
		else
		{		
			if (hDevNames)	GlobalFree(hDevNames);
			if (hDevMode)   GlobalFree(hDevMode);
		}	
	}
	
	if (m_pLyti->GetZoomMode()==PRINT_ZOOM_MODE_TILE_LARGE_PAGES)
	{
		int nCount=m_pLyti->m_PageList.GetSize();
		for(int i=0;i<nCount;i++)
		{
			CReader_PTPage * pPTPage=m_pLyti->m_PageList.GetAt(i);
			if(pPTPage->m_nPageIndex!=-1)
			{
				m_stcPTPreview.CountPosterPapersPerPageInRow(pPTPage);
			}
		}
		
		EnumPage_PTScale();
	}
}
void CPDE_PrinterDlg::OnOK() 
{	
	
	
	if (!m_bAutoCloseWnd && !this->IsWindowVisible()) return;

	
	this->UpdateData(TRUE);	
	if(!m_pPDFProcess->GetPDFDocument())
		EndDialog(IDOK);

	BOOL bValid = CheckValidityOfInputData();
	if (!bValid) return;
	
    SaveState(); 

	
	m_nCopies = m_pEdtCopies->GetInt();
	
	PRINTERINFO * pPrinterInfo=this->GetCurrentPrinterInfo();
	if(pPrinterInfo)
	{
		this->m_pPTProcess->GetPCLOptimizationFlag(pPrinterInfo);
		if(pPrinterInfo->pDevMode)
		{	
			pPrinterInfo->pDevMode->dmCopies = 1;
			pPrinterInfo->pDevMode->dmCollate = DMCOLLATE_FALSE;	   
			pPrinterInfo->pDevMode->dmColor = (m_bchkMonochrome) ? DMCOLOR_MONOCHROME : DMCOLOR_COLOR;  
			if (m_pLyti->GetZoomMode() == PRINT_ZOOM_MODE_BOOKLET)
			{
				
				int nBookletSubset = m_pLyti->GetBookletSubSet();
				pPrinterInfo->pDevMode->dmDuplex = (nBookletSubset == PRINT_BOOKLET_SUBSET_BOTH) ? DMDUP_HORIZONTAL : DMDUP_SIMPLEX;
			}
			else if (m_bSupportDuplex)
			{
				
				
				
				CAmdEdt_DropItem* pFlip = m_cmbBothSideDirect.GetCurSel();
				int nFlip = (pFlip && pFlip->GetItemData() == DMDUP_HORIZONTAL) ? DMDUP_HORIZONTAL : DMDUP_VERTICAL;
				pPrinterInfo->pDevMode->dmDuplex = m_bchkBothSide ? nFlip : DMDUP_SIMPLEX;
				pPrinterInfo->pDevMode->dmFields |= DM_DUPLEX;
				m_pLyti->SetDuplex(pPrinterInfo->pDevMode->dmDuplex);
			}
			this->m_pLyti->SetMonochrome(m_bchkMonochrome); 
		}		
		if (!UpdateDCInfo())
		{
			return;
		}
	}	
	if (m_pLyti->GetZoomMode()==PRINT_ZOOM_MODE_TILE_LARGE_PAGES){
		int nCount=m_pLyti->m_PageList.GetSize();
		for(int i=0;i<nCount;i++){
			CReader_PTPage * pPTPage=m_pLyti->m_PageList.GetAt(i);
			if(pPTPage->m_nPageIndex!=-1){
				m_stcPTPreview.CountPosterPapersPerPageInRow(pPTPage);
			}
		}
		EnumPage_PTScale();
	}
	this->MoveWindow(0,0,0,0);
	this->CenterWindow();	
	ShowWindow(SW_HIDE);
	if(m_pReader_PrintProvider)
		m_pReader_PrintProvider->OnBeforeDocumentPrint();
	
	
	
	{
		BOOL bManualDuplex = (!m_bSupportDuplex && m_bchkBothSide && m_pLyti->GetZoomMode()!=PRINT_ZOOM_MODE_BOOKLET);
		BOOL bPrinted = FALSE;
		if(bManualDuplex)
			bPrinted = DoManualDuplex();
		if(!bPrinted)
			DoOnePrintPass();
	}
	if(m_pReader_PrintProvider)
		m_pReader_PrintProvider->OnAfterDocumentPrint();
	if (pPrinterInfo) 
	{
		if (pPrinterInfo->pDevMode)
			pPrinterInfo->pDevMode->dmOrientation = pPrinterInfo->nDmOrientation;
		if (m_pLyti->IsPaperBySize()){ 
			if(m_pLyti->GetPaperSize()!=-1)
			{
				if (pPrinterInfo->pDevMode)
					pPrinterInfo->pDevMode->dmPaperSize = m_pLyti->GetPaperSize();
			}
		}
		HANDLE hDevNames=this->GetDevNames(pPrinterInfo);
		HANDLE hDevMode =this->GetDevMode(pPrinterInfo);
		if(hDevNames && hDevMode)
		{
			iAmdEdt_PrintProvider::SetDefaultPrinterDevMode(hDevNames,hDevMode);		
		}
		else
		{		
			if (hDevNames)	GlobalFree(hDevNames);
			if (hDevMode)   GlobalFree(hDevMode);
		}
	}
	
	EndDialog(IDOK);          
}

void CPDE_PrinterDlg::OnCancel()
{
	CDialogEx::OnCancel();
}
void CPDE_PrinterDlg::EnableAllWindows()
{
	this->GetDlgItem(IDC_PRT_RADIO_HANDLING_SIZE)->EnableWindow(TRUE);
	this->GetDlgItem(IDC_PRT_RADIO_HANDLING_MUTIPLE)->EnableWindow(TRUE);
	this->GetDlgItem(IDC_PRT_RADIO_HANDLING_BOOKLET)->EnableWindow(TRUE);
	this->GetDlgItem(IDC_PRT_RADIO_HANDLING_POSTER)->EnableWindow(TRUE);

	if (m_pdlgScale->GetSafeHwnd()){
		m_pdlgScale->SetEnableAllWindows(TRUE);
	}
	if (m_pdlgTileLarge->GetSafeHwnd()){
		m_pdlgTileLarge->SetEnableAllWindows(TRUE);
	}
	if (m_pdlgMultiple->GetSafeHwnd()){
		m_pdlgMultiple->SetEnableAllWindows(TRUE);
	}
	if (m_pdlgBooklet->GetSafeHwnd()){
		m_pdlgBooklet->SetEnableAllWindows(TRUE);
	}

	this->GetDlgItem(IDC_PRT_BTN_PROPERTIES)->EnableWindow(TRUE);
	this->GetDlgItem(IDC_PRT_BTN_SUMMARIZE)->EnableWindow(TRUE);

	this->GetDlgItem(IDC_PRT_CHECK_REVERSE_PAGES)->EnableWindow(TRUE);
	this->GetDlgItem(IDC_PRT_CHECK_AUTO_CENTER)->EnableWindow(TRUE);
	this->GetDlgItem(IDC_PRT_CHECK_AUTO_ROTATE)->EnableWindow(TRUE);

	this->GetDlgItem(IDC_CHCK_ZSB_PRINT_GRAY)->EnableWindow(TRUE);
	
	this->GetDlgItem(IDC_PRT_RADIO_ALLPAGES)->EnableWindow(TRUE);
	this->GetDlgItem(IDC_PRT_RADIO_CRUVIEW)->EnableWindow(TRUE);
	this->GetDlgItem(IDC_PRT_RADIO_CURPAGE)->EnableWindow(TRUE);
	this->GetDlgItem(IDC_PRT_RADIO_PAGESEC)->EnableWindow(TRUE);
	
	m_pEdtPageRange->SetEnable(TRUE);
	
	this->GetDlgItem(IDOK)->EnableWindow(TRUE);
	m_edtMagnification.EnableWindow(TRUE);
	
	m_pEdtCopies->SetEnable(TRUE);
	m_cmbPrinterName.EnableWindow(TRUE);
	m_cmbPrintWhat.EnableWindow(TRUE);
	m_cmbOddEvenRange.EnableWindow(TRUE);	
}
struct _PaperSizeItem {
	UINT uSizeID;
	UINT uTitleID;
};
static _PaperSizeItem _gPaperSizes[] = {
	{DMPAPER_LETTER, IDS_DMPAPER_LETTER},{DMPAPER_TABLOID,IDS_DMPAPER_TABLOID},{DMPAPER_LEDGER,IDS_DMPAPER_LEDGER},
	{DMPAPER_LEGAL,IDS_DMPAPER_LEGAL},{DMPAPER_A2,IDS_DMPAPER_A2},{DMPAPER_A3,IDS_DMPAPER_A3},
	{DMPAPER_A4,IDS_DMPAPER_A4},{DMPAPER_A5,IDS_DMPAPER_A5},{DMPAPER_B4,IDS_DMPAPER_B4},
	{DMPAPER_B5,IDS_DMPAPER_B5}
};
void CPDE_PrinterDlg::InitPaperSize( CString csPrinterName )
{
	PRINTERINFO * pPrinterInfo=this->m_pPTProcess->LookupPrinterInfo(csPrinterName);
	if (pPrinterInfo&&pPrinterInfo->pDevMode){
		m_pLyti->SetPaperSize(pPrinterInfo->pDevMode->dmPaperSize);
	}
	int n = sizeof(_gPaperSizes) / sizeof(_PaperSizeItem);
	for (int i = 0; i < n; i++) {
		CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", _gPaperSizes[i].uTitleID);
		CAmdEdt_DropItem* p =m_cmbPaperSize.AddString(cs);
		m_cmbPaperSize.SetItemData(p, _gPaperSizes[i].uSizeID);
	}
	m_cmbPaperSize.SetCurSel(6);
	m_pLyti->SetPaperSize(DMPAPER_A4);
}







void CPDE_PrinterDlg::SaveDocument_Portfolio(int rangemode,int oldPageIndex,BOOL beChangeMode)
{
	
}


void CPDE_PrinterDlg::InitDocument_ChangeMode(int rangemode,int pageIndex,int oldPageIndex,BOOL beChangeMode)
{
	m_csTipPortfolio.Empty();
	CString	csFilePath;
	LPBASE_PORTFOLIO	lpBasePortfolio=NULL;
	
	if (csFilePath.IsEmpty())
	{
		return;
	}
	m_pLyti->SetPortfolioPos(pageIndex+1);
	
	



	
	m_pLyti->ClearPageList(m_pLyti->m_PageList);

	if (!lpBasePortfolio->PDFProcess.GetPDFDocument())
	{
		lpBasePortfolio->PDFProcess.SetOpenFile(csFilePath);
		lpBasePortfolio->PDFProcess.InitPDFDocument(csFilePath,lpBasePortfolio->csPDFFilePassword);
		lpBasePortfolio->PDFProcess.DelAllPageMapItems();
		lpBasePortfolio->PDFProcess.InitAllPageMapItems();
	}

	
	m_pLyti->SetRangeMode(rangemode);
	m_pLyti->SetInSummarizeCommentsMode(TRUE);
	m_pLyti->SetPageCount(lpBasePortfolio->PDFProcess.GetPageCount());
	m_pLyti->SetPageIndex(0);
	m_pLyti->SetPaperIndex(0);

	Init(m_pLyti,&lpBasePortfolio->PDFProcess,this->m_pPTProcess,this->m_pReader_PrintProvider);
	
	m_stcPTPreview.Init(this ,m_pLyti);

    int nPageCount=this->m_pLyti->GetPageCount();
	m_csPageRanges.Format(L"1-%ld",nPageCount);
	
	this->UpdateData(FALSE);
	
	if(m_pLyti->m_PageList.GetSize()==0)
	{		
		for(int page=0; page<nPageCount; page++)
		{
			CReader_PTPage* pPTPage = m_pLyti->NewPTPage(page);
			if(pPTPage) 
			{
				pPTPage->m_nPageIndex = page;
				pPTPage->m_bPVVisible=FALSE;
			}
		}
	}
	
	

	SaveDocument_Portfolio(rangemode,pageIndex,FALSE);

	
	this->MovePreview();
	
	int nCountPage = m_pPDFProcess->GetPageCount();
	for(int j=0; j<nCountPage; j++)
	{
		m_pPDFProcess->m_pAllPagePaperSize[j] = -1;	
	}

	this->m_bInit=TRUE;
	this->GotoPage();
}




void CPDE_PrinterDlg::DoChangePrintHandlingType(int nScaleType,BOOL beInit)
{
	int nPrintHandlingType = PRINT_HANDLING_NONE;
	if (nScaleType==PRINT_ZOOM_MODE_BOOKLET){
		nPrintHandlingType = PRINT_HANDLING_BOOKLET;
	}
	else if (nScaleType==PRINT_ZOOM_MODE_MULTIPLE_PAGES){
		nPrintHandlingType = PRINT_HANDLING_MULTIPEPAGESPERSHEET;
	}
	else if (nScaleType==PRINT_ZOOM_MODE_TILE_LARGE_PAGES){
		nPrintHandlingType = PRINT_HANDLING_TILELARGEPAGES;
	}
	else{
		nPrintHandlingType = PRINT_HANDLING_NONE;
	}
	if (nPrintHandlingType != PRINT_HANDLING_NONE&&
		m_pLyti->GetPrintHandlingType()==nPrintHandlingType&&
		!beInit)
		return;
	m_pLyti->SetPrintHandlingType(nPrintHandlingType);
	m_bRefreshWnd = TRUE;
	m_pLyti->SetPageIndex(0);
	m_pLyti->SetPaperIndex(0);
	DoChangeComboPageScaling();
	m_bRefreshWnd = FALSE;
}

void CPDE_PrinterDlg::InitScaleType()
{
	int nScaleType = this->m_pLyti->GetScaleType();
	if (nScaleType==PRINT_ZOOM_MODE_BOOKLET)
	{
	
	
		OnButtonPrintHandlingScale();
		return;
	}
	if (nScaleType==PRINT_ZOOM_MODE_BOOKLET){
	
	
		m_pLyti->SetPrintHandlingType(PRINT_HANDLING_BOOKLET);
		CreatePrintHandlingSonWnd(PRINT_HANDLING_BOOKLET_WND);
		DoChangePrintHandlingType(PRINT_ZOOM_MODE_BOOKLET,TRUE);
	}
	else if (nScaleType==PRINT_ZOOM_MODE_MULTIPLE_PAGES){
	
	
		m_pLyti->SetPrintHandlingType(PRINT_HANDLING_MULTIPEPAGESPERSHEET);
		CreatePrintHandlingSonWnd(PRINT_HANDLING_MULTIPEPAGESPERSHEET_WND);
		DoChangePrintHandlingType(PRINT_ZOOM_MODE_MULTIPLE_PAGES,TRUE);
	}
	else if (nScaleType==PRINT_ZOOM_MODE_TILE_LARGE_PAGES){
	
		m_pLyti->SetPrintHandlingType(PRINT_HANDLING_TILELARGEPAGES);
		CreatePrintHandlingSonWnd(PRINT_HANDLING_TILELARGEPAGES_WND);
		DoChangePrintHandlingType(PRINT_ZOOM_MODE_TILE_LARGE_PAGES,TRUE);
	}
	else{
	
		OnButtonPrintHandlingScale();
	}
}

void CPDE_PrinterDlg::OnButtonPrintHandlingScale()
{
	
	CRect rcPTPreview;
	this->m_stcPTPreview.GetWindowRect(&rcPTPreview);
	this->ScreenToClient(&rcPTPreview);
	rcPTPreview.InflateRect(6, 6);
	this->InvalidateRect(&rcPTPreview);


	CreatePrintHandlingSonWnd(PRINT_HANDLING_SCALE_WND);

	if (m_pLyti->GetPrintHandlingType()==PRINT_HANDLING_NONE) {
		if (m_pdlgScale->GetSafeHwnd()){ 
			m_pdlgScale->InitButton();
		}
		return;
	}
	m_bRefreshWnd = TRUE;
	m_pLyti->SetPageIndex(0);
	m_pLyti->SetPaperIndex(0);
	if (m_pdlgScale->GetSafeHwnd()){
		m_pdlgScale->InitButton();
	}
	m_pLyti->SetPrintHandlingType(PRINT_HANDLING_NONE);
	DoChangeComboPageScaling();
	m_bRefreshWnd = FALSE;

}

void CPDE_PrinterDlg::OnButtonPrintHandlingTileLargePages()
{
	
	CRect rcPTPreview;
	this->m_stcPTPreview.GetWindowRect(&rcPTPreview);
	this->ScreenToClient(&rcPTPreview);
	rcPTPreview.InflateRect(6, 6);
	this->InvalidateRect(&rcPTPreview);

	CreatePrintHandlingSonWnd(PRINT_HANDLING_TILELARGEPAGES_WND);
	DoChangePrintHandlingType(PRINT_ZOOM_MODE_TILE_LARGE_PAGES);

}

void CPDE_PrinterDlg::OnButtonPrintHandlingMultiplePages()
{
	
	CRect rcPTPreview;
	this->m_stcPTPreview.GetWindowRect(&rcPTPreview);
	this->ScreenToClient(&rcPTPreview);
	rcPTPreview.InflateRect(6, 6);
	this->InvalidateRect(&rcPTPreview);


	CreatePrintHandlingSonWnd(PRINT_HANDLING_MULTIPEPAGESPERSHEET_WND);
	DoChangePrintHandlingType(PRINT_ZOOM_MODE_MULTIPLE_PAGES);
}

void CPDE_PrinterDlg::OnButtonPrintHandlingBooklet()
{
	
	CRect rcPTPreview;
	this->m_stcPTPreview.GetWindowRect(&rcPTPreview);
	this->ScreenToClient(&rcPTPreview);
	rcPTPreview.InflateRect(6, 6);
	this->InvalidateRect(&rcPTPreview);

	CreatePrintHandlingSonWnd(PRINT_HANDLING_BOOKLET_WND);
	DoChangePrintHandlingType(PRINT_ZOOM_MODE_BOOKLET);
}


void CPDE_PrinterDlg::OnSetFocus(CWnd* pNewWnd)
{
	
	CDialogEx::OnSetFocus(pNewWnd);
}




void CPDE_PrinterDlg::CreatePrintHandlingSonWnd(int nSonWndType)    
{
	



	CRect rcStc;
	GetDlgItem(IDC_PRT_STATIC_HANDLING_WND)->GetWindowRect(&rcStc);
	ScreenToClient(&rcStc);
	switch (nSonWndType)
	{
	case PRINT_HANDLING_SCALE_WND:
		{
			if (m_pdlgScale == NULL){
				m_pdlgScale = new CPDE_PrinterScaleDlg(this);
				ASSERT(m_pdlgScale!=NULL);
				m_pdlgScale->SetParentWnd(this);
				m_pdlgScale->Create(IDD_PRT_CHILD_SIZE, this);
				
				m_pdlgScale->MoveWindow(rcStc);
				m_pdlgScale->ShowWindow(SW_SHOW);
			}
			else{
				if (m_pdlgScale->GetSafeHwnd()&&!m_pdlgScale->IsWindowVisible()){
					m_pdlgScale->ShowWindow(SW_SHOW);
				}
			}
			
			if (m_pdlgTileLarge->GetSafeHwnd())
				m_pdlgTileLarge->ShowWindow(SW_HIDE);
			if (m_pdlgMultiple->GetSafeHwnd())
				m_pdlgMultiple->ShowWindow(SW_HIDE);
			if (m_pdlgBooklet->GetSafeHwnd())
				m_pdlgBooklet->ShowWindow(SW_HIDE);
		}
		break;
	case PRINT_HANDLING_TILELARGEPAGES_WND:
		{
			if (m_pdlgTileLarge == NULL){
				m_pdlgTileLarge = new CPDE_PrinterTileLargeDlg(this);
				ASSERT(m_pdlgTileLarge!=NULL);
				m_pdlgTileLarge->SetParentWnd(this);
				m_pdlgTileLarge->Create(IDD_PRT_CHILD_POSTER, this);

				
				m_pdlgTileLarge->MoveWindow(rcStc);
				m_pdlgTileLarge->ShowWindow(SW_SHOW);
			}
			else{
				if (m_pdlgTileLarge->GetSafeHwnd()&&!m_pdlgTileLarge->IsWindowVisible()){
					m_pdlgTileLarge->ShowWindow(SW_SHOW);
				}
			}
			
			if (m_pdlgScale->GetSafeHwnd())
				m_pdlgScale->ShowWindow(SW_HIDE);
			if (m_pdlgMultiple->GetSafeHwnd())
				m_pdlgMultiple->ShowWindow(SW_HIDE);
			if (m_pdlgBooklet->GetSafeHwnd())
				m_pdlgBooklet->ShowWindow(SW_HIDE);
		}
		break;
	case PRINT_HANDLING_MULTIPEPAGESPERSHEET_WND:
		{
			if (m_pdlgMultiple == NULL){
				m_pdlgMultiple = new CPDE_PrinterMultipleDlg(this);
				ASSERT(m_pdlgMultiple!=NULL);
				m_pdlgMultiple->SetParentWnd(this);
				m_pdlgMultiple->Create(IDD_PRT_CHILD_MULTIPLE, this);

				
				m_pdlgMultiple->MoveWindow(rcStc);
				m_pdlgMultiple->ShowWindow(SW_SHOW);
			}
			else{
				if (m_pdlgMultiple->GetSafeHwnd()&&!m_pdlgMultiple->IsWindowVisible()){
					m_pdlgMultiple->ShowWindow(SW_SHOW);
				}
			}
			
			if (m_pdlgScale->GetSafeHwnd())
				m_pdlgScale->ShowWindow(SW_HIDE);
			if (m_pdlgTileLarge->GetSafeHwnd())
				m_pdlgTileLarge->ShowWindow(SW_HIDE);
			if (m_pdlgBooklet->GetSafeHwnd())
				m_pdlgBooklet->ShowWindow(SW_HIDE);
		}
		break;
	case PRINT_HANDLING_BOOKLET_WND:
		{
			if (m_pdlgBooklet == NULL){
				m_pdlgBooklet = new CPDE_PrinterBookletDlg(this);
				ASSERT(m_pdlgBooklet!=NULL);
				m_pdlgBooklet->SetParentWnd(this);
				m_pdlgBooklet->Create(IDD_PRT_CHILD_BOOKLET, this);

				
				m_pdlgBooklet->MoveWindow(rcStc);
				m_pdlgBooklet->ShowWindow(SW_SHOW);
			}
			else{
				if (m_pdlgBooklet->GetSafeHwnd()&&!m_pdlgBooklet->IsWindowVisible()){
					m_pdlgBooklet->ShowWindow(SW_SHOW);
				}
			}
			
			if (m_pdlgScale->GetSafeHwnd())
				m_pdlgScale->ShowWindow(SW_HIDE);
			if (m_pdlgMultiple->GetSafeHwnd())
				m_pdlgMultiple->ShowWindow(SW_HIDE);
			if (m_pdlgTileLarge->GetSafeHwnd())
				m_pdlgTileLarge->ShowWindow(SW_HIDE);
		}
		break;
	default:
		break;
	}
}

void CPDE_PrinterDlg::DestroyPrintHandlingSonWnd()
{
	if (m_pdlgScale != NULL) {
		m_pdlgScale->DestroyWindow();
		delete m_pdlgScale;
		m_pdlgScale = NULL;
	}
	if (m_pdlgTileLarge != NULL) {
		m_pdlgTileLarge->DestroyWindow();
		delete m_pdlgTileLarge;
		m_pdlgTileLarge = NULL;
	}
	if (m_pdlgMultiple != NULL) {
		m_pdlgMultiple->DestroyWindow();
		delete m_pdlgMultiple;
		m_pdlgMultiple = NULL;
	}
	if (m_pdlgBooklet != NULL) {
		m_pdlgBooklet->DestroyWindow();
		delete m_pdlgBooklet;
		m_pdlgBooklet = NULL;
	}
}

void CPDE_PrinterDlg::GetPrintHandlingSonWndRect(CRect&moverect)
{
	CRect rect;
	this->GetDlgItem(IDC_PRT_STATIC_HANDLING_WND)->GetWindowRect(&rect);
	moverect = rect;
}

void CPDE_PrinterDlg::DoCancel()
{
	CDialog::OnCancel();
}

BOOL CPDE_PrinterDlg::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;
	
}

void CPDE_PrinterDlg::OnPageChanged()
{
	int iPage = m_pSelPagePane->GetCurPage();
	int nIndex = m_pLyti->GetPageIndex();
	if (iPage == 0) {
		m_pLyti->SetPageIndex(0);
		m_pLyti->SetPaperIndex(0);
	}
	else if (iPage == m_pLyti->GetPageCount()-1) {
		int nPageCount = m_pLyti->m_PageList.GetSize();
		int nPerPages = m_pLyti->CalcPagesPerSheet(PRINT_PAGE_COUNT_ALL);
		
		int paper = nPageCount / nPerPages;
		if (nPageCount%nPerPages != 0)
			paper++;
		int lastIndex = (paper - 1)*nPerPages;
		m_pLyti->SetPageIndex(lastIndex);
	
	}
	else if (nIndex < iPage) {
		int nPageCount = m_pLyti->m_PageList.GetSize();
		int nPerPages = m_pLyti->CalcPagesPerSheet(PRINT_PAGE_COUNT_ALL);
		
		int paper = nPageCount / nPerPages;
		if (nPageCount%nPerPages != 0)
			paper++;
		int lastIndex = (paper - 1)*nPerPages;

		if (nIndex < lastIndex)
			nIndex = nIndex + nPerPages;
		m_pLyti->SetPageIndex(nIndex);
		m_pLyti->SetPaperIndex(m_pLyti->GetPaperIndex() + 1);
		m_pSelPagePane->SetCurPage(nIndex);
	}
	else if (nIndex > iPage) {
		int nPerPages = m_pLyti->CalcPagesPerSheet(PRINT_PAGE_COUNT_ALL);
		int nIndex = m_pLyti->GetPageIndex();
		if (nIndex > 0)
			nIndex = nIndex - nPerPages;
		m_pLyti->SetPageIndex(nIndex);
		m_pLyti->SetPaperIndex(m_pLyti->GetPaperIndex() - 1);
	}
	
	GotoPage();
}


void CPDE_PrinterDlg::OnBnClickedBtnRangeTip()
{
	
	CString csTip = L"e.g. 2,4-8,9-11";
	CString csTitle;
	CAmdEdt_PromptDlg dlg(csTitle, csTip, NULL);
	dlg.DoModal();
}


void CPDE_PrinterDlg::OnBnClickedBtnCopiesUp()
{
	int n = m_pLyti->GetCopy();
	++n;
	if (n > 1000) {
		return;
	}
	
	
	
	m_pLyti->SetCopy(n);
}


void CPDE_PrinterDlg::OnBnClickedBtnCopiesDwon()
{
	int n = m_pLyti->GetCopy();
	--n;
	if (n <= 1) { return; }


	m_pLyti->SetCopy(n);
}

void CPDE_PrinterDlg::InitTitleBar()
{





	m_nTitleHeight = 50;
	m_nFrameWidth = ::GetSystemMetrics(SM_CXFRAME);
	m_bNCHovering = FALSE;
	m_bNCTracking = FALSE;
	m_bNcLBtnDown = FALSE;


	
}
LRESULT CPDE_PrinterDlg::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if (message == 0x125) {
		OnNcPaint();
	}

	if (message == 0x00AE ||
		message == 0x00AF)
	{
		OnNcPaint();
		return 0;
	}

	return CDialogEx::WindowProc(message, wParam, lParam);
}
void CPDE_PrinterDlg::OnNcPaint()
{

	CWindowDC dc(this);

	CDC MemDC;

	
	CRect rcWindow;
	GetWindowRect(&rcWindow);
	rcWindow.OffsetRect(-rcWindow.left, -rcWindow.top);


	CRect rcClient;
	GetClientRect(&rcClient);

	
	rcClient.OffsetRect(m_nFrameWidth, m_nTitleHeight);
	dc.ExcludeClipRect(rcClient.left, rcClient.top,
		rcClient.right, rcClient.bottom);


	MemDC.CreateCompatibleDC(&dc);

	CBitmap bmp;
	bmp.CreateCompatibleBitmap(&dc, rcWindow.Width(), rcWindow.Height());
	CBitmap* pOldBmp = MemDC.SelectObject(&bmp);
	MemDC.SetBkMode(TRANSPARENT);


	Gdiplus::Graphics g(MemDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality); 
	g.SetCompositingQuality(Gdiplus::CompositingQualityHighQuality); 
	g.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHighQuality);
	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	pWinDC->Attach(MemDC.GetSafeHdc());


	RectF destRect;
	SolidBrush br_bg(CSkinMgr::Get()->m_clrDlgTitleBarBg);
	
	destRect.X = 0;
	destRect.Y = 0;
	destRect.Width = rcWindow.Width();
	destRect.Height = rcWindow.Height();
	g.FillRectangle(&br_bg, destRect);
	Region rgn;
	rgn.FromHRGN((HRGN)m_Rgn);
	g.FillRegion(&br_bg, &rgn);
	
	{
		CString csTitle = m_csTitle;
		if (csTitle.IsEmpty()) {
			csTitle = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_MBTN_FILE_PRINT);
		}
		






		CRect rcText(rcWindow.left + 32, rcWindow.top + m_nFrameWidth, rcWindow.right, rcWindow.top + m_nFrameWidth + m_nTitleHeight);
		
		int w, h;
		float font_size = 12.f*0.75f;
		CSkinMgr::MeasureText(g, csTitle, CSkinMgr::Get()->m_csFontMain, font_size, FontStyleBold, w, h);

		CSkinMgr::FilleRect(g, rcText, CSkinMgr::Get()->m_clrDlgBg);
		RectF rf;
		rf.X = rcText.left; rf.Y = rcText.top; rf.Width = rcText.Width(); rf.Height = rcText.Height();
		CSkinMgr::DrawText(g, csTitle, rf, FALSE, TRUE, TRUE,
			CSkinMgr::Get()->m_clrText61, CSkinMgr::Get()->m_csFontMain, font_size, FontStyleBold);

	}
	
	{
		CSkinMgr::DrawRoundRect(g, rcWindow, 6, 1, CSkinMgr::Get()->m_clrDlgEditBorder, FALSE, 0);
		









	}
	
	{
		int nMargin = 20;
		int nBtnSize = 32;
		m_rcCloseBtn = CRect(rcWindow.right - nMargin - nBtnSize, rcWindow.top, rcWindow.right - nMargin, rcWindow.top + nBtnSize);
		int nTitleHeight = m_nFrameWidth * 2 + m_nTitleHeight;
		int dy = (nTitleHeight - m_rcCloseBtn.Height())/2;
		if (dy > 0) {
			m_rcCloseBtn.OffsetRect(0, dy);
		}
		COLORREF clrbg = m_bHoverCloseBtn ? RGB(255, 98, 98) : RGB(240, 240, 240);
		CPen pen;
		pen.CreatePen(PS_SOLID, 1, clrbg);
		CPen* pOldPen = MemDC.SelectObject(&pen);
		CBrush br;
		br.CreateSolidBrush(clrbg);
		CBrush* pOldBr = (CBrush*)MemDC.SelectObject(&br);
		MemDC.RoundRect(&m_rcCloseBtn, CPoint(6, 6));

		
		CRect rcInner = m_rcCloseBtn;
		rcInner.DeflateRect(8, 8);
		Point pt1, pt2, pt3, pt4;
		pt1.X = rcInner.left;pt1.Y = rcInner.top;
		pt2.X = rcInner.right;pt2.Y = rcInner.bottom;
		pt3.X = rcInner.left; pt3.Y = rcInner.bottom;
		pt4.X = rcInner.right; pt4.Y = rcInner.top;

		Pen p2(m_bHoverCloseBtn ? Color(255, 225, 225, 225) : Color(255, 88, 88, 88), 2);
		g.DrawLine(&p2, pt1, pt2);
		g.DrawLine(&p2, pt3, pt4);

		MemDC.SelectObject(pOldPen);
		MemDC.SelectObject(pOldBr);
		pen.DeleteObject();
		br.DeleteObject();
	}
	










	dc.BitBlt(0, 0, rcWindow.Width(), rcWindow.Height(), &MemDC, 0, 0, SRCCOPY);

	pWinDC->Release();
	dc.SelectClipRgn(NULL);
	if (pOldBmp) {
		MemDC.SelectObject(pOldBmp);
	}
	bmp.DeleteObject();
	MemDC.DeleteDC();

}

void CPDE_PrinterDlg::OnNcCalcSize(BOOL bCalcValidRects, NCCALCSIZE_PARAMS* lpncsp)
{
	

	if (bCalcValidRects) {

		CRect& rc = (CRect&)lpncsp->rgrc[0];
		rc.top += m_nTitleHeight;
		
		
		
		rc.left += m_nFrameWidth;
		rc.bottom -= m_nFrameWidth;
		rc.right -= m_nFrameWidth;
	}

}
LRESULT CPDE_PrinterDlg::OnNcHitTest(CPoint point)
{
	CRect rtButton;
	CRect rcWindow;
	GetWindowRect(&rcWindow);
	CPoint pt = point;
	pt.x -= rcWindow.left;
	pt.y -= rcWindow.top;

	if (m_rcCloseBtn.PtInRect(pt)) {
		return HTCLOSE;
	}

	return CDialogEx::OnNcHitTest(point);
}



BOOL CPDE_PrinterDlg::OnNcActivate(BOOL bActive)
{
	OnNcPaint();
	return TRUE;
}

void CPDE_PrinterDlg::OnNcLButtonDblClk(UINT nHitTest, CPoint point)
{
	
}

void CPDE_PrinterDlg::OnNcLButtonDown(UINT nHitTest, CPoint point)
{
	CRect rtButton;
	CRect rcWindow;
	GetWindowRect(&rcWindow);
	CPoint pt = point;
	pt.x -= rcWindow.left;
	pt.y -= rcWindow.top;

	

	if (nHitTest >= HTLEFT && nHitTest <= HTBOTTOMRIGHT || nHitTest == HTCAPTION) {
		m_bNcLBtnDown = TRUE;
		CDialogEx::OnNcLButtonDown(nHitTest, point);
		return;
	}

}

void CPDE_PrinterDlg::OnNcLButtonUp(UINT nHitTest, CPoint point)
{
	CRect rtButton;
	CRect rcWindow;
	GetWindowRect(&rcWindow);
	CPoint pt = point;
	pt.x -= rcWindow.left;
	pt.y -= rcWindow.top;

	if (m_rcCloseBtn.PtInRect(pt)) {
		m_bNcLBtnDown = FALSE;
		SendMessage(WM_SYSCOMMAND, SC_CLOSE, 0);
	}
	m_bNcLBtnDown = FALSE;
	CDialogEx::OnNcLButtonUp(nHitTest, point);
	

}
void CPDE_PrinterDlg::OnNcRButtonDown(UINT nHitTest, CPoint point)
{
	CRect rtButton;
	CRect rcWindow;
	GetWindowRect(&rcWindow);
	CPoint pt = point;
	pt.x -= rcWindow.left;
	pt.y -= rcWindow.top;
	
	CDialogEx::OnNcRButtonDown(nHitTest, point);
}
void CPDE_PrinterDlg::OnNcRButtonUp(UINT nHitTest, CPoint point)
{
	CDialogEx::OnNcRButtonUp(nHitTest, point);
}
void CPDE_PrinterDlg::OnNcMouseMove(UINT nHitTest, CPoint point)
{
	if (!m_bNCTracking) {
		TRACKMOUSEEVENT tme;
		tme.cbSize = sizeof(tme);
		tme.hwndTrack = m_hWnd;
		tme.dwFlags = TME_NONCLIENT | TME_HOVER | TME_LEAVE;
		tme.dwHoverTime = 1;
		m_bNCTracking = _TrackMouseEvent(&tme);
	}

	if (nHitTest >= HTLEFT && nHitTest <= HTBOTTOMRIGHT ||
		nHitTest == HTCAPTION) {
		CDialogEx::OnNcMouseMove(nHitTest, point);

	}

	CRect rtButton;
	CRect rcWindow;
	GetWindowRect(&rcWindow);
	point.x -= rcWindow.left;
	point.y -= rcWindow.top;
	if (!m_bHoverCloseBtn) {
		if (m_rcCloseBtn.PtInRect(point)) {
			m_bHoverCloseBtn = TRUE;
			OnNcPaint();
		}
	}
	else {
		if (!m_rcCloseBtn.PtInRect(point)) {
			m_bHoverCloseBtn = FALSE;
			OnNcPaint();
		}
	}
	
	
	if (m_bNcLBtnDown)
		OnNcPaint();
}

void CPDE_PrinterDlg::OnNcMouseHover(UINT nFlags, CPoint point)
{
	m_bNCHovering = TRUE;
}

void CPDE_PrinterDlg::OnNcMouseLeave()
{
	m_bNCTracking = FALSE;
	m_bNCHovering = FALSE;
	m_bNcLBtnDown = FALSE;

	m_bHoverCloseBtn = FALSE;
	OnNcPaint();
}


BOOL CPDE_PrinterDlg::OnNcCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (!CDialogEx::OnNcCreate(lpCreateStruct))
		return FALSE;
	InitTitleBar();

	return TRUE;
}
void CPDE_PrinterDlg::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);
	if (nType != SIZE_MINIMIZED && nType != SIZE_MAXHIDE) {
		if (m_Rgn.GetSafeHandle()) {
			m_Rgn.DeleteObject();
		}

		CRect rc;
		GetWindowRect(&rc); 
		rc -= rc.TopLeft();
		m_Rgn.CreateRoundRectRgn(rc.left, rc.top, rc.right + 1, rc.bottom + 1, 5, 5); 
		SetWindowRgn(m_Rgn, TRUE); 
	}

	if (nType == SIZE_MAXIMIZED ||
		nType == SIZE_RESTORED) {
		OnNcPaint();
	}
}

void DoQuietPrint(IPDF_Document* pPDDoc, int nSheetPerPage, int nFacing_h, int nFacing_v)
{
	BOOL bQuietMode = TRUE;
	IReader_PrintMgr* pPrintMgr = IReader_PrintMgr::CreatePrintMgr(bQuietMode);
	if (NULL == pPrintMgr) return;
	pPrintMgr->SetPrintFileSource("", pPDDoc, 0);
	




	pPrintMgr->SetPrintAutoCenter(TRUE);
	pPrintMgr->SetPrintAutoRotate(TRUE);
	pPrintMgr->SetPrintGray(TRUE);
	pPrintMgr->SetPrintCollate(1);
	pPrintMgr->SetPrintPageOrder(0);
	pPrintMgr->SetPrintPrintWhat(1);
	float fScale =  800.f;
	int nPagesPerSheetMode = nSheetPerPage;
	int nHorzFacingCount = nFacing_h;
	int nVertFacingCount = nFacing_v;
	pPrintMgr->SetPrintPagesPerSheet(nPagesPerSheetMode, nHorzFacingCount, nVertFacingCount);

	




	pPrintMgr->DoModal();
	pPrintMgr->DestroyPrinMgr();


}
