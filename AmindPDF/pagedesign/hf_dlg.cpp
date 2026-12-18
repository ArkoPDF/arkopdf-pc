#include "pch.h"
#include "hf_dlg.h"
#include "../AmindPDF.h"
#include "../resource.h"
#include "../Amd_Language.h"
#include "../Utilities.h"
#include "../WatermarkExistDlg.h"
#include "../AmdEdt_ProgresseCtrl.h"
#include "../PDSDK/include/ipdf_xml.h"
#include "../SaveArtSettingDlg.h"
#include "../rightpanel/colorpanel.h"
#include "../PagerangeDlg.h"
#include "../online/online.h"
#include "pagenumber_date_setting_dlg.h"

#include "../MultipleDlg.h"
#include "../ui_style.h"
#include "../SkinMgr/SkinMgr.h"
#include "../dlgs_prompt.h"

#define REG_AMDEDT_HEADERFOOTER			_T("PageDesign\\HeaderFooter")
#define HEADER_FOOTER				L"AmindPDF\\PageDesign\\HeaderFooter"

LPCWSTR g_arrDateFormatText[] = {
	L"m/d",			
	L"m/d/yy",		
	L"m/d/yyyy",		
	L"mm/dd/yy",		
	L"mm/dd/yyyy",	
	L"d/m/yy",		
	L"d/m/yyyy",		
	L"dd/mm/yy",		
	L"dd/mm/yyyy",	
	L"mm/yy",		
	L"mm/yyyy",		
	L"m.d.yy",		
	L"m.d.yyyy",		
	L"mm.dd.yy",		
	L"mm.dd.yyyy",	
	L"mm.yy",		
	L"d.m.yyyy",		
	L"dd.mm.yy",		
	L"dd.mm.yyyy",	
	L"yy-mm-dd",		
	L"yyyy-mm-dd"	
};


LPCWSTR g_arrPageNumberFormatTexts[] = {
	L"1",			
	L"1 of n",		
	L"1/n",			
	L"Page 1",		
	L"Page 1 of n",	
	L"Bates Number"	
};
static float _ChangUnit(float data, int nDstUnit, int nSrcUnit) {
	if (nDstUnit == nSrcUnit) {
		return data;
	}
	if (nDstUnit == IDS_UNIT_INCHES) {
		if (nSrcUnit == IDS_UNIT_CENTIMETERS) {
			return data / 2.54f;
		}
		else if (nSrcUnit == IDS_UNIT_MILLIMETERS) {
			return data / 25.4f;
		}
		else if (nSrcUnit == IDS_UNIT_PERCENT) {
			return data * 100 / 72.f;
		}
		else if (nSrcUnit == IDS_UNIT_PICAS) {
			return data / 6.f;
		}
		else if (nSrcUnit == IDS_UNIT_POINTS) {
			return data / 72.f;
		}
	}
	else if (nDstUnit == IDS_UNIT_CENTIMETERS) {

		if (nSrcUnit == IDS_UNIT_INCHES) {
			return data * 2.54f;
		}
		else if (nSrcUnit == IDS_UNIT_MILLIMETERS) {
			return data / 10.f;
		}
		else if (nSrcUnit == IDS_UNIT_PERCENT) {
			return data * 100 / 72.f * 2.54f;
		}
		else if (nSrcUnit == IDS_UNIT_PICAS) {
			return (data / 6.f) * 2.54f;
		}
		else if (nSrcUnit == IDS_UNIT_POINTS) {
			return (data * 2.54f) / 72.f;
		}
	}
	else if (nDstUnit == IDS_UNIT_MILLIMETERS) {
		if (nSrcUnit == IDS_UNIT_INCHES) {
			return data * 25.4f;
		}
		else if (nSrcUnit == IDS_UNIT_CENTIMETERS) {
			return data * 10.f;
		}
		else if (nSrcUnit == IDS_UNIT_PERCENT) {
			return data * 100 / 72.f * 25.4f;
		}
		else if (nSrcUnit == IDS_UNIT_PICAS) {
			return (data / 6.f) * 25.4f;
		}
		else if (nSrcUnit == IDS_UNIT_POINTS) {
			return data / 72.f* 25.4f;
		}
	}
	else if (nDstUnit == IDS_UNIT_PICAS) {
		if (nSrcUnit == IDS_UNIT_INCHES) {
			return data * 6.f;
		}
		else if (nSrcUnit == IDS_UNIT_CENTIMETERS) {
			
			return (data / 2.54f) * 6.f;
		}
		else if (nSrcUnit == IDS_UNIT_PERCENT) {
			return (data * 100.f) / 72.f / 0.166f;
		}
		else if (nSrcUnit == IDS_UNIT_MILLIMETERS) {
			
			return (data * 6.f) / 25.4f;
		}
		else if (nSrcUnit == IDS_UNIT_POINTS) {
			return (data / 72.f) * 6.f;
		}
	}
	else if (nDstUnit == IDS_UNIT_POINTS) {
		if (nSrcUnit == IDS_UNIT_INCHES) {
			return data * 72.f;
		}
		else if (nSrcUnit == IDS_UNIT_CENTIMETERS) {
			return (data / 2.54f) * 72.f;
		}
		else if (nSrcUnit == IDS_UNIT_PERCENT) {
			return data * 100.f;
		}
		else if (nSrcUnit == IDS_UNIT_MILLIMETERS) {
			return (data / 25.4f) * 72.f;
		}
		else if (nSrcUnit == IDS_UNIT_PICAS) {
			return (data / 6.f) * 72.f;
		}
	}
	else if (nDstUnit == IDS_UNIT_PERCENT) {
		if (nSrcUnit == IDS_UNIT_INCHES) {
			return (data * 72.f) / 100.f;
		}
		else if (nSrcUnit == IDS_UNIT_CENTIMETERS) {
			return ((data / 2.54f) * 72.f) / 100.f;
		}
		else if (nSrcUnit == IDS_UNIT_PICAS) {
			return ((data / 6.f) * 72.f) / 100.f;
		}
		else if (nSrcUnit == IDS_UNIT_MILLIMETERS) {
			return ((data / 25.4f) * 72.f) / 100.f;
		}
		else if (nSrcUnit == IDS_UNIT_POINTS) {
			return data / 100.f;
		}
	}
	return data;
}

static void _InsertFormatText(CEdit* pTargetEdit,int nFormat,BOOL bDate = FALSE)
{
	CString strContent;
	pTargetEdit->GetWindowText(strContent);
	int nStart = 0, nEnd = 0;
	pTargetEdit->GetSel(nStart, nEnd);
	strContent.Delete(nStart, nEnd - nStart);
	CString strText;
	if (bDate)
	{
		int n = sizeof(g_arrDateFormatText) / sizeof(LPCWSTR);
		if (nFormat < 0 ) {
			nFormat = 0;
		}
		else if (nFormat >= n) {
			nFormat = n - 1;
		}
		strText = g_arrDateFormatText[nFormat];
	}
	else {
		int n = sizeof(g_arrPageNumberFormatTexts) / sizeof(LPCWSTR);
		if (nFormat < 0) {
			nFormat = 0;
		}
		else if (nFormat >= n) {
			nFormat = n - 1;
		}
		strText = g_arrPageNumberFormatTexts[nFormat];
	}
		
	strText = L"<<" + strText + L">> ";
	strContent.Insert(nStart, strText.GetBuffer(strText.GetLength()));
	strText.ReleaseBuffer();
	pTargetEdit->SetWindowText(strContent);

	pTargetEdit->SetFocus();
	nStart = nEnd + strText.GetLength();
	pTargetEdit->SetSel(nStart, nStart);
}

IMPLEMENT_DYNAMIC(CHeaderFooterDlg, CDialogEx)
CHeaderFooterDlg::CHeaderFooterDlg(IPDF_PageDesigner* pDesigner, int iPage, BOOL bUpdate, CWnd* pParent)
	: CDialogEx(IDD, pParent), m_PreView(pDesigner)
{
	m_pDesigner = pDesigner;
	m_iCurPage = iPage;
	m_pCurPage = NULL;
	m_nSubset = -1;
	m_bUpdate = bUpdate;
	m_bInitdone = FALSE;

	m_iStart = -1;
	m_iEnd = -1;
	m_bEven = TRUE;
	m_bOdd = TRUE;

	m_nMacroType = 0;
	m_nDateFormat = 0;
	m_nPageNumberFormat = 0;
	m_iStartPage = 0;

	m_nUnit = IDS_UNIT_INCHES;


	m_clrText = RGB(0, 0, 0);
	m_pPageBmp = NULL;
	m_hBgBrush = NULL;

	m_bHoverCloseBtn = FALSE;
	m_nTitleHeight = 42;
	m_nFrameWidth = 4;
	m_bNCHovering = FALSE;
	m_bNCTracking = FALSE;
	m_bNcLBtnDown = FALSE;
}
CHeaderFooterDlg::~CHeaderFooterDlg()
{

}

void CHeaderFooterDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);

	DDX_Control(pDX, IDOK, m_btnOK);
	DDX_Control(pDX, IDCANCEL, m_btnCancel);

	DDX_Control(pDX, IDC_BTN_TOPLEFT, m_btnTL);
	DDX_Control(pDX, IDC_BTN_TOPCENTER, m_btnTC);
	DDX_Control(pDX, IDC_BTN_TOPRIGHT, m_btnTR);
	DDX_Control(pDX, IDC_BTN_BOTTOMLEFT, m_btnBL);
	DDX_Control(pDX, IDC_BTN_BOTTOMCENTER, m_btnBC);
	DDX_Control(pDX, IDC_BTN_BOTTOMRIGHT, m_btnBR);

	DDX_Control(pDX, IDC_BTN_DATEFORMAT, m_btnDateFormat);
	DDX_Control(pDX, IDC_BTN_PAGEINDEXFORMAT, m_btnPageFormat);

	DDX_Control(pDX, IDC_EDIT_CONTENT, m_edtContent);
	DDX_Control(pDX, IDC_BTN_SELCOLOR2, m_btnSelColor);
	DDX_Control(pDX, IDC_BTN_BOLD, m_btnBold);

	DDX_Control(pDX, IDC_BTN_MARGIN_TOP, m_btnTopImg);
	DDX_Control(pDX, IDC_BTN_MARGIN_BOTTOM, m_btnBottomImg);
	DDX_Control(pDX, IDC_BTN_MARGIN_LEFT, m_btnLeftImg);
	DDX_Control(pDX, IDC_BTN_MARGIN_RIGHT, m_btnRightImg);
	DDX_Control(pDX, IDC_ET_TOP, m_edtTopMargin);
	DDX_Control(pDX, IDC_BTN_TOP_UP, m_btnTopUp);
	DDX_Control(pDX, IDC_BTN_TOP_DWON, m_btnTopDown);
	DDX_Control(pDX, IDC_ET_BOTTOM, m_edtBottomMargin);
	DDX_Control(pDX, IDC_BTN_BOTTOM_UP, m_btnBottomUp);
	DDX_Control(pDX, IDC_BTN_BOTTOM_DWON, m_btnBottomDown);
	DDX_Control(pDX, IDC_ET_LEFT, m_edtLeftMargin);
	DDX_Control(pDX, IDC_BTN_LEFT_UP, m_btnLeftUp);
	DDX_Control(pDX, IDC_BTN_LEFT_DWON, m_btnLeftDown);
	DDX_Control(pDX, IDC_ET_RIGHT, m_edtRightMargin);
	DDX_Control(pDX, IDC_BTN_RIGHT_UP, m_btnRightUp);
	DDX_Control(pDX, IDC_BTN_RIGHT_DWON, m_btnRightDown);


	DDX_Control(pDX, IDC_BUTTON_DELETE, m_btnDelTempl);
	DDX_Control(pDX, IDC_BUTTON_SAVESETTINGS, m_btnAddTempl);
	DDX_Control(pDX, IDC_PRT_BTN_MULTIPL, m_btnMutipl);

	DDX_Control(pDX, IDC_PRT_BTN_PAGERANG, m_btnPageRange);
	
}

BEGIN_MESSAGE_MAP(CHeaderFooterDlg, CDialogEx)
	ON_WM_VSCROLL()
	ON_WM_MOUSEWHEEL()
	ON_MESSAGE(UMSG_COMBO_SEL_CHANGE, OnSelchangeCombo)
	ON_WM_PAINT()
	ON_WM_DESTROY()
	ON_CBN_SELCHANGE(IDC_COMBO_SETTEINGS, OnSelChangeSetting)
	ON_BN_CLICKED(IDC_BUTTON_DELETE, OnDeleteSet)
	ON_BN_CLICKED(IDC_BUTTON_SAVESETTINGS, OnSaveSet)
	ON_BN_CLICKED(IDC_PRT_BTN_MULTIPL, OnBtnMultiple)




	ON_BN_CLICKED(IDC_BTN_SELCOLOR2, OnBtnColor)


	

	ON_EN_CHANGE(IDC_ET_TOP, OnEditChange_PosTop)
	
	ON_EN_CHANGE(IDC_ET_BOTTOM, OnEditChange_PosBottom)
	
	ON_EN_CHANGE(IDC_ET_LEFT, OnEditChange_PosLeft)
	
	ON_EN_CHANGE(IDC_ET_RIGHT, OnEditChange_PosRight)
	
	

	ON_EN_CHANGE(IDC_EDIT_CONTENT, OnEditChange_Content)
	

	ON_CBN_SELCHANGE(IDC_COMBO_MACROS, OnSelChangeMacros)



	ON_BN_CLICKED(IDC_PRT_BTN_PAGERANG, OnBtnPageRange)
	ON_COMMAND(ID_CMD_CHANGEPAGE, OnPageChanged)


	ON_WM_CTLCOLOR()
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
	ON_BN_CLICKED(IDC_BTN_TOP_UP, &CHeaderFooterDlg::OnBnClickedBtnTopUp)
	ON_BN_CLICKED(IDC_BTN_TOP_DWON, &CHeaderFooterDlg::OnBnClickedBtnTopDwon)
	ON_BN_CLICKED(IDC_BTN_LEFT_UP, &CHeaderFooterDlg::OnBnClickedBtnLeftUp)
	ON_BN_CLICKED(IDC_BTN_LEFT_DWON, &CHeaderFooterDlg::OnBnClickedBtnLeftDwon)
	ON_BN_CLICKED(IDC_BTN_BOTTOM_UP, &CHeaderFooterDlg::OnBnClickedBtnBottomUp)
	ON_BN_CLICKED(IDC_BTN_BOTTOM_DWON, &CHeaderFooterDlg::OnBnClickedBtnBottomDwon)
	ON_BN_CLICKED(IDC_BTN_RIGHT_UP, &CHeaderFooterDlg::OnBnClickedBtnRightUp)
	ON_BN_CLICKED(IDC_BTN_RIGHT_DWON, &CHeaderFooterDlg::OnBnClickedBtnRightDwon)
	ON_BN_CLICKED(IDC_BTN_TOPLEFT, &CHeaderFooterDlg::OnBnClickedBtnTopleft)
	ON_BN_CLICKED(IDC_BTN_TOPCENTER, &CHeaderFooterDlg::OnBnClickedBtnTopcenter)
	ON_BN_CLICKED(IDC_BTN_TOPRIGHT, &CHeaderFooterDlg::OnBnClickedBtnTopright)
	ON_BN_CLICKED(IDC_BTN_BOTTOMLEFT, &CHeaderFooterDlg::OnBnClickedBtnBottomleft)
	ON_BN_CLICKED(IDC_BTN_BOTTOMCENTER, &CHeaderFooterDlg::OnBnClickedBtnBottomcenter)
	ON_BN_CLICKED(IDC_BTN_BOTTOMRIGHT, &CHeaderFooterDlg::OnBnClickedBtnBottomright)
	ON_BN_CLICKED(IDC_BTN_DATEFORMAT, &CHeaderFooterDlg::OnBnClickedBtnDateformat)
	ON_BN_CLICKED(IDC_BTN_PAGEINDEXFORMAT, &CHeaderFooterDlg::OnBnClickedBtnPageindexformat)
	
END_MESSAGE_MAP()

void CHeaderFooterDlg::DrawSpinBound(CDC* pDC, CAmdEdt_Edit& edt, CAmdEdt_ImgBtn& btn)
{
	
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CRect rcR;
	edt.GetWindowRect(&rcR);
	ScreenToClient(&rcR);
	rcR.InflateRect(2, 2);
	{
		CRgn rgn;
		rgn.CreateRoundRectRgn(rcR.left, rcR.top, rcR.right, rcR.bottom, 6, 6);
		CBrush br;
		br.CreateSolidBrush(pSkinMgr->m_clrDlgEditBg.ToCOLORREF());
		pDC->FillRgn(&rgn, &br);
		br.DeleteObject();
		rgn.DeleteObject();

		CBrush* pOldBr = (CBrush*)pDC->SelectStockObject(NULL_BRUSH);
		CPen pen;
		pen.CreatePen(PS_SOLID, 1, pSkinMgr->m_clrDlgEditBorder.ToCOLORREF());
		CPen* pOldPen = pDC->SelectObject(&pen);
		pDC->RoundRect(&rcR, CPoint(6, 6));
		pDC->SelectObject(pOldPen);
		pDC->SelectObject(pOldBr);
	}
}

void CHeaderFooterDlg::OnPaint()
{
	CPaintDC dc(this); 
	CRect rcClient;
	GetClientRect(&rcClient);
	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(&dc, rcClient.Width(), rcClient.Height());
	memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);
	
	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality); 


	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CSkinMgr::FilleRect(g, rcClient, pSkinMgr->m_clrDlgBg);
	
	CRect rcView, rcLayout;
	GetDlgItem(IDC_STATIC_VIEWAREA)->GetWindowRect(&rcView);
	ScreenToClient(&rcView);
	rcView.InflateRect(1, 1);
	Pen pen(pSkinMgr->m_clrDlgBlockBorder, 1);
	g.DrawRectangle(&pen, rcView.left, rcView.top, rcView.Width(), rcView.Height());
	
	






	
	
	

	
	
	{
		int y = rcClient.top;
		CSkinMgr::DrawLine(g, pSkinMgr->m_clrDlgTitleSep, 2, rcClient.left, y, rcClient.right, y);
	}
	
	{
		CRect rcConTitle, rcCon, rcColor, rcCard;
		GetDlgItem(IDC_STATIC_CONTENT)->GetWindowRect(&rcConTitle);
		GetDlgItem(IDC_EDIT_CONTENT)->GetWindowRect(&rcCon);
		GetDlgItem(IDC_BTN_SELCOLOR2)->GetWindowRect(&rcColor);
		ScreenToClient(&rcConTitle);
		ScreenToClient(&rcCon);
		ScreenToClient(&rcColor);
		rcCard.UnionRect(rcConTitle, rcCon);
		rcCard.UnionRect(rcCard, rcColor);
		rcCard.InflateRect(7, 6);
		CSkinMgr::DrawRoundRect(g, rcCard, 8, 1,
			pSkinMgr->m_clrDlgHF_ContentBlockBorder, TRUE, pSkinMgr->m_clrDlgHF_ContentBlockBg);
		
		rcCon.InflateRect(2, 2);
		CSkinMgr::DrawRoundRect(g, rcCon, 6, 1,
			pSkinMgr->m_clrDlgEditBorder, TRUE, pSkinMgr->m_clrDlgEditBg);
	}

	
	UINT uStcs[2] = { IDC_STATIC_LAYOUT, IDC_STATIC_POSITION };
	int n = sizeof(uStcs) / sizeof(UINT);
	for (int i = 0; i < n; i++) {
		CRect rc;
		GetDlgItem(uStcs[i])->GetWindowRect(&rc);
		ScreenToClient(&rc);
		CString cs;
		GetDlgItemText(uStcs[i], cs);
		CSkinMgr::FilleRect(g, rc, pSkinMgr->m_clrDlgBg);
		RectF rf; rf.X = rc.left; rf.Width = rc.Width(); rf.Y = rc.top; rf.Height = rc.Height();
		CSkinMgr::DrawText(g, cs, rf, FALSE, TRUE, TRUE,
			pSkinMgr->m_clrText91, pSkinMgr->m_csFontMain, 14 * 0.75f, FontStyleBold);
		int w, h = 0;
		CSkinMgr::MeasureText(g, cs, pSkinMgr->m_csFontMain, 14 * 0.75f, FontStyleBold, w, h);
		int left = rc.left + w + 8;
		int y = rc.top + rc.Height() / 2;
		CSkinMgr::DrawLine(g, pSkinMgr->m_clrDlgSep, 1, left, y, rc.right, y);
	}

	UINT uStcs2[4] = { IDC_STATIC_HEADER, IDC_STATIC_FOOTER,
		IDC_STATIC_CONTENT,IDC_STATIC_UNIT };
	n = sizeof(uStcs2) / sizeof(UINT);
	for (int i = 0; i < n; i++) {
		CRect rc;
		GetDlgItem(uStcs2[i])->GetWindowRect(&rc);
		ScreenToClient(&rc);
		CString cs;
		GetDlgItemText(uStcs2[i], cs);
		Color clr = (uStcs2[i] == IDC_STATIC_CONTENT) ? pSkinMgr->m_clrDlgHF_ContentBlockBg : pSkinMgr->m_clrDlgBg;
		CSkinMgr::FilleRect(g, rc, clr);
		RectF rf; rf.X = rc.left; rf.Width = rc.Width(); rf.Y = rc.top; rf.Height = rc.Height();
		CSkinMgr::DrawText(g, cs, rf, FALSE, TRUE, TRUE,
			pSkinMgr->m_clrText91, pSkinMgr->m_csFontMain, 12 * 0.75f, FontStyleRegular);
	}

	
	
	
	{
		DrawSpinBound(&memDC, m_edtTopMargin, m_btnTopUp);
		DrawSpinBound(&memDC, m_edtBottomMargin, m_btnBottomUp);
		DrawSpinBound(&memDC, m_edtLeftMargin, m_btnLeftUp);
		DrawSpinBound(&memDC, m_edtRightMargin, m_btnRightUp);
	}


	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	memBmp.DeleteObject();
	memDC.DeleteDC();
}
LRESULT CHeaderFooterDlg::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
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
void CHeaderFooterDlg::OnNcPaint()
{
	
	CWindowDC dc(this);

	CSkinMgr* pSkinMgr = CSkinMgr::Get();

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


	Gdiplus::Graphics graphics(MemDC.GetSafeHdc());
	graphics.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);



	RectF destRect;
	SolidBrush br_bg(CSkinMgr::Get()->m_clrDlgTitleBarBg);

	destRect.X = 0;
	destRect.Y = 0;
	destRect.Width = rcWindow.Width();
	destRect.Height = rcWindow.Height();
	graphics.FillRectangle(&br_bg, destRect);
	
	
	
	
	{
		CString csTitle = m_csTitle;
	
	
		CRect rcText(rcWindow.left + 32, rcWindow.top + m_nFrameWidth, rcWindow.right, rcWindow.top + m_nFrameWidth + m_nTitleHeight);

		RectF rf; rf.X = rcText.left; rf.Width = rcText.Width();
		rf.Y = rcText.top; rf.Height = rcText.Height();
		CSkinMgr::DrawText(graphics, csTitle, rf, FALSE, TRUE, TRUE, pSkinMgr->m_clrText36,
			pSkinMgr->m_csFontMain, 14 * 0.75f, FontStyleBold);
	}
	
	{
		CBrush* pOldBr = (CBrush*)MemDC.SelectStockObject(NULL_BRUSH);
		CPen pen;
		pen.CreatePen(PS_SOLID, 1, CSkinMgr::Get()->m_clrDlgBlockBorder.ToCOLORREF());
		CPen* pOldPen = MemDC.SelectObject(&pen);
		MemDC.RoundRect(&rcWindow, CPoint(6, 6));
		MemDC.SelectObject(pOldPen);
		MemDC.SelectObject(pOldBr);
		pen.DeleteObject();
	}
	
	{
		int nMargin = 20;
		int nBtnSize = 24;
		m_rcCloseBtn = CRect(rcWindow.right - nMargin - nBtnSize, rcWindow.top - 5, rcWindow.right - nMargin, rcWindow.top + nBtnSize - 5);
		int nTitleHeight = m_nFrameWidth * 2 + m_nTitleHeight;
		int dy = (nTitleHeight - m_rcCloseBtn.Height()) / 2;
		if (dy > 0) {
			m_rcCloseBtn.OffsetRect(0, dy);
		}
		COLORREF clrbg = m_bHoverCloseBtn ? CSkinMgr::Get()->m_clrDlgBtnHov.ToCOLORREF() : CSkinMgr::Get()->m_clrDlgBg.ToCOLORREF();
		CPen pen;
		pen.CreatePen(PS_SOLID, 1, clrbg);
		CPen* pOldPen = MemDC.SelectObject(&pen);
		CBrush br;
		br.CreateSolidBrush(clrbg);
		CBrush* pOldBr = (CBrush*)MemDC.SelectObject(&br);
		MemDC.RoundRect(&m_rcCloseBtn, CPoint(6, 6));

		
		CRect rcInner = m_rcCloseBtn;
		rcInner.DeflateRect(6, 6);
		Point pt1, pt2, pt3, pt4;
		pt1.X = rcInner.left; pt1.Y = rcInner.top;
		pt2.X = rcInner.right; pt2.Y = rcInner.bottom;
		pt3.X = rcInner.left; pt3.Y = rcInner.bottom;
		pt4.X = rcInner.right; pt4.Y = rcInner.top;

		Pen p2(m_bHoverCloseBtn ? CSkinMgr::Get()->m_clrDlgCloseBtnHov : CSkinMgr::Get()->m_clrDlgCloseBtn, 2);
		graphics.DrawLine(&p2, pt1, pt2);
		graphics.DrawLine(&p2, pt3, pt4);

		MemDC.SelectObject(pOldPen);
		MemDC.SelectObject(pOldBr);
		pen.DeleteObject();
		br.DeleteObject();
	}
	










	dc.BitBlt(0, 0, rcWindow.Width(), rcWindow.Height(), &MemDC, 0, 0, SRCCOPY);


	dc.SelectClipRgn(NULL);
	if (pOldBmp) {
		MemDC.SelectObject(pOldBmp);
	}
	bmp.DeleteObject();
	MemDC.DeleteDC();

}

void CHeaderFooterDlg::OnNcCalcSize(BOOL bCalcValidRects, NCCALCSIZE_PARAMS* lpncsp)
{
	

	if (bCalcValidRects) {

		CRect& rc = (CRect&)lpncsp->rgrc[0];
		rc.top += m_nTitleHeight;
		
		
		
		rc.left += m_nFrameWidth;
		rc.bottom -= m_nFrameWidth;
		rc.right -= m_nFrameWidth;
	}

}
LRESULT CHeaderFooterDlg::OnNcHitTest(CPoint point)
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



BOOL CHeaderFooterDlg::OnNcActivate(BOOL bActive)
{
	OnNcPaint();
	return TRUE;
}

void CHeaderFooterDlg::OnNcLButtonDblClk(UINT nHitTest, CPoint point)
{

}

void CHeaderFooterDlg::OnNcLButtonDown(UINT nHitTest, CPoint point)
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

void CHeaderFooterDlg::OnNcLButtonUp(UINT nHitTest, CPoint point)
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
void CHeaderFooterDlg::OnNcRButtonDown(UINT nHitTest, CPoint point)
{
	CRect rtButton;
	CRect rcWindow;
	GetWindowRect(&rcWindow);
	CPoint pt = point;
	pt.x -= rcWindow.left;
	pt.y -= rcWindow.top;

	CDialogEx::OnNcRButtonDown(nHitTest, point);
}
void CHeaderFooterDlg::OnNcRButtonUp(UINT nHitTest, CPoint point)
{
	CDialogEx::OnNcRButtonUp(nHitTest, point);
}
void CHeaderFooterDlg::OnNcMouseMove(UINT nHitTest, CPoint point)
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

void CHeaderFooterDlg::OnNcMouseHover(UINT nFlags, CPoint point)
{
	m_bNCHovering = TRUE;
}

void CHeaderFooterDlg::OnNcMouseLeave()
{
	m_bNCTracking = FALSE;
	m_bNCHovering = FALSE;
	m_bNcLBtnDown = FALSE;

	m_bHoverCloseBtn = FALSE;
	OnNcPaint();
}


BOOL CHeaderFooterDlg::OnNcCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (!CDialogEx::OnNcCreate(lpCreateStruct))
		return FALSE;
	InitTitleBar();

	return TRUE;
}
void CHeaderFooterDlg::OnSize(UINT nType, int cx, int cy)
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
void CHeaderFooterDlg::InitTitleBar()
{
	m_nTitleHeight = 50;
	m_nFrameWidth = ::GetSystemMetrics(SM_CXFRAME);
	m_bNCHovering = FALSE;
	m_bNCTracking = FALSE;
	m_bNcLBtnDown = FALSE;
	
}

void CHeaderFooterDlg::SetDefault()
{
	CString csFontName = theApp.GetFontMapper()->GetDefualtFontName();
	int iMatch = m_cmbFont.FindString(0, csFontName);
	if (iMatch >= 0) {
		m_cmbFont.SetCurSel(iMatch);
	}

	float top = 0.5f; float bottom = 0.5f; float left = 1.f; float right = 1.f;
	CString cs;
	cs.Format(L"%.1f", 0.5f);
	m_edtTopMargin.SetWindowText(cs);
	m_edtBottomMargin.SetWindowText(cs);
	cs.Format(L"%.1f", left);
	m_edtLeftMargin.SetWindowText(cs);
	m_edtRightMargin.SetWindowText(cs);

	m_cmbUnits.SetCurSel(0);

	m_pDesigner->SetTextMargins(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER,
		left * 72.f, right*72.f, top*72.f, bottom*72.f);

	
	m_edtContent.SetWindowText(L"");
	m_pDesigner->SetHeaderText(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER, L"", L"", L"");
	m_pDesigner->SetFooterText(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER, L"", L"", L"");
	m_pDesigner->SetPageRange(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER,
		-1, -1, 1, 1);



	m_PreView.UpdateView();
}
void CHeaderFooterDlg::InitFonts()
{
	m_cmbFont.Clear();
	
	CString csDefaultFont = L"Arial";
	iAmdEdt_FontMapper* pDefaultMapper = theApp.GetFontMapper();
	if (pDefaultMapper) {
		csDefaultFont = pDefaultMapper->GetDefualtFontName();
	}

	
	
	
	BOOL bGetDefFont = FALSE;
	iAmdEdt_FontMapper* pFontMapper = theApp.GetFontMapper();
	if (pFontMapper) {
		int nFonts = pFontMapper->GetFontCount();
		for (int i = 0; i < nFonts; i++) {
			const LOGFONTW* pLogFont = pFontMapper->GetFontInfo(i);
			if (pLogFont) {
				CString csFontName(pLogFont->lfFaceName);
				






				CAmdEdt_DropItem* p = m_cmbFont.AddString(csFontName);
				m_cmbFont.SetItemData(p, i);
				if (0 == csFontName.CompareNoCase(csDefaultFont)) {
					m_cmbFont.SetCurSel(p);
					m_cmbFont.SetTitle(csFontName);
					bGetDefFont = TRUE;
				}
			}
		}
	}

}
void CHeaderFooterDlg::InitFontSize()
{
	m_cmbFontSize.Clear();
	int aFontSizes[] = { 8, 9, 10, 11, 12,
		14, 16, 18, 20, 22, 24, 26, 28, 36,
		48, 72 };
	for (int k = 0; k < sizeof(aFontSizes) / sizeof(int); k++)
	{
		CString str;
		str.Format(_T("%d"), aFontSizes[k]);
		
		
		CAmdEdt_DropItem* p = m_cmbFontSize.AddString(str);
		m_cmbFontSize.SetItemData(p, aFontSizes[k]);
	}
	m_cmbFontSize.SetCurSel(6);
}

INT_PTR CHeaderFooterDlg::DoModal()
{
	if (NULL == m_pDesigner) {
		return 0;
	}
	BOOL bExist = FALSE;
	IPDF_Document* pPDDoc = m_pDesigner->GetDocument();
	if (pPDDoc) {
		CWnd* pMF = AfxGetMainWnd();
		CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_FIND_BACKGROUND);
		CAmdEdt_ProgressPanel uiProgress(pMF, csTip);
		uiProgress.SetText(csTip);
		int nPages = pPDDoc->GetPageCount();
		uiProgress.SetRange(0, nPages, 1);
		uiProgress.GoModal();
		for (int i = 0; i < nPages; i++) {
			uiProgress.SetPos(i);
			uiProgress.PeekAndPump();
			if (uiProgress.Cancelled()) {
				break;
			}
			if (m_pDesigner->IsExistHeaderAndFooter(i, 1)) {
				bExist = TRUE;
				break;
			}
		}
	}
	if (!m_bUpdate) {
		if (bExist) {
			CWatermarkExistDlg dlg;
			dlg.m_csElementName = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PAGEDESIGN_HEADERFOOTER);
			int ret = dlg.DoModal();
			if (IDOK == ret) {
				m_bUpdate = TRUE;
			}
			else if (IDCANCEL == ret) {
				m_bUpdate = FALSE;
				
			}
			else if (IDCLOSE == ret) {
				return 0;
			}
		}
	}
	
	return CDialogEx::DoModal();
}
void CHeaderFooterDlg::InitUI()
{
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	GetDlgItem(IDC_BUTTON_DELETE)->EnableWindow(FALSE);
	GetDlgItem(IDC_BTN_BOLD)->ShowWindow(SW_HIDE);


	m_csHF = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_MBTN_PAGES_HEADERFOOTER);
	m_csTitle = m_csHF;
	m_csHF.MakeUpper();

	COLORREF clrBg = pSkinMgr->m_clrDlgBg.ToCOLORREF();
	pSkinMgr->LoadPDTemplIcons(m_lsTemplIcons);
	pSkinMgr->LoadHFDlgLayoutIcons(m_lsLayoutIcons);
	pSkinMgr->LoadHFDlgDatePageNumberIcons(m_lsDatePageIcons);
	pSkinMgr->LoadHFDlgMarginIcons(m_lsMarginIcons);
	pSkinMgr->LoadDlgEditArrows();

	CSkinMgr::SetDlgOkCancelBtnsColor(&m_btnOK, &m_btnCancel);
	
	
	m_edtContent.SetVCenterText(FALSE);
	m_edtContent.SetHCenterText(FALSE);

	CString csTextTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_HF_NOTEXT);
	m_edtContent.SetTip(csTextTip);

	CAmdEdt_ImgBtn* arrBtns[6] = { &m_btnTL, &m_btnTC, &m_btnTR,&m_btnBL, &m_btnBC, &m_btnBR };




	for (int i = 0; i < sizeof(arrBtns) / sizeof(CAmdEdt_ImgBtn*); i++) {
		arrBtns[i]->SetStaticStyle();
		arrBtns[i]->SetRound(FALSE);
		arrBtns[i]->SetBorderStyle(3, 0);
		arrBtns[i]->SetColors(clrBg, clrBg, clrBg);
		
		arrBtns[i]->SetBorderColors(clrBg, pSkinMgr->m_clrAccent.ToCOLORREF(), pSkinMgr->m_clrAccent.ToCOLORREF());
		arrBtns[i]->SetBgClr(clrBg);
	
	
	
	
	
		arrBtns[i]->SetImgs(m_lsLayoutIcons[2*i + 1], m_lsLayoutIcons[2 * i], m_lsLayoutIcons[2 * i], NULL);
		for (int j = 0; j < sizeof(arrBtns) / sizeof(CAmdEdt_ImgBtn*); j++) {
			arrBtns[i]->AddSibling(arrBtns[j]);
		}
	}
	m_btnTL.SetBtnCheck(TRUE);

	
	COLORREF r = pSkinMgr->m_clrDlgHF_ContentBlockTitle.ToCOLORREF();
	
	
	m_btnDateFormat.SetColors(r, pSkinMgr->m_clrDlgBtnHov.ToCOLORREF(),
		pSkinMgr->m_clrDlgBtnSel.ToCOLORREF());
	m_btnDateFormat.SetColdColors(pSkinMgr->m_clrDlgBtnCold.ToCOLORREF(),
		pSkinMgr->m_clrDlgEditTextCold.ToCOLORREF());
	
	m_btnDateFormat.SetBgClr(clrBg);


	m_btnDateFormat.SetImgs(m_lsDatePageIcons[0], NULL, NULL);
	m_btnPageFormat.SetColors(r, pSkinMgr->m_clrDlgBtnHov.ToCOLORREF(),
		pSkinMgr->m_clrDlgBtnSel.ToCOLORREF());
	m_btnPageFormat.SetColdColors(pSkinMgr->m_clrDlgBtnCold.ToCOLORREF(),
		pSkinMgr->m_clrDlgEditTextCold.ToCOLORREF());
	m_btnPageFormat.SetBgClr(clrBg);


	m_btnPageFormat.SetImgs(m_lsDatePageIcons[1], NULL, NULL);

	
	m_cmbFont.CreateFromArea(IDC_WM_CB_FONTNAME, IDC_STATIC_FONTCOMBO, this);
	m_cmbFontSize.CreateFromArea(IDC_WM_CB_FONTSIZE, IDC_STATIC_FONTSIZECOMBO, this);
	m_cmbUnits.CreateFromArea(IDC_CM_CB_VUINT, IDC_STATIC_UNITCOMBO2, this);
	m_cmbTempl.CreateFromArea(IDC_COMBO_SETTEINGS, IDC_STATIC_SETTING_TEMPL_AREA, this);

	GetDlgItem(IDC_STATIC_FONTCOMBO)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_STATIC_FONTSIZECOMBO)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_STATIC_UNITCOMBO2)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_STATIC_SETTING_TEMPL_AREA)->ShowWindow(SW_HIDE);

	InitFonts();
	InitFontSize();

	UINT unitIDs[] = {
		IDS_UNIT_INCHES,		
		IDS_UNIT_PERCENT,		
		IDS_UNIT_CENTIMETERS,	
		IDS_UNIT_MILLIMETERS,	
		IDS_UNIT_PICAS,			
		IDS_UNIT_POINTS			
	};
	for (int i = 0; i < sizeof(unitIDs) / sizeof(UINT); i++) {
		CString csUnit = CAmdEdt_LanguageMgr::LoadString("AmindPDF", unitIDs[i]);
		CAmdEdt_DropItem* pItem = m_cmbUnits.AddString(csUnit);
		pItem->SetItemData(unitIDs[i]);
	}
	m_cmbUnits.SetCurSel(0);

	CAmdEdt_ImgBtn* imgBtns[4] = { &m_btnDelTempl,&m_btnAddTempl,&m_btnMutipl,&m_btnPageRange };
	for (int i = 0; i < sizeof(imgBtns) / sizeof(CAmdEdt_ImgBtn*); i++) {
		if (i == 0) {
			imgBtns[i]->SetImgs(m_lsTemplIcons[0], NULL, NULL, m_lsTemplIcons[1]);
		}
		else {
			imgBtns[i]->SetImgs(m_lsTemplIcons[i + 1], NULL, NULL, NULL);
		}
		imgBtns[i]->SetBgClr(pSkinMgr->m_clrDlgBg.ToCOLORREF());
		
		imgBtns[i]->SetColors(pSkinMgr->m_clrDlgBg.ToCOLORREF(),
			pSkinMgr->m_clrDlgBtnHov.ToCOLORREF(),
			pSkinMgr->m_clrDlgBtnSel.ToCOLORREF());
		imgBtns[i]->SetColdColors(pSkinMgr->m_clrDlgBtnCold.ToCOLORREF(),
			pSkinMgr->m_clrDlgEditTextCold.ToCOLORREF());
	}
	CAmdEdt_ImgBtn* arrBtns2[4] = { &m_btnTopImg, &m_btnLeftImg, &m_btnBottomImg, &m_btnRightImg};



	
	for (int i = 0; i < sizeof(arrBtns2) / sizeof(CAmdEdt_ImgBtn*); i++) {
		arrBtns2[i]->SetStaticStyle();
		arrBtns2[i]->SetRound(FALSE);

		arrBtns2[i]->SetColors(clrBg, clrBg, clrBg);
		arrBtns2[i]->SetBgClr(clrBg);		
		arrBtns2[i]->SetBorderStyle(0, 0);	
		arrBtns2[i]->SetImgs(m_lsMarginIcons[i], NULL, NULL, NULL);
	}

	CAmdEdt_Edit* arrEdits[4] = {&m_edtTopMargin, &m_edtBottomMargin, &m_edtLeftMargin,&m_edtRightMargin};
	for (int i = 0; i < sizeof(arrEdits) / sizeof(CAmdEdt_Edit*); i++) {
	
		arrEdits[i]->SetVCenterText(FALSE);
		arrEdits[i]->SetHCenterText(FALSE);
	}

	
	
	
	CAmdEdt_ImgBtn* pHideMargin[8] = { &m_btnTopUp, &m_btnTopDown, &m_btnBottomUp, &m_btnBottomDown,
		&m_btnLeftUp, &m_btnLeftDown, &m_btnRightUp, &m_btnRightDown };
	for (int i = 0; i < sizeof(pHideMargin) / sizeof(CAmdEdt_ImgBtn*); i++) {
		pHideMargin[i]->ShowWindow(SW_HIDE);
	}
	
	
	for (int i = 0; i < 4; i++) {
		arrEdits[i]->SetParentDrawnBorder();
	}
	m_edtContent.SetParentDrawnBorder();
	
	
	{
		CRect rcTitle; GetDlgItem(IDC_STATIC_CONTENT)->GetWindowRect(&rcTitle); ScreenToClient(&rcTitle);
		CRect rcEdit; GetDlgItem(IDC_EDIT_CONTENT)->GetWindowRect(&rcEdit); ScreenToClient(&rcEdit);
		CRect rcDate; m_btnDateFormat.GetWindowRect(&rcDate);
		int w = rcDate.Width(), h = rcDate.Height();
		int y = rcTitle.top + (rcTitle.Height() - h) / 2;
		const int nGap = 4;
		m_btnPageFormat.MoveWindow(rcEdit.right - w, y, w, h);
		m_btnDateFormat.MoveWindow(rcEdit.right - w - nGap - w, y, w, h);
	}

	
	CAmdEdt_ImgBtn* arrUpDowns[8] = { &m_btnTopUp,&m_btnTopDown,&m_btnBottomUp, &m_btnBottomDown,
	&m_btnLeftUp,&m_btnLeftDown,&m_btnRightUp,&m_btnRightDown };
	for (int i = 0; i < sizeof(arrUpDowns) / sizeof(CAmdEdt_ImgBtn*); i++) {
		BOOL bUp = (i == 0 || i == 2 || i==4 ||i==6);
		
	
	
		IPDF_DIBitmap* pBmp = bUp ? CSkinMgr::Get()->GetDlgEditUpArrowIcon() : CSkinMgr::Get()->GetDlgEditDownArrowIcon();
		arrUpDowns[i]->SetImgs(pBmp,NULL, NULL);
		arrUpDowns[i]->SetColors(RGB(255, 255, 255), RGB(216, 216, 216), RGB(192, 192, 192));
	}


	
	CString csNonSet = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PAGEDESIGN_NONSET);
	CAmdEdt_DropItem* pItem = m_cmbTempl.AddString(csNonSet);
	pItem->SetItemData(NULL);
	m_cmbTempl.SetTitle(csNonSet);
	m_cmbTempl.SetShowDropWndTop(TRUE);

	TCHAR sAppDataPath[MAX_PATH];
	if (SHGetSpecialFolderPath(NULL, sAppDataPath, CSIDL_APPDATA, TRUE) == FALSE) {
		return;
	}
	TCHAR tchProfileFile[MAX_PATH] = { 0 };
	_stprintf(tchProfileFile, _T("%s\\%s"), sAppDataPath, HEADER_FOOTER);

	CString csFind = tchProfileFile;
	csFind += L"\\";
	csFind += L"*.xml";
	CFileFind finder;
	BOOL bFind = finder.FindFile(csFind);
	while (bFind) {
		bFind = finder.FindNextFile();
		if (finder.IsDots())
			continue;

		
		if (finder.IsDirectory()) {
			continue;
		}
		else
		{
			CString  str = finder.GetFilePath();
			wchar_t drive[_MAX_DRIVE];
			wchar_t dir[_MAX_DIR];
			wchar_t fname[_MAX_FNAME];
			wchar_t ext[_MAX_EXT];
			errno_t err;

			err = ::_wsplitpath_s(str, drive, _MAX_DRIVE, dir, _MAX_DIR,
				fname, _MAX_FNAME, ext, _MAX_EXT);

			CAmdEdt_DropItem* p = m_cmbTempl.AddString(fname);
			p->SetItemData((DWORD_PTR)new CString(str));
		}
	}
	m_cmbTempl.SetCurSel(0);

	GetDlgItem(IDC_STATIC_VIEWAREA)->ShowWindow(SW_HIDE);
	
	
	CRect rcTool;
	GetDlgItem(IDC_STATIC_TOOLBAR)->GetWindowRect(&rcTool);
	ScreenToClient(&rcTool);
	m_pSelPagePane = new CAmdEdt_SelectPagePane(this);
	m_pSelPagePane->Init(this, m_pDesigner->GetDocument()->GetPageCount(), m_iCurPage);
	m_pSelPagePane->SetBgClr(pSkinMgr->m_clrDlgBg);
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
	
	
















	m_PreView.SubclassWindow(GetDlgItem(IDC_WM_PREVIEW)->GetSafeHwnd());

	EnableToolTips(TRUE);
	m_TipCtrl.Create(this);
	m_TipCtrl.Activate(TRUE);

	int arrTips[] = { IDS_PD_SAVETEMPL_TIP ,IDS_PD_DELTEMPL_TIP ,IDS_PD_APPERANCE_TIP ,IDS_PD_APPLYMUTI_TIP ,IDS_PD_PAGERANGE_TIP };
	CAmdEdt_ImgBtn* arrTipBtns[] = { &m_btnAddTempl, &m_btnDelTempl, NULL, &m_btnMutipl, &m_btnPageRange };
	for (int i = 0; i < sizeof(arrTipBtns) / sizeof(CAmdEdt_ImgBtn*); i++) {
		CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", arrTips[i]);
		CRect rcBtn;
		int nID = 0;
		if (arrTipBtns[i]) {
			m_TipCtrl.AddTool(arrTipBtns[i], cs);
			





		}

	}

	
	UINT uStcs[2] = { IDC_STATIC_LAYOUT, IDC_STATIC_POSITION };
	int n = sizeof(uStcs) / sizeof(UINT);
	for (int i = 0; i < n; i++) {
		GetDlgItem(uStcs[i])->ShowWindow(SW_HIDE);
	}

	UINT uStcs2[4] = { IDC_STATIC_HEADER, IDC_STATIC_FOOTER,
		IDC_STATIC_CONTENT,IDC_STATIC_UNIT }; 
	n = sizeof(uStcs2) / sizeof(UINT);
	for (int i = 0; i < n; i++) {
		GetDlgItem(uStcs2[i])->ShowWindow(SW_HIDE);
	}
}
void CHeaderFooterDlg::SetFont()
{
	int charset = 0;
	float font_size = 11.f;
	int bUnderline = 0;
	IPDF_Font* pFont = m_pDesigner->GetFontInfo(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER, &font_size, &charset, &bUnderline);
	IPDF_Font* pNewFont = pFont;
	CString csFont = m_pDesigner->GetFontName(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER);
	if (NULL == pFont && m_pDesigner->GetDocument()) {
		CAmdEdt_DropItem* pItem = m_cmbFont.GetCurSel();
		if (pItem) {
			int iFont = m_cmbFont.GetItemData(pItem);
			iAmdEdt_FontMapper* pFontMapper = theApp.GetFontMapper();
			if (pFontMapper) {
				LOGFONT* pInfo = pFontMapper->GetFontInfo(iFont);
				pNewFont = m_pDesigner->GetDocument()->AddWinFont(pInfo, 0, TRUE);
				charset = pInfo->lfCharSet;
				csFont = pInfo->lfFaceName;
			}
		}
	}
	CAmdEdt_DropItem* pItem = m_cmbFontSize.GetCurSel();
	float font_size_new = 0.f;
	if (pItem) {
		font_size_new = m_cmbFontSize.GetItemData(pItem);
	}
	if (pFont != pNewFont || font_size_new != font_size) {
		m_pDesigner->SetFontInfo(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER, pNewFont, csFont, font_size_new, charset, 0);
	}
}
void CHeaderFooterDlg::InitUIData()
{
	InitFonts();
	float font_size = 11.f;
	int charset = 0;
	int underline = 0;
	int iMatch = -1;
	iAmdEdt_FontMapper* pFontMapper = theApp.GetFontMapper();
	int nFonts = pFontMapper->GetFontCount();


	IPDF_Font* pFont = m_pDesigner->GetFontInfo(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER,
		&font_size, &charset, &underline);
	CString csFontName;
	if (NULL == pFont) {
		csFontName = m_pDesigner->GetFontName(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER);
		csFontName.Replace(L"-", L" ");
		if (csFontName.IsEmpty()) {
			
			iAmdEdt_FontMapper* pFontMapper = theApp.GetFontMapper();
			CAmdEdt_DropItem* pItem = m_cmbFont.GetCurSel();
			if (pItem) {
				int iFont = m_cmbFont.GetItemData(pItem);
				if (pFontMapper) {
					LOGFONT* pInfo = pFontMapper->GetFontInfo(iFont);
					pFont = m_pDesigner->GetDocument()->AddWinFont(pInfo, 0, TRUE);
					charset = pInfo->lfCharSet;
					CString csFont = pInfo->lfFaceName;
					m_pDesigner->SetFontInfo(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER, pFont, csFont, font_size, charset, underline);
					csFontName = csFont;
				}
			}
			
		}else{
			
			for (int i = 0; i < nFonts; i++) {
				LOGFONT* pFontInfo = pFontMapper->GetFontInfo(i);
				if (pFontInfo) {
					CString csFont = pFontInfo->lfFaceName;
					if (0 == csFont.CompareNoCase(csFontName)) {
						iMatch = i;
						break;
					}
				}
			}
			if (iMatch > 0) {
				LOGFONT* pInfo = pFontMapper->GetFontInfo(iMatch);
				pFont = m_pDesigner->GetDocument()->AddWinFont(pInfo, 0, TRUE);
				charset = pInfo->lfCharSet;
				CString csFont = pInfo->lfFaceName;
				m_pDesigner->SetFontInfo(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER, pFont, csFont, font_size, charset, underline);
				csFontName = csFont;
			}
			else {
				HFONT hFont = ::CreateFont(-10, 0, 0, 0, FW_NORMAL, FALSE, 0, 0, charset, OUT_TT_ONLY_PRECIS,
					0, 0, 0, csFontName);
				CDC* pDC = this->GetDC();
				wchar_t facebuf[100];
				HFONT hOldFont = (HFONT)::SelectObject(pDC->GetSafeHdc(), hFont);
				int ret = ::GetTextFace(pDC->GetSafeHdc(), 100, facebuf);
				::SelectObject(pDC->GetSafeHdc(), hOldFont);
				this->ReleaseDC(pDC);
				csFontName = facebuf; 

				LOGFONT lf;
				lf.lfCharSet = charset;
				lf.lfItalic = FALSE;
				lf.lfWeight = FW_NORMAL;
				memset(lf.lfFaceName, 0, sizeof(lf.lfFaceName));
				int chars = csFontName.GetLength();
				if (chars > 32) {
					chars = 32;
				}
				memcpy(lf.lfFaceName, (LPCWSTR)csFontName, chars * sizeof(wchar_t));
				pFont = m_pDesigner->GetDocument()->AddWinFont(&lf, 0, TRUE);
				m_pDesigner->SetFontInfo(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER, pFont, csFontName, font_size, charset, underline);
			}
			
		}
	}
	else {
		csFontName = m_pDesigner->GetFontName(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER);
		for (int i = 0; i < nFonts; i++) {
			LOGFONT* pFontInfo = pFontMapper->GetFontInfo(i);
			if (pFontInfo) {
				CString csFont = pFontInfo->lfFaceName;
				if (0 == csFont.CompareNoCase(csFontName)) {
					iMatch = i;
					break;
				}
			}
		}
	}
	if (iMatch >= 0) {
		m_cmbFont.SetCurSel(iMatch);
	}
	else {
		m_cmbFont.SetTitle(csFontName);
		
	}
	CString csSize;
	csSize.Format(L"%d", int(font_size));
	m_cmbFontSize.SetTitle(csSize);
	int nSizes = m_cmbFontSize.GetCount();
	for (int i = 0; i < nSizes; i++) {
		
		
		CAmdEdt_DropItem* pItem = m_cmbFontSize.GetItem(i);
		if (NULL == pItem) {
			continue;
		}
		int nS = m_cmbFontSize.GetItemData(pItem);
		if (nS == int(font_size)) {
			m_cmbFontSize.SetCurSel(i);
			break;
		}
	}

	m_clrText = m_pDesigner->GetColor(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER);
	
	m_btnSelColor.SetColor(m_clrText);
	
	float top = 0.f; float bottom = 0.f; float left = 0.f; float right = 0.f;
	m_pDesigner->GetTextMargins(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER,
		&left, &right, &top, &bottom);
	m_cmbUnits.SetCurSel(0);
	CString csM;
	csM.Format(L"%.2f", left / 72.f);
	m_edtLeftMargin.SetWindowText(csM);
	csM.Format(L"%.2f", right / 72.f);
	m_edtRightMargin.SetWindowText(csM);
	csM.Format(L"%.2f", top / 72.f);
	m_edtTopMargin.SetWindowText(csM);
	csM.Format(L"%.2f", bottom / 72.f);
	m_edtBottomMargin.SetWindowText(csM);

	m_PreView.SetTopMargin(left, right, top);
	m_PreView.SetBottomMargin(left, right, bottom);

	CString csLT = m_pDesigner->GetHeaderText_Left(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER);





	m_btnTL.SetBtnCheck(TRUE);
	m_edtContent.SetWindowText(csLT);

	
}
BOOL CHeaderFooterDlg::PreTranslateMessage(MSG* pMsg)
{
	m_TipCtrl.RelayEvent(pMsg);
	if (WM_SYSKEYDOWN == pMsg->message && pMsg->wParam == VK_MENU) {
		return TRUE;
	}
	return CDialogEx::PreTranslateMessage(pMsg);
}
BOOL CHeaderFooterDlg::OnInitDialog()
{
	if (m_pDesigner) {
		m_pDesigner->SetPreviewMode(TRUE);
	}
	










	theApp.EnableWindowRoundedCorners(GetSafeHwnd(), DWMWCP_ROUND_A);

	CDialogEx::OnInitDialog();

	m_fontItemTitle.CreateFont(22, 0, 0, 0, FW_BOLD, FALSE, FALSE, 0,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, FONT_MAIN_USED);
	m_fontTitleBar.CreateFont(22, 0, 0, 0, FW_BOLD, FALSE, FALSE, 0,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, FONT_MAIN_USED);
	m_fontBgTitle.CreateFont(22, 0, 0, 0, FW_NORMAL, FALSE, FALSE, 0,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, FONT_MAIN_USED);

	if (NULL == m_pDesigner) {
		return FALSE;
	}
	InitUI();
	InitUIData();
	m_bInitdone = TRUE;

	SYSTEMTIME tm;
	GetLocalTime(&tm);
	m_pDesigner->SetCurDate(tm.wYear, tm.wMonth, tm.wDay);
	
	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));

	if (m_bUpdate) {
		m_PreView.UpdateView(FALSE);

	}

	
	HDC hdc = GetDC()->GetSafeHdc();
	int nCurrentDPI_X = GetDeviceCaps(hdc, LOGPIXELSX);
	int nCurrentDPI_Y = GetDeviceCaps(hdc, LOGPIXELSY);
	ReleaseDC(GetDC());
	m_dScaleX = (double)nCurrentDPI_X / 96.f;
	m_dScaleY = (double)nCurrentDPI_Y / 96.f;
	UpdateScrollBar();

	return TRUE;  
	
}
void CHeaderFooterDlg::UpdateScrollBar()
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

void CHeaderFooterDlg::ScrollContent(int nDelta)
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


void CHeaderFooterDlg::OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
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
BOOL CHeaderFooterDlg::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{
	ScrollContent(zDelta);
	return CDialogEx::OnMouseWheel(nFlags, zDelta, pt);
}
void CHeaderFooterDlg::OnOK()
{
	CDialogEx::OnOK();
}
void CHeaderFooterDlg::OnCancel()
{
	CDialogEx::OnCancel();
}
static void _FreePDFIcons(CTypedPtrArray<CPtrArray, IPDF_DIBitmap*>& ls) {
	int n = ls.GetSize();
	for (int i = 0; i < n; i++) {
		IPDF_DIBitmap* p = ls[i];
		if (p) {
			p->Release();
		}
	}
	ls.RemoveAll();
}
void CHeaderFooterDlg::OnDestroy()
{
	if (m_pDesigner) {
		m_pDesigner->SetPreviewMode(FALSE);
	}
	int cnt = m_cmbTempl.GetCount();
	while (cnt--) {
		CAmdEdt_DropItem* pItem = m_cmbTempl.GetItem(cnt);
		if (pItem) {
			DWORD_PTR pData = m_cmbTempl.GetItemData(pItem);
			CString* pStr = (CString*)pData;
			if (pStr) {
				delete pStr;
				pStr = NULL;
			}
		}
	}

	if (m_hBgBrush) {
		::DeleteObject(m_hBgBrush);
		m_hBgBrush = NULL;
	}
	
	if (m_fontItemTitle.GetSafeHandle()) {
		m_fontItemTitle.DeleteObject();
	}
	if (m_fontBgTitle.GetSafeHandle()) {
		m_fontBgTitle.DeleteObject();
	}
	if (m_fontTitleBar.GetSafeHandle()) {
		m_fontTitleBar.DeleteObject();
	}
	if (m_pSelPagePane) {
		m_pSelPagePane->DestroyWindow();
		delete m_pSelPagePane;
		m_pSelPagePane = NULL;
	}
	if (m_pPageBmp) {
		m_pPageBmp->Release();
		m_pPageBmp = NULL;
	}
	_FreePDFIcons(m_lsTemplIcons);
	_FreePDFIcons(m_lsLayoutIcons);
	_FreePDFIcons(m_lsDatePageIcons);
	_FreePDFIcons(m_lsMarginIcons);







	CDialogEx::OnDestroy();
}
void CHeaderFooterDlg::OnSelChangeSetting()
{
	CString sSaveName;
	int nIndex = m_cmbTempl.GetCurSelItem();
	if (nIndex == 0) {
		SetDefault();
		m_btnDelTempl.EnableWindow(FALSE);
		return;
	}
	else {
		m_btnDelTempl.EnableWindow(TRUE);
	}
	CAmdEdt_DropItem* pItem = m_cmbTempl.GetCurSel();
	CString *pStrXMLFile = (CString*)m_cmbTempl.GetItemData(pItem);
	if (!pStrXMLFile) {
		return;
	}
	CFile xmlFile;
	if (xmlFile.Open(*pStrXMLFile, CFile::modeRead)) {
		int nLen = xmlFile.GetLength();
		BYTE* pBuf = new BYTE[nLen];
		memset(pBuf, 0, nLen);
		xmlFile.Read(pBuf, nLen);
		xmlFile.Close();
		
		
		iAmd_XmlElement* pRoot = PDSDK_ParseXmlFromBuf(pBuf, nLen);
		if (pRoot) {
			int nType = pRoot->GetAttrInt("Type");
			CString csFont = pRoot->GetAttrValue("Font");
			int iMatch = m_cmbFont.FindString(0, csFont);
			if (iMatch >= 0) {
				m_cmbFont.SetCurSel(iMatch);
			}
			else {
				m_cmbFont.SetCurSel(-1);
				m_cmbFont.SetWindowText(csFont);
			}
			

			
			int nSize = pRoot->GetAttrInt("FontSize");
			CString csS;
			csS.Format(L"%d", nSize);
			m_cmbFontSize.SetTitle(csS);
			int nItems = m_cmbFontSize.GetCount();
			for (int i = 0; i < nItems; i++) {
				CAmdEdt_DropItem* pItem = m_cmbFontSize.GetItem(i);
				if (pItem) {
					int data = m_cmbFontSize.GetItemData(pItem);
					if (data == nSize) {
						m_cmbFontSize.SetCurSel(i);
						break;
					}
				}
			}
			
			m_clrText = pRoot->GetAttrInt("Color");
			m_btnSelColor.SetColor(m_clrText);
			m_pDesigner->SetBackgroundOrTextColor(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER, m_clrText);


			SetFont();

			
			float top = 0; float bottom = 0; float left = 0; float right = 0;
			top = pRoot->GetAttrFloat("margin_top");
			bottom = pRoot->GetAttrFloat("margin_bottom");
			left = pRoot->GetAttrFloat("margin_left");
			right = pRoot->GetAttrFloat("margin_right");
			CString cs;
			cs.Format(L"%.1f", top);
			m_edtTopMargin.SetWindowText(cs);
			cs.Format(L"%.1f", bottom);
			m_edtBottomMargin.SetWindowText(cs);
			cs.Format(L"%.1f", left);
			m_edtLeftMargin.SetWindowText(cs);
			cs.Format(L"%.1f", right);
			m_edtRightMargin.SetWindowText(cs);
			m_nUnit = pRoot->GetAttrInt("unit");
			nItems = m_cmbUnits.GetCount();
			for (int i = 0; i < nItems; i++) {
				CAmdEdt_DropItem* pItem = m_cmbUnits.GetItem(i);
				if (pItem) {
					int unit = (int)m_cmbUnits.GetItemData(pItem);
					if (unit == m_nUnit) {
						m_cmbUnits.SetCurSel(i);
						break;
					}
				}
				
			}
			

			
			top = _ChangUnit(top, IDS_UNIT_INCHES, m_nUnit);
			bottom = _ChangUnit(bottom, IDS_UNIT_INCHES, m_nUnit);
			left = _ChangUnit(left, IDS_UNIT_INCHES, m_nUnit);
			right = _ChangUnit(right, IDS_UNIT_INCHES, m_nUnit);
			top *= 72.f;
			bottom *= 72.f;
			left *= 72.f;
			right *= 72.f;
			m_pDesigner->SetTextMargins(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER,
				left, right, top, bottom);

			
			CString csHL = pRoot->GetAttrValue("Header_Left");
			CString csHC = pRoot->GetAttrValue("Header_Center");
			CString csHR = pRoot->GetAttrValue("Header_Right");
			CString csFL = pRoot->GetAttrValue("Footer_Left");
			CString csFC = pRoot->GetAttrValue("Footer_Center");
			CString csFR = pRoot->GetAttrValue("Footer_Right");
		
			







			m_btnTL.SetBtnCheck(TRUE);
			m_edtContent.SetWindowText(csHL);
			m_edtContent.Invalidate();

			m_pDesigner->SetHeaderText(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER,
				csHL, csHC, csHR);
			m_pDesigner->SetFooterText(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER,
				csFL, csFC, csFR);
			
			m_nDateFormat = pRoot->GetAttrInt("DateFormat");
			m_nPageNumberFormat = pRoot->GetAttrInt("PageNumberFormat");
			m_iStartPage = pRoot->GetAttrInt("StartPage");
			m_pDesigner->SetDateType(m_nDateFormat);
			m_pDesigner->SetPageNumberSetting(m_iStartPage, m_nPageNumberFormat);
			

			m_iStart = pRoot->GetAttrInt("Start");
			m_iEnd = pRoot->GetAttrInt("End");
			m_bEven = pRoot->GetAttrInt("Even");
			m_bOdd = pRoot->GetAttrInt("Odd");
			m_pDesigner->SetPageRange(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER,
				m_iStart, m_iEnd, m_bOdd, m_bEven);

			pRoot->Release();

			m_PreView.UpdateView();
		
		}
		delete[] pBuf;
	}
}
void CHeaderFooterDlg::OnDeleteSet()
{
	int iSel = m_cmbTempl.GetCurSelItem();
	if (iSel <= 0) {
		return;
	}
	CString csFormat = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PAGEDESIGN_DELETESET);
	CAmdEdt_DropItem* pItem = m_cmbTempl.GetCurSel();
	CString sSaveName = pItem->GetText();
	CString csPrompt;
	csPrompt.Format(csFormat, sSaveName);

	CString csTitle;
	CAmdEdt_PromptDlg dlg(csTitle, csPrompt, NULL);
	int n = dlg.DoModal();
	if (IDOK == n) {
		DWORD_PTR pData = m_cmbTempl.GetItemData(pItem);
		CString* pStr = (CString*)pData;
		_wremove(pStr->GetBuffer());
		delete pStr;
		pStr = NULL;
		m_cmbTempl.DelItem(pItem);
		m_cmbTempl.SetCurSel(0);
		m_btnDelTempl.EnableWindow(FALSE);
	}
}
void CHeaderFooterDlg::OnSaveSet()
{
	CSaveArtSettingDlg dlg;
	if (IDOK != dlg.DoModal()) {
		return;
	}

	TCHAR sSaveName[MAX_PATH] = { 0 };
	_tcscpy(sSaveName, (LPCWSTR)dlg.m_csName);
	if (_tcscmp(sSaveName, _T("")) == 0) {
		return;
	}
	CAmdEdt_DropItem* pItem = NULL;
	int err = m_cmbTempl.FindString(0, sSaveName);
	if (err == CB_ERR) {
		pItem = m_cmbTempl.AddString(sSaveName);
	
	}
	else {
		CString csPrompt = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PAGEDESIGN_ALREADYSET);
		CString csTitle;
		CAmdEdt_PromptDlg dlg(csTitle, csPrompt, NULL);
		int n = dlg.DoModal();
		if (IDCANCEL == n) {
			return;
		}
	}
	GetDlgItem(IDC_BUTTON_DELETE)->EnableWindow(TRUE);

	
	
	TCHAR sAppDataPath[MAX_PATH];
	if (SHGetSpecialFolderPath(NULL, sAppDataPath, CSIDL_APPDATA, TRUE) == FALSE) {
		return;
	}
	TCHAR tchProfileFile[MAX_PATH] = { 0 };
	_stprintf(tchProfileFile, _T("%s\\%s"), sAppDataPath, HEADER_FOOTER);
	int res = SHCreateDirectory(NULL, tchProfileFile);
	BOOL bContinue = (ERROR_SUCCESS == res || ERROR_FILE_EXISTS == res || ERROR_ALREADY_EXISTS == res);
	if (!bContinue) {
		return;
	}

	_tcscat(tchProfileFile, _T("\\"));
	_tcscat(tchProfileFile, sSaveName);
	_tcscat(tchProfileFile, _T(".xml"));
	HANDLE hFile = CreateFile(tchProfileFile, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
	if (hFile == INVALID_HANDLE_VALUE || hFile == NULL) {
		return;
	}
	CloseHandle(hFile);


	
	iAmd_XmlElement* pRoot = PDSDK_NewXmlElement("HeaderFooter", "HeaderFooter");
	if (pRoot) {
		int nSel = m_cmbFont.GetCurSelItem();
		LOGFONTW* pLogFont = theApp.GetFontMapper()->GetFontInfo(nSel);
		if (pLogFont) {
			CString csFont = pLogFont->lfFaceName;
			pRoot->SetAttrValueUnicode("Font", csFont);
		}
		int nSize = 16;
		CAmdEdt_DropItem* pItem = m_cmbFontSize.GetCurSel();
		if (pItem) {
			nSize = m_cmbFontSize.GetItemData(pItem);
		}

		pRoot->SetAttrValueInt("FontSize", nSize);
		pRoot->SetAttrValueInt("Color", m_clrText);
		CString cs;
		m_edtTopMargin.GetWindowText(cs);
		pRoot->SetAttrValueFloat("margin_top", _wtof(cs));
		m_edtBottomMargin.GetWindowText(cs);
		pRoot->SetAttrValueFloat("margin_bottom", _wtof(cs));
		m_edtLeftMargin.GetWindowText(cs);
		pRoot->SetAttrValueFloat("margin_left", _wtof(cs));
		m_edtRightMargin.GetWindowText(cs);
		pRoot->SetAttrValueFloat("margin_right", _wtof(cs));
		
		CAmdEdt_DropItem* pUnitItem = m_cmbUnits.GetCurSel();
		if (pUnitItem) {
			int nUnit = pUnitItem->GetItemData();
			pRoot->SetAttrValueInt("unit", nUnit);
		}
		

		
		CString csLT = m_pDesigner->GetHeaderText_Left(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER);
		CString csTC = m_pDesigner->GetHeaderText_Center(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER);
		CString csRT = m_pDesigner->GetHeaderText_Right(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER);
		CString csLB = m_pDesigner->GetFooterText_Left(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER);
		CString csBC = m_pDesigner->GetFooterText_Center(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER);
		CString csRB = m_pDesigner->GetFooterText_Right(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER);
		pRoot->SetAttrValueUnicode("Header_Left", csLT);
		pRoot->SetAttrValueUnicode("Header_Center", csTC);
		pRoot->SetAttrValueUnicode("Header_Right", csRT);
		pRoot->SetAttrValueUnicode("Footer_Left", csLB);
		pRoot->SetAttrValueUnicode("Footer_Center", csBC);
		pRoot->SetAttrValueUnicode("Footer_Right", csRB);

		
		pRoot->SetAttrValueInt("DateFormat", m_nDateFormat);
		pRoot->SetAttrValueInt("PageNumberFormat", m_nPageNumberFormat);
		pRoot->SetAttrValueInt("StartPage", m_iStartPage);
		
		int start_page = -1;
		int end_page = -1;
		int bOddPagesOnly = 0;
		int bEvenPagesOnly = 0;
		m_pDesigner->GetPageRange(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER,
			&start_page, &end_page, &bOddPagesOnly, &bEvenPagesOnly);
		pRoot->SetAttrValueInt("Even", bEvenPagesOnly);
		pRoot->SetAttrValueInt("Odd", bOddPagesOnly);
		pRoot->SetAttrValueInt("Start", start_page);
		pRoot->SetAttrValueInt("End", end_page);
		

		unsigned char* pBuf;
		int nLen = -1;
		int n = pRoot->OutputStream(NULL, -1);
		if (n > 0) {
			pBuf = new BYTE[n];
			memset(pBuf, 0, n);
			pRoot->OutputStream(pBuf, n);

			CFile xmlFile;
			if (xmlFile.Open(tchProfileFile, CFile::modeCreate | CFile::modeWrite)) {
				xmlFile.Write(pBuf, n);
				xmlFile.Close();
			}

			delete[] pBuf;
		}
		pRoot->Release();
	}
	
	
	
	if (NULL == pItem) {
		pItem = m_cmbTempl.GetItem(err);
		if (NULL == pItem) {
			return;
		}
		m_cmbTempl.SetWindowText(pItem->GetText());
	}
	DWORD_PTR pData = m_cmbTempl.GetItemData(pItem);
	CString* pStr = (CString*)pData;
	if (NULL != pStr) {
		delete pStr;
		pStr = NULL;
	}
	m_cmbTempl.SetItemData(pItem, (DWORD_PTR)new CString(tchProfileFile));
	m_cmbTempl.SetCurSel(pItem);
}

void CHeaderFooterDlg::OnBtnMultiple() {
	CMultiplDlg dlg;
	dlg.m_csOp = m_bUpdate ? "update-hf" : "add-hf";
	dlg.m_nBatchType = TYPE_BATCH_HF;
	dlg.SetPageDesigner(m_pDesigner);
	dlg.DoModal();
}
void CHeaderFooterDlg::OnSelChangeFont() 
{
	if (!m_bInitdone)	return;
	CAmdEdt_DropItem* pItem = m_cmbFont.GetCurSel();
	int iFont = m_cmbFont.GetItemData(pItem);
	if (iFont < 0) {
		return;
	}
	LOGFONT* pLogFont = theApp.GetFontMapper()->GetFontInfo(iFont);
	CString csFace;
	csFace += pLogFont->lfFaceName;
	float font_size = 11.f;
	int charset = 0;
	int underline = 0;
	IPDF_Font* pFont = m_pDesigner->GetFontInfo(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER,
		&font_size, &charset, &underline);

	IPDF_Font* pNewFont = theApp.GetFontMapper()->AddFontToPDF(m_pDesigner->GetDocument(), iFont);
	m_pDesigner->SetFontInfo(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER,
		pNewFont, csFace, font_size, charset, underline);
	





	m_PreView.m_bRemoveLast = TRUE;
	m_PreView.UpdateView();
}
void CHeaderFooterDlg::OnSelChangeFontSize() 
{
	if (!m_bInitdone)	return;
	CAmdEdt_DropItem* pItem = m_cmbFontSize.GetCurSel();
	if (NULL == pItem) {
		return;
	}
	int nSize = m_cmbFontSize.GetItemData(pItem);
	if (nSize < 1) {
		nSize = 1;
	}
	if (nSize > 72) {
		nSize = 72;
	}

	float font_size = 11.f;
	int charset = 0;
	int underline = 0;
	IPDF_Font* pFont = m_pDesigner->GetFontInfo(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER,
		&font_size, &charset, &underline);



	if (NULL == pFont) {
		return;
	}
	CString csFace = L"";
	pItem = m_cmbFont.GetCurSel();
	int iFont = m_cmbFont.GetItemData(pItem);
	if (iFont < 0) {
		return;
	}
	LOGFONT* pLogFont = theApp.GetFontMapper()->GetFontInfo(iFont);

	csFace += pLogFont->lfFaceName;
	m_pDesigner->SetFontInfo(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER,
		pFont, csFace, (float)nSize, charset, underline);






	m_PreView.m_bRemoveLast = TRUE;
	m_PreView.UpdateView();
}

void CHeaderFooterDlg::OnBtnColor() 
{
	CRect rc;
	m_btnSelColor.GetWindowRect(&rc);

	CAmdEdt_ColorPanel panel(this, rc, FALSE);
	panel.m_pCancelModeWnd = this;
	if (IDOK == panel.DoModal()) {
		m_clrText = panel.m_color;
		m_pDesigner->SetBackgroundOrTextColor(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER, panel.m_color);
		m_btnSelColor.SetColor(m_clrText);
		





		m_PreView.m_bRemoveLast = TRUE;
		m_PreView.UpdateView();
	}
}
void CHeaderFooterDlg::OnBtnBold() {}
void CHeaderFooterDlg::OnBtnItalic() {}

void CHeaderFooterDlg::OnEditChange_PosTop() 
{
	if (!m_bInitdone)	return;
	CString cs;
	m_edtTopMargin.GetWindowText(cs);
	float top = _wtof(cs);
	if (top < 0) {
		top = 0;
		cs.Format(L"%d", 0);
		m_edtTopMargin.SetWindowText(cs);
	}
	top = _ChangUnit(top, IDS_UNIT_INCHES, m_nUnit);
	top *= 72.f;
	float left_margin = 0; float right_margin = 0; float top_margin = 0; float bottom_margin = 0;
	m_pDesigner->GetTextMargins(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER,
		&left_margin, &right_margin, &top_margin, &bottom_margin);

	
	m_pDesigner->SetTextMargins(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER,
		left_margin, right_margin, top, bottom_margin);

	



	m_PreView.SetTopMargin(left_margin, right_margin, top);
	m_PreView.UpdateView(FALSE);

}
void CHeaderFooterDlg::OnDeltaposPosTop(NMHDR* pNMHDR, LRESULT* pResult) 
{
	if (!m_bInitdone)	return;
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	CString cs;
	m_edtTopMargin.GetWindowText(cs);
	float top = _wtof(cs);
	
	top += pNMUpDown->iDelta;
	if (top < 0) {
		top = 0;
	}
	CString csV;
	csV.Format(L"%.2f", top);
	m_edtTopMargin.SetWindowText(csV);

	top = _ChangUnit(top, IDS_UNIT_INCHES, m_nUnit);
	top *= 72.f;
	float left_margin = 0; float right_margin = 0; float top_margin = 0; float bottom_margin = 0;
	m_pDesigner->GetTextMargins(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER,
		&left_margin, &right_margin, &top_margin, &bottom_margin);

	
	m_pDesigner->SetTextMargins(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER,
		left_margin, right_margin, top, bottom_margin);
	



	m_PreView.SetTopMargin(left_margin, right_margin, top);
	m_PreView.UpdateView();
}
void CHeaderFooterDlg::OnEditChange_PosBottom()
{
	if (!m_bInitdone)	return;
	CString cs;
	m_edtBottomMargin.GetWindowText(cs);
	float bottom = _wtof(cs);
	if (bottom < 0) {
		bottom = 0;
		cs.Format(L"%d", 0);
		m_edtBottomMargin.SetWindowText(cs);
	}
	bottom = _ChangUnit(bottom, IDS_UNIT_INCHES, m_nUnit);
	bottom *= 72.f;
	float left_margin = 0; float right_margin = 0; float top_margin = 0; float bottom_margin = 0;
	m_pDesigner->GetTextMargins(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER,
		&left_margin, &right_margin, &top_margin, &bottom_margin);

	
	m_pDesigner->SetTextMargins(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER,
		left_margin, right_margin, top_margin, bottom);




	m_PreView.SetBottomMargin(left_margin, right_margin, bottom);
	m_PreView.UpdateView();
}
void CHeaderFooterDlg::OnDeltaposPosBottom(NMHDR* pNMHDR, LRESULT* pResult)
{
	if (!m_bInitdone)	return;
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	CString cs;
	m_edtBottomMargin.GetWindowText(cs);
	float bottom = _wtof(cs);
	bottom += pNMUpDown->iDelta;
	if (bottom < 0) {
		bottom = 0;
	}
	CString csV;
	csV.Format(L"%.2f", bottom);
	m_edtBottomMargin.SetWindowText(csV);

	bottom = _ChangUnit(bottom, IDS_UNIT_INCHES, m_nUnit);
	bottom *= 72.f;
	float left_margin = 0; float right_margin = 0; float top_margin = 0; float bottom_margin = 0;
	m_pDesigner->GetTextMargins(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER,
		&left_margin, &right_margin, &top_margin, &bottom_margin);

	
	m_pDesigner->SetTextMargins(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER,
		left_margin, right_margin, top_margin, bottom);

	



	m_PreView.SetBottomMargin(left_margin, right_margin, bottom);
	m_PreView.UpdateView();
}
void CHeaderFooterDlg::OnEditChange_PosLeft()
{
	if (!m_bInitdone)	return;
	CString cs;
	m_edtLeftMargin.GetWindowText(cs);
	float left = _wtof(cs);
	if (left < 0) {
		left = 0;
		cs.Format(L"%d", 0);
		m_edtLeftMargin.SetWindowText(cs);
	}
	left = _ChangUnit(left, IDS_UNIT_INCHES, m_nUnit);
	left *= 72.f;
	float left_margin = 0; float right_margin = 0; float top_margin = 0; float bottom_margin = 0;
	m_pDesigner->GetTextMargins(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER,
		&left_margin, &right_margin, &top_margin, &bottom_margin);

	
	m_pDesigner->SetTextMargins(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER,
		left, right_margin, top_margin, bottom_margin);
	






	m_PreView.SetTopMargin(left, right_margin, top_margin);
	m_PreView.SetBottomMargin(left, right_margin, bottom_margin);
	m_PreView.UpdateView();
}
void CHeaderFooterDlg::OnDeltaposPosLeft(NMHDR* pNMHDR, LRESULT* pResult)
{
	if (!m_bInitdone)	return;
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	CString cs;
	m_edtLeftMargin.GetWindowText(cs);
	float left = _wtof(cs);
	left += pNMUpDown->iDelta;
	if (left < 0) {
		left = 0;
		
	}
	CString csV;
	csV.Format(L"%.2f", left);
	m_edtLeftMargin.SetWindowText(csV);

	left = _ChangUnit(left, IDS_UNIT_INCHES, m_nUnit);
	left *= 72.f;
	float left_margin = 0; float right_margin = 0; float top_margin = 0; float bottom_margin = 0;
	m_pDesigner->GetTextMargins(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER,
		&left_margin, &right_margin, &top_margin, &bottom_margin);

	
	m_pDesigner->SetTextMargins(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER,
		left, right_margin, top_margin, bottom_margin);

	






	m_PreView.SetTopMargin(left, right_margin, top_margin);
	m_PreView.SetBottomMargin(left, right_margin, bottom_margin);
	m_PreView.UpdateView();
}
void CHeaderFooterDlg::OnEditChange_PosRight()
{
	if (!m_bInitdone)	return;
	CString cs;
	m_edtRightMargin.GetWindowText(cs);
	float right = _wtof(cs);
	if (right < 0) {
		right = 0;
		cs.Format(L"%d", 0);
		m_edtRightMargin.SetWindowText(cs);
	}
	right = _ChangUnit(right, IDS_UNIT_INCHES, m_nUnit);
	right *= 72.f;
	float left_margin = 0; float right_margin = 0; float top_margin = 0; float bottom_margin = 0;
	m_pDesigner->GetTextMargins(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER,
		&left_margin, &right_margin, &top_margin, &bottom_margin);

	m_pDesigner->SetTextMargins(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER,
		left_margin, right, top_margin, bottom_margin);

	






	m_PreView.SetTopMargin(left_margin, right, top_margin);
	m_PreView.SetBottomMargin(left_margin, right, bottom_margin);
	m_PreView.UpdateView();
}
void CHeaderFooterDlg::OnDeltaposPosRight(NMHDR* pNMHDR, LRESULT* pResult)
{
	if (!m_bInitdone)	return;
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	CString cs;
	m_edtRightMargin.GetWindowText(cs);
	float right = _wtof(cs);
	right += pNMUpDown->iDelta;
	if (right < 0) {
		right = 0;
	}
	CString csV;
	csV.Format(L"%.2f", right);
	m_edtRightMargin.SetWindowText(csV);

	right = _ChangUnit(right, IDS_UNIT_INCHES, m_nUnit);
	right *= 72.f;

	float left_margin = 0; float right_margin = 0; float top_margin = 0; float bottom_margin = 0;
	m_pDesigner->GetTextMargins(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER,
		&left_margin, &right_margin, &top_margin, &bottom_margin);

	m_pDesigner->SetTextMargins(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER,
		left_margin, right, top_margin, bottom_margin);







	m_PreView.SetTopMargin(left_margin, right, top_margin);
	m_PreView.SetBottomMargin(left_margin, right, bottom_margin);
	m_PreView.UpdateView();
}

void CHeaderFooterDlg::OnSelChangeUnit()
{
	int nOldUnit = m_nUnit;
	
	CAmdEdt_DropItem* pItem = m_cmbUnits.GetCurSel();
	m_nUnit = m_cmbUnits.GetItemData(pItem);
	if (m_nUnit != nOldUnit){
		CString cs;
		m_edtTopMargin.GetWindowText(cs);
		float top = _wtof(cs);
		m_edtBottomMargin.GetWindowText(cs);
		float bottom = _wtof(cs);
		m_edtLeftMargin.GetWindowText(cs);
		float left = _wtof(cs);
		m_edtRightMargin.GetWindowText(cs);
		float right = _wtof(cs);

		top = _ChangUnit(top, m_nUnit, nOldUnit);
		bottom = _ChangUnit(bottom, m_nUnit, nOldUnit);
		left = _ChangUnit(left, m_nUnit, nOldUnit);
		right = _ChangUnit(right, m_nUnit, nOldUnit);


		CString csV;
		csV.Format(L"%.2f", top);
		m_edtTopMargin.SetWindowText(csV);
		csV.Format(L"%.2f", bottom);
		m_edtBottomMargin.SetWindowText(csV);
		csV.Format(L"%.2f", left);
		m_edtLeftMargin.SetWindowText(csV);
		csV.Format(L"%.2f", right);
		m_edtRightMargin.SetWindowText(csV);
	}
}

void CHeaderFooterDlg::OnSelChangeMacros()
{
	CComboBox* pCmb = (CComboBox*)GetDlgItem(IDC_COMBO_MACROS);
	if (pCmb) {
		m_nMacroType = pCmb->GetCurSel();
	}
}
void CHeaderFooterDlg::OnBtnSettings()
{
	CPageNumberDateSettingDlg dlg(m_pDesigner);
	dlg.m_nDateFormat = m_nDateFormat;
	dlg.m_nPageNumberFormat = m_nPageNumberFormat;
	dlg.m_nStartPage = m_iStartPage;
	if (IDOK == dlg.DoModal()) {
		m_nDateFormat = dlg.m_nDateFormat;
		m_nPageNumberFormat = dlg.m_nPageNumberFormat;
		m_iStartPage = dlg.m_nStartPage;
	}
}
void CHeaderFooterDlg::OnBtnInsertMacros()
{
	BOOL bDate = m_nMacroType == 1;
	_InsertFormatText(&m_edtContent, bDate ? m_nDateFormat : m_nPageNumberFormat, bDate);

	
	OnEditChange_Content();
}

void CHeaderFooterDlg::OnBtnPageRange()
{
	enum {
		SS_ALL,
		SS_EVEN,
		SS_ODD
	};
	CPagerangeDlg dlg;
	dlg.SetPageCount(m_pDesigner->GetDocument()->GetPageCount());


	int start_page = -1;
	int end_page = -1;
	int bOddPagesOnly = 0;
	int bEvenPagesOnly = 0;
	m_pDesigner->GetPageRange(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER,
		&start_page, &end_page, &bOddPagesOnly, &bEvenPagesOnly);
	if (-1 == start_page) {
		start_page = m_iCurPage;
	}
	dlg.SetPageRange(start_page, end_page, bOddPagesOnly, bEvenPagesOnly);

	CRect rcBtn;
	m_btnPageRange.GetWindowRect(&rcBtn);
	dlg.m_rcShow = rcBtn;
	dlg.DoModal();
	if (dlg.m_bAllPages) {
		m_iStart = -1;
		m_iEnd = -1;
		
		switch (dlg.m_uSubSet)
		{
		case SS_ALL:
		{
			m_pDesigner->SetPageRange(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER, -1, -1, 1, 1);
			m_bEven = TRUE;
			m_bOdd = TRUE;

		}
			break;
		case SS_EVEN:
		{
			m_pDesigner->SetPageRange(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER, -1, -1, 0, 1);
			m_bEven = TRUE;
			m_bOdd = FALSE;
		}
			break;
		case SS_ODD:
		{
			m_pDesigner->SetPageRange(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER, -1, -1, 1, 0);
			m_bEven = FALSE;
			m_bOdd = TRUE;
		}
			break;
		default:
		{
			m_pDesigner->SetPageRange(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER, -1, -1, 1, 1);
			m_bEven = TRUE;
			m_bOdd = TRUE;
		}
			break;
		}
		
	}
	else {
		
		switch (dlg.m_uSubSet)
		{
		case SS_ALL:
		{
			m_pDesigner->SetPageRange(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER, dlg.m_nFrom - 1, dlg.m_nTo - 1, 1, 1);
			m_bEven = TRUE;
			m_bOdd = TRUE;
		}
			break;
		case SS_EVEN:
		{
			m_pDesigner->SetPageRange(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER, dlg.m_nFrom - 1, dlg.m_nTo - 1, 0, 1); 
			m_bEven = TRUE;
			m_bOdd = FALSE;
		}
			break;
		case SS_ODD:
		{
			m_pDesigner->SetPageRange(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER, dlg.m_nFrom - 1, dlg.m_nTo - 1, 1, 0);
			m_bEven = FALSE;
			m_bOdd = TRUE;
		}
			break;
		default:
		{
			m_pDesigner->SetPageRange(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER, dlg.m_nFrom - 1, dlg.m_nTo - 1, 1, 1);
			m_bEven = TRUE;
			m_bOdd = TRUE;
		}
			break;
		}
	}
}
void CHeaderFooterDlg::OnPageChanged()
{
	m_iCurPage = m_pSelPagePane->GetCurPage();
	m_PreView.SetCurPageView(m_iCurPage);
	m_PreView.UpdateView();
}

void CHeaderFooterDlg::OnEditChange_Content()
{
	if (!m_bInitdone)	return;
	CString csText;
	m_edtContent.GetWindowText(csText);
	if (m_btnTL.IsBtnCheck()) {
		CString csCenter = m_pDesigner->GetHeaderText_Center(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER);
		CString csRight = m_pDesigner->GetHeaderText_Right(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER);
		if (csText.IsEmpty() && csCenter.IsEmpty() && csRight.IsEmpty()) {
			return;
		}
		SetFont();
		m_pDesigner->SetHeaderText(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER,
			csText, csCenter, csRight);
	}else if (m_btnTC.IsBtnCheck()) {
		CString csLeft = m_pDesigner->GetHeaderText_Left(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER);
		CString csRight = m_pDesigner->GetHeaderText_Right(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER);
		if (csText.IsEmpty() && csLeft.IsEmpty() && csRight.IsEmpty()) {
			return;
		}
		SetFont();
		m_pDesigner->SetHeaderText(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER,
			csLeft, csText, csRight);
	}
	else if (m_btnTR.IsBtnCheck()) {
		CString csLeft = m_pDesigner->GetHeaderText_Left(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER);
		CString csCenter = m_pDesigner->GetHeaderText_Center(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER);
		if (csText.IsEmpty() && csLeft.IsEmpty() && csCenter.IsEmpty()) {
			return;
		}
		SetFont();
		m_pDesigner->SetHeaderText(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER,
			csLeft, csCenter, csText);
	}
	else if (m_btnBL.IsBtnCheck()) {
		CString csCenter = m_pDesigner->GetFooterText_Center(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER);
		CString csRight = m_pDesigner->GetFooterText_Right(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER);
		if (csText.IsEmpty() && csCenter.IsEmpty() && csRight.IsEmpty()) {
			return;
		}
		SetFont();
		m_pDesigner->SetFooterText(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER,
			csText, csCenter, csRight);
	}
	else if (m_btnBC.IsBtnCheck()) {
		CString csLeft = m_pDesigner->GetFooterText_Left(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER);
		CString csRight = m_pDesigner->GetFooterText_Right(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER);
		if (csText.IsEmpty() && csLeft.IsEmpty() && csRight.IsEmpty()) {
			return;
		}
		SetFont();
		m_pDesigner->SetFooterText(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER,
			csLeft, csText, csRight);
	}
	else if (m_btnBR.IsBtnCheck()) {
		CString csCenter = m_pDesigner->GetFooterText_Center(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER);
		CString csLeft = m_pDesigner->GetFooterText_Left(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER);
		if (csText.IsEmpty() && csLeft.IsEmpty() && csCenter.IsEmpty()) {
			return;
		}
		SetFont();
		m_pDesigner->SetFooterText(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER,
			csLeft, csCenter, csText);
	}
	else {
		return;
	}
	
	



	m_PreView.m_bRemoveLast = TRUE;
	m_PreView.UpdateView();
}



HBRUSH CHeaderFooterDlg::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
{
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CRect rcClient;
	pWnd->GetClientRect(rcClient);
	if (nCtlColor == CTLCOLOR_STATIC) {
		UINT uID = pWnd->GetDlgCtrlID();
		if (uID == IDC_STATIC_ROTATING
			|| uID == IDC_STATIC_SCALE
			|| uID == IDC_STATIC_OPACITY
			|| uID == IDC_STATIC_POSITION
			) {
			
		}
		
		
		pDC->FillSolidRect(rcClient, pSkinMgr->m_clrDlgBg.ToCOLORREF());
		if (uID == IDC_STATIC_CONTENT) {
			pDC->FillSolidRect(rcClient, pSkinMgr->m_clrDlgHF_ContentBlockTitle.ToCOLORREF());
		}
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

LRESULT CHeaderFooterDlg::OnSelchangeCombo(WPARAM wParam, LPARAM lParam)
{
	
	
	
	if (!m_bInitdone) {
		return 0;
	}
	int ctrlID = (int)wParam;
	switch (ctrlID) {
	case IDC_COMBO_SETTEINGS:
		OnSelChangeSetting();
		break;
	case IDC_WM_CB_FONTNAME:
		OnSelChangeFont();
		break;
	case IDC_WM_CB_FONTSIZE:
		OnSelChangeFontSize();
		break;
	case IDC_CM_CB_VUINT:
		OnSelChangeUnit();
		break;
	default:
		break;
	}
	return 0;
}


void CHeaderFooterDlg::OnBnClickedBtnTopUp()
{
	NM_UPDOWN nm;
	nm.iDelta = 1;
	OnDeltaposPosTop((NMHDR*)&nm,NULL);
}


void CHeaderFooterDlg::OnBnClickedBtnTopDwon()
{
	NM_UPDOWN nm;
	nm.iDelta = -1;
	OnDeltaposPosTop((NMHDR*)&nm, NULL);
}


void CHeaderFooterDlg::OnBnClickedBtnLeftUp()
{
	NM_UPDOWN nm;
	nm.iDelta = 1;
	OnDeltaposPosLeft((NMHDR*)&nm, NULL);
}


void CHeaderFooterDlg::OnBnClickedBtnLeftDwon()
{
	NM_UPDOWN nm;
	nm.iDelta = -1;
	OnDeltaposPosLeft((NMHDR*)&nm, NULL);
}


void CHeaderFooterDlg::OnBnClickedBtnBottomUp()
{
	NM_UPDOWN nm;
	nm.iDelta = 1;
	OnDeltaposPosBottom((NMHDR*)&nm, NULL);
}


void CHeaderFooterDlg::OnBnClickedBtnBottomDwon()
{
	NM_UPDOWN nm;
	nm.iDelta = -1;
	OnDeltaposPosBottom((NMHDR*)&nm, NULL);
}


void CHeaderFooterDlg::OnBnClickedBtnRightUp()
{
	NM_UPDOWN nm;
	nm.iDelta = 1;
	OnDeltaposPosRight((NMHDR*)&nm, NULL);
}


void CHeaderFooterDlg::OnBnClickedBtnRightDwon()
{
	NM_UPDOWN nm;
	nm.iDelta = -1;
	OnDeltaposPosRight((NMHDR*)&nm, NULL);
}


void CHeaderFooterDlg::OnBnClickedBtnTopleft()
{
	CString cs = m_pDesigner->GetHeaderText_Left(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER);
	m_edtContent.SetWindowTextW(cs);
	m_btnTL.SetBtnCheck(TRUE);
}


void CHeaderFooterDlg::OnBnClickedBtnTopcenter()
{
	m_btnTC.SetBtnCheck(TRUE);
	CString cs = m_pDesigner->GetHeaderText_Center(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER);
	m_edtContent.SetWindowTextW(cs);

}


void CHeaderFooterDlg::OnBnClickedBtnTopright()
{
	m_btnTR.SetBtnCheck(TRUE);
	CString cs = m_pDesigner->GetHeaderText_Right(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER);
	m_edtContent.SetWindowTextW(cs);
	
}


void CHeaderFooterDlg::OnBnClickedBtnBottomleft()
{
	m_btnBL.SetBtnCheck(TRUE);
	CString cs = m_pDesigner->GetFooterText_Left(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER);
	m_edtContent.SetWindowTextW(cs);
}


void CHeaderFooterDlg::OnBnClickedBtnBottomcenter()
{
	m_btnBC.SetBtnCheck(TRUE);
	CString cs = m_pDesigner->GetFooterText_Center(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER);
	m_edtContent.SetWindowTextW(cs);
}


void CHeaderFooterDlg::OnBnClickedBtnBottomright()
{
	m_btnBR.SetBtnCheck(TRUE);
	CString cs = m_pDesigner->GetFooterText_Right(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER);
	m_edtContent.SetWindowTextW(cs);
}


void CHeaderFooterDlg::OnBnClickedBtnDateformat()
{
	CRect rcThis;
	m_btnDateFormat.GetWindowRect(&rcThis);
	ScreenToClient(&rcThis);
	CAmdEdt_DropWnd dlg(this);
	
	
	int nFormat = sizeof(g_arrDateFormatText) / sizeof(LPCWSTR);
	for (int i = 0; i < nFormat; i++) {
		LPCWSTR str = g_arrDateFormatText[i];
		CAmdEdt_DropItem* pItem = dlg.AddItem(str);
		pItem->SetItemData(i);
	}

	CPoint pt = CPoint(rcThis.left - 1, rcThis.bottom - 2);
	ClientToScreen(&pt);
	dlg.m_ptShow = pt;
	
	

	if (IDOK == dlg.DoModal()) {
		CAmdEdt_DropItem* pItem = dlg.GeSelItem();
		if (pItem) {
			m_nDateFormat = pItem->GetItemData();
			BOOL bDate = TRUE;
			_InsertFormatText(&m_edtContent, bDate ? m_nDateFormat : m_nPageNumberFormat, bDate);

			
			OnEditChange_Content();
		}
	}
	

}


void CHeaderFooterDlg::OnBnClickedBtnPageindexformat()
{
	CRect rcThis;
	m_btnPageFormat.GetWindowRect(&rcThis);
	ScreenToClient(&rcThis);
	CAmdEdt_DropWnd dlg(this);
	
	
	int nFormat = sizeof(g_arrPageNumberFormatTexts) / sizeof(LPCWSTR);
	for (int i = 0; i < nFormat-1; i++) {
		LPCWSTR str = g_arrPageNumberFormatTexts[i];
		CAmdEdt_DropItem* pItem = dlg.AddItem(str);
		pItem->SetItemData(i);
	}

	CPoint pt = CPoint(rcThis.left - 1, rcThis.bottom - 2);
	ClientToScreen(&pt);
	dlg.m_ptShow = pt;
	
	

	if (IDOK == dlg.DoModal()) {
		CAmdEdt_DropItem* pItem = dlg.GeSelItem();
		if (pItem) {
			m_nPageNumberFormat = pItem->GetItemData();
			_InsertFormatText(&m_edtContent, m_nPageNumberFormat, FALSE);

			
			OnEditChange_Content();
		}
	}
}



