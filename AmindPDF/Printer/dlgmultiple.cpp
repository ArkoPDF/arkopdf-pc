

#include "pch.h"
#include "pdfprint.h"
#include "dlgmultiple.h"
#include "dlgprinter.h"
#include "../Amd_Language.h"
#include "../SkinMgr/SkinMgr.h"
#include "../ui_style.h"

CPDE_PrinterMultipleDlg::CPDE_PrinterMultipleDlg(CWnd* pParent )
	: CDialogEx(CPDE_PrinterMultipleDlg::IDD, pParent)
{
	
	m_bchkPrintBorder=FALSE;  
	m_dEdtMargins = 0.00;
	m_hBgBrush = NULL;
}

CPDE_PrinterMultipleDlg::~CPDE_PrinterMultipleDlg()
{
	if (m_hBgBrush) {
		::DeleteObject(m_hBgBrush);
	}
}

void CPDE_PrinterMultipleDlg::DoDataExchange(CDataExchange* pDX)
{

	DDX_Control(pDX, IDC_PRT_CHECK_MULTIPLE_PRINTBORDER, m_chkBorder);
	DDX_Control(pDX, IDC_PRT_COMBO_MUTIIPLE_SHEET, m_cobPagesPerSheet);
	DDX_Control(pDX, IDC_PRT_EDIT_MUTIPLE_FROM,   m_edtHorzFacing);
	DDX_Control(pDX, IDC_PRT_EDIT_MUTIPLE_TO,      m_edtVertFacing);
	DDX_Control(pDX, IDC_PRT_COMBO_MULTIPLE_ORDER,      m_cobPageOrder);
	DDX_Check(pDX, IDC_PRT_CHECK_MULTIPLE_PRINTBORDER,     m_bchkPrintBorder);
}


BEGIN_MESSAGE_MAP(CPDE_PrinterMultipleDlg, CDialogEx)
	ON_BN_CLICKED(IDC_PRT_CHECK_MULTIPLE_PRINTBORDER, OnCheckPrintPageBorder)
	ON_CBN_SELCHANGE(IDC_PRT_COMBO_MUTIIPLE_SHEET, OnSelchangeComboPagesPerSheet)
	ON_CBN_SELCHANGE(IDC_PRT_COMBO_MULTIPLE_ORDER, OnSelchangeComboPageOrder)

	ON_EN_CHANGE(IDC_PRT_EDIT_MUTIPLE_FROM, OnEnChangeEditFrom)
	ON_EN_CHANGE(IDC_PRT_EDIT_MUTIPLE_TO, OnEnChangeEditTo)
	ON_WM_CTLCOLOR()
	ON_WM_DESTROY()
	ON_WM_ERASEBKGND()
	ON_WM_PAINT()
END_MESSAGE_MAP()
BOOL CPDE_PrinterMultipleDlg::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;
}
void CPDE_PrinterMultipleDlg::OnDestroy()
{
	CDialogEx::OnDestroy();
	if (m_fontStc.GetSafeHandle()) {
		m_fontStc.DeleteObject();
	}
}
void CPDE_PrinterMultipleDlg::OnPaint()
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
	UINT uStcs[] = { IDC_PRT_STATIC_SHEET,IDC_PRT_STATIC_MULTIPLE_ORDER };
	for (int i = 0; i < sizeof(uStcs) / sizeof(int); i++) {
		CRect rc;
		GetDlgItem(uStcs[i])->GetWindowRect(&rc);
		ScreenToClient(&rc);
		CString cs;
		GetDlgItemText(uStcs[i], cs);
		float font_size = 12 * 0.75f;
		RectF rf; rf.X = rc.left; rf.Width = rc.Width(); rf.Y = rc.top; rf.Height = rc.Height();
		CSkinMgr::DrawText(g, cs, rf, FALSE, TRUE, TRUE,
			pSkinMgr->m_clrText61, pSkinMgr->m_csFontMain, font_size, FontStyleRegular);
	}
	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	memBmp.DeleteObject();
	memDC.DeleteDC();
}
HBRUSH CPDE_PrinterMultipleDlg::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
{
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	UINT uID = pWnd->GetDlgCtrlID();
	CRect rcClient;
	pWnd->GetClientRect(rcClient);
	if (nCtlColor == CTLCOLOR_STATIC) {
	
	
		pDC->FillSolidRect(rcClient, pSkinMgr->m_clrDlgBg.ToCOLORREF());
		pDC->SetTextColor(RGB(89, 89, 89));
		pDC->SelectObject(&m_fontStc);
	}
	else if (nCtlColor == CTLCOLOR_EDIT || nCtlColor == CTLCOLOR_LISTBOX) {
		
		pDC->SetTextColor(pSkinMgr->m_clrDlgEditText.ToCOLORREF());
		pDC->SetBkColor(pSkinMgr->m_clrDlgEditBg.ToCOLORREF());
		pDC->SelectObject(&m_fontStc);
		return pSkinMgr->ApplyDlgField(pDC, pWnd->IsWindowEnabled());
	}
	if (uID == IDC_PRT_COMBO_MUTIIPLE_SHEET) {
		if (nCtlColor == CTLCOLOR_EDIT || nCtlColor == CTLCOLOR_LISTBOX) {
			pDC->SetTextColor(pSkinMgr->m_clrDlgEditText.ToCOLORREF());
			pDC->SetBkColor(pSkinMgr->m_clrDlgEditBg.ToCOLORREF());
			pDC->SelectObject(&m_fontStc);
			return pSkinMgr->ApplyDlgField(pDC, pWnd->IsWindowEnabled());
		}
	}
	if (NULL == m_hBgBrush) {
		m_hBgBrush = ::CreateSolidBrush(pSkinMgr->m_clrDlgBg.ToCOLORREF());
	}
	return m_hBgBrush;
}

BOOL CPDE_PrinterMultipleDlg::OnInitDialog()
{
	CDialog::OnInitDialog();
	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));
	ModifyStyleEx(0, WS_EX_CONTROLPARENT);
	m_fontStc.CreateFont(18, 0, 0, 0, FW_NORMAL, FALSE, FALSE, 0,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, FONT_MAIN_USED);
	
	m_chkBorder.SetBgClr(CSkinMgr::Get()->m_clrDlgBg);
	m_chkBorder.LoadColorsFromSkinMgr();
	
	InitPagesPerSheet();
	
	InitPageOrder();
	
	InitMargins();
	
	CPDE_PrinterDlg*pdlgPrinter = ((CPDE_PrinterDlg*)m_pParent);
	if (pdlgPrinter!=NULL) 
	{
		this->m_bchkPrintBorder= pdlgPrinter->m_pLyti->IsDrawPageBorder();   
	}
	
	CDC * screen_dc=this->GetDC();
	SetPagesPerSheetDroppedWidth(screen_dc);
	SetPageOrderDroppedWidth(screen_dc);
	this->ReleaseDC(screen_dc);	

	UINT uStcs[] = { IDC_PRT_STATIC_SHEET,IDC_PRT_STATIC_MULTIPLE_ORDER };
	for (int i = 0; i < sizeof(uStcs) / sizeof(int); i++) {
		GetDlgItem(uStcs[i])->ShowWindow(SW_HIDE);
	}

	this->UpdateData(FALSE);
	return TRUE;
}

BOOL CPDE_PrinterMultipleDlg::PreTranslateMessage(MSG* pMsg) 
{
	if (WM_SYSKEYDOWN == pMsg->message && pMsg->wParam == VK_MENU) {
		return TRUE;
	}
	if(pMsg->message== WM_KEYDOWN){ 
		if (pMsg->wParam==VK_ESCAPE)
		{
			if (m_pParent)
				((CPDE_PrinterDlg*)m_pParent)->DoCancel();
			return TRUE;
		}
		else if (pMsg->wParam==VK_RETURN)
		{
			return TRUE;
		}
	}
	return CDialogEx::PreTranslateMessage(pMsg);
}

void CPDE_PrinterMultipleDlg::InitMargins()
{
	m_dEdtMargins = 0.2f;
}

void CPDE_PrinterMultipleDlg::InitPagesPerSheet()
{
	
	CPDE_PrinterDlg*pdlgPrinter = ((CPDE_PrinterDlg*)m_pParent);
	if (pdlgPrinter==NULL) return;

	CString str;
	int nPagePerSheetMode=pdlgPrinter->m_pLyti->GetPagesPerSheetMode();
	this->m_cobPagesPerSheet.AddString(L"2");
	this->m_cobPagesPerSheet.AddString(L"4");
	this->m_cobPagesPerSheet.AddString(L"6");	
	this->m_cobPagesPerSheet.AddString(L"9");
	this->m_cobPagesPerSheet.AddString(L"16");
    str=pdlgPrinter->LoadString(IDS_PRT_MUTIPL_CUSTOMSCAL);
	this->m_cobPagesPerSheet.AddString(str);
	this->m_cobPagesPerSheet.SetCurSel(nPagePerSheetMode);

	
	pdlgPrinter->DoChangeOrientation(nPagePerSheetMode);

	this->m_edtVertFacing.RE_Init(MIN_FACING_COUNT,MAX_FACING_COUNT,pdlgPrinter->m_pLyti->GetVertFacingCount());	
	this->m_edtHorzFacing.RE_Init(MIN_FACING_COUNT,MAX_FACING_COUNT,pdlgPrinter->m_pLyti->GetHorzFacingCount());
}

void CPDE_PrinterMultipleDlg::InitPageOrder()
{
	
	CPDE_PrinterDlg*pdlgPrinter = ((CPDE_PrinterDlg*)m_pParent);
	if (pdlgPrinter==NULL) return;
	int nOrderMode=pdlgPrinter->m_pLyti->GetOrderMode();
	this->m_cobPageOrder.AddString(pdlgPrinter->LoadString(IDS_PRT_MUTIPL_HZ));
	this->m_cobPageOrder.AddString(pdlgPrinter->LoadString(IDS_PRT_MUTIPL_HZ_R));
	this->m_cobPageOrder.AddString(pdlgPrinter->LoadString(IDS_PRT_MUTIPL_V));
	this->m_cobPageOrder.AddString(pdlgPrinter->LoadString(IDS_PRT_MUTIPL_VR));
	this->m_cobPageOrder.SetCurSel(nOrderMode);
}

void CPDE_PrinterMultipleDlg::OnEnChangeEditFrom()
{
	CPDE_PrinterDlg*pdlgPrinter = ((CPDE_PrinterDlg*)m_pParent);
	if (pdlgPrinter == NULL) return ;
	int nHorzFacingCount = this->m_edtHorzFacing.RE_GetNum();
	int nVertFacingCount = this->m_edtVertFacing.RE_GetNum();
	if (nHorzFacingCount == 0 || nVertFacingCount == 0) return;

	pdlgPrinter->m_pLyti->SetHorzFacingCount(nHorzFacingCount);
	pdlgPrinter->m_pLyti->SetVertFacingCount(nVertFacingCount);
	pdlgPrinter->m_pLyti->SetPaperIndex(0);
	pdlgPrinter->m_pLyti->SetPageIndex(0); 
	pdlgPrinter->GotoPage();

}
void CPDE_PrinterMultipleDlg::OnEnChangeEditTo()
{
	CPDE_PrinterDlg*pdlgPrinter = ((CPDE_PrinterDlg*)m_pParent);
	if (pdlgPrinter == NULL) return ;
	int nHorzFacingCount = this->m_edtHorzFacing.RE_GetNum();
	int nVertFacingCount = this->m_edtVertFacing.RE_GetNum();	
	if (nHorzFacingCount == 0 || nVertFacingCount == 0) return;

	pdlgPrinter->m_pLyti->SetHorzFacingCount(nHorzFacingCount);
	pdlgPrinter->m_pLyti->SetVertFacingCount(nVertFacingCount);
	pdlgPrinter->m_pLyti->SetPaperIndex(0);
	pdlgPrinter->m_pLyti->SetPageIndex(0); 
	pdlgPrinter->GotoPage();

}
void CPDE_PrinterMultipleDlg::OnChangeEditMargins() 
{
	
	
	
	

	
	CPDE_PrinterDlg*pdlgPrinter = ((CPDE_PrinterDlg*)m_pParent);
	if (pdlgPrinter==NULL) return;

	
	float fMargins=0.2f;
	
	fMargins=(float)_ttof(pdlgPrinter->FormatMarginsSize(fMargins,TRUE));
	if(fMargins<=-0.00001) 
	{
		pdlgPrinter->m_pLyti->SetMargin((float)0);
	}
	else if (fMargins-PRINT_PAGE_MARGIN_MAX>=-0.00001 )
	{
		pdlgPrinter->m_pLyti->SetMargin((float)PRINT_PAGE_MARGIN_MAX);
	}
	else
		pdlgPrinter->m_pLyti->SetMargin(fMargins);
	m_dEdtMargins = pdlgPrinter->m_pLyti->GetMargin();
	pdlgPrinter->GotoPage();			

}

void CPDE_PrinterMultipleDlg::OnSelchangeComboPageOrder() 
{
	CPDE_PrinterDlg*pdlgPrinter = ((CPDE_PrinterDlg*)m_pParent);
	if (pdlgPrinter==NULL) return;

	int nSel=this->m_cobPageOrder.GetCurSel();	
	int nOrderMode=PRINT_ORDER_HORZ;
	if(nSel==1) {		
		nOrderMode=PRINT_ORDER_HORZ_REVERSED;	
	}	
	else if(nSel==2){
		nOrderMode=PRINT_ORDER_VERT;	
	}
	else if(nSel==3){
		nOrderMode=PRINT_ORDER_VERT_REVERSED;	
	}	
	pdlgPrinter->m_nPageOrderMode = nOrderMode;
	pdlgPrinter->m_pLyti->SetOrderMode(nOrderMode);
	pdlgPrinter->GotoPage();	
}


void CPDE_PrinterMultipleDlg::OnSelchangeComboPagesPerSheet() 
{
	CPDE_PrinterDlg*pdlgPrinter = ((CPDE_PrinterDlg*)m_pParent);
	if (pdlgPrinter==NULL) return;

	pdlgPrinter->m_bHorzFacingEvent=FALSE;
	pdlgPrinter->m_bVertFacingEvent=FALSE;

	int nSel=this->m_cobPagesPerSheet.GetCurSel();
	int nPagePersheet=PRINT_FACING_2;
	if(nSel==1) {		
		nPagePersheet=PRINT_FACING_4;	
	}	
	else if(nSel==2){
		nPagePersheet=PRINT_FACING_6;	
	}
	else if(nSel==3){
		nPagePersheet=PRINT_FACING_9;	
	}
	else if(nSel==4){
		nPagePersheet=PRINT_FACING_16;		
	}
	else if(nSel==5){
		nPagePersheet=PRINT_FACING_CUSTOM;
	}
	pdlgPrinter->m_pLyti->SetPagesPerSheetMode(nPagePersheet);
	


	int nHorzFacingCount=0;
	int nVertFacingCount=0;
	pdlgPrinter->m_pLyti->CalcFacingCount(pdlgPrinter->m_pLyti->GetDispMode(),nPagePersheet,nHorzFacingCount,nVertFacingCount);
	this->m_edtHorzFacing.RE_SetNum(nHorzFacingCount);
	this->m_edtVertFacing.RE_SetNum(nVertFacingCount);
	pdlgPrinter->m_pLyti->SetHorzFacingCount(nHorzFacingCount);
	pdlgPrinter->m_pLyti->SetVertFacingCount(nVertFacingCount);
	pdlgPrinter->m_pLyti->SetPaperIndex(0);
	pdlgPrinter->m_pLyti->SetPageIndex(0); 
	pdlgPrinter->DispModeEnableWindow();	
	pdlgPrinter->GotoPage();	
}

void CPDE_PrinterMultipleDlg::OnCheckPrintPageBorder() 
{
	CPDE_PrinterDlg*pdlgPrinter = ((CPDE_PrinterDlg*)m_pParent);
	if (pdlgPrinter==NULL) return;

	this->UpdateData(TRUE);
	pdlgPrinter->m_pLyti->SetDrawPageBorder(this->m_bchkPrintBorder);
	pdlgPrinter->GotoPage();	
}

void CPDE_PrinterMultipleDlg::DoSelchangeComboPagesPerSheet()
{
	OnSelchangeComboPagesPerSheet();
}

void CPDE_PrinterMultipleDlg::SetCobPageOrderCurSel(int nPageOrderMode)
{
	m_cobPageOrder.SetCurSel(nPageOrderMode);
}

BOOL CPDE_PrinterMultipleDlg::GetBePrintPageBorder()
{
	return m_bchkPrintBorder;
}

double CPDE_PrinterMultipleDlg::GetMargin()
{
	return m_dEdtMargins;
}

void CPDE_PrinterMultipleDlg::SetHorzVertFacing(int nHorzFacingCount,int nVertFacingCount)
{
	this->m_edtHorzFacing.RE_SetNum(nHorzFacingCount);
	this->m_edtVertFacing.RE_SetNum(nVertFacingCount);
}

void CPDE_PrinterMultipleDlg::SetEnableHorzVertFacing(BOOL beEnable)
{
	this->m_edtHorzFacing.EnableWindow(beEnable);
	this->m_edtVertFacing.EnableWindow(beEnable);
	
}

void CPDE_PrinterMultipleDlg::SetEnableAllWindows(BOOL beEnable)
{
	this->GetDlgItem(IDC_PRT_CHECK_MULTIPLE_PRINTBORDER)->EnableWindow(beEnable);
	
	m_edtMargins.EnableWindow(beEnable);
	m_cobPagesPerSheet.EnableWindow(beEnable);
	m_cobPageOrder.EnableWindow(beEnable);
	m_edtVertFacing.EnableWindow(beEnable);
	m_edtHorzFacing.EnableWindow(beEnable);
}

void CPDE_PrinterMultipleDlg::SetCheckPageBorder(BOOL beCheck)
{
	if (beCheck)
		this->CheckDlgButton(IDC_PRT_CHECK_MULTIPLE_PRINTBORDER,BST_CHECKED);
	else
		this->CheckDlgButton(IDC_PRT_CHECK_MULTIPLE_PRINTBORDER,BST_UNCHECKED);
}

void CPDE_PrinterMultipleDlg::SetMarginsFocus()
{
	m_edtMargins.SetFocus();
}

void CPDE_PrinterMultipleDlg::SetHorzFacingFocus()
{
	m_edtHorzFacing.SetFocus();
}

void CPDE_PrinterMultipleDlg::SetVertFacingFocus()
{
	m_edtVertFacing.SetFocus();
}


void	CPDE_PrinterMultipleDlg::SetPagesPerSheetDroppedWidth(CDC * screen_dc)
{
	CPDE_PrinterDlg*pdlgPrinter = ((CPDE_PrinterDlg*)m_pParent);
	if (pdlgPrinter==NULL) return;

	if (screen_dc){
		double dev_dpi_rate_cx = GetDeviceCaps(screen_dc->m_hDC, LOGPIXELSX)/96.0f;
		double dScroolWidth = 20*dev_dpi_rate_cx;
		CRect clientRect,cobPrinterRect;
		pdlgPrinter->GetClientRect(clientRect);
		m_cobPagesPerSheet.GetWindowRect(cobPrinterRect);
		ScreenToClient(cobPrinterRect);
		int screen_width = clientRect.Width()-cobPrinterRect.left-dScroolWidth;

		CFont *pOldFont = screen_dc->SelectObject(this->m_cobPagesPerSheet.GetFont());  
		int dx = 0;  
		CSize sz;  
		CString strPrinterName;
		for (int i=m_cobPagesPerSheet.GetCount()-1;i>=0;i--)  {  
			this->m_cobPagesPerSheet.GetLBText(i,strPrinterName);
			sz = screen_dc->GetTextExtent(strPrinterName);  
			if (sz.cx > dx)
				dx = sz.cx;  
		}  
		screen_dc->SelectObject(pOldFont);  
		if (this->m_cobPagesPerSheet.GetDroppedWidth()<dx+dScroolWidth)
		{
			if ( (dx+dScroolWidth)>screen_width)
				this->m_cobPagesPerSheet.SetDroppedWidth(screen_width); 
			else
				this->m_cobPagesPerSheet.SetDroppedWidth(dx+dScroolWidth); 
		}
	}
}

void	CPDE_PrinterMultipleDlg::SetPageOrderDroppedWidth(CDC * screen_dc)
{
	CPDE_PrinterDlg*pdlgPrinter = ((CPDE_PrinterDlg*)m_pParent);
	if (pdlgPrinter==NULL) return;

	if (screen_dc){
		double dev_dpi_rate_cx = GetDeviceCaps(screen_dc->m_hDC, LOGPIXELSX)/96.0f;
		double dScroolWidth = 20*dev_dpi_rate_cx;
		CRect clientRect,cobPrinterRect;
		pdlgPrinter->GetClientRect(clientRect);
		m_cobPageOrder.GetWindowRect(cobPrinterRect);
		ScreenToClient(cobPrinterRect);
		int screen_width = clientRect.Width()-cobPrinterRect.left-dScroolWidth;

		CFont *pOldFont = screen_dc->SelectObject(this->m_cobPageOrder.GetFont());  
		int dx = 0;  
		CSize sz;  
		CString strPrinterName;
		for (int i=m_cobPageOrder.GetCount()-1;i>=0;i--)  {  
			this->m_cobPageOrder.GetLBText(i,strPrinterName);
			sz = screen_dc->GetTextExtent(strPrinterName);  
			if (sz.cx > dx)
				dx = sz.cx;  
		}  
		screen_dc->SelectObject(pOldFont);  
		if (this->m_cobPageOrder.GetDroppedWidth()<dx+dScroolWidth)
		{
			if ( (dx+dScroolWidth)>screen_width)
				this->m_cobPageOrder.SetDroppedWidth(screen_width); 
			else
				this->m_cobPageOrder.SetDroppedWidth(dx+dScroolWidth); 
		}
	}
}

CString CPDE_PrinterMultipleDlg::GetMarginText()
{



	return L"0.2";
}

int CPDE_PrinterMultipleDlg::GetHorzFacingNum()
{
	return this->m_edtHorzFacing.RE_GetNum();
}

int CPDE_PrinterMultipleDlg::GetVertFacingNum()
{
	return this->m_edtVertFacing.RE_GetNum();	
}