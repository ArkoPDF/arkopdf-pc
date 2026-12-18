#include "pch.h"
#include "annot_undo.h"

#include "../internalSDK/iAmdEdt_PageView.h"
#include "module_annots.h"
#include "handler_baseannot.h"
#include "tool_freetext.h"
#include "../AmindPDF.h"
#include "../PDSDK/include/ipdf_annots.h"

CAmdEdt_AnnotUndo_Create::CAmdEdt_AnnotUndo_Create(iAmdEdt_Document* pAmdDoc, int iPage, 
	void* pPageDict, void* pAnnotDict, void* pPopupDict)
{
	m_pAmdDoc = pAmdDoc;
	m_iPage = iPage;
	m_pPageDict = pPageDict;
	m_pAnnotDict = pAnnotDict;
	m_pPopupDict = pPopupDict;
}
CAmdEdt_AnnotUndo_Create::~CAmdEdt_AnnotUndo_Create()
{

}

void CAmdEdt_AnnotUndo_Create::Release()
{
	delete this;
}
CString	CAmdEdt_AnnotUndo_Create::GetDescr() {
	return m_csDesc;
}
void CAmdEdt_AnnotUndo_Create::Undo()
{
	if (NULL == m_pAmdDoc || NULL == m_pPageDict || NULL == m_pAnnotDict) {
		return;
	}
	iAmdEdt_PageView* pPageView = m_pAmdDoc->GetPageView(m_iPage);
	if (pPageView) {
		IPDF_Page* pPage = pPageView->GetPDPage();
		if (pPage) {
			void* pPageDict = pPage->GetHandler();
			if (pPageDict != m_pPageDict) {
				iAmdEdt_PageView* pView = m_pAmdDoc->FindPageView(m_pPageDict);
				if (pView) {
					pPage = pView->GetPDPage();
				}
			}
			
			if (pPage) {
				IPDF_AnnotList* pAnnots = pPage->LoadAnnotList();
				if (pAnnots) {
					
					if (m_pPopupDict) {
						IPDF_Annot* p = pAnnots->GetAnnotByAnnotHandler(m_pAnnotDict);
						if (p) {
							pPageView->ShowPopupWnd(p, CPoint(0, 0), FALSE);
						}
						pAnnots->RemoveAnnotByAnnotHandler(m_pPopupDict);
						
					}
					IPDF_Annot* pDelAnnot = pAnnots->GetAnnotByAnnotHandler(m_pAnnotDict);
					if (pDelAnnot) {
						pPageView->GetContainView()->OnDelAnnot(pPageView, pDelAnnot);
					}

					pAnnots->RemoveAnnotByAnnotHandler(m_pAnnotDict);
					
					m_pAmdDoc->ClearSelection();
					
				}
				pPageView->GetContainView()->InvalidateView();
			}
		}

		
	}
}
void CAmdEdt_AnnotUndo_Create::Redo()
{
	if (NULL == m_pAmdDoc || NULL == m_pPageDict || NULL == m_pAnnotDict) {
		return;
	}
	iAmdEdt_PageView* pPageView = m_pAmdDoc->GetPageView(m_iPage);
	iAmdEdt_PageView* pFindPageView = pPageView;
	if (pPageView) {
		IPDF_Page* pPage = pPageView->GetPDPage();
		if (pPage) {
			void* pPageDict = pPage->GetHandler();
			if (pPageDict != m_pPageDict) {
				iAmdEdt_PageView* pView = m_pAmdDoc->FindPageView(m_pPageDict);
				if (pView) {
					pPage = pView->GetPDPage();
					pFindPageView = pView;
				}
			}

			
			if (pPage) {
				IPDF_AnnotList* pAnnots = pPage->LoadAnnotList();
				if (pAnnots) {
					int nCount = pAnnots->Count();
					IPDF_Annot* pNewAnnot = pAnnots->AddAnnotByHandler(nCount, m_pAnnotDict);
					if (m_pPopupDict) {
						pAnnots->AddAnnotByHandler(nCount + 1, m_pPopupDict);
					}
					if (pNewAnnot) {
						m_pAmdDoc->ClearSelection();
						CStringA csSubType = CAmdEdt_BaseAnnotSelectionHandler::GenerateSelectionSubType(pNewAnnot->GetType());
						CAmdEdt_AnnotHandlerParam param(pNewAnnot, pFindPageView);
						param.SetSelType(csSubType);
						m_pAmdDoc->AddSelection(&param);

						pPageView->GetContainView()->OnAddAnnot(pPageView, pNewAnnot);
					}
				}
				pPageView->GetContainView()->InvalidateView();
			}
		}
	}
}




CAmdEdt_AnnotUndo_Delete::CAmdEdt_AnnotUndo_Delete(iAmdEdt_Document* pAmdDoc, int iPage,
	void* pPageDict, void* pAnnotDict, void* pPopupDict) : CAmdEdt_AnnotUndo_Create(pAmdDoc, iPage,
		pPageDict, pAnnotDict, pPopupDict) {

}
CAmdEdt_AnnotUndo_Delete::~CAmdEdt_AnnotUndo_Delete()
{

}

void CAmdEdt_AnnotUndo_Delete::Release() {
	delete this;
}
void CAmdEdt_AnnotUndo_Delete::Undo()
{
	CAmdEdt_AnnotUndo_Create::Redo();
}
void CAmdEdt_AnnotUndo_Delete::Redo()
{
	CAmdEdt_AnnotUndo_Create::Undo();
}




CAmdEdt_AnnotUndo_Move::CAmdEdt_AnnotUndo_Move(iAmdEdt_Document* pAmdDoc, int iPage,
	void* pPageDict, void* pAnnotDict, void* pPopupDict) : CAmdEdt_AnnotUndo_Create(pAmdDoc, iPage,
		pPageDict, pAnnotDict, pPopupDict) {

	m_dx = 0;
	m_dy = 0;
}
CAmdEdt_AnnotUndo_Move::~CAmdEdt_AnnotUndo_Move()
{

}

void CAmdEdt_AnnotUndo_Move::Release() {
	delete this;
}
void CAmdEdt_AnnotUndo_Move::Undo()
{
	if (NULL == m_pAmdDoc || NULL == m_pPageDict || NULL == m_pAnnotDict) {
		return;
	}
	iAmdEdt_PageView* pPageView = m_pAmdDoc->GetPageView(m_iPage);
	if (pPageView) {
		IPDF_Page* pPage = pPageView->GetPDPage();
		if (pPage) {
			void* pPageDict = pPage->GetHandler();
			if (pPageDict != m_pPageDict) {
				iAmdEdt_PageView* pView = m_pAmdDoc->FindPageView(m_pPageDict);
				if (pView) {
					pPage = pView->GetPDPage();
				}
			}
			
			if (pPage) {
				IPDF_AnnotList* pAnnots = pPage->LoadAnnotList();
				if (pAnnots) {
					IPDF_Annot* pAnnot = pAnnots->GetAnnotByAnnotHandler(m_pAnnotDict);
					if (m_dx != 0.f || m_dy != 0.f) {
						pAnnot->Move(-m_dx, -m_dy);
					}
					

				}
				pPageView->GetContainView()->InvalidateView();
			}
		}


	}
}
void CAmdEdt_AnnotUndo_Move::Redo()
{
	if (NULL == m_pAmdDoc || NULL == m_pPageDict || NULL == m_pAnnotDict) {
		return;
	}
	iAmdEdt_PageView* pPageView = m_pAmdDoc->GetPageView(m_iPage);
	if (pPageView) {
		IPDF_Page* pPage = pPageView->GetPDPage();
		if (pPage) {
			void* pPageDict = pPage->GetHandler();
			if (pPageDict != m_pPageDict) {
				iAmdEdt_PageView* pView = m_pAmdDoc->FindPageView(m_pPageDict);
				if (pView) {
					pPage = pView->GetPDPage();
				}
			}
			if (pPage) {
				IPDF_AnnotList* pAnnots = pPage->LoadAnnotList();
				if (pAnnots) {
					IPDF_Annot* pAnnot = pAnnots->GetAnnotByAnnotHandler(m_pAnnotDict);
					if (m_dx != 0.f || m_dy != 0.f) {
						pAnnot->Move(m_dx, m_dy);
					}
					

				}
				pPageView->GetContainView()->InvalidateView();
			}
		}
	}
}




CAmdEdt_AnnotUndo_Resize::CAmdEdt_AnnotUndo_Resize(iAmdEdt_Document* pAmdDoc, int iPage, 
	void* pPageDict, void* pAnnotDict, void* pPopupDict) :
	CAmdEdt_AnnotUndo_Create(pAmdDoc, iPage,
	pPageDict, pAnnotDict, pPopupDict)
{
	m_nPoints = 0;
	m_pOldPoints = NULL;
	m_pCurPoints = NULL;
}
CAmdEdt_AnnotUndo_Resize::~CAmdEdt_AnnotUndo_Resize()
{
	if (m_pOldPoints) {
		free(m_pOldPoints);
	}

	if (m_pCurPoints) {
		free(m_pCurPoints);
	}
}

void CAmdEdt_AnnotUndo_Resize::Release()
{
	delete this;
}
void CAmdEdt_AnnotUndo_Resize::Undo()
{
	if (NULL == m_pAmdDoc || NULL == m_pPageDict || NULL == m_pAnnotDict) {
		return;
	}
	iAmdEdt_PageView* pPageView = m_pAmdDoc->GetPageView(m_iPage);
	if (pPageView) {
		IPDF_Page* pPage = pPageView->GetPDPage();
		if (pPage) {
			void* pPageDict = pPage->GetHandler();
			if (pPageDict != m_pPageDict) {
				iAmdEdt_PageView* pView = m_pAmdDoc->FindPageView(m_pPageDict);
				if (pView) {
					pPage = pView->GetPDPage();
				}
			}
			if (pPage) {
				IPDF_AnnotList* pAnnots = pPage->LoadAnnotList();
				if (pAnnots) {
					IPDF_Annot* pAnnot = pAnnots->GetAnnotByAnnotHandler(m_pAnnotDict);
					if (m_nPoints > 0 && m_pOldPoints) {
						pAnnot->SetPoints(m_pOldPoints, m_nPoints);
					}

				}
				pPageView->GetContainView()->InvalidateView();
			}
		}
	}
}
void CAmdEdt_AnnotUndo_Resize::Redo()
{
	if (NULL == m_pAmdDoc || NULL == m_pPageDict || NULL == m_pAnnotDict) {
		return;
	}
	iAmdEdt_PageView* pPageView = m_pAmdDoc->GetPageView(m_iPage);
	if (pPageView) {
		IPDF_Page* pPage = pPageView->GetPDPage();
		if (pPage) {
			void* pPageDict = pPage->GetHandler();
			if (pPageDict != m_pPageDict) {
				iAmdEdt_PageView* pView = m_pAmdDoc->FindPageView(m_pPageDict);
				if (pView) {
					pPage = pView->GetPDPage();
				}
			}
			if (pPage) {
				IPDF_AnnotList* pAnnots = pPage->LoadAnnotList();
				if (pAnnots) {
					IPDF_Annot* pAnnot = pAnnots->GetAnnotByAnnotHandler(m_pAnnotDict);
					if (m_nPoints > 0 && m_pCurPoints) {
						pAnnot->SetPoints(m_pCurPoints, m_nPoints);
					}
					

				}
				pPageView->GetContainView()->InvalidateView();
			}
		}
	}
}



CAmdEdt_AnnotUndo_SetBorderWidth::CAmdEdt_AnnotUndo_SetBorderWidth(iAmdEdt_Document* pAmdDoc, int iPage, void* pPageDict, void* pAnnotDict, void* pPopupDict) :
	CAmdEdt_AnnotUndo_Create(pAmdDoc, iPage,
		pPageDict, pAnnotDict, pPopupDict)
{
	m_nAnnotType = ANNOT_TYPE_UNKNOW;
	m_fOldWidth = 0;
	m_fCurWidth = 0;
}
CAmdEdt_AnnotUndo_SetBorderWidth::~CAmdEdt_AnnotUndo_SetBorderWidth()
{

}

void CAmdEdt_AnnotUndo_SetBorderWidth::Release() { delete this; }
void CAmdEdt_AnnotUndo_SetBorderWidth::Undo()
{
	if (NULL == m_pAmdDoc || NULL == m_pPageDict || NULL == m_pAnnotDict) {
		return;
	}
	iAmdEdt_PageView* pPageView = m_pAmdDoc->GetPageView(m_iPage);
	if (pPageView) {
		IPDF_Page* pPage = pPageView->GetPDPage();
		if (pPage) {
			void* pPageDict = pPage->GetHandler();
			if (pPageDict != m_pPageDict) {
				iAmdEdt_PageView* pView = m_pAmdDoc->FindPageView(m_pPageDict);
				if (pView) {
					pPage = pView->GetPDPage();
				}
			}
			if (pPage) {
				IPDF_AnnotList* pAnnots = pPage->LoadAnnotList();
				if (pAnnots) {
					IPDF_Annot* pAnnot = pAnnots->GetAnnotByAnnotHandler(m_pAnnotDict);
					switch (m_nAnnotType) {
					case ANNOT_TYPE_LINE:
					case ANNOT_TYPE_SQUARE:
					case ANNOT_TYPE_CIRCLE:
					case ANNOT_TYPE_POLYGON:
					case ANNOT_TYPE_POLYLINE:
					case ANNOT_TYPE_INK:
					{
						pAnnot->SetBorderWidth(m_fOldWidth);
						pAnnot->GenerateAppearance();
						if (pPageView) {
							pPageView->GetContainView()->InvalidateView();
						}
					}
					break;
					default:
						break;
					}

				}
			}
		}
	}
	
}
void CAmdEdt_AnnotUndo_SetBorderWidth::Redo()
{
	if (NULL == m_pAmdDoc || NULL == m_pPageDict || NULL == m_pAnnotDict) {
		return;
	}
	iAmdEdt_PageView* pPageView = m_pAmdDoc->GetPageView(m_iPage);
	if (pPageView) {
		IPDF_Page* pPage = pPageView->GetPDPage();
		if (pPage) {
			void* pPageDict = pPage->GetHandler();
			if (pPageDict != m_pPageDict) {
				iAmdEdt_PageView* pView = m_pAmdDoc->FindPageView(m_pPageDict);
				if (pView) {
					pPage = pView->GetPDPage();
				}
			}
			if (pPage) {
				IPDF_AnnotList* pAnnots = pPage->LoadAnnotList();
				if (pAnnots) {
					IPDF_Annot* pAnnot = pAnnots->GetAnnotByAnnotHandler(m_pAnnotDict);
					switch (m_nAnnotType) {
					case ANNOT_TYPE_LINE:
					case ANNOT_TYPE_SQUARE:
					case ANNOT_TYPE_CIRCLE:
					case ANNOT_TYPE_POLYGON:
					case ANNOT_TYPE_POLYLINE:
					case ANNOT_TYPE_INK:
					{
						pAnnot->SetBorderWidth(m_fCurWidth);
						pAnnot->GenerateAppearance();
						if (pPageView) {
							pPageView->GetContainView()->InvalidateView();
						}
					}
					break;
					default:
						break;
					}

				}
			}
		}
	}
}

CAmdEdt_AnnotUndo_SetBorderColor::CAmdEdt_AnnotUndo_SetBorderColor(iAmdEdt_Document* pAmdDoc, int iPage, void* pPageDict, void* pAnnotDict, void* pPopupDict) :
	CAmdEdt_AnnotUndo_Create(pAmdDoc, iPage,
		pPageDict, pAnnotDict, pPopupDict)
{

}
CAmdEdt_AnnotUndo_SetBorderColor::~CAmdEdt_AnnotUndo_SetBorderColor() {}

void CAmdEdt_AnnotUndo_SetBorderColor::Release() { delete this; }
void CAmdEdt_AnnotUndo_SetBorderColor::Undo()
{
	if (NULL == m_pAmdDoc || NULL == m_pPageDict || NULL == m_pAnnotDict) {
		return;
	}
	iAmdEdt_PageView* pPageView = m_pAmdDoc->GetPageView(m_iPage);
	if (pPageView) {
		IPDF_Page* pPage = pPageView->GetPDPage();
		if (pPage) {
			void* pPageDict = pPage->GetHandler();
			if (pPageDict != m_pPageDict) {
				iAmdEdt_PageView* pView = m_pAmdDoc->FindPageView(m_pPageDict);
				if (pView) {
					pPage = pView->GetPDPage();
				}
			}
			if (pPage) {
				IPDF_AnnotList* pAnnots = pPage->LoadAnnotList();
				if (pAnnots) {
					IPDF_Annot* pAnnot = pAnnots->GetAnnotByAnnotHandler(m_pAnnotDict);
					switch (m_nAnnotType) {
					case ANNOT_TYPE_LINE:
					case ANNOT_TYPE_SQUARE:
					case ANNOT_TYPE_CIRCLE:
					case ANNOT_TYPE_POLYGON:
					case ANNOT_TYPE_POLYLINE:
					case ANNOT_TYPE_INK:
					{
						pAnnot->SetColor(m_clrOld);
						pAnnot->GenerateAppearance();
						if (pPageView) {
							pPageView->GetContainView()->InvalidateView();
						}
					}
					break;
					default:
						break;
					}

				}
			}
		}
	}
}
void CAmdEdt_AnnotUndo_SetBorderColor::Redo()
{
	if (NULL == m_pAmdDoc || NULL == m_pPageDict || NULL == m_pAnnotDict) {
		return;
	}
	iAmdEdt_PageView* pPageView = m_pAmdDoc->GetPageView(m_iPage);
	if (pPageView) {
		IPDF_Page* pPage = pPageView->GetPDPage();
		if (pPage) {
			void* pPageDict = pPage->GetHandler();
			if (pPageDict != m_pPageDict) {
				iAmdEdt_PageView* pView = m_pAmdDoc->FindPageView(m_pPageDict);
				if (pView) {
					pPage = pView->GetPDPage();
				}
			}
			if (pPage) {
				IPDF_AnnotList* pAnnots = pPage->LoadAnnotList();
				if (pAnnots) {
					IPDF_Annot* pAnnot = pAnnots->GetAnnotByAnnotHandler(m_pAnnotDict);
					switch (m_nAnnotType) {
					case ANNOT_TYPE_LINE:
					case ANNOT_TYPE_SQUARE:
					case ANNOT_TYPE_CIRCLE:
					case ANNOT_TYPE_POLYGON:
					case ANNOT_TYPE_POLYLINE:
					case ANNOT_TYPE_INK:
					{
						pAnnot->SetColor(m_clrCur);
						pAnnot->GenerateAppearance();
						if (pPageView) {
							pPageView->GetContainView()->InvalidateView();
						}
					}
					break;
					default:
						break;
					}

				}
			}
		}
	}
}


CAmdEdt_AnnotUndo_SetFillColor::CAmdEdt_AnnotUndo_SetFillColor(iAmdEdt_Document* pAmdDoc, int iPage, void* pPageDict, void* pAnnotDict, void* pPopupDict) :
	CAmdEdt_AnnotUndo_SetBorderColor(pAmdDoc, iPage,
		pPageDict, pAnnotDict, pPopupDict)
{

}
CAmdEdt_AnnotUndo_SetFillColor::~CAmdEdt_AnnotUndo_SetFillColor()
{

}

void CAmdEdt_AnnotUndo_SetFillColor::Release() { delete this; }
void CAmdEdt_AnnotUndo_SetFillColor::Undo() 
{
	if (NULL == m_pAmdDoc || NULL == m_pPageDict || NULL == m_pAnnotDict) {
		return;
	}
	iAmdEdt_PageView* pPageView = m_pAmdDoc->GetPageView(m_iPage);
	if (pPageView) {
		IPDF_Page* pPage = pPageView->GetPDPage();
		if (pPage) {
			void* pPageDict = pPage->GetHandler();
			if (pPageDict != m_pPageDict) {
				iAmdEdt_PageView* pView = m_pAmdDoc->FindPageView(m_pPageDict);
				if (pView) {
					pPage = pView->GetPDPage();
				}
			}
			if (pPage) {
				IPDF_AnnotList* pAnnots = pPage->LoadAnnotList();
				if (pAnnots) {
					IPDF_Annot* pAnnot = pAnnots->GetAnnotByAnnotHandler(m_pAnnotDict);
					switch (m_nAnnotType) {
					case ANNOT_TYPE_SQUARE:
					case ANNOT_TYPE_CIRCLE:
					case ANNOT_TYPE_POLYGON:
					{
						pAnnot->SetFillColor(m_clrOld);
						pAnnot->GenerateAppearance();
						if (pPageView) {
							pPageView->GetContainView()->InvalidateView();
						}
					}
					break;
					case ANNOT_TYPE_HIGHLIGHT:
					case ANNOT_TYPE_UNDERLINE:
					case ANNOT_TYPE_SQUIGGLY:
					case ANNOT_TYPE_STRIKEOUT:
					case ANNOT_TYPE_CARET:
					{
						pAnnot->SetColor(m_clrOld);
						pAnnot->GenerateAppearance();
						if (pPageView) {
							pPageView->GetContainView()->InvalidateView();
						}
					}
					break;
					default:
						break;
					}

				}
			}
		}
	}
}
void CAmdEdt_AnnotUndo_SetFillColor::Redo() 
{
	if (NULL == m_pAmdDoc || NULL == m_pPageDict || NULL == m_pAnnotDict) {
		return;
	}
	iAmdEdt_PageView* pPageView = m_pAmdDoc->GetPageView(m_iPage);
	if (pPageView) {
		IPDF_Page* pPage = pPageView->GetPDPage();
		if (pPage) {
			void* pPageDict = pPage->GetHandler();
			if (pPageDict != m_pPageDict) {
				iAmdEdt_PageView* pView = m_pAmdDoc->FindPageView(m_pPageDict);
				if (pView) {
					pPage = pView->GetPDPage();
				}
			}
			if (pPage) {
				IPDF_AnnotList* pAnnots = pPage->LoadAnnotList();
				if (pAnnots) {
					IPDF_Annot* pAnnot = pAnnots->GetAnnotByAnnotHandler(m_pAnnotDict);
					switch (m_nAnnotType) {
					case ANNOT_TYPE_SQUARE:
					case ANNOT_TYPE_CIRCLE:
					case ANNOT_TYPE_POLYGON:
					{
						pAnnot->SetFillColor(m_clrCur);
						pAnnot->GenerateAppearance();
						if (pPageView) {
							pPageView->GetContainView()->InvalidateView();
						}
					}
					break;
					case ANNOT_TYPE_HIGHLIGHT:
					case ANNOT_TYPE_UNDERLINE:
					case ANNOT_TYPE_SQUIGGLY:
					case ANNOT_TYPE_STRIKEOUT:
					case ANNOT_TYPE_CARET:
					{
						pAnnot->SetColor(m_clrCur);
						pAnnot->GenerateAppearance();
						if (pPageView) {
							pPageView->GetContainView()->InvalidateView();
						}
					}
					break;
					default:
						break;
					}
				}
			}
		}
	}
}










static iAmdEdt_PageView* _FreeTextUndo_PageView(iAmdEdt_Document* pAmdDoc, int iPage, void* pPageDict)
{
	if (NULL == pAmdDoc) {
		return NULL;
	}
	iAmdEdt_PageView* pPageView = pAmdDoc->GetPageView(iPage);
	if (NULL == pPageView) {
		return NULL;
	}
	IPDF_Page* pPage = pPageView->GetPDPage();
	if (pPage && pPage->GetHandler() != pPageDict) {
		iAmdEdt_PageView* pView = pAmdDoc->FindPageView(pPageDict);
		if (pView) {
			pPageView = pView;
		}
	}
	return pPageView;
}

static IPDF_Annot* _FreeTextUndo_FindAnnot(iAmdEdt_PageView* pPageView, void* pAnnotDict)
{
	if (NULL == pPageView || NULL == pAnnotDict) {
		return NULL;
	}
	IPDF_Page* pPage = pPageView->GetPDPage();
	if (NULL == pPage) {
		return NULL;
	}
	IPDF_AnnotList* pList = pPage->LoadAnnotList();
	if (NULL == pList) {
		return NULL;
	}
	return pList->GetAnnotByAnnotHandler(pAnnotDict);
}


static void _FreeTextUndo_NotifyTool(int iCaret)
{
	CAmdEdt_FreeTextTool* pFT = AmdEdt_AsFreeTextTool(theApp.GetCurTool());
	if (pFT) {
		pFT->SetPendingCaret(iCaret);
	}
}



CAmdEdt_AnnotUndo_FreeTextText::CAmdEdt_AnnotUndo_FreeTextText(iAmdEdt_Document* pAmdDoc, int iPage,
	void* pPageDict, void* pAnnotDict, void* pStateBefore, void* pStateAfter)
	: CAmdEdt_AnnotUndo_Create(pAmdDoc, iPage, pPageDict, pAnnotDict, NULL)
{
	m_pStateBefore = pStateBefore;
	m_pStateAfter = pStateAfter;
	m_iCaretBefore = 0;
	m_iCaretAfter = 0;
	m_csDesc = L"Edit FreeText";
}
CAmdEdt_AnnotUndo_FreeTextText::~CAmdEdt_AnnotUndo_FreeTextText()
{
	if (m_pStateBefore) {
		PDSDK_ReleaseFreeTextState(m_pStateBefore);
		m_pStateBefore = NULL;
	}
	if (m_pStateAfter) {
		PDSDK_ReleaseFreeTextState(m_pStateAfter);
		m_pStateAfter = NULL;
	}
}
void CAmdEdt_AnnotUndo_FreeTextText::Release() { delete this; }
CString CAmdEdt_AnnotUndo_FreeTextText::GetDescr() { return m_csDesc; }
void CAmdEdt_AnnotUndo_FreeTextText::Undo() { Apply(m_pStateBefore, m_iCaretBefore); }
void CAmdEdt_AnnotUndo_FreeTextText::Redo() { Apply(m_pStateAfter, m_iCaretAfter); }
void CAmdEdt_AnnotUndo_FreeTextText::Apply(void* pState, int iCaret)
{
	iAmdEdt_PageView* pPageView = _FreeTextUndo_PageView(m_pAmdDoc, m_iPage, m_pPageDict);
	IPDF_Annot* pAnnot = _FreeTextUndo_FindAnnot(pPageView, m_pAnnotDict);
	if (NULL == pAnnot) {
		return;			
	}
	
	pAnnot->RestoreFreeTextState(pState);
	_FreeTextUndo_NotifyTool(iCaret);
	pPageView->GetContainView()->InvalidateView();
}



CAmdEdt_AnnotUndo_FreeTextStyle::CAmdEdt_AnnotUndo_FreeTextStyle(iAmdEdt_Document* pAmdDoc, int iPage,
	void* pPageDict, void* pAnnotDict, void* pStateBefore, void* pStateAfter)
	: CAmdEdt_AnnotUndo_Create(pAmdDoc, iPage, pPageDict, pAnnotDict, NULL)
{
	m_pStateBefore = pStateBefore;
	m_pStateAfter = pStateAfter;
	m_bColor = FALSE; m_clrOld = m_clrCur = 0;
	m_bFill = FALSE; m_clrFillOld = m_clrFillCur = (unsigned int)-1;
	m_bOpacity = FALSE; m_fOpOld = m_fOpCur = 1.f;
	m_bWidth = FALSE; m_nWidthOld = m_nWidthCur = 1;
	m_csDesc = L"Edit FreeText Style";
}
CAmdEdt_AnnotUndo_FreeTextStyle::~CAmdEdt_AnnotUndo_FreeTextStyle()
{
	if (m_pStateBefore) {
		PDSDK_ReleaseFreeTextState(m_pStateBefore);
		m_pStateBefore = NULL;
	}
	if (m_pStateAfter) {
		PDSDK_ReleaseFreeTextState(m_pStateAfter);
		m_pStateAfter = NULL;
	}
}
void CAmdEdt_AnnotUndo_FreeTextStyle::Release() { delete this; }
CString CAmdEdt_AnnotUndo_FreeTextStyle::GetDescr() { return m_csDesc; }
void CAmdEdt_AnnotUndo_FreeTextStyle::Undo()
{
	Apply(m_pStateBefore, m_bColor, m_clrOld, m_bFill, m_clrFillOld, m_bOpacity, m_fOpOld,
		m_bWidth, m_nWidthOld);
}
void CAmdEdt_AnnotUndo_FreeTextStyle::Redo()
{
	Apply(m_pStateAfter, m_bColor, m_clrCur, m_bFill, m_clrFillCur, m_bOpacity, m_fOpCur,
		m_bWidth, m_nWidthCur);
}
void CAmdEdt_AnnotUndo_FreeTextStyle::Apply(void* pState, BOOL bColor, unsigned int clr,
	BOOL bFill, unsigned int clrFill, BOOL bOpacity, float fOp,
	BOOL bWidth, int nWidth)
{
	iAmdEdt_PageView* pPageView = _FreeTextUndo_PageView(m_pAmdDoc, m_iPage, m_pPageDict);
	IPDF_Annot* pAnnot = _FreeTextUndo_FindAnnot(pPageView, m_pAnnotDict);
	if (NULL == pAnnot) {
		return;
	}
	if (bColor) pAnnot->SetColor(clr);
	if (bFill) pAnnot->SetFillColor(clrFill);
	if (bOpacity) pAnnot->SetOpacity(fOp);
	if (bWidth) pAnnot->SetBorderWidth(nWidth);		
	if (pState) pAnnot->RestoreFreeTextState(pState);
	else pAnnot->GenerateAppearance();
	_FreeTextUndo_NotifyTool(0);
	if (pPageView) pPageView->GetContainView()->InvalidateView();
}



CAmdEdt_AnnotUndo_FreeTextGeometry::CAmdEdt_AnnotUndo_FreeTextGeometry(iAmdEdt_Document* pAmdDoc, int iPage,
	void* pPageDict, void* pAnnotDict, const CString& csDescr)
	: CAmdEdt_AnnotUndo_Create(pAmdDoc, iPage, pPageDict, pAnnotDict, NULL)
{
	m_bHasCallout = FALSE;
	m_ptCLBefore.x = m_ptCLBefore.y = 0.f;
	m_ptCLAfter.x = m_ptCLAfter.y = 0.f;
	m_csDesc = csDescr;
}
CAmdEdt_AnnotUndo_FreeTextGeometry::~CAmdEdt_AnnotUndo_FreeTextGeometry()
{
}
void CAmdEdt_AnnotUndo_FreeTextGeometry::Release() { delete this; }
CString CAmdEdt_AnnotUndo_FreeTextGeometry::GetDescr() { return m_csDesc; }
void CAmdEdt_AnnotUndo_FreeTextGeometry::Undo() { Apply(m_rcBefore, m_ptCLBefore); }
void CAmdEdt_AnnotUndo_FreeTextGeometry::Redo() { Apply(m_rcAfter, m_ptCLAfter); }
void CAmdEdt_AnnotUndo_FreeTextGeometry::Apply(const PDSDK_FloatRect& rc, const PDSDK_FloatPoint& ptCL)
{
	iAmdEdt_PageView* pPageView = _FreeTextUndo_PageView(m_pAmdDoc, m_iPage, m_pPageDict);
	IPDF_Annot* pAnnot = _FreeTextUndo_FindAnnot(pPageView, m_pAnnotDict);
	if (NULL == pAnnot) {
		return;
	}
	
	if (m_bHasCallout) {
		pAnnot->SetCalloutPoint(ptCL.x, ptCL.y);
	}
	pAnnot->SetTextRect(&rc);
	pPageView->GetContainView()->InvalidateView();
}

