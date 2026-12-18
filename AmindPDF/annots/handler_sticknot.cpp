#include "pch.h"
#include "handler_sticknote.h"
#include "module_annots.h"
#include "../resource.h"
#include "../Amd_Language.h"
#include "../floatwnd/annot_panes.h"
#include "../floatwnd/floatingpane_place.h"
#include "../widgets/menu.h"
#include "../SkinMgr/SkinMgr.h"

CAmdEdt_StickNoteAnnotHandler::CAmdEdt_StickNoteAnnotHandler(iAmdEdt_App* pApp) : m_BaseSelHandler(pApp)
{
	m_pApp = pApp;
	m_pAnnotContextPane = NULL;
}
CAmdEdt_StickNoteAnnotHandler::~CAmdEdt_StickNoteAnnotHandler() {
	
	if (m_pAnnotContextPane) {
		m_pAnnotContextPane->DestroyWindow();
		delete m_pAnnotContextPane;
		m_pAnnotContextPane = NULL;
	}
}


int	CAmdEdt_StickNoteAnnotHandler::GetAnnotType() {
	return ANNOT_TYPE_TEXT;
}
CStringA CAmdEdt_StickNoteAnnotHandler::GetName() {
	return "Annot";
}
BOOL CAmdEdt_StickNoteAnnotHandler::CanAnswer(IPDF_Annot* pAnnot) {
	return pAnnot->GetType() == ANNOT_TYPE_TEXT;
}

void CAmdEdt_StickNoteAnnotHandler::RemoveAnnot(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot) {
	PDSDK_FloatRect rcAnnot = pAnnot->GetRect();
	pPageView->GetPDPage()->LoadAnnotList()->RemoveAnnot(pAnnot);
	if (pPageView->IsAnnotSelected(pAnnot)) {
		CAmdEdt_AnnotHandlerParam param(pAnnot, pPageView);
		pPageView->GetDocument()->RemoveSelection(&param);
	}

	pPageView->GetContainView()->OnDelAnnot(pPageView, pAnnot);

	CRect rc;
	pPageView->PDFToView(rcAnnot, rc);
	rc.InflateRect(10, 10);
	pPageView->GetContainView()->InvalidateViewRect(rc.left, rc.top, rc.right, rc.bottom);
}
void CAmdEdt_StickNoteAnnotHandler::Annot_OnDraw(IPDF_Annot* pAnnot, iAmdEdt_PageView* pPageView, CDC* pDC) {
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
		

		unsigned int clr = RGB(255, 255, 0);
		pAnnot->GetColor(clr);
		clr ^= 0x00AAAAAA;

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
				::LineTo(hDC, pInfo->m_rcCurMoving.left, pInfo->m_rcCurMoving.bottom);
				::LineTo(hDC, pInfo->m_rcCurMoving.right, pInfo->m_rcCurMoving.bottom);
				::LineTo(hDC, pInfo->m_rcCurMoving.right, pInfo->m_rcCurMoving.top);
				::LineTo(hDC, pInfo->m_rcCurMoving.left, pInfo->m_rcCurMoving.top);
			}
		}


		::MoveToEx(hDC, rcAnnot.left, rcAnnot.top, NULL);
		::LineTo(hDC, rcAnnot.left, rcAnnot.bottom);
		::LineTo(hDC, rcAnnot.right, rcAnnot.bottom);
		::LineTo(hDC, rcAnnot.right, rcAnnot.top);
		::LineTo(hDC, rcAnnot.left, rcAnnot.top);

		::SelectObject(hDC, hOldPen);
		::DeleteObject(hPen);

	}
	pCTM->Release();
}

BOOL CAmdEdt_StickNoteAnnotHandler::IsPointInAnnot(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, const CPoint& point)
{
	return FALSE;
}
BOOL CAmdEdt_StickNoteAnnotHandler::GetMovingType(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, const CPoint& point, int& nMovingType)
{
	PDSDK_FloatRect rc = pAnnot->GetRect();
	CRect rcAnnot;
	pPageView->PDFToView(rc, rcAnnot);

	if (rcAnnot.PtInRect(point)) {
		nMovingType = ANNOT_MOVINGTYPE_MOVING;
		return TRUE;
	}

	nMovingType = ANNOT_MOVINGTYPE_NONE;
	return FALSE;
}

BOOL CAmdEdt_StickNoteAnnotHandler::Annot_OnLButtonDown(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, const CPoint& point) {
	iAmdEdt_Tool* pCurTool = m_pApp->GetCurTool();
	if (pCurTool) {
		CStringA csName = pCurTool->GetName();
		if (0 == csName.CompareNoCase(TNAME_ERASER)) {
			return FALSE;
		}
	}
	CloseContextPane();
	
	
	CleareCurMovingAnnot();

BOOL isSelected = pPageView->IsAnnotSelected(pAnnot);
	m_bLBtnDown = TRUE;
	m_ptLBtnDown = point;
	m_ptOld = point;
	
	HCURSOR hCur = NULL;
	if (isSelected) {
		hCur = ::LoadCursor(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDC_CURSOR_SIZEALL));
	}
	else {
		::LoadCursor(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDC_CURSOR_SELECTANNOT));
	}
	::SetCursor(hCur);



	
	int nSelObjs = pPageView->GetDocument()->GetSelectionCount();
BOOL bOnlyRedrawThis = FALSE;
BOOL bCtrl = GetKeyState(VK_CONTROL) < 0;

	if (isSelected) {
		if (bCtrl) {
			CAmdEdt_AnnotHandlerParam param(pAnnot, pPageView);
			param.SetSelType("Annot_StickNote");
			pPageView->GetDocument()->RemoveSelection(&param);
			bOnlyRedrawThis = TRUE;
		}
		else {
		
			CAmdEdt_AnnotHandlerParam param(pAnnot, pPageView);
			param.SetSelType("Annot_StickNote");
			pPageView->GetDocument()->SetCaptureObj(&param);
		}

	}
	else {
		if (!bCtrl && nSelObjs > 0) {
			pPageView->GetDocument()->ClearSelection();
			bOnlyRedrawThis = FALSE;
		}
		CAmdEdt_AnnotHandlerParam param(pAnnot, pPageView);
		param.SetSelType("Annot_StickNote");
		pPageView->GetDocument()->AddSelection(&param);
	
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
	::DestroyCursor(hCur);
	return TRUE;
}
BOOL CAmdEdt_StickNoteAnnotHandler::Annot_OnLButtonUp(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, const CPoint& point) {
	iAmdEdt_Tool* pCurTool = m_pApp->GetCurTool();
	if (pCurTool) {
		CStringA csName = pCurTool->GetName();
		if (0 == csName.CompareNoCase(TNAME_ERASER)) {
			return FALSE;
		}
	}
	int nSels = pPageView->GetDocument()->GetSelectionCount();
	if (nSels > 0) {
		CAmdEdt_AnnotHandlerParam* pParam = (CAmdEdt_AnnotHandlerParam*)pPageView->GetDocument()->GetSelection(nSels - 1);
		if (pParam && pParam->GetPrivate() == pAnnot) {
			ShowAnnotContextPane(pAnnot, pPageView, point);
		}
	}
	m_bLBtnDown = FALSE;
	m_ptLBtnDown = CPoint(0, 0);
	this->CleareCurMovingAnnot();
	return TRUE;
}
void CAmdEdt_StickNoteAnnotHandler::ShowAnnotContextPane(IPDF_Annot* pAnnot, iAmdEdt_PageView* pPageView, const CPoint& point)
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
void CAmdEdt_StickNoteAnnotHandler::CloseContextPane()
{
	if (m_pAnnotContextPane) {
		if (m_pAnnotContextPane == m_pAnnotContextPane->GetCapture()) {
			ReleaseCapture();
		}
		m_pAnnotContextPane->ShowWindow(SW_HIDE);
	}
}
static int _GetDragPiontIndex(const CRect& rcSel, const CPoint& point) {
	LONG iOffset1 = DRAAWINGANNOT_SELECTED_WIDTH / 2 + DRAAWINGANNOT_INFLAT;
	LONG iOffset2 = DRAAWINGANNOT_SELECTED_WIDTH / 2 + 1 + DRAAWINGANNOT_INFLAT;

	CRect crTopLeft = CRect(rcSel.left - iOffset1, rcSel.top - iOffset1, rcSel.left + iOffset2, rcSel.top + iOffset2);
	if (crTopLeft.PtInRect(point)) return 1;

	CRect crLeft = CRect(rcSel.left - iOffset1, (rcSel.top + rcSel.bottom) / 2 - iOffset1, rcSel.left + iOffset2, (rcSel.top + rcSel.bottom) / 2 + iOffset2);
	if (crLeft.PtInRect(point)) return 2;

	CRect crBottomLeft = CRect(rcSel.left - iOffset1, rcSel.bottom - iOffset1, rcSel.left + iOffset2, rcSel.bottom + iOffset2);
	if (crBottomLeft.PtInRect(point)) return 3;

	CRect crBottom = CRect((rcSel.left + rcSel.right) / 2 - iOffset1, rcSel.bottom - iOffset1, (rcSel.left + rcSel.right) / 2 + iOffset2, rcSel.bottom + iOffset2);
	if (crBottom.PtInRect(point)) return 4;

	CRect crBottomRight = CRect(rcSel.right - iOffset1, rcSel.bottom - iOffset1, rcSel.right + iOffset2, rcSel.bottom + iOffset2);
	if (crBottomRight.PtInRect(point)) return 5;

	CRect crRight = CRect(rcSel.right - iOffset1, (rcSel.top + rcSel.bottom) / 2 - iOffset1, rcSel.right + iOffset2, (rcSel.top + rcSel.bottom) / 2 + iOffset2);
	if (crRight.PtInRect(point)) return 6;

	CRect crTopRight = CRect(rcSel.right - iOffset1, rcSel.top - iOffset1, rcSel.right + iOffset2, rcSel.top + iOffset2);
	if (crTopRight.PtInRect(point)) return 7;

	CRect crTop = CRect((rcSel.left + rcSel.right) / 2 - iOffset1, rcSel.top - iOffset1, (rcSel.left + rcSel.right) / 2 + iOffset2, rcSel.top + iOffset2);
	if (crTop.PtInRect(point)) return 8;

	return 0;
}
BOOL CAmdEdt_StickNoteAnnotHandler::Annot_OnLButtonDblClk(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, const CPoint& point) {
	CloseContextPane();
	pPageView->ShowPopupWnd(pAnnot, point, TRUE);
	return TRUE;
}

static void _SetCursor(const CRect& rcAnnot, const CPoint& point, BOOL bSel) {
	







































	
	HCURSOR hCursor = ::LoadCursor(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDC_CURSOR_SIZEALL));
	if (!bSel)
		hCursor = ::LoadCursor(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDC_CURSOR_SELECTANNOT));
	::SetCursor(hCursor);
	::DestroyCursor(hCursor);
}
BOOL CAmdEdt_StickNoteAnnotHandler::Annot_OnMouseMove(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, const CPoint& point) {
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
	_SetCursor(rcAnnot, point, bSelAnnot);
	if (nFlags == 0 && (!m_pAnnotContextPane || !m_pAnnotContextPane->IsWindowVisible())) {
		pPageView->ShowContentAsTip(pAnnot, point);
	}



	
	m_ptOld = point;

	return TRUE;
}
BOOL CAmdEdt_StickNoteAnnotHandler::Annot_OnMouseWheel(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, short zDelta, const CPoint& point) {
	CloseContextPane();
	return FALSE;
}
BOOL CAmdEdt_StickNoteAnnotHandler::Annot_OnRButtonDown(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, const CPoint& point) {

	CloseContextPane();
	pPageView->GetContainView()->SetDemoAnnot(pPageView, pAnnot, TRUE);
	BOOL isSelected = pPageView->IsAnnotSelected(pAnnot);
	if (!isSelected) {
		pPageView->GetDocument()->ClearSelection();
	}
	CAmdEdt_AnnotHandlerParam param(pAnnot, pPageView);
	param.SetSelType("Annot_StickNote");
	pPageView->GetDocument()->AddSelection(&param);

	CRect rcAnnot;
	PDSDK_FloatRect rc = pAnnot->GetRect();
	pPageView->PDFToView(rc, rcAnnot);
	rcAnnot.InflateRect(10, 10);
	pPageView->GetContainView()->InvalidateViewRect(rcAnnot.left, rcAnnot.top, rcAnnot.right, rcAnnot.bottom);

	return TRUE;
}
BOOL CAmdEdt_StickNoteAnnotHandler::Annot_OnRButtonUp(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, const CPoint& point) 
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
			
			
			ShowAnnotContextPane(pAnnot, pPageView, point);
		}

		break;
		default:
			break;
		}
	}
	
	return TRUE; 
}
BOOL CAmdEdt_StickNoteAnnotHandler::Annot_OnRButtonDblClk(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, const CPoint& point) { return TRUE; }
void CAmdEdt_StickNoteAnnotHandler::Annot_OnMoving(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, int nMovingType, const CPoint& ptOrigin, const CPoint& ptOld,
	const CPoint& ptNew, BOOL bFirst) {
	PDSDK_FloatRect rc = pAnnot->GetRect();
	CRect rcAnnot;
	pPageView->PDFToView(rc, rcAnnot);

	CRect rcOld = rcAnnot;
	CPoint ptOffsetOld = ptOld - ptOrigin;
	rcOld.OffsetRect(ptOffsetOld);

	CRect rcCur = rcAnnot;
	CPoint ptOffset = ptNew - ptOrigin;
	rcCur.OffsetRect(ptOffset);




	_CUR_MOVING_ANNOT_RECT info;
	info.m_pCurMovingAnnot = pAnnot;
	info.m_rcCurMoving = rcCur;
	AddCurMovingAnnot(info);


	pPageView->GetContainView()->InvalidateView();

}
void CAmdEdt_StickNoteAnnotHandler::Annot_OnMoved(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, int nMovingType, const CPoint& ptOrigin, const CPoint& ptNew) {

	CleareCurMovingAnnot();

	PDSDK_FloatRect rc = pAnnot->GetRect();
	CRect rcAnnot;
	pPageView->PDFToView(rc, rcAnnot);

	CRect rcCur = rcAnnot;
	CPoint ptOffset = ptNew - ptOrigin;
	rcCur.OffsetRect(ptOffset);

	PDSDK_FloatPoint ptOrg;
	pPageView->ViewToPDF(ptOrigin, ptOrg);
	PDSDK_FloatPoint ptCur;
	pPageView->ViewToPDF(ptNew, ptCur);
	float dx = ptCur.x - ptOrg.x;
	float dy = ptCur.y - ptOrg.y;
	float ax = abs(dx);
	float ay = abs(dy);
	if (ax < 1.0f && ay < 1.f) {
		return;
	}
	pAnnot->Move(dx, dy);


	CRect rcInv = rcCur;
	rcInv.InflateRect(5, 5);
	pPageView->GetContainView()->InvalidateViewRect(rcInv.left, rcInv.top, rcInv.right, rcInv.bottom);
	rcInv = rcAnnot;
	rcInv.InflateRect(10, 10);
	pPageView->GetContainView()->InvalidateViewRect(rcInv.left, rcInv.top, rcInv.right, rcInv.bottom);


}
void CAmdEdt_StickNoteAnnotHandler::Annot_CancelMoving(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, int nMovingType, const CPoint& ptOrigin, const CPoint& ptNew)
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
BOOL CAmdEdt_StickNoteAnnotHandler::Annot_OnResizing(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, const CRect& rcOld, const CRect& rcNew, BOOL bFirst) {
	return FALSE;
}


CStringA CAmdEdt_StickNoteAnnotHandler::GetSelectionType() {
	return "Annot_StickNote";
}
void* CAmdEdt_StickNoteAnnotHandler::RemoveSelection(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData, void * RemData)
{
	return NULL;
}
void* CAmdEdt_StickNoteAnnotHandler::AddSelection(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData, void * AddmData) {
	return NULL;
}
BOOL CAmdEdt_StickNoteAnnotHandler::Selection_KeyDown(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData, UINT nKeyCode, UINT nFlags)
{
	if (0 != pSelData->GetSelectionType().CompareNoCase("Annot_StickNote") ) {
		return FALSE;
	}

	return m_BaseSelHandler.Selection_KeyDown(pDocument, pSelData, nKeyCode, nFlags);
}
BOOL CAmdEdt_StickNoteAnnotHandler::Selection_KeyUp(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData, UINT nKeyCode, UINT nFlags) { return TRUE; }
BOOL CAmdEdt_StickNoteAnnotHandler::Selection_KeyChar(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData, UINT nChar, UINT nFlags) { return TRUE; }
BOOL CAmdEdt_StickNoteAnnotHandler::CanDelete(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData)
{
	return m_BaseSelHandler.CanDelete(pDocument, pSelData);
}
void CAmdEdt_StickNoteAnnotHandler::DoDelete(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData)
{
	m_BaseSelHandler.DoDelete(pDocument, pSelData);
}
BOOL CAmdEdt_StickNoteAnnotHandler::CanCopy(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData)
{
	return m_BaseSelHandler.CanCopy(pDocument, pSelData);
}
void CAmdEdt_StickNoteAnnotHandler::DoCopy(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData)
{
	m_BaseSelHandler.DoCopy(pDocument, pSelData);
}
BOOL CAmdEdt_StickNoteAnnotHandler::CanCut(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData)
{
	return m_BaseSelHandler.CanCut(pDocument, pSelData);
}
void CAmdEdt_StickNoteAnnotHandler::DoCut(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData)
{
	m_BaseSelHandler.DoCut(pDocument, pSelData);
}
BOOL CAmdEdt_StickNoteAnnotHandler::CanPaste(iAmdEdt_Document* pDocument)
{
	return m_BaseSelHandler.CanPaste(pDocument);
}
void CAmdEdt_StickNoteAnnotHandler::DoPaste(iAmdEdt_Document* pDocument)
{
	m_BaseSelHandler.DoPaste(pDocument);
}
void CAmdEdt_StickNoteAnnotHandler::AddCurMovingAnnot(const _CUR_MOVING_ANNOT_RECT& info)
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
void CAmdEdt_StickNoteAnnotHandler::CleareCurMovingAnnot()
{
	int nInfos = m_arrCurMovingAnnots.GetSize();
	for (int i = 0; i < nInfos; i++) {
		_CUR_MOVING_ANNOT_RECT* p = m_arrCurMovingAnnots[i];
		delete p;
	}
	m_arrCurMovingAnnots.RemoveAll();
}