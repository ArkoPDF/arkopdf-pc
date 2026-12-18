#include "pch.h"
#include "../resource.h"
#include "StarFileWnd.h"
#include "../FileMgr/FileDateMgr.h"
#include "../toolpane/filelistBtn.h"

#include "../Amd_Language.h"
#include "CloudFileList.h"
#include "../AmindPDF.h"
#include "../dlgs_prompt.h"
#include "../widgets/menu.h"
#include "../SkinMgr/SkinMgr.h"

void CStarrdFileListDbClikedNotify::OnDbClick(CAmdEdt_FileListItem* pItem)
{
	if (m_pWnd) {
		m_pWnd->OnDbClickListItem(pItem);
	}
}
CAmdEdt_StarFileWnd::CAmdEdt_StarFileWnd() 
{ 
	m_pDbClickNotify = new CStarrdFileListDbClikedNotify(this);
	m_csNoFileTitle = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_FILELIST_NOSTARREDFILE_TITLE);
	m_csNoFileTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_FILELIST_NOSTARREDFILE_TIP);
	m_pProgDlg = NULL;
	m_bOpenInFolder = FALSE;
	m_pDownloadFileThread = NULL;
	m_bProgCanceled = FALSE;
}
CAmdEdt_StarFileWnd::~CAmdEdt_StarFileWnd()
{
	if (m_pDbClickNotify) {
		delete m_pDbClickNotify;
	}
}

BEGIN_MESSAGE_MAP(CAmdEdt_StarFileWnd, CAmdEdt_FileListWnd)
	ON_COMMAND(ID_FILEITEM_BTN_STARRED, OnStarredFile)
	ON_COMMAND(ID_FILEITEM_BTN_MOVETOP, OnToTop)
	ON_COMMAND(ID_FILEITEM_BTN_MORE, OnToolMore)
	ON_COMMAND(ID_FILELIST_MOD_VIEW, OnListViewMode)
	ON_COMMAND(ID_FILELIST_MOD_GRID, OnGridViewMode)
	ON_COMMAND(ID_FILELIST_CLEARALL, OnClearAllRecord)

	ON_COMMAND(ID_FILEITEMMENU_OPEN, OnToolOpen)
	ON_UPDATE_COMMAND_UI(ID_FILEITEMMENU_OPEN, OnUpdateToolOpen)
	ON_COMMAND(ID_FILEITEMMENU_STAR, OnToolStar)
	ON_COMMAND(ID_FILEITEMMENU_UNSTAR, OnToolUnStar)
	ON_COMMAND(ID_FILEITEMMENU_STICK, OnToolStick)
	ON_COMMAND(ID_FILEITEMMENU_UPLOADTODOCUMENTCLOUD, OnToolUpload)
	ON_COMMAND(ID_FILEITEMMENU_OPENFILEDIRECTRY, OnToolOpenFolder)
	ON_COMMAND(ID_FILEITEMMENU_RENAME, OnToolRename)
	ON_COMMAND(ID_FILEITEMMENU_REMOVERECORD, OnToolRemove)
	ON_WM_CREATE()
	ON_WM_SHOWWINDOW()
	ON_WM_SIZE()
	ON_MESSAGE(MSG_DOWNLOAD_FINISH, OnMsgDownloadCloudFileInfoFinish)
	ON_MESSAGE(MSG_DOWNLOAD_FAIL, OnMsgDownloadFail)
END_MESSAGE_MAP()

void CAmdEdt_StarFileWnd::SetRange(float min, float max)
{
	if (m_pProgDlg) {
		m_pProgDlg->SetRange(min, max);
	}
	
}
void CAmdEdt_StarFileWnd::SetCurPos(float pos)
{
	if (m_pProgDlg) {
		m_pProgDlg->SetCurPos(pos);
	}
}
void CAmdEdt_StarFileWnd::CalcTitleRect()
{
}

void CAmdEdt_StarFileWnd::LayoutListView()
{
	float xScale = 0; float yScale = 0;
	theApp.GetCurDPIScale(xScale, yScale);
	CRect rcClient;
	GetClientRect(&rcClient);
	CRect rcList = rcClient;
	m_rcItems = rcList;
	if (m_pFileListGroup) {
		m_pFileListGroup->SetRect(rcList, 0);
		m_pFileListGroup->LayoutBtns();
	}
	SetScroll();
}

void CAmdEdt_StarFileWnd::OnSize(UINT nType, int cx, int cy)
{
	CAmdEdt_FileListWnd::OnSize(nType, cx, cy);

}

void CAmdEdt_StarFileWnd::LoadFileList(BOOL bReload)
{
	if (bReload) {
		if (m_pFileListGroup) {
			delete m_pFileListGroup;
			m_pFileListGroup = NULL;
		}
	}
	CAmdEdt_CloudFileMgr mgr3;

	CAmdEdt_StarFileMgr mgr;
	int nFiles = mgr.CountStarredFiles();
	if (nFiles == 0) {
		return;
	}
	BOOL bIconMode = m_nListMode == FILE_LIST_MODE_ICON;
	m_pFileListGroup = new CAmdEdt_FileListGroup(this, FALSE);
	m_pFileListGroup->SetListMode(m_nListMode, FALSE);
	for (int i = 0; i < nFiles; i++) {
		CString csFile; CString csID, csDate, csSize;
		mgr.GetRecord(i, csFile, csID, csDate, csSize);
		if (!csFile.IsEmpty() || !csID.IsEmpty()) {
			if (csID.IsEmpty() && !PathFileExists(csFile)) {
				continue;
			}
			
			if (csFile.IsEmpty()) {
				csFile = mgr3.GetFileByID(csID);
			}
			CString csTitle = csFile;
			if (!csID.IsEmpty()) {
				int nPos = csFile.ReverseFind(L'\\');
				int nPos2 = csFile.ReverseFind(L'.');
				if (nPos > 0 && nPos2 > 0) {
					csTitle = csFile.Mid(nPos + 1, nPos2 - nPos - 1);
				}
			}

			CAmdEdt_FileListItem* pBtn = bIconMode ? new CAmdEdt_FileListIcon : new CAmdEdt_FileListItem;
			pBtn->SetMenuID(m_uMenuID);
			pBtn->SetSimpleMode(FALSE);
			pBtn->SetFileID(csID);
			pBtn->SetFileLastModifiedData(csDate);
			pBtn->SetFileSize(csSize);
			pBtn->CreateButton(csFile, csFile, CRect(0, 0, 0, 0), this, this, L"", i);
			m_pFileListGroup->AddBtn(pBtn, i);
			pBtn->SetStarred(TRUE);
		}
	}
	m_pFileListGroup->SetBtnSpace(bIconMode ? 20 : 1);

	SetScroll();
}

int CAmdEdt_StarFileWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (-1 == CAmdEdt_FileListWnd::OnCreate(lpCreateStruct)) {
		return -1;
	}
	m_uMenuID = IDR_MENU_FILELISTITEM;
	return 0;
}

void CAmdEdt_StarFileWnd::OnStarredFile()
{
	CAmdEdt_FileListItem* p = m_pLBtnDownItem;

	if (p) {
		m_pFileListGroup->DeleteItem(p);
	}
	LayoutListView();
}
void CAmdEdt_StarFileWnd::OnToolStar()
{
	CAmdEdt_FileListWnd::OnToolStar();
}
void CAmdEdt_StarFileWnd::OnToolUnStar()
{
	if (!m_pFileListGroup) {
		return;
	}
	CAmdEdt_FileListWnd::OnToolUnStar();
}


void CAmdEdt_StarFileWnd::OnToTop()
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
void CAmdEdt_StarFileWnd::OnToolMore()
{

}
void CAmdEdt_StarFileWnd::OnToolOpen()
{
	CAmdEdt_FileListWnd::OnToolOpen();
}
void CAmdEdt_StarFileWnd::OnUpdateToolOpen(CCmdUI* pCmdUI)
{

}
void CAmdEdt_StarFileWnd::OnToolStick()
{

}
void CAmdEdt_StarFileWnd::OnToolUpload()
{
	CAmdEdt_FileListWnd::OnToolUpload();
}
void CAmdEdt_StarFileWnd::OnToolOpenFolder()
{
	CAmdEdt_FileListWnd::OnToolOpenFolder();
}
void CAmdEdt_StarFileWnd::OnToolRename()
{
	CAmdEdt_FileListWnd::OnToolRename();
}
void CAmdEdt_StarFileWnd::OnToolRemove()
{
	CAmdEdt_FileListWnd::OnToolRemove();
}

void CAmdEdt_StarFileWnd::OnShowWindow(BOOL bShow, UINT nStatus)
{
	LoadFileList(bShow);
	LayoutListView();


}
void CAmdEdt_StarFileWnd::ShowItemMemu(const CPoint& point)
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
			m.DeleteMenu(ID_FILEITEMMENU_STAR);
			m.DeleteMenu(ID_FILEITEMMENU_REMOVERECORD);
			{
				CAmdEdt_CloudFileMgr mgrCloud;
				CString csCloudFile = pBtn->GetFile();
				if (!mgrCloud.IsCloudFile(csCloudFile))
					m.DeleteMenu(ID_FILEITEMMENU_DELETEFROMCLOUD);
			}
			CPoint pt = point;
			ClientToScreen(&pt);
			UINT uCmd = m.TrackPopupMenu(TPM_CENTERALIGN | TPM_TOPALIGN | TPM_RETURNCMD,
				pt.x, pt.y, this);

			if (uCmd > 0) {
				this->SendMessage(WM_COMMAND, uCmd);
			}
		}
		else if (pBtn->IsPtInStarBtn(point)) {
			if (pBtn == m_pCurMouseOverItem) {
				m_pCurMouseOverItem = NULL;
			}
			if (pBtn == m_pCurSelItem) {
				m_pCurSelItem = NULL;
			}
			m_pLBtnDownItem = NULL;
			CAmdEdt_StarFileMgr mgr;
			
			mgr.DeleteRecord(pBtn->GetFile());
			m_pFileListGroup->DeleteItem(pBtn);
			LayoutListView();

		}
		
	}
}
void CAmdEdt_StarFileWnd::OnListViewMode()
{
	if (m_nListMode == FILE_LIST_MODE_ITEM) {
		return;
	}
	m_nListMode = FILE_LIST_MODE_ITEM;
	if (m_pFileListGroup) {
		m_pFileListGroup->SetListMode(m_nListMode, FALSE);
		LoadFileList(TRUE);
		LayoutListView();
		this->Invalidate();
	}
}
void CAmdEdt_StarFileWnd::OnGridViewMode()
{
	if (m_nListMode == FILE_LIST_MODE_ICON) {
		return;
	}
	m_nListMode = FILE_LIST_MODE_ICON;
	if (m_pFileListGroup) {
		
		m_pFileListGroup->SetListMode(m_nListMode, FALSE);
		LoadFileList(TRUE);
		LayoutListView();
		this->Invalidate();
	}
}
void CAmdEdt_StarFileWnd::OnClearAllRecord()
{
	if (m_pFileListGroup) {
		delete m_pFileListGroup;
		m_pFileListGroup = NULL;
		this->Invalidate();
		m_pLBtnDownItem = NULL;
		
		m_pCurMouseOverItem = NULL;
		m_pCurSelItem = NULL;

	}
	CAmdEdt_StarFileMgr mgr;
	mgr.ClearAll();

}

static UINT _DownloadCloudThreadProc(LPVOID param)
{
	_UploadParam* pParam = (_UploadParam*)param;
	CAmdEdt_StarFileWnd* pWnd = (CAmdEdt_StarFileWnd*)pParam->pList;
	CAmdEdt_CloudFileMgr mgr;
	
	if (mgr.DownloadFile(pParam->csFile, pParam->csKey, (iAmdEdt_Progress*)pWnd))
	{
		pWnd->PostMessage(MSG_DOWNLOAD_FINISH);
	}
	else {
		
		pWnd->PostMessage(MSG_DOWNLOAD_FAIL);
	}

	return 0L;
}
static CString _GetMyDocFolder2()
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
void CAmdEdt_StarFileWnd::OnDbClickListItem(CAmdEdt_FileListItem* pItem)
{
	CString csFID = pItem->GetFileID();
	CString csFile = pItem->GetFile();
	if (!csFile.IsEmpty()) {
		if(::PathFileExists(csFile)) {
			theApp.OpenPDF(csFile);
			return;
		}
	}
	
	
	if (csFID.IsEmpty()) {
		return;
	}
	
	CString csTitle;
	m_pLBtnDownItem->GetText(csTitle);
	CString csPath = _GetMyDocFolder2();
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
	if (m_pProgDlg) {
		m_pProgDlg->DestroyWindow();
		delete m_pProgDlg;
	}
	m_pProgDlg = new CCloudProgressDlg(this);
	m_pProgDlg->Create(IDD_CLOUDFILE_PROGRESS, this);
	m_pProgDlg->CenterWindow();
	m_pProgDlg->ShowWindow(SW_SHOW);

	
	m_csDestFile = csPath;
	m_Param.pList = this;
	m_Param.csFile = csPath;
	m_Param.csTitle = csTitle;
	m_Param.csKey = m_pLBtnDownItem->GetFileID();
	m_csFID = m_Param.csKey;
	m_pDownloadFileThread = ::AfxBeginThread(_DownloadCloudThreadProc, &m_Param);
}

LRESULT CAmdEdt_StarFileWnd::OnMsgDownloadCloudFileInfoFinish(WPARAM wParam, LPARAM lParam)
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
		if (m_pLBtnDownItem) {
			m_pLBtnDownItem->SetFile(m_csDestFile);
		}
		CString csFileSize, csModDate;
		CFileStatus fs;
		if (CFile::GetStatus(m_csDestFile, fs)) {
			ULONGLONG size = fs.m_size;
			if ((size / (1024 * 1024)) > 0) {
				float f = ((float)size) / (1024.f * 1024.f);
				csFileSize.Format(L"%.2f MB", f);
			}
			else if ((size / 1024) > 0) {
				float f = ((float)size) / (1024.f);
				csFileSize.Format(L"%.2f KB", f);
			}
			else {
				csFileSize = L"1 KB";
			}
			csModDate.Format(L"%.2d/%.2d", fs.m_mtime.GetMonth(), fs.m_mtime.GetDay());
		}

		CAmdEdt_StarFileMgr mgr;
		mgr.ResetRecord(m_Param.csTitle, m_csDestFile, m_csFID, csModDate, csFileSize);
		theApp.OpenPDF(m_csDestFile);
	}

	return 0L;
}
LRESULT CAmdEdt_StarFileWnd::OnMsgDownloadFail(WPARAM wParam, LPARAM lParam)
{
	if (m_pProgDlg) {
		m_pProgDlg->DestroyWindow();
		delete m_pProgDlg;
		m_pProgDlg = NULL;
	}
	
	CString csTip = L"Download failed.";
	CString csTitle;
	CAmdEdt_PromptDlg dlg(csTitle, csTip, this);
	dlg.DoModal();
	return 0L;
}
