#include "pch.h"
#include "AmindPDFDoc.h"
#include "AmindPDFView.h"
#include "pdfview.h"
#include "AmindPDF.h"
#include "Mainfrm.h"
#include "./internalSDK/iAmdEdt_Handlers.h"
#include "AmdEdt_ProgresseCtrl.h"

#include "resource.h"
#include "Amd_Language.h"
#include "PasswordProtectionDlg.h"
#include "online/online.h"
#include "Amd_UndoImpl.h"
#include "ppo_undo.h"
#include "dlgs_prompt.h"
#include "dlgWelcome.h"
#include "sign_digital/sign_dialogs.h"
#include "FileMgr/FileDateMgr.h"
#include "editcontent/pageobj_handler.h"
#include "annots/media_player_wnd.h"      
#include "floatwnd/freetext_panes.h"      



static void AmdClearPageModifyFlags(CAmindPDFDoc* pDoc)
{
	if (NULL == pDoc) {
		return;
	}
	int nPages = pDoc->GetPageCount();
	for (int i = 0; i < nPages; ++i) {
		iAmdEdt_PageView* pView = pDoc->GetPageView(i);
		if (pView) {
			pView->SetModifyFlags(0);
		}
	}
}




static CAmindPDFView* AmdGetPDFView(CAmindPDFDoc* pDoc)
{
	if (NULL == pDoc) return NULL;
	POSITION pos = pDoc->GetFirstViewPosition();
	while (pos) {
		CView* pView = pDoc->GetNextView(pos);
		if (pView && pView->IsKindOf(RUNTIME_CLASS(CAmindPDFView)))
			return (CAmindPDFView*)pView;
	}
	return NULL;
}
static void AmdReleasePageViewsBeforeClose(CAmindPDFView* pView)
{
	if (NULL == pView) return;
	CAmdEdt_PDFView* pPDF = pView->GetPDFView();
	if (NULL == pPDF) return;
	
	
	
	
	
	CAmindPDFDoc* pDoc = pView->GetDocument();
	if (pDoc) {
		CAmdMediaPlayerWnd::NotifyDocumentClosed(pDoc);
		AmdMeasureBar_DocumentClosed(pDoc);
		theApp.OnDocWillClose(pDoc);
		theApp.OnDocDidClose(pDoc);
		
		
		
		pDoc->ClearSelection();
	}
	
	
	
	iAmdEdt_ObjectHandler* pH = theApp.GetObjHandlerByObjType(PAGEOBJ_IMAGE);
	if (pH) {
		CAmdEdt_ImgObjHandler* pImg = static_cast<CAmdEdt_ImgObjHandler*>(pH);
		if (pImg) pImg->DetachImgPane();
	}
	
	
	
	pPDF->SetDemoImgObj(NULL, NULL, FALSE);
	pPDF->SetDemoAnnot(NULL, NULL, FALSE);
	pPDF->ReloadPages();
}
static void AmdRebuildViewsAfterOpen(CAmindPDFView* pView)
{
	
	
	
	
	if (pView) pView->ReOpenPDF();

	
	
	if (pView) {
		CAmindPDFDoc* pDoc = pView->GetDocument();
		if (pDoc) {
			iAmdEdt_Undo* pUndo = pDoc->GetUndo();
			if (pUndo) {
				pUndo->Reset();
			}
		}
	}
}


static void PlaceSaveProgressInPDFView(CMainFrame* pFrame, CWnd& panel)
{
	if (NULL == pFrame) return;
	CAmdEdt_PDFView* pView = pFrame->GetActivePDFView();
	if (NULL == pView || !pView->GetSafeHwnd()) return;
	CRect rcView, rcPanel;
	pView->GetWindowRect(&rcView);
	panel.GetWindowRect(&rcPanel);
	int x = rcView.right - rcPanel.Width() - 16;
	int y = rcView.bottom - rcPanel.Height() - 16;
	if (x < rcView.left + 8) x = rcView.left + 8;
	if (y < rcView.top + 8) y = rcView.top + 8;
	panel.SetWindowPos(NULL, x, y, 0, 0,
		SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
}


IPDF_Document* CAmindPDFDoc::GetPDDoc(){
	return m_pPDDoc;
}
void CAmindPDFDoc::SetPDDoc(IPDF_Document* pPDDoc) {
	m_pPDDoc = pPDDoc;
}
int CAmindPDFDoc::GetPageCount(){
	if (NULL == m_pPDDoc) {
		return 0;
	}
	return m_pPDDoc->GetPageCount();
}
iAmdEdt_PageView* CAmindPDFDoc::GetPageView(int iPage){
	POSITION pos = this->GetFirstViewPosition();
	while (pos) {
		CView* pView = this->GetNextView(pos);
		if (pView->IsKindOf(RUNTIME_CLASS(CAmindPDFView))) {
			CAmindPDFView* pAmdPDFView = (CAmindPDFView*)pView;
			if (pAmdPDFView) {
				CAmdEdt_PDFView* pPDFView = pAmdPDFView->GetPDFView();
				if (pPDFView) {
					return (iAmdEdt_PageView*)pPDFView->GetPageView(iPage);
				}
			}
			
		}
		
	}
	return NULL;
}
iAmdEdt_PageView* CAmindPDFDoc::FindPageView(void* page_handler)
{
	POSITION pos = this->GetFirstViewPosition();
	while (pos) {
		CView* pView = this->GetNextView(pos);
		if (pView->IsKindOf(RUNTIME_CLASS(CAmindPDFView))) {
			CAmindPDFView* pAmdPDFView = (CAmindPDFView*)pView;
			if (pAmdPDFView) {
				CAmdEdt_PDFView* pPDFView = pAmdPDFView->GetPDFView();
				if (pPDFView) {
					return (iAmdEdt_PageView*)pPDFView->FindPageView(page_handler);
				}
			}

		}

	}
	return NULL;
}

iAmdEdt_PageView* CAmindPDFDoc::GetCurPageView(int* pIndex )
{
	POSITION pos = this->GetFirstViewPosition();
	while (pos) {
		CView* pView = this->GetNextView(pos);
		if (pView->IsKindOf(RUNTIME_CLASS(CAmindPDFView))) {
			CAmindPDFView* pAmdPDFView = (CAmindPDFView*)pView;
			CAmdEdt_PDFView* pPDFView = pAmdPDFView->GetPDFView();
			if (pPDFView) {
				int iPage = pPDFView->GetCurPageView();
				if (pIndex) {
					*pIndex = iPage;
				}
				return (iAmdEdt_PageView*)pPDFView->GetPageView(iPage);
			}	
		}

	}
	return NULL;
}
BOOL CAmindPDFDoc::IsChanged() 
{ 
	return m_bModified; 
}
void CAmindPDFDoc::SetChanged(BOOL bModified){
	if (m_bModified == bModified) {
		return;
	}
	if (bModified && m_bHasSignatures && !m_bSignedEditAllowed && !m_bInSignedEditWarning) {
		m_bInSignedEditWarning = TRUE;
		int ret = ShowSignedEditWarning(AfxGetMainWnd());
		if (ret != IDOK) {
			m_bInSignedEditWarning = TRUE;   
			if (m_pUndo && m_pUndo->CanUndo()) {
				m_pUndo->Undo();
			}
			else {
				AfxMessageBox(L"无法自动撤销上一次操作，请手动撤销。", MB_OK | MB_ICONWARNING);
			}
			m_bInSignedEditWarning = FALSE;
			return;
		}
		m_bInSignedEditWarning = FALSE;
		m_bSignedEditAllowed = TRUE;
	}
	m_bModified = bModified;
	CMainFrame* pMainFrame = (CMainFrame*)AfxGetMainWnd();
	if (pMainFrame) {
		CString csTitle = this->GetTitle();
		pMainFrame->UpdataTabLabel(csTitle, bModified, m_pPDDoc->IsEncrypted(), FALSE);
	}
	
}
void CAmindPDFDoc::SetModifyModule(int nModuleFlag)
{
	m_nModifyModules |= nModuleFlag;
}
int CAmindPDFDoc::GetModifyModuleFlag() {
	return m_nModifyModules;
}
const wchar_t* CAmindPDFDoc::GetPath(){
	return this->GetPathName();
}
void CAmindPDFDoc::AddModifyPage(PDF_PageHandler page_handler)
{
	m_arrModifiedPages.Add(page_handler);
}

BOOL CAmindPDFDoc::MovePages(int nMoveTo, const CUIntArray& arrMovePages) 
{ 
	if (m_pPDDoc) {
		IPDF_PageOrganizer* pPPO = m_pPDDoc->GetPageOrganizer();
		if (pPPO) {
			int nPages = arrMovePages.GetSize();
			if (nPages > 0) {
				theApp.OnBeforeMovePages(this, nMoveTo, arrMovePages);
				unsigned int* pPages = new unsigned int[nPages];
				for (int i = 0; i < nPages; i++) {
					pPages[i] = arrMovePages.GetAt(i);
					pPPO->MovePages(nMoveTo, pPages, 1);
				}
				
				delete[] pPages;
				pPPO->Release();

				theApp.OnAfterMovePages(this, nMoveTo, arrMovePages);

				CAmdEdt_AnnotUndo_MovePages* pUndoItem = new CAmdEdt_AnnotUndo_MovePages(this, nMoveTo, arrMovePages[0], nPages);
				GetUndo()->AddItem(pUndoItem);

				return TRUE;
			}
			
		}
		
	}
	return FALSE; 
}

BOOL CAmindPDFDoc:: InsertPages(int nInsertAt, const IPDF_Document* pSrcDoc,
	const CUIntArray& arrSrcPages, BOOL bReplaceFormName,
	BOOL bAllDoc, const CString& csTitle) {
	if (m_pPDDoc) {
		IPDF_PageOrganizer* pPPO = m_pPDDoc->GetPageOrganizer();
		if (pPPO) {
			int nPages = arrSrcPages.GetSize();
			if (nPages > 0) {
				int* pPages = new int[nPages];
				for (int i = 0; i < nPages; i++) {
					pPages[i] = arrSrcPages.GetAt(i);
				}

				CAmdEdt_AnnotUndo_InsertPages* pUndoItem = new CAmdEdt_AnnotUndo_InsertPages(this, nInsertAt, nPages);
				theApp.OnBeforeInsertPages(this, nInsertAt, nPages);
				pPPO->InsertPagesFrom(nInsertAt, pSrcDoc, pPages, nPages);
				delete[] pPages;
				pPPO->Release();
				theApp.OnAfterInsertPages(this, nInsertAt, nPages);

				pUndoItem->ClonePageDicts();
				GetUndo()->AddItem(pUndoItem);
				return TRUE;
			}
		}

	}
	return FALSE;
}

BOOL CAmindPDFDoc::ExtractPages(const CUIntArray& arrExtraPages, IPDF_Document* pDestDoc) 
{ 
	if (m_pPDDoc) {
		IPDF_PageOrganizer* pPPO = m_pPDDoc->GetPageOrganizer();
		if (pPPO) {
			int nPages = arrExtraPages.GetSize();
			if (nPages > 0) {
				int* pPages = new int[nPages];
				for (int i = 0; i < nPages; i++) {
					pPages[i] = arrExtraPages.GetAt(i);
				}
				theApp.OnBeforeExtractPage(this, arrExtraPages, pDestDoc);
				pPPO->ExtractPages(pPages, nPages, pDestDoc);
				delete[] pPages;
				theApp.OnAfterExtractPage(this, arrExtraPages, pDestDoc);
			}
			pPPO->Release();
			return TRUE;
		}

	}
	return FALSE;
}

BOOL CAmindPDFDoc::DeletePages(int iStart, int nCount) 
{
	if (m_pPDDoc) {
		IPDF_PageOrganizer* pPPO = m_pPDDoc->GetPageOrganizer();
		if (pPPO) {
			CAmdEdt_AnnotUndo_DeletPages* pUndoItem = new CAmdEdt_AnnotUndo_DeletPages(this, iStart, nCount);
			pUndoItem->ClonePageDicts();

			theApp.OnBeforeDeletePages(this, iStart, nCount);
			pPPO->DeletePages(iStart, nCount);
			pPPO->Release();
			theApp.OnAfterDeletePages(this, iStart, nCount);

			GetUndo()->AddItem(pUndoItem);
			return TRUE;
		}

	}
	return FALSE;
}


BOOL CAmindPDFDoc:: ReplacePages(int iStart, const IPDF_Document* pSrcDoc, const CUIntArray& arrSrcPages) 
{
	if (m_pPDDoc) {
		IPDF_PageOrganizer* pPPO = m_pPDDoc->GetPageOrganizer();
		if (pPPO) {
			int nPages = arrSrcPages.GetSize();
			if (nPages > 0) {
				int* pPages = new int[nPages];
				for (int i = 0; i < nPages; i++) {
					pPages[i] = arrSrcPages.GetAt(i);
				}
				
				CAmdEdt_AnnotUndo_ReplacePages* pUndoItem = new CAmdEdt_AnnotUndo_ReplacePages(this, iStart, nPages);
				pUndoItem->ClonePageDicts();

				theApp.OnBeforeReplacePages(this, iStart, pSrcDoc, arrSrcPages);
				pPPO->RepalcePages(iStart, nPages, pSrcDoc, pPages, nPages);
				delete[] pPages;
				pPPO->Release();
				theApp.OnAfterReplacePages(this, iStart, pSrcDoc, arrSrcPages);

				pUndoItem->ClonePageDicts_ReplacedPages();
				GetUndo()->AddItem(pUndoItem);
				return TRUE;
			}
		}

	}
	return FALSE;
}

BOOL CAmindPDFDoc:: SwapTwoPage(int iPage1, int iPage2) 
{
	if (m_pPDDoc) {
		IPDF_PageOrganizer* pPPO = m_pPDDoc->GetPageOrganizer();
		if (pPPO) {
			theApp.OnBeforeSwapTwoPage(this, iPage1, iPage2);
			pPPO->SwapPages(iPage1, iPage2);
			pPPO->Release();
			theApp.OnAfterSwapTwoPage(this, iPage1, iPage2);
			return TRUE;
		}

	}
	return FALSE;
}

BOOL CAmindPDFDoc:: RotatePage(int iPage, int nRotate) 
{
	if (m_pPDDoc) {
		IPDF_PageOrganizer* pPPO = m_pPDDoc->GetPageOrganizer();
		if (pPPO) {
			CAmdEdt_AnnotUndo_RotatePage* pUndoItem = new CAmdEdt_AnnotUndo_RotatePage(this, iPage, nRotate);
			pUndoItem->m_nOldRotate = this->GetPageView(iPage)->GetPDPage()->GetRotate();

			theApp.OnBeforeRotatePage(this, iPage, nRotate);
			pPPO->RotatePage(iPage, nRotate);
			pPPO->Release();
			theApp.OnAfterRotatePage(this, iPage, nRotate);

			GetUndo()->AddItem(pUndoItem);
			return TRUE;
		}

	}
	return FALSE;
}

BOOL CAmindPDFDoc:: ResizePage(int iPage, const PDSDK_FloatRect *pMediaBox, const PDSDK_FloatRect *pCropBox) 
{
	if (m_pPDDoc) {
		IPDF_PageOrganizer* pPPO = m_pPDDoc->GetPageOrganizer();
		if (pPPO) {
			theApp.OnBeforeResizePage(this, iPage, pMediaBox, pCropBox);
			if (pMediaBox) {
				pPPO->ResetMediaBox(iPage, pMediaBox);
			}
			if (pCropBox) {
				pPPO->ResetCropBox(iPage, pCropBox);
			}
			pPPO->Release();
			theApp.OnAfterResizePage(this, iPage, pMediaBox, pCropBox);
			return TRUE;
		}

	}
	return FALSE;
}

class CAmdEdt_SavePause : public IPDF_Pause
{
public:
	CAmdEdt_SavePause() { m_Ticks = 50; m_StartTime = 0; }
	virtual ~CAmdEdt_SavePause(){}
	virtual int	NeedToPause() {
		DWORD curTime = 0;
		curTime = GetTickCount();

		if ((curTime - m_StartTime) > this->m_Ticks){
			return TRUE;
		}
		else{
			return FALSE;
		}
		return TRUE;
	}
	void	SetTicks(DWORD ticks) {
		m_Ticks = ticks; m_StartTime = GetTickCount();
	}
	DWORD            m_Ticks;
	DWORD            m_StartTime;
};

class CAmdEdt_SaveProress : public IPDF_Progress
{
public:
	CAmdEdt_SaveProress() { m_bCancel = FALSE; m_pProgress = NULL; }
	virtual ~CAmdEdt_SaveProress() {}

	virtual int IsCancel() { return m_bCancel; }
	virtual void SetRange(float min, float max) { m_pProgress->SetRange(min, max); }
	virtual void SetCurPos(float pos) { m_pProgress->SetPos(pos);
		m_pProgress->PeekAndPump();
		if (m_pProgress->Cancelled()) {
			SetCancel();
		}
	}

	void SetCancel() { m_bCancel = TRUE; }
	void SetUIProgress(CAmdEdt_ProgressPanel* p) { m_pProgress = p; }
protected:
	BOOL m_bCancel;
	CAmdEdt_ProgressPanel* m_pProgress;
};
static int AmdB64Val(char c)
{
	if (c >= 'A' && c <= 'Z') return c - 'A';
	if (c >= 'a' && c <= 'z') return c - 'a' + 26;
	if (c >= '0' && c <= '9') return c - '0' + 52;
	if (c == '+') return 62;
	if (c == '/') return 63;
	return -1;
}

static BOOL AmdBase64Decode(const CStringA& a, unsigned char* pOut, UINT nCap, UINT& nOut)
{
	nOut = 0;
	int acc = 0, bits = 0;
	for (int i = 0; i < a.GetLength(); i++)
	{
		int v = AmdB64Val(a[i]);
		if (v < 0) continue;  
		acc = (acc << 6) | v;
		bits += 6;
		if (bits >= 8)
		{
			bits -= 8;
			if (nOut >= nCap) return FALSE;
			pOut[nOut++] = (unsigned char)((acc >> bits) & 0xFF);
		}
	}
	return nOut > 0;
}




BOOL AmdLoadLicenseToken(unsigned char* pBuf, UINT nCap, UINT& nLen)
{
	nLen = 0;
	wchar_t szDir[MAX_PATH] = {0};
	if (::GetEnvironmentVariableW(L"APPDATA", szDir, MAX_PATH) == 0)
		return FALSE;
	CString csDir = szDir;
	csDir += L"\\ArkoPDF";

	CStringA aB64;
	CString csTok = csDir + L"\\license.token";
	CFile f;
	if (f.Open(csTok, CFile::modeRead | CFile::shareDenyWrite))
	{
		UINT n = (UINT)f.GetLength();
		if (n > 0 && n < 4096)
		{
			f.Read(aB64.GetBuffer(n), n);
			aB64.ReleaseBuffer(n);
		}
		f.Close();
	}
	if (!aB64.IsEmpty() && AmdBase64Decode(aB64, pBuf, nCap, nLen))
		return TRUE;

	
	CString csLic = csDir + L"\\license.lic";
	if (f.Open(csLic, CFile::modeRead | CFile::shareDenyWrite))
	{
		UINT n = (UINT)f.GetLength();
		if (n > nCap) n = nCap;
		if (n > 0) f.Read(pBuf, n);
		f.Close();
		nLen = n;
		return nLen > 0;
	}
	return FALSE;
}



BOOL AmdConfirmTrialSave()
{
	if (theApp.HasLicense()) {
		return TRUE;
	}
	CWelcomeDlg dlg;
	CString csWel = CAmdEdt_LanguageMgr::LoadStringW("AmindPDF", IDS_WELCOME_TRAILVERSION);
	dlg.SetWelcomeTitle(csWel);
	CString csQ = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_WELCOME_SAVEWITHMARK);
	dlg.SetQuitTitle(csQ);
	return dlg.DoModal() != IDCLOSE;
}

int CAmindPDFDoc::Save()
{
	
	
	
	if (!theApp.HasLicense()) {
		BOOL bShowDlg = TRUE;

		BOOL bIsContentModifed = FALSE;
		int nPages = GetPageCount();
		for (int i = 0; i < nPages; i++) {
			DWORD dw = GetPageView(i)->GetModifyFlags();
			if (dw&PAGE_MODIFY_ANNOTS) {
				bShowDlg = FALSE;
			}else if ((dw&PAGE_MODIFY_PARA) || (dw&PAGE_MODIFY_PAGEOBJ)) {
				bIsContentModifed = TRUE;
				break;
			}
		}
		
		if (bIsContentModifed) {
			CString cs = GetPathName();
			if (theApp.CanTryFile(cs)) {
				bShowDlg = FALSE;
				theApp.AddAnTryFile(cs);
			}
			else {
				bShowDlg = TRUE;
				
			}
		}


		if (bShowDlg) {
			
			if (!AmdConfirmTrialSave()) {
				return 0;
			}
		}

	}
	
	CMainFrame* pMainFrame = (CMainFrame*)AfxGetMainWnd();
	
	int nModPages = m_arrModifiedPages.GetSize();
	for (int i = 0; i < nModPages; i++) {
		PDF_PageHandler h = m_arrModifiedPages[i];
		if (h) {
			int nPages = GetPageCount();
			for (int j = 0; j < nPages; j++) {
				IPDF_Page* pPage = GetPageView(j)->GetPDPage();
				if (pPage) {
					if (h == pPage->GetHandler()) {
						pPage->GenerateContent();
					}
				}
				
			}
		}
	}
	m_arrModifiedPages.RemoveAll();

	
	CStringA DateStr;
	SYSTEMTIME thetime;
	::GetLocalTime(&thetime);
	DateStr.Format("D:%04d%02d%02d%02d%02d%02d", thetime.wYear, thetime.wMonth,
		thetime.wDay, thetime.wHour,
		thetime.wMinute, thetime.wSecond);
	this->GetPDDoc()->SetModifyDate((LPCSTR)DateStr);

	
	CString szTempSaveFile = this->GetPath();
	int ret = szTempSaveFile.ReverseFind(L'\\');
	if (ret != -1) {
		szTempSaveFile.Insert(ret + 1, L"~$");
	}
	if (szTempSaveFile.GetLength() >= MAX_PATH){
		WCHAR lpTempPath[MAX_PATH];
		::GetTempPathW(MAX_PATH, lpTempPath);
		WCHAR wsFileName[MAX_PATH];
		int iLen = ::GetTempFileNameW(lpTempPath, L"ArkoPDF", 0, wsFileName);
		CString csTemp;
		csTemp = wsFileName;
		::DeleteFile(wsFileName);
		int nLength = csTemp.GetLength();
		if (nLength > 3) {
			csTemp.SetAt(nLength - 3, L'p');
			csTemp.SetAt(nLength - 2, L'd');
			csTemp.SetAt(nLength - 1, L'f');
			szTempSaveFile = csTemp;
		}
		
	}
	
	theApp.OnDocWillSave(this);

	DWORD flag = PDF_CREATE_PROGRESSIVE;
	flag |= PDF_CREATE_OBJECTSTREAM;
	
	BOOL bCanceled = FALSE;
	IPDF_Creator* pCreator = PDSDK_NewCreator();
	if (pCreator) {
		pCreator->Init(this->GetPDDoc(), flag);

		
		unsigned char licBuf[512];
		UINT licLen = 0;
		if (AmdLoadLicenseToken(licBuf, sizeof(licBuf), licLen))
			pCreator->SetLicense(licBuf, licLen);

		
		if (m_EncryptInfo.m_nType == ENCRYPTE_TYPE_REMOVE) {
			pCreator->RemoveSecurity();
			m_csPwd = L"";
		}
		else if (m_EncryptInfo.m_nType == ENCRYPTE_TYPE_ADD) {
			CStringA csUserPwd = "";
			if (m_EncryptInfo.m_bDocOpenPwd) {
				csUserPwd = _UnicodeToUtf8(m_EncryptInfo.m_csUserPwd);
				m_csPwd = csUserPwd;
			}
			CStringA csOwnerPwd = "";
			if (m_EncryptInfo.m_bPermPwd) {
				csOwnerPwd = _UnicodeToUtf8(m_EncryptInfo.m_csOwnerPwd);
				m_csPwd = csOwnerPwd;
			}
			
			pCreator->RemoveSecurity();
			pCreator->SetSecurity(m_EncryptInfo.m_nPerm, (LPCSTR)csOwnerPwd, (LPCSTR)csUserPwd,
				m_EncryptInfo.m_nCipher, m_EncryptInfo.m_nKeyLen, m_EncryptInfo.m_bEncryptMetaData);
		}

		CAmdEdt_SavePause pause;
		pause.SetTicks(50);
		CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_SAVING);
		CAmdEdt_ProgressPanel uiProgress(pMainFrame, csTip);
		uiProgress.SetText(csTip);
		
		uiProgress.GoModal();
		PlaceSaveProgressInPDFView(pMainFrame, uiProgress);
		CAmdEdt_SaveProress prog;
		prog.SetUIProgress(&uiProgress);
		pCreator->Create(szTempSaveFile, &pause, &prog);
		bCanceled = prog.IsCancel();
		

		pCreator->Release();
	}
	if (bCanceled) {
		DeleteFile(szTempSaveFile);
		return 0;
	}

	CString csPath = this->GetPath();
	if (m_bMemDoc) {
		if (m_csMemDocSavedPath.IsEmpty()) {
			CFileDialog dlg(FALSE, L"pdf", GetTitle());
			if (IDOK == dlg.DoModal()) {
				csPath = dlg.GetPathName();
				m_csMemDocSavedPath = csPath;
				
			}
			else {
				return 0;
			}
		}
		else {
			csPath = m_csMemDocSavedPath;
		}
		
	}
	if (!CopyFile(szTempSaveFile, csPath, FALSE)) {
		
		
	}
	BOOL bNeedReOpen = FALSE;
	if (bNeedReOpen) {
		
		
		
		return TRUE;
	}
	else {
		if (!this->m_bMemDoc) {
			
			
			
			
			
			
			
			
			if (m_bNeedReOpenAfterSave) {
				CAmindPDFView* pView = AmdGetPDFView(this);
				AmdReleasePageViewsBeforeClose(pView);
				this->GetPDDoc()->Close(TRUE);
				this->GetPDDoc()->Open(this->GetPath(), TRUE);
				AmdRebuildViewsAfterOpen(pView);
				m_bNeedReOpenAfterSave = FALSE;
			}
		}
		else {
			m_bMemDoc = FALSE;
			
			int nPos = csPath.ReverseFind(L'.');
			int nPos2 = csPath.ReverseFind(L'\\');

			CString csTitle = csPath.Mid(nPos2 + 1, nPos - nPos2 - 1);
			this->SetTitle(csTitle);
			pMainFrame->UpdataTabLabel(csTitle, FALSE, FALSE, FALSE);

			
			
			ReOpenSavedMemDoc(csPath);
		}
		
	}
	theApp.OnDocDidSave(this);
	AmdClearPageModifyFlags(this);

	






	{
		CString csSavedPath = this->GetPathName();
		if (!csSavedPath.IsEmpty()) {
			CAmdEdt_RecntFileListMgr recentMgr;
			recentMgr.AddRecord(csSavedPath, FALSE);
		}
	}

	DeleteFile(szTempSaveFile);
	this->SetChanged(FALSE);

	return 1;
}
void CAmindPDFDoc::ReOpenSavedMemDoc(const CString& csPDF)
{
	
	m_arrModifiedPages.RemoveAll();
	m_arrSelObjs.RemoveAll();
	m_arrStoreFont.RemoveAll();
	m_pCurCaptureObj = NULL;
	m_pFocusAnnot = NULL;

	
	CAmindPDFView* pAmdPDFView = NULL;
	POSITION pos = this->GetFirstViewPosition();
	while (pos) {
		CView* pView = this->GetNextView(pos);
		if (pView->IsKindOf(RUNTIME_CLASS(CAmindPDFView))) {
			pAmdPDFView = (CAmindPDFView*)pView;
			if (pAmdPDFView) {
				break;
			}
		}
	}
	if (pAmdPDFView) {
		
		
		IPDF_Document* pPDDoc = PDSDK_NewDocument();
		pPDDoc->Open(csPDF, FALSE);
		IPDF_Document* pOld = m_pPDDoc;
		iAmdEdt_Tool* pOldTool = theApp.GetCurTool();
		theApp.SetCurTool(TNAME_HAND, TRUE);
		m_pPDDoc = pPDDoc;
		pAmdPDFView->ReOpenPDF();
		this->SetPathName(csPDF);
		PDSDK_ReleaseDocument(pOld);

		theApp.SetCurTool(pOldTool, FALSE);
	}
}
int CAmindPDFDoc::SaveAs() 
{ 
	
	
	if (!AmdConfirmTrialSave()) {
		return 0;
	}
	CMainFrame* pMainFrame = (CMainFrame*)AfxGetMainWnd();

	
	CStringA DateStr;
	SYSTEMTIME thetime;
	::GetLocalTime(&thetime);
	DateStr.Format("D:%04d%02d%02d%02d%02d%02d", thetime.wYear, thetime.wMonth,
		thetime.wDay, thetime.wHour,
		thetime.wMinute, thetime.wSecond);
	this->GetPDDoc()->SetModifyDate((LPCSTR)DateStr);

	
	CFileDialog dlg(FALSE, L"pdf", GetTitle());
	if (IDOK == dlg.DoModal()) {
		CString csPath = dlg.GetPathName();
		CString csTitle = dlg.GetFileTitle();
		
		theApp.OnDocWillSave(this);

	
		BOOL bCanceled = FALSE;
		DWORD flag = PDF_CREATE_PROGRESSIVE;
		flag |= PDF_CREATE_OBJECTSTREAM;
		IPDF_Creator* pCreator = PDSDK_NewCreator();
		if (pCreator) {
			pCreator->Init(this->GetPDDoc(), flag);

			
			unsigned char licBuf[512];
			UINT licLen = 0;
			if (AmdLoadLicenseToken(licBuf, sizeof(licBuf), licLen))
				pCreator->SetLicense(licBuf, licLen);

			
			if (m_EncryptInfo.m_nType == ENCRYPTE_TYPE_REMOVE) {
				pCreator->RemoveSecurity();
			}
			else if (m_EncryptInfo.m_nType == ENCRYPTE_TYPE_ADD) {
				CStringA csUserPwd = "";
				if (m_EncryptInfo.m_bDocOpenPwd) {
					csUserPwd = _UnicodeToUtf8(m_EncryptInfo.m_csUserPwd);
				}
				CStringA csOwnerPwd = "";
				if (m_EncryptInfo.m_bPermPwd) {
					csOwnerPwd = _UnicodeToUtf8(m_EncryptInfo.m_csOwnerPwd);
				}

				pCreator->RemoveSecurity();
				pCreator->SetSecurity(m_EncryptInfo.m_nPerm, (LPCSTR)csOwnerPwd, (LPCSTR)csUserPwd,
					m_EncryptInfo.m_nCipher, m_EncryptInfo.m_nKeyLen, m_EncryptInfo.m_bEncryptMetaData);
			}

			CAmdEdt_SavePause pause;
			pause.SetTicks(50);
			CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_SAVING);
			CAmdEdt_ProgressPanel uiProgress(pMainFrame, csTip);
			uiProgress.SetText(csTip);

			uiProgress.GoModal();
			PlaceSaveProgressInPDFView(pMainFrame, uiProgress);
			CAmdEdt_SaveProress prog;
			prog.SetUIProgress(&uiProgress);
			pCreator->Create(csPath, &pause, &prog);
			bCanceled = prog.IsCancel();
			

			pCreator->Release();
		}
		if (bCanceled) {
			DeleteFile(csPath);
			return 0;
		}
		BOOL bNeedReOpen = FALSE;
		if (bNeedReOpen) {
			
			
			
			return TRUE;
		}
		else {
			if (!this->m_bMemDoc) {
				
				
				this->SetPathName(csPath, FALSE);
				
				m_bNeedReOpenAfterSave = FALSE;
			}
			this->SetTitle(csTitle);
		}
		theApp.OnDocDidSave(this);
		
		if (!csPath.IsEmpty()) {
			CAmdEdt_RecntFileListMgr recentMgr;
			recentMgr.AddRecord(csPath, FALSE);
		}
		if (!m_bModified) {
			m_bModified = TRUE;
		}
		this->SetChanged(FALSE);
		return 1;
	}
	return 0;
}

void CAmindPDFDoc::SetCaptureObj(iAmdEdt_HandlerParam* pCapturedObj) {
	if (NULL == pCapturedObj) {
		m_pCurCaptureObj = NULL;
		return;
	}
	if (m_pCurCaptureObj) {
		if (m_pCurCaptureObj->GetPrivate() == pCapturedObj->GetPrivate()) {
			return;
		}
	}
	m_pCurCaptureObj = pCapturedObj->Clone();

}
iAmdEdt_HandlerParam* CAmindPDFDoc::GetCurCaptureObj() {
	return m_pCurCaptureObj;
}

BOOL CAmindPDFDoc::IsAnnotSelected(IPDF_Annot* pAnnot)
{
	int nSel = m_arrSelObjs.GetSize();
	for (int i = nSel - 1; i >= 0; i--) {
		iAmdEdt_HandlerParam* pObj = m_arrSelObjs.GetAt(i);
		if (pObj) {
			if (pObj->GetPrivate() == pAnnot) {
				return TRUE;
			}
		}
	}
	return FALSE;
}
BOOL CAmindPDFDoc::IsPageObjSelected(IPDF_PageObject* pPageObj) {
	int nSel = m_arrSelObjs.GetSize();
	for (int i = nSel - 1; i >= 0; i--) {
		iAmdEdt_HandlerParam* pObj = m_arrSelObjs.GetAt(i);
		if (pObj) {
			if (pObj->GetPrivate() == pPageObj) {
				return TRUE;
			}
		}
	}
	return FALSE;
}
void CAmindPDFDoc::SetSelectionXML_MD5(const CStringA& csMD5)
{
	m_csSelXML_MD5 = csMD5;
}
CStringA CAmindPDFDoc::GetSelectionXML_MD5()
{
	return m_csSelXML_MD5;
}

iAmdEdt_Undo* CAmindPDFDoc::GetUndo()
{
	if (NULL == m_pUndo) {
		m_pUndo = new CAmdEdt_DocUndoImpl(this);
	}
	return m_pUndo;
}
void CAmindPDFDoc::UpdateUndoData()
{
	if (m_pUndo) {
		m_pUndo->UpdateItems();
	}
}
void CAmindPDFDoc::GetPerms(BOOL& bModify, BOOL& bInsertDelRotate, BOOL& bCommentSign,
	BOOL& bFillFormSign, BOOL& bCopyText, BOOL& bContentAccess, BOOL& bAnyExceptExtractPages)
{
	if (NULL == m_pPDDoc) {
		return;
	}
	if (m_pPDDoc->IsOwner() || m_bOwner) {
		bModify = TRUE;
		bInsertDelRotate = TRUE;
		bCommentSign = TRUE;
		bFillFormSign = TRUE;
		bCopyText = TRUE;
		bContentAccess = TRUE;
		bAnyExceptExtractPages = TRUE;
		return;
	}
	DWORD dwPers = m_pPDDoc->GetPermission();
	bModify = dwPers & USER_PERM_MODIFY;
	bInsertDelRotate = dwPers & USER_PERM_ASSEMBLE;
	bCommentSign = (dwPers&USER_PERM_ANNOT_FORM) && (dwPers&USER_PERM_FILL_FORM);
	bFillFormSign = (dwPers&USER_PERM_FILL_FORM);

	bCopyText = (dwPers&USER_PERM_EXTRACT) && (dwPers&USER_PERM_EXTRACT_ACCESS);
	bContentAccess = (dwPers&USER_PERM_EXTRACT_ACCESS);
	bAnyExceptExtractPages = (dwPers&USER_PERM_MODIFY) && (dwPers&USER_PERM_ANNOT_FORM);

}

BOOL CAmindPDFDoc::GetPermissionPwd()
{
	BOOL bOwnerPwd = FALSE;
	int nTimes = 0;
	while (1) {
		CPDFPT_DlgPassword dlg;
		dlg.m_bShowMaskDlg = TRUE;
		dlg.m_bPermDlg = TRUE;
		int n = dlg.DoModal();
		if (n == IDOK) {
			CString csPwd = dlg.m_csPassword;
			CStringA csPwd2 = _UnicodeToUtf8(csPwd);
			bOwnerPwd = GetPDDoc()->CheckPassword(csPwd2, csPwd2.GetLength(), TRUE);
			if (bOwnerPwd) {
				break;
			}
			++nTimes;
			if (nTimes > 3) {
				break;
			}
		}
		else if (n == IDCANCEL || n == IDCLOSE) {
			break;
		}
	}
	m_bOwner = bOwnerPwd;
	return m_bOwner;
}

void CAmindPDFDoc::AddSelection(iAmdEdt_HandlerParam* pSelectedObj)
{
	int nSel = m_arrSelObjs.GetSize();
	for (int i = nSel - 1; i >= 0; i--) {
		iAmdEdt_HandlerParam* pObj = m_arrSelObjs.GetAt(i);
		if (pObj) {
			if (pObj->GetPrivate() == pSelectedObj->GetPrivate()) {
				return;
			}
		}
	}

	m_arrSelObjs.Add(pSelectedObj->Clone());
	iAmdEdt_PageView* pView = GetCurPageView();
	theApp.NotifySurfaceSelectionChanged(pView, NULL, pView ? pView->GetPageViewIndex() : -1);
}
int CAmindPDFDoc::GetSelectionCount() {
	return m_arrSelObjs.GetSize();
}
void CAmindPDFDoc::ClearSelection()
{
	int nSel = m_arrSelObjs.GetSize();
	for (int i = nSel - 1; i >= 0; i--) {
		iAmdEdt_HandlerParam* pObj = m_arrSelObjs.GetAt(i);
		if (pObj) {
			delete pObj;
		}
	}
	m_arrSelObjs.RemoveAll();
	iAmdEdt_PageView* pView = GetCurPageView();
	theApp.NotifySurfaceSelectionChanged(pView, NULL, pView ? pView->GetPageViewIndex() : -1);
}
void CAmindPDFDoc::RemoveSelection(iAmdEdt_HandlerParam* pSelectedObj) {
	int nSel = m_arrSelObjs.GetSize();
	for (int i = nSel - 1; i >= 0; i--) {
		iAmdEdt_HandlerParam* pObj = m_arrSelObjs.GetAt(i);
		if (pObj->GetPrivate() == pSelectedObj->GetPrivate()) {
			delete pObj;
			m_arrSelObjs.RemoveAt(i);
			iAmdEdt_PageView* pView = GetCurPageView();
			theApp.NotifySurfaceSelectionChanged(pView, NULL, pView ? pView->GetPageViewIndex() : -1);
			break;
		}
	}
}
iAmdEdt_HandlerParam* CAmindPDFDoc::GetSelection(int i) {
	return m_arrSelObjs[i];
}

void CAmindPDFDoc::Selection_OnMoving(iAmdEdt_PageView* pPageView, int nMovingType, const CPoint& ptOrigin, const CPoint& ptOld, const CPoint& ptNew, BOOL bFirst)
{
	int nSel = m_arrSelObjs.GetSize();
	for (int i = nSel - 1; i >= 0; i--) {
		iAmdEdt_HandlerParam* pObj = m_arrSelObjs.GetAt(i);
		if (pObj) {
			CStringA csType = pObj->GetType();
			if (0 == csType.CompareNoCase("Annot")) {
				iAmdEdt_AnnotHandler* pHanlder = theApp.GetAnnotHandler(pObj);
				if (pHanlder) {
					pHanlder->Annot_OnMoving(pPageView, (IPDF_Annot*)pObj->GetPrivate(), nMovingType, ptOrigin, ptOld, ptNew, bFirst);
				}
			}
			else if (0 == csType.CompareNoCase("Link")) {

			}
			else if (0 == csType.CompareNoCase("Bookmark")) {

			}
			else if (0 == csType.CompareNoCase("Thumbnail")) {

			}
			













		}
	}
}
void CAmindPDFDoc::Selection_OnMoved(iAmdEdt_PageView* pPageView, int nMovingType, const CPoint& ptOrigin, const CPoint& ptNew)
{
	int nSel = m_arrSelObjs.GetSize();
	for (int i = nSel - 1; i >= 0; i--) {
		iAmdEdt_HandlerParam* pObj = m_arrSelObjs.GetAt(i);
		if (pObj) {
			CStringA csType = pObj->GetType();
			if (0 == csType.CompareNoCase("Annot")) {
				iAmdEdt_AnnotHandler* pHanlder = theApp.GetAnnotHandler(pObj);
				if (pHanlder) {
					pHanlder->Annot_OnMoved(pPageView, (IPDF_Annot*)pObj->GetPrivate(), nMovingType, ptOrigin, ptNew);
				}
			}
			else if (0 == csType.CompareNoCase("Link")) {

			}
			else if (0 == csType.CompareNoCase("Bookmark")) {

			}
			else if (0 == csType.CompareNoCase("Thumbnail")) {

			}
			else if (0 == csType.CompareNoCase("ImgObj")) {

			}
			else if (0 == csType.CompareNoCase("PathObj")) {

			}
		}
	}
	m_pCurCaptureObj = NULL;
}
void CAmindPDFDoc::Selection_CancelMoving(iAmdEdt_PageView* pPageView, int nMovingType, const CPoint& ptOrigin, const CPoint& ptNew)
{
	int nSel = m_arrSelObjs.GetSize();
	for (int i = nSel - 1; i >= 0; i--) {
		iAmdEdt_HandlerParam* pObj = m_arrSelObjs.GetAt(i);
		if (pObj) {
			CStringA csType = pObj->GetType();
			
			if (0 == csType.CompareNoCase("Annot")) {
				iAmdEdt_AnnotHandler* pHanlder = theApp.GetAnnotHandler(pObj);
				if (pHanlder) {
					pHanlder->Annot_CancelMoving(pPageView, (IPDF_Annot*)pObj->GetPrivate(), nMovingType, ptOrigin, ptNew);
				}
			}
			else if (0 == csType.CompareNoCase("Link")) {

			}
			else if (0 == csType.CompareNoCase("Bookmark")) {

			}
			else if (0 == csType.CompareNoCase("Thumbnail")) {

			}
			else if (0 == csType.CompareNoCase("ImgObj")) {

			}
			else if (0 == csType.CompareNoCase("PathObj")) {

			}
		}
	}
}


BOOL CAmindPDFDoc::Selection_OnKeyDown(iAmdEdt_PageView* pPageView, UINT nChar, UINT nRepCnt, UINT nFlags) {
	int nSel = m_arrSelObjs.GetSize();
	BOOL bRet = FALSE;
	for (int i = nSel - 1; i >= 0; i--) {
		iAmdEdt_HandlerParam* pObj = m_arrSelObjs.GetAt(i);
		if (pObj) {
			CStringA csType = pObj->GetSelectionType();
			iAmdEdt_SelectionHandler* pHanlder = theApp.GetSelectionHandlerByType(csType);
			if (pHanlder) {
				bRet |= pHanlder->Selection_KeyDown(this, pObj, nChar, nFlags);
				break;
			}
			
		}
	}
	return bRet;
}
BOOL CAmindPDFDoc::Selection_OnKeyUp(iAmdEdt_PageView* pPageView, UINT nChar, UINT nRepCnt, UINT nFlags)
{
	int nSel = m_arrSelObjs.GetSize();
	BOOL bRet = FALSE;
	for (int i = nSel - 1; i >= 0; i--) {
		iAmdEdt_HandlerParam* pObj = m_arrSelObjs.GetAt(i);
		if (pObj) {
			CStringA csType = pObj->GetSelectionType();
			iAmdEdt_SelectionHandler* pHanlder = theApp.GetSelectionHandlerByType(csType);
			if (pHanlder) {
				bRet |= pHanlder->Selection_KeyUp(this, pObj, nChar, nFlags);
				break;
			}
		}
	}
	return bRet;
}

