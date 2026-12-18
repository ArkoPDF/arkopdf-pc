#pragma once
#include "AmdEdtLoginDlg.h"
#include "online/online.h"
#include "AmdEdt_ProgresseCtrl.h"

class CAmdEdt_OCRProgressDlg;

class CAmdEdt_OCRProress : public iAmdEdt_Progress
{
public:
	CAmdEdt_OCRProress() { m_pOCRDlg = NULL;  }
	virtual ~CAmdEdt_OCRProress() {}

	virtual int IsCancel();
	virtual void SetRange(float min, float max);
	virtual void SetCurPos(float pos);
	void SetUIProgress(CAmdEdt_OCRProgressDlg* p) { m_pOCRDlg = p; }

protected:
	CAmdEdt_OCRProgressDlg* m_pOCRDlg;
	
};


#define TYPE_TAST_UNKNOWN				-1
#define TYPE_TAST_OCR					0
#define TYPE_TAST_PDF2WORD				1
#define TYPE_TAST_WORD2PDF				2
#define TYPE_TAST_PDF2EXCEL				3
#define TYPE_TAST_EXCEL2PDF				4
#define TYPE_TAST_PDF2PPT				5
#define TYPE_TAST_PPT2PDF				6
#define TYPE_TAST_PDF2HTML				7
#define TYPE_TAST_HTML2PDF				8
#define TYPE_TAST_PDF2TEXT				9
#define TYPE_TAST_TEXT2PDF				10


#define MSG_DOWNLOAD_FINISH WM_USER+100
#define TIMER_QUERY_OCR_PROG	1
class CAmdEdt_OCRProgressDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CAmdEdt_OCRProgressDlg)

public:
	CAmdEdt_OCRProgressDlg(CWnd* pParent = nullptr);   
	virtual ~CAmdEdt_OCRProgressDlg();
	void DoOCR();
	void DoLocalOcr();
	void SetLocalProgress(int nPercent);
	void DownloadFile();
	void SetCurPos(int iPos);
	CString m_csFile;
	CString m_csPwd;
	CString m_csLans;
	CString m_csDest;
	
	BOOL m_bCanceled;
	int m_nCurTaskProgress;
	
	int m_nCurTaskType;

	CString m_csQueryProgressSign;
	CString m_csQueryHeader;
	CString m_csDestFileName;
	long long m_nFileLen;



	enum { IDD = IDD_OCRPROGRESS };


protected:

	CAmdEdt_OCRProress* m_pOCRProgress;
	CWinThread* m_pThread;
	CWinThread* m_pThreadDownload;

	
	virtual void DoDataExchange(CDataExchange* pDX);    

	CAmdEdt_LoginButton m_btnOpen;
	CAmdEdt_LoginButton m_btnCancel;

	CString m_csTaskID;
	CStringA m_csDownloadUrl;
	CString m_csOp;
	CString m_csConvMessage;
	void DoOperat_OnePDF2Other(LPCWSTR csFile, int nFileLen, void* pThis);
	void DownloadFile_Amd();
	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedCancel();
	afx_msg void OnDestroy();
	CAmdEdt_ProgressCtrl m_Progress;
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg LRESULT OnMsgDownloadFinish(WPARAM wParam, LPARAM lParam);
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
	afx_msg void OnBnClickedButtonOpen();
	afx_msg void OnStnClickedStaticDestfile();
	afx_msg void OnPaint();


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

	HBRUSH m_hBg;
	CRect m_rcCloseBtn;
	BOOL m_bClickCloseBtn;
	BOOL m_bHoverCloseBtn;

	int m_nTitleHeight;
	int m_nFrameWidth;
	BOOL m_bNCHovering;
	BOOL m_bNCTracking;
	BOOL m_bNcLBtnDown;



};
