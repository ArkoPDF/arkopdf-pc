#include "pch.h"
#include "module_annots.h"
#include "tool_rectangle.h"
#include "../internalSDK/iAmdEdt_Names.h"
#include "../resource.h"
#include "annot_undo.h"
#include "../Amd_Language.h"
#include "../floatwnd/annot_panes.h"

CAmdEdt_RectAnnotTool::CAmdEdt_RectAnnotTool()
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
CAmdEdt_RectAnnotTool::~CAmdEdt_RectAnnotTool()
{

}

void CAmdEdt_RectAnnotTool::Init(iAmdEdt_App* pApp) {
	m_pApp = pApp;
}
void CAmdEdt_RectAnnotTool::Destroy() {
	if (m_pColorPane) {
		m_pColorPane->DestroyWindow();
		delete m_pColorPane;
		m_pColorPane = NULL;
	}
	CloseContextPane();
}
const char* CAmdEdt_RectAnnotTool::GetName() {
	return TNAME_RECTANGLE;
}


void CAmdEdt_RectAnnotTool::OnActivate(int bPersistent) {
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
		m_pColorPane->SetAnnotType(ANNOT_TYPE_SQUARE);
		m_pColorPane->Create(IDD_ANNOT_RECT_PANE, NULL);
		
		UINT uID = ID_MBTN_ANNOT_RECT;
		m_pColorPane->SetBtnCmdID(uID);
		m_pApp->RegisterPopbarToMainBtn(uID, m_pColorPane);

	
	}
	
	m_pApp->RegisterPopbarToMainBtn(ID_MBTN_ANNOT_DRAW, m_pColorPane);
}
void CAmdEdt_RectAnnotTool::OnDeactivate(iAmdEdt_Tool* pWillActiveTool) {
	m_bLbtnDown = FALSE;
	m_pCurPageView = NULL;
	CloseContextPane();
	int nSel = m_pApp->GetCurDoc()->GetSelectionCount();
	m_pApp->GetCurDoc()->ClearSelection();
	if (nSel) {
		iAmdEdt_PageView* pPageView = m_pApp->GetCurDoc()->GetCurPageView();
		if (pPageView) {
			pPageView->GetContainView()->InvalidateView();
		}
	}
}


int CAmdEdt_RectAnnotTool::OnLButtonDown(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) {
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
int CAmdEdt_RectAnnotTool::OnLButtonUp(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) {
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
					&& pSelObj->GetSubType() == ANNOT_TYPE_SQUARE) {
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
	
		pPageView->GetContainView()->OnAddAnnot(pPageView, m_pCreatingAnnot);
	}


	m_pCurPageView->GetContainView()->InvalidateView();

	pPageView->GetDocument()->ClearSelection();
	CAmdEdt_AnnotHandlerParam param(m_pCreatingAnnot, pPageView);
	param.SetSelType("Annot_Rect");
	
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
int CAmdEdt_RectAnnotTool::OnLButtonDblClk(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) {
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

BOOL CAmdEdt_RectAnnotTool::CreateCurAnnot()
{
	if (NULL == m_pCurPageView || m_rcCur.IsRectEmpty()) {
		return FALSE;
	}
	
	CRect rcAnnot;
	CStringA csDate = Annot_GenerateDateString();
	IPDF_AnnotList* pList = m_pCurPageView->GetPDPage()->LoadAnnotList();
	if (pList) {
		IPDF_Annot* pAnnot = pList->AddAnnot(ANNOT_TYPE_SQUARE);
		if (pAnnot) {
			m_pCreatingAnnot = pAnnot;
			pAnnot->SetFlags(ANNOT_FLAG_PRINT);
			CAmdEdt_AnnotSetting* pSetting = CAmdEdt_AnnotsModule::GetSettingMgr()->GetSetting(ANNOT_TYPE_SQUARE);
			unsigned int cur_clr = m_pApp->GetAnnotCurrentColor(ANNOT_TYPE_SQUARE);
			pAnnot->SetColor((unsigned int)-1 == cur_clr ? pSetting->m_clrBorder : cur_clr);
			
			if (((DWORD)-1) != pSetting->m_clrFill) {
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
int CAmdEdt_RectAnnotTool::OnMouseMove(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) {
	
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

	return TRUE;
}
int CAmdEdt_RectAnnotTool::OnRButtonDown(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) {
	HideAnnotContextPane();
	return FALSE;
}
int CAmdEdt_RectAnnotTool::OnRButtonUp(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) {
	return FALSE;
}
int CAmdEdt_RectAnnotTool::OnRButtonDblClk(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) {
	return FALSE;
}
int CAmdEdt_RectAnnotTool::OnMouseWheel(iAmdEdt_PageView* pPageView, UINT nFlags, short zDelta, const CPoint& point) {
	HideAnnotContextPane();
	return FALSE;
}

int CAmdEdt_RectAnnotTool::OnDraw(iAmdEdt_PageView* pPageView, HDC hDC) {
	return FALSE;
}

int CAmdEdt_RectAnnotTool::OnKeyDown(UINT nKeyCode, UINT nFlags) {
	return FALSE;
}
int CAmdEdt_RectAnnotTool::OnKeyUp(UINT nKeyCode, UINT nFlags) {
	return FALSE;
}
int CAmdEdt_RectAnnotTool::OnChar(UINT nKeyCode, UINT nFlags) {
	return FALSE;
}

int CAmdEdt_RectAnnotTool::IsProcessing() {
	return m_bProcessing;
}
iAmdEdt_MousePointHandler* CAmdEdt_RectAnnotTool::GetMousePointHandler()
{
	
	return NULL;
}
int CAmdEdt_RectAnnotTool::DoCopy() {
	return FALSE;
}
int CAmdEdt_RectAnnotTool::DoCut() {
	return FALSE;
}
int CAmdEdt_RectAnnotTool::DoReplace() {
	return FALSE;
}
int CAmdEdt_RectAnnotTool::DoDelete() {
	return FALSE;
}
int CAmdEdt_RectAnnotTool::DoPaste() {
	return FALSE;
}

void CAmdEdt_RectAnnotTool::OnDocActive(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_RectAnnotTool::OnDocDeActive(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_RectAnnotTool::OnDocWillOpen(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_RectAnnotTool::OnDocDidOpen(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_RectAnnotTool::OnDocWillClose(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_RectAnnotTool::OnDocDidClose(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_RectAnnotTool::OnDocWillSave(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_RectAnnotTool::OnDocDidSave(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_RectAnnotTool::OnDocWillPrint(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_RectAnnotTool::OnDocDidPrint(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_RectAnnotTool::OnAppMinimized(iAmdEdt_PageView* pPageView) {
	CloseContextPane();
}
void CAmdEdt_RectAnnotTool::ShowAnnotContextPane(IPDF_Annot* pAnnot, iAmdEdt_PageView* pPageView, const CPoint& point)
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
	int w = rcPane.Width();
	int h = rcPane.Height();
	int nSpace = 20;
	CRect rcClient;
	pPageView->GetContainView()->GetWnd()->GetClientRect(rcClient);
	
	int top = point.y - 20 - h;
	if (top < 0) {
		top = point.y + 20;
	}
	int bottom = top + h;

	int left = point.x + 20;
	int right = left + w;
	if (right > rcClient.right) {
		right = point.x - 20;
		left = right - w;
	}
	CPoint pt(left, top), pt2(right, bottom);
	pPageView->GetContainView()->View_ClientToScreen(pt);
	pPageView->GetContainView()->View_ClientToScreen(pt2);
	CRect rcNew(pt.x, pt.y, pt2.x, pt2.y);
	m_pAnnotContextPane->MoveWindow(&rcNew);
	m_pAnnotContextPane->BuildBackground();
	m_pAnnotContextPane->ShowWindow(SW_SHOW);
}
void CAmdEdt_RectAnnotTool::CloseContextPane()
{
	if (m_pAnnotContextPane) {
		m_pAnnotContextPane->DestroyWindow();
		delete m_pAnnotContextPane;
		m_pAnnotContextPane = NULL;
	}
}
void CAmdEdt_RectAnnotTool::HideAnnotContextPane()
{
	if (m_pAnnotContextPane) {
		if (m_pAnnotContextPane == m_pAnnotContextPane->GetCapture()) {
			ReleaseCapture();
		}
		m_pAnnotContextPane->ShowWindow(SW_HIDE);
	}
}