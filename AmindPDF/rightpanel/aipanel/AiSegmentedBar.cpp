#include "pch.h"
#include "AiSegmentedBar.h"

#include "AiIconSet.h"
#include "AiPanelTheme.h"

#include "../../SkinMgr/SkinMgr.h"
#include "../../resource.h"   

namespace aipanel
{

namespace
{
	







	












	struct ItemIcon { UINT nSheet; int nPage; };
	const ItemIcon kItemIcon[SegmentedBar::ITEM_COUNT] = {
		{ IDR_PDF_AI_MENU_ICONS, ICON_AI_MENU_CHAT },        
		{ IDR_PDF_AI_MENU_ICONS, ICON_AI_MENU_TALKPDF },     
		{ IDR_PDF_AI_MENU_ICONS, ICON_AI_MENU_SUMMARIZE },   
		{ IDR_PDF_AI_MENU_ICONS, ICON_AI_MENU_DOCMINDMAP },  
	};

	
	const int kIconOnlyWidth  = 380;

	
	const int kIconSize    = 16;
	const int kIconTextGap = 5;
	const int kItemPadX    = 10;
	const int kItemPadY    = 4;
	
	
	const int kSplitW      = 9;   

	
	int MeasureW(Gdiplus::Graphics& g, const CString& cs, float fEm, int nStyle)
	{
		int w = 0, h = 0;
		CSkinMgr::MeasureText(g, cs, Theme::Get().FontFamily(), fEm, nStyle, w, h);
		return w;
	}
} 

BEGIN_MESSAGE_MAP(SegmentedBar, CWnd)
	ON_WM_PAINT()
	ON_WM_ERASEBKGND()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_MESSAGE(WM_MOUSELEAVE, &SegmentedBar::OnMouseLeave)
	ON_WM_SIZE()
END_MESSAGE_MAP()

SegmentedBar::SegmentedBar()
	: m_pHost(NULL), m_nCurrent(ITEM_CHAT), m_nHover(-1), m_bPressed(FALSE)
	, m_bShowLabels(TRUE), m_bSplitVisible(TRUE), m_nRowH(kIconSize + kItemPadY * 2)
{
	







	static bool s_classRegistered = false;
	LPCTSTR cls = _T("AiSegmentedBar_Class");
	if (!s_classRegistered) {
		WNDCLASS wc = { 0 };
		wc.style         = CS_DBLCLKS | CS_HREDRAW | CS_VREDRAW;
		wc.lpfnWndProc   = ::DefWindowProc;
		wc.hInstance     = AfxGetInstanceHandle();
		wc.hCursor       = ::LoadCursor(NULL, IDC_ARROW);
		wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);   
		wc.lpszClassName = cls;
		if (::RegisterClass(&wc) != 0) {
			s_classRegistered = true;
		}
	}
	if (s_classRegistered) {
		m_csClassName = cls;
	}
}

SegmentedBar::~SegmentedBar() {}

BOOL SegmentedBar::Create(CWnd* pParent, UINT nId)
{
	if (pParent == NULL || m_csClassName.IsEmpty()) {
		return FALSE;
	}
	const BOOL bOk = CWnd::Create(m_csClassName, _T(""), WS_CHILD | WS_VISIBLE,
	                              CRect(0, 0, 0, 0), pParent, nId);
	if (bOk) {
		
		ModifyStyleEx(WS_EX_CLIENTEDGE | WS_EX_STATICEDGE | WS_EX_WINDOWEDGE, 0);
		ModifyStyle(WS_BORDER | WS_DLGFRAME, 0);
	}
	return bOk;
}

void SegmentedBar::SetCurrent(int nIndex)
{
	if (nIndex < 0 || nIndex >= ITEM_COUNT || nIndex == m_nCurrent) {
		return;
	}
	m_nCurrent = nIndex;
	




	Layout();
	if (GetSafeHwnd() != NULL) {
		Invalidate(FALSE);
	}
}

void SegmentedBar::SetLabels(const CString* pLabels, int nCount)
{
	for (int i = 0; i < ITEM_COUNT; ++i) {
		m_labels[i] = (pLabels != NULL && i < nCount) ? pLabels[i] : CString();
	}
	Layout();
	if (GetSafeHwnd() != NULL) {
		Invalidate(FALSE);
	}
}

int SegmentedBar::CalcHeight(int nWidth) const
{
	
	
	(void)nWidth;
	return kIconSize + kItemPadY * 2;
}

void SegmentedBar::Layout()
{
	m_rcItems.assign(ITEM_COUNT, CRect(0, 0, 0, 0));
	m_rcSplit.SetRectEmpty();

	CRect rc;
	GetClientRect(&rc);
	if (rc.IsRectEmpty()) {
		return;
	}

	m_bShowLabels = (rc.Width() >= kIconOnlyWidth);
	m_bSplitVisible = m_bShowLabels;
	m_nRowH = kIconSize + kItemPadY * 2;

	









	int nW[ITEM_COUNT];
	int nTotal = 0;
	CDC* pDC = GetDC();
	if (pDC != NULL) {
		Gdiplus::Graphics g(pDC->GetSafeHdc());
		for (int i = 0; i < ITEM_COUNT; ++i) {
			if (i == m_nCurrent) {
				nW[i] = 0;
				continue;
			}
			nW[i] = kItemPadX * 2 + kIconSize;
			if (m_bShowLabels && !m_labels[i].IsEmpty()) {
				nW[i] += kIconTextGap + MeasureW(g, m_labels[i], Theme::Get().EmBody(),
				                                 Gdiplus::FontStyleRegular);
			}
			nTotal += nW[i];
		}
		ReleaseDC(pDC);
	} else {
		for (int i = 0; i < ITEM_COUNT; ++i) {
			nW[i] = (i == m_nCurrent) ? 0 : (kItemPadX * 2 + kIconSize);
			nTotal += nW[i];
		}
	}

	




	int nLastG1 = -1, nFirstG2 = -1;
	for (int i = 0; i < ITEM_COUNT; ++i) {
		if (i == m_nCurrent) {
			continue;
		}
		if (i < SPLIT_AFTER) {
			nLastG1 = i;
		} else if (nFirstG2 < 0) {
			nFirstG2 = i;
		}
	}
	const BOOL bSplit = m_bSplitVisible && (nLastG1 >= 0) && (nFirstG2 >= 0);
	if (bSplit) {
		nTotal += kSplitW;
	}

	
	const BOOL bEqual = (nTotal > rc.Width());
	int x = rc.left;
	for (int i = 0; i < ITEM_COUNT; ++i) {
		if (i == m_nCurrent) {
			continue;
		}
		const int nItemW = bEqual ? (rc.Width() / 3) : nW[i];
		m_rcItems[i] = CRect(x, rc.top, x + nItemW, rc.top + m_nRowH);
		x += nItemW;
		if (bSplit && i == nLastG1) {
			const int yMid = rc.top + m_nRowH / 2;
			m_rcSplit = CRect(x + 4, yMid - kIconSize / 2, x + 5, yMid + kIconSize / 2);
			x += kSplitW;
		}
	}
}

int SegmentedBar::HitTest(CPoint pt) const
{
	for (int i = 0; i < (int)m_rcItems.size(); ++i) {
		if (m_rcItems[i].PtInRect(pt)) {
			
			return (i == m_nCurrent) ? -1 : i;
		}
	}
	return -1;
}

void SegmentedBar::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);
	Layout();
}

BOOL SegmentedBar::OnEraseBkgnd(CDC* )
{
	return TRUE;   
}

void SegmentedBar::OnPaint()
{
	CPaintDC dc(this);
	CRect rcClient;
	GetClientRect(&rcClient);
	if (rcClient.IsRectEmpty()) {
		return;
	}
	Layout();

	
	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(&dc, rcClient.Width(), rcClient.Height());
	memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);

	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	g.SetTextRenderingHint(Gdiplus::TextRenderingHintClearTypeGridFit);

	const Theme& th = Theme::Get();

	











	memDC.FillSolidRect(0, 0, rcClient.Width(), rcClient.Height(), th.DlgBg().ToCOLORREF());
	
	CSkinMgr::FilleRect(g, rcClient, th.DlgBg(), FALSE);

	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	pWinDC->Attach(memDC.GetSafeHdc());

	for (int i = 0; i < ITEM_COUNT; ++i) {
		const CRect& rcItem = m_rcItems[i];
		if (rcItem.IsRectEmpty()) {
			continue;
		}
		const BOOL bCurrent = (i == m_nCurrent);
		const BOOL bHover = (i == m_nHover);

		









		








		{
			CRect rcPill = rcItem;
			rcPill.DeflateRect(3, 1);
			if (rcPill.Width() > 4 && rcPill.Height() > 4) {
				const float fR = (float)rcPill.Height() / 2.0f;
				if (bCurrent) {
					CSkinMgr::DrawRoundRect(g, rcPill, fR, 1, th.CardBorder(), TRUE, th.Surface());
				} else if (bHover) {
					CSkinMgr::DrawRoundRect(g, rcPill, fR, 1, th.CardBorder(), TRUE, th.AccentWeak());
				} else {
					
					CSkinMgr::DrawRoundRect(g, rcPill, fR, 1, th.Sep(), TRUE, th.Neutral());
				}
			}
		}

		const BOOL bHasLabel = m_bShowLabels && !m_labels[i].IsEmpty();
		int nTextW = 0;
		if (bHasLabel) {
			nTextW = MeasureW(g, m_labels[i], th.EmBody(), Gdiplus::FontStyleRegular);
		}
		
		const int nContentW = kIconSize + (bHasLabel ? kIconTextGap + nTextW : 0);
		int x = rcItem.left + (rcItem.Width() - nContentW) / 2;
		if (x < rcItem.left + 2) {
			x = rcItem.left + 2;   
		}
		const int yIcon = rcItem.top + (rcItem.Height() - kIconSize) / 2;

		IconSet::Draw(pWinDC,
		              IconSet::Get().GetFrom(kItemIcon[i].nSheet, kItemIcon[i].nPage, kIconSize),
		              x, yIcon);

		if (bHasLabel) {
			




			const BOOL bEnabled = (IsWindowEnabled() != FALSE);
			Gdiplus::Color clr = bCurrent ? th.Text() : th.TextMuted();
			if (!bEnabled) {
				clr = th.TextFaint();
			}
			Gdiplus::RectF rf((Gdiplus::REAL)(x + kIconSize + kIconTextGap), (Gdiplus::REAL)rcItem.top,
			                  (Gdiplus::REAL)nTextW, (Gdiplus::REAL)rcItem.Height());
			CSkinMgr::DrawText(g, m_labels[i], rf, FALSE, TRUE, TRUE,
			                   clr, th.FontFamily(), th.EmBody(),
			                   bCurrent ? Gdiplus::FontStyleBold : Gdiplus::FontStyleRegular);
		}
	}

	if (m_bSplitVisible && !m_rcSplit.IsRectEmpty()) {
		CSkinMgr::FilleRect(g, m_rcSplit, th.Sep(), FALSE);
	}

	pWinDC->Release();
	










	::SelectClipRgn(dc.GetSafeHdc(), NULL);
	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
}

void SegmentedBar::OnLButtonDown(UINT nFlags, CPoint point)
{
	m_bPressed = TRUE;
	SetCapture();
	CWnd::OnLButtonDown(nFlags, point);
}

void SegmentedBar::OnLButtonUp(UINT nFlags, CPoint point)
{
	if (m_bPressed) {
		ReleaseCapture();
		m_bPressed = FALSE;
		const int nHit = HitTest(point);
		if (nHit >= 0 && m_pHost != NULL) {
			m_pHost->OnSegmentClick(nHit);
		}
	}
	CWnd::OnLButtonUp(nFlags, point);
}

void SegmentedBar::OnMouseMove(UINT nFlags, CPoint point)
{
	const int nHit = HitTest(point);
	if (nHit != m_nHover) {
		m_nHover = nHit;
		Invalidate(FALSE);
	}
	
	TRACKMOUSEEVENT tme;
	tme.cbSize = sizeof(TRACKMOUSEEVENT);
	tme.dwFlags = TME_LEAVE;
	tme.hwndTrack = m_hWnd;
	tme.dwHoverTime = 0;
	::TrackMouseEvent(&tme);
	CWnd::OnMouseMove(nFlags, point);
}

LRESULT SegmentedBar::OnMouseLeave(WPARAM, LPARAM)
{
	if (m_nHover != -1) {
		m_nHover = -1;
		Invalidate(FALSE);
	}
	return 0;
}

} 
