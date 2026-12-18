#include "pch.h"
#include "redact_dialogs.h"

#include "redact_panel.h"
#include "redact_engine.h"

#include "../AmindPDF.h"
#include "../Amd_Language.h"
#include "../Utilities.h"
#include "../internalSDK/iAmdEdt_Document.h"
#include "../internalSDK/iAmdEdt_PageView.h"
#include "../PDSDK/include/ipdf_pagetext.h"
#include "../PDSDK/include/ipdf_document.h"
#include "../SkinMgr/SkinMgr.h"

#include <regex>
#include <string>
#include <vector>

static CString _Str(UINT id)
{
	return CAmdEdt_LanguageMgr::LoadString("AmindPDF", id);
}



BEGIN_MESSAGE_MAP(CRedactApplyDlg, CRedactUiDlg)
END_MESSAGE_MAP()

CRedactApplyDlg::CRedactApplyDlg(CWnd* pParent)
	: CRedactUiDlg(IDD_REDACT_APPLY, pParent)
	, m_nMarks(0)
	, m_nPages(0)
	, m_bBackup(TRUE)
	, m_bAttach(FALSE)
	, m_nRange(0)
	, m_nSignatures(0)
{
}

void CRedactApplyDlg::DoDataExchange(CDataExchange* pDX)
{
	CRedactUiDlg::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_REDACT_APPLY_BACKUP, m_chkBackup);
	DDX_Control(pDX, IDC_REDACT_APPLY_META, m_chkMeta);
	DDX_Control(pDX, IDC_REDACT_APPLY_ATTACH, m_chkAttach);
	DDX_Control(pDX, IDOK, m_btnOK);
	DDX_Control(pDX, IDCANCEL, m_btnCancel);
}

BOOL CRedactApplyDlg::OnInitDialog()
{
	CRedactUiDlg::OnInitDialog();
	_SetDialogFont(this);

	CString cs;
	cs.Format(_Str(IDS_REDACT_STATUS_FMT), m_nMarks, m_nPages);
	SetDlgItemText(IDC_REDACT_APPLY_SUMMARY, cs);

	CSkinMgr* pSkin = CSkinMgr::Get();
	RedactSkinCheck(m_chkBackup);
	RedactSkinCheck(m_chkMeta);
	RedactSkinCheck(m_chkAttach);
	CSkinMgr::SetDlgOkCancelBtnsColor(&m_btnOK, &m_btnCancel);

	RedactCreateSkinCombo(m_cmbRange, IDC_REDACT_APPLY_RANGE, this);
	m_cmbRange.AddString(_Str(IDS_REDACT_RANGE_ALL));
	m_cmbRange.AddString(_Str(IDS_REDACT_RANGE_CURRENT));
	m_cmbRange.SetCurSel(0);

	m_chkBackup.SetCheck(BST_CHECKED);
	
	m_chkMeta.EnableWindow(FALSE);
	m_chkAttach.EnableWindow(TRUE);

	
	
	if (m_nSignatures > 0) {
		CString csWarn;
		GetDlgItemText(IDC_REDACT_APPLY_WARN, csWarn);
		CString csSig;
		csSig.Format(_Str(IDS_REDACT_SIG_WARN), m_nSignatures);
		csWarn += L"\r\n";
		csWarn += csSig;
		SetDlgItemText(IDC_REDACT_APPLY_WARN, csWarn);

		
		CRect rcExtra(0, 0, 0, 16);
		MapDialogRect(&rcExtra);
		const int dy = rcExtra.Height();
		CWnd* pWarn = GetDlgItem(IDC_REDACT_APPLY_WARN);
		if (pWarn) {
			CRect rcWarn;
			pWarn->GetWindowRect(&rcWarn);
			ScreenToClient(&rcWarn);
			pWarn->SetWindowPos(NULL, 0, 0, rcWarn.Width(), rcWarn.Height() + dy,
				SWP_NOMOVE | SWP_NOZORDER);
		}
		CWnd* pBtns[2] = { GetDlgItem(IDOK), GetDlgItem(IDCANCEL) };
		for (int i = 0; i < 2; i++) {
			if (NULL == pBtns[i]) continue;
			CRect rcBtn;
			pBtns[i]->GetWindowRect(&rcBtn);
			ScreenToClient(&rcBtn);
			pBtns[i]->SetWindowPos(NULL, rcBtn.left, rcBtn.top + dy, 0, 0,
				SWP_NOSIZE | SWP_NOZORDER);
		}
	}
	return TRUE;
}

void CRedactApplyDlg::OnOK()
{
	m_nRange = m_cmbRange.GetCurSelItem();
	m_bBackup = m_chkBackup.GetCheck() == BST_CHECKED;
	m_bAttach = m_chkAttach.GetCheck() == BST_CHECKED;
	CRedactUiDlg::OnOK();
}



BEGIN_MESSAGE_MAP(CRedactProgressDlg, CRedactUiDlg)
END_MESSAGE_MAP()

CRedactProgressDlg::CRedactProgressDlg(CWnd* pParent)
	: CRedactUiDlg(IDD_REDACT_PROGRESS, pParent)
{
}

void CRedactProgressDlg::DoDataExchange(CDataExchange* pDX)
{
	CRedactUiDlg::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_REDACT_PROGRESS_BAR, m_progress);
}

BOOL CRedactProgressDlg::OnInitDialog()
{
	CRedactUiDlg::OnInitDialog();
	_SetDialogFont(this);
	CSkinMgr* pSkin = CSkinMgr::Get();
	if (pSkin) {
		m_progress.SetBkColor(pSkin->m_clrDlgEditBgCold.ToCOLORREF());
		m_progress.SetStartColor(pSkin->m_clrDlgBtnOk.ToCOLORREF());
		m_progress.SetEndColor(pSkin->m_clrDlgBtnOkHov.ToCOLORREF());
		m_progress.SetTextColor(pSkin->m_clrText61.ToCOLORREF());
	}
	m_progress.ShowPercent(FALSE);
	m_progress.SetRange(0, 100);
	m_progress.SetPos(0);
	return TRUE;
}

void CRedactProgressDlg::SetPercent(int percent)
{
	if (percent < 0) percent = 0;
	if (percent > 100) percent = 100;
	m_progress.SetPos(percent);
	CString cs;
	cs.Format(L"%d%%", percent);
	SetDlgItemText(IDC_REDACT_PROGRESS_TEXT, cs);
	UpdateWindow();
}



BEGIN_MESSAGE_MAP(CRedactSearchDlg, CRedactUiDlg)
	ON_BN_CLICKED(IDC_REDACT_SEARCH_SCAN, OnScan)
	ON_BN_CLICKED(IDC_REDACT_SEARCH_MARK, OnMarkSelected)
END_MESSAGE_MAP()

CRedactSearchDlg::CRedactSearchDlg(CRedactPanelDlg* pPanel, CWnd* pParent)
	: CRedactUiDlg(IDD_REDACT_SEARCH, pParent)
	, m_pPanel(pPanel)
{
}

void CRedactSearchDlg::DoDataExchange(CDataExchange* pDX)
{
	CRedactUiDlg::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_REDACT_SEARCH_INPUT, m_edtInput);
	DDX_Control(pDX, IDC_REDACT_SEARCH_LIST, m_list);
	DDX_Control(pDX, IDC_REDACT_SEARCH_SCAN, m_btnScan);
	DDX_Control(pDX, IDC_REDACT_SEARCH_MARK, m_btnMark);
	DDX_Control(pDX, IDCANCEL, m_btnCancel);
}

BOOL CRedactSearchDlg::OnInitDialog()
{
	CRedactUiDlg::OnInitDialog();
	_SetDialogFont(this);

	CSkinMgr* pSkin = CSkinMgr::Get();
	RedactSkinEdit(m_edtInput);
	CSkinMgr::SetDlgOkCancelBtnsColor(&m_btnScan, &m_btnCancel);
	if (pSkin) {
		m_btnMark.SetBgClr(pSkin->m_clrDlgBg);
		m_btnMark.SetColors(pSkin->m_clrDlgBg, pSkin->m_clrDlgBtnHov, pSkin->m_clrDlgBtnHov);
		m_btnMark.SetBorderColors(pSkin->m_clrDlgEditBorder, pSkin->m_clrDlgEditBorderHov,
			pSkin->m_clrDlgEditBorder);
		m_btnMark.SetTextColors(pSkin->m_clrText36, pSkin->m_clrText36, pSkin->m_clrText129);
		m_btnMark.EnableWindow(FALSE);

		
	}

	RedactCreateSkinCombo(m_cmbPreset, IDC_REDACT_SEARCH_PRESET, this);
	m_cmbPreset.AddString(_Str(IDS_REDACT_PRESET_CUSTOM));
	m_cmbPreset.AddString(_Str(IDS_REDACT_PRESET_ID));
	m_cmbPreset.AddString(_Str(IDS_REDACT_PRESET_PHONE));
	m_cmbPreset.AddString(_Str(IDS_REDACT_PRESET_BANK));
	m_cmbPreset.AddString(_Str(IDS_REDACT_PRESET_EMAIL));
	m_cmbPreset.SetCurSel(0);

	RedactCreateSkinCombo(m_cmbScope, IDC_REDACT_SEARCH_SCOPE, this);
	m_cmbScope.AddString(_Str(IDS_REDACT_RANGE_ALL));
	m_cmbScope.AddString(_Str(IDS_REDACT_RANGE_CURRENT));
	m_cmbScope.SetCurSel(0);

	m_list.ResetContent();
	SetDlgItemText(IDC_REDACT_SEARCH_STATUS, _Str(IDS_REDACT_SEARCH_HINT));
	return TRUE;
}

static bool _ValidNumberMatch(int nPreset, const std::wstring& s)
{
	std::wstring digits;
	for (wchar_t c : s) if (c >= L'0' && c <= L'9') digits.push_back(c);
	if (nPreset == 1) return digits.size() == 18;
	if (nPreset == 2) return digits.size() == 11 && digits[0] == L'1' && digits[1] >= L'3' && digits[1] <= L'9';
	if (nPreset == 3) {
		if (digits.size() < 16 || digits.size() > 19) return false;
		return digits[0] == L'6' || digits[0] == L'4' || digits[0] == L'5';
	}
	return true;
}

void CRedactSearchDlg::OnScan()
{
	iAmdEdt_Document* pDoc = theApp.GetCurDoc();
	if (NULL == pDoc) return;
	m_results.clear();
	m_list.ResetContent();

	int nPreset = m_cmbPreset.GetCurSelItem();
	CString csQuery;
	GetDlgItemText(IDC_REDACT_SEARCH_INPUT, csQuery);
	if (nPreset == 0 && csQuery.IsEmpty()) {
		MessageBox(_Str(IDS_REDACT_SEARCH_EMPTY_INPUT), _Str(IDS_REDACT_SEARCH_TITLE), MB_OK | MB_ICONINFORMATION);
		return;
	}

	BOOL bAll = m_cmbScope.GetCurSelItem() == 0;
	int nPages = pDoc->GetPageCount();
	int iCur = 0;
	pDoc->GetCurPageView(&iCur);

	const wchar_t* pPattern = NULL;
	if (nPreset == 1) pPattern = L"\\d{17}[\\dXx]";
	else if (nPreset == 2) pPattern = L"1[3-9]\\d(?:[\\s-]?\\d{4}){2}";
	else if (nPreset == 3) pPattern = L"\\d{4}(?:[\\s-]?\\d{4}){2,4}";
	else if (nPreset == 4) pPattern = L"[\\w.+-]+@[\\w-]+\\.[\\w.]+";
	for (int i = 0; i < nPages; i++) {
		if (!bAll && i != iCur) continue;
		iAmdEdt_PageView* pView = pDoc->GetPageView(i);
		if (NULL == pView) continue;
		IPDF_PageText* pText = pView->GetPageText();
		if (NULL == pText) continue;
		if (!pText->IsParsed()) pText->ParseText();
		if (nPreset == 0) {
			if (pText->FindFirst(csQuery, 0)) {
				do {
					int nRects = pText->GetMatchedTextRectCount();
					if (nRects <= 0) continue;
					_Item item;
					item.page = i;
					item.text = csQuery;
					for (int r = 0; r < nRects; r++) {
						PDSDK_FloatRect rc;
						pText->GetMatchedTextRect(r, &rc);
						rc.Normalize();
						item.rects.push_back(rc);
					}
					m_results.push_back(item);
				} while (pText->FindNext());
			}
		}
		else {
			int nChars = pText->CountChars();
			if (nChars <= 0) continue;
			std::vector<wchar_t> buf(nChars + 2, 0);
			int len = nChars + 1;
			pText->GetAllText_Unicode(buf.data(), &len);
			std::wstring ws(buf.data(), len > 0 ? len : 0);
			std::wregex re(pPattern, std::regex::icase);
			for (std::wsregex_iterator it(ws.begin(), ws.end(), re), end; it != end; ++it) {
				int start = (int)it->position();
				int length = (int)it->length();
				if (nPreset != 4 && !_ValidNumberMatch(nPreset, it->str())) continue;
				if (nPreset != 4 && start > 0 && iswdigit(ws[start - 1])) continue;
				if (nPreset != 4 && start + length < (int)ws.size() && iswdigit(ws[start + length])) continue;
				int nRects = pText->CountSelectedCharBox(start, start + length - 1);
				if (nRects <= 0) continue;
				_Item item;
				item.page = i;
				item.text = it->str().c_str();
				for (int r = 0; r < nRects; r++) {
					PDSDK_FloatRect rc;
					pText->GetSelectedCharBox(r, &rc);
					rc.Normalize();
					item.rects.push_back(rc);
				}
				m_results.push_back(item);
			}
		}
	}

	for (size_t i = 0; i < m_results.size(); i++) {
		CString cs;
		cs.Format(_Str(IDS_REDACT_RESULT_PAGE), m_results[i].page + 1, (LPCTSTR)m_results[i].text);
		int n = m_list.AddString(cs);
		m_list.SetItemData(n, (DWORD_PTR)i);
		m_list.SetSel(n, TRUE);
	}
	CString csStatus;
	if (m_results.empty()) csStatus = _Str(IDS_REDACT_SEARCH_NONE);
	else csStatus.Format(_Str(IDS_REDACT_SEARCH_FOUND), (int)m_results.size());
	SetDlgItemText(IDC_REDACT_SEARCH_STATUS, csStatus);
	m_btnMark.EnableWindow(!m_results.empty());
}

void CRedactSearchDlg::OnMarkSelected()
{
	iAmdEdt_Document* pDoc = theApp.GetCurDoc();
	if (NULL == pDoc) return;
	int nSel = m_list.GetSelCount();
	if (nSel <= 0) return;
	std::vector<int> sels(nSel);
	m_list.GetSelItems(nSel, sels.data());
	int nAdded = 0;
	for (int i = 0; i < nSel; i++) {
		int idx = (int)m_list.GetItemData(sels[i]);
		if (idx < 0 || idx >= (int)m_results.size()) continue;
		_Item& item = m_results[idx];
		iAmdEdt_PageView* pView = pDoc->GetPageView(item.page);
		if (NULL == pView) continue;
		for (size_t r = 0; r < item.rects.size(); r++) {
			if (CAmdEdt_RedactEngine::CreateMark(pView, item.rects[r])) {
				nAdded++;
			}
		}
	}
	if (m_pPanel) {
		m_pPanel->Refresh(TRUE);
	}
	if (nAdded > 0) {
		EndDialog(IDOK);
	}
}



BEGIN_MESSAGE_MAP(CRedactAppearanceDlg, CRedactUiDlg)
	ON_BN_CLICKED(IDC_RP_AP_OVERLAY, OnChanged)
	ON_EN_CHANGE(IDC_RP_AP_TEXT, OnChanged)
	ON_EN_CHANGE(IDC_RP_AP_SIZE, OnChanged)
	ON_MESSAGE(UMSG_COMBO_SEL_CHANGE, OnComboSelChange)
	ON_WM_DRAWITEM()
END_MESSAGE_MAP()

CRedactAppearanceDlg::CRedactAppearanceDlg(CWnd* pParent)
	: CRedactUiDlg(IDD_REDACT_APPEARANCE, pParent)
	, m_bInitDone(FALSE)
{
}

void CRedactAppearanceDlg::DoDataExchange(CDataExchange* pDX)
{
	CRedactUiDlg::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_RP_AP_TEXT, m_edtText);
	DDX_Control(pDX, IDC_RP_AP_SIZE, m_edtSize);
	DDX_Control(pDX, IDC_RP_AP_OVERLAY, m_chkOverlay);
	DDX_Control(pDX, IDOK, m_btnOK);
	DDX_Control(pDX, IDCANCEL, m_btnCancel);
}

BOOL CRedactAppearanceDlg::OnInitDialog()
{
	CRedactUiDlg::OnInitDialog();
	m_bInitDone = FALSE;
	_SetDialogFont(this);

	CSkinMgr* pSkin = CSkinMgr::Get();
	RedactSkinEdit(m_edtText);
	RedactSkinEdit(m_edtSize);
	RedactSkinCheck(m_chkOverlay);
	CSkinMgr::SetDlgOkCancelBtnsColor(&m_btnOK, &m_btnCancel);

	RedactCreateSkinCombo(m_cmbFill, IDC_RP_AP_FILL, this);
	{
		CAmdEdt_DropItem* p = m_cmbFill.AddString(_Str(IDS_REDACT_FILL_BLACK));
		m_cmbFill.SetItemData(p, RGB(17, 19, 24));
		p = m_cmbFill.AddString(_Str(IDS_REDACT_FILL_WHITE));
		m_cmbFill.SetItemData(p, RGB(255, 255, 255));
		p = m_cmbFill.AddString(_Str(IDS_REDACT_FILL_RED));
		m_cmbFill.SetItemData(p, RGB(242, 105, 105));
		p = m_cmbFill.AddString(_Str(IDS_REDACT_FILL_GRAY));
		m_cmbFill.SetItemData(p, RGB(138, 144, 153));
		m_cmbFill.SetCurSel(0);
	}

	RedactCreateSkinCombo(m_cmbAlign, IDC_RP_AP_ALIGN, this);
	{
		CAmdEdt_DropItem* p = m_cmbAlign.AddString(_Str(IDS_REDACT_ALIGN_LEFT));
		m_cmbAlign.SetItemData(p, 0);
		p = m_cmbAlign.AddString(_Str(IDS_REDACT_ALIGN_CENTER));
		m_cmbAlign.SetItemData(p, 1);
		p = m_cmbAlign.AddString(_Str(IDS_REDACT_ALIGN_RIGHT));
		m_cmbAlign.SetItemData(p, 2);
	}

	RedactAppearance& app = CAmdEdt_RedactEngine::Appearance();
	m_cmbAlign.SetCurSel(app.align >= 0 && app.align <= 2 ? app.align : 1);
	m_chkOverlay.SetCheck(app.overlay ? BST_CHECKED : BST_UNCHECKED);
	SetDlgItemText(IDC_RP_AP_TEXT, app.overlayText);
	SetDlgItemInt(IDC_RP_AP_SIZE, app.fontSize, FALSE);

	m_bInitDone = TRUE;
	return TRUE;
}

LRESULT CRedactAppearanceDlg::OnComboSelChange(WPARAM wParam, LPARAM lParam)
{
	if (m_bInitDone) {
		OnChanged();
	}
	return 0;
}

void CRedactAppearanceDlg::OnChanged()
{
	CWnd* pPreview = GetDlgItem(IDC_RP_AP_PREVIEW);
	if (pPreview) pPreview->Invalidate(TRUE);
}

void CRedactAppearanceDlg::OnDrawItem(int nIDCtl, LPDRAWITEMSTRUCT lpDrawItemStruct)
{
	if (nIDCtl != IDC_RP_AP_PREVIEW || NULL == lpDrawItemStruct) {
		CRedactUiDlg::OnDrawItem(nIDCtl, lpDrawItemStruct);
		return;
	}
	CRect rc = lpDrawItemStruct->rcItem;
	Gdiplus::Graphics g(lpDrawItemStruct->hDC);
	g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
	g.SetTextRenderingHint(Gdiplus::TextRenderingHintClearTypeGridFit);

	RedactAppearance& app = CAmdEdt_RedactEngine::Appearance();
	COLORREF fill = app.fill;
	if (CAmdEdt_DropItem* p = m_cmbFill.GetCurSel()) {
		fill = (COLORREF)p->GetItemData();
	}
	BOOL bOverlay = m_chkOverlay.GetCheck() == BST_CHECKED;
	CString text;
	GetDlgItemText(IDC_RP_AP_TEXT, text);
	int fontSize = GetDlgItemInt(IDC_RP_AP_SIZE, NULL, FALSE);
	if (fontSize <= 0) fontSize = 10;
	int align = 1;
	if (CAmdEdt_DropItem* p = m_cmbAlign.GetCurSel()) {
		align = (int)p->GetItemData();
	}
	CRect rcPage = rc;
	rcPage.DeflateRect(10, 10);
	
	CSkinMgr::FilleRect(g, rc, Gdiplus::Color(255, 255, 255, 255), FALSE);
	CSkinMgr::FilleRect(g, rcPage, Gdiplus::Color(255, 250, 250, 250), FALSE);
	Gdiplus::Pen pen(Gdiplus::Color(255, 220, 220, 220), 1);
	for (int i = 0; i < 6; i++) {
		int y = rcPage.top + 14 + i * 14;
		g.DrawLine(&pen, rcPage.left + 10, y, rcPage.right - 10, y);
	}
	CRect rcMark(rcPage.left + 10, rcPage.CenterPoint().y - 10, rcPage.right - 10, rcPage.CenterPoint().y + 10);
	if (fill != (COLORREF)-1) {
		Gdiplus::Color c; c.SetFromCOLORREF(fill);
		CSkinMgr::FilleRect(g, rcMark, c, FALSE);
	}
	if (bOverlay && !text.IsEmpty()) {
		CSkinMgr* pSkin = CSkinMgr::Get();
		CString csFamily = pSkin ? pSkin->m_csFontMain : CString(L"Segoe UI");
		Gdiplus::Color cText; cText.SetFromCOLORREF(app.fontColor);
		Gdiplus::RectF rf((Gdiplus::REAL)rcMark.left + 3, (Gdiplus::REAL)rcMark.top,
			(Gdiplus::REAL)rcMark.Width() - 6, (Gdiplus::REAL)rcMark.Height());
		CSkinMgr::DrawText(g, text, rf, align == 1, FALSE, TRUE, cText, csFamily,
			fontSize * 1.5f, Gdiplus::FontStyleRegular, align == 2);
	}
}

void CRedactAppearanceDlg::OnOK()
{
	COLORREF fill = (COLORREF)-1;
	if (CAmdEdt_DropItem* p = m_cmbFill.GetCurSel()) {
		fill = (COLORREF)p->GetItemData();
	}
	BOOL bOverlay = m_chkOverlay.GetCheck() == BST_CHECKED;
	CString text;
	GetDlgItemText(IDC_RP_AP_TEXT, text);
	int fontSize = GetDlgItemInt(IDC_RP_AP_SIZE, NULL, FALSE);
	if (fontSize <= 0) fontSize = 10;
	int align = 1;
	if (CAmdEdt_DropItem* p = m_cmbAlign.GetCurSel()) {
		align = (int)p->GetItemData();
	}
	CWnd* pParent = GetParent();
	if (pParent && pParent->IsKindOf(RUNTIME_CLASS(CRedactPanelDlg))) {
		((CRedactPanelDlg*)pParent)->ApplyAppearanceDlgResult(bOverlay, text, fill, fontSize, align);
	}
	CRedactUiDlg::OnOK();
}



BEGIN_MESSAGE_MAP(CRedactResultDlg, CRedactUiDlg)
	ON_BN_CLICKED(IDC_REDACT_RESULT_SAVE, OnSaveCopy)
	ON_BN_CLICKED(IDC_REDACT_RESULT_EXPORT, OnExport)
END_MESSAGE_MAP()

CRedactResultDlg::CRedactResultDlg(CWnd* pParent)
	: CRedactUiDlg(IDD_REDACT_RESULT, pParent)
	, m_nMarks(0)
	, m_nPages(0)
	, m_nObjects(0)
	, m_pDoc(NULL)
{
}

void CRedactResultDlg::DoDataExchange(CDataExchange* pDX)
{
	CRedactUiDlg::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_REDACT_RESULT_SAVE, m_btnSave);
	DDX_Control(pDX, IDC_REDACT_RESULT_EXPORT, m_btnExport);
	DDX_Control(pDX, IDOK, m_btnDone);
}

BOOL CRedactResultDlg::OnInitDialog()
{
	CRedactUiDlg::OnInitDialog();
	_SetDialogFont(this);

	CSkinMgr* pSkin = CSkinMgr::Get();
	CSkinMgr::SetDlgOkCancelBtnsColor(&m_btnDone, NULL);
	if (pSkin) {
		CAmdEdt_LoginButton* arr[] = { &m_btnSave, &m_btnExport };
		for (int i = 0; i < _countof(arr); i++) {
			arr[i]->SetBgClr(pSkin->m_clrDlgBg);
			arr[i]->SetColors(pSkin->m_clrDlgBg, pSkin->m_clrDlgBtnHov, pSkin->m_clrDlgBtnHov);
			arr[i]->SetBorderColors(pSkin->m_clrDlgEditBorder, pSkin->m_clrDlgEditBorderHov,
				pSkin->m_clrDlgEditBorder);
			arr[i]->SetTextColors(pSkin->m_clrText36, pSkin->m_clrText36, pSkin->m_clrText129);
		}
	}

	CString cs;
	cs.Format(_Str(IDS_REDACT_APPLIED_SUMMARY), m_nMarks, m_nPages);
	SetDlgItemText(IDC_REDACT_RESULT_SUMMARY, cs);
	cs.Format(_Str(IDS_REDACT_APPLIED_OBJECTS), m_nObjects);
	SetDlgItemText(IDC_REDACT_RESULT_STATS, cs);
	return TRUE;
}

void CRedactResultDlg::OnSaveCopy()
{
	if (NULL == m_pDoc) return;
	CString path = m_pDoc->GetPath();
	if (path.IsEmpty()) return;
	CString out = path + L".redacted.pdf";
	IPDF_Creator* creator = PDSDK_NewCreator();
	if (NULL == creator) return;
	creator->Init(m_pDoc->GetPDDoc(), PDF_CREATE_NO_ORIGINAL);
	int rc = creator->Create(out, NULL, NULL);
	creator->Release();
	CString msg;
	if (rc) msg.Format(_Str(IDS_REDACT_SAVED_COPY), (LPCTSTR)out);
	else msg = _Str(IDS_REDACT_SAVE_COPY_FAIL);
	MessageBox(msg, _Str(IDS_REDACT_APPLIED_TITLE), rc ? MB_ICONINFORMATION : MB_ICONWARNING);
}

void CRedactResultDlg::OnExport()
{
	CFileDialog dlg(FALSE, L"txt", L"redact-report.txt", OFN_OVERWRITEPROMPT,
		L"Text (*.txt)|*.txt||", this);
	if (dlg.DoModal() != IDOK) return;
	CString cs;
	cs += _Str(IDS_REDACT_REPORT_TITLE_LINE);
	cs += _Str(IDS_REDACT_REPORT_TIME) + CTime::GetCurrentTime().Format(L"%Y-%m-%d %H:%M:%S") + L"\r\n";
	cs += _Str(IDS_REDACT_REPORT_SOURCE) + m_csSource + L"\r\n";
	CString tmp;
	tmp.Format(_Str(IDS_REDACT_REPORT_STATS), m_nMarks, m_nPages, m_nObjects);
	cs += tmp;
	cs += _Str(IDS_REDACT_REPORT_NOTE);
	CStringA utf8;
	int len = WideCharToMultiByte(CP_UTF8, 0, cs, -1, NULL, 0, NULL, NULL);
	if (len > 1) {
		WideCharToMultiByte(CP_UTF8, 0, cs, -1, utf8.GetBuffer(len), len, NULL, NULL);
		utf8.ReleaseBuffer();
	}
	CFile file;
	if (!file.Open(dlg.GetPathName(), CFile::modeCreate | CFile::modeWrite)) {
		MessageBox(_Str(IDS_REDACT_REPORT_EXPORT_FAIL), _Str(IDS_REDACT_TITLE_SHORT), MB_OK | MB_ICONWARNING);
		return;
	}
	const unsigned char bom[3] = { 0xEF, 0xBB, 0xBF };
	file.Write(bom, 3);
	file.Write(utf8.GetString(), utf8.GetLength());
	file.Close();
	MessageBox(_Str(IDS_REDACT_REPORT_EXPORTED), _Str(IDS_REDACT_TITLE_SHORT), MB_OK | MB_ICONINFORMATION);
}



BEGIN_MESSAGE_MAP(CRedactFirstUseDlg, CRedactUiDlg)
END_MESSAGE_MAP()

CRedactFirstUseDlg::CRedactFirstUseDlg(CWnd* pParent)
	: CRedactUiDlg(IDD_REDACT_FIRST_USE, pParent)
{
}

void CRedactFirstUseDlg::DoDataExchange(CDataExchange* pDX)
{
	CRedactUiDlg::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_REDACT_FIRST_USE_NOSHOW, m_chkNoShow);
	DDX_Control(pDX, IDOK, m_btnOK);
}

BOOL CRedactFirstUseDlg::OnInitDialog()
{
	CRedactUiDlg::OnInitDialog();
	_SetDialogFont(this);
	RedactSkinCheck(m_chkNoShow);
	CSkinMgr::SetDlgOkCancelBtnsColor(&m_btnOK, NULL);
	return TRUE;
}

void CRedactFirstUseDlg::OnOK()
{
	BOOL bDontShow = m_chkNoShow.GetCheck() == BST_CHECKED;
	if (AfxGetApp()) AfxGetApp()->WriteProfileInt(L"Redact", L"FirstUseShown", bDontShow ? 1 : 0);
	CRedactUiDlg::OnOK();
}
