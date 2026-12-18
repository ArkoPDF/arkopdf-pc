#include "pch.h"
#include "../resource.h"
#include "mainfrm_titletabbar.h"

#include "../MainFrm.h"
#include "../AmindPDF.h"
#include "../AmindPDFView.h"
#include "../Amd_Language.h"
#include "../ChildFrm.h"
#include "../AmindPDFDoc.h"


namespace amdplugin { void RunTaskPluginForFile(CWnd* pParent, const CString& inputPath); }


#include "mainfrm_titlebtns.h"
#include "../ui_style.h"
#include "../SkinMgr/SkinMgr.h"
#include "../widgets/menu.h"
#include "../ChildFrm.h"

CAmdEdt_Tab::CAmdEdt_Tab()
{
	m_pAssociateWnd = NULL;
	m_rect.SetRectEmpty();

	m_state = NormalTab;
	m_pAssociateWnd = NULL;
	m_csLabel = L"";
	m_bHilightCloseBtn = FALSE;
	m_bPressedCloseBtn = FALSE;
	m_rcCloseBtn.SetRectEmpty();
	m_pCloseBtnBmp = NULL;
	m_pCloseBtnBmpHov = NULL;
	m_bFixed = FALSE;
	m_pFont = NULL;
	m_bCloseCanceld = FALSE;
	
}
static void gDrawTabBorder(CDC* pDC, BOOL bHilight, CRect& rc)
{

	Gdiplus::Graphics g(pDC->GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	CRect rcBtn = rc;
	int nRadius = 8;
	GraphicsPath path;
	path.AddLine(rcBtn.left, rcBtn.bottom + 1, rcBtn.left, rcBtn.top + nRadius);
	path.AddArc(Gdiplus::Rect(rcBtn.left, rcBtn.top, nRadius, nRadius), 180, 90);
	path.AddLine(rcBtn.left + nRadius, rcBtn.top, rcBtn.right - nRadius, rcBtn.top);
	path.AddArc(Gdiplus::Rect(rcBtn.right - nRadius, rcBtn.top, nRadius, nRadius), 270, 90);
	path.AddLine(rcBtn.right, rcBtn.top + nRadius, rcBtn.right, rcBtn.bottom + 1);
	path.AddLine(rcBtn.right, rcBtn.bottom + 1, rcBtn.left, rcBtn.bottom + 1);
	Gdiplus::Pen pen(Color::White, 1);
	g.DrawPath(&pen, &path);
	SolidBrush brush(Color(255, 255, 255, 255));
	g.FillPath(&brush, &path);
	















}

static void gDrawTabContent(CDC* pDC, BOOL bSelected,const CRect& rc, CString& csLabel, IPDF_DIBitmap* pCloseBmp, CRect& outCloseBmp)
{
	













	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	pWinDC->Attach(pDC->GetSafeHdc());

	
	CRect rcText = rc;
	CRect rcClose;
	if (pCloseBmp) {
		rcClose = rc;
		rcClose.left = rcClose.right - pCloseBmp->GetWidth();
		
		rcClose.top += (rc.Height() - pCloseBmp->GetHeight()) / 2;
		rcClose.bottom = rcClose.top + pCloseBmp->GetHeight();
		rcText.right = rcClose.left - 1;

		
		pWinDC->SetDIBits(pCloseBmp, rcClose.left, rcClose.top);

		outCloseBmp = rcClose;
	}
	
	
	pDC->SetTextColor(bSelected ? RGB(0,0,0) : RGB(255,255,255));
	pDC->SetBkMode(TRANSPARENT);
	pDC->DrawText(csLabel, rcText, DT_NOPREFIX | DT_SINGLELINE | DT_CENTER | DT_VCENTER | DT_END_ELLIPSIS);

	

}
static void _DrawImage(Gdiplus::Graphics&  graphics, Image* pImage, int iCount, CRect rect, BOOL bHilight)
{
	RectF grect;
	grect.X = (Gdiplus::REAL)rect.left;
	grect.Y = (Gdiplus::REAL)rect.top;
	grect.Width = (Gdiplus::REAL)rect.Width();
	grect.Height = (Gdiplus::REAL)rect.Height();
	int	iButtonIndex = 0;
	if (bHilight && iCount >= 2)
		iButtonIndex = 2;
	else iButtonIndex = 1;

	RectF rcDest = grect;
	if (pImage)
	{
		int iWidth = pImage->GetWidth() / iCount;
		int iHeight = pImage->GetHeight();
		int nOffsetX = (rect.Width() - iWidth) / 2;
		int nOffsetY = (rect.Height() - iHeight) / 2;
		rcDest.X += nOffsetX;
		rcDest.Y += nOffsetY;

		rcDest.Width = iWidth;
		rcDest.Height = iHeight;
		graphics.DrawImage(pImage, rcDest, (Gdiplus::REAL)iWidth*iButtonIndex, 0, (Gdiplus::REAL)iWidth, (Gdiplus::REAL)iHeight, UnitPixel);
	}
}

void CAmdEdt_Tab::SetBmps(IPDF_DIBitmap* pCloseBtnBmp, IPDF_DIBitmap* pCloseBmpHov){
	m_pCloseBtnBmp = pCloseBtnBmp;
	m_pCloseBtnBmpHov = pCloseBmpHov;
}

void CAmdEdt_Tab::Draw(CDC* pDC)
{
	

	CRect rcInner = m_rect;

	rcInner.DeflateRect(1, 0);
	rcInner.top += 1;
	rcInner.right += 1;
	
	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	pWinDC->Attach(pDC->GetSafeHdc());

	Gdiplus::Graphics g(pDC->GetSafeHdc());
	g.SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAlias);
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	CSkinMgr* pMgr = CSkinMgr::Get();
	
	Gdiplus::Color clrTabBg = pMgr->m_clrTabNormal;
	switch (m_state)
	{
	case CAmdEdt_Tab::NormalTab:
	{
		clrTabBg = pMgr->m_clrTabNormal;
		CSkinMgr::DrawRoundRect(g, m_rect, 6.f, 1.f, pMgr->m_clrTabNormal, TRUE, pMgr->m_clrTabNormal);

	}
	break;
	case CAmdEdt_Tab::HilightTab:
	{

		clrTabBg = pMgr->m_clrTabHov;
		CSkinMgr::DrawRoundRect(g, m_rect, 6.f, 1.f, pMgr->m_clrTabSel, TRUE, pMgr->m_clrTabHov);

	}
	break;
	case CAmdEdt_Tab::SelectedTab:
	{

		clrTabBg = pMgr->m_clrTabSel;
		CSkinMgr::DrawRoundRect(g, m_rect, 6.f, 1.f, pMgr->m_clrTabSel, TRUE, pMgr->m_clrTabSel);


	}
		break;
	default:
		break;
	}
	rcInner.left += 8;
	rcInner.right -= 8;
	int nCloseBtnW = 14;

		m_rcCloseBtn = rcInner;
		m_rcCloseBtn.left = m_rcCloseBtn.right - nCloseBtnW;
		m_rcCloseBtn.top = rcInner.top + (rcInner.Height() - nCloseBtnW) / 2;
		m_rcCloseBtn.bottom = m_rcCloseBtn.top + nCloseBtnW;

	



	Gdiplus::RectF rcText;
	rcText.X = rcInner.left;
	rcText.Y = rcInner.top;
	rcText.Width = rcInner.Width()- nCloseBtnW;
	rcText.Height = rcInner.Height();
	CSkinMgr::DrawText(g, m_csLabel, rcText,TRUE, TRUE, TRUE,
		pMgr->m_clrTabTextNormal, pMgr->m_csFontMain, pMgr->m_fTabFontSize, FontStyleRegular);


	








	if (m_bHilightCloseBtn || m_bPressedCloseBtn) {
		int nLum = (clrTabBg.GetR() * 299 + clrTabBg.GetG() * 587 + clrTabBg.GetB() * 114) / 1000;
		Gdiplus::Color clrTarget = (nLum > 150)
			? Gdiplus::Color(255, 0, 0, 0)
			: Gdiplus::Color(255, 255, 255, 255);
		float t = m_bPressedCloseBtn ? 0.22f : 0.11f;
		Gdiplus::Color clrCircle = CSkinMgr::MixColor(clrTabBg, clrTarget, t);
		int d = m_rcCloseBtn.Width() + 4;
		int cx = (m_rcCloseBtn.left + m_rcCloseBtn.right) / 2;
		int cy = (m_rcCloseBtn.top + m_rcCloseBtn.bottom) / 2;
		Gdiplus::SolidBrush brCircle(clrCircle);
		g.FillEllipse(&brCircle, (Gdiplus::REAL)(cx - d / 2), (Gdiplus::REAL)(cy - d / 2),
			(Gdiplus::REAL)d, (Gdiplus::REAL)d);
	}

	
	IPDF_DIBitmap* pCloseBmp = (m_bHilightCloseBtn || m_bPressedCloseBtn)
		? m_pCloseBtnBmpHov : m_pCloseBtnBmp;
	if (pCloseBmp) {
		int left = m_rcCloseBtn.left + (m_rcCloseBtn.Width() - pCloseBmp->GetWidth()) / 2;
		int top = m_rcCloseBtn.top + (m_rcCloseBtn.Height() - pCloseBmp->GetHeight()) / 2;
		pWinDC->SetDIBits(pCloseBmp, left, top);
	}
	pWinDC->Release();
	
}
void CAmdEdt_Tab::SetRect(const CRect& rc, int nSelExpand)
{
	m_rect = rc; 
}

CAmdEdt_TabMgr::CAmdEdt_TabMgr()
{
	m_nCurOffset = 0;
	m_nStartLeft = 140;
	m_nStartTop = 1;


	m_nTabWidth = 300;
	m_nTabHeight = 30;

	m_nBarWidth = 1200;
	m_nBarHeight = 50;
	m_pCloseBtnBmp = NULL;
	m_pCloseBtnBmpHov = NULL;

	m_pTextFont = NULL;

	m_pNewFileBtn = NULL;
	m_iRClickedTab = -1;
}
CAmdEdt_TabMgr::~CAmdEdt_TabMgr()
{
	int nTabs = m_arrTabs.GetSize();
	for (int i = 0; i < nTabs; i++)
	{
		CAmdEdt_Tab* p = m_arrTabs.GetAt(i);
		if (NULL == p) continue;
		delete p;
	}
	m_arrTabs.RemoveAll();

	
	if (m_pCloseBtnBmp) {
		m_pCloseBtnBmp->Release();
	}
	if (m_pCloseBtnBmpHov) {
		m_pCloseBtnBmpHov->Release();
	}
	if (m_pNewFileBtn) {
		delete m_pNewFileBtn;
	}
}

void CAmdEdt_TabMgr::AddNewTab(CWnd* pTabAssociatedWnd)
{
	CAmdEdt_Tab* pTab = new CAmdEdt_Tab;
	pTab->SetTextFont(m_pTextFont);
	pTab->SetAssociateWnd(pTabAssociatedWnd);
	pTab->SetSate(CAmdEdt_Tab::SelectedTab);
	
	pTab->SetBmps(m_pCloseBtnBmp, m_pCloseBtnBmpHov);
	m_arrTabs.Add(pTab);

	CString csLabel = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_TAB_TITLE_HOME);
	CMDIChildWnd* pChildWnd = (CMDIChildWnd*)pTabAssociatedWnd;
	if (pChildWnd) {
		csLabel = pChildWnd->GetActiveView()->GetDocument()->GetTitle();
		int nPos = csLabel.ReverseFind(L'.');
		if (nPos > 0) {
			csLabel = csLabel.Left(nPos);
		}
	}
	pTab->SetLabel(csLabel);
	int nTabs = m_arrTabs.GetSize();
	for (int i = 0; i < nTabs; i++)
	{
		CAmdEdt_Tab* p = m_arrTabs.GetAt(i);
		if (NULL == p) continue;
		if (p != pTab && p->GetState() == CAmdEdt_Tab::SelectedTab)
		{
			p->SetSate(CAmdEdt_Tab::NormalTab);
			break;
		}
	}
	CalcTabLayout();
}
void CAmdEdt_TabMgr::AddNewTab_Wnd(CWnd* pTabAssociatedWnd, const CString& csTitle)
{
	CAmdEdt_Tab* pTab = new CAmdEdt_Tab;
	pTab->SetTextFont(m_pTextFont);
	pTab->SetAssociateWnd(pTabAssociatedWnd);
	pTab->SetSate(CAmdEdt_Tab::SelectedTab);
	
	pTab->SetBmps(m_pCloseBtnBmp, m_pCloseBtnBmpHov);
	m_arrTabs.Add(pTab);

	pTab->SetLabel(csTitle);
	int nTabs = m_arrTabs.GetSize();
	for (int i = 0; i < nTabs; i++)
	{
		CAmdEdt_Tab* p = m_arrTabs.GetAt(i);
		if (NULL == p) continue;
		if (p != pTab && p->GetState() == CAmdEdt_Tab::SelectedTab)
		{
			p->SetSate(CAmdEdt_Tab::NormalTab);
			break;
		}
	}
	CalcTabLayout();
}
void CAmdEdt_TabMgr::OnMouseMove(CPoint point)
{
	int nTabs = m_arrTabs.GetSize();

	if (m_pNewFileBtn) {
		BOOL bHovering = m_pNewFileBtn->IsHovering();
		if (m_pNewFileBtn->PtInButton(point)) {
			m_pNewFileBtn->SetHovering(TRUE);
			for (int i = 0; i < nTabs; i++){
				CAmdEdt_Tab* pTab = m_arrTabs.GetAt(i);
				if (NULL == pTab) continue;
				if (pTab && pTab->IsCloseBtnHilight()) {
					pTab->SetCloseBtnHilight(FALSE);
				}
				if (pTab && pTab->IsCloseBtnPressed()) {
					pTab->SetCloseBtnPressed(FALSE);
				}
			}

			m_pBackWnd->SendMessage(WM_NCPAINT);
			m_pBackWnd->RedrawWindow();
			m_pBackWnd->UpdateWindow();
			return;
		}
		else {
			if (bHovering) {
				m_pNewFileBtn->SetHovering(FALSE);

				for (int i = 0; i < nTabs; i++) {
					CAmdEdt_Tab* pTab = m_arrTabs.GetAt(i);
					if (NULL == pTab) continue;
					if (pTab && pTab->IsCloseBtnHilight()) {
						pTab->SetCloseBtnHilight(FALSE);
					}
					if (pTab && pTab->IsCloseBtnPressed()) {
						pTab->SetCloseBtnPressed(FALSE);
					}
				}

				m_pBackWnd->SendMessage(WM_NCPAINT);
				m_pBackWnd->RedrawWindow();
				m_pBackWnd->UpdateWindow();
				return;
			}
		}
	}
	
	BOOL bDrawBtn = FALSE;
	BOOL bHilightChanged = FALSE;
	for (int i = 0; i < nTabs; i++)
	{
		CAmdEdt_Tab* pTab = m_arrTabs.GetAt(i);
		if (NULL == pTab) continue;

		if (pTab->IsPtInTab(point)){
			BOOL bIsCloseHighted = pTab->IsCloseBtnHilight();
			if (pTab->IsPtInTabCloseBtn(point)) {
				pTab->SetCloseBtnHilight(TRUE);
				if (!bDrawBtn) {
					bDrawBtn = bIsCloseHighted != TRUE;
				}
			}
			else {
				pTab->SetCloseBtnHilight(FALSE);
				pTab->SetCloseBtnPressed(FALSE);
				if (!bDrawBtn) {
					bDrawBtn = bIsCloseHighted != FALSE;
				}
			}


			CAmdEdt_Tab::State state = pTab->GetState();
			switch (state)
			{
			case CAmdEdt_Tab::NormalTab:
			{
				CAmdEdt_Tab* pCurHilight = NULL;
				for (int i = 0; i < nTabs; i++)
				{
					CAmdEdt_Tab* pTab = m_arrTabs.GetAt(i);
					if (NULL == pTab) continue;
					CAmdEdt_Tab::State state = pTab->GetState();
					if (state == CAmdEdt_Tab::HilightTab){
						pCurHilight = pTab;
						break;
					}
				}
				if (pCurHilight)
				{
					pCurHilight->SetSate(CAmdEdt_Tab::NormalTab);
					bHilightChanged = TRUE;
				}

				pTab->SetSate(CAmdEdt_Tab::HilightTab);
				bHilightChanged = TRUE;
				break;
			}
			case CAmdEdt_Tab::HilightTab:
				break;
			case CAmdEdt_Tab::SelectedTab:
			{
				CAmdEdt_Tab* pCurHilight = NULL;
				for (int i = 0; i < nTabs; i++)
				{
					CAmdEdt_Tab* pTab = m_arrTabs.GetAt(i);
					if (NULL == pTab) continue;
					CAmdEdt_Tab::State state = pTab->GetState();
					if (state == CAmdEdt_Tab::HilightTab)
					{
						pCurHilight = pTab;
						break;
					}
				}
				if (pCurHilight)
				{
					pCurHilight->SetSate(CAmdEdt_Tab::NormalTab);
					bHilightChanged = TRUE;
				}

				 break;
			}
			default:
				break;
			}
		}
	}
	if (bHilightChanged || bDrawBtn)
	{
		m_pBackWnd->SendMessage(WM_NCPAINT);
		m_pBackWnd->RedrawWindow();
		m_pBackWnd->UpdateWindow();
	}

}

void CAmdEdt_TabMgr::OnMouseLeave()
{
	int nTabs = m_arrTabs.GetSize();
	CAmdEdt_Tab* pCurHilight = NULL;
	for (int i = 0; i < nTabs; i++)
	{
		CAmdEdt_Tab* pTab = m_arrTabs.GetAt(i);
		if (NULL == pTab) continue;
		CAmdEdt_Tab::State state = pTab->GetState();
		if (state == CAmdEdt_Tab::HilightTab)
		{
			pCurHilight = pTab;
			break;
		}
	}
	BOOL bUpdate = FALSE;
	if (pCurHilight)
	{
		pCurHilight->SetSate(CAmdEdt_Tab::NormalTab);
		bUpdate = TRUE;

	}
	for (int i = 0; i < nTabs; i++)
	{
		CAmdEdt_Tab* pTab = m_arrTabs.GetAt(i);
		if (NULL == pTab) continue;
		if (pTab->IsCloseBtnHilight() || pTab->IsCloseBtnPressed()) {
			pTab->SetCloseBtnHilight(FALSE);
			pTab->SetCloseBtnPressed(FALSE);
			bUpdate = TRUE;
		}
	}

	if (m_pNewFileBtn) {
		m_pNewFileBtn->SetHovering(FALSE);
		bUpdate = TRUE;
	}
	if (bUpdate) {
		m_pBackWnd->SendMessage(WM_NCPAINT);
		m_pBackWnd->RedrawWindow();
		m_pBackWnd->UpdateWindow();
	}
}
void CAmdEdt_TabMgr::OnRClick(CPoint point)
{
	int nTabs = m_arrTabs.GetSize();
	for (int i = 0; i < nTabs; i++){
		CAmdEdt_Tab* pTab = m_arrTabs.GetAt(i);
		if (NULL == pTab) continue;
		if (pTab->IsPtInTab(point)) {
			m_iRClickedTab = i;
			break;
		}
	}
	if (m_iRClickedTab == -1) {
		return;
	}
	

	CMainFrame* pMainFrm = (CMainFrame*)m_pBackWnd;
	CAmdEdt_Menu m(pMainFrm, IDR_MENU_TABMENU);
	m.SetMinWidth(200);
	
	m.SetItemHeight(CSkinMgr::Get()->m_nMenuItemHeight);
	












	
	m.AppendMenuItem(CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PLUGIN_RUN_MENU),
	                 ID_VIEWCONTEXT_RUNBPLUGIN);

	CPoint pt = point;
	pMainFrm->ClientToScreen(&pt);
	pt.y -= 40;
	UINT uCmd = m.TrackPopupMenu(TPM_LEFTALIGN | TPM_TOPALIGN | TPM_RETURNCMD,
		pt.x, pt.y, pMainFrm);
	if (uCmd == ID_VIEWCONTEXT_RUNBPLUGIN)
	{
		CString csPath;
		bool bMemDoc = false;
		CAmdEdt_Tab* pTab = GetTab(m_iRClickedTab);
		if (pTab != NULL)
		{
			CChildFrame* pChild = DYNAMIC_DOWNCAST(CChildFrame, pTab->GetAssociateWnd());
			if (pChild != NULL)
			{
				CDocument* pDoc = pChild->GetActiveDocument();
				CAmindPDFDoc* pAmdDoc = DYNAMIC_DOWNCAST(CAmindPDFDoc, pDoc);
				if (pAmdDoc != NULL)
				{
					csPath = pAmdDoc->GetPath();
					bMemDoc = pAmdDoc->IsMemDoc();
				}
				else if (pDoc != NULL)
				{
					csPath = pDoc->GetPathName();
				}
			}
		}
		if (bMemDoc || csPath.IsEmpty())
		{
			AfxMessageBox(CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PLUGIN_RUN_NEED_SAVE),
			              MB_ICONINFORMATION | MB_OK);
		}
		else
		{
			amdplugin::RunTaskPluginForFile(pMainFrm, csPath);
		}
	}
	else if (uCmd > 0) {
		pMainFrm->SendMessage(WM_COMMAND, uCmd);
	}
}
void CAmdEdt_TabMgr::OnClick(CPoint point, BOOL bProcessCloseBtn)
{
	m_iRClickedTab = -1;
	CMainFrame* pMainFrm = (CMainFrame*)m_pBackWnd;
	int nTabs = m_arrTabs.GetSize();
	
	
	for (int i = 0; i < nTabs; i++) {
		CAmdEdt_Tab* pTab = m_arrTabs.GetAt(i);
		if (NULL == pTab) continue;
		BOOL bDownOnClose = (!bProcessCloseBtn && pTab->IsPtInTabCloseBtn(point));
		pTab->SetCloseBtnPressed(bDownOnClose);
	}
	if (!bProcessCloseBtn) {
		
		if (m_pNewFileBtn && m_pNewFileBtn->PtInButton(point)) {
			CAmdEdt_Menu m(pMainFrm, IDR_MENU_NEWFILEBTN);
			m.SetMinWidth(200);
			
			m.SetItemHeight(CSkinMgr::Get()->m_nMenuItemHeight);
			CPoint pt = point;
			pMainFrm->ClientToScreen(&pt);
			pt.y -= 40;
			UINT uCmd = m.TrackPopupMenu(TPM_LEFTALIGN | TPM_TOPALIGN | TPM_RETURNCMD,
				pt.x, pt.y, pMainFrm);
			if (uCmd > 0) {
				pMainFrm->SendMessage(WM_COMMAND, uCmd);
			}
			
			return;
		}
	}
	
	if (bProcessCloseBtn) {
		for (int i = 0; i < nTabs; i++)
		{
			CAmdEdt_Tab* pTab = m_arrTabs.GetAt(i);
			if (NULL == pTab) continue;

			if (pTab->IsPtInTabCloseBtn(point))
			{
				CWnd* pWnd = pTab->GetAssociateWnd();
				if (pWnd->IsKindOf(RUNTIME_CLASS(CChildFrame)))
				{
					pTab->DoCloseEvent();
					if (pTab->IsCloseCanceled()) {
						pTab->SetCloseCanceled(FALSE);
						pMainFrm->MDIActivate(pWnd);
						pMainFrm->GetCurActiveAmdView()->SetActiveWindow();
						return;
					}
					pMainFrm->SetToolPaneCmdTargetWnd(pMainFrm);
				}
				else {
					
					
					
					pMainFrm->CloseNonDocView(pWnd);
				}

				CAmdEdt_Tab* pNextActive = NULL;
				int iNext = i + 1;
				if (iNext >= m_arrTabs.GetSize()) {
					iNext = i - 1;
				}
				if (iNext >= 0) {
					pNextActive = m_arrTabs.GetAt(iNext);
					pMainFrm->SwitchToTab(iNext);
				}

				m_arrTabs.RemoveAt(i);
				delete pTab;
				CalcTabLayout();

				return;
			}
		}

		return;
	}
	if (!bProcessCloseBtn) {
		for (int i = 0; i < nTabs; i++)
		{
			CAmdEdt_Tab* pTab = m_arrTabs.GetAt(i);
			if (NULL == pTab) continue;

			if (pTab->IsPtInTabCloseBtn(point)) {
				return;
			}
		}
	}
	

	
	BOOL bDrawBtn = FALSE;
	BOOL bHilightChanged = FALSE;
	for (int i = 0; i < nTabs; i++)
	{
		CAmdEdt_Tab* pTab = m_arrTabs.GetAt(i);
		if (NULL == pTab) continue;

		if (pTab->IsPtInTab(point))
		{
			
			CAmdEdt_Tab::State state = pTab->GetState();
			switch (state)
			{
			case CAmdEdt_Tab::NormalTab:
			case CAmdEdt_Tab::HilightTab:
			{
				CAmdEdt_Tab* pCurSel = NULL;
				for (int i = 0; i < nTabs; i++)
				{
					CAmdEdt_Tab* pTab = m_arrTabs.GetAt(i);
					if (NULL == pTab) continue;
					CAmdEdt_Tab::State state = pTab->GetState();
					if (state == CAmdEdt_Tab::SelectedTab)
					{
						pCurSel = pTab;
						break;
					}
				}
				if (pCurSel)
				{
					pCurSel->SetSate(CAmdEdt_Tab::NormalTab);
				}

				pTab->SetSate(CAmdEdt_Tab::SelectedTab);
				

			

				m_pBackWnd->RedrawWindow();
				m_pBackWnd->UpdateWindow();
				m_pBackWnd->SendMessage(WM_NCPAINT);
				
				
				
				












				pMainFrm->SwitchToTab(i);
				return;
			}
				break;
			case CAmdEdt_Tab::SelectedTab:
			{
				
				break;
										
			}
			default: 
				break;
			}

		}
	}
	
}

BOOL  CAmdEdt_TabMgr::IsPtInTabCloseBtn(const CPoint& pt)
{
	int nTabs = m_arrTabs.GetSize();
	BOOL bDrawBtn = FALSE;
	BOOL bHilightChanged = FALSE;
	for (int i = 0; i < nTabs; i++)
	{
		CAmdEdt_Tab* pTab = m_arrTabs.GetAt(i);
		if (NULL == pTab) continue;

		if (pTab->IsPtInTab(pt)) {
			if (pTab->IsPtInTabCloseBtn(pt)) {
				return TRUE;
			}
		}
	}
	return FALSE;
}

void CAmdEdt_TabMgr::ScrollLeft()
{

}
void CAmdEdt_TabMgr::ScrollRight()
{

}

void CAmdEdt_TabMgr::DrawTabs(CDC* pDC)
{
	int nTabs = m_arrTabs.GetSize();
	for (int i = 0; i < nTabs; i++)
	{
		CAmdEdt_Tab* pTab = m_arrTabs.GetAt(i);
		if (NULL == pTab) continue;
		pTab->Draw(pDC);
	}
	if (m_pNewFileBtn) {
		Gdiplus::Graphics g(pDC->GetSafeHdc());
		g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
		IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
		pWinDC->Attach(pDC->GetSafeHdc());
		m_pNewFileBtn->DrawButton(g, pDC, pWinDC);
		pWinDC->Release();
	}

}

void CAmdEdt_TabMgr::CalcTabLayout()
{



	if (m_nBarWidth < 400) {
		return;
	}
	int nTabs = m_arrTabs.GetSize();
	int nNewBtnW = CSkinMgr::Get()->m_nTabNewBtnFileWidth;
	if (m_pNewFileBtn) {
		int w = 0; int h = 0;
		m_pNewFileBtn->CalcSize(w, h, FALSE);
		nNewBtnW = w;
		nNewBtnW += TAB_SPACE;
	}
	int nCurWidth = 0;
	BOOL bReduceWidth = FALSE;
	CRect rcCalc(m_nStartLeft, m_nStartTop, m_nStartLeft + m_nBarWidth- nNewBtnW, m_nStartTop + m_nBarHeight);
	int nCalc = nTabs;
	int nCurTabWidth = m_nTabWidth;
	if (nCalc > 0) {
		int nTotalWidth = (nCalc*m_nTabWidth) + ((nCalc - 1)*TAB_SPACE);
		if (nTotalWidth > rcCalc.Width()) {
			bReduceWidth = TRUE;
		}
		
		nCurTabWidth = (rcCalc.Width() - ((nCalc - 1)*TAB_SPACE))/ nCalc;
		if (nCurTabWidth > m_nTabWidth) {
			nCurTabWidth = m_nTabWidth;
		}

	}

	
	for (int i = 0; i < nTabs; i++)
	{
		int nTabLeft = m_nStartLeft + nCurWidth;
		int nWidth = nCurTabWidth;
		CRect rc(nTabLeft, m_nStartTop, nTabLeft + nWidth, m_nStartTop + m_nTabHeight);
		int dy = (m_nBarHeight - m_nTabHeight) / 2;
		rc.OffsetRect(m_nCurOffset, dy);
		CAmdEdt_Tab* pTab = m_arrTabs[i];
		if (pTab){
			pTab->SetRect(rc, 0);
		}
		nCurWidth += rc.Width() + TAB_SPACE;
		m_rect.right = rc.right + TAB_SPACE;
	
	}
	
	
	if (m_pNewFileBtn) {
		int w = 0; int h = 0;
		m_pNewFileBtn->CalcSize(w, h, FALSE);
		nNewBtnW = w;
		CRect rcNewBtn = m_rect;
		if (nTabs == 0) {
			rcNewBtn.left = m_nStartLeft;
			rcNewBtn.top = m_nStartTop + (m_rect.Height() - h - 2) / 2;
		}
		else {
			rcNewBtn.left = rcNewBtn.right;
			rcNewBtn.top = m_nStartTop + (m_rect.Height() - h - 2) / 2;
		}
		rcNewBtn.right = rcNewBtn.left + w;
		rcNewBtn.bottom = rcNewBtn.top + h;
		m_pNewFileBtn->SetRect(rcNewBtn);
		m_rect.right += w;
	}
}
void CAmdEdt_TabMgr::ResetBoundWidth(int width)
{
	m_nBarWidth = width;
	CalcTabLayout();
}

void CAmdEdt_TabMgr::ActiveTab(CWnd* pAssociatedWnd)
{
	int nTabs = m_arrTabs.GetSize();

	for (int i = 0; i < nTabs; i++)
	{
		CAmdEdt_Tab* pTab = m_arrTabs[i];
		if (pTab)
		{
			if (pTab->GetState() == CAmdEdt_Tab::SelectedTab)
				pTab->SetSate(CAmdEdt_Tab::NormalTab);
			CWnd* pWnd = pTab->GetAssociateWnd();
			if (pWnd == pAssociatedWnd)
			{
				pTab->SetSate(CAmdEdt_Tab::SelectedTab);
			}
			
		}
	}
	CalcTabLayout();

	m_pBackWnd->RedrawWindow();
	m_pBackWnd->UpdateWindow();

	
}
CAmdEdt_Tab* CAmdEdt_TabMgr::GetCurSelTab()
{
	int nTabs = m_arrTabs.GetSize();
	for (int i = 0; i < nTabs; i++){
		CAmdEdt_Tab* pTab = m_arrTabs[i];
		if (pTab){
			if (pTab->GetState() == CAmdEdt_Tab::SelectedTab) {
				return pTab;
			}
		}
	}
	return NULL;
}
void CAmdEdt_TabMgr::SetCurActiveTabNormal()
{
	int nTabs = m_arrTabs.GetSize();
	for (int i = 0; i < nTabs; i++)
	{
		CAmdEdt_Tab* pTab = m_arrTabs[i];
		if (pTab){
			pTab->SetSate(CAmdEdt_Tab::NormalTab);
		}
	}
}

static CString gGetModulePath()
{
	TCHAR s_buf[MAX_PATH];
	s_buf[0] = 0x0;
	DWORD n_result = ::GetModuleFileName(NULL, s_buf, sizeof(TCHAR) * MAX_PATH);
	TCHAR	s_drive[MAX_PATH];
	s_drive[0] = 0x0;
	TCHAR s_dir[MAX_PATH];
	s_dir[0] = 0x0;
	
	_wsplitpath_s(s_buf, s_drive, MAX_PATH, s_dir, MAX_PATH, NULL, NULL, NULL, NULL);
	
	_tcscpy_s(s_buf, s_drive);
	_tcscat_s(s_buf, s_dir);
	return CString(s_buf);
}
void CAmdEdt_TabMgr::Create()
{
	LoadBtns();
}

void CAmdEdt_TabMgr::LoadBtns()
{
	
	float xScale = 1.f; float yScale = 1.f;
	theApp.GetCurDPIScale(xScale, yScale);
	float scale = min(xScale, yScale);




	m_pCloseBtnBmp = CSkinMgr::Get()->LoadPDFPage(IDR_PDF_TABBAR_CLOSE, 0, 18, 18);
	m_pCloseBtnBmpHov = CSkinMgr::Get()->LoadPDFPage(IDR_PDF_TABBAR_CLOSE, 1, 18, 18);

	
	
	m_pNewFileBtn = new CAmdEdt_TitleBtn;
	
	m_pNewFileBtn->CreateButton(L"", L"", CRect(0, 0, 0, 0), AfxGetMainWnd(), AfxGetMainWnd(),
		L"", -1);
	m_pNewFileBtn->SetBmps(CSkinMgr::Get()->GetTitleBarIcon(ICON_TITLEBAR_NEWFILE));
	Color clr = CSkinMgr::Get()->GetTitleBarBtnHoveringClr();
	m_pNewFileBtn->SetHoveringBg(clr);
	m_pNewFileBtn->SetSelBgClr(clr);
}

void CAmdEdt_TabMgr::CloseThisTab()
{
	if (m_iRClickedTab >= 0 && m_iRClickedTab < m_arrTabs.GetSize()) {
		CMainFrame* pMainFrm = (CMainFrame*)m_pBackWnd;
		pMainFrm->SetToolPaneCmdTargetWnd(pMainFrm);
		CAmdEdt_Tab* pTab = m_arrTabs.GetAt(m_iRClickedTab);
		if (pTab) {
			pTab->DoCloseEvent();
			if (pTab->IsCloseCanceled()) {
				pTab->SetCloseCanceled(FALSE);
				return;
			}

			CAmdEdt_Tab* pNextActive = NULL;
			int iNext = m_iRClickedTab + 1;
			if (iNext >= m_arrTabs.GetSize()) {
				iNext = m_iRClickedTab - 1;
			}
			if (iNext >= 0) {
				pNextActive = m_arrTabs.GetAt(iNext);
				
				
				
				pMainFrm->SwitchToTab(iNext);
			}
			

			m_arrTabs.RemoveAt(m_iRClickedTab);
			delete pTab;
			CalcTabLayout();
			int n = m_arrTabs.GetSize();
			if (n == 0) {
				pMainFrm->ShowHomePage(TRUE);
			}
			m_pBackWnd->RedrawWindow();
			m_pBackWnd->UpdateWindow();
			m_pBackWnd->SendMessage(WM_NCPAINT);
		}
		
	}
}

void CAmdEdt_TabMgr::RemoveTabByWindow(CWnd* pWnd)
{
	if (!pWnd) return;
	for (int i = 0; i < m_arrTabs.GetSize(); ++i) {
		CAmdEdt_Tab* pTab = m_arrTabs.GetAt(i);
		if (!pTab || pTab->GetAssociateWnd() != pWnd) continue;

		CMainFrame* pMainFrm = (CMainFrame*)m_pBackWnd;
		int iNext = i + 1;
		if (iNext >= m_arrTabs.GetSize()) {
			iNext = i - 1;
		}
		if (iNext >= 0) {
			pMainFrm->SwitchToTab(iNext);
		}
		m_arrTabs.RemoveAt(i);
		delete pTab;
		CalcTabLayout();
		m_pBackWnd->RedrawWindow();
		m_pBackWnd->UpdateWindow();
		m_pBackWnd->SendMessage(WM_NCPAINT);
		return;
	}
}

BOOL CAmdEdt_TabMgr::IsTabbedWindow(CWnd* pWnd)
{
	int nTabs = m_arrTabs.GetSize();
	for (int i = 0; i < nTabs; i++) {
		CAmdEdt_Tab* pTab = m_arrTabs.GetAt(i);
		if (pTab && pTab->GetAssociateWnd() == pWnd) {
			return TRUE;
		}
	}
	return FALSE;
}