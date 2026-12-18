#include "pch.h"
#include "redact_pane.h"
#include "redact_engine.h"

#include "../Amd_Language.h"
#include "../internalSDK/iAmdEdt_Document.h"

BEGIN_MESSAGE_MAP(CRedactPane, CDialogEx)
	ON_BN_CLICKED(IDC_REDACT_APPLY, OnApply)
	ON_BN_CLICKED(IDC_REDACT_CLEAR, OnClear)
END_MESSAGE_MAP()

CRedactPane::CRedactPane(iAmdEdt_App* pApp, CWnd* pParent)
	: CDialogEx(IDD_REDACT_PANE, pParent)
	, m_pApp(pApp)
	, m_uToolBtnID(0)
{
}

CRedactPane::~CRedactPane()
{
}

void CRedactPane::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

static CString _RedactStr(UINT nID)
{
	return CAmdEdt_LanguageMgr::LoadString("AmindPDF", nID);
}

BOOL CRedactPane::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	SetWindowText(_RedactStr(IDS_REDACT_TITLE));
	SetDlgItemText(IDC_REDACT_TITLE, _RedactStr(IDS_REDACT_TITLE));
	SetDlgItemText(IDC_REDACT_APPLY, _RedactStr(IDS_REDACT_APPLY));
	SetDlgItemText(IDC_REDACT_CLEAR, _RedactStr(IDS_REDACT_CLEAR));
	RefreshCount();
	return TRUE;
}

void CRedactPane::RefreshCount()
{
	int nCount = 0;
	if (m_pApp) {
		nCount = CAmdEdt_RedactEngine::CountMarks(m_pApp->GetCurDoc());
	}

	CString csCount;
	csCount.Format(_RedactStr(IDS_REDACT_COUNT_FMT), nCount);
	SetDlgItemText(IDC_REDACT_COUNT, csCount);

	if (GetDlgItem(IDC_REDACT_APPLY)) {
		GetDlgItem(IDC_REDACT_APPLY)->EnableWindow(nCount > 0);
	}
	if (GetDlgItem(IDC_REDACT_CLEAR)) {
		GetDlgItem(IDC_REDACT_CLEAR)->EnableWindow(nCount > 0);
	}
}

void CRedactPane::OnApply()
{
	iAmdEdt_Document* pDoc = m_pApp ? m_pApp->GetCurDoc() : NULL;
	if (NULL == pDoc) {
		return;
	}
	if (CAmdEdt_RedactEngine::CountMarks(pDoc) <= 0) {
		MessageBox(_RedactStr(IDS_REDACT_NO_MARKS), _RedactStr(IDS_REDACT_TITLE), MB_OK | MB_ICONINFORMATION);
		return;
	}
	if (IDYES != MessageBox(_RedactStr(IDS_REDACT_APPLY_CONFIRM), _RedactStr(IDS_REDACT_TITLE),
		MB_YESNO | MB_ICONWARNING)) {
		return;
	}

	RedactApplyResult result = CAmdEdt_RedactEngine::Apply(m_pApp);
	CString csMsg;
	UINT nIcon = MB_ICONINFORMATION;
	if (result.error == -2) {
		csMsg = _RedactStr(IDS_REDACT_PERM_DENY);
		nIcon = MB_ICONWARNING;
	}
	else if (result.error == -3) {
		csMsg = _RedactStr(IDS_REDACT_NO_MARKS);
	}
	else if (result.error != 0) {
		csMsg.Format(_RedactStr(IDS_REDACT_APPLY_ERR), result.error);
		nIcon = MB_ICONWARNING;
	}
	else {
		csMsg.Format(_RedactStr(IDS_REDACT_APPLY_DONE), result.marks, result.objects);
	}
	MessageBox(csMsg, _RedactStr(IDS_REDACT_TITLE), MB_OK | nIcon);
	RefreshCount();
}

void CRedactPane::OnClear()
{
	iAmdEdt_Document* pDoc = m_pApp ? m_pApp->GetCurDoc() : NULL;
	if (NULL == pDoc) {
		return;
	}
	if (CAmdEdt_RedactEngine::CountMarks(pDoc) <= 0) {
		return;
	}
	if (IDYES != MessageBox(_RedactStr(IDS_REDACT_CLEAR_CONFIRM), _RedactStr(IDS_REDACT_TITLE),
		MB_YESNO | MB_ICONQUESTION)) {
		return;
	}

	int nRemoved = CAmdEdt_RedactEngine::ClearMarks(m_pApp);
	CString csMsg;
	csMsg.Format(_RedactStr(IDS_REDACT_CLEAR_DONE), nRemoved);
	MessageBox(csMsg, _RedactStr(IDS_REDACT_TITLE), MB_OK | MB_ICONINFORMATION);
	RefreshCount();
}
