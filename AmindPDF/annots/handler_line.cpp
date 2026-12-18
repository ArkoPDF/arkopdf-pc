#include "pch.h"
#include "../floatwnd/freetext_panes.h"
#include "handler_line.h"
#include "module_annots.h"
#include "../resource.h"
#include "annot_undo.h"
#include "../Amd_Language.h"
#include "../floatwnd/annot_panes.h"
#include "../floatwnd/floatingpane_place.h"

#include "../widgets/menu.h"
#include "../SkinMgr/SkinMgr.h"

CAmdEdt_LineAnnotHandler::CAmdEdt_LineAnnotHandler(iAmdEdt_App* pApp) : m_BaseSelHandler(pApp)
{
	m_pApp = pApp;
	m_pAnnotContextPane = NULL;
}
CAmdEdt_LineAnnotHandler::~CAmdEdt_LineAnnotHandler() {
	
	if (m_pAnnotContextPane) {
		m_pAnnotContextPane->DestroyWindow();
		delete m_pAnnotContextPane;
		m_pAnnotContextPane = NULL;
	}
}


int	CAmdEdt_LineAnnotHandler::GetAnnotType() {
	return ANNOT_TYPE_LINE;
}
CStringA CAmdEdt_LineAnnotHandler::GetName() {
	return "Annot";
}
BOOL CAmdEdt_LineAnnotHandler::CanAnswer(IPDF_Annot* pAnnot) {
	return pAnnot->GetType() == ANNOT_TYPE_LINE;
}

void CAmdEdt_LineAnnotHandler::RemoveAnnot(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot) {
	PDSDK_FloatRect rcAnnot = pAnnot->GetRect();
	pPageView->GetPDPage()->LoadAnnotList()->RemoveAnnot(pAnnot);
	pPageView->GetContainView()->OnDelAnnot(pPageView, pAnnot);
	CRect rc;
	pPageView->PDFToView(rcAnnot, rc);
	pPageView->GetContainView()->InvalidateViewRect(rc.left, rc.top, rc.right, rc.bottom);
}

void CAmdEdt_LineAnnotHandler::Annot_OnDraw(IPDF_Annot* pAnnot, iAmdEdt_PageView* pPageView, CDC* pDC) {
	IPDF_AnnotList* pAnnots = pPageView->GetAnnotList();
	if (!pAnnots) {
		return;
	}

	IPDF_Page* pPage = pPageView->GetPDPage();
	IPDF_Matrix* pCTM = PDSDK_NewMatrix();
	pPageView->GetCTM(pCTM);
	
	IPDF_WindowsDevice* pWinDevice = PDSDK_CreateWindowsDevice();
	if (pWinDevice) {
		pWinDevice->Attach(pDC->GetSafeHdc());
		RENDER_OPTION opt;
		opt.m_BackColor = RGB(255, 255, 255);
		opt.m_ForeColor = RGB(0, 0, 0);
		opt.m_ColorMode = PDSDK_RENDER_COLOR_NORMAL;
		opt.m_Flags = PDSDK_RENDER_CLEARTYPE;
		pAnnot->DrawAnnot(pPage, pWinDevice, pCTM, ANNOT_APPEARANCE_NORMAL, &opt);
		pWinDevice->Release(); 
	}


	if (pPageView->IsAnnotSelected(pAnnot)) {
		PDSDK_FloatRect rc = pAnnot->GetRect();
		CRect rcAnnot;
		pPageView->PDFToView(rc, rcAnnot);

		int nPoints = pAnnot->GetPointsCount();
		if (nPoints < 2) {
			return;
		}
		PDSDK_FloatPoint** pPoints = (PDSDK_FloatPoint**)malloc(nPoints * sizeof(PDSDK_FloatPoint*));
		for (int i = 0; i < nPoints; i++) {
			pPoints[i] = new PDSDK_FloatPoint;
		}
		pAnnot->GetPoints(pPoints, nPoints);
		CPoint ptStart;
		CPoint ptEnd;
		pPageView->PDFToView(*pPoints[0], ptStart);
		pPageView->PDFToView(*pPoints[1], ptEnd);

		
		unsigned int clr = ANNOT_SEL_COLOR;

		HDC hDC = pDC->GetSafeHdc();

		
		LOGBRUSH lb;
		lb.lbStyle = BS_SOLID;
		lb.lbColor = clr;
		lb.lbHatch = 0;
		HPEN hPen = ::ExtCreatePen(PS_GEOMETRIC | PS_SOLID, 1, &lb, 0, NULL);
		HPEN hOldPen = (HPEN)::SelectObject(hDC, hPen);

		
		int nCurMovings = m_arrCurMovingAnnots.GetSize();
		for (int i = 0; i < nCurMovings; i++) {
			_CUR_MOVING_ANNOT_RECT* pInfo = m_arrCurMovingAnnots.GetAt(i);
			if (pInfo) {
				::MoveToEx(hDC, pInfo->m_rcCurMoving.left, pInfo->m_rcCurMoving.top, NULL);
				::LineTo(hDC, pInfo->m_rcCurMoving.right, pInfo->m_rcCurMoving.bottom);
			}
		}


		if (pAnnot->GetMeasureType() == 1) {
			







			float ll = 0.0f, lle = 0.0f;
			pAnnot->GetLeaderLine(ll, lle);
			PDSDK_FloatPoint f1 = *pPoints[0];
			PDSDK_FloatPoint f2 = *pPoints[1];
			float fdx = f2.x - f1.x, fdy = f2.y - f1.y;
			float flen = sqrtf(fdx * fdx + fdy * fdy);
			if (flen < 0.001f) flen = 1.0f;
			float ux = fdx / flen, uy = fdy / flen;
			float nx = (ll >= 0.0f) ? -uy : uy;
			float ny = (ll >= 0.0f) ? ux : -ux;
			float fa = fabsf(ll);
			float fb = fa + fabsf(lle);
			PDSDK_FloatPoint q3, q4, q5, q6;
			q3.x = f1.x + nx * fa; q3.y = f1.y + ny * fa;	
			q4.x = f2.x + nx * fa; q4.y = f2.y + ny * fa;
			q5.x = f1.x + nx * fb; q5.y = f1.y + ny * fb;	
			q6.x = f2.x + nx * fb; q6.y = f2.y + ny * fb;
			CPoint v1, v2, v3, v4, v5, v6;
			pPageView->PDFToView(f1, v1);
			pPageView->PDFToView(f2, v2);
			pPageView->PDFToView(q3, v3);
			pPageView->PDFToView(q4, v4);
			pPageView->PDFToView(q5, v5);
			pPageView->PDFToView(q6, v6);

			
			CStringA csLabel;
			csLabel.Format("%.2f cm", flen * 2.54f / 72.0f);
			float fTextW = 0.0f;
			for (int i = 0; i < csLabel.GetLength(); i++) {
				char ch = csLabel[i];
				fTextW += 10.0f * ((ch == ' ') ? 0.30f : 0.55f);
			}
			float fHalf = fTextW * 0.5f + 4.0f;	

			float gapDx = q4.x - q3.x, gapDy = q4.y - q3.y;
			float gapLen = sqrtf(gapDx * gapDx + gapDy * gapDy);

			Gdiplus::Graphics g(hDC);
			g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);

			
			CPoint arrExt1[2] = { v1, v5 };
			CPoint arrExt2[2] = { v2, v6 };
			CSkinMgr::DrawAnnotSelectionOpenPath(g, arrExt1, 2, FALSE);
			CSkinMgr::DrawAnnotSelectionOpenPath(g, arrExt2, 2, FALSE);

			
			if (gapLen > fHalf * 2.0f + 4.0f) {
				float gux = gapDx / gapLen, guy = gapDy / gapLen;
				PDSDK_FloatPoint gapA, gapB;
				gapA.x = (q3.x + q4.x) * 0.5f - gux * fHalf;
				gapA.y = (q3.y + q4.y) * 0.5f - guy * fHalf;
				gapB.x = (q3.x + q4.x) * 0.5f + gux * fHalf;
				gapB.y = (q3.y + q4.y) * 0.5f + guy * fHalf;
				CPoint vGapA, vGapB;
				pPageView->PDFToView(gapA, vGapA);
				pPageView->PDFToView(gapB, vGapB);
				CPoint arrLeft[2] = { v3, vGapA };
				CPoint arrRight[2] = { vGapB, v4 };
				CSkinMgr::DrawAnnotSelectionOpenPath(g, arrLeft, 2, FALSE);
				CSkinMgr::DrawAnnotSelectionOpenPath(g, arrRight, 2, FALSE);
			}
			else {
				CPoint arrDim[2] = { v3, v4 };
				CSkinMgr::DrawAnnotSelectionOpenPath(g, arrDim, 2, FALSE);
			}

			
			CPoint arrDots[4] = { v1, v2, v3, v4 };
			CSkinMgr::DrawAnnotSelectionPoints(g, arrDots, 4);
		}
		else {
			
			CPoint arrPts[2] = { ptStart, ptEnd };
			Gdiplus::Graphics g(hDC);
			g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
			CSkinMgr::DrawAnnotSelectionOpenPath(g, arrPts, 2);
		}
		::SelectObject(hDC, hOldPen);
		::DeleteObject(hPen);

		for (int i = 0; i < nPoints; i++) {
			PDSDK_FloatPoint* pPoint = pPoints[i];
			if (pPoint) {
				delete pPoint;
			}
		}
		free(pPoints);

	}
	pCTM->Release();
}
BOOL CAmdEdt_LineAnnotHandler::GetMovingType(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, const CPoint& point, int& nMovingType)
{
	nMovingType = ANNOT_MOVINGTYPE_NONE;
	if (pAnnot->GetType() != ANNOT_TYPE_LINE) {
		return FALSE;
	}
	int nPoints = pAnnot->GetPointsCount();
	if (nPoints < 2 || nPoints > 2) {
		return FALSE;
	}
	PDSDK_FloatPoint pt1, pt2;
	PDSDK_FloatPoint* pPoints[2] = { &pt1, &pt2 };
	pAnnot->GetPoints(pPoints, nPoints);
	CPoint ptStart;
	CPoint ptEnd;
	pPageView->PDFToView(*pPoints[0], ptStart);
	pPageView->PDFToView(*pPoints[1], ptEnd);
	LONG iOffset1 = DRAAWINGANNOT_SELECTED_WIDTH;
	LONG iOffset2 = DRAAWINGANNOT_SELECTED_WIDTH + 1;
	CRect rcLeft(ptStart.x - iOffset1, ptStart.y - iOffset1, ptStart.x + iOffset2, ptStart.y + iOffset2);
	if (rcLeft.PtInRect(point)) {
		nMovingType = ANNOT_MOVINGTYPE_LEFTTOP;
		return TRUE;
	}

	CRect rcRight(ptEnd.x - iOffset1, ptEnd.y - iOffset1, ptEnd.x + iOffset2, ptEnd.y + iOffset2);
	if (rcRight.PtInRect(point)) {
		nMovingType = ANNOT_MOVINGTYPE_RIGHTTOP;
		return TRUE;
	}

	PDSDK_FloatPoint pt;
	pPageView->ViewToPDF(point, pt);
	if (pAnnot->IsPointInAnnot(pt.x, pt.y)) {
		nMovingType = ANNOT_MOVINGTYPE_MOVING;
		return TRUE;
	}

	return FALSE;

}

BOOL CAmdEdt_LineAnnotHandler::IsPointInAnnot(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, const CPoint& point)
{
	PDSDK_FloatRect rcAnnot = pAnnot->GetRect();
	CRect rcWin;
	pPageView->PDFToView(rcAnnot, rcWin);


	if (pPageView->IsAnnotSelected(pAnnot)) {
		rcWin.InflateRect(DRAAWINGANNOT_SELECTED_WIDTH, DRAAWINGANNOT_SELECTED_WIDTH);

		PDSDK_FloatPoint pt1, pt2;
		PDSDK_FloatPoint* pPoints[2] = { &pt1, &pt2 };
		pAnnot->GetPoints(pPoints, 2);
		CPoint ptStart;
		CPoint ptEnd;
		pPageView->PDFToView(*pPoints[0], ptStart);
		pPageView->PDFToView(*pPoints[1], ptEnd);
		LONG iOffset1 = DRAAWINGANNOT_SELECTED_WIDTH;
		LONG iOffset2 = DRAAWINGANNOT_SELECTED_WIDTH + 1;
		CRect rcLeft(ptStart.x - iOffset1, ptStart.y - iOffset1, ptStart.x + iOffset2, ptStart.y + iOffset2);
		if (rcLeft.PtInRect(point)) {
			return TRUE;
		}

		CRect rcRight(ptEnd.x - iOffset1, ptEnd.y - iOffset1, ptEnd.x + iOffset2, ptEnd.y + iOffset2);
		if (rcRight.PtInRect(point)) {
			return TRUE;
		}
	}
	
	PDSDK_FloatPoint pt;
	pPageView->ViewToPDF(point, pt);
	if (pAnnot->IsPointInAnnot(pt.x, pt.y)) {
		return TRUE;
	}
	return FALSE;

}
void CAmdEdt_LineAnnotHandler::SetAnnotBorderColor(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, unsigned int  clr)
{
	iAmdEdt_AnnotHandler::SetAnnotBorderColor(pPageView, pAnnot, clr);
	if (m_pApp) {
		m_pApp->SetAnnotCurrentColor(pAnnot->GetType(), clr);
	}
}
void CAmdEdt_LineAnnotHandler::SetAnnotFillColor(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, unsigned int clrFill)
{
	iAmdEdt_AnnotHandler::SetAnnotFillColor(pPageView, pAnnot, clrFill);
	if (m_pApp) {
		m_pApp->SetAnnotCurrentColor(pAnnot->GetType(), clrFill);
	}
}

static void _SetCursor(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, const CPoint& point) {
	int iCursor = 0;
	PDSDK_FloatPoint pt1, pt2;
	PDSDK_FloatPoint* pPoints[2] = { &pt1, &pt2 };
	pAnnot->GetPoints(pPoints, 2);
	CPoint ptStart;
	CPoint ptEnd;
	pPageView->PDFToView(*pPoints[0], ptStart);
	pPageView->PDFToView(*pPoints[1], ptEnd);
	LONG iOffset1 = DRAAWINGANNOT_SELECTED_WIDTH;
	LONG iOffset2 = DRAAWINGANNOT_SELECTED_WIDTH + 1;
	CRect rcLeft(ptStart.x - iOffset1, ptStart.y - iOffset1, ptStart.x + iOffset2, ptStart.y + iOffset2);
	rcLeft.InflateRect(2, 2);
	CRect rcRight(ptEnd.x - iOffset1, ptEnd.y - iOffset1, ptEnd.x + iOffset2, ptEnd.y + iOffset2);
	rcRight.InflateRect(2, 2);
	if (rcLeft.PtInRect(point) || rcRight.PtInRect(point)) {
		iCursor = IDC_CURSOR_SELECTANNOT;
	}
	else
	{
		PDSDK_FloatPoint ptDoc;
		pPageView->ViewToPDF(point, ptDoc);
		if (pAnnot->IsPointInAnnot(ptDoc.x, ptDoc.y)) {
			if (pPageView->IsAnnotSelected(pAnnot)) {
				iCursor = IDC_CURSOR_SIZEALL;
			}
			else {
				iCursor = IDC_CURSOR_SELECTANNOT;
			}
		}
	}

	HCURSOR hCursor = ::LoadCursor(AfxGetInstanceHandle(), MAKEINTRESOURCE(iCursor));
	::SetCursor(hCursor);
	::DestroyCursor(hCursor);

}

void CAmdEdt_LineAnnotHandler::ShowAnnotContextPane(IPDF_Annot* pAnnot, iAmdEdt_PageView* pPageView, const CPoint& point)
{
	CloseContextPane();
	m_pAnnotContextPane = new CAnnotContextPane(pPageView->GetContainView()->GetWnd());
	m_pAnnotContextPane->SetAnnot(pAnnot, pPageView);
	m_pAnnotContextPane->SetAnnotSelectionHandler(this);
	m_pAnnotContextPane->Create(IDD_ANNOT_CONTEXT_PANE, pPageView->GetContainView()->GetWnd());


	
	PDSDK_FloatRect rc = pAnnot->GetRect();
	CRect rcAnnot;
	pPageView->PDFToView(rc, rcAnnot);
	CRect rcPane;
	m_pAnnotContextPane->GetWindowRect(&rcPane);
	CRect rcClient;
	pPageView->GetContainView()->GetWnd()->GetClientRect(rcClient);
	CRect rcNew = PlacePaneNearSelection(rcAnnot, point, rcPane.Size(), rcClient, 6);
	pPageView->GetContainView()->View_ClientToScreen(rcNew);
	m_pAnnotContextPane->MoveWindow(&rcNew);
	m_pAnnotContextPane->BuildBackground();
	m_pAnnotContextPane->ShowWindow(SW_SHOW);
	m_pAnnotContextPane->UpdateWindow();
}
void CAmdEdt_LineAnnotHandler::CloseContextPane()
{
	if (m_pAnnotContextPane) {
		if (m_pAnnotContextPane == m_pAnnotContextPane->GetCapture()) {
			ReleaseCapture();
		}
		m_pAnnotContextPane->ShowWindow(SW_HIDE);
	}
}


BOOL CAmdEdt_LineAnnotHandler::Annot_OnLButtonDown(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, const CPoint& point) {
	pPageView->ClosePopup();
	pPageView->ClosePopupTip(NULL);
	iAmdEdt_Tool* pCurTool = m_pApp->GetCurTool();
	if (pCurTool) {
		CStringA csName = pCurTool->GetName();
		if (0 == csName.CompareNoCase(TNAME_ERASER)) {
			return FALSE;
		}
	}

	CleareCurMovingAnnot();
	CloseContextPane();

	BOOL isSelected = pPageView->IsAnnotSelected(pAnnot);
	m_bLBtnDown = TRUE;
	m_ptLBtnDown = point;
	m_ptOld = point;
	
	_SetCursor(pPageView, pAnnot, point);
	
	pPageView->GetContainView()->SetDemoAnnot(pPageView, pAnnot, TRUE);


	
	int nSelObjs = pPageView->GetDocument()->GetSelectionCount();
BOOL bOnlyRedrawThis = FALSE;
BOOL bCtrl = GetKeyState(VK_CONTROL) < 0;

	if (isSelected) {
		if (bCtrl) {
			CAmdEdt_AnnotHandlerParam param(pAnnot, pPageView);
			param.SetSelType("Annot_Line");
			pPageView->GetDocument()->RemoveSelection(&param);
			bOnlyRedrawThis = TRUE;
		}
		else {
			CAmdEdt_AnnotHandlerParam param(pAnnot, pPageView);
			param.SetSelType("Annot_Line");
			
			pPageView->GetDocument()->SetCaptureObj(&param);
		}

	}
	else {
		if (!bCtrl && nSelObjs > 0) {
			pPageView->GetDocument()->ClearSelection();
			bOnlyRedrawThis = FALSE;
		}
		CAmdEdt_AnnotHandlerParam param(pAnnot, pPageView);
		param.SetSelType("Annot_Line");
		pPageView->GetDocument()->AddSelection(&param);
		pPageView->GetDocument()->SetCaptureObj(&param);
	}
	
	
	int nDragType = 0;
	if (GetMovingType(pPageView, pAnnot, point, nDragType)) {
		pPageView->SetCurDraggingType(nDragType);
	}

	
	PDSDK_FloatRect rc = pAnnot->GetRect();
	CRect rcAnnot(0, 0, 0, 0);
	pPageView->PDFToView(rc, rcAnnot);
	m_rcCurAnnotOrg = rcAnnot;
	if (!bOnlyRedrawThis) {
		pPageView->GetContainView()->InvalidateView();

	}
	else {
		rcAnnot.InflateRect(10, 10);
		pPageView->GetContainView()->InvalidateViewRect(rcAnnot.left, rcAnnot.top, rcAnnot.right, rcAnnot.bottom);
	}
	return TRUE;
}
BOOL CAmdEdt_LineAnnotHandler::Annot_OnLButtonUp(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, const CPoint& point) {
	pPageView->ClosePopup();
	pPageView->ClosePopupTip(NULL);

	iAmdEdt_Tool* pCurTool = m_pApp->GetCurTool();
	if (pCurTool) {
		CStringA csName = pCurTool->GetName();
		if (0 == csName.CompareNoCase(TNAME_ERASER)) {
			return FALSE;
		}
	}
	m_bLBtnDown = FALSE;
	m_ptLBtnDown = CPoint(0, 0);
	this->CleareCurMovingAnnot();
	int nSels = pPageView->GetDocument()->GetSelectionCount();
	if (nSels > 0) {
		CAmdEdt_AnnotHandlerParam* pParam = (CAmdEdt_AnnotHandlerParam*)pPageView->GetDocument()->GetSelection(nSels - 1);
		if (pParam && pParam->GetPrivate() == pAnnot) {
			if (pAnnot->GetMeasureType() != 0) {
				
				pPageView->ShowContentAsTip(pAnnot, point);
				
				AmdMeasureBar_Show(pAnnot, pPageView, m_pApp);
			}
			else {
				
				CloseContextPane();
				AmdMeasureBar_Show(pAnnot, pPageView, m_pApp);
			}
		}
	}
	_SetCursor(pPageView, pAnnot, point);
	return TRUE;
}

BOOL CAmdEdt_LineAnnotHandler::Annot_OnLButtonDblClk(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, const CPoint& point) {
	CloseContextPane();
	
	pPageView->ClosePopupTip(NULL);
	pPageView->ShowPopupWnd(pAnnot, point, TRUE);
	return TRUE;
}


BOOL CAmdEdt_LineAnnotHandler::Annot_OnMouseMove(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, const CPoint& point) {
	iAmdEdt_Tool* pCurTool = m_pApp->GetCurTool();
	if (pCurTool) {
		CStringA csName = pCurTool->GetName();
		if (0 == csName.CompareNoCase(TNAME_ERASER)) {
			return FALSE;
		}
	}

	PDSDK_FloatRect rc = pAnnot->GetRect();
	CRect rcAnnot;
	pPageView->PDFToView(rc, rcAnnot);

	
	BOOL bSelAnnot = pPageView->IsAnnotSelected(pAnnot);
	_SetCursor(pPageView, pAnnot, point);
	
	if (pAnnot->GetMeasureType() == 0
		&& nFlags == 0 && (!m_pAnnotContextPane || !m_pAnnotContextPane->IsWindowVisible())) {
		pPageView->ShowContentAsTip(pAnnot, point);
	}

	
	
	pPageView->ShowPopupRope(pAnnot, TRUE);

	
	m_ptOld = point;

	return TRUE;
}
BOOL CAmdEdt_LineAnnotHandler::Annot_OnMouseWheel(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, short zDelta, const CPoint& point) {
	CloseContextPane();
	return FALSE;
}
BOOL CAmdEdt_LineAnnotHandler::Annot_OnRButtonDown(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, const CPoint& point) {
	CloseContextPane();
	pPageView->ClosePopup();
	pPageView->ClosePopupTip(NULL);
	pPageView->GetContainView()->SetDemoAnnot(pPageView, pAnnot, TRUE);
	

	BOOL isSelected = pPageView->IsAnnotSelected(pAnnot);
	if (!isSelected) {
		pPageView->GetDocument()->ClearSelection();
	}
	CAmdEdt_AnnotHandlerParam param(pAnnot, pPageView);
	param.SetSelType("Annot_Line");
	pPageView->GetDocument()->AddSelection(&param);

	CRect rcAnnot;
	PDSDK_FloatRect rc = pAnnot->GetRect();
	pPageView->PDFToView(rc, rcAnnot);
	rcAnnot.InflateRect(10, 10);
	pPageView->GetContainView()->InvalidateViewRect(rcAnnot.left, rcAnnot.top, rcAnnot.right, rcAnnot.bottom);
	return TRUE;
}
BOOL CAmdEdt_LineAnnotHandler::Annot_OnRButtonUp(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, const CPoint& point) 
{ 
	CPoint pt = point;
	pPageView->GetContainView()->View_ClientToScreen(pt);
	CWnd* pParent = pPageView->GetContainView()->GetWnd();
	CAmdEdt_Menu m(pParent, IDR_ANNOTCONTEXT);
	m.SetMinWidth(200);
	
	m.SetItemHeight(CSkinMgr::Get()->m_nMenuItemHeight);
	
	









	UINT uCmd = m.TrackPopupMenu(TPM_CENTERALIGN | TPM_TOPALIGN | TPM_RETURNCMD,
		pt.x, pt.y, pParent);

	if (uCmd > 0) {
		switch (uCmd)
		{
		case ID_ANNOTCONTEXT_COPY:
		{
			int nSels = pPageView->GetDocument()->GetSelectionCount();
			for (int i = 0; i < nSels; i++) {
				iAmdEdt_HandlerParam* pSelObj = pPageView->GetDocument()->GetSelection(i);
				if (pSelObj) {
					CStringA csType = pSelObj->GetType();
					if (csType != "Annot") {
						continue;
					}

					
					IPDF_Annot* pSelAnnot = (IPDF_Annot*)pSelObj->GetPrivate();
					if (pSelAnnot == pAnnot) {
						this->DoCopy(pPageView->GetDocument(), pSelObj);
						break;
					}
				}
			}
		}
		break;
		case ID_ANNOTCONTEXT_CUT:
		{
			int nSels = pPageView->GetDocument()->GetSelectionCount();
			for (int i = 0; i < nSels; i++) {
				iAmdEdt_HandlerParam* pSelObj = pPageView->GetDocument()->GetSelection(i);
				if (pSelObj) {
					CStringA csType = pSelObj->GetType();
					if (csType != "Annot") {
						continue;
					}

					
					IPDF_Annot* pSelAnnot = (IPDF_Annot*)pSelObj->GetPrivate();
					if (pSelAnnot == pAnnot) {
						this->DoCut(pPageView->GetDocument(), pSelObj);
						break;
					}
				}
			}
		}
		break;
		case ID_ANNOTCONTEXT_PASTE:
		{
			int nSels = pPageView->GetDocument()->GetSelectionCount();
			for (int i = 0; i < nSels; i++) {
				iAmdEdt_HandlerParam* pSelObj = pPageView->GetDocument()->GetSelection(i);
				if (pSelObj) {
					CStringA csType = pSelObj->GetType();
					if (csType != "Annot") {
						continue;
					}

					
					IPDF_Annot* pSelAnnot = (IPDF_Annot*)pSelObj->GetPrivate();
					if (pSelAnnot == pAnnot) {
						this->DoPaste(pPageView->GetDocument());
						break;
					}
				}
			}
		}
		break;
		case ID_ANNOTCONTEXT_DELETE:
		{
			int nSels = pPageView->GetDocument()->GetSelectionCount();
			for (int i = 0; i < nSels; i++) {
				iAmdEdt_HandlerParam* pSelObj = pPageView->GetDocument()->GetSelection(i);
				if (pSelObj) {
					CStringA csType = pSelObj->GetType();
					if (csType != "Annot") {
						continue;
					}

					
					IPDF_Annot* pSelAnnot = (IPDF_Annot*)pSelObj->GetPrivate();
					if (pSelAnnot == pAnnot) {
						this->DoDelete(pPageView->GetDocument(), pSelObj);
						break;
					}
				}
			}
		}
		break;
		case ID_ANNOTCONTEXT_OPENPOPUP:
		{
			pPageView->ShowPopupWnd(pAnnot,point, TRUE);
		}
		break;
		case ID_ANNOTCONTEXT_USEASDEFAULT:
		break;
		case ID_ANNOTCONTEXT_PROPERTIES:
		{
			
			CloseContextPane();
			AmdMeasureBar_Show(pAnnot, pPageView, m_pApp);
		}

		break;
		default:
			break;
		}
	}
	
	return TRUE; 
}
BOOL CAmdEdt_LineAnnotHandler::Annot_OnRButtonDblClk(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, const CPoint& point) { return TRUE; }
void CAmdEdt_LineAnnotHandler::Annot_OnMoving(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, int nMovingType, const CPoint& ptOrigin, const CPoint& ptOld,
	const CPoint& ptNew, BOOL bFirst) {

	if (nMovingType == ANNOT_MOVINGTYPE_NONE) {
		return;
	}

	

	PDSDK_FloatRect rc = pAnnot->GetRect();
	CRect rcAnnot;
	pPageView->PDFToView(rc, rcAnnot);


	CRect rcOld = rcAnnot;
	CPoint ptOffsetOld = ptOld - ptOrigin;
	rcOld.OffsetRect(ptOffsetOld);

	CRect rcCur = rcAnnot;
	CPoint ptOffset = ptNew - ptOrigin;
	

	PDSDK_FloatPoint ptStart;
	PDSDK_FloatPoint ptEnd;
	PDSDK_FloatPoint* pPoints[2] = { &ptStart, &ptEnd };
	pAnnot->GetPoints(pPoints, 2);
	CPoint pt1; CPoint pt2;
	pPageView->PDFToView(ptStart, pt1);
	pPageView->PDFToView(ptEnd, pt2);

	CRect rcDrag(pt1.x, pt1.y, pt2.x, pt2.y);

	int iCursor = IDC_CURSOR_SIZEALL;
	switch (nMovingType)
	{
	case ANNOT_MOVINGTYPE_MOVING:
	{
		rcDrag.OffsetRect(ptOffset);
	}

	break;
	case ANNOT_MOVINGTYPE_LEFTTOP:
		rcDrag.left = ptNew.x;
		rcDrag.top = ptNew.y;
		iCursor = IDC_CURSOR_SELECTANNOT;
		break;
	case ANNOT_MOVINGTYPE_RIGHTTOP:
		rcDrag.right = ptNew.x;
		rcDrag.bottom = ptNew.y;
		iCursor = IDC_CURSOR_SELECTANNOT;
		break;

	default:
		break;
	}


	_CUR_MOVING_ANNOT_RECT info;
	info.m_pCurMovingAnnot = pAnnot;
	info.m_rcCurMoving = rcDrag;


	AddCurMovingAnnot(info);

	HCURSOR hCursor = ::LoadCursor(AfxGetInstanceHandle(), MAKEINTRESOURCE(iCursor));
	::SetCursor(hCursor);
	::DestroyCursor(hCursor);

	
	pPageView->ShowPopupRope(pAnnot, FALSE);


	
	
	pPageView->GetContainView()->InvalidateView();
	


}
void CAmdEdt_LineAnnotHandler::Annot_OnMoved(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, int nMovingType, const CPoint& ptOrigin, const CPoint& ptNew) {

	CleareCurMovingAnnot();

	PDSDK_FloatRect rc = pAnnot->GetRect();
	CRect rcAnnot;
	pPageView->PDFToView(rc, rcAnnot);

	PDSDK_FloatPoint ptOrg;
	pPageView->ViewToPDF(ptOrigin, ptOrg);
	PDSDK_FloatPoint ptCur;
	pPageView->ViewToPDF(ptNew, ptCur);
	
	PDSDK_FloatPoint ptStart;
	PDSDK_FloatPoint ptEnd;
	PDSDK_FloatPoint* pPoints[2] = { &ptStart, &ptEnd };
	pAnnot->GetPoints(pPoints, 2);

	CStringA csDate = Annot_GenerateDateString();
	pAnnot->SetDate(csDate, 1);
	int iCursor = IDC_CURSOR_SIZEALL;
	switch (nMovingType)
	{
	case ANNOT_MOVINGTYPE_MOVING:
	{
		float dx = ptCur.x - ptOrg.x;
		float dy = ptCur.y - ptOrg.y;
		float ax = abs(dx);
		float ay = abs(dy);
		if (ax < 1.0f && ay < 1.f) {
			return;
		}
		pAnnot->Move(dx, dy);

		CAmdEdt_AnnotUndo_Move* pUndoItem = new CAmdEdt_AnnotUndo_Move(pPageView->GetDocument(), pPageView->GetPageViewIndex(),
			pPageView->GetPDPage()->GetHandler(), pAnnot->GetAnnotHandler(), NULL);
		pUndoItem->m_dx = dx;
		pUndoItem->m_dy = dy;
		pPageView->GetDocument()->GetUndo()->AddItem(pUndoItem);
	}

	break;
	case ANNOT_MOVINGTYPE_LEFTTOP:
	{
		CAmdEdt_AnnotUndo_Resize* pUndoItem = new CAmdEdt_AnnotUndo_Resize(pPageView->GetDocument(), pPageView->GetPageViewIndex(),
			pPageView->GetPDPage()->GetHandler(), pAnnot->GetAnnotHandler(), NULL);
		int nPoints = 2;
		pUndoItem->m_nPoints = nPoints;
		pUndoItem->m_pOldPoints = (PDSDK_FloatPoint**)malloc(sizeof(PDSDK_FloatPoint*)*nPoints);
		pUndoItem->m_pCurPoints = (PDSDK_FloatPoint**)malloc(sizeof(PDSDK_FloatPoint*)*nPoints);
		for (int i = 0; i < nPoints; i++) {
			pUndoItem->m_pOldPoints[i] = new PDSDK_FloatPoint;
			pUndoItem->m_pCurPoints[i] = new PDSDK_FloatPoint;
		}
		pAnnot->GetPoints(pUndoItem->m_pOldPoints, nPoints);
		pAnnot->GetPoints(pUndoItem->m_pCurPoints, nPoints);

		
		pPoints[0]->x = ptCur.x;
		pPoints[0]->y = ptCur.y;

		pUndoItem->m_pCurPoints[0]->x = ptCur.x;
		pUndoItem->m_pCurPoints[0]->y = ptCur.y;
		pPageView->GetDocument()->GetUndo()->AddItem(pUndoItem);
	}

	break;
	case ANNOT_MOVINGTYPE_RIGHTTOP:
	{
		CAmdEdt_AnnotUndo_Resize* pUndoItem = new CAmdEdt_AnnotUndo_Resize(pPageView->GetDocument(), pPageView->GetPageViewIndex(),
			pPageView->GetPDPage()->GetHandler(), pAnnot->GetAnnotHandler(), NULL);
		int nPoints = 2;
		pUndoItem->m_nPoints = nPoints;
		pUndoItem->m_pOldPoints = (PDSDK_FloatPoint**)malloc(sizeof(PDSDK_FloatPoint*)*nPoints);
		pUndoItem->m_pCurPoints = (PDSDK_FloatPoint**)malloc(sizeof(PDSDK_FloatPoint*)*nPoints);
		for (int i = 0; i < nPoints; i++) {
			pUndoItem->m_pOldPoints[i] = new PDSDK_FloatPoint;
			pUndoItem->m_pCurPoints[i] = new PDSDK_FloatPoint;
		}
		pAnnot->GetPoints(pUndoItem->m_pOldPoints, nPoints);
		pAnnot->GetPoints(pUndoItem->m_pCurPoints, nPoints);

		
		pPoints[1]->x = ptCur.x;
		pPoints[1]->y = ptCur.y;

		pUndoItem->m_pCurPoints[1]->x = ptCur.x;
		pUndoItem->m_pCurPoints[1]->y = ptCur.y;
		pPageView->GetDocument()->GetUndo()->AddItem(pUndoItem);
		break;
	}

	default:
		break;
	}
	if (nMovingType == ANNOT_MOVINGTYPE_LEFTTOP 
		|| nMovingType == ANNOT_MOVINGTYPE_RIGHTTOP) {
		pAnnot->SetPoints(pPoints, 2);
		pPageView->GetDocument()->SetChanged(TRUE);
		DWORD dwFlag = pPageView->GetModifyFlags();
		pPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_ANNOTS);
	}

	
	pPageView->ShowPopupRope(pAnnot, TRUE);

	CRect rcInv = rcAnnot;
	rcInv.InflateRect(5, 5);
	pPageView->GetContainView()->InvalidateViewRect(rcInv.left, rcInv.top, rcInv.right, rcInv.bottom);
	rc = pAnnot->GetRect();
	pPageView->PDFToView(rc, rcInv);
	rcInv.InflateRect(10, 10);
	pPageView->GetContainView()->InvalidateViewRect(rcInv.left, rcInv.top, rcInv.right, rcInv.bottom);
}
void CAmdEdt_LineAnnotHandler::Annot_CancelMoving(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, int nMovingType, const CPoint& ptOrigin, const CPoint& ptNew)
{
	CleareCurMovingAnnot();
	PDSDK_FloatRect rc = pAnnot->GetRect();
	CRect rcAnnot;
	pPageView->PDFToView(rc, rcAnnot);

	CRect rcCur = rcAnnot;
	CPoint ptOffset = ptNew - ptOrigin;
	rcCur.OffsetRect(ptOffset);

	CRect rcInv = rcCur;
	rcInv.InflateRect(5, 5);
	pPageView->GetContainView()->InvalidateViewRect(rcInv.left, rcInv.top, rcInv.right, rcInv.bottom);
}
BOOL CAmdEdt_LineAnnotHandler::Annot_OnResizing(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, const CRect& rcOld, const CRect& rcNew, BOOL bFirst) {
	return FALSE;
}


CStringA CAmdEdt_LineAnnotHandler::GetSelectionType() {
	return "Annot_Line";
}
void* CAmdEdt_LineAnnotHandler::RemoveSelection(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData, void * RemData)
{
	return NULL;
}
void* CAmdEdt_LineAnnotHandler::AddSelection(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData, void * AddmData) {
	return NULL;
}
BOOL CAmdEdt_LineAnnotHandler::Selection_KeyDown(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData, UINT nKeyCode, UINT nFlags)
{
	if (0 != pSelData->GetSelectionType().CompareNoCase("Annot_Line")) {
		return FALSE;
	}

	return m_BaseSelHandler.Selection_KeyDown(pDocument, pSelData, nKeyCode, nFlags);
}
BOOL CAmdEdt_LineAnnotHandler::Selection_KeyUp(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData, UINT nKeyCode, UINT nFlags) { return TRUE; }
BOOL CAmdEdt_LineAnnotHandler::Selection_KeyChar(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData, UINT nChar, UINT nFlags) { return TRUE; }
BOOL CAmdEdt_LineAnnotHandler::CanDelete(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData)
{
	return m_BaseSelHandler.CanDelete(pDocument, pSelData);
}
void CAmdEdt_LineAnnotHandler::DoDelete(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData)
{
	m_BaseSelHandler.DoDelete(pDocument, pSelData);
}
BOOL CAmdEdt_LineAnnotHandler::CanCopy(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData)
{
	return m_BaseSelHandler.CanCopy(pDocument, pSelData);
}
void CAmdEdt_LineAnnotHandler::DoCopy(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData)
{
	m_BaseSelHandler.DoCopy(pDocument, pSelData);
}
BOOL CAmdEdt_LineAnnotHandler::CanCut(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData)
{
	return m_BaseSelHandler.CanCut(pDocument, pSelData);
}
void CAmdEdt_LineAnnotHandler::DoCut(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData)
{
	m_BaseSelHandler.DoCut(pDocument, pSelData);
}
BOOL CAmdEdt_LineAnnotHandler::CanPaste(iAmdEdt_Document* pDocument)
{
	return m_BaseSelHandler.CanPaste(pDocument);
}
void CAmdEdt_LineAnnotHandler::DoPaste(iAmdEdt_Document* pDocument)
{
	m_BaseSelHandler.DoPaste(pDocument);
}
void CAmdEdt_LineAnnotHandler::AddCurMovingAnnot(const _CUR_MOVING_ANNOT_RECT& info)
{
	int nInfos = m_arrCurMovingAnnots.GetSize();
	for (int i = 0; i < nInfos; i++) {
		_CUR_MOVING_ANNOT_RECT* p = m_arrCurMovingAnnots[i];
		if (p->m_pCurMovingAnnot == info.m_pCurMovingAnnot) {
			p->m_rcCurMoving = info.m_rcCurMoving;
			return;
		}
	}

	
	_CUR_MOVING_ANNOT_RECT* pNew = new _CUR_MOVING_ANNOT_RECT;
	pNew->m_pCurMovingAnnot = info.m_pCurMovingAnnot;
	pNew->m_rcCurMoving = info.m_rcCurMoving;
	m_arrCurMovingAnnots.Add(pNew);
}
void CAmdEdt_LineAnnotHandler::CleareCurMovingAnnot()
{
	int nInfos = m_arrCurMovingAnnots.GetSize();
	for (int i = 0; i < nInfos; i++) {
		_CUR_MOVING_ANNOT_RECT* p = m_arrCurMovingAnnots[i];
		delete p;
	}
	m_arrCurMovingAnnots.RemoveAll();
}