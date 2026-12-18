

#include "pch.h"
#include "pdfprint.h"
#include "dlgbooklet.h"
#include "dlgprinter.h"
#include "../Amd_Language.h"
#include "../SkinMgr/SkinMgr.h"
#include "../ui_style.h"
CPDE_PrinterBookletDlg::CPDE_PrinterBookletDlg(CWnd* pParent )
	: CDialogEx(CPDE_PrinterBookletDlg::IDD, pParent)
{
	
	m_dEdtMargins = 0.00;
	m_hBgBrush = NULL;

}

CPDE_PrinterBookletDlg::~CPDE_PrinterBookletDlg()
{
	if (m_hBgBrush) {
		::DeleteObject(m_hBgBrush);
	}
}

void CPDE_PrinterBookletDlg::DoDataExchange(CDataExchange* pDX)
{
	
	DDX_Control(pDX, IDC_PRT_COMBO_BKLETSUBSET, m_cobBookletSubset);
	DDX_Control(pDX, IDC_PRT_COMBO_BKLETBINDING,		m_cobBookletBlinding);

}


BEGIN_MESSAGE_MAP(CPDE_PrinterBookletDlg, CDialogEx)

	ON_CBN_SELCHANGE(IDC_PRT_COMBO_BKLETBINDING, OnSelchangeComboBinding)
	ON_CBN_SELCHANGE(IDC_PRT_COMBO_BKLETSUBSET,OnSelchangeComboBookletSubset)
	ON_WM_CTLCOLOR()
	ON_WM_DESTROY()
	ON_WM_ERASEBKGND()
	ON_WM_PAINT()
END_MESSAGE_MAP()
void CPDE_PrinterBookletDlg::OnDestroy()
{
	CDialogEx::OnDestroy();
	if (m_fontStc.GetSafeHandle()) {
		m_fontStc.DeleteObject();
	}
}
BOOL CPDE_PrinterBookletDlg::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;
}
HBRUSH CPDE_PrinterBookletDlg::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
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
	if (NULL == m_hBgBrush) {
		m_hBgBrush = ::CreateSolidBrush(pSkinMgr->m_clrDlgBg.ToCOLORREF());
	}
	return m_hBgBrush;
}




BOOL CPDE_PrinterBookletDlg::OnInitDialog()
{
	CDialog::OnInitDialog();
	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));
	ModifyStyleEx(0, WS_EX_CONTROLPARENT);
	m_fontStc.CreateFont(16, 0, 0, 0, FW_NORMAL, FALSE, FALSE, 0,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, FONT_MAIN_USED);

	InitBindling();
	InitBookletSubset();
	InitMargins();

	
	CDC * screen_dc=this->GetDC();
	SetBindlingDroppedWidth(screen_dc);
	SetBookletSubsetDroppedWidth(screen_dc);
	this->ReleaseDC(screen_dc);		

	UINT uStcs[] = { IDC_PRT_STATIC_BKLET_SUBSET,IDC_STATIC_BIND };
	for (int i = 0; i < sizeof(uStcs) / sizeof(int); i++) {
		GetDlgItem(uStcs[i])->ShowWindow(SW_HIDE);
	}
	return TRUE;
}

BOOL CPDE_PrinterBookletDlg::PreTranslateMessage(MSG* pMsg) 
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
	return CDialog::PreTranslateMessage(pMsg);
}

void CPDE_PrinterBookletDlg::InitBindling()
{
	
	CPDE_PrinterDlg*pdlgPrinter = ((CPDE_PrinterDlg*)m_pParent);
	if (pdlgPrinter==NULL) return;

	CString str;
	str= pdlgPrinter->LoadString(IDS_PRT_BKLET_LEFT);
	this->m_cobBookletBlinding.AddString(str);
	str=pdlgPrinter->LoadString(IDS_PRT_BKLET_RIGHT);
	this->m_cobBookletBlinding.AddString(str);
	this->m_cobBookletBlinding.SetCurSel(0);
}
void CPDE_PrinterBookletDlg::InitBookletSubset()
{
	
	CPDE_PrinterDlg*pdlgPrinter = ((CPDE_PrinterDlg*)m_pParent);
	if (pdlgPrinter==NULL) return;

	CString str;
	str=pdlgPrinter->LoadString(IDS_PRT_BKLET_BOTHSIDE);
	this->m_cobBookletSubset.AddString(str);
	str=pdlgPrinter->LoadString(IDS_PRT_BKLET_FRONT);
	this->m_cobBookletSubset.AddString(str);
	str=pdlgPrinter->LoadString(IDS_PRT_BKLET_BACK);
	this->m_cobBookletSubset.AddString(str);
	this->m_cobBookletSubset.SetCurSel(0);
}
void CPDE_PrinterBookletDlg::InitMargins()
{
	
	m_dEdtMargins = PRINT_PAGE_MARGIN;
	
}
void CPDE_PrinterBookletDlg::OnPaint()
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
	UINT uStcs[] = { IDC_PRT_STATIC_BKLET_SUBSET,IDC_STATIC_BIND };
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
void CPDE_PrinterBookletDlg::OnChangeBookletEditMargins()
{
	
	
	
	

	
	

}

void CPDE_PrinterBookletDlg::OnSelchangeComboBinding()
{
	CPDE_PrinterDlg*pdlgPrinter = ((CPDE_PrinterDlg*)m_pParent);
	if (pdlgPrinter==NULL) return;

	int nSel = m_cobBookletBlinding.GetCurSel();	
	if(nSel == 0)
	{
		pdlgPrinter->m_pLyti->SetBookletBinding(PRINT_BOOKLET_BINDING_LEFT);
	}
	else if(nSel == 1)
	{
		pdlgPrinter->m_pLyti->SetBookletBinding(PRINT_BOOKLET_BINDING_RIGHT);
	}
	pdlgPrinter->m_pLyti->SetPaperIndex(0);
	pdlgPrinter->m_pLyti->SetPageIndex(0);

	pdlgPrinter->DoChangeComboPageScaling();
}

void CPDE_PrinterBookletDlg::OnSelchangeComboBookletSubset()
{
	CPDE_PrinterDlg*pdlgPrinter = ((CPDE_PrinterDlg*)m_pParent);
	if (pdlgPrinter==NULL) return;

	int nSel = m_cobBookletSubset.GetCurSel();	
	if(nSel == 0)
	{
		pdlgPrinter->m_pLyti->SetBookletSubSet(PRINT_BOOKLET_SUBSET_BOTH);
	}
	else if(nSel == 1)
	{
		pdlgPrinter->m_pLyti->SetBookletSubSet(PRINT_BOOKLET_SUBSET_FRONT);
	}
	else if(nSel == 2)
	{
		pdlgPrinter->m_pLyti->SetBookletSubSet(PRINT_BOOKLET_SUBSET_BACK);
	}
	pdlgPrinter->DoChangeComboPageScaling();
}

void CPDE_PrinterBookletDlg::SetEnableAllWindows(BOOL beEnable)
{
	m_cobBookletBlinding.EnableWindow(beEnable);
	m_cobBookletSubset.EnableWindow(beEnable);
	m_edtBookletMargins.EnableWindow(beEnable);
	
}

void CPDE_PrinterBookletDlg::SetMarginsFocus()
{
	m_edtBookletMargins.SetFocus();
}


void CPDE_PrinterBookletDlg::SetBindlingDroppedWidth(CDC * screen_dc)
{
	CPDE_PrinterDlg*pdlgPrinter = ((CPDE_PrinterDlg*)m_pParent);
	if (pdlgPrinter==NULL) return;

	if (screen_dc){
		double dev_dpi_rate_cx = GetDeviceCaps(screen_dc->m_hDC, LOGPIXELSX)/96.0f;
		double dScroolWidth = 20*dev_dpi_rate_cx;
		CRect clientRect,cobPrinterRect;
		pdlgPrinter->GetClientRect(clientRect);
		m_cobBookletBlinding.GetWindowRect(cobPrinterRect);
		ScreenToClient(cobPrinterRect);
		int screen_width = clientRect.Width()-cobPrinterRect.left-dScroolWidth;

		CFont *pOldFont = screen_dc->SelectObject(this->m_cobBookletBlinding.GetFont());  
		int dx = 0;  
		CSize sz;  
		CString strPrinterName;
		for (int i=m_cobBookletBlinding.GetCount()-1;i>=0;i--)  {  
			this->m_cobBookletBlinding.GetLBText(i,strPrinterName);
			sz = screen_dc->GetTextExtent(strPrinterName);  
			if (sz.cx > dx)
				dx = sz.cx;  
		}  
		screen_dc->SelectObject(pOldFont);  
		if (this->m_cobBookletBlinding.GetDroppedWidth()<dx+dScroolWidth)
		{
			if ( (dx+dScroolWidth)>screen_width)
				this->m_cobBookletBlinding.SetDroppedWidth(screen_width); 
			else
				this->m_cobBookletBlinding.SetDroppedWidth(dx+dScroolWidth); 
		}
	}
}
void CPDE_PrinterBookletDlg::SetBookletSubsetDroppedWidth(CDC * screen_dc)
{
	CPDE_PrinterDlg*pdlgPrinter = ((CPDE_PrinterDlg*)m_pParent);
	if (pdlgPrinter==NULL) return;

	if (screen_dc){
		double dev_dpi_rate_cx = GetDeviceCaps(screen_dc->m_hDC, LOGPIXELSX)/96.0f;
		double dScroolWidth = 20*dev_dpi_rate_cx;
		CRect clientRect,cobPrinterRect;
		pdlgPrinter->GetClientRect(clientRect);
		m_cobBookletSubset.GetWindowRect(cobPrinterRect);
		ScreenToClient(cobPrinterRect);
		int screen_width = clientRect.Width()-cobPrinterRect.left-dScroolWidth;

		CFont *pOldFont = screen_dc->SelectObject(this->m_cobBookletSubset.GetFont());  
		int dx = 0;  
		CSize sz;  
		CString strPrinterName;
		for (int i=m_cobBookletSubset.GetCount()-1;i>=0;i--)  {  
			this->m_cobBookletSubset.GetLBText(i,strPrinterName);
			sz = screen_dc->GetTextExtent(strPrinterName);  
			if (sz.cx > dx)
				dx = sz.cx;  
		}  
		screen_dc->SelectObject(pOldFont);  
		if (this->m_cobBookletSubset.GetDroppedWidth()<dx+dScroolWidth)
		{
			if ( (dx+dScroolWidth)>screen_width)
				this->m_cobBookletSubset.SetDroppedWidth(screen_width); 
			else
				this->m_cobBookletSubset.SetDroppedWidth(dx+dScroolWidth); 
		}
	}
}

double CPDE_PrinterBookletDlg::GetMargin()
{
	return m_dEdtMargins;
}

CString CPDE_PrinterBookletDlg::GetMarginText()
{
	CString szNum;

	return szNum;
}