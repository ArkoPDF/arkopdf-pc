#include "pch.h"
#include "redact_tool.h"
#include "redact_engine.h"
#include "redact_theme.h"

#include "../internalSDK/iAmdEdt_Names.h"
#include "../PDSDK/include/ipdf_pagetext.h"
#include "../PDSDK/include/ipdf_pageobject.h"

#include <vector>
#include <algorithm>

static void _BuildRedactLineBoxes(IPDF_PageText* pPageText, int iStart, int iEnd,
	std::vector<PDSDK_FloatRect>& arrLineBoxs)
{
	if (NULL == pPageText) {
		return;
	}
	if (iStart > iEnd) {
		std::swap(iStart, iEnd);
	}
	int nCharBox = pPageText->CountSelectedCharBox(iStart, iEnd);
	PDSDK_FloatRect rcLine;
	BOOL bHasLine = FALSE;
	for (int i = 0; i < nCharBox; i++) {
		PDSDK_FloatRect rc;
		if (!pPageText->GetSelectedCharBox(i, &rc)) {
			continue;
		}
		if (rc.Width() < 0.1f || rc.Height() < 0.1f) {
			continue;
		}
		if (!bHasLine) {
			rcLine = rc;
			bHasLine = TRUE;
			continue;
		}

		float rcCenterY = rc.top + rc.Height() / 2;
		float rcLineY = rcLine.top + rcLine.Height() / 2;
		BOOL bNewLine = rcCenterY < rcLine.bottom || rc.left < (rcLine.right - 2.0f);
		if (bNewLine) {
			arrLineBoxs.push_back(rcLine);
			rcLine = rc;
		}
		else {
			rcLine.left = min(rcLine.left, rc.left);
			rcLine.right = max(rcLine.right, rc.right);
			rcLine.top = max(rcLine.top, rc.top);
			rcLine.bottom = min(rcLine.bottom, rc.bottom);
		}
	}
	if (bHasLine) {
		arrLineBoxs.push_back(rcLine);
	}
}

CAmdEdt_RedactTool::CAmdEdt_RedactTool()
	: m_pApp(NULL)
	, m_pCurPageView(NULL)
	, m_bLbtnDown(FALSE)
	, m_bProcessing(FALSE)
	, m_bTextMode(FALSE)
	, m_nStartCaret(-1)
{
	m_rcCur.SetRectEmpty();
}

CAmdEdt_RedactTool::~CAmdEdt_RedactTool()
{
}

void CAmdEdt_RedactTool::Init(iAmdEdt_App* pApp)
{
	m_pApp = pApp;
}

void CAmdEdt_RedactTool::Destroy()
{
}

const char* CAmdEdt_RedactTool::GetName()
{
	return TNAME_REDACT;
}

void CAmdEdt_RedactTool::OnActivate(int bPersistent)
{
	if (NULL == m_pApp) {
		return;
	}
	iAmdEdt_Document* pDoc = m_pApp->GetCurDoc();
	if (pDoc) {
		pDoc->ClearSelection();
	}
}

void CAmdEdt_RedactTool::OnDeactivate(iAmdEdt_Tool* pWillActiveTool)
{
	if (m_pCurPageView) {
		m_pCurPageView->SetSelText(-1, -1, FALSE);
	}
	m_pCurPageView = NULL;
	m_bLbtnDown = FALSE;
	m_bProcessing = FALSE;
	m_bTextMode = FALSE;
	m_nStartCaret = -1;
	m_rcCur.SetRectEmpty();
}

int CAmdEdt_RedactTool::OnLButtonDown(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point)
{
	if (NULL == pPageView || NULL == pPageView->GetDocument()) {
		return 0;
	}

	m_pCurPageView = pPageView;
	m_ptStart = point;
	m_ptEnd = point;
	m_rcCur.SetRectEmpty();
	m_bLbtnDown = TRUE;
	m_bProcessing = TRUE;
	m_bTextMode = FALSE;
	m_nStartCaret = -1;

	
	BOOL bForceRect = (::GetKeyState(VK_MENU) & 0x8000) != 0;
	if (!bForceRect) {
		IPDF_PageText* pPageText = pPageView->GetPageText();
		if (pPageText) {
			if (!pPageText->IsParsed()) {
				pPageText->ParseText();
			}
			PDSDK_FloatPoint pt;
			pPageView->ViewToPDF(point, pt);
			int iCaret = pPageText->GetCaret(&pt, 4.0f, 4.0f);
			if (iCaret >= 0) {
				m_bTextMode = TRUE;
				m_nStartCaret = iCaret;
				iAmdEdt_Tool* pSelTool = m_pApp ? m_pApp->GetTool(TNAME_SELECTTEXT) : NULL;
				if (pSelTool) {
					pSelTool->NeedSetCursor(FALSE);
					pSelTool->OnLButtonDown(pPageView, nFlags, point);
					pSelTool->NeedSetCursor(TRUE);
				}
			}
		}
	}

	if (!m_bTextMode && pPageView->GetContainView()) {
		pPageView->GetContainView()->InvalidateView();
	}
	return TRUE;
}

int CAmdEdt_RedactTool::OnMouseMove(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point)
{
	::SetCursor(::LoadCursor(NULL, IDC_CROSS));

	if (!m_bLbtnDown || NULL == m_pCurPageView || m_pCurPageView != pPageView) {
		return FALSE;
	}

	m_ptEnd = point;
	if (m_bTextMode) {
		iAmdEdt_Tool* pSelTool = m_pApp ? m_pApp->GetTool(TNAME_SELECTTEXT) : NULL;
		if (pSelTool) {
			pSelTool->NeedSetCursor(FALSE);
			pSelTool->OnMouseMove(pPageView, nFlags, point);
			pSelTool->NeedSetCursor(TRUE);
		}
		return TRUE;
	}

	m_rcCur = CRect(m_ptStart, point);
	m_rcCur.NormalizeRect();
	if (pPageView->GetContainView()) {
		pPageView->GetContainView()->InvalidateView();
	}
	return TRUE;
}

int CAmdEdt_RedactTool::OnLButtonUp(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point)
{
	if (!m_bLbtnDown) {
		return FALSE;
	}

	m_ptEnd = point;
	BOOL bTextMode = m_bTextMode;
	m_bLbtnDown = FALSE;
	m_bProcessing = FALSE;

	if (bTextMode) {
		iAmdEdt_Tool* pSelTool = m_pApp ? m_pApp->GetTool(TNAME_SELECTTEXT) : NULL;
		if (pSelTool) {
			pSelTool->NeedSetCursor(FALSE);
			pSelTool->OnLButtonUp(pPageView, nFlags, point);
			pSelTool->NeedSetCursor(TRUE);
		}
		if (pPageView->GetContainView()) {
			pPageView->GetContainView()->HideSelTextToolPane();
		}

		int iStart = -1, iEnd = -1;
		pPageView->GetSelText(iStart, iEnd);
		if (iStart >= 0 && iEnd >= 0 && iStart != iEnd) {
			CreateMarksFromSelection(pPageView, iStart, iEnd);
		}
		else {
			int dx = abs(point.x - m_ptStart.x);
			int dy = abs(point.y - m_ptStart.y);
			if (dx >= 4 || dy >= 4) {
				CreateMarkFromRect(pPageView, CRect(m_ptStart, point));
			}
		}
		pPageView->SetSelText(-1, -1, FALSE);
	}
	else {
		int dx = abs(point.x - m_ptStart.x);
		int dy = abs(point.y - m_ptStart.y);
		if (dx >= 4 || dy >= 4) {
			CreateMarkFromRect(pPageView, CRect(m_ptStart, point));
		}
	}

	if (pPageView->GetContainView()) {
		pPageView->GetContainView()->InvalidateView();
	}

	m_bTextMode = FALSE;
	m_nStartCaret = -1;
	m_rcCur.SetRectEmpty();
	m_ptStart = CPoint(-1, -1);
	m_ptEnd = CPoint(-1, -1);
	return TRUE;
}

int CAmdEdt_RedactTool::OnLButtonDblClk(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point)
{
	if (NULL == pPageView) {
		return FALSE;
	}
	IPDF_Page* pPage = pPageView->GetPDPage();
	if (NULL == pPage) {
		return FALSE;
	}

	PDSDK_FloatPoint pt;
	pPageView->ViewToPDF(point, pt);
	IPDF_PageObject* pObj = pPage->GetPageObject(&pt);
	if (pObj && pObj->GetType() == PDF_PAGEOBJ_IMAGE) {
		PDSDK_FloatRect rc;
		pObj->GetBBox(&rc);
		rc.Normalize();
		CAmdEdt_RedactEngine::CreateMark(pPageView, rc);
		if (pPageView->GetContainView()) {
			pPageView->GetContainView()->InvalidateView();
		}
		return TRUE;
	}
	return FALSE;
}

int CAmdEdt_RedactTool::OnRButtonDown(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point)
{
	return FALSE;
}

int CAmdEdt_RedactTool::OnRButtonUp(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point)
{
	return FALSE;
}

int CAmdEdt_RedactTool::OnRButtonDblClk(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point)
{
	return FALSE;
}

int CAmdEdt_RedactTool::OnMouseWheel(iAmdEdt_PageView* pPageView, UINT nFlags, short zDelta, const CPoint& point)
{
	return FALSE;
}

int CAmdEdt_RedactTool::OnDraw(iAmdEdt_PageView* pPageView, HDC hDC)
{
	if (m_bTextMode || !m_bLbtnDown || m_rcCur.IsRectEmpty() || NULL == hDC) {
		return FALSE;
	}
	Gdiplus::Graphics g(hDC);
	g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
	Gdiplus::Pen pen(redactui::Theme::Get().Danger(), 1);
	pen.SetDashStyle(Gdiplus::DashStyleDash);
	g.DrawRectangle(&pen, m_rcCur.left, m_rcCur.top, m_rcCur.Width(), m_rcCur.Height());
	return TRUE;
}

int CAmdEdt_RedactTool::OnKeyDown(UINT nKeyCode, UINT nFlags)
{
	if (nKeyCode == VK_ESCAPE) {
		if (m_pApp) {
			m_pApp->SetCurTool(TNAME_HAND, TRUE);
		}
		return TRUE;
	}
	return FALSE;
}

int CAmdEdt_RedactTool::IsProcessing()
{
	return m_bProcessing;
}

iAmdEdt_MousePointHandler* CAmdEdt_RedactTool::GetMousePointHandler()
{
	return NULL;
}

int CAmdEdt_RedactTool::DoCopy(iAmdEdt_PageView* pPageView) { return FALSE; }
int CAmdEdt_RedactTool::DoCut(iAmdEdt_PageView* pPageView) { return FALSE; }
int CAmdEdt_RedactTool::DoReplace(iAmdEdt_PageView* pPageView) { return FALSE; }
int CAmdEdt_RedactTool::DoDelete(iAmdEdt_PageView* pPageView) { return FALSE; }
int CAmdEdt_RedactTool::DoPaste(iAmdEdt_PageView* pPageView) { return FALSE; }

void CAmdEdt_RedactTool::OnDocActive(iAmdEdt_Document* pDoc) {}
void CAmdEdt_RedactTool::OnDocDeActive(iAmdEdt_Document* pDoc) {}
void CAmdEdt_RedactTool::OnDocWillOpen(iAmdEdt_Document* pDoc) {}
void CAmdEdt_RedactTool::OnDocDidOpen(iAmdEdt_Document* pDoc) {}
void CAmdEdt_RedactTool::OnDocWillClose(iAmdEdt_Document* pDoc) {}
void CAmdEdt_RedactTool::OnDocDidClose(iAmdEdt_Document* pDoc) {}
void CAmdEdt_RedactTool::OnDocWillSave(iAmdEdt_Document* pDoc) {}
void CAmdEdt_RedactTool::OnDocDidSave(iAmdEdt_Document* pDoc) {}
void CAmdEdt_RedactTool::OnDocWillPrint(iAmdEdt_Document* pDoc) {}
void CAmdEdt_RedactTool::OnDocDidPrint(iAmdEdt_Document* pDoc) {}
void CAmdEdt_RedactTool::OnAppMinimized(iAmdEdt_PageView* pPageView) {}

void CAmdEdt_RedactTool::CreateMarksFromSelection(iAmdEdt_PageView* pPageView, int iStart, int iEnd)
{
	if (NULL == pPageView) {
		return;
	}
	IPDF_PageText* pPageText = pPageView->GetPageText();
	if (NULL == pPageText) {
		return;
	}
	if (!pPageText->IsParsed()) {
		pPageText->ParseText();
	}

	std::vector<PDSDK_FloatRect> lineBoxs;
	_BuildRedactLineBoxes(pPageText, iStart, iEnd, lineBoxs);
	for (size_t i = 0; i < lineBoxs.size(); i++) {
		CAmdEdt_RedactEngine::CreateMark(pPageView, lineBoxs[i]);
	}
}

void CAmdEdt_RedactTool::CreateMarkFromRect(iAmdEdt_PageView* pPageView, const CRect& rcView)
{
	if (NULL == pPageView) {
		return;
	}
	CRect rc = rcView;
	rc.NormalizeRect();
	if (rc.Width() < 4 || rc.Height() < 4) {
		return;
	}
	PDSDK_FloatRect pdfRect(rc.left, rc.bottom, rc.right, rc.top);
	pPageView->ViewToPDF(rc, pdfRect);
	pdfRect.Normalize();
	CAmdEdt_RedactEngine::CreateMark(pPageView, pdfRect);
}
