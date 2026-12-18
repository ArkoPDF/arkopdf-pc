#include "pch.h"
#include "../pdfnavpanel.h"
#include "../showview.h"

#include "../framework.h"


#ifndef SHARED_HANDLERS
#include "../AmindPDF.h"
#endif
#include "../pdfview.h"
#include "../editcontent/editcontent_undo.h"
#include "../AmindPDFDoc.h"

#include "../Amd_Language.h"
#include "../Resource.h"
#include "../pdfnavpanel.h"
#include "searchview.h"
#include "../toolpane/maintoolpane_btns.h"
#include "../rightpanel/AmdEdt_FindResultView.h"
#include "../AmdEdt_ProgresseCtrl.h"
#include "advschdlgs.h"
#include "../ui_style.h"
#include "../SkinMgr/SkinMgr.h"




CAmdEdt_SearchTitleWnd::CAmdEdt_SearchTitleWnd() {
	m_pCurMouseOverBtn = NULL;
	m_pCurSelBtn = NULL;
	m_pAdvSchDlg = NULL;
	m_bCurDoc = FALSE;
	m_bAllOpenDoc = FALSE;
}
CAmdEdt_SearchTitleWnd::~CAmdEdt_SearchTitleWnd() {
	if (m_pAdvSchDlg) {
		if (m_pAdvSchDlg->GetSafeHwnd()) {
			m_pAdvSchDlg->DestroyWindow();
		}
		delete m_pAdvSchDlg;
	}
}
BEGIN_MESSAGE_MAP(CAmdEdt_SearchTitleWnd, CAmdEdt_NavTitleWnd)
	ON_WM_LBUTTONUP()
	ON_WM_KEYDOWN()
	ON_WM_LBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_WM_PAINT()
	ON_WM_ERASEBKGND()
	ON_WM_MOUSELEAVE()
	ON_WM_SIZE()
	ON_WM_CREATE()
	ON_COMMAND(ID_NAV_SEARCH_NORMAL, OnNavSearch)
	ON_COMMAND(ID_NAV_SEARCH_REPLACE, OnNavSearchReplace)
	ON_COMMAND(ID_NAV_SEARCH_ADVANCE, OnNavSearchAdvance)
END_MESSAGE_MAP()

void CAmdEdt_SearchTitleWnd::CreatWnd(CWnd* pParent, const CString& csTitle, const CRect& rcWnd)
{

}

void CAmdEdt_SearchTitleWnd::OnLButtonUp(UINT nFlags, CPoint point)
{
	












	CAmdEdt_MainToolBtn* pBtn = HitTestBtns(point);
	if (pBtn) {
		if (m_pCurSelBtn) {
			m_pCurSelBtn->SetCheck(FALSE);
			pBtn->SetCheck(TRUE);
			m_pCurSelBtn = pBtn;
		}
		pBtn->LButtonUp(point);
	}
	Invalidate();
	CWnd::OnLButtonUp(nFlags, point);
}


void CAmdEdt_SearchTitleWnd::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	
	CWnd::OnKeyDown(nChar, nRepCnt, nFlags);
}


void CAmdEdt_SearchTitleWnd::OnLButtonDown(UINT nFlags, CPoint point)
{
	m_ptLBtnDown = point;
	CAmdEdt_MainToolBtn* pBtn = HitTestBtns(point);
	if (pBtn) {
		if (pBtn == m_pCurSelBtn) {
			return;
		}
		pBtn->LButtonDown(point);
		
		return;
	}
	CWnd::OnLButtonDown(nFlags, point);
}

CAmdEdt_MainToolBtn* CAmdEdt_SearchTitleWnd::HitTestBtns(const CPoint& point) {
	if (!m_pToolGroup) {
		return NULL;
	}
	int nBtns = m_pToolGroup->GetBtnCount();
	CAmdEdt_MainToolBtn* pBtn = (CAmdEdt_MainToolBtn*)m_pToolGroup->GetBtn(point);
	if (pBtn && pBtn->IsVisible()) {
		return pBtn;
	}
	return NULL;
}
void CAmdEdt_SearchTitleWnd::OnMouseMove(UINT nFlags, CPoint point)
{
	
	CAmdEdt_MainToolBtn* pBtn = HitTestBtns(point);
	if (pBtn != m_pCurMouseOverBtn) {
		if (m_pCurMouseOverBtn) {
			m_pCurMouseOverBtn->MouseLeave();
			m_pCurMouseOverBtn = NULL;
		}
		if (pBtn) {
			m_pCurMouseOverBtn = pBtn;
			m_pCurMouseOverBtn->MouseHover();
		}

	}
	








	CWnd::OnMouseMove(nFlags, point);
}


void CAmdEdt_SearchTitleWnd::OnPaint()
{
	CPaintDC dc(this); 
					   
					   
	CRect rcClient;
	this->GetClientRect(rcClient);
	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(&dc, rcClient.Width(), rcClient.Height());
	CBitmap* pOldBmp = memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);

	
	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CSkinMgr::FilleRect(g, rcClient, pSkinMgr->m_clrNavViewTitleWndBg);

	if (!m_csTitle.IsEmpty()) {
		CRect rcText = rcClient;
		rcText.left = rcClient.left + NAV_TITLE_BAR_HMAGIN;
		rcText.top += NAVE_TITLE_BAR_VMARGIN;
		rcText.bottom = rcClient.top + NAV_TITLE_BAR_HEIGHT;
		if (m_pToolGroup) {
			CRect rcGroup = m_pToolGroup->GetRect();
			rcText.bottom = rcGroup.top - 1;
		}
		RectF rc;
		rc.X = rcText.left; rc.Y = rcText.top; rc.Width = rcText.Width(); rc.Height = rcText.Height();
		CSkinMgr::DrawText(g, m_csTitle, rc, FALSE, FALSE, TRUE, pSkinMgr->m_clrText61,
			pSkinMgr->m_csFontMain, pSkinMgr->m_fMainBarFontSize, FontStyleRegular);
	}
	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	pWinDC->Attach(memDC.GetSafeHdc());
	if (m_pToolGroup) {
		m_pToolGroup->DrawBtns(g, &memDC, pWinDC);
	}
	

	pWinDC->Release();
	

	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	if (pOldBmp) {
		memDC.SelectObject(pOldBmp);
	}
	memBmp.DeleteObject();
	memDC.DeleteDC();
}

void CAmdEdt_SearchTitleWnd::CalcSize(int& width, int& height)
{
	height = NAVE_TITLE_BAR_VMARGIN;
	height += NAV_TITLE_BAR_HEIGHT;
	height += NAV_TITLE_BAR_VSPACE;

	if (m_pToolGroup) {
		m_pToolGroup->SetFixedWidth(width);
		m_pToolGroup->SetStartPos(CPoint(NAV_TITLE_BAR_HMAGIN, height), TRUE);
		CRect rcGroup = m_pToolGroup->GetRect();
		height += rcGroup.Height();
		height += NAVE_TITLE_BAR_VMARGIN;

	}

}
BOOL CAmdEdt_SearchTitleWnd::OnEraseBkgnd(CDC* pDC)
{
	
	return TRUE;
	
}

static _NavPaneTitleBtn g_NavSearchTitleBtns[] = {
	{ID_NAV_SEARCH_NORMAL, IDS_NAV_SEARCH_NORMAL_TIP, ICON_NAVBAR_SEARCH_SEARCH, 0},
	{ID_NAV_SEARCH_REPLACE,  IDS_NAV_SEARCH_REPLACE_TIP, ICON_NAVBAR_SEARCH_FINDREPLACE, 0},
	{ID_NAV_SEARCH_ADVANCE,  IDS_NAV_SEARCH_ADVANCE_TIP, ICON_NAVBAR_SEARCH_ADVSEARCH, 0}
	
};
int CAmdEdt_SearchTitleWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (-1 == CWnd::OnCreate(lpCreateStruct)) {
		return -1;
	}



	m_TipCtrl.Create(this);
	CMFCToolTipInfo info;
	info.m_bDrawDescription = TRUE;
	info.m_bDrawIcon = FALSE;
	info.m_bBoldLabel = TRUE;
	info.m_bRoundedCorners = TRUE;
	info.m_clrFill = CSkinMgr::Get()->m_clrTabHov.ToCOLORREF();
	
	info.m_clrBorder = CSkinMgr::Get()->m_clrDlgBlockBorder.ToCOLORREF();
	info.m_clrText = CSkinMgr::Get()->m_clrText61.ToCOLORREF();
	
	m_TipCtrl.SetParams(&info);

	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	pSkinMgr->LoadNavSearchViewToolbarIcons();
	
	m_pToolGroup = new CAmdEdt_MainToolGroup(this, FALSE);
	m_pToolGroup->ShowTitle(FALSE);
	int nBtns = sizeof(g_NavSearchTitleBtns) / sizeof(_NavPaneTitleBtn);
	for (int i = 0; i < nBtns; i++) {
		CString csTip;
		if (g_NavSearchTitleBtns[i].uTipID > 0) {
			csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", g_NavSearchTitleBtns[i].uTipID);
		}
		CAmdEdt_MainToolBtn* pBtn = new CAmdEdt_MainToolBtn;
		
		
		pBtn->CreateButton(L"", csTip, CRect(0, 0, 0, 0), this, this, L"", g_NavSearchTitleBtns[i].uCmdID);
		pBtn->SetBgClr(pSkinMgr->m_clrNavViewTitleWndBg);
		pBtn->SetHoveringBg(pSkinMgr->m_clrNavViewTitleBtnHovering);
		pBtn->SetSelBgClr(pSkinMgr->m_clrNavViewTitleBtnSelected);
		pBtn->SetBmps(pSkinMgr->GetNavSearchViewToolbarIcon(g_NavSearchTitleBtns[i].uBmpID),
			pSkinMgr->GetNavSearchViewToolbarIcon(g_NavSearchTitleBtns[i].uBmpColdID));

		
		pBtn->UseBkg(TRUE, TRUE);
		m_pToolGroup->AddBtn(pBtn, g_NavSearchTitleBtns[i].uCmdID);
		if (g_NavSearchTitleBtns[i].uCmdID == ID_NAV_SEARCH_NORMAL) {
			m_pCurSelBtn = pBtn;
			pBtn->SetCheck(TRUE);
		}
	}

	return 0;
}
void CAmdEdt_SearchTitleWnd::OnSize(UINT nType, int cx, int cy) {
	CWnd::OnSize(nType, cx, cy);
	if (0 == cx || 0 == cy) {
		return;
	}
	CRect rcClient;
	GetClientRect(&rcClient);
	int height = NAVE_TITLE_BAR_VMARGIN; 
	height += NAV_TITLE_BAR_HEIGHT;
	height += NAV_TITLE_BAR_VSPACE;
	
	if (m_pToolGroup) {
		int nBtns = m_pToolGroup->GetBtnCount();
		for (int i = 0; i < nBtns; i++) {
			CAmdEdt_MainToolBtn* pBtn = (CAmdEdt_MainToolBtn*)m_pToolGroup->GetBtn(i);
			if (pBtn) {
				m_TipCtrl.DelTool(this, pBtn->GetCmdID());
			}
		}
		m_pToolGroup->SetFixedWidth(rcClient.Width());
		m_pToolGroup->SetStartPos(CPoint(NAV_TITLE_BAR_HMAGIN, height), TRUE);
		CRect rcGroup = m_pToolGroup->GetRect();
		height += rcGroup.Height();
		height += NAVE_TITLE_BAR_VMARGIN;

		
		for (int i = 0; i < nBtns; i++) {
			CAmdEdt_MainToolBtn* pBtn = (CAmdEdt_MainToolBtn*)m_pToolGroup->GetBtn(i);
			if (pBtn) {
				CRect rcBtn;
				pBtn->GetRect(&rcBtn);
				CString csTip = pBtn->GetTip();

				m_TipCtrl.AddTool(this, csTip, rcBtn, pBtn->GetCmdID());
			}
		}
	}
}
void CAmdEdt_SearchTitleWnd::OnNavSearch()
{
	((CAmdEdt_NavSearchingView*)m_pAssocWnd)->OnShowSearchWnd();
	if (m_pToolGroup) {
		CAmdEdt_TitleBtn* pBtn = m_pToolGroup->GetBtnByCmdID(ID_NAV_SEARCH_NORMAL);
		if (pBtn) {
			pBtn->SetCheck(TRUE);
		}
		CAmdEdt_TitleBtn* pBtnReplace = m_pToolGroup->GetBtnByCmdID(ID_NAV_SEARCH_REPLACE);
		if (pBtnReplace) {
			pBtnReplace->SetCheck(FALSE);
		}
	}
}
void CAmdEdt_SearchTitleWnd::OnNavSearchReplace()
{
	((CAmdEdt_NavSearchingView*)m_pAssocWnd)->OnShowReplaceWnd();
	if (m_pToolGroup) {
		CAmdEdt_TitleBtn* pBtn = m_pToolGroup->GetBtnByCmdID(ID_NAV_SEARCH_NORMAL);
		if (pBtn) {
			pBtn->SetCheck(FALSE);
		}
		CAmdEdt_TitleBtn* pBtnReplace = m_pToolGroup->GetBtnByCmdID(ID_NAV_SEARCH_REPLACE);
		if (pBtnReplace) {
			pBtnReplace->SetCheck(TRUE);
		}
	}
}
void CAmdEdt_SearchTitleWnd::OnNavSearchAdvance()
{
	if (!m_pAdvSchDlg) {
		m_pAdvSchDlg = new CAdvSchDlg(this);
		if (!m_csFindWhat.IsEmpty()) {
			m_pAdvSchDlg->Init(m_csFindWhat, m_bCurDoc, m_bAllOpenDoc, m_csFolder);
		}
		m_pAdvSchDlg->Create(IDD_ADVSEARCH, AfxGetMainWnd());
	}
	
	m_pAdvSchDlg->ShowWindow(SW_SHOW);
}
void CAmdEdt_SearchTitleWnd::OnAdvSchDlgDestroy()
{
	if (m_pAdvSchDlg) {
		delete m_pAdvSchDlg;
		m_pAdvSchDlg = NULL;
	}
}


CNavSearchPanel::CNavSearchPanel(CAmdEdt_NavSearchingView* pView, CWnd* pParent)
	: CDialogEx(IDD, pParent)
{
	m_pSearchView = pView;
	m_hBgBrush = NULL;
	m_bEditHovering = FALSE;
	m_bCase = FALSE;
	m_bWord = FALSE;
	m_bComments = FALSE;

	m_bOveringBtnSch = FALSE;
}
CNavSearchPanel::~CNavSearchPanel()
{

}
void CNavSearchPanel::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);

	DDX_Control(pDX, IDC_EDIT_SEARCHWHAT, m_edtSearchWhat);

	DDX_Control(pDX, IDC_CHECK_CASE, m_chckCase);
	DDX_Control(pDX, IDC_CHECK_WHOLEWORD, m_chckWord);
	DDX_Control(pDX, IDC_CHECK_COMMENTS, m_chckComment);
	DDX_Text(pDX, IDC_EDIT_SEARCHWHAT, m_csSearchWhat);
}
BEGIN_MESSAGE_MAP(CNavSearchPanel, CDialogEx)

	ON_WM_DESTROY()
	ON_WM_PAINT()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_WM_CTLCOLOR()
	ON_WM_SIZE()
	ON_BN_CLICKED(IDC_BUTTON_SEARCH, OnBtnClickSearch)
	ON_BN_CLICKED(IDC_CHECK_CASE, OnCheckCase)
	ON_BN_CLICKED(IDC_CHECK_WHOLEWORD, OnCheckWord)
	ON_BN_CLICKED(IDC_CHECK_COMMENTS, OnCheckComments)
	ON_MESSAGE(WM_AMD_THEME_CHANGED, &CNavSearchPanel::OnThemeChanged)
END_MESSAGE_MAP()
BOOL CNavSearchPanel::PreTranslateMessage(MSG* pMsg)
{
	if (pMsg->message == WM_KEYDOWN) {
		if (pMsg->wParam == VK_RETURN) {
			OnBtnClickSearch();
			return TRUE;
		}
	}
	return CDialogEx::PreTranslateMessage(pMsg);
}
BOOL CNavSearchPanel::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));
	m_fontItem.CreateFont(22, 0, 0, 0, FW_NORMAL, FALSE, FALSE, 0,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, pSkinMgr->m_csFontMain);
	m_fontItem2.CreateFont(16, 0, 0, 0, FW_NORMAL, FALSE, FALSE, 0,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, pSkinMgr->m_csFontMain);





	
	CAmdEdt_CheckBtn* pCheckBtns2[3] = { &m_chckCase, &m_chckWord, &m_chckComment };
	
	for (int i = 0; i < (sizeof(pCheckBtns2) / sizeof(CAmdEdt_CheckBtn*)); i++) {
	
	
		pCheckBtns2[i]->SetBgClr(pSkinMgr->m_clrNavViewBg);
		pCheckBtns2[i]->LoadColorsFromSkinMgr();
		pCheckBtns2[i]->SetCheck(i == 2 ? BST_CHECKED : BST_UNCHECKED);
	}
	m_edtSearchWhat.SetVCenterText(TRUE);
	m_edtSearchWhat.SetParentDrawnBorder();	
	m_bComments = TRUE;
	return TRUE;
}

HBRUSH CNavSearchPanel::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
{
	if (NULL == m_hBgBrush) {
		Color clr = CSkinMgr::Get()->m_clrNavViewBg;
		m_hBgBrush = ::CreateSolidBrush(clr.ToCOLORREF());
	}
	if (nCtlColor == CTLCOLOR_BTN) {
		pDC->SelectObject(&m_fontItem);
	}
	else if (nCtlColor == CTLCOLOR_EDIT) {
		CSkinMgr* pSkin = CSkinMgr::Get();
		BOOL bEnabled = pWnd->IsWindowEnabled();
		
		pDC->SetTextColor((bEnabled ? pSkin->m_clrDlgEditText : pSkin->m_clrDlgEditTextCold).ToCOLORREF());
		return pSkin->ApplyDlgField(pDC, bEnabled);
	}
	else if (nCtlColor == CTLCOLOR_STATIC) {
		pDC->SetTextColor(CSkinMgr::Get()->m_clrText61.ToCOLORREF());
		pDC->SetBkMode(TRANSPARENT);
	}

	
	return m_hBgBrush;
}

void CNavSearchPanel::OnPaint()
{
	CPaintDC dc(this);
	CRect rcEdit;
	m_edtSearchWhat.GetWindowRect(&rcEdit);
	ScreenToClient(&rcEdit);

	CRect rcClient;
	this->GetClientRect(rcClient);
	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(&dc, rcClient.Width(), rcClient.Height());
	CBitmap* pOldBmp = memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);


	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	CSkinMgr::FilleRect(g, rcClient, CSkinMgr::Get()->m_clrNavViewBg);
	Color clrBorder = m_bEditHovering ? CSkinMgr::Get()->m_clrNavSearchEditBorderHovering : CSkinMgr::Get()->m_clrNavSearchEditBorderNormal;
	{
		_CalcSchBtnPos();
		Color clrBtnBg = CSkinMgr::Get()->m_clrNavViewBg;
		if (m_bOveringBtnSch) {
			clrBtnBg = CSkinMgr::Get()->m_clrNavBarBorder;
		}
		CSkinMgr::DrawRoundRect(g, m_rcBtnSch, 6, 1, clrBtnBg, TRUE, clrBtnBg);
		IPDF_DIBitmap* pBmp = CSkinMgr::Get()->GetNavSearchViewToolbarIcon(ICON_NAVBAR_SEARCH_SEARCH);
		IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
		pWinDC->Attach(memDC.GetSafeHdc());
		int left = m_rcBtnSch.left;
		int top = m_rcBtnSch.top + (m_rcBtnSch.Height() - pBmp->GetHeight()) / 2;
		if (top < m_rcBtnSch.top) {
			top = m_rcBtnSch.top;
		}
		pWinDC->SetDIBits(pBmp, left, top);
		pWinDC->Release();

		CRect rcBorder = rcEdit;
		rcBorder.right = m_rcBtnSch.right + 2;
		rcBorder.InflateRect(2, 2);
		
		CSkinMgr::DrawRoundRect(g, rcBorder, 6, 1, clrBorder, FALSE, clrBorder);
	}

	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	if (pOldBmp) {
		memDC.SelectObject(pOldBmp);
	}
	memBmp.DeleteObject();
	memDC.DeleteDC();
}
void CNavSearchPanel::_CalcSchBtnPos() {
	CRect rcClient;
	this->GetClientRect(&rcClient);
	CRect rcEdit;
	m_edtSearchWhat.GetWindowRect(&rcEdit);
	ScreenToClient(&rcEdit);
	int h = rcEdit.Height();
	m_rcBtnSch.right = rcClient.right - NAV_TITLE_BAR_HMAGIN - 2;
	m_rcBtnSch.left = m_rcBtnSch.right - h;
	m_rcBtnSch.top = rcEdit.top;
	m_rcBtnSch.bottom = rcEdit.bottom;
}
void CNavSearchPanel::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);
	if (cx <= 0) {
		return;
	}
	CRect rcClient;
	this->GetClientRect(&rcClient);
	if (m_edtSearchWhat.GetSafeHwnd()) {
		CRect rcEdit;
		m_edtSearchWhat.GetWindowRect(&rcEdit);
		ScreenToClient(&rcEdit);
		_CalcSchBtnPos();
		int dx = m_rcBtnSch.left - rcEdit.right - 4;
		rcEdit.right += dx;
		m_edtSearchWhat.MoveWindow(rcEdit);
	}
	
}

void CNavSearchPanel::OnDestroy()
{
	CDialogEx::OnDestroy();
	m_fontItem.DeleteObject();
	m_fontItem2.DeleteObject();
	if (m_hBgBrush) {
		::DeleteObject(m_hBgBrush);
	}
	
}
void CNavSearchPanel::OnLButtonUp(UINT nFlags, CPoint point)
{
	if (m_rcBtnSch.PtInRect(point)
		&& m_rcBtnSch.PtInRect(m_ptLBtnDown)) {
		OnBtnClickSearch();
		
	}
	m_ptLBtnDown = CPoint(-1, -1);
}
void CNavSearchPanel::OnLButtonDown(UINT nFlags, CPoint point)
{
	m_ptLBtnDown = point;
}
void CNavSearchPanel::OnMouseMove(UINT nFlags, CPoint point)
{
	CRect rcEdit;
	m_edtSearchWhat.GetWindowRect(&rcEdit);
	ScreenToClient(&rcEdit);
	CRect rcBorder = rcEdit;
	rcBorder.right = m_rcBtnSch.right + 2;
	rcBorder.InflateRect(2, 2);
	if (rcBorder.PtInRect(point)) {
		if (!m_bEditHovering) {
			m_bEditHovering = TRUE;
			InvalidateRect(&rcBorder);
		}
	}
	else {
		if (m_bEditHovering) {
			m_bEditHovering = FALSE;
			InvalidateRect(&rcBorder);
		}
	}
	BOOL bHoveringBtn = m_bOveringBtnSch;
	m_bOveringBtnSch = m_rcBtnSch.PtInRect(point);
	if (bHoveringBtn != m_bOveringBtnSch) {
		CRect rc = m_rcBtnSch;
		rc.InflateRect(2, 2);
		InvalidateRect(&rc);
	}

	
	CDialogEx::OnMouseMove(nFlags, point);
}
void CNavSearchPanel::OnBtnClickSearch()
{
	UpdateData(TRUE);
	if (m_pSearchView) {
		m_pSearchView->OnSearch(m_csSearchWhat, m_bCase, m_bWord, m_bComments);
	}
}

void CNavSearchPanel::OnCheckCase()
{
	m_bCase = m_chckCase.GetCheck() == BST_CHECKED;
}
void CNavSearchPanel::OnCheckWord()
{
	m_bWord = m_chckWord.GetCheck() == BST_CHECKED;
}
void CNavSearchPanel::OnCheckComments()
{
	m_bComments = m_chckComment.GetCheck() == BST_CHECKED;
}

LRESULT CNavSearchPanel::OnThemeChanged(WPARAM , LPARAM )
{
	
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CAmdEdt_CheckBtn* pCheckBtns2[3] = { &m_chckCase, &m_chckWord, &m_chckComment };
	for (int i = 0; i < 3; i++) {
		pCheckBtns2[i]->SetBgClr(pSkinMgr->m_clrNavViewBg);
		pCheckBtns2[i]->LoadColorsFromSkinMgr();
	}
	if (m_hBgBrush) {
		::DeleteObject(m_hBgBrush);
		m_hBgBrush = NULL;
	}
	Invalidate(TRUE);
	return 0;
}



CNavSearchReplacePanel::CNavSearchReplacePanel(CAmdEdt_NavSearchingView* pView, CWnd* pParent)
	: CDialogEx(IDD, pParent)
{
	m_pSearchView = pView;
	m_hBgBrush = NULL;
	m_bEditHovering = FALSE;
	m_bReplaceEditHovering = FALSE;
	m_bCase = FALSE;
	m_bWord = FALSE;
	m_iPage = -1;
	m_iFindPos = -1;
	m_pTextPage = NULL;
	m_nTotalReplaced = 0;
	m_pLastAddedFont = NULL;

	m_font_size = -1.f;
	m_font_clr = (unsigned int)-1;
	m_nBold = -1;
	m_nItalic = -1;
	m_bAuto = FALSE;
}
CNavSearchReplacePanel::~CNavSearchReplacePanel()
{

}
void CNavSearchReplacePanel::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);

	DDX_Control(pDX, IDC_EDIT_SEARCHWHAT, m_edtSearchWhat);
	DDX_Control(pDX, IDC_EDIT_REPLACE, m_edtReplace);
	DDX_Control(pDX, IDC_BTN_FINDPRV, m_btnFindPrev);
	DDX_Control(pDX, IDC_BTN_FINDNEXT, m_btnFindNext);
	DDX_Control(pDX, IDC_BTN_REPLACE, m_btnReplace);
	DDX_Control(pDX, IDC_BTN_REPLACEALL, m_btnReplaceAll);
	DDX_Control(pDX, IDC_CHECK_CASE, m_chckCase);
	DDX_Control(pDX, IDC_CHECK_WHOLEWORD, m_chckWord);
	DDX_Text(pDX, IDC_EDIT_SEARCHWHAT, m_csSearchWhat);
	DDX_Text(pDX, IDC_EDIT_REPLACE, m_csReplaceWith);
}
BEGIN_MESSAGE_MAP(CNavSearchReplacePanel, CDialogEx)

	ON_WM_DESTROY()
	ON_WM_PAINT()
	ON_WM_MOUSEMOVE()
	ON_WM_CTLCOLOR()
	ON_WM_SIZE()
	ON_BN_CLICKED(IDC_BTN_FINDPRV, OnBtnClickFindPrev)
	ON_BN_CLICKED(IDC_BTN_FINDNEXT, OnBtnClickFindNext)
	ON_BN_CLICKED(IDC_BTN_REPLACE, OnBtnClickReplace)
	ON_BN_CLICKED(IDC_BTN_REPLACEALL, OnBtnClickReplaceAll)
	ON_BN_CLICKED(IDC_CHECK_CASE, OnCheckCase)
	ON_BN_CLICKED(IDC_CHECK_WHOLEWORD, OnCheckWord)
	
	ON_EN_CHANGE(IDC_EDIT_SEARCHWHAT, &CNavSearchReplacePanel::OnEnChangeEditSearchwhat)
	ON_EN_CHANGE(IDC_EDIT_REPLACE, &CNavSearchReplacePanel::OnEnChangeEditReplace)
	ON_MESSAGE(WM_AMD_THEME_CHANGED, &CNavSearchReplacePanel::OnThemeChanged)
END_MESSAGE_MAP()

void CNavSearchReplacePanel::SetStartPage(int iPage) 
{ m_iPage = iPage; 
m_iFindPos = 0;
m_rcFirst = PDSDK_FloatRect();
m_rcLast = PDSDK_FloatRect();
m_pTextPage = NULL;
}
BOOL CNavSearchReplacePanel::PreTranslateMessage(MSG* pMsg)
{
	if (pMsg->message == WM_KEYDOWN) {
		if (pMsg->wParam == VK_RETURN) {
			CWnd* pFocuseWnd = GetFocus();
			if (GetDlgItem(IDC_EDIT_REPLACE) == pFocuseWnd) {
				OnBtnClickReplace();
			}
			else {
				OnBtnClickFindNext();
			}
			
			return TRUE;
		}
	}
	return CDialogEx::PreTranslateMessage(pMsg);
}
BOOL CNavSearchReplacePanel::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));
	m_fontItem.CreateFont(22, 0, 0, 0, FW_NORMAL, FALSE, FALSE, 0,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, FONT_MAIN_USED);
	m_fontItem2.CreateFont(26, 0, 0, 0, FW_NORMAL, FALSE, FALSE, 0,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, FONT_MAIN_USED);

	m_edtSearchWhat.SetFont(&m_fontItem2);
	m_edtReplace.SetFont(&m_fontItem2);
	m_edtSearchWhat.SetVCenterText(TRUE);
	m_edtReplace.SetVCenterText(TRUE);
	m_edtSearchWhat.SetParentDrawnBorder();	
	m_edtReplace.SetParentDrawnBorder();
	CAmdEdt_CheckBtn* pCheckBtns2[2] = { &m_chckCase, &m_chckWord, };
	for (int i = 0; i < (sizeof(pCheckBtns2) / sizeof(CAmdEdt_CheckBtn*)); i++) {
	
	
		pCheckBtns2[i]->SetCheck(i == 2 ? BST_CHECKED : BST_UNCHECKED);;
		pCheckBtns2[i]->SetBgClr(pSkinMgr->m_clrNavViewBg);
		pCheckBtns2[i]->LoadColorsFromSkinMgr();
	}

	CAmdEdt_LoginButton* arrBtns[4] = { &m_btnFindPrev, &m_btnFindNext, &m_btnReplace, &m_btnReplaceAll };
	int nBtns = sizeof(arrBtns) / sizeof(CAmdEdt_LoginButton*);
	for (int i = 0; i < nBtns; i++) {
		arrBtns[i]->SetBgClr(pSkinMgr->m_clrNavViewBg);
		arrBtns[i]->SetColors(pSkinMgr->m_clrNavSearchReplaceBtnBgNormal, pSkinMgr->m_clrNavSearchReplaceBtnBgHovering, pSkinMgr->m_clrNavSearchReplaceBtnBgDisable);
		arrBtns[i]->SetBorderColors(pSkinMgr->m_clrNavSearchReplaceBtnBorderNormal,
			pSkinMgr->m_clrNavSearchReplaceBtnBorderHovering, pSkinMgr->m_clrNavSearchReplaceBtnBorderDisable);
		arrBtns[i]->SetTextColors(pSkinMgr->m_clrNavSearchReplaceBtnTextNormal,
			pSkinMgr->m_clrNavSearchReplaceBtnTextHovering,
			pSkinMgr->m_clrNavSearchReplaceBtnTextDisable);
		
		arrBtns[i]->EnableWindow(FALSE);
	}
	
	return TRUE;
}

HBRUSH CNavSearchReplacePanel::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
{
	if (nCtlColor == CTLCOLOR_BTN) {
		pDC->SelectObject(&m_fontItem);
	}
	else if (nCtlColor == CTLCOLOR_EDIT) {
		pDC->SelectObject(&m_fontItem2);
		CSkinMgr* pSkin = CSkinMgr::Get();
		BOOL bEnabled = pWnd->IsWindowEnabled();
		
		pDC->SetTextColor((bEnabled ? pSkin->m_clrDlgEditText : pSkin->m_clrDlgEditTextCold).ToCOLORREF());
		return pSkin->ApplyDlgField(pDC, bEnabled);
	}
	else if (nCtlColor == CTLCOLOR_STATIC) {
		
		
		pDC->SetTextColor(CSkinMgr::Get()->m_clrText61.ToCOLORREF());
		pDC->SetBkMode(TRANSPARENT);
	}

	if (NULL == m_hBgBrush) {
		Color clr = CSkinMgr::Get()->m_clrNavViewBg;
		m_hBgBrush = ::CreateSolidBrush(clr.ToCOLORREF());
	}
	return m_hBgBrush;
}
void CNavSearchReplacePanel::OnPaint()
{
	CPaintDC dc(this);
	CRect rcEdit;
	m_edtSearchWhat.GetWindowRect(&rcEdit);
	ScreenToClient(&rcEdit);
	rcEdit.InflateRect(4, 4);

	
	CRect rcEditReplace;
	m_edtReplace.GetWindowRect(&rcEditReplace);
	ScreenToClient(&rcEditReplace);
	rcEditReplace.InflateRect(4, 4);

	CRect rcClient;
	this->GetClientRect(rcClient);
	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(&dc, rcClient.Width(), rcClient.Height());
	CBitmap* pOldBmp = memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);


	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	CSkinMgr::FilleRect(g, rcClient, CSkinMgr::Get()->m_clrNavViewBg);

	
	
	Color clrBorder = m_bEditHovering ? CSkinMgr::Get()->m_clrDlgEditBorderHov : CSkinMgr::Get()->m_clrDlgEditBorderN;
	{
		CSkinMgr::DrawRoundRect(g, rcEdit, 6, 1, clrBorder, FALSE, clrBorder);
	}
	clrBorder = m_bReplaceEditHovering ? CSkinMgr::Get()->m_clrDlgEditBorderHov : CSkinMgr::Get()->m_clrDlgEditBorderN;
	{
		CSkinMgr::DrawRoundRect(g, rcEditReplace, 6, 1, clrBorder, FALSE, clrBorder);
	}

	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	if (pOldBmp) {
		memDC.SelectObject(pOldBmp);
	}
	memBmp.DeleteObject();
	memDC.DeleteDC();
}

void CNavSearchReplacePanel::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);
	CRect rcClient;
	this->GetClientRect(rcClient);
	int dx = 0;
	if (m_btnFindNext.GetSafeHwnd()) {
		CRect rcBtn;
		m_btnFindNext.GetWindowRect(&rcBtn);
		ScreenToClient(&rcBtn);
		
		dx = rcClient.right - rcBtn.right - 8;
		
		CRect rcBtnPrev;
		m_btnFindPrev.GetWindowRect(&rcBtnPrev);
		ScreenToClient(&rcBtnPrev);
		if ((rcBtnPrev.left + dx) < 0) {
			dx = 0;
		}
		if (dx != 0) {
			rcBtn.OffsetRect(dx, 0);
			m_btnFindNext.MoveWindow(&rcBtn);
			rcBtnPrev.OffsetRect(dx, 0);
			m_btnFindPrev.MoveWindow(&rcBtnPrev);
		}
		CRect rcBtnReplace;
		m_btnReplace.GetWindowRect(&rcBtnReplace);
		ScreenToClient(&rcBtnReplace);
		CRect rcBtnReplaceAll;
		m_btnReplaceAll.GetWindowRect(&rcBtnReplaceAll);
		ScreenToClient(&rcBtnReplaceAll);
		dx = rcClient.right - rcBtnReplaceAll.right - 8;
		if ((rcBtnReplace.left + dx) < 0) {
			dx = 0;
		}
		if (dx != 0) {
			rcBtnReplaceAll.OffsetRect(dx, 0);
			m_btnReplaceAll.MoveWindow(&rcBtnReplaceAll);
			rcBtnReplace.OffsetRect(dx, 0);
			m_btnReplace.MoveWindow(&rcBtnReplace);
		}

		CRect rcEdit;
		m_edtSearchWhat.GetWindowRect(&rcEdit);
		ScreenToClient(&rcEdit);
		rcEdit.right = rcClient.right-8;
		m_edtSearchWhat.MoveWindow(&rcEdit);

		CRect rcEdit2;
		m_edtReplace.GetWindowRect(&rcEdit2);
		ScreenToClient(&rcEdit2);
		rcEdit2.right = rcClient.right-8;
		m_edtReplace.MoveWindow(&rcEdit2);
	}

}

void CNavSearchReplacePanel::OnDestroy()
{
	CDialogEx::OnDestroy();
	m_fontItem.DeleteObject();
	m_fontItem2.DeleteObject();
	if (m_hBgBrush) {
		::DeleteObject(m_hBgBrush);
	}

}
void CNavSearchReplacePanel::OnMouseMove(UINT nFlags, CPoint point)
{
	CRect rcEdit;
	m_edtSearchWhat.GetWindowRect(&rcEdit);
	ScreenToClient(&rcEdit);
	rcEdit.InflateRect(8, 6);
	if (rcEdit.PtInRect(point)) {
		if (!m_bEditHovering) {
			m_bEditHovering = TRUE;
			InvalidateRect(&rcEdit);
		}
	}
	else {
		if (m_bEditHovering) {
			m_bEditHovering = FALSE;
			InvalidateRect(&rcEdit);
		}
	}
	m_edtReplace.GetWindowRect(&rcEdit);
	ScreenToClient(&rcEdit);
	rcEdit.InflateRect(8, 5);
	if (rcEdit.PtInRect(point)) {
		if (!m_bReplaceEditHovering) {
			m_bReplaceEditHovering = TRUE;
			InvalidateRect(&rcEdit);
		}
	}
	else {
		if (m_bReplaceEditHovering) {
			m_bReplaceEditHovering = FALSE;
			InvalidateRect(&rcEdit);
		}
	}

	
	CDialogEx::OnMouseMove(nFlags, point);
}


void CNavSearchReplacePanel::OnCheckCase()
{
	m_bCase = m_chckCase.GetCheck() == BST_CHECKED;
}
void CNavSearchReplacePanel::OnCheckWord()
{
	m_bWord = m_chckWord.GetCheck() == BST_CHECKED;
}

LRESULT CNavSearchReplacePanel::OnThemeChanged(WPARAM , LPARAM )
{
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CAmdEdt_CheckBtn* pCheckBtns2[2] = { &m_chckCase, &m_chckWord };
	for (int i = 0; i < 2; i++) {
		pCheckBtns2[i]->SetBgClr(pSkinMgr->m_clrNavViewBg);
		pCheckBtns2[i]->LoadColorsFromSkinMgr();
	}
	CAmdEdt_LoginButton* arrBtns[4] = { &m_btnFindPrev, &m_btnFindNext, &m_btnReplace, &m_btnReplaceAll };
	for (int i = 0; i < 4; i++) {
		arrBtns[i]->SetBgClr(pSkinMgr->m_clrNavViewBg);
		arrBtns[i]->SetColors(pSkinMgr->m_clrNavSearchReplaceBtnBgNormal,
			pSkinMgr->m_clrNavSearchReplaceBtnBgHovering, pSkinMgr->m_clrNavSearchReplaceBtnBgDisable);
		arrBtns[i]->SetBorderColors(pSkinMgr->m_clrNavSearchReplaceBtnBorderNormal,
			pSkinMgr->m_clrNavSearchReplaceBtnBorderHovering, pSkinMgr->m_clrNavSearchReplaceBtnBorderDisable);
		arrBtns[i]->SetTextColors(pSkinMgr->m_clrNavSearchReplaceBtnTextNormal,
			pSkinMgr->m_clrNavSearchReplaceBtnTextHovering,
			pSkinMgr->m_clrNavSearchReplaceBtnTextDisable);
	}
	if (m_hBgBrush) {
		::DeleteObject(m_hBgBrush);
		m_hBgBrush = NULL;
	}
	Invalidate(TRUE);
	return 0;
}
void CNavSearchReplacePanel::OnBtnClickFindNext()
{
	
	m_rcFirst = PDSDK_FloatRect();
	m_rcLast = PDSDK_FloatRect();
	CAmindPDFDoc* pDoc = m_pSearchView->GetAmdEdtDoc();
	if (NULL == pDoc) {
		return;
	}
	int nPages = pDoc->GetPageCount();
	CString csFind = m_csSearchWhat;
	UpdateData(TRUE);
	if (0 != csFind.Compare(m_csSearchWhat)) {
		m_iFindPos = 0;
	}

	if (!m_pTextPage) {
		if (-1 == m_iPage) {
			m_iPage = 0;
		}
		
		if (m_iPage >= nPages) {
			
			return;
		}
		m_pTextPage = pDoc->GetPageView(m_iPage)->GetPageText();
		int nFlag = 0;
		if (m_bCase) nFlag |= PDFFIND_MATCHCASE;
		if (m_bWord) nFlag |= PDFFIND_MATCHWHOLEWORD;
		m_iFindPos = m_pTextPage->FindFirst(m_csSearchWhat, nFlag, 0);
	}
	
	if (m_iFindPos > 0) {
		m_iFindPos = m_pTextPage->FindNext();
		if (m_iFindPos < 0) {
			pDoc->GetPageView(m_iPage)->ReLoadPageText();
			m_pTextPage = NULL;
			++m_iPage;
			m_iFindPos = 0;
			if (m_iPage >= nPages) {
				m_btnFindNext.EnableWindow(FALSE);
				return;
			}

			OnBtnClickFindNext();
			return;
		}
		int nRects = m_pTextPage->GetMatchedTextRectCount();
		
		PDSDK_FloatRect rcLine;
		for (int i = 0; i < nRects; i++) {
			PDSDK_FloatRect rc;
			m_pTextPage->GetMatchedTextRect(i, &rc);
			if (i == 0) {
				rcLine = rc;
				m_rcFirst = rc;
				m_rcLast = rc;
				continue;
			}
			m_rcLast = rc;
			float rcCenterY = rc.top + rc.Height() / 2;
			float rcLineY = rcLine.top + rcLine.Height() / 2;
			BOOL bNewLine = rcCenterY < rcLine.bottom || rc.left < rcLine.right;
			if (bNewLine) {
				break;
			}
			else {
				PDSDK_FloatRect rcUnion = rcLine;
				rcUnion.left = min(rcLine.left, rc.left);
				rcUnion.right = max(rcLine.right, rc.right);
				rcUnion.top = max(rcLine.top, rc.top);
				rcUnion.bottom = min(rcLine.bottom, rc.bottom);
				rcLine = rcUnion;

			}
		}
		m_pSearchView->m_pPDFView->GotoPage(m_iPage, &rcLine);
		m_btnFindPrev.EnableWindow(TRUE);
	}
	else {
		pDoc->GetPageView(m_iPage)->ReLoadPageText();
		m_pTextPage = NULL;
		++m_iPage;
		m_iFindPos = 0;
		if (m_iPage >= nPages) {
			m_btnFindNext.EnableWindow(FALSE);
			return;
		}

		OnBtnClickFindNext();
	}
}
void CNavSearchReplacePanel::OnBtnClickFindPrev()
{
	m_rcFirst = PDSDK_FloatRect();
	m_rcLast = PDSDK_FloatRect();

	CAmindPDFDoc* pDoc = m_pSearchView->GetAmdEdtDoc();
	if (NULL == pDoc) {
		return;
	}
	if (m_iFindPos <= 0 && m_iPage <0) {
		return;
	}
	int nPages = pDoc->GetPageCount();
	CString csFind = m_csSearchWhat;
	UpdateData(TRUE);
	if (0 != csFind.Compare(m_csSearchWhat)) {
		m_iFindPos = 0;
	}

	if (!m_pTextPage) {
		if (-1 == m_iPage) {
			m_iPage = 0;
		}
		
		if (m_iPage < 0) {
			
			return;
		}
		m_pTextPage = pDoc->GetPageView(m_iPage)->GetPageText();
		int nFlag = 0;
		if (m_bCase) nFlag |= PDFFIND_MATCHCASE;
		if (m_bWord) nFlag |= PDFFIND_MATCHWHOLEWORD;
		m_iFindPos = m_pTextPage->FindFirst(m_csSearchWhat, nFlag, 0);
		while (1) {
			int iPos = m_iFindPos;
			m_iFindPos = m_pTextPage->FindNext();
			if (m_iFindPos <= 0) {
				m_iFindPos = iPos;
				break;
			}
			
		}
	}
	
	if (m_iFindPos > 0) {
		m_iFindPos = m_pTextPage->FindPrev();
		if (m_iFindPos == 0) {
			pDoc->GetPageView(m_iPage)->ReLoadPageText();
			m_pTextPage = NULL;
			--m_iPage;
			m_iFindPos = 0;
			if (m_iPage < 0) {
				m_iPage = 0;
				m_btnFindPrev.EnableWindow(FALSE);
				return;
			}

			OnBtnClickFindPrev();
			return;
		}
		int nRects = m_pTextPage->GetMatchedTextRectCount();

		PDSDK_FloatRect rcLine;
		for (int i = 0; i < nRects; i++) {
			PDSDK_FloatRect rc;
			m_pTextPage->GetMatchedTextRect(i, &rc);
			if (i == 0) {
				rcLine = rc;
				m_rcFirst = rc;
				m_rcLast = rc;
				continue;
			}
			m_rcLast = rc;
			float rcCenterY = rc.top + rc.Height() / 2;
			float rcLineY = rcLine.top + rcLine.Height() / 2;
			BOOL bNewLine = rcCenterY < rcLine.bottom || rc.left < rcLine.right;
			if (bNewLine) {
				break;
			}
			else {
				PDSDK_FloatRect rcUnion = rcLine;
				rcUnion.left = min(rcLine.left, rc.left);
				rcUnion.right = max(rcLine.right, rc.right);
				rcUnion.top = max(rcLine.top, rc.top);
				rcUnion.bottom = min(rcLine.bottom, rc.bottom);
				rcLine = rcUnion;

			}
		}
		m_pSearchView->m_pPDFView->GotoPage(m_iPage, &rcLine);
		m_btnFindNext.EnableWindow(TRUE);
	}
	else {
		pDoc->GetPageView(m_iPage)->ReLoadPageText();
		m_pTextPage = NULL;
		--m_iPage;
		m_iFindPos = 0;
		if (m_iPage < 0) {
			m_iPage = 0;
			m_btnFindPrev.EnableWindow(FALSE);
			return;
		}
		
		OnBtnClickFindPrev();
	}
}

static int _GetCharsetFromUnicode(unsigned int word)
{
	
	if (word < 0x7F)
		return PDSDK_FONT_ANSI_CHARSET;
	


	int nACP = ::GetACP();
	if ((word >= 0x2E80 && word <= 0x2EFF) ||
		(word >= 0x3000 && word <= 0x303F) ||
		(word >= 0x3200 && word <= 0x32FF) ||
		(word >= 0x3300 && word <= 0x33FF) ||
		(word >= 0x3400 && word <= 0x4DB5) ||
		(word >= 0x4E00 && word <= 0x9FFF) ||
		(word >= 0xF900 && word <= 0xFAFF) ||
		(word >= 0xFE30 && word <= 0xFE4F) ||
		(word >= 0x20000 && word <= 0x2A6D6) ||
		(word >= 0x2F800 && word <= 0x2FA1F) ||
		(word >= 0xFF00 && word <= 0xFF5E))
	{
		switch (nACP)
		{
		case 932:
			return PDSDK_FONT_SHIFTJIS_CHARSET;
		case 936:
			return PDSDK_FONT_GB2312_CHARSET;
		case 950:
			return PDSDK_FONT_CHINESEBIG5_CHARSET;
		case 949:
			return PDSDK_FONT_HANGEUL_CHARSET;
		default:
			break;
		}
		return PDSDK_FONT_GB2312_CHARSET;
	}

	
	if (word == 0x20A9)
		return PDSDK_FONT_HANGEUL_CHARSET;
	if ((word >= 0x4E00 && word <= 0x9FA5) ||
		(word >= 0xE7C7 && word <= 0xE7F3) ||
		(word >= 0x3000 && word <= 0x303F)
		|| (word >= 0x2000 && word <= 0x206F)
		)
	{
		return PDSDK_FONT_GB2312_CHARSET;
	}

	if (((word >= 0x3040) && (word <= 0x309F)) ||
		((word >= 0x30A0) && (word <= 0x30FF)) ||
		((word >= 0x31F0) && (word <= 0x31FF)) ||
		((word >= 0xFF5F) && (word <= 0xFFEF)))
	{
		return PDSDK_FONT_SHIFTJIS_CHARSET;
	}

	if (((word >= 0xAC00) && (word <= 0xD7AF)) ||
		((word >= 0x1100) && (word <= 0x11FF)) ||
		((word >= 0x3130) && (word <= 0x318F)))
	{
		return PDSDK_FONT_HANGEUL_CHARSET;
	}

	if (word >= 0x0E00 && word <= 0x0E7F)
		return PDSDK_FONT_THAI_CHARSET;

	if ((word >= 0x0370 && word <= 0x03FF) ||
		(word >= 0x1F00 && word <= 0x1FFF))
		return PDSDK_FONT_GREEK_CHARSET;

	if ((word >= 0x0600 && word <= 0x06FF) ||
		(word >= 0xFB50 && word <= 0xFEFC))
		return PDSDK_FONT_ARABIC_CHARSET;

	if (word >= 0x0590 && word <= 0x05FF)
		return PDSDK_FONT_HEBREW_CHARSET;

	if (word >= 0x0400 && word <= 0x04FF)
		return PDSDK_FONT_RUSSIAN_CHARSET;

	if (word == 0x11E || word == 0x11F || word == 0x130 || word == 0x131 || word == 0x15E || word == 0x15F)
		return PDSDK_FONT_TURKISH_CHARSET;

	if (word >= 0x0100 && word <= 0x024F)
		return PDSDK_FONT_EASTEUROPE_CHARSET;

	if (word >= 0x1E00 && word <= 0x1EFF)
		return PDSDK_FONT_VIETNAMESE_CHARSET;

	return PDSDK_FONT_DEFAULT_CHARSET;
}

void CNavSearchReplacePanel::GetReplaceFont(const CString& csRepalce, int iStartCaret, int iEndCaret, IPDF_Paragraph* pPara)
{
	CAmindPDFDoc* pDoc = m_pSearchView->GetAmdEdtDoc();
	if (NULL == pDoc) {
		return;
	}
	if (m_bAuto) {
		int iFont = theApp.GetFontMapper()->FindFont(m_csFontName);
		if (iFont <= 0) {
			int charset = _GetCharsetFromUnicode(m_csReplaceWith[0]);
			iFont = theApp.GetFontMapper()->FindFont(charset);
		}
		if (iFont > 0) {
			m_pLastAddedFont = theApp.GetFontMapper()->AddFontToPDF(pDoc->GetPDDoc(), iFont);
		}
		return;
	}
	CString csFontName;
	BOOL bEmb = FALSE;
	iAmdEdt_PageView* pPageView = pDoc->GetPageView(m_iPage);
	if (pPageView) {
		IPDF_LogicalStructAnalyser* pAnalyser = pPageView->GetLogicalStructAnalyser();
		if (pAnalyser) {
			int nParas = pAnalyser->GetParagraphCount();
			if (nParas > 0) {
				IPDF_Font* pRepalceFont = NULL;
				IPDF_Font* pSrcFont = pPara->GetFont(iStartCaret);
				csFontName = pSrcFont->GetBaseFont();
				bEmb = pSrcFont->IsEmbbedded();
				if (pSrcFont && !bEmb) {
					BOOL bCanUse = TRUE;
					int nChars = csRepalce.GetLength();
					for (int i = 0; i < nChars; i++) {
						if (pSrcFont->IsCharExist(csRepalce[i])) {
							continue;
						}
						else {
							bCanUse = FALSE;
							break;
						}
					}
					if (bCanUse) {
						m_pLastAddedFont = pSrcFont;
					}

				}
			}
		}
	}
	int charset = _GetCharsetFromUnicode(m_csReplaceWith[0]);
	if (!m_pLastAddedFont) {
		
		if (!csFontName.IsEmpty()) {
			if (bEmb) {
				int iPos = csFontName.Find('+');
				if (iPos == 6) {
					CString csSub = csFontName.Right(csFontName.GetLength() - iPos - 1);
					csFontName = csSub;
					csFontName = theApp.GetFontMapper()->GetAltFaceName(csFontName);
				}
				LOGFONTW lf;
				lf.lfCharSet = charset;
				memset(lf.lfFaceName, 0, sizeof(lf.lfFaceName));
				memcpy(lf.lfFaceName, (void*)(LPCWSTR)csFontName, csFontName.GetLength() * sizeof(wchar_t));
				m_pLastAddedFont = pDoc->GetPDDoc()->AddWinFont(&lf, 0, TRUE);
			}
		}
		
	}
	if (!m_pLastAddedFont) {
		CString csFont = theApp.GetFontMapper()->GetDefualtFontName();
		int iFont = theApp.GetFontMapper()->FindFont(csFont);
		if (iFont <= 0) {
			iFont = theApp.GetFontMapper()->FindFont(charset);
		}
		if (iFont > 0) {
			m_pLastAddedFont = theApp.GetFontMapper()->AddFontToPDF(pDoc->GetPDDoc(), iFont);
		}
	}

}
void CNavSearchReplacePanel::OnBtnClickReplace()
{
	if (m_rcFirst.Width() == 0 || m_rcLast.Width() == 0) {
		OnBtnClickFindNext();
	}
	if (m_rcFirst.Width() == 0 || m_rcLast.Width() == 0) {
		return;
	}
	CAmindPDFDoc* pDoc = m_pSearchView->GetAmdEdtDoc();
	if (NULL == pDoc) {
		return;
	}
	iAmdEdt_PageView* pPageView = pDoc->GetPageView(m_iPage);
	if (NULL == pPageView) {
		return;
	}
	IPDF_LogicalStructAnalyser* pAnalyser = pPageView->GetLogicalStructAnalyser();
	if (NULL == pAnalyser) {
		return;
	}
	int nParas = pAnalyser->GetParagraphCount();
	if (0 == nParas) {
		return;
	}
	UpdateData(TRUE);
	if (m_csReplaceWith.IsEmpty()) {
		return;
	}
	PDSDK_FloatPoint pt;
	pt.x = m_rcFirst.left; 
	pt.y = m_rcFirst.top - m_rcFirst.Height() / 2;
	IPDF_Paragraph* pPara = pAnalyser->GetParagraph(&pt);
	if (NULL == pPara) {
		return;
	}
	int iStartCaret = pPara->GetCaretAt(&pt);
	PDSDK_FloatPoint pt2;
	pt2.x = m_rcLast.right; 
	pt2.y = m_rcLast.top - m_rcLast.Height() / 2;
	int iEndCaret = pPara->GetCaretAt(&pt2);
	if (iStartCaret == -1 || -1 == iEndCaret) {
		return;
	}
	PDSDK_FloatBox rcBox;
	pPara->GetBBox(&rcBox);
	
	GetReplaceFont(m_csReplaceWith, iStartCaret, iEndCaret, pPara);
	
	int iAnchor = iEndCaret;
	
	CAmdEdt_ParaUndo* pParaUndo = new CAmdEdt_ParaUndo(pPageView->GetDocument(),
		pPageView->GetPageViewIndex());

	IPDF_ParaUndoItem* pItem = pParaUndo->CreateSDKUndoItem(PDSDK_PARA_UNDOTYPE_REPLACETEXT);
	pPara->ReplaceTexts(iStartCaret, iEndCaret, m_csReplaceWith, m_pLastAddedFont, iAnchor,-1, -1,-1,-1, pItem);
	pPageView->GetDocument()->GetUndo()->AddItem(pParaUndo);

	PDSDK_FloatBox rcNewBox;
	pPara->GetBBox(&rcNewBox);

	CRect rc1;
	PDSDK_FloatRect rcOld(rcBox.left_bottom_x, rcBox.left_bottom_y,
		rcBox.right_top_x, rcBox.right_top_y);
	pPageView->PDFToView(rcOld, rc1);

	CRect rc2;
	PDSDK_FloatRect rcNew(rcNewBox.left_bottom_x, rcNewBox.left_bottom_y,
		rcNewBox.right_top_x, rcNewBox.right_top_y);
	pPageView->PDFToView(rcNew, rc2);
	CRect rc;
	rc.UnionRect(rc1, rc2);

	m_pSearchView->m_pPDFView->SetPDFContentChanged();
	m_pSearchView->m_pPDFView->InvalidateRect(&rc);
	pDoc->SetChanged(TRUE);
	pDoc->AddModifyPage(pPageView->GetPDPage()->GetHandler());
	m_rcFirst = PDSDK_FloatRect();
	m_rcLast = PDSDK_FloatRect();
	OnBtnClickFindNext();
}
void CNavSearchReplacePanel::OnBtnClickReplaceAll()
{
	m_nTotalReplaced = 0;
	SetDlgItemText(IDC_STATIC_PROGRESSTIP, L"");
	UpdateData(TRUE);
	CString csFind = m_csSearchWhat;
	if (csFind.IsEmpty()) {
		return;
	}
	if (m_csReplaceWith.IsEmpty()) {
		return;
	}
	CAmindPDFDoc* pDoc = m_pSearchView->GetAmdEdtDoc();
	if (NULL == pDoc) {
		return;
	}
	int nPages = pDoc->GetPageCount();
	
	CWnd* pMainFrame = AfxGetMainWnd();
	CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_NAV_SEARCH_REPLACE_TIP);
	CAmdEdt_ProgressPanel uiProgress(pMainFrame, csTip);
	uiProgress.SetText(csTip);
	uiProgress.SetRange(1, nPages);


	uiProgress.GoModal();

	
	for (int i = 0; i < nPages; i++) {
		if (uiProgress.Cancelled())
			break;

		ReplaceAll_Page(i);

		{ 
			uiProgress.SetPos(i+1);
			uiProgress.PeekAndPump();
			if (uiProgress.Cancelled()) {
				break;
			}
		}
	}
	pDoc->SetChanged(TRUE);
	m_pSearchView->m_pPDFView->SetPDFContentChanged();
	m_pSearchView->m_pPDFView->Invalidate();
	CString csFormat = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_NAV_SEARCH_PROGRESS_TIP);
	CString csTip2;
	csTip2.Format(csFormat, m_nTotalReplaced, m_nTotalReplaced);
	SetDlgItemText(IDC_STATIC_PROGRESSTIP, csTip2);
}

void CNavSearchReplacePanel::ReplaceAll_Page(int iPage)
{
	CAmindPDFDoc* pDoc = m_pSearchView->GetAmdEdtDoc();
	if (NULL == pDoc) {
		return;
	}
	
	
	CString csFind = m_csSearchWhat;
	if (csFind.IsEmpty()) {
		return;
	}
	iAmdEdt_PageView* pPageView = pDoc->GetPageView(iPage);
	if (NULL == pPageView) {
		return;
	}
	m_iPage = iPage;
	IPDF_Page* pPDPage = pPageView->GetPDPage();
	if (NULL == pPDPage) {
		return;
	}
	if (!pPDPage->IsParsed()) {
		pPDPage->ParseContent();
	}
	IPDF_LogicalStructAnalyser* pAnalyser = pPageView->GetLogicalStructAnalyser();
	if (NULL == pAnalyser) {
		return;
	}
	int nParas = pAnalyser->GetParagraphCount();
	if (0 == nParas) {
		return;
	}
	
	CTypedPtrArray<CPtrArray, _ReplaceParaInfo*> lsItem;
	m_pTextPage = pPageView->GetPageText();
	if (!m_pTextPage->IsParsed()) {
		m_pTextPage->ParseText();
	}
	int nFlag = 0;
	if (m_bCase) nFlag |= PDFFIND_MATCHCASE;
	if (m_bWord) nFlag |= PDFFIND_MATCHWHOLEWORD;
	int iPos = m_pTextPage->FindFirst(m_csSearchWhat, nFlag, 0);
	while (1) {
		iPos = m_pTextPage->FindNext();
		if (iPos <= 0) {
			break;
		}	
		int nRects = m_pTextPage->GetMatchedTextRectCount();
		for (int i = 0; i < nRects; i++) {
			PDSDK_FloatRect rc;
			m_pTextPage->GetMatchedTextRect(i, &rc);
			if (i == 0) {
				m_rcFirst = rc;
				m_rcLast = rc;
				continue;
			}
			m_rcLast = rc;
		}
		if (m_rcFirst.Width() == 0 || m_rcLast.Width() == 0) {
			continue;
		}
		
		PDSDK_FloatPoint pt;
		pt.x = m_rcFirst.left;
		pt.y = m_rcFirst.top - m_rcFirst.Height() / 2;
		IPDF_Paragraph* pPara = pAnalyser->GetParagraph(&pt);
		if (NULL == pPara) {
			continue;
		}
		_ReplaceParaInfo* pStore = NULL;
		int nItems = lsItem.GetSize();
		for (int i = nItems - 1; i >= 0; i--) {
			_ReplaceParaInfo* pItem = lsItem.GetAt(i);
			if (pItem) {
				if (pItem->m_pPara == pPara) {
					pStore = pItem;
					break;
				}
			}
		}
		if (NULL == pStore) {
			pStore = new _ReplaceParaInfo;
			pStore->m_pPara = pPara;
			lsItem.Add(pStore);
		}
		
		int iStartCaret = pPara->GetCaretAt(&pt);
		PDSDK_FloatPoint pt2;
		pt2.x = m_rcLast.right;
		pt2.y = m_rcLast.top - m_rcLast.Height() / 2;
		int iEndCaret = pPara->GetCaretAt(&pt2);
		if (iStartCaret == -1 || -1 == iEndCaret) {
			return;
		}
		pStore->arrCarets.Add(iStartCaret);
		pStore->arrCarets.Add(iEndCaret);
	}
	
	int nItems = lsItem.GetSize();
	for (int i = nItems - 1; i >= 0; i--) {
		_ReplaceParaInfo* pItem = lsItem.GetAt(i);
		if (pItem) {
			DoItemReplace(pItem);
			m_nTotalReplaced += (pItem->arrCarets.GetSize() / 2);
		}
	}
	if (nItems > 0) {
		pPageView->GetPDPage()->GenerateContent();
		pPageView->ReLoadPageText();
	}
	
}

void CNavSearchReplacePanel::DoItemReplace(_ReplaceParaInfo* pItem)
{
	
	int nCarets = pItem->arrCarets.GetSize();
	for (int i = nCarets - 1; i >= 0; i=i-2) {
		int iEnd = pItem->arrCarets.GetAt(i);
		int iStart = pItem->arrCarets.GetAt(i-1);
		int nAchor = iEnd;
		GetReplaceFont(m_csReplaceWith, iStart, iEnd, pItem->m_pPara);
	
	
		pItem->m_pPara->ReplaceTexts(iStart, iEnd, m_csReplaceWith, m_pLastAddedFont, nAchor,m_font_size, m_font_clr, m_nBold, m_nItalic, NULL);
	
	
	
	
	

	}
}

void CNavSearchReplacePanel::OnEnChangeEditSearchwhat()
{
	CString cs;
	GetDlgItemText(IDC_EDIT_SEARCHWHAT, cs);
	m_btnFindPrev.EnableWindow(!cs.IsEmpty());
	m_btnFindNext.EnableWindow(!cs.IsEmpty());
}


void CNavSearchReplacePanel::OnEnChangeEditReplace()
{
	CString csFind;
	GetDlgItemText(IDC_EDIT_SEARCHWHAT, csFind);

	CString cs;
	GetDlgItemText(IDC_EDIT_REPLACE, cs);
	m_btnReplace.EnableWindow(!cs.IsEmpty() && !csFind.IsEmpty());
	m_btnReplaceAll.EnableWindow(!cs.IsEmpty() && !csFind.IsEmpty());
}


IMPLEMENT_DYNCREATE(CAmdEdt_NavSearchingView, CView)

BEGIN_MESSAGE_MAP(CAmdEdt_NavSearchingView, CView)
	ON_WM_CREATE()
	ON_WM_CLOSE()
	ON_WM_DESTROY()
	ON_WM_SIZE()
	ON_WM_LBUTTONUP()
	ON_WM_LBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_WM_RBUTTONDOWN()
	ON_WM_RBUTTONUP()
	
	
	ON_MESSAGE(WM_MOUSELEAVE, OnMouseLeave)
	ON_MESSAGE(WM_MOUSEHOVER, OnMouseHover)

	ON_COMMAND(ID_FILE_PRINT, OnFilePrint)
	ON_COMMAND(ID_EDIT_UNDO, OnEditUndo)
	ON_UPDATE_COMMAND_UI(ID_EDIT_UNDO, OnUpdateEditUndo)
	ON_COMMAND(ID_EDIT_REDO, OnEditRedo)
	ON_UPDATE_COMMAND_UI(ID_EDIT_REDO, OnUpdateEditRedo)

	ON_WM_SHOWWINDOW()
	
END_MESSAGE_MAP()


CAmdEdt_NavSearchingView::CAmdEdt_NavSearchingView()
{
	m_pRightPanleView = NULL;
	m_pPDFView = NULL;
	m_pTitleWnd = NULL;
	m_pSearchPanel = NULL;
	m_pReplacePanel = NULL;
	m_pFindResultView = NULL;
	m_pAmdEdtDoc = NULL;

	m_font_size = -1.f;
	m_font_clr = (unsigned int)-1;
	m_nBold = -1;
	m_nItalic = -1;
	m_bAuto = FALSE;
}
CAmdEdt_NavSearchingView::~CAmdEdt_NavSearchingView()
{
}



void CAmdEdt_NavSearchingView::OnInitialUpdate()
{
	CView::OnInitialUpdate();
}
void CAmdEdt_NavSearchingView::OnDraw(CDC* pDC)
{
	
	CRect rcClient;
	this->GetClientRect(&rcClient);

	CDC memDC;
	memDC.CreateCompatibleDC(pDC);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(pDC, rcClient.Width(), rcClient.Height());
	memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);


	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	CSkinMgr::FilleRect(g, rcClient, CSkinMgr::Get()->m_clrNavViewBg);

	





	pDC->BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	memBmp.DeleteObject();
	memDC.DeleteDC();

}
BOOL CAmdEdt_NavSearchingView::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;
}

int CAmdEdt_NavSearchingView::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CView::OnCreate(lpCreateStruct) == -1)
		return -1;
	theApp.RegisterPageEvent(this);
	m_pSearchPanel = new CNavSearchPanel(this, this);
	m_pSearchPanel->Create(IDD_NAVSEARCHPANEL, this);
	m_pSearchPanel->ShowWindow(SW_SHOW);

	m_pReplacePanel = new CNavSearchReplacePanel(this, this);
	m_pReplacePanel->Create(IDD_NAV_SRCH_REPLACE, this);
	
	
	m_pFindResultView = new CAmdEdt_FindResultView;
	m_pFindResultView->SetAmdEdtDoc(m_pAmdEdtDoc);
	if (!m_pFindResultView->Create(NULL, NULL, WS_CHILD | WS_CLIPCHILDREN, CRect(0,0,0,0), this, 0)) {
		delete m_pFindResultView;
		m_pFindResultView = NULL;
	}
	m_pFindResultView->ShowWindow(SW_SHOW);


	return 0;
}

void CAmdEdt_NavSearchingView::OnClose()
{
	CView::OnClose();
}
void CAmdEdt_NavSearchingView::OnDestroy()
{
	theApp.RemovePageEvent(this);
	if (m_pSearchPanel) {
		m_pSearchPanel->DestroyWindow();
		delete m_pSearchPanel;
		m_pSearchPanel = NULL;
	}
	if (m_pReplacePanel) {
		m_pReplacePanel->DestroyWindow();
		delete m_pReplacePanel;
		m_pReplacePanel = NULL;
	}
	if (m_pFindResultView) {
		m_pFindResultView->DestroyWindow();
	}
	CView::OnDestroy();
}

void CAmdEdt_NavSearchingView::OnSize(UINT nType, int cx, int cy)
{
	CView::OnSize(nType, cx, cy);

	if (0 == cx || 0 == cy) {
		return;
	}

	CRect rcClient;
	this->GetClientRect(&rcClient);

	CWnd* pPane = m_pSearchPanel;
	if (m_pReplacePanel && m_pReplacePanel->IsWindowVisible()) {
		pPane = m_pReplacePanel;
	}
	CRect rcPane;
	pPane->GetWindowRect(&rcPane);
	int h = rcPane.Height();
	rcPane.top = rcClient.top;
	rcPane.left = rcClient.left;
	rcPane.right = rcClient.right - 1;
	rcPane.bottom = rcPane.top + h;
	pPane->MoveWindow(rcPane);

	CRect rcView = rcClient;
	rcView.top = rcPane.bottom;
	m_pFindResultView->MoveWindow(&rcView);
	
}


void CAmdEdt_NavSearchingView::OnLButtonDown(UINT nFlags, CPoint point)
{

	CWnd::OnLButtonDown(nFlags, point);
}
void CAmdEdt_NavSearchingView::OnLButtonUp(UINT nFlags, CPoint point)
{

	CWnd::OnLButtonUp(nFlags, point);
}
void CAmdEdt_NavSearchingView::OnMouseMove(UINT nFlags, CPoint point)
{
	CWnd::OnMouseMove(nFlags, point);

}
void CAmdEdt_NavSearchingView::OnRButtonDown(UINT nFlags, CPoint point)
{
	CWnd::OnRButtonDown(nFlags, point);
}
void CAmdEdt_NavSearchingView::OnRButtonUp(UINT nFlags, CPoint point)
{
	CWnd::OnRButtonUp(nFlags, point);
}
LRESULT CAmdEdt_NavSearchingView::OnMouseLeave(WPARAM wParam, LPARAM lParam)
{
	m_uStatus &= (~CBS_OVER);
	m_uStatus &= (~CBS_TRACKING);

	return 0;
}
LRESULT CAmdEdt_NavSearchingView::OnMouseHover(WPARAM wParam, LPARAM lParam)
{

	CWnd::OnMouseLeave();
	return 0;
}

void CAmdEdt_NavSearchingView::OnFilePrint()
{
	if (m_pPDFView) {
		m_pPDFView->OnFilePrint();
	}
}
void CAmdEdt_NavSearchingView::OnEditRedo()
{
	m_pAmdEdtDoc->GetUndo()->Redo();
}
void CAmdEdt_NavSearchingView::OnUpdateEditRedo(CCmdUI *pCmdUI)
{

}
void CAmdEdt_NavSearchingView::OnEditUndo()
{
	m_pAmdEdtDoc->GetUndo()->Undo();
}
void CAmdEdt_NavSearchingView::OnUpdateEditUndo(CCmdUI *pCmdUI)
{

}
void CAmdEdt_NavSearchingView::OnSearch(const CString& csFind, BOOL bCase, BOOL bWord, BOOL bComments)
{
	if (m_pSearchPanel) {
		CString cs;
		m_pSearchPanel->m_edtSearchWhat.GetWindowText(cs);
		if (cs.IsEmpty()) {
			m_pSearchPanel->m_edtSearchWhat.SetWindowText(csFind);
		}
		m_pSearchPanel->m_csSearchWhat = csFind;
		m_pSearchPanel->m_chckCase.SetCheck(bCase);
		m_pSearchPanel->m_chckWord.SetCheck(bWord);
		m_pSearchPanel->m_chckComment.SetCheck(bComments);
	}
	if (m_pFindResultView) {
		m_pFindResultView->StartSearch(csFind, bCase, bWord, bComments);
	}
}
void CAmdEdt_NavSearchingView::OnSearchReplace(const CString& csFind, const CString& csReplace, BOOL bCase, BOOL bWord, BOOL bComments)
{
	OnShowReplaceWnd();
	if (m_pReplacePanel) {
		if (m_bAuto) {
			m_pReplacePanel->SetFontInfo(m_csFontName, m_font_size, m_font_clr, m_nBold, m_nItalic);
		}
		CString cs;
		m_pReplacePanel->m_edtSearchWhat.GetWindowText(cs);
		if (cs.IsEmpty()) {
			m_pReplacePanel->m_edtSearchWhat.SetWindowText(csFind);
			m_pReplacePanel->m_csSearchWhat = csFind;
		}
		CString cs2;
		m_pReplacePanel->m_edtReplace.GetWindowText(cs2);
		if (cs2.IsEmpty()) {
			m_pReplacePanel->m_edtReplace.SetWindowText(csReplace);
		}
		m_pReplacePanel->m_csSearchWhat = csFind;
		m_pReplacePanel->m_chckCase.SetCheck(bCase);
		m_pReplacePanel->m_chckWord.SetCheck(bWord);
		m_pReplacePanel->m_csReplaceWith = csReplace;
		m_pReplacePanel->OnBtnClickReplaceAll();
	}
}
int CAmdEdt_NavSearchingView::GetSearchResultCount(int nMs)
{
	return (m_pFindResultView != NULL) ? m_pFindResultView->WaitAndGetResultCount(nMs) : -1;
}

int CAmdEdt_NavSearchingView::GetReplaceCount()
{
	return (m_pReplacePanel != NULL) ? m_pReplacePanel->GetTotalReplaced() : -1;
}

void CAmdEdt_NavSearchingView::OnSearchAdvance(const CString& csFind, BOOL bCurDoc, BOOL bAllOpenDoc, const CString& csFolder)
{




}

void CAmdEdt_NavSearchingView::OnShowSearchWnd()
{
	if (m_pSearchPanel->IsWindowVisible()) {
		return;
	}
	m_pReplacePanel->ShowWindow(SW_HIDE);
	m_pSearchPanel->ShowWindow(SW_SHOW);

	CRect rcClient;
	this->GetClientRect(&rcClient);
	CRect rcPane;
	m_pSearchPanel->GetWindowRect(&rcPane);
	this->ScreenToClient(&rcPane);
	CRect rcView = rcClient;
	rcView.top = rcPane.bottom + 1;
	m_pFindResultView->MoveWindow(&rcView);
}
void CAmdEdt_NavSearchingView::OnShowReplaceWnd()
{
	if (m_pReplacePanel->IsWindowVisible()) {
		return;
	}
	m_pSearchPanel->ShowWindow(SW_HIDE);
	m_pReplacePanel->ShowWindow(SW_SHOW);

	CRect rcClient;
	this->GetClientRect(&rcClient);
	CRect rcPane;
	m_pReplacePanel->GetWindowRect(&rcPane);
	this->ScreenToClient(&rcPane);
	int h = rcPane.Height();
	rcPane.top = rcClient.top;
	rcPane.left = rcClient.left;
	rcPane.right = rcClient.right - 12;
	rcPane.bottom = rcPane.top + h;
	m_pReplacePanel->MoveWindow(rcPane);

	CRect rcView = rcClient;
	rcView.top = rcPane.bottom + 1;
	m_pFindResultView->MoveWindow(&rcView);
}

void CAmdEdt_NavSearchingView::OnGotoPage(int iPage)
{
	if (m_pReplacePanel) {
		m_pReplacePanel->SetStartPage(iPage);
	}
}
void CAmdEdt_NavSearchingView::OnPageContentChange(iAmdEdt_Document *pDoc, const CUIntArray &arrPages)
{

}


