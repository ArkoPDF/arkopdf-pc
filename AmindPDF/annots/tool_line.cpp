#include "pch.h"
#include "tool_line.h"
#include "../internalSDK/iAmdEdt_Names.h"
#include "../resource.h"
#include "module_annots.h"
#include "annot_undo.h"
#include "../Amd_Language.h"
#include "../floatwnd/annot_panes.h"
#include "../floatwnd/floatingpane_place.h"

CAmdEdt_LineAnnotTool::CAmdEdt_LineAnnotTool()
{
	m_bProcessing = FALSE;
	m_bLbtnDown = FALSE;
	m_pCurPageView = NULL;
	m_pApp = NULL;
	m_bPersistant = TRUE;
	m_pCreatingAnnot = NULL;
	m_pColorPane = NULL;
	m_pAnnotContextPane = NULL;
	m_nMeasureType = 0;
	m_nMeasureStage = 0;
	m_bMeasureDown = FALSE;
}
CAmdEdt_LineAnnotTool::~CAmdEdt_LineAnnotTool()
{

}

void CAmdEdt_LineAnnotTool::Init(iAmdEdt_App* pApp) {
	m_pApp = pApp;
	
	if (m_pApp) {
		m_pApp->RegisterDocumentEvent(this);
	}
	
}
void CAmdEdt_LineAnnotTool::Destroy() {
	if (m_pColorPane) {
		m_pColorPane->DestroyWindow();
		delete m_pColorPane;
		m_pColorPane = NULL;
	}
	CloseContextPane();
}
const char* CAmdEdt_LineAnnotTool::GetName() {
	return TNAME_LINE;
}
UINT CAmdEdt_LineAnnotTool::GetToolBtnID() {
	return ID_MBTN_ANNOT_LINE;
}
UINT CAmdEdt_LineAnnotTool::GetGroupBtnID() {
	return ID_MBTN_ANNOT_DRAW;
}


void CAmdEdt_LineAnnotTool::OnActivate(int bPersistent) {
	m_bPersistant = TRUE;
	m_nMeasureStage = 0;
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
		m_pColorPane->SetAnnotType(ANNOT_TYPE_LINE);
		m_pColorPane->Create(IDD_ANNOT_PENCIL_PANE, NULL);
		
		UINT uID = GetToolBtnID();
		m_pColorPane->SetBtnCmdID(uID);
		m_pApp->RegisterPopbarToMainBtn(uID, m_pColorPane);

		
	}
	
	m_pApp->RegisterPopbarToMainBtn(GetGroupBtnID(), m_pColorPane);
}
void CAmdEdt_LineAnnotTool::OnDeactivate(iAmdEdt_Tool* pWillActiveTool) {
	m_bLbtnDown = FALSE;
	m_nMeasureStage = 0;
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


int CAmdEdt_LineAnnotTool::OnLButtonDown(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) {
	iAmdEdt_Document* pAmdDoc = pPageView->GetDocument();
	if (NULL == pAmdDoc) {
		return 0;
	}
	if (m_nMeasureType == 1) {
		











		m_bProcessing = TRUE;
		m_pCurPageView = pPageView;
		m_bMeasureDown = TRUE;
		if (m_nMeasureStage == 0) {
			m_ptStartPoint = point;
			m_ptEndPoint = point;
		}
		if (m_pAnnotContextPane) {
			m_pAnnotContextPane->ShowWindow(SW_HIDE);
		}
		return TRUE;
	}

	m_bProcessing = TRUE;
	m_bLbtnDown = TRUE;
	m_pCurPageView = pPageView;
	m_ptStartPoint = point;

	
	if (m_pAnnotContextPane) {
		m_pAnnotContextPane->ShowWindow(SW_HIDE);
	}


	return TRUE;
}
int CAmdEdt_LineAnnotTool::OnLButtonUp(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) {
	if (m_nMeasureType == 1) {
		return OnMeasureLButtonUp(pPageView, point);
	}
	int dx = abs(point.x - m_ptStartPoint.x);
	int dy = abs(point.y - m_ptStartPoint.y);
	if (NULL == m_pCurPageView || !m_bLbtnDown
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
					&& pSelObj->GetSubType() == ANNOT_TYPE_LINE) {
					IPDF_Annot* pAnnot = (IPDF_Annot*)pSelObj->GetPrivate();
					if (pAnnot) {
						PDSDK_FloatPoint pt;
						pPageView->ViewToPDF(point, pt);
						if (pAnnot->IsPointInAnnot(pt.x, pt.y)) {
							ShowAnnotContextPane(pAnnot, pPageView, point);
						}
					}
				}
			}
		}
		return FALSE;
	}
	if (pPageView != m_pCurPageView) {
		return FALSE;
	}
	return FinishCurAnnot(pPageView);
}






BOOL CAmdEdt_LineAnnotTool::FinishCurAnnot(iAmdEdt_PageView* pPageView)
{
	if (NULL == pPageView || NULL == m_pCurPageView) {
		return FALSE;
	}
	
	PDSDK_FloatPoint ptStart;
	PDSDK_FloatPoint ptEnd;
	m_pCurPageView->ViewToPDF(m_ptStartPoint, ptStart);
	m_pCurPageView->ViewToPDF(m_ptEndPoint, ptEnd);
	PDSDK_FloatPoint* pPoints[2];
	pPoints[0] = &ptStart; pPoints[1] = &ptEnd;
	if (m_pCreatingAnnot) {
		m_pCreatingAnnot->SetPoints(pPoints, 2);
		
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
		pPageView->GetDocument()->SetChanged(TRUE);
		DWORD dwFlag = pPageView->GetModifyFlags();
		pPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_ANNOTS);
	}

	m_pCurPageView->GetContainView()->InvalidateView();



	pPageView->GetContainView()->OnAddAnnot(pPageView, m_pCreatingAnnot);
	pPageView->GetDocument()->ClearSelection();

	CAmdEdt_AnnotHandlerParam param(m_pCreatingAnnot, pPageView);
	param.SetSelType("Annot_Line");

	m_ptStartPoint = CPoint(-1, -1);
	m_bLbtnDown = FALSE;
	m_bProcessing = FALSE;
	m_pCreatingAnnot = NULL;
	if (!m_bPersistant) {
		m_pApp->SetCurTool(TNAME_HAND, TRUE);
	}
	
	if (param.GetPrivate()) {
		pPageView->GetDocument()->AddSelection(&param);
	}

	
	return TRUE;
}









int CAmdEdt_LineAnnotTool::OnMeasureLButtonUp(iAmdEdt_PageView* pPageView, const CPoint& point)
{
	if (NULL == pPageView || pPageView != m_pCurPageView) {
		return FALSE;
	}
	m_bMeasureDown = FALSE;
	if (m_nMeasureStage == 0) {
		int dx = abs(point.x - m_ptStartPoint.x);
		int dy = abs(point.y - m_ptStartPoint.y);
		if (dx >= 4 || dy >= 4) {
			
			m_ptEndPoint = point;
			if (NULL == m_pCreatingAnnot) {
				CreateCurAnnot();
			}
			else {
				PDSDK_FloatPoint ptStart, ptEnd;
				m_pCurPageView->ViewToPDF(m_ptStartPoint, ptStart);
				m_pCurPageView->ViewToPDF(m_ptEndPoint, ptEnd);
				PDSDK_FloatPoint* pPoints[2] = { &ptStart, &ptEnd };
				m_pCreatingAnnot->SetPoints(pPoints, 2);
			}
			if (m_pCreatingAnnot) {
				m_pCreatingAnnot->SetLeaderLine(-36.0f, 5.0f);
			}
			m_nMeasureStage = 2;
			m_pCurPageView->GetContainView()->InvalidateView();
			return TRUE;
		}
		m_ptStartPoint = point;
		m_ptEndPoint = point;
		m_nMeasureStage = 1;
		return TRUE;
	}
	if (m_nMeasureStage == 1) {
		int dx = abs(point.x - m_ptStartPoint.x);
		int dy = abs(point.y - m_ptStartPoint.y);
		if (dx < 4 && dy < 4) {
			return TRUE;	
		}
		m_ptEndPoint = point;
		if (NULL == m_pCreatingAnnot) {
			CreateCurAnnot();
		}
		else {
			PDSDK_FloatPoint ptStart, ptEnd;
			m_pCurPageView->ViewToPDF(m_ptStartPoint, ptStart);
			m_pCurPageView->ViewToPDF(m_ptEndPoint, ptEnd);
			PDSDK_FloatPoint* pPoints[2] = { &ptStart, &ptEnd };
			m_pCreatingAnnot->SetPoints(pPoints, 2);
		}
		
		if (m_pCreatingAnnot) {
			m_pCreatingAnnot->SetLeaderLine(-36.0f, 5.0f);
		}
		m_nMeasureStage = 2;
		m_pCurPageView->GetContainView()->InvalidateView();
		return TRUE;
	}
	if (m_nMeasureStage == 2) {
		UpdateMeasureLeader(point);
		BOOL bOk = FinishCurAnnot(pPageView);
		m_nMeasureStage = 0;
		return bOk;
	}
	return FALSE;
}








void CAmdEdt_LineAnnotTool::UpdateMeasureLeader(const CPoint& pt)
{
	if (NULL == m_pCreatingAnnot || NULL == m_pCurPageView) {
		return;
	}
	PDSDK_FloatPoint pa, pb, pc;
	m_pCurPageView->ViewToPDF(m_ptStartPoint, pa);
	m_pCurPageView->ViewToPDF(m_ptEndPoint, pb);
	m_pCurPageView->ViewToPDF(pt, pc);
	float dx = pb.x - pa.x;
	float dy = pb.y - pa.y;
	float len = sqrtf(dx * dx + dy * dy);
	if (len < 1.0f) {
		return;
	}
	float ux = dx / len, uy = dy / len;
	float nx = uy, ny = -ux;	
	float dist = (pc.x - pa.x) * nx + (pc.y - pa.y) * ny;
	float ll = -dist;
	if (ll < 0.0f) {
		if (ll > -18.0f) ll = -18.0f;
		if (ll < -200.0f) ll = -200.0f;
	}
	else {
		if (ll < 18.0f) ll = 18.0f;
		if (ll > 200.0f) ll = 200.0f;
	}
	m_pCreatingAnnot->SetLeaderLine(ll, 5.0f);
}
int CAmdEdt_LineAnnotTool::OnLButtonDblClk(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) {
	if (m_pAnnotContextPane) {
		m_pAnnotContextPane->ShowWindow(SW_HIDE);
	}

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

BOOL CAmdEdt_LineAnnotTool::CreateCurAnnot()
{
	if (NULL == m_pCurPageView) {
		return FALSE;
	}
	
	IPDF_Matrix* pMt = PDSDK_NewMatrix();
	m_pCurPageView->GetCTM(pMt);
	IPDF_Matrix* pRevers = PDSDK_NewMatrix();
	pRevers->SetReverse(pMt);

	CRect rcAnnot;
	CStringA csDate = Annot_GenerateDateString();

	IPDF_AnnotList* pList = m_pCurPageView->GetPDPage()->LoadAnnotList();
	if (pList) {
		CAmdEdt_AnnotSetting* pSetting = CAmdEdt_AnnotsModule::GetSettingMgr()->GetSetting(ANNOT_TYPE_LINE);
		IPDF_Annot* pAnnot = pList->AddAnnot(ANNOT_TYPE_LINE);
		if (pAnnot) {
			m_pCreatingAnnot = pAnnot;
			
			if (m_nMeasureType) {
				pAnnot->SetMeasureType(m_nMeasureType);
			}
			pAnnot->SetFlags(ANNOT_FLAG_PRINT);
			unsigned int cur_clr = m_pApp->GetAnnotCurrentColor(ANNOT_TYPE_LINE);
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

			PDSDK_FloatPoint ptStart;
			PDSDK_FloatPoint ptEnd;
			m_pCurPageView->ViewToPDF(m_ptStartPoint, ptStart);
			m_pCurPageView->ViewToPDF(m_ptEndPoint, ptEnd);
			PDSDK_FloatPoint* pPoints[2];
			pPoints[0] = &ptStart; pPoints[1] = &ptEnd;
			pAnnot->SetPoints(pPoints, 2);
		
		}
		

	
	}
	pMt->Release();
	pRevers->Release();
	return TRUE;
}
int CAmdEdt_LineAnnotTool::OnMouseMove(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) {
	HCURSOR hCursor = ::LoadCursor(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDC_CURSOR_CROSS));
	::SetCursor(hCursor);
	::DestroyCursor(hCursor);

	if (m_nMeasureType == 1) {
		
		
		if (NULL == pPageView || pPageView != m_pCurPageView) {
			return FALSE;
		}
		
		if (m_nMeasureStage == 1 || (m_nMeasureStage == 0 && m_bMeasureDown)) {
			CRect rcVisible;
			pPageView->GetVisibleRect(rcVisible);
			CPoint pt = point;
			if (pt.x < rcVisible.TopLeft().x) pt.x = rcVisible.TopLeft().x;
			if (pt.x > rcVisible.BottomRight().x) pt.x = rcVisible.BottomRight().x;
			if (pt.y > rcVisible.BottomRight().y) pt.y = rcVisible.BottomRight().y;
			if (pt.y < rcVisible.TopLeft().y) pt.y = rcVisible.TopLeft().y;
			m_ptEndPoint = pt;
			if (NULL == m_pCreatingAnnot) {
				CreateCurAnnot();
			}
			else {
				PDSDK_FloatPoint ptStart, ptEnd;
				m_pCurPageView->ViewToPDF(m_ptStartPoint, ptStart);
				m_pCurPageView->ViewToPDF(m_ptEndPoint, ptEnd);
				PDSDK_FloatPoint* pPoints[2] = { &ptStart, &ptEnd };
				m_pCreatingAnnot->SetPoints(pPoints, 2);
			}
			m_pCurPageView->GetContainView()->InvalidateView();
		}
		else if (m_nMeasureStage == 2) {
			UpdateMeasureLeader(point);
			m_pCurPageView->GetContainView()->InvalidateView();
		}
		return TRUE;
	}

	if (!m_pCurPageView || m_pCurPageView != pPageView) {
		return FALSE;
	}

	if (m_bLbtnDown) {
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

		m_ptEndPoint = point;
		if ((nFlags & MK_SHIFT) == MK_SHIFT){
			PDSDK_FloatPoint pointA; pointA.x = pointA.y = 0.f;
			PDSDK_FloatPoint pointB; pointB.x = pointB.y = 0.f;
			pointA.x = float(point.x - m_ptStartPoint.x);
			pointA.y = float(point.y - m_ptStartPoint.y);
			float len = sqrt(pointA.x*pointA.x + pointA.y*pointA.y);
			if (len > 1.f){
				
				double angle = CAmdEdt_MathUtil::SlopeAngle(pointA);
				if (pointA.y < 0.0f) angle *= -1.0f;
				float iNum = (float)floor(angle * 4.0f / ANNOT_PI + 0.5f);
				angle = iNum * ANNOT_PI / 4.0f;
				pointB.x = (float)cos(angle);
				pointB.y = (float)sin(angle);
				pointB.x *= (float)CAmdEdt_MathUtil::Length(pointA);
				pointB.y *= (float)CAmdEdt_MathUtil::Length(pointA);
				m_ptEndPoint.x = (long)pointB.x + m_ptStartPoint.x;
				m_ptEndPoint.y = (long)pointB.y + m_ptStartPoint.y;

				
			}
		}

		
		if (NULL == m_pCreatingAnnot) {
			CreateCurAnnot();
		}
		else {
			
			IPDF_Matrix* pMt = PDSDK_NewMatrix();
			m_pCurPageView->GetCTM(pMt);
			IPDF_Matrix* pRevers = PDSDK_NewMatrix();
			pRevers->SetReverse(pMt);

			
			PDSDK_FloatPoint ptStart;
			PDSDK_FloatPoint ptEnd;
			m_pCurPageView->ViewToPDF(m_ptStartPoint, ptStart);
			m_pCurPageView->ViewToPDF(m_ptEndPoint, ptEnd);
			PDSDK_FloatPoint* pPoints[2];
			pPoints[0] = &ptStart; pPoints[1] = &ptEnd;
			m_pCreatingAnnot->SetPoints(pPoints, 2);

			pMt->Release();
			pRevers->Release();
		}
		m_pCurPageView->GetContainView()->InvalidateView();

	}
	

	return TRUE;
}
int CAmdEdt_LineAnnotTool::OnRButtonDown(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) {
	
	return FALSE;
}
int CAmdEdt_LineAnnotTool::OnRButtonUp(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) {
	return FALSE;
}
int CAmdEdt_LineAnnotTool::OnRButtonDblClk(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) {
	return FALSE;
}
int CAmdEdt_LineAnnotTool::OnMouseWheel(iAmdEdt_PageView* pPageView, UINT nFlags, short zDelta, const CPoint& point) {
	if (m_pAnnotContextPane) {
		m_pAnnotContextPane->ShowWindow(SW_HIDE);
	}
	return FALSE;
}

int CAmdEdt_LineAnnotTool::OnDraw(iAmdEdt_PageView* pPageView, HDC hDC) {
	








	if (m_nMeasureType != 1 || NULL == pPageView || NULL == hDC) {
		return FALSE;
	}
	if (NULL == m_pCurPageView || m_pCurPageView != pPageView) {
		return FALSE;
	}
	BOOL bCreating = m_bMeasureDown || m_nMeasureStage >= 1;
	if (!bCreating) {
		return FALSE;
	}
	CPoint ptA = m_ptStartPoint;
	CPoint ptB = m_ptEndPoint;
	BOOL bA = (ptA.x >= 0 && ptA.y >= 0);
	BOOL bB = (ptB.x >= 0 && ptB.y >= 0) && bCreating;

	Gdiplus::Graphics graphics(hDC);
	graphics.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
	if (bA && bB && (ptA.x != ptB.x || ptA.y != ptB.y)) {
		Gdiplus::Pen pen(Gdiplus::Color(220, 210, 40, 40), 1.0f);
		pen.SetDashStyle(Gdiplus::DashStyleDash);
		graphics.DrawLine(&pen, ptA.x, ptA.y, ptB.x, ptB.y);
	}
	Gdiplus::SolidBrush br(Gdiplus::Color(255, 210, 40, 40));
	if (bA) graphics.FillEllipse(&br, ptA.x - 3, ptA.y - 3, 6, 6);
	if (bB) graphics.FillEllipse(&br, ptB.x - 3, ptB.y - 3, 6, 6);
	return TRUE;
}

int CAmdEdt_LineAnnotTool::OnKeyDown(UINT nKeyCode, UINT nFlags) {
	return FALSE;
}
int CAmdEdt_LineAnnotTool::OnKeyUp(UINT nKeyCode, UINT nFlags) {
	return FALSE;
}
int CAmdEdt_LineAnnotTool::OnChar(UINT nKeyCode, UINT nFlags) {
	return FALSE;
}

int CAmdEdt_LineAnnotTool::IsProcessing() {
	return m_bProcessing;
}
iAmdEdt_MousePointHandler* CAmdEdt_LineAnnotTool::GetMousePointHandler()
{
	
	return NULL;
}
int CAmdEdt_LineAnnotTool::DoCopy() {
	return FALSE;
}
int CAmdEdt_LineAnnotTool::DoCut() {
	return FALSE;
}
int CAmdEdt_LineAnnotTool::DoReplace() {
	return FALSE;
}
int CAmdEdt_LineAnnotTool::DoDelete() {
	return FALSE;
}
int CAmdEdt_LineAnnotTool::DoPaste() {
	return FALSE;
}

void CAmdEdt_LineAnnotTool::OnDocActive(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_LineAnnotTool::OnDocDeActive(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_LineAnnotTool::OnDocWillOpen(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_LineAnnotTool::OnDocDidOpen(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_LineAnnotTool::OnDocWillClose(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_LineAnnotTool::OnDocDidClose(iAmdEdt_Document* pDoc) {
	
	
	
	m_pCreatingAnnot = NULL;
	m_pCurPageView = NULL;
	m_bLbtnDown = FALSE;
	m_bProcessing = FALSE;
	m_nMeasureStage = 0;
	m_bMeasureDown = FALSE;
	m_ptStartPoint = CPoint(-1, -1);
	m_ptEndPoint = CPoint(-1, -1);
	CloseContextPane();
}
void CAmdEdt_LineAnnotTool::OnDocWillSave(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_LineAnnotTool::OnDocDidSave(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_LineAnnotTool::OnDocWillPrint(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_LineAnnotTool::OnDocDidPrint(iAmdEdt_Document* pDoc) {
}

void CAmdEdt_LineAnnotTool::ShowAnnotContextPane(IPDF_Annot* pAnnot, iAmdEdt_PageView* pPageView, const CPoint& point)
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
void CAmdEdt_LineAnnotTool::CloseContextPane()
{
	if (m_pAnnotContextPane) {
		m_pAnnotContextPane->DestroyWindow();
		delete m_pAnnotContextPane;
		m_pAnnotContextPane = NULL;
	}
}