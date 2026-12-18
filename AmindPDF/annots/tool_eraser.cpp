#include "pch.h"
#include "../resource.h"
#include "tool_eraser.h"
#include "../Amd_Language.h"



CAmdEdt_EraserAnnotTool::CAmdEdt_EraserAnnotTool()
{
	m_pApp = NULL;
	m_bProcessing = FALSE;
	m_hCursor = NULL;
}
CAmdEdt_EraserAnnotTool::~CAmdEdt_EraserAnnotTool()
{
	if (m_hCursor) {
		::DestroyCursor(m_hCursor);
		m_hCursor = NULL;
	}
}

void CAmdEdt_EraserAnnotTool::Init(iAmdEdt_App* pApp) {
	m_pApp = pApp;
	m_hCursor = ::LoadCursor(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDC_CURSOR_ERASER));
}
void CAmdEdt_EraserAnnotTool::Destroy() {
	if (m_hCursor) {
		::DestroyCursor(m_hCursor);
		m_hCursor = NULL;
	}
}
const char* CAmdEdt_EraserAnnotTool::GetName() {
	return TNAME_ERASER;
}


void CAmdEdt_EraserAnnotTool::OnActivate(int bPersistent) {
	
	
	m_pApp->RegisterPopbarToMainBtn(ID_MBTN_ANNOT_DRAW, NULL);

	int nSel = m_pApp->GetCurDoc()->GetSelectionCount();
	m_pApp->GetCurDoc()->ClearSelection();
	if (nSel) {
		iAmdEdt_PageView* pPageView = m_pApp->GetCurDoc()->GetCurPageView();
		if (pPageView) {
			pPageView->GetContainView()->InvalidateView();
		}
	}
}
void CAmdEdt_EraserAnnotTool::OnDeactivate(iAmdEdt_Tool* pWillActiveTool) {
	int nSel = m_pApp->GetCurDoc()->GetSelectionCount();
	m_pApp->GetCurDoc()->ClearSelection();
	if (nSel) {
		iAmdEdt_PageView* pPageView = m_pApp->GetCurDoc()->GetCurPageView();
		if (pPageView) {
			pPageView->GetContainView()->InvalidateView();
		}
	}
}


int CAmdEdt_EraserAnnotTool::OnLButtonDown(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) {
	iAmdEdt_Document* pAmdDoc = pPageView->GetDocument();
	if (NULL == pAmdDoc) {
		return FALSE;
	}
	
	

	m_bProcessing = TRUE;
	return TRUE;
}
int CAmdEdt_EraserAnnotTool::OnLButtonUp(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) {
	m_bProcessing = FALSE;
	return TRUE;
}
int CAmdEdt_EraserAnnotTool::OnLButtonDblClk(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) {
	return FALSE;
}
int CAmdEdt_EraserAnnotTool::OnMouseMove(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) {
	
	int nW = 10;
	CRect rcEreaser(point.x - nW, point.y - nW, point.x + nW, point.y + nW);
	m_rcEraser = rcEreaser;

	if (m_hCursor) {
		::SetCursor(m_hCursor);
	}
	if (!m_bProcessing) {
		return TRUE;
	}

	IPDF_AnnotList* pAnnots = pPageView->GetAnnotList();
	if (NULL == pAnnots) {
		return TRUE;
	}
	int nAnnots = pAnnots->Count();
	if (0 == nAnnots) {
		return TRUE;
	}
	
	
	PDSDK_FloatRect rcDoc;
	pPageView->ViewToPDF(rcEreaser, rcDoc);

	CRect rcInv;
	for (int i = 0; i < nAnnots; i++) {
		IPDF_Annot* pAnnot = pAnnots->GetAnnot(i);
		if (pAnnot && pAnnot->GetType() == ANNOT_TYPE_INK) {
			if (pAnnot->IsInkPointsInRect(rcDoc)) {
				pAnnot->DoEraser(rcDoc);
				PDSDK_FloatRect rcAnnot = pAnnot->GetRect();
				CRect rcWin;
				pPageView->PDFToView(rcAnnot, rcWin);
				rcWin.NormalizeRect();
				if (rcInv.IsRectEmpty()) {
					rcInv = rcWin;
				}
				else {
					rcInv.UnionRect(rcInv, rcWin);
				}
			}
		}
	}
	
	if (!rcInv.IsRectEmpty()) {
		rcInv.UnionRect(rcInv, m_rcEraser);
		rcInv.InflateRect(10, 10);
		
		pPageView->GetContainView()->InvalidateView();
		pPageView->GetDocument()->SetChanged(TRUE);
		DWORD dwFlag = pPageView->GetModifyFlags();
		pPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_ANNOTS);
	
	}

	return TRUE;
}
int CAmdEdt_EraserAnnotTool::OnRButtonDown(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) {
	return FALSE;
}
int CAmdEdt_EraserAnnotTool::OnRButtonUp(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) {
	return FALSE;
}
int CAmdEdt_EraserAnnotTool::OnRButtonDblClk(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) {
	return FALSE;
}
int CAmdEdt_EraserAnnotTool::OnMouseWheel(iAmdEdt_PageView* pPageView, UINT nFlags, short zDelta, const CPoint& point) {
	return FALSE;
}

int CAmdEdt_EraserAnnotTool::OnDraw(iAmdEdt_PageView* pPageView, HDC hDC) {
	









	return TRUE;
}

int CAmdEdt_EraserAnnotTool::OnKeyDown(UINT nKeyCode, UINT nFlags) {
	return FALSE;
}
int CAmdEdt_EraserAnnotTool::OnKeyUp(UINT nKeyCode, UINT nFlags) {
	return FALSE;
}
int CAmdEdt_EraserAnnotTool::OnChar(UINT nKeyCode, UINT nFlags) {
	return FALSE;
}

int CAmdEdt_EraserAnnotTool::IsProcessing() {
	return TRUE;
}

int CAmdEdt_EraserAnnotTool::DoCopy() {
	return FALSE;
}
int CAmdEdt_EraserAnnotTool::DoCut() {
	return FALSE;
}
int CAmdEdt_EraserAnnotTool::DoReplace() {
	return FALSE;
}
int CAmdEdt_EraserAnnotTool::DoDelete() {
	return FALSE;
}
int CAmdEdt_EraserAnnotTool::DoPaste() {
	return FALSE;
}

void CAmdEdt_EraserAnnotTool::OnDocActive(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_EraserAnnotTool::OnDocDeActive(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_EraserAnnotTool::OnDocWillOpen(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_EraserAnnotTool::OnDocDidOpen(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_EraserAnnotTool::OnDocWillClose(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_EraserAnnotTool::OnDocDidClose(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_EraserAnnotTool::OnDocWillSave(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_EraserAnnotTool::OnDocDidSave(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_EraserAnnotTool::OnDocWillPrint(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_EraserAnnotTool::OnDocDidPrint(iAmdEdt_Document* pDoc) {
}