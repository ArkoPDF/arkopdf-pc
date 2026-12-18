#include "pch.h"
#include "../MainFrm.h"
#include "SignPane.h"
#include "../resource.h"


#include "../Amd_Language.h"
#include "../Utilities.h"
#ifndef SHARED_HANDLERS
#include "../AmindPDF.h"
#endif
#include "../internalSDK/iAmdEdt_Handlers.h"
#include "../sign/sign_place_dlg.h"
#include "../sign/sign_place_tool.h"
#include "../ui_style.h"
#include "../SkinMgr/SkinMgr.h"

static void _DrawRoundRectange(Gdiplus::Graphics& g, float x, float y, float Width, float Height, float arcSize, Color lineColor, float lineWidth, BOOL bDash, BOOL fillPath, Color fillColor)
{
	
	float hew = 10;
	float heh = 10;

	
	if (fabs(hew - heh) > 10) {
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
	
	if (bDash) {
		pen.SetDashStyle(DashStyleDash);
	}


	
	g.DrawPath(&pen, &roundRectPath);

	
	if (!fillPath) {
		return;
	}
	else if (fillColor.GetAlpha() == 0) {
		fillColor = lineColor; 
	}

	
	SolidBrush brush(fillColor);

	
	g.FillPath(&brush, &roundRectPath);

}

CSignItem::CSignItem()
{
	m_uStatus = 0;
	m_bCheck = FALSE;
	m_pSignBmp = NULL;
}
CSignItem::~CSignItem()
{
	if (m_pSignBmp) {
		m_pSignBmp->Release();
	}
}

BEGIN_MESSAGE_MAP(CSignItem, CButton)
	ON_WM_MOUSEMOVE()
	ON_MESSAGE(WM_MOUSELEAVE, OnMouseLeave)
	ON_MESSAGE(WM_MOUSEHOVER, OnMouseHover)
END_MESSAGE_MAP()

void CSignItem::SetCheck(BOOL bCheck)
{
	if (m_bCheck == bCheck) {
		return;
	}
	m_bCheck = bCheck;
	Invalidate();
}

void CSignItem::SetSignerPDF(const CString& csSign)
{
	if (csSign.IsEmpty()) {
		m_csSignerPDF = L"";
		return;
	}
	CRect rcClient;
	GetClientRect(&rcClient);
	rcClient.DeflateRect(8, 6);	
	LoadBmp(csSign, rcClient.Width(), 52);	
	Invalidate();
}
void CSignItem::LoadBmp(const CString& csImg, int width, int height)
{
	IPDF_Document* pDoc = PDSDK_NewDocument();
	int n = pDoc->Open(csImg);
	if (n != 0) {
		PDSDK_ReleaseDocument(pDoc);
		return;
	}
	
	m_csSignerPDF = csImg;
	if (m_pSignBmp) {
		m_pSignBmp->Release();
	}

	int nPages = pDoc->GetPageCount();
	if (nPages <= 0) {
		return;
	}

	IPDF_Page* pPage = pDoc->GetPage(0);
	pPage->ParseContent();

	
	
	float fPageW = pPage->GetWidth();
	float fPageH = pPage->GetHeight();
	if (fPageW < 1.f) fPageW = 1.f;
	if (fPageH < 1.f) fPageH = 1.f;
	float fScale = (width / fPageW < height / fPageH) ? (width / fPageW) : (height / fPageH);
	int nBmpW = (int)(fPageW * fScale + 0.5f);
	int nBmpH = (int)(fPageH * fScale + 0.5f);
	if (nBmpW < 1) nBmpW = 1;
	if (nBmpH < 1) nBmpH = 1;
	IPDF_Matrix* pCTM = PDSDK_NewMatrix();
	pPage->GetDisplayMatrix(pCTM, 0, 0, nBmpW, nBmpH, 0);
	m_pSignBmp = PDSDK_NewDIBitmap(DIB_ARGB, nBmpW, nBmpH);
	m_pSignBmp->Clear(COLOR_ARGB_MAKE(0, 255, 255, 255));
	IPDF_RenderContext* pRender = PDSDK_NewRenderContext();
	pRender->Create(pPage, pCTM);
	RENDER_OPTION opt;
	opt.m_BackColor = COLOR_ARGB_MAKE(0, 255, 255, 255);
	opt.m_ForeColor = COLOR_ARGB_MAKE(0, 0, 0, 0);
	opt.m_ColorMode = PDSDK_RENDER_COLOR_NORMAL;
	opt.m_Flags = PDSDK_RENDER_CLEARTYPE;
	pRender->Render(m_pSignBmp, pCTM, &opt);
	
	pCTM->Release();
	pRender->Release();
	pPage->Release();
	
	pDoc->Close();
	PDSDK_ReleaseDocument(pDoc);
}

void CSignItem::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct)
{
	if (NULL == lpDrawItemStruct->hDC)
		return;
	CDC *pDC = CDC::FromHandle(lpDrawItemStruct->hDC);
	int nSaveDC = pDC->SaveDC();
	CRect rect = lpDrawItemStruct->rcItem;

	CDC memDC;
	memDC.CreateCompatibleDC(pDC);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(pDC, rect.Width(), rect.Height());
	memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);
	memDC.FillSolidRect(rect.left, rect.top, rect.Width(),
		rect.Height(), CLR_DLG_BG);
	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);

	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	pWinDC->Attach(memDC.GetSafeHdc());

	BOOL bEnable = IsWindowEnabled();
	BOOL bOver = FALSE;
	BOOL bSel = FALSE;
	if (bEnable)
	{
		if (m_uStatus & CBS_OVER) {
			bOver = TRUE;
		}
	}
	UINT state = lpDrawItemStruct->itemState;
	if (state & ODS_FOCUS) {
		m_uStatus |= (CBS_FOCUS | CBS_SELECTED);
	}
	else
	{
		m_uStatus &= ~(CBS_FOCUS | CBS_SELECTED);
	}
	if (state & ODS_SELECTED || state & ODS_DEFAULT)
	{
		m_uStatus |= CBS_FOCUS;
		bSel = TRUE;
	}
	


	
	{
		CSkinMgr* pSkin = CSkinMgr::Get();
		Gdiplus::Color clrBorder = bSel ? pSkin->m_clrAccent
			: (bOver ? pSkin->m_clrAccentHover : pSkin->m_clrDlgEditBorderN);
		Gdiplus::Color clrFill = (bSel || bOver)
			? pSkin->m_clrDlgEditBg : Gdiplus::Color(255, 255, 255);
		CSkinMgr::DrawRoundRect(g, rect, 8, (bSel || bOver) ? 2 : 1, clrBorder, TRUE, clrFill);
	}
	if (m_pSignBmp) {
		int left = rect.left + (rect.Width() - m_pSignBmp->GetWidth()) / 2;
		int top = rect.top + (rect.Height() - m_pSignBmp->GetHeight()) / 2;
		pWinDC->SetDIBits(m_pSignBmp, left, top);
	}
	

	

	
	pDC->BitBlt(0, 0, rect.Width(), rect.Height(), &memDC, 0, 0, SRCCOPY);

	pWinDC->Release();
	memBmp.DeleteObject();
	memDC.DeleteDC();
	
	pDC->RestoreDC(nSaveDC);
}
void CSignItem::PreSubclassWindow()
{
	CButton::PreSubclassWindow();
	ModifyStyle(0, BS_OWNERDRAW);
}

void CSignItem::OnMouseMove(UINT nFlags, CPoint point)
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

	CButton::OnMouseMove(nFlags, point);
}
LRESULT CSignItem::OnMouseLeave(WPARAM wParam, LPARAM lParam)
{
	m_uStatus &= (~CBS_OVER);
	m_uStatus &= (~CBS_TRACKING);
	InvalidateRect(NULL, FALSE);
	return 0;
}
LRESULT CSignItem::OnMouseHover(WPARAM wParam, LPARAM lParam)
{
	m_uStatus |= CBS_OVER;
	InvalidateRect(NULL);
	return 0;
}




CSignPane::CSignPane(CWnd* pParent)
	:CDialogEx(IDD, pParent)
{

	m_uToolBtnID = -1;
	m_uStatus = 0;
	m_bMouseEnter = FALSE;
	m_nSignerPDF = 0;
	m_nItemGap = 4;
	m_nNoteH = 44;
	m_pNoSignerBmp = NULL;
	m_pParentWnd = pParent;
}
CSignPane::~CSignPane()
{
	if (m_fontClrTitle.GetSafeHandle())
		m_fontClrTitle.DeleteObject();
}

void CSignPane::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	
	DDX_Control(pDX, IDC_BUTTON_SIGNER1, m_btn1);
	DDX_Control(pDX, IDC_BUTTON_SIGNER2, m_btn2);
	DDX_Control(pDX, IDC_BUTTON_SIGNER3, m_btn3);
	DDX_Control(pDX, IDC_BUTTON_SIGNER4, m_btn4);
	DDX_Control(pDX, IDC_BUTTON_SIGNER5, m_btn5); 
	DDX_Control(pDX, IDC_BUTTON_CREATE, m_btnCreate);
	
}

BEGIN_MESSAGE_MAP(CSignPane, CDialogEx)
	
	ON_WM_PAINT()
	ON_WM_KEYDOWN()
	ON_WM_LBUTTONDOWN()
	ON_WM_RBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_WM_ERASEBKGND()
	ON_WM_SIZE()
	ON_WM_CTLCOLOR()
	ON_MESSAGE(WM_MOUSELEAVE, OnMouseLeave)
	ON_MESSAGE(WM_MOUSEHOVER, OnMouseHover)
	
	ON_BN_CLICKED(IDC_BUTTON_SIGNER1, &CSignPane::OnBnClickedBtnItem1)
	ON_BN_CLICKED(IDC_BUTTON_SIGNER2, &CSignPane::OnBnClickedBtnItem2)
	ON_BN_CLICKED(IDC_BUTTON_SIGNER3, &CSignPane::OnBnClickedBtnItem3)
	ON_BN_CLICKED(IDC_BUTTON_SIGNER4, &CSignPane::OnBnClickedBtnItem4)
	ON_BN_CLICKED(IDC_BUTTON_SIGNER5, &CSignPane::OnBnClickedBtnItem5)
	ON_BN_CLICKED(IDC_BUTTON_CREATE, &CSignPane::OnBnClickedButtonCreate)
	ON_WM_SHOWWINDOW()
	ON_WM_CANCELMODE()
	ON_WM_ACTIVATE()
END_MESSAGE_MAP()
void CSignPane::OnCancelMode()
{
	


	if (GetCapture() == this) {
		ReleaseCapture();
	}
	this->ShowWindow(SW_HIDE);
}
void CSignPane::OnActivate(UINT nState, CWnd* pWndOther, BOOL bMinimized)
{
	CDialogEx::OnActivate(nState, pWndOther, bMinimized);



	if (nState == WA_INACTIVE) {
		if (GetCapture() == this) {
			ReleaseCapture();
		}
		this->ShowWindow(SW_HIDE);
	}
}
































































BOOL CSignPane::OnInitDialog()
{
	theApp.EnableWindowRoundedCorners(GetSafeHwnd(), DWMWCP_ROUNDSMALL_A);
	ModifyStyle(WS_BORDER, 0, SWP_FRAMECHANGED);	
	CDialogEx::OnInitDialog();
	m_fontClrTitle.CreateFont(18, 0, 0, 0, FW_BOLD, FALSE, FALSE, 0,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, FONT_MAIN_USED);
	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));

	
	
	

	m_btnCreate.SetColors(CLR_DLG_OK_NORMAL, CLR_DLG_OK_HOVER, CLR_DLG_OK_DISABLE );
	m_btnCreate.SetTextColors(CLR_DLG_OK_TEXT_NORMAL, CLR_DLG_OK_TEXT_HOVER, CLR_DLG_OK_TEXT_DISABLE );

	GetDlgItem(IDC_STATIC_TITLE)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_STATIC_NOSIGNER_BMPAREA)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_STATIC_NOSIGNER_TIP)->ShowWindow(SW_HIDE);
	
	CRect rcBmp;
	GetDlgItem(IDC_STATIC_NOSIGNER_BMPAREA)->GetWindowRect(&rcBmp);
	



	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	m_pNoSignerBmp = pSkinMgr->LoadNoSignIcon(rcBmp.Width(), rcBmp.Height());
	m_nSignerPDF = LoadLocalSignerPDFs();

	
	{
		CRect rc1, rc2;
		m_btn1.GetWindowRect(&rc1); ScreenToClient(&rc1);
		m_btn2.GetWindowRect(&rc2); ScreenToClient(&rc2);
		m_rcItemBase = rc1;
		m_nItemGap = rc2.top - rc1.bottom;
		if (m_nItemGap < 0) {
			m_nItemGap = 4;
		}
		m_btnCreate.GetWindowRect(&m_rcCreateBase);
		ScreenToClient(&m_rcCreateBase);
	}
	pSkinMgr->SetDlgOkCancelBtnsColor(&m_btnCreate, NULL);
	RelayoutSigns();
	return TRUE;
}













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

void CSignPane::OnPaint()
{
	CPaintDC dc(this); 

	CSkinMgr* pSkinMgr = CSkinMgr::Get();

	CRect rcClient;
	GetClientRect(rcClient);



	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(&dc, rcClient.Width(), rcClient.Height());
	memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);
	
	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	CSkinMgr::DrawRoundRect(g, rcClient, 10, 1, pSkinMgr->m_clrDlgBlockBorder, TRUE, pSkinMgr->m_clrDlgBg);

	







	
	CRect rcTitle;
	GetDlgItem(IDC_STATIC_TITLE)->GetWindowRect(&rcTitle);
	ScreenToClient(&rcTitle);
	RectF rf;
	rf.X = rcTitle.left;
	rf.Y = rcTitle.top;
	rf.Width = rcTitle.Width();
	rf.Height = rcTitle.Height();
	CString csTitle;
	GetDlgItem(IDC_STATIC_TITLE)->GetWindowText(csTitle);
	CSkinMgr::DrawText(g, csTitle, rf, FALSE, FALSE, TRUE, pSkinMgr->m_clrText61, pSkinMgr->m_csFontMain, 12 * 0.75f, FontStyleRegular);

	
	if (0 == m_nSignerPDF && !m_rcNote.IsRectEmpty()) {
		CRect rcCard(14, rcTitle.bottom + 10, rcClient.Width() - 14, m_rcNote.top - 10);
		if (rcCard.Height() > 40) {
			CSkinMgr::DrawRoundRect(g, rcCard, 8, 1, pSkinMgr->m_clrDlgEditBorderN,
				TRUE, Color(255, 255, 255));
			CString csTip;
			GetDlgItem(IDC_STATIC_NOSIGNER_TIP)->GetWindowText(csTip);
			if (!csTip.IsEmpty()) {
				RectF rfTip((REAL)rcCard.left + 12, (REAL)rcCard.top,
					(REAL)rcCard.Width() - 24, (REAL)rcCard.Height());
				CSkinMgr::DrawText(g, csTip, rfTip, TRUE, FALSE, FALSE,
					pSkinMgr->m_clrText129, pSkinMgr->m_csFontMain, 11 * 0.75f, FontStyleRegular);
			}
		}
	}

	
	if (!m_rcNote.IsRectEmpty()) {
		CString csNote = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_SIGN_PANE_TIP);
		if (csNote.IsEmpty()) {
			csNote = L"选择签名，在页面上点击放置位置。或点击[创建]设计新的签名。";
		}
		RectF rfNote;
		rfNote.X = (REAL)m_rcNote.left;
		rfNote.Y = (REAL)m_rcNote.top;
		rfNote.Width = (REAL)m_rcNote.Width();
		rfNote.Height = (REAL)m_rcNote.Height();
		CSkinMgr::DrawText(g, csNote, rfNote, FALSE, FALSE, FALSE,
			pSkinMgr->m_clrText129, pSkinMgr->m_csFontMain, 10.5f * 0.75f, FontStyleRegular);
	}



	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	pWinDC->Attach(memDC.GetSafeHdc());
	
	if (0 == m_nSignerPDF && m_pNoSignerBmp) {
		CRect rcBmp;
		GetDlgItem(IDC_STATIC_NOSIGNER_BMPAREA)->GetWindowRect(&rcBmp);
		ScreenToClient(&rcBmp);
		pWinDC->SetDIBits(m_pNoSignerBmp, rcBmp.left, rcBmp.top);
		















	}

	
	

	pWinDC->Release();

	














	
	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);

	memBmp.DeleteObject();
	memDC.DeleteDC();
}

BOOL CSignPane::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;

}
HBRUSH CSignPane::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
{
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	HBRUSH hbr = CDialogEx::OnCtlColor(pDC, pWnd, nCtlColor);
	UINT uID = pWnd->GetDlgCtrlID();
	CRect rcClient;
	pWnd->GetClientRect(rcClient);
	if (nCtlColor == CTLCOLOR_STATIC) {

		pDC->FillSolidRect(rcClient, pSkinMgr->m_clrDlgBg.ToCOLORREF());
		pDC->SetTextColor(pSkinMgr->m_clrText61.ToCOLORREF());
	}
	
	return (HBRUSH)::GetStockObject(WHITE_BRUSH);
}
void CSignPane::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);

}
void CSignPane::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	if (nChar == VK_ESCAPE) {
		if (GetCapture() == this)
			ReleaseCapture();
		this->ShowWindow(SW_HIDE);
		return;
	}

	CDialogEx::OnKeyDown(nChar, nRepCnt, nFlags);
}




void CSignPane::RelayoutSigns()
{
	CSignItem* items[5] = { &m_btn1,&m_btn2, &m_btn3,&m_btn4,&m_btn5 };
	int n = m_nSignerPDF;
	if (n < 0) n = 0;
	if (n > 5) n = 5;

	const int nCardH = 118;	
	CRect rcClient;
	GetClientRect(&rcClient);

	const int nItemH = 64;	
	int y = m_rcItemBase.top;
	for (int i = 0; i < 5; i++) {
		if (i < n) {
			items[i]->MoveWindow(m_rcItemBase.left, y, m_rcItemBase.Width(), nItemH);
			items[i]->ShowWindow(SW_SHOW);
			y += nItemH + m_nItemGap;
		}
		else {
			items[i]->ShowWindow(SW_HIDE);
		}
	}

	
	int nCreateTop = (n > 0) ? (y + m_nNoteH + 6) : (m_rcItemBase.top + nCardH + m_nNoteH + 14);
	m_btnCreate.MoveWindow(m_rcCreateBase.left, nCreateTop,
		m_rcCreateBase.Width(), m_rcCreateBase.Height());
	m_rcNote = CRect(12, nCreateTop - m_nNoteH, rcClient.Width() - 12, nCreateTop - 6);

	CRect rcW;
	GetWindowRect(&rcW);
	int nBottom = nCreateTop + m_rcCreateBase.Height() + 12;
	if (rcW.Height() != nBottom) {
		MoveWindow(rcW.left, rcW.top, rcW.Width(), nBottom);
	}
	Invalidate();
}

void CSignPane::OnShowWindow(BOOL bShow, UINT nStatus)
{
	CDialogEx::OnShowWindow(bShow, nStatus);


	if (bShow) {
	
	
	
	}
	else {
		if (GetCapture() == this) {
			ReleaseCapture();
		}
		m_bMouseEnter = FALSE;
	}

	
	
	m_nSignerPDF = LoadLocalSignerPDFs();
	RelayoutSigns();	

}

int CSignPane::LoadLocalSignerPDFs()
{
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

	CSignItem* sItems[5] = { &m_btn1,&m_btn2, &m_btn3,&m_btn4,&m_btn5 };
	CString csFolder = tchProfileFile;
	
	
	{
		CString csOld;
		csOld.Format(L"%s\\AmindPDF\\PlaceSign\\*.pdf", sAppDataPath);
		CFileFind finderOld;
		BOOL bOld = finderOld.FindFile(csOld);
		while (bOld) {
			bOld = finderOld.FindNextFile();
			if (finderOld.IsDots() || finderOld.IsDirectory()) {
				continue;
			}
			CString csDst = csFolder + L"\\" + finderOld.GetFileName();
			if (GetFileAttributes(csDst) == INVALID_FILE_ATTRIBUTES) {
				::MoveFile(finderOld.GetFilePath(), csDst);
			}
		}
	}
	
	CString csFind = csFolder;
	csFind += L"\\";
	csFind += L"*.pdf";

	CStringArray arrFiles;
	arrFiles.SetSize(5);
	int iFile = 0;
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
			CString csTitle = finder.GetFileTitle();
			if (csTitle.GetLength() == 1) {
				int i = _wtoi(csTitle);
				if (i - 1 >= 0 && i - 1 < 5) {
					arrFiles.SetAt(i - 1, csSign);
				}
			}
			++iFile;
			if (iFile >= 5) {
				break;
			}
		}
	}
	int nFiles = arrFiles.GetSize();
	for (int i = 0; i < nFiles; i++) {
		CString csSign = arrFiles.GetAt(i);
		if (!csSign.IsEmpty()) {
			sItems[i]->SetSignerPDF(csSign);
		}
		
	}
	return iFile;
}


void CSignPane::OnLButtonDown(UINT nFlags, CPoint point)
{
	CPoint pKeep = point;

	CRect rect;
	GetWindowRect(&rect);
	ClientToScreen(&point);
	if (!rect.PtInRect(point)) {
		
		if (GetCapture() == this)
			ReleaseCapture();
		this->ShowWindow(SW_HIDE);
		CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();
		CRect rcBtn;
		int nID = -1;
		nID = pMFrm->HiTestMainTools(point, rcBtn);
		if (nID == m_uToolBtnID) {

		}
		return;
	}
	CDialogEx::OnLButtonDown(nFlags, pKeep);
}

void CSignPane::OnRButtonDown(UINT nFlags, CPoint point)
{
	CRect rcWindow;
	GetWindowRect(&rcWindow);
	ClientToScreen(&point);
	if (!rcWindow.PtInRect(point))
	{
		if (GetCapture() == this)
			ReleaseCapture();
		this->ShowWindow(SW_HIDE);
		return;
	}

	CDialogEx::OnRButtonDown(nFlags, point);
}
BOOL CSignPane::PtInMainTools(const CPoint& point)
{
	CPoint pt = point;
	ClientToScreen(&pt);
	CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();
	if (pMFrm) {
		CRect rcBtn;
		int uID = pMFrm->HiTestMainTools(pt, rcBtn);
		if (-1 != uID && uID != m_uToolBtnID) {
			return TRUE;
		}
	}
	return FALSE;
}
BOOL CSignPane::PtInBtns(const CPoint& point)
{
	UINT uIDs[6] = { IDC_BUTTON_SIGNER1, IDC_BUTTON_SIGNER2,IDC_BUTTON_SIGNER3,
		IDC_BUTTON_SIGNER4, IDC_BUTTON_SIGNER5, IDC_BUTTON_CREATE};
	CPoint pt = point;
	ClientToScreen(&pt);
	for (int i = 0; i < 6; i++) {
		CRect rc;
		GetDlgItem(uIDs[i])->GetWindowRect(&rc);
		if (rc.PtInRect(pt)) {
			return TRUE;
		}
	}
	return FALSE;
}

void CSignPane::OnMouseMove(UINT nFlags, CPoint point)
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



	if (PtInMainTools(point)) {
		this->ShowWindow(SW_HIDE);
		if (GetCapture() == this) {
			ReleaseCapture();
			
			
		}
	}
	if (PtInBtns(point)) {
		if (GetCapture() == this) {
			ReleaseCapture();
			
			
		}
	}

	CRect rcThis;
	GetWindowRect(&rcThis);
	rcThis.DeflateRect(6, 6);
	CPoint ptCur = point;
	ClientToScreen(&ptCur);
	if (rcThis.PtInRect(ptCur)) {
		m_bMouseEnter = TRUE;
	}
	else {
		if (m_bMouseEnter) {
			if (GetCapture() == this)
				ReleaseCapture();
			this->ShowWindow(SW_HIDE);
			m_bMouseEnter = FALSE;
		}
	}
	CDialogEx::OnMouseMove(nFlags, point);
}
LRESULT CSignPane::OnMouseLeave(WPARAM wParam, LPARAM lParam)
{
	m_uStatus &= (~CBS_OVER);
	m_uStatus &= (~CBS_TRACKING);
	
	m_bMouseEnter = FALSE;
	return 0;
}
LRESULT CSignPane::OnMouseHover(WPARAM wParam, LPARAM lParam)
{
	m_uStatus |= CBS_OVER;
	

	return 0;
}
BOOL CSignPane::DestroyWindow()
{
	
	if (GetCapture() == this)
		ReleaseCapture();

	if (m_fontClrTitle.GetSafeHandle())
		m_fontClrTitle.DeleteObject();






	if (m_pNoSignerBmp) {
		m_pNoSignerBmp->Release();
		m_pNoSignerBmp = NULL;
	}
	return CDialogEx::DestroyWindow();
}

void CSignPane::OnBnClickedBtnItem1()
{
	CString csCreateSign = m_btn1.GetSignerPDF();
	if (!csCreateSign.IsEmpty()) {
		LoadLocalSignerPDFs();
		theApp.DoSelSignChanged(csCreateSign);
	}
	if (this == this->GetCapture()) {
		ReleaseCapture();
	}
	this->ShowWindow(SW_HIDE);
}
void CSignPane::OnBnClickedBtnItem2()
{
	CString csCreateSign = m_btn2.GetSignerPDF();
	if (!csCreateSign.IsEmpty()) {
		LoadLocalSignerPDFs();
		theApp.DoSelSignChanged(csCreateSign);
	}
	if (this == this->GetCapture()) {
		ReleaseCapture();
	}
	this->ShowWindow(SW_HIDE);
}
void CSignPane::OnBnClickedBtnItem3()
{
	CString csCreateSign = m_btn3.GetSignerPDF();
	if (!csCreateSign.IsEmpty()) {
		LoadLocalSignerPDFs();
		theApp.DoSelSignChanged(csCreateSign);
	}
	if (this == this->GetCapture()) {
		ReleaseCapture();
	}
	this->ShowWindow(SW_HIDE);
}
void CSignPane::OnBnClickedBtnItem4()
{
	CString csCreateSign = m_btn4.GetSignerPDF();
	if (!csCreateSign.IsEmpty()) {
		LoadLocalSignerPDFs();
		theApp.DoSelSignChanged(csCreateSign);
	}
	if (this == this->GetCapture()) {
		ReleaseCapture();
	}
	this->ShowWindow(SW_HIDE);
}
void CSignPane::OnBnClickedBtnItem5()
{
	CString csCreateSign = m_btn5.GetSignerPDF();
	if (!csCreateSign.IsEmpty()) {
		LoadLocalSignerPDFs();
		theApp.DoSelSignChanged(csCreateSign);
	}
	if (this == this->GetCapture()) {
		ReleaseCapture();
	}
	this->ShowWindow(SW_HIDE);
}




void CSignPane::OnOK()
{
	CDialogEx::OnOK();
}

void CSignPane::OnCancel()
{
	CDialogEx::OnCancel();
}


void CSignPane::OnBnClickedButtonCreate()
{
	CPlaceSignDlg dlg;
	if (IDOK == dlg.DoModal()) {
		CString csCreateSign = dlg.m_csCurSign;
		if (!csCreateSign.IsEmpty()) {
			LoadLocalSignerPDFs();
			theApp.DoSelSignChanged(csCreateSign);

		}
	}
}




CPlaceSignContextPane::CPlaceSignContextPane(CWnd* pParent)
	:CDialogEx(IDD, pParent)
{
	m_pBackGround = NULL;
	m_pSignObj = NULL;
	m_pPageView = NULL;
	m_pPlaceSignTool = NULL;
}

CPlaceSignContextPane::~CPlaceSignContextPane()
{
	if (m_fontClrTitle.GetSafeHandle())
		m_fontClrTitle.DeleteObject();
}
void CPlaceSignContextPane::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	
	DDX_Control(pDX, IDC_BTN_COPY, m_btnCopy);
	DDX_Control(pDX, IDC_BTN_DELETE, m_btnDel);
	
}

BEGIN_MESSAGE_MAP(CPlaceSignContextPane, CDialogEx)
	
	ON_WM_PAINT()
	ON_WM_KEYDOWN()
	ON_WM_LBUTTONDOWN()
	ON_WM_RBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_WM_ERASEBKGND()
	ON_WM_SIZE()
	ON_WM_CTLCOLOR()

	

	ON_BN_CLICKED(IDC_BTN_COPY, &CPlaceSignContextPane::OnBnClickedBtnCopy)
	ON_BN_CLICKED(IDC_BTN_DELETE, &CPlaceSignContextPane::OnBnClickedBtnDelete)
	ON_WM_SHOWWINDOW()
	ON_WM_CANCELMODE()
END_MESSAGE_MAP()













BOOL CPlaceSignContextPane::OnInitDialog()
{
	theApp.EnableWindowRoundedCorners(GetSafeHwnd(), DWMWCP_ROUNDSMALL_A);
	CDialogEx::OnInitDialog();
	m_fontClrTitle.CreateFont(15, 0, 0, 0, FW_NORMAL, FALSE, FALSE, 0,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, FONT_MAIN_USED);



	



	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	pSkinMgr->LoadSignPaneIcons(m_lsIcons);
	CAmdEdt_ImgBtn* btns[] = { &m_btnCopy, &m_btnDel};
	int nBtns = sizeof(btns) / sizeof(CAmdEdt_ImgBtn*);
	ASSERT(nBtns == m_lsIcons.GetSize());
	for (int i = 0; i < nBtns; i++) {
		btns[i]->SetBgClr(pSkinMgr->m_clrEditPaneBtnBg.ToCOLORREF());
		btns[i]->SetColors(pSkinMgr->m_clrEditPaneBtnBg.ToCOLORREF(), RGB(216, 216, 216), RGB(192, 192, 192));
		btns[i]->SetImgs(m_lsIcons[i], NULL, NULL);
	}


	EnableToolTips(TRUE);
	m_TipCtrl.Create(this);
	m_TipCtrl.Activate(TRUE);
	m_TipCtrl.SetTipTextColor(RGB(0, 0, 255));
	CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_ANNOT_CONTEXT_PANE_COPY);
	m_TipCtrl.AddTool(GetDlgItem(IDC_BTN_COPY), csTip);
	csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_ANNOT_CONTEXT_PANE_DELETE);
	m_TipCtrl.AddTool(GetDlgItem(IDC_BTN_DELETE), csTip);
	



	return TRUE;
}


































void CPlaceSignContextPane::OnPaint()
{
	CPaintDC dc(this); 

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
	memDC.FillSolidRect(rcClient.left, rcClient.top, rcClient.Width(), rcClient.Height(), RGB(247, 247, 247));
	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);

	
	


	
	



	





	
	







	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);

	memBmp.DeleteObject();
	memDC.DeleteDC();
}

BOOL CPlaceSignContextPane::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;

}
HBRUSH CPlaceSignContextPane::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialogEx::OnCtlColor(pDC, pWnd, nCtlColor);
	UINT uID = pWnd->GetDlgCtrlID();
	CRect rcClient;
	pWnd->GetClientRect(rcClient);
	if (nCtlColor == CTLCOLOR_STATIC) {

		pDC->FillSolidRect(rcClient, RGB(255, 255, 255));
		pDC->SetTextColor(RGB(0, 0, 0));
	}

	return (HBRUSH)::GetStockObject(WHITE_BRUSH);
}
void CPlaceSignContextPane::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);

}
void CPlaceSignContextPane::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	if (nChar == VK_ESCAPE) {
		if (GetCapture() == this)
			ReleaseCapture();
		this->ShowWindow(SW_HIDE);
		return;
	}
	else {
		if (m_pSignObj) {
		}
	}

	CDialogEx::OnKeyDown(nChar, nRepCnt, nFlags);
}

BOOL CPlaceSignContextPane::PreTranslateMessage(MSG* pMsg)
{
	if (WM_SYSKEYDOWN == pMsg->message && pMsg->wParam == VK_MENU) {
		return TRUE;
	}
	





	if (pMsg->message == WM_LBUTTONDOWN ||
		pMsg->message == WM_LBUTTONUP ||
		pMsg->message == WM_MOUSEMOVE) {
		if (m_TipCtrl.GetSafeHwnd()) {
			m_TipCtrl.RelayEvent(pMsg);
		}
	}
	return CDialogEx::PreTranslateMessage(pMsg);
}


void CPlaceSignContextPane::OnLButtonDown(UINT nFlags, CPoint point)
{
	CRect rect;
	GetWindowRect(&rect);
	ClientToScreen(&point);
	CPoint pt = point;
	if (!rect.PtInRect(point)) {
		
	
		{
		
			if (m_pPageView) {
				CPoint pt = point;
				m_pPageView->GetContainView()->View_ScreenToClient(pt);
				m_pPageView->GetContainView()->GetWnd()->SendMessage(WM_LBUTTONDOWN, MK_LBUTTON, MAKELPARAM(pt.x, pt.y));
			}
		}

		this->ShowWindow(SW_HIDE);

		return;
	}
	CDialogEx::OnLButtonDown(nFlags, point);
}

void CPlaceSignContextPane::OnRButtonDown(UINT nFlags, CPoint point)
{
	CRect rcWindow;
	GetWindowRect(&rcWindow);
	ClientToScreen(&point);
	if (!rcWindow.PtInRect(point))
	{
		
		
		this->ShowWindow(SW_HIDE);
		return;
	}

	CDialogEx::OnRButtonDown(nFlags, point);
}

BOOL CPlaceSignContextPane::PtInBtns(const CPoint& point)
{
	UINT uIDs[2] = { IDC_BTN_COPY, IDC_BTN_DELETE};
	CPoint pt = point;
	ClientToScreen(&pt);
	for (int i = 0; i < 2; i++) {
		CRect rc;
		GetDlgItem(uIDs[i])->GetWindowRect(&rc);
		if (rc.PtInRect(pt)) {
			return TRUE;
		}
	}
	return FALSE;
}

void CPlaceSignContextPane::OnMouseMove(UINT nFlags, CPoint point)
{

	
	
	
	
	
	
	
	
	
	

	CDialogEx::OnMouseMove(nFlags, point);
}

BOOL CPlaceSignContextPane::DestroyWindow()
{
	



	if (m_fontClrTitle.GetSafeHandle())
		m_fontClrTitle.DeleteObject();





	int n = m_lsIcons.GetSize();
	for (int i = 0; i < n; i++) {
		IPDF_DIBitmap* p = m_lsIcons[i];
		if (p) {
			p->Release();
		}
	}
	m_lsIcons.RemoveAll();

	return CDialogEx::DestroyWindow();
}

void CPlaceSignContextPane::OnBnClickedBtnCopy()
{


	this->ShowWindow(SW_HIDE);
	
}
void CPlaceSignContextPane::OnBnClickedBtnDelete()
{


	this->ShowWindow(SW_HIDE);
	if (m_pPlaceSignTool) {
		m_pPlaceSignTool->DeleteSelObj(m_pPageView);
	}
	
}

void CPlaceSignContextPane::OnCancelMode()
{
	if (GetCapture() == this) {
		ReleaseCapture();
	}
	this->ShowWindow(SW_HIDE);
}
void CPlaceSignContextPane::OnShowWindow(BOOL bShow, UINT nStatus)
{
	CDialogEx::OnShowWindow(bShow, nStatus);


	











}
