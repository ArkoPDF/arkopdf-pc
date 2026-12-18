#include "pch.h"
#include "redact_ui.h"

#include "../AmindPDF.h"
#include "../dlg_widgets.h"
#include <dwmapi.h>
#include "../SkinMgr/SkinMgr.h"

using namespace Gdiplus;

IMPLEMENT_DYNAMIC(CRedactUiDlg, CDialogEx)

BEGIN_MESSAGE_MAP(CRedactUiDlg, CDialogEx)
	ON_WM_ERASEBKGND()
	ON_WM_CTLCOLOR()
	ON_WM_DESTROY()
	ON_WM_PAINT()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_WM_NCHITTEST()
END_MESSAGE_MAP()

CRedactUiDlg::CRedactUiDlg(UINT nID, CWnd* pParent)
	: CDialogEx(nID, pParent)
	, m_hRedactBgBrush(NULL)
{
}

CRedactUiDlg::~CRedactUiDlg()
{
}

void CRedactUiDlg::OnDestroy()
{
	if (m_hRedactBgBrush) {
		::DeleteObject(m_hRedactBgBrush);
		m_hRedactBgBrush = NULL;
	}
	CDialogEx::OnDestroy();
}

BOOL CRedactUiDlg::OnEraseBkgnd(CDC* pDC)
{
	CSkinMgr* pSkin = CSkinMgr::Get();
	if (pSkin && pDC) {
		CRect rc;
		GetClientRect(&rc);
		pDC->FillSolidRect(rc, pSkin->m_clrDlgBg.ToCOLORREF());
		return TRUE;
	}
	return CDialogEx::OnEraseBkgnd(pDC);
}

HBRUSH CRedactUiDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	CSkinMgr* pSkin = CSkinMgr::Get();
	if (NULL == pSkin) {
		return CDialogEx::OnCtlColor(pDC, pWnd, nCtlColor);
	}
	if (nCtlColor == CTLCOLOR_STATIC) {
		pDC->SetBkMode(TRANSPARENT);
		pDC->SetTextColor(pSkin->m_clrText91.ToCOLORREF());
		CRect rc;
		pWnd->GetClientRect(&rc);
		pDC->FillSolidRect(rc, pSkin->m_clrDlgBg.ToCOLORREF());
	}
	else if (nCtlColor == CTLCOLOR_EDIT) {
		
		pDC->SetTextColor(pSkin->m_clrDlgEditText.ToCOLORREF());
		return pSkin->ApplyDlgField(pDC, pWnd->IsWindowEnabled());
	}
	else if (nCtlColor == CTLCOLOR_LISTBOX) {
		pDC->SetBkColor(pSkin->m_clrDlgEditBg.ToCOLORREF());
		pDC->SetTextColor(pSkin->m_clrText61.ToCOLORREF());
		return pSkin->GetDlgFieldBrush(TRUE);
	}
	if (NULL == m_hRedactBgBrush) {
		m_hRedactBgBrush = ::CreateSolidBrush(pSkin->m_clrDlgBg.ToCOLORREF());
	}
	return m_hRedactBgBrush;
}

BOOL CRedactUiDlg::OnInitDialog()
{
	CRect rcClient0;
	GetClientRect(&rcClient0);

	CDialogEx::OnInitDialog();
	theApp.EnableWindowRoundedCorners(GetSafeHwnd(), DWMWCP_ROUND_A);

	ModifyStyle(WS_CAPTION | WS_SYSMENU, WS_BORDER | WS_SYSMENU);
	ModifyStyleEx(WS_EX_DLGMODALFRAME, 0);

	const int kHeader = 52;
	CWnd* pChild = GetWindow(GW_CHILD);
	while (pChild) {
		CRect r;
		pChild->GetWindowRect(&r);
		ScreenToClient(&r);
		r.OffsetRect(0, kHeader);
		pChild->SetWindowPos(NULL, r.left, r.top, r.Width(), r.Height(), SWP_NOZORDER | SWP_NOACTIVATE);
		pChild = pChild->GetWindow(GW_HWNDNEXT);
	}

	SetWindowPos(NULL, 0, 0, rcClient0.Width() + 2, rcClient0.Height() + kHeader + 2,
	             SWP_NOMOVE | SWP_NOZORDER | SWP_FRAMECHANGED);
	CenterWindow();

	return TRUE;
}

void CRedactUiDlg::OnPaint()
{
	CPaintDC dc(this);
	CRect rc;
	GetClientRect(&rc);
	CSkinMgr* pSkin = CSkinMgr::Get();
	if (NULL == pSkin) {
		CDialogEx::OnPaint();
		return;
	}

	Graphics g(dc.GetSafeHdc());
	g.SetSmoothingMode(SmoothingModeAntiAlias);
	g.SetTextRenderingHint(TextRenderingHintClearTypeGridFit);
	CSkinMgr::FilleRect(g, rc, pSkin->m_clrDlgBg, FALSE);

	
	CString csTitle;
	GetWindowText(csTitle);
	RectF rf;
	rf.X = 14.f;
	rf.Y = 0.f;
	rf.Width = (REAL)(rc.right - 56);
	rf.Height = 52.f;
	CSkinMgr::DrawText(g, csTitle, rf, FALSE, TRUE, TRUE, pSkin->m_clrText36,
	                   pSkin->m_csFontMain, 14 * 0.75f, FontStyleBold);

	m_rcChromeClose.SetRect(rc.right - 36, 10, rc.right - 10, 36);
	g_DrawDlgCloseButton(g, m_rcChromeClose, m_bChromeHover);

	CDC* pWinDC = GetWindowDC();
	if (pWinDC) {
		g_DrawDlgBorder(this, pWinDC);
		ReleaseDC(pWinDC);
	}
}

void CRedactUiDlg::OnLButtonUp(UINT nFlags, CPoint point)
{
	if (m_rcChromeClose.PtInRect(point)) {
		SendMessage(WM_CLOSE);
		return;
	}
	CDialogEx::OnLButtonUp(nFlags, point);
}

void CRedactUiDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	const BOOL bHover = m_rcChromeClose.PtInRect(point) ? TRUE : FALSE;
	if (bHover != m_bChromeHover) {
		m_bChromeHover = bHover;
		InvalidateRect(&m_rcChromeClose);
	}
	CDialogEx::OnMouseMove(nFlags, point);
}

LRESULT CRedactUiDlg::OnNcHitTest(CPoint point)
{
	CPoint c = point;
	ScreenToClient(&c);
	if (c.y < 52 && !m_rcChromeClose.PtInRect(c))
		return HTCAPTION;
	return CDialogEx::OnNcHitTest(point);
}

BOOL RedactCreateSkinCombo(CAmdEdt_ComboBox& cmb, UINT nID, CWnd* pParent)
{
	if (NULL == pParent) {
		return FALSE;
	}
	CWnd* pPlaceholder = pParent->GetDlgItem(nID);
	if (NULL == pPlaceholder) {
		return FALSE;
	}
	
	CRect rc;
	pPlaceholder->GetWindowRect(&rc);
	pParent->ScreenToClient(&rc);
	pPlaceholder->ShowWindow(SW_HIDE);

	if (!cmb.Create(NULL, NULL, WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN | WS_TABSTOP,
		rc, pParent, nID)) {
		return FALSE;
	}
	CSkinMgr* pSkin = CSkinMgr::Get();
	if (pSkin) {
		cmb.SetParentBg(pSkin->m_clrDlgBg);
		cmb.SetBgCold(pSkin->m_clrDlgEditBgCold);
	}
	return TRUE;
}

void RedactSkinEdit(CAmdEdt_Edit& edt)
{
	CSkinMgr* pSkin = CSkinMgr::Get();
	edt.SetVCenterText(FALSE);
	edt.SetHCenterText(FALSE);
	if (pSkin) {
		edt.SetClrNC(pSkin->m_clrDlgEditBg.ToCOLORREF(),
			pSkin->m_clrDlgEditBgCold.ToCOLORREF());
	}
}

void RedactSkinCheck(CAmdEdt_CheckBtn& chk)
{
	CSkinMgr* pSkin = CSkinMgr::Get();
	if (pSkin) {
		chk.SetBgClr(pSkin->m_clrDlgBg);
	}
	chk.LoadColorsFromSkinMgr();
}
