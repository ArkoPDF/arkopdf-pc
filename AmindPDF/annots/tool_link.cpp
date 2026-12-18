#include "pch.h"
#include "tool_link.h"

#include "../internalSDK/iAmdEdt_Names.h"
#include "../resource.h"
#include "module_annots.h"
#include "annot_undo.h"
#include "../Amd_Language.h"
#include "dlg_linksetting.h"
#include "../navviews/catalogview.h"


CAmdEdt_LinkAnnotTool::CAmdEdt_LinkAnnotTool()
{
	m_bProcessing = FALSE;
	m_bLbtnDown = FALSE;
	m_pCurPageView = NULL;
	m_pApp = NULL;
	m_bPersistant = FALSE;
	m_pCreatingAnnot = NULL;
	m_pDestDlg = NULL;
}
CAmdEdt_LinkAnnotTool::~CAmdEdt_LinkAnnotTool()
{

}

void CAmdEdt_LinkAnnotTool::Init(iAmdEdt_App* pApp) {
	m_pApp = pApp;
	
}
void CAmdEdt_LinkAnnotTool::Destroy() {
	if (m_pDestDlg) {
		m_pDestDlg->DestroyWindow();
		delete m_pDestDlg;
		m_pDestDlg = NULL;
	}
}
const char* CAmdEdt_LinkAnnotTool::GetName() {
	return TNAME_RECTANGLELINK;
}


void CAmdEdt_LinkAnnotTool::OnActivate(int bPersistent) {
	
	iAmdEdt_PageView* pPageView = m_pApp->GetCurDoc()->GetCurPageView();
	int nSel = m_pApp->GetCurDoc()->GetSelectionCount();
	m_pApp->GetCurDoc()->ClearSelection();
	if (nSel) {
		if (pPageView) {
			pPageView->GetContainView()->InvalidateView();
		}
	}
	




}
void CAmdEdt_LinkAnnotTool::OnDeactivate(iAmdEdt_Tool* pWillActiveTool) {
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


int CAmdEdt_LinkAnnotTool::OnLButtonDown(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) {
	iAmdEdt_Document* pAmdDoc = pPageView->GetDocument();
	if (NULL == pAmdDoc) {
		return 0;
	}
	m_bProcessing = TRUE;
	m_bLbtnDown = TRUE;
	m_pCurPageView = pPageView;
	m_ptStartPoint = point;

	HCURSOR hCursor = ::LoadCursor(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDC_CURSOR_CROSS));
	::SetCursor(hCursor);
	::DestroyCursor(hCursor);

	

	return TRUE;
}
int CAmdEdt_LinkAnnotTool::OnLButtonUp(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) {
	int dx = abs(point.x - m_ptStartPoint.x);
	int dy = abs(point.y - m_ptStartPoint.y);
	if (NULL == m_pCurPageView || !m_bLbtnDown
		|| (dx < 4 && dy < 4)) {
		m_ptStartPoint = CPoint(-1, -1);
		m_bLbtnDown = FALSE;
		m_bProcessing = FALSE;
		m_pCreatingAnnot = NULL;
		return FALSE;
	}
	if (pPageView != m_pCurPageView) {
		return FALSE;
	}
	HCURSOR hCursor = ::LoadCursor(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDC_CURSOR_CROSS));
	::SetCursor(hCursor);
	::DestroyCursor(hCursor);
	


	
	CAmdEdt_LinkSettingDlg dlg;
	int nRet = dlg.DoModal();
	if (IDOK != nRet) {
		m_rcDraw.SetRectEmpty();
		m_ptStartPoint = CPoint(-1, -1);
		m_bLbtnDown = FALSE;
		m_bProcessing = FALSE;
		m_pCreatingAnnot = NULL;

		m_pCurPageView->GetContainView()->InvalidateView();
		return FALSE;
	}
	int nActType = dlg.m_nActType;
	CreateCurAnnot();
	if (m_pCreatingAnnot) {
		
		if (dlg.m_bVisibleRect) {
			m_pCreatingAnnot->SetBorderWidth(dlg.m_nThickness);
			m_pCreatingAnnot->SetBorderStyle(dlg.m_nBorderType);
			m_pCreatingAnnot->SetColor(dlg.m_clrBorder);
			m_pCreatingAnnot->SetOpacity(1.f);
		}
		m_pCreatingAnnot->SetHighlightStyle(dlg.m_nHiglihtType);
		if (dlg.m_bTransparent) {
			m_pCreatingAnnot->SetOpacity(1.f);
		}
		m_pCreatingAnnot->GenerateAppearance();
		
		switch (nActType) {
		case ACT_TYPE_GOTOPAGEVIEW:
		{
			if (m_pDestDlg) {
				m_pDestDlg->DestroyWindow();
				delete m_pDestDlg;
				m_pDestDlg = NULL;
			}
			m_pDestDlg = new CAmdEdt_SetDestDlg(pPageView->GetContainView()->GetWnd());
			
			m_pDestDlg->m_pDestCtrl = NULL;
			m_pDestDlg->m_pAnnot = m_pCreatingAnnot;
			m_pDestDlg->m_pCmdTargetWnd = pPageView->GetContainView()->GetWnd();
			m_pDestDlg->m_pPageView = pPageView;
			m_pDestDlg->Create(CAmdEdt_SetDestDlg::IDD, pPageView->GetContainView()->GetWnd());
			m_pDestDlg->ShowWindow(SW_SHOW);
			m_pDestDlg->CenterWindow();
		}
		
			break;
		case ACT_TYPE_URL:
			m_pCreatingAnnot->SetURI(dlg.m_csURL);
			break;
		case ACT_TYPE_FILE:
			m_pCreatingAnnot->SetFilePath(dlg.m_csFile);
			break;
		default:
			break;
		}
		int index = -1;
		iAmdEdt_PageView* pCurView = pPageView->GetDocument()->GetCurPageView(&index);
		if (pCurView == m_pCurPageView) {
			IPDF_Page* pPage = pCurView->GetPDPage();
			if (pPage) {
				void* page_handler = pPage->GetHandler();
				CAmdEdt_AnnotUndo_Create* pUndoItem = new CAmdEdt_AnnotUndo_Create(pPageView->GetDocument(), index,
					page_handler, m_pCreatingAnnot->GetAnnotHandler(), NULL);

				pPageView->GetDocument()->GetUndo()->AddItem(pUndoItem);
				if (m_pDestDlg) {
					m_pDestDlg->m_pAnnotUndoItem = pUndoItem;
				}
			}

		}
		pPageView->GetDocument()->SetChanged(TRUE);
	
	}

	m_rcDraw.SetRectEmpty();
	m_pCurPageView->GetContainView()->InvalidateView();




	pPageView->GetDocument()->ClearSelection();




	m_ptStartPoint = CPoint(-1, -1);
	m_bLbtnDown = FALSE;
	m_bProcessing = FALSE;
	m_pCreatingAnnot = NULL;

		m_pApp->SetCurTool(TNAME_HAND, TRUE);

	




	return TRUE;
}
int CAmdEdt_LinkAnnotTool::OnLButtonDblClk(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) {
	
	return FALSE;
}

BOOL CAmdEdt_LinkAnnotTool::CreateCurAnnot()
{
	if (NULL == m_pCurPageView) {
		return FALSE;
	}
	





	CRect rcAnnot;
	CStringA csDate = Annot_GenerateDateString();

	IPDF_AnnotList* pList = m_pCurPageView->GetPDPage()->LoadAnnotList();
	if (pList) {
		CAmdEdt_AnnotSetting* pSetting = CAmdEdt_AnnotsModule::GetSettingMgr()->GetSetting(ANNOT_TYPE_LINK);
		IPDF_Annot* pAnnot = pList->AddAnnot(ANNOT_TYPE_LINK);
		if (pAnnot) {
			m_pCreatingAnnot = pAnnot;
			pAnnot->SetFlags(ANNOT_FLAG_PRINT);
		
		

		
		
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
			PDSDK_FloatRect rcAnnot(ptStart.x, ptEnd.y, ptEnd.x, ptStart.y);
			rcAnnot.Normalize();
			pAnnot->SetRect(&rcAnnot);
			
		}
	}


	return TRUE;
}
int CAmdEdt_LinkAnnotTool::OnMouseMove(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) {
	
	HCURSOR hCursor = ::LoadCursor(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDC_CURSOR_CROSS));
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
		if ((nFlags & MK_SHIFT) == MK_SHIFT) {
			PDSDK_FloatPoint pointA; pointA.x = pointA.y = 0.f;
			PDSDK_FloatPoint pointB; pointB.x = pointB.y = 0.f;
			pointA.x = float(point.x - m_ptStartPoint.x);
			pointA.y = float(point.y - m_ptStartPoint.y);
			float len = sqrt(pointA.x*pointA.x + pointA.y*pointA.y);
			if (len > 1.f) {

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
		CRect rcNew = CRect(m_ptStartPoint.x, m_ptStartPoint.y, m_ptEndPoint.x, m_ptEndPoint.y);
		if (m_rcDraw != rcNew)
		{
			CRect rcOld = m_rcDraw;
			m_rcDraw = rcNew;
			m_rcDraw.NormalizeRect();
			
		}

		m_pCurPageView->GetContainView()->InvalidateView();

	}

	return TRUE;
}
int CAmdEdt_LinkAnnotTool::OnRButtonDown(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) {
	return FALSE;
}
int CAmdEdt_LinkAnnotTool::OnRButtonUp(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) {
	return FALSE;
}
int CAmdEdt_LinkAnnotTool::OnRButtonDblClk(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) {
	return FALSE;
}
int CAmdEdt_LinkAnnotTool::OnMouseWheel(iAmdEdt_PageView* pPageView, UINT nFlags, short zDelta, const CPoint& point) {
	return FALSE;
}

int CAmdEdt_LinkAnnotTool::OnDraw(iAmdEdt_PageView* pPageView, HDC hDC) {
	if (!m_rcDraw.IsRectEmpty()) {
		CRect rcSel = m_rcDraw;
	
	
	
		PDSDK_PATHPOINT pts[5] = {
		{rcSel.left, rcSel.top, PDSDK_PT_MOVETO},
		{rcSel.right, rcSel.top, PDSDK_PT_LINETO},
		{rcSel.right, rcSel.bottom, PDSDK_PT_LINETO},
		{rcSel.left, rcSel.bottom, PDSDK_PT_LINETO},
		{rcSel.left, rcSel.top, PDSDK_PT_LINETO} };

		IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
		pWinDC->Attach(hDC);
		pWinDC->DrawPath(pts, 5, 2, COLOR_ARGB_MAKE(120, 0, 255, 255), COLOR_ARGB_MAKE(90, 0, 0, 255), PDSDK_FILL_ALTERNATE);

		pWinDC->Release();

	}
	return TRUE;
}

int CAmdEdt_LinkAnnotTool::OnKeyDown(UINT nKeyCode, UINT nFlags) {
	return FALSE;
}
int CAmdEdt_LinkAnnotTool::OnKeyUp(UINT nKeyCode, UINT nFlags) {
	return FALSE;
}
int CAmdEdt_LinkAnnotTool::OnChar(UINT nKeyCode, UINT nFlags) {
	return FALSE;
}

int CAmdEdt_LinkAnnotTool::IsProcessing() {
	return m_bProcessing;
}
iAmdEdt_MousePointHandler* CAmdEdt_LinkAnnotTool::GetMousePointHandler()
{
	
	return NULL;
}
int CAmdEdt_LinkAnnotTool::DoCopy() {
	return FALSE;
}
int CAmdEdt_LinkAnnotTool::DoCut() {
	return FALSE;
}
int CAmdEdt_LinkAnnotTool::DoReplace() {
	return FALSE;
}
int CAmdEdt_LinkAnnotTool::DoDelete() {
	return FALSE;
}
int CAmdEdt_LinkAnnotTool::DoPaste() {
	return FALSE;
}

void CAmdEdt_LinkAnnotTool::OnDocActive(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_LinkAnnotTool::OnDocDeActive(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_LinkAnnotTool::OnDocWillOpen(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_LinkAnnotTool::OnDocDidOpen(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_LinkAnnotTool::OnDocWillClose(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_LinkAnnotTool::OnDocDidClose(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_LinkAnnotTool::OnDocWillSave(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_LinkAnnotTool::OnDocDidSave(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_LinkAnnotTool::OnDocWillPrint(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_LinkAnnotTool::OnDocDidPrint(iAmdEdt_Document* pDoc) {
}