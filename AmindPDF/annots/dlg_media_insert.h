#pragma once

#include "media_util.h"





class CAmdMediaInsertDlg : public CWnd
{
public:
	CAmdMediaInsertDlg(const CString& csPath, const CAmdMediaInfo& info, BOOL bAudio);
	virtual ~CAmdMediaInsertDlg();

	
	
	static BOOL Ask(CWnd* pParent, const CString& csPath,
	                const CAmdMediaInfo& info, BOOL bAudio,
	                BOOL* pbTranscode = NULL);

protected:
	BOOL CreateDlgWindow(CWnd* pParent);
	void Finish(int nResult);
	void UpdateHover(int nHover);
	enum {
		HOVER_NONE = -1,
		HOVER_OK = 0,
		HOVER_CANCEL = 1,
		HOVER_DOCK = 2,
		HOVER_FLOAT = 3,
		HOVER_TRANSCODE = 4
	};

	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnPaint();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnMouseLeave();
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnClose();
	afx_msg void PostNcDestroy();

	DECLARE_MESSAGE_MAP()

protected:
	CString		m_csPath;
	CString		m_csName;
	CString		m_csSize;
	CString		m_csDuration;
	CString		m_csPicture;
	CString		m_csCodec;
	CString		m_csWarning;
	BOOL		m_bAudio;
	BOOL		m_bDockVideo;
	
	BOOL		m_bShowTranscode;
	BOOL		m_bTranscode;

	int			m_nHover;
	CRect		m_rcOk;
	CRect		m_rcCancel;
	CRect		m_rcDock;
	CRect		m_rcFloat;
	CRect		m_rcTranscode;

	CFont		m_fontTitle;
	CFont		m_fontUI;
	CFont		m_fontLabel;
	CFont		m_fontBold;
};
