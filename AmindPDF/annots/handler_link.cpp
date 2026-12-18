#include "pch.h"
#include "handler_link.h"
#include "module_annots.h"
#include "../resource.h"
#include "annot_undo.h"
#include "../Amd_Language.h"
#include "../online/online.h"
#include "dlg_linksetting.h"
#include "../navviews/catalogview.h"
#include "dlg_trust.h"
#include "../widgets/menu.h"
#include "../SkinMgr/SkinMgr.h"

CAmdEdt_LinkAnnotHandler::CAmdEdt_LinkAnnotHandler(iAmdEdt_App* pApp) : m_BaseSelHandler(pApp)
{
	m_pApp = pApp;
	m_pDestDlg = NULL;
}
CAmdEdt_LinkAnnotHandler::~CAmdEdt_LinkAnnotHandler() {
	if (m_pDestDlg) {
		m_pDestDlg->DestroyWindow();
		delete m_pDestDlg;
		m_pDestDlg = NULL;
	}
}


int	CAmdEdt_LinkAnnotHandler::GetAnnotType() {
	return ANNOT_TYPE_LINK;
}
CStringA CAmdEdt_LinkAnnotHandler::GetName() {
	return "Annot";
}
BOOL CAmdEdt_LinkAnnotHandler::CanAnswer(IPDF_Annot* pAnnot) {
	return pAnnot->GetType() == ANNOT_TYPE_LINK;
}

void CAmdEdt_LinkAnnotHandler::RemoveAnnot(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot) {
	PDSDK_FloatRect rcAnnot = pAnnot->GetRect();
	pPageView->GetPDPage()->LoadAnnotList()->RemoveAnnot(pAnnot);

	CRect rc;
	pPageView->PDFToView(rcAnnot, rc);
	pPageView->GetContainView()->InvalidateViewRect(rc.left, rc.top, rc.right, rc.bottom);
}

void CAmdEdt_LinkAnnotHandler::Annot_OnDraw(IPDF_Annot* pAnnot, iAmdEdt_PageView* pPageView, CDC* pDC) {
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
		
	}
	pCTM->Release();
}
BOOL CAmdEdt_LinkAnnotHandler::GetMovingType(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, const CPoint& point, int& nMovingType)
{
	nMovingType = ANNOT_MOVINGTYPE_NONE;
	if (pAnnot->GetType() != ANNOT_TYPE_LINK) {
		return FALSE;
	}
	
	PDSDK_FloatPoint pt;
	pPageView->ViewToPDF(point, pt);
	if (pAnnot->IsPointInAnnot(pt.x, pt.y)) {
		nMovingType = ANNOT_MOVINGTYPE_NONE;
		return TRUE;
	}

	return FALSE;

}

BOOL CAmdEdt_LinkAnnotHandler::IsPointInAnnot(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, const CPoint& point)
{
	PDSDK_FloatRect rcAnnot = pAnnot->GetRect();
	CRect rcWin;
	pPageView->PDFToView(rcAnnot, rcWin);


	if (rcWin.PtInRect(point)) {
		return TRUE;
	}
	return FALSE;

}
void CAmdEdt_LinkAnnotHandler::SetAnnotBorderColor(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, unsigned int  clr)
{
	iAmdEdt_AnnotHandler::SetAnnotBorderColor(pPageView, pAnnot, clr);
	if (m_pApp) {
		m_pApp->SetAnnotCurrentColor(pAnnot->GetType(), clr);
	}
}
void CAmdEdt_LinkAnnotHandler::SetAnnotFillColor(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, unsigned int clrFill)
{
	iAmdEdt_AnnotHandler::SetAnnotFillColor(pPageView, pAnnot, clrFill);
	if (m_pApp) {
		m_pApp->SetAnnotCurrentColor(pAnnot->GetType(), clrFill);
	}
}

static void _SetCursor(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, const CPoint& point) {
	int iCur = IDC_CUR_HAND;
	PDSDK_FloatRect rc = pAnnot->GetRect();
	CRect rcAnnot(0, 0, 0, 0);
	pPageView->PDFToView(rc, rcAnnot);
	if (rcAnnot.PtInRect(point)) {
		iCur = IDC_CURSOR_POINTLINK;
	}
	HCURSOR hCursor = ::LoadCursor(AfxGetInstanceHandle(), MAKEINTRESOURCE(iCur));
	::SetCursor(hCursor);
	::DestroyCursor(hCursor);

}

BOOL CAmdEdt_LinkAnnotHandler::Annot_OnLButtonDown(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, const CPoint& point) {
	iAmdEdt_Tool* pCurTool = m_pApp->GetCurTool();
	if (pCurTool) {
		CStringA csName = pCurTool->GetName();
		if (0 == csName.CompareNoCase(TNAME_ERASER)) {
			return FALSE;
		}
	}

	CleareCurMovingAnnot();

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
			param.SetSelType("Annot_Link");
			pPageView->GetDocument()->RemoveSelection(&param);
			bOnlyRedrawThis = TRUE;
		}
		else {
			CAmdEdt_AnnotHandlerParam param(pAnnot, pPageView);
			param.SetSelType("Annot_Link");
			
			
		}

	}
	else {
		if (!bCtrl && nSelObjs > 0) {
			pPageView->GetDocument()->ClearSelection();
			bOnlyRedrawThis = FALSE;
		}
		CAmdEdt_AnnotHandlerParam param(pAnnot, pPageView);
		param.SetSelType("Annot_Link");
		pPageView->GetDocument()->AddSelection(&param);
		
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
BOOL CAmdEdt_LinkAnnotHandler::Annot_OnLButtonUp(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, const CPoint& point) {
	iAmdEdt_Tool* pCurTool = m_pApp->GetCurTool();
	if (pCurTool) {
		CStringA csName = pCurTool->GetName();
		if (0 == csName.CompareNoCase(TNAME_ERASER)) {
			return FALSE;
		}
	}
	if (m_bLBtnDown) {
		PDSDK_Dest dst;
		if (pAnnot->GetDestination(dst)) {
			pPageView->GetContainView()->GotoPage(&dst);
		}
		else {
			CStringA szUrl = pAnnot->GetURI();
			if (!szUrl.IsEmpty()) {
				CString csURL = _Utf8ToUnicode(szUrl);
				if (csURL.Left(7).CompareNoCase(L"mailto:") == 0) {
					
				}
				else if (csURL.Find(L".") == -1 && csURL.Find(L"http") == -1)
				{
					ShellExecute(NULL, L"open", L"iexplore.exe", NULL, NULL, SW_SHOWNORMAL);
				}
				else
				{
					CAmdEdt_TrustWebSiteDlg dlg;
					dlg.m_csURL = csURL;
					if (IDOK == dlg.DoModal()) {
						ShellExecute(NULL, L"open", csURL, NULL, NULL, SW_SHOWNORMAL);
					}
					
				}
			}
			else {
				CString csFile = pAnnot->GetFilePath();
				if (!csFile.IsEmpty()) {
					CAmdEdt_TrustLanchFileDlg dlg;
					dlg.m_csFile = csFile;
					if (IDOK == dlg.DoModal()) {
						if (PathIsRelative(csFile)) {

						}
						else {
							CString csExt = csFile.Right(4);
							if (csExt.CompareNoCase(L".pdf") == 0) {
								
								m_pApp->OpenPDF(csFile);
							}
							else {
								ShellExecute(0, L"open", L"Explorer.exe", csFile, 0, SW_SHOW);
							}
						}
					}
					
				}
				
			}
			
		}
	}
	m_bLBtnDown = FALSE;
	m_ptLBtnDown = CPoint(0, 0);
	this->CleareCurMovingAnnot();
	_SetCursor(pPageView, pAnnot, point);
	return TRUE;
}

BOOL CAmdEdt_LinkAnnotHandler::Annot_OnLButtonDblClk(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, const CPoint& point) {




	pPageView->GetContainView()->SetDemoAnnot(pPageView, pAnnot, TRUE);
	return TRUE;
}


BOOL CAmdEdt_LinkAnnotHandler::Annot_OnMouseMove(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, const CPoint& point) {
	
	_SetCursor(pPageView, pAnnot, point);
	return TRUE;
}
BOOL CAmdEdt_LinkAnnotHandler::Annot_OnMouseWheel(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, short zDelta, const CPoint& point) {
	return FALSE;
}
BOOL CAmdEdt_LinkAnnotHandler::Annot_OnRButtonDown(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, const CPoint& point) {
	pPageView->GetContainView()->SetDemoAnnot(pPageView, pAnnot, TRUE);
	

	
	return FALSE;
}
BOOL CAmdEdt_LinkAnnotHandler::Annot_OnRButtonUp(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, const CPoint& point)
{
	
	pPageView->GetDocument()->ClearSelection();
	CAmdEdt_AnnotHandlerParam param(pAnnot, pPageView);
	param.SetSelType("Annot_Link");
	pPageView->GetDocument()->AddSelection(&param);

	CPoint pt = point;
	pPageView->GetContainView()->View_ClientToScreen(pt);

	CWnd* pParent = pPageView->GetContainView()->GetWnd();
	CAmdEdt_Menu m(pParent, IDR_MENU_LINKANNOT);
	m.SetMinWidth(200);
	
	m.SetItemHeight(CSkinMgr::Get()->m_nMenuItemHeight);
	
	









	UINT uCmd = m.TrackPopupMenu(TPM_CENTERALIGN | TPM_TOPALIGN | TPM_RETURNCMD,
		pt.x, pt.y, pParent);

	if (uCmd > 0) {
		switch (uCmd)
		{
		case ID_LINKANNOT_EDIT:
		{
			CAmdEdt_LinkSettingDlg dlg;
			if (IDOK == dlg.DoModal()) {
				int nActType = dlg.m_nActType;
				if (dlg.m_bVisibleRect) {
					pAnnot->SetBorderWidth(dlg.m_nThickness);
					pAnnot->SetBorderStyle(dlg.m_nBorderType);
					pAnnot->SetColor(dlg.m_clrBorder);
					pAnnot->SetOpacity(1.f);
				}
				pAnnot->SetHighlightStyle(dlg.m_nHiglihtType);
				if (dlg.m_bTransparent) {
					pAnnot->SetOpacity(1.f);
				}
				pAnnot->GenerateAppearance();

				
				switch (nActType) {
				case ACT_TYPE_GOTOPAGEVIEW:
				{
					if (m_pDestDlg) {
						m_pDestDlg->DestroyWindow();
						delete m_pDestDlg;
						m_pDestDlg = NULL;
					}
					m_pDestDlg = new CAmdEdt_SetDestDlg(pPageView->GetContainView()->GetWnd());
					m_pDestDlg->m_bModifyAnnot = TRUE;
					m_pDestDlg->m_pDestCtrl = NULL;
					m_pDestDlg->m_pAnnot = pAnnot;
					m_pDestDlg->m_pCmdTargetWnd = pPageView->GetContainView()->GetWnd();
					m_pDestDlg->m_pPageView = pPageView;
					m_pDestDlg->Create(CAmdEdt_SetDestDlg::IDD, pPageView->GetContainView()->GetWnd());
					m_pDestDlg->ShowWindow(SW_SHOW);
				}

				break;
				case ACT_TYPE_URL:
					pAnnot->SetURI(dlg.m_csURL);
					break;
				case ACT_TYPE_FILE:
					pAnnot->SetFilePath(dlg.m_csFile);
					break;
				default:
					break;
				}
				pPageView->GetDocument()->SetChanged(TRUE);
				DWORD dwFlag = pPageView->GetModifyFlags();
				pPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_ANNOTS);
			}
			












		}
		break;

		case ID_LINKANNOT_DELETE:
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
			pPageView->GetDocument()->SetChanged(TRUE);
			DWORD dwFlag = pPageView->GetModifyFlags();
			pPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_ANNOTS);
			
		}
		break;

		default:
			break;
		}
	}

	return TRUE;
}
BOOL CAmdEdt_LinkAnnotHandler::Annot_OnRButtonDblClk(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, UINT nFlags, const CPoint& point) { return TRUE; }
void CAmdEdt_LinkAnnotHandler::Annot_OnMoving(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, int nMovingType, const CPoint& ptOrigin, const CPoint& ptOld,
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
void CAmdEdt_LinkAnnotHandler::Annot_OnMoved(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, int nMovingType, const CPoint& ptOrigin, const CPoint& ptNew) {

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
void CAmdEdt_LinkAnnotHandler::Annot_CancelMoving(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, int nMovingType, const CPoint& ptOrigin, const CPoint& ptNew)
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
BOOL CAmdEdt_LinkAnnotHandler::Annot_OnResizing(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, const CRect& rcOld, const CRect& rcNew, BOOL bFirst) {
	return FALSE;
}


CStringA CAmdEdt_LinkAnnotHandler::GetSelectionType() {
	return "Annot_Link";
}
void* CAmdEdt_LinkAnnotHandler::RemoveSelection(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData, void * RemData)
{
	return NULL;
}
void* CAmdEdt_LinkAnnotHandler::AddSelection(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData, void * AddmData) {
	return NULL;
}
BOOL CAmdEdt_LinkAnnotHandler::Selection_KeyDown(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData, UINT nKeyCode, UINT nFlags)
{
	if (0 != pSelData->GetSelectionType().CompareNoCase("Annot_Link")) {
		return FALSE;
	}

	return m_BaseSelHandler.Selection_KeyDown(pDocument, pSelData, nKeyCode, nFlags);
}
BOOL CAmdEdt_LinkAnnotHandler::Selection_KeyUp(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData, UINT nKeyCode, UINT nFlags) { return TRUE; }
BOOL CAmdEdt_LinkAnnotHandler::Selection_KeyChar(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData, UINT nChar, UINT nFlags) { return TRUE; }
BOOL CAmdEdt_LinkAnnotHandler::CanDelete(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData)
{
	return m_BaseSelHandler.CanDelete(pDocument, pSelData);
}
void CAmdEdt_LinkAnnotHandler::DoDelete(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData)
{
	m_BaseSelHandler.DoDelete(pDocument, pSelData);
}
BOOL CAmdEdt_LinkAnnotHandler::CanCopy(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData)
{
	return m_BaseSelHandler.CanCopy(pDocument, pSelData);
}
void CAmdEdt_LinkAnnotHandler::DoCopy(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData)
{
	m_BaseSelHandler.DoCopy(pDocument, pSelData);
}
BOOL CAmdEdt_LinkAnnotHandler::CanCut(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData)
{
	return m_BaseSelHandler.CanCut(pDocument, pSelData);
}
void CAmdEdt_LinkAnnotHandler::DoCut(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData)
{
	m_BaseSelHandler.DoCut(pDocument, pSelData);
}
BOOL CAmdEdt_LinkAnnotHandler::CanPaste(iAmdEdt_Document* pDocument)
{
	return m_BaseSelHandler.CanPaste(pDocument);
}
void CAmdEdt_LinkAnnotHandler::DoPaste(iAmdEdt_Document* pDocument)
{
	m_BaseSelHandler.DoPaste(pDocument);
}
void CAmdEdt_LinkAnnotHandler::AddCurMovingAnnot(const _CUR_MOVING_ANNOT_RECT& info)
{
	
}
void CAmdEdt_LinkAnnotHandler::CleareCurMovingAnnot()
{
	
}