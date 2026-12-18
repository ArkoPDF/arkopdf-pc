#pragma once

#include "aipanel/AiTranscriptView.h"   
#include "AiMindMapCanvas.h"
#include "aipanel/AiSegmentedBar.h"   
#include "aipanel/AiPlaceholderEdit.h"  
#include "arkopdf/Types.h"
#include "arkopdf/Stream.h"

class CAmindPDFDoc;






















class CAmdEdt_AiChatView : public CView
	, public aipanel::ISegmentHost          
	, public aipanel::ITranscriptHost       
{
public:
	enum Mode {
		MODE_CHAT = 0,      
		MODE_CHAT_PDF,      
		MODE_SUMMARY,       
		MODE_MINDMAP,       
		MODE_COUNT
	};

	CAmdEdt_AiChatView();
	virtual ~CAmdEdt_AiChatView();

	void SetAmdEdtDoc(CAmindPDFDoc* pDoc) { m_pAmdEdtDoc = pDoc; }
	CAmindPDFDoc* GetAmdEdtDoc() { return m_pAmdEdtDoc; }

	void SetMode(int nMode);

	
	void TriggerSend() { OnSend(); }
	int  GetMode() const { return m_nMode; }

	
	void SummarizeDocument();
	
	void AskDocument(const CString& question);

	
	void ShowMarkdown(const CString& csMd);

	
	void ShowMindMap(const CString& csRoot,
	                 const CAiMindMapCanvas::Node* pNodes, int nCount);

	





	void PostDelta(const CString& csText);

	
	BOOL IsStreamCancelRequested() { return m_lStreamCancel != 0; }

	









	void OnAccountChanged();

	





	void ResetLastAnswer();

	





	void FlushPendingReveal(BOOL bDiscard);

public:
	





	virtual void OnSegmentClick(int nIndex);

	
	virtual void OnTranscriptRegenerate(int nTurn);
	
	virtual void OnTranscriptJumpToPage(int nPage);
	
	virtual void OnTranscriptNoticeAction(int nActionId);

	virtual void OnInitialUpdate();
	virtual void OnDraw(CDC* pDC);

protected:
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
	
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnDestroy();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnSend();
	







	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);

	
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg LRESULT OnMouseLeave(WPARAM wParam, LPARAM lParam);
	
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg LRESULT OnAiDone(WPARAM wParam, LPARAM lParam);
	
	afx_msg LRESULT OnAiUploading(WPARAM wParam, LPARAM lParam);
	
	afx_msg LRESULT OnAiHistory(WPARAM wParam, LPARAM lParam);
	




	afx_msg LRESULT OnAiRender(WPARAM wParam, LPARAM lParam);
	





	afx_msg LRESULT OnAiDelta(WPARAM wParam, LPARAM lParam);
	
	afx_msg LRESULT OnThemeChanged(WPARAM wParam, LPARAM lParam);

	
	void ApplyHistory();

	

	
	void RequestHistory();
	static UINT _HistoryThreadProc(LPVOID param);
	void LoadHistoryJob();

	
	static CString ChatHistoryPath();
	
	void SaveChatHistory();
	
	void LoadChatHistory();
	DECLARE_MESSAGE_MAP()

	void LayoutChildren();
	void DrawCloseBtn(CDC* pDC);
	void ClosePanel();

	



	void SetStatus(UINT nTextId);
	



	void SyncSpinTimer();

	
	void DrawComposer(CDC* pDC);
	
	void DrawSummaryPane(CDC* pDC);
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);

	





	CString GetSourceText() const;
	
	
	void ClearSourceBox();
	afx_msg void OnEnSourceSetFocus();
	afx_msg void OnEnSourceKillFocus();
	afx_msg void OnEnSourceChange();
	





	void UpdateSourceScrollBar();
	
	void DrawSendButton(Gdiplus::Graphics& g);
	
	void DrawStatus(CDC* pDC);
	






	BOOL StatusBelongsToCurTab() const;

	
















	BOOL CurTabBusy() const;

	





	void SyncBusyUi();
	
	enum SendBtnLooks { SEND_CIRCLE, SEND_PILL, SEND_DISABLED };
	SendBtnLooks SendLooks() const;
	
	CString SendBtnText() const;
	
	struct AmdAiTurnView
	{
		CString csAsk;
		CString csAnswer;
		BOOL    bPending;
		





		BOOL    bCut;
		





		BOOL    bFailed;
		



		std::vector<int> arrPages;

		AmdAiTurnView() : bPending(FALSE), bCut(FALSE), bFailed(FALSE) {}

	};

	
	enum {
		kNoticeOk = 1,      
		kNoticeBuy,         
		kNoticeRetry,       
		kNoticeReprocess,   
		kNoticeOpenDoc,     
		kNoticeStart,       
	};

	







	void StartPdfChat();

	





	void AutoStartMindMap();

	
	void HandleJobDone();

	





	
	static CString PdfDocMetaLine(CAmindPDFDoc& doc, const CString& csDocPath);

	void ShowNotice(const aipanel::Notice& notice, BOOL bWelcome = FALSE);
	void ClearNotice();
	
	void ShowErrorNotice(int nErrCode, const CString& csServerMsg);

	
	void AppendAsk(const CString& csAsk);

	
	

	
	void SetLastAnswer(int nMode, const CString& csAnswer, const CArray<int, int>* pPages = NULL);

	





	
	void RenderTranscript();
	
	void RenderTranscriptCore();

	
	void AppendStreamDelta(const CString& csDelta);

	void ShowWelcome();

	
	
	void RunJob();
	static UINT _ThreadProc(LPVOID param);

	
	CAmindPDFDoc* ResolveCurDoc();

	





	BOOL EnsureSession(const CString& csDocPath, CString& csErrOut, int* pnErrOut);

	
	void SetBusy(BOOL bBusy);

public:
	






	enum {
		kIdInput = 40001,
		kIdSeg,        
		kIdSource,     
	};

protected:
	
	enum { kIdSpinTimer = 2, kSpinTickMs = 90 };
	enum { kModeBarH = 30 };
	
	enum { WM_AI_DONE = WM_USER + 120, WM_AI_UPLOADING, WM_AI_HISTORY, WM_AI_DELTA,
	       







	       WM_AI_RENDER };
	
	enum { kIdRevealTimer = 1, kRevealTickMs = 25 };

	CAmindPDFDoc* m_pAmdEdtDoc;

	





	aipanel::SegmentedBar m_segBar;

	
	





	aipanel::TranscriptView m_transcript;
	CAiMindMapCanvas m_wndMind;

	aipanel::PlaceholderEdit m_edtInput;
	






	CFont   m_fontEdtMulti;
	
	CFont   m_fontEdtHint;
	





	CBrush  m_brEditBg;
	
	CBrush  m_brEditBgDis;
	




	COLORREF m_clrBrEditBg;
	COLORREF m_clrBrEditBgDis;

	
	
	
	
	
	
	aipanel::PlaceholderEdit m_edtSource;
	










	
	int     m_nSourceH;
	CRect   m_rcSrcPane;      
	CRect   m_rcSrcBar;       
	CRect   m_rcSrcBtnDoc;    
	CRect   m_rcSrcBtnClear;  
	CRect   m_rcDivider;      
	





	CRect   m_rcChevron;
	








	BOOL    m_bForceDocSummary;
	
	int     m_nSrcHover;
	enum { kSrcHoverNone = -1, kSrcHoverDoc, kSrcHoverClear, kSrcHoverSend };

	






	enum { kSumBtnIcon = 14, kSumBtnIconGap = 5 };

	



	enum { kEdtLineExtraPx = 4 };
	
	enum { kEdtHintSmallerPx = 1 };
	





	CRect   m_rcStatusBand;
	




	CRect m_rcInputBox;      
	CRect m_rcBtnSend;       
	BOOL  m_bBtnHover;       
	
	BOOL  m_bStopRequested;
	
	UINT  m_nStatusTextId;
	int   m_nSpinPhase;      
	BOOL  m_bSpinTimer;
	






	CRect   m_rcLangChip;      
	BOOL    m_bLangChipHover;
	CRect   m_rcBtnClose;      
	BOOL    m_bCloseHover;
	
	CPoint  m_ptLangDown;
	
	int     m_iLangTo;

	
	static void BuildLangList(CStringArray& arrNames, std::vector<int>& arrIds);
	
	static CString LangNameOf(int iLanId);
	
	void ShowLangDrop();
	





	void DrawLangChip(CDC* pDC);
	
	int     m_nHeaderH;
	int     m_nInputHeight;
	int     m_nMode;

	
	BOOL            m_bBusy;
	CWinThread*     m_pThread;
	CArray<AmdAiTurn, AmdAiTurn&> m_arrHistory;   
	





	CArray<AmdAiTurnView, AmdAiTurnView&> m_arrTurns[MODE_COUNT];

	




	BOOL m_bNoticeIsWelcome;

	





	int m_nNoticeMode;

	
	CString m_csSessionId;
	





	CString m_csStaleSessionId;
	
	CString m_csHistoryDoc;
	
	CArray<AmdAiMsg, AmdAiMsg&> m_arrHistMsgs;
	
	
	BOOL m_bHistoryLoading;
	CWinThread* m_pThreadHistory;
	CString m_csSessionDocPath;
	__int64 m_nSessionDocStamp;

	





	CString m_csPdfChatReadyDoc;

	
	
	



	enum { kJOB_ENSURE = 4 };
	int      m_nJobKind;
	











	int      m_nJobMode;
	CString  m_csJobInput;
	
	CString  m_csDocPath;
	BOOL     m_bJobOk;
	





	int      m_nJobErrCode;
	CString  m_csJobErr;
	






	DWORD    m_dwJobStart;
	AmdAiReply m_reply;

	





	BOOL     m_bStreaming;
	
	volatile LONG m_lStreamCancel;

	





	CString m_csAccountId;

	





	int     m_nHistoryGen;

	
	int     m_nHistMsgsGen;

	








	CString m_csPendingReveal;

	
	BOOL    m_bRevealTimer;
};
