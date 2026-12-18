#include "pch.h"
#include <set>
#include <map>

#include "filelistWnd.h"
#include "filelistBtn.h"
#include "../AmindPDF.h"

#include "../RenameDlg.h"
#include "../FileMgr/FileDateMgr.h"
#include "maintoolpane_btns.h"
#include "../Amd_Language.h"
#include "../MainFrm.h"
#include "../ui_style.h"
#include "../SkinMgr/SkinMgr.h"
#include "../widgets/menu.h"
#include "../Plugin/plugin_ui.h"            
#include "../internalSDK/iAmdEdt_UiEntry.h" 
#include "../dlgs_prompt.h"
#include "../widgets/scrollbar.h"

static _FloatToolGroupBtn g_ToolGroup[] = {
	{ID_FILEITEM_BTN_STARRED, 0, 0, L"FileItemTools\\starred.pdf"},

	{ID_FILEITEM_BTN_MORE, 0, 0, L"FileItemTools\\fileitem_more.pdf"}
};



static IPDF_DIBitmap* _LoadBmps(const CString& csImg, int iPage, int width, int height)
{

	IPDF_Document* pDoc = PDSDK_NewDocument();
	int n = pDoc->Open(csImg);
	if (n != 0) {
		PDSDK_ReleaseDocument(pDoc);
		return NULL;
	}

	IPDF_Page* pPage = pDoc->GetPage(iPage);
	pPage->ParseContent();

	IPDF_Matrix* pCTM = PDSDK_NewMatrix();
	pPage->GetDisplayMatrix(pCTM, 0, 0, width, height, 0);
	IPDF_DIBitmap* pBmp = PDSDK_NewDIBitmap(DIB_ARGB, width, height);
	pBmp->Clear(COLOR_ARGB_MAKE(0, 255, 255, 255));
	IPDF_RenderContext* pRender = PDSDK_NewRenderContext();
	pRender->Create(pPage, pCTM);
	RENDER_OPTION opt;
	opt.m_BackColor = COLOR_ARGB_MAKE(0, 255, 255, 255);
	opt.m_ForeColor = COLOR_ARGB_MAKE(0, 0, 0, 0);
	opt.m_ColorMode = PDSDK_RENDER_COLOR_NORMAL;
	opt.m_Flags = PDSDK_RENDER_CLEARTYPE;
	pRender->Render(pBmp, pCTM, &opt);

	pCTM->Release();
	pRender->Release();
	pPage->Release();
	
	pDoc->Close();
	PDSDK_ReleaseDocument(pDoc);
	return pBmp;
}


static UINT _ListUploadFileThreadProc(LPVOID param)
{
	_UploadParam* pParam = (_UploadParam*)param;
	CAmdEdt_FileListWnd* pWnd = (CAmdEdt_FileListWnd*)pParam->pList;
	CAmdEdt_CloudFileMgr* pMgr = pWnd->GetCloudMgr();
	if (pMgr->UploadFile(pParam->csFile, pParam->csTitle, pParam->csKey, (iAmdEdt_Progress*)pWnd)) {
		pWnd->PostMessage(MSG_UPLOAD_FINISH);
	}
	else {
		pWnd->m_csErro = pMgr->m_csErro;
		pWnd->PostMessage(MSG_UPLOAD_FAIL);
	}


	return 0L;
}

CAmdEdt_FileListWnd::CAmdEdt_FileListWnd()
{
	m_uStatus = 0;
	m_pFileListGroup = NULL;
	
	m_pCurMouseOverItem = NULL;
	m_pCurSelItem = NULL;
	m_pLBtnDownItem = NULL;

	m_uMenuID = IDR_MENU_FILELISTITEM;
	m_nListMode = FILE_LIST_MODE_ITEM;
	
	m_pBmpNoFile = NULL;
	m_csNoFileTitle = L"";
	m_csNoFileTip = L"";
	
	m_bShowDate = TRUE;
	m_clrBg = RGB(255, 255, 255);

	
	m_pDbClickNotify = NULL;

	m_pProgDlg = NULL;
	m_bProgCanceled = FALSE;

	m_pUploadFileThread = NULL;
	m_pCloudFileMgr = new CAmdEdt_CloudFileMgr();
	m_bShowEmptyTip = TRUE;

	m_pBmpIconMoreBtn = NULL;

	m_pVScrollBar = NULL;
	m_nOffsetY = 0;

	m_nRadio = 0;
	m_nDeferredNext = 0;
	m_nDeferredTotal = 0;
	m_bDeferredPending = FALSE;
}
CAmdEdt_FileListWnd::~CAmdEdt_FileListWnd()
{
	delete m_pCloudFileMgr;
}



int CAmdEdt_FileListWnd::GetFileCount()
{
	if (m_pFileListGroup) {
		return m_pFileListGroup->GetBtnCount();
	}
	return 0;
}
CString CAmdEdt_FileListWnd::GetFile(int iFile)
{
	if (m_pFileListGroup) {
		CString cs;
		CAmdEdt_FileListItem* pItem = (CAmdEdt_FileListItem*)m_pFileListGroup->GetBtn(iFile);
		if (pItem) {
			return pItem->GetFile();
		}
	}
	return L"";
}

BEGIN_MESSAGE_MAP(CAmdEdt_FileListWnd, CWnd)
	ON_WM_PAINT()
	ON_WM_CREATE()
	ON_WM_DESTROY()
	ON_WM_PAINT()
	ON_WM_SIZE()
	ON_WM_SHOWWINDOW()
	ON_WM_LBUTTONUP()
	ON_WM_LBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONDBLCLK()
	ON_WM_RBUTTONDOWN()
	ON_WM_RBUTTONUP()
	ON_WM_ERASEBKGND()
	ON_WM_TIMER()
	ON_COMMAND(ID_FILEITEM_BTN_MOVEUP, OnToolMoveUp)
	ON_COMMAND(ID_FILEITEM_BTN_MOVEDOWN, OnToolMoveDown)
	ON_COMMAND(ID_FILEITEM_BTN_DELETE, OnToolRemove)
	ON_MESSAGE(WM_MOUSELEAVE, OnMouseLeave)
	ON_MESSAGE(WM_AMD_LOAD_MORE_FILES, OnLoadMoreFiles)
	ON_WM_VSCROLL()
	ON_WM_MOUSEWHEEL()
	
	ON_COMMAND(ID_FILEITEMMENU_OPEN, OnToolOpen)
	ON_UPDATE_COMMAND_UI(ID_FILEITEMMENU_OPEN, OnUpdateToolOpen)
	ON_COMMAND(ID_FILEITEMMENU_STAR, OnToolStar)
	ON_COMMAND(ID_FILEITEMMENU_UNSTAR, OnToolUnStar)

	ON_COMMAND(ID_FILEITEMMENU_UPLOADTODOCUMENTCLOUD, OnToolUpload)
	ON_COMMAND(ID_FILEITEMMENU_DELETEFROMCLOUD, OnToolDeleteFromCloud)
	ON_COMMAND(ID_FILEITEMMENU_OPENFILEDIRECTRY, OnToolOpenFolder)
	ON_COMMAND(ID_FILEITEMMENU_RENAME, OnToolRename)
	ON_COMMAND(ID_FILEITEMMENU_REMOVERECORD, OnToolRemove)
	ON_MESSAGE(MSG_UPLOAD_FINISH, OnMsgUploadCloudFileInfoFinish)
	ON_MESSAGE(MSG_UPLOAD_FAIL, OnMsgUploadFail)
END_MESSAGE_MAP()

LRESULT CAmdEdt_FileListWnd::OnMsgUploadCloudFileInfoFinish(WPARAM wParam, LPARAM lParam)
{
	if (m_pProgDlg) {
		m_pProgDlg->DestroyWindow();
		delete m_pProgDlg;
		m_pProgDlg = NULL;
	}
	
	

	this->Invalidate();
	return 0L;
}
LRESULT CAmdEdt_FileListWnd::OnMsgUploadFail(WPARAM wParam, LPARAM lParam)
{
	if (m_pProgDlg) {
		m_pProgDlg->DestroyWindow();
		delete m_pProgDlg;
		m_pProgDlg = NULL;
	}
	if (!m_bProgCanceled) {
		
		CString csTip = L"Upload Failed";
		if (!m_csErro.IsEmpty()) {
			csTip = m_csErro;
		}
		CString csTitle;
		CAmdEdt_PromptDlg dlg(csTitle, csTip, this);
		dlg.DoModal();

		CMainFrame* pFrm = NULL;
		CWnd* pParent = this->GetParent();
		if (pParent) {
			if (pParent->IsKindOf(RUNTIME_CLASS(CAmdEdt_HomePage))) {
				pParent->ShowWindow(SW_SHOW);
				pParent->BringWindowToTop();
				pParent->SetFocus();
			}
		}
	}

	return 0L;
}
void CAmdEdt_FileListWnd::SetRange(float min, float max)
{
	if (m_pProgDlg) {
		m_pProgDlg->SetRange(min, max);
	}
}
void CAmdEdt_FileListWnd::SetCurPos(float pos)
{
	
	if (m_pProgDlg) {
		if (!m_pProgDlg->IsWindowVisible()) {
			m_pProgDlg->ShowWindow(SW_SHOW);
		}
		m_pProgDlg->SetCurPos(pos);
	}
}

void CAmdEdt_FileListWnd::OnToolStar()
{
	if (m_pLBtnDownItem) {
		m_pLBtnDownItem->SetStarred(TRUE);
		CRect rcItem;
		m_pLBtnDownItem->GetRect(rcItem);
		this->InvalidateRect(rcItem);
		CString csFile = m_pLBtnDownItem->GetFile();
		CString csID = m_pLBtnDownItem->GetFileID();
		CString csDate = m_pLBtnDownItem->GetFileLastModifiedDate();
		CString csSize = m_pLBtnDownItem->GetFileSize();
		if (!csID.IsEmpty()) {
			m_pLBtnDownItem->GetText(csFile);
		}
		if (csID.IsEmpty() && csFile.IsEmpty()) {
			return;
		}
		CAmdEdt_StarFileMgr mgr;
		mgr.AddRecord(csFile, csID, csDate, csSize);
	}
}
void CAmdEdt_FileListWnd::OnToolUnStar()
{
	if (!m_pFileListGroup) {
		return;
	}
	if (m_pLBtnDownItem) {
		m_pLBtnDownItem->SetStarred(FALSE);
		CRect rcItem;
		m_pLBtnDownItem->GetRect(rcItem);
		this->InvalidateRect(rcItem);

		CString csFile = m_pLBtnDownItem->GetFile();
		CString csID = m_pLBtnDownItem->GetFileID();
		if (!csID.IsEmpty()) {
			m_pLBtnDownItem->GetText(csFile);
		}
		CAmdEdt_StarFileMgr mgr;
		mgr.DeleteRecord(csFile);
	}
}
void CAmdEdt_FileListWnd::OnToolOpen()
{
	if (!m_pFileListGroup) {
		return;
	}
	if (m_pLBtnDownItem) {
		CString csFile = m_pLBtnDownItem->GetFile();
		if (theApp.OpenDocumentFile(csFile) == NULL) {
			
		}
	}
}
void CAmdEdt_FileListWnd::OnUpdateToolOpen(CCmdUI* pCmdUI)
{

}
void CAmdEdt_FileListWnd::ShowProgDlg()
{
	if (m_pProgDlg) {
		m_pProgDlg->DestroyWindow();
		delete m_pProgDlg;
		m_pProgDlg = NULL;
	}
	m_bProgCanceled = FALSE;
	if (m_pLBtnDownItem) {
		m_pProgDlg = new CCloudProgressDlg(this);
		m_pProgDlg->Create(IDD_CLOUDFILE_PROGRESS, this);
		int l = 0, r = 0;
		m_pLBtnDownItem->GetProgPos(l, r);
		CRect rcProg;
		m_pProgDlg->GetWindowRect(&rcProg);
		ScreenToClient(&rcProg);
		CRect rcItem;
		m_pLBtnDownItem->GetRect(&rcItem);
		int top = rcItem.top + (rcItem.Height() - rcProg.Height()) / 2;
		rcProg = CRect(r - rcProg.Width(), top, r, top + rcProg.Height());

		m_pProgDlg->MoveWindow(rcProg);
		
		
	}
}
void CAmdEdt_FileListWnd::OnToolUpload()
{
	if (!m_pFileListGroup) {
		return;
	}
	
	if (m_pProgDlg) {
		m_pProgDlg->DestroyWindow();
		delete m_pProgDlg;
		m_pProgDlg = NULL;
	}
	m_bProgCanceled = FALSE;

	if (m_pLBtnDownItem) {
		CString csFile = m_pLBtnDownItem->GetFile();
		CString csTitle;
		int nPos = csFile.ReverseFind(L'\\');
		if (nPos > 0) {
			csTitle = csFile.Right(csFile.GetLength() - nPos - 1);
		}

		if (!theApp.IsLogin()) {
			theApp.DoLogin();
			if (!theApp.IsLogin()) {
				return;
			}
			CWnd* pParent = this->GetParent();
			if (pParent) {
				if (pParent->IsKindOf(RUNTIME_CLASS(CAmdEdt_HomePage))) {
					pParent->ShowWindow(SW_SHOW);
					pParent->BringWindowToTop();
					pParent->SetFocus();
				}
			}
		}

		ShowProgDlg();

		m_Param.pList = this;
		m_Param.csFile = csFile;
		m_Param.csTitle = csTitle;
		m_pUploadFileThread = ::AfxBeginThread(_ListUploadFileThreadProc, &m_Param);
	}
}
void CAmdEdt_FileListWnd::OnToolDeleteFromCloud()
{
	if (!m_pLBtnDownItem)
		return;
	const CString csFile = m_pLBtnDownItem->GetFile();

	
	CAmdEdt_CloudFileMgr mgr;
	CString csID;
	for (int i = 0; i < mgr.CountRecord(); ++i) {
		CString csLocal, csSrv;
		mgr.GetRecord(i, csLocal, csSrv);
		if (0 == csLocal.Compare(csFile)) {
			csID = csSrv;
			break;
		}
	}
	if (csID.IsEmpty())
		return;   

	CString csTitle = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_CLOUD_DELETE_TITLE);
	CString csMsg = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_CLOUD_DELETE_CONFIRM);
	CAmdEdt_PromptDlg dlg(csTitle, csMsg, this);
	if (dlg.DoModal() != IDOK)
		return;

	if (mgr.DeleteFile(csID)) {
		m_pLBtnDownItem->SetCloud(FALSE);
		CRect rc;
		m_pLBtnDownItem->GetRect(rc);
		InvalidateRect(rc);
	}
	else {
		AfxMessageBox(mgr.m_csErro.IsEmpty() ? csTitle : mgr.m_csErro);
	}
}

void CAmdEdt_FileListWnd::OnToolOpenFolder()
{
	if (!m_pFileListGroup) {
		return;
	}
	if (m_pLBtnDownItem) {
		CString csFile = m_pLBtnDownItem->GetFile();
		CString csParam(L"/select,");
		csParam += csFile;
		ShellExecute(0, L"open", L"Explorer.exe", csParam, 0, SW_SHOW);
	}

	CWnd* pParent = this->GetParent();
	if (pParent) {
		if (pParent->IsKindOf(RUNTIME_CLASS(CAmdEdt_HomePage))) {
			pParent->ShowWindow(SW_SHOW);
			pParent->BringWindowToTop();
			pParent->SetFocus();
		}
	}
}
void CAmdEdt_FileListWnd::OnToolRename()
{
	if (!m_pFileListGroup) {
		return;
	}
	if (m_pLBtnDownItem) {
		CString csFile = m_pLBtnDownItem->GetFile();
		CString csTitle;
		m_pLBtnDownItem->GetText(csTitle);
		int nPos = csTitle.ReverseFind(L'.');
		if (nPos > 0) {
			csTitle = csTitle.Left(nPos);
			CRenameDlg dlg;
			dlg.SetNewName(csTitle);
			if (IDOK == dlg.DoModal()) {
				CString csNew = dlg.GetNewName();
				if (!csNew.IsEmpty()) {
					nPos = csFile.ReverseFind(L'\\');
					CString csFolder = csFile.Left(nPos + 1);
					csFolder += csNew;
					csFolder += L".pdf";
					CFile::Rename(csFile, csFolder);

					
					m_pLBtnDownItem->SetText(csNew + L".pdf");
					m_pLBtnDownItem->SetFile(csFolder);
					CRect rcItem;
					m_pLBtnDownItem->GetRect(rcItem);
					this->InvalidateRect(rcItem);

					
					CAmdEdt_RecntFileListMgr mgr;
					mgr.ResetRecord(csFile, csFolder);
				}
			}
			CWnd* pParent = this->GetParent();
			if (pParent) {
				if (pParent->IsKindOf(RUNTIME_CLASS(CAmdEdt_HomePage))) {
					pParent->ShowWindow(SW_SHOW);
					pParent->BringWindowToTop();
					pParent->SetFocus();
				}
			}
		}

	}
}
void CAmdEdt_FileListWnd::OnToolRemove()
{
	if (!m_pFileListGroup) {
		return;
	}
	if (m_pLBtnDownItem) {
		CString csFile = m_pLBtnDownItem->GetFile();
		m_pFileListGroup->DeleteItem(m_pLBtnDownItem);

		CRect rcClient;
		GetClientRect(&rcClient);
		
		
		m_pFileListGroup->SetRect(rcClient, 0);
		m_pFileListGroup->LayoutBtns();
		SetScroll();

		CAmdEdt_RecntFileListMgr mgr;
		mgr.DeleteRecord(csFile);

		CAmdEdt_StarFileMgr mgr2;
		mgr2.DeleteRecord(csFile);
		
		m_pCurMouseOverItem = NULL;
		m_pLBtnDownItem = NULL;
		this->Invalidate();

		CWnd* pParent = this->GetParent();
		if (pParent) {
			if (pParent->IsKindOf(RUNTIME_CLASS(CAmdEdt_HomePage))) {
				pParent->ShowWindow(SW_SHOW);
				pParent->BringWindowToTop();
				pParent->SetFocus();
			}
		}
	}
}

void CAmdEdt_FileListWnd::OnToolMoveUp()
{
	if (!m_pFileListGroup) {
		return;
	}
	if (m_pLBtnDownItem) {
		m_pFileListGroup->MoveUp(m_pLBtnDownItem);
		m_pLBtnDownItem = NULL;
		this->Invalidate();
	}
}
void CAmdEdt_FileListWnd::OnToolMoveDown()
{
	if (!m_pFileListGroup) {
		return;
	}
	if (m_pLBtnDownItem) {
		m_pFileListGroup->MoveDown(m_pLBtnDownItem);
		m_pLBtnDownItem = NULL;
		this->Invalidate();
	}
}















BOOL CAmdEdt_FileListWnd::PreTranslateMessage(MSG* pMsg)
{




	
	return CWnd::PreTranslateMessage(pMsg);
}
BOOL CAmdEdt_FileListWnd::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;
}
void CAmdEdt_FileListWnd::OnPaint()
{
	CPaintDC dc(this);
	CRect rcClient;
	this->GetClientRect(rcClient);
	CSkinMgr* pSkinMgr = CSkinMgr::Get();

	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(&dc, rcClient.Width(), rcClient.Height());
	CBitmap* pOldBmp = memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);
	
	
	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	g.SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAlias);
	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	pWinDC->Attach(memDC.GetSafeHdc());

	CSkinMgr::FilleRect(g, rcClient, pSkinMgr->m_clrHomgFileListBg); 
	if (m_pFileListGroup && m_pFileListGroup->GetBtnCount()>0) {
	
		m_pFileListGroup->DrawBtns(g, &memDC, pWinDC);
	
	}
	else {
		if (NULL == m_pBmpNoFile) {
			
			m_pBmpNoFile = CSkinMgr::LoadPDFPage(IDR_PDF_NO_RECNTFILES, 0, 200, 200);
		}
		if (m_pBmpNoFile && m_bShowEmptyTip) {
			CRect rcIcon = rcClient;
			
			int mid_x = rcIcon.left + rcIcon.Width() / 2;
			int mid_y = rcIcon.top + rcIcon.Height() / 4;
			int y = mid_y - m_pBmpNoFile->GetHeight() / 2;
			
			pWinDC->SetDIBits(m_pBmpNoFile, mid_x - m_pBmpNoFile->GetWidth() / 2, y);
			
			if (m_csNoFileTitle.IsEmpty()) {
				m_csNoFileTitle = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_FILELIST_NORECNTFILE_TITLE);
			}
			
			if (m_csNoFileTip.IsEmpty()) {
				m_csNoFileTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_FILELIST_NORECNTFILE_TITLE);
			}
			
			{
				int w, h;
				CSkinMgr::MeasureText(g, m_csNoFileTitle, pSkinMgr->m_csFontMain, 14 * 0.75f, FontStyleBold, w, h);
				RectF rf;
				rf.X = rcClient.left; rf.Width = rcClient.Width();
				rf.Y = y + m_pBmpNoFile->GetHeight() + 20.f; rf.Height = h;
				CSkinMgr::DrawText(g, m_csNoFileTitle, rf, TRUE, FALSE, TRUE, pSkinMgr->m_clrText91,
					pSkinMgr->m_csFontMain, 14 * 0.75f, FontStyleBold);
				y = rf.Y + h;
			}
			{
				int w, h;
				CSkinMgr::MeasureText(g, m_csNoFileTip, pSkinMgr->m_csFontMain, 12 * 0.75f, FontStyleRegular, w, h);
				RectF rf;
				rf.X = rcClient.left; rf.Width = rcClient.Width();
				rf.Y = y + 20.f; rf.Height = h;
				CSkinMgr::DrawText(g, m_csNoFileTip, rf, TRUE, FALSE, TRUE, pSkinMgr->m_clrText91,
					pSkinMgr->m_csFontMain, 12 * 0.75f, FontStyleRegular);
			}
			
		
		
		}
	}
	if (m_pVScrollBar) {
		m_pVScrollBar->Draw(&memDC);
	}
	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);

	pWinDC->Release();
	if (pOldBmp) {
		memDC.SelectObject(pOldBmp);
	}
	memBmp.DeleteObject();
	memDC.DeleteDC();
}


void CAmdEdt_FileListWnd::LoadFileList(BOOL bReload)
{
	if (bReload) {
		if (m_pFileListGroup) {
			delete m_pFileListGroup;
			m_pFileListGroup = NULL;
		}
		m_pCurMouseOverItem = NULL;
		m_pCurSelItem = NULL;
		m_pLBtnDownItem = NULL;
	}
	
	
	m_nDeferredNext = 0;
	m_nDeferredTotal = 0;
	m_bDeferredPending = FALSE;
	
	BOOL bIconMode = m_nListMode == FILE_LIST_MODE_ICON;

	CAmdEdt_RecntFileListMgr mgr;
	int nFiles = mgr.CountRecord();
	if (nFiles == 0) {
		CRecentFileList* pFileList = theApp.GetRecentFileList();
		nFiles = pFileList->GetSize();
		for (int i = 0; i < nFiles; i++) {
			CString & csFile = (*pFileList)[i];
			if (!csFile.IsEmpty()) {
				if (!PathFileExists(csFile)) {
					continue;
				}
				BOOL bStick = FALSE;
				mgr.AddRecord(csFile, bStick);
			}
		}
	}
	nFiles = mgr.CountRecord();
	if (0 == nFiles) {
		return;
	}


	









	
	m_setStarredFiles.clear();
	m_setStarredCloudIDs.clear();
	m_mapCloudIDByFile.clear();
	{
		CAmdEdt_StarFileMgr sm;
		int n = sm.CountStarredFiles();
		for (int i = 0; i < n; i++) {
			CString f, id, d, s;
			sm.GetRecord(i, f, id, d, s);
			if (!f.IsEmpty()) m_setStarredFiles.insert(f);
			if (!id.IsEmpty()) m_setStarredCloudIDs.insert(id);
		}
	}
	{
		CAmdEdt_CloudFileMgr cm;
		int n = cm.CountRecord();
		for (int i = 0; i < n; i++) {
			CString f, id;
			cm.GetRecord(i, f, id);
			if (!f.IsEmpty()) m_mapCloudIDByFile[f] = id;
		}
	}

	m_pFileListGroup = new CAmdEdt_FileListGroup(this, FALSE);
	m_pFileListGroup->SetListMode(m_nListMode, FALSE);
	m_pFileListGroup->SetBtnSize(200, 300);

	
	
	m_nDeferredTotal = nFiles;
	const int nSync = (nFiles < (int)kSyncItems) ? nFiles : (int)kSyncItems;
	AddRecentItems(0, nSync);
	m_nDeferredNext = nSync;
	m_bDeferredPending = (m_nDeferredNext < m_nDeferredTotal);

	m_pFileListGroup->SetBtnSpace(bIconMode ? 20 : 1);

	CRect rcClient;
	GetClientRect(&rcClient);


	m_pFileListGroup->SetRect(rcClient, 0);
	m_pFileListGroup->LayoutBtns();
	SetScroll();

	if (m_bDeferredPending) {
		PostMessage(WM_AMD_LOAD_MORE_FILES);
	}
}




void CAmdEdt_FileListWnd::AddRecentItems(int nFrom, int nTo)
{
	if (m_pFileListGroup == NULL || nFrom < 0 || nTo <= nFrom) {
		return;
	}
	const BOOL bIconMode = (m_nListMode == FILE_LIST_MODE_ICON);
	CAmdEdt_RecntFileListMgr mgr;

	for (int i = nFrom; i < nTo; i++) {
		CString csFile; BOOL bStick = FALSE;
		mgr.GetRecord(i, csFile, bStick);
		if (csFile.IsEmpty()) {
			continue;
		}
		if (!PathFileExists(csFile)) {
			continue;
		}
		CAmdEdt_FileListItem* pBtn = bIconMode ? new CAmdEdt_FileListIcon : new CAmdEdt_FileListItem;
		pBtn->SetMenuID(m_uMenuID);
		pBtn->SetSimpleMode(FALSE);
		if (bIconMode) {
			if (NULL == m_pBmpIconMoreBtn) {
				int w = CSkinMgr::Get()->m_nListThumbModeMoreBtnWidth;
				m_pBmpIconMoreBtn = CSkinMgr::Get()->LoadPDFPage(IDR_PDF_HOMEICON, ICON_HOME_FL_MORE-1, w, w);
			}
			((CAmdEdt_FileListIcon*)pBtn)->SetThumbModeMoreBtnIcon(m_pBmpIconMoreBtn);
		}

		pBtn->CreateButton(csFile, csFile, CRect(0, 0, 0, 0), this, this, L"", i);
		m_pFileListGroup->AddBtn(pBtn, i);

		if (m_setStarredFiles.find(csFile) != m_setStarredFiles.end()) {
			pBtn->SetStarred(TRUE);
		}

		std::map<CString, CString>::const_iterator itCloud = m_mapCloudIDByFile.find(csFile);
		if (itCloud != m_mapCloudIDByFile.end()) {
			
			
			pBtn->SetCloud(TRUE);
			if (!pBtn->IsStarred() && !itCloud->second.IsEmpty() &&
			    m_setStarredCloudIDs.find(itCloud->second) != m_setStarredCloudIDs.end()) {
				pBtn->SetStarred(TRUE);
			}
		}
	}
}

LRESULT CAmdEdt_FileListWnd::OnLoadMoreFiles(WPARAM , LPARAM )
{
	if (m_pFileListGroup == NULL || m_nDeferredNext >= m_nDeferredTotal) {
		m_bDeferredPending = FALSE;
		return 0;
	}
	const int nTo = (m_nDeferredNext + (int)kChunkItems < m_nDeferredTotal)
	                ? (m_nDeferredNext + (int)kChunkItems) : m_nDeferredTotal;
	AddRecentItems(m_nDeferredNext, nTo);
	m_nDeferredNext = nTo;

	CRect rcClient;
	GetClientRect(&rcClient);
	m_pFileListGroup->SetRect(rcClient, 0);
	m_pFileListGroup->LayoutBtns();
	SetScroll();

	m_bDeferredPending = (m_nDeferredNext < m_nDeferredTotal);
	if (m_bDeferredPending) {
		PostMessage(WM_AMD_LOAD_MORE_FILES);
	}
	else {
	}
	return 0;
}

void CAmdEdt_FileListWnd::AddFile(const CString& csFile)
{
	




































































}
void CAmdEdt_FileListWnd::OnBtnRefresh()
{
	LoadFileList(TRUE);

	CRect rcClient;
	GetClientRect(&rcClient);
	if (m_pFileListGroup) {
		m_pFileListGroup->SetRect(rcClient, 0);
		m_pFileListGroup->LayoutBtns();
		SetScroll();
	}
	
}
void CAmdEdt_FileListWnd::OnBtnListMode()
{
	if (m_nListMode == FILE_LIST_MODE_ITEM) {
		return;
	}
	m_nListMode = FILE_LIST_MODE_ITEM;
	if (m_pFileListGroup) {
		m_pFileListGroup->SetListMode(m_nListMode, FALSE);
		LoadFileList(TRUE);
	
		CRect rcClient;
		GetClientRect(&rcClient);
		m_pFileListGroup->SetRect(rcClient, 0);
		m_pFileListGroup->LayoutBtns();
		SetScroll();
		this->Invalidate();
	}
}
void CAmdEdt_FileListWnd::OnBtnIconMode()
{
	if (m_nListMode == FILE_LIST_MODE_ICON) {
		return;
	}
	m_nListMode = FILE_LIST_MODE_ICON;
	if (m_pFileListGroup) {
		m_pFileListGroup->SetListMode(m_nListMode, FALSE);
		LoadFileList(TRUE);
	
		CRect rcClient;
		GetClientRect(&rcClient);
		m_pFileListGroup->SetRect(rcClient, 0);
		m_pFileListGroup->LayoutBtns();
		SetScroll();
		this->Invalidate();
	}
}
void CAmdEdt_FileListWnd::OnBtnClear()
{
	if (m_pFileListGroup) {
		delete m_pFileListGroup;
		m_pFileListGroup = NULL;
		this->Invalidate();
		m_pLBtnDownItem = NULL;
		m_pCurMouseOverItem = NULL;
		m_pCurSelItem = NULL;

	}
	CAmdEdt_RecntFileListMgr mgr;
	mgr.ClearAll();

	
	CRecentFileList* pList = theApp.GetRecentFileList();
	if (pList) {
		int nFiles = pList->GetSize();
		for (int i = nFiles - 1; i >= 0; i--) {
			pList->Remove(i);
		}

	}
	SetScroll();
	Invalidate();
}
int CAmdEdt_FileListWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;
	LoadFileList(TRUE);
	
	m_uMenuID = IDR_MENU_FILELISTITEM;

	










	SetScroll();


	return 0;

}

void CAmdEdt_FileListWnd::OnShowWindow(BOOL bShow, UINT nStatus)
{
	if (m_pFileListGroup && bShow) {
		CAmdEdt_StarFileMgr mgr;
		CAmdEdt_CloudFileMgr mgr2;
		int nItems = m_pFileListGroup->GetBtnCount();
		for (int i = 0; i < nItems; i++) {
			CAmdEdt_FileListItem* pItem = (CAmdEdt_FileListItem*)m_pFileListGroup->GetBtn(i);
			if (pItem) {
				CString csFile = pItem->GetFile();
				BOOL b = mgr.IsStarred(csFile);
				pItem->SetStarred(b);

				b = mgr2.IsCloudFile(csFile);
				pItem->SetCloud(b);
				if (b) {
					int nFiles = mgr.CountStarredFiles();
					for (int j = 0; j < nFiles; j++) {
						CString cs; CString csID, csDate, csSize;
						mgr.GetRecord(j, cs, csID, csDate, csSize);
						CString csLocal = mgr2.GetFileByID(csID);
						if (0 == csLocal.Compare(csFile)){
							pItem->SetStarred(mgr.IsStarredCloudFile(csID));
							break;
						}
					}
				}
			}
		}
	}
	
}
void CAmdEdt_FileListWnd::SetScroll()
{
	if (!m_pFileListGroup || 0 == m_pFileListGroup->GetBtnCount()) {
		if (m_pVScrollBar) {
			delete m_pVScrollBar;
			m_pVScrollBar = NULL;
		}
		return;
	}
	
	
	CRect rcGroup = m_pFileListGroup->GetRect();
	int nMaxHeight = rcGroup.Height();

	CRect rcClient;
	GetClientRect(&rcClient);
	if (rcClient.Height() >= nMaxHeight)
	{
		if (m_pVScrollBar) {
			delete m_pVScrollBar;
			m_pVScrollBar = NULL;
		}

	}
	else
	{

		CRect rcScroll;
		if (!m_pVScrollBar) {
			m_pVScrollBar = new CAmdEdt_ScrollBar(this, SB_VERT);

		}
		int nScrollBarH = 8;
		rcScroll = rcClient;
		rcScroll.right = rcScroll.right;
		rcScroll.left = rcScroll.right - nScrollBarH;
		m_pVScrollBar->SetRect(rcScroll);
		m_pVScrollBar->SetScrollInfo(0, nMaxHeight + 8, rcScroll.Height() + 1);

		m_nOffsetY = min(m_nOffsetY, nMaxHeight + 8 - m_rcItems.Height());
		m_nOffsetY = max(0, m_nOffsetY); 

		m_pVScrollBar->SetScrollPos(m_nOffsetY);
		m_pFileListGroup->Offset(0, -m_nOffsetY);

		InvalidateRect(&rcScroll);
	}

}
void CAmdEdt_FileListWnd::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);
	if (cx == 0 || cy == 0)
		return;

	CRect rcClient;
	this->GetClientRect(rcClient);
	if (m_nRadio > 0) {
		if (m_Rgn.GetSafeHandle()) {
			m_Rgn.DeleteObject();
		}
		m_Rgn.CreateRoundRectRgn(rcClient.left, rcClient.top, rcClient.right, rcClient.bottom, m_nRadio, m_nRadio);
		SetWindowRgn(m_Rgn, FALSE);
	}

	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	
	m_rcItems = rcClient;

	if (m_pFileListGroup) {
		m_pFileListGroup->SetRect(m_rcItems, 0);
		m_pFileListGroup->SetItemHeight(pSkinMgr->m_nListItemHeight);
		m_pFileListGroup->LayoutBtns();
		SetScroll();
		
		










	}
	

}
CAmdEdt_FileListItem* CAmdEdt_FileListWnd::HitTestBtns(const CPoint& point)
{
	if (m_pFileListGroup) {
		CAmdEdt_FileListItem* pBtn = (CAmdEdt_FileListItem*)m_pFileListGroup->GetBtn(point);
		if (pBtn) {
			return pBtn;
		}
	}
	
	return NULL;
}
void CAmdEdt_FileListWnd::OnLButtonDown(UINT nFlags, CPoint point)
{
	if (!m_pFileListGroup) {
		return;
	}
	if (m_pVScrollBar && m_pVScrollBar->OnLBtnDown(point)) {
		return;
	}
	if (m_pLBtnDownItem) {
		m_pLBtnDownItem->SetCheck(FALSE);
		m_pLBtnDownItem->Invalidate();
	}
	
	CAmdEdt_FileListItem* pBtn = HitTestBtns(point);
	m_pLBtnDownItem = pBtn;
	if (pBtn) {
		
		return;
	}
	
	CWnd::OnLButtonDown(nFlags, point);
}
void CAmdEdt_FileListWnd::ShowItemMemu(const CPoint& point)
{
	CAmdEdt_FileListItem* pBtn = HitTestBtns(point);
	if (pBtn) {
		if (m_pLBtnDownItem == pBtn) {
			pBtn->SetCheck(TRUE);
			m_pCurSelItem = pBtn;

		}
		else {
			m_pLBtnDownItem = NULL;
		}
		if (pBtn->IsPtInMoreBtn(point)) {
			UINT uMenuID = m_uMenuID;
			CAmdEdt_Menu m(this, uMenuID);
			m.SetMinWidth(200);
			
			m.SetItemHeight(CSkinMgr::Get()->m_nMenuItemHeight);
			m.SetBgClr(CSkinMgr::Get()->m_clrWhiter);
			m.UseIcon(TRUE);

			CMainFrame* pFrm = NULL;
			CWnd* pParent = this->GetParent();
			if (pParent) {
				if (pParent->IsKindOf(RUNTIME_CLASS(CAmdEdt_HomePage))) {
					pFrm = (CMainFrame*)pParent->GetParent();
					if (pFrm) {
						pFrm->SetMDIActive(FALSE);
					}
				}
			}

			CTypedPtrArray<CPtrArray, IPDF_DIBitmap*> ls;
			CSkinMgr::Get()->LoadHomePageItemMenuIcons(ls);
			UINT arrIDs[] = { ID_FILEITEMMENU_OPEN,ID_FILEITEMMENU_STICK,ID_FILEITEMMENU_UPLOADTODOCUMENTCLOUD,
			ID_FILEITEMMENU_OPENFILEDIRECTRY,ID_FILEITEMMENU_RENAME,ID_FILEITEMMENU_REMOVERECORD };
			UINT arrBmps[] = { ICON_HOMEPAGE_FILEITEM_MENU_OPEN,ICON_HOMEPAGE_FILEITEM_MENU_STICK,
				ICON_HOMEPAGE_FILEITEM_MENU_CLOUD,ICON_HOMEPAGE_FILEITEM_MENU_FOLDER,
				ICON_HOMEPAGE_FILEITEM_MENU_RENAME,ICON_HOMEPAGE_FILEITEM_MENU_REMOVE };
			for (int i = 0; i < sizeof(arrIDs) / sizeof(UINT); i++) {
				IPDF_DIBitmap* p = ls[i];
				m.SetItemIcon(arrIDs[i], p, TRUE);
			}
			
			m.DeleteMenu(ID_FILEITEMMENU_STAR);
			m.DeleteMenu(ID_FILEITEMMENU_UNSTAR);
			m.DeleteMenu(ID_FILEITEMMENU_STICK);
			{
				CAmdEdt_CloudFileMgr mgrCloud;
				CString csCloudFile = pBtn->GetFile();
				if (!mgrCloud.IsCloudFile(csCloudFile))
					m.DeleteMenu(ID_FILEITEMMENU_DELETEFROMCLOUD);
			}

			
			
			amdui::AppendPluginMenuItems(m, AMDUI_CTX_FILELIST);

			CPoint pt = point;
			ClientToScreen(&pt);
			UINT uCmd = m.TrackPopupMenu(TPM_CENTERALIGN | TPM_TOPALIGN | TPM_RETURNCMD,
				pt.x, pt.y, this);

			if (pParent) {
				if (pParent->IsKindOf(RUNTIME_CLASS(CAmdEdt_HomePage))) {
					pParent->ShowWindow(SW_SHOW);
					pParent->BringWindowToTop();
					pParent->SetFocus();
				}

				if (pFrm) {
					pFrm->SetMDIActive(TRUE);
				}
			}

			if (uCmd > 0 && !amdui::InvokeMenuById(uCmd)) {
				this->SendMessage(WM_COMMAND, uCmd);
			}
			
			
		}
		else if (pBtn->IsPtInStarBtn(point)) {
			pBtn->SetStarred(!pBtn->IsStarred());
			CRect rc;
			pBtn->GetRect(rc);
			InvalidateRect(rc);
			CAmdEdt_StarFileMgr mgr;
			if (pBtn->IsStarred()) {
				mgr.AddRecord(pBtn->GetFile(), pBtn->GetFileID(), pBtn->GetFileLastModifiedDate(), pBtn->GetFileSize());
			}
			else {
				mgr.DeleteRecord(pBtn->GetFile());
			}
		}
	}
}
void CAmdEdt_FileListWnd::OnLButtonUp(UINT nFlags, CPoint point)
{
	if (!m_pFileListGroup) {
		return;
	}
	if (m_pVScrollBar && m_pVScrollBar->OnLBtnUp(point)) {
		return;
	}
	ShowItemMemu(point);
	CWnd::OnLButtonUp(nFlags, point);
}
void CAmdEdt_FileListWnd::OnMouseMove(UINT nFlags, CPoint point)
{
	CWnd::OnMouseMove(nFlags, point);

	::SetCursor(::LoadCursor(NULL, IDC_ARROW));
	if (0 == (CBS_TRACKING & m_uStatus))
	{
		TRACKMOUSEEVENT tme;
		tme.cbSize = sizeof(tme);
		tme.hwndTrack = m_hWnd;
		tme.dwFlags = TME_LEAVE | TME_HOVER;
		tme.dwHoverTime = 1;
		if (_TrackMouseEvent(&tme))
		{
			m_uStatus |= CBS_TRACKING;
		}
		else
		{
			m_uStatus &= (~CBS_TRACKING);
		}
	}
	if (!m_pFileListGroup) {
		return;
	}
	if (m_pVScrollBar && m_pVScrollBar->OnMouseMove(nFlags, point)) {
		return;
	}
	CAmdEdt_FileListItem* pBtn = HitTestBtns(point);
	if (pBtn != m_pCurMouseOverItem) {
		if (m_pCurMouseOverItem) {
			m_pCurMouseOverItem->MouseLeave();
			m_pCurMouseOverItem = NULL;
		}
		if (pBtn) {
			m_pCurMouseOverItem = pBtn;
			m_pCurMouseOverItem->MouseHover();
		}
		Invalidate();
	}
	else {
		
	}
	if (m_pCurMouseOverItem) {
		CRect rcItem;
		m_pCurMouseOverItem->GetRect(rcItem);
		BOOL bOld = m_pCurMouseOverItem->IsMoreBtnHov();
		m_pCurMouseOverItem->SetMoreBtnHov(m_pCurMouseOverItem->IsPtInMoreBtn(point));
		if (bOld != m_pCurMouseOverItem->IsMoreBtnHov()) {
			InvalidateRect(rcItem);
		}
		bOld = m_pCurMouseOverItem->IsStarBtnHov();
		m_pCurMouseOverItem->SetStarBtnHov(m_pCurMouseOverItem->IsPtInStarBtn(point));
		if (bOld != m_pCurMouseOverItem->IsStarBtnHov()) {
			InvalidateRect(rcItem);
		}
	}
	
}

void CAmdEdt_FileListWnd::OnLButtonDblClk(UINT nFlags, CPoint point)
{
	if (!m_pFileListGroup) {
		return;
	}
	CMainFrame* pFrm = NULL;
	CWnd* pParent = this->GetParent();
	if (pParent) {
		if (pParent->IsKindOf(RUNTIME_CLASS(CAmdEdt_HomePage))) {
			pFrm = (CMainFrame*)(pParent->GetParent());
		}
	}
	CAmdEdt_FileListItem* pItem = HitTestBtns(point);
	if (pItem && pItem == m_pCurMouseOverItem) {
		
		if (m_pDbClickNotify) {
			m_pDbClickNotify->OnDbClick(pItem);
		}
		else {
			CString csFile = pItem->GetFile();
			if (pFrm) {
				pFrm->ShowHomePage(FALSE);
			
			}
			if (theApp.OpenDocumentFile(csFile) == NULL) {
				
			}
		}
		
	}
	CWnd::OnLButtonDblClk(nFlags, point);
}

void CAmdEdt_FileListWnd::OnRButtonDown(UINT nFlags, CPoint point)
{
	CWnd::OnRButtonDown(nFlags, point);
}
void CAmdEdt_FileListWnd::OnRButtonUp(UINT nFlags, CPoint point)
{
	CWnd::OnRButtonUp(nFlags, point);
}
LRESULT CAmdEdt_FileListWnd::OnMouseLeave(WPARAM wParam, LPARAM lParam)
{
	m_uStatus &= (~CBS_OVER);
	m_uStatus &= (~CBS_TRACKING);
	if (!m_pFileListGroup) {
		return 1L;
	}
	if (m_pCurMouseOverItem) {
		m_pCurMouseOverItem->MouseLeave();
		m_pCurMouseOverItem = NULL;
	}
	return 0;
}
void CAmdEdt_FileListWnd::OnDestroy()
{
	CWnd::OnDestroy();
	if (m_pFileListGroup) {
		delete m_pFileListGroup;
		m_pFileListGroup = NULL;
	}
	if (m_pBmpNoFile) {
		m_pBmpNoFile->Release();
		m_pBmpNoFile = NULL;
	}
	if (m_pBmpIconMoreBtn) {
		m_pBmpIconMoreBtn->Release();
		m_pBmpIconMoreBtn = NULL;
	}
	if (m_pVScrollBar) {
		delete m_pVScrollBar;
		m_pVScrollBar = NULL;
	}
	if (m_Rgn.GetSafeHandle()) {
		m_Rgn.DeleteObject();
	}
}

BOOL CAmdEdt_FileListWnd::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{
	CRect rcClient;
	GetClientRect(&rcClient);

	if (m_pFileListGroup) {
		float xScale = 1; float yScale = 1;
	

		int nItems = m_pFileListGroup->GetBtnCount();
		if (nItems > 0) {
			CRect rcGroup = m_pFileListGroup->GetRect();
			if (rcGroup.top >= m_rcItems.top
				&& rcGroup.bottom <= m_rcItems.bottom) {
				return TRUE;
			}
			CAmdEdt_MainToolBtn*pTail = (CAmdEdt_MainToolBtn*)m_pFileListGroup->GetBtn(nItems-1);
			CRect rcTail;
			pTail->GetRect(rcTail);
			int nDel = rcTail.Height() + 8.f*xScale+0.5f;
			




























			int nOldY = m_nOffsetY;
			
			if (m_pVScrollBar) {
				CRect rcGroup = m_pFileListGroup->GetRect();
				int nMaxHeight = rcGroup.Height();

				int nOldY = m_nOffsetY;
				m_nOffsetY -= zDelta / 5;  
				m_nOffsetY = min(m_nOffsetY, nMaxHeight + 8 - m_rcItems.Height());
				m_nOffsetY = max(0, m_nOffsetY); 
				m_pVScrollBar->SetScrollPos(m_nOffsetY);
				int nOffset = nOldY - m_nOffsetY;

				m_pFileListGroup->Offset(0, nOffset);
				Invalidate();
			}
		}

	}
	
	return CWnd::OnMouseWheel(nFlags, zDelta, pt);
}
void CAmdEdt_FileListWnd::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	CWnd::OnHScroll(nSBCode, nPos, pScrollBar);
}
void CAmdEdt_FileListWnd::OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	float xScale = 0; float yScale = 0;
	theApp.GetCurDPIScale(xScale, yScale);






	CRect rcGroup = m_pFileListGroup->GetRect();
	int nMaxHeight = rcGroup.Height();
	int nItemHeight = 48.f*xScale + 0.5f;
	if (m_pFileListGroup) {
		CAmdEdt_MainToolBtn*pBtn = (CAmdEdt_MainToolBtn*)m_pFileListGroup->GetBtn(0);
		CRect rcBtn;
		pBtn->GetRect(rcBtn);
		nItemHeight = rcBtn.Height() + 12.f*xScale + 0.5f;
	}
	CRect rc;
	GetClientRect(&rc);

	int nOldPosY = m_nOffsetY;
	switch (nSBCode) {
	case SB_LINEDOWN:
		m_nOffsetY += nItemHeight;
		break;
	case SB_LINEUP:
		m_nOffsetY -= nItemHeight;
		break;
	case SB_PAGEDOWN:
		

		break;
	case SB_PAGEUP:
		

		break;
	case SB_BOTTOM:
		

		break;

	case SB_TOP:

		m_nOffsetY = 0;
		break;
	case SB_THUMBTRACK:
	{


		
		unsigned long nPos = m_pVScrollBar->GetScrollPos();
		m_nOffsetY = nPos;
		break;
	}
	case SB_THUMBPOSITION:
	{

		
		unsigned long nPos = m_pVScrollBar->GetScrollPos();
		m_nOffsetY = nPos;
		break;
	}
	default:
		break;
	}


	if (nOldPosY == m_nOffsetY)
		return;
	













	
	int nMin = min(m_nOffsetY, nMaxHeight - rc.Height());
	m_nOffsetY = max(0, nMin);
	int nOffset = nOldPosY - m_nOffsetY;
	
	m_pVScrollBar->SetScrollPos(m_nOffsetY);
	if (m_pFileListGroup) {
		m_pFileListGroup->Offset(0, nOffset);
		Invalidate();
		UpdateWindow();
	}
	CWnd::OnVScroll(nSBCode, nPos, pScrollBar);
}



CCloudProgressBar::CCloudProgressBar()
{
	m_clrTrack = RGB(255, 255, 255);
}
BEGIN_MESSAGE_MAP(CCloudProgressBar, CAmdEdt_ProgressCtrl)
	ON_WM_PAINT()
END_MESSAGE_MAP()
void CCloudProgressBar::OnPaint()
{
	CPaintDC dc(this);
	CRect rcClient;
	GetClientRect(rcClient);
	if (rcClient.IsRectEmpty()) {
		return;
	}
	CSkinMgr* pSkinMgr = CSkinMgr::Get();

	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(&dc, rcClient.Width(), rcClient.Height());
	CBitmap* pOldBmp = memDC.SelectObject(&memBmp);

	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);

	
	Gdiplus::Color clrTrack;
	clrTrack.SetFromCOLORREF(m_clrTrack);
	CSkinMgr::FilleRect(g, rcClient, clrTrack);

	int nLower = 0, nUpper = 100, nPos = 0;
	GetRange(nLower, nUpper);
	nPos = GetPos();
	int maxWidth = 0;
	if (nUpper > nLower) {
		maxWidth = (int)((float)(nPos - nLower) / (float)(nUpper - nLower) * rcClient.Width());
	}
	maxWidth = max(maxWidth, rcClient.Height());   
	CRect rcFill(rcClient.left, rcClient.top, rcClient.left + maxWidth, rcClient.bottom);
	CSkinMgr::DrawCircleRect_H(g, rcFill, 1, pSkinMgr->m_clrProgPaneProg,
		TRUE, pSkinMgr->m_clrProgPaneProg);

	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	if (pOldBmp) {
		memDC.SelectObject(pOldBmp);
	}
	memBmp.DeleteObject();
	memDC.DeleteDC();
}



CCloudProgressDlg::CCloudProgressDlg(CWnd* pParent)
	: CDialogEx(IDD, pParent)
{
	m_pListWnd = (CAmdEdt_CloudFileList*)pParent;
	m_hBgBrush = NULL;
	m_bInCancel = FALSE;
	m_uStatus = 0;
}
CCloudProgressDlg::~CCloudProgressDlg()
{
	if (m_hBgBrush) {
		::DeleteObject(m_hBgBrush);
	}
}
void CCloudProgressDlg::SetRange(int min, int max)
{
	m_ctrlProg.SetRange(min, max);
}
void CCloudProgressDlg::SetCurPos(int nPos)
{
	m_ctrlProg.SetPos(nPos);
}
BEGIN_MESSAGE_MAP(CCloudProgressDlg, CDialogEx)
	
	ON_WM_CTLCOLOR()
	ON_WM_PAINT()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_STN_CLICKED(IDC_STATIC_CANCEL, &CCloudProgressDlg::OnStnClickedStaticCancel)

END_MESSAGE_MAP()

void CCloudProgressDlg::OnStnClickedStaticCancel()
{
	if (m_pListWnd) {
		m_pListWnd->SetCancel();
	}

}
void CCloudProgressDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_PROGRESS1, m_ctrlProg);
}
BOOL CCloudProgressDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	
	
	GetDlgItem(IDC_STATIC_CANCEL)->ShowWindow(SW_HIDE);

	
	
	CRect rcClient;
	GetClientRect(&rcClient);
	CRect rcCtrl;
	m_ctrlProg.GetWindowRect(&rcCtrl);
	ScreenToClient(&rcCtrl);
	m_ctrlProg.MoveWindow(rcCtrl.left, (rcClient.Height() - rcCtrl.Height()) / 2,
		rcCtrl.Width(), rcCtrl.Height());
	m_ctrlProg.SetTrackColor(CSkinMgr::Get()->m_clrItemFillHover.ToCOLORREF());

	CWnd* pCancel = GetDlgItem(IDC_STATIC_CANCEL);
	if (pCancel) {
		pCancel->GetWindowRect(&rcCtrl);
		ScreenToClient(&rcCtrl);
		pCancel->MoveWindow(rcCtrl.left, (rcClient.Height() - rcCtrl.Height()) / 2,
			rcCtrl.Width(), rcCtrl.Height());
	}
	return TRUE;
}

HBRUSH CCloudProgressDlg::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
{
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	
	COLORREF clrBg = pSkinMgr->m_clrItemFillHover.ToCOLORREF();
	CRect rcClient;
	pWnd->GetClientRect(rcClient);
	if (nCtlColor == CTLCOLOR_STATIC) {
		pDC->FillSolidRect(rcClient, clrBg);
	}
	else if (nCtlColor == CTLCOLOR_EDIT) {
		pDC->SetTextColor(pSkinMgr->m_clrText91.ToCOLORREF());
		return CSkinMgr::Get()->ApplyDlgField(pDC, pWnd->IsWindowEnabled());

	}
	if (NULL == m_hBgBrush) {
		m_hBgBrush = ::CreateSolidBrush(clrBg);
	}
	return m_hBgBrush;
}

void CCloudProgressDlg::OnPaint()
{
	CPaintDC dc(this);
	CRect rcClient;
	this->GetClientRect(rcClient);
	
	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(&dc, rcClient.Width(), rcClient.Height());
	CBitmap* pOldBmp = memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);
	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality); 
	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	pWinDC->Attach(memDC.GetSafeHdc());

	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	
	CSkinMgr::FilleRect(g, rcClient, pSkinMgr->m_clrItemFillHover);
	m_ctrlProg.SetTrackColor(pSkinMgr->m_clrItemFillHover.ToCOLORREF());

	CRect rcClose;
	GetDlgItem(IDC_STATIC_CANCEL)->GetWindowRect(&rcClose);
	ScreenToClient(&rcClose);

	IPDF_DIBitmap* pBmp = CSkinMgr::Get()->LoadPDFPage(IDR_PDF_TITLEBAR, ICON_TITLEBAR_CLOSE - 1, 12, 12);
	if (pBmp) {
		if (m_bInCancel) {
			CSkinMgr::DrawRoundRect(g, m_rcCancel, 6, 1, pSkinMgr->m_clrDlgBtnHov, TRUE, pSkinMgr->m_clrDlgBtnHov);
		}
		int left = rcClose.left + (rcClose.Width() - pBmp->GetWidth()) / 2;
		
		int top = rcClient.top + (rcClient.Height() - pBmp->GetHeight()) / 2;
		pWinDC->SetDIBits(pBmp, left, top);

		m_rcCancel = CRect(left, top, left + pBmp->GetWidth(), top + pBmp->GetHeight());
	}
	
	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	pWinDC->Release();
	if (pOldBmp) {
		memDC.SelectObject(pOldBmp);
	}
	memBmp.DeleteObject();
	memDC.DeleteDC();
}

void CCloudProgressDlg::OnLButtonUp(UINT nFlags, CPoint point)
{
	if (m_rcCancel.PtInRect(point) && m_rcCancel.PtInRect(m_ptLBtnDown)) {
		OnStnClickedStaticCancel();
	}
}
void CCloudProgressDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
	m_ptLBtnDown = point;
}
void CCloudProgressDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	CWnd::OnMouseMove(nFlags, point);

	::SetCursor(::LoadCursor(NULL, IDC_ARROW));
	if (0 == (CBS_TRACKING & m_uStatus))
	{
		TRACKMOUSEEVENT tme;
		tme.cbSize = sizeof(tme);
		tme.hwndTrack = m_hWnd;
		tme.dwFlags = TME_LEAVE | TME_HOVER;
		tme.dwHoverTime = 1;
		if (_TrackMouseEvent(&tme))
		{
			m_uStatus |= CBS_TRACKING;
		}
		else
		{
			m_uStatus &= (~CBS_TRACKING);
		}
	}
	BOOL b = m_bInCancel;
	m_bInCancel = m_rcCancel.PtInRect(point);
	if (b != m_bInCancel) {
		InvalidateRect(m_rcCancel);
	}
}
LRESULT CCloudProgressDlg::OnMouseLeave(WPARAM wParam, LPARAM lParam)
{
	if (m_bInCancel) {
		m_bInCancel = FALSE;
		InvalidateRect(m_rcCancel);
	}
	
	return 0;
}
