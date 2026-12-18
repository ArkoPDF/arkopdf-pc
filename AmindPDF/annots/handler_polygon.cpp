#include "pch.h"
#include "module_annots.h"
#include "../floatwnd/freetext_panes.h"
#include "handler_polygon.h"
#include "../resource.h"
#include "annot_undo.h"
#include "../Amd_Language.h"
#include "../floatwnd/annot_panes.h"
#include "../floatwnd/floatingpane_place.h"
#include "../widgets/menu.h"
#include "../SkinMgr/SkinMgr.h"
#include <vector>

CAmdEdt_PolygonAnnotHandler::CAmdEdt_PolygonAnnotHandler(iAmdEdt_App* pApp) : m_BaseSelHandler(pApp)
{
	m_pApp = pApp;
	m_pResizeUndoItem = NULL;
	m_pAnnotContextPane = NULL;
	m_bLBtnDown = FALSE;
}
CAmdEdt_PolygonAnnotHandler::~CAmdEdt_PolygonAnnotHandler() {
	CloseContextPane();
}


int	CAmdEdt_PolygonAnnotHandler::GetAnnotType() {
	return ANNOT_TYPE_POLYGON;
}
CStringA CAmdEdt_PolygonAnnotHandler::GetName() {
	return "Annot";
}
BOOL CAmdEdt_PolygonAnnotHandler::CanAnswer(IPDF_Annot* pAnnot) {
	return pAnnot->GetType() == ANNOT_TYPE_POLYGON;
}

void CAmdEdt_PolygonAnnotHandler::RemoveAnnot(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot) {
	PDSDK_FloatRect rcAnnot = pAnnot->GetRect();
	pPageView->GetPDPage()->LoadAnnotList()->RemoveAnnot(pAnnot);

	pPageView->GetContainView()->OnDelAnnot(pPageView, pAnnot);

	CRect rc;
	pPageView->PDFToView(rcAnnot, rc);
	pPageView->GetContainView()->InvalidateViewRect(rc.left, rc.top, rc.right, rc.bottom);
}
static BOOL _PointInPolygon(const PDSDK_FloatPoint* pts, int n, float x, float y)
{
	
	BOOL inside = FALSE;
	for (int i = 0, j = n - 1; i < n; j = i++) {
		const PDSDK_FloatPoint& pi = pts[i];
		const PDSDK_FloatPoint& pj = pts[j];
		if (((pi.y > y) != (pj.y > y)) &&
			(x < (pj.x - pi.x) * (y - pi.y) / (pj.y - pi.y) + pi.x)) {
			inside = !inside;
		}
	}
	return inside;
}

static void _GetPolygonDragRects(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, CArray<CRect, CRect&>& arrRect)
{
	LONG iOffset1 = DRAAWINGANNOT_SELECTED_WIDTH;
	LONG iOffset2 = DRAAWINGANNOT_SELECTED_WIDTH + 1;
	int nPoints = pAnnot->GetPointsCount();
	PDSDK_FloatPoint** pPoints = (PDSDK_FloatPoint**)malloc(sizeof(PDSDK_FloatPoint*)*nPoints);
	for (int i = 0; i < nPoints; i++) {
		pPoints[i] = new PDSDK_FloatPoint;
	}
	pAnnot->GetPoints(pPoints, nPoints);
	for (int i = 0; i < nPoints; i++) {
		PDSDK_FloatPoint* pPoint = pPoints[i];
		CPoint pt;
		pPageView->PDFToView(*pPoint, pt);
		CRect rc(pt.x - iOffset1, pt.y - iOffset1, pt.x + iOffset2, pt.y + iOffset2);
		arrRect.Add(rc);
		delete pPoint;
	}

	free(pPoints);
}
void CAmdEdt_PolygonAnnotHandler::Annot_OnDraw(IPDF_Annot* pAnnot, iAmdEdt_PageView* pPageView, CDC* pDC) {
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
				IPDF_Annot* pAnnot = pInfo->m_pCurMovingAnnot;
				int nPoints = pAnnot->GetPointsCount();
				PDSDK_FloatPoint** pPoints = (PDSDK_FloatPoint**)malloc(sizeof(PDSDK_FloatPoint*)*nPoints);
				for (int i = 0; i < nPoints; i++) {
					pPoints[i] = new PDSDK_FloatPoint;
				}
				pAnnot->GetPoints(pPoints, nPoints);
				PDSDK_FloatPoint ptHeader;
				PDSDK_FloatPoint* pHeader = pPoints[0];
				ptHeader.x = pHeader->x;
				ptHeader.y = pHeader->y;
				for (int i = 0; i < nPoints; i=i+2) {
					PDSDK_FloatPoint* pPoint1 = pPoints[i];
					PDSDK_FloatPoint* pPoint2 = (i + 1) >= nPoints ? &ptHeader : pPoints[i + 1];
					CPoint pt1;
					CPoint pt2;
					pPageView->PDFToView(*pPoint1, pt1);
					pPageView->PDFToView(*pPoint2, pt2);
					::MoveToEx(hDC, pt1.x, pt1.y, NULL);
					::LineTo(hDC, pt2.x, pt2.y);

					delete pPoint1;
					if ((i + 1) < nPoints)
						delete pPoint2;
				}
				free(pPoints);
			}
		}
		
		if (pAnnot->GetMeasureType() != 0) {
			
			int nPts = pAnnot->GetPointsCount();
			if (nPts >= 3) {
				PDSDK_FloatPoint** pPts = (PDSDK_FloatPoint**)malloc(sizeof(PDSDK_FloatPoint*) * nPts);
				for (int i = 0; i < nPts; i++) {
					pPts[i] = new PDSDK_FloatPoint;
				}
				pAnnot->GetPoints(pPts, nPts);
				CPoint* arrV = new CPoint[nPts];
				for (int i = 0; i < nPts; i++) {
					pPageView->PDFToView(*pPts[i], arrV[i]);
				}
				{
					Gdiplus::Graphics g(hDC);
					g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
					BOOL bOuterOnly = (pAnnot->GetType() == ANNOT_TYPE_POLYGON);
					CSkinMgr::DrawAnnotSelectionClosedPath(g, arrV, nPts, bOuterOnly);
				}
				delete[] arrV;
				for (int i = 0; i < nPts; i++) {
					delete pPts[i];
				}
				free(pPts);
			}
		}
		else {
			
			int nPoints = pAnnot->GetPointsCount();
			if (nPoints >= 3) {
				PDSDK_FloatPoint** pPoints = (PDSDK_FloatPoint**)malloc(sizeof(PDSDK_FloatPoint*)*nPoints);
				for (int i = 0; i < nPoints; i++) {
					pPoints[i] = new PDSDK_FloatPoint;
				}
				pAnnot->GetPoints(pPoints, nPoints);
				CPoint* arrPts = new CPoint[nPoints];
				for (int i = 0; i < nPoints; i++) {
					pPageView->PDFToView(*pPoints[i], arrPts[i]);
					delete pPoints[i];
				}
				free(pPoints);
				Gdiplus::Graphics g(hDC);
				g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
				CSkinMgr::DrawAnnotSelectionClosedPath(g, arrPts, nPoints);
				delete[] arrPts;
			}
		}
		::SelectObject(hDC, hOldPen);
		::DeleteObject(hPen);
	}
	pCTM->Release();
}
BOOL CAmdEdt_PolygonAnnotHandler::GetMovingType(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, const CPoint& point, int& nMovingType)
{
	CArray<CRect, CRect&> arrRect;
	_GetPolygonDragRects(pPageView, pAnnot, arrRect);
	int nRects = arrRect.GetSize();
	for (int i = 0; i < nRects; i++) {
		CRect rc = arrRect.GetAt(i);
		if (rc.PtInRect(point)) {
			nMovingType = i + 2;
			return TRUE;
		}
	}
	PDSDK_FloatRect rcAnnot = pAnnot->GetRect();
	PDSDK_FloatPoint pt;
	pPageView->ViewToPDF(point, pt);
	if (rcAnnot.IsPointIn(pt.x, pt.y)) {
		nMovingType = ANNOT_MOVINGTYPE_MOVING;
		return TRUE;
	}

	nMovingType = ANNOT_MOVINGTYPE_NONE;
	return FALSE;
}

BOOL CAmdEdt_PolygonAnnotHandler::IsPointInAnnot(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, const CPoint& point)
{
	PDSDK_FloatRect rcAnnot = pAnnot->GetRect();
	CRect rcWin;
	pPageView->PDFToView(rcAnnot, rcWin);
	PDSDK_FloatPoint ptDoc;
	pPageView->ViewToPDF(point, ptDoc);
	if (pPageView->IsAnnotSelected(pAnnot)) {
		CArray<CRect, CRect&> arrRect;
		_GetPolygonDragRects(pPageView, pAnnot, arrRect);
		int nRects = arrRect.GetSize();
		for (int i = 0; i < nRects; i++) {
			CRect rc = arrRect.GetAt(i);
			if (rc.PtInRect(point)) {
				return TRUE;
			}
		}
	}

	if (pAnnot->IsPointInAnnot(ptDoc.x, ptDoc.y)) {
		return TRUE;
	}

	






	int nPoints = pAnnot->GetPointsCount();
	if (nPoints >= 3) {
		PDSDK_FloatPoint** pPoints = (PDSDK_FloatPoint**)malloc(sizeof(PDSDK_FloatPoint*)*nPoints);
		if (pPoints != NULL) {
			for (int i = 0; i < nPoints; i++) {
				pPoints[i] = new PDSDK_FloatPoint;
			}
			pAnnot->GetPoints(pPoints, nPoints);
			std::vector<PDSDK_FloatPoint> pts(nPoints);
			for (int i = 0; i < nPoints; i++) {
				pts[i] = *pPoints[i];
				delete pPoints[i];
			}
			free(pPoints);
			if (_PointInPolygon(pts.data(), nPoints, ptDoc.x, ptDoc.y)) {
				return TRUE;
			}
		}
	}
	return FALSE;
}
void CAmdEdt_PolygonAnnotHandler::SetAnnotBorderColor(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, unsigned int  clr)
{
	iAmdEdt_AnnotHandler::SetAnnotBorderColor(pPageView, pAnnot, clr);
	if (m_pApp) {
		m_pApp->SetAnnotCurrentColor(pAnnot->GetType(), clr);
	}
}
void CAmdEdt_PolygonAnnotHandler::SetAnnotFillColor(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, unsigned int clrFill)
{
	iAmdEdt_AnnotHandler::SetAnnotFillColor(pPageView, pAnnot, clrFill);



}

static int _GetDragPiontIndex(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, const CRect rcAnnot, const CPoint& point) {

	CArray<CRect, CRect&> arrRect;
	_GetPolygonDragRects(pPageView, pAnnot, arrRect);
	int nRects = arrRect.GetSize();
	for (int i = 0; i < nRects; i++) {
		CRect rc = arrRect.GetAt(i);
		if (rc.PtInRect(point)) {
			return i + 2;
		}
	}

	return -2;
}
static void _SetCursor(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, const CRect& rcAnnot, const CPoint& point, BOOL bSel) {
	int iCur = _GetDragPiontIndex(pPageView, pAnnot, rcAnnot, point);
	HCURSOR hCursor = ::LoadCursor(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDC_CURSOR_SIZEALL));
	if (iCur >= 2) {
		hCursor = ::LoadCursor(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDC_CURSOR_SELECTANNOT));
	}
	else {
		if (bSel) {
			hCursor = ::LoadCursor(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDC_CURSOR_SIZEALL));
		}
		else {
			hCursor = ::LoadCursor(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDC_CURSOR_SELECTANNOT));
		}
	}
	::SetCursor(hCursor);
	::DestroyCursor(hCursor);

}


BOOL CAmdEdt_PolygonAnnotHandler::Annot_OnLButtonDown(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, const CPoint& point) {
	iAmdEdt_Tool* pCurTool = m_pApp->GetCurTool();
	if (pCurTool) {
		CStringA csName = pCurTool->GetName();
		if (0 == csName.CompareNoCase(TNAME_ERASER)) {
			return FALSE;
		}
	}
	
	HideAnnotContextPane();
	CleareCurMovingAnnot();

BOOL isSelected = pPageView->IsAnnotSelected(pAnnot);
	m_bLBtnDown = TRUE;
	m_ptLBtnDown = point;
	m_ptOld = point;
	
	PDSDK_FloatRect rc = pAnnot->GetRect();
	CRect rcAnnot(0, 0, 0, 0);
	pPageView->PDFToView(rc, rcAnnot);
	_SetCursor(pPageView, pAnnot, rcAnnot, point, TRUE);
	pPageView->GetContainView()->SetDemoAnnot(pPageView, pAnnot, TRUE);

	
	int nSelObjs = pPageView->GetDocument()->GetSelectionCount();
BOOL bOnlyRedrawThis = FALSE;
BOOL bCtrl = GetKeyState(VK_CONTROL) < 0;

	if (isSelected) {
		CAmdEdt_AnnotHandlerParam param(pAnnot, pPageView);
		param.SetSelType("Annot_Polygon");
		
		pPageView->GetDocument()->SetCaptureObj(&param);

	}
	else {
		if (nSelObjs > 0) {
			pPageView->GetDocument()->ClearSelection();
			bOnlyRedrawThis = FALSE;
		}
		CAmdEdt_AnnotHandlerParam param(pAnnot, pPageView);
		param.SetSelType("Annot_Polygon");
		pPageView->GetDocument()->AddSelection(&param);
		pPageView->GetDocument()->SetCaptureObj(&param);
	}

	
	int nDragType = 0;
	if (GetMovingType(pPageView, pAnnot, point, nDragType)) {
		pPageView->SetCurDraggingType(nDragType);
	}
	
	rc = pAnnot->GetRect();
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
BOOL CAmdEdt_PolygonAnnotHandler::Annot_OnLButtonUp(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, const CPoint& point) {
	iAmdEdt_Tool* pCurTool = m_pApp->GetCurTool();
	if (pCurTool) {
		CStringA csName = pCurTool->GetName();
		if (0 == csName.CompareNoCase(TNAME_ERASER)) {
			return FALSE;
		}
	}
	




	BOOL bWasDown = m_bLBtnDown;
	m_bLBtnDown = FALSE;
	m_ptLBtnDown = CPoint(0, 0);
	this->CleareCurMovingAnnot();
	int nSels = pPageView->GetDocument()->GetSelectionCount();
	if (nSels > 0) {
		CAmdEdt_AnnotHandlerParam* pParam = (CAmdEdt_AnnotHandlerParam*)pPageView->GetDocument()->GetSelection(nSels - 1);
		if (pParam && pParam->GetPrivate() == pAnnot) {
			if (pAnnot->GetMeasureType() != 0) {
				
				if (bWasDown) {
					pPageView->ShowContentAsTip(pAnnot, point);
				}
				
				AmdMeasureBar_Show(pAnnot, pPageView, m_pApp);
			}
			else {
				
				CloseContextPane();
				AmdMeasureBar_Show(pAnnot, pPageView, m_pApp);
			}
		}
	}
	return TRUE;
}

BOOL CAmdEdt_PolygonAnnotHandler::Annot_OnLButtonDblClk(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, const CPoint& point) {
	HideAnnotContextPane();
	pPageView->ShowPopupWnd(pAnnot,point, TRUE);
	return TRUE;
}

BOOL CAmdEdt_PolygonAnnotHandler::Annot_OnMouseMove(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, const CPoint& point) {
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
	_SetCursor(pPageView, pAnnot, rcAnnot, point, bSelAnnot);
	
	if (pAnnot->GetMeasureType() == 0
		&& nFlags == 0 && (!m_pAnnotContextPane || !m_pAnnotContextPane->IsWindowVisible())) {
		pPageView->ShowContentAsTip(pAnnot, point);
	}



	
	m_ptOld = point;

	return TRUE;
}
BOOL CAmdEdt_PolygonAnnotHandler::Annot_OnMouseWheel(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, short zDelta, const CPoint& point) {
	
	HideAnnotContextPane();
	return FALSE;
}
BOOL CAmdEdt_PolygonAnnotHandler::Annot_OnRButtonDown(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, const CPoint& point) {
	
	HideAnnotContextPane();
	pPageView->GetContainView()->SetDemoAnnot(pPageView, pAnnot, TRUE);
	

	BOOL isSelected = pPageView->IsAnnotSelected(pAnnot);
	if (!isSelected) {
		pPageView->GetDocument()->ClearSelection();
	}
	CAmdEdt_AnnotHandlerParam param(pAnnot, pPageView);
	param.SetSelType("Annot_Polygon");
	pPageView->GetDocument()->AddSelection(&param);

	CRect rcAnnot;
	PDSDK_FloatRect rc = pAnnot->GetRect();
	pPageView->PDFToView(rc, rcAnnot);
	rcAnnot.InflateRect(10, 10);
	pPageView->GetContainView()->InvalidateViewRect(rcAnnot.left, rcAnnot.top, rcAnnot.right, rcAnnot.bottom);
	return TRUE;
}
BOOL CAmdEdt_PolygonAnnotHandler::Annot_OnRButtonUp(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, const CPoint& point) 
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
			pPageView->ShowPopupWnd(pAnnot, point, TRUE);
		}
		break;
		case ID_ANNOTCONTEXT_USEASDEFAULT:
		{

		}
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
BOOL CAmdEdt_PolygonAnnotHandler::Annot_OnRButtonDblClk(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, const CPoint& point) { return TRUE; }
void CAmdEdt_PolygonAnnotHandler::Annot_OnMoving(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, int nMovingType, const CPoint& ptOrigin, const CPoint& ptOld,
	const CPoint& ptNew, BOOL bFirst) {
	if (nMovingType == ANNOT_MOVINGTYPE_NONE) {
		return;
	}

	PDSDK_FloatRect rc = pAnnot->GetRect();
	CRect rcAnnot;
	pPageView->PDFToView(rc, rcAnnot);
	
	if (nMovingType == ANNOT_MOVINGTYPE_MOVING) {
		PDSDK_FloatPoint ptLast;
		pPageView->ViewToPDF(ptOld, ptLast);
		PDSDK_FloatPoint ptCur;
		pPageView->ViewToPDF(ptNew, ptCur);
		float dx = ptCur.x - ptLast.x;
		float dy = ptCur.y - ptLast.y;
		
		
		
		if (fabs(dx) < 1.0f && fabs(dy) < 1.0f) {
			return;
		}
		pAnnot->Move(dx, dy);

		pPageView->GetDocument()->SetChanged(TRUE);
		DWORD dwFlag = pPageView->GetModifyFlags();
		pPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_ANNOTS);
	}
	else if (nMovingType >= ANNOT_MOVINGTYPE_LEFTTOP) {
		
		int iSelPoint = nMovingType-2;
		int nPoints = pAnnot->GetPointsCount();
		PDSDK_FloatPoint** pPoints = (PDSDK_FloatPoint**)malloc(sizeof(PDSDK_FloatPoint*)*nPoints);
		
		for (int i = 0; i < nPoints; i++) {
			pPoints[i] = new PDSDK_FloatPoint;
		}
		pAnnot->GetPoints(pPoints, nPoints);

		if (NULL == m_pResizeUndoItem) {
			m_pResizeUndoItem = new CAmdEdt_AnnotUndo_Resize(pPageView->GetDocument(), pPageView->GetPageViewIndex(),
				pPageView->GetPDPage()->GetHandler(), pAnnot->GetAnnotHandler(), NULL);
			m_pResizeUndoItem->m_nPoints = nPoints;
			m_pResizeUndoItem->m_pCurPoints = (PDSDK_FloatPoint**)malloc(sizeof(PDSDK_FloatPoint*)*nPoints);
			m_pResizeUndoItem->m_pOldPoints = (PDSDK_FloatPoint**)malloc(sizeof(PDSDK_FloatPoint*)*nPoints);
			for (int i = 0; i < nPoints; i++) {
				m_pResizeUndoItem->m_pCurPoints[i] = new PDSDK_FloatPoint;
				m_pResizeUndoItem->m_pOldPoints[i] = new PDSDK_FloatPoint;
			}
			pAnnot->GetPoints(m_pResizeUndoItem->m_pCurPoints, nPoints);
			pAnnot->GetPoints(m_pResizeUndoItem->m_pOldPoints, nPoints);
		}
		
		
		PDSDK_FloatPoint ptCur;
		pPageView->ViewToPDF(ptNew, ptCur);
		pPoints[iSelPoint]->x = ptCur.x;
		pPoints[iSelPoint]->y = ptCur.y;
		pAnnot->SetPoints(pPoints, nPoints);

		pPageView->GetDocument()->SetChanged(TRUE);
		DWORD dwFlag = pPageView->GetModifyFlags();
		pPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_ANNOTS);

		if (m_pResizeUndoItem) {
			m_pResizeUndoItem->m_pCurPoints[iSelPoint]->x = ptCur.x;
			m_pResizeUndoItem->m_pCurPoints[iSelPoint]->y = ptCur.y;
		}
	
		for (int i = 0; i < nPoints; i++) {
			PDSDK_FloatPoint* pPoint = pPoints[i];
			delete pPoint;
		}

		free(pPoints);
	}
	_SetCursor(pPageView, pAnnot, rcAnnot, ptNew, pPageView->IsAnnotSelected(pAnnot));
	
	
	pPageView->GetContainView()->InvalidateView();
	

	
	
		

}
void CAmdEdt_PolygonAnnotHandler::Annot_OnMoved(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, int nMovingType, const CPoint& ptOrigin, const CPoint& ptNew) {

	CleareCurMovingAnnot();
	
	PDSDK_FloatRect rc = pAnnot->GetRect();
	CRect rcAnnot;
	pPageView->PDFToView(rc, rcAnnot);


	PDSDK_FloatPoint ptLast;
	pPageView->ViewToPDF(ptOrigin, ptLast);
	PDSDK_FloatPoint ptCur;
	pPageView->ViewToPDF(ptNew, ptCur);
	

	if (nMovingType == ANNOT_MOVINGTYPE_MOVING) {
		
		float dx = ptCur.x - ptLast.x;
		float dy = ptCur.y - ptLast.y;
		float ax = abs(dx);
		float ay = abs(dy);
		if (ax < 1.0f && ay < 1.f) {
			return;
		}
		CAmdEdt_AnnotUndo_Move* pUndoItem = new CAmdEdt_AnnotUndo_Move(pPageView->GetDocument(), pPageView->GetPageViewIndex(),
			pPageView->GetPDPage()->GetHandler(), pAnnot->GetAnnotHandler(), NULL);

		pUndoItem->m_dx = dx;
		pUndoItem->m_dy = dy;
		pPageView->GetDocument()->GetUndo()->AddItem(pUndoItem);
	}
	else
	{
		if (m_pResizeUndoItem) {
			pPageView->GetDocument()->GetUndo()->AddItem(m_pResizeUndoItem);
			m_pResizeUndoItem = NULL;
		}
		
	}
	

	_SetCursor(pPageView, pAnnot, rcAnnot, ptNew, pPageView->IsAnnotSelected(pAnnot));
	pPageView->GetContainView()->InvalidateView();
}

void CAmdEdt_PolygonAnnotHandler::Annot_CancelMoving(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, int nMovingType, const CPoint& ptOrigin, const CPoint& ptNew)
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
BOOL CAmdEdt_PolygonAnnotHandler::Annot_OnResizing(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, const CRect& rcOld, const CRect& rcNew, BOOL bFirst) {
	return FALSE;
}


CStringA CAmdEdt_PolygonAnnotHandler::GetSelectionType() {
	return "Annot_Polygon";
}
void* CAmdEdt_PolygonAnnotHandler::RemoveSelection(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData, void * RemData)
{
	return NULL;
}
void* CAmdEdt_PolygonAnnotHandler::AddSelection(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData, void * AddmData) {
	return NULL;
}
BOOL CAmdEdt_PolygonAnnotHandler::Selection_KeyDown(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData, UINT nKeyCode, UINT nFlags)
{
	if (0 != pSelData->GetSelectionType().CompareNoCase("Annot_Polygon")) {
		return FALSE;
	}

	iAmdEdt_PageView* pPageView = pDocument->GetCurPageView();
	if (NULL == pPageView) {
		return FALSE;
	}
	return m_BaseSelHandler.Selection_KeyDown(pDocument, pSelData, nKeyCode, nFlags);
}
BOOL CAmdEdt_PolygonAnnotHandler::Selection_KeyUp(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData, UINT nKeyCode, UINT nFlags) { return TRUE; }
BOOL CAmdEdt_PolygonAnnotHandler::Selection_KeyChar(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData, UINT nChar, UINT nFlags) { return TRUE; }
BOOL CAmdEdt_PolygonAnnotHandler::CanDelete(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData)
{
	return m_BaseSelHandler.CanDelete(pDocument, pSelData);
}
void CAmdEdt_PolygonAnnotHandler::DoDelete(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData)
{
	m_BaseSelHandler.DoDelete(pDocument, pSelData);
}
BOOL CAmdEdt_PolygonAnnotHandler::CanCopy(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData)
{
	return m_BaseSelHandler.CanCopy(pDocument, pSelData);
}
void CAmdEdt_PolygonAnnotHandler::DoCopy(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData)
{
	m_BaseSelHandler.DoCopy(pDocument, pSelData);
}
BOOL CAmdEdt_PolygonAnnotHandler::CanCut(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData)
{
	return m_BaseSelHandler.CanCut(pDocument, pSelData);
}
void CAmdEdt_PolygonAnnotHandler::DoCut(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData)
{
	m_BaseSelHandler.DoCut(pDocument, pSelData);
}
BOOL CAmdEdt_PolygonAnnotHandler::CanPaste(iAmdEdt_Document* pDocument)
{
	return m_BaseSelHandler.CanPaste(pDocument);
}
void CAmdEdt_PolygonAnnotHandler::DoPaste(iAmdEdt_Document* pDocument)
{
	m_BaseSelHandler.DoPaste(pDocument);
}
void CAmdEdt_PolygonAnnotHandler::AddCurMovingAnnot(const _CUR_MOVING_ANNOT_RECT& info)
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
void CAmdEdt_PolygonAnnotHandler::CleareCurMovingAnnot()
{
	int nInfos = m_arrCurMovingAnnots.GetSize();
	for (int i = 0; i < nInfos; i++) {
		_CUR_MOVING_ANNOT_RECT* p = m_arrCurMovingAnnots[i];
		delete p;
	}
	m_arrCurMovingAnnots.RemoveAll();
}

void CAmdEdt_PolygonAnnotHandler::ShowAnnotContextPane(IPDF_Annot* pAnnot, iAmdEdt_PageView* pPageView, const CPoint& point)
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
void CAmdEdt_PolygonAnnotHandler::CloseContextPane()
{
	if (m_pAnnotContextPane) {
		m_pAnnotContextPane->DestroyWindow();
		delete m_pAnnotContextPane;
		m_pAnnotContextPane = NULL;
	}
}
void CAmdEdt_PolygonAnnotHandler::HideAnnotContextPane()
{
	if (m_pAnnotContextPane) {
		if (m_pAnnotContextPane == m_pAnnotContextPane->GetCapture()) {
			ReleaseCapture();
		}
		m_pAnnotContextPane->ShowWindow(SW_HIDE);
	}
}