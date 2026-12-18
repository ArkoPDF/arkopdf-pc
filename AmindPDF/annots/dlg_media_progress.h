#pragma once

#include "media_transcode.h"



class CAmdMediaProgressDlg : public CWnd
{
public:
	explicit CAmdMediaProgressDlg(const CString& csSrcPath);
	virtual ~CAmdMediaProgressDlg();

	
	
	
	static BOOL RunTranscode(CWnd* pParent, const CString& csSrcPath,
	                         CString& csOutPath, CString* pError = NULL);

protected:
	BOOL CreateDlgWindow(CWnd* pParent);
	void RequestCancel();
	void Finish(BOOL bOk);

	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnPaint();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnClose();
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void PostNcDestroy();

	DECLARE_MESSAGE_MAP()

protected:
	CAmdTranscodeJob*	m_pJob;
	CWinThread*			m_pThread;
	CString				m_csSrcName;
	CString				m_csOutPath;
	BOOL				m_bCancelReq;
	BOOL				m_bFinished;
	CRect				m_rcCancel;
	BOOL				m_bHoverCancel;
	CFont				m_fontUI;
	CFont				m_fontBold;
};
