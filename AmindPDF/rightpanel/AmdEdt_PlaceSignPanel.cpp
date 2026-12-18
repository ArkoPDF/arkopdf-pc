#include "pch.h"
#include "../AmindPDFDoc.h"
#include "AmdEdt_PlaceSignPanel.h"
#include "../Resource.h"
#include "rightpanelbtns.h"
#include "../Amd_Language.h"
#include "../titlebar/mainfrm_titlebtns.h"
#include "../titlebar/SkinManager.h"
#ifndef SHARED_HANDLERS
#include "../AmindPDF.h"
#endif
#include "../rightpanel.h"
#include "thumbbar_widgets.h"
#include "../Utilities.h"
#include "../pdfview.h"


#include "../sign/sign_place_dlg.h"

static void _FillBtnBK(CDC* pDC, const CRect& rcBtn, int nRoundCorner, COLORREF clrFill) {
	if (0 == nRoundCorner) {
		pDC->FillSolidRect(rcBtn, clrFill);
	}
	else if (1 == nRoundCorner) {
		CRect rcLeft = rcBtn;
		rcLeft.right = rcBtn.left + rcBtn.Width() / 2;
		CRect rcRight = rcBtn;
		rcRight.left = rcLeft.right - 8;

		CRgn     rgnRound;                       
		CBrush   brFill;
		brFill.CreateSolidBrush(clrFill);
		rgnRound.CreateRoundRectRgn(rcLeft.left, rcLeft.top, rcLeft.right, rcLeft.bottom + 1, 8, 8);  
		pDC->FillRgn(&rgnRound, &brFill);
		brFill.DeleteObject();
		rgnRound.DeleteObject();

		rcRight.right += 1;
		pDC->FillSolidRect(rcRight, clrFill);

	}
	else if (2 == nRoundCorner) {
		CRect rcLeft = rcBtn;
		rcLeft.right = rcBtn.left + rcBtn.Width() / 2;
		CRect rcRight = rcBtn;
		rcRight.left = rcLeft.right;

		CRgn     rgnRound;                       
		CBrush   brFill;
		brFill.CreateSolidBrush(clrFill);
		rgnRound.CreateRoundRectRgn(rcRight.left, rcRight.top, rcRight.right + 1, rcRight.bottom + 1, 8, 8);  
		pDC->FillRgn(&rgnRound, &brFill);
		brFill.DeleteObject();
		rgnRound.DeleteObject();

		rcLeft.right += 8;
		pDC->FillSolidRect(rcLeft, clrFill);


	}
	else if (3 == nRoundCorner) {
		CRgn     rgnRound;                       
		CBrush   brFill;
		brFill.CreateSolidBrush(clrFill);
		rgnRound.CreateRoundRectRgn(rcBtn.left, rcBtn.top, rcBtn.right + 1, rcBtn.bottom, 18, 18);  
		pDC->FillRgn(&rgnRound, &brFill);
		brFill.DeleteObject();
		rgnRound.DeleteObject();

	}
}
static void _DrawBoundBox(CDC* pDC, CRect rcItem, int nBorderWidth, COLORREF clr) {
	CPen pen;
	pen.CreatePen(PS_SOLID, nBorderWidth, clr);
	rcItem.InflateRect(1, 1);
	CPen* pOldPen = pDC->SelectObject(&pen);
	pDC->MoveTo(rcItem.left, rcItem.top);
	pDC->LineTo(rcItem.right, rcItem.top);
	pDC->LineTo(rcItem.right, rcItem.bottom);
	pDC->LineTo(rcItem.left, rcItem.bottom);
	pDC->LineTo(rcItem.left, rcItem.top);

	pDC->SelectObject(pOldPen);

}


CAmdEdt_PlaceSignBtn::CAmdEdt_PlaceSignBtn()
{
	m_bRound = TRUE;
	m_bDrawBorder = TRUE;
}
CAmdEdt_PlaceSignBtn::~CAmdEdt_PlaceSignBtn()
{

}


void CAmdEdt_PlaceSignBtn::DrawButton(Gdiplus::Graphics&  graphics, CDC* pDC, IPDF_WindowsDevice* pWinDC)
{
	if (m_bSep) {
		Gdiplus::Pen pen(Color(255, 125, 125, 125));
		int left = m_rect.left + (m_rect.Width()) / 2;
		graphics.DrawLine(&pen, left, m_rect.top, left, m_rect.bottom);
		return;
	}
	if (!m_bVisible) {
		return;
	}

	
	COLORREF clrGg = RGB(0x37, 0x99, 0xff);
	if (m_bDisabled) {
		clrGg = RGB(128, 128, 128);
	}else if (m_bHovering) {
		clrGg = RGB(0x17, 0x59, 0xff);
	}
	_FillBtnBK(pDC, m_rect, m_bRound ? 3 : 0, clrGg);
	
	if (!m_csText.IsEmpty()) {
		
		
		CFont* pOldFont = pDC->SelectObject(m_pFont);
		
		

		int TitleW = 0;
		int TitleH = 0;
		GetTextSize(TitleW, TitleH);

		
		int yStart = m_rect.top + (m_rect.Height() - TitleH) / 2;
		Color clr = m_clrText;
		int x = m_rect.left+(m_rect.Width() - TitleW) / 2;
		CRect rcDraw(x, yStart, x + TitleW, yStart);
		COLORREF clr_old = pDC->SetTextColor(m_clrText.ToCOLORREF());
		pDC->DrawText(m_csText, rcDraw, DT_LEFT | DT_SINGLELINE | DT_NOPREFIX | DT_NOCLIP);
		pDC->SetTextColor(clr_old);
		pDC->SelectObject(pOldFont);


		
		
	}
	

}


void _PlaceSign_Item::Draw(CDC* pDC, BOOL bHilight, BOOL bSel)
{
	if (NULL == m_pPageBmp) {
		LoadBmp();
	}
	if (!m_pPageBmp) {
		return;
	}
	COLORREF clrBg = RGB(255, 255, 255);
	if (bSel || bHilight) {
		clrBg = RGB(0xd9, 0xef, 0xff);
		
	}
	pDC->FillSolidRect(m_rcItem, clrBg);

	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	if (pWinDC) {
		pWinDC->Attach(pDC->GetSafeHdc());
		pWinDC->SetDIBits(m_pPageBmp, m_rcItem.left, m_rcItem.top);
		pWinDC->Release();
	}
	if (bSel) {
		_DrawBoundBox(pDC, m_rcItem, 2, RGB(0x37, 0x99, 0xff));
	}

}
void _PlaceSign_Item::LoadBmp() {
	if (m_pPageBmp) {
		return;
	}
	if (m_csSignFile.IsEmpty()) {
		return;
	}
	IPDF_Document* pDoc = PDSDK_NewDocument();
	int n = pDoc->Open(m_csSignFile);
	if (n == PDF_OPEN_ERROR_SUCCESS) {
		IPDF_Page* pPage = pDoc->GetPage(0);
		if (pPage) {
			pPage->ParseContent();
			int w = m_rcItem.Width();
			int h = m_rcItem.Height();
			IPDF_Matrix* pMatrix = PDSDK_NewMatrix();
			pPage->GetDisplayMatrix(pMatrix, 0, 0, w, h, 0);
			m_pPageBmp = PDSDK_NewDIBitmap(DIB_ARGB, w, h);
			m_pPageBmp->Clear(COLOR_ARGB_MAKE(0, 255, 255, 255));
			IPDF_RenderContext*pRender = PDSDK_NewRenderContext();
			pRender->Create(pPage, pMatrix);
			RENDER_OPTION opt;
			opt.m_BackColor = COLOR_ARGB_MAKE(0, 255, 255, 255);
			opt.m_ForeColor = COLOR_ARGB_MAKE(0, 0, 0, 0);
			opt.m_ColorMode = PDSDK_RENDER_COLOR_NORMAL;
			opt.m_Flags = PDSDK_RENDER_CLEARTYPE;
			pRender->Render(m_pPageBmp, pMatrix, &opt);

			pRender->Release();
			pMatrix->Release();
			pPage->Release();
		}
	}
	PDSDK_ReleaseDocument(pDoc);
}



IMPLEMENT_DYNCREATE(CAmdEdt_PlaceSignView, CView)

BEGIN_MESSAGE_MAP(CAmdEdt_PlaceSignView, CView)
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
	ON_WM_ERASEBKGND()
	ON_MESSAGE(WM_MOUSELEAVE, OnMouseLeave)
	ON_MESSAGE(WM_MOUSEHOVER, OnMouseHover)
	ON_WM_KEYDOWN()
	ON_COMMAND(ID_EDIT_UNDO, &CAmdEdt_PlaceSignView::OnEditUndo)
	ON_COMMAND(ID_EDIT_REDO, &CAmdEdt_PlaceSignView::OnEditRedo)
	ON_COMMAND(ID_PLACESIGN_PANELBTN, &CAmdEdt_PlaceSignView::OnNewSign)

END_MESSAGE_MAP()

void CAmdEdt_PlaceSignView::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	CAmdEdt_RightPanelView* pPanel = (CAmdEdt_RightPanelView*)this->GetParent()->GetParent();
	if (nChar == VK_F11 || nChar == VK_ESCAPE) {
		
		pPanel->OnKeyDown(nChar, nRepCnt, nFlags);
	}
	if (nChar == L'P') {
		BOOL bC = (HIBYTE(::GetKeyState(VK_CONTROL)) != 0);
		if (bC) {
			pPanel->m_pPDFView->OnFilePrint();
		}
	}
}
void CAmdEdt_PlaceSignView::OnEditRedo()
{
	m_pAmdEdtDoc->GetUndo()->Redo();
}
void CAmdEdt_PlaceSignView::OnEditUndo()
{
	m_pAmdEdtDoc->GetUndo()->Undo();
}
CAmdEdt_PlaceSignView::CAmdEdt_PlaceSignView()
{
	m_iCurSelItem = -1;
	m_uStatus = 0;

	m_pCurHoveringItem = NULL;
	m_pAmdEdtDoc = NULL;
	m_pLBtnDownItem = NULL;
	m_pCurHoveringBtn = NULL;
	m_pToolGroup = NULL;
}
CAmdEdt_PlaceSignView::~CAmdEdt_PlaceSignView()
{

}
void CAmdEdt_PlaceSignView::CalcLayoutSize(int& width, int& height)
{

}
void CAmdEdt_PlaceSignView::OnInitialUpdate()
{
	CView::OnInitialUpdate();
	
}
void CAmdEdt_PlaceSignView::OnDraw(CDC* pDC) 
{
	CRect rcClient;
	this->GetClientRect(&rcClient);

	CDC memDC;
	memDC.CreateCompatibleDC(pDC);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(pDC, rcClient.Width(), rcClient.Height());
	memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);
	memDC.FillSolidRect(rcClient, RGB(255, 255, 255));


	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);

	
	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	pWinDC->Attach(memDC.GetSafeHdc());

	int nItems = m_lsSignItems.GetSize();
	if (nItems > 0) {
		int nOldPos = GetScrollPos(SB_VERT);
		for(int i=0; i<nItems; i++) {
			_PlaceSign_Item* pItem = m_lsSignItems.GetAt(i);
			if (pItem) {
				BOOL bHilight = pItem == m_pCurHoveringItem;
				BOOL bSel = m_iCurSelItem == i;
				pItem->Draw(&memDC, bHilight, bSel);
			}
		}
	}

	m_pToolGroup->DrawBtns(g, &memDC, pWinDC);

	pDC->BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	memDC.DeleteDC();

	pWinDC->Release();
}
void CAmdEdt_PlaceSignView::SetScrolls()
{
	int nItems = m_lsSignItems.GetSize();
	if (nItems == 0) {
		return;
	}
	CRect rect;
	GetClientRect(&rect);
	unsigned long nCanvasWidth = rect.Width();
	unsigned long nCanvasHeight = m_lsSignItems[nItems - 1]->m_rcItem.bottom;

	SCROLLINFO scrollinfo;
	scrollinfo.cbSize = sizeof(SCROLLINFO);
	























	


























}

_PlaceSign_Item* CAmdEdt_PlaceSignView::HitTestItem(const CPoint& point, int& iItem)
{
	int nItems = m_lsSignItems.GetSize();
	if (nItems == 0) {
		return NULL;
	}
	
	int xOffset = GetScrollPos(SB_HORZ);
	int yOffset = GetScrollPos(SB_VERT);
	for (int i = 0; i <m_lsSignItems.GetSize(); i++) {
		_PlaceSign_Item* pItem = m_lsSignItems[i];
		if (pItem) {
			CRect rcItem = pItem->m_rcItem;
			rcItem.OffsetRect(-xOffset, -yOffset);
			if (rcItem.PtInRect(point)) {
				iItem = i;
				return pItem;
			}
		}
	}
	return NULL;
}
BOOL CAmdEdt_PlaceSignView::OnEraseBkgnd(CDC* pDC) 
{
	return TRUE;
}
int CAmdEdt_PlaceSignView::OnCreate(LPCREATESTRUCT lpCreateStruct) 
{
	if (CView::OnCreate(lpCreateStruct) == -1)
		return -1;
	
	TCHAR sAppDataPath[MAX_PATH];
	if (SHGetSpecialFolderPath(NULL, sAppDataPath, CSIDL_APPDATA, TRUE) == FALSE) {
		return 0;
	}
	TCHAR tchProfileFile[MAX_PATH] = { 0 };
	_stprintf(tchProfileFile, _T("%s\\%s"), sAppDataPath, L"ArkoPDF\\PlaceSign");
	int res = SHCreateDirectory(NULL, tchProfileFile);
	BOOL bContinue = (ERROR_SUCCESS == res || ERROR_FILE_EXISTS == res || ERROR_ALREADY_EXISTS == res);
	if (!bContinue) {
		return 0;
	}
	CString csFolder = tchProfileFile;

	
	CString csFind = csFolder;
	csFind += L"\\";
	csFind += L"*.pdf";

	CFileFind finder;
	BOOL bFind = finder.FindFile(csFind);
	while (bFind) {
		bFind = finder.FindNextFile();
		if (finder.IsDots())
			continue;
		if (finder.IsDirectory()) {
			continue;
		}
		else {
			CString csSign = finder.GetFilePath();
			_PlaceSign_Item* pItem = new _PlaceSign_Item;
			pItem->m_csSignFile = csSign;
			m_lsSignItems.Add(pItem);
		}

	}

	NONCLIENTMETRICS ncm;
	_GetCaptionLogFont(ncm);
	float xScale = 1.f; float yScale = 1.f;
	theApp.GetCurDPIScale(xScale, yScale);
	float scale = min(xScale, yScale);

	ncm.lfCaptionFont.lfWeight = FW_NORMAL;
	m_fontTitle.CreateFontIndirect(&ncm.lfCaptionFont);
	
	m_pToolGroup = new CAmdEdt_ToolBtnGroup(this, FALSE);
	m_pToolGroup->SetBtnSpace(32);
	CAmdEdt_PlaceSignBtn* pBtnNew = new CAmdEdt_PlaceSignBtn;
	pBtnNew->SetBmpWidth(24, 24);
	pBtnNew->SetMarginH(2);
	pBtnNew->SetTitleFont(&m_fontTitle);
	pBtnNew->SetTextClr(RGB(255, 255, 255));
	CString csTitle =  CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_NEWSIGN);
	CString csIcon = L"";
	pBtnNew->CreateButton(csTitle, NULL, CRect(0, 0, 0, 0), this, this, csIcon, ID_PLACESIGN_PANELBTN);
	m_pToolGroup->AddBtn(pBtnNew, ID_PLACESIGN_PANELBTN);
	if (m_lsSignItems.GetSize() >= 3) {
		pBtnNew->EnableButton(FALSE);
	}
	












	return 0;
}
void CAmdEdt_PlaceSignView::AddPlaceSign(const CString& csSign, BOOL bSetSel)
{
	_PlaceSign_Item* pItem = new _PlaceSign_Item;
	pItem->m_csSignFile = csSign;
	m_lsSignItems.Add(pItem);
	if (bSetSel) {
		m_iCurSelItem = m_lsSignItems.GetSize() - 1;
	}
	LayoutItems();

	
	this->Invalidate();
}
 void CAmdEdt_PlaceSignView::OnClose()
 {
	 CView::OnClose();
 }
 void CAmdEdt_PlaceSignView::OnDestroy()
 {
	 int nItems = m_lsSignItems.GetSize();
	 for (int i = 0; i < nItems; i++) {
		 _PlaceSign_Item* p = m_lsSignItems[i];
		 if (p) {
			 delete p;
		 }
	 }
	 m_lsSignItems.RemoveAll();
	 if (m_fontTitle.GetSafeHandle()) {
		 m_fontTitle.DeleteObject();
	 }
	 CView::OnDestroy();
 }
 void CAmdEdt_PlaceSignView::LayoutItems()
 {
	 CRect rcClient;
	 this->GetClientRect(&rcClient);
	 int nVertMargin = 12;
	 int nHorzMargin = 12;
	 int nItemSpace = 22;
	 
	 int nWidth = rcClient.Width() - nHorzMargin*2;
	 int nHeight = 120;
	 int nTop = nVertMargin;
	 int nLeft = nHorzMargin;
	 int nItems = m_lsSignItems.GetSize();
	 for (int i = 0; i < nItems; i++) {
		 _PlaceSign_Item* p = m_lsSignItems[i];
		 if (p) {
			 CRect rc(nLeft, nTop, nLeft + nWidth, nTop + nHeight);
			 p->m_rcItem = rc;
			 nTop += nHeight;
			 nTop += nItemSpace;
		 }
	 }

	 
	 if (m_pToolGroup) {
		 nTop += 40;
		 CPoint pt(nLeft, nTop);
		 m_pToolGroup->SetStartPos(pt, TRUE);
		 CRect rcGroup = m_pToolGroup->GetRect();
		 int dx = (rcClient.left + rcClient.Width() / 2) - (rcGroup.left + rcGroup.Width() / 2);
		 if (dx > 0) {
			 m_pToolGroup->Offset(dx, 0);
			 CAmdEdt_TitleBtn* pAdd = m_pToolGroup->GetBtnByCmdID(ID_PLACESIGN_PANELBTN);
			 CRect rcAdd;
			 if (pAdd) {
				 int width = rcClient.Width() * 2 / 3;
				 int nMarginLeft = (rcClient.Width() - width) / 2;
				 rcAdd.left = nMarginLeft;
				 rcAdd.right = rcAdd.left + width;
				 rcAdd.top = rcGroup.top;
				 int w = 0; int h = 0;
				 pAdd->CalcSize(w, h);
				 rcAdd.bottom = rcAdd.top + h;
				 pAdd->SetRect(rcAdd);

			
			 }
		 }
	 }
	 
 }
 void CAmdEdt_PlaceSignView::OnSize(UINT nType, int cx, int cy) 
 {
	 CView::OnSize(nType, cx, cy);

	 if (0 == cx || 0 == cy) {
		 return;
	 }

	 LayoutItems();
	 SetScrolls();
 }
 CAmdEdt_TitleBtn* CAmdEdt_PlaceSignView::HitTestBtns(const CPoint& point, CAmdEdt_ToolBtnGroup*& pFindGroup)
 {
	 if (m_pToolGroup) {
		 CAmdEdt_TitleBtn* pBtn = m_pToolGroup->GetBtn(point);
		 if (pBtn) {
			 pFindGroup = m_pToolGroup;
			 return pBtn;
		 }
	 }
	 return NULL;
 }
 void CAmdEdt_PlaceSignView::OnLButtonDown(UINT nFlags, CPoint point) 
 {
	 int iHitItem = -1;
	 _PlaceSign_Item* pItem = HitTestItem(point, iHitItem);
	 if (pItem) {
		 if (m_pCurHoveringItem && m_pCurHoveringItem == pItem) {
			 m_pCurHoveringItem = NULL;
		 }
		 if (m_iCurSelItem != iHitItem) {
			 m_iCurSelItem = iHitItem;

			 theApp.DoSelSignChanged(pItem->m_csSignFile);
			 theApp.SetCurTool(TNAME_PLACESIGN, TRUE);
			 
			 Invalidate();
		 }
	 }
	 else {
		 CAmdEdt_ToolBtnGroup* pHiTestGroup = NULL;
		 CAmdEdt_TitleBtn* pBtn = HitTestBtns(point, pHiTestGroup);
		 if (pBtn) {
			 pBtn->LButtonDown(point);
			 
			 return;
		 }
	 }
	 
 }
 void CAmdEdt_PlaceSignView::OnLButtonUp(UINT nFlags, CPoint point)
 {
	 CAmdEdt_ToolBtnGroup* pFindGroup = NULL;
	 CAmdEdt_TitleBtn* pBtn = HitTestBtns(point, pFindGroup);
	 if (pBtn) {
		 pBtn->LButtonUp(point);
	 }
 }
 
 void CAmdEdt_PlaceSignView::OnMouseMove(UINT nFlags, CPoint point) 
 {
	 int iHitItem = -1;
	 _PlaceSign_Item* pItem = HitTestItem(point, iHitItem);
	 if (pItem) {
		 if (pItem != m_pCurHoveringItem) {
			 
			 m_pCurHoveringItem = pItem;
			 Invalidate();
		 }
	 }
	 else {
		 if (m_pCurHoveringItem) {
			 m_pCurHoveringItem = NULL;
			 Invalidate();
		 }
	 }
	 CAmdEdt_ToolBtnGroup* pFindGroup = NULL;
	 CAmdEdt_TitleBtn* pBtn = HitTestBtns(point, pFindGroup);
	 if (pBtn != m_pCurHoveringBtn) {
		 if (m_pCurHoveringBtn) {
			 m_pCurHoveringBtn->MouseLeave();
			 m_pCurHoveringBtn = NULL;
		 }
		 if (pBtn) {
			 m_pCurHoveringBtn = pBtn;
			 m_pCurHoveringBtn->MouseHover();
		 }
	 }
 }
 BOOL CAmdEdt_PlaceSignView::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt) 
 {
	 return TRUE;
 }
 void CAmdEdt_PlaceSignView::OnRButtonDown(UINT nFlags, CPoint point) 
 {
 }
 void CAmdEdt_PlaceSignView::OnRButtonUp(UINT nFlags, CPoint point) 
 {
	 int iHitItem = -1;
	 _PlaceSign_Item* pItem = HitTestItem(point, iHitItem);
	 if (pItem) {
		 CMenu menu;
		 menu.LoadMenu(IDR_MENU_EDITSIGN);
		 CMenu* pSubMenu = menu.GetSubMenu(0);
		 if (pSubMenu) {
			 CAmdEdt_LanguageMgr::TranslateMenu(AfxGetResourceHandle(), "AmindPDF", menu.GetSafeHmenu(), MAKEINTRESOURCE(IDR_MENU_EDITSIGN));

			 this->ClientToScreen(&point);
			 UINT uCmd = pSubMenu->TrackPopupMenu(TPM_RETURNCMD, point.x, point.y, this);
			 if (uCmd == ID_EDITSIGN_REMOVE) {
				 _PlaceSign_Item* pItem = m_lsSignItems.GetAt(iHitItem);
				 CString csFile = pItem->m_csSignFile;
				 if (m_pCurHoveringItem == pItem) {
					 m_pCurHoveringItem = NULL;
				 }
				 if (m_pLBtnDownItem == pItem) {
					 m_pLBtnDownItem = NULL;
				 }
				 m_lsSignItems.RemoveAt(iHitItem);
				 delete pItem;

				 
				 int nSigns = m_lsSignItems.GetSize();
				 if (m_pToolGroup) {
					 m_pToolGroup->GetBtn(0)->EnableButton(nSigns < 3);
					 
				 }


				 LayoutItems();
				 
				 if (m_iCurSelItem == iHitItem) {
					 m_iCurSelItem = -1;
					 theApp.DoSelSignChanged(L"");
				 }
				 
				 
				 DeleteFile(csFile);
				 

				 this->Invalidate();
			 }
		 }
		 
	 }
 }
 LRESULT CAmdEdt_PlaceSignView::OnMouseLeave(WPARAM wParam, LPARAM lParam) 
 {
	 m_uStatus &= (~CBS_OVER);
	 m_uStatus &= (~CBS_TRACKING);

	 if (m_pCurHoveringItem) {
		 m_pCurHoveringItem = NULL;
		 Invalidate();
	 }

	 return 0;
 }
 LRESULT CAmdEdt_PlaceSignView::OnMouseHover(WPARAM wParam, LPARAM lParam) 
 {
	 return 0;
 }

 void CAmdEdt_PlaceSignView::OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) {}

 void CAmdEdt_PlaceSignView::OnNewSign()
 {
	 CPlaceSignDlg dlg;
	 if (IDOK == dlg.DoModal()) {
		 CString csCreateSign = dlg.m_csCurSign;
		 if (!csCreateSign.IsEmpty()) {
			 
			 if (!csCreateSign.IsEmpty()) {
				 AddPlaceSign(csCreateSign, TRUE);
				 theApp.DoSelSignChanged(csCreateSign);

				 
				 int nSigns = m_lsSignItems.GetSize();
				 if (m_pToolGroup) {
					 m_pToolGroup->GetBtn(0)->EnableButton(nSigns < 3);
				
				 }
			 }
		 }

	 }
 }
 void CAmdEdt_PlaceSignView::OnDelSign()
 {
	 int nItems = m_lsSignItems.GetSize();
	 if (m_iCurSelItem >= 0 && m_iCurSelItem < nItems) {
		 _PlaceSign_Item* pItem = m_lsSignItems.GetAt(m_iCurSelItem);
		 CString csFile = pItem->m_csSignFile;
		 if (m_pCurHoveringItem == pItem) {
			 m_pCurHoveringItem = NULL;
		 }
		 if (m_pLBtnDownItem == pItem) {
			 m_pLBtnDownItem = NULL;
		 }
		 m_lsSignItems.RemoveAt(m_iCurSelItem);
		 delete pItem;

		 
		 int nSigns = m_lsSignItems.GetSize();
		 if (m_pToolGroup) {
			 m_pToolGroup->GetBtn(0)->EnableButton(nSigns < 3);
			
		 }
		 

		 LayoutItems();
		 this->Invalidate();

		 
		 DeleteFile(csFile);
		 theApp.DoSelSignChanged(L"");
	 }
 }