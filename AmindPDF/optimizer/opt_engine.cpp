#include "pch.h"
#include "opt_engine.h"



BOOL AmdLoadLicenseToken(unsigned char* pBuf, UINT nCap, UINT& nLen);

namespace optui {

BOOL LoadLicenseToken(unsigned char* pBuf, UINT nCap, UINT& nLen)
{
	return AmdLoadLicenseToken(pBuf, nCap, nLen);
}

static CStringA ToUtf8(const CString& cs)
{
	if (cs.IsEmpty()) return CStringA();
	int n = ::WideCharToMultiByte(CP_UTF8, 0, cs, cs.GetLength(), NULL, 0, NULL, NULL);
	if (n <= 0) return CStringA();
	CStringA out;
	char* p = out.GetBuffer(n);
	::WideCharToMultiByte(CP_UTF8, 0, cs, cs.GetLength(), p, n, NULL, NULL);
	out.ReleaseBuffer(n);
	return out;
}


static int OpenDocument(IPDF_Document* pDoc, const CString& csPath, const CStringA& aPwd)
{
	if (NULL == pDoc) return PDF_OPEN_ERROR_FILE;
	int nRet = pDoc->Open((LPCWSTR)csPath, 0);
	if (PDF_OPEN_ERROR_PASSWORD == nRet && !aPwd.IsEmpty())
	{
		pDoc->InputPassword((LPCSTR)aPwd);
		nRet = pDoc->Open((LPCWSTR)csPath, 0);
	}
	return nRet;
}


static int OptProgressThunk(void* pUser, int nPercent, int* pCancel)
{
	IOptSink* pSink = (IOptSink*)pUser;
	if (NULL == pSink) return 0;
	if (pSink->IsCancelled())
	{
		if (pCancel) *pCancel = 1;
		return 1;
	}
	pSink->OnProgress(nPercent);
	return 0;
}

OptDocStatus QueryDocument(const CString& csPath, const CStringA& aPwd, OptDocInfo* pInfo)
{
	if (NULL == pInfo) return OPT_DOC_FAIL_OPEN;
	pInfo->fileSize = 0;
	pInfo->pageCount = 0;
	pInfo->encrypted = FALSE;
	pInfo->fonts.clear();

	WIN32_FILE_ATTRIBUTE_DATA fad;
	memset(&fad, 0, sizeof(fad));
	if (::GetFileAttributesEx(csPath, GetFileExInfoStandard, &fad))
	{
		pInfo->fileSize = ((long long)fad.nFileSizeHigh << 32) + fad.nFileSizeLow;
	}

	IPDF_Document* pDoc = PDSDK_NewDocument();
	if (NULL == pDoc) return OPT_DOC_FAIL_OPEN;

	int nRet = OpenDocument(pDoc, csPath, aPwd);
	if (nRet != PDF_OPEN_ERROR_SUCCESS)
	{
		PDSDK_ReleaseDocument(pDoc);
		return (PDF_OPEN_ERROR_PASSWORD == nRet) ? OPT_DOC_FAIL_PASSWORD : OPT_DOC_FAIL_OPEN;
	}

	pInfo->encrypted = !aPwd.IsEmpty();
	pInfo->pageCount = pDoc->GetPageCount();

	int nFonts = pDoc->CountExistFonts();
	for (int i = 0; i < nFonts; i++)
	{
		wchar_t szName[32] = { 0 };
		wchar_t szBase[32] = { 0 };
		int nEmbedded = 0, nType = 0, nCodeType = 0, nBaseType = 0;
		pDoc->GetExistFontInfo(i, szName, &nEmbedded, &nType, &nCodeType, szBase, &nBaseType);

		OptFontRow row;
		row.name = szName;
		if (row.name.IsEmpty()) row.name = szBase;
		row.embedded = nEmbedded ? TRUE : FALSE;
		if (!row.name.IsEmpty())
			pInfo->fonts.push_back(row);
	}

	pDoc->Close();
	PDSDK_ReleaseDocument(pDoc);
	return OPT_DOC_OK;
}

int RunAudit(const CString& csPath, const CStringA& aPwd, const OptSettings& opt,
			 PDSDK_OptimizeAudit* pAudit, IOptSink* pSink)
{
	IPDF_Document* pDoc = PDSDK_NewDocument();
	if (NULL == pDoc) return OPT_RUN_FAIL_OPEN;

	int nRet = OpenDocument(pDoc, csPath, aPwd);
	if (nRet != PDF_OPEN_ERROR_SUCCESS)
	{
		PDSDK_ReleaseDocument(pDoc);
		return (PDF_OPEN_ERROR_PASSWORD == nRet) ? OPT_RUN_FAIL_PASSWORD : OPT_RUN_FAIL_OPEN;
	}

	PDSDK_OptimizeOptions options;
	opt.ToPDSDK(&options);

	PDSDK_OptimizeAudit audit;
	memset(&audit, 0, sizeof(audit));
	PDSDK_OptimizeProgress progress = { pSink, &OptProgressThunk };

	IPDF_Optimizer* pOpt = PDSDK_NewOptimizer();
	int nStatus = OPT_RUN_FAIL_OPTIMIZE;
	if (pOpt)
	{
		int r = pOpt->Audit(pDoc, &options, &audit, &progress);
		if (0 == r) nStatus = OPT_RUN_OK;
		else if (-1 == r) nStatus = OPT_RUN_CANCELLED;
		pOpt->Release();
	}

	if (pAudit) *pAudit = audit;

	pDoc->Close();
	PDSDK_ReleaseDocument(pDoc);
	return nStatus;
}

int RunOptimize(const CString& csSrc, const CStringA& aPwd, const CString& csDest,
				const OptSettings& opt, PDSDK_OptimizeAudit* pAuditOut, IOptSink* pSink)
{
	IPDF_Document* pDoc = PDSDK_NewDocument();
	if (NULL == pDoc) return OPT_RUN_FAIL_OPEN;

	int nRet = OpenDocument(pDoc, csSrc, aPwd);
	if (nRet != PDF_OPEN_ERROR_SUCCESS)
	{
		PDSDK_ReleaseDocument(pDoc);
		return (PDF_OPEN_ERROR_PASSWORD == nRet) ? OPT_RUN_FAIL_PASSWORD : OPT_RUN_FAIL_OPEN;
	}

	PDSDK_OptimizeOptions options;
	opt.ToPDSDK(&options);

	PDSDK_OptimizeAudit audit;
	memset(&audit, 0, sizeof(audit));
	PDSDK_OptimizeProgress progress = { pSink, &OptProgressThunk };

	IPDF_Optimizer* pOpt = PDSDK_NewOptimizer();
	int nStatus = OPT_RUN_FAIL_OPTIMIZE;
	if (pOpt)
	{
		int r = pOpt->Optimize(pDoc, &options, &audit, &progress);
		if (0 == r) nStatus = OPT_RUN_OK;
		else if (-1 == r) nStatus = OPT_RUN_CANCELLED;
		pOpt->Release();
	}
	if (pAuditOut) *pAuditOut = audit;

	if (OPT_RUN_OK == nStatus)
	{
		
		IPDF_Creator* pCreator = PDSDK_NewCreator();
		BOOL bSaved = FALSE;
		if (pCreator)
		{
			pCreator->Init(pDoc, PDF_CREATE_PROGRESSIVE | PDF_CREATE_OBJECTSTREAM);

			unsigned char licBuf[512];
			UINT nLicLen = 0;
			if (LoadLicenseToken(licBuf, sizeof(licBuf), nLicLen))
				pCreator->SetLicense(licBuf, nLicLen);

			if (pSink) pSink->OnProgress(98);
			if (pCreator->Create((LPCWSTR)csDest, NULL, NULL))
				bSaved = TRUE;
			pCreator->Release();
		}
		if (!bSaved)
			nStatus = OPT_RUN_FAIL_SAVE;
	}

	if (pSink) pSink->OnProgress(100);

	pDoc->Close();
	PDSDK_ReleaseDocument(pDoc);
	return nStatus;
}

BOOL DebugSkipGate()
{
#ifdef _DEBUG
	wchar_t sz[8] = { 0 };
	return ::GetEnvironmentVariableW(L"ARKOPDF_OPT_NO_GATE", sz, 8) > 0 ? TRUE : FALSE;
#else
	return FALSE;
#endif
}

CString FormatBytes(long long nBytes)
{
	CString cs;
	if (nBytes < 0) nBytes = 0;
	double mb = (double)nBytes / (1024.0 * 1024.0);
	if (mb >= 1.0)
		cs.Format(L"%.1f MB", mb);
	else
		cs.Format(L"%I64d KB", (long long)((nBytes + 1023) / 1024));
	return cs;
}

CString FormatPercent(long long nSaving, long long nTotal)
{
	CString cs;
	if (nTotal <= 0)
	{
		cs = L"—";
		return cs;
	}
	int nPct = (int)((nSaving * 200 + nTotal) / (nTotal * 2));	
	if (nPct < 0) nPct = 0;
	cs.Format(L"%d%%", nPct);
	return cs;
}

} 
