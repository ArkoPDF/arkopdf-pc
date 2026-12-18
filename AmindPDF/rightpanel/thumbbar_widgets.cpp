#include "pch.h"
#include "thumbbar_widgets.h"
#include "../titlebar/SkinManager.h"
#include "../Amd_Language.h"
#include "../AmindPDF.h"
#include "rightpanelbtns.h"
#include "AmdEdt_TextFormatView.h"
#include "AmdEdt_AnnotPropertiesView.h"


#define GW_COLORPANEL_WINDOWCLASS					L"classAmdEdtThumbFontDlg"
#define GW_HORISAMPLERATE      12
#define GW_VERTSAMPLERATE      7
#define GW_RECTWIDTH           1
#define GW_RECTSIZE            10
#define GW_RECTSPACE           6
#define GW_MARGIN              2


CThumbBaseDlg::CThumbBaseDlg(CWnd* pParent, const CRect& rcPos, BOOL bTransparentVisible)
	:CDialogEx(IDD, pParent),
	m_rcPosition(rcPos),
	m_iFontHeight(9)
{
	m_pChildDlg = NULL;
	m_uChildID = 0;
	m_pBackGround = NULL;
	
	m_iCurSelFont = -1;
	m_iCurSelFontSize = -1;
	m_Color = 0;
	m_nAlign = 0;

	
	m_fLineWidth = 1.f;
	m_pFormatWnd = NULL;
	m_nView = -1;
	m_bFillColor = FALSE;
}

CThumbBaseDlg::~CThumbBaseDlg()
{
	if (m_cFont.GetSafeHandle())
		m_cFont.DeleteObject();
	

}


void CThumbBaseDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	
	
	
}

BEGIN_MESSAGE_MAP(CThumbBaseDlg, CDialogEx)
	
	ON_WM_PAINT()
	ON_WM_KEYDOWN()
	ON_WM_LBUTTONDOWN()
	ON_WM_RBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_WM_SIZE()
	ON_MESSAGE(UMSG_DROPLIST_CANCELED, &CThumbBaseDlg::OnUserDroplistCanceled)
	ON_MESSAGE(ID_WM_CACELMODE, &CThumbBaseDlg::OnUserCancelMode)
	
END_MESSAGE_MAP()
void CThumbBaseDlg::BuildBackground()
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

	
}
BOOL CThumbBaseDlg::OnInitDialog()
{
	
	
	CDialogEx::OnInitDialog();
	m_cFont.CreateFont(15, 0, 0, 0, FW_NORMAL, FALSE, FALSE, 0,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Tahoma");

	
	if (m_uChildID == IDD_THUMBFONT || m_uChildID == IDD_THUMBFONTSIZE) {
		m_pChildDlg = new CThumbFontDlg;
		
		if (m_uChildID == IDD_THUMBFONT) {
			((CThumbFontDlg*)m_pChildDlg)->m_nFontOrSize = FONT_THUMBDLG;
			((CThumbFontDlg*)m_pChildDlg)->m_cmbFonts.m_pDropListCancelTargetWnd = this;

			((CThumbFontDlg*)m_pChildDlg)->m_iCurSelFont = m_iCurSelFont;
			((CThumbFontDlg*)m_pChildDlg)->m_csFont = m_csFont;
			if(m_nView == 0)
				((CThumbFontDlg*)m_pChildDlg)->m_pTextFormatView = (CAmdEdt_TextFormatView*)m_pFormatWnd;
		}
		else if (m_uChildID == IDD_THUMBFONTSIZE) {
			((CThumbFontDlg*)m_pChildDlg)->m_nFontOrSize = FONTSIZE_THUMBGLG;
			((CThumbFontDlg*)m_pChildDlg)->m_cmbFontSize.m_pDropListCancelTargetWnd = this;

			((CThumbFontDlg*)m_pChildDlg)->m_iCurSelFontSize = m_iCurSelFontSize;
			((CThumbFontDlg*)m_pChildDlg)->m_csFontSize = m_csFontSize;
			if (m_nView == 0)
				((CThumbFontDlg*)m_pChildDlg)->m_pTextFormatView = (CAmdEdt_TextFormatView*)m_pFormatWnd;


		}
	}
	else if (m_uChildID == IDD_THUMBALIGN) {
		m_pChildDlg = new CThumbTextAlginDlg;
		((CThumbTextAlginDlg*)m_pChildDlg)->m_nAlign = m_nAlign;
		if (m_nView == 0)
			((CThumbTextAlginDlg*)m_pChildDlg)->m_pTextFormatView = (CAmdEdt_TextFormatView*)m_pFormatWnd;
	}
	else if (m_uChildID == IDD_THUMBCOLOR) {
		m_pChildDlg = new CThumbColorDlg;
		((CThumbColorDlg*)m_pChildDlg)->m_Color = m_Color;
		if (m_nView == 0)
			((CThumbColorDlg*)m_pChildDlg)->m_pTextFormatView = (CAmdEdt_TextFormatView*)m_pFormatWnd;
		else if (m_nView == 1) {
			((CThumbColorDlg*)m_pChildDlg)->m_pAnnotView = (CAmdEdt_AnnotPropertyView*)m_pFormatWnd;
			((CThumbColorDlg*)m_pChildDlg)->m_bFillColor = m_bFillColor;
			
		}
	}
	else if (m_uChildID == IDD_THUMBLINEWIDTH) {
		m_pChildDlg = new CThumbLineWidthDlg;
		((CThumbLineWidthDlg*)m_pChildDlg)->m_pAnnotView = (CAmdEdt_AnnotPropertyView*)m_pFormatWnd;
		((CThumbLineWidthDlg*)m_pChildDlg)->m_fLineWidth = m_fLineWidth;
	}
	if (m_pChildDlg) {
		m_pChildDlg->Create(m_uChildID, this);
		m_pChildDlg->ShowWindow(SW_SHOW);
	}
	


	
	LOGFONT lf;
	m_cFont.GetLogFont(&lf);
	HDC hDC = ::GetDC(GetSafeHwnd());
	m_iFontHeight = lf.lfHeight * 72 / ::GetDeviceCaps(hDC, LOGPIXELSY);
	::ReleaseDC(GetSafeHwnd(), hDC);
	
	LONG x = ::GetSystemMetrics(SM_CXEDGE) * 3 + GW_MARGIN * 2;
	LONG y = ::GetSystemMetrics(SM_CYEDGE) * 3 + GW_MARGIN * 2;
	CRect rt;
	this->GetWindowRect(&rt);
	CWnd* pScreen = GetDesktopWindow();
	CRect rtScreen;
	pScreen->GetClientRect(&rtScreen);
	int offsetX = (m_rcPosition.left + m_rcPosition.Width() / 2) - (rt.left + rt.Width() / 2);
	int offsetY = m_rcPosition.bottom - rt.top;
	rt.OffsetRect(offsetX, offsetY);
	if (rt.bottom > rtScreen.bottom)
	{
		if (m_rcPosition.top > rtScreen.bottom)
			rt.OffsetRect(0, -(rt.bottom - rtScreen.bottom));
		else
			rt.OffsetRect(0, -(rt.bottom - m_rcPosition.top));
	}
	if (rt.right > rtScreen.right)
	{
		if (m_rcPosition.left > rtScreen.right)
			rt.OffsetRect(-(rt.right - rtScreen.right), 0);
		else
			rt.OffsetRect(-(rt.right - m_rcPosition.left), 0);
	}
	if (rt.top < rtScreen.top)
	{
		if (m_rcPosition.bottom < rtScreen.top)
			rt.OffsetRect(0, rtScreen.top - rt.top);
		else
			rt.OffsetRect(0, m_rcPosition.bottom - rt.top);
	}
	if (rt.left < rtScreen.left)
	{
		if (m_rcPosition.right < rtScreen.left)
			rt.OffsetRect(rtScreen.left - rt.left, 0);
		else
			rt.OffsetRect(m_rcPosition.right - rt.left, 0);
	}

	MoveWindow(&rt);
	BuildBackground();
	SetCapture();

	
	if (m_pChildDlg) {
		CRect rcChild;
		m_pChildDlg->GetWindowRect(rcChild);
		this->ScreenToClient(rcChild);

		CRect rcClient;
		this->GetClientRect(rcClient);
		CRect rcBorder = rcClient;
		rcBorder.right -= 18;
		rcChild.left = rcClient.left + (rcBorder.Width() - rcChild.Width()) / 2;
		rcChild.top = rcClient.top + (rcBorder.Height() - rcChild.Height()) / 2;
		m_pChildDlg->MoveWindow(rcChild);
	}
	
	return TRUE;
}

static void _DrawRoundRectange(Gdiplus::Graphics& g, float x, float y, float Width, float Height, float arcSize, Color lineColor, float lineWidth, BOOL bDash, BOOL fillPath, Color fillColor)
{
	
	float hew = Width / arcSize / 2;
	float heh = Height / arcSize / 2;

	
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

	
	xStart = rcRealClient.right+1;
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
	
	xStart = rcRealClient.right+1;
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
	
	xStart = rcRealClient.right+1;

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
void CThumbBaseDlg::DrawBackground(CDC* pCmpDC, CDC* pDC, const CRect& rcDest, int xSrc, int ySrc)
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
void CThumbBaseDlg::OnPaint()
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

	DrawBackground(&dc, &memDC, rcClient, 0, 0);

	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	pWinDC->Attach(memDC.GetSafeHdc());
	_DrawShadow(pWinDC, rcClient, rcReal);

	
	pWinDC->Release();
	CRect rcBorder = rcClient;
	rcBorder.DeflateRect(7, 7);
	
	Color clrBorder = Color(255, 205, 205, 205);
	
	_DrawRoundRectange(g, rcBorder.left, rcBorder.top, rcBorder.Width()-1, rcBorder.Height()-1,
		21, clrBorder, 1, FALSE, FALSE, 0);
	
	
	CRgn rgn;
	rgn.CreateRoundRectRgn(rcBorder.left, rcBorder.top, rcBorder.right, rcBorder.bottom, 21, 21);
	CBrush br;
	br.CreateSolidBrush(RGB(235, 235, 235));
	memDC.FillRgn(&rgn, &br);
	br.DeleteObject();
	rgn.DeleteObject();

	int yCenter = rcBorder.top + (rcBorder.Height() / 2);
	CRect rcArrow(rcBorder.right - 2, yCenter - 8, rcClient.right - 2, yCenter + 8);

	






	GraphicsPath path;
	path.AddLine(rcArrow.left+1, rcArrow.top, rcArrow.right+2, yCenter+1);
	path.AddLine(rcArrow.right+2, yCenter+1, rcArrow.left+1, rcArrow.bottom+2);
	Pen pen(clrBorder, 1);
	
	




	{
		CPen pen;
		pen.CreatePen(PS_SOLID, 1, RGB(247, 247, 247));
		CPen* pOldPen = memDC.SelectObject(&pen);



		memDC.SelectObject(pOldPen);
	}

	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	memDC.DeleteDC();
}
LRESULT CThumbBaseDlg::OnUserDroplistCanceled(WPARAM wParam, LPARAM lParam)
{
	WORD xPos, yPos;
	xPos = LOWORD(lParam);
	yPos = HIWORD(lParam);
	CRect rcClient;
	this->GetClientRect(rcClient);
	ClientToScreen(&rcClient);
	if (!rcClient.PtInRect(CPoint(xPos, yPos))) {
		EndDialog(IDCANCEL);
	}



	return 0;
}
LRESULT CThumbBaseDlg::OnUserCancelMode(WPARAM wParam, LPARAM lParam)
{
	CPoint ptScreen(wParam, lParam);
	this->ScreenToClient(&ptScreen);
	CRect rcClient;
	if(!rcClient.PtInRect(ptScreen)){
		EndDialog(IDCANCEL);
	}
	return 0;
}
BOOL CThumbBaseDlg::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;
	
}
void CThumbBaseDlg::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);

	CRect rcClient;
	
	this->GetClientRect(rcClient);
	CRect rcBorder = rcClient;

	
	if (m_rgn.GetSafeHandle()) {
		m_rgn.DeleteObject();
	}
	m_rgn.CreateRoundRectRgn(rcBorder.left, rcBorder.top, rcBorder.right, rcBorder.bottom, 21, 21);
	
	


























	this->SetWindowRgn(m_rgn, TRUE);

}
void CThumbBaseDlg::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	if (nChar == VK_ESCAPE){
		EndDialog(IDCANCEL);
		return;
	}

	CDialogEx::OnKeyDown(nChar, nRepCnt, nFlags);
}

BOOL CThumbBaseDlg::PreTranslateMessage(MSG* pMsg)
{
	return CDialogEx::PreTranslateMessage(pMsg);
}


void CThumbBaseDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
	CPoint pKeep = point;

	CRect rect;
	GetWindowRect(&rect);
	ClientToScreen(&point);
	if (!rect.PtInRect(point)){
		
		if (GetCapture() == this)
			ReleaseCapture();
		this->ShowWindow(SW_HIDE);

		return;
	}
	CDialogEx::OnLButtonDown(nFlags, pKeep);
}

void CThumbBaseDlg::OnRButtonDown(UINT nFlags, CPoint point)
{
	CRect rcWindow;
	GetWindowRect(&rcWindow);
	ClientToScreen(&point);
	if (!rcWindow.PtInRect(point))
	{
		EndDialog(IDCANCEL);
		return;
	}

	CDialogEx::OnRButtonDown(nFlags, point);
}

void CThumbBaseDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	
	
	
	if (GetCapture() != this) {
		if (m_pChildDlg) {
			CRect rcChild;
			m_pChildDlg->GetWindowRect(rcChild);
			ScreenToClient(rcChild);
			if (rcChild.PtInRect(point)) {
				if (GetCapture() == this) {
					ReleaseCapture();
					CDialogEx::OnMouseMove(nFlags, point);
					return;
				}
			}
		}
		
		SetCapture();
	}
	else {
		if (m_pChildDlg) {
			CRect rcChild;
			m_pChildDlg->GetWindowRect(rcChild);
			ScreenToClient(rcChild);
			if (rcChild.PtInRect(point)) {
				if (GetCapture() == this) {
					ReleaseCapture();
					CDialogEx::OnMouseMove(nFlags, point);
					return;
				}
			}
		}
	}

	SetCursor(AfxGetApp()->LoadStandardCursor(IDC_ARROW));

	CRect rcWindow;
	GetClientRect(&rcWindow);
	if (!rcWindow.PtInRect(point)) {
		return;
	}
	CDialogEx::OnMouseMove(nFlags, point);
}

BOOL CThumbBaseDlg::DestroyWindow()
{
	
	if (GetCapture() == this)
		ReleaseCapture();

	if (m_cFont.GetSafeHandle())
		m_cFont.DeleteObject();
	if (m_rgn.GetSafeHandle()) {
		m_rgn.DeleteObject();
	}
	if (m_pChildDlg && m_pChildDlg->GetSafeHwnd()) {
		m_pChildDlg->DestroyWindow();
		delete m_pChildDlg;
		m_pChildDlg = NULL;
	}
	if (m_pBackGround) {
		m_pBackGround->DeleteObject();
		delete m_pBackGround;
	}
	return CDialogEx::DestroyWindow();
}


void CThumbBaseDlg::OnOK()
{
	CDialogEx::OnOK();
}

void CThumbBaseDlg::OnCancel()
{
	CDialogEx::OnCancel();
}




CThumbFontDlg::CThumbFontDlg(CWnd* pParent) : CDialogEx(CThumbFontDlg::IDD, pParent)
{
	m_hBkBrush = NULL;
	m_fFontSize = 12.f;
	m_nFontOrSize = FONT_THUMBDLG;

	
	m_iCurSelFont = -1;
	m_iCurSelFontSize = -1;
	m_pTextFormatView = NULL;
	
}
CThumbFontDlg::~CThumbFontDlg()
{

}
BEGIN_MESSAGE_MAP(CThumbFontDlg, CDialogEx)
	

	ON_WM_KEYDOWN()




ON_WM_CTLCOLOR()
ON_MESSAGE(UMSG_COMBO_SEL_CHANGE, &CThumbFontDlg::OnUserMsgComboSelChange)

	
END_MESSAGE_MAP()
void CThumbFontDlg::DoDataExchange(CDataExchange* pDX)
{
	

	
}

static float _gFontSize[] = { 5.f,5.5f,6.5f,7.5f,8.f,9.f,10.f,10.5f,11.f,12.f,14.f,16.f,18.f,20.f,22.f,24.f,26.f,28.f,36.f,48.f,72.f };
void CThumbFontDlg::InitFontSize()
{
	int nSizes = sizeof(_gFontSize) / sizeof(float);
	for (int i = 0; i < nSizes; i++) {
		float size = _gFontSize[i];
		CString cs;
		cs.Format(L"%.1f", size);
		int n = cs.GetLength();
		wchar_t c = cs.GetAt(n - 1);
		if (c == L'0') {
			int nSize = size;
			cs.Format(L"%d", nSize);
		}
		int iItem = m_cmbFontSize.AddString(cs);
		m_cmbFontSize.SetItemData(iItem, i);
		
	}
	int nSel = m_cmbFontSize.GetCurSel();
	if (nSel < 0) {
		if (m_iCurSelFont >= 0) {
			m_cmbFontSize.SetCurSel(m_iCurSelFontSize);
		}
		else if (!m_csFontSize.IsEmpty()) {
			m_cmbFontSize.m_csTitle = m_csFontSize;
			m_cmbFontSize.SetWindowText(m_csFontSize);
		}
	}
}

void CThumbFontDlg::InitFonts()
{

	
	
	CString csDefaultFont = L"Arial";
	int acp = GetACP();
	switch (acp)
	{
	case 932:
		csDefaultFont = L"MS Gothic";
		break;
	case 936:
		csDefaultFont = L"ËÎÌו";
		break;
	case 949:
		csDefaultFont = L"MS Mincho";
		break;
	case 950:
		csDefaultFont = L"MingLiU";
		break;
	default:
		break;
	}

	
	
	


	int iDefault = -1;
	iAmdEdt_FontMapper* pFontMapper = theApp.GetFontMapper();
	if (pFontMapper) {
		int nFonts = pFontMapper->GetFontCount();
		for (int i = 0; i < nFonts; i++) {
			const LOGFONTW* pLogFont = pFontMapper->GetFontInfo(i);
			if (pLogFont) {
				CString csFontName(pLogFont->lfFaceName);
				int iItem = m_cmbFonts.AddString(csFontName);
				m_cmbFonts.SetItemData(iItem, i);
				if (0 == csFontName.CompareNoCase(csDefaultFont)) {
					
					iDefault = iItem;
				}
			}
		}
	}
	int nSel = m_cmbFonts.GetCurSel();
	if (nSel < 0) {
		if (m_iCurSelFont >= 0) {
			m_cmbFonts.SetCurSel(m_iCurSelFont);
		}
		else if (!m_csFont.IsEmpty()) {
			m_cmbFonts.m_csTitle = m_csFont;
			m_cmbFonts.SetWindowText(m_csFont);
		}
		else if (iDefault >= 0) {
			m_cmbFonts.SetCurSel(iDefault);
		}
	}
}
BOOL CThumbFontDlg::DestroyWindow()
{
	if (m_hBkBrush) {
		::DeleteObject(m_hBkBrush);
	}
	return CDialogEx::DestroyWindow();

}
BOOL CThumbFontDlg::OnInitDialog()
{
	if (!CDialogEx::OnInitDialog()) {
		return FALSE;
	}
	
	CWnd* pComb = this->GetDlgItem(IDC_COMB_FONT);
	pComb->ShowWindow(SW_HIDE);
	CRect rcComb;
	pComb->GetWindowRect(rcComb);
	this->ScreenToClient(rcComb);
	rcComb.bottom += 300;

	if (m_nFontOrSize == FONT_THUMBDLG) {
		if (!m_cmbFonts.Create(WS_CHILD | WS_VISIBLE | WS_VSCROLL | CBS_DROPDOWNLIST | CBS_OWNERDRAWVARIABLE | CBS_HASSTRINGS,
			CRect(0, 0, 0, 0), this, ID_COMB_FONTNAME)) {
			return -1;
		}

		m_cmbFonts.MoveWindow(rcComb);
		m_cmbFonts.SetDroppedWidth(300);
		m_cmbFonts.SetHooks();
		
		m_cmbFonts.SetBackGroundBmp(NULL, 0);
		m_cmbFonts.ShowWindow(SW_SHOW);
		InitFonts();

		
	
	}
	else {
		if (!m_cmbFontSize.Create(WS_CHILD | WS_VISIBLE | WS_VSCROLL | CBS_DROPDOWNLIST | CBS_OWNERDRAWVARIABLE | CBS_HASSTRINGS,
			CRect(0, 0, 0, 0), this, ID_COMB_FONTSIZE)) {
			return -1;
		}
		m_cmbFontSize.MoveWindow(rcComb);
		m_cmbFontSize.SetDroppedWidth(300);
		m_cmbFontSize.SetHooks();
		m_cmbFontSize.SetBackGroundBmp(NULL, 0);
		InitFontSize();
	
		m_cmbFontSize.ShowWindow(SW_SHOW);
	}
	

	return TRUE;
}


HBRUSH CThumbFontDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	if (NULL == m_hBkBrush) {
		m_hBkBrush = ::CreateSolidBrush(RGB(247, 247, 247));
	}
	return m_hBkBrush;
}
void CThumbFontDlg::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	if (nChar == VK_ESCAPE) {
		
		return;
	}

	CDialogEx::OnKeyDown(nChar, nRepCnt, nFlags);
}
LRESULT CThumbFontDlg::OnUserMsgComboSelChange(WPARAM wParam, LPARAM lParam)
{
	int ctrlID = (int)wParam;
	WORD xPos, yPos;
	xPos = LOWORD(lParam);
	yPos = HIWORD(lParam);
	
	if (ctrlID == ID_COMB_FONTNAME)
	{
		int iSel = m_cmbFonts.GetCurSel();
		theApp.OnFontChanged(iSel);
		m_pTextFormatView->OnThumbFontChange(iSel);
	}
	else {
		int iSel = m_cmbFontSize.GetCurSel();
		int n = m_cmbFontSize.GetItemData(iSel);
		int nSizes = sizeof(_gFontSize) / sizeof(float);
		if (n >= 0 && n < nSizes) {
			m_fFontSize = _gFontSize[n];
			theApp.OnFontSizeChanged(m_fFontSize);
		}
		m_pTextFormatView->OnThumbFontSizeChange(iSel);
	}
	

	CThumbBaseDlg* pParent = (CThumbBaseDlg*)GetParent();
	if (pParent) {
		pParent->EndDialog(IDCANCEL);
	}
	
	return 0;
}


CThumbTextAlginDlg::CThumbTextAlginDlg(CWnd* pParent) : CDialogEx(CThumbFontDlg::IDD, pParent)
{
	m_hBkBrush = NULL;
	m_pCurHoveringBtn = NULL;
	m_pCurSelBtn = NULL;
	m_uStatus = 0;
	m_pAlignGroup = NULL;
	m_nAlign = 0;
	m_pTextFormatView = NULL;
}
CThumbTextAlginDlg::~CThumbTextAlginDlg()
{

}
BEGIN_MESSAGE_MAP(CThumbTextAlginDlg, CDialogEx)
	
	ON_WM_PAINT()
	ON_WM_KEYDOWN()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()

	ON_WM_MOUSEMOVE()
	ON_WM_SIZE()
	ON_WM_CTLCOLOR()
	ON_WM_ERASEBKGND()
	
END_MESSAGE_MAP()
BOOL CThumbTextAlginDlg::DestroyWindow()
{
	if (m_hBkBrush) {
		::DeleteObject(m_hBkBrush);
	}
	if (m_pAlignGroup) {
		delete m_pAlignGroup;
		m_pAlignGroup = NULL;
	}
	return CDialogEx::DestroyWindow();

}
struct _ThumbBtn {
	int uCmdID;
	UINT uTipID;
	LPCWSTR pszIcon;
};
static _ThumbBtn g_AlignBtns[] = {
	{ID_FORMAT_ALIGN_LEFT, IDS_FORMAT_ALIGN_LEFT, L"TextFormat\\AlignLeft.pdf"},
	{ID_FORMAT_ALIGN_CENTER, IDS_FORMAT_ALIGN_CENTER, L"TextFormat\\AlignCenter.pdf"},
	{ID_FORMAT_ALIGN_RIGHT, IDS_FORMAT_ALIGN_RIGHT, L"TextFormat\\AlignRight.pdf"},
	{ID_FORMAT_ALIGN_ADJUST, IDS_FORMAT_ALIGN_ADJUST, L"TextFormat\\AlignJusty.pdf"}
};

BOOL CThumbTextAlginDlg::OnInitDialog()
{
	if (!CDialogEx::OnInitDialog()) {
		return FALSE;
	}
	
	m_pAlignGroup = new CAmdEdt_TextFormatGroup(this, FALSE);
	m_pAlignGroup->SetBtnSpace(1);
	int nBtns = sizeof(g_AlignBtns) / sizeof(_ThumbBtn);
	for (int i = 0; i < nBtns; i++) {
		CAmdEdt_TextFormatBtn* pBtn = new CAmdEdt_TextFormatBtn;
		CString csTip;
		if (g_AlignBtns[i].uTipID > 0) {
			csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", g_AlignBtns[i].uTipID);
		}
		pBtn->SetBmpWidth(20, 20);
		pBtn->SetMarginH(22);
		CString csIcon = CSkinManager::GetInstance()->GetSkinPath() + g_AlignBtns[i].pszIcon;
		pBtn->CreateButton(NULL, csTip, CRect(0, 0, 0, 0), this, this, csIcon, g_AlignBtns[i].uCmdID);
		m_pAlignGroup->AddBtn(pBtn, g_AlignBtns[i].uCmdID);
	}
	m_pAlignGroup->SetBkClr(RGB(0, 125, 255), RGB(0, 125, 255));

	CRect rcClient;
	GetClientRect(rcClient);
	CPoint ptStart(rcClient.left, rcClient.top);
	m_pAlignGroup->SetStartPos(ptStart, TRUE);
	CRect rcGroup = m_pAlignGroup->GetRect();
	int dx = rcClient.Width() / 2 - rcGroup.Width() / 2;
	int dy = rcClient.Height() / 2 - rcGroup.Height() / 2;
	m_pAlignGroup->Offset(dx, dy);
	
	int iBtn = -1;
	switch (m_nAlign)
	{
	case PARA_ALIGN_LEFT:
		iBtn = 0;
		break;
	case PARA_ALIGN_CENTER:
		iBtn = 1;
		break;
	case PARA_ALIGN_RIGHT:
		iBtn = 2;
		break;
	case PARA_ALIGN_ADJUST:
		iBtn = 3;
		break;
	default:
		break;
	}
	if (iBtn >= 0) {
		CAmdEdt_TitleBtn* pBtn = m_pAlignGroup->GetBtn(iBtn);
		if (pBtn) {
			pBtn->SetCheck(TRUE);
		}
	}

	return TRUE;
}


HBRUSH CThumbTextAlginDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	if (NULL == m_hBkBrush) {
		m_hBkBrush = ::CreateSolidBrush(RGB(247, 247, 247));
	}
	return m_hBkBrush;
}
void CThumbTextAlginDlg::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	if (nChar == VK_ESCAPE) {
	
		return;
	}

	CDialogEx::OnKeyDown(nChar, nRepCnt, nFlags);
}
void CThumbTextAlginDlg::OnPaint()
{
	CPaintDC dc(this); 

	CRect rcClient;
	GetClientRect(rcClient);
	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(&dc, rcClient.Width(), rcClient.Height());
	CBitmap* pOldBmp = memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);
	memDC.FillSolidRect(rcClient.left, rcClient.top, rcClient.Width(), rcClient.Height(), RGB(247, 247, 247));
	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	pWinDC->Attach(memDC.GetSafeHdc());
	
	m_pAlignGroup->DrawBtns(g, &memDC, pWinDC);
	
	

	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);

	pWinDC->Release();
	if (pOldBmp) {
		memDC.SelectObject(pOldBmp);
	}
	memBmp.DeleteObject();
	memDC.DeleteDC();
}



CAmdEdt_TitleBtn* CThumbTextAlginDlg::HitTestBtns(const CPoint& point) {
	
	if (m_pAlignGroup) {
		
		CAmdEdt_TitleBtn* pBtn = m_pAlignGroup->GetBtn(point);
		if (pBtn) {
			return pBtn;
		}
	}
	return NULL;
}
void CThumbTextAlginDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
	CAmdEdt_TitleBtn* pBtn = HitTestBtns(point);
	if (pBtn) {
		pBtn->LButtonDown(point);
		
		return;
	}
	CDialogEx::OnLButtonDown(nFlags, point);
}
void CThumbTextAlginDlg::OnLButtonUp(UINT nFlags, CPoint point)
{
	CAmdEdt_TitleBtn* pBtn = HitTestBtns(point);
	if (pBtn) {
		if (m_pCurSelBtn) {
			m_pCurSelBtn->SetCheck(FALSE);
		}
		pBtn->LButtonUp(point);
		pBtn->SetCheck(TRUE);
		m_pCurSelBtn = pBtn;

		
		int nAlign = PARA_ALIGN_NONE;
		UINT cmd = pBtn->GetCmdID();
		switch (cmd)
		{
		case ID_FORMAT_ALIGN_LEFT:
			nAlign = PARA_ALIGN_LEFT;
			break;
		case ID_FORMAT_ALIGN_CENTER:
			nAlign = PARA_ALIGN_CENTER;
			break;
		case ID_FORMAT_ALIGN_RIGHT:
			nAlign = PARA_ALIGN_RIGHT;
			break;
		case ID_FORMAT_ALIGN_ADJUST:
			nAlign = PARA_ALIGN_ADJUST;
			break;
		default:
			break;
		}
		if (nAlign >= 0) {
			m_pTextFormatView->OnThumbAlignChange(nAlign);
		}
		
		
	}
	CDialogEx::OnLButtonUp(nFlags, point);
}
BOOL CThumbTextAlginDlg::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;
}
void CThumbTextAlginDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	
	
	CDialogEx::OnMouseMove(nFlags, point);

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



CThumbColorDlg::CThumbColorDlg(CWnd* pParent) : CDialogEx(CThumbFontDlg::IDD, pParent)
{
	m_hBkBrush = NULL;
	m_pCurHoveringBtn = NULL;
	m_pCurSelBtn = NULL;
	m_uStatus = 0;
	m_pClrGroup = NULL;
	m_Color = 0;
	m_pTextFormatView = NULL;
	m_pAnnotView = NULL;
	m_bFillColor = FALSE;
}
CThumbColorDlg::~CThumbColorDlg()
{

}
BEGIN_MESSAGE_MAP(CThumbColorDlg, CDialogEx)
	
	ON_WM_PAINT()
	ON_WM_KEYDOWN()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	
	ON_WM_MOUSEMOVE()
	ON_WM_SIZE()
	ON_WM_CTLCOLOR()
	ON_WM_ERASEBKGND()
	ON_COMMAND(ID_FORMAT_TEXTCOLOR, OnColor)
	ON_COMMAND(ID_RP_TEXT_CORLOR1, OnColor1)
	ON_COMMAND(ID_RP_TEXT_CORLOR2, OnColor2)
	ON_COMMAND(ID_RP_TEXT_CORLOR3, OnColor3)
	ON_COMMAND(ID_RP_TEXT_CORLOR4, OnColor4)
	ON_COMMAND(ID_RP_TEXT_CORLOR5, OnColor5)

	ON_COMMAND(ID_RP_ANNOT_FILL_SELCORLOR, OnFillColor)
	ON_COMMAND(ID_RP_ANNOT_FILL_CORLOR1, OnFillColor1)
	ON_COMMAND(ID_RP_ANNOT_FILL_CORLOR2, OnFillColor2)
	ON_COMMAND(ID_RP_ANNOT_FILL_CORLOR3, OnFillColor3)
	ON_COMMAND(ID_RP_ANNOT_FILL_CORLOR4, OnFillColor4)
	ON_COMMAND(ID_RP_ANNOT_FILL_CORLOR5, OnFillColor5)
	
END_MESSAGE_MAP()
BOOL CThumbColorDlg::DestroyWindow()
{
	if (m_hBkBrush) {
		::DeleteObject(m_hBkBrush);
	}
	if (m_pClrGroup) {
		delete m_pClrGroup;
		m_pClrGroup = NULL;
	}
	return CDialogEx::DestroyWindow();

}

static _ThumbBtn g_ColorBtns[] = {
	{ID_FORMAT_TEXTCOLOR, IDS_FORMAT_TEXTCOLOR, NULL},
	{ID_RP_TEXT_CORLOR1, IDS_TIP_RP_TEXT_CORLOR1, NULL},
	{ID_RP_TEXT_CORLOR2, IDS_TIP_RP_TEXT_CORLOR2, NULL},
	{ID_RP_TEXT_CORLOR3, IDS_TIP_RP_TEXT_CORLOR3, NULL},
	{ID_RP_TEXT_CORLOR4, IDS_TIP_RP_TEXT_CORLOR4, NULL},
	{ID_RP_TEXT_CORLOR5, IDS_TIP_RP_TEXT_CORLOR5, NULL}
};
static _ThumbBtn g_FillColorBtns[] = {
	{ID_RP_ANNOT_FILL_SELCORLOR, IDS_TIP_RP_ANNOT_FILL_SELCORLOR, NULL},
	{ID_RP_ANNOT_FILL_CORLOR1, IDS_TIP_RP_ANNOT_FILL_CORLOR1, NULL},
	{ID_RP_ANNOT_FILL_CORLOR2, IDS_TIP_RP_ANNOT_FILL_CORLOR2, NULL},
	{ID_RP_ANNOT_FILL_CORLOR3, IDS_TIP_RP_ANNOT_FILL_CORLOR3, NULL},
	{ID_RP_ANNOT_FILL_CORLOR4, IDS_TIP_RP_ANNOT_FILL_CORLOR4, NULL},
	{ID_RP_ANNOT_FILL_CORLOR5, IDS_TIP_RP_ANNOT_FILL_CORLOR5, NULL}
};
BOOL CThumbColorDlg::OnInitDialog()
{
	if (!CDialogEx::OnInitDialog()) {
		return FALSE;
	}
	
	COLORREF clrs[] = { 0x000000, 0x903cf0, 0x377e47, 0x3f8ff4, 0xffc300, 0x894747 };
	m_pClrGroup = new CAmdEdt_ToolBtnGroup(this, FALSE);
	m_pClrGroup->SetBtnSpace(2);
	if (m_bFillColor) {
		int nBtns = sizeof(g_FillColorBtns) / sizeof(_ThumbBtn);
		for (int i = 0; i < nBtns; i++) {
			CAmdEdt_ColorBtn* pBtn = i == 0 ? new CAmdEdt_ColorSelBtn : new CAmdEdt_ColorBtn;
			if (i == 0) {
				CAmdEdt_ColorSelBtn* pSelBtn = (CAmdEdt_ColorSelBtn*)pBtn;
				pSelBtn->m_pCancelModeWnd = this->GetParent();
				pSelBtn->SetClr(m_Color);
			}
			CString csTip;
			if (g_FillColorBtns[i].uTipID > 0) {
				csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", g_FillColorBtns[i].uTipID);
			}
			pBtn->SetClr(clrs[i]);

			pBtn->SetBmpWidth(20, 20);
			pBtn->CreateButton(NULL, csTip, CRect(0, 0, 0, 0), this, this, L"", g_FillColorBtns[i].uCmdID);
			m_pClrGroup->AddBtn(pBtn, g_FillColorBtns[i].uCmdID);
		}
	}
	else {
		int nBtns = sizeof(g_ColorBtns) / sizeof(_ThumbBtn);
		for (int i = 0; i < nBtns; i++) {
			CAmdEdt_ColorBtn* pBtn = i == 0 ? new CAmdEdt_ColorSelBtn : new CAmdEdt_ColorBtn;
			if (i == 0) {
				CAmdEdt_ColorSelBtn* pSelBtn = (CAmdEdt_ColorSelBtn*)pBtn;
				pSelBtn->m_pCancelModeWnd = this->GetParent();
				pSelBtn->SetClr(m_Color);
			}
			CString csTip;
			if (g_ColorBtns[i].uTipID > 0) {
				csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", g_ColorBtns[i].uTipID);
			}
			pBtn->SetClr(clrs[i]);

			pBtn->SetBmpWidth(20, 20);
			pBtn->CreateButton(NULL, csTip, CRect(0, 0, 0, 0), this, this, L"", g_ColorBtns[i].uCmdID);
			m_pClrGroup->AddBtn(pBtn, g_ColorBtns[i].uCmdID);
		}
	}
	

	CRect rcClient;
	GetClientRect(rcClient);
	CPoint ptStart(rcClient.left, rcClient.top);
	m_pClrGroup->SetStartPos(ptStart, TRUE);
	CRect rcGroup = m_pClrGroup->GetRect();
	int dx = rcClient.Width() / 2 - rcGroup.Width() / 2;
	int dy = rcClient.Height() / 2 - rcGroup.Height() / 2;
	m_pClrGroup->Offset(dx, dy);

	return TRUE;
}


HBRUSH CThumbColorDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	if (NULL == m_hBkBrush) {
		m_hBkBrush = ::CreateSolidBrush(RGB(247, 247, 247));
	}
	return m_hBkBrush;
}
BOOL CThumbColorDlg::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;
}
void CThumbColorDlg::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	if (nChar == VK_ESCAPE) {
		
		return;
	}

	CDialogEx::OnKeyDown(nChar, nRepCnt, nFlags);
}
void CThumbColorDlg::OnPaint()
{
	CPaintDC dc(this); 

	CRect rcClient;
	GetClientRect(rcClient);
	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(&dc, rcClient.Width(), rcClient.Height());
	CBitmap* pOldBmp = memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);
	memDC.FillSolidRect(rcClient.left, rcClient.top, rcClient.Width(), rcClient.Height(), RGB(247, 247, 247));
	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	pWinDC->Attach(memDC.GetSafeHdc());

	m_pClrGroup->DrawBtns(g, &memDC, pWinDC);



	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);


	pWinDC->Release();
	if (pOldBmp) {
		memDC.SelectObject(pOldBmp);
	}
	memBmp.DeleteObject();
	memDC.DeleteDC();
}



CAmdEdt_TitleBtn* CThumbColorDlg::HitTestBtns(const CPoint& point) {

	if (m_pClrGroup) {
		
		CAmdEdt_TitleBtn* pBtn = m_pClrGroup->GetBtn(point);
		if (pBtn) {
			return pBtn;
		}
	}
	return NULL;
}
void CThumbColorDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
	CAmdEdt_TitleBtn* pBtn = HitTestBtns(point);
	if (pBtn) {
		pBtn->LButtonDown(point);
		
		return;
	}
	CDialogEx::OnLButtonDown(nFlags, point);
}
void CThumbColorDlg::OnLButtonUp(UINT nFlags, CPoint point)
{
	CAmdEdt_TitleBtn* pBtn = HitTestBtns(point);
	if (pBtn) {
		if (m_pCurSelBtn) {
			m_pCurSelBtn->SetCheck(FALSE);
		}
		pBtn->LButtonUp(point);
		pBtn->SetCheck(TRUE);
		m_pCurSelBtn = pBtn;
		















		
		
	}
	CDialogEx::OnLButtonUp(nFlags, point);
}

void CThumbColorDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	

	CDialogEx::OnMouseMove(nFlags, point);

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

void CThumbColorDlg::OnColor()
{
	OnColorX(ID_FORMAT_TEXTCOLOR);

}
void CThumbColorDlg::OnFillColor()
{
	OnFillColorX(ID_RP_ANNOT_FILL_SELCORLOR);

}
void CThumbColorDlg::OnColorX(UINT uBtnID)
{
	CAmdEdt_ColorBtn* pBtn = (CAmdEdt_ColorBtn*)m_pClrGroup->GetBtnByCmdID(uBtnID);
	if (pBtn) {
		COLORREF clr = pBtn->GetClr();
		if (m_pAnnotView) {
			if (m_bFillColor) {
				m_pAnnotView->OnThumbFillColor(clr);
			}
			else {
				m_pAnnotView->OnThumbColor(clr);
			}
			
		}
		else if (m_pTextFormatView) {
			m_pTextFormatView->OnThumbTextClrChange(clr);
		}
	}
}
void CThumbColorDlg::OnFillColorX(UINT uBtnID)
{
	CAmdEdt_ColorBtn* pBtn = (CAmdEdt_ColorBtn*)m_pClrGroup->GetBtnByCmdID(uBtnID);
	if (pBtn) {
		COLORREF clr = pBtn->GetClr();
		if (m_pAnnotView) {
			if (m_bFillColor) {
				m_pAnnotView->OnThumbFillColor(clr);
			}
			else {
				m_pAnnotView->OnThumbColor(clr);
			}
		}
		else if (m_pTextFormatView) {
			m_pTextFormatView->OnThumbTextClrChange(clr);
		}
	}
}
void CThumbColorDlg::OnColor1()
{
	OnColorX(ID_RP_TEXT_CORLOR1);
}
void CThumbColorDlg::OnColor2()
{
	OnColorX(ID_RP_TEXT_CORLOR2);
}
void CThumbColorDlg::OnColor3()
{
	OnColorX(ID_RP_TEXT_CORLOR3);
}
void CThumbColorDlg::OnColor4()
{
	OnColorX(ID_RP_TEXT_CORLOR4);
}
void CThumbColorDlg::OnColor5()
{
	OnColorX(ID_RP_TEXT_CORLOR5);
}

void CThumbColorDlg::OnFillColor1()
{
	OnFillColorX(ID_RP_ANNOT_FILL_CORLOR1);
}
void CThumbColorDlg::OnFillColor2()
{
	OnFillColorX(ID_RP_ANNOT_FILL_CORLOR2);
}
void CThumbColorDlg::OnFillColor3()
{
	OnFillColorX(ID_RP_ANNOT_FILL_CORLOR3);
}
void CThumbColorDlg::OnFillColor4()
{
	OnFillColorX(ID_RP_ANNOT_FILL_CORLOR4);
}
void CThumbColorDlg::OnFillColor5()
{
	OnFillColorX(ID_RP_ANNOT_FILL_CORLOR5);
}

	
CThumbLineWidthDlg::CThumbLineWidthDlg(CWnd* pParent) : CDialogEx(CThumbFontDlg::IDD, pParent)
{
	m_hBkBrush = NULL;
	m_fLineWidth = 0;

	m_hBkBrush = NULL;
}
CThumbLineWidthDlg::~CThumbLineWidthDlg() {

}

BEGIN_MESSAGE_MAP(CThumbLineWidthDlg, CDialogEx)
	

ON_WM_KEYDOWN()




ON_WM_CTLCOLOR()
ON_MESSAGE(UMSG_COMBO_SEL_CHANGE, &CThumbLineWidthDlg::OnUserMsgComboSelChange)


END_MESSAGE_MAP()
void CThumbLineWidthDlg::DoDataExchange(CDataExchange* pDX)
{
	

	
}
void CThumbLineWidthDlg::InitLineWidth()
{
	BOOL bMatch = FALSE;
	if (m_cmbLineWidth.GetSafeHwnd()) {
		for (int i = 1; i < 13; i++) {
			CString cs;
			cs.Format(L"%d", i);
			int nItem = m_cmbLineWidth.AddString(cs);
			m_cmbLineWidth.SetItemData(nItem, (DWORD_PTR)i);
			if (int(m_fLineWidth) == i) {
				m_cmbLineWidth.SetCurSel(nItem);
				bMatch = TRUE;
			}
		}
	}
	if (!bMatch) {
		CString cs;
		cs.Format(L"%2f", m_fLineWidth);
		m_cmbLineWidth.m_csTitle = cs;
		m_cmbLineWidth.SetWindowText(cs);
	}
}

BOOL CThumbLineWidthDlg::DestroyWindow()
{
	if (m_hBkBrush) {
		::DeleteObject(m_hBkBrush);
	}
	return CDialogEx::DestroyWindow();
}
BOOL CThumbLineWidthDlg::OnInitDialog()
{
	if (!CDialogEx::OnInitDialog()) {
		return FALSE;
	}
	CWnd* pComb = this->GetDlgItem(IDC_COMBO_LINEWIDTH);
	pComb->ShowWindow(SW_HIDE);
	CRect rcComb;
	pComb->GetWindowRect(rcComb);
	this->ScreenToClient(rcComb);
	rcComb.bottom += 300;

	if (!m_cmbLineWidth.Create(WS_CHILD | WS_VISIBLE | WS_VSCROLL | CBS_DROPDOWNLIST | CBS_OWNERDRAWVARIABLE | CBS_HASSTRINGS,
		CRect(0, 0, 0, 0), this, IDC_COMBO_LINEWIDTH)) {
		return -1;
	}

	m_cmbLineWidth.MoveWindow(rcComb);
	m_cmbLineWidth.SetDroppedWidth(300);
	m_cmbLineWidth.SetHooks();
	
	m_cmbLineWidth.SetBackGroundBmp(NULL, 0);
	m_cmbLineWidth.ShowWindow(SW_SHOW);
	InitLineWidth();
	return TRUE;
}

void CThumbLineWidthDlg::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	if (nChar == VK_ESCAPE) {
		return;
	}

	CDialogEx::OnKeyDown(nChar, nRepCnt, nFlags);
}
HBRUSH CThumbLineWidthDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	if (NULL == m_hBkBrush) {
		m_hBkBrush = ::CreateSolidBrush(RGB(247, 247, 247));
	}
	return m_hBkBrush;
}
LRESULT CThumbLineWidthDlg::OnUserMsgComboSelChange(WPARAM wParam, LPARAM lParam)
{
	int ctrlID = (int)wParam;
	WORD xPos, yPos;
	xPos = LOWORD(lParam);
	yPos = HIWORD(lParam);
	
	if (ctrlID == IDC_COMBO_LINEWIDTH)
	{
		int iSel = m_cmbLineWidth.GetCurSel();
		if (iSel >= 0) {
		
			m_pAnnotView->OnThumbLineWidthChanged(iSel);
		}
	}

	CThumbBaseDlg* pParent = (CThumbBaseDlg*)GetParent();
	if (pParent) {
		pParent->EndDialog(IDCANCEL);
	}
	return 0;
}
