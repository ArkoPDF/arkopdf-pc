#include "pch.h"
#include "module_annots.h"
#include "tool_ellipse.h"
#include "../internalSDK/iAmdEdt_Names.h"
#include "../resource.h"
#include "annot_undo.h"
#include "../Amd_Language.h"
#include "../floatwnd/annot_panes.h"
#include "../floatwnd/floatingpane_place.h"

CAmdEdt_EllipseAnnotTool::CAmdEdt_EllipseAnnotTool()
{
	m_bProcessing = FALSE;
	m_bLbtnDown = FALSE;
	m_pCurPageView = NULL;
	m_pApp = NULL;
	m_bPersistant = FALSE;
	m_pCreatingAnnot = NULL;
	m_pColorPane = NULL;
	m_pAnnotContextPane = NULL;
	m_dwTickcount = 0;
}
CAmdEdt_EllipseAnnotTool::~CAmdEdt_EllipseAnnotTool()
{

}

void CAmdEdt_EllipseAnnotTool::Init(iAmdEdt_App* pApp) {
	m_pApp = pApp;
	
}
void CAmdEdt_EllipseAnnotTool::Destroy() {
	if (m_pColorPane) {
		m_pColorPane->DestroyWindow();
		delete m_pColorPane;
		m_pColorPane = NULL;
	}
	CloseContextPane();
}
const char* CAmdEdt_EllipseAnnotTool::GetName() {
	return TNAME_ELLIPSE;
}


void CAmdEdt_EllipseAnnotTool::OnActivate(int bPersistent) {
	m_bPersistant = bPersistent;
	iAmdEdt_PageView* pPageView = m_pApp->GetCurDoc()->GetCurPageView();
	int nSel = m_pApp->GetCurDoc()->GetSelectionCount();
	m_pApp->GetCurDoc()->ClearSelection();
	if (nSel) {
		if (pPageView) {
			pPageView->GetContainView()->InvalidateView();
		}
	}
	if (!m_pColorPane) {
		m_pColorPane = new CAnnotRectPane(pPageView->GetContainView()->GetWnd());
		m_pColorPane->SetAnnotType(ANNOT_TYPE_CIRCLE);
		m_pColorPane->Create(IDD_ANNOT_RECT_PANE, NULL);
	
		UINT uID = ID_MBTN_ANNOT_ECLLIPSE;
		m_pColorPane->SetBtnCmdID(uID);
		m_pApp->RegisterPopbarToMainBtn(uID, m_pColorPane);

		
	}
	
	m_pApp->RegisterPopbarToMainBtn(ID_MBTN_ANNOT_DRAW, m_pColorPane);
}
void CAmdEdt_EllipseAnnotTool::OnDeactivate(iAmdEdt_Tool* pWillActiveTool) {
	m_bLbtnDown = FALSE;
	m_pCurPageView = NULL;

	int nSel = m_pApp->GetCurDoc()->GetSelectionCount();
	m_pApp->GetCurDoc()->ClearSelection();
	if (nSel) {
		iAmdEdt_PageView* pPageView = m_pApp->GetCurDoc()->GetCurPageView();
		if (pPageView) {
			pPageView->GetContainView()->InvalidateView();
		}
	}
}


int CAmdEdt_EllipseAnnotTool::OnLButtonDown(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) {

	iAmdEdt_Document* pAmdDoc = pPageView->GetDocument();
	if (NULL == pAmdDoc) {
		return 0;
	}
	HideAnnotContextPane();
	
	

	m_bProcessing = TRUE;
	m_bLbtnDown = TRUE;
	m_pCurPageView = pPageView;
	m_ptStartPoint = point;
	return TRUE;
}
int CAmdEdt_EllipseAnnotTool::OnLButtonUp(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) {
BOOL bFirst = FALSE;
	DWORD dwTick = ::GetTickCount();
	if (0 == m_dwTickcount) {
		bFirst = TRUE;
	}
	DWORD dwDelta = dwTick - m_dwTickcount;
	m_dwTickcount = dwTick;

	int dx = abs(point.x - m_ptStartPoint.x);
	int dy = abs(point.y - m_ptStartPoint.y);
	if (NULL == m_pCurPageView || !m_bLbtnDown 
		|| m_rcCur.IsRectEmpty()
		|| (dx < 4 && dy < 4)) {
		m_ptStartPoint = CPoint(-1, -1);
		m_bLbtnDown = FALSE;
		m_bProcessing = FALSE;
		m_pCreatingAnnot = NULL;

		
		int nSels = pPageView->GetDocument()->GetSelectionCount();
		for (int i = 0; i < nSels; i++) {
			iAmdEdt_HandlerParam* pSelObj = pPageView->GetDocument()->GetSelection(i);
			if (pSelObj) {
				if (0 == pSelObj->GetType().Compare("Annot")
					&& pSelObj->GetSubType() == ANNOT_TYPE_CIRCLE) {
					IPDF_Annot* pAnnot = (IPDF_Annot*)pSelObj->GetPrivate();
					if (pAnnot) {
						PDSDK_FloatPoint pt;
						pPageView->ViewToPDF(point, pt);
						if (pAnnot->IsPointInAnnot(pt.x, pt.y)) {
							if (bFirst || dwDelta >= 500) {
								ShowAnnotContextPane(pAnnot, pPageView, point);
								m_dwTickcount = dwTick;
							}
							else if (dwDelta < 500) {
								HideAnnotContextPane();
								m_dwTickcount = 0;
							}
						}
					}
				}
			}
		}
		return FALSE;
	}
	


	
	if (m_pCreatingAnnot) {
		PDSDK_FloatRect rc(m_rcCur.left, m_rcCur.bottom, m_rcCur.right, m_rcCur.top);
		m_pCurPageView->ViewToPDF(m_rcCur, rc);
		rc.Normalize();
		PDSDK_FloatPoint ptLB; ptLB.x = rc.left; ptLB.y = rc.bottom;
		PDSDK_FloatPoint ptRT; ptRT.x = rc.right; ptRT.y = rc.top;
		PDSDK_FloatPoint* pPoints[2];
		pPoints[0] = &ptLB; pPoints[1] = &ptRT;
		m_pCreatingAnnot->SetPoints(pPoints, 2);
		pPageView->GetDocument()->SetChanged(TRUE);
		DWORD dwFlag = pPageView->GetModifyFlags();
		pPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_ANNOTS);
		
		IPDF_Annot* pPopup = Annot_CreatPopup(m_pCreatingAnnot, m_pCurPageView);
		int index = -1;
		iAmdEdt_PageView* pCurView = pPageView->GetDocument()->GetCurPageView(&index);
		if (pCurView == m_pCurPageView) {
			IPDF_Page* pPage = pCurView->GetPDPage();
			if (pPage) {
				void* page_handler = pPage->GetHandler();
				CAmdEdt_AnnotUndo_Create* pUndoItem = new CAmdEdt_AnnotUndo_Create(pPageView->GetDocument(), index,
					page_handler, m_pCreatingAnnot->GetAnnotHandler(), pPopup->GetAnnotHandler());

				pPageView->GetDocument()->GetUndo()->AddItem(pUndoItem);
			}

		}

		pPageView->GetContainView()->SetDemoAnnot(pPageView, m_pCreatingAnnot, TRUE);
		pPageView->GetContainView()->OnAddAnnot(pPageView, m_pCreatingAnnot);
	}

	
	m_pCurPageView->GetContainView()->InvalidateView();

	pPageView->GetDocument()->ClearSelection();
	CAmdEdt_AnnotHandlerParam param(m_pCreatingAnnot, pPageView);
	param.SetSelType("Annot_Oval");
	

	m_ptStartPoint = CPoint(-1, -1);
	m_bLbtnDown = FALSE;
	m_bProcessing = FALSE;
	m_pCreatingAnnot = NULL;
	m_rcCur.SetRectEmpty();
	if (!m_bPersistant) {
		m_pApp->SetCurTool(TNAME_HAND, TRUE);
	}
	if (param.GetPrivate()) {
		pPageView->GetDocument()->AddSelection(&param);
		
	}
	m_dwTickcount = 0;
	return TRUE;
}
int CAmdEdt_EllipseAnnotTool::OnLButtonDblClk(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) {
	HideAnnotContextPane();
	IPDF_AnnotList* pAnnots = pPageView->GetAnnotList();
	if (pAnnots) {
		PDSDK_FloatPoint pt;
		pPageView->ViewToPDF(point, pt);

		int nAnnots = pAnnots->Count();
		for (int i = nAnnots - 1; i >= 0; i--) {
			IPDF_Annot* pAnnot = pAnnots->GetAnnot(i);
			if (pAnnot) {
				PDSDK_FloatRect rcAnnot = pAnnot->GetRect();
				if (rcAnnot.IsPointIn(pt.x, pt.y)) {
					pPageView->ShowPopupWnd(pAnnot, point, TRUE);
					return TRUE;
				}
			}
		}
	}
	return FALSE;
}

BOOL CAmdEdt_EllipseAnnotTool::CreateCurAnnot()
{
	if (NULL == m_pCurPageView || m_rcCur.IsRectEmpty()) {
		return FALSE;
	}
	
	CRect rcAnnot;
	CStringA csDate = Annot_GenerateDateString();
	IPDF_AnnotList* pList = m_pCurPageView->GetPDPage()->LoadAnnotList();
	if (pList) {
		IPDF_Annot* pAnnot = pList->AddAnnot(ANNOT_TYPE_CIRCLE);
		if (pAnnot) {
			m_pCreatingAnnot = pAnnot;
			pAnnot->SetFlags(ANNOT_FLAG_PRINT);
			CAmdEdt_AnnotSetting* pSetting = CAmdEdt_AnnotsModule::GetSettingMgr()->GetSetting(ANNOT_TYPE_CIRCLE);
			unsigned int cur_clr = m_pApp->GetAnnotCurrentColor(ANNOT_TYPE_CIRCLE);
			pAnnot->SetColor((unsigned int)-1 == cur_clr ? pSetting->m_clrBorder : cur_clr);
			pAnnot->SetBorderWidth(pSetting->m_nBorderWidth);
			pAnnot->SetBorderStyle(pSetting->m_nBorderEffect);
			pAnnot->SetOpacity(pSetting->m_fOpacity);
			pAnnot->SetAuthor(pSetting->m_csAuthor);
			pAnnot->SetSubject(pSetting->m_csSubject);
			CStringA csName = Annot_GenerateName();
			pAnnot->SetAnnotName(csName);
			pAnnot->SetDate(csDate, 0);
			pAnnot->SetDate(csDate, 1);

			
			PDSDK_FloatRect rc(m_rcCur.left, m_rcCur.bottom, m_rcCur.right, m_rcCur.top);
			m_pCurPageView->ViewToPDF(m_rcCur, rc);
			rc.Normalize();
			PDSDK_FloatPoint ptLB; ptLB.x = rc.left; ptLB.y = rc.bottom;
			PDSDK_FloatPoint ptRT; ptRT.x = rc.right; ptRT.y = rc.top;
			PDSDK_FloatPoint* pPoints[2];
			pPoints[0] = &ptLB; pPoints[1] = &ptRT;
			pAnnot->SetPoints(pPoints, 2);

		}

	}
	return TRUE;
}
int CAmdEdt_EllipseAnnotTool::OnMouseMove(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) {
	
	HCURSOR hCursor = ::LoadCursor(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDC_CURSOR_CROSS));
	::SetCursor(hCursor);
	::DestroyCursor(hCursor);

	if (!m_pCurPageView || m_pCurPageView != pPageView) {
		return FALSE;
	}
	if (m_bLbtnDown) {
		
		int dx = abs(point.x - m_ptStartPoint.x);
		int dy = abs(point.y - m_ptStartPoint.y);
		if (dx < 4 && dy < 4) {
			if (m_pCreatingAnnot) {
				IPDF_AnnotList* pList = m_pCurPageView->GetPDPage()->LoadAnnotList();
				if (pList) {
					pList->RemoveAnnot(m_pCreatingAnnot);
					m_pCreatingAnnot = NULL;
				}
			}
			return TRUE;
		}

		CRect rcVisible;
		pPageView->GetVisibleRect(rcVisible);
		CPoint pt = point;
		if (pt.x < rcVisible.TopLeft().x) {
			pt.x = rcVisible.TopLeft().x;
		}
		if (pt.x > rcVisible.BottomRight().x) {
			pt.x = rcVisible.BottomRight().x;
		}
		if (pt.y > rcVisible.BottomRight().y) {
			pt.y = rcVisible.BottomRight().y;
		}
		if (pt.y < rcVisible.TopLeft().y) {
			pt.y = rcVisible.TopLeft().y;
		}

		m_ptEndPoint = pt;
		CRect rcCur(m_ptStartPoint.x, m_ptStartPoint.y, pt.x, pt.y);
		rcCur.NormalizeRect();
		if ((nFlags & MK_SHIFT) == MK_SHIFT) {
			
			LONG a = rcCur.right - rcCur.left;
			LONG b = rcCur.bottom - rcCur.top;
			LONG c = __min(abs(a), abs(b));
			if (a != 0) {
				rcCur.right = rcCur.left + c * a / abs(a);
			}
			if (b != 0) {
				rcCur.bottom = rcCur.top + c * b / abs(b);
			}
		}
		m_rcCur = rcCur;
		
		if (NULL == m_pCreatingAnnot) {
			CreateCurAnnot();
		}
		else {
			
			PDSDK_FloatPoint ptStart;
			PDSDK_FloatPoint ptEnd;
			m_pCurPageView->ViewToPDF(m_ptStartPoint, ptStart);
			m_pCurPageView->ViewToPDF(m_ptEndPoint, ptEnd);
			PDSDK_FloatRect rc(ptStart.x, ptStart.y, ptEnd.x, ptEnd.y);
			rc.Normalize();
			PDSDK_FloatPoint ptLB; ptLB.x = rc.left; ptLB.y = rc.bottom;
			PDSDK_FloatPoint ptRT; ptRT.x = rc.right; ptRT.y = rc.top;
			PDSDK_FloatPoint* pPoints[2];
			pPoints[0] = &ptLB; pPoints[1] = &ptRT;
			m_pCreatingAnnot->SetPoints(pPoints, 2);
		}
		m_pCurPageView->GetContainView()->InvalidateView();

	}

	return FALSE;
}
int CAmdEdt_EllipseAnnotTool::OnRButtonDown(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) {
	HideAnnotContextPane();
	return FALSE;
}
int CAmdEdt_EllipseAnnotTool::OnRButtonUp(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) {
	return FALSE;
}
int CAmdEdt_EllipseAnnotTool::OnRButtonDblClk(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) {
	return FALSE;
}
int CAmdEdt_EllipseAnnotTool::OnMouseWheel(iAmdEdt_PageView* pPageView, UINT nFlags, short zDelta, const CPoint& point) {
	HideAnnotContextPane();
	return FALSE;
}

int CAmdEdt_EllipseAnnotTool::OnDraw(iAmdEdt_PageView* pPageView, HDC hDC) {
	return FALSE;
}

int CAmdEdt_EllipseAnnotTool::OnKeyDown(UINT nKeyCode, UINT nFlags) {
	return FALSE;
}
int CAmdEdt_EllipseAnnotTool::OnKeyUp(UINT nKeyCode, UINT nFlags) {
	return FALSE;
}
int CAmdEdt_EllipseAnnotTool::OnChar(UINT nKeyCode, UINT nFlags) {
	return FALSE;
}
void CAmdEdt_EllipseAnnotTool::OnAppMinimized(iAmdEdt_PageView* pPageView)
{
	CloseContextPane();
}
int CAmdEdt_EllipseAnnotTool::IsProcessing() {
	return m_bProcessing;
}
iAmdEdt_MousePointHandler* CAmdEdt_EllipseAnnotTool::GetMousePointHandler()
{
	
	return NULL;
}
int CAmdEdt_EllipseAnnotTool::DoCopy() {
	return FALSE;
}
int CAmdEdt_EllipseAnnotTool::DoCut() {
	return FALSE;
}
int CAmdEdt_EllipseAnnotTool::DoReplace() {
	return FALSE;
}
int CAmdEdt_EllipseAnnotTool::DoDelete() {
	return FALSE;
}
int CAmdEdt_EllipseAnnotTool::DoPaste() {
	return FALSE;
}

void CAmdEdt_EllipseAnnotTool::OnDocActive(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_EllipseAnnotTool::OnDocDeActive(iAmdEdt_Document* pDoc) {
	CloseContextPane();
}
void CAmdEdt_EllipseAnnotTool::OnDocWillOpen(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_EllipseAnnotTool::OnDocDidOpen(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_EllipseAnnotTool::OnDocWillClose(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_EllipseAnnotTool::OnDocDidClose(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_EllipseAnnotTool::OnDocWillSave(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_EllipseAnnotTool::OnDocDidSave(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_EllipseAnnotTool::OnDocWillPrint(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_EllipseAnnotTool::OnDocDidPrint(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_EllipseAnnotTool::ShowAnnotContextPane(IPDF_Annot* pAnnot, iAmdEdt_PageView* pPageView, const CPoint& point)
{
	CloseContextPane();
	m_pAnnotContextPane = new CAnnotContextPane(pPageView->GetContainView()->GetWnd());
	m_pAnnotContextPane->SetAnnot(pAnnot, pPageView);
	m_pAnnotContextPane->SetAnnotSelectionHandler(NULL);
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
void CAmdEdt_EllipseAnnotTool::CloseContextPane()
{
	if (m_pAnnotContextPane) {
		m_pAnnotContextPane->DestroyWindow();
		delete m_pAnnotContextPane;
		m_pAnnotContextPane = NULL;
	}
}

void CAmdEdt_EllipseAnnotTool::HideAnnotContextPane()
{
	if (m_pAnnotContextPane) {
		if (m_pAnnotContextPane == m_pAnnotContextPane->GetCapture()) {
			ReleaseCapture();
		}
		m_pAnnotContextPane->ShowWindow(SW_HIDE);
	}
}