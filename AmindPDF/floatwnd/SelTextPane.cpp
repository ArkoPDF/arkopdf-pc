#include "pch.h"
#include "../AmindPDF.h"
#include "../resource.h"
#include "SelTextPane.h"
#include "../Amd_Language.h"

#include "../titlebar/mainfrm_titlebtns.h"
#include "CMyComboBox.h"
#include "../ui_style.h"
#include "../floatwnd/TranslatePane.h"
#include "../SkinMgr/SkinMgr.h"

#define CLR_SELTEXT_PANE_BACKGROUND RGB(240, 240, 240)

static void _DrawShadow(IPDF_WindowsDevice* pWinDC, const CRect& rcClient, const CRect& rcRealClient) {
	int corn_clr[48] = { 207,211,215,218,221,224,
						208,212,216,219,222,225,
						209,213,217,220,223,226,
						211,215,219,222,225,228,
						212,216,220,223,226,229,
						214,218,222,225,228,231,
						216,220,224,227,229,232,
						221,225,229,232,235,238 };
	
	
	int c[6] = { 187,193,202,207,210,221 };

	int xStart = rcRealClient.left;
	int yStart = rcRealClient.top;
	int xEnd = rcRealClient.right;
	
	for (int i = 0; i < 6; i++) {
		pWinDC->DrawCosmeticLine((float)xStart, (float)yStart - i, (float)xEnd, (float)yStart - i,
			COLOR_ARGB_MAKE(45, c[i], c[i], c[i]), PDSDK_FILL_WINDING, 45);
	}
	
	yStart = rcRealClient.bottom;
	for (int i = 0; i < 6; i++) {
		pWinDC->DrawCosmeticLine((float)xStart, (float)yStart + i, (float)xEnd, (float)yStart + i,
			COLOR_ARGB_MAKE(45, c[i], c[i], c[i]), PDSDK_FILL_WINDING, 45);
	}
	
	xStart = rcClient.left;
	xEnd = rcRealClient.left;
	yStart = rcRealClient.top;
	int yEnd = rcRealClient.bottom;

	for (int i = 0; i < 6; i++) {
		pWinDC->DrawCosmeticLine((float)xEnd - i, (float)yStart, (float)xEnd - i, (float)yEnd,
			COLOR_ARGB_MAKE(45, c[i], c[i], c[i]), PDSDK_FILL_WINDING, 45);
	}

	
	xStart = rcRealClient.right + 1;
	for (int i = 0; i < 6; i++) {
		pWinDC->DrawCosmeticLine((float)xStart + i, (float)yStart, (float)xStart + i, (float)yEnd,
			COLOR_ARGB_MAKE(45, c[i], c[i], c[i]), PDSDK_FILL_WINDING, 45);
	}


	
	xStart = rcClient.left;
	yStart = rcRealClient.top;
	for (int i = 0; i < 6; i++) {
		for (int j = 0; j < 6; j++) {
			int clr = corn_clr[i * 6 + 2 + (5 - j)];
			pWinDC->DrawCosmeticLine((float)xStart + i, (float)yStart - j, (float)xStart + i, (float)yStart - j,
				COLOR_ARGB_MAKE(45, clr, clr, clr), PDSDK_FILL_WINDING, 45);
		}
	}
	
	xStart = rcRealClient.right + 1;
	for (int i = 0; i < 6; i++) {
		for (int j = 0; j < 6; j++) {
			if (i >= 4 && j >= 4)
				continue;
			int clr = corn_clr[i * 6 + 2 + j];
			pWinDC->DrawCosmeticLine((float)xStart + i, (float)yStart - j, (float)xStart + i, (float)yStart - j,
				COLOR_ARGB_MAKE(45, clr, clr, clr), PDSDK_FILL_WINDING, 45);
		}
	}

	
	xStart = rcClient.left;
	yStart = rcRealClient.bottom;
	for (int i = 0; i < 6; i++) {
		for (int j = 0; j < 6; j++) {
			if (i <= 1 && j >= 6)
				continue;
			int clr = corn_clr[i * 6 + (7 - j)];
			pWinDC->DrawCosmeticLine((float)xStart + i, (float)yStart + j, (float)xStart + i, (float)yStart + j,
				COLOR_ARGB_MAKE(45, clr, clr, clr), PDSDK_FILL_WINDING, 45);
		}
	}
	
	xStart = rcRealClient.right + 1;

	for (int i = 0; i < 6; i++) {
		for (int j = 0; j < 8; j++) {
			if (i >= 4 && j >= 6)
				continue;
			int clr = corn_clr[i * 6 + j];
			pWinDC->DrawCosmeticLine((float)xStart + i, (float)yStart + j, (float)xStart + i, (float)yStart + j,
				COLOR_ARGB_MAKE(45, clr, clr, clr), PDSDK_FILL_WINDING, 45);
		}
	}
}

CSelTextToolPane::CSelTextToolPane(CWnd* pParent)

{
	m_uStatus = 0;
	m_pBackGround = NULL;



	m_pTool = NULL;
	m_pPageView = NULL;


	m_iMode = ID_TRANSLATION;
	m_hBgBr = NULL;
	m_iHovBtn = -1;
	m_iPressedBtn = -1;
}
CSelTextToolPane::~CSelTextToolPane()
{
	if (m_pBackGround) {
		delete m_pBackGround;
	}
}
















BEGIN_MESSAGE_MAP(CSelTextToolPane, CWnd)
	
	ON_WM_CREATE()
	ON_WM_PAINT()
	ON_WM_KEYDOWN()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_RBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_WM_ERASEBKGND()
	ON_WM_SIZE()
	ON_WM_CTLCOLOR()
	ON_MESSAGE(WM_MOUSELEAVE, OnMouseLeave)
	ON_MESSAGE(WM_MOUSEHOVER, OnMouseHover)
	ON_MESSAGE(UMSG_COMBO_SEL_CHANGE, &CSelTextToolPane::OnUserMsgComboSelChange)
	ON_WM_SHOWWINDOW()

	
	











	ON_WM_CANCELMODE()
	ON_WM_ACTIVATE()
END_MESSAGE_MAP()

void CSelTextToolPane::OnCancelMode()
{
	if (GetCapture() == this) {
		ReleaseCapture();
	}
	this->ShowWindow(SW_HIDE);
}
void CSelTextToolPane::OnActivate(UINT nState, CWnd* pWndOther, BOOL bMinimized)
{
	CWnd::OnActivate(nState, pWndOther, bMinimized);
	if (nState == WA_INACTIVE) {
		if (GetCapture() == this) {
			ReleaseCapture();
		}
		this->ShowWindow(SW_HIDE);
	}
}
void CSelTextToolPane::DrawBackground(CDC* pCmpDC, CDC* pDC, const CRect& rcDest, int xSrc, int ySrc)
{
	if (m_pBackGround) {
		CDC bkDC;
		bkDC.CreateCompatibleDC(pCmpDC);
		bkDC.SelectObject(m_pBackGround);
		bkDC.SetBkMode(TRANSPARENT);
		pDC->BitBlt(rcDest.left, rcDest.top, rcDest.Width(), rcDest.Height(), &bkDC, xSrc, ySrc, SRCCOPY);
		bkDC.DeleteDC();
	}
}

void CSelTextToolPane::BuildBackground()
{
	
	if (m_pBackGround) {
		m_pBackGround->DeleteObject();
		delete m_pBackGround;
	}

	
	m_pBackGround = new CBitmap;
	CRect rcClient;
	this->GetClientRect(&rcClient);
	CDC bkDC;
	CDC* pDC = GetDC();
	bkDC.CreateCompatibleDC(pDC);
	m_pBackGround->CreateCompatibleBitmap(pDC, rcClient.Width(), rcClient.Height());
	bkDC.SelectObject(m_pBackGround);
	bkDC.SetBkMode(TRANSPARENT);


	CRect rcWnd;
	this->GetWindowRect(&rcWnd);

	HDC hDC = ::GetDC(NULL);
	CDC dcParent;
	dcParent.Attach(hDC);
	bkDC.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &dcParent, rcWnd.left, rcWnd.top, SRCCOPY);
	::ReleaseDC(NULL, hDC);
	bkDC.DeleteDC();
	this->ReleaseDC(pDC);
}

void CSelTextToolPane::CalcSize(int&w, int& h)
{
	int nMarginH = 4;
	int nMarginV = 4;
	int nShadow = 6;
	LayoutBtns();
	int n = m_arrBtnRect.GetSize();
	CRect rcLast = m_arrBtnRect[n - 1];
	w = rcLast.right + nMarginH + nShadow;
	h = rcLast.bottom + nMarginV + nShadow;
}
void CSelTextToolPane::LayoutBtns()
{
	int n = m_arrBtnRect.GetSize();
	for (int i = 0; i < n; i++) {
		CRect* p = m_arrBtnRect[i];
		if (p) {
			delete p;
		}
	}
	m_arrBtnRect.RemoveAll();

	int nMarginH = 4;
	int nMarginV = 4;
	int nBtnW = CSkinMgr::Get()->GetSelTextPaneBtnWidth();
	int nIconW = CSkinMgr::Get()->GetSelTextPaneIconWidth();
	int nBtnSpace = CSkinMgr::Get()->GetFloatPaneBtnSpace();
	int nBtnSepSpace = 12;
	int nSepW = 1;
	int nIconTextSpace = CSkinMgr::Get()->GetFloatPaneBtnIconTextSpace();
	int nDropW = 6;

	int nShadow = 6;
	
	int left = nMarginH+ nShadow;
	UINT uBmpIDs[] = { ICON_SEL_TEXT_HILIGHTANNOT, ICON_SEL_TEXT_UNDERLINENNOT,ICON_SEL_TEXT_STRIKEOUTANNOT,
	ICON_SEL_TEXT_STICKEANNOT, ICON_SEL_TEXT_LINKTANNOT,ICON_SEL_TEXT_ADDBOOKMARK,
	ICON_SEL_TEXT_COPYTEXT };
	int y = nMarginV + nShadow;
	for (int i = 0; i < sizeof(uBmpIDs) / sizeof(UINT); i++) {
		
		CRect* pRect = new CRect(left, y, left + nBtnW, y + nBtnW);
		left = left + nBtnW;
		if (ICON_SEL_TEXT_COPYTEXT != uBmpIDs[i]) {
			left += nBtnSpace;
		}
		m_arrBtnRect.Add(pRect);
	}
	
	CRect* pRect = new CRect(left, y, left + nIconW, y + nBtnW);
	m_arrBtnRect.Add(pRect);
	left = pRect->right + 1;
	
	int nInner = 4;
	int w1 = 24;
	pRect = new CRect(left, y, left + w1, y + nBtnW);
	left += nInner;
	left += w1;
	left += nIconTextSpace;

	HDC hDC = ::GetWindowDC(NULL);
	Gdiplus::Graphics g(hDC);
	CString csTrans = CAmdEdt_LanguageMgr::LoadString("AmindPDF", m_iMode);
	int w2 = 0, h2 = 0;
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CSkinMgr::MeasureText(g, csTrans, pSkinMgr->m_csFontMain,
		pSkinMgr->m_fFloatPaneBtnFontSize, FontStyleRegular, w2, h2);
	::ReleaseDC(NULL, hDC);

	left += w2;
	left += nInner;
	pRect->right = left;
	m_arrBtnRect.Add(pRect);
	left += 1;

	



}
int CSelTextToolPane::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;
	EnableToolTips(TRUE);
	m_TipCtrl.Create(this);
	m_TipCtrl.Activate(TRUE);

	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	pSkinMgr->LoadSelTextPaneIcons(m_arrBtnBmps);
	IPDF_DIBitmap* pAiBmp = pSkinMgr->LoadAiBmp(24, 24);
	m_arrBtnBmps.Add(pAiBmp);
	IPDF_DIBitmap* pDropBmp = pSkinMgr->GetDropArrowBmp();
	m_arrBtnBmps.Add(pDropBmp->Clone());
	return 0;
}























































































































































void CSelTextToolPane::OnPaint()
{
	BOOL bGeekerPDF = FALSE;
	CPaintDC dc(this); 
	CSkinMgr* pSkinMgr = CSkinMgr::Get();

	CRect rcClient;
	GetClientRect(rcClient);
	CRect rcReal = rcClient;
	rcReal.DeflateRect(6, 6);

	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(&dc, rcClient.Width(), rcClient.Height());
	memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);
	memDC.FillSolidRect(rcClient.left, rcClient.top, 
		rcClient.Width(), rcClient.Height(), pSkinMgr->m_clrFloatPaneBg.ToCOLORREF());
	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);

	DrawBackground(&dc, &memDC, rcClient, 0, 0);
	
	CSkinMgr::DrawRoundRect(g, rcReal, 6, 1, 
		pSkinMgr->m_clrFloatPaneBorder, TRUE, pSkinMgr->m_clrFloatPaneBg);

	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	pWinDC->Attach(memDC.GetSafeHdc());
	









	
	UINT uBmpIDs[] = { ICON_SEL_TEXT_HILIGHTANNOT, ICON_SEL_TEXT_UNDERLINENNOT,ICON_SEL_TEXT_STRIKEOUTANNOT,
	ICON_SEL_TEXT_STICKEANNOT, ICON_SEL_TEXT_LINKTANNOT,ICON_SEL_TEXT_ADDBOOKMARK,
	ICON_SEL_TEXT_COPYTEXT};
	int nBtns = sizeof(uBmpIDs) / sizeof(UINT);
	for (int i = 0; i < nBtns; i++) {
		CRect* pRect = m_arrBtnRect[i];
		IPDF_DIBitmap* pBmp = m_arrBtnBmps[i];
		if (i == m_iHovBtn) {
			CSkinMgr::DrawRoundRect(g, *pRect, 8, 1, 
				pSkinMgr->m_clrFloatPaneHov, TRUE, pSkinMgr->m_clrFloatPaneHov);
		}
		int left = pRect->left + (pRect->Width() - pBmp->GetWidth()) / 2;
		int top = pRect->top + (pRect->Height() - pBmp->GetHeight()) / 2;
		pWinDC->SetDIBits(pBmp, left, top);
	}
	
	CRect* pRect = m_arrBtnRect[nBtns];
	int x = pRect->left + pRect->Width() / 2;
	int y = pRect->top;
	int y2 = pRect->bottom;
	Gdiplus::Pen pen(pSkinMgr->m_clrTitleBarSep, 1);
	pen.SetStartCap(Gdiplus::LineCapRound); 
	pen.SetEndCap(Gdiplus::LineCapRound);   
	g.DrawLine(&pen, x, y, x, y2);

	
	
	int nInner = 4;
	CString csTrans = CAmdEdt_LanguageMgr::LoadString("AmindPDF", m_iMode);
	int nIconTextSpace = CSkinMgr::Get()->GetFloatPaneBtnIconTextSpace();
	IPDF_DIBitmap* pAiBmp = m_arrBtnBmps[nBtns];
	CRect rcAiBtn = *m_arrBtnRect[nBtns+1];
	if ((nBtns+1) == m_iHovBtn) {
		CSkinMgr::DrawRoundRect(g, rcAiBtn, 8, 1,
			pSkinMgr->m_clrFloatPaneHov, TRUE, pSkinMgr->m_clrFloatPaneHov);
	}
	int left = rcAiBtn.left+ nInner;
	if (pAiBmp) {
		int top = rcAiBtn.top + (rcAiBtn.Height() - pAiBmp->GetHeight()) / 2;
		pWinDC->SetDIBits(pAiBmp, left, top);
		left += pAiBmp->GetWidth();
		left += nIconTextSpace;
	}
	int w1 = 0, h1 = 0;
	CSkinMgr::MeasureText(g, csTrans, pSkinMgr->m_csFontMain,
		pSkinMgr->m_fFloatPaneBtnFontSize, FontStyleRegular, w1, h1);
	int t = rcAiBtn.top + (rcAiBtn.Height() - h1) / 2;
	CSkinMgr::DrawText(g, csTrans, left, t, pSkinMgr->m_clrText91, pSkinMgr->m_csFontMain,
		pSkinMgr->m_fFloatPaneBtnFontSize, FontStyleRegular);

	
	












	
	_DrawShadow(pWinDC, rcClient, rcReal);
	pWinDC->Release();

	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);

	memBmp.DeleteObject();
	memDC.DeleteDC();
}


static HBRUSH _PaneBgBrush()
{
	static HBRUSH s_h = NULL;
	static COLORREF s_clr = CLR_INVALID;
	COLORREF clr = CSkinMgr::Get()->m_clrFloatPaneBg.ToCOLORREF();
	if (s_h == NULL || s_clr != clr) {
		if (s_h) ::DeleteObject(s_h);
		s_h = ::CreateSolidBrush(clr);
		s_clr = clr;
	}
	return s_h;
}

BOOL CSelTextToolPane::OnEraseBkgnd(CDC* pDC)
{
	CRect rc;
	GetClientRect(&rc);
	pDC->FillSolidRect(&rc, CSkinMgr::Get()->m_clrFloatPaneBg.ToCOLORREF());
	return TRUE;
}




















HBRUSH CSelTextToolPane::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	if (nCtlColor == CTLCOLOR_DLG) {
		pDC->SetBkColor(CSkinMgr::Get()->m_clrFloatPaneBg.ToCOLORREF());
		return _PaneBgBrush();
	}
	return CWnd::OnCtlColor(pDC, pWnd, nCtlColor);
}

void CSelTextToolPane::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);
	LayoutBtns();
	UINT uTips[] = { IDS_MBTN_ANNOT_HILIGHT_TIP,IDS_MBTN_ANNOT_UNDERLINE_TIP,IDS_MBTN_ANNOT_STRIKEOUT_TIP,IDS_MBTN_ANNOT_NOTE_TIP,
		IDS_MBTN_EDIT_LINK,IDS_NAV_ADD_BOOKMARK_TIP,ID_EDIT_COPY };
	int n = sizeof(uTips) / sizeof(UINT);
	if (n >= m_arrBtnRect.GetSize()) {
		n = m_arrBtnRect.GetSize() - 1;
	}
	for (int i = 0; i < n; i++) {
		CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", uTips[i]);
		m_TipCtrl.DelTool(this, i + 1001);
		m_TipCtrl.AddTool(this, csTip, m_arrBtnRect[i], i + 1001);
	}

}
void CSelTextToolPane::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	if (nChar == VK_ESCAPE) {
		this->ShowWindow(SW_HIDE);
		return;
	}

	CWnd::OnKeyDown(nChar, nRepCnt, nFlags);
}

BOOL CSelTextToolPane::PreTranslateMessage(MSG* pMsg)
{
	if (WM_SYSKEYDOWN == pMsg->message && pMsg->wParam == VK_MENU) {
		return TRUE;
	}
	
	







	if (pMsg->message == WM_MOUSEMOVE) {
		if (m_TipCtrl.GetSafeHwnd()) {
			m_TipCtrl.RelayEvent(pMsg);
		}
	}
	return CWnd::PreTranslateMessage(pMsg);
}
void CSelTextToolPane::OnShowWindow(BOOL bShow, UINT nStatus)
{
	CWnd::OnShowWindow(bShow, nStatus);
	BuildBackground();

}


void CSelTextToolPane::OnLButtonDown(UINT nFlags, CPoint point)
{
	m_ptLbtnDown = point;
	CWnd::OnLButtonDown(nFlags, point);
}
void CSelTextToolPane::OnLButtonUp(UINT nFlags, CPoint point)
{
	CWnd::OnLButtonUp(nFlags, point);
	int iPress = -1;
	int n = m_arrBtnRect.GetSize();
	for (int i = 0; i < n; i++) {
		if (i == 7) {
			continue;
		}
		if (m_arrBtnRect[i]->PtInRect(m_ptLbtnDown) 
			&& m_arrBtnRect[i]->PtInRect(point)) {
			iPress = i;
			break;
		}
	}
	if (iPress >= 0) {
		switch (iPress)
		{
		case 0:
			OnBnClickedBtnHilight();
			break;
		case 1:
			OnBnClickedBtnUnderline();
			break;
		case 2:
			OnBnClickedBtnStrikeout();
			break;
		case 3:
			OnBnClickedBtnNote();
			break;
		case 4:
			OnBnClickedBtnLink();
			break;
		case 5:
			OnBnClickedBtnBookmark();
			break;
		case 6:
			OnBnClickedBtnCopy();
			break;
		case 7:
			break;
		case 8:
			m_pTool->DoCommand(m_pPageView, m_iMode);
		
			break;
		case 9:
		{
			


































		}
			break;

		default:
			break;
		}
	}








	m_ptLbtnDown = CPoint(-1, -1);
}
void CSelTextToolPane::DoModeChange(int iMode)
{
	if (m_iMode == iMode) {
		return;
	}
	int iLastMode = m_iMode;
	m_iMode = iMode;
	int iM = AI_MODE_TRANSLATE;
	if (m_iMode == ID_TRANSLATION) {
		iM = AI_MODE_TRANSLATE;
	}else if (m_iMode == ID_EXPLAIN) {
		iM = AI_MODE_EXPLAIN;
	}else if (m_iMode == ID_SUMMARY) {
		iM = AI_MODE_SUMMARY;
	}
	theApp.SetFloatAIMode(iM);
	
	
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CDC* pDC = this->GetDC();
	Gdiplus::Graphics g(pDC->GetSafeHdc());
	
	CString csOldTrans = CAmdEdt_LanguageMgr::LoadString("AmindPDF", iLastMode);
	CString csNewTrans = CAmdEdt_LanguageMgr::LoadString("AmindPDF", m_iMode);
	int w1 = 0; int h1 = 0;
	int w2 = 0; int h2 = 0;
	CSkinMgr::MeasureText(g, csOldTrans, pSkinMgr->m_csFontMain,
		pSkinMgr->m_fFloatPaneBtnFontSize, FontStyleRegular, w1, h1);
	CSkinMgr::MeasureText(g, csNewTrans, pSkinMgr->m_csFontMain,
		pSkinMgr->m_fFloatPaneBtnFontSize, FontStyleRegular, w2, h2);
	ReleaseDC(pDC);
	int dx = w2 - w1;
	if (dx != 0) {
		m_arrBtnRect[8]->right += dx;
		m_arrBtnRect[9]->OffsetRect(dx, 0);
		CRect rcPane;
		GetWindowRect(&rcPane);
		GetParent()->ScreenToClient(&rcPane);
		rcPane.right += dx;
		MoveWindow(&rcPane);
	}
	this->ShowWindow(SW_HIDE);
	BuildBackground();
	this->ShowWindow(SW_SHOW);
	CRect rcClient;
	GetClientRect(&rcClient);
	CRect rcInv = m_arrBtnRect[8];
	rcInv.right = rcClient.right;
	InvalidateRect(&rcInv);

	
}
void CSelTextToolPane::OnRButtonDown(UINT nFlags, CPoint point)
{
	CWnd::OnRButtonDown(nFlags, point);
}



















void CSelTextToolPane::OnMouseMove(UINT nFlags, CPoint point)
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
	
	int iHov = -1;
	int n = m_arrBtnRect.GetSize();
	for (int i = 0; i < n; i++) {
		if (i == 7) {
			continue;
		}
		if (m_arrBtnRect[i]->PtInRect(point)) {
			iHov = i;
			break;
		}
	}
	if (iHov != m_iHovBtn) {
		CRect rcInv;
		if (m_iHovBtn>=0) {
			CRect rcOld = m_arrBtnRect[m_iHovBtn];
			rcInv.UnionRect(rcInv, rcOld);
		}
		if (iHov >= 0) {
			CRect rc = m_arrBtnRect[iHov];
			rcInv.UnionRect(rcInv, rc);
		}
		m_iHovBtn = iHov;
		rcInv.InflateRect(2, 2);
		InvalidateRect(rcInv);
	}
	
	
	CWnd::OnMouseMove(nFlags, point);
}
LRESULT CSelTextToolPane::OnMouseLeave(WPARAM wParam, LPARAM lParam)
{
	m_uStatus &= (~CBS_OVER);
	m_uStatus &= (~CBS_TRACKING);
	m_iHovBtn = -1;
	Invalidate();
	return 0;
}
LRESULT CSelTextToolPane::OnMouseHover(WPARAM wParam, LPARAM lParam)
{
	m_uStatus |= CBS_OVER;
	

	return 0;
}
BOOL CSelTextToolPane::DestroyWindow()
{



	if (m_pBackGround) {
		m_pBackGround->DeleteObject();
		delete m_pBackGround;
		m_pBackGround = NULL;
	}
	









	int n = m_arrBtnBmps.GetSize();
	for (int i = 0; i < n; i++) {
		IPDF_DIBitmap* p = m_arrBtnBmps[i];
		if (p) {
			p->Release();
		}
	}
	m_arrBtnBmps.RemoveAll();
	
	n = m_arrBtnRect.GetSize();
	for (int i = 0; i < n; i++) {
		CRect* p = m_arrBtnRect[i];
		if (p) {
			delete p;
		}
	}
	m_arrBtnRect.RemoveAll();

	if (m_TipCtrl.GetSafeHwnd()) {
		m_TipCtrl.DestroyWindow();
	}
	if (m_hBgBr) {
		::DeleteObject(m_hBgBr);
		m_hBgBr = NULL;
	}
	return CWnd::DestroyWindow();
}


LRESULT CSelTextToolPane::OnUserMsgComboSelChange(WPARAM wParam, LPARAM lParam) {
	int ctrlID = (int)wParam;
	
	if (ctrlID == IDC_COMBO_TRANSLATE) {
		
	}

	return 0;
}
void CSelTextToolPane::OnCbnKillfocusComboFontSize()
{
	

}

void CSelTextToolPane::OnStnClickedStaticTip()
{

}
void CSelTextToolPane::OnBnClickedBtnCopy()
{
	if (m_pTool) {
		m_pTool->DoCommand(m_pPageView, ID_EDIT_COPY);
	}
}
void CSelTextToolPane::OnBnClickedBtnHilight()
{
	if (m_pTool) {
		m_pTool->DoCommand(m_pPageView, ID_SELECTTEXT_HILIGHT);
	}
}
void CSelTextToolPane::OnBnClickedBtnUnderline()
{
	if (m_pTool) {
		m_pTool->DoCommand(m_pPageView, ID_SELECTTEXT_UNDERLINE);
	}
}
void CSelTextToolPane::OnBnClickedBtnStrikeout()
{
	if (m_pTool) {
		m_pTool->DoCommand(m_pPageView, ID_SELECTTEXT_STRIKEOUT);
	}
}
void CSelTextToolPane::OnBnClickedBtnSquiggly()
{
	if (m_pTool) {
		m_pTool->DoCommand(m_pPageView, ID_SELECTTEXT_SQUIGGLY);
	}
}
void CSelTextToolPane::OnBnClickedBtnNote()
{
	if (m_pTool) {
		m_pTool->DoCommand(m_pPageView, ID_SELECTTEXT_NOTE);
	}
}
void CSelTextToolPane::OnBnClickedBtnLink()
{
	if (m_pTool) {
		m_pTool->DoCommand(m_pPageView, ID_SELECTTEXT_CREATLINK);
	}
}
void CSelTextToolPane::OnBnClickedBtnBookmark()
{
	if (m_pTool) {
		m_pTool->DoCommand(m_pPageView, ID_SELECTTEXT_ADDBOOKMAEK);
	}
}