#pragma once

#include "../resource.h"

#include "../dlg_widgets.h"
#include "../AmdEdtLoginDlg.h"

BOOL CheckNewVersion(CString& csUrl, CString& csMD5, 
	CString& csUpVer, CString& csSize,
	CString& csDesc_def, CString& csDesc_CurLan);

class IOnDownloadNotify {
public:
	virtual void OnDownloadFileLen(DWORD dwLen) = 0;
	virtual void OnDownloadProgress(DWORD nTotalDownLen, DWORD dwRate) = 0;
	virtual void OnFileFinish() = 0;
};

class CHttpDownloader
{
public:
	CHttpDownloader();
	virtual ~CHttpDownloader();
	void SetCanceled(BOOL bCancel) { m_bCanceled = bCancel; }
	IOnDownloadNotify* m_pNotify;
private:
	static	BYTE	m_Buffer[1024];
	LPCWSTR			 m_url;
	DWORD			m_nDownlength;
	CFile                  m_download_file;
	DWORD                  m_download_count;
	int                    m_download_pos;
	CString				   m_csDownPath;
	BOOL m_bCanceled;
	UINT DownloadFile();

	
public:
	BOOL		   StartDownload(LPCWSTR url, LPCWSTR pcsDestPath);
public:
	void OnFileLength(DWORD filelen);
	void OnFileProgress(DWORD offset, const BYTE* pData, DWORD size, DWORD downrate);
	void OnFileFinish();
};


class CUpdatePromptDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CUpdatePromptDlg)

public:
	CUpdatePromptDlg(CWnd* pParent = nullptr);   
	virtual ~CUpdatePromptDlg();

	
	enum { IDD = IDD_UPDATEPROMPT };
	
	CString m_csNewDesc;
	CString m_csVersion;
	CString m_csTitle;
protected:
	CStringArray m_arrDesc;

	CAmdEdt_LoginButton m_btnOK;
	CAmdEdt_LoginButton m_btnCancel;


	HBRUSH m_hBgBrush;

	
	CRect m_rcCloseBtn;
	BOOL m_bClickCloseBtn;
	BOOL m_bHoverCloseBtn;
	IPDF_DIBitmap* m_pBmpBanner;
	IPDF_DIBitmap* m_pBmpCarton;
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    
	virtual BOOL OnInitDialog();
	
	virtual void OnOK();
	virtual void OnCancel();

	afx_msg void OnDestroy();
	afx_msg void OnPaint();
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
	afx_msg void OnStnClickedStaticSkip();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);

	virtual LRESULT DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	virtual BOOL PreTranslateMessage(MSG* pMsg);

	DECLARE_MESSAGE_MAP()
};

#define MSG_SETUP_DOWNLOAD_FINISH WM_USER + 101

class CDownloadUpdaterDlg : public CDialogEx, public IOnDownloadNotify
{
	DECLARE_DYNAMIC(CDownloadUpdaterDlg)

public:
	CDownloadUpdaterDlg(CWnd* pParent = nullptr);   
	virtual ~CDownloadUpdaterDlg();

	
	enum { IDD = IDD_DOWNLOAD_UPDATER};
	
	CWinThread* m_pThreadDownload;
	CString m_csUrl;
	void StartDownload();
	CString GetSetupExe() { return m_csSetupExe; }
	virtual void OnDownloadFileLen(DWORD dwLen);
	virtual void OnDownloadProgress(DWORD nTotalDownLen, DWORD dwRate);
	virtual void OnFileFinish();
protected:
	HBRUSH m_hBgBrush;
	BOOL m_bCancel;
	DWORD m_dwFileLen;
	DWORD m_dwTotalDown;
	CHttpDownloader* m_pDownloader;
	CString m_csSetupExe;

	CAmdEdt_LoginButton m_btnOK;
	CAmdEdt_LoginButton m_btnCancel;
	int m_nTitleHeight;
	int m_nFrameWidth;
	BOOL m_bNCHovering;
	BOOL m_bNCTracking;
	BOOL m_bNcLBtnDown;
	CRgn m_Rgn;
	CFont m_fontTitleBar;
	CRect m_rcCloseBtn;
	BOOL m_bClickCloseBtn;
	BOOL m_bHoverCloseBtn;

	virtual void DoDataExchange(CDataExchange* pDX);    
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	virtual void OnCancel();

protected:
	afx_msg void OnNcPaint();
	afx_msg void OnNcCalcSize(BOOL bCalcValidRects, NCCALCSIZE_PARAMS* lpncsp);
	afx_msg LRESULT OnNcHitTest(CPoint point);
	afx_msg BOOL OnNcActivate(BOOL bActive);
	afx_msg void OnNcLButtonDblClk(UINT nHitTest, CPoint point);
	afx_msg void OnNcLButtonDown(UINT nHitTest, CPoint point);
	afx_msg void OnNcLButtonUp(UINT nHitTest, CPoint point);
	afx_msg void OnNcRButtonUp(UINT nHitTest, CPoint point);
	afx_msg void OnNcRButtonDown(UINT nHitTest, CPoint point);
	afx_msg void OnNcMouseMove(UINT nHitTest, CPoint point);
	afx_msg void OnNcMouseHover(UINT nFlags, CPoint point);
	afx_msg void OnNcMouseLeave();
	afx_msg BOOL OnNcCreate(LPCREATESTRUCT lpCreateStruct);
	
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	void InitTitleBar();

	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
	afx_msg void OnDestroy();
	afx_msg LRESULT OnMsgDownloadFinish(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()

};

