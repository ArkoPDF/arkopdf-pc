#include "pch.h"
#include "tool_comments.h"
#include "module_annots.h"
#include "../resource.h"
#include "annot_undo.h"
#include "../Amd_Language.h"
#include "../floatwnd/annot_panes.h"
#include "../MainFrm.h"


CAmdEdt_CommentsTool::CAmdEdt_CommentsTool()
{
	m_bProcessing = FALSE;
	m_bLbtnDown = FALSE;
	m_pCurPageView = NULL;
	m_pApp = NULL;
	m_bPersistant = FALSE;
	m_nAnnotType = -1;
	m_pColorPane = NULL;
}
CAmdEdt_CommentsTool::~CAmdEdt_CommentsTool()
{

}

void CAmdEdt_CommentsTool::Init(iAmdEdt_App* pApp) {
	m_pApp = pApp;
	
}
void CAmdEdt_CommentsTool::Destroy() {
	if (m_pColorPane) {
		m_pColorPane->DestroyWindow();
		delete m_pColorPane;
		m_pColorPane = NULL;
	}
}
const char* CAmdEdt_CommentsTool::GetName() {
	return TNAME_HIGHLIGHT;
}


void CAmdEdt_CommentsTool::OnActivate(int bPersistent) {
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
		m_pColorPane = new CAnnotColorPane(pPageView->GetContainView()->GetWnd());
		m_pColorPane->SetAnnotType(m_nAnnotType);
		m_pColorPane->Create(IDD_ANNOT_COLOR_PANE, NULL);

		UINT uID = ID_MBTN_ANNOT_HILIGHT;
		if (m_nAnnotType == ANNOT_TYPE_HIGHLIGHT) {
			uID = ID_MBTN_ANNOT_HILIGHT;
		}else if (m_nAnnotType == ANNOT_TYPE_UNDERLINE) {
			uID = ID_MBTN_ANNOT_UNDERLINE;
		}
		else if (m_nAnnotType == ANNOT_TYPE_SQUIGGLY) {
			uID = ID_MBTN_ANNOT_SQUIGGLY;
		}
		else if (m_nAnnotType == ANNOT_TYPE_STRIKEOUT) {
			uID = ID_MBTN_ANNOT_STRIKEOUT;
		}
		m_pColorPane->SetBtnCmdID(uID);
		m_pApp->RegisterPopbarToMainBtn(uID, m_pColorPane);
	
	}
}
void CAmdEdt_CommentsTool::OnDeactivate(iAmdEdt_Tool* pWillActiveTool) {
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


int CAmdEdt_CommentsTool::OnLButtonDown(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) {
	
	iAmdEdt_Document* pAmdDoc = pPageView->GetDocument();
	if (NULL == pAmdDoc) {
		return 0;
	}

	m_bProcessing = TRUE;
	m_bLbtnDown = TRUE;
	m_pCurPageView = pPageView;
	m_ptLbtnDown = point;

	iAmdEdt_Tool* pTextSelTool = m_pApp->GetTool(TNAME_SELECTTEXT);
	if (NULL == pTextSelTool) {
		return TRUE;
	}
	pTextSelTool->NeedSetCursor(FALSE);
	
	HCURSOR hCursor = ::LoadCursor(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDC_CURSOR_HILIGNTANNOT));
	::SetCursor(hCursor);

	BOOL bRet = pTextSelTool->OnLButtonDown(pPageView, nFlags, point);
	pTextSelTool->NeedSetCursor(TRUE);
	::DestroyCursor(hCursor);
	return bRet;
}

static void _FitCharBoxsToLineBox(IPDF_PageText* pPageText,
	int iStart, int iEnd, CTypedPtrArray<CPtrArray, PDSDK_FloatRect*>& arrLineBoxs) {
	int nCharBox = pPageText->CountSelectedCharBox(iStart, iEnd);
	PDSDK_FloatRect  rcLine;
	BOOL bNewLine = FALSE;
	BOOL bAddTo = FALSE;
	for (int i = 0; i < nCharBox; i++) {
		PDSDK_FloatRect rc;
		pPageText->GetSelectedCharBox(i, &rc);
		if (i == 0 ) {
			rcLine = rc;
		}
		else {
			
			float rcCenterY = rc.top + rc.Height() / 2;
			float rcLineY = rcLine.top + rcLine.Height() / 2;
			BOOL bNewLine = rcCenterY < rcLine.bottom || rc.left < (rcLine.right - 2.f);
			if (bNewLine) {
				PDSDK_FloatRect* pNew = new PDSDK_FloatRect(rcLine.left, rcLine.bottom, rcLine.right, rcLine.top);

				int iInsertAt = -1;
				int nLines = arrLineBoxs.GetSize();
				for (int j = nLines - 1; j >= 0; j--) {
					PDSDK_FloatRect* pOld = arrLineBoxs[j];
					if (pNew->bottom >= pOld->bottom) {
						iInsertAt = j;
						break;
					}
				}
				if (iInsertAt == -1) {
					arrLineBoxs.Add(pNew);
				}
				else {
					arrLineBoxs.InsertAt(iInsertAt, pNew);
				}

				rcLine = rc;
			}
			else {
				PDSDK_FloatRect rcUnion = rcLine;
				rcUnion.left = min(rcLine.left, rc.left);
				rcUnion.right = max(rcLine.right, rc.right);
				rcUnion.top = max(rcLine.top, rc.top);
				rcUnion.bottom = min(rcLine.bottom, rc.bottom);
				rcLine = rcUnion;

			}
		}
		if (i == nCharBox-1) {
			PDSDK_FloatRect* pNew = new PDSDK_FloatRect(rcLine.left, rcLine.bottom, rcLine.right, rcLine.top);

			int iInsertAt = -1;
			int nLines = arrLineBoxs.GetSize();
			for (int j = nLines - 1; j >= 0; j--) {
				PDSDK_FloatRect* pOld = arrLineBoxs[j];
				if (pNew->bottom >= pOld->bottom) {
					iInsertAt = j;
					break;
				}
			}
			if (iInsertAt == -1) {
				arrLineBoxs.Add(pNew);
			}
			else {
				arrLineBoxs.InsertAt(iInsertAt, pNew);
			}

			
		}
	}
}

int CAmdEdt_CommentsTool::OnLButtonUp(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) {

	int dx = abs(point.x - m_ptLbtnDown.x);
	int dy = abs(point.y - m_ptLbtnDown.y);
	if (dx < 4 && dy < 4) {
		m_bProcessing = FALSE;
		m_bLbtnDown = FALSE;
		return TRUE;
	}
	iAmdEdt_Tool* pTextSelTool = m_pApp->GetTool(TNAME_SELECTTEXT);
	if (NULL == pTextSelTool) {
		m_bProcessing = FALSE;
		m_bLbtnDown = FALSE;
		return TRUE;
	}
	pTextSelTool->NeedSetCursor(FALSE);
	
	HCURSOR hCursor = ::LoadCursor(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDC_CURSOR_HILIGNTANNOT));
	::SetCursor(hCursor);
	BOOL bRet = pTextSelTool->OnLButtonUp(pPageView, nFlags, point);
	pTextSelTool->NeedSetCursor(TRUE);
	::DestroyCursor(hCursor);


	CRect rcInv;

	
	IPDF_PageText* pPageText = pPageView->GetPageText();
	if (NULL == pPageText) {
		m_bProcessing = FALSE;
		m_bLbtnDown = FALSE;
		return FALSE;
	}
	if (!pPageText->IsParsed()) {
		pPageText->ParseText();
	}
	int iStart = -1; int iEnd = -1;
	pPageView->GetSelText(iStart, iEnd);
	if (iStart < 0 || iEnd < 0) {
		m_bProcessing = FALSE;
		m_bLbtnDown = FALSE;
		return FALSE;
	}
	IPDF_AnnotList* pAnnots = pPageView->GetAnnotList();
	if (pAnnots) {
		IPDF_Annot* pAnnot = pAnnots->AddAnnot(m_nAnnotType);
		if (pAnnot) {
			
			CStringA csDate = Annot_GenerateDateString();
			pAnnot->SetFlags(ANNOT_FLAG_PRINT);
			CAmdEdt_AnnotSetting* pSetting = CAmdEdt_AnnotsModule::GetSettingMgr()->GetSetting(m_nAnnotType);
			
			
			pAnnot->SetColor(pSetting->m_clrBorder);
		
			pAnnot->SetBorderWidth(pSetting->m_nBorderWidth);
			pAnnot->SetBorderStyle(pSetting->m_nBorderEffect);
			pAnnot->SetOpacity(pSetting->m_fOpacity);
			pAnnot->SetAuthor(pSetting->m_csAuthor);
			pAnnot->SetSubject(pSetting->m_csSubject);
			CStringA csName = Annot_GenerateName();
			pAnnot->SetAnnotName(csName);
			pAnnot->SetDate(csDate, 0);
			pAnnot->SetDate(csDate, 1);

			int iStart = -1; int iEnd = -1;
			pPageView->GetSelText(iStart, iEnd);
			if (iStart >= 0 && iEnd >= 0) {
				CTypedPtrArray<CPtrArray, PDSDK_FloatRect*> arrLineBoxs;
				_FitCharBoxsToLineBox(pPageText, iStart, iEnd, arrLineBoxs);
				int nLines = arrLineBoxs.GetSize();
				int nPoints = nLines * 4;
				PDSDK_FloatPoint** arrPoints = (PDSDK_FloatPoint**)malloc(sizeof(PDSDK_FloatPoint*)*nPoints);
				for (int i = 0; i < nLines; i++) {
					
					
					PDSDK_FloatRect* pLine = arrLineBoxs.GetAt(i);
					CRect rcView;
					pPageView->PDFToView(*pLine, rcView);
					if (rcInv.IsRectEmpty()) {
						rcInv = rcView;
					}
					else {
						rcInv.UnionRect(rcInv, rcView);
					}
					PDSDK_FloatPoint* p1 = new PDSDK_FloatPoint;
					p1->x = pLine->left;
					p1->y = pLine->top;
					arrPoints[i * 4] = p1;
					PDSDK_FloatPoint* p2 = new PDSDK_FloatPoint;
					p2->x = pLine->right;
					p2->y = pLine->top;
					arrPoints[i * 4 + 1] = p2;
					PDSDK_FloatPoint* p3 = new PDSDK_FloatPoint;
					p3->x = pLine->left;
					p3->y = pLine->bottom;
					arrPoints[i * 4 + 2] = p3;
					PDSDK_FloatPoint* p4 = new PDSDK_FloatPoint;
					p4->x = pLine->right;
					p4->y = pLine->bottom;
					arrPoints[i * 4 + 3] = p4;

					delete pLine;
				}
				arrLineBoxs.RemoveAll();
				pAnnot->SetPoints(arrPoints, nPoints);
				for (int i = 0; i < nPoints; i++) {
					PDSDK_FloatPoint* p = arrPoints[i];
					delete p;
				}
				free(arrPoints);
				pPageView->GetDocument()->SetChanged(TRUE);
				DWORD dwFlag = pPageView->GetModifyFlags();
				pPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_ANNOTS);

				
				IPDF_Annot* pPopup = Annot_CreatPopup(pAnnot, pPageView);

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
			}
			pPageView->GetContainView()->SetDemoAnnot(pPageView, pAnnot, TRUE);
			pPageView->GetContainView()->OnAddAnnot(pPageView, pAnnot);

			pPageView->GetDocument()->ClearSelection();
			CAmdEdt_AnnotHandlerParam param(pAnnot, pPageView);
			param.SetSelType("Annot_Comment");
			pPageView->GetDocument()->AddSelection(&param);
			
		}
	}
	
	pPageView->SetSelText(-1, -1, FALSE);
	if (!rcInv.IsRectEmpty()) {
		
		
		pPageView->GetContainView()->InvalidateView();
	}
	m_bProcessing = FALSE;
	m_bLbtnDown = FALSE;
	return bRet;
}
int CAmdEdt_CommentsTool::OnLButtonDblClk(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) {
	if (m_pColorPane) {
		m_pColorPane->ShowWindow(SW_HIDE);
	}
	IPDF_AnnotList* pAnnots = pPageView->GetAnnotList();
	if (pAnnots) {
		PDSDK_FloatPoint pt;
		pPageView->ViewToPDF(point, pt);

		int nAnnots = pAnnots->Count();
		for (int i = nAnnots-1; i >= 0; i--) {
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
int CAmdEdt_CommentsTool::OnMouseMove(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) {
	if (!m_bLbtnDown) {
		
		HCURSOR hCursor = ::LoadCursor(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDC_CURSOR_HILIGNTANNOT));
		::SetCursor(hCursor);
		::DestroyCursor(hCursor);
		return TRUE;
	}
	iAmdEdt_Tool* pTextSelTool = m_pApp->GetTool(TNAME_SELECTTEXT);
	if (NULL == pTextSelTool) {
		return TRUE;
	}
	pTextSelTool->NeedSetCursor(FALSE);
	
	HCURSOR hCursor = ::LoadCursor(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDC_CURSOR_HILIGNTANNOT));
	::SetCursor(hCursor);

BOOL bRet = pTextSelTool->OnMouseMove(pPageView, nFlags, point);
	pTextSelTool->NeedSetCursor(TRUE);
	::DestroyCursor(hCursor);
	return bRet;
}
int CAmdEdt_CommentsTool::OnRButtonDown(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) {
	return FALSE;
}
int CAmdEdt_CommentsTool::OnRButtonUp(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) {
	return FALSE;
}
int CAmdEdt_CommentsTool::OnRButtonDblClk(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) {
	return FALSE;
}
int CAmdEdt_CommentsTool::OnMouseWheel(iAmdEdt_PageView* pPageView, UINT nFlags, short zDelta, const CPoint& point) {
	return FALSE;
}

int CAmdEdt_CommentsTool::OnDraw(iAmdEdt_PageView* pPageView, HDC hDC) {
	return FALSE;
}

int CAmdEdt_CommentsTool::OnKeyDown(UINT nKeyCode, UINT nFlags) {
	return FALSE;
}
int CAmdEdt_CommentsTool::OnKeyUp(UINT nKeyCode, UINT nFlags) {
	return FALSE;
}
int CAmdEdt_CommentsTool::OnChar(UINT nKeyCode, UINT nFlags) {
	return FALSE;
}

int CAmdEdt_CommentsTool::IsProcessing() {
	return FALSE;
}
iAmdEdt_MousePointHandler* CAmdEdt_CommentsTool::GetMousePointHandler()
{ 
	return m_pApp->GetMousePointHandlerByType(MPTH_NAME_BASE);
	
}

int CAmdEdt_CommentsTool::DoCopy() {
	return FALSE;
}
int CAmdEdt_CommentsTool::DoCut() {
	return FALSE;
}
int CAmdEdt_CommentsTool::DoReplace() {
	return FALSE;
}
int CAmdEdt_CommentsTool::DoDelete() {
	return FALSE;
}
int CAmdEdt_CommentsTool::DoPaste() {
	return FALSE;
}

void CAmdEdt_CommentsTool::OnDocActive(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_CommentsTool::OnDocDeActive(iAmdEdt_Document* pDoc) {

}
void CAmdEdt_CommentsTool::OnDocWillOpen(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_CommentsTool::OnDocDidOpen(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_CommentsTool::OnDocWillClose(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_CommentsTool::OnDocDidClose(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_CommentsTool::OnDocWillSave(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_CommentsTool::OnDocDidSave(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_CommentsTool::OnDocWillPrint(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_CommentsTool::OnDocDidPrint(iAmdEdt_Document* pDoc) {
}