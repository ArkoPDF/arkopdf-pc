#include "pch.h"
#include "../framework.h"
#include "advschdlgs.h"
#include "../Amd_Language.h"

#include "../AmindPDF.h"
#include "../AmindPDFDoc.h"
#include "../online/online.h"
#include "../MainFrm.h"
#include "../titlebar/mainfrm_titletabbar.h"
#include "../PasswordProtectionDlg.h"
#include "../internalSDK/iAmdEdt_PageView.h"
#include "../pdfview.h"
#include "../PDSDK/include/ipdf_base.h"
#include "../ui_style.h"
#include "../SkinMgr/SkinMgr.h"

CAdvSchDlg::CAdvSchDlg(CWnd* pParent) :
	CDialogEx(IDD, pParent) {
	m_pSchDlg = NULL;
	m_pResultDlg = NULL;
	m_pReplaceDlg = NULL;
	m_pOwnerWnd = NULL;

	m_bCurDoc = FALSE;
	m_bAllOpenDoc =FALSE;
	m_bAutoAiJob = FALSE;
}
CAdvSchDlg::~CAdvSchDlg()
{

}
BEGIN_MESSAGE_MAP(CAdvSchDlg, CDialogEx)

	ON_WM_DESTROY()



	ON_WM_SIZE()

	
END_MESSAGE_MAP()
BOOL CAdvSchDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));
	m_pSchDlg = new CAdvSch_SchDlg(this);
	
	m_pSchDlg->Create(IDD_ADVSEARCH_CHILD_SEARCH, this);
	if (m_bAutoAiJob) {
		if (m_bAllOpenDoc) {
			m_pSchDlg->m_rdoAllOpenDoc.SetCheck(TRUE);
			m_pSchDlg->m_rdoFolder.SetCheck(FALSE);
			m_pSchDlg->m_rdoAllOpenDoc.SetCheck(FALSE);
		}
		if (m_bCurDoc) {
			m_pSchDlg->m_rdoCurDoc.SetCheck(TRUE);
			m_pSchDlg->m_rdoCurDoc.SetCheck(FALSE);
			m_pSchDlg->m_rdoFolder.SetCheck(FALSE);
		}
		if (!m_csFolder.IsEmpty()) {
			m_pSchDlg->m_rdoCurDoc.SetCheck(FALSE);
			m_pSchDlg->m_rdoAllOpenDoc.SetCheck(FALSE);
			m_pSchDlg->m_rdoFolder.SetCheck(TRUE);
			m_pSchDlg->m_edtFolder.EnableWindow(TRUE);
			m_pSchDlg->m_edtFolder.SetWindowTextW(m_csFolder);
		}
		m_pSchDlg->m_edtSearchWhat.SetWindowText(m_csFindWhat);
	}
	
	m_pSchDlg->ShowWindow(SW_SHOW);

	m_pResultDlg = new CAdvSch_SchResultDlg(this);
	m_pResultDlg->Create(IDD_ADVSEARCH_CHILD_SEARCHRESULT, this);
	m_pResultDlg->ShowWindow(SW_HIDE);
	if (m_bAutoAiJob) {
		StartSearch();
	}

	




	return TRUE;
}

void CAdvSchDlg::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);
	CRect rcClient;
	GetClientRect(&rcClient);
	if (m_pSchDlg) {
		m_pSchDlg->MoveWindow(&rcClient);
	}
}
void CAdvSchDlg::OnDestroy()
{
	if (m_pSchDlg) {
		m_pSchDlg->DestroyWindow();
		delete m_pSchDlg;
		m_pSchDlg = NULL;
	}
	if (m_pResultDlg) {
		m_pResultDlg->DestroyWindow();
		delete m_pResultDlg;
		m_pResultDlg = NULL;
	}
	CDialogEx::OnDestroy();
}
void CAdvSchDlg::StartSearch()
{
	m_pSchDlg->UpdateData(TRUE);
	m_pSchDlg->ShowWindow(SW_HIDE);
	m_pResultDlg->ShowWindow(SW_SHOW);


	m_pResultDlg->StartSearch(m_pSchDlg->m_nSchType, m_pSchDlg->m_csSearchWhat,
		m_pSchDlg->GetSchIn(),
		m_pSchDlg->m_bCase, m_pSchDlg->m_bWord, m_pSchDlg->m_bComments, m_pSchDlg->m_bBm, m_pSchDlg->m_bAttch);

}
void CAdvSchDlg::NewSearch()
{
	m_pSchDlg->ShowFolderEdit(FALSE);
	m_pSchDlg->ShowWindow(SW_SHOW);
	m_pResultDlg->ShowWindow(SW_HIDE);
}
void CAdvSchDlg::OnChiledCancel()
{
	OnCancel();
}


CAdvSch_SchDlg::CAdvSch_SchDlg(CWnd* pParent) :CDialogEx(IDD, pParent) {
	m_hBgBrush = NULL;
	m_bCase = FALSE;
	m_bWord = FALSE;
	m_bComments = FALSE;
	m_bBm = FALSE;
	m_bAttch = FALSE;
	m_bEditHovering = FALSE;
	m_bSchEditHovering = FALSE;
	m_nSchType = 0;
	m_bOveringBtnSch = FALSE;
	m_bShowFolder = FALSE;
	m_pBmpBrows = NULL;
}
CAdvSch_SchDlg::~CAdvSch_SchDlg() {

}

CString CAdvSch_SchDlg::GetSchIn() {
	if (m_nSchType == 1) {
		CString cs;
		m_rdoAllOpenDoc.GetWindowText(cs);
		return cs;
	}
	else if (m_nSchType == 2) {
		return m_csFolder;
	}
	CAmindPDFDoc* pDoc = (CAmindPDFDoc*)theApp.GetCurDoc();
	if (NULL == pDoc) {
		return L"";
	}
	
	CString csPath = theApp.GetCurDoc()->GetPath();;
	return csPath;
}
void CAdvSch_SchDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);

	DDX_Control(pDX, IDC_EDIT_SEARCHWHAT, m_edtSearchWhat);
	DDX_Control(pDX, IDC_BTN_SCH, m_btnSch);
	DDX_Control(pDX, IDCANCEL, m_btnCancel);

	DDX_Control(pDX, IDC_RDO_CURDOC, m_rdoCurDoc);
	DDX_Control(pDX, IDC_RDO_ALLOPEN, m_rdoAllOpenDoc);
	DDX_Control(pDX, IDC_RDO_FOLDER, m_rdoFolder);
	DDX_Control(pDX, IDC_EDIT_FOLDER, m_edtFolder);
	DDX_Control(pDX, IDC_BUTTON_BROUSE, m_btnBrows);

	DDX_Control(pDX, IDC_CHECK_CASE, m_chckCase);
	DDX_Control(pDX, IDC_CHECK_WHOLEWORD, m_chckWord);
	DDX_Control(pDX, IDC_CHECK_COMMENTS, m_chckComment);
	DDX_Control(pDX, IDC_CHECK_BM, m_chckBm);
	DDX_Control(pDX, IDC_CHECK_ATTCH, m_chckAttch);
	

	DDX_Text(pDX, IDC_EDIT_SEARCHWHAT, m_csSearchWhat);
	DDX_Text(pDX, IDC_EDIT_FOLDER, m_csFolder);
}
BEGIN_MESSAGE_MAP(CAdvSch_SchDlg, CDialogEx)

	ON_WM_DESTROY()
	ON_WM_PAINT()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_WM_CTLCOLOR()
	ON_WM_SIZE()
	ON_BN_CLICKED(IDC_RDO_CURDOC, OnRdoCurDoc)
	ON_BN_CLICKED(IDC_RDO_ALLOPEN, OnRdoAllOpenDoc)
	ON_BN_CLICKED(IDC_RDO_FOLDER, OnRdoSelectFolder)
	ON_BN_CLICKED(IDC_BTN_SCH, OnBtnClickSearch)
	ON_BN_CLICKED(IDC_BUTTON_BROUSE, OnBtnClickBrows)
	ON_BN_CLICKED(IDC_CHECK_CASE, OnCheckCase)
	ON_BN_CLICKED(IDC_CHECK_WHOLEWORD, OnCheckWord)
	ON_BN_CLICKED(IDC_CHECK_COMMENTS, OnCheckComments)
	ON_BN_CLICKED(IDC_CHECK_BM, OnCheckBm)
	ON_BN_CLICKED(IDC_CHECK_ATTCH, OnCheckAttach)
	ON_EN_CHANGE(IDC_EDIT_SEARCHWHAT, &CAdvSch_SchDlg::OnEnChangeEditSearchwhat)
	
END_MESSAGE_MAP()


BOOL CAdvSch_SchDlg::PreTranslateMessage(MSG* pMsg)
{
	if (pMsg->message == WM_KEYDOWN) {
		if (pMsg->wParam == VK_RETURN) {
			OnBtnClickSearch();

			return TRUE;
		}
	}
	return CDialogEx::PreTranslateMessage(pMsg);
}
void CAdvSch_SchDlg::ShowFolderEdit(BOOL bShow)
{

	if (bShow == m_bShowFolder) {
		return;
	}
	m_bShowFolder = bShow;
	UINT uFollowings[] = { IDC_STATIC_SEARCH,IDC_EDIT_SEARCHWHAT,IDC_CHECK_CASE,
		IDC_CHECK_WHOLEWORD,IDC_CHECK_COMMENTS,IDC_CHECK_BM,IDC_CHECK_ATTCH,IDC_STATIC_SEP,
		IDC_BTN_SCH,IDCANCEL };
	CRect rcEdit;
	m_edtFolder.GetWindowRect(&rcEdit);
	ScreenToClient(&rcEdit);
	CRect rcBrows;
	m_btnBrows.GetWindowRect(&rcBrows);
	ScreenToClient(&rcBrows);
	CRect rcLine;
	rcLine.UnionRect(&rcEdit, &rcBrows);
	int dy = 0;
	if (bShow) {
		m_edtFolder.ShowWindow(SW_SHOW);
		m_edtFolder.EnableWindow(TRUE);
		m_btnBrows.ShowWindow(SW_SHOW);
		m_btnBrows.EnableWindow(TRUE);
		dy = rcLine.Height();
	}
	else {
		m_edtFolder.ShowWindow(SW_HIDE);
		m_edtFolder.EnableWindow(FALSE);
		m_btnBrows.ShowWindow(SW_HIDE);
		m_btnBrows.EnableWindow(FALSE);
		dy = -rcLine.Height();
	}
	
	int nFollows = sizeof(uFollowings) / sizeof(UINT);
	for (int i = 0; i < nFollows; i++) {
		CWnd* pWidgets = GetDlgItem(uFollowings[i]);
		CRect rcWnd;
		pWidgets->GetWindowRect(&rcWnd);
		ScreenToClient(&rcWnd);
		rcWnd.OffsetRect(0, dy);
		pWidgets->MoveWindow(rcWnd);
	}
	CRect rcThis;
	GetWindowRect(rcThis);
	this->GetParent()->ScreenToClient(rcThis);
	rcThis.bottom += dy;
	MoveWindow(rcThis);
	Invalidate();
	UpdateWindow();

	CRect rcParent;
	this->GetParent()->GetWindowRect(rcParent);
	
	rcParent.bottom += dy;
	this->GetParent()->MoveWindow(rcParent);
	this->GetParent()->Invalidate();
	this->GetParent()->UpdateWindow();
	
}
BOOL CAdvSch_SchDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));
	m_fontItem.CreateFont(22, 0, 0, 0, FW_BOLD, FALSE, FALSE, 0,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, FONT_MAIN_USED);
	m_fontItem2.CreateFont(26, 0, 0, 0, FW_NORMAL, FALSE, FALSE, 0,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, FONT_MAIN_USED);
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CAmdEdt_RadioBtn* pRdos[3] = { &m_rdoCurDoc, &m_rdoAllOpenDoc,&m_rdoFolder };
	for (int i = 0; i < sizeof(pRdos) / sizeof(CAmdEdt_RadioBtn*); i++) {
		
		pRdos[i]->SetBgClr(pSkinMgr->m_clrNavViewBg);
		pRdos[i]->LoadColorsFromSkinMgr();
	}
	
	for (int i = 0; i < sizeof(pRdos) / sizeof(CAmdEdt_RadioBtn*); i++) {
		for (int j = 0; j < sizeof(pRdos) / sizeof(CAmdEdt_RadioBtn*); j++) {
			if (i == j) continue;
			pRdos[i]->AddSibling(pRdos[j]);
		}
	}
	
	m_rdoCurDoc.SetCheck(BST_CHECKED);
	m_nSchType = 0;
	
	m_edtFolder.EnableWindow(FALSE);
	m_btnBrows.EnableWindow(FALSE);
	m_edtFolder.ShowWindow(SW_SHOW);
	m_btnBrows.ShowWindow(SW_SHOW);
	m_edtFolder.SetFont(&m_fontItem2);
	m_edtSearchWhat.SetFont(&m_fontItem2);
	CAmdEdt_CheckBtn* pCheckBtns2[5] = { &m_chckCase, &m_chckWord, &m_chckComment,&m_chckBm,&m_chckAttch };
	for (int i = 0; i < (sizeof(pCheckBtns2) / sizeof(CAmdEdt_CheckBtn*)); i++) {
	
	
		pCheckBtns2[i]->SetCheck(BST_UNCHECKED);
		pCheckBtns2[i]->SetBgClr(pSkinMgr->m_clrDlgBg);
		pCheckBtns2[i]->LoadColorsFromSkinMgr();
	}
	CSkinMgr::SetDlgOkCancelBtnsColor(&m_btnSch, &m_btnCancel);
	m_btnSch.EnableWindow(FALSE);
	m_btnCancel.EnableWindow(TRUE);

	m_pBmpBrows = pSkinMgr->LoadPDFPage(IDR_PDF_DLG_MUTIPLE_ICONS, ICON_MULTIDLG_OPEN, 32, 32);
	m_btnBrows.SetColors(pSkinMgr->m_clrDlgBtnN.ToCOLORREF(),
		pSkinMgr->m_clrDlgBtnHov.ToCOLORREF(), pSkinMgr->m_clrDlgBtnSel.ToCOLORREF());
	m_btnBrows.SetImgs(m_pBmpBrows, NULL, NULL);

	m_bShowFolder = TRUE;
	ShowFolderEdit(FALSE);
	GetDlgItem(IDC_STATIC_SEP)->ShowWindow(SW_HIDE);
	return TRUE;
}

HBRUSH CAdvSch_SchDlg::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
{
	int id = pWnd->GetDlgCtrlID();
	if (nCtlColor == CTLCOLOR_STATIC) {
		if (id == IDC_STATIC_FILELOCATION
			|| id == IDC_STATIC_SEARCH) {
			pDC->SelectObject(&m_fontItem);
		}
		else {
			pDC->SelectObject(&m_fontItem2);
		}
		
	}
	else if (nCtlColor == CTLCOLOR_BTN) {
		pDC->SelectObject(&m_fontItem2);
	}
	else if (nCtlColor == CTLCOLOR_EDIT) {
		pDC->SelectObject(&m_fontItem2);
		return CSkinMgr::Get()->ApplyDlgField(pDC, pWnd->IsWindowEnabled());
	}

	if (NULL == m_hBgBrush) {
		Color clr = CSkinMgr::Get()->m_clrNavViewBg;
		m_hBgBrush = ::CreateSolidBrush(clr.ToCOLORREF());
	}
	return m_hBgBrush;
}
void CAdvSch_SchDlg::_CalcSchBtnPos() {
	CRect rcClient;
	this->GetClientRect(&rcClient);
	CRect rcEdit;
	m_edtSearchWhat.GetWindowRect(&rcEdit);
	ScreenToClient(&rcEdit);
	int h = rcEdit.Height();
	m_rcBtnSch.right = rcClient.right - 8 - 2;
	m_rcBtnSch.left = m_rcBtnSch.right - h;
	m_rcBtnSch.top = rcEdit.top;
	m_rcBtnSch.bottom = rcEdit.bottom;
}
void CAdvSch_SchDlg::OnPaint()
{
	CPaintDC dc(this);
	CRect rcEdit;
	m_edtSearchWhat.GetWindowRect(&rcEdit);
	ScreenToClient(&rcEdit);
	rcEdit.InflateRect(2, 2);


	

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

	
	
	{
		_CalcSchBtnPos();
		Color clrBtnBg = CSkinMgr::Get()->m_clrNavViewBg;
		if (m_bOveringBtnSch) {
			clrBtnBg = CSkinMgr::Get()->m_clrNavBarBorder;
		}
		CSkinMgr::DrawRoundRect(g, m_rcBtnSch, 6, 1, clrBtnBg, TRUE, clrBtnBg);
		IPDF_DIBitmap* pBmp = CSkinMgr::Get()->GetNavSearchViewToolbarIcon(ICON_NAVBAR_SEARCH_SEARCH);
		CString csFind;
		m_edtSearchWhat.GetWindowText(csFind);
		if (csFind.GetLength() > 0) {
			pBmp = CSkinMgr::Get()->GetTitleBarIcon(ICON_TITLEBAR_CLOSE);
		}
		IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
		pWinDC->Attach(memDC.GetSafeHdc());
		int left = m_rcBtnSch.left + (m_rcBtnSch.Width() - pBmp->GetWidth()) / 2;
		int top = m_rcBtnSch.top + (m_rcBtnSch.Height() - pBmp->GetHeight()) / 2;
		if (top < m_rcBtnSch.top) {
			top = m_rcBtnSch.top;
		}
		pWinDC->SetDIBits(pBmp, left, top);
		pWinDC->Release();

		CRect rcBorder = rcEdit;
		rcBorder.right = m_rcBtnSch.right + 2;
		rcBorder.InflateRect(2, 2);
		Color clrBorder = m_bSchEditHovering ? CSkinMgr::Get()->m_clrNavSearchEditBorderHovering : CSkinMgr::Get()->m_clrNavSearchEditBorderNormal;
		CSkinMgr::DrawRoundRect(g, rcBorder, 6, 1, clrBorder, FALSE, clrBorder);
	}
	if (m_edtFolder.IsWindowEnabled()) {
		CRect rcFolder;
		m_edtFolder.GetWindowRect(&rcFolder);
		ScreenToClient(&rcFolder);
		rcFolder.InflateRect(2, 2);
		Color clrBorder = m_bEditHovering ? CSkinMgr::Get()->m_clrNavSearchEditBorderHovering : CSkinMgr::Get()->m_clrNavSearchEditBorderNormal;
		CSkinMgr::DrawRoundRect(g, rcFolder, 6, 1, clrBorder, FALSE, clrBorder);
	}
	
	{
		CRect rcSep;
		GetDlgItem(IDC_STATIC_SEP)->GetWindowRect(&rcSep);
		ScreenToClient(&rcSep);

		CPen pen;
		pen.CreatePen(PS_SOLID, 1, RGB(213, 213, 213));
		CPen* pOldPen = memDC.SelectObject(&pen);
		memDC.MoveTo(rcSep.left, rcSep.top + rcSep.Height() / 2);
		memDC.LineTo(rcSep.right, rcSep.top + rcSep.Height() / 2);
		memDC.SelectObject(pOldPen);
		pen.DeleteObject();
	}

	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	if (pOldBmp) {
		memDC.SelectObject(pOldBmp);
	}
	memBmp.DeleteObject();
	memDC.DeleteDC();
}

void CAdvSch_SchDlg::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);
	
}

void CAdvSch_SchDlg::OnDestroy()
{
	CDialogEx::OnDestroy();
	m_fontItem.DeleteObject();
	m_fontItem2.DeleteObject();
	if (m_hBgBrush) {
		::DeleteObject(m_hBgBrush);
	}
	if (m_pBmpBrows) {
		m_pBmpBrows->Release();
		m_pBmpBrows = NULL;
	}

}
void CAdvSch_SchDlg::OnLButtonUp(UINT nFlags, CPoint point)
{
	CString csFind;
	m_edtSearchWhat.GetWindowText(csFind);
	BOOL bClear = !csFind.IsEmpty();
	if (m_rcBtnSch.PtInRect(point)
		&& m_rcBtnSch.PtInRect(m_ptLBtnDown)
		&& bClear) {
		m_edtSearchWhat.SetWindowText(L"");
		m_edtSearchWhat.SetSel(0, -1);
	}
	m_ptLBtnDown = CPoint(-1, -1);
}
void CAdvSch_SchDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
	m_ptLBtnDown = point;
}
void CAdvSch_SchDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	CRect rcEdit;
	m_edtSearchWhat.GetWindowRect(&rcEdit);
	ScreenToClient(&rcEdit);
	CRect rcBorder = rcEdit;
	rcBorder.right = m_rcBtnSch.right + 2;
	rcBorder.InflateRect(4, 4);
	BOOL bHovering = m_bSchEditHovering;
	m_bSchEditHovering = rcBorder.PtInRect(point);
	if (bHovering!= m_bSchEditHovering) {
		rcBorder.InflateRect(2, 2);
		InvalidateRect(&rcBorder);
	}
	BOOL bHoveringBtn = m_bOveringBtnSch;
	m_bOveringBtnSch = m_rcBtnSch.PtInRect(point);
	if (bHoveringBtn != m_bOveringBtnSch) {
		CRect rc = m_rcBtnSch;
		rc.InflateRect(2, 2);
		InvalidateRect(&rc);
	}

	if (m_edtFolder.IsWindowEnabled()) {
		m_edtFolder.GetWindowRect(&rcEdit);
		ScreenToClient(&rcEdit);
		rcEdit.InflateRect(4, 4);
		BOOL b = m_bEditHovering;
		m_bEditHovering = rcEdit.PtInRect(point);
		if (b != m_bEditHovering) {
			InvalidateRect(&rcEdit);
		}
		
	}

	CDialogEx::OnMouseMove(nFlags, point);
}


void CAdvSch_SchDlg::OnCheckCase()
{
	m_bCase = m_chckCase.GetCheck() == BST_CHECKED;
}
void CAdvSch_SchDlg::OnCheckWord()
{
	m_bWord = m_chckWord.GetCheck() == BST_CHECKED;
}
void CAdvSch_SchDlg::OnCheckComments()
{
	m_bComments == m_chckComment.GetCheck() == BST_CHECKED;
}
void CAdvSch_SchDlg::OnCheckBm()
{
	m_bBm == m_chckBm.GetCheck() == BST_CHECKED;
}
void CAdvSch_SchDlg::OnCheckAttach()
{
	m_bAttch == m_chckAttch.GetCheck() == BST_CHECKED;
}
void CAdvSch_SchDlg::OnEnChangeEditSearchwhat()
{
	CString cs;
	GetDlgItemText(IDC_EDIT_SEARCHWHAT, cs);
	m_btnSch.EnableWindow(!cs.IsEmpty());
	
	CRect rcBtn = m_rcBtnSch;
	rcBtn.InflateRect(4, 4);
	InvalidateRect(rcBtn);
}
void CAdvSch_SchDlg::OnBtnClickSearch()
{
	UpdateData(TRUE);
	if (m_csSearchWhat.IsEmpty()) {
		return;
	}
	ShowFolderEdit(TRUE);
	CAdvSchDlg* pParent = (CAdvSchDlg*)GetParent();
	if (pParent) {
		pParent->StartSearch();
	}
}
static BOOL	_BrowseGetFolder(LPCTSTR szTitle,
	CString&	szFolderPath,
	CWnd*			pParent			)
{
	BOOL bRetVal = FALSE;
	LPITEMIDLIST rootLoation = NULL;
	HRESULT res = ::SHGetSpecialFolderLocation(NULL, CSIDL_DESKTOP, &rootLoation);
	if (S_OK != res
		|| NULL == rootLoation)
	{
		return bRetVal;
	}
	BROWSEINFO bi = { 0 };
	if (NULL != pParent)
	{
		bi.hwndOwner = pParent->GetSafeHwnd();
	}
	else
	{
		ASSERT(FALSE);
		bi.hwndOwner = NULL;
	}
	bi.pidlRoot = rootLoation;
	bi.lpszTitle = szTitle;
	bi.ulFlags = BIF_DONTGOBELOWDOMAIN | BIF_RETURNONLYFSDIRS;
	LPITEMIDLIST targetLocation = ::SHBrowseForFolder(&bi);
	if (NULL != targetLocation)
	{
		CString szPath;
		SHGetPathFromIDList(targetLocation, szPath.GetBuffer(MAX_PATH));
		szPath.ReleaseBuffer();
		::CoTaskMemFree(targetLocation);
		szFolderPath = szPath;
		bRetVal = TRUE;
	}
	::CoTaskMemFree(rootLoation);	
	return bRetVal;
}

void CAdvSch_SchDlg::OnBtnClickBrows()
{
	CString csTitle = CAmdEdt_LanguageMgr::LoadString("AmindPDF", 128);
	CString csFolder = L"";
	_BrowseGetFolder(csTitle, csFolder, this);

	SetDlgItemText(IDC_EDIT_FOLDER, csFolder);
	m_csFolder = csFolder;
}

void CAdvSch_SchDlg::OnRdoCurDoc()
{
	if (m_rdoCurDoc.GetCheck() == BST_CHECKED) {
		m_nSchType = 0;
		ShowFolderEdit(FALSE);
	}
}
void CAdvSch_SchDlg::OnRdoAllOpenDoc()
{
	if (m_rdoAllOpenDoc.GetCheck() == BST_CHECKED) {
		m_nSchType = 1;
		ShowFolderEdit(FALSE);
	}
}
void CAdvSch_SchDlg::OnRdoSelectFolder()
{
	if (m_rdoFolder.GetCheck() == BST_CHECKED) {
		m_nSchType = 2;
	}
	ShowFolderEdit(m_rdoFolder.GetCheck() == BST_CHECKED);
	
}
void CAdvSch_SchDlg::OnCancel()
{
	CAdvSchDlg* pParent = (CAdvSchDlg*)GetParent();
	if (pParent) {
		pParent->OnChiledCancel();
	}
}


void _SchResultItem::CalcSize(CDC* pDC, int& w, int& h)
{
	CRect rcCalc;
	pDC->DrawText(m_csAbstractText, rcCalc, DT_CALCRECT);
	w = rcCalc.Width();
	h = rcCalc.Height();
	






}
void _SchResultItem::DrawItem(CDC* pDC, int nOffsetY, const CString& csKey)
{
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CRect rcItem = m_rect;
	rcItem.OffsetRect(0, nOffsetY);
	Gdiplus::Graphics g(pDC->GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	CSkinMgr::FilleRect(g, rcItem, CSkinMgr::Get()->m_clrNavViewBg);
	if (m_nStates == 1) {
		
		CSkinMgr::DrawRoundRect(g, rcItem, 6, 1, pSkinMgr->m_clrNavBarBtnHovering, TRUE, pSkinMgr->m_clrNavBarBtnHovering);
	}
	else if (m_nStates == 2) {
	
		CSkinMgr::DrawRoundRect(g, rcItem, 6, 1, pSkinMgr->m_clrNavBarBtnHovering, TRUE, pSkinMgr->m_clrNavBarBtnHovering);
	}
	int x = rcItem.left;
	










	
	if (m_csAbstractText.IsEmpty()) {
		return;
	}
	
	CRect rcText = rcItem;
	rcText.left = x;
	if (csKey.IsEmpty()) {
		return;
	}
	CStringArray arrSeg;
	int start = 0;
	int nPos = m_csAbstractText.Find(csKey, start);
	while (nPos >= 0) {
		if (nPos == 0) {
			arrSeg.Add(L"");
		}
		else {
			CString cs = m_csAbstractText.Mid(start, nPos - start);
			arrSeg.Add(cs);
		}
		
		start = nPos + csKey.GetLength();
		if (start >= m_csAbstractText.GetLength()) {
			break;
		}
		nPos = m_csAbstractText.Find(csKey, start);
	}
	
	int left = rcText.left;
	int nSeg = arrSeg.GetSize();
	for (int i = 0; i < nSeg; i++) {
		CString csSeg = arrSeg.GetAt(i);
		if (csSeg.IsEmpty()&&i==0) {
			
		}
		else {
			CRect rcCalc;
			pDC->DrawText(csSeg, rcCalc, DT_CALCRECT);
			left += rcCalc.Width();
		}
		CRect rc = rcText;
		rc.left = left;
		CRect rcCalc;
		pDC->DrawText(csKey, rcCalc, DT_CALCRECT);
		
		rc.right = rc.left + rcCalc.Width();
	
			pDC->FillSolidRect(rc, RGB(255, 231, 79));
	
		left += rcCalc.Width();
	}
	

	
	pDC->DrawText(m_csAbstractText, rcText, DT_LEFT | DT_VCENTER);
}

void _SchResultDocItem::CalcSize(CDC* pDC, int& w, int& h)
{
	CRect rcCalc;
	rcCalc.right = rcCalc.left + w;
	pDC->DrawText(m_csFile, rcCalc, DT_CALCRECT| DT_PATH_ELLIPSIS);
	w = rcCalc.Width();
	h = rcCalc.Height();
	if (m_pIcon) {
		h = max(h, m_pIcon->GetHeight());
		w += 2;
		w += m_pIcon->GetWidth();
	}
}
void _SchResultDocItem::DrawItem(CDC* pDC, int nOffsetY, const CString& csKey)
{
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CRect rcItem = m_rect;
	rcItem.OffsetRect(0, nOffsetY);
	Gdiplus::Graphics g(pDC->GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	CSkinMgr::FilleRect(g, rcItem, CSkinMgr::Get()->m_clrNavViewBg);
	if (m_nStates == 1) {
		
		CSkinMgr::DrawRoundRect(g, rcItem, 6, 1, pSkinMgr->m_clrNavBarBtnHovering, TRUE, pSkinMgr->m_clrNavBarBtnHovering);
	}
	else if (m_nStates == 2) {
		
		CSkinMgr::DrawRoundRect(g, rcItem, 6, 1, pSkinMgr->m_clrNavBarBtnHovering, TRUE, pSkinMgr->m_clrNavBarBtnHovering);
	}
	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	pWinDC->Attach(pDC->GetSafeHdc());
	int x = rcItem.left;
	IPDF_DIBitmap* pDropBmp = NULL;
	if (m_bExpand && m_pExpandIcon) {
		pDropBmp = m_pExpandIcon;
	}
	else if (m_pCollageIcon) {
		pDropBmp = m_pCollageIcon;
	}
	if (pDropBmp) {
		int y = rcItem.top + (rcItem.Height() - pDropBmp->GetHeight()) / 2;
		pWinDC->SetDIBits(pDropBmp, x, y);
		x += pDropBmp->GetWidth();
		x += 4;
	}
	if (m_pIcon) {
		int y = rcItem.top + (rcItem.Height() - m_pIcon->GetHeight()) / 2;
		pWinDC->SetDIBits(m_pIcon, x, y);
		x += m_pIcon->GetWidth();
		x += 4;
	}
	pWinDC->Release();
	
	CRect rcText = rcItem;
	rcText.left = x;
	pDC->DrawText(m_csFile, rcText, DT_LEFT | DT_VCENTER| DT_PATH_ELLIPSIS);
	if (m_bExpand) {
		int nSubs = m_lsItems.GetSize();
		for (int i = 0; i < nSubs; i++) {
			_SchResultItem* pItem = m_lsItems[i];
			if (pItem) {
				pItem->DrawItem(pDC, nOffsetY, csKey);
			}
		}
	}
	
}
CRect _SchResultDocItem::GetDropIconArea()
{
	CRect rc = m_rect;
	if (m_pExpandIcon) {
		rc.right = rc.left + m_pExpandIcon->GetWidth();
	}
	else {
		rc.right = rc.left + 24;
	}
	return rc;
}


CAdvSch_SchResultDlg::CAdvSch_SchResultDlg(CWnd* pParent)
	:CDialogEx(IDD, pParent) {
	m_hBgBrush = NULL;
	m_pSchThread = NULL;

	m_bCase = FALSE;
	m_bWord = FALSE;
	m_bComments = FALSE;
	m_bBm = FALSE;
	m_bAttch = FALSE;
	m_nSchType = -1;
	m_pResultView = NULL;
	m_nTotalFile = 0;
	m_nTotalResult = 0;
	m_pFileIcon = NULL;
	m_pTextIcon = NULL;
	m_pExpandIcon = NULL;
	m_pColIcon = NULL;
	m_bSching = FALSE;
	m_bStop = TRUE;
}
CAdvSch_SchResultDlg::~CAdvSch_SchResultDlg() {

}
static CString _MakePathShort(CString csPath, int nType, int width, CDC* pDC) {
	CRect rcCalc;
	pDC->DrawText(csPath, rcCalc, DT_CALCRECT);
	if (rcCalc.Width() <= width) {
		return csPath;
	}
	int nPos = csPath.ReverseFind(L'\\');
	if (nPos <= 0) {
		return csPath;
	}
	CString csR = csPath.Right(csPath.GetLength() - nPos);
	CString csTemp = csPath.Left(nPos);
	int nPos2 = csTemp.Find(L'\\', 0);
	CString csL;
	if (nPos2 > 0) {
		csL = csTemp.Left(nPos2);
		csTemp = csTemp.Right(csTemp.GetLength() - nPos2 - 1);
	}
	if (!csL.IsEmpty()) {
		CRect rcCalc;
		pDC->DrawText(csL, rcCalc, DT_CALCRECT);
		width -= rcCalc.Width();
	}
	if (!csR.IsEmpty()) {
		CRect rcCalc;
		pDC->DrawText(csR, rcCalc, DT_CALCRECT);
		width -= rcCalc.Width();
	}
	rcCalc.SetRectEmpty();
	pDC->DrawText(csTemp, rcCalc, DT_CALCRECT);
	while (rcCalc.Width() > width) {
		rcCalc.SetRectEmpty();
		int nPos3 = csTemp.ReverseFind(L'\\');
		if (nPos3 >= 0) {
			CString csTemp2 = csTemp.Left(nPos3);
			int nMid = csTemp.GetLength() - nPos3 - 1;
			int nPrv = -1;
			while (nMid <= 3) {
				int pos = csTemp2.ReverseFind(L'\\');
				if (pos <= 0) {
					break;
				}
				nMid = csTemp.GetLength() - nPos - 1;
				csTemp2 = csTemp.Left(pos);
				nPrv = pos;
			}
			csTemp = csTemp2 + L"...";
			pDC->DrawText(csTemp, rcCalc, DT_CALCRECT);
		}
		else {
			csTemp = L"...";
			pDC->DrawText(csTemp, rcCalc, DT_CALCRECT);
		}
	}
	return csPath;
}
static UINT _DoSchProc(LPVOID param) {
	CAdvSch_SchResultDlg* pDlg = (CAdvSch_SchResultDlg*)param;
	if (0 == pDlg->m_nSchType) {
		pDlg->DoSearch_CurDoc();
	}
	else if (1 == pDlg->m_nSchType) {
		pDlg->DoSearch_AllOpenDocs();
	}
	else if (2 == pDlg->m_nSchType) {
		pDlg->DoSearch_Folder();
	}
	return 0L;
}

void CAdvSch_SchResultDlg::StartSearch(int nType, const CString& csSchWhat, const CString& csSchIn,
	BOOL bCase, BOOL bWord, BOOL bComments, BOOL bBm, BOOL bAttach) {
	m_csSearchWhat = csSchWhat;
	m_csSearchIn = csSchIn;
	m_bCase = bCase;
	m_bWord = bWord;
	m_bComments = bComments;
	m_bBm = bBm;
	m_bAttch = bAttach;
	m_nSchType = nType;
	
	if (nType == 1) {
		SetDlgItemText(IDC_STATIC_SEARCHLOCATION, csSchIn);
	}
	else {
		CRect rcStc;
		GetDlgItem(IDC_STATIC_SEARCHLOCATION)->GetWindowRect(&rcStc);
		CDC* pDC = this->GetDC();
		CFont* pFont = pDC->SelectObject(&m_fontItem2);
		CString csShort = _MakePathShort(csSchIn, nType, rcStc.Width(), pDC);
		SetDlgItemText(IDC_STATIC_SEARCHLOCATION, csShort);
		pDC->SelectObject(pFont);
		this->ReleaseDC(pDC);
	}
	if (m_pResultView) {
		m_pResultView->SetSchKey(csSchWhat);
	}
	m_nTotalFile = 0;
	m_nTotalResult = 0;
	m_bSching = TRUE;
	m_bStop = FALSE;
	CString csTitle = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_ADVSCH_STOP);
	SetDlgItemText(IDC_BTN_NEWSCH, csTitle);
	m_pSchThread = ::AfxBeginThread(_DoSchProc, this);

}
void CAdvSch_SchResultDlg::SearchDoc(CString& csFile, CString& csPwd)
{
	IPDF_Document* pPDDoc = PDSDK_NewDocument();
	int n = pPDDoc->Open(csFile);
	if (n == PDF_OPEN_ERROR_PASSWORD) {
		if (!csPwd.IsEmpty()) {
			pPDDoc->InputPassword(_UnicodeToUtf8(csPwd));
			n = pPDDoc->Open(csFile, 0);
		}
		if (n == PDF_OPEN_ERROR_PASSWORD) {
			CString csTitle = csFile;
			CString csFile2 = csFile;
			int nPos = csFile2.ReverseFind(L'\\');
			if (nPos > 0) {
				csTitle = csFile2.Right(csFile2.GetLength() - nPos - 1);
			}
			int i = 0;
			while (PDF_OPEN_ERROR_PASSWORD == n) {
				CPDFPT_DlgPassword dlg;
				dlg.Init(csFile, csTitle, L"", L"");
				if (IDOK == dlg.DoModal()) {
					csPwd = dlg.m_csPassword;
					CStringA csTemp = _UnicodeToUtf8(csPwd);
					pPDDoc->InputPassword(csTemp);
					n = pPDDoc->Open(csFile, 0);
				}
				else {
					pPDDoc->Close();
					PDSDK_ReleaseDocument(pPDDoc);
					return;
				}
				if (++i >= 3) {
					return;
				}
			}
		}
		
	}
	else if (n == PDF_OPEN_ERROR_FILE) {
		return;
	}
	if (n == PDF_OPEN_ERROR_SUCCESS) {
		++m_nTotalFile;
		_SchResultDocItem* pDocItem = NULL;
		if (m_bStop) {
			return;
		}
		int nPages = pPDDoc->GetPageCount();
		for (int i = 0; i < nPages; i++) {
			if (m_bStop) {
				break;
			}
			IPDF_Page* pPDPage = pPDDoc->GetPage(i);
			pPDPage->ParseContent();
			IPDF_PageText* pPageText = pPDPage->GetPageText();
			pPageText->ParseText();
			int nFlag = 0;
			if (m_bCase) nFlag |= PDFFIND_MATCHCASE;
			if (m_bWord) nFlag |= PDFFIND_MATCHWHOLEWORD;
			int n = pPageText->FindFirst(m_csSearchWhat, nFlag, 0);
			while (n > 0) {
				if (m_bStop) {
					break;
				}
				n = pPageText->FindNext();
				if (n > 0) {
					++m_nTotalResult;
					CString csTip;
					csTip.Format(m_csSchResultFormat, m_nTotalFile, m_nTotalResult);
					SetDlgItemText(IDC_STATIC_RESULT, csTip);
					if (NULL == pDocItem) {
						pDocItem = new _SchResultDocItem;
						pDocItem->m_csFile = csFile;
						pDocItem->m_pIcon = m_pFileIcon;
						pDocItem->SetDropIcon(m_pExpandIcon, m_pColIcon);
						m_pResultView->AddDocItem(pDocItem);
					}
					int nRects = pPageText->GetMatchedTextRectCount();
					_SchResultItem* pItem = NULL;
					if (nRects > 0) {
						if (m_bStop) {
							break;
						}
						pItem = new _SchResultItem;
						pItem->m_iPage = i;
						pItem->SetIcon(m_pTextIcon);
						int start = pPageText->GetCurFindOrder();
						pItem->m_csAbstractText = pPageText->GetTextAbstract_Unicode(start, 30);
						pItem->m_csAbstractText.Replace(L"\r\n", L" ");
						pDocItem->m_lsItems.Add(pItem);

					}
					for (int j = 0; j < nRects; j++) {
						PDSDK_FloatRect* rc = new PDSDK_FloatRect();
						pPageText->GetMatchedTextRect(j, rc);
						pItem->m_lsRects.Add(rc);
					}
				}
			}
			pPageText->Release();
			pPDPage->Release();
		}
		pPDDoc->Close();
	
		
	}
	PDSDK_ReleaseDocument(pPDDoc);
}
void CAdvSch_SchResultDlg::DoSearch_CurDoc()
{
	CAmindPDFDoc* pDoc = (CAmindPDFDoc*)theApp.GetCurDoc();
	if (NULL == pDoc) {
		return;
	}
	CString csPasswor = pDoc->GetPassword();
	CString csPath = theApp.GetCurDoc()->GetPath();;
	SearchDoc(csPath, csPasswor);
	m_bSching = FALSE;
	SetDlgItemText(IDC_BTN_NEWSCH, m_csBtnTitle);
}
void CAdvSch_SchResultDlg::TraverseFolder(const CString& folderPath)
{
	CFileFind finder;
	CString foundPath;
	BOOL working = finder.FindFile(folderPath + _T("\\*.pdf"));
	while (working){
		if (m_bStop) {
			return;
		}
		working = finder.FindNextFile();
		foundPath = finder.GetFilePath();

		
		if (finder.IsDirectory() && !finder.IsDots()){
			
			TraverseFolder(foundPath);
		}
		else{
			int nPos = foundPath.ReverseFind(L'.');
			CString csExt = foundPath.Right(foundPath.GetLength() - nPos - 1);
			if (csExt.Compare(L"pdf") == 0) {
				CString csPwd = L"";
				SearchDoc(foundPath, csPwd);
			}
			
		}
	
	}
	finder.Close();
}
void CAdvSch_SchResultDlg::DoSearch_Folder()
{
	TraverseFolder(m_csSearchIn);
	m_bSching = FALSE;
	SetDlgItemText(IDC_BTN_NEWSCH, m_csBtnTitle);
}
void CAdvSch_SchResultDlg::DoSearch_AllOpenDocs()
{
	POSITION pos = theApp.GetFirstDocTemplatePosition();
	while (pos != NULL)
	{
		CDocTemplate *p = theApp.GetNextDocTemplate(pos);
		POSITION posdoc = p->GetFirstDocPosition();
		while (posdoc != NULL)
		{
			CAmindPDFDoc* pDoc = (CAmindPDFDoc*)p->GetNextDoc(posdoc);
			if (pDoc != NULL)
			{
				if (m_bStop) {
					return;
				}
				CString csPath = pDoc->GetPathName();
				CString csPwd = pDoc->GetPassword();
				SearchDoc(csPath, csPwd);
			}
		}
	}
	m_bSching = FALSE;
	SetDlgItemText(IDC_BTN_NEWSCH, m_csBtnTitle);
}
void CAdvSch_SchResultDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_BTN_NEWSCH, m_btnNewSch);

}
BEGIN_MESSAGE_MAP(CAdvSch_SchResultDlg, CDialogEx)

	ON_WM_DESTROY()
	ON_WM_PAINT()
	ON_WM_MOUSEMOVE()
	ON_WM_CTLCOLOR()
	ON_WM_SIZE()
	ON_BN_CLICKED(IDC_BTN_NEWSCH, OnBtnClickNewSearch)

END_MESSAGE_MAP()

void CAdvSch_SchResultDlg::OnBtnClickNewSearch()
{
	if (m_bSching) {
		m_bStop = TRUE;
	
		TerminateThread(m_pSchThread->m_hThread, 0);
		m_pSchThread = NULL;
		m_bSching = FALSE;
		
		SetDlgItemText(IDC_BTN_NEWSCH, m_csBtnTitle);
		return;
	}
	
	CAdvSchDlg* pParent = (CAdvSchDlg*)GetParent();
	if (pParent) {
		m_bStop = FALSE;
		m_pResultView->ClearItems();
		pParent->NewSearch();
	}
}
BOOL CAdvSch_SchResultDlg::PreTranslateMessage(MSG* pMsg)
{
	if (pMsg->message == WM_KEYDOWN) {
		if (pMsg->wParam == VK_RETURN) {
			

			return TRUE;
		}
	}
	return CDialogEx::PreTranslateMessage(pMsg);
}

static IPDF_DIBitmap* _LoadIcon(const CString& csImg, int iPage, int width, int height)
{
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
	pBmp->Clear(COLOR_ARGB_MAKE(0, 255, 255, 255));
	IPDF_RenderContext* pRender = PDSDK_NewRenderContext();
	pRender->Create(pPage, pCTM);
	RENDER_OPTION opt;
	opt.m_BackColor = COLOR_ARGB_MAKE(0, 255, 255, 255);
	opt.m_ForeColor = COLOR_ARGB_MAKE(0, 0, 0, 0);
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

BOOL CAdvSch_SchResultDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	GetDlgItemText(IDC_BTN_NEWSCH, m_csBtnTitle);
	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));
	m_fontItem.CreateFont(20, 0, 0, 0, FW_BOLD, FALSE, FALSE, 0,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, FONT_MAIN_USED);
	m_fontItem2.CreateFont(20, 0, 0, 0, FW_NORMAL, FALSE, FALSE, 0,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, FONT_MAIN_USED);

	GetDlgItemText(IDC_STATIC_SEARCHFOR, m_csSchFormat);
	GetDlgItemText(IDC_STATIC_RESULT, m_csSchResultFormat);
	GetDlgItem(IDC_STATIC_SEARCHFOR)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_STATIC_SEP)->ShowWindow(SW_HIDE);

	CRect rcView;
	GetDlgItem(IDC_STATIC_RESULTAREA)->GetWindowRect(&rcView);
	ScreenToClient(&rcView);
	m_pResultView = new CAdvResultView();
	m_pResultView->m_pTextFont = &m_fontItem2;
	if (!m_pResultView->Create(NULL, NULL, WS_CHILD|WS_VSCROLL, rcView, this, 0)) {
		delete m_pResultView;
		m_pResultView = NULL;
		return FALSE;
	}
	GetDlgItem(IDC_STATIC_RESULTAREA)->ShowWindow(SW_HIDE);
	m_pResultView->ShowWindow(SW_SHOW);



	CSkinMgr::SetDlgOkCancelBtnsColor(&m_btnNewSch, NULL);
	

	
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	m_pFileIcon = pSkinMgr->GetFileIcon(14, 18);
	
	
	
	
	m_pExpandIcon = pSkinMgr->GetTreeItemIcon(TRUE, 24, 24);
	
	m_pColIcon = pSkinMgr->GetTreeItemIcon(FALSE, 24, 24);

	GetDlgItem(IDC_STATIC_REPLACE)->ShowWindow(SW_HIDE);
	return TRUE;
}


HBRUSH CAdvSch_SchResultDlg::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
{
	int id = pWnd->GetDlgCtrlID();
	if (nCtlColor == CTLCOLOR_STATIC) {
		if (id == IDC_STATIC_RESULT) {
			pDC->SelectObject(&m_fontItem);
		}
		else {
			if (id == IDC_STATIC_REPLACE) {
				pDC->SetTextColor(RGB(80, 80, 255));
			}
			pDC->SelectObject(&m_fontItem2);
		}

	}
	else if (nCtlColor == CTLCOLOR_BTN) {
		pDC->SelectObject(&m_fontItem);
	}
	else if (nCtlColor == CTLCOLOR_EDIT) {
		pDC->SelectObject(&m_fontItem2);
		return CSkinMgr::Get()->ApplyDlgField(pDC, pWnd->IsWindowEnabled());
	}

	if (NULL == m_hBgBrush) {
		Color clr = CSkinMgr::Get()->m_clrNavViewBg;
		m_hBgBrush = ::CreateSolidBrush(clr.ToCOLORREF());
	}
	return m_hBgBrush;
}
void CAdvSch_SchResultDlg::OnPaint()
{
	CPaintDC dc(this);
	CRect rcSchFor;
	GetDlgItem(IDC_STATIC_SEARCHFOR)->GetWindowRect(&rcSchFor);
	ScreenToClient(&rcSchFor);
	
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
	CSkinMgr::FilleRect(g, rcClient, CSkinMgr::Get()->m_clrNavViewTitleWndBg);
	
	if (!m_csSearchWhat.IsEmpty()) {
		CString csSch;
		csSch.Format(m_csSchFormat, m_csSearchWhat);
		int nPos = csSch.Find(m_csSearchWhat);
		CString csLeft = csSch.Left(nPos);
		CString csRight = csSch.Right(csSch.GetLength() - nPos - m_csSearchWhat.GetLength());
		CFont* pOldFont = memDC.SelectObject(&m_fontItem2);
		CRect rcCalc;
		memDC.DrawText(csLeft, rcCalc, DT_CALCRECT);
		CRect rcLeft = rcSchFor;
		rcLeft.right = rcLeft.left + rcCalc.Width();
		memDC.SetTextColor(RGB(61, 61, 61));
		memDC.DrawText(csLeft, rcLeft, DT_LEFT|DT_VCENTER|DT_SINGLELINE);
		rcCalc.SetRectEmpty();

		CRect rcSch = rcSchFor;
		rcSch.left = rcLeft.right + 1;
		memDC.SelectObject(&m_fontItem);
		memDC.DrawText(m_csSearchWhat, rcCalc, DT_CALCRECT);
		rcSch.right = rcSch.left + rcCalc.Width();
		memDC.SetTextColor(RGB(91, 115, 255));
		memDC.DrawText(m_csSearchWhat, rcSch, DT_LEFT | DT_VCENTER | DT_SINGLELINE);

		CRect rcR = rcSchFor;
		rcR.left = rcSch.right + 1;
		memDC.SelectObject(&m_fontItem2);
		memDC.SetTextColor(RGB(61, 61, 61));
		memDC.DrawText(csRight, rcR, DT_LEFT | DT_VCENTER | DT_SINGLELINE);

		memDC.SelectObject(pOldFont);
	}
	
	{
		CRect rcSep;
		GetDlgItem(IDC_STATIC_SEP)->GetWindowRect(&rcSep);
		ScreenToClient(&rcSep);

		CPen pen;
		pen.CreatePen(PS_SOLID, 1, RGB(213, 213, 213));
		CPen* pOldPen = memDC.SelectObject(&pen);
		memDC.MoveTo(rcSep.left, rcSep.top + rcSep.Height() / 2);
		memDC.LineTo(rcSep.right, rcSep.top + rcSep.Height() / 2);
		memDC.SelectObject(pOldPen);
		pen.DeleteObject();
	}


	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	if (pOldBmp) {
		memDC.SelectObject(pOldBmp);
	}
	memBmp.DeleteObject();
	memDC.DeleteDC();
}

void CAdvSch_SchResultDlg::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);

}

void CAdvSch_SchResultDlg::OnDestroy()
{
	if (m_bSching) {
		m_bStop = TRUE;
		
		TerminateThread(m_pSchThread->m_hThread, 0);
		m_pSchThread = NULL;
		m_bSching = FALSE;
	}

	CDialogEx::OnDestroy();
	m_fontItem.DeleteObject();
	m_fontItem2.DeleteObject();
	if (m_hBgBrush) {
		::DeleteObject(m_hBgBrush);
	}
	IPDF_DIBitmap* arrBmps[] = { m_pFileIcon,m_pTextIcon,m_pExpandIcon,m_pColIcon };
	int nBmps = sizeof(arrBmps) / sizeof(IPDF_DIBitmap*);
	for (int i = 0; i < nBmps; i++) {
		arrBmps[i]->Release();
	}
}




CAdvResultView::CAdvResultView()
{
	m_uStatus = 0;
	m_pCurHovering = NULL;
	m_pCurSel = NULL;
	m_nOffsetY = 0;
	m_pTextFont = NULL;
	
}
CAdvResultView::~CAdvResultView()
{
	
}
void CAdvResultView::ClearItems()
{
	int nItems = m_lsItems.GetSize();
	for (int i = 0; i < nItems; i++) {
		_SchResultDocItem* pDocItem = m_lsItems[i];
		if (pDocItem) {
			delete pDocItem;
		}
	}
	m_lsItems.RemoveAll();
	Invalidate();
}
void CAdvResultView::AddDocItem(_SchResultDocItem* pItem)
{
	m_lsItems.Add(pItem);
	LayoutItems();

	

	
	int nItems = m_lsItems.GetSize();
	if (nItems > 0) {
		CRect rcLast = m_lsItems[nItems - 1]->GetRect();
		if (m_lsItems[nItems - 1]->IsExpand()) {
			int nSubs = m_lsItems[nItems - 1]->m_lsItems.GetSize();
			rcLast = m_lsItems[nItems - 1]->m_lsItems[nSubs - 1]->GetRect();
		}
		CRect rcClient;
		GetClientRect(&rcClient);
		rcLast.bottom += m_nOffsetY;
		if (rcLast.bottom <= rcClient.bottom) {
			this->Invalidate();
		}
	}

}
BEGIN_MESSAGE_MAP(CAdvResultView, CWnd)
	ON_WM_PAINT()
	ON_WM_CREATE()
	ON_WM_DESTROY()
	ON_WM_PAINT()
	ON_WM_SIZE()
	ON_WM_LBUTTONUP()
	ON_WM_LBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONDBLCLK()
	ON_WM_RBUTTONDOWN()
	ON_WM_RBUTTONUP()
	ON_WM_ERASEBKGND()
	ON_WM_TIMER()
	ON_MESSAGE(WM_MOUSELEAVE, OnMouseLeave)

	ON_WM_MOUSEWHEEL()
	ON_WM_HSCROLL()
	ON_WM_VSCROLL()
END_MESSAGE_MAP()


BOOL CAdvResultView::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;
}
void CAdvResultView::OnPaint()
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

	CFont* pOldFont = memDC.SelectObject(m_pTextFont);
	
	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	CSkinMgr::FilleRect(g, rcClient, CSkinMgr::Get()->m_clrNavViewBg);

	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	pWinDC->Attach(memDC.GetSafeHdc());

	int nItems = m_lsItems.GetSize();
	for (int i = 0; i < nItems; i++) {
		_SchResultItem* pDocItem = m_lsItems[i];
		if (pDocItem) {
			pDocItem->DrawItem(&memDC, m_nOffsetY, m_csSchWhat);
		}
	}

	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);

	pWinDC->Release();
	memDC.SelectObject(pOldFont);
	if (pOldBmp) {
		memDC.SelectObject(pOldBmp);
	}
	memBmp.DeleteObject();
	memDC.DeleteDC();
}


int CAdvResultView::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;
	m_fontItem.CreateFont(24, 0, 0, 0, FW_NORMAL, FALSE, FALSE, 0,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, FONT_MAIN_USED);
	return 0;

}
void CAdvResultView::LayoutItems()
{
	CRect rcClient;
	GetClientRect(&rcClient);
	int x = 8;
	int y = 4;
	int nItemSpace = 8;
	
	CDC* pDC = GetDC();
	CFont* pOldFont = pDC->SelectObject(&m_fontItem);
	int nItems = m_lsItems.GetSize();
	for (int i = 0; i < nItems; i++) {
		_SchResultDocItem* pDocItem = m_lsItems[i];
		if (pDocItem) {
			int w = rcClient.Width(); int h = 0;
			pDocItem->CalcSize(pDC, w, h);
			CRect rcDocItem = rcClient;
			rcDocItem.left = x;
			rcDocItem.top = y;
			rcDocItem.bottom = y + h;
			pDocItem->SetRect(rcDocItem);
			y = y + h + nItemSpace;
			if (pDocItem->IsExpand()) {
				int nSubs = pDocItem->m_lsItems.GetSize();
				for (int j = 0; j < nSubs; j++) {
					_SchResultItem* pSub = pDocItem->m_lsItems.GetAt(j);
					if (pSub) {
						int w = 0; int h = 0;
						pSub->CalcSize(pDC, w, h);
						CRect rcItem = rcClient;
						rcItem.left = x;
						if (pDocItem->m_pExpandIcon) {
							rcItem.left += pDocItem->m_pExpandIcon->GetWidth();
						}
						if (pDocItem->m_pIcon) {
							rcItem.left += pDocItem->m_pIcon->GetWidth();
						}
						rcItem.top = y;
						rcItem.bottom = y + h;
						pSub->SetRect(rcItem);
						y += (h+nItemSpace);
					}
				}
			}
		}
	}
	pDC->SelectObject(pOldFont);
	ReleaseDC(pDC);

	
	SCROLLINFO scrollinfo;
	scrollinfo.cbSize = sizeof(SCROLLINFO);

	if (y > rcClient.Height())
	{
		EnableScrollBar(SB_VERT, ESB_ENABLE_BOTH);
		scrollinfo.fMask = SIF_PAGE | SIF_RANGE | SIF_POS;
		scrollinfo.nMin = 0;
		scrollinfo.nMax = y;
		scrollinfo.nPos = m_nOffsetY;
		scrollinfo.nPage = rcClient.Height() + 1;
		SetScrollInfo(SB_VERT, &scrollinfo, TRUE);

	}
	else
	{
		EnableScrollBar(SB_VERT, ESB_DISABLE_BOTH);
		scrollinfo.fMask = SIF_PAGE | SIF_RANGE | SIF_POS;
		scrollinfo.nMin = 0;

		scrollinfo.nMax = y;
		scrollinfo.nPos = m_nOffsetY;
		scrollinfo.nPage = rcClient.Height() + 1;
		SetScrollInfo(SB_VERT, &scrollinfo, TRUE);
	}
}

void CAdvResultView::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);
	if (cx == 0 || cy == 0)
		return;

	LayoutItems();

}
_SchResultItem* CAdvResultView::HitTestItems(const CPoint& point)
{
	int nItems = m_lsItems.GetSize();
	for (int i = 0; i < nItems; i++) {
		_SchResultDocItem* pDocItem = m_lsItems[i];
		if (pDocItem) {
			if (pDocItem->IsPointIn(point)) {
				return pDocItem;
			}
			if (pDocItem->IsExpand()) {
				int nSubs = pDocItem->m_lsItems.GetSize();
				for (int j = 0; j < nSubs; j++) {
					_SchResultItem* pSub = pDocItem->m_lsItems.GetAt(j);
					if (pSub) {
						if (pSub->IsPointIn(point)) {
							return pSub;
						}
					}
				}
			}
		}
	}
	return NULL;
}
void CAdvResultView::OnLButtonDown(UINT nFlags, CPoint point)
{
	CPoint pt = point;
	pt.y -= m_nOffsetY;
	_SchResultItem* pBtn = HitTestItems(pt);
	m_pCurSel = pBtn;
	if (pBtn) {
		if (m_pCurSel) {
			m_pCurSel->SetStates(0);
		}
		m_pCurSel = pBtn;
		m_pCurSel->SetStates(2);
		if (pBtn->IsDocLevel()) {
			_SchResultDocItem* pDocItem = (_SchResultDocItem*)pBtn;
			CRect rcDrop = pDocItem->GetDropIconArea();
			rcDrop.OffsetRect(0, m_nOffsetY);
			if (rcDrop.PtInRect(pt)) {
				pDocItem->SetExpand(!pDocItem->IsExpand());
				LayoutItems();
			}
		}
		Invalidate();
	}
	else {
		if (m_pCurSel) {
			m_pCurSel->SetStates(0);
			Invalidate();
		}
	}

	
	if (m_pCurSel) {
		CString csPath;
		if (m_pCurSel->IsDocLevel()) {
			_SchResultDocItem* pDocItem = (_SchResultDocItem*)m_pCurSel;
			csPath = pDocItem->m_csFile;
		}
		else {
			_SchResultDocItem* pFind = NULL;
			int nItems = m_lsItems.GetSize();
			for (int i = 0; i < nItems; i++) {
				_SchResultDocItem* pDocItem = m_lsItems[i];
				if (pDocItem) {
					BOOL bFind = FALSE;
					int nSubs = pDocItem->m_lsItems.GetSize();
					for (int i = 0; i < nSubs; i++) {
						if (pDocItem->m_lsItems[i] == m_pCurSel) {
							pFind = pDocItem;
							bFind = TRUE;
							break;
						}
					}
					if (bFind) {
						break;
					}
				}
			}
			if (pFind) {
				csPath = pFind->m_csFile;
			}
		}
		
		CAmindPDFDoc* pDoc = (CAmindPDFDoc*)theApp.OpenPDF(csPath);
		if (pDoc) {
			_SchResultItem* pDstItem = m_pCurSel;
			if (m_pCurSel->IsDocLevel()) {
				_SchResultDocItem* pDocItem = (_SchResultDocItem *)m_pCurSel;
				pDstItem = pDocItem->m_lsItems[0];
			}
			if (pDstItem) {
				iAmdEdt_PageView* pPageView = pDoc->GetPageView(pDstItem->m_iPage);
				if (pPageView) {
					PDSDK_FloatRect rcLine;
					int nRects = pDstItem->m_lsRects.GetSize();
					for (int i = 0; i < nRects; i++) {
						PDSDK_FloatRect* rc = pDstItem->m_lsRects[i];
						if (i == 0) {
							rcLine = *rc;
							continue;
						}

						float rcCenterY = rc->top + rc->Height() / 2;
						float rcLineY = rcLine.top + rcLine.Height() / 2;
						BOOL bNewLine = rcCenterY < rcLine.bottom || rc->left < rcLine.right;
						if (bNewLine) {
							break;
						}
						else {
							PDSDK_FloatRect rcUnion = rcLine;
							rcUnion.left = min(rcLine.left, rc->left);
							rcUnion.right = max(rcLine.right, rc->right);
							rcUnion.top = max(rcLine.top, rc->top);
							rcUnion.bottom = min(rcLine.bottom, rc->bottom);
							rcLine = rcUnion;

						}
					}
					((CAmdEdt_PDFView*)pPageView->GetContainView())->GotoPage(pDstItem->m_iPage, &rcLine);
				}
			}
			
		}
		
	}
	CWnd::OnLButtonDown(nFlags, point);
}
void CAdvResultView::OnLButtonUp(UINT nFlags, CPoint point)
{
	
	CWnd::OnLButtonUp(nFlags, point);
}
void CAdvResultView::OnMouseMove(UINT nFlags, CPoint point)
{
	CWnd::OnMouseMove(nFlags, point);

	::SetCursor(::LoadCursor(NULL, IDC_ARROW));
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
	
	CPoint pt = point;
	pt.y -= m_nOffsetY;
	_SchResultItem* pBtn = HitTestItems(pt);
	if (pBtn != m_pCurHovering) {
		if (m_pCurHovering) {
			m_pCurHovering->SetStates(0);
			m_pCurHovering = NULL;
		}
		if (pBtn) {
			m_pCurHovering = pBtn;
			m_pCurHovering->SetStates(1);
		}
		Invalidate();
	}
	

}
BOOL CAdvResultView::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{
	CRect rcClient;
	GetClientRect(&rcClient);

	int nOldY = m_nOffsetY;
	int nOffset = zDelta;
	int nItems = m_lsItems.GetSize();
	if (nItems>0) {
		CRect rcFst = m_lsItems[0]->GetRect();
		CRect rcLast = m_lsItems[nItems - 1]->GetRect();
		if (m_lsItems[nItems - 1]->IsExpand()) {
			int nSubs = m_lsItems[nItems - 1]->m_lsItems.GetSize();
			rcLast = m_lsItems[nItems - 1]->m_lsItems[nSubs - 1]->GetRect();
		}
		rcLast.OffsetRect(0, nOldY+nOffset);
		if (rcLast.bottom < rcClient.bottom) {
			nOffset -= (rcLast.bottom - rcClient.bottom);
		}
		rcFst.OffsetRect(0, nOldY + nOffset);
		if (rcFst.top > 4) {
			nOffset += (4 - rcFst.top);
		}
		nOldY += nOffset;
		if (nOldY != m_nOffsetY) {
			m_nOffsetY = nOldY;
			this->Invalidate();

			SCROLLINFO scrollinfo;
			scrollinfo.nPos = -m_nOffsetY;
			scrollinfo.cbSize = sizeof(SCROLLINFO);
			scrollinfo.fMask = SIF_POS;
			SetScrollInfo(SB_VERT, &scrollinfo, TRUE);

		}
	}

	return CWnd::OnMouseWheel(nFlags, zDelta, pt);
}
void CAdvResultView::OnLButtonDblClk(UINT nFlags, CPoint point)
{
	
	CWnd::OnLButtonDblClk(nFlags, point);
}
void CAdvResultView::OnRButtonDown(UINT nFlags, CPoint point)
{
	CWnd::OnRButtonDown(nFlags, point);
}
void CAdvResultView::OnRButtonUp(UINT nFlags, CPoint point)
{
	CWnd::OnRButtonUp(nFlags, point);
}
LRESULT CAdvResultView::OnMouseLeave(WPARAM wParam, LPARAM lParam)
{
	m_uStatus &= (~CBS_OVER);
	m_uStatus &= (~CBS_TRACKING);
	if (m_pCurHovering) {
		m_pCurHovering->SetStates(0);
		m_pCurHovering = NULL;
		Invalidate();
	}
	return 0;
}
void CAdvResultView::OnDestroy()
{
	CWnd::OnDestroy();
	int nDocItems = m_lsItems.GetSize();
	for (int i = 0; i < nDocItems; i++) {
		_SchResultDocItem* pItem = m_lsItems[i];
		if (pItem) {
			delete pItem;
		}
	}
	
	m_lsItems.RemoveAll();
	
	if (m_fontItem.GetSafeHandle()) {
		m_fontItem.DeleteObject();
	}
	
}

void CAdvResultView::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	
	CWnd::OnHScroll(nSBCode, nPos, pScrollBar);
}


void CAdvResultView::OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	SCROLLINFO scrollinfo;
	scrollinfo.cbSize = sizeof(SCROLLINFO);
	scrollinfo.fMask = SIF_ALL;
	GetScrollInfo(SB_VERT, &scrollinfo);

	
	CRect rc;
	GetClientRect(&rc);

	int nOldPosY = m_nOffsetY;
	switch (nSBCode) {
	case SB_LINEDOWN:
		nOldPosY += 24;
		break;
	case SB_LINEUP:
		nOldPosY -= 24;
		break;
	case SB_PAGEDOWN:
		

		break;
	case SB_PAGEUP:
		

		break;
	case SB_BOTTOM:
		nOldPosY -= (scrollinfo.nMax - rc.Height());
		
		break;

	case SB_TOP:

		nOldPosY = 0;
		break;
	case SB_THUMBTRACK:
	{


		nOldPosY = -(scrollinfo.nTrackPos);

		break;
	}
	case SB_THUMBPOSITION:
	{

		nOldPosY = -(scrollinfo.nTrackPos);
		break;
	}
	default:
		break;
	}


	if (nOldPosY == m_nOffsetY)
		return;

	
	m_nOffsetY = nOldPosY;
	scrollinfo.nPos = nOldPosY;
	scrollinfo.cbSize = sizeof(SCROLLINFO);
	scrollinfo.fMask = SIF_POS;
	SetScrollInfo(SB_VERT, &scrollinfo, TRUE);
	Invalidate();
	UpdateWindow();
	
	CWnd::OnVScroll(nSBCode, nPos, pScrollBar);
}
