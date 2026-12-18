#include "pch.h"
#include "tool_seltext.h"
#include "../internalSDK/iAmdEdt_Names.h"
#include "../Resource.h"

#include "../annots/module_annots.h"
#include "../annots/annot_undo.h"

#include "../Amd_Language.h"
#include "../floatwnd/SelTextPane.h"
#include "../floatwnd/floatingpane_place.h"
#include "../floatwnd/TranslatePane.h"
#include "../annots/dlg_linksetting.h"
#include "../navviews/catalogview.h"

CAmdEdt_SelTextTool::CAmdEdt_SelTextTool()
{
	m_iStartChar = -1;
	m_iEndChar = -1;
	m_iCurChar = -1;
	m_bLBtnDown = FALSE;
	m_pApp = NULL;
	m_pSelStartPageView = NULL;
	m_pCurMouseOverPageView = NULL;
	m_bSetCursor = TRUE;
	m_hCurSel = NULL;
	m_pTextContextPane = NULL;
	m_pDestDlg = NULL;
	m_pTransPane = NULL;
}
CAmdEdt_SelTextTool::~CAmdEdt_SelTextTool()
{
	if (m_hCurSel) {
		::DestroyIcon(m_hCurSel);
	}
}

void CAmdEdt_SelTextTool::Init(iAmdEdt_App* pApp){
	m_pApp = pApp;
}
void CAmdEdt_SelTextTool::Destroy(){
	CloseContextPane();
	if (m_pDestDlg) {
		m_pDestDlg->DestroyWindow();
		delete m_pDestDlg;
		m_pDestDlg = NULL;
	}
	delete this;
}
const char* CAmdEdt_SelTextTool::GetName(){
	return TNAME_SELECTTEXT;
}


void CAmdEdt_SelTextTool::OnActivate(int bPersistent){
	::SetCursor(::LoadCursor(NULL, IDC_ARROW));
}
void CAmdEdt_SelTextTool::OnDeactivate(iAmdEdt_Tool* pWillActiveTool){
	CloseContextPane();

	int nPages = m_pApp->GetCurDoc()->GetPageCount();
	for (int i = 0; i < nPages; i++) {
		iAmdEdt_PageView* pPageView = m_pApp->GetCurDoc()->GetPageView(i);
		if (pPageView) {
			pPageView->SetSelText(-1, -1);
		}
	}

	m_iStartChar = -1;
	m_iEndChar = -1;
	m_iCurChar = -1;
	m_bLBtnDown = FALSE;
	m_pSelStartPageView = NULL;
	m_pCurMouseOverPageView = NULL;
}


int CAmdEdt_SelTextTool::OnLButtonDown(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) 
{
	CloseContextPane();

	if(NULL == pPageView){
		return 0;
	}
	

	IPDF_PageText* pPageText = pPageView->GetPageText();
	if (NULL == pPageText) {
		return 0;
	}
	
	
	BOOL bStartClear = FALSE;
	int nPages = pPageView->GetDocument()->GetPageCount();
	for (int i = 0; i < nPages; i++) {
		iAmdEdt_PageView* p = pPageView->GetDocument()->GetPageView(i);
		if (p) {
			int iSel, iEnd;
			p->GetSelText(iSel, iEnd);
			if (iSel == -1 && iEnd == -1 && bStartClear) {
				break;
			}
			else if (iSel >= 0 && iEnd >= 0) {
				bStartClear = TRUE;
				p->SetSelText(-1, -1, TRUE);
			}
			
		}
	}


	m_pSelStartPageView = pPageView;
	m_pCurMouseOverPageView = pPageView;

	m_bLBtnDown = TRUE;
	PDSDK_FloatPoint pt;
	pt.x = pt.y = -1;
	pPageView->ViewToPDF(point, pt);


	


	int iChar = pPageText->GetCaret(&pt, 4.0f, 4.0f);
	if (iChar >= 0) {
		m_iStartChar = iChar;
		m_iCurChar = iChar;

		
		PDSDK_FloatPoint ptTop, ptBottom;
		pPageText->GetCaretPos(iChar, &ptTop, &ptBottom);
		pPageView->SetCaretRange(ptTop, ptBottom, TRUE);

		if (m_bSetCursor) {
			if (NULL == m_hCurSel) {
				m_hCurSel = ::LoadCursor(NULL, IDC_IBEAM);
			}
			::SetCursor(m_hCurSel);
		}
		
	}
	return 1; 
}


int CAmdEdt_SelTextTool::OnLButtonUp(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point)
{ 
	if (!m_bLBtnDown) {
		return 0;
	}

	if (NULL == pPageView) {
		return 0;
	}
	IPDF_PageText* pPageText = pPageView->GetPageText();
	if (NULL == pPageText) {
		return 0;
	}
	
	if (m_pCurMouseOverPageView && m_pCurMouseOverPageView != pPageView
		&& m_pSelStartPageView && m_pSelStartPageView != pPageView) {
		PDSDK_FloatPoint pt;
		pt.x = pt.y = -1;
		pPageView->ViewToPDF(point, pt);

		int iChar = pPageText->GetCaret(&pt, 1.f, 1.f);
		if (iChar >= 0) {
			pPageView->SetSelText(0, iChar, TRUE);
		}
	}

	

	
	PDSDK_FloatPoint pt;
	pt.x = pt.y = -1;
	pPageView->ViewToPDF(point, pt);
	int iCurChar = pPageText->GetCaret(&pt, 12.f, 12.f);
	if (iCurChar >= 0) {
		m_iCurChar = iCurChar;
		pPageView->SetSelText(m_iStartChar, m_iCurChar);
	}
	m_bLBtnDown = FALSE;
	m_pCurMouseOverPageView = NULL;
	m_pSelStartPageView = NULL;
	m_iEndChar = m_iCurChar;

	int nMode = m_pApp->GetTranslateMode();
	if ((nMode & TRANS_MODE_RIGHTPANEL) == TRANS_MODE_RIGHTPANEL) {
		iAmdEdt_PageContainView* pConView = pPageView->GetContainView();
		if (pConView) {
			CString csSrc;
			pConView->DoTranslate(pPageView, csSrc);
		}
	}
	else {
		ShowContextPane(this, pPageView, point);
	}
	
	


	
	return 1; 
}
int CAmdEdt_SelTextTool::OnMouseMove(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) 
{ 
	if (NULL == pPageView) {
		return 0;
	}
	IPDF_PageText* pPageText = pPageView->GetPageText();
	if (NULL == pPageText) {
		return 0;
	}
	
	if (!m_bLBtnDown) {
		if (m_bSetCursor) {
			PDSDK_FloatPoint pt;
			pt.x = pt.y = -1;
			pPageView->ViewToPDF(point, pt);
			int iCurChar = pPageText->GetCaret(&pt, 10.f, 10.f);
			if (iCurChar >= 0) {
				if (NULL == m_hCurSel) {
					m_hCurSel = ::LoadCursor(NULL, IDC_IBEAM);
				}
				::SetCursor(m_hCurSel);
			}
			else {
				::SetCursor(::LoadCursor(NULL, IDC_ARROW));
			}
		}
		else {
			
		}

		
		return 1;
	}
	else {

	}
	

	if (NULL == m_pSelStartPageView || NULL == m_pCurMouseOverPageView) {
		return 0;
	}
	int iStartChar = m_iStartChar;
	if (m_pSelStartPageView != pPageView || m_pCurMouseOverPageView != pPageView) {
		int nChars = pPageText->CountChars();
		if (m_pSelStartPageView != m_pCurMouseOverPageView) {
			int iCurMousePageView = m_pCurMouseOverPageView->GetContainView()->GetPageIndex(m_pCurMouseOverPageView);
			int iSelStartPageView = m_pSelStartPageView->GetContainView()->GetPageIndex(m_pSelStartPageView);
			int iCurPageView = pPageView->GetContainView()->GetPageIndex(pPageView);
			if (iCurMousePageView < iSelStartPageView || iCurMousePageView > iCurPageView) {
				m_pCurMouseOverPageView->SetSelText(-1, -1, TRUE);
			}
			else {
				m_pCurMouseOverPageView->SetSelText(0, nChars - 1);
			}
		}
		iStartChar = 0;
	}

	
	PDSDK_FloatPoint pt;
	pt.x = pt.y = -1;
	pPageView->ViewToPDF(point, pt);
	int iCurChar = pPageText->GetCaret(&pt, 12.f, 12.f);
	if (iCurChar >= 0) {
		if (m_iStartChar == -1) {
			m_iStartChar = iCurChar;
			iStartChar = iCurChar;
		}
		pPageView->SetSelText(iStartChar, iCurChar);
		m_iCurChar = iCurChar;

		if (m_bSetCursor) {
			if (NULL == m_hCurSel) {
				m_hCurSel = ::LoadCursor(NULL, IDC_IBEAM);
			}
			::SetCursor(m_hCurSel);
		}
		
	}
	m_pCurMouseOverPageView = pPageView;

	return 1; 
}
int CAmdEdt_SelTextTool::OnLButtonDblClk(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point)
{
	CloseContextPane();

	IPDF_PageText* pPageText = pPageView->GetPageText();
	if (NULL == pPageText) {
		return 0;
	}

	
	BOOL bC = (HIBYTE(::GetKeyState(VK_CONTROL)) != 0);
	BOOL bS = (HIBYTE(::GetKeyState(VK_SHIFT)) != 0);
	

	int iStart = 0;
	int iEnd = 0;
	if (bC) {
		if (!GetSetenceAt(point, pPageView, iStart, iEnd)) {
			return 0;
		}
		
	}
	else if (bS) {
		if (!GetParaAt(point, pPageView, iStart, iEnd)) {
			return 0;
		}
	}
	else {
		PDSDK_FloatPoint pt;
		pt.x = pt.y = -1;
		pPageView->ViewToPDF(point, pt);
		int iCurChar = pPageText->GetCaret(&pt, 12.f, 12.f);
		if (iCurChar >= 0) {
			iStart = pPageText->GetWordBreak(iCurChar, PDF_CARET_LEFT)+1;
			iEnd = pPageText->GetWordBreak(iCurChar, PDF_CARET_RIGHT)-1;
			
		}
	}

	if (iStart >= 0 && iEnd >= 0) {
		pPageView->SetSelText(iStart, iEnd, TRUE);
		
		
		









		int nTransMode = m_pApp->GetTranslateMode();
		if ((nTransMode & TRANS_MODE_RIGHTPANEL) == TRANS_MODE_RIGHTPANEL) {
			iAmdEdt_PageContainView* pContainView = pPageView->GetContainView();

			
			CString csSrc;
		
		
		
		
			pContainView->ShowRightPanel(TRUE, TYPE_RIGHT_PANE_TRANSLATE, pPageView, this);
			pContainView->DoTranslate(pPageView, csSrc);
		}
		else {
			ShowContextPane(this, pPageView, point);
		}
	}
	

	return 1; 
}

int CAmdEdt_SelTextTool::OnRButtonDown(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point)
{ 
	CloseContextPane();

	if (NULL == pPageView) {
		return 0;
	}
	CRgn oldRgn;
	oldRgn.CreateRectRgnIndirect(CRect(0, 0, 0, 0));
	CRgn curRgn;
	curRgn.CreateRectRgnIndirect(CRect(0, 0, 0, 0));
	pPageView->GetTextSelRgn(oldRgn, curRgn);




	if (!curRgn.PtInRegion(point)) {
		pPageView->SetSelText(-1, -1, TRUE);
	}
	return 1; 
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
		if (i == 0) {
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
		if (i == nCharBox - 1) {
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
static IPDF_Annot* _AddCommentAnnotBySelText(iAmdEdt_PageView* pPageView, int nAnnotType)
{
	IPDF_PageText* pPageText = pPageView->GetPageText();
	if (NULL == pPageText) {
		return NULL;
	}
	if (!pPageText->IsParsed()) {
		pPageText->ParseText();
	}

	CRect rcInv;
	IPDF_AnnotList* pAnnots = pPageView->GetAnnotList();
	if (pAnnots) {
		IPDF_Annot* pAnnot = pAnnots->AddAnnot(nAnnotType);
		if (pAnnot) {
			
			CStringA csDate = Annot_GenerateDateString();
			pAnnot->SetFlags(ANNOT_FLAG_PRINT);
			CAmdEdt_AnnotSetting* pSetting = CAmdEdt_AnnotsModule::GetSettingMgr()->GetSetting(nAnnotType);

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
				if (nAnnotType == ANNOT_TYPE_TEXT) {

				}
				else {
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
				}
			}
				
			pPageView->GetDocument()->SetChanged(TRUE);

			
			IPDF_Annot* pPopup = Annot_CreatPopup(pAnnot, pPageView);

			int index = -1;
			iAmdEdt_PageView* pCurView = pPageView->GetDocument()->GetCurPageView(&index);
			if (pCurView == pPageView) {
				IPDF_Page* pPage = pCurView->GetPDPage();
				if (pPage) {
					void* page_handler = pPage->GetHandler();
					CAmdEdt_AnnotUndo_Create* pUndoItem = new CAmdEdt_AnnotUndo_Create(pPageView->GetDocument(), index,
						page_handler, pAnnot->GetAnnotHandler(), pPopup->GetAnnotHandler());

					pPageView->GetDocument()->GetUndo()->AddItem(pUndoItem);
				}

			}
			
			
			return pAnnot;
			
		}
		
	}
	return NULL;
}
int CAmdEdt_SelTextTool::OnRButtonUp(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point)
{ 
	if (NULL == pPageView) {
		return 0;
	}
	CRgn oldRgn;
	oldRgn.CreateRectRgnIndirect(CRect(0, 0, 0, 0));
	CRgn curRgn;
	curRgn.CreateRectRgnIndirect(CRect(0, 0, 0, 0));
	pPageView->GetTextSelRgn(oldRgn, curRgn);
	if (!curRgn.PtInRegion(point)) {
		return TRUE;
	}
	iAmdEdt_PageContainView* pShowView = pPageView->GetContainView();
	if (NULL == pShowView) {
		return 0;
	}
	CPoint pt = point;
	pShowView->View_ClientToScreen(pt);
	CMenu menu;
	if (menu.LoadMenuW(IDR_POPUP_SELTEXT)) {
		CAmdEdt_LanguageMgr::TranslateMenu(AfxGetResourceHandle(), "AmindPDF",
			menu.GetSafeHmenu(), MAKEINTRESOURCE(IDR_POPUP_SELTEXT));
		CMenu *pSubMenu = menu.GetSubMenu(0);
		if (pSubMenu) {
			BOOL bModify; BOOL bInsertDelRotate; BOOL bCommentSign;
			BOOL bFillFormSign; BOOL bCopyText; BOOL bContentAccess;
			BOOL bAnyExceptExtractPages;
			pPageView->GetDocument()->GetPerms(bModify, bInsertDelRotate, bCommentSign,
				bFillFormSign, bCopyText, bContentAccess, bAnyExceptExtractPages);
			
			BOOL bSelText = (m_iStartChar >= 0 && m_iEndChar > m_iStartChar);
			pSubMenu->EnableMenuItem(ID_EDIT_COPY, (bCopyText && bSelText) ? MF_ENABLED : MF_GRAYED);

			if (!bCommentSign || !bSelText) {
				pSubMenu->EnableMenuItem(ID_SELECTTEXT_HILIGHT, MF_GRAYED);
				pSubMenu->EnableMenuItem(ID_SELECTTEXT_UNDERLINE, MF_GRAYED);
			
				pSubMenu->EnableMenuItem(ID_SELECTTEXT_STRIKEOUT, MF_GRAYED);
			
				pSubMenu->EnableMenuItem(ID_SELECTTEXT_NOTE, MF_GRAYED);
				
			}
			UINT uCmd = pSubMenu->TrackPopupMenu(TPM_LEFTALIGN | TPM_TOPALIGN | TPM_RETURNCMD,
				pt.x, pt.y, pShowView->GetWnd());
			int nAnnotType = -1;
			switch (uCmd)
			{
			case ID_EDIT_COPY:
				pShowView->GetWnd()->SendMessage(WM_COMMAND, ID_EDIT_COPY);
				break;
			case ID_EDIT_SELECT_ALL:
			{
				IPDF_PageText* pPageText = pPageView->GetPageText();
				if (NULL == pPageText) {
					return TRUE;
				}
				int nTexts = pPageText->CountChars();
				m_iStartChar = 0;
				m_iEndChar = nTexts - 1;
				pPageView->SetSelText(m_iStartChar, m_iEndChar, 1);
				break;
			}
				
			case ID_EDIT_CLEAR_ALL:
			{
				m_iStartChar = -1;
				m_iEndChar = -1;
				pPageView->SetSelText(m_iStartChar, m_iEndChar, 1);
				break;
			}
				
			case ID_SELECTTEXT_HILIGHT:
				nAnnotType = ANNOT_TYPE_HIGHLIGHT;
				break;
			case ID_SELECTTEXT_UNDERLINE:
				nAnnotType = ANNOT_TYPE_UNDERLINE;
				break;
			case ID_SELECTTEXT_STRIKEOUT:
				nAnnotType = ANNOT_TYPE_STRIKEOUT;
				break;
			case ID_SELECTTEXT_NOTE:
				nAnnotType = ANNOT_TYPE_TEXT;
				break;
			default:
				break;
			}
			if (nAnnotType > 0) {
				IPDF_Annot* pAnnot = _AddCommentAnnotBySelText(pPageView, nAnnotType);
				if (pAnnot) {
					pPageView->GetContainView()->OnAddAnnot(pPageView, pAnnot);
					iAmdEdt_AnnotHandler* p = m_pApp->GetAnnotHandlerByAnnotType(nAnnotType);
					if (p) {
						p->SetSelection(pPageView, pAnnot, TRUE);
					}
				}
				m_iStartChar = -1;
				m_iEndChar = -1;
				pPageView->SetSelText(m_iStartChar, m_iEndChar, 1);
				pPageView->GetContainView()->InvalidateView();
			}
		}
		
	}
	return -1;
}
int CAmdEdt_SelTextTool::OnRButtonDblClk(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point){ return 0; }
int CAmdEdt_SelTextTool::OnMouseWheel(iAmdEdt_PageView* pPageView, UINT nFlags, short zDelta, const CPoint& point)
{
	CloseContextPane();
	return 0; 
}
int CAmdEdt_SelTextTool::OnDraw(iAmdEdt_PageView* pPageView, HDC hDC){
	
	return 0; 
}



int CAmdEdt_SelTextTool::IsProcessing() { return m_bLBtnDown; }



static void _SetClipBoardText(const CString& csText)
{
	BOOL bOpened = ::OpenClipboard(NULL);
	if (!bOpened) {
		return;
	}
	::EmptyClipboard();
	
	if (!csText.IsEmpty())
	{
		DWORD dwBytes = csText.GetLength() * 2 + 32;
		HGLOBAL hMem;
		hMem = ::GlobalAlloc(0, dwBytes);
		wchar_t* pMem = (wchar_t*)::GlobalLock(hMem);
		
		if (pMem == NULL) {

			
			
			return;
		}
		memset(pMem, 0, dwBytes);
		wcscpy_s(pMem, csText.GetLength() + 1, (LPCWSTR)csText);
		
		::GlobalUnlock(hMem);
		::SetClipboardData(CF_UNICODETEXT, hMem);
	}
	::CloseClipboard();
}
int CAmdEdt_SelTextTool::DoCopy(iAmdEdt_PageView* pPageView)
{
	
	iAmdEdt_Document* pDoc = pPageView->GetDocument();
	if (!pDoc) {
		return FALSE;
	}
	BOOL bModify = TRUE;
	BOOL bInsertDelRotate = TRUE; BOOL bCommentSign = TRUE;
	BOOL bFillFormSign = TRUE; BOOL bCopyText = TRUE; BOOL bContentAccess = TRUE;
	BOOL bAnyExceptExtractPages = TRUE;
	pDoc->GetPerms(bModify, bInsertDelRotate, bCommentSign, bFillFormSign, bCopyText,
		bContentAccess, bAnyExceptExtractPages);
	if (!bCopyText || !bContentAccess) {
		pDoc->GetPermissionPwd();
		if (!pDoc->IsOwner()) {
			CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PERMISSION_RESTRICTION);
			AfxMessageBox(csTip, MB_OK);
			return FALSE;
		}

	}
	IPDF_PageText* pPageText = pPageView->GetPageText();
	if (NULL == pPageText) {
		return 0;
	}
	int iStart=-1, iEnd=-1;
	pPageView->GetSelText(iStart, iEnd);
	if (iStart >= 0 && iEnd >= 0) {
		CString csText = pPageText->GetSelectedChars(iStart, iEnd);
		if (!csText.IsEmpty()) {
			_SetClipBoardText(csText);
		}
	}
	return 1;
}
int CAmdEdt_SelTextTool::DoCut(iAmdEdt_PageView* pPageView)
{
	return 0;
}
int CAmdEdt_SelTextTool::DoReplace(iAmdEdt_PageView* pPageView)
{
	return 0;
}
int CAmdEdt_SelTextTool::DoDelete(iAmdEdt_PageView* pPageView)
{
	return 0;
}

int CAmdEdt_SelTextTool::DoPaste(iAmdEdt_PageView* pPageView)
{
	return 0;
}
IPDF_Annot* CAmdEdt_SelTextTool::CreateLinkAnnot(iAmdEdt_PageView* pPageView, const CRect& rcAnnot) {

	CAmdEdt_LinkSettingDlg dlg;
	int nRet = dlg.DoModal();
	if (IDOK != nRet) {
		return NULL;
	}
	int nActType = dlg.m_nActType;
	CStringA csDate = Annot_GenerateDateString();
	IPDF_AnnotList* pList = pPageView->GetPDPage()->LoadAnnotList();
	if (pList) {
		CAmdEdt_AnnotSetting* pSetting = CAmdEdt_AnnotsModule::GetSettingMgr()->GetSetting(ANNOT_TYPE_LINK);
		IPDF_Annot* pAnnot = pList->AddAnnot(ANNOT_TYPE_LINK);
		if (pAnnot) {
			pAnnot->SetFlags(ANNOT_FLAG_PRINT);
			
			


			pAnnot->SetOpacity(0);
			pAnnot->SetAuthor(pSetting->m_csAuthor);
			pAnnot->SetSubject(pSetting->m_csSubject);
			CStringA csName = Annot_GenerateName();
			pAnnot->SetAnnotName(csName);
			pAnnot->SetDate(csDate, 0);
			pAnnot->SetDate(csDate, 1);

			PDSDK_FloatRect rc(0,0,0,0);
			pPageView->ViewToPDF(rcAnnot, rc);
			rc.Normalize();
			pAnnot->SetRect(&rc);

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

				m_pDestDlg->m_pDestCtrl = NULL;
				m_pDestDlg->m_pAnnot = pAnnot;
				m_pDestDlg->m_pCmdTargetWnd = pPageView->GetContainView()->GetWnd();
				m_pDestDlg->m_pPageView = pPageView;
				m_pDestDlg->Create(CAmdEdt_SetDestDlg::IDD, pPageView->GetContainView()->GetWnd());
				m_pDestDlg->ShowWindow(SW_SHOW);
				m_pDestDlg->CenterWindow();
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
			int index = -1;
			iAmdEdt_PageView* pCurView = pPageView->GetDocument()->GetCurPageView(&index);
			if (pCurView == pPageView) {
				IPDF_Page* pPage = pCurView->GetPDPage();
				if (pPage) {
					void* page_handler = pPage->GetHandler();
					CAmdEdt_AnnotUndo_Create* pUndoItem = new CAmdEdt_AnnotUndo_Create(pPageView->GetDocument(), index,
						page_handler, pAnnot->GetAnnotHandler(), NULL);

					pPageView->GetDocument()->GetUndo()->AddItem(pUndoItem);
					if (m_pDestDlg) {
						m_pDestDlg->m_pAnnotUndoItem = pUndoItem;
					}
				}

			}
			pPageView->GetDocument()->SetChanged(TRUE);


			return pAnnot;
		}
	}
	return NULL;
}
int	CAmdEdt_SelTextTool::DoCommand(iAmdEdt_PageView* pPageView, UINT nCmd)
{
	CloseContextPane();
	iAmdEdt_PageContainView* pShowView = pPageView->GetContainView();
	if (NULL == pShowView) {
		return 0;
	}
	IPDF_PageText* pPageText = pPageView->GetPageText();
	if (NULL == pPageText) {
		return 0;
	}
	int iStart = -1;
	int iEnd = -1;
	pPageView->GetSelText(iStart, iEnd);
	if (iStart == -1 || iEnd == -1 || iEnd == iStart) {
		return 0;
	}
	int nRects = pPageText->CountSelectedCharBox(iStart, iEnd);
	CRgn rgn;
	for (int i = 0; i < nRects; i++) {
		CRect rcWin1;
		PDSDK_FloatRect rc;
		pPageText->GetSelectedCharBox(i, &rc);
		pPageView->PDFToView(rc, rcWin1);
		if (i == 0) {
			rcWin1.NormalizeRect();
			rgn.CreateRectRgn(rcWin1.left, rcWin1.bottom, rcWin1.right, rcWin1.top);
			continue;
		}

		CRgn rgn2;
		rgn2.CreateRectRgn(rcWin1.left, rcWin1.bottom, rcWin1.right, rcWin1.top);
		rgn.CombineRgn(&rgn, &rgn2, RGN_OR);

	}
	CRect rcBBox;
	rgn.GetRgnBox(&rcBBox);

	BOOL bAddBm = FALSE;
	int nAnnotType = 0;
	BOOL bShowPopup = FALSE;
	switch (nCmd)
	{
	case ID_EDIT_COPY:
		pShowView->GetWnd()->SendMessage(WM_COMMAND, ID_EDIT_COPY);
		break;
	case ID_EDIT_SELECT_ALL:
	{
		IPDF_PageText* pPageText = pPageView->GetPageText();
		if (NULL == pPageText) {
			return TRUE;
		}
		int nTexts = pPageText->CountChars();
		m_iStartChar = 0;
		m_iEndChar = nTexts - 1;
		pPageView->SetSelText(m_iStartChar, m_iEndChar, 1);
		break;
	}
	case ID_EDIT_CLEAR_ALL:
	{
		m_iStartChar = -1;
		m_iEndChar = -1;
		pPageView->SetSelText(m_iStartChar, m_iEndChar, 1);
		break;
	}

	case ID_SELECTTEXT_HILIGHT:
		nAnnotType = ANNOT_TYPE_HIGHLIGHT;
		break;
	case ID_SELECTTEXT_UNDERLINE:
		nAnnotType = ANNOT_TYPE_UNDERLINE;
		break;
	case ID_SELECTTEXT_STRIKEOUT:
		nAnnotType = ANNOT_TYPE_STRIKEOUT;
		break;
	case ID_SELECTTEXT_SQUIGGLY:
		nAnnotType = ANNOT_TYPE_SQUIGGLY;
	case ID_SELECTTEXT_NOTE:
		
		nAnnotType = ANNOT_TYPE_HIGHLIGHT;
		bShowPopup = TRUE;
		break;
	case ID_SELECTTEXT_CREATLINK:
		nAnnotType = ANNOT_TYPE_LINK;
		break;
	case ID_SELECTTEXT_ADDBOOKMAEK:
		bAddBm = TRUE;
		break;
	case ID_TRANSLATION:
	case ID_EXPLAIN:
	case ID_SUMMARY:
	{
		int nMode = m_pApp->GetTranslateMode();
		DoTranslate(pPageView, iStart, iEnd, TRANS_MODE_RIGHTPANEL == nMode);
		return 1;
	}
		
		break;
	default:
		break;
	}
	if (bAddBm) {
		CString cs = pPageText->GetSelectedChars(iStart, iEnd);
		if (!cs.IsEmpty()) {
			PDSDK_FloatRect rc;
			pPageView->ViewToPDF(rcBBox, rc);
			pPageView->AddBookmark(cs, rc.left, rc.top, pPageView->GetContainView()->GetZoomFactor());
		}
		
	}else if (nAnnotType > 0) {
		if (nAnnotType == ANNOT_TYPE_LINK) {
			
			
			 CreateLinkAnnot(pPageView, rcBBox);
			 return 1;
		}
		else {
			IPDF_Annot* pAnnot = _AddCommentAnnotBySelText(pPageView, nAnnotType);
			if (pAnnot) {
				pPageView->GetContainView()->OnAddAnnot(pPageView, pAnnot);
				iAmdEdt_AnnotHandler* p = m_pApp->GetAnnotHandlerByAnnotType(nAnnotType);
				if (p) {
					p->SetSelection(pPageView, pAnnot, TRUE);
				}
				if (bShowPopup) {
					pPageView->ShowPopupWnd(pAnnot, CPoint(0,0), TRUE);
				
				}
			}
			m_iStartChar = -1;
			m_iEndChar = -1;
			pPageView->SetSelText(m_iStartChar, m_iEndChar, 1);
			pPageView->GetContainView()->InvalidateView();
		}
	}

	return 0;
}
void CAmdEdt_SelTextTool::OnAppMinimized(iAmdEdt_PageView* pPageView)
{
	CloseContextPane();
	
}
void CAmdEdt_SelTextTool::OnDocDeActive(iAmdEdt_Document* pDoc) {
	CloseContextPane();
	
}

BOOL CAmdEdt_SelTextTool::GetSetenceAt(const CPoint& point, iAmdEdt_PageView* pPageView, int& iStartCaret, int& iEndCaret)
{
	if (NULL == pPageView) {
		return FALSE;
	}
	IPDF_LogicalStructAnalyser* pAnalyser = pPageView->GetLogicalStructAnalyser();
	if (NULL == pAnalyser) {
		return FALSE;
	}
	IPDF_PageText* pPageText = pPageView->GetPageText();
	if (NULL == pPageText) {
		return FALSE;
	}

	PDSDK_FloatPoint pt;
	pt.x = pt.y = -1;
	pPageView->ViewToPDF(point, pt);

	IPDF_Paragraph* pPara = pAnalyser->GetParagraph(&pt);
	if (NULL == pPara) {
		return FALSE;
	}
	int iEditCaret = pPara->GetCaretAt(&pt);
	if (iEditCaret >= 0) {
		int iStart = -1;
		int iEnd = -1;
		pPara->GetSentenceRange(iEditCaret, iStart, iEnd);
	
		if (iStart == iEnd) {
			return FALSE;
		}
		PDSDK_FloatPoint pt_start_top;
		pt_start_top.x = pt_start_top.y = -1;
		PDSDK_FloatPoint pt_start_bottom;
		pt_start_bottom.x = pt_start_bottom.y = -1;
		pPara->GetCaretPos(iStart, &pt_start_top, &pt_start_bottom);

		PDSDK_FloatPoint ptSelStart;
		ptSelStart.x = pt_start_top.x;
		ptSelStart.y = pt_start_bottom.y + (pt_start_top.y - pt_start_bottom.y) / 2.f;
		iStartCaret = pPageText->GetCaret(&ptSelStart, 8, 0);

		PDSDK_FloatPoint pt_end_top;
		pt_end_top.x = pt_end_top.y = -1;
		PDSDK_FloatPoint pt_end_bottom;
		pt_end_bottom.x = pt_end_bottom.y = -1;
		pPara->GetCaretPos(iEnd, &pt_end_top, &pt_end_bottom);

		PDSDK_FloatPoint ptSelEnd;
		ptSelEnd.x = pt_end_top.x;
		ptSelEnd.y = pt_end_bottom.y + (pt_end_top.y - pt_end_bottom.y) / 2.f;
		iEndCaret = pPageText->GetCaret(&ptSelEnd, 8, 0);
		return TRUE;
	}
	return FALSE;
}
BOOL CAmdEdt_SelTextTool::GetParaAt(const CPoint& point, iAmdEdt_PageView* pPageView, int& iStartCaret, int& iEndCaret)
{
	if (NULL == pPageView) {
		return FALSE;
	}
	IPDF_PageText* pPageText = pPageView->GetPageText();
	if (NULL == pPageText) {
		return FALSE;
	}
	IPDF_LogicalStructAnalyser* pAnalyser = pPageView->GetLogicalStructAnalyser();
	if (NULL == pAnalyser) {
		return FALSE;
	}
	PDSDK_FloatPoint pt;
	pt.x = pt.y = -1;
	pPageView->ViewToPDF(point, pt);

	IPDF_Paragraph* pPara = pAnalyser->GetParagraph(&pt);
	if (NULL == pPara) {
		return FALSE;
	}
	int iEditCaret = pPara->GetCaretAt(&pt);
	if (iEditCaret >= 0) {
		int iStart = 0;
		int iEnd = pPara->CountCarets() - 1;
		pPara->GetInnerParaRange(iEditCaret, iStart, iEnd);

		PDSDK_FloatPoint pt_start_top;
		pt_start_top.x = pt_start_top.y = -1;
		PDSDK_FloatPoint pt_start_bottom;
		pt_start_bottom.x = pt_start_bottom.y = -1;
		pPara->GetCaretPos(iStart, &pt_start_top, &pt_start_bottom);

		PDSDK_FloatPoint ptSelStart;
		ptSelStart.x = pt_start_top.x;
		ptSelStart.y = pt_start_bottom.y + (pt_start_top.y - pt_start_bottom.y) / 2.f;
		iStartCaret = pPageText->GetCaret(&ptSelStart, 8, 8);

		PDSDK_FloatPoint pt_end_top;
		pt_end_top.x = pt_end_top.y = -1;
		PDSDK_FloatPoint pt_end_bottom;
		pt_end_bottom.x = pt_end_bottom.y = -1;
		pPara->GetCaretPos(iEnd, &pt_end_top, &pt_end_bottom);

		PDSDK_FloatPoint ptSelEnd;
		ptSelEnd.x = pt_end_top.x;
		ptSelEnd.y = pt_end_bottom.y + (pt_end_top.y - pt_end_bottom.y) / 2.f;
		iEndCaret = pPageText->GetCaret(&ptSelEnd, 8, 8);
		return TRUE;
	}
	return FALSE;
}

void CAmdEdt_SelTextTool::ShowContextPane(iAmdEdt_Tool* pTool, iAmdEdt_PageView* pPageView, const CPoint& point) {
	CloseContextPane();
	CStringA csName = m_pApp->GetCurTool()->GetName();
	if (0 != csName.Compare(TNAME_HAND)) {
		return;
	}
	IPDF_PageText* pPageText = pPageView->GetPageText();
	if (NULL == pPageText) {
		return;
	}

	CWnd* pParent = pPageView->GetContainView()->GetWnd();
	m_pTextContextPane = new CSelTextToolPane(pParent);
	m_pTextContextPane->Init(pPageView, this);

	int w, h;
	m_pTextContextPane->CalcSize(w, h);
	m_pTextContextPane->Create(NULL, NULL, WS_CHILD | WS_CLIPCHILDREN,
		CRect(0, 0, w, h), pParent, 0);

	
	int iStart = -1;
	int iEnd = -1;
	pPageView->GetSelText(iStart, iEnd);
	if (iStart == -1 || iEnd == -1 || iEnd == iStart) {
		return;
	}
	int nRects = pPageText->CountSelectedCharBox(iStart, iEnd);
	
	CRgn rgn;
	for (int i = 0; i < nRects; i++) {
		CRect rcWin1;
		PDSDK_FloatRect rc;
		pPageText->GetSelectedCharBox(i, &rc);
		pPageView->PDFToView(rc, rcWin1);
		if (i == 0) {
			rcWin1.NormalizeRect();
			rgn.CreateRectRgn(rcWin1.left, rcWin1.bottom, rcWin1.right, rcWin1.top);
			continue;
		}
		
		CRgn rgn2;
		rgn2.CreateRectRgn(rcWin1.left, rcWin1.bottom, rcWin1.right, rcWin1.top);
		rgn.CombineRgn(&rgn, &rgn2, RGN_OR);
		
	}
	CRect rcBBox;
	rgn.GetRgnBox(&rcBBox);
	CRect rcClient;
	pPageView->GetContainView()->GetWnd()->GetClientRect(&rcClient);
	CRect rcPane;
	m_pTextContextPane->GetWindowRect(&rcPane);
	CRect rcNew = PlacePaneNearSelection(rcBBox, point, rcPane.Size(), rcClient, 10);
	m_pTextContextPane->MoveWindow(&rcNew);
	m_pTextContextPane->BuildBackground();
	m_pTextContextPane->ShowWindow(SW_SHOW);
	m_pTextContextPane->UpdateWindow();
}
void CAmdEdt_SelTextTool::CloseContextPane()
{
	if (m_pTextContextPane) {
		m_pTextContextPane->DestroyWindow();
		delete m_pTextContextPane;
		m_pTextContextPane = NULL;
	}
}

void CAmdEdt_SelTextTool::DoTranslate(iAmdEdt_PageView* pPageView, int iStart, int iEnd, BOOL bShowRightPane) {
	pPageView->GetContainView()->ShowTranslatePane(pPageView);
}


