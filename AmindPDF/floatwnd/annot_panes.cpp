#include "pch.h"
#include "../MainFrm.h"
#include "annot_panes.h"
#include "../sign/sign_place_tool.h"
#include "../resource.h"
#include "../titlebar/mainfrm_titlebtns.h"
#include "../toolpane/maintoolpane.h"
#include "../toolpane/maintoolpane_btns.h"

#include "../Amd_Language.h"
#include "../Utilities.h"
#ifndef SHARED_HANDLERS
#include "../AmindPDF.h"
#endif
#include "../internalSDK/iAmdEdt_Handlers.h"
#include "../annots/module_annots.h"
#include "../rightpanel/colorpanel.h"
#include "../ui_style.h"
#include "../SkinMgr/SkinMgr.h"


static void _DrawRoundRectange(Gdiplus::Graphics& g, float x, float y, float Width, 
	float Height, float arcSize, Color lineColor, float lineWidth, BOOL bDash, BOOL fillPath, Color fillColor)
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



CAnnotColorPane::CAnnotColorPane(CWnd* pParent)
	:CDialogEx(IDD, pParent)
{
	m_pBackGround = NULL;
	m_Color = RGB(255, 234, 41);
	m_uToolBtnID = -1;
	m_pAnnot = NULL;
	m_pPageView = NULL;
	m_nAnnotType = ANNOT_TYPE_UNKNOW;
	m_uStatus = 0;
	m_bMouseEnter = FALSE;
	
	m_iHoveringBtn = -1;
	m_iPressedBtn = -1;
	m_hParent = pParent->GetSafeHwnd();
	m_bShowChildWnd = FALSE;
	m_pCheckIcon = NULL;

}

CAnnotColorPane::~CAnnotColorPane()
{
	if (m_fontClrTitle.GetSafeHandle())
		m_fontClrTitle.DeleteObject();
}


void CAnnotColorPane::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	
	







	
}

BEGIN_MESSAGE_MAP(CAnnotColorPane, CDialogEx)
	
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
	
	ON_STN_CLICKED(IDC_STATIC_ICON, &CAnnotColorPane::OnStnClickedStaticIcon)
	ON_BN_CLICKED(IDC_BTN_COLOR1, &CAnnotColorPane::OnBnClickedBtnColor1)
	ON_BN_CLICKED(IDC_BTN_COLOR2, &CAnnotColorPane::OnBnClickedBtnColor2)
	ON_BN_CLICKED(IDC_BTN_COLOR3, &CAnnotColorPane::OnBnClickedBtnColor3)
	ON_BN_CLICKED(IDC_BTN_COLOR4, &CAnnotColorPane::OnBnClickedBtnColor4)
	ON_BN_CLICKED(IDC_BTN_COLOR5, &CAnnotColorPane::OnBnClickedBtnColor5)
	ON_BN_CLICKED(IDC_BTN_CUSTOMIZECOLOR, &CAnnotColorPane::OnBnClickedBtnCustomizecolor)
	ON_WM_SHOWWINDOW()
	ON_WM_CANCELMODE()
	ON_WM_ACTIVATE()
	ON_MESSAGE(WM_AMD_THEME_CHANGED, &CAnnotColorPane::OnThemeChanged)
END_MESSAGE_MAP()
void CAnnotColorPane::OnCancelMode()
{
	if (m_bShowChildWnd) {
		return;
	}

	if (GetCapture() == this) {
		ReleaseCapture();
		
	}
	
	this->ShowWindow(SW_HIDE);
}
void CAnnotColorPane::OnActivate(UINT nState, CWnd* pWndOther, BOOL bMinimized)
{
	CDialogEx::OnActivate(nState, pWndOther, bMinimized);
	if (m_bShowChildWnd) {
		return;
	}
	if (nState == WA_INACTIVE) {
		if (GetCapture() == this) {
			ReleaseCapture();
		}
		this->ShowWindow(SW_HIDE);
	}
}
void CAnnotColorPane::BuildBackground()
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
BOOL CAnnotColorPane::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	
	theApp.EnableWindowRoundedCorners(GetSafeHwnd(), DWMWCP_ROUND_A);
	SetWindowPos(NULL, 0, 0, 0, 0,
		SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
	m_fontClrTitle.CreateFont(15, 0, 0, 0, FW_NORMAL, FALSE, FALSE, 0,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, FONT_MAIN_USED);

	


	







	m_clrs[0] = Color(255, 79, 162, 248);
	m_clrs[1] = Color(255, 33, 209, 31);
	m_clrs[2] = Color(255, 152, 55, 255);
	m_clrs[3] = Color(255, 255, 238, 54);
	m_clrs[4] = Color(255, 255, 165, 0);
	m_clrs[5] = Color(255, 255, 38, 1);
	UINT uIDs[] = { IDC_BTN_COLOR1,IDC_BTN_COLOR2, IDC_BTN_COLOR3,
		IDC_BTN_COLOR4, IDC_BTN_COLOR5, IDC_BTN_COLOR6, IDC_BTN_CUSTOMIZECOLOR };
	int nBtns = sizeof(uIDs) / sizeof(UINT);
	m_lsBtns.SetSize(nBtns);
	for (int i = 0; i < nBtns; i++) {
		CRect rcBtn;
		GetDlgItem(uIDs[i])->GetWindowRect(&rcBtn);
		ScreenToClient(&rcBtn);
		GetDlgItem(uIDs[i])->ShowWindow(SW_HIDE);
		CRect* p = new CRect(rcBtn);
		m_lsBtns.SetAt(i, p);
	}
	
	GetDlgItem(IDC_BTN_CURCOLOR)->GetWindowRect(&m_rcCurClr);
	ScreenToClient(&m_rcCurClr);
	GetDlgItem(IDC_BTN_CURCOLOR)->ShowWindow(SW_HIDE);

	m_pCheckIcon = CSkinMgr::Get()->LoadAnnotClrPaneCheckedIcon(16, 12);
	

	GetDlgItem(IDC_STATIC_COLOR_TITLE)->ShowWindow(SW_HIDE);

		GetDlgItem(IDC_STATIC_ICON)->ShowWindow(SW_HIDE);

	return TRUE;
}

void CAnnotColorPane::DrawBackground(CDC* pCmpDC, CDC* pDC, const CRect& rcDest, int xSrc, int ySrc)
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
static void _DrawColorBtn(Gdiplus::Graphics& g, const CRect& rcBtn, Color clr, BOOL bHov, Color clrHovBorder, BOOL bChecked) {
	if (bHov) {
		CRect rcBorder = rcBtn;
		rcBorder.InflateRect(2, 2);
		CSkinMgr::DrawRoundRect(g, rcBorder, 8, 4, clrHovBorder, FALSE, clrHovBorder);
	}
	CSkinMgr::DrawRoundRect(g, rcBtn, 8, 1, clr, TRUE, clr);
}
void CAnnotColorPane::OnPaint()
{
	CPaintDC dc(this); 

	CRect rcClient;
	GetClientRect(rcClient);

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
	pSkinMgr->FilleRect(g, rcClient, pSkinMgr->m_clrFloatPaneBg);

	
	
	

	CRect rcBorder = rcClient;
	rcBorder.DeflateRect(1, 1, 1, 1);

	CSkinMgr::DrawRoundRect(g, rcBorder, 8, 1,
		pSkinMgr->m_clrFloatPaneBorder, TRUE, pSkinMgr->m_clrAnnotToolBtnQuickPaneBg);

	CRgn rgn;
	rgn.CreateRoundRectRgn(rcBorder.left, rcBorder.top, rcBorder.right, rcBorder.bottom, 8, 8);
	CBrush br;
	br.CreateSolidBrush(pSkinMgr->m_clrAnnotToolBtnQuickPaneBg.ToCOLORREF());
	memDC.FillRgn(&rgn, &br);
	br.DeleteObject();
	rgn.DeleteObject();

	
	CRect rcTitle;
	GetDlgItem(IDC_STATIC_COLOR_TITLE)->GetWindowRect(&rcTitle);
	ScreenToClient(&rcTitle);
	RectF rf;
	rf.X = rcTitle.left;
	rf.Y = rcTitle.top;
	rf.Width = rcTitle.Width();
	rf.Height = rcTitle.Height();
	CString csTitle;
	GetDlgItem(IDC_STATIC_COLOR_TITLE)->GetWindowText(csTitle);
	CSkinMgr::DrawText(g, csTitle, rf, FALSE, FALSE, TRUE, pSkinMgr->m_clrText61, pSkinMgr->m_csFontMain, 12 * 0.75f, FontStyleRegular);

	
	if (m_Color == (DWORD)-1) {
		CBrush* pOldBr = (CBrush*)memDC.SelectStockObject(NULL_BRUSH);
		CPen pen;
		pen.CreatePen(PS_SOLID, 1, pSkinMgr->m_clrDlgSep.ToCOLORREF());
		CPen* pOldPen = memDC.SelectObject(&pen);
		memDC.RoundRect(&m_rcCurClr, CPoint(6, 6));
		CRect rcInner = m_rcCurClr;
		rcInner.DeflateRect(6, 6);
		GraphicsPath line;
		line.AddLine(rcInner.left, rcInner.bottom, rcInner.right, rcInner.top);
		Pen pen2(Color(255, 205, 0, 0), 2);
		g.DrawPath(&pen2, &line);

		memDC.SelectObject(pOldPen);
		memDC.SelectObject(pOldBr);

	}
	else {
		Color clrCur;
		clrCur.SetFromCOLORREF(m_Color);
		_DrawColorBtn(g, m_rcCurClr, clrCur, 0, clrCur, 0);
		if (m_pCheckIcon) {
			int left = m_rcCurClr.left + (m_rcCurClr.Width() - m_pCheckIcon->GetWidth()) / 2;
			int top = m_rcCurClr.top + (m_rcCurClr.Height() - m_pCheckIcon->GetHeight()) / 2;
			pWinDC->SetDIBits(m_pCheckIcon, left, top);
		}
	}
	
	
	int x = m_rcCurClr.right + ((m_lsBtns[0]->left) - m_rcCurClr.right)/2;
	int y = m_rcCurClr.top;
	int y2 = m_rcCurClr.bottom;
	Gdiplus::Pen pen(Color(105, 198, 198, 198),1);
	pen.SetStartCap(Gdiplus::LineCapRound); 
	pen.SetEndCap(Gdiplus::LineCapRound);   
	g.DrawLine(&pen, x, y, x, y2);

	
	int nBtns = m_lsBtns.GetSize()-1;
	for (int i = 0; i < nBtns; i++) {
		_DrawColorBtn(g, *m_lsBtns.GetAt(i), m_clrs[i], m_iHoveringBtn == i, pSkinMgr->m_clrAnnotContextPaneBtnHovering, FALSE);
		
	}
	
	x = (m_lsBtns[5]->right) + ((m_lsBtns[6]->left) - m_lsBtns[5]->right) / 2;
	y = m_lsBtns[5]->top;
	y2 = m_lsBtns[5]->bottom;
	g.DrawLine(&pen, x, y, x, y2);

	
	{
		
		
		int nBtns = m_lsBtns.GetSize();
		CRect rcNew = *(m_lsBtns[nBtns - 1]);
		LinearGradientBrush linGrBrush1(
			Point(rcNew.left, rcNew.top),
			Point(rcNew.left + rcNew.Width() / 2, rcNew.top + rcNew.Height() / 2),
			Color(255, 71, 230, 109),
			Color(255, 194, 215, 42));

		
		LinearGradientBrush linGrBrush2(
			Point(rcNew.left, rcNew.top + rcNew.Height() / 2 + 1),
			Point(rcNew.left + rcNew.Width() / 2, rcNew.bottom - 1),
			Color(255, 194, 215, 42),
			Color(255, 255, 141, 78));
		LinearGradientBrush linGrBrush3(
			Point(rcNew.left + rcNew.Width() / 2, rcNew.top),
			Point(rcNew.right, rcNew.top + rcNew.Height() / 2),
			Color(255, 55, 193, 211),
			Color(255, 181, 124, 228));
		LinearGradientBrush linGrBrush4(
			Point(rcNew.left + rcNew.Width() / 2, rcNew.top + rcNew.Height() / 2),
			Point(rcNew.right, rcNew.bottom - 1),
			Color(255, 181, 124, 228),
			Color(255, 254, 113, 178));

		
	
		CRect rc(rcNew.left, rcNew.top, rcNew.left + rcNew.Width() / 2, rcNew.top + rcNew.Height() / 2);
		
		RectF rf;
		rf.X = rc.left;
		rf.Y = rc.top;
		rf.Width = rc.Width();
		rf.Height = rc.Height();
		g.FillRectangle(&linGrBrush1, rf);
	
		rc = CRect(rcNew.left, rcNew.top + rcNew.Height() / 2, rcNew.left + rcNew.Width() / 2, rcNew.bottom - 1);
		rf.X = rc.left;
		rf.Y = rc.top;
		rf.Width = rc.Width();
		rf.Height = rc.Height();
		g.FillRectangle(&linGrBrush2, rf);
	
		rc = CRect(rcNew.left + rcNew.Width() / 2, rcNew.top, rcNew.right - 1, rcNew.top + rcNew.Height() / 2);
		rf.X = rc.left;
		rf.Y = rc.top;
		rf.Width = rc.Width();
		rf.Height = rc.Height();
		g.FillRectangle(&linGrBrush3, rf);
	
		rc = CRect(rcNew.left + rcNew.Width() / 2, rcNew.top + rcNew.Height() / 2, rcNew.right - 1, rcNew.bottom - 1);
		rf.X = rc.left;
		rf.Y = rc.top;
		rf.Width = rc.Width();
		rf.Height = rc.Height();
		g.FillRectangle(&linGrBrush4, rf);
		rcNew.InflateRect(1, 1);
		CSkinMgr::DrawRoundRect(g, rcNew, 8, 1,
			Color(255, 255, 255, 255), FALSE, Color(255, 255, 255, 255));
		if (m_iHoveringBtn == (nBtns - 1)) {
			rcNew.InflateRect(1, 1);
			CSkinMgr::DrawRoundRect(g, rcNew, 8, 4,
				pSkinMgr->m_clrAnnotContextPaneBtnHovering, FALSE, pSkinMgr->m_clrAnnotContextPaneBtnHovering);
		}
	}


	
	










































































	
	
	
	pWinDC->Release();

	














	dc.FillSolidRect(rcClient.left, rcClient.top, rcClient.Width(), rcClient.Height(), RGB(255, 255, 255));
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

BOOL CAnnotColorPane::OnEraseBkgnd(CDC* pDC)
{
	CRect rc;
	GetClientRect(&rc);
	pDC->FillSolidRect(&rc, CSkinMgr::Get()->m_clrFloatPaneBg.ToCOLORREF());
	return TRUE;
}
HBRUSH CAnnotColorPane::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
{
	if (nCtlColor == CTLCOLOR_DLG) {
		pDC->SetBkColor(CSkinMgr::Get()->m_clrFloatPaneBg.ToCOLORREF());
		return _PaneBgBrush();
	}
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	HBRUSH hbr = CDialogEx::OnCtlColor(pDC, pWnd, nCtlColor);
	UINT uID = pWnd->GetDlgCtrlID();
	CRect rcClient;
	pWnd->GetClientRect(rcClient);
	if (nCtlColor == CTLCOLOR_STATIC) {

		pDC->FillSolidRect(rcClient, pSkinMgr->m_clrAnnotContextPaneBg.ToCOLORREF());
		pDC->SetTextColor(pSkinMgr->m_clrText61.ToCOLORREF());
	}

	return (HBRUSH)::GetStockObject(WHITE_BRUSH);
}
void CAnnotColorPane::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);
	
}
void CAnnotColorPane::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	if (nChar == VK_ESCAPE) {
		if (GetCapture() == this)
			ReleaseCapture();
		this->ShowWindow(SW_HIDE);
		return;
	}

	CDialogEx::OnKeyDown(nChar, nRepCnt, nFlags);
}

BOOL CAnnotColorPane::PreTranslateMessage(MSG* pMsg)
{
	if (WM_SYSKEYDOWN == pMsg->message && pMsg->wParam == VK_MENU) {
		return TRUE;
	}
	

	if (WM_KEYDOWN == pMsg->message || WM_CHAR == pMsg->message)
	{
		








		pMsg->hwnd = m_hParent;
		return FALSE;
	}
	return CDialogEx::PreTranslateMessage(pMsg);
}
void CAnnotColorPane::OnShowWindow(BOOL bShow, UINT nStatus)
{
	CDialogEx::OnShowWindow(bShow, nStatus);

	BuildBackground();
	if (bShow) {
		if (GetCapture() != this) {
		
		}
	}
	else {
		if (GetCapture() == this) {
			ReleaseCapture();
		}
		m_bMouseEnter = FALSE;
	}
	if (bShow) {
		if (NULL == m_pAnnot) {
			CAmdEdt_AnnotSetting* pSetting = CAmdEdt_AnnotsModule::GetSettingMgr()->GetSetting(m_nAnnotType);
			if (pSetting) {
				
				SetColor(pSetting->m_clrBorder);
			}
		}
		else {
			unsigned int c = (unsigned int)-1;
			m_pAnnot->GetColor(c);
			m_Color = c;
			SetColor(m_Color);
			
		}
	}
}


void CAnnotColorPane::OnLButtonDown(UINT nFlags, CPoint point)
{
	m_iPressedBtn = -1;
	CPoint pKeep = point;
	
	int nBtns = m_lsBtns.GetSize();
	for (int i = 0; i < nBtns; i++) {
		CRect rcBtn = *m_lsBtns[i];
		if (m_lsBtns[i]->PtInRect(point)) {
			m_iPressedBtn = i;
			break;
		}
	}
	if (m_iPressedBtn >= 0) {
		Invalidate();
	}
	CDialogEx::OnLButtonDown(nFlags, pKeep);
}

void CAnnotColorPane::OnLButtonUp(UINT nFlags, CPoint point)
{
	CPoint pKeep = point;
	int iBtn = -1;
	int nBtns = m_lsBtns.GetSize();
	for (int i = 0; i < nBtns; i++) {
		CRect rcBtn = *m_lsBtns[i];
		if (m_lsBtns[i]->PtInRect(point)) {
			iBtn = i;
			break;
		}
	}
	if (iBtn >= 0) {
		if (m_iPressedBtn == iBtn) {
			m_iPressedBtn = -1;
			DoBtnEvent(iBtn);
		}
	}
	else {
		if (m_iPressedBtn >= 0) {
			m_iPressedBtn = -1;
			m_iHoveringBtn = -1;
			Invalidate();
		}
	}

	CDialogEx::OnLButtonUp(nFlags, pKeep);
}
void CAnnotColorPane::DoBtnEvent(int iBtn)
{
	switch (iBtn)
	{
	case 0:
		OnBnClickedBtnColor1();
		break;
	case 1:
		OnBnClickedBtnColor2();
		break;
	case 2:
		OnBnClickedBtnColor3();
		break;
	case 3:
		OnBnClickedBtnColor4();
		break;
	case 4:
		OnBnClickedBtnColor5();
		break;
	case 5:
		OnBnClickedBtnColor6();
		break;
	case 6:
		OnBnClickedBtnCustomizecolor();
		break;
	default:
		break;
	}
}
void CAnnotColorPane::OnRButtonDown(UINT nFlags, CPoint point)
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
BOOL CAnnotColorPane::PtInMainTools(const CPoint& point)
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
BOOL CAnnotColorPane::PtInBtns(const CPoint& point)
{
	return FALSE;
}

void CAnnotColorPane::OnMouseMove(UINT nFlags, CPoint point)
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
	
	
	
	
















	int iOld = m_iHoveringBtn;
	int iHov = -1;
	int nBtns = m_lsBtns.GetSize();
	for (int i = 0; i < nBtns; i++) {
		if (m_lsBtns[i]->PtInRect(point)) {
			iHov = i;
			break;
		}
	}
	m_iHoveringBtn = iHov;
	if (iOld != iHov || (iHov == -1 && iOld != -1)) {
		Invalidate();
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
			ShowWindow(SW_HIDE);
			m_bMouseEnter = FALSE;
		}
	}
	CDialogEx::OnMouseMove(nFlags, point);
}
LRESULT CAnnotColorPane::OnMouseLeave(WPARAM wParam, LPARAM lParam)
{
	m_uStatus &= (~CBS_OVER);
	m_uStatus &= (~CBS_TRACKING);

	m_bMouseEnter = FALSE;
	return 0;
}
LRESULT CAnnotColorPane::OnMouseHover(WPARAM wParam, LPARAM lParam)
{
	m_uStatus |= CBS_OVER;

	
	return 0;
}
BOOL CAnnotColorPane::DestroyWindow()
{
	


	int nBtns = m_lsBtns.GetSize();
	for (int i = 0; i < nBtns; i++) {
		CRect* p = m_lsBtns.GetAt(i);
		if (p) {
			delete p;
		}
	}
	m_lsBtns.RemoveAll();

	if (m_fontClrTitle.GetSafeHandle())
		m_fontClrTitle.DeleteObject();
	
	if (m_pBackGround) {
		m_pBackGround->DeleteObject();
		delete m_pBackGround;
	}
	if (m_pCheckIcon) {
		m_pCheckIcon->Release();
		m_pCheckIcon = NULL;
	}
	return CDialogEx::DestroyWindow();
}


void CAnnotColorPane::OnOK()
{
	CDialogEx::OnOK();
}

void CAnnotColorPane::OnCancel()
{
	CDialogEx::OnCancel();
}


void CAnnotColorPane::OnStnClickedStaticIcon()
{
	
}

void CAnnotColorPane::CheckClrBtn(UINT uID)
{
	UINT uIDs[5] = { IDC_BTN_COLOR1, IDC_BTN_COLOR2, IDC_BTN_COLOR3, IDC_BTN_COLOR4, IDC_BTN_COLOR5};
	for (int i = 0; i < 5; i++) {
		CAmdEdt_AnnotPaneColorButton* pBtn = (CAmdEdt_AnnotPaneColorButton*)GetDlgItem(uIDs[i]);
		if (pBtn) {
			pBtn->SetCheck(uID == uIDs[i]);
		}
	}
}
void CAnnotColorPane::SetColor(COLORREF clr)
{
	m_Color = clr;

	Invalidate();
}
BOOL CAnnotColorPane::IsFillOnly()
{
	int nAnnotType = m_nAnnotType;
	if (m_pAnnot) {
		nAnnotType = m_pAnnot->GetType();
	}
	switch (nAnnotType) {
	case ANNOT_TYPE_LINE:
	case ANNOT_TYPE_SQUARE:
	case ANNOT_TYPE_CIRCLE:
	case ANNOT_TYPE_POLYGON:
	case ANNOT_TYPE_POLYLINE:
	case ANNOT_TYPE_INK:
		return FALSE;
		break;
	default:
		break;
	}
	return TRUE;
}
void CAnnotColorPane::SetAnnotClr()
{
	BOOL bFillClr = IsFillOnly();
	int nAnnotType = m_nAnnotType;
	if (m_pAnnot) {
		nAnnotType = m_pAnnot->GetType();
		iAmdEdt_AnnotHandler* pHandler = theApp.GetAnnotHandlerByAnnotType(nAnnotType);
		if (pHandler) {
			bFillClr ? pHandler->SetAnnotFillColor(m_pPageView, m_pAnnot, m_Color)
				:
				pHandler->SetAnnotBorderColor(m_pPageView, m_pAnnot, m_Color);

			DWORD dwFlag = m_pPageView->GetModifyFlags();
			m_pPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_ANNOTS);
			
			
			iAmdEdt_Document* pDoc = m_pPageView->GetDocument();
			if (pDoc) {
				pDoc->SetChanged(TRUE);
			}
		}
	}
	else {
		theApp.SetAnnotCurrentColor(m_nAnnotType, m_Color);
	}

	CAmdEdt_AnnotSetting* pSetting = CAmdEdt_AnnotsModule::GetSettingMgr()->GetSetting(nAnnotType);
	if (pSetting) {
		if (bFillClr) {
			pSetting->m_clrFill = m_Color;
			pSetting->m_clrBorder = m_Color;
		}
		else {
			pSetting->m_clrBorder = m_Color;
		}

		pSetting->Save(nAnnotType);
	}
}

void CAnnotColorPane::OnBtn(int iBtn)
{
	int n = m_lsBtns.GetSize();
	if (iBtn >= 0 && iBtn < n - 1) {
		m_Color = m_clrs[iBtn].ToCOLORREF();
		SetAnnotClr();
		
		
		
		CRect rcInv = m_rcCurClr;
		rcInv.InflateRect(2, 2);
		InvalidateRect(rcInv);
	}
}
void CAnnotColorPane::OnBnClickedBtnColor1()
{
	OnBtn(0);
}


void CAnnotColorPane::OnBnClickedBtnColor2()
{
	OnBtn(1);
}


void CAnnotColorPane::OnBnClickedBtnColor3()
{
	OnBtn(2);
}


void CAnnotColorPane::OnBnClickedBtnColor4()
{
	OnBtn(3);
}


void CAnnotColorPane::OnBnClickedBtnColor5()
{
	OnBtn(4);
}
void CAnnotColorPane::OnBnClickedBtnColor6() {
	OnBtn(5);
}

void CAnnotColorPane::OnBnClickedBtnCustomizecolor()
{
	CRect rcBtn;
	GetDlgItem(IDC_BTN_CUSTOMIZECOLOR)->GetWindowRect(&rcBtn);

	CAmdEdt_ColorPanel panel(this, rcBtn, TRUE);
	m_bShowChildWnd = TRUE;
	if (IDOK == panel.DoModal()) {
		m_bShowChildWnd = FALSE;
		m_iHoveringBtn = -1;
		this->SetActiveWindow();
		
		if (panel.m_bTransparent) {
			SetColor(DWORD(-1));
		}
		else {
			SetColor(panel.m_color);
		}

		
		SetAnnotClr();
		CRect rcSel;
		GetDlgItem(IDC_BTN_CURCOLOR)->GetWindowRect(&rcSel);
		this->ScreenToClient(&rcSel);
		InvalidateRect(rcSel);
	}
	m_bShowChildWnd = FALSE;
}






static CTypedPtrList<CPtrList, CAnnotContextPane*> g_lsAnnotContextPanes;

CAnnotContextPane::CAnnotContextPane(CWnd* pParent) 
	:CDialogEx(IDD, pParent)
{
	m_pBackGround = NULL;
	m_pAnnot = NULL;
	m_pPageView = NULL;
	m_pSignObj = NULL;
	m_pPlaceSignTool = NULL;
	m_bSignPane = FALSE;
	m_pColorPane = NULL;
	m_pSelHandler = NULL;
	m_pPencilPane = NULL;
	m_pRectPane = NULL;
	m_hParent = pParent->GetSafeHwnd();
	m_bShowChildWnd = FALSE;
	m_iHovering = -1;
	m_iPressed = -1;
	m_bComment = FALSE;
	g_lsAnnotContextPanes.AddTail(this);
}

CAnnotContextPane::~CAnnotContextPane()
{
	POSITION pos = g_lsAnnotContextPanes.Find(this);
	if (pos) {
		g_lsAnnotContextPanes.RemoveAt(pos);
	}
	if (m_fontClrTitle.GetSafeHandle())
		m_fontClrTitle.DeleteObject();
}

void CAnnotContextPane::HideForDocumentClose()
{
	if (::IsWindow(GetSafeHwnd())) {
		ShowWindow(SW_HIDE);
	}
	if (m_pColorPane && ::IsWindow(m_pColorPane->GetSafeHwnd())) {
		m_pColorPane->ShowWindow(SW_HIDE);
	}
	if (m_pPencilPane && ::IsWindow(m_pPencilPane->GetSafeHwnd())) {
		m_pPencilPane->ShowWindow(SW_HIDE);
	}
	if (m_pRectPane && ::IsWindow(m_pRectPane->GetSafeHwnd())) {
		m_pRectPane->ShowWindow(SW_HIDE);
	}
}

void CAnnotContextPane::HideAllContextPanes()
{
	POSITION pos = g_lsAnnotContextPanes.GetHeadPosition();
	while (pos) {
		CAnnotContextPane* pPane = g_lsAnnotContextPanes.GetNext(pos);
		if (pPane) {
			pPane->HideForDocumentClose();
		}
	}
}

static BOOL CALLBACK _DestroyUntitledPaneProc(HWND hWnd, LPARAM)
{
	if (!::IsWindow(hWnd)) {
		return TRUE;
	}
	wchar_t szClass[64] = { 0 };
	::GetClassNameW(hWnd, szClass, 64);
	if (0 != wcscmp(szClass, L"#32770")) {
		return TRUE;
	}
	wchar_t szTitle[8] = { 0 };
	::GetWindowTextW(hWnd, szTitle, 8);
	if (szTitle[0] != 0) {
		return TRUE;
	}
	
	if (NULL == ::GetDlgItem(hWnd, IDC_BTN_COPY)
		&& NULL == ::GetDlgItem(hWnd, IDC_BTN_PROPERTY)) {
		return TRUE;
	}
	::DestroyWindow(hWnd);
	return TRUE;
}

void CAnnotContextPane::DestroyAllContextPanes()
{
	POSITION pos = g_lsAnnotContextPanes.GetHeadPosition();
	while (pos) {
		CAnnotContextPane* pPane = g_lsAnnotContextPanes.GetNext(pos);
		if (pPane && ::IsWindow(pPane->GetSafeHwnd())) {
			
			
			pPane->DestroyWindow();
		}
	}
	
	::EnumThreadWindows(::GetCurrentThreadId(), _DestroyUntitledPaneProc, 0);
}

struct _HidePaneCtx
{
	HWND  hTarget;
	BOOL  bKeepPersistent;	
};

static BOOL CALLBACK _HideUntitledPaneProc(HWND hWnd, LPARAM lParam)
{
	const _HidePaneCtx* pCtx = (const _HidePaneCtx*)lParam;
	HWND hTarget = pCtx ? pCtx->hTarget : NULL;
	const BOOL bKeepPersistent = (pCtx != NULL && pCtx->bKeepPersistent);
	if (!::IsWindowVisible(hWnd)) {
		return TRUE;
	}
	
	
	if (::GetPropW(hWnd, L"AmdKeepOnOutsideClick") != NULL) {
		return TRUE;
	}
	wchar_t szClass[64] = { 0 };
	::GetClassNameW(hWnd, szClass, 64);
	if (0 != wcscmp(szClass, L"#32770")) {
		return TRUE;
	}
	
	
	wchar_t szTitle[8] = { 0 };
	::GetWindowTextW(hWnd, szTitle, 8);
	if (szTitle[0] != 0) {
		return TRUE;
	}
	






	HWND hOwner = ::GetWindow(hWnd, GW_OWNER);
	if (hOwner != NULL && !::IsWindowEnabled(hOwner)) {
		return TRUE;
	}
	if (hWnd == hTarget || ::IsChild(hWnd, hTarget)) {
		return TRUE;
	}
	
	
	
	
	if (::GetPropW(hWnd, L"AmdPersistentFloatBar") != NULL && bKeepPersistent) {
		return TRUE;
	}
	::ShowWindow(hWnd, SW_HIDE);
	return TRUE;
}

BOOL CAnnotContextPane::IsClickInsidePdfPage(HWND hTarget)
{
	for (HWND h = hTarget; h != NULL; h = ::GetParent(h)) {
		wchar_t szClass[64] = { 0 };
		::GetClassNameW(h, szClass, 64);
		if (wcsstr(szClass, L"AfxFrameOrView") != NULL) {
			RECT rc;
			::GetWindowRect(h, &rc);
			return ((rc.right - rc.left) > 800);
		}
	}
	return FALSE;
}

void CAnnotContextPane::HideOnOutsideClick(HWND hTarget, BOOL bKeepPersistent)
{
	if (NULL == hTarget) {
		return;
	}
	POSITION pos = g_lsAnnotContextPanes.GetHeadPosition();
	while (pos) {
		CAnnotContextPane* pPane = g_lsAnnotContextPanes.GetNext(pos);
		if (NULL == pPane) {
			continue;
		}
		HWND hPane = pPane->GetSafeHwnd();
		if (!::IsWindow(hPane)) {
			continue;
		}
		BOOL bInside = (hTarget == hPane) || ::IsChild(hPane, hTarget);
		if (!bInside && pPane->m_pColorPane && ::IsWindow(pPane->m_pColorPane->GetSafeHwnd())) {
			bInside = (hTarget == pPane->m_pColorPane->GetSafeHwnd())
				|| ::IsChild(pPane->m_pColorPane->GetSafeHwnd(), hTarget);
		}
		if (!bInside && pPane->m_pPencilPane && ::IsWindow(pPane->m_pPencilPane->GetSafeHwnd())) {
			bInside = (hTarget == pPane->m_pPencilPane->GetSafeHwnd())
				|| ::IsChild(pPane->m_pPencilPane->GetSafeHwnd(), hTarget);
		}
		if (!bInside && pPane->m_pRectPane && ::IsWindow(pPane->m_pRectPane->GetSafeHwnd())) {
			bInside = (hTarget == pPane->m_pRectPane->GetSafeHwnd())
				|| ::IsChild(pPane->m_pRectPane->GetSafeHwnd(), hTarget);
		}
		if (!bInside) {
			pPane->HideForDocumentClose();
		}
	}
	
	
	_HidePaneCtx ctx;
	ctx.hTarget = hTarget;
	ctx.bKeepPersistent = bKeepPersistent;
	::EnumThreadWindows(::GetCurrentThreadId(), _HideUntitledPaneProc, (LPARAM)&ctx);
}

void CAnnotContextPane::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	




	
}


BEGIN_MESSAGE_MAP(CAnnotContextPane, CWnd)
	

	ON_WM_PAINT()
	ON_WM_KEYDOWN()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_RBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_WM_ERASEBKGND()
	ON_WM_SIZE()
	ON_WM_CTLCOLOR()

	
	





	ON_WM_SHOWWINDOW()
	ON_WM_CANCELMODE()
	ON_WM_ACTIVATE()
	ON_MESSAGE(WM_AMD_THEME_CHANGED, &CAnnotContextPane::OnThemeChanged)
END_MESSAGE_MAP()
void CAnnotContextPane::OnCancelMode()
{

	if (m_bShowChildWnd) {
		return;
	}
	this->ShowWindow(SW_HIDE);
	




}
void CAnnotContextPane::OnActivate(UINT nState, CWnd* pWndOther, BOOL bMinimized)
{
	CDialogEx::OnActivate(nState, pWndOther, bMinimized);
	if (m_bShowChildWnd) {
		return;
	}
	if (nState == WA_INACTIVE) {
		if (GetCapture() == this) {
			ReleaseCapture();
		}
		this->ShowWindow(SW_HIDE);
	}
}
void CAnnotContextPane::DrawBackground(CDC* pCmpDC, CDC* pDC, const CRect& rcDest, int xSrc, int ySrc)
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

BOOL CAnnotContextPane::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	
	theApp.EnableWindowRoundedCorners(GetSafeHwnd(), DWMWCP_ROUND_A);
	SetWindowPos(NULL, 0, 0, 0, 0,
		SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
	m_fontClrTitle.CreateFont(15, 0, 0, 0, FW_NORMAL, FALSE, FALSE, 0,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, FONT_MAIN_USED);

	CSkinMgr::Get()->LoadAnnotContextPaneIcons();
	
	CRect* lsRects[] = { &m_rcCopy, &m_rcDelete, &m_rcComment, &m_rcProperty };
	UINT uIDs[] = { ICON_ANNOT_CONTEXTPANE_COPY,
		ICON_ANNOT_CONTEXTPANE_DELETE,
		ICON_ANNOT_CONTEXTPANE_ANNOT,
	m_bComment ? ICON_ANNOT_CONTEXTPANE_COLOR : ICON_ANNOT_CONTEXTPANE_PROPERTY };
	UINT uBtns[] = { IDC_BTN_COPY,IDC_BTN_DELETE,IDC_BTN_COMMENT,IDC_BTN_PROPERTY };
	int nBtns = sizeof(lsRects) / sizeof(CRect*);
	for (int i = 0; i < nBtns; i++) {
		CRect rc;
		GetDlgItem(uBtns[i])->GetWindowRect(rc);
		GetDlgItem(uBtns[i])->ShowWindow(SW_HIDE);
		ScreenToClient(rc);
		 *lsRects[i] = rc;
	}
	if (m_bSignPane) {
		
		GetDlgItem(IDC_BTN_COMMENT)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_BTN_PROPERTY)->ShowWindow(SW_HIDE);
		CRect rcClient;
		GetClientRect(rcClient);
		SetWindowPos(NULL, 0, 0, m_rcDelete.right + 8, rcClient.Height(),
			SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
	}

	EnableToolTips(TRUE);
	m_TipCtrl.Create(this);
	m_TipCtrl.Activate(TRUE);
	m_TipCtrl.SetTipTextColor(RGB(0, 0, 255));
	if (m_TipCtrl.GetSafeHwnd()) {
		CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", m_bComment ? IDS_ANNOT_CONTEXT_PANE_COPYTEXT : IDS_ANNOT_CONTEXT_PANE_COPY);
		m_TipCtrl.AddTool(this, csTip, m_rcCopy, 1000);
		csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_ANNOT_CONTEXT_PANE_DELETE);
		m_TipCtrl.AddTool(this, csTip, m_rcDelete, 1001);
		if (!m_bSignPane) {
			csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_ANNOT_CONTEXT_PANE_COMMENT);
			m_TipCtrl.AddTool(this, csTip, m_rcComment, 1002);
			csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_ANNOT_CONTEXT_PANE_PROPERTIES);
			m_TipCtrl.AddTool(this, csTip, m_rcProperty, 1003);
		}
	}
	



	return TRUE;
}

void CAnnotContextPane::BuildBackground()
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
void CAnnotContextPane::OnPaint()
{
	CPaintDC dc(this); 

	CRect rcClient;
	GetClientRect(rcClient);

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
	pSkinMgr->FilleRect(g, rcClient, pSkinMgr->m_clrFloatPaneBg);

	
	

	
	CRect rcBorder = rcClient;
	rcBorder.DeflateRect(1, 1, 1, 1);
	CSkinMgr::DrawRoundRect(g, rcBorder, 8, 1,
		pSkinMgr->m_clrFloatPaneBorder, TRUE, pSkinMgr->m_clrAnnotToolBtnQuickPaneBg);

	
	CRect* lsRects[] = { &m_rcCopy, &m_rcDelete, &m_rcComment, &m_rcProperty };
	UINT uIDs[] = { ICON_ANNOT_CONTEXTPANE_COPY,
		ICON_ANNOT_CONTEXTPANE_DELETE,
		ICON_ANNOT_CONTEXTPANE_ANNOT, 
	m_bComment ? ICON_ANNOT_CONTEXTPANE_COLOR : ICON_ANNOT_CONTEXTPANE_PROPERTY };
	int nBtns = m_bSignPane ? 2 : (int)(sizeof(lsRects) / sizeof(CRect*));
	for (int i = 0; i < nBtns; i++) {
		CRect rcBtn = *lsRects[i];
		if (i == m_iHovering) {
			CSkinMgr::DrawRoundRect(g, rcBtn, 8, 2,
				pSkinMgr->m_clrAnnotContextPaneBtnHovering, TRUE, pSkinMgr->m_clrAnnotContextPaneBtnHovering);
		}
		IPDF_DIBitmap* pBmp = pSkinMgr->GetAnnotContextPaneIcons(uIDs[i]);
		if (pBmp) {
			int x = rcBtn.left + (rcBtn.Width() - pBmp->GetWidth()) / 2;
			int y = rcBtn.top + (rcBtn.Height() - pBmp->GetHeight()) / 2;
			pWinDC->SetDIBits(pBmp, x, y);
		}
		
	}
	
	if (!m_bSignPane) {
		int x = m_rcComment.right + (m_rcProperty.left - m_rcComment.right) / 2;
		int y = m_rcComment.top;
		int y2 = m_rcComment.bottom;
		Gdiplus::Pen pen(Color(105, 198, 198, 198), 1);
		pen.SetStartCap(Gdiplus::LineCapRound); 
		pen.SetEndCap(Gdiplus::LineCapRound);   
		g.DrawLine(&pen, x, y, x, y2);
	}
	
	
	
	pWinDC->Release();


	dc.FillSolidRect(rcClient.left, rcClient.top, rcClient.Width(), rcClient.Height(), RGB(255, 255, 255));
	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);

	memBmp.DeleteObject();
	memDC.DeleteDC();
}

BOOL CAnnotContextPane::OnEraseBkgnd(CDC* pDC)
{
	CRect rc;
	GetClientRect(&rc);
	pDC->FillSolidRect(&rc, CSkinMgr::Get()->m_clrFloatPaneBg.ToCOLORREF());
	return TRUE;
}

HBRUSH CAnnotContextPane::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
{
	if (nCtlColor == CTLCOLOR_DLG) {
		pDC->SetBkColor(CSkinMgr::Get()->m_clrFloatPaneBg.ToCOLORREF());
		return _PaneBgBrush();
	}
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	HBRUSH hbr = CDialogEx::OnCtlColor(pDC, pWnd, nCtlColor);
	UINT uID = pWnd->GetDlgCtrlID();
	CRect rcClient;
	pWnd->GetClientRect(rcClient);
	if (nCtlColor == CTLCOLOR_STATIC) {

		pDC->FillSolidRect(rcClient, pSkinMgr->m_clrAnnotContextPaneBg.ToCOLORREF());
		pDC->SetTextColor(pSkinMgr->m_clrText61.ToCOLORREF());
	}

	return (HBRUSH)::GetStockObject(WHITE_BRUSH);
}

void CAnnotContextPane::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);
	
	













	
}


































void CAnnotContextPane::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	if (nChar == VK_ESCAPE) {
		if (GetCapture() == this)
			ReleaseCapture();
		this->ShowWindow(SW_HIDE);
		return;
	}
	else {
		if(m_pAnnot){
			iAmdEdt_AnnotHandler* pHandler = theApp.GetAnnotHandlerByAnnotType(m_pAnnot->GetType());
			if (pHandler) {
				iAmdEdt_HandlerParam* pSelObj = m_pPageView->GetDocument()->GetSelection(0);
				if (pSelObj) {
					if (pHandler->Annot_OnKeyDown(m_pPageView, pSelObj, nChar, nFlags))
					{
						this->ShowWindow(SW_HIDE);
						return;
					}
					
				}
			}
		}
	}

	CDialogEx::OnKeyDown(nChar, nRepCnt, nFlags);
}

BOOL CAnnotContextPane::PreTranslateMessage(MSG* pMsg)
{
	if (pMsg->message == WM_MOUSEMOVE) {
		if (m_TipCtrl.GetSafeHwnd()) {
			m_TipCtrl.RelayEvent(pMsg);
		}
	}
	if (WM_SYSKEYDOWN == pMsg->message && pMsg->wParam == VK_MENU) {
		return TRUE;
	}
	

	if (WM_KEYDOWN == pMsg->message || WM_CHAR == pMsg->message)
	{
		








		pMsg->hwnd = m_hParent;
		return FALSE;
	}
	return CDialogEx::PreTranslateMessage(pMsg);
}


void CAnnotContextPane::OnLButtonDown(UINT nFlags, CPoint point)
{
	CRect* lsRects[] = { &m_rcCopy, &m_rcDelete, &m_rcComment, &m_rcProperty };
	int nBtns = m_bSignPane ? 2 : (int)(sizeof(lsRects) / sizeof(CRect*));
	for (int i = 0; i < nBtns; i++) {
		if (lsRects[i]->PtInRect(point)) {
			m_iPressed = i;
			break;
		}
	}
	CDialogEx::OnLButtonDown(nFlags, point);
}
void CAnnotContextPane::OnLButtonUp(UINT nFlags, CPoint point)
{
	CRect* lsRects[] = { &m_rcCopy, &m_rcDelete, &m_rcComment, &m_rcProperty };
	int nBtns = m_bSignPane ? 2 : (int)(sizeof(lsRects) / sizeof(CRect*));
	for (int i = 0; i < nBtns; i++) {
		if (lsRects[i]->PtInRect(point)) {
			if (m_iPressed == i) {
				m_iPressed = FALSE;
				DoBtnEvent(i);
				Invalidate();
				break;
			}
		}
	}
	CDialogEx::OnLButtonUp(nFlags, point);
}
void CAnnotContextPane::DoBtnEvent(int iBtn)
{
	switch (iBtn) {
	case 0:
		OnBnClickedBtnCopy();
		break;
	case 1:
		OnBnClickedBtnDelete();
		break;
	case 2:
		OnBnClickedBtnComment();
		break;
	case 3:
		OnBnClickedBtnProperties();
		break;
	default:
		break;
	}
}
void CAnnotContextPane::OnRButtonDown(UINT nFlags, CPoint point)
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

BOOL CAnnotContextPane::PtInBtns(const CPoint& point)
{
	











	return FALSE;
}

void CAnnotContextPane::OnMouseMove(UINT nFlags, CPoint point)
{
	CRect* lsRects[] = { &m_rcCopy, &m_rcDelete, &m_rcComment, &m_rcProperty };
	int nBtns = m_bSignPane ? 2 : (int)(sizeof(lsRects) / sizeof(CRect*));
	int iHov = -1;
	for (int i = 0; i < nBtns; i++) {
		if (lsRects[i]->PtInRect(point)) {
			iHov = i;
			break;
		}
	}
	if (iHov >= 0) {
		if (m_iHovering != iHov) {
			m_iHovering = iHov;
			Invalidate();
		}
	}
	else {
		if (m_iHovering >= 0) {
			m_iHovering = -1;
			Invalidate();
		}
	}
	CDialogEx::OnMouseMove(nFlags, point);
}

BOOL CAnnotContextPane::DestroyWindow()
{
	
	if (GetCapture() == this)
		ReleaseCapture();

	if (m_fontClrTitle.GetSafeHandle())
		m_fontClrTitle.DeleteObject();

	if (m_pBackGround) {
		m_pBackGround->DeleteObject();
		delete m_pBackGround;
		
		
		
		m_pBackGround = NULL;
	}
	if (m_pColorPane) {
		m_pColorPane->DestroyWindow();
		delete m_pColorPane;
		m_pColorPane = NULL;
	}
	if (m_pPencilPane) {
		m_pPencilPane->DestroyWindow();
		delete m_pPencilPane;
		m_pPencilPane = NULL;
	}
	if (m_pRectPane) {
		m_pRectPane->DestroyWindow();
		delete m_pRectPane;
		m_pRectPane = NULL;
	}
	if (m_TipCtrl.GetSafeHwnd()) {
		m_TipCtrl.DestroyWindow();
	}

	return CDialogEx::DestroyWindow();
}
static void _SetClipBoardText(const CString& csText)
{
	BOOL bOpened = ::OpenClipboard(NULL);
	if (!bOpened) {
		return;
	}
	::EmptyClipboard();
	
	if (!csText.IsEmpty())
	{
		DWORD dwBytes = csText.GetLength() * 2 + 32;
		HGLOBAL hMem;
		hMem = ::GlobalAlloc(0, dwBytes);
		wchar_t* pMem = (wchar_t*)::GlobalLock(hMem);

		if (pMem == NULL) {

			
			
			return;
		}
		memset(pMem, 0, dwBytes);
		wcscpy_s(pMem, csText.GetLength() + 1, (LPCWSTR)csText);

		::GlobalUnlock(hMem);
		::SetClipboardData(CF_UNICODETEXT, hMem);
	}
	::CloseClipboard();
}
void CAnnotContextPane::OnBnClickedBtnCopy()
{


	this->ShowWindow(SW_HIDE);
	if (m_pAnnot) {
		int nAnnotType = m_pAnnot->GetType();
		if (nAnnotType >= ANNOT_TYPE_HIGHLIGHT && nAnnotType <= ANNOT_TYPE_STRIKEOUT) {
			PDSDK_FloatPoint pt1, pt2;
			m_pAnnot->GetBounderyPoints(pt1, pt2);
			if (m_pPageView) {
				IPDF_PageText* pTextPage = m_pPageView->GetPageText();
				if (!pTextPage->IsParsed()) {
					pTextPage->ParseText();
				}
				int start = pTextPage->GetCaret(&pt1, 20, 20);
				int end = pTextPage->GetCaret(&pt2, 20, 20);
				if (start != -1 && end != -1) {
					CString cs = pTextPage->GetSelectedChars(start, end);
					_SetClipBoardText(cs);
				}
			}
		}
		else {
			int nSels = m_pPageView->GetDocument()->GetSelectionCount();
			for (int i = 0; i < nSels; i++) {
				iAmdEdt_HandlerParam* pSelObj = m_pPageView->GetDocument()->GetSelection(i);
				if (pSelObj) {
					CStringA csType = pSelObj->GetType();
					if (csType != "Annot") {
						continue;
					}

					
					IPDF_Annot* pSelAnnot = (IPDF_Annot*)pSelObj->GetPrivate();
					if (pSelAnnot == m_pAnnot) {
						m_pSelHandler->DoCopy(m_pPageView->GetDocument(), pSelObj);
						break;
					}
				}
			}
		}
		
	}
}
void CAnnotContextPane::OnBnClickedBtnDelete()
{


	this->ShowWindow(SW_HIDE);
	if (m_bSignPane) {
		if (m_pPlaceSignTool) {
			m_pPlaceSignTool->DeleteSelObj(m_pPageView);
		}
		m_pSignObj = NULL;
		return;
	}
	if (m_pAnnot) {
		
		
		if (m_pSelHandler) {
			int nSels = m_pPageView->GetDocument()->GetSelectionCount();
			for (int i = nSels - 1; i >= 0; i--) {
				iAmdEdt_HandlerParam* pSelObj = m_pPageView->GetDocument()->GetSelection(i);
				if (pSelObj) {
					CStringA csType = pSelObj->GetType();
					if (csType != "Annot") {
						continue;
					}

					
					IPDF_Annot* pSelAnnot = (IPDF_Annot*)pSelObj->GetPrivate();
					if (pSelAnnot == m_pAnnot) {
						m_pSelHandler->DoDelete(m_pPageView->GetDocument(), pSelObj);
						break;
					}
				}
			}
			
		}
	}
}
void CAnnotContextPane::OnBnClickedBtnComment()
{


	this->ShowWindow(SW_HIDE);
	if (m_pAnnot) {
		m_pPageView->ShowPopupWnd(m_pAnnot, CPoint(0,0), TRUE);
	}
	
}
void CAnnotContextPane::OnBnClickedBtnProperties()
{


	this->ShowWindow(SW_HIDE);
	CRect rcThis;
	this->GetWindowRect(rcThis);

	BOOL bColorPane = FALSE;
	BOOL bLinePane = FALSE;
	BOOL bRectPane = FALSE;
	int nAnnotType = m_pAnnot->GetType();
	switch (nAnnotType) {
	case ANNOT_TYPE_LINE:
	case ANNOT_TYPE_POLYLINE:
	case ANNOT_TYPE_INK:
		bLinePane = TRUE;
		break;
	case ANNOT_TYPE_SQUARE:
	case ANNOT_TYPE_CIRCLE:
	case ANNOT_TYPE_POLYGON:
		bRectPane = TRUE;
		break;
	case ANNOT_TYPE_TEXT:
	case ANNOT_TYPE_HIGHLIGHT:
	case ANNOT_TYPE_UNDERLINE:
	case ANNOT_TYPE_STRIKEOUT:
	case ANNOT_TYPE_CARET:
		bColorPane = TRUE;
		break;
	default:
		break;
	}
	CWnd* pPane = NULL;
	if (bColorPane) {
		if (NULL == m_pColorPane) {
			m_pColorPane = new CAnnotColorPane(NULL);
			m_pColorPane->SetAnnotType(m_pAnnot->GetType());
			m_pColorPane->SetAnnot(m_pAnnot, m_pPageView);
			m_pColorPane->Create(IDD_ANNOT_COLOR_PANE, NULL);
			unsigned int clr = 0;
			int n = m_pAnnot->GetColor(clr);
			if (0 == n) {
				n = m_pAnnot->GetFillColor(clr);
			}
			if (n) {
				m_pColorPane->m_Color = clr;
			}
			else {
				m_pColorPane->m_Color = (DWORD)-1;
			}
		}

		m_pColorPane->BuildBackground();
		pPane = m_pColorPane;
		
	}
	else if (bLinePane) {
		if (NULL == m_pPencilPane) {
			m_pPencilPane = new CAnnotPencilPane(NULL);
			m_pPencilPane->SetAnnotType(m_pAnnot->GetType());
			m_pPencilPane->SetAnnot(m_pAnnot, m_pPageView);
			m_pPencilPane->Create(IDD_ANNOT_PENCIL_PANE, NULL);
			unsigned int clr = 0;
			int n = m_pAnnot->GetColor(clr);
			if (0 == n) {
				n = m_pAnnot->GetFillColor(clr);
			}
			if (n) {
				m_pPencilPane->m_Color = clr;
			}
			else {
				m_pPencilPane->m_Color = (DWORD)-1;
			}
			float op = m_pAnnot->GetOpacity();
			int o = op * 100;
			m_pPencilPane->SetOpacity(o);
			int w = m_pAnnot->GetBorderWidth();
			m_pPencilPane->SetThickness(w);
		}

		m_pPencilPane->BuildBackground();
		pPane = m_pPencilPane;
	}
	else if (bRectPane) {
		if (NULL == m_pRectPane) {
			m_pRectPane = new CAnnotRectPane(NULL);
			m_pRectPane->SetAnnotType(m_pAnnot->GetType());
			m_pRectPane->SetAnnot(m_pAnnot, m_pPageView);
			m_pRectPane->Create(IDD_ANNOT_RECT_PANE, NULL);
			unsigned int clr = 0;
			int n = m_pAnnot->GetColor(clr);
			if (n) {
				m_pRectPane->m_Color = clr;
			}
			else {
				m_pRectPane->m_Color = (DWORD)-1;
			}
			n = m_pAnnot->GetFillColor(clr);
			if (n) {
				m_pRectPane->m_FillColor = clr;
			}
			else {
				m_pRectPane->m_FillColor = (DWORD)-1;
			}

			float op = m_pAnnot->GetOpacity();
			int o = op * 100;
			m_pRectPane->SetOpacity(o);
			int w = m_pAnnot->GetBorderWidth();
			m_pRectPane->SetThickness(w);
		}

		m_pRectPane->BuildBackground();
		pPane = m_pRectPane;
	}
	
	if (pPane) {
		
		CRect rcWnd;
		pPane->GetWindowRect(&rcWnd);
		int dx = rcThis.left - rcWnd.left;
		int dy = rcThis.top - rcWnd.top;
		rcWnd.OffsetRect(dx, dy);
		pPane->MoveWindow(rcWnd);
		pPane->ShowWindow(SW_SHOW);
	}
	
}







void CAnnotContextPane::OnShowWindow(BOOL bShow, UINT nStatus)
{
	CWnd::OnShowWindow(bShow, nStatus);

	BuildBackground();
	if (bShow) {
	
	
	
	}
	else {
		if (GetCapture() == this) {
			ReleaseCapture();
		}
	}
	
}




CAnnotPencilPane::CAnnotPencilPane(CWnd* pParent)
	:CDialogEx(IDD, pParent)
{
	m_pBackGround = NULL;
	m_Color = RGB(255, 234, 41);
	m_uToolBtnID = -1;
	m_pAnnot = NULL;
	m_pPageView = NULL;
	m_nAnnotType = ANNOT_TYPE_UNKNOW;
	m_uStatus = 0;
	m_bMouseEnter = FALSE;

	m_nOpactiy = 100;
	m_nThickness = 1;

	m_iHoveringBtn = -1;
	m_iPressedBtn = -1;
	m_hParent = pParent->GetSafeHwnd();
	m_bShowChildWnd = FALSE;
	m_pCheckIcon = NULL;
}

CAnnotPencilPane::~CAnnotPencilPane()
{
	if (m_fontClrTitle.GetSafeHandle())
		m_fontClrTitle.DeleteObject();
}


void CAnnotPencilPane::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	
	







	DDX_Control(pDX, IDC_SLIDER_OPACITY, m_ctrlSliderOpacity);
	DDX_Control(pDX, IDC_SLIDER_THICKNESS, m_ctrlSliderThickness);


	
}

BEGIN_MESSAGE_MAP(CAnnotPencilPane, CDialogEx)
	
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
	
	ON_STN_CLICKED(IDC_STATIC_ICON, &CAnnotPencilPane::OnStnClickedStaticIcon)
	ON_BN_CLICKED(IDC_BTN_COLOR1, &CAnnotPencilPane::OnBnClickedBtnColor1)
	ON_BN_CLICKED(IDC_BTN_COLOR2, &CAnnotPencilPane::OnBnClickedBtnColor2)
	ON_BN_CLICKED(IDC_BTN_COLOR3, &CAnnotPencilPane::OnBnClickedBtnColor3)
	ON_BN_CLICKED(IDC_BTN_COLOR4, &CAnnotPencilPane::OnBnClickedBtnColor4)
	ON_BN_CLICKED(IDC_BTN_COLOR5, &CAnnotPencilPane::OnBnClickedBtnColor5)
	ON_BN_CLICKED(IDC_BTN_CUSTOMIZECOLOR, &CAnnotPencilPane::OnBnClickedBtnCustomizecolor)
	ON_WM_SHOWWINDOW()
	ON_MESSAGE(UMSG_COMBO_SEL_CHANGE, &CAnnotPencilPane::OnUserMsgComboSelChange)
	ON_MESSAGE(UMSG_LISTBOX_ITEM_HOVERING, &CAnnotPencilPane::OnUserMsgComboItemOvering)
	ON_MESSAGE(UMSG_DROPLIST_CANCELED, &CAnnotPencilPane::OnUserDroplistCanceled)
	ON_MESSAGE(ID_WM_CACELMODE, &CAnnotPencilPane::OnUserCancelMode)
	ON_WM_HSCROLL()
	ON_WM_CANCELMODE()
	ON_WM_ACTIVATE()
	ON_MESSAGE(WM_AMD_THEME_CHANGED, &CAnnotPencilPane::OnThemeChanged)
END_MESSAGE_MAP()

void CAnnotPencilPane::OnCancelMode()
{
	if (m_bShowChildWnd) {
		return;
	}

	if (GetCapture() == this) {
		ReleaseCapture();

	}

	this->ShowWindow(SW_HIDE);
}
void CAnnotPencilPane::OnActivate(UINT nState, CWnd* pWndOther, BOOL bMinimized)
{
	CDialogEx::OnActivate(nState, pWndOther, bMinimized);
	if (m_bShowChildWnd) {
		return;
	}
	if (nState == WA_INACTIVE) {
		if (GetCapture() == this) {
			ReleaseCapture();
		}
		this->ShowWindow(SW_HIDE);
	}
}
void CAnnotPencilPane::SetColor(COLORREF clr)
{
	m_Color = clr;

	Invalidate();
}
void CAnnotPencilPane::BuildBackground()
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
BOOL CAnnotPencilPane::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	
	theApp.EnableWindowRoundedCorners(GetSafeHwnd(), DWMWCP_ROUND_A);
	SetWindowPos(NULL, 0, 0, 0, 0,
		SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
	m_fontClrTitle.CreateFont(15, 0, 0, 0, FW_NORMAL, FALSE, FALSE, 0,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, FONT_MAIN_USED);


	
	
	
	











		GetDlgItem(IDC_STATIC_ICON)->ShowWindow(SW_HIDE);

		GetDlgItem(IDC_STATIC_COLOR_TITLE)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_STATIC_OPACITY)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_STATIC_THICKNESS)->ShowWindow(SW_HIDE);
	m_clrs[0] = Color(255, 79, 162, 248);
	m_clrs[1] = Color(255, 33, 209, 31);
	m_clrs[2] = Color(255, 152, 55, 255);
	m_clrs[3] = Color(255, 255, 238, 54);
	m_clrs[4] = Color(255, 255, 165, 0);
	m_clrs[5] = Color(255, 255, 38, 1);
	UINT uIDs[] = { IDC_BTN_COLOR1,IDC_BTN_COLOR2, IDC_BTN_COLOR3,
		IDC_BTN_COLOR4, IDC_BTN_COLOR5, IDC_BTN_COLOR6, IDC_BTN_CUSTOMIZECOLOR };
	int nBtns = sizeof(uIDs) / sizeof(UINT);
	m_lsBtns.SetSize(nBtns);
	for (int i = 0; i < nBtns; i++) {
		CRect rcBtn;
		GetDlgItem(uIDs[i])->GetWindowRect(&rcBtn);
		ScreenToClient(&rcBtn);
		GetDlgItem(uIDs[i])->ShowWindow(SW_HIDE);
		CRect* p = new CRect(rcBtn);
		m_lsBtns.SetAt(i, p);
	}

	GetDlgItem(IDC_BTN_CURCOLOR)->GetWindowRect(&m_rcCurClr);
	ScreenToClient(&m_rcCurClr);
	GetDlgItem(IDC_BTN_CURCOLOR)->ShowWindow(SW_HIDE);

	m_pCheckIcon = CSkinMgr::Get()->LoadAnnotClrPaneCheckedIcon(16, 12);



	m_ctrlSliderOpacity.m_bOpacityMode = TRUE;
	m_ctrlSliderOpacity.SetBgClr(m_Color);
	m_ctrlSliderOpacity.SetBackColor(CSkinMgr::Get()->m_clrFloatPaneBg.ToCOLORREF());
	m_ctrlSliderOpacity.SetThumbRingColor(CSkinMgr::Get()->m_clrAccent.ToCOLORREF());
	m_ctrlSliderThickness.SetBgClr(m_Color);
	m_ctrlSliderThickness.SetBackColor(CSkinMgr::Get()->m_clrFloatPaneBg.ToCOLORREF());
	m_ctrlSliderThickness.SetThumbRingColor(CSkinMgr::Get()->m_clrAccent.ToCOLORREF());

	CRect rcOp;
	GetDlgItem(IDC_STATIC_CMB_OPACITY)->GetWindowRect(&rcOp);
	ScreenToClient(&rcOp);
	GetDlgItem(IDC_STATIC_CMB_OPACITY)->ShowWindow(SW_HIDE);
	if (!m_cmbOpacity.Create(WS_CHILD | WS_VISIBLE | CBS_DROPDOWNLIST | CBS_OWNERDRAWVARIABLE | CBS_HASSTRINGS,
		rcOp, this, IDC_COMBO_OPACITY)) {
		return -1;
	}
	rcOp.bottom += 240;
	m_cmbOpacity.LoadColorsFromSkinMgr();
	m_cmbOpacity.SetBoxHeight(24);
	m_cmbOpacity.EnableWindow(TRUE);
	m_cmbOpacity.MoveWindow(&rcOp);
	m_cmbOpacity.SetDroppedWidth(rcOp.Width() + 24);
	m_cmbOpacity.SetHooks();
	m_cmbOpacity.ShowWindow(SW_SHOW);
	m_ctrlSliderOpacity.SetRange(0, 100);
	

	if (m_cmbOpacity.GetSafeHwnd()) {
		for (int i = 0; i < 10; i++) {
			CString cs;
			cs.Format(L"%d", (i+1)*10);
			cs += L"%";
			int nItem = m_cmbOpacity.AddString(cs);
			m_cmbOpacity.SetItemData(nItem, (DWORD_PTR)(i+1));
		}
		
	}
	

	CRect rcThickness;
	GetDlgItem(IDC_STATIC_CMB_THICKNESS)->GetWindowRect(&rcThickness);
	ScreenToClient(&rcThickness);
	GetDlgItem(IDC_STATIC_CMB_THICKNESS)->ShowWindow(SW_HIDE);
	if (!m_cmbThickness.Create(WS_CHILD | WS_VISIBLE | CBS_DROPDOWNLIST | CBS_OWNERDRAWVARIABLE | CBS_HASSTRINGS,
		rcThickness, this, IDC_COMBO_THICKNESS)) {
		return -1;
	}
	rcThickness.bottom += 240;
	m_cmbThickness.LoadColorsFromSkinMgr();
	m_cmbThickness.SetBoxHeight(24);
	m_cmbThickness.EnableWindow(TRUE);
	m_cmbThickness.MoveWindow(&rcThickness);
	m_cmbThickness.SetDroppedWidth(rcThickness.Width() + 24);
	m_cmbThickness.SetHooks();
	m_cmbThickness.ShowWindow(SW_SHOW);

	if (m_cmbThickness.GetSafeHwnd()) {
		for (int i = 0; i < 32; i++) {
			CString cs;
			cs.Format(L"%d", (i + 1));
			cs += L"pt";
			int nItem = m_cmbThickness.AddString(cs);
			m_cmbThickness.SetItemData(nItem, (DWORD_PTR)(i + 1));
		}
	
	}
	m_ctrlSliderThickness.SetRange(1, 32);
	
	
	return TRUE;
}

void CAnnotPencilPane::DrawBackground(CDC* pCmpDC, CDC* pDC, const CRect& rcDest, int xSrc, int ySrc)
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
void CAnnotPencilPane::OnPaint()
{
	CPaintDC dc(this); 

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
	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	pWinDC->Attach(memDC.GetSafeHdc());
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	pSkinMgr->FilleRect(g, rcClient, pSkinMgr->m_clrFloatPaneBg);

	
	


	CRect rcBorder = rcClient;
	rcBorder.DeflateRect(1, 1, 1, 1);
	CSkinMgr::DrawRoundRect(g, rcBorder, 8, 1,
		pSkinMgr->m_clrFloatPaneBorder, TRUE, pSkinMgr->m_clrAnnotToolBtnQuickPaneBg);

	CRgn rgn;
	rgn.CreateRoundRectRgn(rcBorder.left, rcBorder.top, rcBorder.right, rcBorder.bottom, 8, 8);
	CBrush br;
	br.CreateSolidBrush(pSkinMgr->m_clrAnnotToolBtnQuickPaneBg.ToCOLORREF());
	memDC.FillRgn(&rgn, &br);
	br.DeleteObject();
	rgn.DeleteObject();

	
	CRect rcTitle;
	GetDlgItem(IDC_STATIC_COLOR_TITLE)->GetWindowRect(&rcTitle);
	ScreenToClient(&rcTitle);
	RectF rf;
	rf.X = rcTitle.left;
	rf.Y = rcTitle.top;
	rf.Width = rcTitle.Width();
	rf.Height = rcTitle.Height();
	CString csTitle;
	GetDlgItem(IDC_STATIC_COLOR_TITLE)->GetWindowText(csTitle);
	CSkinMgr::DrawText(g, csTitle, rf, FALSE, FALSE, TRUE, pSkinMgr->m_clrText61, pSkinMgr->m_csFontMain, 12 * 0.75f, FontStyleRegular);

	
	GetDlgItem(IDC_STATIC_OPACITY)->GetWindowRect(&rcTitle);
	ScreenToClient(&rcTitle);;
	rf.X = rcTitle.left;
	rf.Y = rcTitle.top;
	rf.Width = rcTitle.Width();
	rf.Height = rcTitle.Height();
	GetDlgItem(IDC_STATIC_OPACITY)->GetWindowText(csTitle);
	CSkinMgr::DrawText(g, csTitle, rf, FALSE, FALSE, TRUE, pSkinMgr->m_clrText61, pSkinMgr->m_csFontMain, 12 * 0.75f, FontStyleRegular);


	GetDlgItem(IDC_STATIC_THICKNESS)->GetWindowRect(&rcTitle);
	ScreenToClient(&rcTitle);;
	rf.X = rcTitle.left;
	rf.Y = rcTitle.top;
	rf.Width = rcTitle.Width();
	rf.Height = rcTitle.Height();
	GetDlgItem(IDC_STATIC_THICKNESS)->GetWindowText(csTitle);
	CSkinMgr::DrawText(g, csTitle, rf, FALSE, FALSE, TRUE, pSkinMgr->m_clrText61, pSkinMgr->m_csFontMain, 12 * 0.75f, FontStyleRegular);


	
	if (m_Color == (DWORD)-1) {
		CBrush* pOldBr = (CBrush*)memDC.SelectStockObject(NULL_BRUSH);
		CPen pen;
		pen.CreatePen(PS_SOLID, 1, pSkinMgr->m_clrDlgSep.ToCOLORREF());
		CPen* pOldPen = memDC.SelectObject(&pen);
		memDC.RoundRect(&m_rcCurClr, CPoint(6, 6));
		CRect rcInner = m_rcCurClr;
		rcInner.DeflateRect(6, 6);
		GraphicsPath line;
		line.AddLine(rcInner.left, rcInner.bottom, rcInner.right, rcInner.top);
		Pen pen2(Color(255, 205, 0, 0), 2);
		g.DrawPath(&pen2, &line);

		memDC.SelectObject(pOldPen);
		memDC.SelectObject(pOldBr);

	}
	else {
		Color clrCur;
		clrCur.SetFromCOLORREF(m_Color);
		_DrawColorBtn(g, m_rcCurClr, clrCur, 0, clrCur, 0);
		if (m_pCheckIcon) {
			int left = m_rcCurClr.left + (m_rcCurClr.Width() - m_pCheckIcon->GetWidth()) / 2;
			int top = m_rcCurClr.top + (m_rcCurClr.Height() - m_pCheckIcon->GetHeight()) / 2;
			pWinDC->SetDIBits(m_pCheckIcon, left, top);
		}
	}

	
	int x = m_rcCurClr.right + ((m_lsBtns[0]->left) - m_rcCurClr.right) / 2;
	int y = m_rcCurClr.top;
	int y2 = m_rcCurClr.bottom;
	Gdiplus::Pen pen(Color(105, 198, 198, 198), 1);
	pen.SetStartCap(Gdiplus::LineCapRound); 
	pen.SetEndCap(Gdiplus::LineCapRound);   
	g.DrawLine(&pen, x, y, x, y2);

	
	int nBtns = m_lsBtns.GetSize() - 1;
	for (int i = 0; i < nBtns; i++) {
		_DrawColorBtn(g, *m_lsBtns.GetAt(i), m_clrs[i], m_iHoveringBtn == i, pSkinMgr->m_clrAnnotContextPaneBtnHovering, FALSE);

	}
	
	x = (m_lsBtns[5]->right) + ((m_lsBtns[6]->left) - m_lsBtns[5]->right) / 2;
	y = m_lsBtns[5]->top;
	y2 = m_lsBtns[5]->bottom;
	g.DrawLine(&pen, x, y, x, y2);

	
	{
		
		
		int nBtns = m_lsBtns.GetSize();
		CRect rcNew = *(m_lsBtns[nBtns - 1]);
		LinearGradientBrush linGrBrush1(
			Point(rcNew.left, rcNew.top),
			Point(rcNew.left + rcNew.Width() / 2, rcNew.top + rcNew.Height() / 2),
			Color(255, 71, 230, 109),
			Color(255, 194, 215, 42));

		
		LinearGradientBrush linGrBrush2(
			Point(rcNew.left, rcNew.top + rcNew.Height() / 2 + 1),
			Point(rcNew.left + rcNew.Width() / 2, rcNew.bottom - 1),
			Color(255, 194, 215, 42),
			Color(255, 255, 141, 78));
		LinearGradientBrush linGrBrush3(
			Point(rcNew.left + rcNew.Width() / 2, rcNew.top),
			Point(rcNew.right, rcNew.top + rcNew.Height() / 2),
			Color(255, 55, 193, 211),
			Color(255, 181, 124, 228));
		LinearGradientBrush linGrBrush4(
			Point(rcNew.left + rcNew.Width() / 2, rcNew.top + rcNew.Height() / 2),
			Point(rcNew.right, rcNew.bottom - 1),
			Color(255, 181, 124, 228),
			Color(255, 254, 113, 178));

		
	
		CRect rc(rcNew.left, rcNew.top, rcNew.left + rcNew.Width() / 2, rcNew.top + rcNew.Height() / 2);
		
		RectF rf;
		rf.X = rc.left;
		rf.Y = rc.top;
		rf.Width = rc.Width();
		rf.Height = rc.Height();
		g.FillRectangle(&linGrBrush1, rf);
		
		rc = CRect(rcNew.left, rcNew.top + rcNew.Height() / 2, rcNew.left + rcNew.Width() / 2, rcNew.bottom - 1);
		rf.X = rc.left;
		rf.Y = rc.top;
		rf.Width = rc.Width();
		rf.Height = rc.Height();
		g.FillRectangle(&linGrBrush2, rf);
		
		rc = CRect(rcNew.left + rcNew.Width() / 2, rcNew.top, rcNew.right - 1, rcNew.top + rcNew.Height() / 2);
		rf.X = rc.left;
		rf.Y = rc.top;
		rf.Width = rc.Width();
		rf.Height = rc.Height();
		g.FillRectangle(&linGrBrush3, rf);
		
		rc = CRect(rcNew.left + rcNew.Width() / 2, rcNew.top + rcNew.Height() / 2, rcNew.right - 1, rcNew.bottom - 1);
		rf.X = rc.left;
		rf.Y = rc.top;
		rf.Width = rc.Width();
		rf.Height = rc.Height();
		g.FillRectangle(&linGrBrush4, rf);
		rcNew.InflateRect(1, 1);
		CSkinMgr::DrawRoundRect(g, rcNew, 8, 1,
			Color(255, 255, 255, 255), FALSE, Color(255, 255, 255, 255));
		if (m_iHoveringBtn == (nBtns - 1)) {
			rcNew.InflateRect(1, 1);
			CSkinMgr::DrawRoundRect(g, rcNew, 8, 4,
				pSkinMgr->m_clrAnnotContextPaneBtnHovering, FALSE, pSkinMgr->m_clrAnnotContextPaneBtnHovering);
		}
	}

	
	
	pWinDC->Release();

	














	dc.FillSolidRect(rcClient.left, rcClient.top, rcClient.Width(), rcClient.Height(), RGB(255, 255, 255));
	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);

	memBmp.DeleteObject();
	memDC.DeleteDC();
}

BOOL CAnnotPencilPane::OnEraseBkgnd(CDC* pDC)
{
	CRect rc;
	GetClientRect(&rc);
	pDC->FillSolidRect(&rc, CSkinMgr::Get()->m_clrFloatPaneBg.ToCOLORREF());
	return TRUE;
}
HBRUSH CAnnotPencilPane::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
{
	if (nCtlColor == CTLCOLOR_DLG) {
		pDC->SetBkColor(CSkinMgr::Get()->m_clrFloatPaneBg.ToCOLORREF());
		return _PaneBgBrush();
	}
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	HBRUSH hbr = CDialogEx::OnCtlColor(pDC, pWnd, nCtlColor);
	UINT uID = pWnd->GetDlgCtrlID();
	CRect rcClient;
	pWnd->GetClientRect(rcClient);
	if (nCtlColor == CTLCOLOR_STATIC) {

		pDC->FillSolidRect(rcClient, pSkinMgr->m_clrAnnotContextPaneBg.ToCOLORREF());
		pDC->SetTextColor(pSkinMgr->m_clrText61.ToCOLORREF());
	}

	return (HBRUSH)::GetStockObject(WHITE_BRUSH);
}
void CAnnotPencilPane::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);

}
void CAnnotPencilPane::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	if (nChar == VK_ESCAPE) {
		if (GetCapture() == this)
			ReleaseCapture();
		this->ShowWindow(SW_HIDE);
		return;
	}

	CDialogEx::OnKeyDown(nChar, nRepCnt, nFlags);
}

BOOL CAnnotPencilPane::PreTranslateMessage(MSG* pMsg)
{
	if (WM_SYSKEYDOWN == pMsg->message && pMsg->wParam == VK_MENU) {
		return TRUE;
	}
	

	if (WM_KEYDOWN == pMsg->message || WM_CHAR == pMsg->message)
	{
		








		pMsg->hwnd = m_hParent;
		return FALSE;
	}
	return CDialogEx::PreTranslateMessage(pMsg);
}
void CAnnotPencilPane::OnShowWindow(BOOL bShow, UINT nStatus)
{
	CDialogEx::OnShowWindow(bShow, nStatus);

	BuildBackground();
	if (bShow) {
	
	
	
	}
	else {
		if (GetCapture() == this) {
			ReleaseCapture();
		}
		m_bMouseEnter = FALSE;
	}
	if (bShow) {
		if (NULL == m_pAnnot) {
			CAmdEdt_AnnotSetting* pSetting = CAmdEdt_AnnotsModule::GetSettingMgr()->GetSetting(m_nAnnotType);
			if (pSetting) {
				SetColor(pSetting->m_clrBorder);
				int nOpactity = pSetting->m_fOpacity * 100.f;
				if (0 == nOpactity % 10) {
					int iSel = nOpactity / 10;
					if (iSel > 0) {
						m_cmbOpacity.SetCurSel(iSel - 1);
						CString csOp;
						csOp.Format(L"%d%%", nOpactity);
						m_cmbOpacity.m_csTitle = csOp;
					}
					else {
						m_cmbOpacity.m_csTitle = L"0%";
					}
				}
				else {
					CString cs;
					cs.Format(L"%d", nOpactity);
					cs += L"%";
					m_cmbOpacity.m_csTitle = cs;
				}
				m_nOpactiy = nOpactity;

				m_nThickness = pSetting->m_nBorderWidth;
				int iSel = m_nThickness - 1;
				if (iSel >= 0) {
					m_cmbThickness.SetCurSel(iSel);
				}

				CString cs;
				cs.Format(L"%d", m_nThickness);
				cs += L"pt";
				m_cmbThickness.m_csTitle = cs;

			}
			else {
				m_nOpactiy = 100;
				m_cmbOpacity.SetCurSel(9);
				m_cmbOpacity.m_csTitle = L"100%";
			}
		}
		else {
			unsigned int c = (unsigned int)-1;
			m_pAnnot->GetColor(c);
			m_Color = c;
			SetColor(m_Color);
			

			float op = m_pAnnot->GetOpacity();
			int o = op * 100;
			m_nOpactiy = o;
			int w = m_pAnnot->GetBorderWidth();
			m_nThickness = w;

			CString cs;
			cs.Format(L"%d", o);
			cs += L"%";
			m_cmbOpacity.m_csTitle = cs;

			cs.Format(L"%d", m_nThickness);
			cs += L"pt";
			m_cmbThickness.m_csTitle = cs;
		}

		m_ctrlSliderOpacity.SetPos(m_nOpactiy);
		m_ctrlSliderThickness.SetPos(m_nThickness);
	}
	
}


void CAnnotPencilPane::OnLButtonDown(UINT nFlags, CPoint point)
{
	m_iPressedBtn = -1;
	CPoint pKeep = point;

	int nBtns = m_lsBtns.GetSize();
	for (int i = 0; i < nBtns; i++) {
		CRect rcBtn = *m_lsBtns[i];
		if (m_lsBtns[i]->PtInRect(point)) {
			m_iPressedBtn = i;
			break;
		}
	}
	if (m_iPressedBtn >= 0) {
		InvalidateRect(*m_lsBtns[m_iPressedBtn]);
	}
	CDialogEx::OnLButtonDown(nFlags, pKeep);
}
void CAnnotPencilPane::OnLButtonUp(UINT nFlags, CPoint point)
{
	CPoint pKeep = point;
	int iBtn = -1;
	int nBtns = m_lsBtns.GetSize();
	for (int i = 0; i < nBtns; i++) {
		CRect rcBtn = *m_lsBtns[i];
		if (m_lsBtns[i]->PtInRect(point)) {
			iBtn = i;
			break;
		}
	}
	if (iBtn >= 0) {
		if (m_iPressedBtn == iBtn) {
			m_iPressedBtn = -1;
			DoBtnEvent(iBtn);
		}
	}
	else {
		if (m_iPressedBtn >= 0) {
			m_iPressedBtn = -1;
			m_iHoveringBtn = -1;
			Invalidate();
		}
	}

	CDialogEx::OnLButtonUp(nFlags, pKeep);
}
void CAnnotPencilPane::DoBtnEvent(int iBtn)
{
	switch (iBtn)
	{
	case 0:
		OnBnClickedBtnColor1();
		break;
	case 1:
		OnBnClickedBtnColor2();
		break;
	case 2:
		OnBnClickedBtnColor3();
		break;
	case 3:
		OnBnClickedBtnColor4();
		break;
	case 4:
		OnBnClickedBtnColor5();
		break;
	case 5:
		OnBnClickedBtnColor6();
		break;
	case 6:
		OnBnClickedBtnCustomizecolor();
		break;
	default:
		break;
	}
}
void CAnnotPencilPane::OnRButtonDown(UINT nFlags, CPoint point)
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
BOOL CAnnotPencilPane::PtInMainTools(const CPoint& point)
{
	
	return FALSE;
}
BOOL CAnnotPencilPane::PtInBtns(const CPoint& point)
{
	
	return FALSE;
}

void CAnnotPencilPane::OnMouseMove(UINT nFlags, CPoint point)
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



	

	int iOld = m_iHoveringBtn;
	int iHov = -1;
	int nBtns = m_lsBtns.GetSize();
	for (int i = 0; i < nBtns; i++) {
		if (m_lsBtns[i]->PtInRect(point)) {
			iHov = i;
			break;
		}
	}
	m_iHoveringBtn = iHov;
	if (iOld != iHov || (iHov == -1 && iOld != -1)) {
		CRect rcInv;
		rcInv.UnionRect(m_rcCurClr, *m_lsBtns[nBtns - 1]);
		rcInv.InflateRect(2, 2);
		InvalidateRect(rcInv);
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
			ShowWindow(SW_HIDE);
			m_bMouseEnter = FALSE;
		}
	}
	CDialogEx::OnMouseMove(nFlags, point);
}
LRESULT CAnnotPencilPane::OnMouseLeave(WPARAM wParam, LPARAM lParam)
{
	m_uStatus &= (~CBS_OVER);
	m_uStatus &= (~CBS_TRACKING);

	m_bMouseEnter = FALSE;
	return 0;
}
LRESULT CAnnotPencilPane::OnMouseHover(WPARAM wParam, LPARAM lParam)
{
	m_uStatus |= CBS_OVER;


	return 0;
}
BOOL CAnnotPencilPane::DestroyWindow()
{
	
	if (GetCapture() == this)
		ReleaseCapture();

	int nBtns = m_lsBtns.GetSize();
	for (int i = 0; i < nBtns; i++) {
		CRect* p = m_lsBtns.GetAt(i);
		if (p) {
			delete p;
		}
	}
	m_lsBtns.RemoveAll();

	if (m_fontClrTitle.GetSafeHandle())
		m_fontClrTitle.DeleteObject();

	if (m_pBackGround) {
		m_pBackGround->DeleteObject();
		delete m_pBackGround;
	}
	if (m_pCheckIcon) {
		m_pCheckIcon->Release();
		m_pCheckIcon = NULL;
	}
	return CDialogEx::DestroyWindow();
}


void CAnnotPencilPane::OnOK()
{
	CDialogEx::OnOK();
}

void CAnnotPencilPane::OnCancel()
{
	CDialogEx::OnCancel();
}


void CAnnotPencilPane::OnStnClickedStaticIcon()
{
	
}

void CAnnotPencilPane::CheckClrBtn(UINT uID)
{
	
}
BOOL CAnnotPencilPane::IsFillOnly()
{
	int nAnnotType = m_nAnnotType;
	if (m_pAnnot) {
		nAnnotType = m_pAnnot->GetType();
	}
	switch (nAnnotType) {
	case ANNOT_TYPE_LINE:
	case ANNOT_TYPE_SQUARE:
	case ANNOT_TYPE_CIRCLE:
	case ANNOT_TYPE_POLYGON:
	case ANNOT_TYPE_POLYLINE:
	case ANNOT_TYPE_INK:
		return FALSE;
		break;
	default:
		break;
	}
	return TRUE;
}
void CAnnotPencilPane::SetAnnotClr()
{
	m_ctrlSliderOpacity.SetBgClr(m_Color);
	m_ctrlSliderThickness.SetBgClr(m_Color);

	int nAnnotType = m_nAnnotType;
	BOOL bFillClr = IsFillOnly();
	if (m_pAnnot) {
		nAnnotType = m_pAnnot->GetType();
		iAmdEdt_AnnotHandler* pHandler = theApp.GetAnnotHandlerByAnnotType(nAnnotType);
		if (pHandler) {
			bFillClr ? pHandler->SetAnnotFillColor(m_pPageView, m_pAnnot, m_Color)
				:
				pHandler->SetAnnotBorderColor(m_pPageView, m_pAnnot, m_Color);

			DWORD dwFlag = m_pPageView->GetModifyFlags();
			m_pPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_ANNOTS);
			m_pPageView->GetDocument()->SetChanged(TRUE);
		}
	}
	else {
		theApp.SetAnnotCurrentColor(m_nAnnotType, m_Color);
	}
	CAmdEdt_AnnotSetting* pSetting = CAmdEdt_AnnotsModule::GetSettingMgr()->GetSetting(nAnnotType);
	if (pSetting) {
		if (bFillClr) {
			pSetting->m_clrFill = m_Color;
		}
		else {
			pSetting->m_clrBorder = m_Color;
		}

		pSetting->Save(nAnnotType);
	}
	
}
void CAnnotPencilPane::OnBtn(int iBtn)
{
	int n = m_lsBtns.GetSize();
	if (iBtn >= 0 && iBtn < n - 1) {
		m_Color = m_clrs[iBtn].ToCOLORREF();
		SetAnnotClr();
		
		
		
		CRect rcInv = m_rcCurClr;
		rcInv.InflateRect(2, 2);
		InvalidateRect(rcInv);
	}
}
void CAnnotPencilPane::OnBnClickedBtnColor1()
{
	OnBtn(0);
}


void CAnnotPencilPane::OnBnClickedBtnColor2()
{
	OnBtn(1);
}


void CAnnotPencilPane::OnBnClickedBtnColor3()
{
	OnBtn(2);
}


void CAnnotPencilPane::OnBnClickedBtnColor4()
{
	OnBtn(3);
}


void CAnnotPencilPane::OnBnClickedBtnColor5()
{
	OnBtn(4);
}
void CAnnotPencilPane::OnBnClickedBtnColor6()
{
	OnBtn(5);
}


void CAnnotPencilPane::OnBnClickedBtnCustomizecolor()
{
	CRect rcBtn;
	GetDlgItem(IDC_BTN_CUSTOMIZECOLOR)->GetWindowRect(&rcBtn);
	
	CAmdEdt_ColorPanel panel(this, rcBtn, TRUE);
	m_bShowChildWnd = TRUE;
	if (IDOK == panel.DoModal()) {
		m_bShowChildWnd = FALSE;
		m_iHoveringBtn = -1;
		this->SetActiveWindow();
		
		if (panel.m_bTransparent) {
			SetColor(DWORD(-1));
		}
		else {
			SetColor(panel.m_color);
		}

		
		SetAnnotClr();
		CRect rcSel;
		GetDlgItem(IDC_BTN_CURCOLOR)->GetWindowRect(&rcSel);
		this->ScreenToClient(&rcSel);
		InvalidateRect(rcSel);
	}
	m_bShowChildWnd = FALSE;
}
LRESULT CAnnotPencilPane::OnUserMsgComboSelChange(WPARAM wParam, LPARAM lParam) {
	
	int ctrlID = (int)wParam;
	if (ctrlID == IDC_COMBO_OPACITY) {
		int iSel = m_cmbOpacity.GetCurSel();
		if (iSel > -1) {
			m_nOpactiy = m_cmbOpacity.GetItemData(iSel);
			CString cs;
			cs.Format(L"%d", m_nOpactiy *10);
			cs += L"%";
			m_cmbOpacity.m_csTitle = cs;
			m_cmbOpacity.Invalidate();

			CAmdEdt_AnnotSetting* pSetting = CAmdEdt_AnnotsModule::GetSettingMgr()->GetSetting(m_nAnnotType);
			if (pSetting) {
				pSetting->m_fOpacity = (float)m_nOpactiy / 100.f;
				pSetting->Save(m_nAnnotType);
			}
		}
	}
	else if (ctrlID == IDC_COMBO_THICKNESS) {
		int iSel = m_cmbThickness.GetCurSel();
		if (iSel > -1) {
			m_nThickness = m_cmbThickness.GetItemData(iSel);
			CString cs;
			cs.Format(L"%d", m_nThickness);
			
			m_cmbThickness.m_csTitle = cs;
			m_cmbThickness.Invalidate();

			CAmdEdt_AnnotSetting* pSetting = CAmdEdt_AnnotsModule::GetSettingMgr()->GetSetting(m_nAnnotType);
			if (pSetting) {
				pSetting->m_nBorderWidth = m_nThickness;
				pSetting->Save(m_nAnnotType);
			}
		}
	}
	if (this->GetCapture() != this) {
		m_bMouseEnter = TRUE;
		SetCapture();
	}
	return 0;
}
LRESULT CAnnotPencilPane::OnUserMsgComboItemOvering(WPARAM wParam, LPARAM lParam)
{
	int nItem = lParam;
	int nID = wParam;

	if (nItem >= 0) {
		int ctrlID = (int)wParam;
		if (ctrlID == IDC_COMBO_OPACITY) {
			int iSel = m_cmbOpacity.GetCurSel();
			if (iSel > -1) {

			}
		}
		else if (ctrlID == IDC_COMBO_THICKNESS) {
			int iSel = m_cmbThickness.GetCurSel();
			if (iSel > -1) {

			}
		}
	}
	return 0;
}

LRESULT CAnnotPencilPane::OnUserDroplistCanceled(WPARAM wParam, LPARAM lParam)
{
	WORD xPos, yPos;
	xPos = LOWORD(lParam);
	yPos = HIWORD(lParam);
	CRect rcClient;
	this->GetClientRect(rcClient);
	ClientToScreen(&rcClient);
	if (!rcClient.PtInRect(CPoint(xPos, yPos))) {
		if (this->GetCapture() != this) {
			SetCapture();
		}
	}
		
	return 0;
}
LRESULT CAnnotPencilPane::OnUserCancelMode(WPARAM wParam, LPARAM lParam)
{
	CPoint ptScreen(wParam, lParam);
	this->ScreenToClient(&ptScreen);
	CRect rcClient;
	if (!rcClient.PtInRect(ptScreen)) {
		if (this->GetCapture() != this) {
			SetCapture();
		}
	}
	return 0;
}






void CAnnotPencilPane::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	switch (pScrollBar->GetDlgCtrlID())
	{
	case IDC_SLIDER_OPACITY:
	{
		m_nOpactiy = m_ctrlSliderOpacity.GetPos();
		if (0 == (m_nOpactiy % 10)) {
			int iSel = m_nOpactiy / 10;
			if (iSel >= 1) {
				m_cmbOpacity.SetCurSel(iSel-1);
			}
			
		}
		
		CString cs;
		cs.Format(L"%d", m_nOpactiy);
		cs += L"%";
		
		m_cmbOpacity.m_csTitle = cs;
		m_cmbOpacity.SetWindowText(L"");
		m_cmbOpacity.Invalidate();


		if (m_pAnnot) {
			iAmdEdt_AnnotHandler* pHandler = theApp.GetAnnotHandlerByAnnotType(m_pAnnot->GetType());
			if (pHandler) {
				pHandler->SetAnnotOpacity(m_pPageView, m_pAnnot, m_nOpactiy/100.f);

				DWORD dwFlag = m_pPageView->GetModifyFlags();
				m_pPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_ANNOTS);
				m_pPageView->GetDocument()->SetChanged(TRUE);
			}
		}

		CAmdEdt_AnnotSetting* pSetting = CAmdEdt_AnnotsModule::GetSettingMgr()->GetSetting(m_nAnnotType);
		if (pSetting) {
			pSetting->m_fOpacity = (float)m_nOpactiy / 100.f;
			pSetting->Save(m_nAnnotType);
		}
		
	}
	break;
	case IDC_SLIDER_THICKNESS:
	{
		m_nThickness = m_ctrlSliderThickness.GetPos();
		CString cs;
		cs.Format(L"%d", m_nThickness);
		cs += L"pt";

		m_cmbThickness.m_csTitle = cs;
		m_cmbThickness.SetWindowText(L"");
		m_cmbThickness.Invalidate();
		m_ctrlSliderThickness.Invalidate();

		

		CAmdEdt_AnnotSetting* pSetting = CAmdEdt_AnnotsModule::GetSettingMgr()->GetSetting(m_nAnnotType);
		if (pSetting) {
			pSetting->m_nBorderWidth = m_nThickness;
			pSetting->Save(m_nAnnotType);
		}

		if (m_pAnnot) {
			iAmdEdt_AnnotHandler* pHandler = theApp.GetAnnotHandlerByAnnotType(m_pAnnot->GetType());
			if (pHandler) {
				pHandler->SetAnnotBorderWidth(m_pPageView, m_pAnnot, m_nThickness);

				DWORD dwFlag = m_pPageView->GetModifyFlags();
				m_pPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_ANNOTS);
				m_pPageView->GetDocument()->SetChanged(TRUE);
			
			
			}
		}
	}
		
		break;
	default:
		break;
	}

	CDialogEx::OnHScroll(nSBCode, nPos, pScrollBar);
}





CAnnotRectPane::CAnnotRectPane(CWnd* pParent)
	:CDialogEx(IDD, pParent)
{
	m_pBackGround = NULL;
	m_Color = RGB(255, 234, 41);
	m_FillColor = (DWORD)-1;
	m_uToolBtnID = -1;
	m_pAnnot = NULL;
	m_pPageView = NULL;
	m_nAnnotType = ANNOT_TYPE_UNKNOW;
	m_uStatus = 0;
	m_bMouseEnter = FALSE;

	m_nOpactiy = 100;
	m_nThickness = 1;

	m_hParent = pParent->GetSafeHwnd();
	m_bShowChildWnd = FALSE;
	m_pCheckIcon = NULL;
}

CAnnotRectPane::~CAnnotRectPane()
{
	if (m_fontClrTitle.GetSafeHandle())
		m_fontClrTitle.DeleteObject();
}


void CAnnotRectPane::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	
	















	DDX_Control(pDX, IDC_SLIDER_OPACITY, m_ctrlSliderOpacity);
	DDX_Control(pDX, IDC_SLIDER_THICKNESS, m_ctrlSliderThickness);
	
	
		
}

BEGIN_MESSAGE_MAP(CAnnotRectPane, CDialogEx)
	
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
	
	ON_STN_CLICKED(IDC_STATIC_ICON, &CAnnotRectPane::OnStnClickedStaticIcon)
	ON_BN_CLICKED(IDC_BTN_COLOR1, &CAnnotRectPane::OnBnClickedBtnColor1)
	ON_BN_CLICKED(IDC_BTN_COLOR2, &CAnnotRectPane::OnBnClickedBtnColor2)
	ON_BN_CLICKED(IDC_BTN_COLOR3, &CAnnotRectPane::OnBnClickedBtnColor3)
	ON_BN_CLICKED(IDC_BTN_COLOR4, &CAnnotRectPane::OnBnClickedBtnColor4)
	ON_BN_CLICKED(IDC_BTN_COLOR5, &CAnnotRectPane::OnBnClickedBtnColor5)
	ON_BN_CLICKED(IDC_BTN_CUSTOMIZECOLOR, &CAnnotRectPane::OnBnClickedBtnCustomizecolor)

	ON_BN_CLICKED(IDC_BTN_FILLCOLOR1, &CAnnotRectPane::OnBnClickedBtnFillcolor1)
	ON_BN_CLICKED(IDC_BTN_FILLCOLOR2, &CAnnotRectPane::OnBnClickedBtnFillcolor2)
	ON_BN_CLICKED(IDC_BTN_FILLCOLOR3, &CAnnotRectPane::OnBnClickedBtnFillcolor3)
	ON_BN_CLICKED(IDC_BTN_FILLCOLOR4, &CAnnotRectPane::OnBnClickedBtnFillcolor4)
	ON_BN_CLICKED(IDC_BTN_FILLCOLOR5, &CAnnotRectPane::OnBnClickedBtnFillcolor5)
	ON_BN_CLICKED(IDC_BTN_CUSTOMIZEFILLCOLOR, &CAnnotRectPane::OnBnClickedBtnCustomizeFillcolor)

	ON_WM_SHOWWINDOW()
	ON_MESSAGE(UMSG_COMBO_SEL_CHANGE, &CAnnotRectPane::OnUserMsgComboSelChange)
	ON_MESSAGE(UMSG_LISTBOX_ITEM_HOVERING, &CAnnotRectPane::OnUserMsgComboItemOvering)
	ON_MESSAGE(UMSG_DROPLIST_CANCELED, &CAnnotRectPane::OnUserDroplistCanceled)
	ON_MESSAGE(ID_WM_CACELMODE, &CAnnotRectPane::OnUserCancelMode)
	ON_WM_HSCROLL()
	ON_WM_CANCELMODE()
	ON_WM_ACTIVATE()
	ON_MESSAGE(WM_AMD_THEME_CHANGED, &CAnnotRectPane::OnThemeChanged)
END_MESSAGE_MAP()
void CAnnotRectPane::OnCancelMode()
{
	if (m_bShowChildWnd) {
		return;
	}

	if (GetCapture() == this) {
		ReleaseCapture();
	}
	this->ShowWindow(SW_HIDE);
}
void CAnnotRectPane::OnActivate(UINT nState, CWnd* pWndOther, BOOL bMinimized)
{
	CDialogEx::OnActivate(nState, pWndOther, bMinimized);
	if (m_bShowChildWnd) {
		return;
	}
	if (nState == WA_INACTIVE) {
		if (GetCapture() == this) {
			ReleaseCapture();
		}
		this->ShowWindow(SW_HIDE);
	}
}
void CAnnotRectPane::BuildBackground()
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
void CAnnotRectPane::SetColor(COLORREF clr)
{
	m_Color = clr;
	if (clr == (DWORD)-1) {
		int x = 0;
		x++;
	}
	InvalidateRect(m_rcCurClr);
}
void CAnnotRectPane::SetFillColor(COLORREF clr)
{
	m_FillColor = clr;
	InvalidateRect(m_rcCurFillClr);
}

BOOL CAnnotRectPane::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	
	theApp.EnableWindowRoundedCorners(GetSafeHwnd(), DWMWCP_ROUND_A);
	SetWindowPos(NULL, 0, 0, 0, 0,
		SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
	m_fontClrTitle.CreateFont(15, 0, 0, 0, FW_NORMAL, FALSE, FALSE, 0,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, FONT_MAIN_USED);


	
	
	

	

		GetDlgItem(IDC_STATIC_ICON)->ShowWindow(SW_HIDE);

		GetDlgItem(IDC_STATIC_COLOR_TITLE)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_STATIC_FILLCOLOR_TITLE)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_STATIC_OPACITY)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_STATIC_THICKNESS)->ShowWindow(SW_HIDE);

		m_clrs[0] = Color(255, 79, 162, 248);
		m_clrs[1] = Color(255, 33, 209, 31);
		m_clrs[2] = Color(255, 152, 55, 255);
		m_clrs[3] = Color(255, 255, 238, 54);
		m_clrs[4] = Color(255, 255, 165, 0);
		m_clrs[5] = Color(255, 255, 38, 1);
		UINT uIDs[] = { IDC_BTN_COLOR1,IDC_BTN_COLOR2, IDC_BTN_COLOR3,
			IDC_BTN_COLOR4, IDC_BTN_COLOR5, IDC_BTN_COLOR6, IDC_BTN_CUSTOMIZECOLOR };
		int nBtns = sizeof(uIDs) / sizeof(UINT);
		m_lsBtns.SetSize(nBtns);
		for (int i = 0; i < nBtns; i++) {
			CRect rcBtn;
			GetDlgItem(uIDs[i])->GetWindowRect(&rcBtn);
			ScreenToClient(&rcBtn);
			GetDlgItem(uIDs[i])->ShowWindow(SW_HIDE);
			CRect* p = new CRect(rcBtn);
			m_lsBtns.SetAt(i, p);
		}

		GetDlgItem(IDC_BTN_CURCOLOR)->GetWindowRect(&m_rcCurClr);
		ScreenToClient(&m_rcCurClr);


		m_Fillclrs[0] = Color(255, 79, 162, 248);
		m_Fillclrs[1] = Color(255, 33, 209, 31);
		m_Fillclrs[2] = Color(255, 152, 55, 255);
		m_Fillclrs[3] = Color(255, 255, 238, 54);
		m_Fillclrs[4] = Color(255, 255, 165, 0);
		m_Fillclrs[5] = Color(255, 255, 38, 1);
		UINT uFillIDs[] = { IDC_BTN_FILLCOLOR1,IDC_BTN_FILLCOLOR2, IDC_BTN_FILLCOLOR3,
			IDC_BTN_FILLCOLOR4, IDC_BTN_FILLCOLOR5, IDC_BTN_FILLCOLOR6, IDC_BTN_CUSTOMIZEFILLCOLOR };
		nBtns = sizeof(uFillIDs) / sizeof(UINT);
		m_lsFillBtns.SetSize(nBtns);
		for (int i = 0; i < nBtns; i++) {
			CRect rcBtn;
			GetDlgItem(uFillIDs[i])->GetWindowRect(&rcBtn);
			ScreenToClient(&rcBtn);
			GetDlgItem(uFillIDs[i])->ShowWindow(SW_HIDE);
			CRect* p = new CRect(rcBtn);
			m_lsFillBtns.SetAt(i, p);
		}
		GetDlgItem(IDC_BTN_CURFILLCOLOR)->GetWindowRect(&m_rcCurFillClr);
		ScreenToClient(&m_rcCurFillClr);


		m_pCheckIcon = CSkinMgr::Get()->LoadAnnotClrPaneCheckedIcon(16, 12);


		GetDlgItem(IDC_BTN_CURCOLOR)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_BTN_CURFILLCOLOR)->ShowWindow(SW_HIDE);

	m_ctrlSliderOpacity.m_bOpacityMode = TRUE;
	m_ctrlSliderOpacity.SetBgClr(m_Color);
	m_ctrlSliderOpacity.SetBackColor(CSkinMgr::Get()->m_clrFloatPaneBg.ToCOLORREF());
	m_ctrlSliderOpacity.SetThumbRingColor(CSkinMgr::Get()->m_clrAccent.ToCOLORREF());
	m_ctrlSliderThickness.SetBgClr(m_Color);
	m_ctrlSliderThickness.SetBackColor(CSkinMgr::Get()->m_clrFloatPaneBg.ToCOLORREF());
	m_ctrlSliderThickness.SetThumbRingColor(CSkinMgr::Get()->m_clrAccent.ToCOLORREF());

	CRect rcOp;
	GetDlgItem(IDC_STATIC_CMB_OPACITY)->GetWindowRect(&rcOp);
	ScreenToClient(&rcOp);
	GetDlgItem(IDC_STATIC_CMB_OPACITY)->ShowWindow(SW_HIDE);
	if (!m_cmbOpacity.Create(WS_CHILD | WS_VISIBLE | CBS_DROPDOWNLIST | CBS_OWNERDRAWVARIABLE | CBS_HASSTRINGS,
		rcOp, this, IDC_COMBO_OPACITY)) {
		return -1;
	}
	rcOp.bottom += 240;
	m_cmbOpacity.LoadColorsFromSkinMgr();
	m_cmbOpacity.SetBoxHeight(24);
	m_cmbOpacity.EnableWindow(TRUE);
	m_cmbOpacity.MoveWindow(&rcOp);
	m_cmbOpacity.SetDroppedWidth(rcOp.Width() + 24);
	m_cmbOpacity.SetHooks();
	m_cmbOpacity.ShowWindow(SW_SHOW);
	m_ctrlSliderOpacity.SetRange(0, 100);


	if (m_cmbOpacity.GetSafeHwnd()) {
		for (int i = 0; i < 10; i++) {
			CString cs;
			cs.Format(L"%d", (i + 1) * 10);
			cs += L"%";
			int nItem = m_cmbOpacity.AddString(cs);
			m_cmbOpacity.SetItemData(nItem, (DWORD_PTR)(i + 1));
		}

	}

	CRect rcThickness;
	GetDlgItem(IDC_STATIC_CMB_THICKNESS)->GetWindowRect(&rcThickness);
	ScreenToClient(&rcThickness);
	GetDlgItem(IDC_STATIC_CMB_THICKNESS)->ShowWindow(SW_HIDE);
	if (!m_cmbThickness.Create(WS_CHILD | WS_VISIBLE | CBS_DROPDOWNLIST | CBS_OWNERDRAWVARIABLE | CBS_HASSTRINGS,
		rcThickness, this, IDC_COMBO_THICKNESS)) {
		return -1;
	}
	rcThickness.bottom += 240;
	m_cmbThickness.LoadColorsFromSkinMgr();
	m_cmbThickness.SetBoxHeight(24);
	m_cmbThickness.EnableWindow(TRUE);
	m_cmbThickness.MoveWindow(&rcThickness);
	m_cmbThickness.SetDroppedWidth(rcThickness.Width() + 24);
	m_cmbThickness.SetHooks();
	m_cmbThickness.ShowWindow(SW_SHOW);

	if (m_cmbThickness.GetSafeHwnd()) {
		for (int i = 0; i < 32; i++) {
			CString cs;
			cs.Format(L"%d", (i + 1));
			cs += L"pt";
			int nItem = m_cmbThickness.AddString(cs);
			m_cmbThickness.SetItemData(nItem, (DWORD_PTR)(i + 1));
		}
		
	}
	m_ctrlSliderThickness.SetRange(1, 32);

	return TRUE;
}

void CAnnotRectPane::DrawBackground(CDC* pCmpDC, CDC* pDC, const CRect& rcDest, int xSrc, int ySrc)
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
void CAnnotRectPane::OnPaint()
{
	CPaintDC dc(this); 

	CRect rcClient;
	GetClientRect(rcClient);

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
	pSkinMgr->FilleRect(g, rcClient, pSkinMgr->m_clrFloatPaneBg);

	
	


	CRect rcBorder = rcClient;
	rcBorder.DeflateRect(1, 1, 1, 1);
	CSkinMgr::DrawRoundRect(g, rcBorder, 8, 1,
		pSkinMgr->m_clrFloatPaneBorder, TRUE, pSkinMgr->m_clrAnnotToolBtnQuickPaneBg);


	CRgn rgn;
	rgn.CreateRoundRectRgn(rcBorder.left, rcBorder.top, rcBorder.right, rcBorder.bottom, 21, 21);
	CBrush br;
	br.CreateSolidBrush(pSkinMgr->m_clrAnnotToolBtnQuickPaneBg.ToCOLORREF());
	memDC.FillRgn(&rgn, &br);
	br.DeleteObject();
	rgn.DeleteObject();

	
	CRect rcTitle;
	GetDlgItem(IDC_STATIC_COLOR_TITLE)->GetWindowRect(&rcTitle);
	ScreenToClient(&rcTitle);
	RectF rf;
	rf.X = rcTitle.left;
	rf.Y = rcTitle.top;
	rf.Width = rcTitle.Width();
	rf.Height = rcTitle.Height();
	CString csTitle;
	GetDlgItem(IDC_STATIC_COLOR_TITLE)->GetWindowText(csTitle);
	CSkinMgr::DrawText(g, csTitle, rf, FALSE, FALSE, TRUE, pSkinMgr->m_clrText61, pSkinMgr->m_csFontMain, 12 * 0.75f, FontStyleRegular);

	GetDlgItem(IDC_STATIC_FILLCOLOR_TITLE)->GetWindowRect(&rcTitle);
	ScreenToClient(&rcTitle);;
	rf.X = rcTitle.left;
	rf.Y = rcTitle.top;
	rf.Width = rcTitle.Width();
	rf.Height = rcTitle.Height();
	GetDlgItem(IDC_STATIC_FILLCOLOR_TITLE)->GetWindowText(csTitle);
	CSkinMgr::DrawText(g, csTitle, rf, FALSE, FALSE, TRUE, pSkinMgr->m_clrText61, pSkinMgr->m_csFontMain, 12 * 0.75f, FontStyleRegular);


	GetDlgItem(IDC_STATIC_OPACITY)->GetWindowRect(&rcTitle);
	ScreenToClient(&rcTitle);;
	rf.X = rcTitle.left;
	rf.Y = rcTitle.top;
	rf.Width = rcTitle.Width();
	rf.Height = rcTitle.Height();
	GetDlgItem(IDC_STATIC_OPACITY)->GetWindowText(csTitle);
	CSkinMgr::DrawText(g, csTitle, rf, FALSE, FALSE, TRUE, pSkinMgr->m_clrText61, pSkinMgr->m_csFontMain, 12 * 0.75f, FontStyleRegular);


	GetDlgItem(IDC_STATIC_THICKNESS)->GetWindowRect(&rcTitle);
	ScreenToClient(&rcTitle);
	rf.X = rcTitle.left;
	rf.Y = rcTitle.top;
	rf.Width = rcTitle.Width();
	rf.Height = rcTitle.Height();
	GetDlgItem(IDC_STATIC_THICKNESS)->GetWindowText(csTitle);
	CSkinMgr::DrawText(g, csTitle, rf, FALSE, FALSE, TRUE, pSkinMgr->m_clrText61, pSkinMgr->m_csFontMain, 12 * 0.75f, FontStyleRegular);


	
	
	{
		if (m_Color == (DWORD)-1) {
			CBrush* pOldBr = (CBrush*)memDC.SelectStockObject(NULL_BRUSH);
			CPen pen;
			pen.CreatePen(PS_SOLID, 1, pSkinMgr->m_clrDlgSep.ToCOLORREF());
			CPen* pOldPen = memDC.SelectObject(&pen);
			memDC.RoundRect(&m_rcCurClr, CPoint(6, 6));
			CRect rcInner = m_rcCurClr;
			rcInner.DeflateRect(6, 6);
			GraphicsPath line;
			line.AddLine(rcInner.left, rcInner.bottom, rcInner.right, rcInner.top);
			Pen pen2(Color(255, 205, 0, 0), 2);
			g.DrawPath(&pen2, &line);

			memDC.SelectObject(pOldPen);
			memDC.SelectObject(pOldBr);

		}
		else {
			Color clrCur;
			clrCur.SetFromCOLORREF(m_Color);
			_DrawColorBtn(g, m_rcCurClr, clrCur, 0, clrCur, 0);
			if (m_pCheckIcon) {
				int left = m_rcCurClr.left + (m_rcCurClr.Width() - m_pCheckIcon->GetWidth()) / 2;
				int top = m_rcCurClr.top + (m_rcCurClr.Height() - m_pCheckIcon->GetHeight()) / 2;
				pWinDC->SetDIBits(m_pCheckIcon, left, top);
			}
		}

		
		int x = m_rcCurClr.right + ((m_lsBtns[0]->left) - m_rcCurClr.right) / 2;
		int y = m_rcCurClr.top;
		int y2 = m_rcCurClr.bottom;
		Gdiplus::Pen pen(Color(105, 198, 198, 198), 1);
		pen.SetStartCap(Gdiplus::LineCapRound); 
		pen.SetEndCap(Gdiplus::LineCapRound);   
		g.DrawLine(&pen, x, y, x, y2);

		
		int nBtns = m_lsBtns.GetSize() - 1;
		for (int i = 0; i < nBtns; i++) {
			_DrawColorBtn(g, *m_lsBtns.GetAt(i), m_clrs[i], m_iHoveringBtn == i, pSkinMgr->m_clrAnnotContextPaneBtnHovering, FALSE);

		}
		
		x = (m_lsBtns[5]->right) + ((m_lsBtns[6]->left) - m_lsBtns[5]->right) / 2;
		y = m_lsBtns[5]->top;
		y2 = m_lsBtns[5]->bottom;
		g.DrawLine(&pen, x, y, x, y2);

		
		{
			
			
			int nBtns = m_lsBtns.GetSize();
			CRect rcNew = *(m_lsBtns[nBtns - 1]);
			LinearGradientBrush linGrBrush1(
				Point(rcNew.left, rcNew.top),
				Point(rcNew.left + rcNew.Width() / 2, rcNew.top + rcNew.Height() / 2),
				Color(255, 71, 230, 109),
				Color(255, 194, 215, 42));

			
			LinearGradientBrush linGrBrush2(
				Point(rcNew.left, rcNew.top + rcNew.Height() / 2 + 1),
				Point(rcNew.left + rcNew.Width() / 2, rcNew.bottom - 1),
				Color(255, 194, 215, 42),
				Color(255, 255, 141, 78));
			LinearGradientBrush linGrBrush3(
				Point(rcNew.left + rcNew.Width() / 2, rcNew.top),
				Point(rcNew.right, rcNew.top + rcNew.Height() / 2),
				Color(255, 55, 193, 211),
				Color(255, 181, 124, 228));
			LinearGradientBrush linGrBrush4(
				Point(rcNew.left + rcNew.Width() / 2, rcNew.top + rcNew.Height() / 2),
				Point(rcNew.right, rcNew.bottom - 1),
				Color(255, 181, 124, 228),
				Color(255, 254, 113, 178));

			
		
			CRect rc(rcNew.left, rcNew.top, rcNew.left + rcNew.Width() / 2, rcNew.top + rcNew.Height() / 2);
			
			RectF rf;
			rf.X = rc.left;
			rf.Y = rc.top;
			rf.Width = rc.Width();
			rf.Height = rc.Height();
			g.FillRectangle(&linGrBrush1, rf);
			
			rc = CRect(rcNew.left, rcNew.top + rcNew.Height() / 2, rcNew.left + rcNew.Width() / 2, rcNew.bottom - 1);
			rf.X = rc.left;
			rf.Y = rc.top;
			rf.Width = rc.Width();
			rf.Height = rc.Height();
			g.FillRectangle(&linGrBrush2, rf);
			
			rc = CRect(rcNew.left + rcNew.Width() / 2, rcNew.top, rcNew.right - 1, rcNew.top + rcNew.Height() / 2);
			rf.X = rc.left;
			rf.Y = rc.top;
			rf.Width = rc.Width();
			rf.Height = rc.Height();
			g.FillRectangle(&linGrBrush3, rf);
			
			rc = CRect(rcNew.left + rcNew.Width() / 2, rcNew.top + rcNew.Height() / 2, rcNew.right - 1, rcNew.bottom - 1);
			rf.X = rc.left;
			rf.Y = rc.top;
			rf.Width = rc.Width();
			rf.Height = rc.Height();
			g.FillRectangle(&linGrBrush4, rf);
			rcNew.InflateRect(1, 1);
			CSkinMgr::DrawRoundRect(g, rcNew, 8, 1,
				Color(255, 255, 255, 255), FALSE, Color(255, 255, 255, 255));
			if (m_iHoveringBtn == (nBtns - 1)) {
				rcNew.InflateRect(1, 1);
				CSkinMgr::DrawRoundRect(g, rcNew, 8, 4,
					pSkinMgr->m_clrAnnotContextPaneBtnHovering, FALSE, pSkinMgr->m_clrAnnotContextPaneBtnHovering);
			}
		}
	}

	
	{
		if (m_FillColor == (DWORD)-1) {
			CBrush* pOldBr = (CBrush*)memDC.SelectStockObject(NULL_BRUSH);
			CPen pen;
			pen.CreatePen(PS_SOLID, 1, pSkinMgr->m_clrDlgSep.ToCOLORREF());
			CPen* pOldPen = memDC.SelectObject(&pen);
			memDC.RoundRect(&m_rcCurFillClr, CPoint(6, 6));
			CRect rcInner = m_rcCurFillClr;
			rcInner.DeflateRect(6, 6);
			GraphicsPath line;
			line.AddLine(rcInner.left, rcInner.bottom, rcInner.right, rcInner.top);
			Pen pen2(Color(255, 205, 0, 0), 2);
			g.DrawPath(&pen2, &line);

			memDC.SelectObject(pOldPen);
			memDC.SelectObject(pOldBr);

		}
		else {
			Color clrCur;
			clrCur.SetFromCOLORREF(m_FillColor);
			_DrawColorBtn(g, m_rcCurFillClr, clrCur, 0, clrCur, 0);
			if (m_pCheckIcon) {
				int left = m_rcCurFillClr.left + (m_rcCurFillClr.Width() - m_pCheckIcon->GetWidth()) / 2;
				int top = m_rcCurFillClr.top + (m_rcCurFillClr.Height() - m_pCheckIcon->GetHeight()) / 2;
				pWinDC->SetDIBits(m_pCheckIcon, left, top);
			}
		}

		
		int x = m_rcCurFillClr.right + ((m_lsBtns[0]->left) - m_rcCurFillClr.right) / 2;
		int y = m_rcCurFillClr.top;
		int y2 = m_rcCurFillClr.bottom;
		Gdiplus::Pen pen(Color(105, 198, 198, 198), 1);
		pen.SetStartCap(Gdiplus::LineCapRound); 
		pen.SetEndCap(Gdiplus::LineCapRound);   
		g.DrawLine(&pen, x, y, x, y2);

		
		int nBtns = m_lsFillBtns.GetSize() - 1;
		for (int i = 0; i < nBtns; i++) {
			_DrawColorBtn(g, *m_lsFillBtns.GetAt(i), m_Fillclrs[i], m_iFillHoveringBtn == i, pSkinMgr->m_clrAnnotContextPaneBtnHovering, FALSE);

		}
		
		x = (m_lsFillBtns[5]->right) + ((m_lsFillBtns[6]->left) - m_lsFillBtns[5]->right) / 2;
		y = m_lsFillBtns[5]->top;
		y2 = m_lsFillBtns[5]->bottom;
		g.DrawLine(&pen, x, y, x, y2);

		
		{
			
			
			int nBtns = m_lsFillBtns.GetSize();
			CRect rcNew = *(m_lsFillBtns[nBtns - 1]);
			LinearGradientBrush linGrBrush1(
				Point(rcNew.left, rcNew.top),
				Point(rcNew.left + rcNew.Width() / 2, rcNew.top + rcNew.Height() / 2),
				Color(255, 71, 230, 109),
				Color(255, 194, 215, 42));

			
			LinearGradientBrush linGrBrush2(
				Point(rcNew.left, rcNew.top + rcNew.Height() / 2 + 1),
				Point(rcNew.left + rcNew.Width() / 2, rcNew.bottom - 1),
				Color(255, 194, 215, 42),
				Color(255, 255, 141, 78));
			LinearGradientBrush linGrBrush3(
				Point(rcNew.left + rcNew.Width() / 2, rcNew.top),
				Point(rcNew.right, rcNew.top + rcNew.Height() / 2),
				Color(255, 55, 193, 211),
				Color(255, 181, 124, 228));
			LinearGradientBrush linGrBrush4(
				Point(rcNew.left + rcNew.Width() / 2, rcNew.top + rcNew.Height() / 2),
				Point(rcNew.right, rcNew.bottom - 1),
				Color(255, 181, 124, 228),
				Color(255, 254, 113, 178));

			
		
			CRect rc(rcNew.left, rcNew.top, rcNew.left + rcNew.Width() / 2, rcNew.top + rcNew.Height() / 2);
			
			RectF rf;
			rf.X = rc.left;
			rf.Y = rc.top;
			rf.Width = rc.Width();
			rf.Height = rc.Height();
			g.FillRectangle(&linGrBrush1, rf);
			
			rc = CRect(rcNew.left, rcNew.top + rcNew.Height() / 2, rcNew.left + rcNew.Width() / 2, rcNew.bottom - 1);
			rf.X = rc.left;
			rf.Y = rc.top;
			rf.Width = rc.Width();
			rf.Height = rc.Height();
			g.FillRectangle(&linGrBrush2, rf);
			
			rc = CRect(rcNew.left + rcNew.Width() / 2, rcNew.top, rcNew.right - 1, rcNew.top + rcNew.Height() / 2);
			rf.X = rc.left;
			rf.Y = rc.top;
			rf.Width = rc.Width();
			rf.Height = rc.Height();
			g.FillRectangle(&linGrBrush3, rf);
			
			rc = CRect(rcNew.left + rcNew.Width() / 2, rcNew.top + rcNew.Height() / 2, rcNew.right - 1, rcNew.bottom - 1);
			rf.X = rc.left;
			rf.Y = rc.top;
			rf.Width = rc.Width();
			rf.Height = rc.Height();
			g.FillRectangle(&linGrBrush4, rf);
			rcNew.InflateRect(1, 1);
			CSkinMgr::DrawRoundRect(g, rcNew, 8, 1,
				Color(255, 255, 255, 255), FALSE, Color(255, 255, 255, 255));
			if (m_iFillHoveringBtn == (nBtns - 1)) {
				rcNew.InflateRect(1, 1);
				CSkinMgr::DrawRoundRect(g, rcNew, 8, 4,
					pSkinMgr->m_clrAnnotContextPaneBtnHovering, FALSE, pSkinMgr->m_clrAnnotContextPaneBtnHovering);
			}
		}
	}
	


	
	
	pWinDC->Release();

	














	dc.FillSolidRect(rcClient.left, rcClient.top, rcClient.Width(), rcClient.Height(), RGB(255, 255, 255));
	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);

	memBmp.DeleteObject();
	memDC.DeleteDC();
}

BOOL CAnnotRectPane::OnEraseBkgnd(CDC* pDC)
{
	CRect rc;
	GetClientRect(&rc);
	pDC->FillSolidRect(&rc, CSkinMgr::Get()->m_clrFloatPaneBg.ToCOLORREF());
	return TRUE;
}
HBRUSH CAnnotRectPane::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
{
	if (nCtlColor == CTLCOLOR_DLG) {
		pDC->SetBkColor(CSkinMgr::Get()->m_clrFloatPaneBg.ToCOLORREF());
		return _PaneBgBrush();
	}
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	HBRUSH hbr = CDialogEx::OnCtlColor(pDC, pWnd, nCtlColor);
	UINT uID = pWnd->GetDlgCtrlID();
	CRect rcClient;
	pWnd->GetClientRect(rcClient);
	if (nCtlColor == CTLCOLOR_STATIC) {

		pDC->FillSolidRect(rcClient, pSkinMgr->m_clrAnnotContextPaneBg.ToCOLORREF());
		pDC->SetTextColor(pSkinMgr->m_clrText61.ToCOLORREF());
	}

	return (HBRUSH)::GetStockObject(WHITE_BRUSH);
}
void CAnnotRectPane::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);

}
void CAnnotRectPane::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	if (nChar == VK_ESCAPE) {
		if (GetCapture() == this)
			ReleaseCapture();
		this->ShowWindow(SW_HIDE);
		return;
	}

	CDialogEx::OnKeyDown(nChar, nRepCnt, nFlags);
}

BOOL CAnnotRectPane::PreTranslateMessage(MSG* pMsg)
{
	if (WM_SYSKEYDOWN == pMsg->message && pMsg->wParam == VK_MENU) {
		return TRUE;
	}
	

	if (WM_KEYDOWN == pMsg->message || WM_CHAR == pMsg->message)
	{
		








		pMsg->hwnd = m_hParent;
		return FALSE;
	}
	return CDialogEx::PreTranslateMessage(pMsg);
}
void CAnnotRectPane::OnShowWindow(BOOL bShow, UINT nStatus)
{
	CDialogEx::OnShowWindow(bShow, nStatus);

	BuildBackground();
	if (bShow) {
	
	
	
	}
	else {
		if (GetCapture() == this) {
			ReleaseCapture();
		}
		m_bMouseEnter = FALSE;
	}

	if (bShow) {
		if (NULL == m_pAnnot) {
			CAmdEdt_AnnotSetting* pSetting = CAmdEdt_AnnotsModule::GetSettingMgr()->GetSetting(m_nAnnotType);
			if (pSetting) {
				SetColor(pSetting->m_clrBorder);
				SetFillColor(pSetting->m_clrFill);

				int nOpactity = pSetting->m_fOpacity * 100.f;
				if (0 == nOpactity % 10) {
					int iSel = nOpactity / 10;
					if (iSel > 0) {
						m_cmbOpacity.SetCurSel(iSel - 1);
						CString csOp;
						csOp.Format(L"%d%%", nOpactity);
						m_cmbOpacity.m_csTitle = csOp;
					}
					else {
						m_cmbOpacity.m_csTitle = L"0%";
					}
				}
				else {
					CString cs;
					cs.Format(L"%d", nOpactity);
					cs += L"%";
					m_cmbOpacity.m_csTitle = cs;
				}
				m_nOpactiy = nOpactity;

				m_nThickness = pSetting->m_nBorderWidth;
				int iSel = m_nThickness - 1;
				if (iSel >= 0) {
					m_cmbThickness.SetCurSel(iSel);
				}

				CString cs;
				cs.Format(L"%d", m_nThickness);
				cs += L"pt";
				m_cmbThickness.m_csTitle = cs;

			}
			else {
				m_nOpactiy = 100;
				m_cmbOpacity.SetCurSel(9);
				m_cmbOpacity.m_csTitle = L"100%";
			}
		}
		else {
			unsigned int c = (unsigned int)-1;
			m_pAnnot->GetColor(c);
			m_Color = c;
			SetColor(m_Color);
			c = (unsigned int)-1;
			m_pAnnot->GetFillColor(c);
			m_FillColor = c;
			SetFillColor(m_FillColor);

			float op = m_pAnnot->GetOpacity();
			int o = op * 100;
			m_nOpactiy = o;
			int w = m_pAnnot->GetBorderWidth();
			m_nThickness = w;

			CString cs;
			cs.Format(L"%d", o);
			cs += L"%";
			m_cmbOpacity.m_csTitle = cs;

			cs.Format(L"%d", m_nThickness);
			cs += L"pt";
			m_cmbThickness.m_csTitle = cs;
		}

		m_ctrlSliderOpacity.SetPos(m_nOpactiy);
		m_ctrlSliderThickness.SetPos(m_nThickness);
	}
	
}


void CAnnotRectPane::OnLButtonDown(UINT nFlags, CPoint point)
{
	m_iPressedBtn = -1;
	m_iFillPressedBtn = -1;
	CPoint pKeep = point;

	int nBtns = m_lsBtns.GetSize();
	for (int i = 0; i < nBtns; i++) {
		CRect rcBtn = *m_lsBtns[i];
		if (m_lsBtns[i]->PtInRect(point)) {
			m_iPressedBtn = i;
			break;
		}
	}
	if (m_iPressedBtn >= 0) {
		InvalidateRect(*m_lsBtns[m_iPressedBtn]);
	}
	nBtns = m_lsFillBtns.GetSize();
	for (int i = 0; i < nBtns; i++) {
		CRect rcBtn = *m_lsFillBtns[i];
		if (m_lsFillBtns[i]->PtInRect(point)) {
			m_iFillPressedBtn = i;
			break;
		}
	}
	if (m_iFillPressedBtn >= 0) {
		InvalidateRect(*m_lsFillBtns[m_iFillPressedBtn]);
	}
	CDialogEx::OnLButtonDown(nFlags, pKeep);
}
void CAnnotRectPane::OnLButtonUp(UINT nFlags, CPoint point)
{
	CPoint pKeep = point;
	int iBtn = -1;
	int nBtns = m_lsBtns.GetSize();
	for (int i = 0; i < nBtns; i++) {
		CRect rcBtn = *m_lsBtns[i];
		if (m_lsBtns[i]->PtInRect(point)) {
			iBtn = i;
			break;
		}
	}
	if (iBtn >= 0) {
		if (m_iPressedBtn == iBtn) {
			m_iPressedBtn = -1;
			DoBtnEvent(iBtn);
		}
	}
	else {
		if (m_iPressedBtn >= 0) {
			m_iPressedBtn = -1;
			m_iHoveringBtn = -1;
			Invalidate();
		}
	}
	nBtns = m_lsFillBtns.GetSize();
	for (int i = 0; i < nBtns; i++) {
		CRect rcBtn = *m_lsFillBtns[i];
		if (m_lsFillBtns[i]->PtInRect(point)) {
			iBtn = i;
			break;
		}
	}
	if (iBtn >= 0) {
		if (m_iFillPressedBtn == iBtn) {
			m_iFillPressedBtn = -1;
			DoFillBtnEvent(iBtn);
		}
	}
	else {
		if (m_iFillPressedBtn >= 0) {
			m_iFillPressedBtn = -1;
			m_iFillHoveringBtn = -1;
			Invalidate();
		}
	}
}
void CAnnotRectPane::OnRButtonDown(UINT nFlags, CPoint point)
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
BOOL CAnnotRectPane::PtInMainTools(const CPoint& point)
{
	
	return FALSE;
}
BOOL CAnnotRectPane::PtInBtns(const CPoint& point)
{
	
	return FALSE;
}

void CAnnotRectPane::OnMouseMove(UINT nFlags, CPoint point)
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
	{
		int iOld = m_iHoveringBtn;
		int iHov = -1;
		int nBtns = m_lsBtns.GetSize();
		for (int i = 0; i < nBtns; i++) {
			if (m_lsBtns[i]->PtInRect(point)) {
				iHov = i;
				break;
			}
		}
		m_iHoveringBtn = iHov;
		if (iOld != iHov || (iHov == -1 && iOld != -1)) {
			CRect rcInv;
			rcInv.UnionRect(m_rcCurClr, *m_lsBtns[nBtns - 1]);
			rcInv.InflateRect(2, 2);
			InvalidateRect(rcInv);
		}
	}
	{
		int iOld = m_iFillHoveringBtn;
		int iHov = -1;
		int nBtns = m_lsFillBtns.GetSize();
		for (int i = 0; i < nBtns; i++) {
			if (m_lsFillBtns[i]->PtInRect(point)) {
				iHov = i;
				break;
			}
		}
		m_iFillHoveringBtn = iHov;
		if (iOld != iHov || (iHov == -1 && iOld != -1)) {
			CRect rcInv;
			rcInv.UnionRect(m_rcCurFillClr, *m_lsFillBtns[nBtns - 1]);
			rcInv.InflateRect(2, 2);
			InvalidateRect(rcInv);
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
			ShowWindow(SW_HIDE);
			m_bMouseEnter = FALSE;
		}
	}
	CDialogEx::OnMouseMove(nFlags, point);
}
LRESULT CAnnotRectPane::OnMouseLeave(WPARAM wParam, LPARAM lParam)
{
	m_uStatus &= (~CBS_OVER);
	m_uStatus &= (~CBS_TRACKING);
	
	m_bMouseEnter = FALSE;
	return 0;
}
LRESULT CAnnotRectPane::OnMouseHover(WPARAM wParam, LPARAM lParam)
{
	m_uStatus |= CBS_OVER;
	

	return 0;
}
BOOL CAnnotRectPane::DestroyWindow()
{
	
	if (GetCapture() == this)
		ReleaseCapture();

	if (m_fontClrTitle.GetSafeHandle())
		m_fontClrTitle.DeleteObject();

	if (m_pBackGround) {
		m_pBackGround->DeleteObject();
		delete m_pBackGround;
	}
	int nBtns = m_lsBtns.GetSize();
	for (int i = 0; i < nBtns; i++) {
		CRect* p = m_lsBtns[i];
		if (p) {
			delete p;
		}
	}
	m_lsBtns.RemoveAll();

	nBtns = m_lsFillBtns.GetSize();
	for (int i = 0; i < nBtns; i++) {
		CRect* p = m_lsFillBtns[i];
		if (p) {
			delete p;
		}
	}
	m_lsFillBtns.RemoveAll();

	if (m_pCheckIcon) {
		m_pCheckIcon->Release();
		m_pCheckIcon = NULL;
	}
	return CDialogEx::DestroyWindow();
}


void CAnnotRectPane::OnOK()
{
	CDialogEx::OnOK();
}

void CAnnotRectPane::OnCancel()
{
	CDialogEx::OnCancel();
}


void CAnnotRectPane::OnStnClickedStaticIcon()
{
	
}

void CAnnotRectPane::CheckClrBtn(UINT uID)
{
	
}
void CAnnotRectPane::CheckFillClrBtn(UINT uID)
{
	
}

void CAnnotRectPane::SetAnnotClr()
{
	m_ctrlSliderOpacity.SetBgClr(m_Color);
	m_ctrlSliderThickness.SetBgClr(m_Color);
	int nAnnotType = m_nAnnotType;
	if (m_pAnnot) {
		nAnnotType = m_pAnnot->GetType();
		iAmdEdt_AnnotHandler* pHandler = theApp.GetAnnotHandlerByAnnotType(nAnnotType);
		if (pHandler) {
			pHandler->SetAnnotBorderColor(m_pPageView, m_pAnnot, m_Color);
			DWORD dwFlag = m_pPageView->GetModifyFlags();
			m_pPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_ANNOTS);
			m_pPageView->GetDocument()->SetChanged(TRUE);
		}
	}
	else {
		theApp.SetAnnotCurrentColor(m_nAnnotType, m_Color);
	}
	CAmdEdt_AnnotSetting* pSetting = CAmdEdt_AnnotsModule::GetSettingMgr()->GetSetting(nAnnotType);
	if (pSetting) {
		pSetting->m_clrBorder = m_Color;
		pSetting->Save(nAnnotType);
	}
}
void CAnnotRectPane::SetAnnotFillClr()
{
	m_ctrlSliderOpacity.SetBgClr(m_Color);
	m_ctrlSliderThickness.SetBgClr(m_Color);
	int nAnnotType = m_nAnnotType;
	if (m_pAnnot) {
		nAnnotType = m_pAnnot->GetType();
		iAmdEdt_AnnotHandler* pHandler = theApp.GetAnnotHandlerByAnnotType(nAnnotType);
		if (pHandler) {
			pHandler->SetAnnotFillColor(m_pPageView, m_pAnnot, m_FillColor);

			DWORD dwFlag = m_pPageView->GetModifyFlags();
			m_pPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_ANNOTS);
			m_pPageView->GetDocument()->SetChanged(TRUE);
		}
	}
	else {
	
	}
	CAmdEdt_AnnotSetting* pSetting = CAmdEdt_AnnotsModule::GetSettingMgr()->GetSetting(nAnnotType);
	if (pSetting) {
		pSetting->m_clrFill = m_FillColor;
		pSetting->Save(nAnnotType);
	}
}

void CAnnotRectPane::OnBtn(int iBtn)
{
	int n = m_lsBtns.GetSize();
	if (iBtn >= 0 && iBtn < n - 1) {
		m_Color = m_clrs[iBtn].ToCOLORREF();
		SetAnnotClr();
		
		
		
		CRect rcInv = m_rcCurClr;
		rcInv.InflateRect(2, 2);
		InvalidateRect(rcInv);
	}
}
void CAnnotRectPane::DoBtnEvent(int iBtn)
{
	switch (iBtn)
	{
	case 0:
		OnBnClickedBtnColor1();
		break;
	case 1:
		OnBnClickedBtnColor2();
		break;
	case 2:
		OnBnClickedBtnColor3();
		break;
	case 3:
		OnBnClickedBtnColor4();
		break;
	case 4:
		OnBnClickedBtnColor5();
		break;
	case 5:
		OnBnClickedBtnColor6();
		break;
	case 6:
		OnBnClickedBtnCustomizecolor();
		break;
	default:
		break;
	}
}
void CAnnotRectPane::OnBnClickedBtnColor1()
{
	OnBtn(0);
}


void CAnnotRectPane::OnBnClickedBtnColor2()
{
	OnBtn(1);
}


void CAnnotRectPane::OnBnClickedBtnColor3()
{
	OnBtn(2);
}


void CAnnotRectPane::OnBnClickedBtnColor4()
{
	OnBtn(3);
}


void CAnnotRectPane::OnBnClickedBtnColor5()
{
	OnBtn(4);
}
void CAnnotRectPane::OnBnClickedBtnColor6()
{
	OnBtn(5);
}


void CAnnotRectPane::OnBnClickedBtnCustomizecolor()
{
	CRect rcBtn;
	GetDlgItem(IDC_BTN_CUSTOMIZECOLOR)->GetWindowRect(&rcBtn);
	
	CAmdEdt_ColorPanel panel(this, rcBtn, TRUE);
	m_bShowChildWnd = TRUE;
	if (IDOK == panel.DoModal()) {
		m_bShowChildWnd = FALSE;
		m_iHoveringBtn = -1;
		this->SetActiveWindow();
		
		if (panel.m_bTransparent) {
			SetColor(DWORD(-1));
		}
		else {
			SetColor(panel.m_color);
		}
		
		
		SetAnnotClr();
		CRect rcSel;
		GetDlgItem(IDC_BTN_CUSTOMIZECOLOR)->GetWindowRect(&rcSel);
		this->ScreenToClient(&rcSel);
		InvalidateRect(rcSel);
	}
	m_bShowChildWnd = FALSE;
}
LRESULT CAnnotRectPane::OnUserMsgComboSelChange(WPARAM wParam, LPARAM lParam) {

	int ctrlID = (int)wParam;
	if (ctrlID == IDC_COMBO_OPACITY) {
		int iSel = m_cmbOpacity.GetCurSel();
		if (iSel > -1) {
			m_nOpactiy = m_cmbOpacity.GetItemData(iSel);
			CString cs;
			cs.Format(L"%d", m_nOpactiy * 10);
			cs += L"%";
			m_cmbOpacity.m_csTitle = cs;
			m_cmbOpacity.Invalidate();

			CAmdEdt_AnnotSetting* pSetting = CAmdEdt_AnnotsModule::GetSettingMgr()->GetSetting(m_nAnnotType);
			if (pSetting) {
				pSetting->m_fOpacity = (float)m_nOpactiy / 100.f;
				pSetting->Save(m_nAnnotType);
			}
		}
	}
	else if (ctrlID == IDC_COMBO_THICKNESS) {
		int iSel = m_cmbThickness.GetCurSel();
		if (iSel > -1) {
			m_nThickness = m_cmbThickness.GetItemData(iSel);
			CString cs;
			cs.Format(L"%d", m_nThickness);

			m_cmbThickness.m_csTitle = cs;
			m_cmbThickness.Invalidate();

			CAmdEdt_AnnotSetting* pSetting = CAmdEdt_AnnotsModule::GetSettingMgr()->GetSetting(m_nAnnotType);
			if (pSetting) {
				pSetting->m_nBorderWidth = m_nThickness;
				pSetting->Save(m_nAnnotType);
			}
		}
	}
	if (this->GetCapture() != this) {
		m_bMouseEnter = TRUE;
		SetCapture();
	}
	return 0;
}
LRESULT CAnnotRectPane::OnUserMsgComboItemOvering(WPARAM wParam, LPARAM lParam)
{
	int nItem = lParam;
	int nID = wParam;

	if (nItem >= 0) {
		int ctrlID = (int)wParam;
		if (ctrlID == IDC_COMBO_OPACITY) {
			int iSel = m_cmbOpacity.GetCurSel();
			if (iSel > -1) {

			}
		}
		else if (ctrlID == IDC_COMBO_THICKNESS) {
			int iSel = m_cmbThickness.GetCurSel();
			if (iSel > -1) {

			}
		}
	}
	return 0;
}

LRESULT CAnnotRectPane::OnUserDroplistCanceled(WPARAM wParam, LPARAM lParam)
{
	WORD xPos, yPos;
	xPos = LOWORD(lParam);
	yPos = HIWORD(lParam);
	CRect rcClient;
	this->GetClientRect(rcClient);
	ClientToScreen(&rcClient);
	if (!rcClient.PtInRect(CPoint(xPos, yPos))) {
		if (this->GetCapture() != this) {
			SetCapture();
		}
	}

	return 0;
}
LRESULT CAnnotRectPane::OnUserCancelMode(WPARAM wParam, LPARAM lParam)
{
	CPoint ptScreen(wParam, lParam);
	this->ScreenToClient(&ptScreen);
	CRect rcClient;
	if (!rcClient.PtInRect(ptScreen)) {
		if (this->GetCapture() != this) {
			SetCapture();
		}
	}
	return 0;
}

void CAnnotRectPane::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	switch (pScrollBar->GetDlgCtrlID())
	{
	case IDC_SLIDER_OPACITY:
	{
		m_nOpactiy = m_ctrlSliderOpacity.GetPos();
		if (0 == (m_nOpactiy % 10)) {
			int iSel = m_nOpactiy / 10;
			if (iSel >= 1) {
				m_cmbOpacity.SetCurSel(iSel - 1);
			}

		}

		CString cs;
		cs.Format(L"%d", m_nOpactiy);
		cs += L"%";

		m_cmbOpacity.m_csTitle = cs;
		m_cmbOpacity.SetWindowText(L"");
		m_cmbOpacity.Invalidate();


		if (m_pAnnot) {
			iAmdEdt_AnnotHandler* pHandler = theApp.GetAnnotHandlerByAnnotType(m_pAnnot->GetType());
			if (pHandler) {
				pHandler->SetAnnotOpacity(m_pPageView, m_pAnnot, m_nOpactiy / 100.f);

				DWORD dwFlag = m_pPageView->GetModifyFlags();
				m_pPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_ANNOTS);
				m_pPageView->GetDocument()->SetChanged(TRUE);
			}
		}

		CAmdEdt_AnnotSetting* pSetting = CAmdEdt_AnnotsModule::GetSettingMgr()->GetSetting(m_nAnnotType);
		if (pSetting) {
			pSetting->m_fOpacity = (float)m_nOpactiy / 100.f;
			pSetting->Save(m_nAnnotType);
		}

	}
	break;
	case IDC_SLIDER_THICKNESS:
	{
		m_nThickness = m_ctrlSliderThickness.GetPos();
		CString cs;
		cs.Format(L"%d", m_nThickness);
		cs += L"pt";

		m_cmbThickness.m_csTitle = cs;
		m_cmbThickness.SetWindowText(L"");
		m_cmbThickness.Invalidate();
		m_ctrlSliderThickness.Invalidate();



		CAmdEdt_AnnotSetting* pSetting = CAmdEdt_AnnotsModule::GetSettingMgr()->GetSetting(m_nAnnotType);
		if (pSetting) {
			pSetting->m_nBorderWidth = m_nThickness;
			pSetting->Save(m_nAnnotType);
		}

		if (m_pAnnot) {
			iAmdEdt_AnnotHandler* pHandler = theApp.GetAnnotHandlerByAnnotType(m_pAnnot->GetType());
			if (pHandler) {
				pHandler->SetAnnotBorderWidth(m_pPageView, m_pAnnot, m_nThickness);

				DWORD dwFlag = m_pPageView->GetModifyFlags();
				m_pPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_ANNOTS);
				m_pPageView->GetDocument()->SetChanged(TRUE);
			}
		}
	}

	break;
	default:
		break;
	}

	CDialogEx::OnHScroll(nSBCode, nPos, pScrollBar);
}


void CAnnotRectPane::OnFillBtn(int iBtn)
{
	int n = m_lsFillBtns.GetSize();
	if (iBtn >= 0 && iBtn < n - 1) {
		m_FillColor = m_Fillclrs[iBtn].ToCOLORREF();
		SetAnnotFillClr();
		CRect rcInv = m_rcCurFillClr;
		rcInv.InflateRect(2, 2);
		InvalidateRect(rcInv);
	}
}
void CAnnotRectPane::DoFillBtnEvent(int iBtn)
{
	switch (iBtn)
	{
	case 0:
		OnBnClickedBtnFillcolor1();
		break;
	case 1:
		OnBnClickedBtnFillcolor2();
		break;
	case 2:
		OnBnClickedBtnFillcolor3();
		break;
	case 3:
		OnBnClickedBtnFillcolor4();
		break;
	case 4:
		OnBnClickedBtnFillcolor5();
		break;
	case 5:
		OnBnClickedBtnFillcolor6();
		break;
	case 6:
		OnBnClickedBtnCustomizeFillcolor();
		break;
	default:
		break;
	}
}

void CAnnotRectPane::OnBnClickedBtnFillcolor1()
{
	OnFillBtn(0);
	
}

void CAnnotRectPane::OnBnClickedBtnFillcolor2()
{
	OnFillBtn(1);
}

void CAnnotRectPane::OnBnClickedBtnFillcolor3()
{
	OnFillBtn(2);
}
void CAnnotRectPane::OnBnClickedBtnFillcolor4()
{
	OnFillBtn(3);
}
void CAnnotRectPane::OnBnClickedBtnFillcolor5()
{
	OnFillBtn(4);
}
void CAnnotRectPane::OnBnClickedBtnFillcolor6()
{
	OnFillBtn(5);
}
void CAnnotRectPane::OnBnClickedBtnCustomizeFillcolor()
{
	CRect rcBtn;
	GetDlgItem(IDC_BTN_CURFILLCOLOR)->GetWindowRect(&rcBtn);
	
	CAmdEdt_ColorPanel panel(this, rcBtn, TRUE);
	m_bShowChildWnd = TRUE;
	if (IDOK == panel.DoModal()) {
		m_bShowChildWnd = FALSE;
		m_iFillHoveringBtn = -1;
		this->SetActiveWindow();
		
		if (panel.m_bTransparent) {
			SetFillColor(DWORD(-1));
		}
		else {
			SetFillColor(panel.m_color);
		}
		
		SetAnnotFillClr();
		CRect rcSel;
		GetDlgItem(IDC_BTN_CURFILLCOLOR)->GetWindowRect(&rcSel);
		this->ScreenToClient(&rcSel);
		InvalidateRect(rcSel);
	}
	m_bShowChildWnd = FALSE;

}

LRESULT CAnnotColorPane::OnThemeChanged(WPARAM wParam, LPARAM lParam)
{
	Invalidate();
	return 0;
}
LRESULT CAnnotContextPane::OnThemeChanged(WPARAM wParam, LPARAM lParam)
{
	Invalidate();
	return 0;
}
LRESULT CAnnotPencilPane::OnThemeChanged(WPARAM wParam, LPARAM lParam)
{
	CSkinMgr* p = CSkinMgr::Get();
	COLORREF clrPanel = p->m_clrFloatPaneBg.ToCOLORREF();
	COLORREF clrAccent = p->m_clrAccent.ToCOLORREF();
	m_ctrlSliderOpacity.SetBackColor(clrPanel);
	m_ctrlSliderThickness.SetBackColor(clrPanel);
	m_ctrlSliderOpacity.SetThumbRingColor(clrAccent);
	m_ctrlSliderThickness.SetThumbRingColor(clrAccent);
	if (m_cmbOpacity.GetSafeHwnd()) m_cmbOpacity.LoadColorsFromSkinMgr();
	if (m_cmbThickness.GetSafeHwnd()) m_cmbThickness.LoadColorsFromSkinMgr();
	Invalidate();
	return 0;
}
LRESULT CAnnotRectPane::OnThemeChanged(WPARAM wParam, LPARAM lParam)
{
	CSkinMgr* p = CSkinMgr::Get();
	COLORREF clrPanel = p->m_clrFloatPaneBg.ToCOLORREF();
	COLORREF clrAccent = p->m_clrAccent.ToCOLORREF();
	m_ctrlSliderOpacity.SetBackColor(clrPanel);
	m_ctrlSliderThickness.SetBackColor(clrPanel);
	m_ctrlSliderOpacity.SetThumbRingColor(clrAccent);
	m_ctrlSliderThickness.SetThumbRingColor(clrAccent);
	if (m_cmbOpacity.GetSafeHwnd()) m_cmbOpacity.LoadColorsFromSkinMgr();
	if (m_cmbThickness.GetSafeHwnd()) m_cmbThickness.LoadColorsFromSkinMgr();
	Invalidate();
	return 0;
}
