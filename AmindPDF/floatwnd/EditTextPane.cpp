#include "pch.h"
#include "EditTextPane.h"
#include "../MainFrm.h"
#include "annot_panes.h"
#include "../resource.h"

#include "../Amd_Language.h"
#include "../Utilities.h"
#ifndef SHARED_HANDLERS
#include "../AmindPDF.h"
#endif
#include "../rightpanel/colorpanel.h"
#include "../ui_style.h"
#include "../SkinMgr/SkinMgr.h"

#define CLR_ARGB_MAKE(a,r,g,b) (((unsigned int)(a) << 24) | ((r) << 16) | ((g) << 8) | (b))
#define CLR_EDITTEXT_PANE_BACKGROUND	RGB(240, 240, 240)


static float _gFontSize[] = { 5.f,5.5f,6.5f,7.5f,8.f,9.f,10.f,10.5f,11.f,12.f,14.f,16.f,18.f,20.f,22.f,24.f,26.f,28.f,36.f,48.f,72.f };



CEditTextPane::CEditTextPane(CWnd* pParent)
	:CDialogEx(IDD, pParent)
{
	m_pBackGround = NULL;
	m_uStatus = 0;
	m_bMouseEnter = FALSE;
	m_hParent = pParent->GetSafeHwnd();
	m_bInit = FALSE;
	m_pBmpTip = NULL;


	m_iHovBtn =-1;
	m_iPressedBtn=-1;
	m_fFontSize = 12.f;
}

CEditTextPane::~CEditTextPane()
{


}

void CEditTextPane::DrawBackground(CDC* pCmpDC, CDC* pDC, const CRect& rcDest, int xSrc, int ySrc)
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

void CEditTextPane::BuildBackground()
{
	
	



































}



















BEGIN_MESSAGE_MAP(CEditTextPane, CWnd)
	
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
	ON_MESSAGE(UMSG_COMBO_SEL_CHANGE, &CEditTextPane::OnUserMsgComboSelChange)

	
	













	ON_WM_SHOWWINDOW()
	ON_WM_CANCELMODE()
	ON_WM_ACTIVATE()
END_MESSAGE_MAP()

void CEditTextPane::OnCancelMode()
{
	if (GetCapture() == this) {
		ReleaseCapture();
		this->ShowWindow(SW_HIDE);
	}
	
}
void CEditTextPane::OnActivate(UINT nState, CWnd* pWndOther, BOOL bMinimized)
{
	CDialogEx::OnActivate(nState, pWndOther, bMinimized);
	if (nState == WA_INACTIVE) {
		if (GetCapture() == this) {
			ReleaseCapture();
		}
	
	}
}
BOOL CEditTextPane::OnInitDialog()
{
	theApp.EnableWindowRoundedCorners(GetSafeHwnd(), DWMWCP_ROUND_A);
	CDialogEx::OnInitDialog();
	

	int w=0, h=0;
	CalcSize(w, h);
	CRect rcWin;
	GetWindowRect(&rcWin);
	rcWin.right = rcWin.left + w;
	rcWin.bottom = rcWin.top + h;
	MoveWindow(&rcWin);

	return TRUE;
}











































































































static BOOL checkFloatType(float num) {
	
	float num_times_2 = num * 2.0;
	
	int rounded = llround(num_times_2);
	
	if (fabs(num_times_2 - rounded) < DBL_EPSILON) {
		
		if (rounded % 2 == 0) {
			return TRUE;
		}
		else {
			
		}
	}
	else {
		
	}
	return FALSE;
}
static void _DrawCmb(Gdiplus::Graphics& g, CRect* pRect, Color clrBorder, Color clrBg) {
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CSkinMgr::DrawRoundRect(g, *pRect, 8, 1, clrBorder, TRUE, clrBg);
}
void CEditTextPane::OnPaint()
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
	memDC.FillSolidRect(rcClient.left, rcClient.top, rcClient.Width(), rcClient.Height(), 
		pSkinMgr->m_clrFloatPaneBg.ToCOLORREF());
	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);

	


	
	
	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	pWinDC->Attach(memDC.GetSafeHdc());
	
	









	
	
	CSkinMgr::FilleRect(g, rcClient, pSkinMgr->m_clrFloatPaneBg, TRUE);

	BOOL CheckedBtns[] = { 0, 0, 0, m_bBold, m_bItalic, m_bUnderline,
	m_nAlign == 0, m_nAlign == 1, m_nAlign == 2, m_nAlign == 3, m_nScript == 1, m_nScript == 2 };
	int nBtns = m_arrBtnRect.GetSize();
	for (int i = 0; i < nBtns; i++) {
		CRect* p = m_arrBtnRect[i];
		if (i <= 1) {
			Color clrBg = (i == m_iHovBtn) ? pSkinMgr->m_clrEditPaneCmbBgHov : pSkinMgr->m_clrEditPaneCmbBg;
			Color clrBorder = (i == m_iHovBtn) ? pSkinMgr->m_clrEditPaneCmbBorderHov : pSkinMgr->m_clrEditPaneCmbBorder;
			_DrawCmb(g, p, clrBorder, clrBg);
			int nDrop = 14;
			IPDF_DIBitmap* pDropBmp = pSkinMgr->GetDropArrowBmp();
			if (pDropBmp) {
				nDrop = pDropBmp->GetWidth();
				int t = p->top + (p->Height() - pDropBmp->GetHeight()) / 2;
				pWinDC->SetDIBits(pDropBmp, p->right - nDrop, t);
			}
			CRect rcCmb = *p;
			rcCmb.right -= nDrop;
			BOOL bInt = checkFloatType(m_fFontSize);
			CString csSize; csSize.Format(bInt ? L"%.0f":L"%.1f", m_fFontSize);
			CString cs = (i == 0) ? m_csCurFontName : csSize;
			RectF rf; rf.X = p->left; rf.Y = p->top; rf.Width = rcCmb.Width(); rf.Height = p->Height();
			CSkinMgr::DrawText(g, cs, rf, TRUE, TRUE, TRUE, pSkinMgr->m_clrText91, pSkinMgr->m_csFontMain,
				pSkinMgr->m_fFloatPaneBtnFontSize, FontStyleRegular);
		}
		else {
			Color clrBg = (i == m_iHovBtn) ? pSkinMgr->m_clrEditPaneBtnBgHov : pSkinMgr->m_clrEditPaneBtnBg;
			Color clrBorder = (i == m_iHovBtn) ? pSkinMgr->m_clrEditPaneBtnBorderHov : pSkinMgr->m_clrEditPaneBtnBorder;
			BOOL bChecked = CheckedBtns[i];
			if (bChecked) {
				clrBg = pSkinMgr->m_clrEditPaneBtnBgChecked;
				clrBorder = pSkinMgr->m_clrEditPaneBtnBorderChecked;
			}
			CSkinMgr::DrawRoundRect(g, *p, 8, 1, clrBorder, TRUE, clrBg);

			IPDF_DIBitmap* pBmp = m_arrBtnBmps[i - 2];
			int left = p->left + (p->Width() - pBmp->GetWidth()) / 2;
			int top = p->top + (p->Height() - pBmp->GetHeight()) / 2;
			pWinDC->SetDIBits(pBmp, left, top);
		}
	}
	
	CRect* pRect1 = m_arrBtnRect[9];
	CRect* pRect2 = m_arrBtnRect[10];
	int x = pRect1->right + (pRect2->left - pRect1->right) / 2;
	int y = pRect1->top+4;
	int y2 = pRect1->bottom-4;
	Gdiplus::Pen pen(pSkinMgr->m_clrTitleBarSep, 1);
	pen.SetStartCap(Gdiplus::LineCapRound); 
	pen.SetEndCap(Gdiplus::LineCapRound);   
	g.DrawLine(&pen, x, y, x, y2);

	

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

BOOL CEditTextPane::OnEraseBkgnd(CDC* pDC)
{
	CRect rc;
	GetClientRect(&rc);
	pDC->FillSolidRect(&rc, CSkinMgr::Get()->m_clrFloatPaneBg.ToCOLORREF());
	return TRUE;
}
















HBRUSH CEditTextPane::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	if (nCtlColor == CTLCOLOR_DLG) {
		pDC->SetBkColor(CSkinMgr::Get()->m_clrFloatPaneBg.ToCOLORREF());
		return _PaneBgBrush();
	}
	return CDialogEx::OnCtlColor(pDC, pWnd, nCtlColor);
}

void CEditTextPane::CalcSize(int&w, int& h)
{
	
	int nMarginH = 12;
	int nMarginV = 12;
	int nBtnW = CSkinMgr::Get()->m_nFloatPaneBtnWidth;
	int nBtnSpace = CSkinMgr::Get()->m_nFloatPaneBtnSpace;


	int left = nMarginH;
	int top = nMarginV;
	
	int nCmbFontW = CSkinMgr::Get()->m_nEditPaneCmbFontW;
	left += nCmbFontW;
	left += nBtnSpace;
	
	int nCmbFontSizeW = CSkinMgr::Get()->m_nEditPaneCmbFontSizeW;
	left += nCmbFontSizeW;
	left += nBtnSpace;
	
	for (int i = 0; i < 4; i++) {
		left += nBtnW;
		if (i < 3) {
			left += nBtnSpace;
		}
	}
	w = left + nMarginH;
	
	top += nBtnSpace;
	top += nBtnW;

	left = nMarginH;
	
	for (int i = 0; i < 6; i++) {
		left += nBtnW;
		if (i < 5) {
			if (i == 3) {
				left += 20;
			}
			else {
				left += nBtnSpace;
			}
			
		}
	}
	left += nMarginH;
	w = max(w, left);

	
	top += nBtnW;
	top += nMarginV;
	h = top;
}
void CEditTextPane::LayoutBtns()
{
	int n = m_arrBtnRect.GetSize();
	for (int i = 0; i < n; i++) {
		CRect* p = m_arrBtnRect[i];
		if (p) {
			delete p;
		}
	}
	m_arrBtnRect.RemoveAll();

	
	int nMarginH = 12;
	int nMarginV = 12;
	int nBtnW = CSkinMgr::Get()->m_nFloatPaneBtnWidth;
	int nBtnSpace = CSkinMgr::Get()->m_nFloatPaneBtnSpace;


	int left =  nMarginH;
	int top =  nMarginV;
	
	int nCmbFontW = CSkinMgr::Get()->m_nEditPaneCmbFontW;
	CRect* pCmbFont = new CRect(left, top, left + nCmbFontW, top + nBtnW);
	m_arrBtnRect.Add(pCmbFont);
	left = pCmbFont->right;
	left += nBtnSpace;
	
	
	int nCmbFontSizeW = CSkinMgr::Get()->m_nEditPaneCmbFontSizeW;
	CRect* pCmbFontSize = new CRect(left, top, left + nCmbFontSizeW, top + nBtnW);
	m_arrBtnRect.Add(pCmbFontSize);
	left = pCmbFontSize->right;
	left += nBtnSpace;
	
	
	for (int i = 0; i < 4; i++) {
		CRect* p = new CRect(left, top, left + nBtnW, top + nBtnW);
		m_arrBtnRect.Add(p);
		left = p->right;
		if (i < 3) {
			left += nBtnSpace;
		}
	}
	
	top += nBtnSpace;
	top += nBtnW;

	left =  nMarginH;
	
	for (int i = 0; i < 6; i++) {
		CRect* p = new CRect(left, top, left + nBtnW, top + nBtnW);
		m_arrBtnRect.Add(p);
		left = p->right;
		if (i < 5) {
			if (i == 3) {
				left += 20;
			}
			else {
				left += nBtnSpace;
			}

		}
	}
}
int CEditTextPane::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CDialogEx::OnCreate(lpCreateStruct) == -1)
		return -1;
	EnableToolTips(TRUE);
	m_TipCtrl.Create(this);
	m_TipCtrl.Activate(TRUE);

	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	pSkinMgr->LoadEditTextPaneIcons(m_arrBtnBmps);

	
	CString csDefaultFont = L"Arial";
	iAmdEdt_FontMapper* pFontMapper = theApp.GetFontMapper();
	if (pFontMapper) {
		csDefaultFont = pFontMapper->GetDefualtFontName();
		int iFindFont = pFontMapper->FindFont(csDefaultFont);
		if (iFindFont >= 0) {
			LOGFONTW* p = pFontMapper->GetFontInfo(iFindFont);
			csDefaultFont = p->lfFaceName;
			
			
		}
	}
	
	m_csCurFontName = csDefaultFont;
	m_fFontSize = 12;
	m_bInit = TRUE;
	return 0;
}
void CEditTextPane::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);
	if (cx == 0 || cy == 0) {
		return;
	}
	
	
	LayoutBtns();

	UINT arrTip[20] = { IDC_BTN_FONTCOLOR,IDS_FORMAT_TEXTCOLOR,
		IDC_BTN_BOLD, IDS_FORMAT_BOLD, IDC_BTN_ITALIC,IDS_FORMAT_ITALIC,
	IDC_BTN_UNDERLINE,IDS_FORMAT_UNDERLINE,IDC_BTN_ALIGN_LEFT,IDS_FORMAT_ALIGN_LEFT,
	IDC_BTN_ALIGN_CENTER,IDS_FORMAT_ALIGN_CENTER,IDC_BTN_ALIGN_RIGHT,IDS_FORMAT_ALIGN_RIGHT,IDC_BTN_ALIGN_ADJUST, IDS_FORMAT_ALIGN_ADJUST,
	IDC_BTN_SUPPERSCRIPT,IDS_FORMAT_SUPSCRIPT,IDC_BTN_SUBSCRIPT,IDS_FORMAT_SUBSCRIPT };
	
	int n = m_arrBtnRect.GetSize();
	for (int i = 2; i < n; i++) {
		int nID = i + 1002;
		m_TipCtrl.DelTool(this, nID);

		CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", arrTip[2*i-3]);
		m_TipCtrl.AddTool(this, csTip, m_arrBtnRect[i], nID);
	}
}
void CEditTextPane::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	if (nChar == VK_ESCAPE) {
		this->ShowWindow(SW_HIDE);
		return;
	}
	
	CDialogEx::OnKeyDown(nChar, nRepCnt, nFlags);
}

BOOL CEditTextPane::PreTranslateMessage(MSG* pMsg)
{
	if (WM_SYSKEYDOWN == pMsg->message && pMsg->wParam == VK_MENU) {
		return TRUE;
	}
	
	if (WM_KEYDOWN == pMsg->message || WM_CHAR == pMsg->message)
	{
		this->ShowWindow(SW_HIDE);
		pMsg->hwnd = m_hParent;
		return FALSE;
	}
	if (m_TipCtrl.GetSafeHwnd()) {
		m_TipCtrl.RelayEvent(pMsg);
	}
	return CDialogEx::PreTranslateMessage(pMsg);
}
void CEditTextPane::OnShowWindow(BOOL bShow, UINT nStatus)
{
	CDialogEx::OnShowWindow(bShow, nStatus);

}


void CEditTextPane::OnLButtonDown(UINT nFlags, CPoint point)
{
	m_ptLBtnDown = point;
	CDialogEx::OnLButtonDown(nFlags, point);
}
void CEditTextPane::OnLButtonUp(UINT nFlags, CPoint point)
{
	int iPress = -1;
	int n = m_arrBtnRect.GetSize();
	for (int i = 0; i < n; i++) {
		if (m_arrBtnRect[i]->PtInRect(m_ptLBtnDown)
			&& m_arrBtnRect[i]->PtInRect(point)) {
			iPress = i;
			break;
		}
	}
	if (iPress >= 0) {
		switch (iPress)
		{
		case 0:
		{
			CAmdEdt_DropWnd dropwnd(this);
			
			dropwnd.InitColorFromSkinMgr();
			
			CSkinMgr* pDropSkin = CSkinMgr::Get();
			dropwnd.SetBgClr(pDropSkin->m_clrFloatPaneBg);
			dropwnd.SetBorderClr(pDropSkin->m_clrFloatPaneBorder);
			dropwnd.SetItemClrs(pDropSkin->m_clrFloatPaneBg,
				pDropSkin->m_clrEditPaneBtnBgHov, pDropSkin->m_clrAccent);
			dropwnd.m_bShowDropWndTop = FALSE;
			CRect rcWin = m_arrBtnRect[0];
			ClientToScreen(&rcWin);
			dropwnd.m_ptShow.x = rcWin.left-6;
			dropwnd.m_ptShow.y = rcWin.bottom + 1;
			int nMinW = max(100, rcWin.Width());
			dropwnd.SetMinWidth(nMinW);
			dropwnd.SetItemHeight(40);

			
			iAmdEdt_FontMapper* pFontMapper = theApp.GetFontMapper();
			if (pFontMapper) {
			
			
			
			
			
				int nFonts = pFontMapper->GetFontCount();
				for (int i = 0; i < nFonts; i++) {
					const LOGFONTW* pLogFont = pFontMapper->GetFontInfo(i);
					if (pLogFont) {
						CString csFontName(pLogFont->lfFaceName);
						CAmdEdt_DropItem* p = dropwnd.AddItem(csFontName);
						p->SetItemData(i);
					
					
					
					}

				}
			}

			if (IDOK == dropwnd.DoModal()) {
				CAmdEdt_DropItem* pSel = dropwnd.GeSelItem();
				if (pSel) {
					int iFont = pSel->GetItemData();
					if (!m_bInit) {
						theApp.OnFontDefault(iFont);
					}
					else {
						theApp.OnFontChanged(iFont);
					}
					m_csCurFontName = pSel->GetText();

					CRect rcWin = m_arrBtnRect[0];
					rcWin.InflateRect(2, 2);
					InvalidateRect(rcWin);
				}
			}
			
		}
		break;
		case 1:
		{
			CAmdEdt_DropWnd dropwnd(this);
			
			dropwnd.InitColorFromSkinMgr();
			
			CSkinMgr* pDropSkin = CSkinMgr::Get();
			dropwnd.SetBgClr(pDropSkin->m_clrFloatPaneBg);
			dropwnd.SetBorderClr(pDropSkin->m_clrFloatPaneBorder);
			dropwnd.SetItemClrs(pDropSkin->m_clrFloatPaneBg,
				pDropSkin->m_clrEditPaneBtnBgHov, pDropSkin->m_clrAccent);
			dropwnd.m_bShowDropWndTop = FALSE;
			CRect rcWin = m_arrBtnRect[1];
			ClientToScreen(&rcWin);
			dropwnd.m_ptShow.x = rcWin.left - 6;
			dropwnd.m_ptShow.y = rcWin.bottom + 1;
			int nMinW = max(100, rcWin.Width());
			dropwnd.SetMinWidth(nMinW);
			dropwnd.SetItemHeight(40);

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

				CAmdEdt_DropItem* p = dropwnd.AddItem(cs);
				p->SetItemData(i);
			}
			if (IDOK == dropwnd.DoModal()) {
				CAmdEdt_DropItem* pSel = dropwnd.GeSelItem();
				if (pSel) {
					int n = pSel->GetItemData();
					int nSizes = sizeof(_gFontSize) / sizeof(float);
					if (n >= 0 && n < nSizes) {
						m_fFontSize = _gFontSize[n];
						if (m_bInit) {
							theApp.OnFontSizeChanged(m_fFontSize);
						}
					}
				}
				CRect rcWin = m_arrBtnRect[1];
				rcWin.InflateRect(2, 2);
				InvalidateRect(rcWin);
			}
		}
		break;
		case 2:
			OnBnClickedBtnColor();
			break;
		case 3:
			OnBnClickedBtnBold();
			break;
		case 4:
			OnBnClickedBtnItalic();
			
			break;
		case 5:
			
			OnBnClickedBtnUnderline();
			break;
		case 6:
			OnBnClickedBtnAlignLeft();
			break;
		case 7:
			OnBnClickedBtnAlignCenter();
			break;
		case 8:
			OnBnClickedBtnAlignRight();
			break;
		case 9:

			OnBnClickedBtnAlignAjust();
			
			break;
		case 10:
			OnBnClickedBtnSupperScript();
			
			break;
		case 11:
			OnBnClickedBtnSubScript();
			break;

		default:
			break;
		}
	}
	m_ptLBtnDown = CPoint(-1,-1);
	CDialogEx::OnLButtonUp(nFlags, point);
}
void CEditTextPane::OnRButtonDown(UINT nFlags, CPoint point)
{
	CDialogEx::OnRButtonDown(nFlags, point);
}

BOOL CEditTextPane::PtInBtns(const CPoint& point)
{
	











	return FALSE;
}

void CEditTextPane::InitFonts()
{
	










































}
void CEditTextPane::InitFontSize()
{
	



















}

void CEditTextPane::OnMouseMove(UINT nFlags, CPoint point)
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
		if (m_arrBtnRect[i]->PtInRect(point)) {
			iHov = i;
			break;
		}
	}
	if (iHov != m_iHovBtn) {
		CRect rcInv;
		if (m_iHovBtn >= 0) {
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
	CDialogEx::OnMouseMove(nFlags, point);
}
LRESULT CEditTextPane::OnMouseLeave(WPARAM wParam, LPARAM lParam)
{
	m_uStatus &= (~CBS_OVER);
	m_uStatus &= (~CBS_TRACKING);
	return 0;
}
LRESULT CEditTextPane::OnMouseHover(WPARAM wParam, LPARAM lParam)
{
	m_uStatus |= CBS_OVER;
	

	return 0;
}
BOOL CEditTextPane::DestroyWindow()
{

	

	if (m_pBackGround) {
		m_pBackGround->DeleteObject();
		delete m_pBackGround;
		m_pBackGround = NULL;
	}
	if (m_pBmpTip) {
		m_pBmpTip->Release();
		m_pBmpTip = NULL;
	}
	if (m_TipCtrl.GetSafeHwnd()) {
		m_TipCtrl.DestroyWindow();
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
	return CDialogEx::DestroyWindow();
}



LRESULT CEditTextPane::OnUserMsgComboSelChange(WPARAM wParam, LPARAM lParam) {
	int ctrlID = (int)wParam;
	
	
































	return 0;
}
void CEditTextPane::OnCbnKillfocusComboFontSize()
{
	













}
void CEditTextPane::OnBnClickedBtnColor()
{
	CRect rcBtn = m_arrBtnRect[2];
	ClientToScreen(rcBtn);

	CAmdEdt_ColorPanel panel(this, rcBtn, TRUE);
	if (IDOK == panel.DoModal()) {
		m_clrText = panel.m_color;
		
		int r, g, b;
		r = GetRValue(m_clrText);
		g = GetGValue(m_clrText);
		b = GetBValue(m_clrText);
		unsigned int clr = CLR_ARGB_MAKE(255, r, g, b);
		theApp.OnFontClrChanged(clr);
	}
}
void CEditTextPane::OnBnClickedBtnBold()
{
	m_bBold = !m_bBold;

	theApp.OnBoldChanged(m_bBold);
}
void CEditTextPane::OnBnClickedBtnItalic()
{
	m_bItalic = !m_bItalic;

	theApp.OnItalicChanged(m_bItalic);
}
void CEditTextPane::OnBnClickedBtnUnderline()
{
	m_bUnderline = !m_bUnderline;

	theApp.OnUnderlineChanged(m_bUnderline);
}

void CEditTextPane::OnBnClickedBtnAlignLeft()
{
	m_nAlign = 0;
	CheckAlignBtn(m_nAlign);
	theApp.OnAlignChanged(m_nAlign);
}
void CEditTextPane::OnBnClickedBtnAlignCenter()
{
	m_nAlign = 1;
	CheckAlignBtn(m_nAlign);
	theApp.OnAlignChanged(m_nAlign);
}
void CEditTextPane::OnBnClickedBtnAlignRight()
{
	m_nAlign = 2;
	CheckAlignBtn(m_nAlign);
	theApp.OnAlignChanged(m_nAlign);
}
void CEditTextPane::OnBnClickedBtnAlignAjust()
{
	m_nAlign = 3;
	CheckAlignBtn(m_nAlign);
	theApp.OnAlignChanged(m_nAlign);
}

void CEditTextPane::OnBnClickedBtnSupperScript()
{
	if (0 == m_nScript || 2 == m_nScript) {
		m_nScript = 1;
	}
	else if (1 == m_nScript) {
		m_nScript = 0;
	}

	theApp.OnScriptChanged(m_nScript);
}
void CEditTextPane::OnBnClickedBtnSubScript()
{
	if (0 == m_nScript || 1 == m_nScript) {
		m_nScript = 2;
	}
	else if (2 == m_nScript) {
		m_nScript = 0;
	}

	theApp.OnScriptChanged(m_nScript);
}

static int _GetCharsetFromCodePage() {
	int char_set = PDSDK_FONT_ANSI_CHARSET;
	int acp = GetACP();
	switch (acp)
	{
	case 932:
		char_set = PDSDK_FONT_SHIFTJIS_CHARSET;
		break;
	case 936:
		char_set = PDSDK_FONT_GB2312_CHARSET;
		break;
	case 949:
		char_set = PDSDK_FONT_HANGEUL_CHARSET;
		break;
	case 950:
		char_set = PDSDK_FONT_CHINESEBIG5_CHARSET;
		break;
	default:
		break;
	}
	return char_set;

}

void CEditTextPane::UpdateFormatUI(IPDF_Font* pFont, float font_size, int align,
	BOOL bItalic, BOOL bBold, BOOL bUnderline, BOOL bStrikeout, int nScript, COLORREF clrText,
	float char_space, float word_space, float line_space)
{
	
	
	iAmdEdt_FontMapper* pFontMapper = theApp.GetFontMapper();
	if (pFontMapper) {
		int iFont = -1;
		if (NULL == pFont) {
			int char_set = _GetCharsetFromCodePage();
			iFont = pFontMapper->FindFont(char_set);
		}
		else {
			iFont = pFontMapper->FindFont(pFont, -1, 0, bItalic, bBold, FALSE, FALSE);
		}

		if (iFont == -1) {
			
			const wchar_t* pszFontName = pFont->GetFamilyName();
			CString csFontName(pszFontName);
			if (csFontName.IsEmpty()) {
				pszFontName = pFont->GetBaseFont();
				csFontName = pszFontName;
			}
			if (csFontName.IsEmpty()) {
				pszFontName = pFont->GetFaceName();
				csFontName = pszFontName;
			}
			if (pszFontName) {
				if (pFont->IsEmbbedded()) {
					int nPos = csFontName.Find(L'+');
					if (nPos >= 0) {
						csFontName = csFontName.Right(csFontName.GetLength() - nPos - 1);
					}
					csFontName = pFontMapper->GetAltFaceName(csFontName);
				}
			}
			else {

			}

			m_csCurFontName = csFontName;
			InvalidateRect(m_arrBtnRect[0]);
		}
		else {
			LOGFONTW* p = pFontMapper->GetFontInfo(iFont);
			m_csCurFontName = p->lfFaceName;
			InvalidateRect(m_arrBtnRect[0]);
		}
	}
	
	SetFontSize(font_size);
	SetAlign(align);
	SetItalic(bItalic);
	SetBold(bBold);
	SetUnerline(bUnderline);
	SetStrikeout(bStrikeout);
	SetScript(nScript);
	SetCharSpace(char_space);
	
	SetLineSpace(line_space);
	
	int a, r, g, b;
	a = COLOR_ARGB_A(clrText);
	r = COLOR_ARGB_R(clrText);
	g = COLOR_ARGB_G(clrText);
	b = COLOR_ARGB_B(clrText);
	COLORREF clr = COLOR_MAKERGB(r, g, b);
	SetTextColor(clr);
}


void CEditTextPane::SetScript(int nScript)
{
	if (m_nScript == nScript) {
		return;
	}
	m_nScript = nScript;
}
void CEditTextPane::CheckAlignBtn(int nAlign) {
	






	CRect rc = m_arrBtnRect[6];
	rc.UnionRect(rc, m_arrBtnRect[9]);
	rc.InflateRect(2, 2);
	InvalidateRect(rc);
}
void CEditTextPane::SetAlign(int nAlign)
{
	if (m_nAlign == nAlign) {
		return;
	}
	m_nAlign = nAlign;
	CheckAlignBtn(m_nAlign);
}
void CEditTextPane::SetCharSpace(float space)
{
	m_fCharSpace = space;
}
void CEditTextPane::SetLineSpace(float space)
{
	m_fLineSpace = space;
}

void CEditTextPane::SetBold(BOOL bBold)
{
	if (m_bBold == bBold) {
		return;
	}
	m_bBold = bBold;

}
void CEditTextPane::SetItalic(BOOL bItalic)
{
	if (m_bItalic == bItalic) {
		return;
	}
	m_bItalic = bItalic;

}
void CEditTextPane::SetTextColor(COLORREF clr)
{
	if (m_clrText == clr) {
		return;
	}
	m_clrText = clr;
	
	
}
void CEditTextPane::SetUnerline(BOOL bUnder)
{
	if (m_bUnderline == bUnder) {
		return;
	}
	m_bUnderline = bUnder;

}
void CEditTextPane::SetStrikeout(BOOL bStrikeout)
{
	if (m_bStrikeout == bStrikeout) {
		return;
	}
	m_bStrikeout = bStrikeout;
	
}
void CEditTextPane::SetFont(const CString& csFontName)
{

}

void CEditTextPane::SetFontSize(float size)
{
	
	m_fFontSize = size;
	InvalidateRect(m_arrBtnRect[1]);
}

