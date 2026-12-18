#include "pch.h"
#include "module_annots.h"
#include "tool_polygon.h"
#include "../internalSDK/iAmdEdt_Names.h"
#include "../resource.h"
#include "annot_undo.h"
#include "../Amd_Language.h"
#include "../floatwnd/annot_panes.h"
#include "../floatwnd/floatingpane_place.h"

CAmdEdt_PolygonAnnotTool::CAmdEdt_PolygonAnnotTool()
{
	m_bProcessing = FALSE;
	m_bLbtnDown = FALSE;
	m_pCurPageView = NULL;
	m_pApp = NULL;
	m_bPersistant = FALSE;
	m_pCreatingAnnot = NULL;
	m_pColorPane = NULL;
	m_pAnnotContextPane = NULL;
	m_nMeasureType = 0;
}
CAmdEdt_PolygonAnnotTool::~CAmdEdt_PolygonAnnotTool()
{

}

void CAmdEdt_PolygonAnnotTool::Init(iAmdEdt_App* pApp) {
	m_pApp = pApp;
	
	if (m_pApp) {
		m_pApp->RegisterDocumentEvent(this);
	}
	

}
void CAmdEdt_PolygonAnnotTool::Destroy() {
	if (m_pColorPane) {
		m_pColorPane->DestroyWindow();
		delete m_pColorPane;
		m_pColorPane = NULL;
	}
	CloseContextPane();
}
UINT CAmdEdt_PolygonAnnotTool::GetToolBtnID() {
	return ID_MBTN_ANNOT_POLYGON;
}
UINT CAmdEdt_PolygonAnnotTool::GetGroupBtnID() {
	return ID_MBTN_ANNOT_DRAW;
}
const char* CAmdEdt_PolygonAnnotTool::GetName() {
	return TNAME_POLYGON;
}


void CAmdEdt_PolygonAnnotTool::OnActivate(int bPersistent) {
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
		m_pColorPane->SetAnnotType(ANNOT_TYPE_POLYGON);
		m_pColorPane->Create(IDD_ANNOT_RECT_PANE, NULL);
		UINT uID = GetToolBtnID();
		m_pColorPane->SetBtnCmdID(uID);
		m_pApp->RegisterPopbarToMainBtn(uID, m_pColorPane);

	
	}
	
	m_pApp->RegisterPopbarToMainBtn(GetGroupBtnID(), m_pColorPane);
}
void CAmdEdt_PolygonAnnotTool::OnDeactivate(iAmdEdt_Tool* pWillActiveTool) {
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


int CAmdEdt_PolygonAnnotTool::OnLButtonDown(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) {

	iAmdEdt_Document* pAmdDoc = pPageView->GetDocument();
	if (NULL == pAmdDoc) {
		return 0;
	}
	

	




	if (m_nMeasureType != 0 && m_lsPoints.GetSize() >= 3) {
		CPoint first = m_lsPoints.GetAt(0);
		if (abs(point.x - first.x) <= 8 && abs(point.y - first.y) <= 8) {
			m_bLbtnDown = TRUE;
			return FinishCurAnnot(pPageView);
		}
	}

	m_bProcessing = TRUE;
	m_bLbtnDown = TRUE;
	m_pCurPageView = pPageView;

	CPoint pt = point;
	m_lsPoints.Add(pt);


	return TRUE;
}
int CAmdEdt_PolygonAnnotTool::OnLButtonUp(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) {
	if (NULL == m_pCurPageView || !m_bLbtnDown) {
		return FALSE;
	}

	return TRUE;
}
int CAmdEdt_PolygonAnnotTool::OnLButtonDblClk(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) {
	return FinishCurAnnot(pPageView);
}





BOOL CAmdEdt_PolygonAnnotTool::FinishCurAnnot(iAmdEdt_PageView* pPageView)
{
	if (NULL == pPageView || NULL == m_pCurPageView) {
		return FALSE;
	}
	int nPoints = m_lsPoints.GetSize();
	
	if (m_pCreatingAnnot) {
		PDSDK_FloatPoint** pPoints = (PDSDK_FloatPoint**)malloc(sizeof(PDSDK_FloatPoint*)* nPoints);

		for (int i = 0; i < nPoints; i++) {
			PDSDK_FloatPoint* p = new PDSDK_FloatPoint;
			CPoint ptTemp = m_lsPoints.GetAt(i);
			pPageView->ViewToPDF(ptTemp, *p);
			pPoints[i] = p;
		}
		m_pCreatingAnnot->SetPoints(pPoints, nPoints);

		for (int i = 0; i < nPoints; i++) {
			PDSDK_FloatPoint* p = pPoints[i];
			delete p;
		}
		free(pPoints);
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

	if (!m_bPersistant) {
		m_pApp->SetCurTool(TNAME_HAND, TRUE);
	}

	pPageView->GetDocument()->ClearSelection();
	CAmdEdt_AnnotHandlerParam param(m_pCreatingAnnot, pPageView);
	param.SetSelType("Annot_Polygon");
	pPageView->GetDocument()->AddSelection(&param);

	m_bLbtnDown = FALSE;
	m_bProcessing = FALSE;
	m_pCreatingAnnot = NULL;
	m_lsPoints.RemoveAll();
	return TRUE;
}

BOOL CAmdEdt_PolygonAnnotTool::CreateCurAnnot(const CArray<CPoint, CPoint&>& lsPoints)
{
	if (NULL == m_pCurPageView) {
		return FALSE;
	}
	

	CRect rcAnnot;
	CStringA csDate = Annot_GenerateDateString();

	IPDF_AnnotList* pList = m_pCurPageView->GetPDPage()->LoadAnnotList();
	if (pList) {
		IPDF_Annot* pAnnot = pList->AddAnnot(ANNOT_TYPE_POLYGON);
		if (pAnnot) {
			m_pCreatingAnnot = pAnnot;
			
			if (m_nMeasureType) {
				pAnnot->SetMeasureType(m_nMeasureType);
			}

			pAnnot->SetFlags(ANNOT_FLAG_PRINT);
			CAmdEdt_AnnotSetting* pSetting = CAmdEdt_AnnotsModule::GetSettingMgr()->GetSetting(ANNOT_TYPE_POLYGON);
			unsigned int cur_clr = m_pApp->GetAnnotCurrentColor(ANNOT_TYPE_POLYGON);
			pAnnot->SetColor((unsigned int)-1 == cur_clr ? pSetting->m_clrBorder : cur_clr);
			
			
			if ((DWORD)-1 != pSetting->m_clrFill) {
				pAnnot->SetFillColor(pSetting->m_clrFill);
			}
			pAnnot->SetBorderWidth(pSetting->m_nBorderWidth);
			pAnnot->SetBorderStyle(pSetting->m_nBorderEffect);
			pAnnot->SetOpacity(pSetting->m_fOpacity);
			pAnnot->SetAuthor(pSetting->m_csAuthor);
			pAnnot->SetSubject(pSetting->m_csSubject);
			CStringA csName = Annot_GenerateName();
			pAnnot->SetAnnotName(csName);
			pAnnot->SetDate(csDate, 0);
			pAnnot->SetDate(csDate, 1);


			
			int nPoints = lsPoints.GetSize();
			PDSDK_FloatPoint** pPoints = (PDSDK_FloatPoint**)malloc(sizeof(PDSDK_FloatPoint*)* nPoints);

			for (int i = 0; i < nPoints; i++) {
				PDSDK_FloatPoint* p = new PDSDK_FloatPoint;
				CPoint ptTemp = lsPoints.GetAt(i);
				m_pCurPageView->ViewToPDF(ptTemp, *p);
				pPoints[i] = p;
			}
			m_pCreatingAnnot->SetPoints(pPoints, nPoints);

			for (int i = 0; i < nPoints; i++) {
				PDSDK_FloatPoint* p = pPoints[i];
				delete p;
			}
			free(pPoints);

		}
		

	
	}
	return TRUE;
}
int CAmdEdt_PolygonAnnotTool::OnMouseMove(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) {
	
	HCURSOR hCursor = ::LoadCursor(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDC_CURSOR_CROSS));
	::SetCursor(hCursor);
	::DestroyCursor(hCursor);
	if (!m_pCurPageView || m_pCurPageView != pPageView) {
		return FALSE;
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

		
		CArray<CPoint, CPoint&> lsPoints;
		lsPoints.Append(m_lsPoints);
		CPoint ptCur = point;
		lsPoints.Add(ptCur);

		int nPoints = lsPoints.GetSize();
		if (nPoints < 2) {
			return FALSE;
		}
		
		if (NULL == m_pCreatingAnnot) {
			
			CreateCurAnnot(lsPoints);
		}
		else {
			
			PDSDK_FloatPoint** pPoints = (PDSDK_FloatPoint**)malloc(sizeof(PDSDK_FloatPoint*)* nPoints);

			for (int i = 0; i < nPoints; i++) {
				PDSDK_FloatPoint* p = new PDSDK_FloatPoint;
				CPoint ptTemp = lsPoints.GetAt(i);
				m_pCurPageView->ViewToPDF(ptTemp, *p);
				pPoints[i] = p;
			}
			m_pCreatingAnnot->SetPoints(pPoints, nPoints);

			for (int i = 0; i < nPoints; i++) {
				PDSDK_FloatPoint* p = pPoints[i];
				delete p;
			}
			free(pPoints);
		}
		m_pCurPageView->GetContainView()->InvalidateView();



	return TRUE;
}
int CAmdEdt_PolygonAnnotTool::OnRButtonDown(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) {
	HideAnnotContextPane();
	return FALSE;
}
int CAmdEdt_PolygonAnnotTool::OnRButtonUp(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) {
	return FALSE;
}
int CAmdEdt_PolygonAnnotTool::OnRButtonDblClk(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) {
	return FALSE;
}
int CAmdEdt_PolygonAnnotTool::OnMouseWheel(iAmdEdt_PageView* pPageView, UINT nFlags, short zDelta, const CPoint& point) {
	HideAnnotContextPane();
	return FALSE;
}

int CAmdEdt_PolygonAnnotTool::OnDraw(iAmdEdt_PageView* pPageView, HDC hDC) {
	return FALSE;
}

int CAmdEdt_PolygonAnnotTool::OnKeyDown(UINT nKeyCode, UINT nFlags) {
	return FALSE;
}
int CAmdEdt_PolygonAnnotTool::OnKeyUp(UINT nKeyCode, UINT nFlags) {
	return FALSE;
}
int CAmdEdt_PolygonAnnotTool::OnChar(UINT nKeyCode, UINT nFlags) {
	return FALSE;
}

int CAmdEdt_PolygonAnnotTool::IsProcessing() {
	return m_bProcessing;
}
iAmdEdt_MousePointHandler* CAmdEdt_PolygonAnnotTool::GetMousePointHandler()
{
	
	return NULL;
}
int CAmdEdt_PolygonAnnotTool::DoCopy() {
	return FALSE;
}
int CAmdEdt_PolygonAnnotTool::DoCut() {
	return FALSE;
}
int CAmdEdt_PolygonAnnotTool::DoReplace() {
	return FALSE;
}
int CAmdEdt_PolygonAnnotTool::DoDelete() {
	return FALSE;
}
int CAmdEdt_PolygonAnnotTool::DoPaste() {
	return FALSE;
}

void CAmdEdt_PolygonAnnotTool::OnDocActive(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_PolygonAnnotTool::OnDocDeActive(iAmdEdt_Document* pDoc) {
	CloseContextPane();
}
void CAmdEdt_PolygonAnnotTool::OnDocWillOpen(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_PolygonAnnotTool::OnDocDidOpen(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_PolygonAnnotTool::OnDocWillClose(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_PolygonAnnotTool::OnDocDidClose(iAmdEdt_Document* pDoc) {
	
	m_pCreatingAnnot = NULL;
	m_pCurPageView = NULL;
	m_bLbtnDown = FALSE;
	m_bProcessing = FALSE;
	m_lsPoints.RemoveAll();
	CloseContextPane();
}
void CAmdEdt_PolygonAnnotTool::OnDocWillSave(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_PolygonAnnotTool::OnDocDidSave(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_PolygonAnnotTool::OnDocWillPrint(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_PolygonAnnotTool::OnDocDidPrint(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_PolygonAnnotTool::OnAppMinimized(iAmdEdt_PageView* pPageView)
{
	CloseContextPane();
}
void CAmdEdt_PolygonAnnotTool::ShowAnnotContextPane(IPDF_Annot* pAnnot, iAmdEdt_PageView* pPageView, const CPoint& point)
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
void CAmdEdt_PolygonAnnotTool::CloseContextPane()
{
	if (m_pAnnotContextPane) {
		m_pAnnotContextPane->DestroyWindow();
		delete m_pAnnotContextPane;
		m_pAnnotContextPane = NULL;
	}
}
void CAmdEdt_PolygonAnnotTool::HideAnnotContextPane()
{
	if (m_pAnnotContextPane) {
		if (m_pAnnotContextPane == m_pAnnotContextPane->GetCapture()) {
			ReleaseCapture();
		}
		m_pAnnotContextPane->ShowWindow(SW_HIDE);
	}
}