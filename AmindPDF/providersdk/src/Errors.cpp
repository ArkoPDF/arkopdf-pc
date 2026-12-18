#include "pch.h"
#include "arkopdf/Errors.h"
#include "../../Amd_Language.h"
#include "../../resource.h"

CString AmdErrText(int nErr, LPCTSTR pszServerMsg)
{
	if (pszServerMsg != NULL && *pszServerMsg != _T('\0')) {
		return CString(pszServerMsg);
	}

	UINT nId = IDS_ERR_GENERIC;
	switch (nErr) {
	case AmdApiErrNetwork:        nId = IDS_ERR_NETWORK; break;
	case AmdApiErrTimeout:        nId = IDS_ERR_SERVER_TIMEOUT; break;
	case AmdApiErrUnauthorized:   nId = IDS_ERR_SESSION_EXPIRED; break;
	case AmdApiErrTrialExhausted: nId = IDS_ERR_TRIAL_EXHAUSTED; break;
	case AmdApiErrQuota:          nId = IDS_ERR_AI_QUOTA; break;
	case AmdApiErrUnsupported:    nId = IDS_ERR_UNSUPPORTED_CONVERT; break;
	case AmdApiErrTooLarge:       nId = IDS_ERR_FILE_TOO_LARGE; break;
	case AmdApiErrServiceDown:    nId = IDS_ERR_SERVICE_DOWN; break;
	default: break;
	}

	CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", nId);
	if (cs.IsEmpty()) {
		cs = _T("The operation failed. Please try again.");
	}
	return cs;
}

CString AmdAiErrText(int nErr, LPCTSTR pszServerMsg)
{
	if (pszServerMsg != NULL && *pszServerMsg != _T('\0')) {
		return CString(pszServerMsg);
	}
	UINT nId = 0;
	switch (nErr) {
	case AmdApiErrQuota:       nId = IDS_ERR_AI_QUOTA; break;
	case AmdApiErrServiceDown: nId = IDS_ERR_AI_UNAVAILABLE; break;
	case AmdApiErrServer:      nId = IDS_ERR_AI_PROVIDER; break;
	default: break;
	}
	if (nId != 0) {
		CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", nId);
		if (!cs.IsEmpty()) return cs;
	}
	return AmdErrText(nErr, NULL);
}

CString AmdApiErrorText(const CApiError& err)
{
	if (!err.strDetail.IsEmpty()) {
		return err.strDetail;
	}
	if (!err.strCode.IsEmpty()) {
		return err.strCode;
	}
	return AmdErrText(AmdApiErrServer, NULL);
}
