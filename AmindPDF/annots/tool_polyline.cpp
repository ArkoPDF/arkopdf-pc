#include "pch.h"
#include "module_annots.h"
#include "tool_polyline.h"
#include "../internalSDK/iAmdEdt_Names.h"
#include "../resource.h"
#include "annot_undo.h"
#include "../Amd_Language.h"
#include "../floatwnd/annot_panes.h"
CAmdEdt_PolylineAnnotTool::CAmdEdt_PolylineAnnotTool()
{
	m_bProcessing = FALSE;
	m_bLbtnDown = FALSE;
	m_pCurPageView = NULL;
	m_pApp = NULL;
	m_bPersistant = FALSE;
	m_pCreatingAnnot = NULL;
	m_pColorPane = NULL;
	m_nMeasureType = 0;
}
CAmdEdt_PolylineAnnotTool::~CAmdEdt_PolylineAnnotTool()
{

}

void CAmdEdt_PolylineAnnotTool::Init(iAmdEdt_App* pApp) {
	m_pApp = pApp;
	
	if (m_pApp) {
		m_pApp->RegisterDocumentEvent(this);
	}
	
}
void CAmdEdt_PolylineAnnotTool::Destroy() {
	if (m_pColorPane) {
		m_pColorPane->DestroyWindow();
		delete m_pColorPane;
		m_pColorPane = NULL;
	}
}
UINT CAmdEdt_PolylineAnnotTool::GetToolBtnID() {
	return ID_MBTN_ANNOT_POLYLINE;
}
UINT CAmdEdt_PolylineAnnotTool::GetGroupBtnID() {
	return ID_MBTN_ANNOT_DRAW;
}
const char* CAmdEdt_PolylineAnnotTool::GetName() {
	return TNAME_POLYLINE;
}


void CAmdEdt_PolylineAnnotTool::OnActivate(int bPersistent) {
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
		m_pColorPane = new CAnnotPencilPane(pPageView->GetContainView()->GetWnd());
		m_pColorPane->SetAnnotType(ANNOT_TYPE_POLYLINE);
		m_pColorPane->Create(IDD_ANNOT_PENCIL_PANE, NULL);
		
		UINT uID = GetToolBtnID();
		m_pColorPane->SetBtnCmdID(uID);
		m_pApp->RegisterPopbarToMainBtn(uID, m_pColorPane);

	
	}
	
	m_pApp->RegisterPopbarToMainBtn(GetGroupBtnID(), m_pColorPane);
}
void CAmdEdt_PolylineAnnotTool::OnDeactivate(iAmdEdt_Tool* pWillActiveTool) {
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


int CAmdEdt_PolylineAnnotTool::OnLButtonDown(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) {
	iAmdEdt_Document* pAmdDoc = pPageView->GetDocument();
	if (NULL == pAmdDoc) {
		return 0;
	}
	

	





	if (m_nMeasureType != 0 && m_lsPoints.GetSize() >= 2) {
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
int CAmdEdt_PolylineAnnotTool::OnLButtonUp(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) {
	if (NULL == m_pCurPageView) {
		return FALSE;
	}

	
	return TRUE;
}
int CAmdEdt_PolylineAnnotTool::OnLButtonDblClk(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) {
	if (NULL == m_pCurPageView) {
		return FALSE;
	}
	return FinishCurAnnot(pPageView);
}






BOOL CAmdEdt_PolylineAnnotTool::FinishCurAnnot(iAmdEdt_PageView* pPageView)
{
	if (NULL == pPageView || NULL == m_pCurPageView) {
		return FALSE;
	}
	CArray<CPoint, CPoint&> pts;
	pts.Append(m_lsPoints);
	if (m_nMeasureType == 2 && pts.GetSize() >= 3) {
		CPoint first = pts.GetAt(0);
		CPoint last = pts.GetAt(pts.GetSize() - 1);
		if (abs(first.x - last.x) > 1 || abs(first.y - last.y) > 1) {
			pts.Add(first);
		}
	}
	int nPoints = pts.GetSize();
	
	if (m_pCreatingAnnot) {
		PDSDK_FloatPoint** pPoints = (PDSDK_FloatPoint**)malloc(sizeof(PDSDK_FloatPoint*)* nPoints);

		for (int i = 0; i < nPoints; i++) {
			PDSDK_FloatPoint* p = new PDSDK_FloatPoint;
			CPoint ptTemp = pts.GetAt(i);
			pPageView->ViewToPDF(ptTemp, *p);
			pPoints[i] = p;
		}
		m_pCreatingAnnot->SetPoints(pPoints, nPoints);

		for (int i = 0; i < nPoints; i++) {
			PDSDK_FloatPoint* p = pPoints[i];
			delete p;
		}
		free(pPoints);

		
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
		pPageView->GetContainView()->OnAddAnnot(pPageView, m_pCreatingAnnot);
		pPageView->GetContainView()->SetDemoAnnot(pPageView, m_pCreatingAnnot, TRUE);
		pPageView->GetDocument()->SetChanged(TRUE);
		DWORD dwFlag = pPageView->GetModifyFlags();
		pPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_ANNOTS);
	}



	m_pCurPageView->GetContainView()->InvalidateView();

	pPageView->GetDocument()->ClearSelection();
	CAmdEdt_AnnotHandlerParam param(m_pCreatingAnnot, pPageView);
	param.SetSelType("Annot_PolyLine)");
	


	m_bLbtnDown = FALSE;
	m_pCreatingAnnot = NULL;
	m_lsPoints.RemoveAll();

	if (!m_bPersistant) {
		m_pApp->SetCurTool(TNAME_HAND, TRUE);
	}

	if (param.GetPrivate()) {
		pPageView->GetDocument()->AddSelection(&param);
	
	}
	return TRUE;
}

BOOL CAmdEdt_PolylineAnnotTool::CreateCurAnnot(const CArray<CPoint, CPoint&>& lsPoints)
{
	if (NULL == m_pCurPageView) {
		return FALSE;
	}
	
	CRect rcAnnot;
	CStringA csDate = Annot_GenerateDateString();
	IPDF_AnnotList* pList = m_pCurPageView->GetPDPage()->LoadAnnotList();
	if (pList) {
		IPDF_Annot* pAnnot = pList->AddAnnot(ANNOT_TYPE_POLYLINE);
		if (pAnnot) {
			m_pCreatingAnnot = pAnnot;
			
			if (m_nMeasureType) {
				pAnnot->SetMeasureType(m_nMeasureType);
			}

			pAnnot->SetFlags(ANNOT_FLAG_PRINT);
			CAmdEdt_AnnotSetting* pSetting = CAmdEdt_AnnotsModule::GetSettingMgr()->GetSetting(ANNOT_TYPE_POLYLINE);
			unsigned int cur_clr = m_pApp->GetAnnotCurrentColor(ANNOT_TYPE_POLYLINE);
			pAnnot->SetColor((unsigned int)-1 == cur_clr ? pSetting->m_clrBorder : cur_clr);
			pAnnot->SetBorderWidth(pSetting->m_nBorderWidth);
			pAnnot->SetBorderStyle(pSetting->m_nBorderEffect);
			pAnnot->SetOpacity(pSetting->m_fOpacity);
			pAnnot->SetAuthor(pSetting->m_csAuthor);
			pAnnot->SetSubject(pSetting->m_csSubject);
			CStringA csName = Annot_GenerateName();
			pAnnot->SetAnnotName(csName);
			pAnnot->SetDate(csDate, 0);


			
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
int CAmdEdt_PolylineAnnotTool::OnMouseMove(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) {
	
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
int CAmdEdt_PolylineAnnotTool::OnRButtonDown(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) {
	return FALSE;
}
int CAmdEdt_PolylineAnnotTool::OnRButtonUp(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) {
	return FALSE;
}
int CAmdEdt_PolylineAnnotTool::OnRButtonDblClk(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) {
	return FALSE;
}
int CAmdEdt_PolylineAnnotTool::OnMouseWheel(iAmdEdt_PageView* pPageView, UINT nFlags, short zDelta, const CPoint& point) {
	return FALSE;
}

int CAmdEdt_PolylineAnnotTool::OnDraw(iAmdEdt_PageView* pPageView, HDC hDC) {
	return FALSE;
}

int CAmdEdt_PolylineAnnotTool::OnKeyDown(UINT nKeyCode, UINT nFlags) {
	return FALSE;
}
int CAmdEdt_PolylineAnnotTool::OnKeyUp(UINT nKeyCode, UINT nFlags) {
	return FALSE;
}
int CAmdEdt_PolylineAnnotTool::OnChar(UINT nKeyCode, UINT nFlags) {
	return FALSE;
}

int CAmdEdt_PolylineAnnotTool::IsProcessing() {
	return m_bProcessing;
}
iAmdEdt_MousePointHandler* CAmdEdt_PolylineAnnotTool::GetMousePointHandler()
{
	
	return NULL;
}
int CAmdEdt_PolylineAnnotTool::DoCopy() {
	return FALSE;
}
int CAmdEdt_PolylineAnnotTool::DoCut() {
	return FALSE;
}
int CAmdEdt_PolylineAnnotTool::DoReplace() {
	return FALSE;
}
int CAmdEdt_PolylineAnnotTool::DoDelete() {
	return FALSE;
}
int CAmdEdt_PolylineAnnotTool::DoPaste() {
	return FALSE;
}

void CAmdEdt_PolylineAnnotTool::OnDocActive(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_PolylineAnnotTool::OnDocDeActive(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_PolylineAnnotTool::OnDocWillOpen(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_PolylineAnnotTool::OnDocDidOpen(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_PolylineAnnotTool::OnDocWillClose(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_PolylineAnnotTool::OnDocDidClose(iAmdEdt_Document* pDoc) {
	
	m_pCreatingAnnot = NULL;
	m_pCurPageView = NULL;
	m_bLbtnDown = FALSE;
	m_bProcessing = FALSE;
	m_lsPoints.RemoveAll();
}
void CAmdEdt_PolylineAnnotTool::OnDocWillSave(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_PolylineAnnotTool::OnDocDidSave(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_PolylineAnnotTool::OnDocWillPrint(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_PolylineAnnotTool::OnDocDidPrint(iAmdEdt_Document* pDoc) {
}