#pragma once
#include "../AmdEdtLoginDlg.h"
class CCloudFileChangedDlg : public CDialogEx
{
public:
	CCloudFileChangedDlg(CWnd* pParent = nullptr);   
	virtual ~CCloudFileChangedDlg();
	enum { IDD = IDD_UPLOAD_DOWNLOAD_PROMPT };
	BOOL m_bDownloadMode;
protected:
	CAmdEdt_LoginButton m_btnUpload;
	CAmdEdt_LoginButton m_btnOpenLocal;
	CAmdEdt_LoginButton m_btnOpenCloud;

	virtual void DoDataExchange(CDataExchange* pDX);    
	virtual BOOL OnInitDialog();
	virtual BOOL DestroyWindow();
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	void InitTitleBar();
protected:
	CRect m_rcCloseBtn;
	BOOL m_bClickCloseBtn;
	BOOL m_bHoverCloseBtn;
	HBRUSH m_hBg;
	int m_nTitleHeight;
	int m_nFrameWidth;
	BOOL m_bNCHovering;
	BOOL m_bNCTracking;
	BOOL m_bNcLBtnDown;
	CRgn m_Rgn;
	CFont m_fontTitleBar;
protected:
	afx_msg void OnBnClickedUploadOrDownload();
	afx_msg void OnBnClickedOpenLocal();
	afx_msg void OnBnClickedOpenCloud();

	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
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


	DECLARE_MESSAGE_MAP()
};
