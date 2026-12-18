#pragma once

#include <afxwin.h>
#include <gdiplus.h>
#include <map>
#include <vector>

#include "../../MarkdownWnd/MarkdownParser.h"   
























namespace aipanel
{


struct TurnText
{
	CString ask;
	CString answer;
	BOOL    pending;   
	BOOL    cut;       
	BOOL    failed;    
	



	std::vector<int> pages;   

	TurnText() : pending(FALSE), cut(FALSE), failed(FALSE) {}
};












struct Notice
{
	



	enum class Kind { Info, Warn, Start };

	
	struct Action
	{
		CString label;
		int     id;
		BOOL    primary;   
		BOOL    wide;       

		Action() : id(0), primary(FALSE), wide(FALSE) {}
	};

	Kind    kind;
	CString title;      
	CString body;       
	
	CString docName, docMeta;
	std::vector<Action> actions;   
	










	BOOL    muted;

	Notice() : kind(Kind::Info), muted(FALSE) {}
	BOOL Empty() const { return title.IsEmpty() && body.IsEmpty() && docName.IsEmpty(); }
};


inline Notice NoticeFromText(const CString& csBody)
{
	Notice n;
	n.body = csBody;
	return n;
}


class ITranscriptHost
{
public:
	virtual ~ITranscriptHost() {}
	virtual void OnTranscriptRegenerate(int nTurn) = 0;
	virtual void OnTranscriptJumpToPage(int nPage) = 0;
	
	virtual void OnTranscriptNoticeAction(int ) {}
};

class TranscriptView : public CWnd
{
public:
	TranscriptView();
	virtual ~TranscriptView();

	BOOL Create(CWnd* pParent, UINT nId);
	void SetHost(ITranscriptHost* pHost) { m_pHost = pHost; }

	







	void SetTurns(int nTabKey, const std::vector<TurnText>& turns);

	
	void SetNotice(const Notice& notice);
	
	void SetNoticeText(const CString& csBody);

	
	void RefreshTheme();

	
	void ScrollToBottom();

	
	virtual BOOL PreTranslateMessage(MSG* pMsg) override;

protected:
	afx_msg void OnPaint();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	
	afx_msg BOOL OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message);
	
	afx_msg void OnMouseLeave();
	DECLARE_MESSAGE_MAP()

private:
	
	struct Frag
	{
		enum class Kind { Text, Bullet, HRule, BgBar, Cutoff };
		Kind    kind;
		CRect   rect;        
		CString text;
		BOOL    bold, italic, mono;
		int     fontSize;
		Gdiplus::Color color;
		






		int     charStart, charEnd;
		int     lineIndex;
		





		BOOL    spinner;

		Frag()
			: kind(Kind::Text), bold(FALSE), italic(FALSE), mono(FALSE)
			, fontSize(13), color(255, 61, 61, 61), charStart(0), charEnd(0), lineIndex(0)
			, spinner(FALSE) {}
	};

	
	struct TurnLayout
	{
		CString sig;                  
		CRect   rcAsk;                
		CRect   rcCard;               
		std::vector<Frag> frags;      
		







		int     nAskFrags;
		
		int     nChars;
		
		int     nCharBase;
		int     contentH;             
		int     cardH;
		CString csAsk, csAnswer;
		BOOL    pending, cut, failed;
		BOOL    bPendingText;         
		
		std::vector<int>   pages;      
		CRect              rcActions;
		std::vector<CRect> rcBtn;     
		std::vector<int>   vPageIdx;  
		std::vector<CRect> rcPage;

		TurnLayout() : nAskFrags(0), nChars(0), nCharBase(0)
			, contentH(0), cardH(0), pending(FALSE), cut(FALSE), failed(FALSE)
			, bPendingText(FALSE) {}
	};

	
	void LayoutAll();
	void LayoutOne(int i);                 
	void LayoutTurn(TurnLayout& t, int nWidth);
	








	void ReflowStack();
	
	static int FragChars(const std::vector<Frag>& frags);
	void LayoutNotice();                   
	
	struct Ctx
	{
		Gdiplus::Graphics* g;
		int width;            
		int x, y, lineIndex, lineHeight;
		int charCounter;
		std::vector<Frag>* frags;
		





		BOOL muted = FALSE;
	};
	void LayoutBlocks(Ctx& ctx, const std::vector<MarkdownWnd::Block>& blocks);
	void LayoutBlock(Ctx& ctx, const MarkdownWnd::Block& b);
	void LayoutInlines(Ctx& ctx, const std::vector<MarkdownWnd::Inline>& runs, int leftIndent, BOOL inQuote);
	void EmitRun(Ctx& ctx, const CString& text, BOOL bold, BOOL italic, BOOL mono,
	             int fontSize, Gdiplus::Color color, int leftIndent);
	void NewLine(Ctx& ctx, int leftIndent);
	void SoftWrap(Ctx& ctx, int leftIndent);
	int  MeasureRun(Gdiplus::Graphics* g, const CString& text, BOOL bold, BOOL italic,
	                BOOL mono, int fontSize, int* pAscent = NULL, int* pHeight = NULL) const;
	






	int  MeasureLabel(Gdiplus::Graphics& g, const CString& cs);
	Gdiplus::Font* MakeFont(BOOL bold, BOOL italic, BOOL mono, int size) const;
	







	Gdiplus::Font* CachedFont(BOOL bold, BOOL italic, BOOL mono, int size) const;
	
	mutable std::map<unsigned, Gdiplus::Font*> m_fontCache;

	
	void Render(Gdiplus::Graphics& g, const CRect& client);
	void DrawBubble(Gdiplus::Graphics& g, const CRect& rc, const CString& csAsk);
	void DrawCard(Gdiplus::Graphics& g, const TurnLayout& t);
	
	void DrawActions(Gdiplus::Graphics& g, const TurnLayout& t, int nOx, int nOy, int nTurn);
	
	int  HitAction(const TurnLayout& t, CPoint ptContent, int* pPage) const;
	
	void CopyTurn(int nTurn);
	
	void DrawNotice(Gdiplus::Graphics& g, int nY, int nWidth);
	
	int  HitNoticeAction(CPoint ptContent) const;

	






	CRect FragScreenRect(const TurnLayout& t, int nFragIdx, int nScrollY) const;

	









	int LayoutWidth() const;

	
	void UpdateScrollBar();
	void SetScroll(int nY);
	CPoint ToContent(CPoint pt) const;
	int  HitTest(CPoint pt) const;
	
	BOOL IsOverClickable(CPoint ptContent) const;
	CString GetSelectedText() const;
	void CopySelectionToClipboard();

	ITranscriptHost* m_pHost;
	






	int     m_nSpinPhase;
	BOOL    m_bSpinTimer;
	
	void SyncSpinTimer();
	afx_msg void OnTimer(UINT_PTR nIDEvent);

	std::vector<TurnText>   m_turns;
	









	struct TabLayout
	{
		std::vector<TurnText>   turns;
		std::vector<TurnLayout> laid;
	};
	std::map<int, TabLayout> m_tabLayouts;
	int m_nTabKey;
	std::vector<TurnLayout> m_laid;      

	
	Notice  m_notice;
	BOOL    m_bHasNotice;
	int     m_nNoticeH;                  
	






	int     m_nNoticeTop;
	std::vector<Frag>  m_noticeFrags;    
	std::vector<CRect> m_rcNoticeBtn;    
	CRect   m_rcNoticeBody;              
	CRect   m_rcNoticeDoc;               
	
	
	CRect   m_rcNoticeLogo;
	CRect   m_rcNoticeTitle;
	CRect   m_rcNoticeNote;

	int     m_contentH;
	int     m_scrollY;
	int     m_lastWidth;

	
	BOOL m_selecting;
	int  m_selA, m_selB;
	






	CPoint m_ptDown;
	BOOL   m_bDragged;

	







	enum { kHoverNone = -1, kHoverNotice = -2 };
	int m_nHoverTurn, m_nHoverKind, m_nHoverIdx;
	
	void UpdateHover(CPoint ptClient);

	
	int m_nCardPad;
	int m_nGapTurn;
};

} 
