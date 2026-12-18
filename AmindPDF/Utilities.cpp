#include "pch.h"
#include "AmindPDF.h"
#include "Utilities.h"
#include "AmdEdt_ProgresseCtrl.h"
#include "ui_style.h"
#include "online/online.h"

void _SetDialogFont(CWnd* pDlg)
{
	CFont* pDlgFont = theApp.GetDlgFont();
	if (pDlgFont) {
		pDlg->SetFont(pDlgFont);
		CWnd *pWnd = pDlg->GetWindow(GW_CHILD);
		while (pWnd != NULL) {
			pWnd->SetFont(pDlgFont);
			pWnd = pWnd->GetWindow(GW_HWNDNEXT);
		}
	}
}

void _GetCaptionLogFont(NONCLIENTMETRICS& ncm)
{
	float xScale = 1.f;
	float yScale = 1.f;
	theApp.GetCurDPIScale(xScale, yScale);
	float scale = min(xScale, yScale);
	memset(&ncm, 0, sizeof(NONCLIENTMETRICS));
#if(WINVER >= 0x0600)
	ncm.cbSize = sizeof(NONCLIENTMETRICS) - sizeof(ncm.iPaddedBorderWidth);
#else
	ncm.cbSize = sizeof(NONCLIENTMETRICS);
#endif 
	VERIFY(SystemParametersInfo(SPI_GETNONCLIENTMETRICS, sizeof(NONCLIENTMETRICS), &ncm, 0));





	CString csFamily = FONT_MAIN_USED;
	int acp = GetACP();
	switch (acp) {
	case 874:
		csFamily = L"Leelawadee UI";
		break;
	case 932:
		csFamily = L"Meiryo";
		break;
	case 936:
		csFamily = L"Microsoft Yahei UI";
		break;
	case 949:
		csFamily = L"Malgun Gothic";
		break;
	case 950:
		csFamily = L"Microsoft JhenHei UI";
		break;
	default:
		break;
	}
	memset(ncm.lfCaptionFont.lfFaceName, 0, sizeof(ncm.lfCaptionFont.lfFaceName));
	memcpy(ncm.lfCaptionFont.lfFaceName, (void*)(LPCWSTR)csFamily, csFamily.GetLength() * sizeof(wchar_t));

}

BOOL _BrowseGetFolder(LPCTSTR szTitle, CString&	szFolderPath, CWnd* pParent)
{
	BOOL bRetVal = FALSE;
	LPITEMIDLIST rootLoation = NULL;
	HRESULT res = ::SHGetSpecialFolderLocation(NULL, CSIDL_DESKTOP, &rootLoation);
	if (S_OK != res|| NULL == rootLoation){
		return bRetVal;
	}
	BROWSEINFO bi = { 0 };
	if (NULL != pParent){
		bi.hwndOwner = pParent->GetSafeHwnd();
	}
	else{
		ASSERT(FALSE);
		bi.hwndOwner = NULL;
	}
	bi.pidlRoot = rootLoation;
	bi.lpszTitle = szTitle;
	bi.ulFlags = BIF_DONTGOBELOWDOMAIN | BIF_RETURNONLYFSDIRS;
	LPITEMIDLIST targetLocation = ::SHBrowseForFolder(&bi);
	if (NULL != targetLocation)
	{
		CString szPath;
		SHGetPathFromIDList(targetLocation, szPath.GetBuffer(MAX_PATH));
		szPath.ReleaseBuffer();
		::CoTaskMemFree(targetLocation);
		szFolderPath = szPath;
		bRetVal = TRUE;
	}
	::CoTaskMemFree(rootLoation);	
	return bRetVal;
}

static CString _GetFinalPath(LPCWSTR szFolder,
	BOOL bLabel, BOOL bLabelBefor, LPCWSTR szLabel,
	LPCWSTR szSep, LPCWSTR szTitle, int nPart, BOOL bOverwrite) {

	CString csPart;
	if (nPart > 0) {
		csPart.Format(L" %d", nPart);
	}

	CString csFinalPath;
	if (bLabel && szLabel) {
		CString csLabel = szLabel;
		csLabel += csPart;
		if (bLabelBefor) {
			if (szSep) {
				csLabel += szSep;
			}
			csFinalPath = szFolder;
			csFinalPath += csLabel;
			csFinalPath += szTitle;
		}
		else {
			if (szSep) {
				CString csSep = szSep;
				csLabel = szSep + csLabel;
			}
			csFinalPath = szFolder;
			csFinalPath += szTitle;
			csFinalPath += csLabel;

		}
	}
	if (csFinalPath.IsEmpty()) {
		csFinalPath = szFolder;
		csFinalPath += szTitle;
	}
	
	CString csTargetPDF = csFinalPath + L".pdf";
	if (!bOverwrite) {
		int iFlag = 1;
		while (PathFileExists(csTargetPDF)) {
			csTargetPDF = csFinalPath;
			CString csFlag; csFlag.Format(L"_%d", iFlag++);
			csTargetPDF += csFlag;
			csTargetPDF += L".pdf";
			if (iFlag > 100) {
				break;
			}
		}
	}

	return csTargetPDF;
}

void _CopyFile(LPCWSTR szFile, LPCWSTR szFolder,
	BOOL bLabel, BOOL bLabelBefor, LPCWSTR szLabel,
	LPCWSTR szSep, LPCWSTR szTitle, BOOL bOverwrite) {
	CString csTargetPDF = _GetFinalPath(szFile, bLabel, bLabelBefor, szLabel, szSep, 
		szTitle, 0, bOverwrite);
	CopyFile(szFile, csTargetPDF, FALSE);
}

static void _SplitWithRange(IPDF_Document* pSrcDoc,
	const CUIntArray& arrExtraPages, const CString& csTargetPDF) {
	IPDF_Document* pDestDoc = PDSDK_NewDocument();
	pDestDoc->NewBlankDoc(1, 1, 0);
	IPDF_PageOrganizer* pPPO = pSrcDoc->GetPageOrganizer();
	if (pPPO) {
		int nPages = arrExtraPages.GetSize();
		if (nPages > 0) {
			int* pPages = new int[nPages];
			for (int i = 0; i < nPages; i++) {
				pPages[i] = arrExtraPages.GetAt(i);
			}
			pPPO->ExtractPages(pPages, nPages, pDestDoc);
			delete[] pPages;
		}
		pPPO->Release();
	}
	
	IPDF_Creator* pCreator = PDSDK_NewCreator();
	pCreator->Init(pDestDoc, PDF_CREATE_NO_ORIGINAL| PDF_CREATE_OBJECTSTREAM);
	pCreator->Create(csTargetPDF, NULL, NULL);
	pCreator->Release();
	PDSDK_ReleaseDocument(pDestDoc);
}

void _SpitPDF_Pages(LPCWSTR szFile, LPCSTR pwd, int nMaxPages, LPCWSTR szFolder,
	BOOL bLabel, BOOL bLabelBefor, LPCWSTR szLabel,
	LPCWSTR szSep, LPCWSTR szTitle, BOOL bOverwrite,
	CAmdEdt_ProgressPanel* pProgress,iAmdEdt_Progress* pProg)
{
	IPDF_Document* pSrcDoc = PDSDK_NewDocument();
	if (pwd) {
		pSrcDoc->InputPassword(pwd);
	}
	if (0 == pSrcDoc->Open(szFile, 0)) {
		int nPages = pSrcDoc->GetPageCount();
		int nRange = nPages / nMaxPages;
		int nStill = nPages % nMaxPages;
		BOOL bCopy = (nRange == 0 || nMaxPages == nPages);
		if (bCopy) {
			
			if (pProgress) {
				pProgress->SetRange(1, 100);
				pProgress->SetPos(1);
				pProgress->PeekAndPump();
			}
			if (pProg) {
				pProg->SetCurPos(1);
			}

			_CopyFile(szFile, szFolder, bLabel, bLabelBefor, szLabel, szSep, szTitle, bOverwrite);
			pSrcDoc->Close();
			PDSDK_ReleaseDocument(pSrcDoc);

			
			if (pProgress) {
				pProgress->SetPos(100);
				pProgress->PeekAndPump();
			}
			if (pProg) {
				pProg->SetCurPos(100);
			}
			return;
		}

		
		if (pProgress) {
			int nMax = nRange + (nStill > 0 ? 1 : 0);
			pProgress->SetRange(1, nMax);
			pProgress->SetPos(1);
			pProgress->PeekAndPump();
		}
		if (pProg) {
			pProg->SetCurPos(1);
		}

		
		for (int iRange = 0; iRange < nRange; iRange++) {
			CString csTargetPDF = _GetFinalPath(szFolder, bLabel, bLabelBefor,
				szLabel, szSep, szTitle, iRange + 1, bOverwrite);

			CUIntArray arrExtraPages;
			for (int i = 0; i < nMaxPages; i++) {
				int iPage = iRange * nMaxPages + i;
				arrExtraPages.Add(iPage);
			}

			_SplitWithRange(pSrcDoc, arrExtraPages, csTargetPDF);

			
			if (pProgress) {
				if (pProgress->Cancelled()) {
					break;
				}
				
				pProgress->SetPos(iRange+1);
				pProgress->PeekAndPump();
			}
			if (pProg) {
				int iPage = iRange * nMaxPages + nMaxPages;
				pProg->SetCurPos(100.f/nPages*iPage+0.5f);
			}
		}
		if (nStill > 0) {
			CString csTargetPDF = _GetFinalPath(szFolder, bLabel, bLabelBefor,
				szLabel, szSep, szTitle, nRange + 1, bOverwrite);
			CUIntArray arrExtraPages;
			for (int i = nRange * nMaxPages; i < nPages; i++) {
				arrExtraPages.Add(i);
			}
			_SplitWithRange(pSrcDoc, arrExtraPages, csTargetPDF);
			
			if (pProgress && !pProgress->Cancelled()) {
				
				pProgress->SetPos(nRange + 1);
				pProgress->PeekAndPump();
			}
			if (pProg) {
				int iPage = nRange * nMaxPages;
				pProg->SetCurPos(100.f/nPages*iPage+0.5f);
			}
		}

		pSrcDoc->Close();
	}

	PDSDK_ReleaseDocument(pSrcDoc);
}

static int _CalcPageCountByFileSize(IPDF_Document* pSrcDoc, int iStart, int nMaxMB, 
	 CString& csTempFile, CAmdEdt_ProgressPanel* pProgress) {

	
	TCHAR pPath[MAX_PATH];
	memset(pPath, 0, sizeof(pPath));
	GetTempPath(MAX_PATH, pPath);
	CString csTempPath = pPath;
	csTempPath += L"\\amdsplit_calcfilesize_tmp.pdf";
	
	ULONGLONG uMaxLen = nMaxMB * 1024 * 1024;
	int nCount = 0;
	
	CUIntArray arrExtraPages;
	int nPages = pSrcDoc->GetPageCount();
	for (int i = iStart; i < nPages; i++) {
		if (PathFileExists(csTempPath)) {
			DeleteFile(csTempPath);
		}
		arrExtraPages.Add(i);
		_SplitWithRange(pSrcDoc, arrExtraPages, csTempPath);

		if (pProgress) {
			if (pProgress->Cancelled()) {
				return 0;
			}
			pProgress->SetPos(i + 1);
			pProgress->PeekAndPump();
		}

		CFile f;
		if (f.Open(csTempPath, CFile::modeRead)) {
			ULONGLONG len = f.GetLength();
			f.Close();
			
			if (len > uMaxLen) {
				nCount = i - iStart + 1;
				csTempFile = csTempPath;
				break;
			}
			else {
				if (i == nPages - 1) {
					nCount = i - iStart + 1;
					csTempFile = csTempPath;
					break;
				}
			}
			
		}
	}
	return nCount;
}


void _SplitPDF_FileSize(LPCWSTR szFile, LPCSTR pwd, int nMaxMB, LPCWSTR szFolder,
	BOOL bLabel, BOOL bLabelBefor, LPCWSTR szLabel,
	LPCWSTR szSep, LPCWSTR szTitle, BOOL bOverwrite,
	CAmdEdt_ProgressPanel* pProgress, iAmdEdt_Progress* pProg)
{
	IPDF_Document* pSrcDoc = PDSDK_NewDocument();
	if (pwd) {
		pSrcDoc->InputPassword(pwd);
	}
	int nPart = 1;
	if (0 == pSrcDoc->Open(szFile, 0)) {
		int nPages = pSrcDoc->GetPageCount();

		
		if (pProgress) {
			pProgress->SetRange(1, nPages);
			pProgress->SetPos(1);
			pProgress->PeekAndPump();
		}
		if (pProg) {
			pProg->SetCurPos(1);
		}

		int iStartPage = 0;
		while (iStartPage >= 0 && iStartPage < nPages) {
			CString csTempFile;
			int nCount = _CalcPageCountByFileSize(pSrcDoc, iStartPage, nMaxMB, csTempFile, pProgress);
			if (nCount > 0) {
				CString csTargetPDF = _GetFinalPath(szFolder, bLabel, bLabelBefor,
					szLabel, szSep, szTitle, nPart++, bOverwrite);
				MoveFile(csTempFile, csTargetPDF);
				iStartPage += nCount;

				
				if (pProgress) {
					if (pProgress->Cancelled()) {
						break;
					}
					pProgress->SetPos(iStartPage);
					pProgress->PeekAndPump();
				}
				if (pProg) {
					pProg->SetCurPos(100.f/nPages * (iStartPage+1));
				}
			}
			else if (0 == nCount) {
				break;
			}
		}

		
		if (pProgress && !pProgress->Cancelled()) {
			pProgress->SetPos(nPages);
			pProgress->PeekAndPump();
		}
		if (pProg) {
			pProg->SetCurPos(100);
		}
		pSrcDoc->Close();
	}
	PDSDK_ReleaseDocument(pSrcDoc);
}

void _SplitPDF_Outline(LPCWSTR szFile, LPCSTR pwd, BOOL bOverwrite,
	LPCWSTR szFolder, CAmdEdt_ProgressPanel* pProgress, iAmdEdt_Progress* pProg)
{
	IPDF_Document* pSrcDoc = PDSDK_NewDocument();
	if (pwd) {
		pSrcDoc->InputPassword(pwd);
	}
	if (0 == pSrcDoc->Open(szFile, 0)) {
		int nPages = pSrcDoc->GetPageCount();
		if (0 == nPages) {
			return;
		}
		IPDF_BookmarkTree* pTree = pSrcDoc->GetBookmarks();
		if (!pTree) {
			
			if (pProgress) {
				pProgress->SetRange(1, 100);
				pProgress->SetPos(1);
				pProgress->PeekAndPump();
			}
			CString csTitle = L"";
			CString csFile = szFile;
			int nPos = csFile.ReverseFind(L'\\');
			int nPos2 = csFile.ReverseFind(L'.');
			if (nPos > 0 && nPos2 > 0 && nPos2 > nPos) {
				csTitle = csFile.Mid(nPos + 1, nPos2 - nPos - 1);
			}
			
			_CopyFile(szFile, szFolder, FALSE, NULL, FALSE, NULL, csTitle, bOverwrite);
			pSrcDoc->Close();
			PDSDK_ReleaseDocument(pSrcDoc);

			
			if (pProgress) {
				pProgress->SetPos(100);
				pProgress->PeekAndPump();
			}
			return;
		}
		else {

			
			if (pProgress) {
				pProgress->SetRange(1, nPages);
				pProgress->SetPos(1);
				pProgress->PeekAndPump();
			}

			int iLastBM = 0;
			BOOL bFirst = TRUE;
			
			CString csTitle = L"";
			IPDF_Bookmark* pBM = pTree->GetFirstChild(NULL);
			while (pBM) {
				PDSDK_Dest dest;
				pBM->GetDestInfo(&dest, pSrcDoc);
				if (bFirst && dest.page_index != 0) {
					CUIntArray arrRange;
					for (int i = 0; i < dest.page_index; i++) {
						arrRange.Add(i);
					}
					bFirst = FALSE;
					iLastBM = dest.page_index;
					
					CString csTargetPDF = _GetFinalPath(szFolder, FALSE, FALSE,
						NULL, NULL, L"0", 0, bOverwrite);
					csTitle = pBM->GetTitle();
					_SplitWithRange(pSrcDoc, arrRange, csTargetPDF);
				}
				else {
					if (dest.page_index == iLastBM) {
						pBM = pTree->GetNextSibling(pBM);
						continue;
					}
					CUIntArray arrRange;
					for (int i = iLastBM; i < dest.page_index; i++) {
						arrRange.Add(i);
					}
					CString csTargetPDF = _GetFinalPath(szFolder, FALSE, FALSE,
						NULL, NULL, csTitle, 0, bOverwrite);

					_SplitWithRange(pSrcDoc, arrRange, csTargetPDF);
					csTitle = pBM->GetTitle();
					iLastBM = dest.page_index;
				}

				
				if (pProgress) {
					if (pProgress->Cancelled()) {
						break;
					}
					pProgress->SetPos(iLastBM);
					pProgress->PeekAndPump();
				}
				if (pProg) {
					pProg->SetCurPos(100.f / nPages * (iLastBM + 1));
				}

				pBM = pTree->GetNextSibling(pBM);
				if (pBM == NULL) {
					if (iLastBM <= nPages) {
						CUIntArray arrRange;
						for (int i = iLastBM; i < nPages; i++) {
							arrRange.Add(i);
						}
						CString csTargetPDF = _GetFinalPath(szFolder, FALSE, FALSE,
							NULL, NULL, csTitle, 0, bOverwrite);

						_SplitWithRange(pSrcDoc, arrRange, csTargetPDF);

						
						if (pProgress) {
							pProgress->SetPos(nPages);
							pProgress->PeekAndPump();
						}
						if (pProg) {
							pProg->SetCurPos(100);
						}
					}

					break;
				}
			}
		}

		pSrcDoc->Close();
	}
	PDSDK_ReleaseDocument(pSrcDoc);
}


void _SplitStringByCRLF(const CString& strSource, CStringArray& arrResult, BOOL bSkipEmptyLines)
{
	
	arrResult.RemoveAll();

	
	if (strSource.IsEmpty())
		return;

	int nPos = 0;
	CString strS = strSource;
	CString strLine;

	
	while ((nPos = strS.Find(_T("\r\n"))) != -1)
	{
		
		strLine = strS.Left(nPos);

		
		if (!bSkipEmptyLines || !strLine.IsEmpty())
		{
			arrResult.Add(strLine);
		}

		
		strS = strSource.Mid(nPos + 2);
	}

	
	if (!strS.IsEmpty() || !bSkipEmptyLines)
	{
		arrResult.Add(strS);
	}
}