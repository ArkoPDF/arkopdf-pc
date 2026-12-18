#include "pch.h"
#include "../AmindPDF.h"
#include "floattoolbar.h"
#include "../resource.h"
#include "../titlebar/mainfrm_titlebtns.h"
#include "../toolpane/maintoolpane.h"
#include "../toolpane/maintoolpane_btns.h"

#include "../Amd_Language.h"
#include "../pdfview.h"
#include "../ui_style.h"
#include "../dlg_widgets.h"
#include "../AmindPDFView.h"
#include "../SkinMgr/SkinMgr.h"
#include "../widgets/soft_shadow.h"


float g_zoomfactors[21] = { 0.01f,0.05f, 0.1f, 0.15f,0.25f,0.33f,0.5f,0.75f, 1.f,1.25f, 1.50f, 2.0f, 3.0f,4.f, 6.f, 8.f, 12.f, 16.f,24.f, 32.f, 64.f };
UINT g_zoomCmds[21] = { ID_ZOOMFACTORS_1, ID_ZOOMFACTORS_5, ID_ZOOMFACTORS_10, ID_ZOOMFACTORS_15, ID_ZOOMFACTORS_25, ID_ZOOMFACTORS_33, ID_ZOOMFACTORS_50, ID_ZOOMFACTORS_75,
ID_ZOOMFACTORS_100, ID_ZOOMFACTORS_125, ID_ZOOMFACTORS_150, ID_ZOOMFACTORS_200, ID_ZOOMFACTORS_300, ID_ZOOMFACTORS_400, ID_ZOOMFACTORS_600, ID_ZOOMFACTORS_800, ID_ZOOMFACTORS_1200,
ID_ZOOMFACTORS_1600, ID_ZOOMFACTORS_2400, ID_ZOOMFACTORS_3200, ID_ZOOMFACTORS_6400 };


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
	
	if (ncm.lfCaptionFont.lfHeight > 20) {
		ncm.lfCaptionFont.lfHeight = 20;
	}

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
		csFamily = FONT_MAIN_TOOLPANE;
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
CAmdEdt_FloatBar::CAmdEdt_FloatBar()
{
	m_uStatus = 0;
	m_pShadow = NULL;
	m_nBlendAplah = 0;
	m_pBackGround = NULL;
	m_bShowCaret = FALSE;
	m_bEditTextEmpty = FALSE;
	
















	










	m_bInExpandBtn = FALSE;


	



	BOOL* arrInBtn[6] = { &m_bInExpandBtn, &m_bInFirstPageBtn,
	&m_bInPrevPageBtn, &m_bInGotoPageBtn, &m_bInNextPageBtn, &m_bInLastPageBtn };

	int n = sizeof(arrInBtn) / sizeof(BOOL*);
	for (int i = 0; i < n; i++) {
		*(arrInBtn[i]) = FALSE;
	}

	m_iPage = 0;
	m_nPageCount = 0;
	m_iStorePage = -1;
	m_iSelStartCaret = m_iSelEndCaret = m_iCurCaret = -1;









}
CAmdEdt_FloatBar::~CAmdEdt_FloatBar()
{
	
	m_pShadow = NULL;
	if (m_pBackGround) {
		delete m_pBackGround;
	}
	_FreePageNumCarets();
}
void CAmdEdt_FloatBar::LayoutBtns(BOOL bMoveWindow)
{
	int old_width = 0;
	if (GetSafeHwnd()) {
		old_width = m_rcLastPageBtn.right;
	}
	HDC hDC = ::GetWindowDC(NULL);
	Gdiplus::Graphics g(hDC);

	
	
	
	
	int nPadding = 6;
	int nSpace = 12;
	int nBtnSize = CSkinMgr::Get()->GetNavBottomViewBtnWidth();
	int nBmpSize = CSkinMgr::Get()->GetBottomViewIconWidth();
	int nTop = nPadding;
	
	int nExpandBtnWidth = CSkinMgr::Get()->GetNavBottomViewExpandBtnWidth();
	m_rcExpandBtn.left = 0;
	m_rcExpandBtn.right = m_rcExpandBtn.left + nPadding + nExpandBtnWidth;
	m_rcExpandBtn.top = 0;
	m_rcExpandBtn.bottom = m_rcExpandBtn.top + nBtnSize + (nPadding*2);
	
	
	m_rcFirstPageBtn.left = m_rcExpandBtn.right + nSpace;
	m_rcFirstPageBtn.right = m_rcFirstPageBtn.left + nBtnSize;
	m_rcFirstPageBtn.top = nTop;
	m_rcFirstPageBtn.bottom = m_rcFirstPageBtn.top + nBtnSize;
	
	m_rcPrevPageBtn.left = m_rcFirstPageBtn.right + nSpace;
	m_rcPrevPageBtn.right = m_rcPrevPageBtn.left + nBtnSize;
	m_rcPrevPageBtn.top = nTop;
	m_rcPrevPageBtn.bottom = m_rcPrevPageBtn.top + nBtnSize;
	
	m_rcGotoPageBtn.left = m_rcPrevPageBtn.right + nSpace;
	CString csPage;
	csPage.Format(L"%d / %d", m_iPage + 1, m_nPageCount);
	
	int w, h = 0;
	CSkinMgr::MeasureText(g, csPage, CSkinMgr::Get()->m_csFontMain,
		CSkinMgr::Get()->m_fBottomViewBarFontsize, Gdiplus::FontStyleRegular, w, h);
	m_rcGotoPageBtn.right = m_rcGotoPageBtn.left + nPadding * 2 + w + nPadding * 2;
	m_rcGotoPageBtn.top = nTop;
	m_rcGotoPageBtn.bottom = m_rcGotoPageBtn.top + nBtnSize;
	m_rcGotoPageBtn.InflateRect(0, 4);
	
	m_rcNextPageBtn.left = m_rcGotoPageBtn.right + nSpace;
	m_rcNextPageBtn.right = m_rcNextPageBtn.left + nBtnSize;
	m_rcNextPageBtn.top = nTop;
	m_rcNextPageBtn.bottom = m_rcNextPageBtn.top + nBtnSize;
	
	m_rcLastPageBtn.left = m_rcNextPageBtn.right + nSpace;
	m_rcLastPageBtn.right = m_rcLastPageBtn.left + nBtnSize;
	m_rcLastPageBtn.top = nTop;
	m_rcLastPageBtn.bottom = m_rcLastPageBtn.top + nBtnSize;
	


	::ReleaseDC(NULL, hDC);
	if (bMoveWindow) {
		if (GetSafeHwnd()) {
			if (old_width > 0 && old_width != m_rcLastPageBtn.right) {
				int dx = m_rcLastPageBtn.right - old_width;
				CRect rc;
				GetWindowRect(&rc);
				this->GetParent()->ScreenToClient(&rc);
				rc.InflateRect(dx / 2, 0);
				MoveWindow(rc);
			}
		}
	}
	
	if (m_TipCtrl.GetSafeHwnd()) {
		CRect* Btns[6] = {&m_rcExpandBtn,&m_rcFirstPageBtn,&m_rcPrevPageBtn,&m_rcGotoPageBtn,&m_rcNextPageBtn,&m_rcLastPageBtn };
		UINT Tips[6] = { 
			IDS_TIP_FLOATBAR_BTN_EXPAND,IDS_GOTO_FIRSTPAGE, ID_TIP_MBTN_BASIC_PREVPAGE, ID_TIP_MBTN_BASIC_PAGENUM, ID_TIP_MBTN_BASIC_NEXTPAGE, IDS_GOTO_LASTPAGE
			};
		int nBtns = sizeof(Btns) / sizeof(CRect*);
		for (int i = 0; i < nBtns; i++) {
			m_TipCtrl.DelTool(this, i+2024);
			CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", Tips[i]);
			m_TipCtrl.AddTool(this, cs, *Btns[i], i+2024);
			CRect rc = *Btns[i];
			rc.OffsetRect(0, -rc.Height());
		
		}
	}
	
}
void CAmdEdt_FloatBar::CalcSize(int& w, int& h)
{
	w = 0;
	h = 0;
	LayoutBtns();
	int nPadding = 6;
	w = m_rcLastPageBtn.right + nPadding;
	h = m_rcLastPageBtn.bottom + nPadding;

}
void CAmdEdt_FloatBar::SetCurPageToToolPane(int iPage, int nPageCount)
{
	m_iPage = iPage;
	m_nPageCount = nPageCount;
	LayoutBtns(TRUE);
	Invalidate();
}
void CAmdEdt_FloatBar::SetZoomFactor(float fScale)
{
	






}
void CAmdEdt_FloatBar::SetViewLayoutMode(int nMode) 
{
	






}

BEGIN_MESSAGE_MAP(CAmdEdt_FloatBar, CWnd)
	ON_WM_CREATE()
	ON_WM_DESTROY()
	ON_WM_PAINT()
	ON_WM_ERASEBKGND()
	ON_WM_SIZE()
	ON_WM_MOVE()
	ON_WM_SHOWWINDOW()
	ON_MESSAGE(WM_AMD_THEME_CHANGED, OnThemeChanged)
	ON_WM_LBUTTONUP()
	ON_WM_LBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_WM_RBUTTONDOWN()
	ON_WM_RBUTTONUP()
	ON_WM_TIMER()
	ON_WM_SETFOCUS()
	ON_WM_KEYDOWN()
	
	ON_MESSAGE(WM_IDLEUPDATECMDUI, OnIdleUpdateCmdUI)
	ON_MESSAGE(WM_MOUSELEAVE, OnMouseLeave)
	ON_MESSAGE(WM_MOUSEHOVER, OnMouseHover)
	ON_COMMAND(ID_VIEWBTN_NAIL, OnBtnNail)

	ON_COMMAND_RANGE(ID_ZOOMFACTORS_1, ID_ZOOMFACTORS_6400, OnZoomTo)
END_MESSAGE_MAP()

BOOL CAmdEdt_FloatBar::PreTranslateMessage(MSG* pMsg)
{
	if (pMsg->message == WM_MOUSEMOVE) {
		if (m_TipCtrl.GetSafeHwnd()) {
			m_TipCtrl.RelayEvent(pMsg);
		}
	}
	return CWnd::PreTranslateMessage(pMsg);
}
void CAmdEdt_FloatBar::OnZoomTo(UINT nID)
{
	


















}




int CAmdEdt_FloatBar::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;
	EnableToolTips(TRUE);
	m_TipCtrl.Create(this);
	m_TipCtrl.Activate(TRUE);
	m_TipCtrl.SetTipTextColor(RGB(98, 98, 98));
	m_TipCtrl.SetDelayTime(500);

	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	pSkinMgr->LoadBottomViewBarIcons();
	return 0;
}
void CAmdEdt_FloatBar::OnDestroy()
{
	if (m_TipCtrl.GetSafeHwnd()) {
		m_TipCtrl.DestroyWindow();
	}
	CWnd::OnDestroy();
}

static void _DrawRoundRectange(Gdiplus::Graphics& g, float x, float y, float Width, float Height, float arcSize, Gdiplus::Color lineColor, float lineWidth, BOOL fillPath, Gdiplus::Color fillColor)
{
	
	float hew = Width / arcSize / 2;
	float heh = Height / arcSize / 2;

	
	if (fabs(hew - heh) > 10)
	{
		hew = heh = hew > heh ? heh : hew;
	}

	
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);


	
	Gdiplus::GraphicsPath roundRectPath;

	
	roundRectPath.AddLine(x + hew, y, x + Width - hew, y);  
	roundRectPath.AddArc(x + Width - 2 * hew, y, 2 * hew, 2 * heh, 270, 90); 

	roundRectPath.AddLine(x + Width, y + heh, x + Width, y + Height - heh);  
	roundRectPath.AddArc(x + Width - 2 * hew, y + Height - 2 * heh, 2 * hew, 2 * heh, 0, 90); 

	roundRectPath.AddLine(x + Width - hew, y + Height, x + hew, y + Height);  
	roundRectPath.AddArc(x, y + Height - 2 * heh, 2 * hew, 2 * heh, 90, 90); 

	roundRectPath.AddLine(x, y + Height - heh, x, y + heh);  
	roundRectPath.AddArc(x, y, 2 * hew, 2 * heh, 180, 90); 

	
	if (fillPath)
	{
		if (fillColor.GetAlpha() == 0)
		{
			fillColor = lineColor; 
		}

		
		Gdiplus::SolidBrush brush(fillColor);

		
		g.FillPath(&brush, &roundRectPath);
	}
	
	Gdiplus::Pen pen(lineColor, lineWidth);
	
	g.DrawPath(&pen, &roundRectPath);
}
void CAmdEdt_FloatBar::GetRealClient(const CRect& rcClient, CRect& rect)
{
	rect = rcClient;
	rect.DeflateRect(SHADOW_HEIGHT, SHADOW_HEIGHT);
}
static void _DrawCmnBtn(CDC* pDC, IPDF_WindowsDevice* pWinDC, Gdiplus::Graphics& g,
	CRect rcBtn, IPDF_DIBitmap* pBmp, 
	BOOL bHovering, BOOL bChecked) {
	
	COLORREF clr_bg = CSkinMgr::Get()->m_clrBottomViewBarBtnHovering.ToCOLORREF();
	if (bHovering || bChecked) {
		Gdiplus::Color c;
		c.SetFromCOLORREF(clr_bg);
		_DrawRoundRectange(g, (Gdiplus::REAL)rcBtn.left, (Gdiplus::REAL)rcBtn.top,
			(Gdiplus::REAL)rcBtn.Width(), (Gdiplus::REAL)rcBtn.Height(),
			4.3f, c, 1.0f, TRUE, c);
	}
	if (pBmp) {
		int left = rcBtn.left + (rcBtn.Width() - pBmp->GetWidth()) / 2;
		int top = rcBtn.top + (rcBtn.Height() - pBmp->GetHeight()) / 2;
		pWinDC->SetDIBits(pBmp, left, top);
	}

}
static void _DrawComboBtn(CDC* pDC, Gdiplus::Graphics& g,
	IPDF_WindowsDevice* pWinDC, CRect rcBtn,
	COLORREF clr_bg, COLORREF clr_fill,
	IPDF_DIBitmap* pBmp, CRect rcDropBtn)
{

	CBrush br;
	br.CreateSolidBrush(clr_fill);
	CPen pen;
	pen.CreatePen(PS_SOLID, 1, clr_bg);
	CPen* pOldPen = pDC->SelectObject(&pen);
	CBrush* pOldBr = pDC->SelectObject(&br);
	pDC->RoundRect(&rcBtn, CPoint(6, 6));
	pDC->SelectObject(pOldBr);
	pDC->SelectObject(pOldPen);
	br.DeleteObject();
	pen.DeleteObject();
	int nPadding = 12;
	int left = rcBtn.left;
	if (pBmp) {
		left += 4;
		int top = rcBtn.top + (rcBtn.Height() - pBmp->GetHeight()) / 2;
		pWinDC->SetDIBits(pBmp, left, top);
		left += pBmp->GetWidth();
		left += nPadding;
	}
	int nDropW = 16;
	CRect rcDrop;
	if (!rcDropBtn.IsRectEmpty()) {

		rcDrop = rcDropBtn;
		rcDrop.left += (rcDropBtn.Width() / 2 - 8);
		rcDrop.right = rcDrop.left + 8;
		rcDrop.top = (rcDrop.top + rcDrop.Height() / 2) - 2;
		rcDrop.bottom = rcDrop.top + 4;

		int tr_left = rcDrop.left;
		int tr_right = rcDrop.right;
		int tr_top = rcDrop.top;
		int tr_bottom = rcDrop.bottom;
		int tr_mid = rcDrop.left + rcDrop.Width() / 2;
		Gdiplus::SolidBrush br3(Gdiplus::Color(255, 54, 54, 54));
		PointF pts[3] = { PointF(tr_left, tr_top), PointF(tr_right, tr_top), PointF(tr_mid, tr_bottom) };
		g.FillPolygon(&br3, pts, 3);

	}
}


static void _DrawCombo(CDC* pDC, Gdiplus::Graphics& g,
	IPDF_WindowsDevice* pWinDC, CRect rcBtn,
	Color clr_bg, Color clr_fill,
	const CString& csText, CRect rcDropBtn)
{
	












	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CSkinMgr::DrawRoundRect(g, rcBtn, 6, 1, 
		pSkinMgr->m_clrBottomViewBarBorder, TRUE, pSkinMgr->m_clrBottomViewBarBg);
	BOOL bDrop = !rcDropBtn.IsRectEmpty();
	int nPadding = 12;
	int left = rcBtn.left + (bDrop ? nPadding : 0);
	if (!csText.IsEmpty()) {
		CRect rcText = rcBtn;
		rcText.left = left;

		int w, h = 0;
		CSkinMgr::MeasureText(g, csText, pSkinMgr->m_csFontMain, 
			pSkinMgr->m_fBottomViewBarFontsize,
			FontStyleRegular, w, h);
		















		left += w;
		RectF rcF;
		rcF.X = rcText.left;
		rcF.Y = rcText.top;
		rcF.Width = rcText.Width();
		rcF.Height = rcText.Height();
		CSkinMgr::DrawText(g, csText, rcF, !bDrop, FALSE, TRUE, 
			pSkinMgr->m_clrBottomViewBarEditText,
			pSkinMgr->m_csFontMain,
			pSkinMgr->m_fBottomViewBarFontsize,
			FontStyleRegular);
	}
	int nDropW = 16;
	CRect rcDrop;
	if (bDrop) {
		
		rcDrop = rcDropBtn;
		rcDrop.left += (rcDropBtn.Width() / 2 - 8);
		rcDrop.right = rcDrop.left + 8;
		rcDrop.top = (rcDrop.top + rcDrop.Height() / 2) - 2;
		rcDrop.bottom = rcDrop.top + 4;

		int tr_left = rcDrop.left;
		int tr_right = rcDrop.right;
		int tr_top = rcDrop.top;
		int tr_bottom = rcDrop.bottom;
		int tr_mid = rcDrop.left + rcDrop.Width() / 2;
		Gdiplus::SolidBrush br3(Gdiplus::Color(255, 54, 54, 54));
		PointF pts[3] = { PointF(tr_left, tr_top), PointF(tr_right, tr_top), PointF(tr_mid, tr_bottom) };
		g.FillPolygon(&br3, pts, 3);

	}
}
void CAmdEdt_FloatBar::_DrawEdit(Gdiplus::Graphics& g)
{
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	Color clr_bg = pSkinMgr->m_clrBottomViewBarEditBg;
	Color clr_border = m_bInGotoPageBtn ? pSkinMgr->m_clrBottomViewBarEditBorderHov : pSkinMgr->m_clrBottomViewBarEditBorderNormal;
	CString csText = FormatPageNum();

	CSkinMgr::DrawRoundRect(g, m_rcGotoPageBtn, 6, 1,
		clr_border, TRUE, clr_bg);

	if (!csText.IsEmpty()) {
		CRect rcText = m_rcGotoPageBtn;
		if (m_iSelStartCaret >= 0 && m_iSelEndCaret >= 0 && m_iSelStartCaret!= m_iSelEndCaret) {
			CRect rcSel = _GetCurSelRect();
			if (!rcSel.IsRectEmpty()) {
				CSkinMgr::FilleRect(g, rcSel, pSkinMgr->m_clrBottomViewBarEditSelTextBg);
			}
		}
	
		int w, h = 0;
		CSkinMgr::MeasureText(g, csText, pSkinMgr->m_csFontMain,
			pSkinMgr->m_fBottomViewBarFontsize,
			FontStyleRegular, w, h);
		
		RectF rcF;
		rcF.X = rcText.left;
		rcF.Y = rcText.top;
		rcF.Width = rcText.Width();
		rcF.Height = rcText.Height();
		CSkinMgr::DrawText(g, csText, rcF, TRUE, FALSE, TRUE,
			pSkinMgr->m_clrBottomViewBarEditText,
			pSkinMgr->m_csFontMain,
			pSkinMgr->m_fBottomViewBarFontsize,
			FontStyleRegular);

		if (m_bEditTextEmpty) {
			CRect rcNum = _GetPageNumRect();
			CSkinMgr::FilleRect(g, rcNum, pSkinMgr->m_clrBottomViewBarEditBg);
		}
	}

}
void CAmdEdt_FloatBar::_StartDrawEditCaret()
{
	if (m_iCurCaret >= 0) {
		m_bShowCaret = TRUE;
		CPoint pt1, pt2;
		_GetCaretPos(m_iCurCaret, pt1, pt2);
		CRect rcCaret(pt1.x, pt1.y, pt2.x, pt2.y);
		rcCaret.InflateRect(2, 0);
		InvalidateRect(rcCaret);
		SetTimer(1, 500, NULL);
	}
	
}
void CAmdEdt_FloatBar::_DrawEditCaret(Gdiplus::Graphics& g)
{
	if (m_iCurCaret >= 0) {
		if (m_bShowCaret) {
			CSkinMgr* pSkinMgr = CSkinMgr::Get();
			Color clr = pSkinMgr->m_clrText89;
			CPoint pt1, pt2;
			_GetCaretPos(m_iCurCaret, pt1, pt2);
			CRect rcCaret(pt1.x, pt1.y, pt2.x + 1, pt2.y);

			CSkinMgr::FilleRect(g, rcCaret, clr);
		}
		
		m_bShowCaret = !m_bShowCaret;
	}
}
void CAmdEdt_FloatBar::_EndDrawEditCaret()
{
	m_bShowCaret = FALSE;
	if (m_iCurCaret >= 0) {
		CPoint pt1, pt2;
		_GetCaretPos(m_iCurCaret, pt1, pt2);
		CRect rcCaret(pt1.x, pt1.y, pt2.x, pt2.y);
		rcCaret.InflateRect(2, 0);
		InvalidateRect(rcCaret);	
	}
	m_iCurCaret = -1;
	KillTimer(1);
}
void CAmdEdt_FloatBar::OnPaint()
{
	CPaintDC dc(this);
	CRect rcClient;
	this->GetClientRect(rcClient);

	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(&dc, rcClient.Width(), rcClient.Height());
	CBitmap* pOldBmp = memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);
	memDC.FillSolidRect(rcClient.left, rcClient.top, rcClient.Width(), rcClient.Height(), CSkinMgr::Get()->m_clrBottomViewBarBg.ToCOLORREF());
	
	
	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	pWinDC->Attach(memDC.GetSafeHdc());
	
	
	









	
	CRect rcRealClient = rcClient;
	
	
	
	CSkinMgr::DrawRoundRect(g, rcRealClient, 10, 1,
		pSkinMgr->m_clrBottomViewBarBorder, TRUE, pSkinMgr->m_clrBottomViewBarBg);
		
	
	Color clrExpand = m_bInExpandBtn ? pSkinMgr->m_clrBottomViewBarExpandBtnHovering : pSkinMgr->m_clrBottomViewBarExpandBtnNormal;
	CRect rcExpandBody = rcRealClient;
	rcExpandBody.right = m_rcFirstPageBtn.left;
	CSkinMgr::DrawRoundRect(g, rcExpandBody, 10, 1,
		pSkinMgr->m_clrBottomViewBarBorder, TRUE, clrExpand);
	CRect rcErease = rcRealClient;
	rcErease.left = m_rcExpandBtn.right;
	rcErease.right = m_rcFirstPageBtn.right;
	rcErease.DeflateRect(0, 1);
	CSkinMgr::FilleRect(g, rcErease, pSkinMgr->m_clrBottomViewBarBg);
	IPDF_DIBitmap* pExpandBmp = pSkinMgr->GetBottomViewIcon(ICON_BOTTOMVIEWBAR_SHRINK);
	if (pExpandBmp) {
		int top = m_rcExpandBtn.top + (m_rcExpandBtn.Height() - pExpandBmp->GetHeight()) / 2;
		int left = m_rcExpandBtn.left + (m_rcExpandBtn.Width() - pExpandBmp->GetWidth()) / 2;
		pWinDC->SetDIBits(pExpandBmp, left, top);
	}
	

	
	CTypedPtrArray<CPtrArray, CRect*> arrBtns;
	
	arrBtns.Add(&m_rcFirstPageBtn); arrBtns.Add(&m_rcPrevPageBtn); arrBtns.Add(&m_rcNextPageBtn);
	arrBtns.Add(&m_rcLastPageBtn);
	BOOL arrInBtn[4] = {m_bInFirstPageBtn,
	m_bInPrevPageBtn, m_bInNextPageBtn, m_bInLastPageBtn};
	
	IPDF_DIBitmap* arrBmps[4] = { pSkinMgr->GetBottomViewIcon(m_iPage > 0 ? ICON_BOTTOMVIEWBAR_FIRSTPAGE : ICON_BOTTOMVIEWBAR_FIRSTPAGE_COLD),
	pSkinMgr->GetBottomViewIcon(m_iPage > 0 ? ICON_BOTTOMVIEWBAR_PREVPAGE : ICON_BOTTOMVIEWBAR_PREVPAGE_COLD), 
		pSkinMgr->GetBottomViewIcon((m_iPage < (m_nPageCount-1)) ? ICON_BOTTOMVIEWBAR_NEXTPAGE : ICON_BOTTOMVIEWBAR_NEXTPAGE_COLD),
	pSkinMgr->GetBottomViewIcon((m_iPage < (m_nPageCount - 1)) ? ICON_BOTTOMVIEWBAR_LASTPAGE : ICON_BOTTOMVIEWBAR_LASTPAGE_COLD) };
	int nBtns = arrBtns.GetSize();
	for (int i = 0; i < nBtns; i++) {
		_DrawCmnBtn(&memDC, pWinDC, g, 
			*arrBtns[i], arrBmps[i], arrInBtn[i],FALSE);
	}
	
	
	
	{
		






		_DrawEdit(g);
		_DrawEditCaret(g);
		










		
	}
	
	
	
	
	
	


	pWinDC->Release();
	
	if (m_nBlendAplah > 10) {
		BLENDFUNCTION bf;
		bf.BlendOp = AC_SRC_OVER;
		bf.BlendFlags = 0;
		bf.AlphaFormat = 0;
		bf.SourceConstantAlpha = m_nBlendAplah;
		dc.AlphaBlend(0, 0, rcClient.Width(), rcClient.Height(),
			&memDC, 0, 0, rcClient.Width(), rcClient.Height(), bf);
	}
	else {
		dc.FillSolidRect(rcClient.left, rcClient.top, rcClient.Width(), rcClient.Height(), CSkinMgr::Get()->m_clrBottomViewBarBg.ToCOLORREF());
		dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	}
	if (pOldBmp) {
		memDC.SelectObject(pOldBmp);
	}

	memBmp.DeleteObject();
	memDC.DeleteDC();
}























































































































BOOL CAmdEdt_FloatBar::OnEraseBkgnd(CDC* )
{
	
	
	return TRUE;
}

void CAmdEdt_FloatBar::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);
	if (cx == 0 || cy == 0)
		return;

	CRgn rgn;
	rgn.CreateRoundRectRgn(0, 0, cx, cy, 10, 10);
	SetWindowRgn((HRGN)rgn.Detach(), TRUE);
	LayoutBtns();
	SyncShadow();
}

void CAmdEdt_FloatBar::HideShadow()
{
	if (m_pShadow != NULL) {
		m_pShadow->ForceOff();
	}
	
	softshadow::UnregisterViewBarShadow(GetSafeHwnd());
}

void CAmdEdt_FloatBar::ShowShadow()
{
	SyncShadow();
}

void CAmdEdt_FloatBar::SyncShadow()
{
	
	
	
	
	if (GetSafeHwnd() == NULL) {
		return;
	}
	CWnd* pParent = GetParent();
	if (pParent == NULL || pParent->GetSafeHwnd() == NULL) {
		return;
	}
	softshadow::RegisterViewBarShadow(pParent->GetSafeHwnd(), GetSafeHwnd(),
		softshadow::ViewBarShadowStyle_Bar, 5.0f);
}
void CAmdEdt_FloatBar::OnMove(int , int )
{
	SyncShadow();
}

void CAmdEdt_FloatBar::OnShowWindow(BOOL bShow, UINT nStatus)
{
	CWnd::OnShowWindow(bShow, nStatus);
	SyncShadow();
}

LRESULT CAmdEdt_FloatBar::OnThemeChanged(WPARAM , LPARAM )
{
	SyncShadow();
	return 0;
}
void CAmdEdt_FloatBar::OnTimer(UINT_PTR nIDEvent)
{
	if (nIDEvent == 1) {
		CPoint pt1, pt2;
		_GetCaretPos(m_iCurCaret, pt1, pt2);
		CRect rcCaret(pt1.x, pt1.y, pt2.x, pt2.y);
		rcCaret.InflateRect(2, 2);
		InvalidateRect(rcCaret);
		return;
	}
	if (nIDEvent == 2) {
		if (m_iStorePage == -1) {
			m_iStorePage = m_iPage;
			return;
		}
		else if (m_iStorePage == m_iPage) {
			KillTimer(2);
			CAmdEdt_PDFView* pView = (CAmdEdt_PDFView*)GetParent();
			if (!pView)
				return;
			m_iStorePage = -1;
			pView->GotoPage(m_iPage);
			m_iSelStartCaret = m_iSelEndCaret = -1;
			
		}
		m_iStorePage = -1;
		return;
	}
}
void CAmdEdt_FloatBar::OnSetFocus(CWnd* pOldWnd)
{

}
void CAmdEdt_FloatBar::_ReplaceEditText(UINT nChar)
{
	KillTimer(2);
	if (m_bEditTextEmpty || m_iSelStartCaret < 0 || m_iSelEndCaret < 0) {
		return;
	}
	int start = m_iSelStartCaret;
	int end = m_iSelEndCaret;
	if (start > end) {
		int temp = start;
		start = end;
		end = temp;
	}
	CString csNew;
	CString csNum = GetPageNumText();
	int nLen = csNum.GetLength();
	CString cs;
	cs += (wchar_t)nChar;
	if (start > 0 && end < nLen) {
		csNew = csNum.Left(start) + cs + csNum.Right(nLen - end);
	}
	else if (start == 0 && end < nLen) {
		csNew = cs + csNum.Right(nLen - end);
	}
	else if (start > 0 && end == nLen) {
		csNew = csNum.Left(start) + cs;
	}
	else if (start == 0 && end == nLen) {
		csNew += (wchar_t)nChar;
	}

	if (csNew.IsEmpty()) {
		m_iStorePage = -1;
		return;
	}
	int iPage = (_wtoi(csNew)-1);
	if (iPage > m_nPageCount || iPage < 0) {
		m_iStorePage = -1;
		return;
	}
	m_bEditTextEmpty = FALSE;
	m_iPage = iPage;
	m_iCurCaret = start + 1;
	LayoutBtns(TRUE);
	_BuildPageNumCarets();
	m_iSelStartCaret = m_iSelEndCaret = -1;
	InvalidateRect(m_rcGotoPageBtn);
	

	SetTimer(2, 200, NULL);
}
void CAmdEdt_FloatBar::_InsertEditText(UINT nChar)
{
	if (m_iCurCaret < 0) {
		return;
	}
	KillTimer(2);
	CString csNew;
	
	if (m_bEditTextEmpty) {
		csNew += (wchar_t)nChar;
	}
	else {
		CString csNum = GetPageNumText();
		int nLen = csNum.GetLength();
		
		if (m_iCurCaret == 0) {
			CString cs;
			cs += (wchar_t)nChar;
			csNew = cs + csNum;
		}
		else if (m_iCurCaret == nLen) {
			csNew = csNum;
			csNew += (wchar_t)nChar;
		}
		else {
			CString cs;
			cs += (wchar_t)nChar;
			csNew = csNum;
			csNew.Insert(m_iCurCaret, cs);
		}
	}
	
	if (csNew.IsEmpty()) {
		m_iStorePage = -1;
		return;
	}
	int iPage = (_wtoi(csNew) - 1);
	if (iPage > m_nPageCount || iPage < 0) {
		m_iStorePage = -1;
		return;
	}
	m_bEditTextEmpty = FALSE;
	m_iPage = iPage;
	m_iCurCaret++;
	LayoutBtns(TRUE);
	_BuildPageNumCarets();
	InvalidateRect(m_rcGotoPageBtn);

	SetTimer(2, 200, NULL);
}
void CAmdEdt_FloatBar::_BackSpaceEditText()
{
	if (m_iCurCaret <= 0 || m_bEditTextEmpty) {
		return;
	}
	if (m_iSelStartCaret >= 0
		&& m_iSelEndCaret > 0
		&& m_iSelEndCaret != m_iSelStartCaret) {
		_DeleteEditText();
		return;
	}
	int iPrev = m_iCurCaret - 1;
	CString csNum = GetPageNumText();
	csNum.Delete(iPrev);
	if (csNum.IsEmpty()) {
		m_bEditTextEmpty = TRUE;
		m_iCurCaret = 0;
		InvalidateRect(m_rcGotoPageBtn);
		return;
	}

	int iPage = (_wtoi(csNum) - 1);
	if (iPage > m_nPageCount || iPage < 0) {
		m_iStorePage = -1;
		return;
	}
	m_bEditTextEmpty = FALSE;
	m_iPage = iPage;
	m_iCurCaret--;
	
	LayoutBtns(TRUE);
	_BuildPageNumCarets();
	InvalidateRect(m_rcGotoPageBtn);

	SetTimer(2, 200, NULL);

}
void CAmdEdt_FloatBar::_DeleteEditText()
{
	if (m_bEditTextEmpty || m_iCurCaret < 0 || m_iSelStartCaret < 0 || m_iSelEndCaret < 0) {
		return;
	}
	CString csNum = GetPageNumText();
	int nLen = csNum.GetLength();
	if (m_iSelStartCaret >= 0 
		&& m_iSelEndCaret > 0 
		&& m_iSelEndCaret != m_iSelStartCaret) {

		int start = m_iSelStartCaret;
		int end = m_iSelEndCaret;
		if (start > end) {
			int temp = start;
			start = end;
			end = temp;
		}
		CString csNew;
		if (start > 0 && end < nLen) {
			csNew = csNum;
			csNew.Delete(start, end - start);
			m_iCurCaret = start;
		}
		else if (start == 0 && end < nLen) {
			csNew = csNum.Right(nLen - end);
			m_iCurCaret = 0;
		}
		else if (start > 0 && end == nLen) {
			csNew = csNum.Left(start);
			m_iCurCaret = start;
		}
		else if (start == 0 && end == nLen) {
			csNew = L"";
			m_iCurCaret = 0;
		}

		if (csNew.IsEmpty()) {
			m_iStorePage = -1;
			m_iCurCaret = 0;
			m_bEditTextEmpty = TRUE;
			m_iSelStartCaret = m_iSelEndCaret = -1;
			InvalidateRect(m_rcGotoPageBtn);
			return;
		}
		int iPage = (_wtoi(csNew) - 1);
		if (iPage > m_nPageCount || iPage < 0) {
			m_iStorePage = -1;
			return;
		}
		m_bEditTextEmpty = FALSE;
		m_iPage = iPage;
		
		LayoutBtns(TRUE);
		_BuildPageNumCarets();
		m_iSelStartCaret = m_iSelEndCaret = -1;
		InvalidateRect(m_rcGotoPageBtn);


		SetTimer(2, 200, NULL);
		return;
	}

	
	if (nLen == m_iCurCaret) {
		return;
	}
	csNum.Delete(m_iCurCaret);
	if (csNum.IsEmpty()) {
		m_bEditTextEmpty = TRUE;
		m_iCurCaret = 0;
		InvalidateRect(m_rcGotoPageBtn);
		return;
	}

	int iPage = (_wtoi(csNum) - 1);
	if (iPage > m_nPageCount || iPage < 0) {
		m_iStorePage = -1;
		return;
	}
	m_bEditTextEmpty = FALSE;
	m_iPage = iPage;
	
	LayoutBtns(TRUE);
	_BuildPageNumCarets();
	InvalidateRect(m_rcGotoPageBtn);

	SetTimer(2, 200, NULL);
}
void CAmdEdt_FloatBar::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	if (m_iCurCaret >= 0) {
		switch (nChar)
		{
		case VK_LEFT:
			m_iCurCaret = _GetPreviousCaret();
			break;
		case VK_RIGHT:
			m_iCurCaret = _GetNextCaret();
			break;
		case VK_BACK:
			_BackSpaceEditText();
			break;
		case VK_DELETE:
			_DeleteEditText();
			break;
		default:
		{
			if (nChar >= 0x30 && nChar <= 0x39) {
				if (m_iSelStartCaret >= 0 && m_iSelEndCaret >= 0) {
					_ReplaceEditText(nChar);
				}
				else if (m_iCurCaret >= 0) {
					_InsertEditText(nChar);
				}
			}
		}
		break;
		}
	}
	
	CWnd::OnKeyDown(nChar, nRepCnt, nFlags);
}
void CAmdEdt_FloatBar::OnLButtonDown(UINT nFlags, CPoint point)
{
	m_ptLBtnDown = point;

	if (m_iSelStartCaret >= 0 && m_iSelEndCaret >= 0 && m_iSelEndCaret != m_iSelStartCaret) {
		
		CRect rcSel = _GetCurSelRect();
		m_iSelStartCaret = m_iSelEndCaret = -1;
		if (!rcSel.IsRectEmpty()) {
			rcSel.InflateRect(2, 2);
			InvalidateRect(rcSel);
		}
		
	}
	m_iSelStartCaret = m_iSelEndCaret = -1;
	int iOldCaret = m_iCurCaret;
	if (m_bEditTextEmpty) {
		m_iCurCaret = 0;
	}
	else {
		m_iCurCaret = _GetCarets(point);
	}
	
	if (m_iCurCaret != iOldCaret) {
		if (m_iCurCaret >= 0) {
			_StartDrawEditCaret();
		}
		else {
			if (iOldCaret >= 0) {
				_EndDrawEditCaret();
			}
		}

		if (iOldCaret >= 0) {
			InvalidateRect(m_rcGotoPageBtn);
		}

	}
	
	
	CWnd::OnLButtonDown(nFlags, point);
}

void CAmdEdt_FloatBar::OnLButtonUp(UINT nFlags, CPoint point)
{
	if (m_rcGotoPageBtn.PtInRect(point)) {
		if (m_bEditTextEmpty) {
			return;
		}
		int iCaret = _GetCarets(point);
		if (iCaret >= 0 && m_iSelStartCaret >=0 && (m_iSelStartCaret != iCaret)) {
			m_iSelEndCaret = iCaret;
			InvalidateRect(m_rcGotoPageBtn);
		}
	}
	CRect* arrRects[6] = {&m_rcExpandBtn, &m_rcFirstPageBtn,&m_rcPrevPageBtn,
	&m_rcGotoPageBtn,&m_rcNextPageBtn,&m_rcLastPageBtn,};
	BOOL arrEnable[6] = { TRUE, m_iPage > 0, m_iPage > 0,
		TRUE, m_iPage < m_nPageCount, m_iPage < m_nPageCount};
	
	int nBtns = sizeof(arrRects) / sizeof(CRect*);
	for (int i = 0; i < nBtns; i++) {
		if (!arrEnable[i]) {
			continue;
		}
		if (arrRects[i]->PtInRect(point) 
			&& arrRects[i]->PtInRect(m_ptLBtnDown)) {
			if (i == 0) {
				OnClickShrink();
			}
			else if (i == 1) {
				OnClickFirstPage();
			}
			else if (i == 2) {
				OnClickPrevPage();
			}
			else if (i == 3) {
				OnClickGotoPage(); 
			}
			else if (i == 4) {
				OnClickNextPage();
			}
			else if (i == 5) {
				OnClickLastPage();
			}
		}
	}
	m_ptLBtnDown = CPoint(-1, -1);
	CWnd::OnLButtonUp(nFlags, point);
}

















void CAmdEdt_FloatBar::OnClickShrink() {
	CAmdEdt_PDFView* pView = (CAmdEdt_PDFView*)GetParent();
	if (!pView)
		return;
	pView->ShowReadBarOrPane(this, FALSE);
}

void CAmdEdt_FloatBar::OnClickFirstPage()
{
	if (m_iPage == 0) {
		return;
	}
	CAmdEdt_PDFView* pView = (CAmdEdt_PDFView*)GetParent();
	if (!pView)
		return;
	pView->GotoPage(0);
	m_iPage = 0;

	CRect rc;
	rc.UnionRect(m_rcFirstPageBtn, m_rcLastPageBtn);
	InvalidateRect(rc);
}
void CAmdEdt_FloatBar::OnClickPrevPage()
{
	if (m_iPage == 0) {
		return;
	}
	CAmdEdt_PDFView* pView = (CAmdEdt_PDFView*)GetParent();
	if (!pView)
		return;
	--m_iPage;
	if (m_iPage < 0) {
		m_iPage = 0;
	}
	pView->GotoPage(m_iPage);

	CRect rc;
	rc.UnionRect(m_rcFirstPageBtn, m_rcLastPageBtn);
	InvalidateRect(rc);
}
CString CAmdEdt_FloatBar::FormatPageNum()
{
	CString csText;
	csText.Format(L"%d / %d", m_iPage + 1, m_nPageCount);
	return csText;
}
CString CAmdEdt_FloatBar::GetPageNumText()
{
	CString csText;
	csText.Format(L"%d", m_iPage + 1);
	return csText;
}
CRect CAmdEdt_FloatBar::_GetPageNumRect()
{
	CRect rcClient;
	GetClientRect(&rcClient);
	CDC* pDC = GetDC();
	CDC memDC;
	memDC.CreateCompatibleDC(pDC);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(pDC, rcClient.Width(), rcClient.Height());
	CBitmap* pOldBmp = memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);
	memDC.FillSolidRect(rcClient.left, rcClient.top, rcClient.Width(), rcClient.Height(), CSkinMgr::Get()->m_clrBottomViewBarBg.ToCOLORREF());
	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);

	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	int nTotalWidth = 0;
	int nTotalHeight = 0;
	CString csAll = FormatPageNum();
	CSkinMgr::MeasureText(g, csAll, pSkinMgr->m_csFontMain,pSkinMgr->m_fBottomViewBarFontsize,
		FontStyleRegular, nTotalWidth, nTotalHeight);
	int nNumWidth = 0;
	int nNumHeight = 0;
	CString csNum = GetPageNumText();
	CSkinMgr::MeasureText(g, csNum, pSkinMgr->m_csFontMain, pSkinMgr->m_fBottomViewBarFontsize,
		FontStyleRegular, nNumWidth, nNumHeight);
	CRect rcNum = m_rcGotoPageBtn;
	rcNum.left += ((m_rcGotoPageBtn.Width() - nTotalWidth) / 2);
	rcNum.right = rcNum.left + nNumWidth;
	rcNum.top += ((m_rcGotoPageBtn.Height() - nTotalHeight) / 2);
	rcNum.bottom = rcNum.top + nTotalHeight;
	
	if (pOldBmp) {
		memDC.SelectObject(pOldBmp);
	}
	memBmp.DeleteObject();
	memDC.DeleteDC();
	ReleaseDC(pDC);

	return rcNum;

}
void CAmdEdt_FloatBar::_BuildPageNumCarets()
{
	if (m_bEditTextEmpty) {
		return;
	}

	_FreePageNumCarets();

	CRect rcClient;
	GetClientRect(&rcClient);
	CDC* pDC = GetDC();
	CDC memDC;
	memDC.CreateCompatibleDC(pDC);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(pDC, rcClient.Width(), rcClient.Height());
	CBitmap* pOldBmp = memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);
	memDC.FillSolidRect(rcClient.left, rcClient.top, rcClient.Width(), rcClient.Height(), CSkinMgr::Get()->m_clrBottomViewBarBg.ToCOLORREF());
	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CString csNum = GetPageNumText();
	int nCharCount = csNum.GetLength();
	g.SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAlias);

	
	Gdiplus::StringFormat strFormat;
	strFormat.SetFormatFlags(StringFormatFlagsNoClip); 

	CRect rcNum = _GetPageNumRect();
	
	const WCHAR* pwszText = csNum.GetString();
	Gdiplus::Font font(pSkinMgr->m_csFontMain, pSkinMgr->m_fBottomViewBarFontsize,
		FontStyleRegular, Gdiplus::UnitPoint); 
	
	for (int i = 0; i < nCharCount; i++)
	{
		
		Gdiplus::CharacterRange charRange = { i, 1 };
		strFormat.SetMeasurableCharacterRanges(1, &charRange);

		
		Gdiplus::Region charRegion;
		
		Gdiplus::Status status = g.MeasureCharacterRanges(
			pwszText,                        
			nCharCount,                      
			&font,                           
			Gdiplus::RectF(0, 0, 2000, 2000), 
			&strFormat,                      
			1,                               
			&charRegion);                    

		if (status != Gdiplus::Ok)
			continue; 

		
		Gdiplus::RectF charRect;
		charRegion.GetBounds(&charRect, &g);
		int left = rcNum.left + (int)ceil(charRect.X);
		int top = rcNum.top + (int)ceil(charRect.Y);
		CRect* rc = new CRect(left, top, left + (int)ceil(charRect.Width), top+(int)ceil(charRect.Height));
		m_lsCharPos.Add(rc);
		
	}

	if (pOldBmp) {
		memDC.SelectObject(pOldBmp);
	}
	memBmp.DeleteObject();
	memDC.DeleteDC();
	ReleaseDC(pDC);

	return;
}
void CAmdEdt_FloatBar::_FreePageNumCarets()
{
	int n = m_lsCharPos.GetSize();
	for (int i = 0; i < n; i++) {
		CRect* p = m_lsCharPos[i];
		if (p) {
			delete p;
		}
	}
	m_lsCharPos.RemoveAll();
}
int CAmdEdt_FloatBar::_GetCarets(CPoint point)
{
	if (!m_rcGotoPageBtn.PtInRect(point)) {
		return -1;
	}

	_BuildPageNumCarets();
	if (m_bEditTextEmpty) {
		return 0;
	}

	CRect rcNum = _GetPageNumRect();
	int n = m_lsCharPos.GetSize();
	if (point.x > rcNum.right) {
		return n;
	}
	else if (point.x < rcNum.left) {
		return 0;
	}
	for (int i = 0; i < n; i++) {
		CRect* p = m_lsCharPos[i];
		if (p) {
			if (p->PtInRect(point)) {
				CRect rc = *p;
				if ((rc.left + rc.Width() / 2) <= point.x) {
					return i+1;
				}
				else {
					return i;
				}
			}
		}
	}
	
	
	return -1;
}
BOOL CAmdEdt_FloatBar::_GetCaretPos(int iCaret, CPoint& pt1, CPoint& pt2)
{
	if (iCaret < 0) {
		return FALSE;
	}
	int n = m_lsCharPos.GetSize();
	if (iCaret >= n) {
		CRect* p = m_lsCharPos[n - 1];
		pt1 = CPoint(p->right, p->top);
		pt2 = CPoint(p->right, p->bottom);
		return TRUE;
	}
	CRect* p = m_lsCharPos[iCaret];
	pt1 = p->TopLeft();
	pt2 = CPoint(p->left, p->bottom);
	return TRUE;
}
int CAmdEdt_FloatBar::_GetPreviousCaret()
{
	int iCur = m_iCurCaret;
	if (--iCur < 0) {
		iCur = 0;
	}
	return iCur;

}
int CAmdEdt_FloatBar::_GetNextCaret()
{
	int n = m_lsCharPos.GetSize();
	int iCur = m_iCurCaret;
	if (++iCur > n) {
		iCur = n;
	}
	return iCur;
}
CRect CAmdEdt_FloatBar::_GetCurSelRect()
{
	if (m_iSelStartCaret >= 0 && m_iSelEndCaret >= 0) {
		int start = m_iSelStartCaret;
		int end = m_iSelEndCaret;
		if (start > end) {
			int t = start;
			start = end;
			end = t;
		}
	
		CPoint ptStart1, ptStart2;
		_GetCaretPos(start, ptStart1, ptStart2);
		CPoint ptEnd1, ptEnd2;
		_GetCaretPos(end, ptEnd1, ptEnd2);
		return CRect(ptStart1.x, ptStart1.y, ptEnd2.x, ptEnd2.y);
	}
	return CRect(0, 0, 0, 0);
}
void CAmdEdt_FloatBar::OnClickGotoPage()
{
	CAmdEdt_PDFView* pView = (CAmdEdt_PDFView*)GetParent();
	if (!pView)
		return;
	CString csText = FormatPageNum();
	
	























}
void CAmdEdt_FloatBar::OnClickNextPage()
{
	if (m_iPage >= m_nPageCount) {
		return;
	}
	CAmdEdt_PDFView* pView = (CAmdEdt_PDFView*)GetParent();
	if (!pView)
		return;

	++m_iPage;
	if (m_iPage >= m_nPageCount) {
		m_iPage = m_nPageCount-1;
	}
	pView->GotoPage(m_iPage);

	CRect rc;
	rc.UnionRect(m_rcFirstPageBtn, m_rcLastPageBtn);
	InvalidateRect(rc);

}
void CAmdEdt_FloatBar::OnClickLastPage()
{
	if (m_iPage == m_nPageCount-1) {
		return;
	}
	CAmdEdt_PDFView* pView = (CAmdEdt_PDFView*)GetParent();
	if (!pView)
		return;
	pView->GotoPage(m_nPageCount - 1);
	m_iPage = m_nPageCount - 1;

	CRect rc;
	rc.UnionRect(m_rcFirstPageBtn, m_rcLastPageBtn);
	InvalidateRect(rc);
}
BOOL CAmdEdt_FloatBar::ProcessBtnStates(CRect rcBtn, BOOL& bInBtn, BOOL bEnable, CPoint point)
{
	if (!bEnable) {
		return FALSE;
	}
	if (rcBtn.PtInRect(point)) {
		
		if (!bInBtn) {
			bInBtn = TRUE;
			InvalidateRect(rcBtn);
			return TRUE;
		}
	}
	else {
		if (bInBtn) {
			bInBtn = FALSE;
			InvalidateRect(rcBtn);
		}
	}
	return FALSE;
}
void CAmdEdt_FloatBar::OnMouseMove(UINT nFlags, CPoint point)
{
	CWnd::OnMouseMove(nFlags, point);
	::SetCursor(::LoadCursor(NULL, IDC_ARROW));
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
	BOOL bLBtnDown = (GetKeyState(VK_LBUTTON) & 0x8000) != 0;
	if (bLBtnDown && !m_bEditTextEmpty) {
		if (m_rcGotoPageBtn.PtInRect(point)) {
			if (m_iSelStartCaret < 0) {
				m_iSelStartCaret = m_iCurCaret;
			}
			int iCur = _GetCarets(point);
			if (iCur >= 0) {
				m_iSelEndCaret = iCur;
				m_iCurCaret = iCur;
			}
			if (m_iSelStartCaret >= 0 && m_iSelEndCaret >= 0 && m_iSelStartCaret != m_iSelEndCaret) {
				InvalidateRect(m_rcGotoPageBtn);
			}
			return;
		}
		
	}

	
	BOOL* arrInBtn[6] = { &m_bInExpandBtn, &m_bInFirstPageBtn,
	&m_bInPrevPageBtn, &m_bInGotoPageBtn, &m_bInNextPageBtn, &m_bInLastPageBtn};
	CRect* arrRects[6] = { &m_rcExpandBtn, &m_rcFirstPageBtn,&m_rcPrevPageBtn,
	&m_rcGotoPageBtn,&m_rcNextPageBtn,&m_rcLastPageBtn};
	BOOL arrEnable[6] = { TRUE, m_iPage > 0, m_iPage > 0,
		TRUE, m_iPage < m_nPageCount, m_iPage < m_nPageCount};
	int nBtns = sizeof(arrRects) / sizeof(CRect*);
	for (int i = 0; i < nBtns; i++) {
		if(ProcessBtnStates(*arrRects[i], (*arrInBtn[i]), arrEnable[i], point)) {
			return;
		}
	}
	
}
void CAmdEdt_FloatBar::OnRButtonDown(UINT nFlags, CPoint point)
{
	CWnd::OnRButtonDown(nFlags, point);
}
void CAmdEdt_FloatBar::OnRButtonUp(UINT nFlags, CPoint point)
{
	CWnd::OnRButtonUp(nFlags, point);
}
LRESULT CAmdEdt_FloatBar::OnMouseLeave(WPARAM wParam, LPARAM lParam)
{
	m_uStatus &= (~CBS_OVER);
	m_uStatus &= (~CBS_TRACKING);
	
	return 0;
}
LRESULT CAmdEdt_FloatBar::OnMouseHover(WPARAM wParam, LPARAM lParam)
{

	CWnd::OnMouseHover(wParam, lParam);
	return 0;
}

LRESULT CAmdEdt_FloatBar::OnIdleUpdateCmdUI(WPARAM wParam, LPARAM)
{
	
	return 0L;
}



void CAmdEdt_FloatBar::OnBtnNail()
{
	BOOL bNail = theApp.IsAlwaysShowViewBar();
	bNail = !bNail;
	theApp.SetAlwaysShowViewBar(bNail);
	
}



CAmdEdt_FloatPageNumPane::CAmdEdt_FloatPageNumPane()
{
	m_uStatus = 0;
	m_pShadow = NULL;
	m_nBlendAplah = 0;
	m_pBackGround = NULL;

	m_iPage = 0;
	m_nPageCount = 0;

	m_bInExpandBtn = FALSE;

	NONCLIENTMETRICS ncm;
	memset(&ncm, 0, sizeof(NONCLIENTMETRICS));
	_GetCaptionLogFont(ncm);

	
	ncm.lfCaptionFont.lfWeight = FW_NORMAL;
	m_fontBar.CreateFontIndirect(&ncm.lfCaptionFont);
}

CAmdEdt_FloatPageNumPane::~CAmdEdt_FloatPageNumPane()
{
	
	m_pShadow = NULL;
}
BEGIN_MESSAGE_MAP(CAmdEdt_FloatPageNumPane, CWnd)
	ON_WM_CREATE()
	ON_WM_DESTROY()
	ON_WM_PAINT()
	ON_WM_ERASEBKGND()
	ON_WM_SIZE()
	ON_WM_MOVE()
	ON_WM_SHOWWINDOW()
	ON_MESSAGE(WM_AMD_THEME_CHANGED, OnThemeChanged)
	ON_WM_LBUTTONUP()
	ON_WM_LBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_WM_RBUTTONDOWN()
	ON_WM_RBUTTONUP()
	
	ON_MESSAGE(WM_MOUSELEAVE, OnMouseLeave)
	ON_MESSAGE(WM_MOUSEHOVER, OnMouseHover)
END_MESSAGE_MAP()
void CAmdEdt_FloatPageNumPane::CalcSize(int& w, int& h)
{
	int nPadding = 6;
	HDC hDC = ::GetWindowDC(NULL);
	CDC dc;
	dc.Attach(hDC);
	CFont* pFont = dc.SelectObject(&m_fontBar);
	int iPage = m_iPage + 1;
	if (iPage < 10) {
		iPage = 10;
	}
	int nPages = m_nPageCount;
	if (nPages < 10) {
		nPages = 10;
	}
	int nBtnSize = CSkinMgr::Get()->GetNavBottomViewBtnWidth();
	CString csNum;
	csNum.Format(L"%d / %d", iPage, nPages);


	int tw, th = 0;
	Gdiplus::Graphics g(hDC);
	CSkinMgr::MeasureText(g, csNum, CSkinMgr::Get()->m_csFontMain,
		CSkinMgr::Get()->m_fBottomViewBarFontsize,
		FontStyleRegular, tw, th);
	if (th > nBtnSize) {
		nBtnSize = th;
	}


	h = nPadding * 2 + nBtnSize;
	



	
	int nSpace = 12;
	
	
	
	
	int nExpandBtnWidth = CSkinMgr::Get()->GetNavBottomViewExpandBtnWidth();
	m_rcExpandBtn.left = 0;
	m_rcExpandBtn.right = m_rcExpandBtn.left + nPadding + nExpandBtnWidth;
	m_rcExpandBtn.top = 0;
	m_rcExpandBtn.bottom = m_rcExpandBtn.top + nBtnSize + nPadding*2;

	w = m_rcExpandBtn.right + nSpace + tw + nPadding;
	dc.SelectObject(pFont);
	dc.Detach();
	::ReleaseDC(NULL, hDC);
}





















































































































void CAmdEdt_FloatPageNumPane::SetCurPageToToolPane(int iPage, int nPageCount)
{
	if (m_iPage == iPage && m_nPageCount == nPageCount) {
		return;
	}
	int w = 0, h = 0;
	CalcSize(w, h);
	m_iPage = iPage;
	m_nPageCount = nPageCount;
	int w2 = 0, h2 = 0;
	CalcSize(w2, h2);
	if (w != w2) {
		int dx = w2 - w;
		CRect rc;
		GetWindowRect(&rc);
		this->GetParent()->ScreenToClient(&rc);
		rc.left -= dx;
		
		MoveWindow(rc);
	}
	Invalidate();
}
BOOL CAmdEdt_FloatPageNumPane::PreTranslateMessage(MSG* pMsg)
{
	if (pMsg->message == WM_MOUSEMOVE) {
		if (m_TipCtrl.GetSafeHwnd()) {
			m_TipCtrl.RelayEvent(pMsg);
		}
	}
	return CWnd::PreTranslateMessage(pMsg);
}

void CAmdEdt_FloatPageNumPane::GetRealClient(const CRect& rcClient, CRect& rect)
{
	rect = rcClient;
	rect.DeflateRect(SHADOW_HEIGHT, SHADOW_HEIGHT);
}
int CAmdEdt_FloatPageNumPane::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	EnableToolTips(TRUE);
	m_TipCtrl.Create(this);
	m_TipCtrl.Activate(TRUE);
	m_TipCtrl.SetTipTextColor(RGB(98, 98, 98));
	return 0;
}
void CAmdEdt_FloatPageNumPane::OnDestroy()
{
	m_fontBar.DeleteObject();
	if (m_TipCtrl.GetSafeHwnd()) {
		m_TipCtrl.DestroyWindow();
	}
	CWnd::OnDestroy();
}
void CAmdEdt_FloatPageNumPane::OnPaint()
{
	CPaintDC dc(this);
	CRect rcClient;
	this->GetClientRect(rcClient);

	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(&dc, rcClient.Width(), rcClient.Height());
	CBitmap* pOldBmp = memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);
	memDC.FillSolidRect(rcClient.left, rcClient.top, rcClient.Width(), rcClient.Height(), CSkinMgr::Get()->m_clrBottomViewBarBg.ToCOLORREF());
	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	pWinDC->Attach(memDC.GetSafeHdc());
	
	









	
	CRect rcRealClient = rcClient;
	








	int nSpace = 12;
	Color clrExpand = m_bInExpandBtn ? pSkinMgr->m_clrBottomViewBarExpandBtnHovering : pSkinMgr->m_clrBottomViewBarExpandBtnNormal;
	





	CSkinMgr::DrawRoundRect(g, rcRealClient, 6, 1, pSkinMgr->m_clrBottomViewBarBorder, TRUE, clrExpand);

	CRect rcR = rcRealClient;
	rcR.left = m_rcExpandBtn.right;
	





	CSkinMgr::DrawRoundRect(g, rcR, 6, 1, pSkinMgr->m_clrBottomViewBarBorder, TRUE, pSkinMgr->m_clrBottomViewBarBg);


	CRect rcErease = rcRealClient;
	rcErease.left = m_rcExpandBtn.right;
	rcErease.right = rcRealClient.right - nSpace;
	rcErease.DeflateRect(0, 1);
	CSkinMgr::FilleRect(g, rcErease, pSkinMgr->m_clrBottomViewBarBg);
	IPDF_DIBitmap* pExpandBmp = pSkinMgr->GetBottomViewIcon(ICON_BOTTOMVIEWBAR_EXPAND);
	if (pExpandBmp) {
		int top = m_rcExpandBtn.top + (m_rcExpandBtn.Height() - pExpandBmp->GetHeight()) / 2;
		int left = m_rcExpandBtn.left + (m_rcExpandBtn.Width() - pExpandBmp->GetWidth()) / 2;
		pWinDC->SetDIBits(pExpandBmp, left, top);
	}


	
	
	CRect rcNum = rcRealClient;
	rcNum.left = m_rcExpandBtn.left + nSpace;
	CString csNum;
	csNum.Format(L"%d / %d", m_iPage + 1, m_nPageCount);
	





	RectF rcF;
	rcF.X = m_rcExpandBtn.right;
	rcF.Y = m_rcExpandBtn.top;
	rcF.Width = rcRealClient.Width() - m_rcExpandBtn.Width();
	rcF.Height = rcRealClient.Height();
	CSkinMgr::DrawText(g, csNum, rcF, TRUE, FALSE, TRUE,
		pSkinMgr->m_clrBottomViewBarEditText,
		pSkinMgr->m_csFontMain,
		pSkinMgr->m_fBottomViewBarFontsize,
		FontStyleRegular);

	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);

	if (pOldBmp) {
		memDC.SelectObject(pOldBmp);
	}
	memBmp.DeleteObject();
	memDC.DeleteDC();
}
BOOL CAmdEdt_FloatPageNumPane::OnEraseBkgnd(CDC* )
{
	
	
	return TRUE;
}

void CAmdEdt_FloatPageNumPane::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);
	if (cx == 0 || cy == 0)
		return;
	
	CRect rcClient;
	this->GetClientRect(&rcClient);
	if (m_TipCtrl.GetSafeHwnd()) {
		
		
		CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_VIEWBAR_SHOWVIWEBAR);
		m_TipCtrl.AddTool(this, cs, &m_rcExpandBtn, 0 + 2024);
	}
	CRgn rgn;
	rgn.CreateRoundRectRgn(0, 0, cx, cy, 6, 6);
	SetWindowRgn((HRGN)rgn.Detach(), TRUE);
	SyncShadow();
}

void CAmdEdt_FloatPageNumPane::HideShadow()
{
	if (m_pShadow != NULL) {
		m_pShadow->ForceOff();
	}
	
	softshadow::UnregisterViewBarShadow(GetSafeHwnd());
}

void CAmdEdt_FloatPageNumPane::ShowShadow()
{
	SyncShadow();
}

void CAmdEdt_FloatPageNumPane::SyncShadow()
{
	
	if (GetSafeHwnd() == NULL) {
		return;
	}
	CWnd* pParent = GetParent();
	if (pParent == NULL || pParent->GetSafeHwnd() == NULL) {
		return;
	}
	softshadow::RegisterViewBarShadow(pParent->GetSafeHwnd(), GetSafeHwnd(),
		softshadow::ViewBarShadowStyle_Bar, 3.0f);
}
void CAmdEdt_FloatPageNumPane::OnMove(int , int )
{
	SyncShadow();
}

void CAmdEdt_FloatPageNumPane::OnShowWindow(BOOL bShow, UINT nStatus)
{
	CWnd::OnShowWindow(bShow, nStatus);
	SyncShadow();
}

LRESULT CAmdEdt_FloatPageNumPane::OnThemeChanged(WPARAM , LPARAM )
{
	SyncShadow();
	return 0;
}
void CAmdEdt_FloatPageNumPane::OnLButtonUp(UINT nFlags, CPoint point)
{
	if (m_rcExpandBtn.PtInRect(point) && m_rcExpandBtn.PtInRect(m_ptLBtnDown)) {
		CAmdEdt_PDFView* pView = (CAmdEdt_PDFView*)GetParent();
		if (pView) {
			pView->ShowReadBarOrPane(this, FALSE);
		}
	}

	m_ptLBtnDown = CPoint(-1, -1);
}
void CAmdEdt_FloatPageNumPane::OnLButtonDown(UINT nFlags, CPoint point)
{
	m_ptLBtnDown = point;

}
void CAmdEdt_FloatPageNumPane::OnMouseMove(UINT nFlags, CPoint point)
{
	CWnd::OnMouseMove(nFlags, point);
	::SetCursor(::LoadCursor(NULL, IDC_ARROW));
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
	BOOL bHov = m_bInExpandBtn;
	m_bInExpandBtn = m_rcExpandBtn.PtInRect(point);
	if (bHov != m_bInExpandBtn)
	{
		InvalidateRect(m_rcExpandBtn);
	}
}
void CAmdEdt_FloatPageNumPane::OnRButtonDown(UINT nFlags, CPoint point)
{

}
void CAmdEdt_FloatPageNumPane::OnRButtonUp(UINT nFlags, CPoint point)
{

}
LRESULT CAmdEdt_FloatPageNumPane::OnMouseLeave(WPARAM wParam, LPARAM lParam)
{
	m_uStatus &= (~CBS_OVER);
	m_uStatus &= (~CBS_TRACKING);

	return 0;
}
LRESULT CAmdEdt_FloatPageNumPane::OnMouseHover(WPARAM wParam, LPARAM lParam)
{
	CWnd::OnMouseHover(wParam, lParam);
	return 0;
}

CGotoPagePane::CGotoPagePane(CWnd* pParent) : CDialogEx(IDD, pParent)
{
	m_hBg = NULL;
	m_iPage = 0;
	m_nPageCount = 0;
	m_uStatus = 0;
}
CGotoPagePane::~CGotoPagePane()
{

}
BEGIN_MESSAGE_MAP(CGotoPagePane, CDialogEx)
	ON_WM_CREATE()
	ON_WM_DESTROY()
	
	ON_WM_PAINT()
	ON_WM_LBUTTONDOWN()

	ON_WM_MOUSEMOVE()
	ON_WM_CTLCOLOR()
	ON_WM_KEYDOWN()
	ON_WM_KEYUP()
	ON_MESSAGE(WM_MOUSELEAVE, OnMouseLeave)
END_MESSAGE_MAP()
void CGotoPagePane::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);

	DDX_Control(pDX, IDC_EDIT_PAGE, m_edtPage);
}

LRESULT CGotoPagePane::DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	LRESULT lrst = CDialog::DefWindowProc(message, wParam, lParam);
	if (!::IsWindow(m_hWnd))
		return lrst;

	if (message == WM_MOVE
		|| message == WM_PAINT
		|| message == WM_NCPAINT
		|| message == WM_NCACTIVATE
		|| message == WM_NOTIFY) {
		CDC* pWinDC = GetWindowDC();
		if (pWinDC)
			g_DrawDlgBorder(this, pWinDC);
		ReleaseDC(pWinDC);
	}
	return lrst;
}

BOOL CGotoPagePane::PreTranslateMessage(MSG* pMsg)
{

	if (pMsg->message == WM_LBUTTONDOWN
		&& pMsg->message != WM_LBUTTONUP) {
		CPoint pt;
		GetCursorPos(&pt);
		CPoint ptClient = pt;
		
	
	
		
	
	
	

	}
	if (WM_SYSKEYDOWN == pMsg->message && pMsg->wParam == VK_MENU) {
		return TRUE;
	}
	return CDialogEx::PreTranslateMessage(pMsg);
}

BOOL CGotoPagePane::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	theApp.EnableWindowRoundedCorners(GetSafeHwnd(), DWMWCP_ROUND_A);
	NONCLIENTMETRICS ncm;
	memset(&ncm, 0, sizeof(NONCLIENTMETRICS));
	_GetCaptionLogFont(ncm);

	
	ncm.lfCaptionFont.lfWeight = FW_NORMAL;
	m_fontBar.CreateFontIndirect(&ncm.lfCaptionFont);

	m_edtPage.SetFont(&m_fontBar);
	m_edtPage.SetClrNC(RGB(225, 228, 231), CSkinMgr::Get()->m_clrDlgEditBgCold.ToCOLORREF());
	m_edtPage.SetUnderline(TRUE, RGB(255, 255, 255), RGB(255, 255, 255));

	CString csPage;
	csPage.Format(L"%d", m_iPage + 1);
	SetDlgItemText(IDC_EDIT_PAGE, csPage);
	CString csTotal;
	csTotal.Format(L"/ %d", m_nPageCount);
	SetDlgItemText(IDC_STATIC_TOTAL, csTotal);

	CRect rcWin;
	GetWindowRect(&rcWin);

	int dx = m_ptShow.x - rcWin.Width() / 2;
	int dy = m_ptShow.y - rcWin.Height()/2;
	rcWin.OffsetRect(dx, dy);
	MoveWindow(&rcWin);


	SetCapture();

	return TRUE;
}

BOOL CGotoPagePane::DestroyWindow()
{
	if (m_hBg) {
		::DeleteObject(m_hBg);
	}
	m_fontBar.DeleteObject();
	
	return CDialogEx::DestroyWindow();
}

HBRUSH CGotoPagePane::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
{
	UINT uID = pWnd->GetDlgCtrlID();
	CRect rcClient;
	pWnd->GetClientRect(rcClient);
	if (nCtlColor == CTLCOLOR_STATIC) {
		pDC->FillSolidRect(rcClient, CLR_DLG_BG);
		if (uID == IDC_STATIC_TOTAL) {
			pDC->SetTextColor(RGB(93, 93, 93));
			pDC->SelectObject(&m_fontBar);
		}
	}
	else if (nCtlColor == CTLCOLOR_EDIT) {
		pDC->SetTextColor(CSkinMgr::Get()->m_clrDlgEditText.ToCOLORREF());
		pDC->SelectObject(&m_fontBar);
		return CSkinMgr::Get()->ApplyDlgField(pDC, pWnd->IsWindowEnabled());
	}

	if (NULL == m_hBg) {
		m_hBg = ::CreateSolidBrush(CLR_DLG_BG);
	}
	return m_hBg;
}

void CGotoPagePane::OnPaint()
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
	memDC.FillSolidRect(rcClient.left, rcClient.top, rcClient.Width(), rcClient.Height(), CLR_DLG_BG);
	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	memDC.FillSolidRect(&rcClient, CLR_DLG_BG);


	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	memBmp.DeleteObject();
	memDC.DeleteDC();
}

void CGotoPagePane::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	if (nChar == VK_RETURN) {
		EndDialog(IDOK);
	}
}
void CGotoPagePane::OnKeyUp(UINT nChar, UINT nRepCnt, UINT nFlags)
{

}
void CGotoPagePane::OnLButtonDown(UINT nFlags, CPoint point)
{
	CRect rcThis;
	GetClientRect(&rcThis);
	if (!rcThis.PtInRect(point)) {
		ReleaseCapture();
		EndDialog(IDCANCEL);
	}
}


void CGotoPagePane::OnMouseMove(UINT nFlags, CPoint point)
{
	CWnd::OnMouseMove(nFlags, point);
	::SetCursor(::LoadCursor(NULL, IDC_ARROW));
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
	if (GetCapture() != this) {
		SetCapture();
	}
	CRect rcEdit;
	m_edtPage.GetWindowRect(&rcEdit);
	ScreenToClient(&rcEdit);
	if (rcEdit.PtInRect(point)) {
		ReleaseCapture();
	}
}

LRESULT CGotoPagePane::OnMouseLeave(WPARAM wParam, LPARAM lParam)
{
	m_uStatus &= (~CBS_OVER);
	m_uStatus &= (~CBS_TRACKING);

	return 0;
}

void CGotoPagePane::OnOK()
{
	m_iPage = GetDlgItemInt(IDC_EDIT_PAGE)-1;
	CDialogEx::OnOK();
}




CAmdEdt_ReadBar::CAmdEdt_ReadBar()
{
	m_uStatus = 0;
	int nBmps = sizeof(m_BmpViewMode) / sizeof(IPDF_DIBitmap*);
	for (int i = 0; i < nBmps; i++) {
		m_BmpViewMode[i] = NULL;
	}

	m_pBmpZoomout = NULL;
	m_pBmpZoomin = NULL;
	m_pBmpFirstPage = NULL;
	m_pBmpPrevPage = NULL;
	m_pBmpNextPage = NULL;
	m_pBmpLastPage = NULL;
	m_pBmpCrossRead = NULL;

	m_pBmpZoomoutCold = NULL;
	m_pBmpZoominCold = NULL;
	m_pBmpFirstPageCold = NULL;
	m_pBmpPrevPageCold = NULL;
	m_pBmpNextPageCold = NULL;
	m_pBmpLastPageCold = NULL;
	m_pBmpRotateRight = NULL;
	m_pBmpRotateLeft = NULL;
	m_nLayoutMode = PDF_SHOWMODE_CONTINUOUS;
	





	BOOL* arrInBtn[12] = { &m_bInViewModeBtn, &m_bInZoomOutBtn, &m_bInZoomBtn, &m_bInZoomInBtn, &m_bInFirstPageBtn,
	&m_bInPrevPageBtn, &m_bInGotoPageBtn, &m_bInNextPageBtn, &m_bInLastPageBtn, &m_bInRotaateRightBtn, &m_bInRotaateLeftBtn, &m_bInCrossReadBtn };

	int n = sizeof(arrInBtn) / sizeof(BOOL*);
	for (int i = 0; i < n; i++) {
		*(arrInBtn[i]) = FALSE;
	}
	m_nZoom = 100;
	m_iPage = 0;
	m_nPageCount = 0;

	NONCLIENTMETRICS ncm;
	memset(&ncm, 0, sizeof(NONCLIENTMETRICS));
	_GetCaptionLogFont(ncm);

	
	ncm.lfCaptionFont.lfWeight = FW_NORMAL;
	m_fontBar.CreateFontIndirect(&ncm.lfCaptionFont);
}
CAmdEdt_ReadBar::~CAmdEdt_ReadBar()
{
}
void CAmdEdt_ReadBar::LayoutBtns(BOOL bMoveWindow)
{
	int old_width = 0;
	if (GetSafeHwnd()) {
	
		old_width = m_rcCrossReadBtn.right;
	}
	HDC hDC = ::GetWindowDC(NULL);
	CDC dc;
	dc.Attach(hDC);
	CFont* pFont = dc.SelectObject(&m_fontBar);
	int nPadding = 12;
	int nSpace = 12;
	int nBtnSize = 32;
	int nBmpSize = 32;
	int nDropWidth = 16;
	int nTop = nPadding;
	
	m_rcViewModeBtn.left = nPadding;
	m_rcViewModeBtn.right = m_rcViewModeBtn.left + nBtnSize + 4 + nDropWidth / 2;
	m_rcViewModeBtn.top = nTop;
	m_rcViewModeBtn.bottom = m_rcViewModeBtn.top + nBtnSize;
	
	m_rcZoomOutBtn.left = m_rcViewModeBtn.right + nSpace;
	m_rcZoomOutBtn.right = m_rcZoomOutBtn.left + nBtnSize;
	m_rcZoomOutBtn.top = nTop;
	m_rcZoomOutBtn.bottom = m_rcZoomOutBtn.top + nBtnSize;
	
	m_rcZoomBtn.left = m_rcZoomOutBtn.right + nSpace;
	CRect rcCalc;
	CString csZoom;
	csZoom.Format(L"%d", m_nZoom);
	csZoom += L"%";
	dc.DrawText(csZoom, &rcCalc, DT_CALCRECT);

	m_rcZoomBtn.right = m_rcZoomBtn.left + nPadding + rcCalc.Width() + nPadding * 2 + nDropWidth + 4;
	m_rcZoomBtn.top = nTop;
	m_rcZoomBtn.bottom = m_rcZoomBtn.top + nBtnSize;
	m_rcZoomBtn.InflateRect(0, 4);
	
	m_rcZoomInBtn.left = m_rcZoomBtn.right + nSpace;
	m_rcZoomInBtn.right = m_rcZoomInBtn.left + nBtnSize;
	m_rcZoomInBtn.top = nTop;
	m_rcZoomInBtn.bottom = m_rcZoomInBtn.top + nBtnSize;
	
	m_rcSep1.left = m_rcZoomInBtn.right + nSpace;
	m_rcSep1.right = m_rcSep1.left + 1;
	m_rcSep1.top = nTop;
	m_rcSep1.bottom = m_rcSep1.top + nBtnSize;
	
	m_rcFirstPageBtn.left = m_rcSep1.right + nSpace;
	m_rcFirstPageBtn.right = m_rcFirstPageBtn.left + nBtnSize;
	m_rcFirstPageBtn.top = nTop;
	m_rcFirstPageBtn.bottom = m_rcFirstPageBtn.top + nBtnSize;
	
	m_rcPrevPageBtn.left = m_rcFirstPageBtn.right + nSpace;
	m_rcPrevPageBtn.right = m_rcPrevPageBtn.left + nBtnSize;
	m_rcPrevPageBtn.top = nTop;
	m_rcPrevPageBtn.bottom = m_rcPrevPageBtn.top + nBtnSize;
	
	m_rcGotoPageBtn.left = m_rcPrevPageBtn.right + nSpace;
	CString csPage;
	csPage.Format(L"%d / %d", m_iPage + 1, m_nPageCount);
	dc.DrawText(csPage, &rcCalc, DT_CALCRECT);
	m_rcGotoPageBtn.right = m_rcGotoPageBtn.left + nPadding * 2 + rcCalc.Width() + nPadding * 2;
	m_rcGotoPageBtn.top = nTop;
	m_rcGotoPageBtn.bottom = m_rcGotoPageBtn.top + nBtnSize;
	m_rcGotoPageBtn.InflateRect(0, 4);
	
	m_rcNextPageBtn.left = m_rcGotoPageBtn.right + nSpace;
	m_rcNextPageBtn.right = m_rcNextPageBtn.left + nBtnSize;
	m_rcNextPageBtn.top = nTop;
	m_rcNextPageBtn.bottom = m_rcNextPageBtn.top + nBtnSize;
	
	m_rcLastPageBtn.left = m_rcNextPageBtn.right + nSpace;
	m_rcLastPageBtn.right = m_rcLastPageBtn.left + nBtnSize;
	m_rcLastPageBtn.top = nTop;
	m_rcLastPageBtn.bottom = m_rcLastPageBtn.top + nBtnSize;
	
	m_rcSep2.left = m_rcLastPageBtn.right + nSpace;
	m_rcSep2.right = m_rcSep2.left + 1;
	m_rcSep2.top = nTop;
	m_rcSep2.bottom = m_rcSep2.top + nBtnSize;

	
	m_rcRotateLeftBtn.left = m_rcSep2.right + nSpace;
	m_rcRotateLeftBtn.right = m_rcRotateLeftBtn.left + nBtnSize;
	m_rcRotateLeftBtn.top = nTop;
	m_rcRotateLeftBtn.bottom = m_rcRotateLeftBtn.top + nBtnSize;

	m_rcRotateRightBtn.left = m_rcRotateLeftBtn.right + nSpace;
	m_rcRotateRightBtn.right = m_rcRotateRightBtn.left + nBtnSize;
	m_rcRotateRightBtn.top = nTop;
	m_rcRotateRightBtn.bottom = m_rcRotateRightBtn.top + nBtnSize;

	
	m_rcSep3.left = m_rcRotateRightBtn.right + nSpace;
	m_rcSep3.right = m_rcSep3.left + 1;
	m_rcSep3.top = nTop;
	m_rcSep3.bottom = m_rcSep3.top + nBtnSize;
	
	m_rcCrossReadBtn.left = m_rcSep3.right + nSpace;
	m_rcCrossReadBtn.right = m_rcCrossReadBtn.left + nBtnSize;
	m_rcCrossReadBtn.top = nTop;
	m_rcCrossReadBtn.bottom = m_rcCrossReadBtn.top + nBtnSize;


















	dc.SelectObject(pFont);
	dc.Detach();
	::ReleaseDC(NULL, hDC);

	if (bMoveWindow) {
		if (GetSafeHwnd()) {
			
		
			
			if (old_width > 0 && old_width != m_rcCrossReadBtn.right) {
				int dx = m_rcCrossReadBtn.right - old_width;
				CRect rc;
				GetWindowRect(&rc);
				this->GetParent()->ScreenToClient(&rc);
				rc.InflateRect(dx / 2, 0);
				MoveWindow(rc);
			}
		}
	}

	if (m_TipCtrl.GetSafeHwnd()) {
		










		CRect* Btns[12] = { &m_rcViewModeBtn,
			&m_rcZoomOutBtn,&m_rcZoomBtn,&m_rcZoomInBtn,
			&m_rcFirstPageBtn,&m_rcPrevPageBtn,&m_rcGotoPageBtn,&m_rcNextPageBtn,&m_rcLastPageBtn,
			&m_rcRotateLeftBtn, &m_rcRotateRightBtn,
			&m_rcCrossReadBtn };

		UINT Tips[12] = { IDS_DISPLAYMODE_TITLE, IDS_TIP_MBTN_ZOOM_ZOOMOUT,IDS_TIP_MBTN_ZOOM_ZOOMFREE, IDS_TIP_MBTN_ZOOM_ZOOMIN,
			IDS_GOTO_FIRSTPAGE, ID_TIP_MBTN_BASIC_PREVPAGE, ID_TIP_MBTN_BASIC_PAGENUM, ID_TIP_MBTN_BASIC_NEXTPAGE, IDS_GOTO_LASTPAGE,
			IDS_TIP_IMG_ROTATELEFT, IDS_TIP_IMG_ROTATERIGHT, IDS_CROSS };
		int nBtns = sizeof(Btns) / sizeof(CRect*);
		for (int i = 0; i < nBtns; i++) {
			m_TipCtrl.DelTool(this, i + 2024);
			CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", Tips[i]);
			m_TipCtrl.AddTool(this, cs, *Btns[i], i + 2024);
			CRect rc = *Btns[i];
			rc.OffsetRect(0, -rc.Height());
			
		}
	}

}
void CAmdEdt_ReadBar::CalcSize(int& w, int& h)
{
	w = 0;
	h = 0;
	LayoutBtns();
	int nPadding = 12;
	



	w = m_rcCrossReadBtn.right + nPadding;
	h = m_rcCrossReadBtn.bottom + nPadding;
}
void CAmdEdt_ReadBar::SetCurPageToToolPane(int iPage, int nPageCount)
{
	m_iPage = iPage;
	m_nPageCount = nPageCount;
	LayoutBtns(TRUE);
	Invalidate();
}
void CAmdEdt_ReadBar::SetZoomFactor(float fScale)
{
	m_nZoom = fScale * 100;
	LayoutBtns(TRUE);
	CRect rc = m_rcZoomOutBtn;
	rc.UnionRect(rc, m_rcZoomInBtn);
	InvalidateRect(rc);
}
void CAmdEdt_ReadBar::SetViewLayoutMode(int nMode)
{
	if (m_nLayoutMode == nMode) {
		return;
	}
	m_nLayoutMode = nMode;
	InvalidateRect(m_rcViewModeBtn);
}

BEGIN_MESSAGE_MAP(CAmdEdt_ReadBar, CWnd)
	ON_WM_CREATE()
	ON_WM_DESTROY()
	ON_WM_PAINT()
	ON_WM_SIZE()
	ON_WM_LBUTTONUP()
	ON_WM_LBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_WM_RBUTTONDOWN()
	ON_WM_RBUTTONUP()
	
	ON_MESSAGE(WM_IDLEUPDATECMDUI, OnIdleUpdateCmdUI)
	ON_MESSAGE(WM_MOUSELEAVE, OnMouseLeave)
	ON_MESSAGE(WM_MOUSEHOVER, OnMouseHover)
	ON_COMMAND(ID_VIEWBTN_NAIL, OnBtnNail)
	
	ON_COMMAND_RANGE(ID_ZOOMFACTORS_1, ID_ZOOMFACTORS_6400, OnZoomTo)
END_MESSAGE_MAP()

BOOL CAmdEdt_ReadBar::PreTranslateMessage(MSG* pMsg)
{
	if (pMsg->message == WM_MOUSEMOVE) {
		if (m_TipCtrl.GetSafeHwnd()) {
			m_TipCtrl.RelayEvent(pMsg);
		}
	}
	return CWnd::PreTranslateMessage(pMsg);
}
void CAmdEdt_ReadBar::OnZoomTo(UINT nID)
{
	if (nID > 0) {
		int index = -1;
		int nFactors = sizeof(g_zoomCmds) / sizeof(UINT);
		for (int i = 0; i < nFactors; i++) {
			if (g_zoomCmds[i] == nID) {
				index = i;
				break;
			}
		}
		if (index >= 0 && index < nFactors) {
			float fScale = g_zoomfactors[index];
			CAmdEdt_PDFView* pPDFView = (CAmdEdt_PDFView*)this->GetParent();
			if (pPDFView) {
				pPDFView->ZoomTo(ZOOM_MODE_ACTUAL_SCALE, fScale);
			}
		}
	}
}
int CAmdEdt_ReadBar::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;
	EnableToolTips(TRUE);
	m_TipCtrl.Create(this);
	m_TipCtrl.Activate(TRUE);
	m_TipCtrl.SetTipTextColor(RGB(98, 98, 98));
	m_TipCtrl.SetDelayTime(500);

	int nBtnSize = 32;
	






























	return 0;
}
void CAmdEdt_ReadBar::OnDestroy()
{
	if (m_fontBar.GetSafeHandle()) {
		m_fontBar.DeleteObject();
	}
	int nBmps = sizeof(m_BmpViewMode) / sizeof(IPDF_DIBitmap*);
	for (int i = 0; i < nBmps; i++) {
		if (m_BmpViewMode[i])
			m_BmpViewMode[i]->Release();
		m_BmpViewMode[i] = NULL;
	}
	



	IPDF_DIBitmap* Bmps[9] = { m_pBmpZoomout,m_pBmpZoomin,m_pBmpFirstPage,m_pBmpPrevPage,m_pBmpNextPage,m_pBmpLastPage,m_pBmpRotateLeft, m_pBmpRotateRight, m_pBmpCrossRead };
	IPDF_DIBitmap* BmpColds[9] = { m_pBmpZoomoutCold,m_pBmpZoominCold,m_pBmpFirstPageCold,m_pBmpPrevPageCold,m_pBmpNextPageCold,m_pBmpLastPageCold,NULL, NULL, NULL };

	nBmps = sizeof(Bmps) / sizeof(IPDF_DIBitmap*);
	for (int i = 0; i < nBmps; i++) {
		if (Bmps[i]) {
			Bmps[i]->Release();
		}
		if (BmpColds[i]) {
			BmpColds[i]->Release();
		}
	}
	if (m_TipCtrl.GetSafeHwnd()) {
		m_TipCtrl.DestroyWindow();
	}
	CWnd::OnDestroy();
}


IPDF_DIBitmap* CAmdEdt_ReadBar::GetCurModeBmp()
{
	if (m_nLayoutMode == PDF_SHOWMODE_SINGLE) {
		return m_BmpViewMode[0];
	}
	if (m_nLayoutMode == PDF_SHOWMODE_CONTINUOUS) {
		return m_BmpViewMode[1];
	}
	if (m_nLayoutMode == PDF_SHOWMODE_SINGLE_FACING) {
		return m_BmpViewMode[2];
	}
	if (m_nLayoutMode == PDF_SHOWMODE_CONTINUOUS_FACING) {
		return m_BmpViewMode[3];
	}
	if (m_nLayoutMode == 88) {
		return m_BmpViewMode[4];
	}
	return m_BmpViewMode[1];
}
void CAmdEdt_ReadBar::OnPaint()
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
	memDC.FillSolidRect(rcClient.left, rcClient.top, rcClient.Width(), rcClient.Height(), CLR_CUR_SEL);

	
	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	pWinDC->Attach(memDC.GetSafeHdc());

	
	

	
	
	{
		COLORREF clr_bg = m_bInViewModeBtn ? RGB(239, 227, 255) : RGB(218, 218, 218);
		COLORREF clr_fill = (m_bInViewModeBtn ? RGB(218, 218, 218) : RGB(255, 255, 255));
		IPDF_DIBitmap* pBmpMode = GetCurModeBmp();
		CRect rcDrop = m_rcViewModeBtn;
		
		rcDrop.left = rcDrop.right - 8;
		_DrawComboBtn(&memDC, g, pWinDC, m_rcViewModeBtn,
			clr_bg, clr_fill, pBmpMode, rcDrop);
	}
	CTypedPtrArray<CPtrArray, CRect*> arrBtns;
	arrBtns.Add(&m_rcZoomOutBtn); arrBtns.Add(&m_rcZoomInBtn);
	arrBtns.Add(&m_rcFirstPageBtn); arrBtns.Add(&m_rcPrevPageBtn); arrBtns.Add(&m_rcNextPageBtn);
	arrBtns.Add(&m_rcLastPageBtn); arrBtns.Add(&m_rcRotateLeftBtn); arrBtns.Add(&m_rcRotateRightBtn); arrBtns.Add(&m_rcCrossReadBtn);
	

	




	BOOL arrInBtn[9] = { m_bInZoomOutBtn, m_bInZoomInBtn, m_bInFirstPageBtn,
	m_bInPrevPageBtn, m_bInNextPageBtn, m_bInLastPageBtn, m_bInRotaateLeftBtn, m_bInRotaateRightBtn,
		m_bInCrossReadBtn };
	BOOL bHand = FALSE;
	iAmdEdt_Tool* pTool = theApp.GetCurTool();
	if (pTool) {
		CStringA csName = pTool->GetName();
		if (0 == csName.Compare(TNAME_HAND)) {
			bHand = TRUE;
		}
	}

	





	IPDF_DIBitmap* arrBmps[9] = { m_nZoom > 25 ? m_pBmpZoomout : m_pBmpZoomout,
	m_nZoom < 500 ? m_pBmpZoomin : m_pBmpZoominCold, m_iPage > 0 ? m_pBmpFirstPage : m_pBmpFirstPageCold,
	m_iPage > 0 ? m_pBmpPrevPage : m_pBmpPrevPageCold, (m_iPage < (m_nPageCount - 1)) ? m_pBmpNextPage : m_pBmpNextPageCold,
	(m_iPage < (m_nPageCount - 1)) ? m_pBmpLastPage : m_pBmpLastPageCold, m_pBmpRotateLeft, m_pBmpRotateRight, m_pBmpCrossRead };

	int nBtns = arrBtns.GetSize();
	for (int i = 0; i < nBtns; i++) {
		_DrawCmnBtn(&memDC, pWinDC, g,
			*arrBtns[i], arrBmps[i], arrInBtn[i],FALSE);
	}
	CFont* pOldFont = memDC.SelectObject(&m_fontBar);
	
	{
		COLORREF clr_bg = m_bInZoomBtn ? RGB(239, 227, 255) : RGB(218, 218, 218);
		COLORREF clr_fill = (m_bInZoomBtn ? RGB(218, 218, 218) : RGB(247, 247, 247));
		CString csText;
		csText.Format(L"%d", m_nZoom);
		csText += L"%";
		CRect rcDrop = m_rcZoomBtn;
		rcDrop.right -= 4;
		rcDrop.left = rcDrop.right - 12;
		_DrawCombo(&memDC, g, pWinDC, m_rcZoomBtn,
			clr_bg, clr_fill, csText, rcDrop);
	}
	
	{
		COLORREF clr_bg = m_bInGotoPageBtn ? RGB(239, 227, 255) : RGB(218, 218, 218);
		COLORREF clr_fill = (m_bInGotoPageBtn ? RGB(218, 218, 218) : RGB(255, 255, 255));
		CString csText;
		csText.Format(L"%d / %d", m_iPage + 1, m_nPageCount);
		_DrawCombo(&memDC, g, pWinDC, m_rcGotoPageBtn,
			clr_bg, clr_fill, csText, CRect());
	}
	CRect* arrSeps[3] = { &m_rcSep1, &m_rcSep2, &m_rcSep3 };
	int nSeps = sizeof(arrSeps) / sizeof(CRect*);
	for (int i = 0; i < nSeps; i++) {
		CRect rc = *arrSeps[i];
		rc.DeflateRect(0, 4);
		memDC.FillSolidRect(&rc, RGB(210, 210, 210));
	}

	
	pWinDC->Release();

	dc.FillSolidRect(rcClient.left, rcClient.top, rcClient.Width(), rcClient.Height(), CSkinMgr::Get()->m_clrBottomViewBarBg.ToCOLORREF());
	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	if (pOldBmp) {
		memDC.SelectObject(pOldBmp);
	}
	memDC.SelectObject(pOldFont);
	memBmp.DeleteObject();
	memDC.DeleteDC();
}


void CAmdEdt_ReadBar::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);
	if (cx == 0 || cy == 0)
		return;

	LayoutBtns();

}

void CAmdEdt_ReadBar::OnLButtonDown(UINT nFlags, CPoint point)
{
	m_ptLBtnDown = point;
	CWnd::OnLButtonDown(nFlags, point);
}

void CAmdEdt_ReadBar::OnLButtonUp(UINT nFlags, CPoint point)
{
	





	CRect* arrRects[12] = { &m_rcViewModeBtn, &m_rcZoomOutBtn, &m_rcZoomBtn, &m_rcZoomInBtn, &m_rcFirstPageBtn,&m_rcPrevPageBtn,
	&m_rcGotoPageBtn,&m_rcNextPageBtn,&m_rcLastPageBtn, &m_rcRotateLeftBtn, &m_rcRotateRightBtn, &m_rcCrossReadBtn };
	BOOL arrEnable[12] = { TRUE, m_nZoom > 25, TRUE, m_nZoom < 500, m_iPage > 0, m_iPage > 0,
		TRUE, m_iPage < m_nPageCount, m_iPage < m_nPageCount, TRUE, TRUE, TRUE};
	int nBtns = sizeof(arrRects) / sizeof(CRect*);
	for (int i = 0; i < nBtns; i++) {
		if (!arrEnable[i]) {
			continue;
		}
		if (arrRects[i]->PtInRect(point)
			&& arrRects[i]->PtInRect(m_ptLBtnDown)) {
			if (i == 0) {
				OnClickViewMode();
			}
			else if (i == 1) {
				OnClickZoomout();
			}
			else if (i == 2) {
				OnClickZoom();
			}
			else if (i == 3) {
				OnClickZoomin();
			}
			else if (i == 4) {
				OnClickFirstPage();
			}
			else if (i == 5) {
				OnClickPrevPage();
			}
			else if (i == 6) {
				OnClickGotoPage();
			}
			else if (i == 7) {
				OnClickNextPage();
			}
			else if (i == 8) {
				OnClickLastPage();
			}
			else if (i == 9) {
				OnClickRotateLeft();
			}
			else if (i == 10) {
				OnClickRotateRight();
			}
			else if (i == 11) {
				OnClickCrossReading();
			}
			else if (i == 12) {
				OnClickTransDoc();
			}
			else if (i == 13) {
				OnClickAI();
			}
		}
	}
	m_ptLBtnDown = CPoint(-1, -1);
	CWnd::OnLButtonUp(nFlags, point);
}

CAmdEdt_PDFView* CAmdEdt_ReadBar::GetPDFView()
{
	CAmdEdt_PDFView* pView = NULL;
	CAmdEdt_ToolPane* pParent = (CAmdEdt_ToolPane*)GetParent();
	if (pParent) {
		CWnd* pWnd = pParent->GetCmdTartetWnd();
		if (pWnd && pWnd->IsKindOf(RUNTIME_CLASS(CAmindPDFView))) {
			CAmindPDFView* pAdmView = (CAmindPDFView*)pWnd;
			pView = pAdmView->GetPDFView();
		}
	}
	return pView;
}



















void CAmdEdt_ReadBar::OnClickViewMode()
{
	CAmdEdt_DropWnd dropwnd(this);
	dropwnd.m_bShowDropWndTop = FALSE;
	CRect rcWin = m_rcViewModeBtn;
	ClientToScreen(&rcWin);
	dropwnd.m_ptShow.x = rcWin.left;
	dropwnd.m_ptShow.y = rcWin.bottom + 1;
	dropwnd.SetMinWidth(200);
	dropwnd.SetBgClr(CSkinMgr::Get()->m_clrDlgBg);
	
	dropwnd.SetItemHeight(40);

	UINT Tips[6] = { IDS_DISPLAYMODE_SINGLEPAGE,IDS_DISPLAYMODE_SINGLECONTINUE,IDS_DISPLAYMODE_TWOPAGE,IDS_DISPLAYMODE_TWOPAGECONTINUE,0, IDS_DISPLAYMODE_COVERPAGE };
	int Mode[6] = { PDF_SHOWMODE_SINGLE, PDF_SHOWMODE_CONTINUOUS, PDF_SHOWMODE_SINGLE_FACING, PDF_SHOWMODE_CONTINUOUS_FACING,-1, 88 };
	int nItems = sizeof(Tips) / sizeof(UINT);
	for (int i = 0; i < nItems; i++) {
		CString cs = (Tips[i] == 0) ? L"Sep" : CAmdEdt_LanguageMgr::LoadString("AmindPDF", Tips[i]);
		CAmdEdt_DropItem* p = dropwnd.AddItem(cs);
		if (Tips[i] == 0) {
			p->SetColors(CLR_DLG_BG, RGB(224, 224, 224));
			p->SetSep(TRUE);
			p->SetSepClr(RGB(208, 208, 208));
		}
		else {
			p->SetColors(CLR_DLG_BG, RGB(224, 224, 224));
			p->SetItemData(Mode[i]);
			p->SetTextColors(0, RGB(152, 152, 152), 0, CLR_DLG_OK_NORMAL);
			p->SetItemFont(&m_fontBar);
		}

	}

	if (IDOK == dropwnd.DoModal()) {
		CAmdEdt_PDFView* pView = GetPDFView();
		if (!pView)
			return;
		CAmdEdt_DropItem* pSel = dropwnd.GeSelItem();
		if (pSel) {

			int nMode = pSel->GetItemData();
			if (nMode == 88) {
				pView->SetCoverPage(TRUE);
				pView->ChangeShowMode(PDF_SHOWMODE_CONTINUOUS_FACING, 2);
			}
			else {
				pView->SetCoverPage(FALSE);
				int nFacing = (nMode == PDF_SHOWMODE_SINGLE || nMode == PDF_SHOWMODE_CONTINUOUS) ? 1 : 2;
				pView->SetLayoutSHowMode(nMode, nFacing);
				pView->ChangeShowMode(nMode, nFacing);
			}
			m_nLayoutMode = nMode;
		}
	}
}
void CAmdEdt_ReadBar::OnClickZoomout()
{
	CAmdEdt_PDFView* pView = GetPDFView();
	if (!pView)
		return;
	pView->OnZoomOut();
	int iPage;
	float zoom;
	float x, y;
	BOOL bCov;
	pView->GetCurPageStates(iPage, zoom, x, y, bCov);
	int nZ = m_nZoom;
	m_nZoom = zoom * 100.f;
	if (nZ != m_nZoom) {
		CRect rc;
		rc.UnionRect(m_rcZoomOutBtn, m_rcZoomInBtn);
		InvalidateRect(rc);
	}
}
void CAmdEdt_ReadBar::OnClickZoom()
{
	CAmdEdt_PDFView* pView = GetPDFView();
	if (!pView)
		return;
	CAmdEdt_DropWnd dropwnd(this);
	dropwnd.m_bShowDropWndTop = FALSE;
	CRect rcWin = m_rcZoomBtn;
	ClientToScreen(&rcWin);
	dropwnd.m_ptShow.x = rcWin.left;
	dropwnd.m_ptShow.y = rcWin.bottom + 1;
	dropwnd.SetMinWidth(200);
	dropwnd.SetBgClr(CSkinMgr::Get()->m_clrDlgBg);
	
	dropwnd.SetItemHeight(40);


	int factors[8] = { 500, 300,200,150,100,75,50,25 };
	int n = sizeof(factors) / sizeof(int);
	for (int i = 0; i < n; i++) {
		CString cs;
		cs.Format(L"%d", factors[i]);
		cs += L"%";
		CAmdEdt_DropItem* p = dropwnd.AddItem(cs);
		p->SetColors(CLR_DLG_BG, RGB(224, 224, 224));
		p->SetItemData(i);
		p->SetTextColors(0, RGB(152, 152, 152), 0, CLR_DLG_OK_NORMAL);
		p->SetItemFont(&m_fontBar);
		if (m_nZoom == factors[i]) {
			p->SetSelected(TRUE);
		}
	}
	CAmdEdt_DropItem* pSep = dropwnd.AddItem(L"Sep");
	pSep->SetColors(CLR_DLG_BG, RGB(224, 224, 224));
	pSep->SetSep(TRUE);
	pSep->SetSepClr(RGB(208, 208, 208));

	UINT ZoomMode[4] = { IDS_ZOOMMODE_FITPAGE, IDS_ZOOMMODE_ACTUALSIZE, IDS_ZOOMMODE_FITWIDTH, IDS_ZOOMMODE_FITHEIGHT };
	_ZOOMMODE Modes[4] = { ZOOM_MODE_FIT_PAGE, ZOOM_MODE_ACTUAL_SIZE, ZOOM_MODE_FIT_WIDTH,ZOOM_MODE_FIT_HEIGHT };
	int z = sizeof(ZoomMode) / sizeof(UINT);
	for (int i = 0; i < z; i++) {
		CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", ZoomMode[i]);
		CAmdEdt_DropItem* p = dropwnd.AddItem(cs);
		p->SetColors(CLR_DLG_BG, RGB(224, 224, 224));
		p->SetItemData(n + i);
		p->SetTextColors(0, RGB(152, 152, 152), 0, CLR_DLG_OK_NORMAL);
		p->SetItemFont(&m_fontBar);
	}

	if (IDOK == dropwnd.DoModal()) {
		CAmdEdt_DropItem* pSel = dropwnd.GeSelItem();
		if (pSel) {
			int nData = pSel->GetItemData();
			if (nData >= 0 && nData < (sizeof(factors) / sizeof(int))) {
				pView->ZoomTo(ZOOM_MODE_ACTUAL_SCALE, factors[nData] / 100.f);
				m_nZoom = factors[nData];
			}
			else if (nData > n && nData <= (n + (sizeof(ZoomMode) / sizeof(LPCWSTR)))) {
				_ZOOMMODE nMode = Modes[nData - n];
				pView->ZoomTo(nMode, 1.f);
			}
			CRect rc;
			rc.UnionRect(m_rcZoomOutBtn, m_rcZoomInBtn);
			InvalidateRect(rc);
		}
	}

}
void CAmdEdt_ReadBar::OnClickZoomin()
{
	CAmdEdt_PDFView* pView = GetPDFView();
	if (!pView)
		return;

	pView->OnZoomIn();
	int iPage;
	float zoom;
	float x, y;
	BOOL bCov;
	pView->GetCurPageStates(iPage, zoom, x, y, bCov);
	int nZ = m_nZoom;
	m_nZoom = zoom * 100.f;
	if (nZ != m_nZoom) {
		CRect rc;
		rc.UnionRect(m_rcZoomOutBtn, m_rcZoomInBtn);
		InvalidateRect(rc);
	}
}
void CAmdEdt_ReadBar::OnClickFirstPage()
{
	if (m_iPage == 0) {
		return;
	}
	CAmdEdt_PDFView* pView = GetPDFView();
	if (!pView)
		return;
	pView->GotoPage(0);
	m_iPage = 0;

	CRect rc;
	rc.UnionRect(m_rcFirstPageBtn, m_rcLastPageBtn);
	InvalidateRect(rc);
}
void CAmdEdt_ReadBar::OnClickPrevPage()
{
	if (m_iPage == 0) {
		return;
	}
	CAmdEdt_PDFView* pView = GetPDFView();
	if (!pView)
		return;
	--m_iPage;
	if (m_iPage < 0) {
		m_iPage = 0;
	}
	pView->GotoPage(m_iPage);

	CRect rc;
	rc.UnionRect(m_rcFirstPageBtn, m_rcLastPageBtn);
	InvalidateRect(rc);
}
void CAmdEdt_ReadBar::OnClickGotoPage()
{
	CAmdEdt_PDFView* pView = GetPDFView();
	if (!pView)
		return;
	CRect rcThis;
	GetWindowRect(&rcThis);
	CRect rcWin = m_rcGotoPageBtn;
	ClientToScreen(&rcWin);
	CGotoPagePane dlg;
	dlg.m_ptShow.x = rcWin.left + rcWin.Width() / 2;
	dlg.m_ptShow.y = rcThis.top;
	dlg.m_iPage = m_iPage;
	dlg.m_nPageCount = m_nPageCount;
	if (dlg.DoModal() == IDOK) {
		int iPage = dlg.m_iPage;
		if (iPage <= 0) {
			iPage = 0;
		}
		if (iPage >= m_nPageCount) {
			iPage = m_nPageCount - 1;
		}
		m_iPage = iPage;
		pView->GotoPage(iPage);
	}
}
void CAmdEdt_ReadBar::OnClickNextPage()
{
	if (m_iPage >= m_nPageCount) {
		return;
	}
	CAmdEdt_PDFView* pView = GetPDFView();
	if (!pView)
		return;

	++m_iPage;
	if (m_iPage >= m_nPageCount) {
		m_iPage = m_nPageCount - 1;
	}
	pView->GotoPage(m_iPage);

	CRect rc;
	rc.UnionRect(m_rcFirstPageBtn, m_rcLastPageBtn);
	InvalidateRect(rc);

}
void CAmdEdt_ReadBar::OnClickLastPage()
{
	if (m_iPage == m_nPageCount - 1) {
		return;
	}
	CAmdEdt_PDFView* pView = GetPDFView();
	if (!pView)
		return;
	pView->GotoPage(m_nPageCount - 1);
	m_iPage = m_nPageCount - 1;

	CRect rc;
	rc.UnionRect(m_rcFirstPageBtn, m_rcLastPageBtn);
	InvalidateRect(rc);
}
void CAmdEdt_ReadBar::OnClickRotateLeft() {
	CAmdEdt_PDFView* pView = GetPDFView();
	if (!pView)
		return;
	pView->OnRotateLeft();
}
void CAmdEdt_ReadBar::OnClickRotateRight() {
	CAmdEdt_PDFView* pView = GetPDFView();
	if (!pView)
		return;
	pView->OnRotateRight();
}
void CAmdEdt_ReadBar::OnClickCrossReading()
{
	CAmdEdt_PDFView* pView = GetPDFView();
	if (!pView)
		return;
	pView->OnCrossReading();
}
void CAmdEdt_ReadBar::OnClickTransDoc()
{
	CAmdEdt_PDFView* pView = GetPDFView();
	if (!pView)
		return;
	pView->OnTransDoc();
}
void CAmdEdt_ReadBar::OnClickAI()
{
	CAmdEdt_PDFView* pView = GetPDFView();
	if (!pView)
		return;
	CAmdEdt_DropWnd dropwnd(this);
	dropwnd.m_bShowDropWndTop = FALSE;
	
	CRect rcWin = m_rcCrossReadBtn;
	ClientToScreen(&rcWin);
	dropwnd.m_ptShow.x = rcWin.left;
	dropwnd.m_ptShow.y = rcWin.bottom + 1;
	dropwnd.SetMinWidth(200);
	dropwnd.SetBgClr(CSkinMgr::Get()->m_clrDlgBg);
	
	dropwnd.SetItemHeight(40);

	UINT Tips[4] = { IDS_AI_READING_SUMARY,IDS_AI_READING_TALKDOC,IDS_AI_READING_SWPIC,IDS_AI_PDF_AGENT };
	int nItems = sizeof(Tips) / sizeof(UINT);
	for (int i = 0; i < nItems; i++) {
		CString cs = (Tips[i] == 0) ? L"Sep" : CAmdEdt_LanguageMgr::LoadString("AmindPDF", Tips[i]);
		CAmdEdt_DropItem* p = dropwnd.AddItem(cs);
		if (Tips[i] == 0) {
			p->SetColors(CLR_DLG_BG, RGB(224, 224, 224));
			p->SetSep(TRUE);
			p->SetSepClr(RGB(208, 208, 208));
		}
		else {
			p->SetColors(CLR_DLG_BG, RGB(224, 224, 224));
			p->SetItemData(Tips[i]);
			p->SetTextColors(0, RGB(152, 152, 152), 0, CLR_DLG_OK_NORMAL);
			p->SetItemFont(&m_fontBar);
		}

	}

	if (IDOK == dropwnd.DoModal()) {
		CAmdEdt_DropItem* pSel = dropwnd.GeSelItem();
		if (pSel) {
			DWORD dwData = pSel->GetItemData();
			if (dwData == IDS_AI_READING_SUMARY) {
				pView->DoAiJob(5);
			}
			else if (dwData == IDS_AI_READING_TALKDOC) {
				pView->DoAiJob(0);
			}
			else if (dwData == IDS_AI_READING_SWPIC) {
				pView->DoAiJob(7);
			}
			else if (dwData == IDS_AI_PDF_AGENT) {
				pView->DoAiJob(8);
			}
		}
	}

}
BOOL CAmdEdt_ReadBar::ProcessBtnStates(CRect rcBtn, BOOL& bInBtn, BOOL bEnable, CPoint point)
{
	if (!bEnable) {
		return FALSE;
	}
	if (rcBtn.PtInRect(point)) {

		if (!bInBtn) {
			bInBtn = TRUE;
			InvalidateRect(rcBtn);
			return TRUE;
		}
	}
	else {
		if (bInBtn) {
			bInBtn = FALSE;
			InvalidateRect(rcBtn);
		}
	}
	return FALSE;
}
void CAmdEdt_ReadBar::OnMouseMove(UINT nFlags, CPoint point)
{
	CWnd::OnMouseMove(nFlags, point);
	::SetCursor(::LoadCursor(NULL, IDC_ARROW));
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
	








	BOOL* arrInBtn[12] = { &m_bInViewModeBtn, &m_bInZoomOutBtn, &m_bInZoomBtn, &m_bInZoomInBtn, &m_bInFirstPageBtn,
	&m_bInPrevPageBtn, &m_bInGotoPageBtn, &m_bInNextPageBtn, &m_bInLastPageBtn, &m_bInRotaateLeftBtn, &m_bInRotaateRightBtn,
		&m_bInCrossReadBtn };
	CRect* arrRects[12] = { &m_rcViewModeBtn, &m_rcZoomOutBtn, &m_rcZoomBtn, &m_rcZoomInBtn, &m_rcFirstPageBtn,&m_rcPrevPageBtn,
	&m_rcGotoPageBtn,&m_rcNextPageBtn,&m_rcLastPageBtn,&m_rcRotateLeftBtn, &m_rcRotateRightBtn, &m_rcCrossReadBtn };
	BOOL arrEnable[12] = { TRUE, m_nZoom > 25, TRUE, m_nZoom < 500, m_iPage > 0, m_iPage > 0,
		TRUE, m_iPage < m_nPageCount, m_iPage < m_nPageCount, TRUE, TRUE, TRUE };

	int nBtns = sizeof(arrRects) / sizeof(CRect*);
	for (int i = 0; i < nBtns; i++) {
		if (ProcessBtnStates(*arrRects[i], (*arrInBtn[i]), arrEnable[i], point)) {
			return;
		}
	}

}
void CAmdEdt_ReadBar::OnRButtonDown(UINT nFlags, CPoint point)
{
	CWnd::OnRButtonDown(nFlags, point);
}
void CAmdEdt_ReadBar::OnRButtonUp(UINT nFlags, CPoint point)
{
	CWnd::OnRButtonUp(nFlags, point);
}
LRESULT CAmdEdt_ReadBar::OnMouseLeave(WPARAM wParam, LPARAM lParam)
{
	m_uStatus &= (~CBS_OVER);
	m_uStatus &= (~CBS_TRACKING);

	return 0;
}
LRESULT CAmdEdt_ReadBar::OnMouseHover(WPARAM wParam, LPARAM lParam)
{

	CWnd::OnMouseHover(wParam, lParam);
	return 0;
}

LRESULT CAmdEdt_ReadBar::OnIdleUpdateCmdUI(WPARAM wParam, LPARAM)
{

	return 0L;
}



void CAmdEdt_ReadBar::OnBtnNail()
{
	BOOL bNail = theApp.IsAlwaysShowViewBar();
	bNail = !bNail;
	theApp.SetAlwaysShowViewBar(bNail);

}
