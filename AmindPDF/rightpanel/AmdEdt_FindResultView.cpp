#include "pch.h"
#include "AmdEdt_FindResultView.h"
#include "../AmindPDFDoc.h"
#include "../AmindPDF.h"
#include "../rightpanel.h"
#include "../navviews/searchview.h"
#include "../pdfview.h"
#include "../annots/module_annots.h"
#include "../ui_style.h"
#include "../SkinMgr/SkinMgr.h"

IMPLEMENT_DYNCREATE(CAmdEdt_FindResultView, CView)

BEGIN_MESSAGE_MAP(CAmdEdt_FindResultView, CView)
	ON_WM_CREATE()
	ON_WM_CLOSE()
	ON_WM_DESTROY()
	ON_WM_SIZE()
	ON_WM_LBUTTONUP()
	ON_WM_LBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_WM_RBUTTONDOWN()
	ON_WM_RBUTTONUP()
	ON_WM_MOUSEWHEEL()
	ON_WM_TIMER()
	ON_WM_VSCROLL()
	ON_WM_ERASEBKGND()
	
	
	ON_MESSAGE(WM_MOUSELEAVE, OnMouseLeave)
	ON_MESSAGE(WM_MOUSEHOVER, OnMouseHover)
	ON_MESSAGE(WM_USR_ADDRESULT_ITEM, OnUserAddFindResultItem)
END_MESSAGE_MAP()

CAmdEdt_FindResultView::CAmdEdt_FindResultView()
{
	m_pSearchThread = NULL;
	m_bSerchCancel = FALSE;
	m_iVisItemStart = -1;
	m_iVisItemEnd = -1;
	m_pCurHoveringItem = NULL;
	m_pLBtnDownItem = NULL;
	m_bCase = FALSE;
	m_bWord = FALSE;
	m_bComments = FALSE;
}
CAmdEdt_FindResultView::~CAmdEdt_FindResultView()
{

}
_FindResult_Item_::~_FindResult_Item_() {
	int nRects = m_lsRects.GetSize();
	for (int i = 0; i < nRects; i++) {
		PDSDK_FloatRect* pRect = m_lsRects.GetAt(i);
		if (pRect) {
			delete pRect;
		}
	}

	int nLines = m_lsShowLines.GetSize();
	for (int i = 0; i < nLines; i++) {
		_ShowLineInfo* pLine = m_lsShowLines[i];
		if (pLine) {
			delete pLine;
		}
	}
}
void _FindResult_Item_::CalcShowInfo(CDC* pDC, CFont* pFont, int MaxWidth, const CString& csFind) {
	int nLines = m_lsShowLines.GetSize();
	if (nLines > 0) {
		return;
	}
	CString csCon = m_csAbstractText;
	csCon.MakeLower();
	CString csSrch = csFind;
	csSrch.MakeLower();

	CRect rcLine;
	CFont* pOldFont = pDC->SelectObject(pFont);
	pDC->DrawText(m_csAbstractText, rcLine, DT_LEFT | DT_CALCRECT | DT_NOPREFIX);
	int nW = rcLine.Width();
	if (nW <= MaxWidth) {
		_ShowLineInfo* pInfo = new _ShowLineInfo;
		pInfo->iStartChar = 0;
		pInfo->iEndChar = m_csAbstractText.GetLength() - 1;
		int iStart = 0;
		int iPos = csCon.Find(csSrch, iStart);
		if (iPos >= 0) {
			iStart = iPos;
			while (iStart < csCon.GetLength()) {
				_MatchTextInfo_InShowLine_* pMatchInfo = new _MatchTextInfo_InShowLine_;
				pMatchInfo->iMatchStart = iStart;
				pMatchInfo->iMatchEnd = iStart + csSrch.GetLength() - 1;
				pInfo->m_lsMachInfos.Add(pMatchInfo);

				iStart = iPos + csSrch.GetLength();
				if (iStart >= csCon.GetLength()) {
					break;
				}
				iPos = csCon.Find(csSrch, iStart);
				if (iPos <= 0) {
					break;
				}
			}
		}
		m_lsShowLines.Add(pInfo);
	}
	else {
		
		CTypedPtrArray <CPtrArray, _MatchTextInfo_InShowLine_*> lsMachInfos;
		int iFindStart = 0;
		int iPos = csCon.Find(csSrch, iFindStart);
		if (iPos >= 0) {
			iFindStart = iPos;
			while (iFindStart < csCon.GetLength()) {
				_MatchTextInfo_InShowLine_* pMatchInfo = new _MatchTextInfo_InShowLine_;
				pMatchInfo->iMatchStart = iFindStart;
				pMatchInfo->iMatchEnd = iFindStart + csSrch.GetLength() - 1;
				lsMachInfos.Add(pMatchInfo);

				iFindStart = iPos + csSrch.GetLength();
				if (iFindStart >= csCon.GetLength()) {
					break;
				}
				iPos = csCon.Find(csSrch, iFindStart);
				if (iPos <= 0) {
					break;
				}
			}
		}

		
		int iStart = 0;
		int iSplitAt = 0;
		while (iStart < m_csAbstractText.GetLength()) {
			int count = iSplitAt - iStart + 1;
			CString cs = m_csAbstractText.Mid(iStart, count);
			CRect rcSub;
			pDC->DrawText(cs, rcSub, DT_LEFT | DT_CALCRECT | DT_NOPREFIX);
			if (rcSub.Width() >= MaxWidth) {
				
				int iBreakAt = iSplitAt;
				while (iBreakAt > iStart) {
					iBreakAt--;
					if (iBreakAt == iStart || iBreakAt < 0) {
						break;
					}
					wchar_t ch = m_csAbstractText[iBreakAt];
					if (ch == L' ' || ch == L',' || ch == L'.' || ch == L'?' || ch == L':'
						|| ch == L'!' || ch == L';' || ch == L'，' || ch == L'。'
						|| ch == L'？' || ch == L'！' || ch == L'：') {
						break;
					}
				}
				if (iBreakAt == iStart) {
					_ShowLineInfo* pInfo = new _ShowLineInfo;
					pInfo->iStartChar = iStart;
					pInfo->iEndChar = iSplitAt - 1;
					m_lsShowLines.Add(pInfo);
					
					int nFindMatchs = lsMachInfos.GetSize();
					for (int i = 0; i < nFindMatchs; i++) {
						_MatchTextInfo_InShowLine_* pMatchInfo = lsMachInfos.GetAt(i);
						if (pMatchInfo) {
							if (pMatchInfo->iMatchStart >= pInfo->iStartChar
								&& pMatchInfo->iMatchEnd <= pInfo->iEndChar) {
								_MatchTextInfo_InShowLine_* pCopy = new _MatchTextInfo_InShowLine_;
								pCopy->iMatchStart = pMatchInfo->iMatchStart - pInfo->iStartChar;
								pCopy->iMatchEnd = pMatchInfo->iMatchEnd - pInfo->iStartChar;
								pInfo->m_lsMachInfos.Add(pCopy);
								continue;
							}
							if ((pInfo->iStartChar >= pMatchInfo->iMatchStart
								&& pInfo->iStartChar <= pMatchInfo->iMatchEnd)
								||(pInfo->iEndChar >= pMatchInfo->iMatchStart
									&& pInfo->iEndChar <= pMatchInfo->iMatchEnd)) {

								_MatchTextInfo_InShowLine_* pCopy = new _MatchTextInfo_InShowLine_;
								pCopy->iMatchStart = pMatchInfo->iMatchStart - pInfo->iStartChar;
								if (pInfo->iEndChar >= pMatchInfo->iMatchStart
									&& pInfo->iEndChar <= pMatchInfo->iMatchEnd) {
									pCopy->iMatchEnd = pInfo->iEndChar - pInfo->iStartChar;
								}
								else {
									pCopy->iMatchEnd = pMatchInfo->iMatchEnd - pInfo->iStartChar;
								}
								
								pInfo->m_lsMachInfos.Add(pCopy);
							}
						}
					}


					iStart = iSplitAt;
				}
				else if (iBreakAt > iStart) {
					_ShowLineInfo* pInfo = new _ShowLineInfo;
					pInfo->iStartChar = iStart;
					pInfo->iEndChar = iBreakAt;
					m_lsShowLines.Add(pInfo);
					

					int nFindMatchs = lsMachInfos.GetSize();
					for (int i = 0; i < nFindMatchs; i++) {
						_MatchTextInfo_InShowLine_* pMatchInfo = lsMachInfos.GetAt(i);
						if (pMatchInfo) {
							if (pMatchInfo->iMatchStart >= pInfo->iStartChar
								&& pMatchInfo->iMatchEnd <= pInfo->iEndChar) {
								_MatchTextInfo_InShowLine_* pCopy = new _MatchTextInfo_InShowLine_;
								pCopy->iMatchStart = pMatchInfo->iMatchStart - pInfo->iStartChar;
								pCopy->iMatchEnd = pMatchInfo->iMatchEnd - pInfo->iStartChar;
								pInfo->m_lsMachInfos.Add(pCopy);
								continue;
							}
							if ((pInfo->iStartChar >= pMatchInfo->iMatchStart
								&& pInfo->iStartChar <= pMatchInfo->iMatchEnd)
								|| (pInfo->iEndChar >= pMatchInfo->iMatchStart
									&& pInfo->iEndChar <= pMatchInfo->iMatchEnd)) {

								_MatchTextInfo_InShowLine_* pCopy = new _MatchTextInfo_InShowLine_;
								pCopy->iMatchStart = pMatchInfo->iMatchStart - pInfo->iStartChar;
								if (pInfo->iEndChar >= pMatchInfo->iMatchStart
									&& pInfo->iEndChar <= pMatchInfo->iMatchEnd) {
									pCopy->iMatchEnd = pInfo->iEndChar - pInfo->iStartChar;
								}
								else {
									pCopy->iMatchEnd = pMatchInfo->iMatchEnd - pInfo->iStartChar;
								}

								pInfo->m_lsMachInfos.Add(pCopy);
							}
						}
					}

					
					iStart = iBreakAt + 1;

				}
			}
			iSplitAt++;
			if (iSplitAt >= m_csAbstractText.GetLength()) {
				_ShowLineInfo* pInfo = new _ShowLineInfo;
				pInfo->iStartChar = iStart;
				pInfo->iEndChar = m_csAbstractText.GetLength() - 1;
				m_lsShowLines.Add(pInfo);
				


				int nFindMatchs = lsMachInfos.GetSize();
				for (int i = 0; i < nFindMatchs; i++) {
					_MatchTextInfo_InShowLine_* pMatchInfo = lsMachInfos.GetAt(i);
					if (pMatchInfo) {
						if (pMatchInfo->iMatchStart >= pInfo->iStartChar
							&& pMatchInfo->iMatchEnd <= pInfo->iEndChar) {
							_MatchTextInfo_InShowLine_* pCopy = new _MatchTextInfo_InShowLine_;
							pCopy->iMatchStart = pMatchInfo->iMatchStart - pInfo->iStartChar;
							pCopy->iMatchEnd = pMatchInfo->iMatchEnd - pInfo->iStartChar;
							pInfo->m_lsMachInfos.Add(pCopy);
							continue;
						}
						if ((pInfo->iStartChar >= pMatchInfo->iMatchStart
							&& pInfo->iStartChar <= pMatchInfo->iMatchEnd)
							|| (pInfo->iEndChar >= pMatchInfo->iMatchStart
								&& pInfo->iEndChar <= pMatchInfo->iMatchEnd)) {

							_MatchTextInfo_InShowLine_* pCopy = new _MatchTextInfo_InShowLine_;
							pCopy->iMatchStart = pMatchInfo->iMatchStart - pInfo->iStartChar;
							if (pInfo->iEndChar >= pMatchInfo->iMatchStart
								&& pInfo->iEndChar <= pMatchInfo->iMatchEnd) {
								pCopy->iMatchEnd = pInfo->iEndChar - pInfo->iStartChar;
							}
							else {
								pCopy->iMatchEnd = pMatchInfo->iMatchEnd - pInfo->iStartChar;
							}

							pInfo->m_lsMachInfos.Add(pCopy);
						}
					}
				}


				break;

			}
		}
		
		int nFindMatchs = lsMachInfos.GetSize();
		for (int i = 0; i < nFindMatchs; i++) {
			_MatchTextInfo_InShowLine_* pMatchInfo = lsMachInfos.GetAt(i);
			if (pMatchInfo) {
				delete pMatchInfo;
			}
		}
		lsMachInfos.RemoveAll();
	}

	pDC->SelectObject(pOldFont);
}

void _FindResult_Item_::Draw(CDC* pDC, CFont* pFont, BOOL bInVisPage, BOOL bHilight, int line_space, int xOffset, int yOffset)
{
	CRect rcItem = m_rect;
	rcItem.OffsetRect(xOffset, yOffset);
	
	

	Gdiplus::Graphics g(pDC->GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	Color clrBorder = bHilight ? CSkinMgr::Get()->m_clrNavSearchResultItemBorderHovering : CSkinMgr::Get()->m_clrNavSearchResultItemBorderNormal;
	CSkinMgr::DrawRoundRect(g, rcItem, 6, 1, clrBorder, TRUE, CSkinMgr::Get()->m_clrNavSearchResultItemBg);

	int xStart = rcItem.left + 8;
	int yStart = rcItem.top;
	int nInnerOffsetY = 0;
	if (m_nLinesHeight < rcItem.Height()) {
		nInnerOffsetY = (rcItem.Height() - m_nLinesHeight) / 2;
		yStart += nInnerOffsetY;
	}
	int nLines = m_lsShowLines.GetSize();
	for (int i = 0; i < nLines; i++) {
		_ShowLineInfo* pLine = m_lsShowLines[i];
		if (pLine) {
			CRect rc;
			DrawLine(pLine, pDC, pFont, bInVisPage, xStart, yStart, rc);
			yStart = rc.bottom + line_space;
		}
	}
}
void _FindResult_Item_::DrawLine(const _ShowLineInfo* pLineInfo, CDC* pDC, CFont* pFont, BOOL bInVisPage,
	int xStart, int yStart, CRect& rcOut)
{
	int nChars = pLineInfo->iEndChar - pLineInfo->iStartChar + 1;
	if (nChars <= 0) {
		return;
	}
	

	CFont* pOldFont = pDC->SelectObject(pFont);

	CString csLine = m_csAbstractText.Mid(pLineInfo->iStartChar, nChars);
	CRect rcCalc;
	pDC->DrawText(csLine, rcCalc, DT_LEFT | DT_CALCRECT | DT_NOPREFIX | DT_SINGLELINE);

	rcCalc.OffsetRect(xStart, yStart);
	COLORREF clr = pDC->SetTextColor(CSkinMgr::Get()->m_clrText61.ToCOLORREF());
	pDC->DrawText(csLine, rcCalc, DT_LEFT | DT_NOPREFIX | DT_SINGLELINE);
	rcOut = rcCalc;

	COLORREF clrHilight = CSkinMgr::Get()->m_clrNavSearchResultTextHilight.ToCOLORREF();
	int nMatechs = pLineInfo->m_lsMachInfos.GetSize();
	for (int i = 0; i < nMatechs; i++) {
		_MatchTextInfo_InShowLine_* pMatch = pLineInfo->m_lsMachInfos.GetAt(i);
		if (pMatch) {
			int nChars = pMatch->iMatchEnd - pMatch->iMatchStart + 1;
			if (nChars > 0) {
				CString csMatch = csLine.Mid(pMatch->iMatchStart, nChars);
				
				if (bInVisPage) {
					clrHilight = RGB(255, 0, 0);
				}
				COLORREF clr_old = pDC->SetTextColor(clrHilight);
				CString csPrevPart = csLine.Left(pMatch->iMatchStart);
				CRect rcPrev;
				pDC->DrawText(csPrevPart, rcPrev, DT_LEFT | DT_NOPREFIX | DT_CALCRECT | DT_SINGLELINE);
				CRect rcText = rcCalc;
				rcText.left += rcPrev.Width();
				pDC->DrawText(csMatch, rcText, DT_LEFT | DT_NOPREFIX | DT_SINGLELINE);

				pDC->SetTextColor(clr_old);
			}
			
		}
	}
	pDC->SetTextColor(clr);
	pDC->SelectObject(pOldFont);
}

static UINT _FindThreadProc(LPVOID param)
{
	CAmdEdt_FindResultView* pView = (CAmdEdt_FindResultView*)param;
	CAmindPDFDoc* pAmdDoc = pView->GetAmdEdtDoc();
	if (NULL == pAmdDoc) {
		return 0;
	}
	CString csFind = pView->GetFindWhat();
	BOOL bCase = FALSE; BOOL bWord = FALSE; BOOL bComments = FALSE;
	pView->GetFindFlags(bCase, bWord, bComments);
	int nPages = pAmdDoc->GetPageCount();
	for (int i = 0; i < nPages; i++) {
		if (pView->IsSearchingCanceled()) {
			return 1;
		}

		pView->SearchInPage(i, csFind, bCase, bWord, bComments);
	}
	return 1;
}

void CAmdEdt_FindResultView::StartSearch(const CString& csFind, BOOL bCase, BOOL bWord, BOOL bComments)
{
	CancelSearch();
	m_bSerchCancel = FALSE;
	ClearResults();
	Invalidate();
	m_iVisItemStart = -1;
	m_iVisItemEnd = -1;
	SetScrollPos(SB_VERT, 0);

	m_csFind = csFind;
	m_csFind.TrimLeft();
	m_csFind.TrimRight();
	m_bCase = bCase;
	m_bWord = bWord;
	m_bComments = bComments;
	m_pSearchThread = ::AfxBeginThread(_FindThreadProc, this);
}
void CAmdEdt_FindResultView::CancelSearch()
{
	m_bSerchCancel = TRUE;
	if (m_pSearchThread) {
		WaitForSingleObject(m_pSearchThread->m_hThread, INFINITE);   
		TerminateThread(m_pSearchThread->m_hThread, 0);
		m_pSearchThread = NULL;
	}
	ClearResults();
}
void CAmdEdt_FindResultView::ClearResults()
{
	int nItems = m_lsFindItems.GetSize();
	for (int i = 0; i < nItems; i++) {
		_FindResult_Item_* pItem = m_lsFindItems[i];
		if (pItem) {
			delete pItem;
		}
	}
	m_lsFindItems.RemoveAll();
	m_iVisItemStart = m_iVisItemEnd = -1;
}

int CAmdEdt_FindResultView::WaitAndGetResultCount(int nMs)
{
	
	
	
	
	DWORD dwStart = GetTickCount();
	int nLast = -1;
	int nStable = 0;
	for (;;) {
		MSG msg;
		while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE)) {
			TranslateMessage(&msg);
			DispatchMessage(&msg);
		}
		int nNow = (int)m_lsFindItems.GetSize();
		int nElapsed = (int)(GetTickCount() - dwStart);
		if (nNow == nLast) {
			nStable++;
		}
		else {
			nLast = nNow;
			nStable = 0;
		}
		if (nElapsed >= nMs) {
			break;
		}
		if (nElapsed >= 800 && nStable >= 5) {
			break;
		}
		Sleep(20);
	}
	return (int)m_lsFindItems.GetSize();
}

LRESULT CAmdEdt_FindResultView::OnUserAddFindResultItem(WPARAM wParam, LPARAM lParam)
{
	_FindResult_Item_* pItem = (_FindResult_Item_*)lParam;
	AddSearchedItem(pItem);
	return 1;
}
BOOL CAmdEdt_FindResultView::SearchInPage(int iPage, const CString csFind, BOOL bCase, BOOL bWord, BOOL bComments)
{
	if (NULL == m_pAmdEdtDoc) {
		return FALSE;
	}
	IPDF_Document* pPDDoc = m_pAmdEdtDoc->GetPDDoc();
	if (NULL == pPDDoc) {
		return FALSE;
	}

	IPDF_Page* pPage = pPDDoc->GetPage(iPage);
	if (NULL == pPage) {
		return FALSE;
	}
	if (!pPage->IsParsed()) {
		pPage->ParseContent();
	}


	IPDF_PageText* pPageText = pPage->GetPageText();
	if (NULL == pPageText) {
		return FALSE;
	}
	if (!pPageText->IsParsed()) {
		pPageText->ParseText();
	}

	int nFlag = 0;
	if (bCase) nFlag |= PDFFIND_MATCHCASE;
	if (bWord) nFlag |= PDFFIND_MATCHWHOLEWORD;
	int nFind = pPageText->FindFirst(csFind, nFlag, 0);
	while (nFind > 0) {
		nFind = pPageText->FindNext();
		if (nFind > 0) {
			if (IsSearchingCanceled()) {
				break;
			}
			_FindResult_Item_* pItem = new _FindResult_Item_;
			pItem->m_iPage = iPage;
			int nRects = pPageText->GetMatchedTextRectCount();
			
			for (int i = 0; i < nRects; i++) {
				PDSDK_FloatRect* pRect = new PDSDK_FloatRect;
				pPageText->GetMatchedTextRect(i, pRect);
				pItem->m_lsRects.Add(pRect);
			}

			int start = pPageText->GetCurFindOrder();
			
			
			pItem->m_csAbstractText = pPageText->GetTextAbstract_Unicode(start, 30);
			pItem->m_csAbstractText.Replace(L"\r\n", L" ");

			this->PostMessage(WM_USR_ADDRESULT_ITEM, 0, (LPARAM)pItem);
			
		}


	}
	pPageText->Release();
	

	if (bComments) {
		if (m_pAmdEdtDoc) {
			iAmdEdt_PageView* pPageView = m_pAmdEdtDoc->GetPageView(iPage);
			if (pPageView) {
				IPDF_AnnotList* pList = pPageView->GetAnnotList();
				if (pList) {
					int nAnnots = pList->Count();
					for (int i = 0; i < nAnnots; i++) {
						IPDF_Annot* pAnnot = pList->GetAnnot(i);
						if (pAnnot && pAnnot->GetType() != ANNOT_TYPE_POPUP
							&& pAnnot->GetType() != ANNOT_TYPE_LINK) {
							CString csCon = pAnnot->GetContents();
							if (csCon.Find(csFind) >= 0) {
								_FindResult_Item_* pItem = new _FindResult_Item_;
								pItem->m_iPage = iPage;
								pItem->m_csAbstractText = csCon;
								pItem->m_csAbstractText.Replace(L"\r\n", L" ");
								pItem->m_AnnotHandler = pAnnot->GetAnnotHandler();
								this->PostMessage(WM_USR_ADDRESULT_ITEM, 0, (LPARAM)pItem);
							}

						}
					}
				}
			}
		}
		
	}
	pPage->Release();
	return TRUE;
}
void CAmdEdt_FindResultView::AddSearchedItem(_FindResult_Item_* pItem)
{
	int xStart = 12;
	int yStart = 12;
	int nSpace = 24;
	int nItems = m_lsFindItems.GetSize();
	if (nItems > 0) {
		_FindResult_Item_* pLastItem = m_lsFindItems[nItems - 1];
		if (pLastItem) {
			yStart = pLastItem->m_rect.bottom + nSpace;
		}
	}
	if (IsSearchingCanceled()) {
		return;
	}
	
	CRect rcClient;
	this->GetClientRect(rcClient);
	int nMaxWidth = rcClient.Width() - 12 - 12;
	CDC* pDC = this->GetDC();
	pItem->CalcShowInfo(pDC, &m_fontResult, nMaxWidth, m_csFind);

	if (IsSearchingCanceled()) {
		return;
	}

	int line_space = 12;
	int height = 0;
	CFont* pFont = pDC->SelectObject(&m_fontResult);
	int nLines = pItem->m_lsShowLines.GetSize();
	for (int i = 0; i < nLines; i++) {
		if (IsSearchingCanceled()) {
			break;
		}

		_ShowLineInfo* pLine = pItem->m_lsShowLines[i];
		int nChars = pLine->iEndChar - pLine->iStartChar + 1;
		CRect rcLine;
		CString csLine = pItem->m_csAbstractText.Mid(pLine->iStartChar, nChars);
		pDC->DrawText(csLine, rcLine, DT_LEFT | DT_NOPREFIX | DT_SINGLELINE | DT_CALCRECT);
		height += rcLine.Height();
		if (i < nLines - 1) {
			height += line_space;
		}
	}
	int margin = 4;
	CRect rcItem(xStart + margin, yStart + margin, 
		xStart + margin + nMaxWidth + margin, yStart + margin + height + margin);
	if (rcItem.Height() < FINDITEM_MAXHEIGHT) {
		rcItem.bottom = rcItem.top + FINDITEM_MAXHEIGHT;
	}
	pItem->m_rect = rcItem;
	pItem->m_nLinesHeight = height;

	pDC->SelectObject(pFont);
	this->ReleaseDC(pDC);

	m_lsFindItems.Add(pItem);

	if (-1 == m_iVisItemStart) {
		m_iVisItemStart = 0;
	}
	if (rcItem.bottom <= rcClient.bottom) {
		m_iVisItemEnd = m_lsFindItems.GetSize() - 1;
		this->Invalidate();
	}
	else {
	
		
		SetScrolls();
	}
	

}

void CAmdEdt_FindResultView::SetScrolls()
{
	int nItems = m_lsFindItems.GetSize();
	if (nItems == 0) {
		return;
	}
	CRect rect;
	GetClientRect(&rect);
	unsigned long nCanvasWidth = rect.Width();
	unsigned long nCanvasHeight = m_lsFindItems[nItems-1]->m_rect.bottom;
	
	SCROLLINFO scrollinfo;
	scrollinfo.cbSize = sizeof(SCROLLINFO);
	if (rect.Width() >= nCanvasWidth)
	{
		EnableScrollBar(SB_HORZ, ESB_DISABLE_BOTH);
		GetClientRect(&rect);
		scrollinfo.fMask = SIF_PAGE | SIF_RANGE | SIF_POS;
		scrollinfo.nMin = 0;
		scrollinfo.nMax = int(nCanvasWidth);
		scrollinfo.nPos = GetScrollPos(SB_HORZ);
		scrollinfo.nPage = rect.right + 1;
		SetScrollInfo(SB_HORZ, &scrollinfo, TRUE);
	}
	else
	{
		EnableScrollBar(SB_HORZ, ESB_ENABLE_BOTH);
		GetClientRect(&rect);
		scrollinfo.fMask = SIF_PAGE | SIF_RANGE | SIF_POS;
		scrollinfo.nMin = 0;
		scrollinfo.nMax = int(nCanvasWidth);
		scrollinfo.nPos = GetScrollPos(SB_HORZ);
		scrollinfo.nPage = rect.right + 1;
		SetScrollInfo(SB_HORZ, &scrollinfo, TRUE);
	}
	if (rect.Height() >= nCanvasHeight)
	{
		EnableScrollBar(SB_VERT, ESB_DISABLE_BOTH);
		GetClientRect(&rect);
		scrollinfo.fMask = SIF_PAGE | SIF_RANGE | SIF_POS;
		scrollinfo.nMin = 0;
		scrollinfo.nMax = int(rect.Height());
		scrollinfo.nPos = GetScrollPos(SB_VERT);
		scrollinfo.nPage = rect.right + 1;
		SetScrollInfo(SB_VERT, &scrollinfo, TRUE);

	}
	else
	{
		EnableScrollBar(SB_VERT, ESB_ENABLE_BOTH);
		GetClientRect(&rect);
		scrollinfo.fMask = SIF_PAGE | SIF_RANGE | SIF_POS;
		scrollinfo.nMin = 0;

		scrollinfo.nMax = int(nCanvasHeight);
		scrollinfo.nPos = GetScrollPos(SB_VERT);
		scrollinfo.nPage = rect.bottom + 1;
		SetScrollInfo(SB_VERT, &scrollinfo, TRUE);
	}





}
void CAmdEdt_FindResultView::CalcLayoutSize(int& width, int& height)
{

}
void CAmdEdt_FindResultView::OnInitialUpdate()
{
	CView::OnInitialUpdate();

	
}
void CAmdEdt_FindResultView::OnDraw(CDC* pDC)
{

	CRect rcClient;
	this->GetClientRect(&rcClient);

	CDC memDC;
	memDC.CreateCompatibleDC(pDC);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(pDC, rcClient.Width(), rcClient.Height());
	memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);
	
	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	CSkinMgr::FilleRect(g, rcClient, CSkinMgr::Get()->m_clrNavViewBg);

	int top = rcClient.top + 1;
	GraphicsPath path;
	path.AddLine((float)rcClient.left, (float)top, (float)rcClient.right, (float)top);
	Pen penBorder(CSkinMgr::Get()->m_clrNavBarBorder, 1);
	g.DrawPath(&penBorder, &path);

	

	int nItems = m_lsFindItems.GetSize();
	if (m_iVisItemStart >= 0 && nItems > 0) {
		int nOldPos = GetScrollPos(SB_VERT);
		
		for (int i = m_iVisItemStart; i <= m_iVisItemEnd; i++) {
			_FindResult_Item_* pItem = m_lsFindItems.GetAt(i);
			if (pItem) {
				BOOL bHilight = pItem == m_pCurHoveringItem;
				pItem->Draw(&memDC, &m_fontResult, FALSE, bHilight, 12, 0, -nOldPos);
			}
		}
	}
	

	pDC->BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	memDC.DeleteDC();


}
BOOL CAmdEdt_FindResultView::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;
}

int CAmdEdt_FindResultView::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CView::OnCreate(lpCreateStruct) == -1)
		return -1;
	
	m_fontResult.CreateFont(16, 0, 0, 0, FW_NORMAL, FALSE, FALSE, 0,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, CSkinMgr::Get()->m_csFontMain);
	return 0;
}
void CAmdEdt_FindResultView::OnClose()
{
	CView::OnClose();
}
void CAmdEdt_FindResultView::OnDestroy()
{
	CancelSearch();

	if (m_fontResult.GetSafeHandle()) {
		m_fontResult.DeleteObject();
	}
	CView::OnDestroy();
}

void CAmdEdt_FindResultView::OnSize(UINT nType, int cx, int cy)
{
	CView::OnSize(nType, cx, cy);

	if (0 == cx || 0 == cy) {
		return;
	}

	CRect rcClient;
	this->GetClientRect(&rcClient);

}

_FindResult_Item_* CAmdEdt_FindResultView::HitTestItem(const CPoint& point)
{
	int nItems = m_lsFindItems.GetSize();
	if (nItems == 0) {
		return NULL;
	}
	int iStart = m_iVisItemStart;
	if (iStart < 0) {
		iStart = 0;
	}
	int iEnd = m_iVisItemEnd;
	if (iEnd < 0 || iEnd >= nItems) {
		iEnd = nItems-1;
	}
	int xOffset = GetScrollPos(SB_HORZ);
	int yOffset = GetScrollPos(SB_VERT);
	for (int i = iStart; i <= iEnd; i++) {
		_FindResult_Item_* pItem = m_lsFindItems[i];
		if (pItem) {
			CRect rcItem = pItem->m_rect;
			rcItem.OffsetRect(-xOffset, -yOffset);
			if (rcItem.PtInRect(point)) {
				return pItem;
			}
		}
	}
	return NULL;
}

void CAmdEdt_FindResultView::OnLButtonDown(UINT nFlags, CPoint point)
{
	m_pLBtnDownItem = HitTestItem(point);
	CWnd::OnLButtonDown(nFlags, point);
}


void CAmdEdt_FindResultView::OnLButtonUp(UINT nFlags, CPoint point)
{
	if (m_pLBtnDownItem) {
		_FindResult_Item_* pItem = HitTestItem(point);
		if (m_pLBtnDownItem == pItem) {
			CAmdEdt_NavSearchingView* pParent = (CAmdEdt_NavSearchingView*)this->GetParent();
			if (pParent) {
				if (pItem->m_AnnotHandler) {
					iAmdEdt_PageView* pPageView = pParent->GetAmdEdtDoc()->GetPageView(pItem->m_iPage);
					if (pPageView) {
						pParent->m_pPDFView->GotoPage(pItem->m_iPage);
						IPDF_AnnotList* pList = pPageView->GetAnnotList();
						if (pList) {
							int nAnnots = pList->Count();
							for (int i = 0; i < nAnnots; i++) {
								IPDF_Annot* pAnnot = pList->GetAnnot(i);
								if (pAnnot && pAnnot->GetAnnotHandler() == pItem->m_AnnotHandler) {
									CStringA csType = GetAnnotHanlderParamTypes(pAnnot->GetType());
									m_pAmdEdtDoc->ClearSelection();
									CAmdEdt_AnnotHandlerParam param(pAnnot, pPageView);
									param.SetSelType(csType);
									m_pAmdEdtDoc->AddSelection(&param);
									pPageView->GetContainView()->InvalidateView();
								}
							}
						}
					}
					


				}else if (pItem->m_lsRects.GetSize() > 0) {
					
					PDSDK_FloatRect rcLine;
					int nRects = pItem->m_lsRects.GetSize();
					for (int i = 0; i < nRects; i++) {
						PDSDK_FloatRect* rc = pItem->m_lsRects[i];
						if (i == 0) {
							rcLine = *rc;
							continue;
						}

						float rcCenterY = rc->top + rc->Height() / 2;
						float rcLineY = rcLine.top + rcLine.Height() / 2;
						BOOL bNewLine = rcCenterY < rcLine.bottom || rc->left < rcLine.right;
						if (bNewLine) {
							break;
						}
						else {
							PDSDK_FloatRect rcUnion = rcLine;
							rcUnion.left = min(rcLine.left, rc->left);
							rcUnion.right = max(rcLine.right, rc->right);
							rcUnion.top = max(rcLine.top, rc->top);
							rcUnion.bottom = min(rcLine.bottom, rc->bottom);
							rcLine = rcUnion;

						}
					}
					pParent->m_pPDFView->GotoPage(pItem->m_iPage, &rcLine);
				}
				
			}

		}
	}
	m_pLBtnDownItem = NULL;
	CWnd::OnLButtonUp(nFlags, point);
}
void CAmdEdt_FindResultView::OnMouseMove(UINT nFlags, CPoint point)
{
	CWnd::OnMouseMove(nFlags, point);
	::SetCursor(::LoadCursor(NULL, IDC_ARROW));
	if (0 == (CBS_TRACKING & m_uStatus)) {
		TRACKMOUSEEVENT tme;
		tme.cbSize = sizeof(tme);
		tme.hwndTrack = m_hWnd;
		tme.dwFlags = TME_LEAVE | TME_HOVER;
		tme.dwHoverTime = 1;
		if (_TrackMouseEvent(&tme)) {
			m_uStatus |= CBS_TRACKING;
		}
		else {
			m_uStatus &= (~CBS_TRACKING);
		}
	}
	_FindResult_Item_* pItem = HitTestItem(point);
	if (pItem != m_pCurHoveringItem) {
		m_pCurHoveringItem = pItem;
		this->Invalidate();
	}
}

BOOL CAmdEdt_FindResultView::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{
	int nCurPos = GetScrollPos(SB_VERT);
	SetScrollPos(SB_VERT, nCurPos - zDelta);
	CRect rcClient;
	GetClientRect(rcClient);
	if (zDelta > 0) {
			
		int nItems = m_lsFindItems.GetSize();
		if (m_iVisItemStart >= 0 && nItems > 0) {
			BOOL bFind = FALSE;
			for (int i = m_iVisItemStart; i >= 0; i--) {
				_FindResult_Item_* pItem = m_lsFindItems[i];
				if (pItem) {
					CRect rcItem = pItem->m_rect;
					rcItem.OffsetRect(0, -nCurPos);
					CRect rcInter;
					rcInter.IntersectRect(rcItem, rcClient);
					if (!rcInter.IsRectEmpty()) {
						m_iVisItemStart = i;
						bFind = TRUE;
					}
					else {
						if (bFind) {
							m_iVisItemStart = i;
							break;
						}
					}
				}
			}
			for (int i = m_iVisItemEnd; i >= 0; i--) {
				_FindResult_Item_* pItem = m_lsFindItems[i];
				if (pItem) {
					CRect rcItem = pItem->m_rect;
					rcItem.OffsetRect(0, -nCurPos);
					CRect rcInter;
					rcInter.IntersectRect(rcItem, rcClient);
					if (!rcInter.IsRectEmpty()) {
						m_iVisItemEnd = i;
						break;
					}
				}
			}
		}
		
	}
	else {
		
		int nItems = m_lsFindItems.GetSize();
		if (m_iVisItemStart >= 0 && nItems > 0) {
			for (int i = m_iVisItemStart; i < nItems; i++) {
				_FindResult_Item_* pItem = m_lsFindItems[i];
				if (pItem) {
					CRect rcItem = pItem->m_rect;
					rcItem.OffsetRect(0, -nCurPos);
					CRect rcInter;
					rcInter.IntersectRect(rcItem, rcClient);
					if (!rcInter.IsRectEmpty()) {
						m_iVisItemStart = i;
						break;
					}
				}
			}
			BOOL bFind = FALSE;
			for (int i = m_iVisItemEnd; i < nItems; i++) {
				_FindResult_Item_* pItem = m_lsFindItems[i];
				if (pItem) {
					CRect rcItem = pItem->m_rect;
					rcItem.OffsetRect(0, -nCurPos);
					CRect rcInter;
					rcInter.IntersectRect(rcItem, rcClient);
					if (!rcInter.IsRectEmpty()) {
						m_iVisItemEnd = i;
						bFind = TRUE;
					}
					else {
						if (bFind) {
							m_iVisItemEnd = i;
							break;
						}
					}
				}
			}
		}
		

	}
	this->Invalidate();
	
	return TRUE;
}
void CAmdEdt_FindResultView::OnRButtonDown(UINT nFlags, CPoint point)
{
	

}
void CAmdEdt_FindResultView::OnRButtonUp(UINT nFlags, CPoint point)
{
	
	











}
LRESULT CAmdEdt_FindResultView::OnMouseLeave(WPARAM wParam, LPARAM lParam)
{
	m_uStatus &= (~CBS_OVER);
	m_uStatus &= (~CBS_TRACKING);
	
	if (m_pCurHoveringItem) {
		m_pCurHoveringItem = NULL;
		Invalidate();
	}

	return 0;
}
LRESULT CAmdEdt_FindResultView::OnMouseHover(WPARAM wParam, LPARAM lParam)
{

	CWnd::OnMouseLeave();
	return 0;
}

void CAmdEdt_FindResultView::OnTimer(UINT_PTR nIDEvent)
{

	CView::OnTimer(nIDEvent);
}
void CAmdEdt_FindResultView::OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	SCROLLINFO scrollinfo;
	scrollinfo.cbSize = sizeof(SCROLLINFO);
	scrollinfo.fMask = SIF_ALL;
	GetScrollInfo(SB_VERT, &scrollinfo);
	
	CRect rcClient;
	GetClientRect(&rcClient);

	int nOffset = 0;
	int nOldPos = GetScrollPos(SB_VERT);
	BOOL bUpdateView = TRUE;
	switch (nSBCode) {
	case SB_LINEDOWN:
		nOffset = FINDITEM_MAXHEIGHT;
		break;
	case SB_LINEUP:
		nOffset = -FINDITEM_MAXHEIGHT;
		break;
	case SB_PAGEDOWN:
		
		nOffset = rcClient.Height();
		break;
	case SB_PAGEUP:
		
		nOffset = -rcClient.Height();
		break;
	case SB_BOTTOM:

		break;

	case SB_TOP:

		break;
	case SB_THUMBTRACK:
	{
		nOffset = scrollinfo.nTrackPos - nOldPos;
		break;
	}
	case SB_THUMBPOSITION:
	{
		nOffset = scrollinfo.nTrackPos - nOldPos;
		break;
	}
	default:
		break;
	}
	int nCurPos = nOldPos + nOffset;
	if (nOffset != 0) {
		SetScrollPos(SB_VERT, nCurPos);

		if (nOffset < 0) {
			
			int nItems = m_lsFindItems.GetSize();

			BOOL bFind = FALSE;
			for (int i = m_iVisItemStart; i >= 0; i--) {
				_FindResult_Item_* pItem = m_lsFindItems[i];
				if (pItem) {
					CRect rcItem = pItem->m_rect;
					rcItem.OffsetRect(0, -nCurPos);
					CRect rcInter;
					rcInter.IntersectRect(rcItem, rcClient);
					if (!rcInter.IsRectEmpty()) {
						m_iVisItemStart = i;
						bFind = TRUE;
					}
					else {
						if (bFind) {
							break;
						}
					}
				}
			}
			for (int i = m_iVisItemEnd; i >= 0; i--) {
				_FindResult_Item_* pItem = m_lsFindItems[i];
				if (pItem) {
					CRect rcItem = pItem->m_rect;
					rcItem.OffsetRect(0, -nCurPos);
					CRect rcInter;
					rcInter.IntersectRect(rcItem, rcClient);
					if (!rcInter.IsRectEmpty()) {
						m_iVisItemEnd = i;
						break;
					}
				}
			}
		}
		else {
			
			int nItems = m_lsFindItems.GetSize();

			for (int i = m_iVisItemStart; i < nItems; i++) {
				_FindResult_Item_* pItem = m_lsFindItems[i];
				if (pItem) {
					CRect rcItem = pItem->m_rect;
					rcItem.OffsetRect(0, -nCurPos);
					CRect rcInter;
					rcInter.IntersectRect(rcItem, rcClient);
					if (!rcInter.IsRectEmpty()) {
						m_iVisItemStart = i;
						break;
					}
				}
			}
			BOOL bFind = FALSE;
			for (int i = m_iVisItemEnd; i < nItems; i++) {
				_FindResult_Item_* pItem = m_lsFindItems[i];
				if (pItem) {
					CRect rcItem = pItem->m_rect;
					rcItem.OffsetRect(0, -nCurPos);
					CRect rcInter;
					rcInter.IntersectRect(rcItem, rcClient);
					if (!rcInter.IsRectEmpty()) {
						m_iVisItemEnd = i;
						bFind = TRUE;
					}
					else {
						if (bFind) {
							break;
						}
					}
				}
			}

		}
		this->Invalidate();
	}

	








	
	
	
}