#include "pch.h"
#include "bates_dlg.h"
#include "../AmindPDF.h"
#include "../resource.h"
#include "../Amd_Language.h"
#include "../Utilities.h"
#include "../WatermarkExistDlg.h"
#include "../AmdEdt_ProgresseCtrl.h"
#include "../PDSDK/include/ipdf_xml.h"
#include "../SaveArtSettingDlg.h"
#include "../rightpanel/colorpanel.h"
#include "../online/online.h"
#include "../PagerangeDlg.h"

#include "../MultipleDlg.h"
#include "../ui_style.h"
#include "../SkinMgr/SkinMgr.h"
#include "../widgets/editctrl.h"
#include "../dlgs_prompt.h"



#define REG_AMDEDT_BATES			_T("PageDesign\\BatesNumbering")
#define BATES_NUMBERING				L"ArkoPDF\\PageDesign\\BatesNumbering"
static int g_ops[6] = { 0,10,25,50,75,100 };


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


IMPLEMENT_DYNAMIC(CBatesDlg, CDialogEx)
CBatesDlg::CBatesDlg(IPDF_PageDesigner* pDesigner, int iPage, CWnd* pParent)
	: CDialogEx(IDD, pParent), m_PreView(pDesigner)
{
	m_pDesigner = pDesigner;
	m_iCurPage = 0;
	m_pCurPage = NULL;
	m_nSubset = -1;
	m_bUpdate = FALSE;
	m_bInitdone = FALSE;

	m_iStart = -1;
	m_iEnd = -1;
	m_bEven = TRUE;
	m_bOdd = TRUE;
	m_nIncreamentMode = 0;
	m_clrText = RGB(0, 0, 0);
	m_iStartPage = 0;

	m_nUnit = IDS_UNIT_INCHES;

	m_bHeaderLeft = TRUE;
	m_bHeaderCenter = FALSE;
	m_bHeaderRight = FALSE;
	m_bFooterLeft = FALSE;
	m_bFooterCenter = FALSE;
	m_bFooterRight = FALSE;

	m_hBgBrush = NULL;

	m_bHoverCloseBtn = FALSE;
	m_nTitleHeight = 42;
	m_nFrameWidth = 4;
	m_bNCHovering = FALSE;
	m_bNCTracking = FALSE;
	m_bNcLBtnDown = FALSE;

	m_pEdtOpacity = NULL;
}
CBatesDlg::~CBatesDlg()
{

}

void CBatesDlg::DoDataExchange(CDataExchange* pDX)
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
	DDX_Control(pDX, IDC_BTN_SELCOLOR2, m_btnSelColor);

	DDX_Control(pDX, IDC_SLIDER_OPACITY, m_ctlOpacity);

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

	DDX_Control(pDX, IDC_EDIT_PREFIX, m_edtPrefix);
	DDX_Control(pDX, IDC_EDIT_STARTAT, m_edtStartAt);
	DDX_Control(pDX, IDC_EDIT_SUFFIX, m_edtSuffix);
	DDX_Control(pDX, IDC_EDIT_PREVIEW, m_edtPreview);
}

BEGIN_MESSAGE_MAP(CBatesDlg, CDialogEx)
	ON_WM_VSCROLL()
	ON_WM_MOUSEWHEEL()
	ON_MESSAGE(UMSG_COMBO_SEL_CHANGE, OnSelchangeCombo)
	ON_WM_PAINT()
	ON_WM_DESTROY()
	ON_CBN_SELCHANGE(IDC_COMBO_SETTEINGS, OnSelChangeSetting)
	ON_BN_CLICKED(IDC_BUTTON_DELETE, OnDeleteSet)
	ON_BN_CLICKED(IDC_BUTTON_SAVESETTINGS, OnSaveSet)
	ON_BN_CLICKED(IDC_BTN_SELCOLOR2, OnBtnColor)
	ON_BN_CLICKED(IDC_PRT_BTN_MULTIPL, OnBtnMultiple)

	ON_NOTIFY(NM_RELEASEDCAPTURE, IDC_SLIDER_OPACITY, OnReleasedcaptureSdOpacity)
	ON_EN_CHANGE(IDC_ET_OPACITY, OnChangeEditOpacity)



	ON_EN_CHANGE(IDC_EDIT_BATES_TOP, OnEditChange_PosTop)
	
	ON_EN_CHANGE(IDC_EDIT_BATES_BOTTOM, OnEditChange_PosBottom)

	ON_EN_CHANGE(IDC_EDIT_BATES_LEFT, OnEditChange_PosLeft)

	ON_EN_CHANGE(IDC_EDIT_BATES_RIGHT, OnEditChange_PosRight)

	ON_CBN_SELCHANGE(IDC_COMBO_UNITS, OnSelChangeUnit)

	ON_EN_CHANGE(IDC_EDIT_PREFIX, OnEditChange_Prefix)
	ON_EN_CHANGE(IDC_EDIT_STARTAT, OnEditChange_StartAt)
	ON_EN_CHANGE(IDC_EDIT_SUFFIX, OnEditChange_Suffix)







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
ON_BN_CLICKED(IDC_BTN_TOP_UP, &CBatesDlg::OnBnClickedBtnTopUp)
ON_BN_CLICKED(IDC_BTN_TOP_DWON, &CBatesDlg::OnBnClickedBtnTopDwon)
ON_BN_CLICKED(IDC_BTN_LEFT_UP, &CBatesDlg::OnBnClickedBtnLeftUp)
ON_BN_CLICKED(IDC_BTN_LEFT_DWON, &CBatesDlg::OnBnClickedBtnLeftDwon)
ON_BN_CLICKED(IDC_BTN_BOTTOM_UP, &CBatesDlg::OnBnClickedBtnBottomUp)
ON_BN_CLICKED(IDC_BTN_BOTTOM_DWON, &CBatesDlg::OnBnClickedBtnBottomDwon)
ON_BN_CLICKED(IDC_BTN_RIGHT_UP, &CBatesDlg::OnBnClickedBtnRightUp)
ON_BN_CLICKED(IDC_BTN_RIGHT_DWON, &CBatesDlg::OnBnClickedBtnRightDwon)
ON_BN_CLICKED(IDC_BTN_TOPLEFT, &CBatesDlg::OnBnClickedBtnTopleft)
ON_BN_CLICKED(IDC_BTN_TOPCENTER, &CBatesDlg::OnBnClickedBtnTopcenter)
ON_BN_CLICKED(IDC_BTN_TOPRIGHT, &CBatesDlg::OnBnClickedBtnTopright)
ON_BN_CLICKED(IDC_BTN_BOTTOMLEFT, &CBatesDlg::OnBnClickedBtnBottomleft)
ON_BN_CLICKED(IDC_BTN_BOTTOMCENTER, &CBatesDlg::OnBnClickedBtnBottomcenter)
ON_BN_CLICKED(IDC_BTN_BOTTOMRIGHT, &CBatesDlg::OnBnClickedBtnBottomright)
END_MESSAGE_MAP()













































void CBatesDlg::DrawSpinBound(CDC* pDC, CAmdEdt_Edit& edt, CAmdEdt_ImgBtn& btn)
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
void CBatesDlg::OnBtnPageRange()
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
	m_pDesigner->GetPageRange(PAGEART_ELEMENT_TYPE_BATES,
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
			m_pDesigner->SetPageRange(PAGEART_ELEMENT_TYPE_BATES, -1, -1, 1, 1);
			m_bEven = TRUE;
			m_bOdd = TRUE;

		}
		break;
		case SS_EVEN:
		{
			m_pDesigner->SetPageRange(PAGEART_ELEMENT_TYPE_BATES, -1, -1, 0, 1);
			m_bEven = TRUE;
			m_bOdd = FALSE;
		}
		break;
		case SS_ODD:
		{
			m_pDesigner->SetPageRange(PAGEART_ELEMENT_TYPE_BATES, -1, -1, 1, 0);
			m_bEven = FALSE;
			m_bOdd = TRUE;
		}
		break;
		default:
		{
			m_pDesigner->SetPageRange(PAGEART_ELEMENT_TYPE_BATES, -1, -1, 1, 1);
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
			m_pDesigner->SetPageRange(PAGEART_ELEMENT_TYPE_BATES, dlg.m_nFrom - 1, dlg.m_nTo - 1, 1, 1);
			m_bEven = TRUE;
			m_bOdd = TRUE;
		}
		break;
		case SS_EVEN:
		{
			m_pDesigner->SetPageRange(PAGEART_ELEMENT_TYPE_BATES, dlg.m_nFrom - 1, dlg.m_nTo - 1, 0, 1);
			m_bEven = TRUE;
			m_bOdd = FALSE;
		}
		break;
		case SS_ODD:
		{
			m_pDesigner->SetPageRange(PAGEART_ELEMENT_TYPE_BATES, dlg.m_nFrom - 1, dlg.m_nTo - 1, 1, 0);
			m_bEven = FALSE;
			m_bOdd = TRUE;
		}
		break;
		default:
		{
			m_pDesigner->SetPageRange(PAGEART_ELEMENT_TYPE_BATES, dlg.m_nFrom - 1, dlg.m_nTo - 1, 1, 1);
			m_bEven = TRUE;
			m_bOdd = TRUE;
		}
		break;
		}
	}
}
void CBatesDlg::OnPageChanged()
{
	m_iCurPage = m_pSelPagePane->GetCurPage();
	m_PreView.SetCurPageView(m_iCurPage);
	m_PreView.UpdateView();
}

void CBatesDlg::OnPaint()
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

	UINT uStcs2[8] = { IDC_STATIC_HEADER, IDC_STATIC_FOOTER,
		IDC_STATIC_PREFIX,IDC_STATIC_STARTAT,IDC_STATIC_SUFFIX,IDC_STATIC_PREVIEW,
	IDC_STATIC_OPACITY, IDC_STATIC_UNIT };
	n = sizeof(uStcs2) / sizeof(UINT);
	for (int i = 0; i < n; i++) {
		CRect rc;
		GetDlgItem(uStcs2[i])->GetWindowRect(&rc);
		ScreenToClient(&rc);
		CString cs;
		GetDlgItemText(uStcs2[i], cs);
		CSkinMgr::FilleRect(g, rc, pSkinMgr->m_clrDlgBg);
		RectF rf; rf.X = rc.left; rf.Width = rc.Width(); rf.Y = rc.top; rf.Height = rc.Height();
		CSkinMgr::DrawText(g, cs, rf, FALSE, TRUE, TRUE,
			pSkinMgr->m_clrText91, pSkinMgr->m_csFontMain, 12 * 0.75f, FontStyleRegular);
	}
	
	CEdit* pEdts[4] = { &m_edtStartAt, &m_edtPrefix, &m_edtSuffix, &m_edtPreview };
	for (int i = 0; i < sizeof(pEdts) / sizeof(CEdit*); i++) {
		CRect rc;
		pEdts[i]->GetWindowRect(&rc);
		ScreenToClient(&rc);
		rc.InflateRect(2, 2);

		BOOL bPreview = pEdts[i] == &m_edtPreview;
	
		CSkinMgr::DrawRoundRect(g, rc, 6, 1, pSkinMgr->m_clrDlgEditBorder,
			bPreview, pSkinMgr->m_clrDlgEditBgCold);
		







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
LRESULT CBatesDlg::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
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
void CBatesDlg::OnNcPaint()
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

void CBatesDlg::OnNcCalcSize(BOOL bCalcValidRects, NCCALCSIZE_PARAMS* lpncsp)
{
	

	if (bCalcValidRects) {

		CRect& rc = (CRect&)lpncsp->rgrc[0];
		rc.top += m_nTitleHeight;
		
		
		
		rc.left += m_nFrameWidth;
		rc.bottom -= m_nFrameWidth;
		rc.right -= m_nFrameWidth;
	}

}
LRESULT CBatesDlg::OnNcHitTest(CPoint point)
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



BOOL CBatesDlg::OnNcActivate(BOOL bActive)
{
	OnNcPaint();
	return TRUE;
}

void CBatesDlg::OnNcLButtonDblClk(UINT nHitTest, CPoint point)
{

}

void CBatesDlg::OnNcLButtonDown(UINT nHitTest, CPoint point)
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

void CBatesDlg::OnNcLButtonUp(UINT nHitTest, CPoint point)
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
void CBatesDlg::OnNcRButtonDown(UINT nHitTest, CPoint point)
{
	CRect rtButton;
	CRect rcWindow;
	GetWindowRect(&rcWindow);
	CPoint pt = point;
	pt.x -= rcWindow.left;
	pt.y -= rcWindow.top;

	CDialogEx::OnNcRButtonDown(nHitTest, point);
}
void CBatesDlg::OnNcRButtonUp(UINT nHitTest, CPoint point)
{
	CDialogEx::OnNcRButtonUp(nHitTest, point);
}
void CBatesDlg::OnNcMouseMove(UINT nHitTest, CPoint point)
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

void CBatesDlg::OnNcMouseHover(UINT nFlags, CPoint point)
{
	m_bNCHovering = TRUE;
}

void CBatesDlg::OnNcMouseLeave()
{
	m_bNCTracking = FALSE;
	m_bNCHovering = FALSE;
	m_bNcLBtnDown = FALSE;

	m_bHoverCloseBtn = FALSE;
	OnNcPaint();
}


BOOL CBatesDlg::OnNcCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (!CDialogEx::OnNcCreate(lpCreateStruct))
		return FALSE;
	InitTitleBar();

	return TRUE;
}
void CBatesDlg::OnSize(UINT nType, int cx, int cy)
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
void CBatesDlg::InitTitleBar()
{
	m_nTitleHeight = 50;
	m_nFrameWidth = ::GetSystemMetrics(SM_CXFRAME);
	m_bNCHovering = FALSE;
	m_bNCTracking = FALSE;
	m_bNcLBtnDown = FALSE;
	
}

LRESULT CBatesDlg::OnSelchangeCombo(WPARAM wParam, LPARAM lParam)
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
	case IDC_COMBO_BGOPACITY:
	{
		

















	}
	break;
	default:
		break;
	}
	return 0;
}
void CBatesDlg::OnSelChangeFontSize()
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
	IPDF_Font* pFont = m_pDesigner->GetFontInfo(PAGEART_ELEMENT_TYPE_BATES,
		&font_size, &charset, &underline);
	SetBatesToDesigner();
	m_pDesigner->SetFontInfo(PAGEART_ELEMENT_TYPE_BATES,
		pFont, NULL, (float)nSize, charset, underline);

	m_PreView.UpdateView();
}

void CBatesDlg::SetDefault()
{
	InitFonts();
	InitFontSize();
	m_ctlOpacity.SetPos(100);
	m_btnTL.SetBtnCheck(TRUE);
	float top = 0.f; float bottom = 0.f; float left = 0.f; float right = 0.f;
	CString csM;
	csM.Format(L"%.2f", left / 72.f);
	m_edtLeftMargin.SetWindowText(csM);
	csM.Format(L"%.2f", right / 72.f);
	m_edtRightMargin.SetWindowText(csM);
	csM.Format(L"%.2f", top / 72.f);
	m_edtTopMargin.SetWindowText(csM);
	csM.Format(L"%.2f", bottom / 72.f);
	m_edtBottomMargin.SetWindowText(csM);
	m_clrText = RGB(0,0,0);
	m_pDesigner->SetBackgroundOrTextColor(PAGEART_ELEMENT_TYPE_BATES, 0);
	m_pDesigner->SetFontInfo(PAGEART_ELEMENT_TYPE_BATES, NULL, NULL, 11, 0, 0);
	SetFont(TRUE);

	m_cmbUnits.SetCurSel(0);

	m_pDesigner->SetTextMargins(PAGEART_ELEMENT_TYPE_BATES,
		left * 72.f, right*72.f, top*72.f, bottom*72.f);

	CString csStart = L"0001";
	m_edtPrefix.SetWindowText(L"");
	m_edtStartAt.SetWindowText(csStart);
	m_edtSuffix.SetWindowText(L"");
	m_edtPreview.SetWindowText(csStart);
	m_pDesigner->SetHeaderText(PAGEART_ELEMENT_TYPE_BATES, csStart, csStart, csStart);
	m_pDesigner->SetFooterText(PAGEART_ELEMENT_TYPE_BATES, csStart, csStart, csStart);
	m_pDesigner->SetPageRange(PAGEART_ELEMENT_TYPE_BATES,
		-1, -1, 1, 1);

	m_pDesigner->SetBatesNumberingFormat(4, 1, L"", L"");
	m_PreView.UpdateView();

}
void CBatesDlg::InitFonts()
{
	
	CString csDefaultFont = L"Arial";
	iAmdEdt_FontMapper* pDefaultMapper = theApp.GetFontMapper();
	if (pDefaultMapper) {
		csDefaultFont = pDefaultMapper->GetDefualtFontName();
	}

	
	
	
	m_cmbFont.Clear();

	iAmdEdt_FontMapper* pFontMapper = theApp.GetFontMapper();
	if (pFontMapper) {
		int nFonts = pFontMapper->GetFontCount();
		for (int i = 0; i < nFonts; i++) {
			const LOGFONTW* pLogFont = pFontMapper->GetFontInfo(i);
			if (pLogFont) {
				CString csFontName(pLogFont->lfFaceName);
				CAmdEdt_DropItem* pItem = m_cmbFont.AddString(csFontName);
				m_cmbFont.SetItemData(pItem, i);
				if (0 == csFontName.CompareNoCase(csDefaultFont)) {
					m_cmbFont.SetCurSel(pItem);
				}
			}
		}
	}

}
void CBatesDlg::InitFontSize()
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
INT_PTR CBatesDlg::DoModal()
{
	if (NULL == m_pDesigner) {
		return 0;
	}
	
	
	IPDF_Document* pPDDoc = m_pDesigner->GetDocument();
	if (pPDDoc) {
		CWnd* pMF = AfxGetMainWnd();
		CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_FIND_BATES);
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
			if (m_pDesigner->IsExistBates(i, 1)) {
				m_bUpdate = TRUE;
				break;
			}
		}
	}
	return CDialogEx::DoModal();
}
CAmdEdt_EditEx* CBatesDlg::ReplaceEdit(UINT uID, BOOL bUpDownBtns)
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
void CBatesDlg::InitUI()
{
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	GetDlgItem(IDC_BUTTON_DELETE)->EnableWindow(FALSE);
	GetDlgItem(IDC_BTN_BOLD)->ShowWindow(SW_HIDE);
	

	m_csBates = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_MBTN_PAGES_BATSECODE);
	m_csTitle = m_csBates;
	m_csBates.MakeUpper();

	COLORREF clrBg = pSkinMgr->m_clrDlgBg.ToCOLORREF();
	pSkinMgr->LoadPDTemplIcons(m_lsTemplIcons);
	pSkinMgr->LoadHFDlgLayoutIcons(m_lsLayoutIcons);
	pSkinMgr->LoadHFDlgMarginIcons(m_lsMarginIcons);
	pSkinMgr->LoadDlgEditArrows();

	CSkinMgr::SetDlgOkCancelBtnsColor(&m_btnOK, &m_btnCancel);
	
	CAmdEdt_ImgBtn* arrBtns[6] = { &m_btnTL, &m_btnTC, &m_btnTR,&m_btnBL, &m_btnBC, &m_btnBR };
	for (int i = 0; i < sizeof(arrBtns) / sizeof(CAmdEdt_ImgBtn*); i++) {
		arrBtns[i]->SetStaticStyle();
		arrBtns[i]->SetRound(FALSE);
		arrBtns[i]->SetBorderStyle(3, 0);
		arrBtns[i]->SetColors(clrBg, clrBg, clrBg);
		
		arrBtns[i]->SetBorderColors(clrBg, pSkinMgr->m_clrAccent.ToCOLORREF(), pSkinMgr->m_clrAccent.ToCOLORREF());
		arrBtns[i]->SetBgClr(clrBg);
		arrBtns[i]->SetImgs(m_lsLayoutIcons[2*i+1], m_lsLayoutIcons[2 * i], m_lsLayoutIcons[2 * i], NULL);
	
	
	
	}
	m_btnTL.SetBtnCheck(TRUE);
	
	CAmdEdt_Edit* arrSettings[4] = { &m_edtPrefix, &m_edtSuffix, &m_edtStartAt,&m_edtPreview };
	for (int i = 0; i < sizeof(arrSettings) / sizeof(CAmdEdt_Edit*); i++) {
		arrSettings[i]->SetVCenterText(FALSE);
		arrSettings[i]->SetHCenterText(FALSE);
	}
	m_edtPreview.EnableWindow(FALSE);
	m_edtPreview.SetClrNC(pSkinMgr->m_clrDlgEditBgCold.ToCOLORREF(), pSkinMgr->m_clrDlgEditBgCold.ToCOLORREF());
	
	m_pEdtOpacity = ReplaceEdit(IDC_ET_OPACITY, TRUE);
	m_pEdtOpacity->SetNumberMode(TRUE);
	m_pEdtOpacity->SetRange(0, 100);
	m_pEdtOpacity->SetSuffix(L"%");
	m_pEdtOpacity->SetInt(100);
	m_ctlOpacity.SetBackColor(pSkinMgr->m_clrDlgBg.ToCOLORREF());
	m_ctlOpacity.m_bOpacityMode = TRUE;
	m_ctlOpacity.SetBgClr(RGB(0, 0, 0));
	m_ctlOpacity.SetRange(0, 100);
	m_ctlOpacity.SetPos(100);
	

	
	m_cmbFont.CreateFromArea(IDC_WM_CB_FONTNAME, IDC_STATIC_FONTCOMBO, this);
	m_cmbFontSize.CreateFromArea(IDC_WM_CB_FONTSIZE, IDC_STATIC_FONTSIZECOMBO, this);
	m_cmbUnits.CreateFromArea(IDC_CM_CB_VUINT, IDC_STATIC_UNITCOMBO2, this);
	m_cmbTempl.CreateFromArea(IDC_COMBO_SETTEINGS, IDC_STATIC_SETTING_TEMPL_AREA, this);
	

	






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
	

	CAmdEdt_ImgBtn* arrBtns2[4] = { &m_btnTopImg, &m_btnLeftImg, &m_btnBottomImg, &m_btnRightImg };
	for (int i = 0; i < sizeof(arrBtns2) / sizeof(CAmdEdt_ImgBtn*); i++) {
		arrBtns2[i]->SetStaticStyle();
		arrBtns2[i]->SetRound(FALSE);

		arrBtns2[i]->SetColors(clrBg, clrBg, clrBg);
		arrBtns2[i]->SetBgClr(clrBg);		
		arrBtns2[i]->SetBorderStyle(0, 0);	
		arrBtns2[i]->SetImgs(m_lsMarginIcons[i], NULL, NULL, NULL);
	}

	CAmdEdt_Edit* arrEdits[4] = { &m_edtTopMargin, &m_edtBottomMargin, &m_edtLeftMargin,&m_edtRightMargin };
	for (int i = 0; i < sizeof(arrEdits) / sizeof(CAmdEdt_Edit*); i++) {
	
		arrEdits[i]->SetVCenterText(FALSE);
		arrEdits[i]->SetHCenterText(FALSE);
	}

	CAmdEdt_ImgBtn* arrUpDowns[8] = { &m_btnTopUp,&m_btnTopDown,&m_btnBottomUp, &m_btnBottomDown,
	&m_btnLeftUp,&m_btnLeftDown,&m_btnRightUp,&m_btnRightDown };
	for (int i = 0; i < sizeof(arrUpDowns) / sizeof(CAmdEdt_ImgBtn*); i++) {
		BOOL bUp = (i == 0 || i == 2 || i == 4 || i == 6);
		
		
		
		IPDF_DIBitmap* pBmp = bUp ? CSkinMgr::Get()->GetDlgEditUpArrowIcon() : CSkinMgr::Get()->GetDlgEditDownArrowIcon();
		arrUpDowns[i]->SetImgs(pBmp, NULL, NULL);
		arrUpDowns[i]->SetColors(RGB(255, 255, 255), RGB(216, 216, 216), RGB(192, 192, 192));
	}

	
	
	
	CAmdEdt_ImgBtn* pHideMargin[8] = { &m_btnTopUp, &m_btnTopDown, &m_btnBottomUp, &m_btnBottomDown,
		&m_btnLeftUp, &m_btnLeftDown, &m_btnRightUp, &m_btnRightDown };
	for (int i = 0; i < sizeof(pHideMargin) / sizeof(CAmdEdt_ImgBtn*); i++) {
		pHideMargin[i]->ShowWindow(SW_HIDE);
	}
	
	
	for (int i = 0; i < 4; i++) {
		arrEdits[i]->SetParentDrawnBorder();
	}
	{
		CAmdEdt_Edit* pTexts[4] = { &m_edtPrefix, &m_edtStartAt, &m_edtSuffix, &m_edtPreview };
		for (int i = 0; i < 4; i++) {
			pTexts[i]->SetParentDrawnBorder();
		}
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
	_stprintf(tchProfileFile, _T("%s\\%s"), sAppDataPath, BATES_NUMBERING);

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
	GetDlgItem(IDC_BUTTON_DELETE)->EnableWindow(FALSE);


	
	GetDlgItem(IDC_STATIC_VIEWAREA)->ShowWindow(SW_HIDE);



	CRect rcTool;
	GetDlgItem(IDC_STATIC_TOOLBAR)->GetWindowRect(&rcTool);
	ScreenToClient(&rcTool);
	m_pSelPagePane = new CAmdEdt_SelectPagePane(this);
	m_pSelPagePane->SetBgClr(pSkinMgr->m_clrDlgBg);
	m_pSelPagePane->Init(this, m_pDesigner->GetDocument()->GetPageCount(), m_iCurPage);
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
	
	m_pDesigner->SetTextMargins(PAGEART_ELEMENT_TYPE_BATES, 0.f, 0.f, 0.f, 0.f);
	
	

	m_PreView.SubclassWindow(GetDlgItem(IDC_STATIC_BATESPREV)->GetSafeHwnd());
	m_PreView.SetCurPageView(m_iCurPage);
	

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

	UINT uStcs2[8] = { IDC_STATIC_HEADER, IDC_STATIC_FOOTER,
		IDC_STATIC_PREFIX,IDC_STATIC_STARTAT,IDC_STATIC_SUFFIX,IDC_STATIC_PREVIEW,
	IDC_STATIC_OPACITY, IDC_STATIC_UNIT };
	n = sizeof(uStcs2) / sizeof(UINT);
	for (int i = 0; i < n; i++) {
		GetDlgItem(uStcs2[i])->ShowWindow(SW_HIDE);
	}
}
void CBatesDlg::SetFont(BOOL bDefualt)
{
	int charset = 0;
	float font_size = 11.f;
	int bUnderline = 0;
	IPDF_Font* pFont = NULL;
	if (!bDefualt) {
		pFont = m_pDesigner->GetFontInfo(PAGEART_ELEMENT_TYPE_BATES, &font_size, &charset, &bUnderline);
	}
	IPDF_Font* pNewFont = pFont;
	CString csFont = L"Arial";
	if (NULL == pFont) {
		if (m_pDesigner->GetDocument()) {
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
	}

	CAmdEdt_DropItem* pItem = m_cmbFontSize.GetCurSel();
	float font_size_new = 16.f;
	if (pItem) {
		font_size_new = m_cmbFontSize.GetItemData(pItem);
	}
	if (pFont != pNewFont && font_size_new != font_size) {
		m_pDesigner->SetFontInfo(PAGEART_ELEMENT_TYPE_BATES, pNewFont, csFont, font_size_new, charset, 0);
	}
}
BOOL CBatesDlg::PreTranslateMessage(MSG* pMsg)
{
	m_TipCtrl.RelayEvent(pMsg);
	if (WM_SYSKEYDOWN == pMsg->message && pMsg->wParam == VK_MENU) {
		return TRUE;
	}
	return CDialogEx::PreTranslateMessage(pMsg);
}
void CBatesDlg::InitUIData()
{


	float font_size = 11.f;
	int charset = 0;
	int underline = 0;
	int iMatch = -1;
	iAmdEdt_FontMapper* pFontMapper = theApp.GetFontMapper();
	int nFonts = pFontMapper->GetFontCount();


	IPDF_Font* pFont = m_pDesigner->GetFontInfo(PAGEART_ELEMENT_TYPE_BATES,
		&font_size, &charset, &underline);
	CString csFontName;
	if (NULL == pFont) {
		csFontName = m_pDesigner->GetFontName(PAGEART_ELEMENT_TYPE_BATES);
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
					m_pDesigner->SetFontInfo(PAGEART_ELEMENT_TYPE_BATES, pFont, csFont, font_size, charset, underline);
					csFontName = csFont;
				}
			}

		}
		else {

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
				m_pDesigner->SetFontInfo(PAGEART_ELEMENT_TYPE_BATES, pFont, csFont, font_size, charset, underline);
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
				m_pDesigner->SetFontInfo(PAGEART_ELEMENT_TYPE_BATES, pFont, csFontName, font_size, charset, underline);
			}

		}
	}
	else {
		csFontName = m_pDesigner->GetFontName(PAGEART_ELEMENT_TYPE_BATES);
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

	m_clrText = m_pDesigner->GetColor(PAGEART_ELEMENT_TYPE_BATES);
	
	m_btnSelColor.SetColor(m_clrText);

	float top = 0.f; float bottom = 0.f; float left = 0.f; float right = 0.f;
	m_pDesigner->GetTextMargins(PAGEART_ELEMENT_TYPE_BATES,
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

	int nDigital = m_pDesigner->GetBatesNumberingDigits();
	BOOL bNullDig = FALSE;
	if (nDigital <= 0) {
		nDigital = 4;
		bNullDig = TRUE;
	}
	CString csPrefix = m_pDesigner->GetBatesNumberingPrefix();
	CString csSuffix = m_pDesigner->GetBatesNumberingSuffix();
	long long lStart = m_pDesigner->GetBatesNumberingStartNumber();

	CString csStart;
	csStart.Format(L"%d", lStart);
	int nLen = csStart.GetLength();
	if (nLen < 4) {
		int n = 4 - nLen;
		CString cs = L"0";
		for (int i = 0; i < n; i++) {
			CString cs2 = csStart;
			csStart = cs + cs2;
		}
	}
	if (csPrefix.IsEmpty() && csSuffix.IsEmpty() && bNullDig) {

	}
	m_edtPrefix.SetWindowText(csPrefix);
	m_edtStartAt.SetWindowText(csStart);
	m_edtSuffix.SetWindowText(csSuffix);
	m_edtPreview.SetWindowText(csPrefix + csStart + csSuffix);

	m_pDesigner->SetBatesNumberingFormat(nDigital, lStart, csPrefix, csSuffix);

	float scale = 1.f;
	float rotate = 1.f;
	float op = 1.f;
	m_pDesigner->GetBasicSettings(PAGEART_ELEMENT_TYPE_BATES, &scale, &rotate, &op);
	m_ctlOpacity.SetPos(int(op*100.f + 0.5));
	m_btnTL.SetBtnCheck(TRUE);

}
CString CBatesDlg::GetBatesFormatString()
{
	__int64 nStartAt = 1;
	CString csStartAt;
	m_edtStartAt.GetWindowText(csStartAt);
	nStartAt = _wtoi64(csStartAt);
	CString csPrefix;
	m_edtPrefix.GetWindowText(csPrefix);
	CString csSuffix;
	m_edtSuffix.GetWindowText(csSuffix);
	int nDigits = csStartAt.GetLength();
	if (nDigits < 4) {
		nDigits = 4;
	}
	CString csFormat;

	csFormat.Format(_T("<<Bates Number#%d#%I64d#%s#%s>>"),
		nDigits,
		nStartAt,
		LPCWSTR(csPrefix),
		LPCWSTR(csSuffix)
		);
	
	csFormat.TrimRight(_T("##>>"));
	if (csFormat.Right(2) != _T(">>")){
		csFormat += _T(">>");
	}
	return csFormat;
}

void CBatesDlg::SetBatesToDesigner()
{
	CString csBatesFormat = GetBatesFormatString();
	m_pDesigner->SetHeaderText(PAGEART_ELEMENT_TYPE_BATES,
		m_bHeaderLeft ? csBatesFormat : L"",
		m_bHeaderCenter ? csBatesFormat : L"",
		m_bHeaderRight ? csBatesFormat : L"");
	m_pDesigner->SetFooterText(PAGEART_ELEMENT_TYPE_BATES,
		m_bFooterLeft ? csBatesFormat : L"",
		m_bFooterCenter ? csBatesFormat : L"",
		m_bFooterRight ? csBatesFormat : L"");
}
static void _SplitBatesFormat(const CString& csFormat,
	CString& csDigitals, CString& csStartNum,
	CString& csPrevFix, CString& csSuffix) {
	if (!csFormat.IsEmpty()) {
		CString csFlag = L"Bates Number#";
		int nPos = csFormat.Find(csFlag);
		if (nPos >= 0) {
			CString csBates = csFormat.Right(csFormat.GetLength() - nPos - csFlag.GetLength());
			nPos = csBates.Find(L"#");
			if (nPos >= 0) {
				csDigitals = csBates.Left(nPos);
				CString csDigit = csBates.Right(csBates.GetLength() - nPos - 1);
				nPos = csDigit.Find(L"#");
				if (nPos >= 0) {
					csStartNum = csDigit.Left(nPos);
					CString csStart = csDigit.Right(csDigit.GetLength() - nPos - 1);
					nPos = csStart.Find(L"#");
					if (nPos >= 0) {
						csPrevFix = csStart.Left(nPos);
						CString cs2 = csStart.Right(csStart.GetLength() - nPos - 1);
						int nPos2 = cs2.Find(L'>>');
						if (nPos2 > 0) {
							csSuffix = cs2.Left(nPos2);
						}
						else {
							csSuffix = cs2;
						}

					}

				}
			}
		}
	}
}
void CBatesDlg::InitUIBatesInfo()
{
	CString csPrev = L"";
	CString csSuffix = L"";
	CString csDig = L"";
	CString csNum = L"";
	CString csHL = m_pDesigner->GetHeaderText_Left(PAGEART_ELEMENT_TYPE_BATES);
	if (!csHL.IsEmpty()) {
		_SplitBatesFormat(csHL, csDig, csNum, csPrev, csSuffix);
		m_btnTL.SetBtnCheck(TRUE);
		m_bHeaderLeft = TRUE;
	}
	else {
		m_btnTL.SetBtnCheck(FALSE);
		m_bHeaderLeft = FALSE;
	}
	CString csHC = m_pDesigner->GetHeaderText_Center(PAGEART_ELEMENT_TYPE_BATES);
	if (!csHC.IsEmpty()) {
		if (csPrev.IsEmpty() && csSuffix.IsEmpty()) {
			_SplitBatesFormat(csHC, csDig, csNum, csPrev, csSuffix);
		}
		m_btnTC.SetBtnCheck(TRUE);
		m_bHeaderCenter = TRUE;
	}
	else {
		m_btnTC.SetBtnCheck(FALSE);
		m_bHeaderCenter = FALSE;
	}
	CString csHR = m_pDesigner->GetHeaderText_Right(PAGEART_ELEMENT_TYPE_BATES);
	if (!csHR.IsEmpty()) {
		if (csPrev.IsEmpty() && csSuffix.IsEmpty()) {
			_SplitBatesFormat(csHR, csDig, csNum, csPrev, csSuffix);	
		}
		m_btnTR.SetBtnCheck(TRUE);
		m_bHeaderRight = TRUE;
	}
	else {
		m_btnTR.SetBtnCheck(FALSE);
		m_bHeaderRight = FALSE;
	}
	CString csFL = m_pDesigner->GetFooterText_Left(PAGEART_ELEMENT_TYPE_BATES);
	if (!csFL.IsEmpty()) {
		if (csPrev.IsEmpty() && csSuffix.IsEmpty()) {
			_SplitBatesFormat(csFL, csDig, csNum, csPrev, csSuffix);
			
		}
		m_btnBL.SetBtnCheck(TRUE);
		m_bFooterLeft = TRUE;
	}
	else {
		m_btnBL.SetBtnCheck(FALSE);
		m_bFooterLeft = FALSE;
	}
	CString csFC = m_pDesigner->GetFooterText_Center(PAGEART_ELEMENT_TYPE_BATES);
	if (!csFC.IsEmpty()) {
		if (csPrev.IsEmpty() && csSuffix.IsEmpty()) {
			_SplitBatesFormat(csFC, csDig, csNum, csPrev, csSuffix);
			
		}
		m_btnBC.SetBtnCheck(TRUE);
		m_bFooterCenter = TRUE;
	}
	else {
		m_btnBC.SetBtnCheck(FALSE);
		m_bFooterCenter = FALSE;
	}
	CString csFR = m_pDesigner->GetFooterText_Right(PAGEART_ELEMENT_TYPE_BATES);
	if (!csFR.IsEmpty()) {
		if (csPrev.IsEmpty() && csSuffix.IsEmpty()) {
			_SplitBatesFormat(csFR, csDig, csNum, csPrev, csSuffix);
			
		}
		m_btnBR.SetBtnCheck(TRUE);
		m_bFooterRight = TRUE;
	}
	else {
		m_btnBR.SetBtnCheck(FALSE);
		m_bFooterRight = FALSE;
	}
	if (!csPrev.IsEmpty()) {
		CString cs;
		GetDlgItemText(IDC_EDIT_PREFIX, cs);
		if (cs.IsEmpty()) {
			SetDlgItemText(IDC_EDIT_PREFIX, csPrev);
		}
		
	}
	if (!csSuffix.IsEmpty()) {
		CString cs;
		GetDlgItemText(IDC_EDIT_SUFFIX, cs);
		if (cs.IsEmpty()) {
			SetDlgItemText(IDC_EDIT_SUFFIX, csSuffix);
		}
		
	}
	
	
	
	int nDig = 4;
	if (!csDig.IsEmpty()) {
		nDig = _wtoi(csDig);
	}
	int nStart = 1;
	if (!csNum.IsEmpty()) {
		nStart = _wtoi(csNum);
	}
	CString csN;
	csN.Format(L"%d", nStart);
	int n = csN.GetLength();
	if (n < nDig) {
		for (int i = 0; i < (nDig - n); i++) {
			csN = L"0" + csN;
		}
	}
	SetDlgItemText(IDC_EDIT_STARTAT, csN);
	SetDlgItemText(IDC_EDIT_PREVIEW, csPrev+csN+ csSuffix);
	
	m_pDesigner->SetBatesNumberingFormat(nDig, nStart, csPrev, csSuffix);
}
BOOL CBatesDlg::OnInitDialog()
{
	







	
	
	if (m_pDesigner) {
		m_pDesigner->SetPreviewMode(TRUE);
	}
	BOOL bExistBates = FALSE;
	int nPages = m_pDesigner->GetDocument()->GetPageCount();
	for (int i = 0; i < nPages; i++) {
		if (m_pDesigner->IsExistBates(i, TRUE)) {
			bExistBates = TRUE;
			break;
		}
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
	
	

	SYSTEMTIME tm;
	GetLocalTime(&tm);
	m_pDesigner->SetCurDate(tm.wYear, tm.wMonth, tm.wDay);

	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));
	
	if (!bExistBates) {
		SetBatesToDesigner();
	}
	else {
		InitUIBatesInfo();
	}
	
	m_bInitdone = TRUE;
	m_PreView.UpdateView();


	
	HDC hdc = GetDC()->GetSafeHdc();
	int nCurrentDPI_X = GetDeviceCaps(hdc, LOGPIXELSX);
	int nCurrentDPI_Y = GetDeviceCaps(hdc, LOGPIXELSY);
	ReleaseDC(GetDC());
	m_dScaleX = (double)nCurrentDPI_X / 96.0;
	m_dScaleY = (double)nCurrentDPI_Y / 96.0;
	UpdateScrollBar();

	return TRUE;
}

void CBatesDlg::UpdateScrollBar()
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

void CBatesDlg::ScrollContent(int nDelta)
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


void CBatesDlg::OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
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
BOOL CBatesDlg::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{
	ScrollContent(zDelta);
	return CDialogEx::OnMouseWheel(nFlags, zDelta, pt);
}


void CBatesDlg::OnOK()
{
	CDialogEx::OnOK();
}
void CBatesDlg::OnCancel()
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
void CBatesDlg::OnDestroy()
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
	if (m_pEdtOpacity) {
		m_pEdtOpacity->DestroyWindow();
		delete m_pEdtOpacity;
		m_pEdtOpacity = NULL;
	}
	_FreePDFIcons(m_lsTemplIcons);
	_FreePDFIcons(m_lsLayoutIcons);
	_FreePDFIcons(m_lsMarginIcons);
	CDialogEx::OnDestroy();
}
void CBatesDlg::OnSelChangeSetting()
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
			m_pDesigner->SetBackgroundOrTextColor(PAGEART_ELEMENT_TYPE_BATES, m_clrText);

			SetFont();
			
			int op = pRoot->GetAttrInt("Opacity");
			m_ctlOpacity.SetPos(op);
		
		
		
			

			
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
			
			m_bHeaderLeft = pRoot->GetAttrInt("HeaderLeft");
			m_bHeaderCenter = pRoot->GetAttrInt("HeaderCenter");
			m_bHeaderRight = pRoot->GetAttrInt("HeaderRight");
			m_bFooterLeft = pRoot->GetAttrInt("FooterLeft");
			m_bFooterCenter = pRoot->GetAttrInt("FooterCenter");
			m_bFooterRight = pRoot->GetAttrInt("FooterRight");
			
			

			
			top = _ChangUnit(top, IDS_UNIT_INCHES, m_nUnit);
			bottom = _ChangUnit(bottom, IDS_UNIT_INCHES, m_nUnit);
			left = _ChangUnit(left, IDS_UNIT_INCHES, m_nUnit);
			right = _ChangUnit(right, IDS_UNIT_INCHES, m_nUnit);
			top *= 72.f;
			bottom *= 72.f;
			left *= 72.f;
			right *= 72.f;
			m_pDesigner->SetTextMargins(PAGEART_ELEMENT_TYPE_BATES,
				left, right, top, bottom);

			
			CString csPrefix = pRoot->GetAttrValue("Prefix");
			CString csSuffix = pRoot->GetAttrValue("Suffix");
			CString csStartAt = pRoot->GetAttrValue("StartAt");
			m_edtPrefix.SetWindowText(csPrefix);
			m_edtStartAt.SetWindowText(csStartAt);
			m_edtSuffix.SetWindowText(csSuffix);

			int nLen = csStartAt.GetLength();
			if (nLen < 4) {
				nLen = 4;
			}
			__int64 start = _wtoi64(csStartAt);
			m_pDesigner->SetBatesNumberingFormat(nLen, start, csPrefix, csSuffix);

			
			CString csBatesFormat = GetBatesFormatString();
			m_pDesigner->SetHeaderText(PAGEART_ELEMENT_TYPE_BATES,
				m_bHeaderLeft ? csBatesFormat : L"", 
				m_bHeaderCenter ? csBatesFormat : L"", 
				m_bHeaderRight ? csBatesFormat : L"");
			m_pDesigner->SetFooterText(PAGEART_ELEMENT_TYPE_BATES,
				m_bFooterLeft ? csBatesFormat : L"", 
				m_bFooterCenter ? csBatesFormat : L"", 
				m_bFooterRight ? csBatesFormat : L"");
		
			
			

			m_iStart = pRoot->GetAttrInt("Start");
			m_iEnd = pRoot->GetAttrInt("End");
			m_bEven = pRoot->GetAttrInt("Even");
			m_bOdd = pRoot->GetAttrInt("Odd");
			m_pDesigner->SetPageRange(PAGEART_ELEMENT_TYPE_BATES,
				m_iStart, m_iEnd, m_bOdd, m_bEven);
			

			pRoot->Release();

			m_PreView.UpdateView();
			 
		}
		delete[] pBuf;
	}
}
void CBatesDlg::OnDeleteSet()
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
void CBatesDlg::OnSaveSet()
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
	CAmdEdt_DropItem* pAddItem = NULL;
	int err = m_cmbTempl.FindString(-1, sSaveName);
	if (err == CB_ERR) {
		pAddItem = m_cmbTempl.AddString(sSaveName);
	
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
	_stprintf(tchProfileFile, _T("%s\\%s"), sAppDataPath, BATES_NUMBERING);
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


	
	iAmd_XmlElement* pRoot = PDSDK_NewXmlElement("BatesNumber", "BatesNumber");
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
		pRoot->SetAttrValueInt("Opacity", m_ctlOpacity.GetPos());

		
		CString csPrefix; 
		GetDlgItemText(IDC_EDIT_PREFIX, csPrefix);
		pRoot->SetAttrValueUnicode("Prefix", csPrefix);
		CString csSuffix; 
		GetDlgItemText(IDC_EDIT_SUFFIX, csSuffix);
		pRoot->SetAttrValueUnicode("Suffix", csSuffix);
		CString csStartAt; 
		GetDlgItemText(IDC_EDIT_STARTAT, csStartAt);
		pRoot->SetAttrValueUnicode("StartAt", csStartAt);

		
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


		
		 pRoot->SetAttrValueInt("HeaderLeft", m_bHeaderLeft);
		 pRoot->SetAttrValueInt("HeaderCenter", m_bHeaderCenter);
		 pRoot->SetAttrValueInt("HeaderRight", m_bHeaderRight);
		 pRoot->SetAttrValueInt("FooterLeft", m_bFooterLeft);
		 pRoot->SetAttrValueInt("FooterCenter", m_bFooterCenter);
		 pRoot->SetAttrValueInt("FooterRight", m_bFooterRight);

		 

		
		CString csLT = m_pDesigner->GetHeaderText_Left(PAGEART_ELEMENT_TYPE_BATES);
		CString csTC = m_pDesigner->GetHeaderText_Center(PAGEART_ELEMENT_TYPE_BATES);
		CString csRT = m_pDesigner->GetHeaderText_Right(PAGEART_ELEMENT_TYPE_BATES);
		CString csLB = m_pDesigner->GetFooterText_Left(PAGEART_ELEMENT_TYPE_BATES);
		CString csBC = m_pDesigner->GetFooterText_Center(PAGEART_ELEMENT_TYPE_BATES);
		CString csRB = m_pDesigner->GetFooterText_Right(PAGEART_ELEMENT_TYPE_BATES);
		if (m_bHeaderLeft) {
			pRoot->SetAttrValueUnicode("Header_Left", csLT);
		}
		if (m_bHeaderCenter) {
			pRoot->SetAttrValueUnicode("Header_Center", csTC);
		}
		if (m_bHeaderRight) {
			pRoot->SetAttrValueUnicode("Header_Right", csRT);
		}
		
		if (m_bFooterLeft) {
			pRoot->SetAttrValueUnicode("Footer_Left", csLB);
		}
		
		if (m_bFooterCenter) {
			pRoot->SetAttrValueUnicode("Footer_Center", csBC);
		}
		
		if (m_bFooterRight) {
			pRoot->SetAttrValueUnicode("Footer_Right", csRB);
		}
		

		
		pRoot->SetAttrValueInt("StartPage", m_iStartPage);
		
		int start_page = -1;
		int end_page = -1;
		int bOddPagesOnly = 0;
		int bEvenPagesOnly = 0;
		m_pDesigner->GetPageRange(PAGEART_ELEMENT_TYPE_BATES,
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

	if (NULL == pAddItem) {
		pAddItem = m_cmbTempl.GetItem(err);
		if (NULL == pAddItem) {
			return;
		}
		m_cmbTempl.SetWindowText(pAddItem->GetText());
	}
	DWORD_PTR pData = m_cmbTempl.GetItemData(pAddItem);
	CString* pStr = (CString*)pData;
	if (NULL != pStr) {
		delete pStr;
		pStr = NULL;
	}
	m_cmbTempl.SetItemData(pAddItem, (DWORD_PTR)new CString(tchProfileFile));
	m_cmbTempl.SetCurSel(pAddItem);
}

void CBatesDlg::OnBtnMultiple() {
	CMultiplDlg dlg;
	dlg.m_csOp = m_bUpdate ? "update-bates" : "add-bates";
	dlg.m_nBatchType = TYPE_BATCH_BATES;
	dlg.SetPageDesigner(m_pDesigner);
	dlg.DoModal();
}
void CBatesDlg::OnSelChangeFont()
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
	IPDF_Font* pFont = m_pDesigner->GetFontInfo(PAGEART_ELEMENT_TYPE_BATES,
		&font_size, &charset, &underline);

	IPDF_Font* pNewFont = theApp.GetFontMapper()->AddFontToPDF(m_pDesigner->GetDocument(), iFont);
	m_pDesigner->SetFontInfo(PAGEART_ELEMENT_TYPE_BATES,
		pNewFont, csFace, font_size, charset, underline);
	m_PreView.m_bRemoveLast = TRUE;
	m_PreView.UpdateView();
}
void CBatesDlg::OnEditChange_FontSize()
{
	
	 
}
void CBatesDlg::OnDeltaposFontSize(NMHDR* pNMHDR, LRESULT* pResult)
{
	
	 
}
void CBatesDlg::OnBtnColor()
{
	CRect rc;
	m_btnSelColor.GetWindowRect(&rc);

	CAmdEdt_ColorPanel panel(this, rc, FALSE);
	panel.m_pCancelModeWnd = this;
	if (IDOK == panel.DoModal()) {
		m_pDesigner->SetBackgroundOrTextColor(PAGEART_ELEMENT_TYPE_BATES, panel.m_color);
		m_clrText = panel.m_color;
		m_PreView.UpdateView();
		m_btnSelColor.SetColor(m_clrText);
	}
}
void CBatesDlg::OnBtnBold() {}
void CBatesDlg::OnBtnItalic() {}

void CBatesDlg::OnEditChange_PosTop()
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
	float left_margin = 0; float right_margin = 0; float top_margin = 0; float bottom_margin = 0;
	m_pDesigner->GetTextMargins(PAGEART_ELEMENT_TYPE_BATES,
		&left_margin, &right_margin, &top_margin, &bottom_margin);

	top *= 72.f;
	m_pDesigner->SetTextMargins(PAGEART_ELEMENT_TYPE_BATES,
		left_margin, right_margin, top, bottom_margin);


	m_PreView.SetTopMargin(left_margin, right_margin, top);

	m_PreView.UpdateView(FALSE);
	
}
void CBatesDlg::OnDeltaposPosTop(NMHDR* pNMHDR, LRESULT* pResult)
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
	m_pDesigner->GetTextMargins(PAGEART_ELEMENT_TYPE_BATES,
		&left_margin, &right_margin, &top_margin, &bottom_margin);


	m_pDesigner->SetTextMargins(PAGEART_ELEMENT_TYPE_BATES,
		left_margin, right_margin, top, bottom_margin);

	m_PreView.SetTopMargin(left_margin, right_margin, top);
	m_PreView.UpdateView();
	
}
void CBatesDlg::OnEditChange_PosBottom()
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
	bottom *= 72.f;
	bottom = _ChangUnit(bottom, IDS_UNIT_INCHES, m_nUnit);
	float left_margin = 0; float right_margin = 0; float top_margin = 0; float bottom_margin = 0;
	m_pDesigner->GetTextMargins(PAGEART_ELEMENT_TYPE_BATES,
		&left_margin, &right_margin, &top_margin, &bottom_margin);


	m_pDesigner->SetTextMargins(PAGEART_ELEMENT_TYPE_BATES,
		left_margin, right_margin, top_margin, bottom);

	m_PreView.UpdateView();
	 
}
void CBatesDlg::OnDeltaposPosBottom(NMHDR* pNMHDR, LRESULT* pResult)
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
	m_pDesigner->GetTextMargins(PAGEART_ELEMENT_TYPE_BATES,
		&left_margin, &right_margin, &top_margin, &bottom_margin);


	m_pDesigner->SetTextMargins(PAGEART_ELEMENT_TYPE_BATES,
		left_margin, right_margin, top_margin, bottom);

	m_PreView.UpdateView();
	 
}
void CBatesDlg::OnEditChange_PosLeft()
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
	m_pDesigner->GetTextMargins(PAGEART_ELEMENT_TYPE_BATES,
		&left_margin, &right_margin, &top_margin, &bottom_margin);


	m_pDesigner->SetTextMargins(PAGEART_ELEMENT_TYPE_BATES,
		left, right_margin, top_margin, bottom_margin);

	
	m_PreView.UpdateView();
	 
}
void CBatesDlg::OnDeltaposPosLeft(NMHDR* pNMHDR, LRESULT* pResult)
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
	m_pDesigner->GetTextMargins(PAGEART_ELEMENT_TYPE_BATES,
		&left_margin, &right_margin, &top_margin, &bottom_margin);


	m_pDesigner->SetTextMargins(PAGEART_ELEMENT_TYPE_BATES,
		left, right_margin, top_margin, bottom_margin);

	
	m_PreView.UpdateView();
	 
}
void CBatesDlg::OnEditChange_PosRight()
{
	if (!m_bInitdone)	return;
	CString cs;
	float right = _wtof(cs);
	if (right < 0) {
		right = 0;
		cs.Format(L"%d", 0);
		m_edtRightMargin.SetWindowText(cs);
	}
	right = _ChangUnit(right, IDS_UNIT_INCHES, m_nUnit);
	right *= 72.f;
	float left_margin = 0; float right_margin = 0; float top_margin = 0; float bottom_margin = 0;
	m_pDesigner->GetTextMargins(PAGEART_ELEMENT_TYPE_BATES,
		&left_margin, &right_margin, &top_margin, &bottom_margin);

	m_pDesigner->SetTextMargins(PAGEART_ELEMENT_TYPE_BATES,
		left_margin, right, top_margin, bottom_margin);

	
	m_PreView.UpdateView();
	 
}
void CBatesDlg::OnDeltaposPosRight(NMHDR* pNMHDR, LRESULT* pResult)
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
	m_pDesigner->GetTextMargins(PAGEART_ELEMENT_TYPE_BATES,
		&left_margin, &right_margin, &top_margin, &bottom_margin);

	m_pDesigner->SetTextMargins(PAGEART_ELEMENT_TYPE_BATES,
		left_margin, right, top_margin, bottom_margin);


	m_PreView.UpdateView();
	 
}

void CBatesDlg::OnSelChangeUnit()
{
	int nOldUnit = m_nUnit;

	CAmdEdt_DropItem* pItem = m_cmbUnits.GetCurSel();
	m_nUnit = m_cmbUnits.GetItemData(pItem);
	if (m_nUnit != nOldUnit) {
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

void CBatesDlg::OnEditChange_Prefix()
{
	if (!m_bInitdone) return;
	CString csPrfix;
	m_edtPrefix.GetWindowText(csPrfix);
	CString csSuffix;
	m_edtSuffix.GetWindowText(csSuffix);
	CString csStart;
	m_edtStartAt.GetWindowText(csStart);
	m_edtPreview.SetWindowText(csPrfix + csStart + csSuffix);
	int nDigits = csStart.GetLength();
	if (nDigits < 4) {
		nDigits = 4;
	}
	SetBatesToDesigner();
	long long iStart = _wtoi64(csStart);
	m_pDesigner->SetBatesNumberingFormat(nDigits, iStart, csPrfix, csSuffix);
	m_PreView.m_bRemoveLast = TRUE;
	m_PreView.UpdateView();
}
void CBatesDlg::OnEditChange_StartAt()
{
	if (!m_bInitdone) return;
	CString csPrfix;
	m_edtPrefix.GetWindowText(csPrfix);
	CString csSuffix;
	m_edtSuffix.GetWindowText(csSuffix);
	CString csStart;
	m_edtStartAt.GetWindowText(csStart);
	m_edtPreview.SetWindowText(csPrfix + csStart + csSuffix);
	int nDigits = csStart.GetLength();
	if (nDigits < 4) {
		nDigits = 4;
	}
	SetBatesToDesigner();
	long long iStart = _wtoi64(csStart);
	m_pDesigner->SetBatesNumberingFormat(nDigits, iStart, csPrfix, csSuffix);
	m_PreView.m_bRemoveLast = TRUE;
	m_PreView.UpdateView();
}
void CBatesDlg::OnEditChange_Suffix()
{
	if (!m_bInitdone) return;
	CString csPrfix;
	m_edtPrefix.GetWindowText(csPrfix);
	CString csSuffix;
	m_edtSuffix.GetWindowText(csSuffix);
	CString csStart;
	m_edtStartAt.GetWindowText(csStart);
	m_edtPreview.SetWindowText(csPrfix + csStart + csSuffix);
	int nDigits = csStart.GetLength();
	if (nDigits < 4) {
		nDigits = 4;
	}
	SetBatesToDesigner();
	long long iStart = _wtoi64(csStart);
	m_pDesigner->SetBatesNumberingFormat(nDigits, iStart, csPrfix, csSuffix);
	m_PreView.m_bRemoveLast = TRUE;
	m_PreView.UpdateView();
}


void CBatesDlg::OnReleasedcaptureSdOpacity(NMHDR* pNMHDR, LRESULT* pResult)
{
	int op = m_ctlOpacity.GetPos();





	m_pEdtOpacity->SetInt(op);
	float fDocValue = op / 100.0f;
	
	float scale = 0; float rotate = 0; float opacity = 0;
	m_pDesigner->GetBasicSettings(PAGEART_ELEMENT_TYPE_BATES, &scale, &rotate, &opacity);
	if (fDocValue == opacity) {
		return;
	}
	SetBatesToDesigner();
	m_pDesigner->SetBasicSettings(PAGEART_ELEMENT_TYPE_BATES, scale, rotate, fDocValue);


	m_PreView.m_bRemoveLast = TRUE;
	m_PreView.UpdateView();
	*pResult = -1;
}

void CBatesDlg::OnChangeEditOpacity()
{
	int op = m_pEdtOpacity->GetInt();
	m_ctlOpacity.SetPos(op);
	m_ctlOpacity.Invalidate();
	float fDocValue = op / 100.0f;

	float scale = 0; float rotate = 0; float opacity = 0;
	m_pDesigner->GetBasicSettings(PAGEART_ELEMENT_TYPE_BATES, &scale, &rotate, &opacity);
	if (fDocValue == opacity) {
		return;
	}
	SetBatesToDesigner();
	m_pDesigner->SetBasicSettings(PAGEART_ELEMENT_TYPE_BATES, scale, rotate, fDocValue);

	
	m_PreView.m_bRemoveLast = TRUE;
	m_PreView.UpdateView();
}

void CBatesDlg::OnCheckHL()
{
	m_bHeaderLeft = !m_bHeaderLeft;
	m_btnTL.SetBtnCheck(m_bHeaderLeft);
	CString csBatesFormat = GetBatesFormatString();
	m_pDesigner->SetHeaderText(PAGEART_ELEMENT_TYPE_BATES,
		m_bHeaderLeft ? csBatesFormat : L"",
		m_bHeaderCenter ? csBatesFormat : L"",
		m_bHeaderRight ? csBatesFormat : L"");
	m_pDesigner->SetFooterText(PAGEART_ELEMENT_TYPE_BATES,
		m_bFooterLeft ? csBatesFormat : L"",
		m_bFooterCenter ? csBatesFormat : L"",
		m_bFooterRight ? csBatesFormat : L"");
	m_PreView.m_bRemoveLast = TRUE;
	m_PreView.UpdateView();
}
void CBatesDlg::OnCheckHC()
{
	m_bHeaderCenter = !m_bHeaderCenter;
	m_btnTC.SetBtnCheck(m_bHeaderCenter);
	CString csBatesFormat = GetBatesFormatString();
	m_pDesigner->SetHeaderText(PAGEART_ELEMENT_TYPE_BATES,
		m_bHeaderLeft ? csBatesFormat : L"",
		m_bHeaderCenter ? csBatesFormat : L"",
		m_bHeaderRight ? csBatesFormat : L"");
	m_pDesigner->SetFooterText(PAGEART_ELEMENT_TYPE_BATES,
		m_bFooterLeft ? csBatesFormat : L"",
		m_bFooterCenter ? csBatesFormat : L"",
		m_bFooterRight ? csBatesFormat : L"");
	m_PreView.m_bRemoveLast = TRUE;
	m_PreView.UpdateView();
}
void CBatesDlg::OnCheckHR()
{
	m_bHeaderRight = !m_bHeaderRight;
	m_btnTR.SetBtnCheck(m_bHeaderRight);
	CString csBatesFormat = GetBatesFormatString();
	m_pDesigner->SetHeaderText(PAGEART_ELEMENT_TYPE_BATES,
		m_bHeaderLeft ? csBatesFormat : L"",
		m_bHeaderCenter ? csBatesFormat : L"",
		m_bHeaderRight ? csBatesFormat : L"");
	m_pDesigner->SetFooterText(PAGEART_ELEMENT_TYPE_BATES,
		m_bFooterLeft ? csBatesFormat : L"",
		m_bFooterCenter ? csBatesFormat : L"",
		m_bFooterRight ? csBatesFormat : L"");
	m_PreView.m_bRemoveLast = TRUE;
	m_PreView.UpdateView();
}
void CBatesDlg::OnCheckFL()
{
	m_bFooterLeft = !m_bFooterLeft;
	m_btnBL.SetBtnCheck(m_bFooterLeft);
	CString csBatesFormat = GetBatesFormatString();
	m_pDesigner->SetHeaderText(PAGEART_ELEMENT_TYPE_BATES,
		m_bHeaderLeft ? csBatesFormat : L"",
		m_bHeaderCenter ? csBatesFormat : L"",
		m_bHeaderRight ? csBatesFormat : L"");
	m_pDesigner->SetFooterText(PAGEART_ELEMENT_TYPE_BATES,
		m_bFooterLeft ? csBatesFormat : L"",
		m_bFooterCenter ? csBatesFormat : L"",
		m_bFooterRight ? csBatesFormat : L"");
	m_PreView.m_bRemoveLast = TRUE;
	m_PreView.UpdateView();
}
void CBatesDlg::OnCheckFC()
{
	m_bFooterCenter = !m_bFooterCenter;
	m_btnBC.SetBtnCheck(m_bFooterCenter);
	CString csBatesFormat = GetBatesFormatString();
	m_pDesigner->SetHeaderText(PAGEART_ELEMENT_TYPE_BATES,
		m_bHeaderLeft ? csBatesFormat : L"",
		m_bHeaderCenter ? csBatesFormat : L"",
		m_bHeaderRight ? csBatesFormat : L"");
	m_pDesigner->SetFooterText(PAGEART_ELEMENT_TYPE_BATES,
		m_bFooterLeft ? csBatesFormat : L"",
		m_bFooterCenter ? csBatesFormat : L"",
		m_bFooterRight ? csBatesFormat : L"");
	m_PreView.m_bRemoveLast = TRUE;
	m_PreView.UpdateView();
}
void CBatesDlg::OnCheckFR()
{
	m_bFooterRight = !m_bFooterRight;
	m_btnBR.SetBtnCheck(m_bFooterRight);
	CString csBatesFormat = GetBatesFormatString();
	m_pDesigner->SetHeaderText(PAGEART_ELEMENT_TYPE_BATES,
		m_bHeaderLeft ? csBatesFormat : L"",
		m_bHeaderCenter ? csBatesFormat : L"",
		m_bHeaderRight ? csBatesFormat : L"");
	m_pDesigner->SetFooterText(PAGEART_ELEMENT_TYPE_BATES,
		m_bFooterLeft ? csBatesFormat : L"",
		m_bFooterCenter ? csBatesFormat : L"",
		m_bFooterRight ? csBatesFormat : L"");
	m_PreView.m_bRemoveLast = TRUE;
	m_PreView.UpdateView();
}

HBRUSH CBatesDlg::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
{
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CRect rcClient;
	pWnd->GetClientRect(rcClient);
	if (nCtlColor == CTLCOLOR_STATIC) {
		
		pDC->FillSolidRect(rcClient, pSkinMgr->m_clrDlgBg.ToCOLORREF());
		
	}
	else if (nCtlColor == CTLCOLOR_EDIT) {
		
		
		pDC->SetTextColor(pSkinMgr->m_clrText91.ToCOLORREF());
		
		return CSkinMgr::Get()->ApplyDlgField(pDC, pWnd->IsWindowEnabled());
		
	}
	
		
	
	

	if (NULL == m_hBgBrush) {
		m_hBgBrush = ::CreateSolidBrush(pSkinMgr->m_clrDlgBg.ToCOLORREF());
	}
	return m_hBgBrush;
}
void CBatesDlg::OnBnClickedBtnTopUp()
{
	NM_UPDOWN nm;
	nm.iDelta = 1;
	OnDeltaposPosTop((NMHDR*)&nm, NULL);
}


void CBatesDlg::OnBnClickedBtnTopDwon()
{
	NM_UPDOWN nm;
	nm.iDelta = -1;
	OnDeltaposPosTop((NMHDR*)&nm, NULL);
}


void CBatesDlg::OnBnClickedBtnLeftUp()
{
	NM_UPDOWN nm;
	nm.iDelta = 1;
	OnDeltaposPosLeft((NMHDR*)&nm, NULL);
}


void CBatesDlg::OnBnClickedBtnLeftDwon()
{
	NM_UPDOWN nm;
	nm.iDelta = -1;
	OnDeltaposPosLeft((NMHDR*)&nm, NULL);
}


void CBatesDlg::OnBnClickedBtnBottomUp()
{
	NM_UPDOWN nm;
	nm.iDelta = 1;
	OnDeltaposPosBottom((NMHDR*)&nm, NULL);
}


void CBatesDlg::OnBnClickedBtnBottomDwon()
{
	NM_UPDOWN nm;
	nm.iDelta = -1;
	OnDeltaposPosBottom((NMHDR*)&nm, NULL);
}


void CBatesDlg::OnBnClickedBtnRightUp()
{
	NM_UPDOWN nm;
	nm.iDelta = 1;
	OnDeltaposPosRight((NMHDR*)&nm, NULL);
}


void CBatesDlg::OnBnClickedBtnRightDwon()
{
	NM_UPDOWN nm;
	nm.iDelta = -1;
	OnDeltaposPosRight((NMHDR*)&nm, NULL);
}


void CBatesDlg::OnBnClickedBtnTopleft()
{
	OnCheckHL();
}


void CBatesDlg::OnBnClickedBtnTopcenter()
{
	OnCheckHC();
}


void CBatesDlg::OnBnClickedBtnTopright()
{
	OnCheckHR();

}


void CBatesDlg::OnBnClickedBtnBottomleft()
{
	OnCheckFL();
}


void CBatesDlg::OnBnClickedBtnBottomcenter()
{
	OnCheckFC();
}


void CBatesDlg::OnBnClickedBtnBottomright()
{
	OnCheckFR();
}
