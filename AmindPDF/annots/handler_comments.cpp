#include "pch.h"
#include "handler_comments.h"
#include "tool_freetext.h"   
#include "module_annots.h"
#include "annot_undo.h"
#include "../resource.h"
#include "../Amd_Language.h"
#include "../floatwnd/annot_panes.h"
#include "../floatwnd/floatingpane_place.h"
#include "../widgets/menu.h"
#include "../SkinMgr/SkinMgr.h"
#include "../PDSDK/include/ipdf_base.h"
#include "../PDSDK/include/ipdf_xml.h"
#include "../PDSDK/include/ipdf_annots.h"
#include "../PDSDK/include/ipdf_paragraph.h"
#include "../PDSDK/include/ipdf_document.h"

CAmdEdt_CommentsHandler::CAmdEdt_CommentsHandler(iAmdEdt_App* pApp) : m_BaseSelHandler(pApp)
{
	m_pApp = pApp;
	m_nAnnotType = ANNOT_TYPE_UNKNOW;
	m_pAnnotContextPane = NULL;
}
CAmdEdt_CommentsHandler::~CAmdEdt_CommentsHandler() {
	
	if (m_pAnnotContextPane) {
		m_pAnnotContextPane->DestroyWindow();
		delete m_pAnnotContextPane;
		m_pAnnotContextPane = NULL;
	}
}


int	CAmdEdt_CommentsHandler::GetAnnotType() {
	return m_nAnnotType;
}
CStringA CAmdEdt_CommentsHandler::GetName() {
	return "Annot";
}
BOOL CAmdEdt_CommentsHandler::CanAnswer(IPDF_Annot* pAnnot) {
	return pAnnot->GetType() == m_nAnnotType;
}

void CAmdEdt_CommentsHandler::RemoveAnnot(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot) {
	OnAnnotRemoved(pPageView, pAnnot);
	PDSDK_FloatRect rcAnnot = pAnnot->GetRect();
	pPageView->GetPDPage()->LoadAnnotList()->RemoveAnnot(pAnnot);
	pPageView->GetContainView()->OnDelAnnot(pPageView, pAnnot);

	CRect rc;
	pPageView->PDFToView(rcAnnot, rc);
	pPageView->GetContainView()->InvalidateViewRect(rc.left, rc.top, rc.right, rc.bottom);
}

void CAmdEdt_CommentsHandler::Annot_OnDraw(IPDF_Annot* pAnnot, iAmdEdt_PageView* pPageView, CDC* pDC) {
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
		DrawAnnotSelection(pAnnot, pPageView, pDC);
	}
	pCTM->Release();
}





void CAmdEdt_CommentsHandler::DrawAnnotSelection(IPDF_Annot* pAnnot, iAmdEdt_PageView* pPageView, CDC* pDC)
{
	PDSDK_FloatRect rc = pAnnot->GetRect();
	CRect rcAnnot;
	pPageView->PDFToView(rc, rcAnnot);

	unsigned int clr = RGB(255, 0, 0);
	pAnnot->GetColor(clr);
	clr ^= 0x00AAAAAA;

	HDC hDC = pDC->GetSafeHdc();

	
	LOGBRUSH lb;
	lb.lbStyle = BS_SOLID;
	lb.lbColor = clr;
	lb.lbHatch = 0;
	HPEN hPen = ::ExtCreatePen(PS_GEOMETRIC | PS_SOLID, 1, &lb, 0, NULL);
	HPEN hOldPen = (HPEN)::SelectObject(hDC, hPen);

	::MoveToEx(hDC, rcAnnot.left, rcAnnot.top, NULL);
	::LineTo(hDC, rcAnnot.left, rcAnnot.bottom);
	::LineTo(hDC, rcAnnot.right, rcAnnot.bottom);
	::LineTo(hDC, rcAnnot.right, rcAnnot.top);
	::LineTo(hDC, rcAnnot.left, rcAnnot.top);

	::SelectObject(hDC, hOldPen);
	::DeleteObject(hPen);
}








void CAmdEdt_FreeTextAnnotHandler::DrawAnnotSelection(IPDF_Annot* pAnnot, iAmdEdt_PageView* pPageView, CDC* pDC)
{
	if (NULL == pAnnot || NULL == pPageView || NULL == pDC) {
		return;
	}
	const COLORREF clrSel = ANNOT_SEL_COLOR;
	int nType = pAnnot->GetFreeTextType();	

	PDSDK_FloatRect rcPdf = pAnnot->GetRect();
	CRect rcBox;
	pPageView->PDFToView(rcPdf, rcBox);

	







	PDSDK_FloatRect rcText;
	if (!pAnnot->GetTextRect(&rcText)) {
		rcText = rcPdf;
	}
	CRect rcTextBox;
	pPageView->PDFToView(rcText, rcTextBox);
	




	CRect rcFrame = rcBox;		
	if (nType == 2) {
		
		PDSDK_FloatRect rcFramePdf = rcText;
		rcFramePdf.left -= 3.f; rcFramePdf.bottom -= 3.f;
		rcFramePdf.right += 3.f; rcFramePdf.top += 3.f;
		pPageView->PDFToView(rcFramePdf, rcFrame);
	}

	
	
	CRect rcOutline = (nType == 2) ? rcBox : rcFrame;
	CPoint ptAnchor(0, 0);
	BOOL bHasAnchor = FALSE;
	if (nType == 2) {
		PDSDK_FloatPoint ptPdf;
		ptPdf.x = ptPdf.y = 0.f;
		if (pAnnot->GetCalloutPoint(ptPdf.x, ptPdf.y)) {
			pPageView->PDFToView(ptPdf, ptAnchor);
			rcOutline.UnionRect(rcBox, CRect(ptAnchor, ptAnchor));
			bHasAnchor = TRUE;
		}
	}

	HDC hDC = pDC->GetSafeHdc();

	
	LOGBRUSH lb;
	lb.lbStyle = BS_SOLID;
	lb.lbColor = clrSel;
	lb.lbHatch = 0;
	HPEN hPen = ::ExtCreatePen(PS_GEOMETRIC | PS_SOLID, 1, &lb, 0, NULL);
	HPEN hOldPen = (HPEN)::SelectObject(hDC, hPen);
	::MoveToEx(hDC, rcOutline.left, rcOutline.top, NULL);
	::LineTo(hDC, rcOutline.left, rcOutline.bottom);
	::LineTo(hDC, rcOutline.right, rcOutline.bottom);
	::LineTo(hDC, rcOutline.right, rcOutline.top);
	::LineTo(hDC, rcOutline.left, rcOutline.top);
	::SelectObject(hDC, hOldPen);
	::DeleteObject(hPen);

	
	{
		Gdiplus::Graphics g(hDC);
		g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
		if (nType == 1) {
			int cy = (rcFrame.top + rcFrame.bottom) / 2;
			CPoint arrPts[2] = {
				CPoint(rcFrame.left, cy),
				CPoint(rcFrame.right, cy)
			};
			CSkinMgr::DrawAnnotSelectionPoints(g, arrPts, 2);
		}
		else {
			CPoint arrPts[5] = {
				CPoint(rcFrame.left, rcFrame.top),
				CPoint(rcFrame.right, rcFrame.top),
				CPoint(rcFrame.left, rcFrame.bottom),
				CPoint(rcFrame.right, rcFrame.bottom),
				CPoint(ptAnchor.x, ptAnchor.y)
			};
			CSkinMgr::DrawAnnotSelectionPoints(g, arrPts, (nType == 2 && bHasAnchor) ? 5 : 4);
		}
	}
}
static int _AnnotMovingTypes[8] = { ANNOT_MOVINGTYPE_LEFTTOP , ANNOT_MOVINGTYPE_LEFTCENTER , ANNOT_MOVINGTYPE_LEFTBOTTOM , ANNOT_MOVINGTYPE_BOTTOMCENTER ,
ANNOT_MOVINGTYPE_RIGHTBOTTOM, ANNOT_MOVINGTYPE_RIGHTCENTER , ANNOT_MOVINGTYPE_RIGHTTOP , ANNOT_MOVINGTYPE_TOPCENTER };
BOOL CAmdEdt_CommentsHandler::GetMovingType(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, const CPoint& point, int& nMovingType)
{
	
	nMovingType = ANNOT_MOVINGTYPE_NONE;
	return FALSE;
}

BOOL CAmdEdt_CommentsHandler::IsPointInAnnot(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, const CPoint& point)
{
	PDSDK_FloatRect rcAnnot = pAnnot->GetRect();
	CRect rcWin;
	pPageView->PDFToView(rcAnnot, rcWin);
	PDSDK_FloatPoint ptDoc;
	pPageView->ViewToPDF(point, ptDoc);
	

	if (pAnnot->IsPointInAnnot(ptDoc.x, ptDoc.y)) {
		return TRUE;
	}
	return FALSE;
}




static void _SetCursor(IPDF_Annot* pAnnot, const CRect& rcAnnot, const CPoint& point, BOOL bSel) {
	HCURSOR hCursor = ::LoadCursor(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDC_CURSOR_SELECTANNOT));

	::SetCursor(hCursor);
	::DestroyCursor(hCursor);

}
void CAmdEdt_CommentsHandler::CloseContextPane()
{
	if (m_pAnnotContextPane) {
		
		
		m_pAnnotContextPane->DestroyWindow();
		delete m_pAnnotContextPane;
		m_pAnnotContextPane = NULL;
	}
}
void CAmdEdt_CommentsHandler::SetSelection(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, BOOL bShowPane)
{
	iAmdEdt_Document* pDoc = pPageView->GetDocument();
	if (pDoc) {
		pPageView->GetDocument()->ClearSelection();
		CAmdEdt_AnnotHandlerParam param(pAnnot, pPageView);
		param.SetSelType("Annot_Comment");
		pPageView->GetDocument()->AddSelection(&param);
	}
	if (bShowPane) {
		PDSDK_FloatRect rcAnnot = pAnnot->GetRect();
		CRect rcWin;
		pPageView->PDFToView(rcAnnot, rcWin);
		ShowAnnotContextPane(pAnnot, pPageView, rcWin.BottomRight());
	}
	
}

BOOL CAmdEdt_CommentsHandler::Annot_OnLButtonDown(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, const CPoint& point) {
	iAmdEdt_Tool* pCurTool = m_pApp->GetCurTool();
	if (pCurTool) {
		CStringA csName = pCurTool->GetName();
		if (0 == csName.CompareNoCase(TNAME_ERASER)) {
			return FALSE;
		}
	}

	
	BOOL isSelected = pPageView->IsAnnotSelected(pAnnot);
	m_bLBtnDown = TRUE;
	m_ptLBtnDown = point;
	m_ptOld = point;
	
	PDSDK_FloatRect rc = pAnnot->GetRect();
	CRect rcAnnot(0, 0, 0, 0);
	pPageView->PDFToView(rc, rcAnnot);
	_SetCursor(pAnnot, rcAnnot, point, TRUE);

	CloseContextPane();

	
	int nSelObjs = pPageView->GetDocument()->GetSelectionCount();
	BOOL bOnlyRedrawThis = FALSE;
	BOOL bCtrl = GetKeyState(VK_CONTROL) < 0;

	if (isSelected) {
		if (bCtrl) {
			CAmdEdt_AnnotHandlerParam param(pAnnot, pPageView);
			param.SetSelType("Annot_Comment");
			pPageView->GetDocument()->RemoveSelection(&param);
			bOnlyRedrawThis = TRUE;
		}
		else {
			
		}

	}
	else {
		if (!bCtrl && nSelObjs > 0) {
			pPageView->GetDocument()->ClearSelection();
			bOnlyRedrawThis = FALSE;
		}
		CAmdEdt_AnnotHandlerParam param(pAnnot, pPageView);
		param.SetSelType("Annot_Comment");
		pPageView->GetDocument()->AddSelection(&param);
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
BOOL CAmdEdt_CommentsHandler::Annot_OnLButtonUp(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, const CPoint& point) {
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
	return TRUE;
}
void CAmdEdt_CommentsHandler::ShowAnnotContextPane(IPDF_Annot* pAnnot, iAmdEdt_PageView* pPageView, const CPoint& point)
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
void CAmdEdt_CommentsHandler::HideAnnotContextPane()
{
	if (m_pAnnotContextPane) {
		if (m_pAnnotContextPane == m_pAnnotContextPane->GetCapture()) {
			ReleaseCapture();
		}
		m_pAnnotContextPane->ShowWindow(SW_HIDE);
	}
}








void CAmdEdt_CommentsHandler::OnAnnotRemoved(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot)
{
	HideAnnotContextPane();
	if (pPageView && pAnnot) {
		pPageView->ClosePopupTip(pAnnot);
	}
}
BOOL CAmdEdt_CommentsHandler::Annot_OnLButtonDblClk(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, const CPoint& point) {
	HideAnnotContextPane();
	pPageView->ShowPopupWnd(pAnnot, point, TRUE);
	
	return TRUE;
}

BOOL CAmdEdt_CommentsHandler::Annot_OnMouseMove(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, const CPoint& point) {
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
BOOL CAmdEdt_CommentsHandler::Annot_OnMouseWheel(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, short zDelta, const CPoint& point) {
	CloseContextPane();
	return FALSE;
}
BOOL CAmdEdt_CommentsHandler::Annot_OnRButtonDown(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, const CPoint& point) {
	
	
	CloseContextPane();

BOOL isSelected = pPageView->IsAnnotSelected(pAnnot);
	if (!isSelected) {
		pPageView->GetDocument()->ClearSelection();
	}
	CAmdEdt_AnnotHandlerParam param(pAnnot, pPageView);
	param.SetSelType("Annot_Comment");
	pPageView->GetDocument()->AddSelection(&param);

	CRect rcAnnot;
	PDSDK_FloatRect rc = pAnnot->GetRect();
	pPageView->PDFToView(rc, rcAnnot);
	rcAnnot.InflateRect(10, 10);
	pPageView->GetContainView()->InvalidateViewRect(rcAnnot.left, rcAnnot.top, rcAnnot.right, rcAnnot.bottom);
	return TRUE;
}
BOOL CAmdEdt_CommentsHandler::Annot_OnRButtonUp(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, const CPoint& point) 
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
		break;
		case ID_ANNOTCONTEXT_CUT:
		break;
		case ID_ANNOTCONTEXT_PASTE:
		break;
		case ID_ANNOTCONTEXT_DELETE:
		{
			int nSels = pPageView->GetDocument()->GetSelectionCount();
			for (int i = nSels - 1; i >= 0; i--) {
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
			ShowAnnotContextPane(pAnnot, pPageView, point);
		}
		break;
		default:
			break;
		}

	}
	
	return TRUE;
}
BOOL CAmdEdt_CommentsHandler::Annot_OnRButtonDblClk(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, const CPoint& point) { return TRUE; }
void CAmdEdt_CommentsHandler::Annot_OnMoving(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, int nMovingType, const CPoint& ptOrigin, const CPoint& ptOld,
	const CPoint& ptNew, BOOL bFirst) {


}
void CAmdEdt_CommentsHandler::Annot_OnMoved(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, int nMovingType, const CPoint& ptOrigin, const CPoint& ptNew) {

}
void CAmdEdt_CommentsHandler::Annot_CancelMoving(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, int nMovingType, const CPoint& ptOrigin, const CPoint& ptNew)
{
}
BOOL CAmdEdt_CommentsHandler::Annot_OnResizing(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, const CRect& rcOld, const CRect& rcNew, BOOL bFirst) {
	return FALSE;
}


CStringA CAmdEdt_CommentsHandler::GetSelectionType() {
	return "Annot_Comment";
}
void* CAmdEdt_CommentsHandler::RemoveSelection(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData, void * RemData)
{
	return NULL;
}
void* CAmdEdt_CommentsHandler::AddSelection(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData, void * AddmData) {
	return NULL;
}
BOOL CAmdEdt_CommentsHandler::Selection_KeyDown(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData, UINT nKeyCode, UINT nFlags)
{
	if (0 != pSelData->GetSelectionType().CompareNoCase("Annot_Comment")) {
		return FALSE;
	}

	iAmdEdt_PageView* pPageView = pDocument->GetCurPageView();
	if (NULL == pPageView) {
		return FALSE;
	}
	CloseContextPane();
	return m_BaseSelHandler.Selection_KeyDown(pDocument, pSelData, nKeyCode, nFlags);
}
BOOL CAmdEdt_CommentsHandler::Selection_KeyUp(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData, UINT nKeyCode, UINT nFlags) { return TRUE; }
BOOL CAmdEdt_CommentsHandler::Selection_KeyChar(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData, UINT nChar, UINT nFlags) { return TRUE; }
BOOL CAmdEdt_CommentsHandler::CanDelete(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData)
{
	return m_BaseSelHandler.CanDelete(pDocument, pSelData);
}
void CAmdEdt_CommentsHandler::DoDelete(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData)
{
	m_BaseSelHandler.DoDelete(pDocument, pSelData);
}
BOOL CAmdEdt_CommentsHandler::CanCopy(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData)
{
	return m_BaseSelHandler.CanCopy(pDocument, pSelData);
}
void CAmdEdt_CommentsHandler::DoCopy(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData)
{
	m_BaseSelHandler.DoCopy(pDocument, pSelData);
}
BOOL CAmdEdt_CommentsHandler::CanCut(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData)
{
	return m_BaseSelHandler.CanCut(pDocument, pSelData);
}
void CAmdEdt_CommentsHandler::DoCut(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData)
{
	m_BaseSelHandler.DoCut(pDocument, pSelData);
}
BOOL CAmdEdt_CommentsHandler::CanPaste(iAmdEdt_Document* pDocument)
{
	return m_BaseSelHandler.CanPaste(pDocument);
}
void CAmdEdt_CommentsHandler::DoPaste(iAmdEdt_Document* pDocument)
{
	m_BaseSelHandler.DoPaste(pDocument);
}

void CAmdEdt_CommentsHandler::SetAnnotBorderColor(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, unsigned int  clr)
{
	iAmdEdt_AnnotHandler::SetAnnotBorderColor(pPageView, pAnnot, clr);
	if (m_pApp) {
		m_pApp->SetAnnotCurrentColor(pAnnot->GetType(), clr);
	}
}
void CAmdEdt_CommentsHandler::SetAnnotFillColor(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, unsigned int clrFill)
{
	iAmdEdt_AnnotHandler::SetAnnotFillColor(pPageView, pAnnot, clrFill);
	if (m_pApp) {
		m_pApp->SetAnnotCurrentColor(pAnnot->GetType(), clrFill);
	}
}



CAmdEdt_HighlightHandler::CAmdEdt_HighlightHandler(iAmdEdt_App* pApp) : CAmdEdt_CommentsHandler(pApp)
{
	m_nAnnotType = ANNOT_TYPE_HIGHLIGHT;
}

#define FT_MOVETYPE_CALLOUT_POINT	1001	


static BOOL _NearPt(const CPoint& a, const CPoint& b, int r)
{
	return (abs(a.x - b.x) <= r && abs(a.y - b.y) <= r) ? TRUE : FALSE;
}


void CAmdEdt_FreeTextAnnotHandler::Annot_OnDraw(IPDF_Annot* pAnnot, iAmdEdt_PageView* pPageView, CDC* pDC)
{
	
	CAmdEdt_CommentsHandler::Annot_OnDraw(pAnnot, pPageView, pDC);
	if (NULL == pAnnot || NULL == pPageView || NULL == pDC || pAnnot != m_pHoverAnnot) {
		return;
	}
	
	if (pPageView->IsAnnotSelected(pAnnot)) {
		return;
	}
	PDSDK_FloatRect rc = pAnnot->GetRect();
	CRect rcBox;
	pPageView->PDFToView(rc, rcBox);
	CPen pen(PS_SOLID, 1, RGB(150, 180, 240));	
	CPen* pOldPen = pDC->SelectObject(&pen);
	CBrush* pOldBrush = (CBrush*)pDC->SelectStockObject(NULL_BRUSH);
	pDC->Rectangle(rcBox);
	pDC->SelectObject(pOldBrush);
	pDC->SelectObject(pOldPen);
}


void CAmdEdt_FreeTextAnnotHandler::Annot_OnMouseEnter(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot)
{
	m_pHoverAnnot = pAnnot;
	if (pPageView && pAnnot && pPageView->GetContainView()) {
		PDSDK_FloatRect rc = pAnnot->GetRect();
		CRect rcV;
		pPageView->PDFToView(rc, rcV);
		rcV.InflateRect(4, 4);
		pPageView->GetContainView()->InvalidateViewRect(rcV.left, rcV.top, rcV.right, rcV.bottom);
	}
}

void CAmdEdt_FreeTextAnnotHandler::Annot_OnMouseExit(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot)
{
	if (m_pHoverAnnot == pAnnot) {
		m_pHoverAnnot = NULL;
	}
	if (pPageView && pAnnot && pPageView->GetContainView()) {
		PDSDK_FloatRect rc = pAnnot->GetRect();
		CRect rcV;
		pPageView->PDFToView(rc, rcV);
		rcV.InflateRect(4, 4);
		pPageView->GetContainView()->InvalidateViewRect(rcV.left, rcV.top, rcV.right, rcV.bottom);
	}
}

BOOL CAmdEdt_FreeTextAnnotHandler::Annot_OnMouseMove(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, const CPoint& point)
{
	
	if (pAnnot != m_pHoverAnnot) {
		IPDF_Annot* pOld = m_pHoverAnnot;
		m_pHoverAnnot = pAnnot;
		if (pPageView && pPageView->GetContainView()) {
			if (pOld) {
				PDSDK_FloatRect rcOld = pOld->GetRect();
				CRect rcA;
				pPageView->PDFToView(rcOld, rcA);
				rcA.InflateRect(3, 3);
				pPageView->GetContainView()->InvalidateViewRect(rcA.left, rcA.top, rcA.right, rcA.bottom);
			}
			if (pAnnot) {
				PDSDK_FloatRect rcNew = pAnnot->GetRect();
				CRect rcB;
				pPageView->PDFToView(rcNew, rcB);
				rcB.InflateRect(3, 3);
				pPageView->GetContainView()->InvalidateViewRect(rcB.left, rcB.top, rcB.right, rcB.bottom);
			}
		}
	}
	BOOL bRet = CAmdEdt_CommentsHandler::Annot_OnMouseMove(pPageView, pAnnot, nFlags, point);

	
	CAmdEdt_FreeTextTool* pFt = (m_pApp != NULL) ? AmdEdt_AsFreeTextTool(m_pApp->GetCurTool()) : NULL;
	if (pFt != NULL && pFt->GetEditingAnnot() == pAnnot) {
		::SetCursor(::LoadCursor(NULL, IDC_IBEAM));
		return bRet;
	}

	



	int nMoveType = ANNOT_MOVINGTYPE_NONE;
	if (pAnnot && pPageView && GetMovingType(pPageView, pAnnot, point, nMoveType)) {
		LPCTSTR idc = IDC_SIZEALL;
		switch (nMoveType)
		{
		case ANNOT_MOVINGTYPE_LEFTTOP:
		case ANNOT_MOVINGTYPE_RIGHTBOTTOM:	idc = IDC_SIZENWSE; break;
		case ANNOT_MOVINGTYPE_RIGHTTOP:
		case ANNOT_MOVINGTYPE_LEFTBOTTOM:	idc = IDC_SIZENESW; break;
		case ANNOT_MOVINGTYPE_LEFTCENTER:
		case ANNOT_MOVINGTYPE_RIGHTCENTER:	idc = IDC_SIZEWE; break;
		case ANNOT_MOVINGTYPE_TOPCENTER:
		case ANNOT_MOVINGTYPE_BOTTOMCENTER:	idc = IDC_SIZENS; break;
		default:							idc = IDC_SIZEALL; break;	
		}
		::SetCursor(::LoadCursor(NULL, idc));
	}
	return bRet;
}

BOOL CAmdEdt_FreeTextAnnotHandler::Annot_OnLButtonDblClk(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, const CPoint& point)
{
	if (NULL == pAnnot || NULL == pPageView || NULL == m_pApp) {
		return FALSE;
	}
	
	int nType = pAnnot->GetFreeTextType();		
	const char* pszTool = (1 == nType) ? TNAME_TYPEWRITER : (2 == nType) ? TNAME_CALLOUT : TNAME_TEXTBOX;
	m_pApp->SetCurTool(pszTool, TRUE);
	iAmdEdt_Tool* pTool = m_pApp->GetTool(pszTool);
	if (pTool) {
		CAmdEdt_FreeTextTool* pFText = AmdEdt_AsFreeTextTool(pTool);
		if (pFText) {
			pFText->BeginEditAnnot(pAnnot, pPageView);
			return TRUE;
		}
	}
	return FALSE;
}










BOOL CAmdEdt_FreeTextAnnotHandler::Annot_OnLButtonDown(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, const CPoint& point)
{
	





	if (pAnnot && pPageView && m_pApp) {
		CAmdEdt_FreeTextTool* pFT = AmdEdt_AsFreeTextTool(m_pApp->GetCurTool());
		if (pFT && !pFT->IsEditing()) {
			pFT->BeginEditAnnot(pAnnot, pPageView);
			return TRUE;
		}
	}

	BOOL bRet = CAmdEdt_CommentsHandler::Annot_OnLButtonDown(pPageView, pAnnot, nFlags, point);
	if (!bRet || NULL == pAnnot || NULL == pPageView) {
		return bRet;
	}
	int nDragType = ANNOT_MOVINGTYPE_NONE;
	if (GetMovingType(pPageView, pAnnot, point, nDragType)) {
		CAmdEdt_AnnotHandlerParam param(pAnnot, pPageView);
		param.SetSelType("Annot_Comment");
		pPageView->GetDocument()->SetCaptureObj(&param);
		pPageView->SetCurDraggingType(nDragType);
		
		CaptureDragBefore(pAnnot, pPageView);
	}
	return bRet;
}


void CAmdEdt_FreeTextAnnotHandler::CaptureDragBefore(IPDF_Annot* pAnnot, iAmdEdt_PageView* pPageView)
{
	ClearDragBefore();
	if (NULL == pAnnot || NULL == pPageView) {
		return;
	}
	PDSDK_FloatRect rc;
	if (!pAnnot->GetTextRect(&rc)) {
		rc = pAnnot->GetRect();
	}
	m_fDragL = rc.left;
	m_fDragB = rc.bottom;
	m_fDragR = rc.right;
	m_fDragT = rc.top;
	m_bDragHasCallout = FALSE;
	if (2 == pAnnot->GetFreeTextType()) {
		PDSDK_FloatPoint ptCL;
		if (pAnnot->GetCalloutPoint(ptCL.x, ptCL.y)) {
			m_fDragCLx = ptCL.x;
			m_fDragCLy = ptCL.y;
			m_bDragHasCallout = TRUE;
		}
	}
	m_pDragAnnot = pAnnot;
	m_bDragPending = TRUE;
}

void CAmdEdt_FreeTextAnnotHandler::ClearDragBefore()
{
	m_pDragAnnot = NULL;
	m_bDragPending = FALSE;
	m_bDragHasCallout = FALSE;
	m_fDragCLx = m_fDragCLy = 0.f;
}


void CAmdEdt_FreeTextAnnotHandler::OnAnnotRemoved(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot)
{
	if (m_pHoverAnnot == pAnnot) {
		m_pHoverAnnot = NULL;
	}
	if (m_pFreeTextBar && m_pFreeTextBar->GetAnnot() == pAnnot) {
		m_pFreeTextBar->HideBar();
	}
	ClearDragBefore();
	CAmdEdt_CommentsHandler::OnAnnotRemoved(pPageView, pAnnot);
}




void CAmdEdt_FreeTextAnnotHandler::CloseContextPane()
{
	HideFreeTextBar();
	CAmdEdt_CommentsHandler::CloseContextPane();
}

void CAmdEdt_FreeTextAnnotHandler::ShowFreeTextBar(IPDF_Annot* pAnnot, iAmdEdt_PageView* pPageView)
{
	if (NULL == pAnnot || NULL == pPageView || NULL == m_pApp) {
		return;
	}
	if (NULL == pPageView->GetContainView()) {
		return;
	}
	if (NULL == m_pFreeTextBar) {
		m_pFreeTextBar = new CFreeTextFormatBar(pPageView->GetContainView()->GetWnd());
		m_pFreeTextBar->SetApp(m_pApp);
		m_pFreeTextBar->SetHandler(this);
		m_pFreeTextBar->Create(IDD_ANNOT_CONTEXT_PANE, pPageView->GetContainView()->GetWnd());
	}
	m_pFreeTextBar->ShowFor(pAnnot, pPageView);
}

void CAmdEdt_FreeTextAnnotHandler::RefreshFreeTextBar(IPDF_Annot* pAnnot, iAmdEdt_PageView* pPageView)
{
	if (m_pFreeTextBar && m_pFreeTextBar->IsFor(pPageView, pAnnot)) {
		m_pFreeTextBar->RefreshStyle();
	}
}

void CAmdEdt_FreeTextAnnotHandler::HideFreeTextBar()
{
	if (m_pFreeTextBar) {
		m_pFreeTextBar->HideBar();
	}
}












void CAmdEdt_FreeTextAnnotHandler::OnDocumentClosed(iAmdEdt_Document* pDoc)
{
	if (m_pFreeTextBar) {
		iAmdEdt_PageView* pBarView = m_pFreeTextBar->GetPageView();
		BOOL bSameDoc = (NULL == pDoc || NULL == pBarView
			|| pBarView->GetDocument() == pDoc);
		if (bSameDoc) {
			m_pFreeTextBar->DestroyWindow();
			delete m_pFreeTextBar;
			m_pFreeTextBar = NULL;
		}
		
	}

	
	if (m_pAnnotContextPane) {
		iAmdEdt_PageView* pPaneView = m_pAnnotContextPane->GetPageView();
		if (NULL == pDoc || NULL == pPaneView || pPaneView->GetDocument() == pDoc) {
			
			
			
			if (::IsWindow(m_pAnnotContextPane->GetSafeHwnd())) {
				m_pAnnotContextPane->DestroyWindow();
			}
			delete m_pAnnotContextPane;
			m_pAnnotContextPane = NULL;
		}
	}

	m_pHoverAnnot = NULL;
	ClearDragBefore();
}






void CAmdEdt_FreeTextAnnotHandler::ApplyFreeTextChange(IPDF_Annot* pAnnot, iAmdEdt_PageView* pPageView,
	const AmdFreeTextChange& ch)
{
	if (NULL == pAnnot || NULL == pPageView || NULL == m_pApp) {
		return;
	}
	iAmdEdt_Document* pDoc = pPageView->GetDocument();
	if (NULL == pDoc) {
		return;
	}

	void* pStateBefore = pAnnot->SaveFreeTextState();

	BOOL bColor = FALSE, bFill = FALSE, bOpacity = FALSE, bWidth = FALSE;
	int nWidthOld = 1, nWidthNew = 1;
	unsigned int clrOld = 0, clrNew = 0;
	unsigned int clrFillOld = (unsigned int)-1, clrFillNew = (unsigned int)-1;
	float fOpOld = 1.f, fOpNew = 1.f;
	BOOL bDone = TRUE;

	switch (ch.nProp) {
	case FT_STYLE_BORDER_COLOR:
	{
		bColor = TRUE;
		pAnnot->GetColor(clrOld);
		clrNew = (unsigned int)ch.clr;
		pAnnot->SetColor(clrNew);
	}
	break;
	case FT_STYLE_FILL_COLOR:
	{
		bFill = TRUE;
		unsigned int tmp = 0;
		clrFillOld = pAnnot->GetFillColor(tmp) ? tmp : (unsigned int)-1;
		clrFillNew = (ch.clr == CLR_INVALID) ? (unsigned int)-1 : (unsigned int)ch.clr;
		pAnnot->SetFillColor(clrFillNew);
	}
	break;
	case FT_STYLE_OPACITY:
	{
		bOpacity = TRUE;
		fOpOld = pAnnot->GetOpacity();
		fOpNew = ch.fOpacity;
		pAnnot->SetOpacity(fOpNew);
	}
	break;
	case FT_STYLE_BORDER_WIDTH:
	{
		bWidth = TRUE;
		nWidthOld = pAnnot->GetBorderWidth();
		nWidthNew = (int)(ch.fSize + 0.5f);
		pAnnot->SetBorderWidth(nWidthNew);
	}
	break;
	default:
	{
		IPDF_Paragraph* pPara = pAnnot->StartEditText();
		if (NULL == pPara) {
			bDone = FALSE;
			break;
		}
		int nCaret = pPara->CountCarets();
		
		if (nCaret <= 0) {
			bDone = FALSE;
			break;
		}
		int iEnd = nCaret - 1;
		switch (ch.nProp) {
		case FT_STYLE_TEXT_COLOR:
			pPara->SetTextColor(0, iEnd, AmdFtRgbFromColorref(ch.clr), NULL);
			break;
		case FT_STYLE_SIZE:
			pPara->SetFontSize(0, iEnd, ch.fSize, NULL);
			break;
		case FT_STYLE_ALIGN:
			pPara->SetAlign(0, iEnd, ch.nAlign, NULL);
			break;
		case FT_STYLE_FONT:
		{
			iAmdEdt_FontMapper* pMapper = m_pApp->GetFontMapper();
			IPDF_Font* pFont = NULL;
			if (pMapper && pDoc->GetPDDoc()) {
				int nCharset = (nCaret > 0) ? pPara->GetCharsetAt(0) : 134;
				int idx = pMapper->FindFont(ch.csFont);
				if (idx < 0) idx = pMapper->FindFont(nCharset);
				if (idx >= 0) pFont = pMapper->AddFontToPDF(pDoc->GetPDDoc(), idx);
			}
			if (pFont) pPara->SetFont(0, iEnd, pFont, NULL);
			else bDone = FALSE;
		}
		break;
		default:
			bDone = FALSE;
			break;
		}
	}
	break;
	}

	if (!bDone) {
		if (pStateBefore) PDSDK_ReleaseFreeTextState(pStateBefore);
		return;
	}

	pAnnot->GenerateAppearance();
	void* pStateAfter = pAnnot->SaveFreeTextState();

	if (pDoc->GetUndo()) {
		CAmdEdt_AnnotUndo_FreeTextStyle* pItem = new CAmdEdt_AnnotUndo_FreeTextStyle(
			pDoc, pPageView->GetPageViewIndex(), pPageView->GetPDPage()->GetHandler(),
			pAnnot->GetAnnotHandler(), pStateBefore, pStateAfter);
		pItem->m_bColor = bColor;
		pItem->m_clrOld = clrOld;
		pItem->m_clrCur = clrNew;
		pItem->m_bFill = bFill;
		pItem->m_clrFillOld = clrFillOld;
		pItem->m_clrFillCur = clrFillNew;
		pItem->m_bOpacity = bOpacity;
		pItem->m_fOpOld = fOpOld;
		pItem->m_fOpCur = fOpNew;
		pItem->m_bWidth = bWidth;
		pItem->m_nWidthOld = nWidthOld;
		pItem->m_nWidthCur = nWidthNew;
		pDoc->GetUndo()->AddItem(pItem);
	}
	else {
		if (pStateBefore) PDSDK_ReleaseFreeTextState(pStateBefore);
		if (pStateAfter) PDSDK_ReleaseFreeTextState(pStateAfter);
	}

	pDoc->SetChanged(TRUE);
	pPageView->GetContainView()->InvalidateView();
}


void CAmdEdt_FreeTextAnnotHandler::DuplicateFreeText(IPDF_Annot* pAnnot, iAmdEdt_PageView* pPageView)
{
	if (NULL == pAnnot || NULL == pPageView) {
		return;
	}
	iAmdEdt_Document* pDoc = pPageView->GetDocument();
	if (NULL == pDoc) {
		return;
	}
	iAmd_XmlElement* pXML = pAnnot->ToXML();
	if (NULL == pXML) {
		return;
	}
	if (pPageView->GetPDPage()) {
		pXML->SetAttrValueFloat("PageWidth", pPageView->GetPDPage()->GetWidth());
		pXML->SetAttrValueFloat("PageHeight", pPageView->GetPDPage()->GetHeight());
	}
	IPDF_Annot* pNew = PDSDK_NewAnnotFromXML(pXML, pDoc->GetPDDoc());
	pXML->Release();
	if (NULL == pNew) {
		return;
	}

	iAmdEdt_Undo* pUndo = pDoc->GetUndo();
	if (pUndo) {
		pUndo->BeginGroup(L"Duplicate Annot");
	}

	IPDF_AnnotList* pAnnots = pPageView->GetAnnotList();
	if (pAnnots) {
		pAnnots->AddAnnot(pNew);
		pPageView->GetContainView()->OnAddAnnot(pPageView, pNew);
		pNew->Move(14.f, -14.f);

		pDoc->ClearSelection();
		CAmdEdt_AnnotHandlerParam param(pNew, pPageView);
		param.SetSelType("Annot_FreeText");
		pDoc->AddSelection(&param);

		if (pUndo) {
			CAmdEdt_AnnotUndo_Create* pItem = new CAmdEdt_AnnotUndo_Create(pDoc,
				pPageView->GetPageViewIndex(), pPageView->GetPDPage()->GetHandler(),
				pNew->GetAnnotHandler(), NULL);
			pUndo->AddItem(pItem);
		}
	}
	if (pUndo) {
		pUndo->EndGroup();
	}

	pDoc->SetChanged(TRUE);
	pPageView->GetContainView()->InvalidateView();
	HideFreeTextBar();
	ShowFreeTextBar(pNew, pPageView);
}


void CAmdEdt_FreeTextAnnotHandler::DeleteFreeText(IPDF_Annot* pAnnot, iAmdEdt_PageView* pPageView)
{
	if (NULL == pAnnot || NULL == pPageView) {
		return;
	}
	iAmdEdt_Document* pDoc = pPageView->GetDocument();
	if (NULL == pDoc) {
		return;
	}
	




	if (!pDoc->IsAnnotSelected(pAnnot)) {
		pDoc->ClearSelection();
		CAmdEdt_AnnotHandlerParam param(pAnnot, pPageView);
		param.SetSelType("Annot_FreeText");
		pDoc->AddSelection(&param);
	}

	int nSel = pDoc->GetSelectionCount();
	for (int i = nSel - 1; i >= 0; i--) {
		iAmdEdt_HandlerParam* pParam = pDoc->GetSelection(i);
		if (pParam && pParam->GetPrivate() == pAnnot) {
			DoDelete(pDoc, pParam);
			return;
		}
	}
}








void CAmdEdt_FreeTextAnnotHandler::Annot_OnMoved(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot,
	int nMovingType, const CPoint& ptOrigin, const CPoint& ptNew)
{
	if (!m_bDragPending || m_pDragAnnot != pAnnot || NULL == pAnnot || NULL == pPageView) {
		ClearDragBefore();
		return;
	}

	PDSDK_FloatRect rcAfter;
	if (!pAnnot->GetTextRect(&rcAfter)) {
		rcAfter = pAnnot->GetRect();
	}
	BOOL bHasCalloutAfter = FALSE;
	PDSDK_FloatPoint ptCLAfter;
	ptCLAfter.x = ptCLAfter.y = 0.f;
	if (2 == pAnnot->GetFreeTextType()) {
		bHasCalloutAfter = pAnnot->GetCalloutPoint(ptCLAfter.x, ptCLAfter.y) ? TRUE : FALSE;
	}

	const float kEps = 0.5f;
	BOOL bChanged = (fabs(rcAfter.left - m_fDragL) > kEps
		|| fabs(rcAfter.bottom - m_fDragB) > kEps
		|| fabs(rcAfter.right - m_fDragR) > kEps
		|| fabs(rcAfter.top - m_fDragT) > kEps
		|| (m_bDragHasCallout && bHasCalloutAfter
			&& (fabs(ptCLAfter.x - m_fDragCLx) > kEps || fabs(ptCLAfter.y - m_fDragCLy) > kEps)));

	if (bChanged && pPageView->GetDocument() && pAnnot->GetAnnotHandler()) {
		CString csDescr = L"Move FreeText";
		if (FT_MOVETYPE_CALLOUT_POINT == nMovingType) {
			csDescr = L"Move Callout";
		}
		else if (ANNOT_MOVINGTYPE_MOVING != nMovingType) {
			csDescr = L"Resize FreeText";
		}
		CAmdEdt_AnnotUndo_FreeTextGeometry* pUndoItem = new CAmdEdt_AnnotUndo_FreeTextGeometry(
			pPageView->GetDocument(), pPageView->GetPageViewIndex(),
			pPageView->GetPDPage()->GetHandler(), pAnnot->GetAnnotHandler(), csDescr);
		pUndoItem->m_rcBefore.left = m_fDragL;
		pUndoItem->m_rcBefore.bottom = m_fDragB;
		pUndoItem->m_rcBefore.right = m_fDragR;
		pUndoItem->m_rcBefore.top = m_fDragT;
		pUndoItem->m_rcAfter = rcAfter;
		pUndoItem->m_bHasCallout = m_bDragHasCallout && bHasCalloutAfter;
		pUndoItem->m_ptCLBefore.x = m_fDragCLx;
		pUndoItem->m_ptCLBefore.y = m_fDragCLy;
		pUndoItem->m_ptCLAfter = ptCLAfter;

		pPageView->GetDocument()->GetUndo()->AddItem(pUndoItem);
		pPageView->GetDocument()->SetChanged(TRUE);
		DWORD dwFlag = pPageView->GetModifyFlags();
		pPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_ANNOTS);
	}
	ClearDragBefore();
}

void CAmdEdt_FreeTextAnnotHandler::Annot_CancelMoving(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot,
	int nMovingType, const CPoint& ptOrigin, const CPoint& ptNew)
{
	ClearDragBefore();
}

BOOL CAmdEdt_FreeTextAnnotHandler::Annot_OnLButtonUp(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot,
	UINT nFlags, const CPoint& point)
{
	
	ClearDragBefore();
	BOOL bRet = CAmdEdt_CommentsHandler::Annot_OnLButtonUp(pPageView, pAnnot, nFlags, point);

	
	
	
	
	CAmdEdt_FreeTextTool* pFt = (m_pApp != NULL) ? AmdEdt_AsFreeTextTool(m_pApp->GetCurTool()) : NULL;
	const BOOL bEditing = (pFt != NULL && pFt->GetEditingAnnot() == pAnnot);
	if (pPageView && pAnnot) {
		iAmdEdt_Document* pDoc = pPageView->GetDocument();
		if (pDoc && (pDoc->IsAnnotSelected(pAnnot) || bEditing)) {
			HideAnnotContextPane();
			ShowFreeTextBar(pAnnot, pPageView);
			return bRet;
		}
	}
	HideFreeTextBar();
	return bRet;
}

BOOL CAmdEdt_FreeTextAnnotHandler::GetMovingType(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, const CPoint& point, int& nMovingType)
{
	nMovingType = ANNOT_MOVINGTYPE_NONE;
	if (NULL == pAnnot || NULL == pPageView) {
		return FALSE;
	}
	if (!pPageView->IsAnnotSelected(pAnnot)) {
		return FALSE;	
	}

	
	if (2 == pAnnot->GetFreeTextType()) {
		PDSDK_FloatPoint ptCL;
		if (pAnnot->GetCalloutPoint(ptCL.x, ptCL.y)) {
			CPoint ptCLView;
			pPageView->PDFToView(ptCL, ptCLView);
			if (_NearPt(ptCLView, point, 6)) {
				nMovingType = FT_MOVETYPE_CALLOUT_POINT;
				return TRUE;
			}
		}
	}

	



	PDSDK_FloatRect rcHit = pAnnot->GetRect();
	if (2 == pAnnot->GetFreeTextType()) {
		PDSDK_FloatRect rcT;
		if (pAnnot->GetTextRect(&rcT)) {
			rcT.left -= 3.f; rcT.bottom -= 3.f; rcT.right += 3.f; rcT.top += 3.f;
			rcHit = rcT;
		}
	}
	CRect rcTextV;
	pPageView->PDFToView(rcHit, rcTextV);

	




	const int nBand = 8;
	BOOL bLeft = (point.x >= rcTextV.left - nBand && point.x <= rcTextV.left + nBand);
	BOOL bRight = (point.x >= rcTextV.right - nBand && point.x <= rcTextV.right + nBand);
	BOOL bTop = (point.y >= rcTextV.top - nBand && point.y <= rcTextV.top + nBand);
	BOOL bBottom = (point.y >= rcTextV.bottom - nBand && point.y <= rcTextV.bottom + nBand);

	if (bLeft && bTop) { nMovingType = ANNOT_MOVINGTYPE_LEFTTOP; return TRUE; }
	if (bRight && bTop) { nMovingType = ANNOT_MOVINGTYPE_RIGHTTOP; return TRUE; }
	if (bLeft && bBottom) { nMovingType = ANNOT_MOVINGTYPE_LEFTBOTTOM; return TRUE; }
	if (bRight && bBottom) { nMovingType = ANNOT_MOVINGTYPE_RIGHTBOTTOM; return TRUE; }
	if (bLeft) { nMovingType = ANNOT_MOVINGTYPE_LEFTCENTER; return TRUE; }
	if (bRight) { nMovingType = ANNOT_MOVINGTYPE_RIGHTCENTER; return TRUE; }
	if (bTop) { nMovingType = ANNOT_MOVINGTYPE_TOPCENTER; return TRUE; }
	if (bBottom) { nMovingType = ANNOT_MOVINGTYPE_BOTTOMCENTER; return TRUE; }

	





	CRect rcMove = rcTextV;
	if (2 == pAnnot->GetFreeTextType()) {
		PDSDK_FloatRect rcAll = pAnnot->GetRect();
		pPageView->PDFToView(rcAll, rcMove);
	}
	if (rcMove.PtInRect(point)) {
		nMovingType = ANNOT_MOVINGTYPE_MOVING;
		return TRUE;
	}
	return FALSE;
}

void CAmdEdt_FreeTextAnnotHandler::Annot_OnMoving(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, int nMovingType, const CPoint& ptOrigin, const CPoint& ptOld,
	const CPoint& ptNew, BOOL bFirst)
{
	if (NULL == pAnnot || NULL == pPageView || ANNOT_MOVINGTYPE_NONE == nMovingType) {
		return;
	}
	iAmdEdt_PageContainView* pContain = pPageView->GetContainView();

	
	if (FT_MOVETYPE_CALLOUT_POINT == nMovingType) {
		PDSDK_FloatPoint pt;
		pPageView->ViewToPDF(ptNew, pt);
		pAnnot->SetCalloutPoint(pt.x, pt.y);
		pAnnot->GenerateAppearance();
		if (pContain) pContain->InvalidateView();
		return;
	}

	PDSDK_FloatRect rcText;
	if (!pAnnot->GetTextRect(&rcText)) {
		rcText = pAnnot->GetRect();
	}

	if (ANNOT_MOVINGTYPE_MOVING == nMovingType) {
		
		PDSDK_FloatPoint pOld, pNew;
		pPageView->ViewToPDF(ptOld, pOld);
		pPageView->ViewToPDF(ptNew, pNew);
		pAnnot->Move(pNew.x - pOld.x, pNew.y - pOld.y);
		pAnnot->GenerateAppearance();
		if (pContain) pContain->InvalidateView();
		return;
	}

	
	PDSDK_FloatPoint pt;
	pPageView->ViewToPDF(ptNew, pt);
	switch (nMovingType)
	{
	case ANNOT_MOVINGTYPE_LEFTTOP:		rcText.left = pt.x; rcText.top = pt.y; break;
	case ANNOT_MOVINGTYPE_LEFTCENTER:	rcText.left = pt.x; break;
	case ANNOT_MOVINGTYPE_LEFTBOTTOM:	rcText.left = pt.x; rcText.bottom = pt.y; break;
	case ANNOT_MOVINGTYPE_BOTTOMCENTER:	rcText.bottom = pt.y; break;
	case ANNOT_MOVINGTYPE_RIGHTBOTTOM:	rcText.right = pt.x; rcText.bottom = pt.y; break;
	case ANNOT_MOVINGTYPE_RIGHTCENTER:	rcText.right = pt.x; break;
	case ANNOT_MOVINGTYPE_RIGHTTOP:		rcText.right = pt.x; rcText.top = pt.y; break;
	case ANNOT_MOVINGTYPE_TOPCENTER:	rcText.top = pt.y; break;
	default: return;
	}
	
	float fMinW = 12.f, fMinH = 8.f;
	if (rcText.right - rcText.left < fMinW) rcText.right = rcText.left + fMinW;
	if (rcText.top - rcText.bottom < fMinH) rcText.bottom = rcText.top - fMinH;

	pAnnot->SetTextRect(&rcText);
	if (pContain) pContain->InvalidateView();
}

CAmdEdt_FreeTextAnnotHandler::CAmdEdt_FreeTextAnnotHandler(iAmdEdt_App* pApp) : CAmdEdt_CommentsHandler(pApp)
{
	m_pHoverAnnot = NULL;
	m_nAnnotType = ANNOT_TYPE_FREETEXT;
	m_pDragAnnot = NULL;
	m_bDragPending = FALSE;
	m_fDragL = m_fDragB = m_fDragR = m_fDragT = 0.f;
	m_bDragHasCallout = FALSE;
	m_fDragCLx = m_fDragCLy = 0.f;
	m_pFreeTextBar = NULL;
}

CAmdEdt_UnderlineHandler::CAmdEdt_UnderlineHandler(iAmdEdt_App* pApp) : CAmdEdt_CommentsHandler(pApp)
{
	m_nAnnotType = ANNOT_TYPE_UNDERLINE;
}

CAmdEdt_SquigglyHandler::CAmdEdt_SquigglyHandler(iAmdEdt_App* pApp) : CAmdEdt_CommentsHandler(pApp)
{
	m_nAnnotType = ANNOT_TYPE_SQUIGGLY;
}

CAmdEdt_StrikeoutHandler::CAmdEdt_StrikeoutHandler(iAmdEdt_App* pApp) : CAmdEdt_CommentsHandler(pApp)
{
	m_nAnnotType = ANNOT_TYPE_STRIKEOUT;
}

CAmdEdt_CaretHandler::CAmdEdt_CaretHandler(iAmdEdt_App* pApp) : CAmdEdt_CommentsHandler(pApp)
{
	m_nAnnotType = ANNOT_TYPE_CARET;
}