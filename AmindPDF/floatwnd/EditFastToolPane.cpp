
#include "pch.h"
#include "EditFastToolPane.h"
#include "../AmindPDF.h"
#include "../Resource.h"
#include "../titlebar/mainfrm_titlebtns.h"

#include "../PDSDK/include/ipdf_paragraph.h"
#include "../internalSDK/iAmdEdt_FontMapper.h"

#define TIMER_SHOW  1



CAmdEdt_EditFastToolPane::CAmdEdt_EditFastToolPane()
{
	m_pFontBtnGroup = NULL;
	m_pParaBtnGroup = NULL;
	m_pCurMouseOverBtn = NULL;
	m_pCurSelBtn = NULL;
	m_uStatus = 0;


	m_pCmdTargetWnd = NULL;
	m_fFontSize = 12.f;
	m_clrText = RGB(0,0,0);
	m_bBold = FALSE;
	m_bItalic = FALSE;
	m_bUnderline = FALSE;
	m_bStrikeout = FALSE;
	m_nScript = SCRIPT_NORMAL;
	m_nAlign = PARA_ALIGN_NONE;
	m_fCharSpace = 0.f;
	m_fLineSpace = 0.f;


	m_nBlendAplah = 0;
	m_pBackGround = NULL;
	m_bAutoHide = TRUE;
}
CAmdEdt_EditFastToolPane::~CAmdEdt_EditFastToolPane()
{
	if (m_pFontBtnGroup) {
		delete m_pFontBtnGroup;
	}
	if (m_pParaBtnGroup) {
		delete m_pParaBtnGroup;
	}
	if (m_pBackGround) {
		delete m_pBackGround;
	}
}
struct _EidtFastToolPaneBtnInfo {
	int nCmdID;
	int nTipID;
	LPCWSTR pszPng;
};
static _EidtFastToolPaneBtnInfo g_FontGroup[] = {
	{ID_FORMAT_FONTSIZEUP, IDS_FORMAT_FONTSIZEUP, L"Navagation\\Bookmark.png"},
	{ID_FORMAT_FONTSIZEDOWN, IDS_FORMAT_FONTSIZEDOWN, L"Navagation\\Pages.png"},
	{ID_FORMAT_BOLD, IDS_FORMAT_BOLD, L"Navagation\\Nail.png"},
	{ID_FORMAT_ITALIC, IDS_FORMAT_ITALIC, L"Navagation\\Nail.png"},
	{ID_FORMAT_TEXTCOLOR, IDS_FORMAT_TEXTCOLOR, L"Navagation\\Nail.png"}
};
static _EidtFastToolPaneBtnInfo g_ParaGroup[] = {
	{ID_FORMAT_ALIGN_LEFT, IDS_FORMAT_ALIGN_LEFT, L"Navagation\\Bookmark.png"},
	{ID_FORMAT_ALIGN_CENTER, IDS_FORMAT_ALIGN_CENTER, L"Navagation\\Pages.png"},
	{ID_FORMAT_ALIGN_RIGHT, IDS_FORMAT_ALIGN_RIGHT, L"Navagation\\Nail.png"},
	{ID_FORMAT_ALIGN_ADJUST, IDS_FORMAT_ALIGN_ADJUST, L"Navagation\\Nail.png"},
	{ID_FORMAT_UNDERLINE, IDS_FORMAT_UNDERLINE, L"Navagation\\Nail.png"},
	{ID_FORMAT_STRIKEOUT, IDS_FORMAT_STRIKEOUT, L"Navagation\\Nail.png"},
	{ID_FORMAT_SUPSCRIPT, IDS_FORMAT_SUPSCRIPT, L"Navagation\\Nail.png"},
	{ID_FORMAT_SUBSCRIPT, IDS_FORMAT_SUBSCRIPT, L"Navagation\\Nail.png"},
	{ID_FORMAT_CHARSPACE, IDS_FORMAT_CHARSPACE, L"Navagation\\Nail.png"},
	{ID_FORMAT_LINESPACE, IDS_FORMAT_LINESPACE, L"Navagation\\Nail.png"}
};
static float _gFontSize[] = { 5.f,5.5f,6.5f,7.5f,8.f,9.f,10.f,10.5f,11.f,12.f,14.f,16.f,18.f,20.f,22.f,24.f,26.f,28.f,36.f,48.f,72.f };

void CAmdEdt_EditFastToolPane::InitFonts()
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
					m_cmbFonts.SetCurSel(iItem);
				}
			}
		}
	}
}
void CAmdEdt_EditFastToolPane::InitFontSize()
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
		if (m_fFontSize == size) {
			m_cmbFontSize.SetCurSel(iItem);
		}
	}
}
void CAmdEdt_EditFastToolPane::SetBold(BOOL bBold)
{
	if (m_bBold == bBold) {
		return;
	}
	m_bBold = bBold;
	CAmdEdt_TitleBtn* pBtn = m_pFontBtnGroup->GetBtnByCmdID(ID_FORMAT_BOLD);
	if (pBtn) {
		pBtn->SetCheck(m_bBold);
	}
}
void CAmdEdt_EditFastToolPane::SetItalic(BOOL bItalic)
{
	if (m_bItalic == bItalic) {
		return;
	}
	m_bItalic = bItalic;
	CAmdEdt_TitleBtn* pBtn = m_pFontBtnGroup->GetBtnByCmdID(ID_FORMAT_ITALIC);
	if (pBtn) {
		pBtn->SetCheck(m_bItalic);
	}
}
void CAmdEdt_EditFastToolPane::SetTextColor(COLORREF clr)
{
	if (m_clrText == clr) {
		return;
	}
	m_clrText = clr;
	CAmdEdt_TitleBtn* pBtn = m_pFontBtnGroup->GetBtnByCmdID(ID_FORMAT_TEXTCOLOR);
	if (pBtn) {
		
		
	}
}
void CAmdEdt_EditFastToolPane::SetUnerline(BOOL bUnder)
{
	if (m_bUnderline == bUnder) {
		return;
	}
	m_bUnderline = bUnder;
	CAmdEdt_TitleBtn* pBtn = m_pParaBtnGroup->GetBtnByCmdID(ID_FORMAT_UNDERLINE);
	if (pBtn) {
		pBtn->SetCheck(m_bUnderline);
	}
}
void CAmdEdt_EditFastToolPane::SetStrikeout(BOOL bStrikeout)
{
	if (m_bStrikeout == bStrikeout) {
		return;
	}
	m_bStrikeout = bStrikeout;
	CAmdEdt_TitleBtn* pBtn = m_pParaBtnGroup->GetBtnByCmdID(ID_FORMAT_STRIKEOUT);
	if (pBtn) {
		pBtn->SetCheck(m_bStrikeout);
	}
}
void CAmdEdt_EditFastToolPane::SetFont(const CString& csFontName)
{

}

void CAmdEdt_EditFastToolPane::SetFontSize(float size)
{
	m_fFontSize = size;
	BOOL bSetTextOnly = TRUE;
	int nItems = m_cmbFontSize.GetCount();
	for (int i = 0; i < nItems; i++) {
		int data = m_cmbFontSize.GetItemData(i);
		float font_size = _gFontSize[data];
		if (font_size == m_fFontSize) {
			m_cmbFontSize.SetCurSel(i);
			bSetTextOnly = FALSE;
			break;
		}
	}
	if (bSetTextOnly) {
		CString cs;
		cs.Format(L"%.1f", size);
		int n = cs.GetLength();
		wchar_t c = cs.GetAt(n - 1);
		if (c == L'0') {
			int nSize = size;
			cs.Format(L"%d", nSize);
		}
		m_cmbFontSize.SetCurSel(-1);
		m_cmbFontSize.m_csTitle = cs;
		m_cmbFontSize.SetWindowText(cs);
	}
}

void CAmdEdt_EditFastToolPane::SetScript(int nScript)
{
	if (m_nScript == nScript) {
		return;
	}
	m_nScript = nScript;
	
	CAmdEdt_TitleBtn* pSupperBtn = m_pParaBtnGroup->GetBtnByCmdID(ID_FORMAT_SUPSCRIPT);
	if (pSupperBtn) {
		pSupperBtn->SetCheck(m_nScript == SCRIPT_SUPPER);
	}
	CAmdEdt_TitleBtn* pSubBtn = m_pParaBtnGroup->GetBtnByCmdID(ID_FORMAT_SUBSCRIPT);
	if (pSubBtn) {
		pSubBtn->SetCheck(m_nScript == SCRIPT_SUB);
	}
}
void CAmdEdt_EditFastToolPane::SetAlign(int nAlign)
{
	m_nAlign = nAlign;
	CAmdEdt_TitleBtn* pLeftBtn = m_pParaBtnGroup->GetBtnByCmdID(ID_FORMAT_ALIGN_LEFT);
	if (pLeftBtn) {
		pLeftBtn->SetCheck(m_nAlign == PARA_ALIGN_LEFT);
	}
	CAmdEdt_TitleBtn* pCenterBtn = m_pParaBtnGroup->GetBtnByCmdID(ID_FORMAT_ALIGN_CENTER);
	if (pCenterBtn) {
		pCenterBtn->SetCheck(m_nAlign == PARA_ALIGN_CENTER);
	}
	CAmdEdt_TitleBtn* pRightBtn = m_pParaBtnGroup->GetBtnByCmdID(ID_FORMAT_ALIGN_RIGHT);
	if (pRightBtn) {
		pRightBtn->SetCheck(m_nAlign == PARA_ALIGN_RIGHT);
	}
	CAmdEdt_TitleBtn* pAdjustBtn = m_pParaBtnGroup->GetBtnByCmdID(ID_FORMAT_ALIGN_ADJUST);
	if (pAdjustBtn) {
		CAmdEdt_TitleBtn* p3 = m_pParaBtnGroup->GetBtn(3);
		pAdjustBtn->SetCheck(m_nAlign == PARA_ALIGN_ADJUST);
	}
}
void CAmdEdt_EditFastToolPane::SetCharSpace(float space)
{
	m_fCharSpace = space;
}
void CAmdEdt_EditFastToolPane::SetLineSpace(float space)
{
	m_fLineSpace = space;
}
void CAmdEdt_EditFastToolPane::EnableBtn(UINT nCmdID, BOOL bEnable) {
	CAmdEdt_TitleBtn* pFontBtn = m_pFontBtnGroup->GetBtnByCmdID(nCmdID);
	if (pFontBtn) {
		pFontBtn->EnableButton(bEnable);
		return;
	}
	CAmdEdt_TitleBtn* pParaBtn = m_pParaBtnGroup->GetBtnByCmdID(nCmdID);
	if (pParaBtn) {
		pParaBtn->EnableButton(bEnable);
		return;
	}
}

















BEGIN_MESSAGE_MAP(CAmdEdt_EditFastToolPane, CWnd)
	ON_WM_CREATE()
	ON_WM_DESTROY()
	ON_WM_ERASEBKGND()
	ON_WM_PAINT()
	ON_WM_SIZE()
	ON_WM_LBUTTONUP()
	ON_WM_LBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_WM_RBUTTONDOWN()
	ON_WM_RBUTTONUP()
	
	
	ON_MESSAGE(WM_MOUSELEAVE, OnMouseLeave)
	ON_MESSAGE(WM_MOUSEHOVER, OnMouseHover)
	ON_WM_MOVE()
	ON_WM_MOVING()
	ON_WM_TIMER()


	ON_MESSAGE(UMSG_COMBO_SEL_CHANGE, &CAmdEdt_EditFastToolPane::OnUserMsgComboSelChange)

	ON_CBN_KILLFOCUS(ID_COMB_FONTSIZE, &CAmdEdt_EditFastToolPane::OnCbnKillfocusComboFontSize)



	ON_COMMAND(ID_FORMAT_FONTSIZEUP, &CAmdEdt_EditFastToolPane::OnFontSizeUp)
	ON_COMMAND(ID_FORMAT_FONTSIZEDOWN, &CAmdEdt_EditFastToolPane::OnFontSizeDown)
	ON_COMMAND(ID_FORMAT_BOLD, &CAmdEdt_EditFastToolPane::OnBold)
	ON_COMMAND(ID_FORMAT_ITALIC, &CAmdEdt_EditFastToolPane::OnItalic)
	ON_COMMAND(ID_FORMAT_TEXTCOLOR, &CAmdEdt_EditFastToolPane::OnColor)

	ON_COMMAND(ID_FORMAT_ALIGN_LEFT, &CAmdEdt_EditFastToolPane::OnAlignLeft)
	ON_COMMAND(ID_FORMAT_ALIGN_CENTER, &CAmdEdt_EditFastToolPane::OnAlignCenter)
	ON_COMMAND(ID_FORMAT_ALIGN_RIGHT, &CAmdEdt_EditFastToolPane::OnAlignRight)
	ON_COMMAND(ID_FORMAT_ALIGN_ADJUST, &CAmdEdt_EditFastToolPane::OnAlignAdjusty)
	ON_COMMAND(ID_FORMAT_UNDERLINE, &CAmdEdt_EditFastToolPane::OnUnderline)
	ON_COMMAND(ID_FORMAT_STRIKEOUT, &CAmdEdt_EditFastToolPane::OnStrikeout)
	ON_COMMAND(ID_FORMAT_SUPSCRIPT, &CAmdEdt_EditFastToolPane::OnSupperScript)
	ON_COMMAND(ID_FORMAT_SUBSCRIPT, &CAmdEdt_EditFastToolPane::OnSubScript)
	ON_COMMAND(ID_FORMAT_CHARSPACE, &CAmdEdt_EditFastToolPane::OnCharSpace)
	ON_COMMAND(ID_FORMAT_LINESPACE, &CAmdEdt_EditFastToolPane::OnLineSpace)


END_MESSAGE_MAP()























int CAmdEdt_EditFastToolPane::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	
	if (!m_cmbFonts.Create(WS_CHILD | WS_VISIBLE | WS_VSCROLL | CBS_DROPDOWNLIST | CBS_OWNERDRAWVARIABLE | CBS_HASSTRINGS,
		CRect(0, 0, 0, 0), this, ID_COMB_FONTNAME)) {
		return -1;
	}
	m_cmbFonts.SetDroppedWidth(300);
	m_cmbFonts.SetHooks();
	m_cmbFonts.ShowWindow(SW_SHOW);
	if (!m_cmbFontSize.Create(WS_CHILD | WS_VISIBLE | WS_VSCROLL | CBS_DROPDOWNLIST | CBS_OWNERDRAWVARIABLE | CBS_HASSTRINGS,
		CRect(0, 0, 0, 0), this, ID_COMB_FONTSIZE)) {
		return -1;
	}
	m_cmbFontSize.SetHooks();
	m_cmbFontSize.ShowWindow(SW_SHOW);


	CWnd* pCmdTarget = this;
	
































	return 0;
}
void CAmdEdt_EditFastToolPane::OnDestroy()
{

	if (m_pBackGround) {
		m_pBackGround->DeleteObject();
		delete m_pBackGround;
		m_pBackGround = NULL;
	}
	CWnd::OnDestroy();
}
void CAmdEdt_EditFastToolPane::GetCurSel(int& iFont, int& iFontSize)
{
	iFont = m_cmbFonts.GetCurSel();
	iFontSize = m_cmbFontSize.GetCurSel();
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
void CAmdEdt_EditFastToolPane::UpdateUI(IPDF_Font* pFont, float font_size, int align,
	BOOL bItalic, BOOL bBold, BOOL bUnderline, BOOL bStrikeout, int nScript,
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
			if (pszFontName) {
				if (pFont->IsEmbbedded()) {
					int nPos = csFontName.Find(L'+');
					if (nPos >= 0) {
						csFontName = csFontName.Right(csFontName.GetLength() - nPos - 1);
					}
				}
			}
			else {

			}
			m_cmbFonts.SetCurSel(-1);
			m_cmbFonts.m_csTitle = csFontName;
			m_cmbFonts.SetWindowText(csFontName);
			
			
		}
		else {
			int nItems = m_cmbFonts.GetCount();
			for (int i = 0; i < nItems; i++) {
				long n = m_cmbFonts.GetItemData(i);
				if (n == iFont) {
					m_cmbFonts.SetCurSel(i);
				
					break;
				}
			}
			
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
	
}
void CAmdEdt_EditFastToolPane::SetBlend(int nBlend, BOOL bReDraw)
{
	if (m_nBlendAplah == nBlend) {
		return;
	}

	m_nBlendAplah = nBlend;
	m_cmbFonts.SetBackGroundBmp(m_pBackGround, m_nBlendAplah);
	m_cmbFontSize.SetBackGroundBmp(m_pBackGround, m_nBlendAplah);
	if (bReDraw) {
		this->Invalidate();
	}
}
void CAmdEdt_EditFastToolPane::OnPaint()
{
	CPaintDC dc(this);
	dc.SetBkMode(TRANSPARENT);
	CRect rcClient;
	this->GetClientRect(rcClient);
	
	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(&dc, rcClient.Width(), rcClient.Height());
	memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);

	
	
	memDC.FillSolidRect(rcClient.left, rcClient.top, rcClient.Width(), rcClient.Height(), RGB(255, 255, 255));
	
	CPen pen;
	pen.CreatePen(PS_SOLID, 1, RGB(182, 182, 182));
	CPen* pOldPen = memDC.SelectObject(&pen);
	CRect rcBorder = rcClient;
	

	memDC.MoveTo(rcBorder.left, rcBorder.bottom - 1);
	memDC.LineTo(rcBorder.right - 1, rcBorder.bottom - 1);
	memDC.LineTo(rcBorder.right - 1, rcBorder.top);
	memDC.LineTo(rcBorder.left, rcBorder.top);
	memDC.LineTo(rcBorder.left, rcBorder.bottom - 1);

	memDC.MoveTo(m_rcTitleBar.left, m_rcTitleBar.bottom - 1);
	memDC.LineTo(m_rcTitleBar.right - 1, m_rcTitleBar.bottom - 1);

	memDC.SelectObject(pOldPen);
	pen.DeleteObject();

	
	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);

	





























	memBmp.DeleteObject();
	memDC.DeleteDC();
}
void CAmdEdt_EditFastToolPane::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);
	if (cx == 0 || cy == 0)
		return;
	CRect rcClient;
	this->GetClientRect(&rcClient);
	
	if (m_pBackGround) {
		m_pBackGround->DeleteObject();
		delete m_pBackGround;
	}
	m_pBackGround = new CBitmap;
	CWnd* pParent = this->GetParent();
	if (pParent) {
		CRect rcClient;
		this->GetClientRect(&rcClient);
		CDC bkDC;
		CDC* pDC = GetDC();
		bkDC.CreateCompatibleDC(pDC);
		m_pBackGround->CreateCompatibleBitmap(pDC, rcClient.Width(), rcClient.Height());
		bkDC.SelectObject(m_pBackGround);
		bkDC.SetBkMode(TRANSPARENT);
		ReleaseDC(pDC);

		CRect rcWnd;
		this->GetWindowRect(&rcWnd);
		pParent->ScreenToClient(&rcWnd);
		CDC* pParentDC = pParent->GetDC();
		bkDC.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), pParentDC, rcWnd.left, rcWnd.top, SRCCOPY);
		pParent->ReleaseDC(pParentDC);
		bkDC.DeleteDC();
	}
	m_cmbFonts.SetBackGroundBmp(m_pBackGround, m_nBlendAplah);
	m_cmbFontSize.SetBackGroundBmp(m_pBackGround, m_nBlendAplah);




	CRect rcCmb;
	m_cmbFonts.GetWindowRect(&rcCmb);
	rcClient.left += 4;
	int nCmbHeight = rcCmb.Height();
	if (nCmbHeight < 32) {
		nCmbHeight = 32;
	}
	
	CRect rcFontComb = rcClient;
	rcFontComb.bottom = rcFontComb.top + nCmbHeight;
	rcFontComb.right = rcFontComb.left + 32 * 4;
	
	CRect rcSizeComb = rcClient;
	
	rcSizeComb.left = rcFontComb.right + 1;
	rcSizeComb.bottom = rcSizeComb.top + nCmbHeight;
	rcSizeComb.right = rcSizeComb.left + 32 * 2;

	CRect rc = rcFontComb;
	rc.top += 4;
	rc.bottom += 550;
	m_cmbFonts.MoveWindow(&rc);
	rc = rcSizeComb;
	rc.top += 4;
	rc.bottom += 550;
	m_cmbFontSize.MoveWindow(&rc);

	if (m_pFontBtnGroup) {
		CPoint pt(rcSizeComb.right + 3, rcSizeComb.top);
		m_pFontBtnGroup->SetStartPos(pt, TRUE);
	}

	if (m_pParaBtnGroup) {
		CPoint pt(rcClient.left-3, rcFontComb.bottom + 4);
		m_pParaBtnGroup->SetStartPos(pt, TRUE);
	}
	
	
}
BOOL CAmdEdt_EditFastToolPane::OnEraseBkgnd(CDC* pDC) {
	return TRUE;

}
void CAmdEdt_EditFastToolPane::OnLButtonDown(UINT nFlags, CPoint point)
{







	CAmdEdt_TitleBtn* pBtn = HitTestBtns(point);
	if (pBtn) {
		if (pBtn == m_pCurSelBtn) {
			return;
		}
		pBtn->LButtonDown(point);
		
		return;
	}
	CWnd::OnLButtonDown(nFlags, point);
}
void CAmdEdt_EditFastToolPane::OnLButtonUp(UINT nFlags, CPoint point)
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

	CWnd::OnLButtonUp(nFlags, point);
}
void CAmdEdt_EditFastToolPane::OnMouseMove(UINT nFlags, CPoint point)
{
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
	CAmdEdt_TitleBtn* pBtn = HitTestBtns(point);
	if (pBtn != m_pCurMouseOverBtn) {
		
		if (m_pCurMouseOverBtn) {
			m_pCurMouseOverBtn->MouseLeave();
			m_pCurMouseOverBtn = NULL;
		}
		if (pBtn) {
			m_pCurMouseOverBtn = pBtn;
			m_pCurMouseOverBtn->MouseHover();
			
		}
		else {
			if (m_pCurMouseOverBtn) {
				m_pCurMouseOverBtn->MouseLeave();
				m_pCurMouseOverBtn = NULL;
			}
		}
		
	}
	CWnd::OnMouseMove(nFlags, point);
}
void CAmdEdt_EditFastToolPane::OnRButtonDown(UINT nFlags, CPoint point)
{
	CWnd::OnRButtonDown(nFlags, point);
}
void CAmdEdt_EditFastToolPane::OnRButtonUp(UINT nFlags, CPoint point)
{
	CWnd::OnRButtonUp(nFlags, point);
}
LRESULT CAmdEdt_EditFastToolPane::OnMouseLeave(WPARAM wParam, LPARAM lParam)
{
	m_uStatus &= (~CBS_OVER);
	m_uStatus &= (~CBS_TRACKING);
	if (m_pCurMouseOverBtn)
	{
		m_pCurMouseOverBtn->MouseLeave();
		m_pCurMouseOverBtn = NULL;
	}
	return 0;
}
LRESULT CAmdEdt_EditFastToolPane::OnMouseHover(WPARAM wParam, LPARAM lParam)
{

	CWnd::OnMouseLeave();
	return 0;
}

CAmdEdt_TitleBtn* CAmdEdt_EditFastToolPane::HitTestBtns(const CPoint& point)
{
	CAmdEdt_ToolBtnGroup* groups[] = { m_pFontBtnGroup, m_pParaBtnGroup };
	for (int i = 0; i < 2; i++) {
		CAmdEdt_ToolBtnGroup* pGroup = groups[i];
		if (pGroup->IsPointInGroup(point)) {
			int nBtns = pGroup->GetBtnCount();
			for (int i = 0; i < nBtns; i++) {
				CAmdEdt_TitleBtn* pBtn = pGroup->GetBtn(i);
				if (pBtn->PtInButton(point)) {
					return pBtn;
				}
			}
		}
	}
	return NULL;
}

void CAmdEdt_EditFastToolPane::SetCmdTargetWnd(CWnd* pWnd)
{
	m_pCmdTargetWnd = pWnd;
	CAmdEdt_ToolBtnGroup* groups[] = { m_pFontBtnGroup, m_pParaBtnGroup };
	for (int i = 0; i < 2; i++) {
		CAmdEdt_ToolBtnGroup* pGroup = groups[i];
		int nBtns = pGroup->GetBtnCount();
		for (int i = 0; i < nBtns; i++) {
			CAmdEdt_TitleBtn* pBtn = pGroup->GetBtn(i);
			pBtn->SetCmdTargetWnd(pWnd);
		}
	}
}

void CAmdEdt_EditFastToolPane::SetBtnCheck(BOOL bCheck, int iBtn)
{
	CAmdEdt_ToolBtnGroup* groups[] = { m_pFontBtnGroup, m_pParaBtnGroup };
	for (int i = 0; i < 2; i++) {
		CAmdEdt_ToolBtnGroup* pGroup = groups[i];
		if (pGroup) {
			m_pCurSelBtn = NULL;
			int nBtns = pGroup->GetBtnCount();
			for (int i = 0; i < nBtns; i++) {
				CAmdEdt_TitleBtn* pBtn = pGroup->GetBtn(i);
				if (i == iBtn) {
					pBtn->SetCheck(bCheck);
					m_pCurSelBtn = pBtn;
					
				}
				else {
					if (bCheck && pBtn->IsCheck()) {
						pBtn->SetCheck(FALSE);
					}
				}
			}
		}
	}
}
void CAmdEdt_EditFastToolPane::SetBtnStartPos(const CPoint& point) {
	CAmdEdt_ToolBtnGroup* groups[2] = { m_pFontBtnGroup, m_pParaBtnGroup };
	for (int i = 0; i < 2; i++) {
		CAmdEdt_ToolBtnGroup* pGroup = groups[i];
		if (pGroup) {
			pGroup->SetStartPos(point, FALSE);
		}
	}
	
}

void CAmdEdt_EditFastToolPane::Show(BOOL bShow)
{
	this->ShowWindow(bShow ? SW_SHOW : SW_HIDE);
}

void CAmdEdt_EditFastToolPane::CalculateLayout(CRect& rect) {


}


void CAmdEdt_EditFastToolPane::OnMove(int x, int y)
{
	

	


}


void CAmdEdt_EditFastToolPane::OnMoving(UINT fwSide, LPRECT pRect)
{
	

	


}


void CAmdEdt_EditFastToolPane::OnTimer(UINT_PTR nIDEvent)
{
	











	CWnd::OnTimer(nIDEvent);
}



















LRESULT CAmdEdt_EditFastToolPane::OnUserMsgComboSelChange(WPARAM wParam, LPARAM lParam) {
	int ctrlID = (int)wParam;
	
	if (ctrlID == ID_COMB_FONTNAME) {
		int iSel = m_cmbFonts.GetCurSel();
		theApp.OnFontChanged(iSel);
	}
	else if (ctrlID == ID_COMB_FONTSIZE) {
		int iSel = m_cmbFontSize.GetCurSel();
		m_fFontSize = m_cmbFontSize.GetItemData(iSel);
		theApp.OnFontSizeChanged(m_fFontSize);
	}
	m_bAutoHide = FALSE;
	return 0;
}
void CAmdEdt_EditFastToolPane::OnCbnKillfocusComboFontSize()
{
	CComboBox* pCmbFont = (CComboBox*)GetDlgItem(ID_COMB_FONTSIZE);
	if (pCmbFont) {
		CString csSize;
		pCmbFont->GetWindowText(csSize);
		m_fFontSize = _wtof((LPCWSTR)csSize);
		theApp.OnFontSizeChanged(m_fFontSize);
	}
}
void CAmdEdt_EditFastToolPane::OnFontSizeUp()
{

	int nSizes = sizeof(_gFontSize) / sizeof(float);
	for (int i = 0; i < nSizes; i++) {
		if (m_fFontSize == _gFontSize[i]) {
			if (i+1 < nSizes) {
				m_fFontSize = _gFontSize[i + 1];
				break;
			}
		}
		else if (_gFontSize[i] > m_fFontSize) {
			m_fFontSize = _gFontSize[i];
			break;
		}
	}
	theApp.OnFontSizeChanged(m_fFontSize);
}
void CAmdEdt_EditFastToolPane::OnFontSizeDown()
{

	int nSizes = sizeof(_gFontSize) / sizeof(float);
	for (int i = 0; i < nSizes; i++) {
		if (m_fFontSize = _gFontSize[i]) {
			if (i - 1 >= 0) {
				m_fFontSize = _gFontSize[i - 1];
				break;
			}
		}
		else if (m_fFontSize < _gFontSize[i]) {
			m_fFontSize = _gFontSize[i];
			break;
		}
	}
	theApp.OnFontSizeChanged(m_fFontSize);
}
void CAmdEdt_EditFastToolPane::OnBold()
{
	CAmdEdt_TitleBtn* pBtn = m_pFontBtnGroup->GetBtnByCmdID(ID_FORMAT_BOLD);
	if (pBtn) {
		m_bBold = pBtn->IsCheck();
	}
	theApp.OnBoldChanged(m_bBold);
}
void CAmdEdt_EditFastToolPane::OnItalic(){
	CAmdEdt_TitleBtn* pBtn = m_pFontBtnGroup->GetBtnByCmdID(ID_FORMAT_ITALIC);
	if (pBtn) {
		m_bItalic = pBtn->IsCheck();
	}
	theApp.OnItalicChanged(m_bItalic);
}
void CAmdEdt_EditFastToolPane::OnUnderline(){
	CAmdEdt_TitleBtn* pBtn = m_pParaBtnGroup->GetBtnByCmdID(ID_FORMAT_UNDERLINE);
	if (pBtn) {
		m_bUnderline = pBtn->IsCheck();
	}
	theApp.OnUnderlineChanged(m_bUnderline);
}
void CAmdEdt_EditFastToolPane::OnStrikeout(){
	CAmdEdt_TitleBtn* pBtn = m_pParaBtnGroup->GetBtnByCmdID(ID_FORMAT_STRIKEOUT);
	if (pBtn) {
		m_bStrikeout = pBtn->IsCheck();
	}
	theApp.OnStrikeoutChanged(m_bStrikeout);
}
void CAmdEdt_EditFastToolPane::OnColor()
{
}
void CAmdEdt_EditFastToolPane::OnAlignLeft()
{
	m_nAlign = PARA_ALIGN_LEFT;
	theApp.OnAlignChanged(m_nAlign);
}
void CAmdEdt_EditFastToolPane::OnAlignCenter(){
	m_nAlign = PARA_ALIGN_CENTER;
	theApp.OnAlignChanged(m_nAlign);
}
void CAmdEdt_EditFastToolPane::OnAlignRight(){
	m_nAlign = PARA_ALIGN_RIGHT;
	theApp.OnAlignChanged(m_nAlign);
}
void CAmdEdt_EditFastToolPane::OnAlignAdjusty(){
	m_nAlign = PARA_ALIGN_ADJUST;
	theApp.OnAlignChanged(m_nAlign);
}
void CAmdEdt_EditFastToolPane::OnSupperScript()
{
	m_nScript = m_nScript == 1 ? 0 : 1;
	SetScript(m_nScript);
	theApp.OnScriptChanged(m_nScript);

}
void CAmdEdt_EditFastToolPane::OnSubScript()
{
	m_nScript = m_nScript == 2 ? 0 : 2;
	SetScript(m_nScript);
	theApp.OnScriptChanged(m_nScript);
}
void CAmdEdt_EditFastToolPane::OnCharSpace(){}
void CAmdEdt_EditFastToolPane::OnLineSpace(){}




