#include "pch.h"
#include "batchprint.h"

#include "../AmindPDF.h"               
#include "../Amd_Language.h"           
#include "../Resource.h"               
#include "../dlgs_prompt.h"            
#include "../PasswordProtectionDlg.h"  
#include "../AmdEdt_ProgresseCtrl.h"   
#include "../online/online.h"          

namespace
{





CString FileNameOf(const CString& csPath)
{
	int nPos = csPath.ReverseFind(L'\\');
	if (nPos < 0)
	{
		nPos = csPath.ReverseFind(L'/');
	}
	return (nPos >= 0) ? csPath.Mid(nPos + 1) : csPath;
}









IPDF_Document* OpenPdfForPrint(const CString& csPath, CWnd* pParent, CString& csErr)
{
	csErr.Empty();
	IPDF_Document* pDoc = PDSDK_NewDocument();
	if (pDoc == NULL)
	{
		csErr = CAmdBatchPrint::Text(IDS_BATCHPRINT_ERR_NODOC, L"cannot create document");
		return NULL;
	}

	int nRet = pDoc->Open(csPath, 0);

	if (nRet == PDF_OPEN_ERROR_PASSWORD)
	{
		
		CString csCached = theApp.GetDocPwd();
		if (!csCached.IsEmpty())
		{
			CStringA aPwd = _UnicodeToUtf8(csCached);
			pDoc->InputPassword(aPwd);
			nRet = pDoc->Open(csPath, 0);
		}

		
		int nTimes = 0;
		while (nRet == PDF_OPEN_ERROR_PASSWORD && nTimes < 3)
		{
			nTimes++;
			CPDFPT_DlgPassword dlg(pParent);
			dlg.Init(csPath, FileNameOf(csPath), L"", L"");
			if (dlg.DoModal() != IDOK)
			{
				break;      
			}
			CStringA aPwd = _UnicodeToUtf8(dlg.m_csPassword);
			pDoc->InputPassword(aPwd);
			nRet = pDoc->Open(csPath, 0);
		}
	}

	if (nRet != PDF_OPEN_ERROR_SUCCESS || pDoc->GetPageCount() <= 0)
	{
		
		
		
		
		csErr = (nRet == PDF_OPEN_ERROR_PASSWORD)
		      ? CAmdBatchPrint::Text(IDS_BATCHPRINT_ERR_PWD,    L"need password")
		      : (nRet != PDF_OPEN_ERROR_SUCCESS)
		      ? CAmdBatchPrint::Text(IDS_BATCHPRINT_ERR_OPEN,   L"cannot open")
		      : CAmdBatchPrint::Text(IDS_BATCHPRINT_ERR_NOPAGE, L"no page");
		pDoc->Close();
		PDSDK_ReleaseDocument(pDoc);
		return NULL;
	}

	return pDoc;
}
















int ChooseTrack(CPDE_PrinterPageLayout& settings)   
{
	return (settings.GetRangeMode() == PRINT_RANGE_PAGES) ? BATCH_TRACK_PAGES
	                                                     : BATCH_TRACK_MODE;
}


void AddProblem(CStringArray& arrProblems, const CString& csPath, const CString& csErr)
{
	CString csLine;
	csLine.Format(L"%s: %s", (LPCTSTR)FileNameOf(csPath), (LPCTSTR)csErr);
	arrProblems.Add(csLine);
}

} 





CString CAmdBatchPrint::Text(UINT nID, LPCWSTR pszFallback)
{
	
	
	CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", nID);
	if (cs.IsEmpty())
	{
		cs = (pszFallback != NULL) ? pszFallback : L"";
	}
	return cs;
}

CAmdBatchPrintProvider::CAmdBatchPrintProvider(IPDF_Document* pDoc, LPCTSTR pszPath, HWND hParent)
	: m_pDoc(pDoc)
	, m_csPath(pszPath != NULL ? pszPath : L"")
	, m_hParent(hParent)
{
}

CString CAmdBatchPrintProvider::GetDefaultPrinterName()
{
	
	
	return ((CAmindPDFApp*)AfxGetApp())->GetDefaultPrinterName();
}

BOOL CAmdBatchPrintProvider::HasPrintPermission()
{
	if (m_pDoc == NULL)
	{
		return FALSE;
	}
	return (m_pDoc->GetPermission() & USER_PERM_PRINT) ? TRUE : FALSE;
}





int CAmdBatchPrint::Run(CWnd* pParent, CArray<CAmdPrintSource, CAmdPrintSource&>& arrSources,
                        CStringArray& arrProblems)
{
	arrProblems.RemoveAll();

	const int nSources = (int)arrSources.GetSize();
	if (nSources <= 0)
	{
		return 0;
	}

	const HWND hParent = (pParent != NULL) ? pParent->GetSafeHwnd() : NULL;

	
	
	
	CPDE_PrinterPageLayout s_harvested;
	CArray<int, int>       s_pageOrder;
	BOOL                   bHaveSettings = FALSE;
	int                    nTrack = BATCH_TRACK_MODE;

	int nPrinted = 0;
	int nFirstPrinted = -1;

	






	for (int i = 0; i < nSources; i++)
	{
		IPDF_Document*          pDoc      = arrSources[i].pDoc;       
		iAmdEdt_PrintProvider*  pProvider = arrSources[i].pProvider;  
		CAmdBatchPrintProvider* pMade     = NULL;                     
		BOOL                    bOwnedDoc = FALSE;                    

		if (pProvider == NULL)
		{
			
			CString csErr;
			pDoc = OpenPdfForPrint(arrSources[i].csPath, pParent, csErr);
			if (pDoc == NULL)
			{
				AddProblem(arrProblems, arrSources[i].csPath, csErr);
				continue;
			}
			bOwnedDoc = TRUE;
			pMade = new CAmdBatchPrintProvider(pDoc, arrSources[i].csPath, hParent);
			pProvider = pMade;
		}
		else if (pDoc == NULL || pDoc->GetPageCount() <= 0)
		{
			
			AddProblem(arrProblems, arrSources[i].csPath,
			           CAmdBatchPrint::Text(IDS_BATCHPRINT_ERR_NOPAGE, L"no page"));
			continue;
		}

		
		
		
		
		IReader_PrintMgr* pMgr = IReader_PrintMgr::CreatePrintMgr(pProvider, FALSE);
		int nRet = (pMgr != NULL) ? pMgr->DoModal() : -1;

		if (pMgr != NULL && nRet == IDOK)
		{
			
			CPDE_PrinterMgrImpl* pImpl = static_cast<CPDE_PrinterMgrImpl*>(pMgr);
			pImpl->CaptureUserSettings(s_harvested);
			pImpl->CapturePageOrder(s_pageOrder);
			bHaveSettings = TRUE;
			nTrack = ChooseTrack(s_harvested);
			nPrinted++;
			nFirstPrinted = i;
		}

		if (pMgr != NULL)
		{
			pMgr->DestroyPrinMgr();
		}
		if (pMade != NULL)
		{
			
			delete pMade;
		}
		if (bOwnedDoc && pDoc != NULL)
		{
			
			pDoc->Close();
			PDSDK_ReleaseDocument(pDoc);
		}

		if (!bHaveSettings)
		{
			
			
			return nPrinted;
		}
		break;   
	}

	if (!bHaveSettings)
	{
		
		return nPrinted;
	}

	

	{
		
		
		
		const CString csTitle = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PRT_PROGRESS);
		CAmdEdt_ProgressPanel uiProgress(pParent, csTitle);
		uiProgress.SetText(csTitle);
		uiProgress.SetRange(0, nSources - 1, 1);
		uiProgress.GoModal();

		for (int i = 0; i < nSources; i++)
		{
			if (i == nFirstPrinted)
			{
				continue;   
			}

			uiProgress.SetPos(i);
			uiProgress.PeekAndPump();
			if (uiProgress.Cancelled())
			{
				arrProblems.Add(CAmdBatchPrint::Text(IDS_BATCHPRINT_CANCELLED,
				                            L"(remaining files skipped: cancelled)"));
				break;
			}

			IPDF_Document*          pDoc      = arrSources[i].pDoc;
			iAmdEdt_PrintProvider*  pProvider = arrSources[i].pProvider;
			CAmdBatchPrintProvider* pMade     = NULL;
			BOOL                    bOwnedDoc = FALSE;

			if (pProvider == NULL)
			{
				CString csErr;
				pDoc = OpenPdfForPrint(arrSources[i].csPath, pParent, csErr);
				if (pDoc == NULL)
				{
					
					AddProblem(arrProblems, arrSources[i].csPath, csErr);
					continue;
				}
				bOwnedDoc = TRUE;
				pMade = new CAmdBatchPrintProvider(pDoc, arrSources[i].csPath, hParent);
				pProvider = pMade;
			}

			
			
			
			if (!pProvider->HasPrintPermission())
			{
				AddProblem(arrProblems, arrSources[i].csPath,
			                     CAmdBatchPrint::Text(IDS_BATCHPRINT_ERR_PERM, L"printing not allowed"));
				if (pMade != NULL) { delete pMade; }
				if (bOwnedDoc && pDoc != NULL) { pDoc->Close(); PDSDK_ReleaseDocument(pDoc); }
				continue;
			}

			IReader_PrintMgr* pMgr = IReader_PrintMgr::CreatePrintMgr(pProvider, TRUE);
			int nRet = -1;
			if (pMgr != NULL)
			{
				
				static_cast<CPDE_PrinterMgrImpl*>(pMgr)->ApplyBatchSettings(
					s_harvested, nTrack, &s_pageOrder);
				nRet = pMgr->DoModal();      
				pMgr->DestroyPrinMgr();
			}

			if (nRet > 0)
			{
				nPrinted++;
			}
			else
			{
				AddProblem(arrProblems, arrSources[i].csPath,
			                     CAmdBatchPrint::Text(IDS_BATCHPRINT_ERR_FAIL, L"print failed"));
			}

			if (pMade != NULL) { delete pMade; }
			if (bOwnedDoc && pDoc != NULL) { pDoc->Close(); PDSDK_ReleaseDocument(pDoc); }
		}
	}

	







	if (!arrProblems.IsEmpty())
	{
		CString csPrompt;
		
		CString csSummary = CAmdBatchPrint::Text(IDS_BATCHPRINT_SUMMARY,
		                                         L"%d of %d printed.");
		csPrompt.Format(csSummary, nPrinted, nSources);
		csPrompt += L"\r\n\r\n";
		for (int i = 0; i < arrProblems.GetSize(); i++)
		{
			csPrompt += arrProblems[i];
			csPrompt += L"\r\n";
		}
		CAmdEdt_PromptDlg dlg(
			CAmdBatchPrint::Text(IDS_BATCHPRINT_TITLE, L"Batch print"), csPrompt, pParent);
		dlg.DoModal();
	}

	return nPrinted;
}

int CAmdBatchPrint::PickFilesAndRun(CWnd* pParent, CStringArray& arrProblems)
{
	arrProblems.RemoveAll();

	
	TCHAR szBuffer[32 * 1024] = { 0 };
	DWORD dwFlags = OFN_EXPLORER | OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_ALLOWMULTISELECT;
	CString csFilter = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PDF_FILTER);
	if (csFilter.IsEmpty())
	{
		csFilter = L"PDF Files (*.pdf)|*.pdf||";
	}
	CFileDialog dlg(TRUE, L"pdf", NULL, dwFlags, csFilter, pParent);
	dlg.m_ofn.lpstrFile = szBuffer;
	dlg.m_ofn.nMaxFile = sizeof(szBuffer) / sizeof(TCHAR);
	if (dlg.DoModal() != IDOK)
	{
		return 0;
	}

	CStringArray arrPaths;
	POSITION pos = dlg.GetStartPosition();
	while (pos != NULL)
	{
		CString csPath = dlg.GetNextPathName(pos);
		if (!csPath.IsEmpty())
		{
			arrPaths.Add(csPath);
			if (arrPaths.GetSize() >= (int)MAX_BATCH_FILES)
			{
				break;
			}
		}
	}
	if (arrPaths.GetSize() == 0)
	{
		return 0;
	}

	CArray<CAmdPrintSource, CAmdPrintSource&> arrSources;
	for (int i = 0; i < arrPaths.GetSize(); i++)
	{
		CAmdPrintSource src;
		src.csPath = arrPaths[i];
		arrSources.Add(src);
	}

	return Run(pParent, arrSources, arrProblems);
}
