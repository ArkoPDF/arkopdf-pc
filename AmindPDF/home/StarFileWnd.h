#pragma once
#include "../toolpane/filelistWnd.h"
#include "../toolpane/filelistBtn.h"
#include "CloudFileList.h"
class CAmdEdt_StarFileWnd;
class CStarrdFileListDbClikedNotify : public IListDbClikedNotify
{
public:
	CStarrdFileListDbClikedNotify(CAmdEdt_StarFileWnd* pParent) { m_pWnd = pParent; };
	~CStarrdFileListDbClikedNotify() {}
	virtual void OnDbClick(CAmdEdt_FileListItem* pItem);
	CAmdEdt_StarFileWnd* m_pWnd;
};
class CCloudProgressDlg;
class CAmdEdt_StarFileWnd : public CAmdEdt_FileListWnd
{
public :
	CAmdEdt_StarFileWnd();
	~CAmdEdt_StarFileWnd();
	void OnDbClickListItem(CAmdEdt_FileListItem* pItem);
	virtual void LoadFileList(BOOL bReload = FALSE);
	virtual void LayoutListView();
protected:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnStarredFile();
	afx_msg void OnToolStar();
	afx_msg void OnToolUnStar();
	afx_msg void OnToTop();
	afx_msg void OnToolMore();
	afx_msg void OnToolOpen();
	afx_msg void OnUpdateToolOpen(CCmdUI* pCmdUI);
	afx_msg void OnToolStick();
	afx_msg void OnToolUpload();
	afx_msg void OnToolOpenFolder();
	afx_msg void OnToolRename();
	afx_msg void OnToolRemove();
	afx_msg void OnListViewMode();
	afx_msg void OnGridViewMode();
	afx_msg void OnClearAllRecord();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg LRESULT OnMsgDownloadCloudFileInfoFinish(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnMsgDownloadFail(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);

	void SetCancel() { m_bProgCanceled = TRUE; }
	virtual int IsCancel() { return m_bProgCanceled; }
	virtual void SetRange(float min, float max);
	virtual void SetCurPos(float pos);
protected:
	virtual void ShowItemMemu(const CPoint& point);
	virtual void CalcTitleRect();
	CCloudProgressDlg* m_pProgDlg;
	CString m_csDestFile;
	CString m_csFID;
	BOOL m_bOpenInFolder;
	_UploadParam m_Param;
	CWinThread* m_pDownloadFileThread;
	BOOL m_bProgCanceled;
};