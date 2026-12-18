



#include "pch.h"
#include "framework.h"


#ifndef SHARED_HANDLERS
#include "AmindPDF.h"
#endif
#include "Amd_Language.h"
#include "FileMgr/FileDateMgr.h"
#include "AmindPDFDoc.h"
#include "annots/media_player_wnd.h"
#include "floatwnd/freetext_panes.h"	
#include "Email/Amd_emailutil.h"
#include "Email/Amd_sendmail.h"

#include "PasswordProtectionDlg.h"
#include "online/online.h"
#include "Amd_UndoImpl.h"

#include <propkey.h>
#include "dlgs_prompt.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif



IMPLEMENT_DYNCREATE(CAmindPDFDoc, CDocument)

BEGIN_MESSAGE_MAP(CAmindPDFDoc, CDocument)
END_MESSAGE_MAP()




CAmindPDFDoc::CAmindPDFDoc() noexcept
{
	
	m_pPDDoc = NULL;
	m_bModified = FALSE;
	m_bHasSignatures = FALSE;
	m_bSignatureNoticeShown = FALSE;
	m_bNeedReOpenAfterSave = FALSE;
	m_bSignedEditAllowed = FALSE;
	m_bInSignedEditWarning = FALSE;
	m_pCurCaptureObj = NULL;
	m_nModifyModules = MODIFY_MODULE_NONE;
	m_pFocusAnnot = NULL;
	m_bMemDoc = FALSE;
	m_pUndo = NULL;
	m_bOwner = FALSE;
	m_nOpenFlags = 0;
}

CAmindPDFDoc::~CAmindPDFDoc()
{
	if (m_pCurCaptureObj) {
		delete m_pCurCaptureObj;
	}

	if (m_pUndo) {
		delete m_pUndo;
	}

	
	int nSels = m_arrSelObjs.GetSize();
	for (int i = 0; i < nSels; i++) {
		iAmdEdt_HandlerParam* pParam =  m_arrSelObjs.GetAt(i);
		if (pParam) {
			pParam->Release();
		}
	}
	m_arrSelObjs.RemoveAll();

	if (m_pPDDoc) {
		m_pPDDoc->Close();
		PDSDK_ReleaseDocument(m_pPDDoc);
		m_pPDDoc = NULL;
	}
}

BOOL CAmindPDFDoc::OnNewDocument()
{
	m_bHasSignatures = FALSE;
	m_bSignatureNoticeShown = FALSE;
	m_bNeedReOpenAfterSave = FALSE;
	m_bSignedEditAllowed = FALSE;
	m_bInSignedEditWarning = FALSE;
	if (!CDocument::OnNewDocument())
		return FALSE;

	
	

	return TRUE;
}


int CAmindPDFDoc::GetStoreFontCount() {
	return m_arrStoreFont.GetSize();
}
IPDF_Font* CAmindPDFDoc::GetStoreFont(int iFont) {
	return m_arrStoreFont[iFont];
}
void CAmindPDFDoc::StoreFont(IPDF_Font* pFont)
{
	m_arrStoreFont.Add(pFont);
}



void CAmindPDFDoc::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{
		
	}
	else
	{
		
	}
}

#ifdef SHARED_HANDLERS


void CAmindPDFDoc::OnDrawThumbnail(CDC& dc, LPRECT lprcBounds)
{
	
	dc.FillSolidRect(lprcBounds, RGB(255, 255, 255));

	CString strText = _T("TODO: implement thumbnail drawing here");
	LOGFONT lf;

	CFont* pDefaultGUIFont = CFont::FromHandle((HFONT) GetStockObject(DEFAULT_GUI_FONT));
	pDefaultGUIFont->GetLogFont(&lf);
	lf.lfHeight = 36;

	CFont fontDraw;
	fontDraw.CreateFontIndirect(&lf);

	CFont* pOldFont = dc.SelectObject(&fontDraw);
	dc.DrawText(strText, lprcBounds, DT_CENTER | DT_WORDBREAK);
	dc.SelectObject(pOldFont);
}


void CAmindPDFDoc::InitializeSearchContent()
{
	CString strSearchContent;
	
	

	
	SetSearchContent(strSearchContent);
}

void CAmindPDFDoc::SetSearchContent(const CString& value)
{
	if (value.IsEmpty())
	{
		RemoveChunk(PKEY_Search_Contents.fmtid, PKEY_Search_Contents.pid);
	}
	else
	{
		CMFCFilterChunkValueImpl *pChunk = nullptr;
		ATLTRY(pChunk = new CMFCFilterChunkValueImpl);
		if (pChunk != nullptr)
		{
			pChunk->SetTextValue(PKEY_Search_Contents, value, CHUNK_TEXT);
			SetChunkValue(pChunk);
		}
	}
}

#endif 



#ifdef _DEBUG
void CAmindPDFDoc::AssertValid() const
{
	CDocument::AssertValid();
}

void CAmindPDFDoc::Dump(CDumpContext& dc) const
{
	CDocument::Dump(dc);
}
#endif 




BOOL CAmindPDFDoc::OnOpenDocument(LPCTSTR lpszPathName)
{
	m_bHasSignatures = FALSE;
	m_bSignatureNoticeShown = FALSE;
	m_bNeedReOpenAfterSave = FALSE;
	m_bSignedEditAllowed = FALSE;
	m_bInSignedEditWarning = FALSE;
	CString csPath = lpszPathName;
	int nPos = csPath.ReverseFind(L'\\');


















































































	if (!CDocument::OnOpenDocument(csPath))
		return FALSE;


	
	CAmdEdt_RecntFileListMgr mgr;
	mgr.AddRecord(csPath, FALSE);
	return TRUE;
}


BOOL CAmindPDFDoc::OnSaveDocument(LPCTSTR lpszPathName)
{
	
	return Save();
	
}




void CAmindPDFDoc::OnCloseDocument()
{
	
	CAmdMediaPlayerWnd::NotifyDocumentClosed(this);
	
	AmdMeasureBar_DocumentClosed(this);
	theApp.OnDocDidClose(this);
	
	
	
	theApp.SetCurTool(TNAME_HAND, TRUE);
	CDocument::OnCloseDocument();

}
static CString _DecodeURL(const CString& csURL)
{
	CString csStr;
	int iCount = csURL.GetLength();
	int i = 0;
	while (i < iCount)
	{
		if (csURL[i] != L'%')
		{
			csStr += csURL[i++];
			continue;
		}
		else
		{
			wchar_t ch1 = 0;
			wchar_t ch2 = 0;
			wchar_t ch = 0;
			if (i + 1 < iCount) ch1 = csURL[i + 1];
			if (i + 2 < iCount) ch2 = csURL[i + 2];
			if (ch1 >= L'a' && ch1 <= L'z') ch1 = ch1 - L'a' + L'A';
			if (ch2 >= L'a' && ch2 <= L'z') ch2 = ch2 - L'a' + L'A';
			if ((ch1 >= L'0' && ch1 <= L'9') || (ch1 >= L'A' && ch1 <= L'Z'))
			{
				ch = (ch1 >= L'0' && ch1 <= L'9') ? ch1 - L'0' : ch1 - L'A' + 10;
			}
			else
			{
				csStr += L'%';
				i++;
				continue;;
			}
			if ((ch2 >= L'0' && ch2 <= L'9') || (ch2 >= L'A' && ch2 <= L'Z'))
			{
				ch *= 16;
				ch += (ch2 >= L'0' && ch2 <= L'9') ? ch2 - L'0' : ch2 - L'A' + 10;
				csStr += ch;
				i += 3;
				continue;
			}
			else
			{
				csStr += ch;
				i += 2;
				continue;
			}
		}
	}
	return csStr;
}
CString CAmindPDFDoc::GetDefaultFileName()
{
	TCHAR csMyDoc[MAX_PATH];
	memset(csMyDoc, 0, sizeof(csMyDoc));
	HRESULT result = SHGetFolderPath(NULL, CSIDL_PERSONAL, NULL, 
		SHGFP_TYPE_CURRENT, csMyDoc);

	if (result != S_OK) {
		return L"";
	}

	CString csTitle = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_UNTITLED);
	CString csPath = csMyDoc;
	csPath += csTitle;
	csPath += L".pdf";

	int nFileNum = 1;
	CString csNewTitle = csTitle;
	BOOL bExist = TRUE;
	while (bExist){
		bExist = ::PathFileExists(csPath);
		if (bExist){
			
			csNewTitle.Format(L"%s%d.pdf", csTitle, nFileNum++);
			csPath = csMyDoc;
			csPath += csNewTitle;
			csPath += L".pdf";
		}
	}
	return csNewTitle;
}
void CAmindPDFDoc::SetPDFSource(IPDF_Document* pPDFDoc, LPCWSTR lpTitle)
{
	m_pPDDoc = pPDFDoc;
	this->SetTitle(lpTitle);


}
BOOL CAmindPDFDoc::OnOpenMemPDFDoc(IPDF_Document* pPDFDoc, LPCWSTR lpTitle, int nFlags)
{
	if (NULL == pPDFDoc) {
		return FALSE;
	}
	m_pPDDoc = pPDFDoc;
	this->SetTitle(lpTitle);
	m_bMemDoc = TRUE;
	m_bModified = TRUE;
	m_nOpenFlags = nFlags;
	return TRUE;
}

BOOL  CAmindPDFDoc::EmailPDFFile()
{
	CString csPath = GetPathName();
	if (csPath.IsEmpty()) {
		

		return FALSE;
	}
	CString csFileTitle = GetTitle();
	CString csFileName = csFileTitle + L".pdf";
	
	
	

	CString csName = _DecodeURL(csFileName);
	CPDE_SendEmail  sendMail;
	CPDE_SendEmail* emailUtil = &sendMail;

	BOOL bSuc = FALSE;
	EmailResult error = emailUtil->SendMail_UseConfig(
		L"", L"", L"",
		L"", L"", csPath, csName,
		AfxGetMainWnd()->GetSafeHwnd(), false, true, 0);

	if (error.errorCode() == EmailResult::NoError){
		bSuc = TRUE;
	}
	else if (error.errorCode() == EmailResult::UserCancelled){
		bSuc = TRUE;
	}

	return bSuc;
}