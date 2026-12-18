#include "pch.h"
#include "sign_dialogs.h"
#include "sign_icons.h"

#include "../AmindPDF.h"
#include "../Amd_Language.h"
#include "../Utilities.h"
#include "../dlgs_prompt.h"
#include "../SkinMgr/SkinMgr.h"
#include "../redact/redact_draw.h"
#include "../PDSDK/include/ipdf_document.h"
#include "../PDSDK/include/ipdf_page.h"

#include <gdiplus.h>
#include <cryptuiapi.h>

#pragma comment(lib, "cryptui.lib")

using namespace Gdiplus;

static CString SigStr(UINT id)
{
	return CAmdEdt_LanguageMgr::LoadString("AmindPDF", id);
}

static void SigPrompt(CWnd* parent, const CString& text)
{
	CString title;
	CAmdEdt_PromptDlg dlg(title, text, parent);
	dlg.DoModal();
}

static CString W(const std::wstring& s)
{
	return CString(s.c_str());
}


static const struct { const wchar_t* name; const wchar_t* code; } kSigCountries[] = {
	{ L"China", L"CN" }, { L"United States", L"US" }, { L"United Kingdom", L"GB" },
	{ L"Canada", L"CA" }, { L"Australia", L"AU" }, { L"Japan", L"JP" },
	{ L"South Korea", L"KR" }, { L"Germany", L"DE" }, { L"France", L"FR" },
	{ L"Italy", L"IT" }, { L"Spain", L"ES" }, { L"Netherlands", L"NL" },
	{ L"Belgium", L"BE" }, { L"Switzerland", L"CH" }, { L"Sweden", L"SE" },
	{ L"Norway", L"NO" }, { L"Denmark", L"DK" }, { L"Finland", L"FI" },
	{ L"Poland", L"PL" }, { L"Portugal", L"PT" }, { L"Ireland", L"IE" },
	{ L"Austria", L"AT" }, { L"Czechia", L"CZ" }, { L"Greece", L"GR" },
	{ L"Hungary", L"HU" }, { L"Romania", L"RO" }, { L"Russia", L"RU" },
	{ L"Ukraine", L"UA" }, { L"Turkey", L"TR" }, { L"India", L"IN" },
	{ L"Singapore", L"SG" }, { L"Malaysia", L"MY" }, { L"Thailand", L"TH" },
	{ L"Vietnam", L"VN" }, { L"Indonesia", L"ID" }, { L"Philippines", L"PH" },
	{ L"New Zealand", L"NZ" }, { L"Brazil", L"BR" }, { L"Mexico", L"MX" },
	{ L"Argentina", L"AR" }, { L"Chile", L"CL" }, { L"Colombia", L"CO" },
	{ L"Peru", L"PE" }, { L"South Africa", L"ZA" }, { L"Egypt", L"EG" },
	{ L"Saudi Arabia", L"SA" }, { L"United Arab Emirates", L"AE" },
	{ L"Israel", L"IL" }, { L"Pakistan", L"PK" }, { L"Bangladesh", L"BD" },
	{ L"Sri Lanka", L"LK" }, { L"Nepal", L"NP" }, { L"Hong Kong", L"HK" },
	{ L"Taiwan", L"TW" }, { L"Macau", L"MO" }, { L"Mongolia", L"MN" },
	{ L"Kazakhstan", L"KZ" }, { L"Nigeria", L"NG" }, { L"Kenya", L"KE" },
	{ L"Morocco", L"MA" }, { L"Tunisia", L"TN" }, { L"Algeria", L"DZ" },
	{ L"Qatar", L"QA" }, { L"Kuwait", L"KW" }, { L"Bahrain", L"BH" },
	{ L"Oman", L"OM" }, { L"Jordan", L"JO" }, { L"Lebanon", L"LB" },
	{ L"Iraq", L"IQ" }, { L"Iran", L"IR" },
};

static CString StatusText(DigSigStatus st)
{
	switch (st) {
	case DSIG_VALID: return SigStr(IDS_SIG_STATUS_VALID);
	case DSIG_INVALID: return SigStr(IDS_SIG_STATUS_INVALID);
	case DSIG_EXPIRED: return SigStr(IDS_SIG_STATUS_EXPIRED);
	default: return SigStr(IDS_SIG_STATUS_UNKNOWN);
	}
}

static void SkinSecondaryBtn(CAmdEdt_LoginButton& btn)
{
	CSkinMgr* p = CSkinMgr::Get();
	if (NULL == p) return;
	btn.SetBgClr(p->m_clrDlgBg);
	btn.SetColors(p->m_clrDlgBg, p->m_clrDlgBg, p->m_clrDlgBg);
	btn.SetBorderColors(p->m_clrDlgEditBorder, p->m_clrDlgEditBorderHov, p->m_clrDlgEditBorder);
	btn.SetTextColors(p->m_clrText36, p->m_clrText36, p->m_clrText129);
}
static void SkinCloseBtn(CAmdEdt_LoginButton& btn)
{
	CSkinMgr::SetDlgOkCancelBtnsColor(NULL, &btn);
}



BEGIN_MESSAGE_MAP(CSigStatusIconCtrl, CStatic)
	ON_WM_PAINT()
END_MESSAGE_MAP()

CSigStatusIconCtrl::CSigStatusIconCtrl()
	: m_status(DSIG_UNKNOWN)
{
}

void CSigStatusIconCtrl::SetStatus(DigSigStatus status)
{
	m_status = status;
	if (GetSafeHwnd()) Invalidate(FALSE);
}

void CSigStatusIconCtrl::OnPaint()
{
	CPaintDC dc(this);
	CRect rc;
	GetClientRect(&rc);
	if (rc.IsRectEmpty()) return;
	CSkinMgr* pSkin = CSkinMgr::Get();
	Graphics g(dc.GetSafeHdc());
	g.SetSmoothingMode(SmoothingModeAntiAlias);
	if (pSkin) {
		g.SetPixelOffsetMode(PixelOffsetModeHalf);
		CSkinMgr::FilleRect(g, rc, pSkin->m_clrDlgBg, FALSE);
	}
	sigicons::DrawStatusIcon(g, RectF(0, 0, (REAL)rc.Width(), (REAL)rc.Height()), m_status);
}



BEGIN_MESSAGE_MAP(CSigAppearanceCtrl, CStatic)
	ON_WM_PAINT()
END_MESSAGE_MAP()

CSigAppearanceCtrl::CSigAppearanceCtrl()
	: m_bHas(FALSE)
{
}

void CSigAppearanceCtrl::SetData(const DigitalCertItem* cert, const CString& reason,
	const CString& location, const CString& date, const SigAppearanceOptions& opt)
{
	m_bHas = cert != NULL;
	if (cert) m_cert = *cert;
	m_reason = reason;
	m_location = location;
	m_date = date;
	m_opt = opt;
	if (GetSafeHwnd()) Invalidate(FALSE);
}

void CSigAppearanceCtrl::Clear()
{
	m_bHas = FALSE;
	if (GetSafeHwnd()) Invalidate(FALSE);
}

void CSigAppearanceCtrl::OnPaint()
{
	CPaintDC dc(this);
	CRect rc;
	GetClientRect(&rc);
	if (rc.IsRectEmpty()) return;

	Graphics g(dc.GetSafeHdc());
	g.SetSmoothingMode(SmoothingModeAntiAlias);
	g.SetTextRenderingHint(TextRenderingHintAntiAliasGridFit);

	
	
	CSkinMgr* pSkin = CSkinMgr::Get();
	CString csFamily = pSkin ? pSkin->m_csFontMain : CString(L"Segoe UI");
	Gdiplus::Color clrBorder = pSkin ? pSkin->m_clrDlgEditBorder : Gdiplus::Color(255, 201, 206, 214);
	Gdiplus::Color clrWhite(255, 255, 255, 255);

	if (m_opt.graphic == 1 && !m_opt.image_path.empty()) {
		
		Gdiplus::Image img(m_opt.image_path.c_str());
		if (img.GetLastStatus() == Gdiplus::Ok && img.GetWidth() > 0 && img.GetHeight() > 0) {
			REAL s = min((REAL)rc.Width() / (REAL)img.GetWidth(),
				(REAL)rc.Height() / (REAL)img.GetHeight());
			REAL dw = img.GetWidth() * s, dh = img.GetHeight() * s;
			g.DrawImage(&img, RectF(((REAL)rc.Width() - dw) / 2,
				((REAL)rc.Height() - dh) / 2, dw, dh));
			CSkinMgr::DrawRoundRect(g, rc, 6, 1, clrBorder, FALSE, clrBorder);
			return;
		}
	}
	CSkinMgr::DrawRoundRect(g, rc, 6, 1, clrBorder, TRUE, clrWhite);

	if (!m_bHas) {
		CSkinMgr::DrawText(g, SigStr(IDS_SIG_PREVIEW_EMPTY),
			RectF(0, 0, (REAL)rc.Width(), (REAL)rc.Height()), TRUE, FALSE, TRUE,
			Gdiplus::Color(255, 166, 166, 166), csFamily, 11 * 0.75f, Gdiplus::FontStyleRegular);
		return;
	}

	REAL pad = 8;
	REAL mark = 36;
	REAL textX = pad;
	if (m_opt.style != 2 && m_opt.graphic != 0) {
		RectF mr(pad, pad, mark, mark);   
		if (m_opt.graphic == 2) {
			Gdiplus::FontFamily family(csFamily);
			Gdiplus::Font f(&family, mark * 0.26f, Gdiplus::FontStyleBold, Gdiplus::UnitPixel);
			Gdiplus::SolidBrush br(Gdiplus::Color(255, 36, 40, 46));
			Gdiplus::StringFormat fmt;
			fmt.SetAlignment(Gdiplus::StringAlignmentCenter);
			fmt.SetLineAlignment(Gdiplus::StringAlignmentCenter);
			fmt.SetFormatFlags(Gdiplus::StringFormatFlagsNoWrap);
			fmt.SetTrimming(Gdiplus::StringTrimmingEllipsisCharacter);
			const std::wstring& t = m_opt.graphic_text.empty() ? m_cert.name : m_opt.graphic_text;
			g.DrawString(t.c_str(), -1, &f, mr, &fmt, &br);
		}
		else if (m_opt.graphic == 1 && !m_opt.image_path.empty()
			&& Gdiplus::Image(m_opt.image_path.c_str()).GetLastStatus() == Gdiplus::Ok) {
			Gdiplus::Image img(m_opt.image_path.c_str());
			REAL s = min(mark / (REAL)img.GetWidth(), mark / (REAL)img.GetHeight());
			REAL dw = img.GetWidth() * s, dh = img.GetHeight() * s;
			g.DrawImage(&img, RectF(mr.X + (mark - dw) / 2, mr.Y + (mark - dh) / 2, dw, dh));
		}
		else {
			
			HICON hIcon = (HICON)::LoadImage(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDR_MAINFRAME),
				IMAGE_ICON, 0, 0, LR_DEFAULTCOLOR | LR_SHARED);
			if (hIcon) {
				
				HDC hdc = g.GetHDC();
				::DrawIconEx(hdc, (int)mr.X, (int)mr.Y, hIcon, (int)mark, (int)mark, 0, NULL, DI_NORMAL);
				g.ReleaseHDC(hdc);
			}
		}
		textX = pad + mark + 8;
	}

	REAL x = textX;
	REAL w = rc.Width() - textX - pad;
	REAL y = 6;
	CString cs;
	if (m_opt.show_name) {
		CString csName = m_opt.graphic_text.empty() ? m_cert.name.c_str() : m_opt.graphic_text.c_str();
		cs.Format(SigStr(IDS_SIG_PREVIEW_SIGNED_BY), (LPCTSTR)csName);
		CSkinMgr::DrawText(g, cs, RectF(x, y, w, 18), FALSE, TRUE, TRUE,
			Color(255, 36, 40, 46), csFamily, 12 * 0.75f, Gdiplus::FontStyleBold);
		y += 18;
	}
	if (m_opt.show_date) {
		cs.Format(m_opt.show_labels ? SigStr(IDS_SIG_PREVIEW_DATE) : L"%s", m_date.GetString());
		CSkinMgr::DrawText(g, cs, RectF(x, y, w, 14), FALSE, TRUE, TRUE,
			Color(255, 92, 98, 107), csFamily, 9 * 0.75f, Gdiplus::FontStyleRegular);
		y += 14;
	}
	if (m_opt.style != 2) {
		if (m_opt.show_reason && !m_reason.IsEmpty()) {
			cs.Format(m_opt.show_labels ? SigStr(IDS_SIG_PREVIEW_REASON) : L"%s", m_reason.GetString());
			CSkinMgr::DrawText(g, cs, RectF(x, y, w, 14), FALSE, TRUE, TRUE,
				Color(255, 92, 98, 107), csFamily, 9 * 0.75f, Gdiplus::FontStyleRegular);
			y += 14;
		}
		if (m_opt.show_location && !m_location.IsEmpty()) {
			cs.Format(m_opt.show_labels ? SigStr(IDS_SIG_PREVIEW_LOCATION) : L"%s", m_location.GetString());
			CSkinMgr::DrawText(g, cs, RectF(x, y, w, 14), FALSE, TRUE, TRUE,
				Color(255, 92, 98, 107), csFamily, 9 * 0.75f, Gdiplus::FontStyleRegular);
		}
	}
}



BEGIN_MESSAGE_MAP(CSignatureSignDlg, CRedactUiDlg)
	ON_CBN_SELCHANGE(IDC_SIG_CERT, OnCertChanged)
	ON_CBN_SELCHANGE(IDC_SIG_REASON, OnReasonChanged)
	ON_CBN_SELCHANGE(IDC_SIG_STYLE, OnStyleChanged)
	ON_EN_CHANGE(IDC_SIG_LOCATION, OnLocationChanged)
	ON_BN_CLICKED(IDC_SIG_CERT_INFO, OnCertInfo)
	ON_BN_CLICKED(IDC_SIG_NEW_CERT, OnNewCert)
	ON_BN_CLICKED(IDC_SIG_EDIT_STYLE, OnEditStyle)
	ON_MESSAGE(UMSG_COMBO_SEL_CHANGE, OnComboSelChange)
END_MESSAGE_MAP()

CSignatureSignDlg::CSignatureSignDlg(IPDF_Document* doc, IPDF_Page* page, const PDSDK_FloatRect& rect,
	int mode, const wchar_t* source_path, CWnd* parent)
	: CRedactUiDlg(IDD_SIG_SIGN, parent)
	, m_pDoc(doc)
	, m_pPage(page)
	, m_rect(rect)
	, m_nMode(mode)
	, m_bSigned(FALSE)
	, m_bInitDone(FALSE)
{
	if (source_path) m_csSourcePath = source_path;
}

void CSignatureSignDlg::DoDataExchange(CDataExchange* pDX)
{
	CRedactUiDlg::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_SIG_LOCATION, m_location);
	DDX_Control(pDX, IDC_SIG_LOCK, m_lock);
	DDX_Control(pDX, IDC_SIG_PREVIEW, m_preview);
	DDX_Control(pDX, IDOK, m_ok);
	DDX_Control(pDX, IDCANCEL, m_cancel);
	DDX_Control(pDX, IDC_SIG_CERT_INFO, m_certInfo);
	DDX_Control(pDX, IDC_SIG_EDIT_STYLE, m_editStyle);
	DDX_Control(pDX, IDC_SIG_NEW_CERT, m_newCert);
}

BOOL CSignatureSignDlg::OnInitDialog()
{
	CRedactUiDlg::OnInitDialog();
	_SetDialogFont(this);
	CSkinMgr* pSkin = CSkinMgr::Get();
	RedactSkinCheck(m_lock);
	RedactSkinEdit(m_location);
	RedactCreateSkinCombo(m_cert, IDC_SIG_CERT, this);
	RedactCreateSkinCombo(m_reason, IDC_SIG_REASON, this);
	RedactCreateSkinCombo(m_perm, IDC_SIG_PERM, this);
	RedactCreateSkinCombo(m_style, IDC_SIG_STYLE, this);
	CSkinMgr::SetDlgOkCancelBtnsColor(&m_ok, &m_cancel);
	SkinSecondaryBtn(m_certInfo);
	SkinSecondaryBtn(m_newCert);
	SkinSecondaryBtn(m_editStyle);

	SetWindowText(m_nMode == 0 ? SigStr(IDS_SIG_TITLE_SIGN_DOC) : SigStr(IDS_SIG_TITLE_CERTIFY));

	m_store.LoadMyStore(TRUE);
	for (int i = 0; i < m_store.Count(); i++) {
		const DigitalCertItem* item = m_store.Get(i);
		CString name = W(item->name);
		if (name.IsEmpty()) name = W(item->issuer);
		m_cert.AddString(name);
	}
	if (m_store.Count() == 0) {
		SigPrompt(this, SigStr(IDS_SIG_NO_CERT));
		m_cert.AddString(SigStr(IDS_SIG_NO_CERT));
		m_ok.EnableWindow(FALSE);
	}
	m_cert.SetCurSel(0);

	static const UINT kReasonIDs[] = {
		IDS_SIG_REASON_AUTHOR, IDS_SIG_REASON_REVIEWED, IDS_SIG_REASON_APPROVED,
		IDS_SIG_REASON_ACCURATE, IDS_SIG_REASON_TERMS, IDS_SIG_REASON_PART
	};
	for (int i = 0; i < _countof(kReasonIDs); i++) m_reason.AddString(SigStr(kReasonIDs[i]));
	m_reason.SetCurSel(0);

	if (m_nMode == 0) {
		
		m_perm.ShowWindow(SW_HIDE);
		if (CWnd* p = GetDlgItem(IDC_SIG_PERM_LABEL)) p->ShowWindow(SW_HIDE);
		m_lock.ShowWindow(SW_SHOW);
		m_lock.SetCheck(BST_UNCHECKED);
	}
	else {
		m_lock.ShowWindow(SW_HIDE);
		m_perm.AddString(SigStr(IDS_SIG_PERM_NONE));
		m_perm.AddString(SigStr(IDS_SIG_PERM_FORMS));
		m_perm.AddString(SigStr(IDS_SIG_PERM_ANNOT));
		m_perm.SetCurSel(0);
	}
	if (m_nMode == 2) {
		m_preview.ShowWindow(SW_HIDE);
		m_style.ShowWindow(SW_HIDE);
		m_editStyle.ShowWindow(SW_HIDE);
	}

	m_style.AddString(SigStr(IDS_SIG_STYLE_STANDARD));
	m_style.AddString(SigStr(IDS_SIG_STYLE_CORPORATE));
	m_style.AddString(SigStr(IDS_SIG_STYLE_SIMPLE));
	m_style.SetCurSel(0);
	m_location.SetWindowText(SigStr(IDS_SIG_DEFAULT_LOCATION));

	m_bInitDone = TRUE;
	UpdatePreview();
	return TRUE;
}

int CSignatureSignDlg::SelectedCert()
{
	int i = m_cert.GetCurSelItem();
	if (i < 0 || i >= m_store.Count()) return -1;
	return i;
}

CString CSignatureSignDlg::CurrentReason()
{
	int i = m_reason.GetCurSelItem();
	CString s;
	if (i >= 0) m_reason.GetLBText(i, s);
	return s;
}

CString CSignatureSignDlg::CurrentLocation()
{
	CString s;
	m_location.GetWindowText(s);
	return s;
}

int CSignatureSignDlg::CurrentMdp()
{
	if (m_nMode == 0) return m_lock.GetCheck() == BST_CHECKED ? 1 : 0;
	int i = m_perm.GetCurSelItem();
	return i < 0 ? 1 : i + 1;
}

void CSignatureSignDlg::UpdatePreview()
{
	int i = SelectedCert();
	if (i < 0) { m_preview.Clear(); return; }
	if (CWnd* p = GetDlgItem(IDC_SIG_ISSUER)) {
		const DigitalCertItem* item = m_store.Get(i);
		CString cs;
		cs.Format(SigStr(IDS_SIG_ISSUER_LINE), item->issuer.c_str(), item->valid_to.c_str(),
			item->expired ? (LPCWSTR)SigStr(IDS_SIG_EXPIRED_SUFFIX) : L"");
		SetDlgItemText(IDC_SIG_ISSUER, cs);
	}
	m_preview.SetData(m_store.Get(i), CurrentReason(), CurrentLocation(), W(NowString()), m_appearance);
}

void CSignatureSignDlg::OnCertChanged()
{
	if (!m_bInitDone) return;
	UpdatePreview();
}

LRESULT CSignatureSignDlg::OnComboSelChange(WPARAM wParam, LPARAM)
{
	
	
	UINT id = (UINT)wParam;
	if (id == IDC_SIG_CERT) OnCertChanged();
	else if (id == IDC_SIG_REASON) OnReasonChanged();
	else if (id == IDC_SIG_STYLE) OnStyleChanged();
	return 0;
}

void CSignatureSignDlg::OnReasonChanged()
{
	if (!m_bInitDone) return;
	UpdatePreview();
}

void CSignatureSignDlg::OnLocationChanged()
{
	if (!m_bInitDone) return;
	UpdatePreview();
}

void CSignatureSignDlg::OnStyleChanged()
{
	int i = m_style.GetCurSelItem();
	m_appearance.style = i < 0 ? 0 : i;
	UpdatePreview();
}

void CSignatureSignDlg::OnCertInfo()
{
	int i = SelectedCert();
	if (i < 0) return;
	CSignatureIdsDlg dlg(&m_store, this);
	dlg.DoModal();
}

void CSignatureSignDlg::OnNewCert()
{
	CSignatureNewCertDlg dlg(this);
	if (dlg.DoModal() == IDOK) ReloadCerts(dlg.m_thumb);
}

void CSignatureSignDlg::ReloadCerts(const CString& selectThumb)
{
	m_store.LoadMyStore(TRUE);
	m_cert.Clear();
	for (int i = 0; i < m_store.Count(); i++) {
		const DigitalCertItem* item = m_store.Get(i);
		CString name = W(item->name);
		if (name.IsEmpty()) name = W(item->issuer);
		m_cert.AddString(name);
	}
	int sel = 0;
	if (!selectThumb.IsEmpty()) {
		int idx = m_store.FindByThumbprint(std::wstring(selectThumb));
		if (idx >= 0) sel = idx;
	}
	m_cert.SetCurSel(sel);
	if (m_store.Count() == 0) m_ok.EnableWindow(FALSE);
	else m_ok.EnableWindow(TRUE);
	UpdatePreview();
}

void CSignatureSignDlg::OnEditStyle()
{
	int i = SelectedCert();
	CSignatureStyleDlg dlg(m_appearance, i >= 0 ? m_store.Get(i) : NULL,
		CurrentReason(), CurrentLocation(), this);
	if (dlg.DoModal() == IDOK) {
		m_appearance = dlg.m_opt;
		m_style.SetCurSel((int)m_appearance.style);
		UpdatePreview();
	}
}

void CSignatureSignDlg::OnOK()
{
	int ci = SelectedCert();
	if (ci < 0) {
		SigPrompt(this, SigStr(IDS_SIG_NO_CERT));
		return;
	}
	if (m_pDoc == NULL || m_pPage == NULL) return;

	CString defName = m_csSourcePath;
	if (defName.IsEmpty()) defName = L"signed.pdf";
	else {
		int dot = defName.ReverseFind(L'.');
		if (dot > 0) defName = defName.Left(dot);
		defName += L"_signed.pdf";
	}
	CFileDialog saveDlg(FALSE, L"pdf", defName, OFN_OVERWRITEPROMPT | OFN_PATHMUSTEXIST,
		L"PDF Files (*.pdf)|*.pdf||", this);
	if (saveDlg.DoModal() != IDOK) return;
	CString outPath = saveDlg.GetPathName();

	CString tempPng;
	if (m_nMode != 2) {
		wchar_t tmpDir[MAX_PATH] = { 0 };
		GetTempPathW(MAX_PATH, tmpDir);
		tempPng.Format(L"%sarkopdf_sig_%u.png", tmpDir, GetTickCount());
		int pxW = 720;
		int pxH = m_rect.Width() > 1 ? (int)(720.0f * m_rect.Height() / m_rect.Width()) : 160;
		if (pxH < 60) pxH = 60;
		if (pxH > 420) pxH = 420;
		const DigitalCertItem* item = m_store.Get(ci);
		if (!RenderSignatureAppearance(std::wstring(tempPng), pxW, pxH, *item,
			std::wstring(CurrentReason()), std::wstring(CurrentLocation()),
			NowString(), m_appearance)) {
			SigPrompt(this, SigStr(IDS_SIG_RENDER_FAIL));
			return;
		}
	}

	int ret = SignPageWithCert(m_pDoc, m_pPage, m_rect, m_store, ci,
		std::wstring(CurrentReason()), std::wstring(CurrentLocation()),
		CurrentMdp(), std::wstring(tempPng), outPath);
	if (!tempPng.IsEmpty()) DeleteFile(tempPng);

	if (ret != 0) {
		CString cs;
		cs.Format(SigStr(IDS_SIG_SIGN_FAIL), ret);
		SigPrompt(this, cs);
		return;
	}
	m_bSigned = TRUE;
	m_signedPath = outPath;
	CRedactUiDlg::OnOK();
}



BEGIN_MESSAGE_MAP(CSignatureStatusDlg, CRedactUiDlg)
	ON_BN_CLICKED(IDC_SIG_INFO_PROPS, OnProps)
END_MESSAGE_MAP()

CSignatureStatusDlg::CSignatureStatusDlg(const DigitalSignatureItem& item, CDigitalCertStore* store, CWnd* parent)
	: CRedactUiDlg(IDD_SIG_STATUS, parent)
	, m_item(item)
	, m_pStore(store)
{
}

BOOL CSignatureStatusDlg::OnInitDialog()
{
	CRedactUiDlg::OnInitDialog();
	_SetDialogFont(this);
	m_icon.SubclassDlgItem(IDC_SIG_STATUS_ICON, this);
	m_icon.SetStatus(m_item.status);
	m_props.SubclassDlgItem(IDC_SIG_INFO_PROPS, this);
	m_close.SubclassDlgItem(IDCANCEL, this);
	SkinSecondaryBtn(m_props);
	SkinCloseBtn(m_close);
	SetWindowText(SigStr(IDS_SIG_STATUS_TITLE));
	CString cs = StatusText(m_item.status) + L"\r\n\r\n";
	CString line;
	line.Format(SigStr(IDS_SIG_LBL_SIGNER), m_item.signer.c_str()); cs += line + L"\r\n";
	line.Format(SigStr(IDS_SIG_LBL_TIME), m_item.time.c_str()); cs += line + L"\r\n";
	line.Format(SigStr(IDS_SIG_LBL_FIELD), m_item.field.c_str(), m_item.page + 1); cs += line + L"\r\n";
	line.Format(SigStr(IDS_SIG_LBL_FORMAT), m_item.sub_filter.c_str()); cs += line + L"\r\n";
	line.Format(SigStr(IDS_SIG_LBL_CERT), m_item.issuer.c_str()); cs += line + L"\r\n";
	line.Format(SigStr(IDS_SIG_LBL_CHECKED), m_item.checked.c_str()); cs += line;
	cs += L"\r\n\r\n";
	cs += SigStr(m_item.status == DSIG_VALID ? IDS_SIG_STATUS_DESC_VALID
		: m_item.status == DSIG_EXPIRED ? IDS_SIG_STATUS_DESC_EXPIRED
		: m_item.status == DSIG_INVALID ? IDS_SIG_STATUS_DESC_INVALID
		: IDS_SIG_STATUS_DESC_UNKNOWN);
	SetDlgItemText(IDC_SIG_INFO_TEXT, cs);
	return TRUE;
}

void CSignatureStatusDlg::OnProps()
{
	CSignaturePropsDlg dlg(m_item, m_pStore, this);
	dlg.DoModal();
}

BEGIN_MESSAGE_MAP(CSignaturePropsDlg, CRedactUiDlg)
	ON_BN_CLICKED(IDC_SIG_IDS_VIEWCERT, OnShowCert)
END_MESSAGE_MAP()

CSignaturePropsDlg::CSignaturePropsDlg(const DigitalSignatureItem& item, CDigitalCertStore* store, CWnd* parent)
	: CRedactUiDlg(IDD_SIG_PROPS, parent)
	, m_item(item)
	, m_pStore(store)
{
}

BOOL CSignaturePropsDlg::OnInitDialog()
{
	CRedactUiDlg::OnInitDialog();
	_SetDialogFont(this);
	m_icon.SubclassDlgItem(IDC_SIG_PROPS_ICON, this);
	m_icon.SetStatus(m_item.status);
	m_showCert.SubclassDlgItem(IDC_SIG_IDS_VIEWCERT, this);
	m_close.SubclassDlgItem(IDCANCEL, this);
	SkinSecondaryBtn(m_showCert);
	SkinCloseBtn(m_close);
	SetWindowText(SigStr(IDS_SIG_PROPS_TITLE));
	CString cs = StatusText(m_item.status) + L"\r\n\r\n";
	CString line;
	line.Format(SigStr(IDS_SIG_LBL_SIGNER), m_item.signer.c_str()); cs += line + L"\r\n";
	line.Format(SigStr(IDS_SIG_LBL_REASON), m_item.reason.c_str()); cs += line + L"\r\n";
	line.Format(SigStr(IDS_SIG_LBL_DATE), m_item.time.c_str()); cs += line + L"\r\n";
	line.Format(SigStr(IDS_SIG_LBL_LOCATION), m_item.location.c_str()); cs += line + L"\r\n";
	line.Format(SigStr(IDS_SIG_LBL_FIELD), m_item.field.c_str(), m_item.page + 1); cs += line + L"\r\n";
	line.Format(SigStr(IDS_SIG_LBL_FORMAT), m_item.sub_filter.c_str()); cs += line + L"\r\n\r\n";
	line.Format(SigStr(IDS_SIG_LBL_ISSUER), m_item.issuer.c_str()); cs += line + L"\r\n";
	line.Format(SigStr(IDS_SIG_LBL_THUMB), m_item.thumbprint.c_str()); cs += line + L"\r\n\r\n";
	cs += SigStr(IDS_SIG_VALIDITY_TITLE) + L"\r\n  ";
	line.Format(SigStr(IDS_SIG_LBL_INTEGRITY),
		m_item.status == DSIG_INVALID ? (LPCWSTR)SigStr(IDS_SIG_MODIFIED)
		: m_item.status == DSIG_EXPIRED ? (LPCWSTR)SigStr(IDS_SIG_CERT_INTACT_EXPIRED)
		: (LPCWSTR)SigStr(IDS_SIG_NOT_MODIFIED));
	cs += line + L"\r\n  ";
	line.Format(SigStr(IDS_SIG_LBL_CERT_STATUS),
		m_item.status == DSIG_EXPIRED ? (LPCWSTR)SigStr(IDS_SIG_STATUS_EXPIRED)
		: (LPCWSTR)SigStr(IDS_SIG_STATUS_VALID));
	cs += line;
	SetDlgItemText(IDC_SIG_INFO_TEXT, cs);
	if (CWnd* pClose = GetDlgItem(IDCANCEL)) pClose->SetFocus();
	if (CEdit* pEdit = (CEdit*)GetDlgItem(IDC_SIG_INFO_TEXT)) {
		pEdit->SetSel(0, 0, FALSE);
		pEdit->HideCaret();
	}
	return TRUE;
}

void CSignaturePropsDlg::OnShowCert()
{
	if (NULL == m_pStore) return;
	int i = m_pStore->FindByThumbprint(m_item.thumbprint);
	if (i < 0) {
		SigPrompt(this, SigStr(IDS_SIG_CERT_NOT_IN_STORE));
		return;
	}
	CryptUIDlgViewContext(CERT_STORE_CERTIFICATE_CONTEXT, m_pStore->Cert(i), GetSafeHwnd(), NULL, 0, NULL);
}



BEGIN_MESSAGE_MAP(CSignatureIdsDlg, CRedactUiDlg)
	ON_LBN_SELCHANGE(IDC_SIG_IDS_LIST, OnSelChanged)
	ON_BN_CLICKED(IDC_SIG_IDS_VIEWCERT, OnViewCert)
	ON_BN_CLICKED(IDC_SIG_IDS_NEWCERT, OnNewCert)
	ON_BN_CLICKED(IDC_SIG_IDS_IMPORT, OnImport)
END_MESSAGE_MAP()

CSignatureIdsDlg::CSignatureIdsDlg(CDigitalCertStore* store, CWnd* parent)
	: CRedactUiDlg(IDD_SIG_IDS, parent)
	, m_pStore(store)
{
}

BOOL CSignatureIdsDlg::OnInitDialog()
{
	CRedactUiDlg::OnInitDialog();
	_SetDialogFont(this);
	m_viewCert.SubclassDlgItem(IDC_SIG_IDS_VIEWCERT, this);
	m_newCert.SubclassDlgItem(IDC_SIG_IDS_NEWCERT, this);
	m_import.SubclassDlgItem(IDC_SIG_IDS_IMPORT, this);
	m_close.SubclassDlgItem(IDCANCEL, this);
	SkinSecondaryBtn(m_viewCert);
	SkinSecondaryBtn(m_newCert);
	SkinSecondaryBtn(m_import);
	SkinCloseBtn(m_close);
	SetWindowText(SigStr(IDS_SIG_IDS_TITLE));
	m_list.SubclassDlgItem(IDC_SIG_IDS_LIST, this);
	m_list.ResetContent();
	if (m_pStore) {
		for (int i = 0; i < m_pStore->Count(); i++) {
			const DigitalCertItem* item = m_pStore->Get(i);
			CString name = W(item->name);
			if (name.IsEmpty()) name = W(item->issuer);
			m_list.AddString(name);
		}
	}
	if (m_list.GetCount() > 0) m_list.SetCurSel(0);
	UpdateDetail();
	return TRUE;
}

void CSignatureIdsDlg::UpdateDetail()
{
	int i = m_list.GetCurSel();
	if (i < 0 || NULL == m_pStore || i >= m_pStore->Count()) {
		SetDlgItemText(IDC_SIG_IDS_DETAIL, SigStr(IDS_SIG_IDS_EMPTY));
		return;
	}
	const DigitalCertItem* item = m_pStore->Get(i);
	CString cs = W(item->name) + L"\r\n\r\n";
	CString line;
	line.Format(SigStr(IDS_SIG_LBL_ISSUER), item->issuer.c_str()); cs += line + L"\r\n";
	line.Format(SigStr(IDS_SIG_LBL_VALID_PERIOD), item->valid_from.c_str(), item->valid_to.c_str(),
		item->expired ? (LPCWSTR)SigStr(IDS_SIG_EXPIRED_SUFFIX) : L""); cs += line + L"\r\n";
	line.Format(SigStr(IDS_SIG_LBL_KEY_USAGE),
		item->usage.empty() ? (LPCWSTR)SigStr(IDS_SIG_USAGE_DIGITAL_SIGNATURE) : item->usage.c_str());
	cs += line + L"\r\n";
	line.Format(SigStr(IDS_SIG_LBL_THUMB), item->thumbprint.c_str()); cs += line + L"\r\n\r\n";
	cs += SigStr(IDS_SIG_IDS_STORE_NOTE);
	SetDlgItemText(IDC_SIG_IDS_DETAIL, cs);
}

void CSignatureIdsDlg::OnSelChanged()
{
	UpdateDetail();
}

void CSignatureIdsDlg::OnViewCert()
{
	int i = m_list.GetCurSel();
	if (i < 0 || NULL == m_pStore) return;
	CryptUIDlgViewContext(CERT_STORE_CERTIFICATE_CONTEXT, m_pStore->Cert(i), GetSafeHwnd(), NULL, 0, NULL);
}

void CSignatureIdsDlg::OnNewCert()
{
	CSignatureNewCertDlg dlg(this);
	if (dlg.DoModal() != IDOK || NULL == m_pStore) return;
	CString select = dlg.m_thumb;
	m_pStore->LoadMyStore(TRUE);
	m_list.ResetContent();
	for (int i = 0; i < m_pStore->Count(); i++) {
		const DigitalCertItem* item = m_pStore->Get(i);
		CString name = W(item->name);
		if (name.IsEmpty()) name = W(item->issuer);
		m_list.AddString(name);
	}
	int sel = m_pStore->FindByThumbprint(std::wstring(select));
	if (sel < 0 && m_list.GetCount() > 0) sel = 0;
	if (sel >= 0) m_list.SetCurSel(sel);
	UpdateDetail();
}

void CSignatureIdsDlg::OnImport()
{
	SigPrompt(this, SigStr(IDS_SIG_IDS_IMPORT_MSG));
}



BEGIN_MESSAGE_MAP(CSignaturePrefsDlg, CRedactUiDlg)
END_MESSAGE_MAP()

CSignaturePrefsDlg::CSignaturePrefsDlg(CWnd* parent)
	: CRedactUiDlg(IDD_SIG_PREFS, parent)
{
}

BOOL CSignaturePrefsDlg::OnInitDialog()
{
	CRedactUiDlg::OnInitDialog();
	_SetDialogFont(this);
	m_verify.SubclassDlgItem(IDC_SIG_PREF_VERIFY, this);
	m_instant.SubclassDlgItem(IDC_SIG_PREF_INSTANT, this);
	m_save.SubclassDlgItem(IDC_SIG_PREF_SAVECOPY, this);
	m_ok.SubclassDlgItem(IDOK, this);
	m_cancel.SubclassDlgItem(IDCANCEL, this);
	CSkinMgr::SetDlgOkCancelBtnsColor(&m_ok, &m_cancel);
	RedactSkinCheck(m_verify);
	RedactSkinCheck(m_instant);
	RedactSkinCheck(m_save);
	m_verify.SetCheck(AfxGetApp()->GetProfileInt(L"DigitalSignature", L"VerifyOnOpen", 1) ? BST_CHECKED : BST_UNCHECKED);
	m_instant.SetCheck(AfxGetApp()->GetProfileInt(L"DigitalSignature", L"InstantSign", 0) ? BST_CHECKED : BST_UNCHECKED);
	m_save.SetCheck(AfxGetApp()->GetProfileInt(L"DigitalSignature", L"SaveCopy", 1) ? BST_CHECKED : BST_UNCHECKED);
	return TRUE;
}

void CSignaturePrefsDlg::OnOK()
{
	AfxGetApp()->WriteProfileInt(L"DigitalSignature", L"VerifyOnOpen", m_verify.GetCheck() == BST_CHECKED);
	AfxGetApp()->WriteProfileInt(L"DigitalSignature", L"InstantSign", m_instant.GetCheck() == BST_CHECKED);
	AfxGetApp()->WriteProfileInt(L"DigitalSignature", L"SaveCopy", m_save.GetCheck() == BST_CHECKED);
	CRedactUiDlg::OnOK();
}



BEGIN_MESSAGE_MAP(CSignatureOpenNoticeDlg, CRedactUiDlg)
	ON_BN_CLICKED(IDC_SIG_NOTICE_PANEL, OnPanel)
END_MESSAGE_MAP()

CSignatureOpenNoticeDlg::CSignatureOpenNoticeDlg(const std::vector<DigitalSignatureItem>& items, CWnd* parent)
	: CRedactUiDlg(IDD_SIG_NOTICE, parent)
	, m_items(items)
{
}

BOOL CSignatureOpenNoticeDlg::OnInitDialog()
{
	CRedactUiDlg::OnInitDialog();
	_SetDialogFont(this);
	m_icon.SubclassDlgItem(IDC_SIG_NOTICE_ICON, this);
	m_panel.SubclassDlgItem(IDC_SIG_NOTICE_PANEL, this);
	m_close.SubclassDlgItem(IDCANCEL, this);
	SkinSecondaryBtn(m_panel);
	SkinCloseBtn(m_close);
	SetWindowText(SigStr(IDS_SIG_TITLE));

	int valid = 0, invalid = 0, expired = 0, unknown = 0;
	CString cs;
	cs.Format(SigStr(IDS_SIG_NOTICE_HEADER), (int)m_items.size());
	for (size_t i = 0; i < m_items.size(); i++) {
		const DigitalSignatureItem& it = m_items[i];
		CString line;
		line.Format(SigStr(IDS_SIG_NOTICE_LINE),
			it.signer.c_str(), StatusText(it.status).GetString(),
			it.field.c_str(), it.page + 1);
		cs += line;
		if (it.status == DSIG_VALID) valid++;
		else if (it.status == DSIG_INVALID) invalid++;
		else if (it.status == DSIG_EXPIRED) expired++;
		else unknown++;
	}
	cs += SigStr(IDS_SIG_NOTICE_EDIT_WARNING);
	if (invalid > 0) {
		CString warn;
		warn.Format(SigStr(IDS_SIG_NOTICE_INVALID_WARNING), invalid);
		cs += warn;
	}
	DigSigStatus overall = DSIG_VALID;
	if (invalid > 0) overall = DSIG_INVALID;
	else if (expired > 0) overall = DSIG_EXPIRED;
	else if (unknown > 0) overall = DSIG_UNKNOWN;
	m_icon.SetStatus(overall);
	SetDlgItemText(IDC_SIG_INFO_TEXT, cs);
	return TRUE;
}

void CSignatureOpenNoticeDlg::OnPanel()
{
	EndDialog(IDOK);
}



BEGIN_MESSAGE_MAP(CSignatureEditWarnDlg, CRedactUiDlg)
	ON_BN_CLICKED(IDC_SIG_EDIT_CONTINUE, OnContinue)
END_MESSAGE_MAP()

CSignatureEditWarnDlg::CSignatureEditWarnDlg(CWnd* parent)
	: CRedactUiDlg(IDD_SIG_EDITWARN, parent)
{
}

BOOL CSignatureEditWarnDlg::OnInitDialog()
{
	CRedactUiDlg::OnInitDialog();
	_SetDialogFont(this);
	m_continue.SubclassDlgItem(IDC_SIG_EDIT_CONTINUE, this);
	m_cancel.SubclassDlgItem(IDCANCEL, this);
	CSkinMgr* p = CSkinMgr::Get();
	if (p) {
		m_continue.SetBgClr(p->m_clrDlgBg);
		Color red = p->m_clrDlgBtnOk_Red;
		m_continue.SetColors(red, red, p->m_clrDlgBtnOkDisable);
		m_continue.SetBorderColors(red, red, p->m_clrDlgBtnOkDisable);
		m_continue.SetTextColors(p->m_clrDlgBtnOkText, p->m_clrDlgBtnOkText,
			p->m_clrDlgBtnOkTextDisable);
	}
	CSkinMgr::SetDlgOkCancelBtnsColor(NULL, &m_cancel);
	SetDlgItemText(IDC_SIG_INFO_TEXT, SigStr(IDS_SIG_EDIT_WARN));
	return TRUE;
}

void CSignatureEditWarnDlg::OnContinue()
{
	EndDialog(IDOK);
}

int ShowSignedEditWarning(CWnd* parent)
{
	CSignatureEditWarnDlg dlg(parent);
	return dlg.DoModal();
}



BEGIN_MESSAGE_MAP(CSignatureNewCertDlg, CRedactUiDlg)
END_MESSAGE_MAP()

CSignatureNewCertDlg::CSignatureNewCertDlg(CWnd* parent)
	: CRedactUiDlg(IDD_SIG_NEWCERT, parent)
{
}

BOOL CSignatureNewCertDlg::OnInitDialog()
{
	CRedactUiDlg::OnInitDialog();
	_SetDialogFont(this);
	m_name.SubclassDlgItem(IDC_SIG_NEWCERT_NAME, this);
	m_email.SubclassDlgItem(IDC_SIG_NEWCERT_EMAIL, this);
	m_org.SubclassDlgItem(IDC_SIG_NEWCERT_ORG, this);
	m_dept.SubclassDlgItem(IDC_SIG_NEWCERT_DEPT, this);
	m_days.SubclassDlgItem(IDC_SIG_NEWCERT_DAYS, this);
	m_ok.SubclassDlgItem(IDOK, this);
	m_cancel.SubclassDlgItem(IDCANCEL, this);
	RedactSkinEdit(m_name);
	RedactSkinEdit(m_email);
	RedactSkinEdit(m_org);
	RedactSkinEdit(m_dept);
	RedactSkinEdit(m_days);
	CSkinMgr::SetDlgOkCancelBtnsColor(&m_ok, &m_cancel);
	m_days.SetWindowText(L"1");

	RedactCreateSkinCombo(m_country, IDC_SIG_NEWCERT_COUNTRY, this);
	m_country.AddString(SigStr(IDS_SIG_COUNTRY_NONE));
	wchar_t sysCountry[8] = { 0 };
	GetLocaleInfoW(LOCALE_USER_DEFAULT, LOCALE_SISO3166CTRYNAME, sysCountry, 8);
	int sel = 0;
	for (int i = 0; i < _countof(kSigCountries); i++) {
		CString cs;
		cs.Format(L"%s (%s)", kSigCountries[i].name, kSigCountries[i].code);
		m_country.AddString(cs);
		if (sysCountry[0] && 0 == wcscmp(sysCountry, kSigCountries[i].code)) sel = i + 1;
	}
	m_country.SetCurSel(sel);

	m_name.SetFocus();
	return TRUE;
}

void CSignatureNewCertDlg::OnOK()
{
	CString name, email, days, org, dept, country;
	m_name.GetWindowText(name);
	m_email.GetWindowText(email);
	m_org.GetWindowText(org);
	m_dept.GetWindowText(dept);
	m_days.GetWindowText(days);
	name.Trim();
	email.Trim();
	org.Trim();
	dept.Trim();
	int ci = m_country.GetCurSelItem();
	if (ci > 0 && ci <= _countof(kSigCountries)) country = kSigCountries[ci - 1].code;
	if (name.IsEmpty()) {
		SigPrompt(this, SigStr(IDS_SIG_NEWCERT_NAME_REQUIRED));
		m_name.SetFocus();
		return;
	}
	if (!country.IsEmpty()) {
		if (country.GetLength() != 2 || !iswalpha(country[0]) || !iswalpha(country[1])) {
			SigPrompt(this, SigStr(IDS_SIG_NEWCERT_COUNTRY_INVALID));
			m_country.SetFocus();
			return;
		}
	}
	if (!email.IsEmpty()) {
		
		int at = email.Find(L'@');
		int dot = email.ReverseFind(L'.');
		BOOL bOk = at > 0 && at == email.ReverseFind(L'@')
			&& dot > at + 1 && dot < email.GetLength() - 1
			&& email.FindOneOf(L" \t\r\n") < 0;
		if (bOk) {
			CString domain = email.Mid(at + 1);
			bOk = domain.Find(L'.') > 0 && domain.Find(L"..") < 0;
		}
		if (!bOk) {
			SigPrompt(this, SigStr(IDS_SIG_NEWCERT_EMAIL_INVALID));
			m_email.SetFocus();
			return;
		}
	}
	int nDays = _wtoi(days) * 365;
	if (nDays < 1) nDays = 365;
	if (nDays > 365 * 20) nDays = 365 * 20;
	std::wstring thumb;
	if (!CreateSelfSignedSigningCert(std::wstring(name), std::wstring(email), nDays, &thumb,
		std::wstring(org), std::wstring(dept), std::wstring(country))) {
		SigPrompt(this, SigStr(IDS_SIG_NEWCERT_FAIL));
		return;
	}
	m_thumb = thumb.c_str();
	CRedactUiDlg::OnOK();
}



BEGIN_MESSAGE_MAP(CSignatureStyleDlg, CRedactUiDlg)
	ON_CBN_SELCHANGE(IDC_SIG_ST_GRAPHIC, OnChanged)
	ON_EN_CHANGE(IDC_SIG_ST_OPACITY, OnChanged)
	ON_EN_CHANGE(IDC_SIG_ST_GRAPHIC_TEXT, OnChanged)
	ON_BN_CLICKED(IDC_SIG_ST_NAME, OnChanged)
	ON_BN_CLICKED(IDC_SIG_ST_DATE, OnChanged)
	ON_BN_CLICKED(IDC_SIG_ST_REASON, OnChanged)
	ON_BN_CLICKED(IDC_SIG_ST_LOCATION, OnChanged)
	ON_BN_CLICKED(IDC_SIG_ST_LABELS, OnChanged)
	ON_BN_CLICKED(IDC_SIG_ST_DN, OnChanged)
	ON_BN_CLICKED(IDC_SIG_ST_LOGO, OnChanged)
	ON_BN_CLICKED(IDC_SIG_ST_GRAPHIC_BROWSE, OnBrowseGraphic)
	ON_BN_CLICKED(IDC_SIG_ST_OPACITY_UP, OnOpacityUp)
	ON_BN_CLICKED(IDC_SIG_ST_OPACITY_DOWN, OnOpacityDown)
	ON_WM_HSCROLL()
	ON_MESSAGE(UMSG_COMBO_SEL_CHANGE, OnComboSelChange)
END_MESSAGE_MAP()

CSignatureStyleDlg::CSignatureStyleDlg(const SigAppearanceOptions& opt, const DigitalCertItem* cert,
	const CString& reason, const CString& location, CWnd* parent)
	: CRedactUiDlg(IDD_SIG_STYLE, parent)
	, m_opt(opt)
	, m_pCert(cert)
	, m_reason(reason)
	, m_location(location)
{
}

BOOL CSignatureStyleDlg::OnInitDialog()
{
	CRedactUiDlg::OnInitDialog();
	_SetDialogFont(this);
	CSkinMgr* pSkin = CSkinMgr::Get();
	m_opacity.SubclassDlgItem(IDC_SIG_ST_OPACITY, this);
	m_graphicText.SubclassDlgItem(IDC_SIG_ST_GRAPHIC_TEXT, this);
	m_opacitySlider.SubclassDlgItem(IDC_SIG_ST_OPACITY_SLIDER, this);
	m_opacityUp.SubclassDlgItem(IDC_SIG_ST_OPACITY_UP, this);
	m_opacityDown.SubclassDlgItem(IDC_SIG_ST_OPACITY_DOWN, this);
	m_browse.SubclassDlgItem(IDC_SIG_ST_GRAPHIC_BROWSE, this);
	m_ok.SubclassDlgItem(IDOK, this);
	m_cancel.SubclassDlgItem(IDCANCEL, this);
	SkinSecondaryBtn(m_browse);
	CSkinMgr::SetDlgOkCancelBtnsColor(&m_ok, &m_cancel);
	m_name.SubclassDlgItem(IDC_SIG_ST_NAME, this);
	m_date.SubclassDlgItem(IDC_SIG_ST_DATE, this);
	m_reasonChk.SubclassDlgItem(IDC_SIG_ST_REASON, this);
	m_locationChk.SubclassDlgItem(IDC_SIG_ST_LOCATION, this);
	m_labels.SubclassDlgItem(IDC_SIG_ST_LABELS, this);
	m_dn.SubclassDlgItem(IDC_SIG_ST_DN, this);
	m_logo.SubclassDlgItem(IDC_SIG_ST_LOGO, this);
	m_preview.SubclassDlgItem(IDC_SIG_ST_PREVIEW, this);
	RedactCreateSkinCombo(m_graphic, IDC_SIG_ST_GRAPHIC, this);
	RedactSkinEdit(m_opacity);
	RedactSkinEdit(m_graphicText);
	RedactSkinCheck(m_name); RedactSkinCheck(m_date); RedactSkinCheck(m_reasonChk);
	RedactSkinCheck(m_locationChk); RedactSkinCheck(m_labels); RedactSkinCheck(m_dn); RedactSkinCheck(m_logo);

	m_graphic.AddString(SigStr(IDS_SIG_GRAPHIC_NONE));
	m_graphic.AddString(SigStr(IDS_SIG_GRAPHIC_IMPORT));
	m_graphic.AddString(SigStr(IDS_SIG_GRAPHIC_NAME));
	m_graphic.SetCurSel(m_opt.graphic < 0 || m_opt.graphic > 2 ? 1 : m_opt.graphic);
	CString cs;
	cs.Format(L"%d", m_opt.opacity);
	m_opacity.SetWindowText(cs);
	if (pSkin) {
		pSkin->LoadDlgEditArrows();
		m_opacitySlider.SetRange(20, 100);
		m_opacitySlider.SetPos(m_opt.opacity);
		m_opacitySlider.SetBackColor(pSkin->m_clrDlgBg.ToCOLORREF());
		m_opacitySlider.SetBgClr(pSkin->m_clrDlgBtnOk.ToCOLORREF());
		m_opacitySlider.SetThumbRingColor(pSkin->m_clrDlgBtnOk.ToCOLORREF());
		m_opacityUp.SetColors(pSkin->m_clrDlgEditBg.ToCOLORREF(),
			pSkin->m_clrDlgBtnHov.ToCOLORREF(), pSkin->m_clrDlgBtnCold.ToCOLORREF());
		m_opacityUp.SetBgClr(pSkin->m_clrDlgEditBg.ToCOLORREF());
		m_opacityUp.SetImgs(pSkin->GetDlgEditUpArrowIcon(), NULL, NULL);
		m_opacityDown.SetColors(pSkin->m_clrDlgEditBg.ToCOLORREF(),
			pSkin->m_clrDlgBtnHov.ToCOLORREF(), pSkin->m_clrDlgBtnCold.ToCOLORREF());
		m_opacityDown.SetBgClr(pSkin->m_clrDlgEditBg.ToCOLORREF());
		m_opacityDown.SetImgs(pSkin->GetDlgEditDownArrowIcon(), NULL, NULL);
	}
	if (!m_opt.graphic_text.empty()) m_graphicText.SetWindowText(m_opt.graphic_text.c_str());
	else if (m_pCert) m_graphicText.SetWindowText(m_pCert->name.c_str());
	UpdateBrowseEnabled();
	UpdateBrowseEnabled();
	m_name.SetCheck(m_opt.show_name ? BST_CHECKED : BST_UNCHECKED);
	m_date.SetCheck(m_opt.show_date ? BST_CHECKED : BST_UNCHECKED);
	m_reasonChk.SetCheck(m_opt.show_reason ? BST_CHECKED : BST_UNCHECKED);
	m_locationChk.SetCheck(m_opt.show_location ? BST_CHECKED : BST_UNCHECKED);
	m_labels.SetCheck(m_opt.show_labels ? BST_CHECKED : BST_UNCHECKED);
	m_dn.SetCheck(m_opt.show_dn ? BST_CHECKED : BST_UNCHECKED);
	m_logo.SetCheck(m_opt.show_logo ? BST_CHECKED : BST_UNCHECKED);
	UpdatePreview();
	return TRUE;
}

void CSignatureStyleDlg::UpdatePreview()
{
	SigAppearanceOptions opt;
	int g = m_graphic.GetCurSelItem();
	opt.style = m_opt.style;
	opt.graphic = g < 0 ? 0 : g;
	opt.image_path = m_opt.image_path;
	CString gt;
	m_graphicText.GetWindowText(gt);
	gt.Trim();
	opt.graphic_text = std::wstring(gt);
	opt.show_name = m_name.GetCheck() == BST_CHECKED;
	opt.show_date = m_date.GetCheck() == BST_CHECKED;
	opt.show_reason = m_reasonChk.GetCheck() == BST_CHECKED;
	opt.show_location = m_locationChk.GetCheck() == BST_CHECKED;
	opt.show_labels = m_labels.GetCheck() == BST_CHECKED;
	opt.show_dn = m_dn.GetCheck() == BST_CHECKED;
	opt.show_logo = m_logo.GetCheck() == BST_CHECKED;
	CString cs;
	m_opacity.GetWindowText(cs);
	opt.opacity = _wtoi(cs);
	if (opt.opacity < 20) opt.opacity = 20;
	if (opt.opacity > 100) opt.opacity = 100;
	m_preview.SetData(m_pCert, m_reason, m_location, W(NowString()), opt);
}

void CSignatureStyleDlg::OnChanged()
{
	
	CString cs;
	m_opacity.GetWindowText(cs);
	int v = _wtoi(cs);
	if (v >= 20 && v <= 100 && m_opacitySlider.GetSafeHwnd()) {
		m_opacitySlider.SetPos(v);
	}
	UpdatePreview();
}

void CSignatureStyleDlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	if (pScrollBar && pScrollBar->GetSafeHwnd()
		&& pScrollBar->GetDlgCtrlID() == IDC_SIG_ST_OPACITY_SLIDER) {
		int v = m_opacitySlider.GetPos();
		if (v < 20) v = 20;
		if (v > 100) v = 100;
		CString cs;
		cs.Format(L"%d", v);
		m_opacity.SetWindowText(cs);
		UpdatePreview();
	}
	CRedactUiDlg::OnHScroll(nSBCode, nPos, pScrollBar);
}

LRESULT CSignatureStyleDlg::OnComboSelChange(WPARAM wParam, LPARAM)
{
	if ((UINT)wParam == IDC_SIG_ST_GRAPHIC) {
		if (m_graphic.GetCurSelItem() == 2) {
			CString cs;
			m_graphicText.GetWindowText(cs);
			if (cs.IsEmpty() && m_pCert) m_graphicText.SetWindowText(m_pCert->name.c_str());
		}
		UpdateBrowseEnabled();
		UpdatePreview();
	}
	return 0;
}

void CSignatureStyleDlg::UpdateBrowseEnabled()
{
	int g = m_graphic.GetCurSelItem();
	
	m_browse.EnableWindow(g == 1);
	m_graphicText.EnableWindow(g == 2);
}

void CSignatureStyleDlg::AdjustOpacity(int delta)
{
	CString cs;
	m_opacity.GetWindowText(cs);
	int v = _wtoi(cs) + delta;
	if (v < 20) v = 20;
	if (v > 100) v = 100;
	cs.Format(L"%d", v);
	m_opacity.SetWindowText(cs);
	if (m_opacitySlider.GetSafeHwnd()) m_opacitySlider.SetPos(v);
	UpdatePreview();
}

void CSignatureStyleDlg::OnOpacityUp()
{
	AdjustOpacity(1);
}

void CSignatureStyleDlg::OnOpacityDown()
{
	AdjustOpacity(-1);
}

void CSignatureStyleDlg::OnBrowseGraphic()
{
	CFileDialog dlg(TRUE, NULL, NULL, OFN_FILEMUSTEXIST,
		SigStr(IDS_SIG_IMAGE_FILTER), this);
	if (dlg.DoModal() != IDOK) return;
	m_opt.image_path = std::wstring(dlg.GetPathName());
	m_graphic.SetCurSel(1);
	UpdateBrowseEnabled();
	UpdatePreview();
}

void CSignatureStyleDlg::OnOK()
{
	int g = m_graphic.GetCurSelItem();
	m_opt.graphic = g < 0 ? 0 : g;
	CString gt;
	m_graphicText.GetWindowText(gt);
	gt.Trim();
	m_opt.graphic_text = std::wstring(gt);
	m_opt.show_name = m_name.GetCheck() == BST_CHECKED;
	m_opt.show_date = m_date.GetCheck() == BST_CHECKED;
	m_opt.show_reason = m_reasonChk.GetCheck() == BST_CHECKED;
	m_opt.show_location = m_locationChk.GetCheck() == BST_CHECKED;
	m_opt.show_labels = m_labels.GetCheck() == BST_CHECKED;
	m_opt.show_dn = m_dn.GetCheck() == BST_CHECKED;
	m_opt.show_logo = m_logo.GetCheck() == BST_CHECKED;
	CString cs;
	m_opacity.GetWindowText(cs);
	m_opt.opacity = _wtoi(cs);
	if (m_opt.opacity < 20) m_opt.opacity = 20;
	if (m_opt.opacity > 100) m_opt.opacity = 100;
	CRedactUiDlg::OnOK();
}
