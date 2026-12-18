#include "pch.h"
#include "../pdfnavpanel.h"
#include "../showview.h"

#include "../framework.h"


#ifndef SHARED_HANDLERS
#include "../AmindPDF.h"
#endif

#include "../pdfview.h"
#include "../AmindPDFDoc.h"

#include "../Amd_Language.h"
#include "../Resource.h"
#include "../pdfnavpanel.h"
#include "attachmentview.h"
#include "../Common/DateTime.h"
#include "../online/online.h"
#include "../toolpane/maintoolpane_btns.h"
#include "AddDescDlg.h"
#include "../ui_style.h"
#include "../SkinMgr/SkinMgr.h"

#define MARGING_V 12
#define MARGING_H 12
#define SPACE_TITLE_DESC 8
#define SPACE_DESCS 4
#define MARGIN_ATTCHITEM_V 12

CAmdEdt_AttachmentItem::CAmdEdt_AttachmentItem(IPDF_AttachmentMgr* pMgr, int iFile)
{
	m_pAttachMgr = pMgr; 
	m_iFile = iFile;

	m_bHovering = FALSE;
	m_bCheck = FALSE;
	m_bPressed = FALSE;

	m_pFont = NULL;
	m_pTitleFont = NULL;
	m_pIcon = NULL;
	
}
CAmdEdt_AttachmentItem::~CAmdEdt_AttachmentItem()
{

}
void CAmdEdt_AttachmentItem::CalcItemHeight(CDC* pDC, int w, int& height) {
	height = MARGING_V;
	
	int h = 0;
	if (m_pIcon) {
		h = m_pIcon->GetHeight();
	}
	CFont* pOldFont = pDC->SelectObject(m_pTitleFont);
	CRect rcCalc;
	
	
	CString csTitle = m_pAttachMgr->GetName(m_iFile);
	pDC->DrawText(csTitle, &rcCalc, DT_CALCRECT | DT_WORDBREAK);
	h = max(h, rcCalc.Height());
	height += h;
	height += SPACE_TITLE_DESC;
	pDC->SelectObject(m_pFont);
	CString csSize(L"1024KBM");
	pDC->DrawText(csSize, &rcCalc, DT_CALCRECT);
	height += rcCalc.Height();
	
	height += SPACE_DESCS;
	CString csDesc = m_pAttachMgr->GetDescription(m_iFile);
	if (!csDesc.IsEmpty()) {
		CRect rcCalc2;
		pDC->DrawText(csDesc, &rcCalc2, DT_CALCRECT);
		height += rcCalc2.Height();
		height += SPACE_DESCS;
	}
	
	CString csLocation(L"Location");
	pDC->DrawText(csLocation, &rcCalc, DT_CALCRECT);
	height += rcCalc.Height();
	height += MARGING_V;

	pDC->SelectObject(pOldFont);
}
static void _FitStringByWidth(CString& cs, CDC* pDC, int width) {

	int nDotWidth = 0;
	CString csDot = L"...";
	CRect rcDot;
	pDC->DrawText(csDot, &rcDot, DT_CALCRECT);
	if (rcDot.Width() >= width) {
		return;
	}
	BOOL bFit = FALSE;
	CRect rcCalc;
	pDC->DrawText(cs, &rcCalc, DT_CALCRECT);
	while (rcCalc.Width() > (width-rcDot.Width())) {
		int nLen = cs.GetLength();
		if (nLen > 3) {
			CString csSub = cs.Left(nLen - 3);
			cs = csSub;
			pDC->DrawText(cs, &rcCalc, DT_CALCRECT);
			bFit = TRUE;
		}
		else {
			break;
		}
	}
	if (bFit) {
		cs += csDot;
	}
}
void CAmdEdt_AttachmentItem::DrawItem(CDC* pDC, int nOffsetY)
{
	CRect rcItem = m_rect;
	rcItem.OffsetRect(0, nOffsetY);
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	
	Color clrBg = pSkinMgr->m_clrNavAttachItemBg;
	if (m_bHovering) {
		clrBg = pSkinMgr->m_clrNavAttachItemBgHovering;
	}
	else if (m_bCheck) {
		clrBg = pSkinMgr->m_clrNavAttachItemBgSelected;
	}
	

	
	Graphics g(pDC->GetSafeHdc());

	rcItem.DeflateRect(4, 0);

		CSkinMgr::DrawRoundRect(g, rcItem, 8, 1, clrBg, TRUE, clrBg);

	
	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	pWinDC->Attach(pDC->GetSafeHdc());
	
	int left = rcItem.left + MARGING_H;
	int top = rcItem.top + MARGING_V;
	int x = 0;
	if (m_pIcon) {
		pWinDC->SetDIBits(m_pIcon, left, top);
		x = left + m_pIcon->GetWidth();
	}
	else {
		x = left + 24;
	}
	x += 4;

	
	CString csTitle = m_pAttachMgr->GetName(m_iFile);
	int width, height;
	CSkinMgr::MeasureText(g, csTitle, pSkinMgr->m_csFontMain,
		pSkinMgr->m_fNavAttachItemTitleFontsize, FontStyleRegular, width, height);

	int h = 0;
	if (m_pIcon) {
		h = m_pIcon->GetHeight();
	}
	h = max(h, height);
	CRect rcTitle = rcItem;
	rcTitle.top = top;
	rcTitle.left = x;
	rcTitle.bottom = rcTitle.top + h;
	
	RectF rcF;
	rcF.X = rcTitle.left;
	rcF.Y = rcTitle.top;
	rcF.Width = rcTitle.Width();
	rcF.Height = rcTitle.Height();
	CSkinMgr::DrawText(g, csTitle, rcF, FALSE, TRUE, TRUE, pSkinMgr->m_clrText61, 
		pSkinMgr->m_csFontMain, pSkinMgr->m_fNavAttachItemTitleFontsize, FontStyleRegular);
	top = rcTitle.bottom + SPACE_TITLE_DESC;

	CString csSize;
	
	int nFileSize = m_pAttachMgr->GetFileSize(m_iFile);
	int nSizeKB = nFileSize / 1024;
	nSizeKB = (nSizeKB > 0) ? nSizeKB : 0;

	int nSizeMB = nSizeKB / 1024;
	if (nSizeMB <= 0){
		csSize.Format(L"%d KB", nSizeKB);
	}
	else{
		csSize.Format(L"%d MB", nSizeMB);
	}



	CSkinMgr::MeasureText(g, csSize, pSkinMgr->m_csFontMain,
		pSkinMgr->m_fNavAttachItemTitleFontsize, FontStyleRegular, width, height);

	
	CRect rcProp = m_rect;
	rcProp.top = top;
	rcProp.bottom = top + height;
	rcProp.right -= MARGING_H;
	rcProp.left = rcProp.right - width;
	rcF.X = rcProp.left;
	rcF.Y = rcProp.top;
	rcF.Width = rcProp.Width();
	rcF.Height = rcProp.Height();
	
	CSkinMgr::DrawText(g, csSize, rcF, FALSE, TRUE, TRUE, pSkinMgr->m_clrNavAttachItemSize,
		pSkinMgr->m_csFontMain, pSkinMgr->m_fNavAttachItemSizeFontsize, FontStyleRegular);


	
	CString csTime = m_pAttachMgr->GetCreationDate(m_iFile);
	CStringA cs = _UnicodeToUtf8(csTime);
	CAmdEdt_DateTime MKAModifiedDate(cs);
	CString csDate = gGetTimeString(MKAModifiedDate, FALSE);
	
	CRect rcDate = rcItem;
	rcDate.top = top;
	rcDate.bottom = top + height;
	rcDate.right = rcProp.left - 4;
	rcDate.left = rcItem.left + MARGING_H;


	rcF.X = rcDate.left;
	rcF.Y = rcDate.top;
	rcF.Width = rcDate.Width();
	rcF.Height = rcDate.Height();
	CSkinMgr::DrawText(g, csDate, rcF, FALSE, TRUE, TRUE, pSkinMgr->m_clrNavAttachItemDate,
		pSkinMgr->m_csFontMain, pSkinMgr->m_fNavAttachItemDateFontsize, FontStyleRegular);



	top = rcDate.bottom;
	top += SPACE_DESCS;
	CString csDesc = m_pAttachMgr->GetDescription(m_iFile);
	if (!csDesc.IsEmpty()) {
		CRect rcDesc = rcItem;
		rcDesc.top = top;
		rcDesc.left = rcItem.left + MARGING_H;
		CSkinMgr::MeasureText2(g, csDesc, pSkinMgr->m_csFontMain,
			pSkinMgr->m_fNavAttachItemTitleFontsize, FontStyleRegular,
			rcItem.Width(), width, height);
		rcF.X = rcDesc.left;
		rcF.Y = rcDesc.top;
		rcF.Width = rcDesc.Width();
		rcF.Height = rcDesc.Height();
		CSkinMgr::DrawText(g, csDesc, rcF, FALSE, TRUE, TRUE, pSkinMgr->m_clrNavAttachItemDesc,
			pSkinMgr->m_csFontMain, pSkinMgr->m_fNavAttachItemDescFontsize, FontStyleRegular);


		top += height;
		top += SPACE_DESCS;
	}
	
	
	int iPage = m_pAttachMgr->GetPageLocate(m_iFile);
	if (iPage >= 0) {
		CString csN;
		csN.Format(L" %d", iPage + 1);
		CString csPage = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_NAV_ANNOTLIST_PAGE);
		csPage += csN;
		CRect rcLoc = rcItem;
		rcLoc.left += MARGING_H;
		rcLoc.right -= MARGING_H;
		rcLoc.top = top;

		
		rcF.X = rcLoc.left;
		rcF.Y = rcLoc.top;
		rcF.Width = rcLoc.Width();
		rcF.Height = rcLoc.Height();
		CSkinMgr::DrawText(g, csPage, rcF, TRUE,FALSE, TRUE, pSkinMgr->m_clrNavAttachItemDate,
			pSkinMgr->m_csFontMain, pSkinMgr->m_fNavAttachItemDateFontsize, FontStyleRegular);
	}
	


	
	pWinDC->Release();
	


}





CAmdEdt_AttachmentTitleWnd::CAmdEdt_AttachmentTitleWnd() {
	m_pCurMouseOverBtn = NULL;
	m_pCurSelBtn = NULL;
}
CAmdEdt_AttachmentTitleWnd::~CAmdEdt_AttachmentTitleWnd() {

}








BEGIN_MESSAGE_MAP(CAmdEdt_AttachmentTitleWnd, CAmdEdt_NavTitleWnd)
	ON_WM_LBUTTONUP()
	ON_WM_KEYDOWN()
	ON_WM_LBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_WM_PAINT()
	ON_WM_ERASEBKGND()
	ON_WM_MOUSELEAVE()
	ON_WM_SIZE()
	ON_WM_CREATE()

	ON_COMMAND(ID_NAV_ATTACH_ADD, OnNavAddAttach)
	ON_COMMAND(ID_NAV_ATTACH_OPEN, OnNavOpenAttach)
	ON_COMMAND(ID_NAV_ATTACH_EDITCOMMENT, OnNavEditDescription)
	ON_COMMAND(ID_NAV_ATTACH_SAVE, OnNavSaveAttach)
	ON_COMMAND(ID_NAV_ATTACH_DELET, OnNavDeleteAttach)

END_MESSAGE_MAP()

void CAmdEdt_AttachmentTitleWnd::OnNavAddAttach()
{
	if (m_pAssocWnd) {
		((CAmdEdt_NavAttachmentView*)m_pAssocWnd)->OnNavAddAttach();
	}
}
void CAmdEdt_AttachmentTitleWnd::OnNavOpenAttach()
{
	if (m_pAssocWnd) {
		((CAmdEdt_NavAttachmentView*)m_pAssocWnd)->OnNavOpenAttach();
	}
}
void CAmdEdt_AttachmentTitleWnd::OnNavEditDescription()
{
	if (m_pAssocWnd) {
		((CAmdEdt_NavAttachmentView*)m_pAssocWnd)->OnNavEditDescription();
	}
}
void CAmdEdt_AttachmentTitleWnd::OnNavSaveAttach()
{
	if (m_pAssocWnd) {
		((CAmdEdt_NavAttachmentView*)m_pAssocWnd)->OnNavSaveAttach();
	}
}
void CAmdEdt_AttachmentTitleWnd::OnNavDeleteAttach()
{
	if (m_pAssocWnd) {
		((CAmdEdt_NavAttachmentView*)m_pAssocWnd)->OnNavDeleteAttach();
	}
}

void CAmdEdt_AttachmentTitleWnd::CreatWnd(CWnd* pParent, const CString& csTitle, const CRect& rcWnd)
{

}

void CAmdEdt_AttachmentTitleWnd::OnLButtonUp(UINT nFlags, CPoint point)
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


void CAmdEdt_AttachmentTitleWnd::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	

	CWnd::OnKeyDown(nChar, nRepCnt, nFlags);
}


void CAmdEdt_AttachmentTitleWnd::OnLButtonDown(UINT nFlags, CPoint point)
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

CAmdEdt_MainToolBtn* CAmdEdt_AttachmentTitleWnd::HitTestBtns(const CPoint& point) {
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
void CAmdEdt_AttachmentTitleWnd::OnAssocViewSelectedItem(BOOL bSel)
{
	m_bAssocViewItemSelected = bSel;
	int nBtns = m_pToolGroup->GetBtnCount();
	for (int i = 0; i < nBtns; i++) {
		CAmdEdt_MainToolBtn* pBtn = (CAmdEdt_MainToolBtn*)m_pToolGroup->GetBtn(i);
		if (pBtn 
			&& pBtn->GetCmdID() != ID_NAV_ATTACH_ADD
			&& pBtn->GetCmdID() != ID_NAVPANEL_OPTION) {
			pBtn->EnableButton(bSel);
		}
	}
}
void CAmdEdt_AttachmentTitleWnd::OnMouseMove(UINT nFlags, CPoint point)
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


void CAmdEdt_AttachmentTitleWnd::OnPaint()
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
	g.SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAlias);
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
	
	int nBottom = rcClient.bottom - 1;
	GraphicsPath path;
	path.AddLine((float)rcClient.left, (float)nBottom, (float)rcClient.right, (float)nBottom);
	Pen penBorder(CSkinMgr::Get()->m_clrNavBarBorder, 1);
	g.DrawPath(&penBorder, &path);

	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	if (pOldBmp) {
		memDC.SelectObject(pOldBmp);
	}
	memBmp.DeleteObject();
	memDC.DeleteDC();
}

void CAmdEdt_AttachmentTitleWnd::CalcSize(int& width, int& height)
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
BOOL CAmdEdt_AttachmentTitleWnd::OnEraseBkgnd(CDC* pDC)
{
	
	return TRUE;
	
}
static _NavPaneTitleBtn g_NavAttachTitleBtns[] = {
	{ID_NAVPANEL_OPTION, IDS_NAVPANEL_OPTION_TIP, ICON_NAVBAR_ATTACHMENT_MENU, 0},
	{ID_NAV_ATTACH_ADD,  IDS_NAV_ATTACH_ADD_TIP, ICON_NAVBAR_ATTACHMENT_ADD, ICON_NAVBAR_ATTACHMENT_ADD_COLD},
	{ID_NAV_ATTACH_OPEN,  IDS_NAV_ATTACH_OPEN_TIP, ICON_NAVBAR_ATTACHMENT_OPEN, ICON_NAVBAR_ATTACHMENT_OPEN_COLD},
	{ID_NAV_ATTACH_EDITCOMMENT,  IDS_NAV_ATTACH_EDITCOMMENT_TIP, ICON_NAVBAR_ATTACHMENT_EDIT, ICON_NAVBAR_ATTACHMENT_EDIT_COLD},
	{ID_NAV_ATTACH_SAVE,  IDS_NAV_ATTACH_SAVE_TIP, ICON_NAVBAR_ATTACHMENT_SAVE, ICON_NAVBAR_ATTACHMENT_SAVE_COLD},
	{ID_NAV_ATTACH_DELET,  IDS_NAV_ATTACH_DELET_TIP, ICON_NAVBAR_ATTACHMENT_DELETE, ICON_NAVBAR_ATTACHMENT_DELETE_COLD}
};
int CAmdEdt_AttachmentTitleWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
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
	pSkinMgr->LoadNavAttachementViewToolbarIcons();
	
	m_pToolGroup = new CAmdEdt_MainToolGroup(this, FALSE);
	m_pToolGroup->ShowTitle(FALSE);
	int nBtns = sizeof(g_NavAttachTitleBtns) / sizeof(_NavPaneTitleBtn);
	for (int i = 0; i < nBtns; i++) {
		CString csTip;
		if (g_NavAttachTitleBtns[i].uTipID > 0) {
			csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", g_NavAttachTitleBtns[i].uTipID);
		}
		CAmdEdt_MainToolBtn* pBtn = new CAmdEdt_MainToolBtn;
		
		
		pBtn->CreateButton(L"", csTip, CRect(0, 0, 0, 0), this, this, L"", g_NavAttachTitleBtns[i].uCmdID);
		pBtn->SetBgClr(pSkinMgr->m_clrNavViewTitleWndBg);
		pBtn->SetHoveringBg(pSkinMgr->m_clrNavViewTitleBtnHovering);
		pBtn->SetSelBgClr(pSkinMgr->m_clrNavViewTitleBtnSelected);
		pBtn->SetBmps(pSkinMgr->GetNavAttachementViewToolbarIcon(g_NavAttachTitleBtns[i].uBmpID),
			pSkinMgr->GetNavAttachementViewToolbarIcon(g_NavAttachTitleBtns[i].uBmpColdID));
		pBtn->UseBkg(TRUE, TRUE);
		m_pToolGroup->AddBtn(pBtn, g_NavAttachTitleBtns[i].uCmdID);
		if (ID_NAVPANEL_OPTION == g_NavAttachTitleBtns[i].uCmdID) {
			pBtn->SetMenuID(IDR_MENU_NAVATTACHMENT);
			pBtn->m_bShowMenuInTitleBar = FALSE;
			pBtn->m_bShowMenuInMainFrame = FALSE;
		}
	}
	OnAssocViewSelectedItem(FALSE);
	return 0;
}
void CAmdEdt_AttachmentTitleWnd::OnSize(UINT nType, int cx, int cy)
{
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


IMPLEMENT_DYNCREATE(CAmdEdt_NavAttachmentView, CView)

BEGIN_MESSAGE_MAP(CAmdEdt_NavAttachmentView, CView)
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


CAmdEdt_NavAttachmentView::CAmdEdt_NavAttachmentView()
{
	m_pRightPanleView = NULL;
	m_pPDFView = NULL;
	m_pFileMgr = NULL;
	m_nOffsetY = 0;
	m_pSelItem = NULL;
	m_pHoveringItem = NULL;
	m_pFileIcon = NULL;
	m_pTitleWnd = NULL;
}
CAmdEdt_NavAttachmentView::~CAmdEdt_NavAttachmentView()
{
}

void CAmdEdt_NavAttachmentView::OnInitialUpdate()
{
	if (m_pFileMgr || NULL == m_pAmdEdtDoc || NULL == m_pAmdEdtDoc->GetPDDoc()) {
		return;
	}
	CView::OnInitialUpdate();
	
	m_pFileMgr = PDSDK_CreateAttachmentMgr(m_pAmdEdtDoc->GetPDDoc());
	int nItems = m_pFileMgr->BuildAttachmentList(TRUE);
	for (int i = 0; i < nItems; i++) {
		CAmdEdt_AttachmentItem* pItem = new CAmdEdt_AttachmentItem(m_pFileMgr, i);
		pItem->SetFont(&m_fontItemTitle, &m_fontItemDesc);
		pItem->SetIcon(m_pFileIcon);
		m_lsItems.Add(pItem);
	}
	LayoutItems();
	if (m_pTitleWnd) {
		m_pTitleWnd->OnAssocViewSelectedItem(FALSE);
	}
}
void CAmdEdt_NavAttachmentView::OnDraw(CDC* pDC)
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
	int nItems = m_lsItems.GetSize();
	for (int i = 0; i < nItems; i++) {
		CAmdEdt_AttachmentItem* pItem = m_lsItems[i];
		if (pItem) {
			pItem->DrawItem(&memDC, m_nOffsetY);
		}
	}
	








	pDC->BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	memBmp.DeleteObject();
	memDC.DeleteDC();

	
}
BOOL CAmdEdt_NavAttachmentView::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;
}
static void _GetCaptionLogFont(NONCLIENTMETRICS& ncm)
{
	float xScale = 1.f;
	float yScale = 1.f;
	theApp.GetCurDPIScale(xScale, yScale);
	float scale = min(xScale, yScale);
	memset(&ncm, 0, sizeof(NONCLIENTMETRICS));
#if(WINVER >= 0x0600)
	ncm.cbSize = sizeof(NONCLIENTMETRICS) - sizeof(ncm.iPaddedBorderWidth);
#else
	ncm.cbSize = sizeof(NONCLIENTMETRICS);
#endif 
	VERIFY(SystemParametersInfo(SPI_GETNONCLIENTMETRICS, sizeof(NONCLIENTMETRICS), &ncm, 0));
	
	
	
	

	CString csFamily = FONT_MAIN_USED;
	int acp = GetACP();
	switch (acp) {
	case 874:
		csFamily = L"Leelawadee UI";
		break;
	case 932:
		csFamily = L"Meiryo";
		break;
	case 936:
		csFamily = L"Microsoft Yahei UI";
		break;
	case 949:
		csFamily = L"Malgun Gothic";
		break;
	case 950:
		csFamily = L"Microsoft JhenHei UI";
		break;
	default:
		break;
	}
	memset(ncm.lfCaptionFont.lfFaceName, 0, sizeof(ncm.lfCaptionFont.lfFaceName));
	memcpy(ncm.lfCaptionFont.lfFaceName, (void*)(LPCWSTR)csFamily, csFamily.GetLength() * sizeof(wchar_t));

}
int CAmdEdt_NavAttachmentView::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CView::OnCreate(lpCreateStruct) == -1)
		return -1;
	m_pFileIcon = NULL;
	NONCLIENTMETRICS ncm;
	memset(&ncm, 0, sizeof(NONCLIENTMETRICS));
	_GetCaptionLogFont(ncm);
	ncm.lfCaptionFont.lfWeight = FW_NORMAL;
	ncm.lfCaptionFont.lfHeight = -16;
	m_fontItemDesc.CreateFontIndirect(&ncm.lfCaptionFont);
	ncm.lfCaptionFont.lfHeight = -14;
	m_fontItemTitle.CreateFontIndirect(&ncm.lfCaptionFont);
	return 0;
}
void CAmdEdt_NavAttachmentView::OnClose()
{
	CView::OnClose();
}
void CAmdEdt_NavAttachmentView::OnDestroy()
{
	if (m_pFileMgr) {
		m_pFileMgr->Release();
		m_pFileMgr = NULL;
	}
	if (m_fontItemDesc.GetSafeHandle()) {
		m_fontItemDesc.DeleteObject();
	}
	if (m_fontItemTitle.GetSafeHandle()) {
		m_fontItemTitle.DeleteObject();
	}
	if (m_pFileIcon) {
		m_pFileIcon->Release();
		m_pFileIcon = NULL;
	}
	CView::OnDestroy();
}

void CAmdEdt_NavAttachmentView::OnSize(UINT nType, int cx, int cy)
{
	CView::OnSize(nType, cx, cy);

	if (0 == cx || 0 == cy) {
		return;
	}



	LayoutItems();
}

CAmdEdt_AttachmentItem* CAmdEdt_NavAttachmentView::HiTestAttchItem(CPoint point)
{
	int nItems = m_lsItems.GetSize();
	for (int i = 0; i < nItems; i++) {
		CAmdEdt_AttachmentItem* pItem = m_lsItems[i];
		if (pItem) {
			CRect rc = pItem->GetRect();
			rc.OffsetRect(0, m_nOffsetY);
			if (rc.PtInRect(point)) {
				return pItem;
			}
		}
	}
	return NULL;
}
void CAmdEdt_NavAttachmentView::OnLButtonDown(UINT nFlags, CPoint point)
{
	CAmdEdt_AttachmentItem* pItem = HiTestAttchItem(point);
	if (pItem) {
		pItem->SetPressed(TRUE);
	}
	else {
		if (m_pSelItem) {
			m_pSelItem->SetCheck(FALSE);
			CRect rc = m_pSelItem->GetRect();
			m_pSelItem = NULL;
			rc.InflateRect(2, 2);
			InvalidateRect(&rc);
		}
	}
	CWnd::OnLButtonDown(nFlags, point);
}
void CAmdEdt_NavAttachmentView::OnLButtonUp(UINT nFlags, CPoint point)
{
	CRect rcInv;
	CAmdEdt_AttachmentItem* pItem = HiTestAttchItem(point);
	if (pItem && pItem->IsPressed()) {
		pItem->SetPressed(FALSE);
		if (pItem != m_pSelItem) {
			if (m_pSelItem) {
				m_pSelItem->SetCheck(FALSE);
				rcInv = m_pSelItem->GetRect();
			}
			if (pItem) {
				pItem->SetCheck(TRUE);
				m_pSelItem = pItem;
				CRect rc = pItem->GetRect();
				rcInv.UnionRect(rc, rcInv);
			}
			
			if (!rcInv.IsRectEmpty()) {
				rcInv.InflateRect(2, 2);
				rcInv.OffsetRect(0, m_nOffsetY);
				InvalidateRect(rcInv);
			}
		}
	}

	if (m_pTitleWnd) {
		m_pTitleWnd->OnAssocViewSelectedItem(m_pSelItem ? TRUE : FALSE);
	}
	CWnd::OnLButtonUp(nFlags, point);
}
void CAmdEdt_NavAttachmentView::OnMouseMove(UINT nFlags, CPoint point)
{
	CRect rcInv;
	CAmdEdt_AttachmentItem* pItem = HiTestAttchItem(point);
	if (pItem != m_pHoveringItem) {
		if (m_pHoveringItem) {
			m_pHoveringItem->SetHovering(FALSE);
			CRect rc = m_pHoveringItem->GetRect();
			rcInv.UnionRect(rc, rcInv);
			m_pHoveringItem = NULL;
		}
		if (pItem != m_pSelItem) {
			if (m_pSelItem) {
				CRect rc = m_pSelItem->GetRect();
				rcInv.UnionRect(rc, rcInv);
			}
			if (pItem) {
				pItem->SetHovering(TRUE);
				m_pHoveringItem = pItem;
				CRect rc = pItem->GetRect();
				rcInv.UnionRect(rc, rcInv);
			}
		}
		else {
			if (m_pSelItem) {
			
			
			}
		}


	}
	if (!rcInv.IsRectEmpty()) {
		rcInv.OffsetRect(0, m_nOffsetY);
		rcInv.InflateRect(2, 2);
		InvalidateRect(rcInv);
	}

	CWnd::OnMouseMove(nFlags, point);

}
void CAmdEdt_NavAttachmentView::OnRButtonDown(UINT nFlags, CPoint point)
{
	CWnd::OnRButtonDown(nFlags, point);
}
void CAmdEdt_NavAttachmentView::OnRButtonUp(UINT nFlags, CPoint point)
{
	CWnd::OnRButtonUp(nFlags, point);
}
LRESULT CAmdEdt_NavAttachmentView::OnMouseLeave(WPARAM wParam, LPARAM lParam)
{
	m_uStatus &= (~CBS_OVER);
	m_uStatus &= (~CBS_TRACKING);
	m_pHoveringItem = NULL;
	return 0;
}
LRESULT CAmdEdt_NavAttachmentView::OnMouseHover(WPARAM wParam, LPARAM lParam)
{

	CWnd::OnMouseLeave();
	return 0;
}
BOOL CAmdEdt_NavAttachmentView::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{
	int nItems = m_lsItems.GetSize();
	if (nItems > 0) {
		CRect rcClient;
		this->GetClientRect(rcClient);
		int nOffset = m_nOffsetY;
		nOffset += zDelta;

		if (zDelta < 0) {
			CRect rcTail = m_lsItems[nItems - 1]->GetRect();
			if (rcTail.bottom > rcClient.bottom) {
				int nOffset = rcClient.bottom - rcTail.bottom - MARGIN_ATTCHITEM_V;
				m_nOffsetY -= rcClient.Height();
				if (m_nOffsetY < nOffset) {
					m_nOffsetY = nOffset;
				}
				this->Invalidate();
			}
		}
		else {
			if (m_nOffsetY < 0) {
				CRect rcHeader = m_lsItems[0]->GetRect();
				m_nOffsetY += zDelta;
				if (m_nOffsetY > 0) {
					m_nOffsetY = 0;
				}
				this->Invalidate();
			}

		}


	}

	return CWnd::OnMouseWheel(nFlags, zDelta, pt);
}
void CAmdEdt_NavAttachmentView::OnFilePrint()
{
	if (m_pPDFView) {
		m_pPDFView->OnFilePrint();
	}
}
void CAmdEdt_NavAttachmentView::OnEditRedo()
{
	m_pAmdEdtDoc->GetUndo()->Redo();
}
void CAmdEdt_NavAttachmentView::OnUpdateEditRedo(CCmdUI *pCmdUI)
{

}
void CAmdEdt_NavAttachmentView::OnEditUndo()
{
	m_pAmdEdtDoc->GetUndo()->Undo();
}
void CAmdEdt_NavAttachmentView::OnUpdateEditUndo(CCmdUI *pCmdUI)
{

}

void CAmdEdt_NavAttachmentView::LayoutItems()
{
	CDC* pDC = GetDC();
	CRect rcClient;
	this->GetClientRect(&rcClient);
	int top = rcClient.top + MARGIN_ATTCHITEM_V;
	int slider_width = 12;
	int nItems = m_lsItems.GetSize();
	for (int i = 0; i < nItems; i++) {
		CAmdEdt_AttachmentItem* pItem = m_lsItems[i];
		if (pItem) {
			int w = 0, h = 0;
			pItem->CalcItemHeight(pDC, w, h);
	
			CRect rcItem(rcClient.left, top, rcClient.right, top + h);
			pItem->SetRect(rcItem);
			top = rcItem.bottom + 4;
		}
	}
	ReleaseDC(pDC);
}
void CAmdEdt_NavAttachmentView::DeleteAttatchment(int iFile)
{
	int nItems = m_lsItems.GetSize();
	if (iFile < 0 || iFile >= nItems) {
		return;
	}
	m_pFileMgr->RemoveAttachment(iFile);
	CAmdEdt_AttachmentItem* pItem = m_lsItems[iFile];
	if (pItem) {
		CRect rcItem = pItem->GetRect();
		delete pItem;
		m_lsItems.RemoveAt(iFile);
		for (int i = iFile; i < nItems - 1; i++) {
			CAmdEdt_AttachmentItem* pNext = m_lsItems[i];
			if (pNext) {
				CRect rcNext = pNext->GetRect();
				int dy = rcItem.top - rcNext.top;
				rcNext.OffsetRect(0, dy);
				pNext->SetRect(rcNext);
				pNext->Reset(m_pFileMgr, i);
			}
		}
		CRect rcClient;
		GetClientRect(&rcClient);
		rcClient.top = rcItem.top;
		InvalidateRect(&rcClient);
	}
}
void CAmdEdt_NavAttachmentView::AddAttachment()
{
	CString csFilter = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_FILEFILTER_ALL);
	CFileDialog dlgFile(TRUE, NULL, NULL, 
		OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST 
		| OFN_OVERWRITEPROMPT | OFN_ALLOWMULTISELECT, csFilter);
	if (IDOK == dlgFile.DoModal()) {
		CString strPath = dlgFile.GetPathName();
		POSITION pos = dlgFile.GetStartPosition();
		while (pos){
			CAmdEdt_DateTime creationDate;
			CAmdEdt_DateTime modDate;
			CString strFile = dlgFile.GetNextPathName(pos);
			CFileStatus fileStatus;
			CFile f;
			if (f.Open(strFile, CFile::modeRead)) {

				f.GetStatus(fileStatus);
				SYSTEMTIME timeCreation;
				SYSTEMTIME timeMod;
				fileStatus.m_ctime.GetAsSystemTime(timeCreation);
				fileStatus.m_mtime.GetAsSystemTime(timeMod);

				creationDate = timeCreation;
				modDate = timeMod;
				f.Close();
			}
			else {
				continue;
			}
			int iFile = m_pFileMgr->AddAttatchment(strFile, L"", 
				creationDate.ToPDFDateTimeString(), modDate.ToPDFDateTimeString());
			CAmdEdt_AttachmentItem* pItem = new CAmdEdt_AttachmentItem(m_pFileMgr, iFile);
			pItem->SetFont(&m_fontItemTitle, &m_fontItemDesc);
			pItem->SetIcon(m_pFileIcon);
			m_lsItems.Add(pItem);
		}
		LayoutItems();
		this->Invalidate();
	}
	
}
void CAmdEdt_NavAttachmentView::OpenAttachment()
{
	if (!m_pSelItem) {
		return;
	}
	CString csFile;
	::GetTempPath(MAX_PATH, csFile.GetBuffer(MAX_PATH));
	csFile.ReleaseBuffer();
	csFile += L"$amindpdf_\\";
	if (PathFileExists(csFile) == FALSE)
		_wmkdir(csFile);
	int r = rand();
	CString csR;
	csR.Format(L"%d", r);
	csFile += csR;
	_wmkdir(csFile);
	csFile += L"\\";
	int iFile = m_pSelItem->GetFileIndex();
	CString csName = m_pFileMgr->GetName(iFile);
	csFile += csName;
	int nSize = m_pFileMgr->GetFileSize(iFile);
	if (nSize > 0) {
		BYTE* pBuf = new BYTE[nSize];
		int n = m_pFileMgr->GetFileData(iFile, pBuf, nSize);
		CFile f;
		if (f.Open(csFile, CFile::modeCreate | CFile::modeReadWrite)) {
			f.Write(pBuf, nSize);
			f.Close();
		}

		delete[] pBuf;
	}

	CString csExt;
	int nPos = csName.ReverseFind(L'.');
	if (nPos > 0) {
		csExt = csName.Right(csName.GetLength() - nPos - 1);
	}
	if (0 == csExt.CompareNoCase(L"pdf")) {
		theApp.OpenPDF(csFile);
	}
	else {
		ShellExecuteW(NULL, L"open", csFile, NULL, NULL, SW_SHOW);
	}
	

}
void CAmdEdt_NavAttachmentView::SaveAttachment(const CString& csPath)
{
	if (!m_pSelItem) {
		return;
	}
	int iFile = m_pSelItem->GetFileIndex();
	int nSize = m_pFileMgr->GetFileSize(iFile);
	if (nSize > 0) {
		BYTE* pBuf = new BYTE[nSize];
		int n = m_pFileMgr->GetFileData(iFile, pBuf, nSize);
		CFile f;
		if (f.Open(csPath, CFile::modeCreate | CFile::modeReadWrite)) {
			f.Write(pBuf, nSize);
			f.Close();
		}

		delete[] pBuf;
	}
}

void CAmdEdt_NavAttachmentView::OnNavAddAttach()
{
	AddAttachment();
}
void CAmdEdt_NavAttachmentView::OnNavOpenAttach()
{
	OpenAttachment();
}
void CAmdEdt_NavAttachmentView::OnNavEditDescription()
{
	if (!m_pSelItem) {
		return;
	}
	CRect rcItem = m_pSelItem->GetRect();
	ClientToScreen(&rcItem);

	CAddDescDlg dlg(m_pSelItem, this);
	dlg.m_rcShow = rcItem;
	int iFile = m_pSelItem->GetFileIndex();
	dlg.m_csDesc = m_pFileMgr->GetDescription(iFile);
	if (IDOK == dlg.DoModal()) {
		if (!dlg.m_csDesc.IsEmpty()) {
			m_pFileMgr->SetDescription(iFile, dlg.m_csDesc);
			LayoutItems();
			this->Invalidate();
		}
	}
}
void CAmdEdt_NavAttachmentView::OnNavSaveAttach()
{
	if (!m_pSelItem) {
		return;
	}
	CString csFilter = L"All Files (*.*)|*.*||";

	int iFile = m_pSelItem->GetFileIndex();
	CString csName = m_pFileMgr->GetName(iFile);
	CString csExt = L"*.*";
	int nPos = csName.ReverseFind(L'.');
	if (nPos > 0) {
		csExt = csName.Right(csName.GetLength() - nPos - 1);
	}

	OPENFILENAMEW ofn;
	WCHAR szFile[MAX_PATH];

	ZeroMemory(&ofn, sizeof(ofn));
	ofn.lStructSize = sizeof(ofn);
	ofn.hwndOwner = AfxGetMainWnd()->GetSafeHwnd();
	ofn.lpstrFile = szFile;
	ofn.lpstrFile[0] = L'\0';
	ofn.nMaxFile = sizeof(szFile);
	ofn.lpstrFilter = csFilter;
	ofn.nFilterIndex = 1;
	ofn.lpstrDefExt = csExt;
	ofn.nMaxFileTitle = 0;
	ofn.lpstrInitialDir = NULL;
	wcscpy(ofn.lpstrFile, csName);
	ofn.Flags = OFN_OVERWRITEPROMPT;
	if (!GetSaveFileNameW(&ofn))
		return;
	CString csDest = szFile;
	SaveAttachment(csDest);

	CString csParam(L"/select,");
	csParam += csDest;
	ShellExecute(0, L"open", L"Explorer.exe", csParam, 0, SW_SHOW);
}
void CAmdEdt_NavAttachmentView::OnNavDeleteAttach()
{
	if (!m_pSelItem) {
		return;
	}
	int iFile = m_pSelItem->GetFileIndex();
	if (iFile >= 0) {
		DeleteAttatchment(iFile);
	}
}

void CAmdEdt_NavAttachmentView::OnShowWindow(BOOL bShow, UINT nStatus)
{
	if (bShow) {
		OnInitialUpdate();
	}
}