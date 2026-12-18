#include "pch.h"
#include "AmindPDF.h"
#include "PPO_Undo.h"
#include "PDSDK/include/ipdf_base.h"
#include "PDSDK/include/ipdf_document.h"
#include "PDSDK/include/ipdf_page.h"

CAmdEdt_AnnotUndo_DeletPages::CAmdEdt_AnnotUndo_DeletPages(iAmdEdt_Document* pAmdDoc, int iStart, int Count)
{
	m_csDesc = L"";
	m_iStart = iStart;
	m_nCount = Count;
	m_pAmdDoc = pAmdDoc;
}
CAmdEdt_AnnotUndo_DeletPages::~CAmdEdt_AnnotUndo_DeletPages() {
	int nDicts = m_arrPageDicts.GetSize();
	for (int i = 0; i < nDicts; i++) {
		PDF_PageHandler pClone = m_arrPageDicts.GetAt(i);
		if (pClone) {
			PDSDK_DestroyPageHandlerClone(pClone);
		}
	}
	m_arrPageDicts.RemoveAll();
}

void CAmdEdt_AnnotUndo_DeletPages::Release() { delete this; }
CString	CAmdEdt_AnnotUndo_DeletPages::GetDescr() { return m_csDesc; }
void CAmdEdt_AnnotUndo_DeletPages::Undo()
{
	IPDF_Document* pPDDoc = PDSDK_NewDocument();
	if (pPDDoc) {
		pPDDoc->NewBlankDoc(1, 1, m_nCount);
		CUIntArray arrSrcs;
		int nPages = pPDDoc->GetPageCount();
		for (int i = 0; i < nPages; i++) {
			arrSrcs.Add(i);
		}
		
		IPDF_PageOrganizer* pPPO = m_pAmdDoc->GetPDDoc()->GetPageOrganizer();
		if (pPPO) {
			int nPages = arrSrcs.GetSize();
			if (nPages > 0) {
				int* pPages = new int[nPages];
				for (int i = 0; i < nPages; i++) {
					pPages[i] = arrSrcs.GetAt(i);
				}

				theApp.OnBeforeInsertPages(m_pAmdDoc, m_iStart, nPages);
				pPPO->InsertPagesFrom(m_iStart, pPDDoc, pPages, nPages);
				delete[] pPages;
				pPPO->Release();
				theApp.OnAfterInsertPages(m_pAmdDoc, m_iStart, nPages);
			}
		}

		
		CUIntArray arrSrcPages;
		for (int i = m_iStart; i < m_iStart + m_nCount; i++) {
			IPDF_Page* pPage = m_pAmdDoc->GetPDDoc()->GetPage(i);
			if (pPage) {
				PDF_PageHandler pHandler = pPage->GetHandler();
				if (pHandler) {
					PDF_PageHandler pClone = ((i - m_iStart) < m_arrPageDicts.GetSize())
						? m_arrPageDicts[i - m_iStart] : NULL;
					if (pClone) {
						PDSDK_CopyPageHandler(pHandler, pClone);
					}
					arrSrcPages.Add(i);
				}
			}
		}


		theApp.OnAfterReplacePages(m_pAmdDoc, m_iStart, pPDDoc, arrSrcPages);


		PDSDK_ReleaseDocument(pPDDoc);
	}
	
}
void CAmdEdt_AnnotUndo_DeletPages::Redo()
{
	IPDF_PageOrganizer* pPPO = m_pAmdDoc->GetPDDoc()->GetPageOrganizer();
	if (pPPO) {
		theApp.OnBeforeDeletePages(m_pAmdDoc, m_iStart, m_nCount);
		pPPO->DeletePages(m_iStart, m_nCount);
		pPPO->Release();
		theApp.OnAfterDeletePages(m_pAmdDoc, m_iStart, m_nCount);
	}
}

void CAmdEdt_AnnotUndo_DeletPages::ClonePageDicts()
{
	int nDicts = m_arrPageDicts.GetSize();
	for (int i = 0; i < nDicts; i++) {
		PDF_PageHandler pClone = m_arrPageDicts.GetAt(i);
		if (pClone) {
			PDSDK_DestroyPageHandlerClone(pClone);
		}
	}
	m_arrPageDicts.RemoveAll();

	
	for (int i = m_iStart; i < m_iStart + m_nCount; i++) {
		IPDF_Page* pPage = m_pAmdDoc->GetPDDoc()->GetPage(i);
		PDF_PageHandler pHandler = pPage ? pPage->GetHandler() : NULL;
		PDF_PageHandler pClone = pHandler ? PDSDK_ClonePageHandler(pHandler) : NULL;
		m_arrPageDicts.Add(pClone);
	}
}




CAmdEdt_AnnotUndo_ReplacePages::CAmdEdt_AnnotUndo_ReplacePages(iAmdEdt_Document* pAmdDoc, int iStart, int Count) :
	CAmdEdt_AnnotUndo_DeletPages(pAmdDoc, iStart, Count)
{

}
CAmdEdt_AnnotUndo_ReplacePages::~CAmdEdt_AnnotUndo_ReplacePages()
{
	int nDicts = m_arrPageDictsReplaced.GetSize();
	for (int i = 0; i < nDicts; i++) {
		PDF_PageHandler pClone = m_arrPageDictsReplaced.GetAt(i);
		if (pClone) {
			PDSDK_DestroyPageHandlerClone(pClone);
		}
	}
	m_arrPageDictsReplaced.RemoveAll();
}

void CAmdEdt_AnnotUndo_ReplacePages::Undo()
{
	CUIntArray arrSrcPages;
	for (int i = m_iStart; i < m_iStart + m_nCount; i++) {
		IPDF_Page* pPage = m_pAmdDoc->GetPDDoc()->GetPage(i);
		if (pPage) {
			PDF_PageHandler pHandler = pPage->GetHandler();
			if (pHandler) {
				PDF_PageHandler pClone = m_arrPageDicts[i - m_iStart];
				PDSDK_CopyPageHandler(pHandler, pClone);
				arrSrcPages.Add(i);
			}
		}
	}


	theApp.OnAfterReplacePages(m_pAmdDoc, m_iStart, NULL, arrSrcPages);

}
void CAmdEdt_AnnotUndo_ReplacePages::Redo()
{
	CUIntArray arrSrcPages;
	for (int i = m_iStart; i < m_iStart + m_nCount; i++) {
		IPDF_Page* pPage = m_pAmdDoc->GetPDDoc()->GetPage(i);
		if (pPage) {
			PDF_PageHandler pHandler = pPage->GetHandler();
			if (pHandler) {
				PDF_PageHandler pClone = m_arrPageDictsReplaced[i - m_iStart];
				PDSDK_CopyPageHandler(pHandler, pClone);
				arrSrcPages.Add(i);
			}
		}
	}


	theApp.OnAfterReplacePages(m_pAmdDoc, m_iStart, NULL, arrSrcPages);
}

void CAmdEdt_AnnotUndo_ReplacePages::ClonePageDicts_ReplacedPages()
{
	int nDicts = m_arrPageDictsReplaced.GetSize();
	for (int i = 0; i < nDicts; i++) {
		PDF_PageHandler pClone = m_arrPageDictsReplaced.GetAt(i);
		if (pClone) {
			PDSDK_DestroyPageHandlerClone(pClone);
		}
	}
	m_arrPageDictsReplaced.RemoveAll();

	for (int i = m_iStart; i < m_iStart + m_nCount; i++) {
		IPDF_Page* pPage = m_pAmdDoc->GetPDDoc()->GetPage(i);
		if (pPage) {
			PDF_PageHandler pHandler = pPage->GetHandler();
			if (pHandler) {
				PDF_PageHandler pClone = PDSDK_ClonePageHandler(pHandler);
				m_arrPageDictsReplaced.Add(pClone);
			}
		}
	}
}




CAmdEdt_AnnotUndo_InsertPages::CAmdEdt_AnnotUndo_InsertPages(iAmdEdt_Document* pAmdDoc, int iStart, int Count) :CAmdEdt_AnnotUndo_DeletPages(pAmdDoc, iStart, Count)
{

}
CAmdEdt_AnnotUndo_InsertPages::~CAmdEdt_AnnotUndo_InsertPages() {}

void CAmdEdt_AnnotUndo_InsertPages::Undo()
{
	CAmdEdt_AnnotUndo_DeletPages::Redo();
}
void CAmdEdt_AnnotUndo_InsertPages::Redo()
{
	CAmdEdt_AnnotUndo_DeletPages::Undo();
}




CAmdEdt_AnnotUndo_RotatePage::CAmdEdt_AnnotUndo_RotatePage(iAmdEdt_Document* pAmdDoc, int iPage, int nCurRotate)
{
	m_pAmdDoc = pAmdDoc;
	m_iPage = iPage;
	m_nCurRotate = nCurRotate;
	m_nOldRotate = 0;
}
CAmdEdt_AnnotUndo_RotatePage::~CAmdEdt_AnnotUndo_RotatePage() {

}

void CAmdEdt_AnnotUndo_RotatePage::Release() { delete this; }
CString	CAmdEdt_AnnotUndo_RotatePage::GetDescr() { return m_csDesc; }
void CAmdEdt_AnnotUndo_RotatePage::Undo()
{
	IPDF_PageOrganizer* pPPO = m_pAmdDoc->GetPDDoc()->GetPageOrganizer();
	if (pPPO) {
		theApp.OnBeforeRotatePage(m_pAmdDoc, m_iPage, m_nOldRotate);
		pPPO->RotatePage(m_iPage, m_nOldRotate);
		pPPO->Release();
		theApp.OnAfterRotatePage(m_pAmdDoc, m_iPage, m_nOldRotate);
	}
}
void CAmdEdt_AnnotUndo_RotatePage::Redo()
{
	IPDF_PageOrganizer* pPPO = m_pAmdDoc->GetPDDoc()->GetPageOrganizer();
	if (pPPO) {
		theApp.OnBeforeRotatePage(m_pAmdDoc, m_iPage, m_nCurRotate);
		pPPO->RotatePage(m_iPage, m_nCurRotate);
		pPPO->Release();
		theApp.OnAfterRotatePage(m_pAmdDoc, m_iPage, m_nCurRotate);
	}
}




CAmdEdt_AnnotUndo_MovePages::CAmdEdt_AnnotUndo_MovePages(iAmdEdt_Document* pAmdDoc, int iInsertAt, int iStart, int Count)
	: CAmdEdt_AnnotUndo_DeletPages(pAmdDoc, iStart, Count) {
	m_iInsertAt = iInsertAt;
}
CAmdEdt_AnnotUndo_MovePages::~CAmdEdt_AnnotUndo_MovePages()
{}

void CAmdEdt_AnnotUndo_MovePages::Undo()
{
	if (m_pAmdDoc) {
		IPDF_PageOrganizer* pPPO = m_pAmdDoc->GetPDDoc()->GetPageOrganizer();
		if (pPPO) {
			CUIntArray arrMovePages;
			unsigned int* pPages = new unsigned int[m_nCount];
			for (int i = 0;  i < m_nCount; i++) {
				pPages[i] = m_iInsertAt + i;
				arrMovePages.Add(m_iInsertAt + i);
			}
			theApp.OnBeforeMovePages(m_pAmdDoc, m_iStart, arrMovePages);

			pPPO->MovePages(m_iStart+1, pPages, m_nCount);
			delete[] pPages;
			pPPO->Release();

			theApp.OnAfterMovePages(m_pAmdDoc, m_iStart, arrMovePages);

		}

	}
}
void CAmdEdt_AnnotUndo_MovePages::Redo()
{
	if (m_pAmdDoc) {
		IPDF_PageOrganizer* pPPO = m_pAmdDoc->GetPDDoc()->GetPageOrganizer();
		if (pPPO) {
			CUIntArray arrMovePages;
			unsigned int* pPages = new unsigned int[m_nCount];
			for (int i = 0; i < m_nCount; i++) {
				pPages[i] = m_iStart + i;
				arrMovePages.Add(m_iStart + i);
			}
			theApp.OnBeforeMovePages(m_pAmdDoc, m_iInsertAt, arrMovePages);

			pPPO->MovePages(m_iInsertAt, pPages, m_nCount);
			delete[] pPages;
			pPPO->Release();

			theApp.OnAfterMovePages(m_pAmdDoc, m_iInsertAt, arrMovePages);

		}

	}
}



CAmdEdt_AnnotUndo_CropPages::CAmdEdt_AnnotUndo_CropPages(iAmdEdt_Document* pAmdDoc, CUIntArray& arrPages) : CAmdEdt_AnnotUndo_DeletPages(pAmdDoc, -1, 0)
{
	m_arrPages.Append(arrPages);
}
CAmdEdt_AnnotUndo_CropPages::~CAmdEdt_AnnotUndo_CropPages()
{

}

void CAmdEdt_AnnotUndo_CropPages::Undo()
{
	int nDicts = m_arrPageDicts.GetSize();
	if (0 == nDicts) {
		return;
	}

	
	for (int i = 0; i < nDicts; i++) {
		int iPage = m_arrPages[i];
		IPDF_Page* pPage = m_pAmdDoc->GetPDDoc()->GetPage(iPage);
		if (!pPage) {
			continue;
		}
		PDF_PageHandler pHandler = pPage->GetHandler();
		PDF_PageHandler pClone = (i < m_arrPageDicts.GetSize()) ? m_arrPageDicts[i] : NULL;
		if (pHandler && pClone) {
			theApp.OnBeforeResizePage(m_pAmdDoc, iPage, NULL, NULL);
			PDSDK_CopyPageHandler(pHandler, pClone);
		}
	}

	theApp.OnAfterResizePage(m_pAmdDoc, -1, NULL, NULL);
	
}
void CAmdEdt_AnnotUndo_CropPages::Redo()
{
	int nDicts = m_arrPageDictsCroped.GetSize();
	if (0 == nDicts) {
		return;
	}


	for (int i = 0; i < nDicts; i++) {
		int iPage = m_arrPages[i];
		IPDF_Page* pPage = m_pAmdDoc->GetPDDoc()->GetPage(iPage);
		if (!pPage) {
			continue;
		}
		PDF_PageHandler pHandler = pPage->GetHandler();
		PDF_PageHandler pClone = (i < m_arrPageDictsCroped.GetSize()) ? m_arrPageDictsCroped[i] : NULL;
		if (pHandler && pClone) {
			theApp.OnBeforeResizePage(m_pAmdDoc, iPage, NULL, NULL);
			PDSDK_CopyPageHandler(pHandler, pClone);
		}
	}
	theApp.OnAfterResizePage(m_pAmdDoc, -1, NULL, NULL);
}

void CAmdEdt_AnnotUndo_CropPages::ClonePageDicts()
{
	int nDicts = m_arrPageDicts.GetSize();
	for (int i = 0; i < nDicts; i++) {
		PDF_PageHandler pClone = m_arrPageDicts.GetAt(i);
		if (pClone) {
			PDSDK_DestroyPageHandlerClone(pClone);
		}
	}
	m_arrPageDicts.RemoveAll();

	
	int nPages = m_arrPages.GetSize();
	for (int i = 0; i < nPages; i++) {
		int iPage = m_arrPages[i];
		IPDF_Page* pPage = m_pAmdDoc->GetPDDoc()->GetPage(iPage);
		PDF_PageHandler pHandler = pPage ? pPage->GetHandler() : NULL;
		PDF_PageHandler pClone = pHandler ? PDSDK_ClonePageHandler(pHandler) : NULL;
		m_arrPageDicts.Add(pClone);
	}
}

void CAmdEdt_AnnotUndo_CropPages::ClonePageDicts_Croped()
{
	int nDicts = m_arrPageDictsCroped.GetSize();
	for (int i = 0; i < nDicts; i++) {
		PDF_PageHandler pClone = m_arrPageDictsCroped.GetAt(i);
		if (pClone) {
			PDSDK_DestroyPageHandlerClone(pClone);
		}
	}
	m_arrPageDictsCroped.RemoveAll();

	
	int nPages = m_arrPages.GetSize();
	for (int i = 0; i < nPages; i++) {
		int iPage = m_arrPages[i];
		IPDF_Page* pPage = m_pAmdDoc->GetPDDoc()->GetPage(iPage);
		PDF_PageHandler pHandler = pPage ? pPage->GetHandler() : NULL;
		PDF_PageHandler pClone = pHandler ? PDSDK_ClonePageHandler(pHandler) : NULL;
		m_arrPageDictsCroped.Add(pClone);
	}
}