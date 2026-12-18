#include "pch.h"
#include "AiTranscriptView.h"

#include "AiPanelTheme.h"
#include "AiIconSet.h"   

#include "../../SkinMgr/SkinMgr.h"
#include "../../Amd_Language.h"   
#include "../../resource.h"

using namespace MarkdownWnd;

namespace aipanel
{

namespace
{
	





	const int kCardMarginX = 12;
	
	const int kAskMaxRatioPct = 78;   
	const int kBubblePadX = 11;
	const int kBubblePadY = 7;
	const int kCardPadX = 13;
	const int kCardPadY = 12;
	const int kRadiusCard = 10;
	const int kRadiusBubble = 12;
	const int kGapAskCard = 6;
	const int kGapTurn = 12;
	
	const int kClickSlopPx = 3;
	
	const int kNoticeIndent = 16;

	
	const int kActionH = 26;      
	const int kActionGap = 14;    
	const int kPageChipPadX = 6;

	
	const int kFsBody = 13;
	







	const int kFsNotice = 12;

	









	const int kBodyLineGap = 5;
	const int kFsCode = 12;
	const int kFsH3 = 14;
	const int kFsRule = 1;

	CString L(UINT nId)
	{
		return CAmdEdt_LanguageMgr::LoadString("AmindPDF", nId);
	}

	
	CString SigOf(const TurnText& t)
	{
		CString s;
		s.Format(_T("%d|%d|%d|%d|"), (int)t.pending, (int)t.cut, (int)t.failed,
		         t.answer.GetLength());
		return s + t.ask + _T("\x1f") + t.answer;
	}
} 

BEGIN_MESSAGE_MAP(TranscriptView, CWnd)
	ON_WM_PAINT()
	ON_WM_ERASEBKGND()
	ON_WM_SIZE()
	ON_WM_VSCROLL()
	ON_WM_MOUSEWHEEL()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_WM_KEYDOWN()
	ON_WM_TIMER()
	ON_WM_SETCURSOR()
	ON_WM_MOUSELEAVE()
END_MESSAGE_MAP()

namespace
{
	
	const int kSpinSlotW = 19;
	const UINT kSpinTimerId = 11;
	const UINT kSpinTickMs = 90;

	






	void DrawSpinRing(Gdiplus::Graphics& g, const CRect& rcLine, int nPhase)
	{
		const Theme& th = Theme::Get();
		const int nD = 12;
		const int nY = rcLine.top + (rcLine.Height() - nD) / 2;
		const Gdiplus::RectF rr((Gdiplus::REAL)rcLine.left, (Gdiplus::REAL)nY,
		                        (Gdiplus::REAL)nD, (Gdiplus::REAL)nD);
		g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
		Gdiplus::Pen penRing(th.AccentWeak(), 2.0f);
		g.DrawEllipse(&penRing, rr);
		Gdiplus::Pen penArc(th.Accent(), 2.0f);
		g.DrawArc(&penArc, rr, (Gdiplus::REAL)nPhase, 90.0f);
	}
}

TranscriptView::TranscriptView()
	: m_pHost(NULL), m_bHasNotice(FALSE), m_nNoticeH(0), m_nNoticeTop(0)
	, m_contentH(0), m_scrollY(0), m_lastWidth(0)
	, m_selecting(FALSE), m_selA(-1), m_selB(-1), m_ptDown(0, 0), m_bDragged(FALSE)
	, m_nHoverTurn(kHoverNone), m_nHoverKind(-1), m_nHoverIdx(-1)
	, m_nCardPad(kCardPadX), m_nGapTurn(kGapTurn)
	, m_nSpinPhase(0), m_bSpinTimer(FALSE)
	, m_nTabKey(-1)
{
}

TranscriptView::~TranscriptView()
{
	
	for (std::map<unsigned, Gdiplus::Font*>::iterator it = m_fontCache.begin();
	     it != m_fontCache.end(); ++it) {
		delete it->second;
	}
	m_fontCache.clear();
}

BOOL TranscriptView::Create(CWnd* pParent, UINT nId)
{
	if (pParent == NULL) {
		return FALSE;
	}
	











	static bool s_classRegistered = false;
	LPCTSTR cls = _T("AiTranscriptView_Class");
	if (!s_classRegistered) {
		WNDCLASS wc = { 0 };
		wc.style         = CS_DBLCLKS | CS_HREDRAW | CS_VREDRAW;
		wc.lpfnWndProc   = ::DefWindowProc;
		wc.hInstance     = AfxGetInstanceHandle();
		wc.hCursor       = ::LoadCursor(NULL, IDC_IBEAM);
		wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);   
		wc.lpszClassName = cls;
		if (::RegisterClass(&wc) == 0) {
			return FALSE;
		}
		s_classRegistered = true;
	}

	
	const BOOL bOk = CWnd::Create(cls, _T(""), WS_CHILD | WS_VISIBLE | WS_VSCROLL,
	                              CRect(0, 0, 0, 0), pParent, nId);
	if (bOk) {
		
		
		ModifyStyleEx(WS_EX_CLIENTEDGE | WS_EX_STATICEDGE | WS_EX_WINDOWEDGE, 0);
		ModifyStyle(WS_BORDER | WS_DLGFRAME, 0);
	}
	return bOk;
}





void TranscriptView::SetTurns(int nTabKey, const std::vector<TurnText>& turns)
{
	







	const BOOL bTabSwitched = (nTabKey != m_nTabKey);
	if (bTabSwitched) {
		if (m_nTabKey >= 0 && !m_turns.empty()) {
			TabLayout& prev = m_tabLayouts[m_nTabKey];
			prev.turns = m_turns;
			prev.laid = m_laid;
		}
		m_nTabKey = nTabKey;
		




		m_laid = m_tabLayouts[nTabKey].laid;
	}
	if (m_laid.size() > turns.size()) {
		m_laid.resize(turns.size());
	}
	m_turns = turns;

	int nFirstDirty = (int)turns.size();
	for (int i = 0; i < (int)turns.size(); ++i) {
		const CString csSig = SigOf(turns[i]);
		if (i >= (int)m_laid.size()) {
			nFirstDirty = i;
			break;
		}
		if (m_laid[i].sig != csSig) {
			nFirstDirty = i;
			break;
		}
	}
	while ((int)m_laid.size() < (int)turns.size()) {
		m_laid.push_back(TurnLayout());
	}

	if (nFirstDirty >= (int)turns.size()) {
		
		if (m_lastWidth == 0) {
			LayoutAll();
		} else {
			








			ReflowStack();
		}
		if (bTabSwitched) {
			



			UpdateScrollBar();
			if (GetSafeHwnd() != NULL) {
				Invalidate(FALSE);
			}
		}
		return;
	}
	for (int i = nFirstDirty; i < (int)turns.size(); ++i) {
		LayoutOne(i);   
	}
	ReflowStack();

	UpdateScrollBar();
	if (GetSafeHwnd() != NULL) {
		Invalidate(FALSE);
	}
}

void TranscriptView::SetNotice(const Notice& notice)
{
	m_notice = notice;
	
	m_bHasNotice = !notice.Empty();
	if (m_bHasNotice && m_notice.actions.size() > 2) {
		m_notice.actions.resize(2);   
	}
	LayoutNotice();
	
	m_contentH = m_nNoticeTop + (m_bHasNotice ? m_nNoticeH : 0);
	UpdateScrollBar();
	







	if (m_bHasNotice) {
		ScrollToBottom();
	}
	if (GetSafeHwnd() != NULL) {
		Invalidate(FALSE);
	}
}

void TranscriptView::RefreshTheme()
{
	
	LayoutAll();
	Invalidate(FALSE);
}

void TranscriptView::SetNoticeText(const CString& csBody)
{
	Notice n;
	n.body = csBody;
	SetNotice(n);
}

void TranscriptView::LayoutAll()
{
	CRect rc;
	GetClientRect(&rc);
	m_lastWidth = rc.Width();
	
	LayoutNotice();
	m_laid.clear();
	for (int i = 0; i < (int)m_turns.size(); ++i) {
		m_laid.push_back(TurnLayout());
		LayoutOne(i);
	}
	ReflowStack();
	UpdateScrollBar();
	SyncSpinTimer();   
}







void TranscriptView::SyncSpinTimer()
{
	BOOL bNeed = FALSE;
	for (size_t i = 0; i < m_laid.size(); ++i) {
		if (m_laid[i].bPendingText) {
			bNeed = TRUE;
			break;
		}
	}
	if (bNeed && !m_bSpinTimer) {
		m_bSpinTimer = (SetTimer(kSpinTimerId, kSpinTickMs, NULL) != 0);
	} else if (!bNeed && m_bSpinTimer) {
		KillTimer(kSpinTimerId);
		m_bSpinTimer = FALSE;
	}
}

void TranscriptView::OnTimer(UINT_PTR nIDEvent)
{
	if (nIDEvent == (UINT_PTR)kSpinTimerId) {
		m_nSpinPhase = (m_nSpinPhase + 30) % 360;   
		



		for (size_t i = 0; i < m_laid.size(); ++i) {
			const TurnLayout& t = m_laid[i];
			if (!t.bPendingText) {
				continue;
			}
			for (size_t k = 0; k < t.frags.size(); ++k) {
				if (!t.frags[k].spinner) {
					continue;
				}
				CRect rcLine = FragScreenRect(t, (int)k, m_scrollY);
				rcLine.InflateRect(2, 2);
				InvalidateRect(rcLine, FALSE);
			}
		}
		return;
	}
	CWnd::OnTimer(nIDEvent);
}







void TranscriptView::ReflowStack()
{
	int y = m_nGapTurn;
	int nCharRun = 0;   
	for (size_t i = 0; i < m_laid.size(); ++i) {
		TurnLayout& t = m_laid[i];

		const int dyAsk  = y - t.rcAsk.top;
		const int dyCard = y + t.rcAsk.Height() + kGapAskCard - t.rcCard.top;
		
		t.rcAsk.OffsetRect(0, dyAsk);
		t.rcCard.OffsetRect(0, dyCard);

		
		const int dChar = nCharRun - t.nCharBase;
		if (dChar != 0) {
			for (size_t k = 0; k < t.frags.size(); ++k) {
				t.frags[k].charStart += dChar;
				t.frags[k].charEnd   += dChar;
			}
		}
		t.nCharBase = nCharRun;
		nCharRun += t.nChars;

		y = t.rcCard.bottom + m_nGapTurn;
	}
	m_nNoticeTop = y;   
	m_contentH = y + (m_bHasNotice ? m_nNoticeH : 0);
}

void TranscriptView::LayoutOne(int i)
{
	CRect rc;
	GetClientRect(&rc);
	TurnLayout& t = m_laid[i];
	t.sig = SigOf(m_turns[i]);
	t.csAsk = m_turns[i].ask;
	t.csAnswer = m_turns[i].answer;
	t.pages = m_turns[i].pages;
	t.pending = m_turns[i].pending;
	t.cut = m_turns[i].cut;
	t.failed = m_turns[i].failed;
	t.frags.clear();
	t.rcAsk.SetRectEmpty();
	t.rcCard.SetRectEmpty();
	





	t.nCharBase = 0;
	t.nAskFrags = 0;
	t.nChars = 0;
	LayoutTurn(t, LayoutWidth());
}

int TranscriptView::FragChars(const std::vector<TranscriptView::Frag>& frags)
{
	int n = 0;
	for (size_t k = 0; k < frags.size(); ++k) {
		if (frags[k].charEnd > n) {
			n = frags[k].charEnd;
		}
	}
	return n;
}

void TranscriptView::LayoutTurn(TurnLayout& t, int nWidth)
{
	if (nWidth <= 40 || GetSafeHwnd() == NULL) {
		return;
	}
	CDC* pDC = GetDC();
	if (pDC == NULL) {
		return;
	}
	Gdiplus::Graphics g(pDC->GetSafeHdc());

	const Theme& th = Theme::Get();
	int nAskChars = 0;

	
	if (!t.csAsk.IsEmpty()) {
		std::vector<Inline> runs;
		CMarkdownParser::ParseInlines(t.csAsk, runs);

		Ctx ctx;
		ctx.g = &g;
		ctx.width = (nWidth - kCardMarginX * 2) * kAskMaxRatioPct / 100 - kBubblePadX * 2;
		if (ctx.width < 40) ctx.width = 40;
		ctx.x = 0; ctx.y = 0; ctx.lineIndex = 0; ctx.lineHeight = 0; ctx.charCounter = 0;
		ctx.frags = &t.frags;
		LayoutInlines(ctx, runs, 0, FALSE);

		int wMax = 0, hMax = 0;
		for (size_t k = 0; k < t.frags.size(); ++k) {
			if (t.frags[k].rect.right > wMax) wMax = t.frags[k].rect.right;
			if (t.frags[k].rect.bottom > hMax) hMax = t.frags[k].rect.bottom;
		}
		nAskChars = ctx.charCounter;

		t.rcAsk = CRect(0, 0, wMax + kBubblePadX * 2, hMax + kBubblePadY * 2);
		
		t.rcAsk.OffsetRect(nWidth - kCardMarginX - t.rcAsk.Width(), 0);
		





	}
	



	t.nAskFrags = (int)t.frags.size();

	
	const int nCardW = nWidth - kCardMarginX * 2;
	const int nContentW = nCardW - kCardPadX * 2;
	



	if (t.failed && t.csAnswer.IsEmpty()) {
		t.nChars = FragChars(t.frags);   
		ReleaseDC(pDC);
		return;
	}
	if (nContentW > 20) {
		std::vector<Frag> bodyFrags;
		if (!t.csAnswer.IsEmpty()) {
			std::vector<Block> blocks = CMarkdownParser::Parse(t.csAnswer);
			Ctx ctx;
			ctx.g = &g;
			ctx.width = nContentW;
			ctx.x = 0; ctx.y = 0; ctx.lineIndex = 0; ctx.lineHeight = 0;
			ctx.charCounter = 0;
			ctx.frags = &bodyFrags;
			LayoutBlocks(ctx, blocks);
		}

		int nBodyH = 0;
		for (size_t k = 0; k < bodyFrags.size(); ++k) {
			if (bodyFrags[k].rect.bottom > nBodyH) nBodyH = bodyFrags[k].rect.bottom;
		}

		






		t.bPendingText = (t.pending && t.csAnswer.IsEmpty());
		if (t.bPendingText || t.cut) {
			Frag f;
			f.kind = t.cut ? Frag::Kind::Cutoff : Frag::Kind::Text;
			f.bold = FALSE; f.italic = !t.cut; f.mono = FALSE;
			f.fontSize = kFsBody;
			f.color = th.TextMuted();
			f.text = t.bPendingText ? L(IDS_AI_THINKING) : L(IDS_AI_INTERRUPTED);
		
		f.spinner = t.bPendingText;
			const int nTop = nBodyH + (nBodyH > 0 ? 8 : 0);
			const int nTextH = 18;
			
			f.rect = CRect(t.cut ? 9 : 0, nTop + (t.cut ? 4 : 0), nContentW, nTop + nTextH);
			f.charStart = f.charEnd = 0;   
			f.lineIndex = 0;
			nBodyH = f.rect.bottom + (t.cut ? 4 : 0);
			bodyFrags.push_back(f);
		}

		int nActionsH = 0;
		if (!t.pending) {
			



			nActionsH = kActionH + 8;
			t.rcActions = CRect(0, nBodyH + 8, nContentW, nBodyH + 8 + kActionH);
			t.rcBtn.clear();
			t.rcPage.clear();
			t.vPageIdx.clear();

			
			
			const CString csBtn[2] = { L(IDS_AI_COPY), L(IDS_AI_REGENERATE) };
			int x = 0;
			for (int b = 0; b < 2; ++b) {
				
				
				int w = MeasureLabel(g, csBtn[b]);
				t.rcBtn.push_back(CRect(x, t.rcActions.top, x + w, t.rcActions.bottom));
				x += w + kActionGap;
			}
			










			const int nLblW = MeasureLabel(g, L(IDS_AI_SRC_LABEL)) + 4;
			const int nLimit = x + nLblW;   
			int rx = nContentW;
			for (int k = (int)t.pages.size() - 1; k >= 0; --k) {
				CString cs;
				cs.Format(_T("P%d"), t.pages[k]);
				const int w = MeasureLabel(g, cs) + kPageChipPadX * 2;
				if (rx - (w + 4) < nLimit) {
					break;   
				}
				rx -= (w + 4);
				t.rcPage.insert(t.rcPage.begin(),
				                CRect(rx, t.rcActions.top, rx + w, t.rcActions.bottom));
				t.vPageIdx.insert(t.vPageIdx.begin(), t.pages[k]);
			}
			
		}
		t.contentH = nBodyH + nActionsH;
		t.cardH = t.contentH + kCardPadY * 2;
		if (t.cardH < 36) t.cardH = 36;   

		t.rcCard = CRect(kCardMarginX, 0, kCardMarginX + nCardW, t.cardH);
		for (size_t k = 0; k < bodyFrags.size(); ++k) {
			
			Frag f = bodyFrags[k];
			if (f.charEnd > f.charStart) {
				f.charStart += nAskChars;
				f.charEnd += nAskChars;
			}
			t.frags.push_back(f);
		}
	}
	t.nChars = FragChars(t.frags);
	ReleaseDC(pDC);
}





void TranscriptView::LayoutNotice()
{
	m_noticeFrags.clear();
	m_rcNoticeBtn.clear();
	m_rcNoticeBody.SetRectEmpty();
	m_rcNoticeDoc.SetRectEmpty();
	m_rcNoticeLogo.SetRectEmpty();
	m_rcNoticeTitle.SetRectEmpty();
	m_rcNoticeNote.SetRectEmpty();
	m_nNoticeH = 0;
	if (!m_bHasNotice) {
		return;
	}
	CRect rc;
	GetClientRect(&rc);
	if (rc.Width() <= 40 || GetSafeHwnd() == NULL) {
		return;
	}

	CDC* pDC = GetDC();
	if (pDC == NULL) {
		return;
	}
	Gdiplus::Graphics g(pDC->GetSafeHdc());

	const Theme& th = Theme::Get();
	const int nCardW = LayoutWidth() - kCardMarginX * 2;   
	const int nContentW = nCardW - kCardPadX * 2;

	





	if (m_notice.kind == Notice::Kind::Start) {
		const int nLogo = 62;
		m_rcNoticeLogo = CRect((nContentW - nLogo) / 2, 8, (nContentW + nLogo) / 2, 8 + nLogo);
		int y = 8 + nLogo + 14;
		m_rcNoticeTitle = CRect(0, y, nContentW, y + 22);
		y += 26;
		m_rcNoticeDoc = CRect(0, y, nContentW, y + 44);
		y += 54;
		








		int nNoteH = 34;
		if (!m_notice.body.IsEmpty() && nContentW > 20) {
			Gdiplus::Font fNote(th.FontFamily(), th.EmSmall(),
			                    Gdiplus::FontStyleRegular, Gdiplus::UnitPoint);
			Gdiplus::RectF rfLay(0.0f, 0.0f, (Gdiplus::REAL)(nContentW - 4), 4000.0f);
			Gdiplus::RectF bbox;
			g.MeasureString(m_notice.body, -1, &fNote, rfLay, &bbox);
			const int nH = (int)(bbox.Height + 0.5f) + 2;
			if (nH > nNoteH) {
				nNoteH = nH;
			}
		}
		m_rcNoticeNote = CRect(2, y, nContentW - 2, y + nNoteH);
		y += nNoteH + 4;
		if (!m_notice.actions.empty()) {
			m_rcNoticeBtn.push_back(CRect(0, y, nContentW, y + 34));
			y += 34;
		}
		m_nNoticeH = y + kCardPadY * 2;
		ReleaseDC(pDC);
		return;
	}
	




	const int nTextW = nContentW - kNoticeIndent;

	int nY = 0;
	
	if (!m_notice.title.IsEmpty()) {
		Frag f;
		f.kind = Frag::Kind::Text;
		f.bold = TRUE;
		f.fontSize = kFsBody;
		f.color = th.Text();
		f.text = m_notice.title;
		f.rect = CRect(0, 0, nTextW, 20);
		m_noticeFrags.push_back(f);
		




		nY = 30;
	}
	
	if (!m_notice.docName.IsEmpty()) {
		m_rcNoticeDoc = CRect(0, nY, nTextW, nY + 44);
		nY += 50;
	}
	
	if (!m_notice.body.IsEmpty() && nTextW > 20) {
		std::vector<Block> blocks = CMarkdownParser::Parse(m_notice.body);
		Ctx ctx;
		ctx.g = &g;
		ctx.width = nTextW;
		ctx.x = 0;
		ctx.y = nY;
		ctx.lineIndex = 0;
		ctx.lineHeight = 0;
		ctx.charCounter = 0;
		ctx.frags = &m_noticeFrags;
		ctx.muted = m_notice.muted;   
		LayoutBlocks(ctx, blocks);
		





		for (size_t k = 0; k < m_noticeFrags.size(); ++k) {
			if (m_noticeFrags[k].rect.bottom > nY) nY = m_noticeFrags[k].rect.bottom;
		}
	}
	m_rcNoticeBody = CRect(0, 0, nContentW, max(0, nY));

	
	int nActionsBottom = nY;
	if (!m_notice.actions.empty()) {
		if (m_notice.actions[0].wide) {
			
			
			int ry = nY + 10;
			for (size_t i = 0; i < m_notice.actions.size(); ++i) {
				m_rcNoticeBtn.push_back(CRect(0, ry, nContentW, ry + 34));
				ry += 34 + 6;
			}
			nActionsBottom = ry - 6;
		} else {
			
			const int nTop = nY + 8;
			int rx = nContentW;
			for (size_t i = 0; i < m_notice.actions.size(); ++i) {
				const Notice::Action& a = m_notice.actions[i];
				const int nTextW = MeasureLabel(g, a.label);
				const int w = nTextW + 22;
				rx -= w;
				m_rcNoticeBtn.insert(m_rcNoticeBtn.begin(), CRect(rx, nTop, rx + w, nTop + 26));
				rx -= 8;
			}
			nActionsBottom = nTop + 26;
		}
	}
	ReleaseDC(pDC);

	m_nNoticeH = nActionsBottom + kCardPadY * 2;
	if (m_nNoticeH < 44) {
		m_nNoticeH = 44;   
	}
}













int TranscriptView::MeasureLabel(Gdiplus::Graphics& g, const CString& cs)
{
	int w = 0, h = 0;
	CSkinMgr::MeasureText(g, cs, Theme::Get().FontFamily(), Theme::Get().EmBody(),
	                      Gdiplus::FontStyleRegular, w, h);
	return w;
}

int TranscriptView::MeasureRun(Gdiplus::Graphics* g, const CString& text, BOOL bold,
                               BOOL italic, BOOL mono, int fontSize,
                               int* pAscent, int* pHeight) const
{
	if (text.IsEmpty() || g == NULL) {
		if (pAscent) *pAscent = 0;
		if (pHeight) *pHeight = 0;
		return 0;
	}
	
	Gdiplus::Font* pFont = CachedFont(bold, italic, mono, fontSize);
	if (pFont == NULL) {
		return 0;
	}
	Gdiplus::RectF bounds;
	Gdiplus::StringFormat fmt;
	fmt.SetFormatFlags(Gdiplus::StringFormatFlagsNoWrap | Gdiplus::StringFormatFlagsMeasureTrailingSpaces);
	g->MeasureString(text, text.GetLength(), pFont, Gdiplus::PointF(0, 0), &fmt, &bounds);
	const int w = (int)(bounds.Width + 0.5f);
	const int h = (int)(bounds.Height + 0.5f);
	if (pAscent) *pAscent = h;
	if (pHeight) *pHeight = h;
	
	return w;
}

Gdiplus::Font* TranscriptView::CachedFont(BOOL bold, BOOL italic, BOOL mono, int size) const
{
	const unsigned nKey = (unsigned)(size & 0xFFFFu)
	                    | (bold ? 0x10000u : 0u)
	                    | (italic ? 0x20000u : 0u)
	                    | (mono ? 0x40000u : 0u);
	std::map<unsigned, Gdiplus::Font*>::const_iterator it = m_fontCache.find(nKey);
	if (it != m_fontCache.end()) {
		return it->second;
	}
	Gdiplus::Font* p = MakeFont(bold, italic, mono, size);
	if (p != NULL) {
		m_fontCache[nKey] = p;
	}
	return p;
}

Gdiplus::Font* TranscriptView::MakeFont(BOOL bold, BOOL italic, BOOL mono, int size) const
{
	const Theme& th = Theme::Get();
	
	CString csFamily = mono ? CString(_T("Consolas")) : th.FontFamily();
	if (csFamily.IsEmpty()) {
		csFamily = _T("Tahoma");
	}
	return new Gdiplus::Font(csFamily, (Gdiplus::REAL)size, (bold ? Gdiplus::FontStyleBold : 0)
	                         | (italic ? Gdiplus::FontStyleItalic : 0), Gdiplus::UnitPixel);
}

void TranscriptView::NewLine(Ctx& ctx, int leftIndent)
{
	ctx.charCounter += 1;   
	ctx.y += (ctx.lineHeight > 0 ? ctx.lineHeight : 4) + kBodyLineGap;
	ctx.lineHeight = 0;
	ctx.x = leftIndent;
	ctx.lineIndex += 1;
}

void TranscriptView::SoftWrap(Ctx& ctx, int leftIndent)
{
	
	
	ctx.y += (ctx.lineHeight > 0 ? ctx.lineHeight : 4) + kBodyLineGap;
	ctx.lineHeight = 0;
	ctx.x = leftIndent;
	ctx.lineIndex += 1;
}

void TranscriptView::EmitRun(Ctx& ctx, const CString& text, BOOL bold, BOOL italic,
                             BOOL mono, int fontSize, Gdiplus::Color color, int leftIndent)
{
	if (text.IsEmpty() || ctx.g == NULL || ctx.frags == NULL) {
		return;
	}
	const int nRight = ctx.width;
	const int n = text.GetLength();
	int idx = 0;

	while (idx < n) {
		int avail = nRight - ctx.x;
		if (avail < 20 && ctx.x > leftIndent) {
			SoftWrap(ctx, leftIndent);
			continue;
		}

		
		int bestEnd = idx;
		int bestW = 0;
		int p = idx;
		while (p < n) {
			int q = p;
			while (q < n && text[q] != _T(' ') && text[q] != _T('\t')) ++q;
			if (q < n) ++q;
			CString chunk = text.Mid(idx, q - idx);
			int ascent = 0, height = 0;
			int w = MeasureRun(ctx.g, chunk, bold, italic, mono, fontSize, &ascent, &height);
			if (w <= avail) {
				bestEnd = q;
				bestW = w;
				p = q;
			} else {
				break;
			}
		}

		if (bestEnd == idx) {
			
			int lo = 1, hi = n - idx;
			int fit = 0, fitW = 0;
			while (lo <= hi) {
				int mid = (lo + hi) / 2;
				CString chunk = text.Mid(idx, mid);
				int w = MeasureRun(ctx.g, chunk, bold, italic, mono, fontSize);
				if (w <= avail) { fit = mid; fitW = w; lo = mid + 1; }
				else hi = mid - 1;
			}
			if (fit == 0) {
				if (ctx.x > leftIndent) {
					SoftWrap(ctx, leftIndent);
					continue;
				}
				fit = 1;   
				fitW = MeasureRun(ctx.g, text.Mid(idx, 1), bold, italic, mono, fontSize);
			}
			bestEnd = idx + fit;
			bestW = fitW;
		}

		CString seg = text.Mid(idx, bestEnd - idx);
		int ascent = 0, height = 0;
		MeasureRun(ctx.g, seg, bold, italic, mono, fontSize, &ascent, &height);
		if (height < fontSize + 4) height = fontSize + 4;

		Frag f;
		f.kind = Frag::Kind::Text;
		f.rect = CRect(ctx.x, ctx.y, ctx.x + bestW, ctx.y + height);
		f.text = seg;
		f.bold = bold; f.italic = italic; f.mono = mono;
		f.fontSize = fontSize;
		f.color = color;
		f.lineIndex = ctx.lineIndex;
		f.charStart = ctx.charCounter;
		f.charEnd = ctx.charCounter + seg.GetLength();
		ctx.frags->push_back(f);

		ctx.charCounter += seg.GetLength();
		ctx.x += bestW;
		if (height > ctx.lineHeight) ctx.lineHeight = height;
		idx = bestEnd;

		if (idx < n) {
			SoftWrap(ctx, leftIndent);
		}
	}
}

void TranscriptView::LayoutInlines(Ctx& ctx, const std::vector<Inline>& runs,
                                   int leftIndent, BOOL inQuote)
{
	const Theme& th = Theme::Get();
	



	const Gdiplus::Color clrText = ctx.muted ? th.TextMuted()
	                             : (inQuote ? th.TextMuted() : th.Text());
	const Gdiplus::Color clrCode = th.Accent();
	const int nFs = ctx.muted ? kFsNotice : kFsBody;

	for (size_t i = 0; i < runs.size(); ++i) {
		const Inline& r = runs[i];
		switch (r.kind) {
		case InlineKind::Text:      EmitRun(ctx, r.text, FALSE, FALSE, FALSE, nFs, clrText, leftIndent); break;
		case InlineKind::Bold:      EmitRun(ctx, r.text, TRUE,  FALSE, FALSE, nFs, clrText, leftIndent); break;
		case InlineKind::Italic:    EmitRun(ctx, r.text, FALSE, TRUE,  FALSE, nFs, clrText, leftIndent); break;
		case InlineKind::BoldItalic:EmitRun(ctx, r.text, TRUE,  TRUE,  FALSE, nFs, clrText, leftIndent); break;
		case InlineKind::Code:      EmitRun(ctx, r.text, FALSE, FALSE, TRUE,  kFsCode, clrCode, leftIndent); break;
		case InlineKind::Link:      EmitRun(ctx, r.text, FALSE, FALSE, FALSE, nFs, clrCode, leftIndent); break;
		case InlineKind::LineBreak: NewLine(ctx, leftIndent); break;
		case InlineKind::Image:     break;   
		}
	}
}

void TranscriptView::LayoutBlocks(Ctx& ctx, const std::vector<Block>& blocks)
{
	for (size_t i = 0; i < blocks.size(); ++i) {
		LayoutBlock(ctx, blocks[i]);
	}
}

void TranscriptView::LayoutBlock(Ctx& ctx, const Block& b)
{
	const Theme& th = Theme::Get();
	
	if (!ctx.frags->empty() && ctx.x > 0) {
		NewLine(ctx, 0);
	}
	ctx.y += 3;

	switch (b.kind) {
	case BlockKind::Heading: {
		const int nSize = (b.level <= 2) ? kFsH3 + 1 : kFsH3;
		for (size_t i = 0; i < b.inlines.size(); ++i) {
			const Inline& r = b.inlines[i];
			EmitRun(ctx, r.text, TRUE, r.kind == InlineKind::Italic, r.kind == InlineKind::Code,
			        nSize, th.Text(), 0);
		}
		break;
	}
	case BlockKind::Paragraph:
		LayoutInlines(ctx, b.inlines, 0, FALSE);
		break;
	case BlockKind::Quote: {
		
		const int nY0 = ctx.y;
		if (ctx.x > 0) NewLine(ctx, 0);
		ctx.x = 14;
		LayoutInlines(ctx, b.inlines, 14, TRUE);
		if (ctx.lineHeight > 0) { ctx.y += ctx.lineHeight + 2; ctx.lineHeight = 0; }
		Frag bar;
		bar.kind = Frag::Kind::BgBar;
		bar.rect = CRect(0, nY0, 4, ctx.y - 2);
		bar.color = th.AccentWeak();
		ctx.frags->insert(ctx.frags->begin(), bar);   
		ctx.x = 0;
		break;
	}
	case BlockKind::ListItem: {
		if (ctx.x > 0) NewLine(ctx, 0);
		Frag bullet;
		bullet.kind = Frag::Kind::Bullet;
		bullet.text = b.ordered ? CString() : CString(_T("\x2022"));
		if (b.ordered) bullet.text.Format(_T("%d."), b.listIndex);
		bullet.fontSize = kFsBody;
		bullet.color = th.TextMuted();
		bullet.rect = CRect(0, ctx.y, 16, ctx.y + 18);
		bullet.charStart = bullet.charEnd = ctx.charCounter;
		ctx.frags->push_back(bullet);
		ctx.x = 18;
		LayoutInlines(ctx, b.inlines, 18, FALSE);
		break;
	}
	case BlockKind::CodeBlock: {
		if (ctx.x > 0) NewLine(ctx, 0);
		const int nY0 = ctx.y;
		ctx.x = 8;
		CString cs = b.codeText;
		int start = 0;
		for (int i = 0; i <= cs.GetLength(); ++i) {
			if (i == cs.GetLength() || cs[i] == _T('\n')) {
				CString ln = cs.Mid(start, i - start);
				
				int h = 0;
				int w = MeasureRun(ctx.g, ln.IsEmpty() ? CString(_T(" ")) : ln,
				                   FALSE, FALSE, TRUE, kFsCode, NULL, &h);
				if (h < kFsCode + 3) h = kFsCode + 3;
				Frag f;
				f.kind = Frag::Kind::Text;
				f.mono = TRUE;
				f.fontSize = kFsCode;
				f.color = th.Text();
				f.text = ln;
				f.rect = CRect(8, ctx.y, 8 + w, ctx.y + h);
				f.lineIndex = ctx.lineIndex;
				f.charStart = ctx.charCounter;
				f.charEnd = ctx.charCounter + ln.GetLength();
				ctx.frags->push_back(f);
				ctx.charCounter += ln.GetLength() + 1;
				ctx.y += h;
				ctx.lineIndex += 1;
				start = i + 1;
			}
		}
		ctx.y += 4;
		Frag bg;
		bg.kind = Frag::Kind::BgBar;
		bg.rect = CRect(0, nY0 - 4, ctx.width, ctx.y);
		bg.color = th.Neutral();
		ctx.frags->insert(ctx.frags->begin(), bg);
		ctx.x = 0;
		break;
	}
	case BlockKind::HorizontalRule: {
		if (ctx.x > 0) NewLine(ctx, 0);
		Frag f;
		f.kind = Frag::Kind::HRule;
		f.rect = CRect(0, ctx.y + 4, ctx.width, ctx.y + 4 + kFsRule);
		f.color = th.Sep();
		ctx.frags->push_back(f);
		ctx.y += 12;
		break;
	}
	}
}





BOOL TranscriptView::OnEraseBkgnd(CDC*)
{
	return TRUE;   
}

void TranscriptView::OnPaint()
{
	CPaintDC dc(this);
	CRect rcClient;
	GetClientRect(&rcClient);
	if (rcClient.IsRectEmpty()) {
		return;
	}
	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(&dc, rcClient.Width(), rcClient.Height());
	memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);

	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	g.SetTextRenderingHint(Gdiplus::TextRenderingHintClearTypeGridFit);
	





	memDC.FillSolidRect(0, 0, rcClient.Width(), rcClient.Height(),
	                    Theme::Get().DlgBg().ToCOLORREF());
	CSkinMgr::FilleRect(g, rcClient, Theme::Get().DlgBg(), FALSE);
	Render(g, rcClient);

	




	::SelectClipRgn(dc.GetSafeHdc(), NULL);
	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
}

void TranscriptView::Render(Gdiplus::Graphics& g, const CRect& client)
{
	const Theme& th = Theme::Get();

	
	int nSelLo = -1, nSelHi = -1;
	if (m_selA >= 0 && m_selB >= 0 && m_selA != m_selB) {
		nSelLo = min(m_selA, m_selB);
		nSelHi = max(m_selA, m_selB);
	}
	Gdiplus::SolidBrush brSel(Gdiplus::Color(120, th.Accent().GetR(), th.Accent().GetG(), th.Accent().GetB()));

	for (size_t i = 0; i < m_laid.size(); ++i) {
		const TurnLayout& t = m_laid[i];

		
		if (!t.rcAsk.IsRectEmpty()) {
			CRect rc = t.rcAsk;
			rc.OffsetRect(0, -m_scrollY);
			DrawBubble(g, rc, t.csAsk);
		}

		
		CRect rcCard = t.rcCard;
		rcCard.OffsetRect(0, -m_scrollY);
		
		
		if (!rcCard.IsRectEmpty() && rcCard.bottom >= 0 && rcCard.top <= client.Height()) {
			CRect rcDraw = rcCard;
			rcDraw.right += 1;    
			rcDraw.bottom += 1;
			CSkinMgr::DrawRoundRect(g, rcDraw, (float)kRadiusCard, 1, th.CardBorder(), TRUE, th.Surface());
		}

		



		const int nOx = rcCard.left + kCardPadX;
		const int nOy = rcCard.top + kCardPadY;
		for (size_t k = 0; k < t.frags.size(); ++k) {
			const Frag& f = t.frags[k];
			CRect rc = FragScreenRect(t, (int)k, m_scrollY);
			if (rc.bottom < 0 || rc.top > client.Height()) {
				continue;   
			}
			
			if (f.kind == Frag::Kind::BgBar) {
				CSkinMgr::FilleRect(g, rc, f.color, FALSE);
			}
			if (f.kind == Frag::Kind::Cutoff) {
				
				
				
				CRect rcStrip(rc.left - 9, rc.top - 4, rc.left + f.rect.Width(), rc.bottom + 4);
				CSkinMgr::FilleRect(g, rcStrip, th.Neutral(), FALSE);
				CRect rcBar(rcStrip.left, rcStrip.top, rcStrip.left + 3, rcStrip.bottom);
				CSkinMgr::FilleRect(g, rcBar, th.AccentWeak(), FALSE);
			}
		}
		
		if (nSelLo >= 0) {
			for (size_t k = 0; k < t.frags.size(); ++k) {
				const Frag& f = t.frags[k];
				if (f.kind != Frag::Kind::Text || f.charEnd <= f.charStart) continue;
				if (f.charEnd <= nSelLo || f.charStart >= nSelHi) continue;
				const int a = max(nSelLo, f.charStart), b = min(nSelHi, f.charEnd);
				if (a >= b) continue;
				int wPre = 0, wMid = 0;
				if (a > f.charStart) wPre = MeasureRun(&g, f.text.Left(a - f.charStart), f.bold, f.italic, f.mono, f.fontSize);
				wMid = MeasureRun(&g, f.text.Mid(a - f.charStart, b - a), f.bold, f.italic, f.mono, f.fontSize);
				CRect rc = FragScreenRect(t, (int)k, m_scrollY);
				Gdiplus::RectF rr((Gdiplus::REAL)(rc.left + wPre), (Gdiplus::REAL)rc.top,
				                  (Gdiplus::REAL)wMid, (Gdiplus::REAL)rc.Height());
				g.FillRectangle(&brSel, rr);
			}
		}
		
		for (size_t k = 0; k < t.frags.size(); ++k) {
			const Frag& f = t.frags[k];
			CRect rc = FragScreenRect(t, (int)k, m_scrollY);
			if (rc.bottom < 0 || rc.top > client.Height()) continue;
			if (f.kind == Frag::Kind::HRule) {
				CSkinMgr::FilleRect(g, rc, f.color, FALSE);
				continue;
			}
			if (f.kind == Frag::Kind::BgBar) continue;
			if (f.text.IsEmpty()) continue;
			Gdiplus::Font* pFont = CachedFont(f.bold, f.italic, f.mono, f.fontSize);
			if (pFont == NULL) continue;
			Gdiplus::SolidBrush br(f.color);
			Gdiplus::PointF pt((Gdiplus::REAL)rc.left, (Gdiplus::REAL)rc.top);
			if (f.spinner) {
				
				DrawSpinRing(g, rc, m_nSpinPhase);
				pt.X += (Gdiplus::REAL)kSpinSlotW;
			}
			Gdiplus::StringFormat fmt;
			fmt.SetFormatFlags(Gdiplus::StringFormatFlagsNoWrap |
			                   Gdiplus::StringFormatFlagsMeasureTrailingSpaces);
			g.DrawString(f.text, f.text.GetLength(), pFont, pt, &fmt, &br);
			
		}

		
		if (!t.rcActions.IsRectEmpty()) {
			DrawActions(g, t, nOx, nOy, (int)i);
		}
	}

	
	if (m_bHasNotice && m_nNoticeH > 0) {
		DrawNotice(g, m_nNoticeTop, LayoutWidth());
	}
}

void TranscriptView::DrawActions(Gdiplus::Graphics& g, const TurnLayout& t, int nOx, int nOy, int nTurn)
{
	const Theme& th = Theme::Get();

	
	CRect rcSep = t.rcActions;
	rcSep.OffsetRect(nOx, nOy);
	rcSep.top -= 5;
	rcSep.bottom = rcSep.top + 1;
	CSkinMgr::FilleRect(g, rcSep, th.Sep(), FALSE);

	
	{
		const CString csBtn[2] = { L(IDS_AI_COPY), L(IDS_AI_REGENERATE) };
		for (size_t i = 0; i < t.rcBtn.size() && i < 2; ++i) {
			CRect rc = t.rcBtn[i];
			rc.OffsetRect(nOx, nOy);
			




			if (m_nHoverTurn == nTurn && m_nHoverKind == (int)i) {
				CRect rcH = rc;
				rcH.InflateRect(6, 3);
				rcH.right += 1;
				rcH.bottom += 1;
				CSkinMgr::DrawRoundRect(g, rcH, 7.0f, 0, th.AccentWeak(), TRUE, th.AccentWeak());
			}
			Gdiplus::RectF rf((Gdiplus::REAL)rc.left, (Gdiplus::REAL)rc.top,
			                  (Gdiplus::REAL)rc.Width(), (Gdiplus::REAL)rc.Height());
			
			CSkinMgr::DrawText(g, csBtn[i], rf, FALSE, FALSE, TRUE,
			                   (m_nHoverTurn == nTurn && m_nHoverKind == (int)i) ? th.Text() : th.TextMuted(),
			                   th.FontFamily(), th.EmBody(), Gdiplus::FontStyleRegular);
		}
	}

	
	if (!t.rcPage.empty()) {
		CRect rcFirst = t.rcPage[0];
		rcFirst.OffsetRect(nOx, nOy);
		
		const CString csLbl = L(IDS_AI_SRC_LABEL);
		const int nLblW = MeasureLabel(g, csLbl);
		Gdiplus::RectF rf((Gdiplus::REAL)(rcFirst.left - 4 - nLblW),
		                  (Gdiplus::REAL)rcFirst.top, (Gdiplus::REAL)nLblW, (Gdiplus::REAL)rcFirst.Height());
		CSkinMgr::DrawText(g, csLbl, rf, FALSE, FALSE, TRUE, th.TextFaint(),
		                   th.FontFamily(), th.EmBody(), Gdiplus::FontStyleRegular);
		for (size_t i = 0; i < t.rcPage.size(); ++i) {
			CRect rc = t.rcPage[i];
			rc.OffsetRect(nOx, nOy);
			CString cs;
			cs.Format(_T("P%d"), t.vPageIdx[i]);
			
			const BOOL bHover = (m_nHoverTurn == nTurn && m_nHoverKind == 2
			                     && m_nHoverIdx == t.vPageIdx[i]);
			CRect rcDraw = rc;
			rcDraw.right += 1;
			rcDraw.bottom += 1;
			CSkinMgr::DrawRoundRect(g, rcDraw, (float)rc.Height() / 2.0f, 1, th.Accent(), TRUE,
			                        bHover ? th.Accent() : th.AccentWeak());
			Gdiplus::RectF rp((Gdiplus::REAL)rc.left, (Gdiplus::REAL)rc.top,
			                  (Gdiplus::REAL)rc.Width(), (Gdiplus::REAL)rc.Height());
			CSkinMgr::DrawText(g, cs, rp, TRUE, FALSE, TRUE,
			                   bHover ? Gdiplus::Color(255, 255, 255, 255) : th.Accent(),
			                   th.FontFamily(), th.EmBody(), Gdiplus::FontStyleRegular);
		}
	}
}

void TranscriptView::DrawBubble(Gdiplus::Graphics& g, const CRect& rc, const CString& )
{
	const Theme& th = Theme::Get();
	CRect rcDraw = rc;
	rcDraw.right += 1;
	rcDraw.bottom += 1;
	CSkinMgr::DrawRoundRect(g, rcDraw, (float)kRadiusBubble, 1, th.Bubble(), TRUE, th.Bubble());
	
}







void TranscriptView::DrawNotice(Gdiplus::Graphics& g, int nY, int nWidth)
{
	const Theme& th = Theme::Get();
	const int nCardW = nWidth - kCardMarginX * 2;
	CRect rc(kCardMarginX, nY - m_scrollY, kCardMarginX + nCardW, nY - m_scrollY + m_nNoticeH);
	CRect rcClient;
	GetClientRect(&rcClient);
	if (rc.bottom < 0 || rc.top > rcClient.Height()) {
		return;
	}

	CRect rcDraw = rc;
	rcDraw.right += 1;    
	rcDraw.bottom += 1;
	CSkinMgr::DrawRoundRect(g, rcDraw, (float)kRadiusCard, 1, th.CardBorder(), TRUE, th.Surface());

	const int nOx = rc.left + kCardPadX;
	const int nOy = rc.top + kCardPadY;
	




	const int nIndent = (m_notice.kind == Notice::Kind::Start) ? 0 : kNoticeIndent;

	
	
	if (m_notice.kind != Notice::Kind::Start) {
		const int nDot = 8;
		CRect rcDot(nOx, nOy + 5, nOx + nDot, nOy + 5 + nDot);
		Gdiplus::Color c = (m_notice.kind == Notice::Kind::Warn)
			? Gdiplus::Color(255, 229, 163, 60) : th.Accent();
		CSkinMgr::DrawRoundRect(g, CRect(rcDot.left, rcDot.top, rcDot.right + 1, rcDot.bottom + 1),
		                        (float)nDot / 2.0f, 1, c, TRUE, c);
	}

	
	if (!m_rcNoticeLogo.IsRectEmpty()) {
		CRect rl = m_rcNoticeLogo;
		rl.OffsetRect(nOx + nIndent, nOy);
		CRect rlDraw = rl;
		rlDraw.right += 1;
		rlDraw.bottom += 1;
		CSkinMgr::DrawRoundRect(g, rlDraw, (float)rl.Width() / 2.0f, 1, th.AccentWeak(), TRUE,
		                        th.AccentWeak());
		









		{
			const int nIcon = 34;
			const int ix = (rl.left + rl.right) / 2 - nIcon / 2;
			const int iy = (rl.top + rl.bottom) / 2 - nIcon / 2;
			



			HDC hdc = g.GetHDC();
			if (hdc != NULL) {
				IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
				if (pWinDC != NULL) {
					pWinDC->Attach(hdc);
					IconSet::Draw(pWinDC,
					              IconSet::Get().GetFrom(IDR_PDF_READBAR,
					                                     ICON_MAINTOOLS_READ_AI - 1, nIcon),
					              ix, iy);
					pWinDC->Release();
				}
				g.ReleaseHDC(hdc);   
			}
		}
	}
	if (!m_rcNoticeTitle.IsRectEmpty()) {
		CRect rt = m_rcNoticeTitle;
		rt.OffsetRect(nOx + nIndent, nOy);
		Gdiplus::RectF rf((Gdiplus::REAL)rt.left, (Gdiplus::REAL)rt.top,
		                  (Gdiplus::REAL)rt.Width(), (Gdiplus::REAL)rt.Height());
		CSkinMgr::DrawText(g, m_notice.title, rf, TRUE, TRUE, TRUE, th.Text(),
		                   th.FontFamily(), th.EmTitle(), Gdiplus::FontStyleBold);
	}
	if (!m_rcNoticeNote.IsRectEmpty() && !m_notice.body.IsEmpty()) {
		CRect rn = m_rcNoticeNote;
		rn.OffsetRect(nOx + nIndent, nOy);
		Gdiplus::RectF rf((Gdiplus::REAL)rn.left, (Gdiplus::REAL)rn.top,
		                  (Gdiplus::REAL)rn.Width(), (Gdiplus::REAL)rn.Height());
		
		CSkinMgr::DrawText(g, m_notice.body, rf, TRUE, TRUE, FALSE, th.TextFaint(),
		                   th.FontFamily(), th.EmSmall(), Gdiplus::FontStyleRegular);
	}

	
	if (!m_rcNoticeDoc.IsRectEmpty()) {
		CRect rd = m_rcNoticeDoc;
		rd.OffsetRect(nOx + nIndent, nOy);
		CRect rdDraw = rd;
		rdDraw.right += 1;
		rdDraw.bottom += 1;
		CSkinMgr::DrawRoundRect(g, rdDraw, 8.0f, 1, th.Sep(), TRUE, th.DlgBg());

		
		CRect rcBadge(rd.left + 8, rd.top + 8, rd.left + 8 + 26, rd.top + 8 + 28);
		CRect rcBadgeDraw = rcBadge;
		rcBadgeDraw.right += 1;
		rcBadgeDraw.bottom += 1;
		CSkinMgr::DrawRoundRect(g, rcBadgeDraw, 4.0f, 1, th.Sep(), TRUE, th.Surface());
		CSkinMgr::DrawText(g, _T("PDF"),
		                   Gdiplus::RectF((Gdiplus::REAL)rcBadge.left, (Gdiplus::REAL)rcBadge.top,
		                                  (Gdiplus::REAL)rcBadge.Width(), (Gdiplus::REAL)rcBadge.Height()),
		                   TRUE, FALSE, TRUE, th.TextMuted(), th.FontFamily(),
		                   th.EmSmall(), Gdiplus::FontStyleBold);

		const int nTextLeft = rcBadge.right + 9;
		const int nTextW2 = rd.right - 8 - nTextLeft;
		if (nTextW2 > 20) {
			
			CSkinMgr::DrawText(g, m_notice.docName,
			                   Gdiplus::RectF((Gdiplus::REAL)nTextLeft, (Gdiplus::REAL)(rd.top + 8),
			                                  (Gdiplus::REAL)nTextW2, 17),
			                   FALSE, TRUE, TRUE, th.Text(), th.FontFamily(),
			                   th.EmBody(), Gdiplus::FontStyleRegular);
			if (!m_notice.docMeta.IsEmpty()) {
				CSkinMgr::DrawText(g, m_notice.docMeta,
				                   Gdiplus::RectF((Gdiplus::REAL)nTextLeft, (Gdiplus::REAL)(rd.top + 25),
				                                  (Gdiplus::REAL)nTextW2, 15),
				                   FALSE, TRUE, TRUE, th.TextFaint(), th.FontFamily(),
				                   th.EmSmall(), Gdiplus::FontStyleRegular);
			}
		}
	}

	
	for (size_t k = 0; k < m_noticeFrags.size(); ++k) {
		const Frag& f = m_noticeFrags[k];
		CRect rcf = f.rect;
		rcf.OffsetRect(nOx + nIndent, nOy);
		if (rcf.bottom < 0 || rcf.top > rcClient.Height()) continue;
		if (f.kind == Frag::Kind::HRule) {
			CSkinMgr::FilleRect(g, rcf, f.color, FALSE);
			continue;
		}
		if (f.kind == Frag::Kind::BgBar) {
			CSkinMgr::FilleRect(g, rcf, f.color, FALSE);
			continue;
		}
		if (f.text.IsEmpty()) continue;
		Gdiplus::Font* pFont = CachedFont(f.bold, f.italic, f.mono, f.fontSize);
		if (pFont == NULL) continue;
		Gdiplus::SolidBrush br(f.color);
		Gdiplus::StringFormat fmt;
		fmt.SetFormatFlags(Gdiplus::StringFormatFlagsNoWrap |
		                   Gdiplus::StringFormatFlagsMeasureTrailingSpaces);
		g.DrawString(f.text, f.text.GetLength(), pFont,
		             Gdiplus::PointF((Gdiplus::REAL)rcf.left, (Gdiplus::REAL)rcf.top), &fmt, &br);
		
	}

	
	for (size_t i = 0; i < m_rcNoticeBtn.size() && i < m_notice.actions.size(); ++i) {
		const Notice::Action& a = m_notice.actions[i];
		CRect rcb = m_rcNoticeBtn[i];
		rcb.OffsetRect(nOx, nOy);
		CRect rcd = rcb;
		rcd.right += 1;
		rcd.bottom += 1;
		const Gdiplus::Color clrText = a.primary ? Gdiplus::Color(255, 255, 255, 255) : th.Text();
		const CRect rcdRound(rcd.left, rcd.top, rcd.right, rcd.bottom);
		
		const BOOL bHover = (m_nHoverTurn == kHoverNotice && m_nHoverKind == 3
		                     && m_nHoverIdx == (int)i);
		if (a.primary) {
			CSkinMgr::DrawRoundRect(g, rcdRound, 7.0f, 0, th.Accent(), TRUE,
			                        bHover ? th.AccentHover() : th.Accent());
		} else {
			CSkinMgr::DrawRoundRect(g, rcdRound, 7.0f, 1, th.CardBorder(), TRUE,
			                        bHover ? th.AccentWeak() : th.Surface());
		}
		Gdiplus::RectF rf((Gdiplus::REAL)rcb.left, (Gdiplus::REAL)rcb.top,
		                  (Gdiplus::REAL)rcb.Width(), (Gdiplus::REAL)rcb.Height());
		
		
		
		CSkinMgr::DrawText(g, a.label, rf, TRUE, FALSE, TRUE, clrText,
		                   th.FontFamily(), th.EmBody(), Gdiplus::FontStyleRegular);
	}
}


int TranscriptView::HitNoticeAction(CPoint ptContent) const
{
	if (!m_bHasNotice) {
		return -1;
	}
	const int nOx = kCardMarginX + kCardPadX;
	
	
	const int nTop = m_nNoticeTop + kCardPadY;
	for (size_t i = 0; i < m_rcNoticeBtn.size(); ++i) {
		CRect rcb = m_rcNoticeBtn[i];
		rcb.OffsetRect(nOx, nTop);
		rcb.InflateRect(2, 2);
		if (rcb.PtInRect(ptContent)) {
			return (int)i;
		}
	}
	return -1;
}

void TranscriptView::DrawCard(Gdiplus::Graphics& , const TurnLayout& )
{
	
}





int TranscriptView::LayoutWidth() const
{
	CRect rcClient, rcWin;
	GetClientRect(&rcClient);
	GetWindowRect(&rcWin);
	int n = rcClient.Width();
	





	const int nScr = ::GetSystemMetrics(SM_CXVSCROLL);
	if (nScr > 0 && m_contentH > rcClient.Height() && rcWin.Width() <= rcClient.Width() + 2) {
		n -= nScr;
	}
	return (n > 40) ? n : 40;
}

void TranscriptView::UpdateScrollBar()
{
	CRect rc;
	GetClientRect(&rc);
	SCROLLINFO si;
	si.cbSize = sizeof(si);
	si.fMask = SIF_ALL;
	si.nMin = 0;
	si.nMax = max(0, m_contentH - 1);
	si.nPage = max(1, rc.Height());
	si.nPos = m_scrollY;
	SetScrollInfo(SB_VERT, &si, TRUE);

	const int nMax = max(0, m_contentH - rc.Height());
	if (m_scrollY > nMax) m_scrollY = nMax;
	if (m_scrollY < 0) m_scrollY = 0;

	





	if (m_lastWidth != 0 && rc.Width() != m_lastWidth) {
		LayoutAll();
	}
}

void TranscriptView::SetScroll(int nY)
{
	CRect rc;
	GetClientRect(&rc);
	const int nMax = max(0, m_contentH - rc.Height());
	nY = (nY < 0) ? 0 : ((nY > nMax) ? nMax : nY);
	if (nY != m_scrollY) {
		m_scrollY = nY;
		SetScrollPos(SB_VERT, m_scrollY, TRUE);
		Invalidate(FALSE);
	}
}

void TranscriptView::ScrollToBottom()
{
	
	SetScroll(m_contentH);
}

void TranscriptView::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);
	if (cx != m_lastWidth) {
		LayoutAll();   
	} else {
		UpdateScrollBar();
	}
	Invalidate(FALSE);
}

void TranscriptView::OnVScroll(UINT nSBCode, UINT nPos, CScrollBar*)
{
	CRect rc;
	GetClientRect(&rc);
	int nNew = m_scrollY;
	SCROLLINFO si;
	si.cbSize = sizeof(si);
	si.fMask = SIF_TRACKPOS;
	GetScrollInfo(SB_VERT, &si);
	switch (nSBCode) {
	case SB_LINEUP:   nNew -= 24; break;
	case SB_LINEDOWN: nNew += 24; break;
	case SB_PAGEUP:   nNew -= rc.Height(); break;
	case SB_PAGEDOWN: nNew += rc.Height(); break;
	case SB_TOP:      nNew = 0; break;
	case SB_BOTTOM:   nNew = m_contentH; break;   
	case SB_THUMBTRACK:
	case SB_THUMBPOSITION: nNew = si.nTrackPos; break;
	default: break;
	}
	SetScroll(nNew);
}

BOOL TranscriptView::OnMouseWheel(UINT, short zDelta, CPoint)
{
	SetScroll(m_scrollY - (zDelta / WHEEL_DELTA) * 60);
	return TRUE;
}





CPoint TranscriptView::ToContent(CPoint pt) const
{
	return CPoint(pt.x, pt.y + m_scrollY);
}

CRect TranscriptView::FragScreenRect(const TurnLayout& t, int nFragIdx, int nScrollY) const
{
	if (nFragIdx < 0 || nFragIdx >= (int)t.frags.size()) {
		return CRect(0, 0, 0, 0);
	}
	const Frag& f = t.frags[nFragIdx];
	const BOOL bAsk = (nFragIdx < t.nAskFrags);
	const int nOx = bAsk ? (t.rcAsk.left + kBubblePadX) : (t.rcCard.left + kCardPadX);
	const int nOy = bAsk ? (t.rcAsk.top + kBubblePadY) : (t.rcCard.top + kCardPadY);
	CRect rc = f.rect;
	rc.OffsetRect(nOx, nOy - nScrollY);
	return rc;
}

int TranscriptView::HitTest(CPoint pt) const
{
	const CPoint cpt = ToContent(pt);
	int nBest = -1, nBestDy = INT_MAX;
	int nLine = -1;

	
	
	for (size_t i = 0; i < m_laid.size(); ++i) {
		const TurnLayout& t = m_laid[i];
		for (size_t k = 0; k < t.frags.size(); ++k) {
			const Frag& f = t.frags[k];
			if (f.kind != Frag::Kind::Text || f.charEnd <= f.charStart) continue;
			CRect rc = FragScreenRect(t, (int)k, 0);   
			int dy;
			if (cpt.y < rc.top) dy = rc.top - cpt.y;
			else if (cpt.y > rc.bottom) dy = cpt.y - rc.bottom;
			else dy = 0;
			if (dy < nBestDy) { nBestDy = dy; nLine = (int)(i * 100000 + k); nBest = (int)i; }
		}
	}
	if (nBest < 0) {
		return 0;
	}

	
	const TurnLayout& t = m_laid[nBest];
	const Frag* pPick = NULL;
	int nBestX = INT_MAX;
	size_t nPickIdx = 0;
	for (size_t k = 0; k < t.frags.size(); ++k) {
		const Frag& f = t.frags[k];
		if (f.kind != Frag::Kind::Text || f.charEnd <= f.charStart) continue;
		CRect rc = FragScreenRect(t, (int)k, 0);
		if (cpt.y < rc.top - 8 || cpt.y > rc.bottom + 8) continue;
		if (cpt.x >= rc.left && cpt.x <= rc.right) { pPick = &f; nPickIdx = k; break; }
		const int d = (cpt.x < rc.left) ? (rc.left - cpt.x) : (cpt.x - rc.right);
		if (d < nBestX) { nBestX = d; pPick = &f; nPickIdx = k; }
	}
	if (pPick == NULL) {
		return 0;
	}
	
	
	const int nPickLeft = FragScreenRect(t, (int)nPickIdx, 0).left;

	
	HDC hdc = ::GetDC(GetSafeHwnd());
	if (hdc == NULL) {
		return pPick->charStart;
	}
	Gdiplus::Graphics g(hdc);
	const int n = pPick->text.GetLength();
	int nPrevW = 0, nChosen = n;
	for (int i = 1; i <= n; ++i) {
		const int w = MeasureRun(&g, pPick->text.Left(i), pPick->bold, pPick->italic,
		                         pPick->mono, pPick->fontSize);
		const int nMid = nPickLeft + (nPrevW + w) / 2;
		if (cpt.x < nMid) { nChosen = i - 1; break; }
		nPrevW = w;
	}
	::ReleaseDC(GetSafeHwnd(), hdc);
	return pPick->charStart + nChosen;
}

int TranscriptView::HitAction(const TurnLayout& t, CPoint ptContent, int* pPage) const
{
	if (pPage != NULL) *pPage = 0;
	if (t.rcActions.IsRectEmpty()) {
		return -1;
	}
	const int nOx = t.rcCard.left + kCardPadX;
	const int nOy = t.rcCard.top + kCardPadY;
	for (size_t i = 0; i < t.rcBtn.size(); ++i) {
		CRect rc = t.rcBtn[i];
		rc.OffsetRect(nOx, nOy);
		rc.InflateRect(4, 4);   
		if (rc.PtInRect(ptContent)) {
			return (int)i;
		}
	}
	for (size_t i = 0; i < t.rcPage.size(); ++i) {
		CRect rc = t.rcPage[i];
		rc.OffsetRect(nOx, nOy);
		rc.InflateRect(2, 2);
		if (rc.PtInRect(ptContent)) {
			if (pPage != NULL) *pPage = t.vPageIdx[i];
			return 2;   
		}
	}
	return -1;
}

void TranscriptView::CopyTurn(int nTurn)
{
	if (nTurn < 0 || nTurn >= (int)m_turns.size()) {
		return;
	}
	const TurnText& t = m_turns[nTurn];
	CString s;
	if (!t.ask.IsEmpty()) {
		s += t.ask;
		s += _T("\r\n\r\n");
	}
	s += t.answer;
	if (s.IsEmpty() || !OpenClipboard()) {
		return;
	}
	EmptyClipboard();
	const SIZE_T cb = (s.GetLength() + 1) * sizeof(TCHAR);
	HGLOBAL hMem = ::GlobalAlloc(GMEM_MOVEABLE, cb);
	if (hMem != NULL) {
		void* p = ::GlobalLock(hMem);
		if (p != NULL) {
			memcpy(p, (LPCTSTR)s, cb);
			::GlobalUnlock(hMem);
			::SetClipboardData(CF_UNICODETEXT, hMem);
		}
	}
	CloseClipboard();
}

void TranscriptView::OnLButtonDown(UINT nFlags, CPoint point)
{
	SetFocus();
	SetCapture();
	const int idx = HitTest(point);
	m_selA = m_selB = idx;
	m_ptDown = point;
	m_bDragged = FALSE;
	m_selecting = TRUE;
	Invalidate(FALSE);
	CWnd::OnLButtonDown(nFlags, point);
}

void TranscriptView::OnMouseMove(UINT nFlags, CPoint point)
{
	
	TRACKMOUSEEVENT tme = { 0 };
	tme.cbSize = sizeof(tme);
	tme.dwFlags = TME_LEAVE;
	tme.hwndTrack = GetSafeHwnd();
	::TrackMouseEvent(&tme);

	UpdateHover(point);
	if (m_selecting) {
		
		if (abs(point.x - m_ptDown.x) > kClickSlopPx || abs(point.y - m_ptDown.y) > kClickSlopPx) {
			m_bDragged = TRUE;
		}
		m_selB = HitTest(point);
		Invalidate(FALSE);
	}
	CWnd::OnMouseMove(nFlags, point);
}


void TranscriptView::UpdateHover(CPoint pt)
{
	const CPoint cpt = ToContent(pt);
	int nTurn = kHoverNone, nKind = -1, nIdx = -1;

	const int nNoticeHit = HitNoticeAction(cpt);
	if (nNoticeHit >= 0) {
		nTurn = kHoverNotice;
		nKind = 3;
		nIdx = nNoticeHit;
	} else {
		for (size_t i = 0; i < m_laid.size(); ++i) {
			int nPage = 0;
			const int nHit = HitAction(m_laid[i], cpt, &nPage);
			if (nHit >= 0) {
				nTurn = (int)i;
				nKind = nHit;
				nIdx = (nHit == 2) ? nPage : 0;
				break;
			}
		}
	}

	if (nTurn != m_nHoverTurn || nKind != m_nHoverKind || nIdx != m_nHoverIdx) {
		m_nHoverTurn = nTurn;
		m_nHoverKind = nKind;
		m_nHoverIdx = nIdx;
		Invalidate(FALSE);
	}
}

void TranscriptView::OnMouseLeave()
{
	if (m_nHoverTurn != kHoverNone) {
		m_nHoverTurn = kHoverNone;
		m_nHoverKind = -1;
		m_nHoverIdx = -1;
		Invalidate(FALSE);
	}
	CWnd::OnMouseLeave();
}


BOOL TranscriptView::IsOverClickable(CPoint ptContent) const
{
	if (HitNoticeAction(ptContent) >= 0) {
		return TRUE;
	}
	for (size_t i = 0; i < m_laid.size(); ++i) {
		int nPage = 0;
		if (HitAction(m_laid[i], ptContent, &nPage) >= 0) {
			return TRUE;
		}
	}
	return FALSE;
}

BOOL TranscriptView::OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message)
{
	



	if (nHitTest == HTCLIENT && GetSafeHwnd() != NULL) {
		CPoint pt;
		::GetCursorPos(&pt);
		ScreenToClient(&pt);
		if (IsOverClickable(ToContent(pt))) {
			::SetCursor(::LoadCursor(NULL, IDC_HAND));
			return TRUE;
		}
	}
	return CWnd::OnSetCursor(pWnd, nHitTest, message);
}

void TranscriptView::OnLButtonUp(UINT nFlags, CPoint point)
{
	if (GetCapture() == this) {
		ReleaseCapture();
	}
	m_selecting = FALSE;

	



	if (!m_bDragged) {
		const CPoint cpt = ToContent(point);
		
		const int nNoticeHit = HitNoticeAction(cpt);
		if (nNoticeHit >= 0) {
			if (m_pHost != NULL && nNoticeHit < (int)m_notice.actions.size()) {
				m_pHost->OnTranscriptNoticeAction(m_notice.actions[nNoticeHit].id);
			}
		} else {
			for (size_t i = 0; i < m_laid.size(); ++i) {
				int nPage = 0;
				const int nHit = HitAction(m_laid[i], cpt, &nPage);
				if (nHit == 0) {
					CopyTurn((int)i);
					break;
				}
				if (nHit == 1) {
					if (m_pHost != NULL) m_pHost->OnTranscriptRegenerate((int)i);
					break;
				}
				if (nHit == 2) {
					if (m_pHost != NULL) m_pHost->OnTranscriptJumpToPage(nPage);
					break;
				}
			}
		}
	}
	Invalidate(FALSE);
	CWnd::OnLButtonUp(nFlags, point);
}

CString TranscriptView::GetSelectedText() const
{
	if (m_selA < 0 || m_selB < 0 || m_selA == m_selB) {
		return CString();
	}
	const int lo = min(m_selA, m_selB), hi = max(m_selA, m_selB);
	CString out;
	int curLine = -1;
	for (size_t i = 0; i < m_laid.size(); ++i) {
		const TurnLayout& t = m_laid[i];
		for (size_t k = 0; k < t.frags.size(); ++k) {
			const Frag& f = t.frags[k];
			if (f.kind != Frag::Kind::Text || f.charEnd <= f.charStart) continue;
			if (f.charEnd <= lo) continue;
			if (f.charStart >= hi) break;
			if (curLine != -1 && f.lineIndex != curLine) out += _T("\r\n");
			curLine = f.lineIndex;
			const int a = max(lo, f.charStart) - f.charStart;
			const int b = min(hi, f.charEnd) - f.charStart;
			out += f.text.Mid(a, b - a);
		}
	}
	return out;
}

void TranscriptView::CopySelectionToClipboard()
{
	const CString s = GetSelectedText();
	if (s.IsEmpty()) {
		return;
	}
	if (!OpenClipboard()) {
		return;
	}
	EmptyClipboard();
	const SIZE_T cb = (s.GetLength() + 1) * sizeof(TCHAR);
	HGLOBAL hMem = ::GlobalAlloc(GMEM_MOVEABLE, cb);
	if (hMem != NULL) {
		void* p = ::GlobalLock(hMem);
		if (p != NULL) {
			memcpy(p, (LPCTSTR)s, cb);
			::GlobalUnlock(hMem);
			::SetClipboardData(CF_UNICODETEXT, hMem);
		}
	}
	CloseClipboard();
}

void TranscriptView::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	if (nChar == 'C' && (::GetKeyState(VK_CONTROL) & 0x8000)) {
		CopySelectionToClipboard();
		return;
	}
	CWnd::OnKeyDown(nChar, nRepCnt, nFlags);
}

BOOL TranscriptView::PreTranslateMessage(MSG* pMsg)
{
	




	if (pMsg->message == WM_KEYDOWN && pMsg->wParam == 'C' &&
	    (::GetKeyState(VK_CONTROL) & 0x8000) && GetFocus() == this) {
		if (m_selA >= 0 && m_selB >= 0 && m_selA != m_selB) {
			CopySelectionToClipboard();
			return TRUE;
		}
	}
	return CWnd::PreTranslateMessage(pMsg);
}

} 
