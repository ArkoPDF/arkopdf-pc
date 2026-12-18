#include "pch.h"
#include "maintoolpane_btns.h"
#include "../titlebar/mainfrm_titlebtns.h"
#include "../resource.h"
#include "../Amd_Language.h"
#include <GdiPlus.h>
#include "../AmindPDF.h"
#include "../ui_style.h"
#include "../SkinMgr/SkinMgr.h"
using namespace Gdiplus;

static void _FillRoundBtnBK(Gdiplus::Graphics&  g, const CRect& rc, BOOL bStorke, Pen *pen, BOOL bFill, COLORREF clrFill) {
	Rect rect(rc.left, rc.top, rc.Width(), rc.Height());
	int cRadius = 5;  

	
	GraphicsPath myPath;
	CRect rcBound = rc;
	
	
	GraphicsPath path;
	path.AddArc(rcBound.left - rcBound.Height() / 4, rcBound.top, rcBound.Height(), rcBound.Height(), 90, 180);
	path.AddLine(rcBound.left + rcBound.Height() / 4, rcBound.top, rcBound.right, rcBound.top);
	path.AddArc(rcBound.right - rcBound.Height() / 2, rcBound.top, rcBound.Height(), rcBound.Height(), 270, 180);
	path.AddLine(rcBound.right, rcBound.bottom, rcBound.left + rcBound.Height() / 4, rcBound.bottom);
	if (bStorke) {
		g.DrawPath(pen, &path);
	}
	if (bFill) {
		Color clr;
		clr.SetFromCOLORREF(clrFill);
		SolidBrush brush(clr);
		g.FillPath(&brush, &path);
	}
	
}
void CAmdEdt_ShadingBtn::DrawButton(Gdiplus::Graphics&  graphics, CDC* pDC, IPDF_WindowsDevice* pWindDC)
{
	CAmdEdt_TitleBtn::DrawButton(graphics, pDC, pWindDC);
	if (m_bCheck || m_bHovering) {
		CSkinMgr* pSkinMgr = CSkinMgr::Get();
		Gdiplus::Color clr = pSkinMgr->m_clrMainBarTextHovering;
		if (m_bHovering) {
			clr = pSkinMgr->m_clrMainBarTextHovering;
		}
		if (m_bCheck) {
			clr = pSkinMgr->m_clrMainBarTextChecked;
		}
		Pen pen_RoundLine2(clr,4);
		pen_RoundLine2.SetLineCap(LineCapRound, LineCapRound, DashCapRound);
		
		int nTextW = 0, nTextH = 0;
		GetTextSize(nTextW, nTextH);
		int nCx = m_rect.CenterPoint().x;
		int x1 = nCx - nTextW / 2;
		int x2 = x1 + nTextW;
		if (nTextW <= 0) {
			x1 = m_rect.left;
			x2 = m_rect.right;
		}
		graphics.DrawLine(&pen_RoundLine2, x1, m_nBottom - 4, x2, m_nBottom - 4);
	}
	
}

CAmdEdt_MainToolBtn::CAmdEdt_MainToolBtn() {
	m_pSubBtns = NULL;
	m_bDrawUnderline = FALSE;
	m_bUseHoverBkg = FALSE;
	m_bUseSelBkg = FALSE;
	m_bCanUnCheck = FALSE;
	m_pBgHoveringBmp = NULL;
}
CAmdEdt_MainToolBtn::~CAmdEdt_MainToolBtn() {
	if (m_pSubBtns) {
		delete m_pSubBtns;
	}
}


static void _DrawRoundRectange(Gdiplus::Graphics& g, float x, float y, float Width, float Height, float arcSize, Color lineColor, float lineWidth, BOOL fillPath, Color fillColor)
{
	
	float hew = Width / arcSize / 2;
	float heh = Height / arcSize / 2;

	
	if (fabs(hew - heh) > 10)
	{
		hew = heh = hew > heh ? heh : hew;
	}

	
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);


	
	GraphicsPath roundRectPath;

	
	roundRectPath.AddLine(x + hew, y, x + Width - hew, y);  
	roundRectPath.AddArc(x + Width - 2 * hew, y, 2 * hew, 2 * heh, 270, 90); 

	roundRectPath.AddLine(x + Width, y + heh, x + Width, y + Height - heh);  
	roundRectPath.AddArc(x + Width - 2 * hew, y + Height - 2 * heh, 2 * hew, 2 * heh, 0, 90); 

	roundRectPath.AddLine(x + Width - hew, y + Height, x + hew, y + Height);  
	roundRectPath.AddArc(x, y + Height - 2 * heh, 2 * hew, 2 * heh, 90, 90); 

	roundRectPath.AddLine(x, y + Height - heh, x, y + heh);  
	roundRectPath.AddArc(x, y, 2 * hew, 2 * heh, 180, 90); 

	
	Pen pen(lineColor, lineWidth);

	
	g.DrawPath(&pen, &roundRectPath);

	
	if (!fillPath)
	{
		return;
	}
	else if (fillColor.GetAlpha() == 0)
	{
		fillColor = lineColor; 
	}

	
	SolidBrush brush(fillColor);

	
	g.FillPath(&brush, &roundRectPath);

}

void CAmdEdt_MainToolBtn::DrawButton(Gdiplus::Graphics&  graphics, CDC* pDC, IPDF_WindowsDevice* pWindDC)
{
	Gdiplus::Color clrFill = m_clrBg;
	BOOL bDrawBkg = FALSE;
	








	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	const Gdiplus::Color clrSel = (pSkinMgr != NULL) ? pSkinMgr->m_clrMainToolbarBtnChecked : m_clrSelBg;
	const Gdiplus::Color clrHover = (pSkinMgr != NULL) ? pSkinMgr->m_clrMainToolbarBtnHovering : m_clrHoveringBg;
	if (m_bCheck) {
		clrFill = clrSel;
		bDrawBkg = TRUE;
	}
	else if (m_bUseHoverBkg && m_bHovering) {
		clrFill = clrHover;
		bDrawBkg = TRUE;
	}
	else if (m_bUseSelBkg && m_bCheck) {
		clrFill = clrSel;
		bDrawBkg = TRUE;
	}
	
	CRect rcBound = m_rect;
	
	
	
	
	BOOL bOwnBkg = FALSE;
	if (!m_bSep) {
		if (m_pBgHoveringBmp) {
			if (m_bHovering || m_bCheck) {
				pWindDC->SetDIBits(m_pBgHoveringBmp, 0, m_rect.top);
				bOwnBkg = TRUE;
			}
		}
		else {
			
			
			
			
			Gdiplus::GraphicsState nHoverClip = 0;
			BOOL bHoverClipped = FALSE;
			
			if (IsSplitHover() || (m_bSplitBtn && m_bCheck)) {
				CRect rcHoverZone = (m_bSplitBtn && m_bCheck) ? GetIconZoneRect() : GetHoverZoneRect();
				nHoverClip = graphics.Save();
				graphics.SetClip(Gdiplus::Rect(rcHoverZone.left, rcHoverZone.top,
					rcHoverZone.Width(), rcHoverZone.Height()));
				bHoverClipped = TRUE;
			}
			if (m_bPressed) {
				int nPressedX = 2;
				int nPressedY = 2;
				float left = m_rect.left + nPressedX;
				float top = m_rect.top + nPressedY;
				
				if (m_bUseHoverBkg) {
					
					
					
					
					_DrawRoundRectange(graphics, left, top,
						(Gdiplus::REAL)m_rect.Width() - 1, (Gdiplus::REAL)m_rect.Height() - 1,
						4.3f, clrFill, 2.0f, TRUE, clrFill);
					bOwnBkg = TRUE;
				}
			}
			else if (bDrawBkg) {

				_DrawRoundRectange(graphics, (Gdiplus::REAL)rcBound.left, (Gdiplus::REAL)rcBound.top,
					(Gdiplus::REAL)rcBound.Width() - 1, (Gdiplus::REAL)rcBound.Height() - 1,
					4.3f, clrFill, 2.0f, TRUE, clrFill);
				bOwnBkg = TRUE;
			}
			if (bHoverClipped) {
				graphics.Restore(nHoverClip);
			}
			








			if (m_bSplitBtn && m_bCheck && m_bHovering && m_bHoverDrop) {
				CRect rcDrop = GetHoverZoneRect();	
				Gdiplus::GraphicsState nDropState = graphics.Save();
				graphics.SetClip(Gdiplus::Rect(rcDrop.left, rcDrop.top,
					rcDrop.Width(), rcDrop.Height()));
				
				
				Gdiplus::Color clrAccentTint(48,
					CSkinMgr::Get()->m_clrAccent.GetR(),
					CSkinMgr::Get()->m_clrAccent.GetG(),
					CSkinMgr::Get()->m_clrAccent.GetB());
				_DrawRoundRectange(graphics, (Gdiplus::REAL)rcBound.left, (Gdiplus::REAL)rcBound.top,
					(Gdiplus::REAL)rcBound.Width() - 1, (Gdiplus::REAL)rcBound.Height() - 1,
					4.3f, clrAccentTint, 2.0f, TRUE, clrAccentTint);
				graphics.Restore(nDropState);
			}
		}
	}
	
	
	
	BOOL bOldSkipBaseBg = m_bSkipBaseBg;
	m_bSkipBaseBg = bOwnBkg;
	CAmdEdt_TitleBtn::DrawButton(graphics, pDC, pWindDC);
	m_bSkipBaseBg = bOldSkipBaseBg;

}
void CAmdEdt_MainToolBtn::LButtonDown(const CPoint& pt)
{
	if (!m_bVisible) {
		return;
	}

	CAmdEdt_TitleBtn::LButtonDown(pt);
}
void CAmdEdt_MainToolBtn::LButtonUp(const CPoint& pt)
{
	if (!m_bVisible) {
		return;
	}
	
	
	
	
	if (m_bDropPressed) {
		m_bDropPressed = FALSE;
		return;
	}
	if (m_bCheck && m_bCanUnCheck) {
		m_bCheck = FALSE;
		m_pParent->Invalidate();

		if (m_pCmdTargetWnd) {
			m_pCmdTargetWnd->SendMessage(WM_COMMAND, m_nCmdID);
			
		}
		else {
			CWnd* pMFrm = AfxGetMainWnd();
			pMFrm->SendMessage(WM_COMMAND, m_nCmdID);
		}
		return;
	}
	CAmdEdt_TitleBtn::LButtonUp(pt);
}
void CAmdEdt_MainToolBtn::MouseLeave()
{
	CAmdEdt_TitleBtn::MouseLeave();

}


void CAmdEdt_3StateBtn::LButtonDown(const CPoint& pt)
{
	CAmdEdt_TitleBtn::LButtonDown(pt);
}
void CAmdEdt_3StateBtn::LButtonUp(const CPoint& pt)
{
	CAmdEdt_TitleBtn::LButtonUp(pt);
	
}


CAmdEdt_FitModeBtn::CAmdEdt_FitModeBtn()
{
	m_nCheckID = 0;
}

CAmdEdt_FitModeBtn::~CAmdEdt_FitModeBtn()
{
	int nIcons = m_arrFitBtnIcon.GetSize();
	for (int i = 0; i < nIcons; i++) {
		_FitmodeIcons* p = m_arrFitBtnIcon[i];
		if (p) {
			delete p;
		}
	}
	
}

void CAmdEdt_FitModeBtn::DrawButton(Gdiplus::Graphics&  graphics, CDC* pDC, IPDF_WindowsDevice* pWinDC)
{
	CAmdEdt_MainToolBtn::DrawButton(graphics, pDC, pWinDC);
}
void CAmdEdt_FitModeBtn::LButtonDown(const CPoint& pt)
{
	
	if (!m_bVisible) {
		return;
	}
	if (!m_bDisabled){
		m_bPressed = TRUE;
		CRect rcInv = m_rect;
		rcInv.InflateRect(2, 2);
		m_pParent->InvalidateRect(rcInv);

	}
}
void CAmdEdt_FitModeBtn::LButtonUp(const CPoint& pt)
{
	if (!m_bVisible) {
		return;
	}
	if (!m_bDisabled){
		if (m_bPressed){
			m_bPressed = FALSE;
			

			if (m_MenuID > 0) {
				CMenu menu;
				menu.LoadMenu(m_MenuID);
				CMenu* pSubMenu = menu.GetSubMenu(0);
				if (pSubMenu) {
					CAmdEdt_LanguageMgr::TranslateMenu(AfxGetResourceHandle(), "AmindPDF", menu.GetSafeHmenu(), MAKEINTRESOURCE(m_MenuID));
					
					if (m_nCheckID > 0) {
						pSubMenu->CheckMenuItem(m_nCheckID, MF_BYCOMMAND | MF_CHECKED);
					}
					CPoint point = pt;
					this->m_pParent->ClientToScreen(&point);
					m_nCheckID = pSubMenu->TrackPopupMenu(TPM_RETURNCMD| TPM_CENTERALIGN, point.x, point.y, this->m_pParent);
					if (m_nCheckID > 0) {
						if (m_pCmdTargetWnd) {
							m_pCmdTargetWnd->PostMessage(WM_COMMAND, m_nCheckID);
						}
						else {
							CWnd* pMFrm = AfxGetMainWnd();
							pMFrm->PostMessage(WM_COMMAND, m_nCheckID);
						}
					}
				}
			}
			m_pParent->InvalidateRect(m_rect);
			
		}
	}
}
void CAmdEdt_FitModeBtn::MouseLeave()
{
	CAmdEdt_TitleBtn::MouseLeave();
}




BEGIN_MESSAGE_MAP(CAmdEdt_PageNumEdit, CEdit)
	

	

	

	ON_WM_CHAR()
	ON_WM_KILLFOCUS()

	
END_MESSAGE_MAP()

void CAmdEdt_PageNumEdit::OnPaint()
{	
		
}
void CAmdEdt_PageNumEdit::OnNcPaint() {
	CRect rect, rc;
	CDC* pDC;
	int  nSaveDC;
	pDC = GetWindowDC();
	GetWindowRect(&rect);
	rect -= rect.TopLeft();
	rc = rect;
	rc.InflateRect(-GetSystemMetrics(SM_CXEDGE), -GetSystemMetrics(SM_CYEDGE));
	nSaveDC = pDC->SaveDC();
	pDC->ExcludeClipRect(&rc);
	pDC->FillSolidRect(&rect, RGB(255, 255, 255));
	pDC->RestoreDC(nSaveDC);
	





	CPen pen;
	pen.CreatePen(PS_SOLID, 1, RGB(0, 0, 0));
	CPen* pOldPen = pDC->SelectObject(&pen);
	pDC->MoveTo(rect.left, rect.bottom - 1);
	pDC->LineTo(rect.right, rect.bottom - 1);
	pDC->SelectObject(pOldPen);
	ReleaseDC(pDC);
}
BOOL CAmdEdt_PageNumEdit::OnEraseBkgnd(CDC* pDC)
{	
	return TRUE;
	





}
HBRUSH CAmdEdt_PageNumEdit::CtlColor(CDC* pDC, UINT nCtlColor) {
	pDC->SetBkColor(RGB(255, 255, 255));
	pDC->SetBkMode(TRANSPARENT);					
	pDC->SetTextColor(RGB(0, 0, 0));			
													
	return (HBRUSH)GetStockObject(WHITE_BRUSH);	
}
void CAmdEdt_PageNumEdit::OnChar(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	if (nChar != VK_BACK && nChar != VK_RETURN && nChar != VK_DELETE) {
		if ((nChar < 0x30 || nChar > 0x39)) {
			return;
		}
	}
	CEdit::OnChar(nChar, nRepCnt, nFlags);
	CString csPage;
	GetWindowText(csPage);
	if (csPage.IsEmpty()) {
		return;
	}
	int nToPage = _wtoi(csPage);
	if (m_pBtn) {
		if (nToPage < 0) {
			nToPage = 0;
		}
		if (nToPage >= m_pBtn->GetPageCount()) {
			nToPage = m_pBtn->GetPageCount();
		}
		m_pBtn->GotoPage(nToPage);
		m_pBtn->SetPage(nToPage, m_pBtn->GetPageCount());
	}
	
	if (nChar == VK_RETURN) {
		return;
	}
	if (nChar == VK_BACK) {
		int n = csPage.GetLength();
		SetSel(n, n);
		if (nToPage <= 99) {
			return;
		}
		CWnd* pTarget = m_pBtn->GetParentWnd();
		if (pTarget) {
			pTarget->SendMessage(WM_MBTN_PAGEOVEREDIT, nToPage, nToPage);
		}
		return;
	}


	
	CDC* pDC = this->GetDC();
	CFont* pOldFont = pDC->SelectObject(m_pUIFont);
	CRect rcPage;
	CString csCalc = csPage;
	csCalc += L"0";
	pDC->DrawText(csCalc, rcPage, DT_CENTER | DT_CALCRECT | DT_NOPREFIX | DT_NOCLIP);

	if (m_pBtn) {
		if (nToPage < 0) {
			nToPage = 0;
		}
		if (nToPage >= m_pBtn->GetPageCount()) {
			nToPage = m_pBtn->GetPageCount();
			csPage.Format(L"%d", nToPage);
			csCalc = csPage;
			csCalc += L"0";
			pDC->DrawText(csCalc, rcPage, DT_CENTER | DT_CALCRECT | DT_NOPREFIX | DT_NOCLIP);
		}

	}
	
	pDC->SelectObject(pOldFont);
	this->ReleaseDC(pDC);


	CRect rcEdit;
	GetWindowRect(rcEdit);
	this->GetParent()->ScreenToClient(rcEdit);
	if (rcPage.Width() > rcEdit.Width()) {

		m_pBtn->SetPage(nToPage, m_pBtn->GetPageCount());
		
		
		CWnd* pTarget = m_pBtn->GetParentWnd();
		if (pTarget) {
			pTarget->SendMessage(WM_MBTN_PAGEOVEREDIT, nToPage, nToPage);
		}
		SetWindowText(csPage);

		int n = csPage.GetLength();
		SetSel(n, n);
		return;
	}
	else {
		CString csPage;
		GetWindowText(csPage);
		int nToPage = _wtoi(csPage);
		m_pBtn->SetPage(nToPage, m_pBtn->GetPageCount());
		m_pBtn->GotoPage(nToPage);
		int n = csPage.GetLength();
		SetSel(n, n);
	}
}


BOOL CAmdEdt_PageNumEdit::PreTranslateMessage(MSG* pMsg)
{

	return CEdit::PreTranslateMessage(pMsg);
}


void CAmdEdt_PageNumEdit::OnKillFocus(CWnd* pNewWnd)
{
	CEdit::OnKillFocus(pNewWnd);

	
}


CAmdEdt_PageNumBtn::CAmdEdt_PageNumBtn()
{
	m_iCurPage = 0;
	m_nPages = 0;
}
CAmdEdt_PageNumBtn::~CAmdEdt_PageNumBtn()
{
	if (m_editPageNum.GetSafeHwnd()) {
		m_editPageNum.DestroyWindow();
	}
}

void CAmdEdt_PageNumBtn::CreateButton(LPCTSTR lpszCaption, LPCTSTR lpszTip, LPRECT lpRect,
	CWnd* pParent, CWnd* pTargetCmdWnd, const CString& csIconFile, UINT nID)
{
	CAmdEdt_TitleBtn::CreateButton(lpszCaption, lpszTip, lpRect, pParent, pTargetCmdWnd, csIconFile, nID);
	
	m_editPageNum.Create(WS_CHILD | WS_VISIBLE | ES_AUTOHSCROLL | ES_WANTRETURN | SS_CENTER, CRect(0,0,0,0), m_pParent, 0);
	m_editPageNum.m_nCmdID = nID;
	m_editPageNum.m_pBtn = this;
}
void CAmdEdt_PageNumBtn::DrawButton(Gdiplus::Graphics&  graphics, CDC* pDC, IPDF_WindowsDevice* pWinDC)
{
	CRect rcEdit;
	m_editPageNum.GetWindowRect(rcEdit);
	this->m_pParent->ScreenToClient(rcEdit);
	

	
	int iPage = m_iCurPage == 0 ? 99 : m_iCurPage;
	CString csPage;
	csPage.Format(L"%d", iPage);
	CRect rcText;
	CFont* pOldFont = pDC->SelectObject(m_pFont);
	pDC->DrawText(csPage, rcText, DT_CENTER | DT_CALCRECT | DT_NOPREFIX | DT_NOCLIP);
	

	
	CPen pen;
	pen.CreatePen(PS_SOLID, 1, RGB(0, 0, 0));
	CPen* pPen = pDC->SelectObject(&pen);
	pDC->MoveTo(rcEdit.left - 2, rcEdit.bottom);
	pDC->LineTo(rcEdit.right + 2, rcEdit.bottom);
	pDC->SelectObject(pPen);

	
	CString csSep = L"/";
	CRect rcSep;
	pDC->DrawText(csSep, rcSep, DT_CENTER | DT_CALCRECT | DT_NOPREFIX | DT_NOCLIP | DT_VCENTER);
	int w = rcSep.Width();
	int h = rcSep.Height();
	rcSep.left = rcEdit.right + 18;
	rcSep.right = rcSep.left + w;
	rcSep.bottom = rcEdit.bottom;
	rcSep.top = rcEdit.top;
	
	pDC->DrawText(csSep, rcSep, DT_CENTER | DT_NOPREFIX | DT_NOCLIP | DT_BOTTOM);

	
	CString csPages;
	csPages.Format(L"%d", m_nPages);
	CRect rcTotal = rcSep;
	rcTotal.OffsetRect(18, 0);
	rcTotal.right = m_rect.right - 8;
	pDC->DrawText(csPages, rcTotal, DT_CENTER | DT_NOPREFIX | DT_NOCLIP | DT_BOTTOM);

	pDC->SelectObject(pOldFont);
	

}
void CAmdEdt_PageNumBtn::SetVisible(BOOL bVisible)
{
	m_bVisible = bVisible;
	if (m_editPageNum.GetSafeHwnd()) {
		m_editPageNum.ShowWindow(bVisible ? SW_SHOW : SW_HIDE);
	}
}

void CAmdEdt_PageNumBtn::LockSubWnd()
{
	if (m_editPageNum.GetSafeHwnd()) {
	
		m_editPageNum.LockWindowUpdate();
	}
}
void CAmdEdt_PageNumBtn::UnLockSubWnd()
{
	if (m_bVisible && m_editPageNum.GetSafeHwnd()) {
	
		m_editPageNum.UnlockWindowUpdate();
	}
}
void CAmdEdt_PageNumBtn::CalcSize(int& width, int& height, BOOL bShowTitle)
{
	m_editPageNum.SetFont(m_pFont);

	CDC* pDC = m_pParent->GetDC();
	int iPage = m_iCurPage == 0 ? 99: m_iCurPage;
	CString csPage;
	csPage.Format(L"%d", iPage);
	CRect rcPage;
	CFont* pOldFont = pDC->SelectObject(m_pFont);
	pDC->DrawText(csPage, rcPage, DT_CENTER | DT_CALCRECT | DT_NOPREFIX | DT_NOCLIP);
	rcPage.right += 8;

	CString csSep = L"/";
	CRect rcSep;
	pDC->DrawText(csSep, rcSep, DT_CENTER | DT_CALCRECT | DT_NOPREFIX | DT_NOCLIP | DT_VCENTER);

	CRect rcTotal;
	CString csTotal;
	int iTotal = m_nPages == 0 ? 99 : m_nPages;
	csTotal.Format(L"%d", iTotal);

	pDC->DrawText(csTotal, rcTotal, DT_CENTER | DT_CALCRECT | DT_NOPREFIX | DT_NOCLIP);

	pDC->SelectObject(pOldFont);
	m_pParent->ReleaseDC(pDC);

	int nInnerMarginX = 4;
	int nInnerMarginY = 4;
	width = 2 * nInnerMarginX + rcPage.Width() + 10 + rcSep.Width() + 10 + rcTotal.Width()+20;
	height = 2 * nInnerMarginY + rcPage.Height();
}
void CAmdEdt_PageNumBtn::SetRect(LPCRECT lpRect)
{
	CAmdEdt_TitleBtn::SetRect(lpRect);
	
	if (m_editPageNum.GetSafeHwnd()) {
		CDC* pDC = m_pParent->GetDC();
		int iPage = m_iCurPage == 0 ? 99 : m_iCurPage;
		CString csPage;
		csPage.Format(L"%d", iPage);
		CRect rcPage;
		CFont* pOldFont = pDC->SelectObject(m_pFont);
		pDC->DrawText(csPage, rcPage, DT_CENTER | DT_CALCRECT | DT_NOPREFIX | DT_NOCLIP);
		int nInnerMarginX = 4;
		int nInnerMarginY = 4;
		CRect rcEdit;
		rcEdit.left = m_rect.left + nInnerMarginX;
		rcEdit.right = m_rect.left + nInnerMarginX + rcPage.Width() + 8;
		rcEdit.bottom = m_rect.bottom;
		rcEdit.top = m_rect.bottom - rcPage.Height();
		int dy = m_rect.Height() - rcPage.Height();
		if (dy > 0) {
			rcEdit.OffsetRect(0, -dy / 2);
		}
		pDC->SelectObject(pOldFont);
		m_pParent->ReleaseDC(pDC);
		m_editPageNum.MoveWindow(rcEdit, FALSE);
	}
}

void CAmdEdt_PageNumBtn::SetPage(int iPage, int nPages)
{
	m_iCurPage = iPage;
	m_nPages = nPages;

	if (m_editPageNum.GetSafeHwnd()) {
		CString csPage;
		csPage.Format(L"%d", m_iCurPage);
		m_editPageNum.SetWindowText(csPage);
	}
}

BOOL CAmdEdt_PageNumBtn::NeedReCalcEditWidth(int iPage) {

	CDC* pDC = m_pParent->GetDC();
	CString csPage;
	csPage.Format(L"%d", iPage);
	CRect rcPage;
	CFont* pOldFont = pDC->SelectObject(m_pFont);
	pDC->DrawText(csPage, rcPage, DT_CENTER | DT_CALCRECT | DT_NOPREFIX | DT_NOCLIP);
	rcPage.right += 8;
	m_pParent->ReleaseDC(pDC);

	CRect rcEdit;
	m_editPageNum.GetWindowRect(rcEdit);
	return rcEdit.Width() != rcPage.Width();
	
}
void CAmdEdt_PageNumBtn::GotoPage(int iPage)
{
	if (m_pCmdTargetWnd) {
		m_pCmdTargetWnd->SendMessage(m_nCmdID, iPage, iPage);
	
	}
	else {
		CWnd* pMainFrm = AfxGetMainWnd();
		if (pMainFrm) {
			pMainFrm->SendMessage(m_nCmdID, iPage, iPage);
		}
	}
}


CAmdEdt_ZoomMenuBtn::CAmdEdt_ZoomMenuBtn()
{
	m_nCheckID = 0;
}
CAmdEdt_ZoomMenuBtn::~CAmdEdt_ZoomMenuBtn()
{

}
void CAmdEdt_ZoomMenuBtn::DrawButton(Gdiplus::Graphics&  graphics, CDC* pDC, IPDF_WindowsDevice* pWinDC)
{
	CAmdEdt_MainToolBtn::DrawButton(graphics, pDC, pWinDC);
	
	







}
void CAmdEdt_ZoomMenuBtn::CalcSize(int& width, int& height, BOOL bShowTitle)
{
	CDC* pDC = m_pParent->GetDC();
	CRect rcZoom;
	CFont* pOldFont = pDC->SelectObject(m_pFont);
	CString csZoom = m_csText;
	if (csZoom.IsEmpty()) {
		csZoom = L"6400%";
	}
	pDC->DrawText(csZoom, rcZoom, DT_CENTER | DT_CALCRECT | DT_NOPREFIX | DT_NOCLIP);
	
	pDC->SelectObject(pOldFont);
	m_pParent->ReleaseDC(pDC);

	int nInnerMarginX = 4;
	int nInnerMarginY = 4;
	width = 2 * nInnerMarginX + rcZoom.Width();
	height = 2 * nInnerMarginY + rcZoom.Height();
	if (m_bShowDropArrow) {
		width += nInnerMarginX;
		width += GetDropAreaWidth();
	}
}
void CAmdEdt_ZoomMenuBtn::LButtonDown(const CPoint& pt)
{
	
	if (!m_bVisible) {
		return;
	}
	if (!m_bDisabled) {
		m_bPressed = TRUE;
		CRect rcInv = m_rect;
		rcInv.InflateRect(2, 2);
		m_pParent->InvalidateRect(rcInv);

	}
}
void CAmdEdt_ZoomMenuBtn::LButtonUp(const CPoint& pt)
{
	if (!m_bVisible) {
		return;
	}
	if (!m_bDisabled) {
		if (m_bPressed) {
			m_bPressed = FALSE;


			if (m_MenuID > 0) {
				CMenu menu;
				menu.LoadMenu(m_MenuID);
				CMenu* pSubMenu = menu.GetSubMenu(0);
				if (pSubMenu) {
					CAmdEdt_LanguageMgr::TranslateMenu(AfxGetResourceHandle(), "AmindPDF", menu.GetSafeHmenu(), MAKEINTRESOURCE(m_MenuID));

					
					if (m_nCheckID > 0) {
						pSubMenu->CheckMenuItem(m_nCheckID, MF_BYCOMMAND | MF_CHECKED);
					}
					CPoint point = pt;
					
					this->m_pParent->ClientToScreen(&point);
					UINT uCmd = pSubMenu->TrackPopupMenu(TPM_RETURNCMD | TPM_CENTERALIGN, point.x, point.y, this->m_pParent);
					m_pParent->SendMessage(WM_COMMAND, uCmd);
					
				}
			}
			m_pParent->InvalidateRect(m_rect);

		}
	}
}


CAmdEdt_MainToolGroup::CAmdEdt_MainToolGroup(CWnd* pParent, BOOL bVert) : CAmdEdt_ToolBtnGroup(pParent, bVert)
{
	m_bFitBtnToGroupWidth = FALSE;

}
void CAmdEdt_MainToolGroup::SetPaneBottom(int bottom)
{
	int nBtns = GetBtnCount();
	for (int i = 0; i < nBtns; i++) {
		CAmdEdt_TitleBtn* pBtn = GetBtn(i);
		pBtn->SetUnderLineBottom(bottom);
	}
}
void CAmdEdt_MainToolGroup::LayoutBtns()
{
	CAmdEdt_ToolBtnGroup::LayoutBtns();
	if (m_bFitBtnToGroupWidth) {
		int nBtns = GetBtnCount();
		for (int i = 0; i < nBtns; i++) {
			CAmdEdt_TitleBtn* pBtn = GetBtn(i);
			CRect rcBtn;
			pBtn->GetRect(rcBtn);
			rcBtn.right = m_rect.right;
			pBtn->SetRect(rcBtn);
		}
	}
}


CAmdEdt_FindGroup::CAmdEdt_FindGroup(CWnd* pParent, BOOL bVert) : CAmdEdt_MainToolGroup(pParent, bVert)
{

}
void CAmdEdt_FindGroup::DrawBtns(Gdiplus::Graphics&  graphics, CDC* pDC, IPDF_WindowsDevice* pWinDC)
{
	if (!m_bVisible) {
		return;
	}
	CRect rcBound = m_rect;
	rcBound.InflateRect(1, 1);
	CBrush brGroupBg;
	brGroupBg.CreateSolidBrush(RGB(237, 237, 237));
	CBrush* pOldBr = pDC->SelectObject(&brGroupBg);
	CPen penBg;
	penBg.CreatePen(PS_SOLID, 1, RGB(237, 237, 237));
	CPen* pOldPenBg = pDC->SelectObject(&penBg);
	pDC->RoundRect(rcBound, CPoint(4, 4));
	pDC->SelectObject(pOldPenBg);
	pDC->SelectObject(pOldBr);
	brGroupBg.DeleteObject();
	penBg.DeleteObject();
	CAmdEdt_ToolBtnGroup::DrawBtns(graphics, pDC, pWinDC);
	

	
	


















	
}

void CAmdEdt_FindGroup::LayoutBtns()
{
	CAmdEdt_MainToolGroup::LayoutBtns();
	m_rect.left -= m_rect.Height() / 4;
	


	
	CAmdEdt_TitleBtn* pBtn = GetBtnByCmdID(ID_MBTN_FINDEDIT);
	if (pBtn) {
		CRect rcBtn;
		pBtn->GetRect(rcBtn);
		int yOffset = m_rect.bottom - rcBtn.bottom;
		if (yOffset) {
			rcBtn.OffsetRect(0, yOffset/2);
			pBtn->SetRect(rcBtn);
		}
	}
}









BEGIN_MESSAGE_MAP(CAmdEdt_FindEdit, CEdit)
ON_WM_CHAR()
ON_WM_KILLFOCUS()
ON_WM_SETFOCUS()
ON_WM_ERASEBKGND()
ON_WM_CTLCOLOR_REFLECT()
END_MESSAGE_MAP()
void CAmdEdt_FindEdit::OnChar(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	CEdit::OnChar(nChar, nRepCnt, nFlags);
	CString csFind;
	this->GetWindowText(csFind);
	int nLen = csFind.GetLength();
	if (m_pCloseBtn) {
		m_pCloseBtn->SetVisible(nLen > 0);
		CRect rc;
		m_pCloseBtn->GetRect(rc);
		rc.InflateRect(4, 4);
		this->GetParent()->InvalidateRect(rc);
	}
}


BOOL CAmdEdt_FindEdit::PreTranslateMessage(MSG* pMsg)
{
	if ((pMsg->message == WM_CHAR) && (pMsg->wParam == VK_RETURN))
	{
		CString cs;
		this->GetWindowText(cs);
	
		CWnd* pMainFrm = AfxGetMainWnd();
		
		if (m_pBtn) {
			m_pBtn->SetFindContent(cs, FALSE);
			CWnd* pTargetWnd = m_pBtn->GetCmdTargetWnd();
			if (NULL == pTargetWnd) {
				pTargetWnd = pMainFrm;
			}
			pTargetWnd->SendMessage(WM_COMMAND, m_nCmdID);
		}
	
		return TRUE;
	}
	return CEdit::PreTranslateMessage(pMsg);
}


void CAmdEdt_FindEdit::OnKillFocus(CWnd* pNewWnd)
{
	CEdit::OnKillFocus(pNewWnd);
	m_clrBg = RGB(237, 237, 237);
	if (m_brBg.GetSafeHandle()) {
		m_brBg.DeleteObject();
	}
}
void CAmdEdt_FindEdit::OnSetFocus(CWnd* pNewWnd)
{
	CEdit::OnSetFocus(pNewWnd);
	m_clrBg = RGB(255, 255, 255);
	if (m_brBg.GetSafeHandle()) {
		m_brBg.DeleteObject();
	}
}

BOOL CAmdEdt_FindEdit::OnEraseBkgnd(CDC* pDC)
{
	CRect rc;
	this->GetClientRect(rc);
	pDC->FillSolidRect(rc, m_clrBg);
	return TRUE;
}

HBRUSH CAmdEdt_FindEdit::CtlColor(CDC* pDC, UINT nCtlColor) {
	pDC->SetBkColor(m_clrBg);
	pDC->SetBkMode(TRANSPARENT);					
	pDC->SetTextColor(RGB(0, 0, 0));
	if (NULL == m_brBg.GetSafeHandle()) {
		m_brBg.CreateSolidBrush(m_clrBg);
	}
	return (HBRUSH)m_brBg;	
}




CAmdEdt_FindBtn::CAmdEdt_FindBtn()
{
	m_csFind = L"";
	m_pCloseBtn = NULL;
}

CAmdEdt_FindBtn::~CAmdEdt_FindBtn()
{

}
void CAmdEdt_FindBtn::CreateButton(LPCTSTR lpszCaption, LPCTSTR lpszTip, LPRECT lpRect,
	CWnd* pParent, CWnd* pTargetCmdWnd, const CString& csIconFile, UINT nID) {

	CAmdEdt_TitleBtn::CreateButton(lpszCaption, lpszTip, lpRect, pParent, pTargetCmdWnd, csIconFile, nID);

	m_editFind.Create(WS_CHILD | WS_VISIBLE | ES_AUTOHSCROLL | ES_MULTILINE | ES_WANTRETURN | SS_LEFT, CRect(0, 0, 0, 0), m_pParent, 0);
	m_editFind.m_nCmdID = nID;
	m_editFind.m_pBtn = this;
	m_editFind.m_pCloseBtn = m_pCloseBtn;

}
void CAmdEdt_FindBtn::DrawButton(Gdiplus::Graphics&  graphics, CDC* pDC, IPDF_WindowsDevice* pWinDC) {
	
}
void CAmdEdt_FindBtn::CalcSize(int& width, int& height, BOOL bShowTitle) {
	m_editFind.SetFont(m_pFont);

	CDC* pDC = m_pParent->GetDC();
	CString csFind = L"Input your text";
	CRect rcFind;
	CFont* pOldFont = pDC->SelectObject(m_pFont);
	pDC->DrawText(csFind, rcFind, DT_CENTER | DT_CALCRECT | DT_NOPREFIX | DT_NOCLIP);
	pDC->SelectObject(pOldFont);
	m_pParent->ReleaseDC(pDC);

	width = rcFind.Width();
	height = rcFind.Height();
}
void CAmdEdt_FindBtn::SetRect(LPCRECT lpRect) {
	CAmdEdt_TitleBtn::SetRect(lpRect);
	if (m_editFind.GetSafeHwnd()) {
	

	
	}
}
void CAmdEdt_FindBtn::SetVisible(BOOL bVisible)
{
	m_bVisible = bVisible;
	if (m_editFind.GetSafeHwnd()) {
		
		m_editFind.ShowWindow(SW_HIDE);
	}
}

void CAmdEdt_FindBtn::SetFindContent(const CString& csFind, BOOL bUpdateEdit)
{
	m_csFind = csFind;
	if (bUpdateEdit && m_editFind.GetSafeHwnd()) {
		m_editFind.SetWindowText(csFind);
	}
}
void CAmdEdt_FindBtn::LockSubWnd()
{
	if (m_editFind.GetSafeHwnd()) {
		
		m_editFind.LockWindowUpdate();
	}
}
void CAmdEdt_FindBtn::UnLockSubWnd()
{
	if (m_bVisible && m_editFind.GetSafeHwnd()) {
		
		m_editFind.UnlockWindowUpdate();
	}
}




BEGIN_MESSAGE_MAP(CAmdEdt_PageRangeEdit, CEdit)
	
	
	
	ON_WM_ERASEBKGND()
ON_WM_CTLCOLOR()
	

ON_WM_CHAR()
ON_WM_KILLFOCUS()
END_MESSAGE_MAP()

void CAmdEdt_PageRangeEdit::OnPaint()
{
	
}
void CAmdEdt_PageRangeEdit::OnNcPaint() {
	CRect rect, rc;
	CDC* pDC;
	int  nSaveDC;
	pDC = GetWindowDC();
	GetWindowRect(&rect);
	rect -= rect.TopLeft();
	rc = rect;
	rc.InflateRect(-GetSystemMetrics(SM_CXEDGE), -GetSystemMetrics(SM_CYEDGE));
	nSaveDC = pDC->SaveDC();
	pDC->ExcludeClipRect(&rc);
	pDC->FillSolidRect(&rect, CLR_MAIN);
	pDC->RestoreDC(nSaveDC);
	





	CPen pen;
	pen.CreatePen(PS_SOLID, 1, RGB(0, 0, 0));
	CPen* pOldPen = pDC->SelectObject(&pen);
	pDC->MoveTo(rect.left, rect.bottom - 1);
	pDC->LineTo(rect.right, rect.bottom - 1);
	pDC->SelectObject(pOldPen);
	ReleaseDC(pDC);
}
BOOL CAmdEdt_PageRangeEdit::OnEraseBkgnd(CDC* pDC)
{	
	CRect rcClient;
	GetClientRect(&rcClient);
	pDC->FillSolidRect(rcClient, CLR_MAIN);
	return TRUE;
}
HBRUSH CAmdEdt_PageRangeEdit::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor) {
	pDC->SetBkColor(CLR_MAIN);
	pDC->SetBkMode(TRANSPARENT);					
	pDC->SetTextColor(RGB(0, 0, 0));			
													
	return (HBRUSH)GetStockObject(WHITE_BRUSH);	
}
HBRUSH CAmdEdt_PageRangeEdit::CtlColor(CDC* pDC, UINT nCtlColor)
{
	pDC->SetBkColor(CLR_MAIN);
	pDC->SetBkMode(TRANSPARENT);					
	pDC->SetTextColor(RGB(0, 0, 0));			
													
	return (HBRUSH)GetStockObject(WHITE_BRUSH);	
}
void CAmdEdt_PageRangeEdit::OnChar(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	UINT uCN = L'，';
	if (nChar == uCN) {
		nChar = L',';
	}
	if (nChar != VK_BACK && nChar != VK_RETURN && nChar != VK_DELETE) {
		
		if ((nChar < 0x30 || nChar > 0x39) 
			&& nChar != L'-' && nChar != L',') {
			return;
		}
	}
	CString cs;
	GetWindowText(cs);
	if (nChar == L'-') {
		if (cs.GetLength() > 0) {
			wchar_t ch = cs.GetAt(cs.GetLength() - 1);
			if (ch == L'-') {
				return;
			}
		}
		else {
			return;
		}
	}
	if (nChar == L',') {
		if (cs.GetLength() > 0) {
			wchar_t ch = cs.GetAt(cs.GetLength() - 1);
			if (ch == L',') {
				return;
			}
		}
		else {
			return;
		}
	}
	CEdit::OnChar(nChar, nRepCnt, nFlags);
}


BOOL CAmdEdt_PageRangeEdit::PreTranslateMessage(MSG* pMsg)
{
	if ((pMsg->message == WM_CHAR) && (pMsg->wParam == VK_RETURN)){
		return TRUE;
	}
	return CEdit::PreTranslateMessage(pMsg);
}


void CAmdEdt_PageRangeEdit::OnKillFocus(CWnd* pNewWnd)
{
	CEdit::OnKillFocus(pNewWnd);

	
}



CAmdEdt_PageRangeBtn::CAmdEdt_PageRangeBtn()
{
	m_csRangeFormat = L"";
}
CAmdEdt_PageRangeBtn::~CAmdEdt_PageRangeBtn()
{

}

void CAmdEdt_PageRangeBtn::CreateButton(LPCTSTR lpszCaption, LPCTSTR lpszTip, LPRECT lpRect,
	CWnd* pParent, CWnd* pTargetCmdWnd, const CString& csIconFile, UINT nID) {
	
	CAmdEdt_TitleBtn::CreateButton(lpszCaption, lpszTip, lpRect, pParent, pTargetCmdWnd, csIconFile, nID);

	m_editRange.Create(WS_CHILD | WS_VISIBLE | ES_AUTOHSCROLL | ES_WANTRETURN | SS_CENTER, CRect(0, 0, 0, 0), m_pParent, 0);
	m_editRange.m_nCmdID = nID;
	m_editRange.ShowWindow(SW_HIDE);
}
void CAmdEdt_PageRangeBtn::DrawButton(Gdiplus::Graphics&  graphics, CDC* pDC, IPDF_WindowsDevice* pWinDC)
{
	CRect rcEdit;
	m_editRange.GetWindowRect(rcEdit);
	this->m_pParent->ScreenToClient(rcEdit);

	
	
	CPen pen;
	pen.CreatePen(PS_SOLID, 1, RGB(0, 0, 0));
	CPen* pPen = pDC->SelectObject(&pen);
	pDC->MoveTo(rcEdit.left - 2, rcEdit.bottom);
	pDC->LineTo(rcEdit.right + 2, rcEdit.bottom);
	pDC->SelectObject(pPen);
	pen.DeleteObject();
}
void CAmdEdt_PageRangeBtn::CalcSize(int& width, int& height, BOOL bShowTitle)
{
	m_editRange.SetFont(m_pFont);
	
	CDC* pDC = m_pParent->GetDC();
	CRect rcEdit;
	CFont* pOldFont = pDC->SelectObject(m_pFont);
	CString csContent = L"0123456789";
	pDC->DrawText(csContent, rcEdit, DT_CENTER | DT_CALCRECT | DT_NOPREFIX | DT_NOCLIP);
	
	pDC->SelectObject(pOldFont);
	m_pParent->ReleaseDC(pDC);
	width = rcEdit.Width();
	height = rcEdit.Height();


}
void CAmdEdt_PageRangeBtn::SetRect(LPCRECT lpRect)
{
	CAmdEdt_TitleBtn::SetRect(lpRect);
	
	if (m_editRange.GetSafeHwnd()) {
		CDC* pDC = m_pParent->GetDC();
		CRect rcTemp;
		CFont* pOldFont = pDC->SelectObject(m_pFont);
		CString csContent = L"0123456789";
		pDC->DrawText(csContent, rcTemp, DT_CENTER | DT_CALCRECT | DT_NOPREFIX | DT_NOCLIP);
		pDC->SelectObject(pOldFont);
		CRect rc = m_rect;
		
		CRect rcEdit;
		rcEdit = m_rect;
		rcEdit.left = rc.left + 4;
		rcEdit.right = rc.left + 4 + rcTemp.Width();
		rcEdit.bottom = rcEdit.top + 32;
		
		int dy = (m_rect.Height() - rcEdit.Height())/2;
		rcEdit.OffsetRect(0, dy);
		m_pParent->ReleaseDC(pDC);
		m_editRange.MoveWindow(rcEdit);
	}
}

void CAmdEdt_PageRangeBtn::SetVisible(BOOL bVisible)
{
	 m_bVisible = bVisible; 
	 if (m_editRange.GetSafeHwnd()) {
		 m_editRange.ShowWindow(bVisible ? SW_SHOW : SW_HIDE);
	 }
}
void CAmdEdt_PageRangeBtn::SetSelPages(const CString& csRange)
{
	if (m_editRange.GetSafeHwnd()) {
		CString cs = csRange;
		int nPos = csRange.ReverseFind(L',');
		if (nPos > 0) {
			cs = csRange.Left(nPos);
		}
		m_editRange.SetWindowText(cs);
	}
}

void CAmdEdt_PageRangeBtn::GetSelPages(CString& csRange)
{
	if (m_editRange.GetSafeHwnd()) {
		m_editRange.GetWindowText(csRange);
		csRange.TrimLeft(L'-');
		csRange.TrimRight(L'-');
		int nPos = csRange.ReverseFind(L',');
		if (nPos != csRange.GetLength()-1) {
			csRange += L",";
		}
	}
}





CAmdEdt_MainFileBtn::CAmdEdt_MainFileBtn()
{

}
CAmdEdt_MainFileBtn::~CAmdEdt_MainFileBtn()
{

}

void CAmdEdt_MainFileBtn::LButtonDown(const CPoint& pt)
{
	if (!m_bVisible) {
		return;
	}
	if (!m_bDisabled)
	{
		m_bPressed = TRUE;
		CRect rcInv = m_rect;
		rcInv.InflateRect(2, 2);
		m_pParent->InvalidateRect(rcInv);

		if (m_MenuID > 0) {
			CMenu menu;
			menu.LoadMenu(m_MenuID);
			CMenu* pChildMenu = menu.GetSubMenu(0);
			if (pChildMenu) {
				CAmdEdt_LanguageMgr::TranslateMenu(AfxGetResourceHandle(), "AmindPDF",
					menu.GetSafeHmenu(), MAKEINTRESOURCE(m_MenuID));
				
				CMenu* pListMenu = pChildMenu->GetSubMenu(0);
				if (pListMenu) {
					CRecentFileList* pList = theApp.GetRecentFileList();
					if (pList) {
						int nFiles = pList->GetSize();
						for (int i = 0; i < nFiles; i++) {
							CString& csFile = (*pList)[i];
							if (!csFile.IsEmpty()) {
								CString csTitle;
								int nPos = csFile.ReverseFind(L'\\');
								int nPos2 = csFile.ReverseFind(L'.');
								if (nPos > 0 && nPos2 > 0) {
									csTitle = csFile.Mid(nPos + 1, nPos2 - nPos - 1);
								}
								
								pListMenu->AppendMenu(MF_STRING, ID_FILE_MRU_FILE1 + i, csTitle);
							
							}
							
						}
						
					}
				}


				CWnd* pMFrm = AfxGetMainWnd();
				CRect rcScreen = m_rect;
				pMFrm->ClientToScreen(rcScreen);
				UINT uCmd = pChildMenu->TrackPopupMenu(TPM_LEFTALIGN | TPM_TOPALIGN | TPM_RETURNCMD, rcScreen.left, rcScreen.bottom, pMFrm);
				if (uCmd >= ID_FILE_MRU_FILE1 && uCmd <= ID_FILE_MRU_FILE16) {
					theApp.OnOpenRecentFile(uCmd);
				}
				else {
					if (IDR_MENU_MAINBTN == m_MenuID) {
						pMFrm->PostMessage(WM_COMMAND, uCmd);
					}else if (m_pCmdTargetWnd) {
						m_pCmdTargetWnd->PostMessage(WM_COMMAND, uCmd);
					}
				}
			}
		}

	}
}
void CAmdEdt_MainFileBtn::LButtonUp(const CPoint& pt)
{
	m_bPressed = FALSE;
}



CAmdEdt_ReadBarBtn::CAmdEdt_ReadBarBtn()
{
	m_pBar = NULL;
	
}
CAmdEdt_ReadBarBtn::~CAmdEdt_ReadBarBtn()
{
	if (m_pBar) {
		m_pBar->DestroyWindow();
		delete m_pBar;
		m_pBar = NULL;
	}
}
void CAmdEdt_ReadBarBtn::SetRect(LPCRECT lpRect)
{
	m_rect = *lpRect;
	if (m_pBar) {
		m_pBar->MoveWindow(m_rect);
	}
}
void CAmdEdt_ReadBarBtn::DrawButton(Gdiplus::Graphics&  graphics, CDC* pDC, IPDF_WindowsDevice* pWindDC) {}
void CAmdEdt_ReadBarBtn::CreateButton(LPCTSTR lpszCaption, LPCTSTR lpszTip, LPRECT lpRect, CWnd* pParent, CWnd* pTargetCmdWnd, const CString& csIconFile, UINT nID)
{
	
	m_pParent = pParent;
	if (!m_pBar) {
		m_pBar = new CAmdEdt_ReadBar();
		
		if (!m_pBar->Create(NULL, NULL, WS_CHILD | WS_CLIPCHILDREN, CRect(0, 0, 0, 0), pParent, 0)) {
			delete m_pBar;
			m_pBar = NULL;
		}
	}
	
}
void CAmdEdt_ReadBarBtn::CalcSize(int& width, int& height, BOOL bShowTitle) {
	if (m_pBar) {
		m_pBar->CalcSize(width, height);
	}
}

void CAmdEdt_ReadBarBtn::SetVisible(BOOL bVisible) {
	if (m_pBar) {
		m_pBar->ShowWindow(bVisible ? SW_SHOW : SW_HIDE);
	}
}
BOOL CAmdEdt_ReadBarBtn::IsVisible() {
	if (m_pBar) {
		return m_pBar->IsWindowVisible();
	}
	return FALSE;
}








