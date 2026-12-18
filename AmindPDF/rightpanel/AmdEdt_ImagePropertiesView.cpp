#include "pch.h"
#include "../AmindPDFDoc.h"
#include "AmdEdt_ImagePropertiesView.h"
#include "../resource.h"
#include "../titlebar/mainfrm_titlebtns.h"
#include "../titlebar/SkinManager.h"
#include "../Amd_Language.h"
#include "rightpanelbtns.h"
#include "../AmindPDF.h"
#include "../PDSDK/include/ipdf_pageobject.h"
#include "../rightpanel.h"
#include "../AmindPDF.h"
#include "../internalSDK/iAmdEdt_Handlers.h"
#include "../Utilities.h"
#include "../pdfview.h"

IMPLEMENT_DYNCREATE(CAmdEdt_ImagePropertyView, CView)


BEGIN_MESSAGE_MAP(CAmdEdt_ImagePropertyView, CView)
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
	ON_WM_KEYDOWN()
	
	
	ON_MESSAGE(WM_MOUSELEAVE, OnMouseLeave)
	ON_MESSAGE(WM_MOUSEHOVER, OnMouseHover)
	ON_COMMAND(ID_IMG_ROTATELEFT, OnRotateLeft)
	ON_COMMAND(ID_IMG_ROTATERIGHT, OnRotateRight)
	ON_COMMAND(ID_IMG_CROP, OnCrop)
	ON_COMMAND(ID_IMG_EXPORT, OnExport)
	ON_COMMAND(ID_IMG_REPLACE, OnReplace)
	ON_COMMAND(ID_IMG_DELETE, OnDelete)
	ON_COMMAND(ID_EDIT_UNDO, &CAmdEdt_ImagePropertyView::OnEditUndo)
	ON_COMMAND(ID_EDIT_REDO, &CAmdEdt_ImagePropertyView::OnEditRedo)
END_MESSAGE_MAP()


CAmdEdt_ImagePropertyView::CAmdEdt_ImagePropertyView()
{
	m_pGroup = NULL;
	m_pCurHoveringBtn = NULL;
	m_pImgObj = NULL;
	m_pThmbnGroup = NULL;
	m_pPageView = NULL;
}
CAmdEdt_ImagePropertyView::~CAmdEdt_ImagePropertyView()
{

}
void CAmdEdt_ImagePropertyView::CalcLayoutSize(int& width, int& height)
{

}

CAmdEdt_TitleBtn* CAmdEdt_ImagePropertyView::HitTestBtns(const CPoint& point)
{
	CAmdEdt_RightPanelView* pParent = (CAmdEdt_RightPanelView*)this->GetParent();
	if (pParent && !pParent->IsExpand()) {
		if (m_pThmbnGroup) {
			CAmdEdt_TitleBtn* pBtn = m_pThmbnGroup->GetBtn(point);
			if (pBtn) {
				return pBtn;
			}
		}
	}

	if (m_pGroup) {
		return m_pGroup->GetBtn(point);
	}
	return NULL;
}
void CAmdEdt_ImagePropertyView::SetDemoImgObj(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj, BOOL bReDraw)
{
	m_pPageView = pPageView;
	m_pImgObj = pPageObj;
	if (bReDraw && !m_rcDemoArea.IsRectEmpty()) {
		InvalidateRect(m_rcDemoArea);
	}
}

void CAmdEdt_ImagePropertyView::OnInitialUpdate()
{
	CView::OnInitialUpdate();

	
}
void CAmdEdt_ImagePropertyView::OnDraw(CDC* pDC)
{

	CAmdEdt_RightPanelView* pParent = (CAmdEdt_RightPanelView*)this->GetParent();
	BOOL bThumbBar = pParent && !pParent->IsExpand();

	CRect rcClient;
	this->GetClientRect(&rcClient);

	CDC memDC;
	memDC.CreateCompatibleDC(pDC);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(pDC, rcClient.Width(), rcClient.Height());
	CBitmap* pOldBmp = memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);
	memDC.FillSolidRect(rcClient, RGB(255, 255, 255));

	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	pWinDC->Attach(memDC.GetSafeHdc());
	
	
	if (!bThumbBar) {
		memDC.FillSolidRect(m_rcDemoArea, RGB(151, 151, 151));
		DrawCurImageObj(memDC.GetSafeHdc(), m_rcDemoArea);
	}

	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	if (bThumbBar) {
		if (m_pThmbnGroup) {
			m_pThmbnGroup->DrawBtns(g, &memDC, pWinDC);
		}
	}
	else {
		if (m_pGroup) {
			m_pGroup->DrawBtns(g, &memDC, pWinDC);
		}
	}
	

	
	






	pDC->BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	pWinDC->Release();
	if (pOldBmp) {
		memDC.SelectObject(pOldBmp);
	}
	memBmp.DeleteObject();
	memDC.DeleteDC();
}
BOOL CAmdEdt_ImagePropertyView::PreTranslateMessage(MSG* pMsg)
{
	if (pMsg->message == WM_LBUTTONDOWN ||
		pMsg->message == WM_LBUTTONUP ||
		pMsg->message == WM_MOUSEMOVE){
		if (m_TipCtrl.GetSafeHwnd()) {
			m_TipCtrl.RelayEvent(pMsg);
		}
	}
	
	return CView::PreTranslateMessage(pMsg);
}
void CAmdEdt_ImagePropertyView::DrawCurImageObj(HDC hDC, const CRect& dest_rect)
{
	if (m_pImgObj) {
		int dest_width = dest_rect.Width();
		int dest_height = dest_rect.Height();
		int img_width = m_pImgObj->GetImageObject()->GetPixelWidth();
		int img_height = m_pImgObj->GetImageObject()->GetPixelHeight();
		float xScale = (float)img_width / (float)dest_rect.Width();
		float yScale = (float)img_height / (float)dest_rect.Height();
		if (xScale > 1.f || yScale > 1.f) {
			float scale = max(xScale, yScale);
			dest_width = img_width / scale + 0.5f;
			dest_height = img_height / scale + 0.5f;
		}

		IPDF_DIBitmap* pBmp = m_pImgObj->GetImageObject()->GetBitmap(dest_width, dest_height);
		if (pBmp) {
			IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
			pWinDC->Attach(hDC);
			int left = dest_rect.left + (dest_rect.Width() - dest_width) / 2;
			int top = dest_rect.top + (dest_rect.Height() - dest_height) / 2;
			pWinDC->SetDIBits(pBmp, left, top);
			pWinDC->Release();
		}
	}
}
BOOL CAmdEdt_ImagePropertyView::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;
}
struct _ImageBtn {
	int uCmdID;
	UINT uTitleID;
	UINT uTipID;
	LPCWSTR pszIcon;
};
static _ImageBtn g_ImgBtns[] = {
	{ID_IMG_ROTATELEFT, 0, IDS_TIP_IMG_ROTATELEFT, L"ImgEdit\\RotateImgLeft.pdf"},
	{ID_IMG_ROTATERIGHT, 0, IDS_TIP_IMG_ROTATERIGHT, L"ImgEdit\\RotateImgRight.pdf"},
	{ID_IMG_CROP, IDS_IMG_CROP, IDS_TIP_IMG_CROP, L"ImgEdit\\CropImg.pdf"},
	{ID_IMG_EXPORT, IDS_IMG_EXPORT, IDS_TIP_IMG_EXPORT, L"ImgEdit\\ExportImg.pdf"},
	{ID_IMG_REPLACE, IDS_IMG_REPLACE, IDS_TIP_IMG_REPLACE, L"ImgEdit\\ReplaceImg.pdf"},
	{ID_IMG_DELETE, IDS_IMG_DELETE, IDS_TIP_IMG_DELETE, L"ImgEdit\\DeleteImg.pdf"}
};
int CAmdEdt_ImagePropertyView::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CView::OnCreate(lpCreateStruct) == -1)
		return -1;
	EnableToolTips(TRUE);
	m_TipCtrl.Create(this);
	m_TipCtrl.Activate(TRUE);

	NONCLIENTMETRICS ncm;
	_GetCaptionLogFont(ncm);
	float xScale = 1.f; float yScale = 1.f;
	theApp.GetCurDPIScale(xScale, yScale);
	float scale = min(xScale, yScale);
	
	ncm.lfCaptionFont.lfWeight = FW_NORMAL;
	m_fontTitle.CreateFontIndirect(&ncm.lfCaptionFont);


	
	m_pThmbnGroup = new CAmdEdt_ToolBtnGroup(this, TRUE);
	m_pThmbnGroup->SetBtnSpace(12 * scale);
	int nThums = sizeof(g_ImgBtns) / sizeof(_ImageBtn);
	for (int i = 0; i < nThums; i++) {
		CAmdEdt_ImgEditBtn* pBtn = new CAmdEdt_ImgEditBtn;
		pBtn->SetIgnorCheck();
		CString csTip;
		if (g_ImgBtns[i].uTipID > 0) {
			csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", g_ImgBtns[i].uTipID);
		}
		pBtn->SetBmpWidth(24, 24);
		pBtn->SetBorderInfo(FALSE, FALSE);
		CString csIcon = CSkinManager::GetInstance()->GetSkinPath() + g_ImgBtns[i].pszIcon;
		pBtn->CreateButton(NULL, csTip, CRect(0, 0, 0, 0), this, this, csIcon, g_ImgBtns[i].uCmdID);

		m_pThmbnGroup->AddBtn(pBtn, g_ImgBtns[i].uCmdID);
	}

	m_pGroup = new CAmdEdt_TextFormatGroup(this, FALSE);
	m_pGroup->m_bDrawBorder = FALSE;
	int nBtns = sizeof(g_ImgBtns) / sizeof(_ImageBtn);
	for (int i = 0; i < nBtns; i++) {
		CAmdEdt_ImgEditBtn* pBtn = new CAmdEdt_ImgEditBtn;
		CString csTip;
		if (g_ImgBtns[i].uTipID > 0) {
			csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", g_ImgBtns[i].uTipID);
		}
		CString csTitle;
		if (g_ImgBtns[i].uTitleID > 0) {
			csTitle = CAmdEdt_LanguageMgr::LoadString("AmindPDF", g_ImgBtns[i].uTitleID);
		}
		pBtn->SetBmpWidth(24, 24);
		pBtn->SetTitleFont(&m_fontTitle);
		
	
		CString csIcon = CSkinManager::GetInstance()->GetSkinPath() + g_ImgBtns[i].pszIcon;
		pBtn->CreateButton(csTitle, csTip, CRect(0, 0, 0, 0), this, this, csIcon, g_ImgBtns[i].uCmdID);
		m_pGroup->AddBtn(pBtn, g_ImgBtns[i].uCmdID);
	}
	m_pGroup->SetBkClr(RGB(245, 245, 245), RGB(245, 245, 245));
	return 0;
}
void CAmdEdt_ImagePropertyView::OnClose()
{
	CView::OnClose();
}
void CAmdEdt_ImagePropertyView::OnDestroy()
{
	if (m_pGroup) {
		delete m_pGroup;
		m_pGroup = NULL;
	}
	if (m_pThmbnGroup) {
		delete m_pThmbnGroup;
		m_pThmbnGroup = NULL;
	}
	if (m_TipCtrl.GetSafeHwnd()) {
		m_TipCtrl.DestroyWindow();
	}
	CView::OnDestroy();
}

void CAmdEdt_ImagePropertyView::OnSize(UINT nType, int cx, int cy)
{
	CView::OnSize(nType, cx, cy);

	if (0 == cx || 0 == cy) {
		return;
	}
	float xScale = 0.f; float yScale = 0.f;
	theApp.GetCurDPIScale(xScale, yScale);
	float scale = min(xScale, yScale);
	CRect rcClient;
	this->GetClientRect(&rcClient);

	int nDemoHeight = 120 * scale;
	m_rcDemoArea = rcClient;
	m_rcDemoArea.left = (rcClient.Width() - nDemoHeight) / 2;
	m_rcDemoArea.right = m_rcDemoArea.left + nDemoHeight;
	m_rcDemoArea.bottom = rcClient.top + nDemoHeight;

	CAmdEdt_RightPanelView* pParent = (CAmdEdt_RightPanelView*)this->GetParent();
	if (pParent) {
		BOOL bVis = !pParent->IsExpand();
		m_pThmbnGroup->SetVisible(bVis);
		if (m_pGroup) {
			m_pGroup->SetVisible(!bVis);
		}
		if (bVis) {
			int nLeftMargin = 4 * scale;
			m_pThmbnGroup->SetStartPos(CPoint(nLeftMargin, 0), TRUE);

			
			int nBtns = m_pThmbnGroup->GetBtnCount();
			for (int i = 0; i < nBtns; i++) {
				CAmdEdt_TitleBtn* pBtn = m_pThmbnGroup->GetBtn(i);
				if (pBtn) {
					CRect rcBtn;
					pBtn->GetRect(rcBtn);
					m_TipCtrl.AddTool(this, pBtn->GetTip(), rcBtn, pBtn->GetCmdID());
				}
			}
			return;
		}
	}

	
	if (m_pGroup) {
		int nMarginLeft = 4 * scale;
		int nMarginRight = 12 * scale;
		int nRotateBtnSpace = 12 * scale;
		int nSpaceV = 20 * scale;
		CRect rcRotateLine = rcClient;
		rcRotateLine.left = nMarginLeft;
		
		rcRotateLine.top = m_rcDemoArea.bottom + 20 * scale;
		int width = (rcClient.Width() - nMarginLeft - nMarginRight - nRotateBtnSpace) / 2;

		CAmdEdt_TitleBtn* pRotateLeft = m_pGroup->GetBtnByCmdID(ID_IMG_ROTATELEFT);
		CRect rcRotateLeft;
		if (pRotateLeft) {
			rcRotateLeft.left = nMarginLeft;
			rcRotateLeft.right = rcRotateLeft.left + width;
			rcRotateLeft.top = rcRotateLine.top;
			int w = 0; int h = 0;
			pRotateLeft->CalcSize(w, h);
			rcRotateLeft.bottom = rcRotateLeft.top + h;

			rcRotateLine.bottom = rcRotateLine.top + h;
			pRotateLeft->SetRect(rcRotateLeft);

			m_TipCtrl.AddTool(this, pRotateLeft->GetTip(), rcRotateLeft, pRotateLeft->GetCmdID());
		}
		CAmdEdt_TitleBtn* pRotateR = m_pGroup->GetBtnByCmdID(ID_IMG_ROTATERIGHT);
		if (pRotateR) {
			CRect rcR = rcRotateLeft;
			rcR.OffsetRect(rcRotateLeft.Width() + nRotateBtnSpace, 0);
			pRotateR->SetRect(rcR);
			rcRotateLine.right = rcR.right;
			m_TipCtrl.AddTool(this, pRotateR->GetTip(), rcR, pRotateR->GetCmdID());
		}
		CRect rcStart = rcRotateLine;
		
		UINT arrBtns[] = { ID_IMG_CROP, ID_IMG_EXPORT, ID_IMG_REPLACE, ID_IMG_DELETE };
		int nBtns = sizeof(arrBtns) / sizeof(UINT);
		for (int i = 0; i < nBtns; i++) {
			CAmdEdt_TitleBtn* pBtn = m_pGroup->GetBtnByCmdID(arrBtns[i]);
			if (pBtn) {
				int w = 0; int h = 0;
				pBtn->CalcSize(w, h);
				CRect rcBtn;
				rcBtn.left = rcStart.left;
				rcBtn.right = rcStart.right;
				rcBtn.top = rcStart.bottom + nSpaceV;
				rcBtn.bottom = rcBtn.top + h;
				pBtn->SetRect(rcBtn);
				m_TipCtrl.AddTool(this, pBtn->GetTip(), rcBtn, pBtn->GetCmdID());
				rcStart = rcBtn;
			}
		}

	}

}


void CAmdEdt_ImagePropertyView::OnLButtonDown(UINT nFlags, CPoint point)
{
	CAmdEdt_TitleBtn* pBtn = HitTestBtns(point);
	if (pBtn) {
		pBtn->LButtonDown(point);
	}
	
	CWnd::OnLButtonDown(nFlags, point);
}


void CAmdEdt_ImagePropertyView::OnLButtonUp(UINT nFlags, CPoint point)
{
	CAmdEdt_TitleBtn* pBtn = HitTestBtns(point);
	if (pBtn) {
		pBtn->LButtonUp(point);
		pBtn->SetCheck(FALSE);
	}
	CWnd::OnLButtonUp(nFlags, point);
}
void CAmdEdt_ImagePropertyView::OnMouseMove(UINT nFlags, CPoint point)
{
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

	CAmdEdt_TitleBtn* pBtn = HitTestBtns(point);
	if (pBtn != m_pCurHoveringBtn) {
		if (m_pCurHoveringBtn) {
			m_pCurHoveringBtn->MouseLeave();
			m_pCurHoveringBtn = NULL;
		}
		if (pBtn) {
			m_pCurHoveringBtn = pBtn;
			m_pCurHoveringBtn->MouseHover();
		}
		Invalidate();
	}

}

BOOL CAmdEdt_ImagePropertyView::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{

	return TRUE;
}
void CAmdEdt_ImagePropertyView::OnRButtonDown(UINT nFlags, CPoint point)
{
	

}
void CAmdEdt_ImagePropertyView::OnRButtonUp(UINT nFlags, CPoint point)
{
	
	











}
LRESULT CAmdEdt_ImagePropertyView::OnMouseLeave(WPARAM wParam, LPARAM lParam)
{
	m_uStatus &= (~CBS_OVER);
	m_uStatus &= (~CBS_TRACKING);


	return 0;
}
LRESULT CAmdEdt_ImagePropertyView::OnMouseHover(WPARAM wParam, LPARAM lParam)
{

	CWnd::OnMouseLeave();
	return 0;
}

void CAmdEdt_ImagePropertyView::OnTimer(UINT_PTR nIDEvent)
{

	CView::OnTimer(nIDEvent);
}
void CAmdEdt_ImagePropertyView::OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	SCROLLINFO scrollinfo;
	scrollinfo.cbSize = sizeof(SCROLLINFO);
	scrollinfo.fMask = SIF_ALL;
	GetScrollInfo(SB_VERT, &scrollinfo);
	


	CRect rc;
	GetClientRect(&rc);

	BOOL bUpdateView = TRUE;
	switch (nSBCode) {
	case SB_LINEDOWN:

		break;
	case SB_LINEUP:

		break;
	case SB_PAGEDOWN:
		

		break;
	case SB_PAGEUP:
		

		break;
	case SB_BOTTOM:

		break;

	case SB_TOP:

		break;
	case SB_THUMBTRACK:
	{

		break;
	}
	case SB_THUMBPOSITION:
	{
		break;
	}
	default:
		break;
	}


	








	
	
	
}

void CAmdEdt_ImagePropertyView::OnRotateLeft()
{
	if (!m_pImgObj || !m_pPageView) {
		return;
	}
	iAmdEdt_ObjectHandler* pObjHandler = theApp.GetObjHandlerByObjType(PAGEOBJ_IMAGE);
	if (pObjHandler) {
		pObjHandler->RotateImg(m_pImgObj, m_pPageView, 90);
	}
}
void CAmdEdt_ImagePropertyView::OnRotateRight()
{
	if (!m_pImgObj || !m_pPageView) {
		return;
	}
	iAmdEdt_ObjectHandler* pObjHandler = theApp.GetObjHandlerByObjType(PAGEOBJ_IMAGE);
	if (pObjHandler) {
		pObjHandler->RotateImg(m_pImgObj, m_pPageView, -90);
	}
}
void CAmdEdt_ImagePropertyView::OnCrop()
{
	if (!m_pImgObj || !m_pPageView) {
		return;
	}
	iAmdEdt_ObjectHandler* pObjHandler = theApp.GetObjHandlerByObjType(PAGEOBJ_IMAGE);
	if (pObjHandler) {
		pObjHandler->CropImg(m_pImgObj, m_pPageView);
	}
}
void CAmdEdt_ImagePropertyView::OnExport()
{
	if (!m_pImgObj || !m_pPageView) {
		return;
	}
	iAmdEdt_ObjectHandler* pObjHandler = theApp.GetObjHandlerByObjType(PAGEOBJ_IMAGE);
	if (pObjHandler) {
		CFileDialog dlg(FALSE, L"Image File(*.jpg)|*.jpg", L"ExportImg.jpg",
			OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, L"Jpg Files(*.jpg)|*.jpg|Png Files(*.png)|*.png|Bitmap Files(*.bmp)|*.bmp|All Files (*.*)|*.*||");
		if (IDOK == dlg.DoModal()) {
			CString csJpg = dlg.GetPathName();
			pObjHandler->Export(m_pImgObj, m_pPageView, csJpg);
			CString csPath;
			int nPos = csJpg.ReverseFind(L'.');
			if (nPos > 0) {
				CString csParam(L"/select,");
				csParam += csJpg;
				if (!csJpg.IsEmpty()) {
					ShellExecute(NULL, L"open", L"explorer.exe", csParam, NULL, SW_SHOWNORMAL);
					
				}
				















			}
			
		}
		
	}
}
void CAmdEdt_ImagePropertyView::OnReplace()
{
	if (!m_pImgObj || !m_pPageView) {
		return;
	}
	iAmdEdt_ObjectHandler* pObjHandler = theApp.GetObjHandlerByObjType(PAGEOBJ_IMAGE);
	if (pObjHandler) {

		CFileDialog dlg(TRUE, L"Image File(*.jpg)|*.jpg", NULL,
			OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, L"Jpg Files(*.jpg)|*.jpg|Png Files(*.png)|*.png|Bitmap Files(*.bmp)|*.bmp|All Files (*.*)|*.*||" );
		if (IDOK == dlg.DoModal()) {
			CString csJpg = dlg.GetPathName();
			m_pImgObj = pObjHandler->ReplaceImg(m_pImgObj, m_pPageView, csJpg);
			InvalidateRect(m_rcDemoArea);
		}
		
		
	}
}
void CAmdEdt_ImagePropertyView::OnEditRedo()
{
	m_pAmdEdtDoc->GetUndo()->Redo();
}



void CAmdEdt_ImagePropertyView::OnEditUndo()
{
	m_pAmdEdtDoc->GetUndo()->Undo();
}
void CAmdEdt_ImagePropertyView::OnDelete()
{
	if (!m_pImgObj || !m_pPageView) {
		return;
	}
	iAmdEdt_ObjectHandler* pObjHandler = theApp.GetObjHandlerByObjType(PAGEOBJ_IMAGE);
	if (pObjHandler) {
		pObjHandler->Delete(m_pImgObj, m_pPageView);
		m_pImgObj = NULL;
		InvalidateRect(m_rcDemoArea);
	}

}

void CAmdEdt_ImagePropertyView::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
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