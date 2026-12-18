#pragma once;
#include <set>
#include <map>
#include "../resource.h"
#include "../online/online.h"
#include "../AmdEdt_ProgresseCtrl.h"

#define WM_AMD_LOAD_MORE_FILES  (WM_APP + 0x124)
class CAmdEdt_TitleBtn;
class CAmdEdt_FileListItem;
class CAmdEdt_FileListGroup;
class IListDbClikedNotify;
struct _FloatToolGroupBtn;
class CAmdEdt_CloudFileMgr;
class CCloudProgressDlg;
class CAmdEdt_FileListWnd;
class CAmdEdt_ScrollBar;

#define CONV_STATE_SUCCESS 0
#define CONV_STATE_CONVERTING 1
#define CONV_STATE_FAIL 2

#define MSG_GET_CLOUDFILEINFO_FINISH	WM_USER + 101
#define MSG_UPLOAD_FINISH				WM_USER + 102
#define MSG_DOWNLOAD_FINISH				WM_USER + 103
#define MSG_UPDATEFILE_FINISH			WM_USER + 104
#define MSG_UPLOAD_FAIL				WM_USER + 105
#define MSG_DOWNLOAD_FAIL				WM_USER + 106

struct _UploadParam {
	CAmdEdt_FileListWnd* pList;
	CString csFile;
	CString csTitle;
	CString csKey;
	BOOL bUpdate;
	_UploadParam() {
		bUpdate = FALSE;
	}
};
class CAmdEdt_FileListWnd : public CWnd, iAmdEdt_Progress
{
public:
	CAmdEdt_FileListWnd();
	~CAmdEdt_FileListWnd();
	enum {
		CBS_OVER = 0x00000001,
		CBS_FOCUS = 0x00000002,
		CBS_SELECTED = 0x00000004,
		CBS_TRACKING = 0x00000008
	};
	UINT m_uStatus;
	CString m_csErro;
	void SetBgClr(COLORREF clr) { m_clrBg = clr; }
	void SetShowDate(BOOL bShow) { m_bShowDate = bShow; }
	
	int GetFileCount();
	CString GetFile(int iFile);
	void SetDbClickNotify(IListDbClikedNotify* pNotify) { m_pDbClickNotify = pNotify; }
	void SetRoundConer(int radio) { m_nRadio = radio; }
public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	virtual void LoadFileList(BOOL bReload = FALSE);
	
	void AddFile(const CString& csFile);

	void OnBtnRefresh();
	void OnBtnListMode();
	void OnBtnIconMode();
	void OnBtnClear();

	CAmdEdt_CloudFileMgr* GetCloudMgr() { return m_pCloudFileMgr; }
	void SetCancel() { m_bProgCanceled = TRUE; }
	virtual int IsCancel() { return m_bProgCanceled; }
	virtual void SetRange(float min, float max);
	virtual void SetCurPos(float pos);
	
protected:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnDestroy();
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
	afx_msg LRESULT OnMouseLeave(WPARAM wParam, LPARAM lParam);
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);

	afx_msg void OnToolMoveUp();
	afx_msg void OnToolMoveDown();

	afx_msg BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);

	afx_msg void OnToolStar();
	afx_msg void OnToolUnStar();
	afx_msg void OnToolOpen();
	afx_msg void OnUpdateToolOpen(CCmdUI* pCmdUI);
	afx_msg void OnToolUpload();
	afx_msg void OnToolDeleteFromCloud();
	afx_msg void OnToolOpenFolder();
	afx_msg void OnToolRename();
	afx_msg void OnToolRemove();

	afx_msg LRESULT OnMsgUploadCloudFileInfoFinish(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnMsgUploadFail(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnLoadMoreFiles(WPARAM wParam, LPARAM lParam);
	
	DECLARE_MESSAGE_MAP()
	virtual void ShowItemMemu(const CPoint& point);
	void ShowProgDlg();
protected:
	CAmdEdt_FileListItem* HitTestBtns(const CPoint& point);

	CAmdEdt_FileListGroup* m_pFileListGroup;
	CAmdEdt_CloudFileMgr* m_pCloudFileMgr;
	BOOL m_bShowEmptyTip;
	CAmdEdt_FileListItem* m_pCurMouseOverItem;
	CAmdEdt_FileListItem* m_pCurSelItem;
	CAmdEdt_FileListItem* m_pLBtnDownItem;

	
	CAmdEdt_ScrollBar* m_pVScrollBar;
	
	

	
	IPDF_DIBitmap* m_pBmpNoFile;
	CString m_csNoFileTitle;
	CString m_csNoFileTip;

	IPDF_DIBitmap* m_pBmpIconMoreBtn;

	BOOL m_bShowDate;
	UINT m_uMenuID;
	COLORREF m_clrBg;
	int m_nOffsetY;
	CRect m_rcItems;
	IListDbClikedNotify* m_pDbClickNotify;
	int m_nListMode;

	CCloudProgressDlg* m_pProgDlg;
	BOOL m_bProgCanceled;
	_UploadParam m_Param;
	CWinThread* m_pUploadFileThread;

	int m_nRadio;
	CRgn m_Rgn;

	void SetScroll();

	
	
	
	
	enum { kSyncItems = 24, kChunkItems = 32 };
	void AddRecentItems(int nFrom, int nTo);
	int m_nDeferredNext;      
	int m_nDeferredTotal;     
	BOOL m_bDeferredPending;  
	std::set<CString> m_setStarredFiles;
	std::set<CString> m_setStarredCloudIDs;
	std::map<CString, CString> m_mapCloudIDByFile;
};
class CAmdEdt_MainToolBtn;
class CAmdEdt_ToolBtnGroup;







class CCloudProgressBar : public CAmdEdt_ProgressCtrl
{
public:
	CCloudProgressBar();
	void SetTrackColor(COLORREF clr) {
		if (m_clrTrack == clr) {
			return;
		}
		m_clrTrack = clr;
		if (GetSafeHwnd()) {
			Invalidate(FALSE);
		}
	}
protected:
	afx_msg void OnPaint();
	DECLARE_MESSAGE_MAP()
private:
	COLORREF m_clrTrack;
};

class CCloudProgressDlg : public CDialogEx
{
public:
	CCloudProgressDlg(CWnd* pParent = nullptr);   
	virtual ~CCloudProgressDlg();
	enum {
		CBS_OVER = 0x00000001,
		CBS_FOCUS = 0x00000002,
		CBS_SELECTED = 0x00000004,
		CBS_TRACKING = 0x00000008
	};
	UINT m_uStatus;

	enum { IDD = IDD_CLOUDFILE_PROGRESS };
	void SetRange(int min, int max);
	void SetCurPos(int nPos);
	CAmdEdt_FileListWnd* m_pListWnd;
protected:
	CCloudProgressBar m_ctrlProg;
	HBRUSH m_hBgBrush;
	CRect m_rcCancel;
	BOOL m_bInCancel;
	CPoint m_ptLBtnDown;
	virtual void DoDataExchange(CDataExchange* pDX);    
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()
	afx_msg void OnStnClickedStaticCancel();
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
	afx_msg void OnPaint();
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg LRESULT OnMouseLeave(WPARAM wParam, LPARAM lParam);
};