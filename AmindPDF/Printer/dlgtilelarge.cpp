

#include "pch.h"
#include "pdfprint.h"
#include "dlgtilelarge.h"
#include "dlgprinter.h"
#include "prt_define.h"
#include "../Amd_Define.h"
#include "../Amd_Language.h"
#include "../SkinMgr/SkinMgr.h"
#include "../ui_style.h"


CPDE_PrinterTileLargeDlg::CPDE_PrinterTileLargeDlg(CWnd* pParent )
	: CDialogEx(CPDE_PrinterTileLargeDlg::IDD, pParent)
{
	m_bchkCutMarks = FALSE;
	m_bchkLabels = FALSE;
	m_hBgBrush = NULL;
	m_dbTitlePercent = 0;
	m_dbOverlap = 0;
}

CPDE_PrinterTileLargeDlg::~CPDE_PrinterTileLargeDlg()
{
	if (m_hBgBrush) {
		::DeleteObject(m_hBgBrush);
	}
}

void CPDE_PrinterTileLargeDlg::DoDataExchange(CDataExchange* pDX)
{
	
	DDX_Control(pDX,IDC_PRT_EDIT_POSTER_OVERLAP, m_edtOverlap);
	DDX_Control(pDX, IDC_PRT_EDIT_TILESCALE, m_edtPageZoom);
	DDX_Check(pDX, IDC_PRT_CHECK_POSTER_CUTMARKS, m_bchkCutMarks);
	DDX_Check(pDX, IDC_PRT_CHECK_POSTER_LABELS,	m_bchkLabels);

	DDX_Control(pDX, IDC_PRT_CHECK_POSTER_CUTMARKS, m_chkMark);
	DDX_Control(pDX, IDC_PRT_CHECK_POSTER_LABELS, m_chkLabel);
	DDX_Control(pDX, IDC_PRT_CHECK_POSTER_TILELARGEPAGE, m_chkLarge);
}


BEGIN_MESSAGE_MAP(CPDE_PrinterTileLargeDlg, CDialogEx)
	ON_EN_UPDATE(IDC_PRT_EDIT_TILESCALE, OnUpdateEditScaleCustom)
	ON_EN_UPDATE(IDC_PRT_EDIT_POSTER_OVERLAP, OnUpdateEditOverlaps)
	ON_BN_CLICKED(IDC_PRT_CHECK_POSTER_CUTMARKS,OnCheckCutMarks)
	ON_BN_CLICKED(IDC_PRT_CHECK_POSTER_LABELS,OnCheckLabels)
	ON_WM_CTLCOLOR()
	ON_EN_CHANGE(IDC_PRT_EDIT_TILESCALE, &CPDE_PrinterTileLargeDlg::OnEnChangePrtEditTilescale)
	ON_EN_CHANGE(IDC_PRT_EDIT_POSTER_OVERLAP, &CPDE_PrinterTileLargeDlg::OnEnChangePrtEditPosterOverlap)
	ON_WM_TIMER()
	ON_WM_DESTROY()
	ON_WM_PAINT()
	ON_WM_ERASEBKGND()
END_MESSAGE_MAP()
BOOL CPDE_PrinterTileLargeDlg::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;
}
void CPDE_PrinterTileLargeDlg::OnDestroy()
{
	CDialogEx::OnDestroy();
	if (m_fontStc.GetSafeHandle()) {
		m_fontStc.DeleteObject();
	}
}
void CPDE_PrinterTileLargeDlg::OnPaint()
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

	UINT uStcs[] = { IDC_PRT_STATIC_TILESCALE,IDC_PRT_STATIC_OVERLAP,IDC_STATIC,IDC_STATIC_INCH };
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

	CRect rc1;
	GetDlgItem(IDC_PRT_EDIT_TILESCALE)->GetWindowRect(&rc1);
	ScreenToClient(&rc1);
	CRect rc2;
	GetDlgItem(IDC_PRT_EDIT_POSTER_OVERLAP)->GetWindowRect(&rc2);
	ScreenToClient(&rc2);
	rc1.top -= 4;
	rc1.InflateRect(2, 2);
	CSkinMgr::DrawRoundRect(g, rc1, 6, 1, pSkinMgr->m_clrDlgEditBorder, TRUE, pSkinMgr->m_clrDlgBg);
	rc2.top -= 4;
	rc2.InflateRect(2, 2);
	CSkinMgr::DrawRoundRect(g, rc2, 6, 1, pSkinMgr->m_clrDlgEditBorder, TRUE, pSkinMgr->m_clrDlgBg);

	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	memBmp.DeleteObject();
	memDC.DeleteDC();
}
HBRUSH CPDE_PrinterTileLargeDlg::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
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
	else if (nCtlColor == CTLCOLOR_EDIT) {
		
		pDC->SetTextColor(RGB(89, 89, 89));
		pDC->SelectObject(&m_fontStc);
		return CSkinMgr::Get()->ApplyDlgField(pDC, pWnd->IsWindowEnabled());
	}
	if (NULL == m_hBgBrush) {
		m_hBgBrush = ::CreateSolidBrush(pSkinMgr->m_clrDlgBg.ToCOLORREF());
	}
	return m_hBgBrush;
}




BOOL CPDE_PrinterTileLargeDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	ModifyStyleEx(0, WS_EX_CONTROLPARENT);

	m_fontStc.CreateFont(18, 0, 0, 0, FW_NORMAL, FALSE, FALSE, 0,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, FONT_MAIN_USED);

	
	InitCFXRangeEdit_Overlap();
	
	if (m_pParent)
		this->m_edtPageZoom.InitProvider(((CPDE_PrinterDlg*)m_pParent)->m_pReader_PrintProvider);
	this->m_edtPageZoom.RE_InitDB(0.1,800,100);
	this->m_edtPageZoom.RE_SetStepNumDB(0.1);

	CAmdEdt_CheckBtn* btns[3] = { &m_chkMark,&m_chkLabel, &m_chkLarge };
	for (int i = 0; i < sizeof(btns) / sizeof(CAmdEdt_CheckBtn*); i++) {
		
		btns[i]->SetBgClr(pSkinMgr->m_clrDlgBg);
		btns[i]->LoadColorsFromSkinMgr();
	}

	UINT uStcs[] = { IDC_PRT_STATIC_TILESCALE,IDC_PRT_STATIC_OVERLAP,IDC_STATIC,IDC_STATIC_INCH };
	for (int i = 0; i < sizeof(uStcs) / sizeof(int); i++) {
		GetDlgItem(uStcs[i])->ShowWindow(SW_HIDE);
	}
	return TRUE;
}

BOOL CPDE_PrinterTileLargeDlg::PreTranslateMessage(MSG* pMsg) 
{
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
void CPDE_PrinterTileLargeDlg::SetNumDB(double dbPageZoom)
{
	m_edtPageZoom.RE_SetNumDB(dbPageZoom);
}

void CPDE_PrinterTileLargeDlg::InitCFXRangeEdit_Overlap()
{
	CPDE_PrinterDlg*pdlgPrinter = ((CPDE_PrinterDlg*)m_pParent);
	if (pdlgPrinter==NULL) return;

	this->m_edtOverlap.InitProvider(pdlgPrinter->m_pReader_PrintProvider);
	float fOverlap = pdlgPrinter->ChangeUnit((float)PRINT_POSTER_OVERLAP,UNIT_INCH,iAmdEdt_PrintProvider::GetDocUnit(),0);
	float fOverlapsMax = pdlgPrinter->ChangeUnit(PRINT_POSTER_OVERLAP_MAX,UNIT_INCH,iAmdEdt_PrintProvider::GetDocUnit(),0);
	CString csDefOverlap;
	CString csDefOverlapMax;
	csDefOverlap.Format(L"%.3f",fOverlap);
	csDefOverlapMax.Format(L"%.3f",fOverlapsMax);
	if(pdlgPrinter->m_pReader_PrintProvider)
	{
		iAmdEdt_PrintProvider::GetFormatSymbolString((LPWSTR)(LPCWSTR)csDefOverlap,FALSE);
		iAmdEdt_PrintProvider::GetFormatSymbolString((LPWSTR)(LPCWSTR)csDefOverlapMax,FALSE);
	}
	double dbOverlap = wcstod(csDefOverlap.GetBuffer(csDefOverlap.GetLength()),NULL);
	double dbOverlapMax = wcstod(csDefOverlapMax.GetBuffer(csDefOverlapMax.GetLength()),NULL);
	this->m_edtOverlap.RE_InitDB_Units(0.0,dbOverlapMax,dbOverlap,iAmdEdt_PrintProvider::GetDocUnit());
	this->m_edtOverlap.RE_SetStepNumDB_Units();

	
}

void CPDE_PrinterTileLargeDlg::OnUpdateEditScaleCustom()
{
	CPDE_PrinterDlg*pdlgPrinter = ((CPDE_PrinterDlg*)m_pParent);
	if (pdlgPrinter==NULL) return;

	double dbZoomPercent = this->m_edtPageZoom.RE_GetDBNum();
	double dbZoom = dbZoomPercent/100.0;
	if(dbZoom!=0)
	{
		if (dbZoom==pdlgPrinter->m_pLyti->GetLayoutScale()) return;

		pdlgPrinter->m_pLyti->SetLayoutScale (dbZoom) ;
		pdlgPrinter->m_dbPageZoom = dbZoomPercent;
		pdlgPrinter->GotoPage();
	}
}

void CPDE_PrinterTileLargeDlg::OnUpdateEditOverlaps() 
{
	CPDE_PrinterDlg*pdlgPrinter = ((CPDE_PrinterDlg*)m_pParent);
	if (pdlgPrinter==NULL) return;

	double dbOverlap  = m_edtOverlap.RE_GetDBNum_Units();
	if(dbOverlap>=0)
	{
		if (dbOverlap == pdlgPrinter->m_pLyti->GetOverlaps()) return;

		pdlgPrinter->m_pLyti->SetOverlaps(dbOverlap);
		pdlgPrinter->GotoPage();
	}
}

void CPDE_PrinterTileLargeDlg::OnCheckCutMarks()
{
	CPDE_PrinterDlg*pdlgPrinter = ((CPDE_PrinterDlg*)m_pParent);
	if (pdlgPrinter==NULL) return;

	this->UpdateData(TRUE);
	m_bchkCutMarks = m_chkMark.GetCheck() == BST_CHECKED;
	pdlgPrinter->m_pLyti->SetCutMarks(m_bchkCutMarks);
	pdlgPrinter->GotoPage();
}

void CPDE_PrinterTileLargeDlg::OnCheckLabels()
{
	CPDE_PrinterDlg*pdlgPrinter = ((CPDE_PrinterDlg*)m_pParent);
	if (pdlgPrinter==NULL) return;

	this->UpdateData(TRUE);
	m_bchkLabels = m_chkLabel.GetCheck() == BST_CHECKED;
	pdlgPrinter->m_pLyti->SetLabels(m_bchkLabels);
	pdlgPrinter->GotoPage();
}

void CPDE_PrinterTileLargeDlg::SetEnableAllWindows(BOOL beEnable)
{
	
	m_edtOverlap.EnableWindow(beEnable);
	m_edtPageZoom.EnableWindow(beEnable);
	this->GetDlgItem(IDC_PRT_CHECK_POSTER_LABELS)->EnableWindow(beEnable);
	this->GetDlgItem(IDC_PRT_CHECK_POSTER_CUTMARKS)->EnableWindow(beEnable);
}

CString CPDE_PrinterTileLargeDlg::GetOverlapText()
{
	CString szNum;
	m_edtOverlap.GetWindowText(szNum);
	return szNum;
}

CString CPDE_PrinterTileLargeDlg::GetPageZoomScaleText()
{
	CString szNum;
	m_edtPageZoom.GetWindowText(szNum);
	return szNum;
}

void CPDE_PrinterTileLargeDlg::SetOverlapFocus()
{
	m_edtOverlap.SetFocus();
}

void CPDE_PrinterTileLargeDlg::SetPageZoomScaleFocus()
{
	m_edtPageZoom.SetFocus();
}

void CPDE_PrinterTileLargeDlg::OnEnChangePrtEditTilescale()
{
	
	
	
	

	m_dbTitlePercent = m_edtPageZoom.RE_GetDBNum();

	SetTimer(1, 500, NULL);
}


void CPDE_PrinterTileLargeDlg::OnEnChangePrtEditPosterOverlap()
{
	
	
	
	

	m_dbOverlap = m_edtOverlap.RE_GetDBNum();

	SetTimer(2, 500, NULL);
}


void CPDE_PrinterTileLargeDlg::OnTimer(UINT_PTR nIDEvent)
{
	if (nIDEvent == 1) {
		double dbZoomPercent = m_edtPageZoom.RE_GetDBNum();
		CString cs;
		m_edtPageZoom.GetWindowText(cs);
		dbZoomPercent = _wtof(cs);
		if (dbZoomPercent != 0 && dbZoomPercent != m_dbTitlePercent) {

			m_edtPageZoom.RE_SetNumDB(dbZoomPercent);
			CPDE_PrinterDlg*pdlgPrinter = ((CPDE_PrinterDlg*)m_pParent);
			if (pdlgPrinter) {
				if (dbZoomPercent != 0)
				{
					if (dbZoomPercent == pdlgPrinter->m_pLyti->GetLayoutScale()) return;

					pdlgPrinter->m_pLyti->SetLayoutScale(dbZoomPercent);
					pdlgPrinter->m_dbPageZoom = dbZoomPercent;
					pdlgPrinter->GotoPage();
				}
			}

		}
		KillTimer(1);
	}
	else if (nIDEvent == 2) {
		double dbZoomPercent = m_edtOverlap.RE_GetDBNum();
		CString cs;
		m_edtOverlap.GetWindowText(cs);
		dbZoomPercent = _wtof(cs);
		if (dbZoomPercent != 0 && dbZoomPercent != m_dbOverlap) {
			m_edtOverlap.RE_SetNumDB_Units(dbZoomPercent);
			CPDE_PrinterDlg*pdlgPrinter = ((CPDE_PrinterDlg*)m_pParent);
			if (pdlgPrinter) {
				double dbOverlap = m_edtOverlap.RE_GetDBNum_Units();
				if (dbOverlap >= 0)
				{
					if (dbOverlap == pdlgPrinter->m_pLyti->GetOverlaps()) return;

					pdlgPrinter->m_pLyti->SetOverlaps(dbOverlap);
					pdlgPrinter->GotoPage();
				}
			}

		}
		KillTimer(2);
	}
	

	CDialogEx::OnTimer(nIDEvent);
}
