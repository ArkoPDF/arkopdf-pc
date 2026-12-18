#include "pch.h"
#include "../pdfnavpanel.h"
#include "../showview.h"
#include "../resource.h"
#include "../dlgs_prompt.h"
#include "../framework.h"
#include "../Plugin/plugin_ui.h"            
#include "../internalSDK/iAmdEdt_UiEntry.h" 


#ifndef SHARED_HANDLERS
#include "../AmindPDF.h"
#endif
#include "../MainFrm.h"

#include "../AmindPDFDoc.h"

#include "../Amd_Language.h"


namespace amdplugin { void RunTaskPluginForFile(CWnd* pParent, const CString& inputPath); }
#include "../Resource.h"
#include "pagethumbview.h"
#include "../pdfview.h"

#include "../online/online.h"

#include "../PasswordProtectionDlg.h"


#include "../AmdEdt_ProgresseCtrl.h"
#include "../Output_CreatePDFOutPutDlg.h"
#include "../SplitPDFDlg.h"
#include "../Utilities.h"
#include "../AmdEdt_OCRProgressDlg.h"

#include "../PPO_InsertFilesDlg.h"
#include "../PPO_InsertBlankPagesDlg.h"
#include "../PPO_ExtractPageRangeDlg.h"
#include "../PPO_ReplacePagesDlg.h"

#include "../Amd_PageViewImpl.h"
#include "../PDSDK/include/ipdf_annots.h"
#include "../internalSDK/iAmdEdt_Handlers.h"

#include "../pdfnavpanel.h"
#include "../toolpane/maintoolpane_btns.h"
#include "../ui_style.h"
#include "../widgets/scrollbar.h"
#include "../toolpane/maintoolbar.h"
#include "../toolpane/floatbars.h"      
#include "../widgets/soft_shadow.h"

#include "../SkinMgr/SkinMgr.h"
#include "../widgets/menu.h"



static void ShowSelectPagesFirstPrompt()
{
	CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PPO_SELECT_PAGES_FIRST);
	CString csTitle;
	CAmdEdt_PromptDlg dlg(csTitle, csTip, NULL);
	dlg.DoModal();
}


static double gZoomFactors[9] = { 0.0312f, 0.0625f, 0.125f, 0.1800f, 0.2500f, 0.3333f, 0.396f, 0.5f, 0.6667f };


static void _GetSelRangeNodeFromString(const CString& csRange, CUIntArray& arrStarts, CUIntArray& arrCounts) {
	int nPos = csRange.Find(L',');
	int nStart = -1;
	while (nPos > 0) {
		CString csSub = csRange.Mid(nStart + 1, nPos - nStart - 1);
		nStart = nPos;

		int nSep = csSub.Find(L'-');
		if (nSep > 0) {
			int iStart = _wtoi(csSub.Left(nSep));
			int iEnd = _wtoi(csSub.Right(csSub.GetLength() - nSep - 1));
			int nCount = iEnd - iStart + 1;
			arrStarts.Add(iStart - 1);
			arrCounts.Add(nCount);
		}
		else {
			int iStart = _wtoi(csSub);
			arrStarts.Add(iStart - 1);
			arrCounts.Add(1);
		}
		if (nStart + 1 >= csRange.GetLength()) {

			break;
		}
		else {
			nPos = csRange.Find(L',', nStart + 1);
		}

	}
}





CAmdEdt_PagesTitleWnd::CAmdEdt_PagesTitleWnd() {
	m_pCurMouseOverBtn = NULL;
	m_pCurSelBtn = NULL;
}
CAmdEdt_PagesTitleWnd::~CAmdEdt_PagesTitleWnd() {
	if(m_TipCtrl.GetSafeHwnd())m_TipCtrl.DestroyWindow();
}
BEGIN_MESSAGE_MAP(CAmdEdt_PagesTitleWnd, CAmdEdt_NavTitleWnd)
	ON_WM_LBUTTONUP()
	ON_WM_KEYDOWN()
	ON_WM_LBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_WM_PAINT()
	ON_WM_ERASEBKGND()
	ON_WM_MOUSELEAVE()
	ON_WM_CREATE()
	ON_WM_SIZE()
	ON_MESSAGE(WM_IDLEUPDATECMDUI, OnIdleUpdateCmdUI)
	ON_COMMAND(ID_INSERTPAGE_BLANKPAGE, OnInsertpageBlankpage)
	ON_COMMAND(ID_INSERTPAGE_FROMPDF, OnInsertpageFrompdf)
	ON_COMMAND(ID_INSERTPAGE_FROMIMAGE, OnInsertpageFromimage)
	ON_COMMAND(ID_EDITPAGETHUMBN_REPLACEPAGE, OnEditpagethumbnReplacepage)
	ON_COMMAND(ID_EDITPAGETHUMBN_EXTRACTPAGE, OnEditpagethumbnExtractpage)
	ON_COMMAND(ID_EDITPAGETHUMBN_DELETEPAGE, OnEditpagethumbnDeletepage)
	ON_COMMAND(ID_EDITPAGETHUMBN_ROTATEPAGE, OnEditpagethumbnRotatepage)
	ON_COMMAND(ID_EDITPAGETHUMBN_ENLARGEPAGETHUMBNAILS, OnEditpagethumbnEnlargepagethumbnails)
	ON_COMMAND(ID_EDITPAGETHUMBN_REDUCEPAGETHUMBNAILS, OnEditpagethumbnReducepagethumbnails)

	ON_COMMAND(ID_ROTATE_LEFT_THUMB, OnEditpagethumbnRotatepage)
	ON_COMMAND(ID_ROTATE_RIGHT_THUMB, OnEditpagethumbnRotatepageRight)
	
END_MESSAGE_MAP()

void CAmdEdt_PagesTitleWnd::CreatWnd(CWnd* pParent, const CString& csTitle, const CRect& rcWnd)
{

}

LRESULT CAmdEdt_PagesTitleWnd::OnIdleUpdateCmdUI(WPARAM wParam, LPARAM)
{
	




































	return 1L;

}
void CAmdEdt_PagesTitleWnd::OnLButtonUp(UINT nFlags, CPoint point)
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


void CAmdEdt_PagesTitleWnd::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	

	CWnd::OnKeyDown(nChar, nRepCnt, nFlags);
}


void CAmdEdt_PagesTitleWnd::OnLButtonDown(UINT nFlags, CPoint point)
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

CAmdEdt_MainToolBtn* CAmdEdt_PagesTitleWnd::HitTestBtns(const CPoint& point) {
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
void CAmdEdt_PagesTitleWnd::OnAssocViewSelectedItem(BOOL bSel)
{
	m_bAssocViewItemSelected = bSel;

	UINT arrIDs[] = { ID_EDITPAGETHUMBN_DELETEPAGE,
	ID_ROTATE_RIGHT_THUMB,
	ID_ROTATE_LEFT_THUMB };
	int nBtns = m_pToolGroup->GetBtnCount();
	for (int i = 0; i < nBtns; i++) {
		CAmdEdt_MainToolBtn* pBtn = (CAmdEdt_MainToolBtn*)m_pToolGroup->GetBtn(i);
		if (pBtn) {
			int nIDs = sizeof(arrIDs) / sizeof(UINT);
			for (int j = 0; j < nIDs; j++) {
				if (pBtn->GetCmdID() == arrIDs[j]) {
					pBtn->EnableButton(bSel);
				}
			}
			
		}
	}
}
void CAmdEdt_PagesTitleWnd::OnUpdateBtns(int iSelItem, int nPageCount)
{
	BOOL bEnable = iSelItem >= 0;
	UINT arrIDs[] = { ID_EDITPAGETHUMBN_DELETEPAGE,
	ID_ROTATE_RIGHT_THUMB,
	ID_ROTATE_LEFT_THUMB };
	int nBtns = m_pToolGroup->GetBtnCount();
	for (int i = 0; i < nBtns; i++) {
		CAmdEdt_MainToolBtn* pBtn = (CAmdEdt_MainToolBtn*)m_pToolGroup->GetBtn(i);
		if (pBtn) {
			int nIDs = sizeof(arrIDs) / sizeof(UINT);
			for (int j = 0; j < nIDs; j++) {
				if (pBtn->GetCmdID() == arrIDs[j]) {
					if (pBtn->GetCmdID() == ID_EDITPAGETHUMBN_DELETEPAGE) {
						if (nPageCount == 1) {
							bEnable = FALSE;
						}
					}
					pBtn->EnableButton(bEnable);
				}
			}
		}
	}
}
void CAmdEdt_PagesTitleWnd::OnMouseMove(UINT nFlags, CPoint point)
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


void CAmdEdt_PagesTitleWnd::OnPaint()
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

void CAmdEdt_PagesTitleWnd::CalcSize(int& width, int& height)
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

		
		int nBtns = m_pToolGroup->GetBtnCount();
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
BOOL CAmdEdt_PagesTitleWnd::OnEraseBkgnd(CDC* pDC)
{
	
	return TRUE;
	
}


static _NavPaneTitleBtn g_NavThumbTitleBtns[] = {
	{ID_NAVPANEL_OPTION, IDS_NAVPANEL_OPTION_TIP, ICON_NAVBAR_THUMBNAIL_MENU, 0},
	{ID_EDITPAGETHUMBN_ENLARGEPAGETHUMBNAILS,  IDS_ENLARGEPAGETHUMBNAILS_TIP, ICON_NAVBAR_THUMBNAIL_ZOOMIN, ICON_NAVBAR_THUMBNAIL_ZOOMIN_COLD},
	{ID_EDITPAGETHUMBN_REDUCEPAGETHUMBNAILS,  IDS_REDUCEPAGETHUMBNAILS_TIP, ICON_NAVBAR_THUMBNAIL_ZOOMOUT, ICON_NAVBAR_THUMBNAIL_ZOOMOUT_COLD},
	{ID_ROTATE_LEFT_THUMB,  IDS_ROTATE_LEFT_THUMB,ICON_NAVBAR_THUMBNAIL_ROTATE_LEFT, ICON_NAVBAR_THUMBNAIL_ROTATE_LEFT_COLD},
	{ID_ROTATE_RIGHT_THUMB,  IDS_ROTATE_RIGHT_THUMB, ICON_NAVBAR_THUMBNAIL_ROTATE_RIGHT, ICON_NAVBAR_THUMBNAIL_ROTATE_RIGHT_COLD},
	{ID_EDITPAGETHUMBN_DELETEPAGE,  IDS_EDITPAGETHUMBN_DELETEPAGE_TIP, ICON_NAVBAR_THUMBNAIL_DELETE, ICON_NAVBAR_THUMBNAIL_DELETE_COLD}
};

int CAmdEdt_PagesTitleWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;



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
	pSkinMgr->LoadNavThumbViewToolbarIcons();

	m_pToolGroup = new CAmdEdt_MainToolGroup(this, FALSE);
	m_pToolGroup->ShowTitle(FALSE);
	int nBtns = sizeof(g_NavThumbTitleBtns) / sizeof(_NavPaneTitleBtn);
	for (int i = 0; i < nBtns; i++) {
		CString csTip;
		if (g_NavThumbTitleBtns[i].uTipID > 0) {
			csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", g_NavThumbTitleBtns[i].uTipID);
		}
		CAmdEdt_MainToolBtn* pBtn = new CAmdEdt_MainToolBtn;
		
		
		pBtn->CreateButton(L"", csTip, CRect(0, 0, 0, 0), this, this, L"", g_NavThumbTitleBtns[i].uCmdID);
		pBtn->SetBgClr(pSkinMgr->m_clrNavViewTitleWndBg);
		pBtn->SetHoveringBg(pSkinMgr->m_clrNavViewTitleBtnHovering);
		pBtn->SetSelBgClr(pSkinMgr->m_clrNavViewTitleBtnSelected);
		pBtn->SetBmps(pSkinMgr->GetNavThumbViewToolbarIcon(g_NavThumbTitleBtns[i].uBmpID),
			pSkinMgr->GetNavThumbViewToolbarIcon(g_NavThumbTitleBtns[i].uBmpColdID));

		pBtn->UseBkg(TRUE, TRUE);
		m_pToolGroup->AddBtn(pBtn, g_NavThumbTitleBtns[i].uCmdID);
		if (ID_NAVPANEL_OPTION == g_NavThumbTitleBtns[i].uCmdID) {
			pBtn->SetMenuID(IDR_MENU_EDITPAGETHUMBAILS);
			pBtn->m_bShowMenuInTitleBar = FALSE;
			pBtn->m_bShowMenuInMainFrame = FALSE;
		}
	}

	return 0;
}

void CAmdEdt_PagesTitleWnd::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);

	if (0 >= cx || 0 >= cy) {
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


void CAmdEdt_PagesTitleWnd::OnInsertpageBlankpage()
{
	if (m_pAssocWnd) {
		CAmdEdt_NavPageThumbnView* pView = (CAmdEdt_NavPageThumbnView*)m_pAssocWnd;
		pView->OnInsertpageBlankpage();
	}
}
void CAmdEdt_PagesTitleWnd::OnInsertpageFrompdf()
{
	if (m_pAssocWnd) {
		CAmdEdt_NavPageThumbnView* pView = (CAmdEdt_NavPageThumbnView*)m_pAssocWnd;
		pView->OnInsertpageFrompdf();
	}
}
void CAmdEdt_PagesTitleWnd::OnInsertpageFromimage()
{
	if (m_pAssocWnd) {
		CAmdEdt_NavPageThumbnView* pView = (CAmdEdt_NavPageThumbnView*)m_pAssocWnd;
		pView->OnInsertpageFromimage();
	}
}
void CAmdEdt_PagesTitleWnd::OnEditpagethumbnReplacepage()
{
	if (m_pAssocWnd) {
		CAmdEdt_NavPageThumbnView* pView = (CAmdEdt_NavPageThumbnView*)m_pAssocWnd;
		pView->OnEditpagethumbnReplacepage();
	}
}
void CAmdEdt_PagesTitleWnd::OnEditpagethumbnExtractpage()
{
	if (m_pAssocWnd) {
		CAmdEdt_NavPageThumbnView* pView = (CAmdEdt_NavPageThumbnView*)m_pAssocWnd;
		pView->OnEditpagethumbnExtractpage();
	}
}
void CAmdEdt_PagesTitleWnd::OnEditpagethumbnDeletepage()
{
	if (m_pAssocWnd) {
		CAmdEdt_NavPageThumbnView* pView = (CAmdEdt_NavPageThumbnView*)m_pAssocWnd;
		pView->OnEditpagethumbnDeletepage();
	}
}
void CAmdEdt_PagesTitleWnd::OnEditpagethumbnRotatepage()
{
	if (m_pAssocWnd) {
		CAmdEdt_NavPageThumbnView* pView = (CAmdEdt_NavPageThumbnView*)m_pAssocWnd;
		pView->OnEditpagethumbnRotatepage();
	}
}
void CAmdEdt_PagesTitleWnd::OnEditpagethumbnRotatepageRight()
{
	if (m_pAssocWnd) {
		CAmdEdt_NavPageThumbnView* pView = (CAmdEdt_NavPageThumbnView*)m_pAssocWnd;
		pView->OnEditpagethumbnRotatepageRight();
	}
	
}
void CAmdEdt_PagesTitleWnd::OnEditpagethumbnEnlargepagethumbnails()
{
	if (m_pAssocWnd) {
		CAmdEdt_NavPageThumbnView* pView = (CAmdEdt_NavPageThumbnView*)m_pAssocWnd;
		pView->OnEditpagethumbnEnlargepagethumbnails();
	}
}
void CAmdEdt_PagesTitleWnd::OnEditpagethumbnReducepagethumbnails()
{
	if (m_pAssocWnd) {
		CAmdEdt_NavPageThumbnView* pView = (CAmdEdt_NavPageThumbnView*)m_pAssocWnd;
		pView->OnEditpagethumbnReducepagethumbnails();
	}
}










IMPLEMENT_DYNCREATE(CAmdEdt_NavPageThumbnView, CView)

BEGIN_MESSAGE_MAP(CAmdEdt_NavPageThumbnView, CView)
	ON_WM_CREATE()
	ON_WM_CLOSE()
	ON_WM_DESTROY()
	ON_WM_SIZE()
	ON_WM_LBUTTONUP()
	ON_WM_LBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_WM_RBUTTONDOWN()
	ON_WM_RBUTTONUP()
	ON_WM_MOUSEWHEEL()
	ON_WM_TIMER()
	ON_WM_VSCROLL()
	ON_WM_HSCROLL()
	ON_WM_ERASEBKGND()
	ON_WM_KEYDOWN()
	ON_WM_DRAWITEM()
	
	ON_MESSAGE(WM_IDLEUPDATECMDUI, OnIdleUpdateCmdUI)
	ON_MESSAGE(WM_MOUSELEAVE, OnMouseLeave)
	ON_MESSAGE(WM_MOUSEHOVER, OnMouseHover)
	ON_COMMAND(ID_INSERTPAGE_BLANKPAGE, &CAmdEdt_NavPageThumbnView::OnInsertpageBlankpage)
	ON_COMMAND(ID_INSERTPAGE_FROMPDF, &CAmdEdt_NavPageThumbnView::OnInsertpageFrompdf)
	ON_COMMAND(ID_INSERTPAGE_FROMIMAGE, &CAmdEdt_NavPageThumbnView::OnInsertpageFromimage)
	ON_COMMAND(ID_EDITPAGETHUMBN_REPLACEPAGE, &CAmdEdt_NavPageThumbnView::OnEditpagethumbnReplacepage)
	ON_COMMAND(ID_EDITPAGETHUMBN_EXTRACTPAGE, &CAmdEdt_NavPageThumbnView::OnEditpagethumbnExtractpage)
	ON_COMMAND(ID_EDITPAGETHUMBN_DELETEPAGE, &CAmdEdt_NavPageThumbnView::OnEditpagethumbnDeletepage)
	ON_COMMAND(ID_EDITPAGETHUMBN_ROTATEPAGE, &CAmdEdt_NavPageThumbnView::OnEditpagethumbnRotatepage)
	ON_COMMAND(ID_EDITPAGETHUMBN_ENLARGEPAGETHUMBNAILS, &CAmdEdt_NavPageThumbnView::OnEditpagethumbnEnlargepagethumbnails)
	ON_COMMAND(ID_EDITPAGETHUMBN_REDUCEPAGETHUMBNAILS, &CAmdEdt_NavPageThumbnView::OnEditpagethumbnReducepagethumbnails)

	
	ON_COMMAND(ID_MBTN_PAGES_BLANKPAGE, &CAmdEdt_NavPageThumbnView::OnInsertpageBlankpage)
	ON_COMMAND(ID_MBTN_PAGES_INSERT, &CAmdEdt_NavPageThumbnView::OnInsertpageFrompdf)
	
	ON_COMMAND(ID_MBTN_PAGES_REPLACE, &CAmdEdt_NavPageThumbnView::OnEditpagethumbnReplacepage)
	ON_COMMAND(ID_MBTN_PAGES_EXTRACT, &CAmdEdt_NavPageThumbnView::OnEditpagethumbnExtractpage)
	ON_COMMAND(ID_MBTN_PAGES_SPLIT, &CAmdEdt_NavPageThumbnView::OnEditpagethumbnSplitDoc)
	
	ON_COMMAND(ID_MBTN_PAEGS_ROTATELEFT, &CAmdEdt_NavPageThumbnView::RotateLeft)
	ON_COMMAND(ID_MBTN_PAGES_ROTATE, &CAmdEdt_NavPageThumbnView::RotateRight)
	ON_COMMAND(ID_MBTN_PAGES_DELETE, &CAmdEdt_NavPageThumbnView::OnEditpagethumbnDeletepage)

	ON_COMMAND(ID_EDIT_UNDO, &CAmdEdt_NavPageThumbnView::OnEditUndo)
	ON_UPDATE_COMMAND_UI(ID_EDIT_UNDO, &CAmdEdt_NavPageThumbnView::OnUpdateEditUndo)
	ON_COMMAND(ID_EDIT_REDO, &CAmdEdt_NavPageThumbnView::OnEditRedo)
	ON_UPDATE_COMMAND_UI(ID_EDIT_REDO, &CAmdEdt_NavPageThumbnView::OnUpdateEditRedo)

	ON_WM_SHOWWINDOW()
	ON_COMMAND(ID_FILE_PRINT, OnFilePrint)

END_MESSAGE_MAP()


CAmdEdt_NavPageThumbnView::CAmdEdt_NavPageThumbnView()
{
	m_pAmdEdtDoc = NULL;
	m_uStatus = 0;
	m_pRightPanleView = NULL;

	m_nScrollStep_X = 10;
	m_nScrollStep_Y = 10;

	m_pViewer = NULL;
	m_pRenderEventHandler = NULL;

	m_iCurInsertAfter = -1;
	m_nDragMode = -1;

	m_pPDFView = NULL;
	m_pCurSelPage = NULL;

	m_bPagesEditingMode = FALSE;
	m_iCurInsertAt = 0;
	m_iCurScale = 0;
	m_bProgressiveRendering = FALSE;
	m_pTitleWnd = NULL;

	m_pVScrollBar = NULL;
	m_pHScrollBar = NULL;
	m_pMainToolBar = NULL;
}
CAmdEdt_NavPageThumbnView::~CAmdEdt_NavPageThumbnView()
{
}
CThumbnPageView* CAmdEdt_NavPageThumbnView::GetPageView(int iPage)
{
	int nPages = m_arrPageViews.GetSize();
	if (iPage >= 0 && iPage < nPages) {
		return m_arrPageViews[iPage];
	}
	return NULL;
}
int CAmdEdt_NavPageThumbnView::GetPageViewIndex(CThumbnPageView* pView)
{
	int nPages = m_arrPageViews.GetSize();
	for (int i = 0; i < nPages; i++) {
		if (pView == m_arrPageViews[i]) {
			return i;
		}
	}
	return -1;
}
void CAmdEdt_NavPageThumbnView::GetPageCTM(int iPage, IPDF_Matrix* pCTM, int nRoatate) {
	PDSDK_Rect rc = m_pViewer->GetPageRectInCanvas(iPage);
	CThumbnPageView* pPageView = this->GetPageView(iPage);
	if (pPageView) {
		IPDF_Page* pSDKPage = pPageView->GetPDPage();
		if (pSDKPage) {
			pSDKPage->GetDisplayMatrix(pCTM, rc.left, rc.top, rc.right - rc.left, rc.bottom - rc.top, nRoatate);
		}
	}
}
void CAmdEdt_NavPageThumbnView::GetPageRect(CThumbnPageView* pView, CRect& rect, BOOL bIncludMargin) {
	int i = GetPageViewIndex(pView);
	PDSDK_Rect rc;
	if (bIncludMargin) {
		rc = m_pViewer->GetPageFullRectInCanvas(i);
	}
	else {
		rc = m_pViewer->GetPageRectInCanvas(i);
	}
	CRect rcPage(rc.left, rc.top, rc.right, rc.bottom);
	rect = rcPage;
}
CThumbnPageView* CAmdEdt_NavPageThumbnView::GetPageView(const CPoint& point, int& iPage)
{
	int nPages = m_arrPageViews.GetSize();
	for (int i = 0; i < nPages; i++) {
		CThumbnPageView* pView = m_arrPageViews[i];
		if (pView) {
			CRect rcPage;
			pView->GetPageRect(rcPage, FALSE);
			if (rcPage.PtInRect(point)) {
				iPage = i;
				return pView;
			}
		}
	}
	return NULL;
}
void CAmdEdt_NavPageThumbnView::SetScrolls() {
	if (NULL == m_pViewer)
		return;
	CRect rect;
	GetClientRect(&rect);
	unsigned long nCanvasWidth = 0;
	unsigned long nCanvasHeight = 0;
	m_pViewer->GetScrollMaxRange(&nCanvasWidth, &nCanvasHeight);

	SCROLLINFO scrollinfo;
	scrollinfo.cbSize = sizeof(SCROLLINFO);
	if (rect.Width() >= nCanvasWidth)
	{
		









		if (m_pHScrollBar) {
			delete m_pHScrollBar;
			m_pHScrollBar = NULL;
		}
	}
	else
	{
		









		CRect rcScroll;
		if (!m_pHScrollBar) {
			m_pHScrollBar = new CAmdEdt_ScrollBar(this, SB_HORZ);

		}
		CRect rcClient;
		GetClientRect(rcClient);
		rcScroll = rcClient;
		rcScroll.top = rcScroll.bottom - 12;
		
		if (m_pVScrollBar) {
			CRect rcV = m_pVScrollBar->GetRect();
			rcScroll.right -= rcV.Width()-1;
		}
		m_pHScrollBar->SetRect(rcScroll);

		m_pHScrollBar->SetScrollInfo(0, nCanvasWidth, rect.right + 1);
		m_pHScrollBar->SetScrollPos(m_pViewer->GetCurScrollPosX());
		InvalidateRect(&rcScroll);
	}
	if (rect.Height() >= nCanvasHeight)
	{
		
		









		if (m_pVScrollBar) {
			CRect rcV = m_pVScrollBar->GetRect();
			delete m_pVScrollBar;
			m_pVScrollBar = NULL;

			if (m_pHScrollBar) {
				CRect rvH = m_pHScrollBar->GetRect();
				rvH.right += rcV.Width()+1;
				m_pHScrollBar->SetRect(rvH);
			}
		}

	}
	else
	{
		












		CRect rcScroll;
		if (!m_pVScrollBar) {
			m_pVScrollBar = new CAmdEdt_ScrollBar(this, SB_VERT);
			
		}
		CRect rcClient;
		GetClientRect(rcClient);
		rcScroll = rcClient;
		rcScroll.left = rcScroll.right - 12;
		m_pVScrollBar->SetRect(rcScroll);
		m_pVScrollBar->SetScrollInfo(0, nCanvasHeight, rect.bottom + 1);
		m_pVScrollBar->SetScrollPos(m_pViewer->GetCurScrollPosY());
		if (m_pHScrollBar) {
			CRect rcH = m_pHScrollBar->GetRect();
			rcH.right -= rcScroll.Width() - 1;
			m_pHScrollBar->SetRect(rcH);
			InvalidateRect(&rcH);
		}
		InvalidateRect(&rcScroll);
	}

	double dbScale = m_pViewer->GetZoomFactor();
	m_nScrollStep_X = (int)((rect.Width() / 20)*dbScale);
	m_nScrollStep_Y = (int)((rect.Height() / 20)*dbScale);

	m_pViewer->SetRedrawFlag();

	
	
}
int CAmdEdt_NavPageThumbnView::AdjustDragMode()
{
	if (m_ptLBtnDown.x == 0 && m_ptLBtnDown.y == 0) {
		return -1;
	}

	
	int iPage = -1;
	CThumbnPageView* pHitPage = GetPageView(m_ptLBtnDown, iPage);
	if (NULL == pHitPage) {
		return DRAGMODE_SELPAGE;
	}
	
	return -1;
}
int CAmdEdt_NavPageThumbnView::GetInsertAfterPage(const CPoint& point)
{
	int nCols = m_pViewer->GetColCount();
	if (0 == nCols) {
		return -2;
	}
	m_rcLastInsertAfter = m_rcCurInsertAfter;
	











	m_rcCurInsertAfter.SetRectEmpty();
	CRect rcPos;
	BOOL bStart = FALSE;
	int iInsertAfter = -2;
	GetSelPages();
	int nSels = m_arrSelPages.GetSize();
	int nPages = m_arrPageViews.GetSize();
	for (int i = 0; i < nPages; i++) {
		if (nSels > 0) {
			BOOL bIgnor = FALSE;
			for (int j = 0; j < nSels; j++) {
				int iSel = m_arrSelPages[j];
				if (iSel == i) {
					bIgnor = TRUE;
					break;
				}
			}
			if (bIgnor) {
				continue;
			}
		}
		CThumbnPageView* pPageView = m_arrPageViews[i];
		if (pPageView) {
			if (pPageView->IsVisible()) {
				if (!bStart) {
					bStart = TRUE;
				}
			}
			else {
				if (bStart) {
					break;
				}
			}
			if (bStart) {
				CRect rc;
				pPageView->GetPageRect(rc, TRUE);
				if (rc.PtInRect(point)) {
					int xMid = rc.left + rc.Width() / 2;
					int yMid = rc.top + rc.Height() / 2;
					
					if (1 == nCols) {
						if (point.y > yMid) {
							iInsertAfter = i;
							rcPos = rc;
							rcPos.top = rcPos.bottom - 4;

						}
						else {
							iInsertAfter = i - 1;
							if (iInsertAfter < 0) {
								rcPos = rc;
								rcPos.top = rc.top - 4;
								rcPos.bottom = rcPos.top + 4;
							}
							else {
								rcPos.top = rcPos.bottom - 4;
							}

						}
					}
					else {
						if (point.x > xMid) {
							iInsertAfter = i;
							rcPos = rc;
							rcPos.left = rc.right - 4;
						}
						else {
							iInsertAfter = i - 1;
							if (iInsertAfter < 0) {
								rcPos = rc;
								rcPos.left = rc.left - 4;
								rcPos.right = rcPos.left + 4;
							}
							else {
								rcPos.left = rcPos.right - 4;
							}
						}

					}
					m_rcCurInsertAfter = rcPos;
					return iInsertAfter;
				}
				rcPos = rc;
			}
			
		}
	}
	
	return -2;
}
int CAmdEdt_NavPageThumbnView::GetSelPages()
{
	if (m_rcSel.IsRectEmpty()) {
		return 0;
	}
	m_arrSelPages.RemoveAll();

	int xOffset = m_pViewer->GetCurScrollPosX();
	int yOffset = m_pViewer->GetCurScrollPosY();
	BOOL bStart = FALSE;
	int nPages = m_arrPageViews.GetSize();
	for (int i = 0; i < nPages; i++) {
		CThumbnPageView* pPageView = m_arrPageViews[i];
		if (pPageView) {
			if (pPageView->IsVisible()) {
				if (!bStart) {
					bStart = TRUE;
				}
			}
			else {
				if (bStart) {
					break;
				}
			}
			CRect rc;
			pPageView->GetPageRect(rc, FALSE);

			CRect rcSel = m_rcSel;
			rcSel.OffsetRect(-xOffset, -yOffset);
			CRect rcInter;
			rcInter.IntersectRect(rc, rcSel);
			if (!rcInter.IsRectEmpty()) {
				m_arrSelPages.Add(i);
				
			}
		}
		else {
			
		}
	}
	return m_arrSelPages.GetSize();
}
void CAmdEdt_NavPageThumbnView::GetSelRangeString()
{
	m_csSelRange = L"";
	int nSels = m_arrSelPages.GetSize();
	if (0 == nSels) {
		if (m_pCurSelPage) {
			int iPage = GetPageViewIndex(m_pCurSelPage);
			CString cs;
			cs.Format(L"%d,", iPage + 1);
			m_csSelRange += cs;
		}
		return;
	}

	
	CUIntArray arrSels;
	for (int i = 0; i < nSels; i++) {
		int iPage = m_arrSelPages[i];
		if (0 == i) {
			arrSels.Add(iPage);
			continue;
		}

		BOOL bExist = FALSE;
		int nSort = arrSels.GetSize();
		int iInsert = -1;
		for (int j = nSort - 1; j >= 0; j--) {
			int iSort = arrSels.GetAt(j);
			if (iSort == iPage) {
				bExist = TRUE;
				break;
			}
			if (iPage < iSort) {
				if (j == 0) {
					iInsert = 0;
				}
				else {
					continue;
				}
			}
			else if (iPage > iSort) {
				if (j == nSort - 1) {
					iInsert = -1;
				}
				else {
					iInsert = j + 1;
				}
				
				break;
			}
		}

		if (bExist) {
			continue;
		}
		else {
			if (iInsert == -1) {
				arrSels.Add(iPage);
			}
			else {
				arrSels.InsertAt(iInsert, iPage);
			}
		}
	}

	nSels = arrSels.GetSize();
	int iRangeStart = -1;

	int iLast = -1;
	for (int i = 0; i < nSels; i++) {
		int iPage = arrSels[i];
		if (0 == i) {
			iRangeStart = iPage;
			iLast = iPage;
			if (nSels == 1) {
				CString cs;
				cs.Format(L"%d,", iPage + 1);
				m_csSelRange += cs;
			}
			continue;
		}
		else if (nSels - 1 == i) {
			if (iPage == (iLast + 1)) {
				if (iRangeStart == iPage) {
					CString cs;
					cs.Format(L"%d,", iPage+1);
					m_csSelRange += cs;
				}
				else {
					CString cs;
					cs.Format(L"%d-%d,", iRangeStart+1, iPage+1);
					m_csSelRange += cs;
				}
			}
			else {
				if (iRangeStart == iLast) {
					CString cs;
					cs.Format(L"%d,", iLast+1);
					m_csSelRange += cs;
				}
				else {
					CString cs;
					cs.Format(L"%d-%d,", iRangeStart+1, iLast+1);
					m_csSelRange += cs;
				}

				CString cs;
				cs.Format(L"%d,", iPage+1);
				m_csSelRange += cs;
			}
			break;
		}

		if (iPage == (iLast + 1)) {
			iLast = iPage;
			continue;
		}
		else {
			if (iRangeStart == iLast) {
				CString cs;
				cs.Format(L"%d,", iLast+1);
				m_csSelRange += cs;
				iRangeStart = iLast = iPage;
			}
			else {
				CString cs;
				cs.Format(L"%d-%d,", iRangeStart+1, iLast+1);
				m_csSelRange += cs;
				iRangeStart = iLast = iPage;
			}
		}
	}
}

BOOL CAmdEdt_NavPageThumbnView::PtInSels(const CPoint& point)
{
	int nPages = m_arrPageViews.GetSize();
	int nSels = m_arrSelPages.GetSize();
	for (int i = 0; i < nSels; i++) {
		int iSel = m_arrSelPages[i];
		if (iSel >= 0 && iSel < nPages) {
			CThumbnPageView* pView = m_arrPageViews[iSel];
			if (pView) {
				CRect rc;
				pView->GetPageRect(rc, TRUE);
				if (rc.PtInRect(point)) {
					return TRUE;
				}
			}
		}
	}
	return FALSE;
}
void CAmdEdt_NavPageThumbnView::ClearSels()
{
	CRect rcSelAll;
	int nPages = m_arrPageViews.GetSize();
	int nSels = m_arrSelPages.GetSize();
	for (int i = 0; i < nSels; i++) {
		int iSel = m_arrSelPages[i];
		if (iSel >= 0 && iSel < nPages) {
			CThumbnPageView* pView = m_arrPageViews[iSel];
			if (pView) {
				CRect rc;
				pView->GetPageRect(rc, TRUE);
				if (i == 0) {
					rcSelAll = rc;
				}
				else {
					rcSelAll.UnionRect(rcSelAll, rc);
				}
			}
		}
	}
	m_arrSelPages.RemoveAll();
	if (!rcSelAll.IsRectEmpty()) {
		rcSelAll.InflateRect(4, 4);
		InvalidateRect(rcSelAll);
	}
}
CRect CAmdEdt_NavPageThumbnView::GetPageInsertAfertRect(int iPage)
{
	return CRect(0, 0, 0, 0);
}
void CAmdEdt_NavPageThumbnView::InitPageViews()
{
	IPDF_Document* pPDDoc = this->GetAmdEdtDoc()->GetPDDoc();
	if (!pPDDoc) {
		return;
	}
	
	int nPages = pPDDoc->GetPageCount();
	CAmindPDFDoc* pDoc = this->GetAmdEdtDoc();
	for (int i = 0; i < nPages; i++) {
		CThumbnPageView* pPageView = new CThumbnPageView(this);
		m_arrPageViews.Add(pPageView);
	}
}
void CAmdEdt_NavPageThumbnView::ReloadPageViews()
{
	int nPages = m_arrPageViews.GetSize();
	for (int i = nPages - 1; i >= 0; i--) {
		CThumbnPageView* pPageView = m_arrPageViews[i];
		if (pPageView) {
			delete pPageView;
		}
	}
	m_arrPageViews.RemoveAll();
	InitPageViews();
}
void CAmdEdt_NavPageThumbnView::RefreshTheme()
{
	if (m_pViewer) {
		
		m_pViewer->SetRedrawFlag();
	}
	InvalidateRect(NULL, FALSE);
	UpdateWindow();
}
void CAmdEdt_NavPageThumbnView::OnReOpenPDF()
{
	float old_zoom = m_pViewer->GetZoomFactor();
	int nZoomMode = m_pViewer->GetZoomMode();
	int nOldPosY = m_pViewer->GetCurScrollPosY();
	int nOldPosX = m_pViewer->GetCurScrollPosX();
	ReloadPageViews();
	
	KillTimer(PROGRASIVERENDERTIMER);
	m_bProgressiveRendering = FALSE;
	delete m_pRenderEventHandler;
	delete m_pViewer;


	m_pRenderEventHandler = new CThumbnRenderEventHandler(this);
	m_pViewer = PDSDK_NewViewer();
	m_pViewer->Create(m_pRenderEventHandler, LAYOUT_VIEWER_THUMBMODE);
	CRect rcClient;
	this->GetClientRect(&rcClient);
	m_pViewer->SetSize(rcClient.Width(), rcClient.Height());
	CDC* pDC = this->GetDC();
	int logx = pDC->GetDeviceCaps(LOGPIXELSX);
	int logy = pDC->GetDeviceCaps(LOGPIXELSY);
	this->ReleaseDC(pDC);
	Viewer_LayoutInfo layout;
	layout.facing_count = 1;
	layout.is_coverpage = 0;
	layout.reverse_pages = 0;
	layout.rotate = 0;
	layout.show_annot = 0;
	layout.show_mode = PDF_SHOWMODE_CONTINUOUS;
	layout.zoom_factor = 1.0f;
	layout.zoom_mode = PDF_ZOOMEMODE_NONE;
	m_pViewer->InitLayout(logx, logy, &layout);

	
	
	int iCurShowPage = 0;
	if (m_pPDFView) {
		iCurShowPage = m_pPDFView->GetCurPageView();
		if (iCurShowPage < 0) {
			iCurShowPage = 0;
		}
	}

	m_pCurSelPage = m_arrPageViews[iCurShowPage];
	m_arrSelPages.Add(iCurShowPage);
	m_pViewer->GotoPage(iCurShowPage, 0);
	this->GetSelRangeString();
	if (m_csSelRange.GetLength() != 0) {
		CMainFrame* pMF = (CMainFrame*)AfxGetMainWnd();
		if (pMF) {
			pMF->SetSelPages(m_csSelRange);
		}
	}
	m_iCurScale = m_bPagesEditingMode ? 4 : 2;
	float zoom = gZoomFactors[m_iCurScale];
	m_pViewer->ZoomTo(PDF_ZOOMEMODE_CUSTOM, zoom);
	m_pViewer->SetRedrawFlag();
	this->Invalidate();
}

void CAmdEdt_NavPageThumbnView::OnInitialUpdate()
{
	if (m_pViewer) {
		return;
	}
	CView::OnInitialUpdate();
	
	IPDF_Document* pPDDoc = this->GetAmdEdtDoc()->GetPDDoc();
	if (!pPDDoc) {
		return;
	}
	if (m_bPagesEditingMode) {
		CreateMainToolbar();
	}
	

	InitPageViews();
	
	m_pRenderEventHandler = new CThumbnRenderEventHandler(this);
	m_pViewer = PDSDK_NewViewer();
	m_pViewer->Create(m_pRenderEventHandler, LAYOUT_VIEWER_THUMBMODE);
	CRect rcClient;
	this->GetClientRect(&rcClient);
	m_pViewer->SetSize(rcClient.Width(), rcClient.Height());
	CDC* pDC = this->GetDC();
	int logx = pDC->GetDeviceCaps(LOGPIXELSX);
	int logy = pDC->GetDeviceCaps(LOGPIXELSY);
	this->ReleaseDC(pDC);
	Viewer_LayoutInfo layout;
	layout.facing_count = 1;
	layout.is_coverpage = 0;
	layout.reverse_pages = 0;
	layout.rotate = 0;
	layout.show_annot = 0;
	layout.show_mode = PDF_SHOWMODE_CONTINUOUS;
	layout.zoom_factor = 1.0f;
	layout.zoom_mode = PDF_ZOOMEMODE_NONE;
	







	layout.margin_top = 68;
	m_pViewer->InitLayout(logx, logy, &layout);

	
	
	int iCurShowPage = 0;
	if (m_pPDFView) {
		iCurShowPage = m_pPDFView->GetCurPageView();
		if (iCurShowPage < 0) {
			iCurShowPage = 0;
		}
	}

	m_pCurSelPage = m_arrPageViews[iCurShowPage];
	m_arrSelPages.Add(iCurShowPage);
	m_pViewer->GotoPage(iCurShowPage, 0);
	this->GetSelRangeString();
	if (m_csSelRange.GetLength() != 0) {
		CMainFrame* pMF = (CMainFrame*)AfxGetMainWnd();
		if (pMF) {
			pMF->SetSelPages(m_csSelRange);
		}
	}
	m_iCurScale = m_bPagesEditingMode ? 4 : 2;
	float zoom = gZoomFactors[m_iCurScale];
	m_pViewer->ZoomTo(PDF_ZOOMEMODE_CUSTOM, zoom);
	OnGotoPage(iCurShowPage);
	
	this->SetScrolls();

	this->GetSelRangeString();
	if (m_csSelRange.GetLength() != 0) {
		CMainFrame* pMF = (CMainFrame*)AfxGetMainWnd();
		if (pMF) {
			pMF->SetSelPages(m_csSelRange);
		}
	}
}

static void _AlphaBendRect(CDC* pDC, const CRect& rect, Color clr)
{
	CDC   memdc;
	CBitmap bmp, *pOldBitmap;
	memdc.CreateCompatibleDC(pDC);

	bmp.CreateCompatibleBitmap(pDC, rect.Width(), rect.Height());
	pOldBitmap = memdc.SelectObject(&bmp);
	
	BLENDFUNCTION bf;
	bf.BlendOp = AC_SRC_OVER;
	bf.BlendFlags = 0;
	bf.SourceConstantAlpha = 0xff; 
	bf.AlphaFormat = 0;

	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	memdc.FillSolidRect(0, 0, rect.Width(), rect.Height(), clr.ToCOLORREF()); 
	













	
	BOOL ret = AlphaBlend(pDC->GetSafeHdc(), rect.left, rect.top, rect.Width(), rect.Height(), memdc.GetSafeHdc(), 0, 0, rect.Width(), rect.Height(), bf);
	memdc.SelectObject(pOldBitmap);
	bmp.DeleteObject();
	memdc.DeleteDC();
	
}

static void _DrawSelectState(CThumbnPageView* pView, CDC* pDC, Color clrFill, Color clrStroke) {
	if (!pView->IsVisible())
		return;
	CRect rcPage;
	pView->GetPageRect(rcPage, FALSE);
	CRect rcBig;
	pView->GetPageRect(rcBig, TRUE);

	CRect rcTop = rcBig;
	rcTop.bottom = rcPage.top;
	CRect rcRight = rcBig;
	rcRight.top = rcPage.top;
	rcRight.bottom = rcPage.bottom;
	rcRight.left = rcPage.right;
	CRect rcBottom = rcBig;
	rcBottom.top = rcPage.bottom;
	CRect rcLeft = rcBig;
	rcLeft.right = rcPage.left;
	rcLeft.top = rcPage.top;
	rcLeft.bottom = rcPage.bottom;

	_AlphaBendRect(pDC, rcTop, clrFill);
	_AlphaBendRect(pDC, rcRight, clrFill);
	_AlphaBendRect(pDC, rcBottom, clrFill);
	_AlphaBendRect(pDC, rcLeft, clrFill);

	
	












}

void CAmdEdt_NavPageThumbnView::OnDraw(CDC* pDC)
{
	if (NULL == m_pViewer) {
		return;
	}
	CRect rcClient;
	this->GetClientRect(&rcClient);


	CDC memDC;
	memDC.CreateCompatibleDC(pDC);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(pDC, rcClient.Width(), rcClient.Height());
	memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);

	
	
	
	IPDF_DIBitmap* pBmp = m_pViewer->GetDisplayBitmap(1);
	if (pBmp)
	{
		IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
		if (pWinDC) {
			pWinDC->Attach(memDC.GetSafeHdc());
			pWinDC->SetDIBits(pBmp, 0, 0);
			pWinDC->Release();
		}
		
		int nPages = m_arrPageViews.GetSize();
		for (int i = 0; i < nPages; i++) {
			CThumbnPageView* pView = m_arrPageViews[i];
			if (pView->IsVisible()) {
				pView->DisplayAnnots(&memDC, 0);
			}
		}
	}

	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	int nPages = m_arrPageViews.GetSize();

	BOOL bCurSelPageDrawed = FALSE;
	int nSels = m_arrSelPages.GetSize();
	for (int i = 0; i < nSels; i++) {
		int iSel = m_arrSelPages[i];
		if (nPages <= iSel) {
			break;
		}
		CThumbnPageView* pView = m_arrPageViews[iSel];
		if (pView) {
			_DrawSelectState(pView, &memDC,
				pSkinMgr->m_clrNavThumbPageHoverBorder,
				pSkinMgr->m_clrNavThumbPageHoverFill);
			if (m_pCurSelPage == pView) {
				bCurSelPageDrawed = TRUE;
			}
		}
	}
	
	if (m_pCurSelPage && !bCurSelPageDrawed) {
		_DrawSelectState(m_pCurSelPage, &memDC, pSkinMgr->m_clrNavThumbPageHoverBorder,
			pSkinMgr->m_clrNavThumbPageHoverFill);
	}
	
	BOOL bVisStart = FALSE;
	
	for (int i = 0; i < nPages; i++) {
		CThumbnPageView* pView = m_arrPageViews[i];
		if (pView) {
			if (pView->IsVisible()) {
				if (!bVisStart) {
					bVisStart = TRUE;
				}
			}
			else {
				if (bVisStart) {
					break;
				}
			}
			CRect rcBound;
			pView->GetPageRect(rcBound, TRUE);
			CRect rcPage;
			pView->GetPageRect(rcPage, FALSE);
			CRect rcLabel = rcBound;
			rcLabel.top = rcPage.bottom+2;
			CString csNum;
			csNum.Format(L"%d", i + 1);
			
			Gdiplus::RectF rc;
			rc.X = rcLabel.left; rc.Y = rcLabel.top; rc.Width = rcLabel.Width(); rc.Height = rcLabel.Height();
			CSkinMgr::DrawText(g, csNum, rc, TRUE, FALSE, TRUE, pSkinMgr->m_clrText61,
				pSkinMgr->m_csFontMain, pSkinMgr->m_fThumbLabelFontSize, Gdiplus::FontStyleRegular);
		}
	}
	
	
	
	
	if (m_nDragMode == DRAGMODE_SELPAGE) {
		if (!m_rcSel.IsRectEmpty()) {
			CPen pen;
			pen.CreatePen(PS_SOLID, 1, RGB(0, 125, 125));
			CPen* pOldPen = memDC.SelectObject(&pen);
			
			CRect rcSel = m_rcSel;
			int xOffset = m_pViewer->GetCurScrollPosX();
			int yOffset = m_pViewer->GetCurScrollPosY();
			rcSel.OffsetRect(-xOffset, -yOffset);
			PDSDK_PATHPOINT pts[5] = { 
				{rcSel.left, rcSel.top, PDSDK_PT_MOVETO},
			{rcSel.right, rcSel.top, PDSDK_PT_LINETO},
			{rcSel.right, rcSel.bottom, PDSDK_PT_LINETO},
			{rcSel.left, rcSel.bottom, PDSDK_PT_LINETO},
			{rcSel.left, rcSel.top, PDSDK_PT_LINETO} };

			IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
			pWinDC->Attach(memDC.GetSafeHdc());
			pWinDC->DrawPath(pts, 5, 2, COLOR_ARGB_MAKE(120, 0, 255, 255), COLOR_ARGB_MAKE(90, 0, 0, 255), PDSDK_FILL_ALTERNATE);

			pWinDC->Release();

			memDC.SelectObject(pOldPen);
			pen.DeleteObject();
		}
	}
	else if (m_nDragMode == DRAGMODE_MOVEPAGE) {
		if (!m_rcCurInsertAfter.IsRectEmpty()) {
			
			CPen pen;
			pen.CreatePen(PS_SOLID, 1, RGB(0, 125, 125));
			CPen* pOldPen = memDC.SelectObject(&pen);
			CRect rc = m_rcCurInsertAfter;
			rc.DeflateRect(0, 4);
			memDC.FillSolidRect(rc, RGB(0, 50, 125));
			memDC.SelectObject(pOldPen);
			pen.DeleteObject();
		}

	}
	
	if (m_pVScrollBar) {
		m_pVScrollBar->Draw(&memDC);
	}
	if (m_pHScrollBar) {
		m_pHScrollBar->Draw(&memDC);
	}
	




	softshadow::DrawViewBarShadows(g, m_hWnd);

	




	pDC->BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	memBmp.DeleteObject();
	memDC.DeleteDC();


}
void CAmdEdt_NavPageThumbnView::OnDrawItem(int nIDCtl, LPDRAWITEMSTRUCT lpDrawItemStruct)
{
	CView::OnDrawItem(nIDCtl, lpDrawItemStruct);
}
BOOL CAmdEdt_NavPageThumbnView::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;
}

int CAmdEdt_NavPageThumbnView::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CView::OnCreate(lpCreateStruct) == -1)
		return -1;
	
	softshadow::RegisterViewShadowHost(m_hWnd);
	theApp.RegisterPPOEvent(this);
	theApp.RegisterPageEvent(this);
	m_fontTitle.CreateFont(22, 0, 0, 0, FW_NORMAL, FALSE, FALSE, 0,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Arial");
	
	return 0;
}
void CAmdEdt_NavPageThumbnView::OnClose()
{
	CView::OnClose();
}
void CAmdEdt_NavPageThumbnView::OnDestroy()
{
	
	amdfloatbars::DetachFromView(m_hWnd);
	
	softshadow::UnregisterViewShadowHost(m_hWnd);
	theApp.RemovePPOEvent(this);

	if (m_pViewer) {
		m_pViewer->Release();
		m_pViewer = NULL;
	}
	if (m_pRenderEventHandler) {
		delete m_pRenderEventHandler;
		m_pRenderEventHandler = NULL;
	}
	theApp.RemovePageEvent(this);

	int nPages = m_arrPageViews.GetSize();
	for (int i = 0; i < nPages; i++) {
		CThumbnPageView* p = m_arrPageViews[i];
		if (p) {
			delete p;
		}
	}
	m_arrPageViews.RemoveAll();
	m_fontTitle.DeleteObject();
	if (m_pVScrollBar) {
		delete m_pVScrollBar;
		m_pVScrollBar = NULL;
	}
	if (m_pHScrollBar) {
		delete m_pHScrollBar;
		m_pHScrollBar = NULL;
	}
	if (m_pMainToolBar) {
		m_pMainToolBar->DestroyWindow();
		delete m_pMainToolBar;
		m_pMainToolBar = NULL;
	}
	CView::OnDestroy();
}

void CAmdEdt_NavPageThumbnView::OnSize(UINT nType, int cx, int cy)
{
	CView::OnSize(nType, cx, cy);

	if (0 == cx || 0 == cy) {
		return;
	}

	CRect rcClient;
	this->GetClientRect(&rcClient);
	if (m_pViewer) {
		m_pViewer->SetSize(rcClient.Width(), rcClient.Height());
	}
	this->SetScrolls();

	CenterMainToolbar();

	



	amdfloatbars::SyncToMainFrame();
	
	CenterMainToolbar();

	



















	Invalidate();
}

BOOL CAmdEdt_NavPageThumbnView::PageIsSelected(int iPage)
{
	int nSels = m_arrSelPages.GetSize();
	
	for (int i = 0; i < nSels; i++) {
		int iSel = m_arrSelPages[i];
		if (iSel == iPage) {
			return TRUE;
		}
	}
	return FALSE;
}

void CAmdEdt_NavPageThumbnView::OnLButtonDown(UINT nFlags, CPoint point)
{
	if (m_pVScrollBar && m_pVScrollBar->OnLBtnDown(point)) {
		return;
	}
	if (m_pHScrollBar && m_pHScrollBar->OnLBtnDown(point)) {
		return;
	}
	BOOL bClearSels = TRUE;
	BOOL bCtrl = GetKeyState(VK_CONTROL) < 0;
	int iPage = -1;
	CThumbnPageView* pPageView = GetPageView(point, iPage);
	if (pPageView) {
		
		CThumbnPageView* pOldSel = m_pCurSelPage;
		m_pCurSelPage = pPageView;
		if (m_pTitleWnd) {
			m_pTitleWnd->OnAssocViewSelectedItem(TRUE);
		}
		if (!m_bPagesEditingMode) {
			if (!bCtrl) {
				GotoPage_PDFView(iPage);
				
				ClearSels();
			}
			else {
				int nSels = m_arrSelPages.GetSize();
				BOOL bAdd = TRUE;
				for (int i = 0; i < nSels; i++) {
					int iSel = m_arrSelPages[i];
					if (iSel == iPage) {
						bAdd = FALSE;
						break;
					}
				}
				if (bAdd) {
					m_arrSelPages.Add(iPage);
					bClearSels = FALSE;
				}
			}
			
		}
		else {
			CRect rc;
			m_pCurSelPage->GetPageRect(rc, TRUE);
			rc.InflateRect(2, 2);
			BOOL bShift = GetKeyState(VK_SHIFT) < 0;
			if (bShift) {
				int iFirst = -1;
				int nPages = m_arrPageViews.GetSize();
				for (int i = 0; i < nPages; i++) {
					CThumbnPageView* pView = m_arrPageViews[i];
					if (pView && pView == pOldSel) {
						iFirst = i;
						break;
					}
				}
				if (iFirst == -1 || iFirst == iPage) {
					return;
				}
				int iEnd = iPage;
				if (iFirst > iPage) {
					int temp = iFirst;
					iFirst = iEnd;
					iEnd = iFirst;
				}

				
				for (int i = iFirst; i <= iEnd; i++) {
					BOOL bAdd = TRUE;
					int nSels = m_arrSelPages.GetSize();
					for (int j = 0; j < nSels; j++) {
						int iSel = m_arrSelPages[j];
						if (iSel == i) {
							bAdd = FALSE;
							break;
						}
					}
					if (bAdd) {
						m_arrSelPages.Add(i);
						bClearSels = FALSE;
					}
				}
				this->Invalidate();

				if (m_bPagesEditingMode) {
					this->GetSelRangeString();
					if (m_csSelRange.GetLength() != 0) {
						CMainFrame* pMF = (CMainFrame*)AfxGetMainWnd();
						if (pMF) {
							pMF->SetSelPages(m_csSelRange);
						}
					}
				}
				return;
			}
			
			
			if (!bCtrl) {
				if (!PageIsSelected(iPage)) {
					ClearSels();
				}
				else {
					bClearSels = FALSE;
				}
				
			}
			
			
			InvalidateRect(rc);
			
			int nSels = m_arrSelPages.GetSize();
			BOOL bAdd = TRUE;
			for (int i = 0; i < nSels; i++) {
				int iSel = m_arrSelPages[i];
				if (iSel == iPage) {
					bAdd = FALSE;
					break;
				}
			}
			if (bAdd) {
				m_arrSelPages.Add(iPage);
				bClearSels = FALSE;

				if (m_bPagesEditingMode) {
					this->GetSelRangeString();
					if (m_csSelRange.GetLength() != 0) {
						CMainFrame* pMF = (CMainFrame*)AfxGetMainWnd();
						if (pMF) {
							pMF->SetSelPages(m_csSelRange);
						}
					}
				}
			}
		}
		if (pOldSel) {
		
		
		
		
			Invalidate();
		}
	}
	else {
		if (m_bPagesEditingMode) {
			if (m_pCurSelPage) {
				CRect rc;
				m_pCurSelPage->GetPageRect(rc, TRUE);
				rc.InflateRect(2, 2);

				m_pCurSelPage = NULL;
				InvalidateRect(rc);
			}
		}
		
		ClearSels();
		m_csSelRange = L"";
		CMainFrame* pMF = (CMainFrame*)AfxGetMainWnd();
		if (pMF) {
			pMF->SetSelPages(m_csSelRange);
		}
	}
	
	

	m_ptLBtnDown = point;
	m_nDragMode = AdjustDragMode();
	int xOffset = m_pViewer->GetCurScrollPosX();
	int yOffset = m_pViewer->GetCurScrollPosY();
	m_ptLBtnDown.Offset(xOffset, yOffset);

	
	int nPages = m_arrPageViews.GetSize();
	if (DRAGMODE_MOVEPAGE == m_nDragMode) {
		int nSels = m_arrSelPages.GetSize();
		for (int i = 0; i < nSels; i++) {
			int iSel = m_arrSelPages[i];
			if (iSel >= 0 && iSel < nPages) {
				CThumbnPageView* pView = m_arrPageViews[iSel];
				if (pView) {
					CRect rc;
					pView->GetPageRect(rc, TRUE);
					if (rc.PtInRect(point)) {
						bClearSels = FALSE;
						break;
					}
				}
			}
		}
	}
	if (!bCtrl) {
		if (bClearSels) {
			ClearSels();
		}
	}
	
	CWnd::OnLButtonDown(nFlags, point);
}
void CAmdEdt_NavPageThumbnView::GotoPage_PDFView(int iPage)
{
	if (!m_bPagesEditingMode) {
		if (m_pPDFView) {
			m_pPDFView->GotoPage(iPage);
		}
		
		Invalidate();
	}
	
}

void CAmdEdt_NavPageThumbnView::AddVisible(int iPage)
{
	int iInsertAt = -1;
	int nVis = m_arrVisPages.GetSize();
	for (int i = 0; i < nVis; i++) {
		UINT iVis = m_arrVisPages[i];
		if (iPage == i) {
			return;
		}
		else {
			if (iPage < iVis) {
				iInsertAt = i;
				break;
			}
		}
	}
	if (iInsertAt == -1) {
		m_arrVisPages.Add(iPage);
	}
	else {
		m_arrVisPages.InsertAt(iInsertAt, iPage);
	}
}
void CAmdEdt_NavPageThumbnView::RemoveVisible(int iPage)
{
	int nVis = m_arrVisPages.GetSize();
	for (int i = 0; i < nVis; i++) {
		UINT iVis = m_arrVisPages[i];
		if (iPage == iVis) {
			m_arrVisPages.RemoveAt(i);
			break;
		}
	}
}
int CAmdEdt_NavPageThumbnView::CountVisible()
{
	return m_arrVisPages.GetSize();
}
int CAmdEdt_NavPageThumbnView::GetVisible(int i)
{
	return m_arrVisPages[i];
}

void CAmdEdt_NavPageThumbnView::OnLButtonUp(UINT nFlags, CPoint point)
{
	if (NULL == m_pViewer) {
		return;
	}
	if (m_pVScrollBar && m_pVScrollBar->OnLBtnUp(point)) {
		return;
	}
	if (m_pHScrollBar && m_pHScrollBar->OnLBtnUp(point)) {
		return;
	}
	int xOffset = m_pViewer->GetCurScrollPosX();
	int yOffset = m_pViewer->GetCurScrollPosY();
	if (m_nDragMode == DRAGMODE_SELPAGE) {
		this->GetSelPages();
		if (m_bPagesEditingMode) {
			this->GetSelRangeString();
			if (m_csSelRange.GetLength() != 0) {
				CMainFrame* pMF = (CMainFrame*)AfxGetMainWnd();
				if (pMF) {
					pMF->SetSelPages(m_csSelRange);
				}
			}
		}
		

		m_nDragMode = -1;
		
		
		
		Invalidate();
		m_rcSel.SetRectEmpty();
		return;

	}else if(m_nDragMode == DRAGMODE_MOVEPAGE) {

		CPoint ptStart = m_ptLBtnDown;
		ptStart.Offset(-xOffset, -yOffset);
		int iPage = -1;
		CThumbnPageView* pHitStart = GetPageView(ptStart, iPage);
		CThumbnPageView* pCurHit = GetPageView(point, iPage);
		if (pHitStart != NULL && pCurHit != NULL && pHitStart == pCurHit) {
			
			m_nDragMode = -1;
			CThumbnPageView* pPageView = GetPageView(point, iPage);
			if (pPageView) {
				if (iPage >= 0) {
					m_pCurSelPage = pPageView;
					if (!m_bPagesEditingMode) {
						GotoPage_PDFView(iPage);
					}
					else {
						this->GetSelRangeString();
						if (m_csSelRange.GetLength() != 0) {
							CMainFrame* pMF = (CMainFrame*)AfxGetMainWnd();
							if (pMF) {
								pMF->SetSelPages(m_csSelRange);
							}
						}
					}
					

				}
			}
			ClearSels();
		}else if (!PtInSels(point)) {
			
			int iInsertAfter = GetInsertAfterPage(point);
			if (iInsertAfter >= -1) {
				GetSelPages();

				
				int nSels = m_arrSelPages.GetSize();
				if (nSels == 0) {
					
					int xOffset = m_pViewer->GetCurScrollPosX();
					int yOffset = m_pViewer->GetCurScrollPosY();
					CPoint ptStart = m_ptLBtnDown;
					ptStart.Offset(-xOffset, -yOffset);
					int iPage = -1;
					CThumbnPageView* pHit = GetPageView(ptStart, iPage);
					if (pHit) {
						m_arrSelPages.Add(iPage);
					}
				}

				
				
				nSels = m_arrSelPages.GetSize();
				m_pAmdEdtDoc->MovePages(iInsertAfter + 1, m_arrSelPages);
				m_pAmdEdtDoc->SetChanged(TRUE);
				
				













				if (nSels == 1) {
					CThumbnPageView* pToSel = GetPageView(iInsertAfter + 1);
					m_pCurSelPage = pToSel;
				}
				
				m_arrSelPages.RemoveAll();
				m_rcSel.SetRectEmpty();
				m_pViewer->SetPDFPagesChanged();
				m_nDragMode = -1;
				Invalidate();
			}

		
		}
		m_nDragMode = -1;
		m_rcCurInsertAfter.SetRectEmpty();
		m_rcLastInsertAfter.SetRectEmpty();
		
		return;
	}
	else {
		
		if (m_bPagesEditingMode) {
			this->GetSelRangeString();
			if (!m_csSelRange.GetLength() == 0) {
				CMainFrame* pMF = (CMainFrame*)AfxGetMainWnd();
				if (pMF) {
					pMF->SetSelPages(m_csSelRange);
				}
			}
		}
		
	}

	CWnd::OnLButtonUp(nFlags, point);
}
void CAmdEdt_NavPageThumbnView::OnMouseMove(UINT nFlags, CPoint point)
{
	if (m_pVScrollBar && m_pVScrollBar->OnMouseMove(nFlags, point)) {
		return;
	}
	if (m_pHScrollBar && m_pHScrollBar->OnMouseMove(nFlags, point)) {
		return;
	}
	CWnd::OnMouseMove(nFlags, point);
	::SetCursor(::LoadCursor(NULL, IDC_ARROW));
	if (0 == (CBS_TRACKING & m_uStatus)) {
		TRACKMOUSEEVENT tme;
		tme.cbSize = sizeof(tme);
		tme.hwndTrack = m_hWnd;
		tme.dwFlags = TME_LEAVE | TME_HOVER;
		tme.dwHoverTime = 1;
		if (_TrackMouseEvent(&tme)) {
			m_uStatus |= CBS_TRACKING;
		}
		else {
			m_uStatus &= (~CBS_TRACKING);
		}
	}

	if ((GetAsyncKeyState(VK_LBUTTON) & 0x8000)) {
		int xOffset = m_pViewer->GetCurScrollPosX();
		int yOffset = m_pViewer->GetCurScrollPosY();

		if (m_nDragMode == -1) {
			if (m_ptLBtnDown.x != 0 || m_ptLBtnDown.y != 0) {
				int dx = abs(point.x - m_ptLBtnDown.x);
				int dy = abs(point.y - m_ptLBtnDown.y);
				if (dx > 5 || dy > 5) {
					m_nDragMode = DRAGMODE_MOVEPAGE;
				}
			}

		}
		
		if (m_nDragMode == DRAGMODE_SELPAGE) {
			m_ptCurDraging = point;
			CRect rcLast = m_rcSel;
			CPoint ptStart = m_ptLBtnDown;
			CPoint ptEnd = point;
			
			
			ptEnd.Offset(xOffset, yOffset);

			m_rcSel = CRect(ptStart, ptEnd);
			m_rcSel.NormalizeRect();
			
			CRect rcInv;
			rcInv.UnionRect(m_rcSel, rcLast);
			rcInv.InflateRect(4, 4);
			rcInv.OffsetRect(-xOffset, -yOffset);
			InvalidateRect(rcInv);

		}
		else if (m_nDragMode == DRAGMODE_MOVEPAGE) {
			if (!PtInSels(point)) {
				CPoint ptStart = m_ptLBtnDown;
				
				int dx = abs(ptStart.x - point.x);
				int dy = abs(ptStart.y - point.y);
				if (dx < 20 && dy < 20) {
					
				}
				else {
					int iInsertAfter = GetInsertAfterPage(point);
					if (iInsertAfter >= -1) {

					}
				}

				InvalidateRect(m_rcLastInsertAfter);
				InvalidateRect(m_rcCurInsertAfter);
			}
			
		}
		
	}
	else {
		
	}
}

BOOL CAmdEdt_NavPageThumbnView::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{
	if (m_pViewer)
	{
		int nOldPosY = m_pViewer->GetCurScrollPosY();
		m_pViewer->Scroll(0, -zDelta);
		






		if (m_pVScrollBar) {
			m_pVScrollBar->SetScrollPos(m_pViewer->GetCurScrollPosY());
		}
		Invalidate();
		UpdateWindow();
	

		if ((GetAsyncKeyState(VK_LBUTTON) & 0x8000)) {
			int xOffset = m_pViewer->GetCurScrollPosX();
			int yOffset = m_pViewer->GetCurScrollPosY();

			if (m_nDragMode == DRAGMODE_SELPAGE) {
				CRect rcLast = m_rcSel;
				CPoint ptStart = m_ptLBtnDown;
				CPoint ptEnd = m_ptCurDraging;

				
				ptEnd.Offset(xOffset, yOffset);

				m_rcSel = CRect(ptStart, ptEnd);
				m_rcSel.NormalizeRect();

				CRect rcInv;
				rcInv.UnionRect(m_rcSel, rcLast);
				rcInv.InflateRect(4, 4);
				rcInv.OffsetRect(-xOffset, -yOffset);
				InvalidateRect(rcInv);

			}
		}
	}
	return TRUE;
}
void CAmdEdt_NavPageThumbnView::OnRButtonDown(UINT nFlags, CPoint point)
{
	
	int iPage = -1;
	CThumbnPageView* pOldSel = m_pCurSelPage;
	CThumbnPageView* pPageView = GetPageView(point, iPage);
	if (pPageView) {
		
		BOOL bIsSeled = FALSE;
		int nSels = m_arrSelPages.GetSize();
		for (int i = 0; i < nSels; i++) {
			int iSel = m_arrSelPages[i];
			if (iSel == iPage) {
				bIsSeled = TRUE;
				break;
			}
		}
		m_pCurSelPage = pPageView;
		

		if (!m_bPagesEditingMode) {
			GotoPage_PDFView(iPage);
		}
		if (!bIsSeled) {
			nSels = m_arrSelPages.GetSize();
			if (nSels > 0) {
				CRect rcSelAll;
				int nPages = m_arrPageViews.GetSize();
				int nSels = m_arrSelPages.GetSize();


				for (int i = 0; i < nSels; i++) {
					int iSel = m_arrSelPages[i];
					if (iSel >= 0 && iSel < nPages) {
						CThumbnPageView* pView = m_arrPageViews[iSel];
						if (pView) {
							CRect rc;
							pView->GetPageRect(rc, TRUE);
							if (i == 0) {
								rcSelAll = rc;
							}
							else {
								rcSelAll.UnionRect(rcSelAll, rc);
							}
						}
					}
				}
				if (!rcSelAll.PtInRect(point)) {
					ClearSels();
				}
			}
		}
		if (m_bPagesEditingMode) {
			
			m_pCurSelPage = pPageView;
			CRect rc;
			m_pCurSelPage->GetPageRect(rc, TRUE);
			rc.InflateRect(8, 8);
			InvalidateRect(rc);
			if (pOldSel) {
				CRect rc;
				pOldSel->GetPageRect(rc, TRUE);
				rc.InflateRect(8, 8);
				InvalidateRect(rc);
			}

			this->GetSelRangeString();
			if (m_csSelRange.GetLength() != 0) {
				CMainFrame* pMF = (CMainFrame*)AfxGetMainWnd();
				if (pMF) {
					pMF->SetSelPages(m_csSelRange);
				}
			}
		}

		
	}

	
}
void CAmdEdt_NavPageThumbnView::OnRButtonUp(UINT nFlags, CPoint point)
{
	
	AFX_MANAGE_STATE(AfxGetAppModuleState())
	CAmdEdt_Menu m(this, IDR_MENU_EDITPAGETHUMBAILS);
	m.SetMinWidth(200);
	
	m.SetItemHeight(CSkinMgr::Get()->m_nMenuItemHeight);
	
	









	int nPages = m_pAmdEdtDoc->GetPageCount();
	m.EnableMenuItem(ID_EDITPAGETHUMBN_DELETEPAGE, nPages > 1 ? (MF_ENABLED | MF_BYCOMMAND) : (MF_DISABLED | MF_BYCOMMAND));

	CPoint pt = point;
	this->ClientToScreen(&pt);
	
	amdui::AppendPluginMenuItems(m, AMDUI_CTX_PAGETHUMB);

	
	m.AppendMenuItem(CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PLUGIN_RUN_MENU),
	                 ID_VIEWCONTEXT_RUNBPLUGIN);

	UINT uCmd = m.TrackPopupMenu(TPM_CENTERALIGN | TPM_TOPALIGN | TPM_RETURNCMD,
		pt.x, pt.y, this);

	
	
	if (uCmd == ID_VIEWCONTEXT_RUNBPLUGIN)
	{
		CString csPath = m_pAmdEdtDoc ? m_pAmdEdtDoc->GetPath() : CString();
		if (m_pAmdEdtDoc == NULL || m_pAmdEdtDoc->IsMemDoc() || csPath.IsEmpty())
		{
			AfxMessageBox(CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PLUGIN_RUN_NEED_SAVE),
			              MB_ICONINFORMATION | MB_OK);
		}
		else
		{
			amdplugin::RunTaskPluginForFile(this, csPath);
		}
	}
	else if (uCmd > 0 && !amdui::InvokeMenuById(uCmd)) {
		this->SendMessage(WM_COMMAND, uCmd);
	}

}
LRESULT CAmdEdt_NavPageThumbnView::OnMouseLeave(WPARAM wParam, LPARAM lParam)
{
	m_uStatus &= (~CBS_OVER);
	m_uStatus &= (~CBS_TRACKING);

	return 0;
}
LRESULT CAmdEdt_NavPageThumbnView::OnMouseHover(WPARAM wParam, LPARAM lParam)
{

	CWnd::OnMouseLeave();
	return 0;
}

void CAmdEdt_NavPageThumbnView::OnTimer(UINT_PTR nIDEvent)
{
	if (nIDEvent == PROGRASIVERENDERTIMER) {
		
		
		
		
		
		BOOL bPrevViewRendering = m_pPDFView ? m_pPDFView->m_bProgressiveRendering : FALSE;
		if (!bPrevViewRendering && m_pViewer) {
			m_pViewer->ContinueRendering();
		}


		Invalidate();
		UpdateWindow();
	}
	CView::OnTimer(nIDEvent);
}
void CAmdEdt_NavPageThumbnView::OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	







	unsigned long nCanvasWidth = 0;
	unsigned long nCanvasHeight = 0;
	m_pViewer->GetScrollMaxRange(&nCanvasWidth, &nCanvasHeight);
	CRect rc;
	GetClientRect(&rc);

	unsigned nOldPosY = m_pViewer->GetCurScrollPosY();
	BOOL bUpdateView = TRUE;
	switch (nSBCode) {
	case SB_LINEDOWN:
		m_pViewer->Scroll(0, m_nScrollStep_Y);

		break;
	case SB_LINEUP:
		m_pViewer->Scroll(0, -m_nScrollStep_Y);

		break;
	case SB_PAGEDOWN:
		

		break;
	case SB_PAGEUP:
		

		break;
	case SB_BOTTOM:

		m_pViewer->ScrollToPosY(nCanvasHeight - rc.Height());
		break;

	case SB_TOP:

		m_pViewer->ScrollToPosY(0);
		break;
	case SB_THUMBTRACK:
	{
		unsigned long nPos = m_pVScrollBar->GetScrollPos();
		m_pViewer->ScrollToPosY(nPos);
		long dy = abs(long(nPos - nOldPosY));
		if (dy <= 5) {
			bUpdateView = FALSE;
		}
		else {
			bUpdateView = TRUE;
		}
		break;
	}
	case SB_THUMBPOSITION:
	{
		unsigned long nPos = m_pVScrollBar->GetScrollPos();
		m_pViewer->ScrollToPosY(nPos);

		break;
	}
	default:
		break;
	}


	if (nOldPosY == m_pViewer->GetCurScrollPosY())
		return;

	
	





	if (bUpdateView) {
		Invalidate();
	}



}
void CAmdEdt_NavPageThumbnView::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	unsigned long nCanvasWidth = 0;
	unsigned long nCanvasHeight = 0;
	m_pViewer->GetScrollMaxRange(&nCanvasWidth, &nCanvasHeight);
	CRect rc;
	GetClientRect(&rc);

	unsigned nOldPosX = m_pViewer->GetCurScrollPosX();
	BOOL bUpdateView = TRUE;
	switch (nSBCode) {
	case SB_LINEDOWN:
		m_pViewer->Scroll(0, m_nScrollStep_X);

		break;
	case SB_LINEUP:
		m_pViewer->Scroll(0, -m_nScrollStep_X);

		break;
	case SB_PAGEDOWN:
		

		break;
	case SB_PAGEUP:
		

		break;
	case SB_BOTTOM:

		m_pViewer->ScrollToPosX(nCanvasWidth - rc.Width());
		break;

	case SB_TOP:

		m_pViewer->ScrollToPosX(0);
		break;
	case SB_THUMBTRACK:
	{
		unsigned long nPos = m_pHScrollBar->GetScrollPos();
		m_pViewer->ScrollToPosX(nPos);
		long dy = abs(long(nPos - nOldPosX));
		if (dy <= 5) {
			bUpdateView = FALSE;
		}
		else {
			bUpdateView = TRUE;
		}
		break;
	}
	case SB_THUMBPOSITION:
	{
		unsigned long nPos = m_pVScrollBar->GetScrollPos();
		m_pViewer->ScrollToPosX(nPos);

		break;
	}
	default:
		break;
	}


	if (nOldPosX == m_pViewer->GetCurScrollPosX())
		return;
	if (bUpdateView) {
		Invalidate();
	}
}
void CAmdEdt_NavPageThumbnView::OnEditRedo()
{
	m_pAmdEdtDoc->GetUndo()->Redo();
}
void CAmdEdt_NavPageThumbnView::OnUpdateEditRedo(CCmdUI *pCmdUI)
{

}
void CAmdEdt_NavPageThumbnView::OnEditUndo()
{
	m_pAmdEdtDoc->GetUndo()->Undo();
}
void CAmdEdt_NavPageThumbnView::OnUpdateEditUndo(CCmdUI *pCmdUI)
{

}


IPDF_Document* CThumbnRenderEventHandler::GetDocument()
{
	return m_pView->GetAmdEdtDoc()->GetPDDoc();
}
IPDF_Page* CThumbnRenderEventHandler::GetPage(int page_index)
{
	return m_pView->GetPageView(page_index)->GetPDPage();
}
int CThumbnRenderEventHandler::ParsePage(int page_index)
{
	IPDF_Page* pSDKPage = GetPage(page_index);
	pSDKPage->ParseContent();
	return 1;
}
int CThumbnRenderEventHandler::IsPageLocked()
{
	return FALSE;
}


unsigned int CThumbnRenderEventHandler::GetTickCount()
{
	return ::GetTickCount();
}


void CThumbnRenderEventHandler::OnBeforeDraw(IPDF_DIBitmap* bmp)
{

}
void CThumbnRenderEventHandler::OnAfterDraw(IPDF_DIBitmap* bmp)
{

}
#define  DRAW_LINE_TOP 1
#define  DRAW_LINE_LEFT 2
#define  DRAW_LINE_BOTTOM 3
#define  DRAW_LINE_RIGHT  4
static void  _DrawShawdowLine(CDC* pDC, IPDF_FxgeDevice * pFXDC, CRect rcMargin, CRect  rcClient, WORD unFlag)
{
	CPoint sp, ep;
	if (unFlag == DRAW_LINE_TOP)
	{
		sp.x = (rcClient.left > rcMargin.left) ? rcClient.left : rcMargin.left;
		sp.y = rcMargin.top;

		ep.x = (rcClient.right < rcMargin.right) ? rcClient.right : rcMargin.right;
		ep.y = rcMargin.top;
	}
	if (unFlag == DRAW_LINE_LEFT)
	{
		sp.y = (rcClient.top > rcMargin.top) ? rcClient.top : rcMargin.top;
		sp.x = rcMargin.left;

		ep.y = (rcClient.bottom < rcMargin.bottom) ? rcClient.bottom : rcMargin.bottom;
		ep.x = rcMargin.left;
	}
	if (unFlag == DRAW_LINE_BOTTOM)
	{
		sp.x = (rcClient.left > rcMargin.left) ? rcClient.left : rcMargin.left;
		sp.y = rcMargin.bottom;

		ep.x = (rcClient.right < rcMargin.right) ? rcClient.right : rcMargin.right;
		ep.y = rcMargin.bottom;
	}
	if (unFlag == DRAW_LINE_RIGHT)
	{
		sp.y = (rcClient.top > rcMargin.top) ? rcClient.top : rcMargin.top;
		sp.x = rcMargin.right;

		ep.y = (rcClient.bottom < rcMargin.bottom) ? rcClient.bottom : rcMargin.bottom;
		ep.x = rcMargin.right;
	}
	if (pDC)
	{
		pDC->MoveTo(sp);
		pDC->LineTo(ep);
	}
	if (pFXDC)
	{
		pFXDC->DrawCosmeticLine((float)sp.x, (float)sp.y, (float)ep.x, (float)ep.y, COLOR_ARGB_MAKE(125, 54, 54, 54));
	}
}
void CThumbnRenderEventHandler::OnDrawBackground(IPDF_DIBitmap* bmp)
{

	

	
	Color clr = CSkinMgr::Get()->m_clrNavViewBg;
	bmp->Clear(COLOR_ARGB_MAKE(clr.GetA(), clr.GetR(), clr.GetG(), clr.GetB()));
}
void CThumbnRenderEventHandler::OnDrawPShawdow(IPDF_DIBitmap* bmp, int page_index)
{
	PDSDK_Rect rcPage = m_pView->GetViewer()->GetPageRectInCanvas(page_index);
	CRect rcPageRect;
	rcPageRect.left = rcPage.left; rcPageRect.right = rcPage.right; rcPageRect.top = rcPage.top; rcPageRect.bottom = rcPage.bottom;

	CRect rcClient;
	m_pView->GetClientRect(rcClient);
	IPDF_FxgeDevice* pFxgeDevice = PDSDK_CreateFxgeDevice();
	pFxgeDevice->Attach(bmp);
	_DrawShawdowLine(NULL, pFxgeDevice, rcPageRect, rcClient, DRAW_LINE_TOP);
	_DrawShawdowLine(NULL, pFxgeDevice, rcPageRect, rcClient, DRAW_LINE_LEFT);
	_DrawShawdowLine(NULL, pFxgeDevice, rcPageRect, rcClient, DRAW_LINE_BOTTOM);
	_DrawShawdowLine(NULL, pFxgeDevice, rcPageRect, rcClient, DRAW_LINE_RIGHT);
	pFxgeDevice->Release();

}
void CThumbnRenderEventHandler::OnPageVisible(int page_index, int visible)
{
	m_pView->GetPageView(page_index)->SetVisible(visible);
	if (visible) {
		m_pView->AddVisible(page_index);
	}
	else {
		m_pView->RemoveVisible(page_index);
	}

}
void CThumbnRenderEventHandler::OnPageIndexChange(int page_index)
{

}
void CThumbnRenderEventHandler::OnStartRendering()
{
	m_pView->SetTimer(PROGRASIVERENDERTIMER, 0, NULL);
	m_pView->m_bProgressiveRendering = TRUE;
}
void CThumbnRenderEventHandler::OnFinishRendering()
{
	m_pView->KillTimer(PROGRASIVERENDERTIMER);
	m_pView->m_bProgressiveRendering = FALSE;
	
}
void CThumbnRenderEventHandler::OnRenderDataChange()
{

}
void CThumbnRenderEventHandler::OnScalePage(int page_index)
{
	m_pView->SetScrolls();

	m_pView->Invalidate();
}
void CThumbnRenderEventHandler::OnGotoPage(int page_index)
{
	m_pView->SetScrolls();
	m_pView->Invalidate();
	m_pView->UpdateWindow();
}



CThumbnPageView::CThumbnPageView(CAmdEdt_NavPageThumbnView* pView)
{
	m_pView = pView;
	m_pPDPage = NULL;
	m_bVisible = NULL;
	m_pAnnotList = NULL;

}
CThumbnPageView::~CThumbnPageView()
{
	if (m_pPDPage) {
		
		m_pPDPage = NULL;
	}
	if (m_pAnnotList) {
		
		m_pAnnotList = NULL;
	}
}

IPDF_Page* CThumbnPageView::GetPDPage()
{
	if (NULL == m_pPDPage) {
		int iPage = m_pView->GetPageViewIndex(this);
		if (iPage < 0) {
			return NULL;
		}
		if (m_pView->GetAmdEdtDoc()->GetPDDoc()) {
			
			if (m_pView->m_pPDFView->GetPageView(iPage)) {
				m_pPDPage = m_pView->m_pPDFView->GetPageView(iPage)->GetPDPage();
			}
			else {
				m_pPDPage = NULL;
			}
			
		}
		
	}
	return m_pPDPage;
}
void CThumbnPageView::GetCTM(IPDF_Matrix* pCTM)
{
	int iPage = m_pView->GetPageViewIndex(this);
	
	m_pView->GetPageCTM(iPage, pCTM, 0);
}
iAmdEdt_Document* CThumbnPageView::GetDocument()
{
	return m_pView->GetAmdEdtDoc();
}
void CThumbnPageView::GetSize(float& width, float& height)
{
	IPDF_Page* pPage = GetPDPage();
	if (pPage) {
		width = pPage->GetWidth();
		height = pPage->GetHeight();
	}
	else {
		width = 0;
		height = 0;
	}
}
void CThumbnPageView::GetVisibleRect(CRect& rcVisible)
{
	m_pView->GetPageRect(this, rcVisible, FALSE);
}
void CThumbnPageView::GetPageRect(CRect& rcPage, BOOL bIncludeMargin)
{
	m_pView->GetPageRect(this, rcPage, bIncludeMargin);
}
void CThumbnPageView::SetPDPageEmpty()
{



	FreeAnnotList();
	m_pPDPage = NULL;
}

void CAmdEdt_NavPageThumbnView::OnGotoPage(int iPage)
{
	CThumbnPageView* pPageView = GetPageView(iPage);
	m_pCurSelPage = pPageView;
	if (NULL == m_pViewer) {
		return;
	}
	
	if (pPageView) {
		CRect rcPage;
		pPageView->GetPageRect(rcPage, TRUE);

		CRect rcClient;
		this->GetClientRect(rcClient);
		CRect rcInter;
		rcInter.IntersectRect(rcPage, rcClient);
		














		if (rcClient.IsRectEmpty()) {
			return;
		}
		if (rcInter.IsRectEmpty()) {
			int nOffsetY = 0;
			if (rcPage.bottom <= rcClient.top) {
				nOffsetY = rcPage.top - rcClient.top;
			}
			else if(rcPage.top >= rcClient.bottom){
				nOffsetY = rcPage.bottom - rcClient.bottom;
			}
			int nOffsetX = 0;
			if (rcPage.right <= rcClient.left) {
				nOffsetX = rcPage.left - rcClient.left;
			}
			else if (rcPage.left >= rcClient.right) {
				nOffsetX = rcPage.right - rcClient.right;
			}
			
			long posY = m_pViewer->GetCurScrollPosY();
			if (nOffsetY != 0) {
				posY += nOffsetY;
			
				
			}
			if (m_pVScrollBar) {
				long long pos = m_pVScrollBar->GetScrollPos();
				m_pVScrollBar->SetScrollPos(posY);
			}
			
			long posX = m_pViewer->GetCurScrollPosX();
			if (nOffsetX != 0) {
				posX += nOffsetX;
			
			
			}
			if (m_pHScrollBar) {
				long long pos = m_pHScrollBar->GetScrollPos();
				m_pHScrollBar->SetScrollPos(posX);
			}
			if (nOffsetX != 0 || nOffsetY != 0) {
				m_pViewer->Scroll(nOffsetX, nOffsetY);
			}
			

		}
		else {
			m_pCurSelPage = pPageView;
		}
		this->Invalidate();
	}
}

void CAmdEdt_NavPageThumbnView::OnPageContentChange(iAmdEdt_Document *pDoc, const CUIntArray &arrPages)
{
	
	if (pDoc == m_pAmdEdtDoc) {
		int iOldSel = GetPageViewIndex(m_pCurSelPage);
		int nPages = arrPages.GetSize();
		for (int i = 0; i < nPages; i++) {
			int iPage = arrPages[i];
			ResetPDPage(iPage, NULL);
		}
		
		m_pCurSelPage = GetPageView(iOldSel);
		m_pViewer->SetPDFPagesChanged();
		SetScrolls();
		Invalidate();
		
	}
}
void CAmdEdt_NavPageThumbnView::DeletePages(int iStart, int nCount)
{
	for (int i = 0; i < nCount; i++) {
		CThumbnPageView* pPageView = m_arrPageViews[iStart + i];
		if (pPageView) {
			delete pPageView;
		}
	}
	m_arrPageViews.RemoveAt(iStart, nCount);

	int iEnd = iStart + nCount - 1;
	int nVis = m_arrVisPages.GetSize();
	for (int i = nVis - 1; i >= 0; i--) {
		int iVis = m_arrVisPages[i];
		if (iVis >= iStart && iVis <= iEnd) {
			m_arrVisPages.RemoveAt(i);
		}
	}
}


void CAmdEdt_NavPageThumbnView::OnBeforeInsertPages(iAmdEdt_Document *pDoc, int nInsertAt, int nCount)
{
	if (pDoc == m_pAmdEdtDoc) {
		pDoc->ClearSelection();
	}
	
}
void CAmdEdt_NavPageThumbnView::OnAfterInsertPages(iAmdEdt_Document *pDoc, int nInsertAt, int nCount)
{
	if (pDoc == m_pAmdEdtDoc) {
		ReloadPageViews();
		SetScrolls();
		m_pViewer->SetPDFPagesChanged();
		m_pViewer->GotoPage(nInsertAt, 0);
		m_arrSelPages.RemoveAll();
		for (int i = 0; i < nCount; i++) {
			m_arrSelPages.Add(nInsertAt + i);
		}
		m_pCurSelPage = GetPageView(nInsertAt);
		
		Invalidate();
		m_pAmdEdtDoc->SetChanged(TRUE);
		
	}
}
void CAmdEdt_NavPageThumbnView::OnBeforeDeletePages(iAmdEdt_Document *pDoc, int nStart, int nCount)
{
	if (pDoc == m_pAmdEdtDoc) {
		pDoc->ClearSelection();
	}
}
void CAmdEdt_NavPageThumbnView::OnAfterDeletePages(iAmdEdt_Document *pDoc, int nStart, int nCount)
{
	if (pDoc == m_pAmdEdtDoc) {
		int iSel = nStart;
		DeletePages(nStart, nCount);
		m_pCurSelPage = NULL;
		SetScrolls();

		int nPages = m_pAmdEdtDoc->GetPageCount();
		if (iSel >= nPages) {
			iSel = nPages - 1;
		}
		else if (iSel < 0) {
			iSel = 0;
		}
		m_pCurSelPage = GetPageView(iSel);
		ClearSels();
		m_arrSelPages.RemoveAll();
	
		m_pViewer->SetPDFPagesChanged();
		Invalidate();

		if (m_bPagesEditingMode) {
			this->GetSelRangeString();
			if (m_csSelRange.GetLength() != 0) {
				CMainFrame* pMF = (CMainFrame*)AfxGetMainWnd();
				if (pMF) {
					pMF->SetSelPages(m_csSelRange);
				}
			}
		}
		
	}
}
void CAmdEdt_NavPageThumbnView::OnBeforeReplacePages(iAmdEdt_Document *pDoc, int nStart, const IPDF_Document* pSrcDoc, const CUIntArray &arrSrcPages)
{
	if (pDoc == m_pAmdEdtDoc) {
		pDoc->ClearSelection();
		int nCount = arrSrcPages.GetSize();
		for (int i = 0; i < nCount; i++) {
			CThumbnPageView* pPageView = m_arrPageViews[nStart + i];
			if (pPageView) {
				pPageView->FreeAnnotList();
			}
		}
		
	}
}
void CAmdEdt_NavPageThumbnView::OnAfterReplacePages(iAmdEdt_Document *pDoc, int nStart, const IPDF_Document* pSrcDoc, const CUIntArray &arrSrcPages)
{
	if (pDoc == m_pAmdEdtDoc) {
		ReloadPageViews();
		SetScrolls();
		m_pCurSelPage = GetPageView(nStart);
		m_pViewer->SetPDFPagesChanged();
		m_pViewer->GotoPage(nStart, 0);
		Invalidate();
		m_pAmdEdtDoc->SetChanged(TRUE);
	}
}
void CAmdEdt_NavPageThumbnView::OnBeforeSwapTwoPage(iAmdEdt_Document *pDoc, int iPage1, int iPage2)
{
	if (pDoc == m_pAmdEdtDoc) {
		pDoc->ClearSelection();
	}
}
void CAmdEdt_NavPageThumbnView::OnAfterSwapTwoPage(iAmdEdt_Document *pDoc, int iPage1, int iPage2)
{
	if (pDoc == m_pAmdEdtDoc) {
		m_pViewer->SetPDFPagesChanged();
		Invalidate();
	}
}
void CAmdEdt_NavPageThumbnView::OnBeforeRotatePage(iAmdEdt_Document *pDoc, int iPage, int nRotate)
{
	if (pDoc == m_pAmdEdtDoc) {

		CThumbnPageView* pPageView = m_arrPageViews[iPage];
		if (pPageView) {
			pPageView->FreeAnnotList();
		}
	}
}
void CAmdEdt_NavPageThumbnView::ResetPDPage(int iPage, IPDF_Page* pPDPage)
{
	CThumbnPageView* pPageView = m_arrPageViews[iPage];
	if (pPageView) {
	
		pPageView->FreeAnnotList();
		pPageView->SetPDPage(pPDPage);
	
	
	

	}
}
void CAmdEdt_NavPageThumbnView::OnAfterRotatePage(iAmdEdt_Document *pDoc, int iPage, int nRotate)
{
	if (pDoc == m_pAmdEdtDoc) {
		ResetPDPage(iPage, NULL);
		m_pViewer->SetPDFPagesChanged();
		SetScrolls();
		m_pCurSelPage = GetPageView(iPage);
		Invalidate();
	}
}
void CAmdEdt_NavPageThumbnView::OnBeforeResizePage(iAmdEdt_Document *pDoc, int iPage, const PDSDK_FloatRect *pMediaBox, const PDSDK_FloatRect *pCropBox)
{
	if (pDoc == m_pAmdEdtDoc) {

	}
}
void CAmdEdt_NavPageThumbnView::OnAfterResizePage(iAmdEdt_Document *pDoc, int iPage, const PDSDK_FloatRect *pMediaBox, const PDSDK_FloatRect *pCropBox)
{
	if (pDoc == m_pAmdEdtDoc) {
		ReloadPageViews();
		
		m_pViewer->SetPDFPagesChanged();
		m_pViewer->GotoPage(iPage, 0);
		SetScrolls();
		Invalidate();
	}
}
void CAmdEdt_NavPageThumbnView::OnBeforeExtractPage(iAmdEdt_Document *pDoc, const CUIntArray &arrSrcPages, IPDF_Document* pDstDoc)
{
	if (pDoc == m_pAmdEdtDoc) {

	}
}
void CAmdEdt_NavPageThumbnView::OnAfterExtractPage(iAmdEdt_Document *pDoc, const CUIntArray &arrSrcPages, IPDF_Document* pDstDoc)
{
	if (pDoc == m_pAmdEdtDoc) {
		
	}
}
void CAmdEdt_NavPageThumbnView::OnBeforeModifyPageAttr(iAmdEdt_Document *pDoc, int nStart, int nCount)
{
	if (pDoc == m_pAmdEdtDoc) {

	}
}
void CAmdEdt_NavPageThumbnView::OnAfterModifyPageAttr(iAmdEdt_Document *pDoc, int nStart, int nCount)
{
	if (pDoc == m_pAmdEdtDoc) {
		m_pViewer->SetPDFPagesChanged();
		SetScrolls();
		Invalidate();
	}
}
void CAmdEdt_NavPageThumbnView::OnBeforeMovePages(iAmdEdt_Document *pDoc, int nMoveTo, const CUIntArray& pArrToMove) {
	if (pDoc == m_pAmdEdtDoc) {

		
		int nMoves = pArrToMove.GetSize();
		int nFirst = pArrToMove[0];
		int nLast = pArrToMove[nMoves - 1];
		for (int i = 0; i < nMoves; i++) {
			nFirst = min(nFirst, pArrToMove[i]);
			nLast = max(nLast, pArrToMove[i]);
		}
		int iResetStart = min(nMoveTo, nFirst);
		int iResetEnd = max(nMoveTo, nLast);
		if (iResetEnd >= pDoc->GetPageCount()) {
			iResetEnd = pDoc->GetPageCount() - 1;
		}
		for (int i = iResetStart; i <= iResetEnd; i++) {
			CThumbnPageView* pPageView = m_arrPageViews[i];
			if (pPageView) {
				pPageView->FreeAnnotList();
			}
		}
	}
}
void CAmdEdt_NavPageThumbnView::OnAfterMovePages(iAmdEdt_Document *pDoc, int nMoveTo, const CUIntArray& pArrToMove)
{
	if (pDoc == m_pAmdEdtDoc) {
		int nMoves = pArrToMove.GetSize();
		int nFirst = pArrToMove[0];
		int nLast = pArrToMove[nMoves - 1];
		for (int i = 0; i < nMoves; i++) {
			nFirst = min(nFirst, pArrToMove[i]);
			nLast = max(nLast, pArrToMove[i]);
		}
		int iResetStart = min(nMoveTo, nFirst);
		int iResetEnd = max(nMoveTo, nLast);
		if (iResetEnd >= pDoc->GetPageCount()) {
			iResetEnd = pDoc->GetPageCount()-1;
		}
		for (int i = iResetStart; i <= iResetEnd; i++) {
			ResetPDPage(i, NULL);
		}
		m_pViewer->SetPDFPagesChanged();
		SetScrolls();
		Invalidate();
	}
}
void CAmdEdt_NavPageThumbnView::OnAfterPageDictInserted(IPDF_Document *pDestDoc, int nInsertAt, IPDF_Document *pSrcDoc, const CUIntArray &arrSrcPages, BOOL bEntireDoc)
{
	if (pDestDoc == m_pAmdEdtDoc->GetPDDoc()) {

	}
}




void CAmdEdt_NavPageThumbnView::OnInsertpageBlankpage()
{
	if (NULL == m_pAmdEdtDoc) {
		return;
	}
	
	if (NULL == m_pCurSelPage) {
		return;
	}

	
	BOOL bModify = TRUE;BOOL bInsertDelRotate = TRUE;BOOL bCommentSign = TRUE;
	BOOL bFillFormSign = TRUE;BOOL bCopyText = TRUE;BOOL bContentAccess = TRUE;
	BOOL bAnyExceptExtractPages = TRUE;
	m_pAmdEdtDoc->GetPerms(bModify, bInsertDelRotate, bCommentSign,
		bFillFormSign, bCopyText, bContentAccess, bAnyExceptExtractPages);
	if (!bInsertDelRotate) {
		CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PERMISSION_RESTRICTION);
		
		CString csTitle;
		CAmdEdt_PromptDlg dlg(csTitle, csTip, NULL);
		dlg.DoModal();
		return;
	}

	float width = 612.f;
	float height = 792.f;
	m_pCurSelPage->GetSize(width, height);
	
	int iInsertAt = GetPageViewIndex(m_pCurSelPage);
	if (iInsertAt < 0) {
		iInsertAt = 0;
	}

	CInsertBlankPagesDlg dlg;
	
	dlg.m_nPageCount = m_pAmdEdtDoc->GetPageCount();
	dlg.m_nPage = iInsertAt + 1;
	if (IDOK == dlg.DoModal()) {
		if (dlg.m_nCount <= 0) {
			dlg.m_nCount = 1;
		}
		













		InsertBlankPages(dlg.m_nInsertAt, width, height, dlg.m_nCount);

	}
}
BOOL CAmdEdt_NavPageThumbnView::GetSelPages(int& iStart, int& iEnd)
{
	int iStartPage = 0;
	if (m_pCurSelPage) {
		iStartPage = GetPageViewIndex(m_pCurSelPage);
	}
	if (iStartPage < 0) {
		return FALSE;
	}
	int iEndPage = iStartPage;
	int nSels = m_arrSelPages.GetSize();
	for (int i = 0; i < nSels; i++) {
		int iPage = m_arrSelPages.GetAt(i);
		if (iEndPage < iPage) {
			iEndPage = iPage;
		}
		if (iStartPage > iPage) {
			iStartPage = iPage;
		}
	}
	iStart = iStartPage;
	iEnd = iEndPage;
	return TRUE;
}
void CAmdEdt_NavPageThumbnView::InsertBlankPages(int iInsertAt, float width, float height, int nPages)
{
	if (-1 == iInsertAt) {
		iInsertAt = m_pAmdEdtDoc->GetPageCount();
	}
	IPDF_Document* pPDDoc = PDSDK_NewDocument();
	if (pPDDoc) {
		pPDDoc->NewBlankDoc(width, height, nPages);
		CUIntArray arrSrcs;
		int nPages = pPDDoc->GetPageCount();
		for (int i = 0; i < nPages; i++) {
			arrSrcs.Add(i);
		}
		m_pAmdEdtDoc->InsertPages(iInsertAt, pPDDoc, arrSrcs);

		PDSDK_ReleaseDocument(pPDDoc);
	}
}

void CAmdEdt_NavPageThumbnView::OnInsertpageFrompdf()
{
	if (NULL == m_pAmdEdtDoc) {
		return;
	}
	
		BOOL bModify = TRUE; BOOL bInsertDelRotate = TRUE; BOOL bCommentSign = TRUE;
	BOOL bFillFormSign = TRUE; BOOL bCopyText = TRUE; BOOL bContentAccess = TRUE;
	BOOL bAnyExceptExtractPages = TRUE;
	m_pAmdEdtDoc->GetPerms(bModify, bInsertDelRotate, bCommentSign,
		bFillFormSign, bCopyText, bContentAccess, bAnyExceptExtractPages);
	if (!bInsertDelRotate) {
		CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PERMISSION_RESTRICTION);
		
		CString csTitle;
		CAmdEdt_PromptDlg dlg(csTitle, csTip, NULL);
		dlg.DoModal();
		return;
	}
	CFileDialog dlg(TRUE, L".pdf", L"", OFN_FILEMUSTEXIST, L"PDF Files(*.pdf)|*.pdf||");
	if (IDOK != dlg.DoModal()) {
		return;
	}
	CString csFileName = dlg.GetPathName();
	int nTimes = 0;
	int nRet = -1;
	IPDF_Document* pPDDoc = PDSDK_NewDocument();
	if (pPDDoc) {
		nRet = pPDDoc->Open(csFileName);
		if (PDF_OPEN_ERROR_PASSWORD == nRet) {
			CString csTitle = csFileName;
			CString csFile = csFileName;
			int nPos2 = csFile.ReverseFind(L'\\');
			if (nPos2 > 0) {
				csTitle = csFile.Right(csFile.GetLength() - nPos2 - 1);
			}
			CPDFPT_DlgPassword dlg;
			dlg.Init(csFile, csTitle,L"", L"");
			while (nTimes < 3) {
				if (IDOK == dlg.DoModal()) {
					CStringA csTemp = _UnicodeToUtf8(dlg.m_csPassword);
					pPDDoc->InputPassword(csTemp);
					nRet = pPDDoc->Open(csFileName, 0);
					if (nRet == PDF_OPEN_ERROR_SUCCESS) {
						break;
					}
				}
				else {
					pPDDoc->Close();
					PDSDK_ReleaseDocument(pPDDoc);
					pPDDoc = NULL;
					return;
				}
				++nTimes;
			}
		}
		
		int iStartPage = -1;
		int iEndPage = -1;
		if (!GetSelPages(iStartPage, iEndPage)) {
			return;
		}

		if (PDF_OPEN_ERROR_SUCCESS == nRet) {
			CInsertFilesDlg dlg;
			dlg.m_csFilePath = csFileName;
			dlg.m_nPageCount = m_pAmdEdtDoc->GetPageCount();
			dlg.m_nSrcPages = pPDDoc->GetPageCount();
			dlg.m_nStartInsert = iStartPage;
			if (IDOK == dlg.DoModal()) {
				CUIntArray arrSrcPages;
				if (dlg.m_bAllPage) {
					for (int i = 0; i < dlg.m_nSrcPages; i++) {
						arrSrcPages.Add(i);
					}
				}
				else {
					CUIntArray arrStarts;
					CUIntArray arrCounts;
					CString csRange = dlg.m_csRange;
					if (csRange.GetLength() > 0) {
						csRange.TrimLeft(L'-');
						csRange.TrimRight(L'-');
						csRange.TrimLeft(L',');
						csRange.TrimRight(L',');
						csRange += L",";
						_GetSelRangeNodeFromString(csRange, arrStarts, arrCounts);

					}
					int nSels = arrStarts.GetSize();
					for (int i = 0; i < nSels; i++) {
						int iStart = arrStarts[i];
						int nCount = arrCounts[i];
						for (int j = 0; j < nCount; j++) {
							int iPage = iStart + j;
							if (1 == dlg.m_OddEvenPages) {
								if (iPage % 2 == 0) {
									arrSrcPages.Add(iPage);
								}
							}
							else if (2 == dlg.m_OddEvenPages) {
								if (iPage % 2 != 0) {
									arrSrcPages.Add(iPage);
								}
							}
							else {
								arrSrcPages.Add(iPage);
							}

						}
					}
				}
				
				if (arrSrcPages.GetSize() == 0) {
					if (pPDDoc->GetPageCount() == 1) {
						arrSrcPages.Add(0);
					}
				}
				m_iCurInsertAt = dlg.m_nStartInsert;
				m_pAmdEdtDoc->InsertPages(m_iCurInsertAt, pPDDoc, arrSrcPages);
				m_pAmdEdtDoc->SetChanged(TRUE);
			}
		}
		this->SetFocus();

		pPDDoc->Close();
		PDSDK_ReleaseDocument(pPDDoc);
	}
}


void CAmdEdt_NavPageThumbnView::OnInsertpageFromimage()
{
	if (NULL == m_pCurSelPage) {
		return;
	}
}

static BOOL _OpenPDFFile(IPDF_Document* pPDDoc, const CString& csFile) {
	BOOL ret = TRUE;
	if (pPDDoc) {
		int nTimes = 0;
		int n = pPDDoc->Open(csFile);
		if (PDF_OPEN_ERROR_PASSWORD == n) {
			CString csTitle = csFile;
			int nPos2 = csFile.ReverseFind(L'\\');
			if (nPos2 > 0) {
				csTitle = csFile.Right(csFile.GetLength() - nPos2 - 1);
			}
			CPDFPT_DlgPassword dlg;
			dlg.Init(csFile, csTitle,L"", L"");
			while (nTimes < 3) {
				if (IDOK == dlg.DoModal()) {
					CStringA csTemp = _UnicodeToUtf8(dlg.m_csPassword);
					pPDDoc->InputPassword(csTemp);
					int nRet = pPDDoc->Open(csFile, 0);
					if (nRet == PDF_OPEN_ERROR_SUCCESS) {
						ret = TRUE;
						break;
					}
				}
				else {
					pPDDoc->Close();
					PDSDK_ReleaseDocument(pPDDoc);
					pPDDoc = NULL;
					ret = FALSE;
					break;
				}
				nTimes++;
			}
		}
		else if (PDF_OPEN_ERROR_SUCCESS == n) {
			ret = TRUE;
		}
	}
	return ret;
}
void CAmdEdt_NavPageThumbnView::OnEditpagethumbnReplacepage()
{
	
	BOOL bModify = TRUE; BOOL bInsertDelRotate = TRUE; BOOL bCommentSign = TRUE;
	BOOL bFillFormSign = TRUE; BOOL bCopyText = TRUE; BOOL bContentAccess = TRUE;
	BOOL bAnyExceptExtractPages = TRUE;
	m_pAmdEdtDoc->GetPerms(bModify, bInsertDelRotate, bCommentSign,
		bFillFormSign, bCopyText, bContentAccess, bAnyExceptExtractPages);
	if (!bInsertDelRotate || !bModify) {
		CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PERMISSION_RESTRICTION);
		
		CString csTitle;
		CAmdEdt_PromptDlg dlg(csTitle, csTip, NULL);
		dlg.DoModal();
		return;
	}
	int iStartPage = -1;
	int iEndPage = -1;
	if (!GetSelPages(iStartPage, iEndPage)) {
		return;
	}

	CReplacePagesDlg dlg;
	dlg.m_nOrgCount = m_pAmdEdtDoc->GetPageCount();
	dlg.m_nOrgFrom = iStartPage;
	dlg.m_nOrgTo = iEndPage;
	dlg.m_csOrgFile = m_pAmdEdtDoc->GetTitle();
	if (IDOK == dlg.DoModal()) {
		if (dlg.m_csReplaceFile.IsEmpty()) {
			return;
		}
		int iStart = dlg.m_nOrgFrom;
		int iTo = dlg.m_nOrgTo;
		int nToPlaces = iTo - iStart + 1;

		int nReplaceCount = nToPlaces;
		int iReplaceStart = dlg.m_nReplaceFrom;
		int iReplaceTo = dlg.m_nReplaceTo;
		int nReplaces = iReplaceTo - iReplaceStart + 1;

		IPDF_Document* pReplaceDoc = PDSDK_NewDocument();
		if (pReplaceDoc) {
			if (!_OpenPDFFile(pReplaceDoc, dlg.m_csReplaceFile)) {
				PDSDK_ReleaseDocument(pReplaceDoc);
				return;
			}	
		}
		m_pAmdEdtDoc->GetUndo()->BeginGroup(L"Replace Pages");
		if (nReplaces > nToPlaces) {
			
			int iInsertAt = iStart + nToPlaces;
			CUIntArray arrs;
			for (int i = 0; i < (nReplaces - nToPlaces); i++) {
				arrs.InsertAt(0, iReplaceTo + i);
				m_arrSelPages.Add(iReplaceTo + i);
			}
			if (arrs.GetSize() > 0) {
				m_pAmdEdtDoc->InsertPages(iInsertAt, pReplaceDoc, arrs);
			}

		}else if(nReplaces < nToPlaces){
			nReplaceCount = nReplaces;
		}
		CUIntArray arrs;
		for (int i = 0; i < nReplaceCount; i++) {
			arrs.Add(iReplaceStart + i);
		}

		m_pAmdEdtDoc->ReplacePages(iStart, pReplaceDoc, arrs);

		m_pAmdEdtDoc->GetUndo()->EndGroup();

		pReplaceDoc->Close();
		PDSDK_ReleaseDocument(pReplaceDoc);

		m_pAmdEdtDoc->SetChanged(TRUE);
	}
}


void CAmdEdt_NavPageThumbnView::OnEditpagethumbnExtractpage()
{
	
	BOOL bModify = TRUE; BOOL bInsertDelRotate = TRUE; BOOL bCommentSign = TRUE;
	BOOL bFillFormSign = TRUE; BOOL bCopyText = TRUE; BOOL bContentAccess = TRUE;
	BOOL bAnyExceptExtractPages = TRUE;
	m_pAmdEdtDoc->GetPerms(bModify, bInsertDelRotate, bCommentSign,
		bFillFormSign, bCopyText, bContentAccess, bAnyExceptExtractPages);
	if (!bAnyExceptExtractPages) {
		CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PERMISSION_RESTRICTION);
		
		CString csTitle;
		CAmdEdt_PromptDlg dlg(csTitle, csTip, NULL);
		dlg.DoModal();
		return;
	}

	int iStartPage = -1;
	int iEndPage = -1;
	if (!GetSelPages(iStartPage, iEndPage)) {
		return;
	}
	GetSelRangeString();
	CExtractPageRangeDlg dlg;
	if (!m_csSelRange.IsEmpty()) {
		dlg.m_csSelRange = m_csSelRange;
	}
	dlg.m_iStartPage = iStartPage;
	dlg.m_nPageCount = m_pAmdEdtDoc->GetPageCount();
	if(IDOK == dlg.DoModal()){
		CUIntArray arrSrcPages;
		
		CUIntArray arrStarts;
		CUIntArray arrCounts;
		CString csRange = dlg.m_csRange;
		if (csRange.GetLength() > 0) {
			csRange.TrimLeft(L'-');
			csRange.TrimRight(L'-');
			csRange.TrimLeft(L',');
			csRange.TrimRight(L',');
			csRange += L",";
			_GetSelRangeNodeFromString(csRange, arrStarts, arrCounts);

		}
		else {
			return;
		}
		int nSels = arrStarts.GetSize();
		for (int i = 0; i < nSels; i++) {
			int iStart = arrStarts[i];
			int nCount = arrCounts[i];
			for (int j = 0; j < nCount; j++) {
				int iPage = iStart + j;
				if (1 == dlg.m_OddEvenPages) {
					if (iPage % 2 == 0) {
						arrSrcPages.Add(iPage);
					}
				}
				else if (2 == dlg.m_OddEvenPages) {
					if (iPage % 2 != 0) {
						arrSrcPages.Add(iPage);
					}
				}
				else {
					arrSrcPages.Add(iPage);
				}

			}
		}
		IPDF_Document* pPDDoc = PDSDK_NewDocument();
		pPDDoc->NewBlankDoc(1, 1, 0);
		if (m_pAmdEdtDoc->ExtractPages(arrSrcPages, pPDDoc)) {
			CString csTitle = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_UNTITLED);
			iAmdEdt_Document* pAmdDoc = theApp.OpenMemDoc(pPDDoc, csTitle);
			pAmdDoc->SetChanged(TRUE);
		
		}
		else {
			PDSDK_ReleaseDocument(pPDDoc);
		}
	}

}
void CAmdEdt_NavPageThumbnView::OnEditpagethumbnSplitDoc()
{
	
	BOOL bModify = TRUE; BOOL bInsertDelRotate = TRUE; BOOL bCommentSign = TRUE;
	BOOL bFillFormSign = TRUE; BOOL bCopyText = TRUE; BOOL bContentAccess = TRUE;
	BOOL bAnyExceptExtractPages = TRUE;
	m_pAmdEdtDoc->GetPerms(bModify, bInsertDelRotate, bCommentSign,
		bFillFormSign, bCopyText, bContentAccess, bAnyExceptExtractPages);
	if (!bAnyExceptExtractPages) {
		CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PERMISSION_RESTRICTION);
		
		CString csTitle;
		CAmdEdt_PromptDlg dlg(csTitle, csTip, NULL);
		dlg.DoModal();
		return;
	}
	SplitDocument();
}
void CAmdEdt_NavPageThumbnView::OnEditpagethumbnDeletepage()
{
	if (m_pAmdEdtDoc->GetPageCount() == 1) {
		return;
	}
	
	BOOL bModify = TRUE; BOOL bInsertDelRotate = TRUE; BOOL bCommentSign = TRUE;
	BOOL bFillFormSign = TRUE; BOOL bCopyText = TRUE; BOOL bContentAccess = TRUE;
	BOOL bAnyExceptExtractPages = TRUE;
	m_pAmdEdtDoc->GetPerms(bModify, bInsertDelRotate, bCommentSign,
		bFillFormSign, bCopyText, bContentAccess, bAnyExceptExtractPages);
	if (!bInsertDelRotate) {
		CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PERMISSION_RESTRICTION);
	
		CString csTitle;
		CAmdEdt_PromptDlg dlg(csTitle, csTip, NULL);
		dlg.DoModal();
		return;
	}
	CString csRange;
	GetSelRangeString();
	csRange = m_csSelRange;
	if (csRange.IsEmpty()) {
		ShowSelectPagesFirstPrompt();
		return;
	}

	int iSel = -1;
	if (csRange.GetLength() > 0) {
		CUIntArray arrStarts;
		CUIntArray arrCounts;
		_GetSelRangeNodeFromString(csRange, arrStarts, arrCounts);
		
		int nNode = arrStarts.GetSize();
		m_pAmdEdtDoc->GetUndo()->BeginGroup(L"Delete Pages");
		int nDels = 0;
		for (int i = 0; i < nNode; i++) {
			int start = arrStarts[i];
			int count = arrCounts[i];
			if (i == 0) {
				iSel = start-1;
			}
			m_pAmdEdtDoc->DeletePages(start-nDels, count);
			nDels += count;
		}
		m_arrSelPages.RemoveAll();
		m_pAmdEdtDoc->SetChanged(TRUE);

		m_pAmdEdtDoc->GetUndo()->EndGroup();

	}

}

void CAmdEdt_NavPageThumbnView::OnEditpagethumbnRotatepage()
{
	
	BOOL bModify = TRUE; BOOL bInsertDelRotate = TRUE; BOOL bCommentSign = TRUE;
	BOOL bFillFormSign = TRUE; BOOL bCopyText = TRUE; BOOL bContentAccess = TRUE;
	BOOL bAnyExceptExtractPages = TRUE;
	m_pAmdEdtDoc->GetPerms(bModify, bInsertDelRotate, bCommentSign,
		bFillFormSign, bCopyText, bContentAccess, bAnyExceptExtractPages);
	if (!bInsertDelRotate) {
		CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PERMISSION_RESTRICTION);
	
		CString csTitle;
		CAmdEdt_PromptDlg dlg(csTitle, csTip, NULL);
		dlg.DoModal();
		return;
	}

	CString csRange;
	GetSelRangeString();
	csRange = m_csSelRange;
	if (csRange.IsEmpty()) {
		ShowSelectPagesFirstPrompt();
		return;
	}

	if (csRange.GetLength() > 0) {
		CUIntArray arrStarts;
		CUIntArray arrCounts;
		_GetSelRangeNodeFromString(csRange, arrStarts, arrCounts);

		int nNode = arrStarts.GetSize();
		m_pAmdEdtDoc->GetUndo()->BeginGroup(L"Rotate Pages");
		int nDels = 0;
		for (int i = 0; i < nNode; i++) {
			int start = arrStarts[i];
			int count = arrCounts[i];
			for (int j = 0; j < count; j++) {
				int iPage = start + j;
				IPDF_Page* pPage = m_arrPageViews[iPage]->GetPDPage();
				int nRoate = pPage->GetRotate();
				if (nRoate - 1 > 0) {
					nRoate = (nRoate - 1) % 4;
				}
				else {
					nRoate = nRoate - 1 + 4;
				}

				m_pAmdEdtDoc->RotatePage(iPage, nRoate);
			}
		}
	
		m_pAmdEdtDoc->SetChanged(TRUE);

		m_pAmdEdtDoc->GetUndo()->EndGroup();
	}
}
void CAmdEdt_NavPageThumbnView::OnEditpagethumbnRotatepageRight()
{
	
	BOOL bModify = TRUE; BOOL bInsertDelRotate = TRUE; BOOL bCommentSign = TRUE;
	BOOL bFillFormSign = TRUE; BOOL bCopyText = TRUE; BOOL bContentAccess = TRUE;
	BOOL bAnyExceptExtractPages = TRUE;
	m_pAmdEdtDoc->GetPerms(bModify, bInsertDelRotate, bCommentSign,
		bFillFormSign, bCopyText, bContentAccess, bAnyExceptExtractPages);
	if (!bInsertDelRotate) {
		CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PERMISSION_RESTRICTION);
	
		CString csTitle;
		CAmdEdt_PromptDlg dlg(csTitle, csTip, NULL);
		dlg.DoModal();
		return;
	}

	CString csRange;
	GetSelRangeString();
	csRange = m_csSelRange;
	if (csRange.IsEmpty()) {
		ShowSelectPagesFirstPrompt();
		return;
	}

	if (csRange.GetLength() > 0) {
		CUIntArray arrStarts;
		CUIntArray arrCounts;
		_GetSelRangeNodeFromString(csRange, arrStarts, arrCounts);

		int nNode = arrStarts.GetSize();
		m_pAmdEdtDoc->GetUndo()->BeginGroup(L"Delete Pages");
		int nDels = 0;
		for (int i = 0; i < nNode; i++) {
			int start = arrStarts[i];
			int count = arrCounts[i];
			for (int j = 0; j < count; j++) {
				int iPage = start + j;
				IPDF_Page* pPage = m_arrPageViews[iPage]->GetPDPage();
				int nRoate = pPage->GetRotate();
				nRoate = (nRoate + 1) % 4;

				m_pAmdEdtDoc->RotatePage(iPage, nRoate);
			}
		}
		
		m_pAmdEdtDoc->SetChanged(TRUE);

		m_pAmdEdtDoc->GetUndo()->EndGroup();
	}
}

void CAmdEdt_NavPageThumbnView::OnEditpagethumbnEnlargepagethumbnails()
{
	int nScale = sizeof(gZoomFactors) / sizeof(double);
	if (++m_iCurScale >= nScale) {
		m_iCurScale = nScale - 1;
	}
	float zoom = gZoomFactors[m_iCurScale];
	m_pViewer->ZoomTo(PDF_ZOOMEMODE_CUSTOM, zoom);
	m_pViewer->SetRedrawFlag();
	this->Invalidate();
	
	this->SetScrolls();
}


void CAmdEdt_NavPageThumbnView::OnEditpagethumbnReducepagethumbnails()
{
	
	if (--m_iCurScale < 0) {
		m_iCurScale = 0;
	}
	float zoom = gZoomFactors[m_iCurScale];
	m_pViewer->ZoomTo(PDF_ZOOMEMODE_CUSTOM, zoom);
	m_pViewer->SetRedrawFlag();
	
	this->Invalidate();
	this->SetScrolls();
}

void CAmdEdt_NavPageThumbnView::RotateLeft()
{
	CString csRange;
	GetSelRangeString();
	csRange = m_csSelRange;
	if (csRange.IsEmpty()) {
		ShowSelectPagesFirstPrompt();
		return;
	}

	if (csRange.GetLength() > 0) {
		CUIntArray arrStarts;
		CUIntArray arrCounts;
		_GetSelRangeNodeFromString(csRange, arrStarts, arrCounts);

		m_pAmdEdtDoc->GetUndo()->BeginGroup(L"Rotate Pages");
		int nNode = arrStarts.GetSize();
		for (int i = nNode - 1; i >= 0; i--) {
			int start = arrStarts[i];
			int count = arrCounts[i];
			for (int j = 0; j < count; j++) {
				int iPage = start + j;
				IPDF_Page* pPage = m_arrPageViews[iPage]->GetPDPage();
				int nRoate = pPage->GetRotate();
				if (nRoate - 1 > 0) {
					nRoate = (nRoate - 1) % 4;
				}
				else {
					nRoate = nRoate - 1 + 4;
				}
				
				m_pAmdEdtDoc->RotatePage(iPage, nRoate);

			}
		}
		m_pAmdEdtDoc->SetChanged(TRUE);
		m_pAmdEdtDoc->GetUndo()->EndGroup();
	}

}
void CAmdEdt_NavPageThumbnView::RotateRight()
{
	CString csRange;
	GetSelRangeString();
	csRange = m_csSelRange;
	if (csRange.IsEmpty()) {
		ShowSelectPagesFirstPrompt();
		return;
	}

	if (csRange.GetLength() > 0) {
		CUIntArray arrStarts;
		CUIntArray arrCounts;
		_GetSelRangeNodeFromString(csRange, arrStarts, arrCounts);

		m_pAmdEdtDoc->GetUndo()->BeginGroup(L"Rotate Pages");
		int nNode = arrStarts.GetSize();
		for (int i = nNode - 1; i >= 0; i--) {
			int start = arrStarts[i];
			int count = arrCounts[i];
			for (int j = 0; j < count; j++) {
				int iPage = start + j;
				IPDF_Page* pPage = m_arrPageViews[iPage]->GetPDPage();
				int nRoate = pPage->GetRotate();
				nRoate = (nRoate + 1) % 4;
				m_pAmdEdtDoc->RotatePage(iPage, nRoate);
			}
		}
		m_pAmdEdtDoc->SetChanged(TRUE);
		m_pAmdEdtDoc->GetUndo()->EndGroup();
	}
}


void CAmdEdt_NavPageThumbnView::OnShowWindow(BOOL bShow, UINT nStatus)
{
	__super::OnShowWindow(bShow, nStatus);
	if (bShow) {
		OnInitialUpdate();
		if (m_pCurSelPage) {
			int iPage = GetPageViewIndex(m_pCurSelPage);
			if (iPage >= 0) {
				OnGotoPage(iPage);
			}
		}
		if (m_bPagesEditingMode) {
			if (m_pMainToolBar) {
				CMainFrame* pFrm = (CMainFrame*)AfxGetMainWnd();
				if (pFrm) {
					pFrm->SetMainToolGroupChecked(m_pMainToolBar->GetCurrentGroupBtnID());
					CRect rc;
					m_pMainToolBar->GetWindowRect(&rc);
					pFrm->CenterMainToolsAtHorz(rc.left + rc.Width() / 2);
					pFrm->SetMainToolPaneCanDraw(TRUE);
				}
				
			}
		}
	}
	
}

void CAmdEdt_NavPageThumbnView::SplitDocument()
{
	
	CSplitPDFDlg dlgSplit;
	BOOL bBkm = FALSE;
	if (m_pAmdEdtDoc->GetPDDoc()) {
		IPDF_BookmarkTree* pTree = (m_pAmdEdtDoc->GetPDDoc()->GetBookmarks());
		if (!pTree) {
			bBkm = FALSE;
		}
		else {
			if (pTree->GetFirstChild(NULL)) {
				bBkm = TRUE;
			}
		}
	}
	dlgSplit.m_bHasBookmark = bBkm;
	if (IDOK == dlgSplit.DoModal()) {
		CString csFile = m_pAmdEdtDoc->GetPath();
		CStringA csPwd = _UnicodeToUtf8(m_pAmdEdtDoc->GetPassword());
		int nPos = csFile.ReverseFind(L'\\');
		int nPos2 = csFile.ReverseFind(L'.');
		if (nPos <= 0 || nPos2 <= 0 || nPos >= nPos2) {
			return;
		}

		
		CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_SPLITTING);
		CAmdEdt_ProgressPanel uiProgress(this, csTip);
		uiProgress.SetText(csTip);
		uiProgress.GoModal();
		

		
		CString csPath = csFile.Left(nPos);
		CString csTitle = csFile.Mid(nPos + 1, nPos2 - nPos - 1);
		CString csTargetFolder;
		if (dlgSplit.m_outputDlg.m_bSameFolder) {
			csTargetFolder = csPath;
		}
		else {
			csTargetFolder = dlgSplit.m_outputDlg.m_csFolder;
		}
		
		csTargetFolder += L"\\";
		csTargetFolder += csTitle;
		CString csTemp = csTargetFolder;
		int n = 1;
		while (::PathFileExists(csTemp)) {
			csTemp = csTargetFolder;
			CString cs;
			cs.Format(L"%d", n);
			n++;
			csTemp += cs;
			if (n > 1000) {
				break;
			}
		}
		csTargetFolder = csTemp;
		::CreateDirectory(csTargetFolder, NULL);
		csTargetFolder += L"\\";
		LPCSTR szPwd = csPwd.GetLength() > 0 ? (LPCSTR)csPwd : NULL;
		if (0 == dlgSplit.m_nSplitType) {
			_SpitPDF_Pages(csFile, szPwd, dlgSplit.m_nMaxPage, csTargetFolder,
				dlgSplit.m_outputDlg.m_bUseLabel, dlgSplit.m_outputDlg.m_nFileName == 1,
				dlgSplit.m_outputDlg.m_csLabel, dlgSplit.m_outputDlg.m_csSep, csTitle,
				dlgSplit.m_outputDlg.m_bOverwrite, &uiProgress);
		}
		else if (1 == dlgSplit.m_nSplitType) {
			_SplitPDF_FileSize(csFile, szPwd, dlgSplit.m_nMaxMB, csTargetFolder,
				dlgSplit.m_outputDlg.m_bUseLabel, dlgSplit.m_outputDlg.m_nFileName == 1,
				dlgSplit.m_outputDlg.m_csLabel, dlgSplit.m_outputDlg.m_csSep, csTitle,
				dlgSplit.m_outputDlg.m_bOverwrite, &uiProgress);
		}
		else if (2 == dlgSplit.m_nSplitType) {
			_SplitPDF_Outline(csFile, szPwd, dlgSplit.m_outputDlg.m_bOverwrite,
				csTargetFolder, &uiProgress);
		}
		if (!uiProgress.Cancelled()) {
			if (dlgSplit.m_outputDlg.m_bSameFolder) {
				ShellExecute(0, L"open", L"Explorer.exe", csTargetFolder, 0, SW_SHOW);
			}
			else {
				ShellExecute(0, L"open", L"Explorer.exe", dlgSplit.m_outputDlg.m_csFolder, 0, SW_SHOW);
			}
		}
	}
}

void CAmdEdt_NavPageThumbnView::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	
	if (nChar == VK_F11) {
		m_pPDFView->OnKeyDown(nChar, nRepCnt, nFlags);
	}
	else if (nChar == VK_ESCAPE) {
		m_pPDFView->OnKeyDown(nChar, nRepCnt, nFlags);
	}
	else if (nChar == VK_HOME) {
		
		m_pViewer->ScrollToPosY(0);
		m_pViewer->SetRedrawFlag();
		this->Invalidate();
	}
	else if (nChar == VK_PRIOR) {
		CRect rcClient;
		this->GetClientRect(rcClient);
		m_pViewer->Scroll(0, -rcClient.Height());
		






		if (m_pVScrollBar) {
			m_pVScrollBar->SetScrollPos(m_pViewer->GetCurScrollPosY());
		}

		m_pViewer->SetRedrawFlag();
		this->Invalidate();

	}
	else if (nChar == VK_NEXT) {
		CRect rcClient;
		this->GetClientRect(rcClient);
		m_pViewer->Scroll(0, rcClient.Height());
		






		if (m_pVScrollBar) {
			m_pVScrollBar->SetScrollPos(m_pViewer->GetCurScrollPosY());
		}

		m_pViewer->SetRedrawFlag();
		this->Invalidate();

	}
	else if (nChar == VK_END) {
		int nPages = m_pAmdEdtDoc->GetPageCount();
		CThumbnPageView* pView = this->GetPageView(nPages - 1);
		if (pView) {
			CRect rcPage;
			pView->GetPageRect(rcPage, TRUE);
			m_pViewer->ScrollToPosY(rcPage.bottom);
			m_pViewer->SetRedrawFlag();
			this->Invalidate();
		}
		
	}
	else if (nChar == VK_UP) {
		m_pViewer->Scroll(0, -m_nScrollStep_Y);
		






		if (m_pVScrollBar) {
			m_pVScrollBar->SetScrollPos(m_pViewer->GetCurScrollPosY());
		}
		
		m_pViewer->SetRedrawFlag();
		this->Invalidate();
	}
	else if (nChar == VK_DOWN) {
		m_pViewer->Scroll(0, m_nScrollStep_Y);
		






		if (m_pVScrollBar) {
			m_pVScrollBar->SetScrollPos(m_pViewer->GetCurScrollPosY());
		}
		
		m_pViewer->SetRedrawFlag();
		this->Invalidate();
	}
	else if (nChar == VK_DELETE) {
		if (m_bPagesEditingMode && IsWindowVisible()) {
			this->OnEditpagethumbnDeletepage();
		}
	}
	else {
		if (nChar == L'P') {
			BOOL bC = (HIBYTE(::GetKeyState(VK_CONTROL)) != 0);
			if (bC) {
				m_pPDFView->OnFilePrint();
			}
		}
	}
	CView::OnKeyDown(nChar, nRepCnt, nFlags);
}
void CAmdEdt_NavPageThumbnView::OnFilePrint()
{
	if (m_pPDFView) {
		m_pPDFView->OnFilePrint();
	}
}
LRESULT CAmdEdt_NavPageThumbnView::OnIdleUpdateCmdUI(WPARAM wParam, LPARAM lParam)
{
	if (m_pTitleWnd) {
		int iSelItem = -1;
		if(m_pCurSelPage){
			iSelItem = 1;
		}
		m_pTitleWnd->OnUpdateBtns(iSelItem, GetPageCount());
	}
	return 1L;
}



void CThumbnPageView::LoadAnnots()
{
	if (m_pPDPage == NULL) {
		return;
	}
	if (NULL == m_pAnnotList) {
		m_pAnnotList = m_pPDPage->LoadAnnotList();
	}
}
void CThumbnPageView::DisplayAnnots(CDC* pDC, int showwidget)
{
	LoadAnnots();

	IPDF_Matrix* pCTM = PDSDK_NewMatrix();
	GetCTM(pCTM);
	
	
	
	CRect rcPage;
	GetPageRect(rcPage, FALSE);   
	int nSavedDC = pDC->SaveDC();
	pDC->IntersectClipRect(rcPage);

	
	IPDF_WindowsDevice* pWinDevice = PDSDK_CreateWindowsDevice();
	pWinDevice->Attach(pDC->GetSafeHdc());
	if (m_pAnnotList) {
		int nAnnots = m_pAnnotList->Count();
		for (int i = 0; i < nAnnots; i++) {
			IPDF_Annot* pSDKAnnot = m_pAnnotList->GetAnnot(i);
			if (NULL == pSDKAnnot) {
				return;
			}
			int nType = pSDKAnnot->GetType();
			
			{
				PDSDK_FloatRect r = pSDKAnnot->GetRect();
				PDSDK_FloatPoint pts[4];
				pts[0].x = r.left;  pts[0].y = r.bottom;
				pts[1].x = r.right; pts[1].y = r.bottom;
				pts[2].x = r.right; pts[2].y = r.top;
				pts[3].x = r.left;  pts[3].y = r.top;
				for (int k = 0; k < 4; ++k) pCTM->TransformPoint(&pts[k]);
				float fx1 = min(min(pts[0].x, pts[1].x), min(pts[2].x, pts[3].x));
				float fy1 = min(min(pts[0].y, pts[1].y), min(pts[2].y, pts[3].y));
				float fx2 = max(max(pts[0].x, pts[1].x), max(pts[2].x, pts[3].x));
				float fy2 = max(max(pts[0].y, pts[1].y), max(pts[2].y, pts[3].y));
				CRect rcAnnot((int)fx1, (int)fy1, (int)fx2, (int)fy2);
				if (rcAnnot.right < rcPage.left || rcAnnot.left > rcPage.right ||
					rcAnnot.bottom < rcPage.top || rcAnnot.top > rcPage.bottom)
					continue;
			}
	
	
	
	
	
			
				IPDF_Page* pPage = GetPDPage();
				
				
				RENDER_OPTION opt;
				opt.m_BackColor = RGB(255, 255, 255);
				opt.m_ForeColor = RGB(0, 0, 0);
				opt.m_ColorMode = PDSDK_RENDER_COLOR_NORMAL;
				opt.m_Flags = PDSDK_RENDER_CLEARTYPE;
				pSDKAnnot->DrawAnnot(pPage, pWinDevice, pCTM, ANNOT_APPEARANCE_NORMAL, &opt);
	
		}

	}
	pDC->RestoreDC(nSavedDC);
	pWinDevice->Release();
	pCTM->Release();

}





































































BOOL CAmdEdt_NavPageThumbnView::IsMainToolBarVisible()
{
	
	return (m_pMainToolBar != NULL && m_pMainToolBar->GetSafeHwnd() != NULL
	        && ::IsWindowVisible(m_pMainToolBar->GetSafeHwnd())) ? TRUE : FALSE;
}

CRect CAmdEdt_NavPageThumbnView::GetMainToolBarPos()
{
	CRect rc(0, 0, 0, 0);
	if (m_pMainToolBar != NULL && m_pMainToolBar->GetSafeHwnd() != NULL) {
		m_pMainToolBar->GetWindowRect(&rc);
	}
	return rc;
}

CRect CAmdEdt_NavPageThumbnView::GetMainToolBarContentRect()
{
	CRect rcOut(0, 0, 0, 0);
	if (m_pMainToolBar == NULL || m_pMainToolBar->GetSafeHwnd() == NULL) {
		return rcOut;
	}
	CRect rcUnion(0, 0, 0, 0);
	BOOL bAny = FALSE;
	for (int i = 0; i < 256; i++) {
		CAmdEdt_MainToolBtn* pBtn = m_pMainToolBar->GetBtn(i);
		if (pBtn == NULL) {
			break;
		}
		if (!pBtn->IsVisible()) {
			continue;
		}
		CRect rc;
		pBtn->GetRect(rc);
		if (rc.IsRectEmpty()) {
			continue;
		}
		if (!bAny) {
			rcUnion = rc;
			bAny = TRUE;
		}
		else {
			rcUnion.UnionRect(&rcUnion, &rc);
		}
	}
	if (!bAny) {
		return rcOut;
	}
	m_pMainToolBar->ClientToScreen(&rcUnion);
	return rcUnion;
}

BOOL CAmdEdt_NavPageThumbnView::CreateMainToolbar()
{
	if (!m_bPagesEditingMode) {
		return FALSE;
	}
	if (m_pMainToolBar) {
		return TRUE;
	}
	m_pMainToolBar = new CMainToolbar();
	if (!m_pMainToolBar->Create(NULL, NULL, WS_CHILD | WS_CLIPCHILDREN, CRect(0, 0, 0, 0), this, 0)) {
		return FALSE;
	}

	
	CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();
	int iGroup = 4;
	m_pMainToolBar->LoadBtns(iGroup);
	int w = 0, h = 0;
	m_pMainToolBar->CalcSize(w, h);
	m_pMainToolBar->MoveWindow(CRect(0, 0, w, h));
	CenterMainToolbar();

	m_pMainToolBar->ShowWindow(SW_SHOW);
	m_pMainToolBar->UpdateWindow();
	return TRUE;
}

void CAmdEdt_NavPageThumbnView::CenterMainToolbar()
{
	CRect rcView;
	this->GetClientRect(&rcView);
	if (rcView.Width() == 0 || rcView.Height() == 0) {
		return;
	}
	if (m_pMainToolBar) {
		
		CRect rcBar = amdfloatbars::FitMainToolbar(m_pMainToolBar, rcView);
		m_pMainToolBar->SetWindowPos(NULL, rcBar.left, rcBar.top,
		                             rcBar.Width(), rcBar.Height(), SWP_NOZORDER);

		CMainFrame* pFrm = (CMainFrame*)AfxGetMainWnd();
		if (pFrm) {
			CRect rc;
			m_pMainToolBar->GetWindowRect(&rc);
			pFrm->CenterMainToolsAtHorz(rc.left + rc.Width() / 2);
			pFrm->SetMainToolPaneCanDraw(TRUE);
		}
		
		amdfloatbars::SyncToMainFrame();
	}
}

