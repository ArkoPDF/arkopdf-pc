


#include "pch.h"
#include "AmindPDF.h"
#include "VeriyCodeDlg.h"
#include "afxdialogex.h"
#include "Amd_Language.h"
#include "online/online.h"
#include "ExternalModule/json/include/json/json.h"
#include "AmdEdt_Widgets.h"
#include "dlgs_prompt.h"

#include "ui_style.h"
#include "SkinMgr/SkinMgr.h"


CAmdEdt_VCodeEdit::CAmdEdt_VCodeEdit(){
	m_font.CreateFont(32, 0, 0, 0, FW_BOLD, FALSE, FALSE, 0,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, FONT_MAIN_USED);
}
CAmdEdt_VCodeEdit::~CAmdEdt_VCodeEdit(){
	m_font.DeleteObject();
}

BEGIN_MESSAGE_MAP(CAmdEdt_VCodeEdit, CAmdEdt_LoginEdit)

	ON_WM_CREATE()

	ON_WM_PAINT()


	ON_WM_CHAR()

	ON_CONTROL_REFLECT(EN_UPDATE, OnEnUpdate)


END_MESSAGE_MAP()
void CAmdEdt_VCodeEdit::OnEnUpdate()
{
	CClientDC dc(this);
	dc.SetTextColor(CSkinMgr::Get()->m_clrText129.ToCOLORREF());
	CRect rcClient;
	this->GetClientRect(rcClient);

	CString csTitle;
	GetWindowText(csTitle);

	CFont* pFont = dc.SelectObject(&m_font);
	dc.FillSolidRect(rcClient, CSkinMgr::Get()->m_clrDlgEditBg.ToCOLORREF());
	dc.DrawText(csTitle, rcClient, DT_SINGLELINE | DT_VCENTER | DT_CENTER);
	dc.SelectObject(pFont);
}

int CAmdEdt_VCodeEdit::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CEdit::OnCreate(lpCreateStruct) == -1) {
		return -1;
	}
	SetFont(&m_font);
	return 0;
}
void CAmdEdt_VCodeEdit::OnChar(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	if (nChar < L'0' || nChar > L'9') {
		if (nChar != VK_BACK && nChar != VK_DELETE) {
			return;
		}
		
	}
	CAmdEdt_LoginEdit::OnChar(nChar, nRepCnt, nFlags);
	
}

void CAmdEdt_VCodeEdit::OnPaint()
{
	CPaintDC dc(this);
	dc.SetTextColor(CSkinMgr::Get()->m_clrText129.ToCOLORREF());
	CRect rcClient;
	this->GetClientRect(rcClient);
	
	CString csTitle;
	GetWindowText(csTitle);
	
	CFont* pFont = dc.SelectObject(&m_font);
	dc.FillSolidRect(rcClient, CSkinMgr::Get()->m_clrDlgEditBg.ToCOLORREF());
	dc.DrawText(csTitle, rcClient,  DT_SINGLELINE|DT_VCENTER|DT_CENTER);
	dc.SelectObject(pFont);
}



IMPLEMENT_DYNAMIC(CVeriyCodeDlg, CDialogEx)

CVeriyCodeDlg::CVeriyCodeDlg(CWnd* pParent )
	: CDialogEx(IDD_VERIFYCODE, pParent)
{
	m_nRemainSecends = 180;
	m_pLoadindWnd = NULL;
	m_hBgBrush = NULL;
	m_pBmpBack = NULL;
	m_pBmpReGetCode = NULL;
	m_bReGetCode = FALSE;
	m_bLoginPwdHov = FALSE;
	m_pHost = NULL;
	m_bLoggingIn = FALSE;
}

CVeriyCodeDlg::~CVeriyCodeDlg()
{
	if (m_fontTip.GetSafeHandle()) {
		m_fontTip.DeleteObject();
	}
	if (m_pLoadindWnd) {
		m_pLoadindWnd->DestroyWindow();
		delete m_pLoadindWnd;
		m_pLoadindWnd = NULL;
	}
	if (m_hBgBrush) {
		::DeleteObject(m_hBgBrush);
	}
	if (m_pBmpBack) {
		m_pBmpBack->Release();
	}
	if (m_pBmpReGetCode) {
		m_pBmpReGetCode->Release();
	}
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

void CVeriyCodeDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);

	DDX_Control(pDX, IDC_EDIT_CODE1, m_editCode1);
	DDX_Control(pDX, IDC_EDIT_CODE2, m_editCode2);
	DDX_Control(pDX, IDC_EDIT_CODE3, m_editCode3);
	DDX_Control(pDX, IDC_EDIT_CODE4, m_editCode4);
	DDX_Control(pDX, IDC_EDIT_CODE5, m_editCode5);



}


BEGIN_MESSAGE_MAP(CVeriyCodeDlg, CDialogEx)
	ON_MESSAGE(WM_AMD_THEME_CHANGED, &CVeriyCodeDlg::OnThemeChanged)
	ON_WM_CTLCOLOR()
	ON_WM_PAINT()
	ON_WM_TIMER()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_WM_ERASEBKGND()
	ON_EN_CHANGE(IDC_EDIT_CODE1, OnEditChange_Code1)
	ON_EN_CHANGE(IDC_EDIT_CODE2, OnEditChange_Code2)
	ON_EN_CHANGE(IDC_EDIT_CODE3, OnEditChange_Code3)
	ON_EN_CHANGE(IDC_EDIT_CODE4, OnEditChange_Code4)
	ON_EN_CHANGE(IDC_EDIT_CODE5, OnEditChange_Code5)
	ON_STN_CLICKED(IDC_STATIC_REGETCODENOW, &CVeriyCodeDlg::OnStnClickedReGetCode)
	ON_STN_CLICKED(IDC_STATIC_LOGIN_PWD, &CVeriyCodeDlg::OnStnClickedLoginPwd)
	ON_STN_CLICKED(IDC_STATIC_BACK, &CVeriyCodeDlg::OnStnClickedBack)
	ON_MESSAGE(WM_APP_AUTH_BUSY_END, &CVeriyCodeDlg::OnAuthBusyEnd)
END_MESSAGE_MAP()
void CVeriyCodeDlg::OnOK() {

}
BOOL CVeriyCodeDlg::PreTranslateMessage(MSG* pMsg)
{

	if (WM_SYSKEYDOWN == pMsg->message && pMsg->wParam == VK_MENU) {
		return TRUE;
	}

	if (pMsg->message == WM_KEYDOWN) {
		if (pMsg->wParam == VK_RETURN) {
			
			return TRUE;
		}

	}

	return CDialogEx::PreTranslateMessage(pMsg);
}
BOOL CVeriyCodeDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	
	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD_VERIFYCODE));
	
	CString cs;
	GetDlgItemText(IDC_STATIC_TIP, cs);
	CString csTip;
	csTip.Format(cs, m_csAccount);
	SetDlgItemText(IDC_STATIC_TIP, csTip);
	GetDlgItemText(IDC_STATIC_REMAINSECENDSTIP, m_csRemainSecFormat);
	CString csSecs;
	csSecs.Format(m_csRemainSecFormat, m_nRemainSecends);
	SetDlgItemText(IDC_STATIC_REMAINSECENDSTIP, csSecs);
	










	
	SetDlgItemText(IDC_STATIC_TIP2, m_csAccount);
	UINT uStcs[] = { IDC_STATIC_BACK,IDC_STATIC_TITLE,IDC_STATIC_TIP,IDC_STATIC_TIP2,IDC_STATIC_REGETCODENOW,
	IDC_STATIC_REMAINSECENDSTIP,IDC_STATIC_LOGIN_PWD };
	for (int i = 0; i < sizeof(uStcs) / sizeof(UINT); i++) {
		GetDlgItem(uStcs[i])->ShowWindow(SW_HIDE);
	}
	

	m_pBmpBack = CSkinMgr::Get()->LoadPDFPage(IDR_PDF_LOGIN_ICONS, ICON_LOGINDLG_BACK, 16, 16);
	m_pBmpReGetCode = CSkinMgr::Get()->LoadPDFPage(IDR_PDF_LOGIN_ICONS, ICON_LOGINDLG_REFRESH, 14, 14);
	CFont* pFont = this->GetFont();
	LOGFONT lf;
	pFont->GetLogFont(&lf);
	lf.lfHeight = 22;
	lf.lfWeight = FW_BOLD;
	m_fontTip.CreateFontIndirect(&lf);
	SetTimer(TIMER_LEAVE_SECENDS, 1000, NULL);
	return TRUE;  
				  
}
void CVeriyCodeDlg::OnPaint()
{
	CPaintDC dc(this);
	CRect rcClient;
	GetClientRect(&rcClient);
	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(&dc, rcClient.Width(), rcClient.Height());
	memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);
	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CSkinMgr::FilleRect(g, rcClient, pSkinMgr->m_clrDlgBg);

	UINT uEdts[] = { IDC_EDIT_CODE1,IDC_EDIT_CODE2,IDC_EDIT_CODE3,IDC_EDIT_CODE4,IDC_EDIT_CODE5 };
	for (int i = 0; i < sizeof(uEdts) / sizeof(UINT); i++) {
		CRect rc;
		GetDlgItem(uEdts[i])->GetWindowRect(&rc);
		ScreenToClient(&rc);
		rc.InflateRect(2,2);

		int w = rc.Width();
		int h = rc.Height();
		if (w > h) {
			int d = (w - h) / 2;
			rc.InflateRect(0, d);
			
			
		}
	
	
		
		CSkinMgr::DrawRoundRect(g, rc, 6, 1, pSkinMgr->m_clrDlgEditBorder, TRUE, pSkinMgr->m_clrDlgBg);
	}

	UINT uStcs[] = { IDC_STATIC_BACK,IDC_STATIC_TITLE,IDC_STATIC_TIP,IDC_STATIC_TIP2,IDC_STATIC_REGETCODENOW,
	IDC_STATIC_REMAINSECENDSTIP,IDC_STATIC_LOGIN_PWD };
	for (int i = 0; i < sizeof(uStcs) / sizeof(UINT); i++) {
		if(m_bReGetCode && uStcs[i] == IDC_STATIC_REMAINSECENDSTIP) {
			continue;
		}
		if (!m_bReGetCode && uStcs[i] == IDC_STATIC_REGETCODENOW) {
			continue;
		}
		CWnd* p = GetDlgItem(uStcs[i]);
	
			CString cs;
			p->GetWindowText(cs);
			CRect rc;
			p->GetWindowRect(&rc);
			ScreenToClient(&rc);

			int left = rc.left;
			Color clr = pSkinMgr->m_clrText129;
			float font_size = 12 * 0.75f;
			BOOL bBold = FALSE;
			IPDF_DIBitmap* pBmp = NULL;
			if (uStcs[i] == IDC_STATIC_BACK) {
				pBmp = m_pBmpBack;
			}else if (uStcs[i] == IDC_STATIC_REGETCODENOW) {
				pBmp = m_pBmpReGetCode;
			}
			if (uStcs[i] == IDC_STATIC_TITLE || uStcs[i] == IDC_STATIC_TIP2) {
				font_size = 14 * 0.75f;
				bBold = TRUE;
				clr = (uStcs[i] == IDC_STATIC_TIP2) ? pSkinMgr->m_clrText129 : pSkinMgr->m_clrText36;
			}
			else if (uStcs[i] == IDC_STATIC_BACK || uStcs[i] == IDC_STATIC_REGETCODENOW) {
				clr = pSkinMgr->m_clrDlgEditBorderHov;
			}if (m_bLoginPwdHov && uStcs[i] == IDC_STATIC_LOGIN_PWD) {
				clr = pSkinMgr->m_clrDlgEditBorderHov;
			}
			if (uStcs[i] == IDC_STATIC_REGETCODENOW && m_bReGetCode) {
				CRect rc2;
				GetDlgItem(IDC_STATIC_REMAINSECENDSTIP)->GetWindowRect(&rc2);
				ScreenToClient(&rc2);
				rc = rc2;
			}
			int nBmpW = 0;
			int wT = 0, hT = 0;
			int nSpace = 0;
			CSkinMgr::MeasureText(g, cs, pSkinMgr->m_csFontMain, font_size,
				bBold ? FontStyleBold : FontStyleRegular, wT, hT);
			if (pBmp) {
				nBmpW = pBmp->GetWidth();
				nSpace = 8;
				
				IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
				pWinDC->Attach(memDC.GetSafeHdc());
				int top = rc.top + (rc.Height() - pBmp->GetHeight()) / 2;
				pWinDC->SetDIBits(pBmp, left, top);
				pWinDC->Release();
				left += (nBmpW + nSpace);
			}
			
			RectF rf; rf.X = left; rf.Width = rc.Width()-left; rf.Y = rc.top; rf.Height = rc.Height();
			CSkinMgr::DrawText(g, cs, rf, FALSE, TRUE, (uStcs[i] == IDC_STATIC_TIP) ? FALSE : TRUE,
				clr, pSkinMgr->m_csFontMain, font_size, bBold ? FontStyleBold : FontStyleRegular);

			CRect rcBtn = CRect(rc.left, rc.top, rc.left + nBmpW + nSpace + wT, rc.bottom);
			if (uStcs[i] == IDC_STATIC_BACK) {
				m_rcBack = rcBtn;
			}
			else if (uStcs[i] == IDC_STATIC_REGETCODENOW && m_bReGetCode) {
				m_rcReGetCode = rcBtn;
			}
			else if (uStcs[i] == IDC_STATIC_LOGIN_PWD) {
				m_rcAccountPwd = rcBtn;
			}
	
	}
	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	memBmp.DeleteObject();
	memDC.DeleteDC();
}
BOOL CVeriyCodeDlg::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;
}
void CVeriyCodeDlg::OnTimer(UINT_PTR nIDEvent)
{
	if (nIDEvent == TIMER_LEAVE_SECENDS) {
		m_nRemainSecends--;
		if (0 == m_nRemainSecends) {
			KillTimer(TIMER_LEAVE_SECENDS);
			CRect rc;
			GetDlgItem(IDC_STATIC_REMAINSECENDSTIP)->GetWindowRect(&rc);
			ScreenToClient(&rc);
			CRect rc2;
			GetDlgItem(IDC_STATIC_REGETCODENOW)->GetWindowRect(&rc2);
			ScreenToClient(&rc2);
			m_bReGetCode = TRUE;
			CRect rcInv;
			rcInv.UnionRect(rc, rc2);
			rcInv.InflateRect(2, 2);
			InvalidateRect(rcInv);
		}
		CString csSecs;
		csSecs.Format(m_csRemainSecFormat, m_nRemainSecends);
		SetDlgItemText(IDC_STATIC_REMAINSECENDSTIP, csSecs);
		CRect rc;
		GetDlgItem(IDC_STATIC_REMAINSECENDSTIP)->GetWindowRect(&rc);
		ScreenToClient(&rc);
		InvalidateRect(rc);
	}
}

void CVeriyCodeDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
	m_ptLBtnDown = point;
	CDialogEx::OnLButtonDown(nFlags, point);
}
void CVeriyCodeDlg::OnLButtonUp(UINT nFlags, CPoint point)
{
	CDialogEx::OnLButtonUp(nFlags, point);
	if (m_rcBack.PtInRect(point) && m_rcBack.PtInRect(m_ptLBtnDown)) {
		OnStnClickedBack();
	}else if (m_rcAccountPwd.PtInRect(point) && m_rcAccountPwd.PtInRect(m_ptLBtnDown)) {
		OnStnClickedLoginPwd();
	}else if (m_bReGetCode && m_rcReGetCode.PtInRect(point) && m_rcReGetCode.PtInRect(m_ptLBtnDown)) {
		m_bReGetCode = FALSE;
		OnStnClickedReGetCode();
	}

}
void CVeriyCodeDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	BOOL b = m_bLoginPwdHov;
	m_bLoginPwdHov = m_rcAccountPwd.PtInRect(point);
	if (b != m_bLoginPwdHov) {
		InvalidateRect(m_rcAccountPwd);
	}
	if (m_bLoginPwdHov || m_rcBack.PtInRect(point) || m_rcReGetCode.PtInRect(point)) {
		::SetCursor(::LoadCursor(NULL, IDC_HAND));
	}
	else {
		::SetCursor(::LoadCursor(NULL, IDC_ARROW));
	}
	CDialogEx::OnMouseMove(nFlags, point);
}

HBRUSH CVeriyCodeDlg::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
{
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CRect rcClient;
	pWnd->GetClientRect(rcClient);
	if (nCtlColor == CTLCOLOR_STATIC) {
		pDC->FillSolidRect(rcClient, pSkinMgr->m_clrDlgBg.ToCOLORREF());
	}
	else if (nCtlColor == CTLCOLOR_EDIT) {
		pDC->SetTextColor(pSkinMgr->m_clrDlgEditText.ToCOLORREF());
		pDC->SetBkColor(pSkinMgr->m_clrDlgEditBg.ToCOLORREF());
		return pSkinMgr->ApplyDlgField(pDC, pWnd->IsWindowEnabled());

	}
	if (NULL == m_hBgBrush) {
		m_hBgBrush = ::CreateSolidBrush(pSkinMgr->m_clrDlgBg.ToCOLORREF());
	}
	return m_hBgBrush;
}
LRESULT CVeriyCodeDlg::OnThemeChanged(WPARAM , LPARAM )
{
	if (m_hBgBrush) {
		::DeleteObject(m_hBgBrush);
		m_hBgBrush = NULL;
	}
	RedrawWindow(NULL, NULL, RDW_INVALIDATE | RDW_ALLCHILDREN | RDW_UPDATENOW);
	return 0;
}

void CVeriyCodeDlg::OnStnClickedBack()
{
	this->ShowWindow(SW_HIDE);
	KillTimer(TIMER_LEAVE_SECENDS);
	m_nRemainSecends = 180;
	

	CAmdLoginHost* pParent = m_pHost;
	if (pParent) {
		pParent->OnVCodeBack();
	}
}
void CVeriyCodeDlg::OnStnClickedReGetCode()
{
	KillTimer(TIMER_LEAVE_SECENDS);
	m_bReGetCode = FALSE;
	CAmdLoginHost* pParent = m_pHost;
	if (pParent) {
		pParent->GotoVCode();
	}
	m_nRemainSecends = 180;
	SetTimer(TIMER_LEAVE_SECENDS, 1000, NULL);
	
	



















}
void CVeriyCodeDlg::OnStnClickedLoginPwd()
{
	this->ShowWindow(SW_HIDE);
	CAmdLoginHost* pParent = m_pHost;
	if (pParent) {
		pParent->GotoPwdUI();
	}
}
void CVeriyCodeDlg::OnEditChange_Code1()
{
	CString cs;
	m_editCode1.GetWindowText(cs);
	if (cs.IsEmpty()) {
		return;
	}
	m_editCode2.SetFocus();
	m_editCode2.SetSel(0);
}
void CVeriyCodeDlg::OnEditChange_Code2()
{
	CString cs;
	m_editCode2.GetWindowText(cs);
	if (cs.IsEmpty()) {
		m_editCode1.SetFocus();
		m_editCode1.SetSel(1);
		return;
	}
	m_editCode3.SetFocus();
	m_editCode3.SetSel(0);
}
void CVeriyCodeDlg::OnEditChange_Code3()
{
	CString cs;
	m_editCode3.GetWindowText(cs);
	if (cs.IsEmpty()) {
		m_editCode2.SetFocus();
		m_editCode2.SetSel(1);
		return;
	}
	m_editCode4.SetFocus();
	m_editCode4.SetSel(0);
}

void CVeriyCodeDlg::OnEditChange_Code4()
{
	CString cs;
	m_editCode4.GetWindowText(cs);
	if (cs.IsEmpty()) {
		m_editCode3.SetFocus();
		m_editCode3.SetSel(1);
		return;
	}
	m_editCode5.SetFocus();
	m_editCode5.SetSel(0);
}
void CVeriyCodeDlg::OnEditChange_Code5()
{
	CString cs;
	m_editCode5.GetWindowText(cs);
	if (cs.IsEmpty()) {
		m_editCode4.SetFocus();
		m_editCode4.SetSel(1);
		return;
	}

	
	
	if (m_bLoggingIn) {
		return;
	}

	CString csCode;
	m_editCode1.GetWindowText(csCode);
	cs = L"";
	m_editCode2.GetWindowText(cs);
	csCode += cs;

	cs = L"";
	m_editCode3.GetWindowText(cs);
	csCode += cs;

	cs = L"";
	m_editCode4.GetWindowText(cs);
	csCode += cs;

	cs = L"";
	m_editCode5.GetWindowText(cs);
	csCode += cs;

	if (csCode.GetLength() < 5) {
		return;
	}

	KillTimer(TIMER_LEAVE_SECENDS);

	
	
	m_bLoggingIn = TRUE;
	ShowLoading(TRUE);

	if (m_pHost == NULL ||
	    !m_pHost->BeginLogin(kAmdAuthVerifyCode, this, m_csAccount, csCode)) {
		
		ShowLoading(FALSE);
		m_bLoggingIn = FALSE;
	}
	
	
}

LRESULT CVeriyCodeDlg::OnAuthBusyEnd(WPARAM , LPARAM )
{
	EndLoginBusy();
	return 0;
}

void CVeriyCodeDlg::EndLoginBusy()
{
	if (!::IsWindow(GetSafeHwnd())) {
		return;   
	}

	ShowLoading(FALSE);

	
	
	
	
	m_bLoggingIn = TRUE;
	for (int i = 0; i < 5; ++i) {
		CWnd* pEdit = GetDlgItem(IDC_EDIT_CODE1 + i);
		if (pEdit != NULL && ::IsWindow(pEdit->GetSafeHwnd())) {
			pEdit->EnableWindow(TRUE);
		}
	}
	m_bLoggingIn = FALSE;
}

void CVeriyCodeDlg::ResetAfterDeadCode()
{
	if (!::IsWindow(GetSafeHwnd())) {
		return;
	}

	
	
	const BOOL bOld = m_bLoggingIn;
	m_bLoggingIn = TRUE;   
	m_editCode1.SetWindowText(L"");
	m_editCode2.SetWindowText(L"");
	m_editCode3.SetWindowText(L"");
	m_editCode4.SetWindowText(L"");
	m_editCode5.SetWindowText(L"");
	m_bLoggingIn = bOld;

	if (::IsWindow(m_editCode1.GetSafeHwnd())) {
		m_editCode1.SetFocus();
	}
	m_nRemainSecends = 180;
	KillTimer(TIMER_LEAVE_SECENDS);
	SetTimer(TIMER_LEAVE_SECENDS, 1000, NULL);
	m_bReGetCode = TRUE;
	Invalidate();
}
void CVeriyCodeDlg::ShowLoading(BOOL bShow)
{
	if (!bShow) {
		if (m_pLoadindWnd) {
			
			
			if (::IsWindow(m_pLoadindWnd->GetSafeHwnd())) {
				m_pLoadindWnd->ShowWindow(SW_HIDE);
				m_pLoadindWnd->DestroyWindow();
			}
			
			delete m_pLoadindWnd;
			m_pLoadindWnd = NULL;
		}
		return;
	}
	if (!::IsWindow(GetSafeHwnd())) {
		return;   
	}
	if (NULL == m_pLoadindWnd) {
		CRect rcClient;
		this->GetClientRect(rcClient);
		int w = 120;
		int h = 120;
		int left = (rcClient.Width() - w) / 2;
		int top = (rcClient.Height() - h) / 2;
		m_pLoadindWnd = new CAmdEdt_LoadingWnd(PROG_MODE_LOADING);
		m_pLoadindWnd->Create(NULL, NULL, WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN,
			CRect(left, top, left + w, top + h), this, 0);

	}
	m_pLoadindWnd->ShowWindow(SW_SHOW);
}





IMPLEMENT_DYNAMIC(CAccountPwdDlg, CDialogEx)

CAccountPwdDlg::CAccountPwdDlg(CWnd* pParent )
	: CDialogEx(IDD, pParent)
{
	m_pLoadindWnd = NULL;
	m_pBmpBack = NULL;
	m_hBgBrush = NULL;
	m_bLoginCodeHov = FALSE;
	m_pHost = NULL;
	m_bLoggingIn = FALSE;
}

CAccountPwdDlg::~CAccountPwdDlg()
{
	if (m_fontTip.GetSafeHandle()) {
		m_fontTip.DeleteObject();
	}
	if (m_pLoadindWnd) {
		m_pLoadindWnd->DestroyWindow();
		delete m_pLoadindWnd;
		m_pLoadindWnd = NULL;
	}
	if (m_pBmpBack) {
		m_pBmpBack->Release();
	}
	if (m_hBgBrush) {
		DeleteObject(m_hBgBrush);
	}
}

void CAccountPwdDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);




	DDX_Control(pDX, IDC_EDIT_PWD, m_edtPwd);
	DDX_Control(pDX, IDC_BTN_LOGIN, m_btnLogin);
}


BEGIN_MESSAGE_MAP(CAccountPwdDlg, CDialogEx)
	ON_MESSAGE(WM_AMD_THEME_CHANGED, &CAccountPwdDlg::OnThemeChanged)
	ON_WM_CTLCOLOR()
	ON_WM_TIMER()
	ON_WM_PAINT()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_WM_ERASEBKGND()



ON_BN_CLICKED(IDC_BTN_LOGIN, &CAccountPwdDlg::OnBnClickedLogin)
ON_EN_CHANGE(IDC_EDIT_PWD, &CAccountPwdDlg::OnEditChange_Pwd)
ON_MESSAGE(WM_APP_AUTH_BUSY_END, &CAccountPwdDlg::OnAuthBusyEnd)
END_MESSAGE_MAP()

BOOL CAccountPwdDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	
	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));
	
	CSkinMgr::SetDlgOkCancelBtnsColor(&m_btnLogin, NULL);
	m_edtPwd.SetPasswordChar(0x26AB);
	m_edtPwd.SetTipID(IDS_ACCOUNT_PWD_TIP);

	UINT uStcs[] = { IDC_STATIC_BACK,IDC_STATIC_PWD,IDC_STATIC_FORGETPWD,IDC_STATIC_LOGIN_VCODE };
	for (int i = 0; i < sizeof(uStcs) / sizeof(UINT); i++) {
		GetDlgItem(uStcs[i])->ShowWindow(SW_HIDE);
	}
	m_pBmpBack = CSkinMgr::Get()->LoadPDFPage(IDR_PDF_LOGIN_ICONS, ICON_LOGINDLG_BACK, 16, 16);
	m_btnLogin.EnableWindow(FALSE);
	









	return TRUE;  
				  
}
void CAccountPwdDlg::OnPaint()
{
	CPaintDC dc(this);
	CRect rcClient;
	GetClientRect(&rcClient);
	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(&dc, rcClient.Width(), rcClient.Height());
	memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);
	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CSkinMgr::FilleRect(g, rcClient, pSkinMgr->m_clrDlgBg);

	UINT uEdts[] = { IDC_EDIT_PWD };
	for (int i = 0; i < sizeof(uEdts) / sizeof(UINT); i++) {
		CRect rc;
		GetDlgItem(uEdts[i])->GetWindowRect(&rc);
		ScreenToClient(&rc);
		rc.InflateRect(2, 2);
		rc.top -= 4;

		CSkinMgr::DrawRoundRect(g, rc, 6, 1, pSkinMgr->m_clrDlgEditBorder, TRUE, pSkinMgr->m_clrDlgBg);
	}

	UINT uStcs[] = { IDC_STATIC_BACK,IDC_STATIC_PWD,IDC_STATIC_FORGETPWD,IDC_STATIC_LOGIN_VCODE };
	for (int i = 0; i < sizeof(uStcs) / sizeof(UINT); i++) {
		CWnd* p = GetDlgItem(uStcs[i]);
		CString cs;
		p->GetWindowText(cs);
		CRect rc;
		p->GetWindowRect(&rc);
		ScreenToClient(&rc);

		int left = rc.left;
		Color clr = pSkinMgr->m_clrText129;
		float font_size = 12 * 0.75f;
	
		IPDF_DIBitmap* pBmp = NULL;
		if (uStcs[i] == IDC_STATIC_BACK) {
			pBmp = m_pBmpBack;
		}
		if (uStcs[i] == IDC_STATIC_PWD) {
			
			
			clr = pSkinMgr->m_clrText36;
		}
		else if (uStcs[i] == IDC_STATIC_BACK || uStcs[i] == IDC_STATIC_FORGETPWD) {
			clr = pSkinMgr->m_clrDlgEditBorderHov;
		}if (m_bLoginCodeHov && uStcs[i] == IDC_STATIC_LOGIN_VCODE) {
			clr = pSkinMgr->m_clrDlgEditBorderHov;
		}
		
		int nBmpW = 0;
		int wT = 0, hT = 0;
		int nSpace = 0;
		CSkinMgr::MeasureText(g, cs, pSkinMgr->m_csFontMain, font_size,
			FontStyleRegular, wT, hT);
		if (pBmp) {
			nBmpW = pBmp->GetWidth();
			nSpace = 8;
			
			IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
			pWinDC->Attach(memDC.GetSafeHdc());
			int top = rc.top + (rc.Height() - pBmp->GetHeight()) / 2;
			pWinDC->SetDIBits(pBmp, left, top);
			pWinDC->Release();
			left += (nBmpW + nSpace);
		}
		BOOL bRightAlign = (IDC_STATIC_FORGETPWD == uStcs[i]);
		if (bRightAlign) {
			left = rc.right - wT - nSpace - nBmpW;
			rc.left = left;
		}
		RectF rf; rf.X = left; rf.Width = bRightAlign ? wT : rc.Width() - left; rf.Y = rc.top; rf.Height = rc.Height();
		CSkinMgr::DrawText(g, cs, rf, FALSE, FALSE, TRUE,
			clr, pSkinMgr->m_csFontMain, font_size, FontStyleRegular, bRightAlign);

		CRect rcBtn = CRect(rc.left, rc.top, rc.left + nBmpW + nSpace + wT, rc.bottom);
		if (uStcs[i] == IDC_STATIC_BACK) {
			m_rcBack = rcBtn;
		}
		else if (uStcs[i] == IDC_STATIC_FORGETPWD ) {
			m_rcForgetPwd = rcBtn;
		}
		else if (uStcs[i] == IDC_STATIC_LOGIN_VCODE) {
			m_rcLoginVCode = rcBtn;
		}
	}
	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	memBmp.DeleteObject();
	memDC.DeleteDC();
}

HBRUSH CAccountPwdDlg::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
{
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CRect rcClient;
	pWnd->GetClientRect(rcClient);
	if (nCtlColor == CTLCOLOR_STATIC) {
		pDC->FillSolidRect(rcClient, pSkinMgr->m_clrDlgBg.ToCOLORREF());
	}
	else if (nCtlColor == CTLCOLOR_EDIT) {
		pDC->SetTextColor(pSkinMgr->m_clrDlgEditText.ToCOLORREF());
		pDC->SetBkColor(pSkinMgr->m_clrDlgEditBg.ToCOLORREF());
		return pSkinMgr->ApplyDlgField(pDC, pWnd->IsWindowEnabled());

	}
	if (NULL == m_hBgBrush) {
		m_hBgBrush = ::CreateSolidBrush(pSkinMgr->m_clrDlgBg.ToCOLORREF());
	}
	return m_hBgBrush;
}
LRESULT CAccountPwdDlg::OnThemeChanged(WPARAM , LPARAM )
{
	if (m_hBgBrush) {
		::DeleteObject(m_hBgBrush);
		m_hBgBrush = NULL;
	}
	RedrawWindow(NULL, NULL, RDW_INVALIDATE | RDW_ALLCHILDREN | RDW_UPDATENOW);
	return 0;
}

void CAccountPwdDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
	m_ptLBtnDown = point;
	CDialogEx::OnLButtonDown(nFlags, point);
}
void CAccountPwdDlg::OnLButtonUp(UINT nFlags, CPoint point)
{
	CDialogEx::OnLButtonUp(nFlags, point);
	if (m_rcBack.PtInRect(point) && m_rcBack.PtInRect(m_ptLBtnDown)) {
		OnStnClickedBack();
	}
	else if (m_rcForgetPwd.PtInRect(point) && m_rcForgetPwd.PtInRect(m_ptLBtnDown)) {
		OnStnClickedForgetPwd();
	}
	else if (m_rcLoginVCode.PtInRect(point) && m_rcLoginVCode.PtInRect(m_ptLBtnDown)) {
		
		OnStnClickedLoginCode();
	}

}
void CAccountPwdDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	BOOL b = m_bLoginCodeHov;
	m_bLoginCodeHov = m_rcLoginVCode.PtInRect(point);
	if (b != m_bLoginCodeHov) {
		InvalidateRect(m_rcLoginVCode);
	}
	if (m_bLoginCodeHov || m_rcBack.PtInRect(point) || m_rcForgetPwd.PtInRect(point)) {
		::SetCursor(::LoadCursor(NULL, IDC_HAND));
	}
	else {
		::SetCursor(::LoadCursor(NULL, IDC_ARROW));
	}
	CDialogEx::OnMouseMove(nFlags, point);
}
BOOL CAccountPwdDlg::PreTranslateMessage(MSG* pMsg)
{
	
	if (WM_SYSKEYDOWN == pMsg->message && pMsg->wParam == VK_MENU) {
		return TRUE;
	}

	if (pMsg->message == WM_KEYDOWN) {
		if (pMsg->wParam == VK_RETURN) {
			OnBnClickedLogin();
			return TRUE;
		}

	}

	return CDialogEx::PreTranslateMessage(pMsg);
}
void CAccountPwdDlg::OnStnClickedForgetPwd()
{

}
void CAccountPwdDlg::OnOK()
{
	OnBnClickedLogin();
}
void CAccountPwdDlg::OnBnClickedLogin() {
	
	if (m_bLoggingIn) {
		return;
	}

	CString csPwd;
	m_edtPwd.GetWindowText(csPwd);
	if (csPwd.IsEmpty()) {
		return;
	}

	
	m_bLoggingIn = TRUE;
	m_btnLogin.StartPlayCarton(300);
	m_btnLogin.EnableWindow(FALSE);
	m_edtPwd.EnableWindow(FALSE);

	if (m_pHost == NULL ||
	    !m_pHost->BeginLogin(kAmdAuthLoginPwd, this, m_csAccount, csPwd)) {
		
		EndLoginBusy();
	}
	
	
}

LRESULT CAccountPwdDlg::OnAuthBusyEnd(WPARAM , LPARAM )
{
	EndLoginBusy();
	return 0;
}

void CAccountPwdDlg::EndLoginBusy()
{
	if (!::IsWindow(GetSafeHwnd())) {
		return;
	}

	if (::IsWindow(m_btnLogin.GetSafeHwnd())) {
		m_btnLogin.StopPlayCarton();
		m_btnLogin.EnableWindow(TRUE);
	}

	
	
	m_bLoggingIn = TRUE;
	if (::IsWindow(m_edtPwd.GetSafeHwnd())) {
		m_edtPwd.EnableWindow(TRUE);
	}
	m_bLoggingIn = FALSE;
}
BOOL CAccountPwdDlg::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;
}
void CAccountPwdDlg::OnEditChange_Pwd()
{
	CString csPwd;
	m_edtPwd.GetWindowText(csPwd);
	
	m_btnLogin.EnableWindow(!csPwd.IsEmpty() && !m_bLoggingIn);
}
void CAccountPwdDlg::OnStnClickedBack()
{
	this->ShowWindow(SW_HIDE);
	CAmdLoginHost* pParent = m_pHost;
	if (pParent) {
		pParent->OnPwdBack();
	}
}

void CAccountPwdDlg::OnStnClickedLoginCode()
{
	this->ShowWindow(SW_HIDE);
	CAmdLoginHost* pParent = m_pHost;
	if (pParent) {
		pParent->GotoVCode();
	}
}

void CAccountPwdDlg::ShowLoading(BOOL bShow)
{
	if (!bShow) {
		if (m_pLoadindWnd) {
			
			if (::IsWindow(m_pLoadindWnd->GetSafeHwnd())) {
				m_pLoadindWnd->ShowWindow(SW_HIDE);
				m_pLoadindWnd->DestroyWindow();
			}
			delete m_pLoadindWnd;
			m_pLoadindWnd = NULL;
		}
		return;
	}
	if (!::IsWindow(GetSafeHwnd())) {
		return;
	}
	if (NULL == m_pLoadindWnd) {
		CRect rcClient;
		this->GetClientRect(rcClient);
		int w = 120;
		int h = 120;
		int left = (rcClient.Width() - w) / 2;
		int top = (rcClient.Height() - h) / 2;
		m_pLoadindWnd = new CAmdEdt_LoadingWnd(PROG_MODE_LOADING);
		m_pLoadindWnd->Create(NULL, NULL, WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN,
			CRect(left, top, left + w, top + h), this, 0);

	}
	m_pLoadindWnd->ShowWindow(SW_SHOW);
}





IMPLEMENT_DYNAMIC(CAccount_BindPhoneDlg, CDialogEx)

CAccount_BindPhoneDlg::CAccount_BindPhoneDlg(CWnd* pParent )
	: CDialogEx(IDD_VERIFYCODE, pParent)
{
	
	m_nRemainSecends = 0;
	m_pHost = NULL;   
}

CAccount_BindPhoneDlg::~CAccount_BindPhoneDlg()
{
	if (m_fontItem.GetSafeHandle()) {
		m_fontItem.DeleteObject();
	}
	if (m_fontBanner.GetSafeHandle()) {
		m_fontBanner.DeleteObject();
	}
	if (m_fontTitle.GetSafeHandle()) {
		m_fontTitle.DeleteObject();
	}
	






}

void CAccount_BindPhoneDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_STATIC_SENDVCODE, m_stcSendVCode);
	DDX_Control(pDX, IDC_EDIT_ACCOUNT, m_edtPhone);
	DDX_Control(pDX, IDC_EDIT_VCODE, m_edtVCode);
	DDX_Control(pDX, IDC_BTN_BIND, m_btnBind);
}


BEGIN_MESSAGE_MAP(CAccount_BindPhoneDlg, CDialogEx)
	ON_WM_CTLCOLOR()
	ON_WM_TIMER()
	ON_WM_PAINT()
	ON_WM_ERASEBKGND()
	ON_STN_CLICKED(IDC_STATIC_SENDVCODE, &CAccount_BindPhoneDlg::OnBnClickedVCode)
	
	ON_BN_CLICKED(IDC_BTN_BIND, &CAccount_BindPhoneDlg::OnBnClickedBinding)
	ON_EN_CHANGE(IDC_EDIT_VCODE, &CAccount_BindPhoneDlg::OnEditChange_VCode)
	ON_EN_CHANGE(IDC_EDIT_ACCOUNT, &CAccount_BindPhoneDlg::OnEditChange_Account)
END_MESSAGE_MAP()

BOOL CAccount_BindPhoneDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	
	
	
	

	
	
	

	GetDlgItem(IDC_STATIC_NOCORRECT_TIP)->ShowWindow(SW_HIDE);
	m_stcSendVCode.SetColors(CSkinMgr::Get()->m_clrDlgBg.ToCOLORREF(), CSkinMgr::Get()->m_clrDlgBg.ToCOLORREF(), CSkinMgr::Get()->m_clrDlgBg.ToCOLORREF());
	m_stcSendVCode.SetTextColors(CSkinMgr::Get()->m_clrText129.ToCOLORREF(), CSkinMgr::Get()->m_clrAccent.ToCOLORREF(), CSkinMgr::Get()->m_clrText129.ToCOLORREF());
	m_stcSendVCode.SetTextAlign(DT_LEFT);
	m_stcSendVCode.EnableWindow(FALSE);
	m_edtVCode.EnableWindow(FALSE);
	m_btnBind.SetColors(CLR_DLG_OK_NORMAL, CLR_DLG_OK_HOVER, CLR_DLG_OK_DISABLE);
	m_btnBind.SetTextColors(CLR_DLG_OK_TEXT_NORMAL, CLR_DLG_OK_TEXT_HOVER, CLR_DLG_OK_TEXT_DISABLE);




	CFont* pFont = this->GetFont();
	LOGFONT lf;
	pFont->GetLogFont(&lf);
	lf.lfHeight = 24;
	lf.lfWeight = FW_BOLD;
	m_fontTitle.CreateFontIndirect(&lf);
	lf.lfHeight = 16;
	lf.lfWeight = FW_NORMAL;
	m_fontItem.CreateFontIndirect(&lf);
	lf.lfHeight = 18;
	lf.lfWeight = FW_BOLD;
	m_fontBanner.CreateFontIndirect(&lf);

	m_edtPhone.SetFont(&m_fontItem);
	m_edtPhone.SetTipID(IDS_BIND_PHONE_TIP);
	m_edtVCode.SetFont(&m_fontItem);
	
	
	return TRUE;  
				  
}


HBRUSH CAccount_BindPhoneDlg::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);
	UINT uID = pWnd->GetDlgCtrlID();
	CRect rcClient;
	pWnd->GetClientRect(rcClient);
	if (nCtlColor == CTLCOLOR_STATIC) {
		pDC->FillSolidRect(rcClient, CSkinMgr::Get()->m_clrDlgBg.ToCOLORREF());
		
		if (uID == IDC_STATIC_TITLE) {
			pDC->SelectObject(&m_fontTitle);
		}
		else if (uID == IDC_STATIC_BANNER) {
			pDC->SetTextColor(CLR_DLG_OK_NORMAL);
			pDC->SelectObject(&m_fontBanner);
		}
		else if (uID == IDC_STATIC_TITLE1
			|| uID == IDC_STATIC_TITLE2
			|| uID == IDC_STATIC_TITLE3
			|| uID == IDC_STATIC_TITLE4
			|| uID == IDC_STATIC_TITLE5
			|| uID == IDC_STATIC_BANNER2) {
			pDC->SelectObject(&m_fontItem);
			if (uID == IDC_STATIC_BANNER2) {
				pDC->SetTextColor(CLR_DLG_OK_NORMAL);
			}
		}
	}
	
	return (HBRUSH)::GetStockObject(WHITE_BRUSH);
	
}
void CAccount_BindPhoneDlg::OnPaint()
{
	CPaintDC dc(this);
	CRect rcClient;
	GetClientRect(&rcClient);
	dc.FillSolidRect(rcClient, CSkinMgr::Get()->m_clrDlgEditBg.ToCOLORREF());
}
void CAccount_BindPhoneDlg::OnOK()
{
	OnBnClickedBinding();
}
void CAccount_BindPhoneDlg::OnBnClickedBinding()
{
	AfxMessageBox(L"该功能在当前版本不可用。");
}

void CAccount_BindPhoneDlg::OnEditChange_VCode()
{
	CString csTitle;
	m_edtVCode.GetWindowText(csTitle);
	m_btnBind.EnableWindow(csTitle.GetLength() >= 5);
}
void CAccount_BindPhoneDlg::OnEditChange_Account()
{
	CString csTitle;
	m_edtPhone.GetWindowText(csTitle);
	csTitle.Trim();
	m_stcSendVCode.EnableWindow(csTitle.GetLength() == 11);
	
}
void CAccount_BindPhoneDlg::OnBnClickedVCode()
{
	AfxMessageBox(L"该功能在当前版本不可用。");
}




























BOOL CAccount_BindPhoneDlg::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;
}
void CAccount_BindPhoneDlg::OnTimer(UINT_PTR nIDEvent)
{
	if (nIDEvent == TIMER_LEAVE_SECENDS) {
		m_nRemainSecends--;
		if (0 == m_nRemainSecends) {
			KillTimer(TIMER_LEAVE_SECENDS);
			m_stcSendVCode.EnableWindow(TRUE);
			m_stcSendVCode.SetWindowTextW(L"获取验证码");
		}
		else {
			CString csSecs;
			csSecs.Format(L"%d s", m_nRemainSecends);
			SetDlgItemText(IDC_STATIC_SENDVCODE, csSecs);
		}
		
	}
}

