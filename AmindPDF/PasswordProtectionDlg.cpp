


#include "pch.h"
#include "AmindPDF.h"
#include "PasswordProtectionDlg.h"
#include "afxdialogex.h"
#include "Amd_Language.h"
#include "Utilities.h"

#include "online/online.h"
#include "ui_style.h"
#include "SkinMgr/SkinMgr.h"

#define PSL_ALL_PERMISSION		4294967292
#define PSL_NO_PERMISSION		4294963392
#define PSL_ENCODING_TYPE		PKCS_7_ASN_ENCODING | X509_ASN_ENCODING
#define PSL_SEED_LENGTH			20
#define PSL_PDFKEY_LENGTH		16
#define MIN_RAW_SIZE			50 * 1024 *1024


#define CLR_SECPSUBDLG_BACKGROUND RGB(250,250,250)
#define CLR_SECPSUBDLG_ITEM RGB(128, 128, 128)


IMPLEMENT_DYNAMIC(COpenPwdDlg, CDialogEx)
COpenPwdDlg::COpenPwdDlg(CWnd* pParent )
	: CDialogEx(IDD, pParent)
{
	m_hBg = NULL;
	m_bMin = TRUE;
	m_nMinH = 0;
	m_nMaxH = 0;

	m_pFontItem = NULL;
	m_pFontOpt = NULL;
	m_pFontNote = NULL;

	m_pBmpMaskN = NULL;
	m_pBmpMaskHov = NULL;
	m_pBmpMaskSel = NULL;
	m_pBmpMaskSelHov = NULL;
	m_pBmpOptShow = NULL;
	m_pBmpOptHide = NULL;
	m_bClickMaskBtn = FALSE;
	m_bClickMaskBtn2 = FALSE;
	m_nCipher = ENCRYPT_CIPHER_RC4;
	m_nKeyBytes = 16;
	m_eEncryptFlag = ENCRYPT_NOMETA;
}
COpenPwdDlg::~COpenPwdDlg()
{

}
void COpenPwdDlg::ShowNormal(BOOL bNotifyExpand)
{
	if (!m_bMin) {
		CRect rcThis;
		GetWindowRect(&rcThis);
		GetParent()->ScreenToClient(&rcThis);

		int dy = m_nMinH - m_nMaxH;
		rcThis.bottom = rcThis.top + m_nMinH;
		MoveWindow(&rcThis);
		m_bMin = TRUE;
		if (bNotifyExpand) {
			((CPasswordProtectionDlg*)GetParent())->Expand(dy);
		}
		
	}
	ShowWindow(SW_SHOW);
}
void COpenPwdDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_EDIT_OPENPWD, m_edtPwd);
	DDX_Control(pDX, IDC_BTN_OPENPWD_PIC, m_btnMaskPwd);
	DDX_Control(pDX, IDC_EDIT_OPENPWD_CONFIRM, m_edtConfirm);
	DDX_Control(pDX, IDC_BTN_OPENPWD_PIC_CONFIRM, m_btnMaskConfirm);
	DDX_Control(pDX, IDC_CHCK_ZSB_NO_META, m_btnMetaData);

	DDX_Text(pDX, IDC_EDIT_OPENPWD, m_csOpenPwd);
	DDX_Text(pDX, IDC_EDIT_OPENPWD_CONFIRM, m_csConfirm);
}
BEGIN_MESSAGE_MAP(COpenPwdDlg, CDialogEx)
	
	ON_WM_PAINT()
	ON_WM_CTLCOLOR()
	ON_WM_SIZE()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_WM_KEYDOWN()
	ON_WM_KEYUP()
	ON_MESSAGE(UMSG_COMBO_SEL_CHANGE, OnUserMsgComboSelChange)



END_MESSAGE_MAP()

HBRUSH COpenPwdDlg::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialogEx::OnCtlColor(pDC, pWnd, nCtlColor);
	UINT uID = pWnd->GetDlgCtrlID();
	CRect rcClient;
	pWnd->GetClientRect(rcClient);
	if (nCtlColor == CTLCOLOR_STATIC) {
		pDC->FillSolidRect(rcClient, CSkinMgr::Get()->m_clrDlgBg.ToCOLORREF());
		if (uID == IDC_STATIC_OPENPWD
			|| uID == IDC_STATIC_OPENPWD_CONFIRM
			|| uID == IDC_STATIC_ALGORITHM) {
			pDC->SetTextColor(CLR_SECPSUBDLG_ITEM);
			pDC->SelectObject(m_pFontItem);
		}
	}
	else if (nCtlColor == CTLCOLOR_BTN) {
		if (uID == IDC_CHCK_ZSB_NO_META) {
			pDC->FillSolidRect(rcClient, CSkinMgr::Get()->m_clrDlgBg.ToCOLORREF());
		}
	}
	if (NULL == m_hBg) {
		m_hBg = ::CreateSolidBrush(CSkinMgr::Get()->m_clrDlgBg.ToCOLORREF());
	}

	return m_hBg;
}
void COpenPwdDlg::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);
	
}
void COpenPwdDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
	m_bClickMaskBtn = m_btnMask.IsPtInBtn(point);
	m_bClickMaskBtn2 = m_btnMask2.IsPtInBtn(point);
	if (m_rcOpt.PtInRect(point)) {
		CRect rcThis;
		GetWindowRect(&rcThis);
		GetParent()->ScreenToClient(&rcThis);

		int dy = 0;
		if (m_bMin) {
			rcThis.bottom = rcThis.top + m_nMaxH;
			MoveWindow(&rcThis);
			m_bMin = FALSE;
			dy = m_nMaxH - m_nMinH;
		}
		else {
			rcThis.bottom = rcThis.top + m_nMinH;
			MoveWindow(&rcThis);
			m_bMin = TRUE;
			dy = m_nMinH - m_nMaxH;
		}
		m_btnShowMoreOpt.SetState(m_bMin ? 0 : 2);
		CRect rcInv = m_btnShowMoreOpt.GetRect();
		InvalidateRect(rcInv);
		((CPasswordProtectionDlg*)GetParent())->Expand(dy);
	}
	CDialogEx::OnLButtonDown(nFlags, point);
}
void COpenPwdDlg::OnClickeMask1()
{
	int n = m_btnMask.GetState();
	BOOL bMasked = n < 2;
	if (bMasked) {
		m_edtPwd.SetPasswordChar(0x26AB);
	}
	else {
		m_edtPwd.SetPasswordChar(0);
	}
	m_edtPwd.Invalidate();
}
void COpenPwdDlg::OnClickeMask2()
{
	int n = m_btnMask2.GetState();
	BOOL bMasked = n < 2;
	if (bMasked) {
		m_edtConfirm.SetPasswordChar(0x26AB);
	}
	else {
		m_edtConfirm.SetPasswordChar(0);
	}
	m_edtConfirm.Invalidate();
}
void COpenPwdDlg::OnLButtonUp(UINT nFlags, CPoint point)
{
	BOOL bClickMaskBtn = m_btnMask.IsPtInBtn(point);
	BOOL bClickMaskBtn2 = m_btnMask2.IsPtInBtn(point);
	CRect rcInv;
	if (m_bClickMaskBtn&&bClickMaskBtn) {
		int n = m_btnMask.GetState();
		m_btnMask.SetState((n < 2) ? 2 : 0);
		rcInv = m_btnMask.GetRect();
		OnClickeMask1();
	}
	else if (m_bClickMaskBtn2&& bClickMaskBtn2) {
		int n = m_btnMask2.GetState();
		m_btnMask2.SetState(n < 2  ? 2 : 0);
		rcInv = m_btnMask2.GetRect();
		OnClickeMask2();
	}
	if (!rcInv.IsRectEmpty()) {
		rcInv.InflateRect(2, 2);
		InvalidateRect(rcInv);
	}
	m_bClickMaskBtn = FALSE;
	m_bClickMaskBtn2 = FALSE;
	CDialogEx::OnLButtonUp(nFlags, point);
}
void COpenPwdDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	BOOL bInMaskBtn = m_btnMask.IsPtInBtn(point);
	BOOL bInMaskBtn2 = m_btnMask2.IsPtInBtn(point);

	int n = m_btnMask.GetState();
	CRect rcInv;
	if (bInMaskBtn) {
		if (n == 2) {
			m_btnMask.SetState(3);
			rcInv = m_btnMask.GetRect();
		}
		else if (n == 0) {
			m_btnMask.SetState(1);
			rcInv = m_btnMask.GetRect();
		}
	}
	else {
		if ( n == 3) {
			m_btnMask.SetState(2);
			rcInv = m_btnMask.GetRect();
		}
		else if ( n == 1) {
			m_btnMask.SetState(0);
			rcInv = m_btnMask.GetRect();
		}
	}
	if (!rcInv.IsRectEmpty()) {
		InvalidateRect(rcInv);
	}
	CRect rcInv2;
	n = m_btnMask2.GetState();
	if (bInMaskBtn2) {
		if (n == 2 ) {
			m_btnMask2.SetState(3);
			rcInv2 = m_btnMask.GetRect();
		}
		else if (n == 0 ) {
			m_btnMask2.SetState(1);
			rcInv2 = m_btnMask.GetRect();
		}
	}
	else {
		if (n == 3) {
			m_btnMask2.SetState(2);
			rcInv2 = m_btnMask.GetRect();
		}
		else if (n == 1) {
			m_btnMask2.SetState(0);
			rcInv2 = m_btnMask.GetRect();
		}
	}
	if (!rcInv2.IsRectEmpty()) {
		InvalidateRect(rcInv2);
	}
	CDialogEx::OnMouseMove(nFlags, point);
}
void COpenPwdDlg::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	if (nChar == VK_RETURN) {
		return;
	}
	CDialogEx::OnKeyDown(nChar, nRepCnt, nFlags);
}
void COpenPwdDlg::OnKeyUp(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	if (nChar == VK_RETURN) {
		return;
	}
	CDialogEx::OnKeyUp(nChar, nRepCnt, nFlags);
}
void COpenPwdDlg::DrawEditBound(CDC* pDC, CAmdEdt_Edit& edt, CAmdEdt_ImgBtn& btn)
{
	CRect rcR, rcUp;
	edt.GetWindowRect(&rcR);
	btn.GetWindowRect(&rcUp);
	ScreenToClient(&rcR);
	ScreenToClient(&rcUp);
	CRect rcBound = rcR;
	rcBound.right = rcUp.right;
	rcBound.InflateRect(2, 2);
	pDC->FillSolidRect(&rcBound, CSkinMgr::Get()->m_clrDlgBg.ToCOLORREF());
	{
		
		
		CRgn rgn;
		rgn.CreateRoundRectRgn(rcBound.left, rcBound.top, rcBound.right, rcBound.bottom, 6, 6);
		CBrush br;
		br.CreateSolidBrush(edt.GetBgColor());
		pDC->FillRgn(&rgn, &br);
		br.DeleteObject();
		rgn.DeleteObject();

		CBrush* pOldBr = (CBrush*)pDC->SelectStockObject(NULL_BRUSH);
		CPen pen;
		pen.CreatePen(PS_SOLID, 1, edt.GetBorderColor());
		CPen* pOldPen = pDC->SelectObject(&pen);
		pDC->RoundRect(&rcBound, CPoint(6, 6));
		pDC->SelectObject(pOldPen);
		pDC->SelectObject(pOldBr);
	}
}
void COpenPwdDlg::OnPaint()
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
	
	CSkinMgr::FilleRect(g, rcClient, CSkinMgr::Get()->m_clrDlgBg);
	
	{
		CRect rcSep1;
		GetDlgItem(IDC_STATIC_SEP)->GetWindowRect(&rcSep1);
		ScreenToClient(&rcSep1);
		CPen pen;
		pen.CreatePen(PS_SOLID, 1, CSkinMgr::Get()->m_clrDlgSep.ToCOLORREF());
		CPen* pOldPen = memDC.SelectObject(&pen);
		memDC.MoveTo(rcSep1.left, rcSep1.top + rcSep1.Height() / 2);
		memDC.LineTo(rcSep1.right, rcSep1.top + rcSep1.Height() / 2);
		memDC.SelectObject(m_pFontOpt);
		CRect rcCalc;
		CString csOpt = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_SEC_SUBDLG_MOREOPTS);
		memDC.DrawText(csOpt, &rcCalc, DT_CALCRECT);
		int nArrowW = 16;
		CRect rcText;
		rcText.left = rcSep1.left;
		rcText.right = rcText.left + rcCalc.Width() + nArrowW;
		rcText.top = rcSep1.top;
		rcText.bottom = rcSep1.bottom;
		
		m_rcOpt = rcText;
		
		memDC.FillSolidRect(&rcText, CSkinMgr::Get()->m_clrDlgBg.ToCOLORREF());
		memDC.SetTextColor(RGB(130, 200, 239));
		memDC.DrawText(csOpt, &rcText, DT_LEFT | DT_VCENTER | DT_SINGLELINE);

		
		CRect rcArrow = m_rcOpt;
		rcArrow.left = rcArrow.right - nArrowW+4;
		m_btnShowMoreOpt.SetRect(rcArrow);
	}
	DrawEditBound(&memDC, m_edtPwd, m_btnMaskPwd);
	DrawEditBound(&memDC, m_edtConfirm, m_btnMaskConfirm);
	
	CImgBtn* btns[] = { &m_btnMask, &m_btnMask2, &m_btnShowMoreOpt };
	for (int i = 0; i < sizeof(btns) / sizeof(CImgBtn*); i++) {
		btns[i]->Draw(&memDC);
	}

	
	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);

	memBmp.DeleteObject();
	memDC.DeleteDC();
}




BOOL COpenPwdDlg::GetData(CString& csPwd, int& nCipher, ENCRYPT_FLG& flag)
{
	UpdateData(TRUE);
	if (m_csOpenPwd.IsEmpty()) {
		return FALSE;
	}
	if (!m_csOpenPwd.IsEmpty() && 0 != m_csOpenPwd.Compare(m_csConfirm)) {
	
		return FALSE;
	}
	csPwd = m_csOpenPwd;

	nCipher = ENCRYPT_CIPHER_NONE;
	CAmdEdt_DropItem* pItem = m_cmbAlg.GetCurSel();
	if (pItem) {
		m_nCipher = pItem->GetItemData();
		nCipher = m_nCipher;
		if (nCipher == ENCRYPT_CIPHER_RC4) {
			m_nKeyBytes = 16;
		}
		else if (nCipher == ENCRYPT_CIPHER_AES) {
			m_nKeyBytes = 16;
		}
		else if (nCipher == ENCRYPT_CIPHER_AES2) {
			m_nKeyBytes = 32;
		}
	}
	if (m_btnMetaData.GetCheck() == BST_CHECKED) {
		m_eEncryptFlag = ENCRYPT_ALL;
	}
	else {
		m_eEncryptFlag = ENCRYPT_NOMETA;
	}
	flag = m_eEncryptFlag;
	return TRUE;
}
BOOL COpenPwdDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	CRect rcThis;
	GetWindowRect(&rcThis);
	m_nMaxH = rcThis.Height();
	CRect rcSep;
	GetDlgItem(IDC_STATIC_SEP)->GetWindowRect(&rcSep);
	ScreenToClient(&rcSep);
	m_nMinH = rcSep.bottom;




	GetDlgItem(IDC_STATIC_SEP)->ShowWindow(SW_HIDE);
	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));

	
	
	m_edtPwd.SetVCenterText(FALSE);
	m_edtPwd.SetPasswordChar(0x26AB);
	
	m_edtConfirm.SetVCenterText(FALSE);
	m_edtConfirm.SetPasswordChar(0x26AB);
	
	m_edtPwd.SetParentDrawnBorder();
	m_edtConfirm.SetParentDrawnBorder();
	
	m_btnMetaData.SetBgClr(CSkinMgr::Get()->m_clrDlgBg);
	
	m_cmbAlg.CreateFromArea(IDC_SEC_COMBO_ALGORITHM, IDC_STATIC_ALGORITHM_COMBO, this);
	UINT uIDs[3] = { IDS_SEC_ALG_RC4,IDS_SEC_ALG_AES,IDS_SEC_ALG_AES256 };
	int ciphers[3] = { ENCRYPT_CIPHER_RC4,ENCRYPT_CIPHER_AES ,ENCRYPT_CIPHER_AES2 };
	for (int i = 0; i < sizeof(uIDs) / sizeof(UINT); i++) {
		CString cs = CAmdEdt_LanguageMgr::LoadStringW("AmindPDF", uIDs[i]);
		CAmdEdt_DropItem* pItem = m_cmbAlg.AddString(cs);
		
		int ciphers[] = { ENCRYPT_CIPHER_RC4,ENCRYPT_CIPHER_AES ,ENCRYPT_CIPHER_AES2 };
		pItem->SetItemData((DWORD_PTR)ciphers[i]);
	}
	m_cmbAlg.SetCurSel(m_nCipher- ENCRYPT_CIPHER_NONE);
	GetDlgItem(IDC_STATIC_ALGORITHM_COMBO)->ShowWindow(SW_HIDE);





	m_btnMask.SetBgClr(CSkinMgr::Get()->m_clrDlgEditBg.ToCOLORREF());
	CSkinMgr::Get()->LoadProtectionPaneIcons();
	IPDF_DIBitmap* pIcon = CSkinMgr::Get()->GetProtectionPaneIcons(ICON_PROTECTION_PANE_PWDINVISIBLE);
	IPDF_DIBitmap* pIcon2 = CSkinMgr::Get()->GetProtectionPaneIcons(ICON_PROTECTION_PANE_PWDVISIBLE);

	m_btnMask.SetBmps(pIcon, pIcon, pIcon2, pIcon2);

	m_btnMask2.SetBgClr(CSkinMgr::Get()->m_clrDlgEditBg.ToCOLORREF());
	m_btnMask2.SetBmps(pIcon, pIcon, pIcon2, pIcon2);

	m_btnMask.Show(TRUE);
	m_btnMask2.Show(TRUE);
	
	
	
	CSkinMgr::Get()->LoadProtectionDlgOptionBtnIcon(12, 12, m_pBmpOptShow, m_pBmpOptHide);
	m_btnShowMoreOpt.SetBgClr(CSkinMgr::Get()->m_clrDlgBg.ToCOLORREF());
	m_btnShowMoreOpt.SetBmps(m_pBmpOptShow, NULL, m_pBmpOptHide, NULL);
	m_btnShowMoreOpt.Show(TRUE);

	CRect rcMask, rcMask2;
	m_btnMaskPwd.GetWindowRect(&rcMask);
	ScreenToClient(&rcMask);
	m_btnMaskConfirm.GetWindowRect(&rcMask2);
	ScreenToClient(&rcMask2);
	m_btnMask.SetRect(rcMask);
	m_btnMask2.SetRect(rcMask2);

	m_btnMaskPwd.ShowWindow(SW_HIDE);
	m_btnMaskConfirm.ShowWindow(SW_HIDE);

	m_btnMetaData.LoadColorsFromSkinMgr();
	
	switch (m_eEncryptFlag)
	{
	case ENCRYPT_NOMETA:
	{
		m_btnMetaData.SetCheck(BST_CHECKED);
	}break;
	default:
	{
		m_btnMetaData.SetCheck(BST_UNCHECKED);
	}break;
	}

	UpdateData(FALSE);


	GetDlgItemText(IDC_STATIC_OPENPWD, m_csPwdLabel);
	GetDlgItemText(IDC_STATIC_OPENPWD_CONFIRM, m_csConLabel);
	return TRUE;  
				  
}

BOOL COpenPwdDlg::DestroyWindow()
{


	if (m_hBg) {
		::DeleteObject(m_hBg);
	}
	if (m_pBmpMaskN) {
		m_pBmpMaskN->Release();
	}
	if (m_pBmpMaskHov) {
		m_pBmpMaskHov->Release();
	}
	if (m_pBmpMaskSel) {
		m_pBmpMaskSel->Release();
	}
	if (m_pBmpMaskSelHov) {
		m_pBmpMaskSelHov->Release();
	}
	if (m_pBmpOptShow) {
		m_pBmpOptShow->Release();
	}
	if (m_pBmpOptHide) {
		m_pBmpOptHide->Release();
	}
	return CDialogEx::DestroyWindow();
}

LRESULT COpenPwdDlg::OnUserMsgComboSelChange(WPARAM wParam, LPARAM lParam)
{
	int ctrlID = (int)wParam;
	
	if (ctrlID == IDC_SEC_COMBO_ALGORITHM) {
		CAmdEdt_DropItem* pItem = m_cmbAlg.GetCurSel();
		if (pItem) {
			m_nCipher = m_cmbAlg.GetItemData(pItem);
		}
	}

	return 0;
}
BOOL COpenPwdDlg::PreTranslateMessage(MSG* pMsg)
{
	
	if (pMsg->message == WM_KEYDOWN
		&& (pMsg->wParam == VK_RETURN || pMsg->wParam == VK_ESCAPE)) {
		return FALSE;
	}
	return CDialog::PreTranslateMessage(pMsg);
}


IMPLEMENT_DYNAMIC(CPermPwdDlg, CDialogEx)
CPermPwdDlg::CPermPwdDlg(CWnd* pParent )
	: CDialogEx(IDD, pParent)
{
	m_hBg = NULL;
	m_bMin = TRUE;
	m_nMinH = 0;
	m_nMaxH = 0;

	m_pFontItem = NULL;
	m_pFontOpt = NULL;
	m_pFontNote = NULL;

	m_pBmpMaskN = NULL;
	m_pBmpMaskHov = NULL;
	m_pBmpMaskSel = NULL;
	m_pBmpMaskSelHov = NULL;
	m_pBmpOptShow = NULL;
	m_pBmpOptHide = NULL;
	m_bClickMaskBtn = FALSE;
	m_bClickMaskBtn2 = FALSE;

	m_nCipher = ENCRYPT_CIPHER_RC4;
	m_nKeyBytes = 16;
	m_eEncryptFlag = ENCRYPT_NOMETA;
	m_nPermission = PSL_ALL_PERMISSION;
}
CPermPwdDlg::~CPermPwdDlg()
{

}
void CPermPwdDlg::ShowNormal(BOOL bNotifyExpand)
{
	if (!m_bMin) {
		CRect rcThis;
		GetWindowRect(&rcThis);
		GetParent()->ScreenToClient(&rcThis);

		int dy = m_nMinH - m_nMaxH;
		rcThis.bottom = rcThis.top + m_nMinH;
		MoveWindow(&rcThis);
		m_bMin = TRUE;
		if (bNotifyExpand) {
			((CPasswordProtectionDlg*)GetParent())->Expand(dy);
		}
	}
	ShowWindow(SW_SHOW);
}
void CPermPwdDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_EDIT_PERMPWD, m_edtPwd);
	DDX_Control(pDX, IDC_BTN_PERMPWD_PIC, m_btnMaskPwd);
	DDX_Control(pDX, IDC_EDIT_PERMPWD_CONFIRM, m_edtConfirm);
	DDX_Control(pDX, IDC_BTN_PERMPWD_PIC_CONFIRM, m_btnMaskConfirm);
	DDX_Control(pDX, IDC_CHCK_ZSB_NO_META, m_btnMetaData);
	DDX_Control(pDX, IDC_CHECK_COPY, m_btnCopy);
	DDX_Control(pDX, IDC_CHCK_ZSB_TEXTACCESS, m_btnAccess);

	DDX_Text(pDX, IDC_EDIT_PERMPWD, m_csPermPwd);
	DDX_Text(pDX, IDC_EDIT_PERMPWD_CONFIRM, m_csConfirm);
}
BEGIN_MESSAGE_MAP(CPermPwdDlg, CDialogEx)

	ON_WM_PAINT()
	ON_WM_CTLCOLOR()
	ON_WM_SIZE()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_WM_KEYDOWN()
	ON_WM_KEYUP()
	ON_MESSAGE(UMSG_COMBO_SEL_CHANGE, OnUserMsgComboSelChange)
	
	

END_MESSAGE_MAP()

HBRUSH CPermPwdDlg::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialogEx::OnCtlColor(pDC, pWnd, nCtlColor);
	UINT uID = pWnd->GetDlgCtrlID();
	CRect rcClient;
	pWnd->GetClientRect(rcClient);
	if (nCtlColor == CTLCOLOR_STATIC) {
		pDC->FillSolidRect(rcClient, CSkinMgr::Get()->m_clrDlgBg.ToCOLORREF());
		if (uID == IDC_STATIC_PERMPWD
			|| uID == IDC_STATIC_PERMPWD_CONFIRM
			|| uID == IDC_STATIC_PRINTALLOWED
			|| uID == IDC_STATIC_MODIFYALLOWED
			|| uID == IDC_STATIC_ALGORITHM) {
			pDC->SetTextColor(CLR_SECPSUBDLG_ITEM);
			pDC->SelectObject(m_pFontItem);
		}
	}
	else if (nCtlColor == CTLCOLOR_BTN) {
		if (uID == IDC_CHCK_ZSB_NO_META) {
			pDC->FillSolidRect(rcClient, CSkinMgr::Get()->m_clrDlgBg.ToCOLORREF());
		}
	}
	if (NULL == m_hBg) {
		m_hBg = ::CreateSolidBrush(CSkinMgr::Get()->m_clrDlgBg.ToCOLORREF());
	}

	return m_hBg;
}
void CPermPwdDlg::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);

}
void CPermPwdDlg::OnClickeMask1()
{
	int n = m_btnMask.GetState();
	BOOL bMasked = n < 2;
	if (bMasked) {
		m_edtPwd.SetPasswordChar(0x26AB);
	}
	else {
		m_edtPwd.SetPasswordChar(0);
	}
	m_edtPwd.Invalidate();
}
void CPermPwdDlg::OnClickeMask2()
{
	int n = m_btnMask2.GetState();
	BOOL bMasked = n < 2;
	if (bMasked) {
		m_edtConfirm.SetPasswordChar(0x26AB);
	}
	else {
		m_edtConfirm.SetPasswordChar(0);
	}
	m_edtConfirm.Invalidate();
}
void CPermPwdDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
	m_bClickMaskBtn = m_btnMask.IsPtInBtn(point);
	m_bClickMaskBtn2 = m_btnMask2.IsPtInBtn(point);
	if (m_rcOpt.PtInRect(point)) {
		CRect rcThis;
		GetWindowRect(&rcThis);
		GetParent()->ScreenToClient(&rcThis);

		int dy = 0;
		if (m_bMin) {
			rcThis.bottom = rcThis.top + m_nMaxH;
			MoveWindow(&rcThis);
			m_bMin = FALSE;
			dy = m_nMaxH - m_nMinH;
		}
		else {
			rcThis.bottom = rcThis.top + m_nMinH;
			MoveWindow(&rcThis);
			m_bMin = TRUE;
			dy = m_nMinH - m_nMaxH;
		}
		m_btnShowMoreOpt.SetState(m_bMin ? 0 : 2);
		CRect rcInv = m_btnShowMoreOpt.GetRect();
		InvalidateRect(rcInv);
		((CPasswordProtectionDlg*)GetParent())->Expand(dy);
	}
	CDialogEx::OnLButtonDown(nFlags, point);
}
void CPermPwdDlg::OnLButtonUp(UINT nFlags, CPoint point)
{
	BOOL bClickMaskBtn = m_btnMask.IsPtInBtn(point);
	BOOL bClickMaskBtn2 = m_btnMask2.IsPtInBtn(point);
	CRect rcInv;
	if (m_bClickMaskBtn&&bClickMaskBtn) {
		int n = m_btnMask.GetState();
		m_btnMask.SetState((n < 2) ? 2 : 0);
		rcInv = m_btnMask.GetRect();
		OnClickeMask1();
	}
	else if (m_bClickMaskBtn2&& bClickMaskBtn2) {
		int n = m_btnMask2.GetState();
		m_btnMask2.SetState(n < 2 ? 2 : 0);
		rcInv = m_btnMask2.GetRect();
		OnClickeMask2();
	}
	if (!rcInv.IsRectEmpty()) {
		rcInv.InflateRect(2, 2);
		InvalidateRect(rcInv);
	}
	m_bClickMaskBtn = FALSE;
	m_bClickMaskBtn2 = FALSE;
	CDialogEx::OnLButtonUp(nFlags, point);
}
void CPermPwdDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	BOOL bInMaskBtn = m_btnMask.IsPtInBtn(point);
	BOOL bInMaskBtn2 = m_btnMask2.IsPtInBtn(point);

	int n = m_btnMask.GetState();
	CRect rcInv;
	if (bInMaskBtn) {
		if (n == 2) {
			m_btnMask.SetState(3);
			rcInv = m_btnMask.GetRect();
		}
		else if (n == 0) {
			m_btnMask.SetState(1);
			rcInv = m_btnMask.GetRect();
		}
	}
	else {
		if (n == 3) {
			m_btnMask.SetState(2);
			rcInv = m_btnMask.GetRect();
		}
		else if (n == 1) {
			m_btnMask.SetState(0);
			rcInv = m_btnMask.GetRect();
		}
	}
	if (!rcInv.IsRectEmpty()) {
		InvalidateRect(rcInv);
	}
	CRect rcInv2;
	n = m_btnMask2.GetState();
	if (bInMaskBtn2) {
		if (n == 2) {
			m_btnMask2.SetState(3);
			rcInv2 = m_btnMask.GetRect();
		}
		else if (n == 0) {
			m_btnMask2.SetState(1);
			rcInv2 = m_btnMask.GetRect();
		}
	}
	else {
		if (n == 3) {
			m_btnMask2.SetState(2);
			rcInv2 = m_btnMask.GetRect();
		}
		else if (n == 1) {
			m_btnMask2.SetState(0);
			rcInv2 = m_btnMask.GetRect();
		}
	}
	if (!rcInv2.IsRectEmpty()) {
		InvalidateRect(rcInv2);
	}
	CDialogEx::OnMouseMove(nFlags, point);
}
void CPermPwdDlg::DrawEditBound(CDC* pDC, CAmdEdt_Edit& edt, CAmdEdt_ImgBtn& btn)
{
	CRect rcR, rcUp;
	edt.GetWindowRect(&rcR);
	btn.GetWindowRect(&rcUp);
	ScreenToClient(&rcR);
	ScreenToClient(&rcUp);
	CRect rcBound = rcR;
	rcBound.right = rcUp.right;
	rcBound.InflateRect(2, 2);
	pDC->FillSolidRect(&rcBound, CSkinMgr::Get()->m_clrDlgBg.ToCOLORREF());
	{
		
		
		CRgn rgn;
		rgn.CreateRoundRectRgn(rcBound.left, rcBound.top, rcBound.right, rcBound.bottom, 6, 6);
		CBrush br;
		br.CreateSolidBrush(edt.GetBgColor());
		pDC->FillRgn(&rgn, &br);
		br.DeleteObject();
		rgn.DeleteObject();

		CBrush* pOldBr = (CBrush*)pDC->SelectStockObject(NULL_BRUSH);
		CPen pen;
		pen.CreatePen(PS_SOLID, 1, edt.GetBorderColor());
		CPen* pOldPen = pDC->SelectObject(&pen);
		pDC->RoundRect(&rcBound, CPoint(6, 6));
		pDC->SelectObject(pOldPen);
		pDC->SelectObject(pOldBr);
	}
}
void CPermPwdDlg::OnPaint()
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
	
	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	
	CSkinMgr::FilleRect(g, rcClient, CSkinMgr::Get()->m_clrDlgBg);
	
	{
		CRect rcSep1;
		GetDlgItem(IDC_STATIC_SEP)->GetWindowRect(&rcSep1);
		ScreenToClient(&rcSep1);
		CPen pen;
		pen.CreatePen(PS_SOLID, 1, CSkinMgr::Get()->m_clrDlgSep.ToCOLORREF());
		CPen* pOldPen = memDC.SelectObject(&pen);
		memDC.MoveTo(rcSep1.left, rcSep1.top + rcSep1.Height() / 2);
		memDC.LineTo(rcSep1.right, rcSep1.top + rcSep1.Height() / 2);
		memDC.SelectObject(m_pFontOpt);
		CString csOpt = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_SEC_SUBDLG_MOREOPTS);
		CRect rcCalc;
		memDC.DrawText(csOpt, &rcCalc, DT_CALCRECT);
		int nArrowW = 16;
		CRect rcText;
		rcText.left = rcSep1.left;
		rcText.right = rcText.left + rcCalc.Width() + nArrowW;
		rcText.top = rcSep1.top;
		rcText.bottom = rcSep1.bottom;
		
		m_rcOpt = rcText;
		
		memDC.FillSolidRect(&rcText, CSkinMgr::Get()->m_clrDlgBg.ToCOLORREF());
		memDC.SetTextColor(RGB(130, 200, 239));
		memDC.DrawText(csOpt, &rcText, DT_LEFT | DT_VCENTER | DT_SINGLELINE);

		
		CRect rcArrow = m_rcOpt;
		rcArrow.left = rcArrow.right - nArrowW + 4;
		m_btnShowMoreOpt.SetRect(rcArrow);
	}
	DrawEditBound(&memDC, m_edtPwd, m_btnMaskPwd);
	DrawEditBound(&memDC, m_edtConfirm, m_btnMaskConfirm);

	CImgBtn* btns[] = { &m_btnMask, &m_btnMask2, &m_btnShowMoreOpt };
	for (int i = 0; i < sizeof(btns) / sizeof(CImgBtn*); i++) {
		btns[i]->Draw(&memDC);
	}

	
	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);

	memBmp.DeleteObject();
	memDC.DeleteDC();
}

DWORD CPermPwdDlg::GetPerm()
{
	DWORD dwPermission = 0;

	CAmdEdt_DropItem* pItem = m_cmbPrintAllow.GetCurSel();
	if (pItem) {
		dwPermission |= m_cmbPrintAllow.GetItemData(pItem);
	}
	
	pItem = m_cmbModifyAllow.GetCurSel();
	if (pItem) {
		dwPermission |= m_cmbModifyAllow.GetItemData(pItem);
	}
	if (m_btnCopy.GetCheck() == BST_CHECKED)
		dwPermission |= PER_CONTENT_COPY;

	if (m_btnAccess.GetCheck() == BST_CHECKED)
		dwPermission |= PER_CONTENT_ACCESS;

	m_nPermission = PSL_NO_PERMISSION;
	if ((dwPermission & PER_PRINT_LOW) == PER_PRINT_LOW)
	{
		m_nPermission |= USER_PERM_PRINT;
		m_nPermission &= ~USER_PERM_PRINT_HIGH;
	}
	if ((dwPermission & PER_PRINT_HIGHT) == PER_PRINT_HIGHT)
	{
		m_nPermission |= USER_PERM_PRINT;
		m_nPermission |= USER_PERM_PRINT_HIGH;
	}
	if ((dwPermission & PER_PAGES_INSERT_DELET_ROTATE) == PER_PAGES_INSERT_DELET_ROTATE)
		m_nPermission |= USER_PERM_ASSEMBLE;
	if ((dwPermission & PER_PAGES_EXTRACT) == PER_PAGES_EXTRACT)
		m_nPermission |= USER_PERM_MODIFY | USER_PERM_ANNOT_FORM;
	if ((dwPermission & PER_MODIFY_FILLFORM_SIGN) == PER_MODIFY_FILLFORM_SIGN)
		m_nPermission |= USER_PERM_FILL_FORM;
	if ((dwPermission & PER_MODIFY_COMMENT_FILLFORM_SIGN) == PER_MODIFY_COMMENT_FILLFORM_SIGN)
		m_nPermission |= USER_PERM_ANNOT_FORM | USER_PERM_FILL_FORM;
	if ((dwPermission & PER_CONTENT_COPY) == PER_CONTENT_COPY)
		m_nPermission |= USER_PERM_EXTRACT | USER_PERM_EXTRACT_ACCESS;
	if ((dwPermission & PER_CONTENT_ACCESS) == PER_CONTENT_ACCESS)
		m_nPermission |= USER_PERM_EXTRACT_ACCESS;

	return m_nPermission|0xFFFFF0C0;
}
BOOL CPermPwdDlg::GetData(CString& csPwd, int& nCipher, ENCRYPT_FLG& flag)
{
	UpdateData(TRUE);
	if (m_csPermPwd.IsEmpty()) {
		return FALSE;
	}
	if (!m_csPermPwd.IsEmpty() && 0 != m_csPermPwd.Compare(m_csConfirm)) {
	
		return FALSE;
	}
	csPwd = m_csPermPwd;

	nCipher = ENCRYPT_CIPHER_NONE;
	CAmdEdt_DropItem* pItem = m_cmbAlg.GetCurSel();
	if (pItem) {
		m_nCipher = pItem->GetItemData();
		nCipher = m_nCipher;
	}
	if (m_btnMetaData.GetCheck() == BST_CHECKED) {
		m_eEncryptFlag = ENCRYPT_ALL;
	}
	else {
		m_eEncryptFlag = ENCRYPT_NOMETA;
	}
	flag = m_eEncryptFlag;
	return TRUE;
}




BOOL CPermPwdDlg::OnInitDialog()
{

	CDialogEx::OnInitDialog();
	




	GetDlgItem(IDC_STATIC_SEP)->ShowWindow(SW_HIDE);
	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));
	CRect rcThis;
	GetWindowRect(&rcThis);
	m_nMaxH = rcThis.Height();
	CRect rcSep;
	GetDlgItem(IDC_STATIC_SEP)->GetWindowRect(&rcSep);
	ScreenToClient(&rcSep);
	m_nMinH = rcSep.bottom;



	m_edtPwd.SetVCenterText(FALSE);
	m_edtPwd.SetPasswordChar(0x26AB);

	m_edtConfirm.SetVCenterText(FALSE);
	m_edtConfirm.SetPasswordChar(0x26AB);
	
	m_edtPwd.SetParentDrawnBorder();
	m_edtConfirm.SetParentDrawnBorder();



	m_btnMetaData.SetBgClr(CSkinMgr::Get()->m_clrDlgBg);
	m_btnCopy.SetBgClr(CSkinMgr::Get()->m_clrDlgBg);
	m_btnAccess.SetBgClr(CSkinMgr::Get()->m_clrDlgBg);
	m_cmbAlg.CreateFromArea(IDC_SEC_COMBO_ALGORITHM, IDC_STATIC_ALGORITHM_COMBO, this);
	UINT uIDs[] = { IDS_SEC_ALG_RC4,IDS_SEC_ALG_AES,IDS_SEC_ALG_AES256 };
	for (int i = 0; i < sizeof(uIDs) / sizeof(UINT); i++) {
		CString cs = CAmdEdt_LanguageMgr::LoadStringW("AmindPDF", uIDs[i]);
		CAmdEdt_DropItem* pItem = m_cmbAlg.AddString(cs);
		pItem->SetItemData((DWORD_PTR)uIDs[i]);
	}
	m_cmbAlg.SetCurSel(0);
	GetDlgItem(IDC_STATIC_ALGORITHM_COMBO)->ShowWindow(SW_HIDE);

	m_cmbPrintAllow.CreateFromArea(IDC_CMB_PRINT, IDC_STATIC_PRINTALLOWED_COMBO, this);
	UINT uAllows[] = { IDS_SEC_ALLOWPRT_NONE,IDS_SEC_ALLOWPRT_LOWRES,IDS_SEC_ALLOWPRT_HIGRES };
	DWORD nDatas[] = { 0, PER_PRINT_LOW,PER_PRINT_HIGHT };
	for (int i = 0; i < sizeof(uAllows) / sizeof(UINT); i++) {
		CString cs = CAmdEdt_LanguageMgr::LoadStringW("AmindPDF", uAllows[i]);
		CAmdEdt_DropItem* pItem = m_cmbPrintAllow.AddString(cs);
		pItem->SetItemData((DWORD_PTR)nDatas[i]);
	}
	m_cmbPrintAllow.SetCurSel(0);

	m_cmbModifyAllow.CreateFromArea(IDC_CMB_CHANGES, IDC_STATIC_MODIFYALLOWED_COMBO, this);
	UINT uAllows2[] = { IDS_SEC_ALLOWCHANGE_NONE,IDS_SEC_ALLOWCHANGE_INSERT_DEL_ROTATE,
		IDS_SEC_ALLOWCHANGE_FILLFORM_SIGN,IDS_SEC_ALLOWCHANGE_CMMT,
		IDS_SEC_ALLOWCHANGE_NOEXTARCTING };
	
	DWORD dwNotAllowedExtractPages = (PER_PAGES_INSERT_DELET_ROTATE | PER_MODIFY_FILLFORM_SIGN | PER_MODIFY_COMMENT_FILLFORM_SIGN);
	DWORD nDatas2[] = { 0,PER_PAGES_INSERT_DELET_ROTATE,PER_MODIFY_FILLFORM_SIGN,
		PER_MODIFY_COMMENT_FILLFORM_SIGN,dwNotAllowedExtractPages };
	for (int i = 0; i < sizeof(uAllows2) / sizeof(UINT); i++) {
		CString cs = CAmdEdt_LanguageMgr::LoadStringW("AmindPDF", uAllows2[i]);
		CAmdEdt_DropItem* pItem = m_cmbModifyAllow.AddString(cs);
		pItem->SetItemData((DWORD_PTR)nDatas2[i]);
	}
	m_cmbModifyAllow.SetCurSel(0);

	GetDlgItem(IDC_STATIC_PRINTALLOWED_COMBO)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_STATIC_MODIFYALLOWED_COMBO)->ShowWindow(SW_HIDE);

	CSkinMgr::Get()->LoadProtectionPaneIcons();
	IPDF_DIBitmap* pIcon = CSkinMgr::Get()->GetProtectionPaneIcons(ICON_PROTECTION_PANE_PWDINVISIBLE);
	IPDF_DIBitmap* pIcon2 = CSkinMgr::Get()->GetProtectionPaneIcons(ICON_PROTECTION_PANE_PWDVISIBLE);
	m_btnMask.SetBgClr(CSkinMgr::Get()->m_clrDlgEditBg.ToCOLORREF());
	m_btnMask.SetBmps(pIcon, pIcon, pIcon2, pIcon2);
	m_btnMask2.SetBgClr(CSkinMgr::Get()->m_clrDlgEditBg.ToCOLORREF());
	m_btnMask2.SetBmps(pIcon, pIcon, pIcon2, pIcon2);

	m_btnMask.Show(TRUE);
	m_btnMask2.Show(TRUE);
	
	
	
	CSkinMgr::Get()->LoadProtectionDlgOptionBtnIcon(12, 12, m_pBmpOptShow, m_pBmpOptHide);
	m_btnShowMoreOpt.SetBgClr(CSkinMgr::Get()->m_clrDlgBg.ToCOLORREF());
	m_btnShowMoreOpt.SetBmps(m_pBmpOptShow, NULL, m_pBmpOptHide, NULL);
	m_btnShowMoreOpt.Show(TRUE);

	CRect rcMask, rcMask2;
	m_btnMaskPwd.GetWindowRect(&rcMask);
	ScreenToClient(&rcMask);
	m_btnMaskConfirm.GetWindowRect(&rcMask2);
	ScreenToClient(&rcMask2);
	m_btnMask.SetRect(rcMask);
	m_btnMask2.SetRect(rcMask2);

	m_btnMaskPwd.ShowWindow(SW_HIDE);
	m_btnMaskConfirm.ShowWindow(SW_HIDE);

	UpdateData(FALSE);

	m_btnMetaData.LoadColorsFromSkinMgr();
	
	switch (m_eEncryptFlag)
	{
		case ENCRYPT_NOMETA:
		{
			m_btnMetaData.SetCheck(BST_CHECKED);
		}break;
		default:
		{
			m_btnMetaData.SetCheck(BST_UNCHECKED);
		}break;
	}


	
	BOOL bHiPrint = m_nPermission & USER_PERM_PRINT_HIGH;
	BOOL bLowPrint = m_nPermission & USER_PERM_PRINT;
	if (bHiPrint)
		m_cmbPrintAllow.SetCurSel(2);
	else if (bLowPrint)
		m_cmbPrintAllow.SetCurSel(1);
	else m_cmbPrintAllow.SetCurSel(0);

	BOOL bInsertDelRotate = m_nPermission & USER_PERM_ASSEMBLE;
	BOOL bCommentSign = (m_nPermission&USER_PERM_ANNOT_FORM) && (m_nPermission&USER_PERM_FILL_FORM);
	BOOL bFillFormSign = (m_nPermission&USER_PERM_FILL_FORM);
	BOOL bCopyText = (m_nPermission&USER_PERM_EXTRACT) && (m_nPermission&USER_PERM_EXTRACT_ACCESS);
	BOOL bContentAccess = (m_nPermission&USER_PERM_EXTRACT_ACCESS);
	BOOL bAnyExceptExtractPages = bInsertDelRotate && bCommentSign && bFillFormSign && ((m_nPermission&USER_PERM_MODIFY) != USER_PERM_MODIFY);
		
	if (bAnyExceptExtractPages) {
		m_cmbModifyAllow.SetCurSel(4);
	}
	else {
		if (bInsertDelRotate)
		{
			m_cmbModifyAllow.SetCurSel(1);
		}
		else if (bFillFormSign && !bCommentSign)
		{
			m_cmbModifyAllow.SetCurSel(2);
		}
		else if (bCommentSign)
		{
			m_cmbModifyAllow.SetCurSel(3);
		}
		else
			m_cmbModifyAllow.SetCurSel(0);
	}
	m_btnCopy.LoadColorsFromSkinMgr();
	m_btnCopy.SetCheck(bCopyText ? BST_CHECKED : BST_UNCHECKED);
	m_btnAccess.LoadColorsFromSkinMgr();
	m_btnAccess.SetCheck(bContentAccess ? BST_CHECKED : BST_UNCHECKED);


	GetDlgItemText(IDC_STATIC_PERMPWD, m_csPwdLabel);
	GetDlgItemText(IDC_STATIC_PERMPWD_CONFIRM, m_csConLabel);

	return TRUE;  
				  
}

BOOL CPermPwdDlg::DestroyWindow()
{



	if (m_hBg) {
		::DeleteObject(m_hBg);
	}
	if (m_pBmpOptHide) {
		m_pBmpOptHide->Release();
		m_pBmpOptHide = NULL;
	}
	if (m_pBmpOptShow) {
		m_pBmpOptShow->Release();
		m_pBmpOptShow = NULL;
	}
	return CDialogEx::DestroyWindow();
}

LRESULT CPermPwdDlg::OnUserMsgComboSelChange(WPARAM wParam, LPARAM lParam)
{
	int ctrlID = (int)wParam;
	
	if (ctrlID == IDC_SEC_COMBO_ALGORITHM) {
		CAmdEdt_DropItem* pItem = m_cmbAlg.GetCurSel();
		if (pItem) {
			m_nCipher = m_cmbAlg.GetItemData(pItem);
		}
	}
	else if (ctrlID == IDC_CMB_PRINT) {
		CAmdEdt_DropItem* pItem = m_cmbPrintAllow.GetCurSel();
		if (pItem) {
			m_nPermission |= m_cmbPrintAllow.GetItemData(pItem);
			
		}
	}
	else if (ctrlID == IDC_CMB_CHANGES) {
		CAmdEdt_DropItem* pItem = m_cmbModifyAllow.GetCurSel();
		if (pItem) {
			m_nPermission |= m_cmbModifyAllow.GetItemData(pItem);
		}
	}

	return 0;
}
BOOL CPermPwdDlg::PreTranslateMessage(MSG* pMsg)
{
	if (pMsg->message == WM_KEYDOWN 
		&& (pMsg->wParam == VK_RETURN || pMsg->wParam == VK_ESCAPE)) {
		return FALSE;
	}
	return CDialogEx::PreTranslateMessage(pMsg);
}





IMPLEMENT_DYNAMIC(CPasswordProtectionDlg, CDialogEx)

CPasswordProtectionDlg::CPasswordProtectionDlg(BOOL bSetPermMode, CWnd* pParent )
	: CDialogEx(IDD, pParent)
{
	m_bSetPermMode = bSetPermMode;
	m_nPermission = PSL_ALL_PERMISSION;


	m_bDocOpen = FALSE;
	m_bDocRestriction = FALSE;
	m_bPolicy = FALSE;
	
	
	
	
	
	m_nCipher = 0;
	m_eEncryptFlag = ENCRYPT_ALL;
	m_nKeyBytes = 16;
	m_bIsOwner = FALSE;
	m_bUserPwdChanged = FALSE;
	m_bOwnerPwdChanged = FALSE;
	m_pPDDoc = NULL;



	m_nCurSel = -1;

	m_pOpenPwdDlg = NULL;
	m_pPermPwdDlg = NULL;
	m_hBg = NULL;
	m_bInited = FALSE;
	m_iBtnHov = -1;

	m_bClickCloseBtn = FALSE;
	m_bHoverCloseBtn = FALSE;
}

CPasswordProtectionDlg::~CPasswordProtectionDlg()
{
}
void CPasswordProtectionDlg::Init(IPDF_Document* pPDDoc)
{
	if (NULL == pPDDoc) {
		return;
	}
	m_pPDDoc = pPDDoc;
	
	m_bIsOwner = pPDDoc->IsOwner() || pPDDoc->CheckPassword(NULL, 0, TRUE);
	const BYTE* buffer = NULL;
	int key_len = 0;
	pPDDoc->GetCryptInfo(m_nCipher, buffer, key_len);

}

void CPasswordProtectionDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);


	DDX_Control(pDX, IDOK, m_btnOK);
	DDX_Control(pDX, IDCANCEL, m_btnCancel);








}


BEGIN_MESSAGE_MAP(CPasswordProtectionDlg, CDialogEx)

	ON_WM_PAINT()
	ON_WM_CTLCOLOR()
	ON_WM_SIZE()
	ON_WM_ERASEBKGND()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_STN_CLICKED(IDC_STATIC_PWD, OnStnClickedStaticOpenPwd)
	ON_STN_CLICKED(IDC_STATIC_PERM, OnStnClickedStaticPermPwd)

END_MESSAGE_MAP()

HBRUSH CPasswordProtectionDlg::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
{
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	HBRUSH hbr = CDialogEx::OnCtlColor(pDC, pWnd, nCtlColor);
	UINT uID = pWnd->GetDlgCtrlID();
	CRect rcClient;
	pWnd->GetClientRect(rcClient);
	if (nCtlColor == CTLCOLOR_STATIC) {
		pDC->FillSolidRect(rcClient, pSkinMgr->m_clrDlgBg.ToCOLORREF());
		
		if (uID == IDC_STATIC_NOTE) {
			pDC->FillSolidRect(rcClient, pSkinMgr->m_clrSecDlgNoteBg.ToCOLORREF());
			pDC->SetTextColor(RGB(150, 150, 150));
			pDC->SelectObject(&m_fontNote);
			
		}
	}
	if (NULL == m_hBg) {
		m_hBg = ::CreateSolidBrush(pSkinMgr->m_clrDlgBg.ToCOLORREF());
	}

	return m_hBg;
}
void CPasswordProtectionDlg::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);
	
}
CRect CPasswordProtectionDlg::GetTitleRect()
{
	CRect rc1;
	GetDlgItem(IDC_STATIC_PWD)->GetWindowRect(&rc1);
	ScreenToClient(&rc1);
	CRect rc2;
	GetDlgItem(IDC_STATIC_PERM)->GetWindowRect(&rc2);
	ScreenToClient(&rc2);
	CRect rcTitle;
	rcTitle.UnionRect(rc1, rc2);
	return rcTitle;
}
void CPasswordProtectionDlg::DrawProtectionModeBtns(Gdiplus::Graphics& g, IPDF_WindowsDevice* pWinDC)
{
	CRect rcTitle = GetTitleRect();
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CSkinMgr::DrawRoundRect(g, rcTitle, 6, 2,
	pSkinMgr->m_clrProtectDlgBtnBorderNormal, TRUE, pSkinMgr->m_clrDlgBg);
	int xMid = rcTitle.left + rcTitle.Width() / 2;
	int extent = 10;
	CRect rcLeft = rcTitle;
	rcLeft.right = xMid;
	CRect rcRight = rcTitle;
	rcRight.left = xMid;
	
	
	Gdiplus::Color clrTabSelBorder = pSkinMgr->GetAccentColor();
	Gdiplus::Color clrTabHover = CSkinMgr::MixColor(pSkinMgr->m_clrDlgBg, pSkinMgr->GetAccentColor(), 0.14f);
	if (m_nCurSel == 0) {

		CSkinMgr::DrawRoundRect(g, rcLeft, 6, 2,
			clrTabSelBorder, TRUE, pSkinMgr->m_clrProtectDlgBtnSel);

	}else{

		CSkinMgr::DrawRoundRect(g, rcRight, 6, 2,
			clrTabSelBorder, TRUE, pSkinMgr->m_clrProtectDlgBtnSel);

	}

	if (m_iBtnHov == 0) {
		if (m_nCurSel == 1) {

			CSkinMgr::DrawRoundRect(g, rcLeft, 6, 2,
				pSkinMgr->m_clrDlgEditBorderHov, TRUE, clrTabHover);

		}
	}
	else if (m_iBtnHov == 1) {
		if (m_nCurSel == 0) {

			CSkinMgr::DrawRoundRect(g, rcRight, 6, 2,
				pSkinMgr->m_clrDlgEditBorderHov, TRUE, clrTabHover);

		}
	}

	
	int nSpace = 4;
	CString csLeft;
	GetDlgItem(IDC_STATIC_PWD)->GetWindowText(csLeft);
	int w = 0, h = 0;
	CSkinMgr::MeasureText(g, csLeft, pSkinMgr->m_csFontMain, 
		pSkinMgr->m_fProtectPaneBtnTitleFontSize, FontStyleRegular, w, h);
	
	int total_w = w + nSpace;
	int topBmp = rcLeft.top;
	IPDF_DIBitmap* pPwdBmp = pSkinMgr->GetProtectionPaneIcons(ICON_PROTECTION_PANE_ADDPWD);
	if (pPwdBmp) {
		total_w += pPwdBmp->GetWidth();
		topBmp = rcLeft.top + (rcLeft.Height() - pPwdBmp->GetHeight()) / 2;
	}
	int left = rcLeft.left + (rcLeft.Width() - total_w) / 2;
	if (pPwdBmp) {
		pWinDC->SetDIBits(pPwdBmp, left, topBmp);
		left += pPwdBmp->GetWidth();
		left += nSpace;
	}
	int topText = rcLeft.top + (rcLeft.Height() - h) / 2;
	
	
	Gdiplus::Color clrLeftText = (m_nCurSel == 0) ? pSkinMgr->m_clrDlgBtnOkText : pSkinMgr->m_clrProtectPaneTitleText;
	CSkinMgr::DrawText(g, csLeft, left, topText, clrLeftText, pSkinMgr->m_csFontMain,
		pSkinMgr->m_fProtectPaneBtnTitleFontSize, FontStyleRegular);
	
	CString csRight;
	GetDlgItem(IDC_STATIC_PERM)->GetWindowText(csRight);
	w = 0; h = 0;
	CSkinMgr::MeasureText(g, csRight, pSkinMgr->m_csFontMain,
		pSkinMgr->m_fProtectPaneBtnTitleFontSize, FontStyleRegular, w, h);
	
	total_w = w + nSpace;
	IPDF_DIBitmap* pPermBmp = pSkinMgr->GetProtectionPaneIcons(ICON_PROTECTION_PANE_PERM);
	if (pPermBmp) {
		total_w += pPermBmp->GetWidth();
	}

	left = rcRight.left + (rcRight.Width() - total_w) / 2;
	if (pPermBmp) {
		pWinDC->SetDIBits(pPermBmp, left, topBmp);
		left += pPermBmp->GetWidth();
		left += nSpace;
	}
	Gdiplus::Color clrRightText = (m_nCurSel == 1) ? pSkinMgr->m_clrDlgBtnOkText : pSkinMgr->m_clrProtectPaneTitleText;
	CSkinMgr::DrawText(g, csRight, left, topText, clrRightText, pSkinMgr->m_csFontMain,
		pSkinMgr->m_fProtectPaneBtnTitleFontSize, FontStyleRegular);
}

BOOL CPasswordProtectionDlg::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;
}
void CPasswordProtectionDlg::OnPaint()
{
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
	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	
	CSkinMgr::FilleRect(g, rcClient, pSkinMgr->m_clrDlgBg);
	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	pWinDC->Attach(memDC.GetSafeHdc());

	
	{
		
		int nBtnW = 24;
		int nMargin = 12;
		m_rcCloseBtn = CRect(rcClient.right - nBtnW - nMargin, rcClient.top + nMargin, rcClient.right - nMargin, rcClient.top + nMargin + nBtnW);
		{
			COLORREF clrbg = m_bHoverCloseBtn ? CSkinMgr::Get()->m_clrDlgBtnHov.ToCOLORREF() : CSkinMgr::Get()->m_clrDlgBg.ToCOLORREF();
			CPen pen;
			pen.CreatePen(PS_SOLID, 1, clrbg);
			CPen* pOldPen = memDC.SelectObject(&pen);
			CBrush br;
			br.CreateSolidBrush(clrbg);
			CBrush* pOldBr = (CBrush*)memDC.SelectObject(&br);
			memDC.RoundRect(&m_rcCloseBtn, CPoint(6, 6));

			
			CRect rcInner = m_rcCloseBtn;
			rcInner.DeflateRect(6, 6);
			Point pt1, pt2, pt3, pt4;
			pt1.X = rcInner.left; pt1.Y = rcInner.top;
			pt2.X = rcInner.right; pt2.Y = rcInner.bottom;
			pt3.X = rcInner.left; pt3.Y = rcInner.bottom;
			pt4.X = rcInner.right; pt4.Y = rcInner.top;

			Pen p2(m_bHoverCloseBtn ? CSkinMgr::Get()->m_clrDlgCloseBtnHov : CSkinMgr::Get()->m_clrDlgCloseBtn, 2);
			g.DrawLine(&p2, pt1, pt2);
			g.DrawLine(&p2, pt3, pt4);

			memDC.SelectObject(pOldPen);
			memDC.SelectObject(pOldBr);
			pen.DeleteObject();
			br.DeleteObject();
		}
	}

	DrawProtectionModeBtns(g, pWinDC);

	pWinDC->Release();

	
	
	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);

	memBmp.DeleteObject();
	memDC.DeleteDC();
}




void CPasswordProtectionDlg::OnLButtonUp(UINT nFlags, CPoint point)
{
	if (m_bClickCloseBtn && m_rcCloseBtn.PtInRect(point)) {
		SendMessage(WM_SYSCOMMAND, SC_CLOSE, 0);
		return;
	}
	CDialogEx::OnLButtonUp(nFlags, point);
}
void CPasswordProtectionDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
	CDialogEx::OnLButtonDown(nFlags, point);
	m_bClickCloseBtn = m_rcCloseBtn.PtInRect(point);

	CRect rcTitle = GetTitleRect();
	if (rcTitle.PtInRect(point)) {
		int nSel = m_nCurSel;
		int xMid = rcTitle.left + rcTitle.Width() / 2;
		if (point.x < xMid) {
			nSel = 0;
		}
		else {
			nSel = 1;
		}
		if (nSel != m_nCurSel) {
			m_nCurSel = nSel;
			InvalidateRect(rcTitle);
			if (m_nCurSel == 0) {
				OnStnClickedStaticOpenPwd();
			}
			else if (m_nCurSel == 1) {
				OnStnClickedStaticPermPwd();
			}
		}
	}
	
}
void CPasswordProtectionDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	CDialogEx::OnMouseMove(nFlags, point);
	BOOL bHov = m_bHoverCloseBtn;
	m_bHoverCloseBtn = m_rcCloseBtn.PtInRect(point);
	if(bHov != m_bHoverCloseBtn){
		InvalidateRect(m_rcCloseBtn);
		return;
	}
	CRect rcTitle = GetTitleRect();
	if (rcTitle.PtInRect(point)) {
		int iHov = m_iBtnHov;
		int xMid = rcTitle.left + rcTitle.Width() / 2;
		if (point.x < xMid) {
			iHov = 0;
		}
		else {
			iHov = 1;
		}
		if (iHov != m_iBtnHov) {
			m_iBtnHov = iHov;
			InvalidateRect(rcTitle);
		}
	}
	else {
		if (m_iBtnHov >= 0) {
			m_iBtnHov = -1;
			InvalidateRect(rcTitle);
		}
	}
}

void CPasswordProtectionDlg::InitSubDlgShow()
{
	CRect rcSub;
	GetDlgItem(IDC_STATIC_SUBDLG)->GetWindowRect(&rcSub);
	ScreenToClient(&rcSub);

	CDialogEx* pDlg = NULL;
	CDialogEx* pHideDlg = NULL;
	if (0 == m_nCurSel) {
		pDlg = m_pOpenPwdDlg;
		pHideDlg = m_pPermPwdDlg;
	}
	else if (1 == m_nCurSel) {
		pDlg = m_pPermPwdDlg;
		pHideDlg = m_pOpenPwdDlg;
	}
	if (pHideDlg) {
		pHideDlg->ShowWindow(SW_HIDE);
	}
	
	CDialogEx* arrDlgs[] = { m_pOpenPwdDlg,m_pPermPwdDlg };
	for (int i = 0; i < sizeof(arrDlgs) / sizeof(CDialogEx*); i++) {
		CRect rcDlg;
		arrDlgs[i]->GetWindowRect(&rcDlg);
		ScreenToClient(&rcDlg);
		rcDlg.bottom = rcDlg.top + rcSub.Height();
		int x = rcSub.left - rcDlg.left;
		int y = rcSub.top - rcDlg.top;
		rcDlg.OffsetRect(x, y);
		arrDlgs[i]->MoveWindow(&rcDlg);
	}
	

	if (pDlg) {
		pDlg->ShowWindow(SW_SHOW);
	}
}

void CPasswordProtectionDlg::ShowSubDlg()
{
	CRect rcSub;
	GetDlgItem(IDC_STATIC_SUBDLG)->GetWindowRect(&rcSub);
	ScreenToClient(&rcSub);
	CDialogEx* pDlg = NULL;
	CDialogEx* pHideDlg = NULL;
	if (0 == m_nCurSel) {
		pDlg = m_pOpenPwdDlg;
		pHideDlg = m_pPermPwdDlg;
	}else if(1 == m_nCurSel){
		pDlg = m_pPermPwdDlg;
		pHideDlg = m_pOpenPwdDlg;
	}
	if (pHideDlg) {
		if (pHideDlg == m_pOpenPwdDlg) {
			m_pOpenPwdDlg->ShowNormal(m_bInited);
		}
		else if (pHideDlg == m_pPermPwdDlg) {
			m_pPermPwdDlg->ShowNormal(m_bInited);
		}
		pHideDlg->ShowWindow(SW_HIDE);
	}
	if (pDlg) {
		









		
		if (pDlg == m_pOpenPwdDlg) {
			m_pOpenPwdDlg->ShowNormal(m_bInited);
		}else if(pDlg == m_pPermPwdDlg) {
			m_pPermPwdDlg->ShowNormal(m_bInited);
		}
		
		
	}
}

BOOL CPasswordProtectionDlg::OnInitDialog()
{
	









	CDialogEx::OnInitDialog();
	theApp.EnableWindowRoundedCorners(GetSafeHwnd(), DWMWCP_ROUND_A);

	GetDlgItem(IDC_STATIC_SUBDLG)->ShowWindow(SW_HIDE);
	
	m_fontItemTitle.CreateFont(22, 0, 0, 0, FW_BOLD, FALSE, FALSE, 0,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, FONT_MAIN_USED);
	m_fontSubItem.CreateFont(18, 0, 0, 0, FW_BOLD, FALSE, FALSE, 0,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, FONT_MAIN_USED);
	m_fontOpt.CreateFont(18, 0, 0, 0, FW_NORMAL, FALSE, FALSE, 0,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, FONT_MAIN_USED);
	m_fontNote.CreateFont(18, 0, 0, 0, FW_NORMAL, FALSE, FALSE, 0,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, FONT_MAIN_USED);

	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));

	GetDlgItem(IDC_STATIC_PWD)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_STATIC_PERM)->ShowWindow(SW_HIDE);
	CSkinMgr::SetDlgOkCancelBtnsColor(&m_btnOK, &m_btnCancel);

	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	pSkinMgr->LoadProtectionPaneIcons();

	m_nPermission = m_pPDDoc->GetPermission();
	if (m_pPDDoc->IsMetaDataEncrypted()) {
		m_eEncryptFlag = ENCRYPT_ALL;
	}
	else {
		m_eEncryptFlag = ENCRYPT_NOMETA;
	}
	
	m_pOpenPwdDlg = new COpenPwdDlg(this);
	m_pOpenPwdDlg->Init(m_csUserPwd, m_nCipher, m_eEncryptFlag);
	m_pOpenPwdDlg->SetFonts(&m_fontSubItem, &m_fontOpt, &m_fontNote);
	m_pOpenPwdDlg->Create(IDD_PWDPROTECTIOIN_PWD, this);
	m_pPermPwdDlg = new CPermPwdDlg(this);
	m_pPermPwdDlg->Init(m_csOwnerPwd, m_nCipher, m_nPermission, m_eEncryptFlag);
	m_pPermPwdDlg->SetFonts(&m_fontSubItem, &m_fontOpt, &m_fontNote);
	m_pPermPwdDlg->Create(IDD_PWDPROTECTIOIN_PERM, this);
	InitSubDlgShow();
	if (m_bSetPermMode) {
		SetCurSelBtn(1);
	}
	else {
		SetCurSelBtn(0);
	}
	
	ShowSubDlg();
	m_bInited = TRUE;
	return TRUE;  
				  
}
int CPasswordProtectionDlg::DoModal()
{
	if (NULL == m_pPDDoc) {
		return FALSE;
	}
	if (!m_bIsOwner && m_bSetPermMode) {
		if (!m_csOwnerPwd.IsEmpty()) {
			CString csPwd = m_csOwnerPwd;
			CStringA csPwd2 = _UnicodeToUtf8(csPwd);
			m_bIsOwner = m_pPDDoc->CheckPassword(csPwd2, csPwd2.GetLength(), TRUE);
		}
		if (!m_bIsOwner) {
			int nTimes = 0;
			while (++nTimes < 3) {
				CPDFPT_DlgPassword dlg;
				dlg.m_bShowMaskDlg = TRUE;
				dlg.m_bPermDlg = TRUE;
				int n = dlg.DoModal();
				if (n == IDOK) {
					CString csPwd = dlg.m_csPassword;
					CStringA csPwd2 = _UnicodeToUtf8(csPwd);
					m_bIsOwner = m_pPDDoc->CheckPassword(csPwd2, csPwd2.GetLength(), TRUE);
					if (m_bIsOwner) {
						m_csOwnerPwd = csPwd;
						break;
					}
				}
				else {
					return 0;
				}
			}
			
		}
	}
	return CDialogEx::DoModal();
}
BOOL CPasswordProtectionDlg::DestroyWindow()
{
	if (m_fontItemTitle.GetSafeHandle())
		m_fontItemTitle.DeleteObject();
	if (m_fontSubItem.GetSafeHandle()) {
		m_fontSubItem.DeleteObject();
	}
	if (m_fontOpt.GetSafeHandle()) {
		m_fontOpt.DeleteObject();
	}
	if (m_fontNote.GetSafeHandle()) {
		m_fontNote.DeleteObject();
	}
	if (m_Rgn.GetSafeHandle()) {
		m_Rgn.DeleteObject();
	}






	if (m_pOpenPwdDlg) {
		m_pOpenPwdDlg->DestroyWindow();
		delete m_pOpenPwdDlg;
		m_pOpenPwdDlg = NULL;
	}
	if (m_pPermPwdDlg) {
		m_pPermPwdDlg->DestroyWindow();
		delete m_pPermPwdDlg;
		m_pPermPwdDlg = NULL;
	}
	if (m_hBg) {
		::DeleteObject(m_hBg);
	}
	return CDialogEx::DestroyWindow();
}
void CPasswordProtectionDlg::SetCurSelBtn(int iSel) {
	if (m_nCurSel == iSel) {
		return;
	}
	m_nCurSel = iSel;
	Invalidate();
}
void CPasswordProtectionDlg::Expand(int dy)
{

	CRect rcThis;
	GetWindowRect(&rcThis);
	rcThis.bottom += dy;
	MoveWindow(&rcThis);
	CWnd* arrCtrls[3] = { &m_btnOK,&m_btnCancel,NULL };
	arrCtrls[2] = GetDlgItem(IDC_STATIC_NOTE);
	for (int i = 0; i < 3; i++) {
		CRect rcW;
		arrCtrls[i]->GetWindowRect(&rcW);
		ScreenToClient(&rcW);
		rcW.OffsetRect(0, dy);
		arrCtrls[i]->MoveWindow(&rcW);
	}
	if ((m_nCurSel == 1) || (m_nCurSel == 0 && dy < 0)) {
		CenterWindow();
	}

}
void CPasswordProtectionDlg::OnStnClickedStaticOpenPwd() {
	SetCurSelBtn(0);
	ShowSubDlg();
}
void CPasswordProtectionDlg::OnStnClickedStaticPermPwd()
{
	SetCurSelBtn(1);
	ShowSubDlg();
}
void CPasswordProtectionDlg::OnCancel()
{
	CDialogEx::OnCancel();
}

void CPasswordProtectionDlg::OnOK()
{
	CString csPwd;
	CString csOwner;
	int nCipher1 = 0;
	
	ENCRYPT_FLG flag1;
	BOOL bGetOpen = m_pOpenPwdDlg->GetData(csPwd, nCipher1, flag1);

	int nCipher2 = 0;
	ENCRYPT_FLG flag2;
	BOOL bGetPerm = m_pPermPwdDlg->GetData(csOwner, nCipher2, flag2);
	DWORD nPerm = m_pPermPwdDlg->GetPerm();
	CString csFormat = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_SEC_NOTMATCHED);

	ENCRYPT_FLG flag;
	int nCipher = 0;
	CString csPwdName, csPwdCon;
	if (m_nCurSel == 0) {
		m_pOpenPwdDlg->GetPwdLabel(csPwdName, csPwdCon);
		flag = flag1;
		nCipher = nCipher1;
	}else if(m_nCurSel == 1){
		m_pPermPwdDlg->GetPwdLabel(csPwdName, csPwdCon);
		flag = flag2;
		nCipher = nCipher2;

	}
	
	m_bDocOpen = (!csPwd.IsEmpty()) || (0 != m_csUserPwd.Compare(csPwd));
	m_bDocRestriction = (!csOwner.IsEmpty())||(0 != m_csOwnerPwd.Compare(csOwner));
	m_csUserPwd = csPwd;
	m_csOwnerPwd = csOwner;
	if (!bGetOpen && !bGetPerm) {
		CString csTip;
		csTip.Format(csFormat, csPwdCon);
		MessageBox(csTip);
		return;
	}

		m_nPermission = nPerm;

		m_nCipher = nCipher;
	CDialogEx::OnOK();
}

void CPasswordProtectionDlg::EnableOK()
{
	BOOL bEnable = FALSE;

	
	GetDlgItem(IDOK)->EnableWindow(bEnable);
}

BOOL CPasswordProtectionDlg::PreTranslateMessage(MSG* pMsg)
{
	

	return CDialog::PreTranslateMessage(pMsg);
}




























































CPDFPT_DlgPassword::CPDFPT_DlgPassword(CWnd* pParent )
	: CDialogEx(CPDFPT_DlgPassword::IDD, pParent)
{
	
	m_csPassword = _T("");
	
	m_csFileName = L"";
	m_bInValidPwd = FALSE;
	
	m_bClickMaskBtn = FALSE;

	
	m_hBg = NULL;

	m_pBmpIcon = NULL;

	m_bPermDlg = FALSE;
	m_bShowMaskDlg = TRUE;

	m_bClickCloseBtn = FALSE;
	m_bHoverCloseBtn = FALSE;
}


void CPDFPT_DlgPassword::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	
	DDX_Text(pDX, IDC_PASSWORD, m_csPassword);
	DDX_Control(pDX, IDC_PASSWORD, m_edtPwd);
	DDX_Control(pDX, IDC_BTN_OPENPWD_PIC, m_btnMaskPwd);
	DDX_Control(pDX, IDOK, m_btnOK);
	DDX_Control(pDX, IDCANCEL, m_btnCancel);
	
}


BEGIN_MESSAGE_MAP(CPDFPT_DlgPassword, CDialogEx)
	
	
	ON_BN_CLICKED(IDOK, &CPDFPT_DlgPassword::OnBnClickedOk)
	ON_WM_CTLCOLOR()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_WM_PAINT()
	ON_WM_KEYDOWN()
	ON_WM_KEYUP()
	
END_MESSAGE_MAP()

HBRUSH CPDFPT_DlgPassword::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
{
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CRect rcClient;
	pWnd->GetClientRect(rcClient);
	if (nCtlColor == CTLCOLOR_STATIC) {
		pDC->FillSolidRect(rcClient, pSkinMgr->m_clrDlgBg.ToCOLORREF());
	}
	else if (nCtlColor == CTLCOLOR_EDIT) {
		pDC->SetTextColor(pSkinMgr->m_clrText91.ToCOLORREF());
		return CSkinMgr::Get()->ApplyDlgField(pDC, pWnd->IsWindowEnabled());

	}
	if (NULL == m_hBg) {
		m_hBg = ::CreateSolidBrush(pSkinMgr->m_clrDlgBg.ToCOLORREF());
	}
	return m_hBg;
}


void CPDFPT_DlgPassword::Init(CString csPath, CString csFileName, CString csTip1, CString csTip2) {
	m_csFilePath = csPath;
	m_csFileName = csFileName;
	m_csTip1 = csTip1;
	m_csTip2 = csTip2;
}
void CPDFPT_DlgPassword::OnClickeMask1()
{
	int n = m_btnMask.GetState();
	BOOL bMasked = n < 2;
	if (bMasked) {
		m_edtPwd.SetPasswordChar(0x26AB);
	}
	else {
		m_edtPwd.SetPasswordChar(0);
	}
	m_edtPwd.Invalidate();
}



BOOL CPDFPT_DlgPassword::OnInitDialog()
{
	theApp.EnableWindowRoundedCorners(GetSafeHwnd(), DWMWCP_ROUND_A);
	
	CDialogEx::OnInitDialog();
	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));

	CRect rcMask;
	m_btnMaskPwd.GetWindowRect(&rcMask);
	ScreenToClient(&rcMask);
	m_btnMask.SetRect(rcMask);
	m_btnMaskPwd.ShowWindow(SW_HIDE);

	if (!m_csTip1.IsEmpty()) {
		SetDlgItemText(IDC_STC_ZSB_PASSWORD, m_csTip1);
	}
	else {
		CString csWarning;
		if (m_bPermDlg) {
			csWarning = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_SEC_PEDRM_WARNING);
		}
		else {
			CString csFormat = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_WARNING_NEEDPWD);
			csWarning.Format(csFormat, m_csFileName);
		}
		SetDlgItemText(IDC_STC_ZSB_PASSWORD, csWarning);
	}
	
	
	((CEdit*)GetDlgItem(IDC_PASSWORD))->SetFocus();
	CSkinMgr::SetDlgOkCancelBtnsColor(&m_btnOK, &m_btnCancel);
	m_edtPwd.SetVCenterText(FALSE);
	m_edtPwd.SetPasswordChar(0x26AB);

	m_btnMask.SetBgClr(CSkinMgr::Get()->m_clrDlgEditBg.ToCOLORREF());
	CSkinMgr::Get()->LoadProtectionPaneIcons();
	IPDF_DIBitmap* pIcon = CSkinMgr::Get()->GetProtectionPaneIcons(ICON_PROTECTION_PANE_PWDINVISIBLE);
	IPDF_DIBitmap* pIcon2 = CSkinMgr::Get()->GetProtectionPaneIcons(ICON_PROTECTION_PANE_PWDVISIBLE);

	m_btnMask.SetBmps(pIcon, pIcon, pIcon2, pIcon2);
	m_btnMask.Show(TRUE);
	
	CRect rcPic;
	GetDlgItem(IDC_STATIC_PIC)->GetWindowRect(&rcPic);
	m_pBmpIcon = CSkinMgr::LoadPDFPage(IDR_PDF_RESTART_DLG_ICON, 0, rcPic.Width(), rcPic.Height());
	GetDlgItem(IDC_STATIC_PIC)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_STC_ZSB_PASSWORD)->ShowWindow(SW_HIDE);

	m_csTitle = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PROMPT_DLGS_TITLE);

	return TRUE;  
				  
}
BOOL CPDFPT_DlgPassword::DestroyWindow()
{
	if (m_pBmpIcon) {
		m_pBmpIcon->Release();
		m_pBmpIcon = NULL;
	}
	if (m_hBg) {
		::DeleteObject(m_hBg);
	}
	
	return CDialogEx::DestroyWindow();
}

LRESULT CPDFPT_DlgPassword::DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam)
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

BOOL CPDFPT_DlgPassword::PreTranslateMessage(MSG* pMsg)
{
	if (pMsg->message == WM_LBUTTONDOWN) {
		CPoint pt;
		GetCursorPos(&pt);
		CPoint ptClient = pt;
		ScreenToClient(&ptClient);
	

		if (m_rcTitleBar.PtInRect(ptClient) && !m_rcCloseBtn.PtInRect(ptClient)) {
			PostMessage(WM_NCLBUTTONDOWN, HTCAPTION, MAKELPARAM(pt.x, pt.y));
		}
		

	}

	if (WM_SYSKEYDOWN == pMsg->message && pMsg->wParam == VK_MENU) {
		return TRUE;
	}
	return CDialogEx::PreTranslateMessage(pMsg);
}
void CPDFPT_DlgPassword::OnBnClickedOk()
{
	
	
	GetDlgItemText(IDC_PASSWORD, m_csPassword);
	if (m_csPassword.IsEmpty()) {
		return;
	}
	
	IPDF_Document* pDoc = PDSDK_NewDocument();
	if (pDoc) {
		if (PDF_OPEN_ERROR_PASSWORD == pDoc->Open(m_csFilePath)) {
			CStringA pwd = _UnicodeToUtf8(m_csPassword);
			pDoc->InputPassword(pwd);
			if (PDF_OPEN_ERROR_PASSWORD == pDoc->Open(m_csFilePath)) {
				m_bInValidPwd = TRUE;
				m_edtPwd.ShowWindow(SW_HIDE);
				m_btnMask.Show(FALSE);
				InvalidateRect(m_rcEditBound);
				pDoc->Close();
				PDSDK_ReleaseDocument(pDoc);
				return;
			}
			
		}
	}
	pDoc->Close();
	PDSDK_ReleaseDocument(pDoc);
	CDialogEx::OnOK();
}

void CPDFPT_DlgPassword::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);
	
}
void CPDFPT_DlgPassword::OnPaint()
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
	
	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CSkinMgr::FilleRect(g, rcClient, pSkinMgr->m_clrDlgBg, TRUE);

	float xScale, yScale;
	theApp.GetCurDPIScale(xScale, yScale);
	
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
		
		int nBtnW = 24;
		int nMargin = 12;
		m_rcCloseBtn = CRect(rcClient.right - nBtnW - nMargin, rcClient.top + nMargin, rcClient.right - nMargin, rcClient.top + nMargin + nBtnW);
		{
			COLORREF clrbg = m_bHoverCloseBtn ? CSkinMgr::Get()->m_clrDlgBtnHov.ToCOLORREF() : CSkinMgr::Get()->m_clrDlgBg.ToCOLORREF();
			CPen pen;
			pen.CreatePen(PS_SOLID, 1, clrbg);
			CPen* pOldPen = memDC.SelectObject(&pen);
			CBrush br;
			br.CreateSolidBrush(clrbg);
			CBrush* pOldBr = (CBrush*)memDC.SelectObject(&br);
			memDC.RoundRect(&m_rcCloseBtn, CPoint(6, 6));

			
			CRect rcInner = m_rcCloseBtn;
			rcInner.DeflateRect(6, 6);
			Point pt1, pt2, pt3, pt4;
			pt1.X = rcInner.left; pt1.Y = rcInner.top;
			pt2.X = rcInner.right; pt2.Y = rcInner.bottom;
			pt3.X = rcInner.left; pt3.Y = rcInner.bottom;
			pt4.X = rcInner.right; pt4.Y = rcInner.top;

			Pen p2(m_bHoverCloseBtn ? CSkinMgr::Get()->m_clrDlgCloseBtnHov : CSkinMgr::Get()->m_clrDlgCloseBtn, 2);
			g.DrawLine(&p2, pt1, pt2);
			g.DrawLine(&p2, pt3, pt4);

			memDC.SelectObject(pOldPen);
			memDC.SelectObject(pOldBr);
			pen.DeleteObject();
			br.DeleteObject();
		}
	}

	
	int yCenter = m_rcCloseBtn.top + m_rcCloseBtn.Height() / 2;
	CRect rcTitle = rcClient;
	rcTitle.bottom = rcClient.top + yCenter * 2;
	m_rcTitleBar = rcTitle;
	RectF rf; rf.X = rcTitle.left + 12; rf.Width = rcTitle.Width() - 12;
	rf.Y = rcTitle.top; rf.Height = rcTitle.Height();

	CSkinMgr::DrawText(g, m_csTitle, rf, FALSE, FALSE, TRUE,
		pSkinMgr->m_clrText61, pSkinMgr->m_csFontMain, 14 * 0.75, FontStyleBold);

	CSkinMgr::DrawLine(g, pSkinMgr->m_clrDlgSep, 1, rcClient.left, rcTitle.bottom, rcClient.right, rcTitle.bottom);

	
	CRect rcTip;
	GetDlgItem(IDC_STC_ZSB_PASSWORD)->GetWindowRect(&rcTip);
	ScreenToClient(&rcTip);
	rf.X = rcTip.left; rf.Width = rcTip.Width();
	rf.Y = rcTip.top; rf.Height = rcTip.Height();

	CString csTip;
	GetDlgItemText(IDC_STC_ZSB_PASSWORD, csTip);


	CStringArray arr;
	_SplitStringByCRLF(csTip, arr);
	int nLineSpace = 4;
	float s = 14 * 0.75f;
	for (int i = 0; i < arr.GetSize(); i++) {
		CString cs = arr.GetAt(i);
		int w = 0, h = 0;
		CSkinMgr::MeasureText2(g, cs, pSkinMgr->m_csFontMain, s, FontStyleRegular, rcTip.Width(), w, h);
		CSkinMgr::DrawText(g, cs, rf, FALSE, FALSE, FALSE, pSkinMgr->m_clrText77,
			pSkinMgr->m_csFontMain, s, FontStyleRegular, FALSE, TRUE);
		rf.Y += (h + nLineSpace);
	}

	m_btnMask.Draw(&memDC);

	if (m_bInValidPwd) {
		CRect rcEdit = m_rcEditBound;
		CSkinMgr::DrawRoundRect(g, rcEdit, 6, 1,
			pSkinMgr->m_clrPromptHilightBorder, TRUE, pSkinMgr->m_clrPromptHilightBg);


		CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_INVALID_PWD);
		
		rcEdit.left += 8;
		RectF rf; rf.X = rcEdit.left; rf.Width = rcEdit.Width(); rf.Y = rcEdit.top; rf.Height = rcEdit.Height();
		Color clr = pSkinMgr->m_clrText129;
		CSkinMgr::DrawText(g, csTip, rf, FALSE, TRUE, TRUE,
			clr, pSkinMgr->m_csFontMain, 14 * 0.75f, FontStyleRegular);
	}
	else {
		DrawEditBound(&memDC, m_edtPwd, m_btnMaskPwd);
	}
	
	
	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);

	memBmp.DeleteObject();
	memDC.DeleteDC();
}
void CPDFPT_DlgPassword::DrawEditBound(CDC* pDC, CAmdEdt_Edit& edt, CAmdEdt_ImgBtn& btn)
{
	if (m_rcEditBound.IsRectEmpty()) {
		CRect rcR, rcUp;
		edt.GetWindowRect(&rcR);
		
		GetDlgItem(IDOK)->GetWindowRect(&rcUp);
		ScreenToClient(&rcR);
		ScreenToClient(&rcUp);
		CRect rcBound = rcR;
		rcBound.right = rcUp.right;
		rcBound.InflateRect(2, 2);
		m_rcEditBound = rcBound;
	}
	

	Gdiplus::Graphics g(pDC->GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	Color clr = CSkinMgr::Get()->m_clrDlgEditBorder;
	CSkinMgr::DrawRoundRect(g, m_rcEditBound, 6, 1, clr, FALSE, clr);
	
}

void CPDFPT_DlgPassword::OnLButtonDown(UINT nFlags, CPoint point)
{
	if (m_rcEditBound.PtInRect(point)) {
		m_bInValidPwd = FALSE;
		m_edtPwd.ShowWindow(SW_SHOW);
		m_btnMask.Show(TRUE);
		InvalidateRect(m_rcEditBound);
	}
	m_bClickMaskBtn = m_btnMask.IsPtInBtn(point);
	m_bClickCloseBtn = m_rcCloseBtn.PtInRect(point);
	CDialogEx::OnLButtonDown(nFlags, point);
}
void CPDFPT_DlgPassword::OnLButtonUp(UINT nFlags, CPoint point)
{
	if (m_bClickCloseBtn && m_rcCloseBtn.PtInRect(point)) {
		SendMessage(WM_SYSCOMMAND, SC_CLOSE, 0);
		return;
	}

	BOOL bClickMaskBtn = m_btnMask.IsPtInBtn(point);
	CRect rcInv;
	if (m_bClickMaskBtn&&bClickMaskBtn) {
		int n = m_btnMask.GetState();
		m_btnMask.SetState((n < 2) ? 2 : 0);
		rcInv = m_btnMask.GetRect();
		OnClickeMask1();
	}
	if (!rcInv.IsRectEmpty()) {
		rcInv.InflateRect(2, 2);
		InvalidateRect(rcInv);
	}
	m_bClickMaskBtn = FALSE;
	CDialogEx::OnLButtonUp(nFlags, point);
}
void CPDFPT_DlgPassword::OnMouseMove(UINT nFlags, CPoint point)
{
	BOOL bHov = m_bHoverCloseBtn;
	m_bHoverCloseBtn = m_rcCloseBtn.PtInRect(point);
	if (bHov != m_bHoverCloseBtn) {
		InvalidateRect(&m_rcCloseBtn);
	}

	BOOL bInMaskBtn = m_btnMask.IsPtInBtn(point);
	int n = m_btnMask.GetState();
	CRect rcInv;
	if (bInMaskBtn) {
		if (n == 2) {
			m_btnMask.SetState(3);
			rcInv = m_btnMask.GetRect();
		}
		else if (n == 0) {
			m_btnMask.SetState(1);
			rcInv = m_btnMask.GetRect();
		}
	}
	else {
		if (n == 3) {
			m_btnMask.SetState(2);
			rcInv = m_btnMask.GetRect();
		}
		else if (n == 1) {
			m_btnMask.SetState(0);
			rcInv = m_btnMask.GetRect();
		}
	}
	if (!rcInv.IsRectEmpty()) {
		InvalidateRect(rcInv);
	}
	
	CDialogEx::OnMouseMove(nFlags, point);
}








CAmdEdt_PwdExistDlg::CAmdEdt_PwdExistDlg(CWnd* pParent )
	: CDialogEx(CAmdEdt_PwdExistDlg::IDD, pParent)
{

	m_hBg = NULL;

	m_pBmpIcon = NULL;
	m_bClickCloseBtn = FALSE;
	m_bHoverCloseBtn = FALSE;
}


void CAmdEdt_PwdExistDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	
	DDX_Control(pDX, IDOK, m_btnOK);
	DDX_Control(pDX, IDCANCEL, m_btnCancel);
	
}


BEGIN_MESSAGE_MAP(CAmdEdt_PwdExistDlg, CDialogEx)
	
	
	ON_BN_CLICKED(IDOK, &CAmdEdt_PwdExistDlg::OnBnClickedOk)
	ON_WM_CTLCOLOR()
	ON_WM_PAINT()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
END_MESSAGE_MAP()

HBRUSH CAmdEdt_PwdExistDlg::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
{
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CRect rcClient;
	pWnd->GetClientRect(rcClient);
	if (nCtlColor == CTLCOLOR_STATIC) {
		pDC->FillSolidRect(rcClient, pSkinMgr->m_clrDlgBg.ToCOLORREF());
	}
	else if (nCtlColor == CTLCOLOR_EDIT) {
		pDC->SetTextColor(pSkinMgr->m_clrText91.ToCOLORREF());
		return CSkinMgr::Get()->ApplyDlgField(pDC, pWnd->IsWindowEnabled());

	}
	if (NULL == m_hBg) {
		m_hBg = ::CreateSolidBrush(pSkinMgr->m_clrDlgBg.ToCOLORREF());
	}
	return m_hBg;
}





BOOL CAmdEdt_PwdExistDlg::OnInitDialog()
{
	theApp.EnableWindowRoundedCorners(GetSafeHwnd(), DWMWCP_ROUND_A);

	CDialogEx::OnInitDialog();
	
	
	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));

	CSkinMgr::SetDlgOkCancelBtnsColor(&m_btnOK, &m_btnCancel);

	CRect rcPic;
	GetDlgItem(IDC_STATIC_PIC)->GetWindowRect(&rcPic);
	m_pBmpIcon = CSkinMgr::LoadPDFPage(IDR_PDF_PROMPT_DLG_ICONS, ICON_PROMPT_PROTECT, rcPic.Width(), rcPic.Height());
	GetDlgItem(IDC_STATIC_PIC)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_STATIC_TIP)->ShowWindow(SW_HIDE);
	m_csTitle = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PROMPT_DLGS_TITLE);
	return TRUE;  
				  
}
BOOL CAmdEdt_PwdExistDlg::DestroyWindow()
{
	if (m_pBmpIcon) {
		m_pBmpIcon->Release();
		m_pBmpIcon = NULL;
	}
	if (m_hBg) {
		::DeleteObject(m_hBg);
		m_hBg = NULL;
	}

	return CDialogEx::DestroyWindow();
}

LRESULT CAmdEdt_PwdExistDlg::DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam)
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

BOOL CAmdEdt_PwdExistDlg::PreTranslateMessage(MSG* pMsg)
{
	if (pMsg->message == WM_LBUTTONDOWN) {
		CPoint pt;
		GetCursorPos(&pt);
		CPoint ptClient = pt;
		ScreenToClient(&ptClient);


		if (m_rcTitleBar.PtInRect(ptClient) && !m_rcCloseBtn.PtInRect(ptClient)) {
			PostMessage(WM_NCLBUTTONDOWN, HTCAPTION, MAKELPARAM(pt.x, pt.y));
		}


	}

	if (WM_SYSKEYDOWN == pMsg->message && pMsg->wParam == VK_MENU) {
		return TRUE;
	}
	return CDialogEx::PreTranslateMessage(pMsg);
}

void CAmdEdt_PwdExistDlg::OnBnClickedOk()
{
	
	GetDlgItemText(IDC_PASSWORD, m_csPassword);
	CDialogEx::OnOK();
}

void CAmdEdt_PwdExistDlg::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);
	
}
void CAmdEdt_PwdExistDlg::OnPaint()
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
	CSkinMgr::FilleRect(g, rcClient, pSkinMgr->m_clrDlgBg, TRUE);

	float xScale, yScale;
	theApp.GetCurDPIScale(xScale, yScale);
	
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

		
		int nBtnW = 24;
		int nMargin = 12;
		m_rcCloseBtn = CRect(rcClient.right - nBtnW - nMargin, rcClient.top + nMargin, rcClient.right - nMargin, rcClient.top + nMargin + nBtnW);
		{
			COLORREF clrbg = m_bHoverCloseBtn ? CSkinMgr::Get()->m_clrDlgBtnHov.ToCOLORREF() : CSkinMgr::Get()->m_clrDlgBg.ToCOLORREF();
			CPen pen;
			pen.CreatePen(PS_SOLID, 1, clrbg);
			CPen* pOldPen = memDC.SelectObject(&pen);
			CBrush br;
			br.CreateSolidBrush(clrbg);
			CBrush* pOldBr = (CBrush*)memDC.SelectObject(&br);
			memDC.RoundRect(&m_rcCloseBtn, CPoint(6, 6));

			
			CRect rcInner = m_rcCloseBtn;
			rcInner.DeflateRect(6, 6);
			Point pt1, pt2, pt3, pt4;
			pt1.X = rcInner.left; pt1.Y = rcInner.top;
			pt2.X = rcInner.right; pt2.Y = rcInner.bottom;
			pt3.X = rcInner.left; pt3.Y = rcInner.bottom;
			pt4.X = rcInner.right; pt4.Y = rcInner.top;

			Pen p2(m_bHoverCloseBtn ? CSkinMgr::Get()->m_clrDlgCloseBtnHov : CSkinMgr::Get()->m_clrDlgCloseBtn, 2);
			g.DrawLine(&p2, pt1, pt2);
			g.DrawLine(&p2, pt3, pt4);

			memDC.SelectObject(pOldPen);
			memDC.SelectObject(pOldBr);
			pen.DeleteObject();
			br.DeleteObject();
		}
	}

	
	int yCenter = m_rcCloseBtn.top + m_rcCloseBtn.Height() / 2;
	CRect rcTitle = rcClient;
	rcTitle.bottom = rcClient.top + yCenter * 2;
	RectF rf; rf.X = rcTitle.left + 12; rf.Width = rcTitle.Width() - 12;
	rf.Y = rcTitle.top; rf.Height = rcTitle.Height();
	m_rcTitleBar = rcTitle;
	CSkinMgr::DrawText(g, m_csTitle, rf, FALSE, FALSE, TRUE,
		pSkinMgr->m_clrText61, pSkinMgr->m_csFontMain, 14 * 0.75, FontStyleBold);

	CSkinMgr::DrawLine(g, pSkinMgr->m_clrDlgSep, 1, rcClient.left, rcTitle.bottom, rcClient.right, rcTitle.bottom);

	
	CRect rcTip;
	GetDlgItem(IDC_STATIC_TIP)->GetWindowRect(&rcTip);
	ScreenToClient(&rcTip);
	rf.X = rcTip.left; rf.Width = rcTip.Width();
	rf.Y = rcTip.top; rf.Height = rcTip.Height();

	CString csTip;
	GetDlgItemText(IDC_STATIC_TIP, csTip);
	CStringArray arr;
	_SplitStringByCRLF(csTip, arr);
	int nLineSpace = 8;
	float s = 14 * 0.75f;
	for (int i = 0; i < arr.GetSize(); i++) {
		CString cs = arr.GetAt(i);
		int w = 0, h = 0;
		CSkinMgr::MeasureText2(g, cs, pSkinMgr->m_csFontMain, s, FontStyleRegular, rcTip.Width(), w, h);
		CSkinMgr::DrawText(g, cs, rf, FALSE, FALSE, FALSE, pSkinMgr->m_clrText77,
			pSkinMgr->m_csFontMain, s, FontStyleRegular, FALSE, TRUE);
		rf.Y += (h + nLineSpace);
	}
	
	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);

	memBmp.DeleteObject();
	memDC.DeleteDC();
}

void CAmdEdt_PwdExistDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
	m_bClickCloseBtn = m_rcCloseBtn.PtInRect(point);
	CDialogEx::OnLButtonDown(nFlags, point);
}
void CAmdEdt_PwdExistDlg::OnLButtonUp(UINT nFlags, CPoint point)
{
	CDialogEx::OnLButtonUp(nFlags, point);
	if (m_bClickCloseBtn && m_rcCloseBtn.PtInRect(point)) {
		SendMessage(WM_SYSCOMMAND, SC_CLOSE, 0);
		return;
	}
}
void CAmdEdt_PwdExistDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	BOOL bHov = m_bHoverCloseBtn;
	m_bHoverCloseBtn = m_rcCloseBtn.PtInRect(point);
	if (bHov != m_bHoverCloseBtn) {
		InvalidateRect(&m_rcCloseBtn);
	}
	CDialogEx::OnMouseMove(nFlags, point);
}