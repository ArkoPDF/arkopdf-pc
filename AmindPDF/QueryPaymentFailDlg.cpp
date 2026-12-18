


#include "pch.h"
#include "SkinMgr/SkinMgr.h"
#include "AmindPDF.h"
#include "QueryPaymentFailDlg.h"
#include "afxdialogex.h"
#include "Amd_Language.h"
#include "resource.h"

#include "titlebar/mainfrm_titlebtns.h"



CRoundBtn::CRoundBtn()
{
	m_bRound = TRUE;
	m_bDrawBorder = TRUE;
	m_clrFill = RGB(255, 255, 255);
	m_clrBorder = RGB(255, 255, 255);
	m_clrFillHover = RGB(255, 255, 255);

}
CRoundBtn::~CRoundBtn()
{

}


static void _FillBtnBK(Gdiplus::Graphics&  g, const CRect& rc, COLORREF clrFill) {
	Rect rect(rc.left, rc.top, rc.Width(), rc.Height());
	int cRadius = 5;  

	
	GraphicsPath myPath;
	CRect rcBound = rc;
	
	Pen pen(Color(255, 128, 128, 128), 1.f);
	GraphicsPath path;
	path.AddArc(rcBound.left - rcBound.Height() / 4, rcBound.top, rcBound.Height(), rcBound.Height(), 90, 180);
	path.AddLine(rcBound.left + rcBound.Height() / 4, rcBound.top, rcBound.right, rcBound.top);
	path.AddArc(rcBound.right - rcBound.Height() / 2, rcBound.top, rcBound.Height(), rcBound.Height(), 270, 180);
	path.AddLine(rcBound.right, rcBound.bottom, rcBound.left + rcBound.Height() / 4, rcBound.bottom);
	Color clr;
	clr.SetFromCOLORREF(clrFill);
	SolidBrush brush(clr);
	g.FillPath(&brush, &path);
	
	
	
	
	
	
	

	
	
	
}
static void _DrawRoundRect(Gdiplus::Graphics&  g, const CRect& rc, Color clrBorder)
{
	Rect rect(rc.left, rc.top, rc.Width(), rc.Height());
	int cRadius = 5;  

	
	GraphicsPath myPath;
	CRect rcBound = rc;
	

	Pen pen(clrBorder, 1.f);
	GraphicsPath path;
	path.AddArc(rcBound.left - rcBound.Height() / 4, rcBound.top, rcBound.Height(), rcBound.Height(), 90, 180);
	g.DrawPath(&pen, &path);
	GraphicsPath path_top;
	path_top.AddLine(rcBound.left + rcBound.Height() / 4, rcBound.top, rcBound.right, rcBound.top);
	g.DrawPath(&pen, &path_top);
	GraphicsPath path_right;
	path_right.AddArc(rcBound.right - rcBound.Height() / 2, rcBound.top, rcBound.Height(), rcBound.Height(), 270, 180);
	g.DrawPath(&pen, &path_right);

	GraphicsPath path_bottom;
	path_bottom.AddLine(rcBound.right, rcBound.bottom, rcBound.left + rcBound.Height() / 4, rcBound.bottom);
	g.DrawPath(&pen, &path_bottom);

}
void CRoundBtn::DrawButton(Gdiplus::Graphics&  g, CDC* pDC, IPDF_WindowsDevice* pWinDC)
{
	if (m_bSep) {
		Gdiplus::Pen pen(Color(255, 125, 125, 125));
		int left = m_rect.left + (m_rect.Width()) / 2;
		g.DrawLine(&pen, left, m_rect.top, left, m_rect.bottom);
		return;
	}
	if (!m_bVisible) {
		return;
	}

	
	if (m_bHovering) {
		
		_FillBtnBK(g, m_rect, m_clrFillHover);
	}
	else {
		_FillBtnBK(g, m_rect, m_clrFill);
	}


	if (!m_csText.IsEmpty())
	{
		

		
		CFont* pOldFont = pDC->SelectObject(m_pFont);
		int TitleW = 0;
		int TitleH = 0;
		GetTextSize(TitleW, TitleH);

		
		int yStart = m_rect.top + (m_rect.Height() - TitleH) / 2;
		Color clr = m_clrText;
		int x = m_rect.left + 8;
		CRect rcDraw(x, yStart, x + m_rect.Width(), yStart + TitleH);
		COLORREF clr_old = pDC->SetTextColor(m_clrText.ToCOLORREF());
		pDC->DrawText(m_csText, rcDraw, DT_CENTER | DT_SINGLELINE | DT_NOPREFIX | DT_NOCLIP);
		pDC->SetTextColor(clr_old);
		pDC->SelectObject(pOldFont);

	}

	if (m_bDrawBorder) {
		Color clr;
		clr.SetFromCOLORREF(m_clrBorder);
		_DrawRoundRect(g, m_rect, clr);
	}

}



IMPLEMENT_DYNAMIC(CQueryPaymentFailDlg, CDialogEx)

CQueryPaymentFailDlg::CQueryPaymentFailDlg(CWnd* pParent )
	: CDialogEx(IDD_PAYMENT_FAILED, pParent)
{
	m_pBtnGroup = NULL;
	m_pCurHoveringBtn = NULL;
	m_hBkBrush = NULL;
}

CQueryPaymentFailDlg::~CQueryPaymentFailDlg()
{
}

void CQueryPaymentFailDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CQueryPaymentFailDlg, CDialogEx)
	ON_WM_PAINT()
	ON_WM_CTLCOLOR()
	ON_WM_ERASEBKGND()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_COMMAND(ID_PAYMENT_QUERY_REQUERY, OnRequery)


END_MESSAGE_MAP()



BOOL CQueryPaymentFailDlg::DestroyWindow()
{
	if (m_hBkBrush) {
		::DeleteObject(m_hBkBrush);
	}

	if (m_fontTitle.GetSafeHandle()) {
		m_fontTitle.DeleteObject();
	}
	if (m_fontBtn.GetSafeHandle()) {
		m_fontBtn.DeleteObject();
	}
	if (m_pBtnGroup) {
		delete m_pBtnGroup;
		m_pBtnGroup = NULL;
	}
	return CDialogEx::DestroyWindow();
}

struct _PayPromptFailBtn {
	int uCmdID;
	UINT uTitleID;
};
static _PayPromptFailBtn g_PayFailBtns[] = {
	{ID_PAYMENT_QUERY_REQUERY, IDS_PAYMENT_QUERY_REQUERY}
};

BOOL CQueryPaymentFailDlg::OnInitDialog()
{
	if (!CDialogEx::OnInitDialog()) {
		return FALSE;
	}
	HICON hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
	SetIcon(hIcon, TRUE);

	m_csTip1 = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PAYMENT_QUERY_SORRY);
	m_csTip2 = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PAYMENT_QUERY_FAIL);

	float xScale, yScale;
	theApp.GetCurDPIScale(xScale, yScale);
	float scale = min(xScale, yScale);

	LOGFONT lfFont;
	memset(&lfFont, 0, sizeof(lfFont));
	VERIFY(SystemParametersInfo(SPI_GETICONTITLELOGFONT, sizeof(LOGFONT), &lfFont, 0));
	lfFont.lfHeight = 24 * scale;
	lfFont.lfWeight = FW_NORMAL;
	m_fontTitle.CreateFontIndirect(&lfFont);
	lfFont.lfHeight = 24 * scale;
	lfFont.lfWeight = FW_NORMAL;
	m_fontBtn.CreateFontIndirect(&lfFont);

	
	CRect rcClient;
	this->GetClientRect(rcClient);
	CDC* pDC = this->GetDC();
	CFont* pOldFont = pDC->SelectObject(&m_fontTitle);
	CRect rcCalc;
	pDC->DrawText(m_csTip1, rcCalc, DT_CALCRECT);
	CRect rcText = rcClient;
	rcText.top += 48;
	rcText.bottom = rcText.top + rcCalc.Height();
	
	rcText.top = rcText.bottom + 18;
	rcText.bottom = rcText.top + rcCalc.Height();
	pDC->SelectObject(pOldFont);
	this->ReleaseDC(pDC);

	m_pBtnGroup = new CAmdEdt_ToolBtnGroup(this, FALSE);
	m_pBtnGroup->SetBtnSpace(88);

	int nBtns = sizeof(g_PayFailBtns) / sizeof(_PayPromptFailBtn);
	for (int i = 0; i < nBtns; i++) {
		CRoundBtn* pBtn = new CRoundBtn;
		CString csTitle;
		if (g_PayFailBtns[i].uTitleID > 0) {
			csTitle = CAmdEdt_LanguageMgr::LoadString("AmindPDF", g_PayFailBtns[i].uTitleID);
		}
		pBtn->SetTitleFont(&m_fontBtn);
		pBtn->SetBmpWidth(20, 20);
		pBtn->SetMarginH(12);
		pBtn->m_clrBorder = 0xAAD0E9;
		pBtn->m_clrFill = 0xAAD0E9;
		pBtn->m_clrFillHover = 0xEED0E9;
		
		pBtn->CreateButton(csTitle, NULL, CRect(0, 0, 0, 0), this, this, L"", g_PayFailBtns[i].uCmdID);
		m_pBtnGroup->AddBtn(pBtn, g_PayFailBtns[i].uCmdID);
	}
	CPoint pt(0, 0);
	m_pBtnGroup->SetStartPos(pt, TRUE);
	CRect rcGroup = m_pBtnGroup->GetRect();
	rcGroup.left = rcClient.left + (rcClient.Width() - rcGroup.Width()) / 2;
	rcGroup.top = rcText.bottom + 48;

	CPoint pt2(rcGroup.left, rcGroup.top);
	m_pBtnGroup->SetStartPos(pt2, TRUE);

	return TRUE;
}

BOOL CQueryPaymentFailDlg::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;
}

void CQueryPaymentFailDlg::OnRequery()
{
	EndDialog(ID_PAYMENT_QUERY_REQUERY);
}

void CQueryPaymentFailDlg::OnPaint()
{
	CPaintDC dc(this); 

	float xScale, yScale;
	theApp.GetCurDPIScale(xScale, yScale);
	float scale = min(xScale, yScale);


	CRect rcClient;
	GetClientRect(rcClient);

	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(&dc, rcClient.Width(), rcClient.Height());
	CBitmap* pOldBmp = memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);
	memDC.SetTextColor(CSkinMgr::Get()->m_clrText36.ToCOLORREF());
	memDC.FillSolidRect(rcClient.left, rcClient.top,
		rcClient.Width(), rcClient.Height(), CSkinMgr::Get()->m_clrDlgBg.ToCOLORREF());


	CFont* pOldFont = memDC.SelectObject(&m_fontTitle);
	CRect rcCalc;
	memDC.DrawText(m_csTip1, rcCalc, DT_CALCRECT);
	CRect rcText = rcClient;
	rcText.top += 48;
	rcText.bottom = rcText.top + rcCalc.Height();
	memDC.DrawText(m_csTip1, rcText, DT_CENTER | DT_SINGLELINE);

	rcText.top = rcText.bottom + 18;
	rcText.bottom = rcText.top + rcCalc.Height();
	memDC.DrawText(m_csTip2, rcText, DT_CENTER | DT_SINGLELINE);

	memDC.SelectObject(pOldFont);

	
	
	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);

	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	pWinDC->Attach(memDC.GetSafeHdc());
	if (m_pBtnGroup) {
		m_pBtnGroup->DrawBtns(g, &memDC, pWinDC);
	}
	pWinDC->Release();

	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	if (pOldBmp) {
		memDC.SelectObject(pOldBmp);
	}
	memBmp.DeleteObject();
	memDC.DeleteDC();
}
HBRUSH CQueryPaymentFailDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	if (m_hBkBrush) {
		::DeleteObject(m_hBkBrush);
		m_hBkBrush = NULL;
	}
	m_hBkBrush = ::CreateSolidBrush(CSkinMgr::Get()->m_clrDlgBg.ToCOLORREF());
	return m_hBkBrush;
}
CAmdEdt_TitleBtn* CQueryPaymentFailDlg::HitTestBtns(const CPoint& point)
{
	return m_pBtnGroup->GetBtn(point);
}
void CQueryPaymentFailDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	CDialogEx::OnMouseMove(nFlags, point);

	::SetCursor(::LoadCursor(NULL, IDC_ARROW));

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
void CQueryPaymentFailDlg::OnLButtonDown(UINT nFlags, CPoint point)
{

	CAmdEdt_TitleBtn* pBtn = HitTestBtns(point);
	if (pBtn) {
		pBtn->LButtonDown(point);
		
		return;
	}

	CDialogEx::OnLButtonDown(nFlags, point);
}
void CQueryPaymentFailDlg::OnLButtonUp(UINT nFlags, CPoint point)
{

	CAmdEdt_TitleBtn* pBtn = HitTestBtns(point);
	if (pBtn) {

		pBtn->LButtonUp(point);

	}

	CDialogEx::OnLButtonUp(nFlags, point);
}