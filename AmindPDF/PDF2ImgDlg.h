#pragma once
#include "AmdEdt_ProgresseCtrl.h"
#define MSG_COVERTIMG_FINISH WM_USER+100


class CPDF2ImgDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CPDF2ImgDlg)

public:
	CPDF2ImgDlg(CWnd* pParent = nullptr);   
	virtual ~CPDF2ImgDlg();



	enum { IDD = IDD_PDF2IMGS };

	CString m_csPDF;
	CStringA m_csPwd;
	CString m_csDestFolder;
	int m_nDestType;
	BOOL m_bCanceled;
	CWinThread* m_pThread;
	CAmdEdt_ProgressCtrl m_Progress;
	void DoConvert();
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    

	DECLARE_MESSAGE_MAP()
	afx_msg LRESULT OnMsgConvertFinish(WPARAM wParam, LPARAM lParam);
public:
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedCancel();
	afx_msg void OnDestroy();
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);

	afx_msg void OnSize(UINT nType, int cx, int cy);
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
