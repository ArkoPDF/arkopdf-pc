#include "pch.h"
#include "tool_media.h"

#include "../internalSDK/iAmdEdt_Names.h"
#include "../resource.h"
#include "../PDSDK/include/ipdf_annots.h"
#include "../PDSDK/include/ipdf_page.h"
#include "annot_undo.h"

static const int MEDIA_MIN_DRAG = 4;	

CAmdEdt_MediaAnnotTool::CAmdEdt_MediaAnnotTool(const char* pszName, BOOL bAudio)
	: m_pApp(NULL)
	, m_pszName(pszName)
	, m_bAudio(bAudio)
	, m_bTempSource(FALSE)
	, m_pPoster(NULL)
	, m_pCurPageView(NULL)
	, m_pCreatingAnnot(NULL)
	, m_bCommitted(FALSE)
	, m_bLbtnDown(FALSE)
{
	m_rcCur.SetRectEmpty();
}

CAmdEdt_MediaAnnotTool::~CAmdEdt_MediaAnnotTool()
{
	ResetPending();
	if (NULL != m_pPoster) {
		m_pPoster->Release();
		m_pPoster = NULL;
	}
}

void CAmdEdt_MediaAnnotTool::Init(iAmdEdt_App* pApp)
{
	m_pApp = pApp;
	if (m_pApp) {
		m_pApp->RegisterDocumentEvent(this);
	}
}






void CAmdEdt_MediaAnnotTool::OnDocDidClose(iAmdEdt_Document* pDoc)
{
	if (NULL == m_pCurPageView) {
		return;		
	}
	if (NULL != pDoc && m_pCurPageView->GetDocument() != pDoc) {
		return;		
	}
	Cancel(NULL);	
	m_pCurPageView = NULL;
	m_bLbtnDown = FALSE;
	m_rcCur.SetRectEmpty();
	ResetPending();
}

void CAmdEdt_MediaAnnotTool::Destroy()
{
	Cancel(NULL);
	ResetPending();
}

const char* CAmdEdt_MediaAnnotTool::GetName()
{
	return m_pszName;
}

BOOL CAmdEdt_MediaAnnotTool::SetPending(const CString& csPath,
                                        const CAmdMediaInfo& info,
                                        IPDF_DIBitmap* pPoster,
                                        BOOL bTempSource)
{
	ResetPending();
	if (csPath.IsEmpty() || !info.bOk) {
		if (NULL != pPoster) {
			pPoster->Release();
		}
		return FALSE;
	}
	m_csPath = csPath;
	m_info = info;
	m_pPoster = pPoster;
	m_bTempSource = bTempSource;
	m_bCommitted = FALSE;

	
	m_csMime = m_bAudio ? "audio/mp4" : "video/mp4";
	if (csPath.Right(4).CompareNoCase(_T(".mp3")) == 0) {
		m_csMime = "audio/mpeg";
	}
	return TRUE;
}

void CAmdEdt_MediaAnnotTool::OnActivate(int )
{
	
}

void CAmdEdt_MediaAnnotTool::OnDeactivate(iAmdEdt_Tool* )
{
	m_bLbtnDown = FALSE;
	m_pCurPageView = NULL;
	m_rcCur.SetRectEmpty();
	
	Cancel(NULL);
	ResetPending();
}

int CAmdEdt_MediaAnnotTool::OnLButtonDown(iAmdEdt_PageView* pPageView,
                                          UINT , const CPoint& point)
{
	if (NULL == pPageView || m_csPath.IsEmpty()) {
		return FALSE;
	}
	m_pCurPageView = pPageView;
	m_bLbtnDown = TRUE;
	m_ptStart = point;
	m_rcCur.SetRectEmpty();
	return TRUE;
}

void CAmdEdt_MediaAnnotTool::FitAspect(CRect& rcView) const
{
	if (m_bAudio || m_info.nWidth <= 0 || m_info.nHeight <= 0) {
		return;	
	}
	const float fVideoAspect = (float)m_info.nWidth / (float)m_info.nHeight;
	int nW = rcView.Width();
	int nH = rcView.Height();
	if (nW <= 0 || nH <= 0) {
		return;
	}
	const float fRectAspect = (float)nW / (float)nH;
	int nNewW = nW;
	int nNewH = nH;
	if (fRectAspect > fVideoAspect) {
		nNewW = (int)(nH * fVideoAspect + 0.5f);	
	}
	else {
		nNewH = (int)(nW / fVideoAspect + 0.5f);	
	}
	if (nNewW < 1) nNewW = 1;
	if (nNewH < 1) nNewH = 1;
	const int nCx = (rcView.left + rcView.right) / 2;
	const int nCy = (rcView.top + rcView.bottom) / 2;
	rcView.left = nCx - nNewW / 2;
	rcView.right = rcView.left + nNewW;
	rcView.top = nCy - nNewH / 2;
	rcView.bottom = rcView.top + nNewH;
}

BOOL CAmdEdt_MediaAnnotTool::EnsureAnnot(iAmdEdt_PageView* pPageView, const CRect& rcView)
{
	if (NULL != m_pCreatingAnnot) {
		return TRUE;
	}
	if (NULL == pPageView) {
		return FALSE;
	}
	IPDF_Page* pPage = pPageView->GetPDPage();
	if (NULL == pPage) {
		return FALSE;
	}
	IPDF_AnnotList* pList = pPage->LoadAnnotList();
	if (NULL == pList) {
		return FALSE;
	}

	PDSDK_FloatRect rc(rcView.left, rcView.bottom, rcView.right, rcView.top);
	pPageView->ViewToPDF(rcView, rc);
	rc.Normalize();
	if (rc.Width() < 1.f || rc.Height() < 1.f) {
		return FALSE;
	}

	IPDF_Annot* pAnnot = PDSDK_AddRichMediaAnnot(pList, &rc, m_csPath,
	                                             m_csMime, m_bAudio);
	if (NULL == pAnnot) {
		return FALSE;
	}
	m_pCreatingAnnot = pAnnot;

	if (NULL != m_pPoster) {
		int nSet = PDSDK_SetRichMediaPoster(pAnnot, m_pPoster);
#ifdef _DEBUG
		{
			wchar_t szTmp[MAX_PATH] = {0};
			GetTempPathW(MAX_PATH, szTmp);
			wcscat_s(szTmp, L"arkomedia_player.log");
			FILE* fp = _wfopen(szTmp, L"a");
			if (NULL != fp) {
				fprintf(fp, "ensure poster set=%d\n", nSet);
				fclose(fp);
			}
		}
#endif
		m_pPoster->Release();
		m_pPoster = NULL;	
	}
	
	DeleteTempSource();
	return TRUE;
}

int CAmdEdt_MediaAnnotTool::OnMouseMove(iAmdEdt_PageView* pPageView,
                                        UINT , const CPoint& point)
{
	if (!m_bLbtnDown || m_pCurPageView != pPageView) {
		return FALSE;
	}
	HCURSOR hCursor = ::LoadCursor(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDC_CURSOR_CROSS));
	::SetCursor(hCursor);
	::DestroyCursor(hCursor);

	int dx = abs(point.x - m_ptStart.x);
	int dy = abs(point.y - m_ptStart.y);
	if (dx < MEDIA_MIN_DRAG && dy < MEDIA_MIN_DRAG) {
		return TRUE;	
	}

	CRect rcVisible;
	pPageView->GetVisibleRect(rcVisible);
	CPoint pt = point;
	if (pt.x < rcVisible.left) pt.x = rcVisible.left;
	if (pt.x > rcVisible.right) pt.x = rcVisible.right;
	if (pt.y < rcVisible.top) pt.y = rcVisible.top;
	if (pt.y > rcVisible.bottom) pt.y = rcVisible.bottom;

	CRect rcCur(m_ptStart.x, m_ptStart.y, pt.x, pt.y);
	rcCur.NormalizeRect();
	FitAspect(rcCur);
	m_rcCur = rcCur;
	
	
	pPageView->GetContainView()->InvalidateView();
	return TRUE;
}

int CAmdEdt_MediaAnnotTool::OnDraw(iAmdEdt_PageView* pPageView, HDC hDC)
{
	if (!m_bLbtnDown || m_pCurPageView != pPageView || m_rcCur.IsRectEmpty()
		|| NULL == hDC) {
		return FALSE;
	}
	HPEN hPen = ::CreatePen(PS_DOT, 1, RGB(0, 120, 215));
	HGDIOBJ hOldPen = ::SelectObject(hDC, hPen);
	HGDIOBJ hOldBrush = ::SelectObject(hDC, ::GetStockObject(NULL_BRUSH));
	::Rectangle(hDC, m_rcCur.left, m_rcCur.top, m_rcCur.right, m_rcCur.bottom);
	::SelectObject(hDC, hOldBrush);
	::SelectObject(hDC, hOldPen);
	::DeleteObject(hPen);
	return TRUE;
}

int CAmdEdt_MediaAnnotTool::OnLButtonUp(iAmdEdt_PageView* pPageView,
                                        UINT , const CPoint& point)
{
	if (!m_bLbtnDown || m_pCurPageView != pPageView) {
		return FALSE;
	}
	m_bLbtnDown = FALSE;

	CRect rcCur = m_rcCur;
	int dx = abs(point.x - m_ptStart.x);
	int dy = abs(point.y - m_ptStart.y);
	if (rcCur.IsRectEmpty() || (dx < MEDIA_MIN_DRAG && dy < MEDIA_MIN_DRAG)) {
		
		int nW = 0, nH = 0;
		if (!m_bAudio && m_info.nWidth > 0 && m_info.nHeight > 0) {
			nW = 320;
			nH = (int)(320.0f * m_info.nHeight / m_info.nWidth + 0.5f);
		}
		else {
			nW = 72;
			nH = 72;
		}
		rcCur.SetRect(m_ptStart.x - nW / 2, m_ptStart.y - nH / 2,
		              m_ptStart.x - nW / 2 + nW, m_ptStart.y - nH / 2 + nH);
	}
	m_rcCur = rcCur;

	if (!EnsureAnnot(pPageView, rcCur)) {
		Cancel(pPageView);
		ResetPending();
		m_pCurPageView = NULL;
		if (NULL != m_pApp) {
			m_pApp->SetCurTool(TNAME_HAND, TRUE);
		}
		return TRUE;
	}

	
	PDSDK_FloatRect rcPdf(rcCur.left, rcCur.bottom, rcCur.right, rcCur.top);
	pPageView->ViewToPDF(rcCur, rcPdf);
	rcPdf.Normalize();
	m_pCreatingAnnot->SetRect(&rcPdf);

	iAmdEdt_Document* pDoc = pPageView->GetDocument();
	int index = -1;
	if (NULL != pDoc) {
		iAmdEdt_PageView* pCur = pDoc->GetCurPageView(&index);
		if (pCur != pPageView) {
			index = -1;	
		}
	}
	Commit(pPageView, index);

	m_pCurPageView = NULL;
	m_rcCur.SetRectEmpty();
	ResetPending();
	if (NULL != m_pApp) {
		m_pApp->SetCurTool(TNAME_HAND, TRUE);
	}
	return TRUE;
}

BOOL CAmdEdt_MediaAnnotTool::Commit(iAmdEdt_PageView* pPageView, int index)
{
	if (NULL == m_pCreatingAnnot || NULL == pPageView) {
		return FALSE;
	}
	iAmdEdt_Document* pDoc = pPageView->GetDocument();
	IPDF_Page* pPage = pPageView->GetPDPage();
	if (NULL == pDoc || NULL == pPage) {
		return FALSE;
	}

	if (index >= 0) {
		void* page_handler = pPage->GetHandler();
		CAmdEdt_AnnotUndo_Create* pUndoItem = new CAmdEdt_AnnotUndo_Create(
			pDoc, index, page_handler, m_pCreatingAnnot->GetAnnotHandler(), NULL);
		pDoc->GetUndo()->AddItem(pUndoItem);
	}

	pDoc->SetChanged(TRUE);
	DWORD dwFlag = pPageView->GetModifyFlags();
	pPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_ANNOTS);
	pPageView->GetContainView()->OnAddAnnot(pPageView, m_pCreatingAnnot);
	pPageView->GetContainView()->InvalidateView();

	m_bCommitted = TRUE;
	m_pCreatingAnnot = NULL;	
	return TRUE;
}

void CAmdEdt_MediaAnnotTool::Cancel(iAmdEdt_PageView* pPageView)
{
	if (NULL != m_pCreatingAnnot && !m_bCommitted) {
		iAmdEdt_PageView* pv = pPageView ? pPageView : m_pCurPageView;
		IPDF_Page* pPage = pv ? pv->GetPDPage() : NULL;
		IPDF_AnnotList* pList = pPage ? pPage->LoadAnnotList() : NULL;
		if (NULL != pList) {
			pList->RemoveAnnot(m_pCreatingAnnot);
		}
		if (pv && pv->GetContainView()) {
			pv->GetContainView()->InvalidateView();
		}
	}
	m_pCreatingAnnot = NULL;
}

void CAmdEdt_MediaAnnotTool::DeleteTempSource()
{
	if (m_bTempSource && !m_csPath.IsEmpty()) {
		AmdMediaDeleteTempFile(m_csPath);
	}
	m_bTempSource = FALSE;
}

void CAmdEdt_MediaAnnotTool::ResetPending()
{
	DeleteTempSource();
	if (NULL != m_pPoster) {
		m_pPoster->Release();
		m_pPoster = NULL;
	}
	m_csPath.Empty();
	m_csMime.Empty();
	m_info = CAmdMediaInfo();
	m_bCommitted = FALSE;
}

int CAmdEdt_MediaAnnotTool::IsProcessing()
{
	return m_bLbtnDown ? TRUE : FALSE;
}

int CAmdEdt_MediaAnnotTool::OnRButtonUp(iAmdEdt_PageView* pPageView,
                                        UINT , const CPoint& )
{
	
	Cancel(pPageView);
	ResetPending();
	m_bLbtnDown = FALSE;
	m_pCurPageView = NULL;
	m_rcCur.SetRectEmpty();
	if (NULL != m_pApp) {
		m_pApp->SetCurTool(TNAME_HAND, TRUE);
	}
	return TRUE;
}
