#include "pch.h"
#include "editcontent_undo.h"
#include "module_editconten.h"
#include "../PDSDK/include/ipdf_paragraph.h"




static void _MarkPageObjModified(iAmdEdt_PageView* pPageView)
{
	if (pPageView) {
		pPageView->SetModifyFlags(pPageView->GetModifyFlags() | PAGE_MODIFY_PAGEOBJ);
	}
}

CAmdEdt_PageObjUndo_Create::CAmdEdt_PageObjUndo_Create(iAmdEdt_Document* pAmdDoc, int iPage, int iObj, IPDF_PageObject* pCreatedObj)
{
	m_pAmdDoc = pAmdDoc;
	m_iPage = iPage;
	m_iObj = iObj;
	m_pCurUsedObj = pCreatedObj;
	m_pCreatedClone = pCreatedObj->Clone();
}
CAmdEdt_PageObjUndo_Create::~CAmdEdt_PageObjUndo_Create() {
	if (m_pCreatedClone) {
		m_pCreatedClone->Release();
	}
}

void CAmdEdt_PageObjUndo_Create::Release() { delete this; }
CString	CAmdEdt_PageObjUndo_Create::GetDescr() { return m_csDesc; }
void CAmdEdt_PageObjUndo_Create::Undo()
{
	iAmdEdt_PageView* pPageView = m_pAmdDoc->GetPageView(m_iPage);
	if (pPageView) {
		
		int nSels = m_pAmdDoc->GetSelectionCount();
		for (int i = 0; i < nSels; i++) {
			iAmdEdt_HandlerParam* pParam = m_pAmdDoc->GetSelection(i);
			if (pParam) {
				if (pParam->GetPrivate() == m_pCurUsedObj) {
					m_pAmdDoc->RemoveSelection(pParam);
					break;
				}
			}
		}

		if (m_pCurUsedObj->GetImageObject()) {
			pPageView->GetContainView()->SetDemoImgObj(pPageView, NULL, TRUE);
		}

		
		pPageView->GetPDPage()->DeletePageObject(m_pCurUsedObj);
		m_pCurUsedObj = NULL;
		pPageView->SetCurMouseOveringObj(NULL);
		_MarkPageObjModified(pPageView);


		if (pPageView->IsVisible()) {
			
			pPageView->GetContainView()->SetViewContentChanged();
			pPageView->GetContainView()->InvalidateView();
		}
		else {
			
		}
		
	}
	
}
void CAmdEdt_PageObjUndo_Create::Redo()
{
	iAmdEdt_PageView* pPageView = m_pAmdDoc->GetPageView(m_iPage);
	if (pPageView) {
		IPDF_PageObject* pClone = m_pCreatedClone->Clone();
		pPageView->GetPDPage()->AddPageObject(m_iObj, pClone);
		m_pCurUsedObj = pClone;
		_MarkPageObjModified(pPageView);

		
		if (m_pCurUsedObj->GetImageObject()) {
			pPageView->GetContainView()->SetDemoImgObj(pPageView, m_pCurUsedObj, TRUE);
			

		}
		
		
		CAmdEdt_PageObjHandlerParam param(m_pCurUsedObj, pPageView);
		pPageView->GetDocument()->ClearSelection();
		pPageView->GetDocument()->AddSelection(&param);

		
		if (pPageView->IsVisible()) {
			pPageView->GetContainView()->SetViewContentChanged();
			pPageView->GetContainView()->InvalidateView();
		}
		else {
			
		}
	}
}
void CAmdEdt_PageObjUndo_Create::UpdateUndoData()
{
	iAmdEdt_PageView* pPageView = m_pAmdDoc->GetPageView(m_iPage);
	if (NULL == pPageView) {
		return;
	}
	IPDF_Page* pPage = pPageView->GetPDPage();
	if (NULL == pPage) {
		return;
	}
	if (NULL == m_pCurUsedObj) {
		
		return;
	}

	
	int nObjs = pPage->CountPageObjects();
	for (int i = 0; i < nObjs; ++i) {
		if (pPage->GetPageObject(i) == m_pCurUsedObj) {
			m_iObj = i;
			return;
		}
	}

	
	
	if (m_iObj >= 0 && m_iObj < nObjs) {
		m_pCurUsedObj = pPage->GetPageObject(m_iObj);
	}
}




CAmdEdt_PageObjUndo_Delete::CAmdEdt_PageObjUndo_Delete(iAmdEdt_Document* pAmdDoc, int iPage, int iObj, IPDF_PageObject* pCreatedObj)
	: CAmdEdt_PageObjUndo_Create(pAmdDoc, iPage, iObj, pCreatedObj)
{
	m_pCurUsedObj = NULL;
}
CAmdEdt_PageObjUndo_Delete::~CAmdEdt_PageObjUndo_Delete() {}

void CAmdEdt_PageObjUndo_Delete::Undo()
{
	CAmdEdt_PageObjUndo_Create::Redo();
}
void CAmdEdt_PageObjUndo_Delete::Redo()
{
	CAmdEdt_PageObjUndo_Create::Undo();
}





CAmdEdt_PageObjUndo_Move::CAmdEdt_PageObjUndo_Move(iAmdEdt_Document* pAmdDoc, int iPage, int iObj, IPDF_PageObject* pCreatedObj)
	: CAmdEdt_PageObjUndo_Create(pAmdDoc, iPage, iObj, pCreatedObj)
{
	m_pCurPageObjClone = NULL;
}
CAmdEdt_PageObjUndo_Move::~CAmdEdt_PageObjUndo_Move() {
	if (m_pCurPageObjClone) {
		m_pCurPageObjClone->Release();
	}
}

void CAmdEdt_PageObjUndo_Move::CloneCurObj(IPDF_PageObject* pPageObj) {
	if (m_pCurPageObjClone) {
		m_pCurPageObjClone->Release();
	}

	m_pCurPageObjClone = pPageObj->Clone();
}
void CAmdEdt_PageObjUndo_Move::Undo()
{
	iAmdEdt_PageView* pPageView = m_pAmdDoc->GetPageView(m_iPage);
	if (pPageView) {
		IPDF_PageObject* pCurObj = pPageView->GetPDPage()->GetPageObject(m_iObj);
		if (pCurObj && m_pCreatedClone) {
			pCurObj->Copy(m_pCreatedClone);
			_MarkPageObjModified(pPageView);
		}

		
		if (pCurObj->GetImageObject()) {
			pPageView->GetContainView()->SetDemoImgObj(pPageView, pCurObj, TRUE);
			

		}

		
		CAmdEdt_PageObjHandlerParam param(pCurObj, pPageView);
		pPageView->GetDocument()->AddSelection(&param);

		
		if (pPageView->IsVisible()) {
			pPageView->GetContainView()->SetViewContentChanged();
			pPageView->GetContainView()->InvalidateView();
		}
		else {
			
		}
	}

	
}
void CAmdEdt_PageObjUndo_Move::Redo()
{
	iAmdEdt_PageView* pPageView = m_pAmdDoc->GetPageView(m_iPage);
	if (pPageView) {
		IPDF_PageObject* pCurObj = pPageView->GetPDPage()->GetPageObject(m_iObj);
		if (pCurObj && m_pCurPageObjClone) {
			pCurObj->Copy(m_pCurPageObjClone);
			_MarkPageObjModified(pPageView);
		}

		
		if (pCurObj->GetImageObject()) {
			pPageView->GetContainView()->SetDemoImgObj(pPageView, pCurObj, TRUE);
			

		}

		
		CAmdEdt_PageObjHandlerParam param(pCurObj, pPageView);
		pPageView->GetDocument()->AddSelection(&param);

		
		if (pPageView->IsVisible()) {
			pPageView->GetContainView()->SetViewContentChanged();
			pPageView->GetContainView()->InvalidateView();
		}
		else {
			
		}
	}
}





CAmdEdt_PageObjUndo_TopBack::CAmdEdt_PageObjUndo_TopBack(iAmdEdt_Document* pAmdDoc, int iPage, int iObj, IPDF_PageObject* pCreatedObj)
	: CAmdEdt_PageObjUndo_Create(pAmdDoc, iPage, iObj, pCreatedObj)
{
	m_nBackOrTop = 0;
	m_iCurObjIndex = -1;
}
CAmdEdt_PageObjUndo_TopBack::~CAmdEdt_PageObjUndo_TopBack() {}

void CAmdEdt_PageObjUndo_TopBack::Undo()
{
	iAmdEdt_PageView* pPageView = m_pAmdDoc->GetPageView(m_iPage);
	if (pPageView) {
		IPDF_PageObject* pCurObj = pPageView->GetPDPage()->GetPageObject(m_iCurObjIndex);
		if (pCurObj) {
			pPageView->GetPDPage()->MovePageObject(pCurObj, m_iObj);
			m_iCurObjIndex = m_iObj;
			_MarkPageObjModified(pPageView);
		}

		
		CAmdEdt_PageObjHandlerParam param(pCurObj, pPageView);
		pPageView->GetDocument()->AddSelection(&param);

		
		if (pPageView->IsVisible()) {
			pPageView->GetContainView()->SetViewContentChanged();
			pPageView->GetContainView()->InvalidateView();
		}
		else {
			
		}
	}

	
}
void CAmdEdt_PageObjUndo_TopBack::Redo()
{
	iAmdEdt_PageView* pPageView = m_pAmdDoc->GetPageView(m_iPage);
	if (pPageView) {
		IPDF_PageObject* pCurObj = pPageView->GetPDPage()->GetPageObject(m_iCurObjIndex);
		if (m_nBackOrTop == _SEND_BACK_IMG) {
			if (pCurObj) {
				pPageView->GetPDPage()->SendObjToBack(pCurObj);
				m_iCurObjIndex = 0;
			}
		}
		else if (m_nBackOrTop == _BRING_TOP_IMG) {
			if (pCurObj) {
				pPageView->GetPDPage()->BringObjToFront(pCurObj);
				m_iCurObjIndex = pPageView->GetPDPage()->CountPageObjects() - 1;
			}
		}
		if (pCurObj) {
			_MarkPageObjModified(pPageView);
		}

		
		CAmdEdt_PageObjHandlerParam param(pCurObj, pPageView);
		pPageView->GetDocument()->AddSelection(&param);

		
		if (pPageView->IsVisible()) {
			pPageView->GetContainView()->SetViewContentChanged();
			pPageView->GetContainView()->InvalidateView();
		}
		else {
			
		}
	}
	
}


void CAmdEdt_PageObjUndo_TopBack::UpdateUndoData()
{
	iAmdEdt_PageView* pPageView = m_pAmdDoc->GetPageView(m_iPage);
	if (NULL == pPageView) {
		return;
	}
	IPDF_Page* pPage = pPageView->GetPDPage();
	if (NULL == pPage) {
		return;
	}
	if (NULL == m_pCurUsedObj) {
		return;
	}

	int nObjs = pPage->CountPageObjects();
	for (int i = 0; i < nObjs; ++i) {
		if (pPage->GetPageObject(i) == m_pCurUsedObj) {
			m_iCurObjIndex = i;
			return;
		}
	}

	
	if (m_iCurObjIndex >= 0 && m_iCurObjIndex < nObjs) {
		m_pCurUsedObj = pPage->GetPageObject(m_iCurObjIndex);
	}
}




CAmdEdt_ParaUndo::CAmdEdt_ParaUndo(iAmdEdt_Document* pAmdDoc, int iPage)
{
	m_pSDKUndoItem = NULL;
	m_pAmdDoc = pAmdDoc;
	m_iPage = iPage;
	m_iUndoType = UNDOITEM_TYPE_UNKNOW;
}
CAmdEdt_ParaUndo::~CAmdEdt_ParaUndo() 
{
	if (m_pSDKUndoItem) {
		m_pSDKUndoItem->Release();
	}
}
void CAmdEdt_ParaUndo::Release() { delete this; }
CString	CAmdEdt_ParaUndo::GetDescr() { return m_csDesc; }
IPDF_ParaUndoItem* CAmdEdt_ParaUndo::CreateSDKUndoItem(int nType)
{
	if (m_pSDKUndoItem) {
		return m_pSDKUndoItem;
	}
	m_iUndoType = UNDOITEM_TYPE_SDKITEM;
	m_pSDKUndoItem = PDSDK_CreateParaUndoItem(nType);
	return m_pSDKUndoItem;
}
void CAmdEdt_ParaUndo::Undo()
{
	if (m_pSDKUndoItem) {
		iAmdEdt_PageView* pPageView = m_pAmdDoc->GetPageView(m_iPage);
		if (pPageView) {
			IPDF_LogicalStructAnalyser* pAnalyser = pPageView->GetLogicalStructAnalyser();
			if (pAnalyser) {
				m_pSDKUndoItem->Undo(pAnalyser);
				pPageView->ReLoadPageText();
			}
			if (pPageView->IsVisible()) {
				
				
				pPageView->HideCaret();
				pPageView->GetContainView()->SetViewContentChanged();
				pPageView->GetContainView()->InvalidateView();
			}
			else {
				
			}
		}
		
	}
}
void CAmdEdt_ParaUndo::Redo()
{
	if (m_pSDKUndoItem) {
		iAmdEdt_PageView* pPageView = m_pAmdDoc->GetPageView(m_iPage);
		if (pPageView) {
			IPDF_LogicalStructAnalyser* pAnalyser = pPageView->GetLogicalStructAnalyser();
			if (pAnalyser) {
				m_pSDKUndoItem->Redo(pAnalyser);
				pPageView->ReLoadPageText();

				if (pPageView->IsVisible()) {
					pPageView->HideCaret();
					pPageView->GetContainView()->SetViewContentChanged();
					pPageView->GetContainView()->InvalidateView();
				}
				else {
					
				}
			}
		}
	}
}



CAmdEdt_NewParaUndo::CAmdEdt_NewParaUndo(iAmdEdt_Document* pAmdDoc, int iPage) {
	m_pAmdDoc = pAmdDoc;
	m_iPage = iPage;
	m_iPara = -1;
	m_width = m_height = 0.f;
	m_ptNewAt.x = m_ptNewAt.x = -100.f;
	m_pTool = NULL;
}
CAmdEdt_NewParaUndo::~CAmdEdt_NewParaUndo() {}
void CAmdEdt_NewParaUndo::SetUndoInfo(iAmdEdt_Tool* pTool, const PDSDK_FloatPoint& ptNewAt, int iPara, float width, float height)
{
	m_pTool = pTool;
	m_ptNewAt = ptNewAt;
	m_iPara = iPara;
	m_width = width;
	m_height = height;
}
void CAmdEdt_NewParaUndo::Release() { delete this; }
CString	CAmdEdt_NewParaUndo::GetDescr() { return L"New Paragraph"; }
void CAmdEdt_NewParaUndo::Undo()
{
	iAmdEdt_PageView* pPageView = m_pAmdDoc->GetPageView(m_iPage);
	if (pPageView) {
		IPDF_LogicalStructAnalyser* pAnalyser = pPageView->GetLogicalStructAnalyser();
		if (pAnalyser) {

			int nParas = pAnalyser->GetParagraphCount();
			if (m_iPara >= 0 && m_iPara < nParas) {
				IPDF_Paragraph* pFind = pAnalyser->GetParagraph(m_iPara);
				if (pFind) {
					if (m_pTool) {
						CStringA csName = m_pTool->GetName();
						if (0 == csName.Compare(TNAME_EDITPARA)) {
							m_pTool->Clear(pFind, pPageView);
						}
					}
					pAnalyser->DeleteParagraph(pFind, NULL);
				
					pPageView->GetContainView()->InvalidateView();
				}
			}

		}
	}
}
void CAmdEdt_NewParaUndo::Redo()
{
	iAmdEdt_PageView* pPageView = m_pAmdDoc->GetPageView(m_iPage);
	if (pPageView) {
		IPDF_LogicalStructAnalyser* pAnalyser = pPageView->GetLogicalStructAnalyser();
		if (pAnalyser) {
			if (pAnalyser) {
				IPDF_Paragraph* pNewPara = pAnalyser->NewParagraphAt(&m_ptNewAt, m_width, m_height);
				if (pNewPara) {
					
					pPageView->GetContainView()->InvalidateView();
				}
			
			}
		}
	}
}
