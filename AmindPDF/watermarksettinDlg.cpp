


#include "pch.h"
#include "AmindPDF.h"
#include "watermarksettinDlg.h"
#include "afxdialogex.h"
#include "Amd_Language.h"
#include "rightpanel/colorpanel.h"
#include "online/online.h"

#include "PasswordProtectionDlg.h"
#include "PagerangeDlg.h"
#include "WatrermarkApperanceDlg.h"
#include "SaveArtSettingDlg.h"
#include "WatermarkPositionDlg.h"
#include "PDSDK/include/ipdf_xml.h"
#include "AmdEdt_ProgresseCtrl.h"
#include "WatermarkExistDlg.h"
#include "Utilities.h"

#include "MultipleDlg.h"
#include "ui_style.h"
#include "SkinMgr/SkinMgr.h"
#include "widgets/editctrl.h"
#include "dlgs_prompt.h"

static int g_scales[9] = { 50, 70, 75,100, 125,150,200,300,500 };
static int g_ops[6] = { 0,10,25,50,75,100 };



CWatermarkPreview::CWatermarkPreview(IPDF_PageDesigner* pDesigner)
{
	m_pDesigner = pDesigner;
	m_iCurPage = -1;
	m_bUpdate = FALSE;
	m_pCurPage = NULL;
	m_bRemoveLast = FALSE;
	m_bDoNothing = FALSE;
	m_nArtType = PAGEART_ELEMENT_TYPE_WATERMARK;

	m_pTopMargins = NULL;
	m_pBottomMargins = NULL;
	m_nPreViewOffsetX = 0;
	m_nPreViewOffsetY = 0;
}

CWatermarkPreview::~CWatermarkPreview()
{

}
void CWatermarkPreview::SetCurPageView(int iPage)
{
	if (m_iCurPage == iPage) {
		return;
	}
	m_iCurPage = iPage;
	if (m_pCurPage) {
		m_pCurPage->Release();
		
	}

	m_pCurPage = m_pDesigner->GetDocument()->GetPage(m_iCurPage);
	m_pCurPage->ParseContent();
}
void CWatermarkPreview::SetTopMargin(float left, float right, float top)
{
	if (NULL == m_pTopMargins) {
		m_pTopMargins = new _HF_Margins;
		
	}
	m_pTopMargins->left = left;
	m_pTopMargins->right = right;
	m_pTopMargins->top = top;
	m_pTopMargins->bottom = 0;
}
void CWatermarkPreview::SetBottomMargin(float left, float right, float bottom)
{
	if (NULL == m_pBottomMargins) {
		m_pBottomMargins = new _HF_Margins;

	}
	m_pBottomMargins->left = left;
	m_pBottomMargins->right = right;
	m_pBottomMargins->top = 0;
	m_pBottomMargins->bottom = bottom;
}
BOOL CWatermarkPreview::IsSelPage()
{
	int start_page = -1;
	int end_page = -1;
	int bOddPagesOnly = 0;
	int bEvenPagesOnly = 0;
	m_pDesigner->GetPageRange(m_nArtType,
		&start_page, &end_page, &bOddPagesOnly, &bEvenPagesOnly);

	BOOL bInRange = FALSE;
	if ((start_page == -1 && end_page == -1)) {
		bInRange = TRUE;
	}
	else if ((m_iCurPage >= start_page && m_iCurPage <= end_page)) {
		bInRange = TRUE;
	}
	BOOL bAddMark = FALSE;
	if (bInRange) {
		BOOL bEven = ((m_iCurPage + 1) % 2) == 0;
		if (bOddPagesOnly&&bEvenPagesOnly) {
			bAddMark = TRUE;
		}
		else if (bEvenPagesOnly && bEven) {
			bAddMark = TRUE;
		}
		else if (bOddPagesOnly && !bEven) {
			bAddMark = TRUE;
		}
	}
	return bAddMark;
	
}
void CWatermarkPreview::UpdateView(BOOL bUpdateArts)
{
	if (m_bDoNothing || !bUpdateArts ) {
		Invalidate();
		return;
	}
	if (!IsSelPage()) {
		Invalidate();
		return;
	}
	if (!m_pCurPage) {
		return;
	}
	

	if (m_bRemoveLast) {
		m_pDesigner->DoRemove(m_pCurPage, m_nArtType);
	}
	if (m_nArtType == PAGEART_ELEMENT_TYPE_WATERMARK) {
		const wchar_t* pszConten = m_pDesigner->GetWatermarkText();
		const wchar_t* pszFile = m_pDesigner->GetSourceFilePath(m_nArtType);
		if (NULL == pszConten && NULL == pszFile) {
			Invalidate();
			return;
		}
	}
	else if (m_nArtType == PAGEART_ELEMENT_TYPE_BACKGROUND) {
		const wchar_t* pszFile = m_pDesigner->GetSourceFilePath(m_nArtType);
		COLORREF clr = m_pDesigner->GetColor(m_nArtType);
		if (clr == (COLORREF)-1 && NULL == pszFile) {
			Invalidate();
			return;
		}
	}
	else if (m_nArtType == PAGEART_ELEMENT_TYPE_HEADERANDFOOTER) {
		CString csHL = m_pDesigner->GetHeaderText_Left(m_nArtType);
		CString csHC = m_pDesigner->GetHeaderText_Center(m_nArtType);
		CString csHR = m_pDesigner->GetHeaderText_Right(m_nArtType);

		CString csFL = m_pDesigner->GetFooterText_Left(m_nArtType);
		CString csFC = m_pDesigner->GetFooterText_Center(m_nArtType);
		CString csFR = m_pDesigner->GetFooterText_Right(m_nArtType);
		if (csHL.IsEmpty() && csHC.IsEmpty() && csHR.IsEmpty()
			&& csFL.IsEmpty() && csFC.IsEmpty() && csFR.IsEmpty()) {
			Invalidate();
			return;
		}
	}
	else if (m_nArtType == PAGEART_ELEMENT_TYPE_BATES) {
		CString csPrefix = m_pDesigner->GetBatesNumberingPrefix();
		CString csSuffix = m_pDesigner->GetBatesNumberingSuffix();
		int nDigits = m_pDesigner->GetBatesNumberingDigits();
		long long iStart = m_pDesigner->GetBatesNumberingStartNumber();
		if (iStart < 0 || nDigits <= 0) {
			Invalidate();
			return;
		}
	}
	m_pDesigner->DoInsert(m_pCurPage, m_iCurPage, m_nArtType);
	m_bRemoveLast = TRUE;
	Invalidate();
}
BOOL CWatermarkPreview::RegisterPreview()
{
	WNDCLASSEX wcx = { 0 };
	wcx.cbSize = sizeof(wcx);
	wcx.style = 0;
	wcx.lpfnWndProc = ::DefWindowProc;
	wcx.cbClsExtra = 0;
	wcx.cbWndExtra = 0;
	wcx.hInstance = ::AfxGetInstanceHandle();
	wcx.hIcon = NULL;
	wcx.hCursor = LoadCursor(NULL, IDC_ARROW);
	wcx.hbrBackground = NULL;
	wcx.lpszMenuName = NULL;
	wcx.lpszClassName = L"Dynamic Preview";
	wcx.hIconSm = NULL;
	if (::RegisterClassEx(&wcx))						return TRUE;
	if (GetLastError() == ERROR_CLASS_ALREADY_EXISTS)return TRUE;
	return FALSE;
}
void CWatermarkPreview::UnregisterPreview()
{
	::UnregisterClass(L"Dynamic Preview", ::AfxGetInstanceHandle());
}

void CWatermarkPreview::PreSubclassWindow()
{
	
	CWnd::PreSubclassWindow();
	ModifyStyle(WS_TABSTOP, 0);
	if (m_iCurPage < 0)
		SetCurPageView(0);
	else
		SetCurPageView(m_iCurPage);
}

BEGIN_MESSAGE_MAP(CWatermarkPreview, CWnd)
	
	ON_WM_PAINT()
	ON_WM_DESTROY()
	
END_MESSAGE_MAP()

void CWatermarkPreview::DrawMarginLines(CDC* pDC, IPDF_Page* pPage, 
	IPDF_Matrix* pUser2Device, CRect rcPage)
{
	CPen pen;
	pen.CreatePen(PS_DOT, 1, CSkinMgr::Get()->m_clrDlgBlockBorder.ToCOLORREF());
	CPen* pOldPen = pDC->SelectObject(&pen);

	int w = pPage->GetWidth();
	int h = pPage->GetHeight();
	
	if (m_pTopMargins) {
		{
			PDSDK_FloatPoint ptLeftTop;
			ptLeftTop.x = m_pTopMargins->left;
			ptLeftTop.y = h;
			pUser2Device->TransformPoint(&ptLeftTop);
			ptLeftTop.x += rcPage.left;
			ptLeftTop.y += rcPage.top;
			CPoint pt(ptLeftTop.x + 0.5f, ptLeftTop.y);
			CPoint pt2(ptLeftTop.x + 0.5f, rcPage.bottom);
			pDC->MoveTo(pt);
			pDC->LineTo(pt2);
		}
		
		{
			PDSDK_FloatPoint ptRightTop;
			ptRightTop.x = w - m_pTopMargins->right;
			ptRightTop.y = h;
			pUser2Device->TransformPoint(&ptRightTop);
			
			
			ptRightTop.x += rcPage.left;
			ptRightTop.y += rcPage.top;
			CPoint pt(ptRightTop.x + 0.5f, ptRightTop.y);
			CPoint pt2(ptRightTop.x + 0.5f, rcPage.bottom);
			pDC->MoveTo(pt);
			pDC->LineTo(pt2);
		}
		
		{
			PDSDK_FloatPoint ptTop;
			ptTop.x = 0;
			ptTop.y = h - m_pTopMargins->top;
			pUser2Device->TransformPoint(&ptTop);
			ptTop.x = rcPage.left;
			ptTop.y += rcPage.top;
			CPoint pt(ptTop.x, ptTop.y + 0.5f);
			CPoint pt2(rcPage.right, ptTop.y + 0.5f);
			pDC->MoveTo(pt);
			pDC->LineTo(pt2);
		}

	}
	
	
	if (m_pBottomMargins) {
		{
			PDSDK_FloatPoint ptLeftTop;
			ptLeftTop.x = m_pBottomMargins->left;
			ptLeftTop.y = 0;
			pUser2Device->TransformPoint(&ptLeftTop);
			ptLeftTop.x += rcPage.left;
			ptLeftTop.y += rcPage.top;
			CPoint pt(ptLeftTop.x + 0.5f, ptLeftTop.y);
			CPoint pt2(ptLeftTop.x + 0.5f, rcPage.bottom);
			pDC->MoveTo(pt);
			pDC->LineTo(pt2);
		}

		{
			PDSDK_FloatPoint ptRightTop;
			ptRightTop.x = w - m_pBottomMargins->right;
			ptRightTop.y = 0;
			pUser2Device->TransformPoint(&ptRightTop);
			
			ptRightTop.x += rcPage.left;
			ptRightTop.y += rcPage.top;
			CPoint pt(ptRightTop.x + 0.5f, ptRightTop.y);
			CPoint pt2(ptRightTop.x + 0.5f, rcPage.bottom);
			pDC->MoveTo(pt);
			pDC->LineTo(pt2);
		}

		{
			PDSDK_FloatPoint ptBottom;
			ptBottom.x = 0;
			ptBottom.y = m_pBottomMargins->bottom;
			pUser2Device->TransformPoint(&ptBottom);
			ptBottom.x = rcPage.left;
			ptBottom.y += rcPage.top;
			CPoint pt(ptBottom.x, ptBottom.y + 0.5f);
			CPoint pt2(rcPage.right, ptBottom.y + 0.5f);
			pDC->MoveTo(pt);
			pDC->LineTo(pt2);
		}

	}
	

	pDC->SelectObject(pOldPen);
	pen.DeleteObject();
}
void CWatermarkPreview::OnPaint()
{
	CPaintDC dc(this); 
	if (!m_pCurPage) {
		return;
	}
	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap memBitmap;
	CRect rect;
	GetClientRect(&rect);
	int width = rect.Width();
	int height = rect.Height();

	memBitmap.CreateCompatibleBitmap(&dc, width, height);
	
	CBitmap* pOldBtimap = memDC.SelectObject(&memBitmap);
	
	memDC.FillSolidRect(rect, CSkinMgr::Get()->m_clrDlgBg.ToCOLORREF());

	int logx = memDC.GetDeviceCaps(LOGPIXELSX);
	int logy = memDC.GetDeviceCaps(LOGPIXELSY);
	int page_width = m_pCurPage->GetWidth() / 72.f * logx + 0.5f;
	int page_height = m_pCurPage->GetHeight() / 72.f * logy + 0.5f;

	float scale = 1.f;
	if (page_width > width) {
		scale = (float)width / (float)page_width;
	}

	if (page_height > height) {
		float sc = (float)height / (float)page_height;
		if (sc < scale) {
			scale = sc;
		}
	}
	page_width *= scale;
	page_height *= scale;
	
	
	IPDF_Matrix* pCTM = PDSDK_NewMatrix();
	m_pCurPage->GetDisplayMatrix(pCTM, 0, 0, page_width, page_height, 0);
	IPDF_DIBitmap* pBmp = PDSDK_NewDIBitmap(DIB_ARGB, page_width, page_height);
	pBmp->Clear(COLOR_ARGB_MAKE(255, 255, 255, 255));
	IPDF_RenderContext* pRender = PDSDK_NewRenderContext();
	pRender->Create(m_pCurPage, pCTM);
	RENDER_OPTION opt;
	opt.m_BackColor = COLOR_ARGB_MAKE(0, 255, 255, 255);
	opt.m_ForeColor = COLOR_ARGB_MAKE(0, 0, 0, 0);
	opt.m_ColorMode = PDSDK_RENDER_COLOR_NORMAL;
	opt.m_Flags = PDSDK_RENDER_CLEARTYPE;
	pRender->Render(pBmp, pCTM, &opt);
	IPDF_AnnotList* pAnnots = m_pCurPage->LoadAnnotList();
	if (pAnnots) {
		int nAnnots = pAnnots->Count();
		for (int i = 0; i < nAnnots; i++) {
			IPDF_Annot* pAnnot = pAnnots->GetAnnot(i);
			pAnnot->DrawAnnot(m_pCurPage, pBmp, pCTM, ANNOT_APPEARANCE_NORMAL);
		}
		pAnnots->Release();
	}

	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	if (pWinDC) {
		pWinDC->Attach(memDC.GetSafeHdc());
		int left = (width - page_width) / 2;
		int top = (height - page_height) / 2;
		int line_width = 1;
		CRect rcPage(left, top, left + page_width- line_width, top + page_height- line_width);
		memDC.FillSolidRect(rcPage, RGB(255, 255, 255));
		pWinDC->SetDIBits(pBmp, left, top);
		pWinDC->Release();

		m_nPreViewOffsetX = left;
		m_nPreViewOffsetY = top;
		
		
		
		{
			
			CPen pen;
			pen.CreatePen(PS_SOLID, line_width, CSkinMgr::Get()->m_clrDlgBlockBorder.ToCOLORREF());
			CPen* pOldPen = (CPen*)memDC.SelectObject(&pen);

			memDC.MoveTo(rcPage.left, rcPage.top);
			memDC.LineTo(rcPage.right, rcPage.top);
			memDC.LineTo(rcPage.right, rcPage.bottom);
			memDC.LineTo(rcPage.left, rcPage.bottom);
			memDC.LineTo(rcPage.left, rcPage.top);
			memDC.SelectObject(pOldPen);
			pen.DeleteObject();
		}
		
	}

	dc.BitBlt(0, 0, rect.Width(), rect.Height(), &memDC, 0, 0, SRCCOPY);

	pCTM->Release();
	pRender->Release();
	pBmp->Release();

	memDC.SelectObject(pOldBtimap);
	memBitmap.DeleteObject();
	memDC.DeleteDC();
	
}

void CWatermarkPreview::OnDestroy()
{
	CWnd::OnDestroy();

	if (m_pBottomMargins) {
		delete m_pBottomMargins;
		m_pBottomMargins = NULL;
	}
	if (m_pTopMargins) {
		delete m_pTopMargins;
		m_pTopMargins = NULL;
	}
}



#define _UncheckButton(id)		( ((CButton*)GetDlgItem(id))->SetCheck(BST_UNCHECKED)	)
#define _CheckButton(id)		( ((CButton*)GetDlgItem(id))->SetCheck(BST_CHECKED)		)
#define	_ButtonChecked(id)		( ((CButton*)GetDlgItem(id))->GetCheck() == BST_CHECKED	)
#define REG_AMDEDT_WATERMARK			_T("PageDesign\\Watermark")
#define WATER_MARK				L"AmindPDF\\PageDesign\\Watermark"



IMPLEMENT_DYNAMIC(CwatermarksettinDlg, CDialogEx)

CwatermarksettinDlg::CwatermarksettinDlg(IPDF_PageDesigner* pDesigner, BOOL bUpdate, CWnd* pParent )
	: CDialogEx(IDD, pParent), m_Preview(pDesigner)
{
	m_bInitdone = FALSE;
	m_bUpdate = bUpdate;
	m_pDesigner = pDesigner;
	m_nPDFSoucePages = 0;
	m_iCurPreView = 0;
	m_clrText = RGB(0,0,0);
	m_pPageBmp = NULL;
	m_hBgBrush = NULL;

	m_bHoverCloseBtn = FALSE;
	m_nTitleHeight = 42;
	m_nFrameWidth = 4;
	m_bNCHovering = FALSE;
	m_bNCTracking = FALSE;
	m_bNcLBtnDown = FALSE;

	m_pEdtRotate = NULL;
	m_pEdtOpacity = NULL;
	m_pEdtScale = NULL;
	m_pEdtAlignH = NULL;
	m_pEdtAlignH = NULL;

	m_dScaleX = 1.f;
	m_dScaleY = 1.f;
}

CwatermarksettinDlg::~CwatermarksettinDlg()
{
	
}

void CwatermarksettinDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);

	DDX_Control(pDX, IDOK, m_btnOK);
	DDX_Control(pDX, IDCANCEL, m_btnCancel);

	DDX_Control(pDX, IDC_BTN_TEXT, m_btnText);
	DDX_Control(pDX, IDC_BTN_IMAGE, m_btnImg);
	DDX_Control(pDX, IDC_BTN_PDF, m_btnPDF);

	DDX_Control(pDX, IDC_SLIDER_OPACITY, m_ctlOpacity);
	DDX_Control(pDX, IDC_SLIDER_SCALE, m_ctlScale);

	
	DDX_Control(pDX, IDC_BTN_SELCOLOR2, m_btnSelColor);
	DDX_Control(pDX, IDC_WM_TEXT, m_edtText);
	DDX_Control(pDX, IDC_BTN_SEL_IMG, m_btnSelImg);
	DDX_Control(pDX, IDC_BTN_SEL_PDF, m_btnSelPDF);


	DDX_Control(pDX, IDC_EDIT_IMG, m_edtImg);
	DDX_Control(pDX, IDC_EDIT_PDF, m_edtPDF);
	DDX_Control(pDX, IDC_EDIT_SOURE_PAGENO, m_edtPageIndex);












	DDX_Control(pDX, IDC_BUTTON_DELETE, m_btnDelTempl);
	DDX_Control(pDX, IDC_BUTTON_SAVESETTINGS, m_btnAddTempl);
	DDX_Control(pDX, IDC_PRT_BTN_MULTIPL, m_btnMutipl);

	DDX_Control(pDX, IDC_PRT_BTN_PAGERANG, m_btnPageRange);

	DDX_Control(pDX, IDC_BTN_FRONTVIEW, m_btnFrontView);
	DDX_Control(pDX, IDC_BTN_BACKVIEW, m_btnBackView);






}


BEGIN_MESSAGE_MAP(CwatermarksettinDlg, CDialogEx)
	ON_MESSAGE(UMSG_COMBO_SEL_CHANGE, OnSelchangeCombo)
	ON_BN_CLICKED(IDC_BTN_FRONTVIEW, OnWmBtLocationTop)
	ON_BN_CLICKED(IDC_BTN_BACKVIEW, OnWmBtLocationBehind)
	ON_WM_PAINT()
	
	
	
	
	
	
	
	
	
	ON_EN_CHANGE(IDC_ET_CUSTOM_ROTATION, OnChangeEditRotate)
	ON_EN_CHANGE(IDC_ET_CUSTOM_SCAL, OnChangeEditScale)
	ON_EN_CHANGE(IDC_ET_CUSTOM_OPACITY, OnChangeEditOpacity)
	ON_EN_CHANGE(IDC_ET_HORIZONTAL, OnChangeEditAlignH)
	ON_EN_CHANGE(IDC_ET_VERITICAL, OnChangeEditAlignV)

	ON_EN_CHANGE(IDC_WM_TEXT, OnChangeWmText)
	ON_BN_CLICKED(IDC_BTN_SELCOLOR2, OnWmTextcolor)
	ON_EN_CHANGE(IDC_EDIT_SOURE_PAGENO, OnEditChange_SourcePageNo)
	
	
	ON_CBN_SELCHANGE(IDC_WM_CB_FONTNAME, OnSelchangeWmCbFontname)
	ON_CBN_SELCHANGE(IDC_WM_CB_FONTSIZE, OnSelchangeWmCbFontsize)
	
	
	
	
	
	
	
	
	
	
	ON_MESSAGE(UM_POSITIONCHANGE, OnPositionChanged)
	ON_MESSAGE(UM_PAGERANGECHANGE, OnPageRangeChanged)
	ON_BN_CLICKED(IDOK, OnCok)
	
	
	
	
	ON_EN_CHANGE(IDC_WM_ET_ROTATION, OnChangeWmEtRotation)
	
	
	ON_CBN_EDITCHANGE(IDC_WM_CB_FONTSIZE, OnEditchangeWmCbFontsize)
	ON_WM_HSCROLL()

	
	
	ON_CBN_SELCHANGE(IDC_WM_CB_SETNAME, OnSelChangeSetting)
	ON_BN_CLICKED(IDC_BUTTON_DELETE, OnDeleteWMSet)
	ON_BN_CLICKED(IDC_BUTTON_SAVESETTINGS, OnSaveWMSet)
	ON_BN_CLICKED(IDC_PRT_BTN_PAGERANG, OnWMPageRange)
	ON_BN_CLICKED(IDC_PRT_BTN_MULTIPL, OnBtnMultiple)
	

	ON_NOTIFY(NM_RELEASEDCAPTURE, IDC_SLIDER_SCALE, OnReleasedcaptureSdScale)
	ON_NOTIFY(NM_RELEASEDCAPTURE, IDC_SLIDER_OPACITY, OnReleasedcaptureSdOpacity)
	

	
	
	ON_BN_CLICKED(IDC_BTN_SEL_IMG, OnBnClickedBtnSelImg)
	ON_BN_CLICKED(IDC_BTN_SEL_PDF, OnBnClickedBtnSelPdf)
	ON_COMMAND(ID_CMD_CHANGEPAGE, OnPageChanged)
	ON_WM_TIMER()
	
	ON_WM_CLOSE()
	ON_WM_CTLCOLOR()
	ON_WM_DESTROY()
	ON_BN_CLICKED(IDC_BTN_TEXT, &CwatermarksettinDlg::OnBnClickedBtnText)
	ON_BN_CLICKED(IDC_BTN_IMAGE, &CwatermarksettinDlg::OnBnClickedBtnImage)
	ON_BN_CLICKED(IDC_BTN_PDF, &CwatermarksettinDlg::OnBnClickedBtnPdf)
	ON_BN_CLICKED(IDC_BTN_SEL_IMG, &CwatermarksettinDlg::OnBnClickedBtnSelImg)
	ON_BN_CLICKED(IDC_BTN_SEL_PDF, &CwatermarksettinDlg::OnBnClickedBtnSelPdf)
	
	ON_EN_CHANGE(IDC_ET_HORIZONTAL, &CwatermarksettinDlg::OnEnChangeEtHorizontal)
	ON_EN_CHANGE(IDC_ET_VERITICAL, &CwatermarksettinDlg::OnEnChangeEtVeritical)
	ON_EN_SETFOCUS(IDC_WM_TEXT, &CwatermarksettinDlg::OnEnSetfocusWmText)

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
	ON_WM_VSCROLL()
	ON_WM_MOUSEWHEEL()
END_MESSAGE_MAP()

void CwatermarksettinDlg::OnReleasedcaptureSdOpacity(NMHDR* pNMHDR, LRESULT* pResult)
{
	float fValue = (float)((CSliderCtrl*)GetDlgItem(IDC_SLIDER_OPACITY))->GetPos(),
		fDocValue = fValue / 100.0f;
	int v = fValue;






	m_pEdtOpacity->SetInt(v);
	m_ctlOpacity.Invalidate();

	float scale = 0; float rotate = 0; float opacity = 0;
	m_pDesigner->GetBasicSettings(PAGEART_ELEMENT_TYPE_WATERMARK, &scale, &rotate, &opacity);
	m_pDesigner->SetBasicSettings(PAGEART_ELEMENT_TYPE_WATERMARK, scale, rotate, fDocValue);

	
	m_Preview.UpdateView();
	*pResult = -1;

	
	InvalidateDemoView();
}
void CwatermarksettinDlg::InvalidateDemoView()
{
	CRect rcView;
	GetDlgItem(IDC_STATIC_DEMOVIEW)->GetWindowRect(&rcView);
	ScreenToClient(&rcView);
	InvalidateRect(rcView);
}
void CwatermarksettinDlg::OnReleasedcaptureSdScale(NMHDR* pNMHDR, LRESULT* pResult)
{
	float fValue = (float)m_ctlScale.GetPos();

	int v = fValue;
	if (v > 500) {
		v = 500;
	}





	m_pEdtScale->SetInt(v);
	
	m_ctlScale.Invalidate();

	float scale = 0; float rotate = 0; float opacity = 0;
	m_pDesigner->GetBasicSettings(PAGEART_ELEMENT_TYPE_WATERMARK, &scale, &rotate, &opacity);
	m_pDesigner->SetBasicSettings(PAGEART_ELEMENT_TYPE_WATERMARK, -fValue / 100.f, rotate, opacity);

	
	m_Preview.UpdateView();
	*pResult = -1;
}

void CwatermarksettinDlg::OnEditChange_SourcePageNo()
{
	if (!m_bInitdone || 0 == m_nPDFSoucePages) {
		return;
	}
	SetTimer(1, 500, NULL);

}

BOOL CwatermarksettinDlg::OnInitDialog()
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

	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));
	if (NULL == m_pDesigner) {
		return FALSE;
	}
	OnInitUI();
	OnInitUIData();
	m_bInitdone = TRUE;
	if (m_bUpdate) {
		m_Preview.UpdateView(FALSE);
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
void CwatermarksettinDlg::UpdateScrollBar()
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

void CwatermarksettinDlg::ScrollContent(int nDelta)
{
	
	
	int nNewPos = m_nScrollPos - nDelta;

	CRect rcDlgOrig;
	GetClientRect(&rcDlgOrig); 

	
	int nTotalHeight = (int)(rcDlgOrig.Height() * m_dScaleY);
	
	int nClientHeight = rcDlgOrig.Height();

	int nMaxScroll = max(0, nTotalHeight - nClientHeight);
	nNewPos = max(0, min(nNewPos, nMaxScroll));
	if (nNewPos >= (nClientHeight-nMaxScroll)) {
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


void CwatermarksettinDlg::OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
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
BOOL CwatermarksettinDlg::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{
	ScrollContent(zDelta);
	return CDialogEx::OnMouseWheel(nFlags, zDelta, pt);
}

void CwatermarksettinDlg::SetFont()
{
	
	if (BST_CHECKED != m_btnText.GetCheck()) {
		return;
	}
	int charset = 0;
	float font_size = 11.f;
	int bUnderline = 0;
	IPDF_Font* pFont = m_pDesigner->GetFontInfo(PAGEART_ELEMENT_TYPE_WATERMARK, &font_size, &charset, &bUnderline);
	IPDF_Font* pNewFont = pFont;
	CString csFont = m_pDesigner->GetFontName(PAGEART_ELEMENT_TYPE_WATERMARK);
	if (NULL == pFont && m_pDesigner->GetDocument()) {

		CComboBox* pCmbFont = (CComboBox*)GetDlgItem(IDC_WM_CB_FONTNAME);
		int iSel = pCmbFont->GetCurSel();
		int iFont = pCmbFont->GetItemData(iSel);
		iAmdEdt_FontMapper* pFontMapper = theApp.GetFontMapper();
		if (pFontMapper) {
			LOGFONT* pInfo = pFontMapper->GetFontInfo(iFont);
			pNewFont = m_pDesigner->GetDocument()->AddWinFont(pInfo, 0, TRUE);
			charset = pInfo->lfCharSet;
			csFont = pInfo->lfFaceName;
		}

	}
	CComboBox* pComFontsize = (CComboBox*)GetDlgItem(IDC_WM_CB_FONTSIZE);
	float font_size_new = 0.f;
	int iSize = pComFontsize->GetCurSel();
	if (iSize >= 0) {
		int aFontSizes[] = { 8, 9, 10, 11, 12,
		14, 16, 18, 20, 22, 24, 26, 28, 36,
		48, 72 };
		font_size_new = aFontSizes[iSize];
	}
	 
	if (pFont != pNewFont || (font_size_new > 0 && font_size_new != font_size)) {
		m_pDesigner->SetFontInfo(PAGEART_ELEMENT_TYPE_WATERMARK, pNewFont, csFont, font_size_new, charset, 0);
	}
}

void CwatermarksettinDlg::InitFonts()
{
	
	
	
	CString csDefaultFont = L"Arial";

	
	
	
	m_cmbFont.Clear();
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
void CwatermarksettinDlg::InitFontSize()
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

CAmdEdt_EditEx* CwatermarksettinDlg::ReplaceEdit(UINT uID, BOOL bUpDownBtns)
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
void CwatermarksettinDlg::OnInitUI(void)
{
	GetDlgItem(IDC_BUTTON_DELETE)->EnableWindow(FALSE);

	m_csBM = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PAGEDESIGN_WATERMARK);
	m_csTitle = m_csBM;
	m_csBM.MakeUpper();
	CSkinMgr::SetDlgOkCancelBtnsColor(&m_btnOK, &m_btnCancel);
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	pSkinMgr->LoadWMDlgIcons(m_lsWMIcons);
	pSkinMgr->LoadPDTemplIcons(m_lsTemplIcons);


	m_edtText.SetVCenterText(FALSE);

	CString csTextTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_WM_NOTEXT);
	m_edtText.SetTip(csTextTip);

	CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_BACKGROUND_NOSOURCE);
	m_edtImg.SetTip(csTip);
	m_edtPDF.SetTip(csTip);
	
	m_edtImg.SetParentDrawnBorder();
	m_edtPDF.SetParentDrawnBorder();
	m_edtPageIndex.SetParentDrawnBorder();
	m_edtPageIndex.SetHCenterText(TRUE);

	CAmdEdt_MulTabBtn* arrBtns[3] = { &m_btnText, &m_btnImg, &m_btnPDF };
	for (int i = 0; i < sizeof(arrBtns) / sizeof(CAmdEdt_MulTabBtn*); i++) {
		arrBtns[i]->SetBgClr(CSkinMgr::Get()->m_clrDlgBg);
		arrBtns[i]->LoadColorsFromSkinMgr();
		for (int j = 0; j < sizeof(arrBtns) / sizeof(CAmdEdt_MulTabBtn*); j++) {
			arrBtns[i]->AddSibling(arrBtns[j]);
		}
	}
	m_btnText.SetCheck(BST_CHECKED);
	
	
	
	
	m_btnSelImg.SetImgs(m_lsWMIcons[0], NULL, NULL);
	m_btnSelPDF.SetImgs(m_lsWMIcons[0], NULL, NULL);
	
	m_btnSelImg.SetColors(pSkinMgr->m_clrDlgBtnN.ToCOLORREF(),
		pSkinMgr->m_clrDlgBtnHov.ToCOLORREF(), pSkinMgr->m_clrDlgBtnSel.ToCOLORREF());
	m_btnSelPDF.SetColors(pSkinMgr->m_clrDlgBtnN.ToCOLORREF(),
		pSkinMgr->m_clrDlgBtnHov.ToCOLORREF(), pSkinMgr->m_clrDlgBtnSel.ToCOLORREF());

	
	m_pEdtRotate = ReplaceEdit(IDC_ET_CUSTOM_ROTATION, TRUE);
	m_pEdtRotate->SetNumberMode(TRUE);
	m_pEdtRotate->SetRange(-360, 360);
	CString csSufix =L"°";

	m_pEdtRotate->SetSuffix(csSufix);

	m_pEdtAlignH = ReplaceEdit(IDC_ET_HORIZONTAL, TRUE);
	m_pEdtAlignV = ReplaceEdit(IDC_ET_VERITICAL, TRUE);
	
	m_pEdtOpacity = ReplaceEdit(IDC_ET_CUSTOM_OPACITY, TRUE);
	m_pEdtOpacity->SetNumberMode(TRUE);
	m_pEdtOpacity->SetRange(0, 100);
	m_pEdtOpacity->SetSuffix(L"%");
	m_pEdtOpacity->SetInt(100);
	m_ctlOpacity.SetBackColor(pSkinMgr->m_clrDlgBg.ToCOLORREF());
	m_ctlOpacity.m_bOpacityMode = TRUE;
	m_ctlOpacity.SetBgClr(RGB(0,0,0));
	m_ctlOpacity.SetRange(0, 100);
	m_ctlOpacity.SetPos(100);


	
	
	
	
	
	m_pEdtScale = ReplaceEdit(IDC_ET_CUSTOM_SCAL, TRUE);
	m_pEdtScale->SetNumberMode(TRUE);
	m_pEdtScale->SetRange(0, 500);
	m_pEdtScale->SetSuffix(L"%");
	m_pEdtScale->SetInt(100);

	m_ctlScale.SetBackColor(pSkinMgr->m_clrDlgBg.ToCOLORREF());
	m_ctlScale.m_bOpacityMode = FALSE;
	m_ctlScale.SetRange(0, 500);
	m_ctlScale.SetPos(100);

	
	CRect rcTool;
	GetDlgItem(IDC_STATIC_TOOLBAR)->GetWindowRect(&rcTool);
	ScreenToClient(&rcTool);
	m_pSelPagePane = new CAmdEdt_SelectPagePane(this);
	m_pSelPagePane->Init(this, m_pDesigner->GetDocument()->GetPageCount(), m_iCurPreView);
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
	
	
	m_cmbFont.CreateFromArea(IDC_WM_CB_FONTNAME, IDC_STATIC_FONTCOMBO, this);
	m_cmbFontSize.CreateFromArea(IDC_WM_CB_FONTSIZE, IDC_STATIC_FONTSIZECOMBO, this);
	m_cmbTempl.CreateFromArea(IDC_COMBO_SETTEINGS, IDC_STATIC_SETTING_TEMPL_AREA, this);
	m_cmbRotation.CreateFromArea(IDC_COMBO_BGSCALE, IDC_STATIC_CMB_ROTATION, this);

	m_cmbAlignH.CreateFromArea(IDC_CM_CB_H_FROM, IDC_STATIC_ALIGNHCOMBO, this);
	m_cmbAlignV.CreateFromArea(IDC_CM_CB_V_FROM, IDC_STATIC_ALIGNVCOMBO, this);
	m_cmbUnits.CreateFromArea(IDC_CM_CB_VUINT, IDC_STATIC_UNITCOMBO, this);

	ShowSourceArea(PAGEARTS_SOURCETYPE_TEXT);

	GetDlgItem(IDC_STATIC_FONTCOMBO)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_STATIC_FONTSIZECOMBO)->ShowWindow(SW_HIDE);


	GetDlgItem(IDC_STATIC_SETTING_TEMPL_AREA)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_STATIC_ALIGNHCOMBO)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_STATIC_ALIGNHCOMBO)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_STATIC_UNITCOMBO)->ShowWindow(SW_HIDE);


	
	
	CAmdEdt_MulTabBtn* arrLocationBtns[2] = { &m_btnFrontView, &m_btnBackView};
	for (int i = 0; i < sizeof(arrLocationBtns) / sizeof(CAmdEdt_MulTabBtn*); i++) {
		arrLocationBtns[i]->SetBgClr(CSkinMgr::Get()->m_clrDlgBg);
		arrLocationBtns[i]->LoadColorsFromSkinMgr();

		arrLocationBtns[i]->SetWidgetColors(pSkinMgr->m_clrDlgPDPreViewBtnBg, pSkinMgr->m_clrDlgPDPreViewBtnBgHov, pSkinMgr->m_clrDlgPDPreViewBtnBgSel);
		arrLocationBtns[i]->SetWidgetBorderColors(pSkinMgr->m_clrDlgPDPreViewBtnBorder, pSkinMgr->m_clrDlgPDPreViewBtnBorderHov, pSkinMgr->m_clrDlgPDPreViewBtnBorderSel);
		
		arrLocationBtns[i]->SetTabMode(FALSE);

		for (int j = 0; j < sizeof(arrLocationBtns) / sizeof(CAmdEdt_MulTabBtn*); j++) {
			arrLocationBtns[i]->AddSibling(arrLocationBtns[j]);
		}
	}
	
	
	
	
	m_btnFrontView.SetImgs(m_lsWMIcons[2], m_lsWMIcons[1], m_lsWMIcons[1], NULL);
	m_btnBackView.SetImgs(m_lsWMIcons[4], m_lsWMIcons[3], m_lsWMIcons[3], NULL);


	m_btnText.SetCheck(BST_CHECKED);
	
	
	LPCWSTR pAngles[] = { L"45°",L"0°" ,L"-45°" ,L"-90°" };
	for (int i = 0; i < sizeof(pAngles) / sizeof(LPCWSTR); i++) {
		CAmdEdt_DropItem* pItem = m_cmbRotation.AddString(pAngles[i]);
		pItem->SetItemData((DWORD_PTR)i);
	}
	m_cmbRotation.SetCurSel(1);
	
	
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

	UINT arrAlignV[3] = {
		IDS_ALIGN_TOP,
		IDS_ALIGN_CENTER,
		IDS_ALIGN_BOTTOM
	};
	int arrValueV[3] = {
		PAGEARTS_ALIGTN_TOP,
		PAGEARTS_ALIGTN_VCENTER,
		PAGEARTS_ALIGTN_BOTTOM
	};
	UINT arrAlignH[3] = {
		IDS_ALIGN_LEFT,
		IDS_ALIGN_CENTER,
		IDS_ALIGN_RIGHT
	};
	int arrValueH[3] = {
		PAGEARTS_ALIGTN_LEFT,
		PAGEARTS_ALIGTN_HCENTER,
		PAGEARTS_ALIGTN_RIGHT
	};
	for (int i = 0; i < sizeof(arrAlignV) / sizeof(UINT); i++) {
		CString csAlignV = CAmdEdt_LanguageMgr::LoadString("AmindPDF", arrAlignV[i]);
		CString csAlignH = CAmdEdt_LanguageMgr::LoadString("AmindPDF", arrAlignH[i]);
		CAmdEdt_DropItem* pH = m_cmbAlignH.AddString(csAlignH);
		pH->SetItemData(arrValueH[i]);
		CAmdEdt_DropItem* pV = m_cmbAlignV.AddString(csAlignV);
		pV->SetItemData(arrValueV[i]);
	}
	m_cmbAlignH.SetCurSel(1);
	m_cmbAlignV.SetCurSel(1);
	CString csOffset;
	csOffset.Format(L"%.0f", 0.f);
	m_pEdtAlignH->SetNumberMode(TRUE, TRUE);
	m_pEdtAlignH->SetText(csOffset);
	m_pEdtAlignV->SetNumberMode(TRUE, TRUE);
	m_pEdtAlignV->SetText(csOffset);




	
	CString csNonSet = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PAGEDESIGN_NONSET);
	CAmdEdt_DropItem* pItem = m_cmbTempl.AddString(csNonSet);
	pItem->SetItemData(NULL);
	m_cmbTempl.SetTitle(csNonSet);
	m_cmbTempl.SetShowDropWndTop(TRUE);

	TCHAR sAppDataPath[MAX_PATH];
	if (!SHGetSpecialFolderPath(NULL, sAppDataPath, CSIDL_APPDATA, TRUE)){
		return;
	}
	TCHAR tchProfileFile[MAX_PATH] = { 0 };
	_stprintf(tchProfileFile, _T("%s\\%s"), sAppDataPath, WATER_MARK);

	CString csFind = tchProfileFile;
	csFind += L"\\";
	csFind += L"*.xml";
	CFileFind finder;
	BOOL bFind = finder.FindFile(csFind);
	while (bFind) {
		bFind = finder.FindNextFile();
		if (finder.IsDots())
			continue;
		if (finder.IsDirectory()){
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

	
	GetDlgItem(IDC_STATIC_DEMOAREA)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_STATIC_DEMOVIEW)->ShowWindow(SW_HIDE);


	
	CRect rcStc, rcBtn;
	GetDlgItem(IDC_STATIC_FONTCOMBO)->GetWindowRect(&rcStc);
	GetDlgItem(IDC_BTN_SELCOLOR2)->GetWindowRect(&rcBtn);
	ScreenToClient(&rcStc);
	ScreenToClient(&rcBtn);
	CRect rcEdit, rcBrows;
	GetDlgItem(IDC_EDIT_IMG)->GetWindowRect(&rcEdit);
	GetDlgItem(IDC_BTN_SEL_IMG)->GetWindowRect(&rcBrows);
	ScreenToClient(&rcEdit);
	ScreenToClient(&rcBrows);
	dy = rcBtn.top - rcBrows.top;
	rcBrows.OffsetRect(0, dy);
	GetDlgItem(IDC_BTN_SEL_IMG)->MoveWindow(&rcBrows);
	rcEdit.OffsetRect(0, dy);
	
	GetDlgItem(IDC_EDIT_IMG)->MoveWindow(&rcEdit);

	int top = rcEdit.top;
	int bottom = rcEdit.bottom;
	
	CRect rcEditPDF, rcPages, rcPageNum;
	GetDlgItem(IDC_EDIT_PDF)->GetWindowRect(&rcEditPDF);
	GetDlgItem(IDC_BTN_SEL_PDF)->GetWindowRect(&rcBrows);
	GetDlgItem(IDC_EDIT_SOURE_PAGENO)->GetWindowRect(&rcPages);
	GetDlgItem(IDC_STATIC_PAGECOUNT)->GetWindowRect(&rcPageNum);
	ScreenToClient(&rcEditPDF);
	ScreenToClient(&rcBrows);
	ScreenToClient(&rcPages);
	ScreenToClient(&rcPageNum);
	dy = rcBtn.top - rcEditPDF.top;
	rcPageNum.OffsetRect(0, dy);
	GetDlgItem(IDC_STATIC_PAGECOUNT)->MoveWindow(&rcPageNum);
	rcPages.OffsetRect(0, dy);
	GetDlgItem(IDC_EDIT_SOURE_PAGENO)->MoveWindow(&rcPages);

	rcEditPDF.OffsetRect(0, dy);
	rcBrows.OffsetRect(0, dy);
	GetDlgItem(IDC_EDIT_PDF)->MoveWindow(&rcEditPDF);
	GetDlgItem(IDC_BTN_SEL_PDF)->MoveWindow(&rcBrows);

	InitFonts();
	InitFontSize();

	
	CWnd* pView = GetDlgItem(IDC_WM_PREVIEW);
	m_Preview.SubclassWindow(pView->GetSafeHwnd());
	m_Preview.SetCurPageView(m_iCurPreView);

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

	CAmdEdt_ImgBtn* imgBtns[4] = { &m_btnDelTempl,&m_btnAddTempl,&m_btnMutipl,&m_btnPageRange };
	for (int i = 0; i < sizeof(imgBtns) / sizeof(CAmdEdt_ImgBtn*); i++) {
		if (i == 0) {
			imgBtns[i]->SetImgs(m_lsTemplIcons[0], NULL, NULL, m_lsTemplIcons[1]);
		}
		else {
			imgBtns[i]->SetImgs(m_lsTemplIcons[i+1], NULL, NULL, NULL);
		}
		imgBtns[i]->SetBgClr(pSkinMgr->m_clrDlgBg.ToCOLORREF());
		
		imgBtns[i]->SetColors(pSkinMgr->m_clrDlgBg.ToCOLORREF(),
			pSkinMgr->m_clrDlgBtnHov.ToCOLORREF(),
			pSkinMgr->m_clrDlgBtnSel.ToCOLORREF());
		imgBtns[i]->SetColdColors(pSkinMgr->m_clrDlgBtnCold.ToCOLORREF(),
			pSkinMgr->m_clrDlgEditTextCold.ToCOLORREF());
	}

	UINT uStcs[3] = { IDC_STATIC_CONTENT,IDC_STATIC_APPEARANCE,IDC_STATIC_POSITION };
	int n = sizeof(uStcs) / sizeof(UINT);
	for (int i = 0; i < n; i++) {
		GetDlgItem(uStcs[i])->ShowWindow(SW_HIDE);
	}

	UINT uStcs2[7] = { IDC_STATIC_ROTATING,IDC_STATIC_SCALE,
		IDC_STATIC_OPACITY,IDC_STATIC_PREVIEW, IDC_STATIC_UNIT,
	IDC_STATIC_HORIZONTAL, IDC_STATIC_VERTICAL };
	n = sizeof(uStcs2) / sizeof(UINT);
	for (int i = 0; i < n; i++) {
		GetDlgItem(uStcs2[i])->ShowWindow(SW_HIDE);
	}
	
}
void CwatermarksettinDlg::ShowSourceArea(int iSource) {
	
	if (iSource < 0) {
		return;
	}
	
	BOOL bPDF = FALSE;
	BOOL bImg = FALSE;
	BOOL bText = FALSE;
	if (PAGEARTS_SOURCETYPE_TEXT == iSource) {
		bText = TRUE;
		bImg = FALSE;
		bPDF = FALSE;
	}
	else if (PAGEARTS_SOURCETYPE_IMGAGE == iSource) {
		bText = FALSE;
		bImg = TRUE;
		bPDF = FALSE;
	}
	else if (PAGEARTS_SOURCETYPE_PDF == iSource) {
		bText = FALSE;
		bImg = FALSE;
		bPDF = TRUE;
	}
	
	GetDlgItem(IDC_WM_TEXT)->ShowWindow(bText ? SW_SHOW : SW_HIDE);
	GetDlgItem(IDC_BTN_SELCOLOR2)->ShowWindow(bText ? SW_SHOW : SW_HIDE);
	
	m_cmbFont.ShowWindow(bText ? SW_SHOW : SW_HIDE);
	m_cmbFontSize.ShowWindow(bText ? SW_SHOW : SW_HIDE);
	
	GetDlgItem(IDC_EDIT_IMG)->ShowWindow(bImg ? SW_SHOW : SW_HIDE);
	GetDlgItem(IDC_BTN_SEL_IMG)->ShowWindow(bImg ? SW_SHOW : SW_HIDE);

	
	GetDlgItem(IDC_EDIT_PDF)->ShowWindow(bPDF ? SW_SHOW : SW_HIDE);
	GetDlgItem(IDC_EDIT_SOURE_PAGENO)->ShowWindow(bPDF ? SW_SHOW : SW_HIDE);
	GetDlgItem(IDC_BTN_SEL_PDF)->ShowWindow(bPDF ? SW_SHOW : SW_HIDE);
	GetDlgItem(IDC_STATIC_PAGECOUNT)->ShowWindow(bPDF ? SW_SHOW : SW_HIDE);
	
	

	CRect rcDemo;
	GetDlgItem(IDC_STATIC_DEMOAREA)->GetWindowRect(&rcDemo);
	ScreenToClient(&rcDemo);
	rcDemo.InflateRect(2, 2);
	CRect rcEdit;
	GetDlgItem(IDC_EDIT_IMG)->GetWindowRect(&rcEdit);
	ScreenToClient(&rcEdit);
	rcEdit.InflateRect(4, 4);
	rcDemo.UnionRect(rcDemo, rcEdit);
	InvalidateRect(rcDemo);
}


float gUIUnit2DocUnit(float fValue, float fUserUnit, UINT nUnit)
{
	switch (nUnit)
	{
	case UNIT_INCHES:
		return ((fValue * 72.0f) / fUserUnit);
	case UNIT_PERCENT:
		return (fValue / 100.0f);
	case UNIT_CENTIMETERS:
		return ((0.393700787f * 72.0f * fValue) / fUserUnit);
	case UNIT_MILLIMETERS:
		return ((0.393700787f * 72.0f * fValue) / (fUserUnit * 10.0f));
	case UNIT_PICAS:
		return (fValue * 12.0f);
	case UNIT_POINTS:
		return fValue;
	default:
		VERIFY(FALSE);
		break;
	}
	return fValue;
}

float gDocUnit2UIUnit(float fValue, float fUserUnit, UINT nUnit)
{
	switch (nUnit)
	{
	case UNIT_INCHES:
		return ((fValue * fUserUnit) / 72.0f);
	case UNIT_PERCENT:
		return (fValue * 100.0f);
	case UNIT_CENTIMETERS:
		return ((fValue * fUserUnit) / (72.0f * 0.393700787f));
	case UNIT_MILLIMETERS:
		return ((fValue * fUserUnit * 10.0f) / (0.393700787f * 72.0f));
	case UNIT_PICAS:
		return (fValue / 12.0f);
	case UNIT_POINTS:
		return fValue;
	default:
		VERIFY(FALSE);
		break;
	}
	return fValue;
}

void CwatermarksettinDlg::OnInitUIData(void)
{
	if (NULL == m_pDesigner) {
		return;
	}
	

	int is_showontop = 0; int unit_type; int align_h; float space_h; int align_v; float space_v;
	m_pDesigner->GetElementPosition(PAGEART_ELEMENT_TYPE_WATERMARK, &is_showontop, &unit_type,
		&align_h, &space_h, &align_v, &space_v);
	if (is_showontop) {
		m_btnFrontView.SetCheck(BST_CHECKED);
	}
	else {
		m_btnBackView.SetCheck(BST_CHECKED);
	}
	int nSourcType = m_pDesigner->GetSourceType(PAGEART_ELEMENT_TYPE_WATERMARK);
	ShowSourceArea(nSourcType);
	if (PAGEARTS_SOURCETYPE_PDF == nSourcType) {
		const wchar_t* csFileName = m_pDesigner->GetSourceFilePath(PAGEART_ELEMENT_TYPE_WATERMARK);
		SetDlgItemText(IDC_EDIT_PDF, csFileName);
		int iPage = m_pDesigner->GetSourceIndex(PAGEART_ELEMENT_TYPE_WATERMARK);
		SetDlgItemInt(IDC_EDIT_SOURE_PAGENO, iPage+1);

	}
	else if (PAGEARTS_SOURCETYPE_IMGAGE == nSourcType) {
		const wchar_t* csFileName = m_pDesigner->GetSourceFilePath(PAGEART_ELEMENT_TYPE_WATERMARK);
		SetDlgItemText(IDC_EDIT_IMG, csFileName);
	}
	else {
		const wchar_t* pszText = m_pDesigner->GetWatermarkText();
		if (pszText) {
			SetDlgItemText(IDC_WM_TEXT, pszText);
		}
	}
	float scale = 0; float rotate = 0; float opacity = 0;
	m_pDesigner->GetBasicSettings(PAGEART_ELEMENT_TYPE_WATERMARK, &scale, &rotate, &opacity);



	m_pEdtScale->SetInt(int(-scale * 100));
	
	

	int nS = (int)(-scale*100);
	m_ctlScale.SetPos(nS);

	iAmdEdt_FontMapper* pFontMapper = theApp.GetFontMapper();
	int nFonts = pFontMapper->GetFontCount();
	int iMatch = -1;

	float font_size = 0; int charset = 0; int underline = 0;
	IPDF_Font* pFont = m_pDesigner->GetFontInfo(PAGEART_ELEMENT_TYPE_WATERMARK,
		&font_size, &charset, &underline);
	CString csFontName;
	if (NULL == pFont) {
		csFontName = m_pDesigner->GetFontName(PAGEART_ELEMENT_TYPE_WATERMARK);
		csFontName.Replace(L"-", L" ");

		if (csFontName.IsEmpty()) {

			iAmdEdt_FontMapper* pFontMapper = theApp.GetFontMapper();
			CAmdEdt_DropItem* pItem = m_cmbFont.GetCurSel();
			int iFont = m_cmbFont.GetItemData(pItem);
			if (pItem && pFontMapper) {
				LOGFONT* pInfo = pFontMapper->GetFontInfo(iFont);
				pFont = m_pDesigner->GetDocument()->AddWinFont(pInfo, 0, TRUE);
				charset = pInfo->lfCharSet;
				CString csFont = pInfo->lfFaceName;
				m_pDesigner->SetFontInfo(PAGEART_ELEMENT_TYPE_WATERMARK, pFont, csFont, font_size, charset, underline);
				iMatch = iFont;
				csFontName = csFont;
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
				m_pDesigner->SetFontInfo(PAGEART_ELEMENT_TYPE_WATERMARK, pFont, csFont, font_size, charset, underline);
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
				m_pDesigner->SetFontInfo(PAGEART_ELEMENT_TYPE_WATERMARK, pFont, csFontName, font_size, charset, underline);
			}

		}
	}
	else {
		csFontName = m_pDesigner->GetFontName(PAGEART_ELEMENT_TYPE_WATERMARK);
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


	const float fOpacity = opacity * 100.0f;
	m_ctlOpacity.SetPos(int(fOpacity));





	m_pEdtOpacity->SetInt(int(fOpacity));

	if (::_EqualF(rotate, 0.0f))
		m_cmbRotation.SetCurSel(1);
	else if (::_EqualF(rotate, 45.0f))
		m_cmbRotation.SetCurSel(0);
	else if (::_EqualF(rotate, -45.0f))
		m_cmbRotation.SetCurSel(2);
	else if(::_EqualF(rotate, -90.0f))
		m_cmbRotation.SetCurSel(3);









	m_pEdtRotate->SetInt((int)rotate);

	

	unsigned int clrText = m_pDesigner->GetColor(PAGEART_ELEMENT_TYPE_WATERMARK);
	m_clrText = clrText;
	
	m_btnSelColor.SetColor(m_clrText);

	float fUserUnit = 1.f;
	IPDF_Document* pPDDoc = m_pDesigner->GetDocument();
	if (pPDDoc) {
		IPDF_Page* pPage = pPDDoc->GetPage(m_iCurPreView);
		if (pPage) {
			fUserUnit = pPage->GetUnit();
		}
	}

	m_pDesigner->GetElementPosition(PAGEART_ELEMENT_TYPE_WATERMARK,
		&is_showontop, &unit_type, &align_h, &space_h, &align_v, &space_v);
	float fHorizOffset = gDocUnit2UIUnit(space_h, fUserUnit, unit_type);
	float fVertOffset = gDocUnit2UIUnit(space_v, fUserUnit, unit_type);
	m_cmbUnits.SetCurSel(unit_type);


	
	
	
	if (fHorizOffset == (float)(int)fHorizOffset) {
		m_pEdtAlignH->SetInt((int)fHorizOffset);
	}
	else {
		CString csH;
		csH.Format(L"%.2f", fHorizOffset);
		m_pEdtAlignH->SetText(csH);
	}

	if (fVertOffset == (float)(int)fVertOffset) {
		m_pEdtAlignV->SetInt((int)fVertOffset);
	}
	else {
		CString csV;
		csV.Format(L"%.2f", fVertOffset);
		m_pEdtAlignV->SetText(csV);
	}
	
	m_cmbAlignH.SetCurSel(align_h-3);
	m_cmbAlignV.SetCurSel(align_v);





}

void CwatermarksettinDlg::OnWmBtLocationTop()
{


	m_btnFrontView.SetCheck(BST_CHECKED);
	int is_showontop = 0; int unit_type; int align_h; float space_h; int align_v; float space_v;
	m_pDesigner->GetElementPosition(PAGEART_ELEMENT_TYPE_WATERMARK, &is_showontop, &unit_type,
		&align_h, &space_h, &align_v, &space_v);
	m_pDesigner->SetElementPosition(PAGEART_ELEMENT_TYPE_WATERMARK, 1, unit_type,
		align_h, space_h, align_v, space_v);
	m_Preview.UpdateView();
}

void CwatermarksettinDlg::OnWmBtLocationBehind()
{
	if (!m_bInitdone) {
		return;
	}
	m_btnBackView.SetCheck(BST_CHECKED);
	int is_showontop = 0; int unit_type; int align_h; float space_h; int align_v; float space_v;
	m_pDesigner->GetElementPosition(PAGEART_ELEMENT_TYPE_WATERMARK, &is_showontop, &unit_type,
		&align_h, &space_h, &align_v, &space_v);
	m_pDesigner->SetElementPosition(PAGEART_ELEMENT_TYPE_WATERMARK, 0, unit_type,
		align_h, space_h, align_v, space_v);
	m_Preview.UpdateView();
}


void CwatermarksettinDlg::OnReleasedcaptureWmSdOpacity(NMHDR* pNMHDR, LRESULT* pResult)
{
	if (!m_bInitdone) {
		return;
	}
	float fValue = (float)((CSliderCtrl*)GetDlgItem(IDC_WM_SD_OPACITY))->GetPos(),
		fDocValue = fValue / 100.0f;

	float scale = 0; float rotate = 0; float opacity = 0;
	m_pDesigner->GetBasicSettings(PAGEART_ELEMENT_TYPE_WATERMARK, &scale, &rotate, &opacity);
	m_pDesigner->SetBasicSettings(PAGEART_ELEMENT_TYPE_WATERMARK, scale, rotate, fDocValue);

	((CSliderCtrl*)GetDlgItem(IDC_WM_SD_OPACITY))->SetPos(int(fValue));
	m_Preview.UpdateView();
	*pResult = -1;
}

void CwatermarksettinDlg::OnChangeWmText()
{
	if (!m_bInitdone) {
		return;
	}

	
	
	int charset = 0;
	float font_size = 16.f;
	int bUnderline = 0;
	IPDF_Font* pFont = m_pDesigner->GetFontInfo(PAGEART_ELEMENT_TYPE_WATERMARK, &font_size, &charset, &bUnderline);
	CString csFont = m_pDesigner->GetFontName(PAGEART_ELEMENT_TYPE_WATERMARK);
	if (NULL == pFont && m_pDesigner->GetDocument()) {
		
		CAmdEdt_DropItem* pItem = m_cmbFont.GetCurSel();
		int iFont = m_cmbFont.GetItemData(pItem);
		iAmdEdt_FontMapper* pFontMapper = theApp.GetFontMapper();
		if (pFontMapper) {
			LOGFONT* pInfo = pFontMapper->GetFontInfo(iFont);
			pFont = m_pDesigner->GetDocument()->AddWinFont(pInfo, 0, TRUE);
			charset = pInfo->lfCharSet;
			csFont = pInfo->lfFaceName;
		}

	}
	
	int iSize = m_cmbFontSize.GetCurSelItem();
	if (iSize >= 0) {
		int aFontSizes[] = { 8, 9, 10, 11, 12,
		14, 16, 18, 20, 22, 24, 26, 28, 36,
		48, 72 };
		font_size = aFontSizes[iSize];
	}
	if (pFont) {
		m_pDesigner->SetFontInfo(PAGEART_ELEMENT_TYPE_WATERMARK, pFont, csFont, font_size, charset, 0);
	}
	if (m_bUpdate) {
		CString csText = m_pDesigner->GetWatermarkText();
		if (!csText.IsEmpty()) {
			m_Preview.m_bRemoveLast = TRUE;
		}
	}
	CString strContent;
	GetDlgItemText(IDC_WM_TEXT, strContent);
	strContent.Trim();
	CString csSrc = m_pDesigner->GetSourceFilePath(PAGEART_ELEMENT_TYPE_WATERMARK);
	const char* pwd = m_pDesigner->GetPassword(PAGEART_ELEMENT_TYPE_WATERMARK);
	int iPage = m_pDesigner->GetSourceIndex(PAGEART_ELEMENT_TYPE_WATERMARK);
	m_pDesigner->SetSource(PAGEART_ELEMENT_TYPE_WATERMARK, PAGEARTS_SOURCETYPE_TEXT, strContent, csSrc, pwd, iPage);
	m_Preview.UpdateView();
}

void CwatermarksettinDlg::OnWmTextcolor()
{
	if (!m_bInitdone) {
		return;
	}
	CRect rc;
	m_btnSelColor.GetWindowRect(&rc);

	CAmdEdt_ColorPanel panel(this, rc, FALSE);
	panel.m_pCancelModeWnd = this;
	if (IDOK == panel.DoModal()) {
		m_clrText = panel.m_color;
		m_pDesigner->SetBackgroundOrTextColor(PAGEART_ELEMENT_TYPE_WATERMARK, m_clrText);
		m_btnSelColor.SetColor(m_clrText);

		float font_size = 0; int charset = 0; int underline = 0;
		IPDF_Font* pFont = m_pDesigner->GetFontInfo(PAGEART_ELEMENT_TYPE_WATERMARK,
			&font_size, &charset, &underline);
		if (NULL == pFont) {
			SetFont();
		}

		m_Preview.m_bRemoveLast = TRUE;
		m_Preview.UpdateView();
	}

	
}



void CwatermarksettinDlg::OnWmOpenfile(BOOL bSelPDF)
{
	if (!m_bInitdone) {
		return;
	}
	CString csFilter = CAmdEdt_LanguageMgr::LoadString("AmindPDF", bSelPDF ? IDS_PDF_FILTER : IDS_SOURCEFILE_FILTER);
	CFileDialog fileDlg(TRUE,NULL,NULL,
		OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT | OFN_FILEMUSTEXIST,
		csFilter,this);
	if (::GetVersion() >= 5) {
		fileDlg.m_ofn.lStructSize = 88;
	}
	if (IDOK == fileDlg.DoModal()){
		CString csFileName = fileDlg.GetPathName();
		BOOL bPDF = FALSE;
		CStringA csPwd = "";
		int nPos = csFileName.ReverseFind(L'.');
		if (nPos > 0) {
			CString csExt = csFileName.Right(csFileName.GetLength() - nPos - 1);
			if (0 == csExt.CompareNoCase(L"pdf")) {
				bPDF = TRUE;

				IPDF_Document* pPDDoc = PDSDK_NewDocument();
				if (pPDDoc) {
					int n = pPDDoc->Open(csFileName);
					if (PDF_OPEN_ERROR_PASSWORD == n) {
						CString csTitle = csFileName;
						CString csFile = csFileName;
						int nPos2 = csFile.ReverseFind(L'\\');
						if (nPos2 > 0) {
							csTitle = csFile.Right(csFile.GetLength() - nPos2 - 1);
							CPDFPT_DlgPassword dlg;
							dlg.Init(csFile, csTitle, L"", L"");
							if (IDOK == dlg.DoModal()) {
								CStringA csTemp = _UnicodeToUtf8(dlg.m_csPassword);
								pPDDoc->InputPassword(csTemp);
								int nRet = pPDDoc->Open(csFileName, 0);
								if (nRet == PDF_OPEN_ERROR_SUCCESS) {
									csPwd = csTemp;
								}
							}
							else {
								pPDDoc->Close();
							}
							m_nPDFSoucePages = pPDDoc->GetPageCount();
							
						}
					}
					else if(PDF_OPEN_ERROR_SUCCESS == 0){
						m_nPDFSoucePages = pPDDoc->GetPageCount();
						pPDDoc->Close();
					}
					PDSDK_ReleaseDocument(pPDDoc);
				}
			}
		}
		const char* pszPwd = NULL;
		if (bPDF && !csPwd.IsEmpty()) {
			pszPwd = (LPCSTR)csPwd;
		}
		m_pDesigner->SetSource(PAGEART_ELEMENT_TYPE_WATERMARK, 
			bPDF ? PAGEARTS_SOURCETYPE_PDF : PAGEARTS_SOURCETYPE_IMGAGE, 
			NULL, csFileName, pszPwd, 0);
		if (bPDF) {
			SetDlgItemText(IDC_EDIT_PDF, fileDlg.GetPathName());
			
			SetDlgItemInt(IDC_EDIT_SOURE_PAGENO, 1);
			m_Preview.SetCurPageView(m_iCurPreView);
			CString csPages;
			csPages.Format(L"/ %d", m_nPDFSoucePages);
			SetDlgItemText(IDC_STATIC_PAGECOUNT, csPages);
			

			LoadDemoPDFView();
		}
		else {
			SetDlgItemText(IDC_EDIT_IMG, fileDlg.GetPathName());
		}
		m_Preview.m_bRemoveLast = TRUE;
		m_Preview.UpdateView();
		InvalidateDemoView();
	}
}

void CwatermarksettinDlg::OnSelchangeWmCbFontname()
{
	if (!m_bInitdone) {
		return;
	}
	CString strFontName;
	GetDlgItemText(IDC_WM_CB_FONTNAME, strFontName);

	
	










	int iFont = m_cmbFont.GetItemData(m_cmbFont.GetCurSel());
	IPDF_Font* pNewFont = NULL;
	iAmdEdt_FontMapper* pFontMapper = theApp.GetFontMapper();
	if (pFontMapper) {
		LOGFONT* pLogFont = pFontMapper->GetFontInfo(iFont);
		pNewFont = m_pDesigner->GetDocument()->AddWinFont(pLogFont, 0, TRUE);
		CString csFont = pLogFont->lfFaceName;

		if (pNewFont) {
			float font_size = 0; int charset = 0; int underline = 0;
			IPDF_Font* pFont = m_pDesigner->GetFontInfo(PAGEART_ELEMENT_TYPE_WATERMARK,
				&font_size, &charset, &underline);

			m_pDesigner->SetFontInfo(PAGEART_ELEMENT_TYPE_WATERMARK, pNewFont, csFont,
				font_size, charset, underline);
			m_Preview.m_bRemoveLast = TRUE;
			m_Preview.UpdateView();
		}
	}
	
}

void CwatermarksettinDlg::OnSelchangeWmCbFontsize()
{
	if (!m_bInitdone) {
		return;
	}
	
	CString strFontSize;
	
	m_cmbFontSize.GetLBText(m_cmbFontSize.GetCurSelItem(), strFontSize);

	float font_size = 0; int charset = 0; int underline = 0;
	IPDF_Font* pFont = m_pDesigner->GetFontInfo(PAGEART_ELEMENT_TYPE_WATERMARK,
		&font_size, &charset, &underline);
	m_pDesigner->SetFontInfo(PAGEART_ELEMENT_TYPE_WATERMARK, pFont,NULL,
		_ttoi(strFontSize) * 1.0f, charset, underline);
	m_Preview.m_bRemoveLast = TRUE;
	m_Preview.UpdateView();
}




void CwatermarksettinDlg::OnOK()
{
	
}

LRESULT CwatermarksettinDlg::OnPageRangeChanged(WPARAM wParam, LPARAM lParam)
{
	if (GetFocus() == GetDlgItem(IDCANCEL))
		return TRUE;


	return TRUE;
}

LRESULT CwatermarksettinDlg::OnPositionChanged(WPARAM wParam, LPARAM lParam)
{
	
	
	return TRUE;
}

void CwatermarksettinDlg::OnCancel()
{
	
	CDialog::OnCancel();
}

void CwatermarksettinDlg::CheckRotation(UINT nid)
{
	
}

void CwatermarksettinDlg::OnCok()
{
	
	if (m_btnText.GetCheck() == BST_CHECKED) {
		CString strContent;
		GetDlgItemText(IDC_WM_TEXT, strContent);
		if (!strContent.IsEmpty()) {
			m_pDesigner->SetSource(PAGEART_ELEMENT_TYPE_WATERMARK, PAGEARTS_SOURCETYPE_TEXT, strContent,
				NULL, NULL, -1);
		}
		else {
			return;
		}
	}
	else{
		const wchar_t* pszFile = m_pDesigner->GetSourceFilePath(PAGEART_ELEMENT_TYPE_WATERMARK);
		if (pszFile) {
			HANDLE hFind;
			WIN32_FIND_DATA findFileData;
			hFind = FindFirstFile(pszFile, &findFileData);
			if (hFind == INVALID_HANDLE_VALUE)
			{
				CString csWarning = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_FILENOTEXISTING);
				
				CString csTitle;
				CAmdEdt_PromptDlg dlg(csTitle, csWarning, NULL);
				int n = dlg.DoModal();
				if (IDNO == n)
					return;
				CDialog::OnCancel();
				return;
			}
		}
	}
	
	
	








	CDialog::OnOK();

	
}

INT_PTR CwatermarksettinDlg::DoModal()
{
	if (NULL == m_pDesigner) {
		return 0;
	}

	BOOL bExist = FALSE;
	IPDF_Document* pPDDoc = m_pDesigner->GetDocument();
	if (pPDDoc) {
		CWnd* pMF = AfxGetMainWnd();
		CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_FIND_WM);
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
			if (m_pDesigner->IsExistWatermark(i, 1)) {
				bExist = TRUE;
				break;
			}
		}
	}

	if (!m_bUpdate) {
		if (bExist) {
			CWatermarkExistDlg dlg;
			dlg.m_csElementName = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PAGEDESIGN_WATERMARK);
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



void CwatermarksettinDlg::OnChangeWmEtRotation()
{
	if (!m_bInitdone)	return;
	CString csR;
	GetDlgItemText(IDC_EDIT_ROTATION, csR);
	if (csR.IsEmpty()) {
		return;
	}
	float fRotation = _wtof(csR);
	if (fRotation < -100000.0f){
		fRotation = -100000.0f;
	}
	if (fRotation > 100000.0f){
		fRotation = 100000.0f;
	}

	float scale = 0; float rotate = 0; float opacity = 0;
	m_pDesigner->GetBasicSettings(PAGEART_ELEMENT_TYPE_WATERMARK, &scale, &rotate, &opacity);
	if (::_EqualF(fRotation, rotate)) {
		return;
	}
	m_pDesigner->SetBasicSettings(PAGEART_ELEMENT_TYPE_WATERMARK, scale, fRotation, opacity);

	float font_size = 0; int charset = 0; int underline = 0;
	IPDF_Font* pFont = m_pDesigner->GetFontInfo(PAGEART_ELEMENT_TYPE_WATERMARK,
		&font_size, &charset, &underline);
	if (NULL == pFont) {
		SetFont();
	}
	
	if (::_EqualF(45.0f, fRotation))	
		CheckRotation(IDC_RADIO_45);
	else if (::_EqualF(-45.0f, fRotation))	
		CheckRotation(IDC_RADIO_452);
	else if (::_EqualF(0.0f, fRotation))	
		CheckRotation(IDC_RADIO_0);
	else										
		CheckRotation(IDC_RADIO_CUSTOM);

	m_Preview.UpdateView();
}

void CwatermarksettinDlg::OnEditchangeWmCbFontsize()
{
	
	if (!m_bInitdone)	return;
	float fFontSize = GetDlgItemInt(IDC_WM_CB_FONTSIZE) * 1.0f;
	if (fFontSize <= 0)
		fFontSize = 8;
	SetDlgItemInt(IDC_WM_CB_FONTSIZE, (int)fFontSize);
	CComboBox* pEdit = ((CComboBox*)GetDlgItem(IDC_WM_CB_FONTSIZE));
	int nEnd = pEdit->GetWindowTextLength();
	pEdit->SetEditSel(nEnd, nEnd);

	float font_size = 0; int charset = 0; int underline = 0;
	IPDF_Font* pFont = m_pDesigner->GetFontInfo(PAGEART_ELEMENT_TYPE_WATERMARK,
		&font_size, &charset, &underline);
	m_pDesigner->SetFontInfo(PAGEART_ELEMENT_TYPE_WATERMARK, pFont,NULL,
		fFontSize, charset, underline);

	m_Preview.UpdateView();
}

BOOL CwatermarksettinDlg::PreTranslateMessage(MSG* pMsg)
{
	m_TipCtrl.RelayEvent(pMsg);
	



























	if (WM_SYSKEYDOWN == pMsg->message && pMsg->wParam == VK_MENU) {
		return TRUE;
	}
	return CDialogEx::PreTranslateMessage(pMsg);
}

BOOL CwatermarksettinDlg::_IsLastLeftTabOrder(void)
{
	UINT uID = GetFocus()->GetDlgCtrlID();
	return (uID == IDC_WM_BT_LOCATION_BEHIND) ||
		(uID == IDC_WM_BT_LOCATION_TOP);
}

void CwatermarksettinDlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	if (!m_bInitdone) {
		return;
	}
	CSliderCtrl* pSlider = &m_ctlOpacity;
	if (pSlider == (CSliderCtrl*)pScrollBar){
		float fValue = (float)pSlider->GetPos();
		float fDocValue = fValue / 100.0f;

		float scale = 0; float rotate = 0; float opacity = 0;
		m_pDesigner->GetBasicSettings(PAGEART_ELEMENT_TYPE_WATERMARK, &scale, &rotate, &opacity);
		if (::_EqualF(fDocValue, opacity)) {
			return;
		}
		m_pDesigner->SetBasicSettings(PAGEART_ELEMENT_TYPE_WATERMARK, scale, rotate, fDocValue);
		CString csOp;
		csOp.Format(L"%d", pSlider->GetPos());
		csOp += L"%";
	
		
		float font_size = 0; int charset = 0; int underline = 0;
		IPDF_Font* pFont = m_pDesigner->GetFontInfo(PAGEART_ELEMENT_TYPE_WATERMARK,
			&font_size, &charset, &underline);
		if (NULL == pFont) {
			SetFont();
		}
		m_Preview.UpdateView();
	}
	CDialog::OnHScroll(nSBCode, nPos, pScrollBar);
}
void CwatermarksettinDlg::OnWMPageRange()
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
	m_pDesigner->GetPageRange(PAGEART_ELEMENT_TYPE_WATERMARK,
		&start_page, &end_page, &bOddPagesOnly, &bEvenPagesOnly);
	dlg.SetPageRange(start_page, end_page, bOddPagesOnly, bEvenPagesOnly);
	CRect rcBtn;
	m_btnPageRange.GetWindowRect(&rcBtn);
	dlg.m_rcShow = rcBtn;
	dlg.DoModal();
	if (dlg.m_bAllPages){
		
		switch (dlg.m_uSubSet)
		{
		case SS_ALL:
			m_pDesigner->SetPageRange(PAGEART_ELEMENT_TYPE_WATERMARK, -1, -1, 1, 1);
			break;
		case SS_EVEN:
			m_pDesigner->SetPageRange(PAGEART_ELEMENT_TYPE_WATERMARK, -1, -1, 0, 1);
			break;
		case SS_ODD:
			m_pDesigner->SetPageRange(PAGEART_ELEMENT_TYPE_WATERMARK, -1, -1, 1, 0);
			break;
		default:
			m_pDesigner->SetPageRange(PAGEART_ELEMENT_TYPE_WATERMARK, -1, -1, 1, 1);
			break;
		}
	}
	else{
		
		switch (dlg.m_uSubSet)
		{
		case SS_ALL:
			m_pDesigner->SetPageRange(PAGEART_ELEMENT_TYPE_WATERMARK, dlg.m_nFrom - 1, dlg.m_nTo - 1, 1, 1);
			break;
		case SS_EVEN:
			m_pDesigner->SetPageRange(PAGEART_ELEMENT_TYPE_WATERMARK, dlg.m_nFrom - 1, dlg.m_nTo - 1, 0, 1);
			break;
		case SS_ODD:
			m_pDesigner->SetPageRange(PAGEART_ELEMENT_TYPE_WATERMARK, dlg.m_nFrom - 1, dlg.m_nTo - 1, 1, 0);
			break;
		default:
			m_pDesigner->SetPageRange(PAGEART_ELEMENT_TYPE_WATERMARK, dlg.m_nFrom - 1, dlg.m_nTo - 1, 1, 1);
			break;
		}
	}
	
}

void CwatermarksettinDlg::OnWmAppearance()
{
	CWatrermarkApperanceDlg dlg;
	BOOL bFixedPrint = m_pDesigner->IsFixedPrint(PAGEART_ELEMENT_TYPE_WATERMARK);
	dlg.m_bKeepSize = bFixedPrint;
	BOOL bOnScreen = FALSE;
	BOOL bOnPrint = FALSE;
	m_pDesigner->GetApperanceSettings(PAGEART_ELEMENT_TYPE_WATERMARK, &bOnScreen, &bOnPrint);
	dlg.m_bDisplay = bOnScreen;
	dlg.m_bPrinting = bOnPrint;
	
	if (IDOK == dlg.DoModal()){
		if (bFixedPrint){
			if (!dlg.m_bKeepSize){
				GetDlgItem(IDC_WM_BT_LOCATION_BEHIND)->EnableWindow(TRUE);
				GetDlgItem(IDC_WM_BT_LOCATION_TOP)->EnableWindow(TRUE);
				m_pDesigner->SetFixedPrint(PAGEART_ELEMENT_TYPE_WATERMARK, dlg.m_bKeepSize);
			}
			else{
				GetDlgItem(IDC_WM_BT_LOCATION_BEHIND)->EnableWindow(FALSE);
				GetDlgItem(IDC_WM_BT_LOCATION_TOP)->EnableWindow(FALSE);
				OnWmBtLocationTop();
			}
		}
		else
		{
			if (!dlg.m_bKeepSize){
				GetDlgItem(IDC_WM_BT_LOCATION_BEHIND)->EnableWindow(TRUE);
				GetDlgItem(IDC_WM_BT_LOCATION_TOP)->EnableWindow(TRUE);
			}
			else{
				GetDlgItem(IDC_WM_BT_LOCATION_BEHIND)->EnableWindow(FALSE);
				GetDlgItem(IDC_WM_BT_LOCATION_TOP)->EnableWindow(FALSE);
		
				_CheckButton(IDC_WM_BT_LOCATION_TOP);
				_UncheckButton(IDC_WM_BT_LOCATION_BEHIND);
				OnWmBtLocationTop();
				m_pDesigner->SetFixedPrint(PAGEART_ELEMENT_TYPE_WATERMARK, dlg.m_bKeepSize);
			}
		}
		m_pDesigner->SetApperanceSettings(PAGEART_ELEMENT_TYPE_WATERMARK, 
			dlg.m_bDisplay, dlg.m_bPrinting);
	}
}

void	CwatermarksettinDlg::_aPuckerDialog(BOOL bPucker)
{
	
}

void CwatermarksettinDlg::OnWMShowPreview()
{
}

void CwatermarksettinDlg::OnDeleteWMSet()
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
void CwatermarksettinDlg::OnBtnMultiple() {
	CMultiplDlg dlg;
	dlg.m_csOp = m_bUpdate ? "update-wm" : "add-wm";
	dlg.m_nBatchType = TYPE_BATCH_WM;
	dlg.SetPageDesigner(m_pDesigner);
	dlg.DoModal();
}
void CwatermarksettinDlg::OnSaveWMSet()
{
	CSaveArtSettingDlg dlg;
	if (IDOK != dlg.DoModal()) {
		return;
	}
	
	TCHAR sSaveName[MAX_PATH] = { 0 };
	_tcscpy(sSaveName, (LPCWSTR)dlg.m_csName);
	if (_tcscmp(sSaveName, _T("")) == 0){
		return;
	}
	
	CAmdEdt_DropItem* pItem = NULL;
	int err = m_cmbTempl.FindString(0, sSaveName);
	if (err == CB_ERR){
		pItem = m_cmbTempl.AddString(sSaveName);
	
	}
	else{
		CString csPrompt = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PAGEDESIGN_ALREADYSET);
		CString csTitle;
		CAmdEdt_PromptDlg dlg(csTitle, csPrompt, NULL);
		int n = dlg.DoModal();
		if (IDCANCEL == n){
			return;
		}
	}
	m_btnDelTempl.EnableWindow(TRUE);
	
	
	
	TCHAR sAppDataPath[MAX_PATH];
	if (SHGetSpecialFolderPath(NULL, sAppDataPath, CSIDL_APPDATA, TRUE) == FALSE){
		return;
	}
	TCHAR tchProfileFile[MAX_PATH] = { 0 };
	_stprintf(tchProfileFile, _T("%s\\%s"), sAppDataPath, WATER_MARK);
	int res = SHCreateDirectory(NULL, tchProfileFile);
	BOOL bContinue = (ERROR_SUCCESS == res || ERROR_FILE_EXISTS == res || ERROR_ALREADY_EXISTS == res);
	if (!bContinue) {
		return;
	}

	_tcscat(tchProfileFile, _T("\\"));
	_tcscat(tchProfileFile, sSaveName);
	_tcscat(tchProfileFile, _T(".xml"));
	HANDLE hFile = CreateFile(tchProfileFile, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
	if (hFile == INVALID_HANDLE_VALUE || hFile == NULL){
		return;
	}
	CloseHandle(hFile);

	
	
	iAmd_XmlElement* pRoot = PDSDK_NewXmlElement("Watermark", "Watermark");
	if (pRoot) {
		int nType = PAGEARTS_SOURCETYPE_TEXT;

		if (m_btnText.GetCheck() != BST_CHECKED) {
			nType = m_pDesigner->GetSourceType(PAGEART_ELEMENT_TYPE_WATERMARK);
		}
		pRoot->SetAttrValueInt("Type", nType);
		float fAbScale = 0;
		pRoot->SetAttrValueFloat("AbsoluteScale", fAbScale);
		
		if (nType == PAGEARTS_SOURCETYPE_TEXT) {
			CString csText;
			GetDlgItemText(IDC_WM_TEXT, csText);
			pRoot->SetAttrValueUnicode("Text", csText);
			CAmdEdt_DropItem* pItem  = m_cmbFont.GetCurSel();
			if (pItem) {
				int iFont = m_cmbFont.GetItemData(pItem);
				iAmdEdt_FontMapper* pFontMapper = theApp.GetFontMapper();
				if (pFontMapper) {
					LOGFONTW* pLogFont = pFontMapper->GetFontInfo(iFont);
					if (pLogFont) {
						pRoot->SetAttrValueUnicode("FontName", pLogFont->lfFaceName);
					}
					
				}
			}
			int iSizeSel = m_cmbFontSize.GetCurSelItem();
			if (iSizeSel >= 0) {
				
				
				CAmdEdt_DropItem* pItem = m_cmbFontSize.GetCurSel();
				int size = m_cmbFontSize.GetItemData(pItem);
				pRoot->SetAttrValueInt("FontSize", size);
			}
			pRoot->SetAttrValueInt("clrText", m_clrText);
		}
		else {
			CString csFile;
			
			if (nType == PAGEARTS_SOURCETYPE_PDF) {
				GetDlgItemText(IDC_EDIT_PDF, csFile);
				pRoot->SetAttrValueUnicode("FileName", csFile);
				pRoot->SetAttrValueUnicode("Password", m_pDesigner->GetSourceFilePath(PAGEART_ELEMENT_TYPE_WATERMARK));
				pRoot->SetAttrValueInt("PageIndex", m_pDesigner->GetSourceIndex(PAGEART_ELEMENT_TYPE_WATERMARK));
			}
			else if (nType == PAGEARTS_SOURCETYPE_IMGAGE) {
				GetDlgItemText(IDC_EDIT_IMG, csFile);
				pRoot->SetAttrValueUnicode("FileName", csFile);
			}
		
		}
		
	
		pRoot->SetAttrValueFloat("RelativeScale", m_ctlScale.GetPos());
		pRoot->SetAttrValueFloat("IsRelativeSacle", TRUE);
		pRoot->SetAttrValueFloat("Opacity", m_ctlOpacity.GetPos());
		
		
		
		int nR = m_pEdtRotate->GetInt();
		pRoot->SetAttrValueFloat("Rotation", (float)nR);

		pRoot->SetAttrValueInt("OnTop", m_btnFrontView.GetCheck() == BST_CHECKED);

		BOOL bOnScreen = FALSE;
		BOOL bOnPrint = FALSE;
		m_pDesigner->GetApperanceSettings(PAGEART_ELEMENT_TYPE_WATERMARK, &bOnScreen, &bOnPrint);

		pRoot->SetAttrValueInt("OnPrint", bOnPrint);
		pRoot->SetAttrValueInt("OnScreen", bOnScreen);
		pRoot->SetAttrValueInt("FixedPrint", m_pDesigner->IsFixedPrint(PAGEART_ELEMENT_TYPE_WATERMARK));

		
		int is_showontop = 0; int unit_type; int align_h; float space_h; int align_v; float space_v;
		m_pDesigner->GetElementPosition(PAGEART_ELEMENT_TYPE_WATERMARK, &is_showontop, &unit_type,
			&align_h, &space_h, &align_v, &space_v);

		pRoot->SetAttrValueInt("Unit", unit_type);
		pRoot->SetAttrValueInt("HorizAlign", align_h);
		pRoot->SetAttrValueFloat("HorizValue", space_h);
		pRoot->SetAttrValueInt("VertAlign", align_v);
		pRoot->SetAttrValueFloat("VertValue", space_v);

		
		int start_page = -1;
		int end_page = -1;
		int bOddPagesOnly = 0;
		int bEvenPagesOnly = 0;
		m_pDesigner->GetPageRange(PAGEART_ELEMENT_TYPE_WATERMARK,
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
	CString* pStr = (CString*)m_cmbTempl.GetItemData(pItem);
	if (NULL != pStr){
		delete pStr;
		pStr = NULL;
	}
	m_cmbTempl.SetItemData(pItem, (DWORD_PTR)new CString(tchProfileFile));
	m_cmbTempl.SetCurSel(pItem);
}

void CwatermarksettinDlg::SetDefault()
{
	
}

void CwatermarksettinDlg::OnSelChangeSetting()
{
	if (!m_bInitdone) {
		return;
	}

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
			ShowSourceArea(nType);
			if (nType == PAGEARTS_SOURCETYPE_TEXT) {
				
				CString csText = pRoot->GetAttrValue("Text");
				SetDlgItemText(IDC_WM_TEXT, csText);
				m_btnText.SetCheck(BST_CHECKED);
				m_pDesigner->SetSource(PAGEART_ELEMENT_TYPE_WATERMARK,
					nType, csText, NULL, NULL, 0);

				
				COLORREF clrText = pRoot->GetAttrInt("clrText");
				
				m_clrText = clrText;
				m_btnSelColor.SetColor(clrText);
				
				IPDF_Font* pFont = NULL;
				CString csFontName = pRoot->GetAttrValue("FontName");
				int charset = 0;
				iAmdEdt_FontMapper* pFontMapper = theApp.GetFontMapper();
				if (pFontMapper) {
					int nFonts = pFontMapper->GetFontCount();
					for (int i = 0; i < nFonts; i++) {
						LOGFONTW* pLogFont = pFontMapper->GetFontInfo(i);
						if (pLogFont && 0 ==csFontName.CompareNoCase(pLogFont->lfFaceName)) {
							m_cmbFont.SetCurSel(i);
							charset = pLogFont->lfCharSet;
							pFont = m_pDesigner->GetDocument()->AddWinFont(pLogFont, 0, TRUE);
							break;
						}
					}
				}
				int fontsize = pRoot->GetAttrInt("FontSize");
				int nItems = m_cmbFontSize.GetCount();
				for (int i = 0; i < nItems; i++) {
					CAmdEdt_DropItem* p = m_cmbFontSize.GetItem(i);
					int size = m_cmbFontSize.GetItemData(p);
					if (size == fontsize) {
						m_cmbFontSize.SetCurSel(i);
						break;
					}
				}

				m_pDesigner->SetFontInfo(PAGEART_ELEMENT_TYPE_WATERMARK, pFont, csFontName, fontsize, charset, 0);
				m_pDesigner->SetBackgroundOrTextColor(PAGEART_ELEMENT_TYPE_WATERMARK, clrText);

			
			
			

			}
			else {
				CString csFile = pRoot->GetAttrValue("FileName");
				if (csFile.IsEmpty()) {
					CString csPrompt = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_FILENOTEXISTING);
					
					CString csTitle;
					CAmdEdt_PromptDlg dlg(csTitle, csPrompt, NULL);
					dlg.DoModal();
					return;
				}
				CFile file;
				if (file.Open(csFile, CFile::modeRead)) {
					file.Close();
					BOOL bPDF = FALSE;
					int nPos = csFile.ReverseFind(L'.');
					if (nPos > 0) {
						CString csExt = csFile.Right(csFile.GetLength() - nPos - 1);
						if (0 == csExt.CompareNoCase(L"pdf")) {
							bPDF = TRUE;
						}
					}

					SetDlgItemText(bPDF ? IDC_EDIT_PDF: IDC_EDIT_IMG, csFile);
					CStringA csTemp = "";
					int iPage = 0;
					if (nType == PAGEARTS_SOURCETYPE_PDF) {
						CString csPwd = pRoot->GetAttrValue("Password");
						csTemp = _UnicodeToUtf8(csPwd);
						iPage = pRoot->GetAttrInt("PageIndex");
						SetDlgItemInt(IDC_EDIT_SOURE_PAGENO, iPage + 1);
					}
					

					const char* pwd = NULL;
					if (!csTemp.IsEmpty()) {
						pwd = (LPCSTR)pwd;
					}
					m_pDesigner->SetSource(PAGEART_ELEMENT_TYPE_WATERMARK,
						nType, NULL, csFile, pwd, iPage);
				}
				else {
					CString csPrompt = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_FILENOTEXISTING);
					
					CString csTitle;
					CAmdEdt_PromptDlg dlg(csTitle, csPrompt, NULL);
					dlg.DoModal();
					return;
				}
				
			}
			
			int n = pRoot->GetAttrFloat("RelativeScale");
			m_ctlScale.SetPos(n);
			
		
		
		
		
			m_pEdtScale->SetInt(n);

			BOOL bCustomR = FALSE;
			float rotate = pRoot->GetAttrFloat("Rotation");
		
		
		
			if (rotate == 0.f) {
				m_cmbRotation.SetCurSel(0);
			}
			else if (rotate == 45.f) {
				m_cmbRotation.SetCurSel(1);
			}
			else if (rotate == -45.f) {
				m_cmbRotation.SetCurSel(2);
			}
			else if (rotate == -90.f) {
				m_cmbRotation.SetCurSel(3);
			}
			else {
				bCustomR = TRUE;
			}
			m_pEdtRotate->SetFloat(rotate);
			

			float opacity = pRoot->GetAttrFloat("Opacity");
			m_ctlOpacity.SetPos((int)opacity);
		
		
		
			m_pEdtOpacity->SetInt((int)opacity);
			m_pDesigner->SetBasicSettings(PAGEART_ELEMENT_TYPE_WATERMARK, -n/100.f, rotate, opacity);

			
			BOOL is_showontop = pRoot->GetAttrInt("OnTop");
			if (is_showontop){
				m_btnFrontView.SetCheck(BST_CHECKED);
			}
			else{
				m_btnBackView.SetCheck(BST_CHECKED);
			}
			BOOL bOnPrint = pRoot->GetAttrFloat("OnPrint");
			BOOL bOnScreen = pRoot->GetAttrFloat("OnScreen");
			BOOL bFixedPrint = pRoot->GetAttrFloat("FixedPrint");
			if (bFixedPrint){
			
			
			
			}
			else{
			
			
			}
			m_pDesigner->SetApperanceSettings(PAGEART_ELEMENT_TYPE_WATERMARK, bOnScreen, bOnPrint);

			int unit_type = pRoot->GetAttrInt("Unit");
			int align_h = pRoot->GetAttrInt("HorizAlign");
			int align_v = pRoot->GetAttrInt("VertAlign");
			float space_h = pRoot->GetAttrFloat("HorizValue");
			float space_v = pRoot->GetAttrFloat("VertValue");

			float fUserUnit = 1.f;
			IPDF_Document* pPDDoc = m_pDesigner->GetDocument();
			if (pPDDoc) {
				IPDF_Page* pPage = pPDDoc->GetPage(m_iCurPreView);
				if (pPage) {
					fUserUnit = pPage->GetUnit();
				}
			}
			m_cmbUnits.SetCurSel(unit_type);

			float fHorizOffset = gDocUnit2UIUnit(space_h, fUserUnit, unit_type);
			float fVertOffset = gDocUnit2UIUnit(space_v, fUserUnit, unit_type);

		
		
		
			m_pEdtAlignH->SetFloat(fHorizOffset);
		
		
			m_pEdtAlignV->SetFloat(fVertOffset);
			m_pDesigner->SetElementPosition(PAGEART_ELEMENT_TYPE_WATERMARK, is_showontop
				, unit_type, align_h, fHorizOffset, align_v, fVertOffset);

			
			BOOL bEven = pRoot->GetAttrInt("Even");
			BOOL bOdd = pRoot->GetAttrInt("Odd");
			int nStart = pRoot->GetAttrInt("Start");
			int nEnd = pRoot->GetAttrInt("End");
			m_pDesigner->SetPageRange(PAGEART_ELEMENT_TYPE_WATERMARK, nStart, nEnd, bOdd, bEven);

			m_Preview.m_bRemoveLast = TRUE;
			m_Preview.UpdateView();


			if (nType == PAGEARTS_SOURCETYPE_TEXT) {
				m_btnText.SetCheck(BST_CHECKED);
				OnBnClickedBtnText();
			}
			else if (nType == PAGEARTS_SOURCETYPE_PDF) {
				m_btnPDF.SetCheck(BST_CHECKED);
				OnBnClickedBtnPdf();
			}
			else if (nType == PAGEARTS_SOURCETYPE_IMGAGE) {
				m_btnImg.SetCheck(BST_CHECKED);
				OnBnClickedBtnImage();
			}
			

		}
		delete[] pBuf;
	}

}


void CwatermarksettinDlg::OnClose()
{
	
	__super::OnClose();
}

HBRUSH CwatermarksettinDlg::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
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
	}
	else if (nCtlColor == CTLCOLOR_EDIT) {
		
		
		pDC->SetTextColor(pSkinMgr->m_clrText91.ToCOLORREF());
		return CSkinMgr::Get()->ApplyDlgField(pDC, pWnd->IsWindowEnabled());
	}
	else if (nCtlColor == CTLCOLOR_BTN) {
		
		return (HBRUSH)::GetStockObject(WHITE_BRUSH);
	}

	if (NULL == m_hBgBrush) {
		m_hBgBrush = ::CreateSolidBrush(pSkinMgr->m_clrDlgBg.ToCOLORREF());
	}
	return m_hBgBrush;
}



void CwatermarksettinDlg::OnDestroy()
{
	if (m_pDesigner) {
		m_pDesigner->SetPreviewMode(FALSE);
	}
	int n = m_lsWMIcons.GetSize();
	for (int i = 0; i < n; i++) {
		IPDF_DIBitmap* p = m_lsWMIcons[i];
		if (p) {
			p->Release();
		}
	}
	m_lsWMIcons.RemoveAll();
	n = m_lsTemplIcons.GetSize();
	for (int i = 0; i < n; i++) {
		IPDF_DIBitmap* p = m_lsTemplIcons[i];
		if (p) {
			p->Release();
		}
	}
	m_lsTemplIcons.RemoveAll();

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
	if (m_pEdtRotate) {
		m_pEdtRotate->DestroyWindow();
		delete m_pEdtRotate;
		m_pEdtRotate = NULL;
	}
	if (m_pEdtScale) {
		m_pEdtScale->DestroyWindow();
		delete m_pEdtScale;
		m_pEdtScale = NULL;
	}
	if (m_pEdtOpacity) {
		m_pEdtOpacity->DestroyWindow();
		delete m_pEdtOpacity;
		m_pEdtOpacity = NULL;
	}
	if (m_pEdtAlignH) {
		m_pEdtAlignH->DestroyWindow();
		delete m_pEdtAlignH;
		m_pEdtAlignH = NULL;
	}
	if (m_pEdtAlignV) {
		m_pEdtAlignV->DestroyWindow();
		delete m_pEdtAlignV;
		m_pEdtAlignV = NULL;
	}
	






	CDialogEx::OnDestroy();
}


void CwatermarksettinDlg::OnBnClickedBtnText()
{
	if (!m_bInitdone) {
		return;
	}
	ShowSourceArea(PAGEARTS_SOURCETYPE_TEXT);
	if (BST_CHECKED == m_btnText.GetCheck()) {
		CString csCon;
		CString strContent;
		GetDlgItemText(IDC_WM_TEXT, strContent);

		CString csFile = m_pDesigner->GetSourceFilePath(PAGEART_ELEMENT_TYPE_WATERMARK);
		CStringA pwd = m_pDesigner->GetPassword(PAGEART_ELEMENT_TYPE_WATERMARK);
		int iPage = m_pDesigner->GetSourceIndex(PAGEART_ELEMENT_TYPE_WATERMARK);
		m_pDesigner->SetSource(PAGEART_ELEMENT_TYPE_WATERMARK, PAGEARTS_SOURCETYPE_TEXT, strContent, csFile, pwd, iPage);

		float font_size = 0; int charset = 0; int underline = 0;
		IPDF_Font* pFont = m_pDesigner->GetFontInfo(PAGEART_ELEMENT_TYPE_WATERMARK,
			&font_size, &charset, &underline);
		if (NULL == pFont) {
			SetFont();
		}
		m_Preview.m_bRemoveLast = TRUE;
		m_Preview.UpdateView();
	}
}


void CwatermarksettinDlg::OnBnClickedBtnImage()
{
	if (!m_bInitdone) {
		return;
	}
	ShowSourceArea(PAGEARTS_SOURCETYPE_IMGAGE);
	if (BST_CHECKED == m_btnImg.GetCheck()) {
		CString csSrc = m_pDesigner->GetSourceFilePath(PAGEART_ELEMENT_TYPE_WATERMARK);
		CString csCon = m_pDesigner->GetWatermarkText();
		
		CString csExt1 = L"";
		if (!csSrc.IsEmpty()) {
			int nPos = csSrc.ReverseFind(L'.');
			if (nPos > 0) {
				csExt1 = csSrc.Right(csSrc.GetLength() - nPos - 1);
				if (0 == csExt1.CompareNoCase(L"pdf")) {
					m_pDesigner->SetSource(PAGEART_ELEMENT_TYPE_WATERMARK,
						PAGEARTS_SOURCETYPE_IMGAGE,
						csCon, L"", "", -1);
				}
			}
			
		}
		
		
		
		CString csFile;
		GetDlgItemText(IDC_EDIT_IMG, csFile);
		
		if (!csFile.IsEmpty() ) {
			m_pDesigner->SetSource(PAGEART_ELEMENT_TYPE_WATERMARK,
				PAGEARTS_SOURCETYPE_IMGAGE,
				L"", csFile, "", 0);
			
		}
		m_Preview.m_bRemoveLast = TRUE;
		m_Preview.UpdateView();
	}
	InvalidateDemoView();
}


void CwatermarksettinDlg::OnBnClickedBtnPdf()
{
	if (!m_bInitdone) {
		return;
	}
	ShowSourceArea(PAGEARTS_SOURCETYPE_PDF);
	if (BST_CHECKED == m_btnPDF.GetCheck()) {
		CString csSrc = m_pDesigner->GetSourceFilePath(PAGEART_ELEMENT_TYPE_WATERMARK);
		const char* pwd = m_pDesigner->GetPassword(PAGEART_ELEMENT_TYPE_WATERMARK);
		int iPage = m_pDesigner->GetSourceIndex(PAGEART_ELEMENT_TYPE_WATERMARK);
		BOOL bPDF = FALSE;
		int nPos = csSrc.ReverseFind(L'.');
		if (nPos > 0) {
			CString csExt = csSrc.Right(csSrc.GetLength() - nPos - 1);
			if (0 == csExt.CompareNoCase(L"pdf")) {
				bPDF = TRUE;
			}
		}
		
		CString csCon = m_pDesigner->GetWatermarkText();
		if (bPDF) {
			m_pDesigner->SetSource(PAGEART_ELEMENT_TYPE_WATERMARK,
				PAGEARTS_SOURCETYPE_PDF,
				csCon, csSrc, pwd, iPage);
		}
		else {
			m_pDesigner->SetSource(PAGEART_ELEMENT_TYPE_WATERMARK,
				PAGEARTS_SOURCETYPE_PDF,
				csCon, L"", "", -1);
		}

		
		CString csFile;
		GetDlgItemText(IDC_EDIT_PDF, csFile);
		if (!csFile.IsEmpty() && 0 != csFile.Compare(csSrc)) {
			BOOL bPDF2 = FALSE;
			int nPos = csFile.ReverseFind(L'.');
			if (nPos > 0) {
				CString csExt = csFile.Right(csFile.GetLength() - nPos - 1);
				if (0 == csExt.CompareNoCase(L"pdf")) {
					bPDF2 = TRUE;
				}
			}
			if (bPDF2) {
				m_pDesigner->SetSource(PAGEART_ELEMENT_TYPE_WATERMARK,
					PAGEARTS_SOURCETYPE_PDF,
					L"", csFile, "", iPage);
				LoadDemoPDFView();
				
			}
			
		}
		InvalidateDemoView();
		m_Preview.m_bRemoveLast = TRUE;
		m_Preview.UpdateView();
	}
}


void CwatermarksettinDlg::OnBnClickedBtnSelImg()
{
	OnWmOpenfile(FALSE);
}


void CwatermarksettinDlg::OnBnClickedBtnSelPdf()
{
	OnWmOpenfile(TRUE);
}
LRESULT CwatermarksettinDlg::OnSelchangeCombo(WPARAM wParam, LPARAM lParam)
{
	
	
	
	if (!m_bInitdone) {
		return 0;
	}
	int ctrlID = (int)wParam;
	switch (ctrlID) {
	case IDC_COMBO_SETTEINGS:
		OnSelChangeSetting();
		break;
	case IDC_COMBO_BGSCALE:
	{
		CAmdEdt_DropItem* p = m_cmbRotation.GetCurSel();
		if (p) {
			int s = p->GetItemData();
			int rs[] = { 45, 0, -45, -90 };
			
			int r = rs[s];
			m_pEdtRotate->SetInt(r);
			
			float scale = 0; float rotate = 0; float opacity = 0;
			m_pDesigner->GetBasicSettings(PAGEART_ELEMENT_TYPE_WATERMARK, &scale, &rotate, &opacity);
			m_pDesigner->SetBasicSettings(PAGEART_ELEMENT_TYPE_WATERMARK, scale, r, opacity);
			
			
			m_Preview.UpdateView();
		}
		
	}
	break;
	case IDC_COMBO_BGOPACITY:
	{
		















	}
	break;
	case IDC_WM_CB_FONTNAME:
		OnSelchangeWmCbFontname();
		break;
	case IDC_WM_CB_FONTSIZE:
		OnSelchangeWmCbFontsize();
		break;
	case IDC_CM_CB_H_FROM:
	case IDC_CM_CB_V_FROM:
	case IDC_CM_CB_VUINT:
	{
		int is_showontop = 0; int unit_type; int align_h; float space_h; int align_v; float space_v;
		m_pDesigner->GetElementPosition(PAGEART_ELEMENT_TYPE_WATERMARK, &is_showontop, &unit_type,
			&align_h, &space_h, &align_v, &space_v);

		align_h = m_cmbAlignH.GetCurSelItem() + 3; 
		align_v = m_cmbAlignV.GetCurSelItem();
		unit_type = m_cmbUnits.GetCurSelItem();

		float dx = m_pEdtAlignH->GetFloat();
		float dy = m_pEdtAlignV->GetFloat();

		float fUserUnit = 1.f;
		IPDF_Document* pPDDoc = m_pDesigner->GetDocument();
		if (pPDDoc) {
			IPDF_Page* pPage = pPDDoc->GetPage(m_iCurPreView);
			if (pPage) {
				fUserUnit = pPage->GetUnit();
			}
		}
		space_h = gUIUnit2DocUnit(dx, fUserUnit, unit_type);
		space_v = gUIUnit2DocUnit(dy, fUserUnit, unit_type);
		m_pDesigner->SetElementPosition(PAGEART_ELEMENT_TYPE_WATERMARK, is_showontop, unit_type,
			align_h, space_h, align_v, space_v);

		m_Preview.UpdateView();

	}
		break;
	default:
		break;
	}
	return 0;
}

void CwatermarksettinDlg::OnTimer(UINT_PTR nIDEvent)
{

	if (1 == nIDEvent) {
		KillTimer(1);
		CString cs;
		GetDlgItemText(IDC_EDIT_SOURE_PAGENO, cs);
		if (cs.IsEmpty()) {
			return;
		}
		

		int nPage = GetDlgItemInt(IDC_EDIT_SOURE_PAGENO);
		int nPageCount = m_nPDFSoucePages;
		if (nPage > nPageCount) {
			nPage = nPageCount;
			SetDlgItemInt(IDC_EDIT_SOURE_PAGENO, nPage);
		}
		if (nPage < 1) {
			nPage = 1;
			SetDlgItemInt(IDC_EDIT_SOURE_PAGENO, 1);
		}

		CString csFile = m_pDesigner->GetSourceFilePath(PAGEART_ELEMENT_TYPE_WATERMARK);
		
		
		m_pDesigner->SetSource(PAGEART_ELEMENT_TYPE_WATERMARK,
			PAGEARTS_SOURCETYPE_PDF,
			NULL, csFile, "", nPage-1);
		m_Preview.UpdateView();

		LoadDemoPDFView();
		InvalidateDemoView();
	}
	else if (2 == nIDEvent) {
		KillTimer(2);
		CString cs = m_pEdtAlignH->GetText();
		if (cs.IsEmpty()) {
			return;
		}
		float f = m_pEdtAlignH->GetFloat();
		
		int is_showontop = 0; int unit_type; int align_h; float space_h; int align_v; float space_v;
		m_pDesigner->GetElementPosition(PAGEART_ELEMENT_TYPE_WATERMARK, &is_showontop, &unit_type,
			&align_h, &space_h, &align_v, &space_v);

		align_h = m_cmbAlignH.GetCurSelItem() + 3;
		align_v = m_cmbAlignV.GetCurSelItem();
		unit_type = m_cmbUnits.GetCurSelItem();
	
	
		float dx = f;

		float fUserUnit = 1.f;
		IPDF_Document* pPDDoc = m_pDesigner->GetDocument();
		if (pPDDoc) {
			IPDF_Page* pPage = pPDDoc->GetPage(m_iCurPreView);
			if (pPage) {
				fUserUnit = pPage->GetUnit();
			}
		}
		space_h = gUIUnit2DocUnit(dx, fUserUnit, unit_type);
	
		m_pDesigner->SetElementPosition(PAGEART_ELEMENT_TYPE_WATERMARK, is_showontop, unit_type,
			align_h, space_h, align_v, space_v);
		m_Preview.UpdateView();
	}
	else if (3 == nIDEvent) {
		KillTimer(3);
		CString cs = m_pEdtAlignV->GetText();
		if (cs.IsEmpty()) {
			return;
		}
		float f = m_pEdtAlignV->GetFloat();
		int is_showontop = 0; int unit_type; int align_h; float space_h; int align_v; float space_v;
		m_pDesigner->GetElementPosition(PAGEART_ELEMENT_TYPE_WATERMARK, &is_showontop, &unit_type,
			&align_h, &space_h, &align_v, &space_v);

		align_v = m_cmbAlignV.GetCurSelItem();
		unit_type = m_cmbUnits.GetCurSelItem();

	
	
		float dy = f;

		float fUserUnit = 1.f;
		IPDF_Document* pPDDoc = m_pDesigner->GetDocument();
		if (pPDDoc) {
			IPDF_Page* pPage = pPDDoc->GetPage(m_iCurPreView);
			if (pPage) {
				fUserUnit = pPage->GetUnit();
			}
		}
	
		space_v = gUIUnit2DocUnit(dy, fUserUnit, unit_type);
		m_pDesigner->SetElementPosition(PAGEART_ELEMENT_TYPE_WATERMARK, is_showontop, unit_type,
			align_h, space_h, align_v, space_v);
		m_Preview.UpdateView();
	}
	CDialogEx::OnTimer(nIDEvent);
}
void CwatermarksettinDlg::OnEnChangeEtHorizontal()
{
	SetTimer(2, 500, NULL);
}

void CwatermarksettinDlg::OnChangeEditRotate()
{
	if (!m_bInitdone) {
		return;
	}
	if (m_pEdtRotate) {
		int n = m_pEdtRotate->GetInt();

		float scale = 0; float rotate = 0; float opacity = 0;
		m_pDesigner->GetBasicSettings(PAGEART_ELEMENT_TYPE_WATERMARK, &scale, &rotate, &opacity);
		m_pDesigner->SetBasicSettings(PAGEART_ELEMENT_TYPE_WATERMARK, scale, n, opacity);

		
		m_Preview.UpdateView();

		BOOL bSel = FALSE;
		int rs[4] = { 45, 0, -45, -90 };
		int nItem = m_cmbRotation.GetCount();
		for (int i = 0; i < nItem; i++) {
			CAmdEdt_DropItem* p = m_cmbRotation.GetItem(i);
			int index = p->GetItemData();
			if (index < 4 && index >= 0) {
				int r = rs[index];
				if (r == n) {
					bSel = TRUE;
					m_cmbRotation.SetCurSel(i);
					break;
				}
			}
			
		}
		if (!bSel) {
			CString cs;
			cs.Format(L"%d°", n);
			m_cmbRotation.SetTitle(cs);
		}
	}
}
void CwatermarksettinDlg::OnChangeEditScale()
{
	if (!m_bInitdone) {
		return;
	}
	if (m_pEdtScale) {
		int n = m_pEdtScale->GetInt();

		m_ctlScale.SetPos(int(n));
		m_ctlScale.Invalidate();

		float scale = 0; float rotate = 0; float opacity = 0;
		m_pDesigner->GetBasicSettings(PAGEART_ELEMENT_TYPE_WATERMARK, &scale, &rotate, &opacity);
		m_pDesigner->SetBasicSettings(PAGEART_ELEMENT_TYPE_WATERMARK, -n/100.f, rotate, opacity);

		
		m_Preview.UpdateView();
	}
}
void CwatermarksettinDlg::OnChangeEditOpacity()
{
	if (!m_bInitdone) {
		return;
	}
	if (m_pEdtOpacity) {
		int n = m_pEdtOpacity->GetInt();

		m_ctlOpacity.SetPos(int(n));
		m_ctlOpacity.Invalidate();

		float scale = 0; float rotate = 0; float opacity = 0;
		m_pDesigner->GetBasicSettings(PAGEART_ELEMENT_TYPE_WATERMARK, &scale, &rotate, &opacity);
		m_pDesigner->SetBasicSettings(PAGEART_ELEMENT_TYPE_WATERMARK, scale, rotate, n/100.f);

		
		m_Preview.UpdateView();

	}
}
void CwatermarksettinDlg::OnChangeEditAlignH()
{
	if (!m_bInitdone) {
		return;
	}
	if (m_pEdtAlignH) {
		SetTimer(2, 100, NULL);
	}
}
void CwatermarksettinDlg::OnChangeEditAlignV()
{
	if (!m_bInitdone) {
		return;
	}
	if (m_pEdtAlignV) {
		SetTimer(3, 100, NULL);
	}
}

void CwatermarksettinDlg::OnEnChangeEtVeritical()
{
	
	
	
	

	SetTimer(3, 500, NULL);
}
void CwatermarksettinDlg::OnPageChanged()
{
	m_iCurPreView = m_pSelPagePane->GetCurPage();
	m_Preview.SetCurPageView(m_iCurPreView);
	m_Preview.UpdateView();
}

void CwatermarksettinDlg::DrawSpinBound(CDC* pDC, CAmdEdt_Edit& edt, CAmdEdt_ImgBtn& btn) 
{
	CRect rcR, rcUp;
	edt.GetWindowRect(&rcR);
	btn.GetWindowRect(&rcUp);
	ScreenToClient(&rcR);
	ScreenToClient(&rcUp);
	CRect rcBound = rcR;
	rcBound.right = rcUp.right;
	rcBound.InflateRect(2, 2);
	pDC->FillSolidRect(&rcBound, CSkinMgr::Get()->m_clrDlgBg.ToCOLORREF());
	{
		CRgn rgn;
		rgn.CreateRoundRectRgn(rcBound.left, rcBound.top, rcBound.right, rcBound.bottom, 6, 6);
		CBrush br;
		br.CreateSolidBrush(RGB(255,255,255));
		pDC->FillRgn(&rgn, &br);
		br.DeleteObject();
		rgn.DeleteObject();

		CBrush* pOldBr = (CBrush*)pDC->SelectStockObject(NULL_BRUSH);
		CPen pen;
		pen.CreatePen(PS_SOLID, 1, CSkinMgr::Get()->m_clrDlgEditBorder.ToCOLORREF());
		CPen* pOldPen = pDC->SelectObject(&pen);
		pDC->RoundRect(&rcBound, CPoint(6, 6));
		pDC->SelectObject(pOldPen);
		pDC->SelectObject(pOldBr);
	}
}
void CwatermarksettinDlg::OnPaint()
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
	
	CRect rcView, rcDemo;
	GetDlgItem(IDC_STATIC_VIEWAREA)->GetWindowRect(&rcView);
	ScreenToClient(&rcView);
	
	CSkinMgr::DrawRoundRect(g, rcView, 6, 1, 
		pSkinMgr->m_clrDlgBlockBorder, TRUE, pSkinMgr->m_clrDlgBlockBg);
	







	
	GetDlgItem(IDC_STATIC_DEMOAREA)->GetWindowRect(&rcDemo);
	
	
	CSkinMgr::FilleRect(g, rcDemo, pSkinMgr->m_clrDlgPageDesignContentBlock);

	
	UINT uStcs[3] = { IDC_STATIC_CONTENT,IDC_STATIC_APPEARANCE,IDC_STATIC_POSITION };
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

	UINT uStcs2[7] = { IDC_STATIC_ROTATING,IDC_STATIC_SCALE,
		IDC_STATIC_OPACITY,IDC_STATIC_PREVIEW, IDC_STATIC_UNIT,
	IDC_STATIC_HORIZONTAL, IDC_STATIC_VERTICAL };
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

	
	
	
	{
	
	
	

		int y = rcClient.top;
		CSkinMgr::DrawLine(g, pSkinMgr->m_clrDlgTitleSep, 2, rcClient.left, y, rcClient.right, y);
	}

	
	
















	

	



	
	if (m_btnImg.GetCheck() == BST_CHECKED) {
		CRect rcEdit;
		GetDlgItem(IDC_EDIT_IMG)->GetWindowRect(&rcEdit);
	
		ScreenToClient(&rcEdit);
		rcEdit.InflateRect(1, 2);
	
		CSkinMgr::DrawRoundRect(g, rcEdit, 6, 1,
			pSkinMgr->m_clrDlgEditBorder, FALSE, 0);
	}
	else if (m_btnPDF.GetCheck() == BST_CHECKED) {
		CRect rcEdit;
		GetDlgItem(IDC_EDIT_PDF)->GetWindowRect(&rcEdit);
		ScreenToClient(&rcEdit);
		rcEdit.InflateRect(1, 2);
		CSkinMgr::DrawRoundRect(g, rcEdit, 6, 1, 
			pSkinMgr->m_clrDlgEditBorder, FALSE, 0);

		
		CRect rcIndex;
		GetDlgItem(IDC_EDIT_SOURE_PAGENO)->GetWindowRect(&rcIndex);
		ScreenToClient(&rcIndex);
		rcIndex.InflateRect(1, 1);
		CSkinMgr::DrawRoundRect(g, rcIndex, 6, 1,
			pSkinMgr->m_clrDlgEditBorder, TRUE, pSkinMgr->m_clrDlgBg);
	}
	else if (m_btnText.GetCheck() == BST_CHECKED) {
		

	}
	DrawDemoView(&memDC);


	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	memBmp.DeleteObject();
	memDC.DeleteDC();
}

static IPDF_DIBitmap* _LoadBmp(const CString& csImg, int iPage, int op, int width, int height) {
	IPDF_Document* pDoc = PDSDK_NewDocument();
	int n = pDoc->Open(csImg);
	if (n != 0) {
		PDSDK_ReleaseDocument(pDoc);
		return NULL;
	}

	IPDF_Page* pPage = pDoc->GetPage(iPage);
	pPage->ParseContent();

	IPDF_Matrix* pCTM = PDSDK_NewMatrix();
	pPage->GetDisplayMatrix(pCTM, 0, 0, width, height, 0);
	IPDF_DIBitmap* pBmp = PDSDK_NewDIBitmap(DIB_ARGB, width, height);
	pBmp->Clear(COLOR_ARGB_MAKE(op, 255, 255, 255));
	IPDF_RenderContext* pRender = PDSDK_NewRenderContext();
	pRender->Create(pPage, pCTM);
	RENDER_OPTION opt;
	opt.m_BackColor = COLOR_ARGB_MAKE(op, 255, 255, 255);
	opt.m_ForeColor = COLOR_ARGB_MAKE(op, 0, 0, 0);
	opt.m_ColorMode = PDSDK_RENDER_COLOR_NORMAL;
	opt.m_Flags = PDSDK_RENDER_CLEARTYPE;
	pRender->Render(pBmp, pCTM, &opt);

	pCTM->Release();
	pRender->Release();
	pPage->Release();
	
	pDoc->Close();
	PDSDK_ReleaseDocument(pDoc);
	return pBmp;
}
void CwatermarksettinDlg::GetImgSelBound(CRect& rcBound)
{
	CRect rcEdit, rcBrows;
	GetDlgItem(IDC_EDIT_IMG)->GetWindowRect(&rcEdit);
	GetDlgItem(IDC_BTN_SEL_IMG)->GetWindowRect(&rcBrows);
	ScreenToClient(&rcEdit);
	ScreenToClient(&rcBrows);
	CRect rcDemo;
	GetDlgItem(IDC_STATIC_DEMOAREA)->GetWindowRect(&rcDemo);
	ScreenToClient(&rcDemo);
	rcBound = rcEdit;


}
void CwatermarksettinDlg::LoadDemoPDFView()
{
	CString csPDF;
	GetDlgItemText(IDC_EDIT_PDF, csPDF);
	if (!csPDF.IsEmpty()) {
		int iPage = GetDlgItemInt(IDC_EDIT_SOURE_PAGENO) - 1;
		if (iPage < 0) {
			return;
		}
		if (m_pPageBmp) {
			m_pPageBmp->Release();
		}
		CRect rcView;
		GetDlgItem(IDC_STATIC_DEMOVIEW)->GetWindowRect(&rcView);
		int nOp = m_ctlOpacity.GetPos() / 100.f*255.f;
		m_pPageBmp = _LoadBmp(csPDF, iPage, nOp, rcView.Width(), rcView.Height());
	}
}


void CwatermarksettinDlg::DrawDemoView(CDC* pDC)
{
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	Gdiplus::Graphics g(pDC->GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality); 

	CRect rcArea;
	GetDlgItem(IDC_STATIC_DEMOAREA)->GetWindowRect(&rcArea);
	ScreenToClient(&rcArea);
	pDC->FillSolidRect(&rcArea, pSkinMgr->m_clrDlgBg.ToCOLORREF());
	{
		CRect rcT;
		m_btnText.GetWindowRect(&rcT);
		ScreenToClient(&rcT);
		rcArea.left = min(rcT.left, rcArea.left);
		CRect rcP;
		m_btnPDF.GetWindowRect(&rcP);
		ScreenToClient(&rcP);
		rcArea.right = max(rcP.right, rcArea.right);

		CSkinMgr::DrawRoundRect(g, rcArea, 2, 1,
			CSkinMgr::Get()->m_clrDlgBlockBorder, TRUE, CSkinMgr::Get()->m_clrDlgBlockBg);
	}

	CRect rcView;
	GetDlgItem(IDC_STATIC_DEMOVIEW)->GetWindowRect(&rcView);
	ScreenToClient(&rcView);
	pDC->FillSolidRect(&rcView, pSkinMgr->m_clrDlgBg.ToCOLORREF());

	CRect rcBottom;
	if (m_btnImg.GetCheck() == BST_CHECKED) {
		CString csImg;
		GetDlgItemText(IDC_EDIT_IMG, csImg);
		if (!csImg.IsEmpty()) {
			CImage img;
			if (E_FAIL == img.Load(csImg)) {
				return;
			}
			int img_w = img.GetWidth();
			int img_h = img.GetHeight();
			float scale_w = (float)rcView.Width() / (float)img_w;
			float scale_h = (float)rcView.Height() / (float)img_h;
			float sc = min(scale_w, scale_h);
			img_w *= sc;
			img_h *= sc;
			int left = rcView.left + (rcView.Width() - img_w) / 2;
			int top = rcView.top + (rcView.Height() - img_h) / 2;
			CRect rcBanner = rcView;
			rcBanner.top = top;
			rcBanner.left = left;
			rcBanner.right = left + img_w;
			rcBanner.bottom = top + img_h;
			img.Draw(pDC->GetSafeHdc(), rcBanner);
		}
		m_btnImg.GetWindowRect(&rcBottom);
		ScreenToClient(&rcBottom);
		
	}
	else if (m_btnPDF.GetCheck() == BST_CHECKED) {
		CString csPDF;
		GetDlgItemText(IDC_EDIT_PDF, csPDF);
		if (!csPDF.IsEmpty()) {
			if (m_pPageBmp) {
				IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
				pWinDC->Attach(pDC->GetSafeHdc());
				pWinDC->SetDIBits(m_pPageBmp, rcView.left, rcView.top, DIB_BLEND_NORMAL);
				pWinDC->Release();
			}

		}
		m_btnPDF.GetWindowRect(&rcBottom);
		ScreenToClient(&rcBottom);
	}
	else {
		
	
		m_btnText.GetWindowRect(&rcBottom);
		ScreenToClient(&rcBottom);
	}
	
	int y = rcBottom.bottom;
	rcBottom.top = rcBottom.bottom - 1;
	rcBottom.bottom += 2;
	CSkinMgr::FilleRect(g, rcBottom, CSkinMgr::Get()->m_clrDlgBlockBg);




}







void CwatermarksettinDlg::OnEnSetfocusWmText()
{

}
LRESULT CwatermarksettinDlg::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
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
void CwatermarksettinDlg::OnNcPaint()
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
	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	pWinDC->Attach(MemDC.GetSafeHdc());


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
		m_rcCloseBtn = CRect(rcWindow.right - nMargin - nBtnSize, rcWindow.top-5, rcWindow.right - nMargin, rcWindow.top + nBtnSize-5);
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

	pWinDC->Release();
	dc.SelectClipRgn(NULL);
	if (pOldBmp) {
		MemDC.SelectObject(pOldBmp);
	}
	bmp.DeleteObject();
	MemDC.DeleteDC();

}

void CwatermarksettinDlg::OnNcCalcSize(BOOL bCalcValidRects, NCCALCSIZE_PARAMS* lpncsp)
{
	

	if (bCalcValidRects) {

		CRect& rc = (CRect&)lpncsp->rgrc[0];
		rc.top += m_nTitleHeight;
		
		
		
		rc.left += m_nFrameWidth;
		rc.bottom -= m_nFrameWidth;
		rc.right -= m_nFrameWidth;
	}

}
LRESULT CwatermarksettinDlg::OnNcHitTest(CPoint point)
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



BOOL CwatermarksettinDlg::OnNcActivate(BOOL bActive)
{
	OnNcPaint();
	return TRUE;
}

void CwatermarksettinDlg::OnNcLButtonDblClk(UINT nHitTest, CPoint point)
{

}

void CwatermarksettinDlg::OnNcLButtonDown(UINT nHitTest, CPoint point)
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

void CwatermarksettinDlg::OnNcLButtonUp(UINT nHitTest, CPoint point)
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
void CwatermarksettinDlg::OnNcRButtonDown(UINT nHitTest, CPoint point)
{
	CRect rtButton;
	CRect rcWindow;
	GetWindowRect(&rcWindow);
	CPoint pt = point;
	pt.x -= rcWindow.left;
	pt.y -= rcWindow.top;

	CDialogEx::OnNcRButtonDown(nHitTest, point);
}
void CwatermarksettinDlg::OnNcRButtonUp(UINT nHitTest, CPoint point)
{
	CDialogEx::OnNcRButtonUp(nHitTest, point);
}
void CwatermarksettinDlg::OnNcMouseMove(UINT nHitTest, CPoint point)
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

void CwatermarksettinDlg::OnNcMouseHover(UINT nFlags, CPoint point)
{
	m_bNCHovering = TRUE;
}

void CwatermarksettinDlg::OnNcMouseLeave()
{
	m_bNCTracking = FALSE;
	m_bNCHovering = FALSE;
	m_bNcLBtnDown = FALSE;

	m_bHoverCloseBtn = FALSE;
	OnNcPaint();
}


BOOL CwatermarksettinDlg::OnNcCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (!CDialogEx::OnNcCreate(lpCreateStruct))
		return FALSE;
	InitTitleBar();

	return TRUE;
}
void CwatermarksettinDlg::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);
	if (nType != SIZE_MINIMIZED && nType != SIZE_MAXHIDE) {
		










	}

	if (nType == SIZE_MAXIMIZED ||
		nType == SIZE_RESTORED) {
		OnNcPaint();
	}

	UpdateScrollBar();
	ScrollContent(0);

}
void CwatermarksettinDlg::InitTitleBar()
{
	m_nTitleHeight = 50;
	m_nFrameWidth = ::GetSystemMetrics(SM_CXFRAME);
	m_bNCHovering = FALSE;
	m_bNCTracking = FALSE;
	m_bNcLBtnDown = FALSE;
	
}

