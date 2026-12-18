


#include "pch.h"
#include "arkopdf/Errors.h"
#include "AmindPDF.h"
#include "AmdEdtLoginDlg.h"
#include "ExternalModule/json/include/json/json.h"
#include "afxdialogex.h"
#include "Amd_Language.h"
#include "Utilities.h"

#include "dlg_widgets.h"
#include "AmdEdt_NeedLogoutDlg.h"

#include "ui_style.h"
#include "MainFrm.h"
#include "SkinMgr/SkinMgr.h"
#include "VeriyCodeDlg.h"


CAmdEdt_LoginButton::CAmdEdt_LoginButton()
{
	m_uStatus = 0;
	m_uIconID = 0;
	m_iIconPgae = 0;
	m_uCartonID = 0;
	
	
	
	m_clrBg = Color(255, 255, 255);
	m_clrBorderNormal = Color(0, 0, 0, 0);
	m_clrBorderOver = Color(0, 0, 0, 0);
	m_clrBorderDisable = Color(0, 0, 0, 0);
	m_clrNormal = Color(255, 255, 255);
	m_clrOver = Color(255, 255, 255);
	m_clrTextNormal = Color(255, 255, 255);
	m_clrTextOver = Color(255, 255, 255);
	m_clrDisable = 0;
	m_clrTextDisable = 0;
	m_nAngle = 0;
	m_bLoading = FALSE;
	m_pTextFont = NULL;
}
CAmdEdt_LoginButton::~CAmdEdt_LoginButton()
{

}
BEGIN_MESSAGE_MAP(CAmdEdt_LoginButton, CButton)
	ON_WM_MOUSEMOVE()
	ON_WM_TIMER()
	ON_MESSAGE(WM_MOUSELEAVE, OnMouseLeave)
	ON_MESSAGE(WM_MOUSEHOVER, OnMouseHover)
END_MESSAGE_MAP()
static IPDF_DIBitmap* _LoadPDF(UINT resID, int w, int h, int iPage, float nAngle) {

	
	HRSRC hRes = FindResource(AfxGetInstanceHandle(),
		MAKEINTRESOURCE(resID), 
		_T("PDF")); 
	IPDF_DIBitmap* pBmp = NULL;
	if (hRes != nullptr)
	{
		HGLOBAL hGlobal = LoadResource(AfxGetInstanceHandle(), hRes);
		if (hGlobal != nullptr)
		{
			
			LPVOID pData = LockResource(hGlobal);
			DWORD dwSize = SizeofResource(AfxGetInstanceHandle(), hRes);

			
			IPDF_Document* pDoc = PDSDK_NewDocument();
			int n = pDoc->Open((void*)pData, dwSize);
			if (n != 0) {
				PDSDK_ReleaseDocument(pDoc);
				return NULL;
			}

			int nPages = pDoc->GetPageCount();
			IPDF_Page* pPage = pDoc->GetPage(iPage);
			pPage->ParseContent();
			int nObjs = pPage->CountPageObjects();
			for (int i = 0; i < nObjs; i++) {
				IPDF_PageObject* pObj = pPage->GetPageObject(i);
				IPDF_ImageObject* pImgObj = pObj->GetImageObject();
				if (pImgObj) {
					pObj->Rotate((float)nAngle);
				}
			}
			IPDF_Matrix* pCTM = PDSDK_NewMatrix();
			pPage->GetDisplayMatrix(pCTM, 0, 0, w, h, 0);
			pBmp = PDSDK_NewDIBitmap(DIB_ARGB, w, h);
			pBmp->Clear(COLOR_ARGB_MAKE(0, 255, 255, 255));
			IPDF_RenderContext* pRender = PDSDK_NewRenderContext();
			pRender->Create(pPage, pCTM);
			RENDER_OPTION opt;
			opt.m_BackColor = COLOR_ARGB_MAKE(0, 255, 255, 255);
			opt.m_ForeColor = COLOR_ARGB_MAKE(0, 0, 0, 0);
			opt.m_ColorMode = PDSDK_RENDER_COLOR_NORMAL;
			opt.m_Flags = PDSDK_RENDER_CLEARTYPE;
			pRender->Render(pBmp, pCTM, &opt);
			pCTM->Release();
			pRender->Release();
			pPage->Release();

			pDoc->Close();
			PDSDK_ReleaseDocument(pDoc);

			
			UnlockResource(hGlobal);
		}
	}
	return pBmp;
}
static void _RenderPDF(CDC* pDC, const CRect& rcArea, UINT uID, int iPage, int nAngle, int width, int height) {
	IPDF_DIBitmap* pBmp = _LoadPDF(uID, rcArea.Width(), rcArea.Height(),iPage, nAngle);
	if (pBmp) {
		IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
		pWinDC->Attach(pDC->GetSafeHdc());
		pWinDC->SetDIBits(pBmp, rcArea.left, rcArea.top);
		pWinDC->Release();
	}
	

}
void CAmdEdt_LoginButton::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct)
{
	if (NULL == lpDrawItemStruct->hDC)
		return;
	
	CRect rect = lpDrawItemStruct->rcItem;
	CDC *pDC = CDC::FromHandle(lpDrawItemStruct->hDC);


	CDC memDC;
	memDC.CreateCompatibleDC(pDC);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(pDC, rect.Width(), rect.Height());
	CBitmap* pOldBmp = memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);

	Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	CSkinMgr::FilleRect(g, rect, m_clrBg);
	
	
	
	UINT state = lpDrawItemStruct->itemState;
	if (state & ODS_FOCUS){
		m_uStatus |= (CBS_FOCUS | CBS_SELECTED);
	}
	else
	{
		m_uStatus &= ~(CBS_FOCUS | CBS_SELECTED);
	}
	if (state & ODS_SELECTED || state & ODS_DEFAULT)
	{
		m_uStatus |= CBS_FOCUS;
	}

	BOOL bEnable = IsWindowEnabled();
	
	BOOL bOver = FALSE;
	if (bEnable)
	{
		if (m_uStatus & CBS_OVER) {
			bOver = TRUE;
		}
	}
	Color clrBoder = bEnable ? (bOver ? m_clrBorderOver : m_clrBorderNormal) : m_clrBorderDisable; 
	Color clrFill = bEnable ? (bOver ? m_clrOver : m_clrNormal) : m_clrDisable;
	CSkinMgr::DrawRoundRect(g, rect, 8, 1, clrBoder, TRUE, clrFill);
	

	CString strContent;
	GetWindowText(strContent);

	RectF rcText;
	rcText.X = rect.left;
	rcText.Y = rect.top;
	rcText.Width = rect.Width();
	rcText.Height = rect.Height();
	Color clrText=(bEnable ? (bOver ? m_clrTextOver : m_clrTextNormal) : m_clrTextDisable);
	CSkinMgr::DrawText(g, strContent, rcText, TRUE, FALSE, TRUE, clrText, CSkinMgr::Get()->m_csFontMain, CSkinMgr::Get()->m_fDlgBtnOKFontSize, FontStyleRegular);

	if (m_uIconID > 0) {
		int w, h = 0;
		CSkinMgr::MeasureText(g, strContent, CSkinMgr::Get()->m_csFontMain, CSkinMgr::Get()->m_fDlgBtnOKFontSize, FontStyleRegular, w, h);
		CRect rc = lpDrawItemStruct->rcItem;
		rc.left = (rc.Width() - w) / 2 - 26;
		rc.right = rc.left + 24;
		rc.top = (rc.Height() - 24) / 2;
		rc.bottom = rc.top + 24;
		_RenderPDF(&memDC, rc, m_uIconID, m_iIconPgae, 0, rc.Width(), rc.Height());
	}
	if (m_bLoading) {
		int w, h = 0;
		CSkinMgr::MeasureText(g, strContent, CSkinMgr::Get()->m_csFontMain, CSkinMgr::Get()->m_fDlgBtnOKFontSize, FontStyleRegular, w, h);
		CRect rc = lpDrawItemStruct->rcItem;
		rc.left = (rc.Width() - w) / 2 - 32;
		rc.right = rc.left + 24;
		rc.top = (rc.Height() - 24) / 2;
		rc.bottom = rc.top + 24;
		_RenderPDF(&memDC, rc, m_uCartonID, 0, -m_nAngle, rc.Width(), rc.Height());
	}
	pDC->BitBlt(0, 0, rect.Width(), rect.Height(), &memDC, 0, 0, SRCCOPY);

	
	if (pOldBmp) {
		memDC.SelectObject(pOldBmp);
	}
	memBmp.DeleteObject();
	memDC.DeleteDC();
}
BOOL CAmdEdt_LoginButton::PreTranslateMessage(MSG* pMsg)
{
	if (WM_KEYDOWN == pMsg->message
		&& this == GetFocus()
		&& pMsg->hwnd == GetSafeHwnd()
		&& VK_RETURN == pMsg->wParam)
	{
		SendMessage(BM_CLICK, 0, 0);

		return TRUE;
	}

	return CButton::PreTranslateMessage(pMsg);
}
void CAmdEdt_LoginButton::PreSubclassWindow()
{
	CButton::PreSubclassWindow();
	ModifyStyle(0, BS_OWNERDRAW);
}
void CAmdEdt_LoginButton::OnMouseMove(UINT nFlags, CPoint point)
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
LRESULT CAmdEdt_LoginButton::OnMouseLeave(WPARAM wParam, LPARAM lParam)
{
	m_uStatus &= (~CBS_OVER);
	m_uStatus &= (~CBS_TRACKING);
	InvalidateRect(NULL, FALSE);
	return 0;
}
LRESULT CAmdEdt_LoginButton::OnMouseHover(WPARAM wParam, LPARAM lParam)
{
	m_uStatus |= CBS_OVER;
	InvalidateRect(NULL);
	return 0;
}
static Color _LoginTextOn(Color bg)
{
	
	
	const int lum = (299 * bg.GetR() + 587 * bg.GetG() + 114 * bg.GetB()) / 1000;
	return lum >= 150 ? Color(255, 32, 33, 36) : Color(255, 255, 255);
}

static Color _LoginTextWithAlpha(Color c, BYTE a)
{
	return Color(a, c.GetR(), c.GetG(), c.GetB());
}

void CAmdEdt_LoginButton::SetPrimaryColors(Color clrAccent, Color clrHover, Color clrBg)
{
	
	
	const Color clrDisabled = CSkinMgr::MixColor(clrAccent, Color(255, 32, 33, 36), 0.35f);
	SetBgClr(clrBg);
	SetColors(clrAccent, clrHover, clrDisabled);
	SetBorderColors(clrAccent, clrHover, clrDisabled);
	SetTextColors(_LoginTextOn(clrAccent), _LoginTextOn(clrHover),
	              _LoginTextWithAlpha(_LoginTextOn(clrDisabled), 210));
}

void CAmdEdt_LoginButton::StartPlayCarton(int nMilSecons)
{
	m_bLoading = TRUE;
	SetTimer(1, nMilSecons, NULL);
}
void CAmdEdt_LoginButton::StopPlayCarton()
{
	m_bLoading = FALSE;
	KillTimer(1);
	Invalidate();
}
void CAmdEdt_LoginButton::OnTimer(UINT_PTR nIDEvent) {
	m_nAngle += 40;
	m_nAngle %= 360;
	
	this->Invalidate();
}




CAmdEdt_LoginEdit::CAmdEdt_LoginEdit()
{
	m_nTipID = IDS_LOGIN_EDIT_TIP;
	m_bFixedLight = FALSE;   
}
CAmdEdt_LoginEdit::~CAmdEdt_LoginEdit()
{

}
BEGIN_MESSAGE_MAP(CAmdEdt_LoginEdit, CEdit)

	ON_WM_NCPAINT()
	ON_WM_PAINT()
	ON_WM_ERASEBKGND()
	ON_WM_CTLCOLOR_REFLECT()
	ON_WM_CHAR()
	ON_WM_KEYDOWN()
	ON_WM_KILLFOCUS()
	ON_WM_DROPFILES()


END_MESSAGE_MAP()

void CAmdEdt_LoginEdit::OnDropFiles(HDROP hDrop)
{
    
    CWnd* pParent = GetParent();
    if (pParent != NULL && ::IsWindow(pParent->GetSafeHwnd()))
        pParent->SendMessage(WM_DROPFILES, (WPARAM)hDrop, 0);
    else
        ::DragFinish(hDrop);
}

void CAmdEdt_LoginEdit::OnNcPaint() {

	if (m_bUseCustom) {
		
		
		
		return;
	}

	CRect rect, rc;
	CWindowDC dc(this);
	CDC MemDC;

	CRect rcWindow;
	GetWindowRect(&rcWindow);
	rcWindow.OffsetRect(-rcWindow.left, -rcWindow.top);

	CRect rcClient;
	GetClientRect(&rcClient);

	
	rcClient.OffsetRect(-GetSystemMetrics(SM_CXEDGE), -GetSystemMetrics(SM_CYEDGE));
	dc.ExcludeClipRect(rcClient.left, rcClient.top,
		rcClient.right, rcClient.bottom);
	MemDC.CreateCompatibleDC(&dc);

	CBitmap bmp;
	bmp.CreateCompatibleBitmap(&dc, rcWindow.Width(), rcWindow.Height());
	CBitmap* pOldBmp = MemDC.SelectObject(&bmp);
	MemDC.SetBkMode(TRANSPARENT);


	Gdiplus::Graphics g(MemDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	pWinDC->Attach(MemDC.GetSafeHdc());
	CSkinMgr* pSkinMgr = CSkinMgr::Get();

	RectF destRect;
	SolidBrush br_bg(Color(255,255,255));
	destRect.X = 0;
	destRect.Y = 0;
	destRect.Width = rcWindow.Width();
	destRect.Height = rcWindow.Height();
	g.FillRectangle(&br_bg, destRect);

	

	pWinDC->Release();
	












	
}





static void _CaretToEnd(CEdit* pEdit)
{
	if (pEdit == NULL || pEdit->GetSafeHwnd() == NULL)
		return;
	
	pEdit->SetFocus();
	const int n = pEdit->GetWindowTextLength();
	pEdit->SetSel(n, n);
	pEdit->SendMessage(EM_SCROLLCARET, 0, 0);
	pEdit->ShowCaret();
}

static void _NotifyEditChanged(CEdit* pEdit)
{
	if (pEdit == NULL || pEdit->GetSafeHwnd() == NULL)
		return;
	CWnd* pParent = pEdit->GetParent();
	if (pParent != NULL && pParent->GetSafeHwnd() != NULL) {
		pParent->SendMessage(WM_COMMAND,
		                     MAKEWPARAM(pEdit->GetDlgCtrlID(), EN_CHANGE),
		                     (LPARAM)pEdit->GetSafeHwnd());
	}
}



static BOOL _PasteClipboardText(CEdit* pEdit)
{
	if (pEdit == NULL)
		return FALSE;
	if (!::OpenClipboard(NULL))
		return FALSE;
	BOOL bOk = FALSE;
	if (::IsClipboardFormatAvailable(CF_UNICODETEXT)) {
		HANDLE h = ::GetClipboardData(CF_UNICODETEXT);
		if (h != NULL) {
			const wchar_t* p = (const wchar_t*)::GlobalLock(h);
			if (p != NULL) {
				const int n = lstrlenW(p);
				if (n > 0) {
					const int nBefore = pEdit->GetWindowTextLength();
					pEdit->ReplaceSel(p, TRUE);
					int nAfter = pEdit->GetWindowTextLength();
					if (nAfter == nBefore) {
						
						pEdit->SetWindowText(p);
						nAfter = pEdit->GetWindowTextLength();
					}
					bOk = (nAfter != nBefore);
					_NotifyEditChanged(pEdit);
					_CaretToEnd(pEdit);
				}
				::GlobalUnlock(h);
			}
		}
	}
	if (!bOk && ::IsClipboardFormatAvailable(CF_TEXT)) {
		HANDLE h = ::GetClipboardData(CF_TEXT);
		if (h != NULL) {
			const char* p = (const char*)::GlobalLock(h);
			if (p != NULL) {
				const int n = (int)strlen(p);
				if (n > 0) {
					CStringW ws(CA2W(p, CP_ACP));
					pEdit->ReplaceSel(ws, TRUE);
					bOk = TRUE;
				}
				::GlobalUnlock(h);
				if (bOk) {
					_NotifyEditChanged(pEdit);
					_CaretToEnd(pEdit);
				}
			}
		}
	}
	::CloseClipboard();
	return bOk;
}

void CAmdEdt_LoginEdit::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	if (::GetKeyState(VK_CONTROL) & 0x8000) {
		switch (nChar) {
		case 'C': SendMessage(WM_COPY);  return;
		case 'V': {
			
			
			if (::IsClipboardFormatAvailable(CF_HDROP))
				return;
			const int nBefore = GetWindowTextLength();
			SendMessage(WM_PASTE);
			const int nAfter = GetWindowTextLength();
			if (nAfter == nBefore)
				_PasteClipboardText(this);
			else {
				_NotifyEditChanged(this);
				_CaretToEnd(this);
			}
			return;
		}
		case 'X': SendMessage(WM_CUT);   return;
		case 'A': SetSel(0, -1);         return;
		default: break;
		}
	}
	CEdit::OnKeyDown(nChar, nRepCnt, nFlags);
}

void CAmdEdt_LoginEdit::OnChar(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	CEdit::OnChar(nChar, nRepCnt, nFlags);
	if (nChar == VK_BACK || nChar == VK_DELETE) {
		CString csTitle;
		GetWindowText(csTitle);
		csTitle.Trim();
		if (csTitle.IsEmpty()) {
			OnNcPaint();
		}
		
	}
	this->Invalidate();
}
BOOL CAmdEdt_LoginEdit::PreTranslateMessage(MSG* pMsg)
{
	
	
	if (pMsg->message == WM_KEYDOWN && (::GetKeyState(VK_CONTROL) & 0x8000)) {
		switch (pMsg->wParam) {
		case 'C': SendMessage(WM_COPY);  return TRUE;
		case 'V': {
			
			
			if (::IsClipboardFormatAvailable(CF_HDROP))
				return FALSE;
			const int nBefore = GetWindowTextLength();
			SendMessage(WM_PASTE);
			const int nAfter = GetWindowTextLength();
			if (nAfter == nBefore)
				_PasteClipboardText(this);
			else {
				_NotifyEditChanged(this);
				_CaretToEnd(this);
			}
			return TRUE;
		}
		case 'X': SendMessage(WM_CUT);   return TRUE;
		case 'A': SetSel(0, -1);         return TRUE;
		default: break;
		}
	}
	if ((pMsg->message == WM_CHAR) && (pMsg->wParam == VK_RETURN)) {
		return TRUE;
	}
	return CEdit::PreTranslateMessage(pMsg);
}
void CAmdEdt_LoginEdit::OnKillFocus(CWnd* pNewWnd)
{
	CEdit::OnKillFocus(pNewWnd);
	OnNcPaint();
}
void CAmdEdt_LoginEdit::OnSetFocus(CWnd* pOldWnd)
{
	CEdit::OnSetFocus(pOldWnd);
	CString csTitle;
	GetWindowText(csTitle);
	csTitle.Trim();
	if (0 == csTitle.Compare(m_csTip)) {
		SetSel(0);
	}
	OnNcPaint();
}
HBRUSH CAmdEdt_LoginEdit::CtlColor(CDC* pDC, UINT nCtlColor)
{
	if (m_bUseCustom) {
		
		
		pDC->SetBkColor(m_clrCustomBg);
		pDC->SetBkMode(OPAQUE);
		pDC->SetTextColor(m_clrCustomText);
		if (!m_brCustom.GetSafeHandle())
			m_brCustom.CreateSolidBrush(m_clrCustomBg);
		return (HBRUSH)m_brCustom.GetSafeHandle();
	}

	const BOOL bFixed = m_bFixedLight;
	pDC->SetBkColor(bFixed ? Color(255,255,255).ToCOLORREF()
	                            : CSkinMgr::Get()->m_clrDlgEditBg.ToCOLORREF());
	pDC->SetBkMode(TRANSPARENT);					
	pDC->SetTextColor(bFixed ? Color(255,36,36,36).ToCOLORREF()
	                          : CSkinMgr::Get()->m_clrText36.ToCOLORREF());			
													
	return bFixed ? (HBRUSH)::GetStockObject(WHITE_BRUSH)
	              : CSkinMgr::Get()->GetDlgFieldBrush();	
}
BOOL CAmdEdt_LoginEdit::OnEraseBkgnd(CDC* pDC)
{
	if (m_bUseCustom) {
		CRect rc;
		GetClientRect(&rc);
		pDC->FillSolidRect(&rc, m_clrCustomBg);
	}
	return TRUE;
}
void CAmdEdt_LoginEdit::OnPaint()
{
	if (m_csTip.IsEmpty()) {
		m_csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", m_nTipID);
	}

	if (m_bUseCustom) {
		CString csCustom;
		GetWindowText(csCustom);
		csCustom.Trim();
		if (!csCustom.IsEmpty()) {
			CEdit::OnPaint();
			return;
		}

		CRect rcCustom;
		GetClientRect(&rcCustom);
		CPaintDC dcCustom(this);
		dcCustom.FillSolidRect(&rcCustom, m_clrCustomBg);
		dcCustom.SetTextColor(m_clrCustomTip);
		dcCustom.SelectObject(GetFont());
		CRect rcText = rcCustom;
		rcText.left += 2;
		dcCustom.DrawText(m_csTip, rcText, DT_LEFT | DT_SINGLELINE);
		return;
	}

	CString csTitle;
	GetWindowText(csTitle);
	csTitle.Trim();
	if (csTitle.IsEmpty()) {
		csTitle = m_csTip;
	}
	CRect rcClient;
	this->GetClientRect(rcClient);
	CFont* pFont = this->GetFont();
	if (0 == csTitle.Compare(m_csTip)) {
		CPaintDC dc(this);
		dc.SetTextColor(m_bFixedLight ? Color(255,129,129,129).ToCOLORREF()
		                              : CSkinMgr::Get()->m_clrText129.ToCOLORREF());
		
		dc.SelectObject(pFont);
		dc.FillSolidRect(rcClient, m_bFixedLight ? Color(255,255,255).ToCOLORREF()
		                                  : CSkinMgr::Get()->m_clrDlgEditBg.ToCOLORREF());
		CRect rc = rcClient;
		rc.left += 2;
		dc.DrawText(csTitle, rc, DT_LEFT | DT_SINGLELINE);
	}
	else {
		CEdit::OnPaint();
	}
	

}



IMPLEMENT_DYNAMIC(AmdEdtLoginDlg, CDialogEx)

AmdEdtLoginDlg::AmdEdtLoginDlg(CWnd* pParent )
	: CDialogEx(IDD_LOGIN, pParent)
{
	m_hBgBrush = NULL;
	m_bClickCloseBtn = FALSE;
	m_bHoverCloseBtn = FALSE;
	m_pBmpBg = NULL;
	m_pChildVCodeDlg = NULL;
	m_pChildPwdDlg = NULL;
	m_pChildBindingDlg = NULL;
	m_bInEmailEdt = FALSE;
	m_bEmailValidate = TRUE;
	m_pLogoBmp = NULL;

	m_pAuthTask = NULL;
	m_bAuthBusy = FALSE;
	m_nAuthEpoch = 0;
}

AmdEdtLoginDlg::~AmdEdtLoginDlg()
{
	
}

void AmdEdtLoginDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_EDIT_ACCOUNT, m_edtEmail);

	DDX_Control(pDX, IDC_BUTTON_NEXT, m_btnNext);
	DDX_Control(pDX, IDC_BTN_GOOGLE, m_btnSignGoogle);

	DDX_Control(pDX, IDC_STATIC_ACCEPT_TIP2, m_stcPrincy);
}


BEGIN_MESSAGE_MAP(AmdEdtLoginDlg, CDialogEx)
	ON_MESSAGE(WM_AMD_THEME_CHANGED, &AmdEdtLoginDlg::OnThemeChanged)
	ON_WM_CTLCOLOR()
	ON_WM_PAINT()
	ON_WM_ERASEBKGND()
	ON_WM_DESTROY()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_BN_CLICKED(IDOK, &AmdEdtLoginDlg::OnBnClickedOk)

	ON_BN_CLICKED(IDC_BUTTON_FORGETPWD, &AmdEdtLoginDlg::OnBnClickedButtonForgetPwd)
	ON_BN_CLICKED(IDC_BUTTON_USEKEY, &AmdEdtLoginDlg::OnBnClickedButtonUseKey)
	ON_EN_CHANGE(IDC_EDIT_ACCOUNT, OnEditChange_Email)
	ON_EN_CHANGE(IDC_EDIT_PASSWORD, OnEditChange_Pwd)
	
	ON_BN_CLICKED(IDC_BUTTON_NEXT, &AmdEdtLoginDlg::OnBnClickedButtonNext)
	ON_MESSAGE(WM_APP_AUTH_DONE, &AmdEdtLoginDlg::OnAuthDone)
END_MESSAGE_MAP()





















void AmdEdtLoginDlg::OnBnClickedOk()
{
	CDialogEx::OnOK();
}


BOOL AmdEdtLoginDlg::OnInitDialog()
{
	theApp.EnableWindowRoundedCorners(GetSafeHwnd(), DWMWCP_ROUND_A);

	CDialogEx::OnInitDialog();
	
	m_edtEmail.SetFixedLight(TRUE);
	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));
	if (m_csTip.IsEmpty()) {
		m_csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_LOGIN_EDIT_TIP);
	}
	
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	
	{
		CSkinMgr* pSkin = CSkinMgr::Get();
		m_btnNext.SetPrimaryColors(pSkin->m_clrAccent, pSkin->m_clrAccentHover,
		                           Color(255, 255, 255));
	}
	{
		m_btnSignGoogle.SetBgClr(Color(255,255,255));
		m_btnSignGoogle.SetColors(Color(255,255,255), Color(255,255,255),
			Color(255,255,255));

		Color clrBorder = Color(255,217,217,217);
		Color clrBorderHov = Color(255,148,148,148);
		m_btnSignGoogle.SetBorderColors(clrBorder,
			clrBorderHov, clrBorder);

		m_btnSignGoogle.SetTextColors(Color(255,36,36,36), 
			Color(255,36,36,36), Color(255,36,36,36));
		m_btnSignGoogle.SetIconID(IDR_PDF_LOGIN_ICONS, ICON_LOGINDLG_GOGGLEICON);
	}
	m_btnNext.EnableWindow(FALSE);
	m_edtEmail.SetTipID(IDS_LOGIN_EDIT_TIP);

	
	m_btnNext.SetCartonImg(IDR_PDF_LODAING_MIN);

	m_stcPrincy.SetColors(Color(255,255,255).ToCOLORREF(), Color(255,255,255).ToCOLORREF(), Color(255,255,255).ToCOLORREF());
	m_stcPrincy.SetTextColors(Color(255,129,129,129).ToCOLORREF(), Color(255,0x43,0x5B,0xFD).ToCOLORREF(), Color(255,129,129,129).ToCOLORREF());
	
	CString csAnd = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_WXLOGIN_LICENSEANDAGREE);
	m_stcPrincy.SetSep(csAnd);


	if (!m_csEmail.IsEmpty()) {
		SetDlgItemText(IDC_EDIT_ACCOUNT, m_csEmail);
		SetDlgItemText(IDC_EDIT_PASSWORD, L"");
		CEdit* pEdit = (CEdit*)GetDlgItem(IDC_EDIT_PASSWORD);
		pEdit->SetFocus();
		pEdit->SetSel(0, -1);
	}
	else {
		CString csToken;
		BOOL bKey = FALSE;
		BOOL bWeixin = FALSE;
		if (theApp.GetStoreUserInfo(bKey, bWeixin, m_csEmail, m_csPwd, csToken)) {
			SetDlgItemText(IDC_EDIT_ACCOUNT, m_csEmail);
		
			GetDlgItem(IDC_BUTTON_NEXT)->SetFocus();
			m_btnNext.EnableWindow(TRUE);
		}
		else {
			CEdit* pEdit = (CEdit*)GetDlgItem(IDC_EDIT_ACCOUNT);
			pEdit->SetFocus();
			pEdit->SetSel(0, 1);
		}
		
	}
	
	UINT stcs[] = { IDC_STATIC_LOGO, IDC_STATIC_TITLE, IDC_STATIC_EMAIL, IDC_STATIC_NEWACCOUT_TIP,
		IDC_STATIC_ACCEPT_TIP1,
	IDC_STATIC_ACCEPT_TIP2};
	for (int i = 0; i < sizeof(stcs) / sizeof(UINT); i++) {
		GetDlgItem(stcs[i])->ShowWindow(SW_HIDE);
	}
	
	GetDlgItem(IDC_STATIC_VCODEAREA)->ShowWindow(SW_HIDE);

	CRect rcDlg;
	GetClientRect(&rcDlg);
	m_pBmpBg = pSkinMgr->LoadPDFPage(IDR_PDF_LOGIN_ICONS, ICON_LOGINDLG_BG, rcDlg.Width(), rcDlg.Height());

	CRect rcLogo;
	GetDlgItem(IDC_STATIC_LOGO)->GetWindowRect(&rcLogo);
	ScreenToClient(&rcLogo);
	m_pLogoBmp = pSkinMgr->LoadPDFPage(IDR_PDF_LOGIN_ICONS, ICON_LOGINDLG_LOGO, rcLogo.Width(), rcLogo.Height());
	return FALSE;  
				  
}

void AmdEdtLoginDlg::OnPaint()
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
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CSkinMgr::FilleRect(g, rcClient, Color(255,255,255));

	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	pWinDC->Attach(memDC.GetSafeHdc());
	
	if (m_pBmpBg) {
		pWinDC->SetDIBits(m_pBmpBg, 0, 0);
	}
	
	if (m_pLogoBmp) {
		CRect rc;
		GetDlgItem(IDC_STATIC_LOGO)->GetWindowRect(&rc);
		ScreenToClient(&rc);
		pWinDC->SetDIBits(m_pLogoBmp, rc.left, rc.top);
	}
	
	
	{
		int nMargin = 16;
		int nBtnSize = 24;
		m_rcCloseBtn = CRect(rcClient.right - nMargin - nBtnSize, rcClient.top, rcClient.right - nMargin, rcClient.top + nBtnSize);

		int dy = 12;
		if (dy > 0) {
			m_rcCloseBtn.OffsetRect(0, dy);
		}

		
		CRect rcInner = m_rcCloseBtn;
		rcInner.DeflateRect(6, 6);
		Point pt1, pt2, pt3, pt4;
		pt1.X = rcInner.left; pt1.Y = rcInner.top;
		pt2.X = rcInner.right; pt2.Y = rcInner.bottom;
		pt3.X = rcInner.left; pt3.Y = rcInner.bottom;
		pt4.X = rcInner.right; pt4.Y = rcInner.top;

		Pen p2(m_bHoverCloseBtn ? Color(255, 88, 88, 88) : Color(255, 188, 188, 188), 2);
		g.DrawLine(&p2, pt1, pt2);
		g.DrawLine(&p2, pt3, pt4);
	}
	
	{
		CRect rcArea;
		GetDlgItem(IDC_STATIC_VCODEAREA)->GetWindowRect(&rcArea);
		ScreenToClient(&rcArea);
		








		
		
		int r = 12;
		Gdiplus::RectF rcShadow;
		rcShadow.X = rcArea.left - 4;
		rcShadow.Y = rcArea.top - 4;
		rcShadow.Width = rcArea.Width() + 8;
		rcShadow.Height = rcArea.Height() + 8;
		Gdiplus::GraphicsPath pathShadow;
		pathShadow.AddArc((INT)rcShadow.X, (INT)rcShadow.Y, (INT)r, (INT)r, (REAL)180.f, (REAL)90.f);
		pathShadow.AddArc((INT)(rcShadow.X + rcShadow.Width - r - 1), (INT)(rcShadow.Y), r, r, 270, 90); 
		pathShadow.AddArc((INT)(rcShadow.X + rcShadow.Width - r - 1), (INT)(rcShadow.Y + rcShadow.Height - r - 1), r, r, 0, 90); 
		pathShadow.AddArc((INT)rcShadow.X, (INT)(rcShadow.Y + rcShadow.Height - r - 1), r, r, 90, 90); 
		pathShadow.CloseFigure(); 
	
		Gdiplus::Rect rcSh((REAL)rcShadow.X, (REAL)rcShadow.Y, (REAL)rcShadow.Width, (REAL)rcShadow.Height);
		Gdiplus::Color clrDlgBg = Color(255,255,255);
		Gdiplus::Color clrShadowFrom(60, clrDlgBg.GetR(), clrDlgBg.GetG(), clrDlgBg.GetB());
		Gdiplus::Color clrShadowTo(255, clrDlgBg.GetR(), clrDlgBg.GetG(), clrDlgBg.GetB());
		Gdiplus::LinearGradientBrush brushShadow(rcSh, clrShadowFrom, clrShadowTo,
			LinearGradientModeHorizontal
		);
		g.FillPath(&brushShadow, &pathShadow); 
		





		
		Gdiplus::Color clrPanel(Color(255,255,255).GetA() ? 205 : 205,
			Color(255,255,255).GetR(), Color(255,255,255).GetG(), Color(255,255,255).GetB());
		CSkinMgr::DrawRoundRect(g, rcArea, r, 1, clrPanel, TRUE, clrPanel);
	}
	
	
	UINT stcs[] = { IDC_STATIC_TITLE, IDC_STATIC_EMAIL, IDC_STATIC_NEWACCOUT_TIP,
		IDC_STATIC_ACCEPT_TIP1,
	IDC_STATIC_ACCEPT_TIP2 };
	for (int i = 0; i < sizeof(stcs) / sizeof(UINT); i++) {
		CRect rc;
		GetDlgItem(stcs[i])->GetWindowRect(&rc);
		ScreenToClient(&rc);
		BOOL bBold = FALSE;
		Color clr = Color(255,61,61,61);
		float font_size = 14 * 0.75f;
		if (stcs[i] == IDC_STATIC_TITLE) {
			font_size = 20 * 0.75f;
			bBold = TRUE;
			clr = Color(255,36,36,36);
		}
		else if (IDC_STATIC_EMAIL != stcs[i]) {
			font_size = 12 * 0.75f;
			clr = Color(255,129,129,129);
		}
		BOOL bHCenter = stcs[i] == IDC_STATIC_TITLE;
		CString cs;
		GetDlgItemText(stcs[i], cs);
		if (stcs[i] == IDC_STATIC_TITLE) {
			int w = 0, h = 0;
			CSkinMgr::MeasureText(g, cs, pSkinMgr->m_csFontMain, font_size, FontStyleBold, w, h);
			if (w > rc.Width()) {
				int dx = (w - rc.Width()) / 2;
				rc.InflateRect(dx, 0);
			}
		}
		
		RectF rf; rf.X = rc.left; rf.Width = rc.Width(); rf.Y = rc.top; rf.Height = rc.Height();
		if (IDC_STATIC_ACCEPT_TIP2 != stcs[i]) {
			CSkinMgr::DrawText(g, cs, rf, bHCenter, TRUE, FALSE,
				clr, pSkinMgr->m_csFontMain, font_size, bBold ? FontStyleBold : FontStyleRegular);
		}
		else {
			int w = 0, h = 0;
			CSkinMgr::MeasureText(g, cs, pSkinMgr->m_csFontMain, font_size, FontStyleRegular, w, h);
			if (w > rc.Width()) {
				int dx = (w - rc.Width()) / 2;
				rc.InflateRect(dx, 0);
			}
			CString csSep = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_WXLOGIN_LICENSEANDAGREE);
			int nSep = cs.Find(csSep, 0);
			if (nSep > 0) {
				CString csAgr = cs.Left(nSep);
				CString csLicens = cs.Right(cs.GetLength() - (nSep+ csSep.GetLength()) - 1);
				int wAgr = 0; int hAgr = 0;
				CSkinMgr::MeasureText(g, csAgr, pSkinMgr->m_csFontMain, font_size, FontStyleRegular, wAgr, hAgr);

				Color clr2 = Color(255,0x43,0x5B,0xFD);
				CSkinMgr::DrawText(g, csAgr, rf, bHCenter, TRUE, FALSE,
					clr2, pSkinMgr->m_csFontMain, font_size, FontStyleRegular);
				rf.X += wAgr;
				m_rcAgreement = rc;
				m_rcAgreement.right = rc.left + wAgr + 2;


				csSep += L" ";
				int wSep = 0; int hSep = 0;
				CSkinMgr::MeasureText(g, csSep, pSkinMgr->m_csFontMain, font_size, FontStyleRegular, wSep, hSep);

				CSkinMgr::DrawText(g, csSep, rf, bHCenter, TRUE, FALSE,
					clr, pSkinMgr->m_csFontMain, font_size, FontStyleRegular);
				rf.X += wSep;

				CSkinMgr::DrawText(g, csLicens, rf, bHCenter, TRUE, FALSE,
					clr2, pSkinMgr->m_csFontMain, font_size, FontStyleRegular);
				m_rcLicense = rc;
				m_rcLicense.left = rf.X;
			}
			
		}
	}
	

	
	CRect rcEdit;
	m_edtEmail.GetWindowRect(&rcEdit);
	ScreenToClient(&rcEdit);
	rcEdit.InflateRect(2, 4);
	
	m_rcEmailEdt = rcEdit;
	if (m_bEmailValidate) {
		Color clr = m_bInEmailEdt ? Color(255,148,64,255) : Color(255,217,217,217);
		CSkinMgr::DrawRoundRect(g, rcEdit, 6, 1,
			clr, TRUE, Color(255,255,255));
	}
	else {
		
		CSkinMgr::DrawRoundRect(g, rcEdit, 6, 1,
			Color(255,255,98,98), TRUE, Color(255,255,240,240));

		CString csTip = L"your.email@example.com";
		rcEdit.DeflateRect(2, 2);
		rcEdit.left += 8;
		RectF rf; rf.X = rcEdit.left; rf.Width = rcEdit.Width(); rf.Y = rcEdit.top; rf.Height = rcEdit.Height();
		Color clr = Color(255,129,129,129);
		CSkinMgr::DrawText(g, csTip, rf, FALSE, TRUE, TRUE,
			clr, pSkinMgr->m_csFontMain, 12*0.75f, FontStyleBold);
	}

	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);

	pWinDC->Release();
	memBmp.DeleteObject();
	memDC.DeleteDC();
}
HBRUSH AmdEdtLoginDlg::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
{
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CRect rcClient;
	pWnd->GetClientRect(rcClient);
	if (nCtlColor == CTLCOLOR_STATIC) {
		pDC->FillSolidRect(rcClient, Color(255,255,255).ToCOLORREF());
	}
	else if (nCtlColor == CTLCOLOR_EDIT) {
		pDC->SetTextColor(Color(255,91,91,91).ToCOLORREF());
		return (HBRUSH)::GetStockObject(WHITE_BRUSH);

	}
	if (NULL == m_hBgBrush) {
		m_hBgBrush = ::CreateSolidBrush(Color(255,255,255).ToCOLORREF());
	}
	return m_hBgBrush;
}
BOOL AmdEdtLoginDlg::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;
}
void AmdEdtLoginDlg::OnDestroy()
{
	
	
	
	
	AbandonAuthTask();

	
	
	if (m_pChildVCodeDlg) {
		if (::IsWindow(m_pChildVCodeDlg->GetSafeHwnd())) {
			m_pChildVCodeDlg->DestroyWindow();
		}
		delete m_pChildVCodeDlg;
		m_pChildVCodeDlg = NULL;
	}
	if (m_pChildPwdDlg) {
		if (::IsWindow(m_pChildPwdDlg->GetSafeHwnd())) {
			m_pChildPwdDlg->DestroyWindow();
		}
		delete m_pChildPwdDlg;
		m_pChildPwdDlg = NULL;
	}
	if (m_pChildBindingDlg) {
		if (::IsWindow(m_pChildBindingDlg->GetSafeHwnd())) {
			m_pChildBindingDlg->DestroyWindow();
		}
		delete m_pChildBindingDlg;
		m_pChildBindingDlg = NULL;
	}

	CDialogEx::OnDestroy();
	
	::DeleteObject(m_hBgBrush);

	if (m_pBmpBg) {
		m_pBmpBg->Release();
		m_pBmpBg = NULL;
	}
	if (m_pLogoBmp) {
		m_pLogoBmp->Release();
		m_pLogoBmp = NULL;
	}
}

void AmdEdtLoginDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
	m_bClickCloseBtn = m_rcCloseBtn.PtInRect(point);


	if (m_rcAgreement.PtInRect(point)) {
		ShellExecute(
			NULL,                
			_T("open"),          
			CAmdEdt_LanguageMgr::BuildSiteUrl(_T("/terms")),              
			NULL,                
			NULL,                
			SW_SHOWNORMAL         
		);

		return;
	}

	if (m_rcLicense.PtInRect(point)) {
		ShellExecute(
			NULL,                
			_T("open"),          
			CAmdEdt_LanguageMgr::BuildSiteUrl(_T("/privacy")),              
			NULL,                
			NULL,                
			SW_SHOWNORMAL         
		);
		return;
	}

	if (!m_bEmailValidate && m_rcEmailEdt.PtInRect(point)) {
		m_bEmailValidate = TRUE;
		m_edtEmail.ShowWindow(SW_SHOW);
		m_edtEmail.SetFocus();
		
		InvalidateRect(m_rcEmailEdt);
	}
	CDialogEx::OnLButtonDown(nFlags, point);
}
void AmdEdtLoginDlg::OnLButtonUp(UINT nFlags, CPoint point)
{
	CDialogEx::OnLButtonUp(nFlags, point);
	if (m_bClickCloseBtn && m_rcCloseBtn.PtInRect(point)) {
		SendMessage(WM_SYSCOMMAND, SC_CLOSE, 0);
		return;
	}

	
}
void AmdEdtLoginDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	if (!m_bHoverCloseBtn) {
		if (m_rcCloseBtn.PtInRect(point)) {
			m_bHoverCloseBtn = TRUE;
			InvalidateRect(&m_rcCloseBtn);
		}
	}
	else {
		if (!m_rcCloseBtn.PtInRect(point)) {
			m_bHoverCloseBtn = FALSE;
			InvalidateRect(&m_rcCloseBtn);
		}
	}
	BOOL b = m_bInEmailEdt;
	m_bInEmailEdt = m_rcEmailEdt.PtInRect(point);
	if (b != m_bInEmailEdt && m_bEmailValidate) {
		InvalidateRect(&m_rcEmailEdt);
	}

	if (m_rcAgreement.PtInRect(point) || m_rcLicense.PtInRect(point)) {
		::SetCursor(::LoadCursor(NULL, IDC_HAND));
	}
	else {
		::SetCursor(::LoadCursor(NULL, IDC_ARROW));
	}

	CDialogEx::OnMouseMove(nFlags, point);
}
LRESULT AmdEdtLoginDlg::DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam)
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

BOOL AmdEdtLoginDlg::PreTranslateMessage(MSG* pMsg)
{
	if (pMsg->message == WM_LBUTTONDOWN
		&& pMsg->message != WM_LBUTTONUP) {
		CPoint pt;
		GetCursorPos(&pt);
		CPoint ptClient = pt;
		ScreenToClient(&ptClient);
		CRect rcTitleBar;
		GetClientRect(&rcTitleBar);
		rcTitleBar.bottom = rcTitleBar.top + 40;

		if (rcTitleBar.PtInRect(ptClient)&&!m_rcCloseBtn.PtInRect(ptClient)) {
			PostMessage(WM_NCLBUTTONDOWN, HTCAPTION, MAKELPARAM(pt.x, pt.y));
		}

	}
	if (WM_SYSKEYDOWN == pMsg->message && pMsg->wParam == VK_MENU) {
		return TRUE;
	}
	
	if (pMsg->message == WM_KEYDOWN){
		if (pMsg->wParam == VK_RETURN) {
			OnBnClickedButtonNext();
			return TRUE;
		}
			
	}
	
	return CDialogEx::PreTranslateMessage(pMsg);
}

static BOOL _CheckEmail(const CString& csEmail)
{
	
	int nMailLen = csEmail.GetLength();
	int nAt = csEmail.Find(L'@');
	int nRevAt = csEmail.ReverseFind(L'@');

	if (-1 == nAt || 0 == nAt || nMailLen - 1 == nRevAt || nAt != nRevAt)
		return FALSE;

	CString sID = csEmail.Left(nAt);
	int nIDLength = sID.GetLength();

	if (nIDLength < 2 || nIDLength>30)
		return FALSE;

	for (int i1 = 0; i1 != nIDLength; ++i1) {
		wchar_t c = sID[i1];
		if ((0 == i1 || nIDLength - 1 == i1) &&
			(L'.' == c || L'-' == c || L'_' == c))
			return FALSE;

		if (0 != i1) {
			wchar_t cPrev = sID[i1 - 1];
			if ((L'.' == c || L'-' == c || L'_' == c) &&
				(L'.' == cPrev || L'-' == cPrev || L'_' == cPrev))
				return FALSE;
		}

		if (!(c >= L'a'&&c <= L'z' || c >= L'A'&&c <= L'Z' || c >= L'0'&&c <= L'9' ||
			L'.' == c || L'-' == c || L'_' == c))
			return FALSE;
	}

	CString sDomain = csEmail.Right(nMailLen - nAt - 1);
	int nDomainLength = sDomain.GetLength();
	if (nDomainLength > 255 || nDomainLength < 3)
		return FALSE;

	int nDot = sDomain.Find(L'.');
	int nRevDot = sDomain.ReverseFind(L'.');
	if (-1 == nDot || 0 == nDot || nDomainLength - 1 == nRevDot)
		return FALSE;

	CStringArray sArrTitles;
	for (int i2 = nDomainLength - 2; i2 != 0; --i2) {
		if (L'.' == sDomain[i2]) {
			sArrTitles.Add(sDomain.Right(sDomain.GetLength() - 1 - i2));
			sDomain = sDomain.Left(i2);
			if (L'.' == sDomain[i2 - 1])
				return FALSE;
		}
	}
	sArrTitles.Add(sDomain);

	for (int i3 = 0; i3 != sArrTitles.GetSize(); ++i3) {
		CString sTitle = sArrTitles[i3];
		int nTitleLength = sTitle.GetLength();
		if (nTitleLength > 63 || nTitleLength < 1)
			return FALSE;

		for (int j1 = 0; j1 != nTitleLength; ++j1) {
			wchar_t c = sTitle[j1];
			if ((0 == j1 || nTitleLength - 1 == j1) && L'-' == c)
				return FALSE;

			if (0 != j1) {
				wchar_t cPrev = sTitle[j1 - 1];
				if (L'-' == c && L'-' == cPrev)
					return FALSE;
			}

			if (!(c >= L'a'&&c <= L'z' || c >= L'0'&&c <= L'9' || L'-' == c))
				return FALSE;
		}
	}
	return TRUE;
}
static BOOL _CheckAccountFormat(const CString& cs) {
	int nLen = cs.GetLength();
	BOOL bAllNumber = TRUE;
	for (int i = 0; i < nLen; i++) {
		if (cs[i] < L'0'|| cs[i] > L'9') {
			bAllNumber = FALSE;
			break;
		}
	}
	if (bAllNumber) {
		if (nLen == 11 && cs[0] == L'1') {
			return TRUE;
		}
	}
	if (_CheckEmail(cs)) {
		return TRUE;
	}
	return FALSE;
}
static BOOL _IsPhone(const CString& cs)
{
	int nLen = cs.GetLength();
	if (nLen == 11) {
		if (cs[0] == L'1') {
			for (int i = 1; i < nLen; i++) {
				if (cs[i]<L'0' || cs[i]>L'9') {
					return FALSE;
				}
			}
			return TRUE;
		}

	}
	return FALSE;
}
void AmdEdtLoginDlg::OnBnClickedButtonNext()
{
	
	if (m_bAuthBusy) {
		return;
	}

	CString csAccount;
	m_edtEmail.GetWindowText(csAccount);
	csAccount.Trim();
	if (!_CheckAccountFormat(csAccount)) {
		
		m_bEmailValidate = FALSE;
		m_edtEmail.ShowWindow(SW_HIDE);
		m_btnNext.EnableWindow(FALSE);
		InvalidateRect(m_rcEmailEdt);
		return;
	}

	
	if (!_CheckEmail(csAccount)) {
		m_bEmailValidate = FALSE;
		m_edtEmail.ShowWindow(SW_HIDE);
		m_btnNext.EnableWindow(FALSE);
		InvalidateRect(m_rcEmailEdt);
		return;
	}

	m_btnNext.StartPlayCarton(300);
	m_btnNext.EnableWindow(FALSE);
	m_edtEmail.EnableWindow(FALSE);

	
	
	
	
	
	
	if (!StartRequestCode(csAccount, NULL)) {
		m_btnNext.StopPlayCarton();
		m_btnNext.EnableWindow(TRUE);
		m_edtEmail.EnableWindow(TRUE);
	}
}
void AmdEdtLoginDlg::OnBnClickedButtonCreateaccount()
{
	
	theApp.DoBuyNow();
	
}
void AmdEdtLoginDlg::OnEditChange_Email()
{
	CString csTitle;
	m_edtEmail.GetWindowText(csTitle);
	csTitle.Trim();
	if (csTitle.IsEmpty()) {
		csTitle = m_csTip;
	}

	m_btnNext.EnableWindow(0 != csTitle.Compare(m_csTip));
}
void AmdEdtLoginDlg::OnEditChange_Pwd()
{
	OnEditChange_Email();
}
void AmdEdtLoginDlg::OnBnClickedButtonForgetPwd()
{
	CDialogEx::EndDialog(IDC_BUTTON_FORGETPWD);
	CAmdEdtForgetPwdDlg dlg;
	dlg.DoModal();



}
void AmdEdtLoginDlg::OnBnClickedButtonUseKey()
{
	CDialogEx::EndDialog(IDC_BUTTON_USEKEY);

}

void AmdEdtLoginDlg::ShowLoginArea(int showmode)
{
	GetDlgItem(IDC_EDIT_ACCOUNT)->ShowWindow(showmode);
	GetDlgItem(IDC_BTN_GOOGLE)->ShowWindow(showmode);
	GetDlgItem(IDC_BUTTON_NEXT)->ShowWindow(showmode);



}
void AmdEdtLoginDlg::OnVCodeBack()
{
	
	AbandonAuthTask();

	if (m_pChildVCodeDlg) {
		if (::IsWindow(m_pChildVCodeDlg->GetSafeHwnd())) {
			m_pChildVCodeDlg->DestroyWindow();
		}
		delete m_pChildVCodeDlg;
		m_pChildVCodeDlg = NULL;
	}

	
	ShowLoginArea(SW_SHOW);
}
void AmdEdtLoginDlg::OnPwdBack()
{
	AbandonAuthTask();

	if (m_pChildPwdDlg) {
		if (::IsWindow(m_pChildPwdDlg->GetSafeHwnd())) {
			m_pChildPwdDlg->DestroyWindow();
		}
		delete m_pChildPwdDlg;
		m_pChildPwdDlg = NULL;
	}
	ShowLoginArea(SW_SHOW);
}
void AmdEdtLoginDlg::GotoPwdUI()
{
	CString csAccount;
	m_edtEmail.GetWindowText(csAccount);
	if (csAccount.IsEmpty()) {
		csAccount = m_csEmail;   
	}
	if (NULL == m_pChildPwdDlg) {
		CRect rcChild;
		GetDlgItem(IDC_STATIC_VCODEAREA)->GetWindowRect(rcChild);
		ScreenToClient(rcChild);
		m_pChildPwdDlg = new CAccountPwdDlg(this);
		m_pChildPwdDlg->m_pHost = this;
		m_pChildPwdDlg->m_csAccount = csAccount;
		m_pChildPwdDlg->Create(IDD_ACCOUNTPWD, this);
		m_pChildPwdDlg->MoveWindow(rcChild);

	}
	m_pChildPwdDlg->ShowWindow(SW_SHOW);
	if (m_pChildVCodeDlg) {
		m_pChildVCodeDlg->ShowWindow(SW_HIDE);
	
	
	
	}
}
void AmdEdtLoginDlg::GotoVCode()
{
	CString csAccount;
	m_edtEmail.GetWindowText(csAccount);
	if (csAccount.IsEmpty()) {
		csAccount = m_csEmail;
	}

	if (NULL == m_pChildVCodeDlg) {
		ShowVCodeUI(csAccount);
	}
	else {
		m_pChildVCodeDlg->ShowWindow(SW_SHOW);
	}

	
	
	
	StartRequestCode(csAccount, m_pChildVCodeDlg);

	if (m_pChildPwdDlg) {
		m_pChildPwdDlg->ShowWindow(SW_HIDE);
	
	
	
	}
}
void AmdEdtLoginDlg::OnLoginSucess()
{
	EndDialog(IDOK);
	
























}
void AmdEdtLoginDlg::OnLoginSucess_Pwd()
{
	EndDialog(IDOK);
	







}
void AmdEdtLoginDlg::OnLoginFail()
{
	
	
	const CApiError& err = theApp.GetLicenseMgr()->GetLastApiError();
	if (err.nHttpStatus != 0 || !err.strCode.IsEmpty()) {
		MessageBox(LoadErrText(err));
		return;
	}
	int nErr = theApp.GetLicenseMgr()->GetErrCode();
	PromptLoginErro(nErr);
}
void AmdEdtLoginDlg::OnBindPhoneSuccess() {
	OnLoginSucess();
}
void AmdEdtLoginDlg::PromptLoginErro(int nErr)
{
	UINT uID = 0;
	switch (nErr)
	{
	case 1:
		uID = IDS_ACCOUNT_ERR_PWD;
		break;
	case 2:
		uID = IDS_ACCOUNT_ERR_ACCOUNTNOTUSE;
		break;
	case 3:
		uID = IDS_ACCOUNT_ERR_VERIFYCODE;
		break;
	case 4:
		uID = IDS_ACCOUNT_ERR_VCODEEXPIRED;
		break;
	case 5:
		uID = IDS_ACCOUNT_ERR_VCODEUPON;
		break;
	case 9:
		uID = IDS_ACCOUNT_ERR_LOGINMETHOD;
		break;
	default:
		break;
	}
	CString csErr = CAmdEdt_LanguageMgr::LoadString("AmindPDF", uID);
	MessageBox(csErr);
}













namespace {


UINT AFX_CDECL _AmdAuthWorker(LPVOID pParam)
{
	
	CAmdAuthJob* pJob = (CAmdAuthJob*)pParam;

	CAmdAuthResult* pRes = new CAmdAuthResult;
	pRes->nOp             = pJob->nOp;
	pRes->bOk             = FALSE;
	pRes->bCreatedAccount = FALSE;
	pRes->bCodeDead       = FALSE;
	pRes->bTransport      = FALSE;
	pRes->nHttpStatus     = 0;
	pRes->strEmail        = pJob->strEmail;
	pRes->strSecret       = pJob->strSecret;

	CAmdEdt_LicenseMgr* pMgr = theApp.GetLicenseMgr();
	if (pMgr != NULL) {
		CApiError err;
		switch (pJob->nOp) {
		case kAmdAuthRequestCode:
			pRes->bOk = pMgr->RequestCodeEx(pJob->strEmail, &err);
			break;
		case kAmdAuthVerifyCode:
			pRes->bOk = pMgr->Login_VCodeEx(pJob->strEmail, pJob->strSecret,
			                                &err, &pRes->bCreatedAccount);
			break;
		case kAmdAuthLoginPwd:
			pRes->bOk = pMgr->Login_PwdEx(pJob->strEmail, pJob->strSecret, &err);
			break;
		}
		if (!pRes->bOk) {
			pRes->strCode     = err.strCode;
			pRes->strDetail   = err.strDetail;
			pRes->nHttpStatus = err.nHttpStatus;
			pRes->bTransport  = err.IsTransport();
			pRes->bCodeDead   = err.IsCodeDead();
		}
	}

	
	pJob->pTask->PostResult(pRes);
	pJob->pTask->Release();
	delete pJob;
	return 0;
}

} 

void AmdEdtLoginDlg::AbandonAuthTask()
{
	if (m_pAuthTask != NULL) {
		m_pAuthTask->Abandon();
		m_pAuthTask->Release();
		m_pAuthTask = NULL;
	}
	m_bAuthBusy = FALSE;
}

BOOL AmdEdtLoginDlg::BeginLogin(AmdAuthOp nOp, CWnd* pChildBusy,
                                const CString& csAccount, const CString& csSecret)
{
	if (m_bAuthBusy) {
		
		
		return FALSE;
	}

	
	if (m_pAuthTask != NULL) {
		m_pAuthTask->Release();
		m_pAuthTask = NULL;
	}

	++m_nAuthEpoch;   

	m_pAuthTask = new CAmdAuthTask(GetSafeHwnd(),
	                               pChildBusy ? pChildBusy->GetSafeHwnd() : NULL,
	                               nOp, m_nAuthEpoch);
	m_pAuthTask->AddRef();   

	CAmdAuthJob* pJob = new CAmdAuthJob;
	pJob->pTask     = m_pAuthTask;
	pJob->nOp       = nOp;
	pJob->strEmail  = csAccount;
	pJob->strSecret = csSecret;

	m_bAuthBusy = TRUE;

	CWinThread* pThread = ::AfxBeginThread(_AmdAuthWorker, pJob);
	if (pThread == NULL) {
		delete pJob;
		m_pAuthTask->Release();   
		AbandonAuthTask();        
		return FALSE;
	}
	return TRUE;
}

void AmdEdtLoginDlg::StopBusyUI()
{
	if (::IsWindow(m_btnNext.GetSafeHwnd())) {
		m_btnNext.StopPlayCarton();
		m_btnNext.EnableWindow(TRUE);
	}
	if (::IsWindow(m_edtEmail.GetSafeHwnd())) {
		m_edtEmail.EnableWindow(TRUE);
	}
}

void AmdEdtLoginDlg::EndChildBusy(HWND hChild)
{
	if (hChild != NULL && ::IsWindow(hChild)) {
		
		
		::PostMessage(hChild, WM_APP_AUTH_BUSY_END, 0, 0);
	}
}

CString AmdEdtLoginDlg::LoadErrText(const CApiError& err)
{
	UINT uID = 0;
	if (err.strCode == _T("invalid_credentials"))    uID = IDS_ACCOUNT_ERR_PWD;
	else if (err.strCode == _T("invalid_code"))      uID = IDS_ACCOUNT_ERR_VERIFYCODE;
	else if (err.strCode == _T("expired"))           uID = IDS_ACCOUNT_ERR_VCODEEXPIRED;
	else if (err.strCode == _T("too_many_attempts")) uID = IDS_ACCOUNT_ERR_VCODEUPON;
	else if (err.strCode == _T("account_disabled"))  uID = IDS_ACCOUNT_ERR_ACCOUNTNOTUSE;

	CString csErr;
	if (uID != 0) {
		csErr = CAmdEdt_LanguageMgr::LoadString("AmindPDF", uID);
	}
	if (csErr.IsEmpty()) {
		
		
		csErr = AmdApiErrorText(err);
	}
	return csErr;
}

BOOL AmdEdtLoginDlg::StartRequestCode(const CString& csAccount, CWnd* pChildBusy)
{
	m_csEmail = csAccount;
	return BeginLogin(kAmdAuthRequestCode, pChildBusy, csAccount, CString());
}

void AmdEdtLoginDlg::ShowVCodeUI(const CString& csAccount)
{
	if (NULL == m_pChildVCodeDlg) {
		CRect rcChild;
		GetDlgItem(IDC_STATIC_VCODEAREA)->GetWindowRect(rcChild);
		ScreenToClient(rcChild);
		m_pChildVCodeDlg = new CVeriyCodeDlg(this);
		m_pChildVCodeDlg->m_pHost = this;   
		m_pChildVCodeDlg->m_csAccount = csAccount;
		m_pChildVCodeDlg->Create(IDD_VERIFYCODE, this);
		m_pChildVCodeDlg->MoveWindow(rcChild);
	}
	m_pChildVCodeDlg->ShowWindow(SW_SHOW);
	ShowLoginArea(SW_HIDE);
}

LRESULT AmdEdtLoginDlg::OnThemeChanged(WPARAM , LPARAM )
{
	
	if (m_pChildVCodeDlg && ::IsWindow(m_pChildVCodeDlg->GetSafeHwnd())) {
		m_pChildVCodeDlg->SendMessage(WM_AMD_THEME_CHANGED);
	}
	if (m_pChildPwdDlg && ::IsWindow(m_pChildPwdDlg->GetSafeHwnd())) {
		m_pChildPwdDlg->SendMessage(WM_AMD_THEME_CHANGED);
	}
	Invalidate();
	return 0;
}

LRESULT AmdEdtLoginDlg::OnAuthDone(WPARAM wParam, LPARAM lParam)
{
	CAmdAuthResult* pResult = (CAmdAuthResult*)lParam;
	if (pResult == NULL) {
		return 0;
	}

	if ((UINT)wParam != m_nAuthEpoch) {
		delete pResult;   
		return 0;
	}

	m_bAuthBusy = FALSE;

	
	
	const AmdAuthOp nOp   = pResult->nOp;
	const BOOL      bOk   = pResult->bOk;
	const BOOL      bDead = pResult->bCodeDead;
	CApiError err;
	err.nHttpStatus = pResult->nHttpStatus;
	err.strCode     = pResult->strCode;
	err.strDetail   = pResult->strDetail;
	const CString strEmail = pResult->strEmail;
	delete pResult;
	pResult = NULL;

	
	
	StopBusyUI();
	if (m_pAuthTask != NULL) {
		EndChildBusy(m_pAuthTask->GetChildBusy());
	}

	switch (nOp) {
	case kAmdAuthRequestCode:
		if (bOk) {
			ShowVCodeUI(strEmail);
		} else {
			
			
			
			ShowLoginArea(SW_SHOW);
			MessageBox(LoadErrText(err));
		}
		break;

	case kAmdAuthVerifyCode:
	case kAmdAuthLoginPwd:
		if (bOk) {
			
			if (nOp == kAmdAuthVerifyCode) {
				OnLoginSucess();
			} else {
				OnLoginSucess_Pwd();
			}
		} else {
			if (bDead && m_pChildVCodeDlg != NULL
			    && ::IsWindow(m_pChildVCodeDlg->GetSafeHwnd())) {
				
				
				m_pChildVCodeDlg->ResetAfterDeadCode();
			}
			MessageBox(LoadErrText(err));
		}
		break;
	}
	return 0;
}



IMPLEMENT_DYNAMIC(CAmdEdtForgetPwdDlg, CDialogEx)

CAmdEdtForgetPwdDlg::CAmdEdtForgetPwdDlg(CWnd* pParent )
	: CDialogEx(IDD_FORGETPWD, pParent)
{

}

CAmdEdtForgetPwdDlg::~CAmdEdtForgetPwdDlg()
{
	if (m_fontLoginTitle.GetSafeHandle()) {
		m_fontLoginTitle.DeleteObject();
	}
	if (m_fontAccount.GetSafeHandle()) {
		m_fontAccount.DeleteObject();
	}
}

void CAmdEdtForgetPwdDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDOK, m_btnNext);
}


BEGIN_MESSAGE_MAP(CAmdEdtForgetPwdDlg, CDialogEx)
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(IDOK, &CAmdEdtForgetPwdDlg::OnBnClickedOk)
	ON_EN_CHANGE(IDC_EDIT_ACCOUNT, OnEditChange_Email)
	ON_BN_CLICKED(ID_BTN_SENDCODE, &CAmdEdtForgetPwdDlg::OnBnClickedBtnSendcode)
END_MESSAGE_MAP()



void CAmdEdtForgetPwdDlg::OnBnClickedOk()
{
	
	GetDlgItemText(IDC_EDIT_ACCOUNT, m_csEmail);
	if (m_csEmail.IsEmpty()) {
		return;
	}
	if (!_CheckEmail(m_csEmail)) {
		CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_EMAIL_FORMAT_PROMPT);
		MessageBox(csTip);
		return;
	}
	
	m_btnNext.EnableWindow(FALSE);
	CString csWait;
	GetDlgItemText(IDC_STATIC_WAITING, csWait);
	GetDlgItem(IDC_STATIC_WAITING)->ShowWindow(TRUE);
	SetDlgItemText(IDC_STATIC_WAITING, csWait);

	BOOL bSend = theApp.GetLicenseMgr()->DoGetBackPwd(m_csEmail);

	
	CDialogEx::OnOK();
	if (bSend) {
		CAmdEdtMailSendDlg dlg;
		dlg.m_csEmail = m_csEmail;
		dlg.DoModal();
	}

}


BOOL CAmdEdtForgetPwdDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	HICON hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
	SetIcon(hIcon, TRUE);

	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));

	m_btnNext.EnableWindow(FALSE);
	GetDlgItem(IDC_STATIC_WAITING)->ShowWindow(FALSE);
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_EDIT_ACCOUNT);
	pEdit->SetFocus();
	pEdit->SetSel(0, -1);



	LOGFONT lfFont;
	memset(&lfFont, 0, sizeof(lfFont));
	VERIFY(SystemParametersInfo(SPI_GETICONTITLELOGFONT, sizeof(LOGFONT), &lfFont, 0));
	lfFont.lfWeight = FW_BOLD;
	lfFont.lfHeight = 32;
	m_fontLoginTitle.CreateFontIndirect(&lfFont);

	
	lfFont.lfHeight = 24;
	
	m_fontAccount.CreateFontIndirect(&lfFont);

	{
		CSkinMgr* pSkin = CSkinMgr::Get();
		m_btnNext.SetPrimaryColors(pSkin->m_clrAccent, pSkin->m_clrAccentHover,
		                           Color(255, 255, 255));
	}

	m_btnNext.SetFont(&m_fontAccount);
	return FALSE;  
				  
}
HBRUSH CAmdEdtForgetPwdDlg::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);
	UINT uID = pWnd->GetDlgCtrlID();
	CRect rcClient;
	pWnd->GetClientRect(rcClient);
	if (nCtlColor == CTLCOLOR_STATIC) {

		pDC->FillSolidRect(rcClient, Color(255,255,255).ToCOLORREF());
		if (uID == IDC_STATIC_TITLE) {
			pDC->SetTextColor(Color(255,36,36,36).ToCOLORREF());
			pDC->SelectObject(&m_fontLoginTitle);
		}
		else if (uID == IDC_STATIC_TIP) {
			pDC->SetTextColor(Color(255,129,129,129).ToCOLORREF());
			pDC->SelectObject(&m_fontAccount);
		}
		else if (uID == IDC_STATIC_WAITING) {
			pDC->SetTextColor(RGB(255, 0, 0));
			pDC->SelectObject(&m_fontAccount);
		}

	}
	else if (nCtlColor == CTLCOLOR_BTN) {
		 if (uID == IDOK) {
			pDC->SelectObject(&m_fontAccount);
		}

	}
	return (HBRUSH)::GetStockObject(WHITE_BRUSH);
}
void CAmdEdtForgetPwdDlg::OnEditChange_Email()
{
	CString csEmail;
	GetDlgItemText(IDC_EDIT_ACCOUNT, csEmail);
	m_btnNext.EnableWindow(csEmail.GetLength() >=1);
}




IMPLEMENT_DYNAMIC(CAmdEdtMailSendDlg, CDialogEx)

CAmdEdtMailSendDlg::CAmdEdtMailSendDlg(CWnd* pParent )
	: CDialogEx(IDD_FORGETPWDMAILSEND, pParent)
{

}

CAmdEdtMailSendDlg::~CAmdEdtMailSendDlg()
{
	if (m_fontLoginTitle.GetSafeHandle()) {
		m_fontLoginTitle.DeleteObject();
	}
	if (m_fontAccount.GetSafeHandle()) {
		m_fontAccount.DeleteObject();
	}
}

void CAmdEdtMailSendDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDOK, m_btnNext);

}


BEGIN_MESSAGE_MAP(CAmdEdtMailSendDlg, CDialogEx)
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(IDOK, &CAmdEdtMailSendDlg::OnBnClickedOk)
END_MESSAGE_MAP()



void CAmdEdtMailSendDlg::OnBnClickedOk()
{
	
	CDialogEx::OnOK();

	AmdEdtLoginDlg dlg;
	dlg.DoModal();
}


BOOL CAmdEdtMailSendDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	HICON hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
	SetIcon(hIcon, TRUE);

	
	
	

	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));

	SetDlgItemText(IDC_STATIC_EMAIL, m_csEmail);

	LOGFONT lfFont;
	memset(&lfFont, 0, sizeof(lfFont));
	VERIFY(SystemParametersInfo(SPI_GETICONTITLELOGFONT, sizeof(LOGFONT), &lfFont, 0));
	lfFont.lfWeight = FW_BOLD;
	lfFont.lfHeight = 32;
	m_fontLoginTitle.CreateFontIndirect(&lfFont);

	
	lfFont.lfHeight = 24;
	
	m_fontAccount.CreateFontIndirect(&lfFont);

	{
		CSkinMgr* pSkin = CSkinMgr::Get();
		m_btnNext.SetPrimaryColors(pSkin->m_clrAccent, pSkin->m_clrAccentHover,
		                           Color(255, 255, 255));
	}

	m_btnNext.SetFont(&m_fontAccount);
	return FALSE;  
				  
}
HBRUSH CAmdEdtMailSendDlg::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);
	UINT uID = pWnd->GetDlgCtrlID();
	CRect rcClient;
	pWnd->GetClientRect(rcClient);
	if (nCtlColor == CTLCOLOR_STATIC) {

		pDC->FillSolidRect(rcClient, Color(255,255,255).ToCOLORREF());
		if (uID == IDC_STATIC_TIP) {
			pDC->SetTextColor(Color(255,36,36,36).ToCOLORREF());
			pDC->SelectObject(&m_fontLoginTitle);
		}
		else if (uID == IDC_STATIC_EMAIL) {
			pDC->SetTextColor(Color(255,129,129,129).ToCOLORREF());
			pDC->SelectObject(&m_fontAccount);
		}

	}
	else if (nCtlColor == CTLCOLOR_BTN) {
		if (uID == IDOK) {
			pDC->SelectObject(&m_fontAccount);
		}

	}
	return (HBRUSH)::GetStockObject(WHITE_BRUSH);
}






IMPLEMENT_DYNAMIC(CAmdEdtUseKeyLoginDlg, CDialogEx)

CAmdEdtUseKeyLoginDlg::CAmdEdtUseKeyLoginDlg(CWnd* pParent )
	: CDialogEx(IDD_USEKEYLOGIN, pParent)
{

}

CAmdEdtUseKeyLoginDlg::~CAmdEdtUseKeyLoginDlg()
{
	if (m_fontLoginTitle.GetSafeHandle()) {
		m_fontLoginTitle.DeleteObject();
	}
	if (m_fontAccount.GetSafeHandle()) {
		m_fontAccount.DeleteObject();
	}
}

void CAmdEdtUseKeyLoginDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDOK, m_btnVerify);
	DDX_Control(pDX, IDC_EDIT_KEY, m_editKey);
}


BEGIN_MESSAGE_MAP(CAmdEdtUseKeyLoginDlg, CDialogEx)
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(IDOK, &CAmdEdtUseKeyLoginDlg::OnBnClickedOk)
	ON_EN_CHANGE(IDC_EDIT_KEY, OnEditChange_Email)
END_MESSAGE_MAP()

void CAmdEdtUseKeyLoginDlg::OnEditChange_Email()
{
	CString csKey;
	GetDlgItemText(IDC_EDIT_KEY, csKey);
	m_btnVerify.EnableWindow(csKey.GetLength() >= 8);
}

void CAmdEdtUseKeyLoginDlg::OnBnClickedOk()
{
	
	GetDlgItem(IDC_STATIC_CODEERR_TIP)->ShowWindow(SW_HIDE);
	GetDlgItemText(IDC_EDIT_KEY, m_csKey);
	if (m_csKey.IsEmpty()) {
		return;
	}
	m_csKey.Trim();
	if (m_csKey.IsEmpty()) {
		return;
	}
	int nPosSep = m_csKey.Find(L'-');
	CString csKeyErr = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_ACTIVEKEYDLG_KEYERR);
	if (m_csKey.GetLength() < 30 || nPosSep == -1) {
		SetDlgItemText(IDC_STATIC_CODEERR_TIP, csKeyErr);
		GetDlgItem(IDC_STATIC_CODEERR_TIP)->ShowWindow(SW_SHOW);
		m_csKey = L"";
		return;
	}
	
	if (1 == theApp.CheckLoginOnOther(m_csKey)) {
		this->ShowWindow(SW_HIDE);
		CAmdEdtLoginOtherDlg dlg;
		if (IDCANCEL == dlg.DoModal()) {
			CDialogEx::OnOK();
			return;
		}
	}
	this->ShowWindow(SW_SHOW);
	m_btnVerify.EnableWindow(FALSE);
	CString cs;
	GetDlgItemText(IDC_STATIC_WAITING, cs);
	GetDlgItem(IDC_STATIC_WAITING)->ShowWindow(SW_SHOW);
	SetDlgItemText(IDC_STATIC_WAITING, cs);
	
	
	
	m_btnVerify.StartPlayCarton(30);
	theApp.ActiveByKey(m_csKey);
	if (!theApp.HasLicense()) {
		theApp.ActiveByKey(m_csKey);
	}
	
	m_btnVerify.StopPlayCarton();
	if (theApp.HasLicense()) {
		
		CMainFrame* pFrm = (CMainFrame*)AfxGetMainWnd();
		if (pFrm) {
			pFrm->OnHasLicense();
		}
		CDialogEx::OnOK();
	}
	else {
		
		SetDlgItemText(IDC_STATIC_CODEERR_TIP, m_csActiveFaile);
		GetDlgItem(IDC_STATIC_CODEERR_TIP)->ShowWindow(SW_SHOW);
		m_btnVerify.EnableWindow(TRUE);
	}
}


BOOL CAmdEdtUseKeyLoginDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	HICON hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
	SetIcon(hIcon, TRUE);
	GetDlgItemText(IDC_STATIC_CODEERR_TIP, m_csActiveFaile);
	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));
	GetDlgItem(IDC_STATIC_CODEERR_TIP)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_STATIC_WAITING)->ShowWindow(SW_HIDE);
	m_editKey.SetFixedLight(TRUE);   
	m_btnVerify.EnableWindow(FALSE);
	m_btnVerify.SetColors(CLR_DLG_OK_NORMAL, CLR_DLG_OK_HOVER, CLR_DLG_OK_DISABLE);
	m_btnVerify.SetTextColors(CLR_DLG_OK_TEXT_NORMAL, CLR_DLG_OK_TEXT_HOVER, CLR_DLG_OK_TEXT_DISABLE);
	m_btnVerify.EnableWindow(FALSE);

	m_btnVerify.SetCartonImg(IDR_PDF_LODAING_MIN);
	

	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_EDIT_KEY);
	pEdit->SetFocus();
	pEdit->SetSel(0, 1);
	m_editKey.SetTipID(IDS_ACTIVEKEYDLG_TIP);


	LOGFONT lfFont;
	memset(&lfFont, 0, sizeof(lfFont));
	VERIFY(SystemParametersInfo(SPI_GETICONTITLELOGFONT, sizeof(LOGFONT), &lfFont, 0));
	lfFont.lfWeight = FW_BOLD;
	lfFont.lfHeight = 32;
	m_fontLoginTitle.CreateFontIndirect(&lfFont);

	
	lfFont.lfHeight = 24;
	
	m_fontAccount.CreateFontIndirect(&lfFont);

	m_btnVerify.SetFont(&m_fontAccount);
	return FALSE;  
				  
}
HBRUSH CAmdEdtUseKeyLoginDlg::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);
	UINT uID = pWnd->GetDlgCtrlID();
	CRect rcClient;
	pWnd->GetClientRect(rcClient);
	if (nCtlColor == CTLCOLOR_STATIC) {

		pDC->FillSolidRect(rcClient, Color(255,255,255).ToCOLORREF());
		if (uID == IDC_STATIC_TIP) {
			pDC->SetTextColor(Color(255,36,36,36).ToCOLORREF());
			pDC->SelectObject(&m_fontLoginTitle);
		}
		else if (uID == IDC_STATIC_WAITING) {
			pDC->SetTextColor(RGB(255, 0, 0));
			pDC->SelectObject(&m_fontAccount);
		}
		

	}
	else if (nCtlColor == CTLCOLOR_BTN) {
		if (uID == IDOK) {
			pDC->SelectObject(&m_fontAccount);
		}

	}
	return (HBRUSH)::GetStockObject(WHITE_BRUSH);
}




IMPLEMENT_DYNAMIC(CAmdEdtLoginOtherDlg, CDialogEx)

CAmdEdtLoginOtherDlg::CAmdEdtLoginOtherDlg(CWnd* pParent )
	: CDialogEx(IDD, pParent)
{
	m_hBgBrush = NULL;
	m_bClickCloseBtn = m_bHoverCloseBtn = FALSE;
	m_pBmpIcon = NULL;
}

CAmdEdtLoginOtherDlg::~CAmdEdtLoginOtherDlg()
{
	if (m_fontTitle.GetSafeHandle()) {
		m_fontTitle.DeleteObject();
	}
	if (m_fontTip.GetSafeHandle()) {
		m_fontTip.DeleteObject();
	}
	if (m_hBgBrush) {
		::DeleteObject(m_hBgBrush);
	}
	if (m_pBmpIcon) {
		m_pBmpIcon->Release();
	}
}

void CAmdEdtLoginOtherDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDOK, m_btnOK);
	DDX_Control(pDX, IDCANCEL, m_btnCancel);
}


BEGIN_MESSAGE_MAP(CAmdEdtLoginOtherDlg, CDialogEx)
	ON_WM_CTLCOLOR()
	ON_WM_PAINT()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
END_MESSAGE_MAP()

LRESULT CAmdEdtLoginOtherDlg::DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam)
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

BOOL CAmdEdtLoginOtherDlg::PreTranslateMessage(MSG* pMsg)
{
	














	return CDialogEx::PreTranslateMessage(pMsg);
}

void CAmdEdtLoginOtherDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
	m_bClickCloseBtn = m_rcCloseBtn.PtInRect(point);
	CDialogEx::OnLButtonDown(nFlags, point);
}
void CAmdEdtLoginOtherDlg::OnLButtonUp(UINT nFlags, CPoint point)
{
	CDialogEx::OnLButtonUp(nFlags, point);
	if (m_bClickCloseBtn && m_rcCloseBtn.PtInRect(point)) {
		SendMessage(WM_SYSCOMMAND, SC_CLOSE, 0);
		return;
	}

}
void CAmdEdtLoginOtherDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	if (!m_bHoverCloseBtn) {
		if (m_rcCloseBtn.PtInRect(point)) {
			m_bHoverCloseBtn = TRUE;
			InvalidateRect(&m_rcCloseBtn);
		}
	}
	else {
		if (!m_rcCloseBtn.PtInRect(point)) {
			m_bHoverCloseBtn = FALSE;
			InvalidateRect(&m_rcCloseBtn);
		}
	}

	CDialogEx::OnMouseMove(nFlags, point);
}
static void _LoadIconBmp(const CString& csImg, int width, int height,
	IPDF_DIBitmap*& pN, IPDF_DIBitmap*& pHov, IPDF_DIBitmap*& pSel, IPDF_DIBitmap*& pSelHov) {
	IPDF_Document* pDoc = PDSDK_NewDocument();
	int n = pDoc->Open(csImg);
	if (n != 0) {
		PDSDK_ReleaseDocument(pDoc);
		return;
	}
	int nPages = pDoc->GetPageCount();
	for (int i = 0; i < nPages; i++) {
		IPDF_Page* pPage = pDoc->GetPage(i);
		pPage->ParseContent();

		IPDF_Matrix* pCTM = PDSDK_NewMatrix();
		pPage->GetDisplayMatrix(pCTM, 0, 0, width, height, 0);
		IPDF_DIBitmap* pBmp = PDSDK_NewDIBitmap(DIB_ARGB, width, height);
		pBmp->Clear(COLOR_ARGB_MAKE(0, 255, 255, 255));
		IPDF_RenderContext* pRender = PDSDK_NewRenderContext();
		pRender->Create(pPage, pCTM);
		RENDER_OPTION opt;
		opt.m_BackColor = COLOR_ARGB_MAKE(0, 255, 255, 255);
		opt.m_ForeColor = COLOR_ARGB_MAKE(0, 0, 0, 0);
		opt.m_ColorMode = PDSDK_RENDER_COLOR_NORMAL;
		opt.m_Flags = PDSDK_RENDER_CLEARTYPE;
		pRender->Render(pBmp, pCTM, &opt);
		pCTM->Release();
		pRender->Release();
		pPage->Release();

		if (i == 0) {
			pN = pBmp;
		}
		else if (i == 1) {
			if (nPages == 2) {
				pSel = pBmp;
				pHov = NULL;
			}
			else {
				pHov = pBmp;
			}

		}
		else if (i == 2) {
			pSel = pBmp;
		}
		else if (i == 3) {
			pSelHov = pBmp;
		}

	}


	pDoc->Close();
	PDSDK_ReleaseDocument(pDoc);
}
BOOL CAmdEdtLoginOtherDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	theApp.EnableWindowRoundedCorners(GetSafeHwnd(), DWMWCP_ROUND_A);



	float xScale = 1.f; float yScale = 1.f;
	
	theApp.GetScreenZoomFactor(xScale, yScale);

	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));

	CRect rcPic;
	GetDlgItem(IDC_STATIC_PIC)->GetWindowRect(&rcPic);




	GetDlgItem(IDC_STATIC_PIC)->ShowWindow(SW_HIDE);

	m_btnOK.SetColors(CLR_DLG_OK_NORMAL, CLR_DLG_OK_HOVER, CLR_DLG_OK_DISABLE);
	m_btnOK.SetTextColors(CLR_DLG_OK_TEXT_NORMAL, CLR_DLG_OK_TEXT_HOVER, CLR_DLG_OK_TEXT_DISABLE);
	m_btnCancel.SetColors(CLR_DLG_CANCEL_NORMAL, CLR_DLG_CANCEL_HOVER, CLR_DLG_CANCEL_DISABLE);
	m_btnCancel.SetTextColors(CLR_DLG_CANCEL_TEXT_NORMAL, CLR_DLG_CANCEL_TEXT_HOVER, CLR_DLG_CANCEL_TEXT_DISABLE);




	LOGFONT lfFont;
	memset(&lfFont, 0, sizeof(lfFont));
	VERIFY(SystemParametersInfo(SPI_GETICONTITLELOGFONT, sizeof(LOGFONT), &lfFont, 0));
	lfFont.lfWeight = FW_BOLD;
	lfFont.lfHeight = 24.f*xScale+0.5f;
	m_fontTitle.CreateFontIndirect(&lfFont);

	lfFont.lfWeight = FW_NORMAL;
	lfFont.lfHeight = 18.f*xScale + 0.5f;
	
	m_fontTip.CreateFontIndirect(&lfFont);

	m_btnOK.SetFont(&m_fontTip);
	m_btnCancel.SetFont(&m_fontTip);
	return FALSE;  
				  
}
HBRUSH CAmdEdtLoginOtherDlg::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);
	UINT uID = pWnd->GetDlgCtrlID();
	CRect rcClient;
	pWnd->GetClientRect(rcClient);
	if (nCtlColor == CTLCOLOR_STATIC) {
		if (uID == IDC_STATIC_TIP) {
			pDC->SetTextColor(Color(255,129,129,129).ToCOLORREF());
			pDC->SelectObject(&m_fontTip);
		}
		else if (uID == IDC_STATIC_PROMPT) {
			pDC->SetTextColor(Color(255,36,36,36).ToCOLORREF());
			pDC->SelectObject(&m_fontTitle);
		}
	}
	else if (nCtlColor == CTLCOLOR_BTN) {
		if (uID == IDOK) {
			pDC->SelectObject(&m_fontTip);
		}

	}

	if (NULL == m_hBgBrush) {
		m_hBgBrush = ::CreateSolidBrush(Color(255,255,255).ToCOLORREF());
	}
	return m_hBgBrush;
}
void CAmdEdtLoginOtherDlg::OnPaint()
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
	memDC.FillSolidRect(rcClient.left, rcClient.top, rcClient.Width(), rcClient.Height(), Color(255,255,255).ToCOLORREF());
	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	memDC.FillSolidRect(&rcClient, Color(255,255,255).ToCOLORREF());


	
	if (m_pBmpIcon) {
		IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
		if (pWinDC) {
			pWinDC->Attach(memDC.GetSafeHdc());
			CRect rcPic;
			GetDlgItem(IDC_STATIC_PIC)->GetWindowRect(&rcPic);
			ScreenToClient(&rcPic);
			int left = rcPic.left + (rcPic.Width() - m_pBmpIcon->GetWidth()) / 2;
			int top = rcPic.top + (rcPic.Height() - m_pBmpIcon->GetHeight()) / 2;
			pWinDC->SetDIBits(m_pBmpIcon, left, top);
			pWinDC->Release();
		}
	}
	
	{
		Gdiplus::Graphics graphics(memDC.GetSafeHdc());
		graphics.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
		int nMargin = 20;
		int nBtnSize = 32;
		m_rcCloseBtn = CRect(rcClient.right - nMargin - nBtnSize, rcClient.top, rcClient.right - nMargin, rcClient.top + nBtnSize);

		int dy = 12;
		if (dy > 0) {
			m_rcCloseBtn.OffsetRect(0, dy);
		}
		COLORREF clrbg = m_bHoverCloseBtn ? RGB(255, 98, 98) : Color(255,234,234,234).ToCOLORREF();
		CPen pen;
		pen.CreatePen(PS_SOLID, 1, clrbg);
		CPen* pOldPen = memDC.SelectObject(&pen);
		CBrush br;
		br.CreateSolidBrush(clrbg);
		CBrush* pOldBr = (CBrush*)memDC.SelectObject(&br);
		memDC.RoundRect(&m_rcCloseBtn, CPoint(6, 6));

		
		CRect rcInner = m_rcCloseBtn;
		rcInner.DeflateRect(8, 8);
		Point pt1, pt2, pt3, pt4;
		pt1.X = rcInner.left; pt1.Y = rcInner.top;
		pt2.X = rcInner.right; pt2.Y = rcInner.bottom;
		pt3.X = rcInner.left; pt3.Y = rcInner.bottom;
		pt4.X = rcInner.right; pt4.Y = rcInner.top;

		Pen p2(m_bHoverCloseBtn ? Color(255, 225, 225, 225) : Color(255, 88, 88, 88), 2);
		graphics.DrawLine(&p2, pt1, pt2);
		graphics.DrawLine(&p2, pt3, pt4);

		memDC.SelectObject(pOldPen);
		memDC.SelectObject(pOldBr);
		pen.DeleteObject();
		br.DeleteObject();
	}

	
	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);

	memBmp.DeleteObject();
	memDC.DeleteDC();
}






IMPLEMENT_DYNAMIC(CAmdEdtChangePwdDlg, CDialogEx)

CAmdEdtChangePwdDlg::CAmdEdtChangePwdDlg(CWnd* pParent )
	: CDialogEx(IDD_CHANGEPWD, pParent)
{

}

CAmdEdtChangePwdDlg::~CAmdEdtChangePwdDlg()
{
	if (m_fontLoginTitle.GetSafeHandle()) {
		m_fontLoginTitle.DeleteObject();
	}
	if (m_fontAccount.GetSafeHandle()) {
		m_fontAccount.DeleteObject();
	}
}

void CAmdEdtChangePwdDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_BUTTON_FORGETPWD, m_btnForgetPwd);
	DDX_Control(pDX, IDOK, m_btnVerify);
}


BEGIN_MESSAGE_MAP(CAmdEdtChangePwdDlg, CDialogEx)
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(IDOK, &CAmdEdtChangePwdDlg::OnBnClickedOk)
	ON_BN_CLICKED(IDC_BUTTON_FORGETPWD, &CAmdEdtChangePwdDlg::OnBnClickedButtonForgetPwd)
	ON_EN_CHANGE(IDC_EDIT_CURPWD, OnEditChange_CurrentPwd)
	ON_EN_CHANGE(IDC_EDIT_NEWPWD, OnEditChange_NewPwd)
	ON_EN_CHANGE(IDC_EDIT_COFIRMNEWPWD, OnEditChange_NewPwdConfirm)
	ON_BN_CLICKED(ID_BTN_RESETPWD, &CAmdEdtChangePwdDlg::OnBnClickedBtnResetpwd)
END_MESSAGE_MAP()

void CAmdEdtChangePwdDlg::OnEditChange_CurrentPwd()
{
	CString csOld;
	GetDlgItemText(IDC_EDIT_CURPWD, csOld);
	CString csNew;
	GetDlgItemText(IDC_EDIT_NEWPWD, csNew);
	CString csCon;
	GetDlgItemText(IDC_EDIT_COFIRMNEWPWD, csCon);

	m_btnVerify.EnableWindow(csOld.GetLength() >= 1 
		&& csNew.GetLength() >= 1
		&& csCon.GetLength() >= 1);
}
void CAmdEdtChangePwdDlg::OnEditChange_NewPwd()
{
	OnEditChange_CurrentPwd();
}
void CAmdEdtChangePwdDlg::OnEditChange_NewPwdConfirm()
{
	OnEditChange_CurrentPwd();
}

void CAmdEdtChangePwdDlg::OnBnClickedOk()
{
	
	CString csOld;
	GetDlgItemText(IDC_EDIT_CURPWD, csOld);
	if (csOld.GetLength() < 8) {
		CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PWD_LEN_PROMPT);
		MessageBox(csTip);
		GetDlgItem(IDC_EDIT_CURPWD)->SetFocus();
		((CEdit*)GetDlgItem(IDC_EDIT_CURPWD))->SetSel(0, -1);
		return;
	}

	CString csNew;
	GetDlgItemText(IDC_EDIT_NEWPWD, csNew);
	CString csCon;
	GetDlgItemText(IDC_EDIT_COFIRMNEWPWD, csCon);
	if (csNew.GetLength() < 8) {
		CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PWD_LEN_PROMPT);
		MessageBox(csTip);

		GetDlgItem(IDC_EDIT_NEWPWD)->SetFocus();
		((CEdit*)GetDlgItem(IDC_EDIT_NEWPWD))->SetSel(0, -1);
		return;
	}

	if (0 != csNew.Compare(csCon)) {
		CString csNomatch = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_CHANGEPASS_NOTMATCH);
		MessageBox(csNomatch, 0, MB_OK | MB_ICONEXCLAMATION);
		GetDlgItem(IDC_EDIT_COFIRMNEWPWD)->SetFocus();
		((CEdit*)GetDlgItem(IDC_EDIT_COFIRMNEWPWD))->SetSel(0, -1);
		return;
	}
	
	
	m_btnVerify.EnableWindow(FALSE);
	CString csWait;
	GetDlgItemText(IDC_STATIC_WAITING2, csWait);
	GetDlgItem(IDC_STATIC_WAITING2)->ShowWindow(TRUE);
	SetDlgItemText(IDC_STATIC_WAITING2, csWait);

	BOOL bKey = FALSE;
	CStringA csKey, csToken;
	CString csUser, csPwd;
	BOOL bWeixin = FALSE;
	theApp.GetLocalLicenseToken(bKey, csKey, bWeixin, csToken, csUser, csPwd);
	if (!bKey) {
		BOOL bChanged = theApp.GetLicenseMgr()->DoChangePwd(csToken, csOld, csNew);
		if (bChanged) {
	
	
			CString cs = L"Change password success!";
			MessageBox(cs);
		}
		else {
			CString cs = L"Change password fail!";
			MessageBox(cs);
		}
	}
	


	CDialogEx::OnOK();
}

void CAmdEdtChangePwdDlg::OnBnClickedButtonForgetPwd()
{
	CDialogEx::EndDialog(IDC_BUTTON_FORGETPWD);
	CAmdEdtForgetPwdDlg dlg;
	dlg.DoModal();
	
}

BOOL CAmdEdtChangePwdDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	HICON hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
	SetIcon(hIcon, TRUE);

	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));

	BOOL bKey = FALSE;
	CStringA csKey, csToken;
	CString csUser, csPwd;
	BOOL bWeixin = FALSE;
	theApp.GetLocalLicenseToken(bKey, csKey, bWeixin, csToken, csUser, csPwd);




	GetDlgItem(IDC_STATIC_WAITING2)->ShowWindow(FALSE);
	m_btnVerify.EnableWindow(FALSE);
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_EDIT_NEWPWD);
	pEdit->SetFocus();
	pEdit->SetSel(0, -1);



	LOGFONT lfFont;
	memset(&lfFont, 0, sizeof(lfFont));
	VERIFY(SystemParametersInfo(SPI_GETICONTITLELOGFONT, sizeof(LOGFONT), &lfFont, 0));
	lfFont.lfWeight = FW_BOLD;
	lfFont.lfHeight = 32;
	m_fontLoginTitle.CreateFontIndirect(&lfFont);

	
	lfFont.lfHeight = 24;
	
	m_fontAccount.CreateFontIndirect(&lfFont);



	{
		CSkinMgr* pSkin = CSkinMgr::Get();
		m_btnVerify.SetPrimaryColors(pSkin->m_clrAccent, pSkin->m_clrAccentHover,
		                             Color(255, 255, 255));
	}
	m_btnVerify.SetFont(&m_fontAccount);

	m_btnForgetPwd.SetColors(Color(255,255,255).ToCOLORREF());
	m_btnForgetPwd.SetFont(&m_fontAccount);
	return FALSE;  
				  
}
HBRUSH CAmdEdtChangePwdDlg::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);
	UINT uID = pWnd->GetDlgCtrlID();
	CRect rcClient;
	pWnd->GetClientRect(rcClient);
	if (nCtlColor == CTLCOLOR_STATIC) {

		pDC->FillSolidRect(rcClient, Color(255,255,255).ToCOLORREF());
		if (uID == IDC_STATIC_CHANGEPWD_TITLE) {
			pDC->SetTextColor(Color(255,36,36,36).ToCOLORREF());
			pDC->SelectObject(&m_fontLoginTitle);
		}else if (uID == IDC_STATIC_DESC) {
			pDC->SetTextColor(Color(255,129,129,129).ToCOLORREF());
			pDC->SelectObject(&m_fontAccount);
		}
		else if (uID == IDC_STATIC_CURPWD
			|| uID == IDC_STATIC_NEWPWD
			|| uID == IDC_STATIC_CONFIRM) {
			pDC->SetTextColor(Color(255,36,36,36).ToCOLORREF());
			pDC->SelectObject(&m_fontAccount);
		}
		else if (uID == IDC_STATIC_WAITING2) {
			pDC->SetTextColor(RGB(255, 0, 0));
			pDC->SelectObject(&m_fontAccount);
		}


	}
	else if (nCtlColor == CTLCOLOR_BTN) {
		if (uID == IDOK) {
			pDC->SelectObject(&m_fontAccount);
		}

	}
	return (HBRUSH)::GetStockObject(WHITE_BRUSH);
}






void CAmdEdtForgetPwdDlg::OnBnClickedBtnSendcode()
{
	
}


void CAmdEdtChangePwdDlg::OnBnClickedBtnResetpwd()
{
	
}


