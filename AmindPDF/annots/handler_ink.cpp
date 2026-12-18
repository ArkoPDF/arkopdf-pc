#include "pch.h"
#include "module_annots.h"
#include "../floatwnd/freetext_panes.h"
#include "handler_ink.h"
#include "../resource.h"
#include "annot_undo.h"
#include "../Amd_Language.h"
#include "../floatwnd/annot_panes.h"
#include "../floatwnd/floatingpane_place.h"
#include "../widgets/menu.h"
#include "../SkinMgr/SkinMgr.h"

CAmdEdt_InkAnnotHandler::CAmdEdt_InkAnnotHandler(iAmdEdt_App* pApp) : m_BaseSelHandler(pApp)
{
	m_pApp = pApp;
	m_pAnnotContextPane = NULL;
}
CAmdEdt_InkAnnotHandler::~CAmdEdt_InkAnnotHandler() {
	CloseContextPane();
}


int	CAmdEdt_InkAnnotHandler::GetAnnotType() {
	return ANNOT_TYPE_INK;
}
CStringA CAmdEdt_InkAnnotHandler::GetName() {
	return "Annot";
}
BOOL CAmdEdt_InkAnnotHandler::CanAnswer(IPDF_Annot* pAnnot) {
	return pAnnot->GetType() == ANNOT_TYPE_INK;
}

void CAmdEdt_InkAnnotHandler::RemoveAnnot(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot) {
	PDSDK_FloatRect rcAnnot = pAnnot->GetRect();
	pPageView->GetPDPage()->LoadAnnotList()->RemoveAnnot(pAnnot);
	
	pPageView->GetContainView()->OnDelAnnot(pPageView, pAnnot);

	CRect rc;
	pPageView->PDFToView(rcAnnot, rc);
	pPageView->GetContainView()->InvalidateViewRect(rc.left, rc.top, rc.right, rc.bottom);
}
static void _GetInkAnnotDragRects(IPDF_Annot* pAnnot, const CRect& rcAnnot, CArray<CRect, CRect&>& arrRect)
{
	
	CRect rcBox = rcAnnot;
	rcBox.InflateRect(ANNOT_SEL_MARGIN, ANNOT_SEL_MARGIN);
	LONG iOffset1 = DRAAWINGANNOT_SELECTED_WIDTH;
	LONG iOffset2 = DRAAWINGANNOT_SELECTED_WIDTH + 1;

	CRect rcLT(rcBox.left - iOffset1, rcBox.top - iOffset1, rcBox.left + iOffset2, rcBox.top + iOffset2);
	arrRect.Add(rcLT);

	CRect rcLC(rcBox.left - iOffset1, (rcBox.top + rcBox.bottom) / 2 - iOffset1, rcBox.left + iOffset2, (rcBox.top + rcBox.bottom) / 2 + iOffset2);
	arrRect.Add(rcLC);

	CRect rcLB(rcBox.left - iOffset1, rcBox.bottom - iOffset1, rcBox.left + iOffset2, rcBox.bottom + iOffset2);
	arrRect.Add(rcLB);

	CRect rcBC((rcBox.left + rcBox.right) / 2 - iOffset1, rcBox.bottom - iOffset1, (rcBox.left + rcBox.right) / 2 + iOffset2, rcBox.bottom + iOffset2);
	arrRect.Add(rcBC);

	CRect rcRB(rcBox.right - iOffset1, rcBox.bottom - iOffset1, rcBox.right + iOffset2, rcBox.bottom + iOffset2);
	arrRect.Add(rcRB);

	CRect rcRC(rcBox.right - iOffset1, (rcBox.top + rcBox.bottom) / 2 - iOffset1, rcBox.right + iOffset2, (rcBox.top + rcBox.bottom) / 2 + iOffset2);
	arrRect.Add(rcRC);

	CRect rcRT(rcBox.right - iOffset1, rcBox.top - iOffset1, rcBox.right + iOffset2, rcBox.top + iOffset2);
	arrRect.Add(rcRT);

	CRect rcTC((rcBox.left + rcBox.right) / 2 - iOffset1, rcBox.top - iOffset1, (rcBox.left + rcBox.right) / 2 + iOffset2, rcBox.top + iOffset2);
	arrRect.Add(rcTC);
}
void CAmdEdt_InkAnnotHandler::Annot_OnDraw(IPDF_Annot* pAnnot, iAmdEdt_PageView* pPageView, CDC* pDC) {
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
		if (hDC) {
			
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

			
			Gdiplus::Graphics g(hDC);
			g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
			CSkinMgr::DrawAnnotSelectionBox(g, rcAnnot, TRUE);

			::SelectObject(hDC, hOldPen);
			::DeleteObject(hPen);
		}

	}
	pCTM->Release();
}
static int _AnnotMovingTypes[8] = { ANNOT_MOVINGTYPE_LEFTTOP , ANNOT_MOVINGTYPE_LEFTCENTER , ANNOT_MOVINGTYPE_LEFTBOTTOM , ANNOT_MOVINGTYPE_BOTTOMCENTER ,
ANNOT_MOVINGTYPE_RIGHTBOTTOM, ANNOT_MOVINGTYPE_RIGHTCENTER , ANNOT_MOVINGTYPE_RIGHTTOP , ANNOT_MOVINGTYPE_TOPCENTER };
BOOL CAmdEdt_InkAnnotHandler::GetMovingType(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, const CPoint& point, int& nMovingType)
{
	PDSDK_FloatRect rc = pAnnot->GetRect();
	CRect rcAnnot;
	pPageView->PDFToView(rc, rcAnnot);

	CArray<CRect, CRect&> arrRect;
	_GetInkAnnotDragRects(pAnnot, rcAnnot, arrRect);
	int nRects = arrRect.GetSize();
	if (nRects > 8) nRects = 8;
	for (int i = 0; i < nRects; i++) {
		CRect rc = arrRect.GetAt(i);
		if (rc.PtInRect(point)) {
			nMovingType =  _AnnotMovingTypes[i];
			return TRUE;
		}
	}

	if (rcAnnot.PtInRect(point)) {
		nMovingType = ANNOT_MOVINGTYPE_MOVING;
		return TRUE;
	}

	nMovingType = ANNOT_MOVINGTYPE_NONE;
	return FALSE;
}

BOOL CAmdEdt_InkAnnotHandler::IsPointInAnnot(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, const CPoint& point)
{
	PDSDK_FloatRect rcAnnot = pAnnot->GetRect();
	CRect rcWin;
	pPageView->PDFToView(rcAnnot, rcWin);
	if (pPageView->IsAnnotSelected(pAnnot)) {
		CArray<CRect, CRect&> arrRect;
		_GetInkAnnotDragRects(pAnnot, rcWin, arrRect);
		int nRects = arrRect.GetSize();
		if (nRects > 8) nRects = 8;
		for (int i = 0; i < nRects; i++) {
			CRect rc = arrRect.GetAt(i);
			if (rc.PtInRect(point)) {
				return TRUE;
			}
		}
		rcWin.InflateRect(ANNOT_SEL_MARGIN + DRAAWINGANNOT_SELECTED_WIDTH,
			ANNOT_SEL_MARGIN + DRAAWINGANNOT_SELECTED_WIDTH);
	}
	
	if (rcWin.PtInRect(point)) {
		return TRUE;
	}
	return FALSE;
}
void CAmdEdt_InkAnnotHandler::SetAnnotBorderColor(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, unsigned int  clr)
{
	iAmdEdt_AnnotHandler::SetAnnotBorderColor(pPageView, pAnnot, clr);
	if (m_pApp) {
		m_pApp->SetAnnotCurrentColor(pAnnot->GetType(), clr);
	}
}
void CAmdEdt_InkAnnotHandler::SetAnnotFillColor(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, unsigned int clrFill)
{
	iAmdEdt_AnnotHandler::SetAnnotFillColor(pPageView, pAnnot, clrFill);
	if (m_pApp) {
		m_pApp->SetAnnotCurrentColor(pAnnot->GetType(), clrFill);
	}
}

static int _GetDragPiontIndex(IPDF_Annot* pAnnot, const CRect rcAnnot, const CPoint& point) {

	CArray<CRect, CRect&> arrRect;
	_GetInkAnnotDragRects(pAnnot, rcAnnot, arrRect);
	int nRects = arrRect.GetSize();
	if (nRects > 8) nRects = 8;
	for (int i = 0; i < nRects; i++) {
		CRect rc = arrRect.GetAt(i);
		if (rc.PtInRect(point)) {

			return i + 1;
		}
	}

	return 0;
}
void CAmdEdt_InkAnnotHandler::ShowAnnotContextPane(IPDF_Annot* pAnnot, iAmdEdt_PageView* pPageView, const CPoint& point)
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
void CAmdEdt_InkAnnotHandler::CloseContextPane()
{
	if (m_pAnnotContextPane) {
		m_pAnnotContextPane->DestroyWindow();
		delete m_pAnnotContextPane;
		m_pAnnotContextPane = NULL;
	}
}
void CAmdEdt_InkAnnotHandler::HideAnnotContextPane()
{
	






	if (m_pAnnotContextPane) {
		
		m_pAnnotContextPane->ShowWindow(SW_HIDE);
	}
}
static void _SetCursor(IPDF_Annot* pAnnot, const CRect& rcAnnot, const CPoint& point, BOOL bSel) {
	int iCur = _GetDragPiontIndex(pAnnot, rcAnnot, point);
	HCURSOR hCursor = ::LoadCursor(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDC_CURSOR_SIZEALL));
	switch (iCur)
	{
	case 1:
		hCursor = ::LoadCursor(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDC_CURSOR_SIZENWSE));
		break;
	case 2:
		hCursor = ::LoadCursor(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDC_CURSOR_SIZEWE));
		break;
	case 3:
		hCursor = ::LoadCursor(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDC_CURSOR_SIZENESW));
		break;
	case 4:
		hCursor = ::LoadCursor(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDC_CURSOR_SIZENS));
		break;
	case 5:
		hCursor = ::LoadCursor(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDC_CURSOR_SIZENWSE));
		break;
	case 6:
		hCursor = ::LoadCursor(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDC_CURSOR_SIZEWE));
		break;
	case 7:
		hCursor = ::LoadCursor(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDC_CURSOR_SIZENESW));
		break;
	case 8:
		hCursor = ::LoadCursor(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDC_CURSOR_SIZENS));
		break;
	default:
	{
		if (!bSel)
			hCursor = ::LoadCursor(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDC_CURSOR_SELECTANNOT));
	}
	break;
	}
	::SetCursor(hCursor);
	::DestroyCursor(hCursor);
	
}


BOOL CAmdEdt_InkAnnotHandler::Annot_OnLButtonDown(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, const CPoint& point) {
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
	_SetCursor(pAnnot, rcAnnot, point, TRUE);
	pPageView->GetContainView()->SetDemoAnnot(pPageView, pAnnot, TRUE);
	

	
	int nSelObjs = pPageView->GetDocument()->GetSelectionCount();
BOOL bOnlyRedrawThis = FALSE;
BOOL bCtrl = GetKeyState(VK_CONTROL) < 0;
	
	if (isSelected) {
		if (bCtrl) {
			CAmdEdt_AnnotHandlerParam param(pAnnot, pPageView);
			param.SetSelType("Annot_Ink");
			pPageView->GetDocument()->RemoveSelection(&param);
			bOnlyRedrawThis = TRUE;
		}
		else {
			








			CAmdEdt_AnnotHandlerParam param(pAnnot, pPageView);
			param.SetSelType("Annot_Ink");
			
			pPageView->GetDocument()->SetCaptureObj(&param);
		}
		
	}
	else {
		if (!bCtrl && nSelObjs > 0) {
			pPageView->GetDocument()->ClearSelection();
			bOnlyRedrawThis = FALSE;
		}
		CAmdEdt_AnnotHandlerParam param(pAnnot, pPageView);
		param.SetSelType("Annot_Ink");
		pPageView->GetDocument()->AddSelection(&param);
	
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
		
	} else{
		rcAnnot.InflateRect(10, 10);
		pPageView->GetContainView()->InvalidateViewRect(rcAnnot.left, rcAnnot.top, rcAnnot.right, rcAnnot.bottom);
	}
	return TRUE;
}
BOOL CAmdEdt_InkAnnotHandler::Annot_OnLButtonUp(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, const CPoint& point) {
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
			
			CloseContextPane();
			AmdMeasureBar_Show(pAnnot, pPageView, m_pApp);
		}
	}
	m_bLBtnDown = FALSE;
	m_ptLBtnDown = CPoint(0,0);
	this->CleareCurMovingAnnot();
	
	return TRUE;
}

BOOL CAmdEdt_InkAnnotHandler::Annot_OnLButtonDblClk(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, const CPoint& point) {
	HideAnnotContextPane();
	pPageView->ShowPopupWnd(pAnnot,point, TRUE);
	return TRUE;
}

BOOL CAmdEdt_InkAnnotHandler::Annot_OnMouseMove(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, const CPoint& point) {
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
	_SetCursor(pAnnot, rcAnnot, point, bSelAnnot);
	if (nFlags == 0 && (!m_pAnnotContextPane || !m_pAnnotContextPane->IsWindowVisible())) {
		pPageView->ShowContentAsTip(pAnnot, point);
	}



	
	m_ptOld = point;

	return TRUE;
}
BOOL CAmdEdt_InkAnnotHandler::Annot_OnMouseWheel(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, short zDelta, const CPoint& point) {
	
	HideAnnotContextPane();
	return FALSE;
}
BOOL CAmdEdt_InkAnnotHandler::Annot_OnRButtonDown(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, const CPoint& point) {
	
	HideAnnotContextPane();
	pPageView->GetContainView()->SetDemoAnnot(pPageView, pAnnot, TRUE);
	

	BOOL isSelected = pPageView->IsAnnotSelected(pAnnot);
	if (!isSelected) {
		pPageView->GetDocument()->ClearSelection();
	}
	CAmdEdt_AnnotHandlerParam param(pAnnot, pPageView);
	param.SetSelType("Annot_Ink");
	pPageView->GetDocument()->AddSelection(&param);

	CRect rcAnnot;
	PDSDK_FloatRect rc = pAnnot->GetRect();
	pPageView->PDFToView(rc, rcAnnot);
	rcAnnot.InflateRect(10, 10);
	pPageView->GetContainView()->InvalidateViewRect(rcAnnot.left, rcAnnot.top, rcAnnot.right, rcAnnot.bottom);
	return TRUE;
}
BOOL CAmdEdt_InkAnnotHandler::Annot_OnRButtonUp(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, const CPoint& point)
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
BOOL CAmdEdt_InkAnnotHandler::Annot_OnRButtonDblClk(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, const CPoint& point){ return TRUE; }
void CAmdEdt_InkAnnotHandler::Annot_OnMoving(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, int nMovingType, const CPoint& ptOrigin, const CPoint& ptOld,
	const CPoint& ptNew, BOOL bFirst) {
	if (nMovingType == ANNOT_MOVINGTYPE_NONE) {
		return;
	}

	PDSDK_FloatRect rc = pAnnot->GetRect();
	CRect rcAnnot;
	pPageView->PDFToView(rc, rcAnnot);

	CPoint ptOffsetOld = ptOld - ptOrigin;
	CPoint ptOffset = ptNew - ptOrigin;
	CRect rcOld = rcAnnot;
	CRect rcCur = rcAnnot;

	int iCursor = IDC_CURSOR_SIZEALL;
	switch (nMovingType)
	{
	case ANNOT_MOVINGTYPE_MOVING:
		rcOld.OffsetRect(ptOffsetOld);
		rcCur.OffsetRect(ptOffset);
		break;
	case ANNOT_MOVINGTYPE_LEFTTOP:
		rcCur.left = ptNew.x;
		rcCur.top = ptNew.y;
		iCursor = IDC_CURSOR_SIZENWSE;
		break;
	case ANNOT_MOVINGTYPE_LEFTCENTER:
		rcCur.left = ptNew.x;
		iCursor = IDC_CURSOR_SIZEWE;
		break;
	case ANNOT_MOVINGTYPE_LEFTBOTTOM:
		rcCur.left = ptNew.x;
		rcCur.bottom = ptNew.y;
		iCursor = IDC_CURSOR_SIZENESW;
		break;
	case ANNOT_MOVINGTYPE_BOTTOMCENTER:
		rcCur.bottom = ptNew.y;
		iCursor = IDC_CURSOR_SIZENS;
		break;
	case ANNOT_MOVINGTYPE_RIGHTBOTTOM:
		rcCur.right = ptNew.x;
		rcCur.bottom = ptNew.y;
		iCursor = IDC_CURSOR_SIZENWSE;
		break;
	case ANNOT_MOVINGTYPE_RIGHTCENTER:
		iCursor = IDC_CURSOR_SIZENESW;
		rcCur.right = ptNew.x;
		break;
	case ANNOT_MOVINGTYPE_RIGHTTOP:
		rcCur.right = ptNew.x;
		rcCur.top = ptNew.y;
		iCursor = IDC_CURSOR_SIZENESW;
		break;
	case ANNOT_MOVINGTYPE_TOPCENTER:
		rcCur.top = ptNew.y;
		iCursor = IDC_CURSOR_SIZENS;
		break;
	default:
		break;
	}
	
	_CUR_MOVING_ANNOT_RECT info;
	info.m_pCurMovingAnnot = pAnnot;
	info.m_rcCurMoving = rcCur;
	AddCurMovingAnnot(info);

	HCURSOR hCursor = ::LoadCursor(AfxGetInstanceHandle(), MAKEINTRESOURCE(iCursor));
	::SetCursor(hCursor);
	::DestroyCursor(hCursor);


	pPageView->GetContainView()->InvalidateView();




	

}
void CAmdEdt_InkAnnotHandler::Annot_OnMoved(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, int nMovingType, const CPoint& ptOrigin, const CPoint& ptNew) {

	CleareCurMovingAnnot();

	PDSDK_FloatRect rc = pAnnot->GetRect();
	CRect rcAnnot;
	pPageView->PDFToView(rc, rcAnnot);

	CRect rcCur = rcAnnot;
	CPoint ptOffset = ptNew - ptOrigin;

	switch (nMovingType)
	{
	case ANNOT_MOVINGTYPE_MOVING:
	{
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

		CAmdEdt_AnnotUndo_Move* pUndoItem = new CAmdEdt_AnnotUndo_Move(pPageView->GetDocument(), pPageView->GetPageViewIndex(),
			pPageView->GetPDPage()->GetHandler(), pAnnot->GetAnnotHandler(), NULL);
		pUndoItem->m_dx = dx;
		pUndoItem->m_dy = dy;
		pPageView->GetDocument()->GetUndo()->AddItem(pUndoItem);
		pPageView->GetDocument()->SetChanged(TRUE);
		DWORD dwFlag = pPageView->GetModifyFlags();
		pPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_ANNOTS);
	}
		
		break;
	case ANNOT_MOVINGTYPE_LEFTTOP:
		rcCur.left = ptNew.x;
		rcCur.top = ptNew.y;
		break;
	case ANNOT_MOVINGTYPE_LEFTCENTER:
		rcCur.left = ptNew.x;
		break;
	case ANNOT_MOVINGTYPE_LEFTBOTTOM:
		rcCur.left = ptNew.x;
		rcCur.bottom = ptNew.y;
		break;
	case ANNOT_MOVINGTYPE_BOTTOMCENTER:
		rcCur.bottom = ptNew.y;
		break;
	case ANNOT_MOVINGTYPE_RIGHTBOTTOM:
		rcCur.right = ptNew.x;
		rcCur.bottom = ptNew.y;
		break;
	case ANNOT_MOVINGTYPE_RIGHTCENTER:
		rcCur.right = ptNew.x;
		break;
	case ANNOT_MOVINGTYPE_RIGHTTOP:
		rcCur.right = ptNew.x;
		rcCur.top = ptNew.y;
		break;
	case ANNOT_MOVINGTYPE_TOPCENTER:
		rcCur.top = ptNew.y;
	
		break;
	default:
		break;
	}
	if (nMovingType > ANNOT_MOVINGTYPE_MOVING) {
		PDSDK_FloatRect rcNew;
		pPageView->ViewToPDF(rcCur, rcNew);

		pAnnot->ScaleToRect(rcNew);
		pPageView->GetDocument()->SetChanged(TRUE);
		DWORD dwFlag = pPageView->GetModifyFlags();
		pPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_ANNOTS);
	}

	pPageView->GetContainView()->InvalidateView();

	
}
void CAmdEdt_InkAnnotHandler::Annot_CancelMoving(iAmdEdt_PageView* pPageView,  IPDF_Annot* pAnnot, int nMovingType, const CPoint& ptOrigin, const CPoint& ptNew)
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
BOOL CAmdEdt_InkAnnotHandler::Annot_OnResizing(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, const CRect& rcOld, const CRect& rcNew, BOOL bFirst) {
	return FALSE;
}


CStringA CAmdEdt_InkAnnotHandler::GetSelectionType() {
	return "Annot_Ink";
}
void* CAmdEdt_InkAnnotHandler::RemoveSelection(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData, void * RemData) 
{ return NULL; }
void* CAmdEdt_InkAnnotHandler::AddSelection(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData, void * AddmData) {
	return NULL; 
}
BOOL CAmdEdt_InkAnnotHandler::Selection_KeyDown(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData, UINT nKeyCode, UINT nFlags)
{ 
	if (0 != pSelData->GetSelectionType().CompareNoCase("Annot_Ink")) {
		return FALSE;
	}
	
	return m_BaseSelHandler.Selection_KeyDown(pDocument, pSelData, nKeyCode, nFlags);
}
BOOL CAmdEdt_InkAnnotHandler::Selection_KeyUp(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData, UINT nKeyCode, UINT nFlags){ return TRUE; }
BOOL CAmdEdt_InkAnnotHandler::Selection_KeyChar(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData, UINT nChar, UINT nFlags){ return TRUE; }
BOOL CAmdEdt_InkAnnotHandler::CanDelete(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData)
{
	return m_BaseSelHandler.CanDelete(pDocument, pSelData);
}
void CAmdEdt_InkAnnotHandler::DoDelete(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData)
{
	m_BaseSelHandler.DoDelete(pDocument, pSelData);
}
BOOL CAmdEdt_InkAnnotHandler::CanCopy(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData)
{
	return m_BaseSelHandler.CanCopy(pDocument, pSelData);
}
void CAmdEdt_InkAnnotHandler::DoCopy(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData)
{
	m_BaseSelHandler.DoCopy(pDocument, pSelData);
}
BOOL CAmdEdt_InkAnnotHandler::CanCut(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData)
{
	return m_BaseSelHandler.CanCut(pDocument, pSelData);
}
void CAmdEdt_InkAnnotHandler::DoCut(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData)
{
	m_BaseSelHandler.DoCut(pDocument, pSelData);
}
BOOL CAmdEdt_InkAnnotHandler::CanPaste(iAmdEdt_Document* pDocument)
{
	return m_BaseSelHandler.CanPaste(pDocument);
}
void CAmdEdt_InkAnnotHandler::DoPaste(iAmdEdt_Document* pDocument)
{
	m_BaseSelHandler.DoPaste(pDocument);
}
void CAmdEdt_InkAnnotHandler::AddCurMovingAnnot(const _CUR_MOVING_ANNOT_RECT& info)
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
void CAmdEdt_InkAnnotHandler::CleareCurMovingAnnot()
{
	int nInfos = m_arrCurMovingAnnots.GetSize();
	for (int i = 0; i < nInfos; i++) {
		_CUR_MOVING_ANNOT_RECT* p = m_arrCurMovingAnnots[i];
		delete p;
	}
	m_arrCurMovingAnnots.RemoveAll();
}