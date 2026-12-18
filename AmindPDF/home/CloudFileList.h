#pragma once
#include "../toolpane/filelistWnd.h"
#include "../toolpane/filelistBtn.h"

#include "../resource.h"

class CAmdEdt_LoginButton;
class CAmdEdt_CloudFileList;
class CAmdEdt_LoadingWnd;

class CListDbClikedNotify : public IListDbClikedNotify
{
public:
	CListDbClikedNotify(CAmdEdt_CloudFileList* pParent) { m_pWnd = pParent; };
	~CListDbClikedNotify() {}
	virtual void OnDbClick(CAmdEdt_FileListItem* pItem);
	CAmdEdt_CloudFileList* m_pWnd;
};


class CAmdEdt_CloudFileList : public CAmdEdt_FileListWnd
{
public:
	CAmdEdt_CloudFileList();
	~CAmdEdt_CloudFileList();
	CStringA GetLonginTocken();
	virtual void LoadFileList(BOOL bReload = FALSE);
	virtual void ShowItemMemu(const CPoint& point);
	void OnDbClickListItem(CAmdEdt_FileListItem* pItem);
	void ShowEmptyFileTip();
	void CheckStarredFiles();
	void UpdateFileState(const CString& csFID, const CString& csModDate);
	void UpdateFileStateByLocalChanged(const CString& csFID, const CString& csLocalFile);
	void OnAfterLogout();

	afx_msg void OnToolUpload();
protected:
	afx_msg void OnPaint();
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnStarredFile();
	afx_msg void OnToolStar();
	afx_msg void OnToolUnStar();
	afx_msg void OnToTop();
	afx_msg void OnToolMore();
	afx_msg void OnToolOpen();
	afx_msg void OnUpdateToolOpen(CCmdUI* pCmdUI);
	afx_msg void OnToolStick();
	afx_msg void OnRefresh();
	afx_msg void OnToolOpenFolder();
	afx_msg void OnToolRename();
	afx_msg void OnToolRemove();
	afx_msg void OnToolDownload();
	afx_msg void OnToolUpdateToCloud();
	afx_msg void UpdateFromCloud();
	afx_msg LRESULT OnMsgGetCloudFileInfoFinish(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnMsgUpdateCloudFileInfoFinish(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnMsgDownloadCloudFileInfoFinish(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnMsgDownloadFail(WPARAM wParam, LPARAM lParam);
	afx_msg void OnBnClickedButtonNext();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	DECLARE_MESSAGE_MAP()

	CWinThread* m_pGetCloudFileInfoTread;
	
	CWinThread* m_pDownloadFileThread;
	BOOL m_bFileInfoLoaded;

	CRect m_rcUploadBlock;

	CString m_csDestFile;
	CString m_csFID;
	BOOL m_bOpenInFolder;
	CAmdEdt_LoadingWnd* m_pLoadindWnd;
public:
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
};

