#include "pch.h"
#include "module_annots.h"
#include "tool_ink.h"
#include "annot_undo.h"
#include "../resource.h"
#include "../Amd_Language.h"
#include "../floatwnd/annot_panes.h"

CAmdEdt_InkAnnotTool::CAmdEdt_InkAnnotTool()
{
	m_bProcessing = FALSE;
	m_bLbtnDown = FALSE;
	m_pCurPageView = NULL;
	m_pApp = NULL;
	m_bPersistant = FALSE;
	m_pColorPane = NULL;
}
CAmdEdt_InkAnnotTool::~CAmdEdt_InkAnnotTool()
{

}

void CAmdEdt_InkAnnotTool::Init(iAmdEdt_App* pApp) {
	m_pApp = pApp;

}
void CAmdEdt_InkAnnotTool::Destroy() {
	if (m_pColorPane) {
		m_pColorPane->DestroyWindow();
		delete m_pColorPane;
		m_pColorPane = NULL;
	}
}
const char* CAmdEdt_InkAnnotTool::GetName() {
	return TNAME_INK;
}


void CAmdEdt_InkAnnotTool::OnActivate(int bPersistent) {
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
		m_pColorPane->SetAnnotType(ANNOT_TYPE_INK);
		m_pColorPane->Create(IDD_ANNOT_PENCIL_PANE, NULL);

		UINT uID = ID_MBTN_ANNOT_PENCIL;
		m_pColorPane->SetBtnCmdID(uID);
		m_pApp->RegisterPopbarToMainBtn(uID, m_pColorPane);

		
	}
	
	m_pApp->RegisterPopbarToMainBtn(ID_MBTN_ANNOT_DRAW, m_pColorPane);
}
void CAmdEdt_InkAnnotTool::OnDeactivate(iAmdEdt_Tool* pWillActiveTool) {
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


int CAmdEdt_InkAnnotTool::OnLButtonDown(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) {

	iAmdEdt_Document* pAmdDoc = pPageView->GetDocument();
	if (NULL == pAmdDoc) {
		return 0;
	}
	
	

	m_bProcessing = TRUE;
	m_bLbtnDown = TRUE;
	m_pCurPageView = pPageView;
	m_pStartPoint = point;
	return TRUE;
}
int CAmdEdt_InkAnnotTool::OnLButtonUp(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) {
	int dx = abs(point.x - m_pStartPoint.x);
	int dy = abs(point.y - m_pStartPoint.y);
	if (NULL == m_pCurPageView || !m_bLbtnDown
		|| (dx < 4 && dy < 4)) {
		m_pStartPoint = CPoint(-1, -1);
		m_bLbtnDown = FALSE;
		m_bProcessing = FALSE;
		return FALSE;
	}

	CPoint pt = point;
	if (m_pCurPageView && m_pCurPageView == pPageView) {
		m_lsPoints.Add(pt);
	}

	
	
	CRect rcAnnot;
	int nPoints = m_lsPoints.GetCount();
	PDSDK_FloatPoint** pSDKPoints = (PDSDK_FloatPoint**)malloc(sizeof(PDSDK_FloatPoint*)*nPoints);
	for (int i = 0; i < nPoints; i++) {
		CPoint ptn = m_lsPoints[i];
		PDSDK_FloatPoint* pSDKPoint = new PDSDK_FloatPoint;
		pPageView->ViewToPDF(ptn, *pSDKPoint);
		pSDKPoints[i] = pSDKPoint;

		if (rcAnnot.left > ptn.x) {
			rcAnnot.left = ptn.x;
		}
		if (rcAnnot.right < ptn.x) {
			rcAnnot.right = ptn.x;
		}
		if (rcAnnot.top > ptn.y) {
			rcAnnot.top = ptn.y;
		}
		if (rcAnnot.bottom < ptn.y) {
			rcAnnot.bottom = ptn.y;
		}
	}

	CStringA csDate = Annot_GenerateDateString();
	
	IPDF_AnnotList* pList = m_pCurPageView->GetPDPage()->LoadAnnotList();
	IPDF_Annot* pAnnot = NULL;
	if (pList) {
		pAnnot = pList->AddAnnot(ANNOT_TYPE_INK);
		if (pAnnot) {
			pAnnot->SetFlags(ANNOT_FLAG_PRINT); 
			CAmdEdt_AnnotSetting* pSetting = CAmdEdt_AnnotsModule::GetSettingMgr()->GetSetting(ANNOT_TYPE_INK);
			unsigned int cur_clr = m_pApp->GetAnnotCurrentColor(ANNOT_TYPE_INK);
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


			pAnnot->SetPoints(pSDKPoints, nPoints);
			pPageView->GetContainView()->SetDemoAnnot(pPageView, pAnnot, TRUE);
			pPageView->GetContainView()->OnAddAnnot(pPageView, pAnnot);
			
		}
		
		IPDF_Annot* pPopup = Annot_CreatPopup(pAnnot, m_pCurPageView);
		int index = -1;
		iAmdEdt_PageView* pCurView = pPageView->GetDocument()->GetCurPageView(&index);
		if (pCurView == m_pCurPageView) {
			IPDF_Page* pPage = pCurView->GetPDPage();
			if (pPage) {
				void* page_handler = pPage->GetHandler();
				CAmdEdt_AnnotUndo_Create* pUndoItem = new CAmdEdt_AnnotUndo_Create(pPageView->GetDocument(), index,
					page_handler, pAnnot->GetAnnotHandler(), pPopup->GetAnnotHandler());

				pPageView->GetDocument()->GetUndo()->AddItem(pUndoItem);
			}

		}
		
		m_pCurPageView->GetContainView()->InvalidateView();
	}
	for (int i = 0; i < nPoints; i++) {
		PDSDK_FloatPoint* pSDKPoint = pSDKPoints[i];
		if (pSDKPoint) {
			free(pSDKPoint);
		}
	}
	free(pSDKPoints);
	pPageView->GetDocument()->SetChanged(TRUE);
	DWORD dwFlag = pPageView->GetModifyFlags();
	pPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_ANNOTS);
	
	m_lsPoints.RemoveAll();
	m_pStartPoint = CPoint(-1, -1);
	m_bLbtnDown = FALSE;
	m_bProcessing = FALSE;

	





	
	if (pAnnot) {
		pPageView->GetDocument()->ClearSelection();

	
	
	
	}
	

	return TRUE;
}
int CAmdEdt_InkAnnotTool::OnLButtonDblClk(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) {
	if (m_pColorPane) {
		m_pColorPane->ShowWindow(SW_HIDE);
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
int CAmdEdt_InkAnnotTool::OnMouseMove(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) {
	
	HCURSOR hCursor = ::LoadCursor(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDC_CURSOR_PENCIL));
	::SetCursor(hCursor);
	::DestroyCursor(hCursor);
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
		int dx = abs(point.x - m_pStartPoint.x);
		int dy = abs(point.y - m_pStartPoint.y);
		if (dx < 4 && dy < 4) {
			
			return TRUE;
		}
		
		COLORREF color = RGB(255, 0, 0);
		iAmdEdt_PageContainView* pContainView = pPageView->GetContainView();
		if (pContainView) {
			float scale = pContainView->GetZoomFactor();
			CDC* pDC = pContainView->GetViewDC();
			pDC->SetROP2(R2_COPYPEN);
			CAmdEdt_AnnotSetting* pSetting = CAmdEdt_AnnotsModule::GetSettingMgr()->GetSetting(ANNOT_TYPE_INK);
			color = pSetting->m_clrBorder;
			CPen pen;
			pen.CreatePen(PS_SOLID, (int)(pSetting->m_nBorderWidth * (scale * sqrt(2.0))), color);
			CPen* pOldPen = pDC->SelectObject(&pen);
			CBrush br;
			br.CreateSolidBrush(color);
			CBrush* pOldBr = pDC->SelectObject(&br);


			int nCount = m_lsPoints.GetSize();
			if (nCount > 0) {
				CPoint *pts = new CPoint[nCount];
				for (int i = 0; i < nCount; i++)
				{
					pts[i].x = (LONG)m_lsPoints.GetAt(i).x;
					pts[i].y = (LONG)m_lsPoints.GetAt(i).y;
				}
				pDC->Polyline(pts, nCount);


				delete[]pts;
			}
			

			pDC->SelectObject(pOldBr);
			pDC->SelectObject(pOldPen);
			pen.DeleteObject();
			pContainView->ReleaseViewDC(pDC);
		}
		
		m_lsPoints.Add(pt);
	}
	
	return TRUE;
}
int CAmdEdt_InkAnnotTool::OnRButtonDown(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) {
	return FALSE;
}
int CAmdEdt_InkAnnotTool::OnRButtonUp(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) {
	return FALSE;
}
int CAmdEdt_InkAnnotTool::OnRButtonDblClk(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) {
	return FALSE;
}
int CAmdEdt_InkAnnotTool::OnMouseWheel(iAmdEdt_PageView* pPageView, UINT nFlags, short zDelta, const CPoint& point) {
	return FALSE;
}

int CAmdEdt_InkAnnotTool::OnDraw(iAmdEdt_PageView* pPageView, HDC hDC) {
	return FALSE;
}

int CAmdEdt_InkAnnotTool::OnKeyDown(UINT nKeyCode, UINT nFlags) {
	return FALSE;
}
int CAmdEdt_InkAnnotTool::OnKeyUp(UINT nKeyCode, UINT nFlags) {
	return FALSE;
}
int CAmdEdt_InkAnnotTool::OnChar(UINT nKeyCode, UINT nFlags) {
	return FALSE;
}

int CAmdEdt_InkAnnotTool::IsProcessing() {
	return m_bProcessing;
}
iAmdEdt_MousePointHandler* CAmdEdt_InkAnnotTool::GetMousePointHandler()
{

	return NULL;
}
int CAmdEdt_InkAnnotTool::DoCopy() {
	return FALSE;
}
int CAmdEdt_InkAnnotTool::DoCut() {
	return FALSE;
}
int CAmdEdt_InkAnnotTool::DoReplace() {
	return FALSE;
}
int CAmdEdt_InkAnnotTool::DoDelete() {
	return FALSE;
}
int CAmdEdt_InkAnnotTool::DoPaste() {
	return FALSE;
}

void CAmdEdt_InkAnnotTool::OnDocActive(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_InkAnnotTool::OnDocDeActive(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_InkAnnotTool::OnDocWillOpen(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_InkAnnotTool::OnDocDidOpen(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_InkAnnotTool::OnDocWillClose(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_InkAnnotTool::OnDocDidClose(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_InkAnnotTool::OnDocWillSave(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_InkAnnotTool::OnDocDidSave(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_InkAnnotTool::OnDocWillPrint(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_InkAnnotTool::OnDocDidPrint(iAmdEdt_Document* pDoc) {
}