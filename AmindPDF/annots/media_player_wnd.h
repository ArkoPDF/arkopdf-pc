#pragma once

#include "../internalSDK/iAmdEdt_PageView.h"

class IPDF_Annot;
struct IMFPMediaPlayer;
struct IMFPMediaItem;


void AmdMediaPlayerRepositionForView(iAmdEdt_PageView* pPageView);


class CAmdMediaVideoWnd : public CWnd
{
public:
	CAmdMediaVideoWnd();
	virtual ~CAmdMediaVideoWnd();

protected:
	
	
	
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);

	BOOL m_bLBtnDown;

	DECLARE_MESSAGE_MAP()
};






class CAmdMediaPlayerWnd : public CWnd
{
public:
	CAmdMediaPlayerWnd();
	virtual ~CAmdMediaPlayerWnd();

	
	static BOOL OpenForAnnot(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot,
	                         const CString& csMediaPath, BOOL bAudio,
	                         const CString& csTitle);
	static CAmdMediaPlayerWnd* GetActive();
	static void CloseActive();
	static void RepositionForPageView(iAmdEdt_PageView* pPageView);
	
	static void NotifyAnnotRemoved(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot);
	
	static void NotifyDocumentClosed(iAmdEdt_Document* pDocument);

	BOOL IsFor(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot) const;

protected:
	BOOL CreatePlayerWindow(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot,
	                        const CString& csTitle);
	BOOL StartPlayback();
	void ReleasePlayback();
	void LayoutChildren();
	void UpdateDockPosition();
	void ApplyVolume();
	void TogglePlayPause();
	void ToggleFullScreen();
	void EnterFullScreen();
	void ExitFullScreen();
	void SeekToFraction(double fFrac);
	CString FormatTime(double fSeconds) const;
	void ShowError(const CString& csMessage);

	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnDestroy();
	afx_msg void OnPaint();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
	afx_msg void OnClose();
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void PostNcDestroy();
	afx_msg LRESULT OnVideoClickMsg(WPARAM wParam, LPARAM lParam);

	DECLARE_MESSAGE_MAP()

protected:
	iAmdEdt_Document*	m_pDocument;
	iAmdEdt_PageView*	m_pPageView;
	IPDF_Annot*			m_pAnnot;
	CString				m_csMediaPath;
	CString				m_csTitle;
	BOOL				m_bAudio;

	BOOL				m_bCoInit;
	BOOL				m_bMFStarted;
	IMFPMediaPlayer*	m_pPlayer;
	IMFPMediaItem*		m_pItem;

	BOOL				m_bPlaying;
	BOOL				m_bEnded;
	BOOL				m_bDraggingSeek;
	BOOL				m_bHoverPlay;
	BOOL				m_bHoverMute;
	BOOL				m_bHoverFull;
	BOOL				m_bMute;
	BOOL				m_bFullScreen;
	
	
	BOOL				m_bDocked;
	BOOL				m_bWasDocked;
	HWND				m_hDockParent;
	CRect				m_rcDockLast;
	CRect				m_rcRestore;
	LONG				m_dwStyleRestore;
	LONG				m_dwExStyleRestore;
	int					m_nVolume;		
	double				m_fDuration;	
	double				m_fPosition;	

	CAmdMediaVideoWnd	m_wndVideo;
	CFont				m_fontUI;
	CRect				m_rcPlay;
	CRect				m_rcSeek;
	CRect				m_rcMute;
	CRect				m_rcFull;
	CRect				m_rcClose;
	BOOL				m_bHoverClose;
	CPoint				m_ptHover;
};
