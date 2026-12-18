


#include "pch.h"
#include "AmindPDF.h"
#include "PagerangeDlg.h"
#include "afxdialogex.h"
#include "Amd_Language.h"
#include "Utilities.h"

#include "ui_style.h"
#include "SkinMgr/SkinMgr.h"
#include "widgets/soft_shadow.h"   




IMPLEMENT_DYNAMIC(CPagerangeDlg, CDialogEx)

CPagerangeDlg::CPagerangeDlg(CWnd* pParent )
	: CDialogEx(IDD_PAGERANGE, pParent), m_bAllPages(TRUE)
	, m_uPageCount(0)
	, m_nFrom(1)
	, m_nTo(-1)
	, m_uSubSet(SS_ALL)
{
	m_uStatus = 0;
	m_pBackGround = NULL;
	m_hBgBrush = NULL;
	m_bShowAtTop = TRUE;
}

CPagerangeDlg::~CPagerangeDlg()
{
}

void CPagerangeDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_CM_ET_FROM, m_edtFrom);
	DDX_Control(pDX, IDC_BTN_FROM_UP, m_btnFromUp);
	DDX_Control(pDX, IDC_BTN_FROM_DWON, m_btnFromDown);

	DDX_Control(pDX, IDC_CM_ET_TO, m_edtTo);
	DDX_Control(pDX, IDC_BTN_TO_UP, m_btnToUp);
	DDX_Control(pDX, IDC_BTN_TO_DWON, m_btnToDown);
}


BEGIN_MESSAGE_MAP(CPagerangeDlg, CDialogEx)
	ON_MESSAGE(UMSG_COMBO_SEL_CHANGE, OnSelchangeCombo)







	ON_EN_CHANGE(IDC_CM_ET_FROM, OnChangeCmEtFrom)
	ON_BN_CLICKED(IDC_BTN_FROM_UP, OnBnClickedBtnFromUp)
	ON_BN_CLICKED(IDC_BTN_FROM_DWON, OnBnClickedBtnFromDwon)
	ON_BN_CLICKED(IDC_BTN_TO_UP, OnBnClickedBtnToUp)
	ON_BN_CLICKED(IDC_BTN_TO_DWON, OnBnClickedBtnToDwon)

	ON_WM_PAINT()
	ON_WM_KEYDOWN()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_RBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_WM_MOUSEWHEEL()
	ON_WM_ERASEBKGND()
	ON_WM_SIZE()
	ON_WM_CTLCOLOR()
	ON_MESSAGE(WM_MOUSELEAVE, OnMouseLeave)
	ON_MESSAGE(WM_MOUSEHOVER, OnMouseHover)
	
	ON_WM_SHOWWINDOW()
END_MESSAGE_MAP()
void CPagerangeDlg::BuildBackground()
{
	
	if (m_pBackGround) {
		m_pBackGround->DeleteObject();
		delete m_pBackGround;
	}

	
	m_pBackGround = new CBitmap;
	CRect rcClient;
	this->GetClientRect(&rcClient);
	CDC bkDC;
	CDC* pDC = GetDC();
	bkDC.CreateCompatibleDC(pDC);
	m_pBackGround->CreateCompatibleBitmap(pDC, rcClient.Width(), rcClient.Height());
	bkDC.SelectObject(m_pBackGround);
	bkDC.SetBkMode(TRANSPARENT);


	CRect rcWnd;
	this->GetWindowRect(&rcWnd);

	HDC hDC = ::GetDC(NULL);
	CDC dcParent;
	dcParent.Attach(hDC);
	bkDC.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &dcParent, rcWnd.left, rcWnd.top, SRCCOPY);
	::ReleaseDC(NULL, hDC);
	bkDC.DeleteDC();
	this->ReleaseDC(pDC);
}
LRESULT CPagerangeDlg::OnSelchangeCombo(WPARAM wParam, LPARAM lParam)
{
	int ctrlID = (int)wParam;
	switch (ctrlID) {
	case IDC_COMBO_PAGERANGE:
		OnSelChangePageRange();
		break;
	case IDC_CM_CB_SUBSET:
		OnSelchangeCmCbSubset();
		break;

	default:
		break;
	}
	return 0;
}

void CPagerangeDlg::DrawSpinBound(CDC* pDC, CAmdEdt_Edit& edt, CAmdEdt_ImgBtn& btn)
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
		br.CreateSolidBrush(edt.GetBgColor());
		pDC->FillRgn(&rgn, &br);
		br.DeleteObject();
		rgn.DeleteObject();

		CBrush* pOldBr = (CBrush*)pDC->SelectStockObject(NULL_BRUSH);
		CPen pen;
		pen.CreatePen(PS_SOLID, 1, edt.GetBorderColor());
		CPen* pOldPen = pDC->SelectObject(&pen);
		pDC->RoundRect(&rcBound, CPoint(6, 6));
		pDC->SelectObject(pOldPen);
		pDC->SelectObject(pOldBr);
	}
}


BOOL CPagerangeDlg::OnInitDialog()
{
	
	CDialogEx::OnInitDialog();

	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	pSkinMgr->LoadDlgEditArrows();

	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));

	CAmdEdt_Edit* arrSettings[2] = { &m_edtFrom, &m_edtTo};
	for (int i = 0; i < sizeof(arrSettings) / sizeof(CAmdEdt_Edit*); i++) {
		arrSettings[i]->SetClrNC(pSkinMgr->m_clrDlgEditBg.ToCOLORREF(), pSkinMgr->m_clrDlgEditBgCold.ToCOLORREF());
	
		arrSettings[i]->SetVCenterText(FALSE);
		arrSettings[i]->SetHCenterText(FALSE);
		
		
		arrSettings[i]->SetParentDrawnBorder();
	}
	CAmdEdt_ImgBtn* arrUpDowns[4] = { &m_btnFromUp,&m_btnFromDown,&m_btnToUp, &m_btnToDown};
	for (int i = 0; i < sizeof(arrUpDowns) / sizeof(CAmdEdt_ImgBtn*); i++) {
		BOOL bUp = (i == 0 || i == 2 || i == 4 || i == 6);
	
	
	
		arrUpDowns[i]->SetImgs(bUp ? pSkinMgr->GetDlgEditUpArrowIcon() : pSkinMgr->GetDlgEditDownArrowIcon(), NULL, NULL, NULL);
		arrUpDowns[i]->SetColors(pSkinMgr->m_clrDlgEditBg.ToCOLORREF(), pSkinMgr->m_clrDlgBtnHov.ToCOLORREF(), pSkinMgr->m_clrDlgBtnCold.ToCOLORREF());
		
		arrUpDowns[i]->SetColdColors(pSkinMgr->m_clrDlgEditBgCold.ToCOLORREF());
	}
	 
	m_cmbRange.CreateFromArea(IDC_COMBO_PAGERANGE, IDC_STATIC_RANGECOMBO, this);
	m_cmbOddEven.CreateFromArea(IDC_CM_CB_SUBSET, IDC_STATIC_ODDEVENCOMBO, this);
	GetDlgItem(IDC_STATIC_RANGECOMBO)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_STATIC_ODDEVENCOMBO)->ShowWindow(SW_HIDE);

	
	UINT uRangeIDs[2] = { IDS_PRT_PAGERANGE_ALLPAGES,IDS_PRT_PAGERANGE_CUSTOMIZE };
	for (int i = 0; i < sizeof(uRangeIDs) / sizeof(UINT); i++) {
		CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", uRangeIDs[i]);
		CAmdEdt_DropItem* p = m_cmbRange.AddString(cs);
		if (p) {
			p->SetItemData(uRangeIDs[i]);
		}
	}
	


	
	UINT arrIDs[] = {
		IDS_SUBSET_ALL,
		IDS_SUBSET_EVEN,
		IDS_SUBSET_ODD
	};
	for (int i = 0; i < sizeof(arrIDs) / sizeof(UINT); i++){
		CString csSet = CAmdEdt_LanguageMgr::LoadString("AmindPDF", arrIDs[i]);
		CAmdEdt_DropItem* pItem = m_cmbOddEven.AddString(csSet);
		pItem->SetItemData(arrIDs[i]);
	}

	
	UpdatePageRangeUIData();


	
	
	CRect rcWin;
	GetWindowRect(&rcWin);

	CRect rcShow = rcWin;
	int dx = m_rcShow.left - rcWin.left;
	int dy = m_rcShow.bottom - rcWin.top;
	rcShow.OffsetRect(dx, dy);
	if (m_bShowAtTop) {
		dy = m_rcShow.top - rcShow.bottom;
		rcShow.OffsetRect(0, dy);
	}
	else {
		
		CRect rcDesk;
		GetDesktopWindow()->GetWindowRect(&rcDesk);
		if (rcShow.bottom > rcDesk.bottom) {
			rcShow = rcWin;
			rcShow.bottom = m_rcShow.top - 2;
			rcShow.top = rcShow.bottom - rcWin.Height();
			rcShow.OffsetRect(dx, 0);

		}
	}

	
	MoveWindow(&rcShow);
	BuildBackground();
	return TRUE;
}
void CPagerangeDlg::OnCmAllpages()
{
	
	m_bAllPages = TRUE;
	EnableAllPages(TRUE);


}

void CPagerangeDlg::OnCmPagesselect()
{
	
	m_bAllPages = FALSE;
	EnableAllPages(FALSE);


}
void CPagerangeDlg::OnSelChangePageRange()
{
	CAmdEdt_DropItem* p = m_cmbRange.GetCurSel();
	if (p) {
		int id = p->GetItemData();
		switch (id)
		{
		case IDS_PRT_PAGERANGE_ALLPAGES:
			OnCmAllpages();
			break;
		case IDS_PRT_PAGERANGE_CUSTOMIZE:
			OnCmPagesselect();
			break;
		default:
			break;
		}
		if (GetCapture() != this) {
			this->SetCapture();
		}
	}
}
void CPagerangeDlg::GetPageRange(int* iStart, int* iEnd, BOOL* bOdd, BOOL* bEven)
{
	ASSERT(0 != m_uPageCount);

	if (m_bAllPages)
	{
		*iStart = -1;
		*iEnd = -1;
	}
	else
	{
		*iStart = m_nFrom - 1;
		*iEnd = m_nTo - 1;
	}
	switch (m_uSubSet)
	{
	case SS_ALL:
		*bEven = TRUE;
		*bOdd = TRUE;
		break;
	case SS_EVEN:
		*bEven = TRUE;
		*bOdd = FALSE;
		break;
	case SS_ODD:
		*bEven = FALSE;
		*bOdd = TRUE;
		break;
	default:
		*bEven = TRUE;
		*bOdd = TRUE;
		break;
	}
}

void CPagerangeDlg::SetPageRange(int iStart, int iEnd, BOOL bOdd, BOOL bEven)
{
	if (iStart + 1 > m_uPageCount)
	{
		iStart = 0;
	}
	if (iEnd + 1 > m_uPageCount)
	{
		iEnd = m_uPageCount - 1;
	}
	if (bEven && bOdd)
		m_uSubSet = SS_ALL;
	else if (bEven)
		m_uSubSet = SS_EVEN;
	else if (bOdd)
		m_uSubSet = SS_ODD;


	if (iStart >= 0 || iEnd >= 0)
	{
		m_bAllPages = FALSE;
		m_nFrom = iStart >= 0 ? iStart + 1 : 1;
		m_nTo = iEnd >= 0 ? iEnd + 1 : m_uPageCount;
		if (iStart <= 0 && (iEnd >= m_uPageCount || iEnd <= 0)) {
			m_nFrom = 1;
			m_nTo = m_uPageCount;
			m_bAllPages = TRUE;
		}
	}
	else
	{
		m_nFrom = 1;
		m_nTo = m_uPageCount;
		m_bAllPages = TRUE;
	}
	m_bCancelPages = m_bAllPages;
	m_nCancelFrom = m_nFrom;
	m_nCancelTo = m_nTo;
	m_uCancelSet = m_uSubSet;
	if (::IsWindow(GetSafeHwnd()))
		UpdatePageRangeUIData();
}


BOOL	CPagerangeDlg::IsValidPageRange(void)
{
	if (m_uSubSet == SS_ALL)
		return TRUE;

	if (IsDlgButtonChecked(IDC_CM_ALLPAGES)){
		if (m_uPageCount > 1)
			return TRUE;
		return SS_ODD == m_uSubSet;
	}
	else
	{
		int nFrom = GetDlgItemInt(IDC_CM_ET_FROM);
		int nTo = GetDlgItemInt(IDC_CM_ET_TO);
		int nPageCount = nTo - nFrom;
		if (nPageCount > 0)
			return TRUE;
		if (m_uSubSet == SS_EVEN && (0 == nTo % 2))
			return TRUE;
		if (m_uSubSet == SS_ODD && (1 == nTo % 2))
			return TRUE;
	}
	return FALSE;
}


void CPagerangeDlg::OnSelchangeCmCbSubset()
{
	
	UINT arrIDs[] = {
		IDS_SUBSET_ALL,
		IDS_SUBSET_EVEN,
		IDS_SUBSET_ODD
	};

	int nSubset = m_cmbOddEven.GetCurSelItem();
	if (nSubset < 0) {
		return;
	}

	if (nSubset == 0)
		m_uSubSet = SS_ALL;
	else if (nSubset == 1)
		m_uSubSet = SS_EVEN;
	else if (nSubset == 2)
		m_uSubSet = SS_ODD;
	if (!IsValidPageRange()){
		m_cmbOddEven.SetCurSel(0);
		m_uSubSet = SS_ALL;
	}
	SendPRMsgToParent();
	if (GetCapture() != this) {
		this->SetCapture();
	}
}

void CPagerangeDlg::OnDeltaposCmSpFrom(NMHDR* pNMHDR, LRESULT* pResult)
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	
	int nValue = GetDlgItemInt(IDC_CM_ET_FROM) - pNMUpDown->iDelta,
		nMaxValue = GetDlgItemInt(IDC_CM_ET_TO);
	if (nValue < 1)			nValue = 1;
	if (nValue > nMaxValue)	nValue = nMaxValue;
	if (nValue != m_nFrom)
	{
		SetDlgItemInt(IDC_CM_ET_FROM, nValue);
		if (IsValidPageRange())
		{
			m_nFrom = nValue;
			SendPRMsgToParent();
		}
		else
			SetDlgItemInt(IDC_CM_ET_FROM, m_nFrom);
	}

}

void CPagerangeDlg::OnDeltaposCmSpTo(NMHDR* pNMHDR, LRESULT* pResult)
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	
	int nValue = GetDlgItemInt(IDC_CM_ET_TO) - pNMUpDown->iDelta,
		nMinValue = GetDlgItemInt(IDC_CM_ET_FROM);
	if (nValue < nMinValue)		nValue = nMinValue;
	if (nValue > m_uPageCount)	nValue = m_uPageCount;
	if (nValue != m_nTo)
	{
		SetDlgItemInt(IDC_CM_ET_TO, nValue);
		if (IsValidPageRange())
		{
			m_nTo = nValue;
			SendPRMsgToParent();
		}
		else
			SetDlgItemInt(IDC_CM_ET_TO, m_nTo);
	}

}


void CPagerangeDlg::SetPageCount(int nPages)
{
	if (m_uPageCount != nPages)
	{
		m_uPageCount = nPages;
		if (!::IsWindow(GetSafeHwnd()))
			return;
		SetDlgItemInt(IDC_CM_ET_FROM, 1);
		SetDlgItemInt(IDC_CM_ET_TO, m_uPageCount);
	}
}

void CPagerangeDlg::OnKillfocusCmEtFrom()
{
	m_nFrom = GetDlgItemInt(IDC_CM_ET_FROM);
	SendPRMsgToParent();
}

void CPagerangeDlg::OnKillfocusCmEtTo()
{
	

	if (((CButton*)GetDlgItem(IDC_CM_PAGESSELECT))->GetCheck() != BST_CHECKED)
		return;
	int nValue = GetDlgItemInt(IDC_CM_ET_TO),
		nMinValue = GetDlgItemInt(IDC_CM_ET_FROM);
	if (nValue < nMinValue)
	{
		nValue = nMinValue;
		SetDlgItemInt(IDC_CM_ET_TO, nValue);
	}
	if (nValue > m_uPageCount)
	{
		nValue = m_uPageCount;
		SetDlgItemInt(IDC_CM_ET_TO, nValue);
	}
	if (nValue != m_nTo)
	{
		m_nTo = nValue;
		SendPRMsgToParent();
	}
}

void CPagerangeDlg::UpdatePageRangeUIData(void)
{
	if (m_nFrom > 0 && m_nTo > 0 && m_nTo >= m_nFrom){
		SetDlgItemInt(IDC_CM_ET_FROM, m_nFrom);
		SetDlgItemInt(IDC_CM_ET_TO, m_nTo);
	}

	CString strSubset;
	switch (m_uSubSet)
	{
		case SS_ALL:
		{
			strSubset = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_SUBSET_ALL);
		}	break;
		case SS_ODD:
		{
			strSubset = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_SUBSET_ODD);
		}	break;
		case SS_EVEN:
		{
			strSubset = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_SUBSET_EVEN);
		}	break;
		default:
		{
		}	break;
	}
	int nCurSel = m_cmbOddEven.FindString(-1, strSubset);
	ASSERT(nCurSel >= 0);
	if (nCurSel >= 0)
	{
		m_cmbOddEven.SetCurSel(nCurSel);
		OnSelchangeCmCbSubset();
	}
	EnableAllPages(m_bAllPages);
	m_cmbRange.SetCurSel(m_bAllPages ? 0 : 1);
}

void CPagerangeDlg::OnOK()
{
	m_bAllPages = m_cmbRange.GetCurSelItem() == 0;
	m_nFrom = GetDlgItemInt(IDC_CM_ET_FROM);
	m_nTo = GetDlgItemInt(IDC_CM_ET_TO);

	if (!IsValidPageRange()){
		m_cmbOddEven.SetCurSel(0);
		m_uSubSet = SS_ALL;
		return;
	}

	CDialog::OnOK();
}

void CPagerangeDlg::OnCancel()
{
	m_bAllPages = m_bCancelPages;
	m_nFrom = m_nCancelFrom;
	m_nTo = m_nCancelTo;
	m_uSubSet = m_uCancelSet;
	CDialog::OnCancel();
}

void CPagerangeDlg::EnableAllPages(BOOL bAll)
{
	GetDlgItem(IDC_CM_ET_FROM)->EnableWindow(!bAll);
	GetDlgItem(IDC_CM_ET_TO)->EnableWindow(!bAll);
	GetDlgItem(IDC_BTN_FROM_UP)->EnableWindow(!bAll);
	GetDlgItem(IDC_BTN_FROM_DWON)->EnableWindow(!bAll);
	GetDlgItem(IDC_BTN_TO_UP)->EnableWindow(!bAll);
	GetDlgItem(IDC_BTN_TO_DWON)->EnableWindow(!bAll);

	
	
	
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	COLORREF clrBg = bAll ? pSkinMgr->m_clrDlgEditBgCold.ToCOLORREF()
		: pSkinMgr->m_clrDlgEditBg.ToCOLORREF();
	CAmdEdt_ImgBtn* arrUpDowns[4] = { &m_btnFromUp,&m_btnFromDown,&m_btnToUp, &m_btnToDown };
	for (int i = 0; i < sizeof(arrUpDowns) / sizeof(CAmdEdt_ImgBtn*); i++) {
		arrUpDowns[i]->SetBgClr(clrBg);
		arrUpDowns[i]->Invalidate();
	}
}

BOOL CPagerangeDlg::SendPRMsgToParent(void)
{
	static BOOL bRet = TRUE;

	if (bRet)
	{
		bRet = FALSE;
		CWnd* pParentWnd = GetParent();
		ASSERT(NULL != pParentWnd);
	
	
		return TRUE;
	}
	return FALSE;
}

void CPagerangeDlg::OnChangeCmEtFrom()
{
	if (1 != m_cmbRange.GetCurSelItem()) {
		return;
	}
	int nValue = GetDlgItemInt(IDC_CM_ET_FROM),
		nMaxValue = GetDlgItemInt(IDC_CM_ET_TO);
	if (nValue < 1)
	{
		nValue = 1;
		SetDlgItemInt(IDC_CM_ET_FROM, nValue);
	}
	if (nValue > nMaxValue)
	{
		nValue = nMaxValue;
		SetDlgItemInt(IDC_CM_ET_FROM, nValue);
	}
	
	
	
	
	
	if (m_nFrom != nValue)
	{
		m_nFrom = nValue;
		SendPRMsgToParent();
	}
}
void CPagerangeDlg::OnBnClickedBtnFromUp()
{
	NM_UPDOWN nm;
	nm.iDelta = -1;
	OnDeltaposCmSpFrom((NMHDR*)&nm, NULL);
}
void CPagerangeDlg::OnBnClickedBtnFromDwon()
{
	NM_UPDOWN nm;
	nm.iDelta = 1;
	OnDeltaposCmSpFrom((NMHDR*)&nm, NULL);
}
void CPagerangeDlg::OnBnClickedBtnToUp()
{
	NM_UPDOWN nm;
	nm.iDelta = -1;
	OnDeltaposCmSpTo((NMHDR*)&nm, NULL);
}
void CPagerangeDlg::OnBnClickedBtnToDwon()
{
	NM_UPDOWN nm;
	nm.iDelta = 1;
	OnDeltaposCmSpTo((NMHDR*)&nm, NULL);
}
BOOL CPagerangeDlg::DestroyWindow()
{
	
	if (GetCapture() == this)
		ReleaseCapture();
	int n = m_lsUpDownIcons.GetSize();
	for (int i = 0; i < n; i++) {
		IPDF_DIBitmap* p = m_lsUpDownIcons.GetAt(i);
		if (p) {
			p->Release();
		}
	}
	m_lsUpDownIcons.RemoveAll();
	
	if (m_pBackGround) {
		m_pBackGround->DeleteObject();
		delete m_pBackGround;
	}
	if (m_hBgBrush) {
		::DeleteObject(m_hBgBrush);
		m_hBgBrush = NULL;
	}
	return CDialogEx::DestroyWindow();
}
void CPagerangeDlg::DrawBackground(CDC* pCmpDC, CDC* pDC, const CRect& rcDest, int xSrc, int ySrc)
{
	if (m_pBackGround) {
		CDC bkDC;
		bkDC.CreateCompatibleDC(pCmpDC);
		bkDC.SelectObject(m_pBackGround);
		bkDC.SetBkMode(TRANSPARENT);
		pDC->BitBlt(rcDest.left, rcDest.top, rcDest.Width(), rcDest.Height(), &bkDC, xSrc, ySrc, SRCCOPY);
		bkDC.DeleteDC();
	}
}
void CPagerangeDlg::OnPaint() {
	CPaintDC dc(this); 

	CRect rcClient;
	GetClientRect(rcClient);
	CRect rcReal = rcClient;
	rcReal.DeflateRect(6, 6);

	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(&dc, rcClient.Width(), rcClient.Height());
	memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);
	memDC.FillSolidRect(rcClient.left, rcClient.top, rcClient.Width(),
		rcClient.Height(), CLR_DLG_BG);
	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);

	DrawBackground(&dc, &memDC, rcClient, 0, 0);
	

	
	
	
	softshadow::Draw(g, rcReal, softshadow::PopupStyle(3.0f, 6));

	CRect rcBorder = rcReal;
	CRgn rgn;
	rgn.CreateRoundRectRgn(rcBorder.left, rcBorder.top, rcBorder.right, rcBorder.bottom, 6, 6);
	CBrush br;
	br.CreateSolidBrush(CLR_DLG_BG);
	memDC.FillRgn(&rgn, &br);
	br.DeleteObject();
	rgn.DeleteObject();
	
	{
		CRect rcBounder = rcBorder;
		
		rcBounder.right -= 1;
		rcBounder.bottom -= 1;
		CBrush* pOldBr = (CBrush*)memDC.SelectStockObject(NULL_BRUSH);
		CPen pen;
		pen.CreatePen(PS_SOLID, 1, CSkinMgr::Get()->m_clrDlgEditBorderN.ToCOLORREF());
		CPen* pOldPen = memDC.SelectObject(&pen);
		memDC.RoundRect(&rcBounder, CPoint(6, 6));
		memDC.SelectObject(pOldPen);
		memDC.SelectObject(pOldBr);
	}

	DrawSpinBound(&memDC, m_edtFrom, m_btnFromUp);
	DrawSpinBound(&memDC, m_edtTo, m_btnToUp);
	














	
	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);

	memBmp.DeleteObject();
	memDC.DeleteDC();
}
void CPagerangeDlg::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags) {
	if (nChar == VK_ESCAPE) {
		if (GetCapture() == this)
			ReleaseCapture();
		this->ShowWindow(SW_HIDE);
		return;
	}

	CDialogEx::OnKeyDown(nChar, nRepCnt, nFlags);
}
void CPagerangeDlg::OnLButtonDown(UINT nFlags, CPoint point) {

	CRect rcClient;
	GetClientRect(&rcClient);
	if (!rcClient.PtInRect(point)) {
		if (this == GetCapture()) {
			ReleaseCapture();
		}
		
		OnOK();
		return;
	}

	

	CDialogEx::OnLButtonDown(nFlags, point);
}
void CPagerangeDlg::OnLButtonUp(UINT nFlags, CPoint point)
{
	CDialogEx::OnLButtonUp(nFlags, point);
}
void CPagerangeDlg::OnRButtonDown(UINT nFlags, CPoint point)
{
	CRect rcClient;
	GetClientRect(&rcClient);
	if (!rcClient.PtInRect(point)) {
		if (this == GetCapture()) {
			ReleaseCapture();
		}
		EndDialog(IDCANCEL);
		return;
	}

	CDialogEx::OnRButtonDown(nFlags, point);
}
void CPagerangeDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	if (0 == (CBS_TRACKING & m_uStatus))
	{
		TRACKMOUSEEVENT tme;
		tme.cbSize = sizeof(tme);
		tme.hwndTrack = m_hWnd;
		tme.dwFlags = TME_LEAVE | TME_HOVER;
		tme.dwHoverTime = 1;
		if (_TrackMouseEvent(&tme))
		{
			m_uStatus |= CBS_TRACKING;
		}
		else
		{
			m_uStatus &= (~CBS_TRACKING);
		}
	}
	
	if (GetCapture() != this) {
		SetCapture();
	}
	CWnd* arrChilds[] = { &m_cmbRange, &m_cmbOddEven,&m_edtFrom,&m_edtTo,
		&m_btnFromDown, &m_btnFromUp, &m_btnToDown, &m_btnToUp };
	for (int i = 0; i < sizeof(arrChilds) / sizeof(CWnd*); i++) {
		CRect rcW;
		arrChilds[i]->GetWindowRect(&rcW);
		ScreenToClient(&rcW);
		if (rcW.PtInRect(point)) {
			::ReleaseCapture();
			return;
		}
	}
	
	CDialogEx::OnMouseMove(nFlags, point);
}
BOOL CPagerangeDlg::OnMouseWheel(UINT nFlags, short zDelta, CPoint point)
{
	

	return CDialogEx::OnMouseWheel(nFlags, zDelta, point);
}
void CPagerangeDlg::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);
}
BOOL CPagerangeDlg::OnEraseBkgnd(CDC* pDC) {
	return TRUE;
}
HBRUSH CPagerangeDlg::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor) {
	CRect rcClient;
	pWnd->GetClientRect(rcClient);
	if (nCtlColor == CTLCOLOR_STATIC) {
		if (m_hBgBrush) {
			::DeleteObject(m_hBgBrush);
			m_hBgBrush = NULL;
		}
		m_hBgBrush = ::CreateSolidBrush(CSkinMgr::Get()->m_clrDlgBg.ToCOLORREF());
		pDC->SetTextColor(CSkinMgr::Get()->m_clrText36.ToCOLORREF());
		pDC->SetBkColor(CSkinMgr::Get()->m_clrDlgBg.ToCOLORREF());
		pDC->FillSolidRect(rcClient, CSkinMgr::Get()->m_clrDlgBg.ToCOLORREF());
		return m_hBgBrush;

	}
	else if (nCtlColor == CTLCOLOR_EDIT) {
		
		pDC->SelectObject(GetFont());
		return CSkinMgr::Get()->ApplyDlgField(pDC, pWnd->IsWindowEnabled());
	}
	else if (nCtlColor == CTLCOLOR_BTN) {
		pDC->SelectObject(GetFont());
		return CSkinMgr::Get()->ApplyDlgField(pDC, pWnd->IsWindowEnabled());
	}

	if (m_hBgBrush) {
		::DeleteObject(m_hBgBrush);
		m_hBgBrush = NULL;
	}
	m_hBgBrush = ::CreateSolidBrush(CSkinMgr::Get()->m_clrDlgBg.ToCOLORREF());
	return m_hBgBrush;
}

LRESULT CPagerangeDlg::OnMouseLeave(WPARAM wParam, LPARAM lParam)
{
	m_uStatus &= (~CBS_OVER);
	m_uStatus &= (~CBS_TRACKING);
	
	
	return 0;
}
LRESULT CPagerangeDlg::OnMouseHover(WPARAM wParam, LPARAM lParam)
{
	m_uStatus |= CBS_OVER;
	return 0;
}
void CPagerangeDlg::OnShowWindow(BOOL bShow, UINT nStatus)
{
	CWnd::OnShowWindow(bShow, nStatus);
	if (bShow) {
		SetCapture();
	}
	else {
		if (this == GetCapture()) {
			ReleaseCapture();
		}
	}
}