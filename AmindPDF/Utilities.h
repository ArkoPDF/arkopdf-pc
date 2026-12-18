#pragma once
class iAmdEdt_Progress;
class CAmdEdt_ProgressPanel;

void _SetDialogFont(CWnd* pDlg);
void _GetCaptionLogFont(NONCLIENTMETRICS& ncm);
BOOL _BrowseGetFolder(LPCTSTR szTitle, CString&	szFolderPath, CWnd* pParent=NULL);


void _CopyFile(LPCWSTR szFile, LPCWSTR szFolder,
BOOL bLabel, BOOL bLabelBefor, LPCWSTR szLabel,
	LPCWSTR szSep, LPCWSTR szTitle, BOOL bOverwrite);
void _SpitPDF_Pages(LPCWSTR szFile, LPCSTR pwd, int nMaxPages, LPCWSTR szFolder,
BOOL bLabel, BOOL bLabelBefor, LPCWSTR szLabel,
	LPCWSTR szSep, LPCWSTR szTitle, BOOL bOverwrite,
	CAmdEdt_ProgressPanel* pProgress, iAmdEdt_Progress* pProg = NULL);

void _SplitPDF_FileSize(LPCWSTR szFile, LPCSTR pwd, int nMaxMB, LPCWSTR szFolder,
BOOL bLabel, BOOL bLabelBefor, LPCWSTR szLabel,
	LPCWSTR szSep, LPCWSTR szTitle, BOOL bOverwrite,
	CAmdEdt_ProgressPanel* pProgress, iAmdEdt_Progress* pProg = NULL);

void _SplitPDF_Outline(LPCWSTR szFile, LPCSTR pwd, 
	BOOL bOverwrite, LPCWSTR szFolder, 
	CAmdEdt_ProgressPanel* pProgress, iAmdEdt_Progress* pProg = NULL);

void _SplitStringByCRLF(const CString& strSource, CStringArray& arrResult, BOOL bSkipEmptyLines = TRUE);