#include "pch.h"
#include "popup_wnd.h"
#include "module_annots.h"
#include "../resource.h"
#include "../Amd_Language.h"
#include "../internalSDK/iAmdEdt_PageView.h"
#include "../PDSDK/include/ipdf_render.h"

#include "../PDSDK/include/ipdf_annots.h"
#include "../titlebar/mainfrm_titlebtns.h"
#include "../rightpanel/rightpanelbtns.h"
#include "../AmindPDF.h"
#include <Imm.h>

#include "../dlg_widgets.h"
#include "../ui_style.h"
#include "../Amd_Language.h"

#include "../SkinMgr/SkinMgr.h"





CAmdEdt_AnnotPopupWnd::CAmdEdt_AnnotPopupWnd(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, CWnd* pParent)
	:CDialogEx(IDD, pParent)
{
	m_hBg = NULL;
	m_hBgEdit = NULL;
	m_pAnnot = pAnnot;
	
	m_pCloseBtnImg = NULL;
	
	
	m_pPageView = pPageView;
	m_uStatus = 0;
	m_bLBtnDown = FALSE;
	m_nScrollY = 0;


	m_bFocused = FALSE;

	m_clrBg = Color(255, 255, 255, 255);
	m_bInCloseBtn = FALSE;

	m_bInSelBgBtn = FALSE;
	m_bInCmbFontSize = FALSE;

	m_nFontSize = POPUP_FONTSIZE_SAMLL;
	m_pSelBar = NULL;
	m_bContentChanged = FALSE;
}
CAmdEdt_AnnotPopupWnd::~CAmdEdt_AnnotPopupWnd()
{
	
	
	
	
}

BEGIN_MESSAGE_MAP(CAmdEdt_AnnotPopupWnd, CDialogEx)

	ON_WM_DESTROY()
	ON_WM_PAINT()
	ON_WM_SIZE()
	ON_WM_LBUTTONUP()
	ON_WM_LBUTTONDOWN()
	ON_WM_MOUSEMOVE()

	ON_WM_RBUTTONDOWN()
	ON_WM_RBUTTONUP()
	ON_WM_KILLFOCUS()
	ON_WM_SETFOCUS()
	

	ON_MESSAGE(WM_MOUSELEAVE, OnMouseLeave)
	ON_MESSAGE(WM_MOUSEHOVER, OnMouseHover)

	ON_WM_MOVE()
	ON_WM_ERASEBKGND()
	ON_WM_SETCURSOR()





	ON_COMMAND(IDC_BTN_SAVE, OnBtnSave)
	ON_WM_CTLCOLOR()
	ON_EN_CHANGE(IDC_EDIT, OnEnChangeEdit)

END_MESSAGE_MAP()


void CAmdEdt_AnnotPopupWnd::OnEnChangeEdit()
{
	SetEditVScrollAutoShow(IDC_EDIT);
	m_bContentChanged = TRUE;
}

void CAmdEdt_AnnotPopupWnd::OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	
}


void CAmdEdt_AnnotPopupWnd::UpdateContents()
{
	if (!IsWindowVisible() || !m_bContentChanged) {
		return;
	}
	
	
	CString cs;
	GetDlgItemText(IDC_EDIT, cs);
	
	CString csOld = m_pAnnot->GetContents();
	if (!cs.IsEmpty() || !csOld.IsEmpty()) {
		m_pAnnot->SetContents(cs, FALSE);
		m_pPageView->GetDocument()->SetChanged(TRUE);
		m_pPageView->GetContainView()->OnUpdateAnnotContent(m_pPageView, m_pAnnot);
	}
	
}
void CAmdEdt_AnnotPopupWnd::OnKillFocus(CWnd* pNewWnd)
{
	if (m_bFocused) {
		m_bFocused = FALSE;

	}
	UpdateContents();
	CDialogEx::OnKillFocus(pNewWnd);
}
void CAmdEdt_AnnotPopupWnd::OnSetFocus(CWnd* pOldWnd)
{
	if (!m_bFocused) {
		m_bFocused = TRUE;
	
	}
	m_pPageView->GetContainView()->SetFocusedPopup(this);



	CDialogEx::OnSetFocus(pOldWnd);
}
BOOL CAmdEdt_AnnotPopupWnd::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;
}
void CAmdEdt_AnnotPopupWnd::OnEditCopy()
{



	
}
void CAmdEdt_AnnotPopupWnd::OnEditCut()
{



}
void CAmdEdt_AnnotPopupWnd::OnEditPaste()
{



}
void CAmdEdt_AnnotPopupWnd::OnEditUndo()
{



}
void CAmdEdt_AnnotPopupWnd::OnEditRedo()
{



}

void CAmdEdt_AnnotPopupWnd::SetAnnot(IPDF_Annot* pAnnot)
{
	m_pAnnot = pAnnot;
}

static BOOL _GetRopePos(IPDF_Annot* pAnnot, iAmdEdt_PageView* pPageView,
	CWnd* pPopWnd, CRect& rcRope, CPoint& ptAnnot, CPoint& ptLeft, CPoint& ptRight) {
	
	PDSDK_FloatRect rcAnnot = pAnnot->GetRect();
	CRect rcWin;
	pPageView->PDFToView(rcAnnot, rcWin);
	CRect rcWnd;
	pPopWnd->GetWindowRect(rcWnd);
	pPageView->GetContainView()->GetWnd()->ScreenToClient(rcWnd);
	CRect rcInter = rcWin;
	rcInter.IntersectRect(rcWin, rcWnd);
	if (!rcInter.IsRectEmpty()) {
		return FALSE;
	}



	int nW = 60;
	int nSpace = 10;
	if (rcWnd.top > rcWin.bottom) {

		int annotCenter = rcWin.left + rcWin.Width() / 2;
		int wndCenter = rcWnd.left + rcWnd.Width() / 2;
		ptAnnot = CPoint(annotCenter, rcWin.bottom);
		if (wndCenter <= annotCenter) {

			ptLeft = CPoint(wndCenter - nSpace - nW, rcWnd.top);
			ptRight = CPoint(wndCenter - nSpace, rcWnd.top);
			if (ptLeft.x < rcWnd.left) {
				ptLeft.x = rcWnd.left;
			}
			rcRope = CRect(ptLeft.x, ptAnnot.y, max(ptRight.x, ptAnnot.x), ptRight.y);
		}
		else {
			ptLeft = CPoint(wndCenter + nSpace, rcWnd.top);
			ptRight = CPoint(wndCenter + nSpace + nW, rcWnd.top);
			if (ptRight.x > rcWnd.right) {
				ptRight.x = rcWnd.right;
			}
			rcRope = CRect(min(ptLeft.x, ptAnnot.x), ptAnnot.y, max(ptRight.x, ptAnnot.x), ptRight.y);
		}
		
		
	}
	else if (rcWnd.bottom <= rcWin.top) {
		int annotCenter = rcWin.left + rcWin.Width() / 2;
		int wndCenter = rcWnd.left + rcWnd.Width() / 2;
		ptAnnot = CPoint(annotCenter, rcWin.top);
		if (wndCenter <= annotCenter) {

			ptLeft = CPoint(wndCenter - nSpace - nW, rcWnd.bottom);
			ptRight = CPoint(wndCenter - nSpace, rcWnd.bottom);
			if (ptLeft.x < rcWnd.left) {
				ptLeft.x = rcWnd.left;
			}
			rcRope = CRect(ptLeft.x, ptLeft.y, max(ptRight.x, ptAnnot.x), ptAnnot.y);
		}
		else {
			ptLeft = CPoint(wndCenter + nSpace, rcWnd.bottom);
			ptRight = CPoint(wndCenter + nSpace + nW, rcWnd.bottom);
			if (ptRight.x > rcWnd.right) {
				ptRight.x = rcWnd.right;
			}
			rcRope = CRect(min(ptLeft.x, ptAnnot.x), ptLeft.y, max(ptRight.x, ptAnnot.x), ptRight.y);
		}
		
		
	}
	else if (rcWnd.right <= rcWin.left) {
		int annotCenterY = rcWin.top + rcWin.Height() / 2;
		int wndCenterY = rcWnd.top + rcWnd.Height() / 2;
		ptAnnot = CPoint(rcWin.left, annotCenterY);
		if (wndCenterY <= annotCenterY) {
			ptLeft = CPoint(rcWnd.right, wndCenterY - nSpace - nW);
			ptRight = CPoint(rcWnd.right, wndCenterY - nSpace);
			if (ptLeft.y < rcWnd.top) {
				ptLeft.y = rcWnd.top;
			}
			rcRope = CRect(ptLeft.x, min(ptLeft.y, ptAnnot.y), ptAnnot.x, max(ptRight.y, ptAnnot.y));
			
		}
		else {
			ptLeft = CPoint(rcWnd.right, wndCenterY + nSpace);
			ptRight = CPoint(rcWnd.right, wndCenterY + nSpace + nW);
			if (ptLeft.y > rcWnd.bottom) {
				ptLeft.y = rcWnd.bottom;
			}
			rcRope = CRect(ptLeft.x, min(ptLeft.y, ptAnnot.y), ptAnnot.x, max(ptRight.y, ptAnnot.y));
		}
	}
	else if (rcWnd.left > rcWin.right) {
		int annotCenterY = rcWin.top + rcWin.Height() / 2;
		int wndCenterY = rcWnd.top + rcWnd.Height() / 2;
		ptAnnot = CPoint(rcWin.right, annotCenterY);
		if (wndCenterY <= annotCenterY) {
			ptLeft = CPoint(rcWnd.left, wndCenterY - nSpace - nW);
			ptRight = CPoint(rcWnd.left, wndCenterY - nSpace);
			if (ptLeft.y < rcWnd.top) {
				ptLeft.y = rcWnd.top;
			}
			rcRope = CRect(ptAnnot.x, min(ptLeft.y, ptAnnot.y), ptLeft.x, max(ptRight.y, ptAnnot.y));
		}
		else {
			ptLeft = CPoint(rcWnd.left, wndCenterY + nSpace);
			ptRight = CPoint(rcWnd.left, wndCenterY + nSpace + nW);
			if (ptLeft.y > rcWnd.bottom) {
				ptLeft.y = rcWnd.bottom;
			}
			rcRope = CRect(ptAnnot.x, min(ptLeft.y, ptAnnot.y), ptLeft.x, max(ptRight.y, ptAnnot.y));
		}
	}
	if (rcRope.IsRectEmpty()) {
		return FALSE;
	}

	





	CPoint pt = rcRope.TopLeft();
	ptAnnot.x -= pt.x;
	ptAnnot.y -= pt.y;

	ptLeft.x -= pt.x;
	ptLeft.y -= pt.y;

	ptRight.x -= pt.x;
	ptRight.y -= pt.y;

	return TRUE;

}
void CAmdEdt_AnnotPopupWnd::FillRopeColor()
{
	














}
void CAmdEdt_AnnotPopupWnd::ShowRope(BOOL bShow)
{
	












































}
void CAmdEdt_AnnotPopupWnd::ResetPos()
{
	










	
}
void CAmdEdt_AnnotPopupWnd::LayoutRope()
{

}
void CAmdEdt_AnnotPopupWnd::ClipByPageView(CRect& rcChild)
{
	CRect rcClient1;
	m_pPageView->GetPageRect(rcClient1, TRUE);
	CRect rcClient2;
	this->GetParent()->GetClientRect(rcClient2);
	CRect rcClient;

	int nChildHeight = rcChild.Height();
	rcClient.IntersectRect(&rcClient1, &rcClient2);

	if (rcChild.Width() < POPUP_NOTE_MINWIDTH){
		rcChild.right = rcChild.left + POPUP_NOTE_MINWIDTH;
	}

	if (rcChild.Height() < POPUP_NOTE_MINHEIGHT){
		rcChild.bottom = rcChild.top + POPUP_NOTE_MINHEIGHT;
	}

	if (rcChild.Width() > rcClient.Width()){
		if (!rcClient.IsRectEmpty()) {
			rcChild.left = rcClient.left;
			rcChild.right = rcClient.right;
		}
		
	}

	if (rcChild.Height() > rcClient.Height()){
		rcChild.top = rcClient.top;
		rcChild.bottom = rcClient.bottom;
	}

	if (rcChild.left < rcClient.left){
		rcChild.right = rcClient.left + rcChild.Width();
		rcChild.left = rcClient.left;
	}

	if (rcChild.right > rcClient.right){
		rcChild.left = rcClient.right - rcChild.Width();
		rcChild.right = rcClient.right;
	}

	if (rcChild.top < rcClient.top){
		rcChild.bottom = rcClient.top + rcChild.Height();
		rcChild.top = rcClient.top;
	}

	
	if (rcChild.bottom > rcClient.bottom){
		rcChild.top = rcClient.bottom - rcChild.Height();
		rcChild.bottom = rcClient.bottom;
	}
	

	if (rcChild.bottom == rcClient.bottom && rcChild.top == rcClient.top){
		if (rcClient1.top <= rcChild.bottom - nChildHeight){
			rcChild.top = rcChild.bottom - nChildHeight;
		}
		else if (rcClient1.bottom >= rcChild.bottom){
			rcChild.bottom = rcChild.top + nChildHeight;
		}
	}

}
void CAmdEdt_AnnotPopupWnd::OnBgChanged(Color clrBg) {
	m_clrBg = clrBg;
	if (m_pSelBar) {
		m_pSelBar->ShowWindow(SW_HIDE);
	}
	this->Invalidate();
}


void CAmdEdt_AnnotPopupWnd::OnDestroy()
{
	
	if (m_hBg) {
		DeleteObject(m_hBg);
		m_hBg = NULL;
	}
	if (m_hBgEdit) {
		DeleteObject(m_hBgEdit);
		m_hBgEdit = NULL;
	}
	if (m_pCloseBtnImg) {
		m_pCloseBtnImg->Release();
	}
	if (m_pDropDownIcon) {
		m_pDropDownIcon->Release();
	}
	if (m_pSelBar) {
		m_pSelBar->DestroyWindow();
		delete m_pSelBar;
		m_pSelBar = NULL;
	}
	CDialogEx::OnDestroy();
}
static UINT _GetAnnotTypeStringID(IPDF_Annot* pAnnot) {
	int nType = pAnnot->GetType();
	switch (nType)
	{
	case ANNOT_TYPE_UNKNOW:
		return IDS_ANNOT_TYPE_UNKNOW;
	case ANNOT_TYPE_TEXT:
		return IDS_ANNOT_TYPE_NOTE;
	case ANNOT_TYPE_LINE:
	{
		int nSubType = pAnnot->GetSubType();
		if (1 == nSubType) {
			return IDS_ANNOT_TYPE_ARROW;
		}
		return IDS_ANNOT_TYPE_LINE;
	}
		
	case ANNOT_TYPE_SQUARE:
		return IDS_ANNOT_TYPE_RECT;
	case ANNOT_TYPE_CIRCLE:
		return IDS_ANNOT_TYPE_OVAL;
	case ANNOT_TYPE_POLYGON:
		return IDS_ANNOT_TYPE_POLYGON;
	case ANNOT_TYPE_POLYLINE:
		return IDS_ANNOT_TYPE_POLYLINE;
	case ANNOT_TYPE_INK:
		return IDS_ANNOT_TYPE_INK;
	case ANNOT_TYPE_HIGHLIGHT:
		return IDS_ANNOT_TYPE_HIGHTLIGHT;
	case ANNOT_TYPE_UNDERLINE:
		return IDS_ANNOT_TYPE_UNDERLINE;
	case ANNOT_TYPE_SQUIGGLY:
		return IDS_ANNOT_TYPE_SQUIGGLY;
	case ANNOT_TYPE_STRIKEOUT:
		return IDS_ANNOT_TYPE_STRIKEOUT;
	case ANNOT_TYPE_CARET:
		return IDS_ANNOT_TYPE_CARET;
	default:
		break;
	}
	return ANNOT_TYPE_UNKNOW;
}
void _ToUnicodeString(const CStringA& src, CString& dst) {
	int len = src.GetLength();
	LPCSTR pSrc = (LPCSTR)src;
	int nLen = MultiByteToWideChar(CP_ACP, 0, pSrc, -1, NULL, 0);
	WCHAR* pUnicode = new wchar_t[nLen + 1];
	memset(pUnicode, 0, (nLen + 1) * sizeof(WCHAR));
	MultiByteToWideChar(CP_ACP, 0, pSrc, len, pUnicode, nLen);
	CString cs(pUnicode);
	dst = cs;
	delete[] pUnicode;
}
void CAmdEdt_AnnotPopupWnd::OnPaint()
{
	CPaintDC dc(this);
	CRect rcClient;
	this->GetClientRect(rcClient);

	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(&dc, rcClient.Width(), rcClient.Height());
	memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);
	
	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	pWinDC->Attach(memDC.GetSafeHdc());

	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);

	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CSkinMgr::FilleRect(g, rcClient, m_clrBg, TRUE);

	int nSpace = 8;
	int top = m_rcTitle.top;
	
	CString csAuthor(m_pAnnot->GetAuthor());
	if (!csAuthor.IsEmpty()) {
		int w = 0; int h = 0;
		CSkinMgr::MeasureText(g, csAuthor, pSkinMgr->m_csFontMain, 12 * 0.75f, FontStyleRegular, w, h);
		CSkinMgr::DrawText(g, csAuthor, m_rcTitle.left, top, pSkinMgr->m_clrText61,
			pSkinMgr->m_csFontMain, 12 * 0.75f, FontStyleRegular);
		top += nSpace + h;
	}
	
	CStringA cs(m_pAnnot->GetDate(0));
	
	CString csDate = Annot_PDFDateStringToNormalString(cs);
	if (!csDate.IsEmpty()) {

		CSkinMgr::DrawText(g, csDate, m_rcTitle.left, top, pSkinMgr->m_clrText61_3,
			pSkinMgr->m_csFontMain, 10 * 0.75f, FontStyleRegular);
	}
	
	if (m_pCloseBtnImg) {
		int nBtnW = 24;
		m_rcCloseBtn.top = m_rcTitle.top;
		m_rcCloseBtn.bottom = m_rcCloseBtn.top + nBtnW;
		m_rcCloseBtn.right = m_rcTitle.right;
		m_rcCloseBtn.left = m_rcTitle.right - nBtnW;
		if (m_bInCloseBtn) {
			CSkinMgr::DrawRoundRect(g, m_rcCloseBtn, 6, 1, pSkinMgr->m_clrDlgCloseBtnHov, TRUE, pSkinMgr->m_clrDlgCloseBtnHov);
		}
		pWinDC->SetDIBits(m_pCloseBtnImg, m_rcCloseBtn.left, m_rcCloseBtn.top);
	}
	


	
	CRect rcEditArea;
	GetDlgItem(IDC_STATIC_EDITAREA)->GetWindowRect(&rcEditArea);
	ScreenToClient(&rcEditArea);
	CSkinMgr::DrawRoundRect(g, rcEditArea, 8, 1, pSkinMgr->m_clrPopupEditBg, TRUE, pSkinMgr->m_clrPopupEditBg);

	
	CRect rcBar;
	GetDlgItem(IDC_STATIC_BAR)->GetWindowRect(&rcBar);
	ScreenToClient(&rcBar);
	CRect rcBottom = rcClient;
	rcBottom.top = rcBar.top;
	CSkinMgr::FilleRect(g, rcBottom, pSkinMgr->m_clrPopupBottomBar);
	
	CRect rcSelBg;
	GetDlgItem(IDC_STATIC_SELBG)->GetWindowRect(&rcSelBg);
	ScreenToClient(&rcSelBg);
	int w = min(rcSelBg.Width(), rcSelBg.Height());
	int yCenter = rcSelBg.top + rcSelBg.Height() / 2;
	top = yCenter - w / 2;
	CRect rcSel(rcSelBg.left, top, rcSelBg.left + w, top + w);
	m_rcSelBgBtn = rcSel;
	Rect r; r.X = rcSel.left; r.Width = rcSel.Width(); r.Y = rcSel.top; r.Height = rcSel.Height();
	if (m_bInSelBgBtn) {
		CRect rcBound = rcSel;
		rcBound.InflateRect(4, 4);
		Rect r2; r2.X = rcBound.left; r2.Width = rcBound.Width(); r2.Y = rcBound.top; r2.Height = rcBound.Height();
		CRect rcInner = rcSel;
		rcInner.InflateRect(2, 2);
		Rect r3; r3.X = rcInner.left; r3.Width = rcInner.Width(); r3.Y = rcInner.top; r3.Height = rcInner.Height();

		SolidBrush sbr(m_clrBg);
		g.FillEllipse(&sbr, r2);

		SolidBrush sbr2(pSkinMgr->m_clrPopupBottomBar);
		g.FillEllipse(&sbr2, r3);
	}
	SolidBrush sbr(m_clrBg);
	g.FillEllipse(&sbr, r);
	
	Color clrBg = m_bInCmbFontSize ? pSkinMgr->m_clrPopupFontDropBgHov : pSkinMgr->m_clrPopupFontDropBg;
	Color clrBorder = m_bInCmbFontSize ? pSkinMgr->m_clrPopupFontDropBorderHov : pSkinMgr->m_clrPopupFontDropBorder;
	Color clrText = m_bInCmbFontSize ? pSkinMgr->m_clrPopupFontDropTextHov : pSkinMgr->m_clrPopupFontDropText;
	CSkinMgr::DrawRoundRect(g, m_rcCmbFontSize, 6, 1, clrBorder, TRUE, clrBg);

	int x = m_rcCmbFontSize.right;
	int margin = 8;
	if (m_pDropDownIcon) {
		
		int left = m_rcCmbFontSize.right - margin - m_pDropDownIcon->GetWidth();
		int top = m_rcCmbFontSize.top + (m_rcCmbFontSize.Height() - m_pDropDownIcon->GetHeight()) / 2;
		pWinDC->SetDIBits(m_pDropDownIcon, left, top);
		x = left - 8;
	}


	CRect rcFont = m_rcCmbFontSize;
	rcFont.right = x;
	rcFont.left += margin;
	RectF rf; rf.X = rcFont.left; rf.Width = rcFont.Width(); rf.Y = rcFont.top; rf.Height = rcFont.Height();
	CSkinMgr::DrawText(g, m_csFontTitle, rf, FALSE, TRUE, TRUE, clrText, 
		pSkinMgr->m_csFontMain, 12*0.75f, FontStyleRegular);

	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	memBmp.DeleteObject();
	memDC.DeleteDC();

	pWinDC->Release();
}
void CAmdEdt_AnnotPopupWnd::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);
}

void CAmdEdt_AnnotPopupWnd::SetToTop()
{
	
	
}
void CAmdEdt_AnnotPopupWnd::OnLButtonDown(UINT nFlags, CPoint point)
{
	CDialogEx::OnLButtonDown(nFlags, point);
	m_ptLbtnDown = point;
	if (m_pSelBar && m_pSelBar->IsWindowVisible()) {
		if (!m_rcSelBgBtn.PtInRect(point)) {
			m_pSelBar->ShowWindow(SW_HIDE);
		}
	}
	
}
void CAmdEdt_AnnotPopupWnd::OnLButtonUp(UINT nFlags, CPoint point)
{
	CDialogEx::OnLButtonUp(nFlags, point);
	
	if (m_rcCloseBtn.PtInRect(m_ptLbtnDown) && m_rcCloseBtn.PtInRect(point)) {
		if (m_pPageView) {
			m_pPageView->ClosePopup();
		}
		return;
	}
	if (m_rcCmbFontSize.PtInRect(m_ptLbtnDown) && m_rcCmbFontSize.PtInRect(point)) {
		CAmdEdt_DropWnd dropwnd(this);
		dropwnd.m_bShowDropWndTop = FALSE;
		CRect rcWin = m_rcCmbFontSize;
		ClientToScreen(&rcWin);
		dropwnd.m_ptShow.x = rcWin.left;
		dropwnd.m_ptShow.y = rcWin.bottom + 1;
		dropwnd.SetMinWidth(rcWin.Width());
		dropwnd.SetBgClr(CSkinMgr::Get()->m_clrPopupBottomBar);
		dropwnd.SetItemHeight(40);
		CSkinMgr* pSkinMgr = CSkinMgr::Get();
		UINT uStrs[] = { IDS_ANNOTPOPUP_FONT_SMALL, IDS_ANNOTPOPUP_FONT_MIDUM, IDS_ANNOTPOPUP_FONT_LARGE };
		UINT uDatas[] = { POPUP_FONTSIZE_SAMLL, POPUP_FONTSIZE_MIDLL, POPUP_FONTSIZE_LARGE };
		for (int i = 0; i < sizeof(uStrs) / sizeof(UINT); i++) {
			CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", uStrs[i]);
			CAmdEdt_DropItem* pItem = dropwnd.AddItem(cs);
			pItem->SetItemData(i);
			pItem->SetColors(pSkinMgr->m_clrPopupFontDropBg, pSkinMgr->m_clrPopupFontDropBgHov, pSkinMgr->m_clrPopupFontDropBgHov);
			pItem->SetTextColors(pSkinMgr->m_clrPopupFontDropText, pSkinMgr->m_clrDlgCmbItemTextCold, pSkinMgr->m_clrPopupFontDropText, pSkinMgr->m_clrPopupFontDropText);
			pItem->SetItemFontSize(12 * 0.75f);
		}
		if (IDOK == dropwnd.DoModal()) {
			CAmdEdt_DropItem* p = dropwnd.GeSelItem();
			if (p) {
				int iSel = (int)p->GetItemData();
				m_csFontTitle = CAmdEdt_LanguageMgr::LoadString("AmindPDF", uStrs[iSel]);
				int size = uDatas[iSel];
				CreateEditFont(size);
				GetDlgItem(IDC_EDIT)->SetFont(&m_fontEdit);
				InvalidateRect(m_rcCmbFontSize);
			}
		}
	}

	if (m_rcSelBgBtn.PtInRect(m_ptLbtnDown) && m_rcSelBgBtn.PtInRect(point)) {
		if (!m_pSelBar) {
			m_pSelBar = new CSelBgBar;
			m_pSelBar->SetSelColor(m_clrBg);
			m_pSelBar->Create(IDD_ANNOTPOPUP_SELBG, this);
			CRect rcDlg;
			m_pSelBar->GetWindowRect(&rcDlg);
			
			CRect rcSel = m_rcSelBgBtn;
			ClientToScreen(&rcSel);
			int dy = rcSel.top - 8 - rcDlg.bottom;
			rcDlg.OffsetRect(0, dy);
			m_pSelBar->MoveWindow(rcDlg);

		
		

			
		
		}
		
		m_pSelBar->ShowWindow(SW_SHOW);
	}

}





























































void CAmdEdt_AnnotPopupWnd::OnMouseMove(UINT nFlags, CPoint point)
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
	BOOL bIn = m_bInCloseBtn;
	m_bInCloseBtn = m_rcCloseBtn.PtInRect(point);
	if (bIn != m_bInCloseBtn) {
		InvalidateRect(m_rcCloseBtn);
	}
	bIn = m_bInSelBgBtn;
	m_bInSelBgBtn = m_rcSelBgBtn.PtInRect(point);
	if (bIn != m_bInSelBgBtn) {
		CRect rcInv = m_rcSelBgBtn;
		rcInv.InflateRect(8, 8);
		InvalidateRect(rcInv);
	}
	bIn = m_bInCmbFontSize;
	m_bInCmbFontSize = m_rcCmbFontSize.PtInRect(point);
	if (bIn != m_bInCmbFontSize) {
		InvalidateRect(m_rcCmbFontSize);
	}

	::SetCursor(::LoadCursor(NULL, IDC_ARROW));
}
void CAmdEdt_AnnotPopupWnd::OnRButtonDown(UINT nFlags, CPoint point)
{
	CDialogEx::OnRButtonDown(nFlags, point);
}
void CAmdEdt_AnnotPopupWnd::OnRButtonUp(UINT nFlags, CPoint point)
{
	CDialogEx::OnRButtonUp(nFlags, point);
}
LRESULT CAmdEdt_AnnotPopupWnd::OnMouseLeave(WPARAM wParam, LPARAM lParam)
{
	m_uStatus &= (~CBS_OVER);
	m_uStatus &= (~CBS_TRACKING);
	
	CDialogEx::OnMouseLeave();
	return 0;
}
LRESULT CAmdEdt_AnnotPopupWnd::OnMouseHover(WPARAM wParam, LPARAM lParam)
{
	ShowRope(TRUE);
	CDialogEx::OnMouseHover(wParam, lParam);
	return 0;
}


void CAmdEdt_AnnotPopupWnd::OnMoving(UINT fwSide, LPRECT pRect)
{
	CDialogEx::OnMoving(fwSide, pRect);

	
}


void CAmdEdt_AnnotPopupWnd::OnMove(int x, int y)
{
	CDialogEx::OnMove(x, y);
	
	

	
}

























void CAmdEdt_AnnotPopupWnd::OnBtnSave()
{
	if (m_pPageView) {
		UpdateContents();
		m_pPageView->ClosePopup();
	}
}

CAmdEdt_TitleBtn* CAmdEdt_AnnotPopupWnd::HitTestBtns(const CPoint& point, CAmdEdt_ToolBtnGroup*& pFindGroup)
{
	
	return NULL;
}
BOOL CAmdEdt_AnnotPopupWnd::OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message)
{
	
	return TRUE;

}

BOOL CAmdEdt_AnnotPopupWnd::OnMouseWheel(UINT nFlags, short zDelta, CPoint point)
{
	
	
	
	
	

	return TRUE;
	
}

void CAmdEdt_AnnotPopupWnd::ScrollContentWnd(int nConHeight)
{
	
}

LRESULT CAmdEdt_AnnotPopupWnd::DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	LRESULT lrst = CDialogEx::DefWindowProc(message, wParam, lParam);
	if (!::IsWindow(m_hWnd))
		return lrst;

	if (message == WM_MOVE
		|| message == WM_PAINT
		|| message == WM_NCPAINT
		|| message == WM_NCACTIVATE
		|| message == WM_NOTIFY) {
		CDC* pWinDC = GetWindowDC();
		if (pWinDC)
			g_DrawDlgBorder(this, pWinDC);
		ReleaseDC(pWinDC);
	}
	return lrst;
}

BOOL CAmdEdt_AnnotPopupWnd::PreTranslateMessage(MSG* pMsg)
{
	
	if (pMsg->message == WM_LBUTTONDOWN) {
		CPoint pt;
		GetCursorPos(&pt);
		CPoint ptClient = pt;
		ScreenToClient(&ptClient);
		CRect rcClient;
		GetClientRect(rcClient);
		m_rcTitleBar = rcClient;
		m_rcTitleBar.bottom = m_rcTitle.bottom;
		if (m_rcTitleBar.PtInRect(ptClient) && !m_rcCloseBtn.PtInRect(ptClient)) {
			PostMessage(WM_NCLBUTTONDOWN, HTCAPTION, MAKELPARAM(pt.x, pt.y));
		}

	}
	
	if (WM_SYSKEYDOWN == pMsg->message && pMsg->wParam == VK_MENU) {
		return TRUE;
	}
	return CDialogEx::PreTranslateMessage(pMsg);
}

void CAmdEdt_AnnotPopupWnd::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);

	DDX_Control(pDX, IDC_BTN_SAVE, m_btnSave);

}
void CAmdEdt_AnnotPopupWnd::CreateEditFont(int nSize)
{
	if (m_nFontSize == nSize && m_fontEdit.GetSafeHandle()) {
		return;
	}
	if (m_fontEdit.GetSafeHandle()) {
		m_fontEdit.DeleteObject();
	}
	m_nFontSize = nSize;
	CDC* pDC = GetDC();
	if (pDC) {
		Gdiplus::Font font(CSkinMgr::Get()->m_csFontMain, m_nFontSize*0.75f, FontStyleRegular, Gdiplus::UnitPoint);
		Gdiplus::Graphics g(pDC->m_hDC);
		LOGFONTW lg;
		font.GetLogFontW(&g, &lg);
		m_fontEdit.CreateFontIndirectW(&lg);
	}
	ReleaseDC(pDC);
}
BOOL CAmdEdt_AnnotPopupWnd::OnInitDialog()
{
	theApp.EnableWindowRoundedCorners(GetSafeHwnd(), DWMWCP_ROUND_A);

	CDialogEx::OnInitDialog();
	
	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	m_clrBg = pSkinMgr->m_clrPopupBg;
	

	UINT uStcs[] = { IDC_STATIC_TITLE, IDC_STATIC_EDITAREA,IDC_STATIC_BAR,IDC_STATIC_SELBG,IDC_STATIC_SELFONT };
	for (int i = 0; i < sizeof(uStcs) / sizeof(UINT); i++) {
		GetDlgItem(uStcs[i])->ShowWindow(SW_HIDE);
	}
	GetDlgItem(IDC_STATIC_TITLE)->GetWindowRect(&m_rcTitle);
	ScreenToClient(&m_rcTitle);
	m_pCloseBtnImg = CSkinMgr::LoadPDFPage(IDR_PDF_ANNOT_POPUP, ICON_ANNOTPOPUP_CLOSEBTN, 24, 24);
	m_pDropDownIcon = CSkinMgr::LoadPDFPage(IDR_PDF_ANNOT_POPUP, ICON_ANNOTPOPUP_DROPDOWN, 12, 8);
	
	CSkinMgr* p = pSkinMgr;
	CAmdEdt_LoginButton* pOkBtn = &m_btnSave;
	if (pOkBtn) {
		pOkBtn->SetBgClr(pSkinMgr->m_clrPopupBottomBar);
		pOkBtn->SetColors(p->m_clrDlgBtnOk, p->m_clrDlgBtnOkHov, p->m_clrDlgBtnOkDisable);
		pOkBtn->SetBorderColors(p->m_clrDlgBtnOk, p->m_clrDlgBtnOkHov, p->m_clrDlgBtnOkDisable);
		pOkBtn->SetTextColors(p->m_clrDlgBtnOkText, p->m_clrDlgBtnOkTextHov, p->m_clrDlgBtnOkTextDisable);
	}
	m_nFontSize = POPUP_FONTSIZE_LARGE;
	CreateEditFont(m_nFontSize);
	GetDlgItem(IDC_EDIT)->SetFont(&m_fontEdit);
	if (m_pAnnot) {
		CString csCon = m_pAnnot->GetContents();
		
		CEdit* pEdit = (CEdit*)GetDlgItem(IDC_EDIT);
		
	
		SetDlgItemText(IDC_EDIT, csCon);
		
		SetEditVScrollAutoShow(IDC_EDIT);
		pEdit->SetSel(-1, -1);




	}
	
	GetDlgItem(IDC_STATIC_SELFONT)->GetWindowRect(&m_rcCmbFontSize);
	ScreenToClient(&m_rcCmbFontSize);

	m_csFontTitle = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_ANNOTPOPUP_FONT_LARGE);

	return FALSE;
}
void CAmdEdt_AnnotPopupWnd::InitEditScrollBar()
{
	
}
void CAmdEdt_AnnotPopupWnd::SetEditVScrollAutoShow(UINT nEditID)
{
	CEdit* pEdit = (CEdit*)GetDlgItem(nEditID);
	if (pEdit == NULL) return;

	
	CRect rc;
	pEdit->GetClientRect(&rc);
	int clientHeight = rc.Height();

	
	CClientDC dc(pEdit);
	CFont* pFont = pEdit->GetFont();
	CFont* pOldFont = dc.SelectObject(pFont);

	TEXTMETRIC tm;
	dc.GetTextMetrics(&tm);
	int lineHeight = tm.tmHeight; 

	dc.SelectObject(pOldFont);

	
	int visibleLines = clientHeight / lineHeight;
	
	int totalLines = pEdit->GetLineCount();

	
	LONG style = ::GetWindowLongPtr(pEdit->m_hWnd, GWL_STYLE);
	
	if (totalLines > visibleLines)
	{
		style |= WS_VSCROLL;  
	}
	else
	{
		style &= ~WS_VSCROLL; 
	}
	::SetWindowLongPtr(pEdit->m_hWnd, GWL_STYLE, style);
	
	
	pEdit->SetWindowPos(NULL, 0, 0, 0, 0,
		SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_FRAMECHANGED);
	pEdit->Invalidate();
}
HBRUSH CAmdEdt_AnnotPopupWnd::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
{
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CRect rcClient;
	pWnd->GetClientRect(rcClient);
	if (nCtlColor == CTLCOLOR_STATIC) {
		pDC->FillSolidRect(rcClient, pSkinMgr->m_clrDlgBg.ToCOLORREF());
	}
	else if (nCtlColor == CTLCOLOR_EDIT) {
		CSkinMgr* pSkinMgr = CSkinMgr::Get();
		pDC->SetTextColor(pSkinMgr->m_clrText61.ToCOLORREF());
		CreateEditFont(m_nFontSize);
		pDC->SelectObject(&m_fontEdit);
		
		
		return pSkinMgr->ApplyDlgField(pDC, pWnd->IsWindowEnabled());
	}
	if (NULL == m_hBg) {
		m_hBg = ::CreateSolidBrush(m_clrBg.ToCOLORREF());
	}
	return m_hBg;
}





BEGIN_MESSAGE_MAP(CSelBgBar, CDialogEx)

ON_WM_DESTROY()
ON_WM_PAINT()

ON_WM_LBUTTONUP()
ON_WM_LBUTTONDOWN()
ON_WM_MOUSEMOVE()


ON_MESSAGE(WM_MOUSELEAVE, OnMouseLeave)
ON_MESSAGE(WM_MOUSEHOVER, OnMouseHover)

ON_WM_ERASEBKGND()

END_MESSAGE_MAP()

CSelBgBar::CSelBgBar()
{
	m_uStatus = 0;
	m_nBtnW = 0;
	m_nBtnH = 0;
	m_iSelBtn = -1;
	m_iHovBtn = -1;
	m_hBg = NULL;
	m_bTopTip = FALSE;
}
CSelBgBar::~CSelBgBar()
{

}
static BOOL _IsColorEqual(Color c1, Color c2)
{
	return (c1.GetA() == c2.GetA() &&
		c1.GetR() == c2.GetR() &&
		c1.GetG() == c2.GetG() &&
		c1.GetB() == c2.GetB());
}
void CSelBgBar::SetSelColor(Gdiplus::Color clr)
{
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	Gdiplus::Color clrs[] = { pSkinMgr->m_clrPopupBg,pSkinMgr->m_clrPopupBg1,
		pSkinMgr->m_clrPopupBg2,pSkinMgr->m_clrPopupBg3,pSkinMgr->m_clrPopupBg4 };
	int nClrs = sizeof(clrs) / sizeof(Gdiplus::Color);
	for (int i = 0; i < nClrs; i++) {
		if (_IsColorEqual(clrs[i], clr)) {
			m_iSelBtn = i;
			break;
		}
	}
}
Gdiplus::Color CSelBgBar::GetSelColor()
{
	if (m_iSelBtn >= 0 && m_iSelBtn < 5) {
		return GetColor(m_iSelBtn);
	}
	return 0;
}























































void CSelBgBar::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);

	
	
}

BOOL CSelBgBar::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	theApp.EnableWindowRoundedCorners(GetSafeHwnd(), DWMWCP_ROUND_A);

	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	m_clrBg = pSkinMgr->m_clrPopupBg;
	
	CRect rcClient;
	GetClientRect(&rcClient);
	CRect* rcts[] = { &m_rcBtn1, &m_rcBtn2, &m_rcBtn3, &m_rcBtn4, &m_rcBtn5 };
	UINT uStcs[] = { IDC_STATIC1, IDC_STATIC2,IDC_STATIC3,IDC_STATIC4,IDC_STATIC5 };
	for (int i = 0; i < sizeof(uStcs) / sizeof(UINT); i++) {
		GetDlgItem(uStcs[i])->ShowWindow(SW_HIDE);
		GetDlgItem(uStcs[i])->GetWindowRect(rcts[i]);
		ScreenToClient(rcts[i]);
		if (!m_bTopTip) {
			int top = rcClient.bottom - rcts[i]->bottom;
			int dy = top - rcts[i]->top;
			rcts[i]->OffsetRect(0, dy);
		}
	}
	












































	return TRUE;
}


void CSelBgBar::OnPaint()
{
	CPaintDC dc(this);
	CRect rcClient;
	this->GetClientRect(rcClient);

	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(&dc, rcClient.Width(), rcClient.Height());
	memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);
	
	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	pWinDC->Attach(memDC.GetSafeHdc());

	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);

	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CSkinMgr::FilleRect(g, rcClient, pSkinMgr->m_clrDlgBg, TRUE);

	
	CRect* rcts[] = { &m_rcBtn1, &m_rcBtn2, &m_rcBtn3, &m_rcBtn4, &m_rcBtn5 };
	for (int i = 0; i < sizeof(rcts) / sizeof(CRect*); i++) {
		CRect rcBtn = *rcts[i];
		int w = rcBtn.Width();
		rcBtn.bottom = rcBtn.top + w;
		Color c = GetColor(i);
		Color clrBtnBorder = (i == m_iHovBtn) ? Color(255 * 0.3f, c.GetR(), c.GetG(), c.GetB()) : pSkinMgr->m_clrDlgBg;
		if (i == m_iSelBtn) {
			clrBtnBorder = Color(255, 0, 0, 0);
		}
		
		CRect rcInner = *rcts[i];
		rcInner.DeflateRect(2, 2);

		SolidBrush br1(clrBtnBorder);
		Rect r1; r1.X = rcts[i]->left; r1.Width = rcts[i]->Width(); r1.Y = rcts[i]->top;  r1.Height = rcts[i]->Height();
		g.FillEllipse(&br1, r1);

		SolidBrush br2(c);
		Rect r2; r2.X = rcInner.left; r2.Width = rcInner.Width(); r2.Y = rcInner.top;  r2.Height = rcInner.Height();
		g.FillEllipse(&br2, r2);

	}
	

	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	memBmp.DeleteObject();
	memDC.DeleteDC();

	pWinDC->Release();
}

void CSelBgBar::OnDestroy()
{
	if (m_hBg) {
		::DeleteObject(m_hBg);
		m_hBg = NULL;
	}
	CDialogEx::OnDestroy();
}



void CSelBgBar::OnLButtonUp(UINT nFlags, CPoint point)
{
	int iSel = m_iSelBtn;
	m_iSelBtn = -1;
	CRect* rcts[] = { &m_rcBtn1, &m_rcBtn2, &m_rcBtn3, &m_rcBtn4, &m_rcBtn5 };
	for (int i = 0; i < sizeof(rcts) / sizeof(CRect*); i++) {
		if (rcts[i]->PtInRect(point) && rcts[i]->PtInRect(m_ptLBtnDown)) {
			m_iSelBtn = i;
			break;
		}
	}
	if (m_iSelBtn >= 0) {
		
		CAmdEdt_AnnotPopupWnd* pParent = (CAmdEdt_AnnotPopupWnd*)GetParent();
		if (pParent) {
			pParent->OnBgChanged(GetColor(m_iSelBtn));
		}
	}
	
	CDialogEx::OnLButtonUp(nFlags, point);
}
void CSelBgBar::OnLButtonDown(UINT nFlags, CPoint point)
{
	CDialogEx::OnLButtonDown(nFlags, point);
	m_ptLBtnDown = point;
}
void CSelBgBar::OnMouseMove(UINT nFlags, CPoint point)
{
	CDialogEx::OnMouseMove(nFlags, point);
	int iHov = m_iHovBtn;
	m_iHovBtn = -1;
	CRect* rcts[] = { &m_rcBtn1, &m_rcBtn2, &m_rcBtn3, &m_rcBtn4, &m_rcBtn5 };
	for (int i = 0; i < sizeof(rcts) / sizeof(CRect*); i++) {
		if (rcts[i]->PtInRect(point)) {
			m_iHovBtn = i;
			break;
		}
	}
	if (iHov != m_iHovBtn) {
		Invalidate(FALSE);
	}
}
LRESULT CSelBgBar::OnMouseLeave(WPARAM wParam, LPARAM lParam)
{
	return 0;
}
LRESULT CSelBgBar::OnMouseHover(WPARAM wParam, LPARAM lParam)
{
	return 0;
}

Gdiplus::Color CSelBgBar::GetColor(int iBtn)
{
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	Gdiplus::Color clrs[] = { pSkinMgr->m_clrPopupBg,pSkinMgr->m_clrPopupBg1,
		pSkinMgr->m_clrPopupBg2,pSkinMgr->m_clrPopupBg3,pSkinMgr->m_clrPopupBg4 };
	int nClrs = sizeof(clrs) / sizeof(Gdiplus::Color);
	if (iBtn >= 0 && iBtn < nClrs) {
		return clrs[iBtn];
	}
	return 0;
}

HBRUSH CSelBgBar::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
{
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	UINT uID = pWnd->GetDlgCtrlID();
	CRect rcClient;
	pWnd->GetClientRect(rcClient);
	if (nCtlColor == CTLCOLOR_STATIC) {
		pDC->FillSolidRect(rcClient, pSkinMgr->m_clrDlgBg.ToCOLORREF());
	}
	if (NULL == m_hBg) {
		m_hBg = ::CreateSolidBrush(pSkinMgr->m_clrDlgBg.ToCOLORREF());
	}

	return m_hBg;
}

LRESULT CSelBgBar::DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	LRESULT lrst = CDialog::DefWindowProc(message, wParam, lParam);
	if (!::IsWindow(m_hWnd))
		return lrst;

	if (message == WM_MOVE
		|| message == WM_PAINT
		|| message == WM_NCPAINT
		|| message == WM_NCACTIVATE
		|| message == WM_NOTIFY) {
		CDC* pWinDC = GetWindowDC();
		if (pWinDC)
			g_DrawDlgBorder(this, pWinDC);
		ReleaseDC(pWinDC);
	}
	return lrst;
}

BOOL CSelBgBar::PreTranslateMessage(MSG* pMsg)
{
	
	if (WM_SYSKEYDOWN == pMsg->message && pMsg->wParam == VK_MENU) {
		return TRUE;
	}
	





	return CDialogEx::PreTranslateMessage(pMsg);
}





static CString _MeasureTipValueText(IPDF_Annot* pAnnot, int nType)
{
	CString cs;
	if (NULL == pAnnot) {
		return cs;
	}
	int n = pAnnot->GetPointsCount();
	if (n < 2) {
		return cs;
	}
	PDSDK_FloatPoint** pts = (PDSDK_FloatPoint**)malloc(sizeof(PDSDK_FloatPoint*) * n);
	if (NULL == pts) {
		return cs;
	}
	for (int i = 0; i < n; i++) {
		pts[i] = new PDSDK_FloatPoint;
	}
	pAnnot->GetPoints(pts, n);
	float v = 0;
	if (nType == 1) {
		float dx = pts[1]->x - pts[0]->x;
		float dy = pts[1]->y - pts[0]->y;
		v = sqrtf(dx * dx + dy * dy);
	}
	else if (nType == 2) {
		for (int i = 0; i < n - 1; i++) {
			float dx = pts[i + 1]->x - pts[i]->x;
			float dy = pts[i + 1]->y - pts[i]->y;
			v += sqrtf(dx * dx + dy * dy);
		}
	}
	else if (nType == 3 && n >= 3) {
		for (int i = 0; i < n; i++) {
			int j = (i + 1) % n;
			v += pts[i]->x * pts[j]->y - pts[j]->x * pts[i]->y;
		}
		v = fabsf(v) * 0.5f;
	}
	for (int i = 0; i < n; i++) {
		delete pts[i];
	}
	free(pts);
	float cm = v * 2.54f / 72.0f;
	if (nType == 3) {
		cs.Format(L"%.2f cm\xB2", cm);
	}
	else {
		cs.Format(L"%.2f cm", cm);
	}
	return cs;
}

CAnnotPopTip::CAnnotPopTip(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, CPoint pt, CWnd* pParent)
	:CDialogEx(IDD,pParent)
{
	m_hBg = NULL;
	m_pAnnot = pAnnot;
	m_pPageView = pPageView;
	m_ptShow = pt;
	m_nMeasureType = 0;
}
CAnnotPopTip::~CAnnotPopTip()
{
	if (m_hBg) {
		::DeleteObject(m_hBg);
	}
}
BEGIN_MESSAGE_MAP(CAnnotPopTip, CDialogEx)
	

	ON_WM_PAINT()
	ON_WM_ERASEBKGND()
	ON_WM_CTLCOLOR()

END_MESSAGE_MAP()
HBRUSH CAnnotPopTip::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
{
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	UINT uID = pWnd->GetDlgCtrlID();
	CRect rcClient;
	pWnd->GetClientRect(rcClient);
	if (nCtlColor == CTLCOLOR_STATIC) {
		pDC->FillSolidRect(rcClient, pSkinMgr->m_clrPopupTipBg.ToCOLORREF());
	}
	if (nCtlColor == CTLCOLOR_DLG) {
		pDC->SetBkColor(pSkinMgr->m_clrPopupTipBg.ToCOLORREF());
		if (m_hBg) {
			::DeleteObject(m_hBg);
			m_hBg = NULL;
		}
		m_hBg = ::CreateSolidBrush(pSkinMgr->m_clrPopupTipBg.ToCOLORREF());
		return m_hBg;
	}
	if (NULL == m_hBg) {
		m_hBg = ::CreateSolidBrush(pSkinMgr->m_clrDlgBg.ToCOLORREF());
	}

	return m_hBg;
}
BOOL CAnnotPopTip::OnEraseBkgnd(CDC* pDC) {
	CRect rc;
	GetClientRect(&rc);
	pDC->FillSolidRect(&rc, CSkinMgr::Get()->m_clrPopupTipBg.ToCOLORREF());
	return TRUE;
}
void CAnnotPopTip::OnPaint()
{
	CPaintDC dc(this);
	CRect rcClient;
	this->GetClientRect(rcClient);

	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(&dc, rcClient.Width(), rcClient.Height());
	memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);
	



	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);

	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	memDC.FillSolidRect(&rcClient, pSkinMgr->m_clrPopupTipBg.ToCOLORREF());
	CSkinMgr::FilleRect(g, rcClient, pSkinMgr->m_clrPopupTipBg, TRUE);
	if (m_nMeasureType != 0) {
		
		const int nPad = 16;
		int y = 12;
		RectF rcTitle((Gdiplus::REAL)nPad, (Gdiplus::REAL)y,
			(Gdiplus::REAL)(rcClient.Width() - nPad * 2), 20.f);
		CSkinMgr::DrawText(g, m_csMeasureTitle, rcTitle, FALSE, FALSE, TRUE,
			Gdiplus::Color(255, 238, 238, 238), pSkinMgr->m_csFontMain, 10.f, Gdiplus::FontStyleBold);
		y += 24;
		CSkinMgr::DrawLine(g, Gdiplus::Color(255, 96, 96, 96), 1,
			nPad, y, rcClient.Width() - nPad, y);
		y += 9;
		for (int i = 0; i < 3; i++) {
			RectF rcRow((Gdiplus::REAL)nPad, (Gdiplus::REAL)y,
				(Gdiplus::REAL)(rcClient.Width() - nPad * 2), 18.f);
			CSkinMgr::DrawText(g, m_csMeasureRows[i], rcRow, FALSE, FALSE, TRUE,
				pSkinMgr->m_clrPopupTipText, pSkinMgr->m_csFontMain, 9.f, Gdiplus::FontStyleRegular);
			y += 18;
		}
	}
	else {
		RectF rf; rf.X = m_rcContent.left; rf.Width = m_rcContent.Width(); rf.Y = m_rcContent.top; rf.Height = m_rcContent.Height();
		CSkinMgr::DrawText(g, m_csContent, rf, FALSE, FALSE, FALSE,
			pSkinMgr->m_clrPopupTipText, pSkinMgr->m_csFontMain, 12 * 0.75f, FontStyleRegular);
	}
	


	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	memBmp.DeleteObject();
	memDC.DeleteDC();


}

BOOL CAnnotPopTip::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	theApp.EnableWindowRoundedCorners(GetSafeHwnd(), DWMWCP_ROUND_A);


	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	if (m_pAnnot) {
		m_nMeasureType = m_pAnnot->GetMeasureType();
	}
	if (m_nMeasureType != 0) {
		
		
		UINT uTitle = IDS_ANNOT_MEASURE_TITLE_DISTANCE;
		UINT uLabel = IDS_ANNOT_MEASURE_LABEL_DISTANCE;
		if (m_nMeasureType == 2) {
			uTitle = IDS_ANNOT_MEASURE_TITLE_PERIMETER;
			uLabel = IDS_ANNOT_MEASURE_LABEL_PERIMETER;
		}
		else if (m_nMeasureType == 3) {
			uTitle = IDS_ANNOT_MEASURE_TITLE_AREA;
			uLabel = IDS_ANNOT_MEASURE_LABEL_AREA;
		}
		m_csMeasureTitle = CAmdEdt_LanguageMgr::LoadString("AmindPDF", uTitle);
		CString csFmt = CAmdEdt_LanguageMgr::LoadString("AmindPDF", uLabel);
		CString csValue = _MeasureTipValueText(m_pAnnot, m_nMeasureType);
		if (csFmt.IsEmpty()) {
			csFmt = L"%s";
		}
		m_csMeasureRows[0].Format(csFmt, (LPCTSTR)csValue);
		m_csMeasureRows[1] = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_ANNOT_MEASURE_SCALE);
		m_csMeasureRows[2] = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_ANNOT_MEASURE_PRECISION);

		CClientDC dc(this);
		Gdiplus::Graphics g(dc.GetSafeHdc());
		g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
		int tw = 0, th = 0;
		int nMaxW = 0;
		CSkinMgr::MeasureText2(g, m_csMeasureTitle, pSkinMgr->m_csFontMain, 10.f,
			Gdiplus::FontStyleBold, 600, tw, th);
		nMaxW = tw;
		for (int i = 0; i < 3; i++) {
			CSkinMgr::MeasureText2(g, m_csMeasureRows[i], pSkinMgr->m_csFontMain, 9.f,
				Gdiplus::FontStyleRegular, 600, tw, th);
			if (tw > nMaxW) {
				nMaxW = tw;
			}
		}
		int w = nMaxW + 32;
		if (w < 150) {
			w = 150;
		}
		int h = 12 + 24 + 9 + 18 * 3 + 10;	
		CRect rcDlg;
		GetWindowRect(&rcDlg);
		rcDlg.right = rcDlg.left + w;
		rcDlg.bottom = rcDlg.top + h;
		int dx = m_ptShow.x - (rcDlg.left + rcDlg.Width() / 2);
		int dy = m_ptShow.y - rcDlg.top + 20;
		rcDlg.OffsetRect(dx, dy);
		MoveWindow(rcDlg);
		GetDlgItem(IDC_STATIC_CONTENT)->ShowWindow(SW_HIDE);
		return TRUE;
	}
	if (m_pAnnot) {
		m_csContent = m_pAnnot->GetContents();
		if (m_csContent.IsEmpty()) {
			return FALSE;
		}
		CRect rcArea;
		GetDlgItem(IDC_STATIC_CONTENT)->GetWindowRect(&rcArea);
		ScreenToClient(&rcArea);
		m_rcContent = rcArea;
		CClientDC dc(this);
		Gdiplus::Graphics g(dc.GetSafeHdc());
		g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);

		CRect rcDlg;
		GetWindowRect(&rcDlg);
		int w = 0; int h = 0; int nMaxWidth = 800;
		CSkinMgr::MeasureText2(g, m_csContent, pSkinMgr->m_csFontMain, 12 * 0.75f, FontStyleRegular, nMaxWidth, w, h);
		int d = w - rcArea.Width();
		rcDlg.right += d;
		m_rcContent.right += d;
		if (h > rcArea.Height()) {
			int d = h - rcArea.Height();
			
			rcDlg.bottom += d;
			m_rcContent.bottom += d;
		}
		int dx = m_ptShow.x - (rcDlg.left + rcDlg.Width() / 2);
		int dy = m_ptShow.y - rcDlg.top + 20;
		rcDlg.OffsetRect(dx, dy);
		MoveWindow(rcDlg);
	}
	GetDlgItem(IDC_STATIC_CONTENT)->ShowWindow(SW_HIDE);
	return TRUE;
}
