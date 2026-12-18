#include "pch.h"
#include "../AmindPDF.h"
#include "../resource.h"
#include "CloudFileList.h"
#include "../FileMgr/FileDateMgr.h"
#include "../toolpane/filelistBtn.h"

#include "../Amd_Language.h"
#include "../AmdEdtLoginDlg.h"
#include "../ui_style.h"
#include "../online/online.h"
#include "dlgCloudFileChanged.h"
#include "../SkinMgr/SkinMgr.h"
#include "../dlgs_prompt.h"
#include "../widgets/menu.h"
#include "../homepage.h"
#include "../widgets/scrollbar.h"

static _FloatToolGroupBtn g_ToolGroup2[] = {
	{ID_FILEITEM_BTN_STARRED, 0, 0, L"FileItemTools\\starred.pdf"},
	{ID_FILEITEM_BTN_MORE, 0, 0, L"FileItemTools\\fileitem_more.pdf"}
};
void CListDbClikedNotify::OnDbClick(CAmdEdt_FileListItem* pItem)
{
	if (m_pWnd) {
		m_pWnd->OnDbClickListItem(pItem);
	}
}



CAmdEdt_CloudFileList::CAmdEdt_CloudFileList()
{
	
	m_csNoFileTitle = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_FILELIST_NOCLOUDFILE_TITLE);
	m_csNoFileTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_FILELIST_NOCLOUNDFILE_TIP);
	m_pGetCloudFileInfoTread = NULL;
	m_pUploadFileThread = NULL;
	m_pDownloadFileThread = NULL;
	m_bFileInfoLoaded = FALSE;
	m_pDbClickNotify = new CListDbClikedNotify(this);
	
	m_bProgCanceled = FALSE;
	m_pProgDlg = NULL;
	m_uMenuID = IDR_MENU_CLOUDFILE;
	m_bOpenInFolder = FALSE;
	m_pLoadindWnd = NULL;
}
CAmdEdt_CloudFileList::~CAmdEdt_CloudFileList()
{



	if (m_pDbClickNotify) {
		delete m_pDbClickNotify;
	}
	if (m_pBmpNoFile) {
		m_pBmpNoFile->Release();
	}
}
CStringA CAmdEdt_CloudFileList::GetLonginTocken() {
	return theApp.GetLoginTocken();
}
BEGIN_MESSAGE_MAP(CAmdEdt_CloudFileList, CAmdEdt_FileListWnd)
	ON_COMMAND(ID_FILEITEM_BTN_STARRED, OnStarredFile)
	ON_COMMAND(ID_FILEITEM_BTN_MOVETOP, OnToTop)
	ON_COMMAND(ID_FILEITEM_BTN_MORE, OnToolMore)

	ON_COMMAND(ID_FILEITEMMENU_OPEN, OnToolOpen)
	ON_UPDATE_COMMAND_UI(ID_FILEITEMMENU_OPEN, OnUpdateToolOpen)
	ON_COMMAND(ID_FILEITEMMENU_STAR, OnToolStar)
	ON_COMMAND(ID_FILEITEMMENU_UNSTAR, OnToolUnStar)
	ON_COMMAND(ID_FILEITEMMENU_STICK, OnToolStick)
	ON_COMMAND(ID_FILEITEMMENU_UPLOADTODOCUMENTCLOUD, OnToolUpload)
	ON_COMMAND(ID_FILEITEMMENU_OPENFILEDIRECTRY, OnToolOpenFolder)
	ON_COMMAND(ID_FILECLOUDMENU_DELETE, OnToolRemove)
	ON_COMMAND(ID_FILECLOUDMENU_DOWNLOAD, OnToolDownload)
	ON_COMMAND(ID_FILECLOUDMENU_UPDATETOCLOUD, OnToolUpdateToCloud)
	ON_COMMAND(ID_FILECLOUDMENU_UPDATEFROMCLOUD, UpdateFromCloud)
	ON_MESSAGE(MSG_GET_CLOUDFILEINFO_FINISH, OnMsgGetCloudFileInfoFinish)

	ON_MESSAGE(MSG_DOWNLOAD_FINISH, OnMsgDownloadCloudFileInfoFinish)
	ON_MESSAGE(MSG_UPDATEFILE_FINISH, OnMsgUpdateCloudFileInfoFinish)

	ON_MESSAGE(MSG_DOWNLOAD_FAIL, OnMsgDownloadFail)
	ON_WM_CREATE()
	ON_WM_PAINT()
	ON_WM_SHOWWINDOW()
	ON_WM_SIZE()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_COMMAND(ID_FILEITEM_BTN_REFRESH, OnRefresh)
	ON_BN_CLICKED(IDC_BUTTON_NEXT, OnBnClickedButtonNext)
END_MESSAGE_MAP()


void CAmdEdt_CloudFileList::LoadFileList(BOOL bReload)
{
	if (m_pFileListGroup) {
		delete m_pFileListGroup;
		m_pFileListGroup = NULL;

		m_pLBtnDownItem = NULL;

		m_pCurMouseOverItem = NULL;
		m_pCurSelItem = NULL;
	}
	
	int nFiles = m_pCloudFileMgr->CountFile();
	if (0 == nFiles) {
		return;
	}
	m_pFileListGroup = new CAmdEdt_FileListGroup(this, FALSE);


	for (int i = 0; i < nFiles; i++) {
		
		
		CString csFile = m_pCloudFileMgr->GetFileName(i);
		if (!csFile.IsEmpty()) {
			CString csTitle = csFile;
			CAmdEdt_CloudFileListItem* pBtn = new CAmdEdt_CloudFileListItem;
			pBtn->SetMenuID(m_uMenuID);
			pBtn->SetSimpleMode(FALSE);
		
		
		
			pBtn->CreateButton(csFile, csFile, CRect(0, 0, 0, 0), this, this, L"", i);
			CString csSize = m_pCloudFileMgr->GetFileSize(i);
			pBtn->SetFileSize(csSize);
			CString csDate = m_pCloudFileMgr->GetLastModifyDate(i);
			pBtn->SetFileLastModifiedData(csDate);
			CString csID = m_pCloudFileMgr->GetFileID(i);
			pBtn->SetFileID(csID);
			m_pFileListGroup->AddBtn(pBtn, i);
			CAmdEdt_StarFileMgr mgr2;
			if (mgr2.IsStarredCloudFile(csID)) {
				pBtn->SetStarred(TRUE);
			}
			pBtn->SetCloud(TRUE);
		
		
		}
	}
	m_pFileListGroup->SetBtnSpace(1);
}

static UINT _GetCloudFileInfoThreadProc(LPVOID param)
{
	CAmdEdt_CloudFileList* pWnd = (CAmdEdt_CloudFileList*)param;
	CAmdEdt_CloudFileMgr* pMgr = pWnd->GetCloudMgr();
	pMgr->GetFileListFromSrv(pWnd->GetLonginTocken());
	pMgr->MapLocal();

	pWnd->PostMessage(MSG_GET_CLOUDFILEINFO_FINISH);
	return 0L;
}
void CAmdEdt_CloudFileList::OnRefresh()
{
	if (theApp.IsLogin()) {
		if (m_pFileListGroup) {
			delete m_pFileListGroup;
			m_pFileListGroup = NULL;
			this->Invalidate();
			m_pLBtnDownItem = NULL;
			
			m_pCurMouseOverItem = NULL;
			m_pCurSelItem = NULL;

		}
		
		if (!m_pLoadindWnd) {
			float xScale = 0; float yScale = 0;
			theApp.GetCurDPIScale(xScale, yScale);
			CRect rcClient;
			this->GetClientRect(rcClient);
			int w = 60.f*xScale + 0.5f;
			int h = 60.f*yScale + 0.5f;
			int left = (rcClient.Width() - w) / 2;
			int top = (rcClient.Height() - h) / 2;
			m_pLoadindWnd = new CAmdEdt_LoadingWnd(PROG_MODE_LOADING);
			m_pLoadindWnd->Create(NULL, NULL, WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN,
				CRect(left, top, left + w, top + h), this, 0);
			m_pLoadindWnd->ShowWindow(SW_SHOW);
		}
		m_bShowEmptyTip = FALSE;

		m_pGetCloudFileInfoTread = ::AfxBeginThread(_GetCloudFileInfoThreadProc, this);
	}
}
int CAmdEdt_CloudFileList::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (-1 == CAmdEdt_FileListWnd::OnCreate(lpCreateStruct)) {
		return -1;
	}
	m_uMenuID = IDR_MENU_CLOUDFILE;
	






	return 0;
}

void CAmdEdt_CloudFileList::OnSize(UINT nType, int cx, int cy)
{
	CAmdEdt_FileListWnd::OnSize(nType, cx, cy);

}
void CAmdEdt_CloudFileList::OnLButtonUp(UINT nFlags, CPoint point)
{
	if (!m_pFileListGroup || m_pFileListGroup->GetBtnCount() == 0) {
		return;
	}
	if (m_pVScrollBar && m_pVScrollBar->OnLBtnUp(point)) {
		return;
	}
	ShowItemMemu(point);
	CWnd::OnLButtonUp(nFlags, point);
}
void CAmdEdt_CloudFileList::ShowItemMemu(const CPoint& point)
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
			
			









			m.DeleteMenu(ID_FILEITEMMENU_STICK);
			m.DeleteMenu(ID_FILEITEMMENU_UPLOADTODOCUMENTCLOUD);
			m.DeleteMenu(ID_FILEITEMMENU_REMOVERECORD);
			CPoint pt = point;
			ClientToScreen(&pt);
			UINT uCmd = m.TrackPopupMenu(TPM_CENTERALIGN | TPM_TOPALIGN | TPM_RETURNCMD,
				pt.x, pt.y, this);

			if (uCmd > 0) {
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
void CAmdEdt_CloudFileList::OnLButtonDown(UINT nFlags, CPoint point)
{
	if (!m_pFileListGroup || m_pFileListGroup->GetBtnCount() == 0) {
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
	

	CWnd::OnLButtonDown(nFlags, point);
}
void CAmdEdt_CloudFileList::OnMouseMove(UINT nFlags, CPoint point)
{
	if (!m_pFileListGroup || m_pFileListGroup->GetBtnCount() == 0) {
		return;
	}
	if (m_pVScrollBar && m_pVScrollBar->OnMouseMove(nFlags, point)) {
		return;
	}
	CAmdEdt_FileListWnd::OnMouseMove(nFlags, point);
}
LRESULT CAmdEdt_CloudFileList::OnMsgGetCloudFileInfoFinish(WPARAM wParam, LPARAM lParam)
{
	if (m_pLoadindWnd) {
		m_pLoadindWnd->DestroyWindow();
		delete m_pLoadindWnd;
		m_pLoadindWnd = NULL;
	}
	m_bFileInfoLoaded = TRUE;



	m_bShowEmptyTip = TRUE;
	LoadFileList(TRUE);

	if (m_pFileListGroup) {
		CRect rcClient;
		this->GetClientRect(&rcClient);
		m_pFileListGroup->SetRect(rcClient, TRUE);
		m_pFileListGroup->LayoutBtns();
	}

	if (!m_pFileListGroup || m_pFileListGroup->GetBtnCount() == 0) {
		ShowEmptyFileTip();
		return 0L;
	}
	
	
	this->Invalidate();
	return 0L;
}
LRESULT CAmdEdt_CloudFileList::OnMsgUpdateCloudFileInfoFinish(WPARAM wParam, LPARAM lParam)
{
	if (m_pProgDlg) {
		m_pProgDlg->DestroyWindow();
		delete m_pProgDlg;
		m_pProgDlg = NULL;
	}
	return 0L;
}

LRESULT CAmdEdt_CloudFileList::OnMsgDownloadCloudFileInfoFinish(WPARAM wParam, LPARAM lParam)
{
	if (m_pProgDlg) {
		m_pProgDlg->DestroyWindow();
		delete m_pProgDlg;
		m_pProgDlg = NULL;
	}
	
	
	
	if (m_bOpenInFolder) {
		CString csParam(L"/select,");
		csParam += m_csDestFile;
		ShellExecute(0, L"open", L"Explorer.exe", csParam, 0, SW_SHOW);
	}
	else {
		theApp.OpenPDF(m_csDestFile);
	}
	
	return 0L;
}

LRESULT CAmdEdt_CloudFileList::OnMsgDownloadFail(WPARAM wParam, LPARAM lParam)
{
	if (m_pProgDlg) {
		m_pProgDlg->DestroyWindow();
		delete m_pProgDlg;
		m_pProgDlg = NULL;
	}
	
	CString csTip = L"Download Failed";
	CString csTitle;
	CAmdEdt_PromptDlg dlg(csTitle, csTip, this);
	dlg.DoModal();
	return 0L;
}
void CAmdEdt_CloudFileList::OnStarredFile()
{
	OnToolStar();
}
void CAmdEdt_CloudFileList::OnToolStar()
{
	








	CAmdEdt_FileListWnd::OnToolStar();
	CWnd* pParent = this->GetParent();
	if (pParent) {
		if (pParent->IsKindOf(RUNTIME_CLASS(CAmdEdt_HomePage))) {
			pParent->ShowWindow(SW_SHOW);
			pParent->BringWindowToTop();
			pParent->SetFocus();
		}
	}
}
void CAmdEdt_CloudFileList::OnToolUnStar()
{
	if (!m_pFileListGroup) {
		return;
	}
	









	CAmdEdt_FileListWnd::OnToolUnStar();
	CWnd* pParent = this->GetParent();
	if (pParent) {
		if (pParent->IsKindOf(RUNTIME_CLASS(CAmdEdt_HomePage))) {
			pParent->ShowWindow(SW_SHOW);
			pParent->BringWindowToTop();
			pParent->SetFocus();
		}
	}
}


void CAmdEdt_CloudFileList::OnToTop()
{
	if (m_pLBtnDownItem) {
		
		int nItems = m_pFileListGroup->GetBtnCount();
		for (int i = 0; i < nItems; i++) {
			CAmdEdt_FileListItem* p = (CAmdEdt_FileListItem*)m_pFileListGroup->GetBtn(i);
			if (p && p == m_pLBtnDownItem) {
				CAmdEdt_StarFileMgr mgr;
				mgr.MoveTop(i);
				break;
			}
		}
	

	}

}
void CAmdEdt_CloudFileList::OnToolMore()
{

}
void CAmdEdt_CloudFileList::OnToolOpen()
{
	if (m_pLBtnDownItem) {
		OnDbClickListItem(m_pLBtnDownItem);
	}	
}
void CAmdEdt_CloudFileList::OnUpdateToolOpen(CCmdUI* pCmdUI)
{

}
void CAmdEdt_CloudFileList::OnToolStick()
{

}

static UINT _UploadFileThreadProc(LPVOID param)
{
	_UploadParam* pParam = (_UploadParam*)param;
	CAmdEdt_CloudFileList* pWnd = (CAmdEdt_CloudFileList*)pParam->pList;
	CAmdEdt_CloudFileMgr* pMgr = pWnd->GetCloudMgr();
	if (pMgr->UploadFile(pParam->csFile, pParam->csTitle, pParam->csKey, (iAmdEdt_Progress*)pWnd)) {
		pWnd->PostMessage(MSG_UPLOAD_FINISH);
	}
	else {
		pWnd->PostMessage(MSG_UPLOAD_FAIL);
	}

	
	return 0L;
}
void CAmdEdt_CloudFileList::OnToolUpload()
{
	
	if (!theApp.IsLogin()) {
		theApp.DoLogin();

		CWnd* pParent = this->GetParent();
		if (pParent) {
			if (pParent->IsKindOf(RUNTIME_CLASS(CAmdEdt_HomePage))) {
				pParent->ShowWindow(SW_SHOW);
				pParent->BringWindowToTop();
				pParent->SetFocus();
			}
		}
		return;
	}
	CString csFilter = L"All Supported Files (*.pdf;*.ofd;*.docx;*.pptx;*.xlsx;)|*.pdf;*.ofd;*.docx;*.pptx;*.xlsx;|";
	csFilter += L"PDF Files (*.pdf)|*.pdf|Image Files (*.bmp,*.dib,*.jpg,*.jpeg,*.jpe,*.gif,*.tif,*.tiff,*.png)|*.bmp;*.dib;*.jpg;*.jpeg;*.jpe;*.gif;*.tif;*.tiff;*.png||"; 

	CFileDialog dlg(TRUE, NULL, NULL,
		OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT | OFN_ALLOWMULTISELECT | OFN_FILEMUSTEXIST | OFN_EXPLORER | OFN_PATHMUSTEXIST | OFN_ENABLESIZING,
		csFilter, this);
	dlg.m_ofn.lpstrFile = new TCHAR[MAX_PATH * 100];
	dlg.m_ofn.nMaxFile = MAX_PATH * 100;
	dlg.m_ofn.lpstrFile[0] = _T('\0');
	CString csFile;
	CString csTitle;
	if (IDOK == dlg.DoModal())
	{
		csFile = dlg.GetPathName();
		csTitle = dlg.GetFileName();

	}
	else {
		return;
	}

	ShowProgDlg();

	m_Param.pList = this;
	m_Param.csFile = csFile;
	m_Param.csTitle = csTitle;
	m_pUploadFileThread = ::AfxBeginThread(_UploadFileThreadProc, &m_Param);
	







}
void CAmdEdt_CloudFileList::OnToolOpenFolder()
{
	if (!m_pLBtnDownItem) {
		return;
	}
	if (!m_pCloudFileMgr->IsMappedWithLocal(m_pLBtnDownItem->GetFileID())) {
		return;
	}
	CString csFile = m_pCloudFileMgr->GetFileByID(m_pLBtnDownItem->GetFileID());
	CString csParam(L"/select,");
	csParam += csFile;
	ShellExecute(0, L"open", L"Explorer.exe", csParam, 0, SW_SHOW);

	CWnd* pParent = this->GetParent();
	if (pParent) {
		if (pParent->IsKindOf(RUNTIME_CLASS(CAmdEdt_HomePage))) {
			pParent->ShowWindow(SW_SHOW);
			pParent->BringWindowToTop();
			pParent->SetFocus();
		}
	}
}
void CAmdEdt_CloudFileList::OnToolRename()
{
	CAmdEdt_FileListWnd::OnToolRename();
}
void CAmdEdt_CloudFileList::OnToolRemove()
{
	
	if (!m_pFileListGroup) {
		return;
	}
	if (m_pLBtnDownItem) {
		
		
		CString csTitle = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_CLOUD_DELETE_TITLE);
		CString csMsg = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_CLOUD_DELETE_CONFIRM);
		CAmdEdt_PromptDlg dlgConfirm(csTitle, csMsg, this);
		if (dlgConfirm.DoModal() != IDOK)
			return;

		ShowProgDlg();
		m_pProgDlg->SetRange(0, 100);

		CString csID = m_pLBtnDownItem->GetFileID();
		CString csFile = m_pCloudFileMgr->GetFileByID(csID);
		if (m_pCloudFileMgr->DeleteFile(csID))
		{
			m_pProgDlg->SetCurPos(99);
			m_pFileListGroup->DeleteItem(m_pLBtnDownItem);
			m_pLBtnDownItem = NULL;
			m_pCurMouseOverItem = NULL;
			m_pCurSelItem = NULL;
			m_pCloudFileMgr->DeleteRecordByFID(csID);
			
			m_pFileListGroup->LayoutBtns();

			CWnd* pParent = this->GetParent();
			if (pParent) {
				if (pParent->IsKindOf(RUNTIME_CLASS(CAmdEdt_HomePage))) {
					pParent->ShowWindow(SW_SHOW);
					pParent->BringWindowToTop();
					pParent->SetFocus();
				}
			}

			if (!m_pFileListGroup || m_pFileListGroup->GetBtnCount() == 0) {
				ShowEmptyFileTip();
				return;
			}


			this->Invalidate();
		}
		else {
			
			CString csTip = L"Fail to remove this file from AmindCloud!\r\nPlease try again.";
			CString csTitle;
			CAmdEdt_PromptDlg dlg(csTitle, csTip, this);
			dlg.DoModal();

			CWnd* pParent = this->GetParent();
			if (pParent) {
				if (pParent->IsKindOf(RUNTIME_CLASS(CAmdEdt_HomePage))) {
					pParent->ShowWindow(SW_SHOW);
					pParent->BringWindowToTop();
					pParent->SetFocus();
				}
			}
		}
		m_pProgDlg->DestroyWindow();
		delete m_pProgDlg;
		m_pProgDlg = NULL;
		
	}
}
static UINT _DownloadFileThreadProc(LPVOID param)
{
	_UploadParam* pParam = (_UploadParam*)param;
	CAmdEdt_CloudFileList* pWnd = (CAmdEdt_CloudFileList*)pParam->pList;
	CAmdEdt_CloudFileMgr* pMgr = pWnd->GetCloudMgr();
	
	if (pMgr->DownloadFile(pParam->csFile, pParam->csKey, (iAmdEdt_Progress*)pWnd))
	{
		pWnd->PostMessage(MSG_DOWNLOAD_FINISH);
	}
	else {
		
		pWnd->PostMessage(MSG_DOWNLOAD_FAIL);
	}
	
	return 0L;
}
void CAmdEdt_CloudFileList::OnToolDownload()
{
	if (!m_pLBtnDownItem) {
		return;
	}
	CString csTitle;
	m_pLBtnDownItem->GetText(csTitle);

	CFileDialog dlg(FALSE, NULL, csTitle, OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, _T("All Files (*.*)|*.*||"), this);
	
	CString csFile;

	if (IDOK == dlg.DoModal()){
		csFile = dlg.GetPathName();
		csTitle = dlg.GetFileName();

		CWnd* pParent = this->GetParent();
		if (pParent) {
			if (pParent->IsKindOf(RUNTIME_CLASS(CAmdEdt_HomePage))) {
				pParent->ShowWindow(SW_SHOW);
				pParent->BringWindowToTop();
				pParent->SetFocus();
			}
		}
	}
	else {
		CWnd* pParent = this->GetParent();
		if (pParent) {
			if (pParent->IsKindOf(RUNTIME_CLASS(CAmdEdt_HomePage))) {
				pParent->ShowWindow(SW_SHOW);
				pParent->BringWindowToTop();
				pParent->SetFocus();
			}
		}
		return;
	}

	ShowProgDlg();

	m_bOpenInFolder = TRUE;
	m_csDestFile = csFile;
	m_Param.pList = this;
	m_Param.csFile = csFile;
	m_Param.csTitle = csTitle;
	m_Param.csKey = m_pLBtnDownItem->GetFileID();
	m_csFID = m_Param.csKey;
	m_pUploadFileThread = ::AfxBeginThread(_DownloadFileThreadProc, &m_Param);

}

static UINT _UpdateToCloudThreadProc(LPVOID param)
{
	_UploadParam* pParam = (_UploadParam*)param;
	CAmdEdt_CloudFileList* pWnd = (CAmdEdt_CloudFileList*)pParam->pList;
	CAmdEdt_CloudFileMgr* pMgr = pWnd->GetCloudMgr();
	if (pParam->bUpdate) {
		if (pMgr->UpdateFile(pParam->csFile, pParam->csTitle, pParam->csKey, (iAmdEdt_Progress*)pWnd)) {
			pWnd->PostMessage(MSG_UPLOAD_FINISH);
		}
		else {
			pWnd->PostMessage(MSG_UPLOAD_FAIL);
		}
	}
	else {
		if (pMgr->UploadFile(pParam->csFile, pParam->csTitle, pParam->csKey, (iAmdEdt_Progress*)pWnd)) {
			pWnd->PostMessage(MSG_UPLOAD_FINISH);
		}
		else {
			pWnd->PostMessage(MSG_UPLOAD_FAIL);
		}
	}
	
	return 0L;
}
void CAmdEdt_CloudFileList::OnToolUpdateToCloud()
{
	if (!m_pLBtnDownItem) {
		return;
	}
	CString csID = m_pLBtnDownItem->GetFileID();
	if (csID.IsEmpty()) {
		return;
	}
	CString csFind = m_pCloudFileMgr->GetFileByID(csID);
	if (csFind.IsEmpty()) {
		return;
	}
	
	ShowProgDlg();

	CString csTitle;
	int nPos = csFind.ReverseFind(L'\\');
	if (nPos > 0) {
		int nPos2 = csFind.ReverseFind(L'.');
		if (nPos2 > nPos) {
			csTitle = csFind.Mid(nPos + 1, nPos2 - nPos-1);
		}
	}
	m_Param.pList = this;
	m_Param.csFile = csFind;
	m_Param.csTitle = csTitle;
	m_Param.csKey = csID;
	m_Param.bUpdate = TRUE;
	m_pUploadFileThread = ::AfxBeginThread(_UpdateToCloudThreadProc, &m_Param);

}
void CAmdEdt_CloudFileList::UpdateFromCloud()
{
	if (!m_pLBtnDownItem) {
		return;
	}
	CString csID = m_pLBtnDownItem->GetFileID();
	if (csID.IsEmpty()) {
		return;
	}
	CString csFind = m_pCloudFileMgr->GetFileByID(csID);
	if (csFind.IsEmpty()) {
		return;
	}
	m_bOpenInFolder = TRUE;

	ShowProgDlg();

	CString csTitle;
	int nPos = csFind.ReverseFind(L'\\');
	if (nPos > 0) {
		int nPos2 = csFind.ReverseFind(L'.');
		if (nPos2 > nPos) {
			csTitle = csFind.Mid(nPos + 1, nPos2 - nPos - 1);
		}
	}
	m_csDestFile = csFind;
	m_Param.pList = this;
	m_Param.csFile = csFind;
	m_Param.csKey = csID;
	m_Param.csTitle = csTitle;
	m_Param.bUpdate = FALSE;
	m_pUploadFileThread = ::AfxBeginThread(_DownloadFileThreadProc, &m_Param);

}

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
void CAmdEdt_CloudFileList::OnShowWindow(BOOL bShow, UINT nStatus)
{
	
	if (bShow) {
		if (theApp.IsLogin()) {
			if (!m_pLoadindWnd) {
				float xScale = 0; float yScale = 0;
				theApp.GetCurDPIScale(xScale, yScale);
				CRect rcClient;
				this->GetClientRect(rcClient);
				int w = 60.f*xScale+0.5f;
				int h = 60.f*yScale+0.5f;
				int left = (rcClient.Width() - w) / 2;
				int top = (rcClient.Height() - h) / 2;
				m_pLoadindWnd = new CAmdEdt_LoadingWnd(PROG_MODE_LOADING);
				m_pLoadindWnd->Create(NULL, NULL, WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN,
					CRect(left, top, left + w, top + h), this, 0);
				m_pLoadindWnd->ShowWindow(SW_SHOW);
			}
			m_bShowEmptyTip = FALSE;
			
			m_pGetCloudFileInfoTread = ::AfxBeginThread(_GetCloudFileInfoThreadProc, this);
		}
		
	}
}
void CAmdEdt_CloudFileList::OnAfterLogout()
{
	m_bShowEmptyTip = TRUE;
	if (m_pFileListGroup) {
		delete m_pFileListGroup;
		m_pFileListGroup = NULL;
		
		m_pLBtnDownItem = NULL;
		m_pCurMouseOverItem = NULL;
		m_pCurSelItem = NULL;

	}

	float xScale = 1.f; float yScale = 1.f;
	
	theApp.GetScreenZoomFactor(xScale, yScale);
	CRect rcClient;
	GetClientRect(rcClient);
	CRect rcTitle = rcClient;
	rcTitle.bottom = 40.f*xScale + 0.5f;
	CRect rcIcon = rcClient;
	rcIcon.top = rcTitle.bottom;
	int mid_x = rcIcon.left + rcIcon.Width() / 2;
	
	if (NULL == m_pBmpNoFile) {
	
	
		m_pBmpNoFile = CSkinMgr::LoadPDFPage(IDR_PDF_NO_RECNTFILES, 0, 200, 200);
	}
	int y = rcTitle.bottom + rcClient.Height() / 4 + m_pBmpNoFile->GetHeight();
	if (y <= rcTitle.bottom) {
		y = rcTitle.bottom + 40.f*xScale + 0.5f;
	}
	
	this->Invalidate();
}
void CAmdEdt_CloudFileList::CheckStarredFiles()
{
	if (!m_pFileListGroup) {
		return;
	}
	
}
void CAmdEdt_CloudFileList::UpdateFileState(const CString& csFID, const CString& csModDate)
{
	if (m_pFileListGroup) {
		int nItems = m_pFileListGroup->GetBtnCount();
		for (int i = 0; i < nItems; i++) {
			CAmdEdt_CloudFileListItem* pItem = (CAmdEdt_CloudFileListItem*)m_pFileListGroup->GetBtn(i);
			if (pItem && (0 == csFID.Compare(pItem->GetFile()))) {
				pItem->SetFileLastModifiedData(csModDate);
			}
		}
	}
}
void CAmdEdt_CloudFileList::UpdateFileStateByLocalChanged(const CString& csFID, const CString& csLocalFile)
{
	CFileStatus fs;
	if (CFile::GetStatus(csLocalFile, fs)) {
		CTime tm = fs.m_mtime;
		CString csModDate;
		csModDate.Format(L"%.2d/%.2d", fs.m_mtime.GetMonth(), fs.m_mtime.GetDay());
		UpdateFileState(csFID, csModDate);
	}
}

void CAmdEdt_CloudFileList::ShowEmptyFileTip()
{
	m_csNoFileTitle = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_CLOUD_NOFILE_TITLE);
	m_csNoFileTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_CLOUD_NOFILE_TIP);
	this->Invalidate();
}
void CAmdEdt_CloudFileList::OnBnClickedButtonNext()
{
	
	if (theApp.IsLogin()) {

		
		if (!m_pLoadindWnd) {
			float xScale = 0; float yScale = 0;
			theApp.GetCurDPIScale(xScale, yScale);
			CRect rcClient;
			this->GetClientRect(rcClient);
			int w = 60.f*xScale + 0.5f;
			int h = 60.f*yScale + 0.5f;
			int left = (rcClient.Width() - w) / 2;
			int top = (rcClient.Height() - h) / 2;
			m_pLoadindWnd = new CAmdEdt_LoadingWnd(PROG_MODE_LOADING);
			m_pLoadindWnd->Create(NULL, NULL, WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN,
				CRect(left, top, left + w, top + h), this, 0);
			
		}
		m_pLoadindWnd->ShowWindow(SW_SHOW);

		
		CString csUser, csPwd, csToken;
		BOOL bKey = FALSE;
		BOOL bWeixin = FALSE;
		BOOL bExistUser = theApp.GetStoreUserInfo(bKey, bWeixin, csUser, csPwd, csToken);
		

		m_pCloudFileMgr->GetFileListFromSrv(_UnicodeToUtf8(csToken));
		
		if (m_pLoadindWnd) {
			m_pLoadindWnd->DestroyWindow();
			delete m_pLoadindWnd;
			m_pLoadindWnd = NULL;
		}
	}
	if (m_pCloudFileMgr->CountFile() == 0) {
		ShowEmptyFileTip();
		return;
	}
	LoadFileList(TRUE);

	
	int nFiles = m_pCloudFileMgr->CountFile();
	int nLocals = m_pCloudFileMgr->CountRecord();
	
	for (int i = 0; i < nFiles; i++) {
		CString csFile = m_pCloudFileMgr->GetFileName(i);
		CString csSrvMD5 = m_pCloudFileMgr->GetFileMD5(i);
		CString csKey = m_pCloudFileMgr->GetSrvKey(i);
		CString csSrvTime = m_pCloudFileMgr->GetLastModifyDate(i);
		CTime tmSrv = _TimeStrToCTime(csSrvTime);

		BOOL bExist = FALSE;
		int nState = CLOUD_FILE_CHANGED_UNCHANG;
		for (int j = 0; j < nLocals; j++) {
			CString csLocalName;
			CString csStoreKey;
			m_pCloudFileMgr->GetRecord(j, csLocalName, csStoreKey);
			if (PathFileExists(csLocalName)) {
				int nPos = csLocalName.ReverseFind(L'\\');
				CString csTitle = csFile;
				if (nPos > 0) {
					csTitle = csLocalName.Right(csLocalName.GetLength() - nPos - 1);
				}
				if (0 == csTitle.Compare(csFile) && 0 == csStoreKey.Compare(csKey)) {
					

					{
						CString csMD5;
						CFile f;
						if (f.Open(csLocalName, CFile::modeRead)) {
							int nLen = f.GetLength();
							BYTE* pBuf = new BYTE[nLen];
							f.Read(pBuf, nLen);
							unsigned char dig[16];
							PDSDK_MD5(pBuf, nLen, dig);

							for (int i = 0; i < 16; i++) {
								CString m;
								m.Format(L"%.2x", dig[i]);
								csMD5 += m;
							}
							f.Close();
							delete[] pBuf;
							if (0 != csMD5.Compare(csSrvMD5)) {
								
								CTime tm;
								CFileStatus fs;
								if (CFile::GetStatus(csFile, fs)) {
									tm = fs.m_mtime;
								}
								CTimeSpan sp = tm - tmSrv;
								int nSecs = sp.GetTotalSeconds();
								if (nSecs > 0) {
									nState = CLOUD_FILE_CHANGED_IN_LOCAL;
								}
								else if (nSecs < 0) {
									nState = CLOUD_FILE_CHANGED_IN_CLOUD;
								}
								if (nState != CLOUD_FILE_CHANGED_UNCHANG) {
									CAmdEdt_FileListItem* pBtn = (CAmdEdt_FileListItem*)m_pFileListGroup->GetBtn(i);
									if (pBtn) {
									
									}
								}

							}
						}
					}

				}
			}

		}
	}
	this->Invalidate();
}
static CString _GetMyDocFolder()
{
	TCHAR m_lpszDefaultDir[MAX_PATH] = { 0 };
	TCHAR szDocument[MAX_PATH] = { 0 };
	memset(m_lpszDefaultDir, 0, MAX_PATH);


	LPITEMIDLIST pidl = NULL;
	SHGetSpecialFolderLocation(NULL, CSIDL_PERSONAL, &pidl);
	if (pidl && SHGetPathFromIDList(pidl, szDocument))
	{
		GetShortPathName(szDocument, m_lpszDefaultDir, MAX_PATH);
	}

	return CString(szDocument);
}
void CAmdEdt_CloudFileList::OnDbClickListItem(CAmdEdt_FileListItem* pItem)
{
	CString csFID = pItem->GetFileID();
	if (csFID.IsEmpty()) {
		return;
	}
	CString csFile = m_pCloudFileMgr->GetFileByID(csFID);
	int nLocals = m_pCloudFileMgr->CountRecord();
	BOOL bExist = FALSE;
	CString csLocalFile = L"";
	CString csTitle = csFile;
	for (int j = 0; j < nLocals; j++) {
		CString csLocalName;
		CString csStoreID;
		m_pCloudFileMgr->GetRecord(j, csLocalName, csStoreID);
		if (0 == csFID.Compare(csStoreID)) {
			if (PathFileExists(csLocalName)) {
				bExist = TRUE;
				csLocalFile = csLocalName;

				int nPos = csLocalName.ReverseFind(L'\\');
				if (nPos > 0) {
					csTitle = csLocalName.Right(csLocalName.GetLength() - nPos - 1);
				}
			}

			break;
		}

		
	}
	if (bExist) {
		int nState = FALSE;
		if (nState == CLOUD_FILE_CHANGED_UNCHANG) {
			theApp.OpenPDF(csLocalFile);
			return;
		}

		CCloudFileChangedDlg dlg;
		if (nState == CLOUD_FILE_CHANGED_IN_CLOUD) {
			dlg.m_bDownloadMode = TRUE;
		}
		int n = dlg.DoModal();
		if (n == IDCANCEL || n == IDCLOSE) {
			return;
		}
		if (n == IDC_BUTTON_UPLOAD) {
			if (nState == CLOUD_FILE_CHANGED_IN_LOCAL) {
			
			
				UpdateFromCloud();
			}
			else if (nState == CLOUD_FILE_CHANGED_IN_CLOUD) {
				OnToolUpdateToCloud();
			}
			
		}

	}
	else {
	
	
		CString csTitle;
		m_pLBtnDownItem->GetText(csTitle);

		CFileDialog dlg(FALSE, NULL, csTitle, OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, _T("All Files (*.*)|*.*||"), NULL);

		CString csPath = _GetMyDocFolder();
		csPath += L"\\ArkoPDF Cloud";
		if (!::PathFileExists(csPath)) {
			if (!::CreateDirectory(csPath, NULL)) {
				CString csTip(L"Failed to create folder:\r\n");
				csTip += csPath;
				
				CString csTitle;
				CAmdEdt_PromptDlg dlg(csTitle, csTip, this);
				dlg.DoModal();
			}
		}
		csPath += L"\\";
		csPath += csTitle;
		ShowProgDlg();

		m_bOpenInFolder = FALSE;
		m_csDestFile = csPath;
		m_Param.pList = this;
		m_Param.csFile = csPath;
		m_Param.csTitle = csTitle;
		m_Param.csKey = m_pLBtnDownItem->GetFileID();
		m_csFID = m_Param.csKey;
		m_Param.bUpdate = FALSE;
		m_pDownloadFileThread = ::AfxBeginThread(_DownloadFileThreadProc, &m_Param);

		return;
	}
}

void CAmdEdt_CloudFileList::OnPaint()
{
	float xScale = 1.f; float yScale = 1.f;
	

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
	
	
	
	
	memDC.FillSolidRect(rcClient.left, rcClient.top, rcClient.Width(), rcClient.Height(),
		pSkinMgr->m_clrHomgFileListBg.ToCOLORREF());

	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);

	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	pWinDC->Attach(memDC.GetSafeHdc());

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

